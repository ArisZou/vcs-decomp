#include "common.h"
#include "CPhysical.h"
#include "CPed.h"
#include "CAutomobile.h"
#include "CBike.h"
#include "CObject.h"
#include "CModelInfo.h"
#include "CPathFind.h"
#include "CSpecialCarEntity.h"
#include "CPlayerInfo.h"
#include "CCamera.h"
#include "CShadows.h"
#include "CWorld.h"
#include "CTimer.h"
#include "CTimeCycle.h"
#include "General.h"
#include "CPad.h"
#include <math.h>

// Layout of the global pointed to by D_00481960.
struct CPedAnimGroupStorage {
    u8 m_pad00[0x08];
    CPedAnimGroupInfo* m_pGroups; // 0x08..0x0B
};

extern "C" {
    void* AnimPlugin_GetAnimDataFirstWord(void* clump) __asm__("FUN_001566e0");
    s32 IsPedPlayer(void* ped) __asm__("FUN_0020c310");
    void CEntity_PruneReferences(void* ent) __asm__("FUN_0036d5e8");
    s32 CVisibilityPlugins_GetClumpAlpha(void* clump) __asm__("FUN_0036ed68");
    void CleanupPedAnimAssocs(void* ped) __asm__("FUN_00219c00");
    void CVisibilityPlugins_SetClumpAlpha(void* clump, s32 alpha) __asm__("FUN_0036ed60");
    void FUN_001eeeb8(void* ped);
    void FUN_001f3390(void* ped);
    void FUN_00174858(void* ped);
    void TriggerPedEntityAction(void* ped) __asm__("FUN_002197b0");
    void FUN_003cd5c0(void* unk, void* ped, void* out);
    s32 FUN_00124c20(void* unk, void* ped, void* out);
    void FrontendWidgetAnim_UpdateFrame(void* unk, void* out, void* ped) __asm__("FUN_003cd208");
    void FUN_0014f420(void* ped);
    void CPed_SetLookFlag(void* ped, void* target, u64 run, s32 force, s32 forceDead) __asm__("FUN_001f0d68");
    void CPed_SetLookTimer(u8* ped, s32 time) __asm__("FUN_00203a70");
    void CPed_RemoveWeaponModel(u8* ped, s32 modelIdx) __asm__("FUN_001ffc90");
    s32 CPed_GiveWeapon(u8* ped, s32 weaponType, s32 ammo, s32 flag) __asm__("FUN_001ffe90");
    s32 FUN_00200148(u8* ped, s32 weaponType);
    void CPed_SetWeaponSlot(CPed* ped, s32 slot) __asm__("FUN_00200168");
    void CPed_ResetPedState(u8* ped) __asm__("FUN_00201ef0");
    s32 FUN_00202d28(u8* ped);
    void FUN_001ffb20(u8* ped, s32 modelIdx);
    s32 FUN_00292b00(void* cut);
    s32 CShadows_StoreStaticShadow(f32 frontX, f32 frontY, f32 sideX, f32 sideY, f32 zDist, f32 scale, f32 drawDist, f32 unk8,
                     u32 id, u8 type, void* texture, CVectorPad* pos, s16 intensity, u8 red, u8 green, u8 blue,
                     s32 temp, f32 upDist, f32 unk19) __asm__("FUN_003899b0");
    void CShadows_AddPermanentShadow(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, s32 g, void* h, void* pos, s32 r, s32 g2, s32 b2, s32 a2, s32 life) __asm__("FUN_003898e8");
    s32 FUN_00174838(void* ped);
    void CPhysical_ProcessControl(void* phys) __asm__("FUN_00348988");
    s32 FUN_0034a220(void* phys);
    void SetFrictionMoveSpeed(void* phys, void* vec) __asm__("FUN_003562c0");
    void DestroyRwMatrix(void* rwMatrix) __asm__("FUN_002c04c8");
    void UpdatePedSafePositions(void* ped) __asm__("FUN_00219898");
    void CPed_SetDie(f32 blend, f32 unk, void* ped, s32 animId, s32 flag) __asm__("FUN_0020a3b8");
    void* GetPedAttractorManager(void) __asm__("FUN_003fe718");
    s32 CPedAttractorManager_IsInQueue(void* mgr, void* ped, s32 a) __asm__("FUN_00400370");
    void CPed_SetWaitState(void* ped, s32 a, void* b, s32 c, s32 d) __asm__("FUN_0020ed50");
    f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648");
    f32 NormaliseAngle(f32 angle) __asm__("FUN_00369178");
    s32 FUN_002118b0(void* ped, void* ent, ...);
    void FUN_00212290(void* ped);
    void* CPed_GetAnimAssociation(void* ped, void* clump, s32 animId) __asm__("FUN_002159a8");
    void CPed_SetFleePos(void* ped, void* pos, s32 time) __asm__("FUN_00205a68");
    void CEntity_RegisterReference(void* ent, void* refPtr) __asm__("FUN_0036d480");
    void CleanUpOldReference(void* ent, void* refPtr) __asm__("FUN_0036d4f8");
    void FUN_00205df8(void* ped);
    s32 FindNodeClosestToCoors(f32 dist, void* paths, void* pos, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) __asm__("FUN_00268880");
    void CPed_GetSeekPosition(void* outPos, void* ped) __asm__("FUN_002189e0");
    void SetPedNextPathNode(void* ped, void* node) __asm__("FUN_002186b0");
    void FUN_00218bc8(void* outPos, void* ped);
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    void GetPedCurrentPathNode2D(void* outPos, void* ped) __asm__("FUN_00218c20");
    void CPed_Say(void* ped, s32 soundId) __asm__("FUN_00174a90");
    void ClearNextPathNode(void* ped) __asm__("FUN_00218750");
    void CPed_InflictDamage(f32 dmg, void* ped, void* attacker, s32 type, s32 b, s32 c, s32 d) __asm__("FUN_001d7940");
    void DMAudio_PlayOneShot(f32 unk, f32 vol, void* audio, s32 audioId, s32 soundId) __asm__("FUN_002fa458");
    void FUN_001da320(f32 speed, void* ped, void* veh);
    void FUN_00209908(void* ped, void* veh, s32 a);
    void FUN_00215190(void* ped);
    CSpecialCarAttachmentData* FUN_0038e9f8(CSpecialCarAttachment* obj, void* pos, void* out);
    void* GetFleeFrom(void* ped) __asm__("FUN_00218a48");
    void CPed_SetFlee(void* ped, void* ent, s32 time) __asm__("FUN_00205c20");
    void SetMoveState(void* ped, ...) __asm__("FUN_001ef918");
    void FUN_001d9268(void* ped, void* other);
    s32 CWorld_ProcessVerticalLine(f32 z, void* pos, void* colPoint, void* hitEnt, s32 b1, s32 b2, s32 b3, s32 b4, s32 b5, s32 seeThrough, void* poly, s32 ignore) __asm__("FUN_001921a0");
    void* GetPad(s32 padIdx) __asm__("FUN_002852a8");
    s32 FUN_00286050(void* pad);
    s32 FUN_00285690(void* pad);
    s32 FUN_002857e8(void* pad);
    f32 GameCos(f32 angle) __asm__("FUN_0044a0e0");
    f32 GameSin(f32 angle) __asm__("FUN_0044a2d0");
    void SetPedState(void* ped, s32 state) __asm__("FUN_00219340");
    s32 FloatToInt(f32 v) __asm__("FUN_0030c984");
    void CPhysical_ApplyMoveForce(f32 x, f32 y, f32 z, void* phys) __asm__("FUN_00347d20");
    void CPlaceable_SetPosn(f32 x, f32 y, f32 z, void* ped) __asm__("FUN_00472688");
    void ProcessDuck(void* ped) __asm__("FUN_0030a318");
    void SetPedObjectiveWithTarget(void* ped, s32 obj, ...) __asm__("FUN_003bb670");
    void FUN_001f2f40(void* ped);
    void CPed_SetWanderPath(void* ped, s32 a) __asm__("FUN_00206568");
    f32 PowF(f32 x, f32 y) __asm__("FUN_0044aa28");
    void FUN_0020a818(void* ped);
    void FUN_001f1d38(void* ped);
    void FUN_001f2df0(void* ped);
    void FUN_001f25f0(void* ped);
    void FUN_001aab38(void* ped);
    void FUN_003bc9a8(void* ped);
    u8* GetWeaponInfoForType(s32 weaponType) __asm__("FUN_00407120");
    s32 WeaponInfoHasFlag(void* info, s32 flag) __asm__("FUN_00476098");
    void FUN_001f1610(void* ped);
    void FUN_001f1438(void* ped);
    void FUN_001f0f08(void* ped);
    void FUN_001f1258(void* ped);
    void FUN_0020f638(void* ped);
    void FUN_001d47b8(void* ped);
    void FUN_00206878(void* ped);
    void GetPedFleePosition(void* outPos, void* ped) __asm__("FUN_00218a98");
    void FUN_002097e8(void* ped);
    void FUN_001d26c8(void* ped);
    void* FUN_001f4a60(void* ped);
    s32 FUN_001d5878(void* ent, void* ped, void* unk);
    void CPed_ReactToAttack(void* target, void* ped) __asm__("FUN_002201a0");
    void FUN_0020ab58(void* ped);
    s32 CPed_IsFacingEntity(f32 angle, void* ent1, void* ent2) __asm__("FUN_002fce00");
    void CPed_ReactToPointGun(void* ent, void* ped) __asm__("FUN_0021fb38");
    void FUN_001d06a0(void* ped);
    void FUN_0020b558(void* ped);
    void ProcessEnterCarAsDriver(void* ped) __asm__("FUN_0030a7d0");
    void FUN_00210d58(void* ped);
    void FUN_001d6f20(void* ped);
    void CPed_SetLastPedState(void* ped, s32 unk) __asm__("FUN_002190c0");
    void CFire_Extinguish(void* ptr) __asm__("FUN_002be8d0");
    void FUN_0020b280(void* ped);
    void FUN_00212030(void* ped);
    void QuitEnteringCar(void* ped) __asm__("FUN_003021c0");
    void SetInVehicle(void* ped, s32 unk) __asm__("FUN_00219cb8");
    void FUN_001dd4b0(void* ped);
    void FUN_0020d7f0(void* ped);
    void FUN_0020d9b8(void* ped);
    void* FindPlayerPed(void) __asm__("FUN_0024a430");
    void* CPed_AddAnimation(void* ped, void* clump, s32 groupId, s32 animId) __asm__("FUN_00215928");
    void FUN_00214a90(void* ped, s32 a, s32 b);
    void FUN_00300b88(void* ped);
    void FUN_001f4a70(void* ped);
    s32 IsPedInVehicle(void* ped) __asm__("FUN_00219d50");
    s32 IsVehicleAllowed(void* veh) __asm__("FUN_003e9840");
    void FUN_00211868(void* ped, void* target);
    void FUN_00123b78(void* unk, void* ped, void* out);
    s32 CCollision_IsStoredPolyStillValidVerticalLine(f32 z, void* pos, void* colPoint, void* unk) __asm__("FUN_002b8d00");
    s32 FUN_00125f78(void* unk);
    s32 CCollision_ProcessVerticalLine(void* pos, void* ent, void* colModel, void* colPoint, void* unk1, s32 a, s32 b, void* unk2) __asm__("FUN_002b8508");
    s32 CSurfaceTable_IsSoftLanding(u8 surface) __asm__("FUN_0036c650");
    s32 CCollision_ProcessColModels(void* ent1, void* col1, void* ent2, void* col2, void* colPoint, s32 a, s32 b) __asm__("FUN_002b8ed0");
    void FUN_0034a930(void* phys1, void* phys2);
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    void CParticle_AddParticleColor(f32 size, s32 type, void* pos, void* dir, s32 a, void* rgba, s32 b, s32 c, s32 d) __asm__("FUN_001e9078");
    void* GetAnimHierarchyFromSkinClump(void* clump) __asm__("FUN_0019b478");
    s32 RpHAnimIDGetIndex(void* hier, s32 id) __asm__("FUN_0024e880");
    s32 RpHAnimHierarchyGetMatrixArray(void* hier) __asm__("FUN_0024e878");
    void TransformPoints4f(void* out, void* in, s32 count, void* mat) __asm__("FUN_00175338");
    s32 CSurfaceTable_GetAdhesionGroup(u8 surface) __asm__("FUN_0036c558");
    s32 CCullZones_CamNoRain(void) __asm__("FUN_0040d478");
    s32 CCullZones_PlayerNoRain(void) __asm__("FUN_0040d490");
    void SetRGBA(void* rgba, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_003287d8");
    void* CPed_GetSeekTarget(void* ped) __asm__("FUN_00218990");
    void SetFollowPath(f32 a, void* ped, void* pos, s32 b, void* ent, s32 c, s32 d) __asm__("FUN_002071a0");
    CEntity* CWorld_TestSphereAgainstWorld(f32 r, void* pos, void* ignore, s32 b1, s32 b2, s32 b3, s32 b4, s32 b5, s32 b6) __asm__("FUN_00197908");
    void CPed_RestorePreviousState(void* ped) __asm__("FUN_00392f10");
    void CPed_RestorePreviousObjective(void* ped) __asm__("FUN_003bc8f8");
    s32 CWorld_GetIsLineOfSightClear(void* pos1, void* pos2, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) __asm__("FUN_0018fc88");
    void FUN_0027a2a8(void* ped);
    void CPed_SetMyVehicle(void* ped, s32 unk) __asm__("FUN_002195d8");
    s32 CPed_IsGangMember(void* ped) __asm__("FUN_0020c320");
    s64 Mul64(u32 a, s32 b) __asm__("FUN_00443bc8");
    void SetPedInObjective(void* ped, void* target) __asm__("FUN_00219078");
    s32 CTheScripts_IsPlayerOnAMission(void) __asm__("FUN_00255da8");
    void CPed_ClearObjective(void* ped) __asm__("FUN_003bc778");
    void CPed_SetObjectiveTimer(void* ped, s32 time) __asm__("FUN_003bb3d8");
    s32 IsPedInVehicleTaskState(void* ped) __asm__("FUN_00219cc0");
    void CPed_RestartNonPartialAnims(void* ped) __asm__("FUN_001eff60");
    void CPed_SetVehicleAnim(void* ped, s32 a) __asm__("FUN_00219418");
    void FUN_002fcc80(void* out, void* veh, s32 door);
    void FUN_003e8f50(void* veh);
    s32 CVehicle_IsLawEnforcementVehicle(void* veh) __asm__("FUN_003ea160");
    void CVehicle_ChangeLawEnforcerState(void* veh, s32 a) __asm__("FUN_003ea0e0");
    void CVehicle_RemovePassenger(void* veh, void* ped) __asm__("FUN_003e8ab8");
    s32 CVehicle_IsUpsideDown(void* veh) __asm__("FUN_003e9878");
    s32 FUN_003e98c8(void* veh);
    s32 IsPointWithinAnyGarage(void* pos) __asm__("FUN_0025da50");
    void FUN_001b9420(void* ptr);
    void FUN_001eff08(void* ped);
    void* RpAnimBlendClumpGetAssociation(void* clump, s32 animId) __asm__("FUN_001787e8");
    void FUN_00215150(void* ped);
    void* CPed_BlendAnimation(f32 blendDelta, void* ped, void* clump, s32 groupId, s32 animId) __asm__("FUN_00215868");
    void CAutomobile_RemoveOccupant(void* veh, s32 a, s32 b, void* ped, s32 c) __asm__("FUN_003f0a58");
    void FUN_0018ecd0(void* assoc, void* cb, void* data);
    void SetCarInObjective(void* ped, void* veh) __asm__("FUN_00219688");
    void FUN_003e8c40(void* veh, void* ped);
    void CVehicle_SetDriver(void* veh, void* driver) __asm__("FUN_003f3918");
    void ClearAdrenaline(void* ped) __asm__("FUN_00238038");
    void CCarCtrl_RegisterVehicleOfInterest(void* veh) __asm__("FUN_0043b370");
    void FUN_00356288(f32 x, f32 y, f32 z, void* phys);
    void FUN_001b9400(void* ptr);
    void* CPed_GetVehicleAnim(void* ped) __asm__("FUN_00219438");
    void* CVehicle_GetPassenger(void* veh, s32 idx) __asm__("FUN_003f3968");
    void FUN_003e8930(void* veh, void* ped, s32 a);
    void FUN_003e87c0(void* veh, void* ped);
    void CCarCtrl_JoinCarWithRoadSystem(void* veh) __asm__("FUN_0043b580");
    void SetBusDoorTimer(void* veh, s32 a, s32 b) __asm__("FUN_0014fda8");
    void SetPedObjective(void* ped, s32 a) __asm__("FUN_003bb4e0");
    void SetPedInCarAnims(void* ped, void* veh, s32 isDriver) __asm__("FUN_0030aac8");
    s32 CCarCtrl_IsThisVehicleOnTheCarsToKeepList(void* veh) __asm__("FUN_0043b4a0");
    void CEventList_RegisterEvent(s32 a, s32 b, void* veh, void* ped, s32 time) __asm__("FUN_002792c0");
    s32 CStreaming_HasModelLoaded(s32 id) __asm__("FUN_003cba78");
    void CStreaming_RequestModel(s32 id, s32 flags, void* unk) __asm__("FUN_003cb900");
    void CStreaming_LoadAllRequestedModels(s32 a) __asm__("FUN_003cba50");
    void FUN_00476968(const char* fmt, ...);
    void CBaseModelInfo_AddRef(void* modelInfo) __asm__("FUN_001ceb00");
    void* WaterLevel_GetRenderNodeModelInfo(void* atomic) __asm__("FUN_0036da30");
    void CBaseModelInfo_RemoveRef(void* modelInfo) __asm__("FUN_001ceb28");
    void FUN_0039fae8(void* atomic);
    void FUN_001b4a10(void* frame);
    void CWeapon_Reload(void* weapon) __asm__("FUN_002cdfb0");
    void CWeapon_Shutdown(void* weapon) __asm__("FUN_002c0ec0");
    void CWeapon_Initialise(void* weapon, s32 type, s32 ammo) __asm__("FUN_002c0dc0");
    void* CPlayerPed_GetPlayerInfoForThisPlayerPed(void* ped) __asm__("FUN_00237fb0");
    s32 CDarkel_FrenzyOnGoing(void) __asm__("FUN_002a9e08");
    void FUN_0038ad60(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, void* ent);
    void CEntity_UpdateRpHAnim(void* ent) __asm__("FUN_003c3250");
    s32 ApplyWindSources(void* pos, void* out1, void* out2) __asm__("FUN_002d1f38");
    s32 FUN_003a8270(s32 id);
    void FUN_002c04e8(void* mat, void* scale, s32 a);
    void ZeroMemory(void* dst, s32 val, s32 size) __asm__("FUN_0045cfb8");
    void CParticle_AddParticle(f32 size, s32 type, void* pos, void* dir, s32 a, void* rgba, s32 b, s32 c, s32 d) __asm__("FUN_001e9040");
    void* FindPlayerSpeed(void) __asm__("FUN_0024a238");
    s32 FUN_001d8d78(f32 a, void* ped);
    void ApplyVehicleMaterialColours(void* modelInfo, void* nodes) __asm__("FUN_00329630");
    void CEntity_Render(void* ent) __asm__("FUN_003c3e58");
    void RwFrameUpdateObjects(void* frame) __asm__("FUN_001b4688");
    void AtomicDefaultRenderCallBack(void) __asm__("FUN_0039ec18");
    void CPed_ClearPointGunAt(void* ped) __asm__("FUN_001d0820");
    void CPed_GetPositionToOpenCarDoor(void* out, void* veh, s32 door, void* ped) __asm__("FUN_00303800");
    void CPed_ClearLookFlag(void* ped) __asm__("FUN_001f0e48");
    void CPed_ClearAimFlag(void* ped) __asm__("FUN_001f13d0");
    void FUN_00392e68(void* ped);
    void CAnimBlendAssociation_SetCurrentTime(f32 time, void* assoc) __asm__("FUN_0018eb70");
    void* RpAnimBlendClumpGetFirstAssociation(void* clump, s32 flags) __asm__("FUN_00178828");
    void CPed_ResetAimState(void* ped) __asm__("FUN_001d1930");
    void CAnimManager_Alloc(void) __asm__("FUN_0046fe00");
    u8* FUN_00224f98(void* animMgr, s32 groupId, s32 animId);
    void FUN_001786f8(f32 delta, void* clump, s32 flags, s32 mask);
    void CAnimBlendAssociation_SetFinishCallback(void* assoc, void* cb, void* data) __asm__("FUN_0018ece8");
    void* FUN_00406e88(void* pos);
    s32 FUN_001f1698(void* ped);
    void CPed_ResetPathNodes(void* ped) __asm__("FUN_002097b8");
    void SetPedMoveSpeedRatio(f32 dist, void* ped) __asm__("FUN_00218400");
    void SetPedSeekPos(void* ped, const void* pos) __asm__("FUN_00218500");
    void CPed_SetTaskTargetEntity(void* ped, void* target) __asm__("FUN_00218478");
    s32 FUN_0017b800(void* ik);
    f32 FUN_0017bb18(void* ik);
    s32 IsPedPathFinished(void* ped) __asm__("FUN_00218f98");
    u32 GetPedPathNodeTimer(void* ped) __asm__("FUN_002188e8");
    void DoPathSearch(f32 dist, void* paths, s32 a, void* pos1, s32 b, void* pos2, void* out1, void* out2, s32 c) __asm__("FUN_00266e80");
    void SetPedPathNodeTimer(void* ped, s32 time) __asm__("FUN_002188e0");
    void SetPedTaskFlag22(void* ped) __asm__("FUN_00218ff0");
    s32 IsPedWithinEntityDropHeight(void* ped, void* player) __asm__("FUN_0021a158");
    void* FUN_00206fd0(void* ped);
    void FUN_004727f0(void* colLine);
    void* FrontendEffect_Reset(void* effect) __asm__("FUN_003cf618");
    void* FUN_001e3498(void* vec);
    void FrontendEffect_SyncFromEntity(void* unk) __asm__("FUN_003cf8a8");
    void ClampPosZToPlayer(void* pos, void* out) __asm__("FUN_0040d678");
    void FUN_00472790(void* dst, void* src);
    void FUN_0017c700(void* out, void* ped, void* pos);
    void FUN_0017de38(void* out, void* in, s32 a);
    void* FUN_00396e60(void* unk);
    void FrontendEffect_GetPosition(void* out, void* unk) __asm__("FUN_003cfa80");
    void FUN_00396ec0(void* a, void* b, void* c, s32 d, s32 e);
    void ClipSegmentToArea(void* out, void* p1, void* p2, void* p3, void* p4) __asm__("FUN_0019b718");
    u32 CPool_GetPedIndex(void* pool, void* ptr) __asm__("FUN_004701b8");
    s32 FUN_001c9f50(void* unk, void* ped);
    void FrontendEffect_Destroy(void* unk, s32 a) __asm__("FUN_003cf9d8");
    s32 CPed_HasNextPathNode(void* ped) __asm__("FUN_00218758");
    s32 CWorld_ProcessLineOfSight(void* p1, void* p2, void* colPoint, void* hitEnt, s32 b1, s32 b2, s32 b3, s32 b4, ...) __asm__("FUN_001908c0");
    void FUN_001ef928(void* ped, s32 a);
    void IncrementPedTemper(void* ped, s32 a, ...) __asm__("FUN_00237ff8");
    extern u8 func_001FDB98[];
    void FUN_00306680(void* assoc, void* data);
    void D_00306010(void* assoc, void* data);
    void FUN_001ffd88(u8* ped);
    void CPed_SetCurrentWeapon(u8* ped, s32 weaponType) __asm__("FUN_00200238");
    void FUN_002004b8(u8* ped);
    void FUN_002005c8(u8* ped);
    void FUN_00201fd0(u8* ped);
    void FUN_002021b8(u8* ped);
    void CPed_SetFall(u8* ped, s32 time, s32 animId, s8 force) __asm__("FUN_002022f0");
    void FUN_002026f0(u8* ped);
    void FUN_00202808(u8* ped);
    bool FUN_00202ad0(u8* ped);
    void FUN_00202c68(u8* ped);
    bool CPed_Look(u8* ped) __asm__("FUN_00203e30");
    void FUN_002045b0(u8* ped);
    void FUN_00204620(f32 dist, u8* ped, s32* moveState);
    u32 CPed_GetLocalDirectionOffset(u8* ped, f32* dir) __asm__("FUN_001fbbf0");
    void FUN_001fbc10(u8* ped, void* ent);
}

extern u8* gModelInfo __asm__("D_00481960");
extern u8** ms_modelInfoPtrs __asm__("D_00486518");
extern s32 D_00486D90;
extern s32 D_00486D94;
extern f32 D_00486DA4;
extern f32 D_00486DA8;
extern f32 D_00486DAC;
extern f32 D_00486DC0;
extern f32 D_00486DC4;
extern f32 D_00486DC8;
extern s32 D_00486DCC;
extern s32 D_00486DD0;
extern CPathFind* gThePaths __asm__("D_00487490");
extern void* ms_pPedPool __asm__("D_00487A94");
extern void* gpShadowPedTex __asm__("D_0048916C");
extern void* gpBloodPoolTex __asm__("D_00489190");
extern void* gpFootprintTex __asm__("D_00489194");
extern s32 CGame_nastyGame __asm__("D_00489F80");
extern u8* gpModelIndices __asm__("D_0048A040");
extern s32 D_0048A4C0[];
extern s32 CPed_bUseNewPathFinding __asm__("D_0048A638");
extern s32 CCarCtrl_NumRandomCars __asm__("D_0048A96C");
extern s32 CCarCtrl_NumParkedCars __asm__("D_0048A978");
extern s32 CCarCtrl_NumAmbulancesOnDuty __asm__("D_0048A980");
extern s32 CCarCtrl_NumFiretrucksOnDuty __asm__("D_0048A984");
extern void* gAnimManager __asm__("D_0048F048");
extern u8 D_00491E78;
extern u8 D_004ABBD8;
extern const char D_004ABBE0[];
extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern s32 ms_numModelInfos __asm__("D_004CD10C");
extern f32 ms_fTimeStep __asm__("D_004CD110");
extern u32 m_FrameCounter __asm__("D_004CD124");
extern u8 PlayerInFocus __asm__("D_004CD128");
extern u8 bForceProcessControl __asm__("D_004CD140");
extern f32 Rain __asm__("D_004CD144");
extern s32 CWorld_pIgnoreEntity __asm__("D_004CD184");
extern u8* CPedStats_ms_apPedStats __asm__("D_004CD320");
extern s32 WeaponType __asm__("D_004CD324");
extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
extern u8 CPlayerInfo_m_nMoney[] __asm__("D_004E49CC");
extern u8 D_004E49E0[];
extern u8 D_004E49E4[];
extern u8 D_004E49E8[];
extern u8 D_004E49EC[];
extern f32 CPed_ms_vec2DFleePosition[2] __asm__("D_004FE998");
extern CColPoint D_004FE9B0;
extern f32 D_004FF1B0;
extern f32 D_004FF1B4;
extern f32 D_004FF1B8;
extern u8 AudioManager __asm__("D_00514A90");
extern u8 DMAudio __asm__("D_00520D60");
extern f32 TheCamera_m_matrix_pos_x __asm__("D_006F4500");
extern f32 TheCamera_m_matrix_pos_y __asm__("D_006F4504");
extern f32 TheCamera_m_matrix_pos_z __asm__("D_006F4508");
extern u16 TheCamera_ActiveCam __asm__("D_006F4520");
extern u8 TheCamera_Cams[] __asm__("D_006F4540");
extern f32 TheCamera_LODDistMultiplier __asm__("D_006F4CAC");
extern f32 TheCamera_Orientation __asm__("D_006F4CB8");
extern f32 D_006F4CF8;
extern u8 func_00470C20[];

// 0x001f4bf0
#ifdef NON_MATCHING
void CPed::ProcessControl() {
    bool checkWidget = false;
    bool playerSuffersSound = false;
    u8* const selfBytes = reinterpret_cast<u8*>(this);

    AnimPlugin_GetAnimDataFirstWord(m_pRwObject);
    m_nPedFlags2 &= ~0x8000ULL;
    if (IsPedPlayer() == 0) {
        checkWidget = m_nPedState != PED_DRIVING;
    }

    u32 widgetState[5];
    widgetState[0] = 0;
    widgetState[1] = 0;
    widgetState[2] = 0;
    widgetState[3] = 0;
    widgetState[4] = 0;

    if (m_nField8AC != 0 && m_nField8A8 < m_snTimeInMilliseconds && m_nPedState == 1) {
        m_nField8AC = 0;
        m_nPhysicalFlags2 |= 1ULL;
    }
    if ((((u32)m_nRandomSeed + m_FrameCounter) & 0x1F) == 0) {
        CEntity_PruneReferences(this);
    }

    s32 alpha = CVisibilityPlugins_GetClumpAlpha(m_pRwObject);
    s32 newAlpha;
    if ((m_nPedFlags0 & 0x8000000000000000ULL) != 0) {
        newAlpha = alpha - 8;
        CleanupPedAnimAssocs(this);
        if (newAlpha < 0) {
            newAlpha = 0;
            FlagToDestroyWhenNextProcessed();
        }
    } else {
        newAlpha = alpha;
        if (alpha < 0xFF) {
            newAlpha = alpha + 0x10;
            if (newAlpha > 0xFF) {
                newAlpha = 0xFF;
            }
        }
    }
    CVisibilityPlugins_SetClumpAlpha(m_pRwObject, newAlpha);
    m_nPedFlags0 &= ~0x800000ULL;
    m_nPedFlags &= ~0x400000000000ULL;
    FUN_001eeeb8(this);
    ProcessBuoyancy();
    if (m_nPedState == 0x41) {
        FUN_00174858(this);
        return;
    }

    TriggerPedEntityAction(this);
    typedef void* (*GetHostInfoFn)(CPed*);
    void* hostInfo = reinterpret_cast<GetHostInfoFn*>(m_vtable)[0x78 / 4](this);
    typedef void (*HostUpdateFn)(void*);
    void** hostVtable = *reinterpret_cast<void***>(hostInfo);
    reinterpret_cast<HostUpdateFn*>(hostVtable)[0x18 / 4](hostInfo);

    if (checkWidget) {
        void* widget = &m_sub7E0;
        FUN_003cd5c0(widget, this, widgetState);
        if (FUN_00124c20(widget, this, widgetState) != 0) {
            m_nWidgetAnimIndex = 0xFF;
        }
        FrontendWidgetAnim_UpdateFrame(widget, widgetState, this);
    }

    if (m_nPedState == PED_DEAD) {
        FUN_0014f420(this);
        if (CGame_nastyGame != 0 && !m_bIsInWater) {
            f32 checkRadius = 0.0f;
            u32 deadTime = m_snTimeInMilliseconds - m_nDeathTime;
            if (deadTime >= 2000) {
                if (deadTime < 7000) {
                    checkRadius = (f32)(deadTime - 2000) * 0.00015f;
                } else {
                    checkRadius = 0.75000006f;
                }
            }
            for (u32 i = 0; i < m_nNumNearPeds; i = (i + 1) & 0xFFFF) {
                CPed* nearPed = m_apNearPeds[i];
                if (nearPed->m_nPedState != 0x39 && nearPed->m_nPedState != PED_DEAD) {
                    f32 dx = nearPed->m_matrix.pos.x - m_matrix.pos.x;
                    f32 dy = nearPed->m_matrix.pos.y - m_matrix.pos.y;
                    f32 dz = nearPed->m_matrix.pos.z - m_matrix.pos.z;
                    if (dx * dx + dy * dy + dz * dz < checkRadius * checkRadius) {
                        nearPed->m_nDeathTime = 200;
                        nearPed->m_nPedFlags2 = (nearPed->m_nPedFlags2 & ~0x3000ULL) | 0x1000ULL;
                        if (nearPed->IsPlayer() != 0 && (nearPed->m_nPedFlags0 & 0x10) == 0 &&
                            nearPed->m_nPedState != 0x10 && nearPed->m_nPedState != 0x11) {
                            s16 camMode = TheCamera.Cams[TheCamera.ActiveCam].Mode;
                            if (camMode != 7 && camMode != 0x2E && camMode != 0x2F && camMode != 8 &&
                                camMode != 0x22 && camMode != 0x10 && camMode != 0x2D &&
                                TheCamera.Cams[TheCamera.ActiveCam].GetWeaponFirstPersonOn() == 0) {
                                CPed_SetLookFlag(nearPed, this, 1, 0, 0);
                                CPed_SetLookTimer(reinterpret_cast<u8*>(nearPed), 500);
                            }
                        }
                    }
                }
            }
            if (deadTime > 2000) {
                CVectorPad bloodPos = m_matrix.pos;
                u32 dt = deadTime - 2000;
                if (dt < 5000) {
                    CShadows_StoreStaticShadow((f32)dt * 0.00015f, 0.0f, 0.0f, (f32)dt * -0.00015f, 4.0f, 1.0f,
                                 40.0f, 0.0f, reinterpret_cast<u32>(this) + 17, 1, gpBloodPoolTex,
                                 &bloodPos, 0xFF, 0xFF, 0, 0, 0, 0.0f, 0.0f);
                } else if ((m_nFlags6F0 & 0x100000000ULL) == 0) {
                    CShadows_AddPermanentShadow(0.75000006f, 0.0f, 0.0f, -0.75000006f, 4.0f, 1.0f, 1,
                                 gpBloodPoolTex, &bloodPos, 0xFF, 0xFF, 0, 0, 40000);
                    m_nFlags6F0 |= 0x100000000ULL;
                }
            }
        }
        if (FUN_00174838(this) != 0) {
            FUN_00174858(this);
        }
        if (m_bIsInWater) {
            m_nPedFlags0 &= ~3ULL;
            CPhysical_ProcessControl(this);
            return;
        }
        if (FUN_0034a220(this) != 0) {
            return;
        }
        if (m_pMyVehicle != NULL) {
            return;
        }

        CMatrix savedMatrix;
        savedMatrix = m_matrix;
        volatile u64 stackFlags = 0;
        volatile f32 stackValue = 0.0f;
        stackFlags &= ~1ULL;
        stackValue = 0.0f;

        CVectorPad moveSpeed;
        moveSpeed.x = 0.0f;
        moveSpeed.y = 0.0f;
        moveSpeed.z = m_vecFrictionMoveSpeed.z;
        moveSpeed.pad = 0.0f;

        m_nFlags = (m_nFlags & 0xFFFFFFFDFFFD2DFFULL) | 0x200ULL;
        ::SetFrictionMoveSpeed(this, &moveSpeed);
        ApplyMoveSpeed();
        if (FUN_0034a220(this) != 0) {
            m_matrix = savedMatrix;
            UpdateRW();
        }
        m_nFlags = (m_nFlags & 0xFFFFFFFFFFFF3DFFULL) | 0x8000ULL;
        CPhysical_ProcessControl(this);
        if ((stackFlags & 1) != 0 && stackValue != 0.0f) {
            DestroyRwMatrix(NULL);
        }
        return;
    }

    UpdatePedSafePositions(this);
    m_nPedFlags0 &= ~2ULL;
    if ((m_nPedFlags0 & 1) != 0 && bForceProcessControl == 0 && m_pCurrentPhysSurface != NULL &&
        ((m_pCurrentPhysSurface->m_nFlags << 0x11) >> 0x20 & 1) != 0) {
        m_nFlags |= 0x20000ULL;
        return;
    }

    if (!IsPedInControl()) {
        m_nPanicCounter = 0;
    } else if (m_nWaitState == 0 && m_fDistanceTravelled < ms_fTimeStep * 0.01f) {
        s32 moveState = m_nStoredMoveState;
        if (moveState == 2 || moveState == 4 || moveState == 5) {
            if (m_nPanicCounter < 0x32) {
                m_nPanicCounter++;
            }
        } else {
            m_nPanicCounter = 0;
        }
    } else {
        m_nPanicCounter = 0;
    }

    if (m_fHealth <= 1.0f && m_nPedState < 0x29 && (m_nPedFlags0 & 0x3000) == 0) {
        CPed_SetDie(4.0f, 0.0f, this, 0x10, 0);
    }

    m_nPedFlags &= ~0x2000000020ULL;
    u64 pedFlags0 = m_nPedFlags0;
    if ((((s64)m_nFlags << 0x17) >> 0x20 & 1) != 0) {
        bool hasCollision = (m_pDamageEntity != NULL && m_fDamageImpulse > 0.0f);
        if (!hasCollision && IsPedPlayer() != 0 && (((s64)m_nFlags << 0x12) >> 0x20 & 1) != 0) {
            hasCollision = true;
        }
        if (hasCollision && m_nPedState != 0x39 &&
            CPedAttractorManager_IsInQueue(GetPedAttractorManager(), this, reinterpret_cast<u32>(m_attractor)) == 0) {
            CEntity* collidingEnt = m_pDamageEntity;
            if (m_nPanicCounter == 0x32 && IsPedInControl()) {
                CPed_SetWaitState(this, 0xC, NULL, 0, 0);
                pedFlags0 = m_nPedFlags0;
            } else if (collidingEnt != NULL) {
                u32 entityType = (collidingEnt->m_nFlags >> 1) & 7;
                switch (entityType) {
                case 1:
                case 4:
                case 5: {
                    CColModel* collidingCol = CModelInfo::ms_modelInfoPtrs[collidingEnt->m_nModelIndex]->GetColModel();
                    if ((((!collidingEnt->IsObject() ||
                           reinterpret_cast<CObject*>(collidingEnt)->m_nSpecialCollisionResponseCases == 4) &&
                          (collidingCol->m_boundBox.m_vecMax.x >= 3.0f ||
                           collidingCol->m_boundBox.m_vecMax.y >= 3.0f)) ||
                         IsPedPlayer() != 0)) {
                        if (IsPedPlayer() == 0) {
                            f32 angleToFace = CVectorAtan2(m_vecCentreOfMass.x, -m_vecCentreOfMass.y);
                            f32 angleDiff = fabsf(m_fRotationCur - angleToFace);
                            if (angleDiff > 3.1415927f) {
                                angleDiff = 6.2831855f - angleDiff;
                            }
                            f32 oldDestRot = NormaliseAngle(m_fRotationDest);
                            if (m_nPedState == 0xB) {
                                if (m_vecCentreOfMass.x * m_matrix.up.x +
                                    m_vecCentreOfMass.y * m_matrix.up.y +
                                    m_vecCentreOfMass.z * m_matrix.up.z < -0.866f) {
                                    if (FUN_002118b0(this, collidingEnt) == 0) {
                                        pedFlags0 = m_nPedFlags0;
                                        goto set_hit_flag;
                                    }
                                    FUN_00212290(this);
                                }
                            } else {
                                bool doObjectCheck = false;
                                if (m_pedInObjective != NULL && (m_objective == 0xC || m_objective == 8)) {
                                    if (IsPedPlayer() == 0) {
                                        if (m_pLookTarget != NULL) {
                                            ::CleanUpOldReference(m_pLookTarget, &m_pLookTarget);
                                        }
                                        m_pLookTarget = m_pedInObjective;
                                        if (m_pLookTarget != NULL) {
                                            CEntity_RegisterReference(m_pLookTarget, &m_pLookTarget);
                                        }
                                        CPed_Look(selfBytes);
                                    } else if (angleDiff >= 0.34906587f && m_nPanicCounter < 0xB) {
                                        if (m_pLookTarget != NULL) {
                                            ::CleanUpOldReference(m_pLookTarget, &m_pLookTarget);
                                        }
                                        m_pLookTarget = m_pedInObjective;
                                        if (m_pLookTarget != NULL) {
                                            CEntity_RegisterReference(m_pLookTarget, &m_pLookTarget);
                                        }
                                        CPed_Look(selfBytes);
                                    } else if (FUN_002118b0(this, collidingEnt, &m_vecCentreOfMass) != 0) {
                                        FUN_00212290(this);
                                    } else if (m_vecCentreOfMass.z <= 0.5f) {
                                        if (m_objective == 8) {
                                            if (m_nPedType == 6 && m_nWaitState != 0xD) {
                                                m_nUnk944++;
                                            }
                                            CPed_SetWaitState(this, 0xD, NULL, 0, 0);
                                        } else {
                                            CPed_SetWaitState(this, 0x10, NULL, 0, 0);
                                            m_headingRate = 0.0f;
                                            CPed_SetLookFlag(this, m_pedInObjective, 1, 0, 0);
                                            CPed_SetLookTimer(selfBytes, 3000);
                                            CPed_Say(this, 0x9D);
                                        }
                                    }
                                } else {
                                    doObjectCheck = true;
                                }
                                if (doObjectCheck) {
                                    if (m_nPedType != 6 && angleDiff < 0.2617994f && m_nWaitState == 0 &&
                                        (m_nStoredMoveState == 4 || m_nStoredMoveState == 5) &&
                                        m_vecCentreOfMass.z < 0.3f) {
                                        CAnimBlendAssociation* assoc = reinterpret_cast<CAnimBlendAssociation*>(
                                            CPed_GetAnimAssociation(this, m_pRwObject, 4));
                                        if (assoc == NULL) {
                                            assoc = reinterpret_cast<CAnimBlendAssociation*>(
                                                CPed_GetAnimAssociation(this, m_pRwObject, 5));
                                        }
                                        if (assoc != NULL && assoc->m_fBlendAmount > 0.9f &&
                                            (assoc->m_nFlags & 1) != 0) {
                                            CPed_SetWaitState(this, 9, NULL, 0, 0);
                                        }
                                    }
                                    if (m_nPedState == 8) {
                                        CVector2D fleePos;
                                        fleePos.x = collidingEnt->m_matrix.pos.x;
                                        fleePos.y = collidingEnt->m_matrix.pos.y;
                                        u32 oldFleeTimer = m_fleeTimer;
                                        CPed_SetFleePos(this, &fleePos, 5000);
                                        if (oldFleeTimer != m_fleeTimer) {
                                            m_nPedStateTimer = m_snTimeInMilliseconds + 500;
                                        }
                                    } else if (m_nPedState == 9 && (angleDiff < 0.43633235f || m_nPanicCounter > 10)) {
                                        m_pLookEntity = collidingEnt;
                                        m_nLookTimer = m_snTimeInMilliseconds + 0x9C4;
                                        CEntity_RegisterReference(collidingEnt, &m_pLookEntity);
                                        if (m_nWaitState != 9) {
                                            CPed_SetWaitState(this, 10, NULL, 0, 0);
                                        }
                                        m_nPedStateTimer = m_snTimeInMilliseconds + 5000;
                                        FUN_00205df8(this);
                                    } else if (angleDiff < 1.0471976f) {
                                        CVectorPad probe;
                                        probe.x = m_matrix.pos.x + m_vecCentreOfMass.x * 4.0f;
                                        probe.y = m_matrix.pos.y + m_vecCentreOfMass.y * 4.0f;
                                        probe.z = m_matrix.pos.z;
                                        probe.pad = 0.0f;
                                        s32 nodeIdx = FindNodeClosestToCoors(100.0f, gThePaths, &probe, 1, 0, 0, 0, 0, 0);
                                        f32 newAngle = 0.0f;
                                        if (m_objective == 8 || m_objective == 9) {
                                            f32 moveAngle = CVectorAtan2(-m_vecCentreOfMass.x, m_vecCentreOfMass.y);
                                            f32 curRot = m_fRotationCur;
                                            if (moveAngle < curRot) {
                                                moveAngle += 6.2831855f;
                                            }
                                            f32 deltaAngle = moveAngle - curRot;
                                            f32 turnRate = m_pedStats->m_fHeadingChangeRate * 0.017453294f;
                                            f32 targetAngle;
                                            if (deltaAngle > 3.1415927f) {
                                                newAngle = curRot - (turnRate + turnRate);
                                                targetAngle = curRot - (6.2831855f - deltaAngle) * 0.5f;
                                            } else {
                                                targetAngle = curRot + deltaAngle * 0.5f;
                                                newAngle = curRot + turnRate + turnRate;
                                            }
                                            m_fRotationCur = newAngle;
                                            m_nPedStateTimer = m_snTimeInMilliseconds + 200;
                                            if (m_nPedType == 6 && m_pedInObjective != NULL) {
                                                CPed* targetPed = m_pedInObjective;
                                                f32 targetAngleToPed = NormaliseAngle(CVectorAtan2(
                                                    m_matrix.pos.x - targetPed->m_matrix.pos.x,
                                                    targetPed->m_matrix.pos.y - m_matrix.pos.y));
                                                f32 normalTargetAngle = NormaliseAngle(targetAngle);
                                                if (targetAngleToPed < normalTargetAngle) {
                                                    targetAngleToPed += 6.2831855f;
                                                }
                                                if (targetAngleToPed - normalTargetAngle > 2.617994f &&
                                                    targetAngleToPed - normalTargetAngle < 3.6651917f) {
                                                    m_nCopsState = 1;
                                                }
                                            }
                                        } else {
                                            s32 pedState = m_nPedState;
                                            if (pedState == 6 || pedState == 0x18) {
                                                CPathNode* node = &gThePaths->m_pathNodes[nodeIdx];
                                                f32 nx = (f32)node->x * 0.125f;
                                                f32 ny = (f32)node->y * 0.125f;
                                                newAngle = CVectorAtan2(m_matrix.pos.x - nx, ny - m_matrix.pos.y);
                                                CVectorPad dest;
                                                CPed_GetSeekPosition(&dest, this);
                                                if ((nx - m_matrix.pos.x) * (dest.x - m_matrix.pos.x) +
                                                    (ny - m_matrix.pos.y) * (dest.y - m_matrix.pos.y) < 0.0f) {
                                                    m_fRotationCur = m_fRotationDest;
                                                    goto done_switch;
                                                }
                                            } else if (pedState == 5) {
                                                SetPedNextPathNode(this, &gThePaths->m_pathNodes[nodeIdx]);
                                                CVectorPad pos;
                                                FUN_00218bc8(&pos, this);
                                                newAngle = CVectorAtan2(m_matrix.pos.x - pos.x, pos.y - m_matrix.pos.y);
                                            } else if (pedState == 0xB) {
                                                CVectorPad pos;
                                                GetPedCurrentPathNode2D(&pos, this);
                                                newAngle = CVectorAtan2(m_matrix.pos.x - pos.x, pos.y - m_matrix.pos.y);
                                            } else {
                                                CPathNode* node = &gThePaths->m_pathNodes[nodeIdx];
                                                f32 nx = (f32)node->x * 0.125f;
                                                f32 ny = (f32)node->y * 0.125f;
                                                if (nx == 0.0f && ny == 0.0f) {
                                                    nx = m_matrix.pos.x + m_vecCentreOfMass.x * 3.0f +
                                                         ((f32)(GetRandomNumber() & 0x1FF) * 0.004f - 1.0f);
                                                    ny = m_matrix.pos.y + m_vecCentreOfMass.y * 3.0f +
                                                         ((f32)(GetRandomNumber() & 0x1FF) * 0.004f - 1.0f);
                                                }
                                                newAngle = CVectorAtan2(m_matrix.pos.x - nx, ny - m_matrix.pos.y);
                                                if (m_nPedState != 0xB) {
                                                    m_nPedStateTimer = m_snTimeInMilliseconds + 500;
                                                }
                                            }
                                            f32 rot = NormaliseAngle(newAngle);
                                            m_fRotationDest = rot;
                                            if (m_fRotationCur + 3.1415927f < rot) {
                                                rot -= 6.2831855f;
                                                m_fRotationDest = rot;
                                            } else if (rot < m_fRotationCur - 3.1415927f) {
                                                rot += 6.2831855f;
                                                m_fRotationDest = rot;
                                            }
                                            if (oldDestRot == rot && m_nPedStateTimer < m_snTimeInMilliseconds) {
                                                m_nPedStateTimer = m_snTimeInMilliseconds + 200;
                                                m_fRotationDest = rot + 1.5707964f;
                                            }
                                        }
                                    }
                                }
                            }
                            if (m_nPedState != 5 && m_nPedState != 9) {
                                ClearNextPathNode(this);
                            }
                        set_hit_flag:
                            m_nPedFlags0 |= 0x8000ULL;
                            goto done_switch;
                        }
                        SetDirectionToWalkAroundObject(collidingEnt);
                        pedFlags0 = m_nPedFlags0;
                    }
                    break;
                }
                case 2:
                case 7: {
                    if (entityType == 7) {
                        CSpecialCarEntity* specialCar = reinterpret_cast<CSpecialCarEntity*>(collidingEnt);
                        if (specialCar->m_pAttachedEntity->IsType(func_00470C20) == 0) {
                            pedFlags0 = m_nPedFlags0;
                            break;
                        }
                    }
                    CVehicle* collidingVehicle = reinterpret_cast<CVehicle*>(collidingEnt);
                    f32 oldHealth = m_fHealth;
                    playerSuffersSound = false;
                    f32 vehicleSpeedSq = collidingVehicle->m_vecFrictionMoveSpeed.x * collidingVehicle->m_vecFrictionMoveSpeed.x +
                                         collidingVehicle->m_vecFrictionMoveSpeed.y * collidingVehicle->m_vecFrictionMoveSpeed.y +
                                         collidingVehicle->m_vecFrictionMoveSpeed.z * collidingVehicle->m_vecFrictionMoveSpeed.z;
                    if (collidingVehicle == m_pLastVehicle) {
                        m_nPedFlags |= 0x20ULL;
                    }
                    if (collidingVehicle->m_nModelIndex == 0x118 && IsPedPlayer() != 0 && vehicleSpeedSq > 0.0001f) {
                        f32 dir[2];
                        dir[0] = -collidingVehicle->m_vecFrictionMoveSpeed.x;
                        dir[1] = -collidingVehicle->m_vecFrictionMoveSpeed.y;
                        u32 d = CPed_GetLocalDirectionOffset(selfBytes, dir);
                        m_nPedFlags0 &= ~1ULL;
                        CPed_SetFall(selfBytes, 1000, d + 0x1C, 0);
                        CPed_Say(this, 0x67);
                        CPed_InflictDamage(75.0f, this, collidingVehicle, 0x2A, 0, d & 0xFF, 0);
                    } else if (vehicleSpeedSq > 0.0025000002f) {
                        f32 impact = m_fDamageImpulse;
                        if (IsPedPlayer() != 0 && (m_nPedFlags0 & 1) != 0) {
                            f32 dot = (m_vecAnimMoveDelta.y * m_matrix.up.x) * m_vecCentreOfMass.x +
                                      (m_vecAnimMoveDelta.y * m_matrix.up.y) * m_vecCentreOfMass.y +
                                      (m_vecAnimMoveDelta.y * m_matrix.up.z) * m_vecCentreOfMass.z;
                            if (dot < 0.0f) {
                                impact += dot * m_fMass;
                                if (impact < 0.0f) {
                                    impact = 0.0f;
                                }
                            }
                        }
                        if (impact > m_fMass * 0.05f) {
                            DMAudio_PlayOneShot(impact, 1.0f, &DMAudio, collidingVehicle->m_audioEntityId, 0xA7);
                        }
                        if (IsPedPlayer() == 0) {
                            FUN_001da320(m_fDamageImpulse, this, collidingVehicle);
                            if (m_pCollidingEntity != collidingVehicle) {
                                m_nPedFlags |= 0x2000000000ULL;
                            }
                        } else {
                            if (impact > 20.0f) {
                                impact = 20.0f;
                            }
                            if (impact > 5.0f) {
                                if (impact > 13.0f) {
                                    CPed_Say(this, 0x67);
                                } else {
                                    playerSuffersSound = true;
                                }
                            }
                            f32 vehicleAngle = 0.0f;
                            if (-collidingVehicle->m_matrix.up.x != 0.0f || collidingVehicle->m_matrix.up.y != 0.0f) {
                                vehicleAngle = CVectorAtan2(-collidingVehicle->m_matrix.up.x,
                                                            collidingVehicle->m_matrix.up.y);
                            }
                            CColModel* vehicleCol = CModelInfo::ms_modelInfoPtrs[collidingVehicle->m_nModelIndex]->GetColModel();
                            f32 cx = (vehicleCol->m_boundBox.m_vecMin.x + vehicleCol->m_boundBox.m_vecMax.x) * 0.5f;
                            f32 cy = (vehicleCol->m_boundBox.m_vecMin.y + vehicleCol->m_boundBox.m_vecMax.y) * 0.5f;
                            f32 cz = (vehicleCol->m_boundBox.m_vecMin.z + vehicleCol->m_boundBox.m_vecMax.z) * 0.5f;
                            f32 wx = collidingVehicle->m_matrix.right.x * cx +
                                     collidingVehicle->m_matrix.up.x * cy +
                                     collidingVehicle->m_matrix.at.x * cz +
                                     collidingVehicle->m_matrix.pos.x;
                            f32 wy = collidingVehicle->m_matrix.right.y * cx +
                                     collidingVehicle->m_matrix.up.y * cy +
                                     collidingVehicle->m_matrix.at.y * cz +
                                     collidingVehicle->m_matrix.pos.y;
                            f32 dx = wx - m_matrix.pos.x;
                            f32 dy = wy - m_matrix.pos.y;
                            f32 angleToPed = 0.0f;
                            if (-dx != 0.0f || dy != 0.0f) {
                                angleToPed = CVectorAtan2(-dx, dy);
                            }
                            f32 angleBetween = NormaliseAngle(vehicleAngle - angleToPed);
                            f32 boxAngle = 0.0f;
                            if (vehicleCol->m_boundBox.m_vecMax.x - vehicleCol->m_boundBox.m_vecMin.x != 0.0f ||
                                vehicleCol->m_boundBox.m_vecMax.y - vehicleCol->m_boundBox.m_vecMin.y != 0.0f) {
                                boxAngle = CVectorAtan2(
                                    vehicleCol->m_boundBox.m_vecMax.x - vehicleCol->m_boundBox.m_vecMin.x,
                                    vehicleCol->m_boundBox.m_vecMax.y - vehicleCol->m_boundBox.m_vecMin.y);
                            }
                            f32 relX = m_matrix.pos.x - collidingVehicle->m_matrix.pos.x;
                            f32 relY = m_matrix.pos.y - collidingVehicle->m_matrix.pos.y;
                            f32 relZ = m_matrix.pos.z - collidingVehicle->m_matrix.pos.z;
                            f32 relLenSq = relX * relX + relY * relY + relZ * relZ;
                            if (relLenSq > 0.0f) {
                                f32 inv = 1.0f / CVectorSqrt(relLenSq);
                                relX *= inv;
                                relY *= inv;
                                relZ *= inv;
                            } else {
                                relX = 1.0f;
                            }
                            f32 pushDot = 0.0f;
                            if (boxAngle <= fabsf(angleBetween) && fabsf(angleBetween) <= 3.1415927f - boxAngle) {
                                if (angleBetween > 0.0f) {
                                    f32 sideDot = -collidingVehicle->m_matrix.right.x * collidingVehicle->m_vecFrictionMoveSpeed.x -
                                                  collidingVehicle->m_matrix.right.y * collidingVehicle->m_vecFrictionMoveSpeed.y -
                                                  collidingVehicle->m_matrix.right.z * collidingVehicle->m_vecFrictionMoveSpeed.z;
                                    if (vehicleSpeedSq > 0.010000001f && sideDot < 0.1f &&
                                        (collidingVehicle->m_matrix.right.x * m_matrix.up.x +
                                         collidingVehicle->m_matrix.right.y * m_matrix.up.y +
                                         collidingVehicle->m_matrix.right.z * m_matrix.up.z > 0.0f) &&
                                        (relX * collidingVehicle->m_vecFrictionMoveSpeed.x +
                                         relY * collidingVehicle->m_vecFrictionMoveSpeed.y +
                                         relZ * collidingVehicle->m_vecFrictionMoveSpeed.z > 0.0f)) {
                                        FUN_00209908(this, collidingVehicle, 1);
                                    }
                                } else {
                                    f32 sideDot = collidingVehicle->m_matrix.right.x * collidingVehicle->m_vecFrictionMoveSpeed.x +
                                                  collidingVehicle->m_matrix.right.y * collidingVehicle->m_vecFrictionMoveSpeed.y +
                                                  collidingVehicle->m_matrix.right.z * collidingVehicle->m_vecFrictionMoveSpeed.z;
                                    if (vehicleSpeedSq > 0.010000001f && sideDot < 0.1f &&
                                        (collidingVehicle->m_matrix.right.x * m_matrix.up.x +
                                         collidingVehicle->m_matrix.right.y * m_matrix.up.y +
                                         collidingVehicle->m_matrix.right.z * m_matrix.up.z < 0.0f) &&
                                        (relX * collidingVehicle->m_vecFrictionMoveSpeed.x +
                                         relY * collidingVehicle->m_vecFrictionMoveSpeed.y +
                                         relZ * collidingVehicle->m_vecFrictionMoveSpeed.z > 0.0f)) {
                                        FUN_00209908(this, collidingVehicle, 1);
                                    }
                                }
                            } else {
                                pushDot = relX * collidingVehicle->m_vecFrictionMoveSpeed.x +
                                          relY * collidingVehicle->m_vecFrictionMoveSpeed.y +
                                          relZ * collidingVehicle->m_vecFrictionMoveSpeed.z;
                            }
                            if (pushDot > 0.1f) {
                                m_nPedFlags0 &= ~1ULL;
                                f32 dir[2];
                                dir[0] = -collidingVehicle->m_vecFrictionMoveSpeed.x;
                                dir[1] = -collidingVehicle->m_vecFrictionMoveSpeed.y;
                                u32 d = CPed_GetLocalDirectionOffset(selfBytes, dir);
                                CPed_SetFall(selfBytes, 1000, d + 0x1C, 0);
                                f32 damage = 50.0f;
                                if (collidingVehicle->m_nModelIndex != -0x3AB) {
                                    damage = ((pedFlags0 >> 0x25) & 1) ? 10.0f : 20.0f;
                                }
                                CPed_InflictDamage(damage, this, collidingVehicle, 0x2A, 0, d & 0xFF, 0);
                                if (m_matrix.pos.z < 0.0f && collidingVehicle->m_nModelIndex == -0x3AB) {
                                    FUN_00215190(this);
                                }
                                CPed_Say(this, 0x67);
                                if (m_pCollidingEntity != collidingVehicle) {
                                    m_nPedFlags |= 0x2000000000ULL;
                                }
                            } else if (m_nPedState != 0x11) {
                                CPed_SetLookFlag(this, collidingVehicle, 1, 0, 0);
                                CPed_SetLookTimer(selfBytes, 700);
                                if (m_pCollidingEntity != collidingVehicle) {
                                    m_nPedFlags |= 0x2000000000ULL;
                                }
                            }
                        }
                    } else {
                        s32 objective = m_objective;
                        bool specialObjective = (objective == 0x18 || objective == 0x27 || objective == 0x28 ||
                                                 objective == 0x2B || objective == 0x2C || objective == 0x2D ||
                                                 objective == 0x35 || objective == 0x12 || objective == 0x31 ||
                                                 objective == 0x19);
                        if (!IsPedInControl() || (IsPedPlayer() != 0 && !specialObjective)) {
                            if (IsPedPlayer() != 0 && (m_nPedFlags0 & 0x1000) == 0) {
                                u32 flag = 0;
                                if ((collidingVehicle->m_nFlags & 0xE) == 0xE) {
                                    CSpecialCarEntity* specialCar = reinterpret_cast<CSpecialCarEntity*>(collidingEnt);
                                    CSpecialCarAttachment* attachment = specialCar->m_pAttachedEntity;
                                    if (attachment->m_pData == NULL) {
                                        u8 tmp[4];
                                        attachment->m_pData = FUN_0038e9f8(attachment, attachment->m_aKey0A, tmp);
                                        attachment->m_nUnk04 = tmp[0];
                                    }
                                    CSpecialCarAttachmentData* data =
                                        static_cast<CSpecialCarAttachmentData*>(attachment->m_pData);
                                    flag = (u32)(data->m_nFlagsC8 >> 32) & 1;
                                } else {
                                    flag = (collidingVehicle->m_pDriver != NULL) ? 1 : 0;
                                }
                                if (!IsPedInControl() || m_fMoveSpeed != 0.0f ||
                                    (m_nPedFlags0 & 0x10) != 0 || m_snTimeInMilliseconds <= m_lookTimer || flag == 0) {
                                    CPed_SetLookFlag(this, collidingVehicle, 1, 0, 0);
                                    CPed_SetLookTimer(selfBytes, 500);
                                } else {
                                    IncrementPedTemper(this, 0, 1, 0);
                                    CPed_SetLookFlag(this, collidingVehicle, 1, 0, 0);
                                    CPed_SetLookTimer(selfBytes, 0x514);
                                    s32 weaponType = m_Weapons[m_nActiveWeaponSlot].m_eWeaponType;
                                    if (weaponType == 0 ||
                                        FUN_00200148(selfBytes, weaponType) == 3 ||
                                        FUN_00200148(selfBytes, weaponType) == 5 ||
                                        FUN_00200148(selfBytes, weaponType) == 1) {
                                        m_nPedFlags |= 0x100ULL;
                                    }
                                }
                            }
                        } else {
                            if (collidingVehicle == m_pCurrentPhysSurface && IsPedPlayer() == 0) {
                                if (fabsf(m_fRotationCur - m_fRotationDest) < 0.01f) {
                                    if (FUN_002118b0(this, collidingVehicle, 0) != 0) {
                                        FUN_00212290(this);
                                    }
                                }
                            } else if ((m_nPedFlags0 & 0x10000) == 0 && m_nPedState != 0x11) {
                                bool callWalkAround = false;
                                if ((((s64)collidingVehicle->m_nFlags << 0x1C) >> 0x20 & 0x1F) != 0 ||
                                    CharCreatedBy == 2 ||
                                    m_snTimeInMilliseconds >= gPlayers[PlayerInFocus].m_nLastBumpPlayerCarTimer) {
                                    if (m_nPedState == 0x18) {
                                        SetDirectionToWalkAroundObject(collidingVehicle);
                                        gPlayers[PlayerInFocus].m_nLastBumpPlayerCarTimer = m_nPedStateTimer;
                                    } else {
                                        callWalkAround = true;
                                    }
                                } else if (m_nPedStateTimer < m_snTimeInMilliseconds) {
                                    if (FUN_00218a48(this) != collidingVehicle) {
                                        CPed_SetFlee(this, collidingVehicle, 4000);
                                        m_nPedFlags0 &= ~0x40000000ULL;
                                        ::SetMoveState(this, 2);
                                    }
                                } else if (m_nPedState == 0x18) {
                                    SetDirectionToWalkAroundObject(collidingVehicle);
                                    gPlayers[PlayerInFocus].m_nLastBumpPlayerCarTimer = m_nPedStateTimer;
                                } else {
                                    callWalkAround = true;
                                }
                                if (callWalkAround) {
                                    FUN_001fbc10(selfBytes, collidingVehicle);
                                }
                            }
                        }
                    }
                    if (m_fHealth < oldHealth && playerSuffersSound) {
                        CPed_Say(this, 0x68);
                    }
                    pedFlags0 = m_nPedFlags0;
                    break;
                }
                case 3: {
                    CPed* otherPed = reinterpret_cast<CPed*>(collidingEnt);
                    FUN_001d9268(this, otherPed);
                    if (::IsPedPlayer(otherPed) != 0) {
                        CPed_Say(this, 0x9B);
                        if (m_nMoveState >= 2 && otherPed->IsPedInControl() &&
                            otherPed->m_fMoveSpeed < 1.0f && (otherPed->m_nPedFlags0 & 0x10) == 0 &&
                            otherPed->m_lookTimer < m_snTimeInMilliseconds) {
                            IncrementPedTemper(otherPed, 0);
                            CPed_SetLookFlag(otherPed, this, 1, 0, 0);
                            CPed_SetLookTimer(reinterpret_cast<u8*>(otherPed), 0x514);
                            s32 weaponType = m_Weapons[m_nActiveWeaponSlot].m_eWeaponType;
                            if (otherPed->m_Weapons[otherPed->m_nActiveWeaponSlot].m_eWeaponType == 0 ||
                                FUN_00200148(reinterpret_cast<u8*>(otherPed), weaponType) == 3 ||
                                FUN_00200148(reinterpret_cast<u8*>(otherPed), weaponType) == 5 ||
                                FUN_00200148(reinterpret_cast<u8*>(otherPed), weaponType) == 1) {
                                otherPed->m_nPedFlags |= 0x100ULL;
                                goto done_switch;
                            }
                        }
                    }
                    pedFlags0 = m_nPedFlags0;
                    break;
                }
                default:
                done_switch:
                    pedFlags0 = m_nPedFlags0;
                    break;
                }
            }
        }
        s32 pedState = m_nPedState;
        bool doStuck = false;
        if ((pedFlags0 & 0x1000) != 0) {
            doStuck = true;
        } else {
            bool isJumpOrFall = (pedState == 0x2B || pedState == 0x2C);
            if (!isJumpOrFall && m_fDamageImpulse > 0.0f) {
                f32 forceScale = ((m_nPedFlags0 & 1) == 0) ? 0.5f : 4.0f;
                CPhysical_ApplyMoveForce(m_vecCentreOfMass.x * forceScale, m_vecCentreOfMass.y * forceScale, 0.0f, this);
            }
            pedFlags0 = m_nPedFlags0;
            if ((pedFlags0 & 0x1000) != 0) {
                doStuck = true;
            } else if ((pedFlags0 & 1) == 0 && (((s64)m_nPedFlags0 << 0x1F) >> 0x20 & 1) == 0 &&
                       pedState == 0x2D) {
                doStuck = true;
            }
        }
        if (doStuck && pedState != 0x39 && pedState != 0x3A) {
            u32 counter = m_nPedStateTimer;
            f32 dx = 0.0f;
            f32 dy = 0.0f;
            f32 dz = 0.0f;
            if (counter - 1 < 1000) {
                dx = m_matrix.pos.x - m_vecLastSafePosition.x;
                dy = m_matrix.pos.y - m_vecLastSafePosition.y;
                dz = m_matrix.pos.z - m_vecLastSafePosition.z;
            } else {
                m_nPedStateTimer = 0;
                m_vecLastSafePosition = m_matrix.pos;
            }
            counter = m_nPedStateTimer + 1;
            m_nPedStateTimer = counter;
            f32 minStep = (ms_fTimeStep > 0.5f) ? ms_fTimeStep : 0.5f;
            bool stuck = false;
            if ((f32)counter > 50.0f / (minStep * 4.0f) &&
                dx * dx + dy * dy + dz * dz < (f32)counter * 0.01f) {
                stuck = true;
            } else if (m_nCollisionRecords > 1 &&
                       (f32)counter > 50.0f / (minStep + minStep) &&
                       fabsf(dz) < (f32)counter * 0.004f) {
                stuck = true;
            }
            if (stuck) {
                if (((((u32)(m_nFlags >> 0x36)) + m_FrameCounter + 3) & 7) == 0) {
                    CVectorPad pos;
                    pos.x = m_matrix.pos.x;
                    pos.y = m_matrix.pos.y;
                    pos.z = m_matrix.pos.z + 1.0f;
                    pos.pad = m_matrix.pos.pad;
                    CColPoint hit;
                    CEntity* hitEnt = NULL;
                    if (CWorld_ProcessVerticalLine(m_matrix.pos.z - 1.04f, &pos, &hit, &hitEnt, 1, 1, 0, 1, 0, 0, NULL, 0) != 0) {
                        if ((m_nPedFlags & 0x20000000ULL) == 0 || hit.m_vecPosition.z + 1.04f < m_matrix.pos.z) {
                            m_matrix.pos.z = hit.m_vecPosition.z + 1.04f;
                            UpdateRW();
                            m_nPedFlags &= ~0x20000000ULL;
                        }
                        SetLanding();
                        m_nPedFlags0 |= 1ULL;
                    }
                } else {
                    bool handled = false;
                    if (IsPedPlayer() != 0 && m_nPedState != 0x2B && m_nPedState != 0x2C) {
                        CPad* pad = static_cast<CPad*>(GetPad(0));
                        if (FUN_00286050(pad) != 0) {
                            s32 lx = FUN_00285690(static_cast<CPad*>(GetPad(0)));
                            s32 ly = FUN_002857e8(static_cast<CPad*>(GetPad(0)));
                            if (fabsf((f32)lx) > 0.0f || fabsf((f32)ly) > 0.0f) {
                                f32 angle = NormaliseAngle(CVectorAtan2(-(f32)lx, -(f32)ly) - TheCamera_Orientation);
                                m_fRotationCur = angle;
                                m_fRotationDest = angle;
                                f32 px = m_matrix.pos.x;
                                f32 py = m_matrix.pos.y;
                                f32 pz = m_matrix.pos.z;
                                f32 sx = GameCos(0.0f);
                                f32 cx = GameSin(0.0f);
                                f32 sy = GameCos(0.0f);
                                f32 cy = GameSin(0.0f);
                                f32 sz = GameCos(angle);
                                f32 cz = GameSin(angle);
                                m_matrix.right.x = sz * sy - cz * cx * cy;
                                m_matrix.right.y = cz * sy + sz * cx * cy;
                                m_matrix.right.z = -sx * cy;
                                m_matrix.up.x = -cz * sx;
                                m_matrix.up.y = sz * sx;
                                m_matrix.up.z = cx;
                                m_matrix.at.x = sz * cy + cz * cx * sy;
                                m_matrix.at.y = cz * cy - sz * cx * sy;
                                m_matrix.at.z = sx * sy;
                                m_matrix.pos.x = px;
                                m_matrix.pos.y = py;
                                m_matrix.pos.z = pz;
                            }
                            FUN_00212290(this);
                            m_nPedStateTimer = 0;
                            m_vecLastSafePosition = m_matrix.pos;
                            handled = true;
                        }
                    }
                    if (!handled) {
                        if (IsPedPlayer() == 0) {
                            CAnimBlendAssociation* assoc = reinterpret_cast<CAnimBlendAssociation*>(
                                CPed_GetAnimAssociation(this, m_pRwObject, 0x89));
                            if (assoc == NULL) {
                                assoc = reinterpret_cast<CAnimBlendAssociation*>(
                                    CPed_GetAnimAssociation(this, m_pRwObject, 0x8C));
                            }
                            if (assoc != NULL) {
                                assoc->m_nFlags |= 4;
                                assoc->m_fBlendDelta = -3.0f;
                            }
                        } else {
                            s32 lx = FUN_00285690(static_cast<CPad*>(GetPad(0)));
                            s32 ly = FUN_002857e8(static_cast<CPad*>(GetPad(0)));
                            if (fabsf((f32)lx) > 0.0f || fabsf((f32)ly) > 0.0f) {
                                f32 angle = NormaliseAngle(CVectorAtan2(-(f32)lx, -(f32)ly) - TheCamera_Orientation);
                                m_fRotationCur = angle;
                                m_fRotationDest = angle;
                                f32 px = m_matrix.pos.x;
                                f32 py = m_matrix.pos.y;
                                f32 pz = m_matrix.pos.z;
                                f32 sx = GameCos(0.0f);
                                f32 cx = GameSin(0.0f);
                                f32 sy = GameCos(0.0f);
                                f32 cy = GameSin(0.0f);
                                f32 sz = GameCos(angle);
                                f32 cz = GameSin(angle);
                                m_matrix.right.x = sz * sy - cz * cx * cy;
                                m_matrix.right.y = cz * sy + sz * cx * cy;
                                m_matrix.right.z = -sx * cy;
                                m_matrix.up.x = -cz * sx;
                                m_matrix.up.y = sz * sx;
                                m_matrix.up.z = cx;
                                m_matrix.at.x = sz * cy + cz * cx * sy;
                                m_matrix.at.y = cz * cy - sz * cx * sy;
                                m_matrix.at.z = sx * sy;
                                m_matrix.pos.x = px;
                                m_matrix.pos.y = py;
                                m_matrix.pos.z = pz;
                            }
                            CAnimBlendAssociation* assoc = reinterpret_cast<CAnimBlendAssociation*>(
                                CPed_GetAnimAssociation(this, m_pRwObject, 0x89));
                            if (assoc == NULL) {
                                assoc = reinterpret_cast<CAnimBlendAssociation*>(
                                    CPed_GetAnimAssociation(this, m_pRwObject, 0x8C));
                            }
                            if (assoc != NULL) {
                                assoc->m_nFlags |= 4;
                                assoc->m_fBlendDelta = -3.0f;
                            }
                            if (m_nPedState == 0x2B || m_nPedState == 0x2C) {
                                ::SetPedState(this, 1);
                            }
                        }
                    }
                }
            } else if (m_nCollisionRecords == 1 && m_aCollisionRecords[0] != NULL &&
                       m_aCollisionRecords[0]->IsBuilding() &&
                       (f32)counter > 50.0f / (minStep + minStep) &&
                       fabsf(dz) < (f32)counter * 0.004f) {
                f32 sideX = -dy;
                f32 sideY = dx;
                f32 sideZ = 1.0f;
                f32 lenSq = sideX * sideX + sideY * sideY + 1.0f;
                if (lenSq > 0.0f) {
                    f32 inv = 1.0f / CVectorSqrt(lenSq);
                    sideX *= inv;
                    sideY *= inv;
                    sideZ = inv;
                } else {
                    sideX = 1.0f;
                }
                CColPoint hit1;
                CColPoint hit2;
                CEntity* hitEnt = NULL;
                f32 z1 = 500.0f;
                f32 z2 = 501.0f;
                CVectorPad p1;
                p1.x = m_matrix.pos.x + sideX;
                p1.y = m_matrix.pos.y + sideY;
                p1.z = m_matrix.pos.z + sideZ;
                if (CWorld_ProcessVerticalLine(-20.0f, &p1, &hit1, &hitEnt, 1, 0, 0, 0, 0, 0, NULL, 0) != 0) {
                    z1 = hit1.m_vecPosition.z;
                }
                CVectorPad p2;
                p2.x = m_matrix.pos.x - sideX;
                p2.y = m_matrix.pos.y - sideY;
                p2.z = m_matrix.pos.z - sideZ;
                if (CWorld_ProcessVerticalLine(-20.0f, &p2, &hit2, &hitEnt, 1, 0, 0, 0, 0, 0, NULL, 0) != 0) {
                    z2 = hit2.m_vecPosition.z;
                }
                s32 side = 0;
                f32 refZ = m_matrix.pos.z - 1.04f;
                if (z1 > refZ && z2 < 500.0f) {
                    side = 1;
                } else if (z1 > refZ && z2 > refZ) {
                    side = 1;
                } else if (z2 > refZ && z1 < 499.0f) {
                    side = 2;
                }
                if (side != 0 && (m_nPedFlags & 0x20000000ULL) == 0) {
                    if (side == 2) {
                        m_matrix.pos = hit2.m_vecPosition;
                    } else {
                        m_matrix.pos = hit1.m_vecPosition;
                    }
                    m_matrix.pos.z += 1.04f;
                    UpdateRW();
                    SetLanding();
                    m_nPedFlags0 |= 1ULL;
                }
                if (z1 < z2) {
                    sideX = -sideX;
                    sideY = -sideY;
                }
                CPhysical_ApplyMoveForce(sideX * 4.0f, sideY * 4.0f, 4.0f, this);
                SetPosn(m_matrix.pos.x + sideX * 0.25f, m_matrix.pos.y + sideY * 0.25f,
                        m_matrix.pos.z + sideZ * 0.25f);
                f32 angle = NormaliseAngle(CVectorAtan2(-sideX, sideY));
                m_fRotationCur = angle;
                m_fRotationDest = angle;
                f32 px = m_matrix.pos.x;
                f32 py = m_matrix.pos.y;
                f32 pz = m_matrix.pos.z;
                f32 sx = GameCos(0.0f);
                f32 cx = GameSin(0.0f);
                f32 sy = GameCos(0.0f);
                f32 cy = GameSin(0.0f);
                f32 sz = GameCos(angle);
                f32 cz = GameSin(angle);
                m_matrix.right.x = sz * sy - cz * cx * cy;
                m_matrix.right.y = cz * sy + sz * cx * cy;
                m_matrix.right.z = -sx * cy;
                m_matrix.up.x = -cz * sx;
                m_matrix.up.y = sz * sx;
                m_matrix.up.z = cx;
                m_matrix.at.x = sz * cy + cz * cx * sy;
                m_matrix.at.y = cz * cy - sz * cx * sy;
                m_matrix.at.z = sx * sy;
                m_matrix.pos.x = px;
                m_matrix.pos.y = py;
                m_matrix.pos.z = pz;
                if (m_nPedState != 0x2D && (m_nPedFlags0 & 0x20000000ULL) == 0) {
                    CPed_SetFall(selfBytes, 1000, 0x1E, 1);
                }
                m_nPedFlags0 &= ~0x1000ULL;
            } else if (m_vecCentreOfMass.z > 0.4f) {
                if (pedState == 0x2B || pedState == 0x2C) {
                    u32 timer = m_nWaitTimer;
                    if (timer >= 0x7D1) {
                        m_nWaitTimer = 0;
                    } else if (timer <= 999) {
                        m_nWaitTimer = timer + FloatToInt(ms_fTimeStep * 20.0f);
                    }
                }
                f32 nx = m_vecCentreOfMass.x;
                f32 ny = m_vecCentreOfMass.y;
                if (fabsf(nx) + fabsf(ny) > 0.0f) {
                    f32 lenSq = nx * nx + ny * ny;
                    if (lenSq > 0.0f) {
                        f32 inv = 1.0f / CVectorSqrt(lenSq);
                        nx *= inv;
                        ny *= inv;
                    } else {
                        nx = 1.0f;
                    }
                    if ((pedState == 0x2B || pedState == 0x2C) && m_nWaitTimer < 300) {
                        CPhysical_ApplyMoveForce(nx * -4.0f, ny * -4.0f, 0.0f, this);
                    } else {
                        CPhysical_ApplyMoveForce(nx + nx, ny + ny, 0.0f, this);
                    }
                }
            }
        } else if (!doStuck && m_nPedStateTimer < 0x3E9) {
            m_nPedStateTimer = 0;
        }
    } else {
        u32 counter = m_nPedStateTimer;
        m_nPedFlags0 = pedFlags0 & ~0x8000ULL;
        if (counter < 0x3E9) {
            if (counter < 0x1F5) {
                if ((pedFlags0 & 0x1000) == 0) {
                    m_nPedStateTimer = 0;
                } else if (counter != 0) {
                    m_nPedStateTimer = counter - 1;
                }
            } else {
                m_nPedStateTimer = 0;
            }
        }
    }

    pedFlags0 = m_nPedFlags0;
    if ((pedFlags0 & 0x200000000000ULL) != 0) {
        ProcessDuck(this);
        pedFlags0 = m_nPedFlags0;
    }
    if ((pedFlags0 & 0x800000000000000ULL) != 0) {
        if (!IsPedInControl()) {
            if (m_nPedState == 0x37) {
                m_nPedFlags0 |= 0x1000000000000ULL;
                ::SetPedObjectiveWithTarget(this, 0x10, m_pMyVehicle);
                m_nPedFlags0 &= ~0x800000000000000ULL;
            }
        } else {
            FUN_001f2f40(this);
            CPed_SetWanderPath(this, static_cast<s8>(m_nPathDir));
            m_nPedFlags0 &= ~0x800000000000000ULL;
        }
    }

    if ((m_nPedFlags0 & 1) == 0 && m_vecFrictionMoveSpeed.z > 0.25f) {
        f32 scale = PowF(0.95f, ms_fTimeStep);
        CVectorPad speed;
        speed.x = scale * m_vecFrictionMoveSpeed.x;
        speed.y = scale * m_vecFrictionMoveSpeed.y;
        speed.z = scale * m_vecFrictionMoveSpeed.z;
        speed.pad = 0.0f;
        ::SetFrictionMoveSpeed(this, &speed);
    }

    bool skipPhysics = false;
    if (IsPedPlayer() == 0 && (m_nPedFlags0 & 1) != 0 &&
        m_vecFrictionMoveSpeed.x == 0.0f && m_vecFrictionMoveSpeed.y == 0.0f &&
        m_vecFrictionMoveSpeed.z == 0.0f &&
        (m_nMoveState == 0 || m_nMoveState == 1) &&
        m_vecAnimMoveDelta.x == 0.0f && m_vecAnimMoveDelta.y == 0.0f &&
        m_nPedState != 0x2B && m_nPedState != 0x2C &&
        (m_nPedFlags0 & 0x1000) == 0) {
        skipPhysics = (m_pCurrentPhysSurface == NULL);
    }
    if (((m_nFlags >> 0x34) & 1) == 0) {
        u64 flags = m_nPhysicalFlags2;
        m_nPhysicalFlags2 = flags & ~2ULL;
        if (((flags << 0x1F) >> 0x20 & 1) != 0) {
            skipPhysics = false;
        }
    } else {
        m_nPhysicalFlags2 |= 2ULL;
    }
    if (skipPhysics) {
        m_fDamageImpulse = 0.0f;
        m_nFlags &= 0xFFFFFFFDFFED6FFFULL;
        m_nCollisionRecords = 0;
        m_nDamagePieceType = 0;
        m_pDamageEntity = NULL;
        m_vecMoveFriction.x = 0.0f;
        m_vecMoveFriction.y = 0.0f;
        m_vecMoveFriction.z = 0.0f;
        m_vecTurnSpeed.x = 0.0f;
        m_vecTurnSpeed.y = 0.0f;
        m_vecTurnSpeed.z = 0.0f;
    } else {
        CPhysical_ProcessControl(this);
    }

    if (m_nPedState == 0x39 && (m_nPedFlags0 & 0x20000000ULL) == 0) {
        if (((m_nPedFlags0 & 1) != 0 && m_pCurrentPhysSurface != NULL &&
             IsPedPlayer() == 0 &&
             (reinterpret_cast<CPhysical*>(m_pCurrentPhysSurface)->m_nPhysicalFlags & 0x400000000ULL) == 0) ||
            m_bIsInWater ||
            (((s64)m_nFlags << 0x17) >> 0x20 & 1) == 0) {
            FUN_0020a818(this);
        }
        m_pCurrentPhysSurface = NULL;
        return;
    }

    FUN_001ffd88(selfBytes);
    PlayFootSteps();
    if (m_nPedState != PED_DEAD) {
        FUN_001f1d38(this);
        FUN_001f2df0(this);
    }
    FUN_001f25f0(this);
    if (IsPedPlayer() != 0) {
        FUN_001aab38(this);
    }

    typedef CBaseModelInfo* (*GetModelInfoFn)(CEntity*);
    CBaseModelInfo* modelInfo = reinterpret_cast<GetModelInfoFn*>(m_vtable)[0x70 / 4](this);
    if (modelInfo != NULL && (modelInfo->m_hashKey >> 9 & 1) == 0 && IsPedInControl() &&
        (m_nPedFlags0 & 1) == 0 && m_pDamageEntity == NULL) {
        if (m_attachedTo == NULL) {
            if (CheckIfInTheAir()) {
                FUN_00202c68(selfBytes);
                m_nPedFlags &= ~0x20000000ULL;
            }
        } else {
            m_nPedFlags0 &= ~0x1000ULL;
        }
    }

    FUN_003bc9a8(this);
    if ((m_nPedFlags2 & 1) == 0) {
        CAnimBlendAssociation* assoc = NULL;
        bool isHeavy = false;
        s32 curWeapon = m_Weapons[m_nActiveWeaponSlot].m_eWeaponType;
        CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(curWeapon));
        if (IsPedPlayer() == 0 && (curWeapon == 0x18 || curWeapon == 0x1A)) {
            isHeavy = true;
        }
        if (weaponInfo != NULL) {
            s32 anim1 = (WeaponInfoHasFlag(weaponInfo, 0x8000) == 0) ? 0 : 0xD9;
            assoc = reinterpret_cast<CAnimBlendAssociation*>(CPed_GetAnimAssociation(this, m_pRwObject, anim1));
            if (assoc == NULL) {
                s32 anim2 = (WeaponInfoHasFlag(weaponInfo, 0x8000) == 0) ? 0 : 0xD8;
                assoc = reinterpret_cast<CAnimBlendAssociation*>(CPed_GetAnimAssociation(this, m_pRwObject, anim2));
            }
        }
        m_pedIK.m_nFlags &= ~0xF8;
        if ((m_nPedFlags0 & 0x100) != 0 && assoc == NULL && !isHeavy) {
            FUN_001f1438(this);
        }
        if ((m_nPedFlags0 & 0x200) != 0) {
            FUN_001f1610(this);
        }
        if ((m_nPedFlags0 & 0x10) != 0 && m_nPedState != 0x11 && !isHeavy) {
            FUN_001f0f08(this);
        } else if ((m_nPedFlags0 & 0x80) != 0) {
            FUN_001f1258(this);
        }
    }
    if ((m_nPedFlags0 & 0x1000) != 0) {
        InTheAir();
    }
    if ((m_nPedFlags0 & 0x200000) != 0 && m_nPedState != 0x2E && m_nPedState != 0x2D) {
        m_nPedFlags0 &= ~0x200000ULL;
        m_fRotationDest = m_fRotationCur - 1.5707964f;
        m_fRotationCur = m_fRotationCur - 1.5707964f;
    }
    if (m_nWaitState != 0) {
        FUN_0020f638(this);
    }
    FUN_001d47b8(this);

    switch (m_nPedState) {
    case 1:
        FUN_00201fd0(selfBytes);
        break;
    case 2:
    case 3:
        CPed_Look(selfBytes);
        break;
    case 5:
        FUN_00206878(this);
        break;
    case 8: {
        f32 pos[2];
        GetPedFleePosition(pos, this);
        CPed_ms_vec2DFleePosition[0] = pos[0];
        CPed_ms_vec2DFleePosition[1] = pos[1];
        FUN_00205df8(this);
        break;
    }
    case 9: {
        CPed* target = reinterpret_cast<CPed*>(GetFleeFrom(this));
        if (target == NULL) {
            m_nPedFlags &= ~0x1000000000ULL;
            CPed_ResetPedState(selfBytes);
        } else if (m_nPedStateTimer < m_snTimeInMilliseconds) {
            CPed* targetAgain = reinterpret_cast<CPed*>(GetFleeFrom(this));
            CPed_ms_vec2DFleePosition[0] = targetAgain->m_matrix.pos.x;
            CPed_ms_vec2DFleePosition[1] = targetAgain->m_matrix.pos.y;
            FUN_00205df8(this);
        }
        break;
    }
    case 0xB:
        FUN_002097e8(this);
        break;
    case 0xF:
        FUN_002021b8(selfBytes);
        break;
    case 0x10:
        FUN_001d26c8(this);
        break;
    case 0x11: {
        CPed* target = reinterpret_cast<CPed*>(FUN_001f4a60(this));
        u32 tmp[2];
        tmp[0] = 0;
        tmp[1] = 0;
        if (target != NULL && FUN_001d5878(target, this, tmp) != 0) {
            CPed_ReactToAttack(target, this);
        }
        break;
    }
    case 0x14:
        FUN_0020ab58(this);
        break;
    case 0x16:
    case 0x32: {
        CEntity* ent = m_pPointGunAt;
        if (ent != NULL && (ent->m_nFlags & 0xE) == 6 &&
            CPed_IsFacingEntity(2.0943952f, ent, this) != 0) {
            CPed_ReactToPointGun(ent, this);
        }
        FUN_001d06a0(this);
        break;
    }
    case 0x18:
        FUN_0020b558(this);
        break;
    case 0x19:
        ProcessEnterCarAsDriver(this);
        break;
    case 0x1D:
        FUN_00210d58(this);
        break;
    case 0x1E:
        FUN_001d6f20(this);
        break;
    case 0x20:
        if (IsPedPlayer() == 0) {
            u8* fire = reinterpret_cast<u8*>(m_pFire);
            if (fire == NULL) {
                CPed_SetLastPedState(this, 0);
                CPed_SetWanderPath(this, 0);
                CPed_SetWaitState(this, 0x14, NULL, 0, 0);
            } else if (m_fleeTimer < m_snTimeInMilliseconds && fire[1] == 0) {
                CFire_Extinguish(fire);
            } else {
                f32 pos[2];
                if (FUN_00218a48(this) != NULL) {
                    CPed* target = reinterpret_cast<CPed*>(GetFleeFrom(this));
                    CPed_ms_vec2DFleePosition[0] = target->m_matrix.pos.x;
                    CPed_ms_vec2DFleePosition[1] = target->m_matrix.pos.y;
                } else {
                    GetPedFleePosition(pos, this);
                    CPed_ms_vec2DFleePosition[0] = pos[0];
                    CPed_ms_vec2DFleePosition[1] = pos[1];
                }
                FUN_00205df8(this);
            }
        }
        break;
    case 0x24:
        FUN_0020b280(this);
        break;
    case 0x27:
        if (ProcessSeekEntity() != 0) {
            FUN_002045b0(selfBytes);
        }
        break;
    case 0x2C:
        FUN_00212030(this);
        break;
    case 0x2D:
        FUN_00202808(selfBytes);
        break;
    case 0x2E:
        SetGetUp();
        break;
    case 0x37: {
        CVehicle* vehicle = m_pMyVehicle;
        if (vehicle == NULL) {
            if (m_objective == 0x11 || m_objective == 0x12) {
                ::QuitEnteringCar(this);
            }
            ::SetInVehicle(this, 0);
            ::SetPedState(this, 0);
            FlagToDestroyWhenNextProcessed();
            return;
        }
        if (vehicle->m_pDriver == this) {
            FUN_001dd4b0(this);
            if (m_pMyVehicle == NULL) {
                return;
            }
        } else {
            FUN_0020d7f0(this);
            FUN_0020d9b8(this);
        }
        if (IsPedPlayer() == 0 && vehicle->m_vehType == 1) {
            CPed* player = reinterpret_cast<CPed*>(FindPlayerPed());
            if (player->m_pCurrentPhysSurface == vehicle &&
                (CharCreatedBy != 2 || (m_nPedFlags & 0x10000000ULL) == 0)) {
                ::SetPedObjectiveWithTarget(this, 0x32, reinterpret_cast<CPed*>(FindPlayerPed()));
            }
        }
        break;
    }
    case 0x40:
        if ((m_pedStats->m_nPedStatsFlags & 0x80) == 0) {
            if (CPed_GetAnimAssociation(this, m_pRwObject, 0x9C) == NULL) {
                CPed_AddAnimation(this, m_pRwObject, 0, 0x9C);
                CPed_Say(this, 0x76);
            }
        } else {
            if (CPed_GetAnimAssociation(this, m_pRwObject, 0x9D) == NULL) {
                CPed_AddAnimation(this, m_pRwObject, 0, 0x9D);
                FUN_00214a90(this, 0x76, 0x5DC);
            }
        }
        break;
    case 0x43:
        FUN_00300b88(this);
        return;
    case 0x44:
        FUN_002026f0(selfBytes);
        break;
    }

    FUN_001f4a70(this);
    SetMoveAnim(0);
    if (((m_nPedFlags0 & 0x8000000ULL) != 0 || m_nField78F != 0) && CGame_nastyGame != 0) {
        if (m_nField78F != 0) {
            m_nField78F--;
        }
        if ((m_FrameCounter & 7) == 0) {
            f32 dx = m_matrix.pos.x - TheCamera.m_matrix.pos.x;
            f32 dy = m_matrix.pos.y - TheCamera.m_matrix.pos.y;
            f32 dz = m_matrix.pos.z - TheCamera.m_matrix.pos.z;
            if (dx * dx + dy * dy + dz * dz < 2500.0f) {
                f32 a1 = (f32)(GetRandomNumber() & 0x7F) * 0.0015f + 0.15f;
                CVectorPad pos;
                pos.x = m_matrix.pos.x + (f32)(s32)((GetRandomNumber() & 0x7F) - 0x40) * 0.007f;
                pos.y = m_matrix.pos.y + (f32)(s32)((GetRandomNumber() & 0x7F) - 0x40) * 0.007f;
                pos.z = m_matrix.pos.z + 1.0f;
                pos.pad = 0.0f;
                CShadows_AddPermanentShadow(a1, 0.0f, 0.0f, -a1, 4.0f, 1.0f, 1, gpBloodPoolTex, &pos,
                             0xFF, 0xFF, 0, 0, (GetRandomNumber() & 0xFFF) + 2000);
            }
        }
    }
    FUN_00174858(this);
    if (IsPedInVehicle() != 0 && m_pMyVehicle == NULL) {
        if (m_objective == 0x11 || m_objective == 0x12) {
            ::QuitEnteringCar(this);
        }
        ::SetInVehicle(this, 0);
    }
    if ((m_nPedFlags & 0x4000000ULL) != 0 && m_pMyVehicle != NULL &&
        m_pMyVehicle->m_pDriver != NULL && IsPedPlayer() != 0 &&
        IsVehicleAllowed(m_pMyVehicle) != 0 && (m_nPedFlags & 0x8000000ULL) == 0) {
        m_nPedFlags |= 0x8000000ULL;
        CPed_Say(this, 0x77);
    }
    if (m_nDelayedSoundId >= 0 && m_nDelayedSoundTimer < m_snTimeInMilliseconds) {
        CPed_Say(this, m_nDelayedSoundId);
        m_nDelayedSoundTimer = 0;
        m_nDelayedSoundId = -1;
    }
    if (D_00486D94 != 0 && m_nPedType == 4 && m_leader == NULL) {
        FUN_00211868(this, reinterpret_cast<CPed*>(FindPlayerPed()));
    }
    if (IsPedPlayer() == 0 && m_Weapons[m_nActiveWeaponSlot].m_eWeaponType == 0xB &&
        m_nPedState != 0x10 && IsPedInVehicle() == 0) {
        DMAudio_PlayOneShot(0.0f, 1.0f, &DMAudio, m_audioEntityId, 0x34);
    }
    if (checkWidget) {
        CBaseModelInfo* modelInfo2 = reinterpret_cast<GetModelInfoFn*>(m_vtable)[0x70 / 4](this);
        FUN_00123b78(modelInfo2, this, widgetState);
    }
    u64 flags = m_nPedFlags2;
    m_nPedFlags2 = (flags & ~0x10000000ULL) | (((flags << 0x11) >> 0x20 & 1ULL) << 0x1C);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001f4bf0);
#endif


// 0x001f93b0
#ifdef NON_MATCHING
s32 CPed::ProcessEntityCollision(CEntity* collidingEnt, CColPoint* collidingPoints) {
    bool collidedWithBoat = false;
    s32 belowTorsoCollided = 0;
    f32 gravityEffect = ms_fTimeStep * -0.15f;

    if (!UsesCollision() && !m_bJustCheckCollision) {
        return 0;
    }

    if (collidingEnt->IsVehicle()) {
        s32 vehicleType = static_cast<CVehicle*>(collidingEnt)->m_vehType;
        if (vehicleType == 1 || vehicleType == 2) {
            collidedWithBoat = true;
        } else if (vehicleType == 8 && m_nPedState == PED_DEAD) {
            return 0;
        }
    }

    if (!m_bIsVehicleBeingShifted && !bSkipLineCol && !collidingEnt->IsPed()) {
        if (!bCollisionProcessed) {
            m_pCurrentPhysSurface = NULL;
            if (bIsStanding) {
                bIsStanding = false;
                bWasStanding = true;
            }
            bCollisionProcessed = true;
            bStillOnValidPoly = false;
            m_fCollisionSpeed += CVectorSqrt(m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                                             m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y) * ms_fTimeStep;

            bool checkGround = false;
            if (IsPedPlayer() == 0) {
                if (m_fCollisionSpeed < 1.0f ||
                    (m_fCollisionSpeed < 2.0f && m_nPedState == 5)) {
                    checkGround = true;
                }
            }
            if (checkGround) {
                CVector pos;
                pos.x = m_matrix.pos.x;
                pos.y = m_matrix.pos.y;
                pos.z = m_matrix.pos.z;
                f32 potentialGroundZ = pos.z - 1.04f;
                if (bWasStanding) {
                    pos.z -= 0.25f;
                }
                CColPoint intersectionPoint;
                if (CCollision_IsStoredPolyStillValidVerticalLine(potentialGroundZ, &pos, &intersectionPoint, &GetCollPoly()) != 0) {
                    bool headStuck = bHeadStuckInCollision;
                    bStillOnValidPoly = true;
                    if (!headStuck || intersectionPoint.m_vecPosition.z + 1.04f < m_matrix.pos.z) {
                        m_matrix.pos.z = intersectionPoint.m_vecPosition.z + 1.04f;
                        if (headStuck) {
                            bHeadStuckInCollision = false;
                        }
                    }
                    CPedHostInfo* hostInfo = GetPedHostInfo();
                    if (FUN_00125f78(hostInfo) == 0 || m_vecFrictionMoveSpeed.z <= 0.0f) {
                        CVectorPad speed = m_vecFrictionMoveSpeed;
                        speed.z = 0.0f;
                        SetFrictionMoveSpeed(speed);
                        bIsStanding = true;
                    }
                } else {
                    GetCollPoly().valid = false;
                    m_fCollisionSpeed = 0.0f;
                    bHitSteepSlope = false;
                }
            } else {
                GetCollPoly().valid = false;
                m_fCollisionSpeed = 0.0f;
                bHitSteepSlope = false;
            }
        }

        if (!bStillOnValidPoly) {
            CVector potentialCenter;
            potentialCenter.x = m_matrix.pos.x;
            potentialCenter.y = m_matrix.pos.y;
            potentialCenter.z = m_matrix.pos.z - 0.52f;

            CColModel* hisColModel = CModelInfo::ms_modelInfoPtrs[collidingEnt->m_nModelIndex]->GetColModel();
            f32 totalRadius = (hisColModel->m_boundSphere.m_fRadius + 0.52f) - gravityEffect;
            if (bWasStanding) {
                if (collidedWithBoat) {
                    totalRadius += fabsf(gravityEffect);
                    potentialCenter.z += gravityEffect + gravityEffect;
                } else {
                    potentialCenter.z += gravityEffect;
                }
            }

            const CVector& boundCenter = hisColModel->m_boundSphere.m_vecCenter;
            f32 centreX = collidingEnt->m_matrix.right.x * boundCenter.x +
                          collidingEnt->m_matrix.up.x * boundCenter.y +
                          collidingEnt->m_matrix.at.x * boundCenter.z +
                          collidingEnt->m_matrix.pos.x;
            f32 centreY = collidingEnt->m_matrix.right.y * boundCenter.x +
                          collidingEnt->m_matrix.up.y * boundCenter.y +
                          collidingEnt->m_matrix.at.y * boundCenter.z +
                          collidingEnt->m_matrix.pos.y;
            f32 centreZ = collidingEnt->m_matrix.right.z * boundCenter.x +
                          collidingEnt->m_matrix.up.z * boundCenter.y +
                          collidingEnt->m_matrix.at.z * boundCenter.z +
                          collidingEnt->m_matrix.pos.z;
            f32 dx = potentialCenter.x - centreX;
            f32 dy = potentialCenter.y - centreY;
            f32 dz = potentialCenter.z - centreZ;
            if (dx * dx + dy * dy + dz * dz < totalRadius * totalRadius) {
                CColLine ourLine;
                ourLine.m_vecStart.x = m_matrix.pos.x;
                ourLine.m_vecStart.y = m_matrix.pos.y;
                ourLine.m_vecStart.z = m_matrix.pos.z;
                ourLine.m_vecEnd.x = m_matrix.pos.x;
                ourLine.m_vecEnd.y = m_matrix.pos.y;
                ourLine.m_vecEnd.z = m_matrix.pos.z - 1.04f;
                if (bWasStanding) {
                    ourLine.m_vecEnd.z += gravityEffect;
                    ourLine.m_vecStart.z -= 0.25f;
                }

                f32 minDist = 1.0f;
                CColPoint intersectionPoint;
                belowTorsoCollided = CCollision_ProcessVerticalLine(&ourLine, collidingEnt, hisColModel,
                                                  &intersectionPoint, &minDist, 0, 0, &GetCollPoly());
                if (collidedWithBoat && bWasStanding && belowTorsoCollided == 0) {
                    ourLine.m_vecStart.z = ourLine.m_vecEnd.z;
                    ourLine.m_vecEnd.z += gravityEffect;
                    belowTorsoCollided = CCollision_ProcessVerticalLine(&ourLine, collidingEnt, hisColModel,
                                                      &intersectionPoint, &minDist, 0, 0, &GetCollPoly());
                }
                if (belowTorsoCollided != 0) {
                    bool apply = true;
                    if (bIsStanding) {
                        if (m_matrix.pos.z >= intersectionPoint.m_vecPosition.z + 1.04f) {
                            if (!collidedWithBoat ||
                                m_matrix.pos.z >= intersectionPoint.m_vecPosition.z + 3.12f) {
                                apply = false;
                            }
                        }
                    }

                    if (apply) {
                        if (collidingEnt->IsVehicle() || collidingEnt->IsObject()) {
                            m_pCurrentPhysSurface = collidingEnt;
                            if (collidingEnt != NULL) {
                                collidingEnt->RegisterReference(&m_pCurrentPhysSurface);
                            }
                            m_vecOffsetFromPhysSurface.x = intersectionPoint.m_vecPosition.x - collidingEnt->m_matrix.pos.x;
                            m_vecOffsetFromPhysSurface.y = intersectionPoint.m_vecPosition.y - collidingEnt->m_matrix.pos.y;
                            m_vecOffsetFromPhysSurface.z = intersectionPoint.m_vecPosition.z - collidingEnt->m_matrix.pos.z;
                            m_pCurSurface = collidingEnt;
                            if (collidingEnt != NULL) {
                                collidingEnt->RegisterReference(&m_pCurSurface);
                            }
                            GetCollPoly().valid = false;
                            if (collidingEnt->IsVehicle() &&
                                (static_cast<CVehicle*>(collidingEnt)->m_vehType == 1 ||
                                 static_cast<CVehicle*>(collidingEnt)->m_vehType == 2)) {
                                bOnBoat = true;
                            } else {
                                bOnBoat = false;
                            }
                        } else {
                            m_pCurSurface = collidingEnt;
                            if (collidingEnt != NULL) {
                                collidingEnt->RegisterReference(&m_pCurSurface);
                            }
                            bOnBoat = false;
                            bTryingToReachDryLand = false;
                        }

                        bool headStuck = bHeadStuckInCollision;
                        if ((!headStuck || intersectionPoint.m_vecPosition.z + 1.04f < m_matrix.pos.z) &&
                            m_nPedState != 0x2C) {
                            m_matrix.pos.z = intersectionPoint.m_vecPosition.z + 1.04f;
                            if (headStuck) {
                                bHeadStuckInCollision = false;
                            }
                        }
                    }

                    u8 surface = intersectionPoint.m_nSurfaceTypeB;
                    if (apply) {
                        m_nSurfaceTouched = surface;
                        if (surface == SURFACE_STEEP_CLIFF) {
                            bHitSteepSlope = true;
                            DamageNormal().x = intersectionPoint.m_vecNormal.x;
                            DamageNormal().y = intersectionPoint.m_vecNormal.y;
                            DamageNormal().z = intersectionPoint.m_vecNormal.z;
                            DamageNormal().pad = intersectionPoint.m_vecNormal.pad;
                        }
                    }

                    CAnimBlendAssociation* fallAnim = reinterpret_cast<CAnimBlendAssociation*>(
                        CPed_GetAnimAssociation(this, m_pRwObject, 0x8B));
                    if (!bWasStanding) {
                        f32 speedX = m_vecFrictionMoveSpeed.x;
                        f32 speedY = m_vecFrictionMoveSpeed.y;
                        f32 verticalSpeed = m_vecFrictionMoveSpeed.z;
                        f32 speed2D = CVectorSqrt(speedX * speedX + speedY * speedY);
                        bool canTakeFallDamage = true;
                        if ((speed2D > 0.66f && !bPushedAlongByCar) || verticalSpeed < -0.25f) {
                            if (m_pCollidingEntity != collidingEnt) {
                                f32 overSpeed = speed2D - 0.25f;
                                f32 fallDamage = (overSpeed > 0.0f) ? overSpeed * 100.0f : 0.0f;
                                f32 damage = fallDamage;
                                if (verticalSpeed < -0.25f) {
                                    damage += (-0.25f - verticalSpeed) * 300.0f;
                                }
                                u32 direction = 2;
                                if (speedX > 0.01f || speedX < -0.01f ||
                                    speedY > 0.01f || speedY < -0.01f) {
                                    f32 dirVec[3] = {-speedX, -speedY, -verticalSpeed};
                                    direction = CPed_GetLocalDirectionOffset(reinterpret_cast<u8*>(this), dirVec);
                                }
                                if (CSurfaceTable_IsSoftLanding(surface) != 0) {
                                    damage *= 0.5f;
                                }
                                InflictDamage(collidingEnt, 0x2F, damage, 0, direction, 0);
                                if (IsPedPlayer() != 0 && fallDamage > 5.0f) {
                                    CPed_Say(this, 0x69);
                                    DMAudio_PlayOneShot(1.0f, 1.0f, &DMAudio, m_audioEntityId, 0x24);
                                }
                                canTakeFallDamage = false;
                            }
                        }
                        if (canTakeFallDamage && fallAnim != NULL &&
                            verticalSpeed < ms_fTimeStep * -0.016f) {
                            InflictDamage(collidingEnt, 0x2F, 15.0f, 0, 2, 0);
                        }
                    }

                    CPedHostInfo* hostInfo = GetPedHostInfo();
                    if (FUN_00125f78(hostInfo) == 0 || m_vecFrictionMoveSpeed.z <= 0.0f) {
                        CVectorPad speed = m_vecFrictionMoveSpeed;
                        speed.z = 0.0f;
                        SetFrictionMoveSpeed(speed);
                        bIsStanding = true;
                    }
                } else {
                    bOnBoat = false;
                }
            }
        }
    }

    CColModel* ourColModel = CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel();
    CColModel* hisColModel = CModelInfo::ms_modelInfoPtrs[collidingEnt->m_nModelIndex]->GetColModel();
    s32 numCollisions = CCollision_ProcessColModels(this, ourColModel, collidingEnt, hisColModel, collidingPoints, 0, 0);
    s32 result = numCollisions;
    if (collidingEnt->m_nModelIndex == 0x159 && m_nPedState != PED_DEAD) {
        result = 0;
    }
    if (result > 0 || belowTorsoCollided != 0) {
        AddCollisionRecord(collidingEnt);
        if (!collidingEnt->IsBuilding()) {
            static_cast<CPhysical*>(collidingEnt)->AddCollisionRecord(this);
        }
        if (result > 0 && (collidingEnt->IsBuilding() || collidingEnt->GetIsStatic())) {
            m_bHasHitWall = true;
        }
    }
    if ((collidingEnt->IsBuilding() || collidingEnt->GetIsStatic()) &&
        bWasStanding && result > 0) {
        for (s32 i = 0; i < result; i++) {
            CColPoint* colPoint = &collidingPoints[i];
            f32 normalX = colPoint->m_vecNormal.x;
            f32 normalY = colPoint->m_vecNormal.y;
            f32 normalZ = colPoint->m_vecNormal.z;
            if (normalZ < -0.99f && IsPedPlayer() != 0) {
                f32 speedX = m_vecFrictionMoveSpeed.x;
                f32 speedY = m_vecFrictionMoveSpeed.y;
                f32 speed2D = CVectorSqrt(speedX * speedX + speedY * speedY);
                if (speed2D < 0.001f) {
                    speed2D = 0.001f;
                }
                normalX = -speedX / speed2D;
                normalY = -speedY / speed2D;
                bHeadStuckInCollision = true;
                m_matrix.pos.z -= 0.05f;
                if (normalZ < 0.0f && normalZ > -1.0f) {
                    normalZ = 0.0f;
                }
            } else {
                f32 length2D = CVectorSqrt(normalX * normalX + normalY * normalY);
                if (length2D != 0.0f) {
                    normalX /= length2D;
                    normalY /= length2D;
                }
            }
            f32 lengthSq = normalX * normalX + normalY * normalY + normalZ * normalZ;
            if (lengthSq > 0.0f) {
                f32 invLength = 1.0f / CVectorSqrt(lengthSq);
                normalX *= invLength;
                normalY *= invLength;
                normalZ *= invLength;
            } else {
                normalX = 1.0f;
            }
            colPoint->m_vecNormal.x = normalX;
            colPoint->m_vecNormal.y = normalY;
            colPoint->m_vecNormal.z = normalZ;
            if (colPoint->m_nSurfaceTypeB == SURFACE_STEEP_CLIFF) {
                bHitSteepSlope = true;
            }
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001f93b0);
#endif

extern "C" {

// 0x001fa3d8
void CPed_SetWeaponLockOnTarget(CPed* ped, CEntity* target) __asm__("FUN_001fa3d8");
void CPed_SetWeaponLockOnTarget(CPed* ped, CEntity* target) {
    if (ped->m_pPointGunAt != NULL) {
        ::CleanUpOldReference(ped->m_pPointGunAt, &ped->m_pPointGunAt);
    }
    ped->m_pPointGunAt = target;
    if (target != NULL) {
        CEntity_RegisterReference(target, &ped->m_pPointGunAt);
        __asm__("nop\n");
    }
}

}

// 0x001fa430
void SetPedAttackEntity(CPed* ped, CEntity* ent) __asm__("FUN_001fa430");
#ifdef NON_MATCHING
void SetPedAttackEntity(CPed* ped, CEntity* ent) {
    if (ped->m_pAttackEntity != NULL) {
        ::CleanUpOldReference(ped->m_pAttackEntity, &ped->m_pAttackEntity);
    }
    ped->m_pAttackEntity = ent;
    if (ent != NULL) {
        CEntity_RegisterReference(ent, &ped->m_pAttackEntity);
    }
}
#else
extern "C" {
void FUN_001fa430(u8* ped, void* ent) {
    if (*(void**)(ped + 0x824) != NULL) {
        ::CleanUpOldReference(*(void**)(ped + 0x824), ped + 0x824);
    }
    *(void**)(ped + 0x824) = ent;
    if (ent != NULL) {
        CEntity_RegisterReference(ent, ped + 0x824);
    }
}
}
#endif

// 0x001fa480
void particleProduceFootSplash(f32 size, CPed* ped, const CVectorPad& pos, s32 count) __asm__("FUN_001fa480");
#ifdef NON_MATCHING
void particleProduceFootSplash(f32 size, CPed* ped, const CVectorPad& pos, s32 count) {
    u32 rgba = 0x20202020;
    const CVectorPad& forward = ped->GetForward();
    for (s32 i = 0; i < count; i++) {
        CVectorPad p;
        CVectorPad dir;
        p.x = pos.x + RandFloat01() * 0.2f - 0.1f;
        p.y = pos.y + RandFloat01() * 0.2f - 0.1f;
        p.z = pos.z;
        p.pad = pos.pad;
        dir.x = forward.x * -0.05f;
        dir.y = forward.y * -0.05f;
        dir.z = forward.z * -0.05f;
        dir.pad = 0.0f;
        u32 r = GetRandomNumber();
        CParticle_AddParticleColor(size, 0x26, &p, &dir, 0, &rgba, 0, 0, r & 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fa480);
#endif

// 0x001fa600
void particleProduceFootDust(f32 size, CPed* ped, const CVectorPad& pos, s32 count) __asm__("FUN_001fa600");
#ifdef NON_MATCHING
void particleProduceFootDust(f32 size, CPed* ped, const CVectorPad& pos, s32 count) {
    u32 rgba = 0;
    switch (ped->m_nSurfaceTouched) {
    case SURFACE_TARMAC:
    case SURFACE_GRAVEL:
    case SURFACE_PAVEMENT:
    case SURFACE_SAND:
    case SURFACE_SAND_BEACH:
    case SURFACE_CONCRETE_BEACH:
        for (s32 i = 0; i < count; i++) {
            CVectorPad p;
            CVectorPad dir;
            p.x = pos.x + -0.1f + 0.2f * RandFloat01();
            p.y = pos.y + -0.1f + 0.2f * RandFloat01();
            p.z = pos.z;
            p.pad = pos.pad;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 0.0f;
            dir.pad = 0.0f;
            CParticle_AddParticleColor(size, 0x33, &p, &dir, 0, &rgba, 0, 0, 0);
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fa600);
#endif

// 0x001fa740
#ifdef NON_MATCHING
void CPed::TransformToNode(CVectorPad& pos, s32 node) {
    void* hier = GetAnimHierarchyFromSkinClump(m_pRwObject);
    s32 idx = RpHAnimIDGetIndex(hier, m_pFrames[node]->m_nBoneId);
    s32 mats = RpHAnimHierarchyGetMatrixArray(hier);
    TransformPoints4f(&pos, &pos, 1, reinterpret_cast<void*>(mats + idx * 0x40));
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fa740);
#endif

// 0x001fa7d0
s32 GetPedBoneMatrix(CPed* ped, s32 boneId) __asm__("FUN_001fa7d0");
#ifdef NON_MATCHING
s32 GetPedBoneMatrix(CPed* ped, s32 boneId) {
    void* hier = GetAnimHierarchyFromSkinClump(ped->m_pRwObject);
    s32 idx = RpHAnimIDGetIndex(hier, boneId);
    s32 mats = RpHAnimHierarchyGetMatrixArray(hier);
    return mats + idx * 0x40;
}
#else
extern "C" {
s32 FUN_001fa7d0(u8* ped, s32 boneId) {
    void* hier = GetAnimHierarchyFromSkinClump(*(void**)(ped + 0x50));
    s32 idx = RpHAnimIDGetIndex(hier, boneId);
    s32 mats = RpHAnimHierarchyGetMatrixArray(hier);
    return mats + idx * 0x40;
}
}
#endif
extern "C" {
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped2", func_001FA828);

}

// 0x001fa830
#ifdef NON_MATCHING
s32 CPed::IsFreeAimBlocked() {
    s32 state = m_nPedState;
    if (state != 0x2D && state != 0x2E) {
        if (state == 0x30) {
            return 1;
        }
        if ((m_nPedFlags0 & 1ULL) == 0) {
            if (state != PED_DEAD && state != 0x39) {
                return 1;
            }
        }
        if ((m_nPedFlags & 0x1000ULL) != 0) {
            if (state != PED_DEAD && state != 0x39) {
                return 1;
            }
        }
        if (state != 0x11) {
            return 0;
        }
        CPedHostInfo* hostInfo = GetPedHostInfo();
        s32 animGroupId = hostInfo->GetAnimGroupId();
        CPedAnimGroupInfo* animGroups = *reinterpret_cast<CPedAnimGroupInfo**>(gModelInfo + 8);
        if (((animGroups[animGroupId].m_nFlags >> 0x2C) & 2) == 0) {
            return 0;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fa830);
#endif

// 0x001fa930
#ifdef NON_MATCHING
void CPed::PlayFootSteps() {
    s32 state = m_nPedState;
    if (state == 0x38 || state == 0x3D || state == 0x3F || state == 0x2E || state == 0x2D || state == 0x30) {
        return;
    }

    bool footPosRValid = false;
    bool footPosLValid = false;
    CAnimBlendAssociation* assocList = reinterpret_cast<CAnimBlendAssociation*>(AnimPlugin_GetAnimDataFirstWord(m_pRwObject));
    CAnimBlendAssociation* walkRunAssoc = NULL;
    CVectorPad footPosR;
    CVectorPad footPosL;
    footPosR.x = 0.0f;
    footPosR.y = 0.0f;
    footPosR.z = 0.0f;
    footPosR.pad = 0.0f;
    footPosL.x = 0.0f;
    footPosL.y = 0.0f;
    footPosL.z = 0.0f;
    footPosL.pad = 0.0f;

    bool isNotSkater = (m_pedStats != *reinterpret_cast<CPedStats**>(CPedStats_ms_apPedStats + 0x9C));
    if ((m_nPedFlags2 & 0x3000ULL) != 0) {
        u32 timer = m_nDeathTime;
        if (timer != 0 && timer < 300) {
            m_nDeathTime = timer - 1;
            if (timer - 1 == 0) {
                m_nPedFlags2 &= ~0x3000ULL;
            }
        }
    }
    if (!bIsStanding) {
        return;
    }
    if (m_nMoveState == 5) {
        for (CAnimBlendAssociation* assoc = assocList; assoc != NULL; assoc = assoc->m_pNext) {
            if ((assoc->m_nFlags & ASSOC_WALK) != 0) {
                walkRunAssoc = assoc;
            }
        }
    } else {
        for (CAnimBlendAssociation* assoc = assocList; assoc != NULL; assoc = assoc->m_pNext) {
            s16 animId = assoc->m_nAnimId;
            if (animId == 2 || animId == 3 || animId == 4 || animId == 5) {
                walkRunAssoc = assoc;
            }
        }
    }
    f32 speed = CVectorSqrt(m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                            m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y +
                            m_vecFrictionMoveSpeed.z * m_vecFrictionMoveSpeed.z);
    const CVectorPad& forward = m_matrix.up;
    const CVectorPad& right = m_matrix.right;
    if (walkRunAssoc != NULL) {
        f32 currentTime = walkRunAssoc->m_fCurrentTime;
        f32 stepStart = 0.06666667f;
        f32 stepEnd = walkRunAssoc->m_pHierarchy->m_fTotalTime * 0.5f + stepStart;
        f32 timeStep = walkRunAssoc->m_fTimeStep;
        if (isNotSkater) {
            if (currentTime >= stepStart && currentTime - timeStep < stepStart) {
                if (speed > 0.03f) {
                    DMAudio_PlayOneShot(1.0f, 1.0f, &DMAudio, m_audioEntityId, 0x21);
                }
                TransformToNode(footPosL, 9);
                footPosLValid = true;
                CVectorPad pos;
                pos.x = footPosL.x + forward.x * 0.2f;
                pos.y = footPosL.y + forward.y * 0.2f;
                pos.z = (footPosL.z - 0.1f) + forward.z * 0.2f;
                pos.pad = footPosL.pad;
                if ((m_nPedFlags2 & 0x3000ULL) != 0) {
                    if ((m_nPedFlags2 & 0x3000ULL) == 0x1000ULL) {
                        CShadows_AddPermanentShadow(forward.x * 0.16f, forward.y * 0.16f, right.x * 0.16f, right.y * 0.16f,
                                     4.0f, 1.0f, 1, gpFootprintTex, &pos, 0xFF, 100, 0, 0, 3000);
                    }
                    u32 timer = m_nDeathTime;
                    if (timer < 0x15) {
                        m_nDeathTime = 0;
                        m_nPedFlags2 &= ~0x3000ULL;
                    } else {
                        m_nDeathTime = timer - 0x14;
                    }
                }
                if (m_nSurfaceTouched == SURFACE_SAND || m_nSurfaceTouched == SURFACE_SAND_BEACH) {
                    CShadows_AddPermanentShadow(forward.x * -0.26f, forward.y * -0.26f, right.x * 0.1f, right.y * 0.1f,
                                 4.0f, 1.0f, 1, gpShadowPedTex, &pos, 0x32, 0xFA, 0xFA, 0x32, 5000);
                }
                if (Rain <= 0.1f || CCullZones_CamNoRain() != 0 || CCullZones_PlayerNoRain() != 0) {
                    if (IsPedPlayer() != 0) {
                        particleProduceFootDust(0.0f, this, pos, 4);
                    }
                }
            } else if (currentTime >= stepEnd && currentTime - timeStep < stepEnd) {
                if (speed > 0.03f) {
                    DMAudio_PlayOneShot(1.0f, 1.0f, &DMAudio, m_audioEntityId, 0x22);
                }
                TransformToNode(footPosR, 10);
                footPosRValid = true;
                CVectorPad pos;
                pos.x = footPosR.x + forward.x * 0.2f;
                pos.y = footPosR.y + forward.y * 0.2f;
                pos.z = (footPosR.z - 0.1f) + forward.z * 0.2f;
                pos.pad = footPosR.pad;
                if ((m_nPedFlags2 & 0x3000ULL) != 0) {
                    if ((m_nPedFlags2 & 0x3000ULL) == 0x1000ULL) {
                        CShadows_AddPermanentShadow(forward.x * 0.12f, forward.y * 0.12f, right.x * 0.12f, right.y * 0.12f,
                                     4.0f, 1.0f, 1, gpFootprintTex, &pos, 0xFF, 100, 0, 0, 3000);
                    }
                    u32 timer = m_nDeathTime;
                    if (timer < 0x15) {
                        m_nDeathTime = 0;
                        m_nPedFlags2 &= ~0x3000ULL;
                    } else {
                        m_nDeathTime = timer - 0x14;
                    }
                }
                if (isNotSkater && (m_nSurfaceTouched == SURFACE_SAND || m_nSurfaceTouched == SURFACE_SAND_BEACH)) {
                    CShadows_AddPermanentShadow(forward.x * -0.26f, forward.y * -0.26f, right.x * 0.14f, right.y * 0.14f,
                                 4.0f, 1.0f, 1, gpShadowPedTex, &pos, 0x32, 0xFA, 0xFA, 0x32, 5000);
                }
                if (Rain <= 0.1f || CCullZones_CamNoRain() != 0 || CCullZones_PlayerNoRain() != 0) {
                    if (IsPedPlayer() != 0) {
                        particleProduceFootDust(0.0f, this, pos, 4);
                    }
                } else {
                    particleProduceFootSplash(0.15f, this, pos, 4);
                }
            }
        } else {
            f32 animMid = (walkRunAssoc->m_nAnimId == 2) ? 0.53333336f : 0.33333334f;
            f32 volume = 1.0f;
            switch (CSurfaceTable_GetAdhesionGroup(m_nSurfaceTouched)) {
            case 3:
                if ((GetRandomNumber() & 0x7F) == 0) {
                    SetFall(0, 0x1E, 0);
                } else {
                    m_vecAnimMoveDelta.x *= 0.5f;
                    m_vecAnimMoveDelta.y *= 0.5f;
                }
                volume = 0.5f;
                break;
            case 4:
                if ((GetRandomNumber() & 0x3F) == 0) {
                    SetFall(0, 0x1E, 0);
                } else {
                    m_vecAnimMoveDelta.x *= 0.2f;
                    m_vecAnimMoveDelta.y *= 0.2f;
                }
                volume = 0.2f;
                break;
            case 5:
                volume = 0.2f;
                m_vecAnimMoveDelta.x *= 0.3f;
                m_vecAnimMoveDelta.y *= 0.3f;
                break;
            }
            if (volume > 0.2f && ((currentTime > 0.0f && currentTime - timeStep <= 0.0f) ||
                                  (currentTime > animMid && currentTime - timeStep <= animMid))) {
                f32 soundCode = (f32)(((s32)walkRunAssoc->m_nAnimId << 8) | ((s32)(volume * 127.0f) & 0xFF));
                DMAudio_PlayOneShot(soundCode, 1.0f, &DMAudio, m_audioEntityId, 0xBE);
            }
        }
        m_fField8FC = walkRunAssoc->m_fCurrentTime;
    } else {
        m_fField8FC = 10.0f;
        if (IsPedPlayer() != 0 && (m_nPedFlags0 & 0x2000ULL) != 0) {
            if (!footPosLValid) {
                TransformToNode(footPosL, 9);
            }
            CVectorPad posL;
            posL.x = footPosL.x + forward.x * 0.2f;
            posL.y = footPosL.y + forward.y * 0.2f;
            posL.z = (footPosL.z - 0.1f) + forward.z * 0.2f;
            posL.pad = footPosL.pad;
            if ((m_nPedFlags2 & 0x3000ULL) != 0) {
                if ((m_nPedFlags2 & 0x3000ULL) == 0x1000ULL) {
                    CShadows_AddPermanentShadow(forward.x * 0.16f, forward.y * 0.16f, right.x * 0.16f, right.y * 0.16f,
                                 4.0f, 1.0f, 1, gpFootprintTex, &posL, 0xFF, 100, 0, 0, 3000);
                }
                u32 timer = m_nDeathTime;
                if (timer < 0x15) {
                    m_nDeathTime = 0;
                    m_nPedFlags2 &= ~0x3000ULL;
                } else {
                    m_nDeathTime = timer - 0x14;
                }
            }
            if (isNotSkater && (m_nSurfaceTouched == SURFACE_SAND || m_nSurfaceTouched == SURFACE_SAND_BEACH)) {
                CShadows_AddPermanentShadow(forward.x * -0.26f, forward.y * -0.26f, right.x * 0.14f, right.y * 0.14f,
                             4.0f, 1.0f, 1, gpShadowPedTex, &posL, 5, 0xFA, 0xFA, 0x32, 5000);
            }
            if (!footPosRValid) {
                TransformToNode(footPosR, 10);
            }
            CVectorPad posR;
            posR.x = footPosR.x + forward.x * 0.2f;
            posR.y = footPosR.y + forward.y * 0.2f;
            posR.z = (footPosR.z - 0.1f) + forward.z * 0.2f;
            posR.pad = footPosR.pad;
            if ((m_nPedFlags2 & 0x3000ULL) != 0) {
                if ((m_nPedFlags2 & 0x3000ULL) == 0x1000ULL) {
                    CShadows_AddPermanentShadow(forward.x * 0.12f, forward.y * 0.12f, right.x * 0.12f, right.y * 0.12f,
                                 4.0f, 1.0f, 1, gpFootprintTex, &posR, 0xFF, 100, 0, 0, 3000);
                }
                u32 timer = m_nDeathTime;
                if (timer < 0x15) {
                    m_nDeathTime = 0;
                    m_nPedFlags2 &= ~0x3000ULL;
                } else {
                    m_nDeathTime = timer - 0x14;
                }
            }
            if (isNotSkater && (m_nSurfaceTouched == SURFACE_SAND || m_nSurfaceTouched == SURFACE_SAND_BEACH)) {
                CShadows_AddPermanentShadow(forward.x * -0.26f, forward.y * -0.26f, right.x * 0.14f, right.y * 0.14f,
                             4.0f, 1.0f, 1, gpShadowPedTex, &posR, 5, 0xFA, 0xFA, 0x32, 5000);
            }
        }
    }
    if (m_nSurfaceTouched != SURFACE_WATER) {
        return;
    }
    u32 waterColor = 0xC4FFFFFF;
    f32 vx = m_vecFrictionMoveSpeed.x;
    f32 vy = m_vecFrictionMoveSpeed.y;
    f32 speedSq = vx * vx + vy * vy;
    if (speedSq > 0.0009f && ((m_FrameCounter ^ 1) & 1) != 0 && speedSq > 0.0169f) {
        f32 size = CVectorSqrt(speedSq) * 2.0f;
        if (size < 0.25f) {
            size = 0.25f;
        }
        if (size > 0.75f) {
            size = 0.75f;
        }
        CVectorPad pos;
        pos.x = m_matrix.pos.x + forward.x * 0.3f;
        pos.y = m_matrix.pos.y + forward.y * 0.3f;
        pos.z = (m_matrix.pos.z + forward.z * 0.3f) - 1.2f;
        pos.pad = 0.0f;
        CVectorPad dir;
        dir.x = vx * -0.75f;
        dir.y = vy * -0.75f;
        dir.z = RandFloat01() * 0.02f + 0.01f;
        dir.pad = 0.0f;
        u32 rgba = 0;
        SetRGBA(&rgba, 0, 0, 0, 0);
        CParticle_AddParticleColor(size * 0.5f, 0x2C, &pos, &dir, 0, &rgba, 0, 0, 0);
        CParticle_AddParticleColor(size, 0x42, &pos, &dir, 0, &waterColor, 0, 0, 0);
    }
    if (m_nPedState == 0x2B || m_nPedState == 0x2C) {
        CVectorPad pos;
        pos.x = m_matrix.pos.x;
        pos.y = m_matrix.pos.y;
        pos.z = m_matrix.pos.z - 0.1f;
        pos.pad = m_matrix.pos.pad;
        CVectorPad dir;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.075f;
        dir.pad = 0.0f;
        u32 rgba[2];
        SetRGBA(rgba, 0, 0, 0, 0);
        CParticle_AddParticleColor(0.005f, 0x2C, &pos, &dir, 0, rgba, 0, 0, 0);
        dir.x += RandFloat01() * 0.1f - 0.05f;
        dir.y += RandFloat01() * 0.1f - 0.05f;
        dir.z -= RandFloat01() * 0.025f + 0.025f;
        CParticle_AddParticleColor(0.5f, 0x42, &pos, &dir, 0, &waterColor, 0, 0, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fa930);
#endif

// 0x001fbaf8
#ifdef NON_MATCHING
u32 CPed::GetLocalDirection(f32 heading, const CVector2D& posOffset) {
    f32 angle = 0.0f;
    if (-posOffset.x != 0.0f || posOffset.y != 0.0f) {
        angle = CVectorAtan2(-posOffset.x, posOffset.y);
    }
    angle = (angle - heading) + 0.7853982f;
    while (angle < 0.0f) {
        angle += 6.2831855f;
    }
    s32 direction = (s32)(angle * 0.63661975f);
    while (direction > 3) {
        direction -= 4;
    }
    return (u32)(direction & 0xFF);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fbaf8);
#endif

extern "C" {

// 0x001fbbf0
u32 FUN_001fbbf0(u8* ped, f32* dir) {
    return CPed::GetLocalDirection(*reinterpret_cast<f32*>(ped + 0x8E0), *reinterpret_cast<CVector2D*>(dir));
}

}

// 0x001fbc10
void SetPedAvoidObject(CPed* ped, CEntity* ent) __asm__("FUN_001fbc10");
#ifdef NON_MATCHING
void SetPedAvoidObject(CPed* ped, CEntity* ent) {
    f32 pos[4];
    if (ped->IsPathAvoidanceEnabled() == 0) {
        s32 time = (ped->m_nMoveState == 2 || ped->m_nMoveState == 6) ? 2000 : 250;
        CPed_GetSeekTarget(ped);
        CPed* obj = ped->m_pedInObjective;
        CPed_GetSeekPosition(pos, ped);
        SetFollowPath(0.0f, ped, pos, ped->m_nMoveState, ent, reinterpret_cast<s32>(obj), time);
    }
}
#else
extern "C" {
void FUN_001fbc10(u8* ped, void* ent) {
    f32 pos[4];
    if (reinterpret_cast<CPed*>(ped)->IsPathAvoidanceEnabled() == 0) {
        s32 time = (*(s32*)(ped + 0x8D4) == 2 || *(s32*)(ped + 0x8D4) == 6) ? 2000 : 0xFA;
        CPed_GetSeekTarget(ped);
        s32 obj = *(s32*)(ped + 0x8A0);
        CPed_GetSeekPosition(pos, ped);
        SetFollowPath(0.0f, ped, pos, *(s32*)(ped + 0x8D4), ent, obj, time);
    }
}
}
#endif

// 0x001fbcb0
#ifdef NON_MATCHING
void CPed::SetDirectionToWalkAroundObject(CEntity* obj) {
    if (IsPathAvoidanceEnabled() != 0 &&
        !obj->IsBuilding() && !obj->IsDummy()) {
        m_nPedStateTimer = FloatToInt((f32)CTimer::GetTimeInMilliseconds() + 200.0f);
        return;
    }

    CColModel* objColModel = CModelInfo::ms_modelInfoPtrs[obj->m_nModelIndex]->GetColModel();
    CVectorPad objColMin = objColModel->m_boundBox.m_vecMin;
    CVectorPad objColMax = objColModel->m_boundBox.m_vecMax;
    CVectorPad objColCenter = (objColMin + objColMax) * 0.5f;

    CObjectPlaceable objMatrix;
    objMatrix.m_matrix = obj->m_matrix;
    objMatrix.m_pMatrix = NULL;
    objMatrix.m_nFlags &= ~1ULL;

    f32 dirToSet = 0.0f;
    if (-obj->GetMatrix().up.x != 0.0f || obj->GetMatrix().up.y != 0.0f) {
        dirToSet = CVectorAtan2(-obj->GetMatrix().up.x, obj->GetMatrix().up.y);
    }

    if (m_nMoveState == 1 || m_nMoveState == 0) {
        return;
    }

    const u16* modelIndices = reinterpret_cast<const u16*>(gpModelIndices);
    const s16 modelIndex = obj->m_nModelIndex;
    if (CharCreatedBy != MISSION_CHAR && modelIndex == modelIndices[0x36 / 2]) {
        bool isRunning = (m_nMoveState == 4 || m_nMoveState == 5);
        CPed_SetFlee(this, obj, 5000);
        m_nPedFlags0 |= 0x40000000ULL;
        ClearNextPathNode(this);
        if (!isRunning) {
            ::SetMoveState(this, 2);
        }
        return;
    }

    CVectorPad adjustedColMin(objColMin.x - 0.35f, objColMin.y - 0.35f, 0.0f);
    CVectorPad adjustedColMax(objColMax.x + 0.35f, objColMax.y + 0.35f, 0.0f);

    f32 checkIntervalInDist = (objColMax.y - objColMin.y) * 0.1f;
    if (checkIntervalInDist < 0.5f) {
        checkIntervalInDist = 0.5f;
    }
    f32 intervalZ = (objColMax.z - objColMin.z) * 0.5f;
    if (intervalZ < checkIntervalInDist) {
        checkIntervalInDist = intervalZ;
    }
    f32 intervalX = (adjustedColMax.x - adjustedColMin.x) * 0.5f;
    if (intervalX < checkIntervalInDist) {
        checkIntervalInDist = intervalX;
    }

    bool objUpsideDown = (objMatrix.m_matrix.at.z < 0.0f);
    f32 distLimitForTimer = 8.0f;
    bool isTrafficLight =
        modelIndex == modelIndices[2 / 2] ||
        modelIndex == modelIndices[10 / 2] ||
        modelIndex == modelIndices[0xC / 2];
    if (isTrafficLight) {
        checkIntervalInDist = 0.4f;
        if (objMatrix.m_matrix.at.z > 0.57f) {
            objColCenter.x = adjustedColMax.x - 0.25f;
            objColCenter = objMatrix.m_matrix * objColCenter;
            distLimitForTimer = 0.75f;
        } else {
            f32 minXY = (adjustedColMin.y < adjustedColMin.x) ? adjustedColMin.y : adjustedColMin.x;
            f32 maxXY = (adjustedColMax.x < adjustedColMax.y) ? adjustedColMax.y : adjustedColMax.x;
            adjustedColMin.x = minXY * 1.2f;
            adjustedColMax.x = maxXY * 1.2f;
            adjustedColMin.y = objColMin.z * 1.2f;
            adjustedColMax.y = objColMax.z * 1.2f;
            dirToSet = 0.0f;
            if (-objMatrix.m_matrix.at.x != 0.0f || objMatrix.m_matrix.at.y != 0.0f) {
                dirToSet = CVectorAtan2(-objMatrix.m_matrix.at.x, objMatrix.m_matrix.at.y);
            }
            objMatrix.m_matrix.SetRotateZOnly(dirToSet);
            objMatrix.m_matrix.pos = obj->m_matrix.pos;
            objColCenter = obj->GetPosition();
        }
        objUpsideDown = false;
    } else {
        objColCenter = objMatrix.m_matrix * objColCenter;
    }

    const f32 oldRotDest = m_fRotationDest;
    f32 centerDx = objColCenter.x - m_matrix.pos.x;
    f32 centerDy = objColCenter.y - m_matrix.pos.y;
    f32 angleToFaceObjCenter = 0.0f;
    if (-centerDx != 0.0f || centerDy != 0.0f) {
        angleToFaceObjCenter = CVectorAtan2(-centerDx, centerDy);
    }
    f32 angleDiff = CGeneral::LimitRadianAngle(dirToSet - angleToFaceObjCenter);
    f32 objTopRightHeading = 0.0f;
    if ((adjustedColMax.x - adjustedColMin.x) != 0.0f ||
        (adjustedColMax.y - adjustedColMin.y) != 0.0f) {
        objTopRightHeading =
            CVectorAtan2(adjustedColMax.x - adjustedColMin.x,
                         adjustedColMax.y - adjustedColMin.y);
    }

    f32 checkIntervalInTime = 0.0f;
    if (IsPedPlayer() != 0) {
        if (reinterpret_cast<CPed*>(FindPlayerPed())->m_fMoveSpeed > 0.0f) {
            checkIntervalInTime = 2.0f / reinterpret_cast<CPed*>(FindPlayerPed())->m_fMoveSpeed;
        }
    } else {
        if (m_nMoveState == 4 || m_nMoveState == 5) {
            checkIntervalInTime = 0.5f;
        } else if (m_nMoveState == 2 || m_nMoveState == 6) {
            checkIntervalInTime = 2.0f;
        }
    }

    bool goingToEnterCar = false;
    bool goingToEnterCarAndItsVan = false;
    if (CPed_GetSeekTarget(this) == obj && obj->IsVehicle() &&
        (m_objective == 0x12 || m_objective == 0x11 || m_objective == 0x1F)) {
        goingToEnterCar = true;
        if (IsPedPlayer() != 0) {
            checkIntervalInTime = 0.0f;
        }
        goingToEnterCarAndItsVan = static_cast<CVehicle*>(obj)->m_bIsVan != 0;
    }

    u8 corners[4];
    corners[0] = 0;
    corners[1] = 0;
    corners[2] = 0;
    corners[3] = 0;

    if (m_collidingThingTimer < CTimer::GetTimeInMilliseconds() ||
        m_collidingEntityWhileFleeing != obj) {
        bool collidingThingChanged = obj->IsVehicle() && !objUpsideDown;

        if (collidingThingChanged) {
            CEntity* obstacle;
            CVectorPad probePos;

            probePos = objMatrix.m_matrix *
                       CVectorPad(adjustedColMin.x + checkIntervalInDist * 0.7f,
                                  adjustedColMax.y - checkIntervalInDist * 0.7f, 0.0f);
            probePos.z += 0.6f;
            obstacle = CWorld::TestSphereAgainstWorld(checkIntervalInDist, &probePos, obj,
                                                      1, 1, 0, 1, 0, 0, 0, 0);
            if (obstacle != NULL) {
                s32 mask = obstacle->GetEntityTypeMask();
                if (mask == 2) corners[0] = 1;
                else if (mask == 4) corners[0] = 2;
                else corners[0] = 3;
            }

            probePos = objMatrix.m_matrix *
                       CVectorPad(adjustedColMax.x - checkIntervalInDist * 0.7f,
                                  adjustedColMax.y - checkIntervalInDist * 0.7f, 0.0f);
            probePos.z += 0.6f;
            obstacle = CWorld::TestSphereAgainstWorld(checkIntervalInDist, &probePos, obj,
                                                      1, 1, 0, 1, 0, 0, 0, 0);
            if (obstacle != NULL) {
                s32 mask = obstacle->GetEntityTypeMask();
                if (mask == 2) corners[1] = 1;
                else if (mask == 4) corners[1] = 2;
                else corners[1] = 3;
            }

            probePos = objMatrix.m_matrix *
                       CVectorPad(adjustedColMax.x - checkIntervalInDist * 0.7f,
                                  adjustedColMin.y + checkIntervalInDist * 0.7f, 0.0f);
            probePos.z += 0.6f;
            obstacle = CWorld::TestSphereAgainstWorld(checkIntervalInDist, &probePos, obj,
                                                      1, 1, 0, 1, 0, 0, 0, 0);
            if (obstacle != NULL) {
                s32 mask = obstacle->GetEntityTypeMask();
                if (mask == 2) corners[2] = 1;
                else if (mask == 4) corners[2] = 2;
                else corners[2] = 3;
            }

            probePos = objMatrix.m_matrix *
                       CVectorPad(adjustedColMin.x + checkIntervalInDist * 0.7f,
                                  adjustedColMin.y + checkIntervalInDist * 0.7f, 0.0f);
            probePos.z += 0.6f;
            obstacle = CWorld::TestSphereAgainstWorld(checkIntervalInDist, &probePos, obj,
                                                      1, 1, 0, 1, 0, 0, 0, 0);
            if (obstacle != NULL) {
                s32 mask = obstacle->GetEntityTypeMask();
                if (mask == 2) corners[3] = 1;
                else if (mask == 4) corners[3] = 2;
                else corners[3] = 3;
            }

            if (corners[0] == 0 && corners[1] == 0) {
                CVectorPad p1 = objMatrix.m_matrix *
                                CVectorPad(adjustedColMin.x - 0.3f, adjustedColMax.y + 0.3f, 0.0f);
                CVectorPad p2 = objMatrix.m_matrix *
                                CVectorPad(adjustedColMax.x + 0.3f, adjustedColMax.y + 0.3f, 0.0f);
                CColPoint colPoint;
                CEntity* hitEnt = NULL;
                if (CWorld::ProcessLineOfSight(&p1, &p2, &colPoint, &hitEnt,
                                               1, 1, 0, 1, 0, 0, 0, 0, 0)) {
                    s32 mask = hitEnt->GetEntityTypeMask();
                    if (mask == 2) {
                        corners[0] = 1;
                        corners[1] = 1;
                    } else if (mask == 4) {
                        corners[0] = 2;
                        corners[1] = 2;
                    } else if (mask == 8) {
                        corners[0] = 3;
                        corners[1] = 3;
                    }
                }
            }
            if (corners[2] == 0 && corners[3] == 0) {
                CVectorPad p1 = objMatrix.m_matrix *
                                CVectorPad(adjustedColMax.x + 0.3f, adjustedColMin.y - 0.3f, 0.0f);
                CVectorPad p2 = objMatrix.m_matrix *
                                CVectorPad(adjustedColMin.x - 0.3f, adjustedColMin.y - 0.3f, 0.0f);
                CColPoint colPoint;
                CEntity* hitEnt = NULL;
                if (CWorld::ProcessLineOfSight(&p1, &p2, &colPoint, &hitEnt,
                                               1, 1, 0, 1, 0, 0, 0, 0, 0)) {
                    s32 mask = hitEnt->GetEntityTypeMask();
                    if (mask == 2) {
                        corners[2] = 1;
                        corners[3] = 1;
                    } else if (mask == 4) {
                        corners[2] = 2;
                        corners[3] = 2;
                    } else if (mask == 8) {
                        corners[2] = 3;
                        corners[3] = 3;
                    }
                }
            }
        }

        if (corners[0] != 0 && corners[1] != 0 && corners[2] != 0 && corners[3] != 0) {
            corners[0] = 0;
            corners[1] = 0;
            corners[2] = 0;
            corners[3] = 0;
            collidingThingChanged = false;
        }

        if (!collidingThingChanged) {
            m_walkAroundType = 0;
        } else {
            s16 walkAroundType = 0;
            if (fabsf(angleDiff) < objTopRightHeading) {
                if (!(goingToEnterCar &&
                      (m_vehDoor == CAR_DOOR_LF || m_vehDoor == CAR_DOOR_LR)) &&
                    CGeneral::LimitRadianAngle(m_fRotationDest - angleToFaceObjCenter) <= 0.0f) {
                    if (corners[2] == 1 ||
                        (corners[2] != 0 && corners[0] == 0 && corners[3] == 0)) {
                        walkAroundType = 1;
                    }
                } else {
                    if (corners[3] == 1 ||
                        (corners[3] != 0 && corners[1] == 0 && corners[2] == 0)) {
                        walkAroundType = 2;
                    }
                }
            } else if (fabsf(angleDiff) > 3.1415927f - objTopRightHeading) {
                if (!(goingToEnterCar &&
                      (m_vehDoor == CAR_DOOR_LF || m_vehDoor == CAR_DOOR_LR)) &&
                    CGeneral::LimitRadianAngle(m_fRotationDest - angleToFaceObjCenter) >= 0.0f) {
                    if (corners[1] == 1 ||
                        (corners[1] != 0 && corners[0] == 0 && corners[3] == 0)) {
                        walkAroundType = 4;
                    }
                } else {
                    if (corners[0] == 1 ||
                        (corners[0] != 0 && corners[1] == 0 && corners[2] == 0)) {
                        walkAroundType = 3;
                    }
                }
            } else if ((angleDiff <= 0.0f || objUpsideDown) &&
                       (angleDiff < 0.0f || !objUpsideDown)) {
                if (!goingToEnterCar ||
                    (m_vehDoor != CAR_DOOR_RF && m_vehDoor != CAR_DOOR_RR)) {
                    f32 rotationDiff =
                        CGeneral::LimitRadianAngle(m_fRotationDest - angleToFaceObjCenter);
                    if (rotationDiff < 0.0f) {
                        if (corners[1] == 1 ||
                            (corners[1] != 0 && corners[2] == 0 && corners[3] == 0) ||
                            corners[0] == 1 ||
                            (corners[0] != 0 && corners[2] == 0 && corners[3] == 0)) {
                            walkAroundType = 4;
                        }
                    } else {
                        if (corners[2] == 1 ||
                            (corners[2] != 0 && corners[0] == 0 && corners[1] == 0) ||
                            corners[3] == 1 ||
                            (corners[3] != 0 && corners[0] == 0 && corners[1] == 0)) {
                            walkAroundType = 1;
                        }
                    }
                }
            } else {
                if (!goingToEnterCar ||
                    (m_vehDoor != CAR_DOOR_LF && m_vehDoor != CAR_DOOR_LR)) {
                    f32 rotationDiff =
                        CGeneral::LimitRadianAngle(m_fRotationDest - angleToFaceObjCenter);
                    if (rotationDiff <= 0.0f) {
                        if (corners[3] == 1 ||
                            (corners[3] != 0 && corners[0] == 0 && corners[1] == 0) ||
                            corners[2] == 1 ||
                            (corners[2] != 0 && corners[0] == 0 && corners[1] == 0)) {
                            walkAroundType = 2;
                        }
                    } else {
                        if (corners[0] == 1 ||
                            (corners[0] != 0 && corners[2] == 0 && corners[3] == 0) ||
                            corners[1] == 1 ||
                            (corners[1] != 0 && corners[2] == 0 && corners[3] == 0)) {
                            walkAroundType = 3;
                        }
                    }
                }
            }
            m_walkAroundType = walkAroundType;
        }

        m_collidingEntityWhileFleeing = obj;
        obj->RegisterReference(&m_collidingEntityWhileFleeing);
        m_collidingThingTimer =
            CTimer::GetTimeInMilliseconds() + (CGeneral::GetRandomNumber() & 0xFF) + 0x200;
    }

    CVectorPad localPosToHead;
    localPosToHead.z = 0.0f;
    if (fabsf(angleDiff) < objTopRightHeading) {
        if (goingToEnterCar) {
            const u16 door = m_vehDoor;
            if (goingToEnterCarAndItsVan &&
                (door == CAR_DOOR_LR || door == CAR_DOOR_RR)) {
                return;
            }
            if (door == CAR_DOOR_LF || door == CAR_DOOR_LR ||
                (corners[2] != 0 && corners[3] == 0)) {
                m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet + 1.5707964f);
                localPosToHead.x = adjustedColMin.x;
                localPosToHead.y = adjustedColMin.y;
            } else {
                m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet - 1.5707964f);
                localPosToHead.x = adjustedColMax.x;
                localPosToHead.y = adjustedColMin.y;
            }
        } else {
            if (m_walkAroundType == 1 || m_walkAroundType == 4 ||
                (m_walkAroundType == 0 &&
                 CGeneral::LimitRadianAngle(m_fRotationDest - angleToFaceObjCenter) > 0.0f)) {
                m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet + 1.5707964f);
                localPosToHead.x = adjustedColMin.x;
                localPosToHead.y = adjustedColMin.y;
            } else {
                m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet - 1.5707964f);
                localPosToHead.x = adjustedColMax.x;
                localPosToHead.y = adjustedColMin.y;
            }
        }
    } else if (fabsf(angleDiff) <= 3.1415927f - objTopRightHeading) {
        if (angleDiff > 0.0f) {
            if (goingToEnterCar) {
                const u16 door = m_vehDoor;
                if (goingToEnterCarAndItsVan &&
                    (door == CAR_DOOR_LR || door == CAR_DOOR_RR)) {
                    m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet + 3.1415927f);
                    localPosToHead.x = adjustedColMin.x;
                    localPosToHead.y = adjustedColMin.y;
                    goto got_corner;
                }
                if (door == CAR_DOOR_LF ||
                    (door == CAR_DOOR_LR && !goingToEnterCarAndItsVan)) {
                    return;
                }
            }
            if ((m_walkAroundType != 1 && m_walkAroundType != 2) &&
                (m_walkAroundType != 0 ||
                 CGeneral::LimitRadianAngle(m_fRotationDest - angleToFaceObjCenter) <= 0.0f)) {
                m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet + 3.1415927f);
                localPosToHead.x = adjustedColMin.x;
                localPosToHead.y = adjustedColMin.y;
            } else {
                m_fRotationDest = dirToSet;
                localPosToHead.x = adjustedColMin.x;
                localPosToHead.y = adjustedColMax.y;
            }
        } else {
            if (goingToEnterCar) {
                const u16 door = m_vehDoor;
                if (goingToEnterCarAndItsVan &&
                    (door == CAR_DOOR_RR || door == CAR_DOOR_LR)) {
                    m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet + 3.1415927f);
                    localPosToHead.x = adjustedColMax.x;
                    localPosToHead.y = adjustedColMin.y;
                    goto got_corner;
                }
                if (door == CAR_DOOR_RF ||
                    (door == CAR_DOOR_RR && !goingToEnterCarAndItsVan)) {
                    return;
                }
            }
            if (m_walkAroundType == 3 || m_walkAroundType == 4 ||
                (m_walkAroundType == 0 &&
                 CGeneral::LimitRadianAngle(m_fRotationDest - angleToFaceObjCenter) > 0.0f)) {
                m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet + 3.1415927f);
                localPosToHead.x = adjustedColMax.x;
                localPosToHead.y = adjustedColMin.y;
            } else {
                m_fRotationDest = dirToSet;
                localPosToHead.x = adjustedColMax.x;
                localPosToHead.y = adjustedColMax.y;
            }
        }
    } else {
        if (goingToEnterCar &&
            (!goingToEnterCarAndItsVan ||
             (m_vehDoor != CAR_DOOR_LR && m_vehDoor != CAR_DOOR_RR))) {
            const u16 door = m_vehDoor;
            if (door == CAR_DOOR_LF || door == CAR_DOOR_LR ||
                (corners[1] != 0 && corners[0] == 0)) {
                m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet + 1.5707964f);
                localPosToHead.x = adjustedColMin.x;
                localPosToHead.y = adjustedColMax.y;
            } else {
                m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet - 1.5707964f);
                localPosToHead.x = adjustedColMax.x;
                localPosToHead.y = adjustedColMax.y;
            }
        } else {
            if (m_walkAroundType == 2 || m_walkAroundType == 3 ||
                (m_walkAroundType == 0 &&
                 CGeneral::LimitRadianAngle(m_fRotationDest - angleToFaceObjCenter) > 0.0f)) {
                m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet - 1.5707964f);
                localPosToHead.x = adjustedColMax.x;
                localPosToHead.y = adjustedColMax.y;
            } else {
                m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet + 1.5707964f);
                localPosToHead.x = adjustedColMin.x;
                localPosToHead.y = adjustedColMax.y;
            }
        }
    }

got_corner:
    if (objUpsideDown) {
        localPosToHead.x = -localPosToHead.x;
    }
    CVectorPad worldPos = objMatrix.m_matrix * localPosToHead;
    m_actionX = worldPos.x;
    m_actionY = worldPos.y;

    f32 dx = worldPos.x - m_matrix.pos.x;
    f32 dy = worldPos.y - m_matrix.pos.y;
    f32 heading = 0.0f;
    if (-dx != 0.0f || dy != 0.0f) {
        heading = CVectorAtan2(-dx, dy);
    }
    f32 newDest = CGeneral::LimitRadianAngle(heading);
    m_fRotationDest = newDest;
    if (newDest == m_fRotationCur && (m_nPedFlags0 & 0x8000ULL) != 0) {
        if (newDest == oldRotDest) {
            m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet + 3.1415927f);
        } else {
            m_fRotationDest = oldRotDest;
        }
    }

    f32 dist = CVectorSqrt(dx * dx + dy * dy);
    if (dist <= 0.5f) {
        dist = 0.5f;
    }
    if (dist > distLimitForTimer) {
        dist = distLimitForTimer;
    }
    m_nPedStateTimer = FloatToInt((f32)CTimer::GetTimeInMilliseconds() +
                                    dist * checkIntervalInTime * 280.0f);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fbcb0);
#endif

// 0x001fd9e0
#ifdef NON_MATCHING
bool CPed::IsPedInControl() {
    return m_nPedState < 0x29 && !bIsInTheAir && !bIsLanding && m_fHealth > 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fd9e0);
#endif

// 0x001fda30
#ifdef NON_MATCHING
bool CPed::CanUsePartialAnim(CAnimBlendAssociation* assoc) {
    switch (m_nPedState) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 0xB:
    case 0x18:
    case 0x19:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x37:
        return true;
    default:
        return false;
    case 0x10:
        return (assoc->m_nFlags & ASSOC_PARTIAL) != 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fda30);
#endif

// 0x001fda78
#ifdef NON_MATCHING
bool CPed::IsPedShootable() {
    return m_nPedState < 50;
}
#else
extern "C" {
bool FUN_001fda78(u8* ped) {
    return *(s32*)(ped + 0x8C4) < 0x32;
}
}
#endif

// 0x001fda88
#ifdef NON_MATCHING
bool CPed::CanPedReturnToState() {
    s32 state = m_nPedState;
    if (state < 0x29 && state != 0x16 && state != 0x10 && state != 0x11 &&
        state != 0x1F && state != 0xC && state != 2 && state != 0x27) {
        return true;
    }
    return false;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fda88);
#endif

// 0x001fdae0
#ifdef NON_MATCHING
bool CPed::CanSetPedState() {
    if (DyingOrDead()) {
        return false;
    }
    s32 state = m_nPedState;
    if (state == 0x41 || state == 0x3D || state == 0x3B || state == 0x3E) {
        return false;
    }
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fdae0);
#endif

// 0x001fdb28
#ifdef NON_MATCHING
bool CPed::CanStrafeOrMouseControl() {
    s32 state = m_nPedState;
    return state == 0 || state == 1 || state == 8 || state == 9 ||
           state == 0x10 || state == 0x11 || state == 0x16 ||
           state == 0x2B || state == 0x2C;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fdb28);
#endif

extern "C" {
INCLUDE_ASM("asm/nonmatchings/ped2", func_001FDB98);
}

// 0x001fddb0
#ifdef NON_MATCHING
void CPed::PedLandCB(CAnimBlendAssociation* assoc, CPed* ped) {
    if (assoc != NULL) {
        assoc->m_fBlendDelta = -1000.0f;
    }
    ped->bIsLanding = false;
    if (ped->m_nPedState == 0x2B || ped->m_nPedState == 0x2C) {
        ped->RestorePreviousState();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fddb0);
#endif

// 0x001fde18
#ifdef NON_MATCHING
void CPed::PedSetOutCarCB(CAnimBlendAssociation* assoc, CPed* ped) {
    CVehicle* veh = ped->m_pMyVehicle;
    bool startedToRun = false;
    ped->m_nFlags = (ped->m_nFlags & ~0x200ULL) | 0x200ULL;
    ped->m_nPhysicalFlags2 |= 1ULL;
    ped->m_actionX = 0.0f;
    ped->m_actionY = 0.0f;
    ped->bVehExitWillBeInstant = false;
    if (veh != NULL && veh->m_vehType == 1) {
        ped->ApplyMoveSpeed();
    }
    if (ped->m_objective == 0x10) {
        ped->RestorePreviousObjective();
    } else if (ped->m_objective == 0x26) {
        ped->m_fHealth = 0.0f;
        CPed_SetDie(4.0f, 0.5f, ped, 0x28, 0);
    }
    if (ped->m_objective == 0x11 || ped->m_objective == 0x12) {
        ped->QuitEnteringCar();
    }
    ped->SetInVehicle(0);
    if (veh != NULL && (veh->m_vehType == 0 || veh->m_vehType == 6 || veh->m_vehType == 2)) {
        f32 lowerSphere[6] = {ped->m_matrix.pos.x, ped->m_matrix.pos.y, ped->m_matrix.pos.z - 0.2f, 0.0f, 0.0f, 0.2f};
        bool collided = false;
        CWorld_pIgnoreEntity = (s32)veh;
        if (CWorld_TestSphereAgainstWorld(0.4f, lowerSphere, veh, 1, 1, 0, 0, 0, 0) != 0) {
            collided = true;
        } else {
            f32 upperSphere[6] = {ped->m_matrix.pos.x, ped->m_matrix.pos.y, ped->m_matrix.pos.z + 0.2f, 0.0f, 0.0f, 0.2f};
            if (CWorld_TestSphereAgainstWorld(0.4f, upperSphere, veh, 1, 1, 0, 0, 0, 0) != 0 ||
                CWorld_GetIsLineOfSightClear(&veh->m_matrix.pos, &ped->m_matrix.pos, 1, 0, 0, 1, 0, 0) == 0) {
                collided = true;
            }
        }
        CWorld_pIgnoreEntity = 0;
        if (collided) {
            FUN_0027a2a8(ped);
        }
        CWorld_pIgnoreEntity = 0;
    }
    s32 oldPedState = ped->m_nPedState;
    ped->SetPedState(0x45);
    ped->SetMyVehicle(NULL);
    if (oldPedState == 0x3F) {
        if (ped->m_nPedType == PEDTYPE_COP) {
            CPed_ResetPedState(reinterpret_cast<u8*>(ped));
            if (ped->m_nUnk928 == 5 && veh != NULL && veh->m_pDriver == ped) {
                DMAudio_PlayOneShot(0.0f, 1.0f, &DMAudio, ped->m_audioEntityId, 0x6E);
            }
        } else {
            ped->RestorePreviousState();
        }
        if (!ped->IsPlayer()) {
            u64 flags0 = ped->m_nPedFlags0;
            if (ped->bFleeAfterExitingCar && veh != NULL &&
                (CPed_IsGangMember(ped) == 0 || ped->CharCreatedBy == 2)) {
                ped->bFleeAfterExitingCar = false;
                f32 fleePos[2] = {veh->m_matrix.pos.x, veh->m_matrix.pos.y};
                CPed_SetFleePos(ped, fleePos, 12000);
                ped->bUsePedNodeSeek = true;
                ClearNextPathNode(ped);
                if ((GetRandomNumber() & 1) == 0 && ped->m_pedStats->m_fear < 'G') {
                    ped->SetMoveState(4);
                    CPed_Say(ped, 0x8E);
                } else {
                    ped->SetMoveState(5);
                    CPed_Say(ped, 0x77);
                }
                startedToRun = true;
                CPed_SetLastPedState(ped, 5);
            } else if (ped->bWanderPathAfterExitingCar) {
                s64 r = Mul64(GetRandomNumber(), 8);
                CPed_SetWanderPath(ped, (s8)((u64)(r << 1) >> 0x20));
                ped->bWanderPathAfterExitingCar = false;
                if (ped->m_nPedType == PEDTYPE_PROSTITUTE) {
                    CPed_SetObjectiveTimer(ped, 30000);
                }
                CPed_SetLastPedState(ped, 0);
            } else if (ped->bGonnaKillTheCarJacker) {
                ped->m_nPedFlags0 = flags0 & 0xBFFF7FFFFFFFFFFFULL;
                if (CPed_IsGangMember(ped) != 0 && ped->CharCreatedBy != 2) {
                    CPed* player = reinterpret_cast<CPed*>(FindPlayerPed());
                    f32 dx = ped->m_matrix.pos.x - player->m_matrix.pos.x;
                    f32 dy = ped->m_matrix.pos.y - player->m_matrix.pos.y;
                    f32 dz = ped->m_matrix.pos.z - player->m_matrix.pos.z;
                    if (CVectorSqrt(dx * dx + dy * dy + dz * dz) < 3.5f) {
                        SetPedInObjective(ped, reinterpret_cast<CPed*>(FindPlayerPed()));
                    }
                }
                if (ped->m_pedInObjective == NULL) {
                    CPed* driver = veh->m_pDriver;
                    bool enterCar = false;
                    if (driver != NULL && driver != ped) {
                        if (!driver->IsPlayer()) {
                            enterCar = true;
                            if (ped->CharCreatedBy == 1) {
                                s32 driverObjective = driver->m_objective;
                                if ((driverObjective == 8 || driverObjective == 9 || driverObjective == 0x32) &&
                                    ::IsPedPlayer(driver->m_pedInObjective) != 0) {
                                    enterCar = false;
                                }
                            }
                        } else {
                            enterCar = (CTheScripts_IsPlayerOnAMission() == 0);
                        }
                    }
                    if (enterCar) {
                        ped->ClearObjective();
                        ::SetPedObjectiveWithTarget(ped, 0x12, veh);
                    } else {
                        f32 vehPos[2] = {veh->m_matrix.pos.x, veh->m_matrix.pos.y};
                        CPed_SetFleePos(ped, vehPos, 14000);
                    }
                    ped->bUsePedNodeSeek = true;
                    ClearNextPathNode(ped);
                    CPed_Say(ped, 0x8E);
                } else if (ped->m_objective != 8) {
                    ::SetPedObjectiveWithTarget(ped, 8);
                }
                s32 waitTime = 0x5DC;
                startedToRun = true;
                CPed_SetWaitState(ped, 0xF, &waitTime, 0, 0);
                ped->SetMoveState(4);
            } else if (ped->m_objective == 0 && ped->CharCreatedBy != 2 &&
                       ped->m_nPedState == 1 && !ped->IsPlayer()) {
                s64 r = Mul64(GetRandomNumber(), 8);
                CPed_SetWanderPath(ped, (s8)((u64)(r << 1) >> 0x20));
            }
        } else {
            CPed_ResetPedState(reinterpret_cast<u8*>(ped));
        }
    } else if (ped->m_nPedState == PED_DRIVING) {
        ped->SetPedState(1);
    }
    if (ped->m_nPedState == 0x45) {
        ped->SetPedState(1);
    }
    if (IsPedInVehicleTaskState(ped) != 0) {
        ped->SetMyVehicle(veh);
    }
    if (assoc != NULL) {
        assoc->m_fBlendDelta = -1000.0f;
    }
    CPed_RestartNonPartialAnims(ped);
    CPed_SetVehicleAnim(ped, 0);
    CVector zeroVelocity;
    zeroVelocity.x = 0.0f;
    zeroVelocity.y = 0.0f;
    zeroVelocity.z = 0.0f;
    ::SetFrictionMoveSpeed(ped, &zeroVelocity);
    if (veh != NULL) {
        if (ped->m_nPedType == PEDTYPE_PROSTITUTE && veh->m_pDriver != NULL &&
            ped->IsPlayer() && ped->CharCreatedBy == 1) {
            CPlayerInfo& playerInfo = gPlayers[PlayerInFocus];
            playerInfo.m_nFieldD0 = 0;
            playerInfo.m_nUnusedTaxiTimer = 0;
            if (playerInfo.m_pHooker != NULL) {
                playerInfo.m_pHooker->m_nPedMoney += 100;
            }
            playerInfo.m_pHooker = NULL;
            s32 money = playerInfo.m_nMoney - 100;
            if (money < 0) {
                money = 0;
            }
            playerInfo.m_nMoney = money;
        }
        u8 doorInfo[16];
        FUN_002fcc80(doorInfo, veh, ped->m_vehDoor);
        veh->m_nDoorOpenFlags &= ~doorInfo[8];
        if (veh->m_pDriver == ped) {
            veh->RemoveDriver();
            veh->m_nFlags = (veh->m_nFlags & ~0x1F0ULL) | 0x40ULL;
            if (veh->m_nDoorLock == 5) {
                veh->m_nDoorLock = 1;
            }
            if (ped->m_nPedType == PEDTYPE_COP && veh->IsLawEnforcementVehicle()) {
                CVehicle_ChangeLawEnforcerState(veh, 0);
            }
            s32 vehType = veh->m_vehType;
            if ((vehType == 6 || vehType == 8) &&
                fabsf(veh->m_vecFrictionMoveSpeed.x) < 0.1f &&
                fabsf(veh->m_vecFrictionMoveSpeed.y) < 0.1f) {
                reinterpret_cast<CBike*>(veh)->BikeFlags64() |= 0x200000000ULL;
            }
        } else {
            veh->RemovePassenger(ped);
        }
        if (veh->m_bIsBus && !veh->IsUpsideDown() && !veh->IsOnItsSide()) {
            ped->m_nPedFlags |= 0x8000000000000ULL;
            if (!ped->bBusJacked) {
                ped->SetMoveState(2);
            }
        }
        CVectorPad pedPos = ped->m_matrix.pos;
        if (IsPointWithinAnyGarage(&pedPos) != 0) {
            veh->m_bLightsOn = false;
        }
    }
    if (ped->IsPlayer()) {
        FUN_001b9420(&AudioManager);
        ped->m_nPedFlags = (ped->m_nPedFlags & 0xC7FFFFFFFFFFFFFFULL) | 0x2000000000000000ULL;
    }
    FUN_002005c8(reinterpret_cast<u8*>(ped));
    u64 flags0 = ped->m_nPedFlags0;
    ped->m_nPedFlags0 = flags0 & ~0x1000000000000000ULL;
    if (ped->bBusJacked) {
        ped->SetFall(0x5DC, 0x1E, 0);
        ped->bBusJacked = false;
    }
    ped->SetStoredMoveState(0);
    ped->SetMyVehicle(NULL);
    if (!ped->IsPlayer() && ped->CharCreatedBy != 2 && !startedToRun) {
        ped->SetMoveState(2);
    }
    ped->bHeldHostageInCar = false;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fde18);
#endif

// 0x001fea30
#ifdef NON_MATCHING
void CPed::PedSetDraggedOutCarCB(CAnimBlendAssociation* dragAssoc, CPed* ped) {
    CAnimBlendAssociation* quickJackedAssoc =
        reinterpret_cast<CAnimBlendAssociation*>(RpAnimBlendClumpGetAssociation(ped->m_pRwObject, 0x40));
    FUN_00215150(ped);
    if (dragAssoc != NULL && dragAssoc->m_nAnimId == 0xC5 &&
        ped->m_pMyVehicle != NULL && ped->m_pMyVehicle->m_vehType != 9) {
        u8 doorMask;
        if (ped->m_vehDoor == 10 || ped->m_vehDoor == 8) {
            CPed_BlendAnimation(100.0f, ped, ped->m_pRwObject, 0, 0x78);
            doorMask = 5;
        } else {
            CPed_BlendAnimation(100.0f, ped, ped->m_pRwObject, 0, 0x79);
            doorMask = 10;
        }
        ped->m_pMyVehicle->m_nDoorOpenFlags &= ~doorMask;
        ped->m_pMyVehicle->RemoveOccupant(0x30, 0, ped, 1);
        return;
    }
    if (ped->m_nPedState != 0x41) {
        CPed_SetLastPedState(ped, 0);
        if (dragAssoc != NULL) {
            dragAssoc->m_fBlendDelta = -1000.0f;
        }
    }
    CPed_RestartNonPartialAnims(ped);
    CPed_SetVehicleAnim(ped, 0);
    CPed_SetTaskTargetEntity(ped, NULL);
    if (ped->m_pMyVehicle != NULL) {
        u8 doorInfo[16];
        FUN_002fcc80(doorInfo, ped->m_pMyVehicle, ped->m_vehDoor);
        ped->m_pMyVehicle->m_nDoorOpenFlags &= ~doorInfo[8];
        if (ped->m_pMyVehicle->m_pDriver == ped) {
            ped->m_pMyVehicle->RemoveDriver();
            if (ped->m_pMyVehicle->m_nDoorLock == 5) {
                ped->m_pMyVehicle->m_nDoorLock = 1;
            }
            if (ped->m_nPedType == PEDTYPE_COP && ped->m_pMyVehicle->IsLawEnforcementVehicle()) {
                CVehicle_ChangeLawEnforcerState(ped->m_pMyVehicle, 0);
            }
        } else {
            ped->m_pMyVehicle->RemovePassenger(ped);
        }
    }
    if (ped->m_objective == 0x11 || ped->m_objective == 0x12) {
        ped->QuitEnteringCar();
    }
    ped->SetInVehicle(0);
    if (ped->IsPlayer()) {
        FUN_001b9420(&AudioManager);
    }
    if (ped->m_objective == 0x26) {
        FUN_0018ecd0(dragAssoc, (void*)FUN_00306680, ped);
        ped->m_fHealth = 0.0f;
        s32 animId = ((ped->m_nPedFlags0 & 0x400000ULL) == 0) ? 0x28 : 0x2A;
        CPed_SetDie(1000.0f, 0.5f, ped, animId, 0);
    } else {
        if (quickJackedAssoc == NULL) {
            FUN_0018ecd0(dragAssoc, (void*)FUN_00306680, ped);
            if (ped->CanSetPedState()) {
                CPed_BlendAnimation(1000.0f, ped, ped->m_pRwObject, 0, 0x84);
            }
        } else {
            FUN_0018ecd0(dragAssoc, (void*)D_00306010, ped);
        }
        FUN_002005c8(reinterpret_cast<u8*>(ped));
        ped->SetStoredMoveState(0);
        ped->bVehExitWillBeInstant = false;
        if (ped->m_carInObjective == NULL) {
            SetCarInObjective(ped, ped->m_pMyVehicle);
        }
        ped->SetPedState(0x45);
        ped->SetMyVehicle(NULL);
        ped->SetPedState(1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fea30);
#endif
extern "C" {
INCLUDE_ASM("asm/nonmatchings/ped2", func_001FEDC0);

// 0x001fedc8
#ifdef NON_MATCHING
} // extern "C"
void CPed::PedSetInCarCB(CAnimBlendAssociation* assoc, CPed* ped) {
    CVehicle* veh = ped->m_pMyVehicle;
    if (veh == NULL) {
        ped->SetInVehicle(0);
        return;
    }
    FUN_00215150(ped);
    ped->m_nPedFlags2 &= ~7ULL;
    CPed* drv = veh->m_pDriver;
    if (drv != NULL && drv->m_nPedState == PED_DRIVING && drv->m_objective != 0x10 &&
        (ped->m_objective == 0x12 || ped->m_nPedState == 0x3B)) {
        if (ped->IsPlayer() == 0 && (ped->CharCreatedBy != MISSION_CHAR || drv->IsPlayer() != 0)) {
            ped->QuitEnteringCar();
            ped->SetInVehicle(0);
            ped->SetMyVehicle(NULL);
            return;
        }
        if (drv->CharCreatedBy == MISSION_CHAR) {
            CPed::PedSetOutCarCB(NULL, drv);
            if (drv->m_pMyVehicle == NULL) {
                drv->SetMyVehicle(veh);
                FUN_0027a2a8(drv);
                drv->SetMyVehicle(NULL);
            } else {
                FUN_0027a2a8(drv);
            }
            veh->SetDriverWithFreebies(NULL);
        } else {
            FUN_0020a818(drv);
            drv->FlagToDestroyWhenNextProcessed();
            veh->SetDriver(NULL);
        }
    }
    if ((ped->m_nPedFlags & 0x4000000000ULL) != 0) {
        ped->m_nPedFlags &= ~0x4000000000ULL;
        ped->m_nFlags |= 0x100000000ULL;
    }
    if ((ped->m_nPedFlags & 0x100000000000ULL) != 0) {
        ped->m_nPedFlags &= ~0x100000000000ULL;
        CPed* playerPed = reinterpret_cast<CPed*>(FindPlayerPed());
        if (playerPed != NULL) {
            playerPed->m_nLastBusFareCollected += 5;
        }
    }
    if (veh == NULL) return;
    if (veh->m_nEntityStatus == STATUS_WRECKED) return;
    if (ped->DyingOrDead()) return;
    if (ped->m_nPedType == PEDTYPE_PROSTITUTE && veh->m_pDriver != NULL &&
        ped->IsPlayer() != 0 && ped->CharCreatedBy == RANDOM_CHAR) {
        CPlayerInfo& playerInfo = gPlayers[PlayerInFocus];
        playerInfo.m_nNextSexFrequencyUpdateTime = m_snTimeInMilliseconds + 3000;
        playerInfo.m_nNextSexMoneyUpdateTime = m_snTimeInMilliseconds + 1000;
        playerInfo.m_nSexFrequency = 1000;
        playerInfo.m_pHooker = ped;
    }
    if (ped->m_objective == 0x12 || ped->m_nPedState == 0x3B) {
        veh->m_bIsBeingCarJacked = false;
    }
    if (veh->m_nNumGettingIn != 0) {
        --veh->m_nNumGettingIn;
    }
    if (ped->IsPlayer() != 0 && ped->m_bAdrenalineActive) {
        ClearAdrenaline(ped);
    }
    if (veh->m_vehType == 2) veh->SetDriverWithFreebies(ped);
    if (veh->m_vehType == 1) {
        if (ped->IsPlayer() != 0) {
            if (ped->m_bIsInWater) {
                DMAudio_PlayOneShot(0.0f, 1.0f, &DMAudio, ped->m_audioEntityId, 0x18);
            }
            CCarCtrl_RegisterVehicleOfInterest(veh);
            if (veh->m_nEntityStatus == STATUS_SIMPLE) {
                veh->SetFrictionMoveSpeed(0.0f, 0.0f, -0.00001f);
                veh->m_vecMoveSpeed.x = 0.0f;
                veh->m_vecMoveSpeed.y = 0.0f;
                veh->m_vecMoveSpeed.z = 0.0f;
            }
            veh->m_nEntityStatus = STATUS_PLAYER;
            FUN_001b9400(&AudioManager);
        }
        veh->SetDriverWithFreebies(ped);
        veh->m_bEngineOn = true;
        ped->SetPedState(PED_DRIVING);
        ped->SetInVehicle(1);
        FUN_001eff08(ped);
        FUN_002004b8(reinterpret_cast<u8*>(ped));
        return;
    }
    if (ped->GetVehicleAnim() != NULL) {
        ped->GetVehicleAnim()->m_fBlendDelta = -1000.0f;
    }
    ped->m_nPedFlags2 &= ~0x3000ULL;
    if (veh->m_nAlarmState == 0xFFFF) veh->m_nAlarmState = 15000;
    bool isPlayer = (ped->IsPlayer() != 0);
    if (!isPlayer) {
        if (ped->m_objective == 0x12) {
            if (veh->m_nEntityStatus == STATUS_SIMPLE) {
                veh->SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
                veh->m_vecMoveSpeed.x = 0.0f;
                veh->m_vecMoveSpeed.y = 0.0f;
                veh->m_vecMoveSpeed.z = 0.0f;
            }
            veh->m_nEntityStatus = STATUS_PHYSICS;
        }
    } else {
        if (ped->m_objective == 0x12 || veh->m_vehType == 6 || veh->m_vehType == 2) {
            if (veh->m_nEntityStatus == STATUS_SIMPLE) {
                veh->SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
                veh->m_vecMoveSpeed.x = 0.0f;
                veh->m_vecMoveSpeed.y = 0.0f;
                veh->m_vecMoveSpeed.z = 0.0f;
            }
            veh->m_nEntityStatus = STATUS_PLAYER;
        }
        FUN_001b9400(&AudioManager);
    }
    if (ped->m_objective == 0x12) {
        for (s32 i = 0; i < (s32)veh->m_nMaxPassengers; i++) {
            if (veh->GetPassenger(i) != NULL &&
                (veh->GetPassenger(i)->m_nPedFlags & 0x80000000ULL) == 0 &&
                (veh->GetPassenger(i)->m_nPedFlags & 0x4000000ULL) == 0 &&
                (veh->GetPassenger(i)->m_leader != ped ||
                 (ped->m_nPedFlags0 & 0x2000000000000ULL) == 0)) {
                ::SetPedObjectiveWithTarget(veh->GetPassenger(i), 0x10, veh);
                veh->GetPassenger(i)->m_leaveCarTimer = m_snTimeInMilliseconds;
            }
        }
    }
    if (ped->m_objective == 0x12 || ped->m_nPedState == 0x3B) {
        veh->SetDriverWithFreebies(ped);
        if (veh->m_nVehicleCreatedBy == PARKED_VEHICLE) {
            veh->m_nVehicleCreatedBy = RANDOM_VEHICLE;
            CCarCtrl_NumRandomCars++;
            CCarCtrl_NumParkedCars--;
        }
        if (veh->m_bIsAmbulanceOnDuty) {
            veh->m_bIsAmbulanceOnDuty = false;
            CCarCtrl_NumAmbulancesOnDuty--;
        }
        if (veh->m_bIsFireTruckOnDuty) {
            veh->m_bIsFireTruckOnDuty = false;
            CCarCtrl_NumFiretrucksOnDuty--;
        }
        if (ped->m_nPedType == PEDTYPE_COP && CVehicle_IsLawEnforcementVehicle(veh) != 0) {
            CVehicle_ChangeLawEnforcerState(veh, 1);
        }
        if (!veh->m_bEngineOn) {
            veh->m_bEngineOn = true;
            DMAudio_PlayOneShot(1.0f, 1.0f, &DMAudio, veh->m_audioEntityId, 0x12);
        }
        if (ped->m_objective == 0x12 && ped->CharCreatedBy == RANDOM_CHAR &&
            ped != FindPlayerPed() && ped->m_nPedType != PEDTYPE_EMERGENCY) {
            CCarCtrl_JoinCarWithRoadSystem(veh);
            veh->AutoPilot.m_nCarMission = 1;
            veh->AutoPilot.m_nCruiseSpeed = 0x19;
            veh->AutoPilot.m_nDrivingStyle = DRIVINGSTYLE_AVOID_CARS;
            veh->AutoPilot.m_nTempAction = TEMPACT_NONE;
        }
        ped->SetPedState(PED_DRIVING);
        ped->SetInVehicle(1);
        if (ped->m_objective == 0x12) {
            s32 prev = ped->m_prevObjective;
            if (prev == 0x19 || prev == 0x31 || prev == 0xC || prev == 8) {
                ped->m_prevObjective = 0;
            }
            ped->RestorePreviousObjective();
        }
    } else {
        bool bVar4 = (ped->m_objective == 0x11 && veh->m_pDriver != NULL &&
                      ped->CharCreatedBy == RANDOM_CHAR);
        bool bVar19 = false;
        if (ped->m_nPedState == 0x3B && ped->m_objective == 0x11) {
            if (veh->GetPassenger(0) == NULL) {
                veh->AddPassenger(ped, 0);
            } else {
                veh->AddPassenger(ped);
            }
            bVar19 = true;
            bVar4 = false;
        }
        s32 vt = veh->m_vehType;
        if (vt == 6 || vt == 9) {
            veh->AddPassenger(ped, 0);
        } else if (veh->m_bIsBus) {
            veh->AddPassenger(ped);
        } else {
            switch (ped->m_vehDoor) {
            case 9:
                veh->AddPassenger(ped, 2);
                break;
            case 8:
                veh->AddPassenger(ped, 0);
                break;
            case 0xB:
                veh->AddPassenger(ped, 1);
                break;
            default:
                veh->AddPassenger(ped);
                break;
            }
        }
        ped->SetPedState(PED_DRIVING);
        ped->SetInVehicle(1);
        if (ped->IsPlayer() != 0 && ped->m_objective == 0x11) {
            ped->SetPedState(0x33);
        }
        s32 prev = ped->m_prevObjective;
        if (prev == 0x19 || prev == 0x31 || prev == 0xC || prev == 8) {
            ped->m_prevObjective = 0;
        }
        ped->RestorePreviousObjective();
        if (bVar19) {
            ::SetPedObjectiveWithTarget(ped, 0x10, veh);
        }
        if (bVar4) {
            veh->AutoPilot.m_nCruiseSpeed = 0x11;
        }
    }
    u8 doorInfo[16];
    FUN_002fcc80(doorInfo, veh, ped->m_vehDoor);
    u8 gettingInFlags = veh->m_nGettingInDoorFlags & ~doorInfo[8];
    veh->m_nGettingInDoorFlags = gettingInFlags;
    if (veh->m_bIsBus && gettingInFlags == 0) {
        SetBusDoorTimer(veh, 1000, 1);
    }
    switch (ped->m_objective) {
    case 8: case 9: case 0x10: case 0x13: case 0x17: case 0x18: case 0x19:
    case 0x27: case 0x28: case 0x2B: case 0x2C: case 0x2D: case 0x31: case 0x35:
        break;
    default:
        SetPedObjective(ped, 0);
        break;
    }
    SetPedInCarAnims(ped, veh, veh->m_pDriver == ped);
    if (ped->IsPlayer() != 0 && veh->m_vehType == 2) {
        FUN_002004b8(reinterpret_cast<u8*>(ped));
    }
    if (veh->m_bIsBus) {
        ped->bRenderPedInCar = false;
    }
    if (ped->IsPlayer() != 0 && CCarCtrl_IsThisVehicleOnTheCarsToKeepList(veh) == 0 &&
        veh->m_nVehicleCreatedBy != MISSION_VEHICLE) {
        CCarCtrl_RegisterVehicleOfInterest(veh);
        if ((veh->m_nFlags260 & 0x400000000000000ULL) == 0 &&
            veh->m_nVehicleCreatedBy != MISSION_VEHICLE) {
            CEventList_RegisterEvent(8, 2, veh, ped, 0x5DC);
        }
        veh->m_nFlags260 |= 0x400000000000000ULL;
    }
    ped->m_nPedFlags0 |= 0x100000ULL;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fedc8);
#endif

// 0x001ffa80
#ifdef NON_MATCHING
} // extern "C"
bool CPed::CanBeDeleted(void) {
    if (IsPedInVehicle() == 0) {
        return CharCreatedBy != MISSION_CHAR;
    }
    return false;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001ffa80);
#endif

// 0x001ffad8
#ifdef NON_MATCHING
} // extern "C"
bool CPed::CanBeDeletedEvenInVehicle(void) {
    return CharCreatedBy != MISSION_CHAR;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001ffad8);
#endif

// 0x001ffb20
#ifdef NON_MATCHING
} // extern "C"
void CPed::AddWeaponModel(s32 modelId) {
    if (modelId == -1) {
        return;
    }
    CBaseModelInfo* mi = CModelInfo::GetModelInfo(modelId);
    if (m_pWeaponModel != NULL) {
        CPed_RemoveWeaponModel(reinterpret_cast<u8*>(this), -1);
    }
    if (CStreaming_HasModelLoaded(modelId) == 0) {
        CStreaming_RequestModel(modelId, 4, &D_004ABBD8);
        CStreaming_LoadAllRequestedModels(0);
    }
    if (mi->m_pName == NULL) {
        for (s32 i = 99; i >= 0; i--) {
            FUN_00476968(D_004ABBE0, modelId);
        }
    }
    m_pWeaponModel = mi->CreateInstance();
    mi->AddRef();
    if (IsPedPlayer() != 0 && modelId == 0x16A) {
        CBaseModelInfo* mi2 = CModelInfo::GetModelInfo(0x16E);
        m_pMinigunTopAtomic = mi2->CreateInstance();
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001ffb20);
#endif

// 0x001ffc90
#ifdef NON_MATCHING
} // extern "C"
void CPed::RemoveWeaponModel(s32 modelId) {
    if (m_pWeaponModel != NULL) {
        if (modelId == -1 ||
            WaterLevel_GetRenderNodeModelInfo(m_pWeaponModel) == CModelInfo::GetModelInfo(modelId)) {
            void* modelInfo = WaterLevel_GetRenderNodeModelInfo(m_pWeaponModel);
            CBaseModelInfo_RemoveRef(modelInfo);
            void* frame = static_cast<void**>(m_pWeaponModel)[1];
            FUN_0039fae8(m_pWeaponModel);
            FUN_001b4a10(frame);
            m_pWeaponModel = NULL;
        }
    }
    if (IsPedPlayer() != 0 && (modelId == -1 || modelId == 0x16A)) {
        if (m_pMinigunTopAtomic != NULL) {
            void* frame = static_cast<void**>(m_pMinigunTopAtomic)[1];
            FUN_0039fae8(m_pMinigunTopAtomic);
            FUN_001b4a10(frame);
            m_pMinigunTopAtomic = NULL;
        }
    }
}
extern "C" {
#else
void FUN_001ffc90(u8* ped, s32 modelIdx) {
    if (*(u8**)(ped + 0x304) != NULL) {
        if (modelIdx != -1) {
            void* mi = WaterLevel_GetRenderNodeModelInfo(*(u8**)(ped + 0x304));
            void* target = (modelIdx < ms_numModelInfos) ? (void*)ms_modelInfoPtrs[modelIdx] : NULL;
            if (mi != target) {
                goto check_extra;
            }
        }
        void* mi = WaterLevel_GetRenderNodeModelInfo(*(u8**)(ped + 0x304));
        CBaseModelInfo_RemoveRef(mi);
        void* frame = *(void**)(*(u8**)(ped + 0x304) + 4);
        FUN_0039fae8(*(u8**)(ped + 0x304));
        FUN_001b4a10(frame);
        *(void**)(ped + 0x304) = NULL;
    }
check_extra:
    if (::IsPedPlayer(ped) != 0 && (modelIdx == -1 || modelIdx == 0x16A)) {
        u8* extra = *(u8**)(ped + 0xCB8);
        if (extra != NULL) {
            void* frame = *(void**)(extra + 4);
            FUN_0039fae8(extra);
            FUN_001b4a10(frame);
            *(void**)(ped + 0xCB8) = NULL;
        }
    }
}
#endif

// 0x001ffd88
#ifdef NON_MATCHING
} // extern "C"
void CPed::ProcessDelayedWeapon() {
    if (m_nDelayedWeapon != 0x30) {
        CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(m_nDelayedWeapon));
        s32 modelId1 = weaponInfo->m_nModelId;
        s32 modelId2 = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(m_nDelayedWeapon))->m_nModelId2;
        if (modelId1 != -1) {
            CStreaming_RequestModel(modelId1, 4, &D_004ABBD8);
        }
        if (modelId2 != -1) {
            CStreaming_RequestModel(modelId2, 4, &D_004ABBD8);
        }
        if ((modelId1 == -1 || CStreaming_HasModelLoaded(modelId1) != 0) &&
            (modelId2 == -1 || CStreaming_HasModelLoaded(modelId2) != 0)) {
            CPed_GiveWeapon(reinterpret_cast<u8*>(this), m_nDelayedWeapon, m_nDelayedWeaponAmmo, 1);
            m_nDelayedWeapon = 0x30;
        }
    }
}
extern "C" {
#else
void FUN_001ffd88(u8* ped) {
    s32 w = *(s32*)(ped + 0x690);
    if (w != 0x30) {
        s32 m1 = *(s32*)(GetWeaponInfoForType(w) + 0x60);
        s32 m2 = *(s32*)(GetWeaponInfoForType(*(s32*)(ped + 0x690)) + 0x64);
        if (m1 != -1) {
            CStreaming_RequestModel(m1, 4, &D_004ABBD8);
        }
        if (m2 != -1) {
            CStreaming_RequestModel(m2, 4, &D_004ABBD8);
        }
        if ((m1 == -1 || CStreaming_HasModelLoaded(m1) != 0) && (m2 == -1 || CStreaming_HasModelLoaded(m2) != 0)) {
            CPed_GiveWeapon(ped, *(s32*)(ped + 0x690), *(s32*)(ped + 0x694), 1);
            *(s32*)(ped + 0x690) = 0x30;
        }
    }
}
#endif

// 0x001ffe68
#ifdef NON_MATCHING
void GiveDelayedWeapon(CPed* ped, s32 weaponType, s32 ammo) __asm__("FUN_001ffe68");
void GiveDelayedWeapon(CPed* ped, s32 weaponType, s32 ammo) {
    ped->m_nDelayedWeapon = weaponType;
    ped->m_nDelayedWeaponAmmo = static_cast<u32>(ammo);
    FUN_001ffd88(reinterpret_cast<u8*>(ped));
}
#else
void FUN_001ffe68(u8* ped, s32 weapon, s32 ammo) {
    *(s32*)(ped + 0x690) = weapon;
    *(s32*)(ped + 0x694) = ammo;
    FUN_001ffd88(ped);
}
#endif

// 0x001ffe90
#ifdef NON_MATCHING
} // extern "C"
s32 CPed::GiveWeapon(s32 weaponType, s32 ammo, s32 unused) {
    (void)unused;
    s32 slot = FUN_00200148(reinterpret_cast<u8*>(this), weaponType);
    CWeapon* weapon = &m_Weapons[slot];

    if (weapon->m_eWeaponType == weaponType) {
        weapon->m_nAmmoTotal += ammo;
        if ((u32)(weaponType - 1) < 0x27 && D_0048A4C0[weaponType] >= 0) {
            if (weapon->m_nAmmoTotal > D_0048A4C0[weaponType]) {
                weapon->m_nAmmoTotal = D_0048A4C0[weaponType];
            }
        } else if (weapon->m_nAmmoTotal > 99999) {
            weapon->m_nAmmoTotal = 99999;
        }
        if (weapon->m_nAmmoTotal >= 10000 && weapon->m_nAmmoTotal < 20000) {
            weapon->m_nAmmoTotal = 9999;
        }
        CWeapon_Reload(weapon);
        if (weapon->m_eWeaponState == 3 && weapon->m_nAmmoTotal > 0) {
            weapon->m_eWeaponState = 0;
        }
    } else {
        if (weapon->m_eWeaponType != 0) {
            if ((u32)(slot - 4) < 3) {
                ammo += weapon->m_nAmmoTotal;
                if ((u32)(ammo - 10000) < 10000) {
                    ammo = 9999;
                }
            }
            CWeaponInfo* oldInfo = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(weapon->m_eWeaponType));
            CPed_RemoveWeaponModel(reinterpret_cast<u8*>(this), oldInfo->m_nModelId);
            CWeapon_Shutdown(weapon);
        }
        if (weaponType != 0) {
            s32 modelId1 = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(weaponType))->m_nModelId;
            s32 modelId2 = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(weaponType))->m_nModelId2;
            if ((modelId1 >= 0 && CStreaming_HasModelLoaded(modelId1) == 0) ||
                (modelId2 >= 0 && CStreaming_HasModelLoaded(modelId2) == 0)) {
                if (modelId1 >= 0) {
                    CStreaming_RequestModel(modelId1, 4, &D_004ABBD8);
                }
                if (modelId2 >= 0) {
                    CStreaming_RequestModel(modelId2, 4, &D_004ABBD8);
                }
                CStreaming_LoadAllRequestedModels(0);
            }
        }
        CWeapon_Initialise(weapon, weaponType, ammo);
        if (slot == m_nActiveWeaponSlot && !IsPedInVehicle()) {
            CWeaponInfo* activeInfo = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(m_Weapons[m_nActiveWeaponSlot].m_eWeaponType));
            FUN_001ffb20(reinterpret_cast<u8*>(this), activeInfo->m_nModelId);
        }
    }

    if (weapon->m_eWeaponState != 3) {
        weapon->m_eWeaponState = 0;
    }
    return slot;
}
extern "C" {
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001ffe90);
#endif

// 0x00200148
#ifdef NON_MATCHING
s32 CPed_GetWeaponSlot(CPed* ped, s32 weaponType) __asm__("FUN_00200148");
s32 CPed_GetWeaponSlot(CPed* ped, s32 weaponType) {
    (void)ped;
    return *reinterpret_cast<s32*>(GetWeaponInfoForType(weaponType) + 0x68);
}
#else
s32 FUN_00200148(u8* ped, s32 weaponType) {
    return *(s32*)(GetWeaponInfoForType(weaponType) + 0x68);
}
#endif

// 0x00200168
#ifdef NON_MATCHING
void CPed_SetWeaponSlot(CPed* ped, s32 slot) __asm__("FUN_00200168");
void CPed_SetWeaponSlot(CPed* ped, s32 slot) {
    if (slot == -1) {
        return;
    }
    if (ped->m_Weapons[ped->m_nActiveWeaponSlot].m_eWeaponType != 0) {
        u8* info = GetWeaponInfoForType(ped->m_Weapons[ped->m_nActiveWeaponSlot].m_eWeaponType);
        CPed_RemoveWeaponModel(reinterpret_cast<u8*>(ped), *reinterpret_cast<s32*>(info + 0x60));
    }
    ped->m_nActiveWeaponSlot = static_cast<s8>(slot);
    u8* playerInfo = static_cast<u8*>(FindPlayerPed());
    if (playerInfo != NULL && ::IsPedPlayer(ped) != 0) {
        *(playerInfo + 0xCC8) = static_cast<u8>(ped->m_nActiveWeaponSlot);
    }
    if (ped->m_Weapons[slot].m_eWeaponType != 0) {
        u8* info = GetWeaponInfoForType(ped->m_Weapons[ped->m_nActiveWeaponSlot].m_eWeaponType);
        FUN_001ffb20(reinterpret_cast<u8*>(ped), *reinterpret_cast<s32*>(info + 0x60));
    }
}
#else
void FUN_00200168(u8* ped, s32 slot) {
    if (slot == -1) {
        return;
    }
    if (*(s32*)(ped + *(s8*)(ped + 0x789) * 0x1C + 0x578) != 0) {
        u8* info = GetWeaponInfoForType(*(s32*)(ped + *(s8*)(ped + 0x789) * 0x1C + 0x578));
        CPed_RemoveWeaponModel(ped, *(s32*)(info + 0x60));
    }
    *(s8*)(ped + 0x789) = (s8)slot;
    u8* playerInfo = (u8*)FindPlayerPed();
    if (playerInfo != NULL && ::IsPedPlayer(ped) != 0) {
        *(u8*)(playerInfo + 0xCC8) = *(u8*)(ped + 0x789);
    }
    if (*(s32*)(ped + slot * 0x1C + 0x578) != 0) {
        u8* info = GetWeaponInfoForType(*(s32*)(ped + *(s8*)(ped + 0x789) * 0x1C + 0x578));
        FUN_001ffb20(ped, *(s32*)(info + 0x60));
    }
}
#endif

// 0x00200238
#ifdef NON_MATCHING
} // extern "C"
void CPed::SetCurrentWeapon(s32 weaponType) {
    CPed_SetWeaponSlot(this, FUN_00200148(reinterpret_cast<u8*>(this), weaponType));
}
extern "C" {
#else
void FUN_00200238(u8* ped, s32 weaponType) {
    CPed_SetWeaponSlot(reinterpret_cast<CPed*>(ped), FUN_00200148(ped, weaponType));
}
#endif

// 0x00200268
#ifdef NON_MATCHING
} // extern "C"
void CPed::GrantAmmo(s32 weaponType, s32 ammo) {
    s32 slot = FUN_00200148(reinterpret_cast<u8*>(this), weaponType);
    if (slot == -1) {
        return;
    }
    CWeapon* weapon = &m_Weapons[slot];
    weapon->m_nAmmoTotal += ammo;
    if ((u32)(weaponType - 1) < 0x27 && D_0048A4C0[weaponType] >= 0) {
        if (weapon->m_nAmmoTotal > D_0048A4C0[weaponType]) {
            weapon->m_nAmmoTotal = D_0048A4C0[weaponType];
        }
    } else if (weapon->m_nAmmoTotal > 99999) {
        weapon->m_nAmmoTotal = 99999;
    }
    if (weapon->m_eWeaponState == 3 && weapon->m_nAmmoTotal > 0) {
        weapon->m_eWeaponState = 0;
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00200268);
#endif

// 0x00200358
#ifdef NON_MATCHING
} // extern "C"
void CPed::SetAmmo(s32 weaponType, s32 ammo) {
    s32 slot = FUN_00200148(reinterpret_cast<u8*>(this), weaponType);
    if (slot == -1) {
        return;
    }
    CWeapon* weapon = &m_Weapons[slot];
    weapon->m_nAmmoTotal = ammo;
    if ((u32)(weaponType - 1) < 0x27 && D_0048A4C0[weaponType] >= 0) {
        if (weapon->m_nAmmoTotal > D_0048A4C0[weaponType]) {
            weapon->m_nAmmoTotal = D_0048A4C0[weaponType];
        }
    } else if (weapon->m_nAmmoTotal > 99999) {
        weapon->m_nAmmoTotal = 99999;
    }
    if (weapon->m_eWeaponState == 3 && weapon->m_nAmmoTotal > 0) {
        weapon->m_eWeaponState = 0;
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00200358);
#endif

// 0x00200440
#ifdef NON_MATCHING
} // extern "C"
void CPed::ClearWeapons() {
    CPed_RemoveWeaponModel(reinterpret_cast<u8*>(this), -1);
    for (s16 i = 0; i < 10; i++) {
        CWeapon_Shutdown(&m_Weapons[i]);
    }
    SetCurrentWeapon(0);
}
extern "C" {
#else
void FUN_00200440(u8* ped) {
    CPed_RemoveWeaponModel(ped, -1);
    for (s16 i = 0; i < 10; i++) {
        CWeapon_Shutdown(ped + 0x574 + i * 0x1C);
    }
    CPed_SetCurrentWeapon(ped, 0);
}
#endif

// 0x002004b8
#ifdef NON_MATCHING
} // extern "C"
void CPed::RemoveWeaponWhenEnteringVehicle() {
    bool hasSlot5Ammo = false;
    if (IsPedPlayer() == 0) {
        if (m_Weapons[5].m_eWeaponType != 0 && m_Weapons[5].m_nAmmoTotal > 0) {
            hasSlot5Ammo = true;
        }
    } else if (m_Weapons[5].m_eWeaponType != 0 && m_Weapons[5].m_nAmmoTotal > 0) {
        CPlayerInfo* playerInfo = reinterpret_cast<CPlayerInfo*>(CPlayerPed_GetPlayerInfoForThisPlayerPed(this));
        hasSlot5Ammo = playerInfo->m_bDriveByAllowed != 0;
    }
    if (m_nStoredWeapon == 0x30) {
        m_nStoredWeapon = m_Weapons[m_nActiveWeaponSlot].m_eWeaponType;
    }
    if (hasSlot5Ammo && (CDarkel_FrenzyOnGoing() == 0 || WeaponType == 0x2D)) {
        CPed_SetCurrentWeapon(reinterpret_cast<u8*>(this), m_Weapons[5].m_eWeaponType);
        return;
    }
    CWeaponInfo* info = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(m_Weapons[m_nActiveWeaponSlot].m_eWeaponType));
    CPed_RemoveWeaponModel(reinterpret_cast<u8*>(this), info->m_nModelId);
    CPed_SetCurrentWeapon(reinterpret_cast<u8*>(this), 0);
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002004b8);
#endif

// 0x002005c8
#ifdef NON_MATCHING
} // extern "C"
void CPed::ReplaceWeaponWhenExitingVehicle() {
    s32 curWeapon = m_Weapons[m_nActiveWeaponSlot].m_eWeaponType;
    if (!IsPedPlayer() || FUN_00200148(reinterpret_cast<u8*>(this), curWeapon) != 5) {
        CWeaponInfo* info = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(curWeapon));
        FUN_001ffb20(reinterpret_cast<u8*>(this), info->m_nModelId);
    }
    if (m_nStoredWeapon != 0x30) {
        SetCurrentWeapon(m_nStoredWeapon);
        m_nStoredWeapon = 0x30;
    }
}
extern "C" {
#else
void FUN_002005c8(u8* ped) {
    if (::IsPedPlayer(ped) == 0 ||
        FUN_00200148(ped, *(s32*)(ped + *(s8*)(ped + 0x789) * 0x1C + 0x578)) != 5) {
        u8* info = GetWeaponInfoForType(*(s32*)(ped + *(s8*)(ped + 0x789) * 0x1C + 0x578));
        FUN_001ffb20(ped, *(s32*)(info + 0x60));
    }
    if (*(s32*)(ped + 0x68C) != 0x30) {
        CPed_SetCurrentWeapon(ped, *(s32*)(ped + 0x68C));
        *(s32*)(ped + 0x68C) = 0x30;
    }
}
#endif

// 0x00200660
#ifdef NON_MATCHING
} // extern "C"
void CPed::PreRender() {
    if (m_bFlag52) {
        return;
    }
    if (this == reinterpret_cast<CPed*>(FindPlayerPed()) && m_bFlag51) {
        return;
    }

    bool useWindModifier = false;
    bool isDrivingBikeOrOpenTopCar = false;
    s32 timeIndex = gTimeCycle->m_nCurrentStoredValue;
    FUN_0038ad60(gTimeCycle->m_fSunDistance[timeIndex], gTimeCycle->m_fSunBlocked[timeIndex],
                 gTimeCycle->m_fSunCoreX[timeIndex], gTimeCycle->m_fSunCoreY[timeIndex],
                 gTimeCycle->m_fSunCoronaX[timeIndex], gTimeCycle->m_fSunCoronaY[timeIndex], this);
    UpdateRpHAnim();

    f32 anyDirectionShift = 1.0f;
    if (IsPedPlayer() != 0) {
        CVectorPad position = m_matrix.pos;
        if (ApplyWindSources(&position, &anyDirectionShift, &anyDirectionShift) != 0) {
            useWindModifier = (CCullZones_PlayerNoRain() == 0);
        }
    }

    if (m_nPedState == PED_DRIVING && m_pMyVehicle != NULL && m_pMyVehicle->m_vehType == 6) {
        isDrivingBikeOrOpenTopCar = true;
    }

    if (useWindModifier || isDrivingBikeOrOpenTopCar) {
        f32 windMult = 0.0f;
        if (isDrivingBikeOrOpenTopCar) {
            windMult = m_pMyVehicle->m_vecFrictionMoveSpeed.x * m_pMyVehicle->m_matrix.up.x +
                       m_pMyVehicle->m_vecFrictionMoveSpeed.y * m_pMyVehicle->m_matrix.up.y +
                       m_pMyVehicle->m_vecFrictionMoveSpeed.z * m_pMyVehicle->m_matrix.up.z;
            if (windMult > 0.4f) {
                DMAudio_PlayOneShot((windMult - 0.4f) * 1.6666666f, 1.0f, &DMAudio, m_audioEntityId, 0xCB);
            }
        }
        if (useWindModifier && windMult < fabsf(anyDirectionShift - 1.0f)) {
            windMult = fabsf(anyDirectionShift - 1.0f);
        }

        void* hier = GetAnimHierarchyFromSkinClump(m_pRwObject);
        CVector scale;

        f32 scaleOffset = D_00486DA4 * windMult;
        scale.x = (1.0f - scaleOffset) + (2.0f * scaleOffset) * RandFloat01();
        scale.y = (1.0f - scaleOffset) + (2.0f * scaleOffset) * RandFloat01();
        scale.z = (1.0f - scaleOffset) + (2.0f * scaleOffset) * RandFloat01();
        FUN_002c04e8(reinterpret_cast<u8*>(RpHAnimHierarchyGetMatrixArray(hier)) +
                         RpHAnimIDGetIndex(hier, FUN_003a8270(0x11)) * 0x40, &scale, 1);

        scaleOffset = D_00486DA8 * windMult;
        scale.x = (1.0f - scaleOffset) + (2.0f * scaleOffset) * RandFloat01();
        scale.y = (1.0f - scaleOffset) + (2.0f * scaleOffset) * RandFloat01();
        scale.z = (1.0f - scaleOffset) + (2.0f * scaleOffset) * RandFloat01();
        FUN_002c04e8(reinterpret_cast<u8*>(RpHAnimHierarchyGetMatrixArray(hier)) +
                         RpHAnimIDGetIndex(hier, FUN_003a8270(0xF)) * 0x40, &scale, 1);
        FUN_002c04e8(reinterpret_cast<u8*>(RpHAnimHierarchyGetMatrixArray(hier)) +
                         RpHAnimIDGetIndex(hier, FUN_003a8270(0x10)) * 0x40, &scale, 1);
        FUN_002c04e8(reinterpret_cast<u8*>(RpHAnimHierarchyGetMatrixArray(hier)) +
                         RpHAnimIDGetIndex(hier, FUN_003a8270(1)) * 0x40, &scale, 1);

        scaleOffset = D_00486DAC * windMult;
        scale.x = (1.0f - scaleOffset) + (2.0f * scaleOffset) * RandFloat01();
        scale.y = (1.0f - scaleOffset) + (2.0f * scaleOffset) * RandFloat01();
        scale.z = (1.0f - scaleOffset) + (2.0f * scaleOffset) * RandFloat01();
        FUN_002c04e8(reinterpret_cast<u8*>(RpHAnimHierarchyGetMatrixArray(hier)) +
                         RpHAnimIDGetIndex(hier, FUN_003a8270(3)) * 0x40, &scale, 1);
        FUN_002c04e8(reinterpret_cast<u8*>(RpHAnimHierarchyGetMatrixArray(hier)) +
                         RpHAnimIDGetIndex(hier, FUN_003a8270(4)) * 0x40, &scale, 1);
    }

    if (D_00486D90 != 0) {
        void* hier = GetAnimHierarchyFromSkinClump(m_pRwObject);
        s32 idx = RpHAnimIDGetIndex(hier, FUN_003a8270(2));
        s32 mats = RpHAnimHierarchyGetMatrixArray(hier);
        CVector scale;
        ZeroMemory(&scale, 0, 0xC);
        scale.x = 2.5f;
        scale.y = 2.5f;
        scale.z = 2.5f;
        FUN_002c04e8(reinterpret_cast<u8*>(mats) + idx * 0x40, &scale, 1);
    }

    if ((m_nPedFlags0 & 0x400000ULL) != 0 && m_nField786 == 2) {
        void* hier = GetAnimHierarchyFromSkinClump(m_pRwObject);
        s32 idx = RpHAnimIDGetIndex(hier, FUN_003a8270(2));
        s32 mats = RpHAnimHierarchyGetMatrixArray(hier);
        CVector zeroScale;
        ZeroMemory(&zeroScale, 0, 0xC);
        FUN_002c04e8(reinterpret_cast<u8*>(mats) + idx * 0x40, &zeroScale, 1);
        s32 extraIdx = RpHAnimIDGetIndex(hier, 6);
        s32 extraMats = RpHAnimHierarchyGetMatrixArray(hier);
        u8* mat = reinterpret_cast<u8*>(extraMats) + extraIdx * 0x40;
        if (mat != NULL) {
            FUN_002c04e8(mat, &zeroScale, 1);
        }
    }

    if ((m_nPedFlags0 & 0x20400000ULL) == 0x20400000ULL && m_nField786 != -1 &&
        (CTimer::GetFrameCounter() & 7) > 3) {
        CVector bloodPos;
        CVector bloodDir;
        bloodPos.x = 0.0f;
        bloodPos.y = 0.0f;
        bloodPos.z = 0.0f;
        bloodDir.x = 0.0f;
        bloodDir.y = 0.0f;
        bloodDir.z = 0.0f;
        void* hier = GetAnimHierarchyFromSkinClump(m_pRwObject);
        s32 bone = m_pFrames[m_nField786]->m_nBoneId;
        s32 idx = RpHAnimIDGetIndex(hier, bone);
        s32 mats = RpHAnimHierarchyGetMatrixArray(hier);
        TransformPoints4f(&bloodPos, &bloodPos, 1, reinterpret_cast<u8*>(mats) + idx * 0x40);

        switch (m_nField786) {
        case 2:
            bloodDir.x = 0.1f * m_matrix.at.x;
            bloodDir.y = 0.1f * m_matrix.at.y;
            bloodDir.z = 0.1f * m_matrix.at.z;
            break;
        case 3:
            bloodDir.x = 0.04f * m_matrix.at.x - 0.04f * m_matrix.right.x;
            bloodDir.y = 0.04f * m_matrix.at.y - 0.04f * m_matrix.right.y;
            bloodDir.z = 0.04f * m_matrix.at.z - 0.04f * m_matrix.right.z;
            break;
        case 4:
            bloodDir.x = 0.04f * m_matrix.at.x + 0.04f * m_matrix.right.x;
            bloodDir.y = 0.04f * m_matrix.at.y + 0.04f * m_matrix.right.y;
            bloodDir.z = 0.04f * m_matrix.at.z + 0.04f * m_matrix.right.z;
            break;
        case 7:
        case 8:
            bloodDir.x = 0.04f * m_matrix.at.x + 0.05f * m_matrix.up.x;
            bloodDir.y = 0.04f * m_matrix.at.y + 0.05f * m_matrix.up.y;
            bloodDir.z = 0.04f * m_matrix.at.z + 0.05f * m_matrix.up.z;
            break;
        default:
            break;
        }

        for (u8 i = 0; i < 4; i++) {
            CParticle_AddParticle(0.0f, 8, &bloodPos, &bloodDir, 0, NULL, 0, 0, 0);
        }
    }

    if (Rain <= 0.3f || TheCamera.SoundDistUp <= 15.0f) {
        return;
    }
    f32 dx = TheCamera.m_matrix.pos.x - m_matrix.pos.x;
    f32 dy = TheCamera.m_matrix.pos.y - m_matrix.pos.y;
    f32 dz = TheCamera.m_matrix.pos.z - m_matrix.pos.z;
    if (CVectorSqrt(dx * dx + dy * dy + dz * dz) >= 25.0f) {
        return;
    }

    bool doRainSplash = true;
    CColModel* volatile colModel = CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel();
    CVector* wind = reinterpret_cast<CVector*>(FindPlayerSpeed());
    if (fabsf(wind->x) <= 0.05f && fabsf(wind->y) <= 0.05f) {
        if (m_nPedState == 0x2D || m_nPedState == 0x39 || m_nPedState == 0x3A ||
            m_nPedState == 0x10 || m_nPedState == 0x11 ||
            FUN_001d8d78(0.3f, this) == 0 ||
            CPed_GetAnimAssociation(this, m_pRwObject, 0xC) != NULL) {
            doRainSplash = false;
        }
    } else {
        doRainSplash = false;
    }
    (void)doRainSplash;
    (void)colModel;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00200660);
#endif
INCLUDE_ASM("asm/nonmatchings/ped2", func_002010FC);

// 0x00201300
#ifdef NON_MATCHING
} // extern "C"
void CPed::Render() {
    if (IsPedInVehicle() != 0 && m_pMyVehicle != NULL &&
        m_nPedState != 0x3F && m_nPedState != 0x3C &&
        m_pMyVehicle->m_vehType != 6 && m_pMyVehicle->m_vehType != 9 &&
        IsPedPlayer() == 0) {
        if (!bRenderPedInCar) {
            return;
        }
        if (!bDontCullPedInVehicle) {
            f32 dx = TheCamera_m_matrix_pos_x - m_matrix.pos.x;
            f32 dy = TheCamera_m_matrix_pos_y - m_matrix.pos.y;
            f32 dz = TheCamera_m_matrix_pos_z - m_matrix.pos.z;
            s32 vehType = m_pMyVehicle->m_vehType;
            f32 limit = TheCamera_LODDistMultiplier * ((vehType == 1 || vehType == 6 || vehType == 2)
                                          ? (TheCamera_LODDistMultiplier * 4900.0f)
                                          : (TheCamera_LODDistMultiplier * 625.0f));
            if (dx * dx + dy * dy + dz * dz > limit) {
                return;
            }
        }
    }

    void* modelInfo = (m_nModelIndex < ms_numModelInfos) ? ms_modelInfoPtrs[m_nModelIndex] : NULL;
    ApplyVehicleMaterialColours(modelInfo, m_aPedColors);
    CEntity::Render();

    if (m_pWeaponModel != NULL && !m_bIsInWater) {
        struct RpAtomicView {
            RwObject object;              // 0x00..0x07 (parent frame at 0x04)
            u8 pad08[0x1C];               // 0x08..0x23
            void (*renderCallback)(void); // 0x24
        };

        RpAtomicView* weaponAtomic = reinterpret_cast<RpAtomicView*>(m_pWeaponModel);
        RpHAnimHierarchy* hier = reinterpret_cast<RpHAnimHierarchy*>(GetAnimHierarchyFromSkinClump(m_pRwObject));
        s32 idx = RpHAnimIDGetIndex(hier, m_pBoneNodeInfo->m_nBoneId);
        CMatrix* src = reinterpret_cast<CMatrix*>(RpHAnimHierarchyGetMatrixArray(hier)) + idx;

        RwFrame* frame = reinterpret_cast<RwFrame*>(weaponAtomic->object.parent);
        frame->modelling = *src;
        RwFrameUpdateObjects(frame);
        if (weaponAtomic->renderCallback == NULL ||
            weaponAtomic->renderCallback == (void (*)(void))0xAAAAAAAA) {
            AtomicDefaultRenderCallBack();
        } else {
            weaponAtomic->renderCallback();
        }

        if (IsPedPlayer() != 0 && m_pMinigunTopAtomic != NULL) {
            RpAtomicView* minigunAtomic = reinterpret_cast<RpAtomicView*>(m_pMinigunTopAtomic);
            RwFrame* minigunFrame = reinterpret_cast<RwFrame*>(minigunAtomic->object.parent);
            minigunFrame->modelling = *src;

            f32 angle = m_fGunSpinAngle + m_fGunSpinSpeed * ms_fTimeStep;
            if (angle > 6.2831855f) {
                angle -= 6.2831855f;
            }
            m_fGunSpinAngle = angle;

            CMatrix& dst = minigunFrame->modelling;
            f32 sz = GameCos(angle), cz = GameSin(angle);
            f32 rx = D_004FF1B0 * -0.0781384f;
            f32 ry = D_004FF1B4 * 0.017453294f * D_00486DC0;
            f32 rz = D_004FF1B8 * 0.018570304f;
            f32 sx = GameCos(rx), cx = GameSin(rx);
            f32 sy = GameCos(ry), cy = GameSin(ry);
            f32 sz2 = GameCos(rz), cz2 = GameSin(rz);
            f32 r00 = sz2 * sy - cz2 * cx * cy, r01 = -cz2 * sx, r02 = sz2 * cy + cz2 * cx * sy;
            f32 r10 = cz2 * sy + sz2 * cx * cy, r11 = sz2 * sx, r12 = cz2 * cy - sz2 * cx * sy;
            f32 r20 = -sx * cy, r21 = cx, r22 = sx * sy;
            f32 a00 = r00, a01 = r01 * sz + r02 * cz, a02 = r01 * (-cz) + r02 * sz;
            f32 a10 = r10, a11 = r11 * sz + r12 * cz, a12 = r11 * (-cz) + r12 * sz;
            f32 a20 = r20, a21 = r21 * sz + r22 * cz, a22 = r21 * (-cz) + r22 * sz;
            f32 tx = D_00486DC8, ty = -0.01f, tz = D_00486DC4;

            f32* fm = &dst.right.x;
            f32 m00 = fm[0], m01 = fm[1], m02 = fm[2];
            f32 m10 = fm[4], m11 = fm[5], m12 = fm[6];
            f32 m20 = fm[8], m21 = fm[9], m22 = fm[10];
            fm[0] = m00 * a00 + m10 * a10 + m20 * a20;
            fm[1] = m01 * a00 + m11 * a10 + m21 * a20;
            fm[2] = m02 * a00 + m12 * a10 + m22 * a20;
            fm[4] = m00 * a01 + m10 * a11 + m20 * a21;
            fm[5] = m01 * a01 + m11 * a11 + m21 * a21;
            fm[6] = m02 * a01 + m12 * a11 + m22 * a21;
            fm[8] = m00 * a02 + m10 * a12 + m20 * a22;
            fm[9] = m01 * a02 + m11 * a12 + m21 * a22;
            fm[10] = m02 * a02 + m12 * a12 + m22 * a22;
            fm[12] += m00 * tx + m10 * ty + m20 * tz;
            fm[13] += m01 * tx + m11 * ty + m21 * tz;
            fm[14] += m02 * tx + m12 * ty + m22 * tz;

            RwFrameUpdateObjects(minigunFrame);
            if (minigunAtomic->renderCallback == NULL ||
                minigunAtomic->renderCallback == (void (*)(void))0xAAAAAAAA) {
                AtomicDefaultRenderCallBack();
            } else {
                minigunAtomic->renderCallback();
            }
        }
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00201300);
#endif
INCLUDE_ASM("asm/nonmatchings/ped2", func_00201DB8);

// 0x00201dc0
#ifdef NON_MATCHING
} // extern "C"
void CPed::ResetToIdle() {
    if (m_nPedState == 0x3D) {
        return;
    }
    SetPedState(0x45);
    SetMyVehicle(NULL);
    m_nFlags |= 0x200ULL;
    ResetPedState();

    struct ClumpAnimView {
        u8 pad00[0x18];
        CAnimBlendClumpData* m_pAnimData; // 0x18
    };
    CAnimBlendClumpData* animData = reinterpret_cast<ClumpAnimView*>(m_pRwObject)->m_pAnimData;
    CAnimBlendAssociation* link = animData->m_pNext;
    if (link != NULL) {
        link->m_fBlendDelta = -1000.0f;
        while ((link = link->m_pNext) != NULL) {
            link->m_fBlendDelta = -1000.0f;
        }
    }

    CAnimBlendAssociation* assoc = reinterpret_cast<CAnimBlendAssociation*>(AnimPlugin_GetAnimDataFirstWord(m_pRwObject));
    bool foundIdle = false;
    for (; assoc != NULL; assoc = assoc->m_pNext) {
        if (assoc->m_nAnimId == 6) {
            foundIdle = true;
            assoc->m_fBlendDelta = 1.0f;
            assoc->m_fBlendAmount = 1.0f;
            break;
        }
    }
    if (!foundIdle) {
        CPed_AddAnimation(this, m_pRwObject, 0, 6);
    }
    m_nMoveSpeedZeroTimer = 4;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00201dc0);
#endif

// 0x00201ef0
#ifdef NON_MATCHING
} // extern "C"
void CPed::ResetPedState() {
    s32 state = m_nPedState;
    if (state == 0x3A || state == 0x39) {
        return;
    }
    if (state != 1 && state != 0x15 && state != 9) {
        if (state == 0x16) {
            CPed_ClearPointGunAt(this);
        }
        SetPedState(1);
        SetMoveState(1);
        CPed_SetLastPedState(this, 0);
    }
    if (m_nWaitState == 0) {
        s32 rnd = (s32)((u64)(Mul64(GetRandomNumber(), 2000) << 1) >> 0x20);
        m_nWaitTimer = m_snTimeInMilliseconds + rnd + 2000;
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00201ef0);
#endif

// 0x00201fd0
#ifdef NON_MATCHING
} // extern "C"
void CPed::Idle() {
    if (bTurnAroundAfterBus) {
        bTurnAroundAfterBus = false;
        f32 heading = m_fRotationCur + 3.1415927f;
        m_fRotationDest = heading;
        m_fRotationCur = heading;
    }

    CVehicle* veh = m_pMyVehicle;
    if (veh != NULL && veh->m_nDoorOpenFlags != 0) {
        u16 door = m_vehDoor;
        if (door != 0) {
            u8 doorMask = 0;
            if (door == 9) {
                doorMask = 8;
            } else if (door == 10) {
                doorMask = 1;
            } else if (door == 0xB) {
                doorMask = 2;
            } else if (door == 8) {
                doorMask = 4;
            }
            if ((veh->m_nDoorOpenFlags & doorMask) != 0 && m_objective != 8) {
                f32 doorPos[3];
                CPed_GetPositionToOpenCarDoor(doorPos, veh, door, this);
                f32 dx = m_matrix.pos.x - doorPos[0];
                f32 dy = m_matrix.pos.y - doorPos[1];
                f32 dz = m_matrix.pos.z - doorPos[2];
                if (dx * dx + dy * dy + dz * dz < 0.25f) {
                    SetMoveState(2);
                    return;
                }
            }
        }
    }

    if (m_nMoveState != 1 && !IsPedPlayer()) {
        SetMoveState(1);
    }
    m_fTargetMoveSpeedY = 0.0f;
    m_fTargetMoveSpeedX = 0.0f;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00201fd0);
#endif

// 0x002021b8
#ifdef NON_MATCHING
} // extern "C"
void CPed::Pause() {
    m_fTargetMoveSpeedY = 0.0f;
    m_fTargetMoveSpeedX = 0.0f;
    if (m_leaveCarTimer < CTimer::GetTimeInMilliseconds()) {
        RestorePreviousState();
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002021b8);
#endif

// 0x00202208
#ifdef NON_MATCHING
} // extern "C"
void CPed::SetDrowning() {
    if (m_attachedTo == NULL && IsPedInControl()) {
        s32 state = m_nPedState;
        if (state != 0x3A && state != 0x39 && state != 0x44 && m_bIsInWater) {
            ClearLookFlag();
            ClearAimFlag();
            SetStoredState();
            SetPedState(0x44);
            CAnimBlendAssociation* assoc = GetAnimAssociation(m_pRwObject, 0x8E);
            if (assoc == NULL) {
                BlendAnimation(4.0f, m_pRwObject, 0, 0x8E);
            } else {
                assoc->m_fBlendDelta = 4.0f;
            }
        }
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00202208);
#endif

// 0x002022f0
#ifdef NON_MATCHING
} // extern "C"
void CPed::SetFall(s32 time, s32 animId, u8 evenIfNotInControl) {
    CAnimBlendAssociation* assoc = NULL;
    if (m_attachedTo != NULL) {
        return;
    }
    if (!IsPedInControl()) {
        if (evenIfNotInControl == 0) {
            return;
        }
        if (m_nPedState == 0x39 || m_nPedState == 0x3A) {
            return;
        }
    }
    ClearLookFlag();
    ClearAimFlag();
    SetStoredState();
    SetPedState(0x2D);
    if (animId == 0xAD) {
        if (IsPedPlayer() != 0) {
            assoc = GetAnimAssociation(m_pRwObject, 0x82);
            if (assoc == NULL) {
                assoc = GetAnimAssociation(m_pRwObject, 0x83);
            }
        }
    } else {
        assoc = GetAnimAssociation(m_pRwObject, animId);
        if (assoc == NULL) {
            if (animId == 0x1E) {
                if (GetAnimAssociation(m_pRwObject, 0x113) != NULL) {
                    animId = 0x1C;
                }
            }
            assoc = BlendAnimation(8.0f, m_pRwObject, 0, animId);
        } else {
            CAnimBlendAssociation_SetCurrentTime(0.0f, assoc);
            assoc->m_fBlendAmount = 0.0f;
            assoc->m_fBlendDelta = 8.0f;
            assoc->m_nFlags |= ASSOC_RUNNING;
        }
        if (animId == 0x79) {
            CAnimBlendAssociation_SetCurrentTime(0.4f, assoc);
        }
    }
    if (time == -1) {
        m_nField6C4 = 0xFFFFFFFF;
    } else if (IsPedPlayer() == 0) {
        if (assoc != NULL) {
            u32 seed = m_nRandomSeed + m_FrameCounter;
            m_nField6C4 = (s32)((f32)m_snTimeInMilliseconds + assoc->m_pHierarchy->m_fTotalTime * 1000.0f +
                                (f32)time + (f32)(seed % 1000));
        } else {
            u32 seed = m_nRandomSeed + m_FrameCounter;
            m_nField6C4 = m_snTimeInMilliseconds + time + 1000 + (seed % 1000);
        }
    } else if (assoc != NULL) {
        if (assoc->m_nAnimId == 0x82 || assoc->m_nAnimId == 0x83) {
            m_nField6C4 = (s32)((((f32)m_snTimeInMilliseconds + assoc->m_pHierarchy->m_fTotalTime * 1000.0f) -
                                 assoc->m_fCurrentTime * 1000.0f) + 100.0f);
        } else {
            m_nField6C4 = (s32)((f32)m_snTimeInMilliseconds + assoc->m_pHierarchy->m_fTotalTime * 1000.0f + 500.0f);
        }
    } else {
        u32 seed = m_nRandomSeed + m_FrameCounter;
        m_nField6C4 = m_snTimeInMilliseconds + time + 1000 + (seed % 1000);
    }
    m_nPedFlags |= 0x1000ULL;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002022f0);
#endif

// 0x002026f0
#ifdef NON_MATCHING
} // extern "C"
void CPed::ProcessDrowning() {
    bool isDying = (m_nPedState == 0x3A || m_nPedState == 0x39);
    u64 stop = !m_bIsInWater;
    if (isDying) {
        stop = 1;
    }
    if (GetAnimAssociation(m_pRwObject, 0x98) != NULL) {
        stop = 1;
    }
    CAnimBlendAssociation* assoc = GetAnimAssociation(m_pRwObject, 0x8E);
    if (stop == 0) {
        if (assoc == NULL) {
            BlendAnimation(4.0f, m_pRwObject, 0, 0x8E);
        } else {
            assoc->m_fBlendDelta = 4.0f;
        }
    } else if (assoc != NULL) {
        assoc->m_fBlendDelta = -1000.0f;
    }
    CPed_InflictDamage(ms_fTimeStep * 3.0f, this, 0, 0x2E, 0, 0, 0);
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002026f0);
#endif

// 0x00202808
#ifdef NON_MATCHING
} // extern "C"
void CPed::Fall() {
    if (m_nField6C4 != 0xFFFFFFFF &&
        (bIsStanding || m_bIsInWater) &&
        m_nField6C4 < CTimer::GetTimeInMilliseconds()) {
        SetGetUp();
    }
    if (IsPedPlayer() != 0) {
        if (!bKnockedUpIntoAir && !bKnockedOffBike) {
            return;
        }
        if (!bIsStanding) {
            CAnimBlendAssociation* assoc =
                static_cast<CAnimBlendAssociation*>(RpAnimBlendClumpGetFirstAssociation(m_pRwObject, 0x10));
            if (assoc == NULL || (assoc->m_nAnimId != 0x8F && assoc->m_nAnimId != 0x90)) {
                assoc = GetAnimAssociation(m_pRwObject, 0x8F);
            }
            if (assoc == NULL) {
                assoc = GetAnimAssociation(m_pRwObject, 0x90);
                if (assoc == NULL) {
                    return;
                }
            }
            if (assoc->m_fBlendAmount > 0.3f && assoc->m_fBlendDelta >= 0.0f &&
                assoc->m_fCurrentTime > 0.667f &&
                assoc->m_fCurrentTime - assoc->m_fTimeStep <= 0.667f) {
                CAnimBlendAssociation_SetCurrentTime(0.0f, assoc);
                assoc->m_nFlags |= ASSOC_RUNNING;
            }
            return;
        }
    }
    if ((!bKnockedUpIntoAir && !bKnockedOffBike) || !bIsStanding) {
        return;
    }
    CAnimBlendAssociation* assoc = GetAnimAssociation(m_pRwObject, 0x8F);
    if (assoc == NULL) {
        assoc = GetAnimAssociation(m_pRwObject, 0x90);
        if (assoc == NULL) {
            assoc = static_cast<CAnimBlendAssociation*>(RpAnimBlendClumpGetFirstAssociation(m_pRwObject, 0x10));
            if (assoc != NULL && (assoc->m_nFlags & ASSOC_RUNNING) == 0) {
                m_nPedFlags &= ~0x40000000001ULL;
            }
            return;
        }
    }
    m_nPedFlags &= ~0x40000000001ULL;
    assoc->m_fSpeed = 3.0f;
    if (IsPedPlayer() != 0) {
        Say(0x69);
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00202808);
#endif

// 0x00202ad0
#ifdef NON_MATCHING
} // extern "C"
bool CPed::CheckIfInTheAir() {
    CVectorPad pos = m_matrix.pos;
    if (m_bIsInWater) {
        return false;
    }
    if (IsPedInVehicle() != 0 || m_pCurrentPhysSurface != NULL) {
        return false;
    }
    CColPoint colPoint;
    CEntity* hitEnt = NULL;
    if (CWorld_ProcessVerticalLine(pos.z - 1.54f, &pos, &colPoint, &hitEnt, 1, 1, 0, 1, 0, 0, NULL, 0) != 0) {
        return false;
    }
    if (m_nPedState == 0x2B || m_nPedState == 0x2C) {
        return true;
    }
    CVectorPad pos2;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z - 1.04f;
    pos2.pad = pos.pad;
    return CWorld_TestSphereAgainstWorld(0.15f, &pos2, this, 1, 1, 0, 0, 0, 0) == 0;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00202ad0);
#endif

// 0x00202c68
#ifdef NON_MATCHING
} // extern "C"
void CPed::SetInTheAir() {
    if (!bIsInTheAir) {
        m_fFallDistance = 0.0f;
        bIsInTheAir = 1;
        if (HasInTheAirAnim() == 0) {
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            CAnimBlendAssociation* anim =
                reinterpret_cast<CAnimBlendAssociation*>(FUN_00224f98(gAnimManager, 0, 0x8C));
            anim->m_nFlags = 0x16;
            CPed_BlendAnimation(4.0f, this, m_pRwObject, 0, 0x8C);
        }
        if (m_nPedState == 0x10) {
            CPed_ResetAimState(this);
            CPed_ClearPointGunAt(this);
        }
    }
}

// 0x00202d28
s32 CPed::HasInTheAirAnim() {
    s32 ret = 0;
    CAnimBlendAssociation* assoc =
        reinterpret_cast<CAnimBlendAssociation*>(AnimPlugin_GetAnimDataFirstWord(m_pRwObject));
    while (assoc != NULL) {
        if ((assoc->m_nFlags & 0x4000) != 0) {
            ret = 1;
            break;
        }
        assoc = assoc->m_pNext;
    }
    return ret;
}
extern "C" {
#else
void FUN_00202c68(u8* ped) {
    if ((*(u64*)(ped + 0x1C8) & 0x1000) == 0) {
        *(f32*)(ped + 0x1C4) = 0.0f;
        *(u64*)(ped + 0x1C8) |= 0x1000ULL;
        if (FUN_00202d28(ped) == 0) {
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            u8* anim = FUN_00224f98(gAnimManager, 0, 0x8C);
            *(u32*)(anim + 8) = 0x16;
            CPed_BlendAnimation(4.0f, ped, *(void**)(ped + 0x50), 0, 0x8C);
        }
        if (*(s32*)(ped + 0x8C4) == 0x10) {
            CPed_ResetAimState(ped);
            CPed_ClearPointGunAt(ped);
        }
    }
}

// 0x00202d28
s32 FUN_00202d28(u8* ped) {
    s32 ret = 0;
    u32* assoc = (u32*)AnimPlugin_GetAnimDataFirstWord(*(void**)(ped + 0x50));
    while (assoc != NULL) {
        if ((assoc[2] & 0x4000) != 0) {
            ret = 1;
            break;
        }
        assoc = (u32*)*assoc;
    }
    return ret;
}
#endif

// 0x00202d78
#ifdef NON_MATCHING
} // extern "C"
void CPed::InTheAir() {
    CVectorPad pos = m_matrix.pos;
    CColPoint colPoint;
    CEntity* hitEnt = NULL;
    if (m_vecFrictionMoveSpeed.z < 0.0f && !bIsPedDieAnimPlaying &&
        m_nPedState != 0x39 && m_nPedState != PED_DEAD) {
        m_fFallDistance += m_fDistanceTravelled;
        if (CWorld_ProcessVerticalLine(pos.z - 4.04f, &pos, &colPoint, &hitEnt, 1, 1, 0, 1, 0, 0, NULL, 0) == 0) {
            if (m_nPedState != 0x29) {
                if (!m_bIsInWater) {
                    if (m_fFallDistance > 10.0f) {
                        CAnimBlendAssociation* assoc = GetAnimAssociation(m_pRwObject, 0x8E);
                        if (assoc == NULL) {
                            if (FUN_00202d28(reinterpret_cast<u8*>(this)) == 0) {
                                if (gAnimManager == NULL) {
                                    CAnimManager_Alloc();
                                }
                                CAnimBlendAssociation* animDef =
                                    reinterpret_cast<CAnimBlendAssociation*>(FUN_00224f98(gAnimManager, 0, 0x8E));
                                animDef->m_nFlags = 0x56;
                                BlendAnimation(4.0f, m_pRwObject, 0, 0x8E);
                            }
                        } else if (assoc->m_fBlendAmount >= 1.0f) {
                            m_fFallDistance = 11.0f;
                        }
                    }
                } else {
                    SetLanding();
                }
            }
        } else if (m_matrix.pos.z - colPoint.m_vecPosition.z < 1.3f ||
                   bIsStanding || m_bIsInWater) {
            SetLanding();
        }
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00202d78);
#endif

// 0x00202f98
#ifdef NON_MATCHING
} // extern "C"
void CPed::SetLanding() {
    if (m_nPedState == 0x39 || m_nPedState == PED_DEAD) {
        return;
    }
    CAnimBlendAssociation* landAssoc = NULL;
    if (FUN_00202d28(reinterpret_cast<u8*>(this)) == 0) {
        CAnimBlendAssociation* fallAssoc = GetAnimAssociation(m_pRwObject, 0x8B);
        if (fallAssoc != NULL && m_nPedState == 0x44) {
            return;
        }
        FUN_001786f8(-1000.0f, m_pRwObject, 0x10, 0x40000);
        if (m_fFallDistance >= 11.0f) {
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            CAnimBlendAssociation* animDef =
                reinterpret_cast<CAnimBlendAssociation*>(FUN_00224f98(gAnimManager, 0, 0x8B));
            animDef->m_nFlags = 0x54;
            if (!m_bIsInWater) {
                landAssoc = static_cast<CAnimBlendAssociation*>(CPed_AddAnimation(this, m_pRwObject, 0, 0x8B));
            } else {
                ApplyMoveForce(0.0f, 0.0f, -25.0f);
            }
            if (IsPedPlayer() != 0) {
                Say(0x69);
                DMAudio_PlayOneShot(1.0f, 1.0f, &DMAudio, m_audioEntityId, 0x23);
            }
        } else if (fallAssoc == NULL && !(m_nPedType == PEDTYPE_COP && bKnockedUpIntoAir)) {
            if (!m_bIsInWater) {
                landAssoc = static_cast<CAnimBlendAssociation*>(CPed_AddAnimation(this, m_pRwObject, 0, 0x8D));
                DMAudio_PlayOneShot(1.0f, 1.0f, &DMAudio, m_audioEntityId, 0x23);
            }
        } else {
            landAssoc = static_cast<CAnimBlendAssociation*>(CPed_AddAnimation(this, m_pRwObject, 0, 0x8D));
            DMAudio_PlayOneShot(1.0f, 1.0f, &DMAudio, m_audioEntityId, 0x24);
            if (IsPedPlayer() != 0) {
                Say(0x69);
            }
            if (m_nPedType == PEDTYPE_COP && bKnockedUpIntoAir) {
                bKnockedUpIntoAir = false;
            }
        }
    }
    m_fFallDistance = 0.0f;
    bIsInTheAir = false;
    bIsLanding = true;
    if (landAssoc == NULL) {
        PedLandCB(NULL, this);
    } else {
        CAnimBlendAssociation_SetFinishCallback(landAssoc, (void*)CPed::PedLandCB, this);
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00202f98);
#endif

// 0x00203240
#ifdef NON_MATCHING
} // extern "C"
void CPed::SetGetUp() {
    if (m_nPedState == 0x2E && bGetUpAnimStarted) {
        return;
    }
    if (!CanSetPedState()) {
        return;
    }
    if (m_fHealth < 1.0f && FUN_001d8d78(-0.3f, this) == 0) {
        m_fHealth = 0.0f;
        if ((m_nPedFlags0 & 0x400000ULL) == 0) {
            CPed_SetDie(4.0f, 0.0f, this, 0xAD, 0);
        }
        return;
    }
    if ((m_nPedFlags0 & 0x400000ULL) != 0) {
        m_fHealth = 0.0f;
        return;
    }
    if (bUpdateAnimHeading) {
        f32 limitedHeading = NormaliseAngle(m_fRotationCur);
        bUpdateAnimHeading = false;
        m_fRotationCur = limitedHeading - 1.5707964f;
    }
    if (m_nPedState != 0x2E) {
        SetStoredState();
        SetPedState(0x2E);
    }
    CVectorPad pos = m_matrix.pos;
    CVehicle* waterVehicle = static_cast<CVehicle*>(FUN_00406e88(&pos));
    bool drowning = false;
    if (waterVehicle != NULL) {
        s32 vehType = waterVehicle->m_vehType;
        if (vehType != 8 && vehType != 9 && vehType != 6 && waterVehicle != m_attachedTo) {
            drowning = true;
        }
    }
    if (!drowning) {
        CEntity* groundEnt = m_pCollidingEntity;
        if (groundEnt != NULL && groundEnt->IsVehicle()) {
            CVehicle* groundVehicle = static_cast<CVehicle*>(groundEnt);
            s32 vehType = groundVehicle->m_vehType;
            if (vehType != 8 && vehType != 9 && vehType != 6) {
                if (((m_FrameCounter + (u32)m_nRandomSeed + 5) & 7) != 0 ||
                    CCollision_ProcessColModels(this,
                                 CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel(),
                                 groundVehicle,
                                 CModelInfo::ms_modelInfoPtrs[groundVehicle->m_nModelIndex]->GetColModel(),
                                 &D_004FE9B0, 0, 0) > 0) {
                    drowning = true;
                }
            }
        }
    }
    if (drowning) {
        bGetUpAnimStarted = false;
        f32 damage = ms_fTimeStep;
        if (IsPedPlayer() == 0) {
            CPad* pad = CPad::GetPad(0);
            if (pad->DisablePlayerControls == 0) {
                return;
            }
            damage = 1000.0f;
        }
        InflictDamage(NULL, 0x2B, damage, 0, 0, 0);
        return;
    }
    m_pCollidingEntity = NULL;
    bGetUpAnimStarted = true;
    m_nPedFlags &= ~0x80400000001ULL;
    CAnimBlendAssociation* animAssoc = GetAnimAssociation(m_pRwObject, 5);
    if (animAssoc != NULL) {
        if (GetAnimAssociation(m_pRwObject, 4) == NULL) {
            BlendAnimation(8.0f, m_pRwObject, m_animGroup, 6);
        } else {
            BlendAnimation(8.0f, m_pRwObject, m_animGroup, 4);
        }
        animAssoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
    }
    if (m_nWaitState == 0x1C) {
        m_headingRate = 0.0f;
        CAnimBlendAssociation* assoc = BlendAnimation(1000.0f, m_pRwObject, 0, 0x84);
        CAnimBlendAssociation_SetFinishCallback(assoc, func_001FDB98 + 8, this);
        return;
    }
    if (GetAnimAssociation(m_pRwObject, 0x79) != NULL) {
        f32 angle = 0.0f;
        if (-m_matrix.right.x != 0.0f || m_matrix.right.y != 0.0f) {
            angle = CVectorAtan2(-m_matrix.right.x, m_matrix.right.y);
        }
        angle += 1.5707964f;
        m_fRotationDest = angle;
        m_fRotationCur = angle;
        f32 px = m_matrix.pos.x;
        f32 py = m_matrix.pos.y;
        f32 pz = m_matrix.pos.z;
        f32 sx = GameCos(0.0f);
        f32 cx = GameSin(0.0f);
        f32 sy = GameCos(0.0f);
        f32 cy = GameSin(0.0f);
        f32 sz = GameCos(angle);
        f32 cz = GameSin(angle);
        m_matrix.right.x = sz * sy - cz * cx * cy;
        m_matrix.right.y = cz * sy + sz * cx * cy;
        m_matrix.right.z = -sx * cy;
        m_matrix.up.x = -cz * sx;
        m_matrix.up.y = sz * sx;
        m_matrix.up.z = cx;
        m_matrix.at.x = sz * cy + cz * cx * sy;
        m_matrix.at.y = cz * cy - sz * cx * sy;
        m_matrix.at.z = sx * sy;
        m_matrix.pos.x = px;
        m_matrix.pos.y = py;
        m_matrix.pos.z = pz;
    }
    CAnimBlendAssociation* assoc;
    if (!m_bIsInWater) {
        s32 animId = (RpAnimBlendClumpGetFirstAssociation(m_pRwObject, 0x1000) == NULL) ? 0x84 : 0x87;
        assoc = BlendAnimation(1000.0f, m_pRwObject, 0, animId);
    } else {
        assoc = BlendAnimation(1000.0f, m_pRwObject, 0x3C, 0x106);
        assoc->m_fSpeed = 1.0f;
        assoc->m_nFlags = (assoc->m_nFlags & ~ASSOC_REPEAT) | ASSOC_FADEOUTWHENDONE;
    }
    CAnimBlendAssociation_SetFinishCallback(assoc, func_001FDB98 + 8, this);
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00203240);
#endif

// 0x002038b0
#ifdef NON_MATCHING
} // extern "C"
void CPed::Mug() {
    CPed* target = static_cast<CPed*>(CPed_GetSeekTarget(this));
    if (target == NULL || !static_cast<CPed*>(CPed_GetSeekTarget(this))->IsPed()) {
        ResetPedState();
    } else {
        if ((u32)(m_attackTimer - 2000) < m_snTimeInMilliseconds) {
            CPed_SetWanderPath(this, GetRandomNumber() & 7);
            SetFindPathAndFlee(static_cast<CPed*>(CPed_GetSeekTarget(this)), 20000);
        } else {
            CPed* seekTarget = static_cast<CPed*>(CPed_GetSeekTarget(this));
            f32 dx = seekTarget->m_matrix.pos.x - m_matrix.pos.x;
            f32 dy = seekTarget->m_matrix.pos.y - m_matrix.pos.y;
            f32 dz = seekTarget->m_matrix.pos.z - m_matrix.pos.z;
            if (CVectorSqrt(dx * dx + dy * dy + dz * dz) > 3.0f) {
                m_nWeaponSkill = 0x32;
            }
            Say(0x79);
            static_cast<CPed*>(CPed_GetSeekTarget(this))->Say(0x7B);
        }
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002038b0);
#endif
INCLUDE_ASM("asm/nonmatchings/ped2", func_00203A00);

// 0x00203a08
void FUN_00203a08(u8* ped, void* target) {
    if (reinterpret_cast<CPed*>(ped)->IsPedInControl()) {
        FUN_00392e68(ped);
        ::SetPedState(ped, 2);
        CPed_SetLookFlag(ped, target, 0, 0, 0);
    }
}

// 0x00203a70
#ifdef NON_MATCHING
} // extern "C"
void CPed::SetLookTimer(s32 time) {
    if (m_lookTimer < m_snTimeInMilliseconds) {
        m_lookTimer = m_snTimeInMilliseconds + time;
    }
}
extern "C" {
#else
void FUN_00203a70(u8* ped, s32 time) {
    if (*(u32*)(ped + 0x6C8) < m_snTimeInMilliseconds) {
        *(u32*)(ped + 0x6C8) = m_snTimeInMilliseconds + time;
    }
}
#endif

// 0x00203a98
#ifdef NON_MATCHING
} // extern "C"
void CPed::SetAttackTimer(u32 time) {
    u32 base = m_nTimerMax4F4;
    if (base == 0) {
        if (m_snTimeInMilliseconds <= m_attackTimer) {
            return;
        }
        u32 next = m_nShootTimer + time;
        if (m_nShootTimer <= m_snTimeInMilliseconds) {
            next = m_snTimeInMilliseconds + time;
        }
        m_attackTimer = next;
    } else {
        s32 baseSigned = static_cast<s32>(base);
        s32 r = (s32)((u64)(Mul64(GetRandomNumber(), (s32)((f32)base * 1.5f) - baseSigned) << 1) >> 0x20);
        s32 wait = baseSigned + r;
        if (m_snTimeInMilliseconds <= m_attackTimer) {
            return;
        }
        u32 next = m_nShootTimer + wait;
        if (m_nShootTimer <= m_snTimeInMilliseconds) {
            next = m_snTimeInMilliseconds + wait;
        }
        m_attackTimer = next;
    }
}
extern "C" {
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00203a98);
#endif

// 0x00203ba0
#ifdef NON_MATCHING
} // extern "C"
void CPed::SetShootTimer(u32 time) {
    u32 base = m_nTimerMin4F0;
    if (base == 0) {
        if (m_snTimeInMilliseconds <= m_nShootTimer) {
            return;
        }
        if (bCrouchWhenShooting) {
            time = FloatToInt((f32)time * 1.5f);
        }
        m_nShootTimer = m_snTimeInMilliseconds + time;
    } else {
        s32 baseSigned = static_cast<s32>(base);
        s32 r = (s32)((u64)(Mul64(GetRandomNumber(), (s32)((f32)base * 1.5f) - baseSigned) << 1) >> 0x20);
        if (m_snTimeInMilliseconds <= m_nShootTimer) {
            return;
        }
        m_nShootTimer = m_snTimeInMilliseconds + baseSigned + r;
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00203ba0);
#endif

// 0x00203ce8
#ifdef NON_MATCHING
} // extern "C"
void CPed::StopLooking() {
    RestorePreviousState();
    ClearLookFlag();
}
extern "C" {
#else
void FUN_00203ce8(u8* ped) {
    CPed_RestorePreviousState(ped);
    CPed_ClearLookFlag(ped);
}
#endif

// 0x00203d18
#ifdef NON_MATCHING
} // extern "C"
bool CPed::TurnBodyToPos(f32 rate, const CVectorPad* pos, s32 force) {
    if (m_pLookTarget != NULL || force != 0) {
        m_fLookDirection = CVectorAtan2(m_matrix.pos.x - pos->x, pos->y - m_matrix.pos.y);
    }
    f32 target = CGeneral::LimitRadianAngle(m_fLookDirection);
    f32 cur = m_fRotationCur;
    if (cur + 3.1415927f < target) {
        target -= 6.2831855f;
    } else if (target < cur - 3.1415927f) {
        target += 6.2831855f;
    }
    bool diff = fabsf(cur - target) > 0.05f;
    m_fRotationDest = target;
    if (diff) {
        cur -= (cur - target) / rate;
    }
    m_fLookDirection = target;
    m_fRotationCur = cur;
    return !diff;
}
extern "C" {
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00203d18);
#endif

// 0x00203e30
#ifdef NON_MATCHING
} // extern "C"
bool CPed::Look() {
    if (m_nPedState == PED_FIGHT) {
        return false;
    }
    f32 rate = 5.0f;
    if (m_nPedState == 0x16 || m_nPedState == 0x10) {
        rate = 1.0f;
    }
    return TurnBodyToPos(rate, &m_pLookTarget->m_matrix.pos, 0);
}
extern "C" {
#else
bool FUN_00203e30(u8* ped) {
    CPed* self = reinterpret_cast<CPed*>(ped);
    if (self->m_nPedState == CPed::PED_FIGHT) {
        return false;
    }
    f32 rate = 5.0f;
    if (self->m_nPedState == 0x16 || self->m_nPedState == 0x10) {
        rate = 1.0f;
    }
    return self->TurnBodyToPos(rate, &self->m_pLookTarget->m_matrix.pos, 0);
}
#endif

// 0x00203e90
#ifdef NON_MATCHING
} // extern "C"
void CPed::SetSeek(const CVectorPad& pos, f32 distanceToCountDone) {
    CVectorPad p1;
    CVectorPad p2;
    if (!IsPedInControl()) {
        return;
    }
    CPedHostInfo* hostInfo = GetPedHostInfo();
    s32 idx = hostInfo->GetAnimGroupId();
    CPedAnimGroupStorage* animTable = reinterpret_cast<CPedAnimGroupStorage*>(gModelInfo);
    if (((animTable->m_pGroups[idx].m_nFlags >> 0x22) & 1) != 0) {
        return;
    }
    bool same = false;
    if (m_nPedState == PED_SEEK_POS) {
        CPed_GetSeekPosition(&p1, this);
        if (p1.x == pos.x) {
            CPed_GetSeekPosition(&p2, this);
            if (p2.y == pos.y) {
                same = true;
            }
        }
    }
    if (!same && m_nPedState != PED_FOLLOW_PATH) {
        if (FUN_001f1698(this) == 0) {
            CPed_ClearPointGunAt(this);
        }
        if (m_nPedState != PED_SEEK_POS) {
            SetStoredState();
        }
        GetPedHostInfo()->SetPartner(this, NULL, 1);
        SetPedState(PED_SEEK_POS);
        m_nCurPathNodeId = 0;
        m_nNumPathNodes = 0;
        if ((m_nPedFlags0 & 0x2000000000ULL) != 0) {
            CPed_ResetPathNodes(this);
        }
        SetPedMoveSpeedRatio(distanceToCountDone, this);
        SetPedSeekPos(this, &pos);
    }
}
extern "C" {
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00203e90);
#endif

// 0x00204038
#ifdef NON_MATCHING
} // extern "C"
void CPed::SetSeek(CEntity* seeking, f32 distanceToCountDone) {
    if (!IsPedInControl()) {
        return;
    }
    CPedHostInfo* hostInfo = GetPedHostInfo();
    s32 idx = hostInfo->GetAnimGroupId();
    CPedAnimGroupStorage* animTable = reinterpret_cast<CPedAnimGroupStorage*>(gModelInfo);
    if (((animTable->m_pGroups[idx].m_nFlags >> 0x22) & 1) != 0) {
        return;
    }
    if (m_nPedState == PED_SEEK_ENTITY && CPed_GetSeekTarget(this) == seeking) {
        return;
    }
    if (m_nPedState != PED_FOLLOW_PATH && seeking != NULL) {
        if (m_nPedState != PED_SEEK_ENTITY) {
            SetStoredState();
        }
        GetPedHostInfo()->SetPartner(this, NULL, 0);
        if ((m_nPedFlags0 & 0x2000000000ULL) != 0) {
            CPed_ResetPathNodes(this);
        }
        m_nCurPathNodeId = 0;
        m_nNumPathNodes = 0;
        SetPedState(PED_SEEK_ENTITY);
        SetPedMoveSpeedRatio(distanceToCountDone, this);
        CPed_SetTaskTargetEntity(this, seeking);
        SetMoveState(PEDMOVE_STILL);
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00204038);
#endif

// 0x002041a0
#ifdef NON_MATCHING
} // extern "C"
bool CPed::IsSeekPositionClear(CEntity* target) {
    if (m_nPedState == PED_FIGHT || bKindaStayInSamePlace || m_bIsInWater) {
        return false;
    }
    f32 dx;
    f32 dy;
    f32 dz;
    if (target == NULL) {
        dx = -m_matrix.up.x;
        dy = -m_matrix.up.y;
        dz = -m_matrix.up.z;
    } else {
        dx = m_matrix.pos.x - target->m_matrix.pos.x;
        dy = m_matrix.pos.y - target->m_matrix.pos.y;
        dz = 0.0f;
        f32 len2 = dx * dx + dy * dy;
        if (len2 <= 0.0f) {
            dx = 1.0f;
        } else {
            f32 inv = 1.0f / CVectorSqrt(len2);
            dx *= inv;
            dy *= inv;
            dz *= inv;
        }
    }
    CVectorPad pos;
    pos.x = m_matrix.pos.x + dx * 0.6f;
    pos.y = m_matrix.pos.y + dy * 0.6f;
    pos.z = m_matrix.pos.z + dz * 0.6f;
    pos.pad = 0.0f;
    return CWorld_TestSphereAgainstWorld(0.25f, &pos, this, 1, 1, 1, 1, 0, 0) == 0;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002041a0);
#endif

// 0x002043b8
#ifdef NON_MATCHING
} // extern "C"
void CPed::SetSeekEntityAndMove(CEntity* seeking, f32 distanceToCountDone) {
    if (!IsPedInControl()) {
        return;
    }
    CPedHostInfo* hostInfo = GetPedHostInfo();
    s32 idx = hostInfo->GetAnimGroupId();
    CPedAnimGroupStorage* animTable = reinterpret_cast<CPedAnimGroupStorage*>(gModelInfo);
    if (((animTable->m_pGroups[idx].m_nFlags >> 0x22) & 1) == 0 &&
        (m_nPedState != 0x27 || CPed_GetSeekTarget(this) != seeking) &&
        seeking != NULL) {
        GetPedHostInfo()->SetPartner(this, NULL, 0);
        SetPedState(0x27);
        SetPedMoveSpeedRatio(distanceToCountDone, this);
        CPed_SetTaskTargetEntity(this, seeking);
        SetMoveState(PEDMOVE_THROWN);
        SetMoveAnim(0);
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002043b8);
#endif

// 0x002044e0
#ifdef NON_MATCHING
} // extern "C"
s32 CPed::ProcessSeekEntity() {
    f32 maxDist = m_distanceToCountSeekDone;
    CEntity* target = static_cast<CEntity*>(CPed_GetSeekTarget(this));
    if (target != NULL) {
        f32 dx = target->m_matrix.pos.x - m_matrix.pos.x;
        f32 dy = target->m_matrix.pos.y - m_matrix.pos.y;
        f32 dz = target->m_matrix.pos.z - m_matrix.pos.z;
        if (dx * dx + dy * dy + dz * dz <= maxDist * maxDist && IsSeekPositionClear(target)) {
            SetMoveState(PEDMOVE_THROWN);
            SetMoveAnim(0);
            return 0;
        }
    }
    return 1;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002044e0);
#endif

// 0x002045b0
#ifdef NON_MATCHING
} // extern "C"
void CPed::StopSeeking() {
    SetMoveState(PEDMOVE_STILL);
    SetMoveAnim(0);
}
extern "C" {
#else
void FUN_002045b0(u8* ped) {
    ::SetMoveState(ped, 1);
    (*(void (**)(u8*, s32))(*(u8**)(ped + 0x5C) + 0x80))(ped, 0);
}
#endif

// 0x002045f0
#ifdef NON_MATCHING
} // extern "C"
void CPed::ClearSeek() {
    ResetPedState();
    m_nField790 = 0;
    m_nCurPathNodeId = 0;
    m_nNumPathNodes = 0;
}
extern "C" {
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002045f0);
#endif

// 0x00204620
#ifdef NON_MATCHING
void AdjustMoveStateForPath(f32 dist, CPed* ped, s32* moveState) __asm__("FUN_00204620");
void AdjustMoveStateForPath(f32 dist, CPed* ped, s32* moveState) {
    if (CPed_bUseNewPathFinding != 0 && FUN_0017b800(&ped->m_pathFind) == 0) {
        f32 lookDist = FUN_0017bb18(&ped->m_pathFind);
        if (dist < lookDist) {
            if (*moveState >= 2) {
                *moveState = 1;
            }
        } else if (dist < lookDist + lookDist) {
            if (*moveState >= 3) {
                *moveState = 2;
            }
        }
    }
}
#else
void FUN_00204620(f32 dist, u8* ped, s32* moveState) {
    if (CPed_bUseNewPathFinding != 0 && FUN_0017b800(ped + 0x360) == 0) {
        f32 lookDist = FUN_0017bb18(ped + 0x360);
        if (dist < lookDist) {
            if (*moveState >= 2) {
                *moveState = 1;
            }
        } else if (dist < lookDist + lookDist) {
            if (*moveState >= 3) {
                *moveState = 2;
            }
        }
    }
}
#endif

// 0x002046d0
#ifdef NON_MATCHING
} // extern "C"
s32 CPed::GetNodeHeadingFromPositions(const CVectorPad* from, const CVectorPad* to) {
    CVector diff;
    diff.x = to->x - from->x;
    diff.y = to->y - from->y;
    diff.z = to->z - from->z;
    f32 angle = diff.Heading();
    f32 norm = ((angle - 0.3926991f) + 3.1415927f) * 0.15915494f;
    if (norm < 0.0f) {
        norm += 1.0f;
    }
    s32 dir = (s32)(norm * 7.999999f) + 5;
    return dir % 8;
}
extern "C" {
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002046d0);
#endif

// 0x002047d0
#ifdef NON_MATCHING
} // extern "C"
void CPed::SetAvoidanceHeading(const CVectorPad* pos) {
    u64 dir = GetNodeHeadingFromPositions(&m_matrix.pos, pos);
    m_nPedFlags0 = (m_nPedFlags0 & 0xFFFFFFE3FFFFFFFFULL) | ((dir & 7) << 0x22);
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002047d0);
#endif
INCLUDE_ASM("asm/nonmatchings/ped2", func_00204828);

// 0x00204830
#ifdef NON_MATCHING
} // extern "C"
s32 CPed::IsPathAvoidanceEnabled() {
    if (!DyingOrDead() && IsPedInVehicle() == 0) {
        if ((CharCreatedBy == RANDOM_CHAR && D_00486DCC != 0) ||
            (CharCreatedBy == MISSION_CHAR && (IsPedPlayer() != 0 || bPathAvoidanceEnabled))) {
            return 1;
        }
    }
    return 0;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00204830);
#endif

// 0x002048f0
#ifdef NON_MATCHING
} // extern "C"
bool CPed::IsAvoidanceVisionEnabled() {
    if (!DyingOrDead() && IsPedInVehicle() == 0) {
        return bAvoidanceVisionEnabled;
    }
    return false;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002048f0);
#endif

// 0x00204970
#ifdef NON_MATCHING
} // extern "C"
s32 CPed::IsAvoidanceUpdateEnabled() {
    if (!DyingOrDead() && IsPedInVehicle() == 0) {
        if (bAvoidanceUpdateEnabled || D_00486DD0 != 0) {
            return 1;
        }
    }
    return 0;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00204970);
#endif
INCLUDE_ASM("asm/nonmatchings/ped2", func_00204A08);

// 0x00204a10
#ifdef NON_MATCHING
} // extern "C"
void CPed::UpdateAvoidancePath() {
    CVectorPad seekPos;
    CVectorPad targetPos;
    if (m_nPedState == PED_FOLLOW_PATH) {
        return;
    }
    if (!(m_nPedType == 10 && CharCreatedBy == RANDOM_CHAR)) {
        if (CharCreatedBy != MISSION_CHAR && m_nPedType != 10) {
            return;
        }
        if ((m_nPedFlags2 & 0x20000000000ULL) == 0) {
            return;
        }
    }
    if (IsPedPathFinished(this) != 0) {
        CPed_GetSeekPosition(&seekPos, this);
        f32 dx = seekPos.x - m_matrix.pos.x;
        f32 dy = seekPos.y - m_matrix.pos.y;
        f32 radius = static_cast<f32>(static_cast<s8>(m_nField793));
        if (dx * dx + dy * dy >= radius * radius && GetPedPathNodeTimer(this) < m_snTimeInMilliseconds) {
            seekPos = m_matrix.pos;
            CPed_GetSeekPosition(&targetPos, this);
            DoPathSearch(100.0f, gThePaths, 1, &seekPos, -1, &targetPos,
                         m_pPathNodesToGo, &m_nNumPathNodes, 8);
            m_nCurPathNodeId = 0;
            if (m_nNumPathNodes < 1) {
                SetPedPathNodeTimer(this, static_cast<s32>(static_cast<f32>(m_snTimeInMilliseconds) + 8000.0f));
            } else {
                SetPedPathNodeTimer(this, m_snTimeInMilliseconds);
            }
        }
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00204a10);
#endif

// 0x00204c40
#ifdef NON_MATCHING
} // extern "C"
bool CPed::Seek() {
    struct AvoidanceEffect {
        u8 m_pad00[0x08];
        void** m_pVTable;       // 0x08
        u8 m_pad0C[0x08];
        CEntity* m_pEntity;     // 0x14
        u8 m_pad18[0x38];
        u64 m_nFlags50;         // 0x50
    };

    struct AvoidanceLine {
        u8 m_pad00[0x50];
        void* m_pStart;         // 0x50
        void* m_pEnd;           // 0x54
        u8 m_pad58[0x08];
        CVectorPad m_vecDir60;  // 0x60
        union {
            u64 m_nFlags70;     // 0x70
            f32 m_fRadius70;    // 0x70
        };
    };

    struct AvoidanceContext {
        AvoidanceLine m_line;           // 0x00..0x77
        u8 m_pad78[0x08];               // 0x78..0x7F
        AvoidanceEffect m_effect80;     // 0x80..0xD7
        u8 m_padD8[0x08];               // 0xD8..0xDF
        AvoidanceEffect m_effectE0;     // 0xE0..0x137
        u8 m_pad138[0x18];              // 0x138..0x14F
    };

    struct AvoidanceRayResult {
        u8 m_pad00[0x40];
        u64 m_nFlags40;                 // 0x40
    };

    s32 moveState = PEDMOVE_NONE;
    m_nPedFlags2 |= 0x8000ULL;
    f32 stopDist = m_distanceToCountSeekDone;
    SetPedTaskFlag22(this);
    CVectorPad dest;
    CPed_GetSeekPosition(&dest, this);
    s32 objective = m_objective;
    s32 pedState = m_nPedState;
    if (objective != 0x12 && pedState != 0x35 && pedState != 0x34 && pedState != 0x19 &&
        objective != 0x11 && objective != 0x1F && (m_nPedFlags0 & 0x80000000000000ULL) == 0) {
        if (m_pedInObjective == NULL || m_pedInObjective->IsInVehicle() == 0) {
            if (((m_FrameCounter + static_cast<u32>(m_nRandomSeed) + 0x13C) & 0x1F) == 0) {
                CEntity* hit = CWorld_TestSphereAgainstWorld(0.4f, &dest, NULL, 0, 1, 0, 0, 0, 0);
                if (hit != NULL) {
                    if (hit->IsVehicle() && static_cast<CVehicle*>(hit)->m_vehType != 1) {
                        CColModel* colModel = CModelInfo::ms_modelInfoPtrs[hit->m_nModelIndex]->GetColModel();
                        stopDist = (colModel->m_boundBox.m_vecMax.y - colModel->m_boundBox.m_vecMin.y) * 0.55f;
                    } else {
                        stopDist = 2.5f;
                    }
                }
            }
        }
    }
    CPed_GetSeekPosition(&dest, this);
    f32 dx = dest.x - m_matrix.pos.x;
    CPed_GetSeekPosition(&dest, this);
    f32 dy = dest.y - m_matrix.pos.y;
    if (CPed_GetSeekTarget(this) == NULL && m_nPedState == PED_SEEK_ENTITY) {
        ClearSeek();
    }
    if (m_objective == 0xF && m_pedInObjective == NULL) {
        m_objective = 0;
        ClearObjective();
        CPed_SetWanderPath(this, 0);
        return false;
    }
    bool doAvoid = false;
    if (m_nMoveState != PEDMOVE_STILL) {
        if (IsPedPlayer() != 0 || IsPedWithinEntityDropHeight(this, FindPlayerPed()) != 0) {
            doAvoid = true;
        }
    }
    if (doAvoid) {
        UpdateAvoidancePath();
    }
    void* waypoint = FUN_00206fd0(this);
    if (waypoint == NULL) {
        CPed_GetSeekPosition(&dest, this);
    } else {
        dest = *static_cast<CVectorPad*>(waypoint);
    }

    AvoidanceContext avoid;
    avoid.m_line.m_pStart = NULL;
    avoid.m_line.m_pEnd = NULL;
    avoid.m_line.m_fRadius70 = 0.3f;
    avoid.m_line.m_nFlags70 = (avoid.m_line.m_nFlags70 & ~0x400000000ULL) | 0x800000000ULL;
    FUN_004727f0(&avoid.m_line);
    FrontendEffect_Reset(&avoid.m_effect80);
    FUN_001e3498(&avoid.m_effectE0);
    if (doAvoid) {
        if (this != avoid.m_effect80.m_pEntity) {
            if (avoid.m_effect80.m_pEntity != NULL) {
                avoid.m_effect80.m_pEntity->CleanUpOldReference(&avoid.m_effect80.m_pEntity);
            }
            ((void (*)(AvoidanceEffect*))avoid.m_effect80.m_pVTable[0x20 / 4])(&avoid.m_effect80);
            avoid.m_effect80.m_pEntity = this;
            FrontendEffect_SyncFromEntity(&avoid.m_effect80);
            if (avoid.m_effect80.m_pEntity != NULL) {
                avoid.m_effect80.m_pEntity->RegisterReference(&avoid.m_effect80.m_pEntity);
            }
        }
        u8 tmp[4];
        ClampPosZToPlayer(&dest, tmp);
        FUN_00472790(&avoid.m_line, &avoid.m_effect80);
        if (avoid.m_line.m_pEnd != &avoid.m_effectE0) {
            FUN_004727f0(&avoid.m_line);
            avoid.m_line.m_pEnd = &avoid.m_effectE0;
        }
        avoid.m_line.m_nFlags70 = (avoid.m_line.m_nFlags70 & ~0x800000000ULL) | 0x400000000ULL;
        if ((m_nPedFlags0 & 0x1000000000000000ULL) == 0 && IsPathAvoidanceEnabled() != 0) {
            CVectorPad out;
            FUN_0017c700(&out, this, &dest);
            FUN_0017de38(&dest, &out, 1);
            ClampPosZToPlayer(&dest, tmp);
        }
        if (IsAvoidanceVisionEnabled()) {
            FUN_00396e60(&avoid.m_line);
            const CVectorPad& dir = avoid.m_line.m_vecDir60;
            CEntity* effectEntity = avoid.m_effect80.m_pEntity;
            if (dir.x * effectEntity->m_matrix.up.x + dir.y * effectEntity->m_matrix.up.y +
                dir.z * effectEntity->m_matrix.up.z > 0.9396f) {
                CVectorPad p1;
                CVectorPad p2;
                AvoidanceRayResult hit;
                FrontendEffect_GetPosition(&p1, &avoid.m_effect80);
                FrontendEffect_GetPosition(&p2, &avoid.m_effect80);
                p2.x += effectEntity->m_matrix.up.x;
                p2.y += effectEntity->m_matrix.up.y;
                p2.z += effectEntity->m_matrix.up.z;
                FUN_00396ec0(&p1, &p2, &hit, 1, 1);
                if ((hit.m_nFlags40 & 0x100000000ULL) == 0) {
                    dest = m_matrix.pos;
                }
            }
        }
    }
    if ((m_nPedFlags & 0x4000000000000000ULL) != 0 && (m_nPedFlags2 & 0x30) == 0x30) {
        CVectorPad out;
        ClipSegmentToArea(&out, &m_matrix.pos, &dest, &m_fAreaMinX, &m_fAreaMaxX);
        dx = out.x - m_matrix.pos.x;
        dy = out.y - m_matrix.pos.y;
        dest = out;
    }
    if (doAvoid && IsAvoidanceUpdateEnabled() != 0) {
        if (m_bIsStuck || m_nWaitState != 0) {
            if ((m_nPedFlags0 & 0x2000000000ULL) != 0) {
                m_nPedFlags0 &= ~0x2000000000ULL;
                CPed_ResetPathNodes(this);
                m_nFlags &= ~0x4000ULL;
            }
        }
        s32 idx = static_cast<s32>(CPool_GetPedIndex(ms_pPedPool, this));
        if (waypoint == NULL && static_cast<s32>(m_FrameCounter & 3) == idx % 4) {
            if (FUN_001c9f50(&avoid, this) == 0) {
                SetAvoidanceHeading(&dest);
            } else if (m_nNumPathNodes == 0) {
                SetMoveState(PEDMOVE_STILL);
                goto after_avoid;
            } else {
                m_nPedFlags0 |= 0x2000000000ULL;
            }
        }
    }
after_avoid:
    m_vecSeekPosOffset.x = dest.x - m_matrix.pos.x;
    m_vecSeekPosOffset.y = dest.y - m_matrix.pos.y;
    m_vecSeekPosOffset.z = dest.z - m_matrix.pos.z;
    m_vecSeekPosOffset.pad = dest.pad;
    f32 dist = CVectorSqrt(dx * dx + dy * dy);
    f32 runThresh = 2.0f;
    bool isRunning = (m_nPedFlags0 & 0x4000ULL) != 0;
    if (m_nPedType == 6 && m_nPedState == 6 && m_objective == 8 &&
        m_pedInObjective->IsPlayer() != 0) {
        s32 targetObjective = m_pedInObjective->m_objective;
        if (targetObjective == 0x12 || targetObjective == 0x11 ||
            m_pedInObjective->IsInVehicle() != 0) {
            runThresh += runThresh;
            isRunning = false;
        }
    }
    if (dist < runThresh || m_objective == 0x18) {
        if (m_objective == 0xF) {
            s32 targetMoveState = m_pedInObjective->m_nMoveState;
            if (targetMoveState != PEDMOVE_STILL) {
                moveState = targetMoveState;
            }
        } else {
            moveState = PEDMOVE_WALK;
        }
    } else {
        if (m_objective == 0xF) {
            if (dist > runThresh) {
                moveState = PEDMOVE_RUN;
            } else {
                s32 targetMoveState = m_pedInObjective->m_nMoveState;
                if (targetMoveState != PEDMOVE_STILL) {
                    moveState = targetMoveState;
                }
            }
        } else {
            s32 targetObjective = m_objective;
            if (targetObjective == 0x31) {
                moveState = PEDMOVE_SPRINT;
            } else if (targetObjective == 9 || targetObjective == 8 || targetObjective == 0x19 ||
                       targetObjective == 0x16 || (m_nPedFlags0 & 0x4000ULL) != 0) {
                moveState = PEDMOVE_RUN;
            } else {
                moveState = PEDMOVE_WALK;
            }
        }
    }
    if (m_nPedState == PED_SEEK_ENTITY) {
        CPed* seekTarget = static_cast<CPed*>(CPed_GetSeekTarget(this));
        if (seekTarget->IsPed() && static_cast<CPed*>(CPed_GetSeekTarget(this))->IsInVehicle() != 0) {
            stopDist += (m_nPedType == 6) ? 1.0f : 2.0f;
        }
    }
    if (waypoint != NULL || dist >= stopDist) {
        if (isRunning && moveState != PEDMOVE_SPRINT) {
            moveState = PEDMOVE_RUN;
        }
        FUN_00204620(dist, reinterpret_cast<u8*>(this), &moveState);
        if (m_nPedStateTimer < m_snTimeInMilliseconds) {
            f32 angle = CVectorAtan2(m_matrix.pos.x - dest.x, dest.y - m_matrix.pos.y);
            f32 angleDiff = fabsf(angle - m_fRotationCur);
            m_fRotationDest = angle;
            if (angleDiff > 3.1415927f) {
                angleDiff = 6.2831855f - angleDiff;
            }
            if (angleDiff > 1.5707964f) {
                if (dist < 1.0f || angleDiff > 2.3561945f) {
                    moveState = PEDMOVE_STILL;
                } else if (dist < 2.0f) {
                    moveState = PEDMOVE_WALK;
                }
            }
        } else if (m_actionX != 0.0f && m_actionY != 0.0f) {
            f32 angle = CVectorAtan2(m_matrix.pos.x - m_actionX, m_actionY - m_matrix.pos.y);
            f32 angleDiff = fabsf(angle - m_fRotationCur);
            m_fRotationDest = angle;
            if (angleDiff > 3.1415927f) {
                angleDiff = 6.2831855f - angleDiff;
            }
            if (angleDiff > 1.5707964f) {
                if (dist < 1.0f) {
                    moveState = PEDMOVE_STILL;
                } else if (dist < 2.0f) {
                    moveState = ((m_nPedFlags0 & 0x4000ULL) == 0) ? PEDMOVE_WALK : PEDMOVE_RUN;
                }
            }
            f32 actionDx = m_matrix.pos.x - m_actionX;
            f32 actionDy = m_matrix.pos.y - m_actionY;
            if (CVectorSqrt(actionDx * actionDx + actionDy * actionDy) < 0.5f) {
                m_nPedStateTimer = 0;
                m_actionX = 0.0f;
                m_actionY = 0.0f;
            }
        }
        s32 curState = m_nPedState;
        if (curState == 8 || curState == 9) {
            if (m_nMoveState < moveState || m_nMoveState == PEDMOVE_THROWN) {
                SetMoveState(moveState);
            }
        } else if (curState != PED_FOLLOW_PATH && m_objective != 0xC && m_nWaitState == 0) {
            SetMoveState(moveState);
        }
        SetMoveAnim(0);
        avoid.m_effectE0.m_pVTable = reinterpret_cast<void**>(&D_00491E78);
        FrontendEffect_Destroy(&avoid.m_effect80, 2);
        return false;
    }
    if (m_objective == 0xF) {
        s32 targetMoveState = m_pedInObjective->m_nMoveState;
        if (targetMoveState == PEDMOVE_STILL) {
            if (m_nMoveState != PEDMOVE_STILL) {
                moveState = PEDMOVE_STILL;
                m_nPedStateTimer = 0;
                m_actionX = 0.0f;
                m_actionY = 0.0f;
            }
        } else {
            moveState = targetMoveState;
        }
    } else if (m_nMoveState != PEDMOVE_STILL) {
        moveState = PEDMOVE_STILL;
        m_nPedStateTimer = 0;
        m_actionX = 0.0f;
        m_actionY = 0.0f;
    }
    s32 finalObjective = m_objective;
    if (finalObjective == 0x18 || finalObjective == 0x19 || finalObjective == 0x31 ||
        finalObjective == 0x17 || finalObjective == 0x27 || finalObjective == 0x28 ||
        finalObjective == 0x2B || finalObjective == 0x2C || finalObjective == 0x2D ||
        finalObjective == 0x35) {
        if (CPed_HasNextPathNode(this) == 0) {
            m_nPedFlags0 |= 0x10000000000ULL;
        } else {
            ClearNextPathNode(this);
        }
        m_nPedFlags0 |= 0x40000000ULL;
    }
    avoid.m_effectE0.m_pVTable = reinterpret_cast<void**>(&D_00491E78);
    FrontendEffect_Destroy(&avoid.m_effect80, 2);
    return true;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00204c40);
#endif#endif

}
