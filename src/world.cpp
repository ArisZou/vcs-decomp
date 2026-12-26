#include "CEntity.h"
#include "CPool.h"
#include "CPtrList.h"
#include "CCollision.h"
#include "CObject.h"
#include "CAutomobile.h"
#include "CPed.h"
#include "CCutsceneMgr.h"
#include "CPlayerInfo.h"
#include "CModelInfo.h"
#include "CPathFind.h"
#include "CSpecialCarEntity.h"
#include "CWorld.h"
#include "misc_0038e1f8.h"

struct CWorldModelIndices {
    u8 m_pad00[0x4C];        // 0x00..0x4B
    u16 m_nFireHydrant;      // 0x4C
    u8 m_pad4E[0x3C];        // 0x4E..0x89
    u16 m_nExplodingBarrel;  // 0x8A
    u8 m_pad8C[0x2E];        // 0x8C..0xB9
    u16 m_nFence1;           // 0xBA
    u16 m_nFence2;           // 0xBC
    u16 m_nPetrolPump1;      // 0xBE
    u16 m_nPetrolPump2;      // 0xC0
};

extern "C" {
#ifndef NON_MATCHING
    extern CPtrNodeDoubleLink* D_004E4AA0;
#endif
    extern u8 D_004CD2D0;
    extern u8 D_004CD2D1;
    extern u8 CWorld_bIncludeDeadPeds __asm__("D_004CD180");
    extern u8 D_004CD2D2;
#ifndef NON_MATCHING
    extern u8 D_004CD2D3;
#endif
    extern u8 bForceProcessControl __asm__("D_004CD140");
    extern u8 D_004CD2D4;
    extern u8 D_004CD2D5;
    extern u32 CWorld_pIgnoreEntity __asm__("D_004CD184");
    extern u8 func_00474108[];
    extern u8 func_00470C20[];
    extern CPhysical* D_004CD2D8;
    extern u8 D_004CD2DC;

    extern u32 gScriptNetContext[] __asm__("D_006EDEC0");
    extern u32 D_004891B0;
    extern u8* gGameState __asm__("D_0048F820");
    extern u8* gpEmpireMgr __asm__("D_0048F050");
    extern u8 gPlayers[] __asm__("D_004E4910");
    extern u8* gWorldSectors __asm__("D_00486464");
    extern CPtrNodeDoubleLink*** gWorldLists __asm__("D_0048646C");
    extern CPool* ms_pPedPool __asm__("D_00487A94");
    extern u8 DMAudio[] __asm__("D_00520D60");

    void FerrisWheel_Shutdown(void) __asm__("FUN_00175600");
    void CGameState_Alloc(void) __asm__("FUN_00472cf8");
    void CutsceneInvoke427820(void*) __asm__("FUN_002801d8");
    void CEmpireMgr_Alloc(s32) __asm__("FUN_0046ffb8");
    void RemoveAllEmpireSiteObjects(void*) __asm__("FUN_002e43c8");
    void RemoveAllProjectiles(void) __asm__("FUN_00181b78");
    void DeleteAllTempObjects(void) __asm__("FUN_00133398");
    void DeleteAllMissionObjects(void) __asm__("FUN_00133480");
    void CPopulation_ConvertAllObjectsToDummyObjects(void) __asm__("FUN_002b0da8");
    void FUN_002472b0(void*);
    void* CPedPool_GetAt(CPool*, u32) __asm__("FUN_00471788");
    void FUN_004740b0(CPool*);
    void FUN_002881f0(void);
    void AudioManager_SetEntityStatus(void*, u32, s32) __asm__("FUN_002fa430");
    void CPhysical_AddToMovingList(CEntity*) __asm__("FUN_00347c28");
    void FUN_00347ca0(CEntity*);
    void CVehicle_DeleteOccupants(CEntity*) __asm__("FUN_003e6660");
    void QuitEnteringCar(CEntity*) __asm__("FUN_003021c0");
    void RemovePedFromVehicle(CEntity*, s32) __asm__("FUN_00219f08");

    extern u16 ms_nCurrentScanCode __asm__("D_00486468");
    extern u32* ms_modelInfoPtrs __asm__("D_00486518");

    void CWorld_ClearScanCodes(void) __asm__("FUN_001943b8");
    CSector* CWorld_GetSector(s32 x, s32 y) __asm__("FUN_00472698");
    void FUN_003931d0(CColLine* colLine, const CVector* pos1, const CVector* pos2);
    s32 CWorld_ProcessVerticalLineSector(CSector* sector, CColLine* colLine, CColPoint* colPoint, CEntity** entity, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 seeThrough, CStoredCollPoly* poly, s32 ignore) __asm__("FUN_00192360");
    s32 CWorld_ProcessVerticalLineSectorList(CPtrListDoubleLink* list, CColLine* colLine, CColPoint* colPoint, f32* minDist, CEntity** entity, s32 seeThrough, CStoredCollPoly* poly, s32 ignore) __asm__("FUN_001925c8");
    s32 CCollision_ProcessVerticalLine(CColLine* colLine, CEntity* entity, CColModel* colModel, CColPoint* colPoint, f32* minDist, s32 a5, s32 seeThrough, CStoredCollPoly* poly) __asm__("FUN_002b8508");
#ifdef NON_MATCHING
    extern s32 ms_nNumNearbyVehicles __asm__("D_00486470");
    extern CEntity* ms_apNearbyVehicles[] __asm__("D_004E5AB0");
    void CParticleObject_AddObject(s32 type, const CVectorPad* pos, s32 remove) __asm__("FUN_00228e88");
    void CVehicle_InflictDamage(f32 damage, CEntity* veh, CEntity* culprit, u32 weaponType, void* pos) __asm__("FUN_003e80a0");
    void CWorld_TriggerExplosionSectorList(f32 radius, f32 force, CPtrListDoubleLink* list, const CVector* pos, CEntity* reason, s32 bProcessRemote, s32 bDoubleDamage, u32 crimeType) __asm__("FUN_001929a8");
    void CWorld_UpdateNearbyVehicles(void) __asm__("FUN_001941b0");
    void CWorld_FindObjectsKindaCollidingSectorList(f32 radius, CPtrListDoubleLink* list, const CVector* pos, s32 b2D, s16* outCount, s16 maxCount, CEntity** outEntities) __asm__("FUN_00195760");
    s32 CWorld_IsWanderPathClear(f32 maxZDiff, const CVector* p1, const CVector* p2, s32 maxSteps) __asm__("FUN_00199600");
#else
    void FUN_001929a8(f32 radius, f32 force, CPtrListDoubleLink* list, const CVector* pos, CEntity* reason, s32 bArg5, s32 bArg6, u32 crimeType);
    void FUN_001941b0(void);
    void FUN_00195760(f32 radius, CPtrListDoubleLink* list, const CVector* pos, s32 b2D, s16* outCount, s16 maxCount, CEntity** outEntities);
    s32 FUN_00199600(f32 maxZDiff, const CVector* p1, const CVector* p2, s32 maxSteps);
#endif

    s32 CWorld_ProcessVerticalLine(f32 z, const CVector* pos, CColPoint* colPoint, CEntity** entity, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 seeThrough, CStoredCollPoly* poly, s32 ignore) __asm__("FUN_001921a0");
    void CWorld_TriggerExplosion(f32 radius, f32 power, const CVector* pos, CEntity* creator, s32 bProcessRemote, s32 unk, s32 soundType) __asm__("FUN_00192760");

    extern s32 D_00486470;
    extern CEntity* D_004E5AB0[];

    u32 FUN_00199b00(CEntity*);
    s32 CCollision_TestLineOfSight(const CColLine* colLine, const CMatrix* matrix, CColModel* colModel, s32 ignoreSeeThrough, s32 ignoreShootThrough) __asm__("FUN_002b7a10");

    CEntity* FUN_00194180(s32 idx);
    CEntity* CWorld_GetNearbyVehicle(s32 idx) __asm__("FUN_00194180");
    void CWorld_ClearScanCodes(void) __asm__("FUN_001943b8");
    void CWorld_ClearScanCodes(void) __asm__("FUN_001943b8");
    s32 CWorld_GetIsLineOfSightSectorClear(CSector* sector, CColLine* colLine, s32 checkBuildings, s32 checkVehicles, s32 checkPeds, s32 checkObjects, s32 checkDummies, s32 ignoreSeeThrough, s32 ignoreSomeObjects, s32 ignoreCameraObjects) __asm__("FUN_001944b8");
    s32 CWorld_GetIsLineOfSightSectorListClear(CPtrListDoubleLink* list, CColLine* colLine, s32 ignoreSeeThrough, s32 ignoreSomeObjects, s32 ignoreCameraObjects) __asm__("FUN_001946b8");

    extern CPool* ms_pVehiclePool __asm__("D_00487A98");
    extern CPool* ms_pObjectPool __asm__("D_00487AA4");
    extern u8 gFireManager[] __asm__("D_0051D7D0");

    void FUN_00355e68(CEntity*, CEntity*);
    s32 IsPedInVehicle(CEntity*) __asm__("FUN_00219d50");
    void CFireManager_StartFireOnEntity(f32, void*, CEntity*, CEntity*, s32, s32) __asm__("FUN_002bd7c8");
    s32 IsPedPlayer(CEntity*) __asm__("FUN_0020c310");
    void CPed_SetFleePos(CEntity*, void*, s32) __asm__("FUN_00205a68");
    void CPed_InflictDamage(f32, CEntity*, CEntity*, s32, s32, s32, s32) __asm__("FUN_001d7940");

    f32 CWorld_FindGroundZForCoord(f32 x, f32 y) __asm__("FUN_00196778");
    f32 CWorld_FindGroundZFor3DCoord(f32 x, f32 y, f32 z, s32* outFound) __asm__("FUN_001967f8");
    f32 CWorld_FindRoofZFor3DCoord(f32 x, f32 y, f32 z, s32* outFound) __asm__("FUN_00196898");
    void CWorld_RemoveReferencesToDeletedObject(CEntity* entity) __asm__("FUN_00196940");
    void CWorld_SetPedsOnFire(f32 x, f32 y, f32 z, f32 radius, CEntity* reason) __asm__("FUN_00196b38");
    void CWorld_SetPedsChoking(f32 x, f32 y, f32 z, f32 radius, CEntity* reason) __asm__("FUN_00196cf0");
    void CWorld_SetCarsOnFire(f32 x, f32 y, f32 z, f32 radius, CEntity* reason) __asm__("FUN_00196ec8");
    void CWorld_SetObjectsOnFire(f32 x, f32 y, f32 z, f32 radius, CEntity* reason) __asm__("FUN_00197068");

    extern u32 TheCamera_m_WideScreenOn __asm__("D_006F4D14");
    extern u32 D_004E4AA0_tail;

    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");

    s32 CVehicle_CanBeDeleted(CEntity*) __asm__("FUN_003e69f0");
    void RemoveDriver(CEntity*) __asm__("FUN_003e8f50");
    void CVehicle_SetDriver(CEntity*, s32) __asm__("FUN_003f3918");
    void CPed_SetMyVehicle(CEntity*, s32) __asm__("FUN_002195d8");
    CEntity* CVehicle_GetPassenger(CEntity*, s32) __asm__("FUN_003f3968");
    void CVehicle_RemovePassenger(CEntity*, CEntity*) __asm__("FUN_003e8ab8");
    void FUN_003f3978(CEntity*, s32, CEntity*);
    void CCarCtrl_RemoveFromInterestingVehicleList(CEntity*) __asm__("FUN_0043b4e0");
    void DeleteAllTempObjectsInArea(f32, void*) __asm__("FUN_00133568");
    void CFireManager_ExtinguishPoint(f32, void*, void*) __asm__("FUN_002be9f8");
    void CExplosion_RemoveExplosionsInRadius(f32, void*) __asm__("FUN_002e3448");
    void FUN_0038dfe0(void);
    void CPickups_RemoveUnnecessaryPickups(f32, const CVector*) __asm__("FUN_001e15f0");
    void ExtinguishCarFire(CVehicle* veh) __asm__("FUN_003ea548");
    void SetFrictionMoveSpeed(CEntity*, void*) __asm__("FUN_003562c0");
    s32 IsPedInControl(CEntity*) __asm__("FUN_001fd9e0");
    void CPed_SetLastPedState(CEntity*, s32) __asm__("FUN_002190c0");
    void CPed_ResetPedState(CEntity*) __asm__("FUN_00201ef0");
    void SetPedObjective(CEntity*, s32) __asm__("FUN_003bb4e0");
    f32 FloorF(f32) __asm__("FUN_0044a1e8");
    s32 CWaterLevel_GetWaterLevel(f32, f32, f32, f32*, s32) __asm__("FUN_0026ee50");

    void CWorld_ClearExcitingStuffFromArea(f32 radius, const CVector* pos, u32 flag) __asm__("FUN_001984a8");
    void CWorld_ClearCarsFromArea(f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2) __asm__("FUN_001988a8");
    void CWorld_ClearPedsFromArea(f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2) __asm__("FUN_00198ae0");
    void CWorld_SetAllCarsCanBeDamaged(u64 val) __asm__("FUN_00198c78");
    void CWorld_ExtinguishAllCarFiresInArea(f32 radius, const CVector* pos) __asm__("FUN_00198d20");
    void CWorld_CallOffChaseForArea(f32 x1, f32 y1, f32 x2, f32 y2) __asm__("FUN_00198e30");
    void CWorld_CallOffChaseForAreaSectorListVehicles(f32 x1, f32 y1, f32 x2, f32 y2, f32 x1b, f32 y1b, f32 x2b, f32 y2b, CPtrListDoubleLink* list) __asm__("FUN_001990e8");
    void CWorld_CallOffChaseForAreaSectorListPeds(f32 x1, f32 y1, f32 x2, f32 y2, f32 x1b, f32 y1b, f32 x2b, f32 y2b, CPtrListDoubleLink* list) __asm__("FUN_00199458");

    s32 CGarages_IsModelIndexADoor(s16) __asm__("FUN_0025e6a0");
    void CColModel_Construct(void*) __asm__("FUN_00288440");

    void CWorld_StopAllLawEnforcersInTheirTracks(void) __asm__("FUN_00199a20");
    s32 CWorld_IsSpecialMissionCharacter(CEntity* entity) __asm__("FUN_00199b68");
#ifdef NON_MATCHING
    u32 CWorld_GetCurrentPlayer(void) __asm__("FUN_00199bb8");
    void CWorld_ClearPlayerData(s32 clearColModel, u32 playerMask) __asm__("FUN_00199bc8");
    void CWorld_ResetPlayerData(void) __asm__("FUN_00199c80");
#else
    u32 FUN_00199bb8(void);
    void FUN_00199bc8(s32 a0, u32 a1);
    void FUN_00199c80(void);
#endif

    void CWorld_FindObjectsInRange(f32 radius, const CVector* pos, s32 b2D, s16* outCount, s16 maxCount, CEntity** outEntities, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 repeat) __asm__("FUN_00194858");
    void CWorld_FindObjectsInRangeSectorList(f32 radius, CPtrListDoubleLink* list, const CVector* pos, s32 b2D, s16* outCount, s16 maxCount, CEntity** outEntities) __asm__("FUN_00194c10");
    void CWorld_FindAttachedEntitiesInRangeSectorList(f32 radius, CPtrListDoubleLink* list, const CVector* pos, s32 b2D, s16* outCount, s16 maxCount, CEntity** outEntities, s32 vehicles, s32 peds, s32 objects) __asm__("FUN_00194d00");
    void CWorld_FindObjectsOfTypeInRange(f32 radius, s32 modelId, const CVector* pos, s32 b2D, s16* outCount, s16 maxCount, CEntity** outEntities, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies) __asm__("FUN_00194ec8");
    void CWorld_FindObjectsOfTypeInRangeSectorList(f32 radius, s16 modelId, CPtrListDoubleLink* list, const CVector* pos, s32 b2D, s16* outCount, s16 maxCount, CEntity** outEntities) __asm__("FUN_00195288");

    void CWorld_FindObjectsKindaColliding(f32 radius, const CVector* pos, s32 b2D, s16* outCount, s16 maxCount, CEntity** outEntities, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies) __asm__("FUN_00195380");
    void CWorld_FindObjectsIntersectingCube(const CVector* minPos, const CVector* maxPos, s16* outCount, s16 maxCount, CEntity** outEntities, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies) __asm__("FUN_00195880");
    void CWorld_FindObjectsIntersectingCubeSectorList(CPtrListDoubleLink* list, const CVector* minPos, const CVector* maxPos, s16* outCount, s16 maxCount, CEntity** outEntities) __asm__("FUN_00195c08");
    void CWorld_FindObjectsIntersectingAngledCollisionBox(f32 minXf, f32 minYf, f32 maxXf, f32 maxYf, const CBox* box, const CMatrix* matrix, const CVector* origin, s16* outCount, s16 maxCount, CEntity** outEntities, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies) __asm__("FUN_00195d30");
    void CWorld_FindObjectsIntersectingAngledCollisionBoxSectorList(CPtrListDoubleLink* list, const CBox* box, const CMatrix* matrix, const CVector* origin, s16* outCount, s16 maxCount, CEntity** outEntities) __asm__("FUN_001960f0");
    void CWorld_FindMissionEntitiesIntersectingCube(const CVector* minPos, const CVector* maxPos, s16* outCount, s16 maxCount, CEntity** outEntities, s32 vehicles, s32 peds, s32 objects) __asm__("FUN_00196300");
    void CWorld_FindMissionEntitiesIntersectingCubeSectorList(CPtrListDoubleLink* list, const CVector* minPos, const CVector* maxPos, s16* outCount, s16 maxCount, CEntity** outEntities, s32 bIsVehicleList, s32 bIsPedList) __asm__("FUN_00196620");

    extern s32 ms_numModelInfos __asm__("D_004CD10C");

    void CPopulation_RemovePed(CEntity*) __asm__("FUN_002b33a0");
    s32 FindNodeClosestToCoors(f32, CPathFind*, void*, s32, s32, s32, s32, s32, s32) __asm__("FUN_00268880");
    void CEntity_RegisterReference(s32, void*) __asm__("FUN_0036d480");
    void RemoveDetonatorProjectiles(s64 owner) __asm__("FUN_00180ec0");

    void CColModel_Destruct(void*, s32) __asm__("FUN_002884f0");

    void CWorld_RemoveFallenPeds(void) __asm__("FUN_001971f8");
    void CWorld_RemoveFallenCars(void) __asm__("FUN_00197480");
    void CWorld_UseDetonator(CEntity* shooter) __asm__("FUN_001977c0");
    void FUN_00197ef0(void);
    void CWorld_DestroyTestSphereColModel(void) __asm__("FUN_00197ef0");
    void CWorld_RemoveEntityInsteadOfProcessingIt(CEntity* entity) __asm__("FUN_00198408");

    extern u8* gModelInfo __asm__("D_00481960");

    s32 FUN_00125f78(void*);
    s32 CWorld_ProcessLineOfSightSectorList(CPtrListDoubleLink* list, CColLine* colLine, CColPoint* colPoint, f32* minDist, CEntity** entity, s32 seeThrough, s32 ignoreSomeObjects, s32 ignoreShootThrough) __asm__("FUN_00191c00");

    s32 CWorld_ProcessLineOfSightSector(CSector* sector, CColLine* colLine, CColPoint* colPoint, f32* minDist, CEntity** entity, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 seeThrough, s32 ignoreSomeObjects, s32 ignoreShootThrough, s32 ignoreCameraObjects) __asm__("FUN_001918e8");
    void FUN_00193248(CEntity* entity);
    void CWorld_SetPedIgnoreEntity(CEntity* entity) __asm__("FUN_00193248");

    extern u8 D_004CD2D2;
#ifndef NON_MATCHING
    extern u8 D_004CD2D3;
#endif
    extern u8* gpModelIndices __asm__("D_0048A040");
    extern u32 TheCamera_m_PlayerWeaponMode_Mode __asm__("D_006F4CC0");
    extern u8 D_004E4900;
    extern CColModel D_004E48A0;
    extern u8 gTempColPoint[] __asm__("D_004E52B0");

    CColModel* AnimatePedColModelSkinned(CBaseModelInfo*, void*) __asm__("FUN_00328fe8");
    s32 IsSpecialVehicleType(void) __asm__("FUN_003f3300");
    s32 CCollision_ProcessLineOfSight(CColLine*, CEntity*, CColModel*, CColPoint*, f32*, s32, s32) __asm__("FUN_002b7e88");
    void CColPoint_Assign(CColPoint*, const CColPoint*) __asm__("FUN_00108d58");
    void CWeapon_BlowUpExplosiveThings(CEntity*) __asm__("FUN_002d00b8");
    void CGlass_WindowRespondsToExplosion(CEntity*, void*) __asm__("FUN_0012f420");
    void FUN_00228e88(s32, void*, s32);
    void ObjectDamage(f32, CEntity*, s32) __asm__("FUN_001330d0");
    void CPhysical_ApplyMoveForce(f32, f32, f32, CEntity*) __asm__("FUN_00347d20");
    void CPhysical_ApplyTurnForce(f32, f32, f32, s32, s32, f32, CEntity*) __asm__("FUN_00347e78");
    void CCarCtrl_SwitchVehicleToRealPhysics(CEntity*) __asm__("FUN_0043b558");
    void FUN_003e80a0(f32, CEntity*, CEntity*, u32, void*);
    u32 CPed_GetLocalDirectionOffset(CEntity*, void*) __asm__("FUN_001fbbf0");
    void CPed_SetFall(CEntity*, s32, u32, s32) __asm__("FUN_002022f0");
    void CEventList_RegisterEvent(s32, s32, CEntity*, CEntity*, s32) __asm__("FUN_002792c0");
    void NotifyTargetPedJacked(CEntity*, CEntity*) __asm__("FUN_00307550");
    void atexit(void (*fn)(void)) __asm__("FUN_00460530");
    s32 CCollision_ProcessColModels(void*, void*, CEntity*, void*, void*, s32, s32) __asm__("FUN_002b8ed0");

    CEntity* CWorld_TestSphereAgainstWorld(f32 radius, const CVectorPad* pos, CEntity* ignore, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 ignoreSomeObjects, s32 checkCameraObjects, s32 ignoreStreetLights) __asm__("FUN_00197908");
    CEntity* CWorld_TestSphereAgainstSectorList(f32 radius, CPtrListDoubleLink* list, const CVectorPad* pos, CEntity* ignore, s32 ignoreSomeObjects, s32 ignoreStreetLights) __asm__("FUN_00197f18");

    extern u32 m_FrameCounter __asm__("D_004CD124");
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern f32 D_00486474;
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern u32 gpEmpireHudList __asm__("D_0048F370");

    void WaterLevel_PruneEntityReferences(void) __asm__("FUN_0036d698");
    u64 FUN_0011b680(void);
    void FUN_0011c958(u64);
    void FUN_002ac0d8(void*);
    void FUN_002ac080(void*);
    void UpdateRwFrame(CEntity*) __asm__("FUN_003c3208");
    f32 PowF(f32, f32) __asm__("FUN_0044aa28");
    void PositionAttachedPed(CEntity*) __asm__("FUN_00213fb8");
    void SetInVehicle(CEntity*, s32) __asm__("FUN_00219cb8");
    void FUN_00301dd8(CEntity*);
    void FUN_00301500(CEntity*);
    void SetPedPositionInCar(CEntity*) __asm__("FUN_0020c468");
    void FUN_003033d0(CEntity*);
    void UpdateAttach(CEntity*) __asm__("FUN_00132328");
    void FUN_003aebf8(void);
    void CEmpireHud_Alloc(void) __asm__("FUN_00470cb0");
    void EmpireHudList_Update(u32) __asm__("FUN_00104bb0");
    void FUN_002473c0(void);
    void FUN_002fcc58(void);
    void FUN_002fcc60(void);
    CEntity* FUN_002804b0(void*, s32);

    void FUN_001933c0(void);
    void CWorld_Process(void) __asm__("FUN_001933c0");

    void FUN_0018f570(void);
    void CWorld_Initialise(void) __asm__("FUN_0018f570");
    void FUN_0018f5d0(void);
    void CWorld_Add(CEntity* entity) __asm__("FUN_0018f8f8");
    void FUN_0018fa50(CEntity* entity, s32 flag);
    void CWorld_ShutDown(void) __asm__("FUN_0018f5d0");
    void CWorld_Add(CEntity* entity) __asm__("FUN_0018f8f8");
    void CWorld_Remove(CEntity* entity, s32 flag) __asm__("FUN_0018fa50");
    s32 CWorld_GetIsLineOfSightClear(const CVector* p1, const CVector* p2,
                                     s32 buildings, s32 vehicles, s32 peds,
                                     s32 objects, s32 dummies, s32 doSeeThroughCheck,
                                     s32 ignoreSomeObjects, s32 ignoreCameraObjects)
        __asm__("FUN_0018fc88");
    s32 CWorld_ProcessLineOfSight(const CVector* point1, const CVector* point2,
                                  CColPoint* colPoint, CEntity** entity,
                                  s32 checkBuildings, s32 checkVehicles, s32 checkPeds,
                                  s32 checkObjects, s32 checkDummies, s32 ignoreSeeThrough,
                                  s32 ignoreSomeObjects, s32 ignoreShootThrough,
                                  s32 ignoreCameraObjects)
        __asm__("FUN_001908c0");
}

#ifdef NON_MATCHING
void CWorld_Initialise(void) {
    D_004CD2D0 = 0;
    D_004CD2D1 = 0;
    CWorld_bIncludeDeadPeds = 0;
    D_004CD2D2 = 0;
    CWorld::bIncludeBikers = 0;
    bForceProcessControl = 0;
    D_004CD2D4 = 0;
    D_004CD2D5 = 0;
    CWorld_pIgnoreEntity = 0;
    D_004CD2D8 = 0;
    D_004CD2DC = 0;
}
#else
void FUN_0018f570(void) {
    D_004CD2D0 = 0;
    D_004CD2D1 = 0;
    CWorld_bIncludeDeadPeds = 0;
    D_004CD2D2 = 0;
    D_004CD2D3 = 0;
    bForceProcessControl = 0;
    D_004CD2D4 = 0;
    D_004CD2D5 = 0;
    CWorld_pIgnoreEntity = 0;
    D_004CD2D8 = 0;
    D_004CD2DC = 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWorld_ShutDown(void) {
    gScriptNetContext[5] = 1;
    D_004891B0 = 1;
    FerrisWheel_Shutdown();
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    if (reinterpret_cast<CCutsceneMgr*>(gGameState)->m_nState == 2) {
        if (gGameState == NULL) {
            CGameState_Alloc();
        }
        CutsceneInvoke427820(gGameState);
    }
    if (gpEmpireMgr == NULL) {
        CEmpireMgr_Alloc(0);
    }
    RemoveAllEmpireSiteObjects(gpEmpireMgr);
    RemoveAllProjectiles();
    DeleteAllTempObjects();
    DeleteAllMissionObjects();
    CPopulation_ConvertAllObjectsToDummyObjects();

    CPlayerInfo* player = reinterpret_cast<CPlayerInfo*>(gPlayers);
    s32 i = 0;
    do {
        CEntity* ped = player->m_pPed;
        if (ped != NULL) {
            CWorld_Remove(ped, 1);
            ped = player->m_pPed;
            if (ped != NULL) {
                ped->DestroyEntity(3);
            }
            player->m_pPed = NULL;
        }
        i--;
        FUN_002472b0(player);
        player++;
    } while (i >= 0);

    CSector* sectors = reinterpret_cast<CSector*>(gWorldSectors);
    for (s32 s = 0; s < 0x9C4; s++) {
        CSector* sector = &sectors[s];
        CPtrNodeDoubleLink* node = sector->m_peds.m_pNode;
        while (node != NULL) {
            CEntity* ent = static_cast<CEntity*>(node->pItem);
            node = node->pPrev;
            CWorld_Remove(ent, 1);
            if (ent != NULL) {
                ent->DestroyEntity(3);
            }
        }
        node = **gWorldLists;
        while (node != NULL) {
            CEntity* ent = static_cast<CEntity*>(node->pItem);
            node = node->pPrev;
            if (ent->m_nFlags1_3 == 2 &&
                static_cast<CVehicle*>(ent)->m_vehType == 5) {
                CWorld_Remove(ent, 1);
                if (ent != NULL) {
                    ent->DestroyEntity(3);
                }
            }
        }
        node = sector->m_vehicles.m_pNode;
        while (node != NULL) {
            CEntity* ent = static_cast<CEntity*>(node->pItem);
            node = node->pPrev;
            CWorld_Remove(ent, 1);
            if (ent != NULL) {
                ent->DestroyEntity(3);
            }
        }
    }

    s32 k = 0x9C2;
    do {
        k--;
    } while (k >= 0);

    for (u32 idx = 0; idx < (u32)ms_pPedPool->m_nSize; idx++) {
        CEntity* ped = static_cast<CEntity*>(CPedPool_GetAt(ms_pPedPool, idx));
        if (ped != NULL) {
            CWorld_Remove(ped, 1);
            ped->DestroyEntity(3);
        }
    }
    FUN_004740b0(ms_pPedPool);
    FUN_002881f0();
    D_004891B0 = 0;
    gScriptNetContext[5] = 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/world", FUN_0018f5d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (bitfield shift/scheduling diff only)
void CWorld_Add(CEntity* entity) {
    typedef void (*AddEntityFn)(CEntity*);
    if (entity->m_nFlags1_3 == 2 || entity->m_nFlags1_3 == 3) {
        AudioManager_SetEntityStatus(DMAudio, static_cast<CPhysical*>(entity)->m_audioEntityId, 1);
    }
    if (entity->m_nFlags1_3 == 2) {
        static_cast<CVehicle*>(entity)->m_nFlags268 |= 0x8000000ULL;
    }
    if (!entity->m_bFlag23) {
        reinterpret_cast<AddEntityFn*>(entity->m_vtable)[2](entity);
    } else {
        CPtrNodeDoubleLink* node = static_cast<CPtrNodeDoubleLink*>(CPtrNodeDoubleLink::operator new(sizeof(CPtrNodeDoubleLink)));
        node->pItem = entity;
        CPtrNodeDoubleLink** head = &(*gWorldLists)[entity->m_nType];
        node->pNext = NULL;
        node->pPrev = *head;
        if (*head != NULL) {
            (*head)->pNext = node;
        }
        *head = node;
    }
    if (entity->m_nFlags1_3 != 1 && entity->m_nFlags1_3 != 6 &&
        !entity->m_bFlag11 && !entity->m_bFlag43) {
        static_cast<CPhysical*>(entity)->AddToMovingList();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_0018f8f8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (bitfield shift/scheduling diff only)
void CWorld_Remove(CEntity* entity, s32 flag) {
    typedef void (*RemoveEntityFn)(CEntity*);
    if (entity->m_nFlags1_3 == 2) {
        if (flag != 2) {
            entity->m_nEntityStatus = 4;
            CVehicle_DeleteOccupants(entity);
        }
        static_cast<CVehicle*>(entity)->m_nFlags268 &= ~0x8000000ULL;
    } else if (entity->m_nFlags1_3 == 3 && flag != 2) {
        CPed* ped = static_cast<CPed*>(entity);
        if (ped->m_pMyVehicle != NULL) {
            RemovePedFromVehicle(entity, 1);
        } else if (ped->m_nPedState == 0x3D) {
            QuitEnteringCar(entity);
        }
    }
    if (entity->m_nFlags1_3 == 2 || entity->m_nFlags1_3 == 3) {
        AudioManager_SetEntityStatus(DMAudio, static_cast<CPhysical*>(entity)->m_audioEntityId, 0);
    }
    if (!entity->m_bFlag23) {
        reinterpret_cast<RemoveEntityFn*>(entity->m_vtable)[3](entity);
    } else {
        CPtrNodeDoubleLink** head = &(*gWorldLists)[entity->m_nType];
        CPtrNodeDoubleLink* node = *head;
        while (node != NULL) {
            CPtrNodeDoubleLink* next = node->pPrev;
            if (node->pItem == entity) {
                if (*head == node) {
                    *head = node->pPrev;
                }
                if (node->pNext != NULL) {
                    node->pNext->pPrev = node->pPrev;
                }
                if (node->pPrev != NULL) {
                    node->pPrev->pNext = node->pNext;
                }
                CPtrNodeDoubleLink::operator delete(node);
            }
            node = next;
        }
    }
    if (entity->m_nFlags1_3 != 1 && entity->m_nFlags1_3 != 6 &&
        !entity->m_bFlag11 && !entity->m_bFlag43) {
        static_cast<CPhysical*>(entity)->RemoveFromMovingList();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_0018fa50);
#endif
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CWorld_GetIsLineOfSightClear(const CVector* p1, const CVector* p2,
                                 s32 buildings, s32 vehicles, s32 peds,
                                 s32 objects, s32 dummies, s32 doSeeThroughCheck,
                                 s32 ignoreSomeObjects, s32 ignoreCameraObjects) {
    if (ms_nCurrentScanCode < 0xFFFF) {
        ms_nCurrentScanCode++;
    } else {
        CWorld_ClearScanCodes();
        ms_nCurrentScanCode = 1;
    }

    f32 x1f = p1->x;
    f32 y1f = p1->y;
    f32 x2f = p2->x;
    f32 y2f = p2->y;
    s32 x1 = (s32)(x1f * 0.0125f + 30.0f);
    s32 y1 = (s32)(y1f * 0.0125f + 25.0f);
    s32 x2 = (s32)(x2f * 0.0125f + 30.0f);
    s32 y2 = (s32)(y2f * 0.0125f + 25.0f);
    if (x1 >= 50) x1 = 49;
    if (y1 >= 50) y1 = 49;
    if (y2 >= 50) y2 = 49;
    if (x2 >= 50) x2 = 49;
    if (x1 < 0) x1 = 0;
    if (y1 < 0) y1 = 0;
    if (x2 < 0) x2 = 0;
    if (y2 < 0) y2 = 0;

    CColLine colLine;

#define CHECK_LOS_SECTOR(sx, sy)                                                              \
    do {                                                                                      \
        CSector* sector = CWorld_GetSector((sx), (sy));                                           \
        FUN_003931d0(&colLine, p1, p2);                                                       \
        if (CWorld_GetIsLineOfSightSectorClear(sector, &colLine, buildings, vehicles, peds,   \
                         objects, dummies, doSeeThroughCheck, ignoreSomeObjects,             \
                         ignoreCameraObjects) != 1) {                                         \
            return 0;                                                                         \
        }                                                                                     \
    } while (0)

    if (x1 == x2) {
        if (y1 == y2) {
            CSector* sector = CWorld_GetSector(x2, y1);
            FUN_003931d0(&colLine, p1, p2);
            return CWorld_GetIsLineOfSightSectorClear(sector, &colLine, buildings, vehicles, peds,
                                objects, dummies, doSeeThroughCheck, ignoreSomeObjects,
                                ignoreCameraObjects);
        }
        if (y1 < y2) {
            while (y1 <= y2) {
                CHECK_LOS_SECTOR(x1, y1);
                y1++;
            }
        } else {
            do {
                CHECK_LOS_SECTOR(x1, y1);
                y1--;
            } while (y1 >= y2);
        }
        return 1;
    }

    if (y1 == y2) {
        if (x1 < x2) {
            while (x1 <= x2) {
                CHECK_LOS_SECTOR(x1, y1);
                x1++;
            }
        } else {
            do {
                CHECK_LOS_SECTOR(x1, y1);
                x1--;
            } while (x1 >= x2);
        }
        return 1;
    }

    f32 slope = (y2f - y1f) / (x2f - x1f);
    if (x1f < x2f) {
        s32 nextY = (s32)((y1f + (((f32)x1 - 29.0f) * 80.0f - x1f) * slope) * 0.0125f + 25.0f);
        if (nextY >= 50) nextY = 49;
        if (nextY < 0) nextY = 0;

        if (y1 < nextY) {
            while (y1 <= nextY) {
                CHECK_LOS_SECTOR(x1, y1);
                y1++;
            }
        } else {
            do {
                CHECK_LOS_SECTOR(x1, y1);
                y1--;
            } while (y1 >= nextY);
        }

        s32 curY = nextY;
        s32 curX = x1 + 1;
        while (curX < x2) {
            s32 endY = (s32)((y1f + (((f32)curX - 29.0f) * 80.0f - x1f) * slope) * 0.0125f + 25.0f);
            if (endY >= 50) endY = 49;
            if (endY < 0) endY = 0;
            if (curY < endY) {
                while (curY <= endY) {
                    CHECK_LOS_SECTOR(curX, curY);
                    curY++;
                }
            } else {
                do {
                    CHECK_LOS_SECTOR(curX, curY);
                    curY--;
                } while (curY >= endY);
            }
            curY = endY;
            curX++;
        }

        if (curY < y2) {
            while (curY <= y2) {
                CHECK_LOS_SECTOR(x2, curY);
                curY++;
            }
        } else {
            do {
                CHECK_LOS_SECTOR(x2, curY);
                curY--;
            } while (curY >= y2);
        }
        return 1;
    }

    s32 nextY = (s32)((y1f + (((f32)x1 - 30.0f) * 80.0f - x1f) * slope) * 0.0125f + 25.0f);
    if (nextY >= 50) nextY = 49;
    if (nextY < 0) nextY = 0;

    if (y1 < nextY) {
        while (y1 <= nextY) {
            CHECK_LOS_SECTOR(x1, y1);
            y1++;
        }
    } else {
        do {
            CHECK_LOS_SECTOR(x1, y1);
            y1--;
        } while (y1 >= nextY);
    }

    s32 curY = nextY;
    s32 curX = x1 - 1;
    while (curX > x2) {
        s32 endY = (s32)((y1f + (((f32)curX - 30.0f) * 80.0f - x1f) * slope) * 0.0125f + 25.0f);
        if (endY >= 50) endY = 49;
        if (endY < 0) endY = 0;
        if (curY < endY) {
            while (curY <= endY) {
                CHECK_LOS_SECTOR(curX, curY);
                curY++;
            }
        } else {
            do {
                CHECK_LOS_SECTOR(curX, curY);
                curY--;
            } while (curY >= endY);
        }
        curY = endY;
        curX--;
    }

    if (curY < y2) {
        while (curY <= y2) {
            CHECK_LOS_SECTOR(x2, curY);
            curY++;
        }
    } else {
        do {
            CHECK_LOS_SECTOR(x2, curY);
            curY--;
        } while (curY >= y2);
    }

#undef CHECK_LOS_SECTOR
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_0018fc88);
#endif
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CWorld_ProcessLineOfSight(const CVector* point1, const CVector* point2,
                              CColPoint* colPoint, CEntity** entity,
                              s32 checkBuildings, s32 checkVehicles, s32 checkPeds,
                              s32 checkObjects, s32 checkDummies, s32 ignoreSeeThrough,
                              s32 ignoreSomeObjects, s32 ignoreShootThrough,
                              s32 ignoreCameraObjects) {
    if (ms_nCurrentScanCode < 0xFFFF) {
        ms_nCurrentScanCode++;
    } else {
        CWorld_ClearScanCodes();
        ms_nCurrentScanCode = 1;
    }
    *entity = NULL;
    if (point1->x <= -2400.0f || point1->x >= 1600.0f ||
        point1->y <= -2000.0f || point1->y >= 2000.0f) {
        return 0;
    }
    if (point2->x <= -2400.0f || point2->x >= 1600.0f ||
        point2->y <= -2000.0f || point2->y >= 2000.0f) {
        return 0;
    }

    f32 x1f = point1->x;
    f32 y1f = point1->y;
    f32 x2f = point2->x;
    f32 y2f = point2->y;
    s32 x1 = (s32)(x1f * 0.0125f + 30.0f);
    s32 y1 = (s32)(y1f * 0.0125f + 25.0f);
    s32 x2 = (s32)(x2f * 0.0125f + 30.0f);
    s32 y2 = (s32)(y2f * 0.0125f + 25.0f);
    if (x1 >= 50) x1 = 49;
    if (y1 >= 50) y1 = 49;
    if (y2 >= 50) y2 = 49;
    if (x2 >= 50) x2 = 49;
    if (x1 < 0) x1 = 0;
    if (y1 < 0) y1 = 0;
    if (x2 < 0) x2 = 0;
    if (y2 < 0) y2 = 0;

    f32 minDist = 1.0f;
    CColLine colLine;

#define PROCESS_LOS_SECTOR(sx, sy)                                                           \
    do {                                                                                     \
        CSector* sector = CWorld_GetSector((sx), (sy));                                          \
        FUN_003931d0(&colLine, point1, point2);                                              \
        CWorld_ProcessLineOfSightSector(sector, &colLine, colPoint, &minDist, entity, checkBuildings,            \
                     checkVehicles, checkPeds, checkObjects, checkDummies, ignoreSeeThrough, \
                     ignoreSomeObjects, ignoreShootThrough, ignoreCameraObjects);             \
    } while (0)

    if (x1 == x2) {
        if (y1 == y2) {
            CSector* sector = CWorld_GetSector(x2, y1);
            FUN_003931d0(&colLine, point1, point2);
            return CWorld_ProcessLineOfSightSector(sector, &colLine, colPoint, &minDist, entity, checkBuildings,
                                checkVehicles, checkPeds, checkObjects, checkDummies,
                                ignoreSeeThrough, ignoreSomeObjects, ignoreShootThrough,
                                ignoreCameraObjects);
        }
        if (y1 < y2) {
            while (y1 <= y2) {
                PROCESS_LOS_SECTOR(x1, y1);
                y1++;
            }
        } else {
            do {
                PROCESS_LOS_SECTOR(x1, y1);
                y1--;
            } while (y1 >= y2);
        }
        return minDist < 1.0f;
    }

    if (y1 == y2) {
        if (x1 < x2) {
            while (x1 <= x2) {
                PROCESS_LOS_SECTOR(x1, y1);
                x1++;
            }
        } else {
            do {
                PROCESS_LOS_SECTOR(x1, y1);
                x1--;
            } while (x1 >= x2);
        }
        return minDist < 1.0f;
    }

    f32 slope = (y2f - y1f) / (x2f - x1f);
    if (x1f < x2f) {
        s32 nextY = (s32)((y1f + (((f32)x1 - 29.0f) * 80.0f - x1f) * slope) * 0.0125f + 25.0f);
        if (nextY >= 50) nextY = 49;
        if (nextY < 0) nextY = 0;

        if (y1 < nextY) {
            while (y1 <= nextY) {
                PROCESS_LOS_SECTOR(x1, y1);
                y1++;
            }
        } else {
            do {
                PROCESS_LOS_SECTOR(x1, y1);
                y1--;
            } while (y1 >= nextY);
        }

        s32 curY = nextY;
        s32 curX = x1 + 1;
        while (curX < x2) {
            s32 endY = (s32)((y1f + (((f32)curX - 29.0f) * 80.0f - x1f) * slope) * 0.0125f + 25.0f);
            if (endY >= 50) endY = 49;
            if (endY < 0) endY = 0;
            if (curY < endY) {
                while (curY <= endY) {
                    PROCESS_LOS_SECTOR(curX, curY);
                    curY++;
                }
            } else {
                do {
                    PROCESS_LOS_SECTOR(curX, curY);
                    curY--;
                } while (curY >= endY);
            }
            curY = endY;
            curX++;
        }

        if (curY < y2) {
            while (curY <= y2) {
                PROCESS_LOS_SECTOR(x2, curY);
                curY++;
            }
        } else {
            do {
                PROCESS_LOS_SECTOR(x2, curY);
                curY--;
            } while (curY >= y2);
        }
    } else {
        s32 nextY = (s32)((y1f + (((f32)x1 - 30.0f) * 80.0f - x1f) * slope) * 0.0125f + 25.0f);
        if (nextY >= 50) nextY = 49;
        if (nextY < 0) nextY = 0;

        if (y1 < nextY) {
            while (y1 <= nextY) {
                PROCESS_LOS_SECTOR(x1, y1);
                y1++;
            }
        } else {
            do {
                PROCESS_LOS_SECTOR(x1, y1);
                y1--;
            } while (y1 >= nextY);
        }

        s32 curY = nextY;
        s32 curX = x1 - 1;
        while (curX > x2) {
            s32 endY = (s32)((y1f + (((f32)curX - 30.0f) * 80.0f - x1f) * slope) * 0.0125f + 25.0f);
            if (endY >= 50) endY = 49;
            if (endY < 0) endY = 0;
            if (curY < endY) {
                while (curY <= endY) {
                    PROCESS_LOS_SECTOR(curX, curY);
                    curY++;
                }
            } else {
                do {
                    PROCESS_LOS_SECTOR(curX, curY);
                    curY--;
                } while (curY >= endY);
            }
            curY = endY;
            curX--;
        }

        if (curY < y2) {
            while (curY <= y2) {
                PROCESS_LOS_SECTOR(x2, curY);
                curY++;
            }
        } else {
            do {
                PROCESS_LOS_SECTOR(x2, curY);
                curY--;
            } while (curY >= y2);
        }
    }

#undef PROCESS_LOS_SECTOR
    return minDist < 1.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_001908c0);
#endif
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CWorld_ProcessLineOfSightSector(CSector* sector, CColLine* colLine, CColPoint* colPoint, f32* minDist,
                                    CEntity** entity, s32 buildings, s32 vehicles, s32 peds, s32 objects,
                                    s32 dummies, s32 seeThrough, s32 ignoreSomeObjects,
                                    s32 ignoreShootThrough, s32 ignoreCameraObjects) {
    f32 dist = *minDist;
    u8 savedIncludeDeadPeds = CWorld_bIncludeDeadPeds != 0;
    u8 savedIncludeBikers = CWorld::bIncludeBikers != 0;
    CWorld_bIncludeDeadPeds = 0;
    CWorld::bIncludeBikers = 0;
    if (buildings) {
        CWorld_ProcessLineOfSightSectorList(&sector->m_buildings, colLine, colPoint, &dist, entity, seeThrough, 0, ignoreShootThrough);
        CWorld_ProcessLineOfSightSectorList(&sector->m_buildingsOverlap, colLine, colPoint, &dist, entity, seeThrough, 0, ignoreShootThrough);
        CWorld_ProcessLineOfSightSectorList(&sector->m_unk14, colLine, colPoint, &dist, entity, seeThrough, 0, ignoreShootThrough);
        CWorld_ProcessLineOfSightSectorList(&sector->m_unk18, colLine, colPoint, &dist, entity, seeThrough, 0, ignoreShootThrough);
    }
    if (vehicles) {
        CWorld_ProcessLineOfSightSectorList(&sector->m_vehicles, colLine, colPoint, &dist, entity, seeThrough, 0, ignoreShootThrough);
        CWorld_ProcessLineOfSightSectorList(&sector->m_vehiclesOverlap, colLine, colPoint, &dist, entity, seeThrough, 0, ignoreShootThrough);
    }
    if (peds) {
        if (savedIncludeDeadPeds) CWorld_bIncludeDeadPeds = 1;
        if (savedIncludeBikers) CWorld::bIncludeBikers = 1;
        CWorld_ProcessLineOfSightSectorList(&sector->m_peds, colLine, colPoint, &dist, entity, seeThrough, 0, ignoreShootThrough);
        CWorld_ProcessLineOfSightSectorList(&sector->m_pedsOverlap, colLine, colPoint, &dist, entity, seeThrough, 0, ignoreShootThrough);
        CWorld_bIncludeDeadPeds = 0;
        CWorld::bIncludeBikers = 0;
    }
    if (objects) {
        CWorld_ProcessLineOfSightSectorList(&sector->m_objects, colLine, colPoint, &dist, entity, seeThrough, ignoreSomeObjects, ignoreShootThrough);
        CWorld_ProcessLineOfSightSectorList(&sector->m_objectsOverlap, colLine, colPoint, &dist, entity, seeThrough, ignoreSomeObjects, ignoreShootThrough);
    }
    if (ignoreCameraObjects) {
        CWorld_ProcessLineOfSightSectorList(&sector->m_unk08, colLine, colPoint, &dist, entity, seeThrough, ignoreSomeObjects, ignoreShootThrough);
    }
    if (dummies) {
        CWorld_ProcessLineOfSightSectorList(&sector->m_dummies, colLine, colPoint, &dist, entity, seeThrough, 0, ignoreShootThrough);
        CWorld_ProcessLineOfSightSectorList(&sector->m_dummiesOverlap, colLine, colPoint, &dist, entity, seeThrough, 0, ignoreShootThrough);
    }
    CWorld_bIncludeDeadPeds = savedIncludeDeadPeds;
    CWorld::bIncludeBikers = savedIncludeBikers;
    f32 originalDist = *minDist;
    if (dist < originalDist) {
        *minDist = dist;
    }
    return dist < originalDist;
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_001918e8);
#endif
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CWorld_ProcessLineOfSightSectorList(CPtrListDoubleLink* list, CColLine* colLine, CColPoint* colPoint,
                                        f32* minDist, CEntity** entity, s32 ignoreSeeThrough,
                                        s32 ignoreSomeObjects, s32 ignoreShootThrough) {
    typedef s32 (*TestColModelFn)(CEntity*, CColModel*);
    f32 dist = *minDist;
    CPtrNodeDoubleLink* node = list->m_pNode;
    CColModel tyreColModel;
    CColSphere tyreSpheres[6];
    CColModel_Construct(&tyreColModel);
    bool bPedCheck = false;
    bool bDeadCheck = false;
    bool bExtraCheck = false;
    if (D_004CD2D2 != 0) {
        if (node == NULL) {
            CColModel_Destruct(&tyreColModel, 2);
            return dist < *minDist;
        }
        if (static_cast<CEntity*>(node->pItem)->m_nFlags1_3 == 2) {
            tyreColModel.m_nNumSpheres = 6;
            bExtraCheck = true;
            tyreColModel.m_nLevel = 0;
            tyreColModel.m_nNumBoxes = 0;
            tyreColModel.m_nNumTriangles = 0;
            tyreColModel.m_pSpheres = tyreSpheres;
        }
    }
    if (node != NULL) {
        if (CWorld_bIncludeDeadPeds != 0 && static_cast<CEntity*>(node->pItem)->m_nFlags1_3 == 3) {
            bPedCheck = true;
        }
        if (CWorld::bIncludeBikers != 0) {
            bDeadCheck = (static_cast<CEntity*>(node->pItem)->m_nFlags1_3 == 3);
        }
        while (node != NULL) {
            CEntity* ent = static_cast<CEntity*>(node->pItem);
            node = node->pPrev;
            if ((u16)ent->m_nScanCode != ms_nCurrentScanCode &&
                ent != reinterpret_cast<CEntity*>(CWorld_pIgnoreEntity) &&
                (ent->m_bUsesCollision || bPedCheck || bDeadCheck) &&
                (!ignoreSomeObjects || FUN_00199b00(ent) == 0)) {
                ent->m_nScanCode = ms_nCurrentScanCode;
                f32 tmpDist = dist;
                CColModel* colModel = NULL;
                if (ent->m_nFlags1_3 == 3) {
                    CPed* ped = static_cast<CPed*>(ent);
                    if (ent->m_bUsesCollision || (bPedCheck && ped->m_nPedState == 0x3A)) {
                        colModel = AnimatePedColModelSkinned(CModelInfo::GetModelInfo(ent->m_nModelIndex), ent->m_pRwObject);
                    } else if (bDeadCheck != 0 && IsPedInVehicle(ent) != 0 &&
                               ped->m_pMyVehicle != NULL && IsSpecialVehicleType() != 0) {
                        colModel = AnimatePedColModelSkinned(CModelInfo::GetModelInfo(ent->m_nModelIndex), ent->m_pRwObject);
                    }
                } else {
                    if (ent->m_nFlags1_3 == 7) {
                        CSpecialCarEntity* special = static_cast<CSpecialCarEntity*>(ent);
                        CSpecialCarAttachment* attachment = special->m_pAttachedEntity;
                        if (attachment == NULL || !attachment->IsType(func_00474108)) {
                            attachment = NULL;
                        }
                        if (attachment != NULL) {
                            if (!ent->m_bUsesCollision) {
                                if (bPedCheck) {
                                    CSpecialCarAttachmentData* data =
                                        static_cast<CSpecialCarAttachmentData*>(attachment->m_pData);
                                    if (data == NULL) {
                                        u32 key;
                                        __builtin_memcpy(&key, attachment->m_aKey0A, sizeof(key));
                                        u8 result;
                                        data = static_cast<CSpecialCarAttachmentData*>(ResolveScriptHandleState(attachment, &key, &result));
                                        attachment->m_pData = data;
                                        attachment->m_nUnk04 = result;
                                    }
                                    if (data->m_nState == 0x3A) {
                                        colModel = AnimatePedColModelSkinned(CModelInfo::GetModelInfo(ent->m_nModelIndex), ent->m_pRwObject);
                                    }
                                }
                            } else {
                                colModel = AnimatePedColModelSkinned(CModelInfo::GetModelInfo(ent->m_nModelIndex), ent->m_pRwObject);
                            }
                            goto check_col;
                        }
                    }
                    if (ent->m_bUsesCollision) {
                        colModel = CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex]->GetColModel();
                    }
                }
check_col:
                if (colModel != NULL &&
                    CCollision_ProcessLineOfSight(colLine, ent, colModel, colPoint, &dist, ignoreSeeThrough, ignoreShootThrough)) {
                    *entity = ent;
                }
                if (bExtraCheck &&
                    (*(TestColModelFn*)(*(u32*)ent->m_vtable + 0xAC))(ent, &tyreColModel)) {
                    CColPoint tmpPoint;
                    if (CCollision_ProcessLineOfSight(colLine, ent, &tyreColModel, &tmpPoint, &tmpDist, 0, ignoreShootThrough)) {
                        if (dist <= tmpDist) {
                            f32 dx = colPoint->m_vecPosition.x - ent->m_matrix.pos.x;
                            f32 dy = colPoint->m_vecPosition.y - ent->m_matrix.pos.y;
                            f32 dz = colPoint->m_vecPosition.z - ent->m_matrix.pos.z;
                            f32 dotLine =
                                (colLine->m_vecEnd.x - colLine->m_vecStart.x) * ent->m_matrix.right.x +
                                (colLine->m_vecEnd.y - colLine->m_vecStart.y) * ent->m_matrix.right.y +
                                (colLine->m_vecEnd.z - colLine->m_vecStart.z) * ent->m_matrix.right.z;
                            f32 dotPoint =
                                dx * ent->m_matrix.right.x +
                                dy * ent->m_matrix.right.y +
                                dz * ent->m_matrix.right.z;
                            if ((dotLine >= -0.85f || dotPoint <= 0.0f) &&
                                (dotLine <= 0.85f || dotPoint >= 0.0f)) {
                                continue;
                            }
                        }
                        dist = tmpDist;
                        CColPoint_Assign(colPoint, &tmpPoint);
                        *entity = ent;
                    }
                }
            }
        }
    }
    bool hit = dist < *minDist;
    if (hit) {
        *minDist = dist;
    }
    CColModel_Destruct(&tyreColModel, 2);
    return hit;
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_00191c00);
#endif
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (min/max clamp scheduling diff only)
s32 CWorld_ProcessVerticalLine(f32 z, const CVector* pos, CColPoint* colPoint, CEntity** entity,
                               s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies,
                               s32 seeThrough, CStoredCollPoly* poly, s32 ignore) {
    if (ms_nCurrentScanCode < 0xFFFF) {
        ms_nCurrentScanCode++;
    } else {
        CWorld_ClearScanCodes();
        ms_nCurrentScanCode = 1;
    }
    s32 x = (s32)(pos->x * 0.0125f + 30.0f);
    s32 y = (s32)(pos->y * 0.0125f + 25.0f);
    if (x >= 50) x = 49;
    if (y >= 50) y = 49;
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x >= 50) x = 49;
    if (y >= 50) y = 49;
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    CSector* sector = CWorld_GetSector(x, y);
    CVector pos2;
    pos2.x = pos->x;
    pos2.y = pos->y;
    pos2.z = z;
    CColLine colLine;
    FUN_003931d0(&colLine, pos, &pos2);
    return CWorld_ProcessVerticalLineSector(sector, &colLine, colPoint, entity, buildings, vehicles,
                                            peds, objects, dummies, seeThrough, poly, ignore);
}
#endif
#ifdef NON_MATCHING
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_001921a0);
#endif

INCLUDE_ASM("asm/nonmatchings/world", func_00192358);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling diff only)
s32 CWorld_ProcessVerticalLineSector(CSector* sector, CColLine* colLine, CColPoint* colPoint,
                                     CEntity** entity, s32 buildings, s32 vehicles, s32 peds,
                                     s32 objects, s32 dummies, s32 seeThrough,
                                     CStoredCollPoly* poly, s32 ignore) {
    f32 minDist = 1.0f;
    if (buildings) {
        CWorld_ProcessVerticalLineSectorList(&sector->m_buildings, colLine, colPoint, &minDist, entity, seeThrough, poly, 0);
        CWorld_ProcessVerticalLineSectorList(&sector->m_buildingsOverlap, colLine, colPoint, &minDist, entity, seeThrough, poly, 0);
        CWorld_ProcessVerticalLineSectorList(&sector->m_unk14, colLine, colPoint, &minDist, entity, seeThrough, poly, 0);
        CWorld_ProcessVerticalLineSectorList(&sector->m_unk18, colLine, colPoint, &minDist, entity, seeThrough, poly, 0);
    }
    if (vehicles) {
        CWorld_ProcessVerticalLineSectorList(&sector->m_vehicles, colLine, colPoint, &minDist, entity, seeThrough, poly, 0);
        CWorld_ProcessVerticalLineSectorList(&sector->m_vehiclesOverlap, colLine, colPoint, &minDist, entity, seeThrough, poly, 0);
    }
    if (peds) {
        CWorld_ProcessVerticalLineSectorList(&sector->m_peds, colLine, colPoint, &minDist, entity, seeThrough, poly, 0);
        CWorld_ProcessVerticalLineSectorList(&sector->m_pedsOverlap, colLine, colPoint, &minDist, entity, seeThrough, poly, 0);
    }
    if (objects) {
        CWorld_ProcessVerticalLineSectorList(&sector->m_objects, colLine, colPoint, &minDist, entity, seeThrough, poly, ignore);
        CWorld_ProcessVerticalLineSectorList(&sector->m_objectsOverlap, colLine, colPoint, &minDist, entity, seeThrough, poly, ignore);
    }
    if (dummies) {
        CWorld_ProcessVerticalLineSectorList(&sector->m_dummies, colLine, colPoint, &minDist, entity, seeThrough, poly, 0);
        CWorld_ProcessVerticalLineSectorList(&sector->m_dummiesOverlap, colLine, colPoint, &minDist, entity, seeThrough, poly, 0);
    }
    return minDist < 1.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_00192360);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling diff only)
s32 CWorld_ProcessVerticalLineSectorList(CPtrListDoubleLink* list, CColLine* colLine, CColPoint* colPoint,
                                         f32* minDist, CEntity** entity, s32 seeThrough,
                                         CStoredCollPoly* poly, s32 ignore) {
    f32 dist = *minDist;
    CPtrNodeDoubleLink* node = list->m_pNode;
    while (node != NULL) {
        CEntity* ent = static_cast<CEntity*>(node->pItem);
        node = node->pPrev;
        if (ent != NULL) {
            if (ent->m_nFlags1_3 != 4 ||
                !static_cast<CObject*>(ent)->m_bCollisionStreetLight ||
                !ignore ||
                ent->m_matrix.at.z >= 0.66f) {
                if ((u16)ent->m_nScanCode != ms_nCurrentScanCode && ent->m_bUsesCollision) {
                    ent->m_nScanCode = ms_nCurrentScanCode;
                    CColModel* colModel = CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex]->GetColModel();
                    if (CCollision_ProcessVerticalLine(colLine, ent, colModel, colPoint, &dist, 0, seeThrough, poly)) {
                        *entity = ent;
                    }
                }
            }
        }
    }
    if (dist < *minDist) {
        *minDist = dist;
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_001925c8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (min/max clamp scheduling diff only)
void CWorld_TriggerExplosion(f32 radius, f32 power, const CVector* pos, CEntity* creator,
                             s32 bProcessRemote, s32 unk, s32 soundType) {
    s32 minY = (s32)((pos->y - radius) * 0.0125f + 25.0f);
    s32 maxY = (s32)((pos->y + radius) * 0.0125f + 25.0f);
    s32 minX = (s32)((pos->x - radius) * 0.0125f + 30.0f);
    s32 maxX = (s32)((pos->x + radius) * 0.0125f + 30.0f);
    if (minY >= 50) minY = 49;
    if (maxY >= 50) maxY = 49;
    if (minX >= 50) minX = 49;
    if (maxY < 0) maxY = 0;
    if (minY < 0) minY = 0;
    if (maxX >= 50) maxX = 49;
    if (minX < 0) minX = 0;
    if (maxX < 0) maxX = 0;
    if (minY < 0) minY = 0;
    if (maxY > 49) maxY = 49;
    if (minX < 1) minX = 0;
    if (maxX > 49) maxX = 49;
    for (s32 y = minY; y <= maxY; y++) {
        for (s32 x = minX; x <= maxX; x++) {
            CSector* sector = CWorld_GetSector(x, y);
            CWorld_TriggerExplosionSectorList(radius, power, &sector->m_vehicles, pos, creator, bProcessRemote, unk, soundType);
            CWorld_TriggerExplosionSectorList(radius, power, &sector->m_peds, pos, creator, bProcessRemote, unk, soundType);
            CWorld_TriggerExplosionSectorList(radius, power, &sector->m_objects, pos, creator, bProcessRemote, unk, soundType);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_00192760);
#endif
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWorld_TriggerExplosionSectorList(f32 radius, f32 force, CPtrListDoubleLink* list, const CVector* pos, CEntity* reason, s32 bProcessRemote, s32 bDoubleDamage, u32 crimeType) {
    typedef s32 (*IsBikeFn)(CEntity*);
    const CWorldModelIndices* modelIds = reinterpret_cast<const CWorldModelIndices*>(gpModelIndices);
    CPtrNodeDoubleLink* node = list->m_pNode;
    while (node != NULL) {
        CEntity* ent = static_cast<CEntity*>(node->pItem);
        node = node->pPrev;
        f32 ez = ent->m_matrix.pos.z;
        f32 dx = ent->m_matrix.pos.x - pos->x;
        f32 dy = ent->m_matrix.pos.y - pos->y;
        f32 dz = ez - pos->z;
        f32 distSq = dx * dx + dy * dy + dz * dz;
        f32 dist;
        __asm__("sqrt.s %0, %1" : "=f"(dist) : "f"(distSq));
        if (dist < radius) {
            CWeapon_BlowUpExplosiveThings(ent);
            if (!ent->m_bFlag50) {
                if (ent->m_nFlags1_3 == 3 && IsPedInVehicle(ent) != 0) {
                    continue;
                }
                if (ent->m_bFlag11 || ent->m_bFlag43) {
                    if (ent->m_nFlags1_3 == 4) {
                        CObject* obj = static_cast<CObject*>(ent);
                        if ((obj->m_fUprootLimit > 0.0f && force > obj->m_fUprootLimit) ||
                            ent->m_nModelIndex == modelIds->m_nFence1 ||
                            ent->m_nModelIndex == modelIds->m_nFence2) {
                            CBaseModelInfo* mi = CModelInfo::GetModelInfo(ent->m_nModelIndex);
                            if ((mi->m_type == MITYPE_SIMPLE || mi->m_type == MITYPE_TIME) &&
                                static_cast<CSimpleModelInfo*>(mi)->IsGlass()) {
                                CVectorPad p = *reinterpret_cast<const CVectorPad*>(pos);
                                CGlass_WindowRespondsToExplosion(ent, &p);
                            } else {
                                ent->m_bFlag11 = 0;
                                CPhysical_AddToMovingList(ent);
                                if (ent->m_nModelIndex == modelIds->m_nFireHydrant) {
                                    if (!obj->m_bCollisionDamaged) {
                                        CVectorPad p = ent->m_matrix.pos;
                                        p.z -= 0.5f;
                                        CParticleObject_AddObject(5, &p, 1);
                                        CParticleObject_AddObject(6, &p, 1);
                                        obj->m_bCollisionDamaged = 1;
                                    }
                                } else if (ent->m_nFlags1_3 == 4 &&
                                           reinterpret_cast<IsBikeFn*>(ent->m_vtable)[0x14 / 4](ent) == 0) {
                                    u16 modelIndex = static_cast<u16>(ent->m_nModelIndex);
                                    if (modelIndex != modelIds->m_nExplodingBarrel &&
                                        modelIndex != modelIds->m_nPetrolPump1 &&
                                        modelIndex != modelIds->m_nPetrolPump2) {
                                        obj->m_bCollisionDamaged = 1;
                                    }
                                }
                            }
                        }
                        if (ent->m_bFlag11 || ent->m_bFlag43) {
                            f32 falloff = ((radius - dist) * 2.0f) / radius;
                            if (falloff > 1.0f) falloff = 1.0f;
                            ObjectDamage(falloff * 3000.0f, ent, 0);
                        }
                    } else {
                        ent->m_bFlag11 = 0;
                        CPhysical_AddToMovingList(ent);
                    }
                    if (ent->m_bFlag11 || ent->m_bFlag43) {
                        continue;
                    }
                }
                f32 falloff = ((radius - dist) * 2.0f) / radius;
                if (falloff > 1.0f) falloff = 1.0f;
                f32 clampedDist = (dist > 0.01f) ? dist : 0.01f;
                CPhysical* phys = static_cast<CPhysical*>(ent);
                f32 scale = (force * phys->m_fMass * falloff * 0.0007142857f) / clampedDist;
                f32 fx = scale * dx;
                f32 fy = scale * dy;
                f32 fz = scale * dz;
                if (fz < 0.0f) fz = 0.0f;
                if (ent == FindPlayerPed() && fz > 1.0f) fz = 1.0f;
                CPhysical_ApplyMoveForce(fx, fy, fz, ent);
                if (!ent->m_bUsesCollision) {
                    f32 dzOff = pos->z - ez;
                    f32 colRad = CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex]->GetColModel()->m_boundSphere.m_fRadius;
                    if (dzOff < -colRad) dzOff = -colRad;
                    if (dzOff > colRad) dzOff = colRad;
                    CPhysical_ApplyTurnForce(fx, fy, fz, 0, 0, dzOff, ent);
                }
                if (ent->m_nFlags1_3 == 2) {
                    CVehicle* veh = static_cast<CVehicle*>(ent);
                    if (ent->m_nEntityStatus == STATUS_SIMPLE) {
                        ent->m_nEntityStatus = STATUS_PHYSICS;
                        CCarCtrl_SwitchVehicleToRealPhysics(ent);
                    }
                    s32 mult = bDoubleDamage ? 2 : 1;
                    f32 dummy[3] = {0.0f, 0.0f, 0.0f};
                    CVehicle_InflictDamage(falloff * static_cast<f32>(mult) * 1100.0f, ent, reason, crimeType, dummy);
                    if (bProcessRemote) {
                        u16 bombTimer = static_cast<u16>(veh->m_nBombTimer);
                        if (bombTimer != 0) {
                            veh->m_nBombTimer = static_cast<s16>(bombTimer / 10);
                        }
                    }
                } else if (ent->m_nFlags1_3 == 3) {
                    CPed* ped = static_cast<CPed*>(ent);
                    if (ent != FindPlayerPed() || TheCamera_m_PlayerWeaponMode_Mode != 0x2D || ped->m_nPedState != 0xC) {
                        f32 dir[2];
                        dir[0] = -fx;
                        dir[1] = -fy;
                        u32 localDir = CPed_GetLocalDirectionOffset(ent, dir);
                        CEntity* attached = ped->m_attachedTo;
                        if (attached == NULL || (attached->m_nFlags1_3 == 2 && attached->m_nEntityStatus != STATUS_WRECKED)) {
                            if (attached == NULL) {
                                ped->bIsStanding = 0;
                                CPhysical_ApplyMoveForce(0.0f, 0.0f, 2.0f, ent);
                            }
                            s32 mult = bDoubleDamage ? 2 : 1;
                            CPed_InflictDamage(falloff * static_cast<f32>(mult) * 250.0f, ent, reason, crimeType, 0, localDir & 0xFF, 0);
                        } else {
                            CPed_InflictDamage(1000.0f, ent, reason, crimeType, 0, localDir & 0xFF, 0);
                        }
                        if (ped->m_nPedState != CPed::PED_DIE) {
                            CPed_SetFall(ent, 2000, localDir + 0x1C, 0);
                        }
                        if (reason != NULL && reason->m_nFlags1_3 == 3) {
                            if (ped->m_nPedType == PEDTYPE_COP) {
                                CEventList_RegisterEvent(0xC, 1, ent, reason, 10000);
                            } else {
                                CEventList_RegisterEvent(0xB, 1, ent, reason, 10000);
                            }
                            NotifyTargetPedJacked(ent, reason);
                        }
                    }
                } else if (ent->m_nFlags1_3 == 4) {
                    ObjectDamage(falloff * 300.0f, ent, 0);
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_001929a8);
#endif
INCLUDE_ASM("asm/nonmatchings/world", func_00193240);
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWorld_SetPedIgnoreEntity(CEntity* entity) {
    if (!entity->IsPed()) {
        return;
    }
    CPed* ped = static_cast<CPed*>(entity);
    CPedHostInfo* hostInfo = ped->GetPedHostInfo();
    CEntity* parentEntity = hostInfo->m_pTarget;
    if (parentEntity == NULL || !parentEntity->IsPed()) {
        return;
    }

    CPed* parentPed = static_cast<CPed*>(parentEntity);
    CPedHostInfo* parentHostInfo = parentPed->GetPedHostInfo();
    CPedHostInfo* pedHostInfo = ped->GetPedHostInfo();
    s32 pedGroupId = pedHostInfo->GetAnimGroupId();
    u8* pedGroupTable = *(u8**)(gModelInfo + 8);
    s32 parentGroupId = parentHostInfo->GetAnimGroupId();
    u8* parentGroupTable = *(u8**)(gModelInfo + 8);
    u32 parentFlags = parentHostInfo->m_nFlags;
    if (((parentFlags >> 10) & 1) || ((parentFlags >> 9) & 1) ||
        FUN_00125f78(parentHostInfo) != 0 || ((parentFlags >> 12) & 1) ||
        ((reinterpret_cast<CPedAnimGroupInfo*>(pedGroupTable)[pedGroupId].m_nFlags >> 42) & 1) ||
        ((reinterpret_cast<CPedAnimGroupInfo*>(parentGroupTable)[parentGroupId].m_nFlags >> 42) & 1)) {
        D_004CD2D8 = parentPed;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_00193248);
#endif
static inline void SyncEntityMatrix(CEntity* ent) {
    if (ent->m_pMatrix != NULL) {
        ent->m_pMatrix->right.x = ent->m_matrix.right.x;
        ent->m_pMatrix->right.y = ent->m_matrix.right.y;
        ent->m_pMatrix->right.z = ent->m_matrix.right.z;
        ent->m_pMatrix->up.x = ent->m_matrix.up.x;
        ent->m_pMatrix->up.y = ent->m_matrix.up.y;
        ent->m_pMatrix->up.z = ent->m_matrix.up.z;
        ent->m_pMatrix->at.x = ent->m_matrix.at.x;
        ent->m_pMatrix->at.y = ent->m_matrix.at.y;
        ent->m_pMatrix->at.z = ent->m_matrix.at.z;
        ent->m_pMatrix->pos.x = ent->m_matrix.pos.x;
        ent->m_pMatrix->pos.y = ent->m_matrix.pos.y;
        ent->m_pMatrix->pos.z = ent->m_matrix.pos.z;
    }
    UpdateRwFrame(ent);
}

static inline void EntityUpdateAnim(CEntity* ent) {
    typedef void (*Fn)(CEntity*);
    reinterpret_cast<Fn*>(ent->m_vtable)[0x48 / 4](ent);
}

static inline bool EntityUpdatesInCutscene(CEntity* ent) {
    typedef s32 (*Fn)(CEntity*);
    return reinterpret_cast<Fn*>(ent->m_vtable)[0x18 / 4](ent) != 0;
}

static inline void EntityProcessControl(CEntity* ent) {
    typedef void (*Fn)(CEntity*);
    reinterpret_cast<Fn*>(ent->m_vtable)[0x30 / 4](ent);
}

static inline void EntityProcessCollision(CEntity* ent) {
    typedef void (*Fn)(CEntity*);
    reinterpret_cast<Fn*>(ent->m_vtable)[0x34 / 4](ent);
}

static inline void EntityProcessShift(CEntity* ent) {
    typedef void (*Fn)(CEntity*);
    reinterpret_cast<Fn*>(ent->m_vtable)[0x38 / 4](ent);
}

static inline void* EntityGetRwFrame(CEntity* ent) {
    typedef void* (*Fn)(CEntity*);
    return reinterpret_cast<Fn*>(ent->m_vtable)[0x58 / 4](ent);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWorld_Process(void) {
    if ((m_FrameCounter & 0x3F) == 0) {
        WaterLevel_PruneEntityReferences();
    }

    if (D_004CD2D4 == 0) {
        CPtrNodeDoubleLink* node = CWorld::ms_listMovingEntityPtrs;
        while (node != NULL) {
            CEntity* ent = static_cast<CEntity*>(node->pItem);
            node = node->pPrev;
            if (!ent->m_bFlag32) {
                EntityUpdateAnim(ent);
            }
        }

        CWorld_UpdateNearbyVehicles();
        FUN_0011c958(FUN_0011b680());

        node = CWorld::ms_listMovingEntityPtrs;
        while (node != NULL) {
            CEntity* ent = static_cast<CEntity*>(node->pItem);
            node = node->pPrev;
            if (!ent->m_bFlag32) {
                if (gGameState == NULL) {
                    CGameState_Alloc();
                }
                CCutsceneMgr* cutsceneMgr = reinterpret_cast<CCutsceneMgr*>(gGameState);
                bool doControl = true;
                if (cutsceneMgr->m_bCutsceneProcessing != 0 && !EntityUpdatesInCutscene(ent)) {
                    doControl = false;
                    if (ent->IsVehicle()) {
                        reinterpret_cast<CVehicle*>(ent)->m_nFlags268 |= 0x4000000ULL;
                    }
                }
                if (doControl) {
                    void* frame = EntityGetRwFrame(ent);
                    if (frame != NULL) {
                        FUN_002ac0d8(frame);
                    }
                    EntityProcessControl(ent);
                    if (frame != NULL) {
                        FUN_002ac080(frame);
                    }
                }
                if (ent->GetIsStatic()) {
                    static_cast<CPhysical*>(ent)->RemoveFromMovingList();
                }
            } else {
                CWorld_RemoveEntityInsteadOfProcessingIt(ent);
            }
        }

        bForceProcessControl = 1;
        node = CWorld::ms_listMovingEntityPtrs;
        while (node != NULL) {
            CEntity* ent = static_cast<CEntity*>(node->pItem);
            node = node->pPrev;
            if (ent->m_bFlag49) {
                if (!ent->m_bFlag32) {
                    void* frame = EntityGetRwFrame(ent);
                    if (frame != NULL) {
                        FUN_002ac0d8(frame);
                    }
                    EntityProcessControl(ent);
                    if (frame != NULL) {
                        FUN_002ac080(frame);
                    }
                    if (ent->GetIsStatic()) {
                        static_cast<CPhysical*>(ent)->RemoveFromMovingList();
                    }
                } else {
                    CWorld_RemoveEntityInsteadOfProcessingIt(ent);
                }
            }
        }
        bForceProcessControl = 0;

        D_004CD2D1 = 0;
        node = CWorld::ms_listMovingEntityPtrs;
        while (node != NULL) {
            CEntity* ent = static_cast<CEntity*>(node->pItem);
            node = node->pPrev;
            if (!ent->m_bFlag47) {
                void* frame = EntityGetRwFrame(ent);
                if (frame != NULL) {
                    FUN_002ac0d8(frame);
                }
                CWorld_SetPedIgnoreEntity(ent);
                EntityProcessCollision(ent);
                D_004CD2D8 = NULL;
                if (frame != NULL) {
                    FUN_002ac080(frame);
                }
                SyncEntityMatrix(ent);
            }
        }
        D_004CD2D1 = 1;

        for (s32 pass = 0; pass < 4; pass++) {
            node = CWorld::ms_listMovingEntityPtrs;
            while (node != NULL) {
                CEntity* ent = static_cast<CEntity*>(node->pItem);
                node = node->pPrev;
                if (!ent->m_bFlag47) {
                    void* frame = EntityGetRwFrame(ent);
                    if (frame != NULL) {
                        FUN_002ac0d8(frame);
                    }
                    CWorld_SetPedIgnoreEntity(ent);
                    EntityProcessCollision(ent);
                    D_004CD2D8 = NULL;
                    if (frame != NULL) {
                        FUN_002ac080(frame);
                    }
                    SyncEntityMatrix(ent);
                }
            }
        }

        D_004CD2D5 = 0;
        if (CWorld::ms_listMovingEntityPtrs != NULL) {
            node = CWorld::ms_listMovingEntityPtrs;
            while (node != NULL) {
                CEntity* ent = static_cast<CEntity*>(node->pItem);
                node = node->pPrev;
                if (!ent->m_bFlag47) {
                    ent->m_bFlag14 = 1;
                    void* frame = EntityGetRwFrame(ent);
                    if (frame != NULL) {
                        FUN_002ac0d8(frame);
                    }
                    EntityProcessCollision(ent);
                    if (frame != NULL) {
                        FUN_002ac080(frame);
                    }
                    SyncEntityMatrix(ent);
                    if (!ent->m_bFlag47) {
                        ent->m_bFlag14 = 1;
                    }
                }
            }

            D_004CD2D5 = 0;
            if (CWorld::ms_listMovingEntityPtrs != NULL) {
                node = CWorld::ms_listMovingEntityPtrs;
                while (node != NULL) {
                    CEntity* ent = static_cast<CEntity*>(node->pItem);
                    node = node->pPrev;
                    if (!ent->m_bFlag47) {
                        EntityProcessShift(ent);
                        SyncEntityMatrix(ent);
                        if (!ent->m_bFlag47) {
                            ent->m_bFlag14 = 1;
                        }
                    }
                }
            }
        }
        D_004CD2D5 = 1;

        if (CWorld::ms_listMovingEntityPtrs != NULL) {
            node = CWorld::ms_listMovingEntityPtrs;
            while (node != NULL) {
                CEntity* ent = static_cast<CEntity*>(node->pItem);
                node = node->pPrev;
                if (!ent->m_bFlag47) {
                    EntityProcessShift(ent);
                    SyncEntityMatrix(ent);
                    if (!ent->m_bFlag47) {
                        ent->m_bFlag14 = 1;
                        if (ent->m_nEntityStatus == 0) {
                            f32 damping = PowF(D_00486474, ms_fTimeStep);
                            CPhysical* phys = static_cast<CPhysical*>(ent);
                            CVectorPad speed;
                            speed.x = damping * phys->m_vecFrictionMoveSpeed.x;
                            speed.y = damping * phys->m_vecFrictionMoveSpeed.y;
                            speed.z = damping * phys->m_vecFrictionMoveSpeed.z;
                            phys->SetFrictionMoveSpeed(speed);
                            phys->ApplyMoveSpeed();
                            phys->ApplyTurnSpeed();
                        }
                    }
                }
            }
        }

        node = CWorld::ms_listMovingEntityPtrs;
        while (node != NULL) {
            CEntity* ent = static_cast<CEntity*>(node->pItem);
            node = node->pPrev;
            if (ent->IsPed()) {
                CPed* ped = static_cast<CPed*>(ent);
                s32 pedState = ped->m_nPedState;
                bool deadOrIncapacitated = IsPedInVehicle(ent) != 0;
                bool syncPed = false;
                if ((deadOrIncapacitated && pedState != 0x35) || pedState == 0x3D || pedState == 0x3B) {
                    if (ped->m_pMyVehicle == NULL) {
                        SetInVehicle(ent, 0);
                        QuitEnteringCar(ent);
                        continue;
                    }
                    switch (pedState) {
                    case 0x39:
                    case 0x3A:
                        break;
                    case 0x3B:
                    case 0x3D:
                        FUN_00301dd8(ent);
                        break;
                    case 0x3C:
                        FUN_00301500(ent);
                        break;
                    case 0x3F:
                        FUN_003033d0(ent);
                        break;
                    case 0x41:
                        if (ped->m_nLastPedState == 0x3C) {
                            FUN_00301500(ent);
                        } else {
                            SetPedPositionInCar(ent);
                        }
                        break;
                    default:
                        SetPedPositionInCar(ent);
                        break;
                    }
                    syncPed = true;
                } else if (ped->m_attachedTo != NULL) {
                    PositionAttachedPed(ent);
                    syncPed = true;
                }
                if (syncPed) {
                    SyncEntityMatrix(ent);
                }
            } else if (ent->IsObject() && static_cast<CObject*>(ent)->m_pAttachedTo != NULL) {
                UpdateAttach(ent);
                SyncEntityMatrix(ent);
            }
        }

        FUN_003aebf8();
        if (gpEmpireHudList == 0) {
            CEmpireHud_Alloc();
        }
        EmpireHudList_Update(gpEmpireHudList);
        CPlayerInfo* players = reinterpret_cast<CPlayerInfo*>(gPlayers);
        if (players[PlayerInFocus].m_pPed != NULL) {
            FUN_002473c0();
        }
        FUN_002fcc58();
        if ((m_FrameCounter & 7) == 1) {
            CWorld_RemoveFallenPeds();
        } else if ((m_FrameCounter & 7) == 5) {
            CWorld_RemoveFallenCars();
        }
    } else {
        for (s32 i = 0; i < 0x32; i++) {
            if (gGameState == NULL) {
                CGameState_Alloc();
            }
            CEntity* ent = reinterpret_cast<CCutsceneMgr*>(gGameState)->GetCutsceneObject(i);
            if (ent != NULL && static_cast<CPhysical*>(ent)->m_pEntryInfoList != NULL) {
                EntityUpdateAnim(ent);
                void* frame = EntityGetRwFrame(ent);
                if (frame != NULL) {
                    FUN_002ac0d8(frame);
                }
                EntityProcessControl(ent);
                EntityProcessCollision(ent);
                if (frame != NULL) {
                    FUN_002ac080(frame);
                }
                SyncEntityMatrix(ent);
            }
        }
        FUN_002fcc60();
        FUN_002fcc58();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_001933c0);
#endif
#ifdef NON_MATCHING
CEntity* CWorld_GetNearbyVehicle(s32 idx) {
    if (idx >= D_00486470) {
        return NULL;
    }
    return D_004E5AB0[idx];
}
#else
CEntity* FUN_00194180(s32 idx) {
    if (idx >= D_00486470) {
        return NULL;
    }
    return D_004E5AB0[idx];
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWorld_UpdateNearbyVehicles(void) {
    s32 dists[20];
    CPtrNodeDoubleLink* node = CWorld::ms_listMovingEntityPtrs;
    ms_nNumNearbyVehicles = 0;
    CEntity* player = FindPlayerPed();
    while (node != NULL) {
        CEntity* ent = static_cast<CEntity*>(node->pItem);
        if (ent->m_nFlags1_3 == 2) {
            CVehicle* veh = static_cast<CVehicle*>(ent);
            bool ok = (veh->m_bSirenOrAlarm != 0);
            if (!ok) {
                s16 alarmState = static_cast<s16>(veh->m_nAlarmState);
                if (alarmState != 0 && alarmState != -1 && ent->m_nEntityStatus != STATUS_WRECKED) {
                    ok = true;
                }
            }
            if (ok && FindPlayerVehicle() != ent) {
                ms_apNearbyVehicles[ms_nNumNearbyVehicles] = ent;
                f32 dx = player->m_matrix.pos.x - ent->m_matrix.pos.x;
                f32 dy = player->m_matrix.pos.y - ent->m_matrix.pos.y;
                f32 d = dx * dx + dy * dy;
                f32 s;
                __asm__("sqrt.s %0, %1" : "=f"(s) : "f"(d));
                dists[ms_nNumNearbyVehicles] = static_cast<s32>(s);
                ms_nNumNearbyVehicles++;
                if (ms_nNumNearbyVehicles >= 20) {
                    break;
                }
            }
        }
        node = node->pPrev;
    }

    bool swapped;
    do {
        swapped = false;
        for (s32 i = 0; i < ms_nNumNearbyVehicles - 1; i++) {
            if (dists[i + 1] < dists[i]) {
                s32 tmpD = dists[i];
                dists[i] = dists[i + 1];
                dists[i + 1] = tmpD;
                CEntity* tmpE = ms_apNearbyVehicles[i];
                ms_apNearbyVehicles[i] = ms_apNearbyVehicles[i + 1];
                ms_apNearbyVehicles[i + 1] = tmpE;
                swapped = true;
            }
        }
    } while (swapped);
}

#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_001941b0);
#endif

#ifdef NON_MATCHING
void CWorld_ClearScanCodes(void) {
    CSector* sectors = reinterpret_cast<CSector*>(gWorldSectors);
    for (s32 i = 0; i < 0x9C4; i++) {
        CSector* sector = &sectors[i];
        CPtrNodeDoubleLink* node = sector->m_buildings.m_pNode;
        while (node != NULL) {
            static_cast<CEntity*>(node->pItem)->m_nScanCode = 0;
            node = node->pPrev;
        }
        node = sector->m_vehicles.m_pNode;
        while (node != NULL) {
            static_cast<CEntity*>(node->pItem)->m_nScanCode = 0;
            node = node->pPrev;
        }
        node = sector->m_peds.m_pNode;
        while (node != NULL) {
            static_cast<CEntity*>(node->pItem)->m_nScanCode = 0;
            node = node->pPrev;
        }
        node = sector->m_objects.m_pNode;
        while (node != NULL) {
            static_cast<CEntity*>(node->pItem)->m_nScanCode = 0;
            node = node->pPrev;
        }
        node = sector->m_dummies.m_pNode;
        while (node != NULL) {
            static_cast<CEntity*>(node->pItem)->m_nScanCode = 0;
            node = node->pPrev;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_001943b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CWorld_GetIsLineOfSightSectorClear(CSector* sector, CColLine* colLine,
                                       s32 checkBuildings, s32 checkVehicles, s32 checkPeds,
                                       s32 checkObjects, s32 checkDummies, s32 ignoreSeeThrough,
                                       s32 ignoreSomeObjects, s32 ignoreCameraObjects) {
    if (checkBuildings) {
        if (!CWorld_GetIsLineOfSightSectorListClear(&sector->m_buildings, colLine, ignoreSeeThrough, 0, 0)) return 0;
        if (!CWorld_GetIsLineOfSightSectorListClear(&sector->m_buildingsOverlap, colLine, ignoreSeeThrough, 0, 0)) return 0;
        if (!CWorld_GetIsLineOfSightSectorListClear(&sector->m_unk14, colLine, ignoreSeeThrough, 0, 0)) return 0;
        if (!CWorld_GetIsLineOfSightSectorListClear(&sector->m_unk18, colLine, ignoreSeeThrough, 0, 0)) return 0;
    }
    if (checkVehicles) {
        if (!CWorld_GetIsLineOfSightSectorListClear(&sector->m_vehicles, colLine, ignoreSeeThrough, 0, 0)) return 0;
        if (!CWorld_GetIsLineOfSightSectorListClear(&sector->m_vehiclesOverlap, colLine, ignoreSeeThrough, 0, 0)) return 0;
    }
    if (checkPeds) {
        if (!CWorld_GetIsLineOfSightSectorListClear(&sector->m_peds, colLine, ignoreSeeThrough, 0, 0)) return 0;
        if (!CWorld_GetIsLineOfSightSectorListClear(&sector->m_pedsOverlap, colLine, ignoreSeeThrough, 0, 0)) return 0;
    }
    if (checkObjects) {
        if (!CWorld_GetIsLineOfSightSectorListClear(&sector->m_objects, colLine, ignoreSeeThrough,
                                                    ignoreSomeObjects, ignoreCameraObjects)) return 0;
        if (!CWorld_GetIsLineOfSightSectorListClear(&sector->m_objectsOverlap, colLine, ignoreSeeThrough,
                                                    ignoreSomeObjects, ignoreCameraObjects)) return 0;
    }
    if (checkDummies) {
        if (!CWorld_GetIsLineOfSightSectorListClear(&sector->m_dummies, colLine, ignoreSeeThrough, 0, 0)) return 0;
        if (!CWorld_GetIsLineOfSightSectorListClear(&sector->m_dummiesOverlap, colLine, ignoreSeeThrough, 0, 0)) return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_001944b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CWorld_GetIsLineOfSightSectorListClear(CPtrListDoubleLink* list, CColLine* colLine,
                                           s32 ignoreSeeThrough, s32 ignoreSomeObjects,
                                           s32 ignoreCameraObjects) {
    CPtrNodeDoubleLink* node = list->m_pNode;
    while (node != NULL) {
        CEntity* ent = static_cast<CEntity*>(node->pItem);
        node = node->pPrev;
        if (ent != NULL) {
            if (ent->m_nFlags1_3 != 4 ||
                !static_cast<CObject*>(ent)->m_bCollisionStreetLight ||
                !ignoreCameraObjects ||
                ent->m_matrix.at.z >= 0.66f) {
                bool canCheck = true;
                if (CWorld_bIncludeDeadPeds == 0 && ent->m_nFlags1_3 == 3 &&
                    static_cast<CPed*>(ent)->m_nPedState == 0x3A) {
                    canCheck = false;
                }
                if (canCheck && (u16)ent->m_nScanCode != ms_nCurrentScanCode && ent->m_bUsesCollision) {
                    ent->m_nScanCode = (s16)ms_nCurrentScanCode;
                    if (ent != reinterpret_cast<CEntity*>(CWorld_pIgnoreEntity)) {
                        if ((!ignoreSomeObjects || FUN_00199b00(ent) == 0) &&
                            CCollision_TestLineOfSight(colLine, &ent->m_matrix,
                                         CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex]->GetColModel(),
                                         ignoreSeeThrough, 0)) {
                            return 0;
                        }
                    }
                }
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_001946b8);
#endif
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (min/max clamp scheduling diff only)
void CWorld_FindObjectsInRange(f32 radius, const CVector* pos, s32 b2D, s16* outCount, s16 maxCount, CEntity** outEntities, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 repeat) {
    s32 minX = (s32)((pos->x - radius) * 0.0125f + 30.0f);
    s32 maxX = (s32)((pos->x + radius) * 0.0125f + 30.0f);
    s32 minY = (s32)((pos->y - radius) * 0.0125f + 25.0f);
    s32 maxY = (s32)((pos->y + radius) * 0.0125f + 25.0f);
    if (minX >= 50) minX = 49;
    if (maxX >= 50) maxX = 49;
    if (minX < 0) minX = 0;
    if (minY >= 50) minY = 49;
    if (maxY >= 50) maxY = 49;
    if (maxX < 0) maxX = 0;
    if (minX < 1) minX = 0;
    if (minY < 0) minY = 0;
    if (maxX > 49) maxX = 49;
    if (maxY < 0) maxY = 0;
    if (minY < 1) minY = 0;
    if (maxY > 49) maxY = 49;
    if (ms_nCurrentScanCode < 0xFFFF) {
        ms_nCurrentScanCode++;
    } else {
        CWorld_ClearScanCodes();
        ms_nCurrentScanCode = 1;
    }
    *outCount = 0;
    for (s32 y = minY; y <= maxY; y++) {
        for (s32 x = minX; x <= maxX; x++) {
            CSector* sector = CWorld_GetSector(x, y);
            if (buildings) {
                CWorld_FindObjectsInRangeSectorList(radius, &sector->m_buildings, pos, b2D, outCount, maxCount, outEntities);
                CWorld_FindObjectsInRangeSectorList(radius, &sector->m_buildingsOverlap, pos, b2D, outCount, maxCount, outEntities);
            }
            if (vehicles) {
                CWorld_FindObjectsInRangeSectorList(radius, &sector->m_vehicles, pos, b2D, outCount, maxCount, outEntities);
                CWorld_FindObjectsInRangeSectorList(radius, &sector->m_vehiclesOverlap, pos, b2D, outCount, maxCount, outEntities);
            }
            if (peds) {
                CWorld_FindObjectsInRangeSectorList(radius, &sector->m_peds, pos, b2D, outCount, maxCount, outEntities);
                CWorld_FindObjectsInRangeSectorList(radius, &sector->m_pedsOverlap, pos, b2D, outCount, maxCount, outEntities);
            }
            if (objects) {
                CWorld_FindObjectsInRangeSectorList(radius, &sector->m_objects, pos, b2D, outCount, maxCount, outEntities);
                CWorld_FindObjectsInRangeSectorList(radius, &sector->m_objectsOverlap, pos, b2D, outCount, maxCount, outEntities);
            }
            if (dummies) {
                CWorld_FindObjectsInRangeSectorList(radius, &sector->m_dummies, pos, b2D, outCount, maxCount, outEntities);
                CWorld_FindObjectsInRangeSectorList(radius, &sector->m_dummiesOverlap, pos, b2D, outCount, maxCount, outEntities);
            }
            if (repeat) {
                CWorld_FindAttachedEntitiesInRangeSectorList(radius, &sector->m_unk08, pos, b2D, outCount, maxCount, outEntities, vehicles, peds, objects);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_00194858);
#endif

#ifdef NON_MATCHING
void CWorld_FindObjectsInRangeSectorList(f32 radius, CPtrListDoubleLink* list, const CVector* pos, s32 b2D, s16* outCount, s16 maxCount, CEntity** outEntities) {
    CPtrNodeDoubleLink* node = list->m_pNode;
    while (node != NULL) {
        CEntity* ent = static_cast<CEntity*>(node->pItem);
        node = node->pPrev;
        if ((u16)ent->m_nScanCode != ms_nCurrentScanCode) {
            ent->m_nScanCode = (s16)ms_nCurrentScanCode;
            f32 dx = pos->x - ent->m_matrix.pos.x;
            f32 dy = pos->y - ent->m_matrix.pos.y;
            f32 dz = pos->z - ent->m_matrix.pos.z;
            f32 distSq = b2D ? (dx * dx + dy * dy) : (dx * dx + dy * dy + dz * dz);
            if (distSq < radius * radius && *outCount < maxCount) {
                if (outEntities != NULL) {
                    outEntities[*outCount] = ent;
                }
                (*outCount)++;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_00194c10);
#endif

#ifdef NON_MATCHING
void CWorld_FindAttachedEntitiesInRangeSectorList(f32 radius, CPtrListDoubleLink* list, const CVector* pos, s32 b2D, s16* outCount, s16 maxCount, CEntity** outEntities, s32 vehicles, s32 peds, s32 objects) {
    CPtrNodeDoubleLink* node = list->m_pNode;
    while (node != NULL) {
        CEntity* ent = static_cast<CEntity*>(node->pItem);
        node = node->pPrev;
        if ((u16)ent->m_nScanCode != ms_nCurrentScanCode) {
            ent->m_nScanCode = (s16)ms_nCurrentScanCode;
            CSpecialCarAttachment* attachment =
                static_cast<CSpecialCarEntity*>(ent)->m_pAttachedEntity;
            bool match = false;
            if (attachment->IsType(func_00474108)) {
                if (peds) match = true;
            } else if (attachment->IsType(func_00470C20)) {
                if (vehicles) match = true;
            } else if (objects) {
                match = true;
            }
            if (match) {
                f32 dx = pos->x - ent->m_matrix.pos.x;
                f32 dy = pos->y - ent->m_matrix.pos.y;
                f32 dz = pos->z - ent->m_matrix.pos.z;
                f32 distSq = b2D ? (dx * dx + dy * dy) : (dx * dx + dy * dy + dz * dz);
                if (distSq < radius * radius) {
                    if (*outCount >= maxCount) {
                        return;
                    }
                    if (outEntities != NULL) {
                        outEntities[*outCount] = ent;
                    }
                    (*outCount)++;
                }
            }
        }
    }
}

void CWorld_FindObjectsOfTypeInRange(f32 radius, s32 modelId, const CVector* pos, s32 b2D, s16* outCount, s16 maxCount, CEntity** outEntities, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies) {
    s32 minX = (s32)((pos->x - radius) * 0.0125f + 30.0f);
    s32 maxX = (s32)((pos->x + radius) * 0.0125f + 30.0f);
    s32 minY = (s32)((pos->y - radius) * 0.0125f + 25.0f);
    s32 maxY = (s32)((pos->y + radius) * 0.0125f + 25.0f);
    if (minX >= 50) minX = 49;
    if (maxX >= 50) maxX = 49;
    if (minX < 0) minX = 0;
    if (minY >= 50) minY = 49;
    if (maxY >= 50) maxY = 49;
    if (maxX < 0) maxX = 0;
    if (minX < 1) minX = 0;
    if (minY < 0) minY = 0;
    if (maxX > 50) maxX = 50;
    if (maxY < 0) maxY = 0;
    if (minY < 1) minY = 0;
    if (maxY > 50) maxY = 50;
    if (ms_nCurrentScanCode < 0xFFFF) {
        ms_nCurrentScanCode++;
    } else {
        CWorld_ClearScanCodes();
        ms_nCurrentScanCode = 1;
    }
    *outCount = 0;
    for (s32 y = minY; y <= maxY; y++) {
        for (s32 x = minX; x <= maxX; x++) {
            CSector* sector = CWorld_GetSector(x, y);
            if (buildings) {
                CWorld_FindObjectsOfTypeInRangeSectorList(radius, (s16)modelId, &sector->m_buildings, pos, b2D, outCount, maxCount, outEntities);
                CWorld_FindObjectsOfTypeInRangeSectorList(radius, (s16)modelId, &sector->m_buildingsOverlap, pos, b2D, outCount, maxCount, outEntities);
            }
            if (vehicles) {
                CWorld_FindObjectsOfTypeInRangeSectorList(radius, (s16)modelId, &sector->m_vehicles, pos, b2D, outCount, maxCount, outEntities);
                CWorld_FindObjectsOfTypeInRangeSectorList(radius, (s16)modelId, &sector->m_vehiclesOverlap, pos, b2D, outCount, maxCount, outEntities);
            }
            if (peds) {
                CWorld_FindObjectsOfTypeInRangeSectorList(radius, (s16)modelId, &sector->m_peds, pos, b2D, outCount, maxCount, outEntities);
                CWorld_FindObjectsOfTypeInRangeSectorList(radius, (s16)modelId, &sector->m_pedsOverlap, pos, b2D, outCount, maxCount, outEntities);
            }
            if (objects) {
                CWorld_FindObjectsOfTypeInRangeSectorList(radius, (s16)modelId, &sector->m_objects, pos, b2D, outCount, maxCount, outEntities);
                CWorld_FindObjectsOfTypeInRangeSectorList(radius, (s16)modelId, &sector->m_objectsOverlap, pos, b2D, outCount, maxCount, outEntities);
            }
            if (dummies) {
                CWorld_FindObjectsOfTypeInRangeSectorList(radius, (s16)modelId, &sector->m_dummies, pos, b2D, outCount, maxCount, outEntities);
                CWorld_FindObjectsOfTypeInRangeSectorList(radius, (s16)modelId, &sector->m_dummiesOverlap, pos, b2D, outCount, maxCount, outEntities);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_00194d00);
INCLUDE_ASM("asm/nonmatchings/world", FUN_00194ec8);
#endif

#ifdef NON_MATCHING
void CWorld_FindObjectsOfTypeInRangeSectorList(f32 radius, s16 modelId, CPtrListDoubleLink* list, const CVector* pos, s32 b2D, s16* outCount, s16 maxCount, CEntity** outEntities) {
    CPtrNodeDoubleLink* node = list->m_pNode;
    while (node != NULL) {
        CEntity* ent = static_cast<CEntity*>(node->pItem);
        node = node->pPrev;
        if ((u16)ent->m_nScanCode != ms_nCurrentScanCode && ent->m_nModelIndex == modelId) {
            ent->m_nScanCode = (s16)ms_nCurrentScanCode;
            f32 dx = pos->x - ent->m_matrix.pos.x;
            f32 dy = pos->y - ent->m_matrix.pos.y;
            f32 dz = pos->z - ent->m_matrix.pos.z;
            f32 distSq = b2D ? (dx * dx + dy * dy) : (dx * dx + dy * dy + dz * dz);
            if (distSq < radius * radius) {
                if (*outCount >= maxCount) {
                    return;
                }
                if (outEntities != NULL) {
                    outEntities[*outCount] = ent;
                }
                (*outCount)++;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_00195288);
#endif
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (min/max clamp scheduling diff only)
void CWorld_FindObjectsKindaColliding(f32 radius, const CVector* pos, s32 b2D, s16* outCount, s16 maxCount, CEntity** outEntities, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies) {
    s32 minX = (s32)((pos->x - radius) * 0.0125f + 30.0f);
    s32 maxX = (s32)((pos->x + radius) * 0.0125f + 30.0f);
    s32 minY = (s32)((pos->y - radius) * 0.0125f + 25.0f);
    s32 maxY = (s32)((pos->y + radius) * 0.0125f + 25.0f);
    if (minX >= 50) minX = 49;
    if (maxX >= 50) maxX = 49;
    if (minX < 0) minX = 0;
    if (minY >= 50) minY = 49;
    if (maxY >= 50) maxY = 49;
    if (maxX < 0) maxX = 0;
    if (minX < 1) minX = 0;
    if (minY < 0) minY = 0;
    if (maxX > 50) maxX = 50;
    if (maxY < 0) maxY = 0;
    if (minY < 1) minY = 0;
    if (maxY > 50) maxY = 50;
    if (ms_nCurrentScanCode < 0xFFFF) {
        ms_nCurrentScanCode++;
    } else {
        CWorld_ClearScanCodes();
        ms_nCurrentScanCode = 1;
    }
    *outCount = 0;
    for (s32 y = minY; y <= maxY; y++) {
        for (s32 x = minX; x <= maxX; x++) {
            CSector* sector = CWorld_GetSector(x, y);
            if (buildings) {
                CWorld_FindObjectsKindaCollidingSectorList(radius, &sector->m_buildings, pos, b2D, outCount, maxCount, outEntities);
                CWorld_FindObjectsKindaCollidingSectorList(radius, &sector->m_buildingsOverlap, pos, b2D, outCount, maxCount, outEntities);
                CWorld_FindObjectsKindaCollidingSectorList(radius, &sector->m_unk14, pos, b2D, outCount, maxCount, outEntities);
                CWorld_FindObjectsKindaCollidingSectorList(radius, &sector->m_unk18, pos, b2D, outCount, maxCount, outEntities);
            }
            if (vehicles) {
                CWorld_FindObjectsKindaCollidingSectorList(radius, &sector->m_vehicles, pos, b2D, outCount, maxCount, outEntities);
                CWorld_FindObjectsKindaCollidingSectorList(radius, &sector->m_vehiclesOverlap, pos, b2D, outCount, maxCount, outEntities);
                CWorld_FindObjectsKindaCollidingSectorList(radius, &sector->m_unk08, pos, b2D, outCount, maxCount, outEntities);
            }
            if (peds) {
                CWorld_FindObjectsKindaCollidingSectorList(radius, &sector->m_peds, pos, b2D, outCount, maxCount, outEntities);
                CWorld_FindObjectsKindaCollidingSectorList(radius, &sector->m_pedsOverlap, pos, b2D, outCount, maxCount, outEntities);
            }
            if (objects) {
                CWorld_FindObjectsKindaCollidingSectorList(radius, &sector->m_objects, pos, b2D, outCount, maxCount, outEntities);
                CWorld_FindObjectsKindaCollidingSectorList(radius, &sector->m_objectsOverlap, pos, b2D, outCount, maxCount, outEntities);
            }
            if (dummies) {
                CWorld_FindObjectsKindaCollidingSectorList(radius, &sector->m_dummies, pos, b2D, outCount, maxCount, outEntities);
                CWorld_FindObjectsKindaCollidingSectorList(radius, &sector->m_dummiesOverlap, pos, b2D, outCount, maxCount, outEntities);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_00195380);
#endif

INCLUDE_ASM("asm/nonmatchings/world", func_00195758);

#ifdef NON_MATCHING
void CWorld_FindObjectsKindaCollidingSectorList(f32 radius, CPtrListDoubleLink* list, const CVector* pos, s32 b2D, s16* outCount, s16 maxCount, CEntity** outEntities) {
    CPtrNodeDoubleLink* node = list->m_pNode;
    while (node != NULL) {
        CEntity* ent = static_cast<CEntity*>(node->pItem);
        node = node->pPrev;
        if (static_cast<u16>(ent->m_nScanCode) != ms_nCurrentScanCode) {
            ent->m_nScanCode = ms_nCurrentScanCode;
            f32 dx = pos->x - ent->m_matrix.pos.x;
            f32 dy = pos->y - ent->m_matrix.pos.y;
            f32 dz = pos->z - ent->m_matrix.pos.z;
            f32 distSq = b2D ? (dx * dx + dy * dy) : (dx * dx + dy * dy + dz * dz);
            f32 dist;
            __asm__("sqrt.s %0, %1" : "=f"(dist) : "f"(distSq));
            f32 colRad = CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex]->GetColModel()->m_boundSphere.m_fRadius;
            if (dist < radius + colRad) {
                if (*outCount >= maxCount) {
                    return;
                }
                if (outEntities != NULL) {
                    outEntities[*outCount] = ent;
                }
                (*outCount)++;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_00195760);
#endif

#ifdef NON_MATCHING
void CWorld_FindObjectsIntersectingCube(const CVector* minPos, const CVector* maxPos, s16* outCount, s16 maxCount, CEntity** outEntities, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies) {
    s32 minX = (s32)(minPos->x * 0.0125f + 30.0f);
    s32 maxX = (s32)(maxPos->x * 0.0125f + 30.0f);
    s32 minY = (s32)(minPos->y * 0.0125f + 25.0f);
    s32 maxY = (s32)(maxPos->y * 0.0125f + 25.0f);
    if (minX >= 50) minX = 49;
    if (minX < 0) minX = 0;
    if (minY >= 50) minY = 49;
    if (maxY >= 50) maxY = 49;
    if (minX < 1) minX = 0;
    if (minY < 0) minY = 0;
    if (maxX >= 50) maxX = 49;
    if (maxY < 0) maxY = 0;
    if (minY < 1) minY = 0;
    if (maxX < 0) maxX = 0;
    if (maxY > 50) maxY = 50;
    if (maxX > 50) maxX = 50;
    if (ms_nCurrentScanCode < 0xFFFF) {
        ms_nCurrentScanCode++;
    } else {
        CWorld_ClearScanCodes();
        ms_nCurrentScanCode = 1;
    }
    *outCount = 0;
    for (s32 y = minY; y <= maxY; y++) {
        for (s32 x = minX; x <= maxX; x++) {
            CSector* sector = CWorld_GetSector(x, y);
            if (buildings) {
                CWorld_FindObjectsIntersectingCubeSectorList(&sector->m_buildings, minPos, maxPos, outCount, maxCount, outEntities);
                CWorld_FindObjectsIntersectingCubeSectorList(&sector->m_buildingsOverlap, minPos, maxPos, outCount, maxCount, outEntities);
                CWorld_FindObjectsIntersectingCubeSectorList(&sector->m_unk14, minPos, maxPos, outCount, maxCount, outEntities);
                CWorld_FindObjectsIntersectingCubeSectorList(&sector->m_unk18, minPos, maxPos, outCount, maxCount, outEntities);
            }
            if (vehicles) {
                CWorld_FindObjectsIntersectingCubeSectorList(&sector->m_vehicles, minPos, maxPos, outCount, maxCount, outEntities);
                CWorld_FindObjectsIntersectingCubeSectorList(&sector->m_vehiclesOverlap, minPos, maxPos, outCount, maxCount, outEntities);
            }
            if (peds) {
                CWorld_FindObjectsIntersectingCubeSectorList(&sector->m_peds, minPos, maxPos, outCount, maxCount, outEntities);
                CWorld_FindObjectsIntersectingCubeSectorList(&sector->m_pedsOverlap, minPos, maxPos, outCount, maxCount, outEntities);
            }
            if (objects) {
                CWorld_FindObjectsIntersectingCubeSectorList(&sector->m_objects, minPos, maxPos, outCount, maxCount, outEntities);
                CWorld_FindObjectsIntersectingCubeSectorList(&sector->m_objectsOverlap, minPos, maxPos, outCount, maxCount, outEntities);
            }
            if (dummies) {
                CWorld_FindObjectsIntersectingCubeSectorList(&sector->m_dummies, minPos, maxPos, outCount, maxCount, outEntities);
                CWorld_FindObjectsIntersectingCubeSectorList(&sector->m_dummiesOverlap, minPos, maxPos, outCount, maxCount, outEntities);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_00195880);
#endif

#ifdef NON_MATCHING
void CWorld_FindObjectsIntersectingCubeSectorList(CPtrListDoubleLink* list, const CVector* minPos, const CVector* maxPos, s16* outCount, s16 maxCount, CEntity** outEntities) {
    CPtrNodeDoubleLink* node = list->m_pNode;
    while (node != NULL) {
        CEntity* ent = static_cast<CEntity*>(node->pItem);
        node = node->pPrev;
        if ((u16)ent->m_nScanCode != ms_nCurrentScanCode) {
            ent->m_nScanCode = (s16)ms_nCurrentScanCode;
            f32 colRad = CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex]->GetColModel()->m_boundSphere.m_fRadius;
            if (minPos->x <= ent->m_matrix.pos.x + colRad && ent->m_matrix.pos.x - colRad <= maxPos->x &&
                minPos->y <= ent->m_matrix.pos.y + colRad && ent->m_matrix.pos.y - colRad <= maxPos->y &&
                minPos->z <= ent->m_matrix.pos.z + colRad && ent->m_matrix.pos.z - colRad <= maxPos->z) {
                if (*outCount >= maxCount) {
                    return;
                }
                if (outEntities != NULL) {
                    outEntities[*outCount] = ent;
                }
                (*outCount)++;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_00195c08);
#endif

#ifdef NON_MATCHING
void CWorld_FindObjectsIntersectingAngledCollisionBox(f32 minXf, f32 minYf, f32 maxXf, f32 maxYf, const CBox* box, const CMatrix* matrix, const CVector* origin, s16* outCount, s16 maxCount, CEntity** outEntities, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies) {
    s32 minX = (s32)(minXf * 0.0125f + 30.0f);
    s32 maxX = (s32)(maxXf * 0.0125f + 30.0f);
    s32 minY = (s32)(minYf * 0.0125f + 25.0f);
    s32 maxY = (s32)(maxYf * 0.0125f + 25.0f);
    if (minY >= 50) minY = 49;
    if (minX >= 50) minX = 49;
    if (maxY >= 50) maxY = 49;
    if (maxX >= 50) maxX = 49;
    if (minY < 0) minY = 0;
    if (minX < 0) minX = 0;
    if (maxX < 0) maxX = 0;
    if (minX < 1) minX = 0;
    if (maxX > 50) maxX = 50;
    if (maxY < 0) maxY = 0;
    if (minY < 1) minY = 0;
    if (maxY > 50) maxY = 50;
    if (ms_nCurrentScanCode < 0xFFFF) {
        ms_nCurrentScanCode++;
    } else {
        CWorld_ClearScanCodes();
        ms_nCurrentScanCode = 1;
    }
    *outCount = 0;
    for (s32 y = minY; y <= maxY; y++) {
        for (s32 x = minX; x <= maxX; x++) {
            CSector* sector = CWorld_GetSector(x, y);
            if (buildings) {
                CWorld_FindObjectsIntersectingAngledCollisionBoxSectorList(&sector->m_buildings, box, matrix, origin, outCount, maxCount, outEntities);
                CWorld_FindObjectsIntersectingAngledCollisionBoxSectorList(&sector->m_buildingsOverlap, box, matrix, origin, outCount, maxCount, outEntities);
                CWorld_FindObjectsIntersectingAngledCollisionBoxSectorList(&sector->m_unk14, box, matrix, origin, outCount, maxCount, outEntities);
                CWorld_FindObjectsIntersectingAngledCollisionBoxSectorList(&sector->m_unk18, box, matrix, origin, outCount, maxCount, outEntities);
            }
            if (vehicles) {
                CWorld_FindObjectsIntersectingAngledCollisionBoxSectorList(&sector->m_vehicles, box, matrix, origin, outCount, maxCount, outEntities);
                CWorld_FindObjectsIntersectingAngledCollisionBoxSectorList(&sector->m_vehiclesOverlap, box, matrix, origin, outCount, maxCount, outEntities);
            }
            if (peds) {
                CWorld_FindObjectsIntersectingAngledCollisionBoxSectorList(&sector->m_peds, box, matrix, origin, outCount, maxCount, outEntities);
                CWorld_FindObjectsIntersectingAngledCollisionBoxSectorList(&sector->m_pedsOverlap, box, matrix, origin, outCount, maxCount, outEntities);
            }
            if (objects) {
                CWorld_FindObjectsIntersectingAngledCollisionBoxSectorList(&sector->m_objects, box, matrix, origin, outCount, maxCount, outEntities);
                CWorld_FindObjectsIntersectingAngledCollisionBoxSectorList(&sector->m_objectsOverlap, box, matrix, origin, outCount, maxCount, outEntities);
            }
            if (dummies) {
                CWorld_FindObjectsIntersectingAngledCollisionBoxSectorList(&sector->m_dummies, box, matrix, origin, outCount, maxCount, outEntities);
                CWorld_FindObjectsIntersectingAngledCollisionBoxSectorList(&sector->m_dummiesOverlap, box, matrix, origin, outCount, maxCount, outEntities);
            }
        }
    }
}

void CWorld_FindObjectsIntersectingAngledCollisionBoxSectorList(CPtrListDoubleLink* list, const CBox* box, const CMatrix* matrix, const CVector* origin, s16* outCount, s16 maxCount, CEntity** outEntities) {
    CPtrNodeDoubleLink* node = list->m_pNode;
    while (node != NULL) {
        CEntity* ent = static_cast<CEntity*>(node->pItem);
        node = node->pPrev;
        if ((u16)ent->m_nScanCode != ms_nCurrentScanCode) {
            ent->m_nScanCode = (s16)ms_nCurrentScanCode;
            f32 dx = ent->m_matrix.pos.x - origin->x;
            f32 dy = ent->m_matrix.pos.y - origin->y;
            f32 dz = ent->m_matrix.pos.z - origin->z;
            f32 lz = matrix->at.x * dx + matrix->at.y * dy + matrix->at.z * dz;
            f32 lx = matrix->right.x * dx + matrix->right.y * dy + matrix->right.z * dz;
            f32 ly = matrix->up.x * dx + matrix->up.y * dy + matrix->up.z * dz;
            f32 colRad = CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex]->GetColModel()->m_boundSphere.m_fRadius;
            if (box->m_vecMin.x <= lx + colRad && lx - colRad <= box->m_vecMax.x &&
                box->m_vecMin.y <= ly + colRad && ly - colRad <= box->m_vecMax.y &&
                box->m_vecMin.z <= lz + colRad && lz - colRad <= box->m_vecMax.z) {
                if (*outCount >= maxCount) {
                    return;
                }
                if (outEntities != NULL) {
                    outEntities[*outCount] = ent;
                }
                (*outCount)++;
            }
        }
    }
}

void CWorld_FindMissionEntitiesIntersectingCube(const CVector* minPos, const CVector* maxPos, s16* outCount, s16 maxCount, CEntity** outEntities, s32 vehicles, s32 peds, s32 objects) {
    s32 minX = (s32)(minPos->x * 0.0125f + 30.0f);
    s32 maxX = (s32)(maxPos->x * 0.0125f + 30.0f);
    s32 minY = (s32)(minPos->y * 0.0125f + 25.0f);
    s32 maxY = (s32)(maxPos->y * 0.0125f + 25.0f);
    if (maxX >= 50) maxX = 49;
    if (minY >= 50) minY = 49;
    if (minX >= 50) minX = 49;
    if (maxX < 0) maxX = 0;
    if (maxY >= 50) maxY = 49;
    if (minX < 0) minX = 0;
    if (minY < 0) minY = 0;
    if (minX < 1) minX = 0;
    if (maxX > 50) maxX = 50;
    if (maxY < 0) maxY = 0;
    if (minY < 1) minY = 0;
    if (maxY > 50) maxY = 50;
    if (ms_nCurrentScanCode < 0xFFFF) {
        ms_nCurrentScanCode++;
    } else {
        CWorld_ClearScanCodes();
        ms_nCurrentScanCode = 1;
    }
    *outCount = 0;
    for (s32 y = minY; y <= maxY; y++) {
        for (s32 x = minX; x <= maxX; x++) {
            CSector* sector = CWorld_GetSector(x, y);
            if (vehicles) {
                CWorld_FindMissionEntitiesIntersectingCubeSectorList(&sector->m_vehicles, minPos, maxPos, outCount, maxCount, outEntities, 1, 0);
                CWorld_FindMissionEntitiesIntersectingCubeSectorList(&sector->m_vehiclesOverlap, minPos, maxPos, outCount, maxCount, outEntities, 1, 0);
            }
            if (peds) {
                CWorld_FindMissionEntitiesIntersectingCubeSectorList(&sector->m_peds, minPos, maxPos, outCount, maxCount, outEntities, 0, 1);
                CWorld_FindMissionEntitiesIntersectingCubeSectorList(&sector->m_pedsOverlap, minPos, maxPos, outCount, maxCount, outEntities, 0, 1);
            }
            if (objects) {
                CWorld_FindMissionEntitiesIntersectingCubeSectorList(&sector->m_objects, minPos, maxPos, outCount, maxCount, outEntities, 0, 0);
                CWorld_FindMissionEntitiesIntersectingCubeSectorList(&sector->m_objectsOverlap, minPos, maxPos, outCount, maxCount, outEntities, 0, 0);
            }
        }
    }
}

void CWorld_FindMissionEntitiesIntersectingCubeSectorList(CPtrListDoubleLink* list, const CVector* minPos, const CVector* maxPos, s16* outCount, s16 maxCount, CEntity** outEntities, s32 bIsVehicleList, s32 bIsPedList) {
    for (CPtrNodeDoubleLink* node = list->m_pNode; node != NULL; node = node->pPrev) {
        CEntity* ent = static_cast<CEntity*>(node->pItem);
        if ((u16)ent->m_nScanCode == ms_nCurrentScanCode) {
            continue;
        }
        ent->m_nScanCode = ms_nCurrentScanCode;

        bool bIsMissionEntity;
        if (bIsVehicleList) {
            bIsMissionEntity = static_cast<CVehicle*>(ent)->m_nVehicleCreatedBy == 2;
        } else if (bIsPedList) {
            bIsMissionEntity = static_cast<CPed*>(ent)->CharCreatedBy == 2;
        } else {
            bIsMissionEntity = static_cast<CObject*>(ent)->ObjectCreatedBy == 2;
        }
        if (!bIsMissionEntity) {
            continue;
        }

        f32 colRad = CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex]->GetColModel()->m_boundSphere.m_fRadius;
        const CVectorPad& entPos = ent->GetPosition();
        if (minPos->x <= entPos.x + colRad && entPos.x - colRad <= maxPos->x &&
            minPos->y <= entPos.y + colRad && entPos.y - colRad <= maxPos->y &&
            minPos->z <= entPos.z + colRad && entPos.z - colRad <= maxPos->z) {
            if (*outCount >= maxCount) {
                return;
            }
            if (outEntities != NULL) {
                outEntities[*outCount] = ent;
            }
            (*outCount)++;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_00195d30);
INCLUDE_ASM("asm/nonmatchings/world", FUN_001960f0);
INCLUDE_ASM("asm/nonmatchings/world", FUN_00196300);
INCLUDE_ASM("asm/nonmatchings/world", FUN_00196620);
#endif
#ifdef NON_MATCHING
f32 CWorld_FindGroundZForCoord(f32 x, f32 y) {
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = 1000.0f;
    CColPoint colPoint;
    CEntity* entity;
    if (CWorld_ProcessVerticalLine(-1000.0f, &pos, &colPoint, &entity, 1, 0, 0, 0, 1, 0, NULL, 0)) {
        return colPoint.m_vecPosition.z;
    }
    return 20.0f;
}

f32 CWorld_FindGroundZFor3DCoord(f32 x, f32 y, f32 z, s32* outFound) {
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    CColPoint colPoint;
    CEntity* entity;
    if (!CWorld_ProcessVerticalLine(-1000.0f, &pos, &colPoint, &entity, 1, 0, 0, 0, 0, 0, NULL, 0)) {
        if (outFound != NULL) {
            *outFound = 0;
        }
        return 0.0f;
    }
    if (outFound != NULL) {
        *outFound = 1;
    }
    return colPoint.m_vecPosition.z;
}

f32 CWorld_FindRoofZFor3DCoord(f32 x, f32 y, f32 z, s32* outFound) {
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    CColPoint colPoint;
    CEntity* entity;
    if (!CWorld_ProcessVerticalLine(1000.0f, &pos, &colPoint, &entity, 1, 0, 0, 0, 1, 0, NULL, 0)) {
        if (outFound != NULL) {
            *outFound = 0;
        }
        return 20.0f;
    }
    if (outFound != NULL) {
        *outFound = 1;
    }
    return colPoint.m_vecPosition.z;
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_00196778);
INCLUDE_ASM("asm/nonmatchings/world", FUN_001967f8);
INCLUDE_ASM("asm/nonmatchings/world", FUN_00196898);
#endif

INCLUDE_ASM("asm/nonmatchings/world", func_00196938);

#ifdef NON_MATCHING
void CWorld_RemoveReferencesToDeletedObject(CEntity* entity) {
    CPool* pedPool = CPools::GetPedPool();
    for (s32 i = pedPool->GetSize() - 1; i != -1; i--) {
        CPed* ped = pedPool->GetSlot<CPed>(i, 0xD20);
        if (ped != NULL && ped != entity) {
            ped->RemoveRefsToEntity(entity);
            if (ped->m_pCurrentPhysSurface == entity) {
                ped->m_pCurrentPhysSurface = NULL;
            }
        }
    }
    CPool* vehiclePool = CPools::GetVehiclePool();
    for (s32 i = vehiclePool->GetSize() - 1; i != -1; i--) {
        CVehicle* vehicle = vehiclePool->GetSlot<CVehicle>(i, 0x8C0);
        if (vehicle != NULL && vehicle != entity) {
            vehicle->RemoveRefsToEntity(entity);
            ((void (*)(CVehicle*, CEntity*))((void**)vehicle->m_vtable)[0xA4 / 4])(vehicle, entity);
        }
    }
    CPool* objectPool = CPools::GetObjectPool();
    for (s32 i = objectPool->GetSize() - 1; i != -1; i--) {
        CObject* object = objectPool->GetSlot<CObject>(i, 0x220);
        if (object != NULL && object != entity) {
            object->RemoveRefsToEntity(entity);
        }
    }
}

static inline f32 AbsF(f32 x) {
    return x < 0.0f ? -x : x;
}

void CWorld_SetPedsOnFire(f32 x, f32 y, f32 z, f32 radius, CEntity* reason) {
    CPool* pedPool = CPools::GetPedPool();
    for (s32 i = pedPool->GetSize() - 1; i != -1; i--) {
        CPed* ped = pedPool->GetSlot<CPed>(i, 0xD20);
        if (ped != NULL && ped->m_nPedState != 0x3A && !ped->IsInVehicle() &&
            ped->m_pFire == NULL && !ped->m_bFireProof &&
            AbsF(ped->GetPosition().z - z) < 5.0f &&
            AbsF(ped->GetPosition().x - x) < radius &&
            AbsF(ped->GetPosition().y - y) < radius) {
            CFireManager_StartFireOnEntity(0.8f, gFireManager, ped, reason, 1, 1);
        }
    }
}

void CWorld_SetPedsChoking(f32 x, f32 y, f32 z, f32 radius, CEntity* reason) {
    CPool* pedPool = CPools::GetPedPool();
    for (s32 i = pedPool->GetSize() - 1; i != -1; i--) {
        CPed* ped = pedPool->GetSlot<CPed>(i, 0xD20);
        if (ped != NULL && ped->m_nPedState != 0x3A && !ped->IsInVehicle() &&
            ped->m_pFire == NULL && !ped->m_bFireProof &&
            AbsF(ped->GetPosition().z - z) < 5.0f &&
            AbsF(ped->GetPosition().x - x) < radius &&
            AbsF(ped->GetPosition().y - y) < radius) {
            if (!ped->IsPlayer()) {
                CVector2D fleePoint;
                fleePoint.x = x;
                fleePoint.y = y;
                CPed_SetFleePos(ped, &fleePoint, 10000);
            }
            CPed_InflictDamage(1.0f, ped, reason, 0x10, 0, 0, 0);
        }
    }
}

void CWorld_SetCarsOnFire(f32 x, f32 y, f32 z, f32 radius, CEntity* reason) {
    CPool* vehiclePool = CPools::GetVehiclePool();
    for (s32 i = vehiclePool->GetSize() - 1; i != -1; i--) {
        CVehicle* veh = vehiclePool->GetSlot<CVehicle>(i, 0x8C0);
        if (veh != NULL && veh->m_nEntityStatus != STATUS_WRECKED &&
            veh->m_pCarFire == NULL && !veh->m_bFireProof &&
            AbsF(veh->GetPosition().z - z) < 5.0f &&
            AbsF(veh->GetPosition().x - x) < radius &&
            AbsF(veh->GetPosition().y - y) < radius) {
            CFireManager_StartFireOnEntity(0.8f, gFireManager, veh, reason, 1, 1);
        }
    }
}

void CWorld_SetObjectsOnFire(f32 x, f32 y, f32 z, f32 radius, CEntity* reason) {
    CPool* objectPool = CPools::GetObjectPool();
    for (s32 i = objectPool->GetSize() - 1; i != -1; i--) {
        CObject* obj = objectPool->GetSlot<CObject>(i, 0x220);
        if (obj != NULL &&
            AbsF(obj->GetPosition().z - z) < 5.0f &&
            AbsF(obj->GetPosition().x - x) < radius &&
            AbsF(obj->GetPosition().y - y) < radius) {
            obj->m_nLastWeaponDamaged = 0x21;
            CFireManager_StartFireOnEntity(0.8f, gFireManager, obj, reason, 1, 1);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_00196940);
INCLUDE_ASM("asm/nonmatchings/world", FUN_00196b38);
INCLUDE_ASM("asm/nonmatchings/world", FUN_00196cf0);
INCLUDE_ASM("asm/nonmatchings/world", FUN_00196ec8);
INCLUDE_ASM("asm/nonmatchings/world", FUN_00197068);
#endif
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWorld_RemoveFallenPeds(void) {
    CPool* pedPool = CPools::GetPedPool();
    for (s32 i = pedPool->GetSize() - 1; i != -1; i--) {
        CPed* ped = pedPool->GetSlot<CPed>(i, 0xD20);
        if (ped != NULL && ped->GetPosition().z < -250.0f) {
            if (ped->CharCreatedBy == 1 && !ped->IsPlayer()) {
                CPopulation_RemovePed(ped);
            } else {
                CPedModelInfo* modelInfo =
                    static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(ped->m_nModelIndex));
                CVectorPad pos = ped->GetPosition();
                s32 nodeIdx = FindNodeClosestToCoors(999999.9f, gThePaths, &pos, 1, 0, 0, 0, 0,
                                           modelInfo->m_pedStatType == 0x27);
                CPathNode* node = &gThePaths->m_pathNodes[nodeIdx];
                CVectorPad newPos = node->GetPos();
                newPos.z += 2.0f;
                ped->Teleport(newPos);
                ped->SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
            }
        }
    }
}

void CWorld_RemoveFallenCars(void) {
    CPool* vehiclePool = CPools::GetVehiclePool();
    for (s32 i = vehiclePool->GetSize() - 1; i != -1; i--) {
        CVehicle* veh = vehiclePool->GetSlot<CVehicle>(i, 0x8C0);
        if (veh != NULL && veh->GetPosition().z < -250.0f) {
            if ((veh->m_nUnk154 & 4) != 0) {
                CVectorPad newPos = veh->GetPosition();
                newPos.z += 1.0f;
                veh->Teleport(newPos);
            } else {
                bool keep = (veh->m_nVehicleCreatedBy == 2 && !veh->m_bFlag21);
                if (!keep && FindPlayerVehicle() != veh) {
                    if (veh->m_pDriver != NULL &&
                        static_cast<CPed*>(veh->m_pDriver)->IsPlayer() != 0) {
                        keep = true;
                    }
                    if (!keep) {
                        u8 createdBy = veh->m_nVehicleCreatedBy;
                        if (createdBy == 1 || createdBy == 3) {
                            CWorld_Remove(veh, 1);
                            veh->DestroyEntity(3);
                        }
                        continue;
                    }
                }
                CVectorPad pos = veh->GetPosition();
                s32 nodeIdx = FindNodeClosestToCoors(999999.9f, gThePaths, &pos, 0, 0, 0, 0, 0, 0);
                CPathNode* node = &gThePaths->m_pathNodes[nodeIdx];
                CVectorPad newPos = node->GetPos();
                newPos.z += 3.0f;
                veh->Teleport(newPos);
                veh->SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_001971f8);
INCLUDE_ASM("asm/nonmatchings/world", FUN_00197480);
#endif

INCLUDE_ASM("asm/nonmatchings/world", func_001977B8);

#ifdef NON_MATCHING
void CWorld_UseDetonator(CEntity* shooter) {
    CPool* pool = ms_pVehiclePool;
    for (s32 i = pool->m_nSize - 1; i != -1; i--) {
        CAutomobile* vehicle = pool->GetSlot<CAutomobile>(i, 0x8C0);
        if (vehicle != NULL && vehicle->m_nUnk354 == 0 &&
            vehicle->m_nBombType == 3) {
            CEntity* rigger = static_cast<CEntity*>(vehicle->m_pBombRigger);
            if (rigger == shooter && (u16)(vehicle->m_nBombTimer - 1) > 499) {
                vehicle->m_nBombTimer = 500;
                vehicle->m_pBlowUpEntity = rigger;
                if (rigger != NULL) {
                    rigger->RegisterReference(&vehicle->m_pBlowUpEntity);
                }
            }
        }
    }
    RemoveDetonatorProjectiles(-1);
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_001977c0);
#endif
INCLUDE_ASM("asm/nonmatchings/world", func_00197900);
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CEntity* CWorld_TestSphereAgainstWorld(f32 radius, const CVectorPad* pos, CEntity* ignore,
                                       s32 buildings, s32 vehicles, s32 peds,
                                       s32 objects, s32 dummies, s32 ignoreSomeObjects,
                                       s32 checkCameraObjects, s32 ignoreStreetLights) {
    s32 minX = (s32)((pos->x - radius) * 0.0125f + 30.0f);
    s32 maxX = (s32)((pos->x + radius) * 0.0125f + 30.0f);
    s32 minY = (s32)((pos->y - radius) * 0.0125f + 25.0f);
    s32 maxY = (s32)((pos->y + radius) * 0.0125f + 25.0f);
    if (minX >= 50) minX = 49;
    if (maxX >= 50) maxX = 49;
    if (minX < 0) minX = 0;
    if (minY >= 50) minY = 49;
    if (maxY >= 50) maxY = 49;
    if (maxX < 0) maxX = 0;
    if (minX < 1) minX = 0;
    if (minY < 0) minY = 0;
    if (maxX > 50) maxX = 50;
    if (maxY < 0) maxY = 0;
    if (minY < 1) minY = 0;
    if (maxY > 50) maxY = 50;
    if (ms_nCurrentScanCode < 0xFFFF) {
        ms_nCurrentScanCode++;
    } else {
        CWorld_ClearScanCodes();
        ms_nCurrentScanCode = 1;
    }
    for (s32 y = minY; y <= maxY; y++) {
        for (s32 x = minX; x <= maxX; x++) {
            CSector* sector = CWorld_GetSector(x, y);
            if (buildings) {
                CVectorPad p = *pos;
                CEntity* found = CWorld_TestSphereAgainstSectorList(radius, &sector->m_buildings, &p, ignore, 0, 0);
                if (found != NULL) return found;
                p = *pos;
                found = CWorld_TestSphereAgainstSectorList(radius, &sector->m_buildingsOverlap, &p, ignore, 0, 0);
                if (found != NULL) return found;
                p = *pos;
                found = CWorld_TestSphereAgainstSectorList(radius, &sector->m_unk14, &p, ignore, 0, 0);
                if (found != NULL) return found;
                p = *pos;
                found = CWorld_TestSphereAgainstSectorList(radius, &sector->m_unk18, &p, ignore, 0, 0);
                if (found != NULL) return found;
            }
            if (vehicles) {
                CVectorPad p = *pos;
                CEntity* found = CWorld_TestSphereAgainstSectorList(radius, &sector->m_vehicles, &p, ignore, 0, 0);
                if (found != NULL) return found;
                p = *pos;
                found = CWorld_TestSphereAgainstSectorList(radius, &sector->m_vehiclesOverlap, &p, ignore, 0, 0);
                if (found != NULL) return found;
            }
            if (peds) {
                CVectorPad p = *pos;
                CEntity* found = CWorld_TestSphereAgainstSectorList(radius, &sector->m_peds, &p, ignore, 0, 0);
                if (found != NULL) return found;
                p = *pos;
                found = CWorld_TestSphereAgainstSectorList(radius, &sector->m_pedsOverlap, &p, ignore, 0, 0);
                if (found != NULL) return found;
            }
            if (objects) {
                CVectorPad p = *pos;
                CEntity* found = CWorld_TestSphereAgainstSectorList(radius, &sector->m_objects, &p, ignore, ignoreSomeObjects, ignoreStreetLights);
                if (found != NULL) return found;
                p = *pos;
                found = CWorld_TestSphereAgainstSectorList(radius, &sector->m_objectsOverlap, &p, ignore, ignoreSomeObjects, ignoreStreetLights);
                if (found != NULL) return found;
            }
            if (dummies) {
                CVectorPad p = *pos;
                CEntity* found = CWorld_TestSphereAgainstSectorList(radius, &sector->m_dummies, &p, ignore, 0, 0);
                if (found != NULL) return found;
                p = *pos;
                found = CWorld_TestSphereAgainstSectorList(radius, &sector->m_dummiesOverlap, &p, ignore, 0, 0);
                if (found != NULL) return found;
            }
            if (checkCameraObjects) {
                CVectorPad p = *pos;
                CEntity* found = CWorld_TestSphereAgainstSectorList(radius, &sector->m_unk08, &p, ignore, 0, 0);
                if (found != NULL) return found;
            }
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_00197908);
#endif
#ifdef NON_MATCHING
void CWorld_DestroyTestSphereColModel(void) {
    CColModel_Destruct(&D_004E48A0, 2);
}
#else
void FUN_00197ef0(void) {
    CColModel_Destruct(&D_004E48A0, 2);
}
#endif


#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CEntity* CWorld_TestSphereAgainstSectorList(f32 radius, CPtrListDoubleLink* list, const CVectorPad* pos,
                                            CEntity* ignore, s32 ignoreSomeObjects, s32 ignoreStreetLights) {
    if (D_004E4900 == 0) {
        CColModel_Construct(&D_004E48A0);
        D_004E4900 = 1;
        atexit(FUN_00197ef0);
    }
    CColSphere sphere;
    sphere.m_vecCenter.x = 0.0f;
    sphere.m_vecCenter.y = 0.0f;
    sphere.m_vecCenter.z = 0.0f;
    sphere.m_fRadius = radius;
    D_004E48A0.m_boundSphere.m_vecCenter.x = 0.0f;
    D_004E48A0.m_boundSphere.m_vecCenter.y = 0.0f;
    D_004E48A0.m_boundSphere.m_vecCenter.z = 0.0f;
    D_004E48A0.m_boundSphere.m_fRadius = radius;
    D_004E48A0.m_boundBox.m_vecMin.x = -radius;
    D_004E48A0.m_boundBox.m_vecMin.y = -radius;
    D_004E48A0.m_boundBox.m_vecMin.z = -radius;
    D_004E48A0.m_boundBox.m_vecMax.x = radius;
    D_004E48A0.m_boundBox.m_vecMax.y = radius;
    D_004E48A0.m_boundBox.m_vecMax.z = radius;
    D_004E48A0.m_nNumSpheres = 1;
    D_004E48A0.m_nNumTriangles = 0;
    D_004E48A0.m_nLevel = 0;
    D_004E48A0.m_nNumBoxes = 0;
    D_004E48A0.m_pSpheres = &sphere;
    CObjectPlaceable mat;
    mat.m_bOwnsMatrix = false;
    mat.m_pMatrix = NULL;
    mat.m_matrix.right.x = 1.0f; mat.m_matrix.right.y = 0.0f; mat.m_matrix.right.z = 0.0f;
    mat.m_matrix.up.x = 0.0f; mat.m_matrix.up.y = 1.0f; mat.m_matrix.up.z = 0.0f;
    mat.m_matrix.at.x = 0.0f; mat.m_matrix.at.y = 0.0f; mat.m_matrix.at.z = 1.0f;
    mat.m_matrix.pos.x = pos->x; mat.m_matrix.pos.y = pos->y; mat.m_matrix.pos.z = pos->z;
    CPtrNodeDoubleLink* node = list->m_pNode;
    while (node != NULL) {
        CEntity* ent = static_cast<CEntity*>(node->pItem);
        node = node->pPrev;
        if (ent != NULL &&
            (ent->m_nFlags1_3 != 4 || ignore == NULL ||
             static_cast<CObject*>(ent)->m_pAttachedTo != ignore)) {
            if (ent->m_nFlags1_3 == 4 && static_cast<CObject*>(ent)->m_bCollisionStreetLight &&
                ignoreStreetLights != 0 && ent->m_matrix.at.z < 0.66f) {
                continue;
            }
            if ((u16)ent->m_n54 != ms_nCurrentScanCode) {
                ent->m_n54 = ms_nCurrentScanCode;
                if (ent != ignore && ent->m_bUsesCollision) {
                    if (ignoreSomeObjects == 0 || FUN_00199b00(ent) == 0) {
                        CColModel* colModel = CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex]->GetColModel();
                        const CSphere& sphere = colModel->m_boundSphere;
                        f32 wx = ent->m_matrix.right.x * sphere.m_vecCenter.x +
                                  ent->m_matrix.up.x * sphere.m_vecCenter.y +
                                  ent->m_matrix.at.x * sphere.m_vecCenter.z +
                                  ent->m_matrix.pos.x;
                        f32 wy = ent->m_matrix.right.y * sphere.m_vecCenter.x +
                                  ent->m_matrix.up.y * sphere.m_vecCenter.y +
                                  ent->m_matrix.at.y * sphere.m_vecCenter.z +
                                  ent->m_matrix.pos.y;
                        f32 wz = ent->m_matrix.right.z * sphere.m_vecCenter.x +
                                  ent->m_matrix.up.z * sphere.m_vecCenter.y +
                                  ent->m_matrix.at.z * sphere.m_vecCenter.z +
                                  ent->m_matrix.pos.z;
                        f32 dx = pos->x - wx;
                        f32 dy = pos->y - wy;
                        f32 dz = pos->z - wz;
                        f32 distSq = dx * dx + dy * dy + dz * dz;
                        f32 sumR = radius + sphere.m_fRadius;
                        if (distSq < sumR * sumR) {
                            if (CCollision_ProcessColModels(&mat.m_matrix, &D_004E48A0, ent, colModel, gTempColPoint, 0, 0) != 0) {
                                return ent;
                            }
                            if (ent->m_nFlags1_3 == 2 &&
                                static_cast<CVehicle*>(ent)->m_nUnk354 == 0 &&
                                ent->m_nModelIndex != -0x3B6 &&
                                distSq < radius + colModel->m_boundBox.m_vecMax.x) {
                                return ent;
                            }
                        }
                    }
                }
            }
        }
    }
    return NULL;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/world", FUN_00197f18);
#endif
INCLUDE_ASM("asm/nonmatchings/world", func_001983F8);

#ifdef NON_MATCHING
void CWorld_RemoveEntityInsteadOfProcessingIt(CEntity* entity) {
    if (!entity->m_bFlag34) {
        if (entity->IsPed()) {
            if (FindPlayerPed() == entity) {
                CWorld_Remove(entity, 0);
            } else {
                CPopulation_RemovePed(entity);
            }
        } else {
            CWorld_Remove(entity, 1);
            if (entity != NULL) {
                entity->DestroyEntity(3);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_00198408);
#endif
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWorld_ClearExcitingStuffFromArea(f32 radius, const CVector* pos, u32 flag) {
    u32 bFlag = flag & 0xFF;
    CPool* pedPool = ms_pPedPool;
    for (s32 i = 0; i < pedPool->m_nSize; i++) {
        CPed* ped = pedPool->GetSlot<CPed>(i, 0xD20);
        if (ped != NULL && IsPedPlayer(ped) == 0 && ((CPed*)ped)->CanBeDeleted() != 0) {
            f32 dx = ped->m_matrix.pos.x - pos->x;
            f32 dy = ped->m_matrix.pos.y - pos->y;
            if (dx * dx + dy * dy < radius * radius) {
                CPopulation_RemovePed(ped);
            }
        }
    }
    CPool* vehiclePool = ms_pVehiclePool;
    for (s32 i = 0; i < vehiclePool->m_nSize; i++) {
        CAutomobile* vehicle = vehiclePool->GetSlot<CAutomobile>(i, 0x8C0);
        if (vehicle != NULL) {
            f32 dx = vehicle->m_matrix.pos.x - pos->x;
            f32 dy = vehicle->m_matrix.pos.y - pos->y;
            if (dx * dx + dy * dy < radius * radius &&
                (!vehicle->m_bIsLocked || vehicle->m_nModelIndex == 0xCF) &&
                CVehicle_CanBeDeleted(vehicle) != 0) {
                CPed* driver = static_cast<CPed*>(vehicle->m_pDriver);
                if (driver != NULL) {
                    RemoveDriver(vehicle);
                    CPopulation_RemovePed(driver);
                    vehicle->SetDriver(NULL);
                    CPed_SetMyVehicle(driver, 0);
                }
                u8 nPass = vehicle->m_nMaxPassengers;
                for (s32 j = 0; j < (s32)nPass; j++) {
                    if (vehicle->GetPassenger(j) != NULL) {
                        CPed* passenger = vehicle->GetPassenger(j);
                        CVehicle_RemovePassenger(vehicle, passenger);
                        CPopulation_RemovePed(passenger);
                        vehicle->SetPassenger(j, NULL);
                        CPed_SetMyVehicle(passenger, 0);
                    }
                }
                CCarCtrl_RemoveFromInterestingVehicleList(vehicle);
                CWorld_Remove(vehicle, 1);
                vehicle->DestroyEntity(3);
            }
        }
    }
    CVectorPad copy = *(const CVectorPad*)pos;
    DeleteAllTempObjectsInArea(radius, &copy);
    copy = *(const CVectorPad*)pos;
    CFireManager_ExtinguishPoint(radius, gFireManager, &copy);
    copy = *(const CVectorPad*)pos;
    CWorld_ExtinguishAllCarFiresInArea(radius, (const CVector*)&copy);
    copy = *(const CVectorPad*)pos;
    CExplosion_RemoveExplosionsInRadius(radius, &copy);
    if (bFlag != 0) {
        RemoveAllProjectiles();
        FUN_0038dfe0();
    }
    CPickups_RemoveUnnecessaryPickups(radius, pos);
}

void CWorld_ClearCarsFromArea(f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2) {
    CPool* pool = ms_pVehiclePool;
    for (s32 i = 0; i < pool->m_nSize; i++) {
        CVehicle* vehicle = pool->GetSlot<CVehicle>(i, 0x8C0);
        if (vehicle != NULL &&
            x1 <= vehicle->m_matrix.pos.x && vehicle->m_matrix.pos.x <= x2 &&
            y1 <= vehicle->m_matrix.pos.y && vehicle->m_matrix.pos.y <= y2 &&
            z1 <= vehicle->m_matrix.pos.z && vehicle->m_matrix.pos.z <= z2 &&
            !vehicle->m_bIsLocked &&
            CVehicle_CanBeDeleted(vehicle) != 0) {
            CPed* driver = static_cast<CPed*>(vehicle->m_pDriver);
            if (driver != NULL) {
                CPopulation_RemovePed(driver);
                vehicle->SetDriver(NULL);
            }
            u8 nPass = vehicle->m_nMaxPassengers;
            for (s32 j = 0; j < (s32)nPass; j++) {
                if (vehicle->GetPassenger(j) != NULL) {
                    CPed* passenger = vehicle->GetPassenger(j);
                    CPopulation_RemovePed(passenger);
                    vehicle->SetPassenger(j, NULL);
                }
            }
            CCarCtrl_RemoveFromInterestingVehicleList(vehicle);
            CVehicle_DeleteOccupants(vehicle);
            CWorld_Remove(vehicle, 1);
            vehicle->DestroyEntity(3);
        }
    }
}

void CWorld_ClearPedsFromArea(f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2) {
    CPool* pedPool = ms_pPedPool;
    for (s32 i = 0; i < pedPool->m_nSize; i++) {
        CPed* ped = pedPool->GetSlot<CPed>(i, 0xD20);
        if (ped != NULL && IsPedPlayer(ped) == 0 && ((CPed*)ped)->CanBeDeleted() != 0 &&
            x1 <= ped->m_matrix.pos.x && ped->m_matrix.pos.x <= x2 &&
            y1 <= ped->m_matrix.pos.y && ped->m_matrix.pos.y <= y2 &&
            z1 <= ped->m_matrix.pos.z && ped->m_matrix.pos.z <= z2) {
            CPopulation_RemovePed(ped);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_001984a8);
INCLUDE_ASM("asm/nonmatchings/world", FUN_001988a8);
INCLUDE_ASM("asm/nonmatchings/world", FUN_00198ae0);
#endif

#ifdef NON_MATCHING
void CWorld_SetAllCarsCanBeDamaged(u64 val) {
    CPool* pool = ms_pVehiclePool;
    s32 size = pool->m_nSize;
    for (s32 i = 0; i < size; i++) {
        CVehicle* veh = pool->GetSlot<CVehicle>(i, 0x8C0);
        if (veh != NULL) {
            veh->m_bCanBeDamaged = val & 1;
        }
    }
}

void CWorld_ExtinguishAllCarFiresInArea(f32 radius, const CVector* pos) {
    CPool* pool = ms_pVehiclePool;
    s32 size = pool->m_nSize;
    for (s32 i = 0; i < size; i++) {
        CVehicle* veh = pool->GetSlot<CVehicle>(i, 0x8C0);
        if (veh != NULL) {
            f32 dx = pos->x - veh->m_matrix.pos.x;
            f32 dy = pos->y - veh->m_matrix.pos.y;
            f32 dz = pos->z - veh->m_matrix.pos.z;
            if (dx * dx + dy * dy + dz * dz < radius * radius) {
                ExtinguishCarFire(veh);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_00198c78);
INCLUDE_ASM("asm/nonmatchings/world", FUN_00198d20);
#endif

#ifdef NON_MATCHING
void CWorld_CallOffChaseForArea(f32 x1, f32 y1, f32 x2, f32 y2) {
    f32 x1b = x1 - 20.0f;
    f32 y2b = y2 + 20.0f;
    f32 y1b = y1 - 20.0f;
    f32 x2b = x2 + 20.0f;
    s32 minX = (s32)(x1b * 0.0125f + 30.0f);
    s32 maxX = (s32)(x2b * 0.0125f + 30.0f);
    s32 minY = (s32)(y1b * 0.0125f + 25.0f);
    s32 maxY = (s32)(y2b * 0.0125f + 25.0f);
    if (minX >= 50) minX = 49;
    if (minY >= 50) minY = 49;
    if (maxY >= 50) maxY = 49;
    if (minX < 0) minX = 0;
    if (minY < 0) minY = 0;
    if (maxX >= 50) maxX = 49;
    if (maxX < 0) maxX = 0;
    if (maxY < 0) maxY = 0;
    if (minX < 1) minX = 0;
    if (minY < 1) minY = 0;
    if (maxX > 50) maxX = 50;
    if (maxY > 50) maxY = 50;
    CWorld::AdvanceCurrentScanCode();
    for (s32 y = minY; y <= maxY; y++) {
        for (s32 x = minX; x <= maxX; x++) {
            CSector* sector = CWorld_GetSector(x, y);
            CWorld_CallOffChaseForAreaSectorListVehicles(x1, y1, x2, y2, x1b, y1b, x2b, y2b, &sector->m_vehicles);
            CWorld_CallOffChaseForAreaSectorListVehicles(x1, y1, x2, y2, x1b, y1b, x2b, y2b, &sector->m_vehiclesOverlap);
            CWorld_CallOffChaseForAreaSectorListPeds(x1, y1, x2, y2, x1b, y1b, x2b, y2b, &sector->m_peds);
            CWorld_CallOffChaseForAreaSectorListPeds(x1, y1, x2, y2, x1b, y1b, x2b, y2b, &sector->m_pedsOverlap);
        }
    }
}

void CWorld_CallOffChaseForAreaSectorListVehicles(f32 x1, f32 y1, f32 x2, f32 y2, f32 x1b, f32 y1b, f32 x2b, f32 y2b, CPtrListDoubleLink* list) {
    CPtrNodeDoubleLink* node = list->m_pNode;
    while (node != NULL) {
        CVehicle* veh = static_cast<CVehicle*>(node->pItem);
        node = node->pPrev;
        if (veh->m_nScanCode != (s16)CWorld::GetCurrentScanCode()) {
            veh->m_nScanCode = CWorld::GetCurrentScanCode();
            if (veh != FindPlayerVehicle() &&
                x1b < veh->m_matrix.pos.x && veh->m_matrix.pos.x < x2b &&
                y1b < veh->m_matrix.pos.y && veh->m_matrix.pos.y < y2b &&
                veh->m_bIsLawEnforcer) {
                u8 mission = veh->AutoPilot.m_nCarMission;
                if (mission == MISSION_RAMPLAYER_FARAWAY || mission == MISSION_RAMPLAYER_CLOSE ||
                    mission == MISSION_BLOCKPLAYER_FARAWAY || mission == MISSION_BLOCKPLAYER_CLOSE) {
                    veh->AutoPilot.m_nTempAction = TEMPACT_WAIT;
                    veh->AutoPilot.m_nTimeTempAction = m_snTimeInMilliseconds + 2000;
                    CColModel* colModel = CModelInfo::ms_modelInfoPtrs[veh->m_nModelIndex]->GetColModel();
                    bool hit = false;
                    for (s32 i = 0; i < (s32)colModel->m_nNumSpheres; i++) {
                        CColSphere& sphere = colModel->m_pSpheres[i];
                        f32 wx = veh->m_matrix.right.x * sphere.m_vecCenter.x +
                                  veh->m_matrix.up.x * sphere.m_vecCenter.y +
                                  veh->m_matrix.at.x * sphere.m_vecCenter.z +
                                  veh->m_matrix.pos.x;
                        f32 wy = veh->m_matrix.right.y * sphere.m_vecCenter.x +
                                  veh->m_matrix.up.y * sphere.m_vecCenter.y +
                                  veh->m_matrix.at.y * sphere.m_vecCenter.z +
                                  veh->m_matrix.pos.y;
                        f32 r = sphere.m_fRadius;
                        if (x1 < wx + r && wx - r < x2 && y1 < wy + r && wy - r < y2) {
                            hit = true;
                        }
                    }
                    if (hit) {
                        CVectorPad speed = veh->m_vecFrictionMoveSpeed;
                        bool clearX = ((x1 + x2) * 0.5f < veh->m_matrix.pos.x) ? (speed.x > 0.0f) : (speed.x < 0.0f);
                        if (!clearX) speed.x = 0.0f;
                        bool clearY = ((y1 + y2) * 0.5f < veh->m_matrix.pos.y) ? (speed.y > 0.0f) : (speed.y < 0.0f);
                        if (!clearY) speed.y = 0.0f;
                        veh->SetFrictionMoveSpeed(speed);
                    }
                }
            }
        }
    }
}

void CWorld_CallOffChaseForAreaSectorListPeds(f32 x1, f32 y1, f32 x2, f32 y2, f32, f32, f32, f32, CPtrListDoubleLink* list) {
    CPtrNodeDoubleLink* node = list->m_pNode;
    while (node != NULL) {
        CPed* ped = static_cast<CPed*>(node->pItem);
        node = node->pPrev;
        if (ped->m_nScanCode != (s16)CWorld::GetCurrentScanCode()) {
            ped->m_nScanCode = CWorld::GetCurrentScanCode();
            if (ped != static_cast<CPed*>(FindPlayerPed()) &&
                ped->m_leader != static_cast<CPed*>(FindPlayerPed()) &&
                x1 < ped->m_matrix.pos.x && ped->m_matrix.pos.x < x2 &&
                y1 < ped->m_matrix.pos.y && ped->m_matrix.pos.y < y2) {
                bool ok = (ped->m_pedInObjective == static_cast<CPed*>(FindPlayerPed()));
                if (!ok) {
                    CVehicle* veh = ped->m_carInObjective;
                    if (veh != NULL && veh == static_cast<CVehicle*>(FindPlayerVehicle())) {
                        ok = true;
                    }
                }
                if (ok) {
                    s32 pedState = ped->m_nPedState;
                    if (pedState != 0x3A && pedState != 0x39) {
                        s32 objective = ped->m_objective;
                        if (objective == 8 || objective == 0x12 || objective == 9) {
                            if (IsPedInControl(ped) == 0) {
                                ped->m_prevObjective = 0;
                                CPed_SetLastPedState(ped, 1);
                            } else {
                                if (ped->m_nPedType == 6) {
                                    CCopPed_ClearPursuit(ped);
                                } else {
                                    CPed_ResetPedState(ped);
                                }
                                SetPedObjective(ped, 0);
                            }
                        }
                    }
                }
            }
        }
    }
}

s32 CWorld_IsWanderPathClear(f32 maxZDiff, const CVector* p1, const CVector* p2, s32 maxSteps) {
    f32 z1 = p1->z;
    f32 z2 = p2->z;
    if (AbsF(z1 - z2) > maxZDiff) {
        return 0;
    }
    CVector c1;
    c1.x = p1->x;
    c1.y = p1->y;
    c1.z = (z2 < z1) ? z2 : z1;
    CVector c2;
    c2.x = p2->x;
    c2.y = p2->y;
    c2.z = c1.z;
    if (CWorld_GetIsLineOfSightClear(&c1, &c2, 1, 0, 0, 0, 0, 0, 0, 0) != 1) {
        return 0;
    }
    CVector diff;
    diff.x = p2->x - p1->x;
    diff.y = p2->y - p1->y;
    diff.z = p2->z - p1->z;
    f32 lenSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
    f32 len;
    __asm__("sqrt.s %0, %1" : "=f"(len) : "f"(lenSq));
    s32 nSteps = static_cast<s32>(FloorF(len));
    if (maxSteps < nSteps) {
        nSteps = maxSteps;
    }
    if (nSteps != 0) {
        if (lenSq <= 0.0f) {
            diff.x = 1.0f;
        } else {
            f32 invLen = 1.0f / len;
            diff.x *= invLen;
            diff.y *= invLen;
            diff.z *= invLen;
        }
        for (s32 step = 1; step < nSteps; step++) {
            f32 s = static_cast<f32>(step);
            CVector pos;
            pos.x = p1->x + diff.x * s;
            pos.y = p1->y + diff.y * s;
            pos.z = p1->z + diff.z * s;
            f32 level;
            if (CWaterLevel_GetWaterLevel(pos.x, pos.y, pos.z, &level, 0)) {
                CVector checkPos;
                checkPos.x = pos.x;
                checkPos.y = pos.y;
                checkPos.z = level;
                CColPoint colPoint;
                CEntity* ent = NULL;
                if (!CWorld_ProcessVerticalLine((p1->z < p2->z) ? p2->z : p1->z, &checkPos, &colPoint, &ent, 1, 0, 0, 0, 0, 0, NULL, 0)) {
                    return 0;
                }
            }
        }
        CEntity* ent = NULL;
        CColPoint colPoint;
        if (!CWorld_ProcessVerticalLine(p1->z - 5.0f, p1, &colPoint, &ent, 1, 0, 0, 0, 0, 0, NULL, 0)) {
            return 0;
        }
        f32 height = colPoint.m_vecPosition.z + 0.5f;
        for (s32 step = 1; step < nSteps; step++) {
            f32 s = static_cast<f32>(step);
            CVector checkPos;
            checkPos.x = p1->x + diff.x * s;
            checkPos.y = p1->y + diff.y * s;
            checkPos.z = height;
            if (!CWorld_ProcessVerticalLine(height - 2.0f, &checkPos, &colPoint, &ent, 1, 0, 0, 0, 0, 0, NULL, 0)) {
                return 0;
            }
            if (AbsF(colPoint.m_vecPosition.z - height) > 1.0f) {
                return 0;
            }
            height = colPoint.m_vecPosition.z + 0.5f;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_00198e30);
INCLUDE_ASM("asm/nonmatchings/world", FUN_001990e8);
INCLUDE_ASM("asm/nonmatchings/world", FUN_00199458);
INCLUDE_ASM("asm/nonmatchings/world", FUN_00199600);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CWorld_StopAllLawEnforcersInTheirTracks(void) {
    CPool* pool = CPools::GetVehiclePool();
    for (s32 i = pool->m_nSize - 1; i != -1; i--) {
        CVehicle* veh = static_cast<CVehicle*>(pool->GetSlotRaw(i, 0x8C0));
        if (veh != NULL && veh->m_bIsLawEnforcer) {
            veh->SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world", FUN_00199a20);
#endif

u32 FUN_00199b00(CEntity* entity) {
    if (entity->IsDummy()) {
        return 0;
    }
    if (CGarages_IsModelIndexADoor(entity->m_nModelIndex) != 0) {
        return 0;
    }
    return ((CObject*)entity)->m_bObjFlag27 ^ 1;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (switch jump-table diff only)
s32 CWorld_IsSpecialMissionCharacter(CEntity* entity) {
    CPed* ped = static_cast<CPed*>(entity);
    if (ped->CharCreatedBy != 2) {
        return 0;
    }
    s32 modelId = ped->m_nModelIndex;
    switch (modelId) {
    case 0x78: case 0x79: case 0x7A: case 0x7B: case 0x7C: case 0x7D:
    case 0x7F: case 0x80: case 0x81: case 0x82: case 0x83: case 0x84:
    case 0x86: case 0x87: case 0x88: case 0x89: case 0x8A: case 0x8B:
    case 0x8C: case 0x8D: case 0x8E: case 0x8F: case 0x90: case 0x91:
    case 0x92: case 0x93: case 0x94: case 0x95: case 0x97: case 0x99:
        return 1;
    default:
        return 0;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/world", FUN_00199b68);
#endif

#ifdef NON_MATCHING
u32 CWorld_GetCurrentPlayer(void) {
    return TheCamera_m_WideScreenOn;
}
#else
u32 FUN_00199bb8(void) {
    return TheCamera_m_WideScreenOn;
}
#endif

#ifdef NON_MATCHING
void CWorld_ClearPlayerData(s32 clearColModel, u32 playerMask) {
    if (playerMask == 0xFFFF && clearColModel != 0) {
        u8* player = gPlayers;
        s32 i = 0;
        do {
            i--;
            CColModel_Construct(player + 0x10);
            player += 0x190;
        } while (i != -1);
        CWorld::ms_listMovingEntityPtrs = NULL;
        for (s32 j = 0x1F; j != -1; j--) {}
        for (s32 j = 0x1F; j != -1; j--) {}
    }
}
#else
void FUN_00199bc8(s32 a0, u32 a1) {
    if (a1 == 0xFFFF && a0 != 0) {
        u8* player = gPlayers;
        s32 i = 0;
        do {
            i--;
            CColModel_Construct(player + 0x10);
            player += 0x190;
        } while (i != -1);
        D_004E4AA0 = NULL;
        for (s32 j = 0x1F; j != -1; j--) {}
        for (s32 j = 0x1F; j != -1; j--) {}
    }
}
#endif

#ifdef NON_MATCHING
void CWorld_ResetPlayerData(void) {
    CWorld_ClearPlayerData(1, 0xFFFF);
}
#else
void FUN_00199c80(void) {
    FUN_00199bc8(1, 0xFFFF);
}
#endif
