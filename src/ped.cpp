#include "common.h"
#include "CPhysical.h"
#include "CPed.h"
#include "CAutomobile.h"
#include "CFire.h"
#include "CModelInfo.h"
#include "CWorld.h"
#include "CCollision.h"
#include "CParticle.h"
#include "CParticleObject.h"
#include "CTimeCycle.h"
#include "CPlayerInfo.h"

struct CPedInitTarget {
    void** m_vtable;
    inline void Init(CPed* ped) {
        ((void (*)(CPedInitTarget*, CPed*))m_vtable[7])(this, ped);
    }
};

// RenderWare clump plugin slot holding the Rockstar anim-blend data pointer.
struct CRpClumpAnimPlugin {
    u8 m_pad00[0x18];                    // 0x00..0x17
    CAnimBlendClumpData* m_pAnimData;    // 0x18..0x1B
};

// Buoyancy manager state used by CPed::ProcessBuoyancy and related physics.
struct cBuoyancy {
    u8 m_pad00[0x90];                    // 0x00..0x8F
    f32 m_waterlevel;                    // 0x90
};

extern "C" {
    void* FUN_004767b0(void* pool);
    void FUN_00476850(void* pool, void* ptr);
    void FUN_003c2d98(void* ent);
    s32 IsPedPlayer(void* ped) __asm__("FUN_0020c310");
    s32 FUN_00179530(void* animAssocMgr, s32 groupId);
    void FrontendWidgetAnim_ResetCategory(void* unk, void* ped) __asm__("FUN_003cc4d8");
    CAnimBlendAssociation* CPed_GetAnimAssociation(void* ped, void* clump, s32 animId) __asm__("FUN_002159a8");
    void* AnimPlugin_GetAnimDataFirstWord(void* clump) __asm__("FUN_001566e0");
    void CleanUpOldReference(void* ent, void* refPtr) __asm__("FUN_0036d4f8");
    void CEntity_RegisterReference(void* ent, void* refPtr) __asm__("FUN_0036d480");
    void CPed_SetTaskTargetEntity(void* ped, void* target) __asm__("FUN_00218478");
    s32 CPedIK_RestoreTorso(void* unk) __asm__("FUN_002eeed0");
    u8* GetWeaponInfoForType(s32 weaponType) __asm__("FUN_00407120");
    s32 CanPedDriveBy(void* ped) __asm__("FUN_00217a88");
    s32 CWorld_ProcessLineOfSight(void* p1, void* p2, void* colPoint, void* hitEnt, s32 b1, s32 b2, s32 b3, s32 b4, s32 b5, s32 b6, s32 b7, s32 b8) __asm__("FUN_001908c0");
    void* RpAnimBlendClumpGetAssociation(void* clump, s32 animId) __asm__("FUN_001787e8");
    CAnimBlendAssociation* CPed_BlendAnimation(f32 blendDelta, CPed* ped, void* clump, s32 groupId, s32 animId) __asm__("FUN_00215868");
    void SetPedLookTargetEntity(void* ped, void* target) __asm__("FUN_002186e8");
    s32 GetThreatEntity(void* ped) __asm__("FUN_00218b38");
    s32 FUN_003c4fe8(s32 ent);
    void FUN_00203ce8(void* ped);
    s32 RestoreLookAt(void* unk) __asm__("FUN_002ee4c0");
    s32 CanPedUseTaskPathA(void* ped) __asm__("FUN_00218d48");
    s32 CPed_IsGangMember(void* ped) __asm__("FUN_0020c320");
    void* GetPad(s32 padIdx) __asm__("FUN_002852a8");
    s32 FUN_00285690(void* pad);
    s32 FUN_002857e8(void* pad);
    f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648");
    f32 NormaliseAngle(f32 angle) __asm__("FUN_00369178");
    s32 IsPedInControl(void* ped) __asm__("FUN_001fd9e0");
    f32 GameCos(f32 angle) __asm__("FUN_0044a0e0");
    f32 GameSin(f32 angle) __asm__("FUN_0044a2d0");
    void SetPedState(void* ped, s32 state) __asm__("FUN_00219340");
    void SetPedSeekPos(void* ped, void* vec) __asm__("FUN_00218500");
    void FUN_002185d0(void* ped, s32 unk);
    void FUN_00218640(void* ped, void* vec);
    void CPed_ClearPointGunAt(void* ped) __asm__("FUN_001d0820");
    CPlayerInfo* CPlayerPed_GetPlayerInfoForThisPlayerPed(CPed* ped) __asm__("FUN_00237fb0");
    void FUN_00202208(CPed* ped);
    void CAnimManager_Alloc(void) __asm__("FUN_0046fe00");
    u8* FUN_00224f98(void* animMgr, s32 groupId, s32 animId);
    CPedStats* FUN_00120d50(CPedAnimGroupInfo* pedTypeInfo, CPed* ped);
    s32 CPed_IsFacingEntity(f32 angle, void* ent1, void* ent2) __asm__("FUN_002fce00");
    s32 FUN_001d5878(void* ent, void* ped, void* unk);
    void CPed_ReactToAttack(void* target, void* ped) __asm__("FUN_002201a0");
    u32 FUN_001effb0(u8* ped);
    s32 IsPedInVehicle(void* ped) __asm__("FUN_00219d50");
    void QuitEnteringCar(void* ped) __asm__("FUN_003021c0");
    void CVehicle_SetDriver(void* veh, void* driver) __asm__("FUN_003f3918");
    void* CVehicle_GetPassenger(void* veh, s32 idx) __asm__("FUN_003f3968");
    void FUN_003f3978(void* veh, s32 idx, void* ped);
    void SetInVehicle(void* ped, s32 unk) __asm__("FUN_00219cb8");
    void CPed_SetMyVehicle(void* ped, s32 unk) __asm__("FUN_002195d8");
    void FUN_003c2730(void* ent);
    void RpAnimBlendClumpInit(void* clump) __asm__("FUN_00178648");
    void FUN_00178358(void* clump, void* cbData);
    void CPed_RestoreHeadingRate(void* ped) __asm__("FUN_00210720");
    CAnimBlendAssociation* CPed_AddAnimation(CPed* ped, void* clump, s32 groupId, s32 animId) __asm__("FUN_00215928");
    void CreatePedHitColModel(void* modelInfo, void* clump) __asm__("FUN_00328e68");
    u8 FUN_00329330(void* modelInfo, void* pedNodes);
    void CEntity_UpdateRpHAnim(void* ent) __asm__("FUN_003c3250");
    void* CPed_GetSeekTarget(void* ped) __asm__("FUN_00218990");
    u64 PointGunInDirection(f32 heading, f32 pitch, void* path) __asm__("FUN_002ee6f0");
    void FUN_002edcd8(void* path, void* outPos, s32 unk);
    void CPed_Say(void* ped, s32 soundId) __asm__("FUN_00174a90");
    u64 PointGunAtPosition(void* path, void* pos) __asm__("FUN_002ee5c8");
    void FUN_002155f0(CPed* ped, void* clump, s32* outGroup, s32* outAnim);
    void FUN_00215560(CPed* ped, void* clump, s32* outGroup, s32* outAnim);
    void CAnimBlendAssociation_SetCurrentTime(f32 time, CAnimBlendAssociation* assoc) __asm__("FUN_0018eb70");
    void FUN_001eedf0(u8* ped, s32 animGroup);
    s32 FUN_001f0c48(u8* ped);
    void CPed_SetLookFlag(u8* ped, void* target, u64 run, s32 force, s32 forceDead) __asm__("FUN_001f0d68");
    s32 CPed_OurPedCanSeeThisOne(u8* ped, u8* target, s32 checkBuildingsOnly) __asm__("FUN_001ef4c0");
    void SetMoveState(u8* ped, s32 state) __asm__("FUN_001ef918");
    void* FUN_001d0180(void);
    void CWorld_Remove(void* ent, s32 unk) __asm__("FUN_0018fa50");
    void* GetPedAttractorManager(void) __asm__("FUN_003fe718");
    void CPedAttractorManager_DeRegisterPed(void* mgr, void* ped, void* unk, s32 flag) __asm__("FUN_003ffee8");
    void CRadar_Alloc(void) __asm__("FUN_00471a48");
    u32 CPool_GetPedIndex(void* pool, void* ptr) __asm__("FUN_004701b8");
    void CRadar_ClearBlipForEntity(void* mgr, s32 type, u32 idx) __asm__("FUN_001152e8");
    void CFire_Extinguish(void* ptr) __asm__("FUN_002be8d0");
    void CPed_ClearWeapons(void* ped) __asm__("FUN_00200440");
    void CPopulation_UpdatePedCount(s32 pedType, s32 delta) __asm__("FUN_002b4210");
    void SetPedRefEntity3AC(void* ped, s32 unk) __asm__("FUN_00218b58");
    void FUN_002fa410(void* audio, s32 id);
    void Audio_SetMissionAudioObject(void* audio, void* ped) __asm__("FUN_002fab80");
    void CleanUpThisPed(void* ped, s32 a, s32 b) __asm__("FUN_0025aee0");
    s32 IsEntityInCleanupList(void* mgr, u32 idx, s32 type) __asm__("FUN_0025b8a8");
    void CMissionCleanup_RemoveEntityFromList(void* mgr, u32 idx, s32 type, s32 a, s32 b) __asm__("FUN_00253de0");
    void FUN_00186988(void* obj, s32 flags);
    void StlPoolFree(void* ptr) __asm__("FUN_0046fcf0");
    void FreeMemory(void* ptr) __asm__("FUN_002bd1a8");
    void FUN_0017ab10(void* obj, s32 flags);
    void DestroyRwMatrix(void* ptr) __asm__("FUN_002c04c8");
    void FUN_003470f0(void* phys, s32 flags);
    void FUN_001eec70(void* ptr);
    void FUN_001ee730(u8* ped);
    bool FUN_001f4998(u8* ped, u32* excludeAssoc);
    void FUN_001ef920(u8* ped, s32 state);
    void FUN_001ef6c0(u8* ped, u8** list, s32 left, s32 right);
    void CPed_ClearAimFlag(u8* ped) __asm__("FUN_001f13d0");
    void* FUN_001efe90(u8* ped);
    void FUN_001ef928(u8* ped, s32 state);
    void* FUN_001ef930(f32 blendDelta, u8* ped, u8* animAssoc, s32 groupId);
    void* RpAnimBlendClumpGetFirstAssociation(void* clump, s32 flags) __asm__("FUN_00178828");
    void* RpAnimBlendGetNextAssociation(void* assoc, s32 flags) __asm__("FUN_00178868");
    void CPed_ClearLookFlag(u8* ped) __asm__("FUN_001f0e48");
    void FUN_001f1258(u8* ped);
    s32 LookInDirection(f32 heading, f32 pitch, void* path) __asm__("FUN_002ee188");
    s32 LookAtPosition(void* path, void* pos) __asm__("FUN_002ee0c8");
    s32 CWeapon_IsType2Handed(void* weapon) __asm__("FUN_002cea98");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    void FUN_0020d7f0(void* ped);
    void FUN_0020d9b8(void* ped);
    s32 FUN_0020db30(void* ped);
    void CWorld_FindObjectsInRange(f32 radius, void* pos, s32 type, s16* outCount, s32 maxCount, void* outList, s32 a, s32 b, s32 c) __asm__("FUN_00194858");
    s32 IsVehicleNormal(void* veh) __asm__("FUN_003ea040");
    void SetPedObjectiveWithTarget(void* ped, s32 obj, void* target) __asm__("FUN_003bb670");
    s32 FUN_001fda78(void* ped);
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    s32 FUN_001f1c50(u8* ped1, u8* ped2);
    s32 IsPedTypeBodyguard(s32 pedType) __asm__("FUN_00219a68");
    void FUN_0020aab0(void* ped1, void* ped2, s32 time);
    void FUN_001f2df0(f32* ped);
    void FUN_003c6000(void* ped, s32* outHit);
    void FUN_00126060(void* animAssoc, void* ped, void* vec);
    s32 GetWeaponFirstPersonOn(void* cut) __asm__("FUN_00292b00");
    s32 Using3rdPersonMouseCam(void* cut) __asm__("FUN_002a2e30");
    void* FindPlayerPed(void) __asm__("FUN_0024a430");
    s32 FUN_001fdb28(void* ped);
    f32 FUN_001f24f0(f32 heading, u8* ped);
    void FUN_0024e468(f32 angle, void* frame, void* axis, s32 local);
    void FUN_00346d08(void* phys);
    void CPedIK_Construct(void* path, void* ped) __asm__("FUN_002edca8");
    void FUN_0017aa30(void* ik);
    void FUN_004768a8(void* weapon, s32 type);
    void FrontendWidgetAnim_Init(void* unk) __asm__("FUN_003cc198");
    void FUN_00186970(void* unk);
    void FUN_00219078(void* ped, s32 unk);
    void ClearNextPathNode(void* ped) __asm__("FUN_00218750");
    void SetPedPathNodeTimer(void* ped, s32 unk) __asm__("FUN_002188e0");
    void CPed_SetLastPedState(void* ped, s32 unk) __asm__("FUN_002190c0");
    s64 Mul64(u32 a, s32 b) __asm__("FUN_00443bc8");
    void RandomizePedStateFlag38(void* ped) __asm__("FUN_00219148");
    u32 AudioManager_CreateEntity(void* audio, s32 a, void* ped) __asm__("FUN_002fa3f0");
    void AudioManager_SetEntityStatus(void* audio, u32 id, s32 a) __asm__("FUN_002fa430");
    void SetPedEventOrThreat(void* ped, void* pos) __asm__("FUN_00218738");
    void CPed_GiveWeapon(void* ped, s32 weapon, s32 ammo, s32 flag) __asm__("FUN_001ffe90");
    void* FUN_001d0190(void* ped);
    s32 CDarkel_FrenzyOnGoing(void) __asm__("FUN_002a9e08");
    void CRect_Ctor(void* pos) __asm__("FUN_002bf1a8");
    s32 FUN_0020c400(void* ped);
    s32 FUN_0020bfa0(void* ped, void* pos);
    void* FUN_0020c198(void* ped);
    void* FUN_0020c258(void* ped);
    s32 CWeapon_IsTypeMelee(void* weapon) __asm__("FUN_002cea70");
    void FUN_00356288(f32 x, f32 y, f32 z, void* phys);
    void SetFrictionMoveSpeed(void* phys, void* vec) __asm__("FUN_003562c0");
    s32 FUN_0017b800(void* ped);
    s32 cBuoyancy_ProcessBuoyancy(f32 density, cBuoyancy* water, CPed* ped, CVectorPad* outPoint, CVectorPad* outImpulse) __asm__("FUN_00369450");
    s32 CWorld_ProcessVerticalLine(f32 z, void* pos, void* colPoint, void* hitEnt, s32 b1, s32 b2, s32 b3, s32 b4, s32 b5) __asm__("FUN_001921a0");
    s32 CWaterLevel_GetWaterLevel(f32 x, f32 y, f32 z, f32* outZ, s32 flag) __asm__("FUN_0026ee50");
    f32 FUN_00449d60(f32 x);
    void CPhysical_ApplyMoveForce(f32 x, f32 y, f32 z, void* phys) __asm__("FUN_00347d20");
    void SetRGBA(RwRGBA* rgba, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_003287d8");
    void CPed_TransformToNode(void* ped, void* outPos, s32 boneId) __asm__("FUN_001d8e20");
    f32 FUN_0011b088(f32 x, f32 y, u32 water);
    void DMAudio_PlayOneShot(f32 unk, f32 vol, void* audio, s32 audioId, s32 soundId) __asm__("FUN_002fa458");
    s32 FUN_001d8ef8(void* ped);
    void CPed_InflictDamage(f32 dmg, void* ped, s32 a, s32 type, s32 b, s32 c, s32 d) __asm__("FUN_001d7940");
    void FUN_001786b8(f32 z, void* clump, s32 flags);
    f32 PowF(f32 base, f32 exponent) __asm__("FUN_0044aa28");
    extern void* ms_pPedPool __asm__("D_00487A94");
extern void* gAnimGroups __asm__("D_004860E0");
extern s32* CPedStats_ms_apPedStats __asm__("D_004CD320");
extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern f32 ms_fTimeStep __asm__("D_004CD110");
extern void* gAnimManager __asm__("D_0048F048");
extern u8* gModelInfo __asm__("D_00481960");
extern s32 ms_numModelInfos __asm__("D_004CD10C");
extern u8** ms_modelInfoPtrs __asm__("D_00486518");
extern s32 gWeaponModels __asm__("D_00486560");
extern u8 D_004900C8;
extern void* gRadar __asm__("D_0048F548");
extern s32 D_004CD31C;
extern s32 D_0048800C;
extern u8 DMAudio __asm__("D_00520D60");
extern u8 CTheScripts_MissionCleanUp __asm__("D_0050C970");
extern u8 TheCamera_Cams __asm__("D_006F4540");
extern u8 TheCamera_ActiveCam __asm__("D_006F4520");
extern u64 D_004AB838;
extern u32 D_004AB840;
extern u32** CPedType_ms_apPedType __asm__("D_0048A038");
extern s32 CPopulation_m_AllRandomPedsThisType __asm__("D_00487FFC");
extern s16 D_004883AE;
extern u32 m_FrameCounter __asm__("D_004CD124");
extern u8 CPed_bUseNewPathFinding __asm__("D_0048A638");
extern cBuoyancy mod_Buoyancy __asm__("D_006F3F20");
extern u32 D_00487504;
extern u8 D_004AB848[4];
extern u32 D_00486DBC;
    extern u32 D_00486DB8;

} // extern "C"

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CPed::Construct(s32 pedType) {
    FUN_00346d08(this);
    m_pTrackedEntity = NULL;
    m_vtable = &D_004900C8;
    m_pAnimMatrix = NULL;
    m_nAnimMatrixFlags &= ~1ULL;
    m_vecAnimMoveDelta.x = 0.0f;
    m_vecAnimMoveDelta.y = 0.0f;
    CPedIK_Construct(&m_pedIK, this);
    FUN_0017aa30(&m_pathFind);
    for (s32 i = 0; i < 8; i++) {
        m_pathNodeObjPool[i].m_flags &= 0x800F;
    }
    m_pMatrix4D0 = NULL;
    m_nMatrixFlags4D8 &= ~1ULL;
    m_fHealth = 100.0f;
    m_fArmour = 0.0f;
    m_fSprintEnergy = 0.0f;
    m_nPedType = pedType;
    for (s32 i = 0; i < 10; i++) {
        FUN_004768a8(&m_Weapons[i], 0);
    }
    m_nField78B = 0;
    m_nField793 = 5;
    m_nFlags6F0 &= ~0x200000000ULL;
    m_lastSoundStart = 0;
    m_soundStart = 0;
    m_lastQueuedSound = 0xEF;
    m_queuedSound = 0xEF;
    m_canTalk = 1;
    FrontendWidgetAnim_Init(&m_sub7E0);
    m_pAttackEntity = NULL;
    m_objective = 0;
    m_nField8B0 = 0;
    m_nPedState = 1;
    m_nWaitState = 0;
    m_fField828 = 100.0f;
    FUN_00186970(&m_sub8EC);
    CharCreatedBy = 1;
    m_nField8F8 = -1;
    m_pEntity870 = NULL;
    m_prevObjective = 0;
    m_leader = NULL;
    m_fField8FC = 10.0f;
    m_nFlags = (m_nFlags & ~0x1200EULL) | 0x12006ULL;
    FUN_00219078(this, 0);
    m_attractorHeading = 0.0f;
    m_carInObjective = NULL;
    m_pMyVehicle = NULL;
    m_pVehicleAnim = NULL;
    m_vecOffsetSeek.x = 0.0f;
    m_vecOffsetSeek.y = 0.0f;
    m_vecOffsetSeek.z = 0.0f;
    m_positionInQueue = -1;
    m_attractor = NULL;
    m_pedFormation = 0;
    m_nLookTimer = 0;
    m_nPedStateTimer = 0;
    m_fField814 = 0.0f;
    m_fField818 = 0.0f;
    m_nTimer548 = 0;
    m_nField568 = 0;
    m_leaveCarTimer = 0;
    m_nField6C4 = 0;
    m_attackTimer = 0;
    m_nField56C = 0;
    m_lookTimer = 0;
    m_nField6CC = 0;
    m_nShootTimer = 0;
    m_carJackTimer = 0;
    m_objectiveTimer = 0;
    m_duckTimer = 0;
    m_duckAndCoverTimer = 0;
    m_nDeathTime = 0;
    m_fTargetMoveSpeedX = 0.0f;
    m_fTargetMoveSpeedY = 0.0f;
    m_fRotationCur = 0.0f;
    m_headingRate = 15.0f;
    m_vehDoor = 10;
    m_fRotationDest = 0.0f;
    m_pCurrentPhysSurface = NULL;
    m_vecOffsetFromPhysSurface.x = 0.0f;
    m_vecOffsetFromPhysSurface.y = 0.0f;
    m_vecOffsetFromPhysSurface.z = 0.0f;
    CVector zero;
    zero.x = 0.0f; zero.y = 0.0f; zero.z = 0.0f;
    SetPedSeekPos(this, &zero);
    m_acceptableHeadingOffset = 0.1f;
    m_distanceToCountSeekDone = 1.0f;
    m_nWeaponSkill = 0;
    m_walkAroundType = 0;
    m_followPathAbortDist = 0.0f;
    m_followPathMoveState = 0;
    m_followPathDestPos.x = 0.0f;
    m_followPathDestPos.y = 0.0f;
    m_followPathDestPos.z = 0.0f;
    for (s32 i = 0; i < 8; i++) {
        m_pPathNodesToGo[i] = NULL;
    }
    m_pLastPathNode = NULL;
    m_routeLastPoint = -1;
    m_pFollowPathWalkAroundEnt = NULL;
    m_pTargetEntity = NULL;
    m_pCurPathNode = NULL;
    m_pFollowPathTargetEnt = NULL;
    m_nNumPathNodes = 0;
    m_nCurPathNodeId = 0;
    m_routeStartPoint = 0;
    m_routePointsPassed = 0;
    m_routeType = 0;
    ClearNextPathNode(this);
    SetPedPathNodeTimer(this, 0);
    m_nWaitMoveState = 0;
    m_nField784 = -1;
    m_nField790 = 0;
    m_nTimer54C = 0;
    CVector zero2;
    zero2.x = 0.0f; zero2.y = 0.0f; zero2.z = 0.0f;
    FUN_00218640(this, &zero2);
    m_fleeTimer = 0;
    m_pThreatEx = NULL;
    m_vecSpotToGuard.x = 0.0f;
    m_vecSpotToGuard.y = 0.0f;
    m_vecSpotToGuard.z = 0.0f;
    m_fSprintStamina = 1.0f;
    m_radiusToGuard = 0.0f;
    m_nWaitTimer = 0;
    m_pCollidingEntity = NULL;
    CPed_SetLastPedState(this, 0);
    SetMoveState(1);
    SetStoredMoveState(0);
    SetPrevMoveState(0);
    m_fLookDirection = 0.0f;
    m_nPrevWeaponSlot = -1;
    m_pFire = NULL;
    m_pPointGunAt = NULL;
    m_pLookTarget = NULL;
    m_pCurSurface = NULL;
    m_nField570 = 0;
    m_pedStats = NULL;
    m_nPathDir = 0;
    m_nThreatFlags = 0;
    m_nThreatCheckTimer = 0;
    s64 r = Mul64(GetRandomNumber(), 0x2EE);
    m_nPedFlags2 = (m_nPedFlags2 & 0xFFFFFD3D4FFF4F3FULL) | 0x3000000000ULL;
    m_nPedFlags2Word1DE = 0xFFFF;
    m_nPedFlags2 = (m_nPedFlags2 & 0xFFFFFFFEFFFFFFC4ULL) | 4ULL;
    m_nPedFlags2Byte1DA = 100;
    m_nField786 = -1;
    m_nField6EC = 0;
    m_nFlags6F0 = 0;
    m_nThreatCheckInterval = (s32)((u64)(r << 1) >> 0x20) + 0xFA;
    m_fMass = 70.0f;
    m_fTurnMass = 100.0f;
    m_fAirResistance = 0.00791155f;
    m_fElasticity = 0.05f;
    m_nPhysicalFlags2 &= ~2ULL;
    m_nPedFlags0 = (m_nPedFlags0 & 0x2080040020C0000ULL) | 0x2000000000C0000ULL;
    m_nPedFlags = (m_nPedFlags & 0x540001E11000800ULL) | 0x40000611000000ULL;
    m_nPedFlags2 &= 0xFFFFFEFFF0FFB7FFULL;
    if ((GetRandomNumber() & 3) == 0) {
        m_nPedFlags0 |= 0x2000000ULL;
    } else {
        m_nPedFlags0 &= ~0x2000000ULL;
    }
    if (0.95f < RandFloat01()) {
        m_nPedFlags |= 0x800000000ULL;
    } else {
        m_nPedFlags &= ~0x800000000ULL;
    }
    m_nPedFlags2 &= ~0x40000000ULL;
    RandomizePedStateFlag38(this);
    m_nPedFlags2 &= ~0x800000000ULL;
    m_nFlags1E0 |= 1ULL;
    u32 aud = AudioManager_CreateEntity(&DMAudio, 0, this);
    m_audioEntityId = aud;
    AudioManager_SetEntityStatus(&DMAudio, aud, 1);
    m_fearFlags = CPedType_ms_apPedType[m_nPedType][1];
    CVector zero3;
    zero3.x = 0.0f; zero3.y = 0.0f; zero3.z = 0.0f;
    SetPedEventOrThreat(this, &zero3);
    m_pEventEntity = NULL;
    m_pThreatEntity = NULL;
    m_nEventType = 0;
    m_nField79C = 0;
    m_nNumNearPeds = 0;
    m_nNumNearObjects = 0;
    for (s32 i = 0; i < 10; i++) {
        m_apNearPeds[i] = NULL;
        m_apNearObjects[i] = NULL;
    }
    m_nField77C = 0;
    m_nDelayedWeapon = 0x30;
    m_nActiveWeaponSlot = 0;
    m_nStoredWeapon = 0x30;
    for (s32 i = 0; i < 10; i++) {
        CWeapon& w = m_Weapons[i];
        w.m_eWeaponType = 0;
        w.m_eWeaponState = 0;
        w.m_nAmmoInClip = 0;
        w.m_nAmmoTotal = 0;
        w.m_nTimer = 0;
    }
    CPed_GiveWeapon(this, 0, 0, 1);
    m_nLastWeaponDamaged = -1;
    m_nField748 = 0;
    m_attachedTo = NULL;
    m_nField764 = 0;
    m_nField782 = 0;
    m_nField190 = 0;
    m_nField1A0 = 0;
    m_nWeaponAccuracy = 0x4B;
    m_nField768 = 0x30;
    u32 speech = (GetRandomNumber() & 0xFFFF) % 0x19;
    m_nPedMoney = (speech == 0x17) ? 400 : (u16)speech;
    m_nField78F = 0;
    m_nTimer4EC = 0;
    m_pCulprit = NULL;
    m_attractor = NULL;
    m_positionInQueue = -1;
    m_nTimerMin4F0 = 0;
    m_nTimerMax4F4 = 0;
    m_nField304 = 0;
    m_nDelayedSoundId = -1;
    m_nDelayedSoundTimer = 0;
    CPopulation_UpdatePedCount(m_nPedType, 0);
    m_nField82C = 0;
    m_nField8A8 = 0;
    m_nField8AC = 0;
    m_nField1A4 = 0;
    m_nField6BC = -1;
    CPedInitTarget* pedTypeObj = static_cast<CPedInitTarget*>(FUN_001d0190(this));
    pedTypeObj->Init(this);
    m_nField7C0 = 0;
    m_nField7C4 = 0;
    m_nField7C8 = 0;
    m_nField7D0 = 0;
    m_nField7D4 = 0;
    m_nField7D8 = 0;
    if (CDarkel_FrenzyOnGoing() != 0 && CPopulation_m_AllRandomPedsThisType != -1 && m_nPedType == CPopulation_m_AllRandomPedsThisType) {
        m_nField8B0 = 9;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001ed840);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CPed::RemoveFromVehicle() {
    if (IsPedInVehicle() != 0 && m_pMyVehicle != NULL) {
        u16 door = m_vehDoor;
        u8 doorBit = 0;
        switch (door) {
            case 8: doorBit = 4; break;
            case 10: doorBit = 1; break;
            case 0xB: doorBit = 2; break;
            case 9: doorBit = 8; break;
        }
        if (m_pMyVehicle->m_pDriver == this) {
            if (m_nPedState == 0x37) {
                SetPedState(1);
            }
            m_pMyVehicle->SetDriver(NULL);
        } else {
            for (s32 i = 0; i < (s32)m_pMyVehicle->m_nMaxPassengers; i++) {
                CPed* pass = m_pMyVehicle->GetPassenger(i);
                if (pass == this) {
                    if (m_pMyVehicle->GetPassenger(i)->m_nPedState == 0x37) {
                        m_pMyVehicle->GetPassenger(i)->SetPedState(1);
                    }
                    m_pMyVehicle->SetPassenger(i, NULL);
                }
            }
        }
        s32 state = m_nPedState;
        if (state == 0x3F || state == 0x3C) {
            m_pMyVehicle->m_nDoorOpenFlags &= ~doorBit;
        }
        switch (m_objective) {
            case 0x11:
            case 0x12:
                QuitEnteringCar();
                break;
        }
        SetInVehicle(0);
        SetMyVehicle(NULL);
        SetPedState(0);
    } else {
        s32 state = m_nPedState;
        if (state == 0x3D || state == 0x3B) {
            QuitEnteringCar();
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001ee730);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CPed::DestroyPed(s32 in_chrg) {
    m_vtable = &D_004900C8;
    CPedHostInfo* host = static_cast<CPedHostInfo*>(FUN_001d0180());
    host->SetPed(this);
    if (m_pTrackedEntity != NULL) {
        m_pTrackedEntity->CleanUpOldReference(&m_pTrackedEntity);
    }
    RemoveFromVehicle();
    CWorld_Remove(this, 1);
    if (m_attractor != NULL) {
        CPedAttractorManager_DeRegisterPed(GetPedAttractorManager(), this, m_attractor, 1);
    }
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    CRadar_ClearBlipForEntity(gRadar, 2, CPool_GetPedIndex(ms_pPedPool, this));
    if (m_pFire != NULL) {
        m_pFire->Extinguish();
    }
    CPed_ClearWeapons(this);
    if ((m_nPedFlags & 0x40000ULL) != 0) {
        D_004CD31C--;
    }
    if ((m_nPedFlags & 0x200000ULL) != 0) {
        D_0048800C--;
    }
    CPopulation_UpdatePedCount(m_nPedType, 1);
    if (m_pTargetEntity != NULL) {
        m_pTargetEntity->CleanUpOldReference(&m_pTargetEntity);
    }
    SetPedRefEntity3AC(this, 0);
    FUN_002fa410(&DMAudio, m_audioEntityId);
    Audio_SetMissionAudioObject(&DMAudio, this);
    if (CharCreatedBy == 2) {
        CleanUpThisPed(this, 1, 0);
        u32 idx = CPool_GetPedIndex(ms_pPedPool, this);
        if (IsEntityInCleanupList(&CTheScripts_MissionCleanUp, idx, 2) != 0) {
            CMissionCleanup_RemoveEntityFromList(&CTheScripts_MissionCleanUp, idx, 2, 0, 1);
        }
    }
    FUN_00186988(&m_sub8EC, 2);
    if (m_pArrayBegin != NULL) {
        u32 bytes = (u32)(m_pArrayCap - m_pArrayBegin);
        if ((bytes & ~3U) < 0x101) {
            StlPoolFree(m_pArrayBegin);
        } else {
            FreeMemory(m_pArrayBegin);
        }
    }
    if ((m_nMatrixFlags4D8 & 1ULL) != 0 && m_pMatrix4D0 != NULL) {
        DestroyRwMatrix(m_pMatrix4D0);
    }
    FUN_0017ab10(&m_pathFind, 2);
    if ((m_nAnimMatrixFlags & 1ULL) != 0 && m_pAnimMatrix != NULL) {
        DestroyRwMatrix(m_pAnimMatrix);
    }
    CPhysical::Destroy(0);
    if ((in_chrg & 1) != 0) {
        FUN_001eec70(this);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001ee918);
#endif

extern "C" {

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3
extern "C++" {
void* CPed::AllocFromPool(void) {
    return FUN_004767b0(ms_pPedPool);
}
}
#else
void* FUN_001eec40(void) {
    return FUN_004767b0(ms_pPedPool);
}
#endif

asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped", func_001EEC68);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3
extern "C++" {
void CPed::FreeToPool(void* ptr) {
    FUN_00476850(ms_pPedPool, ptr);
}
}
#else
void FUN_001eec70(void* ptr) {
    FUN_00476850(ms_pPedPool, ptr);
}
#endif

asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped", func_001EEC98);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C++" {
void CPed::SetModelIndex(u32 modelIndex) {
    CEntity::SetModelIndex(modelIndex);
    RpAnimBlendClumpInit(m_pRwObject);
    FUN_00178358(m_pRwObject, m_pFrames);
    s16 modelIdx = m_nModelIndex;
    CPedModelInfo* modelInfo =
        static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(modelIdx));
    CPedModelInfo* rawModelInfo =
        static_cast<CPedModelInfo*>(CModelInfo::ms_modelInfoPtrs[modelIdx]);
    if (rawModelInfo->m_pColModel != reinterpret_cast<void*>(gWeaponModels + 0x60)) {
        CPedModelInfo* infoToUpdate =
            (modelIdx < CModelInfo::ms_numModelInfos) ? rawModelInfo : NULL;
        infoToUpdate->m_pColModel = reinterpret_cast<void*>(gWeaponModels + 0x60);
        infoToUpdate->m_bOwnsColModel = 0;
    }
    m_animGroup = modelInfo->m_animGroup;
    FUN_001eedf0(reinterpret_cast<u8*>(this), modelInfo->m_pedStatType);
    CPed_RestoreHeadingRate(this);
    CPed_AddAnimation(this, m_pRwObject, m_animGroup, 6);
    if (FUN_001f0c48(reinterpret_cast<u8*>(this)) == 0) {
        m_pedIK.m_nFlags |= 2;
    }
    CRpClumpAnimPlugin* clump = reinterpret_cast<CRpClumpAnimPlugin*>(m_pRwObject);
    clump->m_pAnimData->m_pVelocity2d = &m_vecAnimMoveDelta;
    if (modelInfo->m_hitColModel == NULL) {
        CreatePedHitColModel(modelInfo, m_pRwObject);
    }
    m_sub8EC.m_nVariation1 = static_cast<s8>(FUN_00329330(modelInfo, m_aPedColors));
    m_sub8EC.m_nVariation2 = -1;
    UpdateRpHAnim();
}
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001eeca0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3
extern "C++" {
void CPed::SetPedStats(s32 pedStatType) {
    bool changed = false;
    if (::IsPedPlayer(this) == 0 && m_pedStats != NULL) {
        s32 g1 = FUN_00179530(gAnimGroups, pedStatType);
        s32 g2 = FUN_00179530(gAnimGroups, m_pedStats->m_ePedStatType);
        changed = (g1 != g2);
    }
    m_pedStats = reinterpret_cast<CPedStats*>(CPedStats_ms_apPedStats[pedStatType]);
    if (changed) {
        FrontendWidgetAnim_ResetCategory(&m_sub7E0, this);
    }
}
}
#else
void FUN_001eedf0(u8* ped, s32 animGroup) {
    bool changed = false;
    if (::IsPedPlayer(ped) == 0 && *(s32*)(ped + 0x554) != 0) {
        s32 g1 = FUN_00179530(gAnimGroups, animGroup);
        s32 g2 = FUN_00179530(gAnimGroups, **(s32**)(ped + 0x554));
        changed = (g1 != g2);
    }
    *(s32*)(ped + 0x554) = CPedStats_ms_apPedStats[animGroup];
    if (changed) {
        FrontendWidgetAnim_ResetCategory(ped + 0x7E0, ped);
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3
extern "C++" {
void CPed::UpdateEntityState() {
    FUN_003c2d98(this);
}
}
#else
void FUN_001eee98(void* ped) {
    FUN_003c2d98(ped);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C++" {
void CPed::BuildPedLists() {
    f32 maxDist = (f32)D_004883AE * 30.0f;
    f32 scanR = (f32)D_004883AE * 20.0f;
    f32 maxDistSq = maxDist * maxDist;
    if ((((u32)m_nRandomSeed + m_FrameCounter) & 0xF) == 0) {
        CPedModelInfo* modelInfo =
            static_cast<CPedModelInfo*>(CModelInfo::ms_modelInfoPtrs[m_nModelIndex]);
        CColModel* colModel = static_cast<CColModel*>(modelInfo->m_pColModel);
        const CVector& boundCenter = colModel->m_boundSphere.m_vecCenter;
        f32 bx = boundCenter.x;
        f32 by = boundCenter.y;
        f32 bz = boundCenter.z;
        f32 cx = m_matrix.right.x * bx + m_matrix.up.x * by +
                 m_matrix.at.x * bz + m_matrix.pos.x;
        f32 cy = m_matrix.right.y * bx + m_matrix.up.y * by +
                 m_matrix.at.y * bz + m_matrix.pos.y;
        CVectorPad pos;
        pos.x = cx;
        pos.y = cy;
        pos.z = m_matrix.right.z * bx + m_matrix.up.z * by +
                m_matrix.at.z * bz + m_matrix.pos.z;
        CRect_Ctor(&pos);

        s32 x1 = CWorld::GetSectorIndexX(cx - scanR);
        s32 x2 = CWorld::GetSectorIndexX(cx + scanR);
        s32 y1 = CWorld::GetSectorIndexY(cy - scanR);
        s32 y2 = CWorld::GetSectorIndexY(cy + scanR);
        if (x1 < 0) x1 = 0;
        if (x2 >= 50) x2 = 49;
        if (y1 < 0) y1 = 0;
        if (y2 >= 50) y2 = 49;

        CPed* pedList[72];
        CPed* vehList[80];
        s32 numPeds = 0;
        s32 deadCount = 0;
        for (s32 y = y1; y <= y2; y++) {
            for (s32 x = x1; x <= x2; x++) {
                CSector* sector = CWorld::GetSector(x, y);
                CPtrNodeDoubleLink* node = sector->m_peds.m_pNode;
                while (node != NULL) {
                    CPed* other = static_cast<CPed*>(node->pItem);
                    if (other != this) {
                        bool ok = (other->IsInVehicle() == 0);
                        if (!ok && other->m_pMyVehicle != NULL &&
                            other->m_pMyVehicle->m_vehType == 6) {
                            ok = true;
                        }
                        if (ok) {
                            f32 dx = other->m_matrix.pos.x - m_matrix.pos.x;
                            f32 dy = other->m_matrix.pos.y - m_matrix.pos.y;
                            if (dx * dx + dy * dy < maxDistSq) {
                                if (other->m_nPedState == 0x3A) {
                                    if (deadCount <= 3) {
                                        deadCount++;
                                        pedList[numPeds++] = other;
                                    }
                                } else {
                                    pedList[numPeds++] = other;
                                }
                            }
                        }
                    }
                    node = node->pPrev;
                }
            }
        }
        pedList[numPeds] = NULL;
        SortPeds(pedList, 0, numPeds - 1);
        m_nNumNearPeds = 0;
        for (s32 i = 0; i < numPeds && i < 10; i++) {
            m_apNearPeds[i] = pedList[i];
            m_nNumNearPeds = i + 1;
        }
        for (s32 i = m_nNumNearPeds; i < 10; i++) {
            m_apNearPeds[i] = NULL;
        }
        SortPeds(vehList, 0, -1);
        m_nNumNearObjects = 0;
        for (s32 i = m_nNumNearObjects; i < 10; i++) {
            m_apNearObjects[i] = NULL;
        }
    }
    for (s32 i = 0; i < 10; ) {
        CPed* p = m_apNearPeds[i];
        bool remove = false;
        if (p != NULL) {
            if (FUN_0020c400(p) == 0) {
                remove = true;
            } else {
                f32 dx = m_matrix.pos.x - p->m_matrix.pos.x;
                f32 dy = m_matrix.pos.y - p->m_matrix.pos.y;
                if (maxDistSq < dx * dx + dy * dy) {
                    remove = true;
                }
            }
        }
        if (remove) {
            for (s32 j = i; j < 9; j++) {
                m_apNearPeds[j] = m_apNearPeds[j + 1];
            }
            m_apNearPeds[9] = NULL;
            m_nNumNearPeds--;
        } else {
            i++;
        }
    }
}
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001eeeb8);
#endif

s32 FUN_001ef590(u8* ped, u8* target, s32 checkBuildingsOnly);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3
extern "C++" {
bool CPed::OurPedCanSeeThisOne(CEntity* target, s32 checkBuildingsOnly) {
    f32 dx = target->m_matrix.pos.x - m_matrix.pos.x;
    f32 dy = target->m_matrix.pos.y - m_matrix.pos.y;
    if ((0.0f <= m_matrix.up.x * dx + m_matrix.up.y * dy || CanPedDriveBy(this) != 0) &&
        dx * dx + dy * dy < 1600.0f) {
        return IsLineOfSightClearTo(target, checkBuildingsOnly);
    }
    return false;
}
}
#else
s32 FUN_001ef4c0(u8* ped, u8* target, s32 checkBuildingsOnly) {
    struct { f32 x, y; } d;
    d.x = *(f32*)(target + 0x30) - *(f32*)(ped + 0x30);
    d.y = *(f32*)(target + 0x34) - *(f32*)(ped + 0x34);
    if ((0.0f <= *(f32*)(ped + 0x10) * d.x + *(f32*)(ped + 0x14) * d.y || CanPedDriveBy(ped) != 0) &&
        d.x * d.x + d.y * d.y < 1600.0f) {
        return FUN_001ef590(ped, target, checkBuildingsOnly);
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C++" {
bool CPed::IsLineOfSightClearTo(CEntity* target, s32 checkBuildingsOnly) {
    CColPoint colPoint;
    CVectorPad start;
    CVectorPad end;
    CEntity* hitEnt = NULL;

    start.x = m_matrix.pos.x;
    start.y = m_matrix.pos.y;
    start.z = m_matrix.pos.z + 1.0f;
    start.pad = m_matrix.pos.pad;

    end.x = target->m_matrix.pos.x;
    end.y = target->m_matrix.pos.y;
    end.z = target->m_matrix.pos.z + 1.0f;
    end.pad = target->m_matrix.pos.pad;

    if (checkBuildingsOnly != 0) {
        if (CWorld_ProcessLineOfSight(&start, &end, &colPoint, &hitEnt,
                         1, 0, 0, 1, 0, 0, 0, 0) != 0 &&
            hitEnt != target) {
            return false;
        }
    } else {
        if (CWorld_ProcessLineOfSight(&start, &end, &colPoint, &hitEnt,
                         1, 1, 0, 0, 0, 0, 0, 0) != 0 &&
            hitEnt != m_pMyVehicle) {
            return false;
        }
    }
    return true;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001ef590);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C++" {
void CPed::SortPeds(CPed** list, s32 left, s32 right) {
    if (left < right) {
        CPed* pivot = list[(left + right) / 2];
        f32 pdx = m_matrix.pos.x - pivot->m_matrix.pos.x;
        f32 pdy = m_matrix.pos.y - pivot->m_matrix.pos.y;
        f32 pdz = m_matrix.pos.z - pivot->m_matrix.pos.z;
        f32 pDist = CVectorSqrt(pdx * pdx + pdy * pdy + pdz * pdz);
        s32 i = left;
        s32 j = right;
        do {
            while (i < right) {
                CPed* e = list[i];
                f32 dx = m_matrix.pos.x - e->m_matrix.pos.x;
                f32 dy = m_matrix.pos.y - e->m_matrix.pos.y;
                f32 dz = m_matrix.pos.z - e->m_matrix.pos.z;
                if (pDist <= CVectorSqrt(dx * dx + dy * dy + dz * dz)) break;
                i++;
            }
            while (left < j) {
                CPed* e = list[j];
                f32 dx = m_matrix.pos.x - e->m_matrix.pos.x;
                f32 dy = m_matrix.pos.y - e->m_matrix.pos.y;
                f32 dz = m_matrix.pos.z - e->m_matrix.pos.z;
                if (CVectorSqrt(dx * dx + dy * dy + dz * dz) <= pDist) break;
                j--;
            }
            if (j < i) break;
            CPed* tmp = list[i];
            list[i] = list[j];
            list[j] = tmp;
            i++;
            j--;
        } while (i <= j);
        SortPeds(list, left, j);
        SortPeds(list, i, right);
    }
}
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001ef6c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3
extern "C++" {
void CPed::SetMoveState(s32 state) {
    m_nMoveState = state;
}
}
#else
void FUN_001ef918(u8* ped, s32 state) {
    *(s32*)(ped + 0x8D4) = state;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3
extern "C++" {
void CPed::SetPrevMoveState(s32 state) {
    m_nPrevMoveState = state;
}
}
#else
void FUN_001ef920(u8* ped, s32 state) {
    *(s32*)(ped + 0x8DC) = state;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3
extern "C++" {
void CPed::SetStoredMoveState(s32 state) {
    m_nStoredMoveState = state;
}
}
#else
void FUN_001ef928(u8* ped, s32 state) {
    *(s32*)(ped + 0x8D8) = state;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C++" {
CAnimBlendAssociation* CPed::BlendMoveIdleAnim(
    f32 blendDelta, CAnimBlendAssociation* animAssoc, s32 groupId) {
    void* clump = m_pRwObject;
    CAnimBlendAssociation* a =
        static_cast<CAnimBlendAssociation*>(RpAnimBlendClumpGetAssociation(clump, 6));
    if ((a == NULL &&
         (a = static_cast<CAnimBlendAssociation*>(RpAnimBlendClumpGetAssociation(clump, 0xFA))) == NULL &&
         (a = static_cast<CAnimBlendAssociation*>(RpAnimBlendClumpGetAssociation(clump, 0x2C))) == NULL) ||
        a->m_fBlendDelta <= 0.0f) {
        if (animAssoc != NULL) {
            animAssoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
        }
        s32 animId;
        s32 grp = groupId;
        if (m_nPedState == 0x11) {
            grp = 0;
            animId = 0x2C;
        } else if (m_bIsInWater) {
            grp = 0x3C;
            animId = 0xFA;
        } else {
            animId = 6;
        }
        return static_cast<CAnimBlendAssociation*>(
            CPed_BlendAnimation(blendDelta, this, clump, grp, animId));
    }
    return animAssoc;
}
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001ef930);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C++" {
void CPed::ProcessMoveAnim(CAnimBlendAssociation* excludeAssoc) {
    if (m_nStoredMoveState == m_nMoveState) return;
    if (::IsPedInControl(this) == 0) return;
    if (m_nMoveState == 0) {
        SetStoredMoveState(0);
        return;
    }
    if (m_nPedState == 0x11) return;
    if (m_attachedTo != NULL &&
        FUN_001f4998(reinterpret_cast<u8*>(this),
                     reinterpret_cast<u32*>(excludeAssoc))) {
        return;
    }

    s32 groupId = m_animGroup;
    if ((m_nPedFlags & 0x10000000000000ULL) == 0 &&
        m_leader != NULL && m_leader->IsPlayer() != 0) {
        groupId = 0x1E;
    }
    void* clump = m_pRwObject;
    CAnimBlendAssociation* a = CPed_GetAnimAssociation(this, clump, 0xD9);
    if (a != NULL && BlendMoveIdleAnim(8.0f, a, groupId) != NULL) return;
    a = CPed_GetAnimAssociation(this, clump, 0xC);
    if (a != NULL) {
        if (!m_bIsInWater &&
            (m_nWaitState == 0xC || m_nWaitState == 0x14)) {
            return;
        }
        if (BlendMoveIdleAnim(4.0f, a, groupId) != NULL) return;
    }

    SetStoredMoveState(m_nMoveState);
    if (m_nMoveState == 2 || m_nMoveState == 6 ||
        m_nMoveState == 4 || m_nMoveState == 5) {
        CAnimBlendAssociation* assoc = static_cast<CAnimBlendAssociation*>(
            RpAnimBlendClumpGetFirstAssociation(m_pRwObject, 0x10));
        while (assoc != NULL) {
            u32 flags = assoc->m_nFlags;
            if ((flags & ASSOC_FADEOUTWHENDONE) == 0 && (flags & 0x40000) == 0) {
                assoc->m_fBlendDelta = -2.0f;
                assoc->m_nFlags = flags | ASSOC_DELETEFADEDOUT;
            }
            assoc = static_cast<CAnimBlendAssociation*>(
                RpAnimBlendGetNextAssociation(assoc, 0x10));
        }
        CPed_ClearAimFlag(reinterpret_cast<u8*>(this));
        CPed_ClearLookFlag(reinterpret_cast<u8*>(this));
    }

    CAnimBlendAssociation* newAssoc = NULL;
    s32 ms = m_nMoveState;
    void* cl = m_pRwObject;
    switch (ms) {
        case 1:
            newAssoc = static_cast<CAnimBlendAssociation*>(
                CPed_BlendAnimation(4.0f, this, cl, groupId, 6));
            break;
        case 2:
            newAssoc = static_cast<CAnimBlendAssociation*>(
                CPed_BlendAnimation(1.0f, this, cl, groupId, 2));
            break;
        case 4:
            newAssoc = static_cast<CAnimBlendAssociation*>(
                CPed_BlendAnimation((m_nPedState == 9) ? 3.0f : 1.0f,
                             this, cl, groupId, 4));
            break;
        case 5:
            newAssoc = static_cast<CAnimBlendAssociation*>(
                CPed_BlendAnimation(1.0f, this, cl, groupId, 5));
            break;
        case 6:
            newAssoc = static_cast<CAnimBlendAssociation*>(
                CPed_BlendAnimation(1.0f, this, cl, groupId, 3));
            break;
        default:
            break;
    }
    if (newAssoc == NULL) return;

    if (m_leader != NULL) {
        CAnimBlendAssociation* la = CPed_GetAnimAssociation(this, m_leader->m_pRwObject, 2);
        if (la == NULL) la = CPed_GetAnimAssociation(this, m_leader->m_pRwObject, 3);
        if (la == NULL) la = CPed_GetAnimAssociation(this, m_leader->m_pRwObject, 4);
        if (la == NULL) la = CPed_GetAnimAssociation(this, m_leader->m_pRwObject, 5);
        if (la != NULL) {
            newAssoc->m_fSpeed = la->m_fSpeed;
            return;
        }
    }
    if (CharCreatedBy == 2) {
        newAssoc->m_fSpeed = 1.0f;
    } else {
        u32 seed = (u32)(m_nFlags >> 32);
        newAssoc->m_fSpeed =
            1.2f - (f32)((seed >> 22) & 0xFF) * 1.8626452e-10f;
    }
}
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001efa58);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3
extern "C++" {
CAnimBlendAssociation* CPed::GetMoveAnim() {
    CAnimBlendAssociation* assoc = CPed_GetAnimAssociation(this, m_pRwObject, 2);
    if (assoc == NULL) assoc = CPed_GetAnimAssociation(this, m_pRwObject, 3);
    if (assoc == NULL) assoc = CPed_GetAnimAssociation(this, m_pRwObject, 4);
    if (assoc == NULL) assoc = CPed_GetAnimAssociation(this, m_pRwObject, 5);
    return assoc;
}
}
#else
void* FUN_001efe90(u8* ped) {
    void* res = (void*)CPed_GetAnimAssociation(ped, *(void**)(ped + 0x50), 2);
    if (res == NULL) res = (void*)CPed_GetAnimAssociation(ped, *(void**)(ped + 0x50), 3);
    if (res == NULL) res = (void*)CPed_GetAnimAssociation(ped, *(void**)(ped + 0x50), 4);
    if (res == NULL) res = (void*)CPed_GetAnimAssociation(ped, *(void**)(ped + 0x50), 5);
    return res;
}
#endif

#ifdef NON_MATCHING
extern "C++" {
void CPed::StopNonPartialAnims() {
    CAnimBlendAssociation* assoc =
        static_cast<CAnimBlendAssociation*>(AnimPlugin_GetAnimDataFirstWord(m_pRwObject));
    while (assoc != NULL) {
        if ((assoc->m_nFlags & ASSOC_PARTIAL) == 0) {
            assoc->m_nFlags &= ~ASSOC_RUNNING;
        }
        assoc = assoc->m_pNext;
    }
}
}
#else
void FUN_001eff08(u8* ped) {
    u32* assoc = (u32*)AnimPlugin_GetAnimDataFirstWord(*(void**)(ped + 0x50));
    while (assoc != NULL) {
        s32 flags = assoc[2];
        if ((flags & 0x10) == 0) {
            assoc[2] = flags & ~1;
        }
        assoc = (u32*)*assoc;
    }
}
#endif

#ifdef NON_MATCHING
extern "C++" {
void CPed::RestartNonPartialAnims() {
    CAnimBlendAssociation* assoc =
        static_cast<CAnimBlendAssociation*>(AnimPlugin_GetAnimDataFirstWord(m_pRwObject));
    while (assoc != NULL) {
        if ((assoc->m_nFlags & ASSOC_PARTIAL) == 0) {
            assoc->m_nFlags |= ASSOC_RUNNING;
        }
        assoc = assoc->m_pNext;
    }
}
}
#else
void FUN_001eff60(u8* ped) {
    u32* assoc = (u32*)AnimPlugin_GetAnimDataFirstWord(*(void**)(ped + 0x50));
    while (assoc != NULL) {
        u32 flags = assoc[2];
        if ((flags & 0x10) == 0) {
            assoc[2] = flags | 1;
        }
        assoc = (u32*)*assoc;
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C++" {
u32 CPed::ScanForThreats() {
    f32 bestDist = 60.0f;
    u32 flags = m_fearFlags;
    CVector2D eventPos;
    eventPos.x = m_matrix.pos.x;
    eventPos.y = m_matrix.pos.y;
    if ((flags & 0x800000) != 0 && FUN_0020bfa0(this, &eventPos) != 0) {
        SetPedEventOrThreat(this, &eventPos);
        return 0x800000;
    }
    if ((flags & 0x100000) != 0 && CanPedDriveBy(this) == 0) {
        CPed* shooter = static_cast<CPed*>(FUN_0020c198(this));
        if (shooter != NULL) {
            s32 pedType = m_nPedType;
            if (pedType != shooter->m_nPedType || pedType == 4 || pedType == 5) {
                if (CPed_IsGangMember(this) == 0) {
                    SetPedLookTargetEntity(this, shooter);
                    return 0x100000;
                }
                u32 shooterFlag = CPedType_ms_apPedType[shooter->m_nPedType][0];
                if ((flags & shooterFlag) != 0 || m_nPedType == 0xB) {
                    SetPedLookTargetEntity(this, shooter);
                    return shooterFlag;
                }
            }
        }
    }
    if ((flags & 0x2000000) != 0 && CharCreatedBy != 2) {
        CPed* deadPed = static_cast<CPed*>(FUN_0020c258(this));
        if (deadPed != NULL) {
            f32 dx = deadPed->m_matrix.pos.x - m_matrix.pos.x;
            f32 dy = deadPed->m_matrix.pos.y - m_matrix.pos.y;
            f32 dz = deadPed->m_matrix.pos.z - m_matrix.pos.z;
            if (dx * dx + dy * dy + dz * dz < 400.0f) {
                m_pThreatEntity = deadPed;
                CEntity_RegisterReference(deadPed, &m_pThreatEntity);
                return 0x2000000;
            }
        }
    }
    CPed* bestPed = NULL;
    u32 bestFlag = 0;
    bool foundVisible = false;
    bool foundGun = false;
    f32 bestGunDist = 60.0f;
    if (CanPedDriveBy(this) != 0 ||
        ((((u32)(m_nFlags >> 0x36)) + m_FrameCounter) & 4) != 0) {
        for (s32 i = 0; i < (s32)m_nNumNearPeds; i++) {
            CPed* other = m_apNearPeds[i];
            if (CharCreatedBy == 1 && other->CharCreatedBy == 2 && ::IsPedPlayer(other) == 0) {
                continue;
            }
            bool isAttacker = (other == m_pAttackEntity);
            u32 otherFlag = CPedType_ms_apPedType[other->m_nPedType][0];
            if (((flags & otherFlag) == 0 || other->m_fHealth <= 0.0f) &&
                (!isAttacker || other == NULL)) {
                continue;
            }
            f32 dx = other->m_matrix.pos.x - m_matrix.pos.x;
            f32 dy = other->m_matrix.pos.y - m_matrix.pos.y;
            CEntity* attached = m_attachedTo;
            if (attached != NULL && m_attachRotStep > 0.0f && m_attachRotStep <= 180.0f) {
                f32 fx = 0.0f, fy = 0.0f;
                u16 dir = m_attachType;
                if (dir == 0) {
                    fx = attached->m_matrix.up.x;
                    fy = attached->m_matrix.up.y;
                } else if (dir == 1) {
                    fx = -attached->m_matrix.right.x;
                    fy = -attached->m_matrix.right.y;
                } else if (dir == 2) {
                    fx = -attached->m_matrix.up.x;
                    fy = -attached->m_matrix.up.y;
                } else if (dir == 3) {
                    fx = attached->m_matrix.right.x;
                    fy = attached->m_matrix.right.y;
                }
                f32 a1 = CVectorAtan2(-fx, fy);
                f32 a2 = CVectorAtan2(-dx, dy);
                f32 ad = NormaliseAngle(a1 - a2);
                if (ad > m_attachRotStep || ad < -m_attachRotStep) {
                    continue;
                }
            }
            if (CPed_OurPedCanSeeThisOne(reinterpret_cast<u8*>(this), reinterpret_cast<u8*>(other),
                             (s32)((m_nPedFlags >> 0x27) & 1)) != 0) {
                if (isAttacker && other != NULL) {
                    bestPed = other;
                    bestFlag = 0x4000000;
                    break;
                }
                if (other->m_nPedState == 0x10) {
                    if (other->m_pedInObjective == this) {
                        f32 d2 = dx * dx + dy * dy;
                        if (d2 < bestGunDist * bestGunDist) {
                            bestDist = sqrtf(d2);
                            foundVisible = true;
                            bestGunDist = bestDist;
                            bestFlag = otherFlag;
                            bestPed = other;
                        }
                    }
                } else {
                    f32 d2 = dx * dx + dy * dy;
                    if (d2 < bestDist * bestDist && !foundVisible) {
                        bestDist = sqrtf(d2);
                        bestFlag = otherFlag;
                        bestPed = other;
                    }
                }
            } else if (!foundVisible && other->m_nPedState == 0x10) {
                CColPoint colPoint;
                CEntity* hitEnt = NULL;
                if (CWorld_ProcessLineOfSight(&m_matrix.pos, &other->m_matrix.pos, &colPoint, &hitEnt,
                                 1, 1, 0, (s32)((m_nPedFlags >> 0x27) & 1),
                                 0, 0, 0, 0) == 0) {
                    if (other->m_pedInObjective == this) {
                        f32 d2 = dx * dx + dy * dy;
                        if (d2 < bestGunDist * bestGunDist) {
                            bestDist = sqrtf(d2);
                            foundGun = true;
                            bestGunDist = bestDist;
                            bestFlag = otherFlag;
                            bestPed = other;
                        }
                    } else if (CWeapon_IsTypeMelee(other->GetWeapon()) == 0) {
                        if (foundGun) break;
                        f32 d2 = dx * dx + dy * dy;
                        if (d2 < bestDist * bestDist) {
                            bestDist = sqrtf(d2);
                            foundGun = true;
                            bestFlag = otherFlag;
                            bestPed = other;
                        }
                    }
                }
            }
        }
    }
    if (bestPed == NULL || m_pAttackEntity != NULL) {
        CVectorPad pos;
        pos.x = m_matrix.pos.x;
        pos.y = m_matrix.pos.y;
        pos.z = m_matrix.pos.z;
        pos.pad = m_matrix.pos.pad;
        s16 count = 0;
        CVehicle* vehicles[8];
        CWorld_FindObjectsInRange(20.0f, &pos, 1, &count, 6, vehicles, 0, 1, 0);
        for (s32 i = 0; i < (s32)count; i++) {
            CVehicle* veh = vehicles[i];
            if (m_pAttackEntity != NULL && m_pAttackEntity == veh) {
                SetPedLookTargetEntity(this, veh);
                return 0x4000000;
            }
            for (s32 j = 0; j < (s32)veh->m_nMaxPassengers + 1; j++) {
                CPed* occupant = (j == 0) ? static_cast<CPed*>(veh->m_pDriver)
                                          : veh->GetPassenger(j - 1);
                if (occupant == NULL) break;
                if (bestPed != NULL) break;
                bool isAttacker = (occupant == m_pAttackEntity);
                u32 occupantFlag = CPedType_ms_apPedType[occupant->m_nPedType][0];
                if (((flags & occupantFlag) != 0 && occupant->m_fHealth > 0.0f) ||
                    isAttacker) {
                    if (CPed_OurPedCanSeeThisOne(reinterpret_cast<u8*>(this),
                                     reinterpret_cast<u8*>(occupant), 1) != 0) {
                        if (isAttacker) {
                            SetPedLookTargetEntity(this, occupant);
                            return 0x4000000;
                        }
                        f32 dx = veh->m_matrix.pos.x - m_matrix.pos.x;
                        f32 dy = veh->m_matrix.pos.y - m_matrix.pos.y;
                        f32 d2 = dx * dx + dy * dy;
                        if (d2 < bestDist * bestDist) {
                            bestDist = sqrtf(d2);
                            bestPed = occupant;
                            bestFlag = occupantFlag;
                        }
                    }
                }
            }
        }
    }
    SetPedLookTargetEntity(this, bestPed);
    return bestFlag;
}
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001effb0);
#endif

#ifdef NON_MATCHING
extern "C++" {
void CPed::CheckForThreats() {
    if (m_nThreatFlags != 0) {
        return;
    }
    SetPedLookTargetEntity(this, NULL);
    m_pThreatEntity = NULL;
    u32 threat = FUN_001effb0(reinterpret_cast<u8*>(this));
    m_nThreatFlags = threat;
    if (threat != 0) {
        if (GetThreatEntity(this) == 0 && m_pThreatEntity == NULL) {
            m_nThreatFlags = 0;
            m_nThreatCheckTimer = 0;
        } else {
            m_nThreatCheckTimer = m_snTimeInMilliseconds + m_nThreatCheckInterval;
        }
    } else {
        m_nThreatCheckTimer = 0;
    }
}
}
#else
void FUN_001f0b28(u8* ped) {
    if (*(s32*)(ped + 0x76C) == 0) {
        SetPedLookTargetEntity(ped, NULL);
        *(s32*)(ped + 0x2B4) = 0;
        s32 threat = FUN_001effb0(ped);
        *(s32*)(ped + 0x76C) = threat;
        if (threat != 0) {
            if (GetThreatEntity(ped) == 0 && *(s32*)(ped + 0x2B4) == 0) {
                *(s32*)(ped + 0x76C) = 0;
                *(u32*)(ped + 0x770) = 0;
            } else {
                *(u32*)(ped + 0x770) = m_snTimeInMilliseconds + *(s32*)(ped + 0x774);
            }
        } else {
            *(u32*)(ped + 0x770) = 0;
        }
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C++" {
void CPed::ClearInvalidThreat() {
    if (GetThreatEntity(this) != 0) {
        if (FUN_003c4fe8(GetThreatEntity(this)) == 0) {
            m_nThreatFlags = 0;
            SetPedLookTargetEntity(this, NULL);
        }
    }
    if (m_pThreatEntity != NULL && FUN_003c4fe8(reinterpret_cast<s32>(m_pThreatEntity)) == 0) {
        m_nThreatFlags = 0;
        m_pThreatEntity = NULL;
    }
    if (GetThreatEntity(this) == 0 && m_pThreatEntity == NULL) {
        m_nThreatFlags = 0;
    }
}
}
#else
void FUN_001f0bb0(u8* ped) {
    if (GetThreatEntity(ped) != 0) {
        if (FUN_003c4fe8(GetThreatEntity(ped)) == 0) {
            *(s32*)(ped + 0x76C) = 0;
            SetPedLookTargetEntity(ped, NULL);
        }
    }
    if (*(s32*)(ped + 0x2B4) != 0 && FUN_003c4fe8(*(s32*)(ped + 0x2B4)) == 0) {
        *(s32*)(ped + 0x76C) = 0;
        *(s32*)(ped + 0x2B4) = 0;
    }
    if (GetThreatEntity(ped) == 0 && *(s32*)(ped + 0x2B4) == 0) {
        *(s32*)(ped + 0x76C) = 0;
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C++" {
s32 CPed::CanUseTorsoForLook() {
    if (m_nPedState == PED_DRIVING || m_nPedState == 0x3C || m_nPedState == PED_FIGHT ||
        bIsDucking != 0 ||
        m_animGroup == 0x2F || m_animGroup == 0x2C || m_animGroup == 0) {
        return 0;
    }
    return 1;
}
}
#else
s32 FUN_001f0c48(u8* ped) {
    s32 state = *(s32*)(ped + 0x8C4);
    if (state == 0x37 || state == 0x3C || state == 0x11 ||
        (*(u64*)(ped + 0x1C8) & 0x200000000000ULL) != 0 ||
        *(s32*)(ped + 0x308) == 0x2F || *(s32*)(ped + 0x308) == 0x2C || *(s32*)(ped + 0x308) == 0) {
        return 0;
    }
    return 1;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C++" {
void CPed::SetLookHeading(f32 heading, u64 run, s32 force, s32 forceDead) {
    if ((m_nPedState != PED_FIGHT || forceDead != 0) &&
        (m_nPedFlags0 & 0x40ULL) == 0 &&
        (m_lookTimer < m_snTimeInMilliseconds || force != 0)) {
        m_pLookTarget = NULL;
        m_lookTimer = 0;
        m_fLookDirection = heading;
        m_nPedFlags0 = (m_nPedFlags0 | 0x10ULL) & ~0x80ULL;
        m_nPedFlags0 = (m_nPedFlags0 & ~0x20ULL) | ((run & 1ULL) << 5);
        if (CanUseTorsoForLook() != 0) {
            m_pedIK.m_nFlags &= ~CPedIK::LOOKAROUND_HEAD_ONLY;
        }
    }
}
}
#else
void FUN_001f0cb0(f32 heading, u8* ped, u64 run, s32 force, s32 forceDead) {
    if ((*(s32*)(ped + 0x8C4) != 0x11 || forceDead != 0) &&
        (*(u64*)(ped + 0x1C8) & 0x40ULL) == 0 &&
        (*(u32*)(ped + 0x6C8) < m_snTimeInMilliseconds || force != 0)) {
        *(s32*)(ped + 0x6B4) = 0;
        *(u32*)(ped + 0x6C8) = 0;
        *(f32*)(ped + 0x6B8) = heading;
        *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) | 0x10ULL) & ~0x80ULL;
        *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) & ~0x20ULL) | ((run & 1ULL) << 5);
        if (FUN_001f0c48(ped) != 0) {
            u8* sub = ped + 0x330;
            *(s32*)(sub + 0x2C) &= ~2;
        }
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3
extern "C++" {
void CPed::SetLookFlag(CEntity* target, u64 keepTryingToLook, s32 cancelPrevious, s32 forceDead) {
    if ((m_nPedState != PED_FIGHT || forceDead != 0) &&
        (m_nPedFlags0 & 0x40ULL) == 0 &&
        (m_lookTimer < m_snTimeInMilliseconds || cancelPrevious != 0)) {
        m_nPedFlags0 = (m_nPedFlags0 | 0x10ULL) & ~0x80ULL;
        m_pLookTarget = target;
        CEntity_RegisterReference(target, &m_pLookTarget);
        m_lookTimer = 0;
        m_fLookDirection = 999999.0f;
        m_nPedFlags0 = (m_nPedFlags0 & ~0x20ULL) | ((keepTryingToLook & 1ULL) << 5);
        if (FUN_001f0c48(reinterpret_cast<u8*>(this)) != 0) {
            m_pedIK.m_nFlags &= ~CPedIK::LOOKAROUND_HEAD_ONLY;
        }
    }
}
}
#else
void FUN_001f0d68(u8* ped, void* target, u64 run, s32 force, s32 forceDead) {
    if ((*(s32*)(ped + 0x8C4) != 0x11 || forceDead != 0) &&
        (*(u64*)(ped + 0x1C8) & 0x40ULL) == 0 &&
        (*(u32*)(ped + 0x6C8) < m_snTimeInMilliseconds || force != 0)) {
        *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) | 0x10ULL) & ~0x80ULL;
        *(void**)(ped + 0x6B4) = target;
        CEntity_RegisterReference(target, ped + 0x6B4);
        *(u32*)(ped + 0x6C8) = 0;
        *(f32*)(ped + 0x6B8) = 999999.0f;
        *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) & ~0x20ULL) | ((run & 1ULL) << 5);
        if (FUN_001f0c48(ped) != 0) {
            u8* sub = ped + 0x330;
            *(s32*)(sub + 0x2C) &= ~2;
        }
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C++" {
void CPed::ClearLookFlag() {
    if ((m_nPedFlags0 & 0x50ULL) == 0x10ULL) {
        m_nPedFlags0 = (m_nPedFlags0 & ~0x10ULL) | 0x80ULL;
        m_nPedFlags &= ~0x100ULL;
        if (FUN_001f0c48(reinterpret_cast<u8*>(this)) != 0) {
            m_pedIK.m_nFlags &= ~2;
        }
        u32 timer;
        if (IsPedPlayer() != 0) {
            timer = m_snTimeInMilliseconds + 2000;
        } else {
            timer = m_snTimeInMilliseconds + 4000;
        }
        m_lookTimer = timer;
        if (m_nPedState == 3 || m_nPedState == 2) {
            FUN_00203ce8(this);
        }
    }
}
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f0e48);
#endif


#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C++" {
void CPed::MoveHeadToLook() {
    void* clump = m_pRwObject;
    if (CPed_GetAnimAssociation(this, clump, 0xAC) != 0 ||
        CPed_GetAnimAssociation(this, clump, 0xDA) != 0) {
        FUN_001f1258(reinterpret_cast<u8*>(this));
        return;
    }
    if (m_lookTimer == 0 || m_snTimeInMilliseconds <= m_lookTimer) {
        if (FUN_001f0c48(reinterpret_cast<u8*>(this)) == 0) {
            m_pedIK.m_nFlags |= 2;
        }
    } else {
        CPed_ClearLookFlag(reinterpret_cast<u8*>(this));
    }
    CEntity* target = m_pLookTarget;
    if (target == NULL) {
        if (m_fLookDirection == 999999.0f) {
            m_nPedFlags0 &= ~0x40ULL;
            CPed_ClearLookFlag(reinterpret_cast<u8*>(this));
            return;
        }
        if (LookInDirection(m_fLookDirection, 0.0f, &m_pedIK) == 0 &&
            (m_nPedFlags0 & 0x20ULL) == 0) {
            m_nPedFlags0 &= ~0x40ULL;
            CPed_ClearLookFlag(reinterpret_cast<u8*>(this));
        }
        return;
    }
    CVectorPad pos;
    if (target->IsPed()) {
        static_cast<CPed*>(target)->m_pedIK.GetComponentPosition(pos, 1);
    } else {
        pos = target->m_matrix.pos;
    }
    if (LookAtPosition(&m_pedIK, &pos) == 0) {
        if ((m_nPedFlags0 & 0x20ULL) == 0) {
            CPed_ClearLookFlag(reinterpret_cast<u8*>(this));
        }
        return;
    }
    if ((m_nPedFlags & 0x100ULL) == 0 ||
        (m_nPedFlags0 & 0x300ULL) != 0 ||
        m_nPedState == 0x24 ||
        999 < (s32)(m_lookTimer - m_snTimeInMilliseconds)) {
        return;
    }
    s32 animId = 0xAD;
    bool canTaunt = false;
    if (CWeapon_IsType2Handed(GetWeapon()) == 0) {
        canTaunt = (GetWeapon()->m_eWeaponType != 0x20);
    }
    if (IsPedPlayer() == 0) {
        if (canTaunt && (GetRandomNumber() & 1) != 0) {
            animId = 0x9E;
        }
    } else if (canTaunt) {
        CEntity* tauntTarget = m_pLookTarget;
        if (tauntTarget->IsPed()) {
            s8 temper = static_cast<CPedStats*>(m_pedStats)->m_temper;
            if (temper < '1') {
                animId = 0x9E;
            } else if (static_cast<CPed*>(tauntTarget)->m_nPedType != 6 && temper < '/') {
                animId = 0x38;
            }
        } else {
            s8 temper = static_cast<CPedStats*>(m_pedStats)->m_temper;
            if (!(temper < '2' && tauntTarget->m_nModelIndex != 0xCF)) {
                animId = 0x9E;
            }
        }
    }
    CAnimBlendAssociation* newAssoc = NULL;
    if (animId != 0xAD) {
        newAssoc = static_cast<CAnimBlendAssociation*>(
            CPed_BlendAnimation(4.0f, this, m_pRwObject, 0, animId));
    }
    if (newAssoc != NULL) {
        newAssoc->m_nFlags |= ASSOC_DELETEFADEDOUT | ASSOC_FADEOUTWHENDONE;
    }
    m_nPedFlags &= ~0x100ULL;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f0f08);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3
extern "C++" {
void CPed::RestoreHeadPosition() {
    if (RestoreLookAt(&m_pedIK) != 0) {
        m_nPedFlags0 &= ~0x80ULL;
    }
}

void CPed::SetAimFlag(f32 heading) {
    m_lookTimer = 0;
    m_pLookTarget = NULL;
    m_fLookDirection = heading;
    m_nPedFlags0 = (m_nPedFlags0 | 0x100ULL) & ~0x200ULL;
    CPed_SetTaskTargetEntity(this, NULL);
    if ((m_nPedFlags0 & 0x200000000000ULL) != 0) {
        m_pedIK.m_nFlags &= ~CPedIK::AIMS_WITH_ARM;
    }
    u8* wi = GetWeaponInfoForType(m_Weapons[m_nActiveWeaponSlot].m_eWeaponType);
    if ((u8)((*(u64*)wi >> 7) & 1) != 0) {
        m_pedIK.m_nFlags |= CPedIK::AIMS_WITH_ARM;
    } else {
        m_pedIK.m_nFlags &= ~CPedIK::AIMS_WITH_ARM;
    }
}
}
#else
void FUN_001f1258(u8* ped) {
    if (RestoreLookAt(ped + 0x330) != 0) {
        *(u64*)(ped + 0x1C8) &= ~0x80ULL;
    }
}

void FUN_001f1298(f32 heading, u8* ped) {
    *(u32*)(ped + 0x6C8) = 0;
    *(s32*)(ped + 0x6B4) = 0;
    *(f32*)(ped + 0x6B8) = heading;
    *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) | 0x100ULL) & ~0x200ULL;
    CPed_SetTaskTargetEntity(ped, NULL);
    if ((*(u64*)(ped + 0x1C8) & 0x200000000000ULL) != 0) {
        u8* sub = ped + 0x330;
        *(s32*)(sub + 0x2C) &= ~4;
    }
    u8* wi = GetWeaponInfoForType(*(s32*)(*(s8*)(ped + 0x789) * 0x1C + ped + 0x578));
    if ((u8)((*(u64*)wi >> 7) & 1) != 0) {
        u8* sub = ped + 0x330;
        *(s32*)(sub + 0x2C) |= 4;
    } else {
        u8* sub = ped + 0x330;
        *(s32*)(sub + 0x2C) &= ~4;
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C++" {
void CPed::SetAimFlag(CEntity* target) {
    m_nPedFlags0 = (m_nPedFlags0 | 0x100ULL) & ~0x200ULL;
    if (m_pLookTarget != NULL) {
        ::CleanUpOldReference(m_pLookTarget, &m_pLookTarget);
    }
    m_pLookTarget = target;
    CEntity_RegisterReference(target, &m_pLookTarget);
    CPed_SetTaskTargetEntity(this, target);
    m_lookTimer = 0;
}
}
#else
void FUN_001f1358(u8* ped, void* target) {
    *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) | 0x100ULL) & ~0x200ULL;
    if (*(void**)(ped + 0x6B4) != NULL) {
        ::CleanUpOldReference(*(void**)(ped + 0x6B4), ped + 0x6B4);
    }
    *(void**)(ped + 0x6B4) = target;
    CEntity_RegisterReference(target, ped + 0x6B4);
    CPed_SetTaskTargetEntity(ped, target);
    *(u32*)(ped + 0x6C8) = 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C++" {
void CPed::ClearAimFlag() {
    if ((m_nPedFlags0 & 0x100ULL) != 0) {
        m_nPedFlags0 = (m_nPedFlags0 & ~0x100ULL) | 0x200ULL;
        m_pedIK.m_nFlags &= ~CPedIK::AIMS_WITH_ARM;
        m_lookTimer = 0;
    }
    if (::IsPedPlayer(this) != 0) {
        m_fFPSMoveHeading = 0.0f;
    }
}
}
#else
void FUN_001f13d0(u8* ped) {
    if ((*(u64*)(ped + 0x1C8) & 0x100ULL) != 0) {
        u8* sub = ped + 0x330;
        *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) & ~0x100ULL) | 0x200ULL;
        *(s32*)(sub + 0x2C) &= ~4;
        *(u32*)(ped + 0x6C8) = 0;
    }
    if (::IsPedPlayer(ped) != 0) {
        *(u32*)(ped + 0xCAC) = 0;
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C++" {
void CPed::AimGun() {
    if (CPed_GetAnimAssociation(this, m_pRwObject, 0xAC) != 0 ||
        CPed_GetAnimAssociation(this, m_pRwObject, 0xDA) != 0) {
        return;
    }
    if (IsPedPlayer() != 0 && (m_nPedFlags0 & 0x200000000000ULL) != 0) {
        m_pedIK.m_nFlags &= ~4;
    }
    if (CPed_GetSeekTarget(this) != NULL) {
        CVectorPad pos;
        if (static_cast<CEntity*>(CPed_GetSeekTarget(this))->IsPed()) {
            static_cast<CPed*>(CPed_GetSeekTarget(this))->m_pedIK.GetComponentPosition(pos, 1);
        } else {
            pos = static_cast<CEntity*>(CPed_GetSeekTarget(this))->m_matrix.pos;
        }
        if (IsPedPlayer() == 0) {
            CPed_Say(this, 0x89);
        }
        u64 res = PointGunAtPosition(&m_pedIK, &pos);
        m_nPedFlags0 = (m_nPedFlags0 & ~0x400ULL) | ((res & 1ULL) << 10);
        if (m_pLookTarget != static_cast<CEntity*>(CPed_GetSeekTarget(this))) {
            CPed_SetLookFlag(reinterpret_cast<u8*>(this), CPed_GetSeekTarget(this), 1, 1, 0);
        }
    } else {
        f32 pitch = (IsPedPlayer() != 0) ? m_fFPSMoveHeading : 0.0f;
        u64 res = PointGunInDirection(m_fLookDirection, pitch, &m_pedIK);
        m_nPedFlags0 = (m_nPedFlags0 & ~0x400ULL) | ((res & 1ULL) << 10);
    }
}
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f1438);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C++" {
void CPed::RestoreGunPosition() {
    if ((m_nPedFlags0 & 0x10ULL) != 0) {
        m_pedIK.m_nFlags &= ~CPedIK::LOOKAROUND_HEAD_ONLY;
        m_nPedFlags0 &= ~0x200ULL;
    } else if (CPedIK_RestoreTorso(&m_pedIK) != 0) {
        m_nPedFlags0 &= ~0x200ULL;
    } else if (::IsPedPlayer(this) != 0) {
        m_fFPSMoveHeading = 0.0f;
    }
}
}
#else
void FUN_001f1610(u8* ped) {
    if ((*(u64*)(ped + 0x1C8) & 0x10ULL) != 0) {
        u8* sub = ped + 0x330;
        *(s32*)(sub + 0x2C) &= ~2;
        *(u64*)(ped + 0x1C8) &= ~0x200ULL;
    } else if (CPedIK_RestoreTorso(ped + 0x330) != 0) {
        *(u64*)(ped + 0x1C8) &= ~0x200ULL;
    } else if (::IsPedPlayer(ped) != 0) {
        *(u32*)(ped + 0xCAC) = 0;
    }
}
#endif

#ifdef NON_MATCHING
extern "C++" {
u8 CPed::IsCurrentWeaponFlagBit7Set() {
    u8* weaponInfo = GetWeaponInfoForType(m_Weapons[m_nActiveWeaponSlot].m_eWeaponType);
    return (*reinterpret_cast<u64*>(weaponInfo) >> 7) & 1;
}
}
#else
u8 FUN_001f1698(u8* ped) {
    u8* wi = GetWeaponInfoForType(*(s32*)(*(s8*)(ped + 0x789) * 0x1C + ped + 0x578));
    return (*(u64*)wi >> 7) & 1;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C++" {
void CPed::ScanForInterestingStuff() {
    if (::IsPedInControl(this) == 0) return;
    if (m_objective != 0) return;
    if (CharCreatedBy == 2) return;
    FUN_0020d7f0(this);
    FUN_0020d9b8(this);
    if (FUN_0020db30(this) != 0) return;

    if (m_nPedType == 0x12 && m_carJackTimer < m_snTimeInMilliseconds) {
        if ((GetRandomNumber() & 0xFFFF) % 100 < 10) {
            CVectorPad pos = m_matrix.pos;
            u32 bestVal = 0;
            s32 bestIdx = -1;
            s16 count = 0;
            CVehicle* vehicles[8];
            CWorld_FindObjectsInRange(10.0f, &pos, 1, &count, 6, vehicles, 0, 1, 0);
            for (s32 i = 0; i < (s32)count; i++) {
                CVehicle* veh = vehicles[i];
                if (veh->m_nVehicleCreatedBy != 2) {
                    f32 vx = veh->m_vecFrictionMoveSpeed.x;
                    f32 vy = veh->m_vecFrictionMoveSpeed.y;
                    f32 vz = veh->m_vecFrictionMoveSpeed.z;
                    if (CVectorSqrt(vx * vx + vy * vy + vz * vz) <= 0.1f &&
                        IsVehicleNormal(veh) != 0 && veh->m_vehType == 0) {
                        tHandlingData* handling =
                            static_cast<tHandlingData*>(veh->m_pHandlingData);
                        u32 val = handling->m_nMonetaryValue;
                        if (bestVal < val) {
                            bestIdx = i;
                            bestVal = val;
                        }
                    }
                }
            }
            if (bestVal >= 0x7D1 && bestIdx != -1 && vehicles[bestIdx] != NULL) {
                ::SetPedObjectiveWithTarget(this, 0x12, vehicles[bestIdx]);
                m_carJackTimer = m_snTimeInMilliseconds + 5000;
                return;
            }
        } else if (m_objective != 0x25 && (GetRandomNumber() & 7) == 0) {
            CPed* target = NULL;
            for (u32 i = 0; i < (u32)m_nNumNearPeds; i++) {
                CPed* other = m_apNearPeds[i];
                f32 dx = other->m_matrix.pos.x - m_matrix.pos.x;
                f32 dy = other->m_matrix.pos.y - m_matrix.pos.y;
                f32 dz = other->m_matrix.pos.z - m_matrix.pos.z;
                if (dx * dx + dy * dy + dz * dz <= 49.0f) {
                    u32 pt = (u32)other->m_nPedType;
                    if ((pt - 4 < 2 || pt == 0x12 || pt == 0x13 || pt == 0x14) &&
                        other->CharCreatedBy != 2 &&
                        FUN_001fda78(other) != 0 &&
                        other->m_objective != 0x25) {
                        target = other;
                        break;
                    }
                }
            }
            if (target != NULL) {
                ::SetPedObjectiveWithTarget(this, 0x25, target);
            }
        }
        m_carJackTimer = m_snTimeInMilliseconds + 5000;
    }

    if (m_nPedState == 5) {
        if (0.5f <= RandFloat01()) {
            m_chatTimer = m_snTimeInMilliseconds + 200;
        } else if (m_chatTimer < m_snTimeInMilliseconds) {
            for (s32 i = 0; i < (s32)m_nNumNearPeds; i++) {
                CPed* other = m_apNearPeds[i];
                if (other != NULL && other->m_nPedState == 5) {
                    f32 dx = other->m_matrix.pos.x - m_matrix.pos.x;
                    f32 dy = other->m_matrix.pos.y - m_matrix.pos.y;
                    f32 dz = other->m_matrix.pos.z - m_matrix.pos.z;
                    if (CVectorSqrt(dx * dx + dy * dy + dz * dz) < 1.8f &&
                        CPed_IsFacingEntity(1.0471976f, this, other) != 0 &&
                        CPed_IsFacingEntity(1.0471976f, other, this) != 0 &&
                        FUN_001f1c50(reinterpret_cast<u8*>(this),
                                     reinterpret_cast<u8*>(other)) != 0) {
                        s32 chatTime = (s32)((GetRandomNumber() & 0xFFFF) % 4000) + 10000;
                        if (IsPedTypeBodyguard(m_nPedType) == 0 &&
                            IsPedTypeBodyguard(other->m_nPedType) == 0) {
                            FUN_0020aab0(this, other, chatTime);
                            FUN_0020aab0(other, this, chatTime);
                        }
                    }
                }
            }
        }
    }
}
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f16d0);
#endif

#ifdef NON_MATCHING
extern "C++" {
s32 CPed::CanWeChat(CPed* other) {
    if (CanPedUseTaskPathA(this) != 0) return 0;
    if (m_nSurfaceTouched == 1) return 0;
    if (this == other) return 0;
    if ((u16)(other->m_nModelIndex - 0x42) <= 2 || other->m_nModelIndex == 0x36) return 0;
    if (m_nPedType == other->m_nPedType) return 1;
    if (m_nPedType == PEDTYPE_CRIMINAL) return 0;
    if (other->m_nPedType == PEDTYPE_COP) return 0;
    if (::IsPedPlayer(other) != 0) return 0;
    if ((CPed_IsGangMember(this) != 0 || CPed_IsGangMember(other) != 0) &&
        m_nPedType != other->m_nPedType) {
        return 0;
    }
    return 1;
}
}
#else
s32 FUN_001f1c50(u8* ped1, u8* ped2) {
    if (CanPedUseTaskPathA(ped1) != 0) return 0;
    if (*(u8*)(ped1 + 0x137) == 1) return 0;
    if (ped1 == ped2) return 0;
    if ((u16)(*(u16*)(ped2 + 0x56) - 0x42) <= 2 || *(s16*)(ped2 + 0x56) == 0x36) return 0;
    if (*(s32*)(ped1 + 0x550) == *(s32*)(ped2 + 0x550)) return 1;
    if (*(s32*)(ped1 + 0x550) == 0x12) return 0;
    if (*(s32*)(ped2 + 0x550) == 6) return 0;
    if (::IsPedPlayer(ped2) != 0) return 0;
    if ((CPed_IsGangMember(ped1) != 0 || CPed_IsGangMember(ped2) != 0) &&
        *(s32*)(ped1 + 0x550) != *(s32*)(ped2 + 0x550)) {
        return 0;
    }
    return 1;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C++" {
void CPed::CalculateNewVelocity() {
    if (::IsPedInControl(this) != 0) {
        CPedHostInfo* host = GetPedHostInfo();
        s32 animId = host->GetAnimId(this);
        if (animId == 5 || (host->m_nFlags & 0x400) != 0) {
            CPedHostInfo* animHost = GetPedHostInfo();
            s32 idx = animHost->GetAnimGroupId();
            CPedAnimGroupInfo* animGroups =
                *reinterpret_cast<CPedAnimGroupInfo**>(D_00481960 + 8);
            if ((animGroups[idx].m_nFlags & (1ULL << 34)) == 0) {
                f32 aimRot = m_fRotationDest;
                f32 step = m_headingRate * ms_fTimeStep * 0.017453294f;
                CPedHostInfo* stepHost = GetPedHostInfo();
                if ((stepHost->m_nFlags & 0x400) != 0) {
                    step *= 0.2f;
                }
                m_fRotationCur = NormaliseAngle(m_fRotationCur);
                f32 targetRot = NormaliseAngle(aimRot);
                if (m_fRotationCur + 3.1415927f < targetRot) {
                    targetRot -= 6.2831855f;
                } else if (targetRot < m_fRotationCur - 3.1415927f) {
                    targetRot += 6.2831855f;
                }
                f32 diff = targetRot - m_fRotationCur;
                if (diff > step) diff = step;
                else if (diff < -step) diff = -step;
                m_fRotationCur += diff;
                CPedHostInfo* hitHost = GetPedHostInfo();
                if ((hitHost->m_nFlags & 0x400) != 0) {
                    CalculateNewOrientation();
                    s32 hit = 0;
                    FUN_003c6000(this, &hit);
                    if (hit != 0) {
                        f32 prev = m_fRotationCur - diff;
                        m_fRotationDest = prev;
                        m_fRotationCur = prev;
                    }
                }
            }
        }
    }
    if (m_bIsInWater) {
        m_vecAnimMoveDelta.x += m_vecAnimMoveDelta.x;
        m_vecAnimMoveDelta.y += m_vecAnimMoveDelta.y;
    }
    if (m_nPedState == 0x11) {
        CPedHostInfo* host = GetPedHostInfo();
        FUN_00126060(host, this, &m_vecAnimMoveDelta);
    }
    f32 s = GameSin(m_fRotationCur);
    f32 c = GameCos(m_fRotationCur);
    m_fTargetMoveSpeedX = -s * m_vecAnimMoveDelta.y + c * m_vecAnimMoveDelta.x;
    c = GameCos(m_fRotationCur);
    s = GameSin(m_fRotationCur);
    m_fTargetMoveSpeedY = c * m_vecAnimMoveDelta.y + s * m_vecAnimMoveDelta.x;
    if (bStayInArea) {
        bool outOfBounds = (m_fAreaMaxX < m_matrix.pos.x ||
                            m_matrix.pos.x < m_fAreaMinX ||
                            m_fAreaMaxY < m_matrix.pos.y ||
                            m_matrix.pos.y < m_fAreaMinY);
        m_nPedFlags2 &= ~(1ULL << 5);
        if (!outOfBounds) {
            bool clamped = false;
            f32 nx = m_matrix.pos.x + m_fTargetMoveSpeedX;
            f32 ny = m_matrix.pos.y + m_fTargetMoveSpeedY;
            if (m_fAreaMaxX <= nx) {
                clamped = true;
                m_fTargetMoveSpeedX = m_fAreaMaxX - m_matrix.pos.x;
            } else if (nx <= m_fAreaMinX) {
                clamped = true;
                m_fTargetMoveSpeedX = m_fAreaMinX - m_matrix.pos.x;
            }
            if (m_fAreaMaxY <= ny) {
                clamped = true;
                m_fTargetMoveSpeedY = m_fAreaMaxY - m_matrix.pos.y;
            } else if (ny <= m_fAreaMinY) {
                clamped = true;
                m_fTargetMoveSpeedY = m_fAreaMinY - m_matrix.pos.y;
            }
            if (clamped) {
                m_nPedFlags2 |= 1ULL << 5;
            }
        }
    }
    f32 invDt = (ms_fTimeStep < 0.5f) ? 0.5f : (1.0f / ms_fTimeStep);
    m_fTargetMoveSpeedX *= invDt;
    m_fTargetMoveSpeedY *= invDt;

    if (GetWeaponFirstPersonOn(&TheCamera_Cams + (u32)TheCamera_ActiveCam * 0x270) == 0 &&
        Using3rdPersonMouseCam(&TheCamera_Cams) == 0) {
        return;
    }
    if (this != static_cast<CPed*>(FindPlayerPed()) || FUN_001fdb28(this) == 0) {
        return;
    }
    f32 localDir = FUN_001f24f0(m_fRotationCur, reinterpret_cast<u8*>(this));
    f32 speed = CVectorSqrt(m_fTargetMoveSpeedX * m_fTargetMoveSpeedX +
                            m_fTargetMoveSpeedY * m_fTargetMoveSpeedY);
    f32 angDiff = NormaliseAngle(localDir - m_fRotationCur);
    if (angDiff < -1.5707964f) angDiff += 3.1415927f;
    else if (1.5707964f < angDiff) angDiff -= 3.1415927f;
    if (-0.8726647f < angDiff && angDiff < 0.8726647f) {
        m_fTargetMoveSpeedX = -GameSin(localDir) * speed;
        m_fTargetMoveSpeedY = GameCos(localDir) * speed;
    }
    void* clump = m_pRwObject;
    CAnimBlendAssociation* a = CPed_GetAnimAssociation(this, clump, 6);
    if (a == NULL) a = CPed_GetAnimAssociation(this, clump, 0xD9);
    if (a == NULL) a = CPed_GetAnimAssociation(this, clump, 0x2C);
    if (a != NULL && 0.5f <= a->m_fBlendAmount) {
        return;
    }
    f32 headDiff = NormaliseAngle(localDir - m_fRotationCur);
    if (1.7453293f < headDiff) headDiff -= 3.1415927f;
    else if (headDiff < -1.7453293f) headDiff += 3.1415927f;
    if (-0.8726647f < headDiff && headDiff < 0.8726647f) {
        u32 axis[4];
        axis[0] = (u32)D_004AB838;
        axis[1] = (u32)(D_004AB838 >> 32);
        axis[2] = D_004AB840;
        FUN_0024e468(headDiff * 57.295776f,
                     &m_pFrames[7]->m_pHanimFrame->q, axis, 1);
        FUN_0024e468(headDiff * 57.295776f,
                     &m_pFrames[8]->m_pHanimFrame->q, axis, 1);
        m_nPedFlags |= 0x2000ULL;
    }
}
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f1d38);
#endif

#ifdef NON_MATCHING
extern "C++" {
f32 CPed::WorkOutHeadingForMovingFirstPerson(f32 heading) {
    if (::IsPedPlayer(this) == 0) {
        return 0.0f;
    }
    void* pad = GetPad(0);
    f32 x = (f32)FUN_00285690(pad);
    f32 y = (f32)FUN_002857e8(GetPad(0));
    if (y == 0.0f) {
        if (x > 0.0f) {
            m_fWalkAngle = -1.5707964f;
        } else if (x < 0.0f) {
            m_fWalkAngle = 1.5707964f;
        }
    } else {
        m_fWalkAngle = CVectorAtan2(-x, -y);
    }
    return NormaliseAngle(heading + m_fWalkAngle);
}
}
#else
f32 FUN_001f24f0(f32 heading, u8* ped) {
    if (::IsPedPlayer(ped) == 0) {
        return 0.0f;
    }
    void* pad = GetPad(0);
    f32 x = (f32)FUN_00285690(pad);
    f32 y = (f32)FUN_002857e8(GetPad(0));
    if (y == 0.0f) {
        if (x > 0.0f) {
            *(f32*)(ped + 0xCA8) = -1.5707964f;
        } else if (x < 0.0f) {
            *(f32*)(ped + 0xCA8) = 1.5707964f;
        }
    } else {
        *(f32*)(ped + 0xCA8) = CVectorAtan2(-x, -y);
    }
    return NormaliseAngle(heading + *(f32*)(ped + 0xCA8));
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C++" {
void CPed::UpdatePosition() {
    if (!bIsStanding && !m_bIsInWater) {
        return;
    }
    if (m_attachedTo != NULL) {
        return;
    }
    CPedHostInfo* host = GetPedHostInfo();
    if ((host->m_nFlags & 0x400) != 0) {
        SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
        return;
    }

    f32 heading = m_fRotationCur;
    f32 oldPosX = m_matrix.pos.x;
    f32 oldPosY = m_matrix.pos.y;
    f32 oldPosZ = m_matrix.pos.z;
    m_matrix.pos.x = 0.0f;
    m_matrix.pos.y = 0.0f;
    m_matrix.pos.z = 0.0f;
    f32 cosH = GameCos(heading);
    f32 sinH = GameSin(heading);
    m_matrix.up.x = -sinH;
    m_matrix.up.y = cosH;
    m_matrix.pos.x += oldPosX;
    m_matrix.pos.y += oldPosY;
    m_matrix.pos.z += oldPosZ;
    m_matrix.right.x = cosH;
    m_matrix.right.y = sinH;
    m_matrix.right.z = 0.0f;
    m_matrix.up.z = 0.0f;
    m_matrix.at.x = 0.0f;
    m_matrix.at.y = 0.0f;
    m_matrix.at.z = 1.0f;

    f32 dx = 0.0f;
    f32 dy = 0.0f;
    CPhysical* surface = static_cast<CPhysical*>(m_pCurrentPhysSurface);
    if (surface == NULL) {
        if (m_nSurfaceTouched == SURFACE_STEEP_CLIFF) {
            CVectorPad reactionForce;
            reactionForce.x = DamageNormal().x;
            reactionForce.y = DamageNormal().y;
            reactionForce.z = 0.0f;
            if (reactionForce.x != 0.0f || reactionForce.y != 0.0f) {
                reactionForce.Normalise();
                SetFrictionMoveSpeed(0.0f, 0.0f, -0.001f);
                dy = reactionForce.y * 0.02f + m_fTargetMoveSpeedY;
                dx = reactionForce.x * 0.02f + m_fTargetMoveSpeedX;
                f32 dot = reactionForce.x * dx + reactionForce.y * dy;
                if (dot < 0.0f) {
                    dy -= dot * reactionForce.y;
                    dx -= dot * reactionForce.x;
                }
                goto apply_move;
            }
        }
        dx = m_fTargetMoveSpeedX - m_vecFrictionMoveSpeed.x;
        dy = m_fTargetMoveSpeedY - m_vecFrictionMoveSpeed.y;
    } else {
        f32 vx = 0.0f;
        f32 vy = 0.0f;
        CVehicle* vehicle = surface->IsVehicle()
            ? static_cast<CVehicle*>(surface) : NULL;
        if (!IsPedPlayer() && vehicle != NULL && vehicle->m_vehType == 1) {
            f32 rx = m_matrix.pos.x - surface->m_matrix.pos.x;
            f32 ry = m_matrix.pos.y - surface->m_matrix.pos.y;
            f32 rz = (m_matrix.pos.z - 1.04f) - surface->m_matrix.pos.z;
            f32 tx = surface->m_vecMoveSpeed.x;
            f32 ty = surface->m_vecMoveSpeed.y;
            f32 tz = surface->m_vecMoveSpeed.z;
            f32 t2 = -(tx * tx + ty * ty + tz * tz);
            CVectorPad speed;
            speed.x = m_vecFrictionMoveSpeed.x;
            speed.y = m_vecFrictionMoveSpeed.y;
            speed.z = (tx * ry - ty * rx) + surface->m_vecFrictionMoveSpeed.z
                    + ms_fTimeStep * (t2 * rz);
            speed.pad = m_vecFrictionMoveSpeed.pad;
            SetFrictionMoveSpeed(speed);
            vx = (ty * rz - tz * ry) + surface->m_vecFrictionMoveSpeed.x
               + ms_fTimeStep * (t2 * rx);
            vy = (-tx * rz + tz * rx) + surface->m_vecFrictionMoveSpeed.y
               + ms_fTimeStep * (t2 * ry);
        } else {
            f32 tx = surface->m_vecMoveSpeed.x + surface->m_vecMoveFriction.x;
            f32 ty = surface->m_vecMoveSpeed.y + surface->m_vecMoveFriction.y;
            f32 tz = surface->m_vecMoveSpeed.z + surface->m_vecMoveFriction.z;
            f32 ox = m_vecOffsetFromPhysSurface.x;
            f32 oy = m_vecOffsetFromPhysSurface.y;
            f32 oz = m_vecOffsetFromPhysSurface.z;
            vx = (ty * oz - tz * oy) + surface->m_vecFrictionMoveSpeed.x
               + surface->m_vecTurnSpeed.x;
            vy = (-tx * oz + tz * ox) + surface->m_vecFrictionMoveSpeed.y
               + surface->m_vecTurnSpeed.y;
            if (vehicle != NULL && vehicle->m_vehType == 2) {
                vx *= 0.3f;
                vy *= 0.3f;
            }
        }
        dx = (m_fTargetMoveSpeedX + vx) - m_vecFrictionMoveSpeed.x;
        dy = (m_fTargetMoveSpeedY + vy) - m_vecFrictionMoveSpeed.y;
        m_fRotationCur += surface->m_vecMoveSpeed.z * ms_fTimeStep;
        m_fRotationDest += surface->m_vecMoveSpeed.z * ms_fTimeStep;
    }
apply_move:
    if (surface != NULL &&
        (!surface->m_bInfiniteMass || surface->m_phy_flagA08)) {
        f32 d = CVectorSqrt(dx * dx + dy * dy);
        f32 maxD = ((m_nPedState == 0x39 && surface->IsVehicle())
                    ? 0.002f : 0.01f) * ms_fTimeStep;
        if (surface->IsVehicle()) {
            CVehicle* vehicle = static_cast<CVehicle*>(surface);
            if (vehicle->m_vehType == 1 || vehicle->m_vehType == 2) {
                maxD = d;
            }
        }
        if (maxD < d) {
            dx *= maxD / d;
            dy *= maxD / d;
        }
    }
    CVectorPad newSpeed;
    newSpeed.x = m_vecFrictionMoveSpeed.x + dx;
    newSpeed.y = m_vecFrictionMoveSpeed.y + dy;
    newSpeed.z = m_vecFrictionMoveSpeed.z;
    newSpeed.pad = m_vecFrictionMoveSpeed.pad;
    SetFrictionMoveSpeed(newSpeed);
    if (CPed_bUseNewPathFinding != 0) {
        CAnimBlendAssociation* anim = GetMoveAnim();
        if (anim != NULL) {
            f32 speed = anim->m_fSpeed;
            if ((m_pathFind.m_nFlags & 0x1E) == 0 ||
                FUN_0017b800(&m_pathFind) != 0) {
                speed += 0.1f;
                if (speed > 1.0f) speed = 1.0f;
            } else {
                speed -= 0.1f;
                if (speed < 0.0f) speed = 0.0f;
            }
            anim->m_fSpeed = speed;
        }
    }
}
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f25f0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C++" {
void CPed::CalculateNewOrientation() {
    if (::IsPedInControl(this) != 0) {
        CVectorPad savedPos = m_matrix.pos;
        m_matrix.SetRotate(0.0f, 0.0f, m_fRotationCur);
        m_matrix.pos.x = savedPos.x;
        m_matrix.pos.y = savedPos.y;
        m_matrix.pos.z = savedPos.z;
    }
}
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f2df0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C++" {
void CPed::ClearAll() {
    if (::IsPedInControl(this) != 0 || m_nPedState == 0x3A) {
        SetPedState(0);
        SetMoveState(0);
        CPed_SetTaskTargetEntity(this, NULL);
        CVector zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        SetPedSeekPos(this, &zero);
        FUN_002185d0(this, 0);
        FUN_00218640(this, &zero);
        FUN_002185d0(this, 0);
        m_fleeTimer = 0;
        m_pThreatEx = NULL;
        m_bFlag9 = 1;
        CPed_ClearPointGunAt(this);
        m_nPedFlags0 &= ~8ULL;
        m_nPedFlags0 |= 0x80000ULL;
        bKnockedOffBike = false;
        bKnockedUpIntoAir = false;
        m_pCollidingEntity = NULL;
    }
}
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f2f40);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C++" {
void CPed::UpdateStamina() {
    if (!m_bIsInWater) {
        f32 stamina = m_fSprintStamina + ms_fTimeStep * 0.002f;
        if (stamina >= 1.0f) stamina = 1.0f;
        m_fSprintStamina = stamina;
        return;
    }
    if (IsPedPlayer()) {
        CPlayerInfo* playerInfo = CPlayerPed_GetPlayerInfoForThisPlayerPed(this);
        if (playerInfo->m_unk164 != 0) {
            return;
        }
    }
    f32 speed = CVectorSqrt(m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                            m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y);
    f32 drain = speed * 0.005f + 5e-5f;
    if (m_nPedType == 6) {
        drain *= 3.0f;
    }
    f32 stamina = m_fSprintStamina - drain * ms_fTimeStep;
    if (stamina <= 0.0f) stamina = 0.0f;
    m_fSprintStamina = stamina;
    if (stamina <= 0.0f) {
        if (!bDrownsInWater) {
            m_fSprintStamina = 0.001f;
        } else {
            FUN_00202208(this);
        }
    }
}
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f3060);
#endif


#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C++" {
void CPed::UpdateSwimmingAnims() {
    void* clump = m_pRwObject;
    CAnimBlendAssociation* assoc =
        static_cast<CAnimBlendAssociation*>(AnimPlugin_GetAnimDataFirstWord(clump));
    while (assoc != NULL) {
        s32 animId = assoc->m_nAnimId;
        s32 groupId = assoc->m_nGroupId;
        if (m_bIsInWater) {
            FUN_00215560(this, clump, &groupId, &animId);
        } else {
            FUN_002155f0(this, clump, &groupId, &animId);
        }
        if (animId != assoc->m_nAnimId) {
            u32 flags = assoc->m_nFlags;
            f32 blendAmount = assoc->m_fBlendAmount;
            f32 blendDelta = assoc->m_fBlendDelta;
            CAnimBlendAssociation* newAssoc = CPed_AddAnimation(this, clump, groupId, animId);
            newAssoc->m_nFlags = flags;
            newAssoc->m_fBlendAmount = blendAmount;
            newAssoc->m_fBlendDelta = blendDelta;
            f32 newTime = (assoc->m_fCurrentTime / assoc->m_pHierarchy->m_fTotalTime) *
                          newAssoc->m_pHierarchy->m_fTotalTime;
            CAnimBlendAssociation_SetCurrentTime(newTime, newAssoc);
            newAssoc->m_fSpeed = assoc->m_fSpeed;
            assoc->m_fBlendDelta = -8.0f;
            assoc->m_nFlags |= ASSOC_DELETEFADEDOUT | ASSOC_FADEOUTWHENDONE;
        }
        assoc = assoc->m_pNext;
    }
    if ((m_nPedState == 0x3A || m_nPedState == 0x39) && m_bIsInWater) {
        CAnimBlendAssociation* newAssoc = CPed_BlendAnimation(1000.0f, this, clump, 0, 0x98);
        CAnimBlendAssociation_SetCurrentTime(newAssoc->m_pHierarchy->m_fTotalTime * 0.95f, newAssoc);
        newAssoc->m_fBlendAmount = 0.99f;
        newAssoc->m_fBlendDelta = 0.0001f;
        newAssoc->m_fSpeed = 0.0f;
    }
}
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f31a0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C++" {
void CPed::ProcessBuoyancy() {
    if (IsPedInVehicle()) {
        bool wasInWater = m_bIsInWater;
        m_bIsInWater = false;
        bInWaterVolume = false;
        if (wasInWater) {
            UpdateSwimmingAnims();
        }
        bWaterContact = false;
        return;
    }

    f32 height = 2.0f;
    s32 state = m_nPedState;
    if (state == 0x3A || state == 0x39) {
        height = 1.4f;
    } else if (state == 0x44 && m_fSprintStamina <= 0.0f) {
        height = 1.0f;
    }

    CVectorPad buoyPos;
    CVectorPad buoyForce;
    if (cBuoyancy_ProcessBuoyancy(m_fMass * height * 0.008f, &mod_Buoyancy, this,
                     &buoyPos, &buoyForce) == 0) {
        bool wasInWater = m_bIsInWater;
        m_bTouchingWater = false;
        if (wasInWater) {
            m_bIsInWater = false;
            bInWaterVolume = false;
            UpdateSwimmingAnims();
        }
        m_bIsInWater = false;
        bInWaterVolume = false;
        bWaterContact = false;
    } else {
    m_bTouchingWater = true;

    f32 colorR = (gTimeCycle->m_fCurrentAmbientRed +
                  gTimeCycle->m_fCurrentDirectionalRed * 0.5f) * 127.5f;
    f32 colorG = (gTimeCycle->m_fCurrentAmbientGreen +
                  gTimeCycle->m_fCurrentDirectionalGreen * 0.5f) * 127.5f;
    f32 colorB = (gTimeCycle->m_fCurrentAmbientBlue +
                  gTimeCycle->m_fCurrentDirectionalBlue * 0.5f) * 127.5f;
    s64 colorRand = Mul64(GetRandomNumber(), 0x30);
    s32 colorAlpha = (s32)((u64)(colorRand << 1) >> 0x20) + 0x30;
    RwRGBA particleColor;
    particleColor.red = static_cast<u8>(static_cast<s32>(colorR));
    particleColor.green = static_cast<u8>(static_cast<s32>(colorG));
    particleColor.blue = static_cast<u8>(static_cast<s32>(colorB));
    particleColor.alpha = static_cast<u8>(colorAlpha);

    CVectorPad pos = m_matrix.pos;
    CColPoint colPoint;
    CEntity* hitEnt = NULL;
    bool hit = false;

    f32 radius =
        CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel()->m_boundSphere.m_fRadius;

    if (CWorld::ProcessVerticalLine(pos.z - 3.0f, &pos, &colPoint, &hitEnt,
                                    1, 1, 0, 0, 0, 0, NULL, 0) != 0) {
        if (hitEnt->IsVehicle() &&
            (static_cast<CVehicle*>(hitEnt)->m_vehType == 1 ||
             static_cast<CVehicle*>(hitEnt)->m_vehType == 2) &&
            !hitEnt->m_bFlag21) {
            m_bIsInWater = false;
            bInWaterVolume = false;
            return;
        }
        if (pos.z < colPoint.m_vecPosition.z +
                        CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel()->m_boundSphere.m_fRadius) {
            hit = true;
        }
    }
    if (!hit) {
        CVectorPad fwdPos;
        fwdPos.x = pos.x + m_matrix.up.x * 0.3f;
        fwdPos.y = pos.y + m_matrix.up.y * 0.3f;
        fwdPos.z = pos.z + m_matrix.up.z * 0.3f;
        fwdPos.pad = 0.0f;
        if (CWorld::ProcessVerticalLine(pos.z - 3.0f, &fwdPos, &colPoint, &hitEnt,
                                        1, 1, 0, 0, 0, 0, NULL, 0) != 0 &&
            pos.z < colPoint.m_vecPosition.z +
                        CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel()->m_boundSphere.m_fRadius) {
            hit = true;
        }
    }

    f32 probeRadius =
        CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel()->m_boundSphere.m_fRadius;
    f32 probeX = pos.x + m_matrix.at.x * probeRadius + m_matrix.up.x * 0.2f;
    f32 probeY = pos.y + m_matrix.at.y * probeRadius + m_matrix.up.y * 0.2f;
    f32 probeZ = pos.z + m_matrix.at.z * probeRadius + m_matrix.up.z * 0.2f;
    f32 waterZ = 0.0f;
    CWaterLevel_GetWaterLevel(probeX, probeY, probeZ, &waterZ, m_bTouchingWater ? 1 : 0);
    if (m_nPedState == 0x44 && waterZ < probeZ) {
        SetPedState(1);
    }

    f32 depth = pos.z - waterZ;
    if (radius * 0.55f < depth) {
        bWaterContact = false;
    } else if (depth < radius * 0.5f) {
        bWaterContact = true;
    }
    if (radius * 0.95f < depth) {
        bInWaterVolume = false;
    } else {
        bInWaterVolume = true;
    }

    if (!m_bIsInWater) {
        if (depth < radius * 0.01f) {
            m_bIsInWater = true;
            UpdateSwimmingAnims();
        }
    } else {
        if (radius * 0.08f < depth && hit) {
            m_bIsInWater = false;
            UpdateSwimmingAnims();
        }
        bWaterContact = false;
    }

    if (m_bIsInWater) {
        m_nSurfaceTouched = 0x23;
    }

    f32 probeDx = probeX - pos.x;
    f32 probeDy = probeY - pos.y;
    f32 probeDist = CVectorSqrt(probeDx * probeDx + probeDy * probeDy);
    if (probeDist != 0.0f) {
        f32 angle = FUN_00449d60((waterZ - mod_Buoyancy.m_waterlevel) / probeDist);
        f32 cosAngle = GameCos(angle);
        f32 sinAngle = GameSin(angle);
        f32 oldUpX = m_matrix.up.x;
        f32 oldUpY = m_matrix.up.y;
        f32 oldUpZ = m_matrix.up.z;
        f32 oldAtX = m_matrix.at.x;
        f32 oldAtY = m_matrix.at.y;
        f32 oldAtZ = m_matrix.at.z;
        m_matrix.up.x = oldUpX * cosAngle + oldAtX * sinAngle;
        m_matrix.up.y = oldUpY * cosAngle + oldAtY * sinAngle;
        m_matrix.up.z = oldUpZ * cosAngle + oldAtZ * sinAngle;
        m_matrix.at.x = -oldUpX * sinAngle + oldAtX * cosAngle;
        m_matrix.at.y = -oldUpY * sinAngle + oldAtY * cosAngle;
        m_matrix.at.z = -oldUpZ * sinAngle + oldAtZ * cosAngle;
        UpdateRW();
    }

    ApplyMoveForce(buoyForce.x, buoyForce.y, buoyForce.z);

    RwRGBA waterColor;
    SetRGBA(&waterColor, particleColor.red, particleColor.green,
                 particleColor.blue, 100);

    if (m_nMoveState == 1 || m_nPedState == 0x3A) {
        u32 t = (m_snTimeInMilliseconds >> 6) & 0xF;
        if (t == 0 || t == 7) {
            CVectorPad splashPos;
            CPed_TransformToNode(this, &splashPos, 1);
            splashPos.z = FUN_0011b088(splashPos.x, splashPos.y, D_00487504) + 5.97f;
            CVectorPad splashDir = CVectorPad(0.0f, 0.0f, 0.0f);
            CParticle::AddParticle(PARTICLE_RAIN_SPLASH_BIGGROW, splashPos,
                                   splashDir, NULL, 0.0f, waterColor, 0, 0, 0, 0x258);
        } else if (t == 3 && m_nPedState != 0x3A) {
            CVectorPad splashPos;
            CPed_TransformToNode(this, &splashPos, 1);
            splashPos.z = FUN_0011b088(splashPos.x, splashPos.y, D_00487504) + 5.97f;
            CVectorPad splashDir = CVectorPad(0.0f, 0.0f, 0.0f);
            CParticle::AddParticle(PARTICLE_RAIN_SPLASH_BIGGROW, splashPos,
                                   splashDir, NULL, 2.0f, waterColor, 0, 0, 0, 0x4B0);
        }
    } else {
        CVectorPad splashPos;
        CPed_TransformToNode(this, &splashPos, 1);
        splashPos.x -= m_matrix.up.x;
        splashPos.y -= m_matrix.up.y;
        splashPos.z -= m_matrix.up.z;
        splashPos.z = FUN_0011b088(splashPos.x, splashPos.y, D_00487504) + 5.97f;
        CVectorPad splashDir = CVectorPad(0.0f, 0.0f, 0.0f);
        s64 r = Mul64(GetRandomNumber(), 3);
        s32 side = (s32)((u64)(r << 1) >> 0x20) - 1;
        if (side != 0) {
            splashDir.x += static_cast<f32>(side) * m_matrix.right.x * 0.001f;
            splashDir.y += static_cast<f32>(side) * m_matrix.right.y * 0.001f;
            splashDir.z = -0.001f;
        }
        s32 particleType = ((m_snTimeInMilliseconds & 1) == 0) ? 0x4D : 0x4C;
        CParticle::AddParticle(particleType, splashPos, splashDir, NULL,
                               0.0f, waterColor, 0, 0, 0, 0x2BC);
    }

    if (m_nMoveState == 5) {
        CVectorPad splashDir = m_matrix.up;
        splashDir.Normalise();
        splashDir.x *= 0.1f;
        splashDir.y *= 0.1f;
        splashDir.z = 0.02f;

        u8 boneIds[4];
        for (s32 j = 0; j < 4; j++) {
            boneIds[j] = D_004AB848[j];
        }

        for (s32 i = 0; i < 4; i++) {
            CVectorPad bonePos;
            CPed_TransformToNode(this, &bonePos, boneIds[i]);
            f32 waterSurface = FUN_0011b088(bonePos.x, bonePos.y, D_00487504) + 5.97f;
            waterSurface -= 0.1f;

            u32 splashMask = static_cast<u32>((m_nPedFlags2 >> 24) & 0xF);
            u32 bit = 1u << i;
            if ((splashMask & bit) != 0) {
                if (waterSurface < bonePos.z) {
                    splashMask &= ~bit;
                    m_nWaterSplashMask = splashMask;
                    bonePos.z = waterSurface;
                    RwRGBA whiteColor;
                    SetRGBA(&whiteColor, 0xFF, 0xFF, 0xFF, 0xFF);
                    CParticle::AddParticle(0x2C, bonePos, splashDir, NULL,
                                           0.006f, whiteColor, 0, 0, 0, 0);
                }
            } else {
                if (bonePos.z < waterSurface) {
                    splashMask |= bit;
                    m_nWaterSplashMask = splashMask;
                    bonePos.z = waterSurface;
                    CVectorPad zeroDir = CVectorPad(0.0f, 0.0f, 0.0f);
                    CParticle::AddParticle(0x4B, bonePos, zeroDir, NULL,
                                           0.3f, waterColor, 0, 0, 0, 0x190);
                    if (i < 2) {
                        s64 r = Mul64(GetRandomNumber(), 0x1F4);
                        s32 soundVal = (s32)((u64)(r << 1) >> 0x20) + 0x1F4;
                        DMAudio_PlayOneShot(static_cast<f32>(soundVal), 1.0f,
                                     &DMAudio, m_audioEntityId, 0xB3);
                    }
                }
            }
        }
    }

    if (bTryingToReachDryLand &&
        m_nPedState != 0x39 && m_nPedState != 0x3A &&
        ms_fTimeStep * 0.0032f < buoyForce.z / m_fMass) {
        bTryingToReachDryLand = false;
        if (FUN_001d8ef8(this) != 0) {
            if (20.0f < m_fHealth) {
                InflictDamage(NULL, 0x2E, 15.0f, 0, 0, 0);
            }
            if (bIsInTheAir) {
                FUN_001786b8(-1000.0f, m_pRwObject, 0x10);
                bIsInTheAir = false;
            }
            CVectorPad splashPos = m_matrix.pos;
            splashPos.z -= 0.8f;
            CVectorPad splashDir = CVectorPad(0.0f, 0.0f, 0.0f);
            CParticleObject::AddObject(POBJECT_PED_WATER_SPLASH, splashPos,
                                       splashDir, 0.0f, 0x32, particleColor, true);
            SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
            if (m_nPedState != 0x2D) {
                SetPedState(1);
            }
            return;
        }
    }

    f32 speedFactor = 0.0f;
    f32 buoyancyRatio = buoyForce.z / m_fMass;
    if (ms_fTimeStep * 0.008f < buoyancyRatio ||
        m_matrix.pos.z + 0.6f < mod_Buoyancy.m_waterlevel) {
        speedFactor = PowF(0.9f, ms_fTimeStep);
        CVectorPad newSpeed;
        newSpeed.x = speedFactor * m_vecFrictionMoveSpeed.x;
        newSpeed.y = speedFactor * m_vecFrictionMoveSpeed.y;
        newSpeed.z = speedFactor * m_vecFrictionMoveSpeed.z;
        newSpeed.pad = m_vecFrictionMoveSpeed.pad;
        SetFrictionMoveSpeed(newSpeed);
        bIsStanding = false;
    }

    if (ms_fTimeStep * 0.002f < buoyancyRatio) {
        if (speedFactor == 0.0f) {
            speedFactor = PowF(0.9f, ms_fTimeStep);
        }
        CVectorPad newSpeed;
        newSpeed.x = m_vecFrictionMoveSpeed.x * speedFactor;
        newSpeed.y = m_vecFrictionMoveSpeed.y * speedFactor;
        newSpeed.z = m_vecFrictionMoveSpeed.z;
        newSpeed.pad = m_vecFrictionMoveSpeed.pad;
        if (newSpeed.z < -0.1f) {
            newSpeed.z = -0.01f;
            DMAudio_PlayOneShot(0.0f, 1.0f, &DMAudio, m_audioEntityId, 0xA4);
            CVectorPad splashPos;
            splashPos.x = m_matrix.pos.x + newSpeed.x * 2.2f;
            splashPos.y = m_matrix.pos.y + newSpeed.y * 2.2f;
            splashPos.z = m_matrix.pos.z + newSpeed.z * 2.2f;
            f32 waterZ = 0.0f;
            if (CWaterLevel_GetWaterLevel(splashPos.x, splashPos.y, splashPos.z, &waterZ, 0) != 0) {
                splashPos.z = waterZ;
            }
            CVectorPad splashDir = CVectorPad(0.0f, 0.0f, 0.1f);
            CParticleObject::AddObject(POBJECT_PED_WATER_SPLASH, splashPos,
                                       splashDir, 0.0f, 0xC8, particleColor, true);
            D_00486DBC = m_snTimeInMilliseconds + 100;
            D_00486DB8 = m_snTimeInMilliseconds + 0x50;
        } else if (newSpeed.z < -0.04f) {
            newSpeed.z = -0.02f;
        }
        SetFrictionMoveSpeed(newSpeed);
    }

    if (D_00486DBC != 0 && D_00486DBC <= m_snTimeInMilliseconds) {
        CVectorPad splashPos = m_matrix.pos;
        f32 waterZ = 0.0f;
        if (CWaterLevel_GetWaterLevel(splashPos.x, splashPos.y, splashPos.z, &waterZ, 0) != 0) {
            splashPos.z = waterZ;
        }
        if (splashPos.z != 0.0f) {
            D_00486DBC = 0;
            for (s32 i = 0; i < 4; i++) {
                CVectorPad particlePos = splashPos;
                particlePos.x += -0.75f + 1.5f * RandFloat01();
                particlePos.y += -0.75f + 1.5f * RandFloat01();
                CVectorPad particleDir = CVectorPad(0.0f, 0.0f, 0.0f);
                CParticle::AddParticle(PARTICLE_RAIN_SPLASH_BIGGROW, particlePos,
                                       particleDir, NULL, 0.0f, particleColor, 0, 0, 0, 0);
            }
        }
    }

    if (D_00486DB8 != 0 && D_00486DB8 <= m_snTimeInMilliseconds) {
        CVectorPad splashPos = m_matrix.pos;
        f32 waterZ = 0.0f;
        if (CWaterLevel_GetWaterLevel(splashPos.x, splashPos.y, splashPos.z, &waterZ, 0) != 0) {
            splashPos.z = waterZ;
        }
        if (splashPos.z >= 0.0f) {
            D_00486DB8 = 0;
            splashPos.z += 0.25f;
            CVectorPad target = CVectorPad(0.0f, 0.0f, 0.0f);
            RwRGBA black;
            black.red = 0;
            black.green = 0;
            black.blue = 0;
            black.alpha = 0;
            CParticleObject::AddObject(POBJECT_SPLASHES_AROUND, splashPos, target,
                                       4.5f, 0x5DC, black, true);
        }
    }

    }
    UpdateStamina();
}
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f3390);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3
extern "C++" {
bool CPed::HasActiveNonPartialAnim(CAnimBlendAssociation* excludeAssoc) {
    CAnimBlendAssociation* assoc = static_cast<CAnimBlendAssociation*>(
        AnimPlugin_GetAnimDataFirstWord(m_pRwObject));
    while (assoc != NULL) {
        if (gAnimManager == NULL) {
            CAnimManager_Alloc();
        }
        CAnimBlendAssociation* animDef = reinterpret_cast<CAnimBlendAssociation*>(
            FUN_00224f98(gAnimManager, assoc->m_nGroupId, assoc->m_nAnimId));
        if ((assoc->m_nFlags & ASSOC_PARTIAL) == 0 ||
            ((assoc->m_nFlags & 0x40000) != 0 &&
             (animDef->m_nFlags & ASSOC_PARTIAL) == 0)) {
            if (excludeAssoc == NULL || excludeAssoc != assoc) {
                break;
            }
        }
        assoc = assoc->m_pNext;
    }
    return assoc != NULL;
}
}
#else
bool FUN_001f4998(u8* ped, u32* excludeAssoc) {
    u32* assoc = (u32*)AnimPlugin_GetAnimDataFirstWord(*(void**)(ped + 0x50));
    while (assoc != NULL) {
        if (gAnimManager == NULL) {
            CAnimManager_Alloc();
        }
        u8* animDef = FUN_00224f98(gAnimManager, *(s16*)((u8*)assoc + 0x32), *(s16*)(assoc + 0xC));
        if (assoc != NULL && ((assoc[2] & 0x10) == 0 || ((assoc[2] & 0x40000) != 0 && (*(u32*)(animDef + 8) & 0x10) == 0))) {
            if (excludeAssoc == NULL || excludeAssoc != assoc) {
                break;
            }
        }
        assoc = (u32*)*assoc;
    }
    return assoc != NULL;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C++" {
CPed* CPed::FindFightTarget() {
    return NULL;
}
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f4a60);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C++" {
void CPed::AlertNearbyPeds() {
    if (m_nPedState == 0x11) {
        return;
    }
    CPedHostInfo* host = GetPedHostInfo();
    s32 idx = host->GetAnimGroupId();
    CPedAnimGroupInfo* animGroups =
        *reinterpret_cast<CPedAnimGroupInfo**>(D_00481960 + 8);
    CPedStats* stats = FUN_00120d50(&animGroups[idx], this);
    if (static_cast<u8>(stats->m_nPedStatsFlags) == 0) {
        return;
    }
    for (s32 i = 0; i < static_cast<s32>(m_nNumNearPeds); i++) {
        CPed* other = m_apNearPeds[i];
        CVectorPad delta = other->m_matrix.pos - m_matrix.pos;
        if (delta.MagnitudeSqr() < 16.0f &&
            CPed_IsFacingEntity(2.0943952f, other, this) != 0) {
            s32 unk = 0;
            if (FUN_001d5878(other, this, &unk) != 0) {
                CPed_ReactToAttack(other, this);
            }
        }
    }
}
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f4a70);
#endif


} // extern "C"
