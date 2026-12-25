#include "common.h"
#include "CPhysical.h"
#include "CPed.h"
#include "CAutomobile.h"
#include "CBike.h"
#include "CBoat.h"
#include "CModelInfo.h"
#include "CTimer.h"
#include "CVector.h"
#include "CPathFind.h"
#include "General.h"
#include "CEventList.h"
#include "CWorld.h"
#include "CAnimManager.h"
#include "CCamera.h"
#include "CSpecialCarEntity.h"
#include <math.h>

struct AvoidancePoint {
    u16 m_nUnk00;       // 0x00
    u16 m_nUnk02;       // 0x02
    u32 m_nFlags04;     // 0x04
    void** m_pVTable;   // 0x08
};

struct AvoidanceLine {
    u8 m_pad00[0x50];          // 0x00..0x4F
    AvoidancePoint* m_pStart;  // 0x50..0x53
    AvoidancePoint* m_pEnd;    // 0x54..0x57
    u8 m_pad58[0x08];          // 0x58..0x5F
    CVectorPad m_vecDir60;     // 0x60..0x6F
    union {
        u64 m_nFlags70;        // 0x70..0x77
        f32 m_fRadius70;       // 0x70..0x73
    };
};

struct AvoidanceRayResult {
    u8 m_pad00[0x40];          // 0x00..0x3F
    u64 m_nFlags40;            // 0x40..0x47
};

void TeleportPed(CPed* ped, const CVectorPad& pos) __asm__("FUN_0020b3d8");
void FinishClearAnswerMobileCB(CAnimBlendAssociation* assoc, CPed* ped) __asm__("FUN_0020b088");
void RemoveAnimBlockAssociations(void* clump, const char* name) __asm__("FUN_0020e828");
void PlayRandomAnimationsFromAnimBlock(CPed* ped, s32 animGroup, s32 firstAnim, s32 numAnims) __asm__("FUN_0020e930");
bool IsPedPointerInPool(CPed* ped) __asm__("FUN_0020c3c8");
void FinishWaitStateCB(CAnimBlendAssociation* assoc, CPed* ped) __asm__("FUN_002106e0");
void SetBuyIceCream(CPed* ped) __asm__("FUN_00210d00");

extern "C" {
    void FlushCache(s32 mode);

    s32 IsPosInCurrentZone(void* pos) __asm__("FUN_0010d458");
    void* AnimPlugin_GetAnimDataFirstWord(void* clump) __asm__("FUN_001566e0");
    void CPed_Say(void* ped, s32 soundId) __asm__("FUN_00174a90");
    void TransformPoints4f(void* out, void* in, s32 count, void* mat) __asm__("FUN_00175338");
    void FUN_001786b8(f32 speed, void* clump, s32 animId);
    void* FUN_001787e8(void* clump, s32 animId);
    s32 RpAnimBlendClumpGetFirstAssociation(void* clump, s32 animId) __asm__("FUN_00178828");
    void FUN_0017b900(void* outPos);
    void CAnimBlendAssociation_SetCurrentTime(f32 time, void* assoc) __asm__("FUN_0018eb70");
    void FUN_0018ecd0(void* assoc, void (*cb)(void*, void*), void* arg);
    void CAnimBlendAssociation_SetFinishCallback(void* assoc, void (*cb)(void*, void*), void* arg) __asm__("FUN_0018ece8");
    void CWorld_Add(void* ent) __asm__("FUN_0018f8f8");
    void CWorld_Remove(void* ent, s32 mode) __asm__("FUN_0018fa50");
    s32 CWorld_GetIsLineOfSightClear(void* p1, void* p2, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) __asm__("FUN_0018fc88");
    s32 CWorld_ProcessLineOfSight(void* p1, void* p2, void* colPoint, void* hitEnt, s32 a, s32 b, s32 c, s32 d) __asm__("FUN_001908c0");
    s32 FindNodeClosestToCoors(f32 dist, void* paths, void* pos, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) __asm__("FUN_00268880");
    void CWorld_FindObjectsInRange(f32 radius, void* pos, s32 a, s16* count, s32 max, void* out, s32 b, s32 c, s32 d) __asm__("FUN_00194858");
    s32 CWorld_TestSphereAgainstWorld(f32 radius, void* pos, void* ignore, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) __asm__("FUN_00197908");
    void* GetAnimHierarchyFromSkinClump(void* clump) __asm__("FUN_0019b478");
    void FUN_001a7c50(const char* name, s32* modelIdx);
    void FUN_001b9400(void* msg);
    void SetPointGunAt(void* ped, s32 a, s32 b) __asm__("FUN_001d0198");
    void FUN_001d6e00(f32 a, f32 angle, void* ped, s32 state, void* pos, u16 time);
    void FUN_001d7830(void* ped);
    void CPed_InflictDamage(f32 dmg, void* ped, void* attacker, s32 type, s32 b, s32 c, s32 d) __asm__("FUN_001d7940");
    void CPed_TransformToNode(void* ped, void* outPos, s32 bone) __asm__("FUN_001d8e20");
    void CPed_RemoveWeaponAnims(f32 unk, void* ped, s32 weapon) __asm__("FUN_001dd560");
    void CPed_CreateDeadPedMoney(void* ped) __asm__("FUN_001e1700");
    void CPed_CreateDeadPedWeaponPickups(void* ped) __asm__("FUN_001e1968");
    void FUN_001e3498(void* vec);
    s32 CPed_OurPedCanSeeThisOne(void* ped, void* other, s32 flag) __asm__("FUN_001ef4c0");
    void SetMoveState(void* ped, s32 moveState) __asm__("FUN_001ef918");
    void FUN_001ef928(void* ped, s32 moveState);
    void FUN_001eff08(void* ped);
    s32 FUN_001effb0(void* ped);
    void FUN_001f0cb0(f32 angle, void* ped, s32 a, s32 b, s32 c);
    void CPed_SetLookFlag(void* ped, void* target, u64 run, s32 force, s32 forceDead) __asm__("FUN_001f0d68");
    void CPed_ClearLookFlag(void* ped) __asm__("FUN_001f0e48");
    void CPed_ClearAimFlag(void* ped) __asm__("FUN_001f13d0");
    f32 FUN_001f24f0(f32 angle, void* ped);
    void FUN_001f2f40(void* ped);
    void FUN_001f31a0(void* ped);
    u32 CPed_GetLocalDirectionOffset(CPed* ped, const CVector2D* dir) __asm__("FUN_001fbbf0");
    s32 IsPedInControl(void* ped) __asm__("FUN_001fd9e0");
    s32 FUN_001fdae0(void* ped);
    void FUN_001ffb20(void* ped, s32 modelIdx);
    void CPed_RemoveWeaponModel(void* ped, s32 modelIdx) __asm__("FUN_001ffc90");
    s32 CPed_GiveWeapon(void* ped, s32 weaponType, s32 ammo, s32 flag) __asm__("FUN_001ffe90");
    s32 CPed_GetWeaponSlot(void* ped, s32 weaponType) __asm__("FUN_00200148");
    void CPed_SetCurrentWeapon(void* ped, s32 weaponType) __asm__("FUN_00200238");
    void FUN_002004b8(void* ped);
    void CPed_ResetPedState(void* ped) __asm__("FUN_00201ef0");
    void CPed_SetFall(void* ped, s32 time, s32 animId, s8 force) __asm__("FUN_002022f0");
    void FUN_00203240(void* ped);
    void CPed_SetLookTimer(void* ped, s32 time) __asm__("FUN_00203a70");
    s32 CPed_Look(void* ped) __asm__("FUN_00203e30");
    s32 FUN_00204830(void* ped);
    s32 FUN_00204970(void* ped);
    s32 FUN_00204c40(void* ped);

    void GetTaskTargetWorldPos(void* outPos, void* ped) __asm__("FUN_00217e58");
    void SetTaskTargetEntityAndPos(void* ped, void* ent, void* pos) __asm__("FUN_00217f60");
    void MovePedToAlignTargetWithPoint(void* ped, s32 state) __asm__("FUN_002180f0");
    void SetPedPosToTaskTarget(void* ped) __asm__("FUN_00218298");
    void SetTaskTargetFromEntityPoint(void* ped, s32 state) __asm__("FUN_002183c0");
    void SetPedMoveSpeedRatio(f32 dist, void* ped) __asm__("FUN_00218400");
    void CPed_SetTaskTargetEntity(void* ped, void* ent) __asm__("FUN_00218478");
    void SetPedSeekPos(void* ped, void* pos) __asm__("FUN_00218500");
    void SetPedFleeEntity(void* ped, void* ent) __asm__("FUN_002185d0");
    void SetPedFleeFromPos(void* ped, const void* pos) __asm__("FUN_00218640");
    void SetPedNextPathNode(void* ped, void* node) __asm__("FUN_002186b0");
    void SetPedLookTargetEntity(void* ped, s32 val) __asm__("FUN_002186e8");
    void ClearNextPathNode(void* ped) __asm__("FUN_00218750");
    s32 CPed_HasNextPathNode(void* ped) __asm__("FUN_00218758");
    void FUN_00218818(void* ped, void* outPos);
    void SetPedPathNodeTimer(void* ped, s32 time) __asm__("FUN_002188e0");
    u32 GetPedPathNodeTimer(void* ped) __asm__("FUN_002188e8");
    void GetPedTaskPos410(void* outPos, void* ped) __asm__("FUN_002188f0");
    void SetPedTaskPos410(void* ped, const void* pos) __asm__("FUN_00218958");
    void* CPed_GetSeekTarget(void* ped) __asm__("FUN_00218990");
    void CPed_GetSeekPosition(void* outPos, void* ped) __asm__("FUN_002189e0");
    void* GetFleeFrom(void* ped) __asm__("FUN_00218a48");
    void* GetThreatEntity(void* ped) __asm__("FUN_00218b38");
    void SetPedRefEntity3AC(void* ped, void* ent) __asm__("FUN_00218b58");
    void* GetPedRefEntity3AC(void* ped) __asm__("FUN_00218ba8");
    void UpdatePedTaskTargetFromPath(void* ped) __asm__("FUN_00218ce8");
    s32 CanPedUseTaskPathA(void* ped) __asm__("FUN_00218d48");
    s32 CanPedUseTaskPathB(void* ped) __asm__("FUN_00218db0");
    void UpdatePedLastPathNode(void* ped) __asm__("FUN_00218e18");
    void CPed_HandlePathNodeReached(void* ped, s32 a) __asm__("FUN_00218e38");
    void CPed_HandlePathNodeRejected(void* ped, s32 a) __asm__("FUN_00218e40");
    s32 IsPedNextPathNodeInvalid(void* ped, s32 a) __asm__("FUN_00218e48");
    s32 UpdatePedPathFindingState(void* ped, u8 dir, u8* outDir, s32 isBoat) __asm__("FUN_00218e90");
    void SetPedTaskTargetRadius(f32 dist, void* ped) __asm__("FUN_00218f20");
    f32 GetPedTaskTargetRadius(void* ped) __asm__("FUN_00218f68");
    s32 IsPedPathFinished(void* ped) __asm__("FUN_00218f98");
    void SetPedTaskFlag22(void* ped) __asm__("FUN_00218ff0");
    void FUN_00219018(f32 unk, void* ped);
    void CPed_SetLastPedState(void* ped, s32 state) __asm__("FUN_002190c0");
    void SetPedState(void* ped, s32 state) __asm__("FUN_00219340");
    void CPed_SetVehicleAnim(void* ped, void* assoc) __asm__("FUN_00219418");
    void* CPed_GetVehicleAnim(void* ped) __asm__("FUN_00219438");
    void CPed_SetMyVehicle(void* ped, void* veh) __asm__("FUN_002195d8");
    void SetCarInObjective(void* ped, void* veh) __asm__("FUN_00219688");
    void SetInVehicle(void* ped, s32 inCar) __asm__("FUN_00219cb8");
    s32 IsPedInVehicle(void* ped) __asm__("FUN_00219d50");
    void RemovePedFromVehicle(void* ped, s32 state) __asm__("FUN_00219f08");
    s32 GetPedWeaponAnimGroup(CPed* ped) __asm__("FUN_0021a000");

    void CPed_ReactToAttack(void* ped) __asm__("FUN_002201a0");
    void* GetAnimationBlock(void* mgr, const char* name) __asm__("FUN_00224d90");
    const char* GetAnimGroupName(void* mgr, s32 group) __asm__("FUN_00224f48");
    void* FUN_00224fd0(void* mgr, void* clump, s32 group, s32 animId);
    void* CAnimManager_BlendAnimation(f32 blend, void* mgr, void* clump, s32 group, s32 animId) __asm__("FUN_00225148");
    void FUN_002376e0(void* ped, s32 weaponType);
    void* FUN_0023ac08(void* ped);
    void* FindPlayerVehicle(void* ped) __asm__("FUN_0024a2d0");
    void* FindPlayerPed(void) __asm__("FUN_0024a430");
    u8* RpHAnimHierarchyGetMatrixArray(void* animHier) __asm__("FUN_0024e878");
    s32 RpHAnimIDGetIndex(void* animHier, s32 boneId) __asm__("FUN_0024e880");
    void DoPathSearch(f32 dist, void* paths, s32 type, void* startPos, s32 startNodeId,
                      void* endPos, CPathNode** outNodes, s16* outCount, s32 maxNodes,
                      void* vehicle, f32* outDist, s32 targetNodeId, s32 extra);
    s32 FUN_00268880(f32 dist, CPathFind* paths, CVectorPad* pos, s32 type, s32 ignoreDisabled,
                     s32 ignoreBetweenLevels, s32 ignoreSelected, s32 bWaterPath, s32 extra);
    void CEventList_RegisterEvent(s32 a, s32 b, void* ped, s32 c, s32 d) __asm__("FUN_002792c0");
    void FUN_00279670(s32 idx);
    s32 CEventList_FindClosestEvent(s32 type, void* pos, s32* outIdx) __asm__("FUN_002796a0");
    void* FUN_00288248(s32 idx);
    void* FUN_00288298(s32 idx);
    void* FUN_002882e8(s32 idx);
    void GetLockOnCameraTarget(void* outPos, void* cam, void* ped) __asm__("FUN_002962d8");
    s32 Using3rdPersonMouseCam(void* pad) __asm__("FUN_002a2e30");
    s32 CPopulation_IsSkateable(void* pos) __asm__("FUN_002b3ba0");
    s32 CWeapon_IsTypeMelee(void* slot, s32 fear, void* attacker) __asm__("FUN_002cea70");
    s32 DestroyRwMatrix(void* ptr) __asm__("FUN_002c04c8");
    void DMAudio_PlayOneShot(f32 a, f32 b, void* audio, s32 idx, s32 sfx) __asm__("FUN_002fa458");
    void Audio_SetMissionAudioObject(void* audio, void* ped) __asm__("FUN_002fab80");
    u8 Audio_GetStationInfo(void* audio) __asm__("FUN_002facd0");
    s32 CPed_IsFacingEntity(f32 angle, void* ped, void* other) __asm__("FUN_002fce00");
    void FUN_002fe7e0(void* ped, s32 flag);
    void FUN_00300368(void* ped, void* veh);
    void SetEnterCar(void* ped, void* veh, s16 door, s32 a) __asm__("FUN_003017e0");
    void QuitEnteringCar(void* ped) __asm__("FUN_003021c0");
    void CPed_GetPositionToOpenCarDoor(void* outPos, void* veh, s16 door, void* ped) __asm__("FUN_00303800");
    void FUN_00305408(void* ped, void* veh, void* outPos);
    s32 FUN_00305978(void* ped, void* veh, void* outPos);
    s32 FUN_00306e18(void* ped, void* veh, void* outPos);
    void GetPositionToOpenCarDoor(void* outPos, void* veh, s16 door, void* ped, f32 seatPosMult) __asm__("FUN_003095d8");
    void CPed_SetDuck(void* ped, s32 time, s32 a) __asm__("FUN_0030a150");
    void CPed_ClearDuck(void* ped, s32 a) __asm__("FUN_0030a468");
    s32 HasRoomForPedToEnterVehicle(void* ped, void* veh) __asm__("FUN_0030a9e8");
    void SetPedInCarAnims(void* ped, void* veh, s32 isDriver) __asm__("FUN_0030aac8");
    s32 FloatToInt(f32 v) __asm__("FUN_0030c984");
    s32 CTrafficLights_LightForPeds(void* ped) __asm__("FUN_00313450");
    void CColSphere_Set(f32 r, void* sphere, void* center, s32 a, s32 b) __asm__("FUN_0031a1e0");
    s32 FUN_0031a208(void* sphere, void* start, void* dir, void* out1, void* out2);
    void FUN_00345200(void* veh);
    s32 GetBikeEntryAnimId(void* veh, s32 a) __asm__("FUN_00346898");
    void CPhysical_ApplyMoveForce(f32 x, f32 y, f32 z, void* phys) __asm__("FUN_00347d20");
    void FUN_00356288(f32 x, f32 y, f32 z, void* phys);
    void SetFrictionMoveSpeed(void* phys, void* vec) __asm__("FUN_003562c0");
    f32 CGeneral_GetAngleBetweenPoints(f32 x1, f32 y1, f32 x2, f32 y2) __asm__("FUN_003690b0");
    f32 FUN_003690e0(f32 deg);
    f32 NormaliseAngle(f32 rad) __asm__("FUN_00369178");
    u8 GetNodeHeadingFromVector(f32 dx, f32 dy) __asm__("FUN_00369258");
    void CEntity_RegisterReference(void* ent, void* refPtr) __asm__("FUN_0036d480");
    void CleanUpOldReference(void* ent, void* refPtr) __asm__("FUN_0036d4f8");
    void CCamera_ClearPlayerWeaponMode(void* playerInfo) __asm__("FUN_00376b98");
    void SetCamPositionForFixedMode(void* playerInfo, void* vec1, void* vec2) __asm__("FUN_0037c3a8");
    void FUN_0037c488(void* playerInfo, s32 a, s32 b, s32 c);
    void TakeControlNoEntity(void* playerInfo, void* pos, s32 a, s32 b) __asm__("FUN_0037dea8");
    void CShadows_AddPermanentShadow(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, s32 g, void* h, void* pos, s32 r, s32 g2, s32 b2, s32 a2, s32 life) __asm__("FUN_003898e8");
    void* FUN_0038e9f8(void* obj, void* pos, void* out);
    void FUN_00392e68(void* ped);
    void CPed_RestorePreviousState(void* ped) __asm__("FUN_00392f10");
    AvoidanceRayResult* FUN_00396bc0(f32 radius, void* colLine);
    void CPlaceable_SetHeading(f32 angle, void* ped) __asm__("FUN_003a60c8");
    CVectorPad* FUN_003a6868(CVectorPad* pos);
    void CWanted_RegisterCrime_Immediately(void* pad, s32 a, void* pos, void* ped, s32 b) __asm__("FUN_003aab08");
    void CPed_SetObjectiveTimer(void* ped, s32 time) __asm__("FUN_003bb3d8");
    void SetPedObjective(void* ped, s32 a) __asm__("FUN_003bb4e0");
    void SetPedObjectiveWithTarget(void* ped, s32 obj, ...) __asm__("FUN_003bb670");
    void SetPedObjectiveAtPos(void* ped, s32 a, void* pos) __asm__("FUN_003bc148");
    void SetObjectiveWithHeading(void* ped, s32 objective, const CVectorPad* pos, f32 heading) __asm__("FUN_003bc6c8");
    void CPed_ClearObjective(void* ped) __asm__("FUN_003bc778");
    void CPed_RestorePreviousObjective(void* ped) __asm__("FUN_003bc8f8");
    void FUN_003bc9a8(void* ped);
    s32 FUN_003c4fe8(void* ped);
    void CStreaming_RequestModel(s32 modelIdx, s32 a, const char* str) __asm__("FUN_003cb900");
    void CStreaming_LoadAllRequestedModels(s32 a) __asm__("FUN_003cba50");
    void CStreaming_RequestModelType2(s32 a, s32 b) __asm__("FUN_003cbb98");
    void CStreaming_Call3c68f0(s16 modelIdx) __asm__("FUN_003cbf08");
    void CStreaming_Call3c6ae0(s16 modelIdx) __asm__("FUN_003cbf88");
    void CVehicle_RemovePassenger(void* veh, void* ped) __asm__("FUN_003e8ab8");
    void FUN_003e8c40(void* veh, void* ped);
    s32 CVehicle_IsUpsideDown(void* veh) __asm__("FUN_003e9878");
    s32 CAutomobile_CanPedOpenLocks(void* veh, void* ped) __asm__("FUN_003e9930");
    s32 FUN_003e99d0(void* veh);
    void CVehicle_SetDriver(void* veh, void* ped) __asm__("FUN_003f3918");
    void* CVehicle_GetPassenger(void* veh, s32 seat) __asm__("FUN_003f3968");
    void FUN_003f3978(void* veh, s32 seat, void* ped);
    u8 CAutomobile_GetNumPassengers(void* veh) __asm__("FUN_003f39f0");
    void* GetPedAttractorManager(void) __asm__("FUN_003fe718");
    void CPedAttractorManager_DeRegisterPed(void* mgr, void* ped, void* assoc, s32 a) __asm__("FUN_003ffee8");
    void FUN_00400120(void* mgr, void* ped, void* assoc);
    void FUN_00406ef8(CVectorPad* pos, s32 a);
    void* GetWeaponInfoForType(s32 weaponType) __asm__("FUN_00407120");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    void ClampPosZToPlayer(void* src, void* dst) __asm__("FUN_0040d678");
    void CCarCtrl_RegisterVehicleOfInterest(void* veh) __asm__("FUN_0043b370");
    void CCarCtrl_RemoveFromInterestingVehicleList(void* veh) __asm__("FUN_0043b4e0");
    s32 Mul64(u32 r, s32 mod) __asm__("FUN_00443bc8");
    u64 fptodp(f32 v) __asm__("FUN_00445600");
    f32 GameCos(f32 angle) __asm__("FUN_0044a0e0");
    f32 GameSin(f32 angle) __asm__("FUN_0044a2d0");
    f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648");
    void CAnimManager_Alloc(void) __asm__("FUN_0046fe00");
    s32 CPool_GetPedIndex(void* pool, void* ent) __asm__("FUN_004701b8");
    void CPlaceable_SetPosn(f32 x, f32 y, f32 z, void* ent) __asm__("FUN_00472688");
    void FUN_00472790(void* colLine, void* p1);
    void FUN_004727f0(void* colLine);
    void DPRINT(const char* fmt, ...) __asm__("FUN_00473dc8");
    s32 WeaponInfoHasFlag(void* info, s32 flag) __asm__("FUN_00476098");
    s32 Get2dEffectStore(void) __asm__("FUN_00476898");
    s32 GetVehicleSubType(void* veh) __asm__("FUN_0047eed8");

    // Forward declarations for functions defined in ped3.cpp
    void CPed_SetFleePos(u8* ped, f32* pos, s32 time) __asm__("FUN_00205a68");
    void CPed_SetFlee(u8* ped, u8* ent, s32 time) __asm__("FUN_00205c20");
    void FUN_00205db8(u8* ped);
    void FUN_00205df8(u8* ped);
    s32 CPed_SetWanderPath(u8* ped, s8 dir) __asm__("FUN_00206568");
    void FUN_00206878(u8* ped);
    void FUN_00206ce8(u8* ped);
    f32* FUN_00206fd0(u8* ped);
    s32 FUN_002071a0(f32 dist, u8* ped, f32* pos, s32 moveState, u8* ent, u8* tgtEnt, s32 time);
    u32 FUN_002074d8(f32* p1, f32* p2);
    void CPed_ResetPathNodes(u8* ped) __asm__("FUN_002097b8");
    bool FUN_0020a398(u8* assoc);
    void func_0020A7E8(void* assoc, u8* ped);
    void FUN_0020a818(u8* ped);
    void FUN_0020aab0(u8* ped, u8* other, s32 time);
    void FUN_0020ab58(u8* ped);
    void FUN_0020ada8(u8* ped);
    bool FUN_0020ae78(u8* ped);
    bool FUN_0020afe0(u8* ped);
    void FUN_0020b048(void* assoc, u8* ped);
    void FUN_0020b088(void* assoc, u8* ped);
    void FUN_0020b0e0(u8* ped);
    void FUN_0020b1c0(u8* ped);
    void FUN_0020b280(u8* ped);
    void FUN_0020b3d8(u8* ped, f32* pos);
    void FUN_0020b460(u8* ped, u8* veh, s16 door);
    void FUN_0020b558(u8* ped);
    bool FUN_0020bfa0(u8* ped, f32* outPos);
    void* FUN_0020c198(u8* ped);
    bool FUN_0020c310(u8* ped);
    bool FUN_0020c3c8(u8* ped);
    void FUN_0020d9b8(u8* ped);
    s32 FUN_0020db30(u8* ped);
    void FUN_0020e828(void* clump, const char* name);
    void FUN_0020e930(u8* ped, s32 group, s32 baseAnim, s32 count);
    void FUN_0020eb78(u8* ped);
    void CPed_SetWaitState(u8* ped, s32 waitState, s32* timePtr, s32 flag, s32 force) __asm__("FUN_0020ed50");
    void FUN_0020f638(u8* ped);
    void FUN_00210630(void* assoc, u8* ped);
    void FUN_002106e0(void* assoc, u8* ped);
    void CPed_RestoreHeadingRate(u8* ped) __asm__("FUN_00210720");
    void FUN_00210780(u8* ped);
    void FUN_002108b0(u8* ped, s32 time);
    void FUN_00210a78(u8* ped);
    void FUN_00210d00(u8* ped);
    void FUN_00210d58(u8* ped);
    s32 FUN_00210e48(u8* ped, f32* pos, u8* veh);
    void FUN_00211868(u8* ped, u8* driver);
    bool FUN_002118b0(u8* ped, void* unk, f32* normal);
    void FUN_00211b58(u8* assoc, u8* ped);
    void FUN_00211bb8(u8* assoc, u8* ped);
    void FUN_00211c70(u8* assoc, u8* ped);
    void FUN_00211d28(u8* assoc, u8* ped);
    void FUN_00211e50(u8* ped, s32* data);
    void FUN_00211f70(u8* ped);
    void FUN_00212030(u8* ped);
    void FUN_00212290(u8* ped);
    void FUN_00212510(u8* assoc, u8* ped);
    void func_00212D20(u8* assoc, u8* ped);
    void FUN_00212d50(u8* assoc, u8* ped);
    s32 FUN_00212dd0(u8* ped);
    void FUN_00212e80(u8* ped);
    void FUN_00212fd0(u8* ped, u8* veh);
    void FUN_00213308(u8* ped, u8* veh, s32 seat);
    bool FUN_00213648(u8* ped);
    void FUN_00214a08(u8* ped);
    void FUN_00214a90(u8* ped, u16 a, s32 time);
    u16 FUN_00214ac0(u8* ped);
    void FUN_00215150(u8* ped);
    void FUN_00215160(void);
    void FUN_00215188(void);
    void* CPed_AddAnimation(u8* ped, void* clump, s32 group, s32 animId) __asm__("FUN_00215928");
    void* CPed_GetAnimAssociation(u8* ped, void* clump, s32 animId) __asm__("FUN_002159a8");
}

extern u8* gModelInfo __asm__("D_00481960");
extern u8** ms_modelInfoPtrs __asm__("D_00486518");
extern char D_00487408[];

extern void* ms_pPedPool __asm__("D_00487A94");
extern void* gpBloodPoolTex __asm__("D_00489190");
extern s32 CGame_nastyGame __asm__("D_00489F80");
extern CPedType* CPedType_ms_apPedType[] __asm__("D_0048A038");
extern s32 CPed_bUseNewPathFinding __asm__("D_0048A638");
extern void* D_00491E78[];
extern s32 CCarCtrl_NumAmbulancesOnDuty __asm__("D_0048A980");
extern s32 CCarCtrl_NumFiretrucksOnDuty __asm__("D_0048A984");
extern CAnimManager* gAnimManager __asm__("D_0048F048");
extern const char D_004ABC20[];
extern const char D_004ABC90[];
extern const char D_004ABCA0[];
extern const char D_004ABD28[];
extern const char D_004ABEA8[];
struct CPedSeatOffset {
    s32 m_nModelIndex;
    f32 m_fY;
    f32 m_fZ;
};
extern CPedSeatOffset D_004ABEB0[];
extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern s32 ms_numModelInfos __asm__("D_004CD10C");
extern u32 m_FrameCounter __asm__("D_004CD124");
extern u8 PlayerInFocus __asm__("D_004CD128");
extern f32 Rain __asm__("D_004CD144");
extern s32 ms_nGameClockHours __asm__("D_004CD148");
extern u8* gPlayers[] __asm__("D_004E4910");
extern s32 CPlayerInfo_m_nMoney[] __asm__("D_004E49CC");
extern CVectorPad D_004FE980;
extern s32 D_004FE990;
extern f32 CPed_ms_vec2DFleePosition __asm__("D_004FE998");
extern f32 D_004FE99C;
extern CEvent gaEvent[] __asm__("D_00511960");
extern f32 D_0051F720[];
extern u8 AudioManager[] __asm__("D_00514A90");
extern u8 DMAudio[] __asm__("D_00520D60");
extern u8 D_006F3CB6[];
extern u8 TheCamera_ActiveCam __asm__("D_006F4520");
extern u8 TheCamera_Cams[] __asm__("D_006F4540");
extern f32 TheCamera_m_matrix_pos_x[] __asm__("D_006F4500");
extern s32 TheCamera_m_WideScreenOn __asm__("D_006F4D14");

struct Vec4Pad {
    f32 x, y, z, w;
};

static const f32 PI = 3.1415927f;
static const f32 TWO_PI = 6.2831855f;
static const f32 HALF_PI = 1.5707964f;

static inline f32 fast_sqrtf(f32 x) {
    f32 r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}
#define sqrtf fast_sqrtf

static inline void DeleteEntityRwObject(CEntity* entity) {
    typedef void (*DeleteRwObjectFn)(CEntity*);
    ((DeleteRwObjectFn)((void**)entity->m_vtable)[0x28 / 4])(entity);
}

struct CMatrixAttached : public CMatrix {
    CMatrix* m_pMatrix;
    void* m_pEntry;
    u64 m_bOwnsMatrix : 1;
    u64 m_nFlagsRest : 63;

    inline void CopyFromMatrix(const CMatrix& rhs) {
        right = rhs.right;
        up = rhs.up;
        at = rhs.at;
        pos = rhs.pos;
    }

    inline CMatrixAttached() {
        m_pMatrix = NULL;
        m_bOwnsMatrix = 0;
    }

    inline CMatrixAttached(const CMatrix& rhs) {
        m_pMatrix = NULL;
        m_bOwnsMatrix &= ~1ULL;
        CopyFromMatrix(rhs);
    }

    inline CMatrixAttached(CMatrix* mat, bool owner = false) {
        m_bOwnsMatrix = owner;
        m_pMatrix = mat;
        CopyFromMatrix(*m_pMatrix);
    }

    inline ~CMatrixAttached() {
        if (m_bOwnsMatrix && m_pMatrix != NULL) {
            DestroyRwMatrix(m_pMatrix);
        }
    }

    inline void CopyToMatrix(CMatrix* dst) const {
        dst->right.x = right.x;
        dst->right.y = right.y;
        dst->right.z = right.z;
        dst->up.x = up.x;
        dst->up.y = up.y;
        dst->up.z = up.z;
        dst->at.x = at.x;
        dst->at.y = at.y;
        dst->at.z = at.z;
        dst->pos.x = pos.x;
        dst->pos.y = pos.y;
        dst->pos.z = pos.z;
    }

    inline CMatrixAttached& operator=(const CMatrix& rhs) {
        CopyFromMatrix(rhs);
        if (m_pMatrix != NULL) {
            CopyToMatrix(m_pMatrix);
        }
        return *this;
    }

    inline CMatrixAttached& operator=(const CMatrixAttached& rhs) {
        return operator=(static_cast<const CMatrix&>(rhs));
    }
};

#ifdef NON_MATCHING
void CPed::SetFlee(const CVector2D& from, s32 time) {
    CPedHostInfo* hostInfo = GetPedHostInfo();
    s32 animGroupId = hostInfo->GetAnimGroupId();
    CPedAnimGroupInfo* animGroups = *reinterpret_cast<CPedAnimGroupInfo**>(gModelInfo + 8);
    if (((animGroups[animGroupId].m_nFlags >> 34) & 1) == 0 &&
        m_nPedStateTimer <= CTimer::GetTimeInMilliseconds() &&
        IsPedInControl() &&
        !bKindaStayInSamePlace) {
        if (m_nPedState != PED_FLEE_ENTITY) {
            SetStoredState();
            SetPedState(PED_FLEE_POS);
            SetMoveState(PEDMOVE_RUN);
            SetPedFleeFromPos(this, &from);
        }
        bUsePedNodeSeek = true;
        ClearNextPathNode(this);
        m_fleeTimer = CTimer::GetTimeInMilliseconds() + time;
        f32 angle = CVectorAtan2(from.x - m_matrix.pos.x, m_matrix.pos.y - from.y);
        f32 normAngle = CGeneral::LimitRadianAngle(angle);
        m_fRotationDest = normAngle;
        if (m_fRotationCur + PI < normAngle) {
            m_fRotationDest = normAngle - TWO_PI;
        } else if (normAngle < m_fRotationCur - PI) {
            m_fRotationDest = normAngle + TWO_PI;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00205a68);
#endif

#ifdef NON_MATCHING
void CPed::SetFlee(CEntity* fleeFrom, s32 time) {
    CPedHostInfo* hostInfo = GetPedHostInfo();
    s32 animGroupId = hostInfo->GetAnimGroupId();
    CPedAnimGroupInfo* animGroups = *reinterpret_cast<CPedAnimGroupInfo**>(gModelInfo + 8);
    if (((animGroups[animGroupId].m_nFlags >> 34) & 1) == 0 &&
        IsPedInControl() &&
        !bKindaStayInSamePlace &&
        fleeFrom != NULL) {
        SetStoredState();
        SetMoveState(PEDMOVE_RUN);
        SetPedState(PED_FLEE_ENTITY);
        bUsePedNodeSeek = true;
        SetPedFleeEntity(this, fleeFrom);
        if (time < 1) {
            m_fleeTimer = 0;
        } else {
            m_fleeTimer = CTimer::GetTimeInMilliseconds() + time;
        }
        f32 angle = CVectorAtan2(fleeFrom->m_matrix.pos.x - m_matrix.pos.x,
                                 m_matrix.pos.y - fleeFrom->m_matrix.pos.y);
        f32 normAngle = CGeneral::LimitRadianAngle(angle);
        m_fRotationDest = normAngle;
        if (m_fRotationCur + PI < normAngle) {
            m_fRotationDest = normAngle - TWO_PI;
        } else if (normAngle < m_fRotationCur - PI) {
            m_fRotationDest = normAngle + TWO_PI;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00205c20);
#endif

#ifdef NON_MATCHING
void CPed::ClearFlee() {
    CPed_RestorePreviousState(this);
    m_fleeTimer = 0;
    m_chatTimer = 0;
    bUsePedNodeSeek = 0;
}
#else
void FUN_00205db8(u8* ped) {
    CPed_RestorePreviousState(ped);
    *(u32*)(ped + 0x558) = 0;
    *(u32*)(ped + 0x6cc) = 0;
    *(u64*)(ped + 0x1c8) &= ~0x40000000ULL;
}
#endif

#ifdef NON_MATCHING
void CPed::Flee() {
    u8 dirBuf[16];
    if (m_fleeTimer < CTimer::GetTimeInMilliseconds() && m_fleeTimer != 0) {
        bool mayFinishFleeing = true;
        if (m_nPedState == PED_FLEE_ENTITY) {
            f32 dx = m_matrix.pos.x - ms_vec2DFleePosition.x;
            f32 dy = m_matrix.pos.y - ms_vec2DFleePosition.y;
            if (dx * dx + dy * dy < 900.0f) {
                mayFinishFleeing = false;
            }
        }
        if (mayFinishFleeing) {
            s32 oldMoveState = m_nMoveState;
            bMakeFleeScream = false;
            ClearFlee();
            if (m_objective == 10 || m_objective == 11) {
                bBeingChasedByPolice = false;
                RestorePreviousObjective();
            }
            if ((m_nPedState == PED_IDLE || m_nPedState == PED_WANDER_PATH) &&
                (CGeneral::GetRandomNumber() & 1)) {
                SetWaitState(oldMoveState < PEDMOVE_JOG ? 3 : 0x14, NULL, 0, 0);
            }
            return;
        }
        m_fleeTimer = CTimer::GetTimeInMilliseconds() + 5000;
    }
    if (bMakeFleeScream && ((m_nRandomSeed + CTimer::GetFrameCounter()) & 7) == 0) {
        Say(0x77);
        bMakeFleeScream = false;
    }
    u32 desiredDir = 9;
    if (bUsePedNodeSeek) {
        dirBuf[0] = 0;
        if (m_nPedStateTimer < CTimer::GetTimeInMilliseconds() &&
            m_collidingThingTimer < CTimer::GetTimeInMilliseconds()) {
            if (CPed_HasNextPathNode(this) != 0 && m_chatTimer < CTimer::GetTimeInMilliseconds()) {
                desiredDir = GetNodeHeadingFromVector(m_matrix.pos.x - ms_vec2DFleePosition.x,
                                          m_matrix.pos.y - ms_vec2DFleePosition.y);
                if (m_nPathDir < static_cast<s32>(desiredDir)) {
                    m_nPathDir += 8;
                }
                if (((static_cast<u8>(m_nPathDir) - static_cast<s32>(desiredDir)) - 3 & 0xff) < 3) {
                    UpdatePedLastPathNode(this);
                    ClearNextPathNode(this);
                }
            }
            if (CPed_HasNextPathNode(this) != 0) {
                FUN_00219018(0.0f, this);
                if (m_nMoveState == PEDMOVE_RUN) {
                    bIsRunning = true;
                }
                s32 moveState = m_nMoveState;
                if (Seek()) {
                    CPed_HandlePathNodeReached(this, 0);
                    UpdatePedLastPathNode(this);
                    ClearNextPathNode(this);
                }
                bIsRunning = false;
                SetMoveState(moveState);
            }
        }
        if (CPed_HasNextPathNode(this) != 0) {
            return;
        }
        if (desiredDir == 9) {
            desiredDir = GetNodeHeadingFromVector(m_matrix.pos.x - ms_vec2DFleePosition.x,
                                      m_matrix.pos.y - ms_vec2DFleePosition.y);
        }
        u32 dir = desiredDir;
        CPedModelInfo* modelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
        if (UpdatePedPathFindingState(this, static_cast<u8>(desiredDir), dirBuf, modelInfo->m_pedStatType == 0x27) == 0) {
            ResetPedState();
            return;
        }
        if (desiredDir < dirBuf[0]) {
            dir = (dir + 8) & 0xff;
        }
        if (IsPedNextPathNodeInvalid(this, 0) == 0) {
            if (static_cast<u32>(dirBuf[0]) != dir - 4) {
                m_nPathDir = dirBuf[0];
                m_chatTimer = CTimer::GetTimeInMilliseconds() + 2000;
                return;
            }
        }
        bUsePedNodeSeek = false;
        SetMoveState(PEDMOVE_RUN);
        Flee();
        return;
    }
    if ((m_nPedState == PED_FLEE_ENTITY || m_nPedState == PED_ON_FIRE) &&
        m_nPedStateTimer < CTimer::GetTimeInMilliseconds()) {
        f32 angle = CVectorAtan2(ms_vec2DFleePosition.x - m_matrix.pos.x,
                                 m_matrix.pos.y - ms_vec2DFleePosition.y);
        f32 normAngle = CGeneral::LimitRadianAngle(angle);
        m_fRotationDest = normAngle;
        if (m_fRotationCur + PI < normAngle) {
            m_fRotationDest = normAngle - TWO_PI;
        } else if (normAngle < m_fRotationCur - PI) {
            m_fRotationDest = normAngle + TWO_PI;
        }
    }
    if (CTimer::GetTimeInMilliseconds() < m_collidingThingTimer) {
        CEntity* collidingEntity = m_collidingEntityWhileFleeing;
        u32 timeRemaining = m_collidingThingTimer - CTimer::GetTimeInMilliseconds();
        if (collidingEntity != NULL) {
            f32 factor = (static_cast<f32>(static_cast<s32>(timeRemaining)) +
                          static_cast<f32>(static_cast<s32>(timeRemaining))) * 0.0004f;
            if (1.5f < factor) {
                f32 angle = CVectorAtan2(-DamageNormal().x, DamageNormal().y);
                m_fRotationDest = CGeneral::LimitRadianAngle(angle);
            } else {
                f32 entityAngle = CVectorAtan2(collidingEntity->m_matrix.pos.x - m_matrix.pos.x,
                                               m_matrix.pos.y - collidingEntity->m_matrix.pos.y);
                f32 normEntityAngle = CGeneral::LimitRadianAngle(entityAngle);
                f32 damageAngle = CVectorAtan2(-DamageNormal().x, DamageNormal().y);
                f32 normDamageAngle = CGeneral::LimitRadianAngle(damageAngle);
                if (normEntityAngle + PI < normDamageAngle) {
                    normDamageAngle -= TWO_PI;
                } else if (normDamageAngle < normEntityAngle - PI) {
                    normDamageAngle += TWO_PI;
                }
                if (1.0f < factor) {
                    factor = (factor - 1.0f) + (factor - 1.0f);
                    m_fRotationDest = factor * normDamageAngle + (1.0f - factor) * normEntityAngle;
                } else {
                    f32 curAngle = m_fRotationDest;
                    f32 combinedAngle = (normDamageAngle + normEntityAngle) * 0.5f;
                    if (curAngle + PI < combinedAngle) {
                        combinedAngle -= TWO_PI;
                    } else if (combinedAngle < curAngle - PI) {
                        combinedAngle += TWO_PI;
                    }
                    m_fRotationDest = factor * combinedAngle + (1.0f - factor) * curAngle;
                }
            }
            f32 curRot = CGeneral::LimitRadianAngle(m_fRotationCur);
            f32 destRot = m_fRotationDest;
            m_fRotationCur = curRot;
            if (curRot + PI < destRot) {
                m_fRotationDest = destRot - TWO_PI;
            } else if (destRot < curRot - PI) {
                m_fRotationDest = destRot + TWO_PI;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00205df8);
#endif

#ifdef NON_MATCHING
bool CPed::SetWanderPath(s8 pathStateDest) {
    u8 outDir[16];
    s32 startDir = pathStateDest;
    if (m_nPedState == PED_FIGHT) {
        return false;
    }
    if (IsPlayer()) {
        return false;
    }
    if (!IsPedInControl()) {
        m_nPathDir = pathStateDest;
        bStartWanderPathOnFoot = true;
        return false;
    }
    if (bKindaStayInSamePlace) {
        if (m_nPedType == 6 || CharCreatedBy != 1 || m_objective == 8) {
            ResetPedState();
            return false;
        }
        bKindaStayInSamePlace = false;
    }
    m_nPathDir = pathStateDest;
    if (startDir == 0) {
        startDir = static_cast<s8>(Mul64(CGeneral::GetRandomNumber(), 6) + 1);
    }
    CPedModelInfo* modelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
    s32 found = UpdatePedPathFindingState(this, static_cast<u8>(m_nPathDir), outDir, modelInfo->m_pedStatType == 0x27);
    while (found != 0) {
        if (CPed_HasNextPathNode(this) != 0) {
            modelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
            if (modelInfo->m_pedStatType == 0x27) {
                CPedPathNode* node = reinterpret_cast<CPedPathNode*>(m_pNextPathNode);
                CVectorPad pos;
                pos.x = static_cast<f32>(node->x) * 0.125f;
                pos.y = static_cast<f32>(node->y) * 0.125f;
                pos.z = static_cast<f32>(node->z);
                if (node->z < 0) {
                    pos.z -= 100.0f;
                }
                if (CPopulation_IsSkateable(&pos) == 0) {
                    ResetPedState();
                }
            }
            m_nPathDir = outDir[0];
            SetPedState(PED_WANDER_PATH);
            SetMoveState(PEDMOVE_WALK);
            bIsRunning = false;
            return true;
        }
        s32 nextDir = static_cast<s8>(m_nPathDir + 1) % 8;
        m_nPathDir = static_cast<s8>(nextDir);
        if (nextDir == startDir) {
            ClearAll();
            break;
        }
        modelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
        found = UpdatePedPathFindingState(this, static_cast<u8>(nextDir), outDir, modelInfo->m_pedStatType == 0x27);
    }
    ResetPedState();
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00206568);
INCLUDE_ASM("asm/nonmatchings/ped3", func_00206874);
#endif

#ifdef NON_MATCHING
void CPed::WanderPath() {
    u8 outDir[16];
    CVectorPad pos;
    if (CPed_HasNextPathNode(this) == 0) {
        ResetPedState();
        return;
    }
    if (m_nWaitState == 0 &&
        (m_nMoveState == PEDMOVE_STILL || m_nMoveState == PEDMOVE_NONE)) {
        SetMoveState(PEDMOVE_WALK);
    }
    FUN_00219018(1.0f, this);
    if (!Seek()) {
        return;
    }
    s8 curDir = m_nPathDir;
    u32 randVal = ((u32)m_nRandomSeed + CTimer::GetFrameCounter() * 3) % 100;
    s8 dirToAvoid = (curDir < 4) ? (s8)(curDir + 4) : (s8)(curDir - 4);
    u8 tries = 0;
    outDir[0] = 9;
    if (randVal > 90) {
        m_nPathDir = (s8)(m_nPathDir - 2);
        if (m_nPathDir < 0) {
            m_nPathDir = (s8)(m_nPathDir + 8);
        }
    } else if (randVal > 80) {
        m_nPathDir = (s8)((m_nPathDir + 2) % 8);
    }
    CPed_HandlePathNodeReached(this, 0);
    UpdatePedLastPathNode(this);
    CPedModelInfo* modelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
    UpdatePedPathFindingState(this, (u8)m_nPathDir, outDir, modelInfo->m_pedStatType == 0x27);
    modelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
    if (modelInfo->m_pedStatType == 0x27 && CPed_HasNextPathNode(this) != 0) {
        FUN_00218818(this, &pos);
        if (CPopulation_IsSkateable(&pos) == 0) {
            ClearNextPathNode(this);
        }
    }
    while (true) {
        if (CPed_HasNextPathNode(this) != 0) {
            m_nPathDir = (s8)outDir[0];
            if (IsPedNextPathNodeInvalid(this, 0) != 0) {
                SetPedNextPathNode(this, NULL);
                SetWaitState(8, NULL, 0, 0);
                Say(0x97);
            } else if (CanPedUseTaskPathB(this) != 0) {
                SetWaitState(1, NULL, 0, 0);
            } else if (CanPedUseTaskPathA(this) != 0) {
                SetWaitState(2, NULL, 0, 0);
            }
            return;
        }
        tries++;
        m_nPathDir = (s8)((m_nPathDir + 1) % 8);
        if (tries > 7) {
            break;
        }
        modelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
        UpdatePedPathFindingState(this, (u8)m_nPathDir, outDir, modelInfo->m_pedStatType == 0x27);
        if (CPed_HasNextPathNode(this) != 0 && (s8)outDir[0] != dirToAvoid) {
            CPed_HandlePathNodeRejected(this, 0);
            ClearNextPathNode(this);
        }
        modelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
        if (modelInfo->m_pedStatType == 0x27 && CPed_HasNextPathNode(this) != 0) {
            FUN_00218818(this, &pos);
            if (CPopulation_IsSkateable(&pos) == 0) {
                ClearNextPathNode(this);
            }
        }
    }
    ClearAll();
    ResetPedState();
    DPRINT(D_004ABC20,
                 fptodp(m_matrix.pos.x),
                 fptodp(m_matrix.pos.y),
                 fptodp(m_matrix.pos.z),
                 CharCreatedBy == 2 ? D_004ABC90 : D_004ABCA0);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00206878);
#endif

#ifdef NON_MATCHING
void CPed::Avoid() {
    if (CPed_bUseNewPathFinding != 0 || IsPathAvoidanceEnabled() != 0) {
        return;
    }
    s8 temper = m_pedStats->m_temper;
    if (temper > m_pedStats->m_fear && temper >= 0x33) {
        return;
    }
    if (m_nPedStateTimer >= CTimer::GetTimeInMilliseconds() ||
        m_nMoveState == PEDMOVE_STILL || m_nMoveState == PEDMOVE_NONE) {
        return;
    }
    CPed* threat = m_apNearPeds[0];
    if (threat == NULL || threat->m_nPedState == PED_DEAD ||
        threat == static_cast<CPed*>(CPed_GetSeekTarget(this)) ||
        threat == m_pedInObjective) {
        return;
    }
    if ((CPedType_ms_apPedType[m_nPedType]->m_nAvoid & CPedType_ms_apPedType[threat->m_nPedType]->m_nFlag) == 0) {
        return;
    }
    f32 sinA = -GameSin(m_fRotationCur * 0.9999956f);
    f32 cosA = GameCos(m_fRotationCur * 0.9999956f);
    f32 lenSq = sinA * sinA + cosA * cosA;
    f32 dirX = 1.0f;
    if (0.0f < lenSq) {
        f32 inv = 1.0f / sqrtf(lenSq);
        cosA *= inv;
        dirX = sinA * inv;
    }
    f32 dx = threat->m_matrix.pos.x - (m_matrix.pos.x + dirX * 1.25f);
    f32 dy = threat->m_matrix.pos.y - (m_matrix.pos.y + cosA * 1.25f);
    if (sqrtf(dx * dx + dy * dy) <= 1.0f && CPed_OurPedCanSeeThisOne(this, threat, 0) != 0) {
        u32 now = CTimer::GetTimeInMilliseconds();
        m_fRotationDest += 0.7853982f;
        m_nPedStateTimer = now + (((s32)m_nRandomSeed + (s32)(CTimer::GetFrameCounter() * 3)) % 1000) / 5 + 500;
        if (!bIsLooking) {
            CPed_SetLookFlag(this, threat, 0, 0, 0);
            CPed_SetLookTimer(this, Mul64(CGeneral::GetRandomNumber(), 300) + 500);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00206ce8);
#endif

#ifdef NON_MATCHING
CVectorPad* CPed::SeekFollowingPath() {
    if (D_004FE990 == 0) {
        D_004FE990 = 1;
    }
    if (CPed_bUseNewPathFinding != 0) {
        if (((m_pathFind.m_nFlags >> 21) & 1U) != 0) {
            return NULL;
        }
        FUN_0017b900(&D_004FE980);
        return &D_004FE980;
    }
    if (m_nCurPathNodeId < m_nNumPathNodes && m_nNumPathNodes != 0) {
        CPathNode* node = m_pPathNodesToGo[m_nCurPathNodeId];
        D_004FE980 = node->GetPos();
        f32 dx = D_004FE980.x - m_matrix.pos.x;
        f32 dy = D_004FE980.y - m_matrix.pos.y;
        if (sqrtf(dx * dx + dy * dy) < m_distanceToCountSeekDone) {
            s16 nextIdx = (s16)(m_nCurPathNodeId + 1);
            m_nCurPathNodeId = nextIdx;
            if (nextIdx < m_nNumPathNodes) {
                m_pCurPathNode = m_pPathNodesToGo[nextIdx];
            }
        }
        if (m_nCurPathNodeId != m_nNumPathNodes) {
            return &D_004FE980;
        }
    }
    bAvoidancePathActive = false;
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00206fd0);
INCLUDE_ASM("asm/nonmatchings/ped3", func_00207198);
#endif

#ifdef NON_MATCHING
bool CPed::SetFollowPath(const CVectorPad& dest, f32 radius, s32 state,
                         CEntity* walkAroundEnt, CEntity* targetEnt, s32 time) {
    CVectorPad p1;
    CVectorPad p2;
    SetPedMoveSpeedRatio(0.5f, this);
    if (m_nPedState == PED_FOLLOW_PATH) {
        bool changed = false;
        bool checkTarget = false;
        if (walkAroundEnt == NULL) {
            if (GetPedRefEntity3AC(this) != NULL) {
                changed = true;
            } else {
                checkTarget = true;
            }
        } else if (walkAroundEnt == static_cast<CEntity*>(GetPedRefEntity3AC(this))) {
            checkTarget = true;
        } else {
            changed = true;
        }
        if (checkTarget) {
            bool checkPos = false;
            if (targetEnt == NULL) {
                if (m_pFollowPathTarget != NULL) {
                    changed = true;
                } else {
                    checkPos = true;
                }
            } else if (targetEnt == m_pFollowPathTarget) {
                if (m_nPedState == PED_SEEK_POS) {
                    checkPos = true;
                } else {
                    GetPedTaskPos410(&p2, this);
                    p1 = targetEnt->m_matrix.pos - p2;
                    if (1.0f < p1.MagnitudeSqr()) {
                        changed = true;
                    }
                }
            } else {
                changed = true;
            }
            if (!changed && checkPos && walkAroundEnt == NULL && targetEnt == NULL) {
                GetPedTaskPos410(&p2, this);
                p1 = dest - p2;
                if (1.0f < p1.MagnitudeSqr()) {
                    changed = true;
                }
            }
        }
        if (!changed) {
            return false;
        }
    }
    if (bAvoidancePathActive) {
        CPed_ResetPathNodes(reinterpret_cast<u8*>(this));
    }
    SetPedPathNodeTimer(this, CTimer::GetTimeInMilliseconds() + time);
    SetPedRefEntity3AC(this, walkAroundEnt);
    if (m_pFollowPathTarget != NULL) {
        m_pFollowPathTarget->CleanUpOldReference(&m_pFollowPathTarget);
    }
    m_pFollowPathTarget = targetEnt;
    const CVectorPad* followDest = &dest;
    if (targetEnt != NULL) {
        targetEnt->RegisterReference(&m_pFollowPathTarget);
        if (targetEnt->IsPed()) {
            followDest = &targetEnt->m_matrix.pos;
        }
    }
    SetPedTaskPos410(this, followDest);
    if (targetEnt != NULL && m_nPedState == PED_SEEK_POS) {
        CPed_GetSeekPosition(&p1, this);
        SetPedTaskPos410(this, &p1);
    }
    SetPedTaskTargetRadius((0.0f < radius) ? radius : 20.0f, this);
    if (state != PEDMOVE_RUN && state != PEDMOVE_WALK) {
        state = PEDMOVE_WALK;
    }
    m_followPathMoveStateActual = state;
    if (GetPedRefEntity3AC(this) == NULL) {
        return SetFollowPathStatic();
    }
    if (IsPathAvoidanceEnabled() != 0) {
        CEntity* e = static_cast<CEntity*>(GetPedRefEntity3AC(this));
        if (!e->IsBuilding() &&
            !static_cast<CEntity*>(GetPedRefEntity3AC(this))->IsDummy()) {
            return true;
        }
    }
    if (IsAvoidanceUpdateEnabled() == 0) {
        return SetFollowPathDynamic();
    }
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_002071a0);
#endif

#ifdef NON_MATCHING
u32 IsWanderPathClear(const CVectorPad& from, const CVectorPad& to) __asm__("FUN_002074d8");
u32 IsWanderPathClear(const CVectorPad& from, const CVectorPad& to) {
    AvoidancePoint pointFrom;
    AvoidancePoint pointTo;
    CVectorPad t1;
    CVectorPad t2;
    AvoidanceLine colLine;
    u8 compressed[16];
    FUN_001e3498(&pointFrom);
    FUN_001e3498(&pointTo);
    t1 = from;
    ClampPosZToPlayer(&t1, compressed);
    t2 = to;
    ClampPosZToPlayer(&t2, compressed + 4);
    colLine.m_pStart = NULL;
    colLine.m_pEnd = NULL;
    colLine.m_fRadius70 = 0.3f;
    colLine.m_nFlags70 = (colLine.m_nFlags70 & ~0x400000000ULL) | 0x800000000ULL;
    FUN_004727f0(&colLine);
    FUN_00472790(&colLine, &pointFrom);
    if (colLine.m_pEnd != &pointTo) {
        FUN_004727f0(&colLine);
        colLine.m_pEnd = &pointTo;
    }
    colLine.m_nFlags70 = (colLine.m_nFlags70 & ~0x400000000ULL) | 0x400000000ULL;
    AvoidanceRayResult* hit = FUN_00396bc0(colLine.m_fRadius70, &colLine);
    u32 result = (hit->m_nFlags40 & 0x100000000ULL) != 0;
    pointFrom.m_pVTable = D_00491E78;
    pointTo.m_pVTable = D_00491E78;
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_002074d8);
#endif

#ifdef NON_MATCHING
bool CPed::SetFollowPathStatic() {
    s16 dummyCount[8];
    CVectorPad p1, p2, p3;
    CPathNode* dummyNodes[4];

    ResetPathNodes();
    dummyCount[0] = 0;

    s16* countPtr;
    CPathNode** nodesPtr;
    s32 maxNodes;
    if (CPed_bUseNewPathFinding == 0) {
        countPtr = &m_nNumPathNodes;
        nodesPtr = m_pPathNodesToGo;
        maxNodes = 8;
    } else {
        countPtr = dummyCount;
        nodesPtr = dummyNodes;
        maxNodes = 1;
    }

    GetPedTaskPos410(&p2, this);
    p1 = m_matrix.pos - p2;
    if (p1.MagnitudeSqr() < GetPedTaskTargetRadius(this) * GetPedTaskTargetRadius(this)) {
        GetPedTaskPos410(&p3, this);
        if (IsWanderPathClear(m_matrix.pos, p3) != 0) {
            RestorePreviousState();
            if (m_objective == 0) {
                if (m_followPathMoveStateActual == PEDMOVE_RUN) {
                    GetPedTaskPos410(&p1, this);
                    SetPedObjectiveAtPos(this, 0x19, &p1);
                } else {
                    GetPedTaskPos410(&p1, this);
                    SetPedObjectiveAtPos(this, 0x18, &p1);
                }
            }
            SetPedState(PED_NONE);
            return true;
        }
    }

    if (CPed_bUseNewPathFinding == 0) {
        p1 = m_matrix.pos;
        GetPedTaskPos410(&p2, this);
        DoPathSearch(999999.9f, gThePaths, 1, &p1, -1, &p2, nodesPtr, countPtr, maxNodes,
                     NULL, NULL, -1, CharCreatedBy == 2);
        if (*countPtr == 0) {
            RestorePreviousState();
            if (m_objective == 0) {
                if (m_followPathMoveStateActual == PEDMOVE_RUN) {
                    GetPedTaskPos410(&p1, this);
                    SetPedObjectiveAtPos(this, 0x19, &p1);
                } else {
                    GetPedTaskPos410(&p1, this);
                    SetPedObjectiveAtPos(this, 0x18, &p1);
                }
            }
            SetPedState(PED_NONE);
            return true;
        }
        if (*countPtr > 0 && nodesPtr[0] != m_pCurPathNode) {
            s32 numToShift = maxNodes - 1;
            for (s32 i = 0; i < numToShift; i++) {
                nodesPtr[i] = nodesPtr[i + 1];
            }
            --*countPtr;
        }
    }

    if (IsAvoidanceUpdateEnabled() == 0) {
        for (s32 i = 0; i < *countPtr; i++) {
            CVectorPad nodePos = nodesPtr[i]->GetPos();
            GetPedTaskPos410(&p2, this);
            p3 = nodePos - p2;
            if (p3.MagnitudeSqr() < GetPedTaskTargetRadius(this) * GetPedTaskTargetRadius(this) &&
                IsWanderPathClear(nodePos, p2) != 0) {
                *countPtr = static_cast<s16>(i + 1);
                break;
            }
        }
    }

    m_nCurPathNodeId = 0;
    if (m_pCurPathNode != NULL) {
        for (s32 i = 0; i < *countPtr; i++) {
            if (nodesPtr[i] == m_pCurPathNode) {
                m_nCurPathNodeId = static_cast<s16>(i);
                break;
            }
        }
    }

    s32 prevLastState = m_nLastPedState;
    m_pCurPathNode = nodesPtr[m_nCurPathNodeId];
    CPed_SetLastPedState(this, 0);
    SetStoredState();
    if (m_nLastPedState == 0) {
        CPed_SetLastPedState(this, prevLastState);
    }
    SetPedState(PED_FOLLOW_PATH);
    SetMoveState(m_followPathMoveStateActual);
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_002076a8);
INCLUDE_ASM("asm/nonmatchings/ped3", func_00207BC0);
#endif

#ifdef NON_MATCHING
bool CPed::SetFollowPathDynamic() {
    CVectorPad localCorners[4];
    CVectorPad worldCorners[4];
    CVectorPad edgeNormals[4];
    f32 planeD[4];
    CVectorPad path1[5];
    CVectorPad path2[5];
    CColPoint colPoint;

    CEntity* walkAround = static_cast<CEntity*>(GetPedRefEntity3AC(this));
    CColModel* colModel = CModelInfo::ms_modelInfoPtrs[walkAround->m_nModelIndex]->GetColModel();
    f32 minX = colModel->m_boundBox.m_vecMin.x - 0.35f;
    f32 minY = colModel->m_boundBox.m_vecMin.y - 0.35f;

    walkAround = static_cast<CEntity*>(GetPedRefEntity3AC(this));
    colModel = CModelInfo::ms_modelInfoPtrs[walkAround->m_nModelIndex]->GetColModel();
    f32 maxX = colModel->m_boundBox.m_vecMax.x + 0.35f;
    f32 maxY = colModel->m_boundBox.m_vecMax.y + 0.35f;

    localCorners[0].x = minX; localCorners[0].y = minY; localCorners[0].z = 0.0f;
    localCorners[1].x = maxX; localCorners[1].y = minY; localCorners[1].z = 0.0f;
    localCorners[2].x = maxX; localCorners[2].y = maxY; localCorners[2].z = 0.0f;
    localCorners[3].x = minX; localCorners[3].y = maxY; localCorners[3].z = 0.0f;

    walkAround = static_cast<CEntity*>(GetPedRefEntity3AC(this));
    if (walkAround->IsVehicle() && CVehicle_IsUpsideDown(GetPedRefEntity3AC(this))) {
        CVectorPad savedCorner = localCorners[0];
        localCorners[0] = localCorners[1];
        localCorners[1] = savedCorner;
        savedCorner = localCorners[2];
        localCorners[2] = localCorners[3];
        localCorners[3] = savedCorner;
    }

    const CMatrix& mat = static_cast<CEntity*>(GetPedRefEntity3AC(this))->m_matrix;
    f32 pedZ = m_matrix.pos.z;
    for (s32 i = 0; i < 4; i++) {
        worldCorners[i].x = mat.right.x * localCorners[i].x + mat.up.x * localCorners[i].y +
                            mat.at.x * localCorners[i].z + mat.pos.x;
        worldCorners[i].y = mat.right.y * localCorners[i].x + mat.up.y * localCorners[i].y +
                            mat.at.y * localCorners[i].z + mat.pos.y;
        worldCorners[i].z = pedZ;
    }

    CVectorPad prev = worldCorners[3];
    for (s32 i = 0; i < 4; i++) {
        CVectorPad edge = worldCorners[i] - prev;
        edge.Normalise();
        edgeNormals[i].x = edge.y;
        edgeNormals[i].y = -edge.x;
        edgeNormals[i].z = 0.0f;
        planeD[i] = -(prev.x * edgeNormals[i].x + prev.y * edgeNormals[i].y);
        prev = worldCorners[i];
    }

    CVectorPad startPos = m_matrix.pos;
    CVectorPad endPos;
    GetPedTaskPos410(&endPos, this);
    CVectorPad dir = endPos - startPos;
    dir.Normalise();

    CVectorPad origStart = startPos;
    bool anyClear = false;
    for (s32 i = 0; i < 4; i++) {
        f32 d1 = DotProduct(edgeNormals[i], startPos) + planeD[i];
        s32 s1 = (d1 > 0.1f) ? 1 : ((d1 < -0.1f) ? -1 : 0);
        f32 d2 = DotProduct(edgeNormals[i], endPos) + planeD[i];
        s32 s2 = (d2 > 0.1f) ? 1 : ((d2 < -0.1f) ? -1 : 0);
        if (s1 == -1 && s2 == 1) {
            f32 t = -(DotProduct(edgeNormals[i], origStart) + planeD[i]) / DotProduct(edgeNormals[i], dir);
            endPos = origStart + dir * t;
        } else if (s1 == 1 && s2 == -1) {
            f32 t = -(DotProduct(edgeNormals[i], origStart) + planeD[i]) / DotProduct(edgeNormals[i], dir);
            startPos = origStart + dir * t;
        } else if (s1 != -1 && s2 != -1) {
            anyClear = true;
            if (s1 == 0) {
                startPos += edgeNormals[i] * (0.1f - d1);
            }
            if (s2 == 0) {
                endPos += edgeNormals[i] * (0.1f - d2);
            }
        }
    }

    if (!anyClear) {
        CVectorPad center;
        center.x = 0.0f; center.y = 0.0f; center.z = 0.0f;
        for (s32 i = 0; i < 4; i++) {
            center += worldCorners[i];
        }
        center *= 0.25f;

        f32 maxRSq = 0.0f;
        for (s32 i = 0; i < 4; i++) {
            f32 rSq = (worldCorners[i] - center).MagnitudeSqr();
            if (maxRSq < rSq) {
                maxRSq = rSq;
            }
        }
        CColSphere sphere;
        sphere.Set(sqrtf(maxRSq) * 1.1f, center, 0, 0);

        CVectorPad dest;
        GetPedTaskPos410(&dest, this);
        f32 dx = dest.x - m_matrix.pos.x;
        f32 dy = dest.y - m_matrix.pos.y;
        f32 dSq = dx * dx + dy * dy;
        f32 dLen = sqrtf(dSq);
        if (dLen == 0.0f) {
            return false;
        }

        CVectorPad rayDir;
        if (0.0f < dSq) {
            f32 inv = 1.0f / dLen;
            rayDir.x = dx * inv;
            rayDir.y = dy * inv;
        } else {
            rayDir.x = 1.0f;
            rayDir.y = 0.0f;
        }
        rayDir.z = 0.0f;
        CVectorPad pedPos = m_matrix.pos;
        if (!sphere.IntersectRay(pedPos, rayDir, startPos, endPos)) {
            SetPedPathNodeTimer(this, 0);
            if (m_nPedState == PED_FOLLOW_PATH) {
                RestorePreviousState();
            }
            return false;
        }
    }

    s32 enterEdge = -1;
    s32 exitEdge = -1;
    CVectorPad segDir = endPos - startPos;
    segDir.Normalise();
    CVectorPad clipStart = startPos;
    for (s32 i = 0; i < 4; i++) {
        f32 d1 = DotProduct(edgeNormals[i], startPos) + planeD[i];
        f32 d2 = DotProduct(edgeNormals[i], endPos) + planeD[i];
        if (d1 > 0.0f && d2 < 0.0f) {
            f32 t = -(planeD[i] + DotProduct(edgeNormals[i], clipStart)) / DotProduct(edgeNormals[i], segDir);
            startPos = clipStart + segDir * t;
            enterEdge = i;
        } else if (d1 < 0.0f && d2 > 0.0f) {
            f32 t = -(planeD[i] + DotProduct(edgeNormals[i], clipStart)) / DotProduct(edgeNormals[i], segDir);
            endPos = clipStart + segDir * t;
            exitEdge = i;
        }
    }
    if (exitEdge < 0 || enterEdge < 0) {
        SetPedPathNodeTimer(this, 0);
        if (m_nPedState == PED_FOLLOW_PATH) {
            RestorePreviousState();
        }
        return exitEdge >= 0 && enterEdge >= 0;
    }

    s32 frontCircular = (enterEdge + 4) % 4;
    s32 frontCircularMinusOne = (enterEdge + 3) % 4;
    s32 behindCircular = (exitEdge + 4) % 4;
    s32 behindCircularMinusOne = (exitEdge + 3) % 4;

    s32 path1Count = 2;
    path1[0] = m_matrix.pos;
    path1[1] = worldCorners[frontCircularMinusOne];
    s32 idx1 = frontCircularMinusOne;
    while (idx1 != behindCircular) {
        idx1 = (idx1 + 3) % 4;
        path1[path1Count++] = worldCorners[idx1];
    }
    CVectorPad followDest;
    GetPedTaskPos410(&followDest, this);
    path1[path1Count++] = followDest;

    s32 path2Count = 2;
    path2[0] = m_matrix.pos;
    path2[1] = worldCorners[frontCircular];
    s32 idx2 = frontCircular;
    while (idx2 != behindCircularMinusOne) {
        idx2 = (idx2 + 5) % 4;
        path2[path2Count++] = worldCorners[idx2];
    }
    GetPedTaskPos410(&followDest, this);
    path2[path2Count++] = followDest;

    CVectorPad center2;
    center2.x = 0.0f; center2.y = 0.0f; center2.z = 0.0f;
    for (s32 i = 0; i < 4; i++) {
        center2 += worldCorners[i];
    }
    center2 *= 0.25f;

    bool path1Ok = true;
    CEntity* hit1 = NULL;
    s32 stopNode1 = path1Count;
    CVectorPad current = path1[0];
    for (s32 i = 1; i < path1Count; i++) {
        CVectorPad next = path1[i];
        CVectorPad route = next - current;
        f32 dx;
        f32 dy;
        f32 dSq = route.x * route.x + route.y * route.y;
        if (dSq <= 0.0f) {
            dx = 1.0f;
            dy = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(dSq);
            dx = route.x * inv;
            dy = route.y * inv;
        }
        f32 nx = dy * 0.5f;
        f32 ny = -dx * 0.5f;
        if (nx * (next.x - center2.x) + ny * (next.y - center2.y) < 0.0f) {
            nx = -nx;
            ny = -ny;
        }
        CVectorPad sideStart = current;
        sideStart.x += nx;
        sideStart.y += ny;
        CVectorPad sideEnd = next;
        sideEnd.x += nx;
        sideEnd.y += ny;
        if (CWorld_ProcessLineOfSight(&current, &next, &colPoint, &hit1, 1, 1, 1, 1) != 0 ||
            CWorld_ProcessLineOfSight(&sideStart, &sideEnd, &colPoint, &hit1, 1, 1, 1, 1) != 0) {
            if (hit1 == static_cast<CEntity*>(GetPedRefEntity3AC(this)) || hit1 == this ||
                hit1 == static_cast<CEntity*>(CPed_GetSeekTarget(this))) {
                hit1 = NULL;
            } else {
                bool ignore = false;
                if (hit1 != NULL && hit1->IsPed()) {
                    CPed* hitPed = static_cast<CPed*>(hit1);
                    if (hitPed->m_nPedState != PED_IDLE &&
                        DotProduct(next - current, hit1->GetForward()) >= 0.0f &&
                        hitPed->m_pedInObjective != this) {
                        ignore = true;
                    }
                }
                if (!ignore) {
                    path1Ok = false;
                    stopNode1 = i;
                    break;
                }
            }
        }
        current = next;
    }

    bool path2Ok = true;
    CEntity* hit2 = NULL;
    s32 stopNode2 = path2Count;
    current = path2[0];
    for (s32 i = 1; i < path2Count; i++) {
        CVectorPad next = path2[i];
        CVectorPad route = next - current;
        f32 dx;
        f32 dy;
        f32 dSq = route.x * route.x + route.y * route.y;
        if (dSq <= 0.0f) {
            dx = 1.0f;
            dy = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(dSq);
            dx = route.x * inv;
            dy = route.y * inv;
        }
        f32 nx = dy * 0.5f;
        f32 ny = -dx * 0.5f;
        if (nx * (next.x - center2.x) + ny * (next.y - center2.y) < 0.0f) {
            nx = -nx;
            ny = -ny;
        }
        CVectorPad sideStart = current;
        sideStart.x += nx;
        sideStart.y += ny;
        CVectorPad sideEnd = next;
        sideEnd.x += nx;
        sideEnd.y += ny;
        if (CWorld_ProcessLineOfSight(&current, &next, &colPoint, &hit2, 1, 1, 1, 1) != 0 ||
            CWorld_ProcessLineOfSight(&sideStart, &sideEnd, &colPoint, &hit2, 1, 1, 1, 1) != 0) {
            if (hit2 == static_cast<CEntity*>(GetPedRefEntity3AC(this)) || hit2 == this ||
                hit2 == static_cast<CEntity*>(CPed_GetSeekTarget(this))) {
                hit2 = NULL;
            } else {
                bool ignore = false;
                if (hit2 != NULL && hit2->IsPed()) {
                    CPed* hitPed = static_cast<CPed*>(hit2);
                    if (hitPed->m_nPedState != PED_IDLE &&
                        DotProduct(next - current, hit2->GetForward()) >= 0.0f &&
                        hitPed->m_pedInObjective != this) {
                        ignore = true;
                    }
                }
                if (!ignore) {
                    path2Ok = false;
                    stopNode2 = i;
                    break;
                }
            }
        }
        current = next;
    }

    f32 path1Length = 0.0f;
    for (s32 i = 0; i < path1Count - 1; i++) {
        path1Length += sqrtf((path1[i + 1] - path1[i]).MagnitudeSqr());
    }
    f32 path2Length = 0.0f;
    for (s32 i = 0; i < path2Count - 1; i++) {
        path2Length += sqrtf((path2[i + 1] - path2[i]).MagnitudeSqr());
    }

    s32 chosen;
    if (path1Ok && path2Ok) {
        chosen = (path1Length < path2Length) ? 1 : 2;
    } else if (path1Ok) {
        chosen = 1;
    } else if (path2Ok) {
        chosen = 2;
    } else if (stopNode1 == 1 && stopNode2 > 1) {
        chosen = 2;
    } else if (stopNode1 > 1 && stopNode2 == 1) {
        chosen = 1;
    } else if (hit1 == hit2) {
        chosen = (path1Length < path2Length) ? 1 : 2;
    } else {
        CColModel* hit1ColModel = CModelInfo::ms_modelInfoPtrs[hit1->m_nModelIndex]->GetColModel();
        CColModel* hit2ColModel = CModelInfo::ms_modelInfoPtrs[hit2->m_nModelIndex]->GetColModel();
        chosen = (hit1ColModel->m_boundSphere.m_fRadius < hit2ColModel->m_boundSphere.m_fRadius) ? 1 : 2;
    }

    if (CPed_bUseNewPathFinding == 0) {
        if (chosen == 1) {
            ResetPathNodes();
            for (s32 i = 1; i < path1Count - 1; i++) {
                CPedPathNode& node = m_pathNodeObjPool[m_nNumPathNodes];
                node.x = static_cast<s16>(static_cast<s32>(path1[i].x * 8.0f));
                node.y = static_cast<s16>(static_cast<s32>(path1[i].y * 8.0f));
                if (path1[i].z < 0.0f) {
                    node.z = static_cast<s8>(static_cast<s32>(path1[i].z + 100.0f));
                } else {
                    node.z = static_cast<s8>(static_cast<s32>(path1[i].z));
                }
                m_pPathNodesToGo[m_nNumPathNodes] = reinterpret_cast<CPathNode*>(&node);
                m_nNumPathNodes++;
            }
        } else if (chosen == 2) {
            ResetPathNodes();
            for (s32 i = 1; i < path2Count - 1; i++) {
                CPedPathNode& node = m_pathNodeObjPool[m_nNumPathNodes];
                node.x = static_cast<s16>(static_cast<s32>(path2[i].x * 8.0f));
                node.y = static_cast<s16>(static_cast<s32>(path2[i].y * 8.0f));
                if (path2[i].z < 0.0f) {
                    node.z = static_cast<s8>(static_cast<s32>(path2[i].z + 100.0f));
                } else {
                    node.z = static_cast<s8>(static_cast<s32>(path2[i].z));
                }
                m_pPathNodesToGo[m_nNumPathNodes] = reinterpret_cast<CPathNode*>(&node);
                m_nNumPathNodes++;
            }
        }
    }

    s32 pathStatus = IsPedPathFinished(this);
    if (pathStatus == 0) {
        s32 oldLastState = m_nLastPedState;
        CPed_SetLastPedState(this, 0);
        SetStoredState();
        if (m_nLastPedState == 0) {
            CPed_SetLastPedState(this, oldLastState);
        }
        SetPedState(PED_FOLLOW_PATH);
        SetMoveState(m_followPathMoveStateActual);
        return true;
    }
    SetPedPathNodeTimer(this, 0);
    if (m_nPedState == PED_FOLLOW_PATH) {
        RestorePreviousState();
    }
    return pathStatus == 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00207bc8);
#endif

#ifdef NON_MATCHING
void CPed::ResetPathNodes() {
    for (s32 i = 7; i >= 0; i--) {
        m_pPathNodesToGo[i] = NULL;
    }
    m_nNumPathNodes = 0;
    m_nCurPathNodeId = 0;
}
#else
extern "C" void FUN_002097b8(u8* ped) {
    u32* p = (u32*)(ped + 0x3a8);
    for (s32 i = 7; i >= 0; i--) {
        *p-- = 0;
    }
    *(s16*)(ped + 0x388) = 0;
    *(s16*)(ped + 0x38a) = 0;
}
#endif

#ifdef NON_MATCHING
void CPed::FollowPath() {
    CVectorPad followDest;
    if ((GetPedPathNodeTimer(this) == 0 || m_snTimeInMilliseconds <= GetPedPathNodeTimer(this)) &&
        IsPedPathFinished(this) == 0) {
        UpdatePedTaskTargetFromPath(this);
        SetPedTaskFlag22(this);
        if (Seek() && IsPedPathFinished(this) != 0) {
            RestorePreviousState();
            ResetPathNodes();
            s32 remainingTime = static_cast<s32>(GetPedPathNodeTimer(this) - m_snTimeInMilliseconds);
            GetPedTaskPos410(&followDest, this);
            f32 abortDistance = GetPedTaskTargetRadius(this);
            CEntity* walkAroundEnt = static_cast<CEntity*>(GetPedRefEntity3AC(this));
            SetFollowPath(followDest, abortDistance, m_followPathMoveStateActual,
                          walkAroundEnt, m_pFollowPathTarget, remainingTime);
        }
    } else {
        RestorePreviousState();
        ResetPathNodes();
        SetPedPathNodeTimer(this, 0);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_002097e8);
#endif

#ifdef NON_MATCHING
void CPed::SetEvasiveStep(CPhysical* reason, u8 animType) {
    if (m_nPedState == 0x1F ||
        bKindaStayInSamePlace ||
        m_attachedTo != NULL ||
        m_nPedState == PED_FIGHT ||
        !IsPedInControl()) {
        return;
    }
    if (!IsPlayer() && bRespondsToThreats) {
        // Ped responds to active threats; continue regardless of animType.
    } else if (animType == 0) {
        return;
    }

    u8 vehPressedHorn = 0;
    f32 angle = CGeneral::LimitRadianAngle(
        CVectorAtan2(m_matrix.pos.x - reason->m_matrix.pos.x,
                     reason->m_matrix.pos.y - m_matrix.pos.y));
    f32 curRot = CGeneral::LimitRadianAngle(m_fRotationCur);
    f32 diff = fabsf(angle - curRot);
    m_fRotationCur = curRot;
    if (PI < diff) {
        diff = TWO_PI - diff;
    }

    if (reason->IsVehicle() &&
        static_cast<CVehicle*>(reason)->m_vehType == 0 &&
        static_cast<CVehicle*>(reason)->m_nCarHornTimer != 0) {
        vehPressedHorn = 1;
        if (!IsPlayer()) {
            animType = vehPressedHorn;
        }
    }

    if (HALF_PI < diff && reason->m_nModelIndex != -0x3AF &&
        vehPressedHorn == 0 && animType == 0) {
        return;
    }

    CPed_SetLookFlag(this, reason, 1, 0, 0);
    if ((CGeneral::GetRandomNumber() & 1) != 0 &&
        reason->m_nModelIndex != -0x3AF && animType == 0) {
        if (GetAnimAssociation(m_pRwObject, 0xF) != NULL) {
            return;
        }
        CAnimBlendAssociation* assoc = BlendAnimation(8.0f, m_pRwObject, 0, 0xF);
        assoc->m_nFlags &= ~ASSOC_DELETEFADEDOUT;
        CAnimBlendAssociation_SetFinishCallback(assoc, reinterpret_cast<void (*)(void*, void*)>(CPed::PedEvadeCB), this);
    } else {
        f32 vehAngle = CVectorAtan2(-reason->m_vecFrictionMoveSpeed.x,
                                    reason->m_vecFrictionMoveSpeed.y);
        angle += PI;
        if (PI < angle) {
            angle -= TWO_PI;
        }
        if (0.0f < CGeneral::LimitRadianAngle(angle - vehAngle)) {
            angle = vehAngle - HALF_PI;
        } else {
            angle = vehAngle + HALF_PI;
        }
        s32 animId = (animType < 2) ? 0x91 : ((animType == 2) ? 0x9D : 0xAD);
        if (GetAnimAssociation(m_pRwObject, animId) != NULL) {
            return;
        }
        CAnimBlendAssociation* assoc = BlendAnimation(8.0f, m_pRwObject, 0, animId);
        assoc->m_nFlags &= ~ASSOC_DELETEFADEDOUT;
        CAnimBlendAssociation_SetFinishCallback(assoc, reinterpret_cast<void (*)(void*, void*)>(CPed::PedEvadeCB), this);
    }

    if (animType == 0) {
        Say(0x8D);
    }
    m_fRotationCur = CGeneral::LimitRadianAngle(angle);
    ClearAimFlag();
    s32 previousLastState = m_nLastPedState;
    CPed_SetLastPedState(this, 0);
    SetStoredState();
    if (m_nLastPedState == 0) {
        CPed_SetLastPedState(this, previousLastState);
    }
    SetPedState(0x1F);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00209908);
#endif

#ifdef NON_MATCHING
void CPed::SetEvasiveDive(CPhysical* reason, s8 flag) {
    if (m_nPedState == PED_FIGHT ||
        bKindaStayInSamePlace ||
        m_attachedTo != NULL ||
        !IsPedInControl() ||
        !bRespondsToThreats) {
        return;
    }

    bool roll = false;
    f32 targetRot = m_fRotationCur;
    if (reason->IsVehicle() &&
        static_cast<CVehicle*>(reason)->m_vehType == 0 &&
        static_cast<CVehicle*>(reason)->m_nCarHornTimer != 0 &&
        !IsPlayer()) {
        flag = 1;
    }

    if (flag == 0) {
        if (IsPlayer()) {
            m_pEvadingFrom = reason;
            m_bPadCC9 = 5;
            if (reason != NULL) {
                reason->RegisterReference(&m_pEvadingFrom);
            }
            return;
        }
        targetRot = CGeneral::LimitRadianAngle(
            CVectorAtan2(m_matrix.pos.x - reason->m_matrix.pos.x,
                         reason->m_matrix.pos.y - m_matrix.pos.y));
        f32 curRot = CGeneral::LimitRadianAngle(m_fRotationCur);
        f32 diff = fabsf(targetRot - curRot);
        m_fRotationCur = curRot;
        if (PI < diff) {
            diff = TWO_PI - diff;
        }
        if (HALF_PI < diff) {
            if ((CGeneral::GetRandomNumber() & 7) != 0) {
                return;
            }
        } else {
            roll = (CGeneral::GetRandomNumber() & 1) != 0;
        }
        targetRot += HALF_PI;
        if ((CGeneral::GetRandomNumber() & 1) != 0) {
            targetRot -= PI;
        }
        Say(0x8D);
    } else if (reason != NULL) {
        targetRot = CVectorAtan2(-reason->m_vecFrictionMoveSpeed.x,
                                 reason->m_vecFrictionMoveSpeed.y);
        u64 diveDir = (m_nPedFlags2 >> 0x26) & 3;
        if (diveDir == 1) {
            targetRot -= HALF_PI;
        } else if (diveDir == 0) {
            targetRot += static_cast<f32>(CGeneral::GetRandomNumber() & 1) * PI - HALF_PI;
        } else if (diveDir == 2) {
            targetRot += HALF_PI;
        }
        targetRot = CGeneral::LimitRadianAngle(targetRot);
    }

    if (((1UL << GetWeapon()->m_eWeaponType) & 0xE3AFFFFFEUL) != 0) {
        CAnimBlendAssociation* assoc = GetAnimAssociation(m_pRwObject, 0xD6);
        if (assoc != NULL) assoc->m_fBlendDelta = -1000.0f;
        assoc = GetAnimAssociation(m_pRwObject, 0xD7);
        if (assoc != NULL) assoc->m_fBlendDelta = -1000.0f;
        assoc = GetAnimAssociation(m_pRwObject, 0xD8);
        if (assoc != NULL) assoc->m_fBlendDelta = -1000.0f;
        assoc = GetAnimAssociation(m_pRwObject, 0xD9);
        if (assoc != NULL) assoc->m_fBlendDelta = -1000.0f;
    }

    if (!roll && (IsPlayer() || (m_pedStats->m_nPedStatsFlags & 0x10) == 0)) {
        m_fRotationCur = targetRot;
        ClearLookFlag();
        ClearAimFlag();
        SetStoredState();
        SetPedState(0x30);
        CAnimBlendAssociation* assoc = BlendAnimation(8.0f, m_pRwObject, 0, 0x92);
        CAnimBlendAssociation_SetFinishCallback(assoc, reinterpret_cast<void (*)(void*, void*)>(CPed::PedEvadeCB), this);
    } else {
        m_fRotationCur = targetRot;
        ClearLookFlag();
        ClearAimFlag();
        CPed_SetLookFlag(this, reason, 1, 0, 0);
        if (GetAnimAssociation(m_pRwObject, 0x9C) != NULL) {
            return;
        }
        CAnimBlendAssociation* assoc = BlendAnimation(8.0f, m_pRwObject, 0, 0x9C);
        assoc->m_nFlags &= ~ASSOC_DELETEFADEDOUT;
        CAnimBlendAssociation_SetFinishCallback(assoc, reinterpret_cast<void (*)(void*, void*)>(CPed::PedEvadeCB), this);
        s32 previousLastState = m_nLastPedState;
        CPed_SetLastPedState(this, 0);
        SetStoredState();
        if (m_nLastPedState == 0) {
            CPed_SetLastPedState(this, previousLastState);
        }
        SetPedState(0x1F);
    }

    if (reason->IsVehicle() && m_nPedType == PEDTYPE_COP) {
        CVehicle* veh = static_cast<CVehicle*>(reason);
        if (veh->m_pDriver != NULL && veh->m_pDriver->IsPlayer()) {
            CWanted_RegisterCrime_Immediately(gPlayers[(u32)PlayerInFocus * 100] + 0x900, 8, &m_matrix.pos, this, 0);
            CWanted_RegisterCrime_Immediately(gPlayers[(u32)PlayerInFocus * 100] + 0x900, 9, &m_matrix.pos, this, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00209cd0);
#endif

#ifdef NON_MATCHING
void CPed::PedEvadeCB(CAnimBlendAssociation* assoc, CPed* ped) {
    if (assoc == NULL) {
        ped->ClearLookFlag();
        if (ped->m_nPedState == 0x30 || ped->m_nPedState == 0x1F) {
            ped->RestorePreviousState();
        }
        return;
    }

    if (assoc->m_nAnimId == 0x92) {
        ped->bUpdateAnimHeading = true;
        ped->ClearLookFlag();
        if (ped->m_nPedState == 0x30) {
            ped->m_nField6C4 = m_snTimeInMilliseconds + 1;
            ped->SetPedState(0x2D);
        }
        assoc->m_nFlags = (assoc->m_nFlags & ~ASSOC_FADEOUTWHENDONE) | ASSOC_DELETEFADEDOUT;
    } else {
        if ((assoc->m_nFlags & ASSOC_FADEOUTWHENDONE) == 0) {
            if (ped->m_nPedState == 0x41) {
                return;
            }
            assoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
            if (assoc->m_fBlendDelta >= 0.0f) {
                assoc->m_fBlendDelta = -4.0f;
            }
        }
        ped->ClearLookFlag();
        if (ped->m_nPedState == 0x30 || ped->m_nPedState == 0x1F) {
            ped->RestorePreviousState();
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020a260);
#endif

#ifdef NON_MATCHING
bool IsBlockAnim(CAnimBlendAssociation* assoc) __asm__("FUN_0020a398");
bool IsBlockAnim(CAnimBlendAssociation* assoc) {
    bool ret = false;
    if (assoc != NULL) {
        ret = (assoc->m_nFlags & ASSOC_BLOCK) != 0;
    }
    return ret;
}
#else
bool FUN_0020a398(u8* assoc) {
    bool ret = false;
    if (assoc != NULL) {
        u32 flags = *(u32*)(assoc + 8) & 0x800U;
        ret = flags != 0;
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
CAnimBlendAssociation* CPed::SetDie(f32 blend, f32 speed, s32 animId, s32 group) {
    if (m_attachedTo != NULL && m_attachedTo->m_nModelIndex == -0x3C4) {
        m_attachedTo = NULL;
    }
    if (m_attractor != NULL) {
        CPedAttractorManager_DeRegisterPed(GetPedAttractorManager(), this, m_attractor, 0);
    }

    if (this == static_cast<CPed*>(FindPlayerPed())) {
        if (!static_cast<CPed*>(FindPlayerPed())->m_bCanBeDamaged) {
            return NULL;
        }
        if (static_cast<CPed*>(FindPlayerPed())->m_nPedState != 0x44) {
            CVehicle* playerVeh = static_cast<CVehicle*>(FindPlayerVehicle(this));
            if (playerVeh != NULL && !playerVeh->m_bIsDrowning) {
                DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, m_audioEntityId, 0xCD);
            }
        }
        Say(0x67);
    }

    SetPedLookTargetEntity(this, 0);
    s32 state = m_nPedState;
    if (state == PED_DEAD || state == 0x39) {
        return NULL;
    }

    CAnimBlendAssociation* assoc = NULL;
    if (state == 0x2D || state == 0x2E) {
        blend *= 0.5f;
    }
    SetStoredState();
    ClearAll();
    m_fHealth = 0.0f;
    m_nPedFlags0 &= ~0x40ULL;

    if (m_nPedState == PED_DRIVING) {
        if (!IsPlayer() &&
            (m_pMyVehicle == NULL || m_pMyVehicle->m_vehType != 6)) {
            FlagToDestroyWhenNextProcessed();
        }
    } else if (IsPedInVehicle()) {
        CAnimBlendAssociation* vehicleAnim = GetVehicleAnim();
        if (vehicleAnim != NULL) {
            GetVehicleAnim()->m_fBlendDelta = -1000.0f;
        }
    } else if (m_nPedState == 0x3D || m_nPedState == 0x3B) {
        QuitEnteringCar();
    }

    if (m_bIsInWater) {
        group = 0;
        animId = 0x98;
    }

    if (animId == 0xAD) {
        bIsPedDieAnimPlaying = false;
    } else {
        if (m_nPedState == PED_FIGHT) {
            CPedHostInfo* hostInfo = GetPedHostInfo();
            s32 animGroupId = hostInfo->GetAnimGroupId();
            if (animGroupId == 0x5F || animGroupId == 5 || animGroupId == 0x62) {
                assoc = BlendAnimation(blend, m_pRwObject, 0x3F, 0x113);
            }
        }
        if (assoc == NULL) {
            assoc = BlendAnimation(blend, m_pRwObject, group, animId);
        }
        if (0.0f < speed) {
            assoc->m_fSpeed = speed;
        }
        assoc->m_nFlags &= ~ASSOC_FADEOUTWHENDONE;
        if ((assoc->m_nFlags & ASSOC_RUNNING) != 0) {
            CAnimBlendAssociation_SetFinishCallback(assoc, reinterpret_cast<void (*)(void*, void*)>(func_0020A7E8), this);
            bIsPedDieAnimPlaying = true;
        }
    }

    SetPedState(0x39);
    if (!FUN_0020a398(reinterpret_cast<u8*>(assoc))) {
        Say(0x66);
    }
    if (m_nLastPedState == 0x3D || m_nLastPedState == 0x3B) {
        QuitEnteringCar();
    }
    if (!IsPedInVehicle()) {
        FUN_001eff08(this);
    }
    m_nDeathTime = m_snTimeInMilliseconds;
    if (CGame_nastyGame == 0 && animId == 0x28 && assoc != NULL) {
        CAnimBlendAssociation_SetCurrentTime(assoc->m_pHierarchy->m_fTotalTime - 0.01f, assoc);
        assoc->m_nFlags |= ASSOC_RUNNING;
    }
    return assoc;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020a3b8);
#endif

#ifdef NON_MATCHING
void FinishedDieAnimCB(CAnimBlendAssociation* assoc, CPed* ped) __asm__("func_0020A7E8");
void FinishedDieAnimCB(CAnimBlendAssociation* assoc, CPed* ped) {
    (void)assoc;
    if (ped->bIsPedDieAnimPlaying) {
        ped->bIsPedDieAnimPlaying = false;
    }
}
#else
void func_0020A7E8(void* assoc, u8* ped) {
    if ((*(u64*)(ped + 0x1c8) & 0x20000000ULL) != 0) {
        *(u64*)(ped + 0x1c8) &= ~0x20000000ULL;
    }
}
#endif

#ifdef NON_MATCHING
void CPed::SetDead() {
    CVectorPad zero(0.0f, 0.0f, 0.0f);
    if (GetAnimAssociation(m_pRwObject, 0x98) == NULL) {
        if (this == reinterpret_cast<CPed*>(FindPlayerPed()) && IsPedInVehicle() != 0 && m_pMyVehicle->m_vehType == 4) {
            SetCamPositionForFixedMode(&TheCamera, TheCamera_m_matrix_pos_x, &zero);
            TakeControlNoEntity(&TheCamera, &m_pMyVehicle->m_matrix.pos, 1, 1);
        }
        m_nFlags &= ~0x200ULL;
    }
    m_fHealth = 0.0f;
    if (IsPedInVehicle() != 0) {
        m_nFlags |= 0x8000000000000ULL;
        RemovePedFromVehicle(this, 0x3a);
    } else if (m_pMyVehicle != NULL &&
               (m_objective == 0x12 || m_objective == 0x11)) {
        QuitEnteringCar();
    }
    SetPedState(PED_DEAD);
    CPed_SetVehicleAnim(this, NULL);
    m_pCollidingEntity = NULL;
    CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(
        GetWeaponInfoForType(GetWeapon()->m_eWeaponType));
    CPed_RemoveWeaponModel(this, weaponInfo->m_nModelId);
    CEventList_RegisterEvent(5, 1, this, 0, 0xfa);
    if (this != reinterpret_cast<CPed*>(FindPlayerPed())) {
        CPed_RemoveWeaponAnims(-1000.0f, this, 0);
        if ((m_nPedFlags & 0x20000000000000ULL) == 0) {
            if (!IsGangMember() ||
                Mul64(CGeneral::GetRandomNumber(), 0x65) <
                    (s32)D_006F3CB6[(m_nPedType - 7) * 0x1c]) {
                CPed_CreateDeadPedWeaponPickups(this);
            }
        }
        CPed_CreateDeadPedMoney(this);
    }
    m_nActiveWeaponSlot = 0;
    m_nPedFlags0 &= ~0x40ULL;
    m_nDeathTime = m_snTimeInMilliseconds;
    m_nFlags6F0 &= ~0x100000000ULL;
    m_nPedFlags2 &= ~0x3000ULL;
    m_nPedFlags &= ~0x400ULL;
    CEventList_RegisterEvent(6, 1, this, 0, 1000);
    Audio_SetMissionAudioObject(DMAudio, this);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020a818);
#endif

#ifdef NON_MATCHING
void CPed::SetChat(CEntity* chatWith, u32 time) {
    if (m_nPedState != PED_CHAT) {
        CPed_SetLastPedState(this, 0);
        FUN_00392e68(this);
    }
    SetPedState(PED_CHAT);
    ::SetMoveState(this, 1);
    m_lookTimer = 0;
    SetLookFlag(chatWith, 1, 1, 0);
    m_chatTimer = m_snTimeInMilliseconds + time;
    m_lookTimer = m_snTimeInMilliseconds + 3000;
}
#else
void FUN_0020aab0(u8* ped, u8* other, s32 time) {
    if (*(s32*)(ped + 0x8c4) != 0x14) {
        CPed_SetLastPedState(ped, 0);
        FUN_00392e68(ped);
    }
    SetPedState(ped, 0x14);
    SetMoveState(ped, 1);
    *(u32*)(ped + 0x6c8) = 0;
    CPed_SetLookFlag(ped, other, 1, 1, 0);
    *(u32*)(ped + 0x6cc) = m_snTimeInMilliseconds + time;
    *(u32*)(ped + 0x6c8) = m_snTimeInMilliseconds + 3000;
}
#endif

#ifdef NON_MATCHING
void CPed::Chat() {
    if (bIsLooking && FUN_00203e30(this) != 0) {
        ClearLookFlag();
    }
    CEntity* lookTarget = m_pLookTarget;
    if (lookTarget == NULL || !lookTarget->IsPed()) {
        ClearChat();
        return;
    }
    CPed* partner = static_cast<CPed*>(lookTarget);
    if (partner->m_nPedState != PED_CHAT) {
        ClearChat();
        m_chatTimer = m_snTimeInMilliseconds + 30000;
        if (partner->m_pedInObjective != NULL &&
            (partner->m_objective == 8 || partner->m_objective == 10)) {
            CPed_ReactToAttack(this);
        }
        return;
    }
    if ((m_nPedFlags0 & 0x800ULL) == 0) {
        if (static_cast<u16>(CGeneral::GetRandomNumber()) < 0x14 &&
            RpAnimBlendClumpGetFirstAssociation(m_pRwObject, 0x200) == 0) {
            BlendAnimation(4.0f, m_pRwObject, 0, 0x94);
        }
        if ((partner->m_nPedFlags0 & 0x800ULL) == 0 &&
            RpAnimBlendClumpGetFirstAssociation(m_pRwObject, 0x200) == 0) {
            CAnimBlendAssociation* assoc = BlendAnimation(4.0f, m_pRwObject, 0, 0xe);
            CAnimBlendAssociation_SetCurrentTime(RandFloat01() * 3.0f, assoc);
            m_nPedFlags0 |= 0x800ULL;
            Say(0x9c);
        }
    } else {
        if (static_cast<u16>(CGeneral::GetRandomNumber()) > 0x1ff) {
            Say(0x9c);
            goto check_timer;
        }
        CAnimBlendAssociation* assoc = GetAnimAssociation(m_pRwObject, 0xe);
        if (assoc != NULL) {
            assoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
            assoc->m_fBlendDelta = -4.0f;
        }
        m_nPedFlags0 &= ~0x800ULL;
    }
check_timer:
    u32 timer = m_chatTimer;
    if (timer != 0 && timer < m_snTimeInMilliseconds) {
        ClearChat();
        m_chatTimer = m_snTimeInMilliseconds + 30000;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020ab58);
#endif

#ifdef NON_MATCHING
void CPed::ClearChat() {
    CAnimBlendAssociation* assoc = GetAnimAssociation(m_pRwObject, 0xe);
    if (assoc != NULL) {
        assoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
        assoc->m_fBlendDelta = -8.0f;
    }
    m_nPedFlags0 &= ~0x800ULL;
    ClearLookFlag();
    RestorePreviousState();
    if (m_objective == 0x22) {
        m_nPedFlags |= 0x200000000000ULL;
        SetPedObjective(this, 0);
        SetWanderPath(static_cast<s8>(Mul64(CGeneral::GetRandomNumber(), 8)));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020ada8);
#endif

#ifdef NON_MATCHING
bool CPed::FacePhone() {
    CPhoneSlot* phones = reinterpret_cast<CPhoneSlot*>(D_0051F720);
    CPhoneSlot& phone = phones[m_nPhoneId];
    f32 curDeg = m_fRotationCur * 57.295776f;
    f32 angle = CVectorAtan2(m_matrix.pos.x - phone.m_vecPos.x,
                             phone.m_vecPos.y - m_matrix.pos.y);
    FUN_001f0cb0(angle, this, 1, 1, 0);
    f32 tgtDeg = FUN_003690e0(angle);
    m_fTargetMoveSpeedY = 0.0f;
    m_fTargetMoveSpeedX = 0.0f;
    if (curDeg + 180.0f < tgtDeg) {
        tgtDeg -= 360.0f;
    } else if (tgtDeg < curDeg - 180.0f) {
        tgtDeg += 360.0f;
    }
    bool done = fabsf(curDeg - tgtDeg) <= 0.75f;
    if (done) {
        ResetPedState();
        ClearLookFlag();
        m_nTimer548 = m_snTimeInMilliseconds + 10000;
    } else {
        m_fRotationCur = (curDeg - (curDeg - tgtDeg) * 0.2f) * 0.017453294f;
    }
    return done;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020ae78);
#endif

#ifdef NON_MATCHING
bool CPed::MakePhonecall() {
    if (m_nTimer548 < m_snTimeInMilliseconds) {
        ResetPedState();
        CPhoneSlot* phones = reinterpret_cast<CPhoneSlot*>(D_0051F720);
        phones[m_nPhoneId].m_nState = 0;
        m_nPhoneId = -1;
        return true;
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020afe0);
#endif

#ifdef NON_MATCHING
void FinishStartAnswerMobileCB(CAnimBlendAssociation* assoc, CPed* ped) __asm__("FUN_0020b048");
void FinishStartAnswerMobileCB(CAnimBlendAssociation* assoc, CPed* ped) {
    (void)assoc;
    if (ped->m_nPedState == CPed::PED_ANSWER_MOBILE) {
        ped->BlendAnimation(4.0f, ped->m_pRwObject, 0, 0xa1);
    }
}
#else
void FUN_0020b048(void* assoc, u8* ped) {
    if (*(s32*)(ped + 0x8c4) == 0x24) {
        reinterpret_cast<CPed*>(ped)->BlendAnimation(4.0f, *reinterpret_cast<void**>(ped + 0x50), 0, 0xa1);
    }
}
#endif

#ifdef NON_MATCHING
void FinishClearAnswerMobileCB(CAnimBlendAssociation* assoc, CPed* ped) {
    if (ped->m_nStoredWeapon == 0x30) {
        ped->m_lookTimer = 0;
    } else {
        CPed_RemoveWeaponModel(ped, 0x14a);
        CPed_SetCurrentWeapon(ped, ped->m_nStoredWeapon);
        ped->m_nStoredWeapon = 0x30;
        ped->m_lookTimer = 0;
    }
}
#else
void FUN_0020b088(void* assoc, u8* ped) {
    if (*(s32*)(ped + 0x68c) == 0x30) {
        *(u32*)(ped + 0x6c8) = 0;
    } else {
        CPed_RemoveWeaponModel(ped, 0x14a);
        CPed_SetCurrentWeapon(ped, *(s32*)(ped + 0x68c));
        *(s32*)(ped + 0x68c) = 0x30;
        *(u32*)(ped + 0x6c8) = 0;
    }
}
#endif

#ifdef NON_MATCHING
void CPed::SetAnswerMobile() {
    if (m_nPedState != PED_ANSWER_MOBILE && m_nPedState != PED_DIE && m_nPedState != PED_DEAD) {
        ::SetPedState(this, PED_ANSWER_MOBILE);
        CPed_RemoveWeaponAnims(-4.0f, this, m_Weapons[m_nActiveWeaponSlot].m_eWeaponType);
        CAnimBlendAssociation* assoc = BlendAnimation(4.0f, m_pRwObject, 0, 0x9f);
        CAnimBlendAssociation_SetFinishCallback(assoc, reinterpret_cast<void (*)(void*, void*)>(FUN_0020b048), this);
        m_lookTimer = 0x7fffffff;
        if (m_nStoredWeapon == 0x30) {
            m_nStoredWeapon = m_Weapons[m_nActiveWeaponSlot].m_eWeaponType;
        }
        CPed_RemoveWeaponModel(this, -1);
    }
}
#else
void FUN_0020b0e0(u8* ped) {
    s32 state = *(s32*)(ped + 0x8c4);
    if (state != 0x24 && state != 0x39 && state != 0x3a) {
        SetPedState(ped, 0x24);
        CPed_RemoveWeaponAnims(-4.0f, ped, *(s32*)(*(s8*)(ped + 0x789) * 0x1c + ped + 0x578));
        CAnimBlendAssociation* assoc = reinterpret_cast<CPed*>(ped)->BlendAnimation(4.0f, *reinterpret_cast<void**>(ped + 0x50), 0, 0x9f);
        CAnimBlendAssociation_SetFinishCallback(assoc, (void (*)(void*, void*))FUN_0020b048, ped);
        *(s32*)(ped + 0x6c8) = 0x7fffffff;
        if (*(s32*)(ped + 0x68c) == 0x30) {
            *(s32*)(ped + 0x68c) = *(s32*)(*(s8*)(ped + 0x789) * 0x1c + ped + 0x578);
        }
        CPed_RemoveWeaponModel(ped, -1);
    }
}
#endif

#ifdef NON_MATCHING
void CPed::ClearAnswerMobile() {
    if (m_nLastPedState == PED_ANSWER_MOBILE) {
        CPed_SetLastPedState(this, 0);
    }
    if (GetAnimAssociation(m_pRwObject, 0xa1) == NULL) {
        FUN_0020b088(NULL, reinterpret_cast<u8*>(this));
    } else {
        CAnimBlendAssociation* assoc = BlendAnimation(8.0f, m_pRwObject, 0, 0xa0);
        CAnimBlendAssociation_SetFinishCallback(assoc, reinterpret_cast<void (*)(void*, void*)>(FUN_0020b088), this);
    }
    if (m_nPedState == PED_ANSWER_MOBILE) {
        SetPedState(PED_IDLE);
        RestorePreviousState();
        CPed_SetVehicleAnim(this, NULL);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020b1c0);
#endif

#ifdef NON_MATCHING
void CPed::AnswerMobile() {
    if (!IsPedInControl()) {
        return;
    }
    CAnimBlendAssociation* phoneInAssoc = GetAnimAssociation(m_pRwObject, 0x9f);
    CAnimBlendAssociation* phoneOutAssoc = GetAnimAssociation(m_pRwObject, 0xa0);
    CAnimBlendAssociation* phoneTalkAssoc = GetAnimAssociation(m_pRwObject, 0xa1);
    if (phoneInAssoc == NULL) {
        if (phoneTalkAssoc == NULL && phoneOutAssoc == NULL) {
            BlendAnimation(4.0f, m_pRwObject, 0, 0xa1);
        } else if (phoneOutAssoc != NULL) {
            if (0.5f <= phoneOutAssoc->m_fCurrentTime &&
                phoneOutAssoc->m_fCurrentTime - phoneOutAssoc->m_fTimeStep < 0.5f) {
                CPed_RemoveWeaponModel(this, 0x14a);
                CPed_SetCurrentWeapon(this, m_nStoredWeapon);
                m_nStoredWeapon = 0x30;
            }
        }
    } else if (0.35f <= phoneInAssoc->m_fCurrentTime && m_pWeaponModel == NULL) {
        AddWeaponModel(0x14a);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020b280);
#endif

#ifdef NON_MATCHING
void TeleportPed(CPed* ped, const CVectorPad& pos) {
    CWorld_Remove(ped, 2);
    ped->SetPosn(pos.x, pos.y, pos.z);
    ped->m_nPedStateTimer = 0;
    ped->m_nPedFlags0 |= 1ULL;
    ped->m_actionY = 0.0f;
    ped->m_pDamageEntity = NULL;
    ped->m_actionX = 0.0f;
    CWorld_Add(ped);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020b3d8);
#endif

#ifdef NON_MATCHING
void CPed::SetSeekCar(CVehicle* car, s16 doorNode) {
    if (m_nPedState != 0x18 && CanSetPedState() && m_nPedState != PED_DRIVING) {
        CPedHostInfo* hostInfo = GetPedHostInfo();
        s32 animGroupId = hostInfo->GetAnimGroupId();
        CPedAnimGroupInfo* animGroups = *reinterpret_cast<CPedAnimGroupInfo**>(gModelInfo + 8);
        if (((animGroups[animGroupId].m_nFlags >> 34) & 1) == 0) {
            SetStoredState();
            CPed_SetTaskTargetEntity(this, car);
            SetCarInObjective(this, car);
            SetMyVehicle(NULL);
            m_vehDoor = doorNode;
            SetPedMoveSpeedRatio(0.5f, this);
            SetPedState(0x18);
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020b460);
#endif

#ifdef NON_MATCHING
void CPed::SeekCar() {
    CVectorPad targetPos(0.0f, 0.0f, 0.0f);
    targetPos.pad = 0.0f;
    CVehicle* veh = m_carInObjective;
    if (veh == NULL) {
        RestorePreviousState();
        return;
    }
    CVectorPad pedPos = m_matrix.pos;
    if (m_objective == 0x11) {
        if (m_snTimeInMilliseconds < m_carJackTimer) {
            SetMoveState(PEDMOVE_STILL);
            return;
        }
        if (veh->m_nModelIndex == 0xed) {
            FUN_00305408(this, veh, &targetPos);
        } else if (veh->m_vehType == 3) {
            if (veh->m_nEntityStatus != 7 || FUN_00306e18(this, veh, &targetPos) == 0) {
                RestorePreviousObjective();
                RestorePreviousState();
                return;
            }
        } else {
            if (FUN_00305978(this, veh, &targetPos) == 0) {
                if (veh->GetNumPassengers() == veh->m_nMaxPassengers) {
                    RestorePreviousObjective();
                    RestorePreviousState();
                } else {
                    SetMoveState(PEDMOVE_STILL);
                }
                bVehEnterDoorIsBlocked = true;
                return;
            }
            bVehEnterDoorIsBlocked = false;
        }
    } else {
        if (GetVehicleSubType(veh) == 6 || GetVehicleSubType(veh) == 8 ||
            GetVehicleSubType(veh) == 9 || GetVehicleSubType(veh) == 2) {
            FUN_00305408(this, veh, &targetPos);
        } else if (m_vehDoor == 0 || m_objective == 0x12) {
            FUN_00305408(this, veh, &targetPos);
            (void)IsPlayer();
        } else {
            if (HasRoomForPedToEnterVehicle(this, veh) != 0) {
                CPed_GetPositionToOpenCarDoor(&targetPos, veh, static_cast<s16>(m_vehDoor), this);
            } else if (m_nPedType == 6) {
                CPed_GetPositionToOpenCarDoor(&targetPos, veh, 8, this);
            } else {
                SetMoveState(PEDMOVE_STILL);
            }
        }
    }
    if (targetPos.x == 0.0f && targetPos.y == 0.0f) {
        if ((IsPlayer() != 0 || CharCreatedBy == 2) &&
            veh->m_pDriver == NULL && CAutomobile_CanPedOpenLocks(veh, this) != 0) {
            targetPos = veh->m_matrix.pos;
            if (bCollidedWithMyVehicle) {
                FUN_00212fd0(reinterpret_cast<u8*>(this), reinterpret_cast<u8*>(veh));
                return;
            }
        } else {
            RestorePreviousState();
            if (IsPlayer() != 0) {
                ClearObjective();
            } else if (CharCreatedBy == 1) {
                m_carJackTimer = m_snTimeInMilliseconds + 30000;
            }
            SetMoveState(PEDMOVE_STILL);
            if (IsPlayer() != 0) {
                CCamera_ClearPlayerWeaponMode(&TheCamera);
            }
            CCarCtrl_RemoveFromInterestingVehicleList(veh);
            return;
        }
    }
    s32 blocked = (TheCamera_m_WideScreenOn == 0) ? 0 : FindClearDoorPosition(targetPos, veh);
    SetPedSeekPos(this, &targetPos);
    CVectorPad seekPos;
    CPed_GetSeekPosition(&seekPos, this);
    f32 dx = seekPos.x - pedPos.x;
    f32 dy = seekPos.y - pedPos.y;
    f32 dz = seekPos.z - pedPos.z;
    f32 distSq = dx * dx + dy * dy + dz * dz;
    if (bIsRunning ||
        (veh->m_pDriver != NULL && 4.0f < distSq &&
         (0.01f < fabsf(veh->m_vecFrictionMoveSpeed.x) || 0.01f < fabsf(veh->m_vecFrictionMoveSpeed.y)))) {
        SetMoveState(PEDMOVE_RUN);
    } else if (distSq < 4.0f) {
        SetMoveState(PEDMOVE_WALK);
    }
    if (distSq < 1.0f) {
        CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[veh->m_nModelIndex];
        f32 r = modelInfo->GetColModel()->m_boundBox.m_vecMax.x;
        if (distSq < r + r) {
            bCanPedEnterSeekedCar = true;
        }
    } else {
        bCanPedEnterSeekedCar = false;
    }
    u8 doorBit;
    switch (m_vehDoor) {
        case 8: doorBit = 4; break;
        case 9: doorBit = 8; break;
        case 10:
        case 0x14: doorBit = 1; break;
        case 0xb: doorBit = 2; break;
        default: doorBit = 0; break;
    }
    if ((veh->m_nGettingInDoorFlags & doorBit) == 0) {
        bVehEnterDoorIsBlocked = false;
    } else {
        bVehEnterDoorIsBlocked = true;
    }
    if (!Seek() || blocked != 0 ||
        m_matrix.pos.z + 1.6f <= targetPos.z ||
        targetPos.z <= m_matrix.pos.z - 0.7f) {
        return;
    }
    m_fRotationCur = m_fRotationDest;
    if (bVehEnterDoorIsBlocked) {
        SetMoveState(PEDMOVE_STILL);
        return;
    }
    veh->m_bFlag11 = false;
    if (m_objective == 0x1f) {
        FUN_002108b0(reinterpret_cast<u8*>(this), 1000);
        return;
    }
    if (m_objective == 0x22) {
        FUN_00210d00(reinterpret_cast<u8*>(this));
        return;
    }
    if (static_cast<u32>(veh->m_nMaxPassengers) + 1 <= static_cast<u32>(veh->m_nNumGettingIn) ||
        !veh->CanPedEnterCar()) {
        RestorePreviousState();
        return;
    }
    switch (veh->m_nEntityStatus) {
        case 0:
        case 2:
        case 3:
        case 0xd: {
            if (veh->m_vehType == 6 || veh->m_vehType == 8) {
                if (m_leader == NULL || m_leader != veh->m_pDriver) {
                    s16 d = static_cast<s16>(m_vehDoor);
                    if (((d == 10 || d == 8 || d == 0x14) && veh->m_pDriver != NULL) ||
                        ((d == 0xb || d == 9) && veh->GetPassenger(0) != NULL)) {
                        FUN_00300368(this, veh);
                        return;
                    }
                }
            } else {
                bool jack = false;
                if (veh->m_bIsBus) {
                    jack = true;
                } else if (m_leader == NULL || m_leader != veh->m_pDriver) {
                    s16 d = static_cast<s16>(m_vehDoor);
                    if (d == 10 && veh->m_pDriver != NULL) {
                        jack = true;
                    } else if (d == 8 &&
                               (veh->GetPassenger(0) != NULL ||
                                ((reinterpret_cast<tHandlingData*>(veh->m_pHandlingData)->m_nModelFlags & 0x4000) != 0 &&
                                 veh->m_pDriver != NULL))) {
                        jack = true;
                    } else if (d == 0xb && veh->GetPassenger(1) != NULL) {
                        jack = true;
                    } else if (d == 9 && veh->GetPassenger(2) != NULL) {
                        jack = true;
                    }
                }
                if (m_vehDoor == 8 && m_objective == 0x12 && veh->GetPassenger(0) == NULL) {
                    CPed* drv = veh->m_pDriver;
                    if (drv != NULL && (drv->m_nPedFlags2 & 0x10000000000ULL) != 0) {
                        drv->SetPedState(0x33);
                        jack = true;
                        veh->SetDriver(NULL);
                        veh->SetPassenger(0, drv);
                    }
                }
                if (jack) {
                    FUN_00300368(this, veh);
                    if (m_objective == 0x12) {
                        CPed* drv = veh->m_pDriver;
                        if (drv != NULL && m_vehDoor != 10) {
                            drv->bFleeAfterExitingCar = true;
                        }
                    }
                    return;
                }
            }
            break;
        }
        case 4: {
            s32 vt = veh->m_vehType;
            bool chk = false;
            if (vt == 6 || vt == 8 || vt == 2) {
                s16 d = static_cast<s16>(m_vehDoor);
                chk = (d == 0xb || d == 9);
            } else {
                chk = (m_vehDoor == 8);
            }
            if (chk && veh->GetPassenger(0) != NULL) {
                if (!veh->GetPassenger(0)->bDontDragMeOutCar &&
                    !veh->GetPassenger(0)->bStayInCarOnJack) {
                    FUN_00300368(this, veh);
                    return;
                }
                if (IsPlayer() == 0) {
                    return;
                }
            }
            break;
        }
        case 5:
            ResetPedState();
            return;
        default:
            return;
    }
    SetEnterCar(this, veh, static_cast<s16>(m_vehDoor), 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020b558);
#endif

#ifdef NON_MATCHING
bool CPed::CheckForExplosions(CVector2D& area) {
    CVectorPad pos = m_matrix.pos;
    s32 eventIdx = 0;
    if (CEventList_FindClosestEvent(EVENT_EXPLOSION, &pos, &eventIdx) == 0) {
        pos = m_matrix.pos;
        if (CEventList_FindClosestEvent(EVENT_FIRE, &pos, &eventIdx) != 0) {
            CEvent* event = &gaEvent[eventIdx];
            area.x = event->posn.x;
            area.y = event->posn.y;
            FUN_00279670(eventIdx);
            bGonnaInvestigateEvent = false;
            return true;
        }
        bGonnaInvestigateEvent = false;
        return false;
    } else {
        CEvent* event = &gaEvent[eventIdx];
        area.x = event->posn.x;
        area.y = event->posn.y;
        CEntity* actualEntity = NULL;
        if (event->entityType == EVENT_ENTITY_VEHICLE) {
            actualEntity = static_cast<CEntity*>(FUN_00288298(event->entityRef));
        } else if (event->entityType == EVENT_ENTITY_PED) {
            actualEntity = static_cast<CEntity*>(FUN_00288248(event->entityRef));
        } else if (event->entityType == EVENT_ENTITY_OBJECT) {
            actualEntity = static_cast<CEntity*>(FUN_002882e8(event->entityRef));
        }
        if (actualEntity == NULL) {
            bGonnaInvestigateEvent = false;
        } else {
            m_pThreatEntity = actualEntity;
            m_pThreatEntity->RegisterReference(&m_pThreatEntity);
            bGonnaInvestigateEvent = true;
        }
        FUN_00279670(eventIdx);
        return true;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020bfa0);
#endif

#ifdef NON_MATCHING
CPed* CPed::CheckForGunShots() {
    CVectorPad pos = m_matrix.pos;
    s32 eventIdx = 0;
    if (CEventList_FindClosestEvent(EVENT_GUNSHOT, &pos, &eventIdx) != 0) {
        CEvent* event = &gaEvent[eventIdx];
        if (event->entityType == EVENT_ENTITY_PED) {
            bGonnaInvestigateEvent = false;
            return static_cast<CPed*>(FUN_00288248(event->entityRef));
        }
    }
    bGonnaInvestigateEvent = false;
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020c198);
#endif

#ifdef NON_MATCHING
CPed* CPed::CheckForDeadPeds() {
    CVectorPad pos = m_matrix.pos;
    s32 eventIdx = 0;
    if (CEventList_FindClosestEvent(EVENT_DEAD_PED, &pos, &eventIdx) != 0) {
        CEvent* event = &gaEvent[eventIdx];
        if (event->entityType == EVENT_ENTITY_PED) {
            bGonnaInvestigateEvent = true;
            return static_cast<CPed*>(FUN_00288248(event->entityRef));
        }
    }
    bGonnaInvestigateEvent = false;
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020c258);
#endif

#ifdef NON_MATCHING
s32 CPed::IsPlayer() {
    return m_nPedType == PEDTYPE_PLAYER1;
}
#else
bool FUN_0020c310(u8* ped) {
    return *(s32*)(ped + 0x550) == 0;
}
#endif

#ifdef NON_MATCHING
bool CPed::IsGangMember() const {
    return m_nPedType >= PEDTYPE_GANG1 && m_nPedType <= PEDTYPE_GANG9;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020c320);
#endif

#ifdef NON_MATCHING
bool IsPedPointerValid(CPed* pPed) {
    if (!FUN_0020c3c8(reinterpret_cast<u8*>(pPed))) {
        return false;
    }
    if (pPed->IsInVehicle() != 0 && pPed->m_pMyVehicle != NULL) {
        return FUN_003c4fe8(pPed->m_pMyVehicle) != 0;
    }
    return pPed->m_pEntryInfoList != NULL ||
           pPed == reinterpret_cast<CPed*>(FindPlayerPed());
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020c348);
#endif

#ifdef NON_MATCHING
bool IsPedPointerInPool(CPed* ped) {
    if (ped == NULL) {
        return false;
    }
    return static_cast<u32>(CPool_GetPedIndex(ms_pPedPool, ped) >> 8) < 0x47;
}
#else
bool FUN_0020c3c8(u8* ped) {
    if (ped == NULL) {
        return false;
    }
    return (u32)(CPool_GetPedIndex(ms_pPedPool, ped) >> 8) < 0x47;
}
#endif

#ifdef NON_MATCHING
bool CPed::IsPointerValid() {
    if ((u32)(CPool_GetPedIndex(ms_pPedPool, this) >> 8) < 0x46) {
        return m_pEntryInfoList != NULL ||
               this == reinterpret_cast<CPed*>(FindPlayerPed());
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020c400);
#endif

#ifdef NON_MATCHING
void CPed::SetPedPositionInCar() {
    if (bChangedSeat) {
        if (GetVehicleSubType(m_pMyVehicle) == 6 || GetVehicleSubType(m_pMyVehicle) == 8 ||
            GetVehicleSubType(m_pMyVehicle) == 9 || GetVehicleSubType(m_pMyVehicle) == 2) {
            s32 animId = GetBikeEntryAnimId(m_pMyVehicle, 1);
            if (GetAnimAssociation(m_pRwObject, animId) != NULL) {
                FUN_002fe7e0(this, 0);
                return;
            }
            animId = GetBikeEntryAnimId(m_pMyVehicle, 0);
            if (GetAnimAssociation(m_pRwObject, animId) != NULL ||
                GetAnimAssociation(m_pRwObject, 0xC4) != NULL) {
                FUN_002fe7e0(this, 0);
                return;
            }
            bChangedSeat = false;
        } else {
            if (GetAnimAssociation(m_pRwObject, 0x47) != NULL ||
                GetAnimAssociation(m_pRwObject, 0x48) != NULL ||
                GetAnimAssociation(m_pRwObject, 0x49) != NULL ||
                GetAnimAssociation(m_pRwObject, 0x5D) != NULL ||
                GetAnimAssociation(m_pRwObject, 0x4A) != NULL ||
                GetAnimAssociation(m_pRwObject, 0x5F) != NULL ||
                GetAnimAssociation(m_pRwObject, 0x60) != NULL ||
                GetAnimAssociation(m_pRwObject, 0xB0) != NULL ||
                GetAnimAssociation(m_pRwObject, 0xB4) != NULL ||
                GetAnimAssociation(m_pRwObject, 0xAF) != NULL ||
                GetAnimAssociation(m_pRwObject, 0xB3) != NULL ||
                GetAnimAssociation(m_pRwObject, 0xB8) != NULL ||
                GetAnimAssociation(m_pRwObject, 0xB9) != NULL ||
                GetAnimAssociation(m_pRwObject, 0x4D) != NULL) {
                FUN_002fe7e0(this, 0);
                bChangedSeat = false;
                return;
            }
        }
    }

    CVehicle* veh = m_pMyVehicle;
    CVehicleModelInfo* vehModel = reinterpret_cast<CVehicleModelInfo*>(
        CModelInfo::GetModelInfo(veh->m_nModelIndex));
    CMatrixAttached newMat(veh->m_matrix);
    CMatrixAttached tempMat;
    CVectorPad seatPos;
    const s32 CAR_POS_BACKSEAT = 5;

    if (veh->m_pDriver == this) {
        seatPos = vehModel->GetFrontSeatPosn();
        AdjustPedPositionInCar(seatPos);
        if (veh->m_vehType != 1 && veh->m_vehType != 6 && veh->m_vehType != 2) {
            seatPos.x = -seatPos.x;
        }
        if (veh->m_bIsBus) {
            seatPos.y += 1.0f;
        }
    } else if (veh->GetPassenger(0) == this) {
        if (veh->m_vehType == 6 || veh->m_vehType == 9) {
            seatPos = vehModel->m_positions[CAR_POS_BACKSEAT];
        } else {
            seatPos = vehModel->GetFrontSeatPosn();
        }
    } else if (veh->GetPassenger(1) == this) {
        seatPos = vehModel->m_positions[CAR_POS_BACKSEAT];
        seatPos.x = -seatPos.x;
    } else if (veh->GetPassenger(2) == this) {
        seatPos = vehModel->m_positions[CAR_POS_BACKSEAT];
    } else {
        seatPos = vehModel->GetFrontSeatPosn();
    }

    if (veh->m_vehType == 6 || veh->m_vehType == 8) {
        CBike* bike = static_cast<CBike*>(veh);
        bike->CalculateLeanMatrix();
        newMat = bike->m_sLeanMatrix.m_matrix;
    }

    if (veh->m_vehType == 2) {
        CBoat* boat = static_cast<CBoat*>(veh);
        CMatrixAttached frameMat(reinterpret_cast<CMatrix*>(
            reinterpret_cast<u8*>(boat->m_aBoatNodes[1]) + 0x10));
        CMatrixAttached result = newMat.Multiply(frameMat);
        newMat = result;
    }

    newMat.GetPosition() += Multiply3x3(newMat, seatPos);
    tempMat.SetUnity();

    if ((veh->m_nModelIndex == 0xC5 || veh->m_nModelIndex == 0x10B) &&
        (m_nPedFlags2 & 1ULL) != 0) {
        newMat.pos.z += 0.2f;
    }
    if (veh->m_nModelIndex == 0xB0 && (m_nPedFlags2 & 1ULL) != 0) {
        if (this == veh->GetPassenger(1) || this == veh->GetPassenger(2)) {
            newMat.pos.z += 0.12f;
        }
    }

    bool hasCustomRotation = false;
    if (veh->m_bIsVan) {
        CMatrixAttached result;
        if (this == veh->GetPassenger(1)) {
            m_fRotationCur = veh->GetForward().Heading() - HALF_PI;
            tempMat.SetRotateZ(-HALF_PI);
            tempMat.Translate(0.0f, 0.6f, 0.0f);
            result = newMat.Multiply(tempMat);
            newMat = result;
            hasCustomRotation = true;
        } else if (this == veh->GetPassenger(2)) {
            m_fRotationCur = veh->GetForward().Heading() + HALF_PI;
            tempMat.SetRotateZ(HALF_PI);
            result = newMat.Multiply(tempMat);
            newMat = result;
            hasCustomRotation = true;
        }
    }
    if (!hasCustomRotation) {
        m_fRotationCur = veh->GetForward().Heading();
    }

    m_matrix = newMat;
    UpdateRW();
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020c468);
#endif

#ifdef NON_MATCHING
void CPed::LookForSexyPeds() {
    if (!IsPedInControl() && m_nPedState != PED_DRIVING) {
        return;
    }
    if (m_lookTimer >= m_snTimeInMilliseconds || m_nPedType != PEDTYPE_CIVMALE) {
        return;
    }
    for (s32 i = 0; i < m_nNumNearPeds; i++) {
        CPed* nearPed = m_apNearPeds[i];
        if (CPed_IsFacingEntity(1.0471976f, this, nearPed) == 0) {
            continue;
        }
        f32 dx = m_matrix.pos.x - nearPed->m_matrix.pos.x;
        f32 dy = m_matrix.pos.y - nearPed->m_matrix.pos.y;
        f32 dz = m_matrix.pos.z - nearPed->m_matrix.pos.z;
        if (dx * dx + dy * dy + dz * dz >= 10.0f) {
            continue;
        }
        if (nearPed->m_pedStats->m_sexiness <= m_pedStats->m_sexiness) {
            continue;
        }
        if (nearPed->m_nPedType != PEDTYPE_CIVFEMALE) {
            continue;
        }
        CPed_SetLookFlag(this, nearPed, 0, 0, 0);
        m_lookTimer = m_snTimeInMilliseconds + 4000;
        Say(0x99);
        return;
    }
    m_lookTimer = m_snTimeInMilliseconds + 10000;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020d7f0);
#endif

#ifdef NON_MATCHING
void CPed::LookForSexyCars() {
    if ((!IsPedInControl() && m_nPedState != PED_DRIVING) ||
        m_lookTimer >= CTimer::GetTimeInMilliseconds()) {
        return;
    }

    CVectorPad pos = m_matrix.pos;
    s16 numVehicles;
    CEntity* vehicles[8];
    CWorld_FindObjectsInRange(10.0f, &pos, 1, &numVehicles, 6, vehicles, 0, 1, 0);

    s32 bestIndex = 0;
    u32 bestValue = 0;
    for (s32 i = 0; i < numVehicles; i++) {
        if (vehicles[i] != m_pMyVehicle) {
            CVehicle* vehicle = static_cast<CVehicle*>(vehicles[i]);
            u32 value = static_cast<tHandlingData*>(vehicle->m_pHandlingData)->m_nMonetaryValue;
            if (bestValue < value) {
                bestValue = value;
                bestIndex = i;
            }
        }
    }
    if (numVehicles > 0 && bestValue > 40000) {
        CPed_SetLookFlag(this, vehicles[bestIndex], 0, 0, 0);
    }
    m_lookTimer = CTimer::GetTimeInMilliseconds() + 10000;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020d9b8);
#endif

#ifdef NON_MATCHING
bool CPed::LookForInterestingNodes() {
    if (((m_nRandomSeed + CTimer::GetFrameCounter()) & 7) != 0 ||
        CTimer::GetTimeInMilliseconds() <= m_chatTimer) {
        return false;
    }

    u8 randVal = static_cast<u8>(CGeneral::GetRandomNumber() & 0xFF);
    s32 minY = CWorld::GetSectorIndexY(m_matrix.pos.y - 15.0f);
    s32 maxY = CWorld::GetSectorIndexY(m_matrix.pos.y + 15.0f);
    s32 minX = CWorld::GetSectorIndexX(m_matrix.pos.x - 15.0f);
    s32 maxX = CWorld::GetSectorIndexX(m_matrix.pos.x + 15.0f);
    if (minY > 49) minY = 49;
    if (maxY > 49) maxY = 49;
    if (minX > 49) minX = 49;
    if (maxX > 49) maxX = 49;
    if (minY < 0) minY = 0;
    if (maxY < 0) maxY = 0;
    if (minX < 0) minX = 0;
    if (maxX < 0) maxX = 0;

    bool found = false;
    CEntity* bestEntity = NULL;
    C2dEffect* bestEffect = NULL;

    for (s32 curY = minY; curY <= maxY && !found; curY++) {
        for (s32 curX = minX; curX <= maxX && !found; curX++) {
            CSector* sector = CWorld::GetSector(curX, curY);
            CPtrListDoubleLink* lists[4] = {
                &sector->m_vehicles,
                &sector->m_objects,
                &sector->m_buildings,
                &sector->m_buildingsOverlap,
            };
            for (s32 listIndex = 0; listIndex < 4 && !found; listIndex++) {
                CPtrNodeDoubleLink* node = lists[listIndex]->m_pNode;
                while (node != NULL && !found) {
                    CEntity* entity = static_cast<CEntity*>(node->pItem);
                    // In the sector list node layout, the next link is at +0x08.
                    node = node->pPrev;
                    CBaseModelInfo* modelInfo = CModelInfo::GetModelInfo(entity->m_nModelIndex);
                    u8 numEffects = modelInfo->m_num2dEffects;
                    for (u8 e = 0; e < numEffects; e++) {
                        C2dEffect* effect = modelInfo->Get2dEffect(e);
                        if (effect->type == EFFECT_ATTRACTOR &&
                            effect->attractor.probability >= randVal) {
                            CVectorPad effectPos = entity->m_matrix * effect->pos;
                            if ((effectPos - m_matrix.pos).MagnitudeSqr() < 64.0f) {
                                found = true;
                                bestEntity = entity;
                                bestEffect = effect;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    if (!found) {
        return false;
    }

    CVectorPad effectFrontLocal = bestEntity->m_matrix * bestEffect->attractor.dir;
    f32 angle = CVectorAtan2(-(effectFrontLocal.x - bestEntity->m_matrix.pos.x),
                             effectFrontLocal.y - bestEntity->m_matrix.pos.y);
    if (m_nRandomSeed < (CGeneral::GetRandomNumber() & 0xFF)) {
        CVectorPad effectPos = bestEntity->m_matrix * bestEffect->pos;
        u8 attractorType = static_cast<u8>(bestEffect->attractor.type);
        if (attractorType == 1) {
            s32 duration = Mul64(CGeneral::GetRandomNumber(),
                                        static_cast<u32>(bestEffect->attractor.probability) * 10 + 500);
            FUN_001d6e00(1.0f, angle, this, 0x16, &effectPos,
                         static_cast<u16>(duration + 8000));
            return true;
        }
        if (attractorType == 0) {
            FUN_001d6e00(0.1f, angle, this, 0x14, &effectPos, 15000);
            return true;
        }
        return false;
    }

    m_chatTimer = CTimer::GetTimeInMilliseconds() + 2000;
    FUN_001f0cb0(angle, this, 1, 0, 0);
    CPed_SetLookTimer(this, 1000);
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020db30);
INCLUDE_ASM("asm/nonmatchings/ped3", func_0020E820);
#endif

#ifdef NON_MATCHING
void RemoveAnimBlockAssociations(void* clump, const char* name) {
    if (gAnimManager == NULL) {
        CAnimManager_Alloc();
    }
    CAnimBlock* animBlock = static_cast<CAnimBlock*>(GetAnimationBlock(gAnimManager, name));
    CAnimBlendAssociation* assoc = static_cast<CAnimBlendAssociation*>(AnimPlugin_GetAnimDataFirstWord(clump));
    while (assoc != NULL) {
        if (gAnimManager == NULL) {
            CAnimManager_Alloc();
        }
        const char* hierarchyBegin =
            reinterpret_cast<const char*>(gAnimManager->m_pData->m_pAnimations);
        const char* hierarchy = reinterpret_cast<const char*>(assoc->m_pHierarchy);
        s32 index = static_cast<s32>((hierarchy - hierarchyBegin) / 0x28);
        if (index >= animBlock->m_firstIndex &&
            index < animBlock->m_firstIndex + animBlock->m_numAnims) {
            assoc->m_fBlendDelta = -1000.0f;
        }
        assoc = assoc->m_pNext;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020e828);
#endif

#ifdef NON_MATCHING
void PlayRandomAnimationsFromAnimBlock(CPed* ped, s32 animGroup, s32 firstAnim, s32 numAnims) {
    if (!ped->IsPedInControl()) {
        return;
    }
    if (gAnimManager == NULL) {
        CAnimManager_Alloc();
    }
    CAnimManager* animManager = gAnimManager;
    if (animManager == NULL) {
        CAnimManager_Alloc();
        animManager = gAnimManager;
    }
    CAnimBlock* animBlock = static_cast<CAnimBlock*>(
        GetAnimationBlock(animManager, GetAnimGroupName(animManager, animGroup)));
    CAnimBlendAssociation* assoc =
        static_cast<CAnimBlendAssociation*>(AnimPlugin_GetAnimDataFirstWord(ped->m_pRwObject));
    while (assoc != NULL) {
        if (gAnimManager == NULL) {
            CAnimManager_Alloc();
        }
        const char* hierarchyBegin =
            reinterpret_cast<const char*>(gAnimManager->m_pData->m_pAnimations);
        const char* hierarchy = reinterpret_cast<const char*>(assoc->m_pHierarchy);
        s32 index = static_cast<s32>((hierarchy - hierarchyBegin) / 0x28);
        if (index >= animBlock->m_firstIndex &&
            index < animBlock->m_firstIndex + animBlock->m_numAnims) {
            break;
        }
        assoc = assoc->m_pNext;
    }
    if (ped->m_nWaitTimer < CTimer::GetTimeInMilliseconds() && assoc != NULL) {
        assoc->m_nFlags &= ~ASSOC_REPEAT;
    }
    if (assoc != NULL && 0.0f <= assoc->m_fBlendDelta) {
        return;
    }

    s32 animId;
    do {
        animId = firstAnim + Mul64(CGeneral::GetRandomNumber(), numAnims);
    } while (assoc != NULL && assoc->m_nAnimId == animId);

    CAnimBlendAssociation* newAssoc =
        ped->BlendAnimation(3.0f, ped->m_pRwObject, animGroup, animId);
    CAnimBlendAssociation_SetFinishCallback(newAssoc, reinterpret_cast<void (*)(void*, void*)>(FUN_002106e0), ped);
    if ((newAssoc->m_nFlags & ASSOC_REPEAT) == 0) {
        ped->m_nWaitTimer = CTimer::GetTimeInMilliseconds() + 8000;
    } else {
        ped->m_nWaitTimer = CTimer::GetTimeInMilliseconds() +
            Mul64(CGeneral::GetRandomNumber(), 5000) + 3000;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020e930);
#endif

#ifdef NON_MATCHING
void CPed::ClearWaitState() {
    switch (m_nWaitState) {
        case 0x13:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19: {
            if (m_nWaitTimer < CTimer::GetTimeInMilliseconds()) {
                m_nWaitState = 0;
                return;
            }
            s32 animId = 0;
            switch (m_nWaitState) {
                case 0x13: animId = 0x0e; break;
                case 0x15: animId = 0xa2; break;
                case 0x17: animId = 0xa3; break;
                case 0x18: animId = 0xa4; break;
                case 0x19: animId = 0xa6; break;
                default: break;
            }
            if (animId != 0) {
                CAnimBlendAssociation* assoc = GetAnimAssociation(m_pRwObject, animId);
                if (assoc != NULL) {
                    assoc->m_fBlendDelta = -8.0f;
                }
            }
            if (m_attractor != NULL) {
                CPedAttractorManager_DeRegisterPed(GetPedAttractorManager(), this, m_attractor, 0);
            }
            m_nWaitState = 0;
            break;
        }
        case 0x1d:
            if (GetAnimAssociation(m_pRwObject, 0x1c) != NULL) {
                SetGetUp();
            }
            m_nWaitState = 0;
            break;
        case 0x1e: {
            CAnimBlendAssociation* assoc = GetAnimAssociation(m_pRwObject, 0x37);
            if (assoc != NULL) {
                assoc->m_fBlendDelta = -8.0f;
            }
            m_nWaitState = 0;
            break;
        }
        case 0x1f:
            RemoveAnimBlockAssociations(m_pRwObject, D_004ABD28);
            m_nWaitState = 0;
            break;
        case 0x21: {
            CAnimBlendAssociation* assoc = GetAnimAssociation(m_pRwObject, 0x9c);
            if (assoc != NULL) {
                assoc->m_fBlendDelta = -8.0f;
            }
            m_nWaitState = 0;
            break;
        }
        default:
            m_nWaitState = 0;
            break;
    }
}

void CPed::SetWaitState(s32 waitState, s32* timePtr, s32 flag, s32 force) {
    typedef void (*AnimCallback)(void*, void*);

    if (!IsPedInControl()) {
        return;
    }
    if (m_bIsInWater) {
        waitState = 0;
    }
    if (m_nPedState == PED_FIGHT && force == 0) {
        return;
    }
    if (waitState != m_nWaitState) {
        FUN_002106e0(NULL, reinterpret_cast<u8*>(this));
    }

    s32 animId = 0xAD;
    CAnimBlendAssociation* assoc = NULL;
    switch (waitState) {
        case 1: // WAITSTATE_TRAFFIC_LIGHTS
            m_nWaitTimer = CTimer::GetTimeInMilliseconds() + 500;
            SetMoveState(PEDMOVE_STILL);
            break;
        case 2: // WAITSTATE_CROSS_ROAD
            m_nWaitTimer = CTimer::GetTimeInMilliseconds() + 1000;
            BlendAnimation(4.0f, m_pRwObject, 0, 0x0B);
            break;
        case 3: // WAITSTATE_CROSS_ROAD_LOOK
            BlendAnimation(8.0f, m_pRwObject, 0, 0x95);
            if (timePtr == NULL) {
                m_nWaitTimer = CTimer::GetTimeInMilliseconds()
                    + Mul64(GetRandomNumber(), 3000) + 2000;
            } else {
                m_nWaitTimer = CTimer::GetTimeInMilliseconds() + *timePtr;
            }
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 0x1F:
            break;
        case 8: // WAITSTATE_DOUBLEBACK
            m_headingRate = 0.0f;
            m_nWaitTimer = CTimer::GetTimeInMilliseconds() + 0xDAC;
            BlendAnimation(4.0f, m_pRwObject, 0, 0x0B);
            break;
        case 9: // WAITSTATE_HITWALL
            m_headingRate = 2.0f;
            m_nWaitTimer = CTimer::GetTimeInMilliseconds() + 5000;
            assoc = BlendAnimation(1.0f, m_pRwObject, 0, 0x29);
            assoc->m_nFlags |= ASSOC_DELETEFADEDOUT | ASSOC_FADEOUTWHENDONE;
            FUN_0018ecd0(assoc, reinterpret_cast<AnimCallback>(FUN_002106e0), this);
            if (m_objective == 0x11 && CharCreatedBy == RANDOM_CHAR && m_nPedState == 0x18) {
                ClearObjective();
                RestorePreviousState();
                m_carJackTimer = CTimer::GetTimeInMilliseconds() + 30000;
            }
            break;
        case 0xA: // WAITSTATE_TURN180
            m_headingRate = 0.0f;
            m_nWaitTimer = CTimer::GetTimeInMilliseconds() + 5000;
            assoc = BlendAnimation(4.0f, m_pRwObject, 0, 0x96);
            CAnimBlendAssociation_SetFinishCallback(assoc, reinterpret_cast<AnimCallback>(FUN_002106e0), this);
            break;
        case 0xB: // WAITSTATE_SURPRISE
            m_headingRate = 0.0f;
            m_nWaitTimer = CTimer::GetTimeInMilliseconds() + 2000;
            assoc = BlendAnimation(4.0f, m_pRwObject, 0, 0x29);
            CAnimBlendAssociation_SetFinishCallback(assoc, reinterpret_cast<AnimCallback>(FUN_002106e0), this);
            break;
        case 0xC: // WAITSTATE_STUCK
            SetMoveState(PEDMOVE_STILL);
            SetMoveAnim(0);
            m_headingRate = 0.0f;
            m_nWaitTimer = CTimer::GetTimeInMilliseconds() + 5000;
            if (m_nPedState != PED_FIGHT) {
                BlendAnimation(4.0f, m_pRwObject, 0, 0x0C);
            }
            if (m_objective == 0x11 && CharCreatedBy == RANDOM_CHAR && m_nPedState == 0x18) {
                ClearObjective();
                RestorePreviousState();
                m_carJackTimer = CTimer::GetTimeInMilliseconds() + 30000;
            }
            break;
        case 0xD: // WAITSTATE_LOOK_ABOUT
            SetMoveState(PEDMOVE_STILL);
            SetMoveAnim(0);
            m_headingRate = 0.0f;
            m_nWaitTimer = CTimer::GetTimeInMilliseconds() + 5000;
            BlendAnimation(4.0f, m_pRwObject, 0, 0x0B);
            break;
        case 0xE: // WAITSTATE_PLAYANIM_COWER
            animId = 0x99;
            // fallthrough
        case 0x10: // WAITSTATE_PLAYANIM_HANDSUP
            if (animId == 0xAD) {
                animId = 0x0F;
            }
            // fallthrough
        case 0x13: // WAITSTATE_PLAYANIM_HANDSCOWER
            if (animId == 0xAD) {
                animId = 0x0E;
            }
            m_nWaitTimer = CTimer::GetTimeInMilliseconds() + (timePtr != NULL ? *timePtr : 3000);
            assoc = BlendAnimation(4.0f, m_pRwObject, 0, animId);
            assoc->m_nFlags = (assoc->m_nFlags & ~ASSOC_FADEOUTWHENDONE)
                | (ASSOC_DELETEFADEDOUT | ASSOC_PARTIAL);
            FUN_0018ecd0(assoc, reinterpret_cast<AnimCallback>(FUN_002106e0), this);
            break;
        case 0xF: // WAITSTATE_PLAYANIM_DUCK
            animId = 0x9D;
            // fallthrough
        case 0x11: // WAITSTATE_PLAYANIM_TAXI
            if (animId == 0xAD) {
                animId = 0x9C;
            }
            // fallthrough
        case 0x12: // WAITSTATE_PLAYANIM_CHAT
            if (animId == 0xAD) {
                animId = 0x9D;
            }
            m_headingRate = 0.0f;
            m_nWaitTimer = CTimer::GetTimeInMilliseconds() + (timePtr != NULL ? *timePtr : 3000);
            assoc = BlendAnimation(4.0f, m_pRwObject, 0, animId);
            FUN_0018ecd0(assoc, reinterpret_cast<AnimCallback>(FUN_002106e0), this);
            break;
        case 0x14: // WAITSTATE_FINISH_FLEE
            SetMoveState(PEDMOVE_STILL);
            SetMoveAnim(0);
            m_headingRate = 0.0f;
            m_nWaitTimer = CTimer::GetTimeInMilliseconds() + 0x9C4;
            BlendAnimation(4.0f, m_pRwObject, 0, 0x0C);
            break;
        case 0x15: // WAITSTATE_SIT_DOWN
            assoc = BlendAnimation(4.0f, m_pRwObject, 0, 0xA2);
            CAnimBlendAssociation_SetFinishCallback(assoc, reinterpret_cast<AnimCallback>(FUN_002106e0), this);
            m_nWaitTimer = CTimer::GetTimeInMilliseconds() + 100000;
            break;
        case 0x17: // WAITSTATE_SIT_UP
            assoc = BlendAnimation(4.0f, m_pRwObject, 0, 0xA3);
            CAnimBlendAssociation_SetFinishCallback(assoc, reinterpret_cast<AnimCallback>(FUN_002106e0), this);
            m_nWaitTimer = CTimer::GetTimeInMilliseconds() + 100000;
            break;
        case 0x18: // WAITSTATE_SIT_IDLE
            assoc = BlendAnimation(128.0f, m_pRwObject, 0, 0xA4);
            if (timePtr != NULL) {
                m_nWaitTimer = CTimer::GetTimeInMilliseconds() + *timePtr;
            } else {
                f32 r = RandFloat01() * 5000.0f + 25000.0f;
                m_nWaitTimer = FloatToInt((f32)CTimer::GetTimeInMilliseconds() + r);
            }
            break;
        case 0x19: // WAITSTATE_USE_ATM
            assoc = BlendAnimation(4.0f, m_pRwObject, 0, 0xA6);
            CAnimBlendAssociation_SetFinishCallback(assoc, reinterpret_cast<AnimCallback>(FUN_002106e0), this);
            if (timePtr != NULL) {
                m_nWaitTimer = CTimer::GetTimeInMilliseconds() + *timePtr;
            } else {
                m_nWaitTimer = CTimer::GetTimeInMilliseconds() + 100000;
            }
            break;
        case 0x1C: // WAITSTATE_SUN_BATHE_IDLE
            m_headingRate = 0.0f;
            assoc = BlendAnimation(4.0f, m_pRwObject, 0x19, 0xDB);
            FUN_0018ecd0(assoc, reinterpret_cast<AnimCallback>(FUN_00210630), this);
            {
                f32 r = RandFloat01() * 50000.0f + 50000.0f;
                m_nWaitTimer = FloatToInt((f32)CTimer::GetTimeInMilliseconds() + r);
            }
            break;
        case 0x1D: // WAITSTATE_FAST_FALL
            SetFall(-1, 0x1C, 1);
            break;
        case 0x1E: // WAITSTATE_BOMBER
            assoc = BlendAnimation(4.0f, m_pRwObject, 0, 0x37);
            m_nWaitTimer = CTimer::GetTimeInMilliseconds() + *timePtr;
            break;
        case 0x20: { // WAITSTATE_GROUND_ATTACK
            CWeaponInfo* weaponInfo = static_cast<CWeaponInfo*>(
                GetWeaponInfoForType(GetWeapon()->m_eWeaponType));
            if (weaponInfo == NULL) {
                break;
            }
            s32 waitAnimId = WeaponInfoHasFlag(weaponInfo, 0x2000) != 0 ? 0xD7
                : (WeaponInfoHasFlag(weaponInfo, 0x80000) != 0 ? 0xDA : 0);
            if (waitAnimId == 0) {
                break;
            }
            s32 groundAnimId = WeaponInfoHasFlag(weaponInfo, 0x2000) != 0 ? 0xD7
                : (WeaponInfoHasFlag(weaponInfo, 0x80000) != 0 ? 0xDA : 0);
            assoc = GetAnimAssociation(m_pRwObject, groundAnimId);
            if (assoc == NULL) {
                m_nWaitTimer = CTimer::GetTimeInMilliseconds() + 5000;
                s32 blendAnimId = WeaponInfoHasFlag(weaponInfo, 0x2000) != 0 ? 0xD7
                    : (WeaponInfoHasFlag(weaponInfo, 0x80000) != 0 ? 0xDA : 0);
                assoc = BlendAnimation(8.0f, m_pRwObject, weaponInfo->m_AnimToPlay, blendAnimId);
                FUN_0018ecd0(assoc, reinterpret_cast<AnimCallback>(FUN_002106e0), this);
            }
            break;
        }
        case 0x21: // WAITSTATE_PLAYANIM_HANDSUP_SIMPLE
            assoc = BlendAnimation(4.0f, m_pRwObject, 0, 0x9C);
            assoc->m_nFlags = (assoc->m_nFlags & ~ASSOC_FADEOUTWHENDONE)
                | ASSOC_DELETEFADEDOUT;
            FUN_0018ecd0(assoc, reinterpret_cast<AnimCallback>(FUN_002106e0), this);
            m_nWaitTimer = CTimer::GetTimeInMilliseconds() + *timePtr;
            break;
        default:
            ClearWaitState();
            CPed_RestoreHeadingRate(reinterpret_cast<u8*>(this));
            return;
    }
    m_nWaitState = waitState;
    if (flag != 0 && assoc != NULL) {
        assoc->m_nFlags |= ASSOC_REPEAT;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020eb78);
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020ed50);
#endif

#ifdef NON_MATCHING
void CPed::Wait() {
    s32 state = m_nPedState;
    if (state == PED_DIE || state == PED_DEAD || state == PED_FIGHT) {
        ClearWaitState();
        RestoreHeadingRate();
        return;
    }

    s32 animId = 0xAD;
    switch (m_nWaitState) {
        case 1: // WAITSTATE_TRAFFIC_LIGHTS
            if (m_nWaitTimer < CTimer::GetTimeInMilliseconds() && CTrafficLights_LightForPeds(this) == 0) {
                ClearWaitState();
                SetMoveState(PEDMOVE_WALK);
            }
            break;

        case 2: // WAITSTATE_CROSS_ROAD
            if (m_nWaitTimer < CTimer::GetTimeInMilliseconds()) {
                if ((~CGeneral::GetRandomNumber() & 1) == 0 || m_nWaitTimer == 0) {
                    ClearWaitState();
                } else {
                    SetWaitState(3, NULL, 0, 0);
                }
                CAnimBlendAssociation* assoc = GetAnimAssociation(m_pRwObject, 0xB);
                if (assoc != NULL) {
                    assoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
                    assoc->m_fBlendDelta = -8.0f;
                }
            }
            break;

        case 3: // WAITSTATE_CROSS_ROAD_LOOK
            if (m_nWaitTimer < CTimer::GetTimeInMilliseconds()) {
                ClearWaitState();
                CAnimBlendAssociation* assoc = GetAnimAssociation(m_pRwObject, 0x95);
                if (assoc != NULL) {
                    assoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
                    assoc->m_fBlendDelta = -8.0f;
                }
            }
            break;

        case 8: { // WAITSTATE_DOUBLEBACK
            u32 waitTimer = m_nWaitTimer;
            u32 now = CTimer::GetTimeInMilliseconds();
            if (waitTimer < now) {
                ClearWaitState();
                SetMoveState(PEDMOVE_WALK);
            } else if (waitTimer - now < 0x9C4 && waitTimer - now >= 0x7D1) {
                m_nWaitTimer = waitTimer - 500;
                BlendAnimation(4.0f, m_pRwObject, 0, 0x94);
            }
            break;
        }

        case 9: // WAITSTATE_HITWALL
            if (m_nWaitTimer < CTimer::GetTimeInMilliseconds()) {
                ClearWaitState();
            } else if (CTimer::GetTimeInMilliseconds() < m_collidingThingTimer) {
                m_collidingThingTimer = CTimer::GetTimeInMilliseconds() + 0x9C4;
            }
            break;

        case 10: // WAITSTATE_TURN180
            if (m_nWaitTimer < CTimer::GetTimeInMilliseconds()) {
                ClearWaitState();
                m_fRotationCur += PI;
                if (m_nPedState == 0x1E) {
                    FUN_001d7830(this);
                }
            }
            if (CTimer::GetTimeInMilliseconds() < m_collidingThingTimer) {
                m_collidingThingTimer = CTimer::GetTimeInMilliseconds() + 0x9C4;
            }
            break;

        case 0xB: // WAITSTATE_SURPRISE
            if (m_nWaitTimer < CTimer::GetTimeInMilliseconds()) {
                if (GetAnimAssociation(m_pRwObject, 0x29) == NULL) {
                    ClearWaitState();
                } else {
                    CAnimBlendAssociation* assoc = BlendAnimation(4.0f, m_pRwObject, 0, 0x94);
                    CAnimBlendAssociation_SetFinishCallback(assoc, reinterpret_cast<void (*)(void*, void*)>(FUN_002106e0), this);
                    m_nWaitTimer = CTimer::GetTimeInMilliseconds() + 5000;
                }
            }
            break;

        case 0xC: // WAITSTATE_STUCK
            if (m_nWaitTimer < CTimer::GetTimeInMilliseconds()) {
                if (CharCreatedBy == 1) {
                    ResetPathNodes();
                }
                CAnimBlendAssociation* assoc = GetAnimAssociation(m_pRwObject, 0xC);
                if (assoc == NULL) {
                    assoc = GetAnimAssociation(m_pRwObject, 0x96);
                }
                if (assoc == NULL) {
                    assoc = GetAnimAssociation(m_pRwObject, 0x94);
                }
                if (assoc == NULL) {
                    assoc = GetAnimAssociation(m_pRwObject, 0x95);
                }
                if (assoc != NULL) {
                    u32 flags = assoc->m_nFlags;
                    assoc->m_nFlags = flags | ASSOC_DELETEFADEDOUT;
                    if ((flags & ASSOC_PARTIAL) == 0) {
                        BlendAnimation(4.0f, m_pRwObject, m_animGroup, 6);
                    } else {
                        assoc->m_fBlendDelta = -8.0f;
                    }
                    if (assoc->m_nAnimId == 0x96) {
                        m_fRotationCur = CGeneral::LimitRadianAngle(m_fRotationCur + PI);
                        ClearWaitState();
                        SetMoveState(PEDMOVE_WALK);
                        SetStoredMoveState(PEDMOVE_NONE);
                        m_nPanicCounter = 0;
                        return;
                    }
                }
                s32 selectedAnim = 2;
                u64 random = GetRandomNumber() & 3;
                if (random == 0) {
                    selectedAnim = 0x95;
                } else if (random == 1) {
                    selectedAnim = 0xC;
                } else if (random == 2) {
                    selectedAnim = 0x94;
                } else if (random == 3) {
                    selectedAnim = 0x96;
                }
                CAnimBlendAssociation* newAssoc =
                    BlendAnimation(4.0f, m_pRwObject, 0, selectedAnim);
                if (selectedAnim == 0x96) {
                    CAnimBlendAssociation_SetFinishCallback(newAssoc, reinterpret_cast<void (*)(void*, void*)>(FUN_002106e0), this);
                }
                m_nWaitTimer = CTimer::GetTimeInMilliseconds()
                    + Mul64(GetRandomNumber(), 0xDAC) + 0x5DC;
            }
            break;

        case 0xD: // WAITSTATE_LOOK_ABOUT
            if (m_nWaitTimer < CTimer::GetTimeInMilliseconds()) {
                ClearWaitState();
                CAnimBlendAssociation* assoc = GetAnimAssociation(m_pRwObject, 0xB);
                if (assoc != NULL) {
                    assoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
                    assoc->m_fBlendDelta = -8.0f;
                }
            }
            break;

        case 0xF: // WAITSTATE_PLAYANIM_DUCK
            animId = 0x9D;
            // fallthrough
        case 0xE: // WAITSTATE_PLAYANIM_COWER
            if (animId == 0xAD) {
                animId = 0x99;
            }
            // fallthrough
        case 0x10: // WAITSTATE_PLAYANIM_HANDSUP
            if (animId == 0xAD) {
                animId = 0xF;
            }
            // fallthrough
        case 0x13: // WAITSTATE_PLAYANIM_HANDSCOWER
            if (animId == 0xAD) {
                animId = 0xE;
            }
            if (m_nWaitTimer < CTimer::GetTimeInMilliseconds()) {
                CAnimBlendAssociation* assoc = GetAnimAssociation(m_pRwObject, animId);
                if (assoc != NULL) {
                    assoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
                    assoc->m_fBlendDelta = -4.0f;
                }
                if (m_attractor != NULL && m_objective == 0x36) {
                    FUN_00400120(GetPedAttractorManager(), this, m_attractor);
                    m_nPedFlags |= 0x200000000000ULL;
                }
                ClearWaitState();
            } else if (m_nWaitState == 0x10 && m_pedInObjective != NULL &&
                       (m_objective == 0xC || m_objective == 8)) {
                if (m_pLookTarget != NULL) {
                    m_pLookTarget->CleanUpOldReference(&m_pLookTarget);
                }
                m_pLookTarget = m_pedInObjective;
                if (m_pLookTarget != NULL) {
                    m_pLookTarget->RegisterReference(&m_pLookTarget);
                }
                CPed_Look(this);
            }
            break;

        case 0x11: // WAITSTATE_PLAYANIM_TAXI
            animId = 0x9C;
            // fallthrough
        case 0x12: { // WAITSTATE_PLAYANIM_CHAT
            if (animId == 0xAD) {
                animId = 0x9D;
            }
            CAnimBlendAssociation* assoc = GetAnimAssociation(m_pRwObject, animId);
            CPed* partner = static_cast<CPed*>(m_pLookTarget);
            if (partner != NULL &&
                (partner->IsPed() ? partner->m_pPointGunAt != NULL : true) &&
                m_nPedState != PED_FLEE_ENTITY && m_nPedState != 0x10 &&
                CTimer::GetTimeInMilliseconds() <= m_nWaitTimer && assoc != NULL) {
                CPed_Look(this);
                break;
            }
            ClearWaitState();
            partner = static_cast<CPed*>(m_pLookTarget);
            m_nWaitTimer = 0;
            if (partner != NULL && partner->IsPed() &&
                m_nPedState != PED_FLEE_ENTITY && m_nPedState != 0x10) {
                if ((m_nPedFlags & 0x20000000000ULL) == 0) {
                    s32 fear = m_pedStats->m_fear;
                    if (100 - partner->m_pedStats->m_temper < fear) {
                        ::SetPedObjectiveWithTarget(this, 10);
                        if (m_nPedState == PED_FLEE_ENTITY || m_nPedState == PED_FLEE_POS) {
                            m_nPedFlags0 |= 0x40000000ULL;
                            ClearNextPathNode(this);
                        }
                        SetMoveState(PEDMOVE_RUN);
                        Say(0x8E);
                    } else if (CWeapon_IsTypeMelee(&m_Weapons[m_nActiveWeaponSlot], fear, partner) == 0) {
                        if ((((s32)partner->m_nField79C
                              >> ((m_nPedType - 7U) & 0x1F)) ^ 1U) & 1) {
                            ::SetPedObjectiveWithTarget(this, 8);
                            CPed_SetObjectiveTimer(this, 20000);
                        } else {
                            SetPedObjective(this, 0);
                            SetWanderPath(static_cast<s8>(Mul64(GetRandomNumber(), 8)));
                        }
                    } else if ((m_pedStats->m_nPedStatsFlags & 0x80) == 0) {
                        SetPedObjective(this, 0);
                        SetWanderPath(static_cast<s8>(Mul64(GetRandomNumber(), 8)));
                        break;
                    } else {
                        ::SetPedObjectiveWithTarget(this, 10, m_pLookTarget);
                        if (m_nPedState == PED_FLEE_ENTITY || m_nPedState == PED_FLEE_POS) {
                            m_nPedFlags0 |= 0x40000000ULL;
                            ClearNextPathNode(this);
                        }
                        if (m_nMoveState != PEDMOVE_RUN) {
                            SetMoveState(PEDMOVE_RUN);
                        }
                        if (m_nPedType != 6) {
                            ProcessObjective();
                            SetMoveState(PEDMOVE_WALK);
                        }
                    }
                } else if ((m_nPedFlags0 & 0x200000000000ULL) != 0) {
                    CPed_ClearDuck(this, 0);
                    CPed_SetDuck(this, 10000, 1);
                }
            }
            CAnimBlendAssociation* fadeAssoc = GetAnimAssociation(m_pRwObject, animId);
            if (fadeAssoc != NULL) {
                fadeAssoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
                fadeAssoc->m_fBlendDelta = -4.0f;
            }
            break;
        }

        case 0x14: { // WAITSTATE_FINISH_FLEE
            CAnimBlendAssociation* assoc = GetAnimAssociation(m_pRwObject, 0xC);
            if (assoc == NULL) {
                ClearWaitState();
            } else if (m_nWaitTimer < CTimer::GetTimeInMilliseconds()) {
                assoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
                BlendAnimation(4.0f, m_pRwObject, m_animGroup, 6);
                s32 waitTime = 2000;
                ClearWaitState();
                SetWaitState(3, &waitTime, 0, 0);
            }
            break;
        }

        case 0x15: // WAITSTATE_SIT_DOWN
            if (m_nWaitTimer < CTimer::GetTimeInMilliseconds()) {
                ClearWaitState();
                SetWaitState(0x18, NULL, 0, 0);
            }
            break;

        case 0x17: // WAITSTATE_SIT_UP
            if (m_nWaitTimer < CTimer::GetTimeInMilliseconds()) {
                if (m_attractor != NULL) {
                    FUN_00400120(GetPedAttractorManager(), this, m_attractor);
                }
                ClearWaitState();
                if ((m_nPedFlags & 0x80000ULL) != 0 && m_pThreatEx != NULL) {
                    SetFlee(m_pThreatEx, 10000);
                    m_pThreatEx = NULL;
                    m_nPedFlags &= ~0x80000ULL;
                    Say(0x77);
                }
            }
            break;

        case 0x18: // WAITSTATE_SIT_IDLE
            if ((m_nPedFlags & 0x8000ULL) != 0) {
                m_fRotationCur += PI;
                m_fRotationCur = CGeneral::LimitRadianAngle(m_fRotationCur);
                m_fRotationDest = m_fRotationCur;
                m_nPedFlags &= ~0x8000ULL;
            }
            if (m_nWaitTimer < CTimer::GetTimeInMilliseconds()) {
                ClearWaitState();
                SetWaitState(0x17, NULL, 0, 0);
            } else {
                s32 threat = static_cast<s32>(ScanForThreats());
                if ((GetFleeFrom(this) != NULL &&
                     static_cast<CEntity*>(GetFleeFrom(this))->IsVehicle()) ||
                    threat == 0x800000 || threat == 0x100000 || threat == 0x2000000) {
                    ClearNextPathNode(this);
                    m_pThreatEx = static_cast<CEntity*>(GetThreatEntity(this));
                    m_nPedFlags |= 0x80000ULL;
                    ClearWaitState();
                    SetWaitState(0x17, NULL, 0, 0);
                }
            }
            break;

        case 0x19: // WAITSTATE_USE_ATM
            if (m_nWaitTimer < CTimer::GetTimeInMilliseconds()) {
                if (m_attractor != NULL) {
                    FUN_00400120(GetPedAttractorManager(), this, m_attractor);
                }
                ClearWaitState();
            }
            break;

        case 0x1C: // WAITSTATE_SUN_BATHE_IDLE
            if (m_nWaitTimer < CTimer::GetTimeInMilliseconds() &&
                (m_nPedFlags & 0x800000000ULL) != 0) {
                ClearNextPathNode(this);
                m_nPedFlags |= 0x100000ULL;
                SetGetUp();
                ClearWaitState();
            } else if (Rain > 0.1f) {
                ClearNextPathNode(this);
                m_nPedFlags |= 0x100000ULL;
                SetGetUp();
                ClearWaitState();
            } else if (ms_nGameClockHours >= 0x13 && RandFloat01() < 0.005f) {
                ClearNextPathNode(this);
                m_nPedFlags |= 0x100000ULL;
                SetGetUp();
                ClearWaitState();
            } else {
                s32 threat = static_cast<s32>(ScanForThreats());
                if (threat == 0x800000 || threat == 0x100000 || threat == 0x2000000) {
                    ClearNextPathNode(this);
                    m_pThreatEx = static_cast<CEntity*>(GetThreatEntity(this));
                    m_nPedFlags |= 0x80000ULL;
                    SetGetUp();
                    ClearWaitState();
                }
                CPed* player = static_cast<CPed*>(FindPlayerPed());
                if (player != NULL && player->m_pMyVehicle != NULL &&
                    player->IsInVehicle() != 0) {
                    CVehicle* veh = player->m_pMyVehicle;
                    f32 vx = veh->m_vecFrictionMoveSpeed.x * 50.0f;
                    f32 vy = veh->m_vecFrictionMoveSpeed.y * 50.0f;
                    f32 vz = veh->m_vecFrictionMoveSpeed.z * 50.0f;
                    f32 t = ((m_matrix.pos.x - veh->m_matrix.pos.x) * vx +
                             (m_matrix.pos.y - veh->m_matrix.pos.y) * vy +
                             (m_matrix.pos.z - veh->m_matrix.pos.z) * vz) /
                            (vx * vx + vy * vy + vz * vz);
                    if (0.0f < t && t < 8.0f) {
                        f32 dx = m_matrix.pos.x - (veh->m_matrix.pos.x + t * vx);
                        f32 dy = m_matrix.pos.y - (veh->m_matrix.pos.y + t * vy);
                        f32 dz = m_matrix.pos.z - (veh->m_matrix.pos.z + t * vz);
                        if (sqrtf(dx * dx + dy * dy + dz * dz) < 5.0f) {
                            ClearNextPathNode(this);
                            m_pThreatEx = player;
                            m_nPedFlags |= 0x80000ULL;
                            SetGetUp();
                            ClearWaitState();
                        }
                    }
                }
            }
            break;

        case 0x1E: // WAITSTATE_BOMBER
            if (m_nWaitTimer < CTimer::GetTimeInMilliseconds()) {
                ClearWaitState();
            }
            break;

        case 0x1F: // WAITSTATE_GROUND_ATTACK
            PlayRandomAnimationsFromAnimBlock(this, 0x1C, 0xE4, 7);
            break;

        case 0x21: // WAITSTATE_PLAYANIM_HANDSUP_SIMPLE
            if (m_nWaitTimer < CTimer::GetTimeInMilliseconds()) {
                ClearWaitState();
            }
            break;

        default:
            break;
    }
    if (m_nWaitState == 0) {
        RestoreHeadingRate();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_0020f638);
#endif

#ifdef NON_MATCHING
void CPed::DeleteSunbatheIdleAnimCB(CAnimBlendAssociation* assoc, void* arg) {
    CPed* ped = static_cast<CPed*>(arg);
    if (ped->m_nWaitTimer < CTimer::GetTimeInMilliseconds()) {
        ped->m_nWaitTimer = 0;
    } else if (!ped->bGotUpOfMyOwnAccord && !ped->bFleeWhenStanding &&
               ped->m_pThreatEx == NULL) {
        ClearNextPathNode(ped);
        ped->bFleeWhenStanding = true;
        ped->m_pThreatEx = static_cast<CEntity*>(FindPlayerPed());
        ped->SetGetUp();
        ped->ClearWaitState();
        ped->m_nWaitTimer = 0;
    } else {
        ped->m_nWaitTimer = 0;
    }
    ped->RestoreHeadingRate();
    ped->Wait();
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00210630);
#endif

#ifdef NON_MATCHING
void FinishWaitStateCB(CAnimBlendAssociation* assoc, CPed* ped) {
    (void)assoc;
    ped->m_nWaitTimer = 0;
    ped->RestoreHeadingRate();
    ped->Wait();
    FlushCache(0);
}
#else
void FUN_002106e0(void* assoc, u8* ped) {
    *(u32*)(ped + 0x8d0) = 0;
    CPed_RestoreHeadingRate(ped);
    FUN_0020f638(ped);
    FlushCache(0);
}
#endif

#ifdef NON_MATCHING
void CPed::RestoreHeadingRate() {
    f32 heading = m_pedStats->m_fHeadingChangeRate;
    if (!IsPlayer()) {
        heading *= 5.0f;
    }
    m_headingRate = heading;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00210720);
INCLUDE_ASM("asm/nonmatchings/ped3", func_00210770);
#endif

#ifdef NON_MATCHING
void CPed::FlagToDestroyWhenNextProcessed() {
    bRemoveFromWorld = true;
    if (IsPedInVehicle() != 0 && m_pMyVehicle != NULL) {
        CVehicle* veh = m_pMyVehicle;
        if (veh->m_pDriver == this) {
            if (m_nPedState == PED_DRIVING) {
                SetPedState(PED_IDLE);
                veh = m_pMyVehicle;
            }
            veh->SetDriver(NULL);
            if (IsPlayer() != 0) {
                CVehicle* playerVeh = m_pMyVehicle;
                if (playerVeh->m_nEntityStatus != STATUS_WRECKED) {
                    playerVeh->m_nEntityStatus = STATUS_ABANDONED;
                }
            }
        } else {
            veh->RemovePassenger(this);
        }
        if (m_objective == 0x11 || m_objective == 0x12) {
            QuitEnteringCar();
        }
        SetInVehicle(0);
        SetMyVehicle(NULL);
        if (CharCreatedBy == MISSION_CHAR) {
            SetPedState(PED_DEAD);
        } else {
            SetPedState(PED_NONE);
        }
        SetVehicleAnim(NULL);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00210780);
#endif

#ifdef NON_MATCHING
void CPed::SetSolicit(s32 time) {
    if (m_nPedState == PED_SOLICIT || !IsPedInControl()) {
        return;
    }
    CVehicle* car = m_carInObjective;
    if (car == NULL || CharCreatedBy == MISSION_CHAR || car->m_nNumGettingIn != 0 ||
        CTimer::GetTimeInMilliseconds() >= m_objectiveTimer) {
        return;
    }
    f32 heading;
    if (m_vehDoor == CAR_DOOR_LF) {
        heading = car->GetForward().Heading() - HALF_PI;
    } else {
        heading = car->GetForward().Heading() + HALF_PI;
    }
    m_fRotationDest = heading;
    if (fabsf(m_fRotationDest - m_fRotationCur) < HALF_PI) {
        m_chatTimer = CTimer::GetTimeInMilliseconds() + time;
        if (!car->m_bIsVan && !car->m_bIsBus) {
            SetVehicleAnim(BlendAnimation(4.0f, m_pRwObject, 0, 0x7D));
        }
        SetPedState(PED_SOLICIT);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_002108b0);
#endif

#ifdef NON_MATCHING
void CPed::Solicit() {
    CVectorPad doorPos;
    CVehicle* car = m_carInObjective;
    if (m_chatTimer < CTimer::GetTimeInMilliseconds() || car == NULL) {
        if (car == NULL) {
            RestorePreviousState();
            RestorePreviousObjective();
            SetObjectiveTimer(10000);
        } else if (reinterpret_cast<CPlayerInfo*>(gPlayers)[PlayerInFocus].m_nMoney < 0x65) {
            SetCarInObjective(NULL);
        } else {
            SetVehicleAnim(NULL);
            SetLeader(car->m_pDriver);
            Say(0x93);
        }
        return;
    }
    GetPositionToOpenCarDoor(&doorPos, car, m_vehDoor, this, 0.0f);
    Say(0x93);
    if (static_cast<CVehicle*>(FindPlayerVehicle(this)) == car) {
        static_cast<CPed*>(FindPlayerPed())->Say(0x93);
    }
    SetMoveState(PEDMOVE_STILL);
    m_fRotationDest = CGeneral_GetAngleBetweenPoints(doorPos.x, doorPos.y, m_matrix.pos.x, m_matrix.pos.y) * 0.017453294f;
    f32 dx = m_matrix.pos.x - doorPos.x;
    f32 dy = m_matrix.pos.y - doorPos.y;
    f32 dz = m_matrix.pos.z - doorPos.z;
    if (m_fRotationDest > TWO_PI) {
        m_fRotationDest -= TWO_PI;
    } else if (m_fRotationDest < 0.0f) {
        m_fRotationDest += TWO_PI;
    }
    if (dx * dx + dy * dy + dz * dz > 1.0f) {
        CAnimBlendAssociation* assoc = GetAnimAssociation(m_pRwObject, 0x7D);
        if (assoc != NULL) {
            assoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
            assoc->m_fBlendDelta = -1000.0f;
        }
        RestorePreviousState();
        RestorePreviousObjective();
        SetObjectiveTimer(10000);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00210a78);
#endif

#ifdef NON_MATCHING
void SetBuyIceCream(CPed* ped) {
    if (ped->m_nPedState != CPed::PED_BUY_ICECREAM && ped->IsPedInControl() &&
        ped->m_carInObjective != NULL) {
        ped->SetPedState(CPed::PED_BUY_ICECREAM);
    }
}
#else
void FUN_00210d00(u8* ped) {
    if (*(s32*)(ped + 0x8c4) != 0x1d && IsPedInControl(ped) != 0 && *(s32*)(ped + 0x484) != 0) {
        SetPedState(ped, 0x1d);
    }
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void CPed::BuyIceCream() {
    CVehicle* car = m_carInObjective;
    if (car != NULL) {
        CPed* driver = car->m_pDriver;
        if (driver != NULL && CTimer::GetTimeInMilliseconds() > m_chatTimer) {
            SetChat(driver, 8000);
            driver->SetChat(this, 8000);
            return;
        }
        SetPedObjective(this, 0);
        SetWanderPath(static_cast<s8>(Mul64(GetRandomNumber(), 8)));
    } else {
        SetPedObjective(this, 0);
        SetWanderPath(static_cast<s8>(Mul64(GetRandomNumber(), 8)));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00210d58);
#endif

#ifdef NON_MATCHING
s32 CPed::FindClearDoorPosition(CVectorPad& pos, CVehicle* veh) {
    bool found = false;
    f32 pedX = m_matrix.pos.x;
    f32 pedY = m_matrix.pos.y;
    f32 testZ = pos.z - 0.3f;
    f32 targetX = pos.x;
    f32 targetY = pos.y;

    CVectorPad mid;
    mid.x = (targetX + pedX) * 0.5f;
    mid.y = (targetY + pedY) * 0.5f;
    mid.z = (testZ + testZ) * 0.5f;

    CEntity* ignore = (veh->m_vehType == 6) ? veh : NULL;
    if (CWorld_TestSphereAgainstWorld(0.1f, &mid, ignore, 1, 1, 0, 0, 0, 0) != 0) {
        CColModel* colModel = CModelInfo::ms_modelInfoPtrs[veh->m_nModelIndex]->GetColModel();
        f32 minX = colModel->m_boundBox.m_vecMin.x - 0.5f;
        f32 minY = colModel->m_boundBox.m_vecMin.y - 0.5f;
        f32 maxX = colModel->m_boundBox.m_vecMax.x + 0.5f;
        f32 maxY = colModel->m_boundBox.m_vecMax.y + 0.5f;

        const CMatrix& mat = veh->m_matrix;
        CVectorPad c0 = mat * CVectorPad(minX, minY, 0.0f);
        CVectorPad c1 = mat * CVectorPad(maxX, minY, 0.0f);
        CVectorPad c2 = mat * CVectorPad(minX, maxY, 0.0f);
        CVectorPad c3 = mat * CVectorPad(maxX, maxY, 0.0f);

        CVectorPad pedLocal = mat * CVectorPad(pedX - mat.pos.x, pedY - mat.pos.y, testZ - mat.pos.z);
        f32 localX = pedLocal.x;
        f32 localY = pedLocal.y;

        f32 a0 = CGeneral::LimitRadianAngle(
            CVectorPad(localX - c0.x, c0.y - localY, 0.0f).Heading() - mat.up.Heading());
        f32 a1 = CGeneral::LimitRadianAngle(
            CVectorPad(localX - c1.x, c1.y - localY, 0.0f).Heading() - mat.up.Heading());
        f32 a2 = CGeneral::LimitRadianAngle(
            CVectorPad(localX - c2.x, c2.y - localY, 0.0f).Heading() - mat.up.Heading());
        f32 a3 = CGeneral::LimitRadianAngle(
            CVectorPad(localX - c3.x, c3.y - localY, 0.0f).Heading() - mat.up.Heading());

        bool b0 = (a0 <= -PI || -HALF_PI <= a0);
        bool b1 = (a1 <= HALF_PI || PI <= a1);
        bool b2 = (0.0f <= a2 || a2 <= -HALF_PI);
        bool b3 = (a3 <= 0.0f || HALF_PI <= a3);

        u16 door = m_vehDoor;
        if (door == 10 || door == 0xB) {
            if (door == 10) {
                if (b2) { targetX = c2.x; targetY = c2.y; found = true; }
                else if (b0) { targetX = c0.x; targetY = c0.y; found = true; }
                else if (b3) { targetX = c3.x; targetY = c3.y; found = true; }
                else if (b1) { targetX = c1.x; targetY = c1.y; found = true; }
            } else {
                if (b0) { targetX = c0.x; targetY = c0.y; found = true; }
                else if (b2) { targetX = c2.x; targetY = c2.y; found = true; }
                else if (b1) { targetX = c1.x; targetY = c1.y; found = true; }
                else if (b3) { targetX = c3.x; targetY = c3.y; found = true; }
            }
        } else if (door == 8 || door == 9) {
            if (door == 8) {
                if (b3) { targetX = c3.x; targetY = c3.y; found = true; }
                else if (b1) { targetX = c1.x; targetY = c1.y; found = true; }
                else if (b2) { targetX = c2.x; targetY = c2.y; found = true; }
                else if (b0) { targetX = c0.x; targetY = c0.y; found = true; }
            } else {
                if (b1) { targetX = c1.x; targetY = c1.y; found = true; }
                else if (b3) { targetX = c3.x; targetY = c3.y; found = true; }
                else if (b0) { targetX = c0.x; targetY = c0.y; found = true; }
                else if (b2) { targetX = c2.x; targetY = c2.y; found = true; }
            }
        }
    }

    if (found) {
        f32 dx = m_matrix.pos.x - targetX;
        f32 dy = m_matrix.pos.y - targetY;
        if (dx * dx + dy * dy > 0.25f) {
            pos.x = targetX;
            pos.y = targetY;
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00210e48);
#endif

#ifdef NON_MATCHING
void SetPedLeader(CPed* ped, CPed* leader) __asm__("FUN_00211868");
void SetPedLeader(CPed* ped, CPed* leader) {
    ped->m_leader = leader;
    if (leader != NULL) {
        leader->bIsLeader = true;
        if (ped->m_leader != NULL) {
            CEntity_RegisterReference(ped->m_leader, &ped->m_leader);
        }
    }
}
#else
void FUN_00211868(u8* ped, u8* driver) {
    *(u8**)(ped + 0x2a4) = driver;
    if (driver != NULL) {
        *(u64*)(driver + 0x1c8) |= 0x2000000000000ULL;
        if (*(u8**)(ped + 0x2a4) != NULL) {
            CEntity_RegisterReference(*(u8**)(ped + 0x2a4), ped + 0x2a4);
        }
    }
}
#endif

#ifdef NON_MATCHING
bool CPed::CheckJumpCollision(CEntity* ent, const f32* normal) {
    CVectorPad start = m_matrix.pos;
    CVectorPad velocity = m_matrix.up;

    if (m_nSurfaceTouched == SURFACE_WATER) {
        return true;
    }
    if (normal != NULL && normal[2] > 0.17f) {
        if (normal[2] > 0.9f) {
            return false;
        }
        f32 nx = normal[0];
        f32 ny = normal[1];
        f32 nz = normal[2];
        CColModel* colModel = CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel();
        CColSphere* sphere = colModel->m_pSpheres;
        f32 hLen = sqrtf(nx * nx + ny * ny);
        f32 colRadius = sphere->m_fRadius;
        start.z = m_matrix.pos.z + (sphere->m_vecCenter.z - colRadius * nz) + 0.05f;
        if (nz > 0.5f) {
            f32 scale = 2.0f / hLen;
            if (scale >= 4.0f) scale = 4.0f;
            f32 sx = -nx / hLen;
            f32 sy = -ny / hLen;
            velocity.x = (sx + colRadius * (hLen * sx)) * scale;
            velocity.y = (sy + colRadius * (hLen * sy)) * scale;
            velocity.z = 0.0f;
        } else {
            velocity.x += colRadius * (hLen * velocity.x);
            velocity.y += colRadius * (hLen * velocity.y);
            velocity.z += colRadius * (hLen * velocity.z);
        }
    } else {
        start.z = m_matrix.pos.z - 0.15f;
    }

    CVectorPad end;
    end.x = start.x + velocity.x;
    end.y = start.y + velocity.y;
    end.z = start.z + velocity.z;
    return CWorld_GetIsLineOfSightClear(&start, &end, 1, 0, 0, 1, 0, 0) != 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_002118b0);
#endif

#ifdef NON_MATCHING
void ClimbFinishCB(CAnimBlendAssociation* assoc, CPed* ped) __asm__("FUN_00211b58");
void ClimbFinishCB(CAnimBlendAssociation* assoc, CPed* ped) {
    SetTaskTargetFromEntityPoint(reinterpret_cast<u8*>(ped), 1);
    ped->m_nClimbPhase = CPed::CLIMB_PHASE_DONE;
    assoc->m_fBlendDelta = -1000.0f;
}
#else
void FUN_00211b58(u8* assoc, u8* ped) {
    SetTaskTargetFromEntityPoint(ped, 1);
    *(u64*)(ped + 0x1d8) = (*(u64*)(ped + 0x1d8) & ~0x700ULL) | 0x500ULL;
    *(f32*)(assoc + 0x24) = -1000.0f;
}
#endif

#ifdef NON_MATCHING
void ClimbDismountCB(CAnimBlendAssociation* assoc, CPed* ped) __asm__("FUN_00211bb8");
void ClimbDismountCB(CAnimBlendAssociation* assoc, CPed* ped) {
    if (ped->m_nPedState != CPed::PED_CLIMB) {
        ClimbFinishCB(assoc, ped);
        return;
    }
    SetTaskTargetFromEntityPoint(reinterpret_cast<u8*>(ped), 10);
    assoc->m_fBlendDelta = -1000.0f;
    CAnimBlendAssociation* newAssoc =
        ped->BlendAnimation(1000.0f, ped->m_pRwObject, 0x3c, 0x104);
    CAnimBlendAssociation_SetFinishCallback(newAssoc, reinterpret_cast<void (*)(void*, void*)>(ClimbFinishCB), ped);
    newAssoc->m_fSpeed = 1.0f;
    ped->m_nClimbPhase = CPed::CLIMB_PHASE_DISMOUNT;
}
#else
void FUN_00211bb8(u8* assoc, u8* ped) {
    if (*(s32*)(ped + 0x8c4) != 0x2c) {
        FUN_00211b58(assoc, ped);
        return;
    }
    SetTaskTargetFromEntityPoint(ped, 10);
    *(f32*)(assoc + 0x24) = -1000.0f;
    u8* newAssoc = reinterpret_cast<u8*>(reinterpret_cast<CPed*>(ped)->BlendAnimation(1000.0f, *reinterpret_cast<void**>(ped + 0x50), 0x3c, 0x104));
    CAnimBlendAssociation_SetFinishCallback(newAssoc, (void (*)(void*, void*))FUN_00211b58, ped);
    *(f32*)(newAssoc + 0x2c) = 1.0f;
    *(u64*)(ped + 0x1d8) = (*(u64*)(ped + 0x1d8) & ~0x700ULL) | 0x400ULL;
}
#endif

#ifdef NON_MATCHING
void CPed::ClimbMountCB(CAnimBlendAssociation* assoc, CPed* ped) {
    if (ped->m_nPedState != PED_CLIMB) {
        FUN_00211b58(reinterpret_cast<u8*>(assoc), reinterpret_cast<u8*>(ped));
        return;
    }
    SetTaskTargetFromEntityPoint(reinterpret_cast<u8*>(ped), 0xc);
    assoc->m_fBlendDelta = -1000.0f;
    CAnimBlendAssociation* newAssoc =
        ped->BlendAnimation(1000.0f, ped->m_pRwObject, 0x3c, 0x103);
    CAnimBlendAssociation_SetFinishCallback(newAssoc, reinterpret_cast<void (*)(void*, void*)>(FUN_00211bb8), ped);
    newAssoc->m_fSpeed = 1.0f;
    ped->m_nClimbPhase = CLIMB_PHASE_OVER;
}
#else
void FUN_00211c70(u8* assoc, u8* ped) {
    if (*(s32*)(ped + 0x8c4) != 0x2c) {
        FUN_00211b58(assoc, ped);
        return;
    }
    SetTaskTargetFromEntityPoint(ped, 0xc);
    *(f32*)(assoc + 0x24) = -1000.0f;
    u8* newAssoc = reinterpret_cast<u8*>(reinterpret_cast<CPed*>(ped)->BlendAnimation(1000.0f, *reinterpret_cast<void**>(ped + 0x50), 0x3c, 0x103));
    CAnimBlendAssociation_SetFinishCallback(newAssoc, (void (*)(void*, void*))FUN_00211bb8, ped);
    *(f32*)(newAssoc + 0x2c) = 1.0f;
    *(u64*)(ped + 0x1d8) = (*(u64*)(ped + 0x1d8) & ~0x700ULL) | 0x300ULL;
}
#endif

#ifdef NON_MATCHING
void CPed::ClimbStartCB(CAnimBlendAssociation* assoc, CPed* ped) {
    if (ped->m_nPedState != PED_CLIMB) {
        FUN_00211b58(reinterpret_cast<u8*>(assoc), reinterpret_cast<u8*>(ped));
        return;
    }
    if (ped->m_nClimbPhase != CLIMB_PHASE_STARTED) {
        ped->BlendAnimation(10.0f, ped->m_pRwObject, 0x3c, 0x105);
        CAnimBlendAssociation_SetFinishCallback(assoc, reinterpret_cast<void (*)(void*, void*)>(FUN_00211b58), ped);
        return;
    }
    ped->bIsStanding = false;
    ped->m_nClimbPhase = CLIMB_PHASE_MOUNT;
    assoc->m_fBlendDelta = -1000.0f;
    CAnimBlendAssociation* newAssoc =
        ped->BlendAnimation(1000.0f, ped->m_pRwObject, 0x3c, 0x102);
    newAssoc->m_fSpeed = 1.0f;
    CAnimBlendAssociation_SetFinishCallback(newAssoc, reinterpret_cast<void (*)(void*, void*)>(FUN_00211c70), ped);
    DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, ped->m_audioEntityId, 0x18);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00211d28);
#endif

#ifdef NON_MATCHING
void CPed::StartClimb(CPedClimbData* data) {
    if (m_nPedState != PED_JUMP && m_nPedState != PED_CLIMB &&
        m_nPedState != PED_FALL && !bIsLanding) {
        m_nPhysicalFlags &= ~0x200000000ULL;
        m_nClimbPhase = CLIMB_PHASE_DETECT;
        m_bFlag9 = false;
        FUN_00392e68(this);
        SetPedState(PED_CLIMB);
        SetTaskTargetEntityAndPos(this, data->m_pEntity, &data->m_vecPos);
        CAnimBlendAssociation* assoc =
            BlendAnimation(1000.0f, m_pRwObject, 0x3c, 0x101);
        CAnimBlendAssociation_SetFinishCallback(assoc, reinterpret_cast<void (*)(void*, void*)>(ClimbStartCB), this);
        assoc->m_fSpeed = 1.0f;
        m_fRotationDest = m_fRotationCur;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00211e50);
#endif

#ifdef NON_MATCHING
void CPed::FinishClimb() {
    if (m_pTrackedEntity != NULL) {
        m_pTrackedEntity->CleanUpOldReference(&m_pTrackedEntity);
    }
    m_pTrackedEntity = NULL;
    m_nPhysicalFlags &= ~0x8000000000000000ULL;
    if (IsPosInCurrentZone(&m_matrix.pos) == 0) {
        m_bFlag52 = false;
        typedef void (*ClearAttachFn)(CPed*);
        ((ClearAttachFn)((void**)m_vtable)[0x58 / 4])(this);
    }
    m_bFlag9 = true;
    m_nPhysicalFlags |= 0x200000000ULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00211f70);
#endif

#ifdef NON_MATCHING
void CPed::ProcessClimb() {
    s32 phase = m_nClimbPhase;
    if (phase > CLIMB_PHASE_DISMOUNT) {
        if (phase != CLIMB_PHASE_DONE ||
            CPed_GetAnimAssociation(reinterpret_cast<u8*>(this), m_pRwObject, 0x104) != NULL) {
            return;
        }
        if (m_nPedState == PED_CLIMB) {
            SetPedPosToTaskTarget(this);
            m_nPhysicalFlags &= ~0x10000000000ULL;
            m_nPedFlags2 &= ~0x80000000ULL;
            FUN_001f31a0(this);
        }
        FinishClimb();
        RestorePreviousState();
        m_nClimbPhase = CLIMB_PHASE_DETECT;
        return;
    }

    if (phase == CLIMB_PHASE_DETECT) {
        CPedClimbData data;
        FindClimbObstacle(&data);
        if (data.m_bFound != 0) {
            CVectorPad pos = data.m_vecPos;
            pos.z += 0.05f;
            SetTaskTargetEntityAndPos(this, data.m_pEntity, &pos);
        }
        CVectorPad bonePos;
        CPed_TransformToNode(this, &bonePos, 5);
        bonePos.z += 0.3f;
        CVectorPad curPos;
        GetTaskTargetWorldPos(&curPos, this);
        if (bonePos.z <= curPos.z) {
            return;
        }
        m_nClimbPhase = CLIMB_PHASE_STARTED;
        m_nPhysicalFlags |= 0x8000000000000000ULL;
        SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
    } else {
        if (CPed_GetAnimAssociation(reinterpret_cast<u8*>(this), m_pRwObject, 0x104) != NULL) {
            MovePedToAlignTargetWithPoint(this, 10);
            return;
        }
        if (CPed_GetAnimAssociation(reinterpret_cast<u8*>(this), m_pRwObject, 0x103) != NULL) {
            MovePedToAlignTargetWithPoint(this, 0xc);
            return;
        }
        if (CPed_GetAnimAssociation(reinterpret_cast<u8*>(this), m_pRwObject, 0x101) == NULL &&
            CPed_GetAnimAssociation(reinterpret_cast<u8*>(this), m_pRwObject, 0x102) == NULL) {
            m_nClimbPhase = CLIMB_PHASE_DETECT;
            FinishClimb();
            RestorePreviousState();
            return;
        }
    }
    MovePedToAlignTargetWithPoint(this, 5);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00212030);
#endif

#ifdef NON_MATCHING
void CPed::SetJump() {
    CPedClimbData climbData;
    if (IsPedInVehicle() != 0) {
        return;
    }
    if (m_nPedState == PED_JUMP || m_nPedState == PED_CLIMB) {
        return;
    }
    if (m_bIsInWater) {
        FindClimbObstacle(&climbData);
        if (climbData.m_bFound != 0) {
            StartClimb(&climbData);
        }
        return;
    }
    if (GetAnimAssociation(m_pRwObject, 0x88) != NULL ||
        GetAnimAssociation(m_pRwObject, 0x8a) != NULL) {
        return;
    }
    if (m_nSurfaceTouched == SURFACE_STEEP_CLIFF &&
        DotProduct(GetForward(), DamageNormal()) < 0.0f) {
        return;
    }
    if (((1UL << GetWeapon()->m_eWeaponType) & 0xe3afffffeUL) != 0) {
        CAnimBlendAssociation* assoc = GetAnimAssociation(m_pRwObject, 0xd6);
        if (assoc != NULL) assoc->m_fBlendDelta = -1000.0f;
        assoc = GetAnimAssociation(m_pRwObject, 0xd7);
        if (assoc != NULL) assoc->m_fBlendDelta = -1000.0f;
        assoc = GetAnimAssociation(m_pRwObject, 0xd8);
        if (assoc != NULL) assoc->m_fBlendDelta = -1000.0f;
        assoc = GetAnimAssociation(m_pRwObject, 0xd9);
        if (assoc != NULL) assoc->m_fBlendDelta = -1000.0f;
    }
    if (!m_bIsInWater) {
        b1A4_2 = false;
    } else {
        b1A4_2 = true;
    }
    SetStoredState();
    SetPedState(PED_JUMP);
    CAnimBlendAssociation* jumpAssoc = AddAnimation(m_pRwObject, 0, 0x88);
    CAnimBlendAssociation_SetFinishCallback(jumpAssoc, reinterpret_cast<void (*)(void*, void*)>(FinishLaunchCB), this);
    m_fFallDistance = 0.0f;
    m_fRotationDest = m_fRotationCur;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00212290);
#endif

#ifdef NON_MATCHING
void CPed::FinishLaunchCB(CAnimBlendAssociation* assoc, CPed* ped) {
    if (ped->m_nPedState != PED_JUMP) {
        return;
    }
    CVectorPad probe;
    CVectorPad vel;
    CVectorPad bonePos;
    const CVectorPad& forward = ped->GetForward();
    const CVectorPad& right = ped->GetRight();
    const CVectorPad& pos = ped->GetPosition();
    f32 stepX = forward.x * 0.09f;
    f32 stepY = forward.y * 0.09f;
    f32 stepZ = forward.z * 0.09f;
    f32 bx = pos.x + stepX;
    f32 by = pos.y + stepY;
    f32 bz = pos.z + stepZ +
             CModelInfo::ms_modelInfoPtrs[ped->m_nModelIndex]->GetColModel()->m_pSpheres[2].m_vecCenter.z + 0.35f;
    s32 hit = 0;
    if (!ped->m_bIsInWater) {
        probe.x = bx; probe.y = by; probe.z = bz;
        hit = CWorld_TestSphereAgainstWorld(0.25f, &probe, NULL, 1, 1, 0, 1, 0, 0);
        if (hit == 0) {
            probe.x = bx + forward.x * 0.15f;
            probe.y = by + forward.y * 0.15f;
            probe.z = bz + forward.z * 0.15f + 0.15f;
            hit = CWorld_TestSphereAgainstWorld(0.25f, &probe, NULL, 1, 1, 0, 1, 0, 0);
        }
    }
    if (hit != 0) {
        assoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
        CAnimBlendAssociation* landAssoc = ped->BlendAnimation(8.0f, ped->m_pRwObject, 0, 0x29);
        landAssoc->m_nFlags &= ~ASSOC_FADEOUTWHENDONE;
        CAnimBlendAssociation_SetFinishCallback(landAssoc, reinterpret_cast<void (*)(void*, void*)>(FinishHitHeadCB), ped);
        ped->bIsLanding = true;
        return;
    }
    f32 spd = 0.1f;
    CAnimBlendAssociation* runAssoc = ped->GetAnimAssociation(ped->m_pRwObject, 5);
    if (runAssoc != NULL) {
        spd = runAssoc->m_fBlendAmount * 0.049999997f + 0.17f;
    } else {
        CAnimBlendAssociation* walkAssoc = ped->GetAnimAssociation(ped->m_pRwObject, 4);
        if (walkAssoc != NULL) {
            spd += walkAssoc->m_fBlendAmount * 0.07f;
        }
    }
    f32 jumpMul = ped->m_bIsInWater ? 1.75f : 1.0f;
    if (!ped->IsPlayer() && (ped->m_pedInObjective == NULL || !ped->m_pedInObjective->IsPlayer())) {
        ped->ApplyMoveForce(0.0f, 0.0f, jumpMul * 4.5f);
    } else {
        ped->ApplyMoveForce(0.0f, 0.0f, jumpMul * 8.5f);
    }
    f32 curVx = ped->m_vecFrictionMoveSpeed.x;
    f32 curVy = ped->m_vecFrictionMoveSpeed.y;
    if (curVx * curVx + curVy * curVy < spd * spd || ped->m_pCurrentPhysSurface != NULL) {
        vel = ped->m_vecFrictionMoveSpeed;
        if (ped->m_pCurrentPhysSurface == NULL) {
            f32 vx;
            f32 vy;
            if (Using3rdPersonMouseCam(TheCamera_Cams) != 0) {
                f32 angle = FUN_001f24f0(ped->m_fRotationCur, ped);
                vx = -spd * GameSin(angle);
                vy = spd * GameCos(angle);
            } else {
                vx = -spd * GameSin(ped->m_fRotationCur);
                vy = spd * GameCos(ped->m_fRotationCur);
            }
            vel.x = vx;
            vel.y = vy;
        } else {
            CPhysical* ground = static_cast<CPhysical*>(ped->m_pCurrentPhysSurface);
            f32 rot = ped->m_fRotationCur;
            vel.x = -spd * GameSin(rot) + ground->m_vecFrictionMoveSpeed.x;
            vel.y = spd * GameCos(rot) + ground->m_vecFrictionMoveSpeed.y;
        }
        ped->SetFrictionMoveSpeed(vel);
    }
    ped->bIsStanding = false;
    ped->bIsInTheAir = true;
    assoc->m_fBlendDelta = -1000.0f;
    if (!ped->b1A4_2) {
        ped->AddAnimation(ped->m_pRwObject, 0, 0x89);
    }
    if ((ped->m_nPedFlags2 & 0x3000ULL) != 0) {
        void* hier = GetAnimHierarchyFromSkinClump(ped->m_pRwObject);
        s32 bIdx = RpHAnimIDGetIndex(hier, ped->m_pFrames[9]->m_nBoneId);
        u8* mats = RpHAnimHierarchyGetMatrixArray(hier);
        bonePos.x = 0.0f; bonePos.y = 0.0f; bonePos.z = 0.0f;
        TransformPoints4f(&bonePos, &bonePos, 1, mats + bIdx * 0x40);
        bonePos.x += forward.x * 0.2f;
        bonePos.y += forward.y * 0.2f;
        bonePos.z = (bonePos.z - 0.1f) + forward.z * 0.2f;
        CShadows_AddPermanentShadow(forward.x * 0.26f, forward.y * 0.26f,
                     right.x * 0.14f, right.y * 0.14f,
                     4.0f, 1.0f, 1, gpBloodPoolTex, &bonePos, 0xff, 0xff, 0, 0, 3000);

        hier = GetAnimHierarchyFromSkinClump(ped->m_pRwObject);
        bIdx = RpHAnimIDGetIndex(hier, ped->m_pFrames[10]->m_nBoneId);
        mats = RpHAnimHierarchyGetMatrixArray(hier);
        bonePos.x = 0.0f; bonePos.y = 0.0f; bonePos.z = 0.0f;
        TransformPoints4f(&bonePos, &bonePos, 1, mats + bIdx * 0x40);
        bonePos.x += forward.x * 0.2f;
        bonePos.y += forward.y * 0.2f;
        bonePos.z = (bonePos.z - 0.1f) + forward.z * 0.2f;
        CShadows_AddPermanentShadow(forward.x * 0.26f, forward.y * 0.26f,
                     right.x * 0.14f, right.y * 0.14f,
                     4.0f, 1.0f, 1, gpBloodPoolTex, &bonePos, 0xff, 0xff, 0, 0, 3000);
        if (ped->m_bloodyFootprintCountOrDeathTime < 0x29) {
            ped->m_bloodyFootprintCountOrDeathTime = 0;
            ped->m_nPedFlags2 &= ~0x3000ULL;
        } else {
            ped->m_bloodyFootprintCountOrDeathTime -= 0x28;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00212510);
#endif

#ifdef NON_MATCHING
void CPed::FinishLandCB(CAnimBlendAssociation* assoc, CPed* ped) {
    ped->bResetWalkAnims = true;
    ped->bIsLanding = false;
    assoc->m_fBlendDelta = -1000.0f;
}
#else
void func_00212D20(u8* assoc, u8* ped) {
    *(u64*)(ped + 0x1c8) = (*(u64*)(ped + 0x1c8) | 0x0400000000000000ULL) & ~0x2000ULL;
    *(f32*)(assoc + 0x24) = -1000.0f;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void CPed::FinishHitHeadCB(CAnimBlendAssociation* assoc, CPed* ped) {
    if (assoc != NULL) {
        assoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
        assoc->m_fBlendDelta = -4.0f;
    }
    if (ped->m_nPedState == PED_JUMP || ped->m_nPedState == PED_CLIMB) {
        ped->RestorePreviousState();
    }
    ped->bIsLanding = false;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00212d50);
#endif

#ifdef NON_MATCHING
s32 CPed::CanStartCarExit() {
    if (m_nPedState != PED_DRIVING || m_snTimeInMilliseconds < m_lookTimer) {
        return 0;
    }
    for (s16 i = 0; i < m_nNumNearPeds; i++) {
        CPed* other = m_apNearPeds[i];
        if (other->m_nPedType == m_nPedType &&
            other->m_objective == 0x11 &&
            other->m_carInObjective == m_carInObjective) {
            m_lookTimer = m_snTimeInMilliseconds + 1000;
            return 0;
        }
    }
    return 1;
}
#else
s32 FUN_00212dd0(u8* ped) {
    if (*(s32*)(ped + 0x8c4) != 0x37 || m_snTimeInMilliseconds < *(u32*)(ped + 0x6c8)) {
        return 0;
    }
    for (s16 i = 0; i < *(u16*)(ped + 0x77a); i++) {
        u8* other = *(u8**)(ped + 0x6f8 + i * 4);
        if (*(s32*)(other + 0x550) == *(s32*)(ped + 0x550) &&
            *(s32*)(other + 0x8a4) == 0x11 &&
            *(s32*)(other + 0x484) == *(s32*)(ped + 0x484)) {
            *(u32*)(ped + 0x6c8) = m_snTimeInMilliseconds + 1000;
            return 0;
        }
    }
    return 1;
}
#endif

#ifdef NON_MATCHING
void CPed::SetRadioStation() {
    CPedModelInfo* modelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
    CVehicle* veh = m_pMyVehicle;
    if (!IsPlayer() && veh != NULL && veh->m_pDriver == this) {
        if (m_nModelIndex == 0x67 || m_nModelIndex == 0x68) {
            veh->m_nRadioStation = Audio_GetStationInfo(DMAudio);
        } else {
            s8 r1 = modelInfo->radio1;
            s8 r2 = modelInfo->radio2;
            if ((r1 != 9 && veh->m_nRadioStation == static_cast<u8>(r1)) ||
                (r2 != 9 && veh->m_nRadioStation == static_cast<u8>(r2))) {
                return;
            }
            veh->m_nRadioStation = (Mul64(GetRandomNumber(), 2) == 0) ? static_cast<u8>(r1) : static_cast<u8>(r2);
            if (veh->m_nRadioStation == 9) {
                veh->m_nRadioStation = static_cast<u8>((GetRandomNumber() & 0xffff) % 9);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00212e80);
#endif

#ifdef NON_MATCHING
void CPed::WarpPedIntoCar(CVehicle* car) {
    if (m_nPedState == 0x12) {
        QuitEnteringCar();
    }
    RemovePedFromVehicle(this, 0x45);
    SetInVehicle(1);
    SetMyVehicle(car);
    SetPedState(PED_DRIVING);
    SetCarInObjective(car);
    m_bFlag9 = false;
    bIsInTheAir = false;
    bVehExitWillBeInstant = true;
    if (m_objective == 0x12) {
        car->SetDriverWithFreebies(this);
    } else if (m_objective == 0x11) {
        if (car->m_vehType == 6 && car->GetPassenger(0) == NULL) {
            car->SetPassenger(0, this);
        }
        if (car->GetPassenger(0) == NULL) car->SetPassenger(0, this);
        else if (car->GetPassenger(1) == NULL) car->SetPassenger(1, this);
        else if (car->GetPassenger(2) == NULL) car->SetPassenger(2, this);
        else if (car->GetPassenger(3) == NULL) car->SetPassenger(3, this);
    } else {
        return;
    }
    if (IsPlayer()) {
        FUN_001b9400(AudioManager);
        CCarCtrl_RegisterVehicleOfInterest(car);
    }
    if (car->m_pDriver != NULL && car->m_pDriver->IsPlayer()) {
        car->m_nEntityStatus = STATUS_PLAYER;
    } else {
        car->m_nEntityStatus = STATUS_PHYSICS;
    }
    CWorld_Remove(this, 2);
    SetPosn(car->m_matrix.pos.x, car->m_matrix.pos.y, car->m_matrix.pos.z);
    CWorld_Add(this);
    if (car->m_bIsAmbulanceOnDuty) {
        car->m_bIsAmbulanceOnDuty = false;
        CCarCtrl_NumAmbulancesOnDuty--;
    }
    if (car->m_bIsFireTruckOnDuty) {
        car->m_bIsFireTruckOnDuty = false;
        CCarCtrl_NumFiretrucksOnDuty--;
    }
    if (!car->m_bEngineOn) {
        car->m_bEngineOn = true;
        DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, car->m_audioEntityId, 0x12);
    }
    FUN_001786b8(-1000.0f, m_pRwObject, 0x10);
    SetPedInCarAnims(this, car, car->m_pDriver == this);
    RemoveWeaponWhenEnteringVehicle();
    if (car->m_bIsBus) {
        bRenderPedInCar = false;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00212fd0);
#endif

#ifdef NON_MATCHING
void CPed::WarpPedIntoCarAsPassenger(CVehicle* car, s32 position) {
    if (m_nPedState == 0x12) {
        QuitEnteringCar();
    }
    RemovePedFromVehicle(this, 0x45);
    SetInVehicle(1);
    SetMyVehicle(car);
    SetPedState(0x33);
    SetCarInObjective(car);
    m_bFlag9 = false;
    bIsInTheAir = false;
    bVehExitWillBeInstant = true;
    if (car->m_vehType == 6) {
        if (car->GetPassenger(0) == NULL) {
            car->SetPassenger(0, this);
        }
    } else if (position < 0) {
        if (car->GetPassenger(0) == NULL) car->SetPassenger(0, this);
        else if (car->GetPassenger(1) == NULL) car->SetPassenger(1, this);
        else if (car->GetPassenger(2) == NULL) car->SetPassenger(2, this);
        else if (car->GetPassenger(3) == NULL) car->SetPassenger(3, this);
    } else if (car->GetPassenger(position) == NULL) {
        car->SetPassenger(position, this);
    }
    if (IsPlayer()) {
        FUN_001b9400(AudioManager);
        CCarCtrl_RegisterVehicleOfInterest(car);
    }
    if (car->m_pDriver != NULL && car->m_pDriver->IsPlayer()) {
        car->m_nEntityStatus = STATUS_PLAYER;
    } else {
        car->m_nEntityStatus = STATUS_PHYSICS;
    }
    CWorld_Remove(this, 2);
    SetPosn(car->m_matrix.pos.x, car->m_matrix.pos.y, car->m_matrix.pos.z);
    CWorld_Add(this);
    if (car->m_bIsAmbulanceOnDuty) {
        car->m_bIsAmbulanceOnDuty = false;
        CCarCtrl_NumAmbulancesOnDuty--;
    }
    if (car->m_bIsFireTruckOnDuty) {
        car->m_bIsFireTruckOnDuty = false;
        CCarCtrl_NumFiretrucksOnDuty--;
    }
    if (!car->m_bEngineOn) {
        car->m_bEngineOn = true;
        DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, car->m_audioEntityId, 0x12);
    }
    FUN_001786b8(-1000.0f, m_pRwObject, 0x10);
    SetPedInCarAnims(this, car, car->m_pDriver == this);
    RemoveWeaponWhenEnteringVehicle();
    if (car->m_bIsBus) {
        bRenderPedInCar = false;
    }
    bChangedSeat = true;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00213308);
#endif

#ifdef NON_MATCHING
bool CPed::HasAttractor() const {
    return m_attractor != NULL;
}
#else
bool FUN_00213648(u8* ped) {
    return *(s32*)(ped + 0x53c) != 0;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void CPed::SetNewAttraction(CPedAttractor* pAttractor, const CVectorPad& pos, s32 qid,
                            f32 heading, f32 time) {
    if (m_attractor == NULL) {
        m_attractor = pAttractor;
    }
    if (m_attractor != pAttractor) {
        return;
    }
    s32 objective;
    switch (pAttractor->m_pEffect->pedattr.type) {
        case 0: objective = 0x28; break;
        case 1: objective = 0x27; break;
        case 2: objective = 0x2b; break;
        case 3: objective = 0x2c; break;
        case 4: objective = 0x2d; break;
        case 5: objective = 0x35; break;
        default: return;
    }
    SetObjectiveWithHeading(this, objective, &pos, heading);
    SetObjectiveTimer(FloatToInt(time));
    m_positionInQueue = qid;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00213658);
#endif

#ifdef NON_MATCHING
void* CPed::AttachPedToEntity(CEntity* ent, const CVectorPad& offset, s16 type,
                              s32 weapon, f32 rot) {
    CVectorPad bonePos;
    CVectorPad targetPos;
    if (ent == NULL || IsPedInVehicle()) {
        return NULL;
    }
    m_attachedTo = ent;
    m_attachedTo->RegisterReference(&m_attachedTo);
    m_vecAttachOffset = offset;
    m_attachType = type;
    m_attachRotStep = rot;
    if (!IsPlayer()) {
        if (ent->IsVehicle()) {
            m_pCollidingEntity = ent;
        }
    } else {
        m_bFlag9 = false;
    }
    if (IsPlayer()) {
        m_objective = 0;
        m_prevObjective = 0;
    }
    SetStoredState();
    SetPedState(PED_IDLE);
    BlendAnimation(1000.0f, m_pRwObject, m_animGroup, 6);
    if (m_nStoredWeapon == 0x30) {
        CWeapon* activeWeapon = &m_Weapons[m_nActiveWeaponSlot];
        m_nStoredWeapon = activeWeapon->m_eWeaponType;
        m_nField764 = activeWeapon->m_nAmmoTotal;
    }
    s32 weaponSlot = CPed_GetWeaponSlot(this, weapon);
    m_nField768 = m_Weapons[weaponSlot].m_eWeaponType;
    weaponSlot = CPed_GetWeaponSlot(this, weapon);
    m_nField782 = static_cast<u16>(m_Weapons[weaponSlot].m_nAmmoTotal);
    if (!IsPlayer()) {
        GiveWeapon(weapon, 30000, 1);
    } else {
        GiveWeapon(weapon, 30000, 1);
        m_nChosenWeapon = static_cast<s8>(weapon);
        static_cast<CPlayerPed*>(this)->MakeChangesForNewWeapon(weapon);
        if (!m_bForceFreeAim) {
            FUN_0037c488(&TheCamera, CCam::MODE_HELICANNON_1STPERSON, 0, 0);
            SetPedState(0xc);
        }
    }
    CPed_SetCurrentWeapon(this, weapon);
    PositionAttachedPed();
    SetPointGunAt(this, 0, 0);
    if (!IsPlayer()) {
        return ent;
    }
    CPed* player = static_cast<CPed*>(FindPlayerPed());
    if (!player->m_bForceFreeAim || m_attachedTo == NULL) {
        return ent;
    }
    CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(
        GetWeaponInfoForType(m_Weapons[m_nActiveWeaponSlot].m_eWeaponType));
    CPed_TransformToNode(this, &bonePos, 6);
    f32 range = weaponInfo->m_fRange;
    if (m_attachType == 0) {
        bonePos += range * m_attachedTo->m_matrix.up;
    } else if (m_attachType == 1) {
        bonePos = bonePos - range * m_attachedTo->m_matrix.right;
    } else if (m_attachType == 2) {
        bonePos = bonePos - range * m_attachedTo->m_matrix.up;
    } else if (m_attachType == 3) {
        bonePos += range * m_attachedTo->m_matrix.right;
    }
    CEntity* aimDummy = reinterpret_cast<CEntity*>(FUN_0023ac08(FindPlayerPed()));
    aimDummy->SetPosn(bonePos.x, bonePos.y, bonePos.z);
    aimDummy = reinterpret_cast<CEntity*>(FUN_0023ac08(FindPlayerPed()));
    GetLockOnCameraTarget(&targetPos, &TheCamera.Cams[TheCamera.ActiveCam], this);
    f32 dx = aimDummy->m_matrix.pos.x - targetPos.x;
    f32 dy = aimDummy->m_matrix.pos.y - targetPos.y;
    f32 dz = aimDummy->m_matrix.pos.z - targetPos.z;
    f32 a1 = CGeneral_GetAngleBetweenPoints(dx, dy, 0.0f, 0.0f);
    f32 a2 = CGeneral_GetAngleBetweenPoints(m_matrix.up.x, m_matrix.up.y, 0.0f, 0.0f);
    f32 diff = FUN_003690e0(a1 - a2);
    if (diff <= -110.0f || 110.0f <= diff) {
        f32 lengthSq = dx * dx + dy * dy + dz * dz;
        if (lengthSq <= 0.0f) {
            dx = 1.0f;
        } else {
            f32 inv = 1.0f / sqrtf(lengthSq);
            dx *= inv;
            dy *= inv;
            dz *= inv;
        }
        f32 newRot = CVectorAtan2(-dx, dy);
        m_fRotationDest = newRot;
        m_fRotationCur = newRot;
    }
    player = static_cast<CPed*>(FindPlayerPed());
    CEntity* playerAttachedTo = player->m_attachedTo;
    if (playerAttachedTo == NULL) {
        targetPos.x = 0.0f;
        targetPos.y = 0.0f;
        targetPos.z = 0.0f;
    } else {
        targetPos = playerAttachedTo->m_matrix.pos;
    }
    player->m_vecAimCarPos = targetPos;
    return ent;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00213738);
#endif

#ifdef NON_MATCHING
void CPed::DettachPedFromEntity() {
    CEntity* attachedEntity = m_attachedTo;
    m_attachedTo = NULL;
    if (m_nPedState == PED_DIE) {
        m_pCollidingEntity = attachedEntity;
        ApplyMoveForce(attachedEntity->m_matrix.up.x * -4.0f,
                       attachedEntity->m_matrix.up.y * -4.0f,
                       attachedEntity->m_matrix.up.z * -4.0f + 4.0f);
        bIsStanding = false;
    } else if (m_nPedState != PED_DEAD) {
        CWeapon* weapon = GetWeapon();
        if (weapon->m_eWeaponType != 0) {
            CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(
                GetWeaponInfoForType(weapon->m_eWeaponType));
            CPed_RemoveWeaponModel(this, weaponInfo->m_nModelId);
        }
        if (!IsPlayer()) {
            m_pCollidingEntity = NULL;
        } else {
            RestorePreviousState();
            BlendAnimation(1000.0f, m_pRwObject, m_animGroup, 6);
            m_bFlag9 = true;
        }
        if (m_nStoredWeapon != 0x30) {
            CWeapon* activeWeapon = &m_Weapons[m_nActiveWeaponSlot];
            if (m_nField768 == 0x30) {
                activeWeapon->m_nAmmoInClip = 0;
                activeWeapon->m_nAmmoTotal = 0;
            } else {
                activeWeapon->m_eWeaponType = m_nField768;
                activeWeapon->m_nAmmoTotal = static_cast<u32>(m_nField782);
                m_nField768 = 0x30;
                m_nField782 = 0;
            }
            CPed_SetCurrentWeapon(this, m_nStoredWeapon);
            activeWeapon = &m_Weapons[m_nActiveWeaponSlot];
            activeWeapon->m_nAmmoTotal = m_nField764;
            m_nStoredWeapon = 0x30;
        }
        if (!IsPlayer()) {
            SetJump();
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00213d98);
#endif

#ifdef NON_MATCHING
void CPed::PositionAttachedPed() {
    if (m_attachedTo == NULL) {
        return;
    }
    CMatrixAttached targetMat(m_attachedTo->m_matrix);
    targetMat.GetPosition() += Multiply3x3(m_attachedTo->m_matrix, m_vecAttachOffset);
    CMatrixAttached rotMatrix;
    if ((m_nPedFlags2 & 0x100000000ULL) == 0) {
        f32 objAngle = m_attachedTo->GetForward().Heading();
        bool doTurn = false;
        if (!IsPlayer()) {
            doTurn = true;
        } else {
            CPedHostInfo* info = GetPedHostInfo();
            if ((info->m_nFlags >> 9) & 1) {
                doTurn = true;
            }
        }
        f32 pRot;
        if (doTurn) {
            f32 targetAngle = objAngle;
            if (m_attachType == 1) {
                targetAngle += HALF_PI;
            } else if (m_attachType == 2) {
                targetAngle += PI;
            } else if (m_attachType == 3) {
                targetAngle -= HALF_PI;
            }
            targetAngle = CGeneral::LimitRadianAngle(targetAngle);
            f32 curRot = CGeneral::LimitRadianAngle(m_fRotationCur);
            m_fRotationCur = curRot;
            f32 neededTurn = curRot - targetAngle;
            if (neededTurn > PI) {
                neededTurn -= TWO_PI;
            } else if (neededTurn < -PI) {
                neededTurn += TWO_PI;
            }
            if (neededTurn > m_attachRotStep) {
                m_fRotationCur = CGeneral::LimitRadianAngle(targetAngle + m_attachRotStep);
            } else if (-m_attachRotStep > neededTurn) {
                m_fRotationCur = CGeneral::LimitRadianAngle(targetAngle - m_attachRotStep);
            } else {
                m_fRotationCur = CGeneral::LimitRadianAngle(m_fRotationCur);
            }
            pRot = m_fRotationCur;
        } else {
            pRot = m_fRotationCur;
        }
        rotMatrix.SetRotateZ(pRot - objAngle);
    } else {
        rotMatrix.SetRotateZ(m_fRotationCur);
        if (m_attachType == 0) {
            rotMatrix.SetRotateZ(0.0f);
        } else if (m_attachType == 1) {
            rotMatrix.SetRotateZ(HALF_PI);
        } else if (m_attachType == 2) {
            rotMatrix.SetRotateZ(PI);
        } else if (m_attachType == 3) {
            rotMatrix.SetRotateZ(-HALF_PI);
        }
    }
    CMatrixAttached result = targetMat.Multiply(rotMatrix);
    targetMat = result;
    m_matrix = targetMat;
    UpdateRW();
    if (m_attachedTo->IsVehicle() || m_attachedTo->IsObject()) {
        CPhysical* attachedPhys = static_cast<CPhysical*>(m_attachedTo);
        SetFrictionMoveSpeed(attachedPhys->m_vecFrictionMoveSpeed);
        m_vecMoveSpeed = attachedPhys->m_vecMoveSpeed;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00213fb8);
#endif

#ifdef NON_MATCHING
void CPed::Undress(const char* name) {
    s32 modelIdx = m_nModelIndex;
    CAnimBlendAssociation* assoc = GetAnimAssociation(m_pRwObject, 0xa0);
    if (assoc != NULL) {
        FUN_0020b088(assoc, reinterpret_cast<u8*>(this));
    }
    DeleteEntityRwObject(this);
    if (IsPlayer()) {
        modelIdx = 0;
    }
    CModelInfo::GetModelInfo(name, &modelIdx);
    if (IsPlayer()) {
        CStreaming_Call3c68f0(m_nModelIndex);
        CStreaming_Call3c6ae0(m_nModelIndex);
    }
    m_nModelIndex = static_cast<s16>(modelIdx);
    CStreaming_RequestModel(modelIdx, 6, D_004ABEA8);
    s32 i = 0;
    while (*name != '\0') {
        D_00487408[i++] = *name++;
    }
    D_00487408[i] = '\0';
    CWorld_Remove(this, 2);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00214900);
#endif

#ifdef NON_MATCHING
void CPed::ResetModelAndState() {
    s16 oldModel = m_nModelIndex;
    m_nModelIndex = -1;
    typedef void (*SetModelIndexFn)(CPed*, s16);
    ((SetModelIndexFn)((void**)m_vtable)[0x1c / 4])(this, oldModel);
    ::SetPedState((u8*)this, 1);
    CPed_SetLastPedState((u8*)this, 0);
    m_objective = 0;
    m_prevObjective = 0;
    CPed_SetWaitState((u8*)this, 0, NULL, 0, 0);
    CWorld_Add((u8*)this);
    CPed_RestoreHeadingRate((u8*)this);
}

void CPed::SetDelayedSound(u16 soundId, s32 delay) {
    if (m_nDelayedSoundId == -1) {
        m_nDelayedSoundId = soundId;
        m_nDelayedSoundTimer = m_snTimeInMilliseconds + delay;
    }
}
#else
void FUN_00214a08(u8* ped) {
    s16 oldModel = *(s16*)(ped + 0x56);
    *(s16*)(ped + 0x56) = -1;
    (*(void (*)(u8*, s16))(*(u32*)(*(s32*)(ped + 0x5c) + 0x1c)))(ped, oldModel);
    SetPedState(ped, 1);
    CPed_SetLastPedState(ped, 0);
    *(u32*)(ped + 0x8a4) = 0;
    *(u32*)(ped + 0x280) = 0;
    CPed_SetWaitState(ped, 0, NULL, 0, 0);
    CWorld_Add(ped);
    CPed_RestoreHeadingRate(ped);
}

void FUN_00214a90(u8* ped, u16 a, s32 time) {
    if (*(s32*)(ped + 0x7a0) == -1) {
        *(u32*)(ped + 0x7a0) = a;
        *(u32*)(ped + 0x7a4) = m_snTimeInMilliseconds + time;
    }
}
#endif

#ifdef NON_MATCHING
u16 CPed::GetField77C() const {
    return m_nField77C;
}
#else
u16 FUN_00214ac0(u8* ped) {
    return *(u16*)(ped + 0x77c);
}
#endif
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped3", func_00214AC8);

#ifdef NON_MATCHING
void CPed::AdjustPedPositionInCar(CVectorPad& pos) {
    CVehicle* veh = m_pMyVehicle;
    if (veh != NULL && veh->m_vehType == 6) {
        if (m_nPedType == 0x15 && m_nModelIndex == 0x21) {
            pos.z += 0.11f;
            pos.y -= 0.3f;
            return;
        }
        if (m_nPedType == 0x14 || m_nPedType == 5) {
            for (s32 i = 0; i < 6; i++) {
                if (D_004ABEB0[i].m_nModelIndex == veh->m_nModelIndex) {
                    pos.y += D_004ABEB0[i].m_fY;
                    pos.z += D_004ABEB0[i].m_fZ;
                    return;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00214ad0);
#endif

#ifdef NON_MATCHING
void CPed::KnockPedUpBySpecialCar(CSpecialCarEntity* car) {
    bIsStanding = false;

    CSpecialCarAttachment* attachment = car->m_pAttachedEntity;
    if (attachment->m_pData == NULL) {
        u32 key;
        __builtin_memcpy(&key, attachment->m_aKey0A, sizeof(key));
        u8 result = 0;
        attachment->m_pData = FUN_0038e9f8(attachment, &key, &result);
        attachment->m_nUnk04 = result;
    }
    CSpecialCarAttachmentData* data =
        static_cast<CSpecialCarAttachmentData*>(attachment->m_pData);

    CVector2D speedDir;
    speedDir.x = data->m_vecSpeed.x;
    speedDir.y = data->m_vecSpeed.y;
    u32 hitSide = CPed_GetLocalDirectionOffset(this, &speedDir);

    f32 speed = speedDir.x * speedDir.x + speedDir.y * speedDir.y;
    speed = sqrtf(speed) * 5.0f + 1.0f;
    f32 damage = speed * speed * car->m_fMass * 0.005f * 3.0f;
    if (car->m_fMass > 3000.0f) {
        damage = 1000.0f;
    }

    InflictDamage(car, 0x2a, damage, 0, static_cast<s32>(hitSide & 0xff), 0);
    SetFall(0, static_cast<s32>(hitSide) + 0x1c, 1);

    f32 vehRot = (-car->m_matrix.up.x != 0.0f || car->m_matrix.up.y != 0.0f)
                     ? CVectorAtan2(-car->m_matrix.up.x, car->m_matrix.up.y)
                     : 0.0f;
    SetHeading(vehRot);

    m_pCollidingEntity = car;
    m_nField6C4 = CTimer::GetTimeInMilliseconds() + 0xfa;
    if (car != NULL) {
        car->RegisterReference(&m_pCollidingEntity);
    }
    bKnockedUpIntoAir = true;
    m_nPhysicalFlags2 &= ~1ULL;

    f32 vUpZ = car->m_matrix.up.z;
    CColModel* colModel = CModelInfo::ms_modelInfoPtrs[car->m_nModelIndex]->GetColModel();
    f32 minY = colModel->m_boundBox.m_vecMin.y;
    f32 maxY = colModel->m_boundBox.m_vecMax.y;
    f32 maxZ = colModel->m_boundBox.m_vecMax.z;
    f32 targetZ;
    f32 depth = maxY;
    if (vUpZ < -0.2f) {
        targetZ = car->m_matrix.pos.z + maxZ * car->m_matrix.at.z + minY * vUpZ;
        depth = maxY - minY;
    } else if (vUpZ > 0.1f) {
        targetZ = car->m_matrix.pos.z + maxZ * car->m_matrix.at.z + maxY * vUpZ;
        f32 dz = targetZ - m_matrix.pos.z;
        if (dz > 0.0f) {
            m_matrix.pos.z += dz * 0.5f;
            targetZ += (targetZ - m_matrix.pos.z) * 0.25f;
        }
    } else {
        targetZ = car->m_matrix.pos.z + maxZ * car->m_matrix.at.z;
    }

    const CVectorPad& vehSpeed = car->m_vecFrictionMoveSpeed;
    f32 vSpd = sqrtf(vehSpeed.x * vehSpeed.x + vehSpeed.y * vehSpeed.y +
                     vehSpeed.z * vehSpeed.z);
    f32 zLaunch = ((targetZ - m_matrix.pos.z) / (depth / vSpd)) *
                  (static_cast<f32>(static_cast<u8>(CGeneral::GetRandomNumber())) * 0.002f +
                   1.5f);

    CVectorPad impulse = vehSpeed;
    f32 impulseSq = impulse.x * impulse.x + impulse.y * impulse.y + impulse.z * impulse.z;
    if (impulseSq <= 0.0f) {
        impulse.x = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf(impulseSq);
        impulse.x *= inv;
        impulse.y *= inv;
        impulse.z *= inv;
    }
    f32 impulseScale = zLaunch * 0.2f;
    impulse.x *= impulseScale;
    impulse.y *= impulseScale;
    impulse.z *= impulseScale;
    if (hitSide == 1 || hitSide == 3) {
        zLaunch *= 1.5f;
    }
    impulse.z += zLaunch;
    SetFrictionMoveSpeed(impulse);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00214bc0);
#endif

#ifdef NON_MATCHING
void CPed::SetField78B() {
    m_nField78B = 2;
}

void ResetPedSubsystems() __asm__("FUN_00215160");
void ResetPedSubsystems() {
    CStreaming_RequestModelType2(0, 6);
    CStreaming_LoadAllRequestedModels(0);
}
#else
void FUN_00215150(u8* ped) {
    *(u8*)(ped + 0x78b) = 2;
}

void FUN_00215160(void) {
    CStreaming_RequestModelType2(0, 6);
    CStreaming_LoadAllRequestedModels(0);
}
#endif

#ifdef NON_MATCHING
void PedNoOp215188() __asm__("FUN_00215188");
void PedNoOp215188() {
}
#else
void FUN_00215188(void) {
}
#endif

#ifdef NON_MATCHING
void CPed::MoveToNearestPathNode() {
    CVectorPad pos = m_matrix.pos;
    s32 nodeIdx = FindNodeClosestToCoors(999999.9f, gThePaths, &pos, 1, 1, 0, 0, 0, 0);
    if (nodeIdx < 0) {
        return;
    }

    pos = m_matrix.pos;
    CVectorPad* foundPos = FUN_003a6868(&pos);
    if (foundPos == NULL) {
        return;
    }

    f32 dx = foundPos->x - m_matrix.pos.x;
    f32 dy = foundPos->y - m_matrix.pos.y;
    f32 dz = foundPos->z - m_matrix.pos.z;
    CPathNode* node = &gThePaths->m_pathNodes[nodeIdx];
    CVectorPad nodePos = node->GetPos();
    if (dx * dx + dy * dy + dz * dz < nodePos.MagnitudeSqr()) {
        CVectorPad newPos = *foundPos;
        FUN_00406ef8(&newPos, 0);
        m_matrix.SetTranslate(newPos.x, newPos.y, newPos.z);
        SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
        m_nPhysicalFlags2 &= ~1ULL;
        m_nField8AC = 1;
        m_nField8A8 = CTimer::GetTimeInMilliseconds() + 5000;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00215190);
#endif

#ifdef NON_MATCHING
void CPed::FadeOutSwimIncompatibleAnims(void* clump) {
    CAnimBlendAssociation* assoc =
        static_cast<CAnimBlendAssociation*>(AnimPlugin_GetAnimDataFirstWord(clump));
    while (assoc != NULL) {
        CAnimBlendAssociation* next = assoc->m_pNext;
        s16 animId = assoc->m_nAnimId;
        bool isMove = (animId >= 4 && animId <= 9) || animId == 2 || animId == 0x2c;
        if ((animId >= 0x1c && animId < 0x20) || animId == 0x98) {
            // These animations are unaffected by the ped's water state.
        } else if (isMove) {
            if (m_bIsInWater && !IsPlayer()) {
                assoc->m_fBlendDelta = -8.0f;
                assoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
            }
        } else if (animId >= 0xfa && animId <= 0x104) {
            if (!m_bIsInWater && !IsPlayer()) {
                assoc->m_fBlendDelta = -8.0f;
                assoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
            }
        } else {
            if (m_bIsInWater && (assoc->m_nFlags & 0x40000) == 0) {
                assoc->m_fBlendDelta = -1000.0f;
                assoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
            }
        }
        assoc = next;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_002153d0);
#endif

#ifdef NON_MATCHING
void CPed::ConvertAnimToSwim(void* clump, s32* group, s32* animId) {
    s32 mapped;
    switch (*animId) {
        case 2: mapped = 0xfb; break;
        case 4: mapped = 0xfc; break;
        case 5: mapped = 0xfd; break;
        case 6:
        case 0x2c: mapped = 0xfa; break;
        case 7: mapped = 0x100; break;
        case 8: mapped = 0xfe; break;
        case 9: mapped = 0xff; break;
        default: return;
    }
    *group = 0x3c;
    *animId = mapped;
}

void CPed::ConvertAnimFromSwim(void* clump, s32* group, s32* animId) {
    *group = IsPlayer() ? GetPedWeaponAnimGroup(this) : 0;
    s32 mapped;
    switch (*animId) {
        case 0xfa: mapped = 6; break;
        case 0xfb: mapped = 2; break;
        case 0xfc: mapped = 4; break;
        case 0xfd: mapped = 5; break;
        case 0xfe: *group = 0; mapped = 8; break;
        case 0xff: *group = 0; mapped = 9; break;
        case 0x100: mapped = 7; break;
        default: return;
    }
    *animId = mapped;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00215560);
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_002155f0);
#endif

#ifdef NON_MATCHING
void CPed::TranslateAnim(void* clump, s32* group, s32* animId) {
    if (m_bIsInWater) {
        ConvertAnimToSwim(clump, group, animId);
    }

    s32 curWeapon = m_Weapons[m_nActiveWeaponSlot].m_eWeaponType;
    if (m_nPedState == PED_FIGHT && (1UL << curWeapon & 1UL) != 0 && *animId == 6) {
        *group = 0;
        *animId = 0x2c;
    }
    if (!IsPlayer() && (1UL << curWeapon & 0xc30e00000UL) != 0 && *animId < 8 && *animId > 1) {
        *group = 0x21;
    }
    if (!IsPlayer() && m_nPedType != PEDTYPE_COP && (1UL << curWeapon & 0x80000UL) != 0 &&
        *animId == 6) {
        *group = 0x20;
    }
    if (IsPlayer() && *group == 0x12 && *animId == 0xd6 &&
        (curWeapon == 0x1a || curWeapon == 0x18)) {
        *group = 0x7a;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_002156c0);
#endif

#ifdef NON_MATCHING
CAnimBlendAssociation* CPed::BlendAnimation(f32 blendDelta, void* clump, s32 groupId, s32 animId) {
    s32 group = groupId;
    s32 anim = animId;
    FadeOutSwimIncompatibleAnims(clump);
    TranslateAnim(clump, &group, &anim);
    CAnimBlendAssociation* currentAnim = GetVehicleAnim();
    if (currentAnim != NULL &&
        (currentAnim->m_nAnimId != anim || currentAnim->m_nGroupId != group)) {
        SetVehicleAnim(NULL);
    }
    if (gAnimManager == NULL) {
        CAnimManager_Alloc();
    }
    return static_cast<CAnimBlendAssociation*>(
        CAnimManager_BlendAnimation(blendDelta, gAnimManager, clump, group, anim));
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_00215868);
#endif

#ifdef NON_MATCHING
CAnimBlendAssociation* CPed::AddAnimation(void* clump, s32 groupId, s32 animId) {
    s32 group = groupId;
    s32 anim = animId;
    FadeOutSwimIncompatibleAnims(clump);
    TranslateAnim(clump, &group, &anim);
    if (gAnimManager == NULL) {
        CAnimManager_Alloc();
    }
    return static_cast<CAnimBlendAssociation*>(
        FUN_00224fd0(gAnimManager, clump, group, anim));
}
#else
extern "C" void* FUN_00215928(u8* ped, void* clump, s32 group, s32 animId) {
    s32 g = group;
    s32 a = animId;
    CPed* pPed = reinterpret_cast<CPed*>(ped);
    pPed->FadeOutSwimIncompatibleAnims(clump);
    pPed->TranslateAnim(clump, &g, &a);
    if (gAnimManager == NULL) {
        CAnimManager_Alloc();
    }
    return FUN_00224fd0(gAnimManager, clump, g, a);
}
#endif

#ifdef NON_MATCHING
void* FUN_002159a8(u8* ped, void* clump, s32 animId) {
    s32 g = 0;
    s32 a = animId;
    reinterpret_cast<CPed*>(ped)->TranslateAnim(clump, &g, &a);
    return FUN_001787e8(clump, a);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_002159a8);
#endif

#ifdef NON_MATCHING
void CPed::FindClimbObstacle(CPedClimbData* data) {
    CColPoint colPoint;
    CVectorPad start, end, step;
    CEntity* hitEntity = NULL;

    f32 halfH = CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel()->m_boundSphere.m_fRadius * 0.5f;
    start = m_matrix.pos + m_matrix.at * halfH + m_matrix.up * 0.24f;
    step = m_matrix.up * 1.5f;
    end = start + step;
    if (CWorld::ProcessLineOfSight(&start, &end, &colPoint, &data->m_pEntity,
                                   1, 1, 0, 1, 0, 0, 0, 0, 0) != 1) {
        start = m_matrix.pos + m_matrix.up * 0.24f;
        end = start + step;
        if (CWorld::ProcessLineOfSight(&start, &end, &colPoint, &data->m_pEntity,
                                       1, 1, 0, 1, 0, 0, 0, 0, 0) != 1) {
            data->m_bFound = 0;
            return;
        }
    }

    CVectorPad dir = colPoint.m_vecPosition - start;
    f32 hSq = dir.x * dir.x + dir.y * dir.y;
    f32 lenSq = hSq + dir.z * dir.z;
    data->m_fDistance = sqrtf(hSq);
    if (lenSq <= 0.0f) {
        dir.x = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf(lenSq);
        dir.x *= inv;
        dir.y *= inv;
        dir.z *= inv;
    }

    CVectorPad normal;
    normal.x = colPoint.m_vecNormal.x;
    normal.y = colPoint.m_vecNormal.y;
    normal.z = 0.0f;
    f32 nLenSq = normal.x * normal.x + normal.y * normal.y;
    if (0.0f < nLenSq) {
        f32 inv = 1.0f / sqrtf(nLenSq);
        normal.x *= inv;
        normal.y *= inv;
    } else {
        normal.x = 1.0f;
        normal.y = 0.0f;
    }

    f32 thresh = (0.0f < normal.y * dir.x + (-normal.x) * dir.y) ? 0.88f : 0.939f;
    if (thresh < -normal.x * dir.x + -normal.y * dir.y) {
        CVectorPad up2 = m_matrix.at * 2.0f;
        CVectorPad top = start + up2;
        if (CWorld::GetIsLineOfSightClear(&start, &top, 1, 1, 0, 1, 0, 0) != 1) {
            data->m_bFound = 0;
            return;
        }
        f32 adv = data->m_fDistance + 0.1f;
        CVectorPad p1 = start + m_matrix.up * adv;
        CVectorPad p2 = p1 + up2;
        if (CWorld::ProcessVerticalLine(p1.z, &p2, &colPoint, &hitEntity,
                                        1, 1, 0, 1, 0, 0, NULL, 0) == 1) {
            if ((hitEntity == NULL || !hitEntity->IsVehicle()) &&
                colPoint.m_vecNormal.z < 0.866f) {
                data->m_bFound = 0;
                return;
            }
            data->m_vecPos = colPoint.m_vecPosition;
            data->m_vecPos.x -= m_matrix.up.x * 0.1f;
            data->m_vecPos.y -= m_matrix.up.y * 0.1f;
            data->m_vecPos.z -= m_matrix.up.z * 0.1f;
            data->m_bFound = 1;
            return;
        }
    }
    data->m_bFound = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped3", FUN_002159e8);
#endif
