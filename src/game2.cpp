#include "common.h"
#include "CRunningScript.h"
#include "CVector.h"
#include "ScriptParam.h"
#include "CPed.h"
#include "CAutomobile.h"
#include "CBike.h"
#include "CWeapon.h"
#include "CBulletInfo.h"
#include "CCamera.h"
#include "CObject.h"
#include "CCollision.h"
#include "cAudioManager.h"
#include "CPathFind.h"
#include "CPlayerInfo.h"
#include "CPad.h"

struct CScriptPathVec {
    f32 x, y, z, pad;
};

struct CPedAnimGroupTable {
    u8 m_pad00[8];
    CPedAnimGroupInfo* m_groups;
};

extern "C" {
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern s32 CPed_bUseNewPathFinding __asm__("D_0048A638");
    extern u32 D_0070F320[];
    extern void* ms_pPedPool __asm__("D_00487A94");
    extern ScriptParam ScriptParams[] __asm__("D_0050DEF8");
    extern u8 DMAudio[] __asm__("D_00520D60");
    extern u8 D_004CD3BB;
    extern u32 D_00488EB4;
    extern s32 CMenuManager_m_bWantToRestart __asm__("D_0048A654");
    extern u32 CStats_FavoriteRadioStationList[] __asm__("D_00741B70");
    extern s32 D_0048A620;
    extern u32 CClock_ms_nLastClockTick __asm__("D_004CD348");
    extern CRunningScript* CTheScripts_pActiveScripts __asm__("D_004CD3C4");
    extern u8 CTheScripts_MissionCleanUp[] __asm__("D_0050C970");
    extern void* gpMenuPrefs __asm__("D_0048F3D0");
    extern void* TheHud __asm__("D_0048F374");
    extern u32 bHasPlayerCheated __asm__("D_00487A54");
    extern u32 D_00481CD4;
    extern u32 D_00488284;
    extern void* CWorld_pIgnoreEntity __asm__("D_004CD184");
    extern u8 CWorld_bIncludeDeadPeds __asm__("D_004CD180");
    extern u8 D_004CD2D2;
    extern u8 D_004CD2D3;
    extern u8 CGame_nastyGame __asm__("D_00489F80");
    extern void* gAnimManager __asm__("D_0048F048");
    extern u8 D_004CD2DC;
    extern u32 CStats_BulletsThatHit __asm__("D_004CD474");
    extern u8 gFireManager[] __asm__("D_0051D7D0");

    void Audio_SetE18(void* audio) __asm__("FUN_002fa518");
    void Audio_Service(void* audio) __asm__("FUN_002fa3d0");
    void* FUN_0024a430(void);
    void SetupPlayerPed(s32 a, s32 b) __asm__("FUN_0022fc98");
    void* CMenuManager_GetInstance(void) __asm__("FUN_00471400");
    void FUN_003b6b20(void* a, s32 b);
    void CMenuManager_ShutDown(void* a) __asm__("FUN_003b4e00");
    void Audio_SetVolume60(void* audio, s32 a) __asm__("FUN_002fa628");
    void Audio_SetVolume88(void* audio, s32 a) __asm__("FUN_002fa668");
    s32 FUN_00255da8(void);
    void CMissionCleanup_Process(void* cleanup, void* script, s32 flag) __asm__("FUN_00253f98");
    void Audio_SetCB0(void* audio, u32 time) __asm__("FUN_002fa8e8");
    void CStats_Init(void) __asm__("FUN_00289c20");
    void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
    void FUN_002af170(void* obj, s32 a);
    void CHud_Alloc(void) __asm__("FUN_00470cf8");
    void CHud_SetClockTargetDuration(void* obj, s32 a) __asm__("FUN_0031f3d0");
    void CHud_SetClockTargetActive(void* obj, s32 a) __asm__("FUN_0031f3d8");
    void CHud_SetUnk18(void* obj, s32 a) __asm__("FUN_0031c170");

    void CRunningScript_CollectParameters(CRunningScript* script, u32* pIp, s16 count, ScriptParam* params) __asm__("FUN_00254b90");
    void* CPedPool_GetAt(void* pool, s32 handle) __asm__("FUN_00471788");
    void ResetGameForRestart(void) __asm__("FUN_003bad28");
    s32 ScriptSetPedStayInArea(CRunningScript* script) __asm__("FUN_003baf50");
    s32 ScriptHasPedHitMoveArea(CRunningScript* script) __asm__("FUN_003bb0b8");
    s32 ScriptIsPedInStayArea(CRunningScript* script) __asm__("FUN_003bb198");
    s32 ScriptIsPedOutsideStayArea(CRunningScript* script) __asm__("FUN_003bb280");

    void FUN_003bb3d8(void* ped, s32 time);
    s32 FUN_003bb4a0(void* ped, s32 state);
    s32 FUN_003c1168(void* ped, s32 arg1, s32 arg2);
    void FUN_003c11b0(void);

    void FUN_003bc028(void* ped, s32 state, s16 a, s16 b);
    void FUN_003bc148(void* ped, s32 state, CVectorPad* v);
    void FUN_003bc6c8(f32 val, void* ped, s32 state, CVectorPad* v);
    void CPed_RestorePreviousObjective(void* ped) __asm__("FUN_003bc8f8");

    void CPed_ClearPointGunAt(void* ped) __asm__("FUN_001d0820");
    s32 FUN_001d8d78(f32 val, void* ped);
    void SetMoveState(void* ped, s32 moveState) __asm__("FUN_001ef918");
    s32 FUN_001fd9e0(void* ped);
    void FUN_00201ef0(void* ped);
    s32 IsPedPlayer(void* ped) __asm__("FUN_0020c310");
    void FUN_002097b8(void* ped);
    void FUN_00218750(void* ped);
    void FUN_00218500(void* ped, CVectorPad* pos);
    void SetPedMoveSpeedRatio(f32 dist, void* ped) __asm__("FUN_00218400");
    void FUN_00219078(void* ped, s32 arg);
    void FUN_002190c0(void* ped, s32 arg);
    void FUN_00219688(void* ped, s32 arg);
    void FUN_003bb450(void* ped, s32 arg);
    void FUN_003bb670(void* ped, s32 arg, void* entity = NULL);
    void FUN_00392c18(void* ped, s16 a, s16 b);
    s32 CPed_IsFacingEntity(f32 angle, void* ped, void* target) __asm__("FUN_002fce00");
    s32 IsPedInVehicle(void* ped) __asm__("FUN_00219d50");
    void CEntity_RegisterReference(void* target, void* ref) __asm__("FUN_0036d480");
    void CleanUpOldReference(void* target, void* ref) __asm__("FUN_0036d4f8");
    void FUN_00203a08(void* ped, void* target);
    s32 FUN_002ceb08(CWeapon* weap);
    void FUN_001009f8(void* ped, s32 arg);
    void* CVehicle_GetPassenger(void* veh, s32 idx) __asm__("FUN_003f3968");
    void FUN_00218478(void* ped, void* veh);
    u8* GetPad(s32 pad) __asm__("FUN_002852a8");
    void FUN_00211868(void* ped, void* leader);
    s32 IsPointerValid(void* ped) __asm__("FUN_0020c400");
    s32 CWorld_ProcessLineOfSight(const CVectorPad*, const CVectorPad*, CColPoint*, CEntity**, s32, s32, s32, s32, s32, s32, s32, s32, s32) __asm__("FUN_001908c0");
    void CWeapon_CheckForShootingVehicleOccupant(CEntity** ent, CColPoint* point, s32 weaponType, const CVectorPad* p1, const CVectorPad* p2) __asm__("FUN_002d0350");
    s32 CheckPedTaskState(void* ped) __asm__("FUN_002190c8");
    void FUN_001d19e8(void* ped);
    void CAnimManager_Alloc(void) __asm__("FUN_0046fe00");
    void* ClumpHasAnimAssociation(void* mgr, void* rwObj, s32 animId) __asm__("FUN_00225978");
    CAnimBlendAssociation* CAnimManager_AddAnimation(void* mgr, void* rwObj, s32 grp, s32 animId) __asm__("FUN_00224fd0");
    CAnimBlendAssociation* CAnimManager_BlendAnimation(f32 blendDelta, void* mgr, void* rwObj, s32 grp, s32 animId) __asm__("FUN_00225148");
    s32 CPed_GetLocalDirectionOffset(void* ped, const CVectorPad* dir) __asm__("FUN_001fbbf0");
    void CPed_InflictDamage(f32 dmg, void* ped, void* attacker, s32 weaponType, u8 pieceB, s32 localDir, s32 arg6) __asm__("FUN_001d7940");
    void CEventList_RegisterEvent(s32 type, s32 entityType, CEntity* ent, CEntity* criminal, s32 timeout) __asm__("FUN_002792c0");
    void CParticle_AddParticle(f32 size, s32 type, const CVectorPad* pos, const CVectorPad* dir, s32 a4, void* a5, s32 a6, s32 a7, s32 a8) __asm__("FUN_001e9040");
    s32 RpAnimBlendClumpGetFirstAssociation(void* rwObj, s32 flags) __asm__("FUN_00178828");
    void CAnimBlendAssociation_SetCurrentTime(f32 time, CAnimBlendAssociation* anim) __asm__("FUN_0018eb70");
    u32 FUN_00408058(void);
    s64 FUN_00443bc8(u64 a, s32 b);
    void FUN_003e80a0(f32 dmg, void* veh, void* attacker, s32 weaponType, const CVectorPad* pos);
    void* CFireManager_StartFireOnEntity(void* fireMgr, void* entityOnFire, void* fleeFrom, f32 strength, s32 propagation, s32 unk) __asm__("FUN_002bd7c8");
    void CPhysical_AddToMovingList(CPhysical* phys) __asm__("FUN_00347c28");
    void CPhysical_ApplyMoveForce(f32 x, f32 y, f32 z, CPhysical* phys) __asm__("FUN_00347d20");
    void* AllocAudioScriptObject(s32 size) __asm__("FUN_00154bb0");
    cAudioScriptObject* ConstructAudioScriptObject(void* ptr) __asm__("FUN_00154b40");
    void Audio_PlayScriptObject(void* audioMgr, cAudioScriptObject* obj) __asm__("FUN_002fa740");
    void DMAudio_PlayOneShot(f32 vol, f32 unk, void* audioMgr, s32 audioEntity, u16 oneShot) __asm__("FUN_002fa458");
    void FUN_00174a90(void* ped, s32 sayId);
    void CGlass_WasGlassHitByBullet(CEntity* ent, const CVectorPad* pos) __asm__("FUN_0012f2e0");
    void CWeapon_BlowUpExplosiveThings(CEntity* ent) __asm__("FUN_002d00b8");
    void CheckEmpireAircraftSniperShot(const CVectorPad* start, const CVectorPad* end) __asm__("FUN_002ea400");
    void FUN_003c1348(void);
    extern s16 D_004883AC;
    extern void* TheZones __asm__("D_00488C60");
    extern CPedAnimGroupTable* gModelInfo __asm__("D_00481960");
    extern f32 Rain __asm__("D_004CD144");
    extern void** CPedStats_ms_apPedStats __asm__("D_004CD320");
    extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
    s32 FUN_00100ba0(void*, const CVectorPad*, const CVectorPad*, const CVectorPad*);
    s32 FUN_00101d30(void*, const CVectorPad*, const CVectorPad*, const CVectorPad*);
    void* CAutomobile_Construct(void*, s32, s32, s32) __asm__("FUN_001337f0");
    void FUN_00181f90(void*);
    void FUN_0018f8f8(void*);
    s32 FUN_00194858(f32, const CVectorPad*, s32, s16*, s32, void**, s32, s32, s32, s32, s32, s32);
    s32 FUN_00195380(f32, const CVectorPad*, s32, s16*, s32, void*, s32, s32, s32, s32, s32);
    s32 FUN_001a8100(s32);
    void FUN_001d0198(void*, void*, s32);
    void FUN_001d0970(void*, void*);
    void FUN_001eedf0(void*, s32);
    void FUN_001effb0(void*);
    void FUN_001f0d68(void*, void*, s32, s32, s32);
    void CPed_ClearLookFlag(void*) __asm__("FUN_001f0e48");
    void FUN_001f13d0(void*);
    s32 FUN_001fda78(void*);
    void FUN_00200238(void*, s32);
    void FUN_00202208(void*);
    void FUN_00203a70(void*, s32);
    void FUN_00203a98(void*, s32);
    void FUN_00203ba0(void*, s32);
    void FUN_00203e30(void*);
    void FUN_00203e90(f32, void*, const CVectorPad*);
    void FUN_00204038(f32, void*, void*);
    void FUN_00205a68(void*, const void*, s32);
    void CPed_SetFlee(void*, void*, s32) __asm__("FUN_00205c20");
    void FUN_00206568(void*, s32);
    void FUN_0020b460(void*, void*, s32);
    void FUN_0020ed50(void*, s32, s32*, s32, s32);
    void FUN_00210720(void*);
    CAnimBlendAssociation* FUN_00215868(f32, void*, s32, s32, s32);
    CAnimBlendAssociation* FUN_002159a8(void*, s32, s32);
    s32 FUN_00218758(void*);
    void FUN_002189e0(CVectorPad*, void*);
    CPed* FUN_00218a48(void*);
    CEntity* FUN_00218b38(void*);
    void FUN_00218bc8(CVectorPad*, void*);
    void FUN_00219018(f32, void*);
    void SetPedState(void*, s32) __asm__("FUN_00219340");
    void CPed_SetMyVehicle(void*, void*) __asm__("FUN_002195d8");
    s32 SetInVehicle(void*, s32) __asm__("FUN_00219cb8");
    void FUN_002201a0(void*, void*);
    CVehicle* FUN_0024a2d0(void);
    s32 FUN_00268880(f32, CPathFind*, const CVectorPad*, s32, s32, s32, s32, s32, s32);
    void FUN_0027bca8(void*, void*);
    s32 CPad_GetAccelerate(void*) __asm__("FUN_002861d0");
    s32 CWeapon_IsTypeMelee(CWeapon*) __asm__("FUN_002cea70");
    void FUN_00300818(void*, void*, s32, s32);
    void FUN_003017e0(void*, void*, s32, s32);
    void QuitEnteringCar(void*) __asm__("FUN_003021c0");
    void FUN_00302430(void*, void*);
    void FUN_003028b8(void*, void*, s32);
    void CPed_GetPositionToOpenCarDoor(CVectorPad*, void*, s32, void*) __asm__("FUN_00303800");
    s32 FUN_00307900(void*, CVectorPad*, CVectorPad*);
    void FUN_0030a700(void*);
    s32 FUN_0030c984(f32);
    void FUN_00327478(void*, void*, void*);
    void* CBike_Construct(void*, s32, s32) __asm__("FUN_00335298");
    void FUN_00368260(void*, CVectorPad*, CVectorPad*);
    s8 FUN_00369258(f32, f32);
    s32 FUN_00392cb0(void*);
    s32 FUN_00392da0(f32, void*);
    void CPed_RestorePreviousState(void*) __asm__("FUN_00392f10");
    CScriptPathVec FUN_003ab978(s16);
    void FUN_003bb4e0(CPed*, s32);
    s32 CEntity_GetIsOnScreen(void*) __asm__("FUN_003c4318");
    void* FUN_003e68e0(s32);
    s32 FUN_003e9418(void*, void*);
    s32 FUN_003e9520(void*, void*);
    s32 CVehicle_IsUpsideDown(void*) __asm__("FUN_003e9878");
    s32 FUN_003e9930(void*, void*);
    s32 FUN_003e9ad8(void*, s32);
    s32 FUN_003f39f0(void*);
    CVehicle* FUN_003fe2f0(void*, void*);
    void* FUN_003fe718(void);
    void FUN_003ffee8(void*, void*, void*, s32);
    void FUN_003ffff8(void*, void*, void*);
    void FUN_00400120(void*, void*, void*);
    s32 FUN_00400248(void*, void*, void*);
    void FUN_0040f810(f32, CVectorPad*, void*);
    void FUN_0042a9d8(void*, CVectorPad*);
    s32 FUN_0042b050(void*);
    s32 FUN_00432888(CVectorPad*, s32*);
    void FUN_0043b370(void*);
    void FUN_0043b558(void*);
    f32 FUN_0044a0e0(f32);
    f32 FUN_0044a2d0(f32);
    f32 FUN_0044a448(f32);
    f32 FUN_0044a548(f32);
    f32 CVectorAtan2(f32, f32) __asm__("FUN_0044a648");
    void CPlaceable_SetPosn(f32, f32, f32, void*) __asm__("FUN_00472688");

    // Named external helpers used by CPed::ProcessObjective. The asm labels
    // preserve the original retail symbol linkage while giving the C++ code
    // proper Rockstar/descriptive names.
    s32 KillCharOnFootArmed(CPed* ped, const CVectorPad* carOrOurPos,
                            const CVectorPad* targetCarOrHisPos,
                            const CVectorPad* distWithTarget) __asm__("FUN_00100ba0");
    s32 KillCharOnFootMelee(CPed* ped, const CVectorPad* carOrOurPos,
                            const CVectorPad* targetCarOrHisPos,
                            const CVectorPad* distWithTarget) __asm__("FUN_00101d30");
    void CPedSay(CPed* ped, s32 soundId) __asm__("FUN_00174a90");
    void UpdateFromLeader(CPed* ped) __asm__("FUN_00181f90");
    void CWorld_Add(CEntity* entity) __asm__("FUN_0018f8f8");
    s32 ProcessLineOfSight(const CVectorPad* point1, const CVectorPad* point2,
                           CColPoint* colPoint, CEntity** entity,
                           s32 checkBuildings, s32 checkVehicles, s32 checkPeds,
                           s32 checkObjects, s32 checkDummies, s32 ignoreSeeThrough,
                           s32 ignoreSomeObjects, s32 ignoreShootThrough,
                           s32 ignoreCameraObjects) __asm__("FUN_001908c0");
    s32 CWorld_FindObjectsInRange(f32 radius, const CVectorPad* pos, s32 b2D,
                                  s16* outCount, s32 maxCount, CEntity** outEntities,
                                  s32 buildings, s32 vehicles, s32 peds, s32 objects,
                                  s32 dummies, s32 repeat) __asm__("FUN_00194858");
    s32 CWorld_FindObjectsKindaColliding(f32 radius, const CVectorPad* pos, s32 b2D,
                                         s16* outCount, s32 maxCount, CEntity** outEntities,
                                         s32 buildings, s32 vehicles, s32 peds,
                                         s32 objects, s32 dummies) __asm__("FUN_00195380");
    u8 IsPlaneModel(s32 modelId) __asm__("FUN_001a8100");
    void SetPointGunAt(CPed* ped, CEntity* target, s32 arg) __asm__("FUN_001d0198");
    void SetAttack(CPed* ped, CEntity* target) __asm__("FUN_001d0970");
    void SetPedStats(CPed* ped, s32 stats) __asm__("FUN_001eedf0");
    void SetLookFlag(CPed* ped, CEntity* target, s32 keepTryingToLook,
                     s32 cancelPrevious, s32 arg) __asm__("FUN_001f0d68");
    void ClearAimFlag(CPed* ped) __asm__("FUN_001f13d0");
    s32 IsPedInControl(CPed* ped) __asm__("FUN_001fd9e0");
    s32 IsPedShootable(CPed* ped) __asm__("FUN_001fda78");
    void SetCurrentWeapon(CPed* ped, s32 weaponType) __asm__("FUN_00200238");
    void SetIdle(CPed* ped) __asm__("FUN_00201ef0");
    void SetPedDrowning(CPed* ped) __asm__("FUN_00202208");
    void SetLookTimer(CPed* ped, s32 time) __asm__("FUN_00203a70");
    void SetAttackTimer(CPed* ped, s32 time) __asm__("FUN_00203a98");
    void SetShootTimer(CPed* ped, s32 time) __asm__("FUN_00203ba0");
    void TurnBody(CPed* ped) __asm__("FUN_00203e30");
    void SetSeekToPos(f32 dist, CPed* ped, const CVectorPad* pos) __asm__("FUN_00203e90");
    void SetSeekToEntity(f32 dist, CPed* ped, void* entity) __asm__("FUN_00204038");
    void SetFleePos(CPed* ped, const CVectorPad* pos, s32 time) __asm__("FUN_00205a68");
    void SetWanderPath(CPed* ped, s32 dir) __asm__("FUN_00206568");
    void ResetPathNodes(CPed* ped) __asm__("FUN_002097b8");
    void SetSeekCar(CPed* ped, CVehicle* vehicle, s32 door) __asm__("FUN_0020b460");
    void SetWaitState(CPed* ped, s32 state, s32* time, s32 arg3, s32 arg4) __asm__("FUN_0020ed50");
    void RestoreHeadingRate(CPed* ped) __asm__("FUN_00210720");
    CAnimBlendAssociation* BlendAnimation(f32 blendDelta, CPed* ped, void* clump,
                                          s32 groupId, s32 animId) __asm__("FUN_00215868");
    CAnimBlendAssociation* GetAnimAssociation(CPed* ped, void* clump,
                                              s32 animId) __asm__("FUN_002159a8");
    void SetLookTarget(CPed* ped, CEntity* target) __asm__("FUN_00218478");
    void SetSeekPosition(CPed* ped, const CVectorPad* pos) __asm__("FUN_00218500");
    void ClearNextPathNode(CPed* ped) __asm__("FUN_00218750");
    s32 HasNextPathNode(CPed* ped) __asm__("FUN_00218758");
    void GetSeekPosition(CVectorPad* outPos, CPed* ped) __asm__("FUN_002189e0");
    CPed* GetFleeFrom(CPed* ped) __asm__("FUN_00218a48");
    CEntity* GetThreatEntity(CPed* ped) __asm__("FUN_00218b38");
    void GetWanderingPathNodePos(CVectorPad* outPos, CPed* ped) __asm__("FUN_00218bc8");
    void UpdateSeekPositionFromPathNode(f32 zOffset, CPed* ped) __asm__("FUN_00219018");
    void SetPedInObjective(CPed* ped, CEntity* target) __asm__("FUN_00219078");
    void SetLastPedState(CPed* ped, s32 state) __asm__("FUN_002190c0");
    void SetCarInObjective(CPed* ped, CVehicle* vehicle) __asm__("FUN_00219688");
    void ReactToAttack(CPed* ped, CEntity* attacker) __asm__("FUN_002201a0");
    CPed* FindPlayerPed() __asm__("FUN_0024a430");
    CVehicle* FindPlayerVehicle() __asm__("FUN_0024a2d0");
    s32 IsPlayerOnAMission() __asm__("FUN_00255da8");
    s32 FindNodeClosestToCoors(f32 dist, CPathFind* paths, const CVectorPad* pos,
                               s32 type, s32 a, s32 b, s32 c, s32 d, s32 e) __asm__("FUN_00268880");
    void SetBeingDraggedFromCar(CPed* ped, CVehicle* vehicle, s32 door, s32 arg) __asm__("FUN_00300818");
    void SetEnterCar(CPed* ped, CVehicle* vehicle, s32 door, s32 arg) __asm__("FUN_003017e0");
    void SetExitBoat(CPed* ped, CVehicle* vehicle) __asm__("FUN_00302430");
    void SetExitCar(CPed* ped, CVehicle* vehicle, s32 arg) __asm__("FUN_003028b8");
    void GetPositionToOpenCarDoor(CVectorPad* outPos, CVehicle* vehicle, s32 door,
                                  CPed* ped) __asm__("FUN_00303800");
    s32 FindBestCoordsFromNodes(CPed* ped, CVectorPad* seekPos, CVectorPad* outPos) __asm__("FUN_00307900");
    void SetSeekBoatPosition(CPed* ped) __asm__("FUN_0030a700");
    s32 FloatToInt(f32 value) __asm__("FUN_0030c984");
    void SetCopArrestPlayer(CPed* ped, CPed* target, CVehicle* vehicle) __asm__("FUN_00327478");
    void CTheZones_GetZoneInfoForTimeOfDay(void* zoneInfo, CVectorPad* pos,
                                           CVectorPad* out) __asm__("FUN_00368260");
    s8 GetNodeHeadingFromVector(f32 x, f32 y) __asm__("FUN_00369258");
    s32 GetNextPointOnRoute(CPed* ped) __asm__("FUN_00392cb0");
    s32 HaveReachedNextPointOnRoute(f32 dist, CPed* ped) __asm__("FUN_00392da0");
    CScriptPathVec GetPointPosition(s16 point) __asm__("FUN_003ab978");
    void SetObjectiveTimer(CPed* ped, s32 time) __asm__("FUN_003bb3d8");
    void SetPedObjective(CPed* ped, s32 newObjective) __asm__("FUN_003bb4e0");
    void SetPedObjectiveWithTarget(CPed* ped, s32 newObjective, CEntity* target) __asm__("FUN_003bb670");
    void SetPedObjectiveAtPos(CPed* ped, s32 newObjective, const CVectorPad& dest) __asm__("FUN_003bc148");
    void* AllocateVehicleSlot(s32 size) __asm__("FUN_003e68e0");
    s32 IsVehiclePassenger(CVehicle* vehicle, CPed* ped) __asm__("FUN_003e9418");
    s32 IsVehicleDriver(CVehicle* vehicle, CPed* ped) __asm__("FUN_003e9520");
    s32 CanPedOpenLocks(CVehicle* vehicle, CPed* ped) __asm__("FUN_003e9930");
    s32 GetNumPassengers(CVehicle* vehicle) __asm__("FUN_003f39f0");
    CVehicle* GetIceCreamVanForEffect(CPedAttractorManager* manager, C2dEffect* effect) __asm__("FUN_003fe2f0");
    CPedAttractorManager* GetPedAttractorManager() __asm__("FUN_003fe718");
    void DeRegisterPed(CPedAttractorManager* manager, CPed* ped,
                       CPedAttractor* attractor, s32 flag) __asm__("FUN_003ffee8");
    void BroadcastArrival(CPedAttractorManager* manager, CPed* ped,
                          CPedAttractor* attractor) __asm__("FUN_003ffff8");
    void BroadcastDeparture(CPedAttractorManager* manager, CPed* ped,
                            CPedAttractor* attractor) __asm__("FUN_00400120");
    s32 IsAtHeadOfQueue(CPedAttractorManager* manager, CPed* ped,
                        CPedAttractor* attractor) __asm__("FUN_00400248");
    CWeaponInfo* GetWeaponInfoForType(s32 weaponType) __asm__("FUN_00407120");
    u32 GetRandomNumber() __asm__("FUN_00408058");
    void GetFormationPosition(f32 dist, CVectorPad* outPos, CPed* ped) __asm__("FUN_0040f810");
    void GetCarToGoToCoors(CVehicle* vehicle, CVectorPad* pos) __asm__("FUN_0042a9d8");
    s32 FindPoliceCarMissionForWantedLevel(CVehicle* vehicle) __asm__("FUN_0042b050");
    s32 ChooseModel(CVectorPad* zoneInfo, s32* outClass) __asm__("FUN_00432888");
    void RegisterVehicleOfInterest(CVehicle* vehicle) __asm__("FUN_0043b370");
    void SwitchVehicleToRealPhysics(CVehicle* vehicle) __asm__("FUN_0043b558");
    s64 GetRandomNumberInRange(u64 seed, s32 range) __asm__("FUN_00443bc8");
    f32 GameCos(f32 angle) __asm__("FUN_0044a0e0");
    f32 GameSin(f32 angle) __asm__("FUN_0044a2d0");
    f32 Acos(f32 value) __asm__("FUN_0044a448");
    f32 Asin(f32 value) __asm__("FUN_0044a548");
    CSector* CWorld_GetSector(s32 x, s32 y) __asm__("FUN_00472698");
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void ResetGameForRestart(void) {
    D_004CD3BB = 0;
    Audio_SetE18(DMAudio);
    D_00488EB4 = 0;
    Audio_Service(DMAudio);
    CMenuManager_m_bWantToRestart = 1;
    if (FUN_0024a430() == NULL) {
        SetupPlayerPed(0, 0);
    }
    FUN_003b6b20(CMenuManager_GetInstance(), 0);
    CMenuManager_ShutDown(CMenuManager_GetInstance());
    Audio_SetVolume60(DMAudio, 0);
    Audio_SetVolume88(DMAudio, 0);
    for (s32 i = 8; i >= 0; i--) {
        CStats_FavoriteRadioStationList[i] = 0;
    }
    if (D_0048A620 != 0) {
        D_0048A620 = 0;
        CClock_ms_nLastClockTick = m_snTimeInMilliseconds;
    }
    if (FUN_00255da8() != 0) {
        for (CRunningScript* s = CTheScripts_pActiveScripts; s != NULL; s = s->m_pNext) {
            if (s->m_bIsMissionScript != 0) {
                CMissionCleanup_Process(CTheScripts_MissionCleanUp, s, 1);
            }
        }
    }
    Audio_SetCB0(DMAudio, m_snTimeInMilliseconds);
    CStats_Init();
    TheCamera.m_Blur.m_imotionBlurAddAlpha = -1;
    bHasPlayerCheated = 0;
    D_00481CD4 = 0;
    TheCamera.m_Blur.m_nUnk00 = -1;
    TheCamera.m_Blur.m_nUnk08 = -1;
    TheCamera.m_Blur.m_nUnk04 = -1;
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    FUN_002af170(gpMenuPrefs, 0);
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    CHud_SetClockTargetDuration(TheHud, 0);
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    CHud_SetClockTargetActive(TheHud, 0);
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    CHud_SetUnk18(TheHud, 0);
    D_00488284 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bad28);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 ScriptSetPedStayInArea(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 6, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    f32 xMin = ScriptParams[1].f;
    f32 yMin = ScriptParams[2].f;
    f32 xMax = ScriptParams[3].f;
    f32 yMax = ScriptParams[4].f;
    if (xMax < xMin) {
        f32 tmp = xMin;
        xMin = xMax;
        xMax = tmp;
    }
    if (yMax < yMin) {
        f32 tmp = yMin;
        yMin = yMax;
        yMax = tmp;
    }
    ped->bMoveAreaFlag = (ScriptParams[5].i != 0);
    if (xMin == 0.0f && yMin == 0.0f && xMax == 0.0f && yMax == 0.0f) {
        ped->bStayInArea = false;
    } else {
        ped->bStayInArea = true;
        ped->m_fAreaMinX = xMin;
        ped->m_fAreaMinY = yMin;
        ped->m_fAreaMaxX = xMax;
        ped->m_fAreaMaxY = yMax;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003baf50);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (movn vs beqz/xori diff in UpdateCompareFlag only)
s32 ScriptHasPedHitMoveArea(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    script->UpdateCompareFlag(ped != NULL && ped->bHitMoveArea != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb0b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (beql/movn vs beqz/xori diff in UpdateCompareFlag only)
s32 ScriptIsPedInStayArea(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    script->UpdateCompareFlag(ped != NULL && ped->bStayInArea != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb198);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 ScriptIsPedOutsideStayArea(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    bool outsideArea = false;
    if (ped != NULL && ped->bStayInArea != 0) {
        if (ped->m_fAreaMaxX < ped->m_matrix.pos.x ||
            ped->m_matrix.pos.x < ped->m_fAreaMinX ||
            ped->m_fAreaMaxY < ped->m_matrix.pos.y ||
            ped->m_matrix.pos.y < ped->m_fAreaMinY) {
            outsideArea = true;
        }
    }
    script->UpdateCompareFlag(outsideArea);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb280);
#endif

#ifdef NON_MATCHING
extern "C" void SetObjectiveTimer(CPed* ped, s32 time) __asm__("FUN_003bb3d8");
extern "C" void SetObjectiveTimer(CPed* ped, s32 time) {
    if (time != 0) {
        if (ped->m_objectiveTimer < m_snTimeInMilliseconds) {
            ped->m_objectiveTimer = m_snTimeInMilliseconds + time;
        }
    } else {
        ped->m_objectiveTimer = 0;
    }
}
#else
void FUN_003bb3d8(void* ped, s32 time) {
    if (time != 0) {
        if (*(u32*)((u8*)ped + 0x6DC) < m_snTimeInMilliseconds) {
            *(u32*)((u8*)ped + 0x6DC) = m_snTimeInMilliseconds + time;
            return;
        }
    } else {
        *(u32*)((u8*)ped + 0x6DC) = 0;
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (jump table in rodata.rodata.s)
void CPed::SetStoredObjective() {
    if (m_prevObjective != m_objective) {
        switch (m_objective) {
        case 3:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 24:
        case 25:
        case 39:
        case 40:
        case 43:
        case 44:
        case 45:
        case 49:
        case 53:
            break;
        default:
            m_prevObjective = m_objective;
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb408);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (jump table in rodata.rodata.s)
void CPed::ForceStoredObjective(s32 objective) {
    if (objective == 0x11 || objective == 0x12) {
        switch (m_objective) {
        case 3:
        case 8:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 17:
        case 18:
        case 24:
        case 25:
        case 39:
        case 40:
        case 43:
        case 44:
        case 45:
        case 49:
        case 53:
            return;
        }
    }
    m_prevObjective = m_objective;
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb450);
#endif

#ifdef NON_MATCHING
extern "C" s32 IsObjectiveNonOverridable(CPed* ped, s32 objective) __asm__("FUN_003bb4a0");
extern "C" s32 IsObjectiveNonOverridable(CPed* ped, s32 objective) {
    (void)ped;
    if (objective == 0x10 || objective == 0x1D || objective == 0x12 || objective == 0x11 || objective == 0x26) {
        return 1;
    }
    return 0;
}
#else
s32 FUN_003bb4a0(void* ped, s32 state) {
    if (state == 0x10 || state == 0x1D || state == 0x12 || state == 0x11 || state == 0x26) {
        return 1;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPed::SetObjective(s32 newObj) {
    if (m_pLastVehicle != NULL) {
        m_pLastVehicle->m_nFlags268 &= ~2ULL;
    }
    if (m_nPedState == 0x39 || m_nPedState == 0x3A) {
        return;
    }
    if (m_attachedTo != NULL) {
        return;
    }

    if (newObj == 0) {
        if ((m_objective == 0x10 || m_objective == 0x11 || m_objective == 0x12 || m_objective == 0x26) &&
            FUN_001fd9e0(this) == 0 && ::IsPedPlayer(this) == 0) {
            m_nPedFlags0 |= 0x800000000000000ULL;
            return;
        }
        m_objective = 0;
        m_prevObjective = 0;
    } else {
        if (m_prevObjective == newObj && newObj != 0) {
            return;
        }
        FUN_003bb3d8(this, 0);
        if (m_objective == newObj) {
            return;
        }
        if (FUN_003bb4a0(this, m_objective) != 0) {
            m_prevObjective = newObj;
        } else {
            if (m_objective != newObj) {
                this->SetStoredObjective();
            }
            m_objective = newObj;
        }
        m_nPedFlags0 &= ~0x8000000000ULL;
        switch (newObj) {
        case 0:
            m_prevObjective = 0;
            break;
        case 0x20:
            m_nWaitTimer = 0;
            FUN_00201ef0(this);
            ::SetMoveState(this, 1);
            break;
        default:
            break;
        }
    }
}

extern "C" void FUN_003bb4e0(CPed* ped, s32 newObj) {
    ped->SetObjective(newObj);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb4e0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPed::SetObjective(s32 newObj, void* entity) {
    if (entity == NULL) {
        return;
    }
    CEntity* pEntity = static_cast<CEntity*>(entity);
    CPed* pPed = static_cast<CPed*>(entity);
    CVehicle* pVehicle = static_cast<CVehicle*>(entity);

    if (m_nPedState == 0x39 || m_nPedState == 0x3A || m_nPedState == 0x20) {
        return;
    }
    if ((GetPedHostInfo()->m_nFlags >> 9) & 1) {
        return;
    }
    if (m_prevObjective == newObj && newObj != 0) {
        return;
    }
    if (pPed == this) {
        return;
    }
    if (m_attachedTo != NULL && newObj != 8 && newObj != 9 && newObj != 0x15 && newObj != 0x16) {
        return;
    }

    if (m_objective == newObj) {
        switch (newObj) {
        case 8:
        case 9:
        case 0x32:
            if (m_pedInObjective == pEntity) {
                return;
            }
            if (m_snTimeInMilliseconds < m_nShootTimer && m_pedInObjective != NULL &&
                CPed_IsFacingEntity(1.0471976f, this, m_pedInObjective) != 0) {
                return;
            }
            break;
        case 0x0C:
        case 0x0D:
        case 0x0E:
        case 0x0F:
        case 0x17:
        case 0x1C:
        case 0x33:
            if (m_pedInObjective == pEntity) {
                return;
            }
            if ((m_nPedFlags0 & 0x2000000000ULL) != 0) {
                FUN_002097b8(this);
            }
            break;
        case 0x10:
        case 0x26:
        case 0x29:
            return;
        case 0x11:
        case 0x12:
        case 0x16:
        case 0x1F:
        case 0x22:
            if (m_carInObjective == pVehicle) {
                return;
            }
            if (newObj == 0x22 && (m_nPedFlags & 0x200000000000ULL) != 0) {
                return;
            }
            break;
        case 0x15:
            if (m_pPointGunAt == pEntity) {
                return;
            }
            break;
        case 0x1D:
            if (m_leader == pPed) {
                return;
            }
            break;
        case 0x2E:
            if (m_pedInObjective == pEntity) {
                return;
            }
            break;
        default:
            break;
        }
    } else {
        if ((newObj == 0x10 || newObj == 0x26) && ::IsPedInVehicle(this) == 0) {
            return;
        }
    }

    m_nPedFlags0 &= ~0x8000000000ULL;
    CPed_ClearPointGunAt(this);
    FUN_003bb3d8(this, 0);

    if (FUN_003bb4a0(this, m_objective) != 0 && FUN_003bb4a0(this, newObj) == 0) {
        m_prevObjective = newObj;
    } else {
        if (m_objective != newObj) {
            if (FUN_003bb4a0(this, newObj) != 0) {
                ForceStoredObjective(newObj);
            } else {
                SetStoredObjective();
            }
        }
        m_objective = newObj;
    }

    switch (newObj) {
    case 2:
        FUN_00219078(this, reinterpret_cast<s32>(entity));
        if (m_pedInObjective != NULL) {
            CEntity_RegisterReference(m_pedInObjective, &m_pedInObjective);
        }
        FUN_00201ef0(this);
        FUN_00203a08(this, m_pedInObjective);
        break;
    case 7:
        FUN_003bb3d8(this, reinterpret_cast<s32>(entity));
        break;
    case 8:
    case 9:
    case 0x25:
    case 0x32: {
        FUN_00218750(this);
        m_nPedFlags0 &= ~0x40000000ULL;
        if (m_pedInObjective != NULL) {
            ::CleanUpOldReference(m_pedInObjective, &m_pedInObjective);
        }
        if (m_pSeekTarget != NULL) {
            ::CleanUpOldReference(m_pSeekTarget, &m_pSeekTarget);
        }
        m_pSeekTarget = pEntity;
        FUN_00219078(this, reinterpret_cast<s32>(entity));
        CVectorPad zero(0.0f, 0.0f, 0.0f);
        FUN_00218500(this, &zero);
        if (m_pedInObjective != NULL) {
            CEntity_RegisterReference(m_pedInObjective, &m_pedInObjective);
        }
        m_pSeekTarget = pEntity;
        if (entity != NULL) {
            CEntity_RegisterReference(pEntity, &m_pSeekTarget);
        }
        if (::IsPedPlayer(this) == 0 && GetPedHostInfo()->m_pTarget != NULL &&
            GetPedHostInfo()->m_pTarget->IsPed()) {
            CPed* pTargetPed = static_cast<CPed*>(GetPedHostInfo()->m_pTarget);
            if (pTargetPed->m_nPedState == 0x3A || pTargetPed->m_nPedState == 0x39) {
                GetPedHostInfo()->SetPartner(this, NULL, 0);
            }
        }
        if (FUN_002ceb08(GetWeapon()) != 0) {
            FUN_001009f8(this, 1);
        }
        break;
    }
    case 0x0A:
    case 0x0B:
    case 0x0C:
    case 0x0D:
    case 0x0E:
    case 0x1C: {
        if (m_pedInObjective != NULL) {
            ::CleanUpOldReference(m_pedInObjective, &m_pedInObjective);
        }
        FUN_00219078(this, reinterpret_cast<s32>(entity));
        CVectorPad zero(0.0f, 0.0f, 0.0f);
        FUN_00218500(this, &zero);
        if (m_pedInObjective != NULL) {
            CEntity_RegisterReference(m_pedInObjective, &m_pedInObjective);
        }
        break;
    }
    case 0x0F:
        FUN_00219078(this, reinterpret_cast<s32>(entity));
        if (m_pedInObjective != NULL) {
            CEntity_RegisterReference(m_pedInObjective, &m_pedInObjective);
        }
        m_pedFormation = 1;
        break;
    case 0x10:
    case 0x26:
    case 0x29:
        FUN_00219688(this, reinterpret_cast<s32>(entity));
        if ((m_carInObjective->m_nFlags260 & 0x2000000000000ULL) != 0 && m_leaveCarTimer == 0) {
            for (s32 i = 0; i < m_carInObjective->m_nMaxPassengers; i++) {
                if (CVehicle_GetPassenger(m_carInObjective, i) == this) {
                    m_leaveCarTimer = m_snTimeInMilliseconds + 1200 * i;
                    break;
                }
            }
        }
        break;
    case 0x11:
    case 0x12:
        if (m_nMoveState == 1) {
            ::SetMoveState(this, 4);
        }
        if ((pVehicle->m_vehType == 1 || pVehicle->m_vehType == 2) &&
            m_pCurrentPhysSurface != pVehicle && ::IsPedPlayer(this) == 0) {
            RestorePreviousObjective();
            break;
        }
        // fall through
    case 0x16:
    case 0x1F:
    case 0x22: {
        FUN_00219688(this, reinterpret_cast<s32>(entity));
        FUN_00218478(this, m_carInObjective);
        CVectorPad zero(0.0f, 0.0f, 0.0f);
        FUN_00218500(this, &zero);
        if (newObj == 0x1F) {
            m_objectiveTimer = m_snTimeInMilliseconds + 10000;
        } else if (m_objective == 0x11 && CharCreatedBy == 2 &&
                   (m_carInObjective->m_nEntityStatus == 13 ||
                    *reinterpret_cast<u16*>(GetPad(PlayerInFocus) + 0x96) != 0)) {
            FUN_003bb3d8(this, 14000);
        } else {
            m_objectiveTimer = 0;
        }
        break;
    }
    case 0x15:
        SetWeaponLockOnTarget(pEntity);
        break;
    case 0x1D:
        FUN_00211868(this, entity);
        RestorePreviousObjective();
        break;
    case 0x2E:
    case 0x33:
        FUN_00219078(this, reinterpret_cast<s32>(entity));
        if (m_pedInObjective != NULL) {
            CEntity_RegisterReference(m_pedInObjective, &m_pedInObjective);
        }
        break;
    default:
        break;
    }
}

extern "C" void FUN_003bb670(void* ped, s32 newObj, void* entity) {
    static_cast<CPed*>(ped)->SetObjective(newObj, entity);
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb670);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPed::SetObjective(s32 newObj, const CVectorPad& dest, f32 safeDist) {
    if (m_nPedState == 0x39 || m_nPedState == 0x3A) {
        return;
    }
    if (m_prevObjective == newObj && newObj != 0) {
        return;
    }
    if (m_objective == newObj) {
        if (newObj == 0x17 || newObj == 0x18 || newObj == 0x19 || newObj == 0x31) {
            if (m_nextRoutePointPos == dest && m_distanceToCountSeekDone == safeDist) {
                return;
            }
            if ((m_nPedFlags0 & 0x2000000000ULL) != 0) {
                FUN_002097b8(this);
            }
        } else if (newObj == 4) {
            if (m_vecSpotToGuard == dest && m_radiusToGuard == safeDist) {
                return;
            }
        }
    }
    CPed_ClearPointGunAt(this);
    FUN_003bb3d8(this, 0);
    m_nPedFlags0 &= ~0x8000000000ULL;
    if (FUN_003bb4a0(this, m_objective) != 0) {
        m_prevObjective = newObj;
    } else {
        if (m_objective != newObj) {
            this->SetStoredObjective();
        }
        m_objective = newObj;
    }
    if (newObj == 4) {
        m_vecSpotToGuard = dest;
        m_radiusToGuard = safeDist;
    } else if (newObj == 0x17 || newObj == 0x18 || newObj == 0x19 || newObj == 0x31) {
        FUN_00218750(this);
        m_nextRoutePointPos = dest;
        FUN_00218500(this, &m_nextRoutePointPos);
        m_nPedFlags0 |= 0x40000000ULL;
        if ((m_nPedFlags0 & 0x2000000000ULL) != 0) {
            FUN_002097b8(this);
        }
    }
}

extern "C" void FUN_003bbd68(f32 safeDist, void* ped, s32 newObj, CVectorPad* dest) {
    ((CPed*)ped)->SetObjective(newObj, *dest, safeDist);
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bbd68);
#endif

#ifdef NON_MATCHING
extern "C" void SetObjectiveFollowRoute(CPed* ped, s32 newObj, s16 routeId, s16 routeMode) __asm__("FUN_003bc028");
extern "C" void SetObjectiveFollowRoute(CPed* ped, s32 newObj, s16 routeId, s16 routeMode) {
    if (ped->m_nPedState == CPed::PED_DIE || ped->m_nPedState == CPed::PED_DEAD) {
        return;
    }
    if (ped->m_prevObjective == newObj && newObj != 0) {
        return;
    }
    if (ped->m_objective != newObj || newObj != 0x1E || FUN_003c1168(ped, routeId, routeMode) == 0) {
        CPed_ClearPointGunAt(ped);
        FUN_003bb3d8(ped, 0);
        ped->m_nPedFlags0 &= ~0x8000000000ULL;
        if (FUN_003bb4a0(ped, ped->m_objective) != 0) {
            ped->m_prevObjective = newObj;
        } else {
            if (ped->m_objective == newObj) {
                ped->m_objective = newObj;
            } else {
                ped->SetStoredObjective();
                ped->m_objective = newObj;
            }
        }
        if (newObj == 0x1E) {
            FUN_00392c18(ped, routeId, routeMode);
        }
    }
}
#else
void FUN_003bc028(void* ped, s32 state, s16 a, s16 b) {
    u8* p = (u8*)ped;
    if (*(s32*)(p + 0x8C4) == 0x39) {
        return;
    }
    if (*(s32*)(p + 0x8C4) == 0x3A) {
        return;
    }
    {
        if (*(s32*)(p + 0x280) == state) {
            if (state != 0) {
                return;
            }
        }
        s32 cur = *(s32*)(p + 0x8A4);
        if (cur != state || state != 0x1E || FUN_003c1168(ped, a, b) == 0) {
            CPed_ClearPointGunAt(ped);
            FUN_003bb3d8(ped, 0);
            *(u64*)(p + 0x1C8) &= 0xFFFFFF7FFFFFFFFFULL;
            if (FUN_003bb4a0(ped, *(s32*)(p + 0x8A4)) != 0) {
                *(s32*)(p + 0x280) = state;
            } else {
                if (*(s32*)(p + 0x8A4) == state) {
                    *(s32*)(p + 0x8A4) = state;
                } else {
                    static_cast<CPed*>(ped)->SetStoredObjective();
                    *(s32*)(p + 0x8A4) = state;
                }
            }
            if (state == 0x1E) {
                FUN_00392c18(ped, a, b);
            }
        }
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPed::SetObjective(s32 newObj, const CVectorPad& dest) {
    if (m_nPedState == 0x39 || m_nPedState == 0x3A) {
        return;
    }
    if (m_prevObjective == newObj && newObj != 0) {
        return;
    }
    if (m_objective == newObj) {
        if (newObj == 0x17 || newObj == 0x18 || newObj == 0x19 || newObj == 0x31) {
            if (m_nextRoutePointPos == dest) {
                return;
            }
            if ((m_nPedFlags0 & 0x2000000000ULL) != 0) {
                FUN_002097b8(this);
            }
        } else if (newObj == 4) {
            if (m_vecSpotToGuard == dest) {
                return;
            }
        }
    }
    CPed_ClearPointGunAt(this);
    FUN_003bb3d8(this, 0);
    m_nPedFlags0 &= ~0x8000000000ULL;
    switch (newObj) {
    case 4:
        m_vecSpotToGuard = dest;
        m_radiusToGuard = 5.0f;
        ::SetMoveState(this, 1);
        break;
    case 0x17:
    case 0x18:
    case 0x27:
    case 0x28:
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x35:
        m_nPedFlags0 &= ~0x4000ULL;
        FUN_00218750(this);
        m_nextRoutePointPos = dest;
        FUN_00218500(this, &m_nextRoutePointPos);
        SetPedMoveSpeedRatio(0.5f, this);
        if ((m_nPedFlags0 & 0x2000000000ULL) != 0) {
            FUN_002097b8(this);
        }
        if (newObj == 0x27) {
            SetPedMoveSpeedRatio(m_attractor->m_fDistanceToCountSeekDone, this);
            m_acceptableHeadingOffset = m_attractor->m_fAcceptableHeading;
        }
        if (newObj == 0x28) {
            SetPedMoveSpeedRatio(m_attractor->m_fDistanceToCountSeekDone, this);
            m_acceptableHeadingOffset = m_attractor->m_fAcceptableHeading;
        }
        if (newObj == 0x2B) {
            SetPedMoveSpeedRatio(m_attractor->m_fDistanceToCountSeekDone, this);
            m_acceptableHeadingOffset = m_attractor->m_fAcceptableHeading;
        }
        if (newObj == 0x2C) {
            SetPedMoveSpeedRatio(m_attractor->m_fDistanceToCountSeekDone, this);
            m_acceptableHeadingOffset = m_attractor->m_fAcceptableHeading;
        }
        if (newObj == 0x2D) {
            m_nPedFlags0 |= 0x4000ULL;
            SetPedMoveSpeedRatio(m_attractor->m_fDistanceToCountSeekDone, this);
            m_acceptableHeadingOffset = m_attractor->m_fAcceptableHeading;
        }
        if (newObj == 0x35) {
            m_nPedFlags0 |= 0x4000ULL;
            SetPedMoveSpeedRatio(m_attractor->m_fDistanceToCountSeekDone, this);
            m_acceptableHeadingOffset = m_attractor->m_fAcceptableHeading;
        }
        m_nPedFlags0 &= ~0x40000000ULL;
        {
            f32 dx = m_nextRoutePointPos.x - m_matrix.pos.x;
            f32 dy = m_nextRoutePointPos.y - m_matrix.pos.y;
            if (dx * dx + dy * dy < m_distanceToCountSeekDone * m_distanceToCountSeekDone) {
                if (newObj == 0x27 || newObj == 0x28 || newObj == 0x2B || newObj == 0x2C || newObj == 0x2D || newObj == 0x35) {
                    f32 diff = m_fRotationCur - m_attractorHeading;
                    if (diff < 0.0f) {
                        diff = -diff;
                    }
                    if (diff < m_acceptableHeadingOffset) {
                        return;
                    }
                } else {
                    return;
                }
            }
        }
        break;
    case 0x19:
    case 0x31:
        m_nPedFlags0 |= 0x4000ULL;
        FUN_00218750(this);
        m_nextRoutePointPos = dest;
        FUN_00218500(this, &m_nextRoutePointPos);
        SetPedMoveSpeedRatio(0.5f, this);
        m_nPedFlags0 |= 0x40000000ULL;
        {
            f32 dx = m_nextRoutePointPos.x - m_matrix.pos.x;
            f32 dy = m_nextRoutePointPos.y - m_matrix.pos.y;
            if (dx * dx + dy * dy < m_distanceToCountSeekDone * m_distanceToCountSeekDone) {
                return;
            }
        }
        break;
    default:
        break;
    }
    if (FUN_003bb4a0(this, m_objective) != 0) {
        m_prevObjective = newObj;
    } else {
        if (m_objective != newObj) {
            this->SetStoredObjective();
        }
        m_objective = newObj;
    }
}

extern "C" void FUN_003bc148(void* ped, s32 newObj, CVectorPad* dest) {
    ((CPed*)ped)->SetObjective(newObj, *dest);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bc148);
#endif

#ifdef NON_MATCHING
extern "C" void SetObjectiveWithHeading(f32 heading, CPed* ped, s32 newObj, CVectorPad* dest) __asm__("FUN_003bc6c8");
extern "C" void SetObjectiveWithHeading(f32 heading, CPed* ped, s32 newObj, CVectorPad* dest) {
    if (newObj == 0x27 || newObj == 0x28 || newObj == 0x2B || newObj == 0x2C || newObj == 0x2D || newObj == 0x35) {
        CPed_ClearPointGunAt(ped);
        CVectorPad tmp = *dest;
        FUN_003bc148(ped, newObj, &tmp);
        ped->m_attractorHeading = heading;
    }
}
#else
void FUN_003bc6c8(f32 val, void* ped, s32 state, CVectorPad* v) {
    if (state == 0x27 || state == 0x28 || state == 0x2B || state == 0x2C || state == 0x2D || state == 0x35) {
        CPed_ClearPointGunAt(ped);
        CVectorPad tmp = *v;
        FUN_003bc148(ped, state, &tmp);
        *(f32*)((u8*)ped + 0x2A0) = val;
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPed::ClearObjective() {
    if (FUN_001fd9e0(this) != 0) {
        m_objective = 0;
    } else {
        if (m_nPedState != 0x37) {
            m_nPedFlags |= 8ULL;
            return;
        }
        m_objective = 0;
    }

    FUN_00219078(this, 0);
    FUN_00219688(this, 0);
    if (m_nPedState != 0x37 || m_pMyVehicle == NULL) {
        FUN_00201ef0(this);
        ::SetMoveState(this, 1);
        return;
    }

    if (m_pMyVehicle->m_pDriver != this) {
        if ((m_fHealth < 1.0f && FUN_001d8d78(-0.3f, this) == 0) ||
            (m_nPedFlags0 & 0x400000ULL) != 0) {
            FUN_003bb670(this, 0x26, m_pMyVehicle);
            if (::IsPedPlayer(this) == 0) {
                m_nPedFlags0 &= ~0x1000000000000ULL;
            }
        } else {
            FUN_003bb670(this, 0x10, m_pMyVehicle);
            if (::IsPedPlayer(this) == 0) {
                m_nPedFlags0 |= 0x1000000000000ULL;
            }
        }
    }
    FUN_002190c0(this, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bc778);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (v0 vs a2 register diff at 0x480 load only)
void CPed::RestorePreviousObjective() {
    if (m_objective == 0) {
        return;
    }
    if (m_objective != 0x10 && m_objective != 0x12 &&
        m_objective != 0x11 && m_nPedState != 0x3B) {
        FUN_00219078(this, 0);
    }
    if (m_objective == 7) {
        m_objective = 0;
        if (m_pMyVehicle != NULL) {
            FUN_003bb670(this, 0x10);
        }
    } else {
        m_objective = m_prevObjective;
        m_prevObjective = 0;
    }
    m_nPedFlags0 &= ~0x8000000000ULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bc8f8);
#endif

static inline f32 AbsF(f32 x) {
    return x < 0.0f ? -x : x;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPed::ProcessObjective() {
    if ((m_nPedFlags & 0x8ULL) != 0) {
        if (IsPedInControl() || m_nPedState == 0x37) {
            ClearObjective();
            m_nPedFlags &= ~0x8ULL;
        }
    }

    UpdateFromLeader(this);

    if (m_objective == 0 && (m_nPedState != 0x25 || m_leader != NULL)) {
        return;
    }

    if (!IsPedInControl() &&
        m_nPedState != 0x37 && m_nPedState != 0x33 && m_nPedState != 0x32) {
        return;
    }

    CVectorPad curPos;
    if (IsPedInVehicle()) {
        if (m_pMyVehicle != NULL) {
            curPos = m_pMyVehicle->GetPosition();
        } else {
            if (m_objective == 0x11 || m_objective == 0x12) {
                QuitEnteringCar();
            }
            SetInVehicle(0);
            return;
        }
    } else {
        curPos = GetPosition();
    }

    CVectorPad diffToTarget;
    if (m_pedInObjective != NULL) {
        CVectorPad targetPos;
        if (IsPedInVehicle() && m_pedInObjective->m_nPedState != 0x3C &&
            m_pedInObjective->m_pMyVehicle != NULL) {
            targetPos = m_pedInObjective->m_pMyVehicle->GetPosition();
        } else {
            targetPos = m_pedInObjective->GetPosition();
        }
        diffToTarget = targetPos - curPos;
    } else if (m_carInObjective != NULL) {
        CVectorPad carPos = m_carInObjective->GetPosition();
        diffToTarget = carPos - curPos;
    }

    switch (m_objective) {
    case 1:
        if (m_nPedState != 0x37) {
            m_objective = 0;
            break;
        }
        ::SetIdle(this);
        if (m_attractor == NULL) {
            m_objective = 0;
            SetMoveState(1);
            break;
        }
        if (m_objectiveTimer != 0 && m_objectiveTimer < m_snTimeInMilliseconds) {
            BroadcastDeparture(GetPedAttractorManager(), this, m_attractor);
            m_objectiveTimer = 0;
        }
        break;

    case 2:
        if (m_pedInObjective == NULL) {
            m_objective = 0;
            u32 r = GetRandomNumber();
            s32 dir = static_cast<s8>(static_cast<s32>(GetRandomNumberInRange(static_cast<u64>(r), 8)));
            SetWanderPath(dir);
        } else if (m_pedInObjective->m_nPedType == 6 && m_pedInObjective->m_nPedState == 0x3A) {
            m_objective = 0;
            u32 r = GetRandomNumber();
            s32 dir = static_cast<s8>(static_cast<s32>(GetRandomNumberInRange(static_cast<u64>(r), 8)));
            SetWanderPath(dir);
            SetPedInObjective(this, 0);
        }
        break;

    case 3:
        if (m_leaveCarTimer < m_snTimeInMilliseconds) {
            if (IsPedInVehicle()) {
                if (m_pMyVehicle != NULL) {
                    SetPedObjectiveWithTarget(this, 0x10, m_pMyVehicle);
                    m_nPedFlags0 |= 0x8000000000ULL;
                    break;
                }
            }
            if (m_nPedState != 8) {
                CVectorPad pos = GetPosition();
                SetFleePos(this, &pos, 10000);
                m_nPedFlags0 |= 0x40000000ULL;
                ClearNextPathNode(this);
            }
        }
        break;

    case 4: {
        CVectorPad guardDiff = m_vecSpotToGuard - GetPosition();
        if (m_pedInObjective != NULL) {
            ::SetLookFlag(this, m_pedInObjective, 1, 0, 0);
            if (m_pedInObjective != NULL) {
                m_pSeekTarget = m_pedInObjective;
                m_pedInObjective->RegisterReference(&m_pSeekTarget);
            } else {
                m_pSeekTarget = NULL;
            }
            TurnBody(this);
        }
        if (2.0f * m_radiusToGuard < guardDiff.MagnitudeSqr()) {
            SetSeekToPos(m_radiusToGuard, this, &m_vecSpotToGuard);
        } else if (m_pedInObjective == NULL || m_pedInObjective->m_nPedState == 0x3A) {
            if (m_lookTimer < m_snTimeInMilliseconds) {
                ScanForThreats();
                u32 rnd = GetRandomNumber();
                s32 delta = static_cast<s32>(GetRandomNumberInRange(static_cast<u64>(rnd), 1000));
                ::SetLookTimer(this, delta + 500);
                if (rnd == 0x100000 ||
                    (rnd == 0x800000 && GetThreatEntity(this) != NULL) ||
                    GetThreatEntity(this) != NULL) {
                    if (GetThreatEntity(this)->IsPed()) {
                        SetPedObjectiveWithTarget(this, 8, GetThreatEntity(this));
                    }
                }
            }
        } else if (m_radiusToGuard < guardDiff.MagnitudeSqr()) {
            SetSeekToPos(m_radiusToGuard, this, &m_vecSpotToGuard);
        } else {
            ::SetIdle(this);
        }
        break;
    }

    case 6:
        if (!IsPedInVehicle()) {
            m_objective = 0;
            break;
        }
        // fall through
    case 7:
        SetPedState(0x37);
        break;

    case 9:
        if (m_pedInObjective == NULL) {
            ClearLookFlag();
            m_nPedFlags0 |= 0x8000000000ULL;
            break;
        }
        if (m_pedInObjective->IsPlayer() && CharCreatedBy != 2 && m_nPedType != 6) {
            CPed* player = FindPlayerPed();
            if (player->m_nCurrentCops != 0 && (m_nPedFlags0 & 0x20000000000ULL) == 0) {
                ::SetPedObjective(this, 3);
                break;
            }
        }
        if (IsPedInVehicle() && m_pMyVehicle != NULL) {
            if (diffToTarget.MagnitudeSqr() < 20.0f) {
                if (m_pMyVehicle->m_vecFrictionMoveSpeed.MagnitudeSqr() < 0.0004f) {
                    if (m_pedInObjective->IsInVehicle()) {
                        if (!m_pedInObjective->IsInVehicle()) {
                            break;
                        }
                        if (!m_pedInObjective->m_pMyVehicle->CanPedExitCar(false)) {
                            break;
                        }
                    }
                    m_pMyVehicle->AutoPilot.m_nCruiseSpeed = 0;
                    m_pMyVehicle->AutoPilot.m_nCarMission = 0;
                    SetPedObjectiveWithTarget(this, 0x10, m_pMyVehicle);
                    break;
                }
            }
            if (m_pMyVehicle->m_pDriver != this ? m_pMyVehicle->AutoPilot.m_nCarMission == 1 :
                (m_pMyVehicle->AutoPilot.m_nCarMission == 0 || m_pMyVehicle->AutoPilot.m_nCarMission == 1)) {
                if (m_pMyVehicle->m_nGettingInDoorFlags == 0) {
                    m_pMyVehicle->m_nEntityStatus = 3;
                    if (m_nPedType == 6) {
                        tHandlingData* hd = static_cast<tHandlingData*>(m_pMyVehicle->m_pHandlingData);
                        s32 wanted = gPlayers[PlayerInFocus].m_pPed->m_nWantedLevel;
                        m_pMyVehicle->AutoPilot.m_nCruiseSpeed =
                            static_cast<u8>(static_cast<s32>(hd->m_fMaxCruiseVelocity * ((wanted * 0.1f + 0.6f) * 60.0f)));
                        m_pMyVehicle->AutoPilot.m_nCarMission = static_cast<u8>(FindPoliceCarMissionForWantedLevel(m_pMyVehicle));
                    } else {
                        tHandlingData* hd = static_cast<tHandlingData*>(m_pMyVehicle->m_pHandlingData);
                        m_pMyVehicle->AutoPilot.m_nCruiseSpeed =
                            static_cast<u8>(static_cast<s32>(hd->m_fMaxCruiseVelocity * 48.0f));
                        m_pMyVehicle->AutoPilot.m_nCarMission = 2;
                    }
                    m_pMyVehicle->AutoPilot.m_nDrivingStyle = 2;
                }
            }
            break;
        }
        if (diffToTarget.MagnitudeSqr() > 50.0f &&
            (m_nPedFlags0 & 0x20000000000ULL) == 0 && m_attachedTo == NULL) {
            if (m_pMyVehicle != NULL) {
                m_pMyVehicle->AutoPilot.m_nCruiseSpeed = 0;
                SetPedObjectiveWithTarget(this, 0x12, m_pMyVehicle);
                m_nPedFlags0 |= 0x4000ULL;
            } else {
                CVectorPad myPos = GetPosition();
                CEntity* objects[6];
                s16 numObjects = 0;
                CWorld_FindObjectsInRange(15.0f, &myPos, 1, &numObjects, 6, objects, 0, 1, 0, 0, 0, 0);
                f32 bestDist = 3600.0f;
                CVehicle* bestCar = NULL;
                for (s32 i = 0; i < numObjects; i++) {
                    CVehicle* car = static_cast<CVehicle*>(objects[i]);
                    CVectorPad d = car->GetPosition() - myPos;
                    f32 distSqr = d.MagnitudeSqr();
                    if (distSqr < bestDist && car != m_pedInObjective->m_pMyVehicle &&
                        CanPedOpenLocks(car, this) && car->m_fHealth > 250.0f &&
                        car->m_nEntityStatus != 5) {
                        bestCar = car;
                        bestDist = distSqr;
                    }
                }
                SetMyVehicle(bestCar);
                if (m_pMyVehicle != NULL) {
                    m_pMyVehicle->AutoPilot.m_nCruiseSpeed = 0;
                    SetPedObjectiveWithTarget(this, 0x12, m_pMyVehicle);
                    m_nPedFlags0 |= 0x4000ULL;
                } else if (!GetIsOnScreen()) {
                    CVectorPad checkPos = myPos;
                    s32 nodeIdx = FindNodeClosestToCoors(20.0f, gThePaths, &checkPos, 0, 0, 0, 0, 0, 0);
                    if (nodeIdx >= 0) {
                        CPathNode& node = gThePaths->m_pathNodes[nodeIdx];
                        CVectorPad nodePos = node.GetPos();
                        s16 hitCount = 0;
                        CWorld_FindObjectsKindaColliding(10.0f, &nodePos, 1, &hitCount, 2, NULL, 0, 0, 1, 1, 0);
                        if (hitCount == 0) {
                            CVectorPad zonePos = myPos;
                            CVectorPad dummyZone;
                            CTheZones_GetZoneInfoForTimeOfDay(TheZones, &zonePos, &dummyZone);
                            s32 randVal;
                            s32 modelId = ChooseModel(&dummyZone, &randVal);
                            CVehicle* spawnedVeh = NULL;
                            if (modelId != -1) {
                                if (IsPlaneModel(modelId)) {
                                    void* mem = AllocateVehicleSlot(0x6C0);
                                    spawnedVeh = static_cast<CVehicle*>(static_cast<CBike*>(mem)->Construct(modelId, 1));
                                } else {
                                    void* mem = AllocateVehicleSlot(0x820);
                                    spawnedVeh = static_cast<CVehicle*>(static_cast<CAutomobile*>(mem)->Construct(modelId, 1, 1));
                                }
                            }
                            if (spawnedVeh != NULL) {
                                CVectorPad spawnPos = node.GetPos();
                                CVectorPad offset(0.0f, 0.0f, 4.0f);
                                CVectorPad finalPos = spawnPos + offset;
                                spawnedVeh->SetPosn(finalPos.x, finalPos.y, finalPos.z);
                                spawnedVeh->m_matrix.SetRotate(0.0f, 0.0f, 3.4906588f);
                                spawnedVeh->m_matrix.pos = finalPos;
                                spawnedVeh->m_nEntityStatus = 4;
                                spawnedVeh->m_nCreatedBy = 1;
                                CWorld_Add(spawnedVeh);
                                SetMyVehicle(spawnedVeh);
                                if (m_pMyVehicle != NULL) {
                                    m_pMyVehicle->AutoPilot.m_nCruiseSpeed = 0;
                                    SetPedObjectiveWithTarget(this, 0x12, m_pMyVehicle);
                                    m_nPedFlags0 |= 0x4000ULL;
                                }
                            }
                        }
                    }
                }
            }
            if (m_pMyVehicle != NULL) {
                break;
            }
        }
        // fall through
    case 8: {
        if (m_objective == 8 && IsPedInVehicle() && m_pMyVehicle != NULL) {
            SetPedObjectiveWithTarget(this, 0x10, m_pMyVehicle);
            break;
        }
        if (m_pedInObjective == NULL || m_pedInObjective->m_nPedState == 0x3A ||
            m_pedInObjective->m_nPedState == 0x39) {
            m_nPedFlags0 |= 0x8000000000ULL;
            ClearLookFlag();
        } else {
            s32 attackStatus;
            if (GetWeapon()->IsTypeMelee()) {
                attackStatus = KillCharOnFootMelee(this, &curPos, &GetPosition(), &diffToTarget);
            } else {
                attackStatus = KillCharOnFootArmed(this, &curPos, &GetPosition(), &diffToTarget);
            }
            if (attackStatus == 2) {
                SetMoveAnim(0);
                return;
            }
        }
        SetMoveAnim(0);
        return;
    }

    case 10:
    case 11:
        if (IsPedInVehicle()) {
            if (m_pMyVehicle != NULL) {
                if (m_nPedState != 0x37) {
                    break;
                }
                SetPedObjectiveWithTarget(this, 0x10, m_pMyVehicle);
                break;
            }
        }
        if (m_nPedState != 9) {
            CPedHostInfo* hostInfo = GetPedHostInfo();
            s32 idx = ((s32 (*)(CPedHostInfo*))hostInfo->m_vtable[2])(hostInfo);
            u64 flags = gModelInfo->m_groups[idx].m_nFlags;
            if (((flags >> 34) & 1) == 0) {
                if (m_objective == 11) {
                    SetFindPathAndFlee(m_pedInObjective, 0);
                } else {
                    SetFindPathAndFlee(m_pedInObjective, 6000);
                }
                m_nPedFlags0 |= 0x40000000ULL;
                ClearNextPathNode(this);
                if (m_pedStats == CPedStats_ms_apPedStats[0xA4 / 4]) {
                    m_nPedFlags |= 0x1000000000ULL;
                }
            }
        }
        break;

    case 12:
    case 13:
    case 14: {
        if (m_pedInObjective == NULL) {
            ::SetPedObjective(this, 0);
            break;
        }
        f32 dist = diffToTarget.Magnitude();
        f32 stopDist = IsPedInVehicle() ? 3.0f : 2.0f;
        if (m_objective == 14) {
            stopDist = 1.0f;
        }
        if (m_nPedStateTimer < m_snTimeInMilliseconds) {
            if (stopDist < dist) {
                SetSeekToEntity(stopDist, this, m_pedInObjective);
                if (dist < 5.0f) {
                    if (m_leader != NULL && m_leader->m_nMoveState != 1 &&
                        m_leader->m_nMoveState != 0) {
                        if (m_leader->IsPlayer()) {
                            if (dist < 3.0f || FindPlayerPed()->m_fMoveSpeed < 1.3f) {
                                SetMoveState(2);
                            } else {
                                SetMoveState(4);
                            }
                        } else {
                            SetMoveState(m_leader->m_nMoveState);
                        }
                    } else if (dist > 3.0f) {
                        SetMoveState(4);
                    } else {
                        SetMoveState(2);
                    }
                } else if (m_leader != NULL && m_leader->m_nMoveState == 5) {
                    SetMoveState(5);
                } else {
                    SetMoveState(4);
                }
            } else {
                m_nPedFlags0 |= 0x8000000000ULL | 0x10000000000ULL;
                if (m_nPedState != 0x10) {
                    CPedHostInfo* host = GetPedHostInfo();
                    if (host->m_pTarget == NULL) {
                        ::SetIdle(this);
                        if (m_pSeekTarget != NULL) {
                            m_pSeekTarget->CleanUpOldReference(&m_pSeekTarget);
                        }
                        m_pSeekTarget = m_pedInObjective;
                        if (m_pedInObjective != NULL) {
                            m_pedInObjective->RegisterReference(&m_pSeekTarget);
                        }
                        TurnBody(this);
                    }
                }
                if (dist <= 2.0f) {
                    SetMoveState(1);
                } else {
                    SetMoveState(m_pedInObjective->m_nMoveState);
                }
                if (m_objective == 14) {
                    CPedSay(this, 0x85);
                    CPedSay(m_pedInObjective, 0x7D);
                    m_leaveCarTimer = m_snTimeInMilliseconds + 3000;
                    m_pedInObjective->m_leaveCarTimer = m_snTimeInMilliseconds + 3000;
                    ::SetPedObjective(this, 0x2F);
                    ::SetPedObjective(m_pedInObjective, 0x2F);
                    f32 dx = GetPosition().x - m_pedInObjective->GetPosition().x;
                    f32 dy = GetPosition().y - m_pedInObjective->GetPosition().y;
                    m_nPathDir = static_cast<u8>(GetNodeHeadingFromVector(dx, dy));
                    m_pedInObjective->m_nPathDir = static_cast<u8>(GetNodeHeadingFromVector(-dx, -dy));
                }
            }
            if (m_objective == 13 && m_nMoveState >= 2) {
                SetMoveState(2);
            }
        }
        break;
    }

    case 15: {
        if (m_pedInObjective == NULL) {
            ::SetPedObjective(this, 0);
            break;
        }
        CVectorPad formPos;
        GetFormationPosition(1.0f, &formPos, this);
        CVectorPad formDiff = formPos - curPos;
        SetSeekToPos(1.0f, this, &formPos);
        if (formDiff.MagnitudeSqr() > 3.0f) {
            SetSeekToPos(1.0f, this, &formPos);
            SetMoveState(4);
        } else {
            SetSeekToPos(1.0f, this, &formPos);
            if (m_pedInObjective != NULL && m_pedInObjective->m_nMoveState != 1) {
                SetMoveState(m_pedInObjective->m_nMoveState);
            }
        }
        break;
    }

    case 41:
        if (!IsPedInVehicle()) {
            if (m_nPedState != 9 && m_carInObjective != NULL) {
                RestorePreviousObjective();
                SetFindPathAndFlee(m_carInObjective, 6000);
            }
            break;
        }
        // fall through
    case 16: {
        if (m_leaveCarTimer < m_snTimeInMilliseconds) {
            bool bLeave = false;
            bool bClear = false;
            if (FindPlayerPed() == this) {
                if (!IsPedInVehicle() || m_pMyVehicle == NULL) {
                    bClear = true;
                } else if (!CPad::GetPad(0)->GetAccelerate()) {
                    bLeave = true;
                } else if (m_pMyVehicle->m_pDriver == this) {
                    bClear = true;
                } else {
                    bLeave = !IsVehiclePassenger(m_pMyVehicle, this);
                    bClear = !bLeave;
                }
            } else if (!IsPedInVehicle()) {
                bClear = true;
            } else if (m_pMyVehicle == NULL) {
                bClear = true;
            } else if (m_nPedType != 6) {
                bLeave = true;
            } else if (m_pMyVehicle->m_vehType == 1) {
                bLeave = true;
            } else if (m_pMyVehicle->m_vecFrictionMoveSpeed.MagnitudeSqr2D() < 0.000025f) {
                bLeave = true;
            } else {
                bClear = true;
            }

            if (bLeave) {
                if (m_nPedState != 0x3F && m_nPedState != 0x3C && m_nPedState != 0x35) {
                    if (m_pMyVehicle->m_vehType == 1) {
                        SetExitBoat(this, m_pMyVehicle);
                    } else {
                        SetExitCar(this, m_pMyVehicle, 0);
                    }
                }
            } else if (bClear) {
                RestorePreviousObjective();
            }
        }
        if (IsPlayerOnAMission() != 0 && FindPlayerVehicle() != NULL &&
            IsVehiclePassenger(FindPlayerVehicle(), this) != 0 && m_leaveCarTimer != 0) {
            m_leaveCarTimer = 0;
        }
        break;
    }

    case 17:
        if (m_nPedState == 0x11) {
            break;
        }
        if (m_carInObjective == NULL) {
            if (IsPedInVehicle()) {
                if (m_pMyVehicle != m_carInObjective) {
                    SetExitCar(this, m_pMyVehicle, 0);
                }
            } else if (m_nPedState != 0x11) {
                m_nPedFlags0 |= 0x8000000000ULL | 0x10000000000ULL;
            }
            break;
        }
        if (!IsPedInVehicle()) {
            if (GetNumPassengers(m_carInObjective) >= m_carInObjective->m_nMaxPassengers) {
                RestorePreviousObjective();
                RestorePreviousState();
                if (IsPedInControl()) {
                    SetMyVehicle(NULL);
                }
                break;
            }
        }
        if (m_prevObjective == 0x20) {
            if (((static_cast<CAutomobile*>(m_carInObjective))->m_nAutomobileFlags & 0x80000000000ULL) == 0) {
                RestorePreviousObjective();
                ClearObjective();
                SetWanderPath(GetRandomNumber() & 7);
                m_nPedFlags0 &= ~0x4000ULL;
                break;
            }
        }
        if (m_objectiveTimer != 0 && m_snTimeInMilliseconds < m_objectiveTimer) {
            goto enter_car_as_driver;
        }
        if (m_nPedState == 0x3D) {
            m_objectiveTimer = 0;
            goto enter_car_as_driver;
        }
        if (m_nPedState == 0x3B) {
            m_objectiveTimer = 0;
            goto enter_car_as_driver;
        }
        {
            bool bFoundDoor = false;
            if ((m_nPedFlags & 0x1000000000000ULL) == 0 &&
                m_carInObjective->GetPassenger(0) == NULL &&
                (m_carInObjective->m_nGettingInDoorFlags & 4) == 0) {
                m_vehDoor = 8;
                bFoundDoor = true;
            } else if ((m_nPedFlags & 0x2000000000000ULL) == 0) {
                if (m_carInObjective->GetPassenger(1) == NULL &&
                    (m_carInObjective->m_nGettingInDoorFlags & 2) == 0) {
                    m_vehDoor = 0xB;
                    bFoundDoor = true;
                } else if (m_carInObjective->GetPassenger(2) == NULL &&
                           (m_carInObjective->m_nGettingInDoorFlags & 8) == 0) {
                    m_vehDoor = 9;
                    bFoundDoor = true;
                }
            }
            for (s32 seat = 2; seat < m_carInObjective->m_nMaxPassengers; seat++) {
                if (m_carInObjective->GetPassenger(seat) == NULL &&
                    (m_carInObjective->m_nGettingInDoorFlags & 4) == 0) {
                    m_vehDoor = 8;
                    bFoundDoor = true;
                }
            }
            if (bFoundDoor) {
                CVectorPad doorPos;
                GetPositionToOpenCarDoor(&doorPos, m_carInObjective, m_vehDoor, this);
                SetPosn(doorPos.x, doorPos.y, doorPos.z);
                SetEnterCar(this, m_carInObjective, m_vehDoor, 0);
            }
        }
        m_objectiveTimer = 0;
        // fall through
    case 18:
    enter_car_as_driver:
        if (m_carInObjective == NULL || IsPedInVehicle()) {
            if (IsPedInVehicle()) {
                if (m_pMyVehicle != m_carInObjective) {
                    SetExitCar(this, m_pMyVehicle, 0);
                }
            } else if (m_nPedState != 0x11) {
                m_nPedFlags0 |= 0x8000000000ULL | 0x10000000000ULL;
            }
            break;
        }
        if (m_carInObjective->m_nFlags1_3 == 7) {
            break;
        }
        if (m_snTimeInMilliseconds < m_leaveCarTimer) {
            SetMoveState(1);
            break;
        }
        if (!IsPedInControl()) {
            break;
        }
        if (m_nPedState == 0x11 || m_nPedState == 0x10 || m_nPedState == 0x16) {
            break;
        }
        if (m_prevObjective == 9) {
            if (diffToTarget.MagnitudeSqr() < 20.0f) {
                RestorePreviousObjective();
                RestorePreviousState();
                return;
            }
            if (m_objective == 0x12 && m_carInObjective->m_pDriver != NULL &&
                !IsPedPlayer() &&
                m_carInObjective->m_pDriver->m_objective == m_prevObjective &&
                m_carInObjective->m_pDriver->m_objective == 1) {
                // handled below
            } else if (m_objective == 0x12 && m_carInObjective->m_pDriver != NULL &&
                       !IsPedPlayer() &&
                       m_carInObjective->m_pDriver->m_objective == m_prevObjective) {
                SetPedObjectiveWithTarget(this, 0x11, m_carInObjective);
                m_carInObjective->m_nFlags260 &= ~0x1000000000000000ULL;
            }
        } else if (m_carInObjective != NULL && m_carInObjective->m_pDriver != NULL &&
                   m_objective != 0x11) {
            CPed* drv = m_carInObjective->m_pDriver;
            if (drv->m_nPedType == m_nPedType &&
                (CharCreatedBy != 2 || drv->CharCreatedBy != 1)) {
                SetPedObjectiveWithTarget(this, 0x11, m_carInObjective);
                m_carInObjective->m_nFlags260 &= ~0x1000000000000000ULL;
            }
        }
        if (m_carInObjective->IsUpsideDown() && m_carInObjective->m_vehType != 6) {
            RestorePreviousObjective();
            RestorePreviousState();
            return;
        }
        if (m_carInObjective->m_vehType == 1) {
            if (m_nPedState != 0x19 && m_nPedState != 0x18) {
                SetSeekBoatPosition(this);
            }
        } else if (m_nPedState != 0x18) {
            SetSeekCar(m_carInObjective, 0);
        }
        if (m_nMoveState == 1 && (m_nPedFlags0 & 0x10000ULL) == 0) {
            SetMoveState(4);
        }
        if (m_carInObjective != NULL && m_carInObjective->m_fHealth > 0.0f) {
            CVectorPad d = m_carInObjective->GetPosition() - GetPosition();
            if (IsPedInVehicle()) {
                break;
            }
            if (static_cast<f32>(D_004883AC) * 50.0f < d.MagnitudeSqr()) {
                if (m_carInObjective->m_pDriver == NULL &&
                    !m_carInObjective->GetIsOnScreen() && !GetIsOnScreen()) {
                    WarpPedToNearEntityOffScreen(m_carInObjective);
                }
                if (CharCreatedBy != 2 || m_prevObjective == 9 ||
                    (IsPedPlayer() && CPad::GetPad(0)->DisablePlayerControls == 0)) {
                    RestorePreviousObjective();
                    RestorePreviousState();
                    if (IsPedInControl()) {
                        SetMyVehicle(NULL);
                    }
                    break;
                }
                ::SetIdle(this);
                SetMoveState(1);
                break;
            }
        } else {
            if (IsPedInVehicle()) {
                break;
            }
        }
        RestorePreviousObjective();
        RestorePreviousState();
        if (IsPedInControl()) {
            SetMyVehicle(NULL);
        }
        break;

    case 21:
        if (m_pPointGunAt != NULL && m_nPedState != 0x10) {
            SetAttack(this, m_pPointGunAt);
        }
        break;

    case 22: {
        if (m_carInObjective == NULL) {
            ClearLookFlag();
            m_nPedFlags0 |= 0x8000000000ULL;
            break;
        }
        if (GetPedHostInfo()->m_pTarget != NULL) {
            break;
        }
        f32 dist = diffToTarget.Magnitude();
        CWeaponInfo* weapInfo = GetWeaponInfoForType(GetWeapon()->m_eWeaponType);
        f32 range = weapInfo->m_fRange;
        if (m_carInObjective != NULL) {
            m_pSeekTarget = m_carInObjective;
            m_carInObjective->RegisterReference(&m_pSeekTarget);
        } else {
            m_pSeekTarget = NULL;
        }
        SetLookTarget(this, m_carInObjective);
        TurnBody(this);
        if (range <= dist) {
            m_nPedFlags0 &= ~0x20000000000ULL;
        }
        if (weapInfo->m_eWeaponFire == 0 || m_carInObjective->m_fHealth <= 0.0f ||
            m_carInObjective->m_fHealth <= 250.0f) {
            ClearLookFlag();
            m_nPedFlags0 |= 0x8000000000ULL | 0x10000000000ULL;
            m_nPedFlags0 &= ~0x20000000000ULL;
            break;
        }
        if (m_attackTimer < m_snTimeInMilliseconds) {
            if (dist < range) {
                CVectorPad rayStart;
                rayStart.x = m_matrix.right.x * 0.5f + m_matrix.up.x * 0.0f + m_matrix.at.x * 0.6f + m_matrix.pos.x;
                rayStart.y = m_matrix.right.y * 0.5f + m_matrix.up.y * 0.0f + m_matrix.at.y * 0.6f + m_matrix.pos.y;
                rayStart.z = m_matrix.right.z * 0.5f + m_matrix.up.z * 0.0f + m_matrix.at.z * 0.6f + m_matrix.pos.z;
                CVectorPad carPos = m_carInObjective->GetPosition();
                CVectorPad rayDir = carPos - rayStart;
                f32 len = rayDir.Magnitude();
                f32 scale = 1.5f / len;
                CVectorPad raySegStart = rayStart + rayDir * scale;
                CColPoint colPoint;
                CEntity* hitEntity = NULL;
                CWorld_bIncludeDeadPeds = 1;
                ProcessLineOfSight(&raySegStart, &carPos, &colPoint, &hitEntity, 1, 1, 1, 1, 0, 1, 0, 0, 0);
                CWorld_bIncludeDeadPeds = 0;
                if (hitEntity != m_carInObjective) {
                    ::SetLookFlag(this, m_carInObjective, 0, 0, 0);
                    TurnBody(this);
                    break;
                }
                if (m_nPedState != 0x11) {
                    SetMoveState(1);
                    SetMoveAnim(0);
                    m_nPedFlags0 |= 0x20000000000ULL;
                    SetAttack(this, m_carInObjective);
                    SetWeaponLockOnTarget(m_carInObjective);
                    s32 d = static_cast<s32>(GetRandomNumberInRange(static_cast<u64>(GetRandomNumber()), 1500));
                    SetShootTimer(d + 500);
                }
                if (range > 10.0f && (m_nPedFlags0 & 0x20000000000ULL) == 0) {
                    s32 d = static_cast<s32>(GetRandomNumberInRange(static_cast<u64>(GetRandomNumber()), 3000));
                    SetAttackTimer(d + 2000);
                } else {
                    s32 d = static_cast<s32>(GetRandomNumberInRange(static_cast<u64>(GetRandomNumber()), 250));
                    SetAttackTimer(d + 50);
                }
                break;
            }
        }
        if (m_nPedState == 0x10 || (m_nPedFlags0 & 0x20000000000ULL) != 0) {
            break;
        }
        if (dist > 5.0f) {
            SetSeekToEntity(dist * 0.25f, this, m_carInObjective);
            SetMoveState(4);
        } else if (dist < AbsF(diffToTarget.x) || dist < AbsF(diffToTarget.y) ||
                   (diffToTarget.z > -1.0f && diffToTarget.z < 0.3f)) {
            SetSeekToEntity(3.0f, this, m_carInObjective);
            SetMoveState(4);
        } else {
            ::SetIdle(this);
        }
        break;
    }

    case 23:
        if (IsPedInVehicle() == 1 && m_pMyVehicle != NULL) {
            GetCarToGoToCoors(m_pMyVehicle, &m_nextRoutePointPos);
            RegisterVehicleOfInterest(m_pMyVehicle);
            if (diffToTarget.MagnitudeSqr() < 400.0f) {
                m_pMyVehicle->AutoPilot.m_nCruiseSpeed = 0;
                ForceStoredObjective(0x17);
                SetPedObjectiveWithTarget(this, 0x10, m_pMyVehicle);
            }
            break;
        }
        if (diffToTarget.MagnitudeSqr() > 50.0f) {
            if (m_pMyVehicle != NULL) {
                m_pMyVehicle->AutoPilot.m_nCruiseSpeed = 0;
                break;
            }
            CVectorPad myPos = GetPosition();
            CEntity* objects[6];
            s16 numObjects = 0;
            f32 bestDist = 3600.0f;
            CVehicle* bestVeh = NULL;
            CWorld_FindObjectsInRange(25.0f, &myPos, 1, &numObjects, 6, objects, 0, 1, 0, 0, 0, 0);
            for (s32 i = 0; i < numObjects; i++) {
                CVehicle* v = static_cast<CVehicle*>(objects[i]);
                f32 d = (v->GetPosition() - myPos).MagnitudeSqr();
                if (d < bestDist &&
                    (m_pedInObjective == NULL || m_pedInObjective->m_pMyVehicle != v)) {
                    bestVeh = v;
                    bestDist = d;
                }
            }
            SetMyVehicle(bestVeh);
            if (m_pMyVehicle != NULL) {
                m_pMyVehicle->AutoPilot.m_nCruiseSpeed = 0;
                SetPedObjectiveWithTarget(this, 0x12, m_pMyVehicle);
            }
            break;
        }
        // fall through
    case 39:
    case 40:
    case 43:
    case 44:
    case 45:
    case 53: {
        if (m_objective != 23) {
            if (m_objectiveTimer < m_snTimeInMilliseconds) {
                if (m_attractor == NULL) {
                    m_objectiveTimer = 0;
                    return;
                }
                DeRegisterPed(GetPedAttractorManager(), this, m_attractor, 0);
                return;
            }
            if ((m_nPedFlags0 & 0x40000000ULL) != 0) {
                ResetPathNodes();
            }
            diffToTarget = m_nextRoutePointPos - GetPosition();
            if (m_objective == 0x2D) {
                if (m_nMoveState == 4 && diffToTarget.MagnitudeSqr() < 4.0f) {
                    SetMoveState(2);
                    m_nPedFlags0 &= ~0x4000ULL;
                }
                if (Rain < 0.2f && m_attractor != NULL) {
                    DeRegisterPed(GetPedAttractorManager(), this, m_attractor, 0);
                    return;
                }
            } else if (m_objective == 0x35) {
                if (m_nMoveState == 4 && diffToTarget.MagnitudeSqr() < 16.0f) {
                    SetMoveState(2);
                    m_nPedFlags0 &= ~0x4000ULL;
                }
                CVehicle* van = GetIceCreamVanForEffect(GetPedAttractorManager(), m_attractor->m_pEffect);
                if (van != NULL) {
                    if (ms_fTimeStep * 0.05f < van->m_fDistanceTravelled ||
                        van->m_pDriver == NULL ||
                        !van->m_pDriver->IsPlayer() ||
                        (van->m_pDriver != NULL &&
                         (van->m_pDriver->m_nPedState == 0x41 ||
                          van->m_pDriver->m_nPedState == 0x3A)) ||
                        (van->m_nFlags268 & 0x200000ULL) == 0 ||
                        van->m_nEntityStatus == 5) {
                        DeRegisterPed(GetPedAttractorManager(), this, m_attractor, 0);
                        return;
                    }
                }
            }
        }

        if (diffToTarget.MagnitudeSqr() <= m_distanceToCountSeekDone * m_distanceToCountSeekDone) {
            if ((m_nPedFlags & 0x4000ULL) == 0) {
                f32 diffHeading = m_fRotationCur - m_attractorHeading;
                f32 s = GameSin(diffHeading);
                if (s > 0.0f) {
                    f32 c = GameCos(diffHeading);
                    if (c > 0.0f) {
                        f32 v = s < -1.0f ? -1.0f : (s > 1.0f ? 1.0f : s);
                        m_attractorHeading = m_fRotationCur - Asin(v);
                    } else {
                        f32 v = c < -1.0f ? -1.0f : (c > 1.0f ? 1.0f : c);
                        m_attractorHeading = m_fRotationCur - Acos(v);
                    }
                } else if (s <= 0.0f) {
                    f32 c = GameCos(diffHeading);
                    if (c > 0.0f) {
                        f32 v = s < -1.0f ? -1.0f : (s > 1.0f ? 1.0f : s);
                        m_attractorHeading = m_fRotationCur - Asin(v);
                    } else {
                        f32 v = c < -1.0f ? -1.0f : (c > 1.0f ? 1.0f : c);
                        m_attractorHeading = m_fRotationCur + Acos(v);
                    }
                }
                m_nPedFlags = (m_nPedFlags | 0x4000ULL) & ~0x8000ULL;
                m_fRotationDest = m_attractorHeading;
                m_headingRate = 3.5f;
            }
            f32 angleDiff = m_fRotationCur - m_attractorHeading;
            if (AbsF(angleDiff) < m_acceptableHeadingOffset ||
                AbsF(angleDiff + 6.2831855f) < m_acceptableHeadingOffset ||
                AbsF(angleDiff - 6.2831855f) < m_acceptableHeadingOffset) {
                m_fRotationDest = m_fRotationCur;
                m_nPedFlags &= ~0x4000ULL;
                m_nPedFlags0 |= 0x8000000000ULL | 0x10000000000ULL;
                RestoreHeadingRate();
                BroadcastArrival(GetPedAttractorManager(), this, m_attractor);
                if (IsAtHeadOfQueue(GetPedAttractorManager(), this, m_attractor)) {
                    switch (m_objective) {
                    case 0x27:
                        ClearObjective();
                        SetWaitState((m_nPedFlags & 0x8000ULL) ? 0x16 : 0x15, NULL, 0, 0);
                        return;
                    case 0x28:
                        ClearObjective();
                        SetWaitState(0x19, NULL, 0, 0);
                        return;
                    case 0x2B:
                        ClearObjective();
                        ::SetPedObjective(this, 0x34);
                        return;
                    case 0x2C: {
                        ClearObjective();
                        m_prevObjective = 0;
                        ::SetPedObjective(this, 1);
                        f32 waitT = m_attractor->GetHeadOfQueueWaitTime();
                        m_objectiveTimer = FloatToInt(static_cast<f32>(m_snTimeInMilliseconds) + waitT);
                        return;
                    }
                    case 0x2D:
                        m_prevObjective = 0;
                        ::SetPedObjective(this, 0x30);
                        return;
                    case 0x35:
                        m_prevObjective = 0;
                        ::SetPedObjective(this, 0x36);
                        return;
                    }
                } else {
                    m_prevObjective = 0;
                    ::SetPedObjective(this, 1);
                    m_objectiveTimer = 0;
                    return;
                }
            }
            SetMoveState(1);
            return;
        }
        if (m_nPedStateTimer < m_snTimeInMilliseconds || m_nPedState != 6) {
            SetSeekPosition(this, &m_nextRoutePointPos);
            CVectorPad tmpPos;
            GetSeekPosition(&tmpPos, this);
            SetSeekToPos(m_distanceToCountSeekDone, this, &tmpPos);
        }
        return;
    }

    case 24:
    case 25:
    case 49: {
        if (IsPedInVehicle() == 1 && m_pMyVehicle != NULL) {
            SetPedObjectiveWithTarget(this, 0x10, m_pMyVehicle);
            break;
        }
        CVectorPad areaDiff = m_nextRoutePointPos - GetPosition();
        if (m_distanceToCountSeekDone * m_distanceToCountSeekDone < areaDiff.MagnitudeSqr()) {
            if (m_nPedStateTimer >= m_snTimeInMilliseconds && m_nPedState == 6) {
                break;
            }
            if ((m_nPedFlags0 & 0x40000000ULL) != 0) {
                CVectorPad tmpNode(0.0f, 0.0f, 0.0f);
                SetSeekPosition(this, &m_nextRoutePointPos);
                if (!HasNextPathNode(this)) {
                    CVectorPad seekPos;
                    GetSeekPosition(&seekPos, this);
                    s32 found = FindBestCoordsFromNodes(this, &seekPos, &tmpNode);
                    if (HasNextPathNode(this)) {
                        if (!found) {
                            GetWanderingPathNodePos(&seekPos, this);
                            tmpNode = seekPos;
                        }
                        if ((tmpNode - GetPosition()).MagnitudeSqr2D() < m_distanceToCountSeekDone) {
                            ClearNextPathNode(this);
                            m_nPedFlags0 &= ~0x40000000ULL;
                        }
                    }
                }
            }
            if (HasNextPathNode(this)) {
                UpdateSeekPositionFromPathNode(0.0f, this);
            }
            CVectorPad seekPos;
            GetSeekPosition(&seekPos, this);
            SetSeekToPos(m_distanceToCountSeekDone, this, &seekPos);
        } else {
            m_nPedFlags0 |= 0x8000000000ULL | 0x10000000000ULL;
            SetMoveState(1);
        }
        break;
    }

    case 28:
        if (m_pedInObjective != NULL) {
            ::SetLookFlag(this, m_pedInObjective, 1, 0, 0);
            if (m_pedInObjective != NULL) {
                m_pSeekTarget = m_pedInObjective;
                m_pedInObjective->RegisterReference(&m_pSeekTarget);
            } else {
                m_pSeekTarget = NULL;
            }
            TurnBody(this);
            m_lookTimer = m_attackTimer;
            f32 dist = diffToTarget.Magnitude();
            if (dist < 20.0f) {
                if (m_attackTimer < m_snTimeInMilliseconds) {
                    if (m_nPedState == 7 || dist < 2.0f) {
                        SetAttack(this, m_pedInObjective);
                        s32 d = static_cast<s32>(GetRandomNumberInRange(static_cast<u64>(GetRandomNumber()), 1000));
                        SetShootTimer(d + 500);
                    } else {
                        SetSeekToEntity(1.0f, this, m_pedInObjective);
                    }
                    SetAttackTimer(1000);
                }
            } else {
                RestorePreviousObjective();
            }
        } else {
            RestorePreviousObjective();
        }
        break;

    case 30:
        if (!HaveReachedNextPointOnRoute(1.0f, this)) {
            SetSeekToPos(0.8f, this, &m_nextRoutePointPos);
        } else if (GetNextPointOnRoute(this) == -1) {
            m_nPedFlags0 |= 0x8000000000ULL | 0x10000000000ULL;
        } else {
            CScriptPathVec pt = GetPointPosition(static_cast<s16>(GetNextPointOnRoute(this)));
            m_nextRoutePointPos.x = pt.x;
            m_nextRoutePointPos.y = pt.y;
            m_nextRoutePointPos.z = pt.z;
            m_nextRoutePointPos.pad = pt.pad;
        }
        break;

    case 31:
        if (m_carInObjective == NULL) {
            RestorePreviousObjective();
            RestorePreviousState();
            if (IsPedInControl()) {
                SetMyVehicle(NULL);
            }
        } else if (m_snTimeInMilliseconds < m_objectiveTimer) {
            if (m_nPedState != 0x1C && m_nPedState != 9 && m_nPedState != 0x14) {
                SetSeekCar(m_carInObjective, 0);
            }
        } else if (!IsPedInVehicle()) {
            ::SetPedObjective(this, 0);
            SetWanderPath(GetRandomNumber() & 7);
            m_objectiveTimer = m_snTimeInMilliseconds + 10000;
            if (IsPedInControl()) {
                SetMyVehicle(NULL);
            }
        }
        break;

    case 32:
        if (!GetAnimAssociation(m_pRwObject, 15)) {
            if (m_nWaitTimer < m_snTimeInMilliseconds) {
                CPedSay(this, 0x88);
                BlendAnimation(4.0f, m_pRwObject, 0, 15);
                m_nWaitTimer = m_snTimeInMilliseconds + 2000;
            }
        }
        break;

    case 33:
        if (m_carInObjective != NULL) {
            SetPedObjectiveWithTarget(this, 0x11, m_carInObjective);
        } else {
            CVectorPad myPos = GetPosition();
            CEntity* objects[6];
            s16 numObjects = 0;
            CWorld_FindObjectsInRange(10.0f, &myPos, 1, &numObjects, 6, objects, 0, 1, 0, 0, 0, 0);
            f32 bestDist = 15.0f;
            CVehicle* bestTrain = NULL;
            for (s32 i = 0; i < numObjects; i++) {
                CVehicle* train = static_cast<CVehicle*>(objects[i]);
                if (train->m_vehType == 3) {
                    f32 distSqr = (train->GetPosition() - myPos).MagnitudeSqr();
                    if (distSqr < bestDist && train != m_pedInObjective->m_pMyVehicle) {
                        bestDist = distSqr;
                        bestTrain = train;
                    }
                }
            }
            if (bestTrain != NULL) {
                SetCarInObjective(bestTrain);
            }
        }
        break;

    case 34:
        if (m_carInObjective != NULL && m_nPedState != 0x1D && m_nPedState != 9 &&
            m_nPedState != 0x14) {
            SetSeekCar(m_carInObjective, 0);
        }
        break;

    case 35:
    case 36:
        if (IsPedInVehicle()) {
            m_nPedFlags0 |= 0x10000000000ULL;
            RestorePreviousObjective();
            break;
        }
        if (m_carJackTimer < m_snTimeInMilliseconds) {
            f32 bestDist = static_cast<f32>(D_004883AC) * 50.0f;
            CVectorPad myPos = GetPosition();
            CEntity* objects[6];
            s16 numObjects = 0;
            CWorld_FindObjectsInRange(bestDist, &myPos, 1, &numObjects, 6, objects, 0, 1, 0, 0, 0, 0);
            CVehicle* bestCar = NULL;
            for (s32 i = 0; i < numObjects; i++) {
                CVehicle* car = static_cast<CVehicle*>(objects[i]);
                if (m_objective == 0x24 || car->m_nVehicleCreatedBy != 2) {
                    if (car->m_vecFrictionMoveSpeed.MagnitudeSqr() <= 0.1f &&
                        CanPedOpenLocks(car, this)) {
                        f32 distSqr = (myPos - car->GetPosition()).MagnitudeSqr();
                        if (distSqr < bestDist) {
                            bestDist = distSqr;
                            bestCar = car;
                        }
                    }
                }
            }
            if (bestCar == NULL) {
                RestorePreviousObjective();
                RestorePreviousState();
            } else {
                SetPedObjectiveWithTarget(this, 0x12, bestCar);
                m_carJackTimer = m_snTimeInMilliseconds + 5000;
            }
        }
        break;

    case 37: {
        if (m_pedInObjective == NULL || IsPedPlayer() ||
            m_pedInObjective->IsInVehicle() || m_pedInObjective->m_fHealth <= 0.0f ||
            m_pedInObjective->m_nMoveState >= 3) {
            ClearObjective();
            return;
        }
        if (m_pedInObjective->m_objective == 8 && m_pedInObjective->m_pedInObjective == this) {
            SetPedObjectiveWithTarget(this, 10, m_pedInObjective);
            SetMoveState(5);
            return;
        }
        if (m_pedInObjective->m_nPedState == 9 && GetFleeFrom(this) == this) {
            ClearObjective();
            SetFindPathAndFlee(m_pedInObjective, 15000);
            m_nPedFlags0 |= 0x40000000ULL;
            ClearNextPathNode(this);
            SetMoveState(2);
            return;
        }
        if (m_pedInObjective->m_objective == 10 && m_pedInObjective->m_pedInObjective == this) {
            ClearObjective();
            SetFindPathAndFlee(m_pedInObjective, 15000);
            m_nPedFlags0 |= 0x40000000ULL;
            ClearNextPathNode(this);
            SetMoveState(2);
            return;
        }
        CVectorPad d = m_pedInObjective->GetPosition() - GetPosition();
        f32 distSqr = d.MagnitudeSqr();
        if (100.0f < distSqr) {
            ClearObjective();
            SetWanderPath(GetRandomNumber() & 7);
            break;
        }
        if (1.96f < distSqr) {
            SetSeekToEntity(1.0f, this, m_pedInObjective);
            CAnimBlendAssociation* walkAnim = GetAnimAssociation(m_pRwObject, 2);
            if (walkAnim != NULL) {
                walkAnim->m_fSpeed = 1.3f;
            }
            break;
        }
        CAnimBlendAssociation* anim = GetAnimAssociation(m_pRwObject, 0x9E);
        CVectorPad targetDiff(
            GetPosition().x - m_pedInObjective->GetPosition().x,
            GetPosition().y - m_pedInObjective->GetPosition().y,
            0.0f);
        m_fRotationDest = CVectorAtan2(targetDiff.x, targetDiff.y);
        if (anim == NULL) {
            if (!::IsPedShootable(m_pedInObjective)) {
                s32 wtype = GetWeapon()->m_eWeaponType;
                if (wtype != 0 && wtype != 6) {
                    ::SetCurrentWeapon(this, 0);
                }
                CAnimBlendAssociation* newAnim =
                    BlendAnimation(8.0f, m_pRwObject, 0, 0x9E);
                newAnim->m_nFlags |= 0xC;
            }
            break;
        }
        if ((anim->m_nFlags & 1) == 0 || anim->GetProgress() <= 0.8f) {
            CAnimBlendAssociation* robAnim =
                BlendAnimation(8.0f, m_pRwObject, 7, 0xD6);
            robAnim->m_nFlags |= 0xC;
            ReactToAttack(m_pedInObjective, this);
            CPedSay(m_pedInObjective, 0x7B);
            CPedSay(this, 0x79);
            m_nPedFlags |= 0x40ULL;
            ClearObjective();
            if (m_pedInObjective->m_objective == 8 && m_pedInObjective->m_pedInObjective == this) {
                SetPedObjectiveWithTarget(this, 10, m_pedInObjective);
                SetMoveState(5);
            } else {
                SetFindPathAndFlee(m_pedInObjective, 15000);
                m_nPedFlags0 |= 0x40000000ULL;
                ClearNextPathNode(this);
                SetMoveState(2);
            }
            SetLastPedState(this, 5);
        }
        break;
    }

    case 38:
        if (m_leaveCarTimer < m_snTimeInMilliseconds && IsPedInVehicle() && m_pMyVehicle != NULL) {
            if (m_nPedState != 0x3F && m_nPedState != 0x3C && m_nPedState != 0x35) {
                if (m_pMyVehicle->m_vehType == 1) {
                    SetExitBoat(this, m_pMyVehicle);
                } else if ((m_pMyVehicle->m_nFlags260 & 0x2000000000000ULL) != 0) {
                    SetExitCar(this, m_pMyVehicle, 0);
                } else {
                    s32 door = 0xA;
                    if (m_pMyVehicle->m_pDriver != this) {
                        if (m_pMyVehicle->GetPassenger(0) == this) {
                            door = 8;
                        } else if (m_pMyVehicle->GetPassenger(1) == this) {
                            door = 0xB;
                        } else if (m_pMyVehicle->GetPassenger(2) == this) {
                            door = 9;
                        }
                    }
                    SetBeingDraggedFromCar(this, m_pMyVehicle, door, 0);
                }
            }
        }
        break;

    case 46:
        if (m_pedInObjective == NULL) {
            ClearObjective();
            break;
        }
        if ((m_nPedFlags0 & 0x40000000000000ULL) == 0) {
            SetPointGunAt(this, m_pedInObjective, 0);
        }
        if (m_nMoveState == 1 && IsPedInControl()) {
            ::SetLookFlag(this, m_pedInObjective, 0, 0, 0);
            TurnBody(this);
        }
        break;

    case 47:
        if (m_leaveCarTimer < m_snTimeInMilliseconds && !IsPedInVehicle()) {
            m_leaveCarTimer = 0;
            m_objective = 0;
            SetWanderPath(static_cast<s8>(m_nPathDir));
        }
        break;

    case 48:
        ::SetIdle(this);
        if (m_attractor != NULL && Rain < 0.2f) {
            DeRegisterPed(GetPedAttractorManager(), this, m_attractor, 0);
        }
        break;

    case 50: {
        ::SetPedStats(this, 0x12);
        if (IsPedInVehicle()) {
            if (m_pedInObjective != NULL &&
                m_pedInObjective->m_pCurrentPhysSurface == m_pMyVehicle) {
                SetPedObjectiveWithTarget(this, 0x10, m_pMyVehicle);
                break;
            }
            m_nPedFlags0 |= 0x8000000000ULL;
            ClearObjective();
            SwitchVehicleToRealPhysics(m_pMyVehicle);
            m_pMyVehicle->AutoPilot.m_nDrivingStyle = 2;
            m_pMyVehicle->AutoPilot.m_nCarMission = 0x30;
            tHandlingData* hd = static_cast<tHandlingData*>(m_pMyVehicle->m_pHandlingData);
            m_pMyVehicle->AutoPilot.m_nCruiseSpeed =
                static_cast<u8>(static_cast<s32>(hd->m_fMaxCruiseVelocity * 60.0f));
            m_pMyVehicle->m_nEntityStatus = 3;
            break;
        }
        if (m_pedInObjective == NULL || m_pedInObjective->m_nPedState == 0x39 ||
            m_pedInObjective->m_nPedState == 0x3A ||
            (m_pCurrentPhysSurface != NULL &&
             m_pedInObjective->m_pCurrentPhysSurface != NULL &&
             m_pedInObjective->m_pCurrentPhysSurface != m_pCurrentPhysSurface &&
             !IsPedInVehicle())) {
            ClearLookFlag();
            SetMoveAnim(0);
            if (m_pCurrentPhysSurface != NULL &&
                (m_pCurrentPhysSurface->m_nFlags & 0xE) == 4) {
                SetPedObjectiveWithTarget(this, 0x12, m_pCurrentPhysSurface);
            }
            break;
        }
        CVehicle* surfVeh = NULL;
        if (m_pCurrentPhysSurface != NULL && m_pCurrentPhysSurface->IsVehicle()) {
            CVehicle* v = static_cast<CVehicle*>(m_pCurrentPhysSurface);
            if (v->m_vehType == 1 || v->m_vehType == 2) {
                surfVeh = v;
            }
        }
        if (m_nPedType == 6) {
            if (surfVeh == NULL) {
                if ((m_nPhysicalFlags >> 40) & 1) {
                    SetPedDrowning(this);
                }
            } else if (m_pedInObjective != NULL && m_pedInObjective->m_nPedState == 0x37 &&
                       m_pedInObjective->m_pMyVehicle == surfVeh) {
                if (m_pedInObjective->IsPlayer()) {
                    SetCopArrestPlayer(this, m_pedInObjective, surfVeh);
                } else {
                    SetPedObjectiveWithTarget(this, 0x12, surfVeh);
                }
            } else if (m_pedInObjective != NULL) {
                SetPedObjectiveWithTarget(this, 9, m_pedInObjective);
            } else {
                ClearObjective();
            }
        } else if (surfVeh != NULL) {
            CVectorPad offset = surfVeh->m_matrix.up * 10.0f;
            CVectorPad dest = surfVeh->GetPosition() - offset;
            SetPedObjectiveAtPos(this, 0x19, dest);
        } else if (m_pedInObjective != NULL) {
            SetPedObjectiveWithTarget(this, 0xB, m_pedInObjective);
        }
        SetMoveAnim(0);
        break;
    }

    case 51:
        if (m_pedInObjective == NULL || m_objectiveTimer < m_snTimeInMilliseconds) {
            m_nPedFlags0 |= 0x10000000000ULL;
        }
        break;

    case 52: {
        ::SetIdle(this);
        if (m_attractor == NULL) {
            break;
        }
        CVectorPad myPos = GetPosition();
        s32 x1 = static_cast<s32>((myPos.x - 10.0f) * 0.0125f + 30.0f);
        s32 x2 = static_cast<s32>((myPos.x + 10.0f) * 0.0125f + 30.0f);
        s32 y1 = static_cast<s32>((myPos.y - 10.0f) * 0.0125f + 25.0f);
        s32 y2 = static_cast<s32>((myPos.y + 10.0f) * 0.0125f + 25.0f);
        if (x1 < 0) x1 = 0; if (x1 > 49) x1 = 49;
        if (x2 < 0) x2 = 0; if (x2 > 49) x2 = 49;
        if (y1 < 0) y1 = 0; if (y1 > 49) y1 = 49;
        if (y2 < 0) y2 = 0; if (y2 > 49) y2 = 49;
        f32 bestDist = 100.0f;
        CVehicle* bestBus = NULL;
        for (s32 iy = y1; iy <= y2; iy++) {
            for (s32 ix = x1; ix <= x2; ix++) {
                CSector* sec = CWorld_GetSector(ix, iy);
                CPtrNodeDoubleLink* node = sec->m_vehicles.m_pNode;
                while (node != NULL) {
                    CVehicle* veh = static_cast<CVehicle*>(node->pItem);
                    node = node->pPrev;
                    if (veh->m_nFlags1_3 == 2 &&
                        (veh->m_nFlags260 & 0x2000000000000ULL) != 0 &&
                        veh->m_vecFrictionMoveSpeed.MagnitudeSqr() < 0.000025f) {
                        f32 distSqr = (myPos - veh->GetPosition()).MagnitudeSqr();
                        if (distSqr < bestDist) {
                            bestDist = distSqr;
                            bestBus = veh;
                        }
                    }
                }
            }
        }
        if (bestBus == NULL) {
            break;
        }
        if (GetNumPassengers(bestBus) < bestBus->m_nMaxPassengers - 1) {
            DeRegisterPed(GetPedAttractorManager(), this, m_attractor, 0);
            SetPedObjectiveWithTarget(this, 0x11, bestBus);
            m_nPedFlags0 |= 0x4000000000000ULL;
            m_nPedFlags |= 0x4000000000ULL;
            CPed* player = FindPlayerPed();
            if (IsVehiclePassenger(bestBus, player) || IsVehicleDriver(bestBus, player)) {
                m_nPedFlags |= 0x100000000000ULL;
            }
        } else {
            ::SetPedObjective(this, 1);
        }
        break;
    }

    case 54: {
        ::SetIdle(this);
        CVehicle* van0 = GetIceCreamVanForEffect(GetPedAttractorManager(), m_attractor->m_pEffect);
        if (m_attractor == NULL) {
            break;
        }
        if (m_nWaitState != 0x13 && van0 != NULL && van0->m_pDriver != NULL &&
            van0->m_pDriver->IsPlayer()) {
            s32 waitTime = 5000;
            SetWaitState(0x13, &waitTime, 0, 0);
            break;
        }
        if (m_attractor == NULL) {
            break;
        }
        CVehicle* van = GetIceCreamVanForEffect(GetPedAttractorManager(), m_attractor->m_pEffect);
        if (van == NULL) {
            break;
        }
        if (ms_fTimeStep * 0.05f < van->m_fDistanceTravelled ||
            van->m_pDriver == NULL ||
            !van->m_pDriver->IsPlayer() ||
            (van->m_pDriver != NULL &&
             (van->m_pDriver->m_nPedState == 0x41 ||
              van->m_pDriver->m_nPedState == 0x3A)) ||
            (van->m_nFlags268 & 0x200000ULL) == 0 ||
            van->m_nEntityStatus == 5) {
            DeRegisterPed(GetPedAttractorManager(), this, m_attractor, 0);
        }
        break;
    }

    default:
        break;
    }

    bool bObjectiveDone = (m_nPedFlags0 & 0x8000000000ULL) != 0;
    bool bTimedOut = false;
    if (!bObjectiveDone) {
        if (m_objectiveTimer == 0 || m_objectiveTimer >= m_snTimeInMilliseconds) {
            return;
        }
        bObjectiveDone = true;
        if (CharCreatedBy == 1 && !IsPedInVehicle()) {
            bTimedOut = true;
        }
    }

    if (bTimedOut && m_objective == 8 && m_nPedState == 0x11) {
        CPedHostInfo* host = GetPedHostInfo();
        if (host->m_pTarget != NULL && host->m_pTarget->IsPed()) {
            CPed* targetPed = static_cast<CPed*>(host->m_pTarget);
            if (targetPed->m_nPedState != 0x3A && targetPed->m_nPedState != 0x39 &&
                m_objectiveTimer != 0) {
                bObjectiveDone = false;
                m_objectiveTimer = m_snTimeInMilliseconds - 1;
                SetObjectiveTimer(2000);
            }
        }
    }

    if (!bObjectiveDone) {
        return;
    }

    RestorePreviousObjective();
    if (m_objectiveTimer == 0 || m_snTimeInMilliseconds < m_objectiveTimer) {
        m_objectiveTimer = m_snTimeInMilliseconds - 1;
    }
    if (bTimedOut) {
        m_nPedState = 1;
        SetWanderPath(GetRandomNumber() & 7);
    } else if (IsPedInControl()) {
        RestorePreviousState();
    }
    ClearAimFlag();
    ClearLookFlag();
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bc9a8);
#endif

#ifdef NON_MATCHING
extern "C" s32 IsPedFollowingRoute(CPed* ped, s32 routeLastPoint, s32 routeType) __asm__("FUN_003c1168");
extern "C" s32 IsPedFollowingRoute(CPed* ped, s32 routeLastPoint, s32 routeType) {
    s16 lastPoint = static_cast<s16>(routeLastPoint);
    s16 type = static_cast<s16>(routeType);
    if (CPed_bUseNewPathFinding != 0) {
        return 0;
    }
    if (ped->m_routeLastPoint == lastPoint && ped->m_routeType == type) {
        return 1;
    }
    return 0;
}
#else
s32 FUN_003c1168(void* ped, s32 arg1, s32 arg2) {
    s16 a = (s16)arg1;
    s16 b = (s16)arg2;
    if (CPed_bUseNewPathFinding != 0) {
        return 0;
    }
    if (*(s16*)((u8*)ped + 0x474) == a && *(s16*)((u8*)ped + 0x47A) == b) {
        return 1;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
extern "C" void BulletInfoInitialise(void) __asm__("FUN_003c11b0");
extern "C" void BulletInfoInitialise(void) {
    for (s32 i = 0; i < CBulletInfo::NUM_BULLETS; i++) {
        gaBulletInfo[i].m_bInUse = 0;
        gaBulletInfo[i].m_eWeaponType = 0x13;
        gaBulletInfo[i].m_fTimer = 0.0f;
        gaBulletInfo[i].m_pSource = NULL;
    }
}
#else
void FUN_003c11b0(void) {
    u32* p = D_0070F320;
    u32 type = 0x13;
    s32 i = 99;
    do {
        p[3] = 0;
        i--;
        p[0] = type;
        p[2] = 0;
        p[1] = 0;
        p += 0x10;
    } while (i >= 0);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CBulletInfo::AddBullet(CEntity* pSource, s32 type, const CVectorPad& vecPosition, const CVectorPad& vecSpeed, s32 bQuadDamage) {
    s32 i = 0;
    for (; i < NUM_BULLETS; i++) {
        if (!gaBulletInfo[i].m_bInUse) {
            break;
        }
    }
    if (i == NUM_BULLETS) {
        return 0;
    }
    gaBulletInfo[i].m_pSource = pSource;
    gaBulletInfo[i].m_eWeaponType = type;
    s32 damage = GetWeaponInfoForType(type)->m_nDamage;
    if (bQuadDamage != 0) {
        damage <<= 2;
        if (damage > 255) {
            damage = 255;
        }
    }
    gaBulletInfo[i].m_nDamage = (s16)damage;
    gaBulletInfo[i].m_vecPosition = vecPosition;
    gaBulletInfo[i].m_vecSpeed = vecSpeed;
    gaBulletInfo[i].m_fTimer = (f32)(s32)(m_snTimeInMilliseconds + BULLET_LIFETIME);
    gaBulletInfo[i].m_bInUse = 1;
    return 1;
}

extern "C" s32 FUN_003c11e8(CEntity* pSource, s32 type, const CVectorPad* vecPosition, const CVectorPad* vecSpeed, s32 bQuadDamage) {
    return CBulletInfo::AddBullet(pSource, type, *vecPosition, *vecSpeed, bQuadDamage);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003c11e8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CBulletInfo::Update() {
    bPlayerSniperBullet = 0;
    for (s32 i = 0; i < NUM_BULLETS; i++) {
        CBulletInfo* pBullet = &gaBulletInfo[i];
        if (pBullet->m_pSource != NULL && pBullet->m_pSource->IsPed()) {
            if (IsPointerValid(pBullet->m_pSource) == 0) {
                pBullet->m_pSource = NULL;
            }
        }
        if (!pBullet->m_bInUse) {
            continue;
        }
        if (pBullet->m_fTimer < (f32)m_snTimeInMilliseconds) {
            pBullet->m_bInUse = 0;
        }

        CVectorPad vecOldPos = pBullet->m_vecPosition;
        f32 halfStep = ms_fTimeStep * 0.5f;
        CVectorPad vecNewPos;
        vecNewPos.x = vecOldPos.x + halfStep * pBullet->m_vecSpeed.x;
        vecNewPos.y = vecOldPos.y + halfStep * pBullet->m_vecSpeed.y;
        vecNewPos.z = vecOldPos.z + halfStep * pBullet->m_vecSpeed.z;
        vecNewPos.pad = vecOldPos.pad;

        if (vecNewPos.x <= -2400.0f || vecNewPos.x >= 1600.0f ||
            vecNewPos.y <= -2000.0f || vecNewPos.y >= 2000.0f) {
            pBullet->m_bInUse = 0;
            continue;
        }

        CWorld_pIgnoreEntity = pBullet->m_pSource;
        CWorld_bIncludeDeadPeds = 1;
        D_004CD2D2 = 1;
        D_004CD2D3 = 1;

        CColPoint point;
        CEntity* pHitEntity;
        if (FUN_001908c0(&vecOldPos, &vecNewPos, &point, &pHitEntity, 1, 1, 1, 1, 1, 0, 0, 1, 0) != 0) {
            CWeapon_CheckForShootingVehicleOccupant(&pHitEntity, &point, pBullet->m_eWeaponType, &vecOldPos, &vecNewPos);

            if (pHitEntity->IsPed()) {
                CPed* pPed = (CPed*)pHitEntity;
                if (pPed->m_nPedState != 0x39 && pPed->m_nPedState != 0x3A && pPed != pBullet->m_pSource) {
                    if (FUN_001fd9e0(pPed) != 0 &&
                        (pPed->m_nPedFlags0 & 0x200000000000ULL) == 0 &&
                        CheckPedTaskState(pPed) != 0) {
                        FUN_001d19e8(pPed);
                        if (gAnimManager == NULL) {
                            CAnimManager_Alloc();
                        }
                        if (ClumpHasAnimAssociation(gAnimManager, pPed->m_pRwObject, 0x20) == NULL) {
                            if (gAnimManager == NULL) {
                                CAnimManager_Alloc();
                            }
                            CAnimBlendAssociation* anim = CAnimManager_AddAnimation(gAnimManager, pPed->m_pRwObject, 0, 0x20);
                            anim->m_fBlendAmount = 0.0f;
                            anim->m_fBlendDelta = 8.0f;
                        }
                    }

                    CVectorPad dir;
                    dir.x = pPed->m_matrix.pos.x - point.m_vecPosition.x;
                    dir.y = pPed->m_matrix.pos.y - point.m_vecPosition.y;
                    dir.z = pPed->m_matrix.pos.z - point.m_vecPosition.z;
                    s32 localDir = CPed_GetLocalDirectionOffset(pPed, &dir);
                    CPed_InflictDamage((f32)pBullet->m_nDamage, pPed, pBullet->m_pSource, pBullet->m_eWeaponType, point.m_nPieceTypeB, localDir, 0);

                    if (pPed->m_nPedType == 6) {
                        CEventList_RegisterEvent(0xC, 1, pHitEntity, pBullet->m_pSource, 1000);
                    } else {
                        CEventList_RegisterEvent(0xB, 1, pHitEntity, pBullet->m_pSource, 1000);
                    }
                    pBullet->m_bInUse = 0;
                    vecNewPos = point.m_vecPosition;
                }

                if (CGame_nastyGame != 0) {
                    CVectorPad bloodDir;
                    bloodDir.x = (point.m_vecPosition.x - pPed->m_matrix.pos.x) * 0.01f;
                    bloodDir.y = (point.m_vecPosition.y - pPed->m_matrix.pos.y) * 0.01f;
                    bloodDir.z = 0.01f;
                    if (pPed->GetIsOnScreen()) {
                        for (u8 j = 0; j < 8; j++) {
                            CVectorPad pos = point.m_vecPosition;
                            CParticle_AddParticle(0.0f, 7, &pos, &bloodDir, 0, 0, 0, 0, 0);
                        }
                    }
                    if (pPed->m_nPedState == 0x3A) {
                        if (gAnimManager == NULL) {
                            CAnimManager_Alloc();
                        }
                        s32 animId = (RpAnimBlendClumpGetFirstAssociation(pPed->m_pRwObject, 0x1000) != 0) ? 0x2A : 0x28;
                        if (gAnimManager == NULL) {
                            CAnimManager_Alloc();
                        }
                        CAnimBlendAssociation* anim = CAnimManager_BlendAnimation(8.0f, gAnimManager, pPed->m_pRwObject, 0, animId);
                        if (anim != NULL) {
                            CAnimBlendAssociation_SetCurrentTime(0.0f, anim);
                            anim->m_nFlags = (anim->m_nFlags & ~8U) | 1U;
                        }
                    }
                    pBullet->m_bInUse = 0;
                    vecNewPos = point.m_vecPosition;
                }
            } else if (pHitEntity->IsVehicle()) {
                CEntity* source = pBullet->m_pSource;
                if (source == NULL || !source->IsPed() || ((CPed*)source)->m_attachedTo != pHitEntity) {
                    if ((s32)((FUN_00443bc8(FUN_00408058(), 2) << 1) >> 32) == 0 &&
                        point.m_nPieceTypeB >= 0xD && point.m_nPieceTypeB <= 0x10) {
                        ((CVehicle*)pHitEntity)->BurstTyre(point.m_nPieceTypeB, 1);
                        for (u8 j = 0; j < 4; j++) {
                            CVectorPad smokeDir;
                            smokeDir.x = point.m_vecNormal.x * 0.05f;
                            smokeDir.y = point.m_vecNormal.y * 0.05f;
                            smokeDir.z = point.m_vecNormal.z * 0.05f;
                            CParticle_AddParticle(0.0f, 0x44, &point.m_vecPosition, &smokeDir, 0, 0, 0, 0, 0);
                        }
                    } else {
                        CVectorPad zero(0.0f, 0.0f, 0.0f);
                        FUN_003e80a0((f32)pBullet->m_nDamage, pHitEntity, pBullet->m_pSource, pBullet->m_eWeaponType, &zero);
                        if (pBullet->m_eWeaponType == 0x21) {
                            CFireManager_StartFireOnEntity(gFireManager, pHitEntity, pBullet->m_pSource, 0.8f, 1, 1);
                        } else {
                            for (u8 j = 0; j < 0x10; j++) {
                                CVectorPad sparkDir;
                                sparkDir.x = point.m_vecNormal.x * 0.05f;
                                sparkDir.y = point.m_vecNormal.y * 0.05f;
                                sparkDir.z = point.m_vecNormal.z * 0.05f;
                                CParticle_AddParticle(0.0f, 0, &point.m_vecPosition, &sparkDir, 0, 0, 0, 0, 0);
                            }
                        }
                    }
                }
            } else {
                for (s32 j = 0; j < 8; j++) {
                    CVectorPad sparkDir;
                    sparkDir.x = point.m_vecNormal.x * 0.05f;
                    sparkDir.y = point.m_vecNormal.y * 0.05f;
                    sparkDir.z = point.m_vecNormal.z * 0.05f;
                    CParticle_AddParticle(0.0f, 0, &point.m_vecPosition, &sparkDir, 0, 0, 0, 0, 0);
                }
                CEntity* source = pBullet->m_pSource;
                if (source == NULL || !source->IsPed() || ((CPed*)source)->m_attachedTo != pHitEntity) {
                    if ((pHitEntity->m_nFlags & 0xE) == 8) {
                        CObject* pHitObject = (CObject*)pHitEntity;
                        if ((pHitObject->m_nPhysicalFlags & 0x400000000ULL) == 0 &&
                            pHitObject->m_fCollisionDamageMultiplier < 99.9f) {
                            if ((pHitObject->m_nFlags & 0x80000000800ULL) != 0 &&
                                pHitObject->m_fUprootLimit <= 0.0f) {
                                pHitObject->m_nFlags &= ~0x800ULL;
                                CPhysical_AddToMovingList(pHitObject);
                            }
                            if ((pHitObject->m_nFlags & 0x80000000800ULL) == 0) {
                                CPhysical_ApplyMoveForce(point.m_vecNormal.x * -7.5f,
                                             point.m_vecNormal.y * -7.5f,
                                             point.m_vecNormal.z * -7.5f,
                                             pHitObject);
                            }
                            pHitObject->m_nLastWeaponDamaged = (s8)pBullet->m_eWeaponType;
                        } else if ((pHitObject->m_nCollisionDamageEffect >= 3 || pHitObject->m_nHealth != 0) &&
                                   (pHitObject->m_nFlags & 0x4000000ULL) == 0) {
                            pHitObject->ObjectDamage(50.0f);
                            pHitObject->m_nLastWeaponDamaged = (s8)pBullet->m_eWeaponType;
                        }
                    }
                }
                if (pHitEntity->IsBuilding() && D_004CD2DC != 0 &&
                    (pBullet->m_eWeaponType == 0x1E || pBullet->m_eWeaponType == 0x1F)) {
                    pBullet->m_bInUse = 0;
                }
            }

            if (pBullet->m_eWeaponType == 0x1E || pBullet->m_eWeaponType == 0x1F) {
                void* playerPed = FUN_0024a430();
                switch (pHitEntity->m_nFlags1_3) {
                case 1:
                case 5: {
                    cAudioScriptObject* pAudio = ConstructAudioScriptObject(AllocAudioScriptObject(0x30));
                    pAudio->Posn = pHitEntity->m_matrix.pos;
                    pAudio->AudioId = 0x48;
                    pAudio->AudioEntity = -5;
                    Audio_PlayScriptObject(DMAudio, pAudio);
                    break;
                }
                case 2:
                    if (pBullet->m_pSource == playerPed) {
                        CStats_BulletsThatHit++;
                    }
                    DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, ((CPhysical*)pHitEntity)->m_audioEntityId, 0x3E);
                    break;
                case 3:
                    if (pBullet->m_pSource == playerPed) {
                        CStats_BulletsThatHit++;
                    }
                    DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, ((CPhysical*)pHitEntity)->m_audioEntityId, 0x3D);
                    FUN_00174a90(pHitEntity, 0x6A);
                    break;
                case 4: {
                    if (pBullet->m_pSource == playerPed) {
                        CStats_BulletsThatHit++;
                    }
                    cAudioScriptObject* pAudio = ConstructAudioScriptObject(AllocAudioScriptObject(0x30));
                    pAudio->Posn = pHitEntity->m_matrix.pos;
                    pAudio->AudioId = 0x49;
                    pAudio->AudioEntity = -5;
                    Audio_PlayScriptObject(DMAudio, pAudio);
                    break;
                }
                case 6: {
                    cAudioScriptObject* pAudio = ConstructAudioScriptObject(AllocAudioScriptObject(0x30));
                    pAudio->Posn = pHitEntity->m_matrix.pos;
                    pAudio->AudioId = 0x4A;
                    pAudio->AudioEntity = -5;
                    Audio_PlayScriptObject(DMAudio, pAudio);
                    break;
                }
                default:
                    break;
                }
            }

            CVectorPad hitPos = point.m_vecPosition;
            CGlass_WasGlassHitByBullet(pHitEntity, &hitPos);
            CWeapon_BlowUpExplosiveThings(pHitEntity);
        }

        CWorld_bIncludeDeadPeds = 0;
        D_004CD2D2 = 0;
        D_004CD2D3 = 0;
        CWorld_pIgnoreEntity = NULL;

        if (pBullet->m_eWeaponType == 0x1E || pBullet->m_eWeaponType == 0x1F) {
            PlayerSniperBulletStart = pBullet->m_vecPosition;
            PlayerSniperBulletEnd = vecNewPos;
            bPlayerSniperBullet = 1;
            CheckEmpireAircraftSniperShot(&PlayerSniperBulletStart, &PlayerSniperBulletEnd);
        }
        pBullet->m_vecPosition = vecNewPos;
    }
}

extern "C" void FUN_003c1348(void) {
    CBulletInfo::Update();
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003c1348);
#endif

static inline f32 MinF(f32 a, f32 b) { return a < b ? a : b; }
static inline f32 MaxF(f32 a, f32 b) { return a > b ? a : b; }

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
bool CBulletInfo::TestForSniperBullet(f32 x1, f32 x2, f32 y1, f32 y2, f32 z1, f32 z2) {
    if (!bPlayerSniperBullet) {
        return false;
    }
    f32 minP = 0.0f;
    f32 maxP = 1.0f;

    f32 minX = MinF(PlayerSniperBulletEnd.x, PlayerSniperBulletStart.x);
    f32 maxX = MaxF(PlayerSniperBulletEnd.x, PlayerSniperBulletStart.x);
    if (minX < x2 || maxX > x1) {
        if (minX < x1) {
            minP = MaxF((x1 - minX) / (maxX - minX), minP);
        }
        if (maxX > x2) {
            maxP = MinF((maxX - x2) / (maxX - minX), maxP);
        }
    } else {
        return false;
    }

    f32 minY = MinF(PlayerSniperBulletEnd.y, PlayerSniperBulletStart.y);
    f32 maxY = MaxF(PlayerSniperBulletEnd.y, PlayerSniperBulletStart.y);
    if (minY < y2 || maxY > y1) {
        if (minY < y1) {
            minP = MaxF((y1 - minY) / (maxY - minY), minP);
        }
        if (maxY > y2) {
            maxP = MinF((maxY - y2) / (maxY - minY), maxP);
        }
    }

    f32 minZ = MinF(PlayerSniperBulletEnd.z, PlayerSniperBulletStart.z);
    f32 maxZ = MaxF(PlayerSniperBulletEnd.z, PlayerSniperBulletStart.z);
    if (minZ < z2 || maxZ > z1) {
        if (minZ < z1) {
            minP = MaxF((z1 - minZ) / (maxZ - minZ), minP);
        }
        if (maxZ > z2) {
            maxP = MinF((maxZ - z2) / (maxZ - minZ), maxP);
        }
    } else {
        return false;
    }

    return minP <= maxP;
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003c20f8);
#endif
