#include "common.h"
#include "CAutomobile.h"
#include "CFire.h"
#include "CModelInfo.h"
#include "CPad.h"
#include "CPed.h"
#include "CPlayerInfo.h"
#include "CPool.h"
#include "CStats.h"
#include "CTimer.h"
#include "CWorld.h"
#include "Darkel.h"
#include "CBike.h"
#include "CTimeCycle.h"
#include "CParticle.h"
#include "CParticleObject.h"
#include "CBoat.h"
#include "CCamera.h"
#include "CPlane.h"

#ifdef NON_MATCHING
extern "C" void DestroyRwMatrix(void* ptr) __asm__("FUN_002c04c8");

struct CVehicleMatrixAttached : public CMatrix {
    CMatrix* m_pMatrix;
    void* m_pEntry;
    u64 m_bOwnsMatrix : 1;
    u64 m_nFlagsRest : 63;

    inline CVehicleMatrixAttached() {
        m_pMatrix = NULL;
        m_bOwnsMatrix = 0;
    }

    inline ~CVehicleMatrixAttached() {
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
        if (mat != NULL) {
            right = mat->right;
            up = mat->up;
            at = mat->at;
            pos = mat->pos;
        }
    }

    inline void UpdateRW() {
        if (m_pMatrix != NULL) {
            m_pMatrix->right = right;
            m_pMatrix->up = up;
            m_pMatrix->at = at;
            m_pMatrix->pos = pos;
        }
    }
};
#endif

extern "C" {
    void FUN_00346d08(void* self);
    void FUN_003470f0(void* self, s32 flags);
    void FUN_002d1120(void* autopilot);
    void FUN_0043c798(void* self, s32 unk);
    f32 FUN_004080b8(void);
    s32 FUN_002fa3f0(void* mgr, s32 unk, void* veh);
    void FUN_002fa430(void* mgr, s32 idx, s32 unk);
    void Audio_DestroyEntity(void* mgr, s32 idx) __asm__("FUN_002fa410");
    void FUN_003f3790(void* self);
    void FUN_002d1e68(void* autopilot, s32 unk);
    void* FUN_00478928(void* pool, void* ptr);
    void FUN_001152e8(void* unk, s32 a, void* b);
    void FUN_002bd1a8(void* ptr);
    void CFire_Extinguish(void* ptr) __asm__("FUN_002be8d0");
    void CleanUpOldReference(void* ptr, void* ref) __asm__("FUN_0036d4f8");
    void* FUN_0047ed00(void* pool);
    void FUN_0047eda0(void* pool, void* ptr);
    void FUN_003c2730(void* self, u32 modelIndex);
    u8 FUN_00395868(u32 modelIndex);
    void* FUN_003f3968(void* self, s32 idx);
    s32 FUN_003e87c0(void* self, void* ped);
    void FUN_003ef910(void* self, void* attacker);
    void FUN_003f3918(void* self, void* drv);
    void FUN_003f3978(void* self, s32 idx, void* ped);
    void CPhysical_ApplyMoveForce(f32 x, f32 y, f32 z, void* phys) __asm__("FUN_00347d20");
    void CPhysical_ApplyTurnForce(f32 x, f32 y, f32 z, f32 px, f32 py, f32 pz, void* phys) __asm__("FUN_00347e78");
    void* FUN_0024a430(void);
    void* FUN_0024a2d0(void);
    f32 FUN_0028b270(void);
    u32 FUN_00408058(void);
    s32 IsPedPlayer(void* ped) __asm__("FUN_0020c310");
    s64 Mul64(u32 a, s32 b) __asm__("FUN_00443bc8");
    void FUN_003f4828(void* dmg, s32 code);
    void CEntity_RegisterReference(void* ent, void* ref) __asm__("FUN_0036d480");
    u32 FloatToInt(f32 val) __asm__("FUN_0030c984");
    void DMAudio_PlayOneShot(s32 a, u32 b, void* mgr, s32 idx, s32 snd) __asm__("FUN_002fa458");
    s32 IsPedInVehicle(void* ped) __asm__("FUN_00219d50");
    void SetPedState(void* ped, s32 obj) __asm__("FUN_00219340");
    void FUN_002fcc80(void* out, void* veh, s32 comp);
    void CStreaming_RequestModel(s32 model, s32 a, void* str) __asm__("FUN_003cb900");
    s32 FUN_00235760(void* ped, s32 a, s32 b);
    s32 CStreaming_HasModelLoaded(s32 model) __asm__("FUN_003cba78");
    void GrantAmmo(void* ped, s32 a, s32 b) __asm__("FUN_00200268");
    void CPed_GiveWeapon(void* ped, s32 a, s32 b, s32 c) __asm__("FUN_001ffe90");
    void SetModelIsDeletable(s32 model) __asm__("FUN_003cbeb8");
    void* CPopulation_AddPedInCar(void* veh, s32 a) __asm__("FUN_002b3ca0");
    void CPed_SetMyVehicle(void* ped, void* veh) __asm__("FUN_002195d8");
    void SetInVehicle(void* ped, s32 a) __asm__("FUN_00219cb8");
    void SetPedInCarAnims(void* ped, void* veh, s32 a) __asm__("FUN_0030aac8");
    void CPopulation_RemovePed(void* ped) __asm__("FUN_002b33a0");
    void FUN_002a9e70(void* ped, s32 crime, s32 a);
    void RemovePedFromVehicle(void* ped, s32 obj) __asm__("FUN_00219f08");
    void SetDead(void* ped) __asm__("FUN_0020a818");
    void CPed_SetDie(f32 a, f32 b, void* ped, s32 c, s32 d) __asm__("FUN_0020a3b8");
    void FUN_0023a320(void* ped, s32 a);
    f32 FUN_003f3410(void* self);
    void CWorld_Remove(void* ent, s32 a) __asm__("FUN_0018fa50");
    u32 FUN_0047ede8(void* pool, void* ptr);
    s32 FUN_003ea008(void* ptr);
    s32 CAutomobile_GetNumPassengers(void* self) __asm__("FUN_003f39f0");
    u32 FUN_003f4848(void* dmg);
    void* GetPad(s32 pad) __asm__("FUN_002852a8");
    s32 CPad_GetSteeringUpDown(void* pad) __asm__("FUN_00285460");
    s32 CPad_GetSteeringLeftRight(void* pad) __asm__("FUN_002852c0");
    s32 CPad_GetAccelerate(void* pad) __asm__("FUN_002861d0");
    s32 CPad_GetBrake(void* pad) __asm__("FUN_00286030");
    s32 FUN_00285518(void* pad);
    s32 CPad_GetLookRight(void* pad) __asm__("FUN_00285ab0");
    s32 CPad_GetLookLeft(void* pad) __asm__("FUN_00285940");
    s32 FUN_00285600(void* pad, s32 a);
    f32 PowF(f32 base, f32 exponent) __asm__("FUN_0044aa28");
    f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648");
    f32 GameCos(f32 a) __asm__("FUN_0044a0e0");
    f32 GameSin(f32 a) __asm__("FUN_0044a2d0");
    f32 FUN_0044a548(f32 a);
    f32 FUN_0044a448(f32 a);
    f32 GameCos(f32 a) __asm__("FUN_0044a0e0");
    f32 GameSin(f32 a) __asm__("FUN_0044a2d0");
    f32 Asin(f32 a) __asm__("FUN_0044a548");
    f32 Acos(f32 a) __asm__("FUN_0044a448");
    void SetFrictionMoveSpeed(void* phys, f32* v) __asm__("FUN_003562c0");
    void FUN_001aa8a0(CBox* a, const CVectorPad* b, const CVectorPad* c);
    void FUN_0031a1c0(f32 r, CColModel* a, CVectorPad* b);
    void CColSphere_Set(f32 r, void* a, void* b, s32 c, s32 d) __asm__("FUN_0031a1e0");
    void CWorld_ClearScanCodes(void) __asm__("FUN_001943b8");
    void* AnimatePedColModelSkinned(void* mi, void* clump) __asm__("FUN_00328fe8");
    s32 CCollision_ProcessColModels(CMatrix* a, CColModel* b, CEntity* ent, CColModel* col, void* out, s32 c, s32 d) __asm__("FUN_002b8ed0");
    u8 CPed_GetLocalDirectionOffset(void* ped, f32* dir) __asm__("FUN_001fbbf0");
    void CPed_InflictDamage(f32 dmg, void* ped, void* src, s32 type, s32 a, u8 b, s32 c) __asm__("FUN_001d7940");
    s32 CEntity_GetIsOnScreen(void* ent) __asm__("FUN_003c4318");
    void CParticle_AddParticle(f32 a, s32 b, f32* c, f32* d, s32 e, s32 f, s32 g, s32 h, s32 i) __asm__("FUN_001e9040");
    void FUN_0034ac70(void* phys, void* col, f32* out);
    void Audio_ReportCollision(f32 a, f32 b, void* mgr, void* v1, void* v2, s32 c, s32 d) __asm__("FUN_002fa7e0");
    void FUN_00120c40(void* atomic, void* cb);
    s32 CVisibilityPlugins_GetClumpAlpha(void* rwObj) __asm__("FUN_0036ed68");
    void CVisibilityPlugins_SetClumpAlpha(void* rwObj, s32 alpha) __asm__("FUN_0036ed60");
    s32 CWorld_ProcessLineOfSight(const CVectorPad* a, const CVectorPad* b, CColPoint* c, CEntity** d, s32 e, s32 f, s32 g, s32 h) __asm__("FUN_001908c0");
    void SetPedObjectiveWithTarget(void* ped, s32 obj, void* veh) __asm__("FUN_003bb670");
    s32 CWorld_ProcessVerticalLine(f32 z, f32* pos, void* a, void* b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 seeThrough, void* poly, s32 ignore) __asm__("FUN_001921a0");
    s32 CWaterLevel_GetWaterLevel(f32 x, f32 y, f32 z, f32* out, s32 a) __asm__("FUN_0026ee50");
    f32 CTimeCycle_GetParticleColour(f32 a, f32 b, void* c, s32 d, s32 e) __asm__("FUN_001ce738");
    void CParticle_AddParticleColor(f32 a, s32 b, f32* c, f32* d, s32 e, void* f, s32 g, s32 h, s32 i) __asm__("FUN_001e9078");
    void CPed_SetWantedLevelNoDrop(void* ped, s32 a) __asm__("FUN_002379e0");
    void CPed_Say(void* ped, s32 a) __asm__("FUN_00174a90");
    void CAnimManager_Alloc(void) __asm__("FUN_0046fe00");
    void* CAnimManager_AddAnimation(void* mgr, void* clump, s32 group, s32 anim) __asm__("FUN_00224fd0");
    void CPed_SetVehicleAnim(void* ped, void* anim) __asm__("FUN_00219418");
    void* CPed_GetVehicleAnim(void* ped) __asm__("FUN_00219438");
    void CAnimBlendAssociation_SetFinishCallback(void* anim, void* cb, void* ped) __asm__("FUN_0018ece8");
    void OnEnterCarTaskComplete(void* anim, void* ped) __asm__("FUN_002fd838");
    void OnPullOutTaskComplete(void* anim, void* ped) __asm__("FUN_002fd098");
    void DirectlyEnqueueSample(void* a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h) __asm__("FUN_002a9030");
    void FUN_003ef018(void* self, void* ped, void* target, void** out1, void** out2);
    void QuitEnteringCar(void* ped) __asm__("FUN_003021c0");
    void CCopPed_SetArrestPlayer(void* a, void* b) __asm__("FUN_00327478");
    void SetBeingDraggedFromCar(void* ped, void* veh, u16 door, s32 a) __asm__("FUN_00300818");
    s32 CPed_IsGangMember(void* ped) __asm__("FUN_0020c320");
    void NotifyTargetPedJacked(void* a, void* b) __asm__("FUN_00307550");
    s32 FUN_003ea5d0(void* self);
    s32 FUN_003efd00(void* self);
    void SetPedObjective(void* ped, s32 a) __asm__("FUN_003bb4e0");
    s32 CTheScripts_IsPlayerOnAMission(void) __asm__("FUN_00255da8");
    CAnimBlendAssociation* RpAnimBlendClumpGetFirstAssociation(void* clump, u32 tag) __asm__("FUN_00178828");
    CAnimBlendAssociation* RpAnimBlendGetNextAssociation(void* obj, u32 tag) __asm__("FUN_00178868");
    void CAnimManager_BlendAnimation(f32 blendDelta, void* mgr, void* clump, s32 group, s32 anim) __asm__("FUN_00225148");
    void FUN_001fde18(s32 a, void* ped);
    void SetMoveState(void* ped, s32 a) __asm__("FUN_001ef918");
    f32 NormaliseAngle(f32 ang) __asm__("FUN_00369178");
    void CPlaceable_SetHeading(f32 ang, void* ent) __asm__("FUN_003a60c8");
    void FUN_00356288(f32 x, f32 y, f32 z, void* phys);
    void CPed_SetFall(void* ped, s32 a, s32 b, s32 c) __asm__("FUN_002022f0");
    s32 CWorld_TestSphereAgainstWorld(f32 r, CVectorPad* pos, void* a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) __asm__("FUN_00197908");
    void CPlaceable_SetPosn(f32 x, f32 y, f32 z, void* ent) __asm__("FUN_00472688");
    void FUN_0027a2a8(void* ped);
    void RwFrameForAllObjects(void* frame, u32 cb, s32 data) __asm__("FUN_001b47a0");
    void FUN_00178038(void* obj);
    s32 CCamera_IsLookingForwardFirstPerson(CCamera* camera) __asm__("FUN_00377520");
    s32 CEntity_IsVisible(void* ent) __asm__("FUN_003c42c0");
    f32 CVisibilityPlugins_GetDistanceSquaredFromCamera(const CVectorPad* pos) __asm__("FUN_0036f130");
    void FUN_00177ac8(void* wake, const CVectorPad* pos, const CVectorPad* dir, const CVectorPad* side);
    void* CRopes_FindRopeById(void) __asm__("FUN_00225be8");
    u8 FUN_003952b8(void* mi, void* a, void* b);
    f32 CWorld_FindGroundZFor3DCoord(f32 x, f32 y, f32 z, void* out) __asm__("FUN_001967f8");
    s32 CPed_IsKnockedDown(CPed* ped) __asm__("FUN_002192e0");
    void FUN_00288440(void* pool);
    void FUN_003f3a28(s32 a, s32 b);
}

extern void* D_00491768[];
extern f32 D_004cd104;
extern f32 ms_fTimeStep __asm__("D_004CD110");
extern u8 D_00520d60[];
extern void* D_0048f548;
extern void* ms_pVehiclePool __asm__("D_00487A98");
extern s32 D_0048a980;
extern s32 D_0048a984;
extern u8* D_00489250;
extern u32 D_00711e90;
extern u32 D_00711e94;
extern u32 D_0048a194;
extern f32 D_0048a190;
extern f32 D_0048a184;
extern f32 D_0048a188;
extern f32 D_0048a18c;
extern u32 D_00711e98;
extern u32 D_00711e9c;
extern u32 D_00711ea0;
extern u32 D_0048a1a4;
extern f32 D_0048a198;
extern f32 D_0048a19c;
extern f32 D_0048a1a0;
extern u8 D_004cd128;
extern u8 D_004e4a64[];
extern u8 D_004e4a68[];
extern u8 D_004e49cc[];
extern u8 D_004E4A84;
extern u8 D_004E4A85;
extern s32 D_004cd150;
extern u8 D_004C2740[];
extern s32 ms_numModelInfos __asm__("D_004CD10C");
extern void** ms_modelInfoPtrs __asm__("D_00486518");
extern s32 CCarCtrl_NumLawEnforcerCars __asm__("D_0048A970");
extern f32 D_00711720;
extern f32 D_00711724;
extern f32 D_00711728;
extern f32 D_0048a1a8;
extern f32 D_0048A1D0;
extern f32 D_0048A1D4;
extern s32 D_0048a238;
extern s32 D_00488194;
extern u8 D_00711ec0[];
extern f32 D_00711eb0;
extern f32 D_00711eb4;
extern f32 D_00711eb8;
extern u8 D_00711f10[];
extern f32 D_0048a1ac;
extern f32 D_0048a1b0;
extern f32 D_0048a1b4;
extern f32 D_0048a1b8;
extern f32 D_0048a1bc;
extern f32 D_0048a1c0;
extern s32 D_00489f80;
extern u8 D_004e4ab0[];
extern u8 D_00520d60[];
extern u16 ms_nCurrentScanCode __asm__("D_00486468");
extern s32 D_00711ee4;
extern void* D_00711ee8;
extern CColModel gRotorColModel __asm__("D_00711EB0");
extern CColSphere gRotorColSphere __asm__("D_00711F10");
extern void* D_00486838;
extern u8 D_004cd124;
extern void* func_003EEE20;
extern void* PTR_LAB_004c28d0[];
extern void* PTR_LAB_004c28f0[];
extern void* D_0048f048;
extern u8 D_00514a90[];
extern f32 D_006f4ca0;
extern u8 D_006f44d0[];
extern void* D_00711EB0;

extern u8 DMAudio[] __asm__("D_00520D60");
extern void* gRadar __asm__("D_0048F548");
extern s32 CCarCtrl_NumAmbulancesOnDuty __asm__("D_0048A980");
extern s32 CCarCtrl_NumFiretrucksOnDuty __asm__("D_0048A984");

extern u32 bBraking __asm__("D_00711E90");
extern u32 bDriving __asm__("D_00711E94");
extern u32 bAlreadySkidding __asm__("D_0048A194");
extern f32 WS_ALREADY_SPINNING_LOSS __asm__("D_0048A190");
extern f32 fBurstTyreMod __asm__("D_0048A184");
extern f32 fBurstSpeedMax __asm__("D_0048A188");
extern f32 WS_TRAC_FRAC_LIMIT __asm__("D_0048A18C");
extern u32 bBikeBraking __asm__("D_00711E98");
extern u32 bBikeDriving __asm__("D_00711E9C");
extern u32 bBikeReversing __asm__("D_00711EA0");
extern u32 bBikeAlreadySkidding __asm__("D_0048A1A4");
extern f32 fBurstBikeTyreMod __asm__("D_0048A198");
extern f32 fBurstBikeSpeedMax __asm__("D_0048A19C");
extern f32 fTweakBikeWheelTurnForce __asm__("D_0048A1A0");
extern u8 PlayerInFocus __asm__("D_004CD128");
extern CPlayerInfo gPlayers[] __asm__("D_004E4910");

void CCarCtrl_UpdateCarCount(CVehicle* veh, bool bRemove) __asm__("FUN_0043c798");
f32 RandFloat01(void) __asm__("FUN_004080b8");
s32 AudioManager_CreateEntity(void* mgr, s32 type, void* ent) __asm__("FUN_002fa3f0");
void AudioManager_SetEntityStatus(void* mgr, s32 id, s32 status) __asm__("FUN_002fa430");
void Audio_DestroyEntity(void* mgr, s32 id) __asm__("FUN_002fa410");
void CVehicle_InitRadioStation(CVehicle* veh) __asm__("FUN_003f3790");
void CRadar_Alloc(void) __asm__("FUN_00471a48");
s32 CPool_GetIndex(CPool* pool, void* item) __asm__("FUN_00478928");
void CRadar_ClearBlipForEntity(void* radar, s32 type, s32 index) __asm__("FUN_001152e8");
void FreeMemory(void* ptr) __asm__("FUN_002bd1a8");
void CVehicle_DeleteFromPool(CVehicle* veh) __asm__("FUN_003e6910");
CPed* FindPlayerPed(void) __asm__("FUN_0024a430");
CVehicle* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
u32 GetRandomNumber(void) __asm__("FUN_00408058");
u32 FloatToInt(f32 value) __asm__("FUN_0030c984");
void CCarCtrl_SwitchVehicleToRealPhysics(CVehicle* veh) __asm__("FUN_0043b558");
void OccupantsReactToDamage(CVehicle* veh, CEntity* damagedBy) __asm__("FUN_003ef910");
s32 CVehicle_IsOpenTopCar(CVehicle* veh) __asm__("FUN_003efd00");
void DMAudio_PlayOneShot(f32 volume, f32 unk, void* audioMgr, s32 audioEntityId, u16 soundId) __asm__("FUN_002fa458");

extern "C" {

#ifdef NON_MATCHING
} // extern "C"
CVehicle::CVehicle(u8 CreatedBy) : CPhysical() {
    m_pUnk170 = NULL;
    m_pUnk174 = NULL;
    m_vtable = D_00491768;
    AutoPilot.Init();
    m_nCurrentGear = 1;
    m_nUnk2BE = 0xFF;
    m_fWheelSpin = 0.0f;
    m_fChangeGearTime = 0.0f;
    m_nUnk2AC = 0;
    m_nCarHornPattern = 0;
    m_nUnk2BD = 0;
    m_pUnk2CC = NULL;
    m_nUnk35C = 0;
    m_vecUnk370.x = 0.0f;
    m_vecUnk370.z = 0.0f;
    m_vecUnk370.y = 0.0f;
    m_nFlags260 &= ~0x0020000000000000ULL;
    m_nVehicleCreatedBy = CreatedBy;
    m_fSteerInput = 0.0f;
    m_nRouteSeed = 0;
    m_nUnk360 = 0;
    m_nFlags268 &= 0xffffffffc060f7feULL;
    m_nFlags = (m_nFlags & 0xfffffffffffffff1ULL) | 4ULL;
    m_nFlags260 &= 0xfffff0ffffffffffULL;
    CCarCtrl_UpdateCarCount(this, false);
    m_fHealth = 1000.0f;
    m_nFlags260 |= 0x0000900000000000ULL;
    m_nMaxPassengers = 8;
    m_fMaxHealth = 1000.0f;
    m_pDriver = NULL;
    m_nNumGettingIn = 0;
    m_nGettingInDoorFlags = 0;
    m_nDoorOpenFlags = 0;
    for (s32 i = 0; i < (s32)m_nMaxPassengers; i++) {
        m_apPassengers[i] = NULL;
    }
    m_nGettingInFlags = -1;
    m_nFlags2C0 &= 0xfffffffffffcffffULL;
    m_nBombTimer = 0;
    m_pBlowUpEntity = NULL;
    m_nTimeOfDeath = 0;
    m_pCarFire = NULL;
    m_nGunFiringTime = 0;
    m_nTimeBlocked = 0;
    m_nUnk270 = 0;
    m_nCarHornTimer = 0;
    m_pad2C0 = 0;
    m_nCarHornDelay = 0;
    m_nFlags260 = (m_nFlags260 & 0x402f9fffffffffffULL) | 0x4000000000000000ULL;
    m_nFlags268 &= 0xffffffffffdf8003ULL;
    f32 random = RandFloat01();
    m_fMapObjectHeightAhead = 0.0f;
    m_fEngineEnergy = 0.0f;
    m_nUnk220 = 0;
    m_pad2C4 = 0;
    m_nUnk2C8 = 0;
    m_nSetPieceExtendedRangeTime = 0;
    m_nAlarmState = 0;
    m_bGarageTurnedLightsOff = 0;
    m_nUnk2A4 = 0;
    m_pLastDamageEntity = NULL;
    m_fMapObjectHeightBehind = 0.0f;
    m_nFlags260 &= 0xfff0ffffffffffffULL;
    m_nFlags268 &= 0xffffffffffbe7ffdULL;
    if (random < 0.0f) {
        m_nFlags268 |= 0x8000ULL;
    }
    m_nDoorLock = CARLOCK_UNLOCKED;
    m_nLastWeaponDamaged = -1;
    m_audioEntityId = AudioManager_CreateEntity(DMAudio, 0, this);
    if (m_audioEntityId >= 0) {
        AudioManager_SetEntityStatus(DMAudio, m_audioEntityId, 1);
    }
    CVehicle_InitRadioStation(this);
    m_pCurGroundEntity = NULL;
    m_nUnk2BB = 0;
    m_nUnk2BC = 0;
    m_nComedyControlState = 0;
    m_fUnk300 = 0.0f;
    m_fUnk340 = 0.0f;
    AutoPilot.m_nCarMission = MISSION_NONE;
    AutoPilot.m_nTempAction = TEMPACT_NONE;
    AutoPilot.m_nFlags &= 0xffffffffffebffffULL;
    AutoPilot.m_nAntiReverseTimer = CTimer::m_snTimeInMilliseconds;
    AutoPilot.SetSwitchDistance(20);
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e5ff8);
extern "C" {
#endif

#ifdef NON_MATCHING
void CVehicle_DeleteOccupants(CVehicle* veh) __asm__("FUN_003e6660");
void CVehicle_DeleteOccupants(CVehicle* veh) {
    if (veh->m_pDriver != NULL) {
        typedef void (*DeleteFn)(CPed*);
        DeleteFn* vtable = static_cast<DeleteFn*>(veh->m_pDriver->m_vtable);
        vtable[0x54 / 4](veh->m_pDriver);
    }
    for (u16 i = 0; i < veh->m_nMaxPassengers; i++) {
        CPed* passenger = static_cast<CPed*>(FUN_003f3968(veh, i));
        if (passenger != NULL) {
            typedef void (*DeleteFn)(CPed*);
            DeleteFn* vtable = static_cast<DeleteFn*>(passenger->m_vtable);
            vtable[0x54 / 4](passenger);
        }
    }
}
#else
void FUN_003e6660(void* self) {
    u8* p = (u8*)self;
    if (*(void**)(p + 0x384) != 0) {
        typedef void (*Fn)(void*);
        u8* drv = *(u8**)(p + 0x384);
        (*(Fn**)(drv + 0x5c))[0x54 / 4](drv);
    }
    for (u16 i = 0; i < p[0x235]; i++) {
        if (FUN_003f3968(self, i) != 0) {
            typedef void (*Fn)(void*);
            u8* pas = (u8*)FUN_003f3968(self, i);
            (*(Fn**)(pas + 0x5c))[0x54 / 4](pas);
        }
    }
}
#endif

#ifdef NON_MATCHING
} // extern "C"
void CVehicle::Destroy(s32 inChrg) {
    m_vtable = D_00491768;
    m_nAlarmState = 0;
    if (m_audioEntityId >= 0) {
        Audio_DestroyEntity(DMAudio, m_audioEntityId);
        m_audioEntityId = -5;
    }
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    CRadar_ClearBlipForEntity(gRadar, 1, CPool_GetIndex(CPools::GetVehiclePool(), this));
    for (u16 i = 1; i < m_nMaxPassengers; i++) {
    }
    if (m_pUnk2CC != NULL) {
        FreeMemory(m_pUnk2CC);
    }
    if (m_pUnk170 != NULL) {
        FreeMemory(m_pUnk170);
    }
    if (m_pUnk174 != NULL) {
        FreeMemory(m_pUnk174);
    }
    if (m_pCarFire != NULL) {
        m_pCarFire->Extinguish();
    }
    CCarCtrl_UpdateCarCount(this, true);
    if (m_bIsAmbulanceOnDuty) {
        CCarCtrl_NumAmbulancesOnDuty--;
        m_bIsAmbulanceOnDuty = false;
    }
    if (m_bIsFireTruckOnDuty) {
        CCarCtrl_NumFiretrucksOnDuty--;
        m_bIsFireTruckOnDuty = false;
    }
    if (AutoPilot.m_pTargetCar != NULL) {
        AutoPilot.m_pTargetCar->CleanUpOldReference(reinterpret_cast<CEntity**>(&AutoPilot.m_pTargetCar));
    }
    CPhysical::Destroy(0);
    if (inChrg & 1) {
        CVehicle_DeleteFromPool(this);
    }
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e66f8);
extern "C" {
#endif

#ifdef NON_MATCHING
void* CVehicle_NewFromPool(void) __asm__("FUN_003e68e0");
void* CVehicle_NewFromPool(void) {
    return FUN_0047ed00(CPools::GetVehiclePool());
}
#else
void* FUN_003e68e0(void) {
    return FUN_0047ed00(ms_pVehiclePool);
}
#endif
__asm__(".balign 8\n");

} // extern "C"

INCLUDE_ASM("asm/nonmatchings/vehicle", func_003E6908);

extern "C" {

#ifdef NON_MATCHING
} // extern "C"
void CVehicle_DeleteFromPool(CVehicle* veh) {
    FUN_0047eda0(CPools::GetVehiclePool(), veh);
}
extern "C" {
#else
void FUN_003e6910(void* ptr) {
    FUN_0047eda0(ms_pVehiclePool, ptr);
}
#endif

#ifdef NON_MATCHING
} // extern "C"
s32 CVehicle::GetVehicleAppearance(void) {
    u32 modelFlags = static_cast<tHandlingData*>(m_pHandlingData)->m_nModelFlags;
    if (modelFlags & 0x1000000) {
        return 2;
    }
    if (modelFlags & 0x2000000) {
        return 3;
    }
    if (modelFlags & 0x4000000) {
        return 5;
    }
    if (modelFlags & 0x8000000) {
        return 4;
    }
    return 1;
}

void CVehicle::SetModelIndex(u32 modelIndex) {
    CEntity::SetModelIndex(modelIndex);
    m_nVariationA = D_00489250[4];
    m_nVariationB = D_00489250[5];
    m_nMaxPassengers = FUN_00395868(modelIndex);
}
extern "C" {
#else
s32 FUN_003e6938(void* self) {
    u32 flags = *(u32*)(*(u8**)((u8*)self + 0x160) + 0xd0);
    if (flags & 0x1000000) return 2;
    if (flags & 0x2000000) return 3;
    if (flags & 0x4000000) return 5;
    if (flags & 0x8000000) return 4;
    return 1;
}

void FUN_003e6998(void* self, u32 modelIndex) {
    u8* p = (u8*)self;
    FUN_003c2730(self, modelIndex);
    p[0x22c] = D_00489250[4];
    p[0x22d] = D_00489250[5];
    p[0x235] = FUN_00395868(modelIndex);
}
#endif

#ifdef NON_MATCHING
} // extern "C"
bool CVehicle::CanBeDeleted(void) {
    if (m_nNumGettingIn != 0) {
        return false;
    }
    if (m_nDoorOpenFlags != 0) {
        return false;
    }
    if (m_pDriver != NULL) {
        CPed* driver = static_cast<CPed*>(m_pDriver);
        if (driver->CharCreatedBy == CPed::MISSION_CHAR) {
            return false;
        }
        if (driver->GetPedState() != CPed::PED_DRIVING && driver->GetPedState() != CPed::PED_DEAD) {
            return false;
        }
    }
    for (u16 i = 0; i < m_nMaxPassengers; i++) {
        if (GetPassenger(i) != NULL) {
            if (GetPassenger(i)->CharCreatedBy == CPed::MISSION_CHAR) {
                return false;
            }
            if (GetPassenger(i)->GetPedState() != CPed::PED_DRIVING &&
                GetPassenger(i)->GetPedState() != CPed::PED_DEAD) {
                return false;
            }
        }
        if (GetPassenger(i) != NULL) {
            if (GetPassenger(i)->GetPedState() != CPed::PED_DRIVING &&
                GetPassenger(i)->GetPedState() != CPed::PED_DEAD) {
                return false;
            }
        }
    }
    switch (m_nVehicleCreatedBy) {
    case MISSION_VEHICLE:
    case PERMANENT_VEHICLE:
        return false;
    default:
        return true;
    }
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e69f0);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
f32 CVehicle::ProcessWheelRotation(f32 radius, s32 state, const CVectorPad& fwd, const CVectorPad& speed) {
    f32 angularVelocity;
    switch (state) {
    case WHEEL_STATE_SPINNING:
        angularVelocity = -1.1f;
        break;
    case WHEEL_STATE_FIXED:
        angularVelocity = 0.0f;
        break;
    default:
        angularVelocity = -DotProduct(fwd, speed) / radius;
        break;
    }
    return angularVelocity * CTimer::GetTimeStep();
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e6b68);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
s32 CVehicle::TestAndClearFlag26(void) {
    if ((m_nFlags268 & 0x04000000ULL) != 0) {
        m_nFlags268 &= ~0x04000000ULL;
        return 1;
    }
    return 0;
}
extern "C" {
#else
s32 FUN_003e6be8(void* self) {
    u8* p = (u8*)self;
    if ((*(u64*)(p + 0x268) & 0x04000000ULL) != 0) {
        *(u64*)(p + 0x268) &= ~0x04000000ULL;
        return 1;
    }
    return 0;
}
#endif

} // extern "C"

extern "C" {

#ifdef NON_MATCHING
} // extern "C"
void CVehicle::ProcessWheel(f32 thrust, f32 brake, f32 adhesion,
                            const CVectorPad& wheelFwd, const CVectorPad& wheelRight,
                            const CVectorPad& wheelContactSpeed, const CVectorPad& wheelContactPoint,
                            s32 wheelsOnGround, s8 wheelId, f32* wheelSpeed,
                            s32* wheelState, s16 wheelStatus) {
    f32 fwd = 0.0f;
    f32 right = 0.0f;
    f32 contactSpeedFwd = DotProduct(wheelContactSpeed, wheelFwd);

    bBraking = (brake != 0.0f) ? 1 : 0;
    bDriving = bBraking ? 0 : ((thrust != 0.0f) ? 1 : 0);
    adhesion *= CTimer::GetTimeStep();

    tHandlingData* handling = static_cast<tHandlingData*>(m_pHandlingData);
    if (*wheelState != WHEEL_STATE_NORMAL) {
        bAlreadySkidding = 1;
        adhesion *= handling->m_fTractionLoss;
        if (*wheelState == WHEEL_STATE_SPINNING) {
            if (m_nEntityStatus == STATUS_PLAYER || m_nEntityStatus == STATUS_PLAYER_REMOTE) {
                f32 gasPedal = m_fGasPedal;
                if (gasPedal < 0.0f) {
                    gasPedal = -gasPedal;
                }
                adhesion *= 1.0f - gasPedal * WS_ALREADY_SPINNING_LOSS;
            }
        }
    }
    *wheelState = WHEEL_STATE_NORMAL;

    f32 contactSpeedRight = DotProduct(wheelContactSpeed, wheelRight);
    if (contactSpeedRight != 0.0f) {
        right = -contactSpeedRight / (f32)wheelsOnGround;
        if (wheelStatus == WHEEL_STATUS_BURST) {
            f32 fwdspeed = (fBurstSpeedMax < contactSpeedFwd) ? fBurstSpeedMax : contactSpeedFwd;
            f32 random = RandFloat01();
            right += fwdspeed * (-fBurstTyreMod + (fBurstTyreMod - (-fBurstTyreMod)) * random);
        }
    }

    if (bDriving == 0) {
        if (contactSpeedFwd == 0.0f) {
            fwd = 0.0f;
        } else {
            fwd = -contactSpeedFwd / (f32)wheelsOnGround;
            if (bBraking == 0) {
                f32 gasPedal = m_fGasPedal;
                if (gasPedal < 0.0f) {
                    gasPedal = -gasPedal;
                }
                if (gasPedal < 0.01f) {
                    s32 vtype = m_vehType;
                    if (vtype == 6 || vtype == 8) {
                        brake = 0.54f / (handling->m_fMass + 200.0f);
                    } else if (vtype == 5) {
                        brake = 0.0f;
                    } else {
                        if (handling->m_fMass < 500.0f) {
                            brake = 0.09f;
                        } else {
                            brake = 0.9f;
                            if (m_nModelIndex == (s16)0xFC51) {
                                brake = 0.18f;
                            }
                        }
                        brake /= handling->m_fMass;
                    }
                }
            }
            if (adhesion < brake) {
                f32 afwd = (contactSpeedFwd < 0.0f) ? -contactSpeedFwd : contactSpeedFwd;
                if (0.005f < afwd) {
                    *wheelState = WHEEL_STATE_FIXED;
                }
            } else {
                if (0.0f < fwd) {
                    if (brake < fwd) {
                        fwd = brake;
                    }
                } else {
                    if (fwd < -brake) {
                        fwd = -brake;
                    }
                }
            }
        }
    } else {
        fwd = thrust;
        if (0.0f < right) {
            if (adhesion < right) {
                right = adhesion;
            }
        } else if (right < -adhesion) {
            right = -adhesion;
        }
    }

    f32 speedSq = fwd * fwd + right * right;
    if (adhesion * adhesion < speedSq) {
        if (*wheelState != WHEEL_STATE_FIXED) {
            f32 tractionLimit = WS_TRAC_FRAC_LIMIT;
            if (0.15f < contactSpeedFwd && (wheelId == 0 || wheelId == 2)) {
                tractionLimit = WS_TRAC_FRAC_LIMIT + WS_TRAC_FRAC_LIMIT;
            }
            s32 state = WHEEL_STATE_SKIDDING;
            f32 afwd = (fwd < 0.0f) ? -fwd : fwd;
            if (bDriving != 0 && afwd > tractionLimit * adhesion) {
                state = WHEEL_STATE_SPINNING;
            }
            *wheelState = state;
        }
        f32 mult = handling->m_fTractionLoss;
        if (bAlreadySkidding == 0) {
            if (*wheelState == WHEEL_STATE_SPINNING) {
                if (m_nEntityStatus == STATUS_PLAYER || m_nEntityStatus == STATUS_PLAYER_REMOTE) {
                    f32 gasPedal = m_fGasPedal;
                    if (gasPedal < 0.0f) {
                        gasPedal = -gasPedal;
                    }
                    mult *= 1.0f - gasPedal * WS_ALREADY_SPINNING_LOSS;
                }
            }
        } else {
            mult = 1.0f;
        }
        f32 scale = (adhesion / CVectorSqrt(speedSq)) * mult;
        right *= scale;
        fwd *= scale;
    }

    if (fwd == 0.0f && right == 0.0f) {
        return;
    }

    f32 vx = right * wheelRight.x + fwd * wheelFwd.x;
    f32 vy = right * wheelRight.y + fwd * wheelFwd.y;
    f32 vz = right * wheelRight.z + fwd * wheelFwd.z;
    f32 vx2 = vx;
    f32 vy2 = vy;
    f32 vz2 = vz;
    f32 bias = handling->m_fSuspensionAntidiveMultiplier;
    s32 hasBias = 0;
    if (0.0f < bias) {
        if (bBraking != 0 || bDriving != 0) {
            if (bBraking == 0) {
                bias *= 0.5f;
            }
            vx2 -= fwd * bias * wheelFwd.x;
            vy2 -= fwd * bias * wheelFwd.y;
            vz2 -= fwd * bias * wheelFwd.z;
            hasBias = 1;
        }
    }

    f32 len1 = CVectorSqrt(vx * vx + vy * vy + vz * vz);
    f32 len2 = hasBias ? CVectorSqrt(vx2 * vx2 + vy2 * vy2 + vz2 * vz2) : len1;
    if (len1 <= 0.0f) {
        vx = 1.0f;
    } else {
        f32 inv = 1.0f / len1;
        vx *= inv;
        vy *= inv;
        vz *= inv;
    }
    if (hasBias) {
        if (len2 <= 0.0f) {
            vx2 = 1.0f;
        } else {
            f32 inv = 1.0f / len2;
            vx2 *= inv;
            vy2 *= inv;
            vz2 *= inv;
        }
    } else {
        vx2 = vx;
        vy2 = vy;
        vz2 = vz;
    }

    CVectorPad& com = CentreOfMass();
    f32 rx = wheelContactPoint.x - (m_matrix.right.x * com.x + m_matrix.up.x * com.y + m_matrix.at.x * com.z);
    f32 ry = wheelContactPoint.y - (m_matrix.right.y * com.x + m_matrix.up.y * com.y + m_matrix.at.y * com.z);
    f32 rz = wheelContactPoint.z - (m_matrix.right.z * com.x + m_matrix.up.z * com.y + m_matrix.at.z * com.z);
    f32 cx = ry * vz2 - rz * vy2;
    f32 cy = -rx * vz2 + rz * vx2;
    f32 cz = rx * vy2 - ry * vx2;
    f32 imp1 = len1 * m_fMass;
    f32 imp2 = len2 * (1.0f / (1.0f / m_fMass + (cx * cx + cy * cy + cz * cz) / m_fTurnMass));

    ApplyMoveForce(imp1 * vx, imp1 * vy, imp1 * vz);
    ApplyTurnForce(imp2 * vx2, imp2 * vy2, imp2 * vz2,
                   wheelContactPoint.x, wheelContactPoint.y, wheelContactPoint.z);
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e6c18);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CVehicle::ProcessBikeWheel(f32 thrust, f32 brake, f32 adhesion, f32 destabTraction,
                                const CVectorPad& wheelFwd, const CVectorPad& wheelRight,
                                const CVectorPad& wheelContactSpeed, const CVectorPad& wheelContactPoint,
                                s32 wheelsOnGround, s8 wheelId, f32* wheelSpeed,
                                s32* wheelState, s32 special, s16 wheelStatus) {
    f32 fwd = 0.0f;
    f32 right = 0.0f;
    f32 contactSpeedFwd = DotProduct(wheelContactSpeed, wheelFwd);

    u32 braking = (brake != 0.0f) ? 1 : 0;
    bBikeBraking = braking;
    if (braking == 0) {
        bBikeDriving = (thrust != 0.0f) ? 1 : 0;
        bBikeReversing = (thrust < 0.0f) ? 1 : 0;
    } else {
        bBikeDriving = 0;
        bBikeReversing = 0;
    }
    if (*wheelState != WHEEL_STATE_NORMAL) {
        bBikeAlreadySkidding = 1;
    }
    *wheelState = WHEEL_STATE_NORMAL;

    adhesion *= CTimer::GetTimeStep();
    tHandlingData* handling = static_cast<tHandlingData*>(m_pHandlingData);
    if (bBikeAlreadySkidding != 0) {
        adhesion *= handling->m_fTractionLoss;
    }

    f32 contactSpeedRight = (special == 2 || special == 3)
        ? 0.0f : DotProduct(wheelContactSpeed, wheelRight);
    if (contactSpeedRight != 0.0f) {
        right = -contactSpeedRight / (f32)wheelsOnGround;
        if (wheelStatus == WHEEL_STATUS_BURST) {
            f32 fwdspeed = (fBurstBikeSpeedMax < contactSpeedFwd) ? fBurstBikeSpeedMax : contactSpeedFwd;
            f32 random = RandFloat01();
            right += fwdspeed * (-fBurstBikeTyreMod + (fBurstBikeTyreMod - (-fBurstBikeTyreMod)) * random);
        }
    }

    if (bBikeDriving == 0) {
        if (contactSpeedFwd != 0.0f) {
            fwd = -contactSpeedFwd / (f32)wheelsOnGround;
            if (bBikeBraking == 0) {
                f32 gasPedal = m_fGasPedal;
                if (gasPedal < 0.0f) {
                    gasPedal = -gasPedal;
                }
                if (gasPedal < 0.01f) {
                    if (m_vehType == 6 || m_vehType == 8) {
                        brake = 0.54f / (handling->m_fMass + 200.0f);
                    } else {
                        if (handling->m_fMass < 500.0f || m_nModelIndex == (s16)0xFC51) {
                            brake = 0.18f;
                        } else {
                            brake = 0.9f;
                        }
                        brake /= handling->m_fMass;
                    }
                }
            }
            if (adhesion < brake) {
                f32 acontactFwd = (contactSpeedFwd < 0.0f) ? -contactSpeedFwd : contactSpeedFwd;
                if (0.005f < acontactFwd) {
                    *wheelState = WHEEL_STATE_FIXED;
                }
            } else {
                if (0.0f < fwd) {
                    if (brake < fwd) {
                        fwd = brake;
                    }
                } else {
                    if (fwd < -brake) {
                        fwd = -brake;
                    }
                }
            }
        }
    } else {
        fwd = thrust;
        if (0.0f < right) {
            if (adhesion < right) {
                right = adhesion;
            }
        } else if (right < -adhesion) {
            right = -adhesion;
        }
    }

    f32 speedSq = fwd * fwd + right * right;
    if (adhesion * adhesion < speedSq) {
        if (*wheelState != WHEEL_STATE_FIXED) {
            *wheelState = (bBikeDriving != 0 && contactSpeedFwd < 0.2f)
                ? WHEEL_STATE_SPINNING : WHEEL_STATE_SKIDDING;
        }
        f32 tractionLoss = (bBikeAlreadySkidding != 0) ? 1.0f : handling->m_fTractionLoss;
        f32 scale = (adhesion / CVectorSqrt(speedSq)) * tractionLoss;
        right *= scale;
        fwd *= scale;
        if (destabTraction < 1.0f) {
            right *= destabTraction;
        }
    } else if (destabTraction < 1.0f) {
        if (bBikeAlreadySkidding == 0) {
            destabTraction *= handling->m_fTractionLoss;
        }
        if (adhesion * adhesion * destabTraction * destabTraction < speedSq) {
            right *= (adhesion * destabTraction) / CVectorSqrt(speedSq);
        }
    }

    if (fwd == 0.0f && right == 0.0f) {
        return;
    }

    f32 vx = right * wheelRight.x + fwd * wheelFwd.x;
    f32 vy = right * wheelRight.y + fwd * wheelFwd.y;
    f32 vz = right * wheelRight.z + fwd * wheelFwd.z;
    f32 velocitySq = vx * vx + vy * vy + vz * vz;
    f32 nx = 1.0f;
    f32 ny = vy;
    f32 nz = vz;
    if (velocitySq > 0.0f) {
        f32 inv = 1.0f / CVectorSqrt(velocitySq);
        nx = vx * inv;
        ny = vy * inv;
        nz = vz * inv;
    }
    f32 cx = wheelContactPoint.y * nz - wheelContactPoint.z * ny;
    f32 cy = -wheelContactPoint.x * nz + wheelContactPoint.z * nx;
    f32 cz = wheelContactPoint.x * ny - wheelContactPoint.y * nx;
    f32 len = CVectorSqrt(velocitySq);
    f32 imp1 = len * m_fMass;
    f32 imp2 = len * (1.0f / (1.0f / m_fMass + (cx * cx + cy * cy + cz * cz) / m_fTurnMass));
    ApplyMoveForce(imp1 * nx, imp1 * ny, imp1 * nz);
    f32 r0 = m_matrix.right.x, r1 = m_matrix.right.y, r2 = m_matrix.right.z;
    f32 px = wheelContactPoint.x, py = wheelContactPoint.y, pz = wheelContactPoint.z;
    f32 d1 = px * r0 + py * r1 + pz * r2;
    f32 d2 = px * m_matrix.up.x + py * m_matrix.up.y + pz * m_matrix.up.z;
    f32 d3 = imp2 * nx * r0 + imp2 * ny * r1 + imp2 * nz * r2;
    if (wheelId != 1 || (bBikeBraking == 0 && bBikeReversing == 0)) {
        ApplyTurnForce(fTweakBikeWheelTurnForce * (imp2 * nx - d3 * r0),
                       fTweakBikeWheelTurnForce * (imp2 * ny - d3 * r1),
                       fTweakBikeWheelTurnForce * (imp2 * nz - d3 * r2),
                       px - d1 * r0, py - d1 * r1, pz - d1 * r2);
    }
    ApplyTurnForce(d3 * r0, d3 * r1, d3 * r2,
                   d2 * m_matrix.up.x, d2 * m_matrix.up.y, d2 * m_matrix.up.z);
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e7618);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
s32 CVehicle::FindTyreNearestPoint(f32 x, f32 y) {
    f32 dx = x - m_matrix.pos.x;
    f32 dy = y - m_matrix.pos.y;
    f32 right = dx * m_matrix.right.x + dy * m_matrix.right.y;
    f32 fwd = dx * m_matrix.up.x + dy * m_matrix.up.y;
    if (m_vehType == 6 || m_vehType == 8) {
        return (fwd > 0.0f) ? 0 : 2;
    }
    if (fwd > 0.0f) {
        return (right <= 0.0f) ? 0 : 1;
    }
    return (right > 0.0f) ? 3 : 2;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e7ef8);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
bool CVehicle::CanBeDamagedBy(CEntity* damager, s32 weaponType, u8* out) {
    if (!m_bCanBeDamaged) {
        return false;
    }
    if (m_nEntityStatus != 0 &&
        (m_nPhysicalFlags & 0x0020000000000000ULL) != 0 &&
        damager != (CEntity*)FindPlayerPed() &&
        damager != (CEntity*)FindPlayerVehicle()) {
        return false;
    }
    if (FindPlayerPed() != NULL && damager == (CEntity*)FindPlayerPed()) {
        if (static_cast<CPed*>(FindPlayerPed())->m_attachedTo == (CEntity*)this) {
            return false;
        }
    }
    *out = 0;
    return true;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e7fc0);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CVehicle::InflictDamage(CEntity* damagedBy, s32 weaponType, f32 damage, const CVectorPad* pos) {
    if (!m_bCanBeDamaged) {
        return;
    }
    if (m_nEntityStatus == 0) {
        if (CStats::GetPercentageProgress() >= 100.0f) {
            damage *= 0.5f;
        }
    }
    if (m_nEntityStatus != 0 && m_bOnlyDamagedByPlayer &&
        damagedBy != (CEntity*)FindPlayerPed()) {
        if (damagedBy != (CEntity*)FindPlayerVehicle() || FindPlayerVehicle() == NULL) {
            return;
        }
    }
    if (10.0f < damage &&
        (damagedBy == (CEntity*)FindPlayerPed() || damagedBy == (CEntity*)FindPlayerVehicle())) {
        CPlayerInfo* player = &gPlayers[PlayerInFocus];
        player->m_nHavocLevel += 2;
        player->m_fMediaAttention += 1.0f;
        CStats::PropertyDamage += 5 + (GetRandomNumber() & 0xffff) % 0x14;
    }

    bool checkHealth = false;
    switch (weaponType) {
    case 0: case 1: case 2: case 3: case 4: case 5:
    case 6: case 7: case 8: case 9: case 10: case 11:
        if (m_bMeleeProof) {
            return;
        }
        break;
    case 12: case 17: case 18: case 32: case 44:
        if (m_bExplosionProof) {
            return;
        }
        checkHealth = true;
        break;
    case 19: case 20: case 21: case 22: case 23: case 24:
    case 25: case 26: case 27: case 28: case 29: case 30:
    case 31: case 34: case 35: case 37: case 45:
        if (m_bBulletProof) {
            return;
        }
        checkHealth = true;
        break;
    case 33:
        if (m_bFireProof) {
            return;
        }
        break;
    case 42:
        if (m_bCollisionProof) {
            return;
        }
        break;
    }
    if (checkHealth && m_nEntityStatus == 0 && m_fHealth < 250.0f) {
        return;
    }

    if (damagedBy != NULL && damagedBy->IsPed()) {
        if (m_vehType == 0 || m_vehType == 6) {
            s32 chance = 0;
            switch (weaponType) {
            case 0x13: chance = 10; break;
            case 0x14: chance = 0x40; break;
            case 0x15: case 0x17: case 0x22: case 0x25: chance = 0x19; break;
            case 0x18: case 0x19: case 0x1a: case 0x1b: case 0x2d: chance = 0xf; break;
            case 0x1c: case 0x1d:
                if (static_cast<CPed*>(damagedBy)->IsPlayer() == 0) {
                    chance = 0xf;
                }
                break;
            }
            s32 mod = (FindPlayerPed() == (CPed*)damagedBy) ? 0x7f : 0x13f;
            if (chance != 0 && !m_bTyresDontBurst) {
                if ((s32)(FUN_00443bc8(GetRandomNumber(), mod) & 0x7fffffff) < chance) {
                    if (m_vehType == 6 || m_vehType == 8) {
                        BurstTyre((u8)(FindTyreNearestPoint(pos->x, pos->y) + CAR_PIECE_WHEEL_LF), 0);
                    } else {
                        BurstTyre((u8)(FindTyreNearestPoint(pos->x, pos->y) + CAR_PIECE_WHEEL_LF), 0);
                    }
                }
            }
        }
    }

    f32 hp = m_fHealth;
    if (hp <= 0.0f) {
        return;
    }
    if (m_nVehicleCreatedBy == RANDOM_VEHICLE && m_pDriver != NULL) {
        u32 status = m_nEntityStatus;
        if ((status == STATUS_SIMPLE || status == STATUS_PHYSICS) &&
            AutoPilot.m_nCarMission == MISSION_CRUISE &&
            m_nRandomSeed < 35000) {
            CCarCtrl_SwitchVehicleToRealPhysics(this);
            AutoPilot.m_nDrivingStyle = 2;
            AutoPilot.m_nCruiseSpeed = (s8)(s32)(static_cast<tHandlingData*>(m_pHandlingData)->m_fMaxCruiseVelocity * 60.0f);
            m_nEntityStatus = STATUS_PHYSICS;
        }
    }
    m_nLastWeaponDamaged = (s8)weaponType;
    m_pLastDamageEntity = damagedBy;
    if (weaponType == 0x12 && damagedBy != NULL &&
        FindPlayerPed() != NULL && damagedBy == (CEntity*)FindPlayerPed() &&
        FindPlayerVehicle() != NULL && FindPlayerVehicle() == this &&
        FindPlayerVehicle()->m_nModelIndex == 0x113) {
        return;
    }

    hp = m_fHealth;
    if (damage < hp) {
        m_fHealth = hp - damage;
        OccupantsReactToDamage(this, damagedBy);
        if (hp >= 250.0f && m_fHealth < 250.0f && m_vehType == 0) {
            CAutomobile* car = static_cast<CAutomobile*>(this);
            car->m_damageManager.SetEngineStatus(ENGINE_STATUS_ON_FIRE);
            car->m_pSetOnFireEntity = damagedBy;
            if (damagedBy != NULL) {
                damagedBy->RegisterReference(&car->m_pSetOnFireEntity);
            }
        }
    } else {
        m_fHealth = 0.0f;
        if (weaponType == 0x2c || weaponType == 0x20 || weaponType == 0x12 ||
            weaponType == 0xc || weaponType == 0x11 || weaponType == 0xf) {
            u16 r = (u16)GetRandomNumber();
            m_pBlowUpEntity = damagedBy;
            m_nBombTimer = (s16)((r & 0x7ff) + 1000);
            if (damagedBy != NULL) {
                damagedBy->RegisterReference(&m_pBlowUpEntity);
            }
        } else {
            typedef void (*BlowUpCarFn)(CVehicle*, CEntity*, s32);
            ((BlowUpCarFn)((void**)m_vtable)[0xA8 / 4])(this, damagedBy, 0);
        }
    }
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e80a0);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CVehicle::ProcessDelayedExplosion() {
    if (m_nBombTimer == 0) {
        return;
    }
    u16 prev = (u16)m_nBombTimer;
    u32 dec = FloatToInt(CTimer::GetTimeStep() * 16.666668f);
    if (dec < prev) {
        m_nBombTimer = (s16)(prev - (u16)dec);
    } else {
        m_nBombTimer = 0;
    }
    if (m_vehType == 0 && static_cast<CAutomobile*>(this)->m_nBombType == 4) {
        if (((u16)m_nBombTimer & 0xfe00) != (prev & 0xfe00)) {
            DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, m_audioEntityId, 0x1d);
        }
    }
    if (m_nBombTimer == 0) {
        typedef void (*BlowUpCarFn)(CVehicle*, CEntity*, s32);
        ((BlowUpCarFn)((void**)m_vtable)[0xA8 / 4])(this, m_pBlowUpEntity, 0);
    }
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e86d0);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
bool CVehicle::AddPassenger(CPed* passenger) {
    if (m_vehType == 6 || m_vehType == 8) {
        f32 force = passenger->m_fMass * -0.02f;
        ApplyTurnForce(force * m_matrix.at.x, force * m_matrix.at.y, force * m_matrix.at.z,
                       m_matrix.up.x * -0.1f, m_matrix.up.y * -0.1f, m_matrix.up.z * -0.1f);
    } else {
        ApplyTurnForce(0.0f, 0.0f, passenger->m_fMass * -0.2f,
                       passenger->m_matrix.pos.x - m_matrix.pos.x,
                       passenger->m_matrix.pos.y - m_matrix.pos.y, 0.0f);
    }
    for (s32 i = 0; i < (s32)m_nMaxPassengers; i++) {
        if (GetPassenger(i) == NULL) {
            SetPassenger(i, passenger);
            return true;
        }
    }
    return false;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e87c0);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
bool CVehicle::AddPassenger(CPed* passenger, u8 seat) {
    if (m_bIsBus) {
        return AddPassenger(passenger);
    }
    if (m_vehType == 6 || m_vehType == 8) {
        f32 force = passenger->m_fMass * -0.02f;
        ApplyTurnForce(force * m_matrix.at.x, force * m_matrix.at.y, force * m_matrix.at.z,
                       m_matrix.up.x * -0.1f, m_matrix.up.y * -0.1f, m_matrix.up.z * -0.1f);
    } else {
        ApplyTurnForce(0.0f, 0.0f, passenger->m_fMass * -0.2f,
                       passenger->m_matrix.pos.x - m_matrix.pos.x,
                       passenger->m_matrix.pos.y - m_matrix.pos.y, 0.0f);
    }
    if (seat < m_nMaxPassengers && GetPassenger(seat) == NULL) {
        SetPassenger(seat, passenger);
        return true;
    }
    return false;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e8930);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CVehicle::RemovePassenger(CPed* passenger) {
    s32 seat = 0;
    bool found = false;
    if (m_vehType == 3) {
        for (; seat < 8; seat++) {
            if (GetPassenger(seat) == passenger) {
                if (passenger->IsInVehicle() != 0) {
                    passenger->SetPedState(1);
                }
                found = true;
                break;
            }
        }
    } else {
        for (; seat < (s32)m_nMaxPassengers; seat++) {
            if (GetPassenger(seat) == passenger) {
                if (passenger->IsInVehicle() != 0) {
                    passenger->SetPedState(1);
                }
                s32 component = -1;
                if (seat == 0) {
                    component = 8;
                } else if (seat == 1) {
                    component = 11;
                } else if (seat == 2) {
                    component = 9;
                }
                if (component != -1) {
                    u32 doorInfo[4];
                    FUN_002fcc80(doorInfo, this, component);
                    u8 doorFlag = (u8)doorInfo[2];
                    m_nGettingInDoorFlags &= ~doorFlag;
                    m_nDoorOpenFlags &= ~doorFlag;
                }
                found = true;
                break;
            }
        }
    }
    if (found) {
        SetPassenger(seat, NULL);
    }
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e8ab8);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CVehicle::SetDriverWithFreebies(CPed* driver) {
    m_nFlags268 &= ~2ULL;
    m_nFlags260 &= ~0x0040000000000000ULL;
    SetDriver(driver);
    if (driver == NULL) {
        return;
    }
    if (m_bFreebies && driver == FindPlayerPed()) {
        s16 model = m_nModelIndex;
        m_bFreebies = false;
        switch (model) {
        case 0xcf: // Police
            CStreaming_RequestModel(0x15d, 1, D_004C2740);
            m_bFreebies = true;
            break;
        case -1000: // Caddy
            if (driver->IsPlayer() == 0 ||
                static_cast<CPlayerPed*>(driver)->DoesPlayerWantNewWeapon(3, true) != 0) {
                CStreaming_RequestModel(0x14d, 1, D_004C2740);
            }
            break;
        case -0x3bf:
        case 0xb7:
        case 0xe2:
            gPlayers[PlayerInFocus].m_nMoney += 12;
            break;
        case 0xe3: { // Ambulance
            CPed* player = FindPlayerPed();
            f32 health = FindPlayerPed()->m_fHealth + 20.0f;
            if (health > (f32)D_004E4A84) {
                health = (f32)D_004E4A84;
            }
            player->m_fHealth = (f32)((s32)health & 0xff);
            break;
        }
        case 0xea: { // Enforcer
            f32 armour = driver->m_fArmour;
            f32 maxArmour = (f32)D_004E4A85;
            if (armour < maxArmour) {
                armour = maxArmour;
            }
            driver->m_fArmour = (f32)((s32)armour & 0xff);
            break;
        }
        }
    }
    if (m_vehType == 6 || m_vehType == 8) {
        f32 force = driver->m_fMass * -0.02f;
        ApplyMoveForce(force * m_matrix.at.x, force * m_matrix.at.y, force * m_matrix.at.z);
    } else {
        ApplyTurnForce(0.0f, 0.0f, driver->m_fMass * -0.02f,
                       driver->m_matrix.pos.x - m_matrix.pos.x,
                       driver->m_matrix.pos.y - m_matrix.pos.y, 0.0f);
    }
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e8c40);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CVehicle::RemoveDriver() {
    m_nGettingInFlags = -1;
    m_nEntityStatus = STATUS_ABANDONED;
    CPed* driver = m_pDriver;
    if (driver == FindPlayerPed()) {
        s16 model = m_nModelIndex;
        if (model == 0xcf && CStreaming_HasModelLoaded(0x15d) != 0) {
            if (m_bFreebies) {
                if (static_cast<CPlayerPed*>(driver)->DoesPlayerWantNewWeapon(0x15, true) == 0) {
                    GrantAmmo(driver, 0x15, 5);
                } else {
                    CPed_GiveWeapon(driver, 0x15, 5, 1);
                }
                m_bFreebies = false;
            }
            SetModelIsDeletable(0x15d);
        } else if (model == -1000 && CStreaming_HasModelLoaded(0x14d) != 0) {
            if (static_cast<CPlayerPed*>(driver)->DoesPlayerWantNewWeapon(3, true) != 0) {
                CPed_GiveWeapon(driver, 3, 1, 1);
            }
            SetModelIsDeletable(0x14d);
        }
    }
    if (driver->IsInVehicle() != 0) {
        driver->SetPedState(1);
    }
    u32 doorInfo[4];
    FUN_002fcc80(doorInfo, this, 10);
    u8 doorFlag = (u8)doorInfo[2];
    m_nGettingInDoorFlags &= ~doorFlag;
    m_nDoorOpenFlags &= ~doorFlag;
    SetDriver(NULL);
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e8f50);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
CPed* CVehicle::SetUpDriver() {
    CPed* driver = m_pDriver;
    if (driver == NULL && m_nVehicleCreatedBy == RANDOM_VEHICLE) {
        CPed* ped = static_cast<CPed*>(CPopulation_AddPedInCar(this, 1));
        ped->SetMyVehicle(this);
        ped->SetInVehicle(1);
        ped->SetPedState(CPed::PED_DRIVING);
        SetPedInCarAnims(ped, this, 1);
        SetDriver(ped);
        if (m_bIsBus) {
            m_pDriver->bRenderPedInCar = false;
        }
        return m_pDriver;
    }
    return driver;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e90e8);
extern "C" {
#endif

} // extern "C"

extern "C" {

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
CPed* CVehicle::SetupPassenger(s32 seat) {
    if (GetPassenger(seat) == NULL) {
        s16 model = m_nModelIndex;
        bool isTaxiOrLimo = (model == 0xe2 || model == 0xb7 ||
                             model == -0x3bf || model == -0x3a9 ||
                             model == 0xe4 || model == -0x3dd);
        if (isTaxiOrLimo && seat == 0) {
            SetPassenger(0, NULL);
        } else {
            CPed* ped = static_cast<CPed*>(CPopulation_AddPedInCar(this, 0));
            s16 pedModel = ped->m_nModelIndex;
            SetPassenger(seat, ped);
            ped->SetMyVehicle(this);
            ped->SetInVehicle(1);
            ped->SetPedState(CPed::PED_DRIVING);
            SetPedInCarAnims(ped, this, 0);
            s32 pedType = ped->m_nPedType;
            if (pedType == PEDTYPE_CIVMALE || pedType == PEDTYPE_CIVFEMALE) {
                if (m_pDriver != NULL && m_pDriver->m_nModelIndex == pedModel) {
                    SetPassenger(seat, NULL);
                    CPopulation_RemovePed(ped);
                } else {
                    for (s32 i = 0; i < seat; i++) {
                        CPed* other = GetPassenger(i);
                        if (other != NULL && GetPassenger(seat) != NULL) {
                            s32 otherType = other->m_nPedType;
                            if ((otherType == PEDTYPE_CIVMALE || otherType == PEDTYPE_CIVFEMALE) &&
                                other->m_nModelIndex == pedModel) {
                                SetPassenger(seat, NULL);
                                CPopulation_RemovePed(ped);
                            }
                        }
                    }
                }
            }
        }
        if (m_bIsBus) {
            if (GetPassenger(seat) != NULL) {
                GetPassenger(seat)->bRenderPedInCar = false;
            }
        }
    }
    return GetPassenger(seat);
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e91b0);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
bool CVehicle::IsPassenger(CPed* ped) {
    if (ped == NULL) {
        return false;
    }
    for (s32 i = 0; i < (s32)m_nMaxPassengers; i++) {
        if (GetPassenger(i) == ped) {
            return true;
        }
    }
    return false;
}

// Logic-verified against SLUS_215.90
bool CVehicle::IsPassenger(s32 modelIndex) {
    for (s32 i = 0; i < (s32)m_nMaxPassengers; i++) {
        if (GetPassenger(i) != NULL) {
            CPed* passenger = GetPassenger(i);
            if (passenger->m_nModelIndex == modelIndex) {
                return true;
            }
        }
    }
    return false;
}

// Logic-verified against SLUS_215.90
bool CVehicle::IsDriver(CPed* ped) {
    if (ped == NULL) {
        return false;
    }
    return ped == m_pDriver;
}
extern "C" {
#else
s32 FUN_003e9418(void* self, void* ped) {
    if (ped == 0) return 0;
    u8* pu = (u8*)self;
    for (s32 i = 0; i < (s32)pu[0x235]; i++) {
        if (FUN_003f3968(self, i) == ped) {
            return 1;
        }
    }
    return 0;
}

s32 FUN_003e9498(void* self, s32 modelIndex) {
    u8* pu = (u8*)self;
    for (s32 i = 0; i < (s32)pu[0x235]; i++) {
        if (FUN_003f3968(self, i) != 0) {
            u8* pas = (u8*)FUN_003f3968(self, i);
            if (*(s16*)(pas + 0x56) == modelIndex) {
                return 1;
            }
        }
    }
    return 0;
}

s32 FUN_003e9520(void* self, void* ped) {
    if (ped == 0) return 0;
    return ped == *(void**)((u8*)self + 0x384);
}
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
s32 CVehicle::IsDriver(s32 modelIndex) {
    if (m_pDriver != NULL) {
        if (m_pDriver->m_nModelIndex == modelIndex) {
            return 1;
        }
    }
    return 0;
}
extern "C" {
#else
s32 FUN_003e9540(void* self, s32 modelIndex) {
    void* drv = *(void**)((u8*)self + 0x384);
    if (drv != 0) {
        if (*(s16*)((u8*)drv + 0x56) == modelIndex) return 1;
    }
    return 0;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CVehicle::KillPedsInVehicle() {
    if (m_pDriver != NULL) {
        CDarkel::RegisterKillByPlayer(m_pDriver, 0x2c, 0);
        CPed* driver = m_pDriver;
        if (driver != NULL) {
            if (driver->m_nPedState == CPed::PED_DRIVING) {
                if (!driver->IsPlayer()) {
                    driver->FlagToDestroyWhenNextProcessed();
                } else {
                    RemovePedFromVehicle(driver, 0x39);
                    driver->m_bFlag51 = true;
                }
                SetDead(driver);
            } else {
                CPed_SetDie(4.0f, 0.0f, driver, 0x10, 0);
            }
        }
    }
    for (s32 i = 0; i < (s32)m_nMaxPassengers; i++) {
        if (GetPassenger(i) != NULL) {
            CDarkel::RegisterKillByPlayer(GetPassenger(i), 0x2c, 0);
            CPed* passenger = GetPassenger(i);
            if (passenger != NULL) {
                if (!passenger->IsPlayer()) {
                    passenger->FlagToDestroyWhenNextProcessed();
                } else {
                    RemovePedFromVehicle(passenger, 0x39);
                    passenger->m_bFlag51 = true;
                    FUN_0023a320(passenger, 0);
                }
                SetDead(passenger);
            }
        }
    }
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e9568);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
s32 CVehicle::HasAnyPassenger(void) {
    for (s32 i = 0; i < (s32)m_nMaxPassengers; i++) {
        if (GetPassenger(i) != NULL) {
            return 1;
        }
    }
    return 0;
}

s32 CVehicle::IsOpenTopVehicle(void) {
    switch (m_nModelIndex) {
        case -0x3e0:
        case -0x3a7:
        case -0x3a6:
        case 0xbf:
        case 0xc1:
        case 0xc2:
        case 0xcc:
        case 0xcf:
        case 0xdb:
        case 0xe3:
        case 0xea:
        case 0xf4:
        case 0x10c:
            return 1;
        default:
            return 0;
    }
}
extern "C" {
#else
s32 FUN_003e9700(void* self) {
    u8* pu = (u8*)self;
    for (s32 i = 0; i < (s32)pu[0x235]; i++) {
        if (FUN_003f3968(self, i) != 0) return 1;
    }
    return 0;
}
__asm__(".balign 8\n");

s32 FUN_003e9768(void* self) {
    s16 m = *(s16*)((u8*)self + 0x56);
    switch (m) {
        case -0x3e0:
        case -0x3a7:
        case -0x3a6:
        case 0xbf:
        case 0xc1:
        case 0xc2:
        case 0xcc:
        case 0xcf:
        case 0xdb:
        case 0xe3:
        case 0xea:
        case 0xf4:
        case 0x10c:
            return 1;
        default:
            return 0;
    }
}
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
bool CVehicle::IsVehicleAllowed() {
    switch (m_nModelIndex) {
        case 0xb7:
        case 0xe2:
        case 0xe3:
            return false;
        default:
            return true;
    }
}
extern "C" {
#else
s32 FUN_003e9840(void* self) {
    switch ((u32)*(s16*)((u8*)self + 0x56)) {
        case 0xb7:
        case 0xe2:
        case 0xe3:
            return 0;
        default:
            return 1;
    }
}
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
bool CVehicle::IsUpsideDown() {
    CVectorPad up = GetUp();
    return up.z <= -0.9f;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e9878);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
bool CVehicle::IsOnItsSide() {
    CVectorPad right = GetRight();
    if (right.z >= 0.8f || right.z <= -0.8f) {
        return true;
    }
    return false;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e98c8);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
bool CVehicle::CanPedOpenLocks(CPed* ped) {
    if (m_nDoorLock == CARLOCK_LOCKED ||
        m_nDoorLock == CARLOCK_LOCKED_INITIALLY ||
        m_nDoorLock == CARLOCK_LOCKED_PLAYER_INSIDE ||
        m_nDoorLock == 9) {
        return false;
    }
    if (IsPedPlayer(ped) != 0 && m_nDoorLock == CARLOCK_LOCKOUT_PLAYER_ONLY) {
        return false;
    }
    return true;
}
extern "C" {
#else
s32 FUN_003e9930(void* self, void* ped) {
    s32 doorLock = *(s32*)((u8*)self + 0x2a0);
    if (doorLock == 2 || doorLock == 5 || doorLock == 4 || doorLock == 9) {
        return 0;
    }
    if (IsPedPlayer(ped) != 0 && *(s32*)((u8*)self + 0x2a0) == 3) {
        return 0;
    }
    return 1;
}
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
bool CVehicle::CanDoorsBeDamaged() {
    return m_nDoorLock == CARLOCK_NOT_USED ||
           m_nDoorLock == CARLOCK_UNLOCKED ||
           m_nDoorLock == 9;
}
extern "C" {
#else
s32 FUN_003e99a8(void* self) {
    u32 doorLock = *(u32*)((u8*)self + 0x2a0);
    if (doorLock < 2 || doorLock == 9) {
        return 1;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
bool CVehicle::CanPedEnterCar() {
    CVectorPad up = GetUp();
    if (m_vehType != 6 && m_vehType != 8 && m_vehType != 2) {
        if (up.z <= 0.1f && -0.1f <= up.z) {
            return false;
        }
    }
    f32 moveSpeedSqr = m_vecFrictionMoveSpeed.MagnitudeSqr();
    f32 turnSpeedSqr = m_vecMoveSpeed.MagnitudeSqr();
    if (moveSpeedSqr <= 0.040000003f && turnSpeedSqr <= 0.040000003f) {
        return true;
    }
    return false;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e99d0);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
bool CVehicle::CanPedExitCar(bool jumpExit) {
    CVectorPad up = GetUp();
    tHandlingData* handling = static_cast<tHandlingData*>(m_pHandlingData);
    u32 flags = handling->m_nModelFlags;
    if ((flags & 0x02000000) != 0) {
        if (FUN_003f3410(this) > 2.0f) {
            return false;
        }
    } else if ((flags & 0x04000000) != 0) {
        if (FUN_003f3410(this) > 2.0f) {
            return false;
        }
    }
    CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
    if ((mi->m_nVehicleFlags & 0x40) != 0) {
        return m_vecFrictionMoveSpeed.MagnitudeSqr() < 0.01f;
    }
    if (m_vehType == 1) {
        return true;
    }
    if (up.z <= 0.1f && -0.1f <= up.z) {
        if (0.005f <= m_vecFrictionMoveSpeed.MagnitudeSqr()) {
            return false;
        }
        f32 ax = m_vecMoveSpeed.x < 0.0f ? -m_vecMoveSpeed.x : m_vecMoveSpeed.x;
        f32 ay = m_vecMoveSpeed.y < 0.0f ? -m_vecMoveSpeed.y : m_vecMoveSpeed.y;
        f32 az = m_vecMoveSpeed.z < 0.0f ? -m_vecMoveSpeed.z : m_vecMoveSpeed.z;
        if (0.03f <= ax || 0.03f <= ay || 0.03f <= az) {
            return false;
        }
        return true;
    }
    if (0.005f < m_vecFrictionMoveSpeed.MagnitudeSqr() && !jumpExit) {
        return false;
    }
    f32 ax = m_vecMoveSpeed.x < 0.0f ? -m_vecMoveSpeed.x : m_vecMoveSpeed.x;
    f32 ay = m_vecMoveSpeed.y < 0.0f ? -m_vecMoveSpeed.y : m_vecMoveSpeed.y;
    f32 az = m_vecMoveSpeed.z < 0.0f ? -m_vecMoveSpeed.z : m_vecMoveSpeed.z;
    if (0.03f < ax || 0.03f < ay || 0.03f < az) {
        return false;
    }
    return true;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e9ad8);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
bool CVehicle::CanPedJumpOutCarBase() {
    if (0.3f <= GetUp().z && FUN_003f3410(this) <= 15.0f) {
        if (m_bIsDrowning) {
            return true;
        }
        f32 speedSqr = m_vecFrictionMoveSpeed.MagnitudeSqr();
        if (0.1f <= speedSqr && speedSqr <= 0.5f) {
            return true;
        }
    }
    return false;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e9d68);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CVehicle_ProcessCarAlarm(CVehicle* pVehicle) __asm__("FUN_003e9e38");
void CVehicle_ProcessCarAlarm(CVehicle* pVehicle) {
    if (pVehicle->m_nAlarmState != 0 && pVehicle->m_nAlarmState != 0xffff) {
        if (pVehicle->m_nAlarmState < FloatToInt(ms_fTimeStep * 20.0f)) {
            pVehicle->m_nAlarmState = 0;
            pVehicle->m_nCarHornTimer = 0;
        } else {
            pVehicle->m_nAlarmState -= static_cast<u16>(FloatToInt(ms_fTimeStep * 20.0f));
        }
    }
}
extern "C" {
#else
void FUN_003e9e38(void* self) {
    u8* pu = (u8*)self;
    if (*(u16*)(pu + 0x22e) != 0 && *(u16*)(pu + 0x22e) != 0xffff) {
        if (*(u16*)(pu + 0x22e) < FloatToInt(ms_fTimeStep * 20.0f)) {
            *(u16*)(pu + 0x22e) = 0;
            *(u32*)(pu + 0x2b4) = 0;
        } else {
            *(u16*)(pu + 0x22e) -= (u16)FloatToInt(ms_fTimeStep * 20.0f);
        }
    }
}
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void DestroyVehicleAndDriverAndPassengers(CVehicle* pVehicle) {
    if (pVehicle->m_pDriver != NULL) {
        CDarkel::RegisterKillByPlayer(pVehicle->m_pDriver, 0x30, 0);
        pVehicle->m_pDriver->FlagToDestroyWhenNextProcessed();
    }
    for (s32 i = 0; i < (s32)pVehicle->m_nMaxPassengers; i++) {
        if (pVehicle->GetPassenger(i) != NULL) {
            CDarkel::RegisterKillByPlayer(pVehicle->GetPassenger(i), 0x30, 0);
            CPed* passenger = pVehicle->GetPassenger(i);
            if (passenger != NULL) {
                passenger->FlagToDestroyWhenNextProcessed();
            }
        }
    }
    CWorld_Remove(pVehicle, 1);
    if (pVehicle != NULL) {
        pVehicle->DestroyEntity(3);
    }
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e9ec8);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
bool IsVehiclePointerValid(CVehicle* pVehicle) {
    if (FUN_003ea008(pVehicle) == 0) {
        return false;
    }
    return pVehicle->m_vehType == 5 || pVehicle->m_pEntryInfoList != NULL;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003e9fb0);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
s32 IsVehicleInPool(CVehicle* pVehicle) __asm__("FUN_003ea008");
s32 IsVehicleInPool(CVehicle* pVehicle) {
    if (pVehicle == NULL) {
        return 0;
    }
    return FUN_0047ede8(ms_pVehiclePool, pVehicle) < 0x29;
}
extern "C" {
#else
s32 FUN_003ea008(void* ptr) {
    if (ptr == 0) return 0;
    return FUN_0047ede8(ms_pVehiclePool, ptr) < 0x29;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
bool CVehicle::IsVehicleNormal() {
    if (m_pDriver == NULL) {
        return false;
    }
    if (CAutomobile_GetNumPassengers(this) != 0) {
        return false;
    }
    if (m_nEntityStatus == STATUS_WRECKED) {
        return false;
    }
    CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
    return mi->m_vehicleClass != -1;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003ea040);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void SetIsLawEnforcer(CVehicle* pVehicle, u8 bIsLawEnforcer) __asm__("FUN_003ea0e0");
void SetIsLawEnforcer(CVehicle* pVehicle, u8 bIsLawEnforcer) {
    if (bIsLawEnforcer) {
        if (!pVehicle->m_bIsLawEnforcer) {
            pVehicle->m_bIsLawEnforcer = 1;
            CCarCtrl_NumLawEnforcerCars++;
        }
    } else {
        if (pVehicle->m_bIsLawEnforcer) {
            pVehicle->m_bIsLawEnforcer = 0;
            CCarCtrl_NumLawEnforcerCars--;
        }
    }
}
extern "C" {
#else
void FUN_003ea0e0(void* self, u8 on) {
    u8* pu = (u8*)self;
    if (on) {
        if ((*(u64*)(pu + 0x260) & 0x0000010000000000ULL) == 0) {
            *(u64*)(pu + 0x260) |= 0x0000010000000000ULL;
            CCarCtrl_NumLawEnforcerCars++;
        }
    } else {
        if ((*(u64*)(pu + 0x260) & 0x0000010000000000ULL) != 0) {
            *(u64*)(pu + 0x260) &= ~0x0000010000000000ULL;
            CCarCtrl_NumLawEnforcerCars--;
        }
    }
}
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
bool CVehicle::IsLawEnforcementVehicle() {
    switch (m_nModelIndex) {
        case 0xbf:
        case 0xc1:
        case 0xcc:
        case 0xcf:
        case 0xda:
        case 0xdb:
        case 0xea:
        case 0xf6:
        case 0x10c:
            return true;
        default:
            return false;
    }
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003ea160);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
bool CVehicle::ShufflePassengersToMakeSpace() {
    if (CAutomobile_GetNumPassengers(this) >= (s32)m_nMaxPassengers) {
        return false;
    }
    if (GetPassenger(1) != NULL &&
        (m_nGettingInDoorFlags & CAR_DOOR_FLAG_LR) == 0 &&
        (m_nDoorOpenFlags & CAR_DOOR_FLAG_LR) == 0 &&
        IsRoomForPedToLeaveCar(CAR_DOOR_LR, NULL)) {
        if (GetPassenger(2) == NULL && (m_nGettingInDoorFlags & CAR_DOOR_FLAG_RR) == 0) {
            SetPassenger(2, GetPassenger(1));
            SetPassenger(1, NULL);
            GetPassenger(2)->m_vehDoor = CAR_DOOR_RR;
            return true;
        }
        if (GetPassenger(0) != NULL) {
            return false;
        }
        if (GetPassenger(1)->bOnlyAllowedToSitBehind) {
            return false;
        }
        if (m_nGettingInDoorFlags & CAR_DOOR_FLAG_RF) {
            return false;
        }
        SetPassenger(0, GetPassenger(1));
        SetPassenger(1, NULL);
        GetPassenger(0)->m_vehDoor = CAR_DOOR_RF;
        return true;
    }
    if (GetPassenger(2) != NULL &&
        (m_nGettingInDoorFlags & CAR_DOOR_FLAG_RR) == 0 &&
        (m_nDoorOpenFlags & CAR_DOOR_FLAG_RR) == 0 &&
        IsRoomForPedToLeaveCar(CAR_DOOR_RR, NULL)) {
        if (GetPassenger(1) == NULL && (m_nGettingInDoorFlags & CAR_DOOR_FLAG_LR) == 0) {
            SetPassenger(1, GetPassenger(2));
            SetPassenger(2, NULL);
            GetPassenger(1)->m_vehDoor = CAR_DOOR_LR;
            return true;
        }
        if (GetPassenger(0) != NULL) {
            return false;
        }
        if (GetPassenger(2)->bOnlyAllowedToSitBehind) {
            return false;
        }
        if (m_nGettingInDoorFlags & CAR_DOOR_FLAG_RF) {
            return false;
        }
        SetPassenger(0, GetPassenger(2));
        SetPassenger(2, NULL);
        GetPassenger(0)->m_vehDoor = CAR_DOOR_RF;
        return true;
    }
    if (GetPassenger(0) == NULL) {
        return false;
    }
    if (GetPassenger(0)->bOnlyAllowedToSitInFront) {
        return false;
    }
    if ((m_nGettingInDoorFlags & CAR_DOOR_FLAG_RF) != 0 ||
        (m_nDoorOpenFlags & CAR_DOOR_FLAG_RF) != 0) {
        return false;
    }
    if (!IsRoomForPedToLeaveCar(CAR_DOOR_RF, NULL)) {
        return false;
    }
    if (GetPassenger(1) == NULL && (m_nGettingInDoorFlags & CAR_DOOR_FLAG_LR) == 0) {
        SetPassenger(1, GetPassenger(0));
        SetPassenger(0, NULL);
        GetPassenger(1)->m_vehDoor = CAR_DOOR_LR;
        return true;
    }
    if (GetPassenger(2) != NULL) {
        return false;
    }
    if (m_nGettingInDoorFlags & CAR_DOOR_FLAG_RR) {
        return false;
    }
    SetPassenger(2, GetPassenger(0));
    SetPassenger(0, NULL);
    GetPassenger(2)->m_vehDoor = CAR_DOOR_RR;
    return true;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003ea1a0);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CVehicle::ExtinguishCarFire() {
    if (m_fHealth < 301.0f) {
        m_fHealth = 301.0f;
    }
    if (m_pCarFire != NULL) {
        m_pCarFire->Extinguish();
    }
    if (m_vehType == 0) {
        CAutomobile* car = static_cast<CAutomobile*>(this);
        if (car->m_damageManager.GetEngineStatus() >= ENGINE_STATUS_ON_FIRE) {
            car->m_damageManager.SetEngineStatus(ENGINE_STATUS_ON_FIRE - 10);
        }
        car->m_fFireBlowUpTimer = 0.0f;
    }
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003ea548);
extern "C" {
#endif

#ifdef NON_MATCHING
s32 CVehicle_HasRoof(CVehicle* veh) __asm__("FUN_003ea5d0");
s32 CVehicle_HasRoof(CVehicle* veh) {
    tHandlingData* handling = static_cast<tHandlingData*>(veh->m_pHandlingData);
    if ((handling->m_nModelFlags & 0x800) != 0) {
        if (veh->m_nVariationA == 0 || veh->m_nVariationB == 0) {
            return 1;
        }
        return 0;
    }
    return 1;
}
#else
s32 FUN_003ea5d0(void* self) {
    u8* pu = (u8*)self;
    if ((*(u32*)(*(u8**)(pu + 0x160) + 0xd0) & 0x800) != 0) {
        if (((s8*)pu)[0x22c] == 0 || ((s8*)pu)[0x22d] == 0) {
            return 1;
        }
        return 0;
    }
    return 1;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
f32 GetFlyingHeightLimit(f32 height, s32 unused, s32 flightModel) {
    if ((u32)(flightModel - 1) < 2) {
        if (height < 70.0f) {
            return -1.0f;
        }
        if (height < 80.0f) {
            return height - 70.0f;
        }
        return height + 70.0f;
    }
    if (height < 80.0f) {
        return -1.0f;
    }
    return height - 80.0f;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003ea618);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CVehicle::FlyingControl(f32 steerLR, f32 steerUD, f32 unused, f32 throttle, s32 flightModel) {
    if (m_pFlyingHandlingData == NULL || CTimer::GetTimeStep() <= 0.0f) {
        return;
    }
    tFlyingHandlingData* flyingHandling = static_cast<tFlyingHandlingData*>(m_pFlyingHandlingData);
    CPad* pad = NULL;
    if (m_nEntityStatus == STATUS_PLAYER && m_pDriver != NULL) {
        if (m_pDriver->IsPlayer()) {
            pad = CPad::GetPad(0);
        }
    }

    f32 vx = 0.0f;
    f32 vy = 0.0f;
    f32 vz = 0.0f;
    if (m_nVehicleCreatedBy != MISSION_VEHICLE) {
        f32 wind = flyingHandling->m_fUnk58;
        vx = -(wind * D_00711720);
        vy = -(wind * D_00711724);
        vz = -(wind * D_00711728);
    }
    vx += m_vecFrictionMoveSpeed.x;
    vy += m_vecFrictionMoveSpeed.y;
    vz += m_vecFrictionMoveSpeed.z;

    const CVectorPad& com = CentreOfMass();
    f32 comX = m_matrix.right.x * com.x + m_matrix.up.x * com.y + m_matrix.at.x * com.z;
    f32 comY = m_matrix.right.y * com.x + m_matrix.up.y * com.y + m_matrix.at.y * com.z;
    f32 comZ = m_matrix.right.z * com.x + m_matrix.up.z * com.y + m_matrix.at.z * com.z;

    if (flightModel == 0) {
        f32 speedSq = vx * vx + vy * vy + vz * vz;
        f32 sideSpeed = -(vx * m_matrix.right.x + vy * m_matrix.right.y + vz * m_matrix.right.z) / CVectorSqrt(speedSq);
        f32 fwdSpeed = vx * m_matrix.up.x + vy * m_matrix.up.y + vz * m_matrix.up.z;
        f32 magic = fwdSpeed * speedSq * fwdSpeed;
        f32 turnImpulse = (m_fSteerAngle * 0.001f + sideSpeed * 0.003f) * magic * m_fTurnMass * CTimer::GetTimeStep();
        ApplyTurnForce(m_matrix.right.x * turnImpulse, m_matrix.right.y * turnImpulse, m_matrix.right.z * turnImpulse,
                       m_matrix.up.x * -4.0f, m_matrix.up.y * -4.0f, m_matrix.up.z * -4.0f);
        f32 impulse = sideSpeed * magic * 0.2f * m_fMass * CTimer::GetTimeStep();
        ApplyMoveForce(m_matrix.right.x * impulse, m_matrix.right.y * impulse, m_matrix.right.z * impulse);
        ApplyTurnForce(m_matrix.right.x * impulse, m_matrix.right.y * impulse, m_matrix.right.z * impulse,
                       m_matrix.at.x * 2.0f, m_matrix.at.y * 2.0f, m_matrix.at.z * 2.0f);

        f32 upSteer = 0.0f;
        f32 upSpeed = -(vx * m_matrix.at.x + vy * m_matrix.at.y + vz * m_matrix.at.z) / CVectorSqrt(speedSq);
        if (pad != NULL) {
            upSteer = (f32)pad->GetSteeringUpDown() * -0.0078125f;
        }
        turnImpulse = (upSteer * 0.001f + upSpeed * 0.002f) * magic * m_fTurnMass * CTimer::GetTimeStep();
        ApplyTurnForce(m_matrix.at.x * turnImpulse, m_matrix.at.y * turnImpulse, m_matrix.at.z * turnImpulse,
                       m_matrix.up.x * -4.0f, m_matrix.up.y * -4.0f, m_matrix.up.z * -4.0f);

        f32 lift = (upSpeed * 3.5f + 0.5f) * magic * 0.05f * m_fMass * CTimer::GetTimeStep();
        if ((m_nEntityStatus == STATUS_PLAYER || m_nEntityStatus == STATUS_PLAYER_REMOTE) &&
            CTimer::GetTimeStep() * m_fMass * 0.008f < lift &&
            GetFlyingHeightLimit(m_matrix.pos.z, 0, flightModel) > 0.0f) {
            lift = CTimer::GetTimeStep() * m_fMass * 0.0072f;
        }
        ApplyMoveForce(lift * m_matrix.at.x, lift * m_matrix.at.y, lift * m_matrix.at.z);
        ApplyTurnForce(lift * m_matrix.at.x, lift * m_matrix.at.y, lift * m_matrix.at.z,
                       m_matrix.at.x * 2.0f + comX, m_matrix.at.y * 2.0f + comY, m_matrix.at.z * 2.0f + comZ);
        m_vecMoveSpeed.y *= PowF(0.9f, CTimer::GetTimeStep());
    } else if (flightModel == 1 || flightModel == 3 || flightModel == 4 || flightModel == 5) {
        if (steerLR == -9999.99f) {
            steerLR = 0.0f;
            if (pad != NULL) {
                steerLR = (f32)pad->GetSteeringLeftRight() * 0.0078125f;
            }
        }
        if (steerUD == -9999.99f) {
            steerUD = 0.0f;
            if (pad != NULL) {
                CVehicleModelInfo* modelInfo = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
                if ((modelInfo->m_nVehicleFlags & 0x40) == 0) {
                    steerUD = (f32)pad->GetSteeringUpDown() * 0.0078125f;
                }
            }
        }
        f32 steerAngle = (steerUD != 0.0f || steerLR != 0.0f) ? CVectorAtan2(steerUD, steerLR) : 0.0f;
        f32 steerMult = 1.0f;
        f32 steerUDMult = -1.0f;
        if (steerAngle <= -0.7853982f || 0.7853982f < steerAngle) {
            if (0.7853982f < steerAngle && steerAngle <= 2.3561945f) {
                steerMult = 1.0f / GameCos(steerAngle - 1.5707964f);
                steerUDMult = -steerMult;
            } else if (2.3561945f < steerAngle) {
                steerMult = 1.0f / GameCos(steerAngle - 3.1415927f);
                steerUDMult = -steerMult;
            } else if (steerAngle <= -2.3561945f) {
                steerMult = 1.0f / GameCos(steerAngle + 3.1415927f);
                steerUDMult = -steerMult;
            } else if (steerAngle < -0.7853982f) {
                steerMult = 1.0f / GameCos(steerAngle + 1.5707964f);
                steerUDMult = -steerMult;
            }
        } else {
            steerMult = 1.0f / GameCos(steerAngle);
            steerUDMult = -steerMult;
        }
        steerLR *= steerMult;
        steerUD *= steerUDMult;

        CVehicleModelInfo* modelInfo = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
        f32 tailOffset = modelInfo->base.GetColModel()->m_boundBox.m_vecMin.y;
        f32 tailX = tailOffset * m_matrix.up.x;
        f32 tailY = tailOffset * m_matrix.up.y;
        f32 tailZ = tailOffset * m_matrix.up.z;

        f32 fwdSpeed = vx * m_matrix.up.x + vy * m_matrix.up.y + vz * m_matrix.up.z;
        f32 fwdSpeedSq = fwdSpeed * fwdSpeed;

        if (flightModel == 1) {
            f32 zForce = m_fMass * 0.004f * CTimer::GetTimeStep();
            ApplyMoveForce(0.0f, 0.0f, zForce);
        }

        if (throttle == -9999.99f) {
            throttle = 0.0f;
            if (pad != NULL) {
                throttle = (f32)(pad->GetAccelerate() - pad->GetBrake()) * 0.003921569f;
            }
        }

        CAutomobile* automobile = static_cast<CAutomobile*>(this);
        f32 gasPedal = m_fGasPedal358;
        bool engineOn = false;
        if (gasPedal != 0.0f) {
            engineOn = true;
        } else {
            if ((modelInfo->m_nVehicleFlags & 0x40) == 0 &&
                automobile->m_aWheelSuspHeights[0] == 1.0f &&
                automobile->m_aWheelSuspHeights[1] == 1.0f &&
                automobile->m_aWheelSuspHeights[2] == 1.0f &&
                automobile->m_aWheelSuspHeights[3] == 1.0f) {
                if (m_nModelIndex == 0x116) {
                    if (!m_bIsInWater) {
                        engineOn = true;
                    } else if (0.2f < fwdSpeed) {
                        engineOn = true;
                    }
                } else {
                    engineOn = true;
                }
            }
        }

        f32 thrust = 0.0f;
        if (engineOn || 0.0f < throttle) {
            if ((modelInfo->m_nVehicleFlags & 0x40) == 0) {
                thrust = flyingHandling->m_fThrust * (throttle + 1.0f) * 0.5f;
            } else {
                if (!m_bIsInWater) {
                    thrust = throttle * flyingHandling->m_fThrust;
                } else {
                    thrust = flyingHandling->m_fThrust * throttle * 2.0f;
                }
            }
            if (0.0f < fwdSpeed && flyingHandling->m_fThrustFallOff < 1.0f) {
                f32 falloff;
                f32 diff;
                if (0.0f <= flyingHandling->m_fThrustFallOff) {
                    falloff = 0.65f;
                    diff = fwdSpeed - flyingHandling->m_fThrustFallOff;
                } else {
                    falloff = 3.0f;
                    diff = fwdSpeed + flyingHandling->m_fThrustFallOff;
                }
                f32 mult = 1.0f - diff * diff * falloff;
                if (mult < 0.0f) mult = 0.0f;
                thrust *= mult;
            }
        } else if (throttle < 0.0f &&
                   (m_matrix.up.x * m_vecFrictionMoveSpeed.x +
                    m_matrix.up.y * m_vecFrictionMoveSpeed.y +
                    m_matrix.up.z * m_vecFrictionMoveSpeed.z) < 0.02f) {
            f32 rev = throttle - fwdSpeed * 7.76f;
            if (rev > 0.0f) rev = 0.0f;
            thrust = flyingHandling->m_fThrust * rev;
        }

        if (flightModel == 4) {
            thrust *= 0.3f;
        } else if (flightModel == 5) {
            thrust *= 0.1f;
        }

        f32 thrustDirX = m_matrix.up.x;
        f32 thrustDirY = m_matrix.up.y;
        f32 thrustDirZ = m_matrix.up.z;
        if (m_nModelIndex == (s16)-0x3d7) {
            f32 ang = ((f32)automobile->m_nHydraulicTimer * 1.5707964f) / (f32)D_0048a238;
            f32 c = GameCos(ang);
            f32 s = GameSin(ang);
            thrustDirX = c * m_matrix.up.x + s * m_matrix.at.x;
            thrustDirY = c * m_matrix.up.y + s * m_matrix.at.y;
            thrustDirZ = c * m_matrix.up.z + s * m_matrix.at.z;
        }

        f32 thrustImpulse = m_fMass * thrust * 0.008f * CTimer::GetTimeStep();
        ApplyMoveForce(thrustDirX * thrustImpulse, thrustDirY * thrustImpulse, thrustDirZ * thrustImpulse);

        f32 sideSpeed = -(vx * m_matrix.right.x + vy * m_matrix.right.y + vz * m_matrix.right.z);
        f32 sideDrag = flyingHandling->m_fSideSlip * sideSpeed * (sideSpeed < 0.0f ? -sideSpeed : sideSpeed) *
                       m_fMass * CTimer::GetTimeStep();
        ApplyMoveForce(m_matrix.right.x * sideDrag, m_matrix.right.y * sideDrag, m_matrix.right.z * sideDrag);

        f32 tx = m_vecMoveSpeed.x + m_vecMoveFriction.x;
        f32 ty = m_vecMoveSpeed.y + m_vecMoveFriction.y;
        f32 tz = m_vecMoveSpeed.z + m_vecMoveFriction.z;
        f32 cx = ty * tailZ - tz * tailY;
        f32 cy = -tx * tailZ + tz * tailX;
        f32 cz = tx * tailY - ty * tailX;
        f32 tailSideSpeed = -((cx + m_vecFrictionMoveSpeed.x + m_vecTurnSpeed.x) * m_matrix.right.x +
                              (cy + m_vecFrictionMoveSpeed.y + m_vecTurnSpeed.y) * m_matrix.right.y +
                              (cz + m_vecFrictionMoveSpeed.z + m_vecTurnSpeed.z) * m_matrix.right.z);
        f32 yawForce;
        if ((modelInfo->m_nVehicleFlags & 0x40) == 0) {
            f32 yawStab = flyingHandling->m_fYawStab * tailSideSpeed * (tailSideSpeed < 0.0f ? -tailSideSpeed : tailSideSpeed);
            f32 yaw = flyingHandling->m_fYaw * steerLR * fwdSpeed;
            yawForce = (yaw + yawStab) * m_fTurnMass * CTimer::GetTimeStep();
        } else {
            f32 speedEff = (fwdSpeed < thrust) ? thrust : fwdSpeed;
            if (fwdSpeed <= 0.0f) {
                speedEff = (thrust < fwdSpeed) ? thrust : fwdSpeed;
            }
            f32 yawStab = flyingHandling->m_fYawStab * tailSideSpeed * (tailSideSpeed < 0.0f ? -tailSideSpeed : tailSideSpeed);
            f32 yaw = flyingHandling->m_fYaw * steerLR * speedEff;
            yawForce = (yaw + yawStab) * m_fTurnMass * CTimer::GetTimeStep();
        }
        ApplyTurnForce(m_matrix.right.x * yawForce, m_matrix.right.y * yawForce, m_matrix.right.z * yawForce,
                       tailX + comX, tailY + comY, tailZ + comZ);

        f32 rollCtrl = (unused == -9999.99f) ? (flyingHandling->m_fRoll * steerLR) : (flyingHandling->m_fRoll * unused);
        f32 rollForce = rollCtrl * fwdSpeed * m_fTurnMass * CTimer::GetTimeStep();
        ApplyTurnForce(m_matrix.right.x * rollForce, m_matrix.right.y * rollForce, m_matrix.right.z * rollForce,
                       m_matrix.at.x + comX, m_matrix.at.y + comY, m_matrix.at.z + comZ);

        f32 upRightX = m_matrix.up.y;
        f32 upRightY = -m_matrix.up.x;
        f32 upRightZ = 0.0f;
        if (m_matrix.at.z <= 0.0f) {
            upRightX = -upRightX;
            upRightY = -upRightY;
        }
        f32 rollStabSign = (0.0f < m_matrix.right.z) ? -1.0f : 1.0f;
        f32 absUpZ = (m_matrix.up.z < 0.0f) ? -m_matrix.up.z : m_matrix.up.z;
        f32 rollStab = rollStabSign * (1.0f - (m_matrix.right.x * upRightX + m_matrix.right.y * upRightY + m_matrix.right.z * upRightZ)) * (1.0f - absUpZ);
        if ((modelInfo->m_nVehicleFlags & 0x40) != 0) {
            rollStab *= 10.0f;
        }
        f32 rollStabForce = flyingHandling->m_fRollStab * rollStab * m_fTurnMass * CTimer::GetTimeStep() * 0.5f;
        ApplyTurnForce(m_matrix.right.x * rollStabForce, m_matrix.right.y * rollStabForce, m_matrix.right.z * rollStabForce,
                       m_matrix.at.x + comX, m_matrix.at.y + comY, m_matrix.at.z + comZ);

        f32 tailUpSpeed = -((cx + m_vecFrictionMoveSpeed.x + m_vecTurnSpeed.x) * m_matrix.at.x +
                            (cy + m_vecFrictionMoveSpeed.y + m_vecTurnSpeed.y) * m_matrix.at.y +
                            (cz + m_vecFrictionMoveSpeed.z + m_vecTurnSpeed.z) * m_matrix.at.z);
        f32 pitchForce = (flyingHandling->m_fPitch * steerUD * fwdSpeed +
                          flyingHandling->m_fPitchStab * tailUpSpeed * (tailUpSpeed < 0.0f ? -tailUpSpeed : tailUpSpeed)) *
                         m_fTurnMass * CTimer::GetTimeStep();
        ApplyTurnForce(m_matrix.at.x * pitchForce, m_matrix.at.y * pitchForce, m_matrix.at.z * pitchForce,
                       tailX + comX, tailY + comY, tailZ + comZ);

        f32 totalSpeed = CVectorSqrt(vx * vx + vy * vy + vz * vz);
        if (totalSpeed < 0.01f) totalSpeed = 0.01f;
        f32 attackCos = (vx * m_matrix.at.x + vy * m_matrix.at.y + vz * m_matrix.at.z) / totalSpeed;
        if (attackCos > 1.0f) attackCos = 1.0f;
        if (attackCos < -1.0f) attackCos = -1.0f;
        f32 attackAngle = -Asin(attackCos);
        CPlane* plane = static_cast<CPlane*>(this);
        if (m_vehType == 5 && 0.34906587f < attackAngle) {
            plane->m_nUnk838 += FloatToInt(CTimer::GetTimeStep() * 20.0f);
        }
        f32 formLift = flyingHandling->m_fFormLift;
        if (flightModel == 1) {
            if (formLift * fwdSpeedSq > D_0048a1a8 * 0.008f) {
                formLift = (D_0048a1a8 * 0.008f) / fwdSpeedSq;
            }
        } else if (m_vehType == 5 && plane->m_fLandingGearStatus < 1.0f) {
            formLift *= flyingHandling->m_fGearDownLiftMult;
        }
        f32 lift = (formLift + flyingHandling->m_fAttackLift * attackAngle) * fwdSpeedSq * m_fMass * CTimer::GetTimeStep();
        if (CTimer::GetTimeStep() * m_fMass * 0.008f < lift &&
            GetFlyingHeightLimit(m_matrix.pos.z, 0, flightModel) > 0.0f) {
            f32 heightScale = 1.0f - GetFlyingHeightLimit(m_matrix.pos.z, 0, flightModel) * 0.02f;
            if (heightScale < 0.0f) heightScale = 0.0f;
            lift = heightScale * CTimer::GetTimeStep() * 0.008f * m_fMass;
        }
        ApplyMoveForce(lift * m_matrix.at.x, lift * m_matrix.at.y, lift * m_matrix.at.z);
    } else if (flightModel == 2 || flightModel == 6 || flightModel == 8) {
        CAutomobile* automobile = static_cast<CAutomobile*>(this);
        f32 damping = PowF(flyingHandling->m_fMoveRes, CTimer::GetTimeStep());
        CVectorPad newSpeed = m_vecFrictionMoveSpeed;
        newSpeed.x *= damping;
        newSpeed.y *= damping;
        newSpeed.z *= damping;
        SetFrictionMoveSpeed(newSpeed);

        if (flightModel == 8) {
            f32 fwdSpeed = vx * m_matrix.up.x + vy * m_matrix.up.y + vz * m_matrix.up.z;
            if (throttle == -9999.99f) {
                throttle = 0.0f;
                if (pad != NULL) {
                    throttle = (f32)(pad->GetAccelerate() - pad->GetBrake()) * 0.003921569f;
                }
            }
            f32 thrust;
            if (0.0f < fwdSpeed || 0.0f < throttle) {
                thrust = flyingHandling->m_fThrust * (throttle - flyingHandling->m_fThrustFallOff * fwdSpeed);
            } else {
                f32 rev = throttle - flyingHandling->m_fThrustFallOff * fwdSpeed * 8.0f;
                if (rev > 0.0f) rev = 0.0f;
                thrust = flyingHandling->m_fThrust * rev;
            }
            f32 thrustImpulse = m_fMass * thrust * CTimer::GetTimeStep();
            ApplyMoveForce(thrustImpulse * m_matrix.up.x, thrustImpulse * m_matrix.up.y, thrustImpulse * m_matrix.up.z);

            f32 dirX = m_matrix.at.x - m_matrix.up.x * 0.25f;
            f32 dirY = m_matrix.at.y - m_matrix.up.y * 0.25f;
            f32 dirZ = m_matrix.at.z - m_matrix.up.z * 0.25f;
            f32 dirLenSq = dirX * dirX + dirY * dirY + dirZ * dirZ;
            if (dirLenSq <= 0.0f) {
                dirX = 1.0f;
            } else {
                f32 invLen = 1.0f / CVectorSqrt(dirLenSq);
                dirX *= invLen;
                dirY *= invLen;
                dirZ *= invLen;
            }
            f32 liftScale = 0.22f;
            f32 dirSpeed = vx * dirX + vy * dirY + vz * dirZ;
            if (m_fGasPedal358 == 0.0f) {
                if (dirSpeed < -0.25f) dirSpeed = -0.25f;
                if (dirSpeed > 0.0f) dirSpeed = 0.0f;
                f32& hoverFactor = automobile->m_aWheelSkidUnk[1];
                hoverFactor -= dirSpeed * CTimer::GetTimeStep() * 0.006f;
                hoverFactor *= PowF(0.997f, CTimer::GetTimeStep());
                if (hoverFactor > 0.4f) hoverFactor = 0.4f;
                else if (hoverFactor < 0.08f) hoverFactor = 0.08f;
                liftScale = hoverFactor;
            }
            f32 liftImpulse = (liftScale * 4.5f - dirSpeed * 0.75f) * 0.008f * m_fMass * CTimer::GetTimeStep();
            ApplyMoveForce(dirX * liftImpulse, dirY * liftImpulse, dirZ * liftImpulse);
        } else {
            f32 thrustDirX = m_matrix.at.x;
            f32 thrustDirY = m_matrix.at.y;
            f32 thrustDirZ = m_matrix.at.z;
            if (m_bUnk268_8) {
                f32 cx = thrustDirX < -1.0f ? -1.0f : (thrustDirX > 1.0f ? 1.0f : thrustDirX);
                f32 cy = thrustDirY < -1.0f ? -1.0f : (thrustDirY > 1.0f ? 1.0f : thrustDirY);
                f32 cz = thrustDirZ < -1.0f ? -1.0f : (thrustDirZ > 1.0f ? 1.0f : thrustDirZ);
                thrustDirX = GameSin(Asin(cx) * 4.0f);
                thrustDirY = GameSin(Asin(cy) * 4.0f);
                thrustDirZ = GameCos(Acos(cz) * 4.0f);
            } else if (m_nModelIndex == (s16)-0x3d7) {
                f32 ang = ((f32)automobile->m_nHydraulicTimer * 1.5707964f) / (f32)D_0048a238;
                f32 c = GameCos(ang);
                f32 s = GameSin(ang);
                thrustDirX = c * m_matrix.up.x + s * m_matrix.at.x;
                thrustDirY = c * m_matrix.up.y + s * m_matrix.at.y;
                thrustDirZ = c * m_matrix.up.z + s * m_matrix.at.z;
            }
            f32 dirSpeed = vx * thrustDirX + vy * thrustDirY + vz * thrustDirZ;
            if (0.0f < dirSpeed) {
                dirSpeed += dirSpeed;
            }
            if (throttle == -9999.99f) {
                throttle = 0.0f;
                if (pad != NULL) {
                    throttle = (f32)(pad->GetAccelerate() - pad->GetBrake()) * 0.003921569f;
                    if ((f32)pad->GetCarGunUpDown() > 1.0f || (f32)pad->GetCarGunUpDown() < -1.0f) {
                        throttle = (f32)pad->GetCarGunUpDown() * 0.0078125f;
                    }
                }
            }
            f32 zDamp = (0.5f - m_vecFrictionMoveSpeed.z) * 0.008f * m_fMass * CTimer::GetTimeStep();
            ApplyMoveForce(0.0f, 0.0f, zDamp);

            f32 liftMag = (flyingHandling->m_fThrust * throttle + 0.45f) - flyingHandling->m_fThrustFallOff * dirSpeed;
            f32 h = GetFlyingHeightLimit(m_matrix.pos.z, 0, flightModel);
            if (h > 0.0f) {
                liftMag *= (10.0f / (h + 10.0f));
            }
            f32 liftImpulse = liftMag * 0.008f * m_fMass * CTimer::GetTimeStep();
            ApplyMoveForce(thrustDirX * liftImpulse, thrustDirY * liftImpulse, thrustDirZ * liftImpulse);
        }

        if (0.0f < m_matrix.at.z) {
            f32 wind = flyingHandling->m_fUnk58;
            f32 upX = wind * D_00711720;
            f32 upY = wind * D_00711724;
            f32 upZ = wind * D_00711728 + 1.0f;
            f32 upLenSq = upX * upX + upY * upY + upZ * upZ;
            if (upLenSq <= 0.0f) {
                upX = 1.0f;
            } else {
                f32 invLen = 1.0f / CVectorSqrt(upLenSq);
                upX *= invLen;
                upY *= invLen;
                upZ *= invLen;
            }
            f32 maxTilt = flyingHandling->m_fFormLift;
            f32 tiltR = m_matrix.right.x * upX + m_matrix.right.y * upY + m_matrix.right.z * upZ;
            if (tiltR < -maxTilt) tiltR = -maxTilt;
            if (tiltR > maxTilt) tiltR = maxTilt;
            f32 forceR = flyingHandling->m_fAttackLift * (-tiltR) * m_fTurnMass * CTimer::GetTimeStep();
            ApplyTurnForce(m_matrix.at.x * forceR, m_matrix.at.y * forceR, m_matrix.at.z * forceR,
                           m_matrix.right.x + comX, m_matrix.right.y + comY, m_matrix.right.z + comZ);

            f32 tiltU = m_matrix.up.x * upX + m_matrix.up.y * upY + m_matrix.up.z * upZ;
            if (tiltU < -maxTilt) tiltU = -maxTilt;
            if (tiltU > maxTilt) tiltU = maxTilt;
            f32 forceU = flyingHandling->m_fAttackLift * (-tiltU) * m_fTurnMass * CTimer::GetTimeStep();
            ApplyTurnForce(m_matrix.at.x * forceU, m_matrix.at.y * forceU, m_matrix.at.z * forceU,
                           m_matrix.up.x + comX, m_matrix.up.y + comY, m_matrix.up.z + comZ);
        } else {
            f32 tiltR = (m_matrix.right.z < 0.0f) ? flyingHandling->m_fFormLift : -flyingHandling->m_fFormLift;
            f32 forceR = flyingHandling->m_fAttackLift * tiltR * m_fTurnMass * CTimer::GetTimeStep();
            ApplyTurnForce(m_matrix.at.x * forceR, m_matrix.at.y * forceR, m_matrix.at.z * forceR,
                           m_matrix.right.x + comX, m_matrix.right.y + comY, m_matrix.right.z + comZ);

            f32 tiltU = (m_matrix.up.z < 0.0f) ? flyingHandling->m_fFormLift : -flyingHandling->m_fFormLift;
            f32 forceU = flyingHandling->m_fAttackLift * tiltU * m_fTurnMass * CTimer::GetTimeStep();
            ApplyTurnForce(m_matrix.at.x * forceU, m_matrix.at.y * forceU, m_matrix.at.z * forceU,
                           m_matrix.up.x + comX, m_matrix.up.y + comY, m_matrix.up.z + comZ);
        }

        if (D_00488194 == 0) {
            if (steerUD == -9999.99f) {
                steerUD = 0.0f;
                if (pad != NULL) {
                    steerUD = (f32)pad->GetSteeringUpDown() * 0.0078125f;
                }
            }
            if (unused == -9999.99f) {
                unused = 0.0f;
                if (pad != NULL) {
                    unused = (f32)(-pad->GetSteeringLeftRight()) * 0.0078125f;
                }
            }
            if (steerLR == -9999.99f) {
                steerLR = 0.0f;
                if (pad != NULL) {
                    steerLR = (f32)pad->GetLookRight();
                    if (pad->GetLookLeft() != 0) {
                        steerLR = -1.0f;
                    }
                    s32 cgLR = pad->GetCarGunLeftRight(0);
                    if ((f32)cgLR > 1.0f || (f32)cgLR < -1.0f) {
                        steerLR = (f32)pad->GetCarGunLeftRight(0) * 0.0078125f;
                    }
                }
            }
        } else {
            if (steerUD == -9999.99f) {
                steerUD = 0.0f;
                if (pad != NULL) {
                    steerUD = (f32)pad->GetSteeringUpDown() * 0.0078125f;
                }
            }
            if (unused == -9999.99f) {
                unused = 0.0f;
                if (pad != NULL) {
                    unused = (f32)pad->GetLookLeft();
                }
            }
            if (steerLR == -9999.99f) {
                steerLR = 0.0f;
                if (pad != NULL) {
                    if (pad->GetLookRight() != 0) {
                        unused = -1.0f;
                    }
                    steerLR = (f32)pad->GetSteeringLeftRight() * 0.0078125f;
                }
            }
        }

        if (m_bUnk268_8) {
            f32 ratio = flyingHandling->m_fPitch / flyingHandling->m_fAttackLift;
            if (ratio < -1.0f) ratio = -1.0f;
            if (ratio > 1.0f) ratio = 1.0f;
            f32 s = GameSin(Asin(ratio) * 0.25f);
            f32 scale = (s * flyingHandling->m_fAttackLift) / flyingHandling->m_fPitch;
            unused *= scale;
            steerUD *= scale;
        }

        f32 pitchImpulse = flyingHandling->m_fPitch * steerUD * m_fTurnMass * CTimer::GetTimeStep();
        ApplyTurnForce(m_matrix.at.x * pitchImpulse, m_matrix.at.y * pitchImpulse, m_matrix.at.z * pitchImpulse,
                       m_matrix.up.x + comX, m_matrix.up.y + comY, m_matrix.up.z + comZ);

        f32 rollImpulse = flyingHandling->m_fRoll * unused * m_fTurnMass * CTimer::GetTimeStep();
        ApplyTurnForce(m_matrix.at.x * rollImpulse, m_matrix.at.y * rollImpulse, m_matrix.at.z * rollImpulse,
                       m_matrix.right.x + comX, m_matrix.right.y + comY, m_matrix.right.z + comZ);

        f32 sideSpeed = -(vx * m_matrix.right.x + vy * m_matrix.right.y + vz * m_matrix.right.z);
        f32 absSide = (sideSpeed < 0.0f) ? -sideSpeed : sideSpeed;
        f32 sideDrag = flyingHandling->m_fSideSlip * sideSpeed * absSide * m_fMass * CTimer::GetTimeStep();
        ApplyMoveForce(m_matrix.right.x * sideDrag, m_matrix.right.y * sideDrag, m_matrix.right.z * sideDrag);

        f32 yawBack = (flyingHandling->m_fYaw * steerLR + flyingHandling->m_fYawStab * sideSpeed * absSide) *
                      m_fTurnMass * CTimer::GetTimeStep();
        ApplyTurnForce(m_matrix.right.x * yawBack, m_matrix.right.y * yawBack, m_matrix.right.z * yawBack,
                       -m_matrix.up.x + comX, -m_matrix.up.y + comY, -m_matrix.up.z + comZ);

        f32 yawFront = flyingHandling->m_fYaw * steerLR * m_fTurnMass * CTimer::GetTimeStep();
        ApplyTurnForce(m_matrix.up.x * yawFront, m_matrix.up.y * yawFront, m_matrix.up.z * yawFront,
                       m_matrix.right.x + comX, m_matrix.right.y + comY, m_matrix.right.z + comZ);
    }

    f32 dampX = PowF(flyingHandling->m_vecTurnRes.x, CTimer::GetTimeStep());
    f32 dampY = PowF(flyingHandling->m_vecTurnRes.y, CTimer::GetTimeStep());
    f32 dampZ = PowF(flyingHandling->m_vecTurnRes.z, CTimer::GetTimeStep());
    f32 localSpeedX = m_matrix.right.x * m_vecMoveSpeed.x + m_matrix.right.y * m_vecMoveSpeed.y +
                      m_matrix.right.z * m_vecMoveSpeed.z;
    f32 localSpeedY = m_matrix.up.x * m_vecMoveSpeed.x + m_matrix.up.y * m_vecMoveSpeed.y +
                      m_matrix.up.z * m_vecMoveSpeed.z;
    f32 localSpeedZ = m_matrix.at.x * m_vecMoveSpeed.x + m_matrix.at.y * m_vecMoveSpeed.y +
                      m_matrix.at.z * m_vecMoveSpeed.z;
    f32 speed = CVectorSqrt(m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                            m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y +
                            m_vecFrictionMoveSpeed.z * m_vecFrictionMoveSpeed.z);
    f32 scale = 1.0f;
    if ((u32)(flightModel - 3) < 3) {
        scale = speed * 2.0f;
    } else if (flightModel == 1) {
        scale = speed * 6.0f;
    } else if (flightModel == 6 || flightModel == 8) {
        scale = speed + 1.0f;
    }

    f32 turnForceX = 0.0f;
    f32 turnForceY = 0.0f;
    f32 turnForceZ = 0.0f;
    if (0.0f < flyingHandling->m_vecSpeedRes.x) {
        f32 res = dampX / (flyingHandling->m_vecSpeedRes.x * localSpeedX * localSpeedX + 1.0f);
        turnForceX = localSpeedX * PowF(res, CTimer::GetTimeStep()) - localSpeedX;
    } else {
        localSpeedX *= PowF(dampX, scale);
    }
    if (0.0f < flyingHandling->m_vecSpeedRes.y) {
        f32 res = dampY / (flyingHandling->m_vecSpeedRes.y * localSpeedY * localSpeedY + 1.0f);
        turnForceY = localSpeedY * PowF(res, CTimer::GetTimeStep()) - localSpeedY;
    } else {
        localSpeedY *= PowF(dampY, scale);
    }
    if (0.0f < flyingHandling->m_vecSpeedRes.z) {
        f32 res = dampZ / (flyingHandling->m_vecSpeedRes.z * localSpeedZ * localSpeedZ + 1.0f);
        turnForceZ = localSpeedZ * PowF(res, CTimer::GetTimeStep()) - localSpeedZ;
    } else {
        localSpeedZ *= PowF(dampZ, scale);
    }
    m_vecMoveSpeed.x = m_matrix.right.x * localSpeedX + m_matrix.up.x * localSpeedY + m_matrix.at.x * localSpeedZ;
    m_vecMoveSpeed.y = m_matrix.right.y * localSpeedX + m_matrix.up.y * localSpeedY + m_matrix.at.y * localSpeedZ;
    m_vecMoveSpeed.z = m_matrix.right.z * localSpeedX + m_matrix.up.z * localSpeedY + m_matrix.at.z * localSpeedZ;

    turnForceX *= scale;
    turnForceY *= scale;
    turnForceZ *= scale;
    if (turnForceX != 0.0f) {
        f32 f = turnForceX * m_fTurnMass;
        ApplyTurnForce(-m_matrix.up.x * f, -m_matrix.up.y * f, -m_matrix.up.z * f,
                       m_matrix.at.x + comX, m_matrix.at.y + comY, m_matrix.at.z + comZ);
    }
    if (turnForceY != 0.0f) {
        f32 f = turnForceY * m_fTurnMass;
        ApplyTurnForce(-m_matrix.at.x * f, -m_matrix.at.y * f, -m_matrix.at.z * f,
                       m_matrix.right.x + comX, m_matrix.right.y + comY, m_matrix.right.z + comZ);
    }
    if (turnForceZ != 0.0f) {
        f32 f = turnForceZ * m_fTurnMass;
        ApplyTurnForce(-m_matrix.right.x * f, -m_matrix.right.y * f, -m_matrix.right.z * f,
                       m_matrix.up.x + comX, m_matrix.up.y + comY, m_matrix.up.z + comZ);
    }
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003ea6c8);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
s32 CVehicle::DoBladeCollision(f32 radius, f32 damageMultiplier, CVectorPad* pos, CMatrix* matrix, s16 rotorType) {
    if (m_nUnk2BD != 0) {
        m_nUnk2BD--;
        return 0;
    }
    CVectorPad minB(-radius, -radius, -radius);
    CVectorPad maxB(radius, radius, radius);
    switch (rotorType) {
        case 0:
        case 1:
            minB.z = -D_0048a1ac;
            maxB.z = D_0048a1ac;
            break;
        case 2:
        case 3:
            minB.y = -D_0048a1ac;
            maxB.y = D_0048a1ac;
            break;
        case 4:
        case 5:
            minB.x = -D_0048a1ac;
            maxB.x = D_0048a1ac;
            break;
    }
    minB.x += pos->x;
    minB.y += pos->y;
    minB.z += pos->z;
    maxB.x += pos->x;
    maxB.y += pos->y;
    maxB.z += pos->z;

    FUN_001aa8a0(reinterpret_cast<CBox*>(D_00711ec0), &minB, &maxB);
    FUN_0031a1c0(radius, &gRotorColModel, pos);
    gRotorColSphere.Set(radius, *pos, 0, 0);
    gRotorColModel.m_nNumSpheres = 1;
    gRotorColModel.m_pSpheres = &gRotorColSphere;

    CVectorPad turnSpeed(0.0f, 0.0f, 0.0f);
    CVectorPad axis(0.0f, 0.0f, 0.0f);
    switch (rotorType) {
        case 0:
            turnSpeed.z = -D_0048a1b0;
            axis = CVectorPad(-matrix->at.x, -matrix->at.y, -matrix->at.z);
            break;
        case 1:
            turnSpeed.z = D_0048a1b0;
            axis = CVectorPad(matrix->at.x, matrix->at.y, matrix->at.z);
            break;
        case 2:
            turnSpeed.y = -D_0048a1b0;
            axis = CVectorPad(-matrix->up.x, -matrix->up.y, -matrix->up.z);
            break;
        case 3:
            turnSpeed.y = D_0048a1b0;
            axis = CVectorPad(matrix->up.x, matrix->up.y, matrix->up.z);
            break;
        case 4:
            turnSpeed.x = -D_0048a1b0;
            axis = CVectorPad(-matrix->right.x, -matrix->right.y, -matrix->right.z);
            break;
        case 5:
            turnSpeed.x = D_0048a1b0;
            axis = CVectorPad(matrix->right.x, matrix->right.y, matrix->right.z);
            break;
    }

    CVectorPad worldPos = (*matrix) * gRotorColModel.m_boundSphere.m_vecCenter;
    turnSpeed.x = matrix->right.x * turnSpeed.x + matrix->up.x * turnSpeed.y + matrix->at.x * turnSpeed.z;
    turnSpeed.y = matrix->right.y * turnSpeed.x + matrix->up.y * turnSpeed.y + matrix->at.y * turnSpeed.z;
    turnSpeed.z = matrix->right.z * turnSpeed.x + matrix->up.z * turnSpeed.y + matrix->at.z * turnSpeed.z;

    s32 x0 = CWorld::GetSectorIndexX(worldPos.x - radius);
    s32 y0 = CWorld::GetSectorIndexY(worldPos.y - radius);
    s32 x1 = CWorld::GetSectorIndexX(worldPos.x + radius);
    s32 y1 = CWorld::GetSectorIndexY(worldPos.y + radius);
    if (x0 < 0) x0 = 0;
    if (x0 > 49) x0 = 49;
    if (y0 < 0) y0 = 0;
    if (y0 > 49) y0 = 49;
    if (x1 < 0) x1 = 0;
    if (x1 > 50) x1 = 50;
    if (y1 < 0) y1 = 0;
    if (y1 > 50) y1 = 50;

    CWorld::AdvanceCurrentScanCode();
    s32 hit = 0;
    for (s32 y = y0; y <= y1; y++) {
        for (s32 x = x0; x <= x1; x++) {
            CSector* sector = CWorld::GetSector(x, y);
            if (BladeColSectorList(radius, damageMultiplier, &sector->m_buildings, &gRotorColModel, matrix, &worldPos,
                                   reinterpret_cast<CColPoint*>(&axis), &turnSpeed, rotorType) != 0)
                hit = 1;
            if (BladeColSectorList(radius, damageMultiplier, &sector->m_buildingsOverlap, &gRotorColModel, matrix, &worldPos,
                                   reinterpret_cast<CColPoint*>(&axis), &turnSpeed, rotorType) != 0)
                hit = 1;
            if (BladeColSectorList(radius, damageMultiplier, &sector->m_unk14, &gRotorColModel, matrix, &worldPos,
                                   reinterpret_cast<CColPoint*>(&axis), &turnSpeed, rotorType) != 0)
                hit = 1;
            if (BladeColSectorList(radius, damageMultiplier, &sector->m_unk18, &gRotorColModel, matrix, &worldPos,
                                   reinterpret_cast<CColPoint*>(&axis), &turnSpeed, rotorType) != 0)
                hit = 1;
            if (BladeColSectorList(radius, damageMultiplier, &sector->m_vehicles, &gRotorColModel, matrix, &worldPos,
                                   reinterpret_cast<CColPoint*>(&axis), &turnSpeed, rotorType) != 0)
                hit = 1;
            if (BladeColSectorList(radius, damageMultiplier, &sector->m_vehiclesOverlap, &gRotorColModel, matrix, &worldPos,
                                   reinterpret_cast<CColPoint*>(&axis), &turnSpeed, rotorType) != 0)
                hit = 1;
            if (BladeColSectorList(radius, 0.0f, &sector->m_peds, &gRotorColModel, matrix, &worldPos,
                                   reinterpret_cast<CColPoint*>(&axis), &turnSpeed, rotorType) != 0)
                hit = 1;
            if (BladeColSectorList(radius, 0.0f, &sector->m_pedsOverlap, &gRotorColModel, matrix, &worldPos,
                                   reinterpret_cast<CColPoint*>(&axis), &turnSpeed, rotorType) != 0)
                hit = 1;
            if (BladeColSectorList(radius, damageMultiplier, &sector->m_objects, &gRotorColModel, matrix, &worldPos,
                                   reinterpret_cast<CColPoint*>(&axis), &turnSpeed, rotorType) != 0)
                hit = 1;
            if (BladeColSectorList(radius, damageMultiplier, &sector->m_objectsOverlap, &gRotorColModel, matrix, &worldPos,
                                   reinterpret_cast<CColPoint*>(&axis), &turnSpeed, rotorType) != 0)
                hit = 1;
        }
    }
    gRotorColModel.m_nNumSpheres = 0;
    gRotorColModel.m_pSpheres = NULL;
    m_nUnk2BD = hit ? 0 : 12;
    return hit;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003eda48);
extern "C" {
#endif

} // extern "C"

INCLUDE_ASM("asm/nonmatchings/vehicle", func_003EE15C);

extern "C" {

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
s32 CVehicle::BladeColSectorList(f32 radius, f32 damageMultiplier, CPtrListDoubleLink* list,
                                 CColModel* rotorColModel, CMatrix* matrix, const CVectorPad* worldPos,
                                 CColPoint* colPoints, CVectorPad* turnSpeed, s16 rotorType) {
    CPtrNodeDoubleLink* node = list->m_pNode;
    s32 hit = 0;
    const f32* axis = reinterpret_cast<const f32*>(colPoints);
    f32* self = reinterpret_cast<f32*>(this);
    while (node != NULL) {
        CEntity* entity = static_cast<CEntity*>(node->pItem);
        node = node->pPrev;
        if (entity != this && entity->UsesCollision() &&
            entity->m_nScanCode != CWorld::GetCurrentScanCode()) {
            entity->m_nScanCode = CWorld::GetCurrentScanCode();
            s16 model = entity->m_nModelIndex;
            CBaseModelInfo* modelInfo = CModelInfo::GetModelInfo(model);
            CColModel* entityColModel = entity->IsPed()
                ? static_cast<CColModel*>(AnimatePedColModelSkinned(modelInfo, entity->m_pRwObject))
                : modelInfo->GetColModel();
            CColModel* boundingColModel = modelInfo->GetColModel();
            CVectorPad worldCenter = entity->m_matrix * boundingColModel->m_boundSphere.m_vecCenter;
            f32 dx = worldPos->x - worldCenter.x;
            f32 dy = worldPos->y - worldCenter.y;
            f32 dz = worldPos->z - worldCenter.z;
            f32 combinedRadius = boundingColModel->m_boundSphere.m_fRadius + radius;
            if (dx * dx + dy * dy + dz * dz < combinedRadius * combinedRadius) {
                s32 numCollisions = (entityColModel == NULL) ? 0
                    : CCollision_ProcessColModels(matrix, rotorColModel, entity, entityColModel, D_004e4ab0, 0, 0);
                if (numCollisions > 0) {
                    if (entity->IsPed()) {
                        hit = 1;
                        f32* entF = reinterpret_cast<f32*>(entity);
                        f32 dirX = self[0xc] - entF[0xc];
                        f32 dirY = self[0xd] - entF[0xd];
                        f32 lenSq = dirX * dirX + dirY * dirY;
                        f32 dir[2];
                        dir[0] = 1.0f;
                        dir[1] = dirY;
                        if (lenSq > 0.0f) {
                            f32 invLen = 1.0f / CVectorSqrt(lenSq);
                            dir[0] = dirX * invLen;
                            dir[1] = dirY * invLen;
                        }
                        u8 localDir = CPed_GetLocalDirectionOffset(entity, dir);
                        if (entF[0x216] == 0.0f) {
                            *reinterpret_cast<u32*>(reinterpret_cast<u8*>(entity) + 0x1c8) &= ~1u;
                            CPhysical_ApplyMoveForce(dir[0] * -5.0f, dir[1] * -5.0f, 5.0f, entity);
                            CPed_InflictDamage(1000.0f, entity, this, 0x2b, 0, localDir, 0);
                            if (D_00489f80 != 0) {
                                f32 vel[3] = { dir[0] * 0.01f, dir[1] * 0.01f, 0.01f };
                                f32 pos[3] = { entF[0xc], entF[0xd], entF[0xe] };
                                if (CEntity_GetIsOnScreen(entity) != 0) {
                                    for (s32 i = 0; i < 16; i++) {
                                        CParticle_AddParticle(0.0f, 7, pos, vel, 0, 0, 0, 0, 0);
                                    }
                                    f32 v1[3] = { 0.0f, 0.0f, 0.02f };
                                    CParticle_AddParticle(0.1f, 0x51, pos, v1, 0, 0, 0, 0, 0);
                                    f32 p2[3] = { pos[0], pos[1], pos[2] + 0.2f };
                                    f32 v2[3] = { 0.0f, 0.0f, -0.01f };
                                    CParticle_AddParticle(0.1f, 0x51, p2, v2, 0, 0, 0, 0, 0);
                                }
                            }
                        }
                    } else if (model != 0x159) {
                        f32 savedElasticity = self[0x38];
                        f32 outImpulse = 0.0f;
                        s32 hadCollision = 0;
                        self[0x38] = D_0048a1b8;
                        for (s32 i = 0; i < numCollisions; i++) {
                            f32* pt = reinterpret_cast<f32*>(D_004e4ab0 + i * 0x40);
                            f32* norm = pt + 8;
                            f32 colpos[3] = { pt[0], pt[1], pt[2] };
                            f32 relX = colpos[0] - worldPos->x;
                            f32 relY = colpos[1] - worldPos->y;
                            f32 relZ = colpos[2] - worldPos->z;
                            f32 axisDir = relX * axis[0] + relY * axis[1] + relZ * axis[2];
                            f32 absAxis = axisDir < 0.0f ? -axisDir : axisDir;
                            f32 colDir = relX * norm[0] + relY * norm[1] + relZ * norm[2];
                            f32 absCol = colDir < 0.0f ? -colDir : colDir;
                            if (absAxis <= D_0048a1ac + D_0048a1ac || absAxis <= D_0048a1b4 * absCol) {
                                colpos[0] -= axisDir * axis[0];
                                colpos[1] -= axisDir * axis[1];
                                colpos[2] -= axisDir * axis[2];
                                f32 rX = colpos[0] - worldPos->x;
                                f32 rY = colpos[1] - worldPos->y;
                                f32 rZ = colpos[2] - worldPos->z;
                                f32 tangX = turnSpeed->y * rZ - turnSpeed->z * rY;
                                f32 tangY = turnSpeed->z * rX - turnSpeed->x * rZ;
                                f32 tangZ = turnSpeed->x * rY - turnSpeed->y * rX;
                                hit = 1;
                                hadCollision = 1;
                                for (s32 j = 0; j < 4; j++) {
                                    f32 sparkVel[3] = {
                                        (tangX + self[0x50]) * 0.5f,
                                        (tangY + self[0x51]) * 0.5f,
                                        (tangZ + self[0x52]) * 0.5f
                                    };
                                    CParticle_AddParticle(0.0f, 1, colpos, sparkVel, 0, 0, 0, 0, 0);
                                    f32 normVel[3] = { norm[0] * 0.1f, norm[1] * 0.1f, norm[2] * 0.1f };
                                    CParticle_AddParticle(0.0f, 0, colpos, normVel, 0, 0, 0, 0, 0);
                                }
                                if (self[0xd5] == 0.0f) {
                                    f32 rotorSpeed = self[0x1c0];
                                    if (rotorSpeed > 0.15f) {
                                        FUN_0034ac70(this, pt, &outImpulse);
                                        f32 forceMult = self[0x35] * D_0048a1bc;
                                        CPhysical_ApplyTurnForce(forceMult * tangX, forceMult * tangY, forceMult * tangZ,
                                                     rX, rY, rZ, this);
                                        self[0x1c0] = 0.15f;
                                    } else if (rotorSpeed < 0.075f && rotorSpeed > 0.0f) {
                                        self[0x1c0] = -rotorSpeed;
                                    }
                                }
                                f32 dmg = D_0048a1c0 * self[0x34] * 0.00033333333f;
                                f32 maxDmg = (dmg < outImpulse ? outImpulse : dmg) * damageMultiplier;
                                if (self[0x43] < maxDmg) {
                                    *reinterpret_cast<s16*>(reinterpret_cast<u8*>(this) + 0x132) = 0;
                                    *reinterpret_cast<CEntity**>(self + 0x54) = entity;
                                    self[0x43] = maxDmg;
                                    CEntity_RegisterReference(entity, self + 0x54);
                                    self[0x48] = norm[0];
                                    self[0x49] = norm[1];
                                    self[0x4a] = norm[2];
                                    self[0x4b] = norm[3];
                                }
                            }
                        }
                        if (hadCollision && !entity->IsPed()) {
                            Audio_ReportCollision(50.0f, 0.09f, D_00520d60, this, entity, 10, 1);
                        }
                        self[0x38] = savedElasticity;
                    }
                }
            }
        }
    }
    return hit;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003ee308);
extern "C" {
#endif

} // extern "C"

INCLUDE_ASM("asm/nonmatchings/vehicle", func_003EEE20);

extern "C" {

#ifdef NON_MATCHING
struct SObjWithAtomic14 {
    u8 m_pad00[0x14];
    u8* m_pAtomic; // 0x14
};
void CVehicle_SetAtomicFlagCB(void* unused, SObjWithAtomic14* obj) __asm__("FUN_003eee30");
void CVehicle_SetAtomicFlagCB(void* unused, SObjWithAtomic14* obj) {
    u8* atomic = obj->m_pAtomic;
    atomic[2] |= 0x40;
    FUN_00120c40(atomic, &func_003EEE20);
}
#else
void FUN_003eee30(void* unused, void* obj) {
    u8* atomic = *(u8**)((u8*)obj + 0x14);
    atomic[2] |= 0x40;
    FUN_00120c40(atomic, &func_003EEE20);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CVehicle::UpdateClumpAlpha() {
    s32 alpha = CVisibilityPlugins_GetClumpAlpha(m_pRwObject);
    if (m_bFadeOut) {
        alpha -= 8;
        if (alpha < 0) {
            alpha = 0;
        }
    } else if (alpha < 255) {
        alpha += 16;
        if (alpha > 255) {
            alpha = 255;
        }
    }
    CVisibilityPlugins_SetClumpAlpha(m_pRwObject, alpha);
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003eee68);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
bool CVehicle::IsClearToDriveAway() {
    CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[m_nModelIndex];
    CColModel* colModel = modelInfo->GetColModel();
    f32 dist = (colModel->m_boundBox.m_vecMax.y - colModel->m_boundBox.m_vecMin.y) * 0.5f + 3.0f;
    CVectorPad endPos = m_matrix.pos + m_matrix.up * dist;
    CColPoint colPoint;
    CEntity* hitEntity = NULL;
    if (CWorld_ProcessLineOfSight(&endPos, &m_matrix.pos, &colPoint, &hitEntity, 1, 1, 0, 0) == 0 || hitEntity == this) {
        return true;
    }
    return false;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003eeee0);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CVehicle::MakeNonDraggedPedsLeaveVehicle(CPed* ped1, CPed* ped2, CPed** player, CPed** cop) {
    const s32 OBJECTIVE_LEAVE_CAR = 0x10;

    *player = NULL;
    *cop = NULL;
    if (ped1->IsPlayer() && ped2->m_nPedType == PEDTYPE_COP &&
        ped1->m_nWantedLevel > 0 && ped2->m_pedInObjective == ped1) {
        *player = ped1;
        *cop = ped2;
        return;
    }

    CPed* peds[12];
    CPed* peds2[12];
    CPed* peds3[12];
    s32 numPeds = 0;
    s32 numPeds2 = 0;
    bool ped1IsDriver = (ped1 == m_pDriver);
    for (s32 i = 0; i < (s32)m_nMaxPassengers; i++) {
        if (GetPassenger(i) != NULL && GetPassenger(i) != ped1) {
            bool bStayInCar = GetPassenger(i)->bStayInCarOnJack;
            if (!ped2->IsPlayer()) {
                struct {
                    u32 m_nUnused;
                    CPed* m_pPed;
                } doorInfo;
                FUN_002fcc80(&doorInfo, this, ped2->m_vehDoor);
                if (doorInfo.m_pPed == ped1) {
                    bStayInCar = false;
                }
            }
            if (!bStayInCar) {
                peds[numPeds++] = GetPassenger(i);
                if (i > 0 || ped1IsDriver) {
                    peds2[numPeds2++] = GetPassenger(i);
                }
            }
        }
    }

    s32 numPeds3 = 0;
    for (s32 i = 0; i < numPeds; i++) {
        CPed* p = peds[i];
        if (p->IsPlayer() && ped2->m_nPedType == PEDTYPE_COP &&
            p->m_nWantedLevel > 0 && ped2->m_pedInObjective == p) {
            *player = p;
            *cop = ped2;
            return;
        }
        peds3[numPeds3++] = p;
    }

    s32 time = 0x708;
    for (s32 i = 0; i < numPeds3; i++) {
        CPed* p = peds3[i];
        p->m_leaveCarTimer = CTimer::GetTimeInMilliseconds() + time;
        if (!p->bStayInCarOnJack) {
            SetPedObjectiveWithTarget(p, OBJECTIVE_LEAVE_CAR, this);
            time += (Mul64(GetRandomNumber(), 300) & 0x7fffffff) + 300;
        }
    }

    if (m_vehType == 0 && numPeds2 > 0 &&
        (FUN_00443bc8(GetRandomNumber(), 2) & 0x7fffffff) == 0) {
        for (s32 i = 0; i < numPeds2; i++) {
            CPed* p = peds2[i];
            if (p->m_nPedType == PEDTYPE_PROSTITUTE ||
                p->m_nPedType == PEDTYPE_CIVFEMALE ||
                (FUN_00443bc8(GetRandomNumber(), 2) & 0x7fffffff) == 0) {
                p->m_leaveCarTimer = CTimer::GetTimeInMilliseconds() + 10000;
                if (p->b1A4_2) {
                    p->bHeldHostageInCar = true;
                }
                p->bFleeAfterExitingCar = true;
            }
        }
    }
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003ef018);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CVehicle::HeliDustGenerate(f32 radius, f32 ground, CVehicle* heli, u32 rnd) {
    const u8 SURFACE_WATER = 0x13;

    if (heli == NULL) return;

    f32 dustSize = 0.0f;
    f32 baseSize = 1.0f;
    f32 offset = 1.0f;
    if (heli->m_nModelIndex == -0x3cb || heli->m_nModelIndex == -0x3cc) {
        radius = 3.0f;
        dustSize = 0.04f;
        baseSize = 0.07f;
        offset = 0.3f;
    }

    f32 centerX = heli->m_matrix.pos.x;
    f32 centerY = heli->m_matrix.pos.y;
    f32 centerZ = heli->m_matrix.pos.z;
    if (heli->IsVehicle() && heli->m_vehType == 0) {
        f32 height = centerZ - ground;
        centerX -= heli->m_matrix.at.x * height * offset * 0.5f;
        centerY -= heli->m_matrix.at.y * height * offset * 0.5f;
    }

    u32 remaining = 0;
    f32 particleZ = -101.0f;
    u8 surface = 1;
    for (u32 i = 0; i < rnd + 0x20; i++) {
        f32 angle = (f32)i * 0.19634955f;
        f32 sx = radius * GameCos(angle);
        f32 sy = radius * GameSin(angle);
        f32 pos[4] = { sx + centerX, sy + centerY, centerZ, 0.0f };
        f32 dir[4] = { sx * 0.01f, sy * 0.01f, 0.01f, 0.0f };
        if (i < 0x20 && i == ((CTimer::GetFrameCounter() & 7) << 2)) {
            CColPoint colPoint;
            CEntity* hitEntity;
            if (CWorld_ProcessVerticalLine(ground - 10.0f, pos, &colPoint, &hitEntity, 1, 0, 0, 0, 1, 0, NULL, 0) == 0) {
                remaining = 0;
            } else {
                remaining = rnd & 0xff;
                particleZ = colPoint.m_vecPosition.z;
                surface = colPoint.m_nSurfaceTypeB;
            }
            f32 waterLevel = 0.0f;
            if (CWaterLevel_GetWaterLevel(pos[0], pos[1], pos[2], &waterLevel, 0) != 0 && particleZ < waterLevel) {
                surface = SURFACE_WATER;
                remaining = rnd & 0xff;
                particleZ = waterLevel;
            }
        }
        if (remaining != 0) {
            pos[2] = particleZ;
            if (surface == SURFACE_WATER) {
                f32 splashSize = CTimeCycle_GetParticleColour(0.25f, 0.3f, D_00486838, 8, 0x20);
                u32 colour = 0x20ffffff;
                if ((remaining & 1) == 0) {
                    dir[0] += RandFloat01() * 0.2f - 0.1f;
                    dir[1] += RandFloat01() * 0.2f - 0.1f;
                    dir[2] += 0.5f;
                    CParticle_AddParticleColor(radius * baseSize * 0.3f, 0x2c, pos, dir, 0, &splashSize,
                                 (s32)(RandFloat01() * 10.0f), (s32)(RandFloat01() * 90.0f), 1);
                } else {
                    CParticle_AddParticleColor(radius * baseSize * 0.25f, 0x1f, pos, dir, 0, &colour, 0, 0, 0);
                }
            } else {
                u32 colour = 0x2000000a;
                if (centerZ - particleZ < 20.0f) {
                    CParticle_AddParticleColor(dustSize, 0x35, pos, dir, 0, &colour, 0, 0, 0);
                }
            }
            remaining = (remaining - 1) & 0xff;
        }
    }
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003ef3b8);
extern "C" {
#endif

} // extern "C"

#ifdef NON_MATCHING
extern "C" void CVehicle_NoOp(void) __asm__("FUN_003ef900");
extern "C" void CVehicle_NoOp(void) {
}
#else
extern "C" void FUN_003ef900(void) {
}
#endif

INCLUDE_ASM("asm/nonmatchings/vehicle", func_003EF908);

extern "C" {

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void OccupantsReactToDamage(CVehicle* veh, CEntity* damagedBy) {
    const s32 OBJECTIVE_KILL_CHAR_ON_FOOT = 8;
    const s32 OBJECTIVE_LEAVE_CAR = 0x10;
    const s32 SOUND_PED_FLEE_SPRINT = 0x77;

    if (veh->m_nVehicleCreatedBy != RANDOM_VEHICLE || veh->m_vehType == 1) return;
    if (veh->m_nEntityStatus != STATUS_SIMPLE && veh->m_nEntityStatus != STATUS_PHYSICS) return;

    s16 model = veh->m_nModelIndex;
    if (veh->m_bIsLawEnforcer || model == 0x105 || model == 0xdb ||
        model == 0xcf || model == 0xea) {
        if (damagedBy == FindPlayerPed()) {
            CPed_SetWantedLevelNoDrop(FindPlayerPed(), 1);
            return;
        }
    }

    CPed* driver = veh->m_pDriver;
    if (driver != NULL && driver->CharCreatedBy != CPed::MISSION_CHAR) {
        s32 pedType = driver->m_nPedType;
        if (pedType >= PEDTYPE_GANG1 && pedType <= PEDTYPE_GANG9 &&
            damagedBy == FindPlayerPed()) {
            s32 delay = 200;
            SetPedObjectiveWithTarget(driver, OBJECTIVE_KILL_CHAR_ON_FOOT, damagedBy);
            for (s32 i = 0; i < (s32)veh->m_nMaxPassengers; i++) {
                if (veh->GetPassenger(i) != NULL &&
                    veh->GetPassenger(i)->m_objective != OBJECTIVE_KILL_CHAR_ON_FOOT &&
                    veh->GetPassenger(i)->CharCreatedBy != CPed::MISSION_CHAR) {
                    SetPedObjectiveWithTarget(veh->GetPassenger(i), OBJECTIVE_KILL_CHAR_ON_FOOT, damagedBy);
                    veh->GetPassenger(i)->m_objectiveTimer = CTimer::GetTimeInMilliseconds() + delay;
                    delay += 200;
                }
            }
            return;
        }
    }

    if (veh->AutoPilot.m_nDrivingStyle == DRIVINGSTYLE_PLOUGH_THROUGH ||
        (RandFloat01() > 0.5f && veh->AutoPilot.m_nCarMission == MISSION_CRUISE)) {
        if (driver != NULL && driver->m_objective != OBJECTIVE_LEAVE_CAR) {
            if (veh->AutoPilot.m_nDrivingStyle != DRIVINGSTYLE_PLOUGH_THROUGH) {
                veh->AutoPilot.m_nCruiseSpeed = (s8)(s32)((f32)veh->AutoPilot.m_nCruiseSpeed * 1.5f);
            }
            veh->AutoPilot.m_nDrivingStyle = DRIVINGSTYLE_PLOUGH_THROUGH;
        }
        return;
    }

    if (driver != NULL && driver->CharCreatedBy != CPed::MISSION_CHAR && veh->m_vehType != 4) {
        driver->bFleeAfterExitingCar = true;
        SetPedObjectiveWithTarget(driver, OBJECTIVE_LEAVE_CAR, veh);
        CPed_Say(driver, SOUND_PED_FLEE_SPRINT);
    }
    s32 delay = 200;
    for (s32 i = 0; i < (s32)veh->m_nMaxPassengers; i++) {
        if (veh->GetPassenger(i) != NULL &&
            veh->GetPassenger(i)->m_objective != OBJECTIVE_LEAVE_CAR &&
            veh->GetPassenger(i)->CharCreatedBy != CPed::MISSION_CHAR) {
            veh->GetPassenger(i)->bFleeAfterExitingCar = true;
            SetPedObjectiveWithTarget(veh->GetPassenger(i), OBJECTIVE_LEAVE_CAR, veh);
            veh->GetPassenger(i)->m_objectiveTimer = CTimer::GetTimeInMilliseconds() + delay;
            delay += 200;
            CPed_Say(veh->GetPassenger(i), SOUND_PED_FLEE_SPRINT);
        }
    }
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003ef910);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
s32 CVehicle_IsOpenTopCar(CVehicle* veh) {
    u32 flags = static_cast<tHandlingData*>(veh->m_pHandlingData)->m_nModelFlags;
    if ((flags & 0x4000) == 0) return 0;
    return (flags & 0x200) == 0;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003efd00);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CVehicle::StartPedEnterCarAnim(CPed* ped, s32 door) {
    const bool bIsNotVan = !m_bIsVan;
    const bool bIsRearOrRightDoor = (u32)(door - 4) > 1;
    tHandlingData* handling = static_cast<tHandlingData*>(m_pHandlingData);

    if (!IsDoorMissingVirtual(door)) {
        if (!IsDoorFullyOpenVirtual(door)) {
            if (!CanPedOpenLocks(ped)) {
                if (D_0048f048 == 0) {
                    CAnimManager_Alloc();
                }
                s32 anim = (door == DOOR_FRONT_LEFT || door == DOOR_REAR_LEFT) ? 0x44 : 0x58;
                CPed_SetVehicleAnim(ped, CAnimManager_AddAnimation(D_0048f048, ped->m_pRwObject, 0, anim));
                ped->m_nPedFlags0 |= 0x0020000000000000ULL;
                DirectlyEnqueueSample(D_00514a90, 0x43, 0, 0, 1, 12000, 0x7f, 4);
            } else {
                AutoPilot.m_nCruiseSpeed = 0;
                if (door == DOOR_FRONT_LEFT || door == DOOR_REAR_LEFT) {
                    if (bIsNotVan || bIsRearOrRightDoor) {
                        if (!m_bIsBus) {
                            if (ped->m_objective == 0x12 && m_pDriver != NULL &&
                                !m_bLowVehicle && m_pDriver->m_nPedState == CPed::PED_DRIVING) {
                                if (D_0048f048 == 0) {
                                    CAnimManager_Alloc();
                                }
                                CPed_SetVehicleAnim(ped, CAnimManager_AddAnimation(D_0048f048, ped->m_pRwObject, 0, 0x3f));
                                CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), (void*)&OnEnterCarTaskComplete, ped);
                                CPed* player = NULL;
                                CPed* cop = NULL;
                                MakeNonDraggedPedsLeaveVehicle(m_pDriver, ped, &player, &cop);
                                if (player != NULL && cop != NULL) {
                                    cop->QuitEnteringCar();
                                    CCopPed_SetArrestPlayer(cop, player);
                                }
                                CPed* drv = m_pDriver;
                                if (player == drv) {
                                    return;
                                }
                                SetBeingDraggedFromCar(drv, this, ped->m_vehDoor, 1);
                                if (CPed_IsGangMember(m_pDriver) != 0) {
                                    NotifyTargetPedJacked(m_pDriver, ped);
                                }
                                return;
                            }
                            if (handling->m_bNoDoors ||
                                (IsOpenTopCarVirtual() && FUN_003ea5d0(this) == 0 &&
                                 m_pDriver == NULL && ped->m_objective == 0x12)) {
                                if (D_0048f048 == 0) {
                                    CAnimManager_Alloc();
                                }
                                CPed_SetVehicleAnim(ped, CAnimManager_AddAnimation(D_0048f048, ped->m_pRwObject, 0, 0x4d));
                                CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), (void*)&OnEnterCarTaskComplete, ped);
                                return;
                            }
                            if (D_0048f048 == 0) {
                                CAnimManager_Alloc();
                            }
                            CPed_SetVehicleAnim(ped, CAnimManager_AddAnimation(D_0048f048, ped->m_pRwObject, 0, 0x43));
                        } else {
                            if (D_0048f048 == 0) {
                                CAnimManager_Alloc();
                            }
                            CPed_SetVehicleAnim(ped, CAnimManager_AddAnimation(D_0048f048, ped->m_pRwObject, 2, 0xb6));
                        }
                    } else {
                        if (D_0048f048 == 0) {
                            CAnimManager_Alloc();
                        }
                        CPed_SetVehicleAnim(ped, CAnimManager_AddAnimation(D_0048f048, ped->m_pRwObject, 1, 0xae));
                    }
                } else if (bIsNotVan || bIsRearOrRightDoor) {
                    if (!m_bIsBus) {
                        if (D_0048f048 == 0) {
                            CAnimManager_Alloc();
                        }
                        CPed_SetVehicleAnim(ped, CAnimManager_AddAnimation(D_0048f048, ped->m_pRwObject, 0, 0x57));
                    } else {
                        if (D_0048f048 == 0) {
                            CAnimManager_Alloc();
                        }
                        CPed_SetVehicleAnim(ped, CAnimManager_AddAnimation(D_0048f048, ped->m_pRwObject, 2, 0xb7));
                    }
                } else {
                    if (D_0048f048 == 0) {
                        CAnimManager_Alloc();
                    }
                    CPed_SetVehicleAnim(ped, CAnimManager_AddAnimation(D_0048f048, ped->m_pRwObject, 1, 0xb2));
                }
            }
            if (CPed_GetVehicleAnim(ped) != NULL) {
                CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), (void*)&OnPullOutTaskComplete, ped);
            } else {
                OnPullOutTaskComplete(NULL, ped);
            }
            return;
        }
    }

    AutoPilot.m_nCruiseSpeed = 0;
    if (ped->m_nPedState == 0x3b ||
        ((handling->m_nModelFlags & 0x4000) != 0 && m_pDriver != NULL) ||
        (m_nMaxPassengers == 0 && m_pDriver != NULL && door == DOOR_FRONT_RIGHT)) {
        OnPullOutTaskComplete(NULL, ped);
        return;
    }
    if (D_0048f048 == 0) {
        CAnimManager_Alloc();
    }

    s32 group = 0;
    s32 anim = 0;
    if (door == DOOR_FRONT_LEFT || door == DOOR_REAR_LEFT) {
        if (!bIsNotVan && !bIsRearOrRightDoor) {
            group = 1;
            anim = 0xaf;
        } else if (m_bIsBus) {
            group = 2;
            anim = 0xb8;
        } else if (m_bLowVehicle) {
            group = 0;
            anim = 0x48;
        } else if (CVehicle_IsOpenTopCar(this) != 0) {
            group = 0;
            anim = 0x4e;
        } else {
            group = 0;
            anim = 0x47;
        }
    } else {
        if (!bIsNotVan && !bIsRearOrRightDoor) {
            group = 1;
            anim = 0xb3;
        } else if (m_bIsBus) {
            group = 2;
            anim = 0xb9;
        } else if (m_bLowVehicle) {
            group = 0;
            anim = 0x5c;
        } else if (CVehicle_IsOpenTopCar(this) != 0) {
            group = 0;
            anim = 0x4f;
        } else {
            group = 0;
            anim = 0x5b;
        }
    }
    CPed_SetVehicleAnim(ped, CAnimManager_AddAnimation(D_0048f048, ped->m_pRwObject, group, anim));
    CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), (void*)&OnEnterCarTaskComplete, ped);
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003efd28);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CVehicle::PlayPedDoorCloseAnim(CPed* ped) {
    const s32 doorComp = ped->m_vehDoor;
    const bool bVanRearDoor = m_bIsVan && (doorComp == CAR_DOOR_LR || doorComp == CAR_DOOR_RR);
    if (D_0048f048 == 0) {
        CAnimManager_Alloc();
    }

    s32 group = 0;
    s32 anim = 0;
    if (doorComp == CAR_DOOR_LF || doorComp == CAR_DOOR_LR) {
        if (bVanRearDoor) {
            group = 1;
            anim = 0xaf;
        } else if (m_bIsBus) {
            group = 2;
            anim = 0xb8;
        } else if (m_bLowVehicle) {
            group = 0;
            anim = 0x48;
        } else {
            group = 0;
            anim = 0x47;
        }
        CPed_SetVehicleAnim(ped, CAnimManager_AddAnimation(D_0048f048, ped->m_pRwObject, group, anim));
    } else {
        if (bVanRearDoor) {
            group = 1;
            anim = 0xb3;
        } else if (m_bIsBus) {
            group = 2;
            anim = 0xb9;
        } else if (m_bLowVehicle) {
            group = 0;
            anim = 0x5c;
        } else {
            group = 0;
            anim = 0x5b;
        }
        CPed_SetVehicleAnim(ped, CAnimManager_AddAnimation(D_0048f048, ped->m_pRwObject, group, anim));

        CPed* occupant = NULL;
        if (doorComp == CAR_DOOR_RF) {
            occupant = GetPassenger(0);
            if (occupant == NULL && ped->m_objective == 0x12) {
                occupant = m_pDriver;
            }
        } else if (doorComp == CAR_DOOR_RR) {
            occupant = GetPassenger(2);
        } else if (doorComp == CAR_DOOR_LF) {
            occupant = m_pDriver;
        } else if (doorComp == CAR_DOOR_LR) {
            occupant = GetPassenger(1);
        }
        if (doorComp == CAR_DOOR_RF && occupant != NULL && !m_bIsBus) {
            SetPedObjectiveWithTarget(occupant, 0x10, this);
        }
    }
    CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), (void*)&OnEnterCarTaskComplete, ped);
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003f04c8);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CVehicle::PlayPedDoorOpenAnim(CPed* ped) {
    s32 group = 0;
    s32 anim = 0;
    const bool bLeftDoor = (ped->m_vehDoor == CAR_DOOR_LF || ped->m_vehDoor == CAR_DOOR_LR);
    if (CVehicle_IsOpenTopCar(this) == 0) {
        if (bLeftDoor) {
            if (m_vehType == 2) {
                group = GetAnimGroupIdVirtual();
                anim = 0xd0;
            } else if (m_bLowVehicle) {
                anim = 0x48;
            } else {
                anim = 0x47;
            }
        } else {
            if (m_vehType == 2) {
                group = GetAnimGroupIdVirtual();
                anim = 0xd1;
            } else if (m_bLowVehicle) {
                anim = 0x5c;
            } else {
                anim = 0x5b;
            }
        }
    } else {
        anim = bLeftDoor ? 0x4e : 0x4f;
    }
    if (D_0048f048 == 0) {
        CAnimManager_Alloc();
    }
    CPed_SetVehicleAnim(ped, CAnimManager_AddAnimation(D_0048f048, ped->m_pRwObject, group, anim));
    CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), (void*)&OnEnterCarTaskComplete, ped);
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003f07f8);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90 (combined with func_003F17BC tail)
CPed* CVehicle::RemoveOccupant(u32 weaponType, u8 direction, CPed* ped, s32 bGetBackOn) {
    enum {
        WEAPONTYPE_UNARMED = 0,
        WEAPONTYPE_RAMMEDBYCAR = 0x2a,
        WEAPONTYPE_DROWNING = 0x2e,
        WEAPONTYPE_FALL = 0x2f,
        WEAPONTYPE_UNIDENTIFIED = 0x30,
    };
    enum {
        OBJECTIVE_LEAVE_CAR = 0x10,
        OBJECTIVE_ENTER_CAR_AS_PASSENGER = 0x11,
        OBJECTIVE_ENTER_CAR_AS_DRIVER = 0x12,
        OBJECTIVE_WANDER = 0x2f,
    };

    if (ped == NULL) {
        return NULL;
    }

    if (ped->IsPlayer() == 0) {
        if (bGetBackOn == 0) {
            if (ped->m_leader == NULL) {
                if ((ped->m_nPedFlags2 & 0x0000000800000000ULL) == 0) {
                    s32 objective = (m_pDriver == ped) ? OBJECTIVE_ENTER_CAR_AS_DRIVER
                                                       : OBJECTIVE_ENTER_CAR_AS_PASSENGER;
                    SetPedObjectiveWithTarget(ped, objective, this);
                } else {
                    SetPedObjective(ped, 0);
                }
            }
        } else {
            CPedStats* stats = ped->m_pedStats;
            if (stats->m_fear < stats->m_temper) {
                if (ped->CharCreatedBy != CPed::MISSION_CHAR &&
                    ped->m_pMyVehicle->m_nVehicleCreatedBy != MISSION_VEHICLE &&
                    FindPlayerPed()->m_carInObjective == ped->m_pMyVehicle &&
                    CTheScripts_IsPlayerOnAMission() == 0) {
                    SetPedObjectiveWithTarget(ped, OBJECTIVE_ENTER_CAR_AS_DRIVER, ped->m_pMyVehicle);
                    goto after_objective;
                }
                if (ped->m_pedStats->m_fear < ped->m_pedStats->m_temper) {
                    if (ped->CharCreatedBy == CPed::MISSION_CHAR ||
                        ped->m_pMyVehicle->m_nVehicleCreatedBy == MISSION_VEHICLE ||
                        CTheScripts_IsPlayerOnAMission() != 0) {
                        goto after_objective;
                    }
                    SetPedObjectiveWithTarget(ped, OBJECTIVE_ENTER_CAR_AS_DRIVER, ped->m_pMyVehicle);
                    goto after_objective;
                }
            }
            if (ped->CharCreatedBy != CPed::MISSION_CHAR &&
                ped->m_pMyVehicle->m_nVehicleCreatedBy != MISSION_VEHICLE &&
                CTheScripts_IsPlayerOnAMission() == 0) {
                SetPedObjective(ped, OBJECTIVE_WANDER);
                ped->m_nPathDir = (u8)(s32)((Mul64(GetRandomNumber(), 8) << 1) >> 32);
            }
        }
    }

after_objective:
    if (ped->IsPed()) {
        for (CAnimBlendAssociation* assoc = RpAnimBlendClumpGetFirstAssociation(ped->m_pRwObject, 0x2000);
             assoc != NULL;
             assoc = RpAnimBlendGetNextAssociation(assoc, 0x2000)) {
            assoc->m_nFlags |= 4;
        }
    }

    ped->SetPedState(1);
    if (D_0048f048 == 0) {
        CAnimManager_Alloc();
    }
    CAnimManager_BlendAnimation(100.0f, D_0048f048, ped->m_pRwObject, ped->m_animGroup, 6);
    ped->m_vehDoor = CAR_DOOR_LF;
    CPed::PedSetOutCarCB(NULL, ped);
    ped->SetMoveState(1);

    if (GetUp().z < 0.0f) {
        ped->SetHeading(NormaliseAngle(GetForward().Heading() + 3.1415927f));
    } else {
        ped->SetHeading(GetForward().Heading());
    }

    const f32 massRatio = ped->m_fMass / m_fMass;
    const f32 damageScale = massRatio * -0.6f * m_fDamageImpulse;
    s32 anim = 0x10;
    CVectorPad collisionPos;

    switch (weaponType) {
    case WEAPONTYPE_UNARMED:
    case WEAPONTYPE_UNIDENTIFIED:
        ped->SetFrictionMoveSpeed(m_vecFrictionMoveSpeed);
        anim = 0xad;
        ped->m_pCollidingEntity = this;
        break;

    case WEAPONTYPE_RAMMEDBYCAR: {
        ped->SetFrictionMoveSpeed(m_vecFrictionMoveSpeed);
        CVectorPad force;
        force.x = damageScale * DamageNormal().x;
        force.y = damageScale * DamageNormal().y;
        force.z = 8.0f + RandFloat01() * (15.0f - 8.0f);
        ped->ApplyMoveForce(force.x, force.y, force.z);
        ped->m_pCollidingEntity = this;
        switch (direction) {
        case 0: anim = 0x1e; break;
        case 1: anim = 0x1b; break;
        case 2: anim = 0x1c; break;
        case 3: anim = 0x1a; break;
        }
        ped->bKnockedOffBike = true;
        if (ped->IsPlayer()) {
            CPed_Say(ped, 0x67);
        }
        break;
    }

    case WEAPONTYPE_DROWNING: {
        CVectorPad speed;
        speed.x = m_vecFrictionMoveSpeed.x * 0.2f;
        speed.y = m_vecFrictionMoveSpeed.y * 0.2f;
        speed.z = 0.0f;
        speed.pad = 0.0f;
        ped->SetFrictionMoveSpeed(speed);
        anim = 0x8b;
        ped->m_pCollidingEntity = this;

        RwRGBA color;
        f32 dirRed = gTimeCycle->m_fCurrentDirectionalRed * 0.5f;
        f32 dirGreen = gTimeCycle->m_fCurrentDirectionalGreen * 0.5f;
        f32 dirBlue = gTimeCycle->m_fCurrentDirectionalBlue * 0.5f;
        color.red = (u8)(s32)((gTimeCycle->m_fCurrentAmbientRed_Obj + dirRed) * 255.0f * 0.5f);
        color.green = (u8)(s32)((gTimeCycle->m_fCurrentAmbientGreen_Obj + dirGreen) * 255.0f * 0.5f);
        color.blue = (u8)(s32)((gTimeCycle->m_fCurrentAmbientBlue_Obj + dirBlue) * 255.0f * 0.5f);
        s32 alpha = (s32)((Mul64(GetRandomNumber(), 0x30) << 1) >> 32) + 0x30;
        color.alpha = (u8)alpha;

        DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, ped->m_audioEntityId, 0xa4);

        CVectorPad splashPos = ped->m_matrix.pos + ped->m_vecFrictionMoveSpeed * 2.2f;
        f32 waterZ = 0.0f;
        if (CWaterLevel_GetWaterLevel(splashPos.x, splashPos.y, splashPos.z, &waterZ, 0) != 0) {
            splashPos.z = waterZ;
        }
        CVectorPad splashDir;
        splashDir.x = 0.0f;
        splashDir.y = 0.0f;
        splashDir.z = 0.1f;
        splashDir.pad = 0.0f;
        CParticleObject::AddObject(POBJECT_PED_WATER_SPLASH, splashPos, splashDir, 0.0f,
                                   200, color, true);
        break;
    }

    case WEAPONTYPE_FALL: {
        ped->SetFrictionMoveSpeed(m_vecFrictionMoveSpeed);
        CVectorPad force;
        force.x = damageScale * DamageNormal().x;
        force.y = damageScale * DamageNormal().y;
        force.z = 3.0f + RandFloat01() * 8.0f;
        ped->ApplyMoveForce(force.x, force.y, force.z);
        ped->m_pCollidingEntity = this;
        switch (direction) {
        case 0: anim = 0x1e; break;
        case 1: anim = 0x1b; break;
        case 2: anim = 0x79; break;
        case 3: anim = 0x1a; break;
        }
        if (m_vehType == 6 || m_vehType == 8) {
            if (static_cast<CBike*>(this)->m_nWheelsOnGround == 0) {
                ped->bKnockedOffBike = true;
            }
        }
        if (m_vehType == 9) {
            anim = 0x1a;
        }
        break;
    }

    default:
        if (direction == 0) {
            ped->SetFrictionMoveSpeed(0.0f, 0.0f, 0.1f);
            anim = 0x79;
            if (m_vecFrictionMoveSpeed.MagnitudeSqr() < 0.09f) {
                CVectorPad force = GetForward() * -6.0f + GetUp() * 5.0f;
                ped->ApplyMoveForce(force.x, force.y, force.z);
            }
            ped->m_pCollidingEntity = this;
        } else if (direction < 3) {
            if (m_vecFrictionMoveSpeed.MagnitudeSqr() > 0.09f) {
                anim = 0x1d;
                ped->SetFrictionMoveSpeed(m_vecFrictionMoveSpeed * 0.3f);
                CVectorPad force = GetRight() * 6.0f + GetUp() * 5.0f;
                ped->ApplyMoveForce(force.x, force.y, force.z);
            } else {
                anim = 0x1a;
                ped->SetFrictionMoveSpeed(m_vecFrictionMoveSpeed);
                CVectorPad force = GetRight() * 8.0f + GetUp() * 4.0f;
                ped->ApplyMoveForce(force.x, force.y, force.z);
            }
        } else if (direction == 3) {
            if (m_vecFrictionMoveSpeed.MagnitudeSqr() > 0.09f) {
                anim = 0x1f;
                ped->SetFrictionMoveSpeed(m_vecFrictionMoveSpeed * 0.3f);
                CVectorPad force = GetRight() * -6.0f + GetUp() * 5.0f;
                ped->ApplyMoveForce(force.x, force.y, force.z);
            } else {
                anim = 0x1b;
                ped->SetFrictionMoveSpeed(m_vecFrictionMoveSpeed);
                CVectorPad force = GetRight() * -8.0f + GetUp() * 4.0f;
                ped->ApplyMoveForce(force.x, force.y, force.z);
            }
        }
        break;
    }

    if (weaponType == WEAPONTYPE_DROWNING) {
        ped->bIsStanding = false;
        ped->bWasStanding = false;
        ped->bIsInTheAir = true;
        ped->m_bIsInWater = true;
        ped->m_bTouchingWater = true;
        if (D_0048f048 == 0) {
            CAnimManager_Alloc();
        }
        CAnimManager_BlendAnimation(4.0f, D_0048f048, ped->m_pRwObject, 0, 0x8b);
    } else if (weaponType != 0) {
        if (ped->m_fHealth > 0.0f) {
            ped->SetFall(1000, anim, 0);
        } else {
            CPed_SetDie(4.0f, 0.0f, ped, anim, 0);
        }
        ped->bIsStanding = false;
    }

    bool hitWorld = false;
    collisionPos = ped->m_matrix.pos;
    collisionPos.z += 0.5f;
    if (CWorld_TestSphereAgainstWorld(0.4f, &collisionPos, 0, 1, 0, 0, 0, 0, 0) != 0) {
        hitWorld = true;
    }
    if (!hitWorld) {
        collisionPos = ped->m_matrix.pos;
        collisionPos.z += 0.8f;
        if (CWorld_TestSphereAgainstWorld(0.4f, &collisionPos, 0, 1, 0, 0, 0, 0, 0) != 0) {
            hitWorld = true;
        }
    }
    CVectorPad basePos;
    if (!hitWorld) {
        basePos = ped->m_matrix.pos + ped->m_vecFrictionMoveSpeed * CTimer::GetTimeStep();
        collisionPos = basePos;
        collisionPos.z += 0.5f;
        if (CWorld_TestSphereAgainstWorld(0.4f, &collisionPos, 0, 1, 0, 0, 0, 0, 0) != 0) {
            hitWorld = true;
        }
    }
    if (!hitWorld) {
        collisionPos = basePos;
        collisionPos.z += 0.8f;
        if (CWorld_TestSphereAgainstWorld(0.4f, &collisionPos, 0, 1, 0, 0, 0, 0, 0) != 0) {
            hitWorld = true;
        }
    }

    if (hitWorld) {
        CVectorPad testPos = ped->m_matrix.pos;
        CColPoint colPointLocal;
        CEntity* hitEntity = NULL;
        if (CWorld_ProcessVerticalLine(ped->m_matrix.pos.z - 2.0f, &testPos.x, &colPointLocal, &hitEntity,
                         1, 0, 0, 0, 0, 0, NULL, 0) != 0) {
            ped->SetMyVehicle(this);
            FUN_0027a2a8(ped);
            ped->SetMyVehicle(NULL);
        } else {
            ped->m_matrix.pos.x = m_matrix.pos.x;
            ped->m_matrix.pos.y = m_matrix.pos.y;
            ped->m_matrix.pos.z = m_matrix.pos.z - 2.0f;
        }
        ped->m_pCollidingEntity = this;
        ped->bKnockedOffBike = true;
        ped->bHeadStuckInCollision = true;
    } else {
        CVectorPad highPos = ped->m_matrix.pos;
        highPos.z += 1.3f;
        if (CWorld_TestSphereAgainstWorld(0.6f, &highPos, 0, 1, 0, 0, 0, 0, 0) == 0) {
            CVectorPad newPos = ped->m_matrix.pos;
            newPos.z += 0.5f;
            ped->SetPosn(newPos.x, newPos.y, newPos.z);
        }
    }

    ped->SetMyVehicle(NULL);
    return ped;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003f0a58);
extern "C" {
#endif

} // extern "C"

INCLUDE_ASM("asm/nonmatchings/vehicle", func_003F17BC);

extern "C" {

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CVehicle::GetBikeDoorPosition(CVectorPad& out, const CVectorPad& doorOffset, const CVectorPad& doorPos) {
    if (m_vehType == 8) {
        out.x = doorPos.x + doorOffset.x;
        out.y = doorPos.y + doorOffset.y;
        out.z = doorPos.z + doorOffset.z;

        f32 ang = ((-m_matrix.up.x != 0.0f) || (m_matrix.up.y != 0.0f))
            ? CVectorAtan2(-m_matrix.up.x, m_matrix.up.y) : 0.0f;

        CVehicleMatrixAttached mat;
        mat.SetRotateZ(ang);
        mat.Translate(m_matrix.pos.x, m_matrix.pos.y, m_matrix.pos.z);
        out = mat * out;
    } else {
        const CVectorPad& fwd = m_matrix.up;
        CBaseModelInfo* mi = CModelInfo::ms_modelInfoPtrs[m_nModelIndex];
        CColModel* col = mi->GetColModel();
        f32 f9 = (col->m_boundBox.m_vecMax.x < col->m_boundBox.m_vecMax.z)
            ? (col->m_boundBox.m_vecMax.z - col->m_boundBox.m_vecMax.x) : 0.0f;

        f32 dy = doorPos.y - doorOffset.y;
        f32 dz = doorPos.z - doorOffset.z;
        f32 dx = doorPos.x + doorOffset.x +
                 (m_matrix.at.x * fwd.y + m_matrix.at.y * (-fwd.x)) * f9;

        f32 rx = dy * fwd.x + dx * fwd.y + dz * (-fwd.x * fwd.z);
        f32 ry = dy * fwd.y + dx * (-fwd.x) + dz * (-fwd.y * fwd.z);
        f32 rz = dy * fwd.z + dz * (fwd.y * fwd.y + fwd.x * fwd.x);

        out.x = rx + m_matrix.pos.x;
        out.y = ry + m_matrix.pos.y;
        out.z = rz + m_matrix.pos.z;
    }
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003f1b80);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CVehicle::SetRotorMatrix(f32 p1, f32 p2, RwFrame* frame, const CVectorPad* dir, s32 flip) {
    if (frame == NULL) return;

    CVehicleMatrixAttached mat;
    mat.Attach(&frame->modelling);
    CVectorPad savedPos = mat.GetPosition();

    f32 a1 = (((p1 + p2) * 0.5f - dir->z == 0.0f) && (savedPos.y - dir->y == 0.0f))
        ? 0.0f : CVectorAtan2((p1 + p2) * 0.5f - dir->z, savedPos.y - dir->y);
    a1 = -a1;
    f32 a2 = ((p1 - p2 != 0.0f) || (dir->x != 0.0f)) ? CVectorAtan2(p1 - p2, dir->x) : 0.0f;
    if (flip != 0) {
        a1 += 3.1415927f;
    }

    f32 c1 = GameCos(a1);
    f32 s1 = GameSin(a1);
    f32 c2 = GameCos(a2);
    f32 s2 = GameSin(a2);

    mat.right.x = c2;
    mat.right.y = 0.0f;
    mat.right.z = -s2;
    mat.up.x = s2 * s1;
    mat.up.y = c1;
    mat.up.z = c2 * s1;
    mat.at.x = s2 * c1;
    mat.at.y = -s1;
    mat.at.z = c2 * c1;
    mat.pos.x = savedPos.x;
    mat.pos.y = savedPos.y;
    mat.pos.z = savedPos.z;
    mat.UpdateRW();
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003f1fa8);
extern "C" {
#endif

} // extern "C"

#ifdef NON_MATCHING
extern "C" void CVehicle_UnusedStub_003F2338(void) __asm__("func_003F2338");
extern "C" void CVehicle_UnusedStub_003F2338(void) {
}
#else
extern "C" void func_003F2338(void) {
}
#endif

extern "C" {

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CAutomobile::SetComponentVisibility(RwFrame* frame, u32 flags) {
    m_bIsDamaged = true;
    RwFrameForAllObjects(frame, 0x133780, (s32)flags);
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003f2340);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CVehicle::SetComponentRotation(f32 angle, RwFrame* frame, s32 axis, s32 reset) {
    if (frame == NULL) return;

    CVehicleMatrixAttached mat;
    mat.Attach(&frame->modelling);
    CVectorPad savedPos = mat.GetPosition();

    if (reset == 0) {
        if (axis == 2) {
            f32 c = GameCos(angle);
            f32 s = GameSin(angle);
            f32 x = mat.right.x, y = mat.right.y;
            mat.right.x = c * x - s * y;
            mat.right.y = s * x + c * y;
            x = mat.up.x; y = mat.up.y;
            mat.up.x = c * x - s * y;
            mat.up.y = s * x + c * y;
            x = mat.at.x; y = mat.at.y;
            mat.at.x = c * x - s * y;
            mat.at.y = s * x + c * y;
        } else if (axis == 1) {
            f32 c = GameCos(angle);
            f32 s = GameSin(angle);
            f32 x = mat.right.x, z = mat.right.z;
            mat.right.x = c * x + s * z;
            mat.right.z = -s * x + c * z;
            x = mat.up.x; z = mat.up.z;
            mat.up.x = c * x + s * z;
            mat.up.z = -s * x + c * z;
            x = mat.at.x; z = mat.at.z;
            mat.at.x = c * x + s * z;
            mat.at.z = -s * x + c * z;
        } else if (axis == 0) {
            f32 c = GameCos(angle);
            f32 s = GameSin(angle);
            f32 y = mat.right.y, z = mat.right.z;
            mat.right.y = c * y - s * z;
            mat.right.z = s * y + c * z;
            y = mat.up.y; z = mat.up.z;
            mat.up.y = c * y - s * z;
            mat.up.z = s * y + c * z;
            y = mat.at.y; z = mat.at.z;
            mat.at.y = c * y - s * z;
            mat.at.z = s * y + c * z;
        }
    } else {
        if (axis == 2) {
            mat.SetRotateZ(angle);
        } else if (axis == 1) {
            mat.SetRotateY(angle);
        } else if (axis == 0) {
            mat.SetRotateX(angle);
        }
    }

    mat.pos = savedPos;
    mat.UpdateRW();
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003f2380);
extern "C" {
#endif

#ifdef NON_MATCHING
void CMatrix_SetRotateZOnly(f32 angle, CMatrix* matrix) __asm__("FUN_003f2918");
void CMatrix_SetRotateZOnly(f32 angle, CMatrix* matrix) {
    matrix->right.x = GameSin(angle);
    matrix->right.y = -GameCos(angle);
    matrix->right.z = 0.0f;
    matrix->up.x = GameCos(angle);
    matrix->up.y = GameSin(angle);
    matrix->up.z = 0.0f;
    matrix->at.x = 0.0f;
    matrix->at.y = 0.0f;
    matrix->at.z = 1.0f;
}
#else
void FUN_003f2918(f32 ang, f32* m) {
    m[0] = GameSin(ang);
    m[1] = -GameCos(ang);
    m[2] = 0.0f;
    m[4] = GameCos(ang);
    m[5] = GameSin(ang);
    m[6] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = 1.0f;
}
#endif

#ifdef NON_MATCHING
void CVehicle_CleanupHandles(CVehicle* vehicle) __asm__("FUN_003f2990");
void CVehicle_CleanupHandles(CVehicle* vehicle) {
    if (vehicle->m_pUnk170 != NULL) {
        FUN_00178038(vehicle->m_pUnk170);
    }
    if (vehicle->m_pUnk174 != NULL) {
        FUN_00178038(vehicle->m_pUnk174);
    }
}
#else
void FUN_003f2990(void* self) {
    u8* pu = (u8*)self;
    if (*(void**)(pu + 0x170) != 0) FUN_00178038(*(void**)(pu + 0x170));
    if (*(void**)(pu + 0x174) != 0) FUN_00178038(*(void**)(pu + 0x174));
}
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CVehicle::AddWaterSplashes(f32 deltaVolume, const RwRGBA* jetColor, const RwRGBA* splashColor) {
    f32 speed = CVectorSqrt(m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                            m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y);
    if (!m_bIsInWater || speed <= 0.05f || m_matrix.at.z <= 0.0f) {
        return;
    }
    if (CCamera_IsLookingForwardFirstPerson(&TheCamera) != 0 || !IsVisible()) {
        return;
    }
    if (AutoPilot.m_nCarMission == MISSION_CRUISE && (CTimer::m_FrameCounter & 2) != 0) {
        return;
    }

    tBoatHandlingData* handling = static_cast<tBoatHandlingData*>(m_pHandling168);
    CColModel* colModel = CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel();

    f32 splashSize = speed * handling->m_fSplashSizeMult;
    f32 front = colModel->m_boundBox.m_vecMax.y * handling->m_fSplashFrontMult;
    const CVectorPad& right = m_matrix.right;
    const CVectorPad& forward = m_matrix.up;
    const CVectorPad& pos = m_matrix.pos;

    f32 sideOffsetX = handling->m_fSplashSideOffset * right.x;
    f32 sideOffsetY = handling->m_fSplashSideOffset * right.y;
    f32 sideOffsetZ = handling->m_fSplashSideOffset * right.z;
    f32 frontX = front * forward.x;
    f32 frontY = front * forward.y;
    f32 frontZ = front * forward.z;

    CVectorPad splashPosLeft;
    splashPosLeft.x = pos.x + sideOffsetX + frontX;
    splashPosLeft.y = pos.y + sideOffsetY + frontY;
    splashPosLeft.z = pos.z + sideOffsetZ + frontZ + handling->m_fSplashVerticalOffset;

    CVectorPad splashPosRight;
    splashPosRight.x = pos.x - sideOffsetX + frontX;
    splashPosRight.y = pos.y - sideOffsetY + frontY;
    splashPosRight.z = pos.z - sideOffsetZ + frontZ + handling->m_fSplashVerticalOffset;

    f32 sideDirX = speed * handling->m_fSplashRightSpeedMult * right.x;
    f32 sideDirY = speed * handling->m_fSplashRightSpeedMult * right.y;
    f32 sideDirZ = speed * handling->m_fSplashRightSpeedMult * right.z;

    f32 dirBaseX = handling->m_fSplashMoveSpeedMult * m_vecFrictionMoveSpeed.x;
    f32 dirBaseY = handling->m_fSplashMoveSpeedMult * m_vecFrictionMoveSpeed.y;
    f32 dirBaseZ = handling->m_fSplashMoveSpeedMult * m_vecFrictionMoveSpeed.z +
                   handling->m_fSplashUpSpeedMult * speed;

    CVectorPad dirLeft;
    dirLeft.x = dirBaseX + sideDirX;
    dirLeft.y = dirBaseY + sideDirY;
    dirLeft.z = dirBaseZ + sideDirZ;

    CVectorPad dirRight;
    dirRight.x = dirBaseX - sideDirX;
    dirRight.y = dirBaseY - sideDirY;
    dirRight.z = dirBaseZ - sideDirZ;

    f32 tilt = m_vecMoveSpeed.z * 70.0f;
    if (tilt > 0.0f) {
        dirLeft.x += tilt * dirLeft.x;
        dirLeft.y += tilt * dirLeft.y;
        dirLeft.z += tilt * dirLeft.z;
    }
    if (tilt < 0.0f) {
        f32 absTilt = -tilt;
        dirRight.x += absTilt * dirRight.x;
        dirRight.y += absTilt * dirRight.y;
        dirRight.z += absTilt * dirRight.z;
    }

    if (splashSize > 0.75f) {
        splashSize = 0.75f;
    }

    if (AutoPilot.m_nCarMission == MISSION_CRUISE) {
        dirLeft.x *= 1.5f;
        dirLeft.y *= 1.5f;
        dirLeft.z *= 1.5f;
        dirRight.x *= 1.5f;
        dirRight.y *= 1.5f;
        dirRight.z *= 1.5f;
    }

    f32 waterZ = 0.0f;
    dirLeft.z += deltaVolume * 0.0003f;
    CWaterLevel_GetWaterLevel(splashPosLeft.x, splashPosLeft.y, splashPosLeft.z, &waterZ, 1);
    if (splashPosLeft.z - waterZ < 3.0f &&
        CVisibilityPlugins_GetDistanceSquaredFromCamera(&splashPosLeft) <
            TheCamera.GenerationDistMultiplier * TheCamera.GenerationDistMultiplier * 4900.0f) {
        splashPosLeft.z = waterZ;
        CVectorPad scaledDirLeft;
        scaledDirLeft.x = dirLeft.x * 0.75f;
        scaledDirLeft.y = dirLeft.y * 0.75f;
        scaledDirLeft.z = dirLeft.z * 0.75f;
        s32 lifeSpan = (s32)(D_0048A1D4 + dirLeft.z * D_0048A1D0);
        s32 carRotSpeed = (s32)(RandFloat01() * 10.0f);
        s32 carRotAngle = (s32)(RandFloat01() * 90.0f);
        CParticle::AddParticle(PARTICLE_CAR_SPLASH, splashPosLeft, scaledDirLeft, NULL,
                               splashSize + 0.1f, *splashColor,
                               carRotSpeed, carRotAngle, 1, lifeSpan);
        s32 boatRotSpeed = (s32)(RandFloat01() * 0.4f);
        s32 boatRotAngle = (s32)(RandFloat01() * 45.0f);
        CParticle::AddParticle(PARTICLE_BOAT_SPLASH, splashPosLeft, dirLeft, NULL,
                               splashSize, *jetColor,
                               boatRotSpeed, boatRotAngle, 0, lifeSpan);

        CVectorPad sideDir(sideDirX, sideDirY, sideDirZ);
        FUN_00177ac8(m_pUnk174, &splashPosLeft, &dirLeft, &sideDir);
    }

    waterZ = 0.0f;
    dirRight.z += deltaVolume * 0.0003f;
    CWaterLevel_GetWaterLevel(splashPosRight.x, splashPosRight.y, splashPosRight.z, &waterZ, 1);
    if (splashPosRight.z - waterZ < 3.0f &&
        CVisibilityPlugins_GetDistanceSquaredFromCamera(&splashPosRight) <
            TheCamera.GenerationDistMultiplier * TheCamera.GenerationDistMultiplier * 4900.0f) {
        splashPosRight.z = waterZ;
        CVectorPad scaledDirRight;
        scaledDirRight.x = dirRight.x * 0.75f;
        scaledDirRight.y = dirRight.y * 0.75f;
        scaledDirRight.z = dirRight.z * 0.75f;
        s32 lifeSpan = (s32)(D_0048A1D4 + dirRight.z * D_0048A1D0);
        s32 carRotSpeed = (s32)(RandFloat01() * 10.0f);
        s32 carRotAngle = (s32)(RandFloat01() * 90.0f);
        CParticle::AddParticle(PARTICLE_CAR_SPLASH, splashPosRight, scaledDirRight, NULL,
                               splashSize + 0.1f, *splashColor,
                               carRotSpeed, carRotAngle, 1, lifeSpan);
        s32 boatRotSpeed = (s32)(RandFloat01() * 0.4f);
        s32 boatRotAngle = (s32)(RandFloat01() * 45.0f);
        CParticle::AddParticle(PARTICLE_BOAT_SPLASH, splashPosRight, dirRight, NULL,
                               splashSize, *jetColor,
                               boatRotSpeed, boatRotAngle, 0, lifeSpan);

        CVectorPad negSideDir(-sideDirX, -sideDirY, -sideDirZ);
        FUN_00177ac8(m_pUnk170, &splashPosRight, &dirRight, &negSideDir);
    }
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003f29d8);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
extern "C" bool IsSpecialVehicleType(CVehicle* vehicle) __asm__("FUN_003f3300");
bool IsSpecialVehicleType(CVehicle* vehicle) {
    s32 vehType = vehicle->m_vehType;
    if (vehType == 6 || vehType == 1 || vehType == 2 || vehType == 9 || vehType == 8) {
        return true;
    }
    return vehicle->m_nModelIndex == 0xAA;
}

extern "C" u32 GetBoatField428() __asm__("FUN_003f3348");
u32 GetBoatField428() {
    CBoat* boat = static_cast<CBoat*>(CRopes_FindRopeById());
    if (boat != NULL) {
        return static_cast<u32>(boat->m_nUnk428);
    }
    return 0;
}

extern "C" u32 GetBoatField424() __asm__("FUN_003f3370");
u32 GetBoatField424() {
    CBoat* boat = static_cast<CBoat*>(CRopes_FindRopeById());
    if (boat != NULL) {
        return boat->m_nBoatFlags;
    }
    return 0;
}
extern "C" {
#else
s32 FUN_003f3300(void* self) {
    s32 vt = *(s32*)((u8*)self + 0x354);
    if (vt == 6 || vt == 1 || vt == 2 || vt == 9 || vt == 8) return 1;
    if (*(s16*)((u8*)self + 0x56) == 0xaa) return 1;
    return 0;
}

u32 FUN_003f3348(void) {
    u8* p = (u8*)CRopes_FindRopeById();
    if (p != 0) return *(u32*)(p + 0x428);
    return 0;
}

u32 FUN_003f3370(void) {
    u8* p = (u8*)CRopes_FindRopeById();
    if (p != 0) return *(u32*)(p + 0x424);
    return 0;
}
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
u8 CVehicle::ChooseVehicleColour(void) {
    CBaseModelInfo* mi = CModelInfo::GetModelInfo(m_nModelIndex);
    u8 colour = FUN_003952b8(mi, m_aColIndices1, m_aColIndices2);
    m_currentColour2 = (s8)0xFF;
    m_currentColour1 = (s8)colour;
    return colour;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003f3398);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
f32 CVehicle::GetHeightAboveGround() {
    s32 groundFound = 0;
    f32 waterZ = 0.0f;
    f32 groundZ = CWorld::FindGroundZFor3DCoord(m_matrix.pos.x, m_matrix.pos.y,
                                                m_matrix.pos.z, &groundFound);
    if (CWaterLevel_GetWaterLevel(m_matrix.pos.x, m_matrix.pos.y, m_matrix.pos.z, &waterZ, 1) != 0 &&
        groundZ < waterZ) {
        groundZ = waterZ;
    }
    f32 height = m_matrix.pos.z - groundZ;
    if ((m_vehType == 4 || m_vehType == 5) && height > 2.0f) {
        CAutomobile* car = static_cast<CAutomobile*>(this);
        for (s32 i = 0; i < 4; i++) {
            car->m_aWheelColPoints[i].m_nSurfaceTypeB = 0;
        }
    }
    return height;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003f3410);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"
void CVehicle::BumpPedUnderWheel(const CVectorPad* pos) {
    CPed* driver = m_pDriver;
    if (driver == NULL) {
        return;
    }
    if (m_nEntityStatus == STATUS_WRECKED || m_nEntityStatus == STATUS_ABANDONED ||
        GetUp().z < 0.1f) {
        return;
    }
    if (m_vehType == 2 || m_vehType == 1 || !driver->IsPlayer()) {
        return;
    }
    if (m_vecFrictionMoveSpeed.MagnitudeSqr() < 0.0001f) {
        return;
    }
    f32 impulse = m_fMass * 0.01f;
    if (m_vehType == 0) {
        impulse *= 1.5f;
    }
    for (u16 i = 0; i < driver->m_nNumNearPeds; i++) {
        CPed* ped = driver->m_apNearPeds[i];
        if (ped->m_nPedState == CPed::PED_DEAD || CPed_IsKnockedDown(ped)) {
            f32 dx = (m_matrix.pos.x + pos->x) - ped->m_matrix.pos.x;
            f32 dy = (m_matrix.pos.y + pos->y) - ped->m_matrix.pos.y;
            if (dx * dx + dy * dy < 1.0f) {
                ApplyTurnForce(0.0f, 0.0f, impulse, pos->x, pos->y, pos->z);
                return;
            }
        }
    }
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003f34f0);
extern "C" {
#endif

#ifdef NON_MATCHING
void CVehicle_SetHandbrake(CVehicle* vehicle, u64 handbrake) __asm__("FUN_003f3718");
void CVehicle_SetHandbrake(CVehicle* vehicle, u64 handbrake) {
    CVehicleModelInfo* modelInfo =
        reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(vehicle->m_nModelIndex));
    tHandlingData* handling = static_cast<tHandlingData*>(modelInfo->m_pHandlingData);
    if ((handling->m_nHandlingFlags & 0x10) != 0) {
        handbrake = 0;
    }
    vehicle->m_bUnk45 = (handbrake & 1);
}
#else
void FUN_003f3718(void* self, u64 val) {
    u8* pu = (u8*)self;
    s16 m = *(s16*)(pu + 0x56);
    u8* mi = ((s32)m < (s32)ms_numModelInfos) ? (u8*)ms_modelInfoPtrs[m] : 0;
    if ((*(u32*)(*(u8**)(mi + 0x38) + 0xcc) & 0x10) != 0) {
        val = 0;
    }
    *(u64*)(pu + 0x260) = (*(u64*)(pu + 0x260) & 0xffffdfffffffffffULL) | ((val & 1) << 45);
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
} // extern "C"
void CVehicle::InitRadioStation() {
    m_nRadioStation = (u8)((GetRandomNumber() & 0xffff) % 9);
    s16 model = m_nModelIndex;
    if (model == -0x3bd || model == -0x3d8 || model == -1000 || model == -0x3af || model == 0xae ||
        (model > -0x3cd && model < -0x3ca)) {
        m_nRadioStation = 9;
    } else if ((model > 0xe6 && model < 0xe9) || model == 0x113) {
        m_nRadioStation = 4;
    } else {
        m_nRadioStation = (u8)((GetRandomNumber() & 0xffff) % 9);
    }
    if (model >= 0) {
        CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(model));
        if (mi->m_nDefaultRadioStation >= 0) {
            m_nRadioStation = (u8)mi->m_nDefaultRadioStation;
        }
    }
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003f3790);
extern "C" {
#endif

#ifdef NON_MATCHING
void CVehicle_SetDriver(CVehicle* vehicle, CPed* driver) __asm__("FUN_003f3918");
void CVehicle_SetDriver(CVehicle* vehicle, CPed* driver) {
    if (vehicle->m_pDriver != NULL) {
        CleanUpOldReference(vehicle->m_pDriver, &vehicle->m_pDriver);
    }
    vehicle->m_pDriver = driver;
    if (driver != NULL) {
        CEntity_RegisterReference(driver, &vehicle->m_pDriver);
    }
}
#else
void FUN_003f3918(void* self, void* drv) {
    u8* pu = (u8*)self;
    if (*(void**)(pu + 0x384) != 0) {
        CleanUpOldReference(*(void**)(pu + 0x384), pu + 0x384);
    }
    *(void**)(pu + 0x384) = drv;
    if (drv != 0) {
        CEntity_RegisterReference(drv, pu + 0x384);
    }
}
#endif

#ifdef NON_MATCHING
CPed* CVehicle_GetPassenger(CVehicle* vehicle, s32 index) __asm__("FUN_003f3968");
CPed* CVehicle_GetPassenger(CVehicle* vehicle, s32 index) {
    return static_cast<CPed*>(vehicle->m_apPassengers[index]);
}
#else
void* FUN_003f3968(void* self, s32 idx) {
    void** p = (void**)((u8*)self + 0x388);
    return *(p + idx);
}
#endif

void FUN_003f3978(void* self, s32 idx, void* ped) {
    CVehicle* v = (CVehicle*)self;
    if (v->m_apPassengers[idx] != 0) {
        CleanUpOldReference(v->m_apPassengers[idx], &v->m_apPassengers[idx]);
    }
    v->m_apPassengers[idx] = ped;
    if (ped != 0) {
        CEntity_RegisterReference(ped, &v->m_apPassengers[idx]);
    }
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
} // extern "C"
s32 CVehicle::GetNumPassengers() {
    s32 count = 0;
    for (u16 i = 0; i < m_nMaxPassengers; i++) {
        if (m_apPassengers[i] != NULL) {
            count++;
        }
    }
    return count;
}
extern "C" {
#else
} // extern "C"
INCLUDE_ASM("asm/nonmatchings/vehicle", FUN_003f39f0);
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"

CColModel* CColModel_Construct(CColModel* self) __asm__("FUN_00288440");
void InitRotorColModelStatic(s32 initialize, s32 priority) __asm__("FUN_003f3a28");
void GlobalInitRotorColModel(void) __asm__("FUN_003f3a58");

void InitRotorColModelStatic(s32 initialize, s32 priority) {
    if (priority == 0xffff && initialize != 0) {
        CColModel_Construct(&gRotorColModel);
    }
}

void GlobalInitRotorColModel(void) {
    InitRotorColModelStatic(1, 0xffff);
}

extern "C" {
#else
void FUN_003f3a28(s32 a, s32 b) {
    if (b == 0xffff && a != 0) {
        FUN_00288440(&D_00711EB0);
    }
}

void FUN_003f3a58(void) {
    FUN_003f3a28(1, 0xffff);
}
#endif

} // extern "C"

INCLUDE_ASM("asm/nonmatchings/vehicle", func_003F3A78);
