#include "common.h"
#include "CPool.h"
#include "CVector.h"
#include "CAutomobile.h"
#include "CCutsceneMgr.h"
#include "CPlayerInfo.h"
#include "CPed.h"
#include "CFire.h"
#include "General.h"

// CPathFind.h declares D_00487490 as CPathFind*; this unit keeps its legacy
// array declaration for older functions, so suppress the header's declaration.
#define D_00487490 D_00487490_PathFindHeaderDecl
#include "CPathFind.h"
#undef D_00487490
#include "CModelInfo.h"
#define CCAMERA_NO_RAW_CAMERA_GLOBAL
#include "CCamera.h"
#undef CCAMERA_NO_RAW_CAMERA_GLOBAL

extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
extern CPathFind* g_pThePaths __asm__("D_00487490");

static inline f32 sqrtf(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 fabsf_c(f32 x) {
    return __builtin_fabsf(x);
}

extern "C" {
extern u8 PlayerInFocus __asm__("D_004CD128");
extern CCutsceneMgr* gGameState __asm__("D_0048F820");
extern s32 CGame_currArea __asm__("D_00489F7C");
extern u8 D_0048A994;
extern s32 CCarCtrl_NumRandomCars __asm__("D_0048A96C");
extern f32 CCarCtrl_CarDensityMultiplier __asm__("D_0048A968");
extern s32 CCarCtrl_NumLawEnforcerCars __asm__("D_0048A970");
extern s32 CCarCtrl_NumMissionCars __asm__("D_0048A974");
extern s32 CCarCtrl_NumParkedCars __asm__("D_0048A978");
extern s32 D_0048A97C;
extern s32 CCarCtrl_NumAmbulancesOnDuty __asm__("D_0048A980");
extern s32 CCarCtrl_NumFiretrucksOnDuty __asm__("D_0048A984");
extern s32 D_0048A988;
extern s32 D_0048A98C;
extern s32 D_0048A9A4;
extern s32 ms_numModelInfos __asm__("D_004CD10C");
extern s32 D_0048A998;
extern s32 D_0048A9A8;
extern s32 D_0048A61C;
extern s32 TheCamera_m_WideScreenOn __asm__("D_006F4D14");
extern u8 D_00716600[];
extern s32 gFireManager[] __asm__("D_0051D7D0");
extern u8 D_004C8C00[];
extern s32 D_00718900[];
extern u32 D_00718908[];
extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern f32 ms_fTimeStep __asm__("D_004CD110");
extern u32 m_FrameCounter __asm__("D_004CD124");
extern u32 m_snPreviousTimeInMilliseconds __asm__("D_004CD16C");
extern u8 D_004CD61C;
extern u16 ms_nCurrentScanCode __asm__("D_00486468");
extern void** ms_modelInfoPtrs __asm__("D_00486518");
extern u32* D_00487490[];
extern f32 D_0048A680;
extern s32 D_0048A990;
extern s32 D_0048A9B4;
extern s32 D_0048A9C0;
extern u8 TheZones[] __asm__("D_00488C60");
extern u8 D_00487498[];
extern s32 gAnimManager __asm__("D_0048F048");
extern s32 D_004CD31C;
extern f32 D_006F4534;
extern f32 D_006F4538;
extern u8 D_004C8AA8[];
extern u8 D_004C8AC0[];
extern s32 D_0048A9AC;
extern u32 D_0048A9B0;
extern u32 D_0048A9B8;
extern u32 D_0048A9BC;
extern s32* gStreamingInfo __asm__("D_0048A9A0");
extern s32 (*D_004CD590)[25];
extern CPool* ms_pVehiclePool __asm__("D_00487A98");
extern s32 D_00749130[];
extern s32 D_0074D4F0[];
extern s32 D_0074D528[][25];
extern s32 D_0074DA40[][25];
extern s32 CGangs_Gang[][7] __asm__("D_006F3CA8");
extern u8 D_006F44D0[];
extern f32 TheCamera_m_matrix_up_z __asm__("D_006F44E8");
extern f32 TheCamera_m_matrix_pos_x __asm__("D_006F4500");
extern f32 TheCamera_m_matrix_pos_y __asm__("D_006F4504");
extern f32 TheCamera_m_matrix_pos_z __asm__("D_006F4508");
extern u8 TheCamera_ActiveCam __asm__("D_006F4520");
extern s32 D_006F45C4[];
extern f32 D_006F4CA0;

void CGameState_Alloc(void) __asm__("FUN_00472cf8");
void CCarCtrl_GenerateOneRandomCar(void) __asm__("FUN_00430290");
void FUN_0043be00(void);
u32 GetRandomNumber(void) __asm__("FUN_00408058");
s64 Mul64(u64 a, s32 b) __asm__("FUN_00443bc8");
s32 FUN_00432a38(s32 rating);
CPed* FUN_0024a430(void);
f32* FindPlayerCentreOfWorldForPlayer(u8 playerIdx);
s32 FUN_003aada0(CWanted* wanted);
s32 FUN_003aadb0(CWanted* wanted);
s32 FUN_003aade8(CWanted* wanted);
s32 FUN_003aae20(CWanted* wanted);
s32 FUN_003cba78(s32 mi);
void FUN_0040ada0(CVehicle* veh, u8 roadblockType);
s32 FUN_0047fc30(CPool* pool);
s32 FUN_0043b4a0(u8* veh);
s32 CVehicle_CanBeDeleted(CVehicle* veh) __asm__("FUN_003e69f0");
s32 IsThisCarBeingTargettedByAnyCrane(CVehicle* veh) __asm__("FUN_002612e8");
void CWorld_Remove(CEntity* ent, s32 b) __asm__("FUN_0018fa50");
s32 CVisibilityPlugins_GetClumpAlpha(RwObject* rwObj) __asm__("FUN_0036ed68");
s32 CEntity_GetIsOnScreen(CEntity* ent) __asm__("FUN_003c4318");
s32 CCamera_GetLookDirection(CCamera* cam) __asm__("FUN_003774a8");
s32 IsPointWithinHideOutGarage(CVectorPad* pos) __asm__("FUN_0025d998");
s32 FUN_00312ce0(u8* veh, s32 a);
s32 FUN_003155b8(u8* veh);
void SyncWeaponArcStartTime(CAutoPilot* ap) __asm__("FUN_002d1d90");
void SetFrictionMoveSpeed(void* phys, CVector* speed) __asm__("FUN_003562c0");
void SetPathControllerSpeed(f32 speed, u8* ap) __asm__("FUN_002d1230");
f32 FUN_00443ae8(u32 t);
s32 CCarCtrl_PickNextNodeAccordingStrategy(CVehicle* veh, s32 slot, s32 mode, s32 c) __asm__("FUN_00435fb8");
void CCarCtrl_PickNextNodeRandomly(CVehicle* pVehicle, s32 slot, CAutoPilotPathNode* pOutNode) __asm__("FUN_004361a8");
void CCarCtrl_PickNextNodeToChaseCar(f32 targetX, f32 targetY, CVehicle* pVehicle, s32 slot, CAutoPilotPathNode* pOutNode) __asm__("FUN_00436b88");
s32 CCarCtrl_PickNextNodeToFollowPath(CVehicle* vehicle, s32 slot, CAutoPilotPathNode* outNode) __asm__("FUN_00437408");
void CCarCtrl_Init(void) __asm__("FUN_004379e0");
void CCarCtrl_ReInit(void) __asm__("FUN_00437ae8");
void SetWeaponArcEnd(u8* ap, void* node, u8* veh, s32 c) __asm__("FUN_002d1a20");
void AdvancePathControllerSlots(u8* ap) __asm__("FUN_002d1370");
void UpdatePathControllerBounds(u8* ap) __asm__("FUN_002d17e8");
void FUN_0047fcc8(u8* ap);
f32 FUN_0047fc60(CAutoPilot* ap);
void CCarCtrl_ScanForPedDanger(CVehicle* veh) __asm__("FUN_00433eb0");
void CCarCtrl_SlowCarOnRailsDownForTrafficAndLights(CVehicle* veh) __asm__("FUN_00434178");
void SamplePathController(f32 t, u8* ap, CVectorPad* outPos, CVector* outSpeed) __asm__("FUN_002d16a8");
void CCarCtrl_DragCarToPoint(CVehicle* vehicle, CVectorPad* pos) __asm__("FUN_00437b98");
void CWorld_ClearScanCodes(void) __asm__("FUN_001943b8");
CSector* CWorld_GetSector(s32 x, s32 y) __asm__("FUN_00472698");
void CCarCtrl_SlowCarDownForPedsSectorList(f32 xMin, f32 yMin, f32 xMax, f32 yMax, f32 speed, CPtrListDoubleLink* list, CVehicle* veh, f32* pSpeed) __asm__("FUN_004342d8");
void CCarCtrl_SlowCarDownForCarsSectorList(f32 xMin, f32 yMin, f32 xMax, f32 yMax, f32 speed, CPtrListDoubleLink* list, CVehicle* veh, f32* pSpeed) __asm__("FUN_00434948");
s32 FUN_00288270(u8* veh);
void FUN_0042a9c8(u8* veh);
void CCarCtrl_SlowCarDownForOtherCar(f32 speed, CVehicle* other, CVehicle* veh, f32* pSpeed) __asm__("FUN_00434b68");
f32 CCarCtrl_TestCollisionBetween2MovingRects(CVehicle* pVehicleA, CVehicle* pVehicleB, f32 projectionX, f32 projectionY, CVector* pForwardA, CVector* pForwardB) __asm__("FUN_00434f20");
f32 CCarCtrl_FindAngleToWeaveThroughTraffic(f32 angleToTarget, f32 angleForward, CVehicle* pVehicle, CEntity* pTarget) __asm__("FUN_00435348");
u8* FUN_0024a2d0(void);
void CCarCtrl_SwitchVehicleToRealPhysics(CVehicle* pVehicle) __asm__("FUN_0043b558");
void SetEvasiveDive(u8* ped, u8* veh, s32 a) __asm__("FUN_00209cd0");
void SetEvasiveStep(u8* ped, u8* veh, s32 a) __asm__("FUN_00209908");
f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648");
f32 NormaliseAngle(f32 angle) __asm__("FUN_00369178");
void CPed_SetFlee(u8* ped, u8* veh, s32 t) __asm__("FUN_00205c20");
void SetMoveState(u8* ped, s32 a) __asm__("FUN_001ef918");
s32 IsPedPlayer(u8* ped) __asm__("FUN_0020c310");
s32 IsPedInControl(u8* ped) __asm__("FUN_001fd9e0");
void IncrementPedTemper(u8* ped, s32 a) __asm__("FUN_00237ff8");
void CPed_SetLookFlag(u8* ped, u8* veh, s32 a, s32 b, s32 c) __asm__("FUN_001f0d68");
void CPed_SetLookTimer(u8* ped, s32 a) __asm__("FUN_00203a70");
void CCarCtrl_WeaveThroughCarsSectorList(CPtrListDoubleLink* list, CVehicle* pVehicle, CEntity* pTarget, f32 xMin, f32 yMin, f32 xMax, f32 yMax, f32* pLeft, f32* pRight) __asm__("FUN_004357d0");
void CCarCtrl_WeaveThroughPedsSectorList(CPtrListDoubleLink* list, CVehicle* pVehicle, CEntity* pTarget, f32 xMin, f32 yMin, f32 xMax, f32 yMax, f32* pLeft, f32* pRight) __asm__("FUN_00435cc0");
void CCarCtrl_WeaveThroughObjectsSectorList(CPtrListDoubleLink* list, CVehicle* pVehicle, f32 xMin, f32 yMin, f32 xMax, f32 yMax, f32* pLeft, f32* pRight) __asm__("FUN_00435e38");
void FUN_0047fcf0(CVehicle* other, CVehicle* veh, f32* pLeft, f32* pRight);
void FUN_00480028(CPed* ped, CVehicle* veh, f32* pLeft, f32* pRight);
void FUN_004801a8(CObject* obj, CVehicle* veh, f32* pLeft, f32* pRight);
void SetRandomSeed(s16 seed) __asm__("FUN_00408028");
u8 CCarCtrl_FindPathDirection(s32 prevNode, s32 curNode, s32 nextNode) __asm__("FUN_004369d0");
void FUN_00266e80(f32 distLimit, void* pathFind, s32 a, CVector* pos, s32 nodeIdx, CVector* target, void* outNodes, u16* outCount, s32 maxNodes);
void DoPathSearch(f32 distLimit, CPathFind* paths, u8 type, CVectorPad* startPos, s32 startNodeId, CVectorPad* targetPos, CPathNode** outNodes, s16* pNumNodes, s16 maxNumNodes, void* vehicle, f32* pDist, s32 targetNodeId, s32 extra) __asm__("FUN_00266e80");
void FUN_00266bc0(CVector* outPos, void* carLink);
CPathNode* CCarCtrl_FindNextNodeInDirection(CPathNode* pCurNode, CVectorPad* pDir, CPathNode* pPrevNode) __asm__("FUN_004371e8");
void FUN_002d1320(u8* ap);
s32 FUN_002b8d00(f32 minZ, const CVectorPad* top, CColPoint* outPoint, CStoredCollPoly* poly) __asm__("FUN_002b8d00");
bool CCarCtrl_ThisRoadObjectCouldMove(s16 modelIndex) __asm__("FUN_0043c928");
s32 CWorld_ProcessVerticalLine(f32 z, const CVector* pos, CColPoint* colPoint, CEntity** entity,
                               s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies,
                               s32 seeThrough, CStoredCollPoly* poly, s32 ignore) __asm__("FUN_001921a0");
s64 FUN_0043c928(void);
f32 FUN_00449d60(f32 x);
f32 GameCos(f32 x) __asm__("FUN_0044a0e0");
f32 GameSin(f32 x) __asm__("FUN_0044a2d0");
void CPlaceable_SetPosn(f32 x, f32 y, f32 z, u8* ent) __asm__("FUN_00472688");
void FUN_0024a150(CVector* outPos);
void FUN_0043a0a8(f32 tx, f32 ty, u8* veh, f32* pSwerve, f32* pAccel, f32* pBrake);
void FUN_0043a320(u8* veh, f32* pSwerve, f32* pAccel, f32* pBrake, s32* pHandbrake);
void FUN_0043a6a0(u8* veh);
void FUN_0043ad78(u8* veh);
void FUN_00439ce0(u8* veh, f32* pSwerve, f32* pAccel, f32* pBrake, s32* pHandbrake);
void FUN_0043c968(u8* veh);
void FUN_0043d8f8(u8* veh);

// Clean typed entry points for the AI steering helpers (retail symbol linkage preserved).
CVehicle* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
CVectorPad FindPlayerCoors(void) __asm__("FUN_0024a150");
CVectorPad* FindPlayerSpeed(void) __asm__("FUN_0024a238");
s32 TrafficLights_ShouldCarStopForBridge(CVehicle* vehicle) __asm__("FUN_003155b8");
void CCarCtrl_SteerAICarWithPhysics_OnlyMission(CVehicle* vehicle, f32* pSwerve, f32* pAccel, f32* pBrake, s32* pHandbrake) __asm__("FUN_00438420");
void CCarCtrl_SteerAICarWithPhysicsFollowPath(CVehicle* vehicle, f32* pSwerve, f32* pAccel, f32* pBrake, s32* pHandbrake) __asm__("FUN_00438a80");
void CCarCtrl_SteerAICarWithPhysicsHeadingForTarget(f32 targetX, f32 targetY, CVehicle* vehicle, CEntity* target, f32* pSwerve, f32* pAccel, f32* pBrake, s32* pHandbrake) __asm__("FUN_00439580");
void CCarCtrl_SteerAICarWithPhysicsTryingToBlockTarget(f32 targetX, f32 targetY, f32 targetSpeedX, f32 targetSpeedY, CVehicle* vehicle, f32* pSwerve, f32* pAccel, f32* pBrake, s32* pHandbrake) __asm__("FUN_00439928");
void CCarCtrl_SteerAICarWithPhysicsTryingToBlockTarget_Stop(f32 targetX, f32 targetY, f32 targetSpeedX, f32 targetSpeedY, CVehicle* vehicle, f32* pSwerve, f32* pAccel, f32* pBrake, s32* pHandbrake) __asm__("FUN_00439a40");
void CCarCtrl_SteerAIBoatWithPhysicsHeadingForTarget(f32 targetX, f32 targetY, CVehicle* vehicle, f32* pSwerve, f32* pAccel, f32* pBrake) __asm__("FUN_0043a0a8");
void CCarCtrl_SteerAIHeliTowardsTargetCoors(CVehicle* vehicle) __asm__("FUN_0043a6a0");
void CCarCtrl_SteerAIBoatWithPhysicsAttackingPlayer(CVehicle* vehicle, f32* pSwerve, f32* pAccel, f32* pBrake, s32* pHandbrake) __asm__("FUN_0043a320");
void CCarCtrl_SteerAIPlaneTowardsTargetCoors(CVehicle* vehicle) __asm__("FUN_0043ad78");
void CCarCtrl_SteerAICarBlockingPlayerForwardAndBack(CVehicle* vehicle, f32* pSwerve, f32* pAccel, f32* pBrake, s32* pHandbrake) __asm__("FUN_00439ce0");
void CCarCtrl_SteerAICarMission27(CVehicle* vehicle) __asm__("FUN_0043c968");
void CCarCtrl_SteerAICarMission30(CVehicle* vehicle) __asm__("FUN_0043d8f8");
void FUN_00266cf0(void* carLink, s8* outX, s8* outY);
s32 FUN_0026b5a8(void* carLink);
void GetCarPathLinkDirection(CCarPathLink* link, s8* outX, s8* outY) __asm__("FUN_00266cf0");
f32 GetCarPathLinkOneWayLaneOffset(CCarPathLink* link) __asm__("FUN_0026b5a8");
CVectorPad GetCarPathLinkCentrePosition(CCarPathLink* link) __asm__("FUN_00266bc0");
f32 CCarCtrl_FindMaxSteerAngle(CVehicle* vehicle) __asm__("FUN_00438a50");
s32 TrafficLights_ShouldCarStopForLight(CVehicle* vehicle, s32 bSkip) __asm__("FUN_00312ce0");
void CarAI_CarHasReasonToStop(CVehicle* vehicle) __asm__("FUN_0042a9c8");
void CarAI_TellOccupantsToLeaveCar(CVehicle* vehicle) __asm__("FUN_0042ad80");
f32 FUN_00438a50(u8* veh);
f32 CCarCtrl_FindSpeedMultiplier(f32 angleChange, f32 minAngle, f32 maxAngle, f32 coef) __asm__("FUN_00438060");
void CCarCtrl_SteerAICarWithPhysics(CVehicle* vehicle) __asm__("FUN_004380e0");
s32 CVehicle_IsUpsideDown(u8* veh) __asm__("FUN_003e9878");
void FUN_0042ad80(u8* veh);
CEntity* FindPlayerEntity(void) __asm__("FUN_0024a350");
void CBoat_FireGun(CVehicle* veh) __asm__("FUN_002cf908");
f32 PowF(f32 base, f32 exp) __asm__("FUN_0044aa28");
s32 FUN_00269600(f32 fx, f32 fy, void* pathFind, CVectorPad* pos, s32 a);
void FUN_0043bac8(u8* veh, void* node1, void* node2);
void FUN_002d1bc0(u8* ap, void* n1, void* n2, u8* veh, s32 b);
void FUN_002d1e40(u8* ap, u8* veh, void* pos);
void FUN_00267208(void* pathFind, CVectorPad* pos, u8* ap, s16* outCount);
f32 FUN_00129ef0(CVector* p1, CVector* p2, u8* p3);
u32 FUN_00408de0(void* mgr);
void FUN_003cbeb8(s32 mi);
void* FUN_00408ca0(void* mgr, CVectorPad* pos, f32* pDist);
void CStreaming_RequestModel(s32 mi, s32 flags, void* msg) __asm__("FUN_003cb900");
s32 FUN_0043c130(s32 mi, CVectorPad* targetPos);
s32 FUN_002bd4d8(void* fireMgr);
void* FUN_002bd520(void* fireMgr, CVectorPad* pos, f32* pDist, s32 b);
s32 FUN_00267928(f32 x, f32 y, f32 fx, f32 fy, f32 maxDist, f32 minDist, void* pathFind, s32 type, CVector* outPos, s32* outNode1, s32* outNode2, f32* outT, s32 a, s32 b);
void CWorld_FindObjectsKindaColliding(f32 radius, const void* pos, s32 check2DOnly, s16* outCount, s16 maxCount, CEntity** outEntities, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies) __asm__("FUN_00195380");
u8* CAutomobile_Construct(void* mem, s32 mi, s32 a, s32 b) __asm__("FUN_001337f0");
s32 FUN_0043b858(u8* veh, CVectorPad* pos, s32 unused);
f32 FUN_003c4b08(u8* ent);
void CWorld_Add(void* ent) __asm__("FUN_0018f8f8");
void FUN_0042ad50(u8* veh);
void FUN_0042ad20(u8* veh);
f32* FUN_0024a238(void);
void CTheZones_GetZoneInfoForTimeOfDay(void* zones, CVectorPad* pos, u16* outFreqs) __asm__("FUN_00368260");
u32 GetMainHeap(void) __asm__("FUN_002bb658");
u32 CSimpleAllocator_GetFreeSpace(u32 a) __asm__("FUN_002bc1a8");
u64 CStreaming_GetModelFlags(s32 mi) __asm__("FUN_003cbdc8");
s32 FindNodeClosestToCoors(f32 distLimit, void* pathFind, CVector* pos, s32 a, s32 b, s32 c, s32 d, s32 type, s32 e) __asm__("FUN_00268880");
s32 CCarCtrl_OkToCreateVehicleAtThisPosition(void) __asm__("FUN_0043c938");
s32 FUN_00432800(u16* zoneFreqs);
s32 FUN_00432bb0(s32 rating);
s32 FUN_00432888(u16* zoneFreqs, s32* outRating);
s32 CTheZones_FindInfoZoneForPosition(void* zones, CVectorPad* pos) __asm__("FUN_00367bb0");
u8* CBike_Construct(void* mem, s32 mi, s32 a) __asm__("FUN_00335298");
u8* CBmx_Construct(void* mem, s32 mi, s32 a) __asm__("FUN_0024ebc8");
u8* FUN_0019c200(void* mem, s32 mi, s32 a);
u8* CHeli_Construct(void* mem, s32 mi, s32 a) __asm__("FUN_00401b58");
f32 RandFloat01(void) __asm__("FUN_004080b8");
u8 FUN_0042b1c0(u8* veh);
s8 FUN_0042b210(u8* veh);
u8 FindPoliceCarMissionForWantedLevel(u8* veh) __asm__("FUN_0042b050");
u8 FUN_0042b140(u8* veh);
void CColPoint_Assign(CVector* outNorm, const void* colPoint) __asm__("FUN_00108d58");
s32 CWaterLevel_GetWaterLevel(f32 x, f32* outZ, s32 a) __asm__("FUN_0026ee50");
s32 FUN_001a7d68(s16 mi);
void FUN_003c61e0(u8* ent, CVector* norm);
void CVehicle_ChangeLawEnforcerState(u8* veh, s32 a) __asm__("FUN_003ea0e0");
void CVisibilityPlugins_SetClumpAlpha(u32 x, s32 a) __asm__("FUN_0036ed60");
void FUN_003955d0(void* miPtr, u8* c1, u8* c2);
void FUN_0042abb0(u8* veh);
void FUN_003e90e8(u8* veh);
s32 FUN_001a7e08(s16 mi);
void CAnimManager_Alloc(s32 a) __asm__("FUN_0046fe00");
s32 CAnimManager_GetAnimationBlockIndex(s32 txd, void* name) __asm__("FUN_00224e48");
void FUN_003e91b0(u8* veh, s32 idx);
u8* CVehicle_GetPassenger(u8* veh, s32 idx) __asm__("FUN_003f3968");
s32 GetVehicleAppearance(u8* veh) __asm__("FUN_003e6938");
void SetRGBA(u8* col, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_003287d8");
void FUN_00395190(void* miPtr, u8* c1, u8* c2);
s32 CPopulation_AddDeadPedInFrontOfCar(CVector* pos, u8* veh) __asm__("FUN_002b3020");
void FUN_00356288(f32 x, f32 y, f32 z, u8* ent);
void SetPedObjectiveWithTarget(u8* ped, s32 a, u8* veh) __asm__("FUN_003bb670");
void CPed_SetLastPedState(u8* ped, s32 a) __asm__("FUN_002190c0");
void CEntity_RegisterReference(u8* ent, void* ptr) __asm__("FUN_0036d480");
s32 FUN_00432788(u16* zoneFreqs);
s32 FUN_00432be8(void);
s32 FUN_00432e20(s32 gang);

struct CAccident {
    CPed* m_pVictim; // 0x00
};

extern CVehicle* apCarsToKeep[2] __asm__("D_00718900");
extern u32 aCarsToKeepTime[2] __asm__("D_00718908");

s32 PathFind_FindNodeClosestToCoors(f32 dirX, f32 dirY, CPathFind* paths, CVectorPad* pos, s32 type) __asm__("FUN_00269600");
void SetAutoPilotPathNodes(CAutoPilot* ap, CAutoPilotPathNode* node1, CAutoPilotPathNode* node2, CVehicle* veh, s32 b) __asm__("FUN_002d1bc0");
void SetAutoPilotDestinationCoors(CAutoPilot* ap, CVehicle* veh, CVectorPad* pos) __asm__("FUN_002d1e40");
void RemoveOnePathNode(CAutoPilot* ap) __asm__("FUN_002d1320");
void PathFind_RemoveBadStartNode(CPathFind* paths, CVectorPad* pos, CPathNode** outNodes, s16* pNumNodes) __asm__("FUN_00267208");
s32 PathFind_GenerateCarCreationCoors(f32 x, f32 y, f32 fx, f32 fy, f32 maxDist, f32 minDist, CPathFind* paths, s32 type, CVectorPad* outPos, s32* outNode1, s32* outNode2, f32* outT, s32 a, s32 b) __asm__("FUN_00267928");
f32 Collision_DistToLine(const CVector* p1, const CVector* p2, const CVectorPad* p3) __asm__("FUN_00129ef0");
void SetRandomSeed(s16 seed) __asm__("FUN_00408028");
void CarAI_AddFiretruckOccupants(CVehicle* veh) __asm__("FUN_0042ad50");
void CarAI_AddAmbulanceOccupants(CVehicle* veh) __asm__("FUN_0042ad20");
s32 CStreaming_HasModelLoaded(s32 mi) __asm__("FUN_003cba78");
void CStreaming_SetModelIsDeletable(s32 mi) __asm__("FUN_003cbeb8");
void CStreaming_RequestModel(s32 mi, s32 flags, void* msg) __asm__("FUN_003cb900");
s32 CAccidentManager_CountActiveAccidents(void* mgr) __asm__("FUN_00408de0");
CAccident* CAccidentManager_FindNearestAccident(void* mgr, CVectorPad* pos, f32* pDist) __asm__("FUN_00408ca0");
s32 CFireManager_HasActiveFire(void* mgr) __asm__("FUN_002bd4d8");
CFire* CFireManager_FindNearestFire(void* mgr, CVectorPad* pos, f32* pDist, s32 bOnlyWithFlames) __asm__("FUN_002bd520");
CVehicle* CVehicle_NewFromPool(s32 size) __asm__("FUN_003e68e0");
CVehicle* CreateAutomobileFromModel(void* mem, s32 modelIndex, s32 a, s32 b) __asm__("FUN_001337f0");
CPed* FindPlayerPed(void) __asm__("FUN_0024a430");

void CCarCtrl_RegisterVehicleOfInterest(CVehicle* pVehicle) __asm__("FUN_0043b370");
void CCarCtrl_JoinCarWithRoadSystem(CVehicle* pVehicle) __asm__("FUN_0043b580");
s32 CCarCtrl_JoinCarWithRoadSystemGotoCoors(CVehicle* pVehicle, CVectorPad* targetPos, s32 unused) __asm__("FUN_0043b858");
void CCarCtrl_FindLinksToGoWithTheseNodes(CVehicle* pVehicle, CAutoPilotPathNode* pNode1, CAutoPilotPathNode* pNode2) __asm__("FUN_0043bac8");
void CCarCtrl_GenerateEmergencyServicesCar(void) __asm__("FUN_0043be00");
s32 CCarCtrl_GenerateOneEmergencyServicesCar(s32 mi, CVectorPad* targetPos) __asm__("FUN_0043c130");

s32 CCarCtrl_ChooseCarRating(u16* zoneFreqs) __asm__("FUN_00432788");
s32 CCarCtrl_ChooseBoatRating(u16* zoneFreqs) __asm__("FUN_00432800");
s32 CCarCtrl_ChooseModel(u16* zoneFreqs, s32* outRating) __asm__("FUN_00432888");
s32 CCarCtrl_ChooseCarModel(s32 rating) __asm__("FUN_00432a38");
s32 CCarCtrl_ChooseCarModelToLoad(s32 rating) __asm__("FUN_00432b38");
s32 CCarCtrl_ChoosePoliceCarModel(void) __asm__("FUN_00432be8");

bool CCarCtrl_ShouldIgnoreDisabledPathNodes(CVehicle* veh) __asm__("FUN_004300e0");
void CCarCtrl_GenerateRandomCars(void) __asm__("FUN_00430148");

void CCarCtrl_RemoveDistantCars(void) __asm__("FUN_00433008");
void CCarCtrl_RemoveCarsIfThePoolGetsFull(void) __asm__("FUN_00433188");
void CCarCtrl_PossiblyRemoveVehicle(CVehicle* veh) __asm__("FUN_00433378");
s32 CCarCtrl_CountCarsOfType(s32 modelIndex) __asm__("FUN_00433890");
void CCarCtrl_UpdateCarOnRails(CVehicle* veh, bool bInit) __asm__("FUN_00433918");
f32 CCarCtrl_FindMaximumSpeedForThisCarInTraffic(CVehicle* veh) __asm__("FUN_00433ae8");

#ifdef NON_MATCHING
bool CCarCtrl_ShouldIgnoreDisabledPathNodes(CVehicle* veh) {
    CPlayerInfo* player = &gPlayers[PlayerInFocus];
    if ((veh->m_vehType == 13 || veh->m_vehType == 24) &&
        player->m_pPed->m_nWantedLevel > 0) {
        return true;
    }
    return (veh->m_nFlags268 & 0x10000000ULL) != 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_004300e0);
#endif

#ifdef NON_MATCHING
void CCarCtrl_GenerateRandomCars(void) {
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    if (gGameState->m_bRunning != 0 || CGame_currArea == 4) {
        D_0048A994 = 2;
        return;
    }
    if (CCarCtrl_NumRandomCars < 30) {
        if (D_0048A994 == 0) {
            for (s32 i = 0; i < 6; i++) {
                CCarCtrl_GenerateOneRandomCar();
            }
        } else {
            D_0048A994--;
            if (D_0048A994 == 0) {
                for (s32 i = 0; i < 100; i++) {
                    CCarCtrl_GenerateOneRandomCar();
                    CCarCtrl_GenerateOneRandomCar();
                    CCarCtrl_GenerateOneRandomCar();
                }
                D_004CD61C = 20;
            }
        }
    }
    if ((m_snTimeInMilliseconds & 0xFFFFF000) != (m_snPreviousTimeInMilliseconds & 0xFFFFF000)) {
        FUN_0043be00();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00430148);
#endif

#ifdef NON_MATCHING
void CCarCtrl_GenerateOneRandomCar(void) {
    u32 playerIdx = PlayerInFocus;
    CPlayerInfo* player = &gPlayers[playerIdx];
    bool bEmergency = false;
    CAutoPilotPathNode node1;
    node1.m_nAttachedNode = 0;
    node1.m_nLinkIndex = 0;
    node1.m_nDirection = 0;
    node1.m_pad05 = 0;
    CAutoPilotPathNode node2;
    node2.m_nAttachedNode = 0;
    node2.m_nLinkIndex = 0;
    node2.m_nDirection = 0;
    node2.m_pad05 = 0;
    bool bTopDownCamera = false;

    CVectorPad playerPos = *reinterpret_cast<CVectorPad*>(FindPlayerCentreOfWorldForPlayer(playerIdx));
    CVectorPad playerSpd = *reinterpret_cast<CVectorPad*>(FUN_0024a238());

    u16 zoneFreqs[40];
    CTheZones_GetZoneInfoForTimeOfDay(TheZones, &playerPos, zoneFreqs);
    f32 density = (f32)(s32)((f32)zoneFreqs[0] * player->m_fRoadDensity);
    player->m_nTrafficMultiplier = (s16)(s32)density;
    if ((f32)((s32)density & 0xFFFF) * CCarCtrl_CarDensityMultiplier * D_0048A680 <= (f32)CCarCtrl_NumRandomCars) {
        return;
    }
    if (D_0048A9A8 <= CCarCtrl_NumRandomCars + CCarCtrl_NumLawEnforcerCars + CCarCtrl_NumMissionCars + CCarCtrl_NumParkedCars + CCarCtrl_NumAmbulancesOnDuty + CCarCtrl_NumFiretrucksOnDuty) {
        return;
    }
    if (CSimpleAllocator_GetFreeSpace(GetMainHeap()) < 0x19000) {
        return;
    }

    CPed* playerPed = player->m_pPed;
    s32 wantedLevel = playerPed->m_nWantedLevel;
    if (wantedLevel > 1 &&
        CCarCtrl_NumLawEnforcerCars < (s32)playerPed->m_nMaxLawEnforcerVehicles &&
        playerPed->m_nCurrentCops < playerPed->m_nMaxCops &&
        CGame_currArea == 0) {
        u32 rnd = GetRandomNumber();
        switch (wantedLevel) {
        case 2:
            bEmergency = (rnd & 0xFFFF) % 31 > 15;
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            bEmergency = true;
            break;
        }
    }

    s32 rating = 0;
    s32 model = -1;
    s32 tries = 0;
    if (bEmergency) {
        model = FUN_00432be8();
        rating = (model == 0xBF) ? 24 : 13;
    } else {
        do {
            model = FUN_00432888(zoneFreqs, &rating);
            if (model == -1) {
                return;
            }
            tries++;
        } while ((rating == 13 || rating == 24) && wantedLevel > 0 && tries < 5);
        if (rating == 13 && FUN_00432be8() == 0xBF) {
            model = 0xBF;
            rating = 24;
        }
    }

    if (model >= 0 && (CStreaming_GetModelFlags(model) & 2) != 0) {
        return;
    }

    f32 dirX, dirY, distMax, cosAngle;
    s32 bUseDir = 1;
    if (TheCamera.GetForward().z < -0.9f) {
        dirX = 0.707f;
        dirY = 0.707f;
        bTopDownCamera = true;
        bUseDir = 1;
        cosAngle = -1.0f;
        distMax = 55.0f;
    } else {
        CVehicle* playerVehicle = reinterpret_cast<CVehicle*>(FUN_0024a2d0());
        if (playerVehicle == NULL) {
            bUseDir = 1;
            dirX = TheCamera.CamFrontXNorm;
            dirY = TheCamera.CamFrontYNorm;
            if ((m_FrameCounter & 1) == 0) {
                cosAngle = 0.707f;
                distMax = TheCamera.GenerationDistMultiplier * 110.0f;
            } else {
                bUseDir = 0;
                cosAngle = 0.707f;
                distMax = 40.0f;
            }
        } else {
            f32 vx = playerVehicle->m_vecFrictionMoveSpeed.x;
            f32 vy = playerVehicle->m_vecFrictionMoveSpeed.y;
            f32 spd = sqrtf(vx * vx + vy * vy);
            if (spd > 0.4f) {
                dirX = vx / spd;
                dirY = vy / spd;
                u32 m = m_FrameCounter & 3;
                if (m < 2) {
                    bUseDir = 1;
                    cosAngle = 0.85f;
                    distMax = TheCamera.GenerationDistMultiplier * 110.0f;
                } else if (m == 3) {
                    bUseDir = 0;
                    cosAngle = 0.707f;
                    distMax = 40.0f;
                } else {
                    bUseDir = 1;
                    cosAngle = 0.707f;
                    distMax = TheCamera.GenerationDistMultiplier * 110.0f;
                }
            } else if (spd > 0.1f) {
                dirX = vx / spd;
                dirY = vy / spd;
                u32 m = m_FrameCounter & 3;
                if (m == 0) {
                    bUseDir = 1;
                    cosAngle = 0.85f;
                    distMax = TheCamera.GenerationDistMultiplier * 110.0f;
                } else if (m == 1) {
                    bUseDir = 1;
                    cosAngle = 0.707f;
                    distMax = TheCamera.GenerationDistMultiplier * 110.0f;
                } else {
                    bUseDir = 0;
                    cosAngle = 0.707f;
                    distMax = 40.0f;
                }
            } else {
                bUseDir = 1;
                dirX = TheCamera.CamFrontXNorm;
                dirY = TheCamera.CamFrontYNorm;
                if ((m_FrameCounter & 1) == 0) {
                    cosAngle = 0.707f;
                    distMax = TheCamera.GenerationDistMultiplier * 110.0f;
                } else {
                    bUseDir = 0;
                    cosAngle = 0.707f;
                    distMax = 40.0f;
                }
            }
        }
    }

    CVector curPos;
    FUN_0024a150(&curPos);
    CPathFind* paths = g_pThePaths;
    s32 closestNode = FindNodeClosestToCoors(TheCamera.GenerationDistMultiplier * 110.0f, paths, &curPos, 0, 0, 0, 0, 2, 0);
    if (closestNode == -1) {
        return;
    }
    bool bIgnoreDisabled = false;
    if (rating == 13 || rating == 24) {
        bIgnoreDisabled = (wantedLevel > 0);
    }
    CPathNode* pathNodes = paths->m_pathNodes;
    CVector spawnPos;
    s32 n1Idx, n2Idx;
    f32 t;
    if (FUN_00267928(playerPos.x, playerPos.y, dirX, dirY, distMax, cosAngle, paths, bUseDir,
                     &spawnPos, &n1Idx, &n2Idx, &t, bIgnoreDisabled,
                     (pathNodes[closestNode].m_flags >> 8) & 1) == 0) {
        return;
    }

    bool bWater = false;
    u8 d1 = D_00487498[(pathNodes[n2Idx].m_flags >> 12) & 3];
    u8 d2 = D_00487498[(pathNodes[n1Idx].m_flags >> 12) & 3];
    u8 minDensity = (d2 < d1) ? d2 : d1;
    if (CCarCtrl_OkToCreateVehicleAtThisPosition() == 0) {
        return;
    }
    if (minDensity < (GetRandomNumber() & 0xF)) {
        return;
    }

    if ((pathNodes[n1Idx].m_flags & 0x100) != 0) {
        if (D_0048A9C0 == 0) {
            return;
        }
        bWater = true;
        if (rating == 13 || rating == 24) {
            model = 0xDB;
            rating = 23;
            if (FUN_003cba78(0xDB) == 0) {
                CStreaming_RequestModel(0xDB, 4, D_004C8AA8);
                return;
            }
        } else {
            s32 boatTries = 10;
            do {
                boatTries--;
                s32 r = FUN_00432800(zoneFreqs);
                rating = r;
                model = FUN_00432bb0(r);
                if (model != -1 && FUN_003cba78(model) != 0) break;
            } while (boatTries > 0);
            if (boatTries == 0) {
                return;
            }
        }
    }

    if (!bWater) {
        s32 z1 = CTheZones_FindInfoZoneForPosition(TheZones, &playerPos);
        s32 z2 = CTheZones_FindInfoZoneForPosition(TheZones, reinterpret_cast<CVectorPad*>(&spawnPos));
        if (z1 != z2) {
            u16 spawnFreqs[40];
            CTheZones_GetZoneInfoForTimeOfDay(TheZones, reinterpret_cast<CVectorPad*>(&spawnPos), spawnFreqs);
            if (bEmergency) {
                model = FUN_00432be8();
                rating = (model == 0xBF) ? 24 : 13;
            } else {
                s32 rTries = 0;
                do {
                    model = FUN_00432888(spawnFreqs, &rating);
                    if (model == -1) {
                        return;
                    }
                    rTries++;
                } while ((rating == 13 || rating == 24) && wantedLevel > 0 && rTries < 5);
            }
            if (rating == 13 && FUN_00432be8() == 0xBF) {
                model = 0xBF;
                rating = 24;
            }
        }
    }

    s16 colCount[8];
    colCount[0] = 0;
    CWorld_FindObjectsKindaColliding(bWater ? 40.0f : 10.0f, &spawnPos, 1, colCount, 2, NULL, 0, 1, 1, 0, 0);
    if (colCount[0] != 0) {
        return;
    }

    CPathNode* node1Path = &pathNodes[n1Idx];
    CPathNode* node2Path = &pathNodes[n2Idx];
    u16* links = paths->m_connections;
    s16* linkCarIdx = paths->m_carPathConnections;
    CCarPathLink* carLinks = paths->m_carPathLinks;
    s16 baseLink = node1Path->m_firstLink;
    u32 numLinks = node1Path->NumLinks();
    s32 linkIdx = 0;
    for (; linkIdx < (s32)numLinks; linkIdx++) {
        if ((links[baseLink + linkIdx] & 0x3FFF) == (u32)n2Idx) break;
    }
    s16 carLink = linkCarIdx[baseLink + linkIdx];
    CCarPathLink* pCarLink = &carLinks[carLink];
    u32 maxLanes = ((pCarLink->m_attachedToNode & 0x3FFF) == (u32)n2Idx)
                       ? (pCarLink->m_flags & 7)
                       : ((pCarLink->m_flags >> 3) & 7);
    if (maxLanes == 0) {
        return;
    }

    CVehicle* vehicle = NULL;
    if (reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(model))->m_vehicleType == 6) {
        vehicle = reinterpret_cast<CVehicle*>(CBike_Construct(CVehicle_NewFromPool(0x6C0), model, 1));
    } else if (reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(model))->m_vehicleType == 8) {
        vehicle = reinterpret_cast<CVehicle*>(CBmx_Construct(CVehicle_NewFromPool(0x6F0), model, 1));
    } else if (reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(model))->m_vehicleType == 2) {
        vehicle = reinterpret_cast<CVehicle*>(FUN_0019c200(CVehicle_NewFromPool(0x4A0), model, 1));
    } else if (reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(model))->m_vehicleType == 9) {
        vehicle = reinterpret_cast<CVehicle*>(CHeli_Construct(CVehicle_NewFromPool(0x860), model, 1));
    } else if (reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(model))->m_vehicleType == 1) {
        vehicle = reinterpret_cast<CVehicle*>(FUN_0019c200(CVehicle_NewFromPool(0x4A0), model, 1));
    } else {
        vehicle = reinterpret_cast<CVehicle*>(CAutomobile_Construct(CVehicle_NewFromPool(0x820), model, 1, 1));
    }
    u8* veh = reinterpret_cast<u8*>(vehicle);

    node1.m_nAttachedNode = (s16)n1Idx;
    node2.m_nAttachedNode = (s16)n2Idx;
    if (rating == 23) {
        vehicle->AutoPilot.m_nTempAction = TEMPACT_NONE;
        vehicle->AutoPilot.m_nDrivingStyle = DRIVINGSTYLE_AVOID_CARS;
        s8 spd = (s8)(RandFloat01() * 4.0f + 12.0f);
        vehicle->AutoPilot.m_nCruiseSpeed = spd;
        vehicle->AutoPilot.m_fMaxTrafficSpeed = (f32)spd;
        vehicle->AutoPilot.m_nCarMission = FUN_0042b1c0(veh);
        vehicle->m_nFlags268 |= 0x1000ULL;
    } else if (rating == 13) {
        vehicle->AutoPilot.m_nTempAction = TEMPACT_NONE;
        vehicle->AutoPilot.m_nFlags |= 0x80000ULL;
        if (wantedLevel == 0) {
            vehicle->AutoPilot.m_nCarMission = MISSION_CRUISE;
            vehicle->AutoPilot.m_nDrivingStyle = DRIVINGSTYLE_STOP_FOR_CARS;
            s8 spd = (s8)(RandFloat01() * 4.0f + 12.0f);
            vehicle->AutoPilot.m_nCruiseSpeed = spd;
            vehicle->AutoPilot.m_fMaxTrafficSpeed = (f32)spd;
        } else {
            s8 spd = FUN_0042b210(veh);
            vehicle->AutoPilot.m_nCruiseSpeed = spd;
            vehicle->AutoPilot.m_fMaxTrafficSpeed = (f32)spd;
            vehicle->AutoPilot.m_nCarMission = FindPoliceCarMissionForWantedLevel(veh);
            vehicle->AutoPilot.m_nDrivingStyle = DRIVINGSTYLE_AVOID_CARS;
        }
        if (model == 0xC1) {
            vehicle->m_aColIndices1[0] = 0;
            vehicle->m_aColIndices1[1] = 0;
            vehicle->m_aColIndices1[2] = 0;
            vehicle->m_aColIndices2[0] = 0;
            vehicle->m_aColIndices2[1] = 0;
            vehicle->m_aColIndices2[2] = 0;
        }
        vehicle->m_nFlags268 |= 0x1000ULL;
    } else if (rating == 24) {
        vehicle->AutoPilot.m_nTempAction = TEMPACT_NONE;
        vehicle->AutoPilot.m_nFlags |= 0x80000ULL;
        if (wantedLevel == 0) {
            vehicle->AutoPilot.m_nCarMission = MISSION_CRUISE;
            vehicle->AutoPilot.m_nDrivingStyle = DRIVINGSTYLE_STOP_FOR_CARS;
            s8 spd = (s8)(RandFloat01() * 4.0f + 12.0f);
            vehicle->AutoPilot.m_nCruiseSpeed = spd;
            vehicle->AutoPilot.m_fMaxTrafficSpeed = (f32)spd;
        } else {
            s8 spd = FUN_0042b210(veh);
            vehicle->AutoPilot.m_nCruiseSpeed = spd;
            vehicle->AutoPilot.m_fMaxTrafficSpeed = (f32)spd;
            vehicle->AutoPilot.m_nCarMission = FUN_0042b140(veh);
            vehicle->AutoPilot.m_nDrivingStyle = DRIVINGSTYLE_AVOID_CARS;
        }
        vehicle->m_nFlags268 |= 0x1000ULL;
    } else {
        s8 spd = (s8)(RandFloat01() * 5.0f + 9.0f);
        if (rating == 3) {
            spd = (s8)(RandFloat01() * 6.0f + 12.0f);
        } else if (rating == 1) {
            spd = (s8)(RandFloat01() * 3.0f + 7.0f);
        }
        vehicle->AutoPilot.m_nCruiseSpeed = spd;
        CVehicleModelInfo* vehicleModel =
            reinterpret_cast<CVehicleModelInfo*>(CModelInfo::ms_modelInfoPtrs[vehicle->m_nModelIndex]);
        CColModel* colModel = vehicleModel->base.GetColModel();
        if (colModel->m_boundBox.m_vecMax.y - colModel->m_boundBox.m_vecMin.y > 10.0f || rating == 5) {
            vehicle->AutoPilot.m_nCruiseSpeed = (s8)(((s32)vehicle->AutoPilot.m_nCruiseSpeed * 3) / 4);
        }
        vehicle->AutoPilot.m_nCarMission = MISSION_CRUISE;
        vehicle->AutoPilot.m_nTempAction = TEMPACT_NONE;
        vehicle->AutoPilot.m_nDrivingStyle = DRIVINGSTYLE_STOP_FOR_CARS;
        vehicle->AutoPilot.m_fMaxTrafficSpeed = (f32)vehicle->AutoPilot.m_nCruiseSpeed;
    }

    if (vehicle->m_nModelIndex == 0xF4) {
        vehicle->m_nFlags268 |= 0x200000ULL;
    }
    node2.m_nLinkIndex = carLink;
    node1.m_pad05 = (u8)((GetRandomNumber() & 0xFFFF) % maxLanes);

    f32 segDx = node1Path->GetX() - node2Path->GetX();
    f32 segDy = node1Path->GetY() - node2Path->GetY();
    f32 segLen = sqrtf(segDx * segDx + segDy * segDy);
    CVehicleModelInfo* vehModel =
        reinterpret_cast<CVehicleModelInfo*>(CModelInfo::ms_modelInfoPtrs[vehicle->m_nModelIndex]);
    CColModel* vehColModel = vehModel->base.GetColModel();
    f32 halfLen = (vehColModel->m_boundBox.m_vecMax.y - vehColModel->m_boundBox.m_vecMin.y) * 0.5f + 1.0f;
    if (segLen * 0.5f < halfLen) {
        t = 0.5f;
    } else {
        f32 minT = halfLen / segLen;
        f32 maxT = 1.0f - minT;
        if (t < minT) t = minT;
        if (t > maxT) t = maxT;
    }
    node2.m_nDirection = ((s32)n2Idx <= n1Idx) ? 1 : -1;
    node2.m_pad05 = node1.m_pad05;

    if (node1Path->NumLinks() != 1) {
        s16 prevLink = carLink;
        u32 randIdx;
        do {
            u32 nl = node1Path->NumLinks();
            randIdx = (GetRandomNumber() & 0xFFFF) % nl;
            prevLink = linkCarIdx[node1Path->m_firstLink + randIdx];
        } while (prevLink == carLink);
        node1.m_nDirection = ((s32)(links[node1Path->m_firstLink + randIdx] & 0x3FFF) < n1Idx) ? -1 : 1;

        f32 z2 = node2Path->GetZ();
        f32 z1 = node1Path->GetZ();
        f32 fdx = node2Path->GetX() - node1Path->GetX();
        f32 fdy = node2Path->GetY() - node1Path->GetY();
        f32 fdz = z2 - z1;
        f32 flen2d = sqrtf(fdx * fdx + fdy * fdy);
        f32 rx = 1.0f, ry = fdy;
        if (flen2d != 0.0f) {
            rx = fdx / flen2d;
            ry = fdy / flen2d;
        }
        f32 flen3d = fdx * fdx + fdy * fdy + fdz * fdz;
        f32 fx = 1.0f, fy = fdy, fz = fdz;
        if (flen3d > 0.0f) {
            f32 inv = 1.0f / sqrtf(flen3d);
            fx = fdx * inv;
            fy = fdy * inv;
            fz = fdz * inv;
        }
        vehicle->m_matrix.up.x = fx;
        vehicle->m_matrix.up.y = fy;
        vehicle->m_matrix.up.z = fz;
        vehicle->m_matrix.right.x = ry;
        vehicle->m_matrix.right.y = -rx;
        vehicle->m_matrix.right.z = 0.0f;
        vehicle->m_matrix.at.x = 0.0f;
        vehicle->m_matrix.at.y = 0.0f;
        vehicle->m_matrix.at.z = 1.0f;
        node1.m_nLinkIndex = prevLink;

        vehicle->SetPosn(spawnPos.x, spawnPos.y, spawnPos.z);
        FUN_002d1bc0(reinterpret_cast<u8*>(&vehicle->AutoPilot), &node1, &node2, veh, 0);
        CVector initSpd;
        SamplePathController((f32)(m_snTimeInMilliseconds - vehicle->AutoPilot.m_nTimeEnteredCurve) /
                         (f32)vehicle->AutoPilot.m_nTimeToSpendOnCurrentCurve,
                     reinterpret_cast<u8*>(&vehicle->AutoPilot),
                     reinterpret_cast<CVectorPad*>(&spawnPos), &initSpd);

        f32 backDx = node1Path->GetX() - node2Path->GetX();
        f32 backDy = node1Path->GetY() - node2Path->GetY();
        f32 backDz = z1 - z2;
        f32 bScale = 2.0f / sqrtf(backDx * backDx + backDy * backDy + backDz * backDz);
        CVectorPad testPos;
        testPos.x = spawnPos.x + bScale * backDx;
        testPos.y = spawnPos.y + bScale * backDy;
        f32 estZ = z1 * (1.0f - t) + z2 * t;
        bool bHitGround = false;
        f32 hitZ = 1e9f;
        CVector hitNorm;
        if (!bWater) {
            testPos.z = estZ + 1.5f;
            CColPoint hitPos;
            CEntity* hitEntity;
            if (CWorld_ProcessVerticalLine(1000.0f, reinterpret_cast<const CVector*>(&testPos), &hitPos, &hitEntity, 1, 0, 0, 0, 1, 0, NULL, 0) != 0) {
                bHitGround = true;
                CColPoint_Assign(&hitNorm, &hitPos);
                hitZ = hitPos.m_vecPosition.z;
            }
            if (CWorld_ProcessVerticalLine(-1000.0f, reinterpret_cast<const CVector*>(&testPos), &hitPos, &hitEntity, 1, 0, 0, 0, 1, 0, NULL, 0) != 0 &&
                fabsf_c(hitPos.m_vecPosition.z - estZ) < fabsf_c(hitZ - estZ)) {
                bHitGround = true;
                CColPoint_Assign(&hitNorm, &hitPos);
                hitZ = hitPos.m_vecPosition.z;
            }
            testPos.z = estZ;
        } else {
            testPos.z = estZ;
            if (CWaterLevel_GetWaterLevel(testPos.x, &hitZ, 1) == 0) {
                goto cleanup;
            }
        }
        if (hitZ == 1e9f || fabsf_c(hitZ - testPos.z) > 7.0f) {
            goto cleanup;
        }
        if (CModelInfo::IsBoatModel(vehicle->m_nModelIndex) == 0) {
            testPos.z = hitZ + vehicle->GetHeightAboveRoad();
        } else {
            vehicle->m_nFlags260 |= 0x80000000000000ULL;
            testPos.z = hitZ;
        }
        vehicle->SetPosn(testPos.x, testPos.y, testPos.z);
        if (bHitGround) {
            FUN_003c61e0(veh, &hitNorm);
        }
        FUN_002d1bc0(reinterpret_cast<u8*>(&vehicle->AutoPilot), &node1, &node2, veh, 0);
        SamplePathController((f32)(m_snTimeInMilliseconds - vehicle->AutoPilot.m_nTimeEnteredCurve) /
                         (f32)vehicle->AutoPilot.m_nTimeToSpendOnCurrentCurve,
                     reinterpret_cast<u8*>(&vehicle->AutoPilot),
                     reinterpret_cast<CVectorPad*>(&spawnPos), &initSpd);
        CVectorPad scaledSpd;
        scaledSpd.x = initSpd.x * 0.016666668f;
        scaledSpd.y = initSpd.y * 0.016666668f;
        scaledSpd.z = initSpd.z * 0.016666668f;
        vehicle->SetFrictionMoveSpeed(scaledSpd);

        f32 relVx = scaledSpd.x - playerSpd.x;
        f32 relVy = scaledSpd.y - playerSpd.y;
        f32 relPx = spawnPos.x - playerPos.x;
        f32 relPy = spawnPos.y - playerPos.y;

        if (rating == 23) {
            CVehicle_ChangeLawEnforcerState(veh, 1);
            vehicle->m_nFlags = (vehicle->m_nFlags & ~0x1F0ULL) | 0x30ULL;
        } else if (rating == 13 || rating == 24) {
            u64 statusVal = (vehicle->AutoPilot.m_nCarMission == MISSION_CRUISE) ? 0x20ULL : 0x30ULL;
            vehicle->m_nFlags = (vehicle->m_nFlags & ~0x1F0ULL) | statusVal;
            CVehicle_ChangeLawEnforcerState(veh, 1);
        } else {
            u64 statusVal = bWater ? 0x30ULL : 0x20ULL;
            vehicle->m_nFlags = (vehicle->m_nFlags & ~0x1F0ULL) | statusVal;
        }
        CVisibilityPlugins_SetClumpAlpha(reinterpret_cast<u32>(vehicle->m_pRwObject), 0);

        if (vehicle->GetIsOnScreen() == 0) {
            f32 dx = playerPos.x - vehicle->m_matrix.pos.x;
            f32 dy = playerPos.y - vehicle->m_matrix.pos.y;
            f32 d = sqrtf(dx * dx + dy * dy);
            f32 limit = ((vehicle->m_nFlags260 & 0x80000000000000ULL) != 0) ? 90.0f : 60.0f;
            if (d > limit && !bTopDownCamera) {
                goto cleanup;
            }
        } else {
            f32 dx = playerPos.x - vehicle->m_matrix.pos.x;
            f32 dy = playerPos.y - vehicle->m_matrix.pos.y;
            f32 d = sqrtf(dx * dx + dy * dy);
            f32 maxD = TheCamera.GenerationDistMultiplier * 160.0f;
            if ((vehicle->m_nFlags260 & 0x80000000000000ULL) != 0) maxD *= 1.5f;
            if (d > maxD || d < TheCamera.GenerationDistMultiplier * 100.0f) {
                goto cleanup;
            }
            f32 camDx = TheCamera.GetPosition().x - vehicle->m_matrix.pos.x;
            f32 camDy = TheCamera.GetPosition().y - vehicle->m_matrix.pos.y;
            f32 camD = sqrtf(camDx * camDx + camDy * camDy);
            if (camD < TheCamera.GenerationDistMultiplier * 82.5f || bTopDownCamera || vehicle->m_nModelIndex == 0xF8) {
                goto cleanup;
            }
        }

        CVehicleModelInfo* radiusModel =
            reinterpret_cast<CVehicleModelInfo*>(CModelInfo::ms_modelInfoPtrs[vehicle->m_nModelIndex]);
        f32 radius = radiusModel->base.GetColModel()->m_boundSphere.m_fRadius;
        if (bTopDownCamera) {
            CWorld_FindObjectsKindaColliding(radius + 20.0f, &vehicle->m_matrix.pos,
                                             1, colCount, 2, NULL, 0, 1, 0, 0, 0);
            if (colCount[0] != 0) goto cleanup;
        }
        CWorld_FindObjectsKindaColliding(radius, &vehicle->m_matrix.pos,
                                         1, colCount, 2, NULL, 0, 1, 1, 0, 0);
        if (colCount[0] != 0 || relVx * relPx + relVy * relPy >= 0.0f) {
            goto cleanup;
        }

        CVehicleModelInfo* spawnModel =
            reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(vehicle->m_nModelIndex));
        FUN_003955d0(spawnModel, vehicle->m_aColIndices1, vehicle->m_aColIndices2);
        CWorld_Add(veh);
        if (rating == 13 || rating == 24 || rating == 23) {
            FUN_0042abb0(veh);
        } else {
            s32 numPeds = 0;
            vehicle->SetUpDriver();
            u8 maxPass = vehicle->m_nMaxPassengers;
            for (u32 p = 0; p < maxPass; p++) {
                if (RandFloat01() < 0.125f) numPeds++;
            }
            s16 miIdx = vehicle->m_nModelIndex;
            if (CModelInfo::IsCarModel(miIdx) != 0) {
                if (gAnimManager == 0) CAnimManager_Alloc(0);
                s32 txd = CAnimManager_GetAnimationBlockIndex(gAnimManager, D_004C8AC0);
                CBaseModelInfo* pMi = CModelInfo::GetModelInfo(miIdx);
                s32 vTxd = pMi->GetAnimFileIndex();
                if (vTxd == txd && numPeds > 0) numPeds = 1;
            }
            if (vehicle->m_vehType == 9) numPeds = 0;
            for (s32 i = 0; i < numPeds; i++) {
                vehicle->SetupPassenger(i);
                if (vehicle->GetPassenger(i) != NULL) {
                    CPed* pass = vehicle->GetPassenger(i);
                    pass->m_nPedFlags |= 0x40000ULL;
                    D_004CD31C++;
                }
            }
        }

        s32 vClass = vehicle->GetVehicleAppearance();
        u32 thresh = (vClass == 2) ? 20 : ((vClass == 4) ? 40 : 3);
        if ((GetRandomNumber() & 0x7F) < thresh || D_0048A9B4 != 0) {
            vehicle->m_nFlags = (vehicle->m_nFlags & ~0x1F0ULL) | 0x30ULL;
            vehicle->AutoPilot.m_nDrivingStyle = DRIVINGSTYLE_AVOID_CARS;
            vehicle->AutoPilot.m_nCruiseSpeed += 10;
        }
        if (rating == 13 || rating == 24) {
            D_0048A990 = m_snTimeInMilliseconds;
        }
        if (vehicle->m_nModelIndex == -1000) {
            vehicle->m_nFlags = (vehicle->m_nFlags & ~0x1F0ULL) | 0x30ULL;
            vehicle->AutoPilot.m_nDrivingStyle = DRIVINGSTYLE_AVOID_CARS;
        }
        if ((rating == 13 || rating == 24) && vehicle->m_nModelIndex == 0xCC) {
            u8 c0[4], c1[4], c2[4], c3[4], c4[4];
            SetRGBA(c0, 0xB8, 0xB8, 0xB8, 0xFF);
            SetRGBA(c1, 0x1C, 0x29, 0x48, 0xFF);
            SetRGBA(c2, 0x1C, 0x37, 0x6F, 0xFF);
            SetRGBA(c3, 0x8A, 0x3A, 0x42, 0xFF);
            SetRGBA(c4, 0x24, 0x2F, 0x2B, 0xFF);
            CVehicleModelInfo* colorModel =
                reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(vehicle->m_nModelIndex));
            u8* colSel = NULL;
            if (D_0048A9AC == 0) colSel = c2;
            else if (D_0048A9AC == 1) colSel = c3;
            else if (D_0048A9AC == 2) colSel = c4;
            else if (D_0048A9AC == 3) colSel = c1;
            if (colSel != NULL) {
                colorModel->SetVehicleColour(colSel, c0);
            }
        }
        if (RandFloat01() >= 0.995f &&
            CModelInfo::IsCarModel(vehicle->m_nModelIndex) != 0 &&
            (vehicle->m_nFlags260 & 0x10000000000ULL) == 0) {
            CVector dropPos;
            dropPos.x = vehicle->m_matrix.pos.x + vehicle->m_matrix.up.x * 6.0f;
            dropPos.y = vehicle->m_matrix.pos.y + vehicle->m_matrix.up.y * 6.0f;
            dropPos.z = vehicle->m_matrix.pos.z + vehicle->m_matrix.up.z * 6.0f;
            if (CPopulation_AddDeadPedInFrontOfCar(&dropPos, veh) != 0) {
                vehicle->AutoPilot.m_nCruiseSpeed = 0;
                vehicle->SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
                u8 maxP = vehicle->m_nMaxPassengers;
                for (s32 i = 0; i < (s32)maxP; i++) {
                    CPed* pass = vehicle->GetPassenger(i);
                    if (pass != NULL) {
                        SetPedObjectiveWithTarget(reinterpret_cast<u8*>(pass), 16, veh);
                        CPed_SetLastPedState(reinterpret_cast<u8*>(pass), 5);
                        pass->m_pCulprit = vehicle;
                        pass->m_nPedFlags |= 0x40000000ULL;
                        CEntity_RegisterReference(veh, &pass->m_pCulprit);
                    }
                }
                CPed* driver = vehicle->m_pDriver;
                if (driver != NULL) {
                    SetPedObjectiveWithTarget(reinterpret_cast<u8*>(driver), 16, veh);
                    CPed_SetLastPedState(reinterpret_cast<u8*>(driver), 5);
                    driver->m_pCulprit = vehicle;
                    driver->m_nPedFlags |= 0x40000000ULL;
                    if (driver->m_pCulprit != NULL) {
                        CEntity_RegisterReference(reinterpret_cast<u8*>(driver->m_pCulprit), &driver->m_pCulprit);
                    }
                }
            }
        }
        return;
    }

cleanup:
    if (vehicle != NULL) {
        vehicle->DestroyEntity(3);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00430290);
#endif

INCLUDE_ASM("asm/nonmatchings/carctrl", func_00432784);

#ifdef NON_MATCHING
s32 CCarCtrl_ChooseCarRating(u16* zoneFreqs) {
    u16 total = zoneFreqs[9];
    s32 rnd = (s32)((Mul64(GetRandomNumber(), total) << 1) >> 32);
    for (s32 i = 0; i < 8; i++) {
        if (rnd < (s32)zoneFreqs[i + 1]) {
            return i;
        }
    }
    return 8;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00432788);
#endif

#ifdef NON_MATCHING
s32 CCarCtrl_ChooseBoatRating(u16* zoneFreqs) {
    u16 base = zoneFreqs[9];
    u16 total = zoneFreqs[13];
    s32 rnd = (s32)((Mul64(GetRandomNumber(), (s32)total - (s32)base) << 1) >> 32);
    for (s32 i = 9; i < 12; i++) {
        if ((s32)base + rnd < (s32)zoneFreqs[i + 1]) {
            return i;
        }
    }
    return 12;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00432800);
#endif

#ifdef NON_MATCHING
s32 CCarCtrl_ChooseModel(u16* zoneFreqs, s32* outRating) {
    s32 rnd = (s32)((Mul64(GetRandomNumber(), 1000) << 1) >> 32);
    s32 tries = 10;
    s32 model = -1;
    while (true) {
        if (rnd < (s32)zoneFreqs[23]) {
            model = CCarCtrl_ChoosePoliceCarModel();
            *outRating = (model == 0xBF) ? 24 : 13;
        } else {
            s32 gang = 0;
            for (; gang < 9; gang++) {
                if (rnd < (s32)zoneFreqs[14 + gang]) {
                    *outRating = gang + 14;
                    model = FUN_00432e20(gang);
                    break;
                }
            }
            if (gang == 9) {
                s32 rating = CCarCtrl_ChooseCarRating(zoneFreqs);
                *outRating = rating;
                model = CCarCtrl_ChooseCarModel(rating);
            }
        }
        tries--;
        if (tries < 1) {
            break;
        }
        if (model != -1 && FUN_003cba78(model) != 0) {
            break;
        }
    }
    if (tries != 0) {
        CBaseModelInfo* modelInfo = (model < ms_numModelInfos) ? (CBaseModelInfo*)ms_modelInfoPtrs[model] : NULL;
        if (modelInfo != NULL) {
            CColModel* colModel = modelInfo->GetColModel();
            if (colModel != NULL && colModel->m_boundSphere.m_fRadius <= 20.0f) {
                return model;
            }
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00432888);
#endif

INCLUDE_ASM("asm/nonmatchings/carctrl", func_00432A34);

#ifdef NON_MATCHING
s32 CCarCtrl_ChooseCarModel(s32 rating) {
    D_00749130[rating]++;
    if (D_0074D4F0[rating] == 0) {
        return -1;
    }
    s32 maxVal = D_0074D528[rating][D_0074D4F0[rating] - 1];
    s32 rnd = (s32)((Mul64(GetRandomNumber(), maxVal) << 1) >> 32);
    s32 index = 0;
    while (rnd > D_0074D528[rating][index]) {
        index++;
    }
    return D_0074DA40[rating][index];
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00432a38);
#endif

#ifdef NON_MATCHING
s32 CCarCtrl_ChooseCarModelToLoad(s32 rating) {
    s32 count = gStreamingInfo[rating];
    s32 rnd = (s32)((Mul64(GetRandomNumber(), count) << 1) >> 32);
    return D_004CD590[rating][rnd];
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00432b38);
#endif

#ifdef NON_MATCHING
s32 CCarCtrl_ChooseBoatModel(s32 rating) __asm__("FUN_00432bb0");
s32 CCarCtrl_ChooseBoatModel(s32 rating) {
    D_00749130[rating]++;
    return FUN_00432a38(rating);
}
#else
s32 FUN_00432bb0(s32 rating) {
    D_00749130[rating]++;
    return FUN_00432a38(rating);
}
#endif

#ifdef NON_MATCHING
s32 CCarCtrl_ChoosePoliceCarModel(void) {
    CPed* playerPed = FUN_0024a430();
    if (FUN_003aada0(playerPed->GetWanted()) != 0 &&
        D_0048A9B0 + 120000U < m_snTimeInMilliseconds &&
        FUN_003cba78(0xCC) != 0 &&
        D_0048A9AC < 4 && D_0048A9AC >= 0 &&
        FUN_003cba78(0x75) != 0 && FUN_003cba78(0x76) != 0) {
        return 0xCC;
    }
    playerPed = FUN_0024a430();
    if (FUN_003aadb0(playerPed->GetWanted()) != 0 &&
        FUN_003cba78(0xEA) != 0 && FUN_003cba78(9) != 0) {
        s32 rnd = (s32)((Mul64(GetRandomNumber(), 3) << 1) >> 32);
        return (rnd == 2) ? 0xEA : 0xCF;
    }
    playerPed = FUN_0024a430();
    if (FUN_003aade8(playerPed->GetWanted()) != 0 &&
        FUN_003cba78(0xC1) != 0 && FUN_003cba78(10) != 0) {
        return 0xC1;
    }
    playerPed = FUN_0024a430();
    if (FUN_003aae20(playerPed->GetWanted()) != 0 &&
        FUN_003cba78(0xF6) != 0 && FUN_003cba78(0xDA) != 0 && FUN_003cba78(11) != 0) {
        s32 rnd = (s32)((Mul64(GetRandomNumber(), 2) << 1) >> 32);
        return (rnd == 0) ? 0xDA : 0xF6;
    }
    playerPed = gPlayers[PlayerInFocus].m_pPed;
    if (playerPed->m_nWantedLevel < 2 &&
        FUN_003cba78(0xBF) != 0 && FUN_003cba78(0x77) != 0) {
        s32 rnd = (s32)((Mul64(GetRandomNumber(), 3) << 1) >> 32);
        if (rnd == 2) {
            return 0xBF;
        }
    }
    return 0xCF;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00432be8);
#endif

#ifdef NON_MATCHING
s32 CCarCtrl_ChooseGangCarModel(s32 gang) __asm__("FUN_00432e20");
s32 CCarCtrl_ChooseGangCarModel(s32 gang) {
    if (CStreaming_HasModelLoaded(CGangs_Gang[gang][1]) == 0 ||
        CStreaming_HasModelLoaded(CGangs_Gang[gang][2]) == 0) {
        return -1;
    }
    return CGangs_Gang[gang][0];
}
#else
s32 FUN_00432e20(s32 gang) {
    if (FUN_003cba78(CGangs_Gang[gang][1]) == 0 ||
        FUN_003cba78(CGangs_Gang[gang][2]) == 0) {
        return -1;
    }
    return CGangs_Gang[gang][0];
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/carctrl", func_00432E88);

#ifdef NON_MATCHING
void CCarCtrl_AddToLoadedVehicleArray(s32 modelIndex, s32 rating, s32 frequency) __asm__("FUN_00432e90");
void CCarCtrl_AddToLoadedVehicleArray(s32 modelIndex, s32 rating, s32 frequency) {
    s32 count = D_0074D4F0[rating];
    D_0074DA40[rating][count] = modelIndex;
    D_0074D528[rating][count] = frequency;
    if (count != 0) {
        D_0074D528[rating][count] += D_0074D528[rating][count - 1];
    }
    D_0074D4F0[rating] = count + 1;
}
#else
void FUN_00432e90(s32 mi, s32 rating, s32 freq) {
    D_0074DA40[rating][D_0074D4F0[rating]] = mi;
    D_0074D528[rating][D_0074D4F0[rating]] = freq;
    if (D_0074D4F0[rating] != 0) {
        D_0074D528[rating][D_0074D4F0[rating]] += D_0074D528[rating][D_0074D4F0[rating] - 1];
    }
    D_0074D4F0[rating]++;
}
#endif

#ifdef NON_MATCHING
void CCarCtrl_RemoveFromLoadedVehicleArray(s32 modelIndex, s32 rating) __asm__("FUN_00432f08");
void CCarCtrl_RemoveFromLoadedVehicleArray(s32 modelIndex, s32 rating) {
    s32 index = 0;
    while (D_0074DA40[rating][index] != -1) {
        if (D_0074DA40[rating][index] == modelIndex) {
            break;
        }
        index++;
    }
    s32 freq = D_0074D528[rating][index];
    if (index > 0) {
        freq -= D_0074D528[rating][index - 1];
    }
    while (D_0074DA40[rating][index + 1] != -1) {
        D_0074DA40[rating][index] = D_0074DA40[rating][index + 1];
        D_0074D528[rating][index] = D_0074D528[rating][index + 1] - freq;
        index++;
    }
    D_0074D4F0[rating]--;
}
#else
void FUN_00432f08(s32 mi, s32 rating) {
    s32 index = 0;
    while (D_0074DA40[rating][index] != -1) {
        if (D_0074DA40[rating][index] == mi) {
            break;
        }
        index++;
    }
    s32 freq = D_0074D528[rating][index];
    if (index > 0) {
        freq -= D_0074D528[rating][index - 1];
    }
    while (D_0074DA40[rating][index + 1] != -1) {
        D_0074DA40[rating][index] = D_0074DA40[rating][index + 1];
        D_0074D528[rating][index] = D_0074D528[rating][index + 1] - freq;
        index++;
    }
    D_0074D4F0[rating]--;
}
#endif

#ifdef NON_MATCHING
void CCarCtrl_RemoveDistantCars(void) {
    CPool* pool = ms_pVehiclePool;
    for (s32 i = pool->m_nSize - 1; i != -1; i--) {
        CVehicle* veh = pool->GetSlot<CVehicle>(i, 0x8C0);
        if (veh != NULL) {
            CCarCtrl_PossiblyRemoveVehicle(veh);
            if (veh->m_bCreateRoadBlockPeds) {
                f32* playerPos = FindPlayerCentreOfWorldForPlayer(PlayerInFocus);
                f32 dx = veh->m_matrix.pos.x - playerPos[0];
                f32 dy = veh->m_matrix.pos.y - playerPos[1];
                if (sqrtf(dx * dx + dy * dy) < 51.0f) {
                    FUN_0040ada0(veh, veh->m_nRoadblockType);
                    veh->m_bCreateRoadBlockPeds = false;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00433008);
#endif

#ifdef NON_MATCHING
void CCarCtrl_RemoveCarsIfThePoolGetsFull(void) {
    CPool* pool = ms_pVehiclePool;
    if ((m_FrameCounter & 7) == 2 && FUN_0047fc30(pool) < 8) {
        f32 minDist = 1e7f;
        CVehicle* bestVeh = NULL;
        for (s32 i = pool->m_nSize - 1; i != -1; i--) {
            CVehicle* veh = pool->GetSlot<CVehicle>(i, 0x8C0);
            if (veh != NULL &&
                FUN_0043b4a0(reinterpret_cast<u8*>(veh)) == 0 &&
                !veh->m_bIsLocked &&
                CVehicle_CanBeDeleted(veh) != 0 &&
                IsThisCarBeingTargettedByAnyCrane(veh) == 0) {
                f32 dx = TheCamera.GetPosition().x - veh->m_matrix.pos.x;
                f32 dy = TheCamera.GetPosition().y - veh->m_matrix.pos.y;
                f32 dz = TheCamera.GetPosition().z - veh->m_matrix.pos.z;
                f32 dist = sqrtf(dx * dx + dy * dy + dz * dz);
                if (dist < minDist) {
                    minDist = dist;
                    bestVeh = veh;
                }
            }
        }
        if (bestVeh != NULL) {
            CWorld_Remove(bestVeh, 1);
            bestVeh->DestroyEntity(3);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00433188);
#endif

#ifdef NON_MATCHING
void CCarCtrl_PossiblyRemoveVehicle(CVehicle* veh) {
    // Matches the retail stack layout: these are only written in the branch
    // below, but the status checks after it may still read them.
    f32 px, py, pz;
    if (FUN_0043b4a0(reinterpret_cast<u8*>(veh)) == 0 &&
        !veh->m_bIsLocked &&
        CVehicle_CanBeDeleted(veh) != 0 &&
        IsThisCarBeingTargettedByAnyCrane(veh) == 0) {
        if (veh->m_bFadeOut && CVisibilityPlugins_GetClumpAlpha(veh->m_pRwObject) == 0) {
            CWorld_Remove(veh, 1);
            veh->DestroyEntity(3);
            return;
        }
        f32* pPos = FindPlayerCentreOfWorldForPlayer(PlayerInFocus);
        px = pPos[0];
        py = pPos[1];
        pz = pPos[2];
        f32 dx = veh->m_matrix.pos.x - px;
        f32 dy = veh->m_matrix.pos.y - py;
        f32 maxDist;
        CCam& cam = TheCamera.Cams[TheCamera.ActiveCam];
        if (CEntity_GetIsOnScreen(veh) == 0 &&
            cam.LookingLeft == 0 &&
            cam.LookingRight == 0 &&
            cam.LookingBehind == 0 &&
            CCamera_GetLookDirection(&TheCamera) != 0 &&
            veh->m_nVehicleCreatedBy != PARKED_VEHICLE &&
            veh->m_nModelIndex != 0xE3 &&
            veh->m_nModelIndex != 0xC2 &&
            (veh->m_nFlags268 & 0x20ULL) == 0 &&
            veh->m_nSetPieceExtendedRangeTime <= m_snTimeInMilliseconds) {
            maxDist = 60.0f;
        } else {
            maxDist = TheCamera.GenerationDistMultiplier * 160.0f;
        }
        if (TheCamera.GetForward().z < -0.9f) {
            maxDist = 70.0f;
        }
        if (veh->m_bExtendedRange) {
            maxDist *= 1.5f;
        }
        if (sqrtf(dx * dx + dy * dy) > maxDist) {
            CVectorPad pos = veh->m_matrix.pos;
            if (IsPointWithinHideOutGarage(&pos) == 0) {
                if (CEntity_GetIsOnScreen(veh) != 0) {
                    veh->m_bFadeOut = true;
                    return;
                }
                CWorld_Remove(veh, 1);
                veh->DestroyEntity(3);
                return;
            }
        }
    }
    u32 status = veh->m_nEntityStatus;
    s8 drivingStyle = veh->AutoPilot.m_nDrivingStyle;
    if ((status == STATUS_SIMPLE ||
         (status == STATUS_PHYSICS &&
          (drivingStyle == DRIVINGSTYLE_STOP_FOR_CARS ||
           drivingStyle == DRIVINGSTYLE_STOP_FOR_CARS_IGNORE_LIGHTS))) &&
        m_snTimeInMilliseconds - veh->AutoPilot.m_nTimeToStartMission >= 5001 &&
        veh->m_nSetPieceExtendedRangeTime < m_snTimeInMilliseconds &&
        CEntity_GetIsOnScreen(veh) == 0) {
        f32 vx = veh->m_matrix.pos.x - px;
        f32 vy = veh->m_matrix.pos.y - py;
        if (sqrtf(vx * vx + vy * vy) > 22.0f &&
            FUN_0043b4a0(reinterpret_cast<u8*>(veh)) == 0 &&
            !veh->m_bIsLocked &&
            CVehicle_CanBeDeleted(veh) != 0 &&
            FUN_00312ce0(reinterpret_cast<u8*>(veh), 1) == 0 &&
            FUN_003155b8(reinterpret_cast<u8*>(veh)) == 0) {
            CVectorPad pos = veh->m_matrix.pos;
            if (IsPointWithinHideOutGarage(&pos) == 0) {
                CWorld_Remove(veh, 1);
                veh->DestroyEntity(3);
                return;
            }
        }
    }
    if (status == STATUS_WRECKED &&
        veh->m_nTimeOfDeath != 0 &&
        veh->m_nTimeOfDeath + 60000U < m_snTimeInMilliseconds &&
        veh->m_nSetPieceExtendedRangeTime < m_snTimeInMilliseconds &&
        CEntity_GetIsOnScreen(veh) == 0) {
        CVectorPad pos = veh->m_matrix.pos;
        f32 vx = pos.x - px;
        f32 vy = pos.y - py;
        f32 vz = pos.z - pz;
        if (vx * vx + vy * vy + vz * vz > 42.25f) {
            if (IsPointWithinHideOutGarage(&pos) == 0) {
                CWorld_Remove(veh, 1);
                veh->DestroyEntity(3);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00433378);
#endif

INCLUDE_ASM("asm/nonmatchings/carctrl", func_00433888);

#ifdef NON_MATCHING
s32 CCarCtrl_CountCarsOfType(s32 modelIndex) {
    CPool* pool = ms_pVehiclePool;
    s32 count = 0;
    for (s32 i = pool->m_nSize - 1; i != -1; i--) {
        CVehicle* veh = pool->GetSlot<CVehicle>(i, 0x8C0);
        if (veh != NULL && veh->m_nModelIndex == modelIndex) {
            count++;
        }
    }
    return count;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00433890);
#endif

#ifdef NON_MATCHING
void CCarCtrl_UpdateCarOnRails(CVehicle* veh, bool bInit) {
    CAutoPilot* ap = &veh->AutoPilot;
    if (bInit) {
        SyncWeaponArcStartTime(ap);
    }
    if (ap->m_nTempAction == TEMPACT_WAIT) {
        CVector zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        SetFrictionMoveSpeed(reinterpret_cast<u8*>(veh), &zero);
        SetPathControllerSpeed(0.0f, reinterpret_cast<u8*>(ap));
        if (ap->m_nTimeTempAction < m_snTimeInMilliseconds) {
            ap->m_nTempAction = TEMPACT_NONE;
            ap->m_nAntiReverseTimer = m_snTimeInMilliseconds;
            ap->m_nTimeToStartMission = m_snTimeInMilliseconds;
        }
    } else {
        if ((f32)(ap->m_nTimeEnteredCurve + ap->m_nTimeToSpendOnCurrentCurve) <= FUN_00443ae8(m_snTimeInMilliseconds)) {
            CCarCtrl_PickNextNodeAccordingStrategy(veh, 2, 1, 0);
        }
        ap->m_fPositionAlongCurrentCurve = FUN_0047fc60(ap);
        CCarCtrl_SlowCarOnRailsDownForTrafficAndLights(veh);
        if (veh->m_nEntityStatus != STATUS_PHYSICS) {
            CVectorPad targetPos;
            CVector speed;
            SamplePathController((f32)(s32)(m_snTimeInMilliseconds - ap->m_nTimeEnteredCurve) /
                             (f32)ap->m_nTimeToSpendOnCurrentCurve,
                         reinterpret_cast<u8*>(ap), &targetPos, &speed);
            targetPos.pad = 15.0f;
            CCarCtrl_DragCarToPoint(veh, &targetPos);
            speed.x *= 0.016666668f;
            speed.y *= 0.016666668f;
            speed.z *= 0.016666668f;
            SetFrictionMoveSpeed(reinterpret_cast<u8*>(veh), &speed);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00433918);
#endif

#ifdef NON_MATCHING
f32 CCarCtrl_FindMaximumSpeedForThisCarInTraffic(CVehicle* veh) {
    f32 speed;
    s8 drivingStyle = veh->AutoPilot.m_nDrivingStyle;
    if (drivingStyle == DRIVINGSTYLE_AVOID_CARS || drivingStyle == DRIVINGSTYLE_PLOUGH_THROUGH) {
        speed = (f32)veh->AutoPilot.m_nCruiseSpeed * veh->AutoPilot.m_fCruiseSpeedMultiplier;
    } else {
        f32 xMin = veh->m_matrix.pos.x - 16.0f;
        f32 yMin = veh->m_matrix.pos.y - 16.0f;
        f32 xMax = veh->m_matrix.pos.x + 16.0f;
        f32 yMax = veh->m_matrix.pos.y + 16.0f;
        s32 xStart = (s32)(xMin * 0.0125f + 30.0f);
        s32 xEnd = (s32)(xMax * 0.0125f + 30.0f);
        s32 yStart = (s32)(yMin * 0.0125f + 25.0f);
        s32 yEnd = (s32)(yMax * 0.0125f + 25.0f);
        if (xStart < 0) xStart = 0;
        if (xStart > 49) xStart = 49;
        if (xEnd < 0) xEnd = 0;
        if (xEnd > 49) xEnd = 49;
        if (yStart < 0) yStart = 0;
        if (yStart > 49) yStart = 49;
        if (yEnd < 0) yEnd = 0;
        if (yEnd > 49) yEnd = 49;
        if (ms_nCurrentScanCode < 0xFFFF) {
            ms_nCurrentScanCode++;
        } else {
            CWorld_ClearScanCodes();
            ms_nCurrentScanCode = 1;
        }
        speed = (f32)veh->AutoPilot.m_nCruiseSpeed * veh->AutoPilot.m_fCruiseSpeedMultiplier;
        for (s32 y = yStart; y <= yEnd; y++) {
            for (s32 x = xStart; x <= xEnd; x++) {
                CSector* sector = CWorld_GetSector(x, y);
                f32 curSpeed = (f32)veh->AutoPilot.m_nCruiseSpeed * veh->AutoPilot.m_fCruiseSpeedMultiplier;
                CCarCtrl_SlowCarDownForCarsSectorList(xMin, yMin, xMax, yMax, curSpeed, &sector->m_vehicles,
                             veh, &speed);
                CCarCtrl_SlowCarDownForCarsSectorList(xMin, yMin, xMax, yMax, curSpeed, &sector->m_vehiclesOverlap,
                             veh, &speed);
                CCarCtrl_SlowCarDownForCarsSectorList(xMin, yMin, xMax, yMax, (f32)veh->AutoPilot.m_nCruiseSpeed,
                             &sector->m_unk08, veh, &speed);
                CCarCtrl_SlowCarDownForPedsSectorList(xMin, yMin, xMax, yMax, curSpeed, &sector->m_peds,
                             veh, &speed);
                CCarCtrl_SlowCarDownForPedsSectorList(xMin, yMin, xMax, yMax, curSpeed, &sector->m_pedsOverlap,
                             veh, &speed);
            }
        }
        veh->m_bWarnedPeds = true;
        drivingStyle = veh->AutoPilot.m_nDrivingStyle;
        if (drivingStyle != DRIVINGSTYLE_STOP_FOR_CARS &&
            drivingStyle != DRIVINGSTYLE_STOP_FOR_CARS_IGNORE_LIGHTS) {
            speed = (speed + (f32)veh->AutoPilot.m_nCruiseSpeed * veh->AutoPilot.m_fCruiseSpeedMultiplier) * 0.5f;
        }
    }
    return speed;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00433ae8);
#endif

#ifdef NON_MATCHING
void CCarCtrl_ScanForPedDanger(CVehicle* veh) {
    f32 xMin = veh->m_matrix.pos.x - 11.0f;
    f32 yMin = veh->m_matrix.pos.y - 11.0f;
    f32 xMax = veh->m_matrix.pos.x + 11.0f;
    f32 yMax = veh->m_matrix.pos.y + 11.0f;
    bool bWasSlowedDownByPeds = (veh->AutoPilot.m_nFlags & 0x20000ULL) != 0;
    s32 xStart = (s32)(xMin * 0.0125f + 30.0f);
    s32 xEnd = (s32)(xMax * 0.0125f + 30.0f);
    s32 yStart = (s32)(yMin * 0.0125f + 25.0f);
    s32 yEnd = (s32)(yMax * 0.0125f + 25.0f);
    if (xStart < 0) xStart = 0;
    if (xStart > 49) xStart = 49;
    if (xEnd < 0) xEnd = 0;
    if (xEnd > 49) xEnd = 49;
    if (yStart < 0) yStart = 0;
    if (yStart > 49) yStart = 49;
    if (yEnd < 0) yEnd = 0;
    if (yEnd > 49) yEnd = 49;
    if (ms_nCurrentScanCode < 0xFFFF) {
        ms_nCurrentScanCode++;
    } else {
        CWorld_ClearScanCodes();
        ms_nCurrentScanCode = 1;
    }
    f32 speed = (f32)veh->AutoPilot.m_nCruiseSpeed;
    for (s32 y = yStart; y <= yEnd; y++) {
        for (s32 x = xStart; x <= xEnd; x++) {
            CSector* sector = CWorld_GetSector(x, y);
            CCarCtrl_SlowCarDownForPedsSectorList(xMin, yMin, xMax, yMax, (f32)veh->AutoPilot.m_nCruiseSpeed,
                                                  &sector->m_peds, veh, &speed);
            CCarCtrl_SlowCarDownForPedsSectorList(xMin, yMin, xMax, yMax, (f32)veh->AutoPilot.m_nCruiseSpeed,
                                                  &sector->m_pedsOverlap, veh, &speed);
        }
    }
    veh->m_bWarnedPeds = true;
    if (bWasSlowedDownByPeds) {
        veh->AutoPilot.m_nFlags |= 0x20000ULL;
    } else {
        veh->AutoPilot.m_nFlags &= ~0x20000ULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00433eb0);
#endif

#ifdef NON_MATCHING
void CCarCtrl_SlowCarOnRailsDownForTrafficAndLights(CVehicle* veh) {
    f32 targetSpeed;
    if (FUN_00312ce0(reinterpret_cast<u8*>(veh), 0) == 0 &&
        FUN_003155b8(reinterpret_cast<u8*>(veh)) == 0) {
        s32 idx = FUN_00288270(reinterpret_cast<u8*>(veh));
        if (m_FrameCounter % 3 != (u32)(idx % 3)) {
            return;
        }
        targetSpeed = CCarCtrl_FindMaximumSpeedForThisCarInTraffic(veh);
    } else {
        FUN_0042a9c8(reinterpret_cast<u8*>(veh));
        targetSpeed = 0.0f;
    }
    f32 curSpeed = veh->AutoPilot.m_fMaxTrafficSpeed;
    if (targetSpeed < curSpeed) {
        if (curSpeed != 0.0f) {
            if (curSpeed < 0.1f) {
                SetPathControllerSpeed(0.0f, reinterpret_cast<u8*>(&veh->AutoPilot));
            } else {
                f32 nextSpeed = curSpeed - ms_fTimeStep * 0.7f;
                if (nextSpeed < targetSpeed) {
                    nextSpeed = targetSpeed;
                }
                SetPathControllerSpeed(nextSpeed, reinterpret_cast<u8*>(&veh->AutoPilot));
            }
        }
    } else if (curSpeed < targetSpeed) {
        f32 nextSpeed = curSpeed + ms_fTimeStep * 0.05f;
        if (targetSpeed < nextSpeed) {
            nextSpeed = targetSpeed;
        }
        SetPathControllerSpeed(nextSpeed, reinterpret_cast<u8*>(&veh->AutoPilot));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00434178);
#endif

#ifdef NON_MATCHING
void CCarCtrl_SlowCarDownForPedsSectorList(f32 xMin, f32 yMin, f32 xMax, f32 yMax, f32 speed,
                                           CPtrListDoubleLink* list, CVehicle* veh, f32* pSpeed) {
    CPtrNodeDoubleLink* node = list->m_pNode;
    CColModel* vehColModel =
        reinterpret_cast<CVehicleModelInfo*>(CModelInfo::ms_modelInfoPtrs[veh->m_nModelIndex])->base.GetColModel();
    f32 frontDist = vehColModel->m_boundBox.m_vecMax.y;
    while (node != NULL) {
        CPed* ped = reinterpret_cast<CPed*>(node->pItem);
        node = node->pPrev;
        if ((u16)ped->m_nScanCode != ms_nCurrentScanCode && ped->UsesCollision()) {
            ped->m_nScanCode = ms_nCurrentScanCode;
            f32 px = ped->m_matrix.pos.x;
            f32 py = ped->m_matrix.pos.y;
            if (xMin < px && px < xMax && yMin < py && py < yMax) {
                f32 dz = ped->m_matrix.pos.z - veh->m_matrix.pos.z;
                if (fabsf_c(dz) < 4.0f) {
                    f32 dx = px - veh->m_matrix.pos.x;
                    f32 dy = py - veh->m_matrix.pos.y;
                    f32 fwdProj = veh->m_matrix.up.x * dx + veh->m_matrix.up.y * dy + veh->m_matrix.up.z * dz;
                    f32 fwdSpeed = veh->m_matrix.up.x * veh->m_vecFrictionMoveSpeed.x +
                                   veh->m_matrix.up.y * veh->m_vecFrictionMoveSpeed.y +
                                   veh->m_matrix.up.z * veh->m_vecFrictionMoveSpeed.z;
                    f32 distInFront = fwdProj - frontDist;
                    if (frontDist < fwdProj && distInFront < fwdSpeed * 200.0f) {
                        CColModel* modelColModel =
                            reinterpret_cast<CVehicleModelInfo*>(CModelInfo::ms_modelInfoPtrs[veh->m_nModelIndex])->base.GetColModel();
                        f32 halfWidth = modelColModel->m_boundBox.m_vecMax.x;
                        f32 sideDist = fabsf_c(veh->m_matrix.right.x * dx + veh->m_matrix.right.y * dy + veh->m_matrix.right.z * dz);
                        if (veh->m_vehType == 6) {
                            halfWidth *= 1.6f;
                        }
                        if (sideDist <= halfWidth + 0.5f) {
                            s32 pedState = ped->m_nPedState;
                            if (ped->IsPed() && pedState != 0x1F && pedState != 0x30) {
                                if (distInFront < fwdSpeed * 50.0f) {
                                    if (veh->m_nModelIndex == -0x3AF) {
                                        if (distInFront < fwdSpeed * 25.0f) {
                                            SetEvasiveStep(reinterpret_cast<u8*>(ped), reinterpret_cast<u8*>(veh), 0);
                                        }
                                    } else if (fwdSpeed > 0.3f) {
                                        if (halfWidth + 0.1f < sideDist) {
                                            SetEvasiveStep(reinterpret_cast<u8*>(ped), reinterpret_cast<u8*>(veh), 0);
                                        } else {
                                            SetEvasiveDive(reinterpret_cast<u8*>(ped), reinterpret_cast<u8*>(veh), 0);
                                        }
                                    } else if (fwdSpeed > 0.1f && pedState != 0x11) {
                                        if (sideDist <= halfWidth - 0.5f) {
                                            SetEvasiveDive(reinterpret_cast<u8*>(ped), reinterpret_cast<u8*>(veh), 0);
                                        } else {
                                            SetEvasiveStep(reinterpret_cast<u8*>(ped), reinterpret_cast<u8*>(veh), 0);
                                        }
                                    }
                                } else if (veh->m_nEntityStatus == STATUS_PLAYER && pedState != 9 &&
                                           ped->CharCreatedBy == 1) {
                                    f32 angle = NormaliseAngle(
                                        CVectorAtan2(ped->m_matrix.pos.x - veh->m_matrix.pos.x,
                                                     veh->m_matrix.pos.y - ped->m_matrix.pos.y));
                                    f32 pedRot = NormaliseAngle(ped->m_fRotationCur);
                                    ped->m_fRotationCur = pedRot;
                                    f32 diff = fabsf_c(angle - pedRot);
                                    if (diff > 3.1415927f) {
                                        diff = 6.2831855f - diff;
                                    }
                                    if (diff < 1.5707964f || veh->m_nCarHornTimer != 0) {
                                        CPed_SetFlee(reinterpret_cast<u8*>(ped), reinterpret_cast<u8*>(veh), 2000);
                                        ped->bUsePedNodeSeek = false;
                                        SetMoveState(reinterpret_cast<u8*>(ped), 4);
                                    }
                                } else if (IsPedPlayer(reinterpret_cast<u8*>(ped)) != 0 &&
                                           fwdProj < frontDist + 3.0f &&
                                           IsPedInControl(reinterpret_cast<u8*>(ped)) != 0 &&
                                           ped->m_fMoveSpeed < 1.0f &&
                                           !ped->bIsLooking &&
                                           ped->m_lookTimer < m_snTimeInMilliseconds) {
                                    IncrementPedTemper(reinterpret_cast<u8*>(ped), 0);
                                    CPed_SetLookFlag(reinterpret_cast<u8*>(ped), reinterpret_cast<u8*>(veh), 1, 0, 0);
                                    CPed_SetLookTimer(reinterpret_cast<u8*>(ped), 0x5DC);
                                    s32 weaponType = ped->m_Weapons[ped->m_nActiveWeaponSlot].m_eWeaponType;
                                    if (weaponType == 0 || weaponType == 6 ||
                                        weaponType == 0x13 || weaponType == 0x19) {
                                        ped->bShakeFist = true;
                                    }
                                }
                            }
                            if (distInFront < 10.0f) {
                                s8 drivingStyle = veh->AutoPilot.m_nDrivingStyle;
                                if (drivingStyle == DRIVINGSTYLE_STOP_FOR_CARS ||
                                    drivingStyle == DRIVINGSTYLE_STOP_FOR_CARS_IGNORE_LIGHTS ||
                                    drivingStyle == DRIVINGSTYLE_SLOW_DOWN_FOR_CARS) {
                                    f32 d = distInFront - 1.0f;
                                    if (d < 0.0f) {
                                        d = 0.0f;
                                    }
                                    f32 s = d * speed * 0.1f;
                                    if (s < *pSpeed) {
                                        *pSpeed = s;
                                    }
                                    veh->AutoPilot.m_nFlags |= 0x20000ULL;
                                    if (distInFront < 2.0f) {
                                        veh->AutoPilot.m_nTempAction = TEMPACT_WAIT;
                                        veh->AutoPilot.m_nTimeTempAction = m_snTimeInMilliseconds + 3000;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_004342d8);
#endif

#ifdef NON_MATCHING
void CCarCtrl_SlowCarDownForCarsSectorList(f32 xMin, f32 yMin, f32 xMax, f32 yMax, f32 speed,
                                           CPtrListDoubleLink* list, CVehicle* veh, f32* pSpeed) {
    CPtrNodeDoubleLink* node = list->m_pNode;
    while (node != NULL) {
        CVehicle* ent = reinterpret_cast<CVehicle*>(node->pItem);
        node = node->pPrev;
        if (ent != veh && (u16)ent->m_nScanCode != ms_nCurrentScanCode && ent->UsesCollision()) {
            ent->m_nScanCode = ms_nCurrentScanCode;
            CColModel* colModel =
                reinterpret_cast<CVehicleModelInfo*>(CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex])->base.GetColModel();
            const CVector& center = colModel->m_boundSphere.m_vecCenter;
            f32 wx = ent->m_matrix.right.x * center.x + ent->m_matrix.up.x * center.y +
                     ent->m_matrix.at.x * center.z + ent->m_matrix.pos.x;
            f32 wy = ent->m_matrix.right.y * center.x + ent->m_matrix.up.y * center.y +
                     ent->m_matrix.at.y * center.z + ent->m_matrix.pos.y;
            f32 wz = ent->m_matrix.right.z * center.x + ent->m_matrix.up.z * center.y +
                     ent->m_matrix.at.z * center.z + ent->m_matrix.pos.z;
            if (xMin < wx && wx < xMax && yMin < wy && wy < yMax &&
                fabsf_c(wz - veh->m_matrix.pos.z) < 5.0f) {
                CCarCtrl_SlowCarDownForOtherCar(speed, ent, veh, pSpeed);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00434948);
#endif

#ifdef NON_MATCHING
void CCarCtrl_SlowCarDownForOtherCar(f32 speed, CVehicle* other, CVehicle* veh, f32* pSpeed) {
    CVector fwdVeh;
    fwdVeh.x = veh->m_matrix.up.x;
    fwdVeh.y = veh->m_matrix.up.y;
    fwdVeh.z = 0.0f;
    f32 len = sqrtf(fwdVeh.x * fwdVeh.x + fwdVeh.y * fwdVeh.y);
    if (len == 0.0f) {
        fwdVeh.x = 1.0f;
    } else {
        fwdVeh.x /= len;
        fwdVeh.y /= len;
    }
    if ((other->m_matrix.pos.x - veh->m_matrix.pos.x) * fwdVeh.x +
        (other->m_matrix.pos.y - veh->m_matrix.pos.y) * fwdVeh.y >= 0.0f) {
        CVector fwdOther;
        fwdOther.x = other->m_matrix.up.x;
        fwdOther.y = other->m_matrix.up.y;
        fwdOther.z = 0.0f;
        f32 lenOther = sqrtf(fwdOther.x * fwdOther.x + fwdOther.y * fwdOther.y);
        if (lenOther == 0.0f) {
            fwdOther.x = 1.0f;
        } else {
            fwdOther.x /= lenOther;
            fwdOther.y /= lenOther;
        }
        f32 dvx = other->m_vecFrictionMoveSpeed.x * 60.0f - fwdVeh.x * speed;
        f32 dvy = other->m_vecFrictionMoveSpeed.y * 60.0f - fwdVeh.y * speed;
        f32 t1 = CCarCtrl_TestCollisionBetween2MovingRects(other, veh, dvx, dvy, &fwdVeh, &fwdOther);
        f32 t2 = CCarCtrl_TestCollisionBetween2MovingRects(veh, other, -dvx, -dvy, &fwdOther, &fwdVeh);
        f32 t = t2 < t1 ? t2 : t1;
        if (t >= 0.0f && t < 1.5f) {
            f32 factor = (t - 0.2f) * 0.7692308f;
            veh->AutoPilot.m_nFlags |= 0x10000ULL;
            if (factor < 0.0f) {
                factor = 0.0f;
            }
            f32 newSpeed = factor * speed;
            if (newSpeed < *pSpeed) {
                *pSpeed = newSpeed;
            }
        }
        if (t >= 0.0f && t < 0.5f &&
            other->IsVehicle() &&
            m_snTimeInMilliseconds - veh->AutoPilot.m_nTimeToStartMission > 15000 &&
            m_snTimeInMilliseconds - other->AutoPilot.m_nTimeToStartMission > 15000) {
            f32 dot = veh->m_matrix.up.x * other->m_matrix.up.x +
                      veh->m_matrix.up.y * other->m_matrix.up.y;
            if (reinterpret_cast<u8*>(other) != FUN_0024a2d0() && dot < -0.5f && veh < other) {
                f32 slowed = speed * 0.2f;
                if (*pSpeed < slowed) {
                    *pSpeed = slowed;
                }
                if (veh->m_nEntityStatus == STATUS_SIMPLE) {
                    veh->m_nEntityStatus = STATUS_PHYSICS;
                    CCarCtrl_SwitchVehicleToRealPhysics(reinterpret_cast<u8*>(veh));
                }
                veh->AutoPilot.m_nDrivingStyle = DRIVINGSTYLE_AVOID_CARS;
                veh->AutoPilot.m_nTimeTempAction = m_snTimeInMilliseconds + 1000;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00434b68);
#endif

#ifdef NON_MATCHING
f32 CCarCtrl_TestCollisionBetween2MovingRects(CVehicle* pVehicleA, CVehicle* pVehicleB, f32 projectionX, f32 projectionY, CVector* pForwardA, CVector* pForwardB) {
    const CColModel* colModelB = CModelInfo::ms_modelInfoPtrs[pVehicleB->m_nModelIndex]->GetColModel();
    const CColModel* colModelA = CModelInfo::ms_modelInfoPtrs[pVehicleA->m_nModelIndex]->GetColModel();
    f32 minYB = -colModelB->m_boundBox.m_vecMin.y;
    f32 maxYB = colModelB->m_boundBox.m_vecMax.y;
    f32 maxXB = colModelB->m_boundBox.m_vecMax.x;
    f32 minYA = -colModelA->m_boundBox.m_vecMin.y;
    f32 maxYA = colModelA->m_boundBox.m_vecMax.y;
    f32 maxXA = colModelA->m_boundBox.m_vecMax.x;
    f32 dx = pVehicleA->m_matrix.pos.x - pVehicleB->m_matrix.pos.x;
    f32 dy = pVehicleA->m_matrix.pos.y - pVehicleB->m_matrix.pos.y;
    f32 bestT = 1.0f;

    for (s32 i = 0; i < 4; i++) {
        f32 cx = 0.0f;
        f32 cy = 0.0f;
        switch (i) {
        case 0:
            cx = dx + maxYA * pForwardB->x + maxXA * pForwardB->y;
            cy = dy + maxYA * pForwardB->y - maxXA * pForwardB->x;
            break;
        case 1:
            cx = dx + maxYA * pForwardB->x - maxXA * pForwardB->y;
            cy = dy + maxYA * pForwardB->y + maxXA * pForwardB->x;
            break;
        case 2:
            cx = dx - minYA * pForwardB->x + maxXA * pForwardB->y;
            cy = dy - minYA * pForwardB->y - maxXA * pForwardB->x;
            break;
        case 3:
            cx = dx - minYA * pForwardB->x - maxXA * pForwardB->y;
            cy = dy - minYA * pForwardB->y + maxXA * pForwardB->x;
            break;
        }

        f32 xProj = cx * pForwardA->y - cy * pForwardA->x;
        f32 vxProj = projectionX * pForwardA->y - projectionY * pForwardA->x;
        f32 tEnterX = 0.0f;
        f32 tLeaveX = 1.0f;
        if (xProj > maxXB) {
            tEnterX = 1.0f;
            if (vxProj < 0.0f) {
                tEnterX = (maxXB - xProj) / vxProj;
                if (tEnterX >= 1.0f) {
                    tEnterX = 1.0f;
                } else {
                    f32 tl = tEnterX - (maxXB + maxXB) / vxProj;
                    if (tl < 1.0f) tLeaveX = tl;
                }
            }
        } else if (xProj < -maxXB) {
            tEnterX = 1.0f;
            if (vxProj > 0.0f) {
                tEnterX = -(xProj + maxXB) / vxProj;
                if (tEnterX >= 1.0f) {
                    tEnterX = 1.0f;
                } else {
                    f32 tl = tEnterX + (maxXB + maxXB) / vxProj;
                    if (tl < 1.0f) tLeaveX = tl;
                }
            }
        } else if (vxProj > 0.0f) {
            tLeaveX = (maxXB - xProj) / vxProj;
        } else if (vxProj < 0.0f) {
            tLeaveX = -(maxXB + xProj) / vxProj;
        }

        f32 yProj = cx * pForwardA->x + cy * pForwardA->y;
        f32 vyProj = projectionX * pForwardA->x + projectionY * pForwardA->y;
        f32 tEnterY = 0.0f;
        f32 tLeaveY = 1.0f;
        f32 tEnter = tEnterX;
        if (yProj > maxYB) {
            tEnterY = 1.0f;
            if (vyProj < 0.0f) {
                tEnterY = (maxYB - yProj) / vyProj;
                if (tEnterY >= 1.0f) {
                    tEnterY = 1.0f;
                } else {
                    f32 tl = tEnterY - (maxYB + minYB) / vyProj;
                    if (tl < 1.0f) tLeaveY = tl;
                }
            }
            if (tEnter < tEnterY) tEnter = tEnterY;
        } else if (yProj < -minYB) {
            tEnterY = 1.0f;
            if (vyProj > 0.0f) {
                tEnterY = -(yProj + minYB) / vyProj;
                if (tEnterY >= 1.0f) {
                    tEnterY = 1.0f;
                } else {
                    f32 tl = tEnterY + (maxYB + minYB) / vyProj;
                    if (tl < 1.0f) tLeaveY = tl;
                }
            }
            if (tEnter < tEnterY) tEnter = tEnterY;
        } else if (vyProj > 0.0f) {
            tLeaveY = (maxYB - yProj) / vyProj;
            if (tEnter < tEnterY) tEnter = tEnterY;
        } else if (vyProj < 0.0f) {
            tLeaveY = -(minYB + yProj) / vyProj;
            if (tEnter < tEnterY) tEnter = tEnterY;
        } else {
            if (tEnter < 0.0f) tEnter = 0.0f;
        }

        if (tEnter < tLeaveX && tEnter < tLeaveY) {
            if (tEnter < bestT) {
                bestT = tEnter;
            }
        }
    }
    return bestT;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00434f20);
#endif

#ifdef NON_MATCHING
f32 CCarCtrl_FindAngleToWeaveThroughTraffic(f32 angleToTarget, f32 angleForward, CVehicle* pVehicle, CEntity* pTarget) {
    f32 spd = sqrtf(pVehicle->m_vecFrictionMoveSpeed.x * pVehicle->m_vecFrictionMoveSpeed.x +
                    pVehicle->m_vecFrictionMoveSpeed.y * pVehicle->m_vecFrictionMoveSpeed.y) * 2.5f + 1.0f;
    if (spd > 2.0f) spd = 2.0f;
    f32 radius = spd * 12.0f;
    f32 xMin = pVehicle->m_matrix.pos.x - radius;
    f32 xMax = pVehicle->m_matrix.pos.x + radius;
    f32 yMin = pVehicle->m_matrix.pos.y - radius;
    f32 yMax = pVehicle->m_matrix.pos.y + radius;
    s32 xStart = (s32)(xMin * 0.0125f + 30.0f);
    s32 xEnd = (s32)(xMax * 0.0125f + 30.0f);
    s32 yStart = (s32)(yMin * 0.0125f + 25.0f);
    s32 yEnd = (s32)(yMax * 0.0125f + 25.0f);
    if (xStart < 0) xStart = 0;
    if (xStart > 49) xStart = 49;
    if (xEnd < 0) xEnd = 0;
    if (xEnd > 49) xEnd = 49;
    if (yStart < 0) yStart = 0;
    if (yStart > 49) yStart = 49;
    if (yEnd < 0) yEnd = 0;
    if (yEnd > 49) yEnd = 49;

    f32 angleLeft = angleToTarget;
    f32 angleRight = angleToTarget;
    if (ms_nCurrentScanCode < 0xFFFF) {
        ms_nCurrentScanCode++;
    } else {
        CWorld_ClearScanCodes();
        ms_nCurrentScanCode = 1;
    }
    f32 diffAngle = angleForward - angleToTarget;
    if (angleLeft != -9999.9f || angleRight != -9999.9f) {
        f32 prevLeft, prevRight;
        do {
            prevLeft = angleLeft;
            prevRight = angleRight;
            for (s32 y = yStart; y <= yEnd; y++) {
                for (s32 x = xStart; x <= xEnd; x++) {
                    CSector* sector = CWorld_GetSector(x, y);
                    CCarCtrl_WeaveThroughCarsSectorList(&sector->m_vehicles, pVehicle, pTarget, xMin, yMin, xMax, yMax, &angleLeft, &angleRight);
                    CCarCtrl_WeaveThroughCarsSectorList(&sector->m_vehiclesOverlap, pVehicle, pTarget, xMin, yMin, xMax, yMax, &angleLeft, &angleRight);
                    CCarCtrl_WeaveThroughPedsSectorList(&sector->m_peds, pVehicle, pTarget, xMin, yMin, xMax, yMax, &angleLeft, &angleRight);
                    CCarCtrl_WeaveThroughPedsSectorList(&sector->m_pedsOverlap, pVehicle, pTarget, xMin, yMin, xMax, yMax, &angleLeft, &angleRight);
                    CCarCtrl_WeaveThroughObjectsSectorList(&sector->m_objects, pVehicle, xMin, yMin, xMax, yMax, &angleLeft, &angleRight);
                    CCarCtrl_WeaveThroughObjectsSectorList(&sector->m_objectsOverlap, pVehicle, xMin, yMin, xMax, yMax, &angleLeft, &angleRight);
                }
            }
        } while (prevLeft != angleLeft || angleRight != prevRight);
    }

    f32 targetAngle = NormaliseAngle(angleToTarget + NormaliseAngle(diffAngle) * 0.5f);
    f32 dLeft = fabsf_c(NormaliseAngle(angleLeft - targetAngle));
    f32 dRight = fabsf_c(NormaliseAngle(angleRight - targetAngle));
    if (dLeft > 1.5707964f && dRight > 1.5707964f) {
        return targetAngle;
    }
    if (fabsf_c(dLeft - dRight) < 0.08f) {
        return angleRight;
    }
    if (dRight <= dLeft) {
        return angleRight;
    }
    return angleLeft;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00435348);
#endif

#ifdef NON_MATCHING
void CCarCtrl_WeaveThroughCarsSectorList(CPtrListDoubleLink* list, CVehicle* pVehicle, CEntity* pTarget, f32 xMin, f32 yMin, f32 xMax, f32 yMax, f32* pLeft, f32* pRight) {
    CPtrNodeDoubleLink* node = list->m_pNode;
    while (node != NULL) {
        CVehicle* pTestVehicle = reinterpret_cast<CVehicle*>(node->pItem);
        node = node->pPrev;
        if ((u16)pTestVehicle->m_nScanCode != ms_nCurrentScanCode &&
            pTestVehicle->m_bFlag11 &&
            pTestVehicle != pTarget) {
            pTestVehicle->m_nScanCode = ms_nCurrentScanCode;
            const CColModel* colModel = CModelInfo::ms_modelInfoPtrs[pTestVehicle->m_nModelIndex]->GetColModel();
            const CVector& center = colModel->m_boundSphere.m_vecCenter;
            f32 wx = pTestVehicle->m_matrix.right.x * center.x + pTestVehicle->m_matrix.up.x * center.y +
                     pTestVehicle->m_matrix.at.x * center.z + pTestVehicle->m_matrix.pos.x;
            f32 wy = pTestVehicle->m_matrix.right.y * center.x + pTestVehicle->m_matrix.up.y * center.y +
                     pTestVehicle->m_matrix.at.y * center.z + pTestVehicle->m_matrix.pos.y;
            if (xMin < wx && wx < xMax && yMin < wy && wy < yMax &&
                fabsf_c(pTestVehicle->m_matrix.pos.z - pVehicle->m_matrix.pos.z) < 4.0f) {
                if (pTestVehicle != pVehicle &&
                    ((pVehicle->m_nFlags268 & 0x80ULL) == 0 || (pTestVehicle->m_nFlags268 & 0x80ULL) == 0)) {
                    FUN_0047fcf0(pTestVehicle, pVehicle, pLeft, pRight);
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_004357d0);
#endif

#ifdef NON_MATCHING
void CCarCtrl_WeaveThroughPedsSectorList(CPtrListDoubleLink* list, CVehicle* pVehicle, CEntity* pTarget, f32 xMin, f32 yMin, f32 xMax, f32 yMax, f32* pLeft, f32* pRight) {
    CPtrNodeDoubleLink* node = list->m_pNode;
    while (node != NULL) {
        CPed* pPed = reinterpret_cast<CPed*>(node->pItem);
        node = node->pPrev;
        if ((u16)pPed->m_nScanCode != ms_nCurrentScanCode &&
            pPed->m_bFlag11 &&
            pPed != pTarget) {
            pPed->m_nScanCode = ms_nCurrentScanCode;
            if (xMin < pPed->m_matrix.pos.x && pPed->m_matrix.pos.x < xMax &&
                yMin < pPed->m_matrix.pos.y && pPed->m_matrix.pos.y < yMax &&
                fabsf_c(pPed->m_matrix.pos.z - pVehicle->m_matrix.pos.z) < 4.0f &&
                pPed->m_pCurSurface != pVehicle && pPed->m_attachedTo != pVehicle) {
                FUN_00480028(pPed, pVehicle, pLeft, pRight);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00435cc0);
#endif

#ifdef NON_MATCHING
void CCarCtrl_WeaveThroughObjectsSectorList(CPtrListDoubleLink* list, CVehicle* pVehicle, f32 xMin, f32 yMin, f32 xMax, f32 yMax, f32* pLeft, f32* pRight) {
    CPtrNodeDoubleLink* node = list->m_pNode;
    while (node != NULL) {
        CObject* pObject = reinterpret_cast<CObject*>(node->pItem);
        node = node->pPrev;
        if ((u16)pObject->m_nScanCode != ms_nCurrentScanCode &&
            pObject->m_bFlag11) {
            pObject->m_nScanCode = ms_nCurrentScanCode;
            if (xMin < pObject->m_matrix.pos.x && pObject->m_matrix.pos.x < xMax &&
                yMin < pObject->m_matrix.pos.y && pObject->m_matrix.pos.y < yMax &&
                fabsf_c(pObject->m_matrix.pos.z - pVehicle->m_matrix.pos.z) < 8.0f &&
                pObject->GetUp().z > 0.9f) {
                FUN_004801a8(pObject, pVehicle, pLeft, pRight);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00435e38);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (jump table in rodata & split tail func_0043615C)
s32 CCarCtrl_PickNextNodeAccordingStrategy(CVehicle* pVehicle, s32 slot, s32 mode, s32 c) {
    s32 ret = 0;
    CAutoPilotPathNode node;
    node.m_nAttachedNode = 0;
    node.m_nLinkIndex = 0;
    node.m_nDirection = 0;
    node.m_pad05 = 0;
    CAutoPilot* ap = &pVehicle->AutoPilot;

    ap->m_nCruiseSpeedMultiplierType =
        (g_pThePaths->m_pathNodes[ap->m_aPathNodeInfo[2].m_nAttachedNode].m_flags >> 10) & 3;

    if (c == 0) {
        u8 mission = ap->m_nCarMission;
        switch (mission) {
        case 2:
        case 4: {
            CVector pos1, pos2;
            FUN_0024a150(&pos1);
            FUN_0024a150(&pos2);
            CCarCtrl_PickNextNodeToChaseCar(pos1.x, pos2.y, pVehicle, slot, &node);
            break;
        }
        case 8:
        case 12:
            ret = CCarCtrl_PickNextNodeToFollowPath(pVehicle, slot, &node);
            break;
        case 15:
        case 17: {
            CVehicle* pTargetCar = ap->m_pTargetCar;
            if (pTargetCar != NULL) {
                CCarCtrl_PickNextNodeToChaseCar(pTargetCar->m_matrix.pos.x, pTargetCar->m_matrix.pos.y,
                                                pVehicle, slot, &node);
            }
            break;
        }
        default:
            CCarCtrl_PickNextNodeRandomly(pVehicle, slot, &node);
            break;
        }
    } else {
        ret = CCarCtrl_PickNextNodeToFollowPath(pVehicle, slot, &node);
    }

    if (mode < 3) {
        if (mode > 0) {
            AdvancePathControllerSlots(reinterpret_cast<u8*>(ap));
            ap->m_nextPathNode = node;
            UpdatePathControllerBounds(reinterpret_cast<u8*>(ap));
            FUN_0047fcc8(reinterpret_cast<u8*>(ap));
        } else if (mode == 0) {
            SetWeaponArcEnd(reinterpret_cast<u8*>(ap), &node, reinterpret_cast<u8*>(pVehicle), c);
        }
    } else if (mode == 3) {
        ap->m_nextPathNode = node;
        UpdatePathControllerBounds(reinterpret_cast<u8*>(ap));
        FUN_0047fcc8(reinterpret_cast<u8*>(ap));
    }

    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00435fb8);

INCLUDE_ASM("asm/nonmatchings/carctrl", func_0043615C);
#endif

#ifdef NON_MATCHING
void CCarCtrl_PickNextNodeRandomly(CVehicle* pVehicle, s32 slot, CAutoPilotPathNode* pOutNode) {
    if (pVehicle->m_nRouteSeed != 0) {
        SetRandomSeed(pVehicle->m_nRouteSeed);
        pVehicle->m_nRouteSeed += 1;
    }

    CAutoPilot* pAP = &pVehicle->AutoPilot;
    CAutoPilotPathNode* pPrevNodeInfo = &pAP->GetPreviousPathNode(slot);
    CAutoPilotPathNode* pCurNodeInfo = &pAP->GetCurrentPathNode(slot);
    s16 curNode = pCurNodeInfo->m_nAttachedNode;
    s16 curLink = pCurNodeInfo->m_nLinkIndex;
    u16 prevNode = (u16)pPrevNodeInfo->m_nAttachedNode;
    *pOutNode = *pCurNodeInfo;

    CCarPathLink* pCurLink = &g_pThePaths->m_carPathLinks[curLink];
    u32 numLinks = g_pThePaths->m_pathNodes[curNode].NumLinks();
    u32 numLanes;
    u16 oppLanes;
    if (pCurLink->GetAttachedNode() == (u16)curNode) {
        numLanes = pCurLink->m_flags & 0xFF;
        oppLanes = pCurLink->m_flags & 0x38;
    } else {
        oppLanes = pCurLink->m_flags & 7;
        numLanes = pCurLink->m_flags >> 3;
    }

    u32 dirMask = 4;
    s8 curLane = (s8)pCurNodeInfo->m_nLane;
    if (curLane != 0) {
        dirMask = 0;
    }
    if ((s32)curLane == (s32)((numLanes & 7) - 1)) {
        dirMask |= 2;
    }
    if ((numLanes & 7) < 3 || dirMask == 0) {
        dirMask |= 1;
    }

    s32 attempts = 0;
    u32 dir = 0;
    bool bDeadEnd = true;
    bool bNoOut = true;
    u32 linkIdx = 0;
    s16 baseLink = g_pThePaths->m_pathNodes[curNode].m_firstLink;
    do {
        if (pOutNode->m_nAttachedNode != (s16)prevNode && (dir & dirMask) != 0) {
            CPathNode* pNextNode = &g_pThePaths->m_pathNodes[pOutNode->m_nAttachedNode];
            CPathNode* pPrevNode = &g_pThePaths->m_pathNodes[prevNode];
            if (((pNextNode->m_flags & 0x10) == 0 || (pPrevNode->m_flags & 0x10) != 0) &&
                ((pNextNode->m_flags & 0x20) == 0 || (pPrevNode->m_flags & 0x20) != 0) &&
                ((pAP->m_nFlags & 0x40000ULL) == 0 || (pNextNode->m_flags & 0x40) == 0 ||
                 (pPrevNode->m_flags & 0x40) != 0) &&
                !bDeadEnd && (oppLanes != 0 || !bNoOut)) {
                break;
            }
        }
        linkIdx = (GetRandomNumber() & 0xFFFF) % numLinks;
        pOutNode->m_nAttachedNode = g_pThePaths->m_connections[baseLink + linkIdx] & 0x3FFF;
        dir = CCarCtrl_FindPathDirection((s16)prevNode, curNode, pOutNode->m_nAttachedNode);
        s16 newCarLink = g_pThePaths->m_carPathConnections[baseLink + linkIdx];
        CCarPathLink* pNewLink = &g_pThePaths->m_carPathLinks[newCarLink];
        u16 leftLanes;
        u16 rightLanes;
        if (pNewLink->GetAttachedNode() == (u16)curNode) {
            leftLanes = pNewLink->m_flags & 7;
            rightLanes = pNewLink->m_flags & 0x38;
        } else {
            leftLanes = pNewLink->m_flags & 0x38;
            rightLanes = pNewLink->m_flags & 7;
        }
        bNoOut = (leftLanes == 0);
        bDeadEnd = (rightLanes == 0);
        attempts++;
    } while (attempts < 15);

    if (attempts >= 15) {
        s32 tries = 0;
        u16 inLanes;
        do {
            linkIdx = (GetRandomNumber() & 0xFFFF) % numLinks;
            pOutNode->m_nAttachedNode = g_pThePaths->m_connections[baseLink + linkIdx] & 0x3FFF;
            s16 newCarLink = g_pThePaths->m_carPathConnections[baseLink + linkIdx];
            CCarPathLink* pNewLink = &g_pThePaths->m_carPathLinks[newCarLink];
            inLanes = (pNewLink->GetAttachedNode() == (u16)curNode)
                          ? (pNewLink->m_flags & 0x38)
                          : (pNewLink->m_flags & 7);
            tries++;
            if (tries >= 15) {
                break;
            }
            if (pOutNode->m_nAttachedNode == (s16)prevNode) {
                continue;
            }
            u16 nextFlags = g_pThePaths->m_pathNodes[pOutNode->m_nAttachedNode].m_flags;
            u16 oldFlags = g_pThePaths->m_pathNodes[prevNode].m_flags;
            if (((nextFlags & 0x20) != 0 && (oldFlags & 0x20) == 0) ||
                (((pAP->m_nFlags & 0x40000ULL) != 0) && (nextFlags & 0x40) != 0 && (oldFlags & 0x40) == 0) ||
                inLanes == 0) {
                continue;
            }
            break;
        } while (true);

        if (tries >= 15) {
            u32 j = 0;
            for (; (s32)j < (s32)numLinks; j++) {
                pOutNode->m_nAttachedNode = g_pThePaths->m_connections[baseLink + j] & 0x3FFF;
                s16 newCarLink = g_pThePaths->m_carPathConnections[baseLink + j];
                CCarPathLink* pNewLink = &g_pThePaths->m_carPathLinks[newCarLink];
                u16 inL = (pNewLink->GetAttachedNode() == (u16)curNode)
                              ? (pNewLink->m_flags & 0x38)
                              : (pNewLink->m_flags & 7);
                if (inL != 0) {
                    u16 nextFlags = g_pThePaths->m_pathNodes[pOutNode->m_nAttachedNode].m_flags;
                    u16 oldFlags = g_pThePaths->m_pathNodes[prevNode].m_flags;
                    if (((nextFlags & 0x20) == 0 || (oldFlags & 0x20) != 0) &&
                        (((pAP->m_nFlags & 0x40000ULL) == 0) || (nextFlags & 0x40) == 0 ||
                         (oldFlags & 0x40) != 0)) {
                        linkIdx = j;
                        break;
                    }
                }
            }
            if ((s32)j >= (s32)numLinks) {
                pOutNode->m_nAttachedNode = (s16)prevNode;
                linkIdx = 0;
            }
        }
    }

    if ((u16)pOutNode->m_nAttachedNode == prevNode) {
        pVehicle->m_nFlags = (pVehicle->m_nFlags & ~0x1F0ULL) | 0x30ULL;
        CCarCtrl_SwitchVehicleToRealPhysics(pVehicle);
    }

    u16 newCarLink = g_pThePaths->m_carPathConnections[baseLink + linkIdx];
    pOutNode->m_nLinkIndex = (s16)newCarLink;
    u32 maxLane;
    if (curNode < pOutNode->m_nAttachedNode) {
        pOutNode->m_nDirection = -1;
        maxLane = g_pThePaths->m_carPathLinks[newCarLink].m_flags >> 3;
    } else {
        pOutNode->m_nDirection = 1;
        maxLane = g_pThePaths->m_carPathLinks[newCarLink].m_lowFlags;
    }
    s32 laneLimit = (s32)(maxLane & 7);
    if (laneLimit >= 0) {
        if ((GetRandomNumber() & 0x600) == 0) {
            CPathNode* pNode1 = &g_pThePaths->m_pathNodes[pCurNodeInfo->m_nAttachedNode];
            CPathNode* pNode2 = &g_pThePaths->m_pathNodes[pOutNode->m_nAttachedNode];
            f32 dx = pNode2->GetX() - pNode1->GetX();
            f32 dy = pNode2->GetY() - pNode1->GetY();
            if (dx * dx + dy * dy >= 196.0f) {
                if (((FUN_00443bc8(GetRandomNumber(), 2) << 1) >> 32) == 0) {
                    pOutNode->m_nLane += 1;
                } else {
                    pOutNode->m_nLane -= 1;
                }
            }
        }
        s32 lane = (s8)pOutNode->m_nLane;
        if (lane > laneLimit - 1) {
            lane = laneLimit - 1;
        }
        if (lane < 0) {
            lane = 0;
        }
        pOutNode->m_nLane = (u8)lane;
    }
    if ((pAP->m_nFlags & 0x80000ULL) != 0) {
        pOutNode->m_nLane = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_004361a8);
#endif

INCLUDE_ASM("asm/nonmatchings/carctrl", func_004369C8);

#ifdef NON_MATCHING
u8 CCarCtrl_FindPathDirection(s32 prevNode, s32 curNode, s32 nextNode) {
    CPathNode* pCurNode = &g_pThePaths->m_pathNodes[curNode];
    CPathNode* pNextNode = &g_pThePaths->m_pathNodes[nextNode];
    CPathNode* pPrevNode = &g_pThePaths->m_pathNodes[prevNode];

    f32 curX = pCurNode->GetX();
    f32 curY = pCurNode->GetY();
    f32 nextDx = pNextNode->GetX() - curX;
    f32 nextDy = pNextNode->GetY() - curY;
    f32 prevDx = curX - pPrevNode->GetX();
    f32 prevDy = curY - pPrevNode->GetY();

    f32 prevLen = sqrtf(prevDx * prevDx + prevDy * prevDy);
    if (prevLen != 0.0f) {
        f32 nextLen = sqrtf(nextDx * nextDx + nextDy * nextDy);
        if (nextLen != 0.0f) {
            f32 cross = (prevDx / prevLen) * (nextDy / nextLen) -
                        (prevDy / prevLen) * (nextDx / nextLen);
            if (cross > 0.77f) {
                return 4;
            }
            if (cross < -0.77f) {
                return 2;
            }
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_004369d0);
#endif

#ifdef NON_MATCHING
void CCarCtrl_PickNextNodeToChaseCar(f32 targetX, f32 targetY, CVehicle* pVehicle, s32 slot, CAutoPilotPathNode* pOutNode) {
    if (pVehicle->m_nRouteSeed != 0) {
        SetRandomSeed(pVehicle->m_nRouteSeed);
        pVehicle->m_nRouteSeed += 1;
    }

    CAutoPilot* pAP = &pVehicle->AutoPilot;
    CAutoPilotPathNode* pPrevNodeInfo = &pAP->GetPreviousPathNode(slot);
    CAutoPilotPathNode* pCurNodeInfo = &pAP->GetCurrentPathNode(slot);
    s16 curNode = pCurNodeInfo->m_nAttachedNode;
    u16 prevNode = (u16)pPrevNodeInfo->m_nAttachedNode;

    CPathNode* pCurPathNode = &g_pThePaths->m_pathNodes[curNode];
    CVector curPos;
    curPos.x = pCurPathNode->GetX();
    curPos.y = pCurPathNode->GetY();
    curPos.z = pCurPathNode->GetZ();
    CVector targetPos;
    targetPos.x = targetX;
    targetPos.y = targetY;
    targetPos.z = 0.0f;
    CCarCtrl_ShouldIgnoreDisabledPathNodes(pVehicle);

    CPathNode* foundNodes[2];
    u16 numFound[8];
    FUN_00266e80(100.0f, g_pThePaths, 0, &curPos, curNode, &targetPos, foundNodes, numFound, 2);

    s32 bestLinkIdx = 0;
    u16 bestNode = 0;
    s16 baseLink = pCurPathNode->m_firstLink;
    if (numFound[0] == 1 || numFound[0] == 2) {
        if (foundNodes[0] != pCurPathNode) {
            bestNode = (u16)(foundNodes[0] - g_pThePaths->m_pathNodes);
            u16* pLink = &g_pThePaths->m_connections[baseLink];
            while ((*pLink & 0x3FFF) != bestNode) {
                pLink++;
                bestLinkIdx++;
            }
            pOutNode->m_nAttachedNode = (s16)bestNode;
            goto found;
        }
    }
    if (numFound[0] == 2 && foundNodes[1] != pCurPathNode) {
        bestNode = (u16)(foundNodes[1] - g_pThePaths->m_pathNodes);
        u16* pLink = &g_pThePaths->m_connections[baseLink];
        while ((*pLink & 0x3FFF) != bestNode) {
            pLink++;
            bestLinkIdx++;
        }
        pOutNode->m_nAttachedNode = (s16)bestNode;
    } else {
        f32 targetAngle = CVectorAtan2(targetY - pVehicle->GetPosition().y,
                                       targetX - pVehicle->GetPosition().x);
        if (targetAngle < 0.0f) {
            targetAngle += 6.2831855f;
        }
        f32 bestDiff = 10.0f;
        u32 numLinks = pCurPathNode->NumLinks();
        for (s32 i = 0; i < (s32)numLinks; i++) {
            u32 candidateNode = g_pThePaths->m_connections[baseLink + i] & 0x3FFF;
            if (candidateNode != prevNode || numLinks < 2) {
                CPathNode* pCandidate = &g_pThePaths->m_pathNodes[candidateNode];
                f32 candidateAngle = CVectorAtan2(pCandidate->GetY() - pCurPathNode->GetY(),
                                                  pCandidate->GetX() - pCurPathNode->GetX());
                if (candidateAngle < 0.0f) {
                    candidateAngle += 6.2831855f;
                }
                f32 angleDiff = fabsf_c(NormaliseAngle(candidateAngle - targetAngle));
                if (angleDiff <= bestDiff) {
                    bestDiff = angleDiff;
                    bestLinkIdx = i;
                    bestNode = (u16)candidateNode;
                }
            }
        }
        pOutNode->m_nAttachedNode = (s16)bestNode;
    }

found:
    u16 newCarLink = g_pThePaths->m_carPathConnections[baseLink + bestLinkIdx];
    pOutNode->m_nLinkIndex = (s16)newCarLink;
    u32 maxLane;
    if (curNode < (s16)bestNode) {
        pOutNode->m_nDirection = -1;
        maxLane = g_pThePaths->m_carPathLinks[newCarLink].m_lowFlags;
    } else {
        pOutNode->m_nDirection = 1;
        maxLane = g_pThePaths->m_carPathLinks[newCarLink].m_flags >> 3;
    }
    CVector p1;
    CVector p2;
    FUN_00266bc0(&p1, &g_pThePaths->m_carPathLinks[(s16)pOutNode->m_nLinkIndex]);
    FUN_00266bc0(&p2, &g_pThePaths->m_carPathLinks[pCurNodeInfo->m_nLinkIndex]);
    f32 dx = p1.x - p2.x;
    f32 dy = p1.y - p2.y;
    if (dx * dx + dy * dy > 49.0f) {
        u8 mission = pAP->m_nCarMission;
        if (mission != 2 && mission != 4 && mission != 15 && mission != 17) {
            if ((GetRandomNumber() & 0x600) == 0) {
                if (((FUN_00443bc8(GetRandomNumber(), 2) << 1) >> 32) == 0) {
                    pOutNode->m_nLane += 1;
                } else {
                    pOutNode->m_nLane -= 1;
                }
            }
        }
    }
    s32 lane = (s8)pOutNode->m_nLane;
    s32 laneLimit = (s32)((maxLane & 7) - 1);
    if (lane > laneLimit) {
        lane = laneLimit;
    }
    if (lane < 0) {
        lane = 0;
    }
    pOutNode->m_nLane = (u8)lane;
    if ((pAP->m_nFlags & 0x80000ULL) != 0) {
        pOutNode->m_nLane = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00436b88);
#endif

#ifdef NON_MATCHING
CPathNode* CCarCtrl_FindNextNodeInDirection(CPathNode* pCurNode, CVectorPad* pDir, CPathNode* pPrevNode) {
    f32 dx = pDir->x;
    f32 dy = pDir->y;
    pDir->z = 0.0f;

    f32 bestDot = -1.0f;
    f32 lenSq = dx * dx + dy * dy;
    f32 normX = 1.0f;
    CPathNode* pBestNode = NULL;
    if (lenSq > 0.0f) {
        f32 invLen = 1.0f / sqrtf(lenSq);
        normX = dx * invLen;
        pDir->y = dy * invLen;
    }
    pDir->x = normX;

    u32 numLinks = pCurNode->NumLinks();
    for (s32 i = 0; i < (s32)numLinks; i++) {
        u16 link = g_pThePaths->m_connections[pCurNode->m_firstLink + i];
        CPathNode* pCandidate = &g_pThePaths->m_pathNodes[link & 0x3FFF];
        if (pCandidate != pPrevNode) {
            f32 candDx = pCandidate->GetX() - pCurNode->GetX();
            f32 candDy = pCandidate->GetY() - pCurNode->GetY();
            f32 candDz = pCandidate->GetZ() - pCurNode->GetZ();
            f32 candLenSq = candDx * candDx + candDy * candDy + candDz * candDz;
            if (candLenSq <= 0.0f) {
                candDx = 1.0f;
            } else {
                f32 invCandLen = 1.0f / sqrtf(candLenSq);
                candDx *= invCandLen;
                candDy *= invCandLen;
                candDz *= invCandLen;
            }
            f32 dot = candDx * pDir->x + candDy * pDir->y + candDz * pDir->z;
            if (bestDot < dot) {
                bestDot = dot;
                pBestNode = pCandidate;
            }
        }
    }
    return pBestNode;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_004371e8);
#endif

#ifdef NON_MATCHING
s32 CCarCtrl_PickNextNodeToFollowPath(CVehicle* vehicle, s32 slot, CAutoPilotPathNode* outNode) {
    if (vehicle->m_nRouteSeed != 0) {
        SetRandomSeed(vehicle->m_nRouteSeed);
        vehicle->m_nRouteSeed += 1;
    }

    CAutoPilot* ap = &vehicle->AutoPilot;
    CAutoPilotPathNode* curNodeInfo = &ap->GetCurrentPathNode(slot);
    s16 curNode = curNodeInfo->m_nAttachedNode;
    CAutoPilotPathNode* prevNodeInfo = &ap->GetPreviousPathNode(slot);

    CPathFind* paths = g_pThePaths;
    CPathNode* pathNodes = paths->m_pathNodes;
    CCarPathLink* carLinks = paths->m_carPathLinks;
    s16* linkCarIdx = paths->m_carPathConnections;
    u16* links = paths->m_connections;

    if (ap->m_nPathFindNodesCount == 0) {
        CVectorPad targetPos;
        targetPos.x = ap->m_vecDestinationCoors.x;
        targetPos.y = ap->m_vecDestinationCoors.y;
        targetPos.z = ap->m_vecDestinationCoors.z;
        targetPos.pad = 0.0f;
        CVectorPad curPos = vehicle->m_matrix.pos;
        s16 numFound[8];
        numFound[0] = 0;
        s32 ignoreDisabled = CCarCtrl_ShouldIgnoreDisabledPathNodes(vehicle) ? 1 : 0;
        DoPathSearch(100.0f, paths, 0, &curPos, curNode, &targetPos,
                     ap->m_aPathFindNodesInfo, &numFound[0], 8,
                     vehicle, NULL, -1, ignoreDisabled);
        if (numFound[0] >= 0 &&
            (ap->m_aPathFindNodesInfo[0] - pathNodes) == prevNodeInfo->m_nAttachedNode) {
            numFound[0] = 0;
        }
        ap->m_nPathFindNodesCount = numFound[0];
        if (ap->m_nPathFindNodesCount < 1) {
            CPathNode* curPathNode = &pathNodes[curNode];
            CPathNode* prevPathNode = &pathNodes[prevNodeInfo->m_nAttachedNode];
            CVectorPad dir;
            dir.x = curPathNode->GetX() - prevPathNode->GetX();
            dir.y = curPathNode->GetY() - prevPathNode->GetY();
            dir.z = curPathNode->GetZ() - prevPathNode->GetZ();
            CPathNode* nextPathNode =
                CCarCtrl_FindNextNodeInDirection(curPathNode, &dir, prevPathNode);
            if (nextPathNode == NULL) {
                *outNode = *curNodeInfo;
                ap->m_nPathFindNodesCount = 0;
                return 1;
            }
            ap->m_aPathFindNodesInfo[0] = nextPathNode;
            ap->m_nPathFindNodesCount = 1;
        }
    }

    s16 nextNode = (s16)(ap->m_aPathFindNodesInfo[0] - pathNodes);
    outNode->m_nAttachedNode = nextNode;
    s16 rem = ap->m_nPathFindNodesCount;
    while (curNodeInfo->m_nAttachedNode == nextNode && rem > 0) {
        FUN_002d1320(reinterpret_cast<u8*>(ap));
        nextNode = (s16)(ap->m_aPathFindNodesInfo[0] - pathNodes);
        outNode->m_nAttachedNode = nextNode;
        rem = ap->m_nPathFindNodesCount;
    }
    if (rem == 0 || curNodeInfo->m_nAttachedNode == outNode->m_nAttachedNode) {
        ap->m_nPathFindNodesCount = 0;
        return 1;
    }
    FUN_002d1320(reinterpret_cast<u8*>(ap));
    s16 baseLink = pathNodes[curNodeInfo->m_nAttachedNode].m_firstLink;
    u16* pLink = &links[baseLink];
    s32 linkIdx = 0;
    while ((*pLink & 0x3FFF) != (u16)outNode->m_nAttachedNode && linkIdx < 25) {
        pLink++;
        linkIdx++;
    }
    if (linkIdx == 25) {
        ap->m_nPathFindNodesCount = 0;
        return 1;
    }
    u16 newCarLink = linkCarIdx[baseLink + linkIdx];
    outNode->m_nLinkIndex = (s16)newCarLink;
    u32 maxLane;
    if (curNode < outNode->m_nAttachedNode) {
        outNode->m_nDirection = -1;
        maxLane = carLinks[newCarLink].m_lowFlags;
    } else {
        outNode->m_nDirection = 1;
        maxLane = carLinks[newCarLink].m_flags >> 3;
    }
    CVector p1, p2;
    FUN_00266bc0(&p1, &carLinks[outNode->m_nLinkIndex]);
    FUN_00266bc0(&p2, &carLinks[curNodeInfo->m_nLinkIndex]);
    f32 dx = p1.x - p2.x;
    f32 dy = p1.y - p2.y;
    if (dx * dx + dy * dy > 49.0f) {
        if ((GetRandomNumber() & 0x600) == 0) {
            if (((FUN_00443bc8(GetRandomNumber(), 2) << 1) >> 32) == 0) {
                outNode->m_nLane += 1;
            } else {
                outNode->m_nLane -= 1;
            }
        }
    }
    s32 lane = (s8)outNode->m_nLane;
    s32 laneLimit = (s32)((maxLane & 7) - 1);
    if (lane > laneLimit) lane = laneLimit;
    if (lane < 0) lane = 0;
    outNode->m_nLane = (s8)lane;
    if ((ap->m_nFlags & 0x80000ULL) != 0) {
        outNode->m_nLane = 0;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00437408);
#endif

#ifdef NON_MATCHING
void CCarCtrl_Init(void) {
    D_0048A994 = 2;
    CCarCtrl_CarDensityMultiplier = 1.0f;
    CCarCtrl_NumRandomCars = 0;
    CCarCtrl_NumLawEnforcerCars = 0;
    CCarCtrl_NumMissionCars = 0;
    CCarCtrl_NumParkedCars = 0;
    D_0048A97C = 0;
    CCarCtrl_NumAmbulancesOnDuty = 0;
    CCarCtrl_NumFiretrucksOnDuty = 0;
    D_0048A988 = 0;
    D_0048A98C = 0;
    D_0048A9A4 = 0;
    for (s32 i = 1; i >= 0; i--) {
        D_00718900[i] = 0;
    }
    for (s32 r = 0; r < 13; r++) {
        for (s32 j = 24; j >= 0; j--) {
            D_0074DA40[r][j] = -1;
        }
        D_00749130[r] = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_004379e0);
#endif

#ifdef NON_MATCHING
void CCarCtrl_ReInit(void) {
    CCarCtrl_NumRandomCars = 0;
    CCarCtrl_NumLawEnforcerCars = 0;
    CCarCtrl_NumMissionCars = 0;
    CCarCtrl_NumParkedCars = 0;
    D_0048A97C = 0;
    CCarCtrl_NumAmbulancesOnDuty = 0;
    CCarCtrl_NumFiretrucksOnDuty = 0;
    D_0048A994 = 2;
    CCarCtrl_CarDensityMultiplier = 1.0f;
    for (s32 i = 0; i < 2; i++) {
        D_00718900[i] = 0;
    }
    for (s32 i = 0; i < 13; i++) {
        D_00749130[i] = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00437ae8);
#endif

#ifdef NON_MATCHING
void CCarCtrl_DragCarToPoint(CVehicle* vehicle, CVectorPad* targetPos) {
    const f32 posZ = vehicle->m_matrix.pos.z;
    f32 tx = targetPos->x;
    f32 ty = targetPos->y;
    f32 bx = vehicle->m_matrix.pos.x - vehicle->m_matrix.up.x * 1.5f;
    f32 by = vehicle->m_matrix.pos.y - vehicle->m_matrix.up.y * 1.5f;
    f32 dx = tx - bx;
    f32 dy = ty - by;
    f32 invLen = 3.0f / sqrtf(dx * dx + dy * dy);
    f32 rx = tx + (bx - tx) * invLen;
    f32 ry = ty + (by - ty) * invLen;

    CStoredCollPoly* collPolys = vehicle->GetStoredCollPolys();
    CColPoint hitPoint;
    CEntity* hitEntity = NULL;
    CVectorPad probe;
    probe.x = tx;
    probe.y = ty;
    probe.z = posZ + 3.0f;
    f32 frontZ;
    if (FUN_002b8d00(posZ - 3.0f, &probe, &hitPoint, &collPolys[0]) != 0) {
        frontZ = hitPoint.m_vecPosition.z;
    } else {
        probe.z = posZ + 1.5f;
        if (CWorld_ProcessVerticalLine(posZ - 2.0f, reinterpret_cast<CVector*>(&probe),
                                       &hitPoint, &hitEntity, 1, 0, 0, 0, 0, 0,
                                       &collPolys[0], 0) != 0 ||
            (probe.z = posZ + 3.0f,
             CWorld_ProcessVerticalLine(posZ - 3.0f, reinterpret_cast<CVector*>(&probe),
                                        &hitPoint, &hitEntity, 1, 0, 0, 0, 0, 0,
                                        &collPolys[0], 0) != 0)) {
            vehicle->m_pCurGroundEntity = hitEntity;
            frontZ = hitPoint.m_vecPosition.z;
            if (CCarCtrl_ThisRoadObjectCouldMove(hitEntity->m_nModelIndex)) {
                collPolys[0].valid = 0;
            }
        } else {
            frontZ = vehicle->m_fMapObjectHeightAhead;
        }
    }
    vehicle->m_fMapObjectHeightAhead = frontZ;

    probe.x = rx;
    probe.y = ry;
    probe.z = posZ + 3.0f;
    f32 rearZ;
    if (FUN_002b8d00(posZ - 3.0f, &probe, &hitPoint, &collPolys[1]) != 0) {
        rearZ = hitPoint.m_vecPosition.z;
    } else {
        probe.z = posZ + 1.5f;
        if (CWorld_ProcessVerticalLine(posZ - 2.0f, reinterpret_cast<CVector*>(&probe),
                                       &hitPoint, &hitEntity, 1, 0, 0, 0, 0, 0,
                                       &collPolys[1], 0) != 0 ||
            (probe.z = posZ + 3.0f,
             CWorld_ProcessVerticalLine(posZ - 3.0f, reinterpret_cast<CVector*>(&probe),
                                        &hitPoint, &hitEntity, 1, 0, 0, 0, 0, 0,
                                        &collPolys[1], 0) != 0)) {
            vehicle->m_pCurGroundEntity = hitEntity;
            rearZ = hitPoint.m_vecPosition.z;
            if (CCarCtrl_ThisRoadObjectCouldMove(hitEntity->m_nModelIndex)) {
                collPolys[1].valid = 0;
            }
        } else {
            rearZ = vehicle->m_fMapObjectHeightBehind;
        }
    }
    vehicle->m_fMapObjectHeightBehind = rearZ;

    f32 pitch = FUN_00449d60((frontZ - rearZ) * 0.33333334f);
    f32 sinP = GameCos(pitch);
    f32 cosP = GameSin(pitch);

    f32 fwdX = (tx - rx) * 0.33333334f;
    f32 fwdY = (ty - ry) * 0.33333334f;
    f32 rightX = fwdY;
    f32 rightY = -fwdX;

    vehicle->m_matrix.right.x = rightX;
    vehicle->m_matrix.right.y = rightY;
    vehicle->m_matrix.right.z = 0.0f;

    vehicle->m_matrix.up.x = -sinP * rightY;
    vehicle->m_matrix.up.y = sinP * rightX;
    vehicle->m_matrix.up.z = cosP;

    vehicle->m_matrix.at.x = rightY * cosP;
    vehicle->m_matrix.at.y = -rightX * cosP;
    vehicle->m_matrix.at.z = rightX * vehicle->m_matrix.up.y -
                            rightY * vehicle->m_matrix.up.x;

    f32 cx = (tx + rx) * 0.5f;
    f32 cy = (ty + ry) * 0.5f;
    f32 cz = (frontZ + rearZ) * 0.5f;
    f32 h = vehicle->GetHeightAboveRoad();
    CPlaceable_SetPosn(cx, cy, cz + h, reinterpret_cast<u8*>(vehicle));
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00437b98);
#endif

#ifdef NON_MATCHING
static inline f32 maxf_c(f32 a, f32 b) {
    return (a > b) ? a : b;
}
f32 CCarCtrl_FindSpeedMultiplier(f32 angleChange, f32 minAngle, f32 maxAngle, f32 coef) {
    f32 angle = fabsf_c(NormaliseAngle(angleChange));
    f32 range = maxAngle - minAngle;
    f32 excess = maxf_c(angle - minAngle, 0.0f);
    f32 multiplier = 1.0f - (excess / range) * (1.0f - coef);
    if (excess > range) {
        return coef;
    }
    return multiplier;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00438060);
#endif

#ifdef NON_MATCHING
extern "C" void CVehicle_SetHandbrake(u8* veh, s32 handbrake) __asm__("FUN_003f3718");

void CCarCtrl_SteerAICarWithPhysics(CVehicle* vehicle) {
    CAutoPilot* ap = &vehicle->AutoPilot;
    f32 swerve = 0.0f;
    f32 accel = 0.0f;
    f32 brake = 0.0f;
    s32 handbrake = 0;

    switch (ap->m_nTempAction) {
    case TEMPACT_WAIT:
        brake = 0.2f;
        if (ap->m_nTimeTempAction < m_snTimeInMilliseconds) {
            ap->m_nTempAction = TEMPACT_NONE;
            ap->m_nAntiReverseTimer = m_snTimeInMilliseconds;
            ap->m_nTimeToStartMission = m_snTimeInMilliseconds;
        }
        break;
    case TEMPACT_REVERSE: {
        CCarCtrl_SteerAICarWithPhysics_OnlyMission(vehicle, &swerve, &accel, &brake, &handbrake);
        handbrake = 0;
        swerve = -swerve;
        f32 dot = vehicle->m_matrix.up.x * vehicle->m_vecFrictionMoveSpeed.x +
                  vehicle->m_matrix.up.y * vehicle->m_vecFrictionMoveSpeed.y +
                  vehicle->m_matrix.up.z * vehicle->m_vecFrictionMoveSpeed.z;
        if (dot > 0.04f) {
            accel = 0.0f;
            brake = 0.5f;
        } else {
            accel = -0.5f;
            brake = 0.0f;
        }
        if (ap->m_nTimeTempAction < m_snTimeInMilliseconds) {
            ap->m_nTempAction = TEMPACT_NONE;
            if (vehicle->m_nVehicleCreatedBy == MISSION_VEHICLE &&
                ap->m_nDrivingStyle != 0) {
                ap->m_nDrivingStyle = vehicle->m_nVehicleCreatedBy;
            }
        }
        break;
    }
    case TEMPACT_HANDBRAKETURNLEFT:
        swerve = 1.0f;
        handbrake = 1;
        if (ap->m_nTimeTempAction < m_snTimeInMilliseconds) {
            ap->m_nTempAction = TEMPACT_NONE;
        }
        break;
    case TEMPACT_HANDBRAKETURNRIGHT:
        swerve = -1.0f;
        handbrake = 1;
        if (ap->m_nTimeTempAction < m_snTimeInMilliseconds) {
            ap->m_nTempAction = TEMPACT_NONE;
        }
        break;
    case TEMPACT_HANDBRAKESTRAIGHT:
        handbrake = 1;
        if (ap->m_nTimeTempAction < m_snTimeInMilliseconds) {
            ap->m_nTempAction = TEMPACT_NONE;
        }
        break;
    case TEMPACT_TURNLEFT:
        swerve = 1.0f;
        accel = 1.0f;
        if (ap->m_nTimeTempAction < m_snTimeInMilliseconds) {
            ap->m_nTempAction = TEMPACT_NONE;
        }
        break;
    case TEMPACT_TURNRIGHT:
        swerve = -1.0f;
        accel = 1.0f;
        if (ap->m_nTimeTempAction < m_snTimeInMilliseconds) {
            ap->m_nTempAction = TEMPACT_NONE;
        }
        break;
    case TEMPACT_GOFORWARD:
        accel = 0.5f;
        if (ap->m_nTimeTempAction < m_snTimeInMilliseconds) {
            ap->m_nTempAction = TEMPACT_NONE;
        }
        break;
    case TEMPACT_SWERVELEFT:
    case TEMPACT_SWERVERIGHT:
        swerve = (ap->m_nTempAction == TEMPACT_SWERVERIGHT) ? 0.15f : -0.15f;
        brake = 0.001f;
        if (ap->m_nTimeTempAction - 1000 < m_snTimeInMilliseconds) {
            swerve = -swerve;
        }
        if (ap->m_nTimeTempAction < m_snTimeInMilliseconds) {
            ap->m_nTempAction = TEMPACT_NONE;
        }
        break;
    default:
        CCarCtrl_SteerAICarWithPhysics_OnlyMission(vehicle, &swerve, &accel, &brake, &handbrake);
        break;
    }

    vehicle->m_fSteerAngle = swerve;
    vehicle->m_fGasPedal = accel;
    vehicle->m_fBrakePedal = brake;
    CVehicle_SetHandbrake(reinterpret_cast<u8*>(vehicle), handbrake);
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_004380e0);

INCLUDE_ASM("asm/nonmatchings/carctrl", func_00438180);
#endif

#ifdef NON_MATCHING
void CCarCtrl_SteerAICarWithPhysics_OnlyMission(CVehicle* vehicle, f32* pSwerve, f32* pAccel, f32* pBrake, s32* pHandbrake) {
    CAutoPilot* ap = &vehicle->AutoPilot;

    switch (ap->m_nCarMission) {
    case MISSION_NONE:
        *pSwerve = 0.0f;
        *pAccel = 0.0f;
        *pHandbrake = 1;
        *pBrake = 0.5f;
        break;
    case MISSION_CRUISE:
        if (TrafficLights_ShouldCarStopForBridge(vehicle) != 0) {
            *pAccel = 0.0f;
            *pHandbrake = 1;
            *pBrake = 1.0f;
        } else if ((ap->m_nFlags & 0x100000ULL) != 0) {
            *pSwerve = 0.0f;
            *pAccel = 1.0f;
            *pHandbrake = 0;
            *pBrake = 0.0f;
        } else {
            CCarCtrl_SteerAICarWithPhysicsFollowPath(vehicle, pSwerve, pAccel, pBrake, pHandbrake);
        }
        break;
    case MISSION_RAMPLAYER_FARAWAY:
    case MISSION_BLOCKPLAYER_FARAWAY:
    case MISSION_GOTOCOORDS:
    case MISSION_GOTOCOORDS_ACCURATE:
    case MISSION_RAMCAR_FARAWAY:
    case MISSION_BLOCKCAR_FARAWAY:
        if ((ap->m_nFlags & 0x100000ULL) != 0) {
            *pSwerve = 0.0f;
            *pAccel = 1.0f;
            *pHandbrake = 0;
            *pBrake = 0.0f;
        } else {
            CCarCtrl_SteerAICarWithPhysicsFollowPath(vehicle, pSwerve, pAccel, pBrake, pHandbrake);
        }
        break;
    case MISSION_RAMPLAYER_CLOSE: {
        CVectorPad targetPos = FindPlayerCoors();
        CVehicle* playerVehicle = FindPlayerVehicle();
        if (playerVehicle != NULL) {
            if ((vehicle->m_nRandomSeed & 1) == 0 ||
                DotProduct(FindPlayerVehicle()->GetForward(), vehicle->GetForward()) <= 0.5f) {
                targetPos.x += FindPlayerVehicle()->GetRight().x * 26843546.0f;
                targetPos.y += FindPlayerVehicle()->GetRight().y * 26843546.0f;
            } else {
                CVehicle* pPlayerVeh = FindPlayerVehicle();
                f32 targetWidth = CModelInfo::ms_modelInfoPtrs[pPlayerVeh->m_nModelIndex]->GetColModel()->m_boundBox.m_vecMax.x;
                f32 ownWidth = CModelInfo::ms_modelInfoPtrs[vehicle->m_nModelIndex]->GetColModel()->m_boundBox.m_vecMax.x;
                f32 offset = targetWidth + ownWidth - 0.2f;
                if ((vehicle->m_nRandomSeed & 2) == 0) {
                    targetPos.x -= FindPlayerVehicle()->GetRight().x * offset;
                    targetPos.y -= FindPlayerVehicle()->GetRight().y * offset;
                } else {
                    targetPos.x += FindPlayerVehicle()->GetRight().x * offset;
                    targetPos.y += FindPlayerVehicle()->GetRight().y * offset;
                }
                CVehicle* pPlayerVehSpeed = FindPlayerVehicle();
                f32 dvx = pPlayerVehSpeed->m_vecFrictionMoveSpeed.x - vehicle->m_vecFrictionMoveSpeed.x;
                f32 dvy = pPlayerVehSpeed->m_vecFrictionMoveSpeed.y - vehicle->m_vecFrictionMoveSpeed.y;
                f32 dvz = pPlayerVehSpeed->m_vecFrictionMoveSpeed.z - vehicle->m_vecFrictionMoveSpeed.z;
                f32 dx = vehicle->m_matrix.pos.x - targetPos.x;
                f32 dy = vehicle->m_matrix.pos.y - targetPos.y;
                if (sqrtf(dx * dx + dy * dy) < sqrtf(dvx * dvx + dvy * dvy + dvz * dvz) * 12.0f + 2.0f &&
                    ap->m_nTempAction == TEMPACT_NONE) {
                    ap->m_nTempAction = ((vehicle->m_nRandomSeed & 2) != 0) ? TEMPACT_TURNLEFT : TEMPACT_TURNRIGHT;
                    ap->m_nTimeTempAction = m_snTimeInMilliseconds + 250;
                }
            }
        }
        CCarCtrl_SteerAICarWithPhysicsHeadingForTarget(
            targetPos.x, targetPos.y, vehicle, FindPlayerVehicle(),
            pSwerve, pAccel, pBrake, pHandbrake);
        break;
    }
    case MISSION_BLOCKPLAYER_CLOSE:
        CCarCtrl_SteerAICarWithPhysicsTryingToBlockTarget(
            FindPlayerCoors().x, FindPlayerCoors().y,
            FindPlayerSpeed()->x, FindPlayerSpeed()->y,
            vehicle, pSwerve, pAccel, pBrake, pHandbrake);
        break;
    case MISSION_BLOCKPLAYER_HANDBRAKESTOP:
        CCarCtrl_SteerAICarWithPhysicsTryingToBlockTarget_Stop(
            FindPlayerCoors().x, FindPlayerCoors().y,
            FindPlayerSpeed()->x, FindPlayerSpeed()->y,
            vehicle, pSwerve, pAccel, pBrake, pHandbrake);
        break;
    case MISSION_WAITFORDELETION:
    case MISSION_HELI_LAND:
        break;
    case MISSION_GOTOCOORDS_STRAIGHT:
    case MISSION_GOTO_COORDS_STRAIGHT_ACCURATE:
        CCarCtrl_SteerAICarWithPhysicsHeadingForTarget(
            ap->m_vecDestinationCoors.x, ap->m_vecDestinationCoors.y,
            vehicle, NULL, pSwerve, pAccel, pBrake, pHandbrake);
        break;
    case MISSION_EMERGENCYVEHICLE_STOP:
    case MISSION_STOP_FOREVER:
        *pSwerve = 0.0f;
        *pAccel = 0.0f;
        *pHandbrake = 1;
        *pBrake = 0.5f;
        break;
    case MISSION_GOTOCOORDS_ASTHECROWSWIMS:
        CCarCtrl_SteerAIBoatWithPhysicsHeadingForTarget(
            ap->m_vecDestinationCoors.x, ap->m_vecDestinationCoors.y,
            vehicle, pSwerve, pAccel, pBrake);
        *pHandbrake = 0;
        break;
    case MISSION_RAMCAR_CLOSE: {
        CVehicle* targetVehicle = ap->m_pTargetCar;
        if (targetVehicle != NULL) {
            CCarCtrl_SteerAICarWithPhysicsHeadingForTarget(
                targetVehicle->m_matrix.pos.x, targetVehicle->m_matrix.pos.y,
                vehicle, targetVehicle, pSwerve, pAccel, pBrake, pHandbrake);
        }
        break;
    }
    case MISSION_BLOCKCAR_CLOSE: {
        CVehicle* targetVehicle = ap->m_pTargetCar;
        if (targetVehicle != NULL) {
            CCarCtrl_SteerAICarWithPhysicsTryingToBlockTarget(
                targetVehicle->m_matrix.pos.x, targetVehicle->m_matrix.pos.y,
                targetVehicle->m_vecFrictionMoveSpeed.x, targetVehicle->m_vecFrictionMoveSpeed.y,
                vehicle, pSwerve, pAccel, pBrake, pHandbrake);
        }
        break;
    }
    case MISSION_BLOCKCAR_HANDBRAKESTOP: {
        CVehicle* targetVehicle = ap->m_pTargetCar;
        if (targetVehicle != NULL) {
            CCarCtrl_SteerAICarWithPhysicsTryingToBlockTarget_Stop(
                targetVehicle->m_matrix.pos.x, targetVehicle->m_matrix.pos.y,
                targetVehicle->m_vecFrictionMoveSpeed.x, targetVehicle->m_vecFrictionMoveSpeed.y,
                vehicle, pSwerve, pAccel, pBrake, pHandbrake);
        }
        break;
    }
    case MISSION_HELI_FLYTOCOORS:
        CCarCtrl_SteerAIHeliTowardsTargetCoors(vehicle);
        break;
    case MISSION_ATTACKPLAYER:
        CCarCtrl_SteerAIBoatWithPhysicsAttackingPlayer(vehicle, pSwerve, pAccel, pBrake, pHandbrake);
        break;
    case MISSION_PLANE_FLYTOCOORS:
        CCarCtrl_SteerAIPlaneTowardsTargetCoors(vehicle);
        break;
    case MISSION_SLOWLY_DRIVE_TOWARDS_PLAYER_1:
        CCarCtrl_SteerAICarWithPhysicsHeadingForTarget(
            ap->m_vecDestinationCoors.x, ap->m_vecDestinationCoors.y,
            vehicle, NULL, pSwerve, pAccel, pBrake, pHandbrake);
        break;
    case MISSION_SLOWLY_DRIVE_TOWARDS_PLAYER_2:
        CCarCtrl_SteerAICarWithPhysicsHeadingForTarget(
            FindPlayerCoors().x, FindPlayerCoors().y,
            vehicle, NULL, pSwerve, pAccel, pBrake, pHandbrake);
        break;
    case MISSION_BLOCKPLAYER_FORWARDANDBACK:
        CCarCtrl_SteerAICarBlockingPlayerForwardAndBack(vehicle, pSwerve, pAccel, pBrake, pHandbrake);
        break;
    case 27:
        CCarCtrl_SteerAICarMission27(vehicle);
        break;
    case 30:
        CCarCtrl_SteerAICarMission30(vehicle);
        break;
    default:
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00438420);
#endif

#ifdef NON_MATCHING
f32 CCarCtrl_FindMaxSteerAngle(CVehicle* vehicle) {
    if (vehicle->m_nModelIndex == 0xEA) {
        return 0.7f;
    }
    return 0.5f;
}
#else
f32 FUN_00438a50(u8* veh) {
    if (*(s16*)(veh + 0x56) == 0xEA) {
        return 0.7f;
    }
    return 0.5f;
}
#endif

#ifdef NON_MATCHING
void CCarCtrl_SteerAICarWithPhysicsFollowPath(CVehicle* vehicle, f32* pSwerve, f32* pAccel, f32* pBrake, s32* pHandbrake) {
    CVectorPad forward = vehicle->GetForward();
    f32 forwardLenSq = forward.x * forward.x + forward.y * forward.y;
    if (forwardLenSq == 0.0f) {
        forward.x = 1.0f;
    } else {
        forward.x /= forwardLenSq;
        forward.y /= forwardLenSq;
    }

    CAutoPilot* ap = &vehicle->AutoPilot;
    CCarPathLink* carLinks = g_pThePaths->m_carPathLinks;
    CAutoPilotPathNode curNode = ap->m_aPathNodeInfo[1];
    CAutoPilotPathNode nextNode = ap->m_aPathNodeInfo[2];
    s16 curLink = curNode.m_nLinkIndex;
    s8 curDir = curNode.m_nDirection;
    s8 curLane = (s8)curNode.m_nLane;
    s16 nextLink = nextNode.m_nLinkIndex;
    s8 nextDir = nextNode.m_nDirection;
    s8 nextLane = (s8)nextNode.m_nLane;

    s8 dirX1, dirY1, dirX2, dirY2;
    GetCarPathLinkDirection(&carLinks[curLink], &dirX1, &dirY1);
    f32 offX1 = (f32)dirY1 * (f32)curDir * 0.01f;
    f32 offY1 = (f32)dirX1 * (f32)curDir * 0.01f;
    GetCarPathLinkDirection(&carLinks[nextLink], &dirX2, &dirY2);
    f32 offX2 = (f32)dirY2 * (f32)nextDir * 0.01f;
    f32 offY2 = (f32)dirX2 * (f32)nextDir * 0.01f;

    f32 laneW1 = ((f32)curLane + GetCarPathLinkOneWayLaneOffset(&carLinks[curLink])) * 5.0f;
    f32 laneW2 = ((f32)nextLane + GetCarPathLinkOneWayLaneOffset(&carLinks[nextLink])) * 5.0f;

    CVectorPad linkPos1 = GetCarPathLinkCentrePosition(&carLinks[curLink]);
    f32 x1 = linkPos1.x + offX1 * laneW1;
    f32 y1 = linkPos1.y - offY1 * laneW1;
    CVectorPad linkPos2 = GetCarPathLinkCentrePosition(&carLinks[nextLink]);
    f32 x2 = linkPos2.x + offX2 * laneW2;
    f32 y2 = linkPos2.y - offY2 * laneW2;

    f32 segX = x2 - x1;
    f32 segY = y2 - y1;
    f32 dx = vehicle->m_matrix.pos.x - x1;
    f32 dy = vehicle->m_matrix.pos.y - y1;
    f32 dist1 = sqrtf(dx * dx + dy * dy);
    f32 dot = segX * dx + segY * dy;
    if (dist1 < 5.0f || (dot > 0.0f && dist1 < 8.0f) ||
        dot / (dist1 * sqrtf(segX * segX + segY * segY)) > 0.7f ||
        nextLink == curLink) {
        if (CCarCtrl_PickNextNodeAccordingStrategy(vehicle, 2, 2, 0) != 0) {
            if (ap->m_nCarMission == MISSION_GOTOCOORDS) {
                ap->m_nCarMission = MISSION_GOTOCOORDS_STRAIGHT;
                CCarCtrl_SteerAICarWithPhysicsHeadingForTarget(
                    ap->m_vecDestinationCoors.x, ap->m_vecDestinationCoors.y,
                    vehicle, NULL, pSwerve, pAccel, pBrake, pHandbrake);
                return;
            }
            if (ap->m_nCarMission == MISSION_GOTOCOORDS_ACCURATE) {
                ap->m_nCarMission = MISSION_GOTO_COORDS_STRAIGHT_ACCURATE;
                CCarCtrl_SteerAICarWithPhysicsHeadingForTarget(
                    ap->m_vecDestinationCoors.x, ap->m_vecDestinationCoors.y,
                    vehicle, NULL, pSwerve, pAccel, pBrake, pHandbrake);
                return;
            }
            curNode = ap->m_aPathNodeInfo[1];
            nextNode = ap->m_aPathNodeInfo[2];
            curLink = curNode.m_nLinkIndex;
            curDir = curNode.m_nDirection;
            curLane = (s8)curNode.m_nLane;
            nextLink = nextNode.m_nLinkIndex;
            nextDir = nextNode.m_nDirection;
            nextLane = (s8)nextNode.m_nLane;
        }
        GetCarPathLinkOneWayLaneOffset(&carLinks[curLink]);
        f32 toX = x1 - vehicle->m_matrix.pos.x;
        f32 toY = y1 - vehicle->m_matrix.pos.y;
        dist1 = sqrtf(toX * toX + toY * toY);
        GetCarPathLinkDirection(&carLinks[curLink], &dirX1, &dirY1);
        offX1 = (f32)dirY1 * (f32)curDir * 0.01f;
        offY1 = (f32)dirX1 * (f32)curDir * 0.01f;
        GetCarPathLinkDirection(&carLinks[nextLink], &dirX2, &dirY2);
        offX2 = (f32)dirY2 * (f32)nextDir * 0.01f;
        offY2 = (f32)dirX2 * (f32)nextDir * 0.01f;
    }

    f32 aimX = x1 - offY1 * dist1 * 0.4f;
    f32 aimY = y1 - offX1 * dist1 * 0.4f;
    if (dist1 > 40.0f) {
        aimX = x1;
        aimY = y1;
    }

    f32 angleToTarget = CVectorAtan2(aimY - vehicle->m_matrix.pos.y, aimX - vehicle->m_matrix.pos.x);
    if (angleToTarget < 0.0f) angleToTarget += 6.2831855f;
    f32 angleFwd = CVectorAtan2(forward.y, forward.x);
    if (angleFwd < 0.0f) angleFwd += 6.2831855f;
    if (ap->m_nDrivingStyle == DRIVINGSTYLE_AVOID_CARS) {
        angleToTarget = CCarCtrl_FindAngleToWeaveThroughTraffic(angleToTarget, angleFwd, vehicle, NULL);
    }
    f32 swerve = CGeneral::LimitRadianAngle(angleToTarget - angleFwd);
    f32 maxSteer = CCarCtrl_FindMaxSteerAngle(vehicle);
    if (swerve < -maxSteer) swerve = -maxSteer;
    if (swerve > maxSteer) swerve = maxSteer;

    const CVectorPad& speed = vehicle->m_vecFrictionMoveSpeed;
    f32 speedSq = speed.x * speed.x + speed.y * speed.y + speed.z * speed.z;
    if (speedSq > 0.45f) {
        if (swerve < -0.2f) swerve = -0.2f;
        if (swerve > 0.2f) swerve = 0.2f;
    }

    s8 style = ap->m_nDrivingStyle;
    f32 speedMult = 1.0f;
    f32 curFwdSpeed = DotProduct(vehicle->m_vecFrictionMoveSpeed, vehicle->GetForward()) * 60.0f;
    if (style >= 0 && (style < 2 || style == 4)) {
        if (ap->m_nCruiseSpeed == 0) {
            speedMult = CCarCtrl_FindMaximumSpeedForThisCarInTraffic(vehicle);
        } else {
            speedMult = CCarCtrl_FindMaximumSpeedForThisCarInTraffic(vehicle) / (f32)ap->m_nCruiseSpeed;
        }
    }
    if (style >= 0 && style < 2 && TrafficLights_ShouldCarStopForLight(vehicle, 0) != 0) {
        speedMult = 0.0f;
        CarAI_CarHasReasonToStop(vehicle);
    }
    if (TrafficLights_ShouldCarStopForBridge(vehicle) != 0) {
        speedMult = 0.0f;
        CarAI_CarHasReasonToStop(vehicle);
    }

    GetCarPathLinkOneWayLaneOffset(&carLinks[curLink]);
    f32 angleLink1 = CVectorAtan2(y1 - vehicle->m_matrix.pos.y, x1 - vehicle->m_matrix.pos.x);
    if (angleLink1 < 0.0f) angleLink1 += 6.2831855f;
    f32 m1 = CCarCtrl_FindSpeedMultiplier(angleLink1 - angleFwd, 0.4f, 1.2f, 0.4f);

    f32 dirAng1 = CVectorAtan2(offX1, offY1);
    if (dirAng1 < 0.0f) dirAng1 += 6.2831855f;
    f32 dirAng2 = CVectorAtan2(offX2, offY2);
    if (dirAng2 < 0.0f) dirAng2 += 6.2831855f;
    f32 m2 = CCarCtrl_FindSpeedMultiplier(dirAng1 - dirAng2, 0.1f, 1.2f, 0.4f);

    f32 mCorner;
    if (dist1 > 40.0f || ap->m_nCruiseSpeed < 12) {
        mCorner = 1.0f;
    } else {
        mCorner = 1.0f - (1.0f - m2) * (1.0f - dist1 * 0.025f);
    }
    f32 mFinal = (mCorner < m1) ? mCorner : m1;
    if (speedMult < mFinal) mFinal = speedMult;

    *pBrake = 0.0f;
    f32 targetSpeed = (f32)ap->m_nCruiseSpeed * mFinal;
    f32 diffSpeed = targetSpeed - curFwdSpeed;
    if (targetSpeed < 0.05f && diffSpeed < 0.03f) {
        *pBrake = 1.0f;
        *pAccel = 0.0f;
    } else if (diffSpeed > 0.0f) {
        f32 k = (curFwdSpeed < 2.0f) ? 0.25f : 0.125f;
        f32 a = diffSpeed * k;
        if (a >= 1.0f) a = 1.0f;
        *pAccel = a;
    } else {
        *pAccel = 0.0f;
        f32 b = -diffSpeed * 0.05f;
        if (b >= 0.5f) b = 0.5f;
        *pBrake = b;
    }
    *pSwerve = swerve;
    *pHandbrake = 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00438a80);
#endif

#ifdef NON_MATCHING
void CCarCtrl_SteerAICarWithPhysicsHeadingForTarget(f32 tx, f32 ty, CVehicle* vehicle, CEntity* target, f32* pSwerve, f32* pAccel, f32* pBrake, s32* pHandbrake) {
    *pHandbrake = 0;
    CVectorPad forward = vehicle->GetForward();
    f32 forwardLenSq = forward.x * forward.x + forward.y * forward.y;
    if (forwardLenSq == 0.0f) {
        forward.x = 1.0f;
    } else {
        forward.x /= forwardLenSq;
        forward.y /= forwardLenSq;
    }

    f32 angleToTarget = CVectorAtan2(ty - vehicle->m_matrix.pos.y, tx - vehicle->m_matrix.pos.x);
    if (angleToTarget < 0.0f) angleToTarget += 6.2831855f;
    f32 angleFwd = CVectorAtan2(forward.y, forward.x);
    if (angleFwd < 0.0f) angleFwd += 6.2831855f;
    if (vehicle->AutoPilot.m_nDrivingStyle == DRIVINGSTYLE_AVOID_CARS) {
        angleToTarget = CCarCtrl_FindAngleToWeaveThroughTraffic(angleToTarget, angleFwd, vehicle, target);
    }
    f32 swerve = CGeneral::LimitRadianAngle(angleToTarget - angleFwd);
    const CVectorPad& speed = vehicle->m_vecFrictionMoveSpeed;
    f32 speedSq = speed.x * speed.x + speed.y * speed.y + speed.z * speed.z;
    if (speedSq > 0.3f && fabsf_c(swerve) > 0.7f) {
        *pHandbrake = 1;
    }
    f32 maxSteer = CCarCtrl_FindMaxSteerAngle(vehicle);
    if (swerve < -maxSteer) swerve = -maxSteer;
    if (swerve > maxSteer) swerve = maxSteer;

    f32 rawAngle = CVectorAtan2(ty - vehicle->m_matrix.pos.y, tx - vehicle->m_matrix.pos.x);
    if (rawAngle < 0.0f) rawAngle += 6.2831855f;
    f32 mult = CCarCtrl_FindSpeedMultiplier(rawAngle - angleFwd, 0.4f, 1.2f, 0.4f);
    f32 curSpeed = speedSq * 60.0f;
    f32 diffSpeed = (f32)vehicle->AutoPilot.m_nCruiseSpeed * mult - curSpeed;
    *pBrake = 0.0f;
    if (diffSpeed > 0.0f) {
        if (curSpeed < 25.0f) {
            f32 a = diffSpeed * 0.1f;
            if (a >= 1.0f) a = 1.0f;
            *pAccel = a;
        } else {
            *pAccel = 1.0f;
        }
    } else {
        *pAccel = 0.0f;
        f32 b = -diffSpeed * 0.05f;
        if (b >= 0.5f) b = 0.5f;
        *pBrake = b;
    }
    *pSwerve = swerve;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00439580);
#endif

#ifdef NON_MATCHING
void CCarCtrl_SteerAICarWithPhysicsTryingToBlockTarget(f32 tx, f32 ty, f32 vx, f32 vy, CVehicle* vehicle, f32* pSwerve, f32* pAccel, f32* pBrake, s32* pHandbrake) {
    f32 speedSq = vx * vx + vy * vy;
    if (speedSq > 0.13f) {
        f32 scale = 0.13f / speedSq;
        vx *= scale;
        vy *= scale;
    }
    vehicle->AutoPilot.m_nDrivingStyle = DRIVINGSTYLE_AVOID_CARS;
    tx += vx * 60.0f;
    ty += vy * 60.0f;
    CCarCtrl_SteerAICarWithPhysicsHeadingForTarget(tx, ty, vehicle, NULL, pSwerve, pAccel, pBrake, pHandbrake);
    f32 dx = tx - vehicle->m_matrix.pos.x;
    f32 dy = ty - vehicle->m_matrix.pos.y;
    if (dx * dx + dy * dy < 25.0f) {
        vehicle->AutoPilot.m_nCarMission =
            (vehicle->AutoPilot.m_nCarMission == MISSION_BLOCKCAR_CLOSE)
                ? MISSION_BLOCKCAR_HANDBRAKESTOP
                : MISSION_BLOCKPLAYER_HANDBRAKESTOP;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00439928);
#endif

#ifdef NON_MATCHING
void CCarCtrl_SteerAICarWithPhysicsTryingToBlockTarget_Stop(f32 tx, f32 ty, f32 vx, f32 vy, CVehicle* vehicle, f32* pSwerve, f32* pAccel, f32* pBrake, s32* pHandbrake) {
    *pSwerve = 0.0f;
    *pAccel = 0.0f;
    *pBrake = 1.0f;
    *pHandbrake = 1;
    f32 dx = vehicle->m_matrix.pos.x - tx;
    f32 dy = vehicle->m_matrix.pos.y - ty;
    f32 distSq = dx * dx + dy * dy;
    if (distSq > 100.0f) {
        vehicle->AutoPilot.m_nCarMission =
            (vehicle->AutoPilot.m_nCarMission == MISSION_BLOCKCAR_HANDBRAKESTOP)
                ? MISSION_BLOCKCAR_CLOSE
                : MISSION_BLOCKPLAYER_CLOSE;
    } else {
        if (vehicle->AutoPilot.m_nCarMission == MISSION_BLOCKCAR_HANDBRAKESTOP) {
            const CVectorPad& speed = vehicle->m_vecFrictionMoveSpeed;
            f32 speed2dSq = speed.x * speed.x + speed.y * speed.y;
            if (speed2dSq >= 0.0001f) {
                return;
            }
            if (vx * vx + vy * vy >= 0.0004f) {
                return;
            }
            if (!vehicle->m_bIsLawEnforcer) {
                return;
            }
        } else {
            if (FindPlayerVehicle() == NULL) {
                vehicle->m_nTimeBlocked = 0;
            } else {
                CVehicle* playerVehicle = FindPlayerVehicle();
                const CVectorPad& playerSpeed = playerVehicle->m_vecFrictionMoveSpeed;
                f32 playerSpeedSq = playerSpeed.x * playerSpeed.x +
                                    playerSpeed.y * playerSpeed.y +
                                    playerSpeed.z * playerSpeed.z;
                if (playerSpeedSq < 0.05f) {
                    vehicle->m_nTimeBlocked = (u16)((f32)vehicle->m_nTimeBlocked + ms_fTimeStep * 16.666666f);
                } else {
                    vehicle->m_nTimeBlocked = 0;
                }
            }
            if (FindPlayerVehicle() != NULL && !FindPlayerVehicle()->IsUpsideDown()) {
                CVehicle* playerVehicle = FindPlayerVehicle();
                const CVectorPad& playerSpeed = playerVehicle->m_vecFrictionMoveSpeed;
                f32 playerSpeedSq = playerSpeed.x * playerSpeed.x +
                                    playerSpeed.y * playerSpeed.y +
                                    playerSpeed.z * playerSpeed.z;
                if (playerSpeedSq >= 0.05f || vehicle->m_nTimeBlocked < 2501) {
                    return;
                }
            }
            if (!vehicle->m_bIsLawEnforcer || distSq >= 100.0f) {
                return;
            }
        }
        CarAI_TellOccupantsToLeaveCar(vehicle);
        vehicle->AutoPilot.m_nCarMission = MISSION_NONE;
        vehicle->AutoPilot.m_nCruiseSpeed = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00439a40);
#endif

#ifdef NON_MATCHING
void CCarCtrl_SteerAICarBlockingPlayerForwardAndBack(CVehicle* vehicle, f32* pSwerve, f32* pAccel, f32* pBrake, s32* pHandbrake) {
    *pSwerve = 0.0f;
    *pHandbrake = 0;

    CVectorPad* pPlayerSpeed = FindPlayerSpeed();
    f32 pvx = pPlayerSpeed->x;
    f32 pvy = pPlayerSpeed->y;
    CEntity* pPlayerEntity = FindPlayerEntity();
    pvx += pPlayerEntity->GetForward().x * 0.1f;
    pvy += pPlayerEntity->GetForward().y * 0.1f;

    f32 rx = vehicle->m_matrix.right.x;
    f32 ry = vehicle->m_matrix.right.y;
    f32 rLenSq = rx * rx + ry * ry;
    f32 rnx = 1.0f;
    f32 rny = ry;
    if (rLenSq > 0.0f) {
        f32 inv = 1.0f / sqrtf(rLenSq);
        rnx = rx * inv;
        rny = ry * inv;
    }

    f32 fx = vehicle->m_matrix.up.x;
    f32 fy = vehicle->m_matrix.up.y;
    f32 fLenSq = fx * fx + fy * fy;
    f32 fnx = 1.0f;
    f32 fny = fy;
    if (fLenSq > 0.0f) {
        f32 inv = 1.0f / sqrtf(fLenSq);
        fnx = fx * inv;
        fny = fy * inv;
    }

    CVector playerPos;
    FUN_0024a150(&playerPos);
    f32 denom = pvx * rnx + pvy * rny;
    if (denom == 0.0f) {
        denom = 0.01f;
    }
    f32 t = -((playerPos.x - vehicle->m_matrix.pos.x) * rnx +
              (playerPos.y - vehicle->m_matrix.pos.y) * rny) / denom;
    if (t < 0.0f) {
        *pAccel = 0.0f;
    } else {
        FUN_0024a150(&playerPos);
        f32 vehFwdSpd = vehicle->m_vecFrictionMoveSpeed.x * fnx +
                        vehicle->m_vecFrictionMoveSpeed.y * fny;
        f32 diff = ((playerPos.x - vehicle->m_matrix.pos.x) * fnx +
                    (playerPos.y - vehicle->m_matrix.pos.y) * fny +
                    t * (pvx * fnx + pvy * fny)) - vehFwdSpd * t;
        if (diff > 0.0f) {
            f32 accel = diff * 0.1f;
            if (accel >= 1.0f) {
                accel = 1.0f;
            }
            *pAccel = accel;
        } else if (vehFwdSpd > 0.0f) {
            f32 brake = -diff * 0.1f;
            *pAccel = 0.0f;
            if (brake >= 1.0f) {
                brake = 1.0f;
            }
            *pBrake = brake;
            if (brake > 0.95f) {
                *pHandbrake = 1;
            }
            return;
        } else {
            f32 accel = diff * 0.1f;
            if (accel <= -1.0f) {
                accel = -1.0f;
            }
            *pAccel = accel;
        }
    }
    *pBrake = 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_00439ce0);
#endif

#ifdef NON_MATCHING
void CCarCtrl_SteerAIBoatWithPhysicsHeadingForTarget(f32 targetX, f32 targetY, CVehicle* vehicle, f32* pSwerve, f32* pAccel, f32* pBrake) {
    f32 fx = vehicle->m_matrix.up.x;
    f32 fy = vehicle->m_matrix.up.y;
    f32 len = sqrtf(fx * fx + fy * fy);
    if (len == 0.0f) {
        fx = 1.0f;
    } else {
        fx /= len;
        fy /= len;
    }

    f32 angleToTarget = CVectorAtan2(targetY - vehicle->m_matrix.pos.y, targetX - vehicle->m_matrix.pos.x);
    if (angleToTarget < 0.0f) {
        angleToTarget += 6.2831855f;
    }
    f32 angleFwd = CVectorAtan2(fy, fx);
    if (angleFwd < 0.0f) {
        angleFwd += 6.2831855f;
    }
    f32 swerve = NormaliseAngle(angleToTarget - angleFwd);
    if (swerve < -0.5f) {
        swerve = -0.5f;
    }
    if (swerve > 0.5f) {
        swerve = 0.5f;
    }

    f32 diffSpeed = (f32)vehicle->AutoPilot.m_nCruiseSpeed -
                    sqrtf(vehicle->m_vecFrictionMoveSpeed.x * vehicle->m_vecFrictionMoveSpeed.x +
                          vehicle->m_vecFrictionMoveSpeed.y * vehicle->m_vecFrictionMoveSpeed.y) * 60.0f;
    if (diffSpeed <= 0.0f) {
        *pAccel = -0.1f;
        if (diffSpeed < -5.0f) {
            *pAccel = -0.2f;
        }
        swerve = -swerve;
    } else {
        f32 ratio = diffSpeed / (f32)vehicle->AutoPilot.m_nCruiseSpeed;
        if (ratio > 0.25f) {
            *pAccel = 1.0f;
        } else {
            *pAccel = 1.0f - (0.25f - ratio) * 4.0f;
        }
    }
    *pBrake = 0.0f;
    *pSwerve = swerve;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_0043a0a8);
#endif

#ifdef NON_MATCHING
void CCarCtrl_SteerAIBoatWithPhysicsAttackingPlayer(CVehicle* vehicle, f32* pSwerve, f32* pAccel, f32* pBrake, s32* pHandbrake) {
    CVector pPos;
    FUN_0024a150(&pPos);
    f32 dx = pPos.x - vehicle->m_matrix.pos.x;
    f32 dy = pPos.y - vehicle->m_matrix.pos.y;
    f32 dz = pPos.z - vehicle->m_matrix.pos.z;
    f32 dist = sqrtf(dx * dx + dy * dy + dz * dz);
    f32 lead = dist * 0.05f;
    if (lead > 2.0f) {
        lead = 2.0f;
    }

    f32 fx = vehicle->m_matrix.up.x;
    f32 fy = vehicle->m_matrix.up.y;
    f32 len = sqrtf(fx * fx + fy * fy);
    if (len == 0.0f) {
        fx = 1.0f;
    } else {
        fx /= len;
        fy /= len;
    }

    CVectorPad* pVel = FindPlayerSpeed();
    CVector pPos2;
    FUN_0024a150(&pPos2);
    f32 targetX = pPos2.x + pVel->x * lead * 60.0f;
    CVectorPad* pVel2 = FindPlayerSpeed();
    CVector pPos3;
    FUN_0024a150(&pPos3);
    f32 targetY = pPos3.y + pVel2->y * lead * 60.0f;

    f32 angleToTarget = CVectorAtan2(targetY - vehicle->m_matrix.pos.y, targetX - vehicle->m_matrix.pos.x);
    if (angleToTarget < 0.0f) {
        angleToTarget += 6.2831855f;
    }
    f32 angleFwd = CVectorAtan2(fy, fx);
    if (angleFwd < 0.0f) {
        angleFwd += 6.2831855f;
    }
    f32 swerve = NormaliseAngle(angleToTarget - angleFwd);

    f32 diffSpeed = (f32)vehicle->AutoPilot.m_nCruiseSpeed -
                    sqrtf(vehicle->m_vecFrictionMoveSpeed.x * vehicle->m_vecFrictionMoveSpeed.x +
                          vehicle->m_vecFrictionMoveSpeed.y * vehicle->m_vecFrictionMoveSpeed.y) * 60.0f;
    if (diffSpeed <= 0.0f) {
        *pAccel = -0.1f;
        if (diffSpeed < -5.0f) {
            *pAccel = -0.2f;
        }
    } else {
        f32 ratio = diffSpeed / (f32)vehicle->AutoPilot.m_nCruiseSpeed;
        if (ratio > 0.25f) {
            *pAccel = 1.0f;
        } else {
            *pAccel = 1.0f - (0.25f - ratio) * 4.0f;
        }
    }
    *pBrake = 0.0f;
    *pSwerve = swerve;
    *pHandbrake = 0;
    if (vehicle->m_nModelIndex == 0xDB && dist < 40.0f && swerve < 0.15f) {
        CBoat_FireGun(vehicle);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_0043a320);
#endif

#ifdef NON_MATCHING
void CCarCtrl_SteerAIHeliTowardsTargetCoors(CVehicle* vehicle) {
    CAutomobile* heli = static_cast<CAutomobile*>(vehicle);
    f32 rotorSpeed = heli->m_aWheelSkidUnk[1];
    if (rotorSpeed < 0.22f) {
        rotorSpeed += 0.001f;
        heli->m_aWheelSkidUnk[1] = rotorSpeed;
    }
    if (rotorSpeed < 0.15f) {
        return;
    }

    f32 dx = vehicle->AutoPilot.m_vecDestinationCoors.x - vehicle->m_matrix.pos.x;
    f32 dy = vehicle->AutoPilot.m_vecDestinationCoors.y - vehicle->m_matrix.pos.y;
    f32 dist = sqrtf(dx * dx + dy * dy);
    f32 maxSpd = (f32)vehicle->AutoPilot.m_nCruiseSpeed * 0.01f;
    if (dist <= 100.0f) {
        if (dist <= 75.0f) {
            if (dist > 10.0f) {
                maxSpd *= 0.4f;
            } else {
                maxSpd *= 0.2f;
            }
        } else {
            maxSpd *= 0.7f;
        }
    }
    if (dist == 0.0f) {
        dx = 1.0f;
    } else {
        dx /= dist;
        dy /= dist;
    }

    f32 reqVx = dx * maxSpd;
    f32 reqVy = dy * maxSpd;
    f32 damp = PowF(0.997f, ms_fTimeStep);
    f32 dvx = reqVx - vehicle->m_vecFrictionMoveSpeed.x * damp;
    f32 dvy = reqVy - vehicle->m_vecFrictionMoveSpeed.y * damp;
    f32 dLen = sqrtf(dvx * dvx + dvy * dvy);
    if (dLen == 0.0f) {
        dvx = 1.0f;
    } else {
        dvx /= dLen;
        dvy /= dLen;
    }

    f32 maxStep = ms_fTimeStep * 0.002f;
    if (dist < 5.0f) {
        maxStep *= 0.2f;
    }
    CVector newSpd;
    if (dLen < maxStep) {
        newSpd.x = reqVx;
        newSpd.y = reqVy;
    } else {
        newSpd.x = vehicle->m_vecFrictionMoveSpeed.x * damp + dvx * maxStep;
        newSpd.y = vehicle->m_vecFrictionMoveSpeed.y * damp + dvy * maxStep;
    }
    vehicle->m_matrix.pos.x += newSpd.x * ms_fTimeStep;
    vehicle->m_matrix.pos.y += newSpd.y * ms_fTimeStep;

    f32 targetZ = vehicle->AutoPilot.m_vecDestinationCoors.z;
    if ((m_snTimeInMilliseconds & 0x800) != 0) {
        targetZ += 2.0f;
    }
    f32 reqVz = (targetZ - vehicle->m_matrix.pos.z) * 0.01f;
    f32 vz = vehicle->m_vecFrictionMoveSpeed.z;
    f32 zStep = ms_fTimeStep * 0.001f;
    f32 dz = reqVz - vz;
    if (!heli->m_bHeliDestroyed) {
        if (fabsf_c(dz) < zStep) {
            vz = reqVz;
        } else if (dz < 0.0f) {
            vz -= zStep;
        } else {
            vz += zStep * 1.5f;
        }
    }
    newSpd.z = vz;
    vehicle->m_matrix.pos.z += vz * ms_fTimeStep;
    SetFrictionMoveSpeed(vehicle, &newSpd);

    f32 rotDamp = PowF(0.99f, ms_fTimeStep);
    vehicle->m_vecMoveSpeed.z *= rotDamp;
    f32 targetRotZ = 0.0f;
    if (dist >= 8.0f || heli->m_fHeliOrientation >= 0.0f) {
        f32 ang = CVectorAtan2(dy, dx);
        if (ang < 0.0f) {
            ang += 6.2831855f;
        }
        ang += 3.1415927f;
        if (heli->m_fHeliOrientation >= 0.0f) {
            ang = heli->m_fHeliOrientation;
        }
        f32 diff = NormaliseAngle(ang - heli->m_fOrientation);
        if (fabsf_c(diff) > 0.4f) {
            targetRotZ = (diff < 0.0f) ? -0.03f : 0.03f;
        }
    }
    f32 curRotZ = vehicle->m_vecMoveSpeed.z;
    f32 rotStep = ms_fTimeStep * 0.0002f;
    if (fabsf_c(targetRotZ - curRotZ) < rotStep) {
        vehicle->m_vecMoveSpeed.z = targetRotZ;
    } else if (targetRotZ - curRotZ < 0.0f) {
        vehicle->m_vecMoveSpeed.z = curRotZ - rotStep;
    } else {
        vehicle->m_vecMoveSpeed.z = curRotZ + rotStep;
    }
    heli->m_fOrientation = NormaliseAngle(heli->m_fOrientation + ms_fTimeStep * vehicle->m_vecMoveSpeed.z);

    f32 tiltScale = ((vehicle->m_nFlags268 & 0x100ULL) == 0) ? 3.0f : 0.5f;
    f32 ux = vehicle->m_vecFrictionMoveSpeed.x * tiltScale;
    f32 uy = vehicle->m_vecFrictionMoveSpeed.y * tiltScale;
    f32 uLenSq = ux * ux + uy * uy + 1.0f;
    f32 uz = 1.0f;
    if (uLenSq <= 0.0f) {
        ux = 1.0f;
    } else {
        uz = 1.0f / sqrtf(uLenSq);
        ux *= uz;
        uy *= uz;
    }
    f32 cosAngle = GameCos(heli->m_fOrientation);
    f32 sinAngle = GameSin(heli->m_fOrientation);
    f32 rx = -(uz * sinAngle);
    f32 ry = uz * cosAngle;
    f32 rz = ux * sinAngle - uy * cosAngle;
    vehicle->m_matrix.right.x = rx;
    vehicle->m_matrix.right.y = ry;
    vehicle->m_matrix.right.z = rz;
    vehicle->m_matrix.up.x = uy * rz - uz * ry;
    vehicle->m_matrix.up.y = -ux * rz + uz * rx;
    vehicle->m_matrix.up.z = ux * ry - uy * rx;
    vehicle->m_matrix.at.x = ux;
    vehicle->m_matrix.at.y = uy;
    vehicle->m_matrix.at.z = uz;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_0043a6a0);
#endif

#ifdef NON_MATCHING
void CCarCtrl_SteerAIPlaneTowardsTargetCoors(CVehicle* vehicle) {
    CAutomobile* plane = static_cast<CAutomobile*>(vehicle);
    f32 dx = vehicle->AutoPilot.m_vecDestinationCoors.x - vehicle->m_matrix.pos.x;
    f32 dy = vehicle->AutoPilot.m_vecDestinationCoors.y - vehicle->m_matrix.pos.y;
    f32 fz = (vehicle->AutoPilot.m_vecDestinationCoors.z - vehicle->m_matrix.pos.z) /
             sqrtf(dx * dx + dy * dy);
    if (fz < -0.3f) {
        fz = -0.3f;
    }
    if (fz > 0.3f) {
        fz = 0.3f;
    }

    f32 ang = CVectorAtan2(dy, dx);
    if (ang < 0.0f) {
        ang += 6.2831855f;
    }
    while (ang > 6.2831855f) {
        ang -= 6.2831855f;
    }
    f32 diff = NormaliseAngle(ang - plane->m_fOrientation);
    f32 targetRot = (diff > 0.0f) ? 0.04f : -0.04f;
    if (fabsf_c(diff) < 0.2f) {
        targetRot = targetRot * 5.0f * fabsf_c(diff);
    }
    f32 curRot = plane->m_fPlaneSteer * PowF(0.96f, ms_fTimeStep);
    plane->m_fPlaneSteer = curRot;
    f32 step = ms_fTimeStep * 0.003f;
    if (fabsf_c(targetRot - curRot) < step) {
        plane->m_fPlaneSteer = targetRot;
    } else if (targetRot - curRot < 0.0f) {
        plane->m_fPlaneSteer = curRot - step;
    } else {
        plane->m_fPlaneSteer = curRot + step;
    }
    plane->m_fOrientation += ms_fTimeStep * plane->m_fPlaneSteer;

    f32 fx = GameCos(plane->m_fOrientation);
    f32 fy = GameSin(plane->m_fOrientation);
    f32 fLenSq = fx * fx + fy * fy + fz * fz;
    if (fLenSq <= 0.0f) {
        fx = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf(fLenSq);
        fx *= inv;
        fy *= inv;
        fz *= inv;
    }

    f32 rx = -fy;
    f32 ry = fx;
    f32 rz = -plane->m_fPlaneSteer * 5.0f;
    f32 rLenSq = rx * rx + ry * ry + rz * rz;
    if (rLenSq <= 0.0f) {
        rx = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf(rLenSq);
        rx *= inv;
        ry *= inv;
        rz *= inv;
    }

    f32 ux = fy * rz - fz * ry;
    f32 uy = -fx * rz + fz * rx;
    f32 uz = fx * ry - fy * rx;
    f32 uLenSq = ux * ux + uy * uy + uz * uz;
    if (uLenSq <= 0.0f) {
        ux = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf(uLenSq);
        ux *= inv;
        uy *= inv;
        uz *= inv;
    }

    vehicle->m_matrix.up.x = fx;
    vehicle->m_matrix.up.y = fy;
    vehicle->m_matrix.up.z = fz;
    vehicle->m_matrix.at.x = ux;
    vehicle->m_matrix.at.y = uy;
    vehicle->m_matrix.at.z = uz;
    vehicle->m_matrix.right.x = fy * uz - fz * uy;
    vehicle->m_matrix.right.y = -fx * uz + fz * ux;
    vehicle->m_matrix.right.z = fx * uy - fy * ux;

    f32 blend = 1.0f - PowF(0.95f, ms_fTimeStep);
    f32 cruiseSpd = (f32)vehicle->AutoPilot.m_nCruiseSpeed * 0.01f;
    f32 keep = 1.0f - blend;
    CVector spd;
    spd.x = fx * cruiseSpd * blend + vehicle->m_vecFrictionMoveSpeed.x * keep;
    spd.y = fy * cruiseSpd * blend + vehicle->m_vecFrictionMoveSpeed.y * keep;
    spd.z = fz * cruiseSpd * blend + vehicle->m_vecFrictionMoveSpeed.z * keep;
    SetFrictionMoveSpeed(vehicle, &spd);
    vehicle->m_vecMoveSpeed.x = 0.0f;
    vehicle->m_vecMoveSpeed.y = 0.0f;
    vehicle->m_vecMoveSpeed.z = 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_0043ad78);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCarCtrl_RegisterVehicleOfInterest(CVehicle* pVehicle) {
    for (s32 i = 0; i < 2; i++) {
        if (apCarsToKeep[i] == pVehicle) {
            aCarsToKeepTime[i] = m_snTimeInMilliseconds;
            return;
        }
    }
    for (s32 i = 0; i < 2; i++) {
        if (apCarsToKeep[i] == NULL) {
            apCarsToKeep[i] = pVehicle;
            aCarsToKeepTime[i] = m_snTimeInMilliseconds;
            return;
        }
    }
    u32 oldestTime = 0xFFFFFFFF;
    s32 oldestIdx = 0;
    for (s32 i = 0; i < 2; i++) {
        if (apCarsToKeep[i] != NULL && aCarsToKeepTime[i] < oldestTime) {
            oldestTime = aCarsToKeepTime[i];
            oldestIdx = i;
        }
    }
    apCarsToKeep[oldestIdx] = pVehicle;
    aCarsToKeepTime[oldestIdx] = m_snTimeInMilliseconds;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_0043b370);
#endif

#ifdef NON_MATCHING
s32 CCarCtrl_IsThisVehicleOnTheCarsToKeepList(CVehicle* vehicle) __asm__("FUN_0043b4a0");
s32 CCarCtrl_IsThisVehicleOnTheCarsToKeepList(CVehicle* vehicle) {
    for (s16 i = 0; i < 2; i++) {
        if (D_00718900[i] == reinterpret_cast<s32>(vehicle)) {
            return 1;
        }
    }
    return 0;
}
#else
s32 FUN_0043b4a0(u8* veh) {
    for (s16 i = 0; i < 2; i++) {
        if (D_00718900[i] == (s32)veh) {
            return 1;
        }
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
void CCarCtrl_RemoveFromInterestingVehicleList(CVehicle* vehicle) __asm__("FUN_0043b4e0");
void CCarCtrl_RemoveFromInterestingVehicleList(CVehicle* vehicle) {
    for (s16 i = 0; i < 2; i++) {
        if (apCarsToKeep[i] == vehicle) {
            apCarsToKeep[i] = NULL;
        }
    }
}
#else
void FUN_0043b4e0(u8* veh) {
    for (s16 i = 0; i < 2; i++) {
        if (D_00718900[i] == (s32)veh) {
            D_00718900[i] = 0;
        }
    }
}
#endif

#ifdef NON_MATCHING
void CCarCtrl_ClearCarsToKeepList(void) __asm__("FUN_0043b520");
void CCarCtrl_ClearCarsToKeepList(void) {
    for (s32 i = 1; i >= 0; i--) {
        apCarsToKeep[i] = NULL;
    }
}
#else
void FUN_0043b520(void) {
    for (s32 i = 1; i >= 0; i--) {
        D_00718900[i] = 0;
    }
}
#endif

INCLUDE_ASM("asm/nonmatchings/carctrl", func_0043B550);

#ifdef NON_MATCHING
void CCarCtrl_SwitchVehicleToRealPhysics(CVehicle* pVehicle) {
    pVehicle->AutoPilot.m_nCarMission = MISSION_CRUISE;
    pVehicle->AutoPilot.m_nTempAction = TEMPACT_NONE;
    pVehicle->AutoPilot.m_nAntiReverseTimer = m_snTimeInMilliseconds;
    pVehicle->AutoPilot.m_nTimeToStartMission = m_snTimeInMilliseconds;
}
#else
void FUN_0043b558(u8* veh) {
    u8* ap = veh + 0x180;
    *(u8*)(ap + 0x95) = 1;
    *(u8*)(ap + 0x96) = 0;
    *(u32*)(ap + 0x78) = m_snTimeInMilliseconds;
    *(u32*)(ap + 0x7C) = m_snTimeInMilliseconds;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCarCtrl_JoinCarWithRoadSystem(CVehicle* pVehicle) {
    CVectorPad pos = pVehicle->m_matrix.pos;
    CAutoPilotPathNode node1;
    CAutoPilotPathNode node2;
    node1.m_nAttachedNode = 0;
    node1.m_nLinkIndex = 0;
    node1.m_nDirection = 0;
    node1.m_nLane = 0;
    node2.m_nAttachedNode = 0;
    node2.m_nLinkIndex = 0;
    node2.m_nDirection = 0;
    node2.m_nLane = 0;

    s32 curNodeIdx = PathFind_FindNodeClosestToCoors(
        pVehicle->m_matrix.up.x, pVehicle->m_matrix.up.y, g_pThePaths, &pos, 0);
    CPathNode* nodes = g_pThePaths->m_pathNodes;
    u16* links = g_pThePaths->m_connections;
    CPathNode* pCurNode = &nodes[curNodeIdx];
    f32 lastCandidateX = pCurNode->GetX();
    f32 lastCandidateY = pCurNode->GetY();

    f32 minDist = 999999.9f;
    s32 bestNodeIdx = -1;
    u32 numLinks = pCurNode->NumLinks();
    for (u32 i = 0; i < numLinks; i++) {
        s32 candIdx = links[pCurNode->m_firstLink + i] & 0x3FFF;
        CPathNode* pCandNode = &nodes[candIdx];
        f32 cx = pCandNode->GetX();
        f32 cy = pCandNode->GetY();
        lastCandidateX = cx;
        lastCandidateY = cy;
        f32 dx = pos.x - cx;
        f32 dy = pos.y - cy;
        f32 d = sqrtf(dx * dx + dy * dy);
        if (d < minDist) {
            minDist = d;
            bestNodeIdx = candIdx;
        }
    }
    if (bestNodeIdx >= 0) {
        f32 fx = pVehicle->m_matrix.up.x;
        f32 fy = pVehicle->m_matrix.up.y;
        if (fx == 0.0f && fy == 0.0f) {
            fx = 1.0f;
        }
        CPathNode* pBestNode = &nodes[bestNodeIdx];
        f32 bx = pBestNode->GetX();
        f32 by = pBestNode->GetY();
        s32 firstIdx = bestNodeIdx;
        s32 secondIdx = curNodeIdx;
        if (fx * (lastCandidateX - bx) + fy * (lastCandidateY - by) < 0.0f) {
            firstIdx = curNodeIdx;
            secondIdx = bestNodeIdx;
        }
        node1.m_nAttachedNode = (s16)firstIdx;
        node2.m_nAttachedNode = (s16)secondIdx;
        pVehicle->AutoPilot.m_nPathFindNodesCount = 0;
        CCarCtrl_FindLinksToGoWithTheseNodes(pVehicle, &node1, &node2);
        node1.m_nLane = 0;
        node2.m_nLane = 0;
    }
    SetAutoPilotPathNodes(&pVehicle->AutoPilot, &node1, &node2, pVehicle, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_0043b580);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CCarCtrl_JoinCarWithRoadSystemGotoCoors(CVehicle* pVehicle, CVectorPad* targetPos, s32 unused) {
    (void)unused;
    CAutoPilot& autoPilot = pVehicle->AutoPilot;
    CAutoPilotPathNode node1;
    CAutoPilotPathNode node2;
    node1.m_nAttachedNode = 0;
    node1.m_nLinkIndex = 0;
    node1.m_nDirection = 0;
    node1.m_nLane = 0;
    node2.m_nAttachedNode = 0;
    node2.m_nLinkIndex = 0;
    node2.m_nDirection = 0;
    node2.m_nLane = 0;

    SetAutoPilotDestinationCoors(&autoPilot, pVehicle, targetPos);
    if (!autoPilot.m_bIgnorePathfinding) {
        CVectorPad curPos = pVehicle->m_matrix.pos;
        f32 dx = autoPilot.m_vecDestinationCoors.x - curPos.x;
        f32 dy = autoPilot.m_vecDestinationCoors.y - curPos.y;
        f32 rad = (f32)autoPilot.m_nSwitchDistance;
        if (dx * dx + dy * dy >= rad * rad) {
            CVectorPad dst = *targetPos;
            s16 numFound[8];
            numFound[0] = autoPilot.m_nPathFindNodesCount;
            CCarCtrl_ShouldIgnoreDisabledPathNodes(pVehicle);
            DoPathSearch(100.0f, g_pThePaths, 0, &curPos, -1, &dst,
                         autoPilot.m_aPathFindNodesInfo, numFound, 8,
                         pVehicle, NULL, -1, numFound[0]);
            curPos = pVehicle->m_matrix.pos;
            PathFind_RemoveBadStartNode(g_pThePaths, &curPos,
                                        autoPilot.m_aPathFindNodesInfo, numFound);
            autoPilot.m_nPathFindNodesCount = numFound[0];
            if (numFound[0] > 1) {
                CPathNode* nodes = g_pThePaths->m_pathNodes;
                node1.m_nAttachedNode = (s16)(autoPilot.m_aPathFindNodesInfo[0] - nodes);
                RemoveOnePathNode(&autoPilot);
                node2.m_nAttachedNode = (s16)(autoPilot.m_aPathFindNodesInfo[0] - nodes);
                RemoveOnePathNode(&autoPilot);
                CCarCtrl_FindLinksToGoWithTheseNodes(pVehicle, &node1, &node2);
                node1.m_nLane = 0;
                node2.m_nLane = 0;
                SetAutoPilotPathNodes(&autoPilot, &node1, &node2, pVehicle, 1);
                return 0;
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_0043b858);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCarCtrl_FindLinksToGoWithTheseNodes(CVehicle* pVehicle, CAutoPilotPathNode* pNode1, CAutoPilotPathNode* pNode2) {
    if (pVehicle->m_nRouteSeed != 0) {
        SetRandomSeed(pVehicle->m_nRouteSeed);
        pVehicle->m_nRouteSeed += 1;
    }

    CPathNode* nodes = g_pThePaths->m_pathNodes;
    s16* carPathConnections = g_pThePaths->m_carPathConnections;
    u16* links = g_pThePaths->m_connections;

    s32 node1Idx = pNode1->m_nAttachedNode;
    s32 node2Idx = pNode2->m_nAttachedNode;
    CPathNode* pCurNode = &nodes[node1Idx];
    s16 baseLink = pCurNode->m_firstLink;
    s32 i = 0;
    while ((links[baseLink + i] & 0x3FFF) != (u32)node2Idx && i < 12) {
        i++;
    }
    pNode2->m_nLinkIndex = carPathConnections[baseLink + i];
    pNode2->m_nDirection = (node2Idx <= node1Idx) ? 1 : -1;

    s32 bestIdx;
    if (pCurNode->NumLinks() == 1) {
        bestIdx = 0;
    } else {
        f32 minDist = 999999.9f;
        bestIdx = -1;
        s32 numLinks = pCurNode->NumLinks();
        for (s32 j = 0; j < numLinks; j++) {
            s32 candIdx = links[pCurNode->m_firstLink + j] & 0x3FFF;
            if (candIdx != node2Idx) {
                CVector p1;
                p1.x = pCurNode->GetX();
                p1.y = pCurNode->GetY();
                p1.z = pCurNode->GetZ();
                CPathNode* pCandNode = &nodes[candIdx];
                CVector p2;
                p2.x = pCandNode->GetX();
                p2.y = pCandNode->GetY();
                p2.z = pCandNode->GetZ();
                f32 d = Collision_DistToLine(&p1, &p2, &pVehicle->m_matrix.pos);
                if (d < minDist) {
                    minDist = d;
                    bestIdx = j;
                }
            }
        }
    }
    pNode1->m_nLinkIndex = carPathConnections[pCurNode->m_firstLink + bestIdx];
    s32 nextIdx = links[pCurNode->m_firstLink + bestIdx] & 0x3FFF;
    pNode1->m_nDirection = (nextIdx < node1Idx) ? -1 : 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_0043bac8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCarCtrl_GenerateEmergencyServicesCar(void) {
    CPed* pPlayerPed = FindPlayerPed();
    if (pPlayerPed->m_nWantedLevel < 4 &&
        CGame_currArea == 0 &&
        TheCamera_m_WideScreenOn == 0 &&
        CCarCtrl_NumRandomCars + CCarCtrl_NumLawEnforcerCars + CCarCtrl_NumMissionCars + CCarCtrl_NumParkedCars + CCarCtrl_NumAmbulancesOnDuty + CCarCtrl_NumFiretrucksOnDuty <= D_0048A9A8) {
        if (CCarCtrl_NumAmbulancesOnDuty == 0 && D_0048A61C != 0) {
            if (CAccidentManager_CountActiveAccidents(D_00716600) < 2) {
                if (CStreaming_HasModelLoaded(0xE3) == 0) {
                    CStreaming_SetModelIsDeletable(12);
                }
            } else {
                CVectorPad pos = FindPlayerCoors();
                f32 dist = 30.0f;
                CAccident* pAccident = CAccidentManager_FindNearestAccident(D_00716600, &pos, &dist);
                if (pAccident != NULL &&
                    CCarCtrl_CountCarsOfType(0xE3) < 2 &&
                    D_0048A988 + 30000 < m_snTimeInMilliseconds) {
                    CStreaming_RequestModel(0xE3, 4, D_004C8C00);
                    CStreaming_RequestModel(12, 1, D_004C8C00);
                    if (CStreaming_HasModelLoaded(0xE3) != 0 && CStreaming_HasModelLoaded(12) != 0) {
                        CVectorPad targetPos = pAccident->m_pVictim->m_matrix.pos;
                        if (CCarCtrl_GenerateOneEmergencyServicesCar(0xE3, &targetPos) != 0) {
                            D_0048A988 = m_snTimeInMilliseconds;
                        }
                    }
                }
            }
        }
        if (CCarCtrl_NumFiretrucksOnDuty == 0 && D_0048A61C != 0) {
            s32 bHasFire = 0;
            if (gFireManager[0] >= 3) {
                bHasFire = CFireManager_HasActiveFire(gFireManager);
            }
            if (!bHasFire) {
                if (CStreaming_HasModelLoaded(0xC2) == 0) {
                    CStreaming_SetModelIsDeletable(13);
                }
            } else {
                CVectorPad pos = FindPlayerCoors();
                f32 dist = 30.0f;
                CFire* pFire = CFireManager_FindNearestFire(gFireManager, &pos, &dist, 1);
                if (pFire != NULL &&
                    D_0048A98C + 35000 < m_snTimeInMilliseconds &&
                    CCarCtrl_CountCarsOfType(0xC2) < 2) {
                    CStreaming_RequestModel(0xC2, 4, D_004C8C00);
                    CStreaming_RequestModel(13, 1, D_004C8C00);
                    if (CStreaming_HasModelLoaded(0xC2) != 0 && CStreaming_HasModelLoaded(13) != 0) {
                        CVectorPad targetPos = pFire->m_vecPos;
                        if (CCarCtrl_GenerateOneEmergencyServicesCar(0xC2, &targetPos) != 0) {
                            D_0048A98C = m_snTimeInMilliseconds;
                        }
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_0043be00);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CCarCtrl_GenerateOneEmergencyServicesCar(s32 mi, CVectorPad* targetPos) {
    CVectorPad* pPlayerPos = FindPlayerCentreOfWorldForPlayer(PlayerInFocus);
    f32 px = pPlayerPos->x;
    f32 py = pPlayerPos->y;
    CVectorPad spawnPos;
    spawnPos.x = 0.0f;
    spawnPos.y = 0.0f;
    spawnPos.z = 0.0f;
    spawnPos.pad = 0.0f;
    s32 node1Idx = 0;
    s32 node2Idx = 0;
    f32 t = 0.0f;
    bool bFound = false;
    for (s32 attempt = 0; attempt < 5 && !bFound; attempt++) {
        if (PathFind_GenerateCarCreationCoors(px, py, 0.707f, 0.707f, 110.0f, -1.0f,
                                              g_pThePaths, 1, &spawnPos,
                                              &node1Idx, &node2Idx, &t, 0, 0) != 0) {
            CPathNode* pNode = &g_pThePaths->m_pathNodes[node1Idx];
            if (!pNode->IsWaterPath()) {
                s16 count[8];
                CWorld_FindObjectsKindaColliding(10.0f, &spawnPos, 1, count, 2, NULL, 0, 1, 1, 0, 0);
                if (count[0] == 0) {
                    bFound = true;
                }
            }
        }
    }
    if (!bFound) {
        return 0;
    }

    CVehicle* pVehicle = CreateAutomobileFromModel(
        CVehicle_NewFromPool(0x820), mi, 1, 1);
    CAutoPilot& autoPilot = pVehicle->AutoPilot;
    SetAutoPilotDestinationCoors(&autoPilot, pVehicle, targetPos);
    pVehicle->SetPosn(spawnPos.x, spawnPos.y, spawnPos.z);
    CVectorPad dst;
    dst.x = autoPilot.m_vecDestinationCoors.x;
    dst.y = autoPilot.m_vecDestinationCoors.y;
    dst.z = autoPilot.m_vecDestinationCoors.z;
    dst.pad = 0.0f;
    if (CCarCtrl_JoinCarWithRoadSystemGotoCoors(pVehicle, &dst, 0) == 0) {
        autoPilot.m_nCarMission = MISSION_GOTOCOORDS;
    } else {
        autoPilot.m_nCarMission = MISSION_GOTOCOORDS_STRAIGHT;
    }
    autoPilot.m_nDrivingStyle = DRIVINGSTYLE_AVOID_CARS;
    autoPilot.m_nCruiseSpeed = 25;
    autoPilot.m_fMaxTrafficSpeed = 25.0f;
    autoPilot.m_nTempAction = TEMPACT_NONE;

    f32 dx = autoPilot.m_vecDestinationCoors.x - spawnPos.x;
    f32 dy = autoPilot.m_vecDestinationCoors.y - spawnPos.y;
    f32 len = sqrtf(dx * dx + dy * dy);
    if (len == 0.0f) {
        dx = 1.0f;
    } else {
        dx /= len;
        dy /= len;
    }
    pVehicle->m_matrix.up.x = dx;
    pVehicle->m_matrix.up.y = dy;
    pVehicle->m_matrix.up.z = 0.0f;
    pVehicle->m_matrix.right.x = dy;
    pVehicle->m_matrix.right.y = -dx;
    pVehicle->m_matrix.right.z = 0.0f;
    pVehicle->m_matrix.at.x = 0.0f;
    pVehicle->m_matrix.at.y = 0.0f;
    pVehicle->m_matrix.at.z = 1.0f;

    CPathNode* pNode1 = &g_pThePaths->m_pathNodes[node1Idx];
    CPathNode* pNode2 = &g_pThePaths->m_pathNodes[node2Idx];
    f32 z1 = pNode1->GetZ();
    f32 z2 = pNode2->GetZ();
    spawnPos.z = z1 * (1.0f - t) + z2 * t;

    CColPoint hitPos;
    CEntity* pHitEntity = NULL;
    f32 bestZ = 1e9f;
    if (CWorld_ProcessVerticalLine(1000.0f, reinterpret_cast<const CVector*>(&spawnPos), &hitPos, &pHitEntity,
                                   1, 0, 0, 0, 1, 0, NULL, 0) != 0) {
        bestZ = hitPos.m_vecPosition.z;
    }
    if (CWorld_ProcessVerticalLine(-1000.0f, reinterpret_cast<const CVector*>(&spawnPos), &hitPos, &pHitEntity,
                                   1, 0, 0, 0, 1, 0, NULL, 0) != 0) {
        if (fabsf_c(hitPos.m_vecPosition.z - spawnPos.z) < fabsf_c(bestZ - spawnPos.z)) {
            bestZ = hitPos.m_vecPosition.z;
        }
    }
    if (bestZ == 1e9f) {
        if (pVehicle != NULL) {
            pVehicle->DestroyEntity(3);
        }
        return 0;
    }
    spawnPos.z = bestZ + pVehicle->GetDistanceFromCentreOfMassToBaseOfModel();
    pVehicle->SetPosn(spawnPos.x, spawnPos.y, spawnPos.z);
    CVectorPad zeroSpeed;
    zeroSpeed.x = 0.0f;
    zeroSpeed.y = 0.0f;
    zeroSpeed.z = 0.0f;
    zeroSpeed.pad = dst.pad;
    pVehicle->SetFrictionMoveSpeed(zeroSpeed);
    pVehicle->m_nFlags = (pVehicle->m_nFlags & ~0x1F0ULL) | 0x30ULL;
    CWorld_Add(pVehicle);
    if (mi == 0xC2) {
        pVehicle->m_bIsFireTruckOnDuty = true;
        CCarCtrl_NumFiretrucksOnDuty++;
        CarAI_AddFiretruckOccupants(pVehicle);
    } else if (mi == 0xE3) {
        pVehicle->m_bIsAmbulanceOnDuty = true;
        CCarCtrl_NumAmbulancesOnDuty++;
        CarAI_AddAmbulanceOccupants(pVehicle);
    }
    pVehicle->m_bSirenOrAlarm = true;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_0043c130);
#endif

void CCarCtrl_UpdateCarCount(CVehicle* pVehicle, bool bRemove) __asm__("FUN_0043c798");

#ifdef NON_MATCHING
void CCarCtrl_UpdateCarCount(CVehicle* pVehicle, bool bRemove) {
    if (!bRemove) {
        switch (pVehicle->m_nVehicleCreatedBy) {
        case RANDOM_VEHICLE:
            if (pVehicle->m_bIsLawEnforcer) {
                CCarCtrl_NumLawEnforcerCars++;
            }
            CCarCtrl_NumRandomCars++;
            break;
        case MISSION_VEHICLE:
            CCarCtrl_NumMissionCars++;
            break;
        case PARKED_VEHICLE:
            CCarCtrl_NumParkedCars++;
            break;
        case PERMANENT_VEHICLE:
            D_0048A97C++;
            break;
        }
    } else {
        switch (pVehicle->m_nVehicleCreatedBy) {
        case RANDOM_VEHICLE:
            if (pVehicle->m_bIsLawEnforcer) {
                CCarCtrl_NumLawEnforcerCars--;
                if (CCarCtrl_NumLawEnforcerCars < 0) {
                    CCarCtrl_NumLawEnforcerCars = 0;
                }
            }
            CCarCtrl_NumRandomCars--;
            if (CCarCtrl_NumRandomCars < 0) {
                CCarCtrl_NumRandomCars = 0;
            }
            break;
        case MISSION_VEHICLE:
            CCarCtrl_NumMissionCars--;
            if (CCarCtrl_NumMissionCars < 0) {
                CCarCtrl_NumMissionCars = 0;
            }
            break;
        case PARKED_VEHICLE:
            CCarCtrl_NumParkedCars--;
            if (CCarCtrl_NumParkedCars < 0) {
                CCarCtrl_NumParkedCars = 0;
            }
            break;
        case PERMANENT_VEHICLE:
            D_0048A97C--;
            if (D_0048A97C < 0) {
                D_0048A97C = 0;
            }
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_0043c798);
#endif

#ifdef NON_MATCHING
s64 CCarCtrl_ReturnZero1(void) __asm__("FUN_0043c928");
s64 CCarCtrl_ReturnZero1(void) {
    return 0;
}
#else
s64 FUN_0043c928(void) {
    return 0;
}
#endif

#ifdef NON_MATCHING
s64 CCarCtrl_ReturnZero2(void) __asm__("FUN_0043c930");
s64 CCarCtrl_ReturnZero2(void) {
    return 0;
}
#else
s64 FUN_0043c930(void) {
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 CCarCtrl_OkToCreateVehicleAtThisPosition(void) {
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/carctrl", FUN_0043c938);
#endif

#ifdef NON_MATCHING
void CCarCtrl_SetMaxNumberOfCars(u32 limit) __asm__("FUN_0043c948");
void CCarCtrl_SetMaxNumberOfCars(u32 limit) {
    D_0048A9B8 = limit;
}
#else
void FUN_0043c948(u32 limit) {
    D_0048A9B8 = limit;
}
#endif

#ifdef NON_MATCHING
void CCarCtrl_SetGenerateCarsToggle(u32 toggle) __asm__("FUN_0043c958");
void CCarCtrl_SetGenerateCarsToggle(u32 toggle) {
    D_0048A9BC = toggle;
}
#else
void FUN_0043c958(u32 toggle) {
    D_0048A9BC = toggle;
}
#endif

} // extern "C"
