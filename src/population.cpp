#include "common.h"
#include "CPool.h"
#include "CVector.h"
#include "CMatrix.h"
#include "CPed.h"
#include "CObject.h"
#include "CDummyObject.h"
#include "CCamera.h"
#include "CCutsceneMgr.h"
#include "CTimer.h"
#include "CModelInfo.h"
#include "CCollision.h"
#include "CPlayerInfo.h"
#include "CTheZones.h"
#include "CPathFind.h"
#include "CGangs.h"
#include "CClock.h"
#include "CAutomobile.h"

static inline f32 sqrtf(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

extern "C" {
extern void* TheZones __asm__("D_00488C60");
extern s16 D_00488010;
struct PedZone {
    s16 group;
    u16 idx;
};
extern PedZone D_00741E40[];
extern f32 D_00487FF8;
extern u8 D_004CD3BA;
extern s32 CPopulation_m_AllRandomPedsThisType __asm__("D_00487FFC");
extern s32 D_004CD50C;
extern s32 D_004CD510;
extern s32 D_004CD514;
extern s32 D_004CD518;
extern s32 D_004CD51C;
extern s32 D_004CD520;
extern s32 D_004CD524;
extern s32 D_004CD528;
extern s32 D_004CD52C;
extern s32 D_004CD530;
extern s32 D_004CD534;
extern s32 D_004CD538;
extern s32 D_004CD53C;
extern s32 D_004CD540;
extern s32 D_004CD544;
extern s32 D_004CD548;
extern s32 D_004CD54C;
extern s32 D_004CD31C;
extern s32 D_004CD550;
extern s32 D_004CD328;
extern char D_004B21F8[];
extern char D_004B2200[];
extern char D_004B2208[];
extern char D_004B2210[];
extern char D_004B2218[];
extern char D_004B22B8[];
extern CCutsceneMgr* gGameState __asm__("D_0048F820");
extern f32 D_006F4CA0;
extern f32 Rain __asm__("D_004CD144");
extern s32 D_0051CFC0;
extern s32 D_00488014;
struct PedGroup {
    s32 m_nModels[16];
};
extern PedGroup D_00488014Groups[] __asm__("D_00488014");
extern s32 ms_numModelInfos __asm__("D_004CD10C");
extern u8* ms_modelInfoPtrs __asm__("D_00486518");
extern u8* ms_pObjectPool __asm__("D_00487AA4");
extern u8* gDummyPool __asm__("D_00487AAC");
extern u8* ms_pPedPool __asm__("D_00487A94");
extern u16 m_FrameCounter __asm__("D_004CD124");
extern u8 PlayerInFocus __asm__("D_004CD128");
extern u8* gpModelIndices __asm__("D_0048A040");
extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern f32 TheCamera_m_matrix_pos_x __asm__("D_006F4500");
extern f32 TheCamera_m_matrix_pos_y __asm__("D_006F4504");
extern f32 TheCamera_m_matrix_pos_z __asm__("D_006F4508");
extern u16 TheCamera_ActiveCam __asm__("D_006F4520");
extern u8 TheCamera_Cams[] __asm__("D_006F4540");
extern s32 D_006F45C4[];
extern s32 D_006F45C8[];
extern s32 D_006F45CC[];
extern u32 gpOutline1Tex __asm__("D_00489184");
extern u32 gpOutline2Tex __asm__("D_00489188");
extern u32 gpOutline3Tex __asm__("D_0048918C");
extern u8 D_0051CFB0;
extern s16 ms_nCurrentScanCode __asm__("D_00486468");
extern CColPoint D_0051C7B0[];
extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
extern s32 CGame_currArea __asm__("D_00489F7C");
extern s32 CCarCtrl_NumLawEnforcerCars __asm__("D_0048A970");
extern s32 CCarCtrl_NumRandomCars __asm__("D_0048A96C");
extern f32 CCarCtrl_CarDensityMultiplier __asm__("D_0048A968");
extern s32 D_0048A9A8;
extern s32 CCarCtrl_NumMissionCars __asm__("D_0048A974");
extern s32 CCarCtrl_NumParkedCars __asm__("D_0048A978");
extern s32 CCarCtrl_NumAmbulancesOnDuty __asm__("D_0048A980");
extern s32 CCarCtrl_NumFiretrucksOnDuty __asm__("D_0048A984");
extern s32 D_00488008;
extern s32 D_00488004;
extern f32 D_0048A67C;
extern u8 CGangs_Gang[] __asm__("D_006F3CA8");
extern u8 D_006F3CC0[];
extern u8 D_006F3CC2[];
extern u8 D_006F4F70[];
extern u8 ms_nGameClockHours __asm__("D_004CD148");
extern s32 D_00488000;
extern u8 D_006F3CB8[];
extern u8 D_006F3CBC[];
extern u8 D_006F3CB5[];
extern char D_004B2238[];
extern s32 D_0048A9AC;

s32 CTheZones_FindZoneByLabel(void* zones, const char* name, s32 type) __asm__("FUN_003675c0");
s32 CTheZones_FindNextZoneByLabel(void* zones, const char* name, s32 type) __asm__("FUN_00367710");
void* FUN_00368218(void* zones, u16 idx);
s32 FUN_00367528(void* zones, const CVector* pos, void* zone);
void ZeroMemory(void* dst, s32 val, s32 size) __asm__("FUN_0045cfb8");
void CGameState_Alloc(void) __asm__("FUN_00472cf8");
u32 GetRandomNumber(void) __asm__("FUN_00408058");
f32 RandFloat01(void) __asm__("FUN_004080b8");
s64 Mul64(u64 val, s32 range) __asm__("FUN_00443bc8");
void DPRINT(const char* msg) __asm__("FUN_00473dc8");
CVehicle* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
s32 FUN_00365aa0(s16 gangId);
f32* FindPlayerCentreOfWorldForPlayer(s32 playerIdx);
s32 FUN_00131708(CObject* obj);
void FUN_0018fa50(s32 ent, s32 type);
s32 CEntity_GetIsOnScreen(s32 ent) __asm__("FUN_003c4318");
s32 IsPedPlayer(s32 ped) __asm__("FUN_0020c310");
s32 FUN_001ffa80(CPed* ped);
s32 IsPedInVehicle(CPed* ped) __asm__("FUN_00219d50");
s32 CDarkel_FrenzyOnGoing(void) __asm__("FUN_002a9e08");
s32 CVisibilityPlugins_GetClumpAlpha(RwObject* obj) __asm__("FUN_0036ed68");
f32 GameCos(f32 x) __asm__("FUN_0044a0e0");
f32 GameSin(f32 x) __asm__("FUN_0044a2d0");
void CShadows_AddPermanentShadow(f32, f32, f32, f32, f32, f32, s32, u32, void*, s32, s32, s32, s32, s32) __asm__("FUN_003898e8");
s32 FUN_004793e8(void* pool);
void* CObject_Alloc(u32 size) __asm__("FUN_00131380");
CObject* FUN_00130fe8(void* mem, CDummyObject* dummy);
void FUN_0018f8f8(s32 ent);
void CWorld_Remove(CEntity* ent, s32 type) __asm__("FUN_0018fa50");
void CWorld_Add(CEntity* ent) __asm__("FUN_0018f8f8");
s32 CWorld_FindObjectsKindaColliding(const CVectorPad* pos, f32 radius, s32 check2DOnly,
                                     s16* nCollidingEntities, s32 maxEntities, CEntity** entities,
                                     s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies) __asm__("FUN_00195380");
void FUN_00356288(f32, f32, f32, s32);
void CPhysical_AddToMovingList(s32 ent) __asm__("FUN_00347c28");
void* FUN_003a63a0(u32 size);
CDummyObject* FUN_00102ba8(void* mem, CObject* obj);
void UpdateRwFrame(s32 ent) __asm__("FUN_003c3208");
void FUN_00195380(f32, const CVector*, s32, s16*, s16, void*, s32, s32, s32, s32, s32);
CSector* CWorld_GetSector(s32 x, s32 y) __asm__("FUN_00472698");
s32 FUN_003c4170(f32 radius, s32 ent, void* pos);
s32 CCollision_ProcessColModels(const CMatrix* matA, CColModel* modelA, const CMatrix* matB, CColModel* modelB,
                                CColPoint* colPoints, CColPoint* linePoints, f32* lineDists) __asm__("FUN_002b8ed0");
void SetPedState(s32 ped, s32 obj) __asm__("FUN_00219340");
void FUN_001248d8(CPedHostInfo* hostInfo, s32, CPed* ped, s32);
void FUN_0017aca8(CPedPathFindData* pathFind);
s32 CWorld_ProcessVerticalLine(f32 z, const CVector* pos, CColPoint* colPoint, CEntity** entity, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 seeThrough, CStoredCollPoly* poly, s32 ignore) __asm__("FUN_001921a0");
s32 GetMainHeap(void) __asm__("FUN_002bb658");
u32 CSimpleAllocator_GetFreeSpace(s32) __asm__("FUN_002bc1a8");
void CTheZones_GetZoneInfoForTimeOfDay(void* zones, const CVector* pos, void* zoneInfo) __asm__("FUN_00368260");
s32 FindPlayerPed(void) __asm__("FUN_0024a430");
s32 CTheScripts_IsPlayerOnAMission(void) __asm__("FUN_00255da8");
s32 GeneratePedCreationCoors(f32, f32, f32, f32, CPathFind*, CVector*, s32, CVector*, s32*, s32*, void*, s32) __asm__("FUN_00268048");
s32 CTheZones_FindInfoZoneForPosition(void* zones, const CVector* pos) __asm__("FUN_00367bb0");
void AddPathNodeLaneOffset(CPathNode*, CPathNode*, u32, f32*, f32*) __asm__("FUN_0026b510");
s32 GetWeaponInfoForType(s32 weaponType) __asm__("FUN_00407120");
s32 GetPlayerDataSubB0(s32 ped) __asm__("FUN_0023adf0");
void CompactNearbyPedGrid(s32, s32) __asm__("FUN_002ec698");
void FUN_00479418(void*, s32);
s32 CStreaming_HasModelLoaded(s32 model) __asm__("FUN_003cba78");
s32 FUN_00406e18(f32 radius, const CVector* pos, s32 maxCount, void* out);
f32 CWorld_FindGroundZFor3DCoord(f32 x, f32 y, f32 z, s32* found) __asm__("FUN_001967f8");
s32 CCamera_IsSphereVisible(f32, void*, const CVector*, void*) __asm__("FUN_003816f8");
void CPed_SetWaitState(s32, s32, s32, s32, s32) __asm__("FUN_0020ed50");
void CPed_SetWanderPath(s32, s8) __asm__("FUN_00206568");
s32 CWorld_GetIsLineOfSightClear(const CVector*, const CVector*, s32, s32, s32, s32, s32, s32) __asm__("FUN_0018fc88");
void FUN_00211868(s32, s32);
void CVisibilityPlugins_SetClumpAlpha(u32, s32) __asm__("FUN_0036ed60");
void* AllocFromPool(s32 size) __asm__("FUN_001eec40");
CPed* InitSpecialEntity(void* mem, s32 pedType, s32 model) __asm__("FUN_002d85c8");
void CPlaceable_SetPosn(f32, f32, f32, CEntity* entity) __asm__("FUN_00472688");
void GiveDelayedWeapon(CPed* ped, s32 weapon, s32 delay) __asm__("FUN_001ffe68");
CPed* ConstructCopPed(void* mem, s32 model, s32 copType) __asm__("FUN_00324d08");
void CPed_SetWeaponSlot(CPed* ped, s32 weaponSlot) __asm__("FUN_00200168");
CPed* FUN_00408f90(void* mem, s32 pedType);
void CPed_SetDie(f32, s32, CPed* ped, s32, s32) __asm__("FUN_0020a3b8");
void CEntity_RegisterReference(CEntity* entity, CEntity** reference) __asm__("FUN_0036d480");
void FindPlayerCoors(CVector* out) __asm__("FUN_0024a150");
s32 FUN_003e9498(CVehicle* car, s32 model);
s32 FUN_003e9540(CVehicle* car, s32 model);
void CPed_RemoveWeaponModel(CPed* ped, s32 model) __asm__("FUN_001ffc90");
void SetPedObjective(s32 ped, s32) __asm__("FUN_003bb4e0");
s32 FUN_00365828(s32 pedType);
void SetPedObjectiveWithTarget(s32 ped, s32, s32) __asm__("FUN_003bb670");
void PedAI_SetFormationType(s32 ped, s32) __asm__("FUN_0040f7c0");
void FUN_0040f810(CVector*, s32 ped);
s32 IsPedTypeBodyguard(s32 pedType) __asm__("FUN_00219a68");
f32 CVectorAtan2(f32 dx, f32 dy) __asm__("FUN_0044a648");
void SetChat(s32, s32, s32) __asm__("FUN_0020aab0");
void CPlaceable_SetHeading(f32, s32) __asm__("FUN_003a60c8");

#ifdef NON_MATCHING
void CPopulation_RegisterZoneGroup(const char* zoneName, s32 groupId) __asm__("FUN_002afb60");
void* CPopulation_FindZoneInGroup(const CVector* pos, s32 groupId) __asm__("FUN_002afc20");
#else
void FUN_002afb60(const char* name, s32 group);
void* FUN_002afc20(const CVector* pos, s32 group);
#endif
void CPopulation_Initialise(void) __asm__("FUN_002afce8");
void CPopulation_Update(s32 addPeds) __asm__("FUN_002afe80");
void CPopulation_GeneratePedsAtStartOfGame(void) __asm__("FUN_002b0070");
void CPopulation_ManagePopulation(void) __asm__("FUN_002b0200");
void CPopulation_RemovePedsIfThePoolGetsFull(void) __asm__("FUN_002b0c00");
void CPopulation_ConvertAllObjectsToDummyObjects(void) __asm__("FUN_002b0da8");
void CPopulation_ConvertToRealObject(CDummyObject* dummy) __asm__("FUN_002b0e78");
void CPopulation_ConvertToDummyObject(CObject* obj) __asm__("FUN_002b1070");
s32 CPopulation_TestRoomForDummyObject(CObject* obj) __asm__("FUN_002b12f8");
s32 CPopulation_TestSafeForRealObject(CDummyObject* dummy) __asm__("FUN_002b1388");
s32 CPopulation_AddToPopulation(f32 minDist, f32 maxDist, f32 minDistOffScreen, f32 maxDistOffScreen) __asm__("FUN_002b17a8");
s32 CPopulation_AddPed(s32 pedType, s32 modelOrCopType, const CVector* pos, s32 modifier, s32) __asm__("FUN_002b2908");
CPed* CPopulation_AddDeadPedInFrontOfCar(const CVector* pos, CVehicle* pCulprit) __asm__("FUN_002b3020");
void CPopulation_RemovePed(s32 ped) __asm__("FUN_002b33a0");
#ifdef NON_MATCHING
s32 CPopulation_ChoosePolicePedOccupation(void) __asm__("FUN_002b3590");
#else
s32 FUN_002b3590(void);
#endif
s32 CPopulation_ChooseCivilianOccupation(s32 group) __asm__("FUN_002b35b0");
#ifdef NON_MATCHING
s32 CPopulation_ChooseNextCivilianOccupation(s32 group) __asm__("FUN_002b36c0");
#else
s32 FUN_002b36c0(s32 group);
#endif
void CPopulation_ChooseCivilianCoupleOccupations(s32 group, s32* man, s32* woman) __asm__("FUN_002b37c8");
#ifdef NON_MATCHING
s32 CPopulation_IsValidCoupleMan(s32 model) __asm__("FUN_002b3a08");
s32 CPopulation_IsValidCoupleWoman(s32 model) __asm__("FUN_002b3ad8");
#else
s32 FUN_002b3a08(s32 model);
s32 FUN_002b3ad8(s32 model);
#endif
#ifdef NON_MATCHING
s32 CPopulation_IsSecurityPedType(s32 pedType) __asm__("FUN_002b3b90");
#else
s32 FUN_002b3b90(s32 pedType);
#endif
s32 CPopulation_IsSkateable(const CVector* pos) __asm__("FUN_002b3ba0");
#ifdef NON_MATCHING
s32 CPopulation_IsSurfaceSkateable(u8 surfaceType) __asm__("FUN_002b3c60");
s32 CPopulation_ChooseSecurityPedOccupation(s16 gangId) __asm__("FUN_002b3c80");
#else
s32 FUN_002b3c60(u8 surfaceType);
s32 FUN_002b3c80(s16 gangId);
#endif
CPed* CPopulation_AddPedInCar(CVehicle* car, bool isDriver) __asm__("FUN_002b3ca0");
#ifdef NON_MATCHING
s32 CPopulation_CanGeneratePeds(void) __asm__("FUN_002b4208");
#else
s32 FUN_002b4208(void);
#endif
void CPopulation_UpdatePedCount(s32 pedType, bool decrease) __asm__("FUN_002b4210");
f32 CPopulation_PedCreationDistMultiplier(void) __asm__("FUN_002b44c8");
#ifdef NON_MATCHING
bool CPopulation_IsSunbather(s32 model) __asm__("FUN_002b4588");
bool CPopulation_IsSkate(s32 model) __asm__("FUN_002b4590");
bool CPopulation_IsSpecialDriverModel(s32 model) __asm__("FUN_002b4598");
#else
s32 FUN_002b4588(s32 model);
s32 FUN_002b4590(s32 model);
s32 FUN_002b4598(s32 model);
#endif
s32 CPopulation_ComputeRandomisedGangSize(void) __asm__("FUN_002b45c8");
void CPopulation_PlaceGangMembers(s32 pedType, s32 pedAmount, const CVector& coors) __asm__("FUN_002b4600");
void CPopulation_PlaceGangMembersInFormation(s32 pedType, s32 pedAmount, const CVector& coors) __asm__("FUN_002b4680");
void CPopulation_PlaceGangMembersInCircle(s32 pedType, s32 pedAmount, const CVector& coors) __asm__("FUN_002b4bc0");
void CPopulation_PlaceMallPedsAsStationaryGroup(const CVector& coors, s32 group) __asm__("FUN_002b52e8");
void CPopulation_PlaceCouple(s32 manType, s32 manModel, s32 womanType, s32 womanModel, const CVector& coors) __asm__("FUN_002b5990");
}

#ifdef NON_MATCHING
void CPopulation_RegisterZoneGroup(const char* zoneName, s32 groupId) {
    s32 zoneIdx = CTheZones_FindZoneByLabel(TheZones, zoneName, 2);
    while (zoneIdx >= 0) {
        D_00741E40[D_00488010].group = static_cast<s16>(groupId);
        D_00741E40[D_00488010].idx = static_cast<s16>(zoneIdx);
        D_00488010++;
        zoneIdx = CTheZones_FindNextZoneByLabel(TheZones, zoneName, 2);
    }
}

void* CPopulation_FindZoneInGroup(const CVector* pos, s32 groupId) {
    for (s32 i = 0; i < D_00488010; i++) {
        if (D_00741E40[i].group == groupId) {
            void* zone = FUN_00368218(TheZones, D_00741E40[i].idx);
            if (FUN_00367528(TheZones, pos, zone) != 0) {
                return zone;
            }
        }
    }
    return NULL;
}
#else
void FUN_002afb60(const char* name, s32 group) {
    s32 idx = CTheZones_FindZoneByLabel(TheZones, name, 2);
    while (idx >= 0) {
        D_00741E40[D_00488010].group = (s16)group;
        D_00741E40[D_00488010].idx = (s16)idx;
        D_00488010++;
        idx = CTheZones_FindNextZoneByLabel(TheZones, name, 2);
    }
}

void* FUN_002afc20(const CVector* pos, s32 group) {
    for (s32 i = 0; i < D_00488010; i++) {
        if (D_00741E40[i].group == group) {
            void* zone = FUN_00368218(TheZones, D_00741E40[i].idx);
            if (FUN_00367528(TheZones, pos, zone) != 0) {
                return zone;
            }
        }
    }
    return NULL;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CPopulation_Initialise(void) {
    D_00487FF8 = 1.0f;
    D_004CD3BA = 2;
    CPopulation_m_AllRandomPedsThisType = -1;
    D_004CD50C = 0;
    D_004CD510 = 0;
    D_004CD514 = 0;
    D_004CD518 = 0;
    D_004CD51C = 0;
    D_004CD520 = 0;
    D_004CD524 = 0;
    D_004CD528 = 0;
    D_004CD52C = 0;
    D_004CD530 = 0;
    D_004CD534 = 0;
    D_004CD538 = 0;
    D_004CD53C = 0;
    D_004CD540 = 0;
    D_004CD544 = 0;
    D_004CD548 = 0;
    D_004CD54C = 0;
    D_004CD31C = 0;
    D_004CD550 = 0;
    D_004CD328 = 0;
    ZeroMemory(D_00741E40, 0, 0x60);
    D_00488010 = 0;
    CPopulation_RegisterZoneGroup(D_004B21F8, 0);
    CPopulation_RegisterZoneGroup(D_004B2200, 0);
    CPopulation_RegisterZoneGroup(D_004B2208, 0);
    CPopulation_RegisterZoneGroup(D_004B2210, 1);
    CPopulation_RegisterZoneGroup(D_004B2218, 2);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/population", FUN_002afce8);
#endif

INCLUDE_ASM("asm/nonmatchings/population", func_002AFE78);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CPopulation_Update(s32 addPeds) {
    CPopulation_CanGeneratePeds();
    CPopulation_ManagePopulation();
    CPopulation_RemovePedsIfThePoolGetsFull();
    if (D_004CD3BA != 0) {
        D_004CD3BA--;
        if (D_004CD3BA == 0) {
            CPopulation_GeneratePedsAtStartOfGame();
        }
    } else {
        D_004CD528 = D_004CD50C + D_004CD510;
        D_004CD52C = D_004CD51C + D_004CD520 + D_004CD524 + D_004CD534 + D_004CD538 + D_004CD53C + D_004CD540 + D_004CD544 + D_004CD548;
        D_004CD550 = D_004CD528 + D_004CD52C + D_004CD514 + D_004CD518 + D_004CD54C - D_004CD31C;
        if (gGameState == NULL) {
            CGameState_Alloc();
        }
        if (gGameState->m_bLoaded == 0 && addPeds != 0) {
            f32 minD = CPopulation_PedCreationDistMultiplier() * 35.0f * TheCamera.GenerationDistMultiplier;
            f32 maxD = CPopulation_PedCreationDistMultiplier() * 60.0f * TheCamera.GenerationDistMultiplier;
            f32 minOff = CPopulation_PedCreationDistMultiplier() * 20.0f - 10.0f;
            f32 maxOff = CPopulation_PedCreationDistMultiplier() * 20.0f;
            CPopulation_AddToPopulation(minD, maxD, minOff, maxOff);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002afe80);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CPopulation_GeneratePedsAtStartOfGame(void) {
    for (s16 i = 0; i < 100; i++) {
        D_004CD528 = D_004CD50C + D_004CD510;
        D_004CD52C = D_004CD51C + D_004CD520 + D_004CD524 + D_004CD534 + D_004CD538 + D_004CD53C + D_004CD540 + D_004CD544 + D_004CD548;
        D_004CD550 = D_004CD528 + D_004CD52C + D_004CD514 + D_004CD518 + D_004CD54C - D_004CD31C;
        f32 minD = 10.0f;
        f32 maxD = CPopulation_PedCreationDistMultiplier() * 60.0f;
        f32 maxOff = CPopulation_PedCreationDistMultiplier() * 60.0f;
        CPopulation_AddToPopulation(minD, maxD, minD, maxOff);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b0070);
#endif

#ifdef NON_MATCHING
struct CPopulationModelIndices {
    u8 m_pad00[0x44];
    u16 m_nRoadworkBarrier1; // 0x44
    u8 m_pad46[0x7C];        // 0x46..0xC1
    u16 m_nBuoyModel1;       // 0xC2
    u16 m_nBuoyModel2;       // 0xC4
    u16 m_nBuoyModel3;       // 0xC6
    u16 m_nBuoyModel4;       // 0xC8
    u16 m_nBuoyModel5;       // 0xCA
    u16 m_nBuoyModel6;       // 0xCC
    u8 m_padCE[0x26];        // 0xCE..0xF3
    u16 m_nBeachball;        // 0xF4
};

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CPopulation_ManagePopulation(void) {
    CPool* objPool = CPools::GetObjectPool();
    CPool* dummyPool = reinterpret_cast<CPool*>(gDummyPool);
    CPool* pedPool = CPools::GetPedPool();
    const CPopulationModelIndices* modelIndices = reinterpret_cast<const CPopulationModelIndices*>(gpModelIndices);
    u32 slice = CTimer::GetFrameCounter() & 0x1F;
    const CVectorPad& playerCentre = *reinterpret_cast<const CVectorPad*>(FindPlayerCentreOfWorldForPlayer(PlayerInFocus));
    f32 cx = playerCentre.x;
    f32 cy = playerCentre.y;
    f32 cz = playerCentre.z;

    s32 objSize = objPool->GetSize();
    s32 objStart = (s32)(slice * objSize) / 32;
    s32 objEnd = (s32)((slice + 1) * objSize) / 32;
    for (s32 i = objStart; i < objEnd; i++) {
        CObject* obj = objPool->GetSlot<CObject>(i);
        if (obj != NULL && obj->CanBeDeleted()) {
            f32 dx = obj->GetPosition().x - cx;
            f32 dy = obj->GetPosition().y - cy;
            f32 dz = obj->GetPosition().z - cz;
            f32 dist = sqrtf(dx * dx + dy * dy + dz * dz);
            const CVectorPad& objOrigin = obj->m_objectPlaceable.m_matrix.pos;
            f32 ddx = objOrigin.x - cx;
            f32 ddy = objOrigin.y - cy;
            f32 ddz = objOrigin.z - cz;
            f32 dummyDist = sqrtf(ddx * ddx + ddy * ddy + ddz * ddz);
            if (obj->ObjectCreatedBy == TEMP_OBJECT) {
                s16 mi = obj->m_nModelIndex;
                if (mi == modelIndices->m_nRoadworkBarrier1 ||
                    (mi == modelIndices->m_nBeachball &&
                     !((s32 (*)(CEntity*))((void**)obj->m_vtable)[5])(obj))) {
                    if (dist > 120.0f) {
                        FUN_0018fa50(reinterpret_cast<s32>(obj), 1);
                        if (obj != NULL) {
                            obj->DestroyEntity(3);
                        }
                    }
                } else if (dist > 51.0f ||
                           (dist > 20.0f && !obj->GetIsOnScreen()) ||
                           obj->m_nEndOfLifeTime < CTimer::GetTimeInMilliseconds()) {
                    FUN_0018fa50(reinterpret_cast<s32>(obj), 1);
                    if (obj != NULL) {
                        obj->DestroyEntity(3);
                    }
                }
            } else if (dist > 80.0f && dummyDist > 80.0f && obj->ObjectCreatedBy != CUTSCENE_OBJECT && CPopulation_TestRoomForDummyObject(obj)) {
                CPopulation_ConvertToDummyObject(obj);
            }
        }
    }

    s32 dummySize = dummyPool->GetSize();
    s32 dummyStart = (s32)(slice * dummySize) / 32;
    s32 dummyEnd = (s32)((slice + 1) * dummySize) / 32;
    for (s32 i = dummyStart; i < dummyEnd; i++) {
        CDummyObject* dummy = dummyPool->GetSlot<CDummyObject>(i);
        if (dummy != NULL) {
            f32 dx = dummy->GetPosition().x - cx;
            f32 dy = dummy->GetPosition().y - cy;
            f32 dz = dummy->GetPosition().z - cz;
            if (sqrtf(dx * dx + dy * dy + dz * dz) < 80.0f) {
                CPopulation_ConvertToRealObject(dummy);
            }
        }
    }

    s32 pedSize = pedPool->GetSize();
    for (s32 i = pedSize - 1; i >= 0; i--) {
        CPed* ped = pedPool->GetSlot<CPed>(i);
        if (ped != NULL && !ped->IsPlayer() && FUN_001ffa80(ped) && !ped->IsInVehicle()) {
            s32 age = (s32)(CTimer::GetTimeInMilliseconds() - ped->m_nDeathTime);
            if (ped->m_nPedState == 0x3A) {
                if (age > 30000) {
                    ped->bFadeOut = true;
                } else if (CDarkel_FrenzyOnGoing() && age > 15000) {
                    ped->bFadeOut = true;
                }
            }
            if (!ped->bFadeOut || CVisibilityPlugins_GetClumpAlpha(ped->m_pRwObject)) {
                f32 dx = ped->GetPosition().x - cx;
                f32 dy = ped->GetPosition().y - cy;
                f32 dist = sqrtf(dx * dx + dy * dy);
                bool remove = false;
                if (ped->m_nPedType >= 7 && ped->m_nPedType <= 0xF) {
                    dist -= 30.0f;
                } else if (ped->bDeadPedInFrontOfCar && ped->m_pCulprit != NULL) {
                    dist = 0.0f;
                }
                f32 m1 = CPopulation_PedCreationDistMultiplier();
                if (dist > TheCamera.GenerationDistMultiplier * m1 * 65.0f ||
                    (!ped->bCullExtraFarAway && dist > CPopulation_PedCreationDistMultiplier() * TheCamera.GenerationDistMultiplier * 51.0f)) {
                    remove = true;
                } else if (dist <= CPopulation_PedCreationDistMultiplier() * 20.0f) {
                    ped->m_nTimer4EC = (ped->m_nPedType == 6) ? (CTimer::GetTimeInMilliseconds() + 10000) : (CTimer::GetTimeInMilliseconds() + 4000);
                } else if (ped->m_nTimer4EC < CTimer::GetTimeInMilliseconds() && !ped->GetIsOnScreen()) {
                    const CCam& cam = TheCamera.Cams[TheCamera.ActiveCam];
                    s16 camMode = cam.Mode;
                    if (camMode != CCam::MODE_SNIPER && camMode != CCam::MODE_SNIPER_RUNABOUT &&
                        camMode != CCam::MODE_CAMERA && camMode != 0x2F &&
                        cam.LookingLeft == 0 && cam.LookingRight == 0 && cam.LookingBehind == 0) {
                        remove = true;
                    }
                }
                if (ped->m_bFlag32) {
                    remove = false;
                }
                if (remove) {
                    if (ped->m_nPedState == 0x3A && !ped->bFadeOut) {
                        CVector pos;
                        pos.x = ped->GetPosition().x;
                        pos.y = ped->GetPosition().y;
                        pos.z = ped->GetPosition().z;
                        f32 angle = (f32)(u8)GetRandomNumber() * 0.02453125f;
                        u32 r = (GetRandomNumber() & 0xFFFF) % 3;
                        if (r == 0) {
                            CShadows_AddPermanentShadow(GameCos(angle) * 0.9f, GameSin(angle) * 0.9f, GameSin(angle) * 0.9f, GameCos(angle) * -0.9f, 4.0f, 1.0f, 1, gpOutline1Tex, &pos, 0xFF, 0xFF, 0xFF, 0xFF, 40000);
                        } else if (r == 1) {
                            CShadows_AddPermanentShadow(GameCos(angle) * 0.9f, GameSin(angle) * 0.9f, GameSin(angle) * 0.9f, GameCos(angle) * -0.9f, 4.0f, 1.0f, 1, gpOutline2Tex, &pos, 0xFF, 0xFF, 0xFF, 0xFF, 40000);
                        } else if (r == 2) {
                            CShadows_AddPermanentShadow(GameCos(angle) * 0.9f, GameSin(angle) * 0.9f, GameSin(angle) * 0.9f, GameCos(angle) * -0.9f, 4.0f, 1.0f, 1, gpOutline3Tex, &pos, 0xFF, 0xFF, 0xFF, 0xFF, 40000);
                        }
                    }
                    if (ped->m_nModelIndex == -1 || !ped->GetIsOnScreen()) {
                        CPopulation_RemovePed(reinterpret_cast<s32>(ped));
                    } else {
                        ped->bFadeOut = true;
                    }
                }
            } else {
                CPopulation_RemovePed(reinterpret_cast<s32>(ped));
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b0200);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CPopulation_RemovePedsIfThePoolGetsFull(void) {
    CPool* pedPool = CPools::GetPedPool();
    if ((CTimer::GetFrameCounter() & 7) == 4 && FUN_004793e8(pedPool) < 8) {
        f32 maxDist = 10000000.0f;
        CPed* pedToRemove = NULL;
        const CVectorPad& cameraPos = TheCamera.GetPosition();
        for (s32 i = pedPool->GetSize() - 1; i >= 0; i--) {
            CPed* ped = pedPool->GetSlot<CPed>(i);
            if (ped != NULL && FUN_001ffa80(ped)) {
                f32 dx = cameraPos.x - ped->GetPosition().x;
                f32 dy = cameraPos.y - ped->GetPosition().y;
                f32 dz = cameraPos.z - ped->GetPosition().z;
                f32 d = sqrtf(dx * dx + dy * dy + dz * dz);
                if (d < maxDist) {
                    maxDist = d;
                    pedToRemove = ped;
                }
            }
        }
        if (pedToRemove != NULL) {
            FUN_0018fa50(reinterpret_cast<s32>(pedToRemove), 1);
            pedToRemove->DestroyEntity(3);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b0c00);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CPopulation_ConvertAllObjectsToDummyObjects(void) {
    CPool* objectPool = CPools::GetObjectPool();
    for (s32 i = objectPool->GetSize() - 1; i != -1; i--) {
        CObject* obj = objectPool->GetSlot<CObject>(i);
        if (obj != NULL && obj->CanBeDeleted()) {
            CPopulation_ConvertToDummyObject(obj);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b0da8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CPopulation_ConvertToRealObject(CDummyObject* dummy) {
    if (CPopulation_TestSafeForRealObject(dummy)) {
        void* mem = CObject_Alloc(0x1F0);
        CObject* obj = FUN_00130fe8(mem, dummy);
        if (obj != NULL) {
            CWorld_Remove(dummy, 2);
            if (dummy != NULL) {
                dummy->DestroyEntity(3);
            }
            CWorld_Add(obj);

            CSimpleModelInfo* modelInfo = static_cast<CSimpleModelInfo*>(CModelInfo::GetModelInfo(obj->m_nModelIndex));
            bool isGlass = false;
            if (modelInfo->m_type == 1 || modelInfo->m_type == 3) {
                if ((modelInfo->m_flags & 0x2000) != 0) {
                    isGlass = true;
                } else if ((modelInfo->m_flags & 0x4000) != 0) {
                    isGlass = true;
                }
            }
            if (isGlass) {
                CSimpleModelInfo* modelInfo2 = static_cast<CSimpleModelInfo*>(CModelInfo::GetModelInfo(obj->m_nModelIndex));
                if ((modelInfo2->m_flags & 0x4000) == 0) {
                    obj->m_bIsVisible = false;
                    return;
                }
            }

            const CPopulationModelIndices* modelIndices = reinterpret_cast<const CPopulationModelIndices*>(gpModelIndices);
            s16 modelIndex = obj->m_nModelIndex;
            bool isBuoy = (modelIndex == modelIndices->m_nBuoyModel1 ||
                           modelIndex == modelIndices->m_nBuoyModel2 ||
                           modelIndex == modelIndices->m_nBuoyModel3 ||
                           modelIndex == modelIndices->m_nBuoyModel4 ||
                           modelIndex == modelIndices->m_nBuoyModel5 ||
                           modelIndex == modelIndices->m_nBuoyModel6);
            if (isBuoy) {
                obj->SetIsStatic(false);
                obj->SetFrictionMoveSpeed(0.0f, 0.0f, -0.001f);
                obj->m_bTouchingWater = true;
                obj->AddToMovingList();
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b0e78);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CPopulation_ConvertToDummyObject(CObject* obj) {
    void* mem = FUN_003a63a0(0x60);
    CDummyObject* dummy = FUN_00102ba8(mem, obj);
    dummy->m_matrix = obj->m_objectPlaceable.m_matrix;
    dummy->UpdateRW();
    dummy->UpdateRW();
    dummy->UpdateRwFrame();

    CSimpleModelInfo* modelInfo = static_cast<CSimpleModelInfo*>(CModelInfo::GetModelInfo(obj->m_nModelIndex));
    bool isGlass = false;
    if (modelInfo->m_type == 1 || modelInfo->m_type == 3) {
        if ((modelInfo->m_flags & 0x2000) != 0) {
            isGlass = true;
        } else if ((modelInfo->m_flags & 0x4000) != 0) {
            isGlass = true;
        }
    }
    if (isGlass) {
        CSimpleModelInfo* modelInfo2 = static_cast<CSimpleModelInfo*>(CModelInfo::GetModelInfo(obj->m_nModelIndex));
        if ((modelInfo2->m_flags & 0x4000) == 0) {
            dummy->m_bIsVisible = false;
        }
    }

    CWorld_Remove(obj, 2);
    if (obj != NULL) {
        obj->DestroyEntity(3);
    }
    CWorld_Add(dummy);
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b1070);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CPopulation_TestRoomForDummyObject(CObject* obj) {
    CVectorPad pos = obj->m_objectPlaceable.m_matrix.pos;
    s16 count;
    f32 radius = CModelInfo::ms_modelInfoPtrs[obj->m_nModelIndex]->GetColModel()->m_boundSphere.m_fRadius;
    CWorld_FindObjectsKindaColliding(&pos, radius, 0, &count, 2, NULL, 0, 1, 1, 0, 0);
    return count == 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b12f8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CPopulation_TestSafeForRealObject(CDummyObject* dummy) {
    CColModel* col = CModelInfo::ms_modelInfoPtrs[dummy->m_nModelIndex]->GetColModel();
    f32 radius = col->m_boundSphere.m_fRadius;

    const CMatrix& mat = dummy->m_matrix;
    const CSphere& sphere = col->m_boundSphere;
    CVectorPad center;
    center.x = mat.right.x * sphere.m_vecCenter.x + mat.up.x * sphere.m_vecCenter.y + mat.at.x * sphere.m_vecCenter.z + mat.pos.x;
    center.y = mat.right.y * sphere.m_vecCenter.x + mat.up.y * sphere.m_vecCenter.y + mat.at.y * sphere.m_vecCenter.z + mat.pos.y;
    center.z = mat.right.z * sphere.m_vecCenter.x + mat.up.z * sphere.m_vecCenter.y + mat.at.z * sphere.m_vecCenter.z + mat.pos.z;

    const CVectorPad& pos = dummy->GetPosition();
    s32 x1 = (s32)((pos.x - radius) * 0.0125f + 30.0f);
    s32 x2 = (s32)((pos.x + radius) * 0.0125f + 30.0f);
    s32 y1 = (s32)((pos.y - radius) * 0.0125f + 25.0f);
    s32 y2 = (s32)((pos.y + radius) * 0.0125f + 25.0f);
    if (x1 > 49) x1 = 49;
    if (x2 > 49) x2 = 49;
    if (y1 > 49) y1 = 49;
    if (y2 > 49) y2 = 49;
    if (x1 < 0) x1 = 0;
    if (x2 < 0) x2 = 0;
    if (y1 < 0) y1 = 0;
    if (y2 < 0) y2 = 0;
    if (x2 > 50) x2 = 50;
    if (y2 > 50) y2 = 50;

    if (D_0051CFB0 == 0) {
        for (s32 i = 30; i >= 0; i--) {}
        D_0051CFB0 = 1;
    }

    for (s32 y = y1; y <= y2; y++) {
        for (s32 x = x1; x <= x2; x++) {
            CSector* sector = CWorld_GetSector(x, y);
            for (CPtrNodeDoubleLink* node = sector->m_vehicles.m_pNode; node != NULL; node = node->pPrev) {
                CEntity* ent = static_cast<CEntity*>(node->pItem);
                if (ent->m_nScanCode != ms_nCurrentScanCode && ent->GetIsTouching(center, radius)) {
                    ent->m_nScanCode = ms_nCurrentScanCode;
                    CColModel* entCol = CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex]->GetColModel();
                    if (CCollision_ProcessColModels(&dummy->m_matrix, col, &ent->m_matrix, entCol, D_0051C7B0, NULL, NULL) > 0) {
                        return 0;
                    }
                }
            }
            for (CPtrNodeDoubleLink* node = sector->m_vehiclesOverlap.m_pNode; node != NULL; node = node->pPrev) {
                CEntity* ent = static_cast<CEntity*>(node->pItem);
                if (ent->m_nScanCode != ms_nCurrentScanCode && ent->GetIsTouching(center, radius)) {
                    ent->m_nScanCode = ms_nCurrentScanCode;
                    CColModel* entCol = CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex]->GetColModel();
                    if (CCollision_ProcessColModels(&dummy->m_matrix, col, &ent->m_matrix, entCol, D_0051C7B0, NULL, NULL) > 0) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b1388);
#endif

#ifdef NON_MATCHING
struct CEntityScannerEntry {
    CPed* m_pPed;       // 0x00
    u8 m_pad04[0x3C];   // 0x04..0x3F
};

struct CPedScanner {
    u8 m_pad00[0x10];                  // 0x00..0x0F
    CEntityScannerEntry m_aEntries[29]; // 0x10..0x74F
    u8 m_pad750[0x20];                 // 0x750..0x76F
    s32 m_nNumPeds;                    // 0x770..0x773
    u8 m_pad774[0x0C];                 // 0x774..0x77F
};

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CPopulation_AddToPopulation(f32 minDist, f32 maxDist, f32 minDistOffScreen, f32 maxDistOffScreen) {
    s32 mem = GetMainHeap();
    if (CSimpleAllocator_GetFreeSpace(mem) < 0x19000) {
        return 0;
    }
    s32 coupleWoman = -1;
    s32 coupleMan = -1;
    CPed* leaderPed = NULL;
    bool spawnCop = false;
    u32 spawnSwat = 0;
    CPlayerInfo* playerInfo = &gPlayers[PlayerInFocus];
    f32* centrePtr = FindPlayerCentreOfWorldForPlayer(PlayerInFocus);
    s32 isSecurity = 0;
    CVector playerCentre;
    playerCentre.x = centrePtr[0];
    playerCentre.y = centrePtr[1];
    playerCentre.z = centrePtr[2];

    void* inCarZone = CPopulation_FindZoneInGroup(&playerCentre, 1);
    CZoneInfo zoneInfo;
    CTheZones_GetZoneInfoForTimeOfDay(TheZones, &playerCentre, &zoneInfo);

    CPed* playerPed = reinterpret_cast<CPed*>(FindPlayerPed());
    if (playerPed->m_nWantedLevel > 2) {
        if (CGame_currArea == 0) {
            if ((GetRandomNumber() & 0x1F) == 0) {
                spawnSwat = (FindPlayerVehicle() != NULL) ? 1 : 0;
            }
        }
        u32 maxCops = (CGame_currArea != 0)
            ? ((u32)((s32)((f32)playerInfo->m_pPed->m_nMaxCops * 1.6f)) & 0xFF)
            : (u32)playerInfo->m_pPed->m_nMaxCops;
        if ((D_004CD514 < (s32)maxCops || spawnSwat != 0) &&
            ((!IsPedInVehicle(playerInfo->m_pPed) &&
              ((s32)playerInfo->m_pPed->m_nMaxLawEnforcerVehicles <= CCarCtrl_NumLawEnforcerCars ||
               (f32)(u16)playerInfo->m_nTrafficMultiplier * CCarCtrl_CarDensityMultiplier <= (f32)CCarCtrl_NumRandomCars ||
               D_0048A9A8 <= CCarCtrl_NumRandomCars + CCarCtrl_NumLawEnforcerCars + CCarCtrl_NumMissionCars + CCarCtrl_NumParkedCars + CCarCtrl_NumAmbulancesOnDuty + CCarCtrl_NumFiretrucksOnDuty)) ||
             spawnSwat != 0)) {
            spawnCop = true;
            minDist = CPopulation_PedCreationDistMultiplier() * 35.0f;
            maxDist = CPopulation_PedCreationDistMultiplier() * 60.0f;
        }
    }

    f32 rainFactor = 1.0f - sqrtf(Rain) * 0.8f;
    if (CTheScripts_IsPlayerOnAMission() != 0) {
        CPed* pp = reinterpret_cast<CPed*>(FindPlayerPed());
        if (pp != NULL && IsPedInVehicle(pp)) {
            CVehicle* veh = pp->m_pMyVehicle;
            if (veh != NULL) {
                s16 mi = veh->m_nModelIndex;
                if (mi == 0xE2 || mi == 0xB7 || mi == -0x3BF || mi == -0x3A9) {
                    rainFactor = 1.0f;
                }
            }
        }
    }
    if (CDarkel_FrenzyOnGoing() != 0) {
        rainFactor = 1.0f;
    }

    s32 maxPeds = D_00488008;
    f32 areaMult;
    if (inCarZone == NULL) {
        areaMult = D_0048A67C;
        if (CGame_currArea == 0) {
            maxPeds = D_00488004;
        }
    } else {
        areaMult = D_0048A67C + D_0048A67C;
        if (areaMult >= 1.0f) areaMult = 1.0f;
    }
    if (CDarkel_FrenzyOnGoing() != 0) {
        areaMult = 1.0f;
    }

    f32 fMaxPeds = (f32)maxPeds;
    f32 targetPeds = (f32)(zoneInfo.pedDensity + zoneInfo.carDensity) *
                     playerInfo->m_fRoadDensity * D_00487FF8 * areaMult * rainFactor;
    if (targetPeds >= fMaxPeds) targetPeds = fMaxPeds;
    if ((s32)targetPeds <= D_004CD550 && !spawnCop) {
        return 0;
    }

    u32 rnd1000 = (u32)((Mul64(GetRandomNumber(), 1000) << 1) >> 32) & 0xFFFF;
    s32 pedType = 0;
    s32 model = 0;
    s32 gangIdx = 0;
    if (rnd1000 < zoneInfo.copPedDensity || spawnCop) {
        pedType = 6;
        model = CPopulation_ChoosePolicePedOccupation();
    } else {
        void* noGangZone = CPopulation_FindZoneInGroup(&playerCentre, 2);
        for (gangIdx = 0; gangIdx < 9; gangIdx++) {
            if (rnd1000 < zoneInfo.pedThreshold[gangIdx]) {
                if (((Mul64(GetRandomNumber(), 2) << 1) >> 32) == 0 &&
                    noGangZone == NULL && zoneInfo.pedThreshold[gangIdx] != 1000) {
                    gangIdx = 9;
                } else {
                    pedType = gangIdx + 7;
                    isSecurity = CPopulation_IsSecurityPedType(pedType);
                }
                break;
            }
        }
        if (gangIdx == 9 || isSecurity != 0) {
            if (isSecurity == 0) {
                if (RandFloat01() <= 0.95f) {
                    model = CPopulation_ChooseCivilianOccupation(zoneInfo.pedGroup);
                    if (model == -1) return 0;
                } else {
                    CPopulation_ChooseCivilianCoupleOccupations(zoneInfo.pedGroup, &coupleMan, &coupleWoman);
                    if (coupleMan == -1 || coupleWoman == -1) return 0;
                    model = coupleMan;
                }
            } else {
                model = CPopulation_ChooseSecurityPedOccupation((s16)(pedType - 7));
                if (model == -1) return 0;
            }
            CPedModelInfo* modelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(model));
            pedType = modelInfo->m_pedType;
        }
    }

    if (!spawnCop && CPopulation_m_AllRandomPedsThisType > 0) {
        pedType = CPopulation_m_AllRandomPedsThisType;
    }

    s32 groupSize = (pedType >= 7 && pedType <= 15 && isSecurity == 0) ? CPopulation_ComputeRandomisedGangSize() : 1;
    if (pedType >= 7 && pedType <= 15 && isSecurity == 0) {
        minDist += RandFloat01() * 30.0f + 30.0f;
        maxDist += RandFloat01() * 30.0f + 30.0f;
    }

    s32 ignoreZones = (CPopulation_FindZoneInGroup(&playerCentre, 0) != NULL || inCarZone != NULL) ? 1 : 0;
    CVector spawnPos;
    s32 node1, node2;
    u8 nodeFlags[4];
    if (!GeneratePedCreationCoors(minDist, maxDist, minDistOffScreen, maxDistOffScreen, gThePaths,
                      &playerCentre, ignoreZones, &spawnPos, &node1, &node2, nodeFlags, 0)) {
        return 0;
    }

    if (CPopulation_m_AllRandomPedsThisType <= 0) {
        if (CTheZones_FindInfoZoneForPosition(TheZones, &playerCentre) != CTheZones_FindInfoZoneForPosition(TheZones, &spawnPos)) {
            if (isSecurity == 0) {
                CZoneInfo spawnZoneInfo;
                CTheZones_GetZoneInfoForTimeOfDay(TheZones, &spawnPos, &spawnZoneInfo);
                for (gangIdx = 0; gangIdx < 9; gangIdx++) {
                    if (rnd1000 < spawnZoneInfo.pedThreshold[gangIdx]) {
                        if (((Mul64(GetRandomNumber(), 2) << 1) >> 32) == 0 &&
                            spawnZoneInfo.pedThreshold[gangIdx] != 1000) {
                            gangIdx = 9;
                        } else {
                            pedType = gangIdx + 7;
                            isSecurity = CPopulation_IsSecurityPedType(pedType);
                        }
                        break;
                    }
                }
            }
            if (gangIdx == 9 || isSecurity != 0) {
                if (isSecurity == 0) {
                    if (RandFloat01() <= 0.95f) {
                        model = CPopulation_ChooseCivilianOccupation(zoneInfo.pedGroup);
                        if (model == -1) return 0;
                    } else {
                        CPopulation_ChooseCivilianCoupleOccupations(zoneInfo.pedGroup, &coupleMan, &coupleWoman);
                        if (coupleMan == -1 || coupleWoman == -1) return 0;
                        model = coupleMan;
                    }
                } else {
                    model = CPopulation_ChooseSecurityPedOccupation((s16)(pedType - 7));
                    if (model == -1) return 0;
                }
                CPedModelInfo* modelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(model));
                pedType = modelInfo->m_pedType;
            }
        }
    }

    CPathNode* pathNodes = gThePaths->m_pathNodes;
    AddPathNodeLaneOffset(&pathNodes[node1], &pathNodes[node2], GetRandomNumber(), &spawnPos.x, &spawnPos.y);

    if (CGame_currArea == 4 && (pedType == 4 || pedType == 5 || pedType == 0x12) && RandFloat01() > 0.5f) {
        CPopulation_PlaceMallPedsAsStationaryGroup(spawnPos, zoneInfo.pedGroup);
        return 0;
    }

    if (pedType >= 7 && pedType <= 15 && isSecurity == 0) {
        if (FindPlayerPed() != 0) {
            CGangInfo* gang = reinterpret_cast<CGangInfo*>(CGangs_Gang) + (pedType - 7);
            if (gang->m_nUnknown1A != 0 && CDarkel_FrenzyOnGoing() == 0) {
                u16 gangRadius = (u16)gang->m_nUnknown18;
                s32 nearbyCount = 0;
                s32 pp = FindPlayerPed();
                s32 intel = GetPlayerDataSubB0(pp);
                CompactNearbyPedGrid(intel, intel);
                CPedScanner scanner;
                FUN_00479418(&scanner, intel);
                s32 numFound = scanner.m_nNumPeds;
                for (s32 i = 0; i < numFound; i++) {
                    CPed* ent = scanner.m_aEntries[i].m_pPed;
                    if (ent->m_nPedType >= 7 && ent->m_nPedType < 0x10) {
                        f32 dx = ent->GetPosition().x - spawnPos.x;
                        f32 dy = ent->GetPosition().y - spawnPos.y;
                        f32 dz = ent->GetPosition().z - spawnPos.z;
                        if (dx * dx + dy * dy + dz * dz <= (f32)(s32)((u32)gangRadius * (u32)gangRadius)) {
                            nearbyCount++;
                        }
                    }
                    if (nearbyCount >= (s32)(u16)gang->m_nUnknown1A) {
                        return 0;
                    }
                }
            }
        }
        CPopulation_PlaceGangMembers(pedType, groupSize, spawnPos);
        return 0;
    }

    if (coupleMan >= 0 && coupleWoman >= 0) {
        CVector cPos = spawnPos;
        CPopulation_PlaceCouple(4, coupleMan, 5, coupleWoman, cPos);
        return 0;
    }

    for (s32 i = 0; i < groupSize; i++) {
        if (pedType == 6) {
            s32 loadModel = 8;
            if (model != 0) {
                if (model == 6) {
                    loadModel = 0x77;
                } else if (model == 1) {
                    if (!CStreaming_HasModelLoaded(10)) return 0;
                    loadModel = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(0x1B))->m_nModelId;
                } else if (model == 2) {
                    if (!CStreaming_HasModelLoaded(9)) return 0;
                    loadModel = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(0x19))->m_nModelId;
                } else if (model == 4) {
                    if (!CStreaming_HasModelLoaded(0xB)) return 0;
                    CWeaponInfo* w = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(0x1B));
                    if (!CStreaming_HasModelLoaded(w->m_nModelId)) return 0;
                    loadModel = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(0xC))->m_nModelId;
                }
            }
            if (!CStreaming_HasModelLoaded(loadModel)) return 0;
        } else {
            CPedModelInfo* modelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(model));
            if (modelInfo->GetRwObject() == NULL) {
                return 0;
            }
        }

        spawnPos.z += 0.7f;
        if (i < groupSize && (GetRandomNumber(), leaderPed != NULL)) {
            f32 minR = (f32)i * 0.75f;
            f32 maxR = minR + 0.75f;
            f32 ox = minR + (maxR - minR) * RandFloat01();
            f32 oy = minR + (maxR - minR) * RandFloat01();
            if (GetRandomNumber() & 1) ox = -ox;
            if (GetRandomNumber() & 1) oy = -oy;
            spawnPos.x = leaderPed->GetPosition().x + ox;
            spawnPos.y = leaderPed->GetPosition().y + oy;
        }

        if (!FUN_00406e18(-1.0f, &spawnPos, -1, NULL)) {
            return 0;
        }
        s32 nextIdx = i + 1;
        if (nextIdx < groupSize) {
            s32 found = 0;
            f32 gz = CWorld_FindGroundZFor3DCoord(spawnPos.x, spawnPos.y, spawnPos.z + 2.0f, &found) + 0.7f;
            if (found == 0) return 0;
            if (gz > spawnPos.z) spawnPos.z = gz;
        }

        s32 safe = 1;
        if (CCamera_IsSphereVisible(2.0f, &TheCamera, &spawnPos,
                         reinterpret_cast<u8*>(&TheCamera) + 0xAA0)) {
            f32 dx = spawnPos.x - playerCentre.x;
            f32 dy = spawnPos.y - playerCentre.y;
            if (sqrtf(dx * dx + dy * dy) < CPopulation_PedCreationDistMultiplier() * 35.0f) {
                safe = 0;
            }
        }
        CPedModelInfo* modelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(model));
        if (modelInfo->m_pedStatType == 0x27) {
            safe = CPopulation_IsSkateable(&spawnPos);
        }
        if (safe == 0) return 0;

        CPed* newPed = reinterpret_cast<CPed*>(CPopulation_AddPed(pedType, model, &spawnPos, 0, 1));
        if (spawnSwat != 0 && newPed->m_nPedType == 6) {
            newPed->m_nUnk92C = 1;
        }

        bool isSunbather = false;
        if (CPopulation_IsSunbather(model)) {
            CVector testPos = spawnPos;
            testPos.z += 2.0f;
            CColPoint colPoint;
            CEntity* hitEnt = NULL;
            CWorld_ProcessVerticalLine(spawnPos.z - 2.0f, &testPos, &colPoint, &hitEnt, 1, 0, 0, 0, 0, 0, NULL, 0);
            if (hitEnt != NULL &&
                (colPoint.m_nSurfaceTypeB == SURFACE_CONCRETE_BEACH || colPoint.m_nSurfaceTypeB == SURFACE_SAND) &&
                CClock::GetHours() > 9 && CClock::GetHours() < 0x13 && Rain == 0.0f) {
                isSunbather = true;
                CEntity* nearby[2];
                ZeroMemory(nearby, 0, sizeof(nearby));
                if (FUN_00406e18(3.0f, &spawnPos, 2, nearby)) {
                    for (s32 k = 0; k < 2; k++) {
                        if (nearby[k] != NULL && nearby[k] != newPed) {
                            isSunbather = false;
                        }
                    }
                }
            }
        }

        if (isSunbather) {
            f32 ang = RandFloat01() * 6.2831855f;
            newPed->m_fRotationCur = ang;
            newPed->m_fRotationDest = ang;
            Mul64(GetRandomNumber(), 2);
            CPed_SetWaitState(reinterpret_cast<s32>(newPed), 0x1C, 0, 0, 0);
        } else {
            CPed_SetWanderPath(reinterpret_cast<s32>(newPed),
                         (s8)((Mul64(GetRandomNumber(), 8) << 1) >> 32));
            CPedModelInfo* pedModelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(newPed->m_nModelIndex));
            if (pedModelInfo->m_pedStatType == 0x27) {
                CPathNode* node = newPed->m_pNextPathNode;
                if (node == NULL) {
                    CWorld_Remove(newPed, 1);
                    if (newPed != NULL) {
                        newPed->DestroyEntity(3);
                    }
                    return 0;
                }
                CVector nodePos;
                nodePos.x = node->GetX();
                nodePos.y = node->GetY();
                nodePos.z = node->GetZ();
                if (!CPopulation_IsSkateable(&nodePos)) {
                    CWorld_Remove(newPed, 1);
                    if (newPed != NULL) {
                        newPed->DestroyEntity(3);
                    }
                    return 0;
                }
            }
        }

        if (i == 0) {
            leaderPed = newPed;
        } else {
            FUN_00211868(reinterpret_cast<s32>(newPed), reinterpret_cast<s32>(leaderPed));
            SetPedState(reinterpret_cast<s32>(newPed), 0x25);
            SetPedState(reinterpret_cast<s32>(leaderPed), 0x25);
        }
        CVisibilityPlugins_SetClumpAlpha(reinterpret_cast<u32>(newPed->m_pRwObject), 0);
        if (groupSize < nextIdx || groupSize < 2) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b17a8);
#endif

INCLUDE_ASM("asm/nonmatchings/population", func_002B2900);

static inline void SetRotateZero(CMatrix* m) {
    f32 x = m->pos.x, y = m->pos.y, z = m->pos.z;
    f32 cx = GameCos(0.0f), sx = GameSin(0.0f);
    f32 cy = GameCos(0.0f), sy = GameSin(0.0f);
    f32 cz = GameCos(0.0f), sz = GameSin(0.0f);
    m->pos.x = 0.0f; m->pos.y = 0.0f; m->pos.z = 0.0f;
    m->up.z = sx;
    m->right.y = sz * cy + cz * sx * sy;
    m->right.x = cz * cy - sz * sx * sy;
    m->up.x = -sz * cx;
    m->at.x = cz * sy + sz * sx * cy;
    m->at.y = sz * sy - cz * sx * cy;
    m->right.z = -cx * sy;
    m->at.z = cx * cy;
    m->up.y = cz * cx;
    m->pos.x = x; m->pos.y = y; m->pos.z = z;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CPopulation_AddPed(s32 pedType, s32 modelOrCopType, const CVector* pos, s32 modifier, s32) {
    CPed* ped = NULL;
    s32 weapon = 0;
    switch (pedType) {
        case 4:
        case 5: {
            ped = InitSpecialEntity(AllocFromPool(0x960), pedType, modelOrCopType);
            CPlaceable_SetPosn(pos->x, pos->y, pos->z, ped);
            SetRotateZero(&ped->m_matrix);
            CWorld_Add(ped);
            if (D_00488000 == 0) return reinterpret_cast<s32>(ped);
            u32 r = GetRandomNumber() & 3;
            if (r == 0) weapon = 0x13;
            else if (r == 1) weapon = 4;
            else if (r == 2) weapon = 3;
            else if (r == 3) weapon = 0x18;
            if (weapon == 0) return reinterpret_cast<s32>(ped);
            GiveDelayedWeapon(ped, weapon, 0x61A9);
            CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(weapon));
            CPed_SetWeaponSlot(ped, weaponInfo->m_nWeaponSlot);
            return reinterpret_cast<s32>(ped);
        }
        case 6: {
            ped = ConstructCopPed(AllocFromPool(0x950), modelOrCopType, modifier);
            CPlaceable_SetPosn(pos->x, pos->y, pos->z, ped);
            SetRotateZero(&ped->m_matrix);
            CWorld_Add(ped);
            return reinterpret_cast<s32>(ped);
        }
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15: {
            ped = InitSpecialEntity(AllocFromPool(0x960), pedType, modelOrCopType);
            CPlaceable_SetPosn(pos->x, pos->y, pos->z, ped);
            SetRotateZero(&ped->m_matrix);
            CWorld_Add(ped);
            s32 r = (s32)((Mul64(GetRandomNumber(), 100) << 1) >> 32);
            if (r < 50) {
                weapon = (reinterpret_cast<CGangInfo*>(CGangs_Gang) + (pedType - 7))->m_Weapon1;
            } else {
                weapon = (reinterpret_cast<CGangInfo*>(CGangs_Gang) + (pedType - 7))->m_Weapon2;
            }
            GiveDelayedWeapon(ped, weapon, 0x61A9);
            CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(weapon));
            CPed_SetWeaponSlot(ped, weaponInfo->m_nWeaponSlot);
            return reinterpret_cast<s32>(ped);
        }
        case 16: {
            ped = FUN_00408f90(AllocFromPool(0x920), 16);
            CPlaceable_SetPosn(pos->x, pos->y, pos->z, ped);
            SetRotateZero(&ped->m_matrix);
            CWorld_Add(ped);
            return reinterpret_cast<s32>(ped);
        }
        case 17: {
            ped = FUN_00408f90(AllocFromPool(0x920), 17);
            CPlaceable_SetPosn(pos->x, pos->y, pos->z, ped);
            SetRotateZero(&ped->m_matrix);
            CWorld_Add(ped);
            return reinterpret_cast<s32>(ped);
        }
        case 18:
        case 20: {
            ped = InitSpecialEntity(AllocFromPool(0x960), pedType, modelOrCopType);
            CPlaceable_SetPosn(pos->x, pos->y, pos->z, ped);
            SetRotateZero(&ped->m_matrix);
            CWorld_Add(ped);
            if (D_00488000 != 0 && pedType == 20) {
                GiveDelayedWeapon(ped, 0x13, 0x61A9);
                CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(0x13));
                CPed_SetWeaponSlot(ped, weaponInfo->m_nWeaponSlot);
            }
            return reinterpret_cast<s32>(ped);
        }
        default:
            DPRINT(D_004B2238);
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b2908);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CPed* CPopulation_AddDeadPedInFrontOfCar(const CVector* pos, CVehicle* pCulprit) {
    if (CCamera_IsSphereVisible(2.0f, &TheCamera, pos, reinterpret_cast<u8*>(&TheCamera) + 0xAA0)) {
        CPed* playerPed = reinterpret_cast<CPed*>(FindPlayerPed());
        f32 dx = pos->x - playerPed->GetPosition().x;
        f32 dy = pos->y - playerPed->GetPosition().y;
        if (sqrtf(dx * dx + dy * dy) < CPopulation_PedCreationDistMultiplier() * 35.0f) {
            return 0;
        }
    }
    s32 found = 0;
    f32 gz = CWorld_FindGroundZFor3DCoord(pos->x, pos->y, pos->z + 1.0f, &found) + 1.0f;
    if (found == 0) {
        return 0;
    }
    s32 model = (s32)((Mul64(GetRandomNumber(), 0x39) << 1) >> 32) + 0xF;
    while (true) {
        if (model == 0x48) return 0;
        CPedModelInfo* modelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(model));
        if (modelInfo != NULL && modelInfo->GetRwObject()) {
            break;
        }
        model++;
    }
    CVector spawnPos;
    spawnPos.x = pos->x;
    spawnPos.y = pos->y;
    spawnPos.z = (gz > pos->z) ? gz : pos->z;
    CPed* ped = reinterpret_cast<CPed*>(CPopulation_AddPed(4, model, &spawnPos, 0, 1));
    CPed_SetDie(4.0f, 0, ped, 0x10, 0);
    ped->m_nPedMoney = 0;
    ped->m_pCulprit = pCulprit;
    ped->bDeadPedInFrontOfCar = true;
    if (pCulprit != NULL) {
        CEntity_RegisterReference(pCulprit, &ped->m_pCulprit);
    }
    CEntity* nearby[3];
    ZeroMemory(nearby, 0, sizeof(nearby));
    if (!FUN_00406e18(2.0f, pos, 3, nearby)) {
        for (s32 i = 0; i < 3; i++) {
            if (nearby[i] != NULL && nearby[i] != pCulprit && nearby[i] != ped) {
                CPopulation_RemovePed(reinterpret_cast<s32>(ped));
                return 0;
            }
        }
    }
    for (s32 i = 30; i >= 0; i--) {}
    CColModel* col1 = CModelInfo::GetModelInfo(pCulprit->m_nModelIndex)->GetColModel();
    CColModel* col2 = CModelInfo::GetModelInfo(ped->m_nModelIndex)->GetColModel();
    CColPoint colPoints[32];
    if (CCollision_ProcessColModels(&pCulprit->m_matrix, col1, &ped->m_matrix, col2, colPoints, NULL, NULL) == 0) {
        CVisibilityPlugins_SetClumpAlpha(reinterpret_cast<u32>(ped->m_pRwObject), 0);
        return ped;
    }
    CPopulation_RemovePed(reinterpret_cast<s32>(ped));
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b3020);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CPopulation_RemovePed(s32 ped) {
    CPed* pPed = reinterpret_cast<CPed*>(ped);
    if (pPed->m_nPedState == 0x11) {
        CPool* pedPool = CPools::GetPedPool();
        for (s32 i = pedPool->GetSize() - 1; i != -1; i--) {
            CPed* other = pedPool->GetSlot<CPed>(i, 0xD20);
            if (other != NULL && other->m_nPedState == 0x11 && other != pPed) {
                CPedHostInfo* hostInfo = other->GetPedHostInfo();
                if (hostInfo->m_pTarget == pPed) {
                    other->SetPedState(1);
                    other->GetPedHostInfo()->SetPartner(other, NULL, 1);
                    FUN_001248d8(other->GetPedHostInfo(), 0, other, 0);
                }
            }
        }
        pPed->SetPedState(1);
        pPed->GetPedHostInfo()->SetPartner(pPed, NULL, 1);
        FUN_001248d8(pPed->GetPedHostInfo(), 0, pPed, 0);
    }
    FUN_0017aca8(&pPed->m_pathFind);
    CWorld_Remove(pPed, 1);
    if (pPed != NULL) {
        pPed->DestroyEntity(3);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b33a0);
#endif

#ifdef NON_MATCHING
s32 CPopulation_ChoosePolicePedOccupation(void) {
    GetRandomNumber();
    return 0;
}
#else
s32 FUN_002b3590(void) {
    GetRandomNumber();
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CPopulation_ChooseCivilianOccupation(s32 group) {
    s32 model;
    if (Rain > 0.1f) {
        s32 tries = 0;
        do {
            tries++;
            D_0051CFC0 = (s32)((Mul64(GetRandomNumber(), 16) << 1) >> 32);
            model = D_00488014Groups[group].m_nModels[D_0051CFC0];
            if (!CPopulation_IsSunbather(model)) {
                return model;
            }
        } while (tries < 8);
        return model;
    } else {
        D_0051CFC0 = (s32)((Mul64(GetRandomNumber(), 16) << 1) >> 32);
        return D_00488014Groups[group].m_nModels[D_0051CFC0];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b35b0);
#endif

#ifdef NON_MATCHING
s32 CPopulation_ChooseNextCivilianOccupation(s32 group) {
    if (Rain > 0.1f) {
        s32 tries = 0;
        s32 model;
        do {
            D_0051CFC0++;
            if (D_0051CFC0 >= 16) {
                D_0051CFC0 = 0;
            }
            tries++;
            model = D_00488014Groups[group].m_nModels[D_0051CFC0];
            if (!CPopulation_IsSunbather(model)) {
                return model;
            }
        } while (tries < 16);
        return model;
    } else {
        D_0051CFC0++;
        if (D_0051CFC0 >= 16) {
            D_0051CFC0 = 0;
        }
        return D_00488014Groups[group].m_nModels[D_0051CFC0];
    }
}
#else
s32 FUN_002b36c0(s32 group) {
    if (Rain > 0.1f) {
        s32 tries = 0;
        s32 model;
        do {
            D_0051CFC0++;
            if (D_0051CFC0 >= 16) {
                D_0051CFC0 = 0;
            }
            tries++;
            model = ((s32(*)[16])D_00488014)[group][D_0051CFC0];
            if (!FUN_002b4588(model)) {
                return model;
            }
        } while (tries < 16);
        return model;
    } else {
        D_0051CFC0++;
        if (D_0051CFC0 >= 16) {
            D_0051CFC0 = 0;
        }
        return ((s32(*)[16])D_00488014)[group][D_0051CFC0];
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CPopulation_ChooseCivilianCoupleOccupations(s32 group, s32* man, s32* woman) {
    *man = -1;
    *woman = -1;
    s32 tries = 0;
    while (*man < 0 && tries < 8) {
        s32 model = D_00488014Groups[group].m_nModels[(s32)((Mul64(GetRandomNumber(), 16) << 1) >> 32)];
        if (*man == -1) {
            if (CPopulation_IsValidCoupleMan(model)) {
                CPedModelInfo* modelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(model));
                if (modelInfo->m_pedType == 4) {
                    *man = model;
                }
            }
        }
        tries++;
    }
    if (*man != -1) {
        for (s32 i = 0; i < 16; i++) {
            s32 model = D_00488014Groups[group].m_nModels[i];
            if (CPopulation_IsValidCoupleWoman(model)) {
                CPedModelInfo* modelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(model));
                if (modelInfo->m_pedType == 5) {
                    CPedModelInfo* manModelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(*man));
                    CPedModelInfo* womanModelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(model));
                    if (manModelInfo != NULL && womanModelInfo != NULL) {
                        if ((manModelInfo->m_pedStatType != 0x27 && womanModelInfo->m_pedStatType != 0x27) ||
                            (manModelInfo->m_pedStatType == 0x27 && womanModelInfo->m_pedStatType == 0x27)) {
                            *woman = model;
                            return;
                        }
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b37c8);
#endif

#ifdef NON_MATCHING
s32 CPopulation_IsValidCoupleMan(s32 model) {
    if ((model >= 0x11 && model <= 0x15) ||
        model == 0x1f || model == 0x20 || model == 0x23 || model == 0x24 ||
        model == 0x27 || model == 0x28 || model == 0x2b || model == 0x2c ||
        model == 0x2d || model == 0x2f || model == 0x30 || model == 0x31 ||
        model == 0x32 || model == 0x33 || model == 0x37 || model == 0x39 ||
        model == 0x3b || model == 0x3c || model == 0x3e || model == 0x40 ||
        model == 0x41 || model == 0x46) {
        return 1;
    }
    return 0;
}

s32 CPopulation_IsValidCoupleWoman(s32 model) {
    if ((model >= 0x18 && model <= 0x1e) ||
        model == 0x21 || model == 0x22 || model == 0x25 || model == 0x26 ||
        model == 0x29 || model == 0x2a || model == 0x2e || model == 0x34 ||
        model == 0x35 || model == 0x36 || model == 0x38 || model == 0x3a ||
        model == 0x3d || model == 0x3f || model == 0x42 || model == 0x43 ||
        model == 0x44 || model == 0x45 || model == 0x47) {
        return 1;
    }
    return 0;
}
#else
s32 FUN_002b3a08(s32 model) {
    if ((model >= 0x11 && model <= 0x15) ||
        model == 0x1f || model == 0x20 || model == 0x23 || model == 0x24 ||
        model == 0x27 || model == 0x28 || model == 0x2b || model == 0x2c ||
        model == 0x2d || model == 0x2f || model == 0x30 || model == 0x31 ||
        model == 0x32 || model == 0x33 || model == 0x37 || model == 0x39 ||
        model == 0x3b || model == 0x3c || model == 0x3e || model == 0x40 ||
        model == 0x41 || model == 0x46) {
        return 1;
    }
    return 0;
}

s32 FUN_002b3ad8(s32 model) {
    if ((model >= 0x18 && model <= 0x1e) ||
        model == 0x21 || model == 0x22 || model == 0x25 || model == 0x26 ||
        model == 0x29 || model == 0x2a || model == 0x2e || model == 0x34 ||
        model == 0x35 || model == 0x36 || model == 0x38 || model == 0x3a ||
        model == 0x3d || model == 0x3f || model == 0x42 || model == 0x43 ||
        model == 0x44 || model == 0x45 || model == 0x47) {
        return 1;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 CPopulation_IsSecurityPedType(s32 pedType) {
    return pedType == PEDTYPE_GANG5;
}
#else
s32 FUN_002b3b90(s32 pedType) {
    return pedType == 0xB;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CPopulation_IsSkateable(const CVector* pos) {
    CVector testPos;
    testPos.x = pos->x;
    testPos.y = pos->y;
    testPos.z = pos->z + 2.0f;
    CColPoint colPoint;
    CEntity* entity = NULL;
    CWorld_ProcessVerticalLine(pos->z - 2.0f, &testPos, &colPoint, &entity, 1, 0, 0, 0, 0, 0, NULL, 0);
    if (entity != NULL && CPopulation_IsSurfaceSkateable(colPoint.m_nSurfaceTypeB)) {
        return 1;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b3ba0);
#endif

#ifdef NON_MATCHING
s32 CPopulation_IsSurfaceSkateable(u8 surfaceType) {
    if (surfaceType == 1) return 1;
    if (surfaceType == 5) return 1;
    return 0;
}

s32 CPopulation_ChooseSecurityPedOccupation(s16 gangId) {
    return FUN_00365aa0(gangId);
}
#else
s32 FUN_002b3c60(u8 surfaceType) {
    if (surfaceType == 1) return 1;
    if (surfaceType == 5) return 1;
    return 0;
}

s32 FUN_002b3c80(s16 gangId) {
    return FUN_00365aa0(gangId);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CPed* CPopulation_AddPedInCar(CVehicle* car, bool isDriver) {
    s32 modifier = 0;
    bool isGang = false;
    CVector playerCoors;
    FindPlayerCoors(&playerCoors);
    s32 fixed = 1;
    CVector coors;
    coors.x = car->GetPosition().x;
    coors.y = car->GetPosition().y;
    coors.z = car->GetPosition().z;
    CZoneInfo zoneInfo;
    CTheZones_GetZoneInfoForTimeOfDay(TheZones, &playerCoors, &zoneInfo);

    u16 carModel = (u16)car->m_nModelIndex;
    s32 pedType = 0;
    s32 model = 0;
    if (carModel == 0xDB || carModel == 0xCF || carModel == 0x105) {
        pedType = 6;
        model = 0;
    } else if (carModel == 0xC2) {
        pedType = 0x11;
        model = 0;
    } else if (carModel == 0xBF) {
        pedType = 6;
        model = 6;
    } else if (carModel == 0xC1) {
        pedType = 6;
        model = 1;
    } else if (carModel == 0xCC && car->m_bIsLawEnforcer) {
        pedType = 6;
        model = 5;
        modifier = (isDriver == 0) ? (D_0048A9AC * 2 + 1) : (D_0048A9AC * 2);
    } else if (carModel == 0xDA || carModel == 0xF6) {
        pedType = 6;
        model = 4;
    } else if (carModel == 0xE3) {
        pedType = 0x10;
        model = 0;
    } else if (carModel == 0xEA) {
        pedType = 6;
        model = 2;
    } else if ((carModel == 0xB7 || carModel == 0xE2 || carModel == 0xFC41 || carModel == 0xFC57) && isDriver != 0) {
        pedType = 4;
        model = 0x23;
    } else {
        fixed = 0;
        CGangInfo* gangInfo = reinterpret_cast<CGangInfo*>(CGangs_Gang);
        s32 i;
        for (i = 0; i < 9; i++) {
            if ((s32)car->m_nModelIndex == gangInfo[i].m_nVehicleMI) {
                pedType = i + 7;
                model = CPopulation_ChooseSecurityPedOccupation((s16)i);
                isGang = true;
                break;
            }
        }
        if (i == 9) {
            CVehicleModelInfo* carModelInfo = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(car->m_nModelIndex));
            s32 tries = 15;
            model = CPopulation_ChooseCivilianOccupation(zoneInfo.pedGroup);
            while (tries >= 0) {
                CPedModelInfo* pedModelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(model));
                if (pedModelInfo->GetRwObject() != NULL) {
                    bool skipFemale = false;
                    if (carModel == 0xE7 || carModel == 0xE8) {
                        if (pedModelInfo->m_pedType == 5) {
                            skipFemale = true;
                        }
                    }
                    if (!skipFemale && !FUN_003e9498(car, model) && !FUN_003e9540(car, model)) {
                        if ((pedModelInfo->m_carsCanDrive & (1 << (carModelInfo->m_vehicleClass & 0x1F))) != 0) {
                            break;
                        }
                    }
                }
                tries--;
                model = CPopulation_ChooseNextCivilianOccupation(zoneInfo.pedGroup);
            }
            if (tries == -1) {
                model = 0xE;
            }
            CPedModelInfo* pedModelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(model));
            pedType = pedModelInfo->m_pedType;
        }
    }

    if (fixed == 0) {
        CPedModelInfo* pedModelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(model));
        if (pedModelInfo->GetRwObject() == NULL) {
            model = 0xE;
            CPedModelInfo* defaultModelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(model));
            pedType = defaultModelInfo->m_pedType;
        }
    }

    CPed* newPed = reinterpret_cast<CPed*>(CPopulation_AddPed(pedType, model, &coors, modifier, 1));
    newPed->m_bFlag9 = false;
    if (newPed->m_Weapons[newPed->m_nActiveWeaponSlot].m_eWeaponType != 0) {
        CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(0));
        CPed_RemoveWeaponModel(newPed, weaponInfo->m_nModelId);
    }
    if (isGang) {
        newPed->m_nPedFlags0 |= 0x4000000000000000ULL;
    }
    return newPed;
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b3ca0);
#endif

INCLUDE_ASM("asm/nonmatchings/population", func_002B4200);

#ifdef NON_MATCHING
s32 CPopulation_CanGeneratePeds(void) {
    return 1;
}
#else
s32 FUN_002b4208(void) {
    return 1;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (jump-table rodata labels in INCLUDE_ASM)
void CPopulation_UpdatePedCount(s32 pedType, bool decrease) {
    if (decrease == 0) {
        switch (pedType) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 0x13:
            case 0x15:
                break;
            case 6:
                D_004CD514++;
                break;
            case 0x10:
            case 0x11:
                D_004CD518++;
                break;
            case 7:
                D_004CD51C++;
                break;
            case 8:
                D_004CD520++;
                break;
            case 9:
                D_004CD524++;
                break;
            case 10:
                D_004CD534++;
                break;
            case 0xb:
                D_004CD538++;
                break;
            case 0xc:
                D_004CD53C++;
                break;
            case 0xd:
                D_004CD540++;
                break;
            case 0xe:
                D_004CD544++;
                break;
            case 0xf:
                D_004CD548++;
                break;
            case 4:
            case 0x12:
                D_004CD50C++;
                break;
            case 5:
            case 0x14:
                D_004CD510++;
                break;
            case 0x16:
                D_004CD54C++;
                break;
            default:
                DPRINT(D_004B22B8);
                break;
        }
    } else {
        switch (pedType) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 0x13:
            case 0x15:
                break;
            case 6:
                D_004CD514--;
                break;
            case 0x10:
            case 0x11:
                D_004CD518--;
                break;
            case 7:
                D_004CD51C--;
                break;
            case 8:
                D_004CD520--;
                break;
            case 9:
                D_004CD524--;
                break;
            case 10:
                D_004CD534--;
                break;
            case 0xb:
                D_004CD538--;
                break;
            case 0xc:
                D_004CD53C--;
                break;
            case 0xd:
                D_004CD540--;
                break;
            case 0xe:
                D_004CD544--;
                break;
            case 0xf:
                D_004CD548--;
                break;
            case 4:
            case 0x12:
                D_004CD50C--;
                break;
            case 5:
            case 0x14:
                D_004CD510--;
                break;
            case 0x16:
                D_004CD54C--;
                break;
            default:
                DPRINT(D_004B22B8);
                break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b4210);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (min.s/max.s diff only)
f32 CPopulation_PedCreationDistMultiplier(void) {
    if (FindPlayerVehicle() == NULL) {
        return 1.0f;
    }
    CVehicle* v1 = FindPlayerVehicle();
    CVehicle* v2 = FindPlayerVehicle();
    CVehicle* v3 = FindPlayerVehicle();
    CVehicle* v4 = FindPlayerVehicle();
    f32 x = v1->m_vecFrictionMoveSpeed.x * v2->m_vecFrictionMoveSpeed.x;
    f32 y = v3->m_vecFrictionMoveSpeed.y * v4->m_vecFrictionMoveSpeed.y;
    f32 mult = sqrtf(x + y) - 0.1f + 1.0f;
    f32 clampedMin = (mult > 1.0f) ? mult : 1.0f;
    return (clampedMin < 1.5f) ? clampedMin : 1.5f;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b44c8);
#endif

#ifdef NON_MATCHING
bool CPopulation_IsSunbather(s32 model) {
    (void)model;
    return false;
}
#else
s32 FUN_002b4588(s32 model) {
    return 0;
}
#endif

#ifdef NON_MATCHING
bool CPopulation_IsSkate(s32 model) {
    (void)model;
    return false;
}
#else
s32 FUN_002b4590(s32 model) {
    return 0;
}
#endif

#ifdef NON_MATCHING
bool CPopulation_IsSpecialDriverModel(s32 model) {
    return model == 0x1F || model == 0x32 || model == 0x4C;
}
#else
s32 FUN_002b4598(s32 model) {
    if (model == 0x1F || model == 0x32 || model == 0x4C) {
        return 1;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CPopulation_ComputeRandomisedGangSize(void) {
    return (s32)((Mul64(GetRandomNumber(), 2) << 1) >> 32) + 2;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b45c8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CPopulation_PlaceGangMembers(s32 pedType, s32 pedAmount, const CVector& coors) {
    if (RandFloat01() < 0.333f) {
        CPopulation_PlaceGangMembersInFormation(pedType, pedAmount, coors);
    } else {
        CPopulation_PlaceGangMembersInCircle(pedType, pedAmount, coors);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b4600);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CPopulation_PlaceGangMembersInFormation(s32 pedType, s32 pedAmount, const CVector& coors) {
    if (CCamera_IsSphereVisible(3.0f, &TheCamera, &coors, reinterpret_cast<u8*>(&TheCamera) + 0xAA0)) {
        CPed* playerPed = reinterpret_cast<CPed*>(FindPlayerPed());
        f32 dx = coors.x - playerPed->GetPosition().x;
        f32 dy = coors.y - playerPed->GetPosition().y;
        if (sqrtf(dx * dx + dy * dy) < CPopulation_PedCreationDistMultiplier() * 35.0f) {
            return;
        }
    }
    if (!FUN_00406e18(3.0f, &coors, -1, NULL)) {
        return;
    }
    s32 found = 0;
    f32 gz = CWorld_FindGroundZFor3DCoord(coors.x, coors.y, coors.z + 1.0f, &found) + 1.0f;
    if (found == 0) {
        return;
    }
    f32 spawnZ = (gz > coors.z) ? gz : coors.z;
    s32 gIdx = pedType - 7;
    CGangInfo* gangInfo = reinterpret_cast<CGangInfo*>(CGangs_Gang);
    s32 model = CPopulation_ChooseSecurityPedOccupation((s16)gIdx);
    CPedModelInfo* modelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(model));
    if (modelInfo->GetRwObject() == NULL) {
        return;
    }
    CVector pos;
    pos.x = coors.x;
    pos.y = coors.y;
    pos.z = spawnZ;
    CPed* leader = reinterpret_cast<CPed*>(CPopulation_AddPed(pedType, model, &pos, 0, 1));
    if (leader == NULL) {
        return;
    }
    SetPedObjective(reinterpret_cast<s32>(leader), 0);
    CPed_SetWanderPath(reinterpret_cast<s32>(leader), (s8)((Mul64(GetRandomNumber(), 8) << 1) >> 32));
    leader->bIsLeader = true;
    f32 acc = (f32)gangInfo[gIdx].m_nUnknown0D * 1.25f;
    if (acc >= 100.0f) acc = 100.0f;
    leader->m_nWeaponAccuracy = (u8)(s32)acc;
    if (FUN_00365828(pedType)) {
        leader->bCanAttackPlayerWithCops = true;
    }

    CPed* peds[6];
    peds[0] = leader;
    s32 count = 1;
    for (s32 i = 1; i < pedAmount; i++) {
        s32 m2 = CPopulation_ChooseSecurityPedOccupation((s16)gIdx);
        CPedModelInfo* memberModelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(m2));
        if (memberModelInfo->GetRwObject() != NULL) {
            CVector p2;
            p2.x = coors.x;
            p2.y = coors.y;
            p2.z = spawnZ;
            CPed* ped = reinterpret_cast<CPed*>(CPopulation_AddPed(pedType, m2, &p2, 0, 1));
            if (ped != NULL) {
                SetPedObjectiveWithTarget(reinterpret_cast<s32>(ped), 0xF, reinterpret_cast<s32>(leader));
                PedAI_SetFormationType(reinterpret_cast<s32>(ped), i);
                f32 pacc = (f32)gangInfo[gIdx].m_nUnknown0D * 1.25f;
                if (pacc >= 100.0f) pacc = 100.0f;
                ped->m_nWeaponAccuracy = (u8)(s32)pacc;
                FUN_0040f810(&p2, reinterpret_cast<s32>(ped));
                s32 f2 = 0;
                f32 gz2 = CWorld_FindGroundZFor3DCoord(p2.x, p2.y, p2.z + 1.0f, &f2) + 1.0f;
                if (gz2 > p2.z) p2.z = gz2;
                f32 dz = p2.z - leader->GetPosition().z;
                if (dz < 0.0f) dz = -dz;
                if (f2 != 0 && dz <= 1.0f) {
                    CVector testPos = p2;
                    if (CWorld_GetIsLineOfSightClear(&testPos, reinterpret_cast<const CVector*>(&leader->GetPosition()), 1, 0, 0, 0, 0, 0) == 1) {
                        peds[count++] = ped;
                        ped->m_matrix.pos.x = p2.x;
                        ped->m_matrix.pos.y = p2.y;
                        ped->m_matrix.pos.z = p2.z;
                        if (FUN_00365828(pedType)) {
                            ped->bCanAttackPlayerWithCops = true;
                        }
                        CVisibilityPlugins_SetClumpAlpha(reinterpret_cast<u32>(ped->m_pRwObject), 0);
                        continue;
                    }
                }
                CPopulation_RemovePed(reinterpret_cast<s32>(ped));
            }
        }
    }

    if (count < 2) {
        for (s32 i = 0; i < count; i++) {
            CPopulation_RemovePed(reinterpret_cast<s32>(peds[i]));
        }
    } else {
        for (s32 i = 1; i < count; i++) {
            FUN_00211868(reinterpret_cast<s32>(peds[i]), reinterpret_cast<s32>(leader));
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b4680);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CPopulation_PlaceGangMembersInCircle(s32 pedType, s32 pedAmount, const CVector& coors) {
    if (pedAmount <= 1) return;
    f32 stepAngle = 6.2831855f / (f32)pedAmount;
    f32 radius = sqrtf(0.5f / (1.0f - GameCos(stepAngle)));
    if (CCamera_IsSphereVisible(radius, &TheCamera, &coors, reinterpret_cast<u8*>(&TheCamera) + 0xAA0)) {
        CPed* playerPed = reinterpret_cast<CPed*>(FindPlayerPed());
        f32 dx = coors.x - playerPed->GetPosition().x;
        f32 dy = coors.y - playerPed->GetPosition().y;
        if (sqrtf(dx * dx + dy * dy) < CPopulation_PedCreationDistMultiplier() * 35.0f) {
            return;
        }
    }
    if (!FUN_00406e18(radius, &coors, -1, NULL)) {
        return;
    }

    CPed* peds[6];
    CVector firstPos;
    s32 isBodyguard = IsPedTypeBodyguard(pedType);
    s32 gangIndex = pedType - 7;
    CGangInfo* gangInfo = reinterpret_cast<CGangInfo*>(CGangs_Gang);
    s32 count = 0;
    for (s32 i = 0; i < pedAmount; i++) {
        f32 rOff = (isBodyguard == 0)
            ? radius * (0.4f * RandFloat01() - 0.2f)
            : radius * (0.2f + 0.2f * RandFloat01());
        f32 r = radius + rOff;
        f32 ang = stepAngle * (f32)i + stepAngle * (0.4f * RandFloat01() - 0.2f);
        f32 ox = r * GameCos(ang);
        f32 oy = r * GameSin(ang);
        s32 found = 0;
        f32 gz = CWorld_FindGroundZFor3DCoord(coors.x + ox, coors.y + oy, coors.z + 1.0f, &found) + 1.0f;
        if (found != 0) {
            CVector pos;
            pos.x = coors.x + ox;
            pos.y = coors.y + oy;
            pos.z = (gz > coors.z) ? gz : coors.z;
            if (i == 0) firstPos = pos;
            s32 model = CPopulation_ChooseSecurityPedOccupation((s16)gangIndex);
            CPedModelInfo* modelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(model));
            if (modelInfo->GetRwObject() != NULL) {
                CEntity* nearby[4];
                for (s32 j = 0; j < 4; j++) nearby[j] = NULL;
                bool blocked = false;
                f32 colRadius = static_cast<CPedModelInfo*>(CModelInfo::ms_modelInfoPtrs[model])->GetColModel()->m_boundSphere.m_fRadius;
                FUN_00406e18(colRadius, &pos, 4, nearby);
                for (s32 j = 0; j < 4; j++) {
                    if (nearby[j] != NULL) {
                        bool ours = false;
                        for (s32 k = 0; k < count; k++) {
                            if (nearby[j] == peds[k]) {
                                ours = true;
                                break;
                            }
                        }
                        if (!ours) {
                            blocked = true;
                            break;
                        }
                    }
                }
                s32 los = (i == 0) ? 1 : CWorld_GetIsLineOfSightClear(&pos, &firstPos, 1, 0, 0, 0, 0, 0);
                f32 dz = pos.z - firstPos.z;
                if (dz < 0.0f) dz = -dz;
                if (!blocked && los != 0 && (i == 0 || dz < 1.0f)) {
                    CPed* ped = reinterpret_cast<CPed*>(CPopulation_AddPed(pedType, model, &pos, 0, 1));
                    if (ped == NULL) {
                        CPopulation_RemovePed(0);
                    } else {
                        peds[count++] = ped;
                        f32 heading = CVectorAtan2(pos.x - coors.x, coors.y - pos.y);
                        ped->m_fRotationDest = heading;
                        ped->m_fRotationCur = heading;
                        f32 acc = (f32)gangInfo[gangIndex].m_nUnknown0D * 1.25f;
                        if (acc >= 100.0f) acc = 100.0f;
                        ped->m_nWeaponAccuracy = (u8)(s32)acc;
                        if (FUN_00365828(pedType)) {
                            ped->bCanAttackPlayerWithCops = true;
                        }
                        CVisibilityPlugins_SetClumpAlpha(reinterpret_cast<u32>(ped->m_pRwObject), 0);
                    }
                }
            }
        }
    }

    if (count < 2) {
        for (s32 i = 0; i < count; i++) {
            CPopulation_RemovePed(reinterpret_cast<s32>(peds[i]));
        }
    } else {
        for (s32 i = 0; i < count / 2; i++) {
            if (isBodyguard == 0) {
                SetChat(reinterpret_cast<s32>(peds[i]), reinterpret_cast<s32>(peds[count - 1 - i]), 100000);
                SetChat(reinterpret_cast<s32>(peds[count - 1 - i]), reinterpret_cast<s32>(peds[i]), 100000);
            } else if (i == 0) {
                CPed_SetWanderPath(reinterpret_cast<s32>(peds[0]), (s8)((Mul64(GetRandomNumber(), 8) << 1) >> 32));
            }
        }
        if (count & 1) {
            CPed* mid = peds[(count - 1) / 2];
            f32 heading = CVectorAtan2(peds[0]->GetPosition().x - mid->GetPosition().x, mid->GetPosition().y - peds[0]->GetPosition().y);
            CPlaceable_SetHeading(heading, reinterpret_cast<s32>(mid));
            SetPedState(reinterpret_cast<s32>(mid), 0x25);
        }
        peds[0]->bIsLeader = true;
        for (s32 i = 1; i < count; i++) {
            FUN_00211868(reinterpret_cast<s32>(peds[i]), reinterpret_cast<s32>(peds[0]));
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b4bc0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CPopulation_PlaceMallPedsAsStationaryGroup(const CVector& coors, s32 group) {
    if (CGame_currArea != 4) return;
    s32 pedAmount = (s32)((Mul64(GetRandomNumber(), 4) << 1) >> 32) + 3;
    f32 stepAngle = 6.2831855f / (f32)pedAmount;
    f32 radius = sqrtf(0.5f / (1.0f - GameCos(stepAngle)));
    if (CCamera_IsSphereVisible(radius, &TheCamera, &coors, reinterpret_cast<u8*>(&TheCamera) + 0xAA0)) {
        CPed* playerPed = reinterpret_cast<CPed*>(FindPlayerPed());
        f32 dx = coors.x - playerPed->GetPosition().x;
        f32 dy = coors.y - playerPed->GetPosition().y;
        if (sqrtf(dx * dx + dy * dy) < CPopulation_PedCreationDistMultiplier() * 35.0f) {
            return;
        }
    }
    if (!FUN_00406e18(radius, &coors, -1, NULL)) {
        return;
    }

    CPed* peds[8];
    CVector firstPos;
    s32 count = 0;
    for (s32 i = 0; i < pedAmount; i++) {
        f32 ang = stepAngle * (f32)i + stepAngle * (0.4f * RandFloat01() - 0.2f);
        f32 r = radius + radius * (0.4f * RandFloat01() - 0.2f);
        f32 ox = r * GameCos(ang);
        f32 oy = r * GameSin(ang);
        s32 found = 0;
        f32 gz = CWorld_FindGroundZFor3DCoord(coors.x + ox, coors.y + oy, coors.z + 1.0f, &found) + 1.0f;
        if (found != 0) {
            CVector p;
            p.x = coors.x + ox;
            p.y = coors.y + oy;
            p.z = (gz > coors.z) ? gz : coors.z;
            if (i == 0) firstPos = p;
            s32 model = CPopulation_ChooseCivilianOccupation(group);
            s32 pedType = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(model))->m_pedType;
            if (static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(model))->GetRwObject() != NULL) {
                CEntity* nearby[8];
                for (s32 j = 0; j < 8; j++) nearby[j] = NULL;
                bool blocked = false;
                f32 colRadius = static_cast<CPedModelInfo*>(CModelInfo::ms_modelInfoPtrs[model])->GetColModel()->m_boundSphere.m_fRadius;
                FUN_00406e18(colRadius, &p, 8, nearby);
                for (s32 j = 0; j < 8; j++) {
                    if (nearby[j] != NULL) {
                        bool ours = false;
                        for (s32 k = 0; k < count; k++) {
                            if (nearby[j] == peds[k]) {
                                ours = true;
                                break;
                            }
                        }
                        if (!ours) {
                            blocked = true;
                            break;
                        }
                    }
                }
                s32 los = (i == 0) ? 1 : CWorld_GetIsLineOfSightClear(&p, &firstPos, 1, 0, 0, 0, 0, 0);
                f32 dz = p.z - firstPos.z;
                if (dz < 0.0f) dz = -dz;
                if (!blocked && los != 0 && (i == 0 || dz < 1.0f)) {
                    CPed* ped = reinterpret_cast<CPed*>(CPopulation_AddPed(pedType, model, &p, 0, 1));
                    if (ped == NULL) {
                        CPopulation_RemovePed(0);
                    } else {
                        peds[count++] = ped;
                        f32 heading = CVectorAtan2(p.x - coors.x, coors.y - p.y);
                        ped->m_fearFlags = 0;
                        ped->m_fRotationDest = heading;
                        ped->m_fRotationCur = heading;
                        CVisibilityPlugins_SetClumpAlpha(reinterpret_cast<u32>(ped->m_pRwObject), 0);
                    }
                }
            }
        }
    }

    if (count < 7) {
        for (s32 i = 0; i < count; i++) {
            CPopulation_RemovePed(reinterpret_cast<s32>(peds[i]));
        }
    } else {
        for (s32 i = 0; i < count / 2; i++) {
            SetChat(reinterpret_cast<s32>(peds[i]), reinterpret_cast<s32>(peds[count - 1 - i]), 100000);
            SetChat(reinterpret_cast<s32>(peds[count - 1 - i]), reinterpret_cast<s32>(peds[i]), 100000);
        }
        if (count & 1) {
            CPed* mid = peds[(count - 1) / 2];
            f32 heading = CVectorAtan2(peds[0]->GetPosition().x - mid->GetPosition().x, mid->GetPosition().y - peds[0]->GetPosition().y);
            CPlaceable_SetHeading(heading, reinterpret_cast<s32>(mid));
            SetPedState(reinterpret_cast<s32>(mid), 0x25);
        }
        if (count > 1) {
            peds[0]->bIsLeader = true;
            for (s32 i = 1; i < count; i++) {
                FUN_00211868(reinterpret_cast<s32>(peds[i]), reinterpret_cast<s32>(peds[0]));
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b52e8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CPopulation_PlaceCouple(s32 manType, s32 manModel, s32 womanType, s32 womanModel, const CVector& coors) {
    if (manType != 4 || womanType != 5) return;
    if (CCamera_IsSphereVisible(1.5f, &TheCamera, &coors, reinterpret_cast<u8*>(&TheCamera) + 0xAA0)) {
        CPed* playerPed = reinterpret_cast<CPed*>(FindPlayerPed());
        f32 dx = coors.x - playerPed->GetPosition().x;
        f32 dy = coors.y - playerPed->GetPosition().y;
        if (sqrtf(dx * dx + dy * dy) < CPopulation_PedCreationDistMultiplier() * 35.0f) {
            return;
        }
    }
    f32 manRadius = static_cast<CPedModelInfo*>(CModelInfo::ms_modelInfoPtrs[manModel])->GetColModel()->m_boundSphere.m_fRadius;
    if (!FUN_00406e18(manRadius, &coors, -1, NULL)) {
        return;
    }
    s32 found = 0;
    f32 gz = CWorld_FindGroundZFor3DCoord(coors.x, coors.y, coors.z + 1.0f, &found) + 1.0f;
    if (found == 0) return;
    f32 spawnZ = (gz > coors.z) ? gz : coors.z;
    CPedModelInfo* manModelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(manModel));
    if (manModelInfo->GetRwObject() == NULL) return;

    CVector p1;
    p1.x = coors.x;
    p1.y = coors.y;
    p1.z = spawnZ;
    CPed* man = reinterpret_cast<CPed*>(CPopulation_AddPed(4, manModel, &p1, 0, 1));
    if (man == NULL) return;
    SetPedObjective(reinterpret_cast<s32>(man), 0);
    CPed_SetWanderPath(reinterpret_cast<s32>(man), (s8)((Mul64(GetRandomNumber(), 8) << 1) >> 32));
    man->bIsLeader = true;
    CVisibilityPlugins_SetClumpAlpha(reinterpret_cast<u32>(man->m_pRwObject), 0);

    CPedModelInfo* womanModelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(womanModel));
    if (womanModelInfo->GetRwObject() == NULL) return;

    CVector p2;
    p2.x = coors.x;
    p2.y = coors.y;
    p2.z = spawnZ;
    CPed* woman = reinterpret_cast<CPed*>(CPopulation_AddPed(5, womanModel, &p2, 0, 1));
    if (woman == NULL) return;
    SetPedObjectiveWithTarget(reinterpret_cast<s32>(woman), 0xF, reinterpret_cast<s32>(man));
    PedAI_SetFormationType(reinterpret_cast<s32>(woman), 7);
    FUN_0040f810(&p2, reinterpret_cast<s32>(woman));
    s32 f2 = 0;
    f32 gz2 = CWorld_FindGroundZFor3DCoord(p2.x, p2.y, p2.z + 1.0f, &f2) + 1.0f;
    if (f2 == 0) {
        CPopulation_RemovePed(reinterpret_cast<s32>(man));
        CPopulation_RemovePed(reinterpret_cast<s32>(woman));
        return;
    }
    woman->m_matrix.pos.x = p2.x;
    woman->m_matrix.pos.y = p2.y;
    woman->m_matrix.pos.z = (gz2 > p2.z) ? gz2 : p2.z;
    CEntity* nearby[3];
    ZeroMemory(nearby, 0, sizeof(nearby));
    f32 womanRadius = static_cast<CPedModelInfo*>(CModelInfo::ms_modelInfoPtrs[womanModel])->GetColModel()->m_boundSphere.m_fRadius;
    FUN_00406e18(womanRadius, &p2, 3, nearby);
    for (s32 i = 0; i < 3; i++) {
        if (nearby[i] != NULL && nearby[i] != man && nearby[i] != woman) {
            CPopulation_RemovePed(reinterpret_cast<s32>(man));
            CPopulation_RemovePed(reinterpret_cast<s32>(woman));
            return;
        }
    }
    CVisibilityPlugins_SetClumpAlpha(reinterpret_cast<u32>(woman->m_pRwObject), 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/population", FUN_002b5990);
#endif
