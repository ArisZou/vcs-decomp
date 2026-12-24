#include "common.h"
#include "CVector.h"
#include "CEntity.h"
#include "CPool.h"
#include "CPed.h"
#include "CAutomobile.h"
#include "CBike.h"
#include "CPad.h"
#include "CParticle.h"
#include "CPlayerInfo.h"
#include "CStats.h"
#include "CTimer.h"
#include "CModelInfo.h"
#include "CCollision.h"

struct CStoredCar {
    s32 m_nModelIndex;       // 0x00
    f32 m_fPosX;             // 0x04
    f32 m_fPosY;             // 0x08
    f32 m_fPosZ;             // 0x0C
    f32 m_fForwardX;         // 0x10
    f32 m_fForwardY;         // 0x14
    f32 m_fForwardZ;         // 0x18
    f32 m_fTractionMultiplier; // 0x1C
    s32 m_nFlags;            // 0x20
    u8 m_nPrimaryColor;      // 0x24
    u8 m_nSecondaryColor;    // 0x25
    u8 m_nTertiaryColor;     // 0x26
    u8 m_nQuaternaryColor;   // 0x27
    u8 m_nExtraColors[4];    // 0x28
    u8 m_nRadioStation;      // 0x2C
    u8 m_nVariationA;        // 0x2D
    u8 m_nVariationB;        // 0x2E
    u8 pad2F;                // 0x2F
};

struct CSector;

// Vehicle wrapper used by script-created garage missions; the actual
// vehicle pointer lives at offset 0x80 (LCS equivalent is +0x68).
struct CSSVehicle {
    u8 m_pad00[0x80];        // 0x00..0x7F
    CVehicle* m_pVehicle;    // 0x80
};

struct GarageNetworkGlobal {
    u8 m_pad00[0x3C];        // 0x00..0x3B
    u16 m_nEntityId;         // 0x3C
};

struct CGarage {
    CEntity* m_pDoor1;       // 0x00
    CEntity* m_pDoor2;       // 0x04
    CVehicle* m_pSSTargetCar; // 0x08
    CSSVehicle* m_pSSVehicle; // 0x0C
    f32 m_fInfX;             // 0x10
    f32 m_fSupX;             // 0x14
    f32 m_fInfY;             // 0x18
    f32 m_fSupY;             // 0x1C
    f32 m_fDoor1X;           // 0x20
    f32 m_fDoor1Y;           // 0x24
    f32 m_fDoor2X;           // 0x28
    f32 m_fDoor2Y;           // 0x2C
    f32 m_fCorner1X;         // 0x30
    f32 m_fCorner1Y;         // 0x34
    f32 m_fInfZ;             // 0x38
    u8 m_nMaxStoredCars;     // 0x3C
    u8 m_eGarageType;        // 0x3D
    u8 m_eGarageState;       // 0x3E
    u8 field_3F;             // 0x3F
    s32 m_bClosingWithoutTargetCar; // 0x40
    s32 m_nTargetModelIndex; // 0x44
    s32 m_bResprayHappened;  // 0x48
    u8 pad4C[0x04];          // 0x4C
    u8 m_bDoor1IsDummy;      // 0x50
    u8 m_bDoor2IsDummy;      // 0x51
    u8 pad52[0x02];          // 0x52
    s32 field_54;            // 0x54
    s32 field_58;            // 0x58
    s32 field_5C;            // 0x5C
    s32 m_bRotatedDoor;      // 0x60
    s32 m_bDeactivated;      // 0x64
    f32 m_vDir1X;            // 0x68
    f32 m_vDir1Y;            // 0x6C
    f32 m_vDir2X;            // 0x70
    f32 m_vDir2Y;            // 0x74
    f32 m_fSupZ;             // 0x78
    u8 pad7C[0x04];          // 0x7C
    CVector m_vecSSGaragePos; // 0x80
    u8 pad8C[0x04];          // 0x8C
    f32 m_fDir1Len;          // 0x90
    f32 m_fDir2Len;          // 0x94
    u32 m_nTimeCrusherCraneActivated; // 0x98
    f32 m_fDoorPos2;         // 0x9C
    f32 m_fDoorHeight;       // 0xA0
    f32 m_fDoor1Z;           // 0xA4
    f32 m_fDoor2Z;           // 0xA8
    u32 m_nTimeToStartAction; // 0xAC
    u8 field_B0;             // 0xB0
    u8 padB1[0x03];          // 0xB1
    CEntity* m_pTarget;      // 0xB4
    u8 field_B8;             // 0xB8
    u8 padB9[0x03];          // 0xB9
    s32 m_bSSGarageAcceptedVehicle; // 0xBC
    s32 m_bLocked;           // 0xC0
    u8 m_nSSGarageState;     // 0xC4
    u8 padC5[0x03];          // 0xC5
    s32 m_bSSGarageStateChanging; // 0xC8
    u8 padCC[0x04];          // 0xCC
};

enum eGarageState {
    GS_FULLYCLOSED,
    GS_OPENED,
    GS_CLOSING,
    GS_OPENING,
    GS_OPENEDCONTAINSCAR,
    GS_CLOSEDCONTAINSCAR,
    GS_AFTERDROPOFF,
    GS_WAITINGFORCAR
};

enum eGarageType {
    GARAGE_NONE,
    GARAGE_MISSION,
    GARAGE_BOMBSHOP1,
    GARAGE_BOMBSHOP2,
    GARAGE_BOMBSHOP3,
    GARAGE_RESPRAY,
    GARAGE_COLLECTORSITEMS,
    GARAGE_COLLECTSPECIFICCARS,
    GARAGE_COLLECTCARS_1,
    GARAGE_COLLECTCARS_2,
    GARAGE_COLLECTCARS_3,
    GARAGE_FORCARTOCOMEOUTOF,
    GARAGE_CRATE_GARAGE,
    GARAGE_CRUSHER,
    GARAGE_MISSION_KEEPCAR,
    GARAGE_FOR_SCRIPT_TO_OPEN,
    GARAGE_HIDEOUT_ONE,
    GARAGE_HIDEOUT_TWO,
    GARAGE_HIDEOUT_THREE,
    GARAGE_FOR_SCRIPT_TO_OPEN_AND_CLOSE,
    GARAGE_KEEPS_OPENING_FOR_SPECIFIC_CAR,
    GARAGE_MISSION_KEEPCAR_REMAINCLOSED,
    GARAGE_COLLECTCARS_4,
    GARAGE_FOR_SCRIPT_TO_OPEN_FOR_CAR,
    GARAGE_HIDEOUT_FOUR,
    GARAGE_HIDEOUT_FIVE,
    GARAGE_HIDEOUT_SIX,
    GARAGE_HIDEOUT_SEVEN,
    GARAGE_HIDEOUT_EIGHT,
    GARAGE_HIDEOUT_NINE,
    GARAGE_HIDEOUT_TEN,
    GARAGE_HIDEOUT_ELEVEN,
    GARAGE_HIDEOUT_TWELVE
};

// Values used by the garage vehicle-acceptance checks (see CPed state/objective).
enum {
    PED_DRIVING = 0x37,
    OBJECTIVE_LEAVE_CAR = 0x10
};

extern "C" {
    extern s32 D_0048A688[];
    extern u32 gScriptTextState[] __asm__("D_00487450");
    extern u16 ms_nCurrentScanCode __asm__("D_00486468");
    extern u32 ms_modelInfoPtrs __asm__("D_00486518");
    extern u8* D_00489250;
    extern CPool* ms_pPedPool __asm__("D_00487A94");
    extern CPool* ms_pVehiclePool __asm__("D_00487A98");
    extern CPool* ms_pObjectPool __asm__("D_00487AA4");
    extern CPool* gDummyPool __asm__("D_00487AAC");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern u32 m_FrameCounter __asm__("D_004CD124");
    extern u8 D_004CD40C;
    extern s32 D_004CD46C;
    extern s32 CStats_WantedStarsEvaded __asm__("D_004CD478");
    extern s32 D_004CD47C;
    extern f32 D_004CD4B4;
    extern s32 D_0048743C;
    extern s32 D_00487440;
    extern s32 D_00487460;
    extern u32 D_00487464;
    extern u8 D_00487468;
    extern u32 D_0048746C;
    extern void* gTextObject __asm__("D_0048A2A0");
    extern void* TheHud __asm__("D_0048F374");
    extern f32 D_004C7F70;
    extern u8 D_004E4910[];
    extern CPlayerInfo D_004E4910_Players[] __asm__("D_004E4910");
    extern s32 CPlayerInfo_m_nMoney __asm__("D_004E49CC");
    extern u8 gScriptStoredCars[] __asm__("D_0050F980");
    extern u8 DMAudio[] __asm__("D_00520D60");
    extern GarageNetworkGlobal* gNetworkSession __asm__("D_006EDF34");
    extern u8 D_006F44D0[];
    extern CPlaceable TheCamera __asm__("D_006F44D0");
    extern f32 TheCamera_m_matrix_pos_x __asm__("D_006F4500");
    extern f32 TheCamera_m_matrix_pos_y __asm__("D_006F4504");
    extern f32 TheCamera_m_matrix_pos_z __asm__("D_006F4508");
    extern f32 TheCamera_m_matrix_pos_w __asm__("D_006F450C");
    extern CGarage* TheCamera_pToGarageWeAreIn __asm__("D_006F4CCC");
    extern CGarage* TheCamera_pToGarageWeAreInForHackAvoidFirstPerson __asm__("D_006F4CD0");
    extern const char D_004C7E48[];
    extern const char D_004C7E50[];
    extern const char D_004C7E58[];
    extern const char D_004C7E60[];
    extern const char D_004C7E68[];
    extern const char D_004C7E70[];
    extern const char D_004C7E78[];
    extern const char D_004C7E80[];
    extern const char D_004C7EA8[];
    extern const char D_004C7EB0[];
    extern const char D_004C7EB8[];
    extern const char D_004C7EC0[];
    extern const char D_004C7ED0[];
    extern const char D_004C7ED8[];
    extern const char D_004C7EE0[];
    extern const char D_004C7EE8[];
    extern const char D_004C7EF0[];
    extern const char D_004C7EF8[];
    extern const char D_004C7F00[];
    extern const char D_004C7F28[];
    extern const char D_004C7F68[];
    extern const char D_004C8008[];

    void FUN_0014df68(void* autoVeh);
    void FUN_00152398(void* autoVeh);
    void FUN_00152650(void* autoVeh);
    void CloseAllDoors(void* autoVeh) __asm__("FUN_00152908");
    void CWorld_Add(void* ent) __asm__("FUN_0018f8f8");
    void CWorld_Remove(void* ent, s32 flag) __asm__("FUN_0018fa50");
    void CWorld_ClearScanCodes(void) __asm__("FUN_001943b8");
    void CWorld_FindObjectsIntersectingCube(const CVector* minPt, const CVector* maxPt, s16* count, s32 maxCount, CEntity** out, s32 a, s32 b, s32 c) __asm__("FUN_00195880");
    void CWorld_CallOffChaseForArea(f32 minX, f32 minY, f32 maxX, f32 maxY) __asm__("FUN_00198e30");
    void* FUN_0019c200(void* mem, s32 mi, s32 createdBy);
    s32 IsBoatModel(s32 mi) __asm__("FUN_001a7d68");
    s32 IsCarModel(s32 mi) __asm__("FUN_001a7e08");
    s32 IsTrainModel(s32 mi) __asm__("FUN_001a7ea0");
    s32 IsBikeModel(s32 mi) __asm__("FUN_001a7f38");
    s32 IsBmxModel(s32 mi) __asm__("FUN_001a7fd0");
    s32 IsHeliModel(s32 mi) __asm__("FUN_001a8068");
    s32 IsPlaneModel(s32 mi) __asm__("FUN_001a8100");
    void CPed_InflictDamage(f32 range, void* player, s32 a, s32 b, s32 c, s32 d, s32 e) __asm__("FUN_001d7940");
    void CParticle_AddParticleColor(s32 a, s32 b, f32* pos, f32* dir, s32 c, u32* col, s32 d, s32 e, s32 f) __asm__("FUN_001e9078");
    void FUN_0024a150(CVector* out);
    CVectorPad FindPlayerCoors(void) __asm__("FUN_0024a150");
    void* FUN_0024a2d0(void);
    void* FUN_0024a430(void);
    CVehicle* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
    CPed* FindPlayerPed(void) __asm__("FUN_0024a430");
    void FUN_0024a8c0(void* playerInfo, void* veh);
    void* CBmx_Construct(void* mem, s32 mi, s32 createdBy) __asm__("FUN_0024ebc8");
    s32 CTheScripts_IsPlayerOnAMission(void) __asm__("FUN_00255da8");
    s32 IsCarSprayable(void* veh) __asm__("FUN_0025cf90");
    void TriggerMessage(const char* key, s32 a, s32 time, s32 b) __asm__("FUN_0025d090");
    void GivePlayerDetonator(void) __asm__("FUN_0025d6c8");
    s32 CountCarsInHideoutGarage(u8 garageType) __asm__("FUN_0025d900");
    s32 FindSafeHouseIndexForGarageType(u8 garageType) __asm__("FUN_0025df78");
    s32 CGarages_IsModelIndexADoor(s16 mi) __asm__("FUN_0025e6a0");
    void* GetPad(s32 pad) __asm__("FUN_002852a8");
    void FUN_0028b0a0(void);
    void* AllocMemory(s32 size) __asm__("FUN_002bd148");
    void* FUN_002e62e8(void* mem, s32 mi, s32 createdBy);
    void DMAudio_PlayOneShot(f32 a, f32 b, void* audio, s32 c, s32 d) __asm__("FUN_002fa458");
    void PlayFrontEndSound(void* audio, s32 sound, s32 flag) __asm__("FUN_002fa808");
    void CHud_SetHelpMessage(void* hud, void* text, s32 a, s32 b, s32 c) __asm__("FUN_0031c180");
    void* CBike_Construct(void* mem, s32 mi, s32 createdBy) __asm__("FUN_00335298");
    void CBike_Fix(void* bike) __asm__("FUN_00345080");
    void FUN_00356288(f32 x, f32 y, f32 z, void* phys);
    void SetFrictionMoveSpeed(void* phys, CVector* spd) __asm__("FUN_003562c0");
    void CEntity_RegisterReference(void* ent, void* ref) __asm__("FUN_0036d480");
    void CleanUpOldReference(void* ent, void* ref) __asm__("FUN_0036d4f8");
    void SetCameraDirectlyInFrontForFollowPed_CamOnAString(void* cam) __asm__("FUN_0037c2c8");
    void FUN_003aaed8(void* wanted);
    void CWanted_ResetPolicePursuit(CWanted* wanted) __asm__("FUN_003aaed8");
    void FUN_003b0130(void* msg, s32 time, s32 a, s32 val, s32 b, s32 c, s32 d, s32 e);
    void UpdateRwFrame(void* ent) __asm__("FUN_003c3208");
    void CStreaming_RequestModel(s32 mi, s32 a, const char* name) __asm__("FUN_003cb900");
    s32 CStreaming_HasModelLoaded(s32 mi) __asm__("FUN_003cba78");
    void* CVehicle_NewFromPool(s32 size) __asm__("FUN_003e68e0");
    s32 CVehicle_CanBeDeleted(void* veh) __asm__("FUN_003e69f0");
    void DestroyVehicleAndDriverAndPassengers(void* veh) __asm__("FUN_003e9ec8");
    void FUN_003f3398(void* veh);
    void CVehicle_SetDriver(void* veh, s32 a) __asm__("FUN_003f3918");
    u32 FUN_003f4848(void* door);
    void* FUN_003f4c68(void* mem, s32 mi, s32 createdBy);
    void* Text_Get(void* gxt, const char* key) __asm__("FUN_003fb1a8");
    void* CText_Construct(void* mem) __asm__("FUN_003fb340");
    void* FUN_00401b58(void* mem, s32 mi, s32 createdBy);
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    void* CAutomobile_Construct(void* mem, s32 mi, s32 createdBy, s32 d) __asm__("FUN_001337f0");
    f32 GameCos(f32 x) __asm__("FUN_0044a0e0");
    f32 GameSin(f32 x) __asm__("FUN_0044a2d0");
    f32 PowF(f32 a, f32 b) __asm__("FUN_0044aa28");
    void CHud_Alloc(void) __asm__("FUN_00470cf8");
    void CPlaceable_SetPosn(f32 x, f32 y, f32 z, void* ent) __asm__("FUN_00472688");
    CSector* CWorld_GetSector(s32 x, s32 y) __asm__("FUN_00472698");
    u8 CPool_GetObjectIndex(CPool* pool, void* ent) __asm__("FUN_00472e20");
    s32 CPool_GetIndex(CPool* pool, void* ent) __asm__("FUN_00478928");
    s32 FUN_004789c0(CPool* pool);
    s32 FUN_004789e0(CPool* pool);
    u8 FUN_0047fab0(CPool* pool, void* ent);

#ifdef NON_MATCHING
    CGarage* CGarage_Construct(CGarage* garage) __asm__("FUN_0041e658");
#else
    CGarage* FUN_0041e658(CGarage* garage);
#endif
    void CGarage_Update(CGarage* garage) __asm__("FUN_0041e738");
    void CGarage_UpdateRespray(CGarage* garage) __asm__("FUN_0041ea90");
    void CGarage_UpdateBombShop(CGarage* garage) __asm__("FUN_0041fc10");
    void CGarage_UpdateMission(CGarage* garage) __asm__("FUN_00420468");
    void CGarage_UpdateCollectCars(CGarage* garage) __asm__("FUN_00420860");
    void CGarage_UpdateCollectCars2(CGarage* garage) __asm__("FUN_00420de8");
    void CGarage_UpdateCollectCars3(CGarage* garage) __asm__("FUN_00420f78");
    void CGarage_UpdateCrusher(CGarage* garage) __asm__("FUN_00421320");
    void CGarage_UpdateCrateGarage(CGarage* garage) __asm__("FUN_004219a0");
    void CGarage_UpdateCrusherDoor(CGarage* garage) __asm__("FUN_00421d98");
    void CGarage_UpdateHideoutTwo(CGarage* garage) __asm__("FUN_00421e60");
    void CGarage_UpdateHideout(CGarage* garage) __asm__("FUN_00421fc0");
    void CGarage_UpdateHideoutThree(CGarage* garage) __asm__("FUN_00422478");
    void CGarage_UpdateMissionKeepCarRemainClosed(CGarage* garage) __asm__("FUN_00422758");
    s32 CGarage_IsStaticPlayerCarEntirelyInside(CGarage* garage) __asm__("FUN_00422930");
    s32 CGarage_IsEntityEntirelyInside3D(f32 margin, CGarage* garage, CEntity* ent) __asm__("FUN_00422b18");
    s32 CGarage_IsEntityEntirelyOutside(f32 margin, CGarage* garage, CEntity* ent) __asm__("FUN_00422d48");
    s32 CGarage_IsGarageEmpty(CGarage* garage) __asm__("FUN_00422f40");
    s32 FUN_00423020(CGarage* garage);
    s32 CGarage_IsEntityTouching3D(CGarage* garage, CEntity* ent) __asm__("FUN_00423078");
    s32 CGarage_EntityHasASphereWayOutsideGarage(f32 margin, CGarage* garage, CEntity* ent) __asm__("FUN_00423288");
    s32 CGarage_IsAnyOtherCarTouchingGarage(CGarage* garage, CVehicle* pException) __asm__("FUN_00423408");
    void CGarage_ThrowCarsNearDoorOutOfGarage(CGarage* garage, CVehicle* pException) __asm__("FUN_00423628");
    s32 CGarage_IsAnyOtherPedTouchingGarage(CGarage* garage, CPed* pException) __asm__("FUN_00423978");
    s32 CGarage_IsAnyCarBlockingDoor(CGarage* garage) __asm__("FUN_00423b80");
    s32 CGarage_CountCarsWithCenterPointWithinGarage(CGarage* garage, CEntity* pException) __asm__("FUN_00423d78");
    void CGarage_RemoveCarsBlockingDoorNotInside(CGarage* garage) __asm__("FUN_00423e88");
    void CGarage_UpdateDoorsHeight(CGarage* garage) __asm__("FUN_00423fe8");
    void CGarage_BuildRotatedDoorMatrix(f32 fPosition, CGarage* garage, CEntity* pDoor) __asm__("FUN_00424270");
    void CGarage_UpdateCrusherAngle(CGarage* garage) __asm__("FUN_00424350");
    void CGarage_RefreshDoorPointers(CGarage* garage, s32 bCreate) __asm__("FUN_00424490");
#ifdef NON_MATCHING
    bool CGarage_DoesCraigNeedThisCar(CGarage* garage, s32 modelIndex, s32 unused, s32 listIndex) __asm__("FUN_00424648");
    s32 CGarage_MarkThisCarAsCollectedForCraig(CGarage* garage, s32 modelIndex) __asm__("FUN_004246c8");
#else
    bool FUN_00424648(CGarage* garage, s32 mi, s32 unused, s32 idx);
    s32 FUN_004246c8(CGarage* garage, s32 mi);
#endif
    void FUN_00424790(CGarage* garage);
    void FUN_004247c0(CGarage* garage);
#ifdef NON_MATCHING
    f32 CGarage_CalcDistToGarageRectangleSquared(f32 x, f32 y, CGarage* garage) __asm__("FUN_004247e8");
#else
    f32 FUN_004247e8(f32 x, f32 y, CGarage* garage);
#endif
    f32 CGarage_CalcSmallestDistToGarageDoorSquared(f32 x, f32 y, CGarage* garage) __asm__("FUN_00424858");
    void CGarage_FindDoorsEntities(CGarage* garage) __asm__("FUN_00424958");
    void CGarage_FindDoorsEntitiesSectorList(CGarage* garage, CPtrListDoubleLink* list, s32 isDummy) __asm__("FUN_00424c98");
    void CGarage_StoreAndRemoveCarsForThisHideout(CGarage* garage, CStoredCar* cars, s32 maxCars) __asm__("FUN_00424e18");
#ifdef NON_MATCHING
    s32 CGarage_RestoreCarsForThisHideout(CGarage* garage, CStoredCar* cars) __asm__("FUN_00425058");
#else
    s32 FUN_00425058(CGarage* garage, CStoredCar* cars);
#endif
    void CGarage_TidyUpGarage(CGarage* garage) __asm__("FUN_004250f8");
    void CGarage_TidyUpGarageClose(CGarage* garage) __asm__("FUN_00425268");
    void CGarage_PlayerArrestedOrDied(CGarage* garage) __asm__("FUN_004254e0");
    void CGarage_CenterCarInGarage(CGarage* garage, CVehicle* pVehicle) __asm__("FUN_00425578");
#ifdef NON_MATCHING
    s32 CGarage_IsPointInsideGarage(CGarage* garage, const CVector& pos) __asm__("FUN_004256f8");
    s32 CGarage_IsPointInsideGarageWithMargin(f32 margin, CGarage* garage, const CVector& pos) __asm__("FUN_004257c8");
#else
    s32 FUN_004256f8(CGarage* garage, const CVector& pos);
    s32 FUN_004257c8(f32 margin, CGarage* garage, const CVector& pos);
#endif
    s32 FUN_004258a8(CGarage* garage);
    void CStoredCar_StoreCar(CStoredCar* out, CVehicle* pVehicle) __asm__("FUN_004258c0");
    CVehicle* CStoredCar_RestoreCar(CStoredCar* car) __asm__("FUN_00425b68");
}



static inline f32 SqrtF(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 AbsF(f32 x) {
    f32 res;
    __asm__("abs.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 MinF(f32 a, f32 b) {
    f32 res;
    __asm__("min.s\t%0,%1,%2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}

static inline f32 MaxF(f32 a, f32 b) {
    f32 res;
    __asm__("max.s\t%0,%1,%2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}

static inline u8* GetPoolSlot(CPool* pool, s32 idx, s32 slotSize) {
    if (idx >= 0 && idx < pool->m_nSize && !(pool->m_byteMap[idx] & 0x80)) {
        return (u8*)pool->m_pSlots + idx * slotSize;
    }
    return NULL;
}

static inline CVector TransformSphere(const f32* m, const f32* s) {
    CVector out;
    out.x = m[0] * s[0] + m[4] * s[1] + m[8] * s[2] + m[12];
    out.y = m[1] * s[0] + m[5] * s[1] + m[9] * s[2] + m[13];
    out.z = m[2] * s[0] + m[6] * s[1] + m[10] * s[2] + m[14];
    return out;
}

static inline CVector TransformSphere(const CMatrix& m, const CVector& s) {
    CVector out;
    out.x = m.right.x * s.x + m.up.x * s.y + m.at.x * s.z + m.pos.x;
    out.y = m.right.y * s.x + m.up.y * s.y + m.at.y * s.z + m.pos.y;
    out.z = m.right.z * s.x + m.up.z * s.y + m.at.z * s.z + m.pos.z;
    return out;
}

static inline void UpdateDoorRW(CEntity* pDoor) {
    pDoor->UpdateRW();
    pDoor->UpdateRwFrame();
}

#ifdef NON_MATCHING
CGarage* CGarage_Construct(CGarage* garage) {
    u32* words = reinterpret_cast<u32*>(garage);
    words[0] = 0;
    garage->m_nMaxStoredCars = 4;
    for (s32 i = 1; i <= 14; i++) {
        words[i] = 0;
    }
    garage->m_eGarageType = 0;
    garage->m_eGarageState = 0;
    for (s32 i = 16; i <= 19; i++) {
        words[i] = 0;
    }
    garage->m_bDoor1IsDummy = 0;
    garage->m_bDoor2IsDummy = 0;
    for (s32 i = 21; i <= 30; i++) {
        words[i] = 0;
    }
    garage->m_vecSSGaragePos.x = 0.0f;
    garage->m_vecSSGaragePos.y = 0.0f;
    garage->m_vecSSGaragePos.z = 0.0f;
    for (s32 i = 36; i <= 43; i++) {
        words[i] = 0;
    }
    garage->field_B0 = 0;
    words[45] = 0;
    garage->field_B8 = 0;
    words[47] = 0;
    words[48] = 0;
    garage->m_nSSGarageState = 0;
    words[50] = 0;
    return garage;
}
#else
CGarage* FUN_0041e658(CGarage* garage) {
    u32* p = (u32*)garage;
    p[0] = 0;
    garage->m_nMaxStoredCars = 4;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;
    p[14] = 0;
    garage->m_eGarageType = 0;
    garage->m_eGarageState = 0;
    p[16] = 0;
    p[17] = 0;
    p[18] = 0;
    p[19] = 0;
    garage->m_bDoor1IsDummy = 0;
    garage->m_bDoor2IsDummy = 0;
    p[21] = 0;
    p[22] = 0;
    p[23] = 0;
    p[24] = 0;
    p[25] = 0;
    p[26] = 0;
    p[27] = 0;
    p[28] = 0;
    p[29] = 0;
    p[30] = 0;
    CVector* ssPos = &garage->m_vecSSGaragePos;
    *(u32*)&garage->m_vecSSGaragePos.x = 0;
    *(u32*)&ssPos->y = 0;
    *(u32*)&ssPos->z = 0;
    p[36] = 0;
    p[37] = 0;
    p[38] = 0;
    p[39] = 0;
    p[40] = 0;
    p[41] = 0;
    p[42] = 0;
    p[43] = 0;
    garage->field_B0 = 0;
    p[45] = 0;
    garage->field_B8 = 0;
    p[47] = 0;
    p[48] = 0;
    garage->m_nSSGarageState = 0;
    p[50] = 0;
    return garage;
}
#endif

#ifdef NON_MATCHING
void CGarage_Update(CGarage* garage) {
    if (garage->m_eGarageType != GARAGE_FORCARTOCOMEOUTOF &&
        garage->m_eGarageState != GS_AFTERDROPOFF &&
        garage->m_eGarageState != GS_WAITINGFORCAR) {
        if (FindPlayerPed() != NULL && garage->m_bDeactivated == 0) {
            if (CGarage_IsEntityEntirelyInside3D(0.25f, garage, FindPlayerPed())) {
                D_004CD40C = 1;
                TheCamera_pToGarageWeAreIn = garage;
            }

            CVehicle* vehicle = FindPlayerVehicle();
            if (vehicle != NULL) {
                if (!CGarage_IsEntityEntirelyOutside(0.0f, garage, vehicle)) {
                    TheCamera_pToGarageWeAreInForHackAvoidFirstPerson = garage;
                }
                if (vehicle->m_nModelIndex == 0xF4) {
                    const CVectorPad& pos = vehicle->GetPosition();
                    if (pos.x > garage->m_fInfX - 0.5f && pos.x < garage->m_fSupX + 0.5f &&
                        pos.y > garage->m_fInfY - 0.5f && pos.y < garage->m_fSupY + 0.5f) {
                        D_004CD40C = 1;
                        TheCamera_pToGarageWeAreIn = garage;
                    }
                }
            }
        }
    }

    if (garage->m_nTargetModelIndex != 0 && garage->m_eGarageState == GS_FULLYCLOSED) {
        return;
    }

    if (garage->m_bRotatedDoor != 0) {
        if (garage->m_eGarageState == GS_OPENING) {
            if (garage->m_pDoor1 != NULL &&
                FindPlayerPed()->m_pCurrentPhysSurface == garage->m_pDoor1) {
                garage->m_pDoor1->m_bFlag9 = 0;
            }
            if (garage->m_pDoor2 != NULL &&
                FindPlayerPed()->m_pCurrentPhysSurface == garage->m_pDoor2) {
                garage->m_pDoor2->m_bFlag9 = 0;
            }
        } else if (garage->m_eGarageState == GS_OPENED) {
            if (garage->m_pDoor1 != NULL) {
                garage->m_pDoor1->m_bFlag9 = 1;
            }
            if (garage->m_pDoor2 != NULL) {
                garage->m_pDoor2->m_bFlag9 = 1;
            }
        }
    }

    switch (garage->m_eGarageType) {
    case GARAGE_MISSION: CGarage_UpdateMission(garage); break;
    case GARAGE_BOMBSHOP1:
    case GARAGE_BOMBSHOP2:
    case GARAGE_BOMBSHOP3: CGarage_UpdateBombShop(garage); break;
    case GARAGE_RESPRAY: CGarage_UpdateRespray(garage); break;
    case GARAGE_COLLECTORSITEMS:
    case GARAGE_COLLECTSPECIFICCARS:
    case GARAGE_COLLECTCARS_1:
    case GARAGE_KEEPS_OPENING_FOR_SPECIFIC_CAR: CGarage_UpdateCollectCars(garage); break;
    case GARAGE_COLLECTCARS_2: CGarage_UpdateCollectCars2(garage); break;
    case GARAGE_COLLECTCARS_3: CGarage_UpdateCollectCars3(garage); break;
    case GARAGE_FORCARTOCOMEOUTOF: CGarage_UpdateCrusher(garage); break;
    case GARAGE_CRATE_GARAGE:
    case GARAGE_FOR_SCRIPT_TO_OPEN_AND_CLOSE: CGarage_UpdateCrateGarage(garage); break;
    case GARAGE_CRUSHER: CGarage_UpdateCrusherDoor(garage); break;
    case GARAGE_MISSION_KEEPCAR:
    case GARAGE_FOR_SCRIPT_TO_OPEN:
    case GARAGE_HIDEOUT_ONE:
    case GARAGE_COLLECTCARS_4:
    case GARAGE_FOR_SCRIPT_TO_OPEN_FOR_CAR:
    case GARAGE_HIDEOUT_FOUR:
    case GARAGE_HIDEOUT_FIVE:
    case GARAGE_HIDEOUT_SIX:
    case GARAGE_HIDEOUT_SEVEN:
    case GARAGE_HIDEOUT_EIGHT:
    case GARAGE_HIDEOUT_NINE:
    case GARAGE_HIDEOUT_TEN: CGarage_UpdateHideout(garage); break;
    case GARAGE_HIDEOUT_TWO: CGarage_UpdateHideoutTwo(garage); break;
    case GARAGE_HIDEOUT_THREE: CGarage_UpdateHideoutThree(garage); break;
    case GARAGE_MISSION_KEEPCAR_REMAINCLOSED: CGarage_UpdateMissionKeepCarRemainClosed(garage); break;
    }
}

void CGarage_UpdateRespray(CGarage* garage) {
    switch (garage->m_eGarageState) {
    case GS_FULLYCLOSED: {
        garage->m_fDoorPos2 = 0.0f;
        if (m_snTimeInMilliseconds > garage->m_nTimeToStartAction) {
            garage->m_eGarageState = GS_OPENING;
            PlayFrontEndSound(DMAudio, 0x41, 1);
            bool bTakeMoney = false;
            if (FindPlayerPed()->m_nWantedLevel != 0) {
                bTakeMoney = true;
                CStats::WantedStarsEvaded += FindPlayerPed()->m_nWantedLevel;
                FindPlayerPed()->GetWanted()->m_nMinChaos = FindPlayerPed()->GetWanted()->m_nChaos;
                FindPlayerPed()->GetWanted()->m_nMinWantedLevel = FindPlayerPed()->GetWanted()->m_nWantedLevel;
                FindPlayerPed()->GetWanted()->m_nLastTimeSuspended = m_snTimeInMilliseconds;
                FindPlayerPed()->GetWanted()->m_nChaos = 0;
                FindPlayerPed()->GetWanted()->m_nWantedLevel = 0;
                CWanted_ResetPolicePursuit(FindPlayerPed()->GetWanted());
            }
            CPad::GetPad(0)->DisablePlayerControls &= ~4;
            FindPlayerPed()->GetWanted()->m_bIgnoredByCops = false;

            bool bChangedColour = false;
            if (FindPlayerVehicle() != NULL &&
                (FindPlayerVehicle()->m_vehType == 0 ||
                 FindPlayerVehicle()->m_vehType == 6 ||
                 FindPlayerVehicle()->m_vehType == 8 ||
                 FindPlayerVehicle()->m_vehType == 9)) {
                if (FindPlayerVehicle()->m_fHealth / FindPlayerVehicle()->m_fMaxHealth < 0.97f) {
                    bTakeMoney = true;
                }
                FindPlayerVehicle()->m_fHealth = FindPlayerVehicle()->m_fMaxHealth;

                switch (FindPlayerVehicle()->m_vehType) {
                case 0:
                    static_cast<CAutomobile*>(FindPlayerVehicle())->m_fFireBlowUpTimer = 0.0f;
                    static_cast<CAutomobile*>(FindPlayerVehicle())->Fix();
                    CloseAllDoors(FindPlayerVehicle());
                    FUN_00152398(FindPlayerVehicle());
                    FUN_00152650(FindPlayerVehicle());
                    break;
                case 6:
                    static_cast<CBike*>(FindPlayerVehicle())->m_fFireBlowUpTimer = 0.0f;
                    CBike_Fix(static_cast<CBike*>(FindPlayerVehicle()));
                    break;
                case 8:
                    static_cast<CBike*>(FindPlayerVehicle())->m_fFireBlowUpTimer = 0.0f;
                    CBike_Fix(static_cast<CBike*>(FindPlayerVehicle()));
                    break;
                case 9:
                    static_cast<CAutomobile*>(FindPlayerVehicle())->m_fFireBlowUpTimer = 0.0f;
                    typedef void (*FixVehicleFn)(CVehicle*);
                    ((FixVehicleFn)((void**)FindPlayerVehicle()->m_vtable)[0xEC / 4])(FindPlayerVehicle());
                    break;
                }

                FindPlayerVehicle()->m_nDoorLock = 1;
                CStats::Sprayings++;
                if (FindPlayerVehicle()->m_matrix.at.z < 0.0f) {
                    FindPlayerVehicle()->m_matrix.at.x = -FindPlayerVehicle()->m_matrix.at.x;
                    FindPlayerVehicle()->m_matrix.at.y = -FindPlayerVehicle()->m_matrix.at.y;
                    FindPlayerVehicle()->m_matrix.at.z = -FindPlayerVehicle()->m_matrix.at.z;
                    FindPlayerVehicle()->m_matrix.right.x = -FindPlayerVehicle()->m_matrix.right.x;
                    FindPlayerVehicle()->m_matrix.right.y = -FindPlayerVehicle()->m_matrix.right.y;
                    FindPlayerVehicle()->m_matrix.right.z = -FindPlayerVehicle()->m_matrix.right.z;
                }

                bool bCanChangeColour =
                    FindPlayerVehicle()->m_vehType == 0 ||
                    FindPlayerVehicle()->m_vehType == 6 ||
                    FindPlayerVehicle()->m_vehType == 8 ||
                    FindPlayerVehicle()->m_vehType == 9;
                if (bCanChangeColour && FindPlayerVehicle()->m_bFixedColour) {
                    bCanChangeColour = false;
                }

                if (bCanChangeColour) {
                    s16 tries = 0;
                    s8 origCol = FindPlayerVehicle()->m_currentColour1;
                    FUN_003f3398(FindPlayerVehicle());
                    bChangedColour = true;
                    while (bChangedColour &&
                           FindPlayerVehicle()->m_currentColour1 == origCol) {
                        FUN_003f3398(FindPlayerVehicle());
                        tries++;
                        bChangedColour = (tries < 10);
                    }

                    if (bChangedColour) {
                        u32 col32 = FindPlayerVehicle()->m_nColIndices1_32;
                        f32 dx = garage->m_fSupX - garage->m_fInfX;
                        f32 dy = garage->m_fSupY - garage->m_fInfY;
                        CVectorPad corners[4] = {
                            CVectorPad(garage->m_fInfX, garage->m_fInfY, 0.0f),
                            CVectorPad(garage->m_fInfX, garage->m_fSupY, 0.0f),
                            CVectorPad(garage->m_fSupX, garage->m_fInfY, 0.0f),
                            CVectorPad(garage->m_fSupX, garage->m_fSupY, 0.0f)
                        };
                        CVectorPad mids[4] = {
                            CVectorPad(garage->m_fInfX + dx * 0.5f, garage->m_fInfY, 0.0f),
                            CVectorPad(garage->m_fInfX, garage->m_fInfY + dy * 0.5f, 0.0f),
                            CVectorPad(garage->m_fInfX + dx * 0.5f, garage->m_fSupY, 0.0f),
                            CVectorPad(garage->m_fSupX, garage->m_fInfY + dy * 0.5f, 0.0f)
                        };

                        s32 bestCorner = 0;
                        s32 bestMiddle = 0;
                        const CVectorPad& cameraPos = TheCamera.GetPosition();
                        for (s32 k = 1; k < 4; k++) {
                            if ((corners[k] - cameraPos).MagnitudeSqr() <
                                (corners[bestCorner] - cameraPos).MagnitudeSqr()) {
                                bestCorner = k;
                            }
                            if ((mids[k] - cameraPos).MagnitudeSqr() <
                                (mids[bestMiddle] - cameraPos).MagnitudeSqr()) {
                                bestMiddle = k;
                            }
                        }

                        CVectorPad center((garage->m_fInfX + garage->m_fSupX) * 0.5f,
                                          (garage->m_fInfY + garage->m_fSupY) * 0.5f,
                                          0.0f);
                        CVectorPad directionToMiddle = mids[bestMiddle] - center;
                        directionToMiddle.Normalise();
                        CVectorPad perpendicular =
                            CrossProduct(directionToMiddle, CVectorPad(0.0f, 0.0f, 1.0f));
                        CVectorPad origin = mids[bestMiddle] - directionToMiddle * 0.5f;
                        f32 dirMultiplier =
                            (corners[bestCorner] - mids[bestMiddle]).Magnitude();

                        RwRGBA particleColor;
                        particleColor.red = (u8)(col32 & 0xFF);
                        particleColor.green = (u8)((col32 >> 8) & 0xFF);
                        particleColor.blue = (u8)((col32 >> 16) & 0xFF);
                        particleColor.alpha = 0x96;

                        for (s16 i = 0; i < 200; i++) {
                            CVectorPad pos = origin;
                            f32 lateral = RandFloat01() * 2.0f - 1.0f;
                            pos += perpendicular * (lateral * dirMultiplier);
                            f32 forward = RandFloat01() * -6.4f + 0.4f;
                            pos += directionToMiddle * forward;
                            pos.z = garage->m_fInfZ - 0.4f + 0.4f * RandFloat01();
                            CVectorPad dir = directionToMiddle * 0.04f;
                            CParticle::AddParticle(PARTICLE_GARAGEPAINT_SPRAY, pos, dir, NULL,
                                                   0.0f, particleColor, 0, 0, 0, 0);
                        }
                    }
                }

                CGarage_CenterCarInGarage(garage, FindPlayerVehicle());
            }

            if (!bTakeMoney) {
                if (bChangedColour) {
                    if (GetRandomNumber() & 1) {
                        TriggerMessage(D_004C7E78, -1, 4000, -1);
                    } else {
                        TriggerMessage(D_004C7E80, -1, 4000, -1);
                    }
                }
            } else {
                const char* msg;
                if (D_00487440 == 0) {
                    CStats::AutoPaintingBudget += 100.0f;
                    s32& money = D_004E4910_Players[PlayerInFocus].m_nMoney;
                    money -= 100;
                    if (money < 0) {
                        money = 0;
                    }
                    msg = (FindPlayerVehicle() == NULL || FindPlayerVehicle()->m_vehType != 8)
                              ? D_004C7E60
                              : D_004C7E58;
                } else {
                    msg = (FindPlayerVehicle() == NULL || FindPlayerVehicle()->m_vehType != 8)
                              ? D_004C7E70
                              : D_004C7E68;
                }
                TriggerMessage(msg, -1, 4000, -1);
            }
            garage->m_bResprayHappened = 1;
        }
        break;
    }
    case GS_OPENED: {
        garage->m_fDoorPos2 = garage->m_fDoorHeight;
        if (CGarage_IsStaticPlayerCarEntirelyInside(garage)) {
            if (!IsCarSprayable(FindPlayerVehicle())) {
                TriggerMessage(D_004C7E50, -1, 4000, -1);
                garage->m_eGarageState = GS_OPENEDCONTAINSCAR;
                PlayFrontEndSound(DMAudio, 0x40, 1);
            } else {
                if (D_004E4910_Players[PlayerInFocus].m_nMoney < 100 && D_00487440 == 0) {
                    if (FindPlayerVehicle()->m_fHealth / FindPlayerVehicle()->m_fMaxHealth < 0.97f ||
                        FindPlayerPed()->m_nWantedLevel != 0) {
                        TriggerMessage(D_004C7E48, -1, 4000, -1);
                        garage->m_eGarageState = GS_OPENEDCONTAINSCAR;
                        PlayFrontEndSound(DMAudio, 0x3F, 1);
                        goto check_stream;
                    }
                }
                garage->m_eGarageState = GS_CLOSING;
                CPad::GetPad(0)->DisablePlayerControls |= 4;
                FindPlayerPed()->GetWanted()->m_bIgnoredByCops = true;
            }
        }
    check_stream:
        if (FindPlayerVehicle() == NULL) {
            return;
        }
        if (CGarage_CalcDistToGarageRectangleSquared(FindPlayerVehicle()->GetPosition().x,
                         FindPlayerVehicle()->GetPosition().y, garage) >= 64.0f) {
            return;
        }
        break;
    }
    case GS_CLOSING: {
        if (FindPlayerVehicle() != NULL) {
            CGarage_ThrowCarsNearDoorOutOfGarage(garage, FindPlayerVehicle());
        }
        f32 speed = garage->m_bRotatedDoor ? 0.02f : 0.04f;
        f32 pos = garage->m_fDoorPos2 - ms_fTimeStep * speed;
        if (pos < 0.0f) {
            pos = 0.0f;
        }
        garage->m_fDoorPos2 = pos;
        if (pos == 0.0f) {
            garage->m_eGarageState = GS_FULLYCLOSED;
            garage->m_nTimeToStartAction = m_snTimeInMilliseconds + 2000;
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4A);
            CStats::CheckPointReachedSuccessfully();
        }
        CGarage_UpdateDoorsHeight(garage);
        if (FindPlayerVehicle() != NULL) {
            s32 vehType = FindPlayerVehicle()->m_vehType;
            if (vehType == 6 || vehType == 8) {
                static_cast<CBike*>(FindPlayerVehicle())->m_fFireBlowUpTimer = 0.0f;
            } else if (vehType == 0 || vehType == 9) {
                static_cast<CAutomobile*>(FindPlayerVehicle())->m_fFireBlowUpTimer = 0.0f;
            }
            FindPlayerVehicle()->m_bGarageTurnedLightsOff = 1;
        }
        break;
    }
    case GS_OPENING: {
        f32 speed = garage->m_bRotatedDoor ? 0.015f : 0.035f;
        f32 pos = MinF(garage->m_fDoorPos2 + ms_fTimeStep * speed, garage->m_fDoorHeight);
        garage->m_fDoorPos2 = pos;
        if (pos == garage->m_fDoorHeight) {
            garage->m_eGarageState = GS_OPENEDCONTAINSCAR;
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4B);
        }
        CGarage_UpdateDoorsHeight(garage);
        return;
    }
    case GS_OPENEDCONTAINSCAR: {
        if (FindPlayerVehicle() != NULL) {
            FindPlayerVehicle()->m_bGarageTurnedLightsOff = 0;
        }
        if (FUN_00423020(garage)) {
            garage->m_eGarageState = GS_OPENED;
        }
    }
    default:
        return;
    }
    CWorld_CallOffChaseForArea(garage->m_fInfX - 50.0f, garage->m_fInfY - 50.0f,
                 garage->m_fSupX + 50.0f, garage->m_fSupY + 50.0f);
}
#else
INCLUDE_ASM("asm/nonmatchings/garages", FUN_0041e738);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_0041ea90);
#endif

INCLUDE_ASM("asm/nonmatchings/garages", func_0041FC08);

#ifdef NON_MATCHING
void CGarage_UpdateBombShop(CGarage* garage) {
    if (garage->m_bLocked != 0) {
        CGarage_UpdateDoorsHeight(garage);
        return;
    }
    switch (garage->m_eGarageState) {
    case GS_FULLYCLOSED: {
        if (m_snTimeInMilliseconds <= garage->m_nTimeToStartAction) return;
        u8 type = garage->m_eGarageType;
        if (type == GARAGE_BOMBSHOP3 && !CStreaming_HasModelLoaded(0x16B)) {
            CStreaming_RequestModel(0x16B, 1, D_004C7EC0);
            return;
        }
        if (type == GARAGE_BOMBSHOP2) {
            PlayFrontEndSound(DMAudio, 0x44, 1);
        } else if (type == GARAGE_BOMBSHOP1) {
            PlayFrontEndSound(DMAudio, 0x43, 1);
        } else if (type == GARAGE_BOMBSHOP3) {
            PlayFrontEndSound(DMAudio, 0x45, 1);
        }
        garage->m_eGarageState = GS_OPENING;
        if (D_0048743C == 0) {
            s32& money = D_004E4910_Players[PlayerInFocus].m_nMoney;
            money -= 500;
            if (money < 0) money = 0;
        }
        if (FindPlayerVehicle() != NULL) {
            if (FindPlayerVehicle()->m_vehType == 0) {
                if (FindPlayerVehicle()->m_vehType == 0) {
                    static_cast<CAutomobile*>(FindPlayerVehicle())->m_nBombType =
                        (garage->m_eGarageType - 1) & 7;
                    static_cast<CAutomobile*>(FindPlayerVehicle())->m_pBombRigger = FindPlayerPed();
                }
                for (s32 i = ms_pVehiclePool->m_nSize - 1; i >= 0; i--) {
                    CAutomobile* pCar = ms_pVehiclePool->GetSlot<CAutomobile>(i, 0x8C0);
                    if (pCar != NULL && pCar->m_vehType == 0 &&
                        pCar->m_nEntityStatus == STATUS_WRECKED) {
                        pCar->m_pBombRigger = NULL;
                        pCar->m_pBlowUpEntity = NULL;
                    }
                }
                if (garage->m_eGarageType == GARAGE_BOMBSHOP3) {
                    GivePlayerDetonator();
                }
                CStats::KgsOfExplosivesUsed += 10;
            }
        }
        type = garage->m_eGarageType;
        if (type == GARAGE_BOMBSHOP2) {
            u16 mode = static_cast<u16>(CPad::GetPad(0)->Mode);
            if (mode < 2) {
                if (TheHud == NULL) CHud_Alloc();
                if (gTextObject == NULL) gTextObject = CText_Construct(AllocMemory(5000));
                CHud_SetHelpMessage(TheHud, Text_Get(gTextObject, D_004C7EE0), 0, 0, 1);
            } else if (mode <= 3) {
                if (TheHud == NULL) CHud_Alloc();
                if (gTextObject == NULL) gTextObject = CText_Construct(AllocMemory(5000));
                CHud_SetHelpMessage(TheHud, Text_Get(gTextObject, D_004C7EE8), 0, 0, 1);
            }
        } else if (type == GARAGE_BOMBSHOP1) {
            u16 mode = static_cast<u16>(CPad::GetPad(0)->Mode);
            if (mode < 2) {
                if (TheHud == NULL) CHud_Alloc();
                if (gTextObject == NULL) gTextObject = CText_Construct(AllocMemory(5000));
                CHud_SetHelpMessage(TheHud, Text_Get(gTextObject, D_004C7ED0), 0, 0, 1);
            } else if (mode <= 3) {
                if (TheHud == NULL) CHud_Alloc();
                if (gTextObject == NULL) gTextObject = CText_Construct(AllocMemory(5000));
                CHud_SetHelpMessage(TheHud, Text_Get(gTextObject, D_004C7ED8), 0, 0, 1);
            }
        } else if (type == GARAGE_BOMBSHOP3) {
            if (TheHud == NULL) CHud_Alloc();
            if (gTextObject == NULL) gTextObject = CText_Construct(AllocMemory(5000));
            CHud_SetHelpMessage(TheHud, Text_Get(gTextObject, D_004C7EF0), 0, 0, 1);
        }
        if (D_0048743C == 0) {
            TriggerMessage(D_004C7EF8, -1, 4000, -1);
        } else {
            TriggerMessage(D_004C7F00, -1, 4000, -1);
        }
        CPad::GetPad(0)->DisablePlayerControls &= ~4;
        FindPlayerPed()->GetWanted()->m_bIgnoredByCops = false;
        break;
    }
    case GS_OPENED: {
        CGarage_UpdateDoorsHeight(garage);
        if (!CGarage_IsStaticPlayerCarEntirelyInside(garage)) return;
        CVehicle* pVehicle = FindPlayerVehicle();
        if (FindPlayerVehicle()->m_vehType == 0) {
            if (pVehicle == NULL ||
                static_cast<CAutomobile*>(FindPlayerVehicle())->m_nBombType != 0) {
                TriggerMessage(D_004C7EB8, -1, 4000, -1);
                garage->m_eGarageState = GS_OPENEDCONTAINSCAR;
                PlayFrontEndSound(DMAudio, 0x42, 1);
            } else if (D_0048743C != 0 ||
                       D_004E4910_Players[PlayerInFocus].m_nMoney >= 500) {
                garage->m_eGarageState = GS_CLOSING;
                CPad::GetPad(0)->DisablePlayerControls |= 4;
                FindPlayerPed()->GetWanted()->m_bIgnoredByCops = true;
            } else {
                TriggerMessage(D_004C7EB0, -1, 4000, -1);
                garage->m_eGarageState = GS_OPENEDCONTAINSCAR;
                PlayFrontEndSound(DMAudio, 0x3F, 1);
            }
        } else {
            TriggerMessage(D_004C7EA8, -1, 4000, -1);
            garage->m_eGarageState = GS_OPENEDCONTAINSCAR;
            PlayFrontEndSound(DMAudio, 0x42, 1);
        }
        break;
    }
    case GS_CLOSING: {
        if (FindPlayerVehicle() != NULL) {
            CGarage_ThrowCarsNearDoorOutOfGarage(garage, FindPlayerVehicle());
        }
        f32 speed = garage->m_bRotatedDoor ? 0.02f : 0.04f;
        garage->m_fDoorPos2 = MaxF(0.0f, garage->m_fDoorPos2 - ms_fTimeStep * speed);
        if (garage->m_fDoorPos2 == 0.0f) {
            garage->m_eGarageState = GS_FULLYCLOSED;
            garage->m_nTimeToStartAction = m_snTimeInMilliseconds + 2000;
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4A);
        }
        if (FindPlayerVehicle() != NULL) {
            FindPlayerVehicle()->m_bGarageTurnedLightsOff = 1;
        }
        CGarage_UpdateDoorsHeight(garage);
        if (garage->m_eGarageType == GARAGE_BOMBSHOP3) {
            CStreaming_RequestModel(0x16B, 1, D_004C7EC0);
        }
        break;
    }
    case GS_OPENING: {
        f32 speed = garage->m_bRotatedDoor ? 0.015f : 0.035f;
        garage->m_fDoorPos2 = MinF(garage->m_fDoorPos2 + ms_fTimeStep * speed, garage->m_fDoorHeight);
        if (garage->m_fDoorPos2 == garage->m_fDoorHeight) {
            garage->m_eGarageState = GS_OPENEDCONTAINSCAR;
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4B);
        }
        CGarage_UpdateDoorsHeight(garage);
        break;
    }
    case GS_OPENEDCONTAINSCAR: {
        if (FindPlayerVehicle() != NULL) {
            FindPlayerVehicle()->m_bGarageTurnedLightsOff = 0;
        }
        if (FUN_00423020(garage)) {
            garage->m_eGarageState = GS_OPENED;
        }
        break;
    }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/garages", FUN_0041fc10);
#endif

#ifdef NON_MATCHING
void CGarage_UpdateMission(CGarage* garage) {
    u8 state = garage->m_eGarageState;
    if (state == GS_OPENED) {
        f32 dx1 = FindPlayerCoors().x - (garage->m_fInfX + garage->m_fSupX) * 0.5f;
        f32 dx2 = FindPlayerCoors().x - (garage->m_fInfX + garage->m_fSupX) * 0.5f;
        f32 dy1 = FindPlayerCoors().y - (garage->m_fInfY + garage->m_fSupY) * 0.5f;
        f32 dy2 = FindPlayerCoors().y - (garage->m_fInfY + garage->m_fSupY) * 0.5f;
        if (dx1 * dx2 + dy1 * dy2 > 900.0f) {
            if ((m_FrameCounter & 0x1F) == 0 && !CGarage_IsAnyOtherCarTouchingGarage(garage, NULL)) {
                garage->m_bClosingWithoutTargetCar = 1;
                garage->m_eGarageState = GS_CLOSING;
            }
        } else if (garage->m_pTarget != NULL &&
                   CGarage_IsEntityEntirelyInside3D(0.0f, garage, garage->m_pTarget) &&
                   CGarage_IsEntityEntirelyOutside(2.0f, garage, FindPlayerPed())) {
            CPad::GetPad(0)->DisablePlayerControls |= 4;
            FindPlayerPed()->GetWanted()->m_bIgnoredByCops = true;
            garage->m_eGarageState = GS_CLOSING;
            garage->m_bClosingWithoutTargetCar = 0;
        }
    } else if (state == GS_FULLYCLOSED) {
        CVehicle* pVehicle = FindPlayerVehicle();
        if (pVehicle == garage->m_pTarget && pVehicle != NULL) {
            f32 x = FindPlayerVehicle()->GetPosition().x;
            f32 y = FindPlayerVehicle()->GetPosition().y;
            if (CGarage_CalcDistToGarageRectangleSquared(x, y, garage) < 64.0f) {
                garage->m_eGarageState = GS_OPENING;
            }
        }
    } else if (state == GS_CLOSING) {
        if (garage->m_pTarget != NULL) {
            CGarage_ThrowCarsNearDoorOutOfGarage(garage, static_cast<CVehicle*>(garage->m_pTarget));
        }
        f32 speed = garage->m_bRotatedDoor ? 0.02f : 0.04f;
        garage->m_fDoorPos2 = MaxF(0.0f, garage->m_fDoorPos2 - ms_fTimeStep * speed);
        if (!CGarage_IsEntityEntirelyOutside(1.0f, garage, FindPlayerPed())) {
            garage->m_eGarageState = GS_OPENING;
        } else if (garage->m_fDoorPos2 == 0.0f) {
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4A);
            if (garage->m_bClosingWithoutTargetCar == 0) {
                if (garage->m_pTarget == NULL) {
                    garage->m_eGarageState = GS_FULLYCLOSED;
                } else {
                    garage->m_eGarageState = GS_CLOSEDCONTAINSCAR;
                    DestroyVehicleAndDriverAndPassengers(garage->m_pTarget);
                    garage->m_pTarget = NULL;
                }
                CPad::GetPad(0)->DisablePlayerControls &= ~4;
                FindPlayerPed()->GetWanted()->m_bIgnoredByCops = false;
            } else {
                garage->m_eGarageState = GS_FULLYCLOSED;
            }
        }
        CGarage_UpdateDoorsHeight(garage);
    } else if (state == GS_OPENING) {
        f32 speed = garage->m_bRotatedDoor ? 0.015f : 0.035f;
        garage->m_fDoorPos2 = MinF(garage->m_fDoorPos2 + ms_fTimeStep * speed, garage->m_fDoorHeight);
        if (garage->m_fDoorPos2 == garage->m_fDoorHeight) {
            garage->m_eGarageState = GS_OPENED;
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4B);
        }
        CGarage_UpdateDoorsHeight(garage);
    }
}

void CGarage_UpdateCollectCars(CGarage* garage) {
    switch (garage->m_eGarageState) {
    case GS_OPENED: {
        if (FindPlayerVehicle() != NULL &&
            CGarage_DoesCraigNeedThisCar(garage, FindPlayerVehicle()->m_nModelIndex, 0, 0)) {
            garage->m_pTarget = FindPlayerVehicle();
            if (garage->m_pTarget != NULL) {
                CEntity_RegisterReference(garage->m_pTarget, &garage->m_pTarget);
            }
        }
        if (AbsF(FindPlayerCoors().x - (garage->m_fInfX + garage->m_fSupX) * 0.5f) > 40.0f ||
            AbsF(FindPlayerCoors().y - (garage->m_fInfY + garage->m_fSupY) * 0.5f) > 40.0f ||
            FindPlayerCoors().z > garage->m_fSupZ) {
            garage->m_pTarget = NULL;
            garage->m_eGarageState = GS_CLOSING;
            return;
        }
        if (garage->m_pTarget == NULL || FindPlayerVehicle() != NULL) return;
        if (!CGarage_IsEntityEntirelyInside3D(0.0f, garage, garage->m_pTarget)) return;
        if (!CGarage_IsEntityEntirelyOutside(2.0f, garage, FindPlayerPed())) return;

        CVehicle* pTarget = static_cast<CVehicle*>(garage->m_pTarget);
        s32 vehType = pTarget->m_vehType;
        bool ready = false;
        if (vehType == 6 || vehType == 8) {
            CBike* pBike = static_cast<CBike*>(pTarget);
            if ((pBike->BikeFlags64() & (1ULL << 35)) == 0 &&
                pBike->m_fFireBlowUpTimer == 0.0f) {
                ready = true;
            }
        } else if ((vehType == 9 || vehType == 0) &&
                   static_cast<CAutomobile*>(pTarget)->m_damageManager.GetEngineStatus() <= 0xE1 &&
                   static_cast<CAutomobile*>(pTarget)->m_fFireBlowUpTimer == 0.0f) {
            ready = true;
        }
        if (ready && pTarget->m_nEntityStatus != STATUS_WRECKED) {
            CPad::GetPad(0)->DisablePlayerControls |= 4;
            FindPlayerPed()->m_nUnk91C |= 0x10000;
            garage->m_eGarageState = GS_CLOSING;
            SetCameraDirectlyInFrontForFollowPed_CamOnAString(D_006F44D0);
        }
        break;
    }

    case GS_FULLYCLOSED:
        if (CTheScripts_IsPlayerOnAMission()) {
            garage->m_pTarget = NULL;
            return;
        }
        if (!CGarage_IsEntityEntirelyOutside(0.0f, garage, FindPlayerPed())) {
            garage->m_eGarageState = GS_OPENING;
        }
        if (FindPlayerVehicle() != NULL &&
            CGarage_CalcSmallestDistToGarageDoorSquared(FindPlayerVehicle()->GetPosition().x,
                         FindPlayerVehicle()->GetPosition().y, garage) < 64.0f &&
            FindPlayerVehicle()->GetPosition().z < garage->m_fSupZ &&
            CGarage_DoesCraigNeedThisCar(garage, FindPlayerVehicle()->m_nModelIndex, 0, 0) &&
            FindPlayerVehicle()->m_nVehicleCreatedBy != 2) {
            garage->m_eGarageState = GS_OPENING;
        }
        garage->m_pTarget = NULL;
        break;

    case GS_CLOSING:
        if (garage->m_pTarget != NULL) {
            CGarage_ThrowCarsNearDoorOutOfGarage(garage, static_cast<CVehicle*>(garage->m_pTarget));
        }
        {
            f32 speed = garage->m_bRotatedDoor ? 0.02f : 0.04f;
            f32 pos = MaxF(0.0f, garage->m_fDoorPos2 - ms_fTimeStep * speed);
            garage->m_fDoorPos2 = pos;
            if (pos == 0.0f) {
                garage->m_eGarageState = GS_FULLYCLOSED;
                DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4A);
                if (garage->m_pTarget != NULL) {
                    CGarage_MarkThisCarAsCollectedForCraig(garage, static_cast<CVehicle*>(garage->m_pTarget)->m_nModelIndex);
                    DestroyVehicleAndDriverAndPassengers(garage->m_pTarget);
                    garage->m_pTarget = NULL;
                    CPad::GetPad(0)->DisablePlayerControls &= ~4;
                    FindPlayerPed()->m_nUnk91C &= ~0x10000;
                }
            }
        }
        CGarage_UpdateDoorsHeight(garage);
        break;

    case GS_OPENING:
        if (FindPlayerVehicle() != NULL &&
            CGarage_DoesCraigNeedThisCar(garage, FindPlayerVehicle()->m_nModelIndex, 0, 0)) {
            garage->m_pTarget = FindPlayerVehicle();
            if (garage->m_pTarget != NULL) {
                CEntity_RegisterReference(garage->m_pTarget, &garage->m_pTarget);
            }
        }
        {
            f32 speed = garage->m_bRotatedDoor ? 0.015f : 0.035f;
            f32 pos = MinF(garage->m_fDoorPos2 + ms_fTimeStep * speed, garage->m_fDoorHeight);
            garage->m_fDoorPos2 = pos;
            if (pos == garage->m_fDoorHeight) {
                garage->m_eGarageState = GS_OPENED;
                DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4B);
            }
        }
        CGarage_UpdateDoorsHeight(garage);
        break;

    default:
        break;
    }
}

void CGarage_UpdateCollectCars2(CGarage* garage) {
    switch (garage->m_eGarageState) {
    case GS_OPENED:
        if (CGarage_IsGarageEmpty(garage)) {
            garage->m_eGarageState = GS_CLOSING;
        }
        break;

    case GS_CLOSING: {
        f32 speed = garage->m_bRotatedDoor ? 0.02f : 0.04f;
        f32 pos = MaxF(0.0f, garage->m_fDoorPos2 - ms_fTimeStep * speed);
        garage->m_fDoorPos2 = pos;
        if (pos == 0.0f) {
            garage->m_eGarageState = GS_FULLYCLOSED;
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4A);
        }
        CGarage_UpdateDoorsHeight(garage);
        if (!CGarage_IsGarageEmpty(garage)) {
            garage->m_eGarageState = GS_OPENING;
        }
        break;
    }

    case GS_OPENING: {
        f32 speed = garage->m_bRotatedDoor ? 0.015f : 0.035f;
        f32 pos = MinF(garage->m_fDoorPos2 + ms_fTimeStep * speed, garage->m_fDoorHeight);
        garage->m_fDoorPos2 = pos;
        if (pos == garage->m_fDoorHeight) {
            garage->m_eGarageState = GS_OPENED;
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4B);
        }
        CGarage_UpdateDoorsHeight(garage);
        break;
    }

    default:
        break;
    }
}

void CGarage_UpdateCollectCars3(CGarage* garage) {
    switch (garage->m_eGarageState) {
    case GS_OPENED: {
        if (garage->m_pSSVehicle == NULL) return;
        CSSVehicle* pSSVehicle = garage->m_pSSVehicle;
        CVehicle* pVehicle = pSSVehicle->m_pVehicle;
        if (pVehicle != NULL && CGarage_IsEntityEntirelyInside3D(0.0f, garage, pVehicle)) {
            if (garage->m_pSSTargetCar != NULL) {
                CleanUpOldReference(garage->m_pSSTargetCar, &garage->m_pSSTargetCar);
            }
            garage->m_pSSTargetCar = pSSVehicle->m_pVehicle;
            if (garage->m_pSSTargetCar == NULL) return;
            CEntity_RegisterReference(garage->m_pSSTargetCar, &garage->m_pSSTargetCar);
        } else {
            if (garage->m_pSSTargetCar != NULL) {
                CleanUpOldReference(garage->m_pSSTargetCar, &garage->m_pSSTargetCar);
            }
            garage->m_pSSTargetCar = NULL;
        }
        if (garage->m_pSSTargetCar != NULL && FindPlayerVehicle() == NULL &&
            garage->m_pSSTargetCar == garage->m_pSSVehicle->m_pVehicle) {
            if (CGarage_IsEntityEntirelyOutside(6.0f, garage, FindPlayerPed()) &&
                FindPlayerPed()->m_fHealth > 0.0f) {
                if (garage->m_pSSTargetCar != NULL) {
                    CleanUpOldReference(garage->m_pSSTargetCar, &garage->m_pSSTargetCar);
                }
                CWorld_Remove(garage->m_pSSTargetCar, 0);
                if (garage->m_pSSTargetCar != NULL) {
                    garage->m_pSSTargetCar->DestroyEntity(3);
                }
                garage->m_pSSTargetCar = NULL;
                garage->m_bSSGarageStateChanging = 1;
                garage->m_pSSVehicle = NULL;
                garage->m_bSSGarageAcceptedVehicle = 1;
            }
        }
        break;
    }

    case GS_FULLYCLOSED:
        if (gNetworkSession->m_nEntityId != (u16)garage->m_nSSGarageState) return;
        if (CGarage_CalcDistToGarageRectangleSquared(FindPlayerPed()->GetPosition().x,
                         FindPlayerPed()->GetPosition().y, garage) > 100.0f) {
            garage->m_eGarageState = GS_OPENING;
        }
        break;

    case GS_CLOSING: {
        f32 speed = garage->m_bRotatedDoor ? 0.02f : 0.04f;
        f32 pos = MaxF(0.0f, garage->m_fDoorPos2 - ms_fTimeStep * speed);
        garage->m_fDoorPos2 = pos;
        if (pos == 0.0f) {
            if (gNetworkSession->m_nEntityId == (u16)garage->m_nSSGarageState &&
                garage->m_pSSTargetCar != NULL &&
                garage->m_pSSVehicle->m_pVehicle != NULL &&
                CGarage_IsEntityEntirelyInside3D(0.0f, garage, garage->m_pSSTargetCar)) {
                if (garage->m_pSSTargetCar != NULL) {
                    CleanUpOldReference(garage->m_pSSTargetCar, &garage->m_pSSTargetCar);
                }
                CWorld_Remove(garage->m_pSSTargetCar, 1);
                if (garage->m_pSSTargetCar != NULL) {
                    garage->m_pSSTargetCar->DestroyEntity(3);
                }
                garage->m_pSSTargetCar = NULL;
                garage->m_bSSGarageAcceptedVehicle = 1;
                garage->m_pSSVehicle = NULL;
            }
            garage->m_eGarageState = GS_FULLYCLOSED;
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4A);
        }
        CGarage_UpdateDoorsHeight(garage);
        break;
    }

    case GS_OPENING: {
        f32 speed = garage->m_bRotatedDoor ? 0.015f : 0.035f;
        f32 pos = MinF(garage->m_fDoorPos2 + ms_fTimeStep * speed, garage->m_fDoorHeight);
        garage->m_fDoorPos2 = pos;
        if (pos == garage->m_fDoorHeight) {
            garage->m_bSSGarageStateChanging = 0;
            garage->m_eGarageState = GS_OPENED;
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4B);
        }
        CGarage_UpdateDoorsHeight(garage);
        break;
    }

    default:
        break;
    }
}

#else
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00420468);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00420860);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00420de8);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00420f78);
#endif

#ifdef NON_MATCHING
void CGarage_UpdateCrusher(CGarage* garage) {
    switch (garage->m_eGarageState) {
    case GS_OPENED: {
        CPool* vehPool = ms_pVehiclePool;
        s32 n = vehPool->m_nSize;
        s32 start = (((CTimer::GetFrameCounter() & 7) * n) >> 3);
        s32 end = ((((CTimer::GetFrameCounter() & 7) + 1) * n) >> 3);
        for (s32 i = start; i < end; i++) {
            CVehicle* pVehicle = vehPool->GetSlot<CVehicle>(i, 0x8C0);
            if (pVehicle != NULL) {
                s32 vehType = pVehicle->m_vehType;
                if ((vehType == 0 || vehType == 6 || vehType == 9) &&
                    CGarage_IsEntityEntirelyInside3D(0.0f, garage, pVehicle)) {
                    garage->m_eGarageState = GS_WAITINGFORCAR;
                    garage->m_nTimeCrusherCraneActivated = CTimer::GetTimeInMilliseconds();
                    garage->m_pTarget = pVehicle;
                    CEntity_RegisterReference(pVehicle, &garage->m_pTarget);
                }
            }
        }
        break;
    }
    case GS_CLOSING: {
        CVehicle* pTarget = static_cast<CVehicle*>(garage->m_pTarget);
        if (pTarget == NULL) {
            garage->m_eGarageState = GS_OPENING;
        } else {
            f32 pos = MaxF(0.0f, garage->m_fDoorPos2 - CTimer::GetTimeStep() * 0.005f);
            garage->m_fDoorPos2 = pos;
            if (pos < 1.2566371f) {
                pTarget->m_bFlag9 = 0;
                pTarget->m_bAffectedByGravity = 0;
                pTarget->SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
            } else {
                f32 f = PowF(0.8f, CTimer::GetTimeStep());
                CVectorPad spd = pTarget->m_vecFrictionMoveSpeed * f;
                pTarget->SetFrictionMoveSpeed(spd);
            }
            if (garage->m_fDoorPos2 == 0.0f) {
                D_00487460 = CPool_GetIndex(ms_pVehiclePool, pTarget);
                tHandlingData* pHandling = static_cast<tHandlingData*>(pTarget->m_pHandlingData);
                f32 reward = (f32)pHandling->m_nMonetaryValue * pTarget->m_fHealth * 2e-6f + 25.0f;
                if (reward > 125.0f) reward = 125.0f;
                s32 money = (s32)reward * D_00487468;
                D_004E4910_Players[PlayerInFocus].m_nMoney += money;
                if (gTextObject == NULL) gTextObject = CText_Construct(AllocMemory(5000));
                FUN_003b0130(Text_Get(gTextObject, D_004C7F28), 5000, 1, money, -1, -1, -1, -1);
                DestroyVehicleAndDriverAndPassengers(pTarget);
                garage->m_pTarget = NULL;
                garage->m_eGarageState = GS_AFTERDROPOFF;
                garage->m_nTimeToStartAction = CTimer::GetTimeInMilliseconds() + 3000;
                DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4A);
            }
        }
        CGarage_UpdateCrusherAngle(garage);
        break;
    }
    case GS_OPENING: {
        f32 pos = MinF(1.5707964f, garage->m_fDoorPos2 + CTimer::GetTimeStep() * 0.005f);
        garage->m_fDoorPos2 = pos;
        if (pos == 1.5707964f) {
            garage->m_eGarageState = GS_OPENED;
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4B);
        }
        CGarage_UpdateCrusherAngle(garage);
        break;
    }
    case GS_AFTERDROPOFF:
        if (CTimer::GetTimeInMilliseconds() > garage->m_nTimeToStartAction) {
            garage->m_eGarageState = GS_OPENING;
        }
        break;
    case GS_WAITINGFORCAR:
        if (garage->m_pTarget == NULL) {
            garage->m_eGarageState = GS_OPENING;
        } else if ((f32)(CTimer::GetTimeInMilliseconds() - garage->m_nTimeCrusherCraneActivated) > 3000.0f) {
            garage->m_eGarageState = GS_CLOSING;
        }
        break;
    }
    if ((CTimer::GetFrameCounter() & 0x1F) == 0x17) {
        if (FindPlayerCoors().x > garage->m_fInfX &&
            FindPlayerCoors().x < garage->m_fSupX &&
            FindPlayerCoors().y > garage->m_fInfY &&
            FindPlayerCoors().y < garage->m_fSupY &&
            FindPlayerCoors().z > garage->m_fInfZ - 1.0f &&
            FindPlayerCoors().z < garage->m_fSupZ) {
            CPed_InflictDamage(300.0f, FindPlayerPed(), 0, 0x2A, 0, 0, 0);
        }
    }
}

void CGarage_UpdateCrateGarage(CGarage* garage) {
    switch (garage->m_eGarageState) {
    case GS_FULLYCLOSED: {
        if (FindPlayerVehicle() == garage->m_pTarget && garage->m_pTarget != NULL) {
            if (CGarage_CalcDistToGarageRectangleSquared(FindPlayerVehicle()->GetPosition().x,
                             FindPlayerVehicle()->GetPosition().y, garage) < 289.0f) {
                garage->m_eGarageState = GS_OPENING;
            }
        }
        break;
    }
    case GS_OPENED: {
        CGarage_UpdateDoorsHeight(garage);
        f32 dx1 = FindPlayerCoors().x - (garage->m_fInfX + garage->m_fSupX) * 0.5f;
        f32 dx2 = FindPlayerCoors().x - (garage->m_fInfX + garage->m_fSupX) * 0.5f;
        f32 dy1 = FindPlayerCoors().y - (garage->m_fInfY + garage->m_fSupY) * 0.5f;
        f32 dy2 = FindPlayerCoors().y - (garage->m_fInfY + garage->m_fSupY) * 0.5f;
        if (dx1 * dx2 + dy1 * dy2 > 900.0f || garage->m_pTarget == NULL) {
            if ((CTimer::GetFrameCounter() & 0x1F) == 0 && !CGarage_IsAnyOtherCarTouchingGarage(garage, NULL)) {
                garage->m_bClosingWithoutTargetCar = 1;
                garage->m_eGarageState = GS_CLOSING;
            }
        } else if (garage->m_pTarget == FindPlayerVehicle() &&
                   CGarage_IsStaticPlayerCarEntirelyInside(garage) && !CGarage_IsAnyCarBlockingDoor(garage)) {
            CPad::GetPad(0)->DisablePlayerControls |= 4;
            FindPlayerPed()->m_nUnk91C |= 0x10000;
            garage->m_eGarageState = GS_CLOSING;
            garage->m_bClosingWithoutTargetCar = 0;
        }
        break;
    }
    case GS_CLOSING: {
        if (garage->m_pTarget != NULL) {
            CGarage_ThrowCarsNearDoorOutOfGarage(garage, static_cast<CVehicle*>(garage->m_pTarget));
        }
        f32 spd = garage->m_bRotatedDoor ? 0.02f : 0.04f;
        f32 pos = MaxF(0.0f, garage->m_fDoorPos2 - CTimer::GetTimeStep() * spd);
        garage->m_fDoorPos2 = pos;
        if (pos == 0.0f) {
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4A);
            if (garage->m_bClosingWithoutTargetCar == 0) {
                if (garage->m_pTarget == NULL) {
                    garage->m_eGarageState = GS_FULLYCLOSED;
                } else {
                    garage->m_eGarageState = GS_CLOSEDCONTAINSCAR;
                    garage->m_pTarget = NULL;
                    garage->m_nTimeToStartAction = CTimer::GetTimeInMilliseconds() + 2000;
                }
                CPad::GetPad(0)->DisablePlayerControls &= ~4;
                FindPlayerPed()->m_nUnk91C &= ~0x10000;
            } else {
                garage->m_eGarageState = GS_FULLYCLOSED;
            }
        }
        CGarage_UpdateDoorsHeight(garage);
        break;
    }
    case GS_OPENING: {
        f32 spd = garage->m_bRotatedDoor ? 0.015f : 0.035f;
        f32 pos = MinF(garage->m_fDoorHeight, garage->m_fDoorPos2 + CTimer::GetTimeStep() * spd);
        garage->m_fDoorPos2 = pos;
        if (pos == garage->m_fDoorHeight) {
            garage->m_eGarageState = GS_OPENED;
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4B);
        }
        CGarage_UpdateDoorsHeight(garage);
        break;
    }
    case GS_CLOSEDCONTAINSCAR:
        if (garage->m_eGarageType == GARAGE_CRATE_GARAGE &&
            CTimer::GetTimeInMilliseconds() > garage->m_nTimeToStartAction) {
            garage->m_eGarageState = GS_OPENING;
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00421320);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_004219a0);
#endif

#ifdef NON_MATCHING
void CGarage_UpdateCrusherDoor(CGarage* garage) {
    if (garage->m_eGarageState == GS_OPENING) {
        f32 spd = garage->m_bRotatedDoor ? 0.015f : 0.035f;
        f32 pos = MinF(garage->m_fDoorPos2 + CTimer::GetTimeStep() * spd, garage->m_fDoorHeight);
        garage->m_fDoorPos2 = pos;
        if (pos == garage->m_fDoorHeight) {
            garage->m_eGarageState = GS_OPENED;
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4B);
        }
        CGarage_UpdateDoorsHeight(garage);
    }
}

void CGarage_UpdateHideoutTwo(CGarage* garage) {
    switch (garage->m_eGarageState) {
    case GS_CLOSING: {
        f32 spd = garage->m_bRotatedDoor ? 0.02f : 0.04f;
        f32 pos = MaxF(0.0f, garage->m_fDoorPos2 - CTimer::GetTimeStep() * spd);
        garage->m_fDoorPos2 = pos;
        if (pos == 0.0f) {
            garage->m_eGarageState = GS_FULLYCLOSED;
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4A);
        }
        CGarage_UpdateDoorsHeight(garage);
        break;
    }
    case GS_OPENING: {
        f32 spd = garage->m_bRotatedDoor ? 0.015f : 0.035f;
        f32 pos = MinF(garage->m_fDoorPos2 + CTimer::GetTimeStep() * spd, garage->m_fDoorHeight);
        garage->m_fDoorPos2 = pos;
        if (pos == garage->m_fDoorHeight) {
            garage->m_eGarageState = GS_OPENED;
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4B);
        }
        CGarage_UpdateDoorsHeight(garage);
        break;
    }
    }
}

#else
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00421d98);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00421e60);
#endif

INCLUDE_ASM("asm/nonmatchings/garages", func_00421FB8);

#ifdef NON_MATCHING
void CGarage_UpdateHideout(CGarage* garage) {
    u8 state = garage->m_eGarageState;
    if (state == GS_OPENED) {
        f32 dist = CGarage_CalcDistToGarageRectangleSquared(FindPlayerCoors().x, FindPlayerCoors().y, garage);
        if ((dist <= 225.0f && (dist <= 10.24f || FindPlayerVehicle() != NULL)) || CGarage_IsAnyCarBlockingDoor(garage)) {
            if (FindPlayerVehicle() != NULL) {
                if (CGarage_CountCarsWithCenterPointWithinGarage(garage, FindPlayerVehicle()) >= FUN_004258a8(garage)) {
                    garage->m_eGarageState = GS_CLOSING;
                    return;
                }
            }
            if (dist > 4900.0f) {
                garage->m_eGarageState = GS_CLOSING;
                CGarage_RemoveCarsBlockingDoorNotInside(garage);
            }
        } else {
            garage->m_eGarageState = GS_CLOSING;
        }
    } else if (state == GS_CLOSING) {
        f32 spd = garage->m_bRotatedDoor ? 0.034f : 0.068f;
        f32 pos = MaxF(0.0f, garage->m_fDoorPos2 - CTimer::GetTimeStep() * spd);
        garage->m_fDoorPos2 = pos;
        if (!FUN_00423020(garage)) {
            garage->m_eGarageState = GS_OPENING;
        } else if (garage->m_fDoorPos2 == 0.0f) {
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4A);
            garage->m_eGarageState = GS_FULLYCLOSED;
            s32 idx = FindSafeHouseIndexForGarageType(garage->m_eGarageType);
            CGarage_StoreAndRemoveCarsForThisHideout(garage, reinterpret_cast<CStoredCar*>(gScriptStoredCars + idx * 0xC0), 4);
        }
        CGarage_UpdateDoorsHeight(garage);
    } else if (state == GS_OPENING) {
        f32 spd = garage->m_bRotatedDoor ? 0.0255f : 0.0595f;
        f32 pos = MinF(garage->m_fDoorPos2 + CTimer::GetTimeStep() * spd, garage->m_fDoorHeight);
        garage->m_fDoorPos2 = pos;
        if (pos == garage->m_fDoorHeight) {
            garage->m_eGarageState = GS_OPENED;
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4B);
        }
        CGarage_UpdateDoorsHeight(garage);
    } else if (state == GS_FULLYCLOSED) {
        f32 dist;
        if (D_004E4910_Players[PlayerInFocus].m_pPed == NULL) {
            dist = D_004C7F70;
        } else {
            dist = CGarage_CalcDistToGarageRectangleSquared(FindPlayerCoors().x, FindPlayerCoors().y, garage);
        }
        if (dist >= 7.84f && (dist >= 100.0f || FindPlayerVehicle() == NULL)) {
            return;
        }
        if (FindPlayerVehicle() != NULL && CountCarsInHideoutGarage(garage->m_eGarageType) >= FUN_004258a8(garage)) {
            if (garage->m_pDoor1 != NULL) {
                const CVectorPad& doorPos = garage->m_pDoor1->GetPosition();
                f32 dx = doorPos.x - FindPlayerVehicle()->GetPosition().x;
                f32 dy = doorPos.y - FindPlayerVehicle()->GetPosition().y;
                if (dx * dx + dy * dy < 25.0f &&
                    (CTimer::GetTimeInMilliseconds() - D_00487464) >= 0x4651) {
                    if (TheHud == NULL) CHud_Alloc();
                    if (gTextObject == NULL) gTextObject = CText_Construct(AllocMemory(5000));
                    CHud_SetHelpMessage(TheHud, Text_Get(gTextObject, D_004C7F68), 0, 0, 1);
                    D_00487464 = CTimer::GetTimeInMilliseconds();
                }
            }
            return;
        }
        s32 idx = FindSafeHouseIndexForGarageType(garage->m_eGarageType);
        if (CGarage_RestoreCarsForThisHideout(garage, reinterpret_cast<CStoredCar*>(gScriptStoredCars + idx * 0xC0))) {
            garage->m_eGarageState = GS_OPENING;
        }
    }
}

void CGarage_UpdateHideoutThree(CGarage* garage) {
    u8 state = garage->m_eGarageState;
    if (state == GS_OPENED) {
        f32 dx1 = FindPlayerCoors().x - (garage->m_fInfX + garage->m_fSupX) * 0.5f;
        f32 dx2 = FindPlayerCoors().x - (garage->m_fInfX + garage->m_fSupX) * 0.5f;
        f32 dy1 = FindPlayerCoors().y - (garage->m_fInfY + garage->m_fSupY) * 0.5f;
        f32 dy2 = FindPlayerCoors().y - (garage->m_fInfY + garage->m_fSupY) * 0.5f;
        if (dx1 * dx2 + dy1 * dy2 > 900.0f &&
            garage->m_pTarget != NULL &&
            CGarage_IsEntityEntirelyOutside(0.0f, garage, garage->m_pTarget)) {
            garage->m_bClosingWithoutTargetCar = 1;
            garage->m_eGarageState = GS_CLOSING;
        }
    } else if (state == GS_FULLYCLOSED) {
        CVehicle* pVehicle = FindPlayerVehicle();
        if (pVehicle == garage->m_pTarget && pVehicle != NULL) {
            f32 x = FindPlayerVehicle()->GetPosition().x;
            f32 y = FindPlayerVehicle()->GetPosition().y;
            if (CGarage_CalcDistToGarageRectangleSquared(x, y, garage) < 64.0f) {
                garage->m_eGarageState = GS_OPENING;
            }
        }
    } else if (state == GS_CLOSING) {
        if (garage->m_pTarget != NULL) {
            CGarage_ThrowCarsNearDoorOutOfGarage(garage, static_cast<CVehicle*>(garage->m_pTarget));
        }
        f32 spd = garage->m_bRotatedDoor ? 0.02f : 0.04f;
        f32 doorPos = MaxF(0.0f, garage->m_fDoorPos2 - ms_fTimeStep * spd);
        garage->m_fDoorPos2 = doorPos;
        if (doorPos == 0.0f) {
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4A);
            garage->m_eGarageState = GS_FULLYCLOSED;
        }
        CGarage_UpdateDoorsHeight(garage);
    } else if (state == GS_OPENING) {
        f32 spd = garage->m_bRotatedDoor ? 0.015f : 0.035f;
        f32 doorPos = MinF(garage->m_fDoorPos2 + ms_fTimeStep * spd, garage->m_fDoorHeight);
        garage->m_fDoorPos2 = doorPos;
        if (doorPos == garage->m_fDoorHeight) {
            garage->m_eGarageState = GS_OPENED;
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4B);
        }
        CGarage_UpdateDoorsHeight(garage);
    }
}

void CGarage_UpdateMissionKeepCarRemainClosed(CGarage* garage) {
    u8 state = garage->m_eGarageState;
    if (state == GS_OPENED) {
        if (garage->m_pTarget != NULL &&
            CGarage_IsEntityEntirelyInside3D(0.0f, garage, garage->m_pTarget) &&
            !CGarage_IsAnyCarBlockingDoor(garage) &&
            FUN_00423020(garage)) {
            CPad::GetPad(0)->DisablePlayerControls |= 4;
            garage->m_eGarageState = GS_CLOSING;
            garage->m_bClosingWithoutTargetCar = 0;
        }
    } else if (state == GS_CLOSING) {
        f32 spd = garage->m_bRotatedDoor ? 0.02f : 0.04f;
        f32 doorPos = MaxF(0.0f, garage->m_fDoorPos2 - ms_fTimeStep * spd);
        garage->m_fDoorPos2 = doorPos;
        if (doorPos == 0.0f) {
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4A);
            garage->m_eGarageState = GS_FULLYCLOSED;
            CPad::GetPad(0)->DisablePlayerControls &= ~4;
        }
        CGarage_UpdateDoorsHeight(garage);
    } else if (state == GS_OPENING) {
        f32 spd = garage->m_bRotatedDoor ? 0.015f : 0.035f;
        f32 doorPos = MinF(garage->m_fDoorPos2 + ms_fTimeStep * spd, garage->m_fDoorHeight);
        garage->m_fDoorPos2 = doorPos;
        if (doorPos == garage->m_fDoorHeight) {
            garage->m_eGarageState = GS_OPENED;
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, D_0048746C, 0x4B);
        }
        CGarage_UpdateDoorsHeight(garage);
    }
}

s32 CGarage_IsStaticPlayerCarEntirelyInside(CGarage* garage) {
    if (FindPlayerVehicle() != NULL &&
        (FindPlayerVehicle()->m_vehType == 0 || FindPlayerVehicle()->m_vehType == 6 ||
         FindPlayerVehicle()->m_vehType == 9 || FindPlayerVehicle()->m_vehType == 8 ||
         FindPlayerVehicle()->m_vehType == 4 || FindPlayerVehicle()->m_vehType == 5)) {
        if (FindPlayerPed()->m_nPedState == PED_DRIVING &&
            FindPlayerPed()->m_objective != OBJECTIVE_LEAVE_CAR) {
            CVehicle* pVehicle = FindPlayerVehicle();
            const CVectorPad& pos = pVehicle->GetPosition();
            if (pos.x < garage->m_fInfX || pos.x > garage->m_fSupX ||
                pos.y < garage->m_fInfY || pos.y > garage->m_fSupY) {
                return 0;
            }
            const CVectorPad& speed = pVehicle->m_vecFrictionMoveSpeed;
            f32 ax = AbsF(speed.x);
            f32 ay = AbsF(speed.y);
            f32 az = AbsF(speed.z);
            if (ax > 0.01f || ay > 0.01f || az > 0.01f ||
                ax * ax + ay * ay + az * az > 0.0001f) {
                return 0;
            }
            return CGarage_IsEntityEntirelyInside3D(0.0f, garage, pVehicle);
        }
    }
    return 0;
}

s32 CGarage_IsEntityEntirelyInside3D(f32 margin, CGarage* garage, CEntity* ent) {
    const CVectorPad& pos = ent->GetPosition();
    if (pos.x < garage->m_fInfX - margin || pos.x > garage->m_fSupX + margin ||
        pos.y < garage->m_fInfY - margin || pos.y > garage->m_fSupY + margin ||
        pos.z < garage->m_fInfZ - margin || pos.z > garage->m_fSupZ + margin) {
        return 0;
    }
    CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex];
    CColModel* col = modelInfo->GetColModel();
    for (s32 i = 0; i < col->m_nNumSpheres; i++) {
        const CColSphere& sphere = col->m_pSpheres[i];
        CVector spherePos = TransformSphere(ent->GetMatrix(), sphere.m_vecCenter);
        if (CGarage_IsPointInsideGarageWithMargin(margin - sphere.m_fRadius, garage, spherePos) != 1) {
            return 0;
        }
    }
    return 1;
}

#else
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00421fc0);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00422478);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00422758);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00422930);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00422b18);
#endif

INCLUDE_ASM("asm/nonmatchings/garages", func_00422D40);

#ifdef NON_MATCHING
s32 CGarage_IsEntityEntirelyOutside(f32 margin, CGarage* garage, CEntity* ent) {
    const CVectorPad& pos = ent->GetPosition();
    if (pos.x > garage->m_fInfX - margin && pos.x < garage->m_fSupX + margin &&
        pos.y > garage->m_fInfY - margin && pos.y < garage->m_fSupY + margin) {
        return 0;
    }
    CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex];
    CColModel* col = modelInfo->GetColModel();
    for (s32 i = 0; i < col->m_nNumSpheres; i++) {
        const CColSphere& sphere = col->m_pSpheres[i];
        CVector spherePos = TransformSphere(ent->GetMatrix(), sphere.m_vecCenter);
        if (CGarage_IsPointInsideGarageWithMargin(margin + sphere.m_fRadius, garage, spherePos)) {
            return 0;
        }
    }
    return 1;
}

s32 CGarage_IsGarageEmpty(CGarage* garage) {
    CVector minPt;
    minPt.x = garage->m_fInfX;
    minPt.y = garage->m_fInfY;
    minPt.z = garage->m_fInfZ;
    CVector maxPt;
    maxPt.x = garage->m_fSupX;
    maxPt.y = garage->m_fSupY;
    maxPt.z = garage->m_fSupZ;
    s16 count;
    CEntity* entities[16];
    CWorld_FindObjectsIntersectingCube(&minPt, &maxPt, &count, 16, entities, 0, 1, 1);
    for (s16 i = 0; i < count; i++) {
        if (CGarage_IsEntityTouching3D(garage, entities[i])) {
            return 0;
        }
    }
    return 1;
}

#else
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00422d48);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00422f40);
#endif

s32 FUN_00423020(CGarage* garage) {
    CEntity* ent = FindPlayerVehicle();
    if (ent == NULL) {
        ent = FindPlayerPed();
    } else {
        ent = FindPlayerVehicle();
    }
    return CGarage_IsEntityEntirelyOutside(0.0f, garage, ent);
}

#ifdef NON_MATCHING
s32 CGarage_IsEntityTouching3D(CGarage* garage, CEntity* ent) {
    CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex];
    CColModel* col = modelInfo->GetColModel();
    f32 radius = col->m_boundSphere.m_fRadius;
    const CVectorPad& pos = ent->GetPosition();
    if (pos.x < garage->m_fInfX - radius || pos.x > garage->m_fSupX + radius) return 0;
    if (pos.y < garage->m_fInfY - radius || pos.y > garage->m_fSupY + radius) return 0;
    if (pos.z < garage->m_fInfZ - radius || pos.z > garage->m_fSupZ + radius) return 0;
    for (s32 i = 0; i < col->m_nNumSpheres; i++) {
        const CColSphere& sphere = col->m_pSpheres[i];
        CVector spherePos = TransformSphere(ent->GetMatrix(), sphere.m_vecCenter);
        if (CGarage_IsPointInsideGarageWithMargin(sphere.m_fRadius, garage, spherePos)) {
            return 1;
        }
    }
    return 0;
}

s32 CGarage_EntityHasASphereWayOutsideGarage(f32 margin, CGarage* garage, CEntity* ent) {
    CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex];
    CColModel* col = modelInfo->GetColModel();
    for (s32 i = 0; i < col->m_nNumSpheres; i++) {
        const CColSphere& sphere = col->m_pSpheres[i];
        CVector spherePos = TransformSphere(ent->GetMatrix(), sphere.m_vecCenter);
        if (CGarage_IsPointInsideGarageWithMargin(margin + sphere.m_fRadius, garage, spherePos) != 1) {
            return 1;
        }
    }
    return 0;
}

s32 CGarage_IsAnyOtherCarTouchingGarage(CGarage* garage, CVehicle* pException) {
    for (s32 i = ms_pVehiclePool->m_nSize - 1; i >= 0; i--) {
        CVehicle* veh = ms_pVehiclePool->GetSlot<CVehicle>(i, 0x8C0);
        if (veh != NULL && veh != pException) {
            if (veh->m_nEntityStatus != STATUS_WRECKED && CGarage_IsEntityTouching3D(garage, veh)) {
                CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[veh->m_nModelIndex];
                CColModel* col = modelInfo->GetColModel();
                for (s32 j = 0; j < col->m_nNumSpheres; j++) {
                    const CColSphere& sphere = col->m_pSpheres[j];
                    CVector spherePos = TransformSphere(veh->GetMatrix(), sphere.m_vecCenter);
                    if (CGarage_IsPointInsideGarageWithMargin(sphere.m_fRadius, garage, spherePos)) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

void CGarage_ThrowCarsNearDoorOutOfGarage(CGarage* garage, CVehicle* pException) {
    CPool* vehPool = ms_pVehiclePool;
    for (s32 i = vehPool->m_nSize - 1; i >= 0; i--) {
        CVehicle* veh = vehPool->GetSlot<CVehicle>(i, 0x8C0);
        if (veh != NULL && veh != pException && CGarage_IsEntityTouching3D(garage, veh)) {
            CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[veh->m_nModelIndex];
            CColModel* col = modelInfo->GetColModel();
            for (s32 j = 0; j < col->m_nNumSpheres; j++) {
                const CColSphere& sphere = col->m_pSpheres[j];
                CVector spherePos = TransformSphere(veh->GetMatrix(), sphere.m_vecCenter);
                if (CGarage_IsPointInsideGarageWithMargin(0.0f, garage, spherePos) != 1) {
                    CVectorPad direction;
                    direction.x = veh->GetPosition().x - (garage->m_fInfX + garage->m_fSupX) * 0.5f;
                    direction.y = veh->GetPosition().y - (garage->m_fInfY + garage->m_fSupY) * 0.5f;
                    direction.z = 0.0f;
                    direction.Normalise();
                    CVectorPad spd;
                    spd.x = veh->m_vecFrictionMoveSpeed.x + ms_fTimeStep * (direction.x * 0.02f);
                    spd.y = veh->m_vecFrictionMoveSpeed.y + ms_fTimeStep * (direction.y * 0.02f);
                    spd.z = veh->m_vecFrictionMoveSpeed.z + ms_fTimeStep * (direction.z * 0.02f);
                    veh->SetFrictionMoveSpeed(spd);
                    break;
                }
            }
        }
    }
}

s32 CGarage_IsAnyOtherPedTouchingGarage(CGarage* garage, CPed* pException) {
    for (s32 i = ms_pPedPool->m_nSize - 1; i >= 0; i--) {
        CPed* ped = ms_pPedPool->GetSlot<CPed>(i, 0xD20);
        if (ped != NULL && ped != pException && CGarage_IsEntityTouching3D(garage, ped)) {
            CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[ped->m_nModelIndex];
            CColModel* col = modelInfo->GetColModel();
            for (s32 j = 0; j < col->m_nNumSpheres; j++) {
                const CColSphere& sphere = col->m_pSpheres[j];
                CVector spherePos = TransformSphere(ped->GetMatrix(), sphere.m_vecCenter);
                if (CGarage_IsPointInsideGarageWithMargin(sphere.m_fRadius, garage, spherePos)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 CGarage_IsAnyCarBlockingDoor(CGarage* garage) {
    for (s32 i = ms_pVehiclePool->m_nSize - 1; i >= 0; i--) {
        CVehicle* veh = ms_pVehiclePool->GetSlot<CVehicle>(i, 0x8C0);
        if (veh != NULL && CGarage_IsEntityTouching3D(garage, veh)) {
            CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[veh->m_nModelIndex];
            CColModel* col = modelInfo->GetColModel();
            for (s32 j = 0; j < col->m_nNumSpheres; j++) {
                const CColSphere& sphere = col->m_pSpheres[j];
                CVector spherePos = TransformSphere(veh->GetMatrix(), sphere.m_vecCenter);
                if (CGarage_IsPointInsideGarageWithMargin(sphere.m_fRadius, garage, spherePos) != 1) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 CGarage_CountCarsWithCenterPointWithinGarage(CGarage* garage, CEntity* pException) {
    s32 count = 0;
    for (s32 i = ms_pVehiclePool->m_nSize - 1; i >= 0; i--) {
        CVehicle* pVehicle = ms_pVehiclePool->GetSlot<CVehicle>(i, 0x8C0);
        if (pVehicle != NULL && pVehicle != pException) {
            CVector pos;
            pos.x = pVehicle->m_matrix.pos.x;
            pos.y = pVehicle->m_matrix.pos.y;
            pos.z = pVehicle->m_matrix.pos.z;
            if (CGarage_IsPointInsideGarage(garage, pos)) {
                count++;
            }
        }
    }
    return count;
}

void CGarage_RemoveCarsBlockingDoorNotInside(CGarage* garage) {
    for (s32 i = ms_pVehiclePool->m_nSize - 1; i >= 0; i--) {
        CVehicle* pVehicle = ms_pVehiclePool->GetSlot<CVehicle>(i, 0x8C0);
        if (pVehicle != NULL && CGarage_IsEntityTouching3D(garage, pVehicle)) {
            CVector pos;
            pos.x = pVehicle->m_matrix.pos.x;
            pos.y = pVehicle->m_matrix.pos.y;
            pos.z = pVehicle->m_matrix.pos.z;
            if (CGarage_IsPointInsideGarage(garage, pos) != 1) {
                if (!pVehicle->m_bIsLocked && CVehicle_CanBeDeleted(pVehicle)) {
                    CWorld_Remove(pVehicle, 1);
                    pVehicle->DestroyEntity(3);
                    return;
                }
            }
        }
    }
}

void CGarage_UpdateDoorsHeight(CGarage* garage) {
    CGarage_RefreshDoorPointers(garage, 0);
    if (garage->m_pDoor1 != NULL) {
        CEntity* pDoor = garage->m_pDoor1;
        pDoor->m_matrix.pos.z = garage->m_fDoorPos2 + garage->m_fDoor1Z;
        if (garage->m_bRotatedDoor) {
            pDoor->m_matrix.pos.x = pDoor->m_matrix.up.y * garage->m_fDoorPos2 * (5.0f / 6.0f) + garage->m_fDoor1X;
            pDoor->m_matrix.pos.y = -pDoor->m_matrix.up.x * garage->m_fDoorPos2 * (5.0f / 6.0f) + garage->m_fDoor1Y;
            CGarage_BuildRotatedDoorMatrix(garage->m_fDoorPos2 / garage->m_fDoorHeight, garage, pDoor);
        }
        UpdateDoorRW(pDoor);
    }
    if (garage->m_pDoor2 != NULL) {
        CEntity* pDoor = garage->m_pDoor2;
        pDoor->m_matrix.pos.z = garage->m_fDoorPos2 + garage->m_fDoor2Z;
        if (garage->m_bRotatedDoor) {
            pDoor->m_matrix.pos.x = pDoor->m_matrix.up.y * garage->m_fDoorPos2 * (5.0f / 6.0f) + garage->m_fDoor2X;
            pDoor->m_matrix.pos.y = -pDoor->m_matrix.up.x * garage->m_fDoorPos2 * (5.0f / 6.0f) + garage->m_fDoor2Y;
            CGarage_BuildRotatedDoorMatrix(garage->m_fDoorPos2 / garage->m_fDoorHeight, garage, pDoor);
        }
        UpdateDoorRW(pDoor);
    }
}

void CGarage_BuildRotatedDoorMatrix(f32 fPosition, CGarage* garage, CEntity* pDoor) {
    f32 fAngle = -fPosition * 1.5707964f;
    f32 s = GameSin(fAngle);
    f32 c = GameCos(fAngle);
    const CVectorPad& forward = pDoor->m_matrix.up;
    f32 atX = -s * forward.y;
    f32 atY = s * forward.x;
    f32 atZ = c;
    pDoor->m_matrix.at.x = atX;
    pDoor->m_matrix.at.y = atY;
    pDoor->m_matrix.at.z = atZ;
    pDoor->m_matrix.right.x = atY * forward.z - atZ * forward.y;
    pDoor->m_matrix.right.y = -atX * forward.z + atZ * forward.x;
    pDoor->m_matrix.right.z = atX * forward.y - atY * forward.x;
}

void CGarage_UpdateCrusherAngle(CGarage* garage) {
    CGarage_RefreshDoorPointers(garage, 0);
    CEntity* pDoor = garage->m_pDoor2;
    pDoor->m_matrix.SetRotateXOnly(6.2831855f - garage->m_fDoorPos2);
    UpdateDoorRW(pDoor);
}

void CGarage_RefreshDoorPointers(CGarage* garage, s32 bCreate) {
    bool needRefresh = false;
    if (bCreate != 0 || garage->field_5C != 0) {
        needRefresh = true;
    }
    garage->field_5C = 0;
    if (garage->m_pDoor1 != NULL) {
        if (garage->field_54 == 0) {
            s32 idx = FUN_004789c0(ms_pObjectPool);
            if ((s8)ms_pObjectPool->m_byteMap[idx] < 0) {
                needRefresh = true;
            } else {
                u8 poolIdx = CPool_GetObjectIndex(ms_pObjectPool, garage->m_pDoor1);
                if (garage->m_bDoor1IsDummy != (poolIdx & 0x7F) ||
                    !CGarages_IsModelIndexADoor(garage->m_pDoor1->m_nModelIndex)) {
                    needRefresh = true;
                }
            }
        } else {
            s32 idx = FUN_004789e0(gDummyPool);
            if ((s8)gDummyPool->m_byteMap[idx] < 0) {
                needRefresh = true;
            } else {
                u8 poolIdx = FUN_0047fab0(gDummyPool, garage->m_pDoor1);
                if (garage->m_bDoor1IsDummy != (poolIdx & 0x7F) ||
                    !CGarages_IsModelIndexADoor(garage->m_pDoor1->m_nModelIndex)) {
                    needRefresh = true;
                }
            }
        }
    }
    if (garage->m_pDoor2 != NULL) {
        if (garage->field_58 == 0) {
            s32 idx = FUN_004789c0(ms_pObjectPool);
            if ((s8)ms_pObjectPool->m_byteMap[idx] < 0) {
                needRefresh = true;
            } else {
                u8 poolIdx = CPool_GetObjectIndex(ms_pObjectPool, garage->m_pDoor2);
                if (garage->m_bDoor2IsDummy != (poolIdx & 0x7F) ||
                    !CGarages_IsModelIndexADoor(garage->m_pDoor2->m_nModelIndex)) {
                    needRefresh = true;
                }
            }
        } else {
            s32 idx = FUN_004789e0(gDummyPool);
            if ((s8)gDummyPool->m_byteMap[idx] < 0) {
                needRefresh = true;
            } else {
                u8 poolIdx = FUN_0047fab0(gDummyPool, garage->m_pDoor2);
                if (garage->m_bDoor2IsDummy != (poolIdx & 0x7F) ||
                    !CGarages_IsModelIndexADoor(garage->m_pDoor2->m_nModelIndex)) {
                    needRefresh = true;
                }
            }
        }
    }
    if (needRefresh) {
        CGarage_FindDoorsEntities(garage);
    }
}

#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00423078);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00423288);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00423408);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00423628);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00423978);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00423b80);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00423d78);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00423e88);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00423fe8);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00424270);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00424350);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00424490);
#endif

#ifdef NON_MATCHING
bool CGarage_DoesCraigNeedThisCar(CGarage* garage, s32 modelIndex, s32 unused, s32 listIndex) {
    u32 total = 0;
    if (garage->m_eGarageType == 6) {
        listIndex = 0;
        total = 16;
    }
    for (u32 i = 0; i < total; i++) {
        if (D_0048A688[listIndex * 16 + i] == modelIndex) {
            return (gScriptTextState[listIndex] & (1 << i)) == 0;
        }
    }
    return false;
}

s32 CGarage_MarkThisCarAsCollectedForCraig(CGarage* garage, s32 modelIndex) {
    u32 total = 0;
    s32 listIndex = 0;
    if (garage->m_eGarageType == 6) {
        listIndex = 0;
        total = 16;
    }
    for (u32 i = 0; i < total; i++) {
        if (D_0048A688[listIndex * 16 + i] == modelIndex) {
            gScriptTextState[listIndex] |= (1 << i);
            for (u32 j = 0; j < total; j++) {
                if ((gScriptTextState[listIndex] & (1 << j)) == 0) {
                    return 0;
                }
            }
            return 1;
        }
    }
    return 0;
}
#else
bool FUN_00424648(CGarage* garage, s32 mi, s32 unused, s32 idx) {
    u32 total;
    if (garage->m_eGarageType == 6) {
        idx = 0;
        total = 16;
    } else {
        total = 0;
    }
    for (u32 i = 0; i < total; i++) {
        if (D_0048A688[idx * 16 + i] == mi) {
            if (gScriptTextState[idx] & (1 << i)) {
                return false;
            }
            return true;
        }
    }
    return false;
}

s32 FUN_004246c8(CGarage* garage, s32 mi) {
    u32 total;
    s32 idx;
    if (garage->m_eGarageType == 6) {
        idx = 0;
        total = 16;
    } else {
        total = 0;
    }
    for (u32 i = 0; i < total; i++) {
        if (D_0048A688[idx * 16 + i] == mi) {
            gScriptTextState[idx] |= (1 << i);
            for (u32 j = 0; j < total; j++) {
                if ((gScriptTextState[idx] & (1 << j)) == 0) {
                    return 0;
                }
            }
            return 1;
        }
    }
    return 0;
}
#endif

void FUN_00424790(CGarage* garage) {
    u8 s = garage->m_eGarageState;
    if (s == 0 || s == 2 || s == 5) {
        garage->m_eGarageState = 3;
    }
}

void FUN_004247c0(CGarage* garage) {
    if (garage->m_eGarageState == 1 || garage->m_eGarageState == 3) {
        garage->m_eGarageState = 2;
    }
}

#ifdef NON_MATCHING
f32 CGarage_CalcDistToGarageRectangleSquared(f32 x, f32 y, CGarage* garage) {
    f32 dx;
    if (x < garage->m_fInfX) {
        dx = x - garage->m_fInfX;
    } else if (x > garage->m_fSupX) {
        dx = x - garage->m_fSupX;
    } else {
        dx = 0.0f;
    }

    f32 dy;
    if (y < garage->m_fInfY) {
        dy = y - garage->m_fInfY;
    } else if (y > garage->m_fSupY) {
        dy = y - garage->m_fSupY;
    } else {
        dy = 0.0f;
    }

    return dx * dx + dy * dy;
}
#else
f32 FUN_004247e8(f32 x, f32 y, CGarage* garage) {
    f32 dx;
    if (x < garage->m_fInfX) {
        dx = x - garage->m_fInfX;
    } else if (x > garage->m_fSupX) {
        dx = x - garage->m_fSupX;
    } else {
        dx = 0.0f;
    }

    f32 dy;
    if (y < garage->m_fInfY) {
        dy = y - garage->m_fInfY;
    } else if (y > garage->m_fSupY) {
        dy = y - garage->m_fSupY;
    } else {
        dy = 0.0f;
    }

    return dx * dx + dy * dy;
}
#endif

#ifdef NON_MATCHING
f32 CGarage_CalcSmallestDistToGarageDoorSquared(f32 x, f32 y, CGarage* garage) {
    f32 dist1 = 1e7f;
    f32 dist2 = 1e7f;
    f32 distMid = 1e7f;
    if (garage->m_pDoor1 != NULL) {
        dist1 = (garage->m_fDoor1X - x) * (garage->m_fDoor1X - x) +
                (garage->m_fDoor1Y - y) * (garage->m_fDoor1Y - y);
    }
    if (garage->m_pDoor2 != NULL) {
        dist2 = (garage->m_fDoor2X - x) * (garage->m_fDoor2X - x) +
                (garage->m_fDoor2Y - y) * (garage->m_fDoor2Y - y);
    }
    if (garage->m_pDoor1 == NULL && garage->m_pDoor2 == NULL) {
        f32 dx = (garage->m_fCorner1X + garage->m_vDir1X * 0.5f + garage->m_vDir2X * 0.5f) - x;
        f32 dy = (garage->m_fCorner1Y + garage->m_vDir1Y * 0.5f + garage->m_vDir2Y * 0.5f) - y;
        distMid = (dx * dx + dy * dy) * 0.5f;
    }
    f32 min12 = MinF(dist2, dist1);
    return MinF(distMid, min12);
}
#else
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00424858);
#endif

#ifdef NON_MATCHING
void CGarage_FindDoorsEntities(CGarage* garage) {
    f32 cx = (garage->m_fInfX + garage->m_fSupX) * 0.5f;
    f32 cy = (garage->m_fInfY + garage->m_fSupY) * 0.5f;
    garage->m_pDoor1 = NULL;
    garage->m_pDoor2 = NULL;

    s32 xMin = (s32)((cx - 100.0f) * 0.0125f + 30.0f);
    s32 yMin = (s32)((cy - 100.0f) * 0.0125f + 25.0f);
    s32 xMax = (s32)((cx + 100.0f) * 0.0125f + 30.0f);
    s32 yMax = (s32)((cy + 100.0f) * 0.0125f + 25.0f);

    if (xMin > 49) xMin = 49;
    if (yMin > 49) yMin = 49;
    if (xMax > 49) xMax = 49;
    if (yMax > 49) yMax = 49;
    if (xMin < 0) xMin = 0;
    if (yMin < 0) yMin = 0;
    if (xMax < 0) xMax = 0;
    if (yMax < 0) yMax = 0;

    if (ms_nCurrentScanCode < 0xFFFF) {
        ms_nCurrentScanCode++;
    } else {
        CWorld_ClearScanCodes();
        ms_nCurrentScanCode = 1;
    }

    for (s32 y = yMin; y <= yMax; y++) {
        for (s32 x = xMin; x <= xMax; x++) {
            CSector* sector = CWorld_GetSector(x, y);
            CGarage_FindDoorsEntitiesSectorList(garage, &sector->m_objects, false);
            CGarage_FindDoorsEntitiesSectorList(garage, &sector->m_objectsOverlap, false);
            CGarage_FindDoorsEntitiesSectorList(garage, &sector->m_dummies, true);
            CGarage_FindDoorsEntitiesSectorList(garage, &sector->m_dummiesOverlap, true);
        }
    }

    if (garage->m_pDoor2 != NULL && garage->m_pDoor1 != NULL) {
        f32 d2x = garage->m_pDoor2->GetPosition().x - cx;
        f32 d2y = garage->m_pDoor2->GetPosition().y - cy;
        f32 d1x = garage->m_pDoor1->GetPosition().x - cx;
        f32 d1y = garage->m_pDoor1->GetPosition().y - cy;
        if (d1x * d2x + d1y * d2y > 0.0f) {
            if (d2x * d2x + d2y * d2y <= d1x * d1x + d1y * d1y) {
                garage->m_pDoor1 = garage->m_pDoor2;
                garage->field_54 = garage->field_58;
            }
            garage->m_pDoor2 = NULL;
            garage->field_58 = 0;
        }
    }

    if (garage->m_pDoor1 != NULL) {
        garage->m_pDoor1->m_bFlag9 = true;
    }
    if (garage->m_pDoor2 != NULL) {
        garage->m_pDoor2->m_bFlag9 = true;
    }
}

void CGarage_FindDoorsEntitiesSectorList(CGarage* garage, CPtrListDoubleLink* list, s32 isDummy) {
    for (CPtrNodeDoubleLink* node = list->m_pNode; node != NULL; node = node->pPrev) {
        CEntity* pEntity = static_cast<CEntity*>(node->pItem);
        if (pEntity->m_nScanCode != ms_nCurrentScanCode) {
            pEntity->m_nScanCode = ms_nCurrentScanCode;
            if (pEntity != NULL && CGarages_IsModelIndexADoor(pEntity->m_nModelIndex)) {
                f32 cx = (garage->m_fInfX + garage->m_fSupX) * 0.5f;
                f32 cy = (garage->m_fInfY + garage->m_fSupY) * 0.5f;
                f32 dx = pEntity->GetPosition().x - cx;
                f32 dy = pEntity->GetPosition().y - cy;
                if (dx < 0.0f) dx = -dx;
                if (dy < 0.0f) dy = -dy;
                if (dx < 20.0f && dy < 20.0f) {
                    if (garage->m_pDoor1 == NULL) {
                        garage->m_pDoor1 = pEntity;
                        garage->field_54 = isDummy;
                        u8 idx = (isDummy == 0) ? CPool_GetObjectIndex(ms_pObjectPool, pEntity) : FUN_0047fab0(gDummyPool, pEntity);
                        garage->m_bDoor1IsDummy = idx & 0x7F;
                    } else {
                        garage->m_pDoor2 = pEntity;
                        garage->field_58 = isDummy;
                        u8 idx = (isDummy == 0) ? CPool_GetObjectIndex(ms_pObjectPool, pEntity) : FUN_0047fab0(gDummyPool, pEntity);
                        garage->m_bDoor2IsDummy = idx & 0x7F;
                    }
                }
            }
        }
    }
}

void CGarage_StoreAndRemoveCarsForThisHideout(CGarage* garage, CStoredCar* cars, s32 maxCars) {
    for (s32 i = 3; i >= 0; i--) {
        cars[i].m_nModelIndex = 0;
    }
    s32 count = 0;
    for (s32 i = ms_pVehiclePool->m_nSize - 1; i >= 0; i--) {
        CVehicle* pVehicle = ms_pVehiclePool->GetSlot<CVehicle>(i, 0x8C0);
        if (pVehicle != NULL) {
            const CVectorPad& vehiclePos = pVehicle->GetPosition();
            CVector pos;
            pos.x = vehiclePos.x;
            pos.y = vehiclePos.y;
            pos.z = vehiclePos.z;
            if (CGarage_IsPointInsideGarage(garage, pos)) {
                if (pVehicle->m_nVehicleCreatedBy != 2 || (pVehicle->m_nFlags268 & 0x10000ULL)) {
                    s32 limit = (maxCars < 4) ? maxCars : 4;
                    if (count < limit && !CGarage_EntityHasASphereWayOutsideGarage(1.0f, garage, pVehicle)) {
                        if (pVehicle->m_nEntityStatus != STATUS_WRECKED) {
                            CStoredCar_StoreCar(&cars[count++], pVehicle);
                        }
                    }
                    D_004E4910_Players[PlayerInFocus].CancelPlayerEnteringCars(pVehicle);
                    CWorld_Remove(pVehicle, 1);
                    pVehicle->DestroyEntity(3);
                }
            }
        }
    }
    for (s32 i = count; i < 4; i++) {
        cars[i].m_nModelIndex = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00424958);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00424c98);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00424e18);
#endif

#ifdef NON_MATCHING
s32 CGarage_RestoreCarsForThisHideout(CGarage* garage, CStoredCar* cars) {
    for (s32 i = 0; i < 4; i++) {
        if (cars[i].m_nModelIndex != 0) {
            CVehicle* veh = CStoredCar_RestoreCar(&cars[i]);
            if (veh != NULL) {
                CWorld_Add(veh);
                cars[i].m_nModelIndex = 0;
            }
        }
    }
    for (s32 i = 0; i < 4; i++) {
        if (cars[i].m_nModelIndex != 0) {
            return 0;
        }
    }
    return 1;
}
#else
s32 FUN_00425058(CGarage* garage, CStoredCar* cars) {
    for (s32 i = 0; i < 4; i++) {
        if (cars[i].m_nModelIndex != 0) {
            CVehicle* veh = CStoredCar_RestoreCar(&cars[i]);
            if (veh != NULL) {
                CWorld_Add(veh);
                cars[i].m_nModelIndex = 0;
            }
        }
    }
    for (s32 i = 0; i < 4; i++) {
        if (cars[i].m_nModelIndex != 0) {
            return 0;
        }
    }
    return 1;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void CGarage_TidyUpGarage(CGarage* garage) {
    CPool* pool = ms_pVehiclePool;
    for (s32 i = pool->m_nSize - 1; i != 0; i--) {
        CVehicle* pVehicle = pool->GetSlot<CVehicle>(i, 0x8C0);
        if (pVehicle != NULL) {
            s32 vehType = pVehicle->m_vehType;
            if (vehType == 0 || vehType == 6 || vehType == 9 || vehType == 8) {
                const CVectorPad& vehiclePos = pVehicle->GetPosition();
                CVector pos;
                pos.x = vehiclePos.x;
                pos.y = vehiclePos.y;
                pos.z = vehiclePos.z;
                if (CGarage_IsPointInsideGarage(garage, pos)) {
                    if (pVehicle->m_nEntityStatus == STATUS_WRECKED || pVehicle->GetUp().z < 0.5f) {
                        CWorld_Remove(pVehicle, 1);
                        pVehicle->DestroyEntity(3);
                    }
                }
            }
        }
    }
}

void CGarage_TidyUpGarageClose(CGarage* garage) {
    for (s32 i = ms_pVehiclePool->m_nSize - 1; i > 0; i--) {
        CVehicle* pVehicle = ms_pVehiclePool->GetSlot<CVehicle>(i, 0x8C0);
        if (pVehicle != NULL) {
            s32 vehType = pVehicle->m_vehType;
            if ((vehType == 0 || vehType == 6 || vehType == 9 || vehType == 8) &&
                pVehicle->m_nEntityStatus == STATUS_WRECKED &&
                CGarage_IsEntityTouching3D(garage, pVehicle)) {
                bool remove = false;
                if (garage->m_eGarageState == GS_FULLYCLOSED) {
                    remove = true;
                } else {
                    CBaseModelInfo* pModelInfo = CModelInfo::ms_modelInfoPtrs[pVehicle->m_nModelIndex];
                    CColModel* pColModel = pModelInfo->GetColModel();
                    for (s32 j = 0; j < pColModel->m_nNumSpheres; j++) {
                        CColSphere* pSphere = &pColModel->m_pSpheres[j];
                        CVector pos = TransformSphere(pVehicle->GetMatrix(), pSphere->m_vecCenter);
                        if (CGarage_IsPointInsideGarageWithMargin(pSphere->m_fRadius, garage, pos) != 1) {
                            remove = true;
                        }
                    }
                }
                if (remove) {
                    CWorld_Remove(pVehicle, 1);
                    pVehicle->DestroyEntity(3);
                }
            }
        }
    }
}

#else
INCLUDE_ASM("asm/nonmatchings/garages", FUN_004250f8);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00425268);
#endif

#ifdef NON_MATCHING
void CGarage_PlayerArrestedOrDied(CGarage* garage) {
    switch (garage->m_eGarageType) {
    case GARAGE_BOMBSHOP1:
    case GARAGE_BOMBSHOP2:
    case GARAGE_BOMBSHOP3:
    case GARAGE_RESPRAY:
    case GARAGE_FORCARTOCOMEOUTOF:
        switch (garage->m_eGarageState) {
        case GS_FULLYCLOSED:
        case GS_CLOSING:
        case GS_OPENING:
            garage->m_eGarageState = GS_OPENING;
            break;
        case GS_OPENED:
            break;
        }
        break;
    case GARAGE_MISSION:
    case GARAGE_COLLECTORSITEMS:
    case GARAGE_COLLECTSPECIFICCARS:
    case GARAGE_COLLECTCARS_1:
    case GARAGE_COLLECTCARS_2:
    case GARAGE_COLLECTCARS_3:
    case GARAGE_CRATE_GARAGE:
    case GARAGE_CRUSHER:
    case GARAGE_MISSION_KEEPCAR:
    case GARAGE_FOR_SCRIPT_TO_OPEN:
    case GARAGE_HIDEOUT_ONE:
    case GARAGE_HIDEOUT_TWO:
    case GARAGE_HIDEOUT_THREE:
    case GARAGE_FOR_SCRIPT_TO_OPEN_AND_CLOSE:
    case GARAGE_KEEPS_OPENING_FOR_SPECIFIC_CAR:
    case GARAGE_MISSION_KEEPCAR_REMAINCLOSED:
    case GARAGE_COLLECTCARS_4:
    case GARAGE_FOR_SCRIPT_TO_OPEN_FOR_CAR:
    case GARAGE_HIDEOUT_FOUR:
    case GARAGE_HIDEOUT_FIVE:
    case GARAGE_HIDEOUT_SIX:
    case GARAGE_HIDEOUT_SEVEN:
    case GARAGE_HIDEOUT_EIGHT:
    case GARAGE_HIDEOUT_NINE:
    case GARAGE_HIDEOUT_TEN:
        switch (garage->m_eGarageState) {
        case GS_FULLYCLOSED:
            break;
        case GS_OPENED:
        case GS_CLOSING:
        case GS_OPENING:
            garage->m_eGarageState = GS_CLOSING;
            break;
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/garages", FUN_004254e0);
#endif

#ifdef NON_MATCHING
void CGarage_CenterCarInGarage(CGarage* garage, CVehicle* pVehicle) {
    if (CGarage_IsAnyOtherCarTouchingGarage(garage, FindPlayerVehicle())) {
        return;
    }
    if (CGarage_IsAnyOtherPedTouchingGarage(garage, FindPlayerPed())) {
        return;
    }
    f32 posX = pVehicle->m_matrix.pos.x;
    f32 posY = pVehicle->m_matrix.pos.y;
    f32 posZ = pVehicle->m_matrix.pos.z;
    f32 centerX = (garage->m_fInfX + garage->m_fSupX) * 0.5f;
    f32 centerY = (garage->m_fInfY + garage->m_fSupY) * 0.5f;
    f32 dx = centerX - posX;
    f32 dy = centerY - posY;
    f32 dist = SqrtF(dx * dx + dy * dy);
    if (dist < 0.4f) {
        pVehicle->m_matrix.pos.x = centerX;
        pVehicle->m_matrix.pos.y = centerY;
    } else {
        f32 scale = 0.4f / dist;
        pVehicle->m_matrix.pos.y += dy * scale;
        pVehicle->m_matrix.pos.x = posX + dx * scale;
    }
    if (!CGarage_IsEntityEntirelyInside3D(0.3f, garage, pVehicle)) {
        CPlaceable_SetPosn(posX, posY, posZ, pVehicle);
    }
}

#else
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00425578);
#endif

#ifdef NON_MATCHING
s32 CGarage_IsPointInsideGarage(CGarage* garage, const CVector& pos) {
    if (pos.z < garage->m_fInfZ) {
        return 0;
    }
    if (pos.z > garage->m_fSupZ) {
        return 0;
    }
    f32 dx = pos.x - garage->m_fCorner1X;
    f32 dy = pos.y - garage->m_fCorner1Y;
    f32 dp1 = dx * garage->m_vDir1X + dy * garage->m_vDir1Y;
    if (dp1 < 0.0f || dp1 > garage->m_fDir1Len) {
        return 0;
    }
    f32 dp2 = dx * garage->m_vDir2X + dy * garage->m_vDir2Y;
    if (dp2 < 0.0f) {
        return 0;
    }
    if (dp2 > garage->m_fDir2Len) {
        return 0;
    }
    return 1;
}
#else
s32 FUN_004256f8(CGarage* garage, const CVector& pos) {
    if (pos.z < garage->m_fInfZ) {
        return 0;
    }
    if (pos.z > garage->m_fSupZ) {
        return 0;
    }
    f32 dx = pos.x - garage->m_fCorner1X;
    f32 dy = pos.y - garage->m_fCorner1Y;
    f32 dp1 = dx * garage->m_vDir1X + dy * garage->m_vDir1Y;
    if (dp1 < 0.0f || dp1 > garage->m_fDir1Len) {
        return 0;
    }
    f32 dp2 = dx * garage->m_vDir2X + dy * garage->m_vDir2Y;
    if (dp2 < 0.0f) {
        return 0;
    }
    if (dp2 > garage->m_fDir2Len) {
        return 0;
    }
    return 1;
}
#endif

#ifdef NON_MATCHING
s32 CGarage_IsPointInsideGarageWithMargin(f32 margin, CGarage* garage, const CVector& pos) {
    if (pos.z < garage->m_fInfZ - margin) {
        return 0;
    }
    if (pos.z > garage->m_fSupZ + margin) {
        return 0;
    }
    f32 dx = pos.x - garage->m_fCorner1X;
    f32 dy = pos.y - garage->m_fCorner1Y;
    f32 dp1 = dx * garage->m_vDir1X + dy * garage->m_vDir1Y;
    if (dp1 < -margin || dp1 > garage->m_fDir1Len + margin) {
        return 0;
    }
    f32 dp2 = dx * garage->m_vDir2X + dy * garage->m_vDir2Y;
    if (dp2 < -margin) {
        return 0;
    }
    if (dp2 > garage->m_fDir2Len + margin) {
        return 0;
    }
    return 1;
}
#else
s32 FUN_004257c8(f32 margin, CGarage* garage, const CVector& pos) {
    if (pos.z < garage->m_fInfZ - margin) {
        return 0;
    }
    if (pos.z > garage->m_fSupZ + margin) {
        return 0;
    }
    f32 dx = pos.x - garage->m_fCorner1X;
    f32 dy = pos.y - garage->m_fCorner1Y;
    f32 dp1 = dx * garage->m_vDir1X + dy * garage->m_vDir1Y;
    if (dp1 < -margin || dp1 > garage->m_fDir1Len + margin) {
        return 0;
    }
    f32 dp2 = dx * garage->m_vDir2X + dy * garage->m_vDir2Y;
    if (dp2 < -margin) {
        return 0;
    }
    if (dp2 > garage->m_fDir2Len + margin) {
        return 0;
    }
    return 1;
}
#endif

s32 FUN_004258a8(CGarage* garage) {
    s32 maxCars = 4;
    s32 n = garage->m_nMaxStoredCars;
    return (n < maxCars) ? n : maxCars;
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
void CStoredCar_StoreCar(CStoredCar* out, CVehicle* pVehicle) {
    out->m_nModelIndex = pVehicle->m_nModelIndex;
    out->m_fPosX = pVehicle->m_matrix.pos.x;
    out->m_fPosY = pVehicle->m_matrix.pos.y;
    out->m_fPosZ = pVehicle->m_matrix.pos.z;
    out->m_fForwardX = pVehicle->m_matrix.up.x;
    out->m_fForwardY = pVehicle->m_matrix.up.y;
    out->m_fForwardZ = pVehicle->m_matrix.up.z;
    out->m_nPrimaryColor = pVehicle->m_aColIndices1[0];
    out->m_nSecondaryColor = pVehicle->m_aColIndices1[1];
    out->m_nTertiaryColor = pVehicle->m_aColIndices1[2];
    out->m_nQuaternaryColor = pVehicle->m_aColIndices1[3];
    out->m_nExtraColors[0] = pVehicle->m_aColIndices2[0];
    out->m_nExtraColors[1] = pVehicle->m_aColIndices2[1];
    out->m_nExtraColors[2] = pVehicle->m_aColIndices2[2];
    out->m_nExtraColors[3] = pVehicle->m_aColIndices2[3];
    out->m_nRadioStation = pVehicle->m_nRadioStation;
    out->m_nVariationA = pVehicle->m_nVariationA;
    out->m_nVariationB = pVehicle->m_nVariationB;
    out->m_fTractionMultiplier = 1.0f;
    out->m_nFlags = 0;

    if (pVehicle->m_nFlags268 & 0x10000ULL) out->m_nFlags |= 0x8000;
    if (pVehicle->m_bBulletProof) out->m_nFlags |= 1;
    if (pVehicle->m_bFireProof) out->m_nFlags |= 2;
    if (pVehicle->m_bExplosionProof) out->m_nFlags |= 4;
    if (pVehicle->m_bCollisionProof) out->m_nFlags |= 8;
    if (pVehicle->m_bMeleeProof) out->m_nFlags |= 0x10;
    if (pVehicle->m_bTyresDontBurst) out->m_nFlags |= 0x20;
    if (pVehicle->m_bTakeLessDamage) out->m_nFlags |= 0x40;
    if (pVehicle->m_bIsHeavy) out->m_nFlags |= 0x80;

    s32 vehType = pVehicle->m_vehType;
    if (vehType == 0 || vehType == 9) {
        CAutomobile* pAutomobile = static_cast<CAutomobile*>(pVehicle);
        if (pVehicle->m_bFixedColour) out->m_nFlags |= 0x100;
        if (pAutomobile->m_bNotDamagedUpsideDown) out->m_nFlags |= 0x200;
        if (pAutomobile->m_nBombType != 0) out->m_nFlags |= (s32)pAutomobile->m_nBombType << 10;
        out->m_fTractionMultiplier = pAutomobile->m_fTraction;
    } else if (vehType == 6 || vehType == 8) {
        CBike* pBike = static_cast<CBike*>(pVehicle);
        if (pVehicle->m_bFixedColour) out->m_nFlags |= 0x100;
        out->m_fTractionMultiplier = pBike->m_fTraction;
    }
}

CVehicle* CStoredCar_RestoreCar(CStoredCar* car) {
    CStreaming_RequestModel(car->m_nModelIndex, 4, D_004C8008);
    s32 createdBy = (car->m_nFlags & 0x8000) ? 2 : 1;
    if (!CStreaming_HasModelLoaded(car->m_nModelIndex)) {
        return NULL;
    }
    D_00489250[6] = car->m_nVariationA;
    D_00489250[7] = car->m_nVariationB;
    CVehicle* pVehicle;
    if (IsPlaneModel(car->m_nModelIndex)) {
        pVehicle = static_cast<CVehicle*>(CBike_Construct(CVehicle_NewFromPool(0x6C0), car->m_nModelIndex, createdBy));
        static_cast<CBike*>(pVehicle)->BikeFlags64() |= 0x200000000ULL;
    } else if (IsBoatModel(car->m_nModelIndex)) {
        pVehicle = static_cast<CVehicle*>(FUN_0019c200(CVehicle_NewFromPool(0x4A0), car->m_nModelIndex, createdBy));
    } else if (IsCarModel(car->m_nModelIndex)) {
        pVehicle = static_cast<CVehicle*>(CAutomobile_Construct(CVehicle_NewFromPool(0x820), car->m_nModelIndex, createdBy, 1));
    } else if (IsBmxModel(car->m_nModelIndex)) {
        pVehicle = static_cast<CVehicle*>(CBmx_Construct(CVehicle_NewFromPool(0x6F0), car->m_nModelIndex, createdBy));
        static_cast<CBike*>(pVehicle)->BikeFlags64() |= 0x200000000ULL;
    } else if (IsHeliModel(car->m_nModelIndex)) {
        pVehicle = static_cast<CVehicle*>(FUN_00401b58(CVehicle_NewFromPool(0x860), car->m_nModelIndex, createdBy));
    } else if (IsTrainModel(car->m_nModelIndex)) {
        pVehicle = static_cast<CVehicle*>(FUN_002e62e8(CVehicle_NewFromPool(0x8C0), car->m_nModelIndex, createdBy));
    } else if (IsBikeModel(car->m_nModelIndex)) {
        pVehicle = static_cast<CVehicle*>(FUN_003f4c68(CVehicle_NewFromPool(0x8B0), car->m_nModelIndex, createdBy));
    } else {
        pVehicle = static_cast<CVehicle*>(CAutomobile_Construct(CVehicle_NewFromPool(0x820), car->m_nModelIndex, createdBy, 1));
    }

    pVehicle->m_nFlags = (pVehicle->m_nFlags & ~0x1F0ULL) | 0x40ULL;
    pVehicle->m_matrix.pos.x = car->m_fPosX;
    pVehicle->m_matrix.pos.y = car->m_fPosY;
    pVehicle->m_matrix.pos.z = car->m_fPosZ;
    pVehicle->m_matrix.up.x = car->m_fForwardX;
    pVehicle->m_matrix.up.y = car->m_fForwardY;
    pVehicle->m_matrix.up.z = car->m_fForwardZ;
    pVehicle->m_matrix.right.x = car->m_fForwardY;
    pVehicle->m_matrix.right.y = -car->m_fForwardX;
    pVehicle->m_matrix.right.z = 0.0f;
    pVehicle->m_matrix.at.x = 0.0f;
    pVehicle->m_matrix.at.y = 0.0f;
    pVehicle->m_matrix.at.z = 1.0f;
    pVehicle->SetDriver(NULL);

    pVehicle->m_aColIndices1[0] = car->m_nPrimaryColor;
    pVehicle->m_aColIndices1[1] = car->m_nSecondaryColor;
    pVehicle->m_aColIndices1[2] = car->m_nTertiaryColor;
    pVehicle->m_aColIndices1[3] = car->m_nQuaternaryColor;
    pVehicle->m_aColIndices2[0] = car->m_nExtraColors[0];
    pVehicle->m_aColIndices2[1] = car->m_nExtraColors[1];
    pVehicle->m_aColIndices2[2] = car->m_nExtraColors[2];
    pVehicle->m_aColIndices2[3] = car->m_nExtraColors[3];
    pVehicle->m_nRadioStation = car->m_nRadioStation;
    pVehicle->m_nDoorLock = 1;
    pVehicle->m_nFlags260 = (pVehicle->m_nFlags260 & ~0x800000000000ULL) | 0x400000000000000ULL;

    if (car->m_nFlags & 0x8000) pVehicle->m_nFlags268 |= 0x10000ULL;
    if (car->m_nFlags & 1) pVehicle->m_bBulletProof = true;
    if (car->m_nFlags & 2) pVehicle->m_bFireProof = true;
    if (car->m_nFlags & 4) pVehicle->m_bExplosionProof = true;
    if (car->m_nFlags & 8) pVehicle->m_bCollisionProof = true;
    if (car->m_nFlags & 0x10) pVehicle->m_bMeleeProof = true;
    if (car->m_nFlags & 0x20) pVehicle->m_bTyresDontBurst = true;
    if (car->m_nFlags & 0x40) pVehicle->m_bTakeLessDamage = true;

    tHandlingData* pHandling = static_cast<tHandlingData*>(pVehicle->m_pHandlingData);
    if (car->m_nFlags & 0x80) {
        pVehicle->m_bIsHeavy = true;
        pVehicle->m_fMass = pHandling->m_fMass * 3.0f;
        pVehicle->m_fTurnMass = pHandling->m_fTurnMass * 5.0f;
    } else {
        pVehicle->m_bIsHeavy = false;
        pVehicle->m_fMass = pHandling->m_fMass;
        pVehicle->m_fTurnMass = pHandling->m_fTurnMass;
    }

    s32 vehType = pVehicle->m_vehType;
    if (vehType == 0 || vehType == 9) {
        CAutomobile* pAutomobile = static_cast<CAutomobile*>(pVehicle);
        if (car->m_nFlags & 0x100) pVehicle->m_bFixedColour = true;
        if (car->m_nFlags & 0x200) pAutomobile->m_bNotDamagedUpsideDown = true;
        if (car->m_nFlags & 0x1C00) {
            pAutomobile->m_nBombType = (car->m_nFlags & 0x1C00) >> 10;
        }
        pAutomobile->m_fTraction = car->m_fTractionMultiplier;
    } else if (vehType == 6 || vehType == 8) {
        CBike* pBike = static_cast<CBike*>(pVehicle);
        if (car->m_nFlags & 0x100) pVehicle->m_bFixedColour = true;
        pBike->m_fTraction = car->m_fTractionMultiplier;
    }
    return pVehicle;
}

#else
INCLUDE_ASM("asm/nonmatchings/garages", FUN_004258c0);
INCLUDE_ASM("asm/nonmatchings/garages", FUN_00425b68);
#endif
