#include "common.h"
#include "CAutomobile.h"
#include "CWorld.h"
#include "CPed.h"
#include "CModelInfo.h"
#include "CPlayerInfo.h"
#include "CPad.h"
#include "CParticle.h"
#include "CTimer.h"
#include "CWeather.h"
#include "CBike.h"
#include "CCamera.h"
#include "CStats.h"
#include "CPool.h"
#include "CObject.h"
#include "CTimeCycle.h"
#include "CParticleObject.h"
#include "CCoronas.h"
#include "CPointLights.h"
#include "CSpecialCarEntity.h"

extern "C" {
    void FUN_003e5ff8(void* self, u8 createdBy);
    void FUN_003e66f8(void* self, s32 unk);
    void CVehicle_DeleteFromPool(void* self) __asm__("FUN_003e6910");
    void FUN_003e6998(void* self, u32 modelIndex);
    void FUN_003f3398(void* self);
    void FUN_003f3790(void* self);
    s32 CVehicle_HasRoof(void* self) __asm__("FUN_003ea5d0");
    void FUN_00134528(CAutomobile* self, u32 modelIndex);
    void FixAutomobile(CAutomobile* self) __asm__("FUN_001345a0");
    void* AllocMemory(s32 size) __asm__("FUN_002bd148");
    void* FUN_001778a8(void* ptr);
    void CClumpModelInfo_FillFrameArray(void* clump, void* nodes) __asm__("FUN_001072b8");
    u8* RwFrameGetLTM(void* frame) __asm__("FUN_001b50b0");
    void FUN_002f4510(f32 ratio, void* door);
    f32 FUN_002f4590(void* door);
    f32 FUN_002f45e0(void* door);
    s32 FUN_002f4630(void* door);
    s32 FUN_002f4670(void* door);
    s32 CDamageManager_GetDoorStatus(void* dmg, s32 door) __asm__("FUN_003f4818");
    s32 FUN_003f4778(void* dmg, s32 panel);
    void CDamageManager_SetDoorStatus(void* dmg, s32 door, s32 status) __asm__("FUN_003f47b0");
    void FUN_003f2340(void* veh, void* frame, s32 state);
    s32 FUN_003e99a8(void* veh);
    void RwFrameForAllObjects(void* frame, void* cb, u32 data) __asm__("FUN_001b47a0");
    void DMAudio_PlayOneShot(void* audio, s32 audioId, s32 soundId, f32 vol, f32 unk2) __asm__("FUN_002fa458");
    void Audio_PlayOneShotIfInactive(f32 volume, void* audioMgr, s32 audioEntity, u16 oneShot, void* veh) __asm__("FUN_002fa480");
    void CGlass_ShatterVehicleGlass(void* veh, s32 unk) __asm__("FUN_0012f570");
    f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648");
    s32 IsPedPlayer(void* ped) __asm__("FUN_0020c310");
    void SetFadeVolume(u32 addr, u8 val) __asm__("FUN_0010e320");
    void CPed_InflictDamage(f32 dt, void* ped, s32 unk1, s32 unk2, s32 unk3, s32 unk4, s32 unk5) __asm__("FUN_001d7940");
    void* CVehicle_GetPassenger(void* veh, s32 idx) __asm__("FUN_003f3968");
    void CWorld_Remove(void* ent, s32 unk) __asm__("FUN_0018fa50");
    void CPlaceable_SetPosn(f32 x, f32 y, f32 z, void* ent) __asm__("FUN_00472688");
    f32 GameCos(f32 angle) __asm__("FUN_0044a0e0");
    f32 GameSin(f32 angle) __asm__("FUN_0044a2d0");
    void FUN_00356288(f32 x, f32 y, f32 z, void* phys);
    void CWorld_Add(void* ent) __asm__("FUN_0018f8f8");
    f32 FUN_002f4608(void* door);
    s32 CDamageManager_GetWheelStatus(void* dmg, s32 wheel) __asm__("FUN_003f47a0");
    void CDamageManager_SetWheelStatus(void* dmg, s32 wheel, s32 status) __asm__("FUN_003f4790");
    void CCarCtrl_SwitchVehicleToRealPhysics(void* veh) __asm__("FUN_0043b558");
    f32 FUN_004080b8(void);
    void CPhysical_ApplyMoveForce(f32 x, f32 y, f32 z, void* phys) __asm__("FUN_00347d20");
    void CPhysical_ApplyTurnForce(f32 x, f32 y, f32 z, f32 px, f32 py, f32 pz, void* phys) __asm__("FUN_00347e78");
    s32 FUN_00369450(f32 buoyancy, void* water, void* ent, CVectorPad* outPoint, CVectorPad* outImpulse);
    void FUN_00228f38(u16 type, const CVectorPad& pos, const CVectorPad& target, f32 size,
                      u32 lifeTime, const u32* color, u8 remove);
    void CAutomobile_RemoveOccupant(void* veh, s32 exitType, s32 dir, void* ped, s32 doCrime) __asm__("FUN_003f0a58");
    void FUN_00139ed8(CAutomobile* self);
    void FUN_003f46a8(void* dmg);
    void RpClumpForAllAtomics(void* rwObj, u32 cb, s32 data) __asm__("FUN_002c01f8");
    void SetAtomicRenderCallback(void) __asm__("FUN_00394210");
    s32 HasCarStoppedBecauseOfLight(void* veh) __asm__("FUN_0026af98");
    CVehicle* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
    CEntity* FindPlayerPed(void) __asm__("FUN_0024a430");
    void CEventList_RegisterEvent(s32 type, s32 entityType, void* entity, void* criminal, s32 time) __asm__("FUN_002792c0");
    void DestroyRwMatrix(void* unk) __asm__("FUN_002c04c8");
    void CPed_SetWantedLevelNoDrop(void* player, s32 unk) __asm__("FUN_002379e0");
    void D_00394158(void);
    void FUN_00394b40(void);
    void FUN_00394b68(void);
    void CAnimManager_Alloc(void) __asm__("FUN_0046fe00");
    void CAnimManager_BlendAnimation(f32 blendDelta, void* animMgr, void* clump, s32 animGroup, s32 animId) __asm__("FUN_00225148");
    f32 NormaliseAngle(f32 angle) __asm__("FUN_00369178");
    void SetFrictionMoveSpeed(CPhysical* phys, const CVectorPad* speed) __asm__("FUN_003562c0");
    void FUN_002f40b0(CDoor* door, CVehicle* veh);
    s32 FUN_00138280(CAutomobile* self, s32 nodeId, s32 unk);
    CAnimBlendAssociation* CPed_GetVehicleAnim(void* ped) __asm__("FUN_00219438");
    void CVehicle_SetHandbrake(CVehicle* veh, s32 handbrake) __asm__("FUN_003f3718");
    void FUN_00237c30(void* ped);
    s32 FUN_00460530(void (*dtor)(void), void* obj);
    void ZeroMemory(void* dst, s32 val, s32 size) __asm__("FUN_0045cfb8");
    void* GetFirstObject(void* node) __asm__("FUN_0019b298");
    void AtomicDefaultRenderCallBack(void* atomic) __asm__("FUN_0039ec18");
    void CVehicle_SetAtomicFlagCB(void* veh, void* atomic, s32 alpha) __asm__("FUN_003eee30");
    f32 FUN_00449d60(f32 val);
    void CParticle_AddParticle(f32 size, s32 type, const CVectorPad* pos, const CVectorPad* vel, s32 a, s32 b, s32 c, s32 d, s32 e) __asm__("FUN_001e9040");
    void CParticle_AddParticleColor(f32 size, s32 type, const CVectorPad* pos, const CVectorPad* vel, s32 a, u32* col, s32 rot, s32 ang, s32 frame, s32 lifeSpan = 0) __asm__("FUN_001e9078");
    void* OperatorNewArray(s32 size) __asm__("FUN_002bd178");
    void* GetPad(s32 pad) __asm__("FUN_002852a8");
    s32 CPad_GetSteeringLeftRight(void* pad) __asm__("FUN_002852c0");
    void UpdateWakeTrail(u16* p, void* veh) __asm__("FUN_0035aeb8");
    u32 CTimeCycle_GetParticleColour(f32 mult1, f32 mult2, void* unused, s32 minAlpha, s32 maxAlpha) __asm__("FUN_001ce738");
    u32 FUN_00408058(void);
    s64 Mul64(u32 a, s32 b) __asm__("FUN_00443bc8");
    s32 CWaterLevel_GetWaterLevel(f32 x, f32 y, f32 z, f32* outZ, s32 bTouchingWater) __asm__("FUN_0026ee50");
    s32 CCollision_ProcessColModels(CAutomobile* self, CColModel* col1, CEntity* ent, CColModel* col2, CColPoint* colpoints, CColPoint* wheelColPoints, f32* wheelSuspHeights) __asm__("FUN_002b8ed0");
    void CEntity_RegisterReference(CEntity* target, CEntity** ref) __asm__("FUN_0036d480");
    void FUN_0034a930(CEntity* self, CEntity* other);
    CVectorPad* FindPlayerSpeed(void) __asm__("FUN_0024a238");
    void SamplePathController(f32 t, CAutoPilot* ap, CVectorPad* outPos, CVector* outSpeed) __asm__("FUN_002d16a8");
    s32 IsEntityInCurrentZone(CAutomobile* self) __asm__("FUN_0010d438");
    void FindPlayerCoors(CVectorPad* out) __asm__("FUN_0024a150");
    void CCarCtrl_JoinCarWithRoadSystem(CAutomobile* self) __asm__("FUN_0043b580");
    s32 CCarCtrl_JoinCarWithRoadSystemGotoCoors(CAutomobile* self, CVectorPad* targetPos, s32 unused) __asm__("FUN_0043b858");
    void CFireManager_StartFireOnEntity(f32 strength, void* fireMgr, CEntity* entityOnFire, CEntity* fleeFrom, s32 propagation, s32 unk) __asm__("FUN_002bd7c8");
    void FUN_003e9568(CVehicle* self, CEntity* culprit, CVectorPad pos);
    void CVehicle_ChangeLawEnforcerState(CVehicle* self, s32 on) __asm__("FUN_003ea0e0");
    void RegisterCarBlownUpByPlayer(CAutomobile* veh) __asm__("FUN_002aa058");
    void CamShake(f32 force, f32 x, f32 y, f32 z, CCamera* cam) __asm__("FUN_00376a28");
    s32 CExplosion_AddExplosion(CEntity* victim, CEntity* creator, s32 type, const CVectorPad* pos, s32 time, u8 makeSound, u32 unk7, s32 unk8) __asm__("FUN_002e1140");
    void CCoronas_RegisterCorona(u32 id, u8 red, u8 green, u8 blue, u8 alpha, const CVectorPad& coors, f32 size, f32 drawDist, u8 type, u8 flareType, u8 reflection, u8 LOScheck, u8 drawStreak, f32 someAngle, s32 useNearDist, f32 nearDist, void* pAttachedTo) __asm__("FUN_0027dd10");
    void CPointLights_AddLight(f32 range, f32 r, f32 g, f32 b, s32 fogType, CVectorPad* pos, CVectorPad* dir, s32 a7, s32 a8) __asm__("FUN_0040e1d0");
    void CPed_GetPositionToOpenCarDoor(CVectorPad* out, CAutomobile* self, u32 component, s32 unk) __asm__("FUN_00303800");
    s32 CWorld_TestSphereAgainstWorld(f32 radius, const CVectorPad* pos, CEntity* ignore, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h) __asm__("FUN_00197908");
    void CPad_StartShake(void* pad, s16 duration, u8 strength) __asm__("FUN_00283908");
    u8* RwFrameCreate(void) __asm__("FUN_001b46b0");
    u32 FUN_0039e3f8(u32 atomic, s32 flag);
    void FUN_0039fb38(u32 atomic, void* rwObj);
    void WaterLevel_SetRenderCallback(u32 atomic, s32 flag) __asm__("FUN_0036ebd8");
    void FUN_002e56d8(u32 atomic, s32 flag);
    void FUN_003c2b88(CEntity* entity, void* rwObj);
    void FUN_00133258(CObject* obj, s32 modelId);
    s32 FloatToInt(f32 val) __asm__("FUN_0030c984");
    s32 CEntity_IsVisible(CEntity* ent) __asm__("FUN_003c42c0");
    s32 FUN_00285600(void* pad, s32 flag);
    s32 FUN_00285f70(void* pad);
    void CWeapon_DoTankDoomAiming(CVehicle* veh, CEntity* ped, const CVectorPad* start, CVectorPad* end) __asm__("FUN_002cd5f8");
    s32 CWorld_ProcessLineOfSight(const CVectorPad* start, const CVectorPad* end, void* colPoint, CEntity** hitEnt, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i) __asm__("FUN_001908c0");
    u32 FUN_00107280(void* obj, u32 key);
    s32 FUN_00285580(void* pad);
    s32 FUN_00377520(void* cam);
    s32 CCamera_GetLookDirection(void* cam) __asm__("FUN_003774a8");
    void CPed_Say(void* ped, s32 soundId) __asm__("FUN_00174a90");
    void MoveToNearestPathNode(void* ped) __asm__("FUN_00215190");
    void CPed_SetDie(f32 blend, f32 unk, void* ped, s32 animId, s32 flag) __asm__("FUN_0020a3b8");
    CPed* FUN_00151df0(CAutomobile* self, s32 weapon, s32 door, CPed* ped);
    void CAutomobile_SetBumperDamage(CAutomobile* self, s32 nodeId, s32 panel, bool noFlying) __asm__("FUN_00137e28");
    void FUN_00137ee0(CAutomobile* self, s32 nodeId, s32 panel, bool noFlying);
    void CAutomobile_SetDoorDamage(CAutomobile* self, s32 nodeId, s32 door, bool noFlying) __asm__("FUN_00137ff8");
    extern u8 func_00470C20[];
    CColModel* FUN_00288540(CColModel* self, const CColModel* other);
    f32 CSurfaceTable_GetAdhesiveLimit(void* colPoint) __asm__("FUN_0036c4f8");
    s32 CSurfaceTable_GetAdhesionGroup(u8 surfaceType) __asm__("FUN_0036c558");
    f32 CSurfaceTable_GetWetMultiplier(u8 surfaceType) __asm__("FUN_0036c5b8");
    void FUN_003e6c18(f32 p1, f32 p2, f32 p3, void* self, f32* p5, f32* p6, f32* p7, f32* p8,
                      s32 p9, s8 p10, void* p11, s32* p12, s16 p13);
    void FUN_003f34f0(void* self, f32* pos);
    void FUN_001879d0(void);
    void CVehicle_PreRenderNoOp(CAutomobile* self) __asm__("FUN_003ef900");
    void HeliDustGenerate(f32 rad, f32 zOff, void* self, u32 count) __asm__("FUN_003ef3b8");
    void FUN_002bb178(f32 scale, void* self, CVectorPad* up, CVectorPad* pos);
    void FUN_0027dd10(u32 id, u8 red, u8 green, u8 blue, u8 alpha, const CVectorPad& coors,
                      f32 size, f32 drawDist, u8 type, u8 flareType, u8 reflection, u8 LOScheck,
                      u8 drawStreak, f32 someAngle, s32 useNearDist, f32 nearDist, void* pAttachedTo);
    void CCoronas_RemoveCorona(u32 id, const CVectorPad& coors, f32 drawDist, f32 someAngle) __asm__("FUN_0027e0e8");
    void CBrightLights_RegisterOne(CVectorPad* pos, CVectorPad* right, CVectorPad* up, CVectorPad* at,
                                   u8 type, u8 r, u8 g, u8 b) __asm__("FUN_0016af98");
    void FUN_0038aa58(f32 frontX, f32 frontY, f32 sideX, f32 sideY, f32 a5, f32 a6, f32 a7,
                      void* veh, void* id, void* texture, CVectorPad* pos,
                      u8 red, u8 green, u8 blue, s32 flag);
    void CVehicle_UpdateVisualDamage(void* veh, s32 type) __asm__("FUN_0038a118");
    void FUN_0040e1d0(f32 range, f32 r, f32 g, f32 b, s32 type, CVectorPad* pos,
                      CVectorPad* dir, s32 fogType, s32 castExtraShadows);
    s32 CCullZones_CamNoRain(void) __asm__("FUN_0040d478");
    s32 CCullZones_PlayerNoRain(void) __asm__("FUN_0040d490");
    f32 CWorld_FindGroundZFor3DCoord(f32 x, f32 y, f32 z, s32* outFound) __asm__("FUN_001967f8");
    void FUN_003f29d8(f32 p1, void* self, void* p3, void* p4);
    f32 Acos(f32 x) __asm__("FUN_0044a448");
    f32 Asin(f32 x) __asm__("FUN_0044a548");
    f32 ceilf(f32 x) __asm__("FUN_0044a008");
    void CWorld_AddSkidMark(f32 dirX, f32 dirY, s32 id, const CVectorPad* pos, s32 type, u32* pStop) __asm__("FUN_00407b68");
}

extern s32 bWheelsOnlyCheat __asm__("D_0048A154");
extern u8 D_00481A00;
extern f32 D_00481A04;
extern f32 D_00481A28[];
extern f32 D_00481A40;
extern f32 D_004DE2B0[];
extern f32 D_004DE2C0[];

extern void* gAnimManager __asm__("D_0048F048");

extern u32 D_004cda10;
extern f32 ms_fTimeStep __asm__("D_004CD110");
extern u32 D_004CD154;
extern f32 D_00481A5C;
extern u8 PlayerInFocus __asm__("D_004CD128");
extern void* gPlayers[] __asm__("D_004E4910");
extern u8 D_004E4920[];
extern u32 D_004de298;
extern void* D_004de290;
struct UnkDE250 {
    u8 pad[0x40];
    void* unk40;
    u32 pad44;
    u64 unk48 : 1;
};
extern UnkDE250 D_004DE250;
extern u32 D_004DE2A0;
extern u16 D_00481A4C;
extern f32 D_004DE248;
extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern u32 m_FrameCounter __asm__("D_004CD124");
extern u8 D_00520D60[];
extern u8 D_006F3F20[];
extern u32 D_00481A08;
extern u32 D_00481A0C;
extern u32 D_0048A16C;
extern u8 SampleManager[] __asm__("D_004CDA08");
extern void** ms_modelInfoPtrs __asm__("D_00486518");
extern s32 ms_numModelInfos __asm__("D_004CD10C");
extern void* D_00486838;
extern s32 CGame_nastyGame __asm__("D_00489F80");
extern s32 CCarCtrl_NumAmbulancesOnDuty __asm__("D_0048A980");
extern s32 CCarCtrl_NumFiretrucksOnDuty __asm__("D_0048A984");
extern u8 gFireManager[] __asm__("D_0051D7D0");
extern void* ms_pObjectPool __asm__("D_00487AA4");
extern u8* gpModelIndices __asm__("D_0048A040");
extern f32 D_00481A60;
extern f32 Rain __asm__("D_004CD144");
extern u8 ms_nGameClockHours __asm__("D_004CD148");
extern u8 ms_nGameClockMinutes __asm__("D_004CD149");
extern f32 Foggyness __asm__("D_004CD14C");
extern f32 D_004CD13C;
extern f32 D_00481A44;
extern f32 D_00481A48;
extern f32 D_0049B540;
extern f32 D_004DE244;
extern f32 TheCamera_LODDistMultiplier __asm__("D_006F4CAC");
extern void* pHeadlightShadowTexture __asm__("D_00489180");

static inline f32 sqrtf_ee(f32 x) {
    f32 res;
    __asm__("sqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 Abs(f32 x) {
    return x < 0.0f ? -x : x;
}

static inline f32 MinF(f32 a, f32 b) {
    return a < b ? a : b;
}

static inline f32 MaxF(f32 a, f32 b) {
    return a > b ? a : b;
}

extern void* D_0048F8C0[];

#ifdef NON_MATCHING
struct CAttachedMatrix {
    CMatrix m_matrix;         // 0x00..0x3F
    CMatrix* m_pAttachMatrix; // 0x40
    void* m_pad44;            // 0x44
    union {
        struct {
            u64 m_bOwnsAttachedMatrix : 1; // 0x48 bit 0
        };
        u64 m_nFlags;         // 0x48..0x4F
    };

    inline CAttachedMatrix() : m_pAttachMatrix(NULL), m_pad44(NULL), m_nFlags(0) {}
    inline CAttachedMatrix(CMatrix* rwMatrix) {
        m_bOwnsAttachedMatrix = 0;
        m_pAttachMatrix = rwMatrix;
        m_matrix.right.x = rwMatrix->right.x;
        m_matrix.right.y = rwMatrix->right.y;
        m_matrix.right.z = rwMatrix->right.z;
        m_matrix.up.x = rwMatrix->up.x;
        m_matrix.up.y = rwMatrix->up.y;
        m_matrix.up.z = rwMatrix->up.z;
        m_matrix.at.x = rwMatrix->at.x;
        m_matrix.at.y = rwMatrix->at.y;
        m_matrix.at.z = rwMatrix->at.z;
        m_matrix.pos.x = rwMatrix->pos.x;
        m_matrix.pos.y = rwMatrix->pos.y;
        m_matrix.pos.z = rwMatrix->pos.z;
    }

    inline ~CAttachedMatrix() {
        if (m_bOwnsAttachedMatrix && m_pAttachMatrix != NULL) {
            DestroyRwMatrix(m_pAttachMatrix);
        }
    }

    inline void Attach(CMatrix* rwMatrix) {
        if (m_bOwnsAttachedMatrix && m_pAttachMatrix != NULL) {
            DestroyRwMatrix(m_pAttachMatrix);
        }
        m_bOwnsAttachedMatrix = 0;
        m_pAttachMatrix = rwMatrix;
        if (rwMatrix != NULL) {
            m_matrix.right.x = rwMatrix->right.x;
            m_matrix.right.y = rwMatrix->right.y;
            m_matrix.right.z = rwMatrix->right.z;
            m_matrix.up.x = rwMatrix->up.x;
            m_matrix.up.y = rwMatrix->up.y;
            m_matrix.up.z = rwMatrix->up.z;
            m_matrix.at.x = rwMatrix->at.x;
            m_matrix.at.y = rwMatrix->at.y;
            m_matrix.at.z = rwMatrix->at.z;
            m_matrix.pos.x = rwMatrix->pos.x;
            m_matrix.pos.y = rwMatrix->pos.y;
            m_matrix.pos.z = rwMatrix->pos.z;
        }
    }

    inline void UpdateRW() {
        if (m_pAttachMatrix != NULL) {
            m_pAttachMatrix->right.x = m_matrix.right.x;
            m_pAttachMatrix->right.y = m_matrix.right.y;
            m_pAttachMatrix->right.z = m_matrix.right.z;
            m_pAttachMatrix->up.x = m_matrix.up.x;
            m_pAttachMatrix->up.y = m_matrix.up.y;
            m_pAttachMatrix->up.z = m_matrix.up.z;
            m_pAttachMatrix->at.x = m_matrix.at.x;
            m_pAttachMatrix->at.y = m_matrix.at.y;
            m_pAttachMatrix->at.z = m_matrix.at.z;
            m_pAttachMatrix->pos.x = m_matrix.pos.x;
            m_pAttachMatrix->pos.y = m_matrix.pos.y;
            m_pAttachMatrix->pos.z = m_matrix.pos.z;
        }
    }
};

static inline f32 Mul64(f32 min, f32 max) {
    return min + (max - min) * FUN_004080b8();
}
#endif

INCLUDE_ASM("asm/nonmatchings/automobile", func_00133758);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
struct RpAtomicHeader {
    u8 m_type;
    u8 m_subType;
    u8 m_flags;
};

extern "C" void* GetFirstVisibleAtomicCallback(u8* atomic, void** data) __asm__("func_001337C8");

void* GetFirstVisibleAtomicCallback(void* atomic, void** outAtomic) __asm__("func_001337C8");
void* GetFirstVisibleAtomicCallback(void* atomic, void** outAtomic) {
    RpAtomicHeader* atom = static_cast<RpAtomicHeader*>(atomic);
    if (atom->m_flags & 4) {
        *outAtomic = atomic;
    }
    return atomic;
}

void* GetFirstObjectCallback(void* obj, void** outObj) __asm__("func_001337E0");
void* GetFirstObjectCallback(void* obj, void** outObj) {
    *outObj = obj;
    return NULL;
}
#else
extern "C" {

void* func_001337C8(u8* atomic, void** data) {
    if (atomic[2] & 4) {
        *data = atomic;
    }
    return atomic;
}

void* func_001337E0(void* obj, void** data) {
    *data = obj;
    return NULL;
}

}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CAutomobile* CAutomobile::Construct(s32 id, u8 createdBy, s32 bSetupSuspension) {
    const f32 HALF_PI = 1.5707964f;
    const f32 DOOR_ANGLE_40 = 1.2566371f;
    const f32 DOOR_ANGLE_30 = 0.9424779f;

    FUN_003e5ff8(this, createdBy);
    m_vtable = D_0048F8C0;

    FUN_003f46a8(&m_damageManager);
    m_damageManager.m_fWheelDamageEffect = 0.65f;
    m_damageManager.m_bDamaged = 1;
    m_damageManager.m_bSmashedDoorDoesntClose = 0;

    for (s32 i = 0; i < 6; i++) {
        ZeroMemory(&m_aDoors[i], 0, sizeof(CDoor));
    }

    CVehicleModelInfo* modelInfo = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(id));

    m_vehType = 0;
    m_nUnk358 = 0;
    m_nUnk770 = 0;
    m_doingBurnout = 0;

    m_bTaxiLight = (D_00481A00 != 0);
    m_bBigWheels = false;
    m_nFlags268 &= ~((1ULL << 0) | (1ULL << 17));

    FUN_00134528(this, (u32)id);
    FUN_003f3790(this);

    m_pHandlingData = modelInfo->m_pHandlingData;
    m_pFlyingHandlingData = modelInfo->m_pFlyingHandlingData;
    tHandlingData* handling = reinterpret_cast<tHandlingData*>(m_pHandlingData);

    if (handling->m_nHandlingFlags & 0x800000) {
        u16* flagData = reinterpret_cast<u16*>(AllocMemory(0x184));
        flagData[0] = 0;
        m_pUnk2CC = flagData;
        m_pHandling168 = modelInfo->m_pHandling168;
        m_pBikeHandlingData = modelInfo->m_pBikeHandlingData;
        m_pUnk170 = FUN_001778a8(AllocMemory(0x760));
        m_pUnk174 = FUN_001778a8(AllocMemory(0x760));
    }

    m_fUnk6A4 = 0.0f;
    m_fUnk6A8 = 0.0f;
    m_nAutomobileFlags &= ~0xFF00000000ULL;
    m_fUnk6A0 = 20.0f;

    FUN_003f3398(this);

    m_bIsVan = handling->m_bIsVan;
    m_bIsBus = handling->m_bIsBus;
    m_bLowVehicle = handling->m_bLowVehicle;
    m_bIsBig = handling->m_bIsBig;

    m_nFlags268 &= ~(1ULL << 29);

    if (m_bIsBus) {
        m_aDoors[DOOR_FRONT_LEFT].Init(-HALF_PI, 0.0f, 0, 2);
        m_aDoors[DOOR_FRONT_RIGHT].Init(0.0f, HALF_PI, 1, 2);
    } else {
        m_aDoors[DOOR_FRONT_LEFT].Init(-DOOR_ANGLE_40, 0.0f, 0, 2);
        m_aDoors[DOOR_FRONT_RIGHT].Init(0.0f, DOOR_ANGLE_40, 1, 2);
    }

    if (m_bIsVan) {
        m_aDoors[DOOR_REAR_LEFT].Init(-HALF_PI, 0.0f, 1, 2);
        m_aDoors[DOOR_REAR_RIGHT].Init(0.0f, HALF_PI, 0, 2);
    } else {
        m_aDoors[DOOR_REAR_LEFT].Init(-DOOR_ANGLE_40, 0.0f, 0, 2);
        m_aDoors[DOOR_REAR_RIGHT].Init(0.0f, DOOR_ANGLE_40, 1, 2);
    }

    if (handling->m_bRevBonnet) {
        m_aDoors[DOOR_BONNET].Init(-DOOR_ANGLE_30, 0.0f, 1, 0);
    } else {
        m_aDoors[DOOR_BONNET].Init(0.0f, DOOR_ANGLE_30, 1, 0);
    }

    if (handling->m_bHangingBoot) {
        m_aDoors[DOOR_BOOT].Init(-DOOR_ANGLE_40, 0.0f, 0, 0);
    } else if (handling->m_bTailgateBoot) {
        m_aDoors[DOOR_BOOT].Init(0.0f, HALF_PI, 1, 0);
    } else {
        m_aDoors[DOOR_BOOT].Init(-DOOR_ANGLE_30, 0.0f, 1, 0);
    }

    if (handling->m_bNoDoors) {
        CDamageManager_SetDoorStatus(&m_damageManager, DOOR_FRONT_LEFT, DOOR_STATUS_MISSING);
        CDamageManager_SetDoorStatus(&m_damageManager, DOOR_FRONT_RIGHT, DOOR_STATUS_MISSING);
        CDamageManager_SetDoorStatus(&m_damageManager, DOOR_REAR_LEFT, DOOR_STATUS_MISSING);
        CDamageManager_SetDoorStatus(&m_damageManager, DOOR_REAR_RIGHT, DOOR_STATUS_MISSING);
    }

    for (s32 i = 0; i < 6; i++) {
        m_aRandom[i] = Mul64(-0.15f, 0.15f);
    }

    m_fMass = handling->m_fMass;
    m_fTurnMass = handling->m_fTurnMass;
    m_vecTurnSpeedAvg = handling->m_vecCentreOfMass;
    if (handling->m_nHandlingFlags & 0x800000) {
        CentreOfMass().y += reinterpret_cast<tBikeHandlingData*>(m_pBikeHandlingData)->fLeanBakCOM;
    }

    f32 dragMult = handling->m_fDragMult;
    if (0.01f < dragMult) {
        m_fAirResistance = dragMult * 0.0005f;
    } else {
        m_fAirResistance = dragMult;
    }
    m_fElasticity = 0.05f;
    m_fPercentSubmerged = handling->m_fBuoyancy;

    m_nFlags268 &= ~(1ULL << 18);
    m_nAutomobileFlags = (m_nAutomobileFlags & 0xfffcbfffffffffffULL) | 0x800000000000ULL;

    m_nUnk750 = 0;
    m_fOrientation = 0.0f;
    m_nBusDoorTimerEnd = 0;
    m_nBusDoorTimerStart = 0;
    m_fSteerAngle = 0.0f;
    m_fGasPedal = 0.0f;
    m_fBrakePedal = 0.0f;
    m_nUnk800 = 0;
    m_fVelocityChangeForAudio = 0.0f;
    m_nUnk7D0 = 0;
    m_nUnk7F0 = 0;
    m_nHydraulicTimer = 0;

    for (s32 i = 0; i < 4; i++) {
        m_aGroundPhysical[i] = NULL;
        m_aGroundOffset[i].x = 0.0f;
        m_aGroundOffset[i].y = 0.0f;
        m_aGroundOffset[i].z = 0.0f;
        m_aGroundOffset[i].pad = 0.0f;
        m_aWheelSuspHeights[i] = 1.0f;
        m_aWheelSuspHeightsPrev[i] = 1.0f;
        m_aWheelTimer[i] = 0.0f;
        m_aWheelSkid[i] = 0.0f;
        if (i < 3) {
            m_aWheelSkidUnk[i] = 0.0f;
        } else {
            m_nAutomobileFlags &= ~0xFFFFFFFFULL;
        }
        m_aUnk804[i] = 0;
        m_aWheelRot[i] = 0.0f;
        m_aWheelSpeed[i] = 0.0f;
    }

    m_fHeightAboveRoad = 0.0f;
    m_fTireTemperature = 1.0f;
    m_nUnk7FC = 0;
    m_nUnk7FD = 0;
    m_nUnk7FE = 0;
    m_fTraction = 1.0f;

    if (bSetupSuspension != 0) {
        FixAutomobile(this);
    }

    m_nFlags = (m_nFlags & 0xfffffffffffefe0fULL) | 0x10020ULL;
    m_nAutomobileFlags &= 0xffffe8ffffffffffULL;
    m_nUnk710 = 0;

    if (m_nCreatedBy == 1) {
        if (id == 0xcf || id == 0xea || id == 0xf6) {
            m_nCreatedBy = 5;
        }
    }

    m_fUnk7DC = 0.0f;
    m_fUnk7E0 = 0.05f;
    m_fHeliOrientation = -1.0f;
    m_nUnk7E8 = -1;
    m_nUnk7F4 = 0;
    m_fUnk7EC = 0.0f;
    m_fUnk7D8 = m_fUnk7DC;
    m_fUnk7D4 = m_fUnk7DC;

    if (m_nModelIndex == -0x3b6) {
        RwFrame* wheelLF = reinterpret_cast<RwFrame*>(m_aCarNodes[CAR_WHEEL_LF]);
        RwFrame* wheelRF = reinterpret_cast<RwFrame*>(m_aCarNodes[CAR_WHEEL_RF]);
        reinterpret_cast<RwObject*>(GetFirstObject(wheelLF))->flags = 0;
        CAttachedMatrix matLF(&wheelLF->modelling);
        CAttachedMatrix matRF(&wheelRF->modelling);
        matRF.m_matrix.pos.x += matLF.m_matrix.pos.x + 0.1f;
        matRF.m_matrix.pos.z += matLF.m_matrix.pos.z;
        matRF.UpdateRW();
    } else if (m_nModelIndex == 0x113) {
        reinterpret_cast<RwObject*>(GetFirstObject(m_aCarNodes[CAR_WHEEL_LB]))->flags = 0;
        reinterpret_cast<RwObject*>(GetFirstObject(m_aCarNodes[CAR_WHEEL_RB]))->flags = 0;
    } else if ((handling->m_nModelFlags & 0x2000000) == 0 &&
               (modelInfo->m_nVehicleFlags & 0x40) == 0) {
        if (m_nModelIndex == 0xf6) {
            m_bExplosionProof = true;
            m_bBulletProof = true;
        }
    } else {
        RwObject* obj;
        obj = reinterpret_cast<RwObject*>(GetFirstObject(m_aCarNodes[CAR_WHEEL_LF]));
        if (obj != NULL) obj->flags = 0;
        obj = reinterpret_cast<RwObject*>(GetFirstObject(m_aCarNodes[CAR_WHEEL_RF]));
        if (obj != NULL) obj->flags = 0;
        obj = reinterpret_cast<RwObject*>(GetFirstObject(m_aCarNodes[CAR_WHEEL_LB]));
        if (obj != NULL) obj->flags = 0;
        obj = reinterpret_cast<RwObject*>(GetFirstObject(m_aCarNodes[CAR_WHEEL_RB]));
        if (obj != NULL) obj->flags = 0;
    }

    m_nUnk2BE = 0xFF;
    if (id == 0x103 && CVehicle_HasRoof(this) != 0) {
        m_damageManager.m_bSmashedDoorDoesntClose |= 2;
    }

    return this;
}
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_001337f0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile_Destruct(CAutomobile* self, s32 __in_chrg) __asm__("FUN_001344d0");
void CAutomobile_Destruct(CAutomobile* self, s32 __in_chrg) {
    self->m_vtable = D_0048F8C0;
    FUN_003e66f8(self, 0);
    if (__in_chrg & 1) {
        CVehicle_DeleteFromPool(self);
    }
}
#else
extern "C" void FUN_001344d0(CAutomobile* self, s32 __in_chrg) {
    *(void***)((u8*)self + 0x5C) = D_0048F8C0;
    FUN_003e66f8(self, 0);
    if (__in_chrg & 1) {
        CVehicle_DeleteFromPool(self);
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile_SetModelIndex(CAutomobile* self, u32 modelIndex) __asm__("FUN_00134528");
void CAutomobile_SetupModelNodes(CAutomobile* self) __asm__("FUN_00134558");

void CAutomobile_SetModelIndex(CAutomobile* self, u32 modelIndex) {
    FUN_003e6998(self, modelIndex);
    CAutomobile_SetupModelNodes(self);
}

void CAutomobile_SetupModelNodes(CAutomobile* self) {
    for (s32 i = 0x1C; i >= 0; i--) {
        self->m_aCarNodes[i] = NULL;
    }
    CClumpModelInfo_FillFrameArray(self->m_pRwObject, self->m_aCarNodes);
}
#else
extern "C" {

void FUN_00134528(CAutomobile* self, u32 modelIndex) {
    FUN_003e6998(self, modelIndex);
    void FUN_00134558(CAutomobile* self);
    FUN_00134558(self);
}

void FUN_00134558(CAutomobile* self) {
    for (s32 i = 0x1C; i >= 0; i--) {
        self->m_aCarNodes[i] = NULL;
    }
    CClumpModelInfo_FillFrameArray(self->m_pRwObject, self->m_aCarNodes);
}

}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::SetupSuspensionLines(void) {
    CVehicleModelInfo* mi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    CColModel* colModel = mi->base.GetColModel();

    bool adjustColModel = false;
    if (colModel->m_pLines == NULL) {
        colModel->m_nNumLines = 4;
        colModel->m_pLines = (CColLine*)OperatorNewArray(sizeof(CColLine) * 4);
        adjustColModel = true;
    }

    CColLine* lines = colModel->GetLines();
    tHandlingData* handling = (tHandlingData*)m_pHandlingData;

    for (s32 i = 0; i < 4; i++) {
        CVectorPad posn;
        mi->GetWheelPosn(i, posn, 0);
        m_aWheelPosition[i] = posn.z;

        posn.z += handling->m_fSuspensionUpperLimit;
        lines[i].m_vecStart = posn;

        f32 wheelScale = (i == 0 || i == 2) ? mi->m_wheelScale : mi->m_wheelScaleRear;
        posn.z += (handling->m_fSuspensionLowerLimit - handling->m_fSuspensionUpperLimit) - wheelScale * 0.5f;
        lines[i].m_vecEnd = posn;

        m_aWheelSuspSpringLen[i] = handling->m_fSuspensionUpperLimit - handling->m_fSuspensionLowerLimit;
        m_aWheelSuspLineLen[i] = lines[i].m_vecStart.z - lines[i].m_vecEnd.z;
    }

    m_fHeightAboveRoad = m_aWheelSuspSpringLen[0] * (1.0f - 1.0f / (handling->m_fSuspensionForceLevel * 4.0f)) -
                         lines[0].m_vecStart.z + mi->m_wheelScale * 0.5f;
    for (s32 i = 0; i < 4; i++) {
        m_aWheelPosition[i] = mi->m_wheelScale * 0.5f - m_fHeightAboveRoad;
    }

    if (colModel->m_boundBox.m_vecMin.z > lines[0].m_vecEnd.z) {
        colModel->m_boundBox.m_vecMin.z = lines[0].m_vecEnd.z;
    }

    f32 minMag = sqrtf_ee(colModel->m_boundBox.m_vecMin.MagnitudeSqr());
    f32 maxMag = sqrtf_ee(colModel->m_boundBox.m_vecMax.MagnitudeSqr());
    f32 radius = (maxMag > minMag) ? maxMag : minMag;
    if (colModel->m_boundSphere.m_fRadius < radius) {
        colModel->m_boundSphere.m_fRadius = radius;
    }

    if (m_nModelIndex == -0x3AF) {
        colModel->m_boundSphere.m_fRadius = 2.0f;
        for (s32 i = 0; i < colModel->m_nNumSpheres; i++) {
            colModel->m_pSpheres[i].m_fRadius = 0.3f;
        }
    }

    if ((((tHandlingData*)m_pHandlingData)->m_nHandlingFlags & 0x10000000) && adjustColModel) {
        f32 safePos = 0.25f - m_fHeightAboveRoad;
        for (s32 i = 0; i < colModel->m_nNumSpheres; i++) {
            CColSphere* sph = &colModel->m_pSpheres[i];
            if (sph->m_vecCenter.z - sph->m_fRadius < safePos) {
                if (sph->m_fRadius > 0.4f) {
                    f32 d = sph->m_vecCenter.z - safePos;
                    sph->m_fRadius = (d > 0.4f) ? d : 0.4f;
                }
                sph->m_vecCenter.z = safePos + sph->m_fRadius;
            }
        }
    }
}

extern "C" void FUN_001345a0(CAutomobile* self) {
    self->SetupSuspensionLines();
}
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_001345a0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::HydraulicControl(void) {
    CVehicleModelInfo* mi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    CColModel* normalColModel = mi->base.GetColModel();
    f32 wheelRadius = mi->m_wheelScale * 0.5f;
    CPlayerInfo* playerInfo = &((CPlayerInfo*)gPlayers)[PlayerInFocus];
    CColModel* specialColModel = &playerInfo->m_ColModel;

    float wheelPositions[4];

    if (m_nEntityStatus != STATUS_PLAYER) {
        // Reset hydraulics for non-player cars.
        if (!m_bUsingSpecialColModel) {
            return;
        }

        CColLine* specialLines = specialColModel->GetLines();
        for (s32 i = 0; i < 4; i++) {
            wheelPositions[i] = specialLines[i].m_vecStart.z -
                                m_aWheelSuspHeights[i] * m_aWheelSuspLineLen[i];
        }

        tHandlingData* handling = (tHandlingData*)m_pHandlingData;
        CColLine* normalLines = normalColModel->GetLines();
        for (s32 i = 0; i < 4; i++) {
            m_aWheelSuspSpringLen[i] = handling->m_fSuspensionUpperLimit -
                                       handling->m_fSuspensionLowerLimit;
            m_aWheelSuspLineLen[i] = normalLines[i].m_vecStart.z - normalLines[i].m_vecEnd.z;
            m_aWheelSuspHeights[i] = (normalLines[i].m_vecStart.z - wheelPositions[i]) /
                                     m_aWheelSuspLineLen[i];
            if (m_aWheelSuspHeights[i] > 1.0f) {
                m_aWheelSuspHeights[i] = 1.0f;
            }
        }

        if (m_nHydraulicTimer == 0) {
            DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, 0x14, 0.0f, 1.0f);
        } else if (m_nHydraulicTimer >= 100) {
            DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, 0x15, 0.0f, 1.0f);
        }

        if (playerInfo->m_pVehicleEx == this) {
            playerInfo->m_pVehicleEx = NULL;
        }
        m_nHydraulicTimer = 0;
        m_bUsingSpecialColModel = false;
        return;
    }

    // Player car.
    tHandlingData* handling = (tHandlingData*)m_pHandlingData;
    f32 normalLowerLimit = handling->m_fSuspensionLowerLimit;
    f32 normalUpperLimit = handling->m_fSuspensionUpperLimit;
    f32 extendedLowerLimit = normalLowerLimit - 0.2f;
    f32 extendedUpperLimit = normalUpperLimit - 0.2f;
    f32 normalSpringLength = normalUpperLimit - normalLowerLimit;
    f32 extendedSpringLength = extendedUpperLimit - extendedLowerLimit;

    if (!m_bUsingSpecialColModel) {
        // Initialise the special collision model.
        if (playerInfo->m_pVehicleEx != NULL && playerInfo->m_pVehicleEx != this) {
            playerInfo->m_pVehicleEx->m_bUsingSpecialColModel = false;
        }
        playerInfo->m_pVehicleEx = this;
        FUN_00288540(specialColModel, normalColModel);
        m_bUsingSpecialColModel = true;

        CColLine* specialLines = specialColModel->GetLines();
        CColLine* normalLines = normalColModel->GetLines();

        if (m_fVelocityChangeForAudio > 0.1f) {
            m_nHydraulicTimer = 20;
        } else {
            m_nHydraulicTimer = 0;
            normalUpperLimit += -0.16f;
            normalLowerLimit += 0.16f;
            normalSpringLength = normalUpperLimit - normalLowerLimit;
            DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, 0x15, 0.0f, 1.0f);
        }

        f32 normalLineLength = normalSpringLength + wheelRadius;
        for (s32 i = 0; i < 4; i++) {
            wheelPositions[i] = normalLines[i].m_vecStart.z -
                                m_aWheelSuspHeights[i] * m_aWheelSuspLineLen[i];
            CVectorPad pos;
            mi->GetWheelPosn(i, pos, 0);
            pos.z += normalUpperLimit;
            specialLines[i].m_vecStart = pos;
            pos.z -= normalLineLength;
            specialLines[i].m_vecEnd = pos;
            m_aWheelSuspSpringLen[i] = normalSpringLength;
            m_aWheelSuspLineLen[i] = normalLineLength;

            if (m_aWheelSuspHeights[i] < 1.0f) {
                m_aWheelSuspHeights[i] = (specialLines[i].m_vecStart.z - wheelPositions[i]) /
                                         normalLineLength;
                if (m_aWheelSuspHeights[i] > 1.0f) {
                    m_aWheelSuspHeights[i] = 1.0f;
                }
            }
        }
        DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, 0x15, 0.0f, 1.0f);

        // Adjust the special collision model bounds.
        CVectorPad pos;
        mi->GetWheelPosn(0, pos, 0);
        f32 minz = pos.z + extendedLowerLimit - wheelRadius;
        if (minz < specialColModel->m_boundBox.m_vecMin.z) {
            specialColModel->m_boundBox.m_vecMin.z = minz;
        }
        f32 minMagSq = specialColModel->m_boundBox.m_vecMin.MagnitudeSqr();
        f32 maxMagSq = specialColModel->m_boundBox.m_vecMax.MagnitudeSqr();
        f32 radius = sqrtf_ee(maxMagSq > minMagSq ? maxMagSq : minMagSq);
        if (specialColModel->m_boundSphere.m_fRadius < radius) {
            specialColModel->m_boundSphere.m_fRadius = radius;
        }
        return;
    }

    if (playerInfo->m_WBState != WBSTATE_PLAYING) {
        return;
    }

    bool setPrevRatio = false;
    if (m_nHydraulicTimer < 20 && m_fVelocityChangeForAudio > 0.2f) {
        if (m_nHydraulicTimer == 0) {
            m_nHydraulicTimer = 20;
            DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, 0x14, 0.0f, 1.0f);
            setPrevRatio = true;
        } else {
            m_nHydraulicTimer++;
        }
    } else if (m_nHydraulicTimer != 0) {
        if (m_nHydraulicTimer < 21 && m_fVelocityChangeForAudio < 0.1f) {
            m_nHydraulicTimer--;
            if (m_nHydraulicTimer == 0) {
                DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, 0x15, 0.0f, 1.0f);
            }
        }
    }

    CColLine* specialLines = specialColModel->GetLines();
    bool playNormalSound = false;
    if (CPad::GetPad(0)->HornJustDown()) {
        // Switch between normal and extended suspension.
        if (m_nHydraulicTimer < 100) {
            m_nHydraulicTimer = 100;
        } else if (m_fVelocityChangeForAudio > 0.1f) {
            m_nHydraulicTimer = 20;
        } else {
            m_nHydraulicTimer = 0;
        }

        if (m_nHydraulicTimer < 100) {
            if (m_nHydraulicTimer == 0) {
                normalUpperLimit += -0.16f;
                normalLowerLimit += 0.16f;
                normalSpringLength = normalUpperLimit - normalLowerLimit;
            }

            f32 normalLineLength = normalSpringLength + wheelRadius;
            for (s32 i = 0; i < 4; i++) {
                wheelPositions[i] = specialLines[i].m_vecStart.z -
                                    m_aWheelSuspHeights[i] * m_aWheelSuspLineLen[i];
                CVectorPad pos;
                mi->GetWheelPosn(i, pos, 0);
                pos.z += normalUpperLimit;
                specialLines[i].m_vecStart = pos;
                pos.z -= normalLineLength;
                specialLines[i].m_vecEnd = pos;
                m_aWheelSuspSpringLen[i] = normalSpringLength;
                m_aWheelSuspLineLen[i] = normalLineLength;

                if (m_aWheelSuspHeights[i] < 1.0f) {
                    m_aWheelSuspHeights[i] = (specialLines[i].m_vecStart.z - wheelPositions[i]) /
                                             normalLineLength;
                    if (m_aWheelSuspHeights[i] > 1.0f) {
                        m_aWheelSuspHeights[i] = 1.0f;
                    }
                }
            }
            playNormalSound = true;
        } else {
            f32 extendedLineLength = extendedSpringLength + wheelRadius;
            for (s32 i = 0; i < 4; i++) {
                wheelPositions[i] = specialLines[i].m_vecStart.z -
                                    m_aWheelSuspHeights[i] * m_aWheelSuspLineLen[i];
                CVectorPad pos;
                mi->GetWheelPosn(i, pos, 0);
                pos.z += extendedUpperLimit;
                specialLines[i].m_vecStart = pos;
                pos.z -= extendedLineLength;
                specialLines[i].m_vecEnd = pos;
                m_aWheelSuspSpringLen[i] = extendedSpringLength;
                m_aWheelSuspLineLen[i] = extendedLineLength;

                if (m_aWheelSuspHeights[i] < 1.0f) {
                    m_aWheelSuspHeights[i] = (specialLines[i].m_vecStart.z - wheelPositions[i]) /
                                             extendedLineLength;
                    if (m_aWheelSuspHeights[i] > 1.0f) {
                        m_aWheelSuspHeights[i] = 1.0f;
                    }
                }
                setPrevRatio = true;
            }
            DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, 0x14, 0.0f, 1.0f);
        }
    } else {
        // Analog stick controls individual wheel suspension.
        f32 suspChange[4];
        f32 maxDelta = 0.0f;
        f32 rightStick = (f32)CPad::GetPad(0)->GetCarGunLeftRight(0) * 0.0078125f;
        f32 rearStick = (f32)CPad::GetPad(0)->GetCarGunUpDown() * 0.0078125f;
        f32 frontStick = -rearStick;
        f32 leftStick = -rightStick;
        suspChange[0] = MaxF(frontStick + leftStick, 0.0f);
        suspChange[1] = MaxF(rearStick + leftStick, 0.0f);
        suspChange[2] = MaxF(frontStick + rightStick, 0.0f);
        suspChange[3] = MaxF(rearStick + rightStick, 0.0f);

        if (m_nHydraulicTimer < 100) {
            if (m_nHydraulicTimer == 0) {
                normalUpperLimit += -0.16f;
                normalLowerLimit += 0.16f;
                normalSpringLength = normalUpperLimit - normalLowerLimit;
            }

            for (s32 i = 0; i < 4; i++) {
                if (suspChange[i] > 1.0f) {
                    suspChange[i] = 1.0f;
                }
                f32 upperLimit = suspChange[i] * (extendedUpperLimit - normalUpperLimit) +
                                 normalUpperLimit;
                f32 springLength = suspChange[i] * (extendedSpringLength - normalSpringLength) +
                                   normalSpringLength;
                f32 lineLength = springLength + wheelRadius;

                wheelPositions[i] = specialLines[i].m_vecStart.z -
                                    m_aWheelSuspHeights[i] * m_aWheelSuspLineLen[i];
                CVectorPad pos;
                mi->GetWheelPosn(i, pos, 0);
                pos.z += upperLimit;
                specialLines[i].m_vecStart = pos;
                pos.z -= lineLength;
                f32 delta = pos.z - specialLines[i].m_vecEnd.z;
                if (Abs(delta) > Abs(maxDelta)) {
                    maxDelta = delta;
                }
                specialLines[i].m_vecEnd = pos;
                m_aWheelSuspSpringLen[i] = springLength;
                m_aWheelSuspLineLen[i] = lineLength;

                if (m_aWheelSuspHeights[i] < 1.0f) {
                    m_aWheelSuspHeights[i] = (specialLines[i].m_vecStart.z - wheelPositions[i]) /
                                             lineLength;
                    if (m_aWheelSuspHeights[i] > 1.0f) {
                        m_aWheelSuspHeights[i] = 1.0f;
                    }
                }
            }
        } else {
            if (m_nHydraulicTimer < 104) {
                m_nHydraulicTimer++;
            }
            if (m_fVelocityChangeForAudio < 0.1f) {
                normalUpperLimit += -0.16f;
                normalLowerLimit += 0.16f;
                normalSpringLength = normalUpperLimit - normalLowerLimit;
            }

            for (s32 i = 0; i < 4; i++) {
                if (suspChange[i] > 1.0f) {
                    suspChange[i] = 1.0f;
                }
                f32 upperLimit = suspChange[i] * (normalUpperLimit - extendedUpperLimit) +
                                 extendedUpperLimit;
                f32 springLength = suspChange[i] * (normalSpringLength - extendedSpringLength) +
                                   extendedSpringLength;
                f32 lineLength = springLength + wheelRadius;

                wheelPositions[i] = specialLines[i].m_vecStart.z -
                                    m_aWheelSuspHeights[i] * m_aWheelSuspLineLen[i];
                CVectorPad pos;
                mi->GetWheelPosn(i, pos, 0);
                pos.z += upperLimit;
                specialLines[i].m_vecStart = pos;
                pos.z -= lineLength;
                f32 delta = pos.z - specialLines[i].m_vecEnd.z;
                if (Abs(delta) > Abs(maxDelta)) {
                    maxDelta = delta;
                }
                specialLines[i].m_vecEnd = pos;
                m_aWheelSuspSpringLen[i] = springLength;
                m_aWheelSuspLineLen[i] = lineLength;

                if (m_aWheelSuspHeights[i] < 1.0f) {
                    m_aWheelSuspHeights[i] = (specialLines[i].m_vecStart.z - wheelPositions[i]) /
                                             lineLength;
                    if (m_aWheelSuspHeights[i] > 1.0f) {
                        m_aWheelSuspHeights[i] = 1.0f;
                    }
                }
            }
        }

        f32 limitDiff = extendedLowerLimit - normalLowerLimit;
        if (limitDiff != 0.0f && Abs(maxDelta / limitDiff) > 0.01f) {
            f32 f = (limitDiff + maxDelta) * 0.5f / limitDiff;
            if (f < 0.0f) {
                f = 0.0f;
            } else if (f > 1.0f) {
                f = 1.0f;
            }
            DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, 0x16, f, 1.0f);
            if (f < 0.4f || f > 0.6f) {
                setPrevRatio = true;
            }
            if (f < 0.25f) {
                playNormalSound = true;
            } else if (f > 0.75f) {
                DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, 0x14, 0.0f, 1.0f);
            }
        }
    }

    if (playNormalSound) {
        DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, 0x15, 0.0f, 1.0f);
    }

    if (setPrevRatio) {
        for (s32 i = 0; i < 4; i++) {
            f32 wheelRadiusRel = 1.0f - m_aWheelSuspSpringLen[i] / m_aWheelSuspLineLen[i];
            m_aWheelSuspHeightsPrev[i] = (m_aWheelSuspHeights[i] - wheelRadiusRel) /
                                         (1.0f - wheelRadiusRel);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00134a28);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile_GetComponentWorldPosition(CAutomobile* self, s32 nodeId, CVectorPad* outPos) __asm__("FUN_00135ae8");
void CAutomobile_GetComponentWorldPosition(CAutomobile* self, s32 nodeId, CVectorPad* outPos) {
    if (self->m_aCarNodes[nodeId] != NULL) {
        u8* ltm = RwFrameGetLTM(self->m_aCarNodes[nodeId]);
        CVector* src = reinterpret_cast<CVector*>(ltm + 0x30);
        CVectorPad pos;
        pos.x = src->x;
        pos.y = src->y;
        pos.z = src->z;
        outPos->x = pos.x;
        outPos->y = pos.y;
        outPos->z = pos.z;
        outPos->pad = pos.pad;
    }
}
#else
extern "C" void FUN_00135ae8(CAutomobile* self, s32 nodeId, CVectorPad* outPos) {
    if (self->m_aCarNodes[nodeId] != NULL) {
        u8* ltm = RwFrameGetLTM(self->m_aCarNodes[nodeId]);
        CVector* src = (CVector*)(ltm + 0x30);
        CVectorPad pos;
        pos.x = src->x;
        pos.y = src->y;
        pos.z = src->z;
        outPos->x = pos.x;
        outPos->y = pos.y;
        outPos->z = pos.z;
        outPos->pad = pos.pad;
    }
}
#endif

extern "C" {

s32 func_00135B50(CAutomobile* self, s32 nodeId) {
    return self->m_aCarNodes[nodeId] != NULL;
}

}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::OpenDoorInternal(s32 component, s32 door, f32 openRatio) {
    RwFrame* componentFrame = reinterpret_cast<RwFrame*>(m_aCarNodes[component]);
    CAttachedMatrix mat(&componentFrame->modelling);
    CVectorPad pos = mat.m_matrix.GetPosition();
    f32 axes[3];
    ZeroMemory(axes, 0, sizeof(axes));

    CDoor& doorRef = m_aDoors[door];
    s32 wasClosed = 0;
    if (FUN_002f4630(&doorRef) != 0) {
        RwFrameForAllObjects(componentFrame, (void*)FUN_00394b68, 0x800);
        wasClosed = 1;
    }

    FUN_002f4510(openRatio, &doorRef);

    if (wasClosed) {
        if (doorRef.m_fAngle != FUN_002f45e0(&doorRef)) {
            RwFrameForAllObjects(componentFrame, (void*)FUN_00394b40, 0x800);
            Audio_PlayOneShotIfInactive(0.0f, &D_00520D60, m_audioEntityId, (u16)(door + 6), this);
        }
    } else if (openRatio == 0.0f) {
        if (m_damageManager.GetDoorStatus(door) == DOOR_STATUS_SWINGING) {
            CDamageManager_SetDoorStatus(&m_damageManager, door, DOOR_STATUS_OK);
        }
        if (component != CAR_DOOR_LR || IsDoorReady(DOOR_REAR_RIGHT)) {
            Audio_PlayOneShotIfInactive(0.0f, &D_00520D60, m_audioEntityId, (u16)door, this);
        }
    }

    axes[doorRef.m_nAxis] = doorRef.m_fAngle;
    mat.m_matrix.SetRotate(axes[0], axes[1], axes[2]);
    mat.m_matrix.Translate(pos);
    mat.UpdateRW();
}
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00135b68);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::ProcessOpenDoorInternal(u32 component, u32 anim, f32 time) {
    if (m_bIsVan) {
        if (component == CAR_DOOR_RR && (anim == 0xB2 || anim == 0xB4) &&
            IsDoorReady(DOOR_REAR_LEFT)) {
            ProcessOpenDoor(CAR_DOOR_LR, anim, time);
        }
        if (component == CAR_DOOR_LR && (anim == 0xAE || anim == 0xB0) &&
            IsDoorReady(DOOR_REAR_RIGHT)) {
            ProcessOpenDoor(CAR_DOOR_RR, anim, time);
        }
    }

    s32 door;
    switch (component) {
    case CAR_DOOR_RR:
        door = DOOR_REAR_RIGHT;
        break;
    case CAR_DOOR_RF:
        door = DOOR_FRONT_RIGHT;
        break;
    case CAR_DOOR_LF:
        door = DOOR_FRONT_LEFT;
        break;
    case CAR_DOOR_LR:
        door = DOOR_REAR_LEFT;
        break;
    default:
        return;
    }

    if (IsDoorMissingV(door)) {
        return;
    }

    f32 threshold;
    switch (anim) {
    case 0x3F:
    case 0x43:
    case 0x57:
        threshold = 0.89f;
        if (time > 0.41f && time < 0.89f) {
            f32 ratio = (time - 0.41f) / 0.48f;
            if (ratio > FUN_002f4590(&m_aDoors[door])) {
                OpenDoor(component, door, ratio);
            }
            return;
        }
        break;
    case 0x49:
    case 0x4A:
    case 0x5D:
    case 0x5E:
        if (time > 0.2f && time < 0.63f) {
            f32 ratio = 1.0f - (time - 0.2f) / 0.43f;
            if (ratio < FUN_002f4590(&m_aDoors[door])) {
                OpenDoor(component, door, ratio);
            }
            return;
        }
        if (time <= 0.63f) {
            return;
        }
        OpenDoor(component, door, 0.0f);
        return;
    case 0x4B:
    case 0x4C:
        if (time < 0.6f && time > 0.1f) {
            f32 ratio = (time - 0.1f) / 0.3f;
            if (ratio > FUN_002f4590(&m_aDoors[door])) {
                OpenDoor(component, door, ratio);
            }
            return;
        }
        if (time > 0.6f && time < 0.95f) {
            f32 ratio = 1.0f - (time - 0.6f) / 0.35f;
            if (ratio < FUN_002f4590(&m_aDoors[door])) {
                OpenDoor(component, door, ratio);
            }
            return;
        }
        if (time <= 0.95f) {
            return;
        }
        OpenDoor(component, door, 0.0f);
        return;
    case 0x52:
    case 0x53:
    case 0x7A:
    case 0x7B:
        threshold = 0.43f;
        if (time > 0.06f && time < 0.43f) {
            f32 ratio = (time - 0.06f) / 0.37f;
            if (ratio > FUN_002f4590(&m_aDoors[door])) {
                OpenDoor(component, door, ratio);
            }
            return;
        }
        break;
    case 0x54:
    case 0x7C:
        if (time > 0.35f && time < 0.5f) {
            f32 ratio = 1.0f - (time - 0.35f) / 0.15f;
            OpenDoor(component, door, ratio);
            return;
        }
        if (time <= 0.5f) {
            return;
        }
        OpenDoor(component, door, 0.0f);
        return;
    case 0x59:
    case 0x5A:
        OpenDoor(component, door, 1.0f);
        return;
    case 0xAD:
        OpenDoor(component, door, time);
        return;
    case 0xAE:
    case 0xB2:
        threshold = 0.55f;
        if (time > 0.37f && time < 0.55f) {
            f32 ratio = (time - 0.37f) / 0.18f;
            OpenDoor(component, door, ratio);
            return;
        }
        break;
    case 0xB0:
    case 0xB4:
        if (time > 0.5f && time < 0.8f) {
            f32 ratio = 1.0f - (time - 0.5f) / 0.3f;
            OpenDoor(component, door, ratio);
            return;
        }
        if (time <= 0.8f) {
            return;
        }
        OpenDoor(component, door, 0.0f);
        return;
    case 0xB1:
    case 0xB5:
        threshold = 0.6f;
        if (time > 0.5f && time < 0.6f) {
            f32 ratio = (time - 0.5f) / 0.1f;
            OpenDoor(component, door, ratio);
            return;
        }
        break;
    case 0xB6:
    case 0xB7:
        threshold = 0.8f;
        if (time > 0.66f && time < 0.8f) {
            f32 ratio = (time - 0.66f) / 0.14f;
            OpenDoor(component, door, ratio);
            return;
        }
        break;
    case 0xB8:
    case 0xB9:
        if (time > 1.0f && time < 1.13f) {
            f32 ratio = 1.0f - (time - 1.0f) / 0.13f;
            if (ratio < FUN_002f4590(&m_aDoors[door])) {
                OpenDoor(component, door, ratio);
            }
            return;
        }
        if (time <= 1.13f) {
            return;
        }
        OpenDoor(component, door, 0.0f);
        return;
    case 0xBA:
        threshold = 0.3f;
        if (time > 0.0f && time < 0.3f) {
            OpenDoor(component, door, time / 0.3f);
            return;
        }
        break;
    default:
        return;
    }

    if (time > threshold) {
        OpenDoor(component, door, 1.0f);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00135f90);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
bool CAutomobile::IsDoorReadyInternal(s32 door) {
    if (FUN_002f4630(&m_aDoors[door]) != 0) {
        return true;
    }
    if (IsDoorMissingV(door)) {
        return true;
    }
    u8 mask = 0;
    switch (door) {
    case DOOR_REAR_LEFT:
        mask = CAR_DOOR_FLAG_LR;
        break;
    case DOOR_FRONT_LEFT:
        mask = CAR_DOOR_FLAG_LF;
        break;
    case DOOR_REAR_RIGHT:
        mask = CAR_DOOR_FLAG_RR;
        break;
    case DOOR_FRONT_RIGHT:
        mask = CAR_DOOR_FLAG_RF;
        break;
    }
    return (m_nGettingInDoorFlags & mask) == 0;
}
#else
extern "C" s32 FUN_00136688(CAutomobile* self, s32 door) {
    typedef s32 (*IsDoorMissingFn)(CAutomobile*, s32);
    if (FUN_002f4630(&self->m_aDoors[door]) != 0) {
        return 1;
    }
    if (((IsDoorMissingFn)(*(void**)(*(u8**)((u8*)self + 0x5C) + 0x9C)))(self, door) != 0) {
        return 1;
    }
    u8 mask = 0;
    switch (door) {
    case 4:
        mask = 2;
        break;
    case 2:
        mask = 1;
        break;
    case 5:
        mask = 8;
        break;
    case 3:
        mask = 4;
        break;
    }
    return (*((u8*)self + 0x233) & mask) == 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
bool CAutomobile::IsDoorFullyOpenInternal(s32 door) {
    if (FUN_002f4670(&m_aDoors[door]) != 0 || IsDoorMissingV(door)) {
        return true;
    }
    return false;
}
#else
extern "C" s32 FUN_00136748(CAutomobile* self, s32 door) {
    typedef s32 (*IsDoorMissingFn)(CAutomobile*, s32);
    if (FUN_002f4670(&self->m_aDoors[door]) != 0 ||
        ((IsDoorMissingFn)(*(void**)(*(u8**)((u8*)self + 0x5C) + 0x9C)))(self, door) != 0) {
        return 1;
    }
    return 0;
}
#endif

extern "C" {

s32 func_001367B0(CAutomobile* self, s32 door) {
    return FUN_002f4630(&self->m_aDoors[door]) != 0;
}

s32 FUN_001367e0(CAutomobile* self) {
    u8 status = ((s32 (*)(void*))CDamageManager_GetDoorStatus)(&self->m_damageManager);
    return status == 3;
}

}

#ifdef NON_MATCHING
extern "C" s32 HasDualVariation(CAutomobile* self) __asm__("func_00136808");
extern "C" s32 HasDualVariation(CAutomobile* self) {
    s16 modelIndex = self->m_nModelIndex;
    if (modelIndex == 0xFE ||
        (modelIndex == 0x10A && self->m_nVariationA != 0 && self->m_nVariationB != 0) ||
        (modelIndex == 0xCE && self->m_nVariationA != 0 && self->m_nVariationB != 0)) {
        return 1;
    }
    return 0;
}
#else
extern "C" s32 func_00136808(CAutomobile* self) {
    s16 mi = self->m_nModelIndex;
    if (mi == 0xFE ||
        (mi == 0x10A && *((s8*)self + 0x22C) != 0 && *((s8*)self + 0x22D) != 0) ||
        (mi == 0xCE && *((s8*)self + 0x22C) != 0 && *((s8*)self + 0x22D) != 0)) {
        return 1;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::dmgDrawCarCollidingParticles(f32 amount, const CVectorPad* pos) {
    if (!GetIsOnScreen()) {
        return;
    }

    s32 n = (s32)amount;
    FindPlayerSpeed();

    s32 numSparks = ((n / 20) + 4) & 0x1F;
    for (s32 i = 0; i < numSparks; i++) {
        CVectorPad vel;
        vel.x = Mul64(-0.1f, 0.1f);
        vel.y = Mul64(-0.1f, 0.1f);
        vel.z = 0.006f;
        CParticle_AddParticle(0.0f, 1, pos, &vel, 0, 0, 0, 0, 0);
    }

    s32 numDust = (n / 20) + 2;
    if (numDust > 15) {
        numDust = 15;
    }
    for (s32 i = 0; i < numDust; i++) {
        CVectorPad dustPos;
        dustPos.x = pos->x + Mul64(-1.2f, 1.2f);
        dustPos.y = pos->y + Mul64(-1.2f, 1.2f);
        dustPos.z = pos->z;
        CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
        CParticle_AddParticle(0.5f, 0x3D, &dustPos, &zeroVel, 0, 0, 0, 0, 0);
    }

    u32 col = m_nColIndices1_32;
    s32 numDebris = (n / 50) + 1;
    if (numDebris > 10) {
        numDebris = 10;
    }
    for (s32 i = 0; i < numDebris; i++) {
        CVectorPad debrisVel;
        debrisVel.x = Mul64(-0.25f, 0.25f);
        debrisVel.y = Mul64(-0.25f, 0.25f);
        debrisVel.z = Mul64(0.1f, 0.25f);
        s32 frame = (s32)((Mul64(FUN_00408058(), 4) << 1) >> 32);
        s32 rot = (s32)((Mul64(FUN_00408058(), 0x50) << 1) >> 32) - 0x28;
        f32 size = Mul64(0.02f, 0.08f);
        CParticle_AddParticleColor(size, 0x3E, pos, &debrisVel, 0, &col, rot, 0, frame, 0);
    }
}

extern "C" void FUN_00136868(f32 amount, CAutomobile* self, const CVectorPad* pos) {
    self->dmgDrawCarCollidingParticles(amount, pos);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00136868);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::VehicleDamage(f32 impulse, u16 damagedPiece) {
    const f32 IMPACT_DAMAGE_MULTIPLIER = 0.333f;
    const s16 MODEL_RC_RAIDER = -0x3cc;
    const s16 MODEL_RC_GOBLIN = -0x3cb;
    const s16 MODEL_DODO = -0x3b6;
    const s16 MODEL_SECURICA = -0x3be;
    const s16 MODEL_BFINJECT = -0x3c7;
    const s16 MODEL_TRAIN = -0x3ab;
    const s32 WEAPONTYPE_RAMMEDBYCAR = 0x2a;
    const s32 SOUND_CAR_LIGHT_BREAK = 0x13;
    const s32 SOUND_PED_CRASH = 0x8f;

    f32 damageMultiplier = IMPACT_DAMAGE_MULTIPLIER;

    if (impulse == 0.0f) {
        impulse = m_fDamageImpulse;
        damagedPiece = static_cast<u16>(m_nDamagePieceType);
        damageMultiplier = 1.0f;
    }

    if (m_nEntityStatus == STATUS_PLAYER && CStats::GetPercentageProgress() >= 100.0f) {
        impulse *= 0.5f;
    }

    CVectorPad pos(0.0f, 0.0f, 0.0f);

    if (!m_bCanBeDamaged) {
        return;
    }

    if (m_pDamageEntity != NULL && m_pDamageEntity->IsPed()) {
        CPed* damagePed = static_cast<CPed*>(m_pDamageEntity);
        if (damagePed->bIsStanding) {
            f32 speed = damagePed->m_vecAnimMoveDelta.y * DotProduct(damagePed->GetForward(), DamageNormal());
            if (speed < 0.0f) {
                impulse = MaxF(impulse + speed * damagePed->m_fMass, 0.0f);
            }
        }
    }

    if (GetUp().z < 0.0f && this != FindPlayerVehicle()) {
        if (m_bNotDamagedUpsideDown || m_bIsInWater) {
            return;
        }
        if (m_nEntityStatus != STATUS_WRECKED) {
            m_fHealth = MaxF(m_fHealth - 4.0f * CTimer::GetTimeStep(), 0.0f);
        }
    }

    bool isRcVehicle = m_nModelIndex == MODEL_RC_RAIDER || m_nModelIndex == MODEL_RC_GOBLIN;
    f32 minImpulse = isRcVehicle ? 1.0f : 25.0f;
    if (impulse > minImpulse && m_nEntityStatus != STATUS_WRECKED) {
        if (m_bIsLawEnforcer &&
            FindPlayerVehicle() != NULL &&
            FindPlayerVehicle() == m_pDamageEntity &&
            m_nEntityStatus != STATUS_ABANDONED &&
            FindPlayerVehicle()->m_vecFrictionMoveSpeed.Magnitude() >= m_vecFrictionMoveSpeed.Magnitude() &&
            FindPlayerVehicle()->m_vecFrictionMoveSpeed.Magnitude() > 0.1f) {
            CPed_SetWantedLevelNoDrop(FindPlayerPed(), 1);
        }

        if (m_nEntityStatus == STATUS_PLAYER && impulse > 50.0f) {
            u8 freq = static_cast<u8>(static_cast<s32>(
                MinF(0.4f * impulse * 2000.0f / m_fMass + 100.0f, 250.0f)));
            CPad::GetPad(0)->StartShake(static_cast<s16>(40000 / freq), freq);
        }

        if (m_nEntityStatus != STATUS_PLAYER && m_bOnlyDamagedByPlayer) {
            if (m_pDamageEntity != FindPlayerPed() &&
                m_pDamageEntity != FindPlayerVehicle()) {
                return;
            }
        }

        if (m_pDamageEntity != NULL && m_pDamageEntity->IsVehicle()) {
            m_nLastWeaponDamaged = WEAPONTYPE_RAMMEDBYCAR;
            m_pLastDamageEntity = m_pDamageEntity;
        } else if (m_pDamageEntity != NULL && m_pDamageEntity->IsSpecialEntity()) {
            CSpecialCarEntity* specialEntity = static_cast<CSpecialCarEntity*>(m_pDamageEntity);
            CSpecialCarAttachment* attachment = specialEntity->m_pAttachedEntity;
            if (attachment != NULL && attachment->IsType(func_00470C20) != 0) {
                m_nLastWeaponDamaged = WEAPONTYPE_RAMMEDBYCAR;
                m_pLastDamageEntity = m_pDamageEntity;
            }
        }

        if (m_bCollisionProof) {
            return;
        }

        if (m_pDamageEntity != NULL) {
            if (m_pDamageEntity->IsBuilding() &&
                DotProduct(DamageNormal(), GetUp()) > 0.6f) {
                return;
            }
        }

        s32 oldLightStatus[4];
        for (s32 i = 0; i < 4; i++) {
            oldLightStatus[i] = m_damageManager.GetLightStatus(i);
        }

        if (GetUp().z > 0.0f || m_vecFrictionMoveSpeed.MagnitudeSqr() > 0.1f) {
            f32 impulseMult = m_bMoreResistantToDamage ? 0.1875f : 1.5f;
            tHandlingData* handling = reinterpret_cast<tHandlingData*>(m_pHandlingData);
            f32 collisionDamageMult = handling->m_fCollisionDamageMultiplier;

            switch (damagedPiece) {
            case CAR_PIECE_BUMP_FRONT:
                GetComponentWorldPosition(CAR_BUMP_FRONT, pos);
                FUN_00136868(impulse * damageMultiplier, this, &pos);
                if (m_damageManager.ApplyDamage(COMPONENT_BUMPER_FRONT, impulse * impulseMult, collisionDamageMult)) {
                    CAutomobile_SetBumperDamage(this, CAR_BUMP_FRONT, VEHBUMPER_FRONT, false);
                }
                if (m_aCarNodes[CAR_BONNET] != NULL &&
                    m_damageManager.GetPanelStatus(VEHBUMPER_FRONT) == PANEL_STATUS_MISSING) {
            case CAR_PIECE_BONNET:
                    GetComponentWorldPosition(CAR_BONNET, pos);
                    FUN_00136868(impulse * damageMultiplier, this, &pos);
                    if (m_nModelIndex != MODEL_DODO &&
                        m_damageManager.ApplyDamage(COMPONENT_DOOR_BONNET, impulse * impulseMult, collisionDamageMult)) {
                        CAutomobile_SetDoorDamage(this, CAR_BONNET, DOOR_BONNET, false);
                    }
                }
                break;

            case CAR_PIECE_BUMP_REAR:
                GetComponentWorldPosition(CAR_BUMP_REAR, pos);
                FUN_00136868(impulse * damageMultiplier, this, &pos);
                if (m_damageManager.ApplyDamage(COMPONENT_BUMPER_REAR, impulse * impulseMult, collisionDamageMult)) {
                    CAutomobile_SetBumperDamage(this, CAR_BUMP_REAR, VEHBUMPER_REAR, false);
                }
                if (m_aCarNodes[CAR_BOOT] != NULL &&
                    m_damageManager.GetPanelStatus(VEHBUMPER_REAR) == PANEL_STATUS_MISSING) {
            case CAR_PIECE_BOOT:
                    GetComponentWorldPosition(CAR_BOOT, pos);
                    FUN_00136868(impulse * damageMultiplier, this, &pos);
                    if (m_damageManager.ApplyDamage(COMPONENT_DOOR_BOOT, impulse * impulseMult, collisionDamageMult)) {
                        CAutomobile_SetDoorDamage(this, CAR_BOOT, DOOR_BOOT, false);
                    }
                }
                break;

            case CAR_PIECE_DOOR_LF:
                GetComponentWorldPosition(CAR_DOOR_LF, pos);
                FUN_00136868(impulse * damageMultiplier, this, &pos);
                if (m_damageManager.ApplyDamage(COMPONENT_DOOR_FRONT_LEFT, impulse * impulseMult, collisionDamageMult)) {
                    CAutomobile_SetDoorDamage(this, CAR_DOOR_LF, DOOR_FRONT_LEFT, false);
                }
                break;

            case CAR_PIECE_DOOR_RF:
                GetComponentWorldPosition(CAR_DOOR_RF, pos);
                FUN_00136868(impulse * damageMultiplier, this, &pos);
                if (m_damageManager.ApplyDamage(COMPONENT_DOOR_FRONT_RIGHT, impulse * impulseMult, collisionDamageMult)) {
                    CAutomobile_SetDoorDamage(this, CAR_DOOR_RF, DOOR_FRONT_RIGHT, false);
                }
                break;

            case CAR_PIECE_DOOR_LR:
                GetComponentWorldPosition(CAR_DOOR_LR, pos);
                FUN_00136868(impulse * damageMultiplier, this, &pos);
                if (m_damageManager.ApplyDamage(COMPONENT_DOOR_REAR_LEFT, impulse * impulseMult, collisionDamageMult)) {
                    CAutomobile_SetDoorDamage(this, CAR_DOOR_LR, DOOR_REAR_LEFT, false);
                }
                break;

            case CAR_PIECE_DOOR_RR:
                GetComponentWorldPosition(CAR_DOOR_RR, pos);
                FUN_00136868(impulse * damageMultiplier, this, &pos);
                if (m_damageManager.ApplyDamage(COMPONENT_DOOR_REAR_RIGHT, impulse * impulseMult, collisionDamageMult)) {
                    CAutomobile_SetDoorDamage(this, CAR_DOOR_RR, DOOR_REAR_RIGHT, false);
                }
                break;

            case CAR_PIECE_WING_LF:
                GetComponentWorldPosition(CAR_WING_LF, pos);
                FUN_00136868(impulse * damageMultiplier, this, &pos);
                if (m_damageManager.ApplyDamage(COMPONENT_PANEL_FRONT_LEFT, impulse * impulseMult, collisionDamageMult)) {
                    FUN_00137ee0(this, CAR_WING_LF, VEHPANEL_FRONT_LEFT, false);
                }
                break;

            case CAR_PIECE_WING_RF:
                GetComponentWorldPosition(CAR_WING_RF, pos);
                FUN_00136868(impulse * damageMultiplier, this, &pos);
                if (m_damageManager.ApplyDamage(COMPONENT_PANEL_FRONT_RIGHT, impulse * impulseMult, collisionDamageMult)) {
                    FUN_00137ee0(this, CAR_WING_RF, VEHPANEL_FRONT_RIGHT, false);
                }
                break;

            case CAR_PIECE_WING_LR:
                GetComponentWorldPosition(CAR_WING_LR, pos);
                FUN_00136868(impulse * damageMultiplier, this, &pos);
                if (m_damageManager.ApplyDamage(COMPONENT_PANEL_REAR_LEFT, impulse * impulseMult, collisionDamageMult)) {
                    FUN_00137ee0(this, CAR_WING_LR, VEHPANEL_REAR_LEFT, false);
                }
                break;

            case CAR_PIECE_WING_RR:
                GetComponentWorldPosition(CAR_WING_RR, pos);
                FUN_00136868(impulse * damageMultiplier, this, &pos);
                if (m_damageManager.ApplyDamage(COMPONENT_PANEL_REAR_RIGHT, impulse * impulseMult, collisionDamageMult)) {
                    FUN_00137ee0(this, CAR_WING_RR, VEHPANEL_REAR_RIGHT, false);
                }
                break;

            case CAR_PIECE_WHEEL_LF:
            case CAR_PIECE_WHEEL_LR:
            case CAR_PIECE_WHEEL_RF:
            case CAR_PIECE_WHEEL_RR:
                break;

            case CAR_PIECE_WINDSCREEN:
                if (m_damageManager.ApplyDamage(COMPONENT_PANEL_WINDSCREEN, impulse * impulseMult, collisionDamageMult)) {
                    u8 oldStatus = static_cast<u8>(m_damageManager.GetPanelStatus(VEHPANEL_WINDSCREEN));
                    FUN_00137ee0(this, CAR_WINDSCREEN, VEHPANEL_WINDSCREEN, false);
                    if (oldStatus != static_cast<u8>(m_damageManager.GetPanelStatus(VEHPANEL_WINDSCREEN))) {
                    }
                }
                break;
            }
        }

        tHandlingData* handling = reinterpret_cast<tHandlingData*>(m_pHandlingData);
        f32 damage = (impulse - minImpulse) * handling->m_fCollisionDamageMultiplier * 0.6f * damageMultiplier;

        if (m_nModelIndex == MODEL_SECURICA && m_pDamageEntity != NULL &&
            m_pDamageEntity->m_nEntityStatus == STATUS_PLAYER) {
            damage *= 7.0f;
        }

        if (isRcVehicle) {
            damage *= 30.0f;
        }

        if (damage > 0.0f) {
            if (damage > 5.0f &&
                m_pDriver != NULL &&
                m_pDamageEntity != NULL && m_pDamageEntity->IsVehicle()) {
                CVehicle* damageVehicle = static_cast<CVehicle*>(m_pDamageEntity);
                if ((this != FindPlayerVehicle() || damageVehicle->m_nVehicleCreatedBy != 2) &&
                    damageVehicle->m_pDriver != NULL) {
                    if (GetVehicleAppearance() == VEHICLE_APPEARANCE_CAR) {
                        CPed_Say(m_pDriver, SOUND_PED_CRASH);
                    } else {
                        CPed_Say(m_pDriver, SOUND_PED_CRASH);
                    }
                }
            }

            s16 oldHealth = static_cast<s16>(m_fHealth);
            if (this == FindPlayerVehicle()) {
                m_fHealth -= damage * (m_bTakeLessDamage ? 0.16666667f : 0.5f);
            } else if (m_bTakeLessDamage) {
                m_fHealth -= damage * 0.083333336f;
            } else if (m_pDamageEntity != NULL && FindPlayerVehicle() == m_pDamageEntity) {
                m_fHealth -= damage * 0.6666667f;
            } else {
                m_fHealth -= damage * 0.25f;
            }
            if (m_fHealth <= 0.0f && oldHealth > 0) {
                m_fHealth = 1.0f;
            }
        }

        for (s32 i = 0; i < 4; i++) {
            if (oldLightStatus[i] != LIGHT_STATUS_BROKEN &&
                m_damageManager.GetLightStatus(i) == LIGHT_STATUS_BROKEN) {
                DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, SOUND_CAR_LIGHT_BREAK, static_cast<f32>(i), 1.0f);
                break;
            }
        }
    }

    if (m_fHealth < 250.0f) {
        if (m_damageManager.GetEngineStatus() < ENGINE_STATUS_ON_FIRE) {
            m_damageManager.SetEngineStatus(ENGINE_STATUS_ON_FIRE);
            m_fFireBlowUpTimer = 0.0f;
            m_pSetOnFireEntity = m_pDamageEntity;
            if (m_pSetOnFireEntity != NULL) {
                CEntity_RegisterReference(m_pSetOnFireEntity, &m_pSetOnFireEntity);
            }
        }
    } else if (m_nModelIndex == MODEL_BFINJECT) {
        if (m_fHealth < 400.0f) {
            m_damageManager.SetEngineStatus(ENGINE_STATUS_SMOKE);
        } else if (m_fHealth < 600.0f) {
            m_damageManager.SetEngineStatus(ENGINE_STATUS_STEAM1);
        }
    }

    if (m_pDriver != NULL) {
        CPed* driver = static_cast<CPed*>(m_pDriver);
        if (driver->IsPlayer() != 0 && driver->GetPosition().z < 0.0f) {
            for (s32 i = 0; i < PHYSICAL_MAX_COLLISIONRECORDS; i++) {
                CEntity* ent = m_aCollisionRecords[i];
                if (ent != NULL && ent->IsVehicle() && ent->m_nModelIndex == MODEL_TRAIN) {
                    CVectorPad zero(0.0f, 0.0f, 0.0f);
                    if (static_cast<CPhysical*>(ent)->GetSpeed(zero).MagnitudeSqr() > D_00481A04) {
                        CPed* ped = FUN_00151df0(this, WEAPONTYPE_RAMMEDBYCAR, CAR_DOOR_LF, driver);
                        if (ped != NULL) {
                            MoveToNearestPathNode(ped);
                            CPed_SetDie(4.0f, 0.0f, ped, 0x10, 0);
                        }
                        static_cast<CVehicle*>(this)->BlowUpCar(ent);
                        return;
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00136c10);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::TellHeliToGoToCoors(f32 x, f32 y, f32 z, u8 speed) {
    AutoPilot.m_nCarMission = MISSION_HELI_FLYTOCOORS;
    AutoPilot.m_vecDestinationCoors.x = x;
    AutoPilot.m_vecDestinationCoors.y = y;
    AutoPilot.m_vecDestinationCoors.z = z;
    AutoPilot.m_nCruiseSpeed = speed;
    m_nEntityStatus = STATUS_PHYSICS;

    if (m_fOrientation == 0.0f) {
        f32 angle = CVectorAtan2(m_matrix.up.y, m_matrix.up.x);
        if (angle < 0.0f) {
            angle += 6.2831855f;
        }
        f32 orientation = angle + 3.1415927f;
        while (orientation > 6.2831855f) {
            orientation -= 6.2831855f;
        }
        m_fOrientation = orientation;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00137c78);
#endif

extern "C" {

void FUN_00137d68(f32 val, CAutomobile* self) {
    self->m_fUnk7E4 = val;
}

void FUN_00137d70(CAutomobile* self) {
    self->m_fUnk7E4 = -1.0f;
}

}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::TellPlaneToGoToCoors(f32 x, f32 y, f32 z, u8 speed) {
    AutoPilot.m_nCarMission = MISSION_PLANE_FLYTOCOORS;
    AutoPilot.m_vecDestinationCoors.x = x;
    AutoPilot.m_vecDestinationCoors.y = y;
    AutoPilot.m_vecDestinationCoors.z = z;
    AutoPilot.m_nCruiseSpeed = speed;
    m_nEntityStatus = STATUS_PHYSICS;

    if (m_fOrientation == 0.0f) {
        f32 angle = CVectorAtan2(m_matrix.up.y, m_matrix.up.x);
        if (angle < 0.0f) {
            angle += 6.2831855f;
        }
        m_fOrientation = angle;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00137d80);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::SetBumperDamage(s32 component, s32 panel, bool noFlyingComponents) {
    s32 status = m_damageManager.GetPanelStatus(panel);
    if (m_aCarNodes[component] == NULL) {
        return;
    }
    if (status == PANEL_STATUS_SMASHED1) {
        SetComponentVisibility(static_cast<RwFrame*>(m_aCarNodes[component]), 2);
    } else if (status == PANEL_STATUS_MISSING) {
        if (!noFlyingComponents) {
            SpawnFlyingComponent(component, 0);
        }
        SetComponentVisibility(static_cast<RwFrame*>(m_aCarNodes[component]), 0);
    }
}
#else
extern "C" void FUN_00137e28(CAutomobile* self, s32 nodeId, s32 panel, bool noFlying) {
    s32 FUN_00138280(CAutomobile* self, s32 nodeId, s32 unk);
    u8 status = (u8)FUN_003f4778(&self->m_damageManager, panel);
    if (self->m_aCarNodes[nodeId] == NULL) {
        return;
    }
    if (status == 1) {
        FUN_003f2340(self, self->m_aCarNodes[nodeId], 2);
    } else if (status == 3) {
        if (!noFlying) {
            FUN_00138280(self, nodeId, 0);
        }
        FUN_003f2340(self, self->m_aCarNodes[nodeId], 0);
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::SetPanelDamage(s32 component, s32 panel, bool noFlyingComponents) {
    u8 status = static_cast<u8>(m_damageManager.GetPanelStatus(panel));
    if (m_aCarNodes[component] == NULL) {
        return;
    }

    if (status == PANEL_STATUS_SMASHED1) {
        if (panel == VEHPANEL_WINDSCREEN) {
            DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, 0xC, 0.0f, 1.0f);
        }
        SetComponentVisibility(static_cast<RwFrame*>(m_aCarNodes[component]), 2);
    } else if (status == PANEL_STATUS_MISSING) {
        if (!noFlyingComponents) {
            SpawnFlyingComponent(component, 5);
        } else if (panel == VEHPANEL_WINDSCREEN) {
            CGlass_ShatterVehicleGlass(this, 0);
        }
        SetComponentVisibility(static_cast<RwFrame*>(m_aCarNodes[component]), 0);
    }
}
#else
extern "C" void FUN_00137ee0(CAutomobile* self, s32 nodeId, s32 panel, bool noFlying) {
    s32 FUN_00138280(CAutomobile* self, s32 nodeId, s32 unk);
    u8 status = (u8)FUN_003f4778(&self->m_damageManager, panel);
    if (self->m_aCarNodes[nodeId] == NULL) {
        return;
    }
    if (status == 1) {
        if (panel == 4) {
            DMAudio_PlayOneShot(D_00520D60, self->m_audioEntityId, 0xC, 0.0f, 1.0f);
        }
        FUN_003f2340(self, self->m_aCarNodes[nodeId], 2);
    } else if (status == 3) {
        if (!noFlying) {
            FUN_00138280(self, nodeId, 5);
        } else if (panel == 4) {
            CGlass_ShatterVehicleGlass(self, 0);
        }
        FUN_003f2340(self, self->m_aCarNodes[nodeId], 0);
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::SetDoorDamage(s32 component, s32 door, bool noFlyingComponents) {
    u8 status = (u8)m_damageManager.GetDoorStatus(door);
    if (m_aCarNodes[component] == NULL) {
        return;
    }

    if (m_nUnk354 == 4 && status == DOOR_STATUS_SWINGING) {
        status = DOOR_STATUS_MISSING;
        m_damageManager.SetDoorStatus(door, DOOR_STATUS_MISSING);
    }

    if (FUN_003e99a8(this) == 0 && status > DOOR_STATUS_SMASHED &&
        door != DOOR_BONNET && door != DOOR_BOOT) {
        status = DOOR_STATUS_SMASHED;
        m_damageManager.SetDoorStatus(door, DOOR_STATUS_SMASHED);
    }

    tHandlingData* handling = reinterpret_cast<tHandlingData*>(m_pHandlingData);
    if (door == DOOR_BOOT && status == DOOR_STATUS_SWINGING && handling->m_bNoSwingBoot) {
        m_damageManager.SetDoorStatus(DOOR_BOOT, DOOR_STATUS_MISSING);
        status = DOOR_STATUS_MISSING;
    }

    if (status == DOOR_STATUS_SMASHED) {
        if (m_nUnk354 != 4) {
            FUN_003f2340(this, m_aCarNodes[component], 2);
        }
    } else if (status == DOOR_STATUS_MISSING) {
        u8* atomic = NULL;
        RwFrameForAllObjects(m_aCarNodes[component], (void*)D_00394158, (u32)&atomic);
        if (atomic != NULL && (atomic[2] & 4) && m_nUnk354 != 4) {
            FUN_003f2340(this, m_aCarNodes[component], 2);
            RwFrameForAllObjects(m_aCarNodes[component], (void*)FUN_00394b40, 0x800);
            m_damageManager.SetDoorStatus(door, DOOR_STATUS_SWINGING);
        } else {
            if (!noFlyingComponents) {
                if (door == DOOR_BONNET) {
                    SpawnFlyingComponent(component, 3);
                } else if (door == DOOR_BOOT) {
                    SpawnFlyingComponent(component, 4);
                } else {
                    SpawnFlyingComponent(component, 2);
                }
            }
            FUN_003f2340(this, m_aCarNodes[component], 0);
        }
    } else if (status == DOOR_STATUS_SWINGING) {
        RwFrameForAllObjects(m_aCarNodes[component], (void*)FUN_00394b40, 0x800);
    }
}
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00137ff8);
#endif

INCLUDE_ASM("asm/nonmatchings/automobile", func_00138278);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CObject* CAutomobile::SpawnFlyingComponent(s32 component, u32 type) {
    if (CObject::nNoTempObjects >= 40) {
        return NULL;
    }

    void* atomic = NULL;
    RwFrameForAllObjects(m_aCarNodes[component], (void*)GetFirstVisibleAtomicCallback, (u32)&atomic);
    if (atomic == NULL) {
        return NULL;
    }

    CObject* obj = new CObject();
    if (obj == NULL) {
        return NULL;
    }

    obj->m_nPhysicalFlags2 &= ~1ULL;

    s32 modelId;
    if (component == CAR_WINDSCREEN) {
        modelId = 0x139;
    } else {
        switch (type) {
        case 0: modelId = 0x137; break;
        case 1: modelId = 0x13b; break;
        case 2:
            modelId = 0x136;
            obj->CentreOfMass().x = 0.0f;
            obj->CentreOfMass().y = -0.5f;
            obj->CentreOfMass().z = 0.0f;
            obj->m_bFlag36 = 1;
            break;
        case 3:
            modelId = 0x139;
            obj->CentreOfMass().x = 0.0f;
            obj->CentreOfMass().y = 0.4f;
            obj->CentreOfMass().z = 0.0f;
            break;
        case 4:
            modelId = 0x13a;
            obj->CentreOfMass().x = 0.0f;
            obj->CentreOfMass().y = -0.3f;
            obj->CentreOfMass().z = 0.0f;
            break;
        default:
            modelId = 0x138;
            break;
        }
    }
    ((void (*)(CEntity*, s32))((void**)obj->m_vtable)[0x20 / 4])(obj, modelId);

    obj->RefModelInfo(m_nModelIndex);

    u32* srcMtx = (u32*)RwFrameGetLTM(m_aCarNodes[component]);
    u8* rwMtx = RwFrameCreate();
    atomic = (void*)FUN_0039e3f8((u32)atomic, 0);
    u32* dstMtx = (u32*)(rwMtx + 0x10);
    for (s32 i = 0; i < 16; i++) {
        dstMtx[i] = srcMtx[i];
    }
    FUN_0039fb38((u32)atomic, rwMtx);
    WaterLevel_SetRenderCallback((u32)atomic, 0);
    FUN_002e56d8((u32)atomic, 0);
    FUN_003c2b88(obj, atomic);

    obj->m_fMass = 10.0f;
    obj->m_fTurnMass = 25.0f;
    obj->m_fAirResistance = 0.97f;
    obj->m_fElasticity = 0.1f;
    obj->m_fPercentSubmerged = 10.0f * 0.008f / 0.75f;
    obj->ObjectCreatedBy = TEMP_OBJECT;
    obj->m_bFlag11 = 0;
    obj->m_bFlag44 = 1;
    obj->m_bIsPickup = 0;
    obj->m_bIsLightObject = 1;

    for (s32 i = 0; i < 4; i++) {
        obj->m_aColIndices1[i] = m_aColIndices1[i];
        obj->m_aColIndices2[i] = m_aColIndices2[i];
    }

    CObject::nNoTempObjects++;
    if (CObject::nNoTempObjects < 21) {
        if (CObject::nNoTempObjects < 11) {
            obj->m_nEndOfLifeTime = m_snTimeInMilliseconds + 20000;
        } else {
            obj->m_nEndOfLifeTime = FloatToInt((f32)m_snTimeInMilliseconds + 10000.0f);
        }
    } else {
        obj->m_nEndOfLifeTime = FloatToInt((f32)m_snTimeInMilliseconds + 4000.0f);
    }

    CVectorPad speed = m_vecFrictionMoveSpeed;
    if (speed.z > 0.0f) {
        speed.z *= 1.5f;
    } else if (m_matrix.at.z > 0.0f &&
               (type == 3 || type == 4 || component == CAR_WINDSCREEN)) {
        speed.z = speed.z * -1.5f + 0.04f;
    } else {
        speed.z *= 0.25f;
    }
    speed.x *= 0.75f;
    speed.y *= 0.75f;
    ::SetFrictionMoveSpeed(obj, &speed);

    obj->m_vecMoveSpeed.x = m_vecMoveSpeed.x * 2.0f;
    obj->m_vecMoveSpeed.y = m_vecMoveSpeed.y * 2.0f;
    obj->m_vecMoveSpeed.z = m_vecMoveSpeed.z * 2.0f;
    obj->m_vecMoveSpeed.pad = m_vecMoveSpeed.pad;

    CVectorPad dist;
    dist.x = obj->m_matrix.pos.x - m_matrix.pos.x;
    dist.y = obj->m_matrix.pos.y - m_matrix.pos.y;
    dist.z = obj->m_matrix.pos.z - m_matrix.pos.z;
    dist.Normalise();

    if (type == 3 || type == 4 || component == CAR_WINDSCREEN) {
        dist.x += m_matrix.at.x;
        dist.y += m_matrix.at.y;
        dist.z += m_matrix.at.z;
        if (m_matrix.at.z > 0.0f) {
            f32 speed2D = sqrtf_ee(m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                                   m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y);
            obj->m_matrix.pos.x += m_matrix.at.x * speed2D;
            obj->m_matrix.pos.y += m_matrix.at.y * speed2D;
            obj->m_matrix.pos.z += m_matrix.at.z * speed2D;
        }
    }

    CPhysical_ApplyMoveForce(dist.x, dist.y, dist.z, obj);

    if (type == 1) {
        obj->m_fTurnMass = 5.0f;
        obj->m_vecMoveSpeed.x = 0.5f;
        obj->m_fAirResistance = 0.99f;
    }

    if (m_nEntityStatus == STATUS_WRECKED && CEntity_IsVisible(this) != 0) {
        CVectorPad camDir;
        camDir.x = TheCamera.m_matrix.pos.x - m_matrix.pos.x;
        camDir.y = TheCamera.m_matrix.pos.y - m_matrix.pos.y;
        camDir.z = TheCamera.m_matrix.pos.z - m_matrix.pos.z;
        if (dist.x * camDir.x + dist.y * camDir.y + dist.z * camDir.z > -0.5f) {
            camDir.Normalise();
            camDir.z += 0.3f;
            CPhysical_ApplyMoveForce(camDir.x * 5.0f, camDir.y * 5.0f, camDir.z * 5.0f, obj);
        }
    }

    obj->m_pCollidingEntity = this;

    if (m_bFlag21) {
        obj->m_bFlag21 = 1;
    }

    CWorld_Add(obj);
    return obj;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00138280);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile_ReduceHornCounter(CAutomobile* self) __asm__("FUN_00138b50");
void CAutomobile_ReduceHornCounter(CAutomobile* self) {
    if (self->m_nCarHornTimer != 0) {
        self->m_nCarHornTimer--;
    }
}
#else
extern "C" void FUN_00138b50(CAutomobile* self) {
    if (*(s32*)((u8*)self + 0x2B4) != 0) {
        *(s32*)((u8*)self + 0x2B4) = *(s32*)((u8*)self + 0x2B4) - 1;
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
struct cBuoyancy;
extern cBuoyancy mod_Buoyancy __asm__("D_006F3F20");
extern u8 DMAudio[] __asm__("D_00520D60");
extern u32 s_nGenerateRaindrops __asm__("D_00481A08");
extern u32 s_nGenerateWaterCircles __asm__("D_00481A0C");
extern u32 bHoverCheat __asm__("D_0048A16C");

s32 cBuoyancy_ProcessBuoyancy(f32 buoyancy, cBuoyancy* self, CPhysical* entity,
                              CVectorPad* outPoint, CVectorPad* outImpulse)
    __asm__("FUN_00369450");
void CPhysical_ApplyMoveForce(f32 fx, f32 fy, f32 fz, CPhysical* self)
    __asm__("FUN_00347d20");
void CPhysical_ApplyTurnForce(f32 fx, f32 fy, f32 fz, f32 px, f32 py, f32 pz, CPhysical* self)
    __asm__("FUN_00347e78");
f32 PowF(f32 base, f32 exponent) __asm__("FUN_0044aa28");
s32 CWaterLevel_GetWaterLevel(f32 x, f32 y, f32 z, f32* outWaterLevel, s32 checkWaves)
    __asm__("FUN_0026ee50");
void CAutomobile_DrownOccupants(CAutomobile* self) __asm__("FUN_00139ed8");
void CVehicle_RemoveOccupant(CVehicle* veh, s32 exitType, s32 dir, CPed* ped, s32 doCrime)
    __asm__("FUN_003f0a58");
void DMAudio_PlayOneShot(f32 volume, f32 unk, void* audioMgr, s32 audioEntity, u16 soundId)
    __asm__("FUN_002fa458");
u32 GetRandomNumber(void) __asm__("FUN_00408058");
f32 RandFloat01(void) __asm__("FUN_004080b8");
u64 Mul64(u64 a, u64 b) __asm__("FUN_00443bc8");

void CAutomobile::ProcessBuoyancy(void) {
    const u32 HANDLING_IS_BOAT = 0x80000;
    const u32 HANDLING_SIT_IN_BOAT = 0x800000;
    const s32 MODEL_SEASPAR = 0xAA;
    const s32 WEAPONTYPE_DROWNING = 0x2E;

    CVectorPad point;
    CVectorPad impulse;

    if (!cBuoyancy_ProcessBuoyancy(m_fPercentSubmerged, &mod_Buoyancy, this, &point, &impulse)) {
        m_bIsInWater = false;
        m_bVehicleTouchingWater = false;
        bool bWaterTight = false;
        if (m_vehType == 4) {
            bWaterTight = (static_cast<tHandlingData*>(m_pHandlingData)->m_nHandlingFlags & HANDLING_IS_BOAT) != 0;
        }
        if (!bWaterTight) {
            m_bIsDrowning = false;
        }

        RwRGBA splashColor = {155, 155, 185, 196};
        RwRGBA smokeColor = {255, 255, 255, 255};

        for (s32 i = 0; i < 4; i++) {
            if (m_aWheelSuspHeights[i] < 1.0f &&
                m_aWheelColPoints[i].m_nSurfaceTypeB == SURFACE_WATER) {
                CVectorPad pos = m_aWheelColPoints[i].m_vecPosition + GetUp() * 0.3f - GetPosition();
                CVectorPad vSpeed = GetSpeed(pos);
                vSpeed.z = 0.0f;

                f32 speedSq = vSpeed.x * vSpeed.x + vSpeed.y * vSpeed.y;
                if (speedSq > 0.0025000002f) {
                    f32 speed = sqrtf_ee(speedSq);
                    f32 size = (speed < 0.15f) ? (speed * 0.25f) : (speed * 0.75f);
                    if (size > 0.6f) {
                        size = 0.6f;
                    }

                    CVectorPad dir = GetRight() * (0.2f * speed) + vSpeed * 0.2f;
                    CVectorPad particlePos = pos + GetPosition();

                    CVectorPad splashVel = dir * -0.5f;
                    s32 rot = (s32)(RandFloat01() * 10.0f);
                    s32 ang = (s32)(RandFloat01() * 90.0f);
                    CParticle::AddParticle(PARTICLE_PED_SPLASH, particlePos, splashVel, NULL,
                                           size, splashColor, rot, ang, 1, 0);

                    CVectorPad smokeVel = dir * -0.6f;
                    particlePos = pos + GetPosition();
                    CParticle::AddParticle(PARTICLE_RUBBER_SMOKE, particlePos, smokeVel, NULL,
                                           size, smokeColor, 0, 0, 0, 0);

                    if ((CTimer::GetFrameCounter() & 0xF) == 0) {
                        DMAudio_PlayOneShot(speed * 2000.0f, 1.0f, DMAudio,
                                            m_audioEntityId, 0x18);
                    }
                }
            }
        }
        return;
    }

    tHandlingData* handling = static_cast<tHandlingData*>(m_pHandlingData);

    m_bVehicleTouchingWater = true;
    if (handling->m_nHandlingFlags & HANDLING_SIT_IN_BOAT) {
        CPed* driver = static_cast<CPed*>(m_pDriver);
        if (driver != NULL && driver->IsPlayer() != 0) {
            ProcessBoatPropulsion();
        }
    }
    m_bTouchingWater = true;

    f32 gravity = m_bIsHeavy ? 0.0026666669f : 0.008f;
    f32 impulseRatio = impulse.z / (m_fMass * MaxF(CTimer::GetTimeStep(), 0.5f) * gravity);
    f32 waterResistance = PowF(1.0f - impulseRatio * 0.05f, CTimer::GetTimeStep());

    CVectorPad frictionSpeed = m_vecFrictionMoveSpeed * waterResistance;
    SetFrictionMoveSpeed(frictionSpeed);
    m_vecMoveSpeed *= waterResistance;

    bool heliHitWaterHard = false;
    if (IsRealHeli() && m_aWheelSkidUnk[1] > 0.15f) {
        if ((handling->m_nHandlingFlags & HANDLING_IS_BOAT) == 0) {
            f32 strength = MaxF(impulseRatio * 8.0f, 1.0f);
            CVectorPad force = impulse * (-2.0f * (1.0f / strength));
            CPhysical_ApplyMoveForce(force.x, force.y, force.z, this);

            CVectorPad turnForce = impulse * (-1.0f * (1.0f / strength));
            CPhysical_ApplyTurnForce(turnForce.x, turnForce.y, turnForce.z,
                                     point.x, point.y, point.z, this);

            heliHitWaterHard = true;
            if (impulseRatio <= 0.9f) {
                return;
            }
            m_aWheelSkidUnk[1] = 0.0f;
        } else if (m_matrix.at.z < 0.7f) {
            f32 strength = MaxF(impulseRatio * 8.0f, 1.0f);
            heliHitWaterHard = true;
            m_bIsInWater = true;
            m_bIsDrowning = true;
            m_aWheelSkidUnk[1] = 0.0f;

            CVectorPad force = impulse * (-2.0f * (1.0f / strength));
            CPhysical_ApplyMoveForce(force.x, force.y, force.z, this);

            CVectorPad turnForce = impulse * (-1.0f * (1.0f / strength));
            CPhysical_ApplyTurnForce(turnForce.x, turnForce.y, turnForce.z,
                                     point.x, point.y, point.z, this);

            m_fPercentSubmerged = m_fMass * 0.013333335f;
        }
    }

    m_bTouchingWater = true;
    CPhysical_ApplyMoveForce(impulse.x, impulse.y, impulse.z, this);
    CPhysical_ApplyTurnForce(impulse.x, impulse.y, impulse.z, point.x, point.y, point.z, this);
    CVectorPad initialSpeed = m_vecFrictionMoveSpeed;

    bool skipModelCheck = false;
    if (!heliHitWaterHard && (handling->m_nHandlingFlags & HANDLING_IS_BOAT) &&
        !m_bIsDrowning && impulseRatio < 3.0f &&
        (m_matrix.at.z > -0.5f || impulseRatio < 0.6f)) {
        m_bIsInWater = true;
        m_bIsDrowning = false;
        skipModelCheck = true;
    } else if (bHoverCheat != 0 && m_nEntityStatus == STATUS_PLAYER &&
               m_matrix.at.z > 0.1f) {
        m_bIsInWater = false;
        m_bIsDrowning = false;
        skipModelCheck = true;
    }

    bool notifyOccupants = false;
    if (!skipModelCheck) {
        s32 modelIndex = m_nModelIndex;
        CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(modelIndex));
        if ((mi->m_nVehicleFlags & 0x40) || modelIndex == MODEL_SEASPAR) {
            m_bIsInWater = true;
            m_bIsDrowning = false;
            if (m_matrix.at.z < -0.5f) {
                m_bIsDrowning = true;
                CPed* driver = static_cast<CPed*>(m_pDriver);
                if (driver != NULL && driver->m_objective != 0x10) {
                    driver->InflictDamage(NULL, WEAPONTYPE_DROWNING, CTimer::GetTimeStep(), 0, 0, 0);
                }
            }
        } else {
            bool enterDrowning = false;
            if ((handling->m_nHandlingFlags & HANDLING_SIT_IN_BOAT) == 0 &&
                (handling->m_nHandlingFlags & HANDLING_IS_BOAT) == 0) {
                if (heliHitWaterHard || impulseRatio > 1.0f) {
                    enterDrowning = true;
                } else if (impulseRatio > 0.6f &&
                           (m_aWheelSuspHeights[0] == 1.0f ||
                            m_aWheelSuspHeights[1] == 1.0f ||
                            m_aWheelSuspHeights[2] == 1.0f ||
                            m_aWheelSuspHeights[3] == 1.0f)) {
                    enterDrowning = true;
                }
            }

            if (enterDrowning) {
                m_bIsInWater = true;
                m_bIsDrowning = true;
                if (initialSpeed.z < -0.1f) {
                    CVectorPad speed = m_vecFrictionMoveSpeed;
                    speed.z = -0.1f;
                    SetFrictionMoveSpeed(speed);
                }

                if (m_vehType == 9) {
                    if (m_pDriver != NULL) {
                        CVehicle_RemoveOccupant(this, WEAPONTYPE_DROWNING, 0,
                                                static_cast<CPed*>(m_pDriver), 0);
                    }
                    for (s32 i = 0; i < (s32)m_nMaxPassengers; i++) {
                        if (GetPassenger(i) != NULL) {
                            CPed* passenger = GetPassenger(i);
                            passenger->m_bTouchingWater = true;
                            CVehicle_RemoveOccupant(this, WEAPONTYPE_DROWNING, 0,
                                                    GetPassenger(i), 0);
                        }
                    }
                } else {
                    notifyOccupants = true;
                }
            } else {
                m_bIsInWater = false;
                bool bWaterTight = false;
                if (m_vehType == 4) {
                    bWaterTight = (handling->m_nHandlingFlags & HANDLING_IS_BOAT) != 0;
                }
                if (!bWaterTight || !m_bIsDrowning) {
                    m_bIsDrowning = false;
                } else {
                    notifyOccupants = true;
                }
            }
        }
    }
    if (notifyOccupants) {
        CAutomobile_DrownOccupants(this);
    }

    if ((initialSpeed.z < -0.1f && impulseRatio > 0.3f) || heliHitWaterHard) {
        CTimeCycle* tc = gTimeCycle;
        s32 r = (s32)((tc->m_fCurrentAmbientRed_Obj + 0.5f * tc->m_fCurrentDirectionalRed) * 114.75f) & 0xFF;
        s32 g = (s32)((tc->m_fCurrentAmbientGreen_Obj + 0.5f * tc->m_fCurrentDirectionalGreen) * 114.75f) & 0xFF;
        s32 b = (s32)((tc->m_fCurrentAmbientBlue_Obj + 0.5f * tc->m_fCurrentDirectionalBlue) * 114.75f) & 0xFF;
        s32 alpha = (s32)((Mul64(GetRandomNumber(), 0x20) << 1) >> 32) + 0x80;
        RwRGBA color;
        color.red = (u8)r;
        color.green = (u8)g;
        color.blue = (u8)b;
        color.alpha = (u8)alpha;

        CVectorPad pos = m_matrix.pos;
        CVectorPad target(0.0f, 0.0f, 0.15f + 0.3f * RandFloat01());
        CParticleObject::AddObject(POBJECT_CAR_WATER_SPLASH, pos, target, 0.0f, 75, color, true);

        s_nGenerateWaterCircles = CTimer::GetTimeInMilliseconds() + 60;
        s_nGenerateRaindrops = CTimer::GetTimeInMilliseconds() + 300;

        if (heliHitWaterHard) {
            CVectorPad right = CrossProduct(GetForward(), CVectorPad(0.0f, 0.0f, 1.0f));
            CVectorPad posRight = m_matrix.pos + right;
            CVectorPad posLeft = m_matrix.pos - right;
            CParticleObject::AddObject(POBJECT_CAR_WATER_SPLASH, posRight, target, 0.0f, 75, color, true);
            CParticleObject::AddObject(POBJECT_CAR_WATER_SPLASH, posLeft, target, 0.0f, 75, color, true);
        }

        if (m_vecFrictionMoveSpeed.z < -0.2f) {
            CVectorPad speed = m_vecFrictionMoveSpeed;
            speed.z = -0.2f;
            SetFrictionMoveSpeed(speed);
        }
        DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, m_audioEntityId, 0xA5);
    }

    RwRGBA blackColor;
    blackColor.red = 0;
    blackColor.green = 0;
    blackColor.blue = 0;
    blackColor.alpha = 0;
    if (s_nGenerateWaterCircles != 0 && s_nGenerateWaterCircles <= CTimer::GetTimeInMilliseconds()) {
        CVectorPad pos = m_matrix.pos;
        f32 waterLevel = 0.0f;
        if (CWaterLevel_GetWaterLevel(pos.x, pos.y, pos.z, &waterLevel, 0) != 0) {
            pos.z = waterLevel;
        }
        if (pos.z != 0.0f) {
            s_nGenerateWaterCircles = 0;
            pos.z += 1.0f;
            for (s32 i = 0; i < 4; i++) {
                CVectorPad p = pos;
                p.x += Mul64(-2.5f, 2.5f);
                p.y += Mul64(-2.5f, 2.5f);
                CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                CParticle::AddParticle(PARTICLE_RAIN_SPLASH_BIGGROW, p, zeroVel, NULL,
                                       0.0f, blackColor, 0, 0, 0, 0);
            }
        }
    }

    if (s_nGenerateRaindrops != 0 && s_nGenerateRaindrops <= CTimer::GetTimeInMilliseconds()) {
        CVectorPad pos = m_matrix.pos;
        f32 waterLevel = 0.0f;
        if (CWaterLevel_GetWaterLevel(pos.x, pos.y, pos.z, &waterLevel, 0) != 0) {
            pos.z = waterLevel;
        }
        if (pos.z >= 0.0f) {
            s_nGenerateRaindrops = 0;
            pos.z += 0.5f;
            CVectorPad target(0.0f, 0.0f, 0.0f);
            CParticleObject::AddObject(POBJECT_SPLASHES_AROUND, pos, target, 6.5f, 2500, blackColor, true);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00138b68);
#endif


#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile_DrownOccupants(CAutomobile* self) {
    const u64 PED_FLAG_IN_WATER = 0x400000000000000ULL;
    const s32 PED_STATE_DIE_DROWNING = 0x10;
    const s32 WEAPON_TYPE_DROWNING = 0x2E;

    CPed* driver = self->m_pDriver;
    if (driver != NULL) {
        u8* driverBytes = reinterpret_cast<u8*>(driver);
        *reinterpret_cast<u64*>(driverBytes + 0xE8) |= PED_FLAG_IN_WATER;
        if (*reinterpret_cast<s32*>(driverBytes + 0x8A4) != PED_STATE_DIE_DROWNING &&
            (IsPedPlayer(driver) != 0 || !self->m_bWaterTight)) {
            if (*reinterpret_cast<f32*>(driverBytes + 0x4E4) < 30.0f) {
                s32 newVal = SampleManager[8] - 8;
                if (newVal < 0) {
                    newVal = 0;
                }
                SetFadeVolume(reinterpret_cast<u32>(SampleManager), static_cast<u8>(newVal));
            }
            CPed_InflictDamage(ms_fTimeStep, driver, 0, WEAPON_TYPE_DROWNING, 0, 0, 0);
        }
    }

    for (s32 i = 0; i < static_cast<s32>(self->m_nMaxPassengers); i++) {
        void* passenger = CVehicle_GetPassenger(self, i);
        if (passenger != NULL) {
            u8* passBytes = reinterpret_cast<u8*>(passenger);
            if (*reinterpret_cast<s32*>(passBytes + 0x8A4) != PED_STATE_DIE_DROWNING) {
                *reinterpret_cast<u64*>(passBytes + 0xE8) |= PED_FLAG_IN_WATER;
                if (IsPedPlayer(passenger) != 0 || !self->m_bWaterTight) {
                    CPed_InflictDamage(ms_fTimeStep, passenger, 0, WEAPON_TYPE_DROWNING, 0, 0, 0);
                }
            }
        }
    }
}
#else
extern "C" void FUN_00139ed8(CAutomobile* self) {
    if (*(u8**)((u8*)self + 0x384) != NULL) {
        *(u64*)(*(u8**)((u8*)self + 0x384) + 0xE8) |= 0x400000000000000ULL;
        if (*(s32*)(*(u8**)((u8*)self + 0x384) + 0x8A4) != 0x10 &&
            (IsPedPlayer(*(u8**)((u8*)self + 0x384)) != 0 || !(self->m_nFlags268 & 0x20000ULL))) {
            if (*(f32*)(*(u8**)((u8*)self + 0x384) + 0x4E4) < 30.0f) {
                s32 val = SampleManager[8] - 8;
                if (val < 0) {
                    val = 0;
                }
                SetFadeVolume((u32)SampleManager, (u8)val);
            }
            CPed_InflictDamage(ms_fTimeStep, *(u8**)((u8*)self + 0x384), 0, 0x2E, 0, 0, 0);
        }
    }
    for (s32 i = 0; i < (s32)*((u8*)self + 0x235); i++) {
        if (CVehicle_GetPassenger(self, i) != NULL && *(s32*)((u8*)CVehicle_GetPassenger(self, i) + 0x8A4) != 0x10) {
            *(u64*)((u8*)CVehicle_GetPassenger(self, i) + 0xE8) |= 0x400000000000000ULL;
            if (IsPedPlayer(CVehicle_GetPassenger(self, i)) != 0 || !(self->m_nFlags268 & 0x20000ULL)) {
                CPed_InflictDamage(ms_fTimeStep, CVehicle_GetPassenger(self, i), 0, 0x2E, 0, 0, 0);
            }
        }
    }
}
#endif

#ifdef NON_MATCHING
extern "C" {
    void FUN_00177c98(void* ptr);
    void UpdateStamina(void* ped) __asm__("FUN_001f3060");
    s32 FUN_003e6be8(void* self);
    u32 CRopes_RegisterRope(s32 param_1, u32 param_2, u32* param_3, u32 param_4, s64 param_5) __asm__("FUN_00225c20");
    void AddWindSource(f32* param_1, u32 param_2) __asm__("FUN_002d1e70");
    s32 GetHorn(void* pad) __asm__("FUN_00285e08");
    void CVehicle_ProcessCarAlarm(void* self) __asm__("FUN_003e9e38");
    void FUN_0014e3e0(CAutomobile* self);
    void FUN_0014fdf0(CAutomobile* self);
    s32 FUN_003e99d0(void* self);
    s32 IsPedInVehicle(void* ped) __asm__("FUN_00219d50");
    void SetPedObjectiveWithTarget(void* ped, s32 objective, void* veh) __asm__("FUN_003bb670");
    s32 CAutomobile_GetNumPassengers(void* self) __asm__("FUN_003f39f0");
    void FUN_0036c100(void* self);
    void FUN_003eee68(void* self);
    void CEntity_PruneReferences(void* self) __asm__("FUN_0036d5e8");
    void CWeapon_DoDriverDriveBy(void* self) __asm__("FUN_002cebe0");
    void FUN_0042ab40(CAutomobile* self, const CVectorPad* pos);
    void CCarCtrl_ScanForPedDanger(CAutomobile* self) __asm__("FUN_00433eb0");
    s32 FUN_003e9768(void* self);
    void CCarAI_AlertNearbyCarsToSiren(CAutomobile* self) __asm__("FUN_0042b718");
    void FUN_003e86d0(CAutomobile* self);
    s32 FUN_0043c930(f32 x, f32 y);
    void CCarAI_UpdateCarAI(CAutomobile* self) __asm__("FUN_00428c48");
    void CCarCtrl_SteerAICarWithPhysics(CAutomobile* self) __asm__("FUN_004380e0");
    void CCarCtrl_UpdateCarOnRails(CAutomobile* self, u32 bInit) __asm__("FUN_00433918");
    f32 Transmission_CalculateDriveAcceleration(void* handling, f32* gasPedal, u8* pGear, f32* pChangeGearTime, f32* pFwdSpeed, void* a, void* b, u8 driveWheels, s32 gripCheat) __asm__("FUN_001c8960");
    void Transmission_CalculateGearForSimpleCar(f32 speed, void* handling, u8* pGear) __asm__("FUN_001c8e58");
    f32 FUN_003e6b68(f32 denom, s32 type, f32* a, f32* b);
    f32 Asin(f32 value) __asm__("FUN_0044a548");
    void CWeapon_ClearDetonatorAmmo(void* ptr) __asm__("FUN_002c1b18");
    void FUN_0014e370(CAutomobile* self);
    void FUN_00150078(CAutomobile* self);
    void FUN_00150c90(CAutomobile* self);
    void FUN_00140498(CAutomobile* self, s32 component, s32 door);
    void CPhysical_ProcessControl(CPhysical* self) __asm__("FUN_00348988");
    void FUN_0034e1d8(f32 p1, f32 p2, f32 p3, void* self, CVector* normal, CVector* pos, CVector* dir, f32* outImpulse);
    void FUN_0034e348(f32 p1, f32 p2, void* self, CVector* normal, CVector* pos, CVector* dir);
    void FUN_00134a28(CAutomobile* self);
    void FUN_00151928(CAutomobile* self);
    void TriggerMessage(void* key, s32 arg2, s32 time, s32 arg4) __asm__("FUN_0025d090");
    void SetPlayerActionState(s32 value) __asm__("FUN_002749b8");
    f32 fmodf(f32 value, f32 mod) __asm__("FUN_0044a8e8");
    extern u8 D_0049B478[];
    extern u8 D_004E4920[];
    extern f32 D_00481A18;
    extern f32 D_00481A1C;
    extern f32 D_004819FC;
    extern f32 D_00481A20;
    extern u32 bGripCheat __asm__("D_0048A15C");
    extern u32 D_0048A168;
    extern u32 D_0048A17C;
    extern u32 D_0048A180;
    extern f32 D_0048A140;
    extern f32 D_0048A144;
    extern f32 D_0048A148;
    extern f32 D_0048A14C;
    extern s32 CCarCtrl_NumAmbulancesOnDuty __asm__("D_0048A980");
    extern s32 CCarCtrl_NumFiretrucksOnDuty __asm__("D_0048A984");
    extern u8 bIsRecording __asm__("D_004CD138");
    extern u8 bForceProcessControl __asm__("D_004CD140");
    extern u8 D_005147A8[];
    extern u8 D_0051484A;
    extern f32 D_004CD13C;
}
extern "C" s32 FUN_0014ec30(CAutomobile* self);

static inline CVectorPad VecNeg(const CVectorPad& v) {
    return CVectorPad(-v.x, -v.y, -v.z);
}

static inline CVectorPad ScaleVecPad(const CVectorPad& v, f32 s) {
    return CVectorPad(v.x * s, v.y * s, v.z * s);
}

static inline void ApplyMoveForceVec(CPhysical* phys, CVectorPad j) {
    CPhysical_ApplyMoveForce(j.x, j.y, j.z, phys);
}

// Logic-verified against SLUS_215.90
void CAutomobile::ProcessControl(void) {
    tHandlingData* handling = (tHandlingData*)m_pHandlingData;
    CColModel* colModel;
    CPed* driver;
    CVehicle* playerVehicle;
    CVectorPad contactPoints[4];
    CVectorPad contactSpeeds[4];
    CVectorPad springDirections[4];
    f32 springImpulses[4];
    f32 brake = 0.0f;
    f32 acceleration = 0.0f;
    f32 traction = 0.0f;
    f32 fwdSpeed = 0.0f;
    s32 skipPhysics = 0;
    u32 bInit;

    if (m_pDriver != NULL) {
        UpdateStamina(m_pDriver);
    }
    for (s32 i = 0; i < (s32)m_nMaxPassengers; i++) {
        if (CVehicle_GetPassenger(this, i) != NULL) {
            UpdateStamina(CVehicle_GetPassenger(this, i));
        }
    }

    bInit = (u32)FUN_003e6be8(this);
    if (m_nUnk360 != 0) {
        CVectorPad pos = m_matrix * m_vecUnk370;
        CRopes_RegisterRope((s32)this, m_nUnk360, (u32*)&pos, (u32)this, 0);
    }
    if (m_pUnk170 != NULL) {
        FUN_00177c98(m_pUnk170);
    }
    if (m_pUnk174 != NULL) {
        FUN_00177c98(m_pUnk174);
    }

    if (TheCamera.m_WideScreenOn != 0) {
        if (m_bIsAmbulanceOnDuty) {
            m_bIsAmbulanceOnDuty = 0;
            CCarCtrl_NumAmbulancesOnDuty--;
        }
        if (m_bIsFireTruckOnDuty) {
            m_bIsFireTruckOnDuty = 0;
            CCarCtrl_NumFiretrucksOnDuty--;
        }
    }
    if ((s8)m_nUnk2BE >= 0) {
        if (--m_nUnk2BF == 0) {
            m_nUnk2BE = 0xFF;
        }
    }

    m_nUnk7F0 = 0;
    if (m_bUsingSpecialColModel) {
        colModel = (CColModel*)(D_004E4920 + (u32)PlayerInFocus * sizeof(CPlayerInfo));
    } else {
        colModel = ((CVehicleModelInfo*)ms_modelInfoPtrs[m_nModelIndex])->base.GetColModel();
    }
    m_bWarnedPeds = 0;
    m_bStuckInSand = 0;
    m_bRestingOnPhysical = 0;
    m_doingBurnout = 0;

    bool drivingInSand = false;
    bool carHasNitro = false;
    if (D_0048A168 != 0 && m_nEntityStatus == STATUS_PLAYER) {
        if (m_nModelIndex == 0xE2 || m_nModelIndex == 0xB7 ||
            m_nModelIndex == -0x3BF || m_nModelIndex == -0x3A9) {
            carHasNitro = true;
        }
    }

    if (IsRealHeli()) {
        if (m_nEntityStatus == STATUS_PLAYER || m_nEntityStatus == STATUS_PHYSICS) {
            if (m_aWheelSkidUnk[1] > 0.075f) {
                CVectorPad pos = m_matrix.pos;
                AddWindSource(&pos.x, 1);
            }
        } else if (m_nEntityStatus == STATUS_SIMPLE) {
            CVectorPad pos = m_matrix.pos;
            AddWindSource(&pos.x, 1);
        }
    }

    bool strongGrip1 = false;
    bool strongGrip2 = false;
    bool strongGripFromPlayer = false;
    if (FindPlayerVehicle() != NULL && (CVehicle*)FindPlayerVehicle() != this) {
        CPed* playerPed = (CPed*)FindPlayerPed();
        u8 mission = AutoPilot.m_nCarMission;
        if (playerPed->m_nWantedLevel >= 3 &&
            (mission == 2 || mission == 4 || mission == 3 || mission == 5) &&
            sqrtf_ee(FindPlayerSpeed()->MagnitudeSqr()) > 0.3f) {
            strongGrip1 = true;
            strongGripFromPlayer = true;
            f32 playerSpeedMag = sqrtf_ee(FindPlayerSpeed()->MagnitudeSqr());
            if (playerSpeedMag <= 0.4f || m_vecFrictionMoveSpeed.Magnitude() >= 0.3f) {
                CVectorPad playerPos;
                FindPlayerCoors(&playerPos);
                if ((m_matrix.pos - playerPos).Magnitude() > 50.0f) {
                    strongGrip2 = true;
                }
            } else {
                strongGrip2 = true;
            }
        }
    }
    if (!strongGripFromPlayer && m_nModelIndex == -0x3AF) {
        strongGrip1 = (m_nEntityStatus != STATUS_PLAYER_REMOTE);
    }

    if (m_bIsBus) {
        FUN_0014fdf0(this);
    }
    CVehicle_ProcessCarAlarm(this);
    {
        u32 status = m_nEntityStatus;
        if (status != STATUS_ABANDONED && status != STATUS_WRECKED &&
            status != STATUS_PLAYER && status != STATUS_PLAYER_REMOTE && status != STATUS_PLAYER_DISABLED) {
            s16 model = m_nModelIndex;
            if (model == 0xC1 || model == 0xCF || model == 0xEA ||
                model == -0x3BE || model == 0xF6 || model == 0xDA) {
                FUN_0014e3e0(this);
            }
        }
    }

    driver = (CPed*)m_pDriver;
    if (driver == NULL) {
        m_bDriverLastFrame = 0;
    } else {
        if ((m_nAutomobileFlags & 0x170000000000ULL) == 0x50000000000ULL) {
            m_nBombTimer = 1000;
            m_pBlowUpEntity = (CEntity*)m_pBombRigger;
            if (m_pBlowUpEntity != NULL) {
                CEntity_RegisterReference(m_pBlowUpEntity, &m_pBlowUpEntity);
            }
            DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, 0x5D, 1.0f, 1.0f);
        }
        m_bDriverLastFrame = 1;

        if (IsUpsideDown() && FUN_003e99d0(this) && !IsPedPlayer(m_pDriver)) {
            bool leaderBlocks = false;
            if (((CPed*)m_pDriver)->m_leader != NULL) {
                if (IsPedInVehicle(((CPed*)m_pDriver)->m_leader) != 0) {
                    leaderBlocks = true;
                }
            }
            if (!leaderBlocks && ((CPed*)m_pDriver)->CharCreatedBy != 2) {
                SetPedObjectiveWithTarget(m_pDriver, 0x10, this);
            }
        }
    }

    if (CAutomobile_GetNumPassengers(this) > 0 && IsUpsideDown() && FUN_003e99d0(this)) {
        for (s32 i = 0; i < (s32)m_nMaxPassengers; i++) {
            if (CVehicle_GetPassenger(this, i) == NULL) {
                continue;
            }
            CPed* pass = (CPed*)CVehicle_GetPassenger(this, i);
            if (IsPedPlayer(pass)) {
                continue;
            }
            pass = (CPed*)CVehicle_GetPassenger(this, i);
            if (pass->m_leader != NULL) {
                pass = (CPed*)CVehicle_GetPassenger(this, i);
                if (IsPedInVehicle(pass->m_leader) != 0) {
                    continue;
                }
            }
            pass = (CPed*)CVehicle_GetPassenger(this, i);
            if (pass->CharCreatedBy != 2) {
                SetPedObjectiveWithTarget((CPed*)CVehicle_GetPassenger(this, i), 0x10, this);
            }
        }
    }

    FUN_0036c100(this);
    FUN_003eee68(this);
    AutoPilot.m_nFlags &= ~0x30000ULL;

    if (strongGrip1 || bGripCheat != 0) {
        CentreOfMass().z = 0.3f * m_aWheelSuspSpringLen[0] - m_fHeightAboveRoad;
    } else if ((handling->m_nHandlingFlags & 4) != 0 && m_nEntityStatus == STATUS_PHYSICS) {
        CentreOfMass().z = handling->m_vecCentreOfMass.z +
            (colModel->m_boundBox.m_vecMin.z - handling->m_vecCentreOfMass.z) * 0.4f;
    } else {
        CentreOfMass() = handling->m_vecCentreOfMass;
        if ((handling->m_nHandlingFlags & 0x800000) != 0 && m_pBikeHandlingData != NULL) {
            CentreOfMass().y += *(f32*)((u8*)m_pBikeHandlingData + 8);
        }
    }

    if (m_bCanPark && !m_bParking && m_nVehicleCreatedBy != 2 &&
        AutoPilot.m_nCarMission == MISSION_CRUISE &&
        (((u32)(m_nFlags >> 54) + CTimer::m_FrameCounter) & 0xF) == 0) {
        s16 model = m_nModelIndex;
        if (model != 0xE2 && model != 0xB7 && model != -0x3BF && model != -0x3A9) {
            CVectorPad parkPos = m_matrix.pos + GetForward() * 10.0f + GetRight() * 3.0f;
            CColPoint colPoint;
            CEntity* hit = NULL;
            s32 hitRes = CWorld_ProcessLineOfSight(&m_matrix.pos, &parkPos, &colPoint, &hit, 1, 1, 1, 0, 0, 0, 0, 0, 0);
            if (hitRes != 0) {
                if (hit == (CEntity*)this) {
                    FUN_0042ab40(this, &parkPos);
                }
            } else {
                FUN_0042ab40(this, &parkPos);
            }
        }
    }

    bool playerRemote = false;
    switch (m_nEntityStatus) {
    case STATUS_PLAYER_REMOTE: {
        if (CPad::GetPad(0)->CarGunJustDown() && D_0048A17C == 0) {
            ((void (*)(CAutomobile*, CEntity*, s32))((void**)m_vtable)[0xA8 / 4])(this, FindPlayerPed(), 0);
            SetPlayerActionState(1);
        }
        if (m_nModelIndex == -0x3AF && D_0048A180 == 0) {
            CVectorPad playerPos;
            FindPlayerCoors(&playerPos);
            if (FUN_0014ec30(this) != 0 || (m_nPhysicalFlags & (1ULL << 40)) != 0) {
                SetPlayerActionState(1);
                ((void (*)(CAutomobile*, CEntity*, s32))((void**)m_vtable)[0xA8 / 4])(this, FindPlayerPed(), 0);
            }
        }
        playerRemote = (((CPlayerInfo*)gPlayers)[PlayerInFocus].m_pRemoteVehicle == (CVehicle*)this);
        // fall through
    }
    case STATUS_PLAYER: {
        bool jumpedFromElse = false;
        if (playerRemote) {
            ((void (*)(CVehicle*, u8))((void**)m_vtable)[0x7C / 4])(this, 0);
        } else {
            driver = (CPed*)m_pDriver;
            if (driver == NULL) {
                jumpedFromElse = true;
                break;
            }
            s32 state = driver->m_nPedState;
            if (state == 0x3F || state == 0x3C || state == 0x41 || state == 0x43) {
                if (!IsPedPlayer(driver)) {
                    jumpedFromElse = true;
                    break;
                }
                state = ((CPed*)m_pDriver)->m_nPedState;
                bool skipBrake = false;
                if (state != 0x41 && state != 0x3C) {
                    if ((state != 0x3F && ((CPed*)m_pDriver)->m_objective != 0x10) ||
                        ((s32 (*)(CAutomobile*))((void**)m_vtable)[0xD0 / 4])(this) != 0) {
                        skipBrake = true;
                    }
                }
                if (!skipBrake) {
                    CVehicle_SetHandbrake(this, 1);
                    m_fGasPedal = 0.0f;
                    m_fBrakePedal = 1.0f;
                }
                jumpedFromElse = true;
                break;
            }
            if (driver->m_nPedType == 0) {
                ((void (*)(CVehicle*, u8))((void**)m_vtable)[0x7C / 4])(this, 0);
            }
        }
        if (jumpedFromElse) {
            break;
        }

        CEntity_PruneReferences(this);
        if (m_nEntityStatus == STATUS_PLAYER && bIsRecording != 1) {
            CWeapon_DoDriverDriveBy(this);
        }

        s32 twoWheelTime = ((CPlayerInfo*)gPlayers)[PlayerInFocus].m_nTimeOnTwoWheels;
        if (twoWheelTime < 500) {
            CentreOfMass().z = handling->m_vecCentreOfMass.z;
        } else if ((handling->m_nModelFlags & 0x2000000) != 0) {
            CentreOfMass().z = handling->m_vecCentreOfMass.z;
        } else if ((handling->m_nModelFlags & 0x4000000) != 0) {
            CentreOfMass().z = handling->m_vecCentreOfMass.z;
        } else {
            u32 timeVal = (u32)(twoWheelTime - 500);
            if (timeVal > 1000) {
                timeVal = 1000;
            }
            f32 tweak = (f32)timeVal * 0.002f;
            if (GetUp().z > 0.0f) {
                if (GetRight().z <= 0.0f) {
                    tweak = -tweak;
                }
                CentreOfMass().z = handling->m_vecCentreOfMass.z +
                    D_004819FC * tweak * 0.0078125f *
                    (f32)CPad::GetPad(0)->GetSteeringLeftRight() *
                    colModel->m_boundBox.m_vecMax.z;
            }
        }

        if (m_nWheelsOnGround == 0) {
            if (GetVehicleAppearance() != VEHICLE_APPEARANCE_HELI &&
                GetVehicleAppearance() != VEHICLE_APPEARANCE_PLANE) {
                f32 turnForce = D_00481A18;
                if (m_vehType == 9) {
                    if ((m_nPhysicalFlags & (1ULL << 40)) == 0) {
                        if (CPad::GetPad(0)->GetAccelerate() == 0) {
                            f32 rightRot = DotProduct(m_vecMoveSpeed, GetRight());
                            if ((rightRot < D_00481A1C && CPad::GetPad(0)->GetSteeringUpDown() < 0) ||
                                (rightRot > -D_00481A1C && CPad::GetPad(0)->GetSteeringUpDown() > 0)) {
                                f32 mag = (f32)CPad::GetPad(0)->GetSteeringUpDown() * ms_fTimeStep * 0.015625f * turnForce;
                                CVectorPad force = GetUp() * mag;
                                CVectorPad point = CentreOfMass() + GetForward();
                                CPhysical_ApplyTurnForce(force.x, force.y, force.z, point.x, point.y, point.z, this);
                            }
                        }
                    }
                } else if ((m_nPhysicalFlags & (1ULL << 40)) == 0) {
                    f32 ratio = 3000.0f / m_fTurnMass;
                    if (ratio > 1.0f) {
                        ratio = 1.0f;
                    }
                    turnForce = D_00481A18 * m_fTurnMass * ratio;
                    if (CPad::GetPad(0)->GetHandBrake()) {
                        f32 upRot = DotProduct(m_vecMoveSpeed, GetUp());
                        if ((upRot < D_00481A1C && CPad::GetPad(0)->GetSteeringLeftRight() < 0) ||
                            (upRot > -D_00481A1C && CPad::GetPad(0)->GetSteeringLeftRight() > 0)) {
                            f32 mag = (f32)CPad::GetPad(0)->GetSteeringLeftRight() * ms_fTimeStep * 0.0078125f * turnForce;
                            CVectorPad force = GetRight() * mag;
                            CVectorPad point = CentreOfMass() + GetForward();
                            CPhysical_ApplyTurnForce(force.x, force.y, force.z, point.x, point.y, point.z, this);
                        }
                    } else if (CPad::GetPad(0)->GetAccelerate() == 0) {
                        f32 fwdRot = DotProduct(m_vecMoveSpeed, GetForward());
                        if ((fwdRot < D_00481A1C && CPad::GetPad(0)->GetSteeringLeftRight() < 0) ||
                            (fwdRot > -D_00481A1C && CPad::GetPad(0)->GetSteeringLeftRight() > 0)) {
                            f32 mag = (f32)CPad::GetPad(0)->GetSteeringLeftRight() * ms_fTimeStep * 0.0078125f * turnForce;
                            CVectorPad force = GetRight() * mag;
                            CVectorPad point = CentreOfMass() + GetUp();
                            CPhysical_ApplyTurnForce(force.x, force.y, force.z, point.x, point.y, point.z, this);
                        }
                    }
                    if (CPad::GetPad(0)->GetAccelerate() == 0) {
                        f32 rightRot = DotProduct(m_vecMoveSpeed, GetRight());
                        if ((rightRot < D_00481A1C && CPad::GetPad(0)->GetSteeringUpDown() < 0) ||
                            (rightRot > -D_00481A1C && CPad::GetPad(0)->GetSteeringUpDown() > 0)) {
                            f32 mag = (f32)CPad::GetPad(0)->GetSteeringUpDown() * ms_fTimeStep * 0.0078125f * turnForce;
                            CVectorPad force = GetUp() * mag;
                            CVectorPad point = CentreOfMass() + GetForward();
                            CPhysical_ApplyTurnForce(force.x, force.y, force.z, point.x, point.y, point.z, this);
                        }
                    }
                }
            }
        }

        bool onSand = false;
        if (m_aWheelSuspHeights[0] < 1.0f && CSurfaceTable_GetAdhesionGroup(m_aWheelColPoints[0].m_nSurfaceTypeB) == 4) {
            onSand = true;
        } else if (m_aWheelSuspHeights[1] < 1.0f && CSurfaceTable_GetAdhesionGroup(m_aWheelColPoints[1].m_nSurfaceTypeB) == 4) {
            onSand = true;
        } else if (m_aWheelSuspHeights[2] < 1.0f && CSurfaceTable_GetAdhesionGroup(m_aWheelColPoints[2].m_nSurfaceTypeB) == 4) {
            onSand = true;
        } else if (m_aWheelSuspHeights[3] < 1.0f && CSurfaceTable_GetAdhesionGroup(m_aWheelColPoints[3].m_nSurfaceTypeB) == 4) {
            onSand = true;
        }
        if (onSand && m_nModelIndex != -0x3AF && m_nModelIndex != 0xF6) {
            CVectorPad parallel = m_vecFrictionMoveSpeed -
                GetUp() * DotProduct(m_vecFrictionMoveSpeed, GetUp());
            f32 speedSq = parallel.MagnitudeSqr();
            f32 slow;
            if (speedSq > 0.09f) {
                f32 speed = sqrtf_ee(speedSq);
                parallel = parallel * (0.3f / speed);
                slow = 0.01f * MaxF(1.0f - 2.0f * speed, 0.2f);
            } else {
                m_bStuckInSand = 1;
                slow = 0.01f;
            }
            if ((handling->m_nHandlingFlags & 0x200000) != 0) {
                slow *= 0.3f;
            } else if ((handling->m_nHandlingFlags & 0x100000) != 0) {
                slow *= 1.2f;
            }
            if (CWeather::WetRoads > 0.2f) {
                slow *= (1.2f - CWeather::WetRoads);
            }
            f32 scale = -slow * m_fMass * ms_fTimeStep;
            CPhysical_ApplyMoveForce(parallel.x * scale, parallel.y * scale, parallel.z * scale, this);
            drivingInSand = true;
        }
        break;
    }
    case STATUS_SIMPLE: {
        CCarAI_UpdateCarAI(this);
        CPhysical_ProcessControl(this);
        CCarCtrl_UpdateCarOnRails(this, bInit);
        m_nDriveWheelsOnGroundPrev = m_nDriveWheelsOnGround;
        m_nDriveWheelsOnGround = 4;
        m_nWheelsOnGround = 4;
        Transmission_CalculateGearForSimpleCar(AutoPilot.m_fMaxTrafficSpeed * 0.02f, m_pHandlingData, &m_nCurrentGear);
        f32 wheelRot = FUN_003e6b68(0.35f, 0, &m_matrix.up.x, &m_vecFrictionMoveSpeed.x);
        for (s32 i = 0; i < 4; i++) {
            m_aWheelRotation[i] += wheelRot;
        }
        FUN_0014e370(this);
        CAutomobile_ReduceHornCounter(this);
        m_nFlags268 &= ~0x210ULL;
        return;
    }
    case STATUS_PHYSICS: {
        CCarAI_UpdateCarAI(this);
        CCarCtrl_SteerAICarWithPhysics(this);
        FUN_0014e370(this);
        if (m_bIsBeingCarJacked) {
            m_fGasPedal = 0.0f;
            m_fBrakePedal = 1.0f;
            CVehicle_SetHandbrake(this, 1);
        }
        bool onSand = false;
        if (m_aWheelSuspHeights[0] < 1.0f && CSurfaceTable_GetAdhesionGroup(m_aWheelColPoints[0].m_nSurfaceTypeB) == 4) {
            onSand = true;
        } else if (m_aWheelSuspHeights[1] < 1.0f && CSurfaceTable_GetAdhesionGroup(m_aWheelColPoints[1].m_nSurfaceTypeB) == 4) {
            onSand = true;
        } else if (m_aWheelSuspHeights[2] < 1.0f && CSurfaceTable_GetAdhesionGroup(m_aWheelColPoints[2].m_nSurfaceTypeB) == 4) {
            onSand = true;
        } else if (m_aWheelSuspHeights[3] < 1.0f && CSurfaceTable_GetAdhesionGroup(m_aWheelColPoints[3].m_nSurfaceTypeB) == 4) {
            onSand = true;
        }
        if (onSand) {
            s16 model = m_nModelIndex;
            if (model != -0x3AF && model != 0xF5 && model != -0x3C7) {
                m_bStuckInSand = 1;
                if (CWeather::WetRoads > 0.0f) {
                    ApplyMoveForceVec(this, m_vecFrictionMoveSpeed *
                        ((1.0f - CWeather::WetRoads) * m_fMass * -0.01f * ms_fTimeStep));
                } else {
                    ApplyMoveForceVec(this, m_vecFrictionMoveSpeed * (m_fMass * ms_fTimeStep * -0.01f));
                }
            }
        }
        break;
    }
    case STATUS_ABANDONED: {
        if (m_vecFrictionMoveSpeed.MagnitudeSqr() < 0.01f) {
            m_fBrakePedal = 0.2f;
        } else {
            m_fBrakePedal = 0.0f;
        }
        CVehicle_SetHandbrake(this, 0);
        m_fSteerAngle = 0.0f;
        m_fGasPedal = 0.0f;
        bool alarmOn = false;
        if (m_nAlarmState != 0 && m_nAlarmState != (u16)-1) {
            alarmOn = (m_nEntityStatus != STATUS_WRECKED);
        }
        if (!alarmOn) {
            m_nCarHornTimer = 0;
        }
        if (m_bIsBeingCarJacked) {
            m_fGasPedal = 0.0f;
            CVehicle_SetHandbrake(this, 1);
            m_fBrakePedal = 1.0f;
        }
        break;
    }
    case STATUS_WRECKED: {
        m_fBrakePedal = 0.05f;
        CVehicle_SetHandbrake(this, 1);
        m_fSteerAngle = 0.0f;
        m_fGasPedal = 0.0f;
        bool alarmOn = false;
        if (m_nAlarmState != 0 && m_nAlarmState != (u16)-1) {
            alarmOn = (m_nEntityStatus != STATUS_WRECKED);
        }
        if (!alarmOn) {
            m_nCarHornTimer = 0;
        }
        CWeapon_ClearDetonatorAmmo(m_pBombRigger);
        m_pBombRigger = NULL;
        break;
    }
    case STATUS_PLAYER_DISABLED: {
        bool brakeIt = false;
        if (m_vecFrictionMoveSpeed.MagnitudeSqr() < 0.01f) {
            brakeIt = true;
        } else {
            driver = (CPed*)m_pDriver;
            if (driver != NULL && IsPedPlayer(driver)) {
                s32 state = driver->m_nPedState;
                if (state != 0x41 && state != 0x3C) {
                    if (state == 0x3F || driver->m_objective == 0x10) {
                        s32 canJump = ((s32 (*)(CAutomobile*))((void**)m_vtable)[0xD0 / 4])(this);
                        if (canJump == 0) {
                            brakeIt = true;
                        }
                    }
                }
            }
        }
        if (brakeIt) {
            CVehicle_SetHandbrake(this, 1);
            m_fGasPedal = 0.0f;
            m_fBrakePedal = 1.0f;
        } else {
            m_fBrakePedal = 0.0f;
            CVehicle_SetHandbrake(this, 0);
        }
        m_fSteerAngle = 0.0f;
        m_fGasPedal = 0.0f;
        bool alarmOn = false;
        if (m_nAlarmState != 0 && m_nAlarmState != (u16)-1) {
            alarmOn = (m_nEntityStatus != STATUS_WRECKED);
        }
        if (!alarmOn) {
            m_nCarHornTimer = 0;
        }
        break;
    }
    }

    {
        s32 unkLocal = 0;
        typedef s32 (*VtblBCFn)(CAutomobile*, s32*, u32);
        if (((VtblBCFn)((void**)m_vtable)[0xBC / 4])(this, &unkLocal, bInit) != 0) {
            return;
        }
    }

    skipPhysics = 0;
    if ((m_nFlags & (1ULL << 14)) == 0) {
        u32 status = m_nEntityStatus;
        if ((status == STATUS_ABANDONED || status == STATUS_WRECKED) &&
            (handling->m_nHandlingFlags & 0x800000) == 0) {
            bool makeStatic = false;
            if ((m_nFlags268 & 0x10ULL) == 0 &&
                m_vecFrictionMoveSpeed.x == 0.0f &&
                m_vecFrictionMoveSpeed.y == 0.0f &&
                m_vecFrictionMoveSpeed.z == 0.0f &&
                m_aWheelSuspHeightsPrev[3] != 1.0f) {
                makeStatic = true;
            }
            f32 moveSpeedLimit, turnSpeedLimit, distanceLimit;
            if (status == STATUS_WRECKED) {
                moveSpeedLimit = 0.006f;
                turnSpeedLimit = 0.0015f;
                distanceLimit = 0.015f;
            } else {
                moveSpeedLimit = 0.003f;
                turnSpeedLimit = 0.0009f;
                distanceLimit = 0.005f;
            }
            m_vecTurnFriction = (m_vecTurnFriction + m_vecFrictionMoveSpeed) * 0.5f;
            m_vecMoveSpeedAvg = (m_vecMoveSpeedAvg + m_vecMoveSpeed) * 0.5f;

            if (((m_nFlags >> 52) & 1) == 0) {
                if ((m_nFlags268 & 0x20000000ULL) == 0) {
                    f32 moveLim = moveSpeedLimit * ms_fTimeStep;
                    f32 turnLim = turnSpeedLimit * ms_fTimeStep;
                    bool still = (m_vecTurnFriction.MagnitudeSqr() <= moveLim * moveLim) &&
                                 (m_vecMoveSpeedAvg.MagnitudeSqr() <= turnLim * turnLim) &&
                                 (m_fDistanceTravelled < distanceLimit) &&
                                 !(m_fDamageImpulse > 0.0f && m_pDamageEntity != NULL &&
                                   m_pDamageEntity->IsPed());
                    if (still || makeStatic) {
                        m_nStaticFrames++;
                        if (m_nStaticFrames > 10 || makeStatic) {
                            if (FUN_0043c930(m_matrix.pos.x, m_matrix.pos.y) == 0) {
                                if (!makeStatic || m_nStaticFrames > 10) {
                                    m_nStaticFrames = 10;
                                }
                                skipPhysics = 1;
                                FUN_00356288(0.0f, 0.0f, 0.0f, this);
                                m_vecMoveSpeed = CVectorPad(0.0f, 0.0f, 0.0f);
                            }
                        }
                    } else {
                        m_nStaticFrames = 0;
                    }
                } else {
                    m_nStaticFrames = 0;
                }
            } else {
                m_nStaticFrames = 0;
            }

            if (IsRealHeli() && m_aWheelSkidUnk[1] > 0.0f) {
                m_nStaticFrames = 0;
                skipPhysics = 0;
            }
        }
    }

    for (s32 i = 0; i < 4; i++) {
        if (m_aGroundPhysical[i] != NULL) {
            m_bRestingOnPhysical = 1;
            if (bForceProcessControl == 0 && ((m_aGroundPhysical[i]->m_nFlags >> 15) & 1) != 0) {
                m_nFlags = (m_nFlags & ~0x20000ULL) | 0x20000ULL;
                return;
            }
        }
    }
    if (m_bRestingOnPhysical) {
        m_nStaticFrames = 0;
        skipPhysics = 0;
    }

    {
        typedef void (*VehicleDamageFn)(CAutomobile*, f32, u16, void*, void*, void*, s32);
        ((VehicleDamageFn)((void**)m_vtable)[0xD4 / 4])(this, 0.0f, 0, NULL, NULL, NULL, 0x2A);
    }

    {
        s16 model = m_nModelIndex;
        if (model == 0xFB) {
            FUN_00150078(this);
            model = m_nModelIndex;
        }
        if (model == 0xF6) {
            FUN_00150c90(this);
            FUN_00151928(this);
        } else if (model == -0x3E2) {
            FUN_00134a28(this);
        } else if (bGripCheat != 0 || carHasNitro) {
            if (m_nEntityStatus == STATUS_PLAYER &&
                m_vecFrictionMoveSpeed.MagnitudeSqr() > 0.04f &&
                m_aWheelSuspHeights[0] < 1.0f &&
                CPad::GetPad(0)->HornJustDown()) {
                DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, 0x14, 0.0f, 1.0f);
                DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, 0xD, 1.0f, 1.0f);

                CVectorPad upward = GetUp() * 0.5f;
                CVectorPad wheel0 = m_aWheelColPoints[0].m_vecPosition + upward;
                CVectorPad wheel2 = m_aWheelColPoints[2].m_vecPosition + upward;
                CVectorPad velSteam = m_vecFrictionMoveSpeed * 1.3f;
                CVectorPad velSmoke = m_vecFrictionMoveSpeed * 1.2f;
                CParticle_AddParticle(2.5f, 0x21, &wheel0, &velSteam, 0, 0, 0, 0, 0);
                CParticle_AddParticle(2.0f, 0x37, &wheel0, &velSmoke, 0, 0, 0, 0, 0);
                CParticle_AddParticle(2.5f, 0x21, &wheel2, &velSteam, 0, 0, 0, 0, 0);
                CParticle_AddParticle(2.0f, 0x37, &wheel2, &velSmoke, 0, 0, 0, 0, 0);
                CVectorPad wheel0Back = wheel0 - GetForward();
                CVectorPad wheel2Back = wheel2 - GetForward();
                CParticle_AddParticle(2.5f, 0x21, &wheel0Back, &velSteam, 0, 0, 0, 0, 0);
                CParticle_AddParticle(2.0f, 0x37, &wheel0Back, &velSmoke, 0, 0, 0, 0, 0);
                CParticle_AddParticle(2.5f, 0x21, &wheel2Back, &velSteam, 0, 0, 0, 0, 0);
                CParticle_AddParticle(2.0f, 0x37, &wheel2Back, &velSmoke, 0, 0, 0, 0, 0);
                CVectorPad forceMove(0.0f, 0.0f, m_fMass * 0.25f);
                CPhysical_ApplyMoveForce(forceMove.x, forceMove.y, forceMove.z, this);
                CVectorPad forceTurn = GetUp() * (m_fTurnMass * 0.01f);
                CVectorPad point = GetForward();
                CPhysical_ApplyTurnForce(forceTurn.x, forceTurn.y, forceTurn.z, point.x, point.y, point.z, this);
            }
        }
    }

    if ((m_nEntityStatus == STATUS_PHYSICS || m_nEntityStatus == STATUS_SIMPLE) &&
        (AutoPilot.m_nCarMission == MISSION_HELI_FLYTOCOORS ||
         AutoPilot.m_nCarMission == MISSION_PLANE_FLYTOCOORS)) {
        skipPhysics = 1;
    }
    if (((m_nFlags >> 52) & 1) == 0) {
        u64 f2 = m_nPhysicalFlags2;
        m_nPhysicalFlags2 &= ~2ULL;
        if ((f2 & 1ULL) != 0) {
            skipPhysics = 0;
        }
    } else {
        if ((m_nZoneLevel & 4) != 0) {
            skipPhysics = 1;
        }
        m_nPhysicalFlags2 |= 2ULL;
    }

    if (!skipPhysics) {
        if ((m_nFlags268 & 0x10ULL) == 0) {
            CMatrix savedMatrix = m_matrix;
            m_nFlags &= ~0x000000020002D000ULL;
            m_nPhysicalFlags &= ~0x0000500000000000ULL;
            m_fDistanceTravelled = 0.0f;
            ((void (*)(CAutomobile*))((void**)m_vtable)[0x64 / 4])(this);
            ((void (*)(CAutomobile*))((void**)m_vtable)[0x68 / 4])(this);
            for (u16 tries = 0; CheckCollision() != 0 && tries < 5; tries++) {
                m_matrix = savedMatrix;
                if (m_pMatrix != NULL) {
                    *m_pMatrix = m_matrix;
                }
                ((void (*)(CAutomobile*))((void**)m_vtable)[0x64 / 4])(this);
                ((void (*)(CAutomobile*))((void**)m_vtable)[0x68 / 4])(this);
            }
            m_nFlags = (m_nFlags & ~0xC000ULL) | 0x8000ULL;
            CVectorPad newAt = CrossProduct(GetRight(), GetForward());
            newAt.Normalise();
            m_matrix.at = newAt;
            CVectorPad newRight = CrossProduct(GetForward(), m_matrix.at);
            newRight.Normalise();
            m_matrix.right = newRight;
            m_matrix.up = CrossProduct(m_matrix.at, m_matrix.right);
        }

        CPhysical_ProcessControl(this);
        ProcessBuoyancy();
        if (m_nModelIndex == -0x3D8) {
            ((void (*)(CAutomobile*))((void**)m_vtable)[0xDC / 4])(this);
        }

        for (s32 i = 0; i < 4; i++) {
            f32 wheelRadius = 1.0f - m_aWheelSuspSpringLen[i] / m_aWheelSuspLineLen[i];
            m_aWheelSuspHeights[i] = (m_aWheelSuspHeights[i] - wheelRadius) / (1.0f - wheelRadius);
        }
        ZeroMemory(springImpulses, 0, 0x10);
        fwdSpeed = Abs(DotProduct(m_vecFrictionMoveSpeed, GetForward()));

        for (s32 i = 0; i < 4; i++) {
            s32 wheelStatus = CDamageManager_GetWheelStatus(&m_damageManager, i);
            if (wheelStatus == 2) {
                m_aWheelSuspHeights[i] = 1.0f;
            } else if (wheelStatus == 1) {
                u32 rnd = FUN_00408058();
                s64 val = Mul64(rnd, ((s32)(fwdSpeed * 40.0f) & 0xFFFF) + 0x62);
                if (((val << 1) >> 32) < 100) {
                    f32 newRatio = m_aWheelSuspHeights[i] +
                        ((m_aWheelSuspLineLen[i] - m_aWheelSuspSpringLen[i]) * 0.3f) /
                        m_aWheelSuspSpringLen[i];
                    m_aWheelSuspHeights[i] = newRatio;
                    if (newRatio > 1.0f) {
                        m_aWheelSuspHeights[i] = 1.0f;
                    }
                }
            } else if (CSurfaceTable_GetAdhesionGroup(m_aWheelColPoints[i].m_nSurfaceTypeB) == 4 &&
                       m_nModelIndex != 0xF6) {
                f32 f = 0.3f;
                if ((handling->m_nHandlingFlags & 0x200000) == 0) {
                    if ((handling->m_nHandlingFlags & 0x100000) != 0) {
                        f = 0.2f;
                    }
                } else {
                    f = 0.0f;
                }
                f32 tmp = (1.0f - fwdSpeed * 2.3333333f) - CWeather::WetRoads * 0.7f;
                if (tmp < 0.4f) {
                    tmp = 0.4f;
                }
                f32 newRatio = m_aWheelSuspHeights[i] +
                    (f * tmp * (m_aWheelSuspLineLen[i] - m_aWheelSuspSpringLen[i])) /
                    m_aWheelSuspSpringLen[i];
                m_aWheelSuspHeights[i] = newRatio;
                if (newRatio > 1.0f) {
                    m_aWheelSuspHeights[i] = 1.0f;
                }
            }

            springDirections[i] = VecNeg(GetUp());
            if (m_aWheelSuspHeights[i] < 1.0f) {
                contactPoints[i] = m_aWheelColPoints[i].m_vecPosition - GetPosition();
            } else {
                contactPoints[i] = CVectorPad(0.0f, 0.0f, 0.0f);
            }
        }

        for (s32 i = 0; i < 4; i++) {
            if (m_aWheelSuspHeights[i] < 1.0f) {
                f32 bias = handling->m_fSuspensionBias;
                if (i == 1 || i == 3) {
                    bias = 1.0f - bias;
                }
                FUN_0034e1d8(handling->m_fSuspensionForceLevel, m_aWheelSuspHeights[i], bias,
                             this, (CVector*)&springDirections[i], (CVector*)&contactPoints[i],
                             (CVector*)&m_aWheelColPoints[i].m_vecNormal, &springImpulses[i]);
                m_aWheelSkidmarkUnk[i] = 0;
                u8 surf = m_aWheelColPoints[i].m_nSurfaceTypeB;
                if (surf == 4 || surf == 2) {
                    m_aWheelSkidmarkType[i] = 1;
                } else if (surf == 0x12 || surf == 0x21) {
                    m_aWheelSkidmarkType[i] = 2;
                    m_aWheelSkidmarkUnk[i] = 1;
                } else {
                    m_aWheelSkidmarkType[i] = 0;
                }
            }
        }

        for (s32 i = 0; i < 4; i++) {
            contactSpeeds[i] = GetSpeed(contactPoints[i]);
            if (m_aGroundPhysical[i] != NULL) {
                CPhysical* gp = (CPhysical*)m_aGroundPhysical[i];
                CVectorPad gpSpeed = gp->GetSpeed(m_aGroundOffset[i]);
                contactSpeeds[i].x -= gpSpeed.x;
                contactSpeeds[i].y -= gpSpeed.y;
                contactSpeeds[i].z -= gpSpeed.z;
                m_aGroundPhysical[i] = NULL;
            }
            if (m_aWheelSuspHeights[i] < 1.0f && m_aWheelColPoints[i].m_vecNormal.z > 0.35f) {
                springDirections[i] = VecNeg(m_aWheelColPoints[i].m_vecNormal);
            }
        }

        for (s32 i = 0; i < 4; i++) {
            if (m_aWheelSuspHeights[i] < 0.99999f) {
                FUN_0034e348(handling->m_fSuspensionDampingLevel, springImpulses[i], this,
                             (CVector*)&springDirections[i], (CVector*)&contactPoints[i],
                             (CVector*)&contactSpeeds[i]);
            }
        }

        for (s32 i = 0; i < 4; i++) {
            contactSpeeds[i] = GetSpeed(contactPoints[i]);
            if (m_aGroundPhysical[i] != NULL) {
                CPhysical* gp = (CPhysical*)m_aGroundPhysical[i];
                CVectorPad gpSpeed = gp->GetSpeed(m_aGroundOffset[i]);
                contactSpeeds[i].x -= gpSpeed.x;
                contactSpeeds[i].y -= gpSpeed.y;
                contactSpeeds[i].z -= gpSpeed.z;
                m_aGroundPhysical[i] = NULL;
            }
        }

        m_nWheelsOnGround = 0;
        m_nDriveWheelsOnGroundPrev = m_nDriveWheelsOnGround;
        m_nDriveWheelsOnGround = 0;
        for (s32 i = 0; i < 4; i++) {
            if (m_aWheelSuspHeights[i] < 1.0f) {
                m_aWheelTimer[i] = 4.0f;
            } else {
                f32 t = m_aWheelTimer[i] - ms_fTimeStep;
                m_aWheelTimer[i] = t > 0.0f ? t : 0.0f;
            }
            if (m_aWheelTimer[i] > 0.0f) {
                m_nWheelsOnGround++;
                char driveType = handling->m_nEngineType;
                if (driveType == 'F') {
                    if (i == 0 || i == 2) {
                        m_nDriveWheelsOnGround++;
                    }
                } else if (driveType == '4') {
                    m_nDriveWheelsOnGround++;
                } else if (driveType == 'R') {
                    if (i == 1 || i == 3) {
                        m_nDriveWheelsOnGround++;
                    }
                }
            }
        }

        fwdSpeed = DotProduct(m_vecFrictionMoveSpeed, GetForward());
        {
            s32 gripCheat = (strongGrip1 || bGripCheat != 0) ? 1 : 0;
            acceleration = Transmission_CalculateDriveAcceleration(m_pHandlingData, &m_fGasPedal, &m_nCurrentGear,
                                        &m_fChangeGearTime, &fwdSpeed, &m_fUnk6A4, &m_fUnk6A8,
                                        m_nDriveWheelsOnGround, gripCheat);
        }
        acceleration /= m_fForceMultiplier;
        if ((handling->m_nModelFlags & 0x2000000) == 0 &&
            (handling->m_nModelFlags & 0x4000000) == 0) {
            f32 absAccel = Abs(acceleration);
            if (absAccel > 0.0f) {
                m_fEngineEnergy += absAccel;
            } else {
                m_fEngineEnergy = 0.0f;
            }
        } else {
            acceleration = 0.0f;
            m_fEngineEnergy = 0.0f;
        }

        brake = m_fBrakePedal * handling->m_fBrakeDeceleration * ms_fTimeStep;
        CVehicleModelInfo* mi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
        if (mi != NULL && (mi->m_nVehicleFlags & 0x40) != 0 &&
            (m_bUnk45 || m_nEntityStatus == STATUS_ABANDONED)) {
            brake = 2000.0f;
        }

        if (m_nEntityStatus == STATUS_PHYSICS) {
            traction = m_fTraction * handling->m_fTractionMultiplier * 0.004f * 0.25f;
        } else {
            traction = handling->m_fTractionMultiplier * 0.001f;
        }
        traction /= m_fForceMultiplier;
        if (bGripCheat != 0 || (mi != NULL && (mi->m_nVehicleFlags & 0x40) != 0)) {
            traction *= 4.0f;
        }

        playerVehicle = FindPlayerVehicle();
        if (playerVehicle == NULL || playerVehicle != this) {
            if (strongGrip1 || bGripCheat != 0) {
                traction *= 1.2f;
                acceleration *= 1.4f;
                if (strongGrip2 || bGripCheat != 0) {
                    acceleration *= 1.4f;
                    traction *= 1.3f;
                }
            }
        } else {
            if (CPad::GetPad(0)->CarGunJustDown()) {
                u64 flags = m_nAutomobileFlags;
                if ((flags & 0x70000000000ULL) == 0x10000000000ULL) {
                    m_nBombTimer = 7000;
                    m_nAutomobileFlags = (flags & ~0x70000000000ULL) | 0x40000000000ULL;
                    m_pBlowUpEntity = (CEntity*)FindPlayerPed();
                    TriggerMessage(D_0049B478, -1, 3000, -1);
                    DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, 0x5A, 1.0f, 1.0f);
                } else if ((flags & 0x70000000000ULL) == 0x20000000000ULL) {
                    m_nAutomobileFlags = (flags & ~0x70000000000ULL) | 0x50000000000ULL;
                    TriggerMessage(D_0049B478, -1, 3000, -1);
                    DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, 0x5C, 1.0f, 1.0f);
                }
            }
        }

        if (D_00481A20 > 0.0f) {
            if (fwdSpeed > 0.01f) {
                if (m_aWheelTimer[0] > 0.0f || m_aWheelTimer[1] > 0.0f) {
                    if (m_nEntityStatus == STATUS_PLAYER) {
                        CColPoint colPoint;
                        colPoint.m_nSurfaceTypeA = SURFACE_WHEELBASE;
                        colPoint.m_nSurfaceTypeB = SURFACE_TARMAC;
                        f32 rightSpeed = DotProduct(m_vecFrictionMoveSpeed, GetRight());
                        f32 adhesion = CSurfaceTable_GetAdhesiveLimit(&colPoint);
                        f32 magic = D_00481A20 * traction * adhesion * 4.0f /
                                    (fwdSpeed * fwdSpeed);
                        if (magic > 1.0f) {
                            magic = 1.0f;
                        }
                        if (magic < -1.0f) {
                            magic = -1.0f;
                        }
                        magic = Asin(magic);
                        magic /= handling->m_fSteeringLock * 0.017453294f;
                        if ((m_fSteerAngle < 0.0f && rightSpeed > 0.05f) ||
                            (m_fSteerAngle > 0.0f && rightSpeed < -0.05f) ||
                            m_bUnk45) {
                            magic = 1.0f;
                        }
                        if (magic > 1.0f) {
                            magic = 1.0f;
                        }
                        m_fSteerAngle *= magic;
                    }
                }
            }
        }

        bool rearFirst = (handling->m_nHandlingFlags & 0x20000000) != 0;
        if (!rearFirst) {
            ProcessCarWheelPair(0, 2, m_fSteerAngle, contactSpeeds, contactPoints,
                                traction, acceleration, brake, true);
        }
        ProcessCarWheelPair(1, 3, (handling->m_nHandlingFlags & 0x20) ? -m_fSteerAngle : -999.0f,
                            contactSpeeds, contactPoints, traction, acceleration, brake, false);
        if (rearFirst) {
            ProcessCarWheelPair(0, 2, m_fSteerAngle, contactSpeeds, contactPoints,
                                traction, acceleration, brake, true);
        }

        for (s32 i = 0; i < 4; i++) {
            CColLine* lines = (CColLine*)colModel->m_pLines;
            f32 wheelPos = lines[i].m_vecStart.z;
            if (m_aWheelSuspHeights[i] > 0.0f) {
                wheelPos -= m_aWheelSuspHeights[i] * m_aWheelSuspSpringLen[i];
            }
            if (m_nModelIndex == -0x3E2 && m_bUsingSpecialColModel) {
                m_aWheelPosition[i] = wheelPos;
            } else {
                m_aWheelPosition[i] += (wheelPos - m_aWheelPosition[i]) * 0.75f;
            }
        }

        if (m_nEntityStatus == STATUS_PLAYER) {
            if (FUN_003e9768(this) != 0) {
                u8* padBytes = (u8*)&CPad::Pads[0];
                u8 idx = padBytes[0xA2];
                u8 cur = padBytes[0x9A + idx];
                if (cur != 0) {
                    u8 prev = padBytes[0x9A + ((idx + 7) & 7)];
                    if (prev == 0) {
                        m_nCarHornTimer = 0;
                    } else {
                        u8 next = padBytes[0x9A + ((idx + 1) & 7)];
                        if (next != 0) {
                            m_nCarHornTimer = 1;
                        } else {
                            m_nCarHornTimer = 0;
                        }
                    }
                } else {
                    u8 prev = padBytes[0x9A + ((idx + 7) & 7)];
                    if (prev == 0) {
                        m_nCarHornTimer = 0;
                    } else {
                        u8 next = padBytes[0x9A + ((idx + 1) & 7)];
                        if (next == 0) {
                            m_nCarHornTimer = 0;
                            m_bSirenOrAlarm = !m_bSirenOrAlarm;
                        } else {
                            m_nCarHornTimer = 0;
                        }
                    }
                }
            } else if (m_nModelIndex != -0x3E2 && bGripCheat == 0 && !carHasNitro) {
                bool alarmOn = false;
                if (m_nAlarmState != 0 && m_nAlarmState != (u16)-1) {
                    alarmOn = (m_nEntityStatus != STATUS_WRECKED);
                }
                if (!alarmOn) {
                    if (GetHorn(&CPad::Pads[0]) != 0) {
                        m_nCarHornTimer = 1;
                    } else {
                        m_nCarHornTimer = 0;
                    }
                }
            }
        } else {
            bool alarmOn = false;
            if (m_nAlarmState != 0 && m_nAlarmState != (u16)-1) {
                alarmOn = (m_nEntityStatus != STATUS_WRECKED);
            }
            if (!alarmOn) {
                CAutomobile_ReduceHornCounter(this);
            }
        }
    }

    u8 engineStatus = m_damageManager.GetEngineStatus();
    CVehicleModelInfo* miDamage = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    CVectorPad damagePos;
    if (m_vehType == 4 && FUN_00377520(&TheCamera) == 0) {
        damagePos = CVectorPad(0.0f, -0.5f, 1.0f);
    } else if (m_nModelIndex == 0xDE && FUN_00377520(&TheCamera) == 0) {
        damagePos = CVectorPad(0.0f, 2.7f, 1.0f);
    } else {
        damagePos = miDamage->m_positions[0];
    }

    s32 doorStatus = CDamageManager_GetDoorStatus(&m_damageManager, DOOR_BONNET);
    if (doorStatus < 2) {
        damagePos.x += D_004DE2C0[0];
        damagePos.y += D_004DE2C0[1];
        damagePos.z += D_004DE2C0[2];
    } else if (doorStatus < 4) {
        damagePos.x += D_004DE2B0[0];
        damagePos.y += D_004DE2B0[1];
        damagePos.z += D_004DE2B0[2];
    }

    if (this == FindPlayerVehicle()) {
        if (FUN_00377520(&TheCamera) != 0 && m_fHealth < 250.0f &&
            m_nEntityStatus != STATUS_WRECKED) {
            if (m_nModelIndex == 0xC2) {
                damagePos.x += 0.0f;
                damagePos.y += 3.0f;
                damagePos.z += -0.2f;
            } else if (m_nModelIndex == 0xC6) {
                damagePos.x += 0.0f;
                damagePos.y += 2.0f;
                damagePos.z += 0.0f;
            } else {
                damagePos.x += 0.0f;
                damagePos.y += 1.2f;
                damagePos.z += -0.8f;
            }
        }
    } else {
        if (m_nModelIndex == 0xC6) {
            damagePos.x += 0.0f;
            damagePos.y += -1.0f;
            damagePos.z += 0.0f;
        } else if (m_nModelIndex == 0xFB) {
            damagePos.x += -0.4f;
            damagePos.y += 0.3f;
            damagePos.z += -1.0f;
        }
    }

    damagePos = m_matrix * damagePos;
    damagePos.z += 0.15f;

    if (m_fHealth >= 250.0f || m_nEntityStatus == STATUS_WRECKED) {
        m_fFireBlowUpTimer = 0.0f;
    } else {
        CVectorPad flameVel;
        flameVel.x = 0.0f;
        flameVel.y = 0.0f;
        flameVel.z = FUN_004080b8() * 0.07875f + 0.01125f;
        CParticle_AddParticle(0.63f, 0x1B, &damagePos, &flameVel, 0, 0, 0, 0, 0);
        CVectorPad smokePos = damagePos;
        smokePos.x += FUN_004080b8() * 1.125f - 0.5625f;
        smokePos.y += FUN_004080b8() * 1.125f - 0.5625f;
        smokePos.z += FUN_004080b8() * 1.6875f + 0.5625f;
        CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
        CParticle_AddParticle(0.0f, 0x39, &smokePos, &zeroVel, 0, 0, 0, 0, 0);
        CParticle_AddParticle(0.5f, 0x38, &damagePos, &zeroVel, 0, 0, 0, 0, 0);
        m_fFireBlowUpTimer += (f32)FloatToInt(ms_fTimeStep * 20.0f);
        if (m_fFireBlowUpTimer > 5000.0f) {
            ((void (*)(CAutomobile*, CEntity*, s32))((void**)m_vtable)[0xA8 / 4])(this, m_pSetOnFireEntity, 0);
        }
    }

    if (engineStatus > ENGINE_STATUS_ON_FIRE && m_fHealth > 250.0f) {
        m_fHealth -= 2.0f;
    }
    FUN_003e86d0(this);
    if (m_bSirenOrAlarm && (CTimer::m_FrameCounter & 7) == 5 &&
        FUN_003e9768(this) != 0 && m_nModelIndex != 0xF4) {
        CCarAI_AlertNearbyCarsToSiren(this);
    }

    {
        s32 surfShake = 0;
        f32 suspShake = 0.0f;
        f32 surfShakeF = 0.0f;
        f32 wheelSpin = 0.0f;
        f32 speedSq = m_vecFrictionMoveSpeed.MagnitudeSqr();
        s32 driveTypeLoop = 0;
        for (s32 i = 0; i < 4; i++) {
            f32 suspChange = m_aWheelSuspHeightsPrev[i] - m_aWheelSuspHeights[i];
            if (suspChange > 0.2f && !drivingInSand && speedSq > 0.09f) {
                if (CDamageManager_GetWheelStatus(&m_damageManager, i) == 1) {
                    DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, 0xE, suspChange, 1.0f);
                } else {
                    DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, 0xD, suspChange, 1.0f);
                }
                if (suspShake < suspChange) {
                    suspShake = suspChange;
                }
            }
            u8 surf = m_aWheelColPoints[i].m_nSurfaceTypeB;
            if (surf == 3 || surf == 0x13 || surf == 0x19) {
                if (surfShakeF < 0.2f) {
                    surfShakeF = 0.3f;
                }
            } else if (surf == 4) {
                if (surfShakeF < 0.1f) {
                    surfShakeF = 0.2f;
                }
            } else if (surf == 2) {
                if (surfShakeF < 0.05f) {
                    surfShakeF = 0.1f;
                }
            }

            f32 ratioCopy = m_aWheelSuspHeights[i];
            if (m_aWheelTimer[i] > 0.0f) {
                if (m_aUnk804[i] == 1) {
                    wheelSpin += D_0048A140;
                }
            } else {
                if (m_fGasPedal <= 0.5f && m_fGasPedal >= -0.5f) {
                    if (m_aUnk804[i] == 1) {
                        wheelSpin += D_0048A140;
                    }
                } else {
                    bool driveWheel = false;
                    char dt = handling->m_nEngineType;
                    if ((i == 0 || i == 2) && dt != 'R') {
                        driveWheel = true;
                    }
                    if ((i == 1 || i == 3) && dt != 'F') {
                        driveWheel = true;
                    }
                    if (driveWheel) {
                        if (m_aUnk804[i] == 1) {
                            wheelSpin += D_0048A140;
                        }
                    } else {
                        wheelSpin += D_0048A144;
                    }
                }
            }
            m_aWheelSuspHeightsPrev[i] = ratioCopy;
            m_aWheelSuspHeights[i] = 1.0f;
        }
        if (handling->m_nEngineType == '4') {
            wheelSpin *= 0.25f;
        } else {
            wheelSpin *= 0.5f;
        }
        f32 spinRate = (wheelSpin < m_fWheelSpin) ? D_0048A14C : D_0048A148;
        f32 spinChange = PowF(spinRate, ms_fTimeStep);
        m_fWheelSpin = spinChange * m_fWheelSpin + (1.0f - spinChange) * wheelSpin;

        if (!drivingInSand && (suspShake > 0.0f || surfShakeF > 0.0f) &&
            m_nEntityStatus == STATUS_PLAYER) {
            f32 moveSq = m_vecFrictionMoveSpeed.MagnitudeSqr();
            if (moveSq > 0.010000001f) {
                f32 moveSpeed = sqrtf_ee(moveSq);
                if (suspShake > 0.0f) {
                    f32 dur = ms_fTimeStep * 20000.0f;
                    f32 freqF = (suspShake * moveSpeed * 200.0f * 2000.0f) / m_fMass + 100.0f;
                    if (freqF > 250.0f) {
                        freqF = 250.0f;
                    }
                    u8 freq = (u8)(s32)freqF;
                    CPad_StartShake(CPad::GetPad(0), (s16)(((s32)(dur / (f32)freq) & 0xFFFF) / 3), freq);
                } else {
                    f32 dur = ms_fTimeStep * 5000.0f;
                    f32 freqF = (surfShakeF * moveSpeed * 200.0f * 2000.0f) / m_fMass + 40.0f;
                    if (freqF > 150.0f) {
                        freqF = 150.0f;
                    }
                    u8 freq = (u8)(s32)freqF;
                    CPad_StartShake(CPad::GetPad(0), (s16)(s32)(dur / (f32)freq), freq);
                }
            }
        }
        (void)surfShake;
    }

    m_nFlags268 &= ~0x210ULL;
    if (!m_bWarnedPeds && GetVehicleAppearance() != VEHICLE_APPEARANCE_HELI &&
        GetVehicleAppearance() != VEHICLE_APPEARANCE_PLANE) {
        CCarCtrl_ScanForPedDanger(this);
    }

    {
        CVectorPad speed = m_vecFrictionMoveSpeed;
        if (m_matrix.pos.x > 1550.0f) {
            if (speed.x > 0.0f) {
                speed.x = -speed.x;
            }
            f32 heading = GetForward().Heading();
            if (heading < 0.0f) {
                SetHeading(-heading);
            }
        } else if (m_matrix.pos.x < -2100.0f) {
            if (speed.x < 0.0f) {
                speed.x = -speed.x;
            }
            f32 heading = GetForward().Heading();
            if (heading > 0.0f) {
                SetHeading(-heading);
            }
        }
        if (m_matrix.pos.y > 1900.0f) {
            if (speed.y > 0.0f) {
                speed.y = -speed.y;
            }
            f32 heading = GetForward().Heading();
            if (heading > 0.0f && heading < 1.5707964f) {
                SetHeading(3.1415927f - heading);
            } else if (heading < 0.0f && heading < -1.5707964f) {
                SetHeading(-3.1415927f - heading);
            }
        } else if (m_matrix.pos.y < -1900.0f) {
            if (speed.y < 0.0f) {
                speed.y = -speed.y;
            }
            f32 heading = GetForward().Heading();
            if (heading > 1.5707964f) {
                SetHeading(3.1415927f - heading);
            } else if (heading < -1.5707964f) {
                SetHeading(-3.1415927f - heading);
            }
        }
        ::SetFrictionMoveSpeed(this, &speed);
    }

    if (m_bInfiniteMass) {
        FUN_00356288(0.0f, 0.0f, 0.0f, this);
        m_vecMoveSpeed = CVectorPad(0.0f, 0.0f, 0.0f);
        m_vecTurnSpeed = CVectorPad(0.0f, 0.0f, 0.0f);
        m_vecMoveFriction = CVectorPad(0.0f, 0.0f, 0.0f);
    } else if (!skipPhysics &&
               ((m_fGasPedal == 0.0f && brake == 0.0f) ||
                m_nEntityStatus == STATUS_WRECKED)) {
        if (Abs(m_vecFrictionMoveSpeed.x) < 0.005f &&
            Abs(m_vecFrictionMoveSpeed.y) < 0.005f &&
            Abs(m_vecFrictionMoveSpeed.z) < 0.005f &&
            !(m_fDamageImpulse > 0.0f && m_pDamageEntity == (CEntity*)FindPlayerPed()) &&
            (m_aWheelSuspHeightsPrev[0] < 1.0f || m_aWheelSuspHeightsPrev[1] < 1.0f ||
             m_aWheelSuspHeightsPrev[2] < 1.0f || m_aWheelSuspHeightsPrev[3] < 1.0f)) {
            FUN_00356288(0.0f, 0.0f, 0.0f, this);
            m_vecMoveSpeed.z = 0.0f;
        }
    }

    if (IsRealHeli() && m_bHeliDestroyed) {
        if ((m_nFlags & (1ULL << 21)) == 0) {
            CPhysical_ApplyMoveForce(0.0f, 0.0f, ms_fTimeStep * -2.0f, this);
            m_vecMoveSpeed.z += ms_fTimeStep * -0.002f;
            CVectorPad smokePos(0.0f, 0.0f, -10.0f);
            smokePos = m_matrix * smokePos;
            CVectorPad zero(0.0f, 0.0f, 0.0f);
            u32 color = 0xFF545454;
            CParticle_AddParticleColor(0.7f, 0x37, &smokePos, &zero, 0, &color, 0, 0, 0, 3000);
            CVectorPad pos = m_matrix.pos;
            s32 hit = CWorld_TestSphereAgainstWorld(10.0f, &pos, this, 1, 0, 0, 0, 0, 0, 0, 0);
            if ((hit != 0 || pos.z < 6.0f) && (m_nFlags & (1ULL << 21)) == 0) {
                CExplosion_AddExplosion(this, NULL, 3, &pos, 0, 1, 1, 0);
                m_nFlags |= (1ULL << 21);
            }
        }
    }

    bool isHeliFlag = false;
    if (IsRealHeli()) {
        isHeliFlag = true;
        m_aWheelRotation[1] = fmodf(m_aWheelRotation[1] + m_aWheelSkidUnk[1] * ms_fTimeStep,
                                           6.2831855f);
        m_aWheelRotation[3] = fmodf(m_aWheelRotation[3] +
                                           m_aWheelSkidUnk[1] * ms_fTimeStep * -2.3f,
                                           6.2831855f);
    }

    CVehicleModelInfo* miWheel = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    CVectorPad frontWheelFwd;
    CVectorPad rearWheelFwd;
    {
        f32 s = -GameSin(m_fSteerAngle);
        f32 c = GameCos(m_fSteerAngle);
        frontWheelFwd = m_matrix.right * s + m_matrix.up * c;
        rearWheelFwd = m_matrix.up;
        if ((handling->m_nHandlingFlags & 0x20) != 0) {
            CVectorPad tmp = frontWheelFwd;
            frontWheelFwd = rearWheelFwd;
            rearWheelFwd = tmp;
        }
    }
    for (s32 i = 0; i < 4; i++) {
        if (m_aWheelTimer[i] > 0.0f && (!isHeliFlag || i == 0 || i == 2)) {
            contactPoints[i] = m_aWheelColPoints[i].m_vecPosition - m_matrix.pos;
            contactSpeeds[i] = GetSpeed(contactPoints[i]);
            CVectorPad* wheelFwd = (i == 0 || i == 2) ? &frontWheelFwd : &rearWheelFwd;
            s32 state = (s32)m_aUnk804[i];
            f32 rot = FUN_003e6b68(miWheel->m_wheelScale * 0.5f, state,
                                   &wheelFwd->x, &contactSpeeds[i].x);
            m_aWheelSkidUnk[i] = rot;
            m_aWheelRotation[i] += rot;
        }
    }

    if (m_nModelIndex == -0x3B6) {
        FUN_00140498(this, 10, 2);
        FUN_00140498(this, 8, 3);
    } else if (m_nModelIndex != 0xF6 && (handling->m_nModelFlags & 0x2000000) == 0) {
        FUN_00140498(this, 10, 2);
        FUN_00140498(this, 8, 3);
        FUN_00140498(this, 0xB, 4);
        FUN_00140498(this, 9, 5);
        FUN_00140498(this, 0x12, 0);
        FUN_00140498(this, 0x13, 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_0013a0a0);
#endif

INCLUDE_ASM("asm/nonmatchings/automobile", func_001402D0);

extern "C" void FUN_00140af0(CAutomobile* self);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::Teleport(const CVectorPad& pos) {
    CWorld_Remove(this, 2);
    SetPosn(pos.x, pos.y, pos.z);
    CVectorPad savedPos = m_matrix.pos;
    m_matrix.SetRotate(0.0f, 0.0f, 0.0f);
    m_matrix.pos.x = savedPos.x;
    m_matrix.pos.y = savedPos.y;
    m_matrix.pos.z = savedPos.z;
    SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
    m_vecMoveSpeed.x = 0.0f;
    m_vecMoveSpeed.y = 0.0f;
    m_vecMoveSpeed.z = 0.0f;
    FUN_00140af0(this);
    CWorld_Add(this);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_001402d8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::ProcessSwingingDoor(s32 component, s32 door) {
    if ((u8)m_damageManager.GetDoorStatus(door) != 2) {
        return;
    }
    if (m_aCarNodes[component] == NULL) {
        return;
    }

    CAttachedMatrix mat((CMatrix*)((u8*)m_aCarNodes[component] + 0x10));
    CVectorPad pos = mat.m_matrix.GetPosition();
    f32 axes[3];
    ZeroMemory(axes, 0, sizeof(axes));

    FUN_002f40b0(&m_aDoors[door], this);
    axes[m_aDoors[door].m_nAxis] = m_aDoors[door].m_fAngle;
    mat.m_matrix.SetRotate(axes[0], axes[1], axes[2]);
    mat.m_matrix.Translate(pos);
    mat.UpdateRW();

    if (door == DOOR_BONNET && m_aDoors[DOOR_BONNET].m_nDoorState == 1 &&
        DotProduct(m_vecMoveSpeed, m_matrix.up) > 0.4f) {
        CPhysical* comp = (CPhysical*)FUN_00138280(this, CAR_BONNET, 2);
        FUN_003f2340(this, m_aCarNodes[CAR_BONNET], 0);
        CDamageManager_SetDoorStatus(&m_damageManager, DOOR_BONNET, 3);

        if (comp != NULL) {
            CVectorPad speed;
            if (FUN_00408058() & 1) {
                speed.x = 0.4f * m_vecMoveSpeed.x + 0.1f * m_matrix.right.x + 0.5f * m_matrix.at.x;
                speed.y = 0.4f * m_vecMoveSpeed.y + 0.1f * m_matrix.right.y + 0.5f * m_matrix.at.y;
                speed.z = 0.4f * m_vecMoveSpeed.z + 0.1f * m_matrix.right.z + 0.5f * m_matrix.at.z;
                ::SetFrictionMoveSpeed(comp, &speed);
            } else {
                speed.x = 0.4f * m_vecMoveSpeed.x - 0.1f * m_matrix.right.x + 0.5f * m_matrix.at.x;
                speed.y = 0.4f * m_vecMoveSpeed.y - 0.1f * m_matrix.right.y + 0.5f * m_matrix.at.y;
                speed.z = 0.4f * m_vecMoveSpeed.z - 0.1f * m_matrix.right.z + 0.5f * m_matrix.at.z;
                ::SetFrictionMoveSpeed(comp, &speed);
            }
            CPhysical_ApplyTurnForce(10.0f * m_matrix.at.x, 10.0f * m_matrix.at.y, 10.0f * m_matrix.at.z,
                         m_matrix.up.x, m_matrix.up.y, m_matrix.up.z, comp);
        }
    }
}

extern "C" void FUN_00140498(CAutomobile* self, s32 component, s32 door) {
    self->ProcessSwingingDoor(component, door);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00140498);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CObject* CAutomobile::RemoveBonnetInPedCollision(void) {
    if (m_damageManager.GetDoorStatus(DOOR_BONNET) == DOOR_STATUS_SWINGING &&
        m_aDoors[DOOR_BONNET].m_fAngle > 0.4f * FUN_002f4608(&m_aDoors[DOOR_BONNET])) {
        CObject* obj = SpawnFlyingComponent(CAR_BONNET, 2);
        FUN_003f2340(this, m_aCarNodes[CAR_BONNET], 0);
        m_damageManager.SetDoorStatus(DOOR_BONNET, DOOR_STATUS_MISSING);
        return obj;
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00140a38);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::ResetSuspension(void) {
    for (s32 i = 0; i < 4; i++) {
        m_aWheelSuspHeights[i] = 1.0f;
        m_aWheelTimer[i] = 0.0f;
        m_aWheelSkid[i] = 0.0f;
        m_aWheelState[i] = 0;
    }
}
#else
extern "C" void FUN_00140af0(CAutomobile* self) {
    for (s32 i = 0; i < 4; i++) {
        self->m_aWheelSuspHeights[i] = 1.0f;
        self->m_aWheelTimer[i] = 0.0f;
        self->m_aWheelSkid[i] = 0.0f;
        self->m_aUnk804[i] = 0;
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::AddDamagedVehicleParticles(void) {
    if (this == FindPlayerVehicle() && FUN_00377520(&TheCamera) != 0) {
        return;
    }
    if (this != FindPlayerVehicle() &&
        (((CTimer::m_FrameCounter + static_cast<u32>(m_nRandomSeed)) & 1) != 0)) {
        return;
    }
    if (m_fHealth >= 650.0f) {
        return;
    }

    tHandlingData* handling = static_cast<tHandlingData*>(m_pHandlingData);
    CVectorPad direction = m_vecFrictionMoveSpeed * D_00481A28[5];

    CVehicleModelInfo* mi =
        reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
    CVectorPad damagePos = mi->m_positions[0];

    u32 doorStatus = static_cast<u32>(m_damageManager.GetDoorStatus(DOOR_BONNET));
    if (doorStatus < 2) {
        damagePos.x += D_004DE2C0[0];
        damagePos.y += D_004DE2C0[1];
        damagePos.z += D_004DE2C0[2];
    } else if (doorStatus < 4) {
        damagePos.x += D_004DE2B0[0];
        damagePos.y += D_004DE2B0[1];
        damagePos.z += D_004DE2B0[2];
    }

    s16 model = m_nModelIndex;
    CColModel* colModel = mi->base.GetColModel();
    if (model == -0x3C7) {
        damagePos.x = 0.3f;
        damagePos.y = -1.5f;
        damagePos.z = -0.1f;
    } else if (model == -1000) {
        damagePos.x = 0.6f;
        damagePos.y = -1.0f;
        damagePos.z = -0.25f;
    } else if ((handling->m_nModelFlags & 0x2000000) == 0) {
        damagePos.z += D_00481A40 *
            (colModel->m_boundBox.m_vecMax.z - damagePos.z) *
            DotProduct(GetForward(), m_vecFrictionMoveSpeed);
    } else {
        if (model != 0xAD) {
            damagePos.x = 0.4f * colModel->m_boundBox.m_vecMax.x;
            damagePos.y = 0.2f * colModel->m_boundBox.m_vecMin.y;
        }
        damagePos.z = 0.3f * colModel->m_boundBox.m_vecMax.z;
    }

    damagePos = m_matrix * damagePos;
    damagePos.z += 0.15f;

    bool electric = handling->m_nEngineType == 'E';
    f32 health = m_fHealth;
    f32 moveSpeedSq = m_vecFrictionMoveSpeed.MagnitudeSqr();

    if (electric && health < 320.0f && health > 1.0f && m_nEntityStatus != STATUS_WRECKED) {
        direction = m_vecFrictionMoveSpeed * 0.85f;
        f32 speed = sqrtf_ee(moveSpeedSq);
        direction += GetRight() *
            (Mul64(0.0f, 0.04f) * (1.0f - 2.0f * speed));
        direction.z += 0.001f;
        s32 n = static_cast<s32>(FUN_00408058() & 0xA) + 2;
        for (s32 i = 0; i < n; i++) {
            CParticle_AddParticle(0.0f, 1, &damagePos, &direction, 0, 0, 0, 0, 0);
        }
        if (((CTimer::m_FrameCounter + static_cast<u32>(m_nRandomSeed)) & 0xA) == 0) {
            CVectorPad vel = m_vecFrictionMoveSpeed * 0.8f;
            CParticle_AddParticle(0.1f, 0x38, &damagePos, &vel, 0, 0, 0, 0, 1000);
        }
    } else if (electric && health < 460.0f && m_nEntityStatus != STATUS_WRECKED) {
        direction = m_vecFrictionMoveSpeed * 0.85f;
        f32 speed = sqrtf_ee(moveSpeedSq);
        direction += GetRight() *
            (Mul64(0.0f, 0.04f) * (1.0f - 2.0f * speed));
        direction.z += 0.001f;
        s32 n = static_cast<s32>(FUN_00408058() & 5) + 1;
        for (s32 i = 0; i < n; i++) {
            CParticle_AddParticle(0.0f, 1, &damagePos, &direction, 0, 0, 0, 0, 0);
        }
        if (((CTimer::m_FrameCounter + static_cast<u32>(m_nRandomSeed)) & 0xA) == 0) {
            CVectorPad vel = m_vecFrictionMoveSpeed * 0.8f;
            CParticle_AddParticle(0.1f, 0x37, &damagePos, &vel, 0, 0, 0, 0, 1000);
        }
    } else if (health < 250.0f) {
        return;
    } else if (health < 320.0f) {
        CVectorPad vel = direction * D_00481A28[0];
        CParticle_AddParticle(0.0f, 0x38, &damagePos, &vel, 0, 0, 0, 0, 0);
        CParticle_AddParticle(0.0f, 0x38, &damagePos, &vel, 0, 0, 0, 0, 0);
    } else if (health < 390.0f) {
        CVectorPad vel = direction * D_00481A28[1];
        CParticle_AddParticle(0.0f, 0x21, &damagePos, &vel, 0, 0, 0, 0, 0);
        CParticle_AddParticle(0.0f, 0x21, &damagePos, &vel, 0, 0, 0, 0, 0);
        vel = direction * D_00481A28[2];
        CParticle_AddParticle(0.0f, 0x37, &damagePos, &vel, 0, 0, 0, 0, 0);
        CParticle_AddParticle(0.0f, 0x37, &damagePos, &vel, 0, 0, 0, 0, 0);
    } else if (health < 460.0f) {
        u32 t = (CTimer::m_FrameCounter + static_cast<u32>(m_nRandomSeed)) & 3;
        if (t == 0 || t == 2) {
            CVectorPad vel = direction * D_00481A28[3];
            CParticle_AddParticle(0.0f, 0x21, &damagePos, &vel, 0, 0, 0, 0, 0);
            CParticle_AddParticle(0.0f, 0x21, &damagePos, &vel, 0, 0, 0, 0, 0);
        }
        CVectorPad vel = direction * D_00481A28[3];
        CParticle_AddParticle(0.0f, 0x21, &damagePos, &vel, 0, 0, 0, 0, 0);
        CParticle_AddParticle(0.0f, 0x21, &damagePos, &vel, 0, 0, 0, 0, 0);
    } else {
        u32 t = (CTimer::m_FrameCounter + static_cast<u32>(m_nRandomSeed)) & 0xFF;
        if (t < 10) {
            return;
        }
        if (t >= 0x1A && t < 0x1A + 0x2C) {
            return;
        }
        if (t >= 0x65 && t < 0x65 + 0x3B) {
            return;
        }
        if (t >= 0xB0 && t < 0xB0 + 0x18) {
            return;
        }
        if (t >= 0xEC) {
            return;
        }

        f32 speed = sqrtf_ee(moveSpeedSq);
        f32 lift = 1.0f - 1.6f * speed;
        if (lift < 0.0f) {
            lift = 0.0f;
        }
        direction.z += 0.05f * lift;

        if (electric) {
            direction = m_vecFrictionMoveSpeed * 0.85f;
            direction += GetRight() *
                (Mul64(0.0f, 0.04f) * (1.0f - 2.0f * speed));
            direction.z += 0.001f;
            s32 n = static_cast<s32>(FUN_00408058() & 2) + 2;
            for (s32 i = 0; i < n; i++) {
                CParticle_AddParticle(0.0f, 1, &damagePos, &direction, 0, 0, 0, 0, 0);
            }
            if (((CTimer::m_FrameCounter + static_cast<u32>(m_nRandomSeed)) & 0xF) == 0) {
                CVectorPad vel = m_vecFrictionMoveSpeed * 0.8f;
                CParticle_AddParticle(0.1f, 0x37, &damagePos, &vel, 0, 0, 0, 0, 1000);
            }
        } else {
            if (CCamera_GetLookDirection(&TheCamera) != 3) {
                CParticle_AddParticle(0.1f, 0x21, &damagePos, &direction, 0, 0, 0, 0, 1000);
                CParticle_AddParticle(0.1f, 0x21, &damagePos, &direction, 0, 0, 0, 0, 1000);
            } else if (((CTimer::m_FrameCounter + static_cast<u32>(m_nRandomSeed)) & 1) == 0) {
                CVectorPad vel = m_vecFrictionMoveSpeed * D_00481A28[4];
                CParticle_AddParticle(0.1f, 0x21, &damagePos, &vel, 0, 0, 0, 0, 1000);
            }
        }
    }
}
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00140b28);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CAutomobile::AddWheelDirtAndWater(CColPoint* colpoint, u32 belowEffectSpeed) {
    if (!belowEffectSpeed &&
        colpoint->m_nSurfaceTypeB != SURFACE_SAND &&
        colpoint->m_nSurfaceTypeB != SURFACE_SAND_BEACH) {
        return 0;
    }

    switch (colpoint->m_nSurfaceTypeB) {
    case SURFACE_GRASS: {
        CVectorPad pos = colpoint->m_vecPosition;
        CVectorPad dir;
        dir.x = -0.05f * m_vecFrictionMoveSpeed.x;
        dir.y = -0.05f * m_vecFrictionMoveSpeed.y;
        u32 col = 0xFF328A6E;
        for (s32 i = 0; i < 4; i++) {
            dir.z = Mul64(0.03f, 0.06f);
            CParticle_AddParticleColor(Mul64(0.02f, 0.1f), PARTICLE_WHEEL_DIRT,
                         &pos, &dir, 0, &col, 0, 0, 0, 0);
        }
        return 0;
    }
    case SURFACE_GRAVEL: {
        CVectorPad pos = colpoint->m_vecPosition;
        CVectorPad dir;
        dir.x = -0.05f * m_vecFrictionMoveSpeed.x;
        dir.y = -0.05f * m_vecFrictionMoveSpeed.y;
        u32 col = 0xFF404040;
        for (s32 i = 0; i < 4; i++) {
            dir.z = Mul64(0.03f, 0.06f);
            CParticle_AddParticleColor(Mul64(0.04f, 0.09f), PARTICLE_WHEEL_DIRT,
                         &pos, &dir, 0, &col, 0, 0, 0, 0);
        }
        return 1;
    }
    case SURFACE_MUD_DRY: {
        CVectorPad pos = colpoint->m_vecPosition;
        CVectorPad dir;
        dir.x = -0.05f * m_vecFrictionMoveSpeed.x;
        dir.y = -0.05f * m_vecFrictionMoveSpeed.y;
        u32 col = 0xFF102040;
        for (s32 i = 0; i < 4; i++) {
            dir.z = Mul64(0.03f, 0.06f);
            CParticle_AddParticleColor(Mul64(0.02f, 0.06f), PARTICLE_WHEEL_DIRT,
                         &pos, &dir, 0, &col, 0, 0, 0, 0);
        }
        return 0;
    }
    case SURFACE_SAND:
    case SURFACE_SAND_BEACH: {
        if ((CTimer::GetFrameCounter() & 2) == 0) {
            if (CWeather::WetRoads > 0.0f &&
                Mul64(CWeather::WetRoads, 1.01f) > 0.5f) {
                return 0;
            }
            CVectorPad pos = colpoint->m_vecPosition;
            CVectorPad dir;
            dir.x = 0.5f * m_vecFrictionMoveSpeed.x;
            dir.y = 0.5f * m_vecFrictionMoveSpeed.y;
            u32 col = 0xFF8CA5AA;
            for (s32 i = 0; i < 1; i++) {
                f32 vx = m_vecFrictionMoveSpeed.x;
                f32 vy = m_vecFrictionMoveSpeed.y;
                f32 vz = m_vecFrictionMoveSpeed.z;
                f32 size = sqrtf_ee(vx * vx + vy * vy + vz * vz) * 2.0f;
                dir.z = Mul64(0.02f, 0.055f);
                CParticle_AddParticleColor(size, PARTICLE_SAND, &pos, &dir, 0, &col, 0, 0, 0, 0);
            }
        }
        return 0;
    }
    default: {
        if (CWeather::WetRoads <= 0.01f) {
            return 1;
        }
        CVectorPad pos = colpoint->m_vecPosition;
        pos.z += 0.25f;
        u32 col = 0x00403030;
        if ((CTimer::GetFrameCounter() & 1) != 0) {
            CVectorPad sprayPos = pos;
            sprayPos.z += 0.25f;
            CVectorPad vel;
            vel.x = 0.0f;
            vel.y = 0.0f;
            vel.z = Mul64(0.005f, 0.04f);
            CParticle_AddParticleColor(Mul64(0.1f, 0.5f), PARTICLE_WATERSPRAY,
                         &sprayPos, &vel, 0, &col, 0, 0, 0, 0);
        }
        return 0;
    }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_001419d0);
#endif

#ifdef NON_MATCHING
static inline f32 ClampF(f32 value, f32 minValue, f32 maxValue) {
    if (value < minValue) {
        return minValue;
    }
    if (value > maxValue) {
        return maxValue;
    }
    return value;
}

// Logic-verified against SLUS_215.90
void CAutomobile::PreRender(void) {
    const f32 HALF_PI = 1.5707964f;
    const f32 PI = 3.1415927f;
    const f32 TWO_PI = 6.2831855f;
    const f32 DEG_TO_RAD = 0.017453294f;

    if (m_nModelIndex == 0xC2) {
        FUN_001879d0();
    }

    CVehicle_PreRenderNoOp(this);

    CVehicleModelInfo* mi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    CAttachedMatrix mat;
    CVectorPad pos;

    if ((mi->m_nVehicleFlags & 0x40) != 0) {
        CVectorPad playerPos;
        FindPlayerCoors(&playerPos);
        f32 dustRate = 16.0f - CTimer::GetTimeStep() * 4.0f;
        if (dustRate < 2.0f) {
            dustRate = 2.0f;
        }
        HeliDustGenerate(1.0f, playerPos.z, this, (u32)(s32)dustRate);
    }

    if (m_nModelIndex == -0x3af) {
        CVectorPad pos = m_matrix * CVectorPad(0.218f, -0.3f, 0.0f);
        CVectorPad up = m_matrix.at;
        FUN_002bb178(1.0f, this, &up, &pos);
    }

    f32 fwdSpeed = (m_vecFrictionMoveSpeed.x * m_matrix.up.x +
                    m_vecFrictionMoveSpeed.y * m_matrix.up.y +
                    m_vecFrictionMoveSpeed.z * m_matrix.up.z) * 179.99986f;

    CVehicleModelInfo* particleMi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    if ((particleMi->m_nVehicleFlags & 2) == 0) {
        if (m_nModelIndex != -0x3af) {
            if (m_nEntityStatus == STATUS_SIMPLE) {
                mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_WHEEL_RB] + 0x10));
                pos = mat.m_matrix.pos;
                pos.z = m_aWheelPosition[3] * 1.5f;
                m_aWheelColPoints[3].m_vecPosition = m_matrix * pos;
                m_aWheelColPoints[3].m_nSurfaceTypeB = SURFACE_DEFAULT;

                mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_WHEEL_LB] + 0x10));
                pos = mat.m_matrix.pos;
                pos.z = m_aWheelPosition[1] * 1.5f;
                m_aWheelColPoints[1].m_vecPosition = m_matrix * pos;
                m_aWheelColPoints[1].m_nSurfaceTypeB = SURFACE_DEFAULT;

                mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_WHEEL_RF] + 0x10));
                pos = mat.m_matrix.pos;
                pos.z = m_aWheelPosition[2] * 1.5f;
                m_aWheelColPoints[2].m_vecPosition = m_matrix * pos;
                m_aWheelColPoints[2].m_nSurfaceTypeB = SURFACE_DEFAULT;

                mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_WHEEL_LF] + 0x10));
                pos = mat.m_matrix.pos;
                pos.z = m_aWheelPosition[0] * 1.5f;
                m_aWheelColPoints[0].m_vecPosition = m_matrix * pos;
                m_aWheelColPoints[0].m_nSurfaceTypeB = SURFACE_DEFAULT;
            }

            u32 drawParticles = (Abs(fwdSpeed) < 90.0f) ? 1 : 0;
            if (m_nEntityStatus == STATUS_PLAYER ||
                m_nEntityStatus == STATUS_PLAYER_PLAYBACKFROMBUFFER ||
                m_nEntityStatus == STATUS_SIMPLE ||
                m_nEntityStatus == STATUS_PHYSICS) {
                u32 rearSkidding = (m_aUnk804[1] == WHEEL_STATE_SKIDDING ||
                                    m_aUnk804[3] == WHEEL_STATE_SKIDDING) ? 1 : 0;

                for (s32 i = 0; i < 4; i++) {
                    if (m_aWheelSuspHeightsPrev[i] < 1.0f &&
                        m_aWheelColPoints[i].m_nSurfaceTypeB != SURFACE_WATER) {
                        u32 state = m_aUnk804[i];
                        if (state == WHEEL_STATE_SKIDDING) {
                            if (i == 1 || i == 3 || rearSkidding) {
                                if (Abs(fwdSpeed) > 5.0f) {
                                    AddWheelDirtAndWater(&m_aWheelColPoints[i], drawParticles);
                                    CVectorPad smokePos = m_aWheelColPoints[i].m_vecPosition;
                                    smokePos.z += 0.25f;
                                    CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                                    CParticle_AddParticle(0.0f, 0x42, &smokePos, &zeroVel, 0, 0, 0, 0, 0);
                                }
                                if (m_aWheelTimer[i] > 0.0f) {
                                    CWorld_AddSkidMark(m_matrix.up.x, m_matrix.up.y, (s32)this + i,
                                                 &m_aWheelColPoints[i].m_vecPosition,
                                                 m_aWheelSkidmarkType[i],
                                                 (u32*)&m_aWheelSkidmarkBloody[i]);
                                }
                            }
                        } else if (state == WHEEL_STATE_SPINNING) {
                            s32 dirt = AddWheelDirtAndWater(&m_aWheelColPoints[i], drawParticles);
                            CVectorPad smokePos = m_aWheelColPoints[i].m_vecPosition;
                            smokePos.z += 0.25f;
                            CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                            if (dirt != 0) {
                                CVectorPad vel2(0.0f, 0.0f, 0.05f);
                                CParticle_AddParticle(0.0f, 0x43, &smokePos, &zeroVel, 0, 0, 0, 0, 0);
                                CParticle_AddParticle(0.0f, 0x43, &smokePos, &vel2, 0, 0, 0, 0, 0);
                            }
                            CParticle_AddParticle(0.0f, 0x42, &smokePos, &zeroVel, 0, 0, 0, 0, 0);
                            if (m_aWheelTimer[i] > 0.0f) {
                                CWorld_AddSkidMark(m_matrix.up.x, m_matrix.up.y, (s32)this + i,
                                             &m_aWheelColPoints[i].m_vecPosition,
                                             m_aWheelSkidmarkType[i],
                                             (u32*)&m_aWheelSkidmarkBloody[i]);
                            }
                        } else if (state == WHEEL_STATE_FIXED) {
                            if (Abs(fwdSpeed) > 5.0f) {
                                AddWheelDirtAndWater(&m_aWheelColPoints[i], drawParticles);
                                CVectorPad smokePos = m_aWheelColPoints[i].m_vecPosition;
                                smokePos.z += 0.25f;
                                CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                                CParticle_AddParticle(0.0f, 0x42, &smokePos, &zeroVel, 0, 0, 0, 0, 0);
                            }
                            if (m_aWheelTimer[i] > 0.0f) {
                                CWorld_AddSkidMark(m_matrix.up.x, m_matrix.up.y, (s32)this + i,
                                             &m_aWheelColPoints[i].m_vecPosition,
                                             m_aWheelSkidmarkType[i],
                                             (u32*)&m_aWheelSkidmarkBloody[i]);
                            }
                        } else {
                            if (Abs(fwdSpeed) > 5.0f) {
                                AddWheelDirtAndWater(&m_aWheelColPoints[i], drawParticles);
                            }
                            if ((m_aWheelSkidmarkBloody[i] != 0 || m_aWheelSkidmarkUnk[i] != 0) &&
                                m_aWheelTimer[i] > 0.0f) {
                                CWorld_AddSkidMark(m_matrix.up.x, m_matrix.up.y, (s32)this + i,
                                             &m_aWheelColPoints[i].m_vecPosition,
                                             m_aWheelSkidmarkType[i],
                                             (u32*)&m_aWheelSkidmarkBloody[i]);
                            }
                        }
                    }

                    if (CDamageManager_GetWheelStatus(&m_damageManager, i) == WHEEL_STATUS_BURST &&
                        m_aWheelSuspHeightsPrev[i] < 1.0f &&
                        (D_004DE244 = m_vecFrictionMoveSpeed.MagnitudeSqr()) > 0.01f) {
                        u8 surface = m_aWheelColPoints[i].m_nSurfaceTypeB;
                        if (surface != SURFACE_GRASS && surface != SURFACE_MUD_DRY &&
                            surface != SURFACE_SAND && surface != SURFACE_SAND_BEACH &&
                            surface != SURFACE_WATER) {
                            CVectorPad normal = m_aWheelColPoints[i].m_vecNormal;
                            f32 normalSpeed = DotProduct(normal, m_vecFrictionMoveSpeed);
                            CVectorPad frictionSpeed = m_vecFrictionMoveSpeed - normal * normalSpeed;
                            if (i < 2) {
                                frictionSpeed = frictionSpeed - GetRight() * 0.05f;
                            } else {
                                frictionSpeed = frictionSpeed + GetRight() * 0.05f;
                            }
                            CVectorPad sparkDir = frictionSpeed * 0.25f;
                            CParticle_AddParticle(0.0f, 1, &m_aWheelColPoints[i].m_vecPosition,
                                         &sparkDir, 0, 0, 0, 0, 0);
                            if (D_004DE244 > 0.04f) {
                                CParticle_AddParticle(0.0f, 1, &m_aWheelColPoints[i].m_vecPosition,
                                             &sparkDir, 0, 0, 0, 0, 0);
                            }
                            if (D_004DE244 > 0.16f) {
                                CParticle_AddParticle(0.0f, 1, &m_aWheelColPoints[i].m_vecPosition,
                                             &sparkDir, 0, 0, 0, 0, 0);
                                CParticle_AddParticle(0.0f, 1, &m_aWheelColPoints[i].m_vecPosition,
                                             &sparkDir, 0, 0, 0, 0, 0);
                            }
                        }
                    }
                }
            }
        } else {
            for (s32 i = 0; i < 4; i++) {
                s32 state = (s32)m_aUnk804[i];
                if (state == WHEEL_STATE_SPINNING || state == WHEEL_STATE_SKIDDING) {
                    CVectorPad smokePos = m_aWheelColPoints[i].m_vecPosition;
                    smokePos.z += 0.05f;
                    CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                    CParticle_AddParticle(0.1f, 0x42, &smokePos, &zeroVel, 0, 0, 0, 0, 0);
                } else if (state == WHEEL_STATE_FIXED) {
                    CVectorPad smokePos = m_aWheelColPoints[i].m_vecPosition;
                    smokePos.z += 0.05f;
                    CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                    CParticle_AddParticle(0.1f, 0x42, &smokePos, &zeroVel, 0, 0, 0, 0, 0);
                }
            }
        }
    }

    if ((((tHandlingData*)m_pHandlingData)->m_nHandlingFlags & 0x800000) != 0) {
        u32 color1 = CTimeCycle_GetParticleColour(0.5f, 0.5f, D_00486838, 0xA0, 0xC4);
        u32 color2 = CTimeCycle_GetParticleColour(0.9f, 0.85f, D_00486838, 0xC4, 0xE4);
        FUN_003f29d8(0.2f, this, &color2, &color1);
    }

    if (m_aCarNodes[CAR_WHEEL_RM] != NULL) {
        CVectorPad offset = m_matrix.up * 2.0f;

        if (m_aWheelSuspHeightsPrev[1] < 1.0f &&
            m_aWheelColPoints[1].m_nSurfaceTypeB != SURFACE_WATER) {
            s32 state = (s32)m_aUnk804[1];
            if (state == WHEEL_STATE_SPINNING || state == WHEEL_STATE_SKIDDING) {
                CVectorPad pos = m_aWheelColPoints[1].m_vecPosition + offset;
                pos.z += 0.25f;
                CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                CParticle_AddParticle(0.0f, 0x42, &pos, &zeroVel, 0, 0, 0, 0, 0);
                if (m_aWheelTimer[1] > 0.0f) {
                    CVectorPad skidPos = m_aWheelColPoints[1].m_vecPosition + offset;
                    CWorld_AddSkidMark(m_matrix.up.x, m_matrix.up.y, (s32)this + 5, &skidPos,
                                 m_aWheelSkidmarkType[1],
                                 (u32*)&m_aWheelSkidmarkBloody[1]);
                }
            } else if (state == WHEEL_STATE_FIXED) {
                CVectorPad pos = m_aWheelColPoints[1].m_vecPosition + offset;
                pos.z += 0.25f;
                CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                CParticle_AddParticle(0.0f, 0x42, &pos, &zeroVel, 0, 0, 0, 0, 0);
                if (m_aWheelTimer[1] > 0.0f) {
                    CVectorPad skidPos = m_aWheelColPoints[1].m_vecPosition + offset;
                    CWorld_AddSkidMark(m_matrix.up.x, m_matrix.up.y, (s32)this + 5, &skidPos,
                                 m_aWheelSkidmarkType[1],
                                 (u32*)&m_aWheelSkidmarkBloody[1]);
                }
            }
        }

        if (m_aWheelSuspHeightsPrev[3] < 1.0f &&
            m_aWheelColPoints[3].m_nSurfaceTypeB != SURFACE_WATER) {
            s32 state = (s32)m_aUnk804[3];
            if (state == WHEEL_STATE_SPINNING || state == WHEEL_STATE_SKIDDING) {
                CVectorPad pos = m_aWheelColPoints[3].m_vecPosition + offset;
                pos.z += 0.25f;
                CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                CParticle_AddParticle(0.0f, 0x42, &pos, &zeroVel, 0, 0, 0, 0, 0);
                if (m_aWheelTimer[3] > 0.0f) {
                    CVectorPad skidPos = m_aWheelColPoints[3].m_vecPosition + offset;
                    CWorld_AddSkidMark(m_matrix.up.x, m_matrix.up.y, (s32)this + 6, &skidPos,
                                 m_aWheelSkidmarkType[3],
                                 (u32*)&m_aWheelSkidmarkBloody[3]);
                }
            } else if (state == WHEEL_STATE_FIXED) {
                CVectorPad pos = m_aWheelColPoints[3].m_vecPosition + offset;
                pos.z += 0.25f;
                CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                CParticle_AddParticle(0.0f, 0x42, &pos, &zeroVel, 0, 0, 0, 0, 0);
                if (m_aWheelTimer[3] > 0.0f) {
                    CVectorPad skidPos = m_aWheelColPoints[3].m_vecPosition + offset;
                    CWorld_AddSkidMark(m_matrix.up.x, m_matrix.up.y, (s32)this + 6, &skidPos,
                                 m_aWheelSkidmarkType[3],
                                 (u32*)&m_aWheelSkidmarkBloody[3]);
                }
            }
        }
    }

    if (CCullZones_CamNoRain() == 0 && CCullZones_PlayerNoRain() == 0 && Abs(fwdSpeed) < 20.0f &&
        Rain > 0.02f) {
        CColModel* colModel = CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel();
        for (s32 i = 0; i < colModel->m_nNumTriangles; i++) {
            CColTriangle* tri = &colModel->m_pTriangles[i];
            s16* v1 = (s16*)((u8*)colModel->m_pVertices + tri->a);
            s16* v2 = (s16*)((u8*)colModel->m_pVertices + tri->b);
            s16* v3 = (s16*)((u8*)colModel->m_pVertices + tri->c);
            CVectorPad p1 = m_matrix * CVectorPad(v1[0] * 0.0078125f, v1[1] * 0.0078125f,
                                                  v1[2] * 0.0078125f);
            CVectorPad p2 = m_matrix * CVectorPad(v2[0] * 0.0078125f, v2[1] * 0.0078125f,
                                                  v2[2] * 0.0078125f);
            CVectorPad p3 = m_matrix * CVectorPad(v3[0] * 0.0078125f, v3[1] * 0.0078125f,
                                                  v3[2] * 0.0078125f);
            CVectorPad center = (p1 + p2 + p3) * 0.3333f;
            s32 n = (s32)(Rain * 4.5f) + 1;
            for (s32 j = 0; j < n; j++) {
                CVectorPad pos = center;
                pos.x += -0.4f + 0.8f * FUN_004080b8();
                pos.y += -0.4f + 0.8f * FUN_004080b8();
                CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                u32 frame = FUN_00408058() & 1;
                CParticle_AddParticle(0.0f, 0x26, &pos, &zeroVel, 0, 0, 0, frame, 0);
            }
        }
    }

    AddDamagedVehicleParticles();

    if ((m_nFlags260 & (1ULL << 44)) != 0 &&
        (((tHandlingData*)m_pHandlingData)->m_nModelFlags & 0x1000) == 0 && fwdSpeed < 130.0f) {
        CVehicleModelInfo* exhMi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
        CVectorPad localExhaust = exhMi->m_positions[6];
        if (localExhaust.x != 0.0f || localExhaust.y != 0.0f || localExhaust.z != 0.0f) {
            CVectorPad vel(0.0f, 0.0f, 0.0f);
            if (fwdSpeed < 10.0f) {
                f32 s = -GameSin(m_fSteerAngle);
                f32 c = GameCos(m_fSteerAngle);
                CVectorPad steerFwd(s * m_matrix.right.x + c * m_matrix.up.x,
                                    s * m_matrix.right.y + c * m_matrix.up.y,
                                    s * m_matrix.right.z + c * m_matrix.up.z);
                f32 mag = FUN_004080b8() * 0.03f - 0.06f;
                vel.x = steerFwd.x * mag;
                vel.y = steerFwd.y * mag;
            } else {
                vel.x = m_vecFrictionMoveSpeed.x;
                vel.y = m_vecFrictionMoveSpeed.y;
            }

            CVectorPad pos1 = m_matrix * localExhaust;
            CVectorPad pos2 = pos1;
            bool dblExhaust = false;
            if ((((tHandlingData*)m_pHandlingData)->m_nModelFlags & 0x2000) != 0) {
                dblExhaust = true;
                CVectorPad mirrored(-localExhaust.x, localExhaust.y, localExhaust.z);
                pos2 = m_matrix * mirrored;
            }

            if ((m_fGasPedal + 1.1f) * (FUN_004080b8() * 2.0f + 1.0f) > D_00481A44) {
                CParticle_AddParticle(0.0f, 0x41, &pos1, &vel, 0, 0, 0, 0, 0);
                if (dblExhaust) {
                    CParticle_AddParticle(0.0f, 0x41, &pos2, &vel, 0, 0, 0, 0, 0);
                }
                if (m_fGasPedal > D_00481A48 && m_nCurrentGear < 3) {
                    if ((FUN_00408058() & 1) == 0) {
                        if (dblExhaust) {
                            CParticle_AddParticle(0.0f, 0x41, &pos2, &vel, 0, 0, 0, 0, 0);
                        }
                    } else {
                        CParticle_AddParticle(0.0f, 0x41, &pos1, &vel, 0, 0, 0, 0, 0);
                    }
                }
            }
        }
    }

    // Siren, police and taxi lights.
    {
        u16 model = (u16)m_nModelIndex;
        bool doTaxiLight = false;
        CVectorPad taxiPos;
        if (model == 0xE2) {
            if (m_bTaxiLight) {
                taxiPos = m_matrix.pos + GetUp() * 0.9f + GetForward() * -0.3f;
                doTaxiLight = true;
            }
        } else if (model == 0xB7) {
            if (m_bTaxiLight) {
                taxiPos = m_matrix.pos + GetUp() * 0.9f + GetForward() * D_0049B540;
                doTaxiLight = true;
            }
        } else if (model == 0xFC41 || model == 0xFC57) {
            if (m_bTaxiLight) {
                taxiPos = m_matrix.pos + GetUp() * 0.85f + GetForward() * -0.3f;
                doTaxiLight = true;
            }
        }

        if (doTaxiLight) {
            CCoronas_RegisterCorona((u32)this + 0x11, 0x80, 0x80, 0, 0xFF, taxiPos, 0.8f, 50.0f,
                         CCoronas::TYPE_NORMAL, CCoronas::FLARE_NONE, CCoronas::REFLECTION_ON,
                         CCoronas::LOSCHECK_OFF, CCoronas::STREAK_OFF, 0.0f, 0, 1.5f, NULL);
            CVectorPad zeroDir(0.0f, 0.0f, 0.0f);
            CPointLights_AddLight(10.0f, 1.0f, 1.0f, 0.5f, CPointLights::LIGHT_POINT, &taxiPos, &zeroDir,
                         CPointLights::FOG_NONE, 1);
        }

        if (model == 0xC2 || model == 0xCF || model == 0xE3 || model == 0xEA) {
            if ((m_nFlags268 & 0x200000) != 0) {
                CVectorPad localPosA;
                CVectorPad localPosB;
                u8 r2 = 0;
                u8 g2 = 0;
                u8 b2 = 0;
                if (model == 0xC2) {
                    localPosA = CVectorPad(0.91f, 1.7f, 1.86f);
                    localPosB = CVectorPad(-0.91f, 1.7f, 1.86f);
                    r2 = 0xFF;
                    g2 = 0xFF;
                    b2 = 0;
                } else if (model == 0xCF) {
                    localPosA = CVectorPad(0.47f, -0.4f, 1.0f);
                    localPosB = CVectorPad(-0.47f, -0.4f, 1.0f);
                    r2 = 0;
                    g2 = 0;
                    b2 = 0xFF;
                } else if (model == 0xE3) {
                    localPosA = CVectorPad(0.95f, 0.64f, 1.6f);
                    localPosB = CVectorPad(-0.95f, 0.64f, 1.6f);
                    r2 = 0xFF;
                    g2 = 0xFF;
                    b2 = 0xFF;
                } else {
                    localPosA = CVectorPad(0.7f, 0.98f, 1.55f);
                    localPosB = CVectorPad(-0.7f, 0.98f, 1.55f);
                    r2 = 0;
                    g2 = 0;
                    b2 = 0xFF;
                }

                u32 time = CTimer::GetTimeInMilliseconds();
                u8 red = 0;
                u8 green = 0;
                u8 blue = 0;
                if ((time & 0x3FF) < 0x200) {
                    red = 0x2A;
                    green = 0;
                    blue = 0;
                } else {
                    red = (u8)(r2 / 6);
                    green = (u8)(g2 / 6);
                    blue = (u8)(b2 / 6);
                }
                u32 phaseTime = CTimer::GetTimeInMilliseconds() & 0x1FF;
                if (phaseTime < 100) {
                    red = (u8)((s32)((f32)red * 0.01f * (f32)phaseTime) & 0xFF);
                    green = (u8)((s32)((f32)green * 0.01f * (f32)phaseTime) & 0xFF);
                    blue = (u8)((s32)((f32)blue * 0.01f * (f32)phaseTime) & 0xFF);
                } else if (phaseTime > 0x19C) {
                    u32 fade = 0x200 - phaseTime;
                    red = (u8)((s32)((f32)red * 0.01f * (f32)fade) & 0xFF);
                    green = (u8)((s32)((f32)green * 0.01f * (f32)fade) & 0xFF);
                    blue = (u8)((s32)((f32)blue * 0.01f * (f32)fade) & 0xFF);
                }

                CVectorPad zeroDir(0.0f, 0.0f, 0.0f);
                f32 angle = (f32)(CTimer::GetTimeInMilliseconds() & 0x3FF) * 0.0061328127f;
                f32 sirenSin = GameSin(angle) * 8.0f;
                f32 sirenCos = GameCos(angle) * 8.0f;
                (void)sirenSin;
                (void)sirenCos;

                CVectorPad lightPos = GetPosition() + GetUp() * 2.0f;
                CPointLights_AddLight(12.0f, (f32)red * 0.02f, (f32)green * 0.02f, (f32)blue * 0.02f,
                             CPointLights::LIGHT_POINT, &lightPos, &zeroDir, CPointLights::FOG_NONE, 1);

                CVectorPad worldA = m_matrix * localPosA;
                CVectorPad worldB = m_matrix * localPosB;
                for (u32 i = 0; i < 4; i++) {
                    f32 fi = (f32)i;
                    f32 fb = 3.0f - fi;
                    CVectorPad cpos = (worldA * fi + worldB * fb) * 0.33333334f;
                    u32 phase = ((CTimer::GetTimeInMilliseconds() + i * 0x40) >> 8) & 3;
                    u32 id = (u32)this + 0x15 + i;
                    if (phase == 0 || phase == 2) {
                        u8 r = (phase == 0) ? 0xFF : r2;
                        u8 g = (phase == 0) ? 0 : g2;
                        u8 b = (phase == 0) ? 0 : b2;
                        u8 flare = (phase == 0 && i == 1) ? CCoronas::FLARE_HEADLIGHTS : CCoronas::FLARE_NONE;
                        CCoronas_RegisterCorona(id, r, g, b, 0xFF, cpos, 0.4f, 50.0f, CCoronas::TYPE_STAR,
                                     flare, CCoronas::REFLECTION_OFF, CCoronas::LOSCHECK_OFF,
                                     CCoronas::STREAK_OFF, 0.0f, 0, 1.5f, NULL);
                    } else {
                        CCoronas_RemoveCorona(id, cpos, 50.0f, 0.0f);
                    }
                }
            }
        } else if (model == 0xC1 || model == 0xCC || model == 0x10C) {
            if ((m_nFlags268 & 0x200000) != 0) {
                CVectorPad pos;
                u8 red = 0xFF;
                u8 green = 0;
                u8 blue = 0;
                if (model == 0x10C) {
                    pos = m_matrix * CVectorPad(0.45f, 1.0f, 0.55f);
                } else {
                    pos = m_matrix * CVectorPad(0.4f, 0.6f, 0.3f);
                    if (model == 0xCC) {
                        green = 0x46;
                        blue = 0x46;
                    }
                }
                bool registerLight = false;
                if ((CTimer::GetTimeInMilliseconds() & 0x100) != 0) {
                    CVectorPad diff = m_matrix.pos - TheCamera.m_matrix.pos;
                    if (DotProduct(GetForward(), diff) < 0.0f) {
                        registerLight = true;
                    }
                }
                if (registerLight) {
                    CCoronas_RegisterCorona((u32)this + 0x15, red, green, blue, 0xFF, pos, 0.4f, 50.0f,
                                 CCoronas::TYPE_STAR, CCoronas::FLARE_NONE,
                                 CCoronas::REFLECTION_OFF, CCoronas::LOSCHECK_OFF,
                                 CCoronas::STREAK_OFF, 0.0f, 0, 1.5f, NULL);
                } else {
                    if (model == 0x10C) {
                        CCoronas_RemoveCorona((u32)this + 0x15, pos, 50.0f, 0.0f);
                    } else {
                        CCoronas_RemoveCorona((u32)this + 0x15, pos, 50.0f, 0.0f);
                    }
                }
            }
        }
    }

    CCamera& camera = TheCamera;
    // Vehicle lights.
    if (m_nModelIndex != -0x3af && m_nModelIndex != -0x3b6 &&
        m_nModelIndex != 0xF6 && m_nModelIndex != -0x3d8 &&
        GetVehicleAppearance() != VEHICLE_APPEARANCE_HELI) {
        bool shouldLightsBeOn =
            ms_nGameClockHours > 20 ||
            (ms_nGameClockHours > 19 && (u32)((m_nFlags >> 54) & 0x3F) < (u32)ms_nGameClockMinutes) ||
            ms_nGameClockHours < 6 ||
            (ms_nGameClockHours < 7 && (u32)ms_nGameClockMinutes < (u32)((m_nFlags >> 54) & 0x3F)) ||
            (f32)(s32)((m_nFlags >> 54) & 0xFF) * 2e-05f < Foggyness ||
            (f32)(s32)((m_nFlags >> 54) & 0xFF) * 2e-05f < D_004CD13C;

        bool lightsOn = ((m_nFlags260 >> 46) & 1) != 0;
        if (shouldLightsBeOn != lightsOn && m_nEntityStatus != STATUS_WRECKED) {
            if (m_nEntityStatus != STATUS_ABANDONED) {
                if (shouldLightsBeOn) {
                    m_nFlags260 |= (1ULL << 46);
                } else {
                    m_nFlags260 &= ~(1ULL << 46);
                }
            } else if (lightsOn &&
                       Abs(camera.m_matrix.pos.x - m_matrix.pos.x) +
                       Abs(camera.m_matrix.pos.y - m_matrix.pos.y) > 100.0f) {
                m_nFlags260 &= ~(1ULL << 46);
            }
        }

        bool alarmOn = false;
        bool alarmOff = false;
        s16 alarm = (s16)m_nAlarmState;
        if (alarm != 0 && alarm != -1 && m_nEntityStatus != STATUS_WRECKED) {
            if ((CTimer::GetTimeInMilliseconds() & 0x100) == 0) {
                alarmOff = true;
            } else {
                alarmOn = true;
            }
        }

        bool playerRemote = false;
        if (FindPlayerVehicle() == (CVehicle*)this) {
            playerRemote = ((CPlayerInfo*)gPlayers)[PlayerInFocus].m_pRemoteVehicle != NULL;
        }

            if (((((m_nFlags260 & 0x500000000000ULL) == 0x500000000000ULL) &&
              !m_bGarageTurnedLightsOff) || alarmOn || alarmOff) && !playerRemote) {
            CVectorPad lookVector = m_matrix.pos - camera.m_matrix.pos;
            f32 camDist = lookVector.Magnitude();
            if (camDist == 0.0f) {
                lookVector = CVectorPad(1.0f, 0.0f, 0.0f);
            } else {
                lookVector = lookVector * (1.0f / camDist);
            }
            f32 behindness = DotProduct(lookVector, GetForward());
            behindness = ClampF(behindness, -1.0f, 1.0f);
            f32 lightAngle = Abs(Acos(behindness));

            CVehicleModelInfo* lightMi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
            CVectorPad headLightPos = lightMi->m_positions[0];
            CVectorPad lightR = m_matrix * headLightPos;
            CVectorPad lightL = lightR - GetRight() * (2.0f * headLightPos.x);

            bool inFront = false;
            CVectorPad toLight = lightR - camera.m_matrix.pos;
            if (DotProduct(toLight, GetForward()) < 0.0f) {
                if (camera.Cams[camera.ActiveCam].Mode == CCam::MODE_1STPERSON) {
                    if ((CVehicle*)this != FindPlayerVehicle()) {
                        inFront = true;
                    }
                } else {
                    inFront = true;
                }
            }

            if (inFront) {
                f32 headSize = -behindness * 0.5f + 0.5f;
                f32 intensity = -behindness * 0.5f + 0.3f;
                if (behindness < -0.97f && camDist < 50.0f) {
                    if ((((tHandlingData*)m_pHandlingData)->m_nHandlingFlags & 0x400000) == 0) {
                        if (m_damageManager.GetLightStatus(VEHLIGHT_FRONT_LEFT) == LIGHT_STATUS_OK) {
                            CCoronas_RegisterCorona((u32)this + 6, 0xA0, 0xA0, 0x8C, 0xFF, lightL, 0.3f,
                                         camera.LODDistMultiplier * 90.0f, CCoronas::TYPE_HEADLIGHT,
                                         CCoronas::FLARE_NONE, CCoronas::REFLECTION_ON,
                                         CCoronas::LOSCHECK_OFF, CCoronas::STREAK_OFF, lightAngle,
                                         0, 1.5f, NULL);
                        }
                        if (m_damageManager.GetLightStatus(VEHLIGHT_FRONT_RIGHT) == LIGHT_STATUS_OK) {
                            CCoronas_RegisterCorona((u32)this + 7, 0xA0, 0xA0, 0x8C, 0xFF, lightR, 0.3f,
                                         camera.LODDistMultiplier * 90.0f, CCoronas::TYPE_HEADLIGHT,
                                         CCoronas::FLARE_NONE, CCoronas::REFLECTION_ON,
                                         CCoronas::LOSCHECK_OFF, CCoronas::STREAK_OFF, lightAngle,
                                         0, 1.5f, NULL);
                        }
                    } else {
                        if (m_damageManager.GetLightStatus(VEHLIGHT_FRONT_LEFT) == LIGHT_STATUS_OK) {
                            CCoronas_RegisterCorona((u32)this + 6, 0x96, 0x96, 0xC3, 0xFF, lightL, 0.3f,
                                         camera.LODDistMultiplier * 90.0f, CCoronas::TYPE_HEADLIGHT,
                                         CCoronas::FLARE_NONE, CCoronas::REFLECTION_ON,
                                         CCoronas::LOSCHECK_OFF, CCoronas::STREAK_OFF, lightAngle,
                                         0, 1.5f, NULL);
                        }
                        if (m_damageManager.GetLightStatus(VEHLIGHT_FRONT_RIGHT) == LIGHT_STATUS_OK) {
                            CCoronas_RegisterCorona((u32)this + 7, 0x96, 0x96, 0xC3, 0xFF, lightR, 0.3f,
                                         camera.LODDistMultiplier * 90.0f, CCoronas::TYPE_HEADLIGHT,
                                         CCoronas::FLARE_NONE, CCoronas::REFLECTION_ON,
                                         CCoronas::LOSCHECK_OFF, CCoronas::STREAK_OFF, lightAngle,
                                         0, 1.5f, NULL);
                        }
                    }
                }

                if (alarmOff) {
                    if (m_damageManager.GetLightStatus(VEHLIGHT_FRONT_LEFT) == LIGHT_STATUS_OK) {
                        CCoronas_RegisterCorona((u32)this, 0, 0, 0, 0, lightL, headSize, 0.0f,
                                     CCoronas::TYPE_STREAK, CCoronas::FLARE_NONE,
                                     CCoronas::REFLECTION_ON, CCoronas::LOSCHECK_OFF,
                                     CCoronas::STREAK_ON, lightAngle, 0, 1.5f, NULL);
                    }
                    if (m_damageManager.GetLightStatus(VEHLIGHT_FRONT_RIGHT) == LIGHT_STATUS_OK) {
                        CCoronas_RegisterCorona((u32)this + 1, 0, 0, 0, 0, lightR, headSize, 0.0f,
                                     CCoronas::TYPE_STREAK, CCoronas::FLARE_NONE,
                                     CCoronas::REFLECTION_ON, CCoronas::LOSCHECK_OFF,
                                     CCoronas::STREAK_ON, lightAngle, 0, 1.5f, NULL);
                    }
                } else if ((((tHandlingData*)m_pHandlingData)->m_nHandlingFlags & 0x400000) == 0) {
                    if (m_damageManager.GetLightStatus(VEHLIGHT_FRONT_LEFT) == LIGHT_STATUS_OK) {
                        u8 rg = (u8)((s32)(intensity * 210.0f) & 0xFF);
                        CCoronas_RegisterCorona((u32)this, rg, rg,
                                     (u8)((s32)(intensity * 195.0f) & 0xFF), 0xFF, lightL,
                                     headSize, camera.LODDistMultiplier * 100.0f, CCoronas::TYPE_STREAK,
                                     CCoronas::FLARE_NONE, CCoronas::REFLECTION_ON,
                                     CCoronas::LOSCHECK_OFF, CCoronas::STREAK_ON, lightAngle,
                                     0, 1.5f, NULL);
                    }
                    if (m_damageManager.GetLightStatus(VEHLIGHT_FRONT_RIGHT) == LIGHT_STATUS_OK) {
                        u8 rg = (u8)((s32)(intensity * 210.0f) & 0xFF);
                        CCoronas_RegisterCorona((u32)this + 1, rg, rg,
                                     (u8)((s32)(intensity * 195.0f) & 0xFF), 0xFF, lightR,
                                     headSize, camera.LODDistMultiplier * 100.0f, CCoronas::TYPE_STREAK,
                                     CCoronas::FLARE_NONE, CCoronas::REFLECTION_ON,
                                     CCoronas::LOSCHECK_OFF, CCoronas::STREAK_ON, lightAngle,
                                     0, 1.5f, NULL);
                    }
                } else {
                    if (m_damageManager.GetLightStatus(VEHLIGHT_FRONT_LEFT) == LIGHT_STATUS_OK) {
                        u8 rg = (u8)((s32)(intensity * 190.0f) & 0xFF);
                        CCoronas_RegisterCorona((u32)this, rg, rg,
                                     (u8)((s32)(intensity * 255.0f) & 0xFF), 0xFF, lightL,
                                     headSize, camera.LODDistMultiplier * 100.0f, CCoronas::TYPE_STREAK,
                                     CCoronas::FLARE_NONE, CCoronas::REFLECTION_ON,
                                     CCoronas::LOSCHECK_OFF, CCoronas::STREAK_ON, lightAngle,
                                     0, 1.5f, NULL);
                    }
                    if (m_damageManager.GetLightStatus(VEHLIGHT_FRONT_RIGHT) == LIGHT_STATUS_OK) {
                        u8 rg = (u8)((s32)(intensity * 190.0f) & 0xFF);
                        CCoronas_RegisterCorona((u32)this + 1, rg, rg,
                                     (u8)((s32)(intensity * 255.0f) & 0xFF), 0xFF, lightR,
                                     headSize, camera.LODDistMultiplier * 100.0f, CCoronas::TYPE_STREAK,
                                     CCoronas::FLARE_NONE, CCoronas::REFLECTION_ON,
                                     CCoronas::LOSCHECK_OFF, CCoronas::STREAK_ON, lightAngle,
                                     0, 1.5f, NULL);
                    }
                }
            } else {
                if (m_damageManager.GetLightStatus(VEHLIGHT_FRONT_LEFT) == LIGHT_STATUS_OK) {
                    CCoronas_RemoveCorona((u32)this, lightL, camera.LODDistMultiplier * 50.0f, lightAngle);
                }
                if (m_damageManager.GetLightStatus(VEHLIGHT_FRONT_RIGHT) == LIGHT_STATUS_OK) {
                    CCoronas_RemoveCorona((u32)this + 1, lightR, camera.LODDistMultiplier * 50.0f, lightAngle);
                }
            }

            if (m_damageManager.GetLightStatus(VEHLIGHT_FRONT_LEFT) == LIGHT_STATUS_OK &&
                (m_nFlags & 0x2000000000ULL) == 0) {
                CVectorPad up = GetUp();
                CVectorPad right = GetRight();
                CVectorPad forward = GetForward();
                CBrightLights_RegisterOne(&lightL, &up, &right, &forward,
                             (u8)(((tHandlingData*)m_pHandlingData)->m_nFrontLights + 4), 0, 0, 0);
            }
            if (m_damageManager.GetLightStatus(VEHLIGHT_FRONT_RIGHT) == LIGHT_STATUS_OK &&
                (m_nFlags & 0x2000000000ULL) == 0) {
                CVectorPad up = GetUp();
                CVectorPad right = GetRight();
                CVectorPad forward = GetForward();
                CBrightLights_RegisterOne(&lightR, &up, &right, &forward,
                             (u8)(((tHandlingData*)m_pHandlingData)->m_nFrontLights + 4), 0, 0, 0);
            }

            CVehicleModelInfo* tailMi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
            CVectorPad tailLightPos = tailMi->m_positions[1];
            lightR = m_matrix * tailLightPos;
            lightL = lightR - GetRight() * (2.0f * tailLightPos.x);

            CVectorPad tailToCam = lightR - camera.m_matrix.pos;
            if (DotProduct(tailToCam, GetForward()) > 0.0f) {
                f32 tailIntensity = behindness * 0.4f + 0.4f;
                f32 tailSize = (behindness + 1.0f) * 0.5f;
                if (m_fGasPedal < 0.0f) {
                    tailSize += 0.3f;
                    if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_LEFT) == LIGHT_STATUS_OK) {
                        u8 c = (u8)((s32)((tailIntensity + 0.4f) * 128.0f) & 0xFF);
                        CCoronas_RegisterCorona((u32)this + 0xE, c, c, c, 0xFF, lightL, tailSize,
                                     camera.LODDistMultiplier * 50.0f, CCoronas::TYPE_STREAK,
                                     CCoronas::FLARE_NONE, CCoronas::REFLECTION_ON,
                                     CCoronas::LOSCHECK_OFF, CCoronas::STREAK_ON, lightAngle,
                                     0, 1.5f, NULL);
                    }
                    if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_RIGHT) == LIGHT_STATUS_OK) {
                        u8 c = (u8)((s32)((tailIntensity + 0.4f) * 128.0f) & 0xFF);
                        CCoronas_RegisterCorona((u32)this + 0xF, c, c, c, 0xFF, lightR, tailSize,
                                     camera.LODDistMultiplier * 50.0f, CCoronas::TYPE_STREAK,
                                     CCoronas::FLARE_NONE, CCoronas::REFLECTION_ON,
                                     CCoronas::LOSCHECK_OFF, CCoronas::STREAK_ON, lightAngle,
                                     0, 1.5f, NULL);
                    }
                } else {
                    if (m_fBrakePedal > 0.0f) {
                        tailIntensity += 0.4f;
                        tailSize += 0.3f;
                    }
                    if (alarmOff) {
                        if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_LEFT) == LIGHT_STATUS_OK) {
                            CCoronas_RegisterCorona((u32)this + 0xE, 0, 0, 0, 0, lightL, tailSize, 0.0f,
                                         CCoronas::TYPE_STREAK, CCoronas::FLARE_NONE,
                                         CCoronas::REFLECTION_ON, CCoronas::LOSCHECK_OFF,
                                         CCoronas::STREAK_ON, lightAngle, 0, 1.5f, NULL);
                        }
                        if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_RIGHT) == LIGHT_STATUS_OK) {
                            CCoronas_RegisterCorona((u32)this + 0xF, 0, 0, 0, 0, lightR, tailSize, 0.0f,
                                         CCoronas::TYPE_STREAK, CCoronas::FLARE_NONE,
                                         CCoronas::REFLECTION_ON, CCoronas::LOSCHECK_OFF,
                                         CCoronas::STREAK_ON, lightAngle, 0, 1.5f, NULL);
                        }
                    } else {
                        if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_LEFT) == LIGHT_STATUS_OK) {
                            CCoronas_RegisterCorona((u32)this + 0xE,
                                         (u8)((s32)(tailIntensity * 128.0f) & 0xFF), 0, 0, 0xFF,
                                         lightL, tailSize, camera.LODDistMultiplier * 50.0f,
                                         CCoronas::TYPE_STREAK, CCoronas::FLARE_NONE,
                                         CCoronas::REFLECTION_ON, CCoronas::LOSCHECK_OFF,
                                         CCoronas::STREAK_ON, lightAngle, 0, 1.5f, NULL);
                        }
                        if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_RIGHT) == LIGHT_STATUS_OK) {
                            CCoronas_RegisterCorona((u32)this + 0xF,
                                         (u8)((s32)(tailIntensity * 128.0f) & 0xFF), 0, 0, 0xFF,
                                         lightR, tailSize, camera.LODDistMultiplier * 50.0f,
                                         CCoronas::TYPE_STREAK, CCoronas::FLARE_NONE,
                                         CCoronas::REFLECTION_ON, CCoronas::LOSCHECK_OFF,
                                         CCoronas::STREAK_ON, lightAngle, 0, 1.5f, NULL);
                        }
                    }
                }
            } else {
                if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_LEFT) == LIGHT_STATUS_OK) {
                    CCoronas_RemoveCorona((u32)this + 0xE, lightL, 50.0f, lightAngle);
                }
                if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_RIGHT) == LIGHT_STATUS_OK) {
                    CCoronas_RemoveCorona((u32)this + 0xF, lightR, 50.0f, lightAngle);
                }
            }

            if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_LEFT) == LIGHT_STATUS_OK) {
                CVectorPad up = GetUp();
                CVectorPad right = GetRight();
                CVectorPad forward = GetForward();
                CBrightLights_RegisterOne(&lightL, &up, &right, &forward,
                             (u8)(((tHandlingData*)m_pHandlingData)->m_nRearLights + 8), 0, 0, 0);
            }
            if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_RIGHT) == LIGHT_STATUS_OK) {
                CVectorPad up = GetUp();
                CVectorPad right = GetRight();
                CVectorPad forward = GetForward();
                CBrightLights_RegisterOne(&lightR, &up, &right, &forward,
                             (u8)(((tHandlingData*)m_pHandlingData)->m_nRearLights + 8), 0, 0, 0);
            }

            if (!alarmOff) {
                f32 fwdX = GetForward().x;
                f32 fwdY = GetForward().y;
                f32 fwdLenSq = fwdX * fwdX + fwdY * fwdY;
                f32 invFwdLen = (fwdLenSq != 0.0f) ? (1.0f / sqrtf_ee(fwdLenSq)) : 0.0f;
                fwdX *= invFwdLen;
                fwdY *= invFwdLen;

                CVectorPad shadowPos(GetPosition().x + (headLightPos.y + 7.0f) * fwdX,
                                     GetPosition().y + (headLightPos.y + 7.0f) * fwdY,
                                     GetPosition().z + 2.0f);
                if (m_damageManager.GetLightStatus(VEHLIGHT_FRONT_RIGHT) == LIGHT_STATUS_OK &&
                    m_damageManager.GetLightStatus(VEHLIGHT_FRONT_LEFT) == LIGHT_STATUS_OK) {
                    FUN_0038aa58(fwdX * 7.0f, fwdY * 7.0f, -fwdY * 3.5f, 3.5f * fwdX,
                                 7.0f, -0.4f, 1.4f, this, (void*)((u32)this + 0x16), pHeadlightShadowTexture,
                                 &shadowPos, 0x91, 0x91, 0x91, 1);
                } else if (m_damageManager.GetLightStatus(VEHLIGHT_FRONT_RIGHT) == LIGHT_STATUS_OK) {
                    FUN_0038aa58(fwdX * 7.0f, fwdY * 7.0f, -fwdY * 3.5f, 3.5f * fwdX,
                                 7.0f, 9.9f, 1.4f, this, (void*)((u32)this + 0x16), pHeadlightShadowTexture,
                                 &shadowPos, 0x91, 0x91, 0x91, 0);
                } else if (m_damageManager.GetLightStatus(VEHLIGHT_FRONT_LEFT) == LIGHT_STATUS_OK) {
                    FUN_0038aa58(fwdX * 7.0f, fwdY * 7.0f, -fwdY * 3.5f, 3.5f * fwdX,
                                 7.0f, -0.4f, 1.4f, this, (void*)((u32)this + 0x16), pHeadlightShadowTexture,
                                 &shadowPos, 0x91, 0x91, 0x91, 0);
                }

                f32 backOffset = (headLightPos.y + 9.1f) - tailLightPos.y;
                shadowPos.x -= backOffset * fwdX;
                shadowPos.y -= backOffset * fwdY;

                if (m_fGasPedal < 0.0f) {
                    if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_RIGHT) == LIGHT_STATUS_OK &&
                        m_damageManager.GetLightStatus(VEHLIGHT_REAR_LEFT) == LIGHT_STATUS_OK) {
                        FUN_0038aa58(-fwdX * 2.0f, -fwdY * 2.0f, fwdY * 1.5f, -fwdX * 1.5f,
                                     4.0f, -0.5f, 1.5f, this, (void*)((u32)this + 0x19), pHeadlightShadowTexture,
                                     &shadowPos, 0x16, 0x16, 0x16, 1);
                    } else if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_RIGHT) == LIGHT_STATUS_OK) {
                        FUN_0038aa58(-fwdX * 2.0f, -fwdY * 2.0f, fwdY * 1.5f, -fwdX * 1.5f,
                                     4.0f, 9.9f, 1.5f, this, (void*)((u32)this + 0x19), pHeadlightShadowTexture,
                                     &shadowPos, 0x16, 0x16, 0x16, 0);
                    } else if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_LEFT) == LIGHT_STATUS_OK) {
                        FUN_0038aa58(-fwdX * 2.0f, -fwdY * 2.0f, fwdY * 1.5f, -fwdX * 1.5f,
                                     4.0f, -0.5f, 1.5f, this, (void*)((u32)this + 0x19), pHeadlightShadowTexture,
                                     &shadowPos, 0x16, 0x16, 0x16, 0);
                    }
                } else {
                    if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_RIGHT) == LIGHT_STATUS_OK &&
                        m_damageManager.GetLightStatus(VEHLIGHT_REAR_LEFT) == LIGHT_STATUS_OK) {
                        FUN_0038aa58(-fwdX * 2.0f, -fwdY * 2.0f, fwdY * 1.5f, -fwdX * 1.5f,
                                     4.0f, -0.5f, 1.5f, this, (void*)((u32)this + 0x19), pHeadlightShadowTexture,
                                     &shadowPos, 0x28, 0, 0, 1);
                    } else if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_RIGHT) == LIGHT_STATUS_OK) {
                        FUN_0038aa58(-fwdX * 2.0f, -fwdY * 2.0f, fwdY * 1.5f, -fwdX * 1.5f,
                                     4.0f, 9.9f, 1.5f, this, (void*)((u32)this + 0x19), pHeadlightShadowTexture,
                                     &shadowPos, 0x28, 0, 0, 0);
                    } else if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_LEFT) == LIGHT_STATUS_OK) {
                        FUN_0038aa58(-fwdX * 2.0f, -fwdY * 2.0f, fwdY * 1.5f, -fwdX * 1.5f,
                                     4.0f, -0.5f, 1.5f, this, (void*)((u32)this + 0x19), pHeadlightShadowTexture,
                                     &shadowPos, 0x28, 0, 0, 0);
                    }
                }
            }

            if (!alarmOff) {
                if (FindPlayerPed() != 0) {
                    CEntity* playerPed = FindPlayerPed();
                    f32 dx = m_matrix.pos.x - playerPed->m_matrix.pos.x;
                    f32 dy = m_matrix.pos.y - playerPed->m_matrix.pos.y;
                    f32 dz = m_matrix.pos.z - playerPed->m_matrix.pos.z;
                    if (dx * dx + dy * dy + dz * dz >= 576.0f) {
                        goto afterLights;
                    }
                }

                if (m_damageManager.GetLightStatus(VEHLIGHT_FRONT_LEFT) == LIGHT_STATUS_OK ||
                    m_damageManager.GetLightStatus(VEHLIGHT_FRONT_RIGHT) == LIGHT_STATUS_OK) {
                    CVectorPad pos = GetPosition();
                    CVectorPad dir = GetForward();
                    f32 speedSq2D = m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                                    m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y;
                    if (speedSq2D < 0.20249999f) {
                        CPointLights_AddLight(20.0f, 1.0f, 1.0f, 1.0f, CPointLights::LIGHT_DIRECTIONAL,
                                     &pos, &dir, CPointLights::FOG_NORMAL, 0);
                    } else {
                        CPointLights_AddLight(20.0f, 1.0f, 1.0f, 1.0f, CPointLights::LIGHT_DIRECTIONAL,
                                     &pos, &dir, CPointLights::FOG_NONE, 0);
                    }
                }

                CVectorPad tailPointPos = GetPosition() - GetForward() * 4.0f;
                if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_LEFT) == LIGHT_STATUS_OK ||
                    m_damageManager.GetLightStatus(VEHLIGHT_REAR_RIGHT) == LIGHT_STATUS_OK) {
                    CVectorPad zeroDir(0.0f, 0.0f, 0.0f);
                    if (m_fBrakePedal > 0.0f) {
                        CPointLights_AddLight(10.0f, 1.0f, 0.0f, 0.0f, CPointLights::LIGHT_POINT,
                                     &tailPointPos, &zeroDir, CPointLights::FOG_NONE, 0);
                    } else {
                        CPointLights_AddLight(7.0f, 0.6f, 0.0f, 0.0f, CPointLights::LIGHT_POINT,
                                     &tailPointPos, &zeroDir, CPointLights::FOG_NONE, 0);
                    }
                }
            }
        } else if (m_nEntityStatus != STATUS_ABANDONED &&
                   m_nEntityStatus != STATUS_WRECKED &&
                   !m_bGarageTurnedLightsOff && !playerRemote) {
            CVehicleModelInfo* tailMi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
            CVectorPad tailLightPos = tailMi->m_positions[1];
            CVectorPad lightR = m_matrix * tailLightPos;
            CVectorPad lightL = lightR - GetRight() * (2.0f * tailLightPos.x);

            if (m_fBrakePedal > 0.0f || m_fGasPedal < 0.0f) {
                CVectorPad lookVector = m_matrix.pos - camera.m_matrix.pos;
                lookVector.Normalise();
                f32 behindness = DotProduct(lookVector, GetForward());
                if (behindness > 0.0f) {
                    if (m_fGasPedal < 0.0f) {
                        if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_LEFT) == LIGHT_STATUS_OK) {
                            CCoronas_RegisterCorona((u32)this + 0xE, 0x78, 0x78, 0x78, 0xFF, lightL, 1.2f,
                                         camera.LODDistMultiplier * 50.0f, CCoronas::TYPE_STAR,
                                         CCoronas::FLARE_NONE, CCoronas::REFLECTION_ON,
                                         CCoronas::LOSCHECK_OFF, CCoronas::STREAK_ON, 0.0f,
                                         0, 1.5f, NULL);
                        }
                        if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_RIGHT) == LIGHT_STATUS_OK) {
                            CCoronas_RegisterCorona((u32)this + 0xF, 0x78, 0x78, 0x78, 0xFF, lightR, 1.2f,
                                         camera.LODDistMultiplier * 50.0f, CCoronas::TYPE_STAR,
                                         CCoronas::FLARE_NONE, CCoronas::REFLECTION_ON,
                                         CCoronas::LOSCHECK_OFF, CCoronas::STREAK_ON, 0.0f,
                                         0, 1.5f, NULL);
                        }
                    } else {
                        if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_LEFT) == LIGHT_STATUS_OK) {
                            CCoronas_RegisterCorona((u32)this + 0xE, 0x78, 0, 0, 0xFF, lightL, 1.2f,
                                         camera.LODDistMultiplier * 50.0f, CCoronas::TYPE_STAR,
                                         CCoronas::FLARE_NONE, CCoronas::REFLECTION_ON,
                                         CCoronas::LOSCHECK_OFF, CCoronas::STREAK_ON, 0.0f,
                                         0, 1.5f, NULL);
                        }
                        if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_RIGHT) == LIGHT_STATUS_OK) {
                            CCoronas_RegisterCorona((u32)this + 0xF, 0x78, 0, 0, 0xFF, lightR, 1.2f,
                                         camera.LODDistMultiplier * 50.0f, CCoronas::TYPE_STAR,
                                         CCoronas::FLARE_NONE, CCoronas::REFLECTION_ON,
                                         CCoronas::LOSCHECK_OFF, CCoronas::STREAK_ON, 0.0f,
                                         0, 1.5f, NULL);
                        }
                    }

                    if (m_fGasPedal < 0.0f) {
                        if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_LEFT) == LIGHT_STATUS_OK) {
                            CVectorPad up = GetUp();
                            CVectorPad right = GetRight();
                            CVectorPad forward = GetForward();
                            CBrightLights_RegisterOne(&lightL, &up, &right, &forward,
                                         (u8)(((tHandlingData*)m_pHandlingData)->m_nRearLights + 4), 0, 0, 0);
                        }
                        if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_RIGHT) == LIGHT_STATUS_OK) {
                            CVectorPad up = GetUp();
                            CVectorPad right = GetRight();
                            CVectorPad forward = GetForward();
                            CBrightLights_RegisterOne(&lightR, &up, &right, &forward,
                                         (u8)(((tHandlingData*)m_pHandlingData)->m_nRearLights + 4), 0, 0, 0);
                        }
                    } else {
                        if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_LEFT) == LIGHT_STATUS_OK) {
                            CVectorPad up = GetUp();
                            CVectorPad right = GetRight();
                            CVectorPad forward = GetForward();
                            CBrightLights_RegisterOne(&lightL, &up, &right, &forward,
                                         (u8)(((tHandlingData*)m_pHandlingData)->m_nRearLights + 8), 0, 0, 0);
                        }
                        if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_RIGHT) == LIGHT_STATUS_OK) {
                            CVectorPad up = GetUp();
                            CVectorPad right = GetRight();
                            CVectorPad forward = GetForward();
                            CBrightLights_RegisterOne(&lightR, &up, &right, &forward,
                                         (u8)(((tHandlingData*)m_pHandlingData)->m_nRearLights + 8), 0, 0, 0);
                        }
                    }
                } else {
                    if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_LEFT) == LIGHT_STATUS_OK) {
                        CCoronas_RemoveCorona((u32)this + 0xE, lightL, camera.LODDistMultiplier * 50.0f, 0.0f);
                    }
                    if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_RIGHT) == LIGHT_STATUS_OK) {
                        CCoronas_RemoveCorona((u32)this + 0xF, lightR, camera.LODDistMultiplier * 50.0f, 0.0f);
                    }
                }
            } else {
                if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_LEFT) == LIGHT_STATUS_OK) {
                    CCoronas_RemoveCorona((u32)this + 0xE, lightL, TheCamera_LODDistMultiplier * 50.0f, 0.0f);
                }
                if (m_damageManager.GetLightStatus(VEHLIGHT_REAR_RIGHT) == LIGHT_STATUS_OK) {
                    CCoronas_RemoveCorona((u32)this + 0xF, lightR, TheCamera_LODDistMultiplier * 50.0f, 0.0f);
                }
            }
        }
    }

afterLights:
    if ((((tHandlingData*)m_pHandlingData)->m_nModelFlags & 0x2000000) == 0) {
        if (m_nModelIndex == -0x3d8) {
            CVehicle_UpdateVisualDamage(this, 4);
        } else {
            CVehicle_UpdateVisualDamage(this, 0);
        }
    } else {
        CVehicle_UpdateVisualDamage(this, 2);
    }

    if ((((tHandlingData*)m_pHandlingData)->m_nModelFlags & 0x2000000) != 0 &&
        m_aWheelSkidUnk[1] > 0.112500004f && m_matrix.pos.z < 30.0f) {
        s32 foundGround = 0;
        f32 waterZ = -1000.0f;
        f32 groundZ = CWorld_FindGroundZFor3DCoord(m_matrix.pos.x, m_matrix.pos.y, m_matrix.pos.z, &foundGround);
        if (FUN_0026ee50(m_matrix.pos.x, m_matrix.pos.y, m_matrix.pos.z, &waterZ, 0) == 0) {
            waterZ = 0.0f;
        }
        if (groundZ < waterZ) {
            groundZ = waterZ;
        }
        f32 dustRate = 16.0f - CTimer::GetTimeStep() * 4.0f;
        if (dustRate < 2.0f) {
            dustRate = 2.0f;
        }
        f32 count = ceilf((f32)(s32)dustRate *
                                 (m_aWheelSkidUnk[1] - 0.112500004f) * 9.302326f);
        f32 radius = 10.0f;
        if (m_nModelIndex == -0x3cb || m_nModelIndex == -0x3cc) {
            radius = 3.0f;
        }
        if (m_matrix.pos.z - groundZ < radius) {
            HeliDustGenerate(radius - (m_matrix.pos.z - groundZ), groundZ, this, (u32)(s32)count);
        }
    }

    if (m_nModelIndex == 0xF6) {
        if (m_aCarNodes[CAR_BONNET] != NULL) {
            mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_BONNET] + 0x10));
            pos = mat.m_matrix.GetPosition();
            mat.m_matrix.SetRotateZ(m_fUnk7DC);
            mat.m_matrix.Translate(pos);
            mat.UpdateRW();
        }
    }

    u32 hoverParticleCol = 0x20FFFFFF;
    CVehicleModelInfo* wheelMi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);

    // Rear right wheel.
    mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_WHEEL_RB] + 0x10));
    pos = mat.m_matrix.GetPosition();
    pos.z = m_aWheelPosition[3];
    if (CDamageManager_GetWheelStatus(&m_damageManager, 3) == WHEEL_STATUS_BURST) {
        mat.m_matrix.SetRotate(m_aWheelRotation[3], 0.0f,
                               0.3f * GameSin(m_aWheelRotation[3]));
    } else {
        mat.m_matrix.SetRotateX(m_aWheelRotation[3]);
    }
    if (m_nEntityStatus == STATUS_PLAYER) {
        if (D_0048A16C != 0 && m_aWheelSuspHeightsPrev[3] < 1.0f &&
            m_aWheelColPoints[3].m_nSurfaceTypeB == SURFACE_WATER) {
            mat.m_matrix.RotateY(-HALF_PI);
            if ((CTimer::GetFrameCounter() + 3) & 1) {
                CVectorPad vel = m_vecFrictionMoveSpeed * 0.5f + GetRight() * 0.1f;
                CParticle_AddParticleColor(0.4f, 0x1F, &m_aWheelColPoints[3].m_vecPosition, &vel, 0,
                             &hoverParticleCol, 0, 0, 0, 0);
            } else {
                CVectorPad vel = m_vecFrictionMoveSpeed * 0.3f + GetRight() * 0.15f +
                                 CVectorPad(0.0f, 0.0f, 0.1f);
                s32 rot = (s32)(FUN_004080b8() * 10.0f);
                s32 ang = (s32)(FUN_004080b8() * 90.0f);
                CParticle_AddParticleColor(0.15f, 0x2C, &m_aWheelColPoints[3].m_vecPosition, &vel, 0,
                             &hoverParticleCol, rot, ang, 1, 0);
            }
        } else {
            f32 groundOffset = m_aWheelPosition[3] + m_fHeightAboveRoad -
                               0.5f * wheelMi->m_wheelScale;
            if (m_nModelIndex == -0x3e2) {
                groundOffset *= 0.6f;
            }
            mat.m_matrix.RotateY(Asin(ClampF(-groundOffset, -1.0f, 1.0f)));
        }
    }
    if ((((tHandlingData*)m_pHandlingData)->m_nHandlingFlags & 0x4000) == 0) {
        mat.m_matrix.Scale(wheelMi->m_wheelScale);
    } else {
        mat.m_matrix.Scale(1.15f * wheelMi->m_wheelScale, wheelMi->m_wheelScale,
                           wheelMi->m_wheelScale);
    }
    mat.m_matrix.Translate(pos);
    mat.UpdateRW();

    // Rear left wheel.
    mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_WHEEL_LB] + 0x10));
    pos = mat.m_matrix.GetPosition();
    pos.z = m_aWheelPosition[1];
    if (CDamageManager_GetWheelStatus(&m_damageManager, 1) == WHEEL_STATUS_BURST) {
        f32 rot = -m_aWheelRotation[1];
        mat.m_matrix.SetRotate(rot, 0.0f, PI + 0.3f * GameSin(rot));
    } else {
        mat.m_matrix.SetRotate(-m_aWheelRotation[1], 0.0f, PI);
    }
    if (m_nEntityStatus == STATUS_PLAYER) {
        if (D_0048A16C != 0 && m_aWheelSuspHeightsPrev[1] < 1.0f &&
            m_aWheelColPoints[1].m_nSurfaceTypeB == SURFACE_WATER) {
            mat.m_matrix.RotateY(HALF_PI);
            if ((CTimer::GetFrameCounter() + 1) & 1) {
                CVectorPad vel = m_vecFrictionMoveSpeed * 0.5f - GetRight() * 0.1f;
                CParticle_AddParticleColor(0.4f, 0x1F, &m_aWheelColPoints[1].m_vecPosition, &vel, 0,
                             &hoverParticleCol, 0, 0, 0, 0);
            } else {
                CVectorPad vel = m_vecFrictionMoveSpeed * 0.3f - GetRight() * 0.15f +
                                 CVectorPad(0.0f, 0.0f, 0.1f);
                s32 rot = (s32)(FUN_004080b8() * 10.0f);
                s32 ang = (s32)(FUN_004080b8() * 90.0f);
                CParticle_AddParticleColor(0.15f, 0x2C, &m_aWheelColPoints[1].m_vecPosition, &vel, 0,
                             &hoverParticleCol, rot, ang, 1, 0);
            }
        } else {
            f32 groundOffset = m_aWheelPosition[1] + m_fHeightAboveRoad -
                               0.5f * wheelMi->m_wheelScale;
            if (m_nModelIndex == -0x3e2) {
                groundOffset *= 0.6f;
            }
            mat.m_matrix.RotateY(Asin(ClampF(groundOffset, -1.0f, 1.0f)));
        }
    }
    if ((((tHandlingData*)m_pHandlingData)->m_nHandlingFlags & 0x4000) == 0) {
        mat.m_matrix.Scale(wheelMi->m_wheelScale);
    } else {
        mat.m_matrix.Scale(1.15f * wheelMi->m_wheelScale, wheelMi->m_wheelScale,
                           wheelMi->m_wheelScale);
    }
    mat.m_matrix.Translate(pos);
    mat.UpdateRW();

    // Mid right wheel.
    if (m_aCarNodes[CAR_WHEEL_RM] != NULL) {
        mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_WHEEL_RM] + 0x10));
        pos = mat.m_matrix.GetPosition();
        pos.z = m_aWheelPosition[3];
        if (CDamageManager_GetWheelStatus(&m_damageManager, 3) == WHEEL_STATUS_BURST) {
            mat.m_matrix.SetRotate(m_aWheelRotation[3], 0.0f,
                                   0.3f * GameSin(m_aWheelRotation[3]));
        } else {
            mat.m_matrix.SetRotateX(m_aWheelRotation[3]);
        }
        if (m_nEntityStatus == STATUS_PLAYER) {
            if (D_0048A16C != 0 && m_aWheelSuspHeightsPrev[3] < 1.0f &&
                m_aWheelColPoints[3].m_nSurfaceTypeB == SURFACE_WATER) {
                mat.m_matrix.RotateY(-HALF_PI);
            } else {
                f32 groundOffset = m_aWheelPosition[3] + m_fHeightAboveRoad -
                                   0.5f * wheelMi->m_wheelScale;
                if (m_nModelIndex == -0x3e2) {
                    groundOffset *= 0.6f;
                }
                mat.m_matrix.RotateY(Asin(ClampF(-groundOffset, -1.0f, 1.0f)));
            }
        }
        if ((((tHandlingData*)m_pHandlingData)->m_nHandlingFlags & 0x4000) == 0) {
            mat.m_matrix.Scale(wheelMi->m_wheelScale);
        } else {
            mat.m_matrix.Scale(1.15f * wheelMi->m_wheelScale, wheelMi->m_wheelScale,
                               wheelMi->m_wheelScale);
        }
        mat.m_matrix.Translate(pos);
        mat.UpdateRW();
    }

    // Mid left wheel.
    if (m_aCarNodes[CAR_WHEEL_LM] != NULL) {
        mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_WHEEL_LM] + 0x10));
        pos = mat.m_matrix.GetPosition();
        pos.z = m_aWheelPosition[1];
        if (CDamageManager_GetWheelStatus(&m_damageManager, 1) == WHEEL_STATUS_BURST) {
            f32 rot = -m_aWheelRotation[1];
            mat.m_matrix.SetRotate(rot, 0.0f, PI + 0.3f * GameSin(rot));
        } else {
            mat.m_matrix.SetRotate(-m_aWheelRotation[1], 0.0f, PI);
        }
        if (m_nEntityStatus == STATUS_PLAYER) {
            if (D_0048A16C != 0 && m_aWheelSuspHeightsPrev[1] < 1.0f &&
                m_aWheelColPoints[1].m_nSurfaceTypeB == SURFACE_WATER) {
                mat.m_matrix.RotateY(HALF_PI);
            } else {
                f32 groundOffset = m_aWheelPosition[1] + m_fHeightAboveRoad -
                                   0.5f * wheelMi->m_wheelScale;
                if (m_nModelIndex == -0x3e2) {
                    groundOffset *= 0.6f;
                }
                mat.m_matrix.RotateY(Asin(ClampF(groundOffset, -1.0f, 1.0f)));
            }
        }
        if ((((tHandlingData*)m_pHandlingData)->m_nHandlingFlags & 0x4000) == 0) {
            mat.m_matrix.Scale(wheelMi->m_wheelScale);
        } else {
            mat.m_matrix.Scale(1.15f * wheelMi->m_wheelScale, wheelMi->m_wheelScale,
                               wheelMi->m_wheelScale);
        }
        mat.m_matrix.Translate(pos);
        mat.UpdateRW();
    }

    if ((((tHandlingData*)m_pHandlingData)->m_nModelFlags & 0x4000000) == 0) {
        if (m_nModelIndex == 0xF6) {
            mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_WHEEL_RF] + 0x10));
            pos = mat.m_matrix.GetPosition();
            pos.z = m_aWheelPosition[2];
            mat.m_matrix.SetRotate(m_aWheelRotation[2], 0.0f, 0.0f);
            mat.m_matrix.Scale(wheelMi->m_wheelScale);
            mat.m_matrix.Translate(pos);
            mat.UpdateRW();

            mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_WHEEL_LF] + 0x10));
            pos = mat.m_matrix.GetPosition();
            pos.z = m_aWheelPosition[0];
            mat.m_matrix.SetRotate(-m_aWheelRotation[0], 0.0f, PI);
            mat.m_matrix.Scale(wheelMi->m_wheelScale);
            mat.m_matrix.Translate(pos);
            mat.UpdateRW();
        } else if ((((tHandlingData*)m_pHandlingData)->m_nModelFlags & 0x2000000) != 0) {
            if (m_aCarNodes[CAR_BONNET] != NULL) {
                mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_BONNET] + 0x10));
                pos = mat.m_matrix.GetPosition();
                mat.m_matrix.SetRotateZ(m_aWheelRotation[1]);
                mat.m_matrix.Translate(pos);
                mat.UpdateRW();
            }
            if (m_aCarNodes[CAR_WINDSCREEN] != NULL) {
                mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_WINDSCREEN] + 0x10));
                pos = mat.m_matrix.GetPosition();
                mat.m_matrix.SetRotateZ(-m_aWheelRotation[1]);
                mat.m_matrix.Translate(pos);
                mat.UpdateRW();
            }
            if (m_aCarNodes[CAR_BOOT] != NULL) {
                mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_BOOT] + 0x10));
                pos = mat.m_matrix.GetPosition();
                mat.m_matrix.SetRotateX(m_aWheelRotation[3]);
                mat.m_matrix.Translate(pos);
                mat.UpdateRW();
            }
            if (m_aCarNodes[CAR_BUMP_REAR] != NULL) {
                mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_BUMP_REAR] + 0x10));
                pos = mat.m_matrix.GetPosition();
                mat.m_matrix.SetRotateX(-m_aWheelRotation[3]);
                mat.m_matrix.Translate(pos);
                mat.UpdateRW();
            }
        } else {
            // Front right wheel.
            mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_WHEEL_RF] + 0x10));
            pos = mat.m_matrix.GetPosition();
            pos.z = m_aWheelPosition[2];
            f32 steerRight = m_fSteerAngle;
            if (steerRight > 0.0f) {
                steerRight *= 0.6f;
            }
            if (CDamageManager_GetWheelStatus(&m_damageManager, 2) == WHEEL_STATUS_BURST) {
                mat.m_matrix.SetRotate(m_aWheelRotation[2], 0.0f,
                                       steerRight + 0.3f * GameSin(m_aWheelRotation[2]));
            } else {
                mat.m_matrix.SetRotate(m_aWheelRotation[2], 0.0f, steerRight);
            }
            if (m_nEntityStatus == STATUS_PLAYER) {
                if (D_0048A16C != 0 && m_aWheelSuspHeightsPrev[2] < 1.0f &&
                    m_aWheelColPoints[2].m_nSurfaceTypeB == SURFACE_WATER) {
                    mat.m_matrix.RotateY(-HALF_PI);
                    if ((CTimer::GetFrameCounter() + 2) & 1) {
                        CVectorPad vel = m_vecFrictionMoveSpeed * 0.5f + GetRight() * 0.1f;
                        CParticle_AddParticleColor(0.4f, 0x1F, &m_aWheelColPoints[2].m_vecPosition, &vel, 0,
                                     &hoverParticleCol, 0, 0, 0, 0);
                    } else {
                        CVectorPad vel = m_vecFrictionMoveSpeed * 0.3f + GetRight() * 0.15f +
                                         CVectorPad(0.0f, 0.0f, 0.1f);
                        s32 rot = (s32)(FUN_004080b8() * 10.0f);
                        s32 ang = (s32)(FUN_004080b8() * 90.0f);
                        CParticle_AddParticleColor(0.15f, 0x2C, &m_aWheelColPoints[2].m_vecPosition, &vel, 0,
                                     &hoverParticleCol, rot, ang, 1, 0);
                    }
                } else {
                    f32 groundOffset = m_aWheelPosition[2] + m_fHeightAboveRoad -
                                       0.5f * wheelMi->m_wheelScale;
                    if (m_nModelIndex == -0x3e2) {
                        groundOffset *= 0.6f;
                    }
                    mat.m_matrix.RotateY(Asin(ClampF(-groundOffset, -1.0f, 1.0f)));
                }
            }
            if ((((tHandlingData*)m_pHandlingData)->m_nHandlingFlags & 0x200) == 0) {
                mat.m_matrix.Scale(wheelMi->m_wheelScale);
            } else {
                mat.m_matrix.Scale(0.7f * wheelMi->m_wheelScale, wheelMi->m_wheelScale,
                                   wheelMi->m_wheelScale);
            }
            mat.m_matrix.Translate(pos);
            mat.UpdateRW();

            // Front left wheel.
            mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_WHEEL_LF] + 0x10));
            pos = mat.m_matrix.GetPosition();
            pos.z = m_aWheelPosition[0];
            f32 steerLeft = m_fSteerAngle;
            if (steerLeft < 0.0f) {
                steerLeft *= 0.6f;
            }
            if (CDamageManager_GetWheelStatus(&m_damageManager, 0) == WHEEL_STATUS_BURST) {
                f32 rot = -m_aWheelRotation[0];
                mat.m_matrix.SetRotate(rot, 0.0f,
                                       PI + steerLeft + 0.3f * GameSin(rot));
            } else {
                mat.m_matrix.SetRotate(-m_aWheelRotation[0], 0.0f, PI + steerLeft);
            }
            if (m_nEntityStatus == STATUS_PLAYER) {
                if (D_0048A16C != 0 && m_aWheelSuspHeightsPrev[0] < 1.0f &&
                    m_aWheelColPoints[0].m_nSurfaceTypeB == SURFACE_WATER) {
                    mat.m_matrix.RotateY(HALF_PI);
                    if ((CTimer::GetFrameCounter() + 0) & 1) {
                        CVectorPad vel = m_vecFrictionMoveSpeed * 0.5f - GetRight() * 0.1f;
                        CParticle_AddParticleColor(0.4f, 0x1F, &m_aWheelColPoints[0].m_vecPosition, &vel, 0,
                                     &hoverParticleCol, 0, 0, 0, 0);
                    } else {
                        CVectorPad vel = m_vecFrictionMoveSpeed * 0.3f - GetRight() * 0.15f +
                                         CVectorPad(0.0f, 0.0f, 0.1f);
                        s32 rot = (s32)(FUN_004080b8() * 10.0f);
                        s32 ang = (s32)(FUN_004080b8() * 90.0f);
                        CParticle_AddParticleColor(0.15f, 0x2C, &m_aWheelColPoints[0].m_vecPosition, &vel, 0,
                                     &hoverParticleCol, rot, ang, 1, 0);
                    }
                } else {
                    f32 groundOffset = m_aWheelPosition[0] + m_fHeightAboveRoad -
                                       0.5f * wheelMi->m_wheelScale;
                    if (m_nModelIndex == -0x3e2) {
                        groundOffset *= 0.6f;
                    }
                    mat.m_matrix.RotateY(Asin(ClampF(groundOffset, -1.0f, 1.0f)));
                }
            }
            if ((((tHandlingData*)m_pHandlingData)->m_nHandlingFlags & 0x200) == 0) {
                mat.m_matrix.Scale(wheelMi->m_wheelScale);
            } else {
                mat.m_matrix.Scale(0.7f * wheelMi->m_wheelScale, wheelMi->m_wheelScale,
                                   wheelMi->m_wheelScale);
            }
            mat.m_matrix.Translate(pos);
            mat.UpdateRW();
        }
    } else {
        // Plane-style front wheel, propeller and rudder.
        mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_WHEEL_RF] + 0x10));
        pos = mat.m_matrix.GetPosition();
        pos.z = m_aWheelPosition[2];
        if (CDamageManager_GetWheelStatus(&m_damageManager, 2) == WHEEL_STATUS_BURST) {
            mat.m_matrix.SetRotate(m_aWheelRotation[2], 0.0f,
                                   m_fSteerAngle + 0.3f * GameSin(m_aWheelRotation[2]));
        } else {
            mat.m_matrix.SetRotate(m_aWheelRotation[2], 0.0f, m_fSteerAngle);
        }
        mat.m_matrix.Scale(wheelMi->m_wheelScale);
        mat.m_matrix.Translate(pos);
        mat.UpdateRW();

        if (m_aCarNodes[CAR_WINDSCREEN] != NULL) {
            mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_WINDSCREEN] + 0x10));
            pos = mat.m_matrix.GetPosition();
            mat.m_matrix.SetRotateY(m_fPropellerRotation);
            mat.m_matrix.Translate(pos);
            mat.UpdateRW();

            if (m_fGasPedal == 0.0f) {
                m_fPropellerRotation += 0.2325926f;
            } else {
                m_fPropellerRotation += 0.48307696f;
            }
            if (m_fPropellerRotation > 6.28f) {
                m_fPropellerRotation -= 6.28f;
            }
        }

        if (m_damageManager.GetDoorStatus(DOOR_BOOT) != DOOR_STATUS_MISSING &&
            m_aCarNodes[CAR_BOOT] != NULL) {
            f32 sinSteer = GameSin(m_fSteerAngle);
            mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_BOOT] + 0x10));
            pos = mat.m_matrix.GetPosition();
            mat.m_matrix.SetRotate(0.0f, 0.0f, -m_fSteerAngle);
            mat.m_matrix.Rotate(0.0f, sinSteer * 0.38397247f, 0.0f);
            mat.m_matrix.Translate(pos);
            mat.UpdateRW();
        }
    }

    if (m_nModelIndex == -0x3df || m_nModelIndex == -0x3c7) {
        if (m_nEntityStatus == STATUS_PLAYER && m_aCarNodes[CAR_WING_LR] != NULL) {
            f32 rotation = 0.0f;
            if (m_nModelIndex == -0x3c7) {
                if (m_fPropellerRotation > TWO_PI) {
                    m_fPropellerRotation -= TWO_PI;
                }
            }
            if (Abs(m_fGasPedal) > 0.0f) {
                if (m_nModelIndex == -0x3c7) {
                    rotation = m_fPropellerRotation + CTimer::GetTimeStep() * 0.2f;
                    m_fPropellerRotation = rotation;
                } else if (m_fPropellerRotation < 1.3f) {
                    rotation = m_fPropellerRotation + CTimer::GetTimeStep() * 0.1f;
                    if (rotation > 1.3f) {
                        rotation = 1.3f;
                    }
                    m_fPropellerRotation = rotation;
                } else {
                    f32 wave = GameSin(
                        (f32)((s32)CTimer::GetTimeInMilliseconds() % 10000) * 0.014285714f);
                    rotation = m_fPropellerRotation + wave * 0.13f;
                }
            } else if (m_nModelIndex == -0x3c7) {
                rotation = m_fPropellerRotation + CTimer::GetTimeStep() * 0.1f;
                m_fPropellerRotation = rotation;
            } else if (m_fPropellerRotation > 0.0f) {
                rotation = m_fPropellerRotation - CTimer::GetTimeStep() * 0.05f;
                if (rotation < 0.0f) {
                    rotation = 0.0f;
                }
                m_fPropellerRotation = rotation;
            }

            mat.Attach((CMatrix*)((u8*)m_aCarNodes[CAR_WING_LR] + 0x10));
            pos = mat.m_matrix.GetPosition();
            if (m_nModelIndex == -0x3c7) {
                mat.m_matrix.SetRotateY(rotation);
            } else {
                mat.m_matrix.SetRotateX(rotation);
            }
            mat.m_matrix.Translate(pos);
            mat.UpdateRW();
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00141fe8);
#endif

#ifdef NON_MATCHING
static inline void SetRotorNodeAlpha(CAutomobile* self, void* node, s32 alpha) {
    void* atomic = NULL;
    if (node != NULL) {
        RwFrameForAllObjects(node, (void*)GetFirstVisibleAtomicCallback, (u32)&atomic);
        if (atomic != NULL) {
            CVehicle_SetAtomicFlagCB(self, atomic, alpha);
        }
    }
}

static inline void RenderCarNodeAtomic(void* node) {
    u8* atomic = (u8*)GetFirstObject(node);
    void (*renderFn)(void*) = *(void (**)(void*))(atomic + 0x24);
    if (renderFn != NULL && renderFn != (void (*)(void*))0xAAAAAAAA) {
        renderFn(atomic);
    } else {
        AtomicDefaultRenderCallBack(atomic);
    }
}

// Logic-verified against SLUS_215.90
void CAutomobile::Render(void) {
    CVehicleModelInfo* mi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    m_nSetPieceExtendedRangeTime = m_snTimeInMilliseconds + 3000;
    mi->SetVehicleColour(&m_aColIndices1[0], &m_aColIndices2[0]);

    if (IsRealHeli()) {
        f32 rotorNorm = m_aWheelSkidUnk[1];
        f32 rotorAlphaF = (rotorNorm > 0.0f ? rotorNorm : 0.0f) * 7.727273f;
        if (rotorAlphaF > 1.5f) {
            rotorAlphaF = 1.5f;
        }
        s32 rotorAlpha = (s32)((1.5f - rotorAlphaF) * 255.0f);
        if (rotorAlpha > 255) {
            rotorAlpha = 255;
        }

        f32 blurAlphaF = rotorNorm * 6.818182f - 0.4f;
        s32 blurAlpha = (s32)((blurAlphaF > 0.0f ? blurAlphaF : 0.0f) * 150.0f);
        if (blurAlpha > 150) {
            blurAlpha = 150;
        }

        SetRotorNodeAlpha(this, m_aCarNodes[CAR_BONNET], rotorAlpha);
        SetRotorNodeAlpha(this, m_aCarNodes[CAR_BOOT], rotorAlpha);
        SetRotorNodeAlpha(this, m_aCarNodes[CAR_WINDSCREEN], blurAlpha);
        SetRotorNodeAlpha(this, m_aCarNodes[CAR_BUMP_REAR], blurAlpha);
    }

    if (bWheelsOnlyCheat == 0) {
        CEntity::Render();
    } else {
        RenderCarNodeAtomic(m_aCarNodes[CAR_WHEEL_RF]);
        RenderCarNodeAtomic(m_aCarNodes[CAR_WHEEL_RB]);
        RenderCarNodeAtomic(m_aCarNodes[CAR_WHEEL_LF]);
        RenderCarNodeAtomic(m_aCarNodes[CAR_WHEEL_LB]);
        if (m_aCarNodes[CAR_WHEEL_RM] != NULL) {
            RenderCarNodeAtomic(m_aCarNodes[CAR_WHEEL_RM]);
        }
        if (m_aCarNodes[CAR_WHEEL_LM] != NULL) {
            RenderCarNodeAtomic(m_aCarNodes[CAR_WHEEL_LM]);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_0014c308);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CAutomobile::ProcessEntityCollision(CEntity* ent, CColPoint* colpoints) {
    if (m_nEntityStatus != 2) {
        m_bVehicleColProcessed = 1;
    }

    CColModel* colModel;
    if ((s64)m_nFlags260 < 0) {
        colModel = (CColModel*)(D_004E4920 + (u32)PlayerInFocus * sizeof(CPlayerInfo));
    } else {
        colModel = CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel();
    }

    f32 prevRatios[4];
    for (s32 i = 0; i < 4; i++) {
        prevRatios[i] = m_aWheelSuspHeights[i];
    }

    s32 numWheelCollisions = 0;
    if ((m_nPhysicalFlags & 0x500000000000ULL) != 0 || ent->IsPed() ||
        (m_nModelIndex == -0x3B6 && ent->IsVehicle())) {
        colModel->m_nNumLines = 0;
    }

    s32 numCollisions = CCollision_ProcessColModels(
        this, colModel, ent,
        CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex]->GetColModel(),
        colpoints, m_aWheelColPoints, m_aWheelSuspHeights);

    if (colModel->m_nNumLines == 0) {
        colModel->m_nNumLines = 4;
    } else {
        for (s32 i = 0; i < 4; i++) {
            if (m_aWheelSuspHeights[i] < 1.0f && m_aWheelSuspHeights[i] < prevRatios[i]) {
                numWheelCollisions++;
                if (ent->IsVehicle() || ent->IsObject()) {
                    m_aGroundPhysical[i] = ent;
                    if (ent != NULL) {
                        CEntity_RegisterReference(ent, &m_aGroundPhysical[i]);
                    }
                    m_aGroundOffset[i] = m_aWheelColPoints[i].m_vecPosition - ent->m_matrix.pos;
                }
                m_nSurfaceTouched = m_aWheelColPoints[i].m_nSurfaceTypeB;
                if (ent->IsBuilding()) {
                    m_pCurGroundEntity = ent;
                }
            }
        }
    }

    if (numCollisions > 0 || numWheelCollisions > 0) {
        FUN_0034a930(this, ent);
        if (!ent->IsBuilding()) {
            FUN_0034a930(ent, this);
        }
        if (numCollisions > 0) {
            if (ent->IsBuilding() || (ent->IsObject() && ((CPhysical*)ent)->m_bInfiniteMass)) {
                m_bHasHitWall = 1;
            }
        }
    }

    return numCollisions;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_0014c6a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::ProcessControlInputs(u8 pad) {
    if (this == FindPlayerVehicle() &&
        reinterpret_cast<CPlayerInfo*>(gPlayers)[PlayerInFocus].m_pRemoteVehicle != NULL) {
        return;
    }

    tHandlingData* handling = static_cast<tHandlingData*>(m_pHandlingData);
    f32 speed = DotProduct(m_vecFrictionMoveSpeed, m_matrix.up);
    CPad* pPad = CPad::GetPad(pad);

    if (!pPad->GetExitVehicle() ||
        (m_pDriver != NULL && CPed_GetVehicleAnim(m_pDriver) != NULL &&
         (CPed_GetVehicleAnim(m_pDriver)->m_nAnimId == 0x82 ||
          CPed_GetVehicleAnim(m_pDriver)->m_nAnimId == 0x83))) {
        CVehicle_SetHandbrake(this, CPad::GetPad(pad)->GetHandBrake() != 0);
    } else {
        CVehicle_SetHandbrake(this, 1);
    }

    m_fSteerInput += (-static_cast<f32>(CPad::GetPad(pad)->GetSteeringLeftRight()) * 0.0078125f -
                      m_fSteerInput) * ms_fTimeStep * 0.2f;
    D_00481A4C = 0;
    if (m_fSteerInput < -1.0f) {
        m_fSteerInput = -1.0f;
    }
    if (m_fSteerInput > 1.0f) {
        m_fSteerInput = 1.0f;
    }

    f32 acceleration =
        static_cast<f32>(CPad::GetPad(pad)->GetAccelerate() - CPad::GetPad(pad)->GetBrake()) *
        0.003921569f;
    if (m_nModelIndex == -0x3B6 && acceleration < 0.0f) {
        acceleration *= 0.3f;
    }

    if (Abs(speed) < 0.01f) {
        if (static_cast<f32>(CPad::GetPad(pad)->GetAccelerate()) > 150.0f &&
            static_cast<f32>(CPad::GetPad(pad)->GetBrake()) > 150.0f) {
            m_fGasPedal = static_cast<f32>(CPad::GetPad(pad)->GetAccelerate()) * 0.003921569f;
            m_doingBurnout = 1;
            m_fBrakePedal = static_cast<f32>(CPad::GetPad(pad)->GetBrake()) * 0.003921569f;
        } else {
            m_fGasPedal = acceleration;
            m_fBrakePedal = 0.0f;
        }
    } else if (speed >= 0.0f) {
        if (acceleration >= 0.0f) {
            m_fGasPedal = acceleration;
            m_fBrakePedal = 0.0f;
        } else {
            m_fGasPedal = 0.0f;
            m_fBrakePedal = -acceleration;
        }
    } else {
        if (acceleration >= 0.0f) {
            m_fGasPedal = 0.0f;
            m_fBrakePedal = acceleration;
        } else {
            m_fGasPedal = acceleration;
            m_fBrakePedal = 0.0f;
        }
    }

    if (m_fSteerInput >= 0.0f) {
        D_004DE248 = m_fSteerInput * m_fSteerInput;
    } else {
        D_004DE248 = -m_fSteerInput * m_fSteerInput;
    }
    m_fSteerAngle = D_004DE248 * 0.017453294f * handling->m_fSteeringLock;

    if (m_bComedyControls) {
        u32 rnd = (FUN_00408058() & 0xFFFF) % 10;
        switch (m_nComedyControlState) {
            case 0:
                if (rnd < 2) {
                    m_nComedyControlState = 1;
                } else if (rnd < 4) {
                    m_nComedyControlState = 2;
                }
                break;
            case 1:
                m_fSteerAngle += 0.05f;
                if (rnd < 2) {
                    m_nComedyControlState = 0;
                }
                break;
            case 2:
                m_fSteerAngle -= 0.05f;
                if (rnd < 2) {
                    m_nComedyControlState = 0;
                }
                break;
        }
    } else {
        m_nComedyControlState = 0;
    }

    if (CPad::GetPad(0)->DisablePlayerControls != 0 ||
        CPad::GetPad(0)->bApplyBrakes != 0 ||
        m_bSuperBrake != 0) {
        m_fBrakePedal = 1.0f;
        CVehicle_SetHandbrake(this, 1);
        m_fGasPedal = 0.0f;
        FUN_00237c30(FindPlayerPed());

        f32 spd = m_vecFrictionMoveSpeed.Magnitude();
        if (spd > 0.28f) {
            CVectorPad newSpd = m_vecFrictionMoveSpeed * (0.28f / spd);
            SetFrictionMoveSpeed(newSpd);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_0014ca80);
#endif

INCLUDE_ASM("asm/nonmatchings/automobile", func_0014D008);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::BlowUpCar(CEntity* culprit) {
    if (!m_bCanBeDamaged) {
        return;
    }
    if (m_nEntityStatus == STATUS_WRECKED) {
        return;
    }

    if (culprit == FindPlayerPed() || culprit == (CEntity*)FindPlayerVehicle()) {
        CPlayerInfo* player = &((CPlayerInfo*)gPlayers)[PlayerInFocus];
        player->m_nHavocLevel += 20;
        player->m_fMediaAttention += 10.0f;
        CStats::PropertyDamage += 4000 + (FUN_00408058() & 0xFFFF) % 6000;
    }

    CVectorPad newSpeed;
    newSpeed.x = m_vecFrictionMoveSpeed.x;
    newSpeed.y = m_vecFrictionMoveSpeed.y;
    newSpeed.z = m_vecFrictionMoveSpeed.z + 0.13f;
    newSpeed.pad = m_vecFrictionMoveSpeed.pad;
    ::SetFrictionMoveSpeed(this, &newSpeed);

    m_nEntityStatus = STATUS_WRECKED;
    m_bFlag21 = 1;
    m_nTimeOfDeath = CTimer::GetTimeInMilliseconds();
    m_damageManager.FuckCarCompletely();

    if (m_nModelIndex != -0x3AF && m_vehType != 9) {
        CAutomobile_SetBumperDamage(this, 0xC, 5, 0);
        CAutomobile_SetBumperDamage(this, 0xD, 6, 0);
        CAutomobile_SetDoorDamage(this, 0x12, 0, 0);
        CAutomobile_SetDoorDamage(this, 0x13, 1, 0);
        if (!((tHandlingData*)m_pHandlingData)->m_bNoDoors) {
            CAutomobile_SetDoorDamage(this, 10, 2, 0);
            CAutomobile_SetDoorDamage(this, 8, 3, 0);
            CAutomobile_SetDoorDamage(this, 0xB, 4, 0);
            CAutomobile_SetDoorDamage(this, 9, 5, 0);
        }
        RemoveWheel(CAR_WHEEL_LF);
        RemoveWheel(CAR_WHEEL_RF);
        RemoveWheel(CAR_WHEEL_LB);
        RemoveWheel(CAR_WHEEL_RB);
    }

    m_fHealth = 0.0f;
    m_nBombTimer = 0;
    m_nAutomobileFlags &= 0xFFFFF8FFFFFFFFFFULL;
    CamShake(0.7f, m_matrix.pos.x, m_matrix.pos.y, m_matrix.pos.z, &TheCamera);
    FUN_003e9568(this, culprit, m_matrix.pos);

    u64 oldFlags260 = m_nFlags260;
    m_nFlags268 &= ~(1ULL << 21);
    m_nAutomobileFlags &= ~(1ULL << 43);
    m_nFlags260 = oldFlags260 & ~((1ULL << 44) | (1ULL << 46));
    if (oldFlags260 & (1ULL << 41)) {
        m_nFlags260 &= ~(1ULL << 41);
        CCarCtrl_NumAmbulancesOnDuty--;
    }
    if (m_nFlags260 & (1ULL << 42)) {
        m_nFlags260 &= ~(1ULL << 42);
        CCarCtrl_NumFiretrucksOnDuty--;
    }

    CVehicle_ChangeLawEnforcerState(this, 0);
    CFireManager_StartFireOnEntity(0.8f, gFireManager, this, culprit, 1, 1);
    RegisterCarBlownUpByPlayer(this);

    CVectorPad explosionPos;
    explosionPos.x = 0.0f;
    explosionPos.y = 0.0f;
    explosionPos.z = 0.0f;

    f32 offsetX = FUN_004080b8() * 0.2f + 0.2f;
    bool negateOffset = false;
    if (culprit != NULL) {
        f32 px = m_matrix.pos.x;
        f32 py = m_matrix.pos.y;
        f32 pz = m_matrix.pos.z;
        f32 selfDot = m_matrix.right.x * px + m_matrix.right.y * py + m_matrix.right.z * pz;
        f32 culpritDot = culprit->m_matrix.right.x * px +
                         culprit->m_matrix.right.y * py +
                         culprit->m_matrix.right.z * pz;
        if (culpritDot < selfDot) {
            negateOffset = true;
        } else if (FUN_004080b8() <= 0.5f) {
            negateOffset = true;
        }
    } else if (FUN_004080b8() <= 0.5f) {
        negateOffset = true;
    }
    if (negateOffset) {
        offsetX = -offsetX;
    }

    CVectorPad localOffset;
    localOffset.x = offsetX;
    localOffset.y = -0.2f;
    localOffset.z = -0.03f;
    CVectorPad worldOffset = Multiply3x3(m_matrix, localOffset);
    explosionPos.x = worldOffset.x + m_matrix.pos.x;
    explosionPos.y = worldOffset.y + m_matrix.pos.y;
    explosionPos.z = worldOffset.z + m_matrix.pos.z;

    if (m_nModelIndex == -0x3AF) {
        CExplosion_AddExplosion(this, culprit, 4, &explosionPos, 0, 1, 1, 0);
    } else {
        CExplosion_AddExplosion(this, culprit, 3, &explosionPos, 0, 1, 1, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_0014d070);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::ClearGroundPhysical(CEntity* entity) {
    for (s32 i = 0; i < 4; i++) {
        if (m_aGroundPhysical[i] == entity) {
            m_aGroundPhysical[i] = NULL;
        }
    }
}
#else
extern "C" void func_0014D760(CAutomobile* self, u32 val) {
    for (s32 i = 0; i < 4; i++) {
        if (self->m_aUnk774[i] == val) {
            self->m_aUnk774[i] = 0;
        }
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
bool CAutomobile::SetUpWheelColModel(CColModel* colModel) {
    CVehicleModelInfo* mi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    CColModel* vehColModel = mi->base.GetColModel();

    if (GetVehicleAppearance() == VEHICLE_APPEARANCE_HELI ||
        GetVehicleAppearance() == VEHICLE_APPEARANCE_PLANE) {
        return false;
    }

    colModel->m_boundSphere = vehColModel->m_boundSphere;
    colModel->m_boundBox = vehColModel->m_boundBox;

    f32 wheelRadius = mi->m_wheelScale * 0.5f;
    {
        CAttachedMatrix mat((CMatrix*)((u8*)m_aCarNodes[CAR_WHEEL_LF] + 0x10));
        colModel->m_pSpheres[0].Set(wheelRadius, mat.m_matrix.pos, SURFACE_RUBBER, CAR_PIECE_WHEEL_LF);
    }
    {
        CAttachedMatrix mat((CMatrix*)((u8*)m_aCarNodes[CAR_WHEEL_LB] + 0x10));
        colModel->m_pSpheres[1].Set(wheelRadius, mat.m_matrix.pos, SURFACE_RUBBER, CAR_PIECE_WHEEL_LR);
    }
    {
        CAttachedMatrix mat((CMatrix*)((u8*)m_aCarNodes[CAR_WHEEL_RF] + 0x10));
        colModel->m_pSpheres[2].Set(wheelRadius, mat.m_matrix.pos, SURFACE_RUBBER, CAR_PIECE_WHEEL_RF);
    }
    {
        CAttachedMatrix mat((CMatrix*)((u8*)m_aCarNodes[CAR_WHEEL_RB] + 0x10));
        colModel->m_pSpheres[3].Set(wheelRadius, mat.m_matrix.pos, SURFACE_RUBBER, CAR_PIECE_WHEEL_RR);
    }

    if (m_aCarNodes[CAR_WHEEL_LM] != NULL && m_aCarNodes[CAR_WHEEL_RM] != NULL) {
        {
            CAttachedMatrix mat((CMatrix*)((u8*)m_aCarNodes[CAR_WHEEL_LM] + 0x10));
            colModel->m_pSpheres[4].Set(wheelRadius, mat.m_matrix.pos, SURFACE_RUBBER, CAR_PIECE_WHEEL_LR);
        }
        {
            CAttachedMatrix mat((CMatrix*)((u8*)m_aCarNodes[CAR_WHEEL_RM] + 0x10));
            colModel->m_pSpheres[5].Set(wheelRadius, mat.m_matrix.pos, SURFACE_RUBBER, CAR_PIECE_WHEEL_RR);
        }
        colModel->m_nNumSpheres = 6;
    } else {
        colModel->m_nNumSpheres = 4;
    }

    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_0014d788);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::BurstTyre(u8 wheel, s32 applyForces) {
    if (m_nModelIndex == 0xF6 || m_bTyresDontBurst) {
        return;
    }

    switch (wheel) {
    case 0xD:
        wheel = 0;
        break;
    case 0xF:
        wheel = 1;
        break;
    case 0xE:
        wheel = 2;
        break;
    case 0x10:
        wheel = 3;
        break;
    }

    if (m_damageManager.GetWheelStatus(wheel) == WHEEL_STATUS_OK) {
        m_damageManager.SetWheelStatus(wheel, WHEEL_STATUS_BURST);
        CStats::TyresPopped++;
        DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, 0xF, 0.0f, 1.0f);

        if (m_nEntityStatus == STATUS_SIMPLE) {
            m_nEntityStatus = STATUS_PHYSICS;
            CCarCtrl_SwitchVehicleToRealPhysics(this);
        }

        if (applyForces != 0) {
            CVectorPad force = m_matrix.right *
                (Mul64(-D_00481A5C, D_00481A5C) * m_fMass);
            CPhysical_ApplyMoveForce(force.x, force.y, force.z, this);

            CVectorPad torque = m_matrix.right *
                (Mul64(-D_00481A5C, D_00481A5C) * m_fTurnMass);
            CPhysical_ApplyTurnForce(torque.x, torque.y, torque.z,
                         m_matrix.up.x, m_matrix.up.y, m_matrix.up.z, this);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_0014dd60);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::Fix(void) {
    m_damageManager.ResetDamageStatus();

    tHandlingData* handling = static_cast<tHandlingData*>(m_pHandlingData);
    if (handling->m_bNoDoors) {
        m_damageManager.SetDoorStatus(DOOR_FRONT_LEFT, DOOR_STATUS_MISSING);
        m_damageManager.SetDoorStatus(DOOR_FRONT_RIGHT, DOOR_STATUS_MISSING);
        m_damageManager.SetDoorStatus(DOOR_REAR_LEFT, DOOR_STATUS_MISSING);
        m_damageManager.SetDoorStatus(DOOR_REAR_RIGHT, DOOR_STATUS_MISSING);
    }

    m_bIsDamaged = false;
    RpClumpForAllAtomics(m_pRwObject, (u32)SetAtomicRenderCallback, 2);

    if (m_vehType != 9) {
        for (s32 i = 0; i < 0x11; i++) {
            RwFrame* frame = reinterpret_cast<RwFrame*>(m_aCarNodes[CAR_BUMP_FRONT + i]);
            if (frame != NULL) {
                CAttachedMatrix mat(&frame->modelling);
                mat.m_matrix.SetTranslate(mat.m_matrix.pos);
                mat.UpdateRW();
            }
        }
    }

    m_damageManager.SetWheelStatus(0, WHEEL_STATUS_OK);
    m_damageManager.SetWheelStatus(1, WHEEL_STATUS_OK);
    m_damageManager.SetWheelStatus(2, WHEEL_STATUS_OK);
    m_damageManager.SetWheelStatus(3, WHEEL_STATUS_OK);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_0014df68);
#endif

INCLUDE_ASM("asm/nonmatchings/automobile", func_0014E220);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::SetTaxiLight(bool on) {
    m_bTaxiLight = on;
}
#else
extern "C" void FUN_0014e228(CAutomobile* self, u64 val) {
    *(u64*)((u8*)self + 0x708) = (*(u64*)((u8*)self + 0x708) & ~0x80000000000ULL) | ((val & 1) << 0x2B);
}
#endif

asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/automobile", func_0014E258);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::ProcessHornForTraffic(void) {
    bool slowedDown = AutoPilot.m_bSlowedDownBecauseOfCars || AutoPilot.m_bSlowedDownBecauseOfPeds;
    if (slowedDown && HasCarStoppedBecauseOfLight(this) == 0) {
        ((void (*)(CAutomobile*))((void**)m_vtable)[0xC8 / 4])(this);
    }
}
#else
extern "C" void FUN_0014e370(CAutomobile* self) {
    typedef void (*UnkFn)(CAutomobile*);
    bool call = self->AutoPilot.m_bSlowedDownBecauseOfCars;
    if (!call) {
        call = self->AutoPilot.m_bSlowedDownBecauseOfPeds;
    }
    if (call) {
        if (HasCarStoppedBecauseOfLight(self) == 0) {
            ((UnkFn)(*(void**)(*(u8**)((u8*)self + 0x5C) + 0xC8)))(self);
        }
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::ScanForCrimes(void) {
    if (FindPlayerVehicle() != NULL && FindPlayerVehicle()->m_vehType == 0) {
        CVehicle* playerVehicle = FindPlayerVehicle();
        bool alarmOn = playerVehicle->m_nAlarmState != 0 &&
                       playerVehicle->m_nAlarmState != 0xFFFF &&
                       playerVehicle->m_nEntityStatus != STATUS_WRECKED;
        if (alarmOn) {
            if ((FindPlayerVehicle()->GetPosition() - GetPosition()).MagnitudeSqr() < 400.0f) {
                CPed_SetWantedLevelNoDrop(((CPlayerInfo*)gPlayers)[PlayerInFocus].m_pPed, 1);
            }
        }
    }
}
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_0014e3e0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
bool CAutomobile::IsRoomForPedToLeaveCar(u32 component, CVectorPad* doorOffset) {
    CColPoint colPoint;
    CEntity* hitEntity = NULL;
    colPoint.m_vecPosition.x = 0.0f;
    colPoint.m_vecPosition.y = 0.0f;
    colPoint.m_vecPosition.z = 0.0f;

    CVehicleModelInfo* mi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);

    CVectorPad seatPos;
    switch (component) {
    case CAR_DOOR_RF:
        seatPos = mi->GetFrontSeatPosn();
        break;
    case CAR_DOOR_RR:
        seatPos = mi->m_positions[5]; // CAR_POS_BACKSEAT
        break;
    case CAR_DOOR_LF:
        seatPos = mi->GetFrontSeatPosn();
        seatPos.x = -seatPos.x;
        break;
    case CAR_DOOR_LR:
        seatPos = mi->m_positions[5]; // CAR_POS_BACKSEAT
        seatPos.x = -seatPos.x;
        break;
    }

    seatPos = m_matrix * seatPos;

    CVectorPad doorPos;
    CPed_GetPositionToOpenCarDoor(&doorPos, this, component, 0);
    if (doorOffset != NULL) {
        CVectorPad offset = *doorOffset;
        if ((u32)(component - 8) < 2) {
            offset.x = -offset.x;
        }
        CVectorPad rotatedOffset = Multiply3x3(m_matrix, offset);
        doorPos.x += rotatedOffset.x;
        doorPos.y += rotatedOffset.y;
        doorPos.z += rotatedOffset.z;
    }

    if (m_matrix.at.z < 0.0f) {
        seatPos.z += 0.5f;
        doorPos.z += 0.5f;
    }

    CVectorPad diff;
    diff.x = doorPos.x - seatPos.x;
    diff.y = doorPos.y - seatPos.y;
    diff.z = doorPos.z - seatPos.z;

    doorPos.z += 0.5f;
    f32 length = sqrtf_ee(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    f32 scale = (length + 0.6f) / length;

    CVectorPad pedPos;
    pedPos.x = seatPos.x + diff.x * scale;
    pedPos.y = seatPos.y + diff.y * scale;
    pedPos.z = seatPos.z + diff.z * scale;

    if (CWorld::GetIsLineOfSightClear(&seatPos, &pedPos, 1, 0, 0, 1, 0, 0, 0, 1) == 0) {
        return false;
    }
    if (CWorld_TestSphereAgainstWorld(0.6f, &doorPos, this, 1, 1, 0, 1, 0, 0, 0, 1) != 0) {
        return false;
    }

    s32 hitRoof = CWorld::ProcessVerticalLine(1000.0f, &doorPos, &colPoint, &hitEntity,
                                              1, 0, 0, 1, 0, 0, NULL, 1);
    f32 roofZ = colPoint.m_vecPosition.z;
    if (hitRoof != 0 && doorPos.z < roofZ && roofZ < doorPos.z + 0.6f) {
        return false;
    }

    CVehicleModelInfo* miFlags = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    u32 vehicleFlags = miFlags->m_nVehicleFlags;
    f32 groundZ = 0.0f;
    if ((vehicleFlags & 0x40) == 0) {
        if (m_bIsInWater) {
            CWaterLevel_GetWaterLevel(doorPos.x, doorPos.y, doorPos.z, &groundZ, 0);
        } else {
            if (CWorld::ProcessVerticalLine(-1000.0f, &doorPos, &colPoint, &hitEntity,
                                            1, 0, 0, 1, 0, 0, NULL, 1) == 0) {
                return false;
            }
            groundZ = colPoint.m_vecPosition.z;
        }
    } else {
        if (FUN_0026ee50(doorPos.x, doorPos.y, doorPos.z, &groundZ, 0) == 0) {
            if (CWorld::ProcessVerticalLine(-1000.0f, &doorPos, &colPoint, &hitEntity,
                                            1, 0, 0, 1, 0, 0, NULL, 1) == 0) {
                return false;
            }
            groundZ = colPoint.m_vecPosition.z;
        }
    }

    if (roofZ != 0.0f && groundZ > roofZ) {
        return false;
    }
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_0014e508);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CAutomobile::RcbanditCheckHitWheels(void) {
    s32 xmin = CWorld::GetSectorIndexX(GetPosition().x - 2.0f);
    if (xmin < 0) {
        xmin = 0;
    }
    if (xmin > 49) {
        xmin = 49;
    }
    s32 xmax = CWorld::GetSectorIndexX(GetPosition().x + 2.0f);
    if (xmax < 0) {
        xmax = 0;
    }
    if (xmax > 49) {
        xmax = 49;
    }
    s32 ymin = CWorld::GetSectorIndexY(GetPosition().y - 2.0f);
    if (ymin < 0) {
        ymin = 0;
    }
    if (ymin > 49) {
        ymin = 49;
    }
    s32 ymax = CWorld::GetSectorIndexY(GetPosition().y + 2.0f);
    if (ymax < 0) {
        ymax = 0;
    }
    if (ymax > 49) {
        ymax = 49;
    }

    CWorld::AdvanceCurrentScanCode();

    for (s32 y = ymin; y <= ymax; y++) {
        for (s32 x = xmin; x <= xmax; x++) {
            CSector* s = CWorld::GetSector(x, y);
            if (RcbanditCheck1CarWheels(s->m_vehicles) ||
                RcbanditCheck1CarWheels(s->m_vehiclesOverlap)) {
                return 1;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_0014ec30);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CleanupRcbanditMatW2B(void) __asm__("FUN_0014ee28");
void CleanupRcbanditMatW2B(void) {
    if (D_004DE250.unk48 && D_004DE250.unk40 != NULL) {
        DestroyRwMatrix(D_004DE250.unk40);
    }
}
#else
extern "C" void FUN_0014ee28(void) {
    if (D_004DE250.unk48 && D_004DE250.unk40 != NULL) {
        DestroyRwMatrix(D_004DE250.unk40);
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CAutomobile::RcbanditCheck1CarWheels(CPtrListDoubleLink& list) {
    CColModel* colModel = CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel();

    if (!D_004DE2A0) {
        CAttachedMatrix* matW2B = (CAttachedMatrix*)&D_004DE250;
        D_004DE2A0 = 1;
        matW2B->m_bOwnsAttachedMatrix = 0;
        matW2B->m_pAttachMatrix = NULL;
        FUN_00460530(CleanupRcbanditMatW2B, &D_004DE250);
    }

    for (CPtrNodeDoubleLink* node = list.m_pNode; node != NULL; node = node->pNext) {
        CAutomobile* car = (CAutomobile*)node->pItem;
        if (car == this || car->m_vehType != 0 || car->m_nModelIndex == -0x3AF ||
            (u16)car->m_n54 == ms_nCurrentScanCode) {
            continue;
        }
        car->m_n54 = ms_nCurrentScanCode;

        if (Abs(m_matrix.pos.x - car->m_matrix.pos.x) >= 10.0f ||
            Abs(m_matrix.pos.y - car->m_matrix.pos.y) >= 10.0f) {
            continue;
        }

        CVehicleModelInfo* mi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(car->m_nModelIndex);

        for (s32 i = 0; i < 4; i++) {
            if (car->m_aWheelSuspHeightsPrev[i] < 1.0f || car->m_nEntityStatus == 2) {
                CVectorPad wheelPos;
                mi->GetWheelPosn(i, wheelPos, 0);

                CAttachedMatrix* matW2B = (CAttachedMatrix*)&D_004DE250;
                matW2B->m_matrix.pos.x = 0.0f;
                matW2B->m_matrix.pos.y = 0.0f;
                matW2B->m_matrix.pos.z = 0.0f;
                matW2B->m_matrix.pos.pad = 1.0f;

                matW2B->m_matrix.right.x = m_matrix.right.x;
                matW2B->m_matrix.right.y = m_matrix.up.x;
                matW2B->m_matrix.right.z = m_matrix.at.x;
                matW2B->m_matrix.right.pad = 0.0f;

                matW2B->m_matrix.up.x = m_matrix.right.y;
                matW2B->m_matrix.up.y = m_matrix.up.y;
                matW2B->m_matrix.up.z = m_matrix.at.y;
                matW2B->m_matrix.up.pad = 0.0f;

                matW2B->m_matrix.at.x = m_matrix.right.z;
                matW2B->m_matrix.at.y = m_matrix.up.z;
                matW2B->m_matrix.at.z = m_matrix.at.z;
                matW2B->m_matrix.at.pad = 0.0f;

                matW2B->m_matrix.pos.x = -(matW2B->m_matrix.right.x * m_matrix.pos.x +
                                           matW2B->m_matrix.up.x * m_matrix.pos.y +
                                           matW2B->m_matrix.at.x * m_matrix.pos.z);
                matW2B->m_matrix.pos.y = -(matW2B->m_matrix.right.y * m_matrix.pos.x +
                                           matW2B->m_matrix.up.y * m_matrix.pos.y +
                                           matW2B->m_matrix.at.y * m_matrix.pos.z);
                matW2B->m_matrix.pos.z = -(matW2B->m_matrix.right.z * m_matrix.pos.x +
                                           matW2B->m_matrix.up.z * m_matrix.pos.y +
                                           matW2B->m_matrix.at.z * m_matrix.pos.z);
                matW2B->UpdateRW();

                CVectorPad worldWheel = car->m_matrix * wheelPos;
                CVectorPad localWheel = matW2B->m_matrix * worldWheel;
                CColSphere sph;
                sph.m_vecCenter.x = localWheel.x;
                sph.m_vecCenter.y = localWheel.y;
                sph.m_vecCenter.z = localWheel.z;
                sph.m_fRadius = mi->m_wheelScale * 0.25f;

                if (sph.m_vecCenter.x + sph.m_fRadius >= colModel->m_boundBox.m_vecMin.x &&
                    sph.m_vecCenter.x - sph.m_fRadius <= colModel->m_boundBox.m_vecMax.x &&
                    sph.m_vecCenter.y + sph.m_fRadius >= colModel->m_boundBox.m_vecMin.y &&
                    sph.m_vecCenter.y - sph.m_fRadius <= colModel->m_boundBox.m_vecMax.y &&
                    sph.m_vecCenter.z + sph.m_fRadius >= colModel->m_boundBox.m_vecMin.z &&
                    sph.m_vecCenter.z - sph.m_fRadius <= colModel->m_boundBox.m_vecMax.z) {
                    return 1;
                }
            }
        }
    }

    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_0014ee68);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CPed::DeadPedMakesTyresBloody(void) {
    s32 minX = CWorld::GetSectorIndexX(GetPosition().x - 2.0f);
    if (minX < 0) {
        minX = 0;
    }
    if (minX > 49) {
        minX = 49;
    }
    s32 minY = CWorld::GetSectorIndexY(GetPosition().y - 2.0f);
    if (minY < 0) {
        minY = 0;
    }
    if (minY > 49) {
        minY = 49;
    }
    s32 maxX = CWorld::GetSectorIndexX(GetPosition().x + 2.0f);
    if (maxX < 0) {
        maxX = 0;
    }
    if (maxX > 49) {
        maxX = 49;
    }
    s32 maxY = CWorld::GetSectorIndexY(GetPosition().y + 2.0f);
    if (maxY < 0) {
        maxY = 0;
    }
    if (maxY > 49) {
        maxY = 49;
    }

    CWorld::AdvanceCurrentScanCode();

    for (s32 curY = minY; curY <= maxY; curY++) {
        for (s32 curX = minX; curX <= maxX; curX++) {
            CSector* sector = CWorld::GetSector(curX, curY);
            MakeTyresMuddySectorList(sector->m_vehicles);
            MakeTyresMuddySectorList(sector->m_vehiclesOverlap);
        }
    }
}

extern "C" void FUN_0014f420(CPed* ped) {
    ped->DeadPedMakesTyresBloody();
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_0014f420);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CPed::MakeTyresMuddySectorList(CPtrListDoubleLink& list) {
    CAutomobile* car = NULL;
    CBike* bike = NULL;

    for (CPtrNodeDoubleLink* node = list.m_pNode; node != NULL; node = node->pPrev) {
        CVehicle* veh = (CVehicle*)node->pItem;
        if ((u16)veh->m_n54 == ms_nCurrentScanCode) {
            continue;
        }
        veh->m_n54 = (s16)ms_nCurrentScanCode;

        if (Abs(GetPosition().x - veh->GetPosition().x) >= 10.0f ||
            Abs(GetPosition().y - veh->GetPosition().y) >= 10.0f) {
            continue;
        }

        if (veh->m_vehType == 0) {
            bike = NULL;
            car = (CAutomobile*)veh;
        } else if (veh->m_vehType == 6 || veh->m_vehType == 8) {
            car = NULL;
            bike = (CBike*)veh;
        }

        if (veh->m_vecFrictionMoveSpeed.x * veh->m_vecFrictionMoveSpeed.x +
            veh->m_vecFrictionMoveSpeed.y * veh->m_vecFrictionMoveSpeed.y <= 0.05f) {
            continue;
        }

        if (car != NULL) {
            for (s32 wheel = 0; wheel < 4; wheel++) {
                if (car->m_aWheelSkidmarkBloody[wheel] != 0 || !(car->m_aWheelSuspHeights[wheel] < 1.0f)) {
                    continue;
                }

                CColModel* colModel = CModelInfo::ms_modelInfoPtrs[car->m_nModelIndex]->GetColModel();
                CVectorPad approxWheelOffset;
                switch (wheel) {
                case 0:
                    approxWheelOffset = CVectorPad(-colModel->m_boundBox.m_vecMax.x,
                                                   colModel->m_boundBox.m_vecMax.y, 0.0f);
                    break;
                case 1:
                    approxWheelOffset = CVectorPad(-colModel->m_boundBox.m_vecMax.x,
                                                   colModel->m_boundBox.m_vecMin.y, 0.0f);
                    break;
                case 2:
                    approxWheelOffset = CVectorPad(colModel->m_boundBox.m_vecMax.x,
                                                   colModel->m_boundBox.m_vecMax.y, 0.0f);
                    break;
                case 3:
                    approxWheelOffset = CVectorPad(colModel->m_boundBox.m_vecMax.x,
                                                   colModel->m_boundBox.m_vecMin.y, 0.0f);
                    break;
                }

                CVectorPad wheelPos = car->m_matrix * approxWheelOffset;
                if (Abs(wheelPos.z - GetPosition().z) >= 2.0f) {
                    continue;
                }
                f32 dx = wheelPos.x - GetPosition().x;
                f32 dy = wheelPos.y - GetPosition().y;
                if (dx * dx + dy * dy >= 1.0f) {
                    continue;
                }

                if (CGame_nastyGame != 0) {
                    car->m_aWheelSkidmarkBloody[wheel] = 1;
                    DMAudio_PlayOneShot(D_00520D60, car->m_audioEntityId, 0xA6, 1.0f, 1.0f);
                }
                if (car->m_fMass > 100.0f) {
                    f32 moveForce = MinF(1.0f, m_fMass * 0.001f) * 50.0f;
                    CPhysical_ApplyMoveForce(0.0f, 0.0f, moveForce, car);
                    f32 turnForce = MinF(1.0f, m_fTurnMass * 0.0005f) * 50.0f;
                    CPhysical_ApplyTurnForce(0.0f, 0.0f, turnForce,
                                 wheelPos.x - car->GetPosition().x,
                                 wheelPos.y - car->GetPosition().y,
                                 wheelPos.z - car->GetPosition().z,
                                 car);
                    if (car == (CAutomobile*)FindPlayerVehicle()) {
                        CPad_StartShake(GetPad(0), 300, 0x46);
                    }
                }
            }
        } else if (bike != NULL) {
            for (s32 wheel = 0; wheel < 2; wheel++) {
                if (bike->m_abWheelSkidmarkBloody[wheel] != 0 ||
                    !(bike->m_afWheelSuspHeights[wheel * 2] < 1.0f)) {
                    continue;
                }

                CColModel* colModel = CModelInfo::ms_modelInfoPtrs[bike->m_nModelIndex]->GetColModel();
                CVectorPad approxWheelOffset;
                if (wheel == 0) {
                    approxWheelOffset = CVectorPad(0.0f, colModel->m_boundBox.m_vecMax.y * 0.8f, 0.0f);
                } else if (wheel == 1) {
                    approxWheelOffset = CVectorPad(0.0f, colModel->m_boundBox.m_vecMin.y * 0.8f, 0.0f);
                }

                CVectorPad wheelPos = bike->m_matrix * approxWheelOffset;
                if (Abs(wheelPos.z - GetPosition().z) >= 2.0f) {
                    continue;
                }
                f32 dx = wheelPos.x - GetPosition().x;
                f32 dy = wheelPos.y - GetPosition().y;
                if (dx * dx + dy * dy >= 1.0f) {
                    continue;
                }

                if (CGame_nastyGame != 0) {
                    bike->m_abWheelSkidmarkBloody[wheel] = 1;
                    DMAudio_PlayOneShot(D_00520D60, bike->m_audioEntityId, 0xA6, 1.0f, 1.0f);
                }
                if (bike->m_fMass > 100.0f) {
                    CPhysical_ApplyMoveForce(0.0f, 0.0f, 10.0f, bike);
                    CPhysical_ApplyTurnForce(0.0f, 0.0f, 10.0f,
                                 wheelPos.x - bike->GetPosition().x,
                                 wheelPos.y - bike->GetPosition().y,
                                 wheelPos.z - bike->GetPosition().z,
                                 bike);
                    if (bike == (CBike*)FindPlayerVehicle()) {
                        CPad_StartShake(GetPad(0), 300, 0x46);
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_0014f610);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::SetBusDoorTimer(u32 duration, u8 type) {
    if (duration < 1000) {
        duration = 1000;
    }
    if (type == 0) {
        m_nBusDoorTimerStart = m_snTimeInMilliseconds;
    } else {
        m_nBusDoorTimerStart = m_snTimeInMilliseconds - 500;
    }
    m_nBusDoorTimerEnd = m_nBusDoorTimerStart + duration;
}
#else
extern "C" void FUN_0014fda8(CAutomobile* self, u32 duration, u8 type) {
    if (duration < 1000) {
        duration = 1000;
    }
    if (type == 0) {
        self->m_nBusDoorTimerStart = m_snTimeInMilliseconds;
    } else {
        self->m_nBusDoorTimerStart = m_snTimeInMilliseconds - 500;
    }
    self->m_nBusDoorTimerEnd = self->m_nBusDoorTimerStart + duration;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::ProcessAutoBusDoors(void) {
    if (m_snTimeInMilliseconds < m_nBusDoorTimerEnd) {
        if (m_nBusDoorTimerEnd != 0 && m_nBusDoorTimerEnd - 500 < m_snTimeInMilliseconds) {
            if (!IsDoorMissingV(DOOR_FRONT_LEFT) && (m_nGettingInDoorFlags & 1) == 0) {
                if (IsDoorClosed(DOOR_FRONT_LEFT)) {
                    m_nBusDoorTimerEnd = m_snTimeInMilliseconds;
                    OpenDoor(CAR_DOOR_LF, DOOR_FRONT_LEFT, 0.0f);
                } else {
                    OpenDoor(CAR_DOOR_LF, DOOR_FRONT_LEFT,
                        1.0f - (f32)(m_snTimeInMilliseconds + 500 - m_nBusDoorTimerEnd) / 500.0f);
                }
            }
            if (!IsDoorMissingV(DOOR_FRONT_RIGHT) && (m_nGettingInDoorFlags & 4) == 0) {
                if (IsDoorClosed(DOOR_FRONT_RIGHT)) {
                    m_nBusDoorTimerEnd = m_snTimeInMilliseconds;
                    OpenDoor(CAR_DOOR_RF, DOOR_FRONT_RIGHT, 0.0f);
                } else {
                    OpenDoor(CAR_DOOR_RF, DOOR_FRONT_RIGHT,
                        1.0f - (f32)(m_snTimeInMilliseconds + 500 - m_nBusDoorTimerEnd) / 500.0f);
                }
            }
        }
    } else if (m_nBusDoorTimerStart != 0) {
        if (!IsDoorMissingV(DOOR_FRONT_LEFT) && (m_nGettingInDoorFlags & 1) == 0) {
            OpenDoor(CAR_DOOR_LF, DOOR_FRONT_LEFT, 0.0f);
        }
        if (!IsDoorMissingV(DOOR_FRONT_RIGHT) && (m_nGettingInDoorFlags & 4) == 0) {
            OpenDoor(CAR_DOOR_RF, DOOR_FRONT_RIGHT, 0.0f);
        }
        m_nBusDoorTimerStart = 0;
        m_nBusDoorTimerEnd = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_0014fdf0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::ForkliftControl(void) {
    const s32 FORKLIFT_NODE = 0x16;

    if (this != FindPlayerVehicle()) {
        return;
    }

    CPool* objectPool = CPools::GetObjectPool();
    CBaseModelInfo* mi = CModelInfo::GetModelInfo(m_nModelIndex);

    CVectorPad forkOffset = m_matrix.pos;
    forkOffset.pad = 0.0f;

    f32 bestDist = 9999.0f;
    s32 bestIndex = -1;

    void* modelRwObj = mi->GetRwObject();
    RwFrame* modelFrame = reinterpret_cast<RwFrame*>(FUN_00107280(modelRwObj, FORKLIFT_NODE));
    if (modelFrame != NULL) {
        forkOffset.x = modelFrame->modelling.pos.x;
        forkOffset.y = modelFrame->modelling.pos.y;
        forkOffset.z = modelFrame->modelling.pos.z +
                       ((f32)m_nHydraulicTimer * 0.0006f - 0.2f);

        RwFrame* forkNode = reinterpret_cast<RwFrame*>(m_aCarNodes[FORKLIFT_NODE]);
        CAttachedMatrix mat(&forkNode->modelling);
        mat.m_matrix.pos = forkOffset;
        mat.UpdateRW();
    }

    f32 worldX = m_matrix.right.x * forkOffset.x + m_matrix.up.x * forkOffset.y +
                 m_matrix.at.x * forkOffset.z + m_matrix.pos.x;
    f32 worldY = m_matrix.right.y * forkOffset.x + m_matrix.up.y * forkOffset.y +
                 m_matrix.at.y * forkOffset.z + m_matrix.pos.y;
    f32 worldZ = m_matrix.right.z * forkOffset.x + m_matrix.up.z * forkOffset.y +
                 m_matrix.at.z * forkOffset.z + m_matrix.pos.z;

    const u16 forkliftCargoModel = *reinterpret_cast<const u16*>(gpModelIndices + 0x124);

    if (m_nUnk7E8 < 0) {
        if (objectPool->GetSize() > 0) {
            for (s32 i = 0; i < objectPool->GetSize(); i++) {
                CObject* obj = objectPool->GetSlot<CObject>(i);
                if (obj == NULL) {
                    continue;
                }
                if ((u16)obj->m_nModelIndex != forkliftCargoModel) {
                    continue;
                }
                f32 dx = worldX - obj->m_matrix.pos.x;
                f32 dy = worldY - obj->m_matrix.pos.y;
                f32 dist = sqrtf_ee(dx * dx + dy * dy);
                if (dist < bestDist) {
                    bestDist = dist;
                    bestIndex = i;
                }
            }
        }

        if (bestIndex >= 0 && bestDist < 0.3f) {
            CObject* obj = objectPool->GetSlot<CObject>(bestIndex);

            f32 dx = obj->m_matrix.pos.x - m_matrix.pos.x;
            f32 dy = obj->m_matrix.pos.y - m_matrix.pos.y;
            f32 dz = obj->m_matrix.pos.z - m_matrix.pos.z;

            CAttachedMatrix selfMat(&m_matrix);
            CMatrix localMatrix;
            localMatrix.right.x = selfMat.m_matrix.right.x;
            localMatrix.right.y = selfMat.m_matrix.up.x;
            localMatrix.right.z = selfMat.m_matrix.at.x;
            localMatrix.up.x = selfMat.m_matrix.right.y;
            localMatrix.up.y = selfMat.m_matrix.up.y;
            localMatrix.up.z = selfMat.m_matrix.at.y;
            localMatrix.at.x = selfMat.m_matrix.right.z;
            localMatrix.at.y = selfMat.m_matrix.up.z;
            localMatrix.at.z = selfMat.m_matrix.at.z;
            localMatrix.pos.x = 0.0f;
            localMatrix.pos.y = 0.0f;
            localMatrix.pos.z = 0.0f;
            localMatrix.pos.pad = 1.0f;
            CAttachedMatrix transformMat(&localMatrix);

            CVectorPad worldDelta;
            worldDelta.x = dx;
            worldDelta.y = dy;
            worldDelta.z = dz;
            worldDelta.pad = 0.0f;
            CVectorPad attachOffset = transformMat.m_matrix * worldDelta;
            attachOffset.pad = 0.0f;
            f32 localZ = attachOffset.z;

            f32 objHeading = 0.0f;
            if (obj->m_matrix.up.x != 0.0f || obj->m_matrix.up.y != 0.0f) {
                objHeading = CVectorAtan2(-obj->m_matrix.up.x, obj->m_matrix.up.y);
            }
            f32 selfHeading = 0.0f;
            if (selfMat.m_matrix.up.x != 0.0f || selfMat.m_matrix.up.y != 0.0f) {
                selfHeading = CVectorAtan2(-selfMat.m_matrix.up.x, selfMat.m_matrix.up.y);
            }
            obj->SetHeading(objHeading - selfHeading);

            obj->AttachToEntity(this, reinterpret_cast<CVector*>(&attachOffset), 0xFF);
            obj->m_pCollidingEntity = this;

            m_nUnk7E8 = bestIndex;
            m_fUnk7EC = localZ - worldZ;
        }
    }

    if (m_nUnk7E8 >= 0) {
        CObject* obj = objectPool->GetSlot<CObject>(m_nUnk7E8);
        if (obj == NULL) {
            m_nUnk7E8 = -1;
        }
        if (m_nUnk7E8 >= 0) {
            obj = objectPool->GetSlot<CObject>(m_nUnk7E8);
            if (obj != NULL) {
                CAttachedMatrix objMat(&obj->m_objectPlaceable.m_matrix);
                objMat.m_matrix.pos.z = worldZ + m_fUnk7EC;
                objMat.UpdateRW();
                if (obj->m_objectPlaceable.m_pMatrix != NULL) {
                    CMatrix* dst = obj->m_objectPlaceable.m_pMatrix;
                    dst->right.x = objMat.m_matrix.right.x;
                    dst->right.y = objMat.m_matrix.right.y;
                    dst->right.z = objMat.m_matrix.right.z;
                    dst->up.x = objMat.m_matrix.up.x;
                    dst->up.y = objMat.m_matrix.up.y;
                    dst->up.z = objMat.m_matrix.up.z;
                    dst->at.x = objMat.m_matrix.at.x;
                    dst->at.y = objMat.m_matrix.at.y;
                    dst->at.z = objMat.m_matrix.at.z;
                    dst->pos.x = objMat.m_matrix.pos.x;
                    dst->pos.y = objMat.m_matrix.pos.y;
                    dst->pos.z = objMat.m_matrix.pos.z;
                }
            }
        }
    }

    CColModel* colModel = mi->GetColModel();
    u8 numSpheres = colModel->m_nNumSpheres;
    if (D_00481A60 == 0.0f) {
        D_00481A60 = colModel->m_pSpheres[numSpheres - 1].m_fRadius;
    }
    s32 sphereIdx = (s32)numSpheres - 1;
    bool raised = (m_nUnk7E8 >= 0) || ((f32)m_nHydraulicTimer >= 50.0f);
    for (s32 k = 5; k >= 0; k--) {
        colModel->m_pSpheres[sphereIdx].m_fRadius = raised ? D_00481A60 : 1.0f;
        sphereIdx--;
    }
    m_nUnk7F0 = 0;

    CPad* pad = CPad::GetPad(0);
    if (pad == NULL) {
        return;
    }
    s32 upDown = FUN_00285580(pad);
    if (Abs((f32)upDown) <= 0.0f) {
        return;
    }

    f32 rate = -20.0f;
    if ((f32)FUN_00285580(pad) < 0.0f) {
        rate = -10.0f;
    }
    if ((f32)FUN_00285580(pad) > 0.0f || 0.75f < bestDist) {
        s32 stick = FUN_00285580(pad);
        s32 delta = (s16)(s32)((f32)stick * rate * ms_fTimeStep * 0.0078125f);
        s32 timer = (s32)m_nHydraulicTimer + delta;
        if (timer < 0) {
            timer = 0;
        }
        m_nHydraulicTimer = (u16)timer;
        if ((f32)(timer & 0xFFFF) > 2500.0f) {
            m_nHydraulicTimer = 2500;
        } else {
            m_nUnk7F0 = 1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00150078);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::TankControl(void) {
    // Turret coordinates are 1 unit higher than they should be relative to model center.
    CVectorPad turrentBase(0.0f, -1.394f, 2.296f);
    CVectorPad gunEnd(0.0f, 2.95f, 2.97f);
    CVectorPad baseToEnd = gunEnd - turrentBase;

    if (this != static_cast<CAutomobile*>(FindPlayerVehicle())) {
        return;
    }

    CPlayerInfo& playerInfo = reinterpret_cast<CPlayerInfo*>(gPlayers)[PlayerInFocus];
    if (playerInfo.m_WBState != WBSTATE_PLAYING) {
        return;
    }

    f32 prevAngle = m_fUnk7DC;
    void* pad = GetPad(0);
    s32 gunLR = FUN_00285600(pad, 1);
    m_fUnk7DC = m_fUnk7DC - CTimer::ms_fTimeStep * static_cast<f32>(gunLR) * 0.00015f;

    if (m_fUnk7DC < 0.0f) {
        m_fUnk7DC = m_fUnk7DC + 6.2831855f;
    }
    if (m_fUnk7DC > 6.2831855f) {
        m_fUnk7DC = m_fUnk7DC - 6.2831855f;
    }
    if (m_fUnk7DC != prevAngle) {
        DMAudio_PlayOneShot(D_00520D60, m_audioEntityId, 0x1C, Abs(m_fUnk7DC - prevAngle), 1.0f);
    }

    pad = GetPad(0);
    if (FUN_00285f70(pad) != 0 &&
        CTimer::m_snTimeInMilliseconds > playerInfo.m_nTankShotTimer + 800U) {
        playerInfo.m_nTankShotTimer = CTimer::m_snTimeInMilliseconds;

        f32 sinTurret = GameSin(-m_fUnk7DC);
        f32 cosTurret = GameCos(-m_fUnk7DC);
        CVectorPad turretDir;
        turretDir.x = m_matrix.right.x * sinTurret + m_matrix.up.x * cosTurret;
        turretDir.y = m_matrix.right.y * sinTurret + m_matrix.up.y * cosTurret;
        turretDir.z = m_matrix.right.z * sinTurret + m_matrix.up.z * cosTurret;
        turretDir.pad = 0.0f;

        f32 cosAngle = GameCos(m_fUnk7DC);
        f32 sinAngle = GameSin(m_fUnk7DC);
        CVectorPad rotatedEnd(
            cosAngle * baseToEnd.x - sinAngle * baseToEnd.y,
            sinAngle * baseToEnd.x + cosAngle * baseToEnd.y,
            baseToEnd.z - 1.0f);
        rotatedEnd += turrentBase;

        CVectorPad point1 = m_matrix * rotatedEnd;
        CVectorPad point2 = point1 + 60.0f * turretDir;

        CVectorPad recoil = m_vecFrictionMoveSpeed - 0.06f * turretDir +
                            CVectorPad(0.0f, 0.0f, 0.05f);
        recoil.pad = 0.0f;
        ::SetFrictionMoveSpeed(this, &recoil);

        CWeapon_DoTankDoomAiming(FindPlayerVehicle(), FindPlayerPed(), &point1, &point2);

        CEntity* hitEntity = NULL;
        CColPoint colPoint;
        CColPoint* pColPoint = &colPoint;
        CWorld_ProcessLineOfSight(&point1, &point2, pColPoint, &hitEntity, 1, 1, 1, 1, 1, 1, 0, 0, 0);

        if (hitEntity == NULL) {
            CExplosion_AddExplosion(NULL, FindPlayerPed(), 10, &point2, 0, 1, 1, 0);
        } else {
            CVectorPad hitPos = pColPoint->m_vecPosition;
            point2 = hitPos - 0.04f * (hitPos - point1);
            CExplosion_AddExplosion(NULL, FindPlayerPed(), 10, &point2, 0, 1, 1, 0);
        }

        u32 black = 0;
        f32 shotDist = (point2 - point1).Magnitude();
        s32 count = static_cast<s32>(shotDist * 0.25f);
        for (s32 i = 0; i < count; i++) {
            f32 t = static_cast<f32>(i) / static_cast<f32>(count);
            CVectorPad pos = point1 + t * (point2 - point1);
            pos.pad = 0.0f;
            CVectorPad zero;
            zero.x = 0.0f;
            zero.y = 0.0f;
            zero.z = 0.0f;
            zero.pad = 0.0f;
            CParticle_AddParticleColor(0.1f, 0x35, &pos, &zero, 0, &black, 0, 0, 0, 0);
        }

        CVectorPad shotDir = point2 - point1;
        shotDir.Normalise();
        shotDir.pad = 0.0f;

        for (s32 i = 0; i < 15; i++) {
            f32 t = static_cast<f32>(i) / 15.0f;
            CVectorPad pos = point1;
            f32 r = FUN_004080b8();
            f32 scale = 0.7f + 0.3f * r;
            CVectorPad vel = shotDir * scale * t;
            vel.pad = 0.0f;
            f32 r2 = FUN_004080b8();
            f32 size = (1.0f + 0.5f * r2) * t;
            CParticle_AddParticleColor(size, 0x12, &pos, &vel, 0, &black, 0, 0, 3, 0);
        }

        CVectorPad zeroDir;
        zeroDir.x = 0.0f;
        zeroDir.y = 0.0f;
        zeroDir.z = 0.0f;
        zeroDir.pad = 0.0f;
        CVectorPad flashPos = point1;
        s32 lifeSpan = 250;
        if (m_vecFrictionMoveSpeed.Magnitude() > 0.08f) {
            lifeSpan = 125;
            flashPos.x += 5.0f * m_vecFrictionMoveSpeed.x;
            flashPos.y += 5.0f * m_vecFrictionMoveSpeed.y;
        }
        CParticle_AddParticleColor(0.4f, 0xF, &flashPos, &zeroDir, 0, &black, 0, 0, 0, lifeSpan);
        flashPos += 0.3f * shotDir;
        CParticle_AddParticleColor(0.2f, 0xF, &flashPos, &zeroDir, 0, &black, 0, 0, 0, lifeSpan);
        flashPos += 0.1f * shotDir;
        CParticle_AddParticleColor(0.15f, 0xF, &flashPos, &zeroDir, 0, &black, 0, 0, 0, lifeSpan);
    }

    RwFrame* frame = static_cast<RwFrame*>(m_aCarNodes[CAR_WINDSCREEN]);
    if (frame != NULL) {
        CAttachedMatrix mat(reinterpret_cast<CMatrix*>(reinterpret_cast<u8*>(frame) + 0x10));
        CVectorPad pos = mat.m_matrix.GetPosition();
        mat.m_matrix.SetRotateZ(m_fUnk7DC);
        mat.m_matrix.Translate(pos);
        mat.UpdateRW();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00150c90);
#endif

static inline f32 VecMagnitude(const CVectorPad* v) {
    f32 res;
    f32 sq = v->x * v->x + v->y * v->y + v->z * v->z;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(sq));
    return res;
}

static inline bool IsVehicleEntity(const CEntity* e) {
    return !e->m_bFlag1 && e->m_bFlag2 && !e->m_bFlag3;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::BlowUpCarsInPath(void) {
    if (VecMagnitude(&m_vecFrictionMoveSpeed) > 0.1f &&
        (m_nAutomobileFlags & (1ULL << 47)) != 0) {
        for (s32 i = 0; i < (s32)m_nCollisionRecords; i++) {
            CEntity* hitEntity = m_aCollisionRecords[i];
            if (hitEntity != NULL &&
                IsVehicleEntity(hitEntity) &&
                hitEntity->m_nModelIndex != 0xF6 &&
                !hitEntity->m_bFlag21) {
                CVehicle* hitVehicle = static_cast<CVehicle*>(hitEntity);
                if (this == FindPlayerVehicle()) {
                    CEventList_RegisterEvent(0xD, 2, hitVehicle, FindPlayerPed(), 2000);
                }
                hitVehicle->BlowUpCar(this, 0);
            }
        }
    }
}
#else
extern "C" void FUN_00151928(CAutomobile* self) {
    typedef void (*UnkA8Fn)(void*, CAutomobile*, s32);
    if (VecMagnitude(&self->m_vecFrictionMoveSpeed) > 0.1f &&
        (*(u64*)((u8*)self + 0x708) & 0x800000000000ULL) != 0) {
        for (s32 i = 0; i < (s32)*((u8*)self + 0x136); i++) {
            if (self->m_aCollisionRecords[i] != NULL &&
                IsVehicleEntity(self->m_aCollisionRecords[i]) &&
                self->m_aCollisionRecords[i]->m_nModelIndex != 0xF6 &&
                !self->m_aCollisionRecords[i]->m_bFlag21) {
                if ((CVehicle*)self == FindPlayerVehicle()) {
                    CEventList_RegisterEvent(0xD, 2, self->m_aCollisionRecords[i], FindPlayerPed(), 2000);
                }
                ((UnkA8Fn)(*(void**)((u8*)self->m_aCollisionRecords[i]->m_vtable + 0xA8)))(self->m_aCollisionRecords[i], self, 0);
            }
        }
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::PlaceOnRoadProperly(void) {
    CColPoint point;
    CEntity* entity;
    CColModel* colModel = CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel();
    f32 lenFwd = colModel->m_boundBox.m_vecMax.y;
    f32 lenBack = -colModel->m_boundBox.m_vecMin.y;

    CVectorPad front(
        GetPosition().x + GetForward().x * lenFwd,
        GetPosition().y + GetForward().y * lenFwd,
        GetPosition().z + 5.0f
    );
    f32 frontZ;
    if (CWorld::ProcessVerticalLine(GetPosition().z - 5.0f, &front, &point, &entity, 1, 0, 0, 0, 0, 0, NULL, 0)) {
        frontZ = point.m_vecPosition.z;
        m_pCurGroundEntity = entity;
    } else {
        frontZ = m_fMapObjectHeightAhead;
    }

    CVectorPad rear(
        GetPosition().x - GetForward().x * lenBack,
        GetPosition().y - GetForward().y * lenBack,
        GetPosition().z + 5.0f
    );
    f32 rearZ;
    if (CWorld::ProcessVerticalLine(GetPosition().z - 5.0f, &rear, &point, &entity, 1, 0, 0, 0, 0, 0, NULL, 0)) {
        rearZ = point.m_vecPosition.z;
        m_pCurGroundEntity = entity;
    } else {
        rearZ = m_fMapObjectHeightBehind;
    }

    f32 len = lenFwd + lenBack;
    f32 angle = FUN_00449d60((frontZ - rearZ) / len);
    f32 c = GameCos(angle);
    f32 s = GameSin(angle);

    m_matrix.right.x = (front.y - rear.y) / len;
    m_matrix.right.y = -(front.x - rear.x) / len;
    m_matrix.right.z = 0.0f;
    m_matrix.up.x = -c * GetRight().y;
    m_matrix.up.y = c * GetRight().x;
    m_matrix.up.z = s;
    CVectorPad up = CrossProduct(GetRight(), GetForward());
    m_matrix.at.x = up.x;
    m_matrix.at.y = up.y;
    m_matrix.at.z = up.z;

    CVectorPad pos((front.x + rear.x) * 0.5f, (front.y + rear.y) * 0.5f, (frontZ + rearZ) * 0.5f);
    m_matrix.pos.x = pos.x;
    m_matrix.pos.y = pos.y;
    m_matrix.pos.z = pos.z;
    SetPosn(pos.x, pos.y, pos.z + GetHeightAboveRoad());
}

extern "C" void FUN_00151a88(void* p) {
    ((CAutomobile*)p)->PlaceOnRoadProperly();
}
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00151a88);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CPed* CAutomobile::KnockPedOutCar(s32 weapon, u16 door, CPed* ped) {
    s32 anim = 0x10; // ANIM_STD_KO_FRONT
    if (ped == NULL) {
        return NULL;
    }

    ped->m_vehDoor = door;
    ped->SetPedState(1); // PED_IDLE
    if (gAnimManager == NULL) {
        CAnimManager_Alloc();
    }
    CAnimManager_BlendAnimation(100.0f, gAnimManager, ped->m_pRwObject, ped->m_animGroup, 6); // ANIM_STD_IDLE
    CPed::PedSetOutCarCB(NULL, ped);
    ped->SetMoveState(1); // PEDMOVE_STILL

    if (GetUp().z < 0.0f) {
        ped->SetHeading(NormaliseAngle(GetForward().Heading() + 3.1415927f));
    } else {
        ped->SetHeading(GetForward().Heading());
    }

    switch (weapon) {
    case 0:    // WEAPONTYPE_UNARMED
    case 0x30: // WEAPONTYPE_UNIDENTIFIED
        ::SetFrictionMoveSpeed(ped, &m_vecFrictionMoveSpeed);
        ped->m_pCollidingEntity = this;
        anim = 0xAD; // ANIM_STD_NUM
        break;

    case 6:    // WEAPONTYPE_BASEBALLBAT
    case 0x2A: // WEAPONTYPE_RAMMEDBYCAR
    case 0x2F: // WEAPONTYPE_FALL
        ::SetFrictionMoveSpeed(ped, &m_vecFrictionMoveSpeed);
        anim = 0x1A; // ANIM_STD_SPINFORWARD_LEFT
        {
            CVectorPad force = GetRight() * 8.0f + GetUp() * 4.0f;
            CPhysical_ApplyMoveForce(force.x, force.y, force.z, ped);
        }
        break;
    }

    if (weapon != 0) {
        ped->SetFall(1000, anim, 0);
        ped->bIsStanding = 0;
        ped->m_headingRate = 0.0f;
    }
    ped->SetMyVehicle(NULL);
    return ped;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00151df0);
#endif

#ifdef NON_MATCHING

// Logic-verified against SLUS_215.90
void CAutomobile::PopBoot(void) {
    if ((u32)m_damageManager.GetDoorStatus(DOOR_BOOT) < 2) {
        m_aDoors[DOOR_BOOT].m_fAngle = m_aDoors[DOOR_BOOT].m_fClosedAngle;
        CAttachedMatrix mat((CMatrix*)((u8*)m_aCarNodes[CAR_BOOT] + 0x10));
        CVectorPad pos = mat.m_matrix.GetPosition();
        f32 axes[3];
        ZeroMemory(axes, 0, sizeof(axes));
        axes[m_aDoors[DOOR_BOOT].m_nAxis] = m_aDoors[DOOR_BOOT].m_fAngle;
        mat.m_matrix.SetRotate(axes[0], axes[1], axes[2]);
        mat.m_matrix.Translate(pos);
        mat.UpdateRW();
    }
}

extern "C" void FUN_00152070(void* p) {
    ((CAutomobile*)p)->PopBoot();
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00152070);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::PopBootUsingPhysics(void) {
    if ((u32)m_damageManager.GetDoorStatus(DOOR_BOOT) < DOOR_STATUS_SWINGING) {
        m_damageManager.SetDoorStatus(DOOR_BOOT, DOOR_STATUS_SWINGING);
    }
    m_aDoors[DOOR_BOOT].m_fVelAngle = -2.0f;
}
#else
extern "C" void FUN_00152338(CAutomobile* self) {
    if ((u32)CDamageManager_GetDoorStatus(&self->m_damageManager, 1) < 2) {
        CDamageManager_SetDoorStatus(&self->m_damageManager, 1, 2);
    }
    *(f32*)((u8*)self + 0x408) = -2.0f;
}
#endif

#ifdef NON_MATCHING

static inline void CloseDoorFrame(CDoor& door, void* frame, f32 targetAngle) {
    door.m_fAngle = targetAngle;
    if (frame != NULL) {
        CAttachedMatrix mat(reinterpret_cast<CMatrix*>(static_cast<u8*>(frame) + 0x10));
        CVectorPad pos = mat.m_matrix.GetPosition();
        f32 axes[3];
        ZeroMemory(axes, 0, sizeof(axes));
        axes[door.m_nAxis] = door.m_fAngle;
        mat.m_matrix.SetRotate(axes[0], axes[1], axes[2]);
        mat.m_matrix.Translate(pos);
        mat.UpdateRW();
    }
}

// Logic-verified against SLUS_215.90
void CAutomobile::CloseBoot(void) {
    CloseDoorFrame(m_aDoors[DOOR_BOOT], m_aCarNodes[CAR_BOOT], m_aDoors[DOOR_BOOT].m_fOpenAngle);
}

extern "C" void FUN_00152398(CAutomobile* self) {
    self->CloseBoot();
}

// Logic-verified against SLUS_215.90
void CAutomobile::CloseBonnet(void) {
    CloseDoorFrame(m_aDoors[DOOR_BONNET], m_aCarNodes[CAR_BONNET], m_aDoors[DOOR_BONNET].m_fClosedAngle);
}

extern "C" void FUN_00152650(CAutomobile* self) {
    self->CloseBonnet();
}
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00152398);

INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00152650);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::CloseAllDoors(void) {
    CVehicleModelInfo* modelInfo = static_cast<CVehicleModelInfo*>(
        static_cast<void*>(CModelInfo::GetModelInfo(m_nModelIndex)));
    if (!IsDoorMissingV(DOOR_FRONT_LEFT)) {
        OpenDoor(CAR_DOOR_LF, DOOR_FRONT_LEFT, 0.0f);
    }
    if (modelInfo->m_level > 1) {
        if (!IsDoorMissingV(DOOR_FRONT_RIGHT)) {
            OpenDoor(CAR_DOOR_RF, DOOR_FRONT_RIGHT, 0.0f);
        }
        if (modelInfo->m_level > 2) {
            if (!IsDoorMissingV(DOOR_REAR_LEFT)) {
                OpenDoor(CAR_DOOR_LR, DOOR_REAR_LEFT, 0.0f);
            }
            if (!IsDoorMissingV(DOOR_REAR_RIGHT)) {
                OpenDoor(CAR_DOOR_RR, DOOR_REAR_RIGHT, 0.0f);
            }
        }
    }
}
#else
extern "C" void FUN_00152908(CAutomobile* self) {
    typedef s32 (*IsDoorMissingFn)(CAutomobile*, s32);
    typedef void (*OpenDoorFn)(CAutomobile*, f32, s32, s32);
    u8* mi;
    if ((s32)self->m_nModelIndex < ms_numModelInfos) {
        mi = (u8*)ms_modelInfoPtrs[self->m_nModelIndex];
    } else {
        mi = NULL;
    }
    if (((IsDoorMissingFn)(*(void**)(*(u8**)((u8*)self + 0x5C) + 0x9C)))(self, 2) == 0) {
        ((OpenDoorFn)(*(void**)(*(u8**)((u8*)self + 0x5C) + 0x88)))(self, 0.0f, 10, 2);
    }
    if (*(s8*)(mi + 0x274) > 1) {
        if (((IsDoorMissingFn)(*(void**)(*(u8**)((u8*)self + 0x5C) + 0x9C)))(self, 3) == 0) {
            ((OpenDoorFn)(*(void**)(*(u8**)((u8*)self + 0x5C) + 0x88)))(self, 0.0f, 8, 3);
        }
        if (*(s8*)(mi + 0x274) > 2) {
            if (((IsDoorMissingFn)(*(void**)(*(u8**)((u8*)self + 0x5C) + 0x9C)))(self, 4) == 0) {
                ((OpenDoorFn)(*(void**)(*(u8**)((u8*)self + 0x5C) + 0x88)))(self, 0.0f, 0xB, 4);
            }
            if (((IsDoorMissingFn)(*(void**)(*(u8**)((u8*)self + 0x5C) + 0x9C)))(self, 5) == 0) {
                ((OpenDoorFn)(*(void**)(*(u8**)((u8*)self + 0x5C) + 0x88)))(self, 0.0f, 9, 5);
            }
        }
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::DoHoverSuspensionRatios(void) {
    if (m_matrix.at.z < 0.1f) {
        return;
    }

    CColModel* colModel = CModelInfo::GetModelInfo(m_nModelIndex)->GetColModel();
    CColLine* lines = colModel->GetLines();

    for (s32 i = 0; i < 4; i++) {
        CVectorPad upper = m_matrix * lines[i].m_vecStart;
        CVectorPad lower = m_matrix * lines[i].m_vecEnd;
        f32 z = (m_aWheelSuspHeights[i] < 1.0f) ? m_aWheelColPoints[i].m_vecPosition.z : -100.0f;
        f32 waterZ;
        if (CWaterLevel_GetWaterLevel(lower.x, lower.y, lower.z, &waterZ, 0) != 0 &&
            waterZ > z && lower.z - 1.0f < waterZ) {
            if (lower.z < waterZ) {
                if (upper.z < waterZ) {
                    m_aWheelSuspHeights[i] = 0.0f;
                } else {
                    m_aWheelSuspHeights[i] = (upper.z - waterZ) / (upper.z - lower.z);
                }
            } else {
                m_aWheelSuspHeights[i] = 0.99999f;
            }
            m_aWheelColPoints[i].m_vecPosition.x = (lower.x - upper.x) * m_aWheelSuspHeights[i] + upper.x;
            m_aWheelColPoints[i].m_vecPosition.y = (lower.y - upper.y) * m_aWheelSuspHeights[i] + upper.y;
            m_aWheelColPoints[i].m_vecPosition.z = waterZ;
            m_aWheelColPoints[i].m_vecNormal = CVectorPad(0.0f, 0.0f, 1.0f);
            m_aWheelColPoints[i].m_nSurfaceTypeB = 0x13;
        }
    }
}

extern "C" void FUN_00152a60(CAutomobile* self) {
    self->DoHoverSuspensionRatios();
}
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00152a60);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::ProcessCarWheelPair(s32 leftWheel, s32 rightWheel, f32 steerAngle,
                                      CVectorPad* contactSpeeds, CVectorPad* contactPoints,
                                      f32 traction, f32 acceleration, f32 brake, bool bFront) {
    tHandlingData* handling = (tHandlingData*)m_pHandlingData;

    bool driveWheels;
    if (bFront) {
        driveWheels = handling->m_nEngineType != 'R';
    } else {
        driveWheels = handling->m_nEngineType != 'F';
    }

    f32 suspensionBias = handling->m_fSuspensionBias + handling->m_fSuspensionBias;
    if (!bFront) {
        suspensionBias = 2.0f - suspensionBias;

        f32 fwdSpeed = m_vecFrictionMoveSpeed.x * m_matrix.up.x
                     + m_vecFrictionMoveSpeed.y * m_matrix.up.y
                     + m_vecFrictionMoveSpeed.z * m_matrix.up.z;
        if (m_bUnk45 && Abs(fwdSpeed) > 0.01f) {
            brake = 20000.0f;
        } else if (driveWheels && m_doingBurnout != 0) {
            brake = 0.0f;
            traction = 0.0f;
            f32 mag = m_fSteerAngle * m_fTurnMass * MinF(3000.0f / m_fTurnMass, 1.0f) * -0.003f;
            CVectorPad force = m_matrix.right * mag;
            // VCS passes the contact point as the first vector, matching retail order.
            CPhysical_ApplyTurnForce(contactPoints[leftWheel].x, contactPoints[leftWheel].y, contactPoints[leftWheel].z,
                         force.x, force.y, force.z, this);
        } else if (handling->m_nEngineType != 'F') {
            traction *= m_fTireTemperature;
        }
    }

    if (m_aWheelTimer[leftWheel] > 0.0f || m_aWheelTimer[rightWheel] > 0.0f) {
        bool canSteer = false;
        f32 steerSin = 0.0f;
        f32 steerCos = 0.0f;
        if (steerAngle > -100.0f) {
            canSteer = true;
            steerSin = GameSin(steerAngle);
            steerCos = GameCos(steerAngle);
        }

        u32 status = (u32)m_nEntityStatus;
        bool neutralHandling = false;
        if (status != STATUS_PLAYER && status != STATUS_PLAYER_REMOTE) {
            neutralHandling = (handling->m_nHandlingFlags & 8) != 0;
        }

        f32 brakeBias;
        f32 tractionBias;
        if (bFront) {
            if (neutralHandling) {
                brakeBias = 1.0f;
                tractionBias = 1.0f;
            } else {
                brakeBias = handling->m_fBrakeBias + handling->m_fBrakeBias;
                tractionBias = handling->m_fTractionBias + handling->m_fTractionBias;
            }
        } else {
            if (neutralHandling) {
                brakeBias = 1.0f;
                tractionBias = 1.0f;
            } else {
                brakeBias = 2.0f - (handling->m_fBrakeBias + handling->m_fBrakeBias);
                tractionBias = 2.0f - (handling->m_fTractionBias + handling->m_fTractionBias);
            }
        }

        if (m_aWheelTimer[leftWheel] > 0.0f) {
            f32 thrust = driveWheels ? acceleration : 0.0f;
            const CVectorPad& normal = m_aWheelColPoints[leftWheel].m_vecNormal;
            CVectorPad wheelFwd = m_matrix.up;
            f32 dot = wheelFwd.x * normal.x + wheelFwd.y * normal.y + wheelFwd.z * normal.z;
            wheelFwd.x -= dot * normal.x;
            wheelFwd.y -= dot * normal.y;
            wheelFwd.z -= dot * normal.z;
            wheelFwd.Normalise();
            CVectorPad wheelRight = CrossProduct(wheelFwd, normal);
            wheelRight.Normalise();
            if (canSteer) {
                CVectorPad oldFwd = wheelFwd;
                CVectorPad oldRight = wheelRight;
                wheelFwd.x = steerCos * oldFwd.x - steerSin * oldRight.x;
                wheelFwd.y = steerCos * oldFwd.y - steerSin * oldRight.y;
                wheelFwd.z = steerCos * oldFwd.z - steerSin * oldRight.z;
                wheelRight.x = steerSin * oldFwd.x + steerCos * oldRight.x;
                wheelRight.y = steerSin * oldFwd.y + steerCos * oldRight.y;
                wheelRight.z = steerSin * oldFwd.z + steerCos * oldRight.z;
            }

            m_aWheelColPoints[leftWheel].m_nSurfaceTypeA = SURFACE_WHEELBASE;
            f32 adhesion = traction * CSurfaceTable_GetAdhesiveLimit(&m_aWheelColPoints[leftWheel]);
            if (m_nEntityStatus == STATUS_PLAYER) {
                u8 surfaceB = m_aWheelColPoints[leftWheel].m_nSurfaceTypeB;
                f32 suspensionFactor = (1.0f - m_aWheelSuspHeights[leftWheel])
                                     * handling->m_fSuspensionForceLevel * 4.0f * suspensionBias;
                adhesion = adhesion * CSurfaceTable_GetWetMultiplier(surfaceB) * MinF(suspensionFactor, 2.0f);

                bool skipSecondBonus = false;
                if ((handling->m_nHandlingFlags & 0x200000) != 0) {
                    if (CSurfaceTable_GetAdhesionGroup(surfaceB) > 3) {
                        adhesion *= 2.5f;
                        skipSecondBonus = true;
                    }
                }
                if (!skipSecondBonus && (handling->m_nHandlingFlags & 0x100000) != 0 &&
                    CSurfaceTable_GetAdhesionGroup(surfaceB) > 3) {
                    adhesion *= 1.15f;
                }
            }

            s32 wheelState = (s32)m_aUnk804[leftWheel];
            if (CDamageManager_GetWheelStatus(&m_damageManager, leftWheel) == 1) {
                FUN_003e6c18(thrust, brake * brakeBias,
                             adhesion * m_damageManager.m_fWheelDamageEffect * tractionBias, this,
                             &wheelFwd.x, &wheelRight.x,
                             &contactSpeeds[leftWheel].x, &contactPoints[leftWheel].x,
                             m_nUnk7FC, (s8)leftWheel, &m_aWheelSkid[leftWheel],
                             &wheelState, 1);
            } else {
                FUN_003e6c18(thrust, brake * brakeBias, adhesion * tractionBias, this,
                             &wheelFwd.x, &wheelRight.x,
                             &contactSpeeds[leftWheel].x, &contactPoints[leftWheel].x,
                             m_nUnk7FC, (s8)leftWheel, &m_aWheelSkid[leftWheel],
                             &wheelState, 0);
            }
            FUN_003f34f0(this, &contactPoints[leftWheel].x);
            if (driveWheels && m_fGasPedal < 0.0f && wheelState == WHEEL_STATE_SPINNING) {
                wheelState = WHEEL_STATE_NORMAL;
            }
            m_aUnk804[leftWheel] = wheelState;
        }

        if (m_aWheelTimer[rightWheel] > 0.0f) {
            f32 thrust = driveWheels ? acceleration : 0.0f;
            const CVectorPad& normal = m_aWheelColPoints[rightWheel].m_vecNormal;
            CVectorPad wheelFwd = m_matrix.up;
            f32 dot = wheelFwd.x * normal.x + wheelFwd.y * normal.y + wheelFwd.z * normal.z;
            wheelFwd.x -= dot * normal.x;
            wheelFwd.y -= dot * normal.y;
            wheelFwd.z -= dot * normal.z;
            wheelFwd.Normalise();
            CVectorPad wheelRight = CrossProduct(wheelFwd, normal);
            wheelRight.Normalise();
            if (canSteer) {
                CVectorPad oldFwd = wheelFwd;
                CVectorPad oldRight = wheelRight;
                wheelFwd.x = steerCos * oldFwd.x - steerSin * oldRight.x;
                wheelFwd.y = steerCos * oldFwd.y - steerSin * oldRight.y;
                wheelFwd.z = steerCos * oldFwd.z - steerSin * oldRight.z;
                wheelRight.x = steerSin * oldFwd.x + steerCos * oldRight.x;
                wheelRight.y = steerSin * oldFwd.y + steerCos * oldRight.y;
                wheelRight.z = steerSin * oldFwd.z + steerCos * oldRight.z;
            }

            m_aWheelColPoints[rightWheel].m_nSurfaceTypeA = SURFACE_WHEELBASE;
            f32 adhesion = traction * CSurfaceTable_GetAdhesiveLimit(&m_aWheelColPoints[rightWheel]);
            if (m_nEntityStatus == STATUS_PLAYER) {
                u8 surfaceB = m_aWheelColPoints[rightWheel].m_nSurfaceTypeB;
                f32 suspensionFactor = (1.0f - m_aWheelSuspHeights[rightWheel])
                                     * handling->m_fSuspensionForceLevel * 4.0f * suspensionBias;
                adhesion = adhesion * CSurfaceTable_GetWetMultiplier(surfaceB) * MinF(suspensionFactor, 2.0f);

                // Retail reuses the left wheel's surface for these handling-flag bonuses.
                u8 groupSurface = m_aWheelColPoints[leftWheel].m_nSurfaceTypeB;
                bool skipSecondBonus = false;
                if ((handling->m_nHandlingFlags & 0x200000) != 0) {
                    if (CSurfaceTable_GetAdhesionGroup(groupSurface) > 3) {
                        adhesion *= 2.5f;
                        skipSecondBonus = true;
                    }
                }
                if (!skipSecondBonus && (handling->m_nHandlingFlags & 0x100000) != 0 &&
                    CSurfaceTable_GetAdhesionGroup(groupSurface) > 3) {
                    adhesion *= 1.15f;
                }
            }

            s32 wheelState = (s32)m_aUnk804[rightWheel];
            if (CDamageManager_GetWheelStatus(&m_damageManager, rightWheel) == 1) {
                FUN_003e6c18(thrust, brake * brakeBias,
                             adhesion * m_damageManager.m_fWheelDamageEffect * tractionBias, this,
                             &wheelFwd.x, &wheelRight.x,
                             &contactSpeeds[rightWheel].x, &contactPoints[rightWheel].x,
                             m_nUnk7FC, (s8)rightWheel, &m_aWheelSkid[rightWheel],
                             &wheelState, 1);
            } else {
                FUN_003e6c18(thrust, brake * brakeBias, adhesion * tractionBias, this,
                             &wheelFwd.x, &wheelRight.x,
                             &contactSpeeds[rightWheel].x, &contactPoints[rightWheel].x,
                             m_nUnk7FC, (s8)rightWheel, &m_aWheelSkid[rightWheel],
                             &wheelState, 0);
            }
            FUN_003f34f0(this, &contactPoints[rightWheel].x);
            if (driveWheels && m_fGasPedal < 0.0f && wheelState == WHEEL_STATE_SPINNING) {
                wheelState = WHEEL_STATE_NORMAL;
            }
            m_aUnk804[rightWheel] = wheelState;
        }
    }

    if (!bFront) {
        if (m_doingBurnout != 0 && driveWheels &&
            (m_aUnk804[1] == WHEEL_STATE_SPINNING || m_aUnk804[3] == WHEEL_STATE_SPINNING)) {
            m_fTireTemperature += ms_fTimeStep * 0.001f;
            if (m_fTireTemperature > 3.0f) {
                m_fTireTemperature = 3.0f;
            }
        } else if (m_fTireTemperature > 1.0f) {
            f32 cool = PowF(0.995f, ms_fTimeStep);
            m_fTireTemperature = (m_fTireTemperature - 1.0f) * cool + 1.0f;
        }
    }

    if ((handling->m_nModelFlags & 0x2000000) != 0) {
        return;
    }

    if (m_aWheelTimer[leftWheel] <= 0.0f) {
        if (!driveWheels || acceleration == 0.0f) {
            m_aWheelSkidUnk[leftWheel] *= 0.95f;
        } else if (acceleration > 0.0f) {
            if (m_aWheelSkidUnk[leftWheel] < 1.0f) {
                m_aWheelSkidUnk[leftWheel] -= 0.1f;
            }
        } else if (m_aWheelSkidUnk[leftWheel] > -1.0f) {
            m_aWheelSkidUnk[leftWheel] += 0.05f;
        }
        m_aWheelSkid[leftWheel] += m_aWheelSkidUnk[leftWheel] * ms_fTimeStep;
    }

    if (m_aWheelTimer[rightWheel] <= 0.0f) {
        if (!driveWheels || acceleration == 0.0f) {
            m_aWheelSkidUnk[rightWheel] *= 0.95f;
        } else if (acceleration > 0.0f) {
            if (m_aWheelSkidUnk[rightWheel] < 1.0f) {
                m_aWheelSkidUnk[rightWheel] -= 0.1f;
            }
        } else if (m_aWheelSkidUnk[rightWheel] > -1.0f) {
            m_aWheelSkidUnk[rightWheel] += 0.05f;
        }
        m_aWheelSkid[rightWheel] += m_aWheelSkidUnk[rightWheel] * ms_fTimeStep;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00152e18);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (empty stub)
void Automobile_Stub_00153F28(void) __asm__("func_00153F28");
void Automobile_Stub_00153F28(void) {
}
#else
extern "C" void func_00153F28(void) {
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::ProcessBoatPropulsion(void) {
    f32 dirSign = 1.0f;
    f32* boatHandling = static_cast<f32*>(m_pBikeHandlingData);

    if (m_fGasPedal > 0.0f) {
        f32 thrust = boatHandling[0];
        CVectorPad force;
        force.x = thrust * m_matrix.up.x * ms_fTimeStep;
        force.y = thrust * m_matrix.up.y * ms_fTimeStep;
        force.z = thrust * m_matrix.up.z * ms_fTimeStep;
        CPhysical_ApplyMoveForce(force.x, force.y, force.z, this);
    } else if (m_fGasPedal < 0.0f) {
        f32 thrust = -boatHandling[0];
        dirSign = -1.0f;
        CVectorPad force;
        force.x = thrust * m_matrix.up.x * 0.75f * ms_fTimeStep;
        force.y = thrust * m_matrix.up.y * 0.75f * ms_fTimeStep;
        force.z = thrust * m_matrix.up.z * 0.75f * ms_fTimeStep;
        CPhysical_ApplyMoveForce(force.x, force.y, force.z, this);
    }

    f32 turnScale = 3000.0f / m_fTurnMass;
    if (turnScale >= 1.0f) {
        turnScale = 1.0f;
    }
    f32 turnFactor = boatHandling[1] * (m_fTurnMass * 0.0001f) * turnScale;
    s32 steerInput = CPad_GetSteeringLeftRight(GetPad(0));
    f32 steerForce = dirSign * 0.0078125f * (f32)steerInput * ms_fTimeStep * turnFactor;

    CVectorPad turnForce;
    turnForce.x = steerForce * m_matrix.right.x;
    turnForce.y = steerForce * m_matrix.right.y;
    turnForce.z = steerForce * m_matrix.right.z;

    CVectorPad turnPos;
    turnPos.x = m_vecCentreOfMass.x + m_matrix.up.x;
    turnPos.y = m_vecCentreOfMass.y + m_matrix.up.y;
    turnPos.z = m_vecCentreOfMass.z + m_matrix.up.z;

    CPhysical_ApplyTurnForce(turnForce.x, turnForce.y, turnForce.z,
                             turnPos.x, turnPos.y, turnPos.z, this);

    if (sqrtf_ee(m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                 m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y) > 0.05f) {
        UpdateWakeTrail(m_pUnk2CC, this);

        CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[m_nModelIndex];
        CColModel* colModel = modelInfo->GetColModel();
        f32* dimAdjust = static_cast<f32*>(m_pHandling168);

        CVectorPad localOff = colModel->m_boundBox.m_vecMin;
        localOff.x = 0.0f;
        localOff.y *= dimAdjust[0];
        localOff.z *= dimAdjust[1];

        CVectorPad worldOff;
        worldOff.x = m_matrix.up.x * localOff.y + m_matrix.at.x * localOff.z;
        worldOff.y = m_matrix.up.y * localOff.y + m_matrix.at.y * localOff.z;
        worldOff.z = m_matrix.up.z * localOff.y + m_matrix.at.z * localOff.z;

        CVectorPad pos;
        pos.x = m_matrix.pos.x + worldOff.x;
        pos.y = m_matrix.pos.y + worldOff.y;
        pos.z = m_matrix.pos.z + worldOff.z;

        u32 col = CTimeCycle_GetParticleColour(0.5f, 0.5f, D_00486838, 0xA0, 0xC4);

        CVectorPad vel;
        vel.x = -m_matrix.up.x;
        vel.y = -m_matrix.up.y;
        vel.z = -m_matrix.up.z;

        s32 rot1 = (s32)(FUN_004080b8() * 5.0f);
        s32 ang1 = (s32)(FUN_004080b8() * 90.0f);
        CParticle_AddParticleColor(1.25f, 0x2D, &pos, &vel, 0, &col, rot1, ang1, 1, 500);

        CVectorPad vel2;
        vel2.x = vel.x * 0.75f;
        vel2.y = vel.y * 0.75f;
        vel2.z = vel.z * 0.75f;

        s32 rot2 = (s32)(FUN_004080b8() * 30.0f);
        s32 ang2 = (s32)(FUN_004080b8() * 45.0f);
        CParticle_AddParticleColor(0.5f, 0x2C, &pos, &vel2, 0, &col, rot2, ang2, 3, 500);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_00153f30);
#endif

extern "C" void FUN_00154468(CAutomobile* self, s32 door) {
    if (CDamageManager_GetDoorStatus(&self->m_damageManager, door) != 3) {
        if (*((u8*)self->m_pHandlingData + 0xD1) & 1) {
            CDamageManager_SetDoorStatus(&self->m_damageManager, door, 3);
        } else {
            CDamageManager_SetDoorStatus(&self->m_damageManager, door, 2);
        }
    }
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAutomobile::ProcessAutoPilotRoute(void) {
    if ((m_nPhysicalFlags & 0xC000000000000000ULL) != 0) {
        return;
    }
    if (m_nEntityStatus == STATUS_ABANDONED ||
        m_nEntityStatus == STATUS_WRECKED) {
        return;
    }

    CAutoPilot* ap = &AutoPilot;
    if (ap->m_nCarMission == MISSION_NONE ||
        ap->m_nCarMission == MISSION_WAITFORDELETION ||
        ap->m_nCarMission == MISSION_STOP_FOREVER) {
        return;
    }

    CVector routeSpeed;
    routeSpeed.x = 0.0f;
    routeSpeed.y = 0.0f;
    routeSpeed.z = 0.0f;

    for (f32 t = 0.0f; t < 1.0f; t += 0.1f) {
        CVectorPad candidate;
        SamplePathController(t, ap, &candidate, &routeSpeed);
        candidate.z = m_matrix.pos.z;

        s16 count;
        CEntity* entities[4];
        f32 radius = CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel()->m_boundSphere.m_fRadius * 1.5f;
        CWorld::FindObjectsKindaColliding(&candidate, radius, 1, &count, 2, entities, 0, 1, 1, 0, 0);

        if (count == 0 || (count == 1 && entities[0] == this)) {
            CVectorPad savedPos = m_matrix.pos;
            SetPosn(candidate.x, candidate.y, savedPos.z);

            if (IsEntityInCurrentZone(this) != 0) {
                CVectorPad groundStart;
                groundStart.x = candidate.x;
                groundStart.y = candidate.y;
                groundStart.z = savedPos.z + 3.0f;
                groundStart.pad = 0.0f;
                CColPoint colPoint;
                CEntity* hitEntity = NULL;
                if (CWorld::ProcessVerticalLine(savedPos.z - 5.0f, &groundStart, &colPoint, &hitEntity,
                                                1, 0, 0, 0, 0, 0, NULL, 0) != 0) {
                    CVectorPad normal = colPoint.m_vecNormal;
                    if (normal.z <= 0.0f) {
                        normal.x = -normal.x;
                        normal.y = -normal.y;
                        normal.z = -normal.z;
                    }
                    f32 normalZ = normal.z;
                    if (normalZ == 0.0f) {
                        normalZ = 1.0f;
                    }
                    f32 height = GetDistanceFromCentreOfMassToBaseOfModel();
                    SetPosn(colPoint.m_vecPosition.x, colPoint.m_vecPosition.y,
                            colPoint.m_vecPosition.z + height / normalZ);

                    CAttachedMatrix mat(&m_matrix);
                    CVectorPad newUp = CrossProduct(normal, mat.m_matrix.right);
                    mat.m_matrix.up = newUp;
                    mat.m_matrix.at = normal;
                    mat.UpdateRW();
                    UpdateRW();
                }

                switch (ap->m_nCarMission) {
                case MISSION_CRUISE:
                    CCarCtrl_JoinCarWithRoadSystem(this);
                    return;
                case MISSION_RAMPLAYER_FARAWAY:
                case MISSION_RAMPLAYER_CLOSE:
                case MISSION_BLOCKPLAYER_FARAWAY:
                case MISSION_BLOCKPLAYER_CLOSE:
                case MISSION_BLOCKPLAYER_HANDBRAKESTOP: {
                    CVectorPad playerPos;
                    FindPlayerCoors(&playerPos);
                    CCarCtrl_JoinCarWithRoadSystemGotoCoors(this, &playerPos, 0);
                    return;
                }
                case MISSION_RAMCAR_FARAWAY:
                case MISSION_RAMCAR_CLOSE:
                case MISSION_BLOCKCAR_FARAWAY:
                case MISSION_BLOCKCAR_CLOSE:
                case MISSION_BLOCKCAR_HANDBRAKESTOP:
                    if (ap->m_pTargetCar != NULL) {
                        CVectorPad targetPos = ap->m_pTargetCar->GetPosition();
                        CCarCtrl_JoinCarWithRoadSystemGotoCoors(this, &targetPos, 0);
                        return;
                    }
                    // Fall through to coordinate missions when no target car.
                case MISSION_GOTOCOORDS:
                case MISSION_GOTOCOORDS_STRAIGHT:
                case MISSION_GOTOCOORDS_ACCURATE:
                case MISSION_GOTO_COORDS_STRAIGHT_ACCURATE: {
                    CVectorPad dest;
                    dest.x = ap->m_vecDestinationCoors.x;
                    dest.y = ap->m_vecDestinationCoors.y;
                    dest.z = ap->m_vecDestinationCoors.z;
                    dest.pad = 0.0f;
                    CCarCtrl_JoinCarWithRoadSystemGotoCoors(this, &dest, 0);
                    return;
                }
                }
                break;
            }

            SetPosn(savedPos.x, savedPos.y, savedPos.z);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile", FUN_001544e8);
#endif
