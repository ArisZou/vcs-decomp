#include "common.h"
#include "CVector.h"
#include "CMatrix.h"
#include "CPed.h"
#include "CPlayerInfo.h"
#include "CFire.h"
#include "CObject.h"
#include "CAutomobile.h"
#include "CBike.h"
#define CCAMERA_NO_RAW_CAMERA_GLOBAL
#include "CCamera.h"
#include "CPad.h"
#include "CTimer.h"
#include "CAnimManager.h"
#include "CPool.h"
#include "CPathFind.h"
#include "CRect.h"
#include "CWorld.h"
#include "General.h"

static inline f32 rsqrtf_ee(f32 x) {
    f32 res;
    __asm__("rsqrt.s\t%0,%1,%2" : "=f"(res) : "f"(1.0f), "f"(x));
    return res;
}

extern "C" {
    extern u8 D_004902A8[];
    extern u8 gPlayers[] __asm__("D_004E4910");
    extern CAnimManager* gAnimManager __asm__("D_0048F048");
    extern s32 D_00486F70;
    extern u8 D_004AD778[];
    extern s32 D_004873F0;
    extern f32 ms_fTimeScale __asm__("D_004CD168");
    extern u8* D_0048A040;
    extern u8 D_006F50A8[];

    void FUN_001ed840(void* ped, s32 pedType);
    void* AllocMemory(s32 size) __asm__("FUN_002bd148");
    void InitPedAnimActionState(void* ptr) __asm__("FUN_00329c68");
    void FUN_001865d8(void* ptr);
    void InitializeNearbyEntityGrids(void* ptr) __asm__("FUN_002ec618");
    void* StlPoolAlloc(s32 size) __asm__("FUN_0046fc98");
    void SetNearbyEntityGridsTarget(void* ptr, void* ped) __asm__("FUN_002ec690");
    void FUN_001eeca0(void* ped, s32 modelIndex);
    void CWanted_Initialise(void* wanted) __asm__("FUN_003aa608");
    void FUN_0023ad28(void* ped, void* target);
    void SetPedState(void* ped, s32 state) __asm__("FUN_00219340");
    void CAnimManager_Alloc(void) __asm__("FUN_0046fe00");
    s32 CAnimManager_GetAnimationBlockIndex(void* animMgr, void* name) __asm__("FUN_00224e48");
    void* FUN_0023a860(void* ped);
    void InitTargetPriorityTable(void* ped) __asm__("FUN_002d66c8");
    void ResetPedAnimActionToDefault(void* ptr, void* ped) __asm__("FUN_0032aa78");
    void FrontendWidgetAnim_ResetCategory(void* ptr, void* ped) __asm__("FUN_003cc4d8");
    void CWanted_ClearCops(void* wanted) __asm__("FUN_003aaeb0");
    void FUN_00477700(void* ptr, s32 flags);
    void CWorld_Remove(void* ent, s32 unk) __asm__("FUN_0018fa50");
    void DestroyPed(void* ped, s32 flags) __asm__("FUN_001ee918");
    void FreeToPool(void* ped) __asm__("FUN_001eec70");
    void* FUN_001eec40(s32 size);
    void CWorld_Add(void* ent) __asm__("FUN_0018f8f8");
    void FUN_001ad600(void* ptr);
    void SetPedSeekPos(void* ped, void* vec) __asm__("FUN_00218500");
    void SetPedFleeEntity(CPed* ped, s32 flag) __asm__("FUN_002185d0");
    void SetPedFleeFromPos(CPed* ped, const CVector* pos) __asm__("FUN_00218640");
    void CPed_ClearAimFlag(void* ped) __asm__("FUN_001f13d0");
    void CPed_ClearLookFlag(void* ped) __asm__("FUN_001f0e48");
    void CFire_Extinguish(void* ptr) __asm__("FUN_002be8d0");
    void FUN_00178750(void* clump);
    void SetMoveState(void* ped, s32 state) __asm__("FUN_001ef918");
    void* CObject_Alloc(s32 size) __asm__("FUN_00131380");
    void* FUN_00130f40(void* mem, s16 modelId, s32 unk);
    void* GetPad(s32 padIdx) __asm__("FUN_002852a8");

    extern s32 D_004AD898[];
    extern s32 CGame_nastyGame __asm__("D_00489F80");
    extern u32 m_FrameCounter __asm__("D_004CD124");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern u8* gModelInfo __asm__("D_00481960");
    extern u8 DMAudio[] __asm__("D_00520D60");
    extern u8 D_006F44D0[];
    extern u8 TheCamera_Cams[] __asm__("D_006F4540");
    extern u16 TheCamera_ActiveCam __asm__("D_006F4520");
    extern s32 D_00486F78;

    s32 IsPedInVehicle(void* ped) __asm__("FUN_00219d50");
    void* FUN_002ed8e8(void* ptr);
    void FUN_00238078(void* ped);
    void FUN_00238bb0(void* ped);
    void* CWorld_TestSphereAgainstWorld(f32 r, const CVectorPad* pos, CEntity* ignore, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) __asm__("FUN_00197908");
    void FUN_001ad5e0(f32 alpha, void* ptr);
    void FUN_001f4bf0(void* ped);
    void FUN_00230348(void* ped);
    void* FUN_00230328(void);
    void CWanted_Update(void* wanted) __asm__("FUN_003aa760");
    void CEntity_PruneReferences(void* ped) __asm__("FUN_0036d5e8");
    u8* GetWeaponInfoForType(s32 weaponType) __asm__("FUN_00407120");
    s32 WeaponInfoHasFlag(void* info, u32 flag) __asm__("FUN_00476098");
    void* CPed_GetAnimAssociation(void* ped, void* clump, s32 animId) __asm__("FUN_002159a8");
    s32 FUN_00286148(void* pad);
    void DMAudio_PlayOneShot(f32 a, f32 b, void* audio, s32 c, s32 d) __asm__("FUN_002fa458");
    u8* FUN_00120d50(void* pedTypeInfo, void* ped);
    s32 FUN_00125520(void* a, void* b);
    void FUN_0020a818(void* ped);
    s32 CDamageManager_GetDoorStatus(void* ptr, s32 n) __asm__("FUN_003f4818");
    f32 CPad_GetAccelerate(void* pad) __asm__("FUN_002861d0");
    f32 CPad_GetSteeringLeftRight(void* pad) __asm__("FUN_002852c0");
    f32 CPad_GetBrake(void* pad) __asm__("FUN_00286030");
    void* CPed_AddAnimation(void* ped, void* clump, s32 groupId, s32 animId) __asm__("FUN_00215928");
    void CAnimBlendAssociation_SetFinishCallback(void* assoc, void* cb, void* ped) __asm__("FUN_0018ece8");
    void FUN_00237a00(void* ped);
    void FUN_00237ab8(void* ped, void* pad);
    s32 FUN_00286180(void* pad);
    s32 Using1stPersonWeaponMode(void* cam) __asm__("FUN_0037c568");
    void PlayFrontEndSound(void* audio, s32 a, s32 b) __asm__("FUN_002fa808");
    void CPlaceable_SetPosn(f32 x, f32 y, f32 z, void* ent) __asm__("FUN_00472688");
    s32 Using3rdPersonMouseCam(void* ptr) __asm__("FUN_002a2e30");
    s32 FUN_0023ad18(void* ped);
    s32 IsPedInControl(void* ped) __asm__("FUN_001fd9e0");
    void* CPed_GetSeekTarget(void* ped) __asm__("FUN_00218990");
    s32 FUN_00204c40(void* ped);
    void CPed_RestorePreviousState(void* ped) __asm__("FUN_00392f10");
    void CPed_GetSeekPosition(void* out, void* ped) __asm__("FUN_002189e0");
    s32 FUN_002864a8(void* pad);
    s32 FUN_004776f0(void);
    void CPed_RestorePreviousObjective(void* ped) __asm__("FUN_003bc8f8");
    void FUN_00233920(void* ped, void* pad);
    void* CPed_BlendAnimation(f32 blend, void* ped, void* clump, s32 groupId, s32 animId) __asm__("FUN_00215868");
    s32 CPed_GetVehicleAnim(void* ped) __asm__("FUN_00219438");
    void FUN_00301500(void* ped);
    s32 FUN_001fda78(void* ped);
    void FUN_00237048(void* ped, void* pad);
    void CWeapon_Update(void* weap, s32 a, void* ped) __asm__("FUN_002ce018");
    void FUN_00237818(void* ped);
    f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648");
    f32 NormaliseAngle(f32 angle) __asm__("FUN_00369178");
    void FUN_001f0cb0(f32 angle, void* ped, s32 a, s32 b, s32 c);
    s32 FloatToInt(f32 val) __asm__("FUN_0030c984");
    void CPed_SetLookTimer(void* ped, s32 time) __asm__("FUN_00203a70");
    void* FindPlayerPed(void) __asm__("FUN_0024a430");
    void CEntity_UpdateRpHAnim(void* ent) __asm__("FUN_003c3250");
    void* FUN_00224f98(void* animMgr, s32 groupId, s32 animId);
    void FinishExitVehicleCB(void) __asm__("FUN_0030a628");

    extern u8 D_004E4A78[];
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern u8 D_00481CD8;

    s32 FUN_0023ae08(void* ped);
    void CAnimBlendAssociation_SetCurrentTime(f32 time, void* assoc) __asm__("FUN_0018eb70");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    s64 Mul64(u32 a, s32 b) __asm__("FUN_00443bc8");
    void CPed_RestoreHeadingRate(void* ped) __asm__("FUN_00210720");
    void FUN_0018ed00(void* assoc);
    void FUN_0018e610(void* assoc, s32 flags);
    extern f32 TheCamera_Orientation __asm__("D_006F4CB8");
    extern s32 TheCamera_m_WideScreenOn __asm__("D_006F4D14");
    extern s32 D_004AD940[];
    extern s32 D_00486F84;
    extern s32 D_00486F88;

    s32 FUN_00285690(void* pad);
    s32 FUN_002857e8(void* pad);
    void CPhysical_ApplyMoveForce(f32 x, f32 y, f32 z, void* phys) __asm__("FUN_00347d20");
    s32 FUN_00123578(void* pedTypeMgr, void* ped);
    void SetFrictionMoveSpeed(void* phys, void* vec) __asm__("FUN_003562c0");
    s32 FUN_00286050(void* pad);
    void CPed_ResetAimState(void* ped) __asm__("FUN_001d1930");
    void FUN_002159e8(void* ped, void* out);
    void FUN_00212290(void* ped);
    void FUN_00209cd0(void* ped, s32 animId, s32 unk);
    s32 FUN_002838e8(void* pad);
    void CStreaming_RequestModelType2(s32 id, s32 unk) __asm__("FUN_003cbb98");
    CAnimBlendAssociation* AnimPlugin_GetAnimDataFirstWord(void* clump) __asm__("FUN_001566e0");
    void CStreaming_RemoveModelType2(s32 id) __asm__("FUN_003cbc88");
    f32 CGeneral_GetAngleBetweenPoints(f32 x1, f32 y1, f32 x2, f32 y2) __asm__("FUN_003690b0");
    s32 FUN_00286580(void* pad);
    s32 FUN_00286578(void* pad);
    void CPed_ClearDuck(void* ped, s32 unk) __asm__("FUN_0030a468");
    void CPed_SetDuck(void* ped, s32 time, s32 unk) __asm__("FUN_0030a150");
    void CCamera_ClearPlayerWeaponMode(void* cam) __asm__("FUN_00376b98");
    s32 FUN_002d0320(void* weap);
    void CWeapon_Fire(void* weap, void* ped, void* pos) __asm__("FUN_002c0f98");
    s32 FUN_00125f78(void* intel);
    void FUN_0018ecd0(void* assoc, void* cb, void* ped);
    extern f32 TheCamera_m_matrix_pos_x __asm__("D_006F4500");
    extern f32 TheCamera_m_matrix_pos_y __asm__("D_006F4504");
    extern f32 TheCamera_m_matrix_pos_z __asm__("D_006F4508");
    extern f32 TheCamera_m_matrix_pos_w __asm__("D_006F450C");
    extern f32 D_006F44D4;
    extern f32 D_006F44D8;
    extern f32 D_006F44DC;
    extern f32 TheCamera_m_matrix_up_x __asm__("D_006F44E0");
    extern f32 TheCamera_m_matrix_up_y __asm__("D_006F44E4");
    extern f32 TheCamera_m_matrix_up_z __asm__("D_006F44E8");
    extern f32 D_006F44EC;
    extern f32 TheCamera_m_matrix_at_x __asm__("D_006F44F0");
    extern f32 TheCamera_m_matrix_at_y __asm__("D_006F44F4");
    extern f32 TheCamera_m_matrix_at_z __asm__("D_006F44F8");
    extern f32 D_006F44FC;
    extern f32 D_00486F8C;
    extern s32 D_0048A630;

    s32 FUN_00286928(void* pad);
    s32 FUN_00286a20(void* pad);
    void GetLockOnCameraTarget(void* out, void* cam, void* ped) __asm__("FUN_002962d8");
    f32 Acos(f32 x) __asm__("FUN_0044a448");
    s32 CWorld_ProcessLineOfSight(void* p1, void* p2, void* colPoint, void* hitEnt, s32 b1, s32 b2, s32 b3, s32 b4) __asm__("FUN_001908c0");
    void DestroyRwMatrix(void* colPoint) __asm__("FUN_002c04c8");
    void CPed_ResetPedState(void* ped) __asm__("FUN_00201ef0");
    s32 FUN_002ceb08(void* weap);
    s32 FUN_001d25c0(void* ped, void* target);
    s32 FUN_001243d0(void* pedTypeMgr, void* weap);
    void FUN_00121df0(void* ptr, void* ped, void* target, s32 unk);
    void UpdatePedAnimInputFlags(void* ptr, void* ped, void* pad, void* out) __asm__("FUN_0032a288");
    s32 FUN_00124c20(void* ptr, void* ped, void* out);
    void UpdateAnimState(void* ptr, void* out, void* ped, s32 unk) __asm__("FUN_0032bc90");
    void FUN_00123b78(void* ptr, void* ped, void* out);
    void FUN_003cd5c0(void* ptr, void* ped, void* out);
    void FrontendWidgetAnim_UpdateFrame(void* ptr, void* out, void* ped) __asm__("FUN_003cd208");
    u32 GetPedAnimCurrentGroup(void* ptr) __asm__("FUN_00329cb0");
    void FUN_00201dc0(void* ped);
    void FUN_0037c488(void* cam, s32 mode, s32 a, s32 b);
    extern u8 D_00486F7C;
    extern s32 D_00488EB4;
    extern s16 TheCamera_m_PlayerWeaponMode_Mode __asm__("D_006F4CC0");
    extern f32 D_00486F80;
    extern f32 ms_fTimeStepNonClipped __asm__("D_004CD300");
    extern u8 func_00474108[];

    s32 FUN_00286500(void* pad);
    void ClearWeaponChangeState(void) __asm__("FUN_00318f20");
    void CPed_ClearPointGunAt(void* ped) __asm__("FUN_001d0820");
    s32 ExitVehicleJustDown(void* pad) __asm__("FUN_00286100");
    void SetPointGunAt(CPed* ped, CObject* aimDummy, s32 flags) __asm__("FUN_001d0198");
    void FUN_00392e68(void* ped);
    f32 PowF(f32 a, f32 b) __asm__("FUN_0044aa28");
    void SetAttack(void* ped, void* target) __asm__("FUN_001d0970");
    s32 FUN_00286e30(void* pad);
    s32 BuildLockOnTargetList(void* ped) __asm__("FUN_002d7240");
    s32 SelectAutoAimTarget(void* ped) __asm__("FUN_002d68c8");
    void FUN_00236f80(void* ped);
    void FUN_00318de8(f32 a, void* pos, s32 r, s32 g, s32 b, s32 alpha, void* ent);
    s32 FUN_00286808(void* pad);
    s32 FUN_00286850(void* pad);
    void CycleLockOnTarget(void* ped, s32 dir) __asm__("FUN_002d6dc0");
    void SetAimingTargetCoors(void* cam, void* pos) __asm__("FUN_00381478");
    s32 FUN_001fa830(void* ped);
    void FUN_002edcd8(void* path, void* outPos, s32 unk);
    void* FUN_0038e9f8(void* modelInfo, void* pos, void* outIdx);
    extern u32* ms_pVehiclePool __asm__("D_00487A98");
    extern s32 WeaponType __asm__("D_004CD324");
    extern s32 CWeapon_bPhotographHasBeenTaken __asm__("D_00481CF8");

    s32 CDarkel_FrenzyOnGoing(void) __asm__("FUN_002a9e08");
    s32 FUN_00286458(void* pad);
    s32 FUN_00286408(void* pad);
    void CPed_RemoveWeaponAnims(f32 a, void* ped) __asm__("FUN_001dd560");
    void FUN_002376a8(void* ped, s32 slot);
    void FUN_002376e0(void* ped, s32 weaponType);
    void CPed_SetCurrentWeapon(void* ped, s32 weaponType) __asm__("FUN_00200238");
    s32 FUN_00285700(void* pad);
    s32 FUN_00285858(void* pad);
    s32 CWeapon_IsType2Handed(void* weap) __asm__("FUN_002cea98");
    void CWanted_SetWantedLevel(void* wanted) __asm__("FUN_003aab80");
    void FUN_003aac80(void* wanted);
    s32 CPed_OurPedCanSeeThisOne(void* ped, void* nearPed, s32 unk) __asm__("FUN_001ef4c0");
    void SyncAnimation(void* dst, void* src) __asm__("FUN_0018ec48");
    void FinishJumpCB(CAnimBlendAssociation* assoc, CPed* ped) __asm__("func_00212D20");
    void FUN_001eeeb8(void* ped);
    s32 CEntity_GetIsOnScreen(void* ped, void* target) __asm__("FUN_003c4318");
    void CPed_SetFlee(void* ped, void* attacker, s32 time) __asm__("FUN_00205c20");
    void ClearNextPathNode(void* ped) __asm__("FUN_00218750");
    void QuitEnteringCar(void* ped) __asm__("FUN_003021c0");
    void CPed_ClearObjective(void* ped) __asm__("FUN_003bc778");
    void CWorld_FindObjectsInRange(f32 r, const CVectorPad* pos, s32 a, s16* outCount, s32 max, CEntity** outArr, s32 b, s32 c, s32 d) __asm__("FUN_00194858");
    void CCarCtrl_PossiblyRemoveVehicle(void* veh) __asm__("FUN_00433378");
    extern s32 D_00489F8C;

    void CRect_Ctor(CRect* rect) __asm__("FUN_002bf1a8");
    void FUN_00406ef8(CVectorPad* pos, s32 unk);
    s32 FUN_00406e18(f32 z, CVectorPad* pos, s64 a, s32 b);
    s32 RecordNodesInCircle(f32 r, CPathFind* pathFind, const CVectorPad* pos, s32 a, s32 max, CPathNode** outArr, s32 b, s32 c, s32 d) __asm__("FUN_00268e98");
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    void FUN_00238eb8(f32 dist, void* ped, f32* outPos, u8 idx);
    s32 CWorld_GetIsLineOfSightClear(const CVectorPad* p1, const CVectorPad* p2, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) __asm__("FUN_0018fc88");
    s32 CTheScripts_IsPlayerOnAMission(void) __asm__("FUN_00255da8");
    s32 CPopulation_IsSkate(u16 modelId) __asm__("FUN_002b4590");
    s32 CPopulation_IsSpecialDriverModel(u16 modelId) __asm__("FUN_002b4598");
    s32 IsVehicleNormal(void* veh) __asm__("FUN_003ea040");
    void SetPedObjectiveWithTarget(void* ped, s32 eventId, void* src) __asm__("FUN_003bb670");
    void CPed_Say(void* ped, s32 soundId) __asm__("FUN_00174a90");
    extern u8* ms_pObjectPool __asm__("D_00487AA4");
    extern u8 D_00486F90[];

    u8 FUN_00239420(void* ped);
    u8 FUN_00239430(void* ped);
    u8 FUN_00239440(void* ped);
    void CPed_SetVehicleAnim(void* ped, s32 unk) __asm__("FUN_00219418");
    void FUN_00178770(void* clump, s32 unk);
    void* CVehicle_GetPassenger(void* veh, s32 seat) __asm__("FUN_003f3968");
    void SwimClimbFinishCB(void) __asm__("FUN_002161f8");
    void CPed_TransformToNode(void* ped, void* outPos, s32 boneId) __asm__("FUN_001d8e20");
    void FUN_00201300(void* ped);
    void FUN_003aac38(void* wanted);
    s32 CObjectPool_GetAt(void* pool, s32 handle) __asm__("FUN_00471818");
    s32 FUN_002861f0(void* pad);
    void* FUN_0023ac08(void* ped);
    void UpdatePedBikeDriveByAim(void* ped, void* pos) __asm__("FUN_00217188");
    void UpdatePedCarDriveByAim(void* ped, void* pos) __asm__("FUN_00216b60");
    void StopPedDriveBy(void* ped) __asm__("FUN_00217950");
    void CCamera_Restore(void* cam) __asm__("FUN_0037bf30");
    void CPed_SetWeaponLockOnTarget(void* ped, void* target) __asm__("FUN_001fa3d8");
    void CleanUpOldReference(void* ent, void* refPtr) __asm__("FUN_0036d4f8");
    void CEntity_RegisterReference(void* ent, void* refPtr) __asm__("FUN_0036d480");
    void RestoreHeadingRateCB(void* assoc, void* ped) __asm__("func_00210770");

    void RegisterPlayerSubObjects(CPlayerPed* ped) __asm__("FUN_0022fb98");
    void FUN_0022ff20(void* ped);
}

#ifdef NON_MATCHING
CPlayerPed* CPlayerPed::Construct(s32 modelIndex) {
    CPed::Construct(0);
    m_vtable = D_004902A8;
    m_fMoveSpeed = 0.0f;
    m_fMaxVerticalCamAngle = 0.0f;
    m_nPlayerFlagsCC8 = (m_nPlayerFlagsCC8 & 0xFF49FFFFFFFFFFFFULL) | 0x400000000000ULL;
    m_fMinVerticalCamAngle = 0.0f;
    m_vecAimCarPos.x = 0.0f;
    m_vecAimCarPos.y = 0.0f;
    m_vecAimCarPos.z = 0.0f;
    m_pSecondaryTarget = NULL;
    m_nFieldD1C = 0;
    m_nPlayerMarkerEnabled = 1;

    CPlayerPedData* data = static_cast<CPlayerPedData*>(AllocMemory(0x18B0));
    data->m_nField00 = 0;
    InitPedAnimActionState(data->m_aSub04);
    FUN_001865d8(data->m_aTask);
    InitializeNearbyEntityGrids(data->m_aSubB0);
    data->m_pListHead = NULL;
    void** list = static_cast<void**>(StlPoolAlloc(0x24));
    list[0] = list;
    list[1] = list;
    data->m_pListHead = list;
    m_pPlayerData = data;
    SetNearbyEntityGridsTarget(data->m_aSubB0, this);
    SetModelIndex(static_cast<u32>(modelIndex));
    m_pAimDummy = NULL;
    m_nPlayerFlagsCC8 &= 0xFFF7FFFFFFFFFFFFULL;
    SetInitialState();
    CWanted_Initialise(GetWanted());
    m_nChosenWeapon = 0;
    m_pArrestingCop = NULL;
    m_nActiveWeaponSlot = 0;
    m_nSpeedTimer = 0;
    m_nPlayerFlagsCC8 &= 0xFFFFFBFFFFFFFFFFULL;
    FUN_0023ad28(this, NULL);
    SetPedState(1);
    m_bPadCC9 = 0;
    m_fStaminaProgress = 0.0f;
    m_fBreath = 150.0f;
    m_nPlayerFlagsCC8 = (m_nPlayerFlagsCC8 & 0xFFFEDDFFFFFFFFFFULL) | 0x100000000000ULL;
    m_nPedFlags2 &= ~8ULL;
    m_fMaxBreath = 150.0f;
    m_nPlayerFlagsC74 = 0;
    m_nHitAnimDelayTimer = 0;
    m_fAttackButtonCounter = 0.0f;
    m_fWalkAngle = 0.0f;
    m_fFPSMoveHeading = 0.0f;
    m_pMinigunTopAtomic = NULL;
    m_fGunSpinSpeed = 0.0f;
    m_fGunSpinAngle = 0.0f;
    m_nPadDownPressedInMilliseconds = 0;
    for (s32 i = 0; i < 4; i++) {
        m_anTargettableObjects[i] = -1;
    }
    for (s32 i = 0; i < 6; i++) {
        CPlayerPedDataSlot& slot = m_pPlayerData->m_aSlots[i];
        slot.m_vecPos.x = 0.0f;
        slot.m_vecPos.y = 0.0f;
        slot.m_vecPos.z = 0.0f;
        slot.m_vecPos.pad = 0.0f;
        slot.m_pEntity = NULL;
        slot.m_nFlags &= ~1U;
    }
    for (s32 i = 0; i < 6; i++) {
        m_pPlayerData->m_apMeleeList[i] = NULL;
    }
    m_nAttackDirToCheck = 0;
    m_nFieldCE0 = 0;
    if (gAnimManager == NULL) {
        CAnimManager_Alloc();
    }
    D_00486F70 = CAnimManager_GetAnimationBlockIndex(gAnimManager, D_004AD778);
    m_vecAimPos.x = 0.0f;
    m_vecAimPos.y = 0.0f;
    m_vecAimPos.z = 0.0f;
    m_vecAimPos.pad = 0.0f;
    m_nFieldCF0 = 0;
    m_nPlayerFlagsD12 = 0;
    m_nFieldCF4 = 0;
    m_aPlayerFlagBytes[4] = 0;

    struct CPedTaskVtable {
        void* m_aPad00[7];
        void (*m_pAddPed)(void*, CPlayerPed*);
    };
    struct CPedTask {
        CPedTaskVtable* m_pVtable;
    };
    CPedTask* task = static_cast<CPedTask*>(FUN_0023a860(this));
    task->m_pVtable->m_pAddPed(task, this);
    RegisterPlayerSubObjects(this);
    InitTargetPriorityTable(this);
    return this;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0022f708);
#endif

#ifdef NON_MATCHING
extern "C" void RegisterPlayerSubObjects(CPlayerPed* ped) {
    ResetPedAnimActionToDefault(ped->m_pPlayerData->m_aSub04, ped);
    FrontendWidgetAnim_ResetCategory(&ped->m_sub7E0, ped);
}
#else
extern "C" void FUN_0022fb98(void* ped) {
    u8* p = (u8*)ped;
    ResetPedAnimActionToDefault(*(u8**)(p + 0xCEC) + 4, ped);
    FrontendWidgetAnim_ResetCategory(p + 0x7E0, ped);
}
#endif

#ifdef NON_MATCHING
extern "C" void DestroyPlayerPed(CPlayerPed* ped, u32 flags) __asm__("FUN_0022fbd8");
extern "C" void DestroyPlayerPed(CPlayerPed* ped, u32 flags) {
    ped->m_vtable = D_004902A8;
    CWanted_ClearCops(ped->GetWanted());
    if (ped->m_pPlayerData != NULL) {
        FUN_00477700(ped->m_pPlayerData, 3);
    }
    ped->m_pPlayerData = NULL;
    if (ped->m_pAimDummy != NULL) {
        CWorld_Remove(ped->m_pAimDummy, 1);
        D_004873F0 = 1;
        CEntity* aimDummy = ped->m_pAimDummy;
        if (aimDummy != NULL) {
            typedef void (*DtorFn)(void*, s32);
            void** vtable = static_cast<void**>(aimDummy->m_vtable);
            ((DtorFn)vtable[4])(aimDummy, 3);
        }
        D_004873F0 = 0;
        ped->m_pAimDummy = NULL;
    }
    DestroyPed(ped, 0);
    if (flags & 1) {
        FreeToPool(ped);
    }
}
#else
extern "C" void FUN_0022fbd8(void* ped, u32 flags) {
    u8* p = (u8*)ped;
    *(void**)(p + 0x5C) = D_004902A8;
    CWanted_ClearCops(p + 0x900);
    if (*(void**)(p + 0xCEC) != NULL) {
        FUN_00477700(*(void**)(p + 0xCEC), 3);
    }
    *(void**)(p + 0xCEC) = NULL;
    u8* ent = *(u8**)(p + 0xCF8);
    if (ent != NULL) {
        CWorld_Remove(ent, 1);
        D_004873F0 = 1;
        ent = *(u8**)(p + 0xCF8);
        if (ent != NULL) {
            typedef void (*DtorFn)(void*, s32);
            ((DtorFn)(*(void**)(*(u8**)(ent + 0x5C) + 0x10)))(ent, 3);
        }
        D_004873F0 = 0;
        *(void**)(p + 0xCF8) = NULL;
    }
    DestroyPed(ped, 0);
    if (flags & 1) {
        FreeToPool(ped);
    }
}
#endif

#ifdef NON_MATCHING
void CPlayerPed::SetupPlayerPed(s32 playerIndex, s32 modelIndex) {
    CPlayerInfo* players = reinterpret_cast<CPlayerInfo*>(gPlayers);
    CPlayerPed* mem = static_cast<CPlayerPed*>(FUN_001eec40(0xD20));
    CPlayerPed* ped = mem->Construct(modelIndex);
    players[playerIndex].m_pPed = ped;

    CVectorPad savedPos = ped->m_matrix.pos;
    ped->m_matrix.SetRotate(0.0f, 0.0f, 0.0f);
    ped->m_matrix.pos.x = savedPos.x;
    ped->m_matrix.pos.y = savedPos.y;
    ped->m_matrix.pos.z = savedPos.z;

    CWorld_Add(players[playerIndex].m_pPed);
    players[playerIndex].m_pPed->m_nWeaponAccuracy = 100;
    RegisterPlayerSubObjects(players[playerIndex].m_pPed);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0022fc98);
#endif

#ifdef NON_MATCHING
extern "C" void DeactivatePlayerPed(s32 playerIndex) __asm__("FUN_0022fe38");
extern "C" void DeactivatePlayerPed(s32 playerIndex) {
    CPlayerInfo* players = reinterpret_cast<CPlayerInfo*>(gPlayers);
    players[playerIndex].m_pPed->m_nPlayerFlagsCC8 |= 0x80000000000000ULL;
    CWorld_Remove(players[playerIndex].m_pPed, 0);
}
#else
extern "C" void FUN_0022fe38(s32 playerIndex) {
    u8* ped = *(u8**)(gPlayers + playerIndex * 0x190);
    *(u64*)(ped + 0xCC8) |= 0x80000000000000ULL;
    CWorld_Remove(*(void**)(gPlayers + playerIndex * 0x190), 0);
}
#endif

#ifdef NON_MATCHING
extern "C" void ReactivatePlayerPed(s32 playerIndex) __asm__("FUN_0022fe88");
extern "C" void ReactivatePlayerPed(s32 playerIndex) {
    CPlayerInfo* players = reinterpret_cast<CPlayerInfo*>(gPlayers);
    CPlayerPed* ped = players[playerIndex].m_pPed;
    CWorld_Add(ped);
    ped->m_nPlayerFlagsCC8 &= ~0x80000000000000ULL;
}
#else
extern "C" void FUN_0022fe88(s32 playerIndex) {
    CWorld_Add(*(void**)(gPlayers + playerIndex * 0x190));
    u8* ped = *(u8**)(gPlayers + playerIndex * 0x190);
    *(u64*)(ped + 0xCC8) &= ~0x80000000000000ULL;
}
#endif

#ifdef NON_MATCHING
extern "C" void RemovePlayerPedFromMission(CPlayerPed* ped) __asm__("FUN_0022fef0");
extern "C" void RemovePlayerPedFromMission(CPlayerPed* ped) {
    if (ped->m_pPlayerData != NULL) {
        ResetPedAnimActionToDefault(reinterpret_cast<u8*>(ped->m_pPlayerData) + 4, ped);
    }
}
#else
extern "C" void FUN_0022fef0(u8* ped) {
    if (*(void**)(ped + 0xCEC) != NULL) {
        ResetPedAnimActionToDefault(*(u8**)(ped + 0xCEC) + 4, ped);
    }
}
#endif

#ifdef NON_MATCHING
namespace {
    struct CPlayerModelIndices {
        u8 m_pad00[0x86];
        s16 m_nAimDummy; // 0x86
    };

    const u64 kPlayerFlagFadeDrunkenness = 1ULL << 40;
    const u64 kPedFlagBit12 = 1ULL << 12;
    const u64 kPedFlag0Bit3 = 1ULL << 3;
    const u64 kPedFlag0RenderInCar = 1ULL << 19;
    const u64 kEntityFlag200 = 0x200ULL;
    const u64 kEntityFlag80000 = 0x80000ULL;
    const u64 kEntityFlagBit46 = 0x400000000000ULL;
    const u64 kEntityFlagBit51 = 0x8000000000000ULL;
    const u64 kPhysicalFlag2Bit0 = 1ULL;
    const s32 kDefaultPlayerAnimGroup = 0x1E;
    const s8 kDefaultPlayerTemper = 50;
    const u32 kAimDummyAllocSize = 0x1F0;
}

extern "C" {
    void RegisterPlayerSubObjects(CPlayerPed* ped) __asm__("FUN_0022fb98");
    void ClearDrunkBlur(CMBlur* blur) __asm__("FUN_001ad600");
    void CPed_SetTaskTargetEntity(CPed* ped, CEntity* target) __asm__("FUN_00218478");
    void SetPedSeekPos(CPed* ped, const CVector* pos) __asm__("FUN_00218500");
    void SetPedFleeEntity(CPed* ped, s32 flag) __asm__("FUN_002185d0");
    void SetPedFleeFromPos(CPed* ped, const CVector* pos) __asm__("FUN_00218640");
    void RemoveRwObjectAnims(void* rwObject) __asm__("FUN_00178750");
    void CPed_SetLastPedState(void* ped, s32 state) __asm__("FUN_002190c0");
    CObject* ConstructObject(void* mem, s32 modelIndex, s32 createRW) __asm__("FUN_00130f40");
    void CWorld_Add(CEntity* entity) __asm__("FUN_0018f8f8");
    extern CPlayerModelIndices* gpModelIndices __asm__("D_0048A040");
}

void CPlayerPed::SetInitialState(void) {
    RegisterPlayerSubObjects(this);
    m_nDrunkenness = 0;
    m_nPlayerFlagsCC8 &= ~kPlayerFlagFadeDrunkenness;
    ClearDrunkBlur(&TheCamera.m_Blur);
    m_nFadeDrunkenness = 0;
    m_nAdrenalineTime = 0;
    m_bAdrenalineActive = false;
    CTimer::ms_fTimeScale = 1.0f;

    CPed_SetTaskTargetEntity(this, NULL);
    CVector zeroSeekPos;
    zeroSeekPos.x = 0.0f;
    zeroSeekPos.y = 0.0f;
    zeroSeekPos.z = 0.0f;
    SetPedSeekPos(this, &zeroSeekPos);

    SetPedFleeEntity(this, 0);
    CVector zeroFleePos;
    zeroFleePos.x = 0.0f;
    zeroFleePos.y = 0.0f;
    zeroFleePos.z = 0.0f;
    SetPedFleeFromPos(this, &zeroFleePos);

    m_fleeTimer = 0;
    m_objective = 0;
    m_prevObjective = 0;
    m_nPhysicalFlags2 |= kPhysicalFlag2Bit0;
    m_nFlags |= kEntityFlag200;

    ClearAimFlag();
    ClearLookFlag();
    m_nPedFlags &= ~kPedFlagBit12;
    m_nPedFlags0 = (m_nPedFlags0 & ~kPedFlag0Bit3) | kPedFlag0RenderInCar;

    if (m_pFire != NULL) {
        m_pFire->Extinguish();
    }

    RemoveRwObjectAnims(m_pRwObject);
    SetPedState(PED_IDLE);
    SetMoveState(PEDMOVE_STILL);
    CPed_SetLastPedState(this, 0);

    m_fMoveSpeed = 0.0f;
    m_nChosenWeapon = 0;
    m_bPadCC9 = 0;
    m_nPlayerFlagsC74 = 0;
    m_animGroup = kDefaultPlayerAnimGroup;
    bIsPedDieAnimPlaying = false;
    SetRealMoveAnim();

    m_bCanBeDamaged = true;
    m_pedStats->m_temper = kDefaultPlayerTemper;
    m_fWalkAngle = 0.0f;

    if (m_attachedTo != NULL) {
        m_nFlags |= kEntityFlag200;
    }
    m_attachedTo = NULL;
    m_bFreeAimActive = false;
    m_nField764 = 0;

    if (m_pAimDummy == NULL) {
        void* aimDummyMem = CObject::operator new(kAimDummyAllocSize);
        CObject* aimDummy = ConstructObject(aimDummyMem, gpModelIndices->m_nAimDummy, 0);
        m_pAimDummy = aimDummy;
        aimDummy->ObjectCreatedBy = CONTROLLED_SUB_OBJECT;
        CWorld_Add(m_pAimDummy);
    }

    m_vecAimCarPos.x = 0.0f;
    m_vecAimCarPos.y = 0.0f;
    m_vecAimCarPos.z = 0.0f;
    m_vecAimCarPos.pad = 0.0f;

    m_pAimDummy->m_matrix = m_matrix;
    m_pAimDummy->UpdateRW();
    m_pAimDummy->m_nFlags &= ~kEntityFlag80000;
    m_pAimDummy->m_nFlags &= ~kEntityFlag200;
    m_pAimDummy->m_nFlags &= ~kEntityFlagBit46;
    m_nFlags &= ~kEntityFlagBit51;
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0022ff20);
#endif

#ifdef NON_MATCHING
extern "C" CPad* GetPlayerPad(void) __asm__("FUN_00230328");
extern "C" CPad* GetPlayerPad(void) {
    return static_cast<CPad*>(GetPad(0));
}
#else
extern "C" void* FUN_00230328(void) {
    return GetPad(0);
}
#endif

#ifdef NON_MATCHING
void CPlayerPed::UpdatePartnerPed(void) {
    if (m_pPointGunAt != NULL) return;
    if (CGame_nastyGame == 0) return;
    if (m_nPedState == 0x37) return;
    if (IsPedInVehicle() != 0) return;
    s32 curWep = GetWeapon()->m_eWeaponType;
    if ((u32)curWep < 32 && ((1U << curWep) & 0x73000U)) return;

    f32 bestDot = 0.0f;
    CPed* bestPed = NULL;
    u16 count = m_nNumNearPeds;
    for (s32 i = 0; i < (s32)count; i++) {
        CPed* nearPed = m_apNearPeds[i];
        f32 dx = nearPed->m_matrix.pos.x - m_matrix.pos.x;
        f32 dy = nearPed->m_matrix.pos.y - m_matrix.pos.y;
        f32 dz = nearPed->m_matrix.pos.z - m_matrix.pos.z;
        f32 d2 = dx * dx + dy * dy + dz * dz;
        if (d2 < 2.25f) {
            if (nearPed->m_nPedState != 0x3A) {
                return;
            }
            f32 inv = rsqrtf_ee(d2);
            f32 dot = dx * inv * m_matrix.up.x + dy * inv * m_matrix.up.y + dz * inv * m_matrix.up.z;
            if (bestDot < dot) {
                bestDot = dot;
                bestPed = nearPed;
            }
        }
    }

    CPedHostInfo* host = GetPedHostInfo();
    if (host->m_pTarget == NULL) {
        if (bestPed != NULL) {
            GetPedHostInfo()->SetPartner(this, bestPed, 0);
            bestPed->GetPedHostInfo()->SetPartner(bestPed, this, 0);
        }
    } else {
        CPedHostInfo* host2 = GetPedHostInfo();
        if (host2->m_pTarget->IsPed()) {
            CPedHostInfo* host3 = GetPedHostInfo();
            CPed* partner = static_cast<CPed*>(host3->m_pTarget);
            if (partner->m_nPedState == 0x3A) {
                CPedHostInfo* partnerHost = partner->GetPedHostInfo();
                if (partnerHost->m_pTarget == this) {
                    partner->GetPedHostInfo()->SetPartner(partner, NULL, 0);
                    GetPedHostInfo()->SetPartner(this, NULL, 0);
                }
            }
        }
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00230348);
#endif

#ifdef NON_MATCHING
void CPlayerPed::ProcessControl(void) {
    FUN_002ed8e8(m_pPlayerData->m_aSubB0);
    if (m_nFlags & 0x8000000000000ULL) {
        return;
    }
    if (m_bPadCC9 == 0 || --m_bPadCC9 == 0) {
        m_nPlayerFlagsC74 = 0;
    }
    if (m_nWantedLevel > 0) {
        FUN_00238078(this);
    }
    FUN_00238bb0(this);

    CEntity* ground = m_pCurrentPhysSurface;
    if (ground != NULL && ground->IsVehicle() &&
        static_cast<CVehicle*>(ground)->m_vehType == 1) {
        bTryingToReachDryLand = true;
    } else if (((m_nRandomSeed + CTimer::m_FrameCounter) & 0xF) == 0) {
        CVectorPad pos = m_matrix.pos;
        CEntity* hit = static_cast<CEntity*>(CWorld_TestSphereAgainstWorld(7.0f, &pos, 0, 0, 1, 0, 0, 0, 0));
        if (hit != NULL && static_cast<CVehicle*>(hit)->m_vehType == 1) {
            bTryingToReachDryLand = true;
        } else {
            bTryingToReachDryLand = false;
        }
    }

    if (m_nPlayerFlagsCC8 & 0x10000000000ULL) {
        if ((s32)(m_nDrunkenness - 1) < 1) {
            m_nDrunkenness = 0;
            FUN_001ad600(&TheCamera.m_Blur);
            m_nPlayerFlagsCC8 &= ~0x10000000000ULL;
        } else {
            m_nDrunkenness--;
        }
    }
    if (m_nDrunkenness != 0) {
        FUN_001ad5e0((f32)m_nDrunkenness * 0.003921569f, &TheCamera.m_Blur);
    }

    FUN_001f4bf0(this);
    SetNearbyPedsToInteractWithPlayer();
    FUN_00230348(this);
    if ((m_nFlags >> 0x11) & 1) {
        return;
    }

    CPad* pad = static_cast<CPad*>(FUN_00230328());
    CWanted_Update(GetWanted());
    CEntity_PruneReferences(this);

    if (GetWeapon()->m_eWeaponType == 0x23) {
        CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(0x23));
        s32 animId = WeaponInfoHasFlag(weaponInfo, 0x200000) ? 0x37 : 0xD6;
        CAnimBlendAssociation* animAssoc = static_cast<CAnimBlendAssociation*>(
            CPed_GetAnimAssociation(this, m_pRwObject, animId));
        f32 spin = m_fGunSpinSpeed;
        if (animAssoc != NULL &&
            animAssoc->m_fCurrentTime - animAssoc->m_fTimeStep < weaponInfo->m_fAnimLoopEnd &&
            m_nPedState == 0x10) {
            if (spin < 0.45f) {
                spin += CTimer::ms_fTimeStep * 0.013f;
                m_fGunSpinSpeed = spin;
                if (spin > 0.45f) {
                    m_fGunSpinSpeed = 0.45f;
                }
            }
            if (FUN_00286148(pad) != 0 && GetWeapon()->m_nAmmoTotal > 0 &&
                weaponInfo->m_fAnimLoopStart <= animAssoc->m_fCurrentTime) {
                DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, m_audioEntityId, 0xBF);
            } else {
                DMAudio_PlayOneShot(m_fGunSpinSpeed * 2.2222223f, 1.0f, DMAudio,
                             m_audioEntityId, 0xC0);
            }
        } else if (spin > 0.0f) {
            if (spin >= 0.45f) {
                DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, m_audioEntityId, 0xC1);
            }
            f32 newSpin = m_fGunSpinSpeed - CTimer::ms_fTimeStep * 0.003f;
            m_fGunSpinSpeed = newSpin;
            if (newSpin < 0.0f) {
                m_fGunSpinSpeed = 0.0f;
            }
        }
    }

    if (GetWeapon()->m_eWeaponType == 0xB &&
        m_nPedState != 0x10 &&
        ::IsPedInVehicle(this) == 0) {
        CPedHostInfo* hostInfo = GetPedHostInfo();
        s32 pType = hostInfo->GetAnimGroupId();
        u8* typeInfo = FUN_00120d50(*(u8**)(gModelInfo + 8) + pType * 0x40, this);
        if ((f32)typeInfo[0x14] > 0.0f) {
            bool playedTargetSound = false;
            CPedHostInfo* info1 = GetPedHostInfo();
            if (info1->m_pTarget != NULL) {
                CPedHostInfo* info2 = GetPedHostInfo();
                CPedHostInfo* info3 = GetPedHostInfo();
                if (FUN_00125520(info2, info3->m_pTarget) != 0) {
                    DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, m_audioEntityId, 0x36);
                    playedTargetSound = true;
                }
            }
            if (!playedTargetSound) {
                DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, m_audioEntityId, 0x35);
            }
        } else {
            DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, m_audioEntityId, 0x34);
        }
    }

    if (::IsPedInVehicle(this) == 0 || m_pMyVehicle == NULL || m_pMyVehicle->m_vehType != 8) {
        s32 moveState = m_nMoveState;
        if (moveState == 4) {
            RestoreSprintEnergy(0.3f);
        } else if (moveState != 5) {
            RestoreSprintEnergy(1.0f);
        }
    }

    s32 state = m_nPedState;
    if (state == 0x3A) {
        ClearWeaponTarget(0);
        return;
    }
    if (state == 0x39) {
        ClearWeaponTarget(0);
        if (m_nDeathTime + 4000U < CTimer::m_snTimeInMilliseconds) {
            FUN_0020a818(this);
        }
        return;
    }
    if (state == 0x37 && m_objective != 0x10) {
        CVehicle* vehicle = m_pMyVehicle;
        if (vehicle == NULL) {
            return;
        }
        if (vehicle->m_vehType != 0 && vehicle->m_vehType != 4) {
            return;
        }
        if (static_cast<CAutomobile*>(vehicle)->m_damageManager.GetDoorStatus(2) != 2) {
            return;
        }
        CAnimBlendAssociation* animAssoc = static_cast<CAnimBlendAssociation*>(
            CPed_GetAnimAssociation(this, m_pRwObject, 0x4B));
        if (!(m_pMyVehicle->m_nDoorOpenFlags & 1)) {
            if (animAssoc == NULL) {
                animAssoc = static_cast<CAnimBlendAssociation*>(
                    CPed_GetAnimAssociation(this, m_pRwObject, 0x4C));
            }
            if (animAssoc == NULL) {
                if (pad == NULL ||
                    (CPad_GetAccelerate(pad) == 0.0f && CPad_GetSteeringLeftRight(pad) == 0.0f &&
                     CPad_GetBrake(pad) == 0.0f)) {
                    CVehicle* v = m_pMyVehicle;
                    v->m_nDoorOpenFlags |= 1;
                    s32 doorAnimId = v->m_bLowVehicle ? 0x4C : 0x4B;
                    CAnimBlendAssociation* doorAnim = static_cast<CAnimBlendAssociation*>(
                        CPed_AddAnimation(this, m_pRwObject, 0, doorAnimId));
                    CAnimBlendAssociation_SetFinishCallback(doorAnim, (void*)FinishExitVehicleCB, this);
                }
                return;
            }
        }
        if (animAssoc == NULL) {
            return;
        }
        CVehicle* v = m_pMyVehicle;
        if (v != NULL && !static_cast<tHandlingData*>(v->m_pHandlingData)->m_bNoDoors) {
            typedef void (*ProcessOpenDoorFn)(CVehicle*, f32, s32, s32);
            ((ProcessOpenDoorFn)((void**)v->m_vtable)[0x8C / 4])(
                v, animAssoc->m_fCurrentTime, 10, 0x4B);
        }
        return;
    }

    if (m_objective == 0) {
        ::SetMoveState(this, 1);
    }
    FUN_00237a00(this);
    if (m_nPedFlags0 & 0x2000ULL) {
        FUN_00237ab8(this, pad);
    }

    if (pad != NULL && FUN_00286180(pad) != 0) {
        s32 weaponType = GetWeapon()->m_eWeaponType;
        if (Using1stPersonWeaponMode(&TheCamera) == 0 && !m_bIsInWater) {
            if ((u32)(weaponType - 0x1E) < 2) {
                PlayFrontEndSound(DMAudio, 0x3B, 0);
            } else if (weaponType == 0x20) {
                PlayFrontEndSound(DMAudio, 0x3C, 0);
            }
        }
    }

    switch (m_nPedState) {
    case 0:
    case 1:
    case 8:
    case 9:
    case 0x10:
    case 0x11:
    case 0x16:
    case 0x24:
    case 0x32:
    case 0x33:
        if (!(m_nPlayerFlagsCC8 & 0x8000000000000ULL) && m_nPedState == 0x33) {
            s32 weaponType = GetWeapon()->m_eWeaponType;
            if ((weaponType == 0x18 || weaponType == 0x19 ||
                 weaponType == 0x1A || weaponType == 0x1B) &&
                (m_nPedFlags2 & 8)) {
                ::SetPedState(this, 0x32);
                StartFreeAim();
                m_nPlayerFlagsCC8 &= ~0x10000000000000ULL;
            }
        }
        if ((m_nPlayerFlagsCC8 & 0x18000000000000ULL) == 0x18000000000000ULL) {
            CVectorPad pos;
            CalculateFreeAimTarget(&pos);
            m_pAimDummy->SetPosn(pos.x, pos.y, pos.z);
            m_nPlayerFlagsCC8 &= ~0x10000000000000ULL;
        }
        if (m_attachedTo == NULL || (m_nPlayerFlagsCC8 & 0x20000000000000ULL)) {
            if (Using1stPersonWeaponMode(&TheCamera) != 0) {
                if (pad != NULL) PlayerControlSniper(pad);
            } else if (Using3rdPersonMouseCam(&TheCamera.Cams[0]) != 0) {
                if (pad != NULL) PlayerControl1stPersonRunAround(pad);
            } else if (m_nPedState == 0x11) {
                if (pad != NULL) {
                    CPedHostInfo* hostInfo = GetPedHostInfo();
                    if (FUN_0023ad18(this) == 0 && !((hostInfo->m_nFlags >> 10) & 1)) {
                        PlayerControlZelda(pad);
                    } else {
                        PlayerControlFighter(pad);
                    }
                }
            } else {
                s32 st = m_nPedState;
                if ((m_nPlayerFlagsCC8 & 0x8000000000000ULL) &&
                    (st == 0x16 || st == 0x10 || st == 0x33 || st == 0x32 ||
                     (st == 1 && (m_nPlayerFlagsCC8 & 0x20000000000000ULL) &&
                      m_attachedTo != NULL &&
                      (GetWeapon()->m_eWeaponState == 2 || GetWeapon()->m_eWeaponState == 0)))) {
                    if (pad != NULL) UpdateFreeAimDummy(pad);
                } else {
                    if (pad != NULL && st != 0x33) PlayerControlZelda(pad);
                }
            }
        }
        if (m_nPedState != 0x32) {
            if (::IsPedInControl(this) == 0) break;
            if (m_nPedState == 0x24) goto after_switch;
        }
        if (pad != NULL) {
            ProcessPlayerWeapon(pad);
            goto after_switch;
        }
        goto after_fire;

    case 6:
    case 0xB:
        goto handle_jump_fall;
    case 7: {
        CPed_GetSeekTarget(this);
        CEntity* seekTarget = static_cast<CEntity*>(CPed_GetSeekTarget(this));
        SetPedSeekPos(this, &seekTarget->m_matrix.pos);
    }
    handle_jump_fall: {
        s32 moveState = m_nMoveState;
        if (moveState == 4) {
            m_fMoveSpeed = 1.8f;
        } else if (moveState == 2 || moveState == 6) {
            m_fMoveSpeed = 1.0f;
        } else if (moveState == 5) {
            m_fMoveSpeed = 2.5f;
        } else {
            m_fMoveSpeed = 0.0f;
        }
        SetRealMoveAnim();
        if (FUN_00204c40(this) != 0) {
            CPed_RestorePreviousState(this);
            ::SetMoveState(this, 1);
        }
    }
        goto after_switch;

    case 0xC:
        if ((u32)(GetWeapon()->m_eWeaponType - 0x1E) < 2) {
            if (pad != NULL) PlayerControlSniper(pad);
        } else {
            if (pad != NULL) PlayerControlM16(pad);
        }
        if (::IsPedInControl(this) != 0) {
            if (pad != NULL) {
                ProcessPlayerWeapon(pad);
                goto after_switch;
            }
            goto after_fire;
        }
        break;

    case 0x18:
    case 0x19: {
        CVectorPad t1, t2;
        CPed_GetSeekPosition(&t1, this);
        f32 dx = t1.x - m_matrix.pos.x;
        CPed_GetSeekPosition(&t2, this);
        f32 dy = t2.y - m_matrix.pos.y;
        if (!(m_nPedFlags0 & 0x20000010000ULL)) {
            f32 dist = CVectorSqrt(dx * dx + dy * dy);
            m_fMoveSpeed = dist + dist;
            if (m_fMoveSpeed > 2.0f) {
                m_fMoveSpeed = 2.0f;
            }
        } else {
            m_fMoveSpeed = 0.0f;
        }
        if (pad != NULL && pad->DisablePlayerControls == 0) {
            bool pressed = false;
            if (FUN_002864a8(pad) != 0) {
                pressed = true;
            } else {
                bool lr = false;
                if (FUN_004776f0() == 0) {
                    lr = (pad->NewState.LeftStickX != 0 && pad->OldState.LeftStickX == 0);
                } else {
                    lr = (pad->NewState.DPadUp != 0 && pad->OldState.DPadUp == 0) ||
                         (pad->NewState.DPadDown != 0 && pad->OldState.DPadDown == 0);
                }
                bool ud = false;
                if (FUN_004776f0() == 0) {
                    ud = (pad->NewState.LeftStickY != 0 && pad->OldState.LeftStickY == 0);
                } else {
                    ud = (pad->NewState.DPadLeft != 0 && pad->OldState.DPadLeft == 0) ||
                         (pad->NewState.DPadRight != 0 && pad->OldState.DPadRight == 0);
                }
                if (lr || ud) {
                    pressed = true;
                }
            }
            if (pressed) {
                CPed_RestorePreviousState(this);
                if (m_objective == 0x11 || m_objective == 0x12) {
                    CPed_RestorePreviousObjective(this);
                }
            }
        }
        FUN_00233920(this, pad);
        SetRealMoveAnim();
    }
        goto after_switch;

    case 0x2B:
        if (pad != NULL) PlayerControlZelda(pad);
        if (bIsInTheAir) {
            CAnimBlendAssociation* animAssoc = static_cast<CAnimBlendAssociation*>(
                CPed_GetAnimAssociation(this, m_pRwObject, 0x88));
            if (animAssoc != NULL &&
                animAssoc->m_pHierarchy->m_fTotalTime <= animAssoc->m_fCurrentTime) {
                CPed_BlendAnimation(1.0f, this, m_pRwObject, 0, 0x8C);
            }
        }
        if (!(m_nPedFlags0 & 0x2000ULL)) return;
        break;

    case 0x2C:
        if (pad != NULL) {
            PlayerControlZelda(pad);
            goto after_switch;
        }
        goto after_fire;

    case 0x2D:
    case 0x2E:
    case 0x34:
    case 0x35:
    case 0x3B:
    case 0x3C:
    case 0x3D:
    case 0x3E:
    case 0x3F:
        ClearWeaponTarget(0);
        goto after_switch;

    case 0x41:
        if (m_nLastPedState == 0x3C && CPed_GetVehicleAnim(this) != 0) {
            FUN_00301500(this);
        }
    default:
        break;
    }

after_switch:
    if (pad != NULL && (FUN_001fda78(this) != 0 || m_nPedState == 0x32) &&
        m_nPedState != 0x24) {
        FUN_00237048(this, pad);
        CWeapon_Update(GetWeapon(), m_audioEntityId, this);
    }

after_fire:
    FUN_00237818(this);
    if (pad != NULL) {
        CCam* cam = &TheCamera.Cams[TheCamera.ActiveCam];
        if (cam->Mode == 4 && cam->DirectionWasLooking == 0) {
            m_lookTimer = 0;
            f32 ang = (-cam->Front.x == 0.0f && cam->Front.y == 0.0f)
                ? 0.0f
                : CVectorAtan2(-cam->Front.x, cam->Front.y);
            f32 targetRot = NormaliseAngle(ang);
            s32 state = m_nPedState;
            f32 diff = targetRot - m_fRotationCur;
            if (diff < 0.0f) diff = -diff;
            if (state == 0x10 || state == 0x11 || state == 0x3D || state == 0x3F) {
                CPed_ClearLookFlag(this);
            } else if (diff > 0.5235988f && diff < 5.759587f) {
                if (diff > 2.617994f && diff < 3.6651917f) {
                    f32 r1 = NormaliseAngle(m_fRotationCur - 2.617994f);
                    f32 r2 = NormaliseAngle(m_fRotationCur + 2.617994f);
                    f32 aim = m_fLookDirection;
                    f32 d1 = r1 - aim;
                    if (d1 < 0.0f) d1 = -d1;
                    f32 d2 = r2 - aim;
                    if (d2 < 0.0f) d2 = -d2;
                    targetRot = (aim == 999999.0f || d1 < d2) ? r1 : r2;
                }
                FUN_001f0cb0(targetRot, this, 1, 0, 0);
                s32 steps = FloatToInt(CTimer::ms_fTimeStep * 20.0f);
                CPed_SetLookTimer(this, FloatToInt((f32)steps * 5.0f));
            } else {
                CPed_ClearLookFlag(this);
            }
        }
    }

    if (m_nMoveState == 5 && (m_nPedFlags0 & 0x10)) {
        CPed_ClearLookFlag(this);
        CPed_SetLookTimer(this, 0xFA);
    }

    f32 vx = m_vecFrictionMoveSpeed.x;
    f32 vy = m_vecFrictionMoveSpeed.y;
    if (CVectorSqrt(vx * vx + vy * vy) < 0.1f) {
        if (m_nSpeedTimer == 0) {
            m_nSpeedTimer = CTimer::m_snTimeInMilliseconds + 500;
        } else if (m_nSpeedTimer < CTimer::m_snTimeInMilliseconds) {
            m_nPlayerFlagsCC8 |= 0x40000000000ULL;
        }
    } else {
        m_nSpeedTimer = 0;
        m_nPlayerFlagsCC8 &= ~0x40000000000ULL;
    }

    if (D_00486F78 != 0 && this == static_cast<CPed*>(FindPlayerPed())) {
        if (FUN_002864a8(GetPad(0)) == 0) {
            D_00486F78 = 0;
        }
    }

    s32 curState = m_nPedState;
    if (curState == 0xC || GetWeapon()->m_eWeaponState == 1 || curState == 0x10) {
        m_nPadDownPressedInMilliseconds = CTimer::m_snTimeInMilliseconds;
    }
    if (!(m_nFlags & 0x80000ULL)) {
        CEntity_UpdateRpHAnim(this);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00230640);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CPlayerPed::ReApplyMoveAnims(void) {
    s32 anims[6];
    for (s32 i = 0; i < 6; i++) {
        anims[i] = D_004AD898[i];
    }
    for (s32 i = 0; i < 6; i++) {
        CAnimBlendAssociation* curMoveAssoc = static_cast<CAnimBlendAssociation*>(
            CPed_GetAnimAssociation(this, m_pRwObject, anims[i]));
        if (curMoveAssoc != NULL && (m_animGroup != 0 || anims[i] != 0x2C)) {
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            CAnimBlendAssociation* defAssoc = static_cast<CAnimBlendAssociation*>(
                FUN_00224f98(gAnimManager, m_animGroup, anims[i]));
            const char* s1 = curMoveAssoc->m_pHierarchy->m_szName;
            const char* s2 = defAssoc->m_pHierarchy->m_szName;
            bool diff = false;
            while (*s1 != '\0') {
                if (*s1 != *s2) {
                    diff = true;
                    break;
                }
                s1++;
                s2++;
            }
            if (!diff && *s2 != '\0') diff = true;
            if (diff) {
                CAnimBlendAssociation* newMoveAssoc = static_cast<CAnimBlendAssociation*>(
                    CPed_AddAnimation(this, m_pRwObject, m_animGroup, anims[i]));
                newMoveAssoc->m_fBlendDelta = curMoveAssoc->m_fBlendDelta;
                newMoveAssoc->m_fBlendAmount = curMoveAssoc->m_fBlendAmount;
                curMoveAssoc->m_fBlendDelta = -1000.0f;
                curMoveAssoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00231a80);
#endif

#ifdef NON_MATCHING
void CPlayerPed::SetRealMoveAnim(void) {
    if (FUN_0023ae08(this) != 0) {
        return;
    }
    if (m_nPedFlags & 0x3800000000000000ULL) {
        m_fMoveSpeed = 0.0f;
        m_nMoveSpeedZeroTimer--;
    }

    u32 bSprintNotFinished = 0;
    CAnimBlendAssociation* walkAssoc = static_cast<CAnimBlendAssociation*>(
        CPed_GetAnimAssociation(this, m_pRwObject, 2));
    CAnimBlendAssociation* runAssoc = static_cast<CAnimBlendAssociation*>(
        CPed_GetAnimAssociation(this, m_pRwObject, 4));
    CAnimBlendAssociation* sprintAssoc = static_cast<CAnimBlendAssociation*>(
        CPed_GetAnimAssociation(this, m_pRwObject, 5));
    CAnimBlendAssociation* runStopAssoc = static_cast<CAnimBlendAssociation*>(
        CPed_GetAnimAssociation(this, m_pRwObject, 7));
    CAnimBlendAssociation* idleAssoc = static_cast<CAnimBlendAssociation*>(
        CPed_GetAnimAssociation(this, m_pRwObject, 6));
    if (runStopAssoc != NULL) {
        bSprintNotFinished = (runStopAssoc->m_nFlags & ASSOC_RUNNING) ^ 1;
    }
    if (idleAssoc == NULL) {
        idleAssoc = static_cast<CAnimBlendAssociation*>(
            CPed_GetAnimAssociation(this, m_pRwObject, 0x2C));
    }
    CAnimBlendAssociation* startWalkL = static_cast<CAnimBlendAssociation*>(
        CPed_GetAnimAssociation(this, m_pRwObject, 8));
    CAnimBlendAssociation* startWalkR = static_cast<CAnimBlendAssociation*>(
        CPed_GetAnimAssociation(this, m_pRwObject, 9));

    if (bResetWalkAnims) {
        if (walkAssoc != NULL) CAnimBlendAssociation_SetCurrentTime(0.0f, walkAssoc);
        if (runAssoc != NULL) CAnimBlendAssociation_SetCurrentTime(0.0f, runAssoc);
        if (sprintAssoc != NULL) CAnimBlendAssociation_SetCurrentTime(0.0f, sprintAssoc);
        bResetWalkAnims = false;
    }

    if (idleAssoc == NULL) {
        idleAssoc = static_cast<CAnimBlendAssociation*>(
            CPed_GetAnimAssociation(this, m_pRwObject, 0xC));
        if (idleAssoc == NULL) {
            idleAssoc = static_cast<CAnimBlendAssociation*>(
                CPed_GetAnimAssociation(this, m_pRwObject, 0xD9));
        }
    }

    s32 bMove = 0;
    if ((startWalkL == NULL || !(startWalkL->m_nFlags & ASSOC_RUNNING)) &&
        (startWalkR == NULL || !(startWalkR->m_nFlags & ASSOC_RUNNING))) {
        if ((startWalkL == NULL || startWalkL->m_fBlendDelta < 0.0f) &&
            (startWalkR == NULL || startWalkR->m_fBlendDelta < 0.0f)) {
            if (m_fMoveSpeed == 0.0f) {
                if (sprintAssoc == NULL) {
                    f32 stamina = m_fBreath;
                    if (idleAssoc == NULL) {
                        bool bTired = false;
                        if (stamina < 0.0f && !bIsAimingGun) {
                            CVectorPad pos = m_matrix.pos;
                            if (CWorld_TestSphereAgainstWorld(0.5f, &pos, 0, 1, 0, 0, 0, 0, 0) == NULL &&
                                !m_bIsInWater) {
                                bTired = (m_nPedState != 0x11);
                            }
                        }
                        if (bTired) {
                            idleAssoc = static_cast<CAnimBlendAssociation*>(
                                CPed_BlendAnimation(4.0f, this, m_pRwObject, 0, 0xC));
                        } else {
                            idleAssoc = static_cast<CAnimBlendAssociation*>(
                                CPed_BlendAnimation(4.0f, this, m_pRwObject, m_animGroup, 6));
                        }
                        m_nWaitTimer = CTimer::m_snTimeInMilliseconds +
                            static_cast<s32>((Mul64(GetRandomNumber(), 0x5DC) << 1) >> 32) + 0x9C4;
                        stamina = m_fBreath;
                    }
                    if (stamina > 0.0f || bIsAimingGun) {
                        if (idleAssoc->m_nAnimId == 0xC) {
                            idleAssoc = static_cast<CAnimBlendAssociation*>(
                                CPed_BlendAnimation(4.0f, this, m_pRwObject, m_animGroup, 6));
                            goto after_idle;
                        }
                    }
                    if (m_nPedState != 0x11) {
                        bool bTired = false;
                        if (stamina < 0.0f && !bIsAimingGun && idleAssoc->m_nAnimId != 0xC) {
                            CVectorPad pos = m_matrix.pos;
                            if (CWorld_TestSphereAgainstWorld(0.5f, &pos, 0, 1, 0, 0, 0, 0, 0) == NULL &&
                                !m_bIsInWater) {
                                bTired = true;
                            }
                        }
                        if (bTired) {
                            idleAssoc = static_cast<CAnimBlendAssociation*>(
                                CPed_BlendAnimation(4.0f, this, m_pRwObject, 0, 0xC));
                        } else {
                            s16 expectedId = m_bIsInWater ? 0xFA : 6;
                            if (idleAssoc->m_nAnimId != expectedId ||
                                (m_nPedState == 0x11 && idleAssoc->m_nAnimId != 0x2C)) {
                                idleAssoc = static_cast<CAnimBlendAssociation*>(
                                    CPed_BlendAnimation(4.0f, this, m_pRwObject, m_animGroup, 6));
                            }
                        }
                    }
                after_idle:
                    ::SetMoveState(this, 1);
                    if (runStopAssoc != NULL && runStopAssoc->m_fBlendDelta == 0.0f &&
                        runStopAssoc->m_fBlendAmount == 1.0f &&
                        idleAssoc != NULL && idleAssoc->m_fBlendAmount == 0.0f &&
                        idleAssoc->m_fBlendDelta == 0.0f) {
                        bMove = 1;
                    }
                } else {
                    bMove = 1;
                }
            } else {
                bMove = 1;
            }
        } else {
            if (startWalkL != NULL) {
                startWalkL->m_nFlags |= ASSOC_DELETEFADEDOUT;
                startWalkL->m_fBlendAmount = 1.0f;
                startWalkL->m_fBlendDelta = -8.0f;
            } else if (startWalkR != NULL) {
                startWalkR->m_nFlags |= ASSOC_DELETEFADEDOUT;
                startWalkR->m_fBlendAmount = 1.0f;
                startWalkR->m_fBlendDelta = -8.0f;
            }
            CPed_RestoreHeadingRate(this);
            if (idleAssoc == NULL) {
                bool bTired = false;
                if (m_fBreath < 0.0f && !bIsAimingGun) {
                    CVectorPad pos = m_matrix.pos;
                    if (CWorld_TestSphereAgainstWorld(0.5f, &pos, 0, 1, 0, 0, 0, 0, 0) == NULL &&
                        !m_bIsInWater) {
                        bTired = true;
                    }
                }
                if (bTired) {
                    idleAssoc = static_cast<CAnimBlendAssociation*>(
                        CPed_BlendAnimation(8.0f, this, m_pRwObject, 0, 0xC));
                } else {
                    idleAssoc = static_cast<CAnimBlendAssociation*>(
                        CPed_BlendAnimation(8.0f, this, m_pRwObject, m_animGroup, 6));
                }
                m_nWaitTimer = CTimer::m_snTimeInMilliseconds +
                    static_cast<s32>((Mul64(GetRandomNumber(), 0x5DC) << 1) >> 32) + 0x9C4;
            }
            idleAssoc->m_fBlendAmount = 0.0f;
            idleAssoc->m_fBlendDelta = 8.0f;
        }
    }

    if (bMove != 0) {
        if (idleAssoc != NULL) {
            if (runStopAssoc == NULL) {
                runStopAssoc = static_cast<CAnimBlendAssociation*>(
                    CPed_AddAnimation(this, m_pRwObject, m_animGroup, 7));
            } else {
                runStopAssoc->m_fBlendDelta = 0.0f;
                runStopAssoc->m_fBlendAmount = 1.0f;
            }
            if (walkAssoc != NULL) CAnimBlendAssociation_SetCurrentTime(0.0f, walkAssoc);
            if (runAssoc != NULL) CAnimBlendAssociation_SetCurrentTime(0.0f, runAssoc);
            FUN_0018ed00(idleAssoc);
            CAnimBlendAssociation* tired = static_cast<CAnimBlendAssociation*>(
                CPed_GetAnimAssociation(this, m_pRwObject, 0xC));
            if (tired != NULL ||
                (tired = static_cast<CAnimBlendAssociation*>(
                    CPed_GetAnimAssociation(this, m_pRwObject, 0xD9))) != NULL) {
                FUN_0018ed00(tired);
            }
            if (sprintAssoc != NULL) {
                FUN_0018e610(sprintAssoc, 3);
                sprintAssoc = NULL;
            }
            ::SetMoveState(this, 2);
        }
        if (startWalkL != NULL) {
            FUN_0018e610(startWalkL, 3);
            CPed_RestoreHeadingRate(this);
        }
        if (startWalkR != NULL) {
            FUN_0018e610(startWalkR, 3);
            CPed_RestoreHeadingRate(this);
        }
        if (walkAssoc == NULL) {
            walkAssoc = static_cast<CAnimBlendAssociation*>(
                CPed_AddAnimation(this, m_pRwObject, m_animGroup, 2));
            walkAssoc->m_fBlendAmount = 0.0f;
        }
        if (runAssoc == NULL) {
            runAssoc = static_cast<CAnimBlendAssociation*>(
                CPed_AddAnimation(this, m_pRwObject, m_animGroup, 4));
            runAssoc->m_fBlendAmount = 0.0f;
        }
        if (bSprintNotFinished == 0) {
            if (runStopAssoc != NULL) {
                FUN_0018e610(runStopAssoc, 3);
            }
            runStopAssoc = NULL;
            walkAssoc->m_nFlags |= ASSOC_RUNNING;
            runAssoc->m_nFlags |= ASSOC_RUNNING;
        }
        if (m_nMoveState == 5) {
            if (m_fBreath < 0.0f &&
                (m_fBreath <= -100.0f || sprintAssoc == NULL || sprintAssoc->m_fBlendDelta < 0.0f)) {
                ::SetMoveState(this, 1);
            }
            if (runStopAssoc != NULL) {
                ::SetMoveState(this, 1);
            }
        }
        if (sprintAssoc != NULL) {
            if (m_nMoveState == 5 && m_fMoveSpeed >= 0.4f) {
                goto handle_run_stop;
            }
            f32 blend = sprintAssoc->m_fBlendAmount;
            if (blend == 0.0f) {
                sprintAssoc->m_fBlendDelta = -1000.0f;
                sprintAssoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
            } else {
                if (sprintAssoc->m_fBlendDelta < 0.0f && blend < 0.8f) {
                    if (m_fMoveSpeed < 1.0f) {
                        sprintAssoc->m_fBlendDelta = -8.0f;
                        runAssoc->m_fBlendDelta = 8.0f;
                    }
                    goto after_anim_update;
                }
                if (m_fMoveSpeed < 0.4f) {
                    s32 stopId;
                    if (sprintAssoc->GetProgress() < 0.5f) {
                        stopId = 8;
                    } else {
                        stopId = 9;
                    }
                    CAnimBlendAssociation* stopAssoc = static_cast<CAnimBlendAssociation*>(
                        CPed_AddAnimation(this, m_pRwObject, 0, stopId));
                    stopAssoc->m_fBlendAmount = 1.0f;
                    FUN_0018ecd0(stopAssoc, (void*)RestoreHeadingRateCB, this);
                    m_headingRate = 0.0f;
                    sprintAssoc->m_fBlendDelta = -1000.0f;
                    sprintAssoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
                    walkAssoc->m_nFlags &= ~ASSOC_RUNNING;
                    runAssoc->m_nFlags &= ~ASSOC_RUNNING;
                    walkAssoc->m_fBlendAmount = 0.0f;
                    runAssoc->m_fBlendAmount = 0.0f;
                    walkAssoc->m_fBlendDelta = 0.0f;
                    runAssoc->m_fBlendDelta = 0.0f;
                } else if (sprintAssoc->m_fBlendDelta >= 0.0f) {
                    sprintAssoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
                    sprintAssoc->m_fBlendDelta = -1.0f;
                    runAssoc->m_fBlendDelta = 1.0f;
                }
            }
        } else {
        handle_run_stop:
            if (runStopAssoc == NULL) {
                if (m_nMoveState == 5) {
                    if (sprintAssoc == NULL) {
                        walkAssoc->m_fBlendAmount = 0.0f;
                        runAssoc->m_fBlendAmount = 1.0f;
                        sprintAssoc = static_cast<CAnimBlendAssociation*>(
                            CPed_BlendAnimation(2.0f, this, m_pRwObject, m_animGroup, 5));
                    } else if (sprintAssoc->m_fBlendDelta < 0.0f) {
                        sprintAssoc->m_fBlendDelta = 2.0f;
                        runAssoc->m_fBlendDelta = -2.0f;
                    }
                    UseSprintEnergy();
                    goto after_anim_update;
                }
                f32 speed = m_fMoveSpeed;
                s32 moveState;
                if (speed < 1.0f) {
                    walkAssoc->m_fBlendAmount = 1.0f;
                    runAssoc->m_fBlendAmount = 0.0f;
                    moveState = 2;
                } else if (speed >= 2.0f) {
                    walkAssoc->m_fBlendAmount = 0.0f;
                    runAssoc->m_fBlendAmount = 1.0f;
                    walkAssoc->m_fBlendDelta = 0.0f;
                    runAssoc->m_fBlendDelta = 0.0f;
                    ::SetMoveState(this, 4);
                    goto after_anim_update;
                } else {
                    walkAssoc->m_fBlendAmount = 2.0f - speed;
                    runAssoc->m_fBlendAmount = speed - 1.0f;
                    moveState = 4;
                }
                walkAssoc->m_fBlendDelta = 0.0f;
                runAssoc->m_fBlendDelta = 0.0f;
                ::SetMoveState(this, moveState);
            } else {
                walkAssoc->m_nFlags &= ~ASSOC_RUNNING;
                runAssoc->m_nFlags &= ~ASSOC_RUNNING;
                walkAssoc->m_fBlendAmount = 0.0f;
                runAssoc->m_fBlendAmount = 0.0f;
            }
        }
    }

after_anim_update:
    if (!m_bAdrenalineActive) {
        if (sprintAssoc != NULL) {
            if (TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_FIXED) {
                sprintAssoc->m_fSpeed = 0.7f;
            } else {
                sprintAssoc->m_fSpeed = 1.0f;
            }
        }
    } else if (m_nAdrenalineTime < CTimer::m_snTimeInMilliseconds) {
        m_bAdrenalineActive = false;
        CTimer::ms_fTimeScale = 1.0f;
        if (runStopAssoc != NULL) runStopAssoc->m_fSpeed = 1.0f;
        if (walkAssoc != NULL) walkAssoc->m_fSpeed = 1.0f;
        if (runAssoc != NULL) runAssoc->m_fSpeed = 1.0f;
        if (sprintAssoc != NULL) sprintAssoc->m_fSpeed = 1.0f;
    } else {
        CTimer::ms_fTimeScale = 0.33333334f;
        if (runStopAssoc != NULL) runStopAssoc->m_fSpeed = 2.0f;
        if (walkAssoc != NULL) walkAssoc->m_fSpeed = 2.0f;
        if (runAssoc != NULL) runAssoc->m_fSpeed = 2.0f;
        if (sprintAssoc != NULL) sprintAssoc->m_fSpeed = 2.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00231c20);
#endif

#ifdef NON_MATCHING
void CPlayerPed::UseSprintEnergy(void) {
    CPlayerInfo* players = reinterpret_cast<CPlayerInfo*>(gPlayers);
    if (m_fBreath > -100.0f) {
        if (players[PlayerInFocus].m_bInfiniteSprint == 0 && !m_bAdrenalineActive) {
            m_fBreath -= CTimer::ms_fTimeStep * 0.5f;
            m_fStaminaProgress += CTimer::ms_fTimeStep * 0.5f;
        }
    }
    if (m_fStaminaProgress >= 500.0f) {
        m_fStaminaProgress = 0.0f;
        if (m_fMaxBreath < 2000.0f) {
            m_fMaxBreath += 10.0f;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00232a40);
#endif

#ifdef NON_MATCHING
void CPlayerPed::RestoreSprintEnergy(f32 restoreSpeed) {
    if (D_00481CD8 != 0) {
        restoreSpeed = restoreSpeed / ((f32)D_00481CD8 * 5.0f);
    }
    if (m_fBreath < m_fMaxBreath) {
        m_fBreath += restoreSpeed * CTimer::ms_fTimeStep * 0.5f;
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00232b28);
#endif

#ifdef NON_MATCHING
f32 CPlayerPed::DoWeaponSmoothSpray(void) {
    if (m_nPedState == 0x10 && m_pPointGunAt == NULL) {
        s32 weaponType = GetWeapon()->m_eWeaponType;
        CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(weaponType));
        switch (weaponType) {
        case 3:
        case 4:
        case 6:
            if ((WeaponInfoHasFlag(weaponInfo, 0x2000) ? 0xD7 : (WeaponInfoHasFlag(weaponInfo, 0x80000) ? 0xDA : 0)) != 0 &&
                CPed_GetAnimAssociation(this, m_pRwObject,
                    WeaponInfoHasFlag(weaponInfo, 0x2000) ? 0xD7 : (WeaponInfoHasFlag(weaponInfo, 0x80000) ? 0xDA : 0)) != NULL) {
                return 0.01785f;
            }
            return -1.0f;
        case 0xB:
            if ((WeaponInfoHasFlag(weaponInfo, 0x100000) ? 0xD8 : 0) != 0 &&
                CPed_GetAnimAssociation(this, m_pRwObject,
                    WeaponInfoHasFlag(weaponInfo, 0x100000) ? 0xD8 : 0) != NULL) {
                return 0.02454369f;
            }
            if ((WeaponInfoHasFlag(weaponInfo, 0x2000) ? 0xD7 : (WeaponInfoHasFlag(weaponInfo, 0x80000) ? 0xDA : 0)) != 0 &&
                CPed_GetAnimAssociation(this, m_pRwObject,
                    WeaponInfoHasFlag(weaponInfo, 0x2000) ? 0xD7 : (WeaponInfoHasFlag(weaponInfo, 0x80000) ? 0xDA : 0)) != NULL) {
                return 0.01785f;
            }
            return 0.03926991f;
        case 0x21:
            return 0.03926991f;
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x19:
        case 0x1B:
        case 0x1C:
        case 0x1D:
            return 0.02805f;
        case 0x22:
        case 0x23:
        case 0x25:
            return 0.01785f;
        default:
            return -1.0f;
        }
    }
    if (bIsDucking) {
        return 0.02805f;
    }
    return -1.0f;
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00232b90);
#endif

#ifdef NON_MATCHING
void CPlayerPed::PlayerControlZelda(CPad* pad) {
    bool bSmoothSprayWithoutMove = false;
    f32 smoothSprayRate = DoWeaponSmoothSpray();
    f32 camOrientation = TheCamera_Orientation;
    f32 leftRight = (f32)FUN_00285690(pad);
    f32 upDown = (f32)FUN_002857e8(pad);

    if (MovementDisabledBecauseOfTargeting()) {
        leftRight = 0.0f;
        upDown = 0.0f;
    }

    f32 padMove;
    if (smoothSprayRate > 0.0f && upDown > 0.0f) {
        padMove = 0.0f;
        bSmoothSprayWithoutMove = true;
    } else {
        padMove = CVectorSqrt(leftRight * leftRight + upDown * upDown) * 0.016666668f;
    }

    if (padMove > 0.0f || bSmoothSprayWithoutMove) {
        if (m_nPedFlags & 0x4000000000000ULL) {
            m_nPedFlags &= ~0x4000000000000ULL;
            return;
        }
        f32 padHeading = CVectorAtan2(-leftRight, -upDown);
        f32 neededTurn = NormaliseAngle(padHeading - camOrientation);
        if (smoothSprayRate > 0.0f) {
            m_fRotationDest = m_fRotationCur - leftRight * smoothSprayRate * 0.0078125f * CTimer::ms_fTimeStep;
        } else {
            m_fRotationDest = neededTurn;
        }
        f32 maxAcc = CTimer::ms_fTimeStep * 0.07f;
        if (maxAcc < padMove - m_fMoveSpeed) {
            m_fMoveSpeed += maxAcc;
        } else {
            m_fMoveSpeed = padMove;
        }
    } else {
        m_fMoveSpeed = 0.0f;
    }

    if (m_nPedState == 0x2B || m_nPedState == 0x2C) {
        if (!bIsInTheAir) {
            if (bIsLanding) {
                m_fMoveSpeed = 0.0f;
            }
        } else if (m_bFlag9 && !bHitSteepSlope &&
                   (!bHitSomethingLastFrame || DamageNormal().z > 0.6f) &&
                   m_fDistanceTravelled < CTimer::ms_fTimeStep * 0.02f) {
            CVectorPad& speed = m_vecFrictionMoveSpeed;
            if (speed.x * speed.x + speed.y * speed.y + speed.z * speed.z < 0.010000001f) {
                f32 s = GameSin(m_fRotationCur * 0.9999956f);
                f32 c = GameCos(m_fRotationCur * 0.9999956f);
                ApplyMoveForce(-s * 3.0f, c * 3.0f, 0.05f);
            }
        }
    }

    if (m_nPedState == 0x24) {
        SetRealMoveAnim();
    } else {
        FUN_00233920(this, pad);
        if (FUN_0023ad18(this) == 0 && FUN_00123578(gModelInfo, this) != 0) {
            SetRealMoveAnim();
        }
        ProcessJumpOrEvade(pad);
        f32 minVx = (-2100.0f - m_matrix.pos.x) * 0.01f;
        f32 maxVx = (1550.0f - m_matrix.pos.x) * 0.01f;
        f32 minVy = (-1900.0f - m_matrix.pos.y) * 0.01f;
        f32 maxVy = (1900.0f - m_matrix.pos.y) * 0.01f;
        f32 vx = m_vecFrictionMoveSpeed.x;
        f32 vy = m_vecFrictionMoveSpeed.y;
        if (vx > maxVx) vx = maxVx;
        if (vx < minVx) vx = minVx;
        if (vy > maxVy) vy = maxVy;
        if (vy < minVy) vy = minVy;
        CVectorPad clamped;
        clamped.x = vx;
        clamped.y = vy;
        clamped.z = m_vecFrictionMoveSpeed.z;
        clamped.pad = m_vecFrictionMoveSpeed.pad;
        SetFrictionMoveSpeed(clamped);
        if (m_nPedState == 1) {
            PlayIdleAnimations(pad);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00232de8);
#endif

#ifdef NON_MATCHING
void CPlayerPed::ProcessJumpOrEvade(CPad* pad) {
    if ((m_nPlayerFlagsCC8 & 0x8000000000000ULL) || m_nPedState == 0x11) {
        return;
    }
    bool wasInWater = m_bIsInWater;
    if (bIsInTheAir) {
        return;
    }
    CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(GetWeapon()->m_eWeaponType));
    if (weaponInfo->IsFlagSet(0x200) && !m_bIsInWater) {
        return;
    }
    if (FUN_00286050(pad) == 0) {
        return;
    }
    s32 state = m_nPedState;
    if (state == 0x2B || state == 0x2C) {
        return;
    }

    CPed_ResetAimState(this);
    ClearWeaponTarget(0);
    if (m_bPadCC9 != 0 && m_nPlayerFlagsC74 != 0) {
        FUN_00209cd0(this, m_nPlayerFlagsC74, 1);
        m_nPlayerFlagsC74 = 0;
        m_bPadCC9 = 0;
    } else {
        s32 out[8];
        bool ok = true;
        if (wasInWater) {
            FUN_002159e8(this, out);
            if (out[0] == 0) {
                ok = false;
            }
        }
        if (ok) {
            FUN_00212290(this);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00233278);
#endif

#ifdef NON_MATCHING
void CPlayerPed::PlayIdleAnimations(CPad* pad) {
    if (TheCamera_m_WideScreenOn != 0 || bIsDucking) {
        pad->m_nLastInputTime = CTimer::GetTimeInMilliseconds();
        return;
    }

    s32 anims[5][2];
    for (s32 i = 0; i < 5; i++) {
        anims[i][0] = D_004AD940[i * 2];
        anims[i][1] = D_004AD940[i * 2 + 1];
    }
    if (gAnimManager == NULL) {
        CAnimManager_Alloc();
    }
    CAnimBlock* animBlock = gAnimManager->GetAnimBlock(D_00486F70);
    s32 idleTime = FUN_002838e8(pad);
    s32 weaponType = GetWeapon()->m_eWeaponType;
    bool bHasIdleAnim = false;
    if (idleTime >= 0x7531 &&
        (weaponType < 2 || weaponType == 0xC || weaponType == 0xD || weaponType == 0xE)) {
        CStreaming_RequestModelType2(D_00486F70, 1);
        if (animBlock->m_bLoaded == 0) {
            return;
        }
        CAnimBlendAssociation* assoc = AnimPlugin_GetAnimDataFirstWord(m_pRwObject);
        while (assoc != NULL) {
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            u32 hierarchyAddr = reinterpret_cast<u32>(assoc->m_pHierarchy);
            u32 baseAddr = reinterpret_cast<u32>(gAnimManager->m_pData->m_pAnimations);
            s32 id = (s32)(hierarchyAddr - baseAddr) / 0x28;
            if (id >= animBlock->m_firstIndex && id < animBlock->m_firstIndex + animBlock->m_numAnims) {
                bHasIdleAnim = true;
                break;
            }
            assoc = assoc->m_pNext;
        }
        if (bHasIdleAnim) {
            return;
        }
        if (bIsLooking || bIsRestoringLook) {
            return;
        }
        if (idleTime - D_00486F84 < 0x61A9) {
            return;
        }
        if (m_bIsInWater) {
            D_00486F84 = idleTime;
            return;
        }
        s32 idx = 0;
        for (s32 tries = 0; tries <= 10; tries++) {
            idx = (s32)((Mul64(GetRandomNumber(), 5) << 1) >> 32);
            if (D_00486F88 != idx) {
                break;
            }
        }
        CAnimBlendAssociation* newAssoc = static_cast<CAnimBlendAssociation*>(
            CPed_BlendAnimation(8.0f, this, m_pRwObject, anims[idx][1], anims[idx][0]));
        newAssoc->m_nFlags |= ASSOC_IDLE;
        D_00486F84 = idleTime;
        D_00486F88 = idx;
        return;
    }
    if (animBlock->m_bLoaded == 0) {
        D_00486F84 = 0;
    } else {
        CAnimBlendAssociation* assoc = AnimPlugin_GetAnimDataFirstWord(m_pRwObject);
        while (assoc != NULL) {
            if (assoc->m_nFlags & ASSOC_IDLE) {
                assoc->m_fBlendDelta = -8.0f;
                bHasIdleAnim = true;
            }
            assoc = assoc->m_pNext;
        }
        if (!bHasIdleAnim) {
            CStreaming_RemoveModelType2(D_00486F70);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002333c0);
#endif

#ifdef NON_MATCHING
void CPlayerPed::PlayerControlFighter(CPad* pad) {
    f32 sx = (f32)FUN_00285690(pad);
    f32 sy = (f32)FUN_002857e8(pad);
    f32 ang = CGeneral_GetAngleBetweenPoints(0.0f, 0.0f, -sx, sy);
    f32 mag = CVectorSqrt(sx * sx + sy * sy);
    if (mag > 0.0f) {
        m_fRotationDest = ang * 0.017453294f - TheCamera_Orientation;
        if (FUN_00286580(pad) != 0 && mag > 60.0f) {
            bIsAttacking = false;
        }
    }

    CPedHostInfo* hostInfo = GetPedHostInfo();
    u32 pedType = (u32)hostInfo->GetAnimGroupId();
    if (pedType == gModelInfo[0x1C]) {
        CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(
            GetWeaponInfoForType(GetWeapon()->m_eWeaponType));
        if ((!weaponInfo->IsFlagSet(0x200) || m_bIsInWater) && FUN_00286050(pad) != 0) {
            if (m_bPadCC9 != 0 && m_nPlayerFlagsC74 != 0) {
                FUN_00209cd0(this, m_nPlayerFlagsC74, 1);
                m_nPlayerFlagsC74 = 0;
                m_bPadCC9 = 0;
                return;
            }
            s32 out[8];
            bool ok = true;
            if (m_bIsInWater) {
                FUN_002159e8(this, out);
                if (out[0] == 0) {
                    ok = false;
                }
            }
            if (ok) {
                FUN_00212290(this);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00233728);
#endif

#ifdef NON_MATCHING
void CPlayerPed::CheckPlayerJump(CPad* pad) {
    CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(
        GetWeaponInfoForType(m_Weapons[m_nActiveWeaponSlot].m_eWeaponType));
    if (!weaponInfo->IsFlagSet(0x200) && FUN_00286580(pad) != 0) {
        CPhysical* surface = static_cast<CPhysical*>(m_pCurrentPhysSurface);
        if (surface != NULL &&
            (surface->m_nPhysicalFlags & 0xC00000000ULL) == 0x400000000ULL) {
            return;
        }
        if (!(m_nPedFlags2 & 0x80ULL)) {
            ::SetMoveState(this, 5);
        }
    }
}
#else
extern "C" void FUN_00233920(void* ped, void* pad) {
    u8* p = (u8*)ped;
    u32* wInfo = (u32*)GetWeaponInfoForType(*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578));
    if (!(*wInfo & 0x200) && FUN_00286580(pad) != 0) {
        u8* ground = *(u8**)(p + 0x514);
        if (ground != NULL && (*(u64*)(ground + 0xE8) & 0xC00000000ULL) == 0x400000000ULL) {
            return;
        }
        if (!(*(u64*)(p + 0x1D8) & 0x80ULL)) {
            ::SetMoveState(ped, 5);
        }
    }
}
#endif

asm(".balign 8\n");
#ifdef NON_MATCHING
void CPlayerPed::PlayerControl1stPersonRunAround(CPad* pad) {
    f32 camOrientation = TheCamera_Orientation;
    f32 sx = (f32)FUN_00285690(pad);
    f32 sy = (f32)FUN_002857e8(pad);
    f32 moveSpeed = CVectorSqrt(sx * sx + sy * sy) * 0.016666668f;
    if (moveSpeed > 0.0f) {
        m_fRotationDest = NormaliseAngle(-camOrientation);
        f32 maxAcc = ms_fTimeStep * 0.07f;
        if (maxAcc < moveSpeed - m_fMoveSpeed) {
            m_fMoveSpeed += maxAcc;
        } else {
            m_fMoveSpeed = moveSpeed;
        }
    } else {
        m_fMoveSpeed = 0.0f;
    }

    if (m_nPedState == 0x2B || m_nPedState == 0x2C) {
        if (!bIsInTheAir) {
            if (bIsLanding) {
                m_fMoveSpeed = 0.0f;
            }
        } else if (m_bFlag9 && !bHitSteepSlope &&
                   (!bHitSomethingLastFrame || DamageNormal().z > 0.6f) &&
                   m_fDistanceTravelled < ms_fTimeStep * 0.02f) {
            CVectorPad& speed = m_vecFrictionMoveSpeed;
            if (speed.x * speed.x + speed.y * speed.y + speed.z * speed.z < 0.010000001f) {
                f32 s = GameSin(m_fRotationCur * 0.9999956f);
                f32 c = GameCos(m_fRotationCur * 0.9999956f);
                ApplyMoveForce(-s * 3.0f, c * 3.0f, 0.05f);
            }
        }
    }

    FUN_00233920(this, pad);
    if (m_nPedState != 0x11 && FUN_00123578(gModelInfo, this) != 0) {
        SetRealMoveAnim();
    }
    ProcessJumpOrEvade(pad);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002339d0);
#endif

#ifdef NON_MATCHING
void CPlayerPed::PlayerControlSniper(CPad* pad) {
    FUN_00237048(this, pad);
    if (FUN_00286578(pad) != 0) {
        if (!bIsDucking) {
            if (m_nMoveState != 5) {
                bCrouchWhenShooting = true;
                CPed_SetDuck(this, 60000, 1);
            }
        }
    }
    if (bIsDucking) {
        if (FUN_00286578(pad) != 0 || m_nMoveState == 5) {
            CPed_ClearDuck(this, 1);
            bCrouchWhenShooting = false;
        }
    }
    if (FUN_002864a8(pad) == 0 && m_attachedTo == NULL &&
        !(m_nPlayerFlagsCC8 & 0x20000000000000ULL)) {
        CPed_RestorePreviousState(this);
        CCamera_ClearPlayerWeaponMode(D_006F44D0);
        return;
    }

    CWeapon* weapon = GetWeapon();
    s32 weaponType = weapon->m_eWeaponType;
    if (weaponType == 0x27) {
        return;
    }
    s32 delay = (weaponType == 0x1F) ? 0x14D : 0x10A;

    if (FUN_00286180(pad) != 0 && weapon->m_nTimer < m_snTimeInMilliseconds &&
        FUN_002d0320(weapon) != 0) {
        CVectorPad firePos[3];
        firePos[0].x = m_matrix.at.x * 0.6f + m_matrix.pos.x;
        firePos[0].y = m_matrix.at.y * 0.6f + m_matrix.pos.y;
        firePos[0].z = m_matrix.at.z * 0.6f + m_matrix.pos.z;
        firePos[1] = firePos[0];
        firePos[2] = firePos[0];
        CWeapon_Fire(weapon, this, firePos);
        m_nPadDownPressedInMilliseconds = m_snTimeInMilliseconds;
    } else {
        u32 now = m_snTimeInMilliseconds;
        u32 nextShot = (u32)((s32)m_nPadDownPressedInMilliseconds + delay);
        if (nextShot < now &&
            now - (u32)FloatToInt(ms_fTimeStep * 20.0f) < nextShot) {
            DMAudio_PlayOneShot((f32)weapon->m_eWeaponType, 1.0f, DMAudio, m_audioEntityId, 0x39);
        } else if (FUN_00286180(pad) != 0 && weapon->m_nTimer < m_snTimeInMilliseconds &&
                   FUN_002d0320(weapon) == 0) {
            PlayFrontEndSound(DMAudio, 0x3B, 0);
        }
    }
    CWeapon_Update(weapon, m_audioEntityId, NULL);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00233c80);
#endif

#ifdef NON_MATCHING
void CPlayerPed::PlayerControlM16(CPad* pad) {
    FUN_00237048(this, pad);
    if (FUN_00286578(pad) != 0) {
        if (!bIsDucking) {
            if (m_nMoveState != 5) {
                bCrouchWhenShooting = true;
                CPed_SetDuck(this, 60000, 1);
            }
        }
    }
    if (bIsDucking) {
        if (FUN_00286578(pad) != 0 || m_nMoveState == 5) {
            CPed_ClearDuck(this, 1);
            bCrouchWhenShooting = false;
        }
    }
    if (FUN_002864a8(pad) == 0 && m_attachedTo == NULL &&
        !(m_nPlayerFlagsCC8 & 0x20000000000000ULL)) {
        CPed_RestorePreviousState(this);
        CCamera_ClearPlayerWeaponMode(D_006F44D0);
    }

    CWeapon* weapon = GetWeapon();
    if (weapon->m_eWeaponType == 0x27) {
        return;
    }

    u32 now = m_snTimeInMilliseconds;
    if (FUN_00286148(pad) != 0 && weapon->m_nTimer < now) {
        if (weapon->m_eWeaponState != 3) {
            CPedHostInfo* hostInfo = GetPedHostInfo();
            if (!((hostInfo->m_nFlags >> 9) & 1) && FUN_00125f78(GetPedHostInfo()) == 0) {
                CPedHostInfo* hostInfo2 = GetPedHostInfo();
                s32 pedType = hostInfo2->GetAnimGroupId();
                CPedAnimGroupInfo* animGroupInfo =
                    reinterpret_cast<CPedAnimGroupInfo*>(*(u8**)(gModelInfo + 8)) + pedType;
                if (!((animGroupInfo->m_nFlags >> 34) & 1) &&
                    m_nPedState != 0x2D && m_nPedState != 0x2E) {
                    CVectorPad firePos[3];
                    firePos[0].x = m_matrix.at.x * 0.6f + m_matrix.pos.x;
                    firePos[0].y = m_matrix.at.y * 0.6f + m_matrix.pos.y;
                    firePos[0].z = m_matrix.at.z * 0.6f + m_matrix.pos.z;
                    firePos[1] = firePos[0];
                    firePos[2] = firePos[0];
                    CWeapon_Fire(weapon, this, firePos);
                    m_nPadDownPressedInMilliseconds = m_snTimeInMilliseconds;
                    goto done;
                }
            }
        }
        PlayFrontEndSound(DMAudio, 0x3B, 0);
        CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(
            GetWeaponInfoForType(weapon->m_eWeaponType));
        weapon->m_nTimer = m_snTimeInMilliseconds + weaponInfo->m_nFiringRate;
    } else if (weapon->m_nTimer < now &&
               now - (u32)FloatToInt(ms_fTimeStep * 20.0f) < weapon->m_nTimer &&
               weapon->m_eWeaponState != 3) {
        DMAudio_PlayOneShot((f32)weapon->m_eWeaponType, 1.0f, DMAudio, m_audioEntityId, 0x39);
    }
done:
    CWeapon_Update(weapon, m_audioEntityId, NULL);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00233ff0);
#endif

#ifdef NON_MATCHING
void CPlayerPed::UpdateFreeAimDummy(CPad* pad) {
    const u64 kPlayerFlagFreeAim = 0x8000000000000ULL;
    const u64 kPlayerFlagForcedFreeAim = 0x20000000000000ULL;

    f32 lookX = (f32)FUN_00286928(pad);
    f32 lookY = (f32)FUN_00286a20(pad);
    f32 minPitch = 50.0f;
    f32 maxPitch = 110.0f;

    CVehicle* lockTarget = m_pMyVehicle;
    bool bLockedVeh = (m_nPlayerFlagsCC8 & kPlayerFlagFreeAim) != 0 &&
                      lockTarget != NULL && IsPedInVehicle() != 0;
    if (bLockedVeh) {
        lookX *= 1.5f;
        const CVectorPad& targetPos = lockTarget->m_matrix.pos;
        f32 dx = targetPos.x - m_vecAimCarPos.x;
        f32 dy = targetPos.y - m_vecAimCarPos.y;
        f32 dz = targetPos.z - m_vecAimCarPos.z;
        f32 ax = dx < 0.0f ? -dx : dx;
        f32 ay = dy < 0.0f ? -dy : dy;
        f32 az = dz < 0.0f ? -dz : dz;
        if (ax >= 0.1f || ay >= 0.1f || az >= 0.1f) {
            m_pAimDummy->SetPosn(m_pAimDummy->m_matrix.pos.x + dx,
                                 m_pAimDummy->m_matrix.pos.y + dy,
                                 m_pAimDummy->m_matrix.pos.z + dz);
        }
        minPitch = 70.0f;
        maxPitch = 95.0f;
    } else {
        m_fMoveSpeed = 0.0f;
        SetMoveState(1);
        SetRealMoveAnim();
    }

    if (m_attachedTo != NULL && (m_nPlayerFlagsCC8 & kPlayerFlagForcedFreeAim) != 0) {
        minPitch = 50.0f;
        maxPitch = 110.0f;
        const CVectorPad& targetPos = m_attachedTo->m_matrix.pos;
        f32 dx = targetPos.x - m_vecAimCarPos.x;
        f32 dy = targetPos.y - m_vecAimCarPos.y;
        f32 dz = targetPos.z - m_vecAimCarPos.z;
        m_pAimDummy->SetPosn(m_pAimDummy->m_matrix.pos.x + dx,
                             m_pAimDummy->m_matrix.pos.y + dy,
                             m_pAimDummy->m_matrix.pos.z + dz);
    }

    CVectorPad camAimPos;
    CCam* cam = &TheCamera.Cams[TheCamera.ActiveCam];
    GetLockOnCameraTarget(&camAimPos, cam, this);
    f32 ox = camAimPos.x - cam->Source.x;
    f32 oy = camAimPos.y - cam->Source.y;
    f32 oz = camAimPos.z - cam->Source.z;

    CMatrix camMat = TheCamera.m_matrix;
    camMat.pos.x += ox;
    camMat.pos.y += oy;
    camMat.pos.z += oz;

    CMatrix invCamMat;
    invCamMat.right.x = camMat.right.x; invCamMat.right.y = camMat.up.x; invCamMat.right.z = camMat.at.x; invCamMat.right.pad = 0.0f;
    invCamMat.up.x = camMat.right.y; invCamMat.up.y = camMat.up.y; invCamMat.up.z = camMat.at.y; invCamMat.up.pad = 0.0f;
    invCamMat.at.x = camMat.right.z; invCamMat.at.y = camMat.up.z; invCamMat.at.z = camMat.at.z; invCamMat.at.pad = 0.0f;
    invCamMat.pos.x = -(camMat.right.x * camMat.pos.x + camMat.right.y * camMat.pos.y + camMat.right.z * camMat.pos.z);
    invCamMat.pos.y = -(camMat.up.x * camMat.pos.x + camMat.up.y * camMat.pos.y + camMat.up.z * camMat.pos.z);
    invCamMat.pos.z = -(camMat.at.x * camMat.pos.x + camMat.at.y * camMat.pos.y + camMat.at.z * camMat.pos.z);
    invCamMat.pos.pad = 1.0f;

    CObject* aimDummy = m_pAimDummy;
    CVectorPad targetPos = aimDummy->m_matrix.pos;

    CMatrix invPedMat;
    invPedMat.right.x = m_matrix.right.x; invPedMat.right.y = m_matrix.up.x; invPedMat.right.z = m_matrix.at.x; invPedMat.right.pad = 0.0f;
    invPedMat.up.x = m_matrix.right.y; invPedMat.up.y = m_matrix.up.y; invPedMat.up.z = m_matrix.at.y; invPedMat.up.pad = 0.0f;
    invPedMat.at.x = m_matrix.right.z; invPedMat.at.y = m_matrix.up.z; invPedMat.at.z = m_matrix.at.z; invPedMat.at.pad = 0.0f;
    invPedMat.pos.x = -(invPedMat.right.x * m_matrix.pos.x + invPedMat.up.x * m_matrix.pos.y + invPedMat.at.x * m_matrix.pos.z);
    invPedMat.pos.y = -(invPedMat.right.y * m_matrix.pos.x + invPedMat.up.y * m_matrix.pos.y + invPedMat.at.y * m_matrix.pos.z);
    invPedMat.pos.z = -(invPedMat.right.z * m_matrix.pos.x + invPedMat.up.z * m_matrix.pos.y + invPedMat.at.z * m_matrix.pos.z);
    invPedMat.pos.pad = 1.0f;

    f32 lx = invPedMat.right.x * targetPos.x + invPedMat.up.x * targetPos.y + invPedMat.at.x * targetPos.z + invPedMat.pos.x;
    f32 ly = invPedMat.right.y * targetPos.x + invPedMat.up.y * targetPos.y + invPedMat.at.y * targetPos.z + invPedMat.pos.y;
    f32 lz = invPedMat.right.z * targetPos.x + invPedMat.up.z * targetPos.y + invPedMat.at.z * targetPos.z + invPedMat.pos.z;
    f32 l2 = lx * lx + ly * ly + lz * lz;
    if (l2 > 0.0f) {
        f32 inv = 1.0f / sqrtf(l2);
        lx *= inv; ly *= inv; lz *= inv;
    } else {
        lx = 1.0f;
    }
    f32 curPitch = Acos(lz) * 57.295776f;

    if (lookY != 0.0f) {
        f32 dx = targetPos.x - camAimPos.x;
        f32 dy = targetPos.y - camAimPos.y;
        f32 dz = targetPos.z - camAimPos.z;
        f32 d = sqrtf(dx * dx + dy * dy + dz * dz);
        CVectorPad newPos = targetPos;
        newPos.z += lookY * d * 0.00033333333f;
        f32 nlx = invPedMat.right.x * newPos.x + invPedMat.up.x * newPos.y + invPedMat.at.x * newPos.z + invPedMat.pos.x;
        f32 nly = invPedMat.right.y * newPos.x + invPedMat.up.y * newPos.y + invPedMat.at.y * newPos.z + invPedMat.pos.y;
        f32 nlz = invPedMat.right.z * newPos.x + invPedMat.up.z * newPos.y + invPedMat.at.z * newPos.z + invPedMat.pos.z;
        f32 nl2 = nlx * nlx + nly * nly + nlz * nlz;
        if (nl2 > 0.0f) {
            f32 inv = 1.0f / sqrtf(nl2);
            nlx *= inv; nly *= inv; nlz *= inv;
        } else {
            nlx = 1.0f;
        }
        f32 newPitch = Acos(nlz) * 57.295776f;
        if ((newPitch >= minPitch || newPitch > curPitch) && (newPitch <= maxPitch || newPitch < curPitch)) {
            targetPos = newPos;
            aimDummy->SetPosn(targetPos.x, targetPos.y, targetPos.z);
        }
    }

    if (lookX != 0.0f) {
        f32 cx = invCamMat.right.x * targetPos.x + invCamMat.up.x * targetPos.y + invCamMat.at.x * targetPos.z + invCamMat.pos.x;
        f32 cy = invCamMat.right.y * targetPos.x + invCamMat.up.y * targetPos.y + invCamMat.at.y * targetPos.z + invCamMat.pos.y;
        f32 cz = invCamMat.right.z * targetPos.x + invCamMat.up.z * targetPos.y + invCamMat.at.z * targetPos.z + invCamMat.pos.z;
        f32 cl2 = cx * cx + cy * cy + cz * cz;
        if (cl2 > 0.0f) {
            f32 inv = 1.0f / sqrtf(cl2);
            cx *= inv; cy *= inv; cz *= inv;
        } else {
            cx = 1.0f;
        }
        CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(
            GetWeaponInfoForType(m_Weapons[m_nActiveWeaponSlot].m_eWeaponType));
        f32 range = weaponInfo->m_fRange;
        f32 rz = range * cz;
        CMatrix rotMat;
        rotMat.SetRotateZ(lookX * 0.0003f);
        f32 rx = rotMat.right.x * (range * cx) + rotMat.up.x * (range * cy) + rotMat.at.x * rz;
        f32 ry = rotMat.right.y * (range * cx) + rotMat.up.y * (range * cy) + rotMat.at.y * rz;
        f32 wx = camMat.right.x * rx + camMat.up.x * ry + camMat.at.x * rz + camMat.pos.x;
        f32 wy = camMat.right.y * rx + camMat.up.y * ry + camMat.at.y * rz + camMat.pos.y;
        f32 wz = camMat.right.z * rx + camMat.up.z * ry + camMat.at.z * rz + camMat.pos.z;
        f32 dx = wx - camAimPos.x;
        f32 dy = wy - camAimPos.y;
        f32 dz = wz - camAimPos.z;
        f32 d2 = dx * dx + dy * dy + dz * dz;
        if (d2 > 0.0f) {
            f32 inv = 1.0f / sqrtf(d2);
            dx *= inv; dy *= inv; dz *= inv;
        } else {
            dx = 1.0f;
        }
        f32 yawDiff = CGeneral::LimitAngle(
            CGeneral_GetAngleBetweenPoints(dx, dy, 0.0f, 0.0f) -
            CGeneral_GetAngleBetweenPoints(m_matrix.up.x, m_matrix.up.y, 0.0f, 0.0f));
        if (bLockedVeh || (yawDiff <= 110.0f && yawDiff >= -110.0f) ||
            (yawDiff > 110.0f && yawDiff < D_00486F8C) ||
            (yawDiff < -110.0f && yawDiff > D_00486F8C)) {
            aimDummy->SetPosn(wx, wy, wz);
            D_00486F8C = yawDiff;
        }
    }

    CColPoint colPoint;
    CEntity* hitEnt = NULL;
    if (CWorld_ProcessLineOfSight(&camAimPos, &aimDummy->m_matrix.pos, &colPoint, &hitEnt, 1, 1, 1, 1) != 0) {
        if (hitEnt != this && hitEnt != m_pMyVehicle) {
            f32 tx = aimDummy->m_matrix.pos.x;
            f32 ty = aimDummy->m_matrix.pos.y;
            f32 tz = aimDummy->m_matrix.pos.z;
            f32 lx2 = invPedMat.right.x * tx + invPedMat.up.x * ty + invPedMat.at.x * tz + invPedMat.pos.x;
            f32 ly2 = invPedMat.right.y * tx + invPedMat.up.y * ty + invPedMat.at.y * tz + invPedMat.pos.y;
            f32 lz2 = invPedMat.right.z * tx + invPedMat.up.z * ty + invPedMat.at.z * tz + invPedMat.pos.z;
            f32 l2b = lx2 * lx2 + ly2 * ly2 + lz2 * lz2;
            if (l2b > 0.0f) {
                f32 inv = 1.0f / sqrtf(l2b);
                lx2 *= inv; ly2 *= inv; lz2 *= inv;
            } else {
                lx2 = 1.0f;
            }
            f32 deg = Acos(lz2) * 57.295776f;
            if (deg >= 45.0f && deg <= 124.0f) {
                aimDummy->SetPosn(colPoint.m_vecPosition.x,
                                  colPoint.m_vecPosition.y,
                                  colPoint.m_vecPosition.z);
            }
        }
    }

    if (bLockedVeh) {
        m_vecAimCarPos = m_pMyVehicle->m_matrix.pos;
        typedef void (*PedVirtualFn)(CPed*);
        ((PedVirtualFn)((void**)m_vtable)[0x84 / 4])(this);
    } else if ((m_nPlayerFlagsCC8 & kPlayerFlagForcedFreeAim) != 0 && m_attachedTo != NULL) {
        m_vecAimCarPos = m_attachedTo->m_matrix.pos;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002343e0);
#endif

#ifdef NON_MATCHING
bool CPlayerPed::DoesPlayerWantNewWeapon(s32 weaponType, bool onlyIfSlotIsEmpty) {
    FUN_00230328();
    CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(weaponType));
    s32 slot = weaponInfo->m_nWeaponSlot;
    s32 slotWeapon = m_Weapons[slot].m_eWeaponType;
    if (slotWeapon == weaponType) {
        return true;
    }
    if (slotWeapon != 0 && !onlyIfSlotIsEmpty &&
        (m_nPedState == 0x10 || m_nPedState == 0x16)) {
        if (slot != static_cast<s32>(m_nActiveWeaponSlot)) {
            return true;
        }
    }
    return slotWeapon == 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00235760);
#endif

#ifdef NON_MATCHING
void CPlayerPed::UpdatePlayerTaskState(CPad* pad) {
    bool bAddTask = true;
    CPedHostInfo* hostInfo = GetPedHostInfo();
    CPedAnimGroupInfo* animGroups = reinterpret_cast<CPedAnimGroupInfo*>(*(u8**)(gModelInfo + 8));
    u32 origType = (u32)hostInfo->GetAnimGroupId();

    if (m_pPointGunAt == NULL) {
        if ((hostInfo->m_nFlags >> 9) & 1) {
            bAddTask = false;
        } else {
            s32 animGroup = hostInfo->GetAnimGroupId();
            if ((animGroups[animGroup].m_nFlags >> 0x22) & 1) {
                bAddTask = false;
            } else {
                if (hostInfo->m_pTarget != NULL) {
                    s32 targetAnimGroup = hostInfo->GetAnimGroupId();
                    if (targetAnimGroup != gModelInfo[0x1C]) {
                        if (targetAnimGroup == gModelInfo[0x1D]) {
                            hostInfo->SetPartner(this, NULL, 1);
                        } else {
                            hostInfo->SetPartner(this, NULL, 0);
                        }
                        goto after_target;
                    }
                }
                if (m_nPedState == 0x11) {
                    hostInfo->SetPartner(this, NULL, 1);
                    CPed_ResetPedState(this);
                } else {
                    CPed* partner = reinterpret_cast<CPed*>(hostInfo->m_pTarget);
                    if (partner != NULL && partner->IsPed()) {
                        bAddTask = (partner->m_nPedState != 0x3A);
                    }
                }
            }
        }
    } else {
        if (m_nPedState == 0x11 &&
            FUN_002ceb08(GetWeapon()) != 0 &&
            hostInfo->m_pTarget == m_pPointGunAt &&
            hostInfo->m_pTarget->IsPed()) {
            s32 animGroup = hostInfo->GetAnimGroupId();
            if (!((animGroups[animGroup].m_nFlags >> 0x22) & 1) &&
                FUN_001d25c0(this, m_pPointGunAt) == 0) {
                bAddTask = false;
                hostInfo->SetPartner(this, NULL, 1);
                SetPedState(0x16);
            }
        }
        if (bAddTask) {
            hostInfo->SetPartner(this, reinterpret_cast<CPed*>(m_pPointGunAt), 0);
            if (hostInfo->m_pTarget != NULL &&
                FUN_001243d0(gModelInfo, GetWeapon()) != 0) {
                SetPedState(0x11);
            }
        }
    }

after_target:
    u32 taskOut[5];
    for (s32 i = 0; i < 5; i++) {
        taskOut[i] = 0;
    }
    if (D_0048A630 == 0) {
        void* mgr = m_pPlayerData->m_aSub04;
        if (bAddTask) {
            FUN_00121df0(mgr, this, m_pPointGunAt, 0);
        }
        UpdatePedAnimInputFlags(mgr, this, pad, taskOut);
        FUN_00124c20(mgr, this, taskOut);
        UpdateAnimState(mgr, taskOut, this, 0);
        FUN_00123b78(mgr, this, taskOut);
    } else {
        void* mgr = m_sub7E0.m_data;
        FUN_003cd5c0(mgr, this, taskOut);
        if (FUN_00124c20(mgr, this, taskOut) != 0) {
            m_nWidgetAnimIndex = 0xFF;
        }
        FrontendWidgetAnim_UpdateFrame(mgr, taskOut, this);
        FUN_00123b78(mgr, this, taskOut);
    }

    u32 newType = GetPedAnimCurrentGroup(m_pPlayerData->m_aSub04);
    if (newType == gModelInfo[0x1C] && origType != gModelInfo[0x1C] &&
        FUN_0023ad18(this) != 0 && ::IsPedInVehicle(this) == 0 &&
        m_nPedState != 0x37 && m_pMyVehicle == NULL) {
        FUN_00201dc0(this);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002357f8);
#endif

#ifdef NON_MATCHING
s32 CPlayerPed::SetWeaponCameraMode() {
    s32 weaponType = GetWeapon()->m_eWeaponType;
    s32 mode;
    if (weaponType == 0x20) {
        mode = 8;
    } else if (weaponType == 0x1E || weaponType == 0x1F) {
        mode = 7;
    } else if (weaponType == 0x26) {
        mode = 0x2E;
    } else if (weaponType == 0x27) {
        mode = 0x2F;
    } else {
        FUN_0037c488(D_006F44D0, 0x22, 0, 0);
        return 0;
    }
    FUN_0037c488(D_006F44D0, mode, 0, 0);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00235c70);
#endif

#ifdef NON_MATCHING
struct CFireAttachmentData {
    u8 m_pad00[0x60];
    CVectorPad m_vecVelocity; // 0x60..0x6F
    u8 m_pad70[0xB0 - 0x70];
    s16 m_nFieldB0; // 0xB0
    u8 m_padB2[0xB4 - 0xB2];
    u8 m_nState; // 0xB4
};

struct CFireAttachment {
    u8 m_pad00[0x04];
    u8 m_nUnk04;
    u8 m_pad05[0x05];
    u8 m_aKey0A[4];
    u8 m_pad0E[0x6A];
    CFireAttachmentData* m_pData; // 0x78
    u8 m_pad7C[0x08];
    void** m_vtable; // 0x84
};

struct CSpecialEntity : public CEntity {
    u8 m_pad060[0x100]; // 0x60..0x15F
    CFireAttachment* m_pAttached; // 0x160
};

void CPlayerPed::ProcessPlayerWeapon(CPad* pad) {
    CEntity* lockOn = NULL;
    bool bAiming = false;
    CEntity* target = NULL;
    s32 targetBtn = FUN_00286500(pad);
    if (m_nLockOnTimer != 0 && --m_nLockOnTimer == 0) {
        if (FUN_002864a8(pad) != 0) {
            targetBtn = 1;
        }
    }

    bool bInitialInWater = m_bIsInWater;
    CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(
        GetWeaponInfoForType(GetWeapon()->m_eWeaponType));
    if (m_bHasWeaponLockOn &&
        (m_pPointGunAt == NULL || bInitialInWater) &&
        !m_bForceFreeAim) {
        CCamera_ClearPlayerWeaponMode(&TheCamera);
        ClearWeaponChangeState();
        CPed_ClearPointGunAt(this);
    }

    if (FUN_00286578(pad) != 0) {
        if (!bIsDucking && m_nMoveState != 5) {
            bCrouchWhenShooting = true;
            CPed_SetDuck(this, 60000, 1);
        }
    }
    if (bIsDucking) {
        if (FUN_00286578(pad) != 0 || m_nMoveState == 5 ||
            FUN_00286580(pad) != 0 || FUN_00286050(pad) != 0 || ExitVehicleJustDown(pad) != 0) {
            CPed_ClearDuck(this, 1);
            bCrouchWhenShooting = false;
        }
    }

    UpdatePlayerTaskState(pad);
    if (bInitialInWater) {
        m_bFreeAimActive = false;
        m_nPedFlags2 = (m_nPedFlags2 & ~(1ULL << 1)) | (1ULL << 2);
        goto clear_target_and_return;
    }

    if (m_bFreeAimActive) {
        if (FUN_002864a8(pad) == 0 && !m_bForceFreeAim) {
            bool bVehLock = (m_bFreeAimActive && m_pMyVehicle != NULL &&
                             ::IsPedInVehicle(this) != 0);
            if (!bVehLock) {
                m_bFreeAimActive = false;
                m_nPedFlags2 = (m_nPedFlags2 & ~(1ULL << 1)) | (1ULL << 2);
                goto clear_target_and_return;
            }
        }
    }

    if (weaponInfo->m_nFlags & 0x40) {
        f32 accuracy = (f32)D_00486F7C * 1.25f;
        if (accuracy > 100.0f) accuracy = 100.0f;
        m_nWeaponAccuracy = (u8)(s32)accuracy;
    } else {
        m_nWeaponAccuracy = 100;
    }

    FUN_002864a8(pad);
    if (D_00488EB4 != 0) {
        D_00488EB4 = 0;
    }
    if (m_pFire == NULL) {
        s32 weaponType = GetWeapon()->m_eWeaponType;
        if (weaponType == 0x20 || weaponType == 0x1E || weaponType == 0x1F ||
            weaponType == 0x26 || weaponType == 0x27) {
            if ((FUN_00286500(pad) != 0 && pad->NewState.LeftShoulder1 == 0) ||
                TheCamera.m_bJustJumpedOutOf1stPersonBecauseOfTarget != 0) {
                SetWeaponCameraMode();
                m_fMoveSpeed = 0.0f;
                CPed_BlendAnimation(1000.0f, this, m_pRwObject, m_animGroup, 6);
                ::SetPedState(this, 0xC);
                return;
            }
            if (Using1stPersonWeaponMode(&TheCamera) == 0) {
                if (weaponType == 0x20 || weaponType == 0x1E ||
                    weaponType == 0x1F || weaponType == 0x26) {
                    return;
                }
            }
        }
    }

    if (m_nPedState == 0x33 || m_nPedState == 0x32) {
        s32 weaponType = GetWeapon()->m_eWeaponType;
        if (weaponType != 0x18 && weaponType != 0x19) return;
    }

    if (FUN_00286148(pad) == 0 || m_bIsInWater || m_nMoveState == 5 ||
        (GetWeapon()->m_eWeaponType == 0x27 && TheCamera_m_PlayerWeaponMode_Mode == 0x2F)) {
        m_pedIK.m_nFlags &= ~2U;
        if (m_nPedState == 0x10) {
            m_bAttackButtonHeld = true;
            bIsAttacking = false;
            if (m_attachedTo != NULL && Using1stPersonWeaponMode(&TheCamera) != 0) {
                SetPointGunAt(this, 0, 0);
            }
        }
    } else {
        if (m_bFreeAimActive) {
            if (m_nPedState == 0x32) {
                FUN_00392e68(this);
            }
            bIsAttacking = true;
        }
        if (m_nChosenWeapon == m_nActiveWeaponSlot) {
            if (m_pPointGunAt != NULL && weaponInfo->m_eWeaponFire != 0) {
                if (m_nPedState == 0x10) {
                    m_fAttackButtonCounter *= PowF(D_00486F80, ms_fTimeStep);
                } else {
                    m_fAttackButtonCounter = 0.0f;
                }
                SetAttack(this, m_pPointGunAt);
            } else {
                if (m_nPedState == 0x10) {
                    if (FUN_00286180(pad) != 0) {
                        m_bAttackButtonHeld = true;
                    } else if (!m_bAttackButtonHeld) {
                        m_fAttackButtonCounter += ms_fTimeStepNonClipped;
                    }
                } else {
                    m_fAttackButtonCounter = 0.0f;
                    m_bAttackButtonHeld = false;
                }
                s32 weaponType = GetWeapon()->m_eWeaponType;
                if (weaponType != 0 && weaponType != 1 && !(weaponInfo->m_nFlags & 0x10000)) {
                    if ((weaponInfo->m_eWeaponFire != 0 && weaponType != 0x24 && weaponType != 0xD) ||
                        FUN_00286180(pad) != 0) {
                        SetAttack(this, NULL);
                    }
                }
            }
        }
    }

    lockOn = m_pPointGunAt;
    if (lockOn != NULL &&
        GetWeapon()->m_eWeaponType == 0xB &&
        lockOn->IsPed() &&
        static_cast<CPed*>(lockOn)->m_fHealth <= 0.0f &&
        !m_bForceFreeAim) {
        ClearWeaponTarget(0);
    }

    bAiming = (FUN_002864a8(pad) != 0 || m_nPedState == 0x32 ||
                    (m_bForceFreeAim && m_attachedTo != NULL));
    if (bAiming && m_nChosenWeapon == m_nActiveWeaponSlot &&
        !(m_nMoveState == 5 && weaponInfo->m_eWeaponFire != 0) &&
        Using1stPersonWeaponMode(&TheCamera) == 0 && (weaponInfo->m_nFlags & 0x40)) {
        if (m_bForceFreeAim && m_attachedTo == NULL) {
            return;
        }
        if (m_nLockOnTimer != 0) return;

        if (FUN_00286e30(pad) != 0 && !m_bFreeAimActive &&
            FUN_001fa830(this) == 0 && weaponInfo->m_eWeaponFire != 0 &&
            TheCamera.Cams[TheCamera.ActiveCam].Mode != CCam::MODE_FIXED &&
            !m_bIsInWater) {
            StartFreeAim();
            goto after_lockon_logic;
        }

        CEntity* curTarget = m_pPointGunAt;
        if (curTarget == NULL && !(CGame_nastyGame == 0 && m_pSecondaryTarget != NULL)) {
            if (m_bIsInWater) {
                goto clear_target_and_return;
            }
            {
                s32 found = 0;
                if (D_00488EB4 != 0) {
                    if (BuildLockOnTargetList(this) != 0) {
                        SelectAutoAimTarget(this);
                        if (((1L << (s32)GetWeapon()->m_eWeaponType) & 0xFFF)) {
                            FUN_00236f80(this);
                        }
                    }
                } else if ((targetBtn != 0 && pad->NewState.LeftShoulder1 == 0) ||
                           TheCamera.m_bJustJumpedOutOf1stPersonBecauseOfTarget != 0) {
                    if (BuildLockOnTargetList(this) != 0) {
                        found = SelectAutoAimTarget(this);
                        if (((1L << (s32)GetWeapon()->m_eWeaponType) & 0xFFF)) {
                            FUN_00236f80(this);
                        }
                    }
                    if (found != 0 && (m_nPedFlags0 & (1ULL << 10)) && !m_bFreeAimActive) {
                        CVectorPad tmpPos;
                        FUN_00318de8(0.8f, &tmpPos, 0xFF, 0, 0, 0xFF, m_pPointGunAt);
                    }
                }
            }
        } else {
            if (curTarget != NULL) {
                CPed* targetPed = static_cast<CPed*>(curTarget);
                if (curTarget->IsPed() &&
                    ((::IsPedInVehicle(this) != 0 &&
                      (targetPed->m_pMyVehicle == NULL ||
                       targetPed->m_pMyVehicle->m_vehType != 6)) ||
                     (CGame_nastyGame == 0 &&
                      (targetPed->m_nPedState == 0x39 || targetPed->m_nPedState == 0x3A)))) {
                    ClearWeaponTarget(1);
                    return;
                }
                CVector tPos;
                tPos.x = curTarget->m_matrix.pos.x;
                tPos.y = curTarget->m_matrix.pos.y;
                tPos.z = curTarget->m_matrix.pos.z;
                if (DoesTargetHaveToBeBroken(tPos, GetWeapon())) {
                    goto clear_target_and_return;
                }
            }
            s32 pedType = GetPedHostInfo()->GetAnimGroupId();
            CPedAnimGroupInfo* animGroupInfo =
                reinterpret_cast<CPedAnimGroupInfo*>(*(u8**)(gModelInfo + 8)) + pedType;
            if (!((animGroupInfo->m_nFlags >> 0xD) & 1)) {
                if (m_pPointGunAt != NULL) {
                    RotatePlayerToTrackTarget();
                }
                if ((m_pPointGunAt != NULL || (CGame_nastyGame == 0 && m_pSecondaryTarget != NULL)) &&
                    !m_bFreeAimActive) {
                    if (FUN_00286808(pad) != 0) {
                        CycleLockOnTarget(this, 1);
                        if (((1L << (s32)GetWeapon()->m_eWeaponType) & 0xFFF)) {
                            FUN_00236f80(this);
                        }
                    }
                    if (FUN_00286850(pad) != 0) {
                        CycleLockOnTarget(this, 0);
                        if (((1L << (s32)GetWeapon()->m_eWeaponType) & 0xFFF)) {
                            FUN_00236f80(this);
                        }
                    }
                }
            }
            if (D_00488EB4 == 0) {
                FUN_0037c488(&TheCamera, 0xB, 0, 0);
                if (m_pPointGunAt != NULL &&
                    TheCamera.Cams[TheCamera.ActiveCam].Mode != CCam::MODE_FIXED) {
                    s32 pedType2 = GetPedHostInfo()->GetAnimGroupId();
                    CPedAnimGroupInfo* animGroupInfo2 =
                        reinterpret_cast<CPedAnimGroupInfo*>(*(u8**)(gModelInfo + 8)) + pedType2;
                    if (!((animGroupInfo2->m_nFlags >> 0xD) & 1)) {
                        SetAimingTargetCoors(&TheCamera, &m_pPointGunAt->m_matrix.pos);
                    }
                }
            }
        }
    } else {
        if (m_pPointGunAt != NULL || (CGame_nastyGame == 0 && m_pSecondaryTarget != NULL)) {
            if (!m_bFreeAimActive) {
                ClearWeaponTarget(0);
                m_nLockOnTimer = 6;
            }
        }
    }

after_lockon_logic:
    target = m_pPointGunAt;
    if (target != NULL) {
        CVectorPad targetPos;
        targetPos.x = 0.0f;
        targetPos.y = 0.0f;
        targetPos.z = 0.0f;
        CVectorPad targetVel;
        targetVel.x = 0.0f;
        targetVel.y = 0.0f;
        targetVel.z = 0.0f;
        s32 targetType = target->GetEntityTypeMask();
        if (targetType == 6) {
            CPed* targetPed = static_cast<CPed*>(target);
            FUN_002edcd8(&targetPed->m_pedIK, &targetPos, 1);
            targetVel = static_cast<CPed*>(m_pPointGunAt)->m_vecFrictionMoveSpeed;
        } else if (targetType == 0xE) {
            targetPos = target->m_matrix.pos;
            CSpecialEntity* special = static_cast<CSpecialEntity*>(target);
            CFireAttachment* attachment = special->m_pAttached;
            typedef s32 (*HasComponentFn)(void*, void*);
            if (((HasComponentFn)attachment->m_vtable[3])(attachment, func_00474108) != 0) {
                if (attachment->m_pData == NULL) {
                    u8 outIdx[4];
                    u32 key;
                    __builtin_memcpy(&key, attachment->m_aKey0A, sizeof(key));
                    attachment->m_pData = reinterpret_cast<CFireAttachmentData*>(
                        FUN_0038e9f8(attachment, &key, outIdx));
                    attachment->m_nUnk04 = outIdx[0];
                }
                CFireAttachmentData* data;
                if (attachment->m_pData->m_nFieldB0 == -1) {
                    data = attachment->m_pData;
                } else if (attachment->m_pData == NULL) {
                    u8 outIdx[4];
                    u32 key;
                    __builtin_memcpy(&key, attachment->m_aKey0A, sizeof(key));
                    attachment->m_pData = reinterpret_cast<CFireAttachmentData*>(
                        FUN_0038e9f8(attachment, &key, outIdx));
                    attachment->m_nUnk04 = outIdx[0];
                    data = attachment->m_pData;
                } else {
                    data = attachment->m_pData;
                }
                if (data == NULL) {
                    u8 outIdx[4];
                    u32 key;
                    __builtin_memcpy(&key, attachment->m_aKey0A, sizeof(key));
                    attachment->m_pData = reinterpret_cast<CFireAttachmentData*>(
                        FUN_0038e9f8(attachment, &key, outIdx));
                    attachment->m_nUnk04 = outIdx[0];
                    data = attachment->m_pData;
                } else {
                    data = attachment->m_pData;
                }
                targetVel = data->m_vecVelocity;
            } else {
                CFireAttachmentData* data = attachment->m_pData;
                if (data == NULL) {
                    u8 outIdx[4];
                    u32 key;
                    __builtin_memcpy(&key, attachment->m_aKey0A, sizeof(key));
                    data = reinterpret_cast<CFireAttachmentData*>(
                        FUN_0038e9f8(attachment, &key, outIdx));
                    attachment->m_pData = data;
                    attachment->m_nUnk04 = outIdx[0];
                    data = attachment->m_pData;
                }
                targetVel = data->m_vecVelocity;
            }
        } else {
            targetPos = target->m_matrix.pos;
        }
        if (!m_bFreeAimActive) {
            if (m_nPedFlags0 & (1ULL << 10)) {
                CVectorPad drawPos = targetPos;
                FUN_00318de8(0.8f, &drawPos, 0xFF, 0, 0, 0xE1, m_pPointGunAt);
            } else {
                CVectorPad drawPos = targetPos;
                FUN_00318de8(0.8f, &drawPos, 0xFF, 0, 0, 0xE1, m_pPointGunAt);
            }
        }
        m_vecAimPos = targetPos;

        if (m_pPointGunAt->GetEntityTypeMask() == 0xE) {
            CSpecialEntity* special = static_cast<CSpecialEntity*>(m_pPointGunAt);
            CFireAttachment* attachment = special->m_pAttached;
            bool bClearTarget = false;
            if (attachment != NULL && (m_nPedState == 0x2B || m_nPedState == 0x2C)) {
                bClearTarget = true;
            } else {
                CFireAttachmentData* data = attachment->m_pData;
                if (data == NULL) {
                    u8 outIdx[4];
                    u32 key;
                    __builtin_memcpy(&key, attachment->m_aKey0A, sizeof(key));
                    data = reinterpret_cast<CFireAttachmentData*>(
                        FUN_0038e9f8(attachment, &key, outIdx));
                    attachment->m_pData = data;
                    attachment->m_nUnk04 = outIdx[0];
                    data = attachment->m_pData;
                }
                if (data->m_nState == 0x30) {
                    bClearTarget = true;
                }
            }
            if (bClearTarget) {
                ClearWeaponTarget(0);
            }
        }
        if (!(weaponInfo->m_nFlags & 0x80) ||
            (weaponInfo->m_eWeaponFire == 0 &&
             (m_nPedState == 0x11 || m_nPedState == 0x10))) {
            CEntity* aimTarget = m_pPointGunAt;
            f32 dx = aimTarget->m_matrix.pos.x - m_matrix.pos.x;
            f32 dy = aimTarget->m_matrix.pos.y - m_matrix.pos.y;
            s32 pedType = GetPedHostInfo()->GetAnimGroupId();
            CPedAnimGroupInfo* animGroupInfo =
                reinterpret_cast<CPedAnimGroupInfo*>(*(u8**)(gModelInfo + 8)) + pedType;
            if (!((animGroupInfo->m_nFlags >> 0xD) & 1) && FUN_0023ad18(this) != 0) {
                m_fRotationDest = (-dx != 0.0f || dy != 0.0f) ? CVectorAtan2(-dx, dy) : 0.0f;
            }
        }
    }
    if (m_pPointGunAt != NULL) {
        m_bHasWeaponLockOn = true;
    } else {
        m_bHasWeaponLockOn = false;
    }
    return;

clear_target_and_return:
    ClearWeaponTarget(0);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00235d30);
#endif

#ifdef NON_MATCHING
void CPlayerPed::SetRotationToPointGunAt() {
    if (m_pPointGunAt != NULL) {
        f32 angle = CVectorAtan2(m_matrix.pos.y - m_pPointGunAt->m_matrix.pos.y,
                                 m_matrix.pos.x - m_pPointGunAt->m_matrix.pos.x);
        if (angle < 0.0f) {
            angle += 6.2831855f;
        }
        angle += 1.5707964f;
        if (angle > 6.2831855f) {
            angle -= 6.2831855f;
        }
        m_fRotationDest = angle;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00236f80);
#endif

#ifdef NON_MATCHING
void CPlayerPed::ProcessWeaponSwitch(CPad* pad) {
    if (CDarkel_FrenzyOnGoing() != 0) {
        if (CDarkel_FrenzyOnGoing() == 0 || WeaponType != 0xD) {
            goto switch_done;
        }
    }
    if (m_attachedTo != NULL) {
        return;
    }
    if (m_pPointGunAt == NULL && D_00486F78 == 0 &&
        GetWeapon()->m_eWeaponType != 0x24 && m_nPedState != 0x37) {
        if (FUN_00286458(pad) != 0 && CDarkel_FrenzyOnGoing() == 0) {
            if (TheCamera.m_PlayerWeaponMode_Mode != 0x22 &&
                TheCamera.m_PlayerWeaponMode_Mode != 0x2A &&
                TheCamera.m_PlayerWeaponMode_Mode != 7 &&
                TheCamera.m_PlayerWeaponMode_Mode != 0x27 &&
                TheCamera.m_PlayerWeaponMode_Mode != 8 &&
                TheCamera.m_PlayerWeaponMode_Mode != 0x28 &&
                TheCamera.m_PlayerWeaponMode_Mode != 0x2F) {
                if (TheCamera.m_PlayerWeaponMode_Mode == 0x2E) {
                    goto spent_ammo_check;
                }
                s8 slot = m_nActiveWeaponSlot;
                while (true) {
                    slot++;
                    m_nChosenWeapon = slot;
                    if (slot >= 10) {
                        break;
                    }
                    if (m_Weapons[slot].m_eWeaponType != 0 &&
                        FUN_002d0320(&m_Weapons[slot]) != 0) {
                        goto spent_ammo_check;
                    }
                }
                m_nChosenWeapon = 0;
            }
        } else if (FUN_00286408(pad) != 0 && CDarkel_FrenzyOnGoing() == 0) {
            if (TheCamera.m_PlayerWeaponMode_Mode != 0x22 &&
                TheCamera.m_PlayerWeaponMode_Mode != 7 &&
                TheCamera.m_PlayerWeaponMode_Mode != 8 &&
                TheCamera.m_PlayerWeaponMode_Mode != 0x2F &&
                TheCamera.m_PlayerWeaponMode_Mode != 0x2E) {
                s8 slot = m_nActiveWeaponSlot - 1;
                m_nChosenWeapon = slot;
                do {
                    if (m_nChosenWeapon < 0) {
                        m_nChosenWeapon = 9;
                    }
                    s8 cur = m_nChosenWeapon;
                    if (cur == 0) {
                        break;
                    }
                    if (m_Weapons[cur].m_eWeaponType != 0 &&
                        FUN_002d0320(&m_Weapons[cur]) != 0) {
                        goto spent_ammo_check;
                    }
                    m_nChosenWeapon = cur - 1;
                } while (m_nChosenWeapon != 0);
            }
        }
    }

spent_ammo_check:
    {
        CWeaponInfo* activeInfo =
            reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(GetWeapon()->m_eWeaponType));
        if (activeInfo->m_eWeaponFire == 0) {
            CWeapon* activeWeapon = GetWeapon();
            if (activeWeapon->m_eWeaponType != 0x24 || activeWeapon->m_nAmmoTotal < 1) {
                goto switch_done;
            }
        } else {
            if ((FUN_00286148(pad) != 0 && GetWeapon()->m_eWeaponType == 0x23) ||
                GetWeapon()->m_nAmmoTotal > 0) {
                goto switch_done;
            }
        }
        if (TheCamera.m_PlayerWeaponMode_Mode == 0x22 ||
            TheCamera.m_PlayerWeaponMode_Mode == 7 ||
            TheCamera.m_PlayerWeaponMode_Mode == 8) {
            return;
        }
        s8 prevSlot = m_nActiveWeaponSlot - 1;
        if (GetWeapon()->m_eWeaponType == 0x24) {
            CPool* vehiclePool = CPools::ms_pVehiclePool;
            CPed* player = static_cast<CPed*>(FindPlayerPed());
            bool foundBomb = false;
            for (s32 idx = vehiclePool->m_nSize - 1; idx != -1; idx--) {
                CAutomobile* vehicle = vehiclePool->GetSlot<CAutomobile>(idx, 0x8C0);
                if (vehicle != NULL && vehicle->m_vehType == 0 &&
                    vehicle->m_pBombRigger == player) {
                    foundBomb = true;
                    CWeapon* activeWeapon = GetWeapon();
                    s32 ammo = activeWeapon->m_nAmmoTotal + 1;
                    if (ammo > 0) {
                        ammo = 1;
                    }
                    activeWeapon->m_nAmmoTotal = ammo;
                    if (vehicle->m_pBlowUpEntity == player &&
                        vehicle->m_nBombTimer == 0 &&
                        (vehicle->m_nFlags260 & 0x4000000000000000ULL) &&
                        vehicle->m_nEntityStatus == 5) {
                        GetWeapon()->m_nAmmoTotal = 0;
                        m_nChosenWeapon = 2;
                        vehicle->m_pBombRigger = NULL;
                        vehicle->m_pBlowUpEntity = NULL;
                        vehicle->m_nBombType = 0;
                    }
                }
            }
            if (!foundBomb && GetWeapon()->m_nAmmoTotal < 1) {
                m_nChosenWeapon = 2;
            }
        } else {
            m_nChosenWeapon = prevSlot;
        }
        if (m_nChosenWeapon < 0) {
            m_nChosenWeapon = 0;
        } else if (m_nChosenWeapon != 6 || m_Weapons[6].m_eWeaponType != 6) {
            while (true) {
                s32 slot = m_nChosenWeapon;
                if (m_Weapons[slot].m_nAmmoTotal > 0 &&
                    slot != 0x11 && slot != 0x10 && slot != 0xC) {
                    break;
                }
                s8 next = m_nChosenWeapon - 1;
                m_nChosenWeapon = next;
                if (next < 0) {
                    m_nChosenWeapon = 0;
                    break;
                }
                if (next == 6 && m_Weapons[6].m_eWeaponType == 6) {
                    break;
                }
            }
        }
    }

switch_done:
    if (m_attachedTo == NULL && m_nChosenWeapon != m_nActiveWeaponSlot &&
        m_nPedState != 0x10 && m_nPedState != 0x16 &&
        m_nPedState != 0x11 && CWeapon_bPhotographHasBeenTaken == 0) {
        CPed_RemoveWeaponAnims(-1000.0f, this);
        FUN_002376a8(this, m_nChosenWeapon);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00237048);
#endif

INCLUDE_ASM("asm/nonmatchings/playerped", func_002375CC);

#ifdef NON_MATCHING
void CPlayerPed::SetNewPlayerWeaponMode() {
    s32 mode;
    switch (GetWeapon()->m_eWeaponType) {
    case 0x1C:
        mode = CCam::MODE_M16_1STPERSON;
        break;
    case 0x1E:
    case 0x1F:
        mode = CCam::MODE_SNIPER;
        break;
    case 0x20:
        mode = CCam::MODE_ROCKETLAUNCHER;
        break;
    case 0x25:
        mode = CCam::MODE_HELICANNON_1STPERSON;
        break;
    case 0x26:
        mode = CCam::MODE_CAMERA;
        break;
    case 0x27:
        mode = 0x2F;
        break;
    default:
        if (!m_bForceFreeAim) {
            CCamera_ClearPlayerWeaponMode(&TheCamera);
        }
        return;
    }
    FUN_0037c488(&TheCamera, mode, 0, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002375d0);
#endif

#ifdef NON_MATCHING
void CPlayerPed::MakeChangesForNewWeaponSlot(s32 slot) {
    if (slot != -1) {
        MakeChangesForNewWeapon(m_Weapons[slot].m_eWeaponType);
    }
}
#else
extern "C" void FUN_002376a8(void* ped, s32 slot) {
    u8* p = (u8*)ped;
    if (slot != -1) {
        FUN_002376e0(ped, *(s32*)(p + slot * 0x1C + 0x578));
    }
}
#endif

#ifdef NON_MATCHING
void CPlayerPed::MakeChangesForNewWeapon(s32 weaponType) {
    if (m_nPedState == 0xC || m_nPedState == 0xD) {
        CPed_RestorePreviousState(this);
        CCamera_ClearPlayerWeaponMode(&TheCamera);
    }
    CPed_SetCurrentWeapon(this, weaponType);
    m_nChosenWeapon = m_nActiveWeaponSlot;
    CWeapon* activeWeapon = GetWeapon();
    s32 ammo = activeWeapon->m_nAmmoTotal;
    CWeaponInfo* activeInfo =
        reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(activeWeapon->m_eWeaponType));
    if (ammo >= activeInfo->m_nAmountofAmmunition) {
        ammo = activeInfo->m_nAmountofAmmunition;
    }
    activeWeapon->m_nAmmoInClip = ammo;
    activeInfo = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(GetWeapon()->m_eWeaponType));
    if (!activeInfo->IsFlagSet(0x40)) {
        ClearWeaponTarget(0);
    }
    s32 animId = WeaponInfoHasFlag(GetWeaponInfoForType(0x1E), 0x200000) ? 0x37 : 0xD6;
    CAnimBlendAssociation* assoc =
        static_cast<CAnimBlendAssociation*>(CPed_GetAnimAssociation(this, m_pRwObject, animId));
    if (assoc != NULL) {
        assoc->m_nFlags |= 9;
    }
    CCamera_ClearPlayerWeaponMode(&TheCamera);
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002376e0);
#endif

#ifdef NON_MATCHING
void CPlayerPed::ProcessAnimGroups() {
    CVectorAtan2(-TheCamera.m_matrix.up.x, TheCamera.m_matrix.up.y);
    CPad* pad = static_cast<CPad*>(GetPad(0));
    s32 x = FUN_00285700(pad);
    s32 y = FUN_00285858(static_cast<CPad*>(GetPad(0)));
    CVectorAtan2((f32)(-x), -(f32)y);
    CWeapon* activeWeapon = GetWeapon();
    s32 weaponType = activeWeapon->m_eWeaponType;
    if (weaponType == 0x20) {
        if (m_animGroup == 0x1F) {
            return;
        }
        m_animGroup = 0x1F;
    } else if (weaponType == 0x13 || weaponType == 0x14 || weaponType == 0x18 ||
               weaponType == 0x19 || weaponType == 0x1A || weaponType == 0x1B ||
               weaponType == 3 || weaponType == 10 || weaponType == 6 || weaponType == 9) {
        if (m_animGroup == 0x20) {
            return;
        }
        m_animGroup = 0x20;
    } else if (weaponType == 0xB || weaponType == 0x21 || weaponType == 0x23) {
        if (m_animGroup == 0x24) {
            return;
        }
        m_animGroup = 0x24;
    } else if (CWeapon_IsType2Handed(activeWeapon) == 0) {
        if (m_animGroup == 0x1E) {
            return;
        }
        m_animGroup = 0x1E;
        ReApplyMoveAnims();
        return;
    } else {
        if (m_animGroup == 0x21) {
            return;
        }
        m_animGroup = 0x21;
    }
    ReApplyMoveAnims();
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00237818);
#endif

#ifdef NON_MATCHING
void CPlayerPed::SetWantedLevel(s32 level) {
    CWanted_SetWantedLevel(&m_nUnk900);
}
#else
extern "C" void FUN_002379c0(void* ped) {
    CWanted_SetWantedLevel((u8*)ped + 0x900);
}
#endif

#ifdef NON_MATCHING
void CPlayerPed::ResetWantedLevel() {
    FUN_003aac80(&m_nUnk900);
}
#else
extern "C" void FUN_002379e0(void* ped) {
    FUN_003aac80((u8*)ped + 0x900);
}
#endif

#ifdef NON_MATCHING
void CPlayerPed::DrawNearbyPedMarkers() {
    for (s32 i = 0; i < (s32)m_nNumNearPeds; i++) {
        CPed* nearPed = m_apNearPeds[i];
        if (CPed_OurPedCanSeeThisOne(this, nearPed, 0) != 0) {
            CVectorPad pos = nearPed->m_matrix.pos;
            FUN_00318de8(1.0f, &pos, 0x38, 0, 0x10, 0xFF, NULL);
        }
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00237a00);
#endif

#ifdef NON_MATCHING
void CPlayerPed::RunningLand(CPad* pad) {
    CAnimBlendAssociation* landAssoc = static_cast<CAnimBlendAssociation*>(
        CPed_GetAnimAssociation(this, m_pRwObject, 0x8D));
    if (landAssoc != NULL && landAssoc->m_fCurrentTime == 0.0f &&
        m_fMoveSpeed > 1.5f && pad != NULL &&
        (FUN_00285690(pad) != 0 || FUN_002857e8(pad) != 0)) {
        CAnimBlendAssociation* jumpLandAssoc = static_cast<CAnimBlendAssociation*>(
            CPed_AddAnimation(this, m_pRwObject, 0, 0x8A));
        jumpLandAssoc->m_fBlendAmount = landAssoc->m_fBlendAmount;
        jumpLandAssoc->m_fBlendDelta = landAssoc->m_fBlendDelta;
        jumpLandAssoc->m_nFlags = landAssoc->m_nFlags;
        SyncAnimation(jumpLandAssoc, landAssoc);
        CAnimBlendAssociation_SetFinishCallback(jumpLandAssoc, (void*)FinishJumpCB, this);
        landAssoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
        landAssoc->m_fBlendDelta = -1000.0f;
        if (m_nPedState == 0x2B || m_nPedState == 0x2C) {
            RestorePreviousState();
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00237ab8);
#endif

#ifdef NON_MATCHING
void CPlayerPed::KeepAreaAroundPlayerClear() {
    BuildPedLists();
    for (s32 i = 0; i < static_cast<s32>(m_nNumNearPeds); i++) {
        CPed* nearPed = m_apNearPeds[i];
        if (nearPed->CharCreatedBy != 1) {
            continue;
        }
        s32 nearState = nearPed->m_nPedState;
        if (nearState == 0x37 || nearState == 0x3A || nearState == 0x39) {
            continue;
        }
        if (!nearPed->GetIsOnScreen()) {
            nearPed->FlagToDestroyWhenNextProcessed();
        } else if (nearPed->m_objective == 0) {
            nearPed->SetFindPathAndFlee(this, 5000);
            nearPed->m_nPedFlags0 |= 0x40000000ULL;
            ClearNextPathNode(nearPed);
            nearPed->SetMoveState(2);
        } else {
            if (nearState == 0x3B || nearState == 0x3D) {
                nearPed->QuitEnteringCar();
            }
            nearPed->ClearObjective();
        }
    }

    CVectorPad refPos;
    if (IsPedInVehicle() != 0 && m_pMyVehicle != NULL) {
        refPos = m_pMyVehicle->m_matrix.pos;
    } else {
        refPos = m_matrix.pos;
    }

    CVectorPad pos = m_matrix.pos;
    s16 foundCount = 0;
    CEntity* entities[8];
    CWorld_FindObjectsInRange(15.0f, &pos, 1, &foundCount, 6, entities, 0, 1, 0);
    for (s32 i = 0; i < static_cast<s32>(foundCount); i++) {
        CVehicle* veh = static_cast<CVehicle*>(entities[i]);
        if (veh->m_nVehicleCreatedBy != 2 &&
            veh->m_nEntityStatus != 0 && veh->m_nEntityStatus != 0xD) {
            f32 dx = veh->m_matrix.pos.x - refPos.x;
            f32 dy = veh->m_matrix.pos.y - refPos.y;
            f32 dz = veh->m_matrix.pos.z - refPos.z;
            if (dx * dx + dy * dy + dz * dz > 25.0f) {
                veh->AutoPilot.m_nTempAction = TEMPACT_WAIT;
                veh->AutoPilot.m_nTimeTempAction = CTimer::m_snTimeInMilliseconds + 5000;
            } else {
                if (veh->m_matrix.up.x * (-dx) + veh->m_matrix.up.y * (-dy) > 0.0f) {
                    veh->AutoPilot.m_nTempAction = TEMPACT_REVERSE;
                } else {
                    veh->AutoPilot.m_nTempAction = TEMPACT_GOFORWARD;
                }
                veh->AutoPilot.m_nTimeTempAction = CTimer::m_snTimeInMilliseconds + 2000;
            }
            CCarCtrl_PossiblyRemoveVehicle(veh);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00237c30);
#endif

#ifdef NON_MATCHING
CPlayerInfo* CPlayerPed::GetPlayerInfoForThisPlayerPed() {
    CPlayerInfo* playerInfo = reinterpret_cast<CPlayerInfo*>(gPlayers);
    if (playerInfo->m_pPed != this) {
        return NULL;
    }
    return playerInfo;
}
#else
extern "C" void* FUN_00237fb0(void* ped) {
    if (*(void**)gPlayers != ped) {
        return NULL;
    }
    return gPlayers;
}
#endif

#ifdef NON_MATCHING
void CPlayerPed::ProcessPedStateC() {
    if (m_nPedState == 0xC) {
        CCamera_ClearPlayerWeaponMode(D_006F44D0);
    }
}
#else
extern "C" void FUN_00237fc8(void* ped) {
    if (*(s32*)((u8*)ped + 0x8C4) == 0xC) {
        CCamera_ClearPlayerWeaponMode(D_006F44D0);
    }
}
#endif

#ifdef NON_MATCHING
void CPlayerPed::IncrementPedTemper(s64 allowCycle) {
    CPedStats* stats = m_pedStats;
    if (stats->m_temper < 0x34) {
        stats->m_temper++;
    } else if (allowCycle != 0) {
        if (stats->m_temper < 0x37) {
            stats->m_temper++;
        } else {
            stats->m_temper = 0x2E;
        }
    }
}
#else
extern "C" void FUN_00237ff8(void* ped, s64 flag) {
    u8* data = *(u8**)((u8*)ped + 0x554);
    if ((s8)data[0x17] < 0x34) {
        data[0x17]++;
    } else if (flag != 0) {
        if ((s8)data[0x17] < 0x37) {
            data[0x17]++;
        } else {
            data[0x17] = 0x2E;
        }
    }
}
#endif

#ifdef NON_MATCHING
void CPlayerPed::ClearAdrenaline() {
    if (m_bAdrenalineActive && m_nAdrenalineTime != 0) {
        m_nAdrenalineTime = 0;
        CTimer::ms_fTimeScale = 1.0f;
    }
}
#else
extern "C" void FUN_00238038(void* ped) {
    u8* p = (u8*)ped;
    if ((*(u64*)(p + 0xCC8) & 0x80000000000ULL) && *(s32*)(p + 0xC88) != 0) {
        *(s32*)(p + 0xC88) = 0;
        ms_fTimeScale = 1.0f;
    }
}
#endif

#ifdef NON_MATCHING
void CPlayerPed::FindNewAttackPoints() {
    if (((CTimer::m_FrameCounter + 2) & 0xF) == 0) {
        m_bAttackPointsUpdated = false;
        return;
    }
    if (m_bAttackPointsUpdated) {
        return;
    }
    m_bAttackPointsUpdated = true;
    CRect unusedRect;
    CRect_Ctor(&unusedRect);

    CPlayerPedData* data = m_pPlayerData;
    s32 count = 0;
    for (s32 i = 0; i < 6; i++) {
        CPlayerPedDataSlot& slot = data->m_aSlots[i];
        CPed* cop = static_cast<CPed*>(slot.m_pEntity);
        if (cop == NULL || cop->m_nPedState == 0x3A || cop->m_pedInObjective != this) {
            slot.m_vecPos.x = 0.0f;
            slot.m_vecPos.y = 0.0f;
            slot.m_vecPos.z = 0.0f;
            slot.m_pEntity = NULL;
            slot.m_nFlags &= ~1U;
        }
    }

    CVectorPad pos = m_matrix.pos;
    s16 foundCount = 0;
    CEntity* entities[8];
    CWorld_FindObjectsInRange(18.0f, &pos, 1, &foundCount, 6, entities, 1, 0, 0);
    const u16* models = reinterpret_cast<const u16*>(D_0048A040);
    for (s32 i = 0; i < static_cast<s32>(foundCount); i++) {
        CEntity* ent = entities[i];
        u16 mid = static_cast<u16>(ent->m_nModelIndex);
        bool bIsPoliceModel = (mid == models[0x16/2] || mid == models[0x18/2] || mid == models[0x1A/2] ||
                               mid == models[0x1C/2] || mid == models[0xD2/2] || mid == models[0xD4/2] ||
                               mid == models[0xD6/2] || mid == models[0xD8/2] || mid == models[0xDA/2] ||
                               mid == models[0xDC/2] || mid == models[0xDE/2] || mid == models[0xE0/2]);
        bool bIsObject = ent->IsObject();
        if ((bIsObject && static_cast<CObject*>(ent)->m_nSpecialCollisionResponseCases != 4) ||
            bIsPoliceModel) {
            f32 sideOff = 0.0f, fwdOff = 0.0f;
            if (mid == models[2/2] || mid == models[0xEA/2]) {
                sideOff = 2.957f; fwdOff = 0.147f;
            } else if (mid == models[0xA/2] || mid == models[0x10/2] || mid == models[0xD0/2]) {
                sideOff = 0.744f;
            } else if (mid == models[0xC/2]) {
                sideOff = 0.043f;
            } else if (mid == models[0xE/2]) {
                sideOff = 1.143f; fwdOff = 0.145f;
            } else if (mid == models[0xE6/2] || mid == models[0xEC/2] || bIsPoliceModel) {
                sideOff = 0.0f;
            } else {
                continue;
            }
            f32 wx = ent->m_matrix.pos.x + fwdOff * ent->m_matrix.up.x + sideOff * ent->m_matrix.right.x;
            f32 wy = ent->m_matrix.pos.y + fwdOff * ent->m_matrix.up.y + sideOff * ent->m_matrix.right.y;
            f32 wz = ent->m_matrix.pos.z;
            f32 dx = m_matrix.pos.x - wx;
            f32 dy = m_matrix.pos.y - wy;
            f32 dz = m_matrix.pos.z - wz;
            f32 d2 = dx * dx + dy * dy + dz * dz;
            if (d2 > 0.0f) {
                f32 inv = rsqrtf_ee(d2);
                dx *= inv;
                dy *= inv;
                dz *= inv;
            } else {
                dx = 1.0f;
            }
            CVectorPad pt;
            pt.x = wx - (dx + dx);
            pt.y = wy - (dy + dy);
            pt.z = wz - (dz + dz);
            FUN_00406ef8(&pt, 0);
            if (FUN_00406e18(-1.0f, &pt, -1, 0) != 0) {
                CPlayerPedDataSlot& slot = data->m_aSlots[count];
                slot.m_nFlags |= 1U;
                slot.m_vecPos = pt;
                count++;
            }
        }
    }

    CPathNode* nodes[32];
    s32 tries = 0;
    s32 n1 = RecordNodesInCircle(25.0f, gThePaths, &m_matrix.pos, 1, 0x1E, nodes, 1, 0, 0) - 1;
    for (s32 idx = n1; count < 6 && idx >= 0; ) {
        CVectorPad pt = nodes[idx]->GetPos();
        pt.x += -1.0f + 2.0f * RandFloat01();
        pt.y += -1.0f + 2.0f * RandFloat01();
        f32 dx = pt.x - m_matrix.pos.x;
        f32 dy = pt.y - m_matrix.pos.y;
        if (CVectorSqrt(dx * dx + dy * dy) > 3.5f) {
            FUN_00406ef8(&pt, 0);
            tries++;
            if (FUN_00406e18(-1.0f, &pt, -1, 0) != 0) {
                CPlayerPedDataSlot& slot = data->m_aSlots[count];
                slot.m_vecPos = pt;
                slot.m_nFlags &= ~1U;
                count++;
                tries = 0;
            }
        }
        if (tries > 2 || tries == 0) {
            idx--;
        }
    }

    s32 n2 = RecordNodesInCircle(30.0f, gThePaths, &m_matrix.pos, 0, 0x1E, nodes, 1, 0, 0) - 1;
    for (s32 idx = n2; count < 6 && idx >= 0; ) {
        CVectorPad pt = nodes[idx]->GetPos();
        tries++;
        pt.x += -2.0f + 4.0f * RandFloat01();
        pt.y += -2.0f + 4.0f * RandFloat01();
        f32 dx = pt.x - m_matrix.pos.x;
        f32 dy = pt.y - m_matrix.pos.y;
        if (CVectorSqrt(dx * dx + dy * dy) > 3.5f) {
            FUN_00406ef8(&pt, 0);
            if (FUN_00406e18(-1.0f, &pt, -1, 0) != 0) {
                CPlayerPedDataSlot& slot = data->m_aSlots[count];
                slot.m_vecPos = pt;
                slot.m_nFlags &= ~1U;
                count++;
                tries = 0;
            }
        }
        if (tries > 2 || tries == 0) {
            idx--;
        }
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00238078);
#endif

#ifdef NON_MATCHING
void CPlayerPed::UpdateMeleeAttackers() {
    if (((CTimer::m_FrameCounter + m_nRandomSeed + 7) & 3) == 0) {
        CVectorPad attackCoord;
        GetMeleeAttackCoords(attackCoord, static_cast<s8>(m_nAttackDirToCheck), 2.0f);
        s16 dir = m_nAttackDirToCheck;
        if (CWorld::GetIsLineOfSightClear(&m_matrix.pos, &attackCoord, 1, 1, 0, 1, 0, 0) == 0) {
            m_pPlayerData->m_apMeleeList[dir] = this;
        } else {
            CPed* cur = m_pPlayerData->m_apMeleeList[dir];
            if (CWorld_TestSphereAgainstWorld(0.4f, &attackCoord, cur, 1, 1, 0, 1, 0, 0) != NULL) {
                m_pPlayerData->m_apMeleeList[dir] = this;
            } else if (m_pPlayerData->m_apMeleeList[dir] == this) {
                m_pPlayerData->m_apMeleeList[dir] = NULL;
            }
        }
        s16 nextDir = m_nAttackDirToCheck + 1;
        if (nextDir > 5) {
            nextDir = 0;
        }
        m_nAttackDirToCheck = nextDir;
    }

    for (s32 i = 0; i < 6; i++) {
        CPed* victim = m_pPlayerData->m_apMeleeList[i];
        if (victim != NULL && victim != this) {
            if (victim->m_nPedState == 0x3A || victim->m_pedInObjective != this) {
                m_pPlayerData->m_apMeleeList[i] = NULL;
            } else {
                s32 objective = victim->m_objective;
                if (objective == 8 || objective == 9 || objective == 0x32) {
                    CVectorPad attackCoord;
                    GetMeleeAttackCoords(attackCoord, static_cast<s8>(i), 2.0f);
                    f32 dx = attackCoord.x - m_matrix.pos.x;
                    f32 dy = attackCoord.y - m_matrix.pos.y;
                    f32 dz = attackCoord.z - m_matrix.pos.z;
                    if (dx * dx + dy * dy + dz * dz > 12.25f) {
                        m_pPlayerData->m_apMeleeList[i] = NULL;
                    }
                } else {
                    m_pPlayerData->m_apMeleeList[i] = NULL;
                }
            }
        }
    }

    if (m_pPlayerData->m_apMeleeList[0] == this &&
        m_pPlayerData->m_apMeleeList[1] == this &&
        m_pPlayerData->m_apMeleeList[2] == this &&
        m_pPlayerData->m_apMeleeList[4] == this &&
        m_pPlayerData->m_apMeleeList[5] == this) {
        m_bNoAttackPointAvailable = true;
    } else {
        m_bNoAttackPointAvailable = false;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00238bb0);
#endif

#ifdef NON_MATCHING
void CPlayerPed::GetMeleeAttackCoords(CVectorPad& coords, s8 dir, f32 dist) {
    coords = m_matrix.pos;
    switch (dir) {
    case 0:
        coords.y += dist;
        break;
    case 1:
        coords.x += dist * 0.8660254f;
        coords.y += dist * 0.5f;
        break;
    case 2:
        coords.x += dist * 0.8660254f;
        coords.y -= dist * 0.5f;
        break;
    case 3:
        coords.y -= dist;
        break;
    case 4:
        coords.x -= dist * 0.8660254f;
        coords.y -= dist * 0.5f;
        break;
    case 5:
        coords.x -= dist * 0.8660254f;
        coords.y += dist * 0.5f;
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00238eb8);
#endif

#ifdef NON_MATCHING
void CPlayerPed::RemovePedFromMeleeList(CPed* ped) {
    for (s32 i = 0; i < 6; i++) {
        if (m_pPlayerData->m_apMeleeList[i] == ped) {
            m_pPlayerData->m_apMeleeList[i] = NULL;
            ped->m_attackTimer = 0;
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00238ff0);
#endif

#ifdef NON_MATCHING
void CPlayerPed::SetNearbyPedsToInteractWithPlayer() {
    if (D_00489F8C != 0) {
        return;
    }
    for (s32 i = 0; i < static_cast<s32>(m_nNumNearPeds); i++) {
        CPed* nearPed = m_apNearPeds[i];
        if (nearPed == NULL || nearPed->m_objectiveTimer >= CTimer::m_snTimeInMilliseconds) {
            continue;
        }
        if (CTheScripts_IsPlayerOnAMission() != 0) {
            continue;
        }
        s16 modelIndex = nearPed->m_nModelIndex;
        if (CPopulation_IsSkate(modelIndex) != 0) {
            CVectorPad dirToMe = m_matrix.pos - nearPed->m_matrix.pos;
            dirToMe.Normalise();
            CVectorPad distToMe = nearPed->m_matrix.pos - m_matrix.pos;
            if (DotProduct(dirToMe, nearPed->m_matrix.up) > 0.707f &&
                DotProduct(nearPed->m_matrix.up, m_matrix.up) < -0.707f &&
                distToMe.MagnitudeSqr() < 9.0f &&
                nearPed->m_objective == 0) {
                ::SetPedObjectiveWithTarget(nearPed, 0x33, this);
                nearPed->m_objectiveTimer = CTimer::m_snTimeInMilliseconds + 10000;
                CPed_Say(nearPed, 0x93);
            }
        } else if (CPopulation_IsSpecialDriverModel(modelIndex) != 0 && IsPedInVehicle() != 0 &&
                   m_pMyVehicle != NULL && IsVehicleNormal(m_pMyVehicle) != 0) {
            CVehicle* veh = m_pMyVehicle;
            if (veh->m_vehType == 0) {
                CVectorPad distToVeh = nearPed->m_matrix.pos - veh->m_matrix.pos;
                typedef bool (*IsRoomForPedToLeaveCarFn)(CVehicle*, u32, CVectorPad*);
                if (distToVeh.MagnitudeSqr() < 25.0f &&
                    ((IsRoomForPedToLeaveCarFn)((void**)veh->m_vtable)[0xB4 / 4])(
                        veh, CAR_DOOR_LF, NULL) &&
                    nearPed->m_objective == 0) {
                    ::SetPedObjectiveWithTarget(nearPed, 0x1F, veh);
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00239040);
#endif

INCLUDE_ASM("asm/nonmatchings/playerped", func_00239398);

#ifdef NON_MATCHING
u8* CPlayerPed::GetPlayerFlagsD12() {
    return &m_nPlayerFlagsD12;
}
#else
extern "C" void* FUN_002393a0(void* ped) {
    return (u8*)ped + 0xD12;
}
#endif

#ifdef NON_MATCHING
s32 CPlayerPed::IsPowerupActive() {
    if (FUN_00239420(this) != 0) return 1;
    if (FUN_00239430(this) != 0) return 1;
    if (FUN_00239440(this) != 0) return 1;
    if (CDarkel_FrenzyOnGoing() != 0) return 1;
    if ((m_nPlayerFlagsD12 & 0x10) != 0) return 1;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002393a8);
#endif

#ifdef NON_MATCHING
extern "C" u8 IsPowerupFlag0Set(const CPlayerPed* ped) __asm__("FUN_00239420");
extern "C" u8 IsPowerupFlag0Set(const CPlayerPed* ped) {
    return ped->m_nPlayerFlagsD12 & 1;
}
#else
extern "C" u8 FUN_00239420(void* ped) {
    return ((u8*)ped)[0xD12] & 1;
}
#endif

#ifdef NON_MATCHING
extern "C" u8 IsPowerupFlag1Set(const CPlayerPed* ped) __asm__("FUN_00239430");
extern "C" u8 IsPowerupFlag1Set(const CPlayerPed* ped) {
    return (ped->m_nPlayerFlagsD12 >> 1) & 1;
}
#else
extern "C" u8 FUN_00239430(void* ped) {
    return (((u8*)ped)[0xD12] >> 1) & 1;
}
#endif

#ifdef NON_MATCHING
extern "C" u8 IsPowerupFlag2Set(const CPlayerPed* ped) __asm__("FUN_00239440");
extern "C" u8 IsPowerupFlag2Set(const CPlayerPed* ped) {
    return (ped->m_nPlayerFlagsD12 >> 2) & 1;
}
#else
extern "C" u8 FUN_00239440(void* ped) {
    return (((u8*)ped)[0xD12] >> 2) & 1;
}
#endif

#ifdef NON_MATCHING
void CPlayerPed::ClearPowerupEffects() {
    if ((m_nPlayerFlagsD12 & 0x10) != 0) {
        CVehicle* veh = m_pMyVehicle;
        if (veh != NULL) {
            if (veh->m_vehType == 0) {
                static_cast<CAutomobile*>(veh)->m_fTraction = 1.0f;
            } else {
                static_cast<CBike*>(veh)->m_fTraction = 1.0f;
            }
        }
    }
    m_nFieldCF0 = 0;
    m_nPlayerFlagsD12 = 0;
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00239450);
#endif

#ifdef NON_MATCHING
void CPlayerPed_Stub2394a8() __asm__("FUN_002394a8");
void CPlayerPed_Stub2394a8() {
}

void CPlayerPed_Stub2394b0() __asm__("FUN_002394b0");
void CPlayerPed_Stub2394b0() {
}

void CPlayerPed_Stub2394b8() __asm__("FUN_002394b8");
void CPlayerPed_Stub2394b8() {
}
#else
extern "C" {
void FUN_002394a8(void) {
}

void FUN_002394b0(void) {
}

void FUN_002394b8(void) {
}
}
#endif

#ifdef NON_MATCHING
extern "C" void PlayerPed_Stub002394c0(void) __asm__("FUN_002394c0");
extern "C" void PlayerPed_Stub002394c0(void) {
}
#else
extern "C" {
void FUN_002394c0(void) {
}
}
#endif

INCLUDE_ASM("asm/nonmatchings/playerped", func_002394C8);

#ifdef NON_MATCHING
void CPlayerPed::StartFreeAim() {
    m_nPrevWeaponSlot = -1;
    m_bFreeAimActive = true;
    CVectorPad pos;
    CalculateFreeAimTarget(&pos);
    m_pAimDummy->SetPosn(pos.x, pos.y, pos.z);
    CVectorPad camPos;
    GetLockOnCameraTarget(&camPos, &TheCamera.Cams[TheCamera.ActiveCam], this);
    const CVectorPad& aimPos = m_pAimDummy->m_matrix.pos;
    f32 dx = aimPos.x - camPos.x;
    f32 dy = aimPos.y - camPos.y;
    f32 dz = aimPos.z - camPos.z;
    f32 angle = CGeneral_GetAngleBetweenPoints(dx, dy, 0.0f, 0.0f) -
                CGeneral_GetAngleBetweenPoints(m_matrix.up.x, m_matrix.up.y, 0.0f, 0.0f);
    f32 diff = CGeneral::LimitAngle(angle);
    if (diff <= -110.0f || diff >= 110.0f) {
        f32 distSq = dx * dx + dy * dy + dz * dz;
        if (distSq > 0.0f) {
            f32 inv = rsqrtf_ee(distSq);
            dx *= inv;
            dy *= inv;
            dz *= inv;
        } else {
            dx = 1.0f;
        }
        f32 dir = CVectorAtan2(-dx, dy);
        m_fRotationDest = dir;
        m_fRotationCur = dir;
    }
    m_nPedFlags0 |= 0x400ULL;
    CVectorPad drawPos = m_pAimDummy->m_matrix.pos;
    FUN_00318de8(0.8f, &drawPos, 0xFF, 0xFF, 0xFF, 0xFF, m_pAimDummy);
    SetWeaponLockOnTarget(m_pAimDummy);
    D_00486F78 = 1;
    SetPointGunAt(this, m_pAimDummy, 0);
    if (m_bFreeAimActive && m_pMyVehicle != NULL && IsPedInVehicle() != 0) {
        CVehicle* veh = m_pMyVehicle;
        m_vecAimCarPos = veh->m_matrix.pos;
        CPed_SetVehicleAnim(this, 0);
        FUN_00178770(m_pRwObject, 0);
        if (veh->m_vehType != 6) {
            CAnimBlendAssociation* assoc;
            if (veh->GetPassenger(1) == this || veh->GetPassenger(3) == this) {
                m_nPedFlags |= 0x8000000000000000ULL;
                assoc = static_cast<CAnimBlendAssociation*>(
                    CPed_AddAnimation(this, m_pRwObject, 0x3B, 0xF2));
            } else {
                m_nPedFlags &= ~0x8000000000000000ULL;
                assoc = static_cast<CAnimBlendAssociation*>(
                    CPed_AddAnimation(this, m_pRwObject, 0x3B, 0xEB));
            }
            CAnimBlendAssociation_SetFinishCallback(assoc, (void*)SwimClimbFinishCB, this);
        }
        CVectorPad targetPos;
        CalculateFreeAimTarget(&targetPos);
        m_pAimDummy->SetPosn(targetPos.x, targetPos.y, targetPos.z);
        m_nPedFlags2 |= 1ULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002394d8);
#endif

#ifdef NON_MATCHING
CVectorPad* CPlayerPed::CalculateFreeAimTarget(CVectorPad* out) {
    CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(
        GetWeaponInfoForType(GetWeapon()->m_eWeaponType));
    CVehicle* veh = m_pMyVehicle;
    if (!(m_bFreeAimActive && veh != NULL && IsPedInVehicle() != 0)) {
        if (m_nPedState != 0x33) {
            CEntity* target = m_pPointGunAt;
            if (target == NULL) {
                CVectorPad bonePos;
                CPed_TransformToNode(this, &bonePos, 6);
                f32 range = weaponInfo->m_fRange;
                out->x = bonePos.x + range * m_matrix.up.x;
                out->y = bonePos.y + range * m_matrix.up.y;
                out->z = bonePos.z + range * m_matrix.up.z;
                out->pad = bonePos.pad;
                return out;
            }

            CVectorPad forward = m_matrix.up;
            forward.Normalise();
            CVectorPad toTarget = target->m_matrix.pos - m_matrix.pos;
            toTarget.Normalise();
            f32 dot = DotProduct(forward, toTarget);
            Acos(dot);

            CMatrix invPedMat;
            invPedMat.right.x = m_matrix.right.x;
            invPedMat.right.y = m_matrix.up.x;
            invPedMat.right.z = m_matrix.at.x;
            invPedMat.right.pad = 0.0f;
            invPedMat.up.x = m_matrix.right.y;
            invPedMat.up.y = m_matrix.up.y;
            invPedMat.up.z = m_matrix.at.y;
            invPedMat.up.pad = 0.0f;
            invPedMat.at.x = m_matrix.right.z;
            invPedMat.at.y = m_matrix.up.z;
            invPedMat.at.z = m_matrix.at.z;
            invPedMat.at.pad = 0.0f;
            invPedMat.pos.x = -(invPedMat.right.x * m_matrix.pos.x +
                                invPedMat.up.x * m_matrix.pos.y +
                                invPedMat.at.x * m_matrix.pos.z);
            invPedMat.pos.y = -(invPedMat.right.y * m_matrix.pos.x +
                                invPedMat.up.y * m_matrix.pos.y +
                                invPedMat.at.y * m_matrix.pos.z);
            invPedMat.pos.z = -(invPedMat.right.z * m_matrix.pos.x +
                                invPedMat.up.z * m_matrix.pos.y +
                                invPedMat.at.z * m_matrix.pos.z);
            invPedMat.pos.pad = 1.0f;

            f32 localX = invPedMat.right.x * target->m_matrix.pos.x +
                         invPedMat.up.x * target->m_matrix.pos.y +
                         invPedMat.at.x * target->m_matrix.pos.z +
                         invPedMat.pos.x;
            f32 localY = invPedMat.right.y * target->m_matrix.pos.x +
                         invPedMat.up.y * target->m_matrix.pos.y +
                         invPedMat.at.y * target->m_matrix.pos.z +
                         invPedMat.pos.y;
            f32 localZ = invPedMat.right.z * target->m_matrix.pos.x +
                         invPedMat.up.z * target->m_matrix.pos.y +
                         invPedMat.at.z * target->m_matrix.pos.z +
                         invPedMat.pos.z;

            if (dot >= GameCos(1.9198622f)) {
                CVectorPad local(localX, localY, localZ);
                local.Normalise();
                local *= 15.0f;
                out->x = m_matrix.right.x * local.x + m_matrix.up.x * local.y +
                         m_matrix.at.x * local.z + m_matrix.pos.x;
                out->y = m_matrix.right.y * local.x + m_matrix.up.y * local.y +
                         m_matrix.at.y * local.z + m_matrix.pos.y;
                out->z = m_matrix.right.z * local.x + m_matrix.up.z * local.y +
                         m_matrix.at.z * local.z + m_matrix.pos.z;
            } else {
                f32 angleDeg = (localX < 0.0f) ? 105.0f : -105.0f;
                f32 angleRad = angleDeg * 0.017453294f;
                f32 c = GameCos(angleRad);
                f32 s = GameSin(angleRad);
                f32 ux = m_matrix.up.x * 15.0f;
                f32 uy = m_matrix.up.y * 15.0f;
                out->x = c * ux - s * uy + m_matrix.pos.x;
                out->y = s * ux + c * uy + m_matrix.pos.y;
                out->z = target->m_matrix.pos.z;
            }
            return out;
        }
    }

    f32 range = weaponInfo->m_fRange;
    if ((m_nPlayerFlagsCC8 & 0x10000000000000ULL) != 0) {
        out->x = veh->m_matrix.pos.x + range * veh->m_matrix.up.x;
        out->y = veh->m_matrix.pos.y + range * veh->m_matrix.up.y;
        out->z = veh->m_matrix.pos.z + range * veh->m_matrix.up.z;
    } else if (bFadeOut) {
        out->x = veh->m_matrix.pos.x - range * veh->m_matrix.right.x;
        out->y = veh->m_matrix.pos.y - range * veh->m_matrix.right.y;
        out->z = veh->m_matrix.pos.z - range * veh->m_matrix.right.z;
    } else {
        out->x = veh->m_matrix.pos.x + range * veh->m_matrix.right.x;
        out->y = veh->m_matrix.pos.y + range * veh->m_matrix.right.y;
        out->z = veh->m_matrix.pos.z + range * veh->m_matrix.right.z;
    }
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00239888);
#endif

#ifdef NON_MATCHING
extern "C" void CPlayerPed_UpdateIfNotFlag51(CPed* ped) __asm__("FUN_0023a2c8");
extern "C" void CPlayerPed_UpdateIfNotFlag51(CPed* ped) {
    if (!(ped->m_nFlags & 0x8000000000000ULL)) {
        FUN_00201300(ped);
    }
}
#else
extern "C" void FUN_0023a2c8(void* ped) {
    if (!(*(u64*)((u8*)ped + 0x48) & 0x8000000000000ULL)) {
        FUN_00201300(ped);
    }
}
#endif

#ifdef NON_MATCHING
extern "C" void CPlayerPed_UpdateSubobject900(CPed* ped) __asm__("FUN_0023a300");
extern "C" void CPlayerPed_UpdateSubobject900(CPed* ped) {
    FUN_003aac38(&ped->m_nUnk900);
}
#else
extern "C" void FUN_0023a300(void* ped) {
    FUN_003aac38((u8*)ped + 0x900);
}
#endif

#ifdef NON_MATCHING
void CPlayerPed::ClearWeaponTarget(s32 keepTarget) {
    if (m_nPedType == 0) {
        SetWeaponLockOnTarget(NULL);
        CPedHostInfo* hostInfo = GetPedHostInfo();
        if (!((hostInfo->m_nFlags >> 9) & 1)) {
            CPedHostInfo* hostInfo2 = GetPedHostInfo();
            hostInfo2->SetPartner(this, NULL, 0);
        }
        CCamera_ClearPlayerWeaponMode(&TheCamera);
        ClearWeaponChangeState();
    }
    CPed_ClearPointGunAt(this);
    m_bFreeAimActive = false;
    if (keepTarget == 0) {
        m_pSecondaryTarget = NULL;
    }
    if ((m_nPedFlags2 & 1ULL) != 0) {
        m_pLookTarget = NULL;
        m_nPedFlags2 &= ~1ULL;
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a320);
#endif

#ifdef NON_MATCHING
void CPlayerPed::RotatePlayerToTrackTarget(void) {
    CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(
        GetWeaponInfoForType(GetWeapon()->m_eWeaponType));
    if (weaponInfo->IsFlagSet(0x80000000U) || m_nPedState == 0x11) {
        return;
    }
    if (GetPedHostInfo()->GetAnimId(this) != 5) {
        return;
    }

    CEntity* target = m_pPointGunAt;
    f32 angleToFace = CVectorAtan2(m_matrix.pos.x - target->m_matrix.pos.x,
                                   target->m_matrix.pos.y - m_matrix.pos.y);
    f32 angleDiff = NormaliseAngle(m_fRotationCur - angleToFace);
    const f32 kMaxAngle = 0.43633235f; // 25 degrees
    if (angleDiff < -kMaxAngle) {
        angleDiff += kMaxAngle;
    } else if (angleDiff > kMaxAngle) {
        angleDiff -= kMaxAngle;
    } else {
        return;
    }
    m_fRotationCur -= angleDiff;
    m_fRotationDest -= angleDiff;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a420);
#endif

#ifdef NON_MATCHING
bool CPlayerPed::MovementDisabledBecauseOfTargeting(void) {
    CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(
        GetWeaponInfoForType(GetWeapon()->m_eWeaponType));
    if (!weaponInfo->IsFlagSet(0x80000000U) && m_pPointGunAt != NULL) {
        return true;
    }
    return m_bFreeAimActive;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a538);
#endif

#ifdef NON_MATCHING
bool CPlayerPed::CanIKReachThisTarget(const CVector& target, CWeapon* weapon, bool zRotImportant) {
    if (zRotImportant) {
        f32 angleToFace = CVectorAtan2(m_matrix.pos.x - target.x, target.y - m_matrix.pos.y);
        f32 angleDiff = NormaliseAngle(angleToFace - m_fRotationCur);
        if (angleDiff < 0.0f) {
            angleDiff = -angleDiff;
        }
        CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(
            GetWeaponInfoForType(weapon->m_eWeaponType));
        if (!weaponInfo->IsFlagSet(0x80000000U) && angleDiff > 1.5707964f) {
            return false;
        }
    }

    CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(
        GetWeaponInfoForType(weapon->m_eWeaponType));
    if (weaponInfo->IsFlagSet(0x80000000U)) {
        return true;
    }

    f32 dx = target.x - m_matrix.pos.x;
    f32 dy = target.y - m_matrix.pos.y;
    f32 dz = target.z - m_matrix.pos.z;
    if (dz < 0.0f) {
        dz = -dz;
    }
    return dz <= CVectorSqrt(dx * dx + dy * dy);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a5a8);
#endif

#ifdef NON_MATCHING
void CPlayerPed::AddTargettableObject(s32 objectHandle) {
    for (s32 i = 0; i < 4; i++) {
        if (m_anTargettableObjects[i] == objectHandle) {
            return;
        }
    }
    for (s32 i = 0; i < 4; i++) {
        if (CObjectPool_GetAt(CPools::ms_pObjectPool, m_anTargettableObjects[i]) == 0) {
            m_anTargettableObjects[i] = objectHandle;
            return;
        }
    }
}
#else
extern "C" void FUN_0023a6d0(void* ped, s32 pedHandle) {
    s32* arr = (s32*)((u8*)ped + 0xC78);
    for (s32 i = 0; i < 4; i++) {
        if (arr[i] == pedHandle) return;
    }
    for (s32 i = 0; i < 4; i++) {
        if (CObjectPool_GetAt(ms_pObjectPool, arr[i]) == 0) {
            arr[i] = pedHandle;
            return;
        }
    }
}
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
bool CPlayerPed::DoesTargetHaveToBeBroken(const CVector& target, CWeapon* weaponUsed) {
    if (m_bFreeAimActive) {
        return false;
    }
    f32 dx = target.x - m_matrix.pos.x;
    f32 dy = target.y - m_matrix.pos.y;
    f32 dz = target.z - m_matrix.pos.z;
    CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(
        GetWeaponInfoForType(weaponUsed->m_eWeaponType));
    return CVectorSqrt(dx * dx + dy * dy + dz * dz) > weaponInfo->m_fRange;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a768);
#endif

#ifdef NON_MATCHING
void* CPlayerPed::GetActiveSubDataA(void) {
    if (D_0048A630 != 0) {
        return &m_sub7E0;
    }
    return m_pPlayerData->m_aSub04;
}

void* CPlayerPed::GetActiveSubDataB(void) {
    if (D_0048A630 != 0) {
        return &m_sub7E0;
    }
    return m_pPlayerData->m_aSub04;
}
#else
extern "C" void* func_0023A810(void* ped) {
    if (D_0048A630 != 0) {
        return (u8*)ped + 0x7E0;
    }
    return *(u8**)((u8*)ped + 0xCEC) + 4;
}

extern "C" void* func_0023A838(void* ped) {
    if (D_0048A630 != 0) {
        return (u8*)ped + 0x7E0;
    }
    return *(u8**)((u8*)ped + 0xCEC) + 4;
}
#endif

#ifdef NON_MATCHING
extern "C" void* GetPlayerDataTask(CPlayerPed* ped) __asm__("FUN_0023a860");
extern "C" void* GetPlayerDataTask(CPlayerPed* ped) {
    return ped->m_pPlayerData->m_aTask;
}
#else
extern "C" void* FUN_0023a860(void* ped) {
    return *(u8**)((u8*)ped + 0xCEC) + 0x9C;
}
#endif

#ifdef NON_MATCHING
s32 CPlayerPed::UpdateSprintBreath(f32 amount, s32 restore) {
    f32 delta = CTimer::ms_fTimeStep * amount;
    if (restore == 0) {
        f32 breath = m_fBreath + delta * 0.5f;
        if (breath > m_fMaxBreath) {
            breath = m_fMaxBreath;
        }
        m_fBreath = breath;
        return 0;
    }
    CPlayerInfo* players = reinterpret_cast<CPlayerInfo*>(gPlayers);
    if (players[PlayerInFocus].m_bInfiniteSprint != 0 || m_bAdrenalineActive || amount == 0.0f) {
        return 1;
    }
    if (m_fBreath > -100.0f) {
        f32 breath = m_fBreath - delta;
        if (breath < -100.0f) {
            breath = -100.0f;
        }
        m_fBreath = breath;
        return 1;
    }
    return 0;
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a870);
#endif

#ifdef NON_MATCHING
struct CSprintEnergyInfo {
    f32 m_fRestoreRate;    // 0x00
    f32 m_fAccelDrainRate; // 0x04
    f32 m_fIdleDrainRate;  // 0x08
    f32 m_fHighThreshold;  // 0x0C
    f32 m_fMaxEnergy;      // 0x10
    f32 m_fLowDrainRate;   // 0x14
    f32 m_fHighDrainRate;  // 0x18
    f32 m_fSpeedBonus;     // 0x1C
};

f32 CPlayerPed::ProcessSprintEnergy(s32 type) {
    void* pad = FUN_00230328();
    bool bCanSprint = false;
    if (!m_bDisableSprintEnergy && (m_fSprintEnergy > 0.0f || m_fBreath > 0.0f)) {
        bCanSprint = true;
    }

    CSprintEnergyInfo* info = reinterpret_cast<CSprintEnergyInfo*>(D_00486F90) + type;
    if (FUN_002861f0(pad) != 0 && bCanSprint) {
        f32 energy = m_fSprintEnergy + info->m_fRestoreRate;
        if (energy > info->m_fMaxEnergy) {
            energy = info->m_fMaxEnergy;
        }
        m_fSprintEnergy = energy;
    } else if (FUN_00286580(pad) != 0 && bCanSprint) {
        f32 energy = m_fSprintEnergy - info->m_fAccelDrainRate * CTimer::ms_fTimeStep;
        if (energy < 1.0f) {
            energy = 1.0f;
        }
        m_fSprintEnergy = energy;
    } else if (m_fSprintEnergy > 0.0f) {
        f32 energy = m_fSprintEnergy - info->m_fIdleDrainRate * CTimer::ms_fTimeStep;
        if (energy < 0.0f) {
            energy = 0.0f;
        }
        m_fSprintEnergy = energy;
    }

    f32 energy = m_fSprintEnergy;
    f32 mult = 0.0f;
    f32 drainRate = 1.0f;
    if (energy > info->m_fHighThreshold) {
        mult = energy / info->m_fHighThreshold;
        drainRate = info->m_fHighDrainRate;
    } else if (energy > 0.0f && bCanSprint) {
        mult = 1.0f;
        drainRate = info->m_fLowDrainRate;
    }
    if (mult > 0.0f) {
        if (UpdateSprintBreath(drainRate, 1) != 0) {
            f32 extra = mult - 1.0f;
            if (extra < 0.0f) {
                extra = 0.0f;
            }
            return info->m_fSpeedBonus * extra + 1.0f;
        }
        m_fSprintEnergy = 0.0f;
    }
    return 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a948);
#endif

#ifdef NON_MATCHING
f32 CPlayerPed::GetSprintSpeedMultiplier(s32 type) {
    f32 energy = m_fSprintEnergy;
    if (energy <= 5.0f) {
        return (energy > 0.0f) ? 1.0f : 0.0f;
    }
    f32 extra = energy * 0.2f - 1.0f;
    if (extra < 0.0f) {
        extra = 0.0f;
    }
    CSprintEnergyInfo* info = reinterpret_cast<CSprintEnergyInfo*>(D_00486F90) + type;
    return info->m_fSpeedBonus * extra + 1.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023ab80);
#endif

#ifdef NON_MATCHING
extern "C" CObject* GetPlayerAimDummy(CPlayerPed* ped) __asm__("FUN_0023ac08");
extern "C" CObject* GetPlayerAimDummy(CPlayerPed* ped) {
    return ped->m_pAimDummy;
}
#else
extern "C" void* FUN_0023ac08(void* ped) {
    return *(void**)((u8*)ped + 0xCF8);
}
#endif

#ifdef NON_MATCHING
void CPlayerPed::ProcessAimTarget(void) {
    s32 weaponType = GetWeapon()->m_eWeaponType;
    if (weaponType == 0x18 || weaponType == 0x19 || weaponType == 0x1A || weaponType == 0x1B) {
        if (m_pMyVehicle->m_vehType == 6) {
            CObject* aimDummy = GetAimDummy();
            UpdatePedBikeDriveByAim(this, &aimDummy->m_matrix.pos);
        } else {
            CObject* aimDummy = GetAimDummy();
            UpdatePedCarDriveByAim(this, &aimDummy->m_matrix.pos);
        }
    } else if (m_nPedFlags2 & 1ULL) {
        StopPedDriveBy(this);
        ClearWeaponTarget(0);
        CPed_ClearLookFlag(this);
        ::SetPedState(this, 0x33);
        CPed_SetLastPedState(this, 0x33);
        CCamera_Restore(D_006F44D0);
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023ac10);
#endif

#ifdef NON_MATCHING
s32 CPlayerPed::IsFighterMode(void) {
    return 0;
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023ad18);
#endif

#ifdef NON_MATCHING
extern "C" void SetPlayerSecondaryTarget(CPlayerPed* ped, CEntity* target) __asm__("FUN_0023ad28");
extern "C" void SetPlayerSecondaryTarget(CPlayerPed* ped, CEntity* target) {
    CPed_SetWeaponLockOnTarget(ped, target);
    if (CGame_nastyGame == 0 && target != NULL) {
        if (ped->m_pSecondaryTarget != NULL) {
            ::CleanUpOldReference(ped->m_pSecondaryTarget, &ped->m_pSecondaryTarget);
        }
        ped->m_pSecondaryTarget = target;
        CEntity_RegisterReference(target, &ped->m_pSecondaryTarget);
    }
}
#else
extern "C" void FUN_0023ad28(void* ped, void* ent) {
    u8* p = (u8*)ped;
    CPed_SetWeaponLockOnTarget(ped, ent);
    if (CGame_nastyGame == 0 && ent != NULL) {
        if (*(void**)(p + 0xD14) != NULL) {
            ::CleanUpOldReference(*(void**)(p + 0xD14), p + 0xD14);
        }
        *(void**)(p + 0xD14) = ent;
        CEntity_RegisterReference(ent, p + 0xD14);
    }
}
#endif

#ifdef NON_MATCHING
u8 CPlayerPed_GetPlayerFlagD12Bit5(const CPed* ped) __asm__("FUN_0023ada0");
u8 CPlayerPed_GetPlayerFlagD12Bit5(const CPed* ped) {
    return (ped->m_nPlayerFlagsD12 >> 5) & 1;
}

void CPlayerPed_Stub23adb0(void) __asm__("FUN_0023adb0");
void CPlayerPed_Stub23adb0(void) {
}

void CPlayerPed_Stub23adb8(void) __asm__("FUN_0023adb8");
void CPlayerPed_Stub23adb8(void) {
}
#else
extern "C" u8 FUN_0023ada0(void* ped) {
    return (((u8*)ped)[0xD12] >> 5) & 1;
}

extern "C" {
void FUN_0023adb0(void) {
}

void FUN_0023adb8(void) {
}
}
#endif

#ifdef NON_MATCHING
void CPlayerPed::ClearFreeAim(void) {
    m_bFreeAimActive = 0;
}
#else
extern "C" void FUN_0023adc0(void* ped) {
    *(u64*)((u8*)ped + 0xCC8) &= ~0x8000000000000ULL;
}
#endif

#ifdef NON_MATCHING
void* CPlayerPed::GetPlayerDataSubB0(void) {
    return m_pPlayerData->m_aSubB0;
}
#else
extern "C" void* FUN_0023adf0(void* ped) {
    return *(u8**)((u8*)ped + 0xCEC) + 0xB0;
}
#endif

asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", func_0023AE00);

#ifdef NON_MATCHING
s32 CPlayerPed::HasActiveNonPartialSpecialAnim(void) {
    CAnimBlendClumpData** clumpDataPtr =
        reinterpret_cast<CAnimBlendClumpData**>(reinterpret_cast<u8*>(m_pRwObject) + 0x18);
    CAnimBlendAssociation* assoc = (*clumpDataPtr)->m_pNext;
    while (assoc != NULL) {
        if ((assoc->m_nFlags & 0x40000) == 0) {
            assoc = assoc->m_pNext;
            continue;
        }
        if (!(assoc->m_nFlags & ASSOC_PARTIAL)) {
            return 1;
        }
        assoc = assoc->m_pNext;
    }
    return 0;
}
#else
extern "C" s32 FUN_0023ae08(void* ped) {
    u32* assoc = (u32*)**(u32***)(*(u8**)((u8*)ped + 0x50) + 0x18);
    while (assoc != NULL) {
        if ((assoc[2] & 0x40000) == 0) {
            assoc = (u32*)assoc[0];
            continue;
        }
        if (!(assoc[2] & 0x10)) {
            return 1;
        }
        assoc = (u32*)assoc[0];
    }
    return 0;
}
#endif
