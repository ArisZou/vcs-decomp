#include "common.h"
#include "CVector.h"
#include "CMatrix.h"
#include "FrontendXtra.h"
#include "CRGBA.h"
#include "GsRegPair.h"
#include "CModelInfo.h"
#include "CCollision.h"
#include "CAutomobile.h"
#include "CBuilding.h"
#include "CEmpireAircraft.h"
#include "CPed.h"
#include "CPlayerInfo.h"
#include "CWorld.h"
#include "CRect.h"
#include "CWeapon.h"
#include "CPool.h"
#include "CSimpleAllocator.h"
#include "RwTexture.h"
#include "CStats.h"
#include "CStreaming.h"
#include "CPad.h"
#include "General.h"
#include "misc_00408380.h"

struct CEmpirePlane;
struct EmpireMapRender;
struct CEntityGridEntry;
struct CNearbyEntityGrids;

// Special model indices used by empire building markers (D_0048A040 + 0x36).
struct EmpireSpecialModelIndices {
    u8 m_pad00[0x36];
    u16 m_nEmpireBuildingModel; // 0x36
};

// One entry in the global empire-building interaction map (D_0051F710).
struct EmpireMapEntry {
    CVectorPad m_vecPos;        // 0x00..0x0F
    void* m_apAnims[6];         // 0x10..0x27
    s32 m_nStateTime;           // 0x28
    CBuilding* m_pBuilding;     // 0x2C
    s32 m_nState;               // 0x30
    s32 m_bActive;              // 0x34
    u8 m_pad38[8];              // 0x38..0x3F
};

struct EmpireMap {
    s32 m_nTotalEntries;        // 0x00
    s32 m_nActiveEntries;       // 0x04
    u8 m_pad08[8];              // 0x08..0x0F
    EmpireMapEntry m_aEntries[0x3C]; // 0x10..0xF0F
};

// Track segment recorded for an empire aircraft and later consumed by the
// tracking HUD/renderer. 0x60 bytes per entry.
struct EmpireAircraftTrackEntry {
    CVectorPad m_vecStart;      // 0x00
    CVectorPad m_vecEnd;        // 0x10
    f32 m_fRadius;              // 0x20
    f32 m_fCloseness;           // 0x24
    u32 m_nHandle;              // 0x28
    u8 m_bFlag2C;               // 0x2C
    u8 m_bFlag2D;               // 0x2D
    u8 m_pad2E[0x32];           // 0x2E..0x5F
};

extern "C" {
    extern u8 D_004B45A8[];
    extern GsBuffer00520F90 GsBuffer __asm__("D_00520F90");
    extern s32 GsRegQueueCount __asm__("D_00488308");
    extern u64 D_00729510[];
    extern GsRegPair D_00729510Regs[] __asm__("D_00729510");
    s32 FindEmpireSiteIndex(CEmpireMgr* mgr, const CVector* pos) __asm__("FUN_002e4ae0");
    CEmpireSite* GetEmpireSite(CEmpireMgr* mgr, s32 index) __asm__("FUN_002e4ac8");
    CEmpireSite* InitialiseEmpireSite(CEmpireSite* site) __asm__("FUN_002e4b88");
    void DestroyEmpireSite(CEmpireSite* site, s32 flags) __asm__("FUN_002e4bd0");
    f32 GetEmpireSiteIncomeScale(const CEmpireSite* site) __asm__("FUN_002e4c20");
    u32 GetEmpireSiteColour(const s32* siteOwner) __asm__("FUN_002e4cb8");
    void RemoveEmpireSiteObject(CEmpireSite* site) __asm__("FUN_002e5250");
    void RemoveEmpireSiteWorkshop(CEmpireSite* site) __asm__("FUN_002e55d0");
    f32 UpdateEmpireSiteModel(CEmpireSite* site, s32 (*siteModelIds)[6],
                              s32 (*siteModelIdsC)[3]) __asm__("FUN_002e4d38");
    void UpdateEmpireSiteObject(CEmpireSite* site) __asm__("FUN_002e4ef0");
    void UpdateEmpireSiteWorkshop(CEmpireSite* site, s32 modelId) __asm__("FUN_002e52a8");
    void EnsureStreamingMemory(u32 target, s64 force) __asm__("FUN_002e5790");
    void CStreaming_RequestModel(s32 id, s32 a, void* b) __asm__("FUN_003cb900");
    void CStreaming_RemoveModel(s32 id) __asm__("FUN_003cba00");
    s32 CStreaming_HasModelLoaded(s32 id) __asm__("FUN_003cba78");
    s32 Timer2_TestBoxVisibility(void* a, s32 b) __asm__("FUN_002f7528");
    u32 GsBuffer_GetFreeSpace(void* a) __asm__("FUN_00478628");
    void FUN_003a7a28(s32 a);
    void FUN_003a7a70(s32 a, void* b);
    u64 FUN_00444200(u64 a, u64 b);
    void Timer2_Nop(void) __asm__("FUN_002f7418");
    void Timer2_SetShaderProgram(void* a) __asm__("FUN_002f5cd8");
    void Timer2_SetBlendFlag(s32 a) __asm__("FUN_002f5d68");
    void Timer2_SetRenderMode(s32 a) __asm__("FUN_002f5d40");
    void Timer2_SetBackgroundColor(u32 a) __asm__("FUN_002f5ea0");
    void Timer2_EnableFlag(void) __asm__("FUN_002f8028");
    void Timer2_ResetDmaCallState(void) __asm__("FUN_002f8048");
    void Timer2_SetPendingDmaCall(void* a) __asm__("FUN_002f8070");
    void FUN_002f80a0(s32 a);
    void Timer2_SetStateMode(s32 a) __asm__("FUN_002f5e30");
    u32 FUN_0019c1c8(s32 drawId);
    void* FUN_0019c1d0(s32 drawId, u32 idx);
    void CEntity_RegisterReference(void* a, void* b) __asm__("FUN_0036d480");
    void CleanUpOldReference(void* a, void* b) __asm__("FUN_0036d4f8");
    void FUN_003af028(void* a, s32 b, s32 c);
    void SetMoveState(void* a, s32 b) __asm__("FUN_001ef918");

    extern u8 D_00490968[];
    extern u8 D_00490948[];
    extern u8 D_00490958[];
    extern void* gFrontendXtraWidgetVtbl[] __asm__("D_00490A58");
    extern u8 D_0048F098[];
    extern CPool* ms_pBuildingPool __asm__("D_00487A9C");
    extern EmpireSpecialModelIndices* gpModelIndices __asm__("D_0048A040");
    extern s32 D_004CD554;
    extern EmpireMap D_0051F710;
    extern CEmpireAircraft* D_00742AA0[];

    void CAutomobile_Destruct(void* self, s32 flags) __asm__("FUN_001344d0");
    void CWorld_Remove(void* obj, s32 arg) __asm__("FUN_0018fa50");
    void* GetAnimHierarchyFromSkinClump(u32 clump) __asm__("FUN_0019b478");
    u8* RpHAnimHierarchyGetMatrixArray(void* hierarchy) __asm__("FUN_0024e878");
    s32 RpHAnimIDGetIndex(void* hierarchy, s32 nodeId) __asm__("FUN_0024e880");
    void FUN_002abd80(void* obj, s8 r, s8 g, s8 b);
    void FUN_002abde8(void* obj, f32 b, f32 a, f32 c, f32 d);
    void FUN_002abea0(void* obj, f32 a, f32 b);
    void* FUN_002bb740(void* self);
    void FUN_002bb768(void* self, void* buf, s32 size, s32 unk);
    void* OperatorNewArray(s32 size) __asm__("FUN_002bd178");
    void FreeMemory(void* ptr) __asm__("FUN_002bd1a8");
    void RpClumpForAllAtomics(void* obj, void* callback, void* data) __asm__("FUN_002c01f8");
    void FUN_002ea050(void* obj);
    void FUN_002f0b20(void* self);
    void FUN_002f0f68(void* self);
    void FUN_002f38d0(void* obj);
    void Timer2_ResetCallbackState(void) __asm__("FUN_002f73d8");
    void Timer2_SetInstanceMatrix(void* a) __asm__("FUN_002f5560");
    void RemoveAllEmpireSiteObjects(CEmpireMgr* mgr) __asm__("FUN_002e43c8");
    void FUN_002e4bd0(u8* self, s32 flags);
    s32 FUN_002ee6f0(f32 yaw, f32 pitch, u8* self);
    s32 FUN_002eea28(f32 a, f32 b, u8* self);
    s32 IsPedPlayer(void* self) __asm__("FUN_0020c310");
    void* CVehicle_NewFromPool(s32 size) __asm__("FUN_003e68e0");
    void SetAutoPilotTargetEntity(void* ap, void* a, void* b) __asm__("FUN_002d1df0");
    f32 CWorld_FindGroundZForCoord(f32 x, f32 y) __asm__("FUN_00196778");
    f32 CWorld_FindGroundZFor3DCoord(f32 x, f32 y, f32 z, s32* found) __asm__("FUN_001967f8");
    void SetUpDriver(void* self) __asm__("FUN_003e90e8");
    s32 GetWaterLevelNoWaves(f32 x, f32 y, f32 z, f32* out) __asm__("FUN_0026f108");
    s32 CRopes_RegisterRope(s32 key, u32 a, CVectorPad* pos, u32 b, s64 c) __asm__("FUN_00225c20");
    u8* CPopulation_AddPed(s32 type, s32 model, const CVector* pos, s32 modifier, s32 flag) __asm__("FUN_002b2908");
    CVector* GetEmpireAircraftSlotOffset(CVector* out, CEmpireAircraft* self, s32 corner) __asm__("FUN_002eaaf8");
    CEmpireAircraft* CreateEmpireAircraft(CPed* player, s32 arg) __asm__("FUN_002ea060");
    s32 CheckEmpireAircraftSniperShot(const CVectorPad* start, const CVectorPad* end) __asm__("FUN_002ea400");
    s32 ProcessEmpireAircraftDropoff(CEmpireAircraft* self) __asm__("FUN_002ea700");
    void OpenVehicleDoorsByLevel(CVehicle* self) __asm__("FUN_002eb058");
    s32 CheckProjectileHitEmpireAircraft(const CVectorPad* pos, const CVectorPad* vel) __asm__("FUN_002eb1b8");
    s32 CheckBulletHitEmpireAircraft(const CVectorPad* p1, const CVectorPad* p2,
                                     CVectorPad* out, s32 delta) __asm__("FUN_002eb720");
    EmpireMapRender* InitializeEmpireMapRender(EmpireMapRender* self, s32 rows, s32 cols,
                                               s32 capacity, s32 mode) __asm__("FUN_002eba90");
    void SetEmpireMapRenderCellIndices(EmpireMapRender* self, s32 row, u32 col) __asm__("FUN_002ebec0");
    void SetEmpireMapRenderVertexPosition(EmpireMapRender* self, f32 x, f32 y, f32 z) __asm__("FUN_002ebf58");
    void SetEmpireMapRenderVertexComponent(EmpireMapRender* self, s32 component, f32 value) __asm__("FUN_002ebfb8");
    void SetEmpireMapRenderTexCoord(EmpireMapRender* self, f32 x, f32 y) __asm__("FUN_002ec018");
    void SetEmpireMapRenderAltCoord(f32 x, f32 y, f32 z, EmpireMapRender* self) __asm__("FUN_002ec070");
    void UpdateEmpireMapRenderRowSeams(EmpireMapRender* self) __asm__("FUN_002ec0e0");
    void AddEmpireMapRenderDraw(EmpireMapRender* self, CMatrix* matrix) __asm__("FUN_002ec1e0");
    void RenderEmpireMapRender(EmpireMapRender* self) __asm__("FUN_002ec360");
    CNearbyEntityGrids* InitializeNearbyEntityGrids(CNearbyEntityGrids* self) __asm__("FUN_002ec618");
    void CompactNearbyPedGrid(void* unused, CNearbyEntityGrids* self) __asm__("FUN_002ec698");
    void GetNearbyEntityGridEntryBounds(const CEntityGridEntry* entry, CVectorPad* outMin,
                                        CVectorPad* outMax) __asm__("FUN_002ec848");
    void SetNearbyEntityGridEntryBounds(f32 minX, f32 minY, f32 maxX, f32 maxY,
                                        CEntityGridEntry* entry) __asm__("FUN_002ec8b0");
    void GetNearbyEntityGridEntryCenterAndRadius(const CEntityGridEntry* entry,
                                                 CVectorPad* outCenter,
                                                 f32* outRadius) __asm__("FUN_002ed838");
    u32 CSimpleAllocator_GetLargestFreeBlock(void* self) __asm__("FUN_002bbb00");
    u32 CSimpleAllocator_GetFreeSpace(void* self) __asm__("FUN_002bc1a8");
    void* FUN_002bc1c8(void* self);
    void FUN_002bc220(void* self);
    void FUN_002bcc70(void* self, u32 value);
    void CFileMgr_WaitForReadRequests(s32 a, s32 b) __asm__("FUN_00221548");
    void FrontendXfer_ClearAll(s32 a) __asm__("FUN_003cd8a0");
    void CAutomobile_Construct(void* self, s32 modelIndex, u8 createdBy, s32 unk) __asm__("FUN_001337f0");
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    void GaragesNode_Destroy(void* self, s32 flags) __asm__("FUN_00410448");
    void InitEmpireAircraftGunOffset(s64 enable, s64 magic) __asm__("FUN_002eba08");
    void CVehicle_DeleteFromPool(void* ptr) __asm__("FUN_003e6910");
    void FUN_003f46a8(void* ptr);
    u32 CDamageManager_GetDoorStatus(void* ptr) __asm__("FUN_003f4818");
    void FUN_00408f20(void* value);
    void GaragesNode_Init(void* self) __asm__("FUN_00410380");
    void GaragesNode_Render(void* self) __asm__("FUN_00410608");
    void MenuWidget_SetOptionValue(void* self, u8 idx) __asm__("FUN_004109d8");
    void GaragesNode_SetupFont(void* self) __asm__("FUN_00411d88");
    void ZeroMemory(void* dst, s32 val, s32 size) __asm__("FUN_0045cfb8");
    void* StlPoolAlloc(u32 size) __asm__("FUN_0046fc98");
    void StlPoolFree(void* ptr, u32 size) __asm__("FUN_0046fcf0");
    void* AllocMemory(s32 size) __asm__("FUN_002bd148");
    void InitFXString(void* out, const char* key, void* tmp) __asm__("FUN_00471070");
    s32 MenuWidget_GetOptionValue(void* self, void* arg) __asm__("FUN_00410a40");
    void FUN_002f0d10(CFrontendXtraWidget* self, u32 idx, FXString* src);
    void* FUN_00479fd8(void* self, s32 count);
    void FUN_00479ec8(void* self, void* value);
    void FUN_0047a038(void* self, s32 count);
    void FUN_0047a268(void* out, void* self, void* value);
    void FUN_0047a388(void* self, void* value);
    void FUN_0047a4f0(void* self, void* end, void* value, void* out);
    CQuaternion* FUN_0024e468(CQuaternion* quat, f32 angle, const CVector* axis, s32 flag);
    void FUN_0024e420(const void* quat, void* matrix);
    CMatrix* FUN_002c04a8(void);
    s32 DestroyRwMatrix(void* ptr) __asm__("FUN_002c04c8");
    s32 GetCarGunFired(void* pad) __asm__("FUN_00285f20");
    s32 CarGunJustDown(void* pad) __asm__("FUN_00285f40");
    s32 GetHandBrake(void* pad) __asm__("FUN_00285fa0");
    CWeapon* CWeapon_Construct(CWeapon* weap, s32 type, s32 ammo) __asm__("FUN_002c0ce8");
    s32 CWeapon_FireInstantHit(CWeapon* weap, void* ent, CVectorPad* pos, void* veh, CVectorPad* p1, CVectorPad* p2) __asm__("FUN_002c3e48");
    void CWeapon_AddGunshell(f32 scale, void* ent, CVectorPad* pos, CVector* dir) __asm__("FUN_002c5ab0");
    void CWeapon_FireProjectile(f32 dist, CWeapon* weap, void* ent, CVectorPad* pos) __asm__("FUN_002c9660");
    void AddWindSource(CVectorPad* pos, u32 type) __asm__("FUN_002d1e70");
    void DMAudio_PlayOneShot(f32 unk, f32 vol, void* audio, s32 audioId, s32 soundId) __asm__("FUN_002fa458");
    RwSphere* FUN_0039fb60(void* atomic);
    s32 ProcessEmpirePlaneWeapons(CAutomobile* self) __asm__("FUN_002e8368");
    void ProcessEmpirePlane(CEmpirePlane* self) __asm__("FUN_002e7600");
    void FlyingControl(f32 p1, f32 p2, f32 p3, f32 p4, void* self, s32 type) __asm__("FUN_003ea6c8");
    CPlayerInfo* CPlayerPed_GetPlayerInfoForThisPlayerPed(void* ped) __asm__("FUN_00237fb0");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern u8 DMAudio[] __asm__("D_00520D60");
    void CEntity_Render(void* self) __asm__("FUN_003c3e58");
    void FUN_00395190(void* modelInfo, void* col1, void* col2);
    void RwFrameForAllObjects(void* frame, void* cb, void* data) __asm__("FUN_001b47a0");
    void CVehicle_SetAtomicFlagCB(void* self, void* atomic, s32 alpha) __asm__("FUN_003eee30");
    f32 Asin(f32 x) __asm__("FUN_0044a548");
    f32 NormaliseAngle(f32 x) __asm__("FUN_00369178");
    s32 CCullZones_PlayerNoRain(void) __asm__("FUN_0040d490");
    s32 CWanted_NumOfHelisRequired(void* ptr) __asm__("FUN_003aae58");
    void FindPlayerCoors(CVector* outPos) __asm__("FUN_0024a150");
    f32 Collision_DistToLine(const CVectorPad* l0, const CVectorPad* l1, const CVector* point) __asm__("FUN_00129ef0");
    void* FUN_0017ef10(s32 size);
    CPhysical* FUN_0017ee68(void* obj);
    void CPlaceable_SetPosn(f32 x, f32 y, f32 z, void* ent) __asm__("FUN_00472688");
    void CExplosion_AddExplosion(CEntity*, CEntity*, s32, const void*, s32, u8, u32, s32) __asm__("FUN_002e1140");
    void CWorld_Add(void* ent) __asm__("FUN_0018f8f8");
    s64 Mul64(u64 a, s64 b) __asm__("FUN_00443bc8");
    void* GetFirstVisibleAtomicCallback(u8* atomic, void** data) __asm__("func_001337C8");
    void* GetFirstObjectCallback(void* obj, void** data) __asm__("func_001337E0");

    extern s32 D_004881A4;
    extern LimbMovementInfo D_004881A8;
    extern s32 CGame_currArea __asm__("D_00489F7C");
    extern s32 D_004CD560;

    extern f32 D_00488198;
    extern f32 D_0048819C;
    void FUN_0013a0a0(void* self);
    s32 CWorld_GetIsLineOfSightClear(CVectorPad* p1, CVectorPad* p2, s32 a, s32 b,
                     s32 c, s32 d, s32 e, s32 f) __asm__("FUN_0018fc88");
    void CRopes_SetSpeedOfTopNode(s32 key, u32* vec) __asm__("FUN_00225e70");
    u8* FindPlayerEntity(void) __asm__("FUN_0024a350");
    s32 FUN_00285e80(void* pad);
    void FireOneInstantHitRound(CVectorPad* p1, CVectorPad* p2, s32 dmg) __asm__("FUN_002ce4a0");
    s32 CCullZones_NoPolice(void) __asm__("FUN_0040d420");

    u8* FUN_002e56d8(u8* self);
    u8* FUN_002e5710(u8* self);

    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern s32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern s32 m_FrameCounter __asm__("D_004CD124");
    extern u32 m_snPreviousTimeInMilliseconds __asm__("D_004CD16C");
    extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
    extern u8 TheCamera[] __asm__("D_006F44D0");
    extern f32 TheCamera_m_matrix_pos_x __asm__("D_006F4500");
    extern f32 TheCamera_m_matrix_pos_y __asm__("D_006F4504");
    extern void* gAnimManager __asm__("D_0048F048");
    extern s32 D_00520620;
    extern u8 D_00520624;
    extern EmpireMapEntry* D_00520628;
    extern u8 D_0052062C;
    extern CPed* D_00520630;

    extern u8 D_0051F700[];
    extern s32 D_004CD55C;
    extern EmpireAircraftTrackEntry D_0051F580[];
    extern LimbMovementInfo D_004881D8;
    extern u8* gpEmpireMgr __asm__("D_0048F050");
    extern u8 gStreamingHeap[] __asm__("D_0051F420");
    extern CStreamingPointerMap D_0051F558;
    extern LimbMovementInfo D_004881C0;
    extern s32 D_00488178[];
    extern s32 D_00488190;
    extern const CVector D_004B46E8;
    extern const CVector D_004B46F8;
    extern const CVector D_004B4708;
    extern const char D_004B47B0[];
    extern CVector D_004B46B8;
    extern CVector D_004B46C8;
    extern CVector D_004B46D8;
    extern LimbMovementInfo D_004881F0;
    extern LimbMovementInfo D_00488208;
    extern f32 D_00488220;
    extern f32 D_00488224;
    extern f32 D_00488228;
    extern f32 D_0048822C;
    extern f32 D_00488230;
    extern f32 D_0048823C;
    extern f32 D_00488240;
    extern f32 D_00488244;
    extern s32 CCarCtrl_NumAmbulancesOnDuty __asm__("D_0048A980");
    extern s32 CCarCtrl_NumFiretrucksOnDuty __asm__("D_0048A984");
    extern s32 PropertyDamage __asm__("D_004CD150");
    extern u8 gFireManager[] __asm__("D_0051D7D0");
    extern CPool* CTxdStore_ms_pTxdPool __asm__("D_00489ECC");
    extern s32 D_00488194;
    extern MoveRecord D_00741EA0[];

    s32 FUN_002bd038(void* self, u32* ptr);
    u32 FUN_00479e60(void* iterator);
    void* MemMoveBytes(void* dst, const void* src, s32 size) __asm__("FUN_0045cebc");
    void* RwTexDictionaryForAllTextures(void* dict, void* callback, void* data) __asm__("FUN_00346a10");
    s32 CVehicle_SetHandbrake(void* self, s32 value) __asm__("FUN_003f3718");
    void SetFrictionMoveSpeed(void* self, const CVectorPad* speed) __asm__("FUN_003562c0");
    s32 CPad_GetSteeringLeftRight(void* pad) __asm__("FUN_002852c0");
    s32 CPad_GetSteeringUpDown(void* pad) __asm__("FUN_00285460");
    u32 CPad_GetLookRight(void* pad) __asm__("FUN_00285ab0");
    u32 CPad_GetLookLeft(void* pad) __asm__("FUN_00285940");
    s32 FUN_00285e08(void* pad);
    s32 CPad_GetAccelerate(void* pad) __asm__("FUN_002861d0");
    s32 CPad_GetBrake(void* pad) __asm__("FUN_00286030");
    void FUN_00237c30(void* ped);
    CPed* FindPlayerPed(void) __asm__("FUN_0024a430");

    void CAutomobile_SetBumperDamage(void* self, s32 a, s32 b, s32 c) __asm__("FUN_00137e28");
    void CAutomobile_SetDoorDamage(void* self, s32 a, s32 b, s32 c) __asm__("FUN_00137ff8");
    void FUN_00138280(void* self, s32 a, s32 b);
    void FUN_0014e228(void* self, s32 value);
    s32 FUN_002e1140(void* victim, void* creator, s32 type, const CVectorPad* pos,
                     s32 time, u8 makeSound, u32 unk7, s32 unk8);
    void FUN_003f4af8(void* damageManager);
    void CVehicle_ChangeLawEnforcerState(void* self, s32 value) __asm__("FUN_003ea0e0");
    void CamShake(u8* cam, f32 force, f32 x, f32 y, f32 z) __asm__("FUN_00376a28");
    void FUN_003e9568(void* self, void* culprit, CVectorPad pos);
    void CFireManager_StartFireOnEntity(f32 strength, u8* fireMgr, void* entityOnFire, void* fleeFrom,
                      s32 propagation, s32 unk) __asm__("FUN_002bd7c8");
    void RegisterCarBlownUpByPlayer(void* self) __asm__("FUN_002aa058");

    bool FUN_002ee188(f32 yaw, f32 pitch, void* self);
    void FUN_002eef40(void* self, void* value, void* out, s32 arg3);
    void SetRGBA(CRGBA* col, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_003287d8");
    void CEmpireMgr_Alloc(void) __asm__("FUN_0046ffb8");

    CPed* FindPlayerPed(void) __asm__("FUN_0024a430");
    void CPlayerInfo_MakePlayerSafe(void*, s32) __asm__("FUN_0024a940");
    void SetWideScreenOff(void*) __asm__("FUN_0037c800");
    void SetWideScreenOn(void*) __asm__("FUN_0037c7b8");
    CAnimBlendAssociation* RpAnimBlendClumpGetAssociation(void*, s32) __asm__("FUN_001787e8");
    u8* GetPad(s32) __asm__("FUN_002852a8");
    void SetPedState(u8*, s32) __asm__("FUN_00219340");
    void CAnimManager_Alloc(void) __asm__("FUN_0046fe00");
    CAnimBlendAssociation* CAnimManager_BlendAnimation(f32, void*, void*, s32, s32) __asm__("FUN_00225148");
    void CAnimBlendAssociation_SetFinishCallback(void*, void*, void*) __asm__("FUN_0018ece8");
    CVehicle* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    void PlayOneShotScriptObject(s32, void*, s32) __asm__("FUN_00154c38");
    void UpdateRwFrame(void*) __asm__("FUN_003c3208");
    s32 IsPedInControl(void*) __asm__("FUN_001fd9e0");
    f32 CVectorAtan2(f32, f32) __asm__("FUN_0044a648");
    void CPlaceable_SetHeading(void*, f32) __asm__("FUN_003a60c8");
    void FUN_002ef390(u8* self, u8* ped);

    void UpdateNearbyEntityGrid(CNearbyEntityGrids* self, s32 idx) __asm__("FUN_002ec8f8");
    CEmpireMgr* InitializeEmpireMgr(CEmpireMgr* mgr) __asm__("FUN_002e3568");
    void DestroyEmpireMgr(CEmpireMgr* mgr, u32 flags) __asm__("FUN_002e4278");
    void UpdateEmpireSites(CEmpireMgr* mgr) __asm__("FUN_002e4428");
    s32 AddEmpireSite(CEmpireMgr* mgr, const CVectorPad* pos, f32 angle) __asm__("FUN_002e45a8");
    void AddEmpireSiteWithHeading(CEmpireMgr* mgr, const CVectorPad* pos,
                                  f32 unusedA, f32 unusedB, f32 unusedC,
                                  f32 headingCos) __asm__("FUN_002e4a60");
    void FUN_002e5250(u8* self);
    void* FUN_002ef490(void* self);
    f32 Acos(f32 x) __asm__("FUN_0044a448");
    void GaragesNode_RenderColored(void* self) __asm__("FUN_00410648");
    void RGBA_Make(void* dst, u8 b0, u8 b1, u8 b2, u8 b3) __asm__("FUN_00470e40");
    void Font_SetColor(void* buf) __asm__("FUN_003f4020");

    extern const char* D_00488068[];
    extern const char* D_00488120[];
    extern const char D_00488110[];
    extern s32 D_00488060;

    void CompleteEmpireBuildingEntry(CAnimBlendAssociation* assoc, void* entryData) __asm__("FUN_002ef1e8");
    EmpireMap* InitialiseEmpireMapEntries(EmpireMap* map) __asm__("FUN_002ef430");
    void RefreshEmpireMap(EmpireMap* map) __asm__("FUN_002ef4c0");
    s32 FindNearestEmpireMapEntry(EmpireMap* map, const CVector* pos) __asm__("FUN_002ef5e8");
    void UpdateEmpireMap(EmpireMap* map) __asm__("FUN_002ef6a8");
    s32 ActivateNearestEmpireMapEntry(EmpireMap* map, f32 x, f32 y) __asm__("FUN_002efeb0");
    void SetEmpireMapEntryAnimations(EmpireMap* map, s32 index,
                                     void* anim0, void* anim1, void* anim2,
                                     void* anim3, void* anim4, void* anim5)
        __asm__("FUN_002f0128");
    u64 CalculateAdler32(u64 adler, const u8* buf, u32 len) __asm__("FUN_002f01c8");
    void RenderColourOverlay(u32 color) __asm__("FUN_002f0360");
    CFrontendXtraWidget* InitialiseFrontendXtraWidget(CFrontendXtraWidget* self) __asm__("FUN_002f0768");
    void DestroyFrontendXtraWidget(CFrontendXtraWidget* self, u32 flags) __asm__("FUN_002f07b8");
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CEmpireMgr* InitializeEmpireMgr(CEmpireMgr* mgr) {
    mgr->m_pVtable = D_00490948;
    mgr->m_nTotalSites = 0;
    mgr->m_pSitesBegin = NULL;
    mgr->m_pSitesEnd = NULL;
    mgr->m_pSitesCap = NULL;

    for (s32 row = 0; row < 7; row++) {
        for (s32 col = 0; col < 6; col++) {
            mgr->m_aSiteModelIds[row][col] = -1;
            if (row > 0) {
                CBaseModelInfo* info = CModelInfo::GetModelInfo(
                    D_00488068[row * 6 + col], &mgr->m_aSiteModelIds[row][col]);
                if (info != NULL && (u32)(col - 3) < 3) {
                    CBaseModelInfo* modelInfo = CModelInfo::GetModelInfo(mgr->m_aSiteModelIds[row][col]);
                    CBaseModelInfo* sourceInfo = CModelInfo::GetModelInfo(mgr->m_aSiteModelIds[row][col - 3]);
                    modelInfo->m_bOwnsColModel = 0;
                    modelInfo->m_pColModel = sourceInfo->m_pColModel;
                }
            }
        }
    }

    for (s32 row = 0; row < 7; row++) {
        for (s32 col = 0; col < 3; col++) {
            mgr->m_aSiteModelIdsC[row][col] = -1;
            if (row > 0) {
                CBaseModelInfo* info = CModelInfo::GetModelInfo(
                    D_00488120[row * 3 + col], &mgr->m_aSiteModelIdsC[row][col]);
                if (info != NULL) {
                    CStreaming_RequestModel(mgr->m_aSiteModelIdsC[row][col], 5, D_004B45A8);
                }
            }
        }
    }

    mgr->m_nConsModelId = -1;
    CModelInfo::GetModelInfo(D_00488110, &mgr->m_nConsModelId);

    CVectorPad pos;
#define EMPIRE_ADD_SITE(vx, vy, vz, c, d) \
    do { \
        pos.x = (vx); \
        pos.y = (vy); \
        pos.z = (vz); \
        AddEmpireSiteWithHeading(mgr, &pos, 0.0f, 0.0f, (c), (d)); \
    } while (0)
#define EMPIRE_ADD_SITE_ANGLE(vx, vy, vz, angle) \
    do { \
        pos.x = (vx); \
        pos.y = (vy); \
        pos.z = (vz); \
        AddEmpireSite(mgr, &pos, (angle)); \
    } while (0)

    EMPIRE_ADD_SITE(-933.377991f, -1102.32996f, 13.8280001f, -1.0f, 7.54979013e-08f);
    EMPIRE_ADD_SITE(-1208.71704f, -649.096008f, 10.7110004f, -0.748652756f, 0.662962377f);
    EMPIRE_ADD_SITE(-928.958008f, -686.54303f, 10.2030001f, -0.999048233f, -0.0436193012f);
    EMPIRE_ADD_SITE(-964.10907f, -539.991577f, 9.94972038f, 0.66473484f, -0.747079372f);
    EMPIRE_ADD_SITE(-1151.62903f, -271.010986f, 10.3170004f, -0.0266727153f, 0.99964422f);
    EMPIRE_ADD_SITE(-886.721985f, -221.042007f, 10.033f, -0.697268605f, 0.716809928f);
    EMPIRE_ADD_SITE(-1201.89294f, -103.446999f, 10.4060001f, -0.707106769f, 0.707106769f);
    EMPIRE_ADD_SITE_ANGLE(-962.182983f, 194.503998f, 8.70300007f, -0.103236236f);
    EMPIRE_ADD_SITE(-704.539856f, 616.399841f, 10.0507116f, -0.666566193f, 0.745445848f);
    EMPIRE_ADD_SITE(-420.463348f, 868.509216f, 10.0312462f, 0.832368612f, -0.554222465f);
    EMPIRE_ADD_SITE(-973.635986f, 1036.16504f, 10.0450001f, 0.707106769f, 0.707106769f);
    EMPIRE_ADD_SITE(-657.551025f, 1091.23706f, 10.0609999f, 0.707106769f, -0.707106769f);
    EMPIRE_ADD_SITE(-648.04303f, 1491.70898f, 10.9209995f, 0.707106769f, -0.707106769f);
    EMPIRE_ADD_SITE(-397.808014f, 1400.65295f, 10.031002f, -0.707106769f, 0.707106769f);
    EMPIRE_ADD_SITE_ANGLE(481.36618f, 1308.92822f, 16.5569038f, -0.137514502f);
    EMPIRE_ADD_SITE(256.23114f, 1079.427f, 13.6053705f, -0.841814578f, 0.539766729f);
    EMPIRE_ADD_SITE(288.56015f, 899.850952f, 10.2992725f, -0.653607547f, 0.756833613f);
    EMPIRE_ADD_SITE(499.566162f, 627.308594f, 10.022356f, 0.707106769f, 0.707106769f);
    EMPIRE_ADD_SITE(410.417664f, 386.938202f, 10.6102695f, -0.591167271f, 0.806548953f);
    EMPIRE_ADD_SITE(373.498688f, 209.882828f, 10.0232706f, -0.680648685f, 0.732609987f);
    EMPIRE_ADD_SITE(283.807007f, -100.275421f, 10.3016148f, -0.533185899f, 0.845998108f);
    EMPIRE_ADD_SITE(299.345947f, -294.581299f, 10.9366264f, -0.706938326f, 0.707275212f);
    EMPIRE_ADD_SITE(463.861023f, 30.3729f, 10.0665846f, -0.706938326f, 0.707275212f);
    EMPIRE_ADD_SITE(345.531616f, -431.574402f, 9.11637592f, -0.369678766f, 0.929159641f);
    EMPIRE_ADD_SITE(273.639771f, -899.609436f, 9.1644249f, 0.848802567f, -0.528709948f);
    EMPIRE_ADD_SITE_ANGLE(203.816071f, -685.912231f, 9.46562386f, -0.210099995f);
    EMPIRE_ADD_SITE(-36.8120537f, -977.537415f, 10.2246399f, 0.0f, 1.0f);
    EMPIRE_ADD_SITE(56.6274529f, -1108.92468f, 9.42330074f, -0.707106769f, 0.707106769f);
    EMPIRE_ADD_SITE(-65.1749268f, -1380.80334f, 9.42116165f, -0.675590217f, 0.737277329f);
    EMPIRE_ADD_SITE_ANGLE(201.710495f, -1210.16907f, 9.40193939f, 4.61199999f);

#undef EMPIRE_ADD_SITE
#undef EMPIRE_ADD_SITE_ANGLE

    CRGBA color;
    for (s32 i = 0; i < 9; i++) {
        SetRGBA(&color, 0xFF, 0xFF, 0xFF, 0xFF);
        mgr->m_aSiteColors[i] = color;
        mgr->m_aSiteRank[i] = 0;
    }

    D_00488060 = 0;
    return mgr;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e3568);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void DestroyEmpireMgr(CEmpireMgr* mgr, u32 flags) {
    mgr->m_pVtable = D_00490948;
    RemoveAllEmpireSiteObjects(mgr);

    for (CEmpireSite* site = mgr->m_pSitesBegin; site != mgr->m_pSitesEnd; site++) {
        FUN_002e4bd0(reinterpret_cast<u8*>(site), 2);
    }

    CEmpireSite* sites = mgr->m_pSitesBegin;
    if (sites != NULL) {
        s32 count = mgr->m_pSitesCap - mgr->m_pSitesBegin;
        u32 bytes = (u32)(count * sizeof(CEmpireSite));
        if (bytes < 0x101) {
            StlPoolFree(sites, bytes);
        } else {
            FreeMemory(sites);
        }
    }

    mgr->m_pVtable = D_00490958;
    gpEmpireMgr = NULL;
    mgr->m_pVtable = D_0048F098;
    if (flags & 1) {
        FreeMemory(mgr);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4278);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (instruction count/scheduling diff only)
void RemoveAllEmpireSiteObjects(CEmpireMgr* mgr) {
    for (s32 i = 0; i < mgr->m_nTotalSites; i++) {
        FUN_002e5250(reinterpret_cast<u8*>(mgr->m_pSitesBegin + i));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e43c8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void UpdateEmpireSites(CEmpireMgr* mgr) {
    s32 ids[16];
    s32 count = 0;
    s32 bestId = -1;
    f32 bestDist = 1000000.0f;

    for (s32 i = 0; i < mgr->m_nTotalSites; i++) {
        CEmpireSite* site = mgr->m_pSitesBegin + i;
        f32 dist = UpdateEmpireSiteModel(site, mgr->m_aSiteModelIds, mgr->m_aSiteModelIdsC);
        UpdateEmpireSiteObject(site);
        UpdateEmpireSiteWorkshop(site, mgr->m_nConsModelId);

        s32 id = site->m_nModelId;
        if (id >= 0) {
            if (CStreaming_HasModelLoaded(id) == 0) {
                if (dist < bestDist) {
                    bestId = id;
                    bestDist = dist;
                }
                if (count < 0x10) {
                    ids[count++] = id;
                }
            }
        }
    }

    if (bestId >= 0) {
        CStreaming_RequestModel(bestId, 0xC, D_004B45A8);
    }

    if (count > 0) {
        s32 n = count;
        s32* it = ids;
        do {
            n--;
            if ((*it == 0 ? 1 : 0) == bestId) {
                CStreaming_RemoveModel(*it);
            }
            it++;
        } while (n != 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4428);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 AddEmpireSite(CEmpireMgr* mgr, const CVectorPad* pos, f32 angle) {
    CEmpireSite entry;
    InitialiseEmpireSite(&entry);

    CVectorPad position = *pos;
    entry.m_fHeading = angle;
    entry.m_vecPos.x = position.x;
    entry.m_vecPos.y = position.y;
    entry.m_vecPos.z = position.z;
    entry.m_vecPos.pad = position.pad;
    if (position.x == 0.0f && position.y == 0.0f) {
        entry.m_nSiteType = -1;
    }

    if (mgr->m_pSitesEnd == mgr->m_pSitesCap) {
        s32 oldSize = mgr->m_pSitesEnd - mgr->m_pSitesBegin;
        s32 grow = oldSize != 0 ? oldSize : 1;
        s32 newCap = oldSize + grow;

        CEmpireSite* newBuf = NULL;
        if (newCap != 0) {
            u32 bytes = (u32)(newCap * sizeof(CEmpireSite));
            if (bytes < 0x101) {
                newBuf = reinterpret_cast<CEmpireSite*>(StlPoolAlloc(bytes));
            } else {
                newBuf = reinterpret_cast<CEmpireSite*>(AllocMemory((s32)bytes));
            }
        }

        CEmpireSite* newEnd = newBuf;
        for (CEmpireSite* p = mgr->m_pSitesBegin; p != mgr->m_pSitesEnd; p++, newEnd++) {
            if (newEnd != NULL) {
                newEnd->CopyFrom(*p);
            }
        }
        if (newEnd != NULL) {
            newEnd->CopyFrom(entry);
        }
        newEnd++;

        for (CEmpireSite* p = mgr->m_pSitesBegin; p != mgr->m_pSitesEnd; p++) {
            FUN_002e4bd0(reinterpret_cast<u8*>(p), 2);
        }
        if (mgr->m_pSitesBegin != NULL) {
            u32 oldBytes = (u32)(mgr->m_pSitesCap - mgr->m_pSitesBegin) * sizeof(CEmpireSite);
            if (oldBytes < 0x101) {
                StlPoolFree(mgr->m_pSitesBegin, oldBytes);
            } else {
                FreeMemory(mgr->m_pSitesBegin);
            }
        }

        mgr->m_pSitesBegin = newBuf;
        mgr->m_pSitesEnd = newEnd;
        mgr->m_pSitesCap = newBuf + newCap;
    } else {
        if (mgr->m_pSitesEnd != NULL) {
            mgr->m_pSitesEnd->CopyFrom(entry);
        }
        mgr->m_pSitesEnd++;
    }

    s32 index = mgr->m_nTotalSites;
    mgr->m_nTotalSites = index + 1;
    FUN_002e4bd0(reinterpret_cast<u8*>(&entry), 2);
    return index;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e45a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (instruction count/scheduling diff only)
void AddEmpireSiteWithHeading(CEmpireMgr* mgr, const CVectorPad* pos,
                              f32 unusedA, f32 unusedB, f32 unusedC,
                              f32 headingCos) {
    (void)unusedA;
    (void)unusedB;
    (void)unusedC;

    f32 v = headingCos;
    if (v < -1.0f) {
        v = -1.0f;
    } else if (v > 1.0f) {
        v = 1.0f;
    }
    f32 angle = Acos(v);
    AddEmpireSite(mgr, pos, angle + angle);
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4a60);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CEmpireSite* GetEmpireSite(CEmpireMgr* mgr, s32 index) {
    return &mgr->m_pSitesBegin[index];
}
#else
extern "C" s32 FUN_002e4ac8(u8* self, s32 index) {
    return *(s32*)(self + 0x10) + index * 0x50;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 FindEmpireSiteIndex(CEmpireMgr* mgr, const CVector* pos) {
    for (s32 i = 0; i < mgr->m_nTotalSites; i++) {
        CEmpireSite* site = GetEmpireSite(mgr, i);
        if (site->m_vecPos.x == pos->x && site->m_vecPos.y == pos->y) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4ae0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (instruction ordering diff only)
CEmpireSite* InitialiseEmpireSite(CEmpireSite* site) {
    site->m_nLevel = 1;
    site->m_nModelId = -1;
    site->m_nOwnerId = -1;
    site->m_nSiteType = 0;
    site->m_nField0C = -1;
    site->m_nState = -1;
    site->m_bHasWorkshop = 0;
    site->m_fHeading = 0.0f;
    site->m_vecPos.x = 0.0f;
    site->m_vecPos.z = 0.0f;
    site->m_vecPos.y = 0.0f;
    site->m_pObject = NULL;
    site->m_pWorkshop = NULL;
    return site;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4b88);
#endif

extern "C" void FUN_002e5250(u8* self);
extern "C" void FUN_002e55d0(u8* self);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void DestroyEmpireSite(CEmpireSite* site, s32 flags) {
    FUN_002e5250(reinterpret_cast<u8*>(site));
    FUN_002e55d0(reinterpret_cast<u8*>(site));
    if (flags & 1) {
        FreeMemory(site);
    }
}
#else
extern "C" void FUN_002e4bd0(u8* self, s32 flags) {
    FUN_002e5250(self);
    FUN_002e55d0(self);
    if (flags & 1) {
        FreeMemory(self);
    }
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
f32 GetEmpireSiteIncomeScale(const CEmpireSite* site) {
    switch (site->m_nLevel) {
        case 1:
            return (f32)site->m_nField0C * 0.5f;
        case 2:
            return (f32)site->m_nField0C * (1.0f / 3.0f);
        case 3:
            return (f32)site->m_nField0C * 0.25f;
    }
    return 0.0f;
}
#else
extern "C" f32 FUN_002e4c20(u8* self) {
    switch (*(s32*)(self + 0x08)) {
        case 1:
            return (f32)*(s32*)(self + 0x0C) * 0.5f;
        case 2:
            return (f32)*(s32*)(self + 0x0C) * (1.0f / 3.0f);
        case 3:
            return (f32)*(s32*)(self + 0x0C) * 0.25f;
    }
    return 0.0f;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u32 GetEmpireSiteColour(const s32* siteOwner) {
    if (*siteOwner == -1) {
        CRGBA32 color;
        SetRGBA(reinterpret_cast<CRGBA*>(&color), 0x8C, 0xFF, 0x8C, 0xFF);
        return color.color32;
    }
    if (gpEmpireMgr == NULL) {
        CEmpireMgr_Alloc();
    }
    const u32* gangColours = reinterpret_cast<const u32*>(gpEmpireMgr + 0x120);
    return gangColours[*siteOwner];
}
#else
extern "C" u32 FUN_002e4cb8(s32* self) {
    if (*self == -1) {
        CRGBA color;
        SetRGBA(&color, 0x8C, 0xFF, 0x8C, 0xFF);
        return *(u32*)&color;
    }
    if (gpEmpireMgr == NULL) {
        CEmpireMgr_Alloc();
    }
    return *(u32*)(gpEmpireMgr + 0x120 + (*self) * 4);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
f32 UpdateEmpireSiteModel(CEmpireSite* site, s32 (*siteModelIds)[6],
                          s32 (*siteModelIdsC)[3]) {
    const CVectorPad& cameraPos = reinterpret_cast<const CMatrix*>(TheCamera)->pos;
    f32 posX = cameraPos.x;
    f32 posY = cameraPos.y;

    f32 selfX = site->m_vecPos.x;
    f32 selfY = site->m_vecPos.y;
    if (selfX == 0.0f && selfY == 0.0f) {
        return 1000000.0f;
    }

    f32 dx = posX - selfX;
    f32 dy = posY - selfY;
    f32 distSq = dx * dx + dy * dy;

    if (distSq > 160000.0f) {
        s32 modelId = site->m_nModelId;
        if (modelId >= 0 && CStreaming_HasModelLoaded(modelId) == 0) {
            CStreaming_RemoveModel(modelId);
        }
        site->m_nModelId = -1;
    } else {
        s32 level = site->m_nLevel;
        s32 siteType = site->m_nSiteType;
        if (level > 0 && siteType >= 0) {
            f32 absDx = dx < 0.0f ? -dx : dx;
            f32 absDy = dy < 0.0f ? -dy : dy;
            if (absDx > 200.0f || absDy > 200.0f) {
                s32 modelId = siteModelIdsC[siteType][level - 1];
                site->m_nField18 = 1;
                site->m_nModelId = modelId;
            } else {
                s32 index = (site->m_bHasWorkshop != 0) ? level + 2 : level - 1;
                s32 modelId = siteModelIds[siteType][index];
                site->m_nField18 = 0;
                site->m_nModelId = modelId;
            }
        }
    }
    return distSq;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4d38);
#endif

static inline void SetupEmpireSiteEntityModel(CEntity* entity, s32 modelId) {
    typedef void (*SetModelIndexFn)(CEntity*, s32);
    void** vtbl = reinterpret_cast<void**>(entity->m_vtable);
    ((SetModelIndexFn)vtbl[7])(entity, modelId);
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void UpdateEmpireSiteObject(CEmpireSite* site) {
    s32 modelId = site->m_nModelId;
    if (modelId < 0) {
        FUN_002e5250(reinterpret_cast<u8*>(site));
        return;
    }

    if (site->m_pObject != NULL &&
        site->m_pObject->m_nModelIndex != modelId &&
        (site->m_nField40 == 0 || CStreaming_HasModelLoaded(modelId) != 0)) {
        FUN_002e5250(reinterpret_cast<u8*>(site));
    }

    if (CStreaming_HasModelLoaded(modelId) == 0) {
        if (site->m_nField18 != 0) {
            CStreaming_RequestModel(modelId, 0xD, D_004B45A8);
        }
        return;
    }

    if (site->m_pObject != NULL) {
        return;
    }

    CPhysical* object = FUN_0017ee68(FUN_0017ef10(0x160));
    site->m_pObject = object;
    if (object == NULL) {
        return;
    }

    site->m_nField40 = site->m_nField18;
    SetupEmpireSiteEntityModel(object, modelId);
    object->SetPosn(site->m_vecPos.x, site->m_vecPos.y, site->m_vecPos.z);

    CMatrix& matrix = object->m_matrix;
    CVectorPad oldPos = matrix.pos;
    matrix.SetRotate(0.0f, 0.0f, site->m_fHeading);
    matrix.pos = oldPos;
    object->UpdateRW();

    object->UpdateRwFrame();
    object->m_nFlags = (object->m_nFlags & ~0x800ULL) | 0x800ULL;
    object->m_nPhysicalFlags |= 0x800000000ULL;

    CBaseModelInfo* info = CModelInfo::GetModelInfo(modelId);
    static_cast<CSimpleModelInfo*>(info)->m_flags |= 0x8000;
    CWorld_Add(object);
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4ef0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void RemoveEmpireSiteObject(CEmpireSite* site) {
    CPhysical* object = site->m_pObject;
    if (object != NULL) {
        CWorld_Remove(object, 1);
        object = site->m_pObject;
        if (object != NULL) {
            typedef void (*DestroyFn)(CPhysical*, s32);
            void** vtbl = reinterpret_cast<void**>(object->m_vtable);
            ((DestroyFn)vtbl[4])(object, 3);
        }
        site->m_pObject = NULL;
    }
}
#else
extern "C" void FUN_002e5250(u8* self) {
    u8* p = *(u8**)(self + 0x44);
    if (p != NULL) {
        CWorld_Remove(p, 1);
        p = *(u8**)(self + 0x44);
        if (p != NULL) {
            typedef void (*VtblFn)(void*, s32);
            ((VtblFn)(*(void***)(p + 0x5C))[4])(p, 3);
        }
        *(u32*)(self + 0x44) = 0;
    }
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void UpdateEmpireSiteWorkshop(CEmpireSite* site, s32 modelId) {
    if (modelId < 0) {
        return;
    }

    if (site->m_nState != 5 || site->m_nModelId == -1) {
        FUN_002e55d0(reinterpret_cast<u8*>(site));
        return;
    }

    CStreaming_RequestModel(modelId, 0xC, D_004B45A8);
    if (CStreaming_HasModelLoaded(modelId) == 0) {
        return;
    }
    if (site->m_pWorkshop != NULL) {
        return;
    }

    CPhysical* object = FUN_0017ee68(FUN_0017ef10(0x160));
    site->m_pWorkshop = object;
    if (object == NULL) {
        return;
    }

    SetupEmpireSiteEntityModel(object, modelId);
    object->SetPosn(site->m_vecPos.x, site->m_vecPos.y, site->m_vecPos.z);

    CMatrix& matrix = object->m_matrix;
    f32 oldX = matrix.pos.x;
    f32 oldY = matrix.pos.y;
    f32 oldZ = matrix.pos.z;
    matrix.SetRotate(0.0f, 0.0f, site->m_fHeading);
    matrix.pos.x = oldX;
    matrix.pos.y = oldY;
    matrix.pos.z = oldZ;
    object->UpdateRW();

    object->UpdateRwFrame();
    object->m_nFlags |= 0x800ULL;
    object->m_nPhysicalFlags |= 0x800000000ULL;

    CBaseModelInfo* info = CModelInfo::GetModelInfo(modelId);
    static_cast<CSimpleModelInfo*>(info)->m_flags |= 0x8000;
    CWorld_Add(object);
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e52a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void RemoveEmpireSiteWorkshop(CEmpireSite* site) {
    CPhysical* workshop = site->m_pWorkshop;
    if (workshop != NULL) {
        CWorld_Remove(workshop, 1);
        workshop = site->m_pWorkshop;
        if (workshop != NULL) {
            typedef void (*DestroyFn)(CPhysical*, s32);
            void** vtbl = reinterpret_cast<void**>(workshop->m_vtable);
            ((DestroyFn)vtbl[4])(workshop, 3);
        }
        site->m_pWorkshop = NULL;
    }
}
#else
extern "C" void FUN_002e55d0(u8* self) {
    u8* p = *(u8**)(self + 0x48);
    if (p != NULL) {
        CWorld_Remove(p, 1);
        p = *(u8**)(self + 0x48);
        if (p != NULL) {
            typedef void (*VtblFn)(void*, s32);
            ((VtblFn)(*(void***)(p + 0x5C))[4])(p, 3);
        }
        *(u32*)(self + 0x48) = 0;
    }
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" CPhysical* GetEmpireSiteObject(CEmpireSite* site) __asm__("FUN_002e5628");
extern "C" CPhysical* GetEmpireSiteObject(CEmpireSite* site) {
    CPhysical* obj = site->m_pObject;
    if (obj != NULL && site->m_nModelId != obj->m_nModelIndex) {
        return NULL;
    }
    return site->m_pObject;
}
__asm__(".balign 8\n");
#else
extern "C" void* FUN_002e5628(u8* self) {
    void* p = *(void**)(self + 0x44);
    if (p != NULL && *(s32*)(self + 0x14) != *(s16*)((u8*)p + 0x56)) {
        return NULL;
    }
    return *(void**)(self + 0x44);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" CSimpleAllocator* ResetStreamingAllocator(CSimpleAllocator* allocator) __asm__("FUN_002e5658");
extern "C" CSimpleAllocator* ResetStreamingAllocator(CSimpleAllocator* allocator) {
    FUN_002bb740(allocator);
    allocator->m_bInitialised = 0;
    allocator->m_pBuffer = NULL;
    return allocator;
}
#else
extern "C" u8* FUN_002e5658(u8* self) {
    FUN_002bb740(self);
    *(u32*)(self + 0x12C) = 0;
    *(u32*)(self + 0x130) = 0;
    return self;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void InitStreamingAllocator(CSimpleAllocator* allocator) __asm__("FUN_002e5688");
extern "C" void InitStreamingAllocator(CSimpleAllocator* allocator) {
    void* buf = OperatorNewArray(0x567000);
    allocator->m_pBuffer = buf;
    FUN_002bb768(allocator, buf, 0x567000, 0);
    allocator->m_bInitialised = 1;
}
#else
extern "C" void FUN_002e5688(u8* self) {
    void* buf = OperatorNewArray(0x567000);
    *(void**)(self + 0x130) = buf;
    FUN_002bb768(self, buf, 0x567000, 0);
    *(s32*)(self + 0x12C) = 1;
}
#endif

extern "C" u8* FUN_002e56d8(u8* self) {
    CStreaming::RegisterPointer(self + 0x14, 2, true);
    return self;
}

extern "C" u8* FUN_002e5710(u8* self) {
    CStreaming::UnregisterPointer(self + 0x14, 2);
    return self;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void RegisterClumpStreamingPointers(void* clump) __asm__("FUN_002e5740");
void RegisterClumpStreamingPointers(void* clump) {
    RpClumpForAllAtomics(clump, (void*)FUN_002e56d8, NULL);
}

// Logic-verified against SLUS_215.90
void UnregisterClumpStreamingPointers(void* clump) __asm__("FUN_002e5768");
void UnregisterClumpStreamingPointers(void* clump) {
    RpClumpForAllAtomics(clump, (void*)FUN_002e5710, NULL);
}
#else
extern "C" void FUN_002e5740(u8* self) {
    RpClumpForAllAtomics(self, (void*)FUN_002e56d8, NULL);
}

extern "C" void FUN_002e5768(u8* self) {
    RpClumpForAllAtomics(self, (void*)FUN_002e5710, NULL);
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void EnsureStreamingMemory(u32 target, s64 force) {
    CSimpleAllocator* heap = reinterpret_cast<CSimpleAllocator*>(gStreamingHeap);
    u32 current = CSimpleAllocator_GetLargestFreeBlock(heap);
    if (current >= target) {
        return;
    }
    if (force == 0) {
        u32 freeBytes = CSimpleAllocator_GetFreeSpace(heap);
        if (freeBytes < 400000) {
            return;
        }
    }
    CFileMgr_WaitForReadRequests(1, 0);
    FUN_002bcc70(heap, target);
    if (D_004CD554 == 0) {
        if (force == 0) {
            CFileMgr_WaitForReadRequests(0, 0);
            return;
        }
        FrontendXfer_ClearAll(0);
        FUN_002bcc70(heap, target);
        if (D_004CD554 == 0) {
            CFileMgr_WaitForReadRequests(1, 1);
            if (FUN_002bc1c8(heap) != 0) {
                FUN_002bc220(heap);
            }
            FUN_002bcc70(heap, target);
            if (D_004CD554 == 0) {
                CFileMgr_WaitForReadRequests(0, 0);
                return;
            }
        }
    }
    CStreaming::RelocatePointers();
    CFileMgr_WaitForReadRequests(0, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e5790);
#endif

#ifdef NON_MATCHING
struct StreamingTextureRef {
    void** m_pHandle;
};

// Logic-verified against SLUS_215.90
StreamingTextureRef* ReleaseTextureRasterData(StreamingTextureRef* texture) __asm__("FUN_002e58b8");
StreamingTextureRef* ReleaseTextureRasterData(StreamingTextureRef* texture) {
    if (*texture->m_pHandle != NULL) {
        FUN_00408f20(*texture->m_pHandle);
        *texture->m_pHandle = NULL;
    }
    return texture;
}
#else
extern "C" u8* FUN_002e58b8(u8* self) {
    s32** p = (s32**)self;
    if (**p != 0) {
        FUN_00408f20((void*)**p);
        **p = 0;
    }
    return self;
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CStreaming::RelocatePointers(void) {
    CSimpleAllocator* heap = reinterpret_cast<CSimpleAllocator*>(gStreamingHeap);
    CStreamingPointerMap* map = &D_0051F558;
    u32* movedKeysBegin = NULL;
    u32* movedKeysEnd = NULL;
    u32* movedKeysCap = NULL;

    // Find the first live node in the hash table.
    CStreamingPointerNode* firstNode = NULL;
    s32 bucketCount = map->m_pBucketsEnd - map->m_pBuckets;
    for (s32 i = 0; i < bucketCount; i++) {
        CStreamingPointerNode* node = map->m_pBuckets[i];
        if (node != NULL) {
            firstNode = node;
            break;
        }
    }

    // Walk the hash table and relocate the keys that moved with the allocator.
    CStreamingPointerNode* itNode = firstNode;
    while (itNode != NULL) {
        CStreamingPointerNode* curNode = itNode;
        u32 oldKey = reinterpret_cast<u32>(curNode->m_pPointer);

        CStreamingPointerNode* nextNode = curNode->m_pNext;
        if (nextNode == NULL) {
            CStreamingPointerMapIterator iterator;
            iterator.m_pNode = curNode;
            iterator.m_pMap = map;
            nextNode = reinterpret_cast<CStreamingPointerNode*>(FUN_00479e60(&iterator));
        }

        u32 newKey = oldKey;
        FUN_002bd038(heap, &newKey);
        if (newKey != oldKey) {
            CStreamingPointerMapIterator eraseIterator;
            eraseIterator.m_pNode = curNode;
            eraseIterator.m_pMap = map;
            FUN_00479ec8(map, &eraseIterator);

            if (movedKeysEnd == movedKeysCap) {
                u32 oldSize = (u32)(movedKeysEnd - movedKeysBegin);
                u32 grow = oldSize != 0 ? oldSize : 1;
                u32 newCap = oldSize + grow;
                u32* newBuf = NULL;
                if (newCap != 0) {
                    u32 bytes = newCap * sizeof(u32);
                    if (bytes < 0x101) {
                        newBuf = static_cast<u32*>(StlPoolAlloc(bytes));
                    } else {
                        newBuf = static_cast<u32*>(AllocMemory((s32)bytes));
                    }
                }

                u32* newEnd = newBuf;
                if (movedKeysEnd != movedKeysBegin) {
                    u32 oldBytes = oldSize * sizeof(u32);
                    newEnd = reinterpret_cast<u32*>(
                        static_cast<u8*>(MemMoveBytes(newBuf, movedKeysBegin, oldBytes)) + oldBytes);
                }
                *newEnd++ = newKey;

                if (movedKeysBegin != NULL) {
                    u32 capacityBytes = (u32)(movedKeysCap - movedKeysBegin) * sizeof(u32);
                    if (capacityBytes < 0x101) {
                        StlPoolFree(movedKeysBegin, capacityBytes);
                    } else {
                        FreeMemory(movedKeysBegin);
                    }
                }
                movedKeysBegin = newBuf;
                movedKeysEnd = newEnd;
                movedKeysCap = newBuf + newCap;
            } else {
                if (movedKeysEnd != NULL) {
                    *movedKeysEnd = newKey;
                }
                movedKeysEnd++;
            }
        }

        FUN_002bd038(heap, reinterpret_cast<u32*>(newKey));
        itNode = nextNode;
    }

    // Re-insert the relocated keys into the hash table.
    s32 movedCount = (s32)(movedKeysEnd - movedKeysBegin);
    FUN_0047a038(map, map->m_nNumEntries + movedCount);
    for (u32* p = movedKeysBegin; p != movedKeysEnd; p++) {
        CStreamingPointerMapInsertResult result;
        u32 key = *p;
        FUN_0047a268(&result, map, &key);
    }

    // Fix up pointers inside every recognized allocator block.
    s32 recordCount = D_004CD554;
    for (s32 i = 0; i < recordCount; i++) {
        MoveRecord* rec = &D_00741EA0[i];
        u8* newAddr = reinterpret_cast<u8*>(rec->m_newAddr);
        u32 oldAddr = rec->m_oldAddr;
        CStreamingBufferHeader* header = reinterpret_cast<CStreamingBufferHeader*>(newAddr);
        u32 tag = header->m_magic;
        s32 txdSlotIndex = -1;
        bool recognized = true;

        if (tag == 0x00746578) {
            for (s32 slotIdx = 0; slotIdx < 2000; slotIdx++) {
                TxdDef* def = CTxdStore_ms_pTxdPool->GetSlot<TxdDef>(slotIdx);
                if (def != NULL &&
                    reinterpret_cast<u8*>(def->texDict) == newAddr + sizeof(CStreamingBufferHeader)) {
                    txdSlotIndex = slotIdx;
                    break;
                }
            }
        } else if (tag == 0x43414D || tag == 0x6D646C) {
            recognized = true;
        } else if (tag == 0x616E696D || tag == 0x636F6C32) {
            recognized = true;
        } else {
            recognized = false;
        }

        if (!recognized) {
            continue;
        }

        u32* pointerOffsets = reinterpret_cast<u32*>(newAddr + header->m_pointerOffset);
        u32 count = header->m_pointerCount;
        for (u32 j = 0; j < count; j++) {
            u32 offset = pointerOffsets[j];
            if (offset != 0) {
                u32* target = reinterpret_cast<u32*>(newAddr + offset);
                *target = reinterpret_cast<u32>(newAddr) + (*target - oldAddr);
            }
        }

        if (txdSlotIndex != -1) {
            TxdDef* def = CTxdStore_ms_pTxdPool->GetSlot<TxdDef>(txdSlotIndex);
            RwTexDictionaryForAllTextures(def->texDict, (void*)ReleaseTextureRasterData, NULL);
        }
    }

    if (movedKeysBegin != NULL) {
        u32 capacityBytes = (u32)(movedKeysCap - movedKeysBegin) * sizeof(u32);
        if (capacityBytes < 0x101) {
            StlPoolFree(movedKeysBegin, capacityBytes);
        } else {
            FreeMemory(movedKeysBegin);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e5900);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CStreaming::RegisterPointer(void* ptr, s32 category, bool flag) {
    CSimpleAllocator* heap = reinterpret_cast<CSimpleAllocator*>(gStreamingHeap);
    if (flag ||
        (*reinterpret_cast<u32*>(ptr) - reinterpret_cast<u32>(heap->m_heapStart)) < heap->m_totalSize) {
        CStreamingPointerMap* map = &D_0051F558;
        CStreamingPointerMapInsertResult result;
        FUN_0047a038(map, map->m_nNumEntries + 1);
        FUN_0047a268(&result, map, &ptr);
        if (result.m_bInserted != 0) {
            D_00488178[category] += 1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e5e88);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CStreaming::UnregisterPointer(void* ptr, s32 category) {
    CStreamingPointerMap* map = &D_0051F558;
    s32 bucketCount = map->m_pBucketsEnd - map->m_pBuckets;
    u32 bucket = reinterpret_cast<u32>(ptr) % static_cast<u32>(bucketCount);
    CStreamingPointerNode* node = map->m_pBuckets[bucket];
    while (node != NULL && node->m_pPointer != ptr) {
        node = node->m_pNext;
    }
    if (node != NULL) {
        CStreamingPointerMapIterator iterator;
        iterator.m_pNode = node;
        iterator.m_pMap = map;
        FUN_00479ec8(map, &iterator);
        D_00488178[category] -= 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e5f50);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
u8* CStreaming::RegisterAtomicPointers(u8* self) {
    CStreamingPointerListOwner* owner = reinterpret_cast<CStreamingPointerListOwner*>(self);
    CStreamingPointerList* list = owner->m_pList;
    for (s32 i = 0; i < list->m_nCount; i++) {
        CStreamingPointerListItem* item = list->m_pItems[i];
        if (item->m_pPointer != NULL) {
            RegisterPointer(&item->m_pPointer, 2, true);
        }
        CStreamingPointerSubObject* sub = item->m_pSubObject;
        if (sub != NULL && sub->m_pPointer != NULL) {
            RegisterPointer(&sub->m_pPointer, 2, true);
        }
    }
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e6050);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
u8* CStreaming::UnregisterAtomicPointers(u8* self) {
    CStreamingPointerListOwner* owner = reinterpret_cast<CStreamingPointerListOwner*>(self);
    CStreamingPointerList* list = owner->m_pList;
    for (s32 i = 0; i < list->m_nCount; i++) {
        CStreamingPointerListItem* item = list->m_pItems[i];
        if (item->m_pPointer != NULL) {
            UnregisterPointer(&item->m_pPointer, 2);
        }
        CStreamingPointerSubObject* sub = item->m_pSubObject;
        if (sub != NULL && sub->m_pPointer != NULL) {
            UnregisterPointer(&sub->m_pPointer, 2);
        }
    }
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e6110);
#endif

extern "C" void FUN_002e61c8(u8* self) {
    RpClumpForAllAtomics(self, (void*)CStreaming::RegisterAtomicPointers, NULL);
}

extern "C" void FUN_002e61f0(u8* self) {
    RpClumpForAllAtomics(self, (void*)CStreaming::UnregisterAtomicPointers, NULL);
}

#ifdef NON_MATCHING
void StreamingPointerNoOp(void) __asm__("FUN_002e6218");
void StreamingPointerNoOp(void) {
}
#else
extern "C" void FUN_002e6218(void) {
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CStreaming::InitPointerMap(s64 init, s64 magic) {
    if (magic == 0xFFFF && init != 0) {
        ResetStreamingAllocator(reinterpret_cast<CSimpleAllocator*>(gStreamingHeap));
        CStreamingPointerMap* map = &D_0051F558;
        map->m_unk01 = 0;
        map->m_unk02 = 0;
        map->m_pBuckets = NULL;
        map->m_pBucketsEnd = NULL;
        map->m_unk10 = 0;
        map->m_nNumEntries = 0;
        void* value = FUN_00479fd8(map, 100);
        FUN_0047a388(&map->m_pBuckets, value);
        s32 zero = 0;
        FUN_0047a4f0(&map->m_pBuckets, map->m_pBucketsEnd, value, &zero);
        map->m_nNumEntries = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e6220);
#endif

extern "C" void FUN_002e62c8(void) {
    CStreaming::InitPointerMap(1, 0xFFFF);
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CEmpireAircraft* CEmpireAircraft::Construct(s32 modelIndex, u8 createdBy) {
    CAutomobile::Construct(modelIndex, createdBy, 1);

    m_fGunYaw = 0.0f;
    m_vtable = D_00490968;
    m_nFlags820 &= ~0x300u;
    m_fUnk844 = 10.0f;
    m_nPhysicalFlags |= 0x0080000000000000ULL;
    m_nActiveSlots = 4;
    m_vehType = 4;
    m_fGunPitch = 0.0f;
    m_fGunRoll = 0.0f;
    m_fPropSpeed = 0.0f;
    m_nUnk834 = 0;
    m_fRotorAngle = 0.0f;
    m_fTailRotorAngle = 0.0f;
    m_fUnk848 = 10.0f;
    m_fUnk840 = 10.0f;
    m_fUnk84C = 0.0f;
    m_fTrackCloseness = 0.0f;
    m_nTrackProgress = 0;
    m_nUnk8AC = 0;
    for (s32 i = 3; i >= 0; i--) {
        m_aSlotTimers[i] = 0;
    }
    m_nLastHistoryUpdate = m_snTimeInMilliseconds;
    for (s32 i = 5; i >= 0; i--) {
        m_aTrackHistoryX[i] = 0.0f;
        m_aTrackHistoryY[i] = 0.0f;
    }
    m_nDeliveryTimer = 0;
    m_nNextDropoffTime = m_snTimeInMilliseconds;
    m_nFlags268 |= 0x100000ULL;
    AutoPilot.m_nUnk219 = 10;
    m_nUnk850 = 0;
    m_bTrackTarget = 0;
    m_nUnk8A4 = 0x10;
    f32 value = RandFloat01();
    m_fSpawnTimer = value * 6.0f + 2.0f;
    return this;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e62e8);
#endif

#ifdef NON_MATCHING
void DestroyEmpireAircraft(CEmpireAircraft* aircraft, s32 flags) __asm__("FUN_002e6460");
void DestroyEmpireAircraft(CEmpireAircraft* aircraft, s32 flags) {
    aircraft->m_vtable = D_00490968;
    CAutomobile_Destruct(aircraft, 0);
    if (flags & 1) {
        CVehicle_DeleteFromPool(aircraft);
    }
}
#else
extern "C" void FUN_002e6460(u8* self, s32 flags) {
    *(void**)(self + 0x5C) = D_00490968;
    CAutomobile_Destruct(self, 0);
    if (flags & 1) {
        CVehicle_DeleteFromPool(self);
    }
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CEmpireAircraft::ProcessControl() {
    CAutomobile::ProcessControl();

    bool usePad1 = false;
    CPed* driver = m_pDriver;
    if (driver != NULL) {
        usePad1 = driver->m_nPedType == 1;
    }

    CPad* pad = CPad::GetPad(usePad1 ? 1 : 0);
    if (pad->HornJustDown()) {
        m_bTrackTarget = (m_bTrackTarget == 0) ? 1 : 0;
    }

    bool bTracking = false;
    bool bCanDeliver = false;
    CPhysical* target = NULL;

    if ((m_nFlags & 0x200000ULL) != 0) {
        m_fTrackCloseness = 0.0f;
    } else if (CCullZones_PlayerNoRain() != 0) {
        m_fTrackCloseness = 0.0f;
    } else {
        s32 state = AutoPilot.m_nCarMission;
        bool resolved = false;

        if (state == 0x1B) {
            bool inVehicle = false;
            if (FindPlayerVehicle() != NULL) {
                if (reinterpret_cast<CVehicle*>(FindPlayerVehicle())->m_vehType == 4) {
                    inVehicle = true;
                } else if (reinterpret_cast<CVehicle*>(FindPlayerVehicle())->m_vehType == 5) {
                    inVehicle = true;
                }
            }
            if (!inVehicle) {
                target = reinterpret_cast<CPhysical*>(FindPlayerEntity());
                bTracking = true;
                bCanDeliver = true;
                resolved = true;
            }
        }

        if (!resolved) {
            if (state == 0x1D) {
                target = AutoPilot.m_pTargetCar;
                if (target != NULL && (m_nFlags820 & 0x200u) != 0) {
                    bTracking = true;
                    bCanDeliver = false;
                    resolved = true;
                }
            }
        }

        if (!resolved) {
            if (m_nEntityStatus == STATUS_PLAYER &&
                m_nModelIndex == 0x105 &&
                m_bTrackTarget != 0) {
                bTracking = true;
                bCanDeliver = false;
                target = NULL;
            }
        }

        if (m_bIsInWater) {
            bTracking = false;
            bCanDeliver = false;
        }
        m_bTrackTarget = bTracking ? 1 : 0;

        if (bTracking) {
            CVectorPad targetPos;
            CVectorPad targetVel;
            if (target != NULL) {
                targetPos = target->m_matrix.pos;
                targetVel = target->m_vecFrictionMoveSpeed;
            } else {
                targetPos = m_matrix * CVectorPad(0.0f, 10.0f, -30.0f);
                targetPos.pad = 0.0f;
                targetVel = m_vecFrictionMoveSpeed;
            }

            s32 delta = m_snTimeInMilliseconds - m_nLastHistoryUpdate;
            while (delta > 1000) {
                delta -= 1000;
                for (s32 k = 5; k > 0; k--) {
                    m_aTrackHistoryX[k] = m_aTrackHistoryX[k - 1];
                    m_aTrackHistoryY[k] = m_aTrackHistoryY[k - 1];
                }
                m_nLastHistoryUpdate += 1000;
                m_aTrackHistoryX[0] =
                    targetPos.x + targetVel.x * 50.0f + targetVel.x * 50.0f;
                m_aTrackHistoryY[0] =
                    targetPos.y + targetVel.y * 50.0f + targetVel.y * 50.0f;
            }

            f32 frac = (f32)delta * 0.001f;
            m_fTrackPosZ = targetPos.z;
            f32 interpX = m_aTrackHistoryX[1] * frac +
                          m_aTrackHistoryX[2] * (1.0f - frac);
            f32 interpY = m_aTrackHistoryY[1] * frac +
                          m_aTrackHistoryY[2] * (1.0f - frac);
            m_fTrackPosX = interpX;
            m_fTrackPosY = interpY;

            f32 dx = interpX - m_matrix.pos.x;
            f32 dy = interpY - m_matrix.pos.y;
            f32 dist = CVectorSqrt(dx * dx + dy * dy);
            f32 closeness;
            if (dist > 60.0f) {
                closeness = 0.0f;
            } else if (dist < 40.0f) {
                closeness = 1.0f;
            } else {
                closeness = 1.0f - (dist - 40.0f) * 0.05f;
            }
            m_fTrackCloseness = closeness;

            f32 tdx = targetPos.x - interpX;
            f32 tdy = targetPos.y - interpY;
            if (closeness < 0.9f || tdx * tdx + tdy * tdy > 49.0f) {
                m_nUnk2A4 = m_snTimeInMilliseconds;
                m_nDeliveryTimer = m_snTimeInMilliseconds;
            } else if ((u32)m_nNextDropoffTime < (u32)m_snTimeInMilliseconds) {
                DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, m_audioEntityId, 0x71);
                m_nNextDropoffTime =
                    m_snTimeInMilliseconds + (s32)(CGeneral::GetRandomNumber() & 0xFFF) + 0x1194;
            }

            if (bCanDeliver && driver != NULL && driver->m_fHealth > 0.0f) {
                s32 threshold = 0;
                CPed* playerPed = reinterpret_cast<CPed*>(FindPlayerPed());
                switch (playerPed->m_nWantedLevel) {
                    case 0:
                    case 1:
                    case 2:
                        threshold = 999999;
                        break;
                    case 3:
                        threshold = 10000;
                        break;
                    case 4:
                        threshold = 5000;
                        break;
                    case 5:
                        threshold = 3500;
                        break;
                    case 6:
                        threshold = 2000;
                        break;
                }
                if (CCullZones_NoPolice() != 0) {
                    threshold /= 2;
                }
                if (target != reinterpret_cast<CPed*>(FindPlayerPed())) {
                    threshold = 5000;
                }

                playerPed = reinterpret_cast<CPed*>(FindPlayerPed());
                if ((playerPed->m_nPedFlags3 & 0x1000000000000ULL) != 0) {
                    m_nUnk2A4 = m_snTimeInMilliseconds;
                    m_nDeliveryTimer = m_snTimeInMilliseconds;
                } else {
                    CVectorPad point = m_matrix * CVectorPad(0.0f, 3.5f, -1.0f);
                    point.pad = 0.0f;

                    s32 lastTime = m_nDeliveryTimer;
                    if ((u32)(lastTime + threshold) < (u32)m_snTimeInMilliseconds) {
                        if ((u32)(lastTime + threshold) >= (u32)m_snPreviousTimeInMilliseconds) {
                            if (CWorld::GetIsLineOfSightClear(&point, &targetPos, 1, 0, 0, 0, 0, 0) == 0) {
                                m_nUnk2A4 = m_snTimeInMilliseconds;
                                m_nDeliveryTimer = m_snTimeInMilliseconds;
                            }
                            lastTime = m_nDeliveryTimer;
                        }

                        if ((u32)(lastTime + threshold) < (u32)m_snTimeInMilliseconds &&
                            m_nUnk2A4 < (u32)m_snTimeInMilliseconds) {
                            CVectorPad spawnPos = targetPos;
                            spawnPos.x += (f32)((s32)(CGeneral::GetRandomNumber() & 0xFF) - 0x80) * 0.02f;
                            spawnPos.y += (f32)((s32)(CGeneral::GetRandomNumber() & 0xFF) - 0x80) * 0.02f;

                            f32 diffX = targetPos.x - point.x;
                            f32 diffY = targetPos.y - point.y;
                            f32 diffZ = targetPos.z - point.z;
                            f32 lenSq = diffX * diffX + diffY * diffY + diffZ * diffZ;
                            f32 dirX = diffX;
                            f32 dirY = diffY;
                            f32 dirZ = diffZ;
                            if (lenSq <= 0.0f) {
                                dirX = 1.0f;
                            } else {
                                f32 inv = 1.0f / CVectorSqrt(lenSq);
                                dirX *= inv;
                                dirY *= inv;
                                dirZ *= inv;
                            }

                            CVectorPad p1 = point + CVectorPad(dirX, dirY, dirZ) * 3.0f;
                            p1.pad = 0.0f;

                            CVectorPad p2 = spawnPos + CVectorPad(dirX, dirY, dirZ) * 3.0f;
                            p2.pad = 0.0f;

                            FireOneInstantHitRound(&p1, &p2, 0x14);
                            DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, m_audioEntityId, 0x37);
                            if (RandFloat01() < D_00488198) {
                                m_nUnk2A4 = m_snTimeInMilliseconds + 400;
                            } else {
                                m_nUnk2A4 = m_snTimeInMilliseconds + 0x96;
                            }
                        }
                    }
                }
            }
        }
    }

    if (AutoPilot.m_nCarMission == 0x1B && m_nActiveSlots != 0) {
        ProcessEmpireAircraftDropoff(this);
    }

    for (s32 i = 0; i < 4; i++) {
        u8& counter = m_aSlotTimers[i];
        if (counter == 0) {
            continue;
        }
        counter--;

        CVector corner;
        GetEmpireAircraftSlotOffset(&corner, this, i);
        CVectorPad world = m_matrix * corner;
        world.pad = 0.0f;
        s32 key = (s32)(reinterpret_cast<u8*>(this) + i);
        CRopes_RegisterRope(key, 1, &world, 0, 0);

        if (counter == 0) {
            CVector scaledCorner;
            GetEmpireAircraftSlotOffset(&scaledCorner, this, i);
            f32 cx = scaledCorner.x * 0.05f;
            f32 cy = scaledCorner.y * 0.05f;
            f32 cz = scaledCorner.z * 0.05f;

            CVectorPad update = Multiply3x3(m_matrix, CVectorPad(cx, cy, cz));
            update.z = 0.0f;
            update.pad = 0.0f;
            CRopes_SetSpeedOfTopNode(key, reinterpret_cast<u32*>(&update));
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e64b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CEmpireAircraft::ProcessControlInputs(u8 padNum) {
    bool bDriverInvalid = false;
    CPed* driver = m_pDriver;
    if (driver == NULL) {
        bDriverInvalid = true;
    } else if (!driver->IsPedInControl()) {
        bDriverInvalid = driver->m_nPedState != CPed::PED_DRIVING;
    }

    if (bDriverInvalid) {
        m_fGunYaw = 0.0f;
        m_fPropSpeed = 0.0f;
        m_fGunPitch = 0.0f;
        m_fGunRoll = 0.0f;
        return;
    }

    CPad* pad = CPad::GetPad(static_cast<s32>(padNum));
    s32 accel = pad->GetAccelerate();
    s32 brake = pad->GetBrake();
    m_fPropSpeed = static_cast<f32>(accel - brake) * 0.003921569f;

    if (D_00488194 == 0) {
        m_fGunPitch = static_cast<f32>(pad->GetSteeringUpDown()) * 0.0078125f;
        m_fGunRoll = static_cast<f32>(-pad->GetSteeringLeftRight()) * 0.0078125f;

        u32 yaw = static_cast<u32>(pad->GetLookRight());
        m_fGunYaw = static_cast<f32>(yaw);
        if (pad->GetLookLeft() != 0) {
            m_fGunYaw = -1.0f;
        }
    } else {
        m_fGunPitch = static_cast<f32>(pad->GetSteeringUpDown()) * 0.0078125f;

        u32 pitch = static_cast<u32>(pad->GetLookLeft());
        m_fGunRoll = static_cast<f32>(pitch);
        if (pad->GetLookRight() != 0) {
            m_fGunRoll = -1.0f;
        }
        m_fGunYaw = static_cast<f32>(pad->GetSteeringLeftRight()) * 0.0078125f;
    }

    if (pad->GetHorn() && m_matrix.at.z > 0.0f) {
        const CVectorPad& right = m_matrix.right;
        const CVectorPad& forward = m_matrix.up;
        tFlyingHandlingData* flyingHandling =
            reinterpret_cast<tFlyingHandlingData*>(m_pFlyingHandlingData);

        CVectorPad lateral(-right.y, right.x, 0.0f);
        lateral.Normalise();
        f32 lateralDot =
            DotProduct(m_vecFrictionMoveSpeed, lateral) * flyingHandling->m_fPitchStab;
        if (lateralDot > 2.0f) {
            lateralDot = 2.0f;
        }
        if (lateralDot < -2.0f) {
            lateralDot = -2.0f;
        }
        m_fGunPitch = lateralDot;

        CVectorPad longitudinal(forward.y, -forward.x, 0.0f);
        longitudinal.Normalise();
        f32 longitudinalDot =
            DotProduct(m_vecFrictionMoveSpeed, longitudinal) * flyingHandling->m_fRollStab;
        if (longitudinalDot > 2.0f) {
            longitudinalDot = 2.0f;
        }
        if (longitudinalDot < -2.0f) {
            longitudinalDot = -2.0f;
        }
        m_fGunRoll = longitudinalDot;
    }

    m_fSteerAngle = 0.0f;
    m_fGasPedal = 0.0f;
    m_fBrakePedal = 1.0f;
    CVehicle_SetHandbrake(this, 0);

    if (pad->DisablePlayerControls != 0) {
        reinterpret_cast<CPlayerPed*>(FindPlayerPed())->KeepAreaAroundPlayerClear();

        f32 speed = m_vecFrictionMoveSpeed.Magnitude();
        if (speed > 0.28f) {
            CVectorPad clampedSpeed = m_vecFrictionMoveSpeed * (0.28f / speed);
            SetFrictionMoveSpeed(clampedSpeed);
        }
    }

    if (m_fHealth < 250.0f) {
        m_fPropSpeed = -0.1f;
        m_fGunYaw += 0.5f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e7068);
#endif

#ifdef NON_MATCHING
struct CEmpirePlane : public CAutomobile {
    u8 m_pad820[0x04];          // 0x820..0x823
    CVector m_vecPropDamage;    // 0x824..0x82F
    f32 m_fPropSpeed;           // 0x830
    u8 m_pad834[0x8C0 - 0x834];
};

struct CMatrixCleanupGuard {
    void* ptr;
    u32 pad;
    u64 flags;
};

// Logic-verified against SLUS_215.90
void ProcessEmpirePlane(CEmpirePlane* self) {
    bool bBustedPlayerDriver = false;
    bool bPlayRotorSound = false;
    f32& rotorSpeed = self->m_aWheelSkidUnk[1];
    tHandlingData* handling = reinterpret_cast<tHandlingData*>(self->m_pHandlingData);
    CPed* playerPed = reinterpret_cast<CPed*>(FindPlayerPed());

    if (self->m_pDriver == playerPed) {
        CPlayerInfo* playerInfo = CPlayerPed_GetPlayerInfoForThisPlayerPed(FindPlayerPed());
        bBustedPlayerDriver = playerInfo->m_WBState == WBSTATE_BUSTED;
    }

    s16 model = self->m_nModelIndex;
    u32 status = static_cast<u32>(self->m_nEntityStatus);
    f32& planeTimer = D_0048819C;

    bool bShouldUpdate = false;
    if (status == STATUS_PLAYER) {
        planeTimer = 3.0f;
        bShouldUpdate = true;
    } else if (status == STATUS_PLAYER_REMOTE || status == STATUS_PHYSICS ||
               planeTimer > 0.0f) {
        bShouldUpdate = true;
    }

    if (bShouldUpdate) {
        planeTimer -= ms_fTimeStep * 0.02f;

        bool bInWaterAndSlow = false;
        if ((self->m_nFlags268 & 0x400ULL) == 0) {
            if ((self->m_nPhysicalFlags & (1ULL << 58)) == 0 ||
                (handling->m_nHandlingFlags & 0x80000) == 0 ||
                self->m_fPropSpeed > 0.0f) {
                self->m_nPhysicalFlags &= ~(1ULL << 58);
            } else {
                bInWaterAndSlow = true;
                rotorSpeed = 0.15f;
            }
        }

        if (!bInWaterAndSlow) {
            if ((self->m_nFlags268 & 0x400ULL) == 0 &&
                self->m_pDriver != NULL && !bBustedPlayerDriver) {
                if (rotorSpeed < 0.22f &&
                    ((self->m_nPhysicalFlags & (1ULL << 40)) == 0 ||
                     (handling->m_nHandlingFlags & 0x80000) != 0)) {
                    if (model == static_cast<s16>(-0x3CC) || model == static_cast<s16>(-0x3CB)) {
                        rotorSpeed += 0.003f;
                    } else {
                        rotorSpeed += 0.001f;
                    }
                }
            }
        }

        if ((self->m_nFlags268 & 0x400ULL) == 0 && rotorSpeed > 0.15f) {
            if ((self->m_nFlags268 & 0x80000ULL) != 0) {
                FlyingControl(self->m_vecPropDamage.x, self->m_vecPropDamage.y,
                             self->m_vecPropDamage.z, self->m_fPropSpeed, self, 2);
            } else if ((self->m_nWheelsOnGround < 4 && !bInWaterAndSlow) ||
                       self->m_fPropSpeed > 0.0f ||
                       __builtin_fabsf(self->m_vecFrictionMoveSpeed.x) > 0.02f ||
                       __builtin_fabsf(self->m_vecFrictionMoveSpeed.y) > 0.02f ||
                       __builtin_fabsf(self->m_vecFrictionMoveSpeed.z) > 0.02f) {
                FlyingControl(self->m_vecPropDamage.x, self->m_vecPropDamage.y,
                             self->m_vecPropDamage.z, self->m_fPropSpeed, self, 6);
            }
        }

        if (rotorSpeed > 0.015000001f) {
            RwFrame* rotorFrame = reinterpret_cast<RwFrame*>(self->m_aCarNodes[12]);
            if (rotorFrame != NULL) {
                CMatrixCleanupGuard guard;
                guard.ptr = reinterpret_cast<void*>(&rotorFrame->modelling);
                guard.flags &= ~1ULL;

                RwObject* atomic = NULL;
                RwFrameForAllObjects(rotorFrame, (void*)GetFirstObjectCallback, &atomic);
                f32 radius = 0.0f;
                if (atomic != NULL) {
                    RwSphere* sphere = FUN_0039fb60(atomic);
                    radius = sphere->radius;
                }

                if (radius > 0.1f) {
                    f32 damageScale = 1.0f;
                    if (model == static_cast<s16>(-0x3CC) || model == static_cast<s16>(-0x3CB)) {
                        damageScale = 0.9f;
                    } else if (model == static_cast<s16>(-0x3E3) || model == 0x107) {
                        damageScale = 0.8f;
                    } else if (model == 0x113) {
                        damageScale = 0.5f;
                    }

                    if (status == STATUS_PLAYER || status == STATUS_PLAYER_REMOTE) {
                        CVectorPad rotorPos = rotorFrame->modelling.pos;
                        self->DoBladeCollision(radius, damageScale, &rotorPos,
                                               &self->m_matrix, static_cast<s16>(-3));
                    }
                }

                if (status == STATUS_PLAYER || status == STATUS_PHYSICS) {
                    if (rotorSpeed > 0.0075000003f) {
                        f32 strength = rotorSpeed * 6.6666665f;
                        if (strength > 1.0f) {
                            strength = 1.0f;
                        }
                        CVectorPad pos = self->m_matrix.pos;
                        AddWindSource(&pos, 1);
                    }
                } else if (status == STATUS_SIMPLE) {
                    CVectorPad pos = self->m_matrix.pos;
                    AddWindSource(&pos, 1);
                }

                if (guard.flags & 1ULL) {
                    if (guard.ptr != NULL) {
                        DestroyRwMatrix(guard.ptr);
                    }
                }
            }
        }

        u8* pad = GetPad(0);
        bool fireWeapons = GetCarGunFired(pad) != 0;
        if (!fireWeapons) {
            pad = GetPad(0);
            fireWeapons = GetHandBrake(pad) != 0;
        }
        if (fireWeapons) {
            ProcessEmpirePlaneWeapons(self);
        }

        if (model != static_cast<s16>(-0x3CC) && model != static_cast<s16>(-0x3CB) &&
            rotorSpeed < 0.154f && rotorSpeed > 0.0044f) {
            bPlayRotorSound = true;
        }
    }

    if ((self->m_pDriver == NULL || bBustedPlayerDriver) &&
        (handling->m_nModelFlags & 0x2000000) != 0) {
        self->m_nFlags260 &= ~(1ULL << 44);
        f32 rotorDecay = ms_fTimeStep * 0.00055f;
        if (rotorDecay < rotorSpeed) {
            self->m_nStaticFrames = 0;
            rotorSpeed -= rotorDecay;
        } else {
            rotorSpeed = 0.0f;
        }
        if (model != static_cast<s16>(-0x3CC) && model != static_cast<s16>(-0x3CB) &&
            rotorSpeed < 0.154f && rotorSpeed > 0.0044f) {
            bPlayRotorSound = true;
        }
    }

    if (bPlayRotorSound) {
        RwFrame* rotorFrame = reinterpret_cast<RwFrame*>(self->m_aCarNodes[12]);
        if (rotorFrame != NULL) {
            CMatrix* cameraMatrix = reinterpret_cast<CMatrix*>(TheCamera);
            f32 dx = cameraMatrix->pos.x - self->m_matrix.pos.x;
            f32 dy = cameraMatrix->pos.y - self->m_matrix.pos.y;
            f32 dz = cameraMatrix->pos.z - self->m_matrix.pos.z;
            f32 distSq = dx * dx + dy * dy + dz * dz;
            if (distSq < 400.0f &&
                __builtin_fabsf(self->m_fPropellerRotation - self->m_aWheelRotation[1]) > 0.5235988f) {
                CMatrixCleanupGuard guard1;
                CMatrixCleanupGuard guard2;
                guard1.ptr = reinterpret_cast<void*>(&rotorFrame->modelling);
                guard1.flags &= ~1ULL;
                guard2.ptr = NULL;
                guard2.flags &= ~1ULL;

                CVectorPad rotorRight = rotorFrame->modelling.right;
                CVectorPad blade = Multiply3x3(self->m_matrix, rotorRight);
                f32 dist = CVectorSqrt(distSq);
                if (dist < 0.01f) {
                    dist = 0.01f;
                }
                f32 invDist = 1.0f / dist;
                dx *= invDist;
                dy *= invDist;
                dz *= invDist;
                f32 dot = dx * blade.x + dy * blade.y + dz * blade.z;
                if (__builtin_fabsf(dot) > 0.95f) {
                    DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, self->m_audioEntityId, 0x1F);
                    self->m_fPropellerRotation = self->m_aWheelRotation[1];
                }

                if (guard2.flags & 1ULL) {
                    if (guard2.ptr != NULL) {
                        DestroyRwMatrix(guard2.ptr);
                    }
                }
                if (guard1.flags & 1ULL) {
                    if (guard1.ptr != NULL) {
                        DestroyRwMatrix(guard1.ptr);
                    }
                }
            }
        }
    }

    if (model == 0xAD && status == STATUS_PLAYER) {
        CVectorPad rocketSources[2];
        rocketSources[0].x = -0.4f;
        rocketSources[0].y = 1.9f;
        rocketSources[0].z = -0.75f;
        rocketSources[1].x = 0.4f;
        rocketSources[1].y = 1.9f;
        rocketSources[1].z = -0.75f;

        u8* pad = GetPad(0);
        if (GetCarGunFired(pad) != 0 &&
            static_cast<u32>(self->m_nGunFiringTime + 0x5A) < static_cast<u32>(m_snTimeInMilliseconds)) {
            CWeapon weapon;
            CWeapon_Construct(&weapon, 0x1C, 5000);

            for (s32 i = 0; i < 2; i++) {
                CVectorPad pos = self->m_matrix * rocketSources[i] +
                                 self->m_vecFrictionMoveSpeed * ms_fTimeStep;
                CWeapon_FireInstantHit(&weapon, self, &pos, NULL, NULL, NULL);

                CVector dir;
                dir.x = 0.0f;
                dir.y = 0.1f;
                CWeapon_AddGunshell(0.1f, self, &pos, &dir);
                DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, self->m_audioEntityId, 0x37);
                self->m_nGunFiringTime = static_cast<u32>(m_snTimeInMilliseconds);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e7600);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 ProcessEmpirePlaneWeapons(CAutomobile* self) {
    CVectorPad pos;
    CVector shellDir;

    if (self->m_nModelIndex == 0x113) {
        if (self->m_nEntityStatus != 0) {
            return 0;
        }

        u8* pad = GetPad(0);
        if (CarGunJustDown(pad) != 0 &&
            static_cast<u32>(self->m_nGunFiringTime + 350) < static_cast<u32>(m_snTimeInMilliseconds)) {
            CWeapon weapon;
            CWeapon_Construct(&weapon, 0x20, 100);

            f32 alongUp = DotProduct(self->m_vecFrictionMoveSpeed, self->m_matrix.up);
            if (alongUp < 0.0f) {
                alongUp = 0.0f;
            }
            CVectorPad boost = self->m_matrix.up * (alongUp * ms_fTimeStep);

            pos = self->m_matrix * CVectorPad(2.75f, 2.5f, -0.5f) + boost;
            CWeapon_FireProjectile(0.0f, &weapon, self, &pos);

            pos = self->m_matrix * CVectorPad(-2.75f, 2.5f, -0.5f) + boost;
            CWeapon_FireProjectile(0.0f, &weapon, self, &pos);

            DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, self->m_audioEntityId, 0x37);
            goto fireDone;
        }

        pad = GetPad(0);
        if (GetHandBrake(pad) == 0) {
            return 0;
        }
        if (static_cast<u32>(self->m_nGunFiringTime + 60) >= static_cast<u32>(m_snTimeInMilliseconds)) {
            return 0;
        }

        CWeapon weapon;
        CWeapon_Construct(&weapon, 0x23, 5000);

        pos = self->m_matrix * *reinterpret_cast<CVectorPad*>(D_0051F700) +
              self->m_vecFrictionMoveSpeed * ms_fTimeStep;
        shellDir.x = 0.0f;
        shellDir.y = 0.1f;
        CWeapon_FireInstantHit(&weapon, self, &pos, NULL, NULL, NULL);
    } else {
        if (self->m_nModelIndex != 0x107) {
            return 0;
        }
        if (self->m_nEntityStatus != 0) {
            return 0;
        }

        u8* pad = GetPad(0);
        if (GetCarGunFired(pad) == 0) {
            return 0;
        }
        if (static_cast<u32>(self->m_nGunFiringTime + 40) >= static_cast<u32>(m_snTimeInMilliseconds)) {
            return 0;
        }

        CWeapon weapon;
        CWeapon_Construct(&weapon, 0x1C, 5000);

        pos = self->m_matrix * CVectorPad(-0.5f, 2.4f, -0.785f) +
              self->m_vecFrictionMoveSpeed * ms_fTimeStep;
        CWeapon_FireInstantHit(&weapon, self, &pos, NULL, NULL, NULL);
        shellDir.x = 0.0f;
        shellDir.y = 0.1f;
    }
    CWeapon_AddGunshell(0.025f, self, &pos, &shellDir);
    DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, self->m_audioEntityId, 0x37);

fireDone:
    self->m_nGunFiringTime = static_cast<u32>(m_snTimeInMilliseconds);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e8368);
#endif

#ifdef NON_MATCHING
extern "C" {
    extern f32 D_004881A0;
    s32 GetIsTimeInRange(u8 hourA, u8 hourB) __asm__("FUN_002287e8");
    void CVehicle_PreRenderNoOp(CAutomobile* self) __asm__("FUN_003ef900");
    void CVehicle_UpdateVisualDamage(CAutomobile* self, s32 type) __asm__("FUN_0038a118");
    void AddEmpireAircraftTrackEntry(f32 radius, f32 closeness,
                                     const CVectorPad* start, const CVectorPad* end,
                                     u32 handle, u8 flag0, u8 flag1) __asm__("FUN_002e9fb0");
    void ResetEmpireAircraft(void) __asm__("FUN_002e9c50");
    void UpdateEmpireAircraft(void) __asm__("FUN_002e9d00");
}

struct CEmpireMatrixAttached : public CMatrix {
    CMatrix* m_pMatrix;
    void* m_pEntry;
    u64 m_bOwnsMatrix : 1;
    u64 m_nFlagsRest : 63;

    inline void CopyFromMatrix(const CMatrix& rhs) {
        right.x = rhs.right.x; right.y = rhs.right.y; right.z = rhs.right.z;
        up.x = rhs.up.x;       up.y = rhs.up.y;       up.z = rhs.up.z;
        at.x = rhs.at.x;       at.y = rhs.at.y;       at.z = rhs.at.z;
        pos.x = rhs.pos.x;     pos.y = rhs.pos.y;     pos.z = rhs.pos.z;
    }

    inline CEmpireMatrixAttached() {
        m_pMatrix = NULL;
        m_bOwnsMatrix = 0;
    }

    inline ~CEmpireMatrixAttached() {
        if (m_bOwnsMatrix && m_pMatrix != NULL) {
            DestroyRwMatrix(m_pMatrix);
        }
    }

    inline void Attach(CMatrix* mat, bool owner = false) {
        if (m_pMatrix != NULL && m_bOwnsMatrix) {
            DestroyRwMatrix(m_pMatrix);
        }
        m_bOwnsMatrix = owner;
        m_pMatrix = mat;
        CopyFromMatrix(*m_pMatrix);
    }

    inline void UpdateRW() {
        if (m_pMatrix != NULL) {
            m_pMatrix->right.x = right.x; m_pMatrix->right.y = right.y; m_pMatrix->right.z = right.z;
            m_pMatrix->up.x = up.x;       m_pMatrix->up.y = up.y;       m_pMatrix->up.z = up.z;
            m_pMatrix->at.x = at.x;       m_pMatrix->at.y = at.y;       m_pMatrix->at.z = at.z;
            m_pMatrix->pos.x = pos.x;     m_pMatrix->pos.y = pos.y;     m_pMatrix->pos.z = pos.z;
        }
    }
};

static inline void RotateAircraftNode(CEmpireMatrixAttached& mat, void* node, bool xAxis, f32 angle) {
    if (node == NULL) {
        return;
    }
    mat.Attach(&reinterpret_cast<RwFrame*>(node)->modelling);
    CVectorPad savedPos = mat.GetPosition();
    if (xAxis) {
        mat.SetRotateX(angle);
    } else {
        mat.SetRotateZ(angle);
    }
    mat.Translate(savedPos);
    mat.UpdateRW();
}

// Logic-verified against SLUS_215.90
void CEmpireAircraft::PreRender() {
    CVehicle_PreRenderNoOp(this);
    CBaseModelInfo* modelInfo = CModelInfo::GetModelInfo(m_nModelIndex);
    CEmpireMatrixAttached mat;

    if (m_bTrackTarget != 0 && m_fTrackCloseness > 0.0f &&
        GetIsTimeInRange(0x13, 6) != 0) {
        CVectorPad lookOffset(0.0f, 3.5f, -0.3f);
        CVectorPad startPos = m_matrix * lookOffset;
        CVectorPad endPos;
        endPos.x = m_fTrackPosX;
        endPos.y = m_fTrackPosY;
        endPos.z = m_fTrackPosZ;
        endPos.pad = 0.0f;
        AddEmpireAircraftTrackEntry(20.0f, m_fTrackCloseness, &startPos, &endPos,
                                    reinterpret_cast<u32>(this) + 0x0Bu, 1, 1);
    }

    if ((m_nFlags268 & 0x10ULL) != 0) {
        tHandlingData* handling = reinterpret_cast<tHandlingData*>(m_pHandlingData);
        for (s32 i = 0; i < 4; i++) {
            f32 ratio = 1.0f - m_aWheelSuspSpringLen[i] / m_aWheelSuspLineLen[i];
            f32 susp = (m_aWheelSuspHeights[i] - ratio) / (1.0f - ratio);
            CVectorPad wheelPos;
            reinterpret_cast<CVehicleModelInfo*>(modelInfo)->GetWheelPosn(i, wheelPos, 1);
            f32 z = wheelPos.z + handling->m_fSuspensionUpperLimit;
            if (susp > 0.0f) {
                z -= susp * m_aWheelSuspSpringLen[i];
            }
            f32 oldPos = m_aWheelPosition[i];
            if (z <= oldPos) {
                if ((m_nPhysicalFlags & (1ULL << 57)) != 0 &&
                    (m_nUnk220 & 0x20000) != 0) {
                    m_aWheelPosition[i] = z;
                } else {
                    m_aWheelPosition[i] = oldPos + (z - oldPos) * 0.75f;
                }
            } else {
                m_aWheelPosition[i] = z;
            }
        }
    }

    if (m_nModelIndex != static_cast<s16>(-0x3CC) &&
        m_nModelIndex != static_cast<s16>(-0x3CB) &&
        m_aWheelSkidUnk[1] > 0.05f) {
        CVector playerPos;
        FindPlayerCoors(&playerPos);
        f32 dz = m_matrix.pos.z - playerPos.z;
        FindPlayerCoors(&playerPos);
        f32 dustRate = 16.0f - ms_fTimeStep * 4.0f;
        if (dustRate < 2.0f) {
            dustRate = 2.0f;
        }
        f32 dustRadius = ((dz - 1.0f) - 10.0f) * 0.3f + 10.0f;
        CVehicle::HeliDustGenerate(dustRadius, playerPos.z, this,
                                   static_cast<u32>(static_cast<s32>(dustRate)));
    }

    if (m_nModelIndex == static_cast<s16>(-0x3E3) || m_nModelIndex == 0x107 ||
        m_nModelIndex == static_cast<s16>(-0x3C4) || m_nModelIndex == 0x104 ||
        m_nModelIndex == 0x105) {
        m_fRotorAngle -= m_aWheelSkidUnk[1] * D_004881A0 * ms_fTimeStep;
    } else {
        m_fRotorAngle -= m_aWheelSkidUnk[1] * ms_fTimeStep;
    }
    if (m_fRotorAngle < -6.2831855f) {
        do {
            m_fRotorAngle += 6.2831855f;
        } while (m_fRotorAngle < -6.2831855f);
    }

    if (m_nModelIndex == static_cast<s16>(-0x3D2)) {
        m_fTailRotorAngle -= (m_aWheelSkidUnk[1] + m_aWheelSkidUnk[1]) * ms_fTimeStep;
    } else {
        m_fTailRotorAngle -= m_aWheelSkidUnk[1] * ms_fTimeStep * 2.3f;
    }
    if (m_fTailRotorAngle > 6.2831855f) {
        do {
            m_fTailRotorAngle -= 6.2831855f;
        } while (m_fTailRotorAngle > 6.2831855f);
    }

    RotateAircraftNode(mat, m_aCarNodes[12], false, m_fRotorAngle);
    RotateAircraftNode(mat, m_aCarNodes[13], false, m_fRotorAngle);
    RotateAircraftNode(mat, m_aCarNodes[14], true, m_fTailRotorAngle);
    RotateAircraftNode(mat, m_aCarNodes[15], true, m_fTailRotorAngle);
    RotateAircraftNode(mat, m_aCarNodes[16], false, m_fGunYaw * 0.34906587f);

    CVehicle_UpdateVisualDamage(this, 2);
    AddDamagedVehicleParticles();
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e8aa0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CEmpireAircraft::Render() {
    CVehicleModelInfo* modelInfo =
        reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
    m_nSetPieceExtendedRangeTime = static_cast<u32>(m_snTimeInMilliseconds + 3000);
    modelInfo->SetVehicleColour(m_aColIndices1, m_aColIndices2);

    f32 speed = m_aWheelSkidUnk[1];
    f32 fadeSpeed = speed > 0.0f ? speed : 0.0f;
    fadeSpeed *= 7.727273f;
    if (fadeSpeed > 1.5f) {
        fadeSpeed = 1.5f;
    }
    s32 alphaA = static_cast<s32>((1.5f - fadeSpeed) * 255.0f);

    f32 dimSpeed = speed * 6.818182f - 0.4f;
    if (dimSpeed < 0.0f) {
        dimSpeed = 0.0f;
    }
    s32 alphaB = static_cast<s32>(static_cast<f32>(D_004881A4) * dimSpeed);

    if (alphaA > 0xFF) {
        alphaA = 0xFF;
    }
    if (D_004881A4 < alphaB) {
        alphaB = D_004881A4;
    }

    RwObject* atomic = NULL;
    if (m_aCarNodes[12] != NULL) {
        RwFrameForAllObjects(m_aCarNodes[12], (void*)GetFirstObjectCallback, &atomic);
        if (atomic != NULL) {
            atomic->flags = (alphaA < 0x10) ? 0 : 4;
        }
        atomic = NULL;
        RwFrameForAllObjects(m_aCarNodes[12], (void*)GetFirstVisibleAtomicCallback, &atomic);
        if (atomic != NULL) {
            CVehicle_SetAtomicFlagCB(this, atomic, alphaA);
        }
    }

    atomic = NULL;
    if (m_aCarNodes[14] != NULL) {
        RwFrameForAllObjects(m_aCarNodes[14], (void*)GetFirstObjectCallback, &atomic);
        if (atomic != NULL) {
            atomic->flags = (alphaA < 0x10) ? 0 : 4;
        }
        atomic = NULL;
        RwFrameForAllObjects(m_aCarNodes[14], (void*)GetFirstVisibleAtomicCallback, &atomic);
        if (atomic != NULL) {
            CVehicle_SetAtomicFlagCB(this, atomic, alphaA);
        }
    }

    atomic = NULL;
    if (m_aCarNodes[13] != NULL) {
        RwFrameForAllObjects(m_aCarNodes[13], (void*)GetFirstVisibleAtomicCallback, &atomic);
        if (atomic != NULL) {
            CVehicle_SetAtomicFlagCB(this, atomic, alphaB);
        }
    }

    atomic = NULL;
    if (m_aCarNodes[15] != NULL) {
        RwFrameForAllObjects(m_aCarNodes[15], (void*)GetFirstVisibleAtomicCallback, &atomic);
        if (atomic != NULL) {
            CVehicle_SetAtomicFlagCB(this, atomic, alphaB);
        }
    }

    CEntity::Render();
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e9970);
#endif

#ifdef NON_MATCHING
void FixEmpireAircraft(CEmpireAircraft* aircraft) __asm__("FUN_002e9bd0");
void FixEmpireAircraft(CEmpireAircraft* aircraft) {
    aircraft->m_damageManager.ResetDamageStatus();
    aircraft->m_bIsDamaged = 0;
}
#else
extern "C" void FUN_002e9bd0(u8* self) {
    FUN_003f46a8(self + 0x3B0);
    *(u64*)(self + 0x260) &= ~0x0200000000000000ULL;
}
#endif

INCLUDE_ASM("asm/nonmatchings/empire2", func_002E9C20);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void ResetEmpireAircraft(void) {
    for (s32 i = 3; i >= 0; i--) {
        D_00742AA0[i] = NULL;
    }
    for (s32 i = 0; i < 4; i++) {
        EmpireAircraftTrackEntry& entry = D_0051F580[i];
        entry.m_vecStart.x = 0.0f;
        entry.m_vecStart.y = 0.0f;
        entry.m_vecStart.z = 0.0f;
        entry.m_vecEnd.x = 0.0f;
        entry.m_vecEnd.y = 0.0f;
        entry.m_vecEnd.z = 0.0f;
        entry.m_fRadius = 0.0f;
        entry.m_fCloseness = 0.0f;
    }
    D_004CD55C = 0;
    D_00488190 = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e9c50);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void UpdateEmpireAircraft(void) {
    D_004CD55C = 0;
    CPed* player = reinterpret_cast<CPed*>(FindPlayerPed());
    s32 maxActive = CWanted_NumOfHelisRequired(player->GetWanted());

    s32 activeCount = 0;
    for (s32 i = 0; i < 4; i++) {
        if (D_00742AA0[i] != NULL) {
            activeCount++;
        }
    }

    if (CCullZones_PlayerNoRain() != 0 || CGame_currArea != 0) {
        maxActive = 0;
    }
    if (D_00488190 == 0) {
        maxActive = 0;
    }

    for (s32 delay = 3; delay >= 0; delay--) {
    }

    if (CStreaming_HasModelLoaded(0x105) != 0 && D_004CD560 < m_snTimeInMilliseconds) {
        D_004CD560 = m_snTimeInMilliseconds + 15000;
        if (activeCount < maxActive) {
            player = reinterpret_cast<CPed*>(FindPlayerPed());
            CEmpireAircraft* aircraft = CreateEmpireAircraft(player, 0);
            if (D_00742AA0[0] == NULL) {
                if (aircraft != NULL) {
                    D_00742AA0[0] = aircraft;
                    aircraft->RegisterReference(
                        reinterpret_cast<CEntity**>(&D_00742AA0[0]));
                }
            } else if (D_00742AA0[1] == NULL) {
                if (aircraft != NULL) {
                    D_00742AA0[1] = aircraft;
                    aircraft->RegisterReference(
                        reinterpret_cast<CEntity**>(&D_00742AA0[1]));
                }
            }
        }
    }

    for (s32 i = 0; i < 4; i++) {
        CEmpireAircraft* aircraft = static_cast<CEmpireAircraft*>(D_00742AA0[i]);
        if (aircraft == NULL) {
            continue;
        }

        if ((aircraft->m_nFlags & 0x200000ULL) != 0 ||
            (aircraft->m_nFlags268 & 0x400ULL) != 0) {
            aircraft->AutoPilot.m_nCarMission = 0x1E;
            D_00742AA0[i] = NULL;
            continue;
        }

        if (aircraft->AutoPilot.m_nCarMission == 0x1E) {
            CVector camPos;
            FindPlayerCoors(&camPos);
            aircraft = static_cast<CEmpireAircraft*>(D_00742AA0[i]);
            f32 dx = camPos.x - aircraft->m_matrix.pos.x;
            f32 dy = camPos.y - aircraft->m_matrix.pos.y;
            f32 dz = camPos.z - aircraft->m_matrix.pos.z;
            f32 dist = CVectorSqrt(dx * dx + dy * dy + dz * dz);
            if (dist < 0.0f) {
                dist = -dist;
            }
            if (dist > 170.0f) {
                CWorld_Remove(aircraft, 1);
                aircraft = static_cast<CEmpireAircraft*>(D_00742AA0[i]);
                if (aircraft != NULL) {
                    aircraft->DestroyEntity(3);
                }
                D_00742AA0[i] = NULL;
            }
        }
    }

    s32 remaining = maxActive;
    for (s32 i = 0; i < 4; i++) {
        CEmpireAircraft* aircraft = static_cast<CEmpireAircraft*>(D_00742AA0[i]);
        if (aircraft == NULL) {
            continue;
        }
        if (aircraft->AutoPilot.m_nCarMission == 0x1E) {
            continue;
        }

        if (remaining <= 0) {
            aircraft->AutoPilot.m_nCarMission = 0x1E;
            aircraft->m_fUnk840 = 100.0f;
            aircraft->m_fUnk848 = 100.0f;
        } else {
            remaining--;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e9d00);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register allocation/scheduling diff only)
void AddEmpireAircraftTrackEntry(f32 radius, f32 closeness, const CVectorPad* start,
                                 const CVectorPad* end, u32 handle, u8 flag0, u8 flag1) {
    s32 idx = D_004CD55C;
    EmpireAircraftTrackEntry& entry = D_0051F580[idx];
    entry.m_vecStart = *start;
    entry.m_vecEnd = *end;

    idx = D_004CD55C;
    D_004CD55C = idx + 1;
    entry = D_0051F580[idx];
    entry.m_fRadius = radius;
    entry.m_fCloseness = closeness;
    entry.m_nHandle = handle;
    entry.m_bFlag2C = flag0;
    entry.m_bFlag2D = flag1;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e9fb0);
#endif

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EA048);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ea050);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CEmpireAircraft* CreateEmpireAircraft(CPed* player, s32 arg) {
    s32 modelIndex;
    CEmpireAircraft* aircraft;
    if (arg != 0) {
        aircraft = reinterpret_cast<CEmpireAircraft*>(CVehicle_NewFromPool(0x8C0));
        modelIndex = 0x104;
    } else {
        aircraft = reinterpret_cast<CEmpireAircraft*>(CVehicle_NewFromPool(0x8C0));
        modelIndex = 0x105;
    }
    aircraft->Construct(modelIndex, 1);

    CVectorPad pos = player->m_matrix.pos;
    u8 rnd = static_cast<u8>(GetRandomNumber());
    f32 angle = static_cast<f32>(rnd) * 0.02453125f;
    pos.x += GameCos(angle) * 250.0f;
    pos.y += GameSin(angle) * 250.0f;

    if (pos.x < -2400.0f || pos.x > 1600.0f || pos.y < -2000.0f || pos.y > 2000.0f) {
        angle += 3.1415927f;
        pos = player->m_matrix.pos;
        pos.x += GameCos(angle) * 250.0f;
        pos.y += GameSin(angle) * 250.0f;
    }

    f32 groundZ = CWorld_FindGroundZForCoord(pos.x, pos.y) + 20.0f;
    pos.z += 50.0f;
    if (pos.z < groundZ) {
        pos.z = groundZ;
    }

    aircraft->m_matrix.at.z = 1.0f;
    aircraft->m_nEntityStatus = STATUS_PHYSICS;
    aircraft->m_nFlags260 |= 0x80000000000ULL;
    aircraft->m_matrix.pos.x = pos.x;
    aircraft->m_matrix.pos.y = pos.y;
    aircraft->m_matrix.pos.z = pos.z;

    aircraft->m_matrix.right.x = 1.0f;
    aircraft->m_matrix.right.y = 0.0f;
    aircraft->m_matrix.right.z = 0.0f;
    aircraft->m_matrix.up.x = 0.0f;
    aircraft->m_matrix.up.y = 1.0f;
    aircraft->m_matrix.up.z = 0.0f;
    aircraft->m_matrix.at.x = 0.0f;
    aircraft->m_matrix.at.y = 0.0f;
    aircraft->m_matrix.at.z = 1.0f;

    if (D_00742AA0[0] != NULL) {
        for (s32 i = 1; i < 4 && D_00742AA0[i] != NULL; i++) {
        }
    }

    if (arg != 0) {
        aircraft->AutoPilot.m_nCarMission = 0x1F;
        CPed* playerPed = reinterpret_cast<CPed*>(FindPlayerPed());
        SetAutoPilotTargetEntity(&aircraft->AutoPilot, aircraft, playerPed);
        aircraft->AutoPilot.m_nCruiseSpeed = 0x23;
    } else {
        aircraft->AutoPilot.m_nCarMission = 0x1B;
        aircraft->AutoPilot.m_nCruiseSpeed = 0x46;
    }

    aircraft->m_fUnk840 = 20.0f;
    aircraft->m_fUnk848 = 12.0f;
    SetAutoPilotTargetEntity(&aircraft->AutoPilot, aircraft, player);

    if (arg != 0) {
        aircraft->m_fUnk840 += 10.0f;
        aircraft->m_fUnk848 += 15.0f;
    }

    aircraft->m_aWheelSkidUnk[1] = 0.165f;
    CWorld_Add(aircraft);
    SetUpDriver(aircraft);

    CPed* driver = aircraft->m_pDriver;
    if (driver != NULL) {
        driver->bCanBeShotInVehicle = false;
    }

    return aircraft;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ea060);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CheckEmpireAircraftSniperShot(const CVectorPad* start, const CVectorPad* end) {
    s32 result = 0;
    f32 dx = end->x - start->x;
    f32 dy = end->y - start->y;
    f32 dz = end->z - start->z;
    f32 halfDist = CVectorSqrt(dx * dx + dy * dy + dz * dz) * 0.5f;

    if (dz < halfDist) {
        for (s32 i = 3; i >= 0; i--) {
            CEmpireAircraft* aircraft = D_00742AA0[i];
            if (aircraft == NULL) {
                continue;
            }
            if ((aircraft->m_nPhysicalFlags & 0x2000000000000ULL) != 0) {
                continue;
            }

            const CMatrix& matrix = aircraft->m_matrix;
            CVector point;
            point.x = matrix.right.x * -0.43f + matrix.up.x * 1.49f +
                      matrix.at.x * 1.5f + matrix.pos.x;
            point.y = matrix.right.y * -0.43f + matrix.up.y * 1.49f +
                      matrix.at.y * 1.5f + matrix.pos.y;
            point.z = matrix.right.z * -0.43f + matrix.up.z * 1.49f +
                      matrix.at.z * 1.5f + matrix.pos.z;

            f32 dist = Collision_DistToLine(start, end, &point);
            if (dist < 0.8f) {
                result = 1;
                u32 seed = GetRandomNumber();
                s64 rnd = Mul64(seed, 2);
                f32 sign = (((rnd << 1) >> 32) == 0) ? 1.0f : 0.0f;
                aircraft->m_fPlaneSteer = sign * 0.1f - 0.05f;
                aircraft->m_nActiveSlots = 0;
                typedef void (*BlowUpCarFn)(CEmpireAircraft*, CEntity*, s32);
                void** vtbl = reinterpret_cast<void**>(aircraft->m_vtable);
                ((BlowUpCarFn)vtbl[0x2A])(aircraft,
                    reinterpret_cast<CEntity*>(FindPlayerPed()), 0);
            }
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ea400);
#endif

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EA6A0);

#ifdef NON_MATCHING
void UpdateAllEmpireAircraft(void) __asm__("FUN_002ea6a8");
void UpdateAllEmpireAircraft(void) {
    for (s32 i = 0; i < 4; i++) {
        if (D_00742AA0[i] != NULL) {
            FUN_002ea050(D_00742AA0[i]);
        }
    }
}
#else
extern "C" void FUN_002ea6a8(void) {
    for (s32 i = 0; i < 4; i++) {
        if (D_00742AA0[i] != NULL) {
            FUN_002ea050(D_00742AA0[i]);
        }
    }
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 ProcessEmpireAircraftDropoff(CEmpireAircraft* self) {
    CVehicle* target = self->AutoPilot.m_pTargetCar;
    if (target == NULL) {
        return 0;
    }
    f32 targetZ = target->m_matrix.pos.z;

    if (self->m_nActiveSlots == 0) {
        return 0;
    }
    if (self->m_bIsInWater) {
        return 0;
    }
    if (CStreaming_HasModelLoaded(9) == 0) {
        return 0;
    }
    if ((GetRandomNumber() & 0x7F) != 0) {
        return 0;
    }

    f32 dx = self->m_matrix.pos.x - target->m_matrix.pos.x;
    f32 dy = self->m_matrix.pos.y - target->m_matrix.pos.y;
    f32 dz = self->m_matrix.pos.z - target->m_matrix.pos.z;
    if (CVectorSqrt(dx * dx + dy * dy + dz * dz) > 50.0f) {
        return 0;
    }

    const CVectorPad& speed = self->m_vecFrictionMoveSpeed;
    if (CVectorSqrt(speed.x * speed.x + speed.y * speed.y + speed.z * speed.z) > 0.1f) {
        return 0;
    }

    struct LocalGuard {
        void* ptr;
        u32 pad;
        u64 flags;
    };
    LocalGuard guard;
    guard.ptr = NULL;
    guard.flags &= ~1ULL;

    CMatrix localMatrix = self->m_matrix;

    CVector corner;
    GetEmpireAircraftSlotOffset(&corner, self, self->m_nActiveSlots - 1);

    CVectorPad world = localMatrix * corner;
    world.pad = 0.0f;

    f32 ground = CWorld_FindGroundZFor3DCoord(world.x, world.y, world.z, 0);
    f32 heightDiff = targetZ - ground;
    if (heightDiff < 0.0f) {
        heightDiff = -heightDiff;
    }

    if (heightDiff < 2.5f) {
        f32 levelZ = 0.0f;
        s32 hasLevel = GetWaterLevelNoWaves(world.x, world.y, world.z, &levelZ);
        if (hasLevel == 0 || levelZ < ground) {
            u8* slotKey = reinterpret_cast<u8*>(self) + (self->m_nActiveSlots - 1);
            if (CRopes_RegisterRope(static_cast<s32>(reinterpret_cast<u32>(slotKey)), 1,
                             &world, 0, 0) != 0) {
                CVector spawnPos;
                spawnPos.x = world.x;
                spawnPos.y = world.y;
                spawnPos.z = world.z;
                CPed* spawned = reinterpret_cast<CPed*>(
                    CPopulation_AddPed(6, 3, &spawnPos, 0, 1));
                spawned->m_nUnk930 = static_cast<s32>(reinterpret_cast<u32>(self));
                spawned->m_bFlag9 = 1;
                if (self != NULL) {
                    CEntity_RegisterReference(self, &spawned->m_nUnk930);
                }
                spawned->m_nUnk934 = static_cast<s32>(reinterpret_cast<u32>(
                    reinterpret_cast<u8*>(self) + (self->m_nActiveSlots - 1)));
                u8 newCount = self->m_nActiveSlots - 1;
                self->m_nActiveSlots = newCount;
                self->m_aSlotTimers[newCount] = 0xFF;

                if (gAnimManager == NULL) {
                    CAnimManager_Alloc();
                }
                CAnimManager_BlendAnimation(4.0f, gAnimManager, spawned->m_pRwObject, 0, 0xA7);

                if (guard.flags & 1ULL) {
                    if (guard.ptr != NULL) {
                        DestroyRwMatrix(guard.ptr);
                    }
                }
                return 1;
            }
        }
    }

    if (guard.flags & 1ULL) {
        if (guard.ptr != NULL) {
            DestroyRwMatrix(guard.ptr);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ea700);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (branch layout/scheduling diff only)
CVector* GetEmpireAircraftSlotOffset(CVector* out, CEmpireAircraft* self, s32 corner) {
    (void)self;
    switch (corner) {
        case 0:
            out->x = -1.2f;
            out->y = -1.0f;
            out->z = -0.5f;
            break;
        case 1:
            out->x = 1.2f;
            out->y = -1.0f;
            out->z = -0.5f;
            break;
        case 2:
            out->x = -1.2f;
            out->y = 1.0f;
            out->z = -0.5f;
            break;
        case 3:
            out->x = 1.2f;
            out->y = 1.0f;
            out->z = -0.5f;
            break;
        default:
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 0.0f;
            break;
    }
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eaaf8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CEmpireAircraft::BlowUpCar(CEntity* culprit) {
    if ((m_nFlags260 & 0x4000000000000000ULL) == 0) {
        return;
    }

    if (m_nEntityStatus != 0 &&
        AutoPilot.m_nCarMission != 0x1C &&
        m_nModelIndex != static_cast<s16>(0xFFFFFC34) &&
        m_nModelIndex != static_cast<s16>(0xFFFFFC35)) {
        AutoPilot.m_nCarMission = 0x1C;
        m_fHealth = 0.0f;
        return;
    }

    if (culprit == reinterpret_cast<CEntity*>(FindPlayerPed()) ||
        culprit == reinterpret_cast<CEntity*>(FindPlayerVehicle())) {
        CPlayerInfo* player =
            reinterpret_cast<CPlayerInfo*>(gPlayers) + static_cast<u32>(PlayerInFocus);
        player->m_nHavocLevel += 20;
        player->m_fMediaAttention += 10.0f;
        PropertyDamage += 4000 + (GetRandomNumber() & 0xFFFF) % 6000;
    }

    if (m_nEntityStatus == 0) {
        m_bFlag9 = 0;
        m_bUsesCollision = 0;
        m_vecMoveSpeed.x = 0.0f;
        m_vecMoveSpeed.y = 0.0f;
        m_vecMoveSpeed.z = 0.0f;
        m_vecFrictionMoveSpeed.x = 0.0f;
        m_vecFrictionMoveSpeed.y = 0.0f;
        m_vecFrictionMoveSpeed.z = 0.0f;
    }

    m_nEntityStatus = STATUS_WRECKED;
    m_bFlag21 = 1;
    m_nTimeOfDeath = static_cast<u32>(m_snTimeInMilliseconds);
    m_damageManager.FuckCarCompletely();

    if (static_cast<u16>(m_nModelIndex + 0x3CC) >= 2) {
        CAutomobile_SetBumperDamage(this, 0xC, 5, 0);
        CAutomobile_SetBumperDamage(this, 0xD, 6, 0);
        CAutomobile_SetDoorDamage(this, 0x12, 0, 0);
        CAutomobile_SetDoorDamage(this, 0x13, 1, 0);
        CAutomobile_SetDoorDamage(this, 10, 2, 0);
        CAutomobile_SetDoorDamage(this, 8, 3, 0);
        CAutomobile_SetDoorDamage(this, 0xB, 4, 0);
        CAutomobile_SetDoorDamage(this, 9, 5, 0);
        FUN_00138280(this, 5, 1);
        RwObject* frame = NULL;
        RwFrameForAllObjects(m_aCarNodes[5], (void*)GetFirstVisibleAtomicCallback, &frame);
        if (frame != NULL) {
            frame->flags = 0;
        }
    }

    m_fHealth = 0.0f;
    m_nBombTimer = 0;
    m_nAutomobileFlags &= 0xFFFFF8FFFFFFFFFFULL;
    CamShake(TheCamera, 0.4f, m_matrix.pos.x, m_matrix.pos.y, m_matrix.pos.z);
    FUN_003e9568(this, culprit, m_matrix.pos);
    m_nFlags268 &= ~0x200000ULL;
    m_nFlags2C0 &= ~0x30000ULL;
    m_nFlags260 &= ~0x500000000000ULL;
    FUN_0014e228(this, 0);

    u64 flags = m_nFlags260;
    if (flags & 0x20000000000ULL) {
        m_nFlags260 = flags & ~0x20000000000ULL;
        CCarCtrl_NumAmbulancesOnDuty--;
        flags = m_nFlags260;
    }
    if (flags & 0x40000000000ULL) {
        m_nFlags260 = flags & ~0x40000000000ULL;
        CCarCtrl_NumFiretrucksOnDuty--;
    }

    CVehicle_ChangeLawEnforcerState(this, 0);
    CFireManager_StartFireOnEntity(0.8f, gFireManager, this, culprit, 1, 1);
    RegisterCarBlownUpByPlayer(this);

    if (static_cast<u16>(m_nModelIndex + 0x3CC) < 2) {
        CExplosion_AddExplosion(this, culprit, 0xC, &m_matrix.pos, 0, 1, 1, 0);
    } else {
        CExplosion_AddExplosion(this, culprit, 6, &m_matrix.pos, 0, 1, 1, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eabb8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void OpenVehicleDoorsByLevel(CVehicle* self) {
    CVehicleModelInfo* modelInfo = reinterpret_cast<CVehicleModelInfo*>(
        CModelInfo::GetModelInfo(self->m_nModelIndex));
    CAutomobile* vehicle = static_cast<CAutomobile*>(self);

    if (vehicle->IsDoorMissingV(2) == 0) {
        vehicle->OpenDoor(10, 2, 0.0f);
    }

    if (modelInfo->m_level >= 2) {
        if (vehicle->IsDoorMissingV(3) == 0) {
            vehicle->OpenDoor(8, 3, 0.0f);
        }

        if (modelInfo->m_level >= 3) {
            if (vehicle->IsDoorMissingV(4) == 0) {
                vehicle->OpenDoor(11, 4, 0.0f);
            }
            if (vehicle->IsDoorMissingV(5) == 0) {
                vehicle->OpenDoor(9, 5, 0.0f);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eb058);
#endif

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EB1B0);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CheckProjectileHitEmpireAircraft(const CVectorPad* pos, const CVectorPad* vel) {
    struct LocalGuard {
        void* ptr;
        u32 pad;
        u64 flags;
    };
    LocalGuard guard;
    guard.ptr = NULL;
    guard.flags &= ~1ULL;

    s32 result = 0;
    for (s32 i = 0; i < 4; i++) {
        CEmpireAircraft* aircraft = D_00742AA0[i];
        if (aircraft == NULL) {
            continue;
        }
        if ((aircraft->m_nFlags & (1ULL << 18)) != 0) {
            continue;
        }

        f32 dx = pos->x - aircraft->m_matrix.pos.x;
        f32 dy = pos->y - aircraft->m_matrix.pos.y;
        f32 dz = pos->z - aircraft->m_matrix.pos.z;
        if (dx * dx + dy * dy + dz * dz >= 64.0f) {
            continue;
        }

        CBaseModelInfo* modelInfo =
            CModelInfo::ms_modelInfoPtrs[aircraft->m_nModelIndex];
        CColModel* colModel = modelInfo->GetColModel();

        CMatrix invMatrix;
        const CMatrix& objectMatrix = aircraft->m_matrix;
        invMatrix.right.x = objectMatrix.right.x;
        invMatrix.right.y = objectMatrix.up.x;
        invMatrix.right.z = objectMatrix.at.x;
        invMatrix.up.x = objectMatrix.right.y;
        invMatrix.up.y = objectMatrix.up.y;
        invMatrix.up.z = objectMatrix.at.y;
        invMatrix.at.x = objectMatrix.right.z;
        invMatrix.at.y = objectMatrix.up.z;
        invMatrix.at.z = objectMatrix.at.z;

        const CVectorPad& objectPos = objectMatrix.pos;
        invMatrix.pos.x = -(objectMatrix.right.x * objectPos.x +
                            objectMatrix.right.y * objectPos.y +
                            objectMatrix.right.z * objectPos.z);
        invMatrix.pos.y = -(objectMatrix.up.x * objectPos.x +
                            objectMatrix.up.y * objectPos.y +
                            objectMatrix.up.z * objectPos.z);
        invMatrix.pos.z = -(objectMatrix.at.x * objectPos.x +
                            objectMatrix.at.y * objectPos.y +
                            objectMatrix.at.z * objectPos.z);
        invMatrix.pos.pad = 1.0f;

        CVectorPad localPos = invMatrix * *pos;
        CVectorPad target(pos->x + vel->x, pos->y + vel->y, pos->z + vel->z);
        CVectorPad localTarget = invMatrix * target;

        bool hit = false;
        s32 numSpheres = colModel->m_nNumSpheres;
        for (s32 j = 0; j < numSpheres; j++) {
            const CColSphere& sphere = colModel->m_pSpheres[j];
            f32 radiusSq = sphere.m_fRadius * sphere.m_fRadius;

            f32 d0x = sphere.m_vecCenter.x - localPos.x;
            f32 d0y = sphere.m_vecCenter.y - localPos.y;
            f32 d0z = sphere.m_vecCenter.z - localPos.z;
            if (d0x * d0x + d0y * d0y + d0z * d0z < radiusSq) {
                hit = true;
                break;
            }

            f32 d1x = sphere.m_vecCenter.x - localTarget.x;
            f32 d1y = sphere.m_vecCenter.y - localTarget.y;
            f32 d1z = sphere.m_vecCenter.z - localTarget.z;
            if (d1x * d1x + d1y * d1y + d1z * d1z < radiusSq) {
                hit = true;
                break;
            }
        }

        if (hit) {
            result = 1;
            aircraft->m_nActiveSlots = 0;
            u32 seed = GetRandomNumber();
            s64 rnd = Mul64(seed, 2);
            f32 sign = (((rnd << 1) >> 32) == 0) ? 1.0f : 0.0f;
            aircraft->m_fPlaneSteer = sign * 0.1f - 0.05f;
            aircraft->m_nFlags820 = (aircraft->m_nFlags820 & ~0xFFu) | 3u;
            aircraft->m_nUnk8AC = m_snTimeInMilliseconds + 10000;
        }
    }

    if (guard.flags & 1ULL) {
        if (guard.ptr != NULL) {
            DestroyRwMatrix(guard.ptr);
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eb1b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CheckBulletHitEmpireAircraft(const CVectorPad* p1, const CVectorPad* p2,
                                 CVectorPad* out, s32 delta) {
    s32 result = 0;

    for (s32 i = 3; i >= 0; i--) {
        CEmpireAircraft* aircraft = D_00742AA0[i];
        if (aircraft == NULL) {
            continue;
        }
        if ((aircraft->m_nFlags & 0x4000000ULL) != 0) {
            continue;
        }

        CVector objPos;
        objPos.x = aircraft->m_matrix.pos.x;
        objPos.y = aircraft->m_matrix.pos.y;
        objPos.z = aircraft->m_matrix.pos.z;
        f32 distToLine = Collision_DistToLine(p1, p2, &objPos);
        if (distToLine < 5.0f) {
            CEmpireAircraft* target = D_00742AA0[i];
            f32 objDx = target->m_matrix.pos.x - p1->x;
            f32 objDy = target->m_matrix.pos.y - p1->y;
            f32 objDz = target->m_matrix.pos.z - p1->z;
            f32 lineDx = p2->x - p1->x;
            f32 lineDy = p2->y - p1->y;
            f32 lineDz = p2->z - p1->z;

            f32 travel = CVectorSqrt(objDx * objDx + objDy * objDy + objDz * objDz) - 5.0f;
            if (travel < 1.0f) {
                travel = 1.0f;
            }
            f32 scale = travel / CVectorSqrt(lineDx * lineDx + lineDy * lineDy + lineDz * lineDz);

            out->pad = 0.0f;
            out->x = p1->x + lineDx * scale;
            out->y = p1->y + lineDy * scale;
            out->z = p1->z + lineDz * scale;

            u32 progress = static_cast<u32>(target->m_nTrackProgress) +
                           static_cast<u32>(delta);
            target->m_nTrackProgress = static_cast<s32>(progress);

            bool trigger = false;
            if (((target->m_nFlags820 >> 16) & 0xFFu) == 2) {
                result = 1;
                trigger = progress > 400;
            } else {
                result = 1;
                trigger = progress > 500;
            }

            if (trigger) {
                target->m_nActiveSlots = 0;
                u32 seed = GetRandomNumber();
                s64 rnd = Mul64(seed, 2);
                f32 sign = (((rnd << 1) >> 32) == 0) ? 1.0f : 0.0f;
                target->m_fPlaneSteer = sign * 0.1f - 0.05f;
                typedef void (*BlowUpCarFn)(CEmpireAircraft*, CEntity*, s32);
                void** vtable = reinterpret_cast<void**>(target->m_vtable);
                ((BlowUpCarFn)vtable[0x2A])(
                    target, reinterpret_cast<CEntity*>(FindPlayerPed()), 0);
                result = 1;
            }
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eb720);
#endif

#ifdef NON_MATCHING
bool IsEmpireAircraftBonnetMissing(CAutomobile* vehicle) __asm__("FUN_002eb9b0");
bool IsEmpireAircraftBonnetMissing(CAutomobile* vehicle) {
    return (u8)CDamageManager_GetDoorStatus(&vehicle->m_damageManager) == DOOR_STATUS_MISSING;
}
#else
extern "C" bool FUN_002eb9b0(u8* self) {
    return (u8)CDamageManager_GetDoorStatus(self + 0x3B0) == 3;
}
#endif

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EB9D8);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (delay-loop alignment/nops diff only)
void InitEmpireAircraftGunOffset(s64 enable, s64 magic) {
    if (magic == 0xFFFF && enable != 0) {
        s32 i = 3;
        do {
        } while (--i != -1);
        CVectorPad* gunOffset = reinterpret_cast<CVectorPad*>(D_0051F700);
        gunOffset->x = 0.0f;
        gunOffset->y = 4.8f;
        gunOffset->z = -1.3f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eba08);
#endif

extern "C" void FUN_002eba70(void) {
    InitEmpireAircraftGunOffset(1, 0xFFFF);
}

#ifdef NON_MATCHING
extern "C" {
    void* AllocMemory(s32 size) __asm__("FUN_002bd148");
    void* OperatorNewArray(s32 size) __asm__("FUN_002bd178");
    void* FUN_002f37d0(void* mem, s32 flag);
    void FUN_002f3940(void* node, s32 v);
    void FUN_002f3970(void* node, s32 v);
    void FUN_002f39a0(void* node, s32 v);
    void FUN_002f3ce8(void* node, void* tex, s32 flag);
    void* FUN_002abcf0(void* obj);
    void FUN_002abef0(void* obj, void* tex);
    void* FUN_0017a080(void* buf);
    void FUN_0017a488(void* obj, s32 flag);
    void* Starter_Init(void* buf, void* ctx) __asm__("FUN_00102d38");
    void Starter_Clear(void* obj) __asm__("FUN_00102d70");
    void Starter_AddProgram(void* obj, void* fn) __asm__("FUN_00102d80");
    void Starter_BuildPacket(void* obj) __asm__("FUN_00102de0");
    s32 FUN_001cfae0(void* out, s32 slotInfo, u32 mask, s32 flag);
    s32 BuildMeshDrawPackets(void* desc, s32 count, s32 mask, void* layout) __asm__("FUN_0019bd10");
    void FUN_002ec538(u8* self, u32 value);
    void FUN_002ec540(u8* self, u8 value);
    extern u8 D_002AC800[];
    extern u8 D_002AD6C0[];
    extern u8 D_002AD6E0[];
    extern u8 D_002D0D68[];
    extern u8 D_002D0DB8[];
    extern u8 D_002D0E08[];
    extern u8 func_00370C70[];
}

struct EmpireRenderTexture {
    u8 m_pad00[0x134];
    s32 m_nSlotInfo; // 0x134
};

struct EmpireMapRender {
    s32 m_nMode;                    // 0x00
    void* m_aPosition[2];           // 0x04..0x0B
    void* m_aTexCoord[2];           // 0x0C..0x13
    void* m_aAltCoord[2];           // 0x14..0x1B
    s32 m_nVertexIndexCount;        // 0x1C
    u32 m_aVertexIndices[2];        // 0x20..0x27
    s32 m_aDrawId[2];               // 0x28..0x2F
    EmpireRenderTexture* m_pTexture; // 0x30
    void* m_pStarter;            // 0x34
    void* m_pRegisterNode;       // 0x38
    void* m_pRegisterObj;        // 0x3C
    CVector4 m_aBounds[2];       // 0x40..0x5F
    s32 m_nCountA;               // 0x60
    s32 m_nCountB;               // 0x64
    s32 m_nCapacity;             // 0x68
    s32* m_pListA;               // 0x6C
    s32* m_pListB;               // 0x70
    s32 m_nLayer;                // 0x74
    s32 m_nRows;                 // 0x78
    s32 m_nCols;                 // 0x7C
    u32 m_nColor;                // 0x80
    u8 m_nAlpha;                 // 0x84
};

struct MeshDrawDesc {
    void* m_pPosition;  // 0x00
    void* m_pAltCoord;  // 0x04
    s32 m_nUnk08;       // 0x08
    void* m_pTexCoord;  // 0x0C
    s32 m_nUnk10;       // 0x10
    s32 m_nUnk14;       // 0x14
};

// Logic-verified against SLUS_215.90
EmpireMapRender* InitializeEmpireMapRender(EmpireMapRender* self, s32 rows, s32 cols,
                                           s32 capacity, s32 mode) {
    self->m_nRows = rows;
    self->m_nCols = cols;
    self->m_nMode = mode;

    if (mode == 0) {
        self->m_pRegisterNode = NULL;
        self->m_pRegisterObj = NULL;
    } else {
        self->m_pRegisterNode = FUN_002f37d0(AllocMemory(0x40), 0);
        self->m_pRegisterObj = FUN_002abcf0(AllocMemory(0x34));
        FUN_002f3970(self->m_pRegisterNode, 0);
        FUN_002f3940(self->m_pRegisterNode, 4);
        FUN_002f39a0(self->m_pRegisterNode, 0x10);
    }

    self->m_pTexture = reinterpret_cast<EmpireRenderTexture*>(
        FUN_0017a080(AllocMemory(0x140)));
    if (mode == 0) {
        FUN_0017a488(self->m_pTexture, 0);
    } else {
        FUN_002f3ce8(self->m_pRegisterNode, self->m_pTexture, 1);
        FUN_002abef0(self->m_pRegisterObj, self->m_pTexture);
        FUN_0017a488(self->m_pTexture, 1);
    }

    self->m_pStarter = Starter_Init(AllocMemory(0x60), self->m_pTexture);
    Starter_Clear(self->m_pStarter);
    if (mode != 0) {
        Starter_AddProgram(self->m_pStarter, D_002D0D68);
    }
    Starter_AddProgram(self->m_pStarter, D_002AC800);
    Starter_AddProgram(self->m_pStarter, D_002AD6E0);
    if (mode != 0) {
        Starter_AddProgram(self->m_pStarter, D_002D0DB8);
        Starter_AddProgram(self->m_pStarter, func_00370C70);
        Starter_AddProgram(self->m_pStarter, D_002D0E08);
        Starter_AddProgram(self->m_pStarter, D_002AD6C0);
    }
    Starter_BuildPacket(self->m_pStarter);

    s32 cellCount = (rows - 1) * cols - 2 + rows;
    u8 slotLayout[0x40];
    if (mode == 0) {
        FUN_001cfae0(slotLayout, self->m_pTexture->m_nSlotInfo, 5, 1);
    } else {
        FUN_001cfae0(slotLayout, self->m_pTexture->m_nSlotInfo, 7, 1);
    }

    s32 allocSize = cellCount << 5;
    s32 vertexCount = cellCount * 2;
    for (u32 i = 0; i < 2; i++) {
        self->m_aPosition[i] = OperatorNewArray(allocSize);
        if (cellCount != 0) {
            s32 delay = cellCount - 2;
            bool more;
            do {
                more = (delay != -1);
                delay--;
            } while (more);
        }

        if (mode == 0) {
            self->m_aAltCoord[i] = NULL;
        } else {
            self->m_aAltCoord[i] = OperatorNewArray(allocSize);
            if (cellCount != 0) {
                s32 delay = cellCount - 2;
                bool more;
                do {
                    more = (delay != -1);
                    delay--;
                } while (more);
            }
        }

        self->m_aTexCoord[i] = OperatorNewArray(allocSize);
        if (cellCount != 0) {
            s32 delay = cellCount - 2;
            bool more;
            do {
                more = (delay != -1);
                delay--;
            } while (more);
        }

        MeshDrawDesc desc;
        desc.m_pPosition = self->m_aPosition[i];
        desc.m_pAltCoord = (mode == 0) ? NULL : self->m_aAltCoord[i];
        desc.m_nUnk08 = 0;
        desc.m_pTexCoord = self->m_aTexCoord[i];
        desc.m_nUnk10 = 0;
        desc.m_nUnk14 = 0;

        self->m_aDrawId[i] = BuildMeshDrawPackets(&desc, vertexCount,
                                          (mode == 0) ? 5 : 7, slotLayout);
    }

    self->m_nLayer = 0;
    self->m_nCountA = 0;
    self->m_nCountB = 0;
    self->m_pListA = static_cast<s32*>(OperatorNewArray(capacity * 4));
    self->m_pListB = static_cast<s32*>(OperatorNewArray(capacity * 4));
    self->m_nCapacity = capacity;
    FUN_002ec540(reinterpret_cast<u8*>(self), 0xFF);
    FUN_002ec538(reinterpret_cast<u8*>(self), 0xFFFFFFFFu);
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eba90);
#endif

#ifdef NON_MATCHING
void EmpireMapRenderNoop(void) __asm__("FUN_002ebeb8");
void EmpireMapRenderNoop(void) {
}
#else
extern "C" void FUN_002ebeb8(void) {
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (store scheduling diff only)
void SetEmpireMapRenderCellIndices(EmpireMapRender* self, s32 row, u32 col) {
    if (row == 0) {
        self->m_nVertexIndexCount = 1;
        self->m_aVertexIndices[0] = (col << 5) >> 4;
        return;
    }

    s32 numRows = self->m_nRows;
    if (row == numRows - 1) {
        self->m_nVertexIndexCount = 1;
        u32 stride = (u32)(self->m_nCols + 1);
        u32 index = ((stride * (u32)(numRows - 2) + col) << 5) | 0x10;
        self->m_aVertexIndices[0] = index >> 4;
    } else {
        self->m_nVertexIndexCount = 2;
        u32 stride = (u32)(self->m_nCols + 1);
        u32 backIndex = ((stride * (u32)(row - 1) + col) << 5) | 0x10;
        u32 frontIndex = (stride * (u32)row + col) << 5;
        self->m_aVertexIndices[1] = backIndex >> 4;
        self->m_aVertexIndices[0] = frontIndex >> 4;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ebec0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (instruction count/scheduling diff only)
void SetEmpireMapRenderVertexPosition(EmpireMapRender* self, f32 x, f32 y, f32 z) {
    for (u32 i = 0; i < (u32)self->m_nVertexIndexCount; i++) {
        CVectorPad* vertices = static_cast<CVectorPad*>(self->m_aPosition[self->m_nLayer]);
        CVectorPad& vertex = vertices[self->m_aVertexIndices[i]];
        vertex.x = x;
        vertex.y = y;
        vertex.z = z;
    }
}

void SetEmpireMapRenderVertexComponent(EmpireMapRender* self, s32 component, f32 value) {
    for (u32 i = 0; i < (u32)self->m_nVertexIndexCount; i++) {
        CVectorPad* vertices = static_cast<CVectorPad*>(self->m_aPosition[self->m_nLayer]);
        f32* components = &vertices[self->m_aVertexIndices[i]].x;
        components[component] = value;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ebf58);
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ebfb8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (loop hoisting / store scheduling diff only)
void SetEmpireMapRenderTexCoord(EmpireMapRender* self, f32 x, f32 y) {
    for (u32 i = 0; i < (u32)self->m_nVertexIndexCount; i++) {
        CVectorPad* texCoords = static_cast<CVectorPad*>(self->m_aTexCoord[self->m_nLayer]);
        CVectorPad& texCoord = texCoords[self->m_aVertexIndices[i]];
        texCoord.x = x;
        texCoord.y = y;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec018);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (loop guard/store scheduling diff only)
void SetEmpireMapRenderAltCoord(f32 x, f32 y, f32 z, EmpireMapRender* self) {
    if (self->m_nMode != 0 && self->m_nVertexIndexCount != 0) {
        for (u32 i = 0; i < (u32)self->m_nVertexIndexCount; i++) {
            CVectorPad* altCoords = static_cast<CVectorPad*>(self->m_aAltCoord[self->m_nLayer]);
            CVectorPad& altCoord = altCoords[self->m_aVertexIndices[i]];
            altCoord.x = x;
            altCoord.y = y;
            altCoord.z = z;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec070);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (vector copy lowering/scheduling diff only)
void UpdateEmpireMapRenderRowSeams(EmpireMapRender* self) {
    s32 layer = self->m_nLayer;
    u32 rowOffset = (u32)self->m_nCols * 0x20;
    CVectorPad* positions = reinterpret_cast<CVectorPad*>(
        static_cast<u8*>(self->m_aPosition[layer]) + rowOffset);
    CVectorPad* texCoords = reinterpret_cast<CVectorPad*>(
        static_cast<u8*>(self->m_aTexCoord[layer]) + rowOffset);
    CVectorPad* altCoords = NULL;
    if (self->m_nMode != 0) {
        altCoords = reinterpret_cast<CVectorPad*>(
            static_cast<u8*>(self->m_aAltCoord[layer]) + rowOffset);
    }

    u32 rowCount = (u32)self->m_nRows;
    for (u32 i = 0; i < rowCount - 2; i++) {
        positions[0] = positions[-1];
        positions[1] = positions[2];
        texCoords[0] = texCoords[-1];
        texCoords[1] = texCoords[2];
        if (self->m_nMode != 0) {
            altCoords[0] = altCoords[-1];
            altCoords[1] = altCoords[2];
        }

        s32 stride = self->m_nCols;
        positions += (stride + 1) * 2;
        texCoords += (stride + 1) * 2;
        if (self->m_nMode != 0) {
            altCoords += (stride + 1) * 2;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec0e0);
#endif

struct CEntityGridEntry {
    CVectorPad m_vecVelocity;   // 0x00..0x0F
    CEntity* m_pEntity;         // 0x10
    f32 m_fDistance;            // 0x14
    f32 m_fZOffset;             // 0x18
    f32 m_fMagnitudeSq;         // 0x1C
    f32 m_fMinX;                // 0x20
    f32 m_fMinY;                // 0x24
    f32 m_fMaxX;                // 0x28
    f32 m_fMaxY;                // 0x2C
    f32 m_fRadius;              // 0x30
    u32 m_nFlags;               // 0x34
    u32 m_nPad38;               // 0x38
    u32 m_nPad3C;               // 0x3C
}; // 0x40 bytes

struct CEntityGrid {
    CEntityGridEntry m_aEntries[30]; // 0x000..0x77F
    s32 m_nCount;                    // 0x780
    u8 m_pad784[0x0C];               // 0x784..0x78F
}; // 0x790 bytes

struct CNearbyEntityGrids {
    CEntityGrid m_aGrids[3]; // 0x000..0x16AF
    CEntity* m_pTarget;      // 0x16B0
};

extern "C" void FUN_002ec1a8(u8* self, CVectorPad* a, CVectorPad* b) {
    __asm__("lq $2, 0(%0)\n\tsq $2, 0x40(%1)" : : "r"(a), "r"(self) : "$2", "memory");
    __asm__("lq $3, 0(%0)\n\tsq $3, 0x50(%1)" : : "r"(b), "r"(self) : "$3", "memory");
}

#ifdef NON_MATCHING
void EmpireMapRenderFlush(void) __asm__("FUN_002ec1c0");
void EmpireMapRenderFlush(void) {
    Timer2_ResetCallbackState();
}
#else
extern "C" void FUN_002ec1c0(void) {
    Timer2_ResetCallbackState();
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void AddEmpireMapRenderDraw(EmpireMapRender* self, CMatrix* matrix) {
    Timer2_SetInstanceMatrix(matrix);
    s32 visible = Timer2_TestBoxVisibility(self->m_aBounds, 1);
    if (visible == 0) {
        return;
    }

    if (visible == 1) {
        if (static_cast<u32>(self->m_nCountA) < static_cast<u32>(self->m_nCapacity)) {
            GsBuffer.unk1C -= 0x50;
            u32 freeBytes = GsBuffer_GetFreeSpace(&GsBuffer);
            s32 packet = 0;
            if (freeBytes > 0x4F) {
                packet = static_cast<s32>(GsBuffer.unk1C);
            }

            s32 index = self->m_nCountA;
            self->m_pListA[index] = packet;
            FUN_003a7a28(self->m_pListA[index]);
            FUN_003a7a70(self->m_pListA[index], matrix);
            self->m_nCountA = index + 1;
        }
    } else {
        if (static_cast<u32>(self->m_nCountB) < static_cast<u32>(self->m_nCapacity)) {
            GsBuffer.unk1C -= 0x50;
            u32 freeBytes = GsBuffer_GetFreeSpace(&GsBuffer);
            s32 packet = 0;
            if (freeBytes > 0x4F) {
                packet = static_cast<s32>(GsBuffer.unk1C);
            }

            s32 index = self->m_nCountB;
            self->m_pListB[index] = packet;
            FUN_003a7a28(self->m_pListB[index]);
            FUN_003a7a70(self->m_pListB[index], matrix);
            self->m_nCountB = index + 1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec1e0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void RenderEmpireMapRender(EmpireMapRender* self) {
    Timer2_Nop();
    Timer2_SetShaderProgram(self->m_pStarter);
    Timer2_SetBlendFlag(3);

    if (self->m_nMode != 0) {
        Timer2_SetRenderMode(7);
    } else {
        Timer2_SetRenderMode(5);
    }

    u8 alpha = self->m_nAlpha;
    s32 idx = GsRegQueueCount;
    D_00729510[idx * 2] = (static_cast<u64>(alpha >> 1) << 32) | 100;
    D_00729510[idx * 2 + 1] = 0x42;
    GsRegQueueCount = idx + 1;

    Timer2_SetBackgroundColor(self->m_nColor);
    Timer2_EnableFlag();

    u32 i = 0;
    while (i < FUN_0019c1c8(self->m_aDrawId[self->m_nLayer])) {
        void* item = FUN_0019c1d0(self->m_aDrawId[self->m_nLayer], i);
        Timer2_SetPendingDmaCall(item);
        Timer2_SetStateMode(0);

        if (self->m_nCountA != 0) {
            u32 j = 0;
            do {
                FUN_002f80a0(self->m_pListA[j]);
                j++;
            } while (j < static_cast<u32>(self->m_nCountA));
        }

        Timer2_SetStateMode(1);
        if (self->m_nCountB != 0) {
            u32 j = 0;
            do {
                FUN_002f80a0(self->m_pListB[j]);
                j++;
            } while (j < static_cast<u32>(self->m_nCountB));
        }
        i++;
    }

    Timer2_ResetDmaCallState();
    self->m_nCountB = 0;
    self->m_nCountA = 0;
    Timer2_SetBlendFlag(0);
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec360);
#endif

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EC520);

#ifdef NON_MATCHING
void ToggleEmpireMapRenderLayer(EmpireMapRender* self) __asm__("FUN_002ec528");
void ToggleEmpireMapRenderLayer(EmpireMapRender* self) {
    self->m_nLayer ^= 1;
}
#else
extern "C" void FUN_002ec528(u8* self) {
    *(u32*)(self + 0x74) ^= 1;
}
#endif

#ifdef NON_MATCHING
void SetEmpireMapRenderColor(EmpireMapRender* self, u32 color) __asm__("FUN_002ec538");
void SetEmpireMapRenderColor(EmpireMapRender* self, u32 color) {
    self->m_nColor = color;
}
#else
extern "C" void FUN_002ec538(u8* self, u32 value) {
    *(u32*)(self + 0x80) = value;
}
#endif

#ifdef NON_MATCHING
void SetEmpireMapRenderAlpha(EmpireMapRender* self, u8 alpha) __asm__("FUN_002ec540");
void SetEmpireMapRenderAlpha(EmpireMapRender* self, u8 alpha) {
    self->m_nAlpha = alpha;
}
#else
extern "C" void FUN_002ec540(u8* self, u8 value) {
    *(u8*)(self + 0x84) = value;
}
#endif

#ifdef NON_MATCHING
void SetEmpireMapRenderRegisterObjColor(EmpireMapRender* self, s32 color) __asm__("FUN_002ec548");
void SetEmpireMapRenderRegisterObjColor(EmpireMapRender* self, s32 color) {
    if (self->m_pRegisterObj != NULL) {
        FUN_002abd80(self->m_pRegisterObj, (s8)color, (s8)(color >> 8), (s8)(color >> 16));
    }
}
#else
extern "C" void FUN_002ec548(u8* self, s32 color) {
    void* obj = *(void**)(self + 0x3C);
    if (obj != NULL) {
        FUN_002abd80(obj, (s8)color, (s8)(color >> 8), (s8)(color >> 16));
    }
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void SetEmpireMapRenderRegisterObjBounds(EmpireMapRender* self, f32 a, f32 b, f32 c) __asm__("FUN_002ec588");
void SetEmpireMapRenderRegisterObjBounds(EmpireMapRender* self, f32 a, f32 b, f32 c) {
    if (self->m_pRegisterObj != NULL) {
        FUN_002abde8(self->m_pRegisterObj, b, a, c, 0.0f);
        FUN_002abea0(self->m_pRegisterObj, 0.0f, a);
    }
}
#else
extern "C" void FUN_002ec588(u8* self, f32 a, f32 b, f32 c) {
    void* obj = *(void**)(self + 0x3C);
    if (obj != NULL) {
        FUN_002abde8(obj, b, a, c, 0.0f);
        FUN_002abea0(*(void**)(self + 0x3C), 0.0f, a);
    }
}
#endif

#ifdef NON_MATCHING
void UpdateEmpireMapRenderRegisterNode(EmpireMapRender* self) __asm__("FUN_002ec5e8");
void UpdateEmpireMapRenderRegisterNode(EmpireMapRender* self) {
    if (self->m_pRegisterNode != NULL) {
        FUN_002f38d0(self->m_pRegisterNode);
    }
}
#else
extern "C" void FUN_002ec5e8(u8* self) {
    void* obj = *(void**)(self + 0x38);
    if (obj != NULL) {
        FUN_002f38d0(obj);
    }
}
#endif

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EC610);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (loop counter diff only)
CNearbyEntityGrids* InitializeNearbyEntityGrids(CNearbyEntityGrids* self) {
    for (s32 i = 1; i >= 0; i--) {
        for (s32 j = 29; j >= 0; j--) {
        }
    }
    self->m_pTarget = NULL;
    ZeroMemory(self, 0, 0x16B0);
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec618);
#endif

#ifdef NON_MATCHING
void SetNearbyEntityGridsTarget(CNearbyEntityGrids* self, CEntity* target) __asm__("FUN_002ec690");
void SetNearbyEntityGridsTarget(CNearbyEntityGrids* self, CEntity* target) {
    self->m_pTarget = target;
}
#else
extern "C" void FUN_002ec690(u8* self, u32 value) {
    *(u32*)(self + 0x16B0) = value;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CompactNearbyPedGrid(void* unused, CNearbyEntityGrids* self) {
    CEntityGrid* grid = &self->m_aGrids[0];
    grid->m_nCount = 0;
    for (s32 i = 0; i < 30; i++) {
        CEntityGridEntry* src = &grid->m_aEntries[i];
        if (src->m_pEntity == NULL) {
            continue;
        }

        s32 dstIndex = grid->m_nCount;
        if (i == dstIndex) {
            grid->m_nCount = i + 1;
            continue;
        }

        CleanUpOldReference(src->m_pEntity, &src->m_pEntity);

        CEntityGridEntry* dst = &grid->m_aEntries[dstIndex];
        dst->m_vecVelocity = src->m_vecVelocity;
        dst->m_pEntity = src->m_pEntity;
        dst->m_fDistance = src->m_fDistance;
        dst->m_fZOffset = src->m_fZOffset;
        dst->m_fMagnitudeSq = src->m_fMagnitudeSq;
        dst->m_fMinX = src->m_fMinX;
        dst->m_fMinY = src->m_fMinY;
        dst->m_fMaxX = src->m_fMaxX;
        dst->m_fMaxY = src->m_fMaxY;
        dst->m_fRadius = src->m_fRadius;
        dst->m_nFlags = (dst->m_nFlags & ~7u) | (src->m_nFlags & 7u);

        if (dst->m_pEntity != NULL) {
            CEntity_RegisterReference(dst->m_pEntity, &dst->m_pEntity);
        }
        src->m_pEntity = NULL;
        grid->m_nCount = dstIndex + 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec698);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (min/max branch vs min.s diff only)
void GetNearbyEntityGridEntryBounds(const CEntityGridEntry* entry, CVectorPad* outMin,
                                    CVectorPad* outMax) {
    CEntity* entity = entry->m_pEntity;
    s16 modelId = entity->m_nModelIndex;
    CBaseModelInfo* info = CModelInfo::ms_modelInfoPtrs[modelId];
    CColModel* col = info->GetColModel();

    outMin->x = entry->m_fMinX;
    outMin->y = entry->m_fMinY;
    outMax->x = entry->m_fMaxX;
    outMax->y = entry->m_fMaxY;

    f32 zMin = col->m_boundBox.m_vecMin.z;
    outMin->z = zMin;
    f32 zMax = col->m_boundBox.m_vecMax.z;
    f32 limit = zMin + 2.08f;
    outMax->z = (zMax < limit) ? zMax : limit;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec848);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (instruction count/scheduling diff only)
void SetNearbyEntityGridEntryBounds(f32 minX, f32 minY, f32 maxX, f32 maxY,
                                    CEntityGridEntry* entry) {
    entry->m_fMinX = minX;
    entry->m_fMinY = minY;
    entry->m_fMaxX = maxX;
    entry->m_fMaxY = maxY;
    f32 width = maxX - minX;
    f32 height = maxY - minY;
    if (height < width) {
        height = width;
    }
    f32 half = height * 0.5f;
    entry->m_fRadius = CVectorSqrt((half + half) * half);
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec8b0);
#endif

#ifdef NON_MATCHING
void InitialiseRect(CRect* rect) __asm__("FUN_002bf1a8");
void UpdateEntityGridEntryVector(CEntityGridEntry* entry) __asm__("FUN_002ed948");

// Logic-verified against SLUS_215.90
// Regrids nearby entities around the current target into grid idx:
// 0 = peds (40m), 1 = vehicles (80m), 2 = objects (20m).
void UpdateNearbyEntityGrid(CNearbyEntityGrids* self, s32 idx) {
    CEntityGrid* grid = &self->m_aGrids[idx];

    f32 radius = 0.0f;
    if (idx == 0) {
        radius = 40.0f;
    } else if (idx == 1) {
        radius = 80.0f;
    } else if (idx == 2) {
        radius = 20.0f;
    }

    CEntity* target = self->m_pTarget;
    CRect bounds;
    InitialiseRect(&bounds);
    bounds.left = target->m_matrix.pos.x - radius;
    bounds.right = target->m_matrix.pos.x + radius;
    bounds.bottom = target->m_matrix.pos.y - radius;
    bounds.top = target->m_matrix.pos.y + radius;

    s32 x1 = CWorld::GetSectorIndexX(bounds.left);
    if (x1 > 49) x1 = 49;
    if (x1 < 0) x1 = 0;
    s32 y1 = CWorld::GetSectorIndexY(bounds.bottom);
    if (y1 > 49) y1 = 49;
    if (y1 < 0) y1 = 0;
    s32 x2 = CWorld::GetSectorIndexX(bounds.right);
    if (x2 > 49) x2 = 49;
    if (x2 < 0) x2 = 0;
    s32 y2 = CWorld::GetSectorIndexY(bounds.top);
    if (y2 > 49) y2 = 49;
    if (y2 < 0) y2 = 0;

    f32 radiusSq = radius * radius;
    grid->m_nCount = 0;

    for (s32 sectorY = y1; sectorY <= y2; sectorY++) {
        for (s32 sectorX = x1; sectorX <= x2; sectorX++) {
            CPtrListDoubleLink* list = NULL;
            if (idx == 1) {
                CSector* sector = CWorld::GetSector(sectorX, sectorY);
                list = &sector->m_vehicles;
            } else if (idx == 0) {
                CSector* sector = CWorld::GetSector(sectorX, sectorY);
                list = &sector->m_peds;
            } else if (idx == 2) {
                CSector* sector = CWorld::GetSector(sectorX, sectorY);
                list = &sector->m_objects;
            }

            if (list == NULL || list->m_pNode == NULL) {
                continue;
            }

            CPtrNodeDoubleLink* node = list->m_pNode;
            do {
                CEntity* candidate = static_cast<CEntity*>(node->pItem);
                f32 dx = candidate->m_matrix.pos.x - target->m_matrix.pos.x;
                f32 dy = candidate->m_matrix.pos.y - target->m_matrix.pos.y;
                f32 distSq = dx * dx + dy * dy;

                if (distSq <= radiusSq) {
                    CBaseModelInfo* info = CModelInfo::ms_modelInfoPtrs[candidate->m_nModelIndex];
                    CColModel* col = info->GetColModel();
                    if (col->m_boundBox.m_vecMax.z - col->m_boundBox.m_vecMin.z >= 0.2f) {
                        f32 dist = CVectorSqrt(distSq);

                        s32 count = grid->m_nCount;
                        s32 insertIndex = 0;
                        s32 high = count;
                        while (insertIndex != high) {
                            s32 mid = (insertIndex + high) / 2;
                            if (grid->m_aEntries[mid].m_fDistance < dist) {
                                if (insertIndex == high - 1) {
                                    high = insertIndex;
                                } else {
                                    insertIndex = mid;
                                }
                            } else {
                                high = mid;
                            }
                        }

                        s32 highIndex = (count == 30) ? 28 : count - 1;
                        if (insertIndex <= highIndex) {
                            for (s32 i = highIndex; i >= insertIndex; i--) {
                                CEntityGridEntry* src = &grid->m_aEntries[i];
                                CEntityGridEntry* dst = &grid->m_aEntries[i + 1];

                                if (src->m_pEntity != NULL) {
                                    src->m_pEntity->CleanUpOldReference(&src->m_pEntity);
                                }

                                dst->m_vecVelocity = src->m_vecVelocity;
                                dst->m_pEntity = src->m_pEntity;
                                dst->m_fDistance = src->m_fDistance;
                                dst->m_fZOffset = src->m_fZOffset;
                                dst->m_fMagnitudeSq = src->m_fMagnitudeSq;
                                dst->m_fMinX = src->m_fMinX;
                                dst->m_fMinY = src->m_fMinY;
                                dst->m_fMaxX = src->m_fMaxX;
                                dst->m_fMaxY = src->m_fMaxY;
                                dst->m_fRadius = src->m_fRadius;
                                dst->m_nFlags = (dst->m_nFlags & ~7u) | (src->m_nFlags & 7u);

                                if (dst->m_pEntity != NULL) {
                                    dst->m_pEntity->RegisterReference(&dst->m_pEntity);
                                }
                            }
                        }

                        CEntityGridEntry* dst = &grid->m_aEntries[insertIndex];
                        if (dst->m_pEntity != NULL) {
                            dst->m_pEntity->CleanUpOldReference(&dst->m_pEntity);
                        }
                        dst->m_pEntity = candidate;
                        if (candidate != NULL) {
                            candidate->RegisterReference(&dst->m_pEntity);
                        }
                        dst->m_fDistance = dist;
                        dst->m_fMinX = col->m_boundBox.m_vecMin.x;
                        dst->m_fMaxX = col->m_boundBox.m_vecMax.x;
                        dst->m_fMinY = col->m_boundBox.m_vecMin.y;
                        dst->m_fMaxY = col->m_boundBox.m_vecMax.y;
                        dst->m_fMagnitudeSq = 0.0f;
                        dst->m_fRadius = CModelInfo::ms_modelInfoPtrs[candidate->m_nModelIndex]->GetColModel()->m_boundSphere.m_fRadius;
                        dst->m_vecVelocity.x = 0.0f;
                        dst->m_vecVelocity.y = 0.0f;
                        dst->m_vecVelocity.z = 0.0f;
                        dst->m_nFlags = (dst->m_nFlags | 1u) & ~2u;
                        if (grid->m_nCount < 30) {
                            grid->m_nCount++;
                        }
                    }
                }

                node = node->pPrev;
            } while (node != NULL);
        }
    }

    if (idx == 1) {
        s32 count = self->m_aGrids[1].m_nCount;
        for (s32 i = 0; i < count; i++) {
            CEntityGridEntry* entry = &self->m_aGrids[1].m_aEntries[i];
            CEntity* entity = entry->m_pEntity;
            UpdateEntityGridEntryVector(entry);
            CColModel* col = CModelInfo::ms_modelInfoPtrs[entity->m_nModelIndex]->GetColModel();
            entry->m_nFlags &= ~1u;
            entry->m_fZOffset = -col->m_boundBox.m_vecMin.z;
        }
    } else if (idx < 2) {
        if (idx == 0) {
            s32 count = self->m_aGrids[0].m_nCount;
            for (s32 i = 0; i < count; i++) {
                CEntityGridEntry* entry = &self->m_aGrids[0].m_aEntries[i];
                if (static_cast<CPed*>(entry->m_pEntity)->IsInVehicle() != 0) {
                    entry->m_nFlags |= 2u;
                }
                UpdateEntityGridEntryVector(entry);
                entry->m_fRadius = 0.4f;
                entry->m_fZOffset = -1.04f;
                entry->m_nFlags |= 1u;
            }

            s32 groupIDs[0x800];
            s32 groupIDCount = 0;
            s32 groupCount = 0;
            s32 gridCount = self->m_aGrids[0].m_nCount;
            if (gridCount > 0) {
                for (s32 i = 0; i < gridCount && groupIDCount < 0x800; i++) {
                    CEntityGridEntry* entry = &self->m_aGrids[0].m_aEntries[i];
                    CPed* ped = static_cast<CPed*>(entry->m_pEntity);
                    groupIDs[groupIDCount] = i;
                    bool hasPartner = false;
                    if (ped->m_nMoveState < 2) {
                        for (s32 j = 0; j < gridCount && groupIDCount < 0x800; j++) {
                            if (i == j) {
                                continue;
                            }
                            CPed* other = static_cast<CPed*>(self->m_aGrids[0].m_aEntries[j].m_pEntity);
                            if (other->m_nMoveState >= 2) {
                                continue;
                            }
                            f32 dx = ped->m_matrix.pos.x - other->m_matrix.pos.x;
                            f32 dy = ped->m_matrix.pos.y - other->m_matrix.pos.y;
                            f32 dz = ped->m_matrix.pos.z - other->m_matrix.pos.z;
                            if (dx * dx + dy * dy + dz * dz < 2.5600002f) {
                                if (!hasPartner) {
                                    groupIDCount++;
                                }
                                hasPartner = true;
                                groupIDs[groupIDCount] = j;
                                groupIDCount++;
                            }
                        }
                        if (hasPartner) {
                            groupCount++;
                            groupIDs[groupIDCount] = -1;
                            groupIDCount++;
                        }
                    }
                }
            }

            if (groupCount != 0 && groupIDCount > 0) {
                s32 pos = 0;
                while (pos < groupIDCount) {
                    f32 minX = 0.0f;
                    f32 minY = 0.0f;
                    f32 maxX = 0.0f;
                    f32 maxY = 0.0f;
                    s32 firstId = groupIDs[pos];
                    if (firstId != -1) {
                        CPed* firstPed = static_cast<CPed*>(self->m_aGrids[0].m_aEntries[firstId].m_pEntity);
                        s32 k = pos;
                        while (groupIDs[k] != -1) {
                            s32 memberId = groupIDs[k];
                            if (memberId != firstId) {
                                CPed* other = static_cast<CPed*>(self->m_aGrids[0].m_aEntries[memberId].m_pEntity);
                                f32 dx = other->m_matrix.pos.x - firstPed->m_matrix.pos.x;
                                f32 dy = other->m_matrix.pos.y - firstPed->m_matrix.pos.y;
                                f32 dz = other->m_matrix.pos.z - firstPed->m_matrix.pos.z;
                                const CVectorPad& right = firstPed->m_matrix.right;
                                const CVectorPad& up = firstPed->m_matrix.up;
                                f32 dotX = right.x * dx + right.y * dy + right.z * dz;
                                f32 dotY = up.x * dx + up.y * dy + up.z * dz;
                                if (dotX < minX) minX = dotX;
                                if (maxX < dotX) maxX = dotX;
                                if (dotY < minY) minY = dotY;
                                if (maxY < dotY) maxY = dotY;
                            }
                            k++;
                        }
                        SetNearbyEntityGridEntryBounds(
                            minX - 0.56400001f, minY - 0.56400001f,
                            maxX + 0.56400001f, maxY + 0.56400001f,
                            &self->m_aGrids[0].m_aEntries[firstId]);
                        pos = k + 1;
                    } else {
                        pos++;
                    }
                }
            }
        }
    } else if (idx == 2) {
        s32 count = self->m_aGrids[2].m_nCount;
        for (s32 i = 0; i < count; i++) {
            CEntityGridEntry* entry = &self->m_aGrids[2].m_aEntries[i];
            CEntity* entity = entry->m_pEntity;
            s16 modelIndex = entity->m_nModelIndex;
            CColModel* col = CModelInfo::ms_modelInfoPtrs[modelIndex]->GetColModel();

            if (i > 0) {
                CEntityGridEntry* prev = &self->m_aGrids[2].m_aEntries[0];
                entry->m_fMaxX = prev->m_fMaxX;
                entry->m_fMaxY = prev->m_fMaxY;
                entry->m_fMinX = prev->m_fMinX;
                entry->m_fMinY = prev->m_fMinY;
                entry->m_fRadius = prev->m_fRadius;
            } else {
                f32 zMin = col->m_boundBox.m_vecMin.z;
                f32 minX = 999999.0f;
                f32 minY = 999999.0f;
                f32 maxX = -999999.0f;
                f32 maxY = -999999.0f;
                bool hasSphere = false;
                u8 numSpheres = col->m_nNumSpheres;
                if (numSpheres != 0) {
                    f32 cutoff = zMin + 2.08f;
                    for (s32 s = 0; s < (s32)numSpheres; s++) {
                        CColSphere* sphere = &col->m_pSpheres[s];
                        if (sphere->m_vecCenter.z <= cutoff) {
                            f32 r = sphere->m_fRadius;
                            f32 cx = sphere->m_vecCenter.x;
                            f32 cy = sphere->m_vecCenter.y;
                            if (maxX < cx + r) maxX = cx + r;
                            if (maxY < cy + r) maxY = cy + r;
                            if (cx - r < minX) minX = cx - r;
                            if (cy - r < minY) minY = cy - r;
                            hasSphere = true;
                        }
                    }
                }
                if (!hasSphere) {
                    SetNearbyEntityGridEntryBounds(0.0f, 0.0f, 0.0f, 0.0f, entry);
                    entry->m_nFlags |= 1u;
                } else {
                    SetNearbyEntityGridEntryBounds(minX, minY, maxX, maxY, entry);
                    f32 ratio = (maxX - minX) / (maxY - minY) - 1.0f;
                    if (ratio < -0.1f || ratio > 0.1f) {
                        entry->m_nFlags &= ~1u;
                    } else {
                        entry->m_nFlags |= 1u;
                    }
                }
            }

            CColModel* endCol = CModelInfo::ms_modelInfoPtrs[modelIndex]->GetColModel();
            entry->m_fZOffset = -endCol->m_boundBox.m_vecMin.z;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec8f8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void GetNearbyEntityGridEntryCenterAndRadius(const CEntityGridEntry* entry,
                                             CVectorPad* outCenter, f32* outRadius) {
    CVectorPad minPos;
    CVectorPad maxPos;
    GetNearbyEntityGridEntryBounds(entry, &minPos, &maxPos);
    CVectorPad center;
    center.x = (minPos.x + maxPos.x) * 0.5f;
    center.y = (minPos.y + maxPos.y) * 0.5f;
    center.z = (minPos.z + maxPos.z) * 0.5f;
    *outCenter = center;
    *outRadius = entry->m_fRadius;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ed838);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (codepath/scheduling diff only)
extern "C" void FUN_002ed8e8(void* self) {
    u32 r = (u32)m_FrameCounter % 0x12;
    if (r % 6 == 0) {
        UpdateNearbyEntityGrid(static_cast<CNearbyEntityGrids*>(self), r / 6);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ed8e8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void UpdateEntityGridEntryVector(CEntityGridEntry* entry) {
    CEntity* entity = entry->m_pEntity;
    u32 mode = (u32)((entity->m_nFlags >> 1) & 7);

    if (mode == 2) {
        CPhysical* physical = static_cast<CPhysical*>(entity);
        const CVectorPad& velocity = physical->m_vecFrictionMoveSpeed;
        entry->m_vecVelocity = velocity;
        entry->m_fMagnitudeSq = velocity.x * velocity.x +
                                velocity.y * velocity.y +
                                velocity.z * velocity.z;
        return;
    }

    if (mode != 3) {
        return;
    }

    CPed* ped = static_cast<CPed*>(entity);
    if ((ped->m_nPedFlags2 & 0x10000000ULL) == 0) {
        const CVectorPad& velocity = ped->m_vecFrictionMoveSpeed;
        entry->m_vecVelocity = velocity;
        entry->m_fMagnitudeSq = velocity.x * velocity.x +
                                velocity.y * velocity.y +
                                velocity.z * velocity.z;
    } else {
        s32 moveState = ped->m_nMoveState;
        if (moveState == 4 || moveState == 2 || moveState == 5) {
            const CVectorPad& seek = ped->m_vecSeekPosOffset;
            f32 x = seek.x;
            f32 y = seek.y;
            f32 lenSq = x * x + y * y;
            entry->m_vecVelocity.x = x;
            entry->m_vecVelocity.y = y;
            entry->m_vecVelocity.z = seek.z;
            entry->m_vecVelocity.pad = seek.pad;
            entry->m_vecVelocity.z = 0.0f;
            if (lenSq > 0.0f) {
                f32 invLen = 1.0f / CVectorSqrt(lenSq);
                entry->m_vecVelocity.y = y * invLen;
                entry->m_vecVelocity.x = x * invLen;
            } else {
                entry->m_vecVelocity.x = 1.0f;
            }

            if (moveState == 4) {
                entry->m_vecVelocity.x *= 0.8f;
                entry->m_vecVelocity.y *= 0.8f;
                entry->m_vecVelocity.z *= 0.8f;
                entry->m_fMagnitudeSq = 0.64000005f;
            } else if (moveState == 2) {
                entry->m_vecVelocity.x *= 0.4f;
                entry->m_vecVelocity.y *= 0.4f;
                entry->m_vecVelocity.z *= 0.4f;
                entry->m_fMagnitudeSq = 0.16000001f;
            } else {
                entry->m_vecVelocity.x += entry->m_vecVelocity.x;
                entry->m_vecVelocity.y += entry->m_vecVelocity.y;
                entry->m_vecVelocity.z += entry->m_vecVelocity.z;
                entry->m_fMagnitudeSq = 4.0f;
            }
        } else {
            entry->m_fMagnitudeSq = 0.0f;
            entry->m_vecVelocity.x = entry->m_fMagnitudeSq;
            entry->m_vecVelocity.z = entry->m_fMagnitudeSq;
            entry->m_vecVelocity.y = entry->m_fMagnitudeSq;
        }
    }

    if (ped->IsPlayer() != 0) {
        entry->m_vecVelocity = entity->m_matrix.up;
        entry->m_fMagnitudeSq = 1.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ed948);
#endif

#ifdef NON_MATCHING
extern "C" CPedIK* CPedIK_Construct(CPedIK* self, CPed* ped) __asm__("FUN_002edca8");
extern "C" CPedIK* CPedIK_Construct(CPedIK* self, CPed* ped) {
    self->m_ped = ped;
    self->m_nFlags = 0;
    self->m_headOrient.yaw = 0.0f;
    self->m_headOrient.pitch = 0.0f;
    self->m_torsoOrient.yaw = 0.0f;
    self->m_torsoOrient.pitch = 0.0f;
    self->m_upperArmOrient.yaw = 0.0f;
    self->m_upperArmOrient.pitch = 0.0f;
    self->m_lowerArmOrient.yaw = 0.0f;
    self->m_lowerArmOrient.pitch = 0.0f;
    return self;
}
#else
extern "C" u8* FUN_002edca8(u8* self, s32 arg1) {
    *(s32*)(self + 0x00) = arg1;
    *(s32*)(self + 0x2C) = 0;
    *(s32*)(self + 0x04) = 0;
    *(s32*)(self + 0x08) = 0;
    *(s32*)(self + 0x0C) = 0;
    *(s32*)(self + 0x10) = 0;
    *(s32*)(self + 0x14) = 0;
    *(s32*)(self + 0x18) = 0;
    *(s32*)(self + 0x1C) = 0;
    *(s32*)(self + 0x20) = 0;
    return self;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (8-byte copy lowering/scheduling diff only)
void CPedIK::GetComponentPosition(CVectorPad& outPos, s32 node) {
    CPed* ped = m_ped;
    if (!ped->m_bFlag51) {
        RpHAnimHierarchy* hierarchy = static_cast<RpHAnimHierarchy*>(
            GetAnimHierarchyFromSkinClump(reinterpret_cast<u32>(ped->m_pRwObject)));
        CPedAnimFrameData* frame = ped->m_pFrames[node];
        s32 index = RpHAnimIDGetIndex(hierarchy, frame->m_nBoneId);
        CMatrix* matrix = reinterpret_cast<CMatrix*>(RpHAnimHierarchyGetMatrixArray(hierarchy)) + index;
        outPos.x = matrix->pos.x;
        outPos.y = matrix->pos.y;
        outPos.z = matrix->pos.z;
    } else {
        outPos.x = ped->m_matrix.pos.x;
        outPos.y = ped->m_matrix.pos.y;
        outPos.z = ped->m_matrix.pos.z;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002edcd8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
static inline f32 ClampUnit(f32 v) {
    if (v < -1.0f) {
        v = -1.0f;
    } else if (v > 1.0f) {
        v = 1.0f;
    }
    return v;
}

void CPedIK::ExtractYawAndPitchWorld(CMatrix* matrix, f32* yaw, f32* pitch) {
    f32 yawAngle = Acos(ClampUnit(matrix->up.y));
    *yaw = yawAngle;
    if (matrix->up.x > 0.0f) {
        *yaw = -yawAngle;
    }

    f32 pitchAngle = Acos(ClampUnit(matrix->right.z));
    *pitch = pitchAngle;
    if (matrix->up.z > 0.0f) {
        *pitch = -pitchAngle;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002edda0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
LimbMoveStatus CPedIK::MoveLimb(LimbOrientation& limb, f32 targetYaw, f32 targetPitch,
                                const LimbMovementInfo& moveInfo) {
    f32 valueX = limb.yaw;
    f32 stepX = moveInfo.yawD;
    LimbMoveStatus result = ONE_ANGLE_COULDNT_BE_SET_EXACTLY;
    f32 diffX = valueX - targetYaw;
    if (diffX < 0.0f) {
        diffX = -diffX;
    }
    if (diffX < stepX) {
        limb.yaw = targetYaw;
        result = ANGLES_SET_EXACTLY;
        valueX = limb.yaw;
    } else if (valueX < targetYaw) {
        limb.yaw = valueX + stepX;
        valueX = limb.yaw;
    } else if (targetYaw < valueX) {
        limb.yaw = valueX - stepX;
        valueX = limb.yaw;
    } else {
        valueX = limb.yaw;
    }

    if (valueX > moveInfo.maxYaw) {
        limb.yaw = moveInfo.maxYaw;
        result = ANGLES_SET_TO_MAX;
        valueX = limb.pitch;
    } else if (valueX < moveInfo.minYaw) {
        limb.yaw = moveInfo.minYaw;
        result = ANGLES_SET_TO_MAX;
        valueX = limb.pitch;
    } else {
        valueX = limb.pitch;
    }

    f32 stepY = moveInfo.pitchD;
    f32 diffY = valueX - targetPitch;
    if (diffY < 0.0f) {
        diffY = -diffY;
    }
    if (diffY < stepY) {
        limb.pitch = targetPitch;
    } else if (valueX < targetPitch) {
        limb.pitch = valueX + stepY;
        result = ONE_ANGLE_COULDNT_BE_SET_EXACTLY;
    } else if (targetPitch < valueX) {
        limb.pitch = valueX - stepY;
        result = ONE_ANGLE_COULDNT_BE_SET_EXACTLY;
    }

    f32 valueY = limb.pitch;
    if (valueY > moveInfo.maxPitch) {
        limb.pitch = moveInfo.maxPitch;
        return ANGLES_SET_TO_MAX;
    }
    if (valueY < moveInfo.minPitch) {
        limb.pitch = moveInfo.minPitch;
        result = ANGLES_SET_TO_MAX;
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002edf98);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (instruction count/scheduling diff only)
bool CPedIK::LookAtPosition(const CVector& position) {
    CVectorPad origin;
    m_ped->m_pedIK.GetComponentPosition(origin, 1);
    f32 yaw = CVectorAtan2(origin.x - position.x, position.y - origin.y);

    f32 dx = m_ped->m_matrix.pos.x - position.x;
    f32 dy = m_ped->m_matrix.pos.y - position.y;
    f32 pitch = CVectorAtan2(origin.z - position.z, CVectorSqrt(dx * dx + dy * dy));
    return FUN_002ee188(yaw, pitch, this);
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ee0c8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
bool CPedIK::LookInDirection(f32 targetYaw, f32 targetPitch) {
    CPed* ped = m_ped;
    RpHAnimHierarchy* hierarchy = static_cast<RpHAnimHierarchy*>(
        GetAnimHierarchyFromSkinClump(reinterpret_cast<u32>(ped->m_pRwObject)));

    CPedAnimFrameData* headFrame = ped->m_pFrames[PED_HEAD];
    if ((headFrame->m_nFlags & ANIM_FRAME_IGNORE_ROTATION) == 0) {
        headFrame->m_nFlags |= ANIM_FRAME_IGNORE_ROTATION;

        CPedAnimFrameData* neckFrame = ped->m_pFrames[PED_NECK];
        s32 index = RpHAnimIDGetIndex(hierarchy, neckFrame->m_nBoneId);
        CMatrix* matrix = reinterpret_cast<CMatrix*>(RpHAnimHierarchyGetMatrixArray(hierarchy)) + index;

        f32 atY = -matrix->at.y;
        f32 atX = -matrix->at.x;
        f32 localYaw = 0.0f;
        if (atY != 0.0f || atX != 0.0f) {
            localYaw = CVectorAtan2(atY, atX);
        }
        m_headOrient.yaw = localYaw;
        m_headOrient.yaw = NormaliseAngle(m_headOrient.yaw - ped->m_fRotationCur);

        f32 pitchRatio = -matrix->up.z;
        if (pitchRatio < -1.0f) {
            pitchRatio = -1.0f;
        } else if (pitchRatio > 1.0f) {
            pitchRatio = 1.0f;
        }
        m_headOrient.pitch = Asin(pitchRatio);
    }

    ped = m_ped;
    CPedAnimFrameData* neckFrame = ped->m_pFrames[PED_NECK];
    s32 index = RpHAnimIDGetIndex(hierarchy, neckFrame->m_nBoneId);
    CMatrix* matrix = reinterpret_cast<CMatrix*>(RpHAnimHierarchyGetMatrixArray(hierarchy)) + index;

    f32 atY = -matrix->at.y;
    f32 atX = -matrix->at.x;
    f32 currentYaw = 0.0f;
    if (atY != 0.0f || atX != 0.0f) {
        currentYaw = CVectorAtan2(atY, atX);
    }
    currentYaw = NormaliseAngle(currentYaw);

    f32 pitchRatio = -matrix->up.z;
    if (pitchRatio < -1.0f) {
        pitchRatio = -1.0f;
    } else if (pitchRatio > 1.0f) {
        pitchRatio = 1.0f;
    }
    f32 currentPitch = Asin(pitchRatio);

    f32 yawDelta = NormaliseAngle(targetYaw - currentYaw);
    f32 pitchDelta = NormaliseAngle(targetPitch - currentPitch);

    f32 absYaw = yawDelta < 0.0f ? -yawDelta : yawDelta;
    if (absYaw > 1.5707964f) {
        absYaw = 1.5707964f;
    }
    f32 adjustedPitch = pitchDelta * GameCos(absYaw);

    s32 ret = MoveLimb(m_headOrient, yawDelta, adjustedPitch, D_004881A8);
    bool result = (ret != ANGLES_SET_TO_MAX);
    if (ret != ANGLES_SET_EXACTLY) {
        if ((m_nFlags & LOOKAROUND_HEAD_ONLY) == 0) {
            s32 ret2 = MoveLimb(m_torsoOrient, yawDelta, targetPitch, D_004881D8);
            if (ret2 != ANGLES_SET_TO_MAX) {
                result = true;
            }
        }
    }

    const f32 radToDeg = 57.295776f;
    CQuaternion* q = &m_ped->m_pFrames[PED_HEAD]->m_pHanimFrame->q;
    FUN_0024e468(q, m_headOrient.pitch * radToDeg, &D_004B4708, 0);
    FUN_0024e468(q, m_headOrient.yaw * radToDeg, &D_004B46E8, 1);
    m_nFlags |= 0x20;
    m_ped->m_nPedFlags |= 0x2000ULL;

    if ((m_nFlags & LOOKAROUND_HEAD_ONLY) == 0) {
        RotateTorso(m_ped->m_pFrames[PED_MID], &m_torsoOrient, 0);
    }

    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ee188);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (instruction count/scheduling diff only)
bool CPedIK::RestoreLookAt(void) {
    bool result = false;
    CPedAnimFrameData* headFrame = m_ped->m_pFrames[PED_HEAD];
    if ((headFrame->m_nFlags & ANIM_FRAME_IGNORE_ROTATION) == 0) {
        f32 angle0;
        f32 angle1;
        ExtractAnimFrameYawAndPitch(headFrame, &angle0, &angle1);
        result = MoveLimb(m_headOrient, angle0, angle1, D_004881C0) == ANGLES_SET_EXACTLY;
    } else {
        headFrame->m_nFlags &= ~ANIM_FRAME_IGNORE_ROTATION;
    }

    RotateTorso(m_ped->m_pFrames[PED_HEAD], &m_headOrient, 0);
    if ((m_nFlags & LOOKAROUND_HEAD_ONLY) == 0) {
        MoveLimb(m_torsoOrient, 0.0f, 0.0f, D_004881D8);
        if ((m_nFlags & LOOKAROUND_HEAD_ONLY) == 0) {
            RotateTorso(m_ped->m_pFrames[PED_MID], &m_torsoOrient, 0);
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ee4c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
bool CPedIK::PointGunAtPosition(const CVector& position) {
    CPed* ped = m_ped;
    CVector startPoint;
    startPoint.x = 0.0f;
    startPoint.y = 0.0f;
    startPoint.z = 0.0f;

    s32 weaponType = ped->GetWeapon()->m_eWeaponType;
    if (weaponType == 0x17 || weaponType == 0x16) {
        startPoint.x = ped->m_matrix.pos.x;
        startPoint.y = ped->m_matrix.pos.y;
        startPoint.z = ped->m_matrix.pos.z;
    } else {
        CVectorPad armPos;
        GetComponentPosition(armPos, PED_UPPERARMR);
        startPoint.x = ped->m_matrix.pos.x;
        startPoint.y = ped->m_matrix.pos.y;
        startPoint.z = armPos.z;
    }

    f32 yaw = CVectorAtan2(startPoint.x - position.x, position.y - startPoint.y);
    f32 dx = startPoint.x - position.x;
    f32 dy = startPoint.y - position.y;
    f32 pitch = CVectorAtan2(startPoint.z - position.z, CVectorSqrt(dx * dx + dy * dy));
    return PointGunInDirection(yaw, pitch);
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ee5c8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
bool CPedIK::PointGunInDirection(f32 targetYaw, f32 targetPitch) {
    bool result = true;
    CPed* ped = m_ped;

    f32 yawDelta = NormaliseAngle(targetYaw - ped->GetForward().Heading());

    m_nFlags &= ~GUN_POINTED_SUCCESSFULLY;
    m_nFlags |= LOOKAROUND_HEAD_ONLY;

    s32 moveResult = 0;
    if (m_nFlags & AIMS_WITH_ARM) {
        moveResult = PointGunInDirectionUsingArm(yawDelta, targetPitch) ? 1 : 0;
        yawDelta = NormaliseAngle(yawDelta - (m_upperArmOrient.yaw + m_lowerArmOrient.yaw));
    }

    if (moveResult == 0) {
        RpHAnimHierarchy* hierarchy = static_cast<RpHAnimHierarchy*>(
            GetAnimHierarchyFromSkinClump(reinterpret_cast<u32>(ped->m_pRwObject)));
        s32 nodeIndex = RpHAnimIDGetIndex(hierarchy, ped->m_pFrames[PED_CLAVICLER]->m_nBoneId);
        CMatrix* matrixArray = reinterpret_cast<CMatrix*>(RpHAnimHierarchyGetMatrixArray(hierarchy));
        CMatrix matrix = matrixArray[nodeIndex];

        f32 unusedYaw;
        f32 unusedPitch;
        ExtractYawAndPitchWorld(&matrix, &unusedYaw, &unusedPitch);

        if (m_nFlags & AIMS_WITH_ARM) {
            f32 absYaw = yawDelta < 0.0f ? -yawDelta : yawDelta;
            if (targetPitch > 0.0f) {
                targetPitch = targetPitch - absYaw;
                if (targetPitch < 0.0f) {
                    targetPitch = 0.0f;
                }
            } else {
                targetPitch = targetPitch + absYaw;
                if (targetPitch > 0.0f) {
                    targetPitch = 0.0f;
                }
            }
        }

        moveResult = MoveLimb(m_torsoOrient, yawDelta, targetPitch, D_004881D8);
        if (moveResult == ANGLES_SET_TO_MAX) {
            result = false;
        } else if (moveResult == ANGLES_SET_EXACTLY) {
            m_nFlags |= GUN_POINTED_SUCCESSFULLY;
        }
    } else {
        if ((m_nFlags & AIMS_WITH_ARM) != 0) {
            if (m_torsoOrient.yaw * m_upperArmOrient.yaw < 0.0f) {
                MoveLimb(m_torsoOrient, 0.0f, m_torsoOrient.pitch, D_004881D8);
            }
        }
    }

    ped = m_ped;
    RpHAnimHierarchy* hierarchy = static_cast<RpHAnimHierarchy*>(
        GetAnimHierarchyFromSkinClump(reinterpret_cast<u32>(ped->m_pRwObject)));
    CMatrix* spineMatrix = reinterpret_cast<CMatrix*>(RpHAnimHierarchyGetMatrixArray(hierarchy)) + 2;
    f32 aimYaw = 0.0f;
    f32 negAtY = -spineMatrix->at.y;
    f32 negAtX = -spineMatrix->at.x;
    if (negAtY != 0.0f || negAtX != 0.0f) {
        aimYaw = CVectorAtan2(negAtY, negAtX);
    }
    aimYaw = NormaliseAngle(aimYaw - ped->m_fRotationCur);
    aimYaw = -aimYaw;

    CVector axis;
    ZeroMemory(&axis, 0, 0xC);
    axis.y = -GameSin(aimYaw);
    axis.z = GameCos(aimYaw);

    const f32 radToDeg = 57.295776f;
    CQuaternion* q = &ped->m_pFrames[PED_MID]->m_pHanimFrame->q;
    FUN_0024e468(q, m_torsoOrient.pitch * radToDeg, &axis, 2);
    FUN_0024e468(q, m_torsoOrient.yaw * radToDeg, &D_004B46E8, 2);

    m_nFlags |= 0x80;
    ped->m_nPedFlags |= 0x2000ULL;
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ee6f0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
bool CPedIK::PointGunInDirectionUsingArm(f32 targetYaw, f32 targetPitch) {
    const f32 radToDeg = 57.295776f;
    const f32 degToRad = 0.017453292f;
    f32 yawRange = D_00488220;
    f32 pitchRange = D_00488224;
    bool result = false;

    CPed* ped = m_ped;
    RpHAnimHierarchy* hierarchy = static_cast<RpHAnimHierarchy*>(
        GetAnimHierarchyFromSkinClump(reinterpret_cast<u32>(ped->m_pRwObject)));
    s32 nodeIndex = RpHAnimIDGetIndex(hierarchy, ped->m_pFrames[PED_CLAVICLER]->m_nBoneId);
    CMatrix* matrix = reinterpret_cast<CMatrix*>(RpHAnimHierarchyGetMatrixArray(hierarchy)) + nodeIndex;

    f32 currentYaw = 0.0f;
    if (matrix->right.y != 0.0f || matrix->right.x != 0.0f) {
        currentYaw = CVectorAtan2(matrix->right.y, matrix->right.x);
    }
    currentYaw = NormaliseAngle(currentYaw - m_ped->m_fRotationCur);

    f32 upZ = matrix->up.z;
    if (upZ < -1.0f) {
        upZ = -1.0f;
    } else if (upZ > 1.0f) {
        upZ = 1.0f;
    }
    f32 currentPitch = Asin(upZ);

    f32 yawDelta = NormaliseAngle((targetYaw - currentYaw) - D_0048823C);
    f32 pitchDelta = NormaliseAngle((targetPitch - currentPitch) - D_00488240);

    CVector axes[3];
    axes[0] = D_004B46B8;
    axes[1] = D_004B46C8;
    axes[2] = D_004B46D8;

    s32 ret = MoveLimb(m_upperArmOrient, yawDelta, pitchDelta, D_004881F0);
    if (ret == ANGLES_SET_EXACTLY) {
        m_nFlags |= GUN_POINTED_SUCCESSFULLY;
        result = true;
    }

    if (ret == ANGLES_SET_TO_MAX) {
        yawDelta = yawDelta - m_upperArmOrient.yaw;
        if (yawDelta > 0.0f) {
            f32 factor = yawDelta / (D_00488228 * degToRad);
            if (factor > 1.0f) {
                factor = 1.0f;
            }
            factor = 1.0f - factor;
            yawRange = D_00488220 * factor;
            pitchRange = D_00488224 * factor;

            ret = MoveLimb(m_lowerArmOrient, yawDelta * D_0048822C, 0.0f, D_00488208);

            f32 value = m_upperArmOrient.pitch + D_00488230 * m_lowerArmOrient.yaw;
            f32 limit = 1.0f - D_00488244 * (m_lowerArmOrient.yaw + m_upperArmOrient.yaw);
            if (limit < 0.0f) {
                limit = 0.0f;
            }
            limit = D_004881F0.maxPitch * limit;
            if (value > limit) {
                value = limit;
            }
            m_upperArmOrient.pitch = value;
        } else {
            ret = MoveLimb(m_lowerArmOrient, yawDelta, 0.0f, D_00488208);
        }
        if (ret == ANGLES_SET_EXACTLY) {
            m_nFlags |= GUN_POINTED_SUCCESSFULLY;
            result = true;
        }

        ped = m_ped;
        hierarchy = static_cast<RpHAnimHierarchy*>(
            GetAnimHierarchyFromSkinClump(reinterpret_cast<u32>(ped->m_pRwObject)));
        nodeIndex = RpHAnimIDGetIndex(hierarchy, ped->m_pFrames[PED_FOREARMR]->m_nBoneId);
        CAnimBlendClumpData* clumpData = *reinterpret_cast<CAnimBlendClumpData**>(
            reinterpret_cast<u8*>(ped->m_pRwObject) + 0x18);
        CPedAnimFrameData* frames = reinterpret_cast<CPedAnimFrameData*>(clumpData->m_pEntries);
        CQuaternion* forearmQ = &frames[nodeIndex].m_pHanimFrame->q;
        FUN_0024e468(forearmQ, -(m_lowerArmOrient.yaw * radToDeg), &D_004B4708, 0);
        FUN_0024e468(forearmQ, -(m_lowerArmOrient.pitch * radToDeg), &D_004B46E8, 2);
        m_ped->m_nPedFlags |= 0x2000ULL;
        m_nFlags |= 8;
    }

    ped = m_ped;
    CQuaternion* upperArmQ = &ped->m_pFrames[PED_UPPERARMR]->m_pHanimFrame->q;
    FUN_0024e468(upperArmQ, yawRange, &D_004B46E8, 0);
    m_fUnk24 = yawRange * degToRad;
    m_fUnk28 = pitchRange * degToRad;
    FUN_0024e468(upperArmQ, -(m_upperArmOrient.pitch * radToDeg), &D_004B46F8, 2);
    FUN_0024e468(upperArmQ, -((m_upperArmOrient.yaw + 1.5707964f) * radToDeg),
                 &D_004B4708, 2);
    ped = m_ped;
    ped->m_nPedFlags |= 0x2000ULL;
    CQuaternion* handQ = &ped->m_pFrames[PED_HANDR]->m_pHanimFrame->q;
    FUN_0024e468(handQ, pitchRange, &D_004B46E8, 1);
    m_nFlags |= 0x10;
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eea28);
#endif

#ifdef NON_MATCHING
extern "C" bool CPedIK_RestoreTorso(CPedIK* self) __asm__("FUN_002eeed0");
extern "C" bool CPedIK_RestoreTorso(CPedIK* self) {
    LimbMoveStatus result = self->MoveLimb(self->m_torsoOrient, 0.0f, 0.0f, D_004881D8);
    self->RotateTorso(self->m_ped->m_pFrames[PED_MID], &self->m_torsoOrient, 0);
    return result == ANGLES_SET_EXACTLY;
}
#else
extern "C" bool FUN_002eeed0(u8* self) {
    CPedIK* ik = reinterpret_cast<CPedIK*>(self);
    s32 result = ik->MoveLimb(ik->m_torsoOrient, 0.0f, 0.0f, D_004881D8);
    u8* vtable = *(u8**)self;
    FUN_002eef40(self, *(void**)(vtable + 0x2C0), self + 0x0C, 0);
    return result == 2;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPedIK::RotateTorso(CPedAnimFrameData* node, LimbOrientation* limb, s32 changeRoll) {
    (void)changeRoll;
    CQuaternion* q = &node->m_pHanimFrame->q;
    const f32 radToDeg = 57.295776f;
    FUN_0024e468(q, limb->yaw * radToDeg, &D_004B46E8, 0);
    FUN_0024e468(q, limb->pitch * radToDeg, &D_004B4708, 1);
    m_nFlags |= 0x40;
    m_ped->m_nPedFlags |= 0x2000;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eef40);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CPedIK::ExtractAnimFrameYawAndPitch(CPedAnimFrameData* frame, f32* yaw, f32* pitch) {
    RpHAnimStdKeyFrame* keyFrame = frame->m_pHanimFrame;
    CMatrix* matrix = FUN_002c04a8();
    FUN_0024e420(&keyFrame->q, matrix);

    f32 atZ = matrix->at.x * 0.0f + matrix->at.y * 0.0f + matrix->at.z * 1.0f;
    if (atZ < -1.0f) {
        atZ = -1.0f;
    } else if (atZ > 1.0f) {
        atZ = 1.0f;
    }
    f32 angle = Acos(atZ);
    *yaw = angle;
    if (matrix->at.y > 0.0f) {
        *yaw = -angle;
    }

    f32 rightX = matrix->right.x;
    if (rightX < -1.0f) {
        rightX = -1.0f;
    } else if (rightX > 1.0f) {
        rightX = 1.0f;
    }
    f32 angle2 = Acos(rightX);
    *pitch = angle2;
    if (matrix->up.x > 0.0f) {
        *pitch = -angle2;
    }

    DestroyRwMatrix(matrix);
    *pitch = 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eefe8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CompleteEmpireBuildingEntry(CAnimBlendAssociation* assoc, void* entryData) {
    EmpireMapEntry* entry = static_cast<EmpireMapEntry*>(entryData);
    u32 totalDelay = 0;
    for (u32 i = 0; i < 6; i++) {
        void* animData = entry->m_apAnims[i];
        if (animData != NULL) {
            FUN_003af028(animData, 3000, 0);
            totalDelay = (totalDelay + 3000) & 0xFFFF;
        }
    }

    D_00520624 = 1;
    D_00520620 = m_snTimeInMilliseconds + (s32)totalDelay;
    D_0052062C = 0;
    D_00520628 = entry;

    if (entry->m_nState == 4) {
        entry->m_nState = 7;
    } else {
        entry->m_nState = 8;
        entry->m_nStateTime = m_snTimeInMilliseconds;
    }

    D_00520630->SetMoveState(1);

    if (gAnimManager == NULL) {
        CAnimManager_Alloc();
    }
    CAnimManager_BlendAnimation(8.0f, gAnimManager, D_00520630->m_pRwObject,
                 D_00520630->m_animGroup, 6);

    if (assoc->m_fBlendAmount > 0.5f && D_00520630 != NULL) {
        if (gAnimManager == NULL) {
            CAnimManager_Alloc();
        }
        CAnimManager_BlendAnimation(8.0f, gAnimManager, D_00520630->m_pRwObject, 0, 0xA1);
    }
    D_00520630 = NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ef1e8);
#endif

#ifdef NON_MATCHING
extern "C" void FinishAnimBlendCallback(CAnimBlendAssociation* assoc, CPed* ped) __asm__("FUN_002ef390");
extern "C" void FinishAnimBlendCallback(CAnimBlendAssociation* assoc, CPed* ped) {
    assoc->m_fBlendDelta = -1000.0f;
    assoc->m_nFlags |= 4;

    CPad* pad = CPad::GetPad(0);
    pad->DisablePlayerControls &= ~0x40;

    if (assoc->m_fBlendAmount > 0.5f) {
        ped->m_nPedFlags0 |= 0x200000ULL;
    }
    if (ped->m_nPedState == 0x13) {
        SetPedState(reinterpret_cast<u8*>(ped), 1);
    }
}
#else
extern "C" void FUN_002ef390(u8* self, u8* ped) {
    *(f32*)(self + 0x24) = -1000.0f;
    *(u32*)(self + 0x08) |= 4;

    u8* pad = GetPad(0);
    *(u16*)(pad + 0x96) &= 0xFFBF;

    if (*(f32*)(self + 0x10) > 0.5f) {
        *(u64*)(ped + 0x1C8) |= 0x200000ULL;
    }
    if (*(s32*)(ped + 0x8C4) == 0x13) {
        SetPedState(ped, 1);
    }
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (instruction count/scheduling diff only)
EmpireMap* InitialiseEmpireMapEntries(EmpireMap* map) {
    for (s32 i = 0; i < 0x3C; i++) {
        FUN_002ef490(&map->m_aEntries[i]);
    }
    return map;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ef430);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void* EmpireMapEntryCtor(void* entry) __asm__("FUN_002ef490");
void* EmpireMapEntryCtor(void* entry) {
    return entry;
}
#else
extern "C" void* FUN_002ef490(void* self) {
    return self;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void EmpireMapEntryDelete(void* entry, u32 flags) __asm__("FUN_002ef498");
void EmpireMapEntryDelete(void* entry, u32 flags) {
    if (flags & 1) {
        FreeMemory(entry);
    }
}
#else
extern "C" void FUN_002ef498(void* self, u32 flags) {
    if (flags & 1) {
        FreeMemory(self);
    }
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void RefreshEmpireMap(EmpireMap* map) {
    CPool* pool = ms_pBuildingPool;
    D_00520624 = 0;
    D_00520628 = NULL;
    D_0052062C = 0;
    D_00520630 = NULL;
    map->m_nTotalEntries = 0;
    map->m_nActiveEntries = 0;

    u16 modelId = gpModelIndices->m_nEmpireBuildingModel;
    for (s32 i = pool->GetSize() - 1; i != -1; i--) {
        CBuilding* building = pool->GetSlot<CBuilding>(i);
        if (building != NULL && building->m_nModelIndex == static_cast<s16>(modelId)) {
            s32 idx = map->m_nTotalEntries;
            EmpireMapEntry& entry = map->m_aEntries[idx];
            entry.m_nState = 0;
            entry.m_vecPos = building->m_matrix.pos;
            entry.m_pBuilding = building;
            map->m_nTotalEntries = idx + 1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ef4c0);
#endif

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EF5E0);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 FindNearestEmpireMapEntry(EmpireMap* map, const CVector* pos) {
    s32 bestIdx = -1;
    f32 bestDist = 60.0f;
    for (s32 i = 0; i < map->m_nTotalEntries; i++) {
        EmpireMapEntry& entry = map->m_aEntries[i];
        if (D_0051F710.m_aEntries[i].m_nState == 0) {
            f32 dx = entry.m_vecPos.x - pos->x;
            f32 dy = entry.m_vecPos.y - pos->y;
            f32 dist = CVectorSqrt(dx * dx + dy * dy);
            if (dist < bestDist) {
                bestDist = dist;
                bestIdx = i;
            }
        }
    }
    return bestIdx;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ef5e8);
#endif

#ifdef NON_MATCHING
static inline f32 empire2_fabsf(f32 x) {
    return x < 0.0f ? -x : x;
}
static inline f32 empire2_sqrtf(f32 x) {
    f32 r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}
void UpdateEmpireMap(EmpireMap* map) {
    CPed* playerPed = FindPlayerPed();
    u32 playerIdx = PlayerInFocus;
    CPlayerInfo* playerInfo = &gPlayers[playerIdx];

    if (D_00520624 != 0 && D_00520620 < m_snTimeInMilliseconds) {
        playerInfo->MakePlayerSafe(false);
        SetWideScreenOff(TheCamera);
        D_00520624 = 0;
        D_00520628 = NULL;

        CAnimBlendAssociation* anim = RpAnimBlendClumpGetAssociation(playerPed->m_pRwObject, 0xA1);
        if (anim == NULL || anim->m_fBlendAmount <= 0.5f) {
            CPad* pad = CPad::GetPad(0);
            pad->DisablePlayerControls &= 0xFFBF;
            if (playerPed->m_nPedState == 0x13) {
                playerPed->SetPedState(1);
            }
        } else {
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            CAnimBlendAssociation* assoc = CAnimManager_BlendAnimation(8.0f, gAnimManager,
                playerPed->m_pRwObject, 0, 0xA0);
            assoc->m_nFlags &= ~4;
            CAnimBlendAssociation_SetFinishCallback(assoc, (void*)FUN_002ef390, playerPed);
        }
    }

    CVehicle* playerVeh = FindPlayerVehicle();
    f32 targetX, targetY;
    if (playerVeh != NULL) {
        targetX = FindPlayerVehicle()->m_matrix.pos.x;
        targetY = FindPlayerVehicle()->m_matrix.pos.y;
    } else {
        targetX = playerPed->m_matrix.pos.x;
        targetY = playerPed->m_matrix.pos.y;
    }

    for (s32 i = 0; i < map->m_nActiveEntries; i++) {
        EmpireMapEntry* entry = &map->m_aEntries[i];
        if (entry->m_bActive == 0) {
            u64 flags = entry->m_pBuilding->m_nFlags;
            if ((((u32)(flags >> 0x36) + m_FrameCounter) & 0xF) == 0) {
                f32 dy = reinterpret_cast<CMatrix*>(TheCamera)->pos.y - entry->m_vecPos.y;
                f32 dx = reinterpret_cast<CMatrix*>(TheCamera)->pos.x - entry->m_vecPos.x;
                if (dx * dx + dy * dy < 6400.0f) {
                    entry->m_bActive = 1;
                }
            } else {
                continue;
            }
        } else {
            switch (entry->m_nState) {
            case 4:
            case 5:
            case 6: {
                u32 blink = 0;
                u32 sndBlink = 0;
                if (D_0052062C == 0) {
                    blink = (m_snTimeInMilliseconds / 0x758) & 1;
                    sndBlink = (m_snPreviousTimeInMilliseconds / 0x758) & 1;
                }
                CBuilding* building = entry->m_pBuilding;
                if (blink == 0) {
                    building->m_matrix.at.z = 1.0f;
                } else {
                    u32 r = GetRandomNumber();
                    building->m_matrix.at.z = (f32)(r & 0x3FF) * 6.25e-05f + 1.0f;
                    if (sndBlink == 0) {
                        PlayOneShotScriptObject(0x4C, &building->m_matrix.pos, 0);
                    }
                }
                building->UpdateRW();
                building->UpdateRwFrame();
                if (playerVeh == NULL && D_0052062C == 0 && playerPed->IsPedInControl()) {
                    f32 dx = targetX - entry->m_vecPos.x;
                    f32 dy = targetY - entry->m_vecPos.y;
                    if (empire2_fabsf(dx) < 1.0f && empire2_fabsf(dy) < 1.0f) {
                        f32 dot = building->m_matrix.up.x * dx +
                                  building->m_matrix.up.y * dy;
                        if (dot / empire2_sqrtf(dx * dx + dy * dy) < -0.85f) {
                            f32 ang = CVectorAtan2(targetY - building->m_matrix.pos.y,
                                                   targetX - building->m_matrix.pos.x);
                            if (ang < 0.0f) {
                                ang += 6.2831855f;
                            }
                            ang += 1.5707964f;
                            if (ang > 6.2831855f) {
                                ang -= 6.2831855f;
                            }
                            playerPed->m_fRotationCur = ang;
                            playerPed->m_fRotationDest = ang;
                            playerPed->SetHeading(ang);
                            playerPed->SetPedState(0x13);
                            CPad* pad = CPad::GetPad(0);
                            pad->DisablePlayerControls |= 0x40;
                            SetWideScreenOn(TheCamera);
                            playerInfo->MakePlayerSafe(true);
                            if (gAnimManager == NULL) {
                                CAnimManager_Alloc();
                            }
                            CAnimBlendAssociation* assoc = CAnimManager_BlendAnimation(4.0f, gAnimManager,
                                playerPed->m_pRwObject, 0, 0x9F);
                            CAnimBlendAssociation_SetFinishCallback(assoc, (void*)CompleteEmpireBuildingEntry, entry);
                            D_0052062C = 1;
                            D_00520630 = playerPed;
                        }
                    }
                }
                break;
            }
            case 8:
                if (m_snTimeInMilliseconds - entry->m_nStateTime > 60000) {
                    entry->m_nState = 6;
                }
                break;
            case 9: {
                u32 sndBlink = (m_snPreviousTimeInMilliseconds / 0x758) & 1;
                CBuilding* building = entry->m_pBuilding;
                if (((m_snTimeInMilliseconds / 0x758) & 1) == 0) {
                    building->m_matrix.at.z = 1.0f;
                } else {
                    u32 r = GetRandomNumber();
                    building->m_matrix.at.z = (f32)(r & 0x3FF) * 6.25e-05f + 1.0f;
                    if (sndBlink == 0 && FindPlayerPed()->m_matrix.pos.z > -5.0f) {
                        PlayOneShotScriptObject(0x4C, &building->m_matrix.pos, 0);
                    }
                }
                building->UpdateRW();
                building->UpdateRwFrame();
                break;
            }
            default:
                break;
            }
        }
        f32 dx = reinterpret_cast<CMatrix*>(TheCamera)->pos.x - entry->m_vecPos.x;
        f32 dy = reinterpret_cast<CMatrix*>(TheCamera)->pos.y - entry->m_vecPos.y;
        if (dx * dx + dy * dy > 10000.0f) {
            entry->m_bActive = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ef6a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 ActivateNearestEmpireMapEntry(EmpireMap* map, f32 x, f32 y) {
    EmpireMapEntry saved;
    FUN_002ef490(&saved);

    s32 best = -1;
    s32 total = map->m_nTotalEntries;
    s32 next = map->m_nActiveEntries;
    f32 bestDistSq = 100.0f;

    if (next < total) {
        for (s32 i = next; i < total; i++) {
            const EmpireMapEntry& entry = map->m_aEntries[i];
            f32 dx = entry.m_vecPos.x - x;
            f32 dy = entry.m_vecPos.y - y;
            f32 distSq = dx * dx + dy * dy;
            if (distSq < bestDistSq) {
                bestDistSq = distSq;
                best = i;
            }
        }
    }

    map->m_aEntries[best].m_nState = 3;

    next = map->m_nActiveEntries;
    saved = map->m_aEntries[next];
    map->m_aEntries[next] = map->m_aEntries[best];
    map->m_aEntries[best] = saved;

    s32 result = map->m_nActiveEntries;
    map->m_nActiveEntries = result + 1;
    EmpireMapEntryDelete(&saved, 2);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002efeb0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (instruction scheduling diff only)
void SetEmpireMapEntryAnimations(EmpireMap* map, s32 index,
                                 void* anim0, void* anim1, void* anim2,
                                 void* anim3, void* anim4, void* anim5) {
    EmpireMapEntry& entry = map->m_aEntries[index];
    if (anim0 != NULL) {
        entry.m_nState = 4;
        entry.m_apAnims[0] = anim0;
        entry.m_apAnims[1] = anim1;
        entry.m_apAnims[2] = anim2;
        entry.m_apAnims[3] = anim3;
        entry.m_apAnims[4] = anim4;
        entry.m_apAnims[5] = anim5;
    } else {
        entry.m_nState = 3;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f0128);
#endif

INCLUDE_ASM("asm/nonmatchings/empire2", func_002F0168);

extern "C" void FUN_002f0178(s32 a, s32 b) {
    if (b == 0xFFFF && a != 0) {
        InitialiseEmpireMapEntries(&D_0051F710);
    }
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void StaticInitEmpireMap(void) __asm__("FUN_002f01a8");
void StaticInitEmpireMap(void) {
    FUN_002f0178(1, 0xFFFF);
}
#else
extern "C" void FUN_002f01a8(void) {
    FUN_002f0178(1, 0xFFFF);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u64 CalculateAdler32(u64 adler, const u8* buf, u32 len) {
    u64 s1 = adler & 0xFFFF;
    u64 s2 = (adler >> 16) & 0xFFFF;

    if (buf == NULL) {
        return 1;
    }

    while (len != 0) {
        u32 blockLen = (len < 0x15B0) ? len : 0x15B0;
        len -= blockLen;

        while (blockLen >= 16) {
            for (s32 k = 0; k < 16; k++) {
                s1 += buf[k];
                s2 += s1;
            }
            buf += 16;
            blockLen -= 16;
        }
        while (blockLen > 0) {
            s1 += *buf++;
            s2 += s1;
            blockLen--;
        }

        s1 = FUN_00444200(s1, 0xFFF1);
        s2 = FUN_00444200(s2, 0xFFF1);
    }
    return (s2 << 16) | s1;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f01c8);
#endif

#ifdef NON_MATCHING
extern "C" {
    s32 WaterLevel_GetNextDisplayBufferBase(void) __asm__("FUN_00370b38");
    void WaterLevel_GetCurrentDisplayXOffset(void) __asm__("FUN_00370b18");
    s32 WaterLevel_GetDisplayWidth(void) __asm__("FUN_00370b70");
    s32 WaterLevel_GetDisplayHeight(void) __asm__("FUN_00370b80");
    u32 WaterLevel_GetDisplayField58(void) __asm__("FUN_00370b90");
    s32 WaterLevel_GetDisplayXOffset(void) __asm__("FUN_00370b60");
    u32 WaterLevel_GetDisplayFlags(void) __asm__("FUN_00370ba0");
    void Timer2_SetZBuffer(s32, s32, u32, s32) __asm__("FUN_002f72c8");
    void Timer2_SetTex0(s32, u32, u32, u32, u32, s32, u32) __asm__("FUN_002f6968");
    void Timer2_FlushTexGsRegs(void) __asm__("FUN_002f7908");
    void Timer2_QueueEndMarker(void) __asm__("FUN_002f9ce8");
}

struct GsColourOverlayHeader {
    u64 m_nTag;          // 0x00
    u32 m_nField08;      // 0x08
    u32 m_nTag2;         // 0x0C
    u64 m_nUnpackDims;   // 0x10
    u64 m_nField18;      // 0x18
};

struct GsColourOverlayStrip {
    u64 m_nTexCoord0;    // 0x00
    u64 m_nReg0;         // 0x08
    u64 m_nColor0;       // 0x10
    u64 m_nReg1;         // 0x18
    u64 m_nVertex0;      // 0x20
    u64 m_nReg2;         // 0x28
    u64 m_nVertex1;      // 0x30
    u64 m_nReg3;         // 0x38
    u64 m_nColor1;       // 0x40
    u64 m_nReg4;         // 0x48
    u64 m_nVertex2;      // 0x50
    u64 m_nReg5;         // 0x58
};

struct GsColourOverlayPacket {
    GsColourOverlayHeader m_header;
    GsColourOverlayStrip m_aStrips[1];
};

// Logic-verified against SLUS_215.90
void RenderColourOverlay(u32 color) {
    s32 a = WaterLevel_GetNextDisplayBufferBase();
    WaterLevel_GetCurrentDisplayXOffset();
    s32 width = WaterLevel_GetDisplayWidth();
    s32 height = WaterLevel_GetDisplayHeight();
    u32 psm = WaterLevel_GetDisplayField58();
    s32 texBase = WaterLevel_GetDisplayXOffset();
    u32 unkA0 = WaterLevel_GetDisplayFlags();

    Timer2_SetZBuffer(0, texBase << 11, unkA0, 1);

    u32 tw = 0;
    if (width > 1) {
        for (tw = 1; (1u << tw) < (u32)width; tw++) {
        }
    }
    u32 th = 0;
    if (height > 1) {
        for (th = 1; (1u << th) < (u32)height; th++) {
        }
    }

    Timer2_SetTex0(0, psm, (u32)(width >> 6), tw, th, 0, (u32)(a << 11));

    s32 idx = GsRegQueueCount;
    D_00729510Regs[idx].val = 0x30003;
    D_00729510Regs[idx].reg = 0x47;
    D_00729510Regs[idx + 1].val = 0x15C;
    D_00729510Regs[idx + 1].reg = 0;
    D_00729510Regs[idx + 2].val = ((u64)((color >> 25) & 0x7F) << 32) | 0x64;
    D_00729510Regs[idx + 2].reg = 0x42;
    GsRegQueueCount = idx + 3;
    Timer2_FlushTexGsRegs();

    u32 numStrips = ((u32)width >> 5) + 1;
    u64* oldCursor = GsBuffer.GetPacketCursor();
    u32 space = (u32)GsBuffer_GetFreeSpace(&GsBuffer);
    u64* dst = NULL;
    if (numStrips * 0x60 + 0x20 <= space) {
        GsBuffer.SetPacketCursor(oldCursor + numStrips * 0xC + 4);
        dst = oldCursor;
    }

    GsColourOverlayPacket* packet = reinterpret_cast<GsColourOverlayPacket*>(dst);
    u32 headerCount = numStrips * 6 + 1;
    packet->m_header.m_nTag = (u64)headerCount | 0x10000000ULL;
    packet->m_header.m_nField08 = 0;
    packet->m_header.m_nTag2 = headerCount | 0x51000000U;
    packet->m_header.m_nUnpackDims = (u64)(numStrips * 6) | 0x1000000000008000ULL;
    packet->m_header.m_nField18 = 0xE;

    u32 r = (color >> 1) & 0x7F;
    u32 g = (color >> 9) & 0x7F;
    u32 b = (color >> 17) & 0x7F;
    u64 packedColor = (u64)r | ((u64)g << 8) | ((u64)b << 16);

    s32 centerY = 0x800 - (height >> 1);
    u32 edgeX = (u32)(0x800 - (width >> 1)) * 0x10;
    u32 texU = 8;
    for (u32 i = 0; i < numStrips; i++) {
        GsColourOverlayStrip& strip = packet->m_aStrips[i];
        u64 xCoord = edgeX;
        strip.m_nTexCoord0 = (u64)texU | 0x80000;
        strip.m_nVertex0 = ((u64)(u32)(centerY * 0x10) << 16) | xCoord;
        edgeX += 0x200;
        strip.m_nVertex1 = ((u64)(u32)(height * 0x10 + 8) << 16) | (u64)texU;
        texU += 0x200;
        strip.m_nVertex2 = ((u64)(u32)((centerY + height) * 0x10) << 16) | xCoord;
        strip.m_nReg0 = 3;
        strip.m_nReg1 = 1;
        strip.m_nColor0 = packedColor;
        strip.m_nReg2 = 5;
        strip.m_nReg3 = 3;
        strip.m_nReg4 = 1;
        strip.m_nColor1 = packedColor;
        strip.m_nReg5 = 5;
    }

    Timer2_SetZBuffer(0, texBase << 11, unkA0, 0);
    idx = GsRegQueueCount;
    D_00729510Regs[idx].val = 0x50003;
    D_00729510Regs[idx].reg = 0x47;
    GsRegQueueCount = idx + 1;
    Timer2_FlushTexGsRegs();
    Timer2_QueueEndMarker();
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f0360);
#endif

INCLUDE_ASM("asm/nonmatchings/empire2", func_002F0760);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (stack frame size diff only)
CFrontendXtraWidget* InitialiseFrontendXtraWidget(CFrontendXtraWidget* self) {
    GaragesNode_Init(self);
    self->m_pItemsBegin = NULL;
    self->m_vtable = gFrontendXtraWidgetVtbl;
    self->m_pItemsEnd = NULL;
    self->m_pItemsCap = NULL;
    self->m_nItemCount = 0;
    self->m_nSelected = 0;
    self->m_nPrevSelected = 0;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f0768);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void DestroyFrontendXtraWidget(CFrontendXtraWidget* self, u32 flags) {
    self->m_vtable = gFrontendXtraWidgetVtbl;

    FXString* begin = self->m_pItemsBegin;
    FXString* end = self->m_pItemsEnd;
    for (FXString* p = begin; p != end; p++) {
        if (p->m_pBegin != NULL) {
            u32 bytes = (u32)(p->m_pCap - p->m_pBegin);
            if (bytes < 0x101) {
                StlPoolFree(p->m_pBegin, bytes);
            } else {
                FreeMemory(p->m_pBegin);
            }
        }
    }
    self->m_pItemsEnd = begin;

    FXString* clearBegin = self->m_pItemsBegin;
    FXString* clearEnd = self->m_pItemsEnd;
    for (FXString* p = clearBegin; p != clearEnd; p++) {
        if (p->m_pBegin != NULL) {
            u32 bytes = (u32)(p->m_pCap - p->m_pBegin);
            if (bytes < 0x101) {
                StlPoolFree(p->m_pBegin, bytes);
            } else {
                FreeMemory(p->m_pBegin);
            }
        }
    }

    if (begin != NULL) {
        u32 bytes = (u32)(self->m_pItemsCap - begin) * sizeof(FXString);
        if (bytes < 0x101) {
            StlPoolFree(begin, bytes);
        } else {
            FreeMemory(begin);
        }
    }

    GaragesNode_Destroy(self, (s32)flags);
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f07b8);
#endif

#ifdef NON_MATCHING
void CFrontendXtraWidget::Render() {
    GaragesNode_Render(this);
    GaragesNode_SetupFont(this);
    FUN_002f0b20(this);
}
#else
extern "C" void FUN_002f0918(void* self) {
    GaragesNode_Render(self);
    GaragesNode_SetupFont(self);
    FUN_002f0b20(self);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (instruction count/scheduling diff only)
void CFrontendXtraWidget::RenderHighlighted() {
    GaragesNode_RenderColored(this);
    GaragesNode_SetupFont(this);

    u8 colorBuf[16];
    RGBA_Make(colorBuf, m_cHighlightColor.r, m_cHighlightColor.g,
                 m_cHighlightColor.b, m_cHighlightColor.a);
    Font_SetColor(colorBuf);
    FUN_002f0b20(this);
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f0950);
#endif

#ifdef NON_MATCHING
void CFrontendXtraWidget::SelectNext() {
    m_nPrevSelected = m_nSelected;
    if (m_nSelected < m_nItemCount - 1) {
        m_nSelected++;
    } else {
        m_nSelected = 0;
    }
    FUN_002f0f68(this);
    MenuWidget_SetOptionValue(this, m_nSelected);
}
#else
extern "C" void FUN_002f09b0(CFrontendXtraWidget* self) {
    self->m_nPrevSelected = self->m_nSelected;
    if (self->m_nSelected < self->m_nItemCount - 1) {
        self->m_nSelected++;
    } else {
        self->m_nSelected = 0;
    }
    FUN_002f0f68(self);
    MenuWidget_SetOptionValue(self, self->m_nSelected);
}
#endif

#ifdef NON_MATCHING
void CFrontendXtraWidget::SelectPrev() {
    m_nPrevSelected = m_nSelected;
    if (m_nSelected != 0) {
        m_nSelected--;
    } else {
        m_nSelected = m_nItemCount - 1;
    }
    FUN_002f0f68(this);
    MenuWidget_SetOptionValue(this, m_nSelected);
}
#else
extern "C" void FUN_002f0a10(CFrontendXtraWidget* self) {
    self->m_nPrevSelected = self->m_nSelected;
    if (self->m_nSelected != 0) {
        self->m_nSelected--;
    } else {
        self->m_nSelected = self->m_nItemCount - 1;
    }
    FUN_002f0f68(self);
    MenuWidget_SetOptionValue(self, self->m_nSelected);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CFrontendXtraWidget::RefreshValueFromOption() {
    if (m_nType == 0) {
        return;
    }

    if (m_nValueType == 0) {
        m_nSelected = static_cast<u8>(MenuWidget_GetOptionValue(this, NULL));
    } else if (m_nValueType == 1) {
        FXString value;
        u8 allocScratch[16];
        InitFXString(&value, D_004B47B0, allocScratch);
        MenuWidget_GetOptionValue(this, &value);
        FUN_002f0d10(this, m_nSelected, &value);
        if (value.m_pBegin != NULL) {
            u32 capacity = static_cast<u32>(value.m_pCap - value.m_pBegin);
            if (capacity < 0x101) {
                StlPoolFree(value.m_pBegin, capacity);
            } else {
                FreeMemory(value.m_pBegin);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f0a68);
#endif
