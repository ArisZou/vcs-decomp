#include "common.h"
#include "CVector.h"
#include "CWeapon.h"
#include "CEntity.h"
#include "CPed.h"
#include "CAutomobile.h"
#include "CBoat.h"
#include "CExplosion.h"
#include "CModelInfo.h"
#include "CObject.h"
#include "CSpecialCarEntity.h"
#include "CPlayerInfo.h"
#include "CPad.h"
#include "CStats.h"
#include "CParticle.h"
#include "CPool.h"
#include "CWorld.h"
#include "General.h"
#define CCAMERA_NO_RAW_CAMERA_GLOBAL
#include "CCamera.h"
#include "misc_0038e1f8.h"

struct CWeaponSpecialModels {
    u8 m_pad00[0x8A];                // 0x00..0x89
    u16 m_nExplosiveThingModel1;     // 0x8A
    u8 m_pad8C[0x32];                // 0x8C..0xBD
    u16 m_nExplosiveThingModel2;     // 0xBE
    u16 m_nExplosiveThingModel3;     // 0xC0
};

struct CWeaponEntityFlags1E0 {
    u8 m_pad00[0x1E0];               // 0x00..0x1DF
    union {
        u64 m_nFlags;                // 0x1E0..0x1E7
        struct {
            u64 m_nPad0_21 : 22;
            u64 m_bCollisionDamaged : 1; // bit 22
            u64 m_nPad23_25 : 3;
            u64 m_bFlag26 : 1;           // bit 26
            u64 m_nPad27_63 : 37;
        };
    };
};

extern "C" {
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern u32 m_snPreviousTimeInMilliseconds __asm__("D_004CD16C");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern s32 D_004CD558;
    extern u8** ms_modelInfoPtrs __asm__("D_00486518");
#ifndef NON_MATCHING
    extern u8 D_006F44D0[];
#endif
    extern s32 D_006F4CB0;
    extern f32 D_00488038;
    extern f32 D_0048803C;
    extern f32 D_00488040;
    extern f32 D_00488044;
    extern f32 D_00488048;
    extern f32 D_0048804C;
    extern u16 D_0048A560[];
    extern u8 D_004E4A78[];
    extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
    extern void* gAnimManager __asm__("D_0048F048");
    extern s32 CGame_nastyGame __asm__("D_00489F80");
    extern u32* ms_pPedPool __asm__("D_00487A94");
    extern f32 DMAudio __asm__("D_00520D60");
    extern u32 D_004CD460;
    extern u32 SeagullsKilled __asm__("D_004CD4AC");
    extern u32 D_0051E280;
    extern CVectorPad D_0051E270;
    extern u32 D_0051E27C;
    extern tParticleSystemData* gParticleData __asm__("D_0070F318");
    extern u32 CCoronas_MoonSize __asm__("D_004878B4");
    extern f32 D_00488030;
    extern f32 D_00488034;
    extern u32 D_0048802C;
    extern u32 CWorld_bIncludeDeadPeds __asm__("D_004CD180");
    extern void* CWorld_pIgnoreEntity __asm__("D_004CD184");
    extern u8 D_004CD2D2;
    extern u32 D_004CD46C;
    extern u32 D_004CD49C;
    extern u32 CWeapon_PhotographFrameCounter __asm__("D_00481CF4");
    extern u32 CWeapon_bPhotographHasBeenTaken __asm__("D_00481CF8");
    extern u32* ms_pVehiclePool __asm__("D_00487A98");
    extern u8 AudioManager[] __asm__("D_00514A90");
    extern u8 TheCamera_m_PlayerWeaponMode_Mode __asm__("D_006F4CC0");
    extern u8* gWeaponModels __asm__("D_00486560");
    extern CColModel D_004E67F0;
    extern u32 m_FrameCounter __asm__("D_004CD124");
    extern u8* D_006EDF3C;
    extern u8 gScriptNetContext[] __asm__("D_006EDEC0");
    extern u8 func_00474108[];
    extern u8 func_00470C20[];
    extern u8 D_0051E250;
    extern CColPoint gTempColPoint __asm__("D_004E52B0");
    extern f32 D_00488028;
    extern f32 D_00488024;
    extern f32 D_00488020;
    extern u32 D_00486D9C;
    extern u32 D_00486DA0;
    extern u8 D_0051E1F8;
    extern u8 D_0051E248;
    extern u8 D_0051E230;
    extern u32 CStats_BulletsThatHit __asm__("D_004CD474");

    void FUN_002200c0(void* ent1, void* ent2);
    void FUN_001977c0(void* ent);
    void FUN_001d1930(void* ped);
    void CPad_Clear(void* pad, s32 a) __asm__("FUN_002837f0");
    void* FUN_00218990(void* ped);
    void FUN_001ffe90(void* ped, s32 wt, s32 ammo, s32 flag);
    void FUN_00200238(void* ped, s32 wt);
    s32 CWorld_GetIsLineOfSightClear(void* p1, void* p2, s32 b, s32 v, s32 p, s32 o, s32 d, s32 st) __asm__("FUN_0018fc88");
    void AddProjectile(f32 dist, void* ent, s32 wt, void* pos, s32 b) __asm__("FUN_0017f008");
    CEntity* CWorld_TestSphereAgainstWorld(f32 r, void* pos, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) __asm__("FUN_00197908");
    void RemoveNotAdd(void* ent, s32 wt, void* pos) __asm__("FUN_00181170");
    s32 Using3rdPersonMouseCam(void* cam) __asm__("FUN_002a2e30");
    void Find3rdPersonCamTargetVector(f32 range, void* cam, void* p1, void* p2, void* p3) __asm__("FUN_00376ed8");
    void FUN_002edcd8(void* col, void* outPos, s32 a);
    void FUN_00179708(void* ent, s32 wt, void* p1, void* p2);
    s32 IsPedInControl(void* ped) __asm__("FUN_001fd9e0");
    void CPed_SetFlee(void* ped, void* target, s32 time) __asm__("FUN_00205c20");
    void DirectlyEnqueueSample(void* snd, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) __asm__("FUN_002a9030");
    void CWeapon_DoBulletImpact(CWeapon* weap, CEntity* shooter, CEntity* victim,
                                CVectorPad* source, CVectorPad* target,
                                CColPoint* colPoint, CVector2D* ahead, s32 waterHit) __asm__("FUN_002c6460");
    s32 CheckBulletHitEmpireAircraft(void* p1, void* p2, void* outPos, s32 a, s32 b) __asm__("FUN_002eb720");
    void CPad_StartShake(void* pad, s16 a, u32 b) __asm__("FUN_00283908");
    void CGlass_BreakGlassInRadius(f32 r, void* pos) __asm__("FUN_001305f8");
    s32 CPed_IsGangMember(void* ped) __asm__("FUN_0020c320");
    s32 CheckEntityFlagBit(void* ped1, void* ped2) __asm__("FUN_0030ae70");
    CColModel* AnimatePedColModelSkinnedWorld(CBaseModelInfo* mi, void* clump) __asm__("FUN_003291b8");
    u32 FUN_001fbaf8(void* col, void* dir);
    s32 IsPedInVehicle(void* ped) __asm__("FUN_00219d50");
    void CPed_ReactToAttack(void* ped1, void* ped2) __asm__("FUN_002201a0");
    void CAutomobile_RemoveOccupant(void* veh, s32 wt, u32 dir, void* ped, s32 a) __asm__("FUN_003f0a58");
    void CPhysical_ApplyMoveForce(f32 x, f32 y, f32 z, void* phys) __asm__("FUN_00347d20");
    void CPed_SetFall(void* ped, s32 time, u32 anim, s32 a) __asm__("FUN_002022f0");
    void CPed_SetTaskTargetEntity(void* ped1, void* ped2) __asm__("FUN_00218478");
    s32 CVehicle_IsLawEnforcementVehicle(void* veh) __asm__("FUN_003ea160");
    s32 CWanted_WorkOutPolicePresence(f32 dist, void* pos) __asm__("FUN_003aafb0");
    void CPed_SetWantedLevelNoDrop(void* ped, s32 a) __asm__("FUN_002379e0");
    void SetPedObjectiveWithTarget(void* ped, s32 a, void* tgt) __asm__("FUN_003bb670");
    void SetPedObjective(void* ped, s32 a) __asm__("FUN_003bb4e0");
    void FUN_001330d0(f32 dmg, void* obj, s32 a);
    void FUN_0021fb38(void* tgt, void* ped);
    void FUN_00167ed0(void* p1, void* p2, s32 wt, void* ent);
    f32 Acos(f32 x) __asm__("FUN_0044a448");
    void SetAttackTimer(void* ped, u32 snd) __asm__("FUN_00203a98");
    void CGlass_WasGlassHitByBullet(void* ent, void* pos) __asm__("FUN_0012f2e0");
    s32 RpAnimBlendClumpGetFirstAssociation(void* clump, s32 flag) __asm__("FUN_00178828");
    void* CAnimManager_BlendAnimation(f32 speed, void* mgr, void* clump, s32 group, s32 animId) __asm__("FUN_00225148");
    void CAnimBlendAssociation_SetCurrentTime(s32 a, void* assoc) __asm__("FUN_0018eb70");
    s32 FUN_001d5878(void* ped1, void* ped2, s32* outFlag);
    void* CPed_AddAnimation(void* ped, void* clump, s32 group, s32 animId) __asm__("FUN_00215928");
    void CPed_HandleDamage(void* ped) __asm__("FUN_00219ff8");
    s32 GetLookingLRBFirstPerson(void* cam) __asm__("FUN_00377468");
    s32 FUN_00377520(void* cam);

    s32 CWeapon_FireInstantHitFromCar(CWeapon* weap, CVehicle* vehicle, s32 left, s32 right) __asm__("FUN_002cb7c0");
    u32 CPed_GetLocalDirection(f32 heading, f32* dir) __asm__("FUN_001fbaf8");
    void CPed_InflictDamageFromDriveBy(f32 dmg, CPed* ped, CEntity* attacker, s32 weaponType,
                                       s32 piece, s32 localDir, s32 arg6) __asm__("FUN_001d7940");
    void CEntity_DamageFromDriveBy(f32 dmg, CEntity* entity, CEntity* attacker,
                                   s32 weaponType, CVectorPad* position) __asm__("FUN_003e80a0");
    void CWeapon_DoDoomAiming(CEntity* shooter, CVectorPad* source, CVectorPad* target) __asm__("FUN_002cd288");
    void CWeapon_DoTankDoomAiming(CEntity* shooter, CEntity* driver, CVectorPad* source, CVectorPad* target) __asm__("FUN_002cd5f8");
    void CWeapon_DoDriveByAutoAiming(CEntity* driver, CVehicle* vehicle,
                                     CVectorPad* source, CVectorPad* target) __asm__("FUN_002cda88");
    void CWeapon_MakePedsJumpAtShot(CEntity* shooter, CVectorPad* start, CVectorPad* end) __asm__("FUN_002cfea8");
    CParticle* CParticle_AddParticleColor(f32 a, s32 b, void* c, void* d, s32 e, void* f, s32 g, s32 h, s32 i) __asm__("FUN_001e9078");
    s32 Mul64(u32 a, s32 b) __asm__("FUN_00443bc8");
    f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648");
    f32 GameCos(f32 x) __asm__("FUN_0044a0e0");
    f32 GameSin(f32 x) __asm__("FUN_0044a2d0");
    f32 Tan(f32 x) __asm__("FUN_0044a3c0");
    void FUN_001ebcf0(void* node, void* prev, void* list);
    void FUN_00169098(void* p, void* d, s32 a);
    void CEventList_RegisterEvent(s32 type, s32 subtype, void* ent1, void* ent2, s32 time) __asm__("FUN_002792c0");
    f32 CGeneral_GetAngleBetweenPoints(f32 x1, f32 y1, f32 x2, f32 y2) __asm__("FUN_003690b0");
    s32 IsPowerupFlag0Set(void* ped) __asm__("FUN_00239420");
    void CWeapon_ProcessShotgunPellets(f32 angle, s32 weaponType, CEntity* shooter,
                                       CVectorPad* fireSource, s32 quadDmg, s32 unused)
        __asm__("FUN_002c7c28");
    void FUN_002839d0(f32 x, f32 y, f32 z, void* pad, s32 a, s32 b);
    void FUN_00319878(void* p1, void* p2);
    s32 CSprite_CalcScreenCoors(void* col, void* ent, f32* outDist, void* outMat, s32 a) __asm__("FUN_0039fc48");
    void CCoronas_RegisterCorona(f32 a, f32 b, s32 c, f32 d, void* e, s32 f, s32 g, s32 h, s32 i, void* j, s32 k, s32 l) __asm__("FUN_0027dd10");
    void FUN_003c11e8(void* ent, s32 wt, void* pos, void* vel, s32 b);
    void CamShakeNoPos(f32 a, void* cam) __asm__("FUN_00376988");
    void CWorld_FindObjectsInRange(f32 r, void* pos, s32 a, s16* outCount, s32 maxCount, void** outEnts, s32 b, s32 c, s32 d) __asm__("FUN_00194858");
    s32 CPed_IsFacingEntity(f32 angle, void* ent1, void* ent2) __asm__("FUN_002fce00");
    f32 Collision_DistToLine(void* p1, void* p2, void* pt) __asm__("FUN_00129ef0");
    s32 FUN_001cfce0(void* ent);
    void CPed_TransformToNode(void* ped, void* outPos, s32 bone) __asm__("FUN_001d8e20");

    s32 WeaponInfoHasFlag(void* info, s32 flag) __asm__("FUN_00476098");
    void CAnimManager_Alloc(s32 arg) __asm__("FUN_0046fe00");
    void FUN_00179650(void);
    void FUN_002e0fc8(void);
    void ProjectileInfoInitialise(void) __asm__("FUN_0017efa8");
    void BulletInfoInitialise(void) __asm__("FUN_003c11b0");
    void FUN_00179b58(void);
    void FUN_002e23a0(void);
    void UpdateProjectiles(void) __asm__("FUN_00181208");
    void FUN_003c1348(void);
    void CBaseModelInfo_AddRef(u8* mi) __asm__("FUN_001ceb00");
    void CBaseModelInfo_RemoveRef(u8* mi) __asm__("FUN_001ceb28");
#ifndef NON_MATCHING
    void* FUN_0024a430(void);
#endif
    s32 IsPedPlayer(void* ped) __asm__("FUN_0020c310");
    s32 FUN_0020c310_2(void* ped, s32 flag);
    void* FUN_003f3968(void* veh, s32 idx);
    void* GetPad(s32 pad) __asm__("FUN_002852a8");
    s32 CPad_GetLookLeft(void* pad) __asm__("FUN_00285940");
    s32 CPad_GetLookRight(void* pad) __asm__("FUN_00285ab0");
    s32 FUN_00285f20(void* pad);
    s32 FUN_002c1bb0(CWeapon* weap, void* entity, s32 a, s32 b);
    s32 CWeapon_FireFromCar(CWeapon* weap, CVehicle* vehicle, s32 left, s32 right) __asm__("FUN_002c1bb0");
    void CWeapon_DoPassengerDriveBy(CVehicle* vehicle, CPed* ped, void* animGroup) __asm__("FUN_002cf078");
    void FUN_002cf908(void* veh);
    void DMAudio_PlayOneShot(f32 arg0, f32 arg1, void* arg2, s32 arg3, s32 arg4) __asm__("FUN_002fa458");
    void CPickups_RemoveSameSlotWeaponPickups(s32 weaponType) __asm__("FUN_001e2d20");
    CAnimBlendAssociation* RpAnimBlendClumpGetAssociation(void* clump, s32 animId) __asm__("FUN_001787e8");
    CAnimBlendAssociation* CAnimManager_AddAnimation(void* mgr, void* clump, s32 group, s32 animId) __asm__("FUN_00224fd0");
    void* ClumpHasAnimAssociation(void* mgr, void* clump, s32 animId) __asm__("FUN_00225978");
    CPlayerInfo* CPlayerPed_GetPlayerInfoForThisPlayerPed(void* ped) __asm__("FUN_00237fb0");
    s32 GetVehicleAppearance(void* veh) __asm__("FUN_003e6938");
    void CParticle_AddParticle(s32 a, s32 b, void* c, void* d, s32 e, s32 f, s32 g, s32 h, s32 i) __asm__("FUN_001e9040");
    void CPointLights_AddLight(f32 a, f32 b, f32 c, s32 d, s32 e, void* f, void* g, s32 h, s32 i) __asm__("FUN_0040e1d0");
    s32 CWaterLevel_GetWaterLevel(f32 x, f32 y, f32 z, f32* outZ, s32 unk) __asm__("FUN_0026ee50");
    s32 CWaterLevel_GetWaterLevel(f32 x, f32 y, f32 z, f32* outWaterLevel, s32 checkWaves) __asm__("FUN_0026ee50");
    void PlayOneShotScriptObject(s32 type, void* pos, s32 unk) __asm__("FUN_00154c38");
    u32 CPed_GetLocalDirectionOffset(void* ped, void* dir) __asm__("FUN_001fbbf0");
    s32 CheckPedTaskState(void* ped) __asm__("FUN_002190c8");
    void FUN_001d19e8(void* ped);
    f32 sqrtf(f32 x);
    void CPed_InflictDamage(f32 dmg, void* ped, s32 a, s32 b, s32 c, s32 d, s32 e) __asm__("FUN_001d7940");
    s32 CEntity_GetIsOnScreen(void* ent) __asm__("FUN_003c4318");
    void FUN_003e80a0(f32 dmg, void* veh, s32 a, s32 b, void* c);
    void SetEvasiveDive(void* ped, void* ent, s32 a) __asm__("FUN_00209cd0");
    void CExplosion_AddExplosion(void* ent, void* owner, s32 type, void* pos, s32 a, s32 b, s32 c, s32 d) __asm__("FUN_002e1140");
    void SetFrictionMoveSpeed(void* phys, void* vec) __asm__("FUN_003562c0");
    void CPhysical_AddToMovingList(void* phys) __asm__("FUN_00347c28");
    void CColPoint_Assign(CColPoint* dst, const CColPoint* src) __asm__("FUN_00108d58");
    void FUN_003931d0(CColLine* colLine, const CVectorPad* p1, const CVectorPad* p2);
    void* GetAnimHierarchyFromSkinClump(void* clump) __asm__("FUN_0019b478");
    s32 RpHAnimIDGetIndex(void* anim, s32 bone) __asm__("FUN_0024e880");
    u8* RpHAnimHierarchyGetMatrixArray(void* anim) __asm__("FUN_0024e878");
    void TransformPoints4f(void* out, void* in, s32 count, void* mat) __asm__("FUN_00175338");
    void CColSphere_Set(f32 r, void* sphere, void* pos, s32 a, s32 b) __asm__("FUN_0031a1e0");
    s32 FUN_0012a038(const CColLine* line, const CColSphere* sphere, CColPoint* point, f32* dist);
    s32 CCollision_TestLineOfSightSurface(const CColLine* line, const CMatrix* mat, CColModel* model, u8 surfaceFilter) __asm__("FUN_002bab80");
    s32 FUN_003f48c0(void* dmg, s32 panel);
    s32 FUN_003f4778(void* dmg, s32 panel);
    void FUN_00137ee0(void* veh, s32 a, s32 b, s32 c);
    s32 CWorld_ProcessLineOfSight(void* p1, void* p2, void* colPoint, void* entity, s32 b, s32 v, s32 p, s32 o, s32 d, s32 st, s32 ig, s32 rp, s32 unk) __asm__("FUN_001908c0");

#ifdef NON_MATCHING
    CWeapon* CWeapon_Construct(CWeapon* weap, s32 type, s32 ammo) __asm__("FUN_002c0ce8");
    void CWeapon_InitialiseWeapons(void) __asm__("FUN_002c0d40");
    void CWeapon_UpdateWeapons(void) __asm__("FUN_002c0d88");
    void CWeapon_Initialise(CWeapon* weap, u32 type, s32 ammo) __asm__("FUN_002c0dc0");
    void CWeapon_Shutdown(CWeapon* weap) __asm__("FUN_002c0ec0");
    void CWeapon_ClearDetonatorAmmo(CPed* ped) __asm__("FUN_002c1b18");
#endif
    CWeapon* FUN_002c0ce8(CWeapon* weap, s32 type, s32 ammo);
    void FUN_002c0d40(void);
    void FUN_002c0d88(void);
    void FUN_002c0dc0(CWeapon* weap, u32 type, s32 ammo);
    void FUN_002c0ec0(CWeapon* weap);
    s32 CWeapon_Fire(CWeapon* weap, CEntity* shooter, CVectorPad* fireSource) __asm__("FUN_002c0f98");
#ifndef NON_MATCHING
    void FUN_002c1b18(void* ped);
#endif
    s32 CWeapon_CheckWaterHit(CWeapon* weap, const CVector* start, const CVector* end, CColPoint* colPoint, s32 checkBetter) __asm__("FUN_002c3ce8");
    void FUN_002c5320(s32 wt, CVector* p1, CVector* p2, u16 count, void* ent, void* vel2d, s32 a, s32 b);
#ifdef NON_MATCHING
    void CWeapon_NoOp(void) __asm__("FUN_002c5aa8");
#else
    void FUN_002c5aa8(void);
#endif
    void FUN_002c5ab0(f32 scale, void* ent, void* pos, CVector* dir);
    void FUN_002c5c78(void* ent, CVector* pos);
    void FUN_002c6060(u8* colPoint, CVector* origin);

    void CWeapon_AddGunEffects(s32 weaponType, CVector* source, CVector* target, u16 firingRate,
                               CEntity* shooter, CVector2D* velocity, s32 hasTurn, s32 hasVel) __asm__("FUN_002c5320");
    void CWeapon_AddGunshell(f32 size, CEntity* shooter, CVectorPad* source, CVectorPad* direction) __asm__("FUN_002c5ab0");
    void CWeapon_RemoveBulletTrace(CEntity* shooter, CVector* source) __asm__("FUN_002c5c78");
    void CWeapon_AddBulletImpactFx(CColPoint* colPoint, CVector* origin) __asm__("FUN_002c6060");
    void CWeapon_GenerateFlameThrowerParticles(CVectorPad* pos, CVectorPad* dir) __asm__("FUN_002c9d70");
    s32 CWeapon_LaserScopeDot(CWeapon* weap, CVectorPad* outScreenPos, f32* outSize) __asm__("FUN_002ca5a8");
    void FUN_002cdfb0(CWeapon* weap);
    void CWeapon_Update(CWeapon* weap, s32 audioEntity, CPed* ped) __asm__("FUN_002ce018");
    void FireOneInstantHitRound(CVectorPad* source, CVectorPad* target, s32 damage) __asm__("FUN_002ce4a0");
    s32 CWeapon_IsTypeMelee(CWeapon* weap) __asm__("FUN_002cea70");
    bool CWeapon_IsType2Handed(CWeapon* weap) __asm__("FUN_002cea98");
    s32 FUN_002ceb08(CWeapon* weap);
    s32 CWeapon_IsFirearm(CWeapon* weap) __asm__("FUN_002ceb08");
#ifdef NON_MATCHING
    CPed* CVehicle_FindPlayerOccupant(CVehicle* vehicle) __asm__("FUN_002ceb30");
#else
    void* FUN_002ceb30(void* veh);
#endif
    void CWeapon_DoDriverDriveBy(CAutomobile* vehicle) __asm__("FUN_002cebe0");
    void CWeapon_DoPassengerDriveBy(CVehicle* vehicle, CPed* ped, void* animGroup) __asm__("FUN_002cf078");
    void CBoat_DoDriveByShootings(CBoat* boat) __asm__("FUN_002cf4a8");
#ifdef NON_MATCHING
    void CVehicle_DoPassengerDriveBy678(CVehicle* vehicle) __asm__("FUN_002cf818");
    void CVehicle_DoPassengerDriveBy824(CVehicle* vehicle) __asm__("FUN_002cf840");
    void CBoat_ProcessGun(CBoat* boat) __asm__("FUN_002cf868");
#else
    void FUN_002cf818(void* veh);
    void FUN_002cf840(void* veh);
    void FUN_002cf868(void* veh);
#endif
    void CBoat_FireGun(CBoat* boat) __asm__("FUN_002cf908");
#ifdef NON_MATCHING
    void CWeapon_FireVehicleProjectile(CVehicle* vehicle) __asm__("FUN_002cfdf8");
#else
    void FUN_002cfdf8(void* veh);
#endif
    void FUN_002cfea8(void* ent, CVector* p1, CVector* p2);
    void CWeapon_BlowUpExplosiveThings(CEntity* thing) __asm__("FUN_002d00b8");
    void FUN_002d00b8(void* ent);
    s32 FUN_002d0320(CWeapon* weap);
    void FUN_002d0350(void** ent, void* mat, CVector* p1, CVector* p2);
#ifdef NON_MATCHING
    s32 CWeapon_CanUseSniperZoom(CPed* ped) __asm__("FUN_002d07f0");
#else
    s32 FUN_002d07f0(void* ped);
#endif
    s32 FUN_002d0870(void* p1, void* p2, void* colPoint, void* entity, s32 unk1, s32 unk2, s32 b, s32 v, s32 p, s32 o, s32 d, s32 unk3, s32 ig, s32 rp);
    s32 CWeapon_ProcessLineOfSight(CVectorPad* p1, CVectorPad* p2, CColPoint* colPoint,
                                   CEntity** entity, s32 weaponType, CEntity* shooter,
                                   s32 b, s32 v, s32 p, s32 o, s32 d, s32 unk, s32 ig, s32 rp)
        __asm__("FUN_002d0870");
    void CWeapon_CheckForShootingVehicleOccupant(CEntity** ent, CColPoint* colPoint,
                                                 CVectorPad* p1, CVectorPad* p2)
        __asm__("FUN_002d0350");

    f32 GameSin(f32 angle) __asm__("FUN_0044a2d0");
    f32 GameCos(f32 angle) __asm__("FUN_0044a0e0");
    CWeaponInfo* GetWeaponInfoForType(s32 weaponType) __asm__("FUN_00407120");
    CEntity* CPed_GetSeekTarget(CEntity* ped) __asm__("FUN_00218990");
    void CPed_ReactToPointGun(CEntity* threat, CEntity* shooter) __asm__("FUN_002200c0");
    void CPed_GiveWeapon(CPed* ped, s32 weaponType, s32 ammo, s32 flag) __asm__("FUN_001ffe90");
    void CPed_SetCurrentWeapon(CPed* ped, s32 weaponType) __asm__("FUN_00200238");
    void CPed_Say(CPed* ped, s32 soundId) __asm__("FUN_00174a90");
    void CPed_ResetAimState(CPed* ped) __asm__("FUN_001d1930");
    void DMAudio_PlayOneShot(f32 arg0, f32 arg1, void* audioPtr, s32 audioEntityId, s32 soundId) __asm__("FUN_002fa458");
    void CWeapon_Reload(CWeapon* weap) __asm__("FUN_002cdfb0");
    s32 CWeapon_FireMelee(CWeapon* weap, CEntity* shooter, CVectorPad* source) __asm__("FUN_002c1d80");
    s32 CWeapon_FireProjectile(f32 power, CWeapon* weap, CEntity* shooter, CVectorPad* source) __asm__("FUN_002c9660");
    s32 CWeapon_FireInstantHit(CWeapon* weap, CEntity* shooter, CVectorPad* source, CVehicle* veh, CVectorPad* p1, CVectorPad* p2) __asm__("FUN_002c3e48");
    s32 CWeapon_FireShotgun(CWeapon* weap, CEntity* shooter, CVectorPad* source) __asm__("FUN_002c9190");
    s32 CWeapon_FireAreaEffect(CWeapon* weap, CEntity* shooter, CVectorPad* source) __asm__("FUN_002ca078");
    s32 CWeapon_FireSniper(CWeapon* weap, CEntity* shooter) __asm__("FUN_002ca880");
    s32 CWeapon_FireM16_1stPerson(CWeapon* weap, CEntity* shooter) __asm__("FUN_002cb1d0");
    s32 CWeapon_TakePhotograph(CWeapon* weap, CEntity* shooter) __asm__("FUN_002cac30");
    void CWorld_UseDetonator(CEntity* shooter) __asm__("FUN_001977c0");
}

#ifdef NON_MATCHING
CWeapon* CWeapon_Construct(CWeapon* weap, s32 type, s32 ammo) {
    weap->unk0 = 0;
    weap->m_eWeaponState = 0;
    weap->m_nAmmoInClip = 0;
    weap->m_eWeaponType = type;
    weap->m_nAmmoTotal = (ammo > 99999) ? 99999 : ammo;
    CWeapon_Reload(weap);
    weap->m_nTimer = 0;
    weap->m_bAddRotOffset = 0;
    return weap;
}
#else
CWeapon* FUN_002c0ce8(CWeapon* weap, s32 type, s32 ammo) {
    weap->unk0 = 0;
    weap->m_eWeaponState = 0;
    weap->m_nAmmoInClip = 0;
    weap->m_eWeaponType = type;
    weap->m_nAmmoTotal = (ammo > 99999) ? 99999 : ammo;
    FUN_002cdfb0(weap);
    weap->m_nTimer = 0;
    weap->m_bAddRotOffset = 0;
    return weap;
}
#endif

#ifdef NON_MATCHING
void CWeapon_InitialiseWeapons(void) {
    FUN_00179650();
    FUN_002e0fc8();
    ProjectileInfoInitialise();
    BulletInfoInitialise();
    D_004CD558 = 0;
}
#else
void FUN_002c0d40(void) {
    FUN_00179650();
    FUN_002e0fc8();
    ProjectileInfoInitialise();
    BulletInfoInitialise();
    D_004CD558 = 0;
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/weapon", func_002C0D80);

#ifdef NON_MATCHING
void CWeapon_UpdateWeapons(void) {
    FUN_00179b58();
    FUN_002e23a0();
    UpdateProjectiles();
    FUN_003c1348();
}
#else
void FUN_002c0d88(void) {
    FUN_00179b58();
    FUN_002e23a0();
    UpdateProjectiles();
    FUN_003c1348();
}
#endif

#ifdef NON_MATCHING
void CWeapon_Initialise(CWeapon* weap, u32 type, s32 ammo) {
    if (type > 0x35) {
        type = 0;
        ammo = 0;
    }
    weap->unk0 = 0;
    weap->m_eWeaponState = 0;
    weap->m_nAmmoInClip = 0;
    weap->m_eWeaponType = type;
    weap->m_nAmmoTotal = (ammo > 99999) ? 99999 : ammo;
    CWeapon_Reload(weap);
    weap->m_nTimer = 0;
    s32 modelId1 = GetWeaponInfoForType(weap->m_eWeaponType)->m_nModelId;
    s32 modelId2 = GetWeaponInfoForType(weap->m_eWeaponType)->m_nModelId2;
    if (modelId1 != -1) {
        u8* modelInfo = (modelId1 < ms_numModelInfos) ? ms_modelInfoPtrs[modelId1] : NULL;
        CBaseModelInfo_AddRef(modelInfo);
    }
    if (modelId2 != -1) {
        u8* modelInfo = (modelId2 < ms_numModelInfos) ? ms_modelInfoPtrs[modelId2] : NULL;
        CBaseModelInfo_AddRef(modelInfo);
    }
}
#else
void FUN_002c0dc0(CWeapon* weap, u32 type, s32 ammo) {
    if (type > 0x35) {
        type = 0;
        ammo = 0;
    }
    weap->unk0 = 0;
    weap->m_eWeaponState = 0;
    weap->m_nAmmoInClip = 0;
    weap->m_eWeaponType = type;
    weap->m_nAmmoTotal = (ammo > 99999) ? 99999 : ammo;
    FUN_002cdfb0(weap);
    weap->m_nTimer = 0;
    s32 m1 = *(s32*)((u8*)GetWeaponInfoForType(weap->m_eWeaponType) + 0x60);
    s32 m2 = *(s32*)((u8*)GetWeaponInfoForType(weap->m_eWeaponType) + 0x64);
    if (m1 != -1) {
        u8* mi = (m1 < ms_numModelInfos) ? ms_modelInfoPtrs[m1] : NULL;
        CBaseModelInfo_AddRef(mi);
    }
    if (m2 != -1) {
        u8* mi = (m2 < ms_numModelInfos) ? ms_modelInfoPtrs[m2] : NULL;
        CBaseModelInfo_AddRef(mi);
    }
}
#endif

#ifdef NON_MATCHING
void CWeapon_Shutdown(CWeapon* weap) {
    s32 modelId1 = GetWeaponInfoForType(weap->m_eWeaponType)->m_nModelId;
    s32 modelId2 = GetWeaponInfoForType(weap->m_eWeaponType)->m_nModelId2;
    if (modelId1 != -1) {
        u8* modelInfo = (modelId1 < ms_numModelInfos) ? ms_modelInfoPtrs[modelId1] : NULL;
        CBaseModelInfo_RemoveRef(modelInfo);
    }
    if (modelId2 != -1) {
        u8* modelInfo = (modelId2 < ms_numModelInfos) ? ms_modelInfoPtrs[modelId2] : NULL;
        CBaseModelInfo_RemoveRef(modelInfo);
    }
    weap->m_eWeaponType = 0;
    weap->m_eWeaponState = 0;
    weap->m_nAmmoTotal = 0;
    weap->m_nAmmoInClip = 0;
    weap->m_nTimer = 0;
}
#else
void FUN_002c0ec0(CWeapon* weap) {
    s32 m1 = *(s32*)((u8*)GetWeaponInfoForType(weap->m_eWeaponType) + 0x60);
    s32 m2 = *(s32*)((u8*)GetWeaponInfoForType(weap->m_eWeaponType) + 0x64);
    if (m1 != -1) {
        u8* mi = (m1 < ms_numModelInfos) ? ms_modelInfoPtrs[m1] : NULL;
        CBaseModelInfo_RemoveRef(mi);
    }
    if (m2 != -1) {
        u8* mi = (m2 < ms_numModelInfos) ? ms_modelInfoPtrs[m2] : NULL;
        CBaseModelInfo_RemoveRef(mi);
    }
    weap->m_eWeaponType = 0;
    weap->m_eWeaponState = 0;
    weap->m_nAmmoTotal = 0;
    weap->m_nAmmoInClip = 0;
    weap->m_nTimer = 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CWeapon_Fire(CWeapon* weap, CEntity* shooter, CVectorPad* fireSource) {
    CPed* shooterPed = (shooter != NULL && shooter->IsPed()) ? static_cast<CPed*>(shooter) : NULL;
    if (shooterPed != NULL) {
        if (weap->m_eWeaponType < 0x20 && ((1U << (u32)weap->m_eWeaponType) & 0x7F000U) != 0) {
            shooterPed->m_nPedFlags2 &= ~0x40000000ULL;
        }
    }
    if (weap->m_eWeaponType == 0x27) {
        return 0;
    }
    CVectorPad localSource;
    CVectorPad* source = fireSource;
    if (fireSource == NULL) {
        localSource = shooter->m_matrix * CVectorPad(0.0f, 0.0f, 0.6f);
        source = &localSource;
    }
    if (shooterPed != NULL && shooterPed->m_pMyVehicle != NULL) {
        CVehicle* shooterVehicle = shooterPed->m_pMyVehicle;
        source->x += ms_fTimeStep * shooterVehicle->m_vecFrictionMoveSpeed.x;
        source->y += ms_fTimeStep * shooterVehicle->m_vecFrictionMoveSpeed.y;
        source->z += ms_fTimeStep * shooterVehicle->m_vecFrictionMoveSpeed.z;
    }
    if (weap->m_bAddRotOffset != 0) {
        f32 angle = 0.0f;
        if (-shooter->GetForward().x != 0.0f || shooter->GetForward().y != 0.0f) {
            angle = CVectorAtan2(-shooter->GetForward().x, shooter->GetForward().y);
        }
        f32 rad = angle * 57.295776f * 0.017453216f;
        source->x += -GameSin(rad) * 0.15f;
        source->y += GameCos(rad) * 0.15f;
    }
    if (weap->m_eWeaponState != 0 && weap->m_eWeaponState != 1) {
        return 0;
    }
    if (shooterPed != NULL && shooterPed->m_pPointGunAt != NULL && shooterPed->m_pPointGunAt->IsPed()) {
        CPed_ReactToPointGun(shooterPed->m_pPointGunAt, shooter);
    }
    CWeaponInfo* weaponInfo = GetWeaponInfoForType(weap->m_eWeaponType);
    if (weaponInfo->m_eWeaponFire == 0) {
        if (weap->m_eWeaponState != 1) {
            weap->m_eWeaponState = 1;
            weap->m_nTimer = m_snTimeInMilliseconds + GetWeaponInfoForType(weap->m_eWeaponType)->m_nReload;
            if (shooterPed != NULL && weap->m_eWeaponType != 0xB) {
                DMAudio_PlayOneShot((f32)(weap->m_eWeaponType << 8), 1.0f, &DMAudio, shooterPed->m_audioEntityId, 0xBD);
            }
        }
        CWeapon_FireMelee(weap, shooter, source);
        if (weap->m_eWeaponType == 0 || weap->m_eWeaponType == 6) return 1;
        return 0;
    }
    if (weap->m_nAmmoInClip < 1) {
        if (weap->m_nAmmoTotal < 1 || weap->m_eWeaponState == 2) {
            return 0;
        }
        CWeapon_Reload(weap);
    }
    s32 addFireRateAsDelay = 1;
    s32 fired = 0;
    switch (weap->m_eWeaponType) {
    case 0xC:
    case 0xD:
    case 0x10:
    case 0x11: {
        f32 dist;
        if (shooter == FindPlayerPed()) {
            dist = shooterPed->m_fAttackButtonCounter * 0.0375f;
        } else if (shooter->IsPed() && CPed_GetSeekTarget(shooter) != NULL) {
            CEntity* target = CPed_GetSeekTarget(shooter);
            f32 dx = shooter->m_matrix.pos.x - target->m_matrix.pos.x;
            f32 dy = shooter->m_matrix.pos.y - target->m_matrix.pos.y;
            f32 dz = shooter->m_matrix.pos.z - target->m_matrix.pos.z;
            dist = (CVectorSqrt(dx * dx + dy * dy + dz * dz) - 10.0f) * 0.02f;
            if (dist < 0.2f) dist = 0.2f;
            if (dist > 1.0f) dist = 1.0f;
        } else {
            dist = 0.3f;
        }
        CWeapon_FireProjectile(dist, weap, shooter, source);
        fired = 1;
        if (weap->m_eWeaponType == 0xD) {
            CPed* ped = static_cast<CPed*>(shooter);
            CPed_GiveWeapon(ped, 0x24, 1, 1);
            s32 slot = ((CPed*)ped)->GetWeaponSlot(0x24);
            ped->m_Weapons[slot].m_eWeaponState = 0;
            CPed_SetCurrentWeapon(ped, 0x24);
        }
        break;
    }
    case 0xE:
        CWeapon_FireProjectile(0.1f, weap, shooter, source);
        fired = 1;
        break;
    case 0x13:
    case 0x14:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x22:
    case 0x23:
    case 0x25:
        if ((TheCamera_m_PlayerWeaponMode_Mode == 0x22 || TheCamera_m_PlayerWeaponMode_Mode == 0x2D) && shooter == FindPlayerPed()) {
            fired = CWeapon_FireM16_1stPerson(weap, shooter);
            addFireRateAsDelay = 1;
            break;
        }
        if (shooterPed != NULL) {
            u64 savedFlags = 0;
            CVehicle* shooterVehicle = shooterPed->m_pMyVehicle;
            if ((shooterPed->m_nPedFlags2 & 1) != 0 && shooterVehicle != NULL) {
                savedFlags = shooterVehicle->m_nFlags;
                shooterVehicle->m_nFlags = savedFlags & ~0x200ULL;
                savedFlags = (savedFlags >> 9) & 1;
            }
            fired = CWeapon_FireInstantHit(weap, shooter, source, 0, 0, 0);
            if ((shooterPed->m_nPedFlags2 & 1) != 0 && shooterVehicle != NULL) {
                shooterVehicle->m_nFlags = (shooterVehicle->m_nFlags & ~0x200ULL) | (savedFlags << 9);
            }
        } else {
            fired = CWeapon_FireInstantHit(weap, shooter, source, 0, 0, 0);
        }
        addFireRateAsDelay = 0;
        break;
    case 0x15:
    case 0x16:
    case 0x17:
        addFireRateAsDelay = 1;
        fired = CWeapon_FireShotgun(weap, shooter, source);
        break;
    case 0x1E:
    case 0x1F:
        if (shooter == FindPlayerPed()) {
            fired = CWeapon_FireSniper(weap, shooter);
        } else {
            fired = CWeapon_FireInstantHit(weap, shooter, source, 0, 0, 0);
        }
        break;
    case 0x20: {
        f32 dist = 0.0f;
        if (shooter->IsPed() && CPed_GetSeekTarget(shooter) != NULL) {
            CEntity* target = CPed_GetSeekTarget(shooter);
            f32 dx = shooter->m_matrix.pos.x - target->m_matrix.pos.x;
            f32 dy = shooter->m_matrix.pos.y - target->m_matrix.pos.y;
            f32 dz = shooter->m_matrix.pos.z - target->m_matrix.pos.z;
            if (CVectorSqrt(dx * dx + dy * dy + dz * dz) <= 8.0f && static_cast<CPed*>(shooter)->IsPlayer() == 0) {
                fired = 0;
                break;
            }
        }
        CWeapon_FireProjectile(dist, weap, shooter, source);
        fired = 1;
        break;
    }
    case 0x21:
        fired = CWeapon_FireAreaEffect(weap, shooter, source);
        break;
    case 0x24:
        fired = 1;
        CWorld_UseDetonator(shooter);
        weap->m_nAmmoTotal = 1;
        weap->m_nAmmoInClip = 1;
        break;
    case 0x26:
        fired = CWeapon_TakePhotograph(weap, shooter);
        CPed_ResetAimState(static_cast<CPed*>(shooter));
        break;
    }
    if (fired == 0) {
        if (weap->m_eWeaponType == 0 || weap->m_eWeaponType == 6) return 1;
        return 0;
    }
    s32 isPlayer = 0;
    if (shooterPed != NULL) {
        if (weap->m_eWeaponType != 0x26) {
            shooterPed->m_nPedFlags0 |= 0x800000ULL;
            isPlayer = shooterPed->IsPlayer() != 0;
        }
        DMAudio_PlayOneShot(0.0f, 1.0f, &DMAudio, shooterPed->m_audioEntityId, 0x37);
        if (isPlayer && CPed_GetSeekTarget(shooter) != NULL &&
            CPed_GetSeekTarget(shooter)->IsPed()) {
            CPed_Say(shooterPed, 0x73);
        }
    }
    switch (weap->m_eWeaponType) {
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x11:
    case 0x12:
    case 0x20:
    case 0x24:
    case 0x25:
        CStats::KgsOfExplosivesUsed++;
        break;
    case 0x13: case 0x14: case 0x15: case 0x16: case 0x17:
    case 0x18: case 0x19: case 0x1A: case 0x1B: case 0x1C:
    case 0x1D: case 0x1E: case 0x1F: case 0x22: case 0x23:
        if (shooter == FindPlayerPed()) CStats::RoundsFiredByPlayer++;
        break;
    }
    if (weap->m_nAmmoInClip > 0) weap->m_nAmmoInClip--;
    if (weap->m_nAmmoTotal > 0 && (weap->m_nAmmoTotal < 25000 || isPlayer)) {
        if (!isPlayer || CStats::GetPercentageProgress() < 100.0f || weap->m_eWeaponType == 0x24) {
            weap->m_nAmmoTotal--;
        }
    }
    if (weap->m_eWeaponState == 0 && weap->m_eWeaponType == 0x21) {
        DMAudio_PlayOneShot(0.0f, 1.0f, &DMAudio, static_cast<CPhysical*>(shooter)->m_audioEntityId, 0x3A);
    }
    weap->m_eWeaponState = 1;
    if (weap->m_nAmmoInClip == 0) {
        if (weap->m_nAmmoTotal == 0) {
            if (TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_CAMERA) {
                CPad::GetPad(0)->Clear(0);
            }
            return 1;
        }
        weap->m_eWeaponState = 2;
        weap->m_nTimer = m_snTimeInMilliseconds + GetWeaponInfoForType(weap->m_eWeaponType)->m_nReload;
        if (shooter == FindPlayerPed() && gPlayers[PlayerInFocus].m_bFastReload != 0) {
            s32 reloadTime = GetWeaponInfoForType(weap->m_eWeaponType)->m_nReload;
            weap->m_nTimer = m_snTimeInMilliseconds + (reloadTime >> 2);
        }
        return 1;
    }
    u32 currentTime = m_snTimeInMilliseconds;
    if (addFireRateAsDelay) {
        weap->m_nTimer = currentTime + GetWeaponInfoForType(weap->m_eWeaponType)->m_nFiringRate;
    } else {
        weap->m_nTimer = currentTime;
    }
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002c0f98);
#endif

#ifdef NON_MATCHING
void CWeapon_ClearDetonatorAmmo(CPed* ped) {
    CPed* player = FindPlayerPed();
    if (ped != NULL && player != NULL && ped == player) {
        CWeapon& weapon = player->m_Weapons[player->m_nActiveWeaponSlot];
        if (weapon.m_eWeaponType == 0x24) {
            weapon.m_nAmmoInClip = 0;
            weapon.m_nAmmoTotal = 0;
        }
    }
}
#else
void FUN_002c1b18(void* ped) {
    if (ped != NULL && FUN_0024a430() != NULL && ped == FUN_0024a430()) {
        u8* p = (u8*)FUN_0024a430();
        if (*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578) == 0x24) {
            u8* p1 = (u8*)FUN_0024a430();
            *(s32*)(p1 + *(s8*)(p1 + 0x789) * 0x1C + 0x580) = 0;
            u8* p2 = (u8*)FUN_0024a430();
            *(s32*)(p2 + *(s8*)(p2 + 0x789) * 0x1C + 0x584) = 0;
        }
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CWeapon_FireFromCar(CWeapon* weap, CVehicle* vehicle, s32 left, s32 right) {
    if (weap->m_eWeaponState != 0 && weap->m_eWeaponState != 1) {
        return 0;
    }
    if (weap->m_nAmmoInClip < 1) {
        return 0;
    }
    if (CWeapon_FireInstantHitFromCar(weap, vehicle, left, right) == 0) {
        return 1;
    }
    if (vehicle != NULL) {
        CPed* driver = static_cast<CPed*>(vehicle->m_pDriver);
        if (driver == NULL) {
            DMAudio_PlayOneShot(0.0f, 1.0f, &DMAudio, vehicle->m_audioEntityId, 0x37);
        } else {
            DMAudio_PlayOneShot(0.0f, 1.0f, &DMAudio, driver->m_audioEntityId, 0x37);
        }
        if (driver != NULL && static_cast<void*>(driver) == FindPlayerPed()) {
            D_004CD460++;
        }
    }
    if (weap->m_nAmmoInClip > 0) {
        weap->m_nAmmoInClip--;
    }
    if (weap->m_nAmmoTotal < 25000 && weap->m_nAmmoTotal > 0) {
        if (vehicle == NULL || vehicle->m_nEntityStatus != 0) {
            weap->m_nAmmoTotal--;
        } else if (CStats::GetPercentageProgress() < 100.0f) {
            weap->m_nAmmoTotal--;
        }
    }
    weap->m_eWeaponState = 1;
    if (weap->m_nAmmoInClip == 0) {
        if (weap->m_nAmmoTotal != 0) {
            weap->m_eWeaponState = 2;
            weap->m_nTimer = m_snTimeInMilliseconds + GetWeaponInfoForType(weap->m_eWeaponType)->m_nReload;
            return 1;
        }
    } else {
        weap->m_nTimer = m_snTimeInMilliseconds + GetWeaponInfoForType(weap->m_eWeaponType)->m_nFiringRate;
    }
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002c1bb0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CWeapon_FireMelee(CWeapon* weap, CEntity* shooter, CVectorPad* source) {
    s32 hitType = 0;
    s32 hasStealth = 0;
    CWeaponInfo* info = GetWeaponInfoForType(weap->m_eWeaponType);
    CPed* shooterPed = static_cast<CPed*>(shooter);
    CPhysical* shooterPhysical = static_cast<CPhysical*>(shooter);
    s32 stealthAnim = WeaponInfoHasFlag(info, 0x2000) ? 0xD7 : (WeaponInfoHasFlag(info, 0x80000) ? 0xDA : 0);
    if (stealthAnim != 0) {
        s32 animToCheck = WeaponInfoHasFlag(info, 0x2000) ? 0xD7 : (WeaponInfoHasFlag(info, 0x80000) ? 0xDA : 0);
        hasStealth = RpAnimBlendClumpGetAssociation(shooter->m_pRwObject, animToCheck) != NULL;
    }
    if (shooter == FindPlayerPed()) {
        s32 wt = weap->m_eWeaponType;
        if (wt == 3 || wt == 4 || wt == 6 || wt == 7 || wt == 8 || wt == 9 || wt == 10 || wt == 0xB) {
            CVectorPad sndPos = *source;
            CGlass_BreakGlassInRadius(info->m_fRadius, &sndPos);
            if (wt == 0xB) {
                CEventList_RegisterEvent(4, 1, FindPlayerPed(), FindPlayerPed(), 1000);
            }
        }
    }
    s32 quadDmg = 0;
    if (shooter == FindPlayerPed() && IsPowerupFlag0Set(FindPlayerPed()) != 0) {
        quadDmg = 1;
    }
    u16 numPeds = shooterPed->m_nNumNearPeds;
    u16 numObjs = shooterPed->m_nNumNearObjects;
    for (u32 idx = 0; idx < (u32)numPeds + (u32)numObjs; idx++) {
        CPed* hitPed = NULL;
        CPedNearObject* hitObj = NULL;
        CEntity* hitEnt;
        if (idx < numPeds) {
            hitPed = shooterPed->m_apNearPeds[idx];
            hitEnt = hitPed;
        } else {
            hitObj = shooterPed->m_apNearObjects[idx - numPeds];
            hitEnt = hitObj->m_pEntity;
        }
        if (hitPed != NULL) {
            bool validTarget = ((hitPed->m_nPedType != shooterPed->m_nPedType ||
                                 hitPed == CPed_GetSeekTarget(shooter)) &&
                                hitPed != shooterPed->m_leader);
            if (!validTarget && (CGeneral::GetRandomNumber() & 0x1F) != 0) {
                continue;
            }
        }
        u32 modelAttr;
        if (hitPed == NULL) {
            CPedNearObjectState* state = hitObj->m_pState;
            if (state == NULL) {
                u8 outByte;
                state = static_cast<CPedNearObjectState*>(ResolveScriptHandleState(hitObj, hitObj->m_nId, &outByte));
                hitObj->m_pState = state;
                hitObj->m_nUnk04 = outByte;
            }
            modelAttr = state->m_nType;
        } else {
            if (CPed_IsGangMember(shooter) != 0 && CheckEntityFlagBit(hitPed, shooter) == 0) {
                continue;
            }
            modelAttr = (u32)hitPed->m_nPedState;
        }
        if (modelAttr == 0x37) {
            if (weap->m_eWeaponType != 0 && weap->m_eWeaponType != 1 && info->IsFlagSet(0x10000)) {
                // proceed
            } else {
                continue;
            }
        }
        CBaseModelInfo* hitModelInfo = CModelInfo::ms_modelInfoPtrs[hitEnt->m_nModelIndex];
        f32 maxRange = info->m_fRadius + hitModelInfo->GetColModel()->m_boundSphere.m_fRadius;
        if (!hitEnt->m_bFlag9 && modelAttr != 0x3A && modelAttr != 0x37) {
            continue;
        }
        f32 dx = hitEnt->m_matrix.pos.x - source->x;
        f32 dy = hitEnt->m_matrix.pos.y - source->y;
        f32 dz = hitEnt->m_matrix.pos.z - source->z;
        if (dx * dx + dy * dy + dz * dz >= maxRange * maxRange) {
            continue;
        }
        bool useLocal = false;
        CColModel* colModel = reinterpret_cast<CColModel*>(gWeaponModels + 0x60);
        if (modelAttr == 0x2D ||
            (modelAttr == 0x39 && (hitPed == NULL || hitPed->bIsPedDieAnimPlaying)) ||
            (hitPed != NULL && (hitPed->m_nWaitState == 0x1C || hitPed->m_nWaitState == 0x18))) {
            s16 miIdx = hitEnt->m_nModelIndex;
            CBaseModelInfo* mi = (miIdx < CModelInfo::ms_numModelInfos) ? CModelInfo::ms_modelInfoPtrs[miIdx] : NULL;
            colModel = AnimatePedColModelSkinnedWorld(mi, hitEnt->m_pRwObject);
            useLocal = true;
        } else if (modelAttr == 0x39 || modelAttr == 0x3A) {
            colModel = &D_004E67F0;
        }
        s32 sphereHit = 0;
        CVector sphereDiff;
        for (u32 s = 0; s < (u32)colModel->m_nNumSpheres; s++) {
            CColSphere* sphere = &colModel->m_pSpheres[s];
            if (useLocal) {
                sphereDiff.x = sphere->m_vecCenter.x - source->x;
                sphereDiff.y = sphere->m_vecCenter.y - source->y;
                sphereDiff.z = sphere->m_vecCenter.z - source->z;
            } else {
                sphereDiff.x = (hitEnt->m_matrix.pos.x + sphere->m_vecCenter.x) - source->x;
                sphereDiff.y = (hitEnt->m_matrix.pos.y + sphere->m_vecCenter.y) - source->y;
                sphereDiff.z = (hitEnt->m_matrix.pos.z + sphere->m_vecCenter.z) - source->z;
            }
            f32 rad = sphere->m_fRadius + info->m_fRadius;
            if (sphereDiff.x * sphereDiff.x + sphereDiff.y * sphereDiff.y + sphereDiff.z * sphereDiff.z < rad * rad) {
                sphereHit = 1;
                break;
            }
        }
        if ((hitPed != NULL && hitPed->IsPlayer() != 0) ||
            (hitObj != NULL && hitObj->m_nUnk08 <= 1)) {
            if (modelAttr == 0x2E) {
                numPeds = shooterPed->m_nNumNearPeds;
                continue;
            }
        }
        if (sphereHit == 0) {
            numPeds = shooterPed->m_nNumNearPeds;
            continue;
        }
        f32 prevHealth = (hitPed != NULL) ? hitPed->m_fHealth : 0.0f;
        CVectorPad hitPos;
        hitPos.x = source->x + sphereDiff.x * 0.7f;
        hitPos.y = source->y + sphereDiff.y * 0.7f;
        hitPos.z = source->z + sphereDiff.z * 0.7f;
        CVector2D dir2d;
        dir2d.x = shooter->m_matrix.pos.x - hitEnt->m_matrix.pos.x;
        dir2d.y = shooter->m_matrix.pos.y - hitEnt->m_matrix.pos.y;
        u32 hitSide;
        if (hitPed == NULL) {
            CPedNearObjectState* state = hitObj->m_pState;
            if (state == NULL) {
                u8 outByte;
                state = static_cast<CPedNearObjectState*>(ResolveScriptHandleState(hitObj, hitObj->m_nId, &outByte));
                hitObj->m_pState = state;
                hitObj->m_nUnk04 = outByte;
            }
            hitSide = FUN_001fbaf8(state->m_pUnkB8, &dir2d);
        } else {
            hitSide = CPed_GetLocalDirectionOffset(hitPed, &dir2d);
        }
        s32 wt = weap->m_eWeaponType;
        s32 isHeavyMelee = (wt == 6 || wt == 4 || wt == 3 || wt == 10 || wt == 5 || wt == 8 || wt == 9);
        if (shooterPhysical->m_fDamageImpulse == 0.0f) {
            shooterPhysical->m_pDamageEntity = hitPed;
        }
        hitType = 3;
        if (hitPed != NULL) {
            CVehicle* victimVehicle = hitPed->m_pMyVehicle;
            if (hitPed->IsInVehicle() != 0 && victimVehicle != NULL) {
                if (victimVehicle->m_vehType == 6 || victimVehicle->m_vehType == 2) {
                    CAutomobile_RemoveOccupant(victimVehicle, weap->m_eWeaponType, hitSide & 0xFF, hitPed, 0);
                    CPed* attacker = static_cast<CPed*>(victimVehicle->m_pDriver);
                    if (attacker == NULL) {
                        attacker = static_cast<CPed*>(FUN_003f3968(victimVehicle, 0));
                        if (attacker == NULL) {
                            numPeds = shooterPed->m_nNumNearPeds;
                            continue;
                        }
                        attacker = static_cast<CPed*>(FUN_003f3968(victimVehicle, 0));
                    }
                    CPed_ReactToAttack(attacker, shooter);
                    numPeds = shooterPed->m_nNumNearPeds;
                    continue;
                }
            }
            if (hitPed->m_nPedState != 0x39 && hitPed->m_nPedState != 0x3A) {
                CPed_ReactToAttack(hitPed, shooter);
            }
        }
        u32 dmg = 0;
        if (modelAttr != 0x39 && modelAttr != 0x3A) {
            u32 weaponDamage = (u32)info->m_nDamage;
            if (shooterPed->IsPlayer() != 0 && isHeavyMelee && hasStealth) {
                dmg = 100;
            } else if (shooterPed->IsPlayer() != 0 && shooterPed->m_bAdrenalineActive) {
                u32 base = quadDmg ? (weaponDamage * 4 < 256 ? weaponDamage * 4 : 255) : weaponDamage;
                dmg = (u32)((f32)(s32)base * 3.5f);
            } else if (((hitPed != NULL && hitPed->IsPlayer() != 0) ||
                        (hitObj != NULL && hitObj->m_nUnk08 <= 1)) && isHeavyMelee) {
                u32 base = quadDmg ? (weaponDamage * 4 < 256 ? weaponDamage * 4 : 255) : weaponDamage;
                dmg = base * 2;
            } else if (shooterPed->IsPlayer() != 0 && weap->m_eWeaponType == 10) {
                dmg = 100;
            } else {
                dmg = quadDmg ? (weaponDamage * 4 < 256 ? weaponDamage * 4 : 255) : weaponDamage;
            }
            if (hitPed != NULL) {
                hitPed->InflictDamage(shooter, weap->m_eWeaponType, (f32)(s32)dmg, 0, hitSide & 0xFF, 0);
            }
        }
        if (CGame_nastyGame != 0 && hitEnt->GetIsOnScreen()) {
            f32 invLen = 1.0f / (sqrtf(sphereDiff.x * sphereDiff.x + sphereDiff.y * sphereDiff.y + sphereDiff.z * sphereDiff.z) * 10.0f);
            CVectorPad pVel;
            pVel.x = sphereDiff.x * invLen;
            pVel.y = sphereDiff.y * invLen;
            pVel.z = sphereDiff.z * invLen;
            CParticle_AddParticle(0, 6, &hitPos, &pVel, 0, 0, 0, 0, 0);
            CParticle_AddParticle(0, 6, &hitPos, &pVel, 0, 0, 0, 0, 0);
            CParticle_AddParticle(0, 6, &hitPos, &pVel, 0, 0, 0, 0, 0);
            if (isHeavyMelee) {
                pVel.x += -0.05f + 0.1f * RandFloat01();
                pVel.y += -0.05f + 0.1f * RandFloat01();
                CParticle_AddParticle(0, 6, &hitPos, &pVel, 0, 0, 0, 0, 0);
                pVel.x += -0.05f + 0.1f * RandFloat01();
                pVel.y += -0.05f + 0.1f * RandFloat01();
                CParticle_AddParticle(0, 6, &hitPos, &pVel, 0, 0, 0, 0, 0);
            }
            if (weap->m_eWeaponType == 0xB) {
                if ((modelAttr == 0x3A && ((m_FrameCounter + 0x11) & 3) == 0) ||
                    (modelAttr != 0x3A && (((m_FrameCounter + 0x11) ^ 1) & 1) != 0)) {
                    CVectorPad zero;
                    zero.x = 0.0f; zero.y = 0.0f; zero.z = 0.0f;
                    CParticle_AddParticle(0x3E4CCCCD, 0x51, &hitPos, &zero, 0, 0, 0, 0, 0);
                }
                CVectorPad sp;
                sp.x = pVel.x; sp.y = pVel.y; sp.z = pVel.z;
                CParticle_AddParticle(0, 7, &hitPos, &sp, 0, 0, 0, 0, 0);
                CParticle_AddParticle(0, 6, &hitPos, &sp, 0, 0, 0, 0, 0);
                CParticle_AddParticle(0, 6, &hitPos, &sp, 0, 0, 0, 0, 0);
                sp.x = 0.0f; sp.y = 0.0f; sp.z = 0.01f;
                CParticle_AddParticle(0, 10, &hitPos, &sp, 0, 0, 0, 0, 0);
                if (shooter->IsPed() && weap->unk0 < 0) {
                    DMAudio_PlayOneShot(1.0f, 1.0f, &DMAudio, shooterPed->m_audioEntityId, 0xCD);
                    weap->unk0 = Mul64(CGeneral::GetRandomNumber(), 3);
                } else {
                    weap->unk0--;
                }
            }
            if (info->m_AnimToPlay == 9) {
                pVel.x += shooter->m_matrix.right.x * 0.05f + shooter->m_matrix.at.x * 0.1f;
                pVel.y += shooter->m_matrix.right.y * 0.05f + shooter->m_matrix.at.y * 0.1f;
                pVel.z += shooter->m_matrix.right.z * 0.05f + shooter->m_matrix.at.z * 0.1f;
                CParticle_AddParticle(0, 8, &hitPos, &pVel, 0, 0, 0, 0, 0);
                CParticle_AddParticle(0, 8, &hitPos, &pVel, 0, 0, 0, 0, 0);
                CParticle_AddParticle(0, 8, &hitPos, &pVel, 0, 0, 0, 0, 0);
            }
        }
        if (hitPed != NULL) {
            if (modelAttr != 0x2D && modelAttr != 0x39 && modelAttr != 0x3A) {
                if (hitPed->m_fHealth > 0.0f &&
                    ((hitPed->m_fHealth < 30.0f && prevHealth > 30.0f) ||
                     (hitPed->IsPlayer() == 0 && (isHeavyMelee || weap->m_eWeaponType == 1)))) {
                    f32 l2 = dir2d.x * dir2d.x + dir2d.y * dir2d.y;
                    if (l2 <= 0.0f) {
                        dir2d.x = 1.0f;
                    } else {
                        f32 inv = 1.0f / sqrtf(l2);
                        dir2d.x *= inv;
                        dir2d.y *= inv;
                    }
                    hitPed->bIsStanding = false;
                    if (weap->m_eWeaponType == 0xB) {
                        hitPed->ApplyMoveForce(dir2d.x * -2.0f, dir2d.y * -2.0f, 2.0f);
                    } else {
                        hitPed->ApplyMoveForce(dir2d.x * -5.0f, dir2d.y * -5.0f, 3.0f);
                    }
                    if (isHeavyMelee && hitPed->IsPlayer() == 0) {
                        hitPed->SetFall(3000, hitSide + 0x1C, 0);
                    } else {
                        hitPed->SetFall(1500, hitSide + 0x1C, 0);
                    }
                    CPed_SetTaskTargetEntity(shooter, hitPed);
                }
            } else if (hitPed->m_nPedState == 0x39 && hasStealth == 0) {
                f32 l2 = dir2d.x * dir2d.x + dir2d.y * dir2d.y;
                if (l2 <= 0.0f) {
                    dir2d.x = 1.0f;
                } else {
                    f32 inv = 1.0f / sqrtf(l2);
                    dir2d.x *= inv;
                    dir2d.y *= inv;
                }
                hitPed->bIsStanding = false;
                if (weap->m_eWeaponType == 0xB) {
                    hitPed->ApplyMoveForce(-dir2d.x, -dir2d.y, 1.0f);
                } else {
                    hitPed->ApplyMoveForce(dir2d.x * -5.0f, dir2d.y * -5.0f, 3.0f);
                }
            }
        }
        weap->m_eWeaponState = 4;
        if (hitPed == NULL) {
            numPeds = shooterPed->m_nNumNearPeds;
            continue;
        }
        u32 evType;
        if (weap->m_eWeaponType == 5 || weap->m_eWeaponType == 10 || weap->m_eWeaponType == 9 || weap->m_eWeaponType == 0xB) {
            evType = (hitPed->m_nPedType == 6) ? 0x12 : 0x11;
        } else {
            evType = (hitPed->m_nPedType == 6) ? 3 : 1;
        }
        CEventList_RegisterEvent(evType, 1, hitPed, shooter, 2000);
        numPeds = shooterPed->m_nNumNearPeds;
    }
    CVectorPad qPos = *source;
    CEntity* hitSpecial = CWorld_TestSphereAgainstWorld(info->m_fRadius, &qPos, 0, 0, 0, 0, 0, 0, 0);
    if (hitSpecial != NULL && hitSpecial->IsSpecialEntity()) {
        CSpecialCarEntity* special = static_cast<CSpecialCarEntity*>(hitSpecial);
        CSpecialCarAttachment* col = special->m_pAttachedEntity;
        if (col != NULL) {
            if (col->IsType(reinterpret_cast<void*>(0x470C20)) != 0) {
                // object hit
            }
        }
    }
    qPos = *source;
    CVehicle* hitVeh = static_cast<CVehicle*>(CWorld_TestSphereAgainstWorld(info->m_fRadius, &qPos, 0, 0, 1, 0, 0, 0, 0));
    if (hitVeh != NULL && hitVeh->m_vehType == 0) {
        weap->m_eWeaponState = 4;
        if (shooter == FindPlayerPed() && CVehicle_IsLawEnforcementVehicle(hitVeh) != 0) {
            CVectorPad pPos = shooter->m_matrix.pos;
            if (CWanted_WorkOutPolicePresence(40.0f, &pPos) >= 1) {
                CPed_SetWantedLevelNoDrop(FindPlayerPed(), 1);
            }
        }
        f32 prevH = hitVeh->m_fHealth;
        if (weap->m_eWeaponType == 0xB) {
            for (s32 i = 0; i < 4; i++) {
                CVectorPad sp;
                sp.x = 0.0f; sp.y = 0.0f; sp.z = 0.3f;
                CParticle_AddParticle(0, 1, &gTempColPoint, &sp, 0, 0, 0, 0, 0);
                sp.x = gTempColPoint.m_vecNormal.x * 0.1f;
                sp.y = gTempColPoint.m_vecNormal.y * 0.1f;
                sp.z = gTempColPoint.m_vecNormal.z * 0.1f;
                CParticle_AddParticle(0, 0, &gTempColPoint, &sp, 0, 0, 0, 0, 0);
            }
        }
        u32 weaponDamage = (u32)info->m_nDamage;
        u32 dmg = quadDmg ? (weaponDamage * 4 < 256 ? weaponDamage * 4 : 255) : weaponDamage;
        f32 mult = (weap->m_eWeaponType == 0xB) ? 0.00075f : 0.01f;
        tHandlingData* handling = static_cast<tHandlingData*>(hitVeh->m_pHandlingData);
        typedef void (*VehicleDamageFn)(f32, CVehicle*, u8, s32, s32, s32, s32);
        void** vehicleVtable = reinterpret_cast<void**>(hitVeh->m_vtable);
        VehicleDamageFn damageFn = (VehicleDamageFn)vehicleVtable[0xD4 / 4];
        damageFn(handling->m_fMass * (f32)(s32)dmg * mult, hitVeh, gTempColPoint.m_nPieceTypeB, 0, 0, 0, 0x2A);
        if (hitVeh->m_fHealth < prevH) {
            hitVeh->m_pLastDamageEntity = shooter;
            hitVeh->m_nLastWeaponDamaged = (s8)weap->m_eWeaponType;
        }
        if (shooterPhysical->m_fDamageImpulse == 0.0f) {
            shooterPhysical->m_pDamageEntity = hitVeh;
        }
        hitType = 2;
        CPed* player = FindPlayerPed();
        if (player->GetWeapon() == weap && hitVeh->m_nVehicleCreatedBy != 2) {
            CPed* drv = static_cast<CPed*>(hitVeh->m_pDriver);
            if (hitVeh->AutoPilot.m_nDrivingStyle == 3 ||
                (RandFloat01() > 0.5f && hitVeh->AutoPilot.m_nCarMission == 1)) {
                if (drv != NULL) {
                    s32 crime = drv->m_objective;
                    if (crime != 0x10 && crime != 8 && crime != 3) {
                        if (hitVeh->AutoPilot.m_nDrivingStyle != 3) {
                            hitVeh->AutoPilot.m_nCruiseSpeed = (s8)(s32)((f32)hitVeh->AutoPilot.m_nCruiseSpeed * 1.5f);
                        }
                        hitVeh->AutoPilot.m_nDrivingStyle = 3;
                    }
                }
            } else {
                s32 delay = 200;
                if (drv != NULL && drv->CharCreatedBy != 2) {
                    CPedStats* stats = static_cast<CPedStats*>(drv->m_pedStats);
                    if (stats->m_fear < stats->m_temper) {
                        SetPedObjectiveWithTarget(drv, 8, FindPlayerPed());
                        drv->m_prevObjective = 8;
                        drv->m_objectiveTimer = m_snTimeInMilliseconds + 10000;
                    } else {
                        SetPedObjective(drv, 3);
                    }
                    delay = 400;
                    drv->m_leaveCarTimer = m_snTimeInMilliseconds + 200;
                }
                for (s32 i = 0; i < hitVeh->m_nMaxPassengers; i++) {
                    CPed* pass = hitVeh->GetPassenger(i);
                    if (pass != NULL && pass->CharCreatedBy != 2) {
                        SetPedObjective(pass, 3);
                        pass->m_leaveCarTimer = m_snTimeInMilliseconds + delay;
                        delay += 200;
                    }
                }
            }
        }
    }
    if (weap->m_eWeaponType == 0xB) {
        qPos = *source;
        CObject* hitObj3 = static_cast<CObject*>(CWorld_TestSphereAgainstWorld(info->m_fRadius, &qPos, 0, 1, 0, 0, 1, 0, 0));
        if (hitObj3 != NULL) {
            for (s32 i = 0; i < 4; i++) {
                CVectorPad sp;
                sp.x = 0.0f; sp.y = 0.0f; sp.z = 0.3f;
                CParticle_AddParticle(0, 1, &gTempColPoint, &sp, 0, 0, 0, 0, 0);
                sp.x = gTempColPoint.m_vecNormal.x * 0.1f;
                sp.y = gTempColPoint.m_vecNormal.y * 0.1f;
                sp.z = gTempColPoint.m_vecNormal.z * 0.1f;
                CParticle_AddParticle(0, 0, &gTempColPoint, &sp, 0, 0, 0, 0, 0);
            }
            if (hitType == 0) {
                weap->m_eWeaponState = 4;
                if (shooterPhysical->m_fDamageImpulse == 0.0f) {
                    shooterPhysical->m_pDamageEntity = hitObj3;
                }
            }
            if (hitObj3->IsObject() && (hitObj3->m_nCollisionDamageEffect > 2 || hitObj3->m_nHealth != 0)) {
                hitObj3->ObjectDamage(200.0f);
                hitObj3->m_nLastWeaponDamaged = (s8)weap->m_eWeaponType;
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002c1d80);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CWeapon_CheckWaterHit(CWeapon* weap, const CVector* start, const CVector* end, CColPoint* colPoint, s32 checkBetter) {
    if (end->z <= 6.2f) {
        if (checkBetter != 0 && colPoint->m_vecPosition.z > 6.2f) {
            return 0;
        }
        if (start->z > 6.2f) {
            CVectorPad diff;
            diff.x = end->x - start->x;
            diff.y = end->y - start->y;
            diff.z = end->z - start->z;
            f32 t = (6.2f - start->z) / diff.z;
            CVectorPad step;
            step.x = t * diff.x;
            step.y = t * diff.y;
            step.z = t * diff.z;
            CVectorPad hit;
            hit.x = start->x + step.x;
            hit.y = start->y + step.y;
            hit.z = start->z + step.z;
            if (CWaterLevel_GetWaterLevel(hit.x, hit.y, hit.z, &step.z, 1) == 0) {
                return 0;
            }
            if (checkBetter != 0 && step.z <= colPoint->m_vecPosition.z) {
                return 0;
            }
            step.x = hit.x;
            step.y = hit.y;
            colPoint->m_vecPosition = step;
            colPoint->m_nSurfaceTypeB = SURFACE_WATER;
            colPoint->m_nPieceTypeB = 0;
            colPoint->m_nSurfaceTypeA = 0;
            colPoint->m_nPieceTypeA = 0;
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002c3ce8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CWeapon_FireInstantHit(CWeapon* weap, CEntity* shooter, CVectorPad* source, CVehicle* vehicle, CVectorPad* p1, CVectorPad* p2) {
    CVectorPad end, start;
    if (p1 != NULL) {
        end = *p1;
        start = *p2;
    }
    CEntity* hitEnt = NULL;
    CWeaponInfo* info = GetWeaponInfoForType(weap->m_eWeaponType);
    CPhysical* shooterPhysical = static_cast<CPhysical*>(shooter);
    start = *source;
    CVectorPad vel = shooterPhysical->m_vecFrictionMoveSpeed;
    f32 angle = 0.0f;
    if (-shooter->m_matrix.up.x != 0.0f || shooter->m_matrix.up.y != 0.0f) {
        angle = CVectorAtan2(-shooter->m_matrix.up.x, shooter->m_matrix.up.y);
    }
    f32 rad = angle * 57.295776f * 0.017453216f;
    CVectorPad dir(-GameSin(rad), GameCos(rad), 0.0f);
    dir.Normalise();
    f32 nx = dir.x;
    f32 ny = dir.y;
    f32 ax = vel.x < 0.0f ? -vel.x : vel.x;
    f32 ay = vel.y < 0.0f ? -vel.y : vel.y;
    s32 hasVel = (ax > 0.0f && ay > 0.0f);
    s32 hasTurn = 0;
    if (shooter == FindPlayerPed()) {
        CPed* playerPed = static_cast<CPed*>(shooter);
        f32 turnDelta = D_00488028 - playerPed->m_fRotationCur;
        D_00488028 = playerPed->m_fRotationCur;
        if (turnDelta < 0.0f) turnDelta = -turnDelta;
        if (turnDelta > 0.0f) hasTurn = 1;
    }
    s32 quadDmg = 0;
    if (shooter == FindPlayerPed() && IsPowerupFlag0Set(FindPlayerPed()) != 0) {
        quadDmg = 1;
    }
    CColPoint colPoint;
    s32 waterHit = 0;
    if (vehicle != NULL) {
        CPed* driver = static_cast<CPed*>(vehicle->m_pDriver);
        if (driver != NULL && (driver->m_nPedFlags2 & 0x20000000) != 0) {
            driver->m_nFlags |= 0x200ULL;
        }
        for (s32 i = 0; i < vehicle->m_nMaxPassengers; i++) {
            if (vehicle->GetPassenger(i) != NULL &&
                (vehicle->GetPassenger(i)->m_nPedFlags2 & 0x20000000) != 0) {
                vehicle->GetPassenger(i)->m_nFlags |= 0x200ULL;
            }
        }
        s32 hitOk = 0;
        if (FUN_002d0870(&start, &end, &colPoint, &hitEnt, weap->m_eWeaponType, (s32)shooter, 0, 0, 0, 0, 0, 0, 0, 0) != 0 &&
            hitEnt != NULL && hitEnt->IsPed() &&
            (static_cast<CPed*>(hitEnt)->m_nPedFlags2 & 0x20000000) != 0 &&
            IsPedInVehicle(hitEnt) != 0) {
            hitOk = (static_cast<CPed*>(hitEnt)->m_pMyVehicle == vehicle);
        }
        if (driver != NULL) driver->m_nFlags &= ~0x200ULL;
        for (s32 i = 0; i < vehicle->m_nMaxPassengers; i++) {
            if (vehicle->GetPassenger(i) != NULL) {
                vehicle->GetPassenger(i)->m_nFlags &= ~0x200ULL;
            }
        }
        if (!hitOk) return 0;
    } else if (shooter->IsPed()) {
        CPed* shooterPed = static_cast<CPed*>(shooter);
        CEntity* tgt = shooterPed->m_pPointGunAt;
        if (tgt == NULL) goto no_target;
        if ((shooterPed->m_nPedFlags2 & 0x100000001ULL) != 0 || (shooterPed->m_pedIK.m_nFlags & 1) != 0) {
            f32 spread = 100.0f - (f32)shooterPed->m_nWeaponAccuracy;
            if (tgt->IsPed()) {
                static_cast<CPed*>(tgt)->m_pedIK.GetComponentPosition(end, 1);
                FUN_0021fb38(tgt, shooter);
            } else {
                end = tgt->m_matrix.pos;
            }
            end.x -= start.x; end.y -= start.y; end.z -= start.z;
            f32 dist = end.x * end.x + end.y * end.y + end.z * end.z;
            if (dist <= 0.01f) dist = 0.01f;
            f32 scale = info->m_fRange / dist;
            end.x = end.x * scale + start.x;
            end.y = end.y * scale + start.y;
            end.z = end.z * scale + start.z;
            if (shooter == FindPlayerPed() && spread != 0.0f) {
                f32 r = D_00488024 / dist;
                if (r > 1.0f) r = 1.0f;
                f32 s = spread * r * D_00488020 * FindPlayerPed()->m_fAttackButtonCounter;
                if ((FindPlayerPed()->m_nPedFlags0 & 0x200000000000ULL) != 0) s *= 0.4f;
                if (((FindPlayerPed()->m_nPlayerFlagsCC8 >> 0x33) & 1) == 0) {
                    end.x += s * (RandFloat01() * 0.3f - 0.15f);
                    end.y += s * (RandFloat01() * 0.3f - 0.15f);
                    end.z += s * (RandFloat01() * 0.4f - 0.2f);
                }
                u32 weaponDamage = (u32)info->m_nDamage;
                u32 inc = quadDmg ? (weaponDamage * 4 < 256 ? weaponDamage * 4 : 255) : weaponDamage;
                FindPlayerPed()->m_fAttackButtonCounter += (f32)(s32)inc * 0.04f;
            } else if (spread > 0.0f) {
                if (tgt == FindPlayerPed()) {
                    CVectorPad& playerSpeed = static_cast<CPhysical*>(FindPlayerPed())->m_vecFrictionMoveSpeed;
                    f32 sp = playerSpeed.x * playerSpeed.x + playerSpeed.y * playerSpeed.y + playerSpeed.z * playerSpeed.z;
                    if (sp > 0.33f) sp = 0.33f;
                    spread *= sp * 0.90909094f + 0.8f;
                }
                end.x += spread * (RandFloat01() * 0.4f - 0.2f);
                end.y += spread * (RandFloat01() * 0.4f - 0.2f);
                end.z += spread * (RandFloat01() * 0.2f - 0.1f);
            }
            if (shooter == FindPlayerPed()) CWorld_bIncludeDeadPeds = 1;
            CWorld::bIncludeBikers = 1;
            D_004CD2D2 = 1;
            s32 hit = FUN_002d0870(&start, &end, &colPoint, &hitEnt, weap->m_eWeaponType, (s32)shooter, 1, 1, 1, 1, 1, 0, 1, 1);
            if (hit != 0) FUN_002d0350(reinterpret_cast<void**>(&hitEnt), &colPoint, reinterpret_cast<CVector*>(&start), reinterpret_cast<CVector*>(&end));
            waterHit = CWeapon_CheckWaterHit(weap, reinterpret_cast<CVector*>(&start), reinterpret_cast<CVector*>(&end), &colPoint, hit != 0);
            D_004CD2D2 = 0;
            CWorld_bIncludeDeadPeds = 0;
            CWorld::bIncludeBikers = 0;
        } else {
            end.x = info->m_fRange;
            end.y = 0.0f;
            end.z = 0.0f;
            void* anim = GetAnimHierarchyFromSkinClump(shooter->m_pRwObject);
            s32 idx = RpHAnimIDGetIndex(anim, shooterPed->m_pBoneNodeInfo->m_nBoneId);
            u8* mats = RpHAnimHierarchyGetMatrixArray(anim);
            TransformPoints4f(&end, &end, 1, mats + idx * 0x40);
            CWorld::bIncludeBikers = 1;
            FUN_002d0870(&start, &end, &colPoint, &hitEnt, weap->m_eWeaponType, (s32)shooter, 1, 1, 1, 1, 1, 0, 1, 1);
            CWorld::bIncludeBikers = 0;
        }
    } else {
no_target:
        s16 modelIndex = shooter->m_nModelIndex;
        if (modelIndex == 0x113 || modelIndex == 0x107 || modelIndex == 0xAD) {
            end = shooter->m_matrix.up;
            f32 spread = 0.6f;
            if (shooter->m_nEntityStatus == 0) {
                f32 range = info->m_fRange;
                end.x = end.x * range + start.x;
                end.y = end.y * range + start.y;
                end.z = end.z * range + start.z;
                CWeapon_DoDriveByAutoAiming(FindPlayerPed(), static_cast<CVehicle*>(shooter), &start, &end);
                end.x -= start.x; end.y -= start.y; end.z -= start.z;
                end.Normalise();
                spread = (shooter->m_nModelIndex == 0x107) ? 0.1f : ((shooter->m_nModelIndex == 0xAD) ? 0.075f : 0.3f);
            }
            end.x += spread * (RandFloat01() * 0.4f - 0.2f);
            end.y += spread * (RandFloat01() * 0.4f - 0.2f);
            end.z += spread * (RandFloat01() * 0.2f - 0.1f);
            end.Normalise();
            f32 range = info->m_fRange;
            end.x = end.x * range + start.x;
            end.y = end.y * range + start.y;
            end.z = end.z * range + start.z;
            CWorld_pIgnoreEntity = shooter;
            FUN_002d0870(&start, &end, &colPoint, &hitEnt, weap->m_eWeaponType, (s32)shooter, 1, 1, 1, 1, 1, 0, 1, 1);
            CWorld_pIgnoreEntity = NULL;
            s32 wt = weap->m_eWeaponType;
            s32 wType = (wt == 0x1C) ? 4 : ((wt == 0x22) ? 2 : 1);
            CVectorPad wp;
            if (CheckBulletHitEmpireAircraft(&start, &end, &wp, 4, 0) != 0) {
                CVectorPad zero;
                zero.x = 0.0f; zero.y = 0.0f; zero.z = 0.0f;
                for (u32 i = 0; i < 16; i++) {
                    CParticle_AddParticle(0, 0, &wp, &zero, 0, wType, 0, 0, 0);
                }
            }
        } else {
            f32 angle2 = 0.0f;
            if (-shooter->m_matrix.up.x != 0.0f || shooter->m_matrix.up.y != 0.0f) {
                angle2 = CVectorAtan2(-shooter->m_matrix.up.x, shooter->m_matrix.up.y);
            }
            f32 rad2 = angle2 * 57.295776f * 0.017453216f;
            CVectorPad dir2(-GameSin(rad2), GameCos(rad2), 0.0f);
            dir2.Normalise();
            end.x = dir2.x * info->m_fRange + start.x;
            end.y = dir2.y * info->m_fRange + start.y;
            end.z = start.z;
            FUN_002c5c78(shooter, reinterpret_cast<CVector*>(&start));
            if (shooter->IsPed() && (static_cast<CPed*>(shooter)->m_nPedFlags & 0x200000000ULL) != 0 &&
                (shooter != FindPlayerPed() || (info->m_nFlags & 0x40) == 0)) {
                CWeapon_DoDoomAiming(shooter, &start, &end);
            }
            CWorld::bIncludeBikers = 1;
            FUN_002d0870(&start, &end, &colPoint, &hitEnt, weap->m_eWeaponType, (s32)shooter, 1, 1, 1, 1, 1, 0, 1, 1);
            CWorld::bIncludeBikers = 0;
            s32 wType = (weap->m_eWeaponType == 0x1C) ? 4 : 1;
            CVectorPad wp;
            if (CheckBulletHitEmpireAircraft(&start, &end, &wp, 4, 0) != 0) {
                CVectorPad zero;
                zero.x = 0.0f; zero.y = 0.0f; zero.z = 0.0f;
                for (s32 i = 0; i < 16; i++) {
                    CParticle_AddParticle(0, 0, &wp, &zero, 0, wType, 0, 0, 0);
                }
            }
        }
    }
    if (shooter->IsPed()) {
        if (hitEnt != NULL) {
            CPed* shooterPed = static_cast<CPed*>(shooter);
            if (hitEnt == shooterPed->m_leader) return 0;
            if (hitEnt->IsPed() && CPed_IsGangMember(shooter) != 0 && CheckEntityFlagBit(hitEnt, shooter) == 0) {
                return 0;
            }
        }
        CEventList_RegisterEvent(4, 1, shooter, shooter, 1000);
    } else if (shooter->IsVehicle() && static_cast<CVehicle*>(shooter)->m_pDriver != NULL) {
        CEventList_RegisterEvent(4, 2, shooter, static_cast<CVehicle*>(shooter)->m_pDriver, 1000);
    }
    if (shooter == FindPlayerPed() && (m_FrameCounter & 3) == 0) {
        FUN_002cfea8(shooter, reinterpret_cast<CVector*>(&start), reinterpret_cast<CVector*>(&end));
    }
    if (hitEnt != NULL && hitEnt->IsObject()) {
        hitEnt->m_nLastWeaponDamaged = (s8)weap->m_eWeaponType;
    }
    CVector2D vel2d;
    vel2d.x = vel.x;
    vel2d.y = vel.y;
    FUN_002c5320(weap->m_eWeaponType, reinterpret_cast<CVector*>(&start), reinterpret_cast<CVector*>(&end),
                 (u16)info->m_nFiringRate, shooter, &vel2d, hasTurn, hasVel);
    s32 wt = weap->m_eWeaponType;
    s32 wType = (wt == 0x1C) ? 4 : ((wt == 0x22) ? 2 : 1);
    CVectorPad wp;
    if (CheckBulletHitEmpireAircraft(&start, &end, &wp, 4, 0) != 0) {
        CVectorPad zero;
        zero.x = 0.0f; zero.y = 0.0f; zero.z = 0.0f;
        for (u32 i = 0; i < 16; i++) {
            CParticle_AddParticle(0, 0, &wp, &zero, 0, wType, 0, 0, 0);
        }
    }
    CVector2D dir2d;
    dir2d.x = nx;
    dir2d.y = ny;
    CWeapon_DoBulletImpact(weap, shooter, hitEnt, &start, &end, &colPoint, &dir2d, waterHit);
    if (hitEnt != NULL && hitEnt->IsVehicle() && vehicle == NULL) {
        CVehicle* hitVehicle = static_cast<CVehicle*>(hitEnt);
        s32 hasPass = 0;
        if (hitVehicle->m_pDriver != NULL &&
            (static_cast<CPed*>(hitVehicle->m_pDriver)->m_nPedFlags2 & 0x20000000) != 0) {
            hasPass = 1;
        } else {
            for (s32 i = 0; i < hitVehicle->m_nMaxPassengers; i++) {
                if (hitVehicle->GetPassenger(i) != NULL &&
                    (hitVehicle->GetPassenger(i)->m_nPedFlags2 & 0x20000000) != 0) {
                    hasPass = 1;
                    break;
                }
            }
        }
        if (hasPass) {
            CWeapon_FireInstantHit(weap, shooter, source, hitVehicle, &end, &start);
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002c3e48);
#endif

INCLUDE_ASM("asm/nonmatchings/weapon", func_002C5314);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeapon_AddGunEffects(s32 weaponType, CVector* source, CVector* target, u16 firingRate,
                           CEntity* shooter, CVector2D* velocity, s32 hasTurn, s32 hasVel) {
    CVector direction;
    direction.x = source->x - target->x;
    direction.y = source->y - target->y;
    direction.z = source->z - target->z;
    f32 lengthSqr = direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
    if (lengthSqr <= 0.0f) {
        direction.x = 1.0f;
    } else {
        f32 invLength = 1.0f / CVectorSqrt(lengthSqr);
        direction.x *= invLength;
        direction.y *= invLength;
        direction.z *= invLength;
    }
    f32 lengthXYSqr = direction.x * direction.x + direction.y * direction.y;
    f32 aheadX = 1.0f;
    f32 aheadY = direction.y;
    if (lengthXYSqr > 0.0f) {
        f32 invLength = 1.0f / CVectorSqrt(lengthXYSqr);
        aheadX = direction.x * invLength;
        aheadY = direction.y * invLength;
    }
    CVectorPad flashPos, flashDir, shellPos, shellVel;
    f32 shellSize;
    switch (weaponType) {
    case 0x13:
    case 0x14:
    case 0x1E:
    case 0x1F:
        flashPos.x = source->x;
        flashPos.y = source->y;
        flashPos.z = source->z;
        flashDir.x = 0.0f;
        flashDir.y = 0.0f;
        flashDir.z = 0.0f;
        CPointLights_AddLight(5.0f, 1.0f, 0.8f, 0, 0, &flashPos, &flashDir, 0, 0);
        flashPos.x = source->x;
        flashPos.y = source->y;
        flashPos.z = source->z;
        flashDir.x = direction.x;
        flashDir.y = direction.y;
        flashDir.z = direction.z;
        FUN_00169098(&flashPos, &flashDir, 1);
        if (weaponType == 0x14) return;
        shellVel.x = aheadY * 5.0f;
        shellVel.y = -aheadX * 5.0f;
        shellVel.z = 0.0f;
        {
            f32 speedSqr = shellVel.x * shellVel.x + shellVel.y * shellVel.y;
            if (speedSqr <= 0.0f) {
                shellVel.x = 1.0f;
            } else {
                f32 invSpeed = 1.0f / CVectorSqrt(speedSqr);
                shellVel.x *= invSpeed;
                shellVel.y *= invSpeed;
            }
        }
        shellPos.x = source->x + aheadX * 0.2f;
        shellPos.y = source->y + aheadY * 0.2f;
        shellPos.z = source->z;
        CWeapon_AddGunshell(0.015f, shooter, &shellPos, &shellVel);
        return;
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
        flashPos.x = source->x;
        flashPos.y = source->y;
        flashPos.z = source->z;
        flashDir.x = 0.0f;
        flashDir.y = 0.0f;
        flashDir.z = 0.0f;
        CPointLights_AddLight(5.0f, 1.0f, 0.8f, 0, 0, &flashPos, &flashDir, 0, 0);
        flashPos.x = source->x;
        flashPos.y = source->y;
        flashPos.z = source->z;
        flashDir.x = direction.x;
        flashDir.y = direction.y;
        flashDir.z = direction.z;
        FUN_00169098(&flashPos, &flashDir, 1);
        shellVel.x = aheadY * 5.0f;
        shellVel.y = -aheadX * 5.0f;
        shellVel.z = 0.0f;
        {
            f32 speedSqr = shellVel.x * shellVel.x + shellVel.y * shellVel.y;
            if (speedSqr <= 0.0f) {
                shellVel.x = 1.0f;
            } else {
                f32 invSpeed = 1.0f / CVectorSqrt(speedSqr);
                shellVel.x *= invSpeed;
                shellVel.y *= invSpeed;
            }
        }
        shellPos.x = source->x + aheadX * 0.2f;
        shellPos.y = source->y + aheadY * 0.2f;
        shellPos.z = source->z;
        shellSize = 0.015f;
        break;
    case 0x1C:
    case 0x1D:
    case 0x22:
    case 0x23:
    case 0x25:
        if (firingRate < 0x32) {
            D_0048802C++;
            if ((D_0048802C & 1) != 0) return;
        }
        flashPos.x = source->x;
        flashPos.y = source->y;
        flashPos.z = source->z;
        flashDir.x = 0.0f;
        flashDir.y = 0.0f;
        flashDir.z = 0.0f;
        CPointLights_AddLight(5.0f, 1.0f, 0.8f, 0, 0, &flashPos, &flashDir, 0, 0);
        flashPos.x = source->x;
        flashPos.y = source->y;
        flashPos.z = source->z;
        flashDir.x = direction.x;
        flashDir.y = direction.y;
        flashDir.z = direction.z;
        if (weaponType == 0x23) {
            FUN_00169098(&flashPos, &flashDir, 3);
        } else {
            FUN_00169098(&flashPos, &flashDir, 0);
        }
        shellVel.x = aheadY * 5.0f;
        shellVel.y = -aheadX * 5.0f;
        shellVel.z = 0.0f;
        {
            f32 speedSqr = shellVel.x * shellVel.x + shellVel.y * shellVel.y;
            if (speedSqr <= 0.0f) {
                shellVel.x = 1.0f;
            } else {
                f32 invSpeed = 1.0f / CVectorSqrt(speedSqr);
                shellVel.x *= invSpeed;
                shellVel.y *= invSpeed;
            }
        }
        shellPos.x = source->x + aheadX * 0.65f;
        shellPos.y = source->y + aheadY * 0.65f;
        shellPos.z = source->z;
        shellSize = 0.02f;
        break;
    default:
        return;
    }
    CWeapon_AddGunshell(shellSize, shooter, &shellPos, &shellVel);
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002c5320);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (exact empty stub)
void CWeapon_NoOp(void) {
}
#else
void FUN_002c5aa8(void) {
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeapon_AddGunshell(f32 size, CEntity* shooter, CVectorPad* source, CVectorPad* direction) {
    if (shooter == NULL) return;
    CVectorPad velocity;
    velocity.x = -direction->x * 0.05f;
    velocity.y = -direction->y * 0.05f;
    velocity.z = RandFloat01() * 0.06f + 0.02f;
    s32 rotation = Mul64(CGeneral::GetRandomNumber(), 0x28) - 0x14;
    RwRGBA color;
    color.red = 0;
    color.green = 0;
    color.blue = 0;
    color.alpha = 0;
    if (D_0051E280 == 0) {
        D_0051E270.z = 0.0f;
        D_0051E280 = 1;
        D_0051E270.x = 0.0f;
        D_0051E270.y = 0.0f;
    }
    CVectorPad shooterPos = shooter->m_matrix.pos;
    f32 dx = shooterPos.x - D_0051E270.x;
    f32 dy = shooterPos.y - D_0051E270.y;
    f32 dz = shooterPos.z - D_0051E270.z;
    if (__builtin_fabsf(dx) + __builtin_fabsf(dy) + __builtin_fabsf(dz) > 1.5f) {
        D_0051E270 = shooterPos;
        CParticle_AddParticleColor(size, 0x45, source, &velocity, 0, &color, rotation, 0, 0);
    } else {
        CParticle_AddParticleColor(size, 0x46, source, &velocity, 0, &color, rotation, 0, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002c5ab0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeapon_RemoveBulletTrace(CEntity* shooter, CVector* source) {
    f32 angle = 0.0f;
    if (-shooter->m_matrix.up.x != 0.0f || shooter->m_matrix.up.y != 0.0f) {
        angle = CVectorAtan2(-shooter->m_matrix.up.x, shooter->m_matrix.up.y);
    }
    f32 cosThresh = GameCos(0.02617994f);
    tParticleSystemData* particleSystem = &gParticleData[82];
    CParticle* particle = particleSystem->m_pParticles;
    CParticle* prev = NULL;
    while (particle != NULL) {
        s32 remove = 0;
        f32 dx = particle->m_vecPosition.x - source->x;
        f32 dy = particle->m_vecPosition.y - source->y;
        f32 lengthSqr = dx * dx + dy * dy;
        f32 nx = 1.0f;
        f32 ny = dy;
        if (lengthSqr > 0.0f) {
            f32 invLength = 1.0f / CVectorSqrt(lengthSqr);
            nx = dx * invLength;
            ny = dy * invLength;
        }
        f32 rad = angle * 57.295776f * 0.017453216f;
        f32 fx = -GameSin(rad);
        f32 fy = GameCos(rad);
        f32 fireLengthSqr = fx * fx + fy * fy;
        f32 fnx = 1.0f;
        f32 fny = fy;
        if (fireLengthSqr > 0.0f) {
            f32 invLength = 1.0f / CVectorSqrt(fireLengthSqr);
            fnx = fx * invLength;
            fny = fy * invLength;
        }
        f32 dot = fnx * nx + fny * ny;
        if (dot > 0.0f && dot > cosThresh) {
            f32 ddx = source->x - particle->m_vecPosition.x;
            f32 ddy = source->y - particle->m_vecPosition.y;
            f32 ddz = source->z - particle->m_vecPosition.z;
            if (ddx * ddx + ddy * ddy + ddz * ddz < 40000.0f) {
                remove = 1;
                SeagullsKilled++;
                RwRGBA color = particle->m_Color;
                u8 alpha = particle->m_nAlpha;
                for (s32 i = 7; i >= 0; i--) {
                    u32 random = CGeneral::GetRandomNumber();
                    s32 size = Mul64(CGeneral::GetRandomNumber(), 0x14) + 0x14;
                    CVectorPad velocity;
                    velocity.x = -3.0f + 6.0f * RandFloat01();
                    velocity.y = -3.0f + 6.0f * RandFloat01();
                    velocity.z = -3.0f + 6.0f * RandFloat01();
                    CParticle* spawned =
                        CParticle_AddParticleColor(0.3f, 0x3F, &particle->m_vecPosition, &velocity, 0, &color, size, 0, random & 3);
                    if (spawned != NULL) {
                        spawned->m_nAlpha = alpha;
                    }
                }
            }
        }
        CParticle* next;
        if (remove == 0) {
            next = particle->m_pNext;
            prev = particle;
        } else {
            FUN_001ebcf0(particle, prev, particleSystem);
            if (prev == NULL) {
                next = particleSystem->m_pParticles;
            } else {
                next = prev->m_pNext;
            }
        }
        particle = next;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002c5c78);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeapon_AddBulletImpactFx(CColPoint* colPoint, CVector* origin) {
    f32 dx = colPoint->m_vecPosition.x - origin->x;
    f32 dy = colPoint->m_vecPosition.y - origin->y;
    f32 dz = colPoint->m_vecPosition.z - origin->z;
    f32 distance = CVectorSqrt(dx * dx + dy * dy + dz * dz);
    f32 scale = distance * 0.1f;
    if (scale <= 0.2f) scale = 0.2f;
    f32 invDistance = 1.0f / distance;
    CVectorPad pos, velocity;
    pos.x = colPoint->m_vecPosition.x - invDistance * (scale * dx);
    pos.y = colPoint->m_vecPosition.y - invDistance * (scale * dy);
    pos.z = colPoint->m_vecPosition.z - invDistance * (scale * dz);
    RwRGBA color;
    switch (colPoint->m_nSurfaceTypeB) {
    case 2:
    case 4:
    case 0x12:
    case 0x21:
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
        color.red = 0x60;
        color.green = 0x39;
        color.blue = 0x13;
        color.alpha = 0xFF;
        CParticle_AddParticleColor(0.0f, 0x59, colPoint, &velocity, 0, &color, 0, 0, 0);
        pos.x += RandFloat01() * 0.4f - 0.2f;
        pos.y += RandFloat01() * 0.4f - 0.2f;
        pos.z += RandFloat01() * 0.4f - 0.2f;
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
        CParticle_AddParticle(0, 0x44, &pos, &velocity, 0, 0, 0, 0, 0);
        break;
    case 0x13:
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
        color.red = 0x44;
        color.green = 0x8C;
        color.blue = 0xCB;
        color.alpha = 0xFF;
        CParticle_AddParticleColor(0.0f, 0x59, colPoint, &velocity, 0, &color, 0, 0, 0);
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
        CParticle_AddParticle(0, 0x24, colPoint, &velocity, 0, 0, 0, 0, 0);
        break;
    default:
        for (u32 i = 0; i < 10; i++) {
            velocity.x = colPoint->m_vecNormal.x * 0.05f;
            velocity.y = colPoint->m_vecNormal.y * 0.05f;
            velocity.z = colPoint->m_vecNormal.z * 0.05f;
            CParticle_AddParticle(0, 0, colPoint, &velocity, 0, 0, 0, 0, 0);
        }
        pos.x += RandFloat01() * 0.4f - 0.2f;
        pos.y += RandFloat01() * 0.4f - 0.2f;
        pos.z += RandFloat01() * 0.4f - 0.2f;
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
        CParticle_AddParticle(0, 0x44, &pos, &velocity, 0, 0, 0, 0, 0);
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002c6060);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeapon_DoBulletImpact(CWeapon* weap, CEntity* shooter, CEntity* victim,
                            CVectorPad* source, CVectorPad* target,
                            CColPoint* colPoint, CVector2D* ahead, s32 waterHit) {
    struct CollisionAudioTreeNode {
        u8 m_pad00[0x08];
        CollisionAudioTreeNode* m_pLeft;   // 0x08
        CollisionAudioTreeNode* m_pRight;  // 0x0C
        u32 m_nKey;                        // 0x10
        void* m_pValue;                    // 0x14
    };
    struct CollisionAudioTree {
        u8 m_pad00[0x04];
        CollisionAudioTreeNode* m_pRoot;   // 0x04
    };
    struct CollisionAudioEntity {
        u8 m_pad00[0x08];
        u16 m_nId;                         // 0x08
    };
    struct BulletImpactAudioEvent {
        u16 m_nType;                       // 0x00
        u8 m_nSurface;                     // 0x02
        u8 m_nPad03;                       // 0x03
        u16 m_nAttachmentId;               // 0x04
        u16 m_nEntityId;                   // 0x06
        u16 m_nPiece;                      // 0x08
        u8 m_nDamage;                      // 0x0A
        u8 m_nWeapon;                      // 0x0B
        u8 m_nDirection;                   // 0x0C
        u8 m_nPad0D[3];                    // 0x0D..0x0F
        CVectorPad m_vecImpactDir;         // 0x10
        CVectorPad m_vecPosition;          // 0x1C
    };
    struct BulletImpactShortEvent {
        u16 m_nType;                       // 0x00
        u8 m_nSurface;                     // 0x02
        u8 m_nPad03;                       // 0x03
        u16 m_nAttachmentId;               // 0x04
        u16 m_nEntityId;                   // 0x06
        u8 m_nDamage;                      // 0x08
        u8 m_nWeapon;                      // 0x09
    };

    CWeaponInfo* weaponInfo = GetWeaponInfoForType(weap->m_eWeaponType);
    if (waterHit != 0) {
        CWeapon_AddBulletImpactFx(colPoint, reinterpret_cast<CVector*>(source));
    }
    if (victim == NULL) {
        if (waterHit == 0) {
            FUN_00167ed0(source, target, weap->m_eWeaponType, shooter);
        } else {
            CVectorPad waterPos = colPoint->m_vecPosition;
            FUN_00167ed0(source, &waterPos, weap->m_eWeaponType, shooter);
        }
    } else {
        if (shooter != NULL && shooter->IsPed() && static_cast<CPed*>(shooter)->m_attachedTo == victim) {
            return;
        }
        s32 quadDmg = 0;
        if (shooter == FindPlayerPed() && IsPowerupFlag0Set(FindPlayerPed()) != 0) {
            quadDmg = 1;
        }
        if (shooter != NULL && shooter->IsPed() && !static_cast<CPed*>(shooter)->IsPlayer()) {
            CPed* shooterPed = static_cast<CPed*>(shooter);
            CEntity* aimTarget = shooterPed->m_pPointGunAt;
            if (aimTarget != NULL && aimTarget != victim) {
                CVector d1, d2;
                d1.x = aimTarget->m_matrix.pos.x - shooter->m_matrix.pos.x;
                d1.y = aimTarget->m_matrix.pos.y - shooter->m_matrix.pos.y;
                d1.z = aimTarget->m_matrix.pos.z - shooter->m_matrix.pos.z;
                d2.x = colPoint->m_vecPosition.x - shooter->m_matrix.pos.x;
                d2.y = colPoint->m_vecPosition.y - shooter->m_matrix.pos.y;
                d2.z = colPoint->m_vecPosition.z - shooter->m_matrix.pos.z;
                f32 l1 = CVectorSqrt(d1.x * d1.x + d1.y * d1.y + d1.z * d1.z);
                f32 l2 = CVectorSqrt(d2.x * d2.x + d2.y * d2.y + d2.z * d2.z);
                if (l1 > 0.1f && l2 > 0.1f) {
                    f32 inv1 = 1.0f / l1;
                    f32 inv2 = 1.0f / l2;
                    f32 dot = (d1.x * inv1) * (d2.x * inv2) +
                              (d1.y * inv1) * (d2.y * inv2) +
                              (d1.z * inv1) * (d2.z * inv2);
                    f32 ang = 3.1415927f;
                    if (dot > 0.35f) {
                        f32 clampedDot = dot < -1.0f ? -1.0f : (dot > 1.0f ? 1.0f : dot);
                        ang = Acos(clampedDot);
                    }
                    if (ang <= 0.7853982f && (ang <= 0.2617994f || l2 / l1 >= 0.75f) && l2 / l1 >= 0.99f) {
                        shooterPed->m_shotTime = 0;
                        shooterPed->bObstacleShowedUpDuringKillObjective = false;
                    } else {
                        shooterPed->bObstacleShowedUpDuringKillObjective = true;
                        shooterPed->m_shotTime = m_snTimeInMilliseconds;
                        if (l1 < 10.0f) {
                            SetAttackTimer(shooter, D_00486D9C);
                        } else {
                            SetAttackTimer(shooter, D_00486DA0);
                        }
                    }
                }
            }
        }
        {
            CVectorPad impactPos = colPoint->m_vecPosition;
            CGlass_WasGlassHitByBullet(victim, &impactPos);
            CVectorPad tracePos = impactPos;
            FUN_00167ed0(source, &tracePos, weap->m_eWeaponType, shooter);
        }
        if (victim->IsPed() && shooter->IsVehicle() && static_cast<CVehicle*>(shooter)->m_pDriver != NULL) {
            shooter = static_cast<CPed*>(static_cast<CVehicle*>(shooter)->m_pDriver);
        }
        CSpecialCarAttachment* hitAttachment = NULL;
        if (victim->IsSpecialEntity() && static_cast<CSpecialCarEntity*>(victim)->m_pAttachedEntity != NULL) {
            CSpecialCarAttachment* attachment = static_cast<CSpecialCarEntity*>(victim)->m_pAttachedEntity;
            if (attachment->IsType(func_00474108) != 0) {
                hitAttachment = attachment;
            }
        }
        CPedNearObjectState* hitSpecialState = NULL;
        s32 isPedLike = (victim->IsPed() || hitAttachment != NULL) ? 1 : 0;
        u32 pedType = 0;
        if (hitAttachment != NULL) {
            if (hitAttachment->m_pData == NULL) {
                u8 outByte;
                hitAttachment->m_pData = ResolveScriptHandleState(hitAttachment, hitAttachment->m_aKey0A, &outByte);
                hitAttachment->m_nUnk04 = outByte;
            }
            hitSpecialState = static_cast<CPedNearObjectState*>(hitAttachment->m_pData);
            pedType = hitSpecialState->m_nPedType;
        } else if (victim->IsPed()) {
            pedType = static_cast<CPed*>(victim)->m_nPedType;
        }
        CPed* shooterPed = static_cast<CPed*>(shooter);
        if (isPedLike && shooter->IsPed() &&
            !(pedType == shooterPed->m_nPedType &&
              ((pedType != 0 || hitAttachment == NULL) &&
               (hitAttachment != NULL || CPed_IsGangMember(shooter) != 0 || shooterPed->m_nPedType == 6)))) {
            CPed* hitPed = (hitAttachment == NULL) ? static_cast<CPed*>(victim) : NULL;
            u32 modelAttr;
            if (hitAttachment == NULL) {
                modelAttr = (u32)hitPed->m_nPedState;
            } else {
                if (hitAttachment->m_pData == NULL) {
                    u8 outByte;
                    hitAttachment->m_pData = ResolveScriptHandleState(hitAttachment, hitAttachment->m_aKey0A, &outByte);
                    hitAttachment->m_nUnk04 = outByte;
                }
                hitSpecialState = static_cast<CPedNearObjectState*>(hitAttachment->m_pData);
                modelAttr = hitSpecialState->m_nType;
            }
            if (modelAttr == 0x39 || modelAttr == 0x3A || victim == shooter) {
                if (CGame_nastyGame != 0 && victim->GetIsOnScreen()) {
                    CVectorPad sv;
                    sv.x = (colPoint->m_vecPosition.x - victim->m_matrix.pos.x) * 0.01f;
                    sv.y = (colPoint->m_vecPosition.y - victim->m_matrix.pos.y) * 0.01f;
                    sv.z = 0.01f;
                    for (u8 i = 0; i < 8; i++) {
                        CVectorPad sp;
                        sp.x = colPoint->m_vecPosition.x;
                        sp.y = colPoint->m_vecPosition.y;
                        sp.z = colPoint->m_vecPosition.z + 0.15f;
                        CParticle_AddParticle(0, 7, &sp, &sv, 0, 0, 0, 0, 0);
                    }
                    if (hitPed != NULL && modelAttr == 0x3A) {
                        s32 animId;
                        if (RpAnimBlendClumpGetFirstAssociation(victim->m_pRwObject, 0x1000)) {
                            if (gAnimManager == NULL) CAnimManager_Alloc(0);
                            animId = 0x2A;
                        } else {
                            if (gAnimManager == NULL) CAnimManager_Alloc(0);
                            animId = 0x28;
                        }
                        CAnimBlendAssociation* assoc = static_cast<CAnimBlendAssociation*>(
                            CAnimManager_BlendAnimation(8.0f, gAnimManager, victim->m_pRwObject, 0, animId));
                        if (assoc != NULL) {
                            CAnimBlendAssociation_SetCurrentTime(0, assoc);
                            assoc->m_nFlags = (assoc->m_nFlags & ~ASSOC_FADEOUTWHENDONE) | ASSOC_RUNNING;
                        }
                    }
                }
            } else {
                f32 dxy[2];
                dxy[0] = source->x - victim->m_matrix.pos.x;
                dxy[1] = source->y - victim->m_matrix.pos.y;
                u32 dir;
                if (hitPed == NULL) {
                    if (hitAttachment->m_pData == NULL) {
                        u8 outByte;
                        hitAttachment->m_pData = ResolveScriptHandleState(hitAttachment, hitAttachment->m_aKey0A, &outByte);
                        hitAttachment->m_nUnk04 = outByte;
                    }
                    hitSpecialState = static_cast<CPedNearObjectState*>(hitAttachment->m_pData);
                    dir = FUN_001fbaf8(hitSpecialState->m_pUnkB8, dxy);
                } else {
                    dir = CPed_GetLocalDirectionOffset(hitPed, dxy);
                }
                if (hitPed != NULL) {
                    s32 outF = 0;
                    if (shooter != NULL && FUN_001d5878(hitPed, shooter, &outF) != 0) {
                        CPed_ReactToAttack(hitPed, shooter);
                    }
                    u32 weaponDamage = (u32)weaponInfo->m_nDamage;
                    u32 dmg = quadDmg ? (weaponDamage * 4 < 256 ? weaponDamage * 4 : 255) : weaponDamage;
                    if (IsPedInControl(hitPed) != 0 && !hitPed->bIsDucking &&
                        (hitPed->m_nPedFlags2 & 0x800ULL) == 0) {
                        if (hitPed->bCanBeShotInVehicle &&
                            (weap->m_eWeaponType == 0x17 || weap->m_eWeaponType == 0x16 ||
                             weap->m_eWeaponType == 0x15 || weap->m_eWeaponType == 0x25 ||
                             weap->m_eWeaponType == 0x22 || weap->m_eWeaponType == 0x14) &&
                            !hitPed->IsPlayer()) {
                            f32 l2 = dxy[0] * dxy[0] + dxy[1] * dxy[1];
                            if (l2 > 0.0f) {
                                f32 inv = 1.0f / CVectorSqrt(l2);
                                dxy[0] *= inv;
                                dxy[1] *= inv;
                            } else {
                                dxy[0] = 1.0f;
                            }
                            hitPed->bIsStanding = false;
                            hitPed->ApplyMoveForce(dxy[0] * -5.0f, dxy[1] * -5.0f, 5.0f);
                            hitPed->SetFall(1500, dir + 0x1C, 0);
                        } else if (CheckPedTaskState(hitPed) != 0) {
                            if (!hitPed->IsPlayer()) {
                                FUN_001d19e8(hitPed);
                                if (gAnimManager == NULL) CAnimManager_Alloc(0);
                                if (ClumpHasAnimAssociation(gAnimManager, hitPed->m_pRwObject, dir + 0x20) == NULL) {
                                    if (gAnimManager == NULL) CAnimManager_Alloc(0);
                                    CAnimBlendAssociation* assoc = static_cast<CAnimBlendAssociation*>(
                                        CAnimManager_AddAnimation(gAnimManager, hitPed->m_pRwObject, 0, dir + 0x20));
                                    assoc->m_fBlendAmount = 0.0f;
                                    assoc->m_fBlendDelta = 8.0f;
                                }
                            } else if (hitPed->m_nHitAnimDelayTimer < m_snTimeInMilliseconds) {
                                FUN_001d19e8(hitPed);
                                if (gAnimManager == NULL) CAnimManager_Alloc(0);
                                if (ClumpHasAnimAssociation(gAnimManager, hitPed->m_pRwObject, dir + 0x20) == NULL) {
                                    CAnimBlendAssociation* assoc = static_cast<CAnimBlendAssociation*>(
                                        CPed_AddAnimation(hitPed, hitPed->m_pRwObject, 0, dir + 0x20));
                                    assoc->m_fBlendAmount = 0.0f;
                                    assoc->m_fBlendDelta = 8.0f;
                                }
                                hitPed->m_nHitAnimDelayTimer =
                                    m_snTimeInMilliseconds + ((weap->m_eWeaponType == 0x1C) ? 2500 : 1000);
                            }
                        }
                    }
                    CPed_InflictDamage((f32)(s32)dmg, hitPed, (s32)shooter, weap->m_eWeaponType,
                                 colPoint->m_nPieceTypeB, dir & 0xFF, 0);
                    if (hitPed->m_nPedType == 6) {
                        CEventList_RegisterEvent(0xC, 1, hitPed, shooter, 10000);
                    } else {
                        CEventList_RegisterEvent(0xB, 1, hitPed, shooter, 10000);
                    }
                    if (outF != 0) CPed_HandleDamage(hitPed);
                } else {
                    u32 weaponDamage = (u32)weaponInfo->m_nDamage;
                    u32 dmg = quadDmg ? (weaponDamage * 4 < 256 ? weaponDamage * 4 : 255) : weaponDamage;
                    BulletImpactAudioEvent event;
                    event.m_nType = 0x22;
                    event.m_nSurface = D_0051E1F8;
                    event.m_nAttachmentId = hitAttachment->m_nUnk08;
                    CollisionAudioTree* tree = *reinterpret_cast<CollisionAudioTree**>(gScriptNetContext + 0x7C);
                    CollisionAudioTreeNode* treeSentinel = reinterpret_cast<CollisionAudioTreeNode*>(tree);
                    CollisionAudioTreeNode* node = tree->m_pRoot;
                    CollisionAudioTreeNode* best = treeSentinel;
                    u32 key = reinterpret_cast<u32>(shooter);
                    while (node != NULL) {
                        u32 nodeKey = node->m_nKey;
                        if (nodeKey < key) {
                            node = node->m_pRight;
                        } else {
                            best = node;
                            node = node->m_pLeft;
                        }
                    }
                    CollisionAudioTreeNode* found = treeSentinel;
                    if (best != treeSentinel && best->m_nKey <= key) {
                        found = best;
                    }
                    CollisionAudioEntity* audio = (found == treeSentinel)
                        ? NULL
                        : static_cast<CollisionAudioEntity*>(found->m_pValue);
                    event.m_nEntityId = (audio != NULL) ? audio->m_nId : 0;
                    event.m_nPiece = colPoint->m_nPieceTypeB;
                    event.m_nDamage = (u8)dmg;
                    event.m_nWeapon = (u8)weap->m_eWeaponType;
                    event.m_nDirection = (u8)dir;
                    event.m_vecImpactDir.x = dxy[0];
                    event.m_vecImpactDir.y = dxy[1];
                    event.m_vecImpactDir.z = 0.0f;
                    event.m_vecPosition = colPoint->m_vecPosition;
                    (void)event;
                }
                if (CGame_nastyGame != 0) {
                    s32 wt = weap->m_eWeaponType;
                    u8 cnt = (wt == 0x17 || wt == 0x16 || wt == 0x15 || wt == 0x25) ? 0x20 : 8;
                    CVectorPad bv;
                    bv.x = (colPoint->m_vecPosition.x - victim->m_matrix.pos.x) * 0.01f;
                    bv.y = (colPoint->m_vecPosition.y - victim->m_matrix.pos.y) * 0.01f;
                    bv.z = 0.01f;
                    if (victim->GetIsOnScreen()) {
                        for (u8 i = 0; i < cnt; i++) {
                            CParticle_AddParticle(0, 7, colPoint, &bv, 0, 0, 0, 0, 0);
                        }
                    }
                    if (weap->m_eWeaponType == 0x23) {
                        CVectorPad zero;
                        zero.x = 0.0f;
                        zero.y = 0.0f;
                        zero.z = 0.0f;
                        CParticle_AddParticle(0, 0x51, colPoint, &zero, 0, 0, 0, 0, 0);
                        CVectorPad pA;
                        pA.x = colPoint->m_vecPosition.x + 0.2f;
                        pA.y = colPoint->m_vecPosition.y - 0.2f;
                        pA.z = colPoint->m_vecPosition.z;
                        CParticle_AddParticle(0, 0x51, &pA, &zero, 0, 0, 0, 0, 0);
                        pA.x = colPoint->m_vecPosition.x - 0.2f;
                        pA.y = colPoint->m_vecPosition.y + 0.2f;
                        CParticle_AddParticle(0, 0x51, &pA, &zero, 0, 0, 0, 0, 0);
                    }
                }
            }
            if (hitPed != NULL && hitPed->m_fHealth == 0.0f && shooterPed->m_pedInObjective == victim) {
                shooterPed->m_nShootTimer = 0;
                shooterPed->m_attackTimer = 0;
                SetAttackTimer(shooter, 0);
            }
        } else {
            u32 entityType = (u32)((victim->m_nFlags >> 1) & 7);
            if (entityType == 1) {
                if (waterHit == 0) {
                    CWeapon_AddBulletImpactFx(colPoint, reinterpret_cast<CVector*>(source));
                }
            } else if (entityType == 4) {
                if (waterHit == 0) {
                    CWeapon_AddBulletImpactFx(colPoint, reinterpret_cast<CVector*>(source));
                }
                CObject* hitObject = static_cast<CObject*>(victim);
                if (!hitObject->m_bInfiniteMass && hitObject->m_fCollisionDamageMultiplier < 99.9f) {
                    if (hitObject->GetIsStatic() && hitObject->m_fUprootLimit <= 0.0f) {
                        hitObject->SetIsStatic(false);
                        hitObject->AddToMovingList();
                    }
                    if (!hitObject->GetIsStatic()) {
                        hitObject->ApplyMoveForce(colPoint->m_vecNormal.x * -4.0f,
                                                  colPoint->m_vecNormal.y * -4.0f,
                                                  colPoint->m_vecNormal.z * -4.0f);
                    }
                } else if ((hitObject->m_nCollisionDamageEffect >= 3 || hitObject->m_nHealth != 0) &&
                           !hitObject->m_bBulletProof) {
                    FUN_001330d0(50.0f, victim, 0);
                    victim->m_nLastWeaponDamaged = (s8)weap->m_eWeaponType;
                }
            } else if (entityType == 2) {
                if (Mul64(CGeneral::GetRandomNumber(), 2) == 0 &&
                    colPoint->m_nPieceTypeB >= 0xD && colPoint->m_nPieceTypeB <= 0x10) {
                    static_cast<CVehicle*>(victim)->BurstTyre(colPoint->m_nPieceTypeB, 1);
                    for (u8 i = 0; i < 4; i++) {
                        CVectorPad sv;
                        sv.x = colPoint->m_vecNormal.x * 0.05f;
                        sv.y = colPoint->m_vecNormal.y * 0.05f;
                        sv.z = colPoint->m_vecNormal.z * 0.05f;
                        CParticle_AddParticle(0, 0x44, colPoint, &sv, 0, 0, 0, 0, 0);
                    }
                } else {
                    u32 weaponDamage = (u32)weaponInfo->m_nDamage;
                    u32 dmg = quadDmg ? (weaponDamage * 4 < 256 ? weaponDamage * 4 : 255) : weaponDamage;
                    CVectorPad impactPos = colPoint->m_vecPosition;
                    FUN_003e80a0((f32)(s32)dmg, victim, (s32)shooter, weap->m_eWeaponType, &impactPos);
                    for (u32 i = 0; i < 16; i++) {
                        CVectorPad sv;
                        sv.x = colPoint->m_vecNormal.x * 0.05f;
                        sv.y = colPoint->m_vecNormal.y * 0.05f;
                        sv.z = colPoint->m_vecNormal.z * 0.05f;
                        CParticle_AddParticle(0, 0, colPoint, &sv, 0, 0, 0, 0, 0);
                    }
                    CVector d;
                    d.x = colPoint->m_vecPosition.x - source->x;
                    d.y = colPoint->m_vecPosition.y - source->y;
                    d.z = colPoint->m_vecPosition.z - source->z;
                    f32 len = CVectorSqrt(d.x * d.x + d.y * d.y + d.z * d.z) * 0.2f;
                    if (len < 0.5f) len = 0.5f;
                    CVectorPad sp;
                    sp.x = source->x + d.x - len * ahead->x;
                    sp.y = source->y + d.y - len * ahead->y;
                    sp.z = source->z + d.z;
                    CVectorPad zero;
                    zero.x = 0.0f;
                    zero.y = 0.0f;
                    zero.z = 0.0f;
                    CParticle_AddParticle(0, 0x44, &sp, &zero, 0, 0, 0, 0, 0);
                }
                CPed* attackerPed = static_cast<CPed*>(shooter);
                if ((((attackerPed->m_nFlags >> 1) & 7) == 3) &&
                    attackerPed->bNotAllowedToDuck && attackerPed->bKindaStayInSamePlace &&
                    victim != attackerPed->m_pPointGunAt) {
                    attackerPed->bKindaStayInSamePlace = false;
                    attackerPed->m_duckAndCoverTimer = m_snTimeInMilliseconds + 15000;
                }
            }
        }
        s32 impactSound = -1;
        switch ((u32)((victim->m_nFlags >> 1) & 7)) {
        case 1:
        case 5:
            PlayOneShotScriptObject(0x48, colPoint, 0);
            break;
        case 2:
            if (shooter == FindPlayerPed()) CStats::BulletsThatHit++;
            impactSound = 0x3E;
            break;
        case 3:
            if (shooter == FindPlayerPed()) CStats::BulletsThatHit++;
            DMAudio_PlayOneShot(1.0f, 1.0f, &DMAudio,
                        static_cast<CPhysical*>(victim)->m_audioEntityId, 0x3D);
            CPed_Say(static_cast<CPed*>(victim), 0x6A);
            break;
        case 4:
            if (shooter == FindPlayerPed()) CStats::BulletsThatHit++;
            PlayOneShotScriptObject(0x49, colPoint, 0);
            break;
        case 6:
            PlayOneShotScriptObject(0x4A, colPoint, 0);
            break;
        case 7: {
            CSpecialCarAttachment* attachment = static_cast<CSpecialCarEntity*>(victim)->m_pAttachedEntity;
            if (attachment != NULL && attachment->IsType(func_00470C20) != 0) {
                u32 weaponDamage = (u32)weaponInfo->m_nDamage;
                u32 dmg = quadDmg ? (weaponDamage * 4 < 256 ? weaponDamage * 4 : 255) : weaponDamage;
                BulletImpactShortEvent event;
                event.m_nType = 0x0C;
                event.m_nSurface = D_0051E248;
                event.m_nAttachmentId = attachment->m_nUnk08;
                u32 key = reinterpret_cast<u32>(FindPlayerPed());
                CollisionAudioTree* tree = *reinterpret_cast<CollisionAudioTree**>(gScriptNetContext + 0x7C);
                CollisionAudioTreeNode* treeSentinel = reinterpret_cast<CollisionAudioTreeNode*>(tree);
                CollisionAudioTreeNode* node = tree->m_pRoot;
                CollisionAudioTreeNode* best = treeSentinel;
                while (node != NULL) {
                    u32 nodeKey = node->m_nKey;
                    if (nodeKey < key) {
                        node = node->m_pRight;
                    } else {
                        best = node;
                        node = node->m_pLeft;
                    }
                }
                CollisionAudioTreeNode* found = treeSentinel;
                if (best != treeSentinel && best->m_nKey <= key) {
                    found = best;
                }
                CollisionAudioEntity* audio = (found == treeSentinel)
                    ? NULL
                    : static_cast<CollisionAudioEntity*>(found->m_pValue);
                event.m_nEntityId = (audio != NULL) ? audio->m_nId : 0;
                event.m_nDamage = (u8)dmg;
                event.m_nWeapon = (u8)weap->m_eWeaponType;
                (void)event;
            }
            impactSound = (hitAttachment == NULL) ? 0x3E : 0x3D;
            break;
        }
        }
        if (impactSound >= 0) {
            DMAudio_PlayOneShot(1.0f, 1.0f, &DMAudio,
                        static_cast<CPhysical*>(victim)->m_audioEntityId, impactSound);
        }
    }
    if (shooter == FindPlayerPed()) {
        void* pad = GetPad(0);
        CPed* playerX = FindPlayerPed();
        CPed* playerY = FindPlayerPed();
        CPed* playerZ = FindPlayerPed();
        FUN_002839d0(playerX->m_matrix.pos.x, playerY->m_matrix.pos.y, playerZ->m_matrix.pos.z,
                     pad, 0xF0, 0x80);
    }
    FUN_002d00b8(victim);
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002c6460);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeapon_ProcessShotgunPellets(f32 angle, s32 weaponType, CEntity* shooter,
                                   CVectorPad* fireSource, s32 quadDmg, s32 unused) {
    CWeaponInfo* weaponInfo = GetWeaponInfoForType(weaponType);
    f32 spread = 0.0f;
    u32 numPellets = 0;
    u32 centerPellet = 0;
    if (weaponType == 0x16) {
        spread = 0.10471976f;
        numPellets = 3;
        centerPellet = 1;
    } else if (weaponType == 0x15) {
        spread = 0.15707964f;
        numPellets = 3;
        centerPellet = 1;
    } else if (weaponType == 0x17) {
        spread = 0.31415927f;
        numPellets = 5;
        centerPellet = 2;
    }
    f32 step = spread / (f32)(s32)(numPellets - 1);
    f32 half = spread * 0.5f;
    s32 soundPlayed = 0;
    CPed* hitPedAudio = NULL;
    for (u32 i = 0; i < numPellets; i++) {
        f32 rad = (angle + (half - (f32)i * step) * 57.295776f) * 0.017453216f;
        f32 sx = -GameSin(rad);
        f32 sy = GameCos(rad);
        f32 len2 = sx * sx + sy * sy;
        if (len2 > 0.0f) {
            f32 inv = 1.0f / CVectorSqrt(len2);
            sx *= inv;
            sy *= inv;
        } else {
            sx = 1.0f;
        }
        CVectorPad start, end;
        CColPoint colPoint;
        CEntity* hitEnt = NULL;
        if (shooter == FindPlayerPed() && Using3rdPersonMouseCam(&TheCamera.Cams[0]) != 0) {
            CVectorPad src = *fireSource;
            Find3rdPersonCamTargetVector(1.0f, &TheCamera, &src, &start, &end);
            const CCam& cam = TheCamera.Cams[TheCamera.ActiveCam];
            CVectorPad camLeft = CrossProduct(cam.Front, cam.Up);
            f32 off = (f32)(s32)(i - (numPellets >> 1)) * step;
            f32 dx = (end.x - start.x) + off * camLeft.x;
            f32 dy = (end.y - start.y) + off * camLeft.y;
            f32 dz = (end.z - start.z) + off * camLeft.z;
            f32 range = weaponInfo->m_fRange;
            CWorld::bIncludeBikers = 1;
            CWorld_bIncludeDeadPeds = 1;
            end.x = dx * range + start.x;
            end.y = dy * range + start.y;
            end.z = dz * range + start.z;
            FUN_002d0870(&start, &end, &colPoint, &hitEnt, weaponType, (s32)shooter,
                         1, 1, 1, 1, 1, 0, 1, 1);
        } else {
            f32 range = weaponInfo->m_fRange;
            end.x = sx * range + fireSource->x;
            end.y = sy * range + fireSource->y;
            end.z = fireSource->z;
            if (shooter->IsPed()) {
                CPed* shooterPed = static_cast<CPed*>(shooter);
                CEntity* aimTarget = shooterPed->m_pPointGunAt;
                if (aimTarget == NULL) {
                    CWeapon_DoDoomAiming(shooter, fireSource, &end);
                } else {
                    CVectorPad targetPos;
                    if (aimTarget->IsPed()) {
                        static_cast<CPed*>(aimTarget)->m_pedIK.GetComponentPosition(targetPos, 1);
                    } else {
                        targetPos.x = aimTarget->m_matrix.pos.x;
                        targetPos.y = aimTarget->m_matrix.pos.y;
                        targetPos.z = aimTarget->m_matrix.pos.z;
                    }
                    f32 dx = targetPos.x - fireSource->x;
                    f32 dy = targetPos.y - fireSource->y;
                    end.z += (targetPos.z - end.z) * (range / CVectorSqrt(dx * dx + dy * dy));
                }
            }
            if (shooter == FindPlayerPed()) {
                CWorld_bIncludeDeadPeds = 1;
            }
            CWorld::bIncludeBikers = 1;
            CVectorPad ws, we, wp;
            ws.x = fireSource->x;
            ws.y = fireSource->y;
            ws.z = fireSource->z;
            ws.pad = fireSource->pad;
            we.x = ws.x + (end.x - ws.x) * 4.0f;
            we.y = ws.y + (end.y - ws.y) * 4.0f;
            we.z = ws.z + (end.z - ws.z) * 4.0f;
            CheckBulletHitEmpireAircraft(&ws, &we, &wp, weaponInfo->m_nDamage >> 3, 1);
            FUN_002d0870(fireSource, &end, &colPoint, &hitEnt, weaponType, (s32)shooter,
                         1, 1, 1, 1, 1, 0, 1, 1);
        }
        CWorld::bIncludeBikers = 0;
        CWorld_bIncludeDeadPeds = 0;
        if (hitEnt == NULL) {
            f32 range = weaponInfo->m_fRange;
            f32 scale = (range >= 30.0f ? 30.0f : range) / range;
            CVectorPad miss;
            miss.x = fireSource->x + (end.x - fireSource->x) * scale;
            miss.y = fireSource->y + (end.y - fireSource->y) * scale;
            miss.z = fireSource->z + (end.z - fireSource->z) * scale;
            FUN_00167ed0(fireSource, &miss, weaponType, shooter);
            continue;
        }
        CVectorPad impactPos = colPoint.m_vecPosition;
        CGlass_WasGlassHitByBullet(hitEnt, &impactPos);
        FUN_002d00b8(hitEnt);
        if (i == centerPellet && shooter != NULL && shooter->IsPed() &&
            static_cast<CPed*>(shooter)->IsPlayer() == 0) {
            CPed* shooterPed = static_cast<CPed*>(shooter);
            CEntity* aimTarget = shooterPed->m_pPointGunAt;
            if (aimTarget != NULL && hitEnt != aimTarget) {
                CVector d1, d2;
                d1.x = aimTarget->m_matrix.pos.x - shooter->m_matrix.pos.x;
                d1.y = aimTarget->m_matrix.pos.y - shooter->m_matrix.pos.y;
                d1.z = aimTarget->m_matrix.pos.z - shooter->m_matrix.pos.z;
                d2.x = colPoint.m_vecPosition.x - shooter->m_matrix.pos.x;
                d2.y = colPoint.m_vecPosition.y - shooter->m_matrix.pos.y;
                d2.z = colPoint.m_vecPosition.z - shooter->m_matrix.pos.z;
                f32 l1 = CVectorSqrt(d1.x * d1.x + d1.y * d1.y + d1.z * d1.z);
                f32 l2 = CVectorSqrt(d2.x * d2.x + d2.y * d2.y + d2.z * d2.z);
                if (l1 > 0.1f && l2 > 0.1f) {
                    f32 inv1 = 1.0f / l1;
                    f32 inv2 = 1.0f / l2;
                    f32 dot = (d1.x * inv1) * (d2.x * inv2) +
                              (d1.y * inv1) * (d2.y * inv2) +
                              (d1.z * inv1) * (d2.z * inv2);
                    f32 ang = 3.1415927f;
                    if (dot > 0.35f) {
                        f32 clampedDot = dot < -1.0f ? -1.0f : (dot > 1.0f ? 1.0f : dot);
                        ang = Acos(clampedDot);
                    }
                    if (ang <= 0.7853982f &&
                        (ang <= 0.2617994f || l2 / l1 >= 0.75f) && l2 / l1 >= 0.99f) {
                        shooterPed->m_shotTime = 0;
                        shooterPed->bObstacleShowedUpDuringKillObjective = false;
                    } else {
                        shooterPed->bObstacleShowedUpDuringKillObjective = true;
                        shooterPed->m_shotTime = m_snTimeInMilliseconds;
                        if (l1 < 10.0f) {
                            SetAttackTimer(shooter, D_00486D9C);
                        } else {
                            SetAttackTimer(shooter, D_00486DA0);
                        }
                    }
                }
            }
        }
        FUN_00167ed0(fireSource, &colPoint, weaponType, shooter);
        if (hitEnt->IsPed()) {
            CPed* victimPed = static_cast<CPed*>(hitEnt);
            hitPedAudio = victimPed;
            s32 ma = victimPed->m_nPedState;
            if (ma == 0x39 || ma == 0x3A || hitEnt == shooter) {
                if (CGame_nastyGame != 0) {
                    CVectorPad sv;
                    sv.x = (colPoint.m_vecPosition.x - victimPed->m_matrix.pos.x) * 0.01f;
                    sv.y = (colPoint.m_vecPosition.y - victimPed->m_matrix.pos.y) * 0.01f;
                    sv.z = 0.01f;
                    if (hitEnt->GetIsOnScreen()) {
                        for (u8 b = 0; b < 8; b++) {
                            CVectorPad sp;
                            sp.x = colPoint.m_vecPosition.x;
                            sp.y = colPoint.m_vecPosition.y;
                            sp.z = colPoint.m_vecPosition.z + 0.15f;
                            CParticle_AddParticle(0, 7, &sp, &sv, 0, 0, 0, 0, 0);
                        }
                    }
                    if (ma == 0x3A) {
                        s32 animId = RpAnimBlendClumpGetFirstAssociation(victimPed->m_pRwObject, 0x1000) ? 0x2A : 0x28;
                        if (gAnimManager == NULL) {
                            CAnimManager_Alloc(0);
                        }
                        CAnimBlendAssociation* assoc = static_cast<CAnimBlendAssociation*>(
                            CAnimManager_BlendAnimation(8.0f, gAnimManager, victimPed->m_pRwObject, 0, animId));
                        if (assoc != NULL) {
                            CAnimBlendAssociation_SetCurrentTime(0, assoc);
                            assoc->m_nFlags = (assoc->m_nFlags & ~ASSOC_FADEOUTWHENDONE) | ASSOC_RUNNING;
                        }
                    }
                }
                continue;
            }
            CVector2D dxy;
            dxy.x = fireSource->x - victimPed->m_matrix.pos.x;
            dxy.y = fireSource->y - victimPed->m_matrix.pos.y;
            u32 dir = CPed_GetLocalDirectionOffset(hitEnt, &dxy);
            CPed_ReactToAttack(hitEnt, shooter);
            f32 l2 = dxy.x * dxy.x + dxy.y * dxy.y;
            if (l2 > 0.0f) {
                f32 inv = 1.0f / CVectorSqrt(l2);
                dxy.x *= inv;
                dxy.y *= inv;
            } else {
                dxy.x = 1.0f;
            }
            s32 knock = ((m_snTimeInMilliseconds - 3000U < victimPed->m_nField6C4) ||
                         !victimPed->bCanBeShotInVehicle) ? 0 : 1;
            if (victimPed->bIsStanding && knock) {
                victimPed->bIsStanding = false;
                victimPed->ApplyMoveForce(dxy.x * -6.0f, dxy.y * -6.0f, 5.0f);
            } else {
                victimPed->ApplyMoveForce(dxy.x * -2.0f, dxy.y * -2.0f, 0.0f);
            }
            if (knock) {
                victimPed->SetFall(1500, dir + 0x1C, 0);
            }
            u32 weaponDamage = (u32)weaponInfo->m_nDamage;
            u32 dmg = quadDmg ? (weaponDamage * 4 < 256 ? weaponDamage * 4 : 255) : weaponDamage;
            victimPed->InflictDamage(shooter, weaponType, (f32)(s32)dmg, 0, dir & 0xFF, 0);
            CEventList_RegisterEvent((victimPed->m_nPedType == 6) ? 0xC : 0xB, 1, hitEnt, shooter, 10000);
            if (CGame_nastyGame != 0) {
                u8 cnt = ((u32)(weaponType - 0x15) < 3) ? 0x20 : 8;
                CVectorPad sv;
                sv.x = (colPoint.m_vecPosition.x - victimPed->m_matrix.pos.x) * 0.01f;
                sv.y = (colPoint.m_vecPosition.y - victimPed->m_matrix.pos.y) * 0.01f;
                sv.z = 0.01f;
                if (hitEnt->GetIsOnScreen()) {
                    for (u8 b = 0; b < cnt; b++) {
                        CParticle_AddParticle(0, 7, &colPoint, &sv, 0, 0, 0, 0, 0);
                    }
                }
                continue;
            }
        } else {
            u32 entityType = (u32)((hitEnt->m_nFlags >> 1) & 7);
            if (entityType == 2) {
                u32 weaponDamage = (u32)weaponInfo->m_nDamage;
                u32 dmg = quadDmg ? (weaponDamage * 4 < 256 ? weaponDamage * 4 : 255) : weaponDamage;
                CVectorPad zeroPos;
                zeroPos.x = 0.0f;
                zeroPos.y = 0.0f;
                zeroPos.z = 0.0f;
                FUN_003e80a0((f32)(s32)dmg, hitEnt, (s32)shooter, weaponType, &zeroPos);
                for (u32 k = 0; k < 16; k++) {
                    CVectorPad sv;
                    sv.x = colPoint.m_vecNormal.x * 0.05f;
                    sv.y = colPoint.m_vecNormal.y * 0.05f;
                    sv.z = colPoint.m_vecNormal.z * 0.05f;
                    CParticle_AddParticle(0, 0, &colPoint, &sv, 0, 0, 0, 0, 0);
                }
                CVector d;
                d.x = colPoint.m_vecPosition.x - fireSource->x;
                d.y = colPoint.m_vecPosition.y - fireSource->y;
                d.z = colPoint.m_vecPosition.z - fireSource->z;
                f32 len = CVectorSqrt(d.x * d.x + d.y * d.y + d.z * d.z) * 0.2f;
                if (len < 2.0f) {
                    len = 2.0f;
                }
                CVectorPad sp;
                sp.x = fireSource->x + (d.x - len * sx);
                sp.y = fireSource->y + (d.y - len * sy);
                sp.z = fireSource->z + d.z;
                CVectorPad zeroVel;
                zeroVel.x = 0.0f;
                zeroVel.y = 0.0f;
                zeroVel.z = 0.0f;
                CParticle_AddParticle(0, 0x44, &sp, &zeroVel, 0, 0, 0, 0, 0);
                CPhysical* hitPhysical = static_cast<CPhysical*>(hitEnt);
                if (!hitPhysical->m_bInfiniteMass) {
                    if (hitEnt->GetIsStatic()) {
                        hitEnt->SetIsStatic(false);
                        hitPhysical->AddToMovingList();
                    }
                    if (!hitEnt->GetIsStatic()) {
                        hitPhysical->ApplyMoveForce(colPoint.m_vecNormal.x * -12.5f,
                                                    colPoint.m_vecNormal.y * -12.5f,
                                                    colPoint.m_vecNormal.z * -12.5f);
                    }
                }
            } else if (entityType == 1 || entityType == 4) {
                CWeapon_AddBulletImpactFx(&colPoint, reinterpret_cast<CVector*>(fireSource));
                if (hitEnt->IsObject()) {
                    CObject* hitObject = static_cast<CObject*>(hitEnt);
                    if (!hitObject->m_bInfiniteMass && hitObject->m_fCollisionDamageMultiplier < 99.9f) {
                        if (hitObject->GetIsStatic() && hitObject->m_fUprootLimit <= 0.0f) {
                            hitObject->SetIsStatic(false);
                            hitObject->AddToMovingList();
                        }
                        if (!hitObject->GetIsStatic()) {
                            hitObject->ApplyMoveForce(colPoint.m_vecNormal.x * -5.0f,
                                                      colPoint.m_vecNormal.y * -5.0f,
                                                      colPoint.m_vecNormal.z * -5.0f);
                        }
                    } else if ((hitObject->m_nCollisionDamageEffect >= 3 || hitObject->m_nHealth != 0) &&
                               !hitObject->m_bBulletProof) {
                        hitObject->ObjectDamage(50.0f);
                    }
                    hitObject->m_nLastWeaponDamaged = (s8)weaponType;
                }
            }
        }
        switch ((u32)((hitEnt->m_nFlags >> 1) & 7)) {
        case 1:
        case 5:
            PlayOneShotScriptObject(0x48, &colPoint, 0);
            break;
        case 2:
            if (!soundPlayed) {
                if (shooter == FindPlayerPed()) {
                    CStats::BulletsThatHit++;
                }
                soundPlayed = 1;
            }
            DMAudio_PlayOneShot(1.0f, 1.0f, &DMAudio,
                        static_cast<CPhysical*>(hitEnt)->m_audioEntityId, 0x3E);
            break;
        case 3:
            if (!soundPlayed) {
                if (shooter == FindPlayerPed()) {
                    CStats::BulletsThatHit++;
                }
                soundPlayed = 1;
            }
            DMAudio_PlayOneShot(1.0f, 1.0f, &DMAudio, hitPedAudio->m_audioEntityId, 0x3D);
            CPed_Say(static_cast<CPed*>(hitEnt), 0x6A);
            break;
        case 4:
            if (!soundPlayed) {
                if (shooter == FindPlayerPed()) {
                    CStats::BulletsThatHit++;
                }
                soundPlayed = 1;
            }
            PlayOneShotScriptObject(0x49, &colPoint, 0);
            break;
        case 6:
            PlayOneShotScriptObject(0x4A, &colPoint, 0);
            break;
        case 7:
            DMAudio_PlayOneShot(1.0f, 1.0f, &DMAudio,
                        static_cast<CPhysical*>(hitEnt)->m_audioEntityId, 0x3D);
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002c7c28);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CWeapon_FireShotgun(CWeapon* weap, CEntity* shooter, CVectorPad* source) {
    CVectorPad origin = *source;
    f32 angle = 0.0f;
    if (-shooter->GetForward().x != 0.0f || shooter->GetForward().y != 0.0f) {
        angle = CVectorAtan2(-shooter->GetForward().x, shooter->GetForward().y);
    }
    f32 rad = angle * 57.295776f * 0.017453216f;
    CVectorPad rot;
    rot.x = -GameSin(rad);
    rot.y = GameCos(rad);
    rot.z = 0.0f;
    rot.Normalise();

    CVectorPad flashPos = origin;
    CVectorPad offset;
    offset.x = -rot.x;
    offset.y = -rot.y;
    offset.z = 0.0f;
    FUN_00169098(&flashPos, &offset, 2);

    flashPos = origin;
    offset.x = rot.x * 0.1f;
    offset.y = rot.y * 0.1f;
    offset.z = 0.0f;
    CParticle_AddParticle(0x3DCCCCCD, 0x12, &flashPos, &offset, 0, 0, 0, 0, 0);
    CVectorPad smokeDir1, smokeDir2, smokeDir3;
    smokeDir1.x = rot.x * 0.15f;
    smokeDir1.y = rot.y * 0.15f;
    smokeDir1.z = 0.0f;
    CParticle_AddParticle(0x3DCCCCCD, 0x12, &flashPos, &smokeDir1, 0, 0, 0, 0, 0);
    smokeDir2.x = rot.x * 0.2f;
    smokeDir2.y = rot.y * 0.2f;
    smokeDir2.z = 0.0f;
    CParticle_AddParticle(0x3DCCCCCD, 0x12, &flashPos, &smokeDir2, 0, 0, 0, 0, 0);
    smokeDir3.x = rot.x * 0.25f;
    smokeDir3.y = rot.y * 0.25f;
    smokeDir3.z = 0.0f;
    CParticle_AddParticle(0x3DCCCCCD, 0x12, &flashPos, &smokeDir3, 0, 0, 0, 0, 0);
    CEventList_RegisterEvent(4, 1, shooter, shooter, 1000);

    CVectorPad lightPos = origin;
    CVectorPad lightDir;
    lightDir.x = 0.0f;
    lightDir.y = 0.0f;
    lightDir.z = 0.0f;
    CPointLights_AddLight(5.0f, 1.0f, 0.8f, 0, 0, &lightPos, &lightDir, 0, 0);

    f32 fireAngle = 0.0f;
    if (shooter->IsPed() && static_cast<CPed*>(shooter)->m_pPointGunAt != NULL) {
        CEntity* target = static_cast<CPed*>(shooter)->m_pPointGunAt;
        fireAngle = CGeneral_GetAngleBetweenPoints(target->GetPosition().x, target->GetPosition().y,
                                 origin.x, origin.y);
    } else {
        f32 forwardX = shooter->GetForward().x;
        if (-forwardX != 0.0f || shooter->GetForward().y != 0.0f) {
            fireAngle = CVectorAtan2(-forwardX, shooter->GetForward().y);
        }
        fireAngle *= 57.295776f;
    }

    s32 quadDmg = 0;
    if (shooter == FindPlayerPed()) {
        quadDmg = IsPowerupFlag0Set(FindPlayerPed()) != 0;
    }
    CWeapon_ProcessShotgunPellets(fireAngle, weap->m_eWeaponType, shooter, &origin, quadDmg, 0);
    if (shooter == FindPlayerPed()) {
        void* pad = GetPad(0);
        CPed* playerX = FindPlayerPed();
        CPed* playerY = FindPlayerPed();
        CPed* playerZ = FindPlayerPed();
        FUN_002839d0(playerX->GetPosition().x, playerY->GetPosition().y,
                     playerZ->GetPosition().z, pad, 0xF0, 0x80);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002c9190);
#endif

INCLUDE_ASM("asm/nonmatchings/weapon", func_002C9658);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CWeapon_FireProjectile(f32 power, CWeapon* weap, CEntity* shooter, CVectorPad* source) {
    s32 quadDmg = 0;
    s32 weaponType = weap->m_eWeaponType;
    if (shooter == FindPlayerPed() && IsPowerupFlag0Set(FindPlayerPed()) != 0) {
        quadDmg = 1;
    }
    if (weaponType == 0xD && shooter->IsPed() &&
        static_cast<CPed*>(shooter)->IsPlayer() != 0) {
        if (FindPlayerPed()->m_Weapons[((CPed*)FindPlayerPed())->GetWeaponSlot(0x24)].m_eWeaponType != 0x24 ||
            FindPlayerPed()->m_Weapons[((CPed*)FindPlayerPed())->GetWeaponSlot(0x24)].m_nAmmoTotal != 0) {
            CPed_GiveWeapon(FindPlayerPed(), 0x24, 1, 1);
        }
        CPed* player = FindPlayerPed();
        s32 slot = ((CPed*)FindPlayerPed())->GetWeaponSlot(0x24);
        player->m_Weapons[slot].m_eWeaponState = 0;
        CPed_SetCurrentWeapon(FindPlayerPed(), 0x24);
    }

    CVectorPad sourcePos, targetPos, projectileSource;
    if (weaponType == 0x20) {
        sourcePos = *source;
        weaponType = 0x12;
        if (shooter->IsPed() && static_cast<CPed*>(shooter)->IsPlayer() != 0) {
            const CCam& cam = TheCamera.Cams[TheCamera.ActiveCam];
            s16 mode = cam.Mode;
            if (mode != 0x22 && mode != 7 && mode != 8 && mode != 0x2A &&
                mode != 0x27 && mode != 0x28 && mode != 0x2D) {
                return 0;
            }
            source->x += cam.Front.x;
            source->y += cam.Front.y;
            source->z += cam.Front.z;
        } else {
            source->x += shooter->GetForward().x;
            source->y += shooter->GetForward().y;
            source->z += shooter->GetForward().z;
        }
        targetPos = *source;
    } else {
        CVectorPad offset = *source - shooter->GetPosition();
        f32 dot = DotProduct(offset, shooter->GetForward());
        if (dot < 0.3f) {
            f32 push = 0.3f - dot;
            source->x += push * shooter->GetForward().x;
            source->y += push * shooter->GetForward().y;
            source->z += push * shooter->GetForward().z;
        }
        targetPos = *source;
        if (targetPos.z - shooter->GetPosition().z > 0.0f) {
            targetPos.x += shooter->GetForward().x * 0.6f;
            targetPos.y += shooter->GetForward().y * 0.6f;
            targetPos.z += shooter->GetForward().z * 0.6f;
        }
        CVectorPad offset2 = *source - shooter->GetPosition();
        f32 dot2 = DotProduct(offset2, shooter->GetForward());
        sourcePos.x = source->x - dot2 * shooter->GetForward().x;
        sourcePos.y = source->y - dot2 * shooter->GetForward().y;
        sourcePos.z = source->z - dot2 * shooter->GetForward().z;
    }

    CWorld_pIgnoreEntity = shooter;
    if (CWorld_GetIsLineOfSightClear(&sourcePos, &targetPos, 1, 1, 0, 1, 0, 0) != 0) {
        projectileSource = *source;
        AddProjectile(power, shooter, weaponType, &projectileSource, quadDmg);
    } else {
        s32 eventWeaponType = weaponType;
        bool removeProjectile = true;
        if (weaponType == 0xC && shooter->IsPed()) {
            sourcePos.x = shooter->GetPosition().x - shooter->GetForward().x;
            sourcePos.y = shooter->GetPosition().y - shooter->GetForward().y;
            sourcePos.z = shooter->GetPosition().z - shooter->GetForward().z - 0.4f;
            projectileSource = sourcePos;
            if (CWorld_TestSphereAgainstWorld(0.5f, &projectileSource, 0, 0, 0, 1, 0, 0, 0) == 0) {
                projectileSource = sourcePos;
                AddProjectile(0.0f, shooter, 0xC, &projectileSource, quadDmg);
                removeProjectile = false;
            } else {
                projectileSource = *source;
                eventWeaponType = 0xC;
            }
        } else {
            projectileSource = *source;
        }
        if (removeProjectile) {
            RemoveNotAdd(shooter, eventWeaponType, &projectileSource);
        }
    }
    CWorld_pIgnoreEntity = NULL;
    if (shooter->IsPed()) {
        CEventList_RegisterEvent(4, 1, shooter, shooter, 1000);
    } else if (shooter->IsVehicle() && static_cast<CVehicle*>(shooter)->m_pDriver != NULL) {
        CEventList_RegisterEvent(4, 2, shooter, static_cast<CVehicle*>(shooter)->m_pDriver, 1000);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002c9660);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeapon_GenerateFlameThrowerParticles(CVectorPad* pos, CVectorPad* dir) {
    CVectorPad zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    s32 rotation = Mul64(CGeneral::GetRandomNumber(), 0x167);
    CParticle_AddParticle(0, 0x4A, pos, &zero, 0, 0, rotation, 0, 100);

    CVectorPad start = *pos;
    CVectorPad velocity = *dir;
    CVectorPad center = start + velocity;
    FUN_00319878(&start, &velocity);

    dir->x *= 0.9f;
    dir->y *= 0.9f;
    dir->z *= 0.9f;
    s32 size = Mul64(CGeneral::GetRandomNumber(), 10) + 0x55;
    CParticle_AddParticle(0, 0x4A, &center, dir, 0, 0, size, 0, 600);

    dir->x *= 0.9f;
    dir->y *= 0.9f;
    dir->z *= 0.9f;
    size = Mul64(CGeneral::GetRandomNumber(), 10) + 0x55;
    CParticle_AddParticle(0, 0x4A, &center, dir, 0, 0, size, 0, 600);

    dir->x *= 0.9f;
    dir->y *= 0.9f;
    dir->z *= 0.9f;
    size = Mul64(CGeneral::GetRandomNumber(), 10) + 0x55;
    CParticle_AddParticle(0, 0x4A, &center, dir, 0, 0, size, 0, 600);

    dir->x *= 0.9f;
    dir->y *= 0.9f;
    dir->z *= 0.9f;
    size = Mul64(CGeneral::GetRandomNumber(), 10) + 0x55;
    CParticle_AddParticle(0, 0x4A, &center, dir, 0, 0, size, 0, 600);

    dir->x *= 0.9f;
    dir->y *= 0.9f;
    dir->z *= 0.9f;
    size = Mul64(CGeneral::GetRandomNumber(), 10) + 0x55;
    CParticle_AddParticle(0, 0x4A, &center, dir, 0, 0, size, 0, 600);
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002c9d70);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CWeapon_FireAreaEffect(CWeapon* weap, CEntity* shooter, CVectorPad* source) {
    CWeaponInfo* info = GetWeaponInfoForType(weap->m_eWeaponType);
    CVectorPad origin = *source;
    f32 angle = 0.0f;
    if (-shooter->GetForward().x != 0.0f || shooter->GetForward().y != 0.0f) {
        angle = CVectorAtan2(-shooter->GetForward().x, shooter->GetForward().y);
    }

    CVectorPad target, dir;
    if (shooter == FindPlayerPed() &&
        (Using3rdPersonMouseCam(&TheCamera.Cams[0]) != 0 ||
         ((static_cast<CPed*>(shooter)->m_nPlayerFlagsCC8 >> 0x33) & 1) != 0)) {
        CVectorPad src = origin;
        CVectorPad out1, out2;
        Find3rdPersonCamTargetVector(info->m_fRange, &TheCamera, &src, &out1, &out2);
        f32 invRange = 1.0f / info->m_fRange;
        dir.x = invRange * (out2.x - out1.x);
        dir.y = invRange * (out2.y - out1.y);
        dir.z = invRange * (out2.z - out1.z);
        target = out2;
    } else {
        CEntity* targetEntity = NULL;
        if (shooter->IsPed()) {
            targetEntity = static_cast<CPed*>(shooter)->m_pPointGunAt;
        }
        if (targetEntity != NULL) {
            if (targetEntity->IsPed()) {
                static_cast<CPed*>(targetEntity)->m_pedIK.GetComponentPosition(dir, 1);
                dir.x -= shooter->GetPosition().x;
                dir.y -= shooter->GetPosition().y;
                dir.z -= shooter->GetPosition().z;
            } else {
                dir.x = targetEntity->GetPosition().x - shooter->GetPosition().x;
                dir.y = targetEntity->GetPosition().y - shooter->GetPosition().y;
                dir.z = targetEntity->GetPosition().z - shooter->GetPosition().z;
            }
            dir.Normalise();
            dir.x *= 0.5f;
            dir.y *= 0.5f;
            dir.z *= 0.5f;
        } else {
            f32 rad = angle * 57.295776f * 0.017453216f;
            dir.x = -GameSin(rad) * 0.5f;
            dir.y = GameCos(rad) * 0.5f;
            dir.z = 0.0f;
        }
        target.x = origin.x + dir.x;
        target.y = origin.y + dir.y;
        target.z = origin.z + dir.z;
    }

    CVectorPad shotStart = origin;
    CVectorPad shotTarget = target;
    FUN_00179708(shooter, weap->m_eWeaponType, &shotStart, &shotTarget);
    shotStart = origin;
    shotTarget = dir;
    CWeapon_GenerateFlameThrowerParticles(&shotStart, &shotTarget);

    if (shooter == FindPlayerPed()) {
        for (u32 i = 0; i < FindPlayerPed()->m_nNumNearPeds; i++) {
            CPed* nearPed = FindPlayerPed()->m_apNearPeds[i];
            if (nearPed->CharCreatedBy == 1 &&
                IsPedInControl(FindPlayerPed()->m_apNearPeds[i]) != 0 &&
                FindPlayerPed()->m_apNearPeds[i]->m_nPedState != 9) {
                CPed_SetFlee(FindPlayerPed()->m_apNearPeds[i], shooter, 10000);
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002ca078);
#endif

INCLUDE_ASM("asm/nonmatchings/weapon", func_002CA598);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CWeapon_LaserScopeDot(CWeapon* weap, CVectorPad* outScreenPos, f32* outSize) {
    CWeaponInfo* info = GetWeaponInfoForType(weap->m_eWeaponType);
    f32 range = info->m_fRange;
    const CCam& cam = TheCamera.Cams[TheCamera.ActiveCam];
    CVectorPad dir = cam.Front;
    CVectorPad start;
    start.x = cam.Source.x + dir.x * 0.5f;
    start.y = cam.Source.y + dir.y * 0.5f;
    start.z = cam.Source.z + dir.z * 0.5f;
    dir.Normalise();
    CVectorPad end;
    end.x = dir.x * range + start.x;
    end.y = dir.y * range + start.y;
    end.z = dir.z * range + start.z;

    CColPoint colPoint;
    CEntity* hitEntity = NULL;
    if (CWorld_ProcessLineOfSight(&start, &end, &colPoint, &hitEntity, 1, 1, 1, 1, 0, 0, 0, 0, 0) == 0) {
        return 0;
    }
    f32 screenWidth;
    f32 screenHeight;
    if (CSprite_CalcScreenCoors(&colPoint, outScreenPos, &screenWidth, &screenHeight, 1) == 0) {
        return 0;
    }
    f32 clamped = (screenWidth > 125.0f) ? 125.0f : screenWidth;
    *outSize = 8.0f - (1.0f - clamped * 0.008f) * 5.0f;
    CCoronas_RegisterCorona(1.2f, 50.0f, 0, 1.5f, reinterpret_cast<u8*>(weap) + 7, 0x80, 0, 0, 0xFF,
                 &colPoint, 0, 0);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002ca5a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CWeapon_FireSniper(CWeapon* weap, CEntity* shooter) {
    s32 quadDmg = 0;
    if (shooter == FindPlayerPed() && IsPowerupFlag0Set(FindPlayerPed()) != 0) {
        quadDmg = 1;
    }

    CCam& cam = TheCamera.Cams[TheCamera.ActiveCam];
    s16 mode = cam.Mode;
    if (shooter != FindPlayerPed() ||
        mode == CCam::MODE_M16_1STPERSON || mode == CCam::MODE_SNIPER ||
        mode == CCam::MODE_CAMERA || mode == CCam::MODE_ROCKETLAUNCHER ||
        mode == CCam::MODE_M16_1STPERSON_RUNABOUT || mode == CCam::MODE_SNIPER_RUNABOUT ||
        mode == CCam::MODE_ROCKETLAUNCHER_RUNABOUT) {
        CVectorPad source = cam.Source;
        CVectorPad dir = cam.Front;
        if (dir.x * 0.0f + dir.y * -0.9894f + dir.z * 0.145f > 0.997f) {
            CCoronas_MoonSize = (CCoronas_MoonSize + 1) & 7;
        }
        dir.Normalise();
        CVectorPad vel = dir * 16.0f;
        CVectorPad start = source;

        FUN_003c11e8(shooter, weap->m_eWeaponType, &start, &vel, quadDmg);

        if (shooter == FindPlayerPed()) {
            CPad* pad = CPad::GetPad(0);
            FUN_002839d0(FindPlayerPed()->GetPosition().x, FindPlayerPed()->GetPosition().y,
                         FindPlayerPed()->GetPosition().z, pad, 0xF0, 0x80);
            CWeapon_RemoveBulletTrace(shooter, reinterpret_cast<CVector*>(&source));
            CamShakeNoPos(0.2f, &TheCamera);
        }

        if (shooter->IsPed()) {
            CEventList_RegisterEvent(4, 1, shooter, shooter, 1000);
        } else if (shooter->IsVehicle() && static_cast<CVehicle*>(shooter)->m_pDriver != NULL) {
            CEventList_RegisterEvent(4, 2, shooter, static_cast<CVehicle*>(shooter)->m_pDriver, 1000);
        }
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002ca880);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CWeapon_TakePhotograph(CWeapon* weap, CEntity* shooter) {
    if (TheCamera.Cams[TheCamera.ActiveCam].Mode != CCam::MODE_CAMERA) {
        return 0;
    }
    CWeapon_bPhotographHasBeenTaken = 1;
    CWeapon_PhotographFrameCounter = 0;
    DirectlyEnqueueSample(AudioManager, 0x24, 0, 0, 1, 0x5622, 0x7F, 0x14);
    CStats::PhotosTaken++;
    D_004CD558 = 1;

    CPool* pedPool = CPools::GetPedPool();
    for (s32 i = pedPool->GetSize() - 1; i >= 0; i--) {
        CPed* ped = pedPool->GetSlot<CPed>(i, 0xD20);
        if (ped != NULL) {
            CVectorPad diff = ped->GetPosition() - TheCamera.GetPosition();
            if (diff.Magnitude() < 125.0f) {
                CVectorPad pos = ped->GetPosition();
                pos.z += 0.8f;
                f32 screenPos[2];
                f32 dummy1;
                u8 dummy2[4];
                if (CSprite_CalcScreenCoors(&pos, screenPos, &dummy1, dummy2, 0) != 0 &&
                    screenPos[0] > 64.0f && screenPos[0] < 576.0f &&
                    screenPos[1] > 44.8f && screenPos[1] < 403.2f) {
                    CVectorPad start = TheCamera.GetForward() * 2.0f + TheCamera.GetPosition();
                    CColPoint colPoint;
                    CEntity* hitEnt = NULL;
                    if (CWorld::ProcessLineOfSight(&start, &pos, &colPoint, &hitEnt,
                                                   1, 1, 1, 1, 0, 0, 0, 0, 0) == 0 ||
                        hitEnt == ped) {
                        ped->bHasBeenPhotographed = true;
                    }
                }
            }
        }
    }

    CPool* vehPool = CPools::GetVehiclePool();
    for (s32 i = vehPool->GetSize() - 1; i >= 0; i--) {
        CVehicle* veh = vehPool->GetSlot<CVehicle>(i, 0x8C0);
        if (veh != NULL) {
            CVectorPad diff = veh->GetPosition() - TheCamera.GetPosition();
            if (diff.Magnitude() < 125.0f) {
                CVectorPad pos = veh->GetPosition();
                pos.z += 0.8f;
                f32 screenPos[2];
                f32 dummy1;
                u8 dummy2[4];
                if (CSprite_CalcScreenCoors(&pos, screenPos, &dummy1, dummy2, 0) != 0 &&
                    screenPos[0] > 64.0f && screenPos[0] < 576.0f &&
                    screenPos[1] > 44.8f && screenPos[1] < 403.2f) {
                    CVectorPad start = TheCamera.GetForward() * 2.0f + TheCamera.GetPosition();
                    CColPoint colPoint;
                    CEntity* hitEnt = NULL;
                    if (CWorld::ProcessLineOfSight(&start, &pos, &colPoint, &hitEnt,
                                                   1, 1, 1, 1, 0, 0, 0, 0, 0) == 0 ||
                        hitEnt == veh) {
                        veh->m_nFlags268 |= 0x2000000ULL;
                    }
                }
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002cac30);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CWeapon_FireM16_1stPerson(CWeapon* weap, CEntity* shooter) {
    CCam& cam = TheCamera.Cams[TheCamera.ActiveCam];
    s16 mode = cam.Mode;
    if (mode != CCam::MODE_M16_1STPERSON && mode != CCam::MODE_SNIPER &&
        mode != CCam::MODE_CAMERA && mode != CCam::MODE_ROCKETLAUNCHER &&
        mode != CCam::MODE_M16_1STPERSON_RUNABOUT && mode != CCam::MODE_SNIPER_RUNABOUT &&
        mode != CCam::MODE_ROCKETLAUNCHER_RUNABOUT && mode != CCam::MODE_HELICANNON_1STPERSON) {
        return 0;
    }
    CWeaponInfo* info = GetWeaponInfoForType(weap->m_eWeaponType);
    CVectorPad source = cam.Source;
    CVectorPad target = source + cam.Front * info->m_fRange;
    CWorld::bIncludeBikers = 1;
    CWorld_bIncludeDeadPeds = 1;
    D_004CD2D2 = 1;
    CWorld_pIgnoreEntity = shooter;
    CColPoint colPoint;
    CEntity* hitEnt = NULL;
    s32 hit = CWeapon_ProcessLineOfSight(&source, &target, &colPoint, &hitEnt,
                                         weap->m_eWeaponType, shooter, 1, 1, 1, 1, 1, 0, 1, 1);
    if (hit != 0) {
        CWeapon_CheckForShootingVehicleOccupant(&hitEnt, &colPoint, &source, &target);
    }
    s32 waterHit = CWeapon_CheckWaterHit(weap, reinterpret_cast<CVector*>(&source),
                                         reinterpret_cast<CVector*>(&target), &colPoint, hit != 0);
    CWorld_bIncludeDeadPeds = 0;
    CWorld::bIncludeBikers = 0;
    D_004CD2D2 = 0;
    CWorld_pIgnoreEntity = NULL;

    CVector2D dir2d;
    f32 dx = cam.Front.x;
    f32 dy = cam.Front.y;
    f32 len2 = dx * dx + dy * dy;
    if (len2 <= 0.0f) {
        dir2d.x = 1.0f;
        dir2d.y = dy;
    } else {
        f32 inv = 1.0f / CVectorSqrt(len2);
        dir2d.x = dx * inv;
        dir2d.y = dy * inv;
    }

    CWeapon_DoBulletImpact(weap, shooter, hitEnt, &source, &target, &colPoint, &dir2d, waterHit);

    if (hitEnt != NULL && hitEnt->IsObject()) {
        hitEnt->m_nLastWeaponDamaged = (s8)weap->m_eWeaponType;
    }

    s32 waterType = (weap->m_eWeaponType == 0x22 || weap->m_eWeaponType == 0x25) ? 0x14 : 4;
    CVectorPad waterPos;
    if (CheckBulletHitEmpireAircraft(&source, &target, &waterPos, waterType, 0) != 0) {
        CVectorPad zero(0.0f, 0.0f, 0.0f);
        for (u32 i = 0; i < 16; i++) {
            CParticle_AddParticle(0, 0, &waterPos, &zero, 0, 0, 0, 0, 0);
        }
    }

    if (shooter != FindPlayerPed()) {
        return 1;
    }

    f32 shake = 0.0002f;
    if (weap->m_eWeaponType == 0x1D) {
        shake = 0.00015f;
    } else if (weap->m_eWeaponType == 0x1C ||
               weap->m_eWeaponType == 0x22 || weap->m_eWeaponType == 0x25) {
        shake = 0.0003f;
    }
    if (FindPlayerPed()->bIsDucking || FindPlayerPed()->m_attachedTo != NULL) {
        shake *= 0.3f;
    }
    cam.Beta += (f32)(s32)((CGeneral::GetRandomNumber() & 0x7F) - 0x40) * shake;
    cam.Alpha += (f32)(s32)((CGeneral::GetRandomNumber() & 0x7F) - 0x40) * shake;
    f32 rate = (20.0f - (f32)info->m_nFiringRate) * 0.0125f;
    if (rate < 0.0f) rate = 0.0f;
    if (rate > 1.0f) rate = 1.0f;
    u32 freq = (u32)(s32)(rate * 80.0f + 130.0f) & 0xFF;
    CPad::GetPad(0)->StartShake((s16)(s32)((ms_fTimeStep * 20000.0f) / (f32)freq), freq);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002cb1d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CWeapon_FireInstantHitFromCar(CWeapon* weap, CVehicle* vehicle, s32 left, s32 right) {
    struct CollisionAudioTreeNode {
        u8 m_pad00[0x08];
        CollisionAudioTreeNode* m_pLeft;   // 0x08
        CollisionAudioTreeNode* m_pRight;  // 0x0C
        u32 m_nKey;                        // 0x10
        void* m_pValue;                    // 0x14
    };
    struct CollisionAudioTree {
        u8 m_pad00[0x04];
        CollisionAudioTreeNode* m_pRoot;   // 0x04
    };
    struct CollisionAudioEntity {
        u8 m_pad00[0x08];
        u16 m_nId;                         // 0x08
    };
    struct BulletImpactAudioEvent {
        u16 m_nType;                       // 0x00
        u8 m_nSurface;                     // 0x02
        u8 m_nPad03;                       // 0x03
        u16 m_nAttachmentId;               // 0x04
        u16 m_nEntityId;                   // 0x06
        u16 m_nPiece;                      // 0x08
        u16 m_nDamage;                     // 0x0A
        u8 m_nDirection;                   // 0x0C
        CVector m_vecPosition;             // 0x0D (packed in retail layout)
    };
    struct BulletImpactShortEvent {
        u16 m_nType;                       // 0x00
        u8 m_nSurface;                     // 0x02
        u8 m_nPad03;                       // 0x03
        u16 m_nEntityId;                   // 0x04
        u16 m_nAttachmentId;               // 0x06
        u16 m_nDamage;                     // 0x08
        u8 m_nWeapon;                      // 0x0A
    };

    CWeaponInfo* info = GetWeaponInfoForType(weap->m_eWeaponType);
    CVehicleModelInfo* modelInfo =
        reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(vehicle->m_nModelIndex));
    CPed* driver = static_cast<CPed*>(vehicle->m_pDriver);
    u32 quadDmg = 0;
    if (driver != NULL && driver == FindPlayerPed() && IsPowerupFlag0Set(FindPlayerPed()) != 0) {
        quadDmg = 1;
    }

    CVectorPad start, end, muzzle;
    s32 vtype = vehicle->m_vehType;
    if (vtype == 6 || vtype == 9 || vtype == 2 || vtype == 8) {
        if (driver != NULL) {
            start = info->m_vecFireOffset;
            void* anim = GetAnimHierarchyFromSkinClump(driver->m_pRwObject);
            s32 nodeIdx = RpHAnimIDGetIndex(anim, driver->m_pBoneNodeInfo->m_nBoneId);
            u8* matrices = RpHAnimHierarchyGetMatrixArray(anim);
            TransformPoints4f(&start, &start, 1, matrices + nodeIdx * 0x40);
            start += ms_fTimeStep * vehicle->m_vecFrictionMoveSpeed;
            f32 range = info->m_fRange;
            if (left == 0) {
                if (right == 0) {
                    end = start + range * vehicle->m_matrix.up;
                } else {
                    end = start + range * vehicle->m_matrix.right;
                }
            } else {
                end = start - range * vehicle->m_matrix.right;
            }
            muzzle = start;
        } else {
            const CVectorPad& frontSeat = modelInfo->GetFrontSeatPosn();
            CColModel* colModel = modelInfo->base.GetColModel();
            if (left == 0) {
                if (right == 0) {
                    f32 ox = (f32)(u8)CGeneral::GetRandomNumber() * 0.001f - 0.4f;
                    f32 oy = frontSeat.y + colModel->m_boundBox.m_vecMax.y + 0.2f;
                    f32 oz = frontSeat.z + 0.55f;
                    start = vehicle->m_matrix * CVectorPad(ox, oy, oz)
                          + ms_fTimeStep * vehicle->m_vecFrictionMoveSpeed;
                    f32 range = info->m_fRange;
                    f32 tz = frontSeat.z + 0.5f;
                    end = vehicle->m_matrix * CVectorPad(0.0f, range, tz);
                } else {
                    f32 ox = colModel->m_boundBox.m_vecMax.x + 0.25f;
                    f32 oy = frontSeat.y - 0.18f + (f32)(u8)CGeneral::GetRandomNumber() * 0.001f;
                    f32 oz = frontSeat.z + 0.52f;
                    start = vehicle->m_matrix * CVectorPad(ox, oy, oz)
                          + ms_fTimeStep * vehicle->m_vecFrictionMoveSpeed;
                    f32 range = info->m_fRange;
                    f32 ty = frontSeat.y;
                    f32 tz = frontSeat.z + 0.5f;
                    end = vehicle->m_matrix * CVectorPad(range, ty, tz);
                }
            } else {
                f32 ox = -colModel->m_boundBox.m_vecMax.x - 0.25f;
                f32 oy = frontSeat.y - 0.05f + (f32)(u8)CGeneral::GetRandomNumber() * 0.001f;
                f32 oz = frontSeat.z + 0.63f;
                start = vehicle->m_matrix * CVectorPad(ox, oy, oz)
                      + ms_fTimeStep * vehicle->m_vecFrictionMoveSpeed;
                f32 range = -info->m_fRange;
                f32 ty = frontSeat.y;
                f32 tz = frontSeat.z + 0.6f;
                end = vehicle->m_matrix * CVectorPad(range, ty, tz);
            }
            muzzle = start;
        }
    } else {
        CPed* driverPed = static_cast<CPed*>(vehicle->m_pDriver);
        if (left == 0) {
            start.x = info->m_vecFireOffset.x * 1.8f;
            start.y = info->m_vecFireOffset.y * 1.8f;
            start.z = info->m_vecFireOffset.z * 1.8f - 0.1f;
        } else {
            start = info->m_vecFireOffset;
        }
        void* anim = GetAnimHierarchyFromSkinClump(driverPed->m_pRwObject);
        s32 nodeIdx = RpHAnimIDGetIndex(anim, driverPed->m_pBoneNodeInfo->m_nBoneId);
        u8* matrices = RpHAnimHierarchyGetMatrixArray(anim);
        TransformPoints4f(&start, &start, 1, matrices + nodeIdx * 0x40);
        start += ms_fTimeStep * vehicle->m_vecFrictionMoveSpeed;
        f32 range = info->m_fRange;
        if (left == 0) {
            end = start + range * vehicle->m_matrix.right;
        } else {
            end = start - range * vehicle->m_matrix.right;
        }
        muzzle = start;
    }

    end.x += (f32)(u8)CGeneral::GetRandomNumber() * 0.01f - 1.28f;
    end.y += (f32)(u8)CGeneral::GetRandomNumber() * 0.01f - 1.28f;
    end.z += (f32)(u8)CGeneral::GetRandomNumber() * 0.01f - 1.28f;

    CWeapon_DoDriveByAutoAiming(FindPlayerPed(), vehicle, &start, &end);
    CEventList_RegisterEvent(4, 1, FindPlayerPed(), FindPlayerPed(), 1000);
    if (GetLookingLRBFirstPerson(reinterpret_cast<u8*>(&TheCamera)) != 0 || FUN_00377520(reinterpret_cast<u8*>(&TheCamera)) != 0) {
        CVectorPad flashDir = muzzle - end;
        f32 lenSqr = flashDir.x * flashDir.x + flashDir.y * flashDir.y + flashDir.z * flashDir.z;
        if (lenSqr > 0.0f) {
            f32 invLen = 1.0f / CVectorSqrt(lenSqr);
            flashDir.x *= invLen;
            flashDir.y *= invLen;
            flashDir.z *= invLen;
        } else {
            flashDir.x = 1.0f;
        }
        CVectorPad flashPos = muzzle;
        FUN_00169098(&flashPos, &flashDir, 1);
    } else {
        CVectorPad flashDir = start - end;
        f32 lenSqr = flashDir.x * flashDir.x + flashDir.y * flashDir.y + flashDir.z * flashDir.z;
        if (lenSqr > 0.0f) {
            f32 invLen = 1.0f / CVectorSqrt(lenSqr);
            flashDir.x *= invLen;
            flashDir.y *= invLen;
            flashDir.z *= invLen;
        } else {
            flashDir.x = 1.0f;
        }
        CVectorPad flashPos = start;
        FUN_00169098(&flashPos, &flashDir, 1);
    }
    CEventList_RegisterEvent(4, 2, vehicle, FindPlayerPed(), 1000);
    CVectorPad zeroDir;
    zeroDir.x = 0.0f;
    zeroDir.y = 0.0f;
    zeroDir.z = 0.0f;
    CVectorPad lightPos = start;
    CPointLights_AddLight(5.0f, 1.0f, 0.8f, 0, 0, &lightPos, &zeroDir, 0, 0);

    CWorld::bIncludeBikers = 1;
    CWorld_pIgnoreEntity = vehicle;
    CColPoint colPoint;
    CEntity* hitEnt = NULL;
    CWeapon_ProcessLineOfSight(&start, &end, &colPoint, &hitEnt, weap->m_eWeaponType,
                               static_cast<CEntity*>(vehicle->m_pDriver), 1, 1, 1, 1, 1, 0, 1, 1);
    CWorld_pIgnoreEntity = NULL;
    CWorld::bIncludeBikers = 0;
    if ((m_FrameCounter & 3) == 0) {
        CWeapon_MakePedsJumpAtShot(vehicle, &start, &end);
    }

    CVectorPad impactPos;
    if (hitEnt == NULL) {
        f32 scale = 30.0f / info->m_fRange;
        impactPos.x = start.x + scale * (end.x - start.x);
        impactPos.y = start.y + scale * (end.y - start.y);
        impactPos.z = start.z + scale * (end.z - start.z);
    } else {
        impactPos = colPoint.m_vecPosition;

        CPed* hitPed = NULL;
        CSpecialCarAttachment* hitAttachment = NULL;
        CPed* hitPedAudio = NULL;
        if (hitEnt->IsPed() ||
            (hitEnt->IsSpecialEntity() &&
             static_cast<CSpecialCarEntity*>(hitEnt)->m_pAttachedEntity != NULL &&
             static_cast<CSpecialCarEntity*>(hitEnt)->m_pAttachedEntity->IsType(func_00474108) != 0)) {
            if (hitEnt->IsPed()) {
                hitPed = static_cast<CPed*>(hitEnt);
                hitPedAudio = hitPed;
            } else {
                hitAttachment = static_cast<CSpecialCarEntity*>(hitEnt)->m_pAttachedEntity;
            }
            s32 pedState = FUN_001cfce0(hitEnt);
            if ((u32)(pedState - 0x39) >= 2) {
                f32 dxy[2];
                dxy[0] = start.x - hitEnt->m_matrix.pos.x;
                dxy[1] = start.y - hitEnt->m_matrix.pos.y;

                f32 heading;
                if (hitPed == NULL) {
                    CPedNearObjectState* state = static_cast<CPedNearObjectState*>(hitAttachment->m_pData);
                    if (state == NULL) {
                        u8 outByte;
                        state = static_cast<CPedNearObjectState*>(
                            ResolveScriptHandleState(hitAttachment, hitAttachment->m_aKey0A, &outByte));
                        hitAttachment->m_pData = state;
                        hitAttachment->m_nUnk04 = outByte;
                    }
                    heading = state->m_fHeadingB8;
                } else {
                    heading = hitPed->m_fRotationCur;
                }
                u32 dir = CPed_GetLocalDirection(heading, dxy);

                if (hitPed != NULL) {
                    CPed_ReactToAttack(hitPed, FindPlayerPed());
                    if (CheckPedTaskState(hitPed) != 0) {
                        FUN_001d19e8(hitPed);
                        if (gAnimManager == NULL) CAnimManager_Alloc(0);
                        if (ClumpHasAnimAssociation(gAnimManager, hitPed->m_pRwObject, dir + 0x20) == NULL) {
                            if (gAnimManager == NULL) CAnimManager_Alloc(0);
                            CAnimBlendAssociation* assoc = static_cast<CAnimBlendAssociation*>(
                                CAnimManager_AddAnimation(gAnimManager, hitPed->m_pRwObject, 0, dir + 0x20));
                            assoc->m_fBlendAmount = 0.0f;
                            assoc->m_fBlendDelta = 8.0f;
                        }
                    }
                    u32 damage = (u32)info->m_nDamage;
                    if (quadDmg != 0) {
                        u32 boosted = damage * 4;
                        damage = (boosted < 256) ? boosted : 255;
                    }
                    CPed_InflictDamageFromDriveBy((f32)(s32)(damage * 3), hitPed, vehicle, 0x2D,
                                                  colPoint.m_nPieceTypeB, dir & 0xFF, 0);
                }

                if (CEntity_GetIsOnScreen(hitEnt) != 0 && CGame_nastyGame != 0) {
                    CVectorPad bloodPos;
                    bloodPos.x = hitEnt->m_matrix.pos.x;
                    bloodPos.y = hitEnt->m_matrix.pos.y;
                    bloodPos.z = hitEnt->m_matrix.pos.z + 0.8f;
                    for (u32 i = 0; i < 4; i++) {
                        CVectorPad bloodVel;
                        bloodVel.x = -0.1f + 0.2f * RandFloat01();
                        bloodVel.y = -0.1f + 0.2f * RandFloat01();
                        bloodVel.z = -0.1f + 0.2f * RandFloat01();
                        CParticle_AddParticle(0, 6, &bloodPos, &bloodVel, 0, 0, 0, 0, 0);
                    }
                }

                if (hitPed != NULL) {
                    CPed* player;
                    s32 eventType;
                    if (hitPed->m_nPedType == 6) {
                        player = FindPlayerPed();
                        eventType = 0xC;
                    } else {
                        player = FindPlayerPed();
                        eventType = 0xB;
                    }
                    CEventList_RegisterEvent(eventType, 1, hitPed, player, 10000);
                } else {
                    u32 damage = (u32)info->m_nDamage;
                    if (quadDmg != 0) {
                        u32 boosted = damage * 4;
                        damage = (boosted < 256) ? boosted : 255;
                    }
                    BulletImpactAudioEvent event;
                    event.m_nType = 0x1A;
                    event.m_nSurface = D_0051E230;
                    event.m_nAttachmentId = hitAttachment->m_nUnk08;
                    CollisionAudioTree* tree =
                        *reinterpret_cast<CollisionAudioTree**>(gScriptNetContext + 0x7C);
                    CollisionAudioTreeNode* treeSentinel = reinterpret_cast<CollisionAudioTreeNode*>(tree);
                    CollisionAudioTreeNode* node = tree->m_pRoot;
                    CollisionAudioTreeNode* best = treeSentinel;
                    u32 key = reinterpret_cast<u32>(vehicle);
                    while (node != NULL) {
                        u32 nodeKey = node->m_nKey;
                        if (nodeKey < key) {
                            node = node->m_pRight;
                        } else {
                            best = node;
                            node = node->m_pLeft;
                        }
                    }
                    CollisionAudioTreeNode* found = treeSentinel;
                    if (best != treeSentinel && best->m_nKey <= key) {
                        found = best;
                    }
                    CollisionAudioEntity* audio = (found == treeSentinel)
                        ? NULL
                        : static_cast<CollisionAudioEntity*>(found->m_pValue);
                    event.m_nEntityId = (audio != NULL) ? audio->m_nId : 0;
                    event.m_nPiece = colPoint.m_nPieceTypeB;
                    event.m_nDamage = (u16)damage;
                    event.m_nDirection = (u8)dir;
                    event.m_vecPosition.x = hitEnt->m_matrix.pos.x;
                    event.m_vecPosition.y = hitEnt->m_matrix.pos.y;
                    event.m_vecPosition.z = hitEnt->m_matrix.pos.z + 0.8f;
                    (void)event;
                }
            }
        } else {
            u32 entityType = hitEnt->GetEntityTypeMask();
            if (entityType == 4) {
                CEntity* player = FindPlayerPed();
                u32 damage = (u32)info->m_nDamage;
                if (quadDmg != 0) {
                    u32 boosted = damage * 4;
                    damage = (boosted < 256) ? boosted : 255;
                }
                CVectorPad zeroPos;
                zeroPos.x = 0.0f;
                zeroPos.y = 0.0f;
                zeroPos.z = 0.0f;
                CEntity_DamageFromDriveBy((f32)(s32)damage, hitEnt, player, 0x2D, &zeroPos);
            } else if (entityType == 0xE) {
                CSpecialCarEntity* special = static_cast<CSpecialCarEntity*>(hitEnt);
                CSpecialCarAttachment* attachment = special->m_pAttachedEntity;
                if (attachment != NULL && attachment->IsType(func_00470C20) != 0) {
                    u32 damage = (u32)info->m_nDamage;
                    if (quadDmg != 0) {
                        u32 boosted = damage * 4;
                        damage = (boosted < 256) ? boosted : 255;
                    }
                    BulletImpactShortEvent event;
                    event.m_nType = 0x0C;
                    event.m_nSurface = D_0051E248;
                    u32 key = reinterpret_cast<u32>(FindPlayerPed());
                    CollisionAudioTree* tree =
                        *reinterpret_cast<CollisionAudioTree**>(gScriptNetContext + 0x7C);
                    CollisionAudioTreeNode* treeSentinel = reinterpret_cast<CollisionAudioTreeNode*>(tree);
                    CollisionAudioTreeNode* node = tree->m_pRoot;
                    CollisionAudioTreeNode* best = treeSentinel;
                    while (node != NULL) {
                        u32 nodeKey = node->m_nKey;
                        if (nodeKey < key) {
                            node = node->m_pRight;
                        } else {
                            best = node;
                            node = node->m_pLeft;
                        }
                    }
                    CollisionAudioTreeNode* found = treeSentinel;
                    if (best != treeSentinel && best->m_nKey <= key) {
                        found = best;
                    }
                    CollisionAudioEntity* audio = (found == treeSentinel)
                        ? NULL
                        : static_cast<CollisionAudioEntity*>(found->m_pValue);
                    event.m_nEntityId = (audio != NULL) ? audio->m_nId : 0;
                    event.m_nAttachmentId = attachment->m_nUnk08;
                    event.m_nDamage = (u16)damage;
                    event.m_nWeapon = 0x2D;
                    (void)event;
                }
            } else {
                CVectorPad hitPos = colPoint.m_vecPosition;
                CGlass_WasGlassHitByBullet(hitEnt, &hitPos);
            }
        }

        s32 debrisType = 0;
        s32 impactSound = -1;
        s32 impactAudioId = 0;
        switch ((u32)((hitEnt->m_nFlags >> 1) & 7)) {
        case 1:
        case 5:
            debrisType = 0x48;
            break;
        case 2:
            if (vehicle != NULL && vehicle->m_pDriver != NULL &&
                static_cast<CPed*>(vehicle->m_pDriver) == FindPlayerPed()) {
                CStats::BulletsThatHit++;
            }
            impactAudioId = static_cast<CPhysical*>(hitEnt)->m_audioEntityId;
            impactSound = 0x3E;
            break;
        case 3:
            if (vehicle != NULL && vehicle->m_pDriver != NULL &&
                static_cast<CPed*>(vehicle->m_pDriver) == FindPlayerPed()) {
                CStats::BulletsThatHit++;
            }
            DMAudio_PlayOneShot(1.0f, 1.0f, &DMAudio, hitPedAudio->m_audioEntityId, 0x3D);
            CPed_Say(static_cast<CPed*>(hitEnt), 0x6A);
            break;
        case 4: {
            if (vehicle != NULL && vehicle->m_pDriver != NULL &&
                static_cast<CPed*>(vehicle->m_pDriver) == FindPlayerPed()) {
                CStats::BulletsThatHit++;
                CObject* hitObject = static_cast<CObject*>(hitEnt);
                if (!hitObject->m_bInfiniteMass &&
                    hitObject->m_fCollisionDamageMultiplier < 99.9f) {
                    if (hitObject->GetIsStatic() && hitObject->m_fUprootLimit <= 0.0f) {
                        hitObject->SetIsStatic(false);
                        hitObject->AddToMovingList();
                    }
                    if (!hitObject->GetIsStatic()) {
                        hitObject->ApplyMoveForce(colPoint.m_vecNormal.x * -4.0f,
                                                  colPoint.m_vecNormal.y * -4.0f,
                                                  colPoint.m_vecNormal.z * -4.0f);
                    }
                } else if ((hitObject->m_nCollisionDamageEffect >= 3 ||
                            hitObject->m_nHealth != 0) &&
                           !hitObject->m_bBulletProof) {
                    hitObject->ObjectDamage(50.0f);
                    hitObject->m_nLastWeaponDamaged = (s8)weap->m_eWeaponType;
                }
            }
            debrisType = 0x49;
            break;
        }
        case 6:
            debrisType = 0x4A;
            break;
        case 7:
            impactAudioId = static_cast<CPhysical*>(hitEnt)->m_audioEntityId;
            impactSound = 0x3D;
            break;
        }
        if (impactSound >= 0) {
            DMAudio_PlayOneShot(1.0f, 1.0f, &DMAudio, impactAudioId, impactSound);
        }
        if (debrisType != 0) {
            PlayOneShotScriptObject(debrisType, &colPoint, 0);
        }
    }

    FUN_00167ed0(&start, &impactPos, weap->m_eWeaponType, vehicle);
    if (vehicle == FindPlayerVehicle()) {
        void* pad = GetPad(0);
        CVehicle* playerVehicleX = static_cast<CVehicle*>(FindPlayerVehicle());
        CVehicle* playerVehicleY = static_cast<CVehicle*>(FindPlayerVehicle());
        CVehicle* playerVehicleZ = static_cast<CVehicle*>(FindPlayerVehicle());
        FUN_002839d0(playerVehicleX->m_matrix.pos.x, playerVehicleY->m_matrix.pos.y,
                      playerVehicleZ->m_matrix.pos.z, pad, 0xF0, 0x80);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002cb7c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeapon_DoDoomAiming(CEntity* shooter, CVectorPad* source, CVectorPad* target) {
    f32 bestDist = 10000.0f;
    s32 bestIdx = 0;
    CVectorPad diff = *target - *source;
    CEntity* entities[16];
    s16 count = 0;
    CWorld_FindObjectsInRange(diff.Magnitude(), source, 1, &count, 0xF,
                 reinterpret_cast<void**>(entities), 0, 1, 1);
    for (s32 i = 0; i < count; i++) {
        CEntity* victim = entities[i];
        if (shooter != victim && CPed_IsFacingEntity(0.3926991f, shooter, victim) != 0) {
            u32 status = victim->m_nEntityStatus;
            if (status != STATUS_TRAIN_MOVING && status != STATUS_TRAIN_NOT_MOVING &&
                status != STATUS_HELI && status != STATUS_PLANE && status != STATUS_WRECKED) {
                const CVectorPad& shooterPos = shooter->GetPosition();
                const CVectorPad& victimPos = victim->GetPosition();
                f32 dx = shooterPos.x - victimPos.x;
                f32 dy = shooterPos.y - victimPos.y;
                f32 dz = shooterPos.z - victimPos.z;
                if (dz < 0.0f) dz = -dz;
                f32 dxy = CVectorSqrt(dx * dx + dy * dy);
                if (dz * 1.5f < dxy) {
                    f32 d = CVectorSqrt(dz * dz + dxy * dxy);
                    if (d < bestDist) {
                        bestDist = d;
                        bestIdx = i;
                    }
                }
            }
        }
    }
    if (bestDist < 9000.0f) {
        CColPoint colPoint;
        CEntity* hitEntity = NULL;
        CEntity* victim = entities[bestIdx];
        if (CWorld_ProcessLineOfSight(source, &victim->m_matrix.pos, &colPoint, &hitEntity,
                         1, 0, 0, 0, 0, 0, 0, 0, 0) == 0) {
            f32 dx1 = target->x - source->x;
            f32 dy1 = target->y - source->y;
            f32 dx2 = victim->m_matrix.pos.x - source->x;
            f32 dy2 = victim->m_matrix.pos.y - source->y;
            f32 targetZ = victim->m_matrix.pos.z + 0.3f;
            if (victim->IsPed() && static_cast<CPed*>(victim)->bIsDucking) {
                targetZ -= 0.8f;
            }
            target->z = source->z + (targetZ - source->z) *
                        (CVectorSqrt(dx1 * dx1 + dy1 * dy1) /
                         CVectorSqrt(dx2 * dx2 + dy2 * dy2));
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002cd288);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeapon_DoTankDoomAiming(CEntity* shooter, CEntity* driver, CVectorPad* source, CVectorPad* target) {
    f32 bestScore = 10000.0f;
    s32 bestIdx = 0;
    CVectorPad lineStart, lineEnd, point;
    lineStart.x = source->x;
    lineStart.y = source->y;
    lineStart.z = 0.0f;
    lineStart.pad = source->pad;
    lineEnd.x = target->x;
    lineEnd.y = target->y;
    lineEnd.z = 0.0f;
    lineEnd.pad = target->pad;
    CVectorPad diff = *target - *source;
    f32 dist = diff.Magnitude();
    CEntity* entities[16];
    s16 count = 0;
    CWorld_FindObjectsInRange(dist, source, 1, &count, 0xF,
                 reinterpret_cast<void**>(entities), 0, 1, 0);
    f32 slopeZ = (target->z - source->z) / dist;
    for (s32 i = 0; i < count; i++) {
        CEntity* victim = entities[i];
        if (shooter != victim && driver != victim) {
            u32 status = victim->m_nEntityStatus;
            if (status == STATUS_TRAIN_MOVING || status == STATUS_TRAIN_NOT_MOVING ||
                status == STATUS_HELI || status == STATUS_PLANE) {
                continue;
            }
            if (!victim->IsVehicle() || !victim->m_bFlag21) {
                f32 dx = shooter->m_matrix.pos.x - victim->m_matrix.pos.x;
                f32 dy = shooter->m_matrix.pos.y - victim->m_matrix.pos.y;
                f32 dxy = CVectorSqrt(dx * dx + dy * dy);
                f32 dz = shooter->m_matrix.pos.z - (victim->m_matrix.pos.z + dxy * slopeZ);
                if (dz < 0.0f) dz = -dz;
                if (dxy > dz * 3.0f) {
                    point.x = victim->m_matrix.pos.x;
                    point.y = victim->m_matrix.pos.y;
                    point.z = 0.0f;
                    point.pad = victim->m_matrix.pos.pad;
                    f32 lineDist = Collision_DistToLine(&lineStart, &lineEnd, &point);
                    CColModel* colModel = CModelInfo::ms_modelInfoPtrs[victim->m_nModelIndex]->GetColModel();
                    f32 radius = colModel->m_boundSphere.m_fRadius;
                    f32 ez = target->z - victim->m_matrix.pos.z;
                    if (ez < 0.0f) ez = -ez;
                    if (lineDist < radius * 3.0f && ez < 5.0f) {
                        CVectorPad dirToTarget = *target - *source;
                        dirToTarget.Normalise();
                        CVectorPad dirToVictim = victim->m_matrix.pos - *source;
                        dirToVictim.Normalise();
                        f32 dot = DotProduct(dirToTarget, dirToVictim);
                        if (dot > 0.0f) {
                            f32 score = (1.0f - dot) * dxy;
                            if (score < bestScore) {
                                bestScore = score;
                                bestIdx = i;
                            }
                        }
                    }
                }
            }
        }
    }
    if (bestScore < 9000.0f) {
        *target = entities[bestIdx]->m_matrix.pos;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002cd5f8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeapon_DoDriveByAutoAiming(CEntity* driver, CVehicle* vehicle,
                                 CVectorPad* source, CVectorPad* target) {
    f32 bestScore = 10000.0f;
    s32 bestIdx = 0;
    CVectorPad diff = *target - *source;
    CPed* peds[16];
    s16 count = 0;
    CWorld_FindObjectsInRange(diff.Magnitude(), source, 1, &count, 0xF,
                 reinterpret_cast<void**>(peds), 0, 0, 1);
    for (s32 i = 0; i < count; i++) {
        CPed* victim = peds[i];
        s32 pedState = FUN_001cfce0(victim);
        if (driver != victim && pedState != 0x39 && pedState != 0x3A &&
            (!victim->IsPed() || victim->m_attachedTo != vehicle)) {
            f32 lineDist = Collision_DistToLine(source, target, &victim->m_matrix.pos);
            f32 score;
            s16 modelIndex = vehicle->m_nModelIndex;
            if (modelIndex == 0x113 || modelIndex == -0x3E4) {
                f32 dx = victim->m_matrix.pos.x - vehicle->m_matrix.pos.x;
                f32 dy = victim->m_matrix.pos.y - vehicle->m_matrix.pos.y;
                f32 dz = victim->m_matrix.pos.z - vehicle->m_matrix.pos.z;
                f32 d = CVectorSqrt(dx * dx + dy * dy + dz * dz);
                if (d <= 5.0f) d = 5.0f;
                score = lineDist / d;
            } else {
                f32 dx = victim->m_matrix.pos.x - driver->m_matrix.pos.x;
                f32 dy = victim->m_matrix.pos.y - driver->m_matrix.pos.y;
                f32 dz = victim->m_matrix.pos.z - driver->m_matrix.pos.z;
                score = lineDist + CVectorSqrt(dx * dx + dy * dy + dz * dz) * 0.15f;
            }
            f32 dot = DotProduct(*target - *source, victim->m_matrix.pos - *source);
            if (dot > 0.0f && score < bestScore) {
                bestScore = score;
                bestIdx = i;
            }
        }
    }
    s16 modelIndex = vehicle->m_nModelIndex;
    f32 maxAimDistance = 2.5f;
    if (modelIndex == 0x113) {
        maxAimDistance = Tan(D_00488030 * 0.017453294f);
    } else if (modelIndex == -0x3E4) {
        maxAimDistance = Tan(D_00488034 * 0.017453294f);
    }
    if (bestScore < maxAimDistance) {
        f32 origLen = (*source - *target).Magnitude();
        CPed* victim = peds[bestIdx];
        CVectorPad targetPos;
        if (victim->IsPed()) {
            CPed_TransformToNode(victim, &targetPos, 2);
        } else {
            targetPos.x = victim->m_matrix.pos.x;
            targetPos.y = victim->m_matrix.pos.y;
            targetPos.z = victim->m_matrix.pos.z;
        }
        f32 tx = source->x - victim->m_matrix.pos.x;
        f32 ty = source->y - victim->m_matrix.pos.y;
        f32 tz = source->z - victim->m_matrix.pos.z;
        f32 t = origLen / CVectorSqrt(tx * tx + ty * ty + tz * tz);
        target->x = source->x + t * (targetPos.x - source->x);
        target->y = source->y + t * (targetPos.y - source->y);
        target->z = source->z + t * (targetPos.z - source->z);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002cda88);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (exact match)
void CWeapon_Reload(CWeapon* weap) {
    s32 total = weap->m_nAmmoTotal;
    if (total != 0) {
        s32 clipSize = GetWeaponInfoForType(weap->m_eWeaponType)->m_nAmountofAmmunition;
        if (total < clipSize) {
            weap->m_nAmmoInClip = weap->m_nAmmoTotal;
        } else {
            weap->m_nAmmoInClip = GetWeaponInfoForType(weap->m_eWeaponType)->m_nAmountofAmmunition;
        }
    }
}
#else
void FUN_002cdfb0(CWeapon* weap) {
    s32 total = weap->m_nAmmoTotal;
    if (total != 0) {
        s32 clip = *(s32*)((u8*)GetWeaponInfoForType(weap->m_eWeaponType) + 0x14);
        if (total < clip) {
            weap->m_nAmmoInClip = weap->m_nAmmoTotal;
        } else {
            weap->m_nAmmoInClip = *(s32*)((u8*)GetWeaponInfoForType(weap->m_eWeaponType) + 0x14);
        }
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeapon_Update(CWeapon* weap, s32 audioEntity, CPed* ped) {
    CWeaponInfo* info = GetWeaponInfoForType(weap->m_eWeaponType);
    s32 state = weap->m_eWeaponState;
    if (state == 2) {
        // Reloading
        if (audioEntity < 0 || weap->m_eWeaponType > 0x27) {
            if (weap->m_nTimer < m_snTimeInMilliseconds) {
                CWeapon_Reload(weap);
                weap->m_eWeaponState = 0;
            }
            return;
        }
        CAnimBlendAssociation* reloadAssoc = NULL;
        if (ped != NULL) {
            if (WeaponInfoHasFlag(info, 0x8000) != 0 &&
                (gPlayers[PlayerInFocus].m_bFastReload == 0 || !ped->IsPlayer())) {
                s32 animId = WeaponInfoHasFlag(info, 0x8000) != 0 ? 0xD8 : 0;
                reloadAssoc = static_cast<CAnimBlendAssociation*>(
                    RpAnimBlendClumpGetAssociation(ped->m_pRwObject, animId));
                if (reloadAssoc == NULL) {
                    animId = WeaponInfoHasFlag(info, 0x8000) != 0 ? 0xD9 : 0;
                    reloadAssoc = static_cast<CAnimBlendAssociation*>(
                        RpAnimBlendClumpGetAssociation(ped->m_pRwObject, animId));
                }
            }
        }
        u32 weaponType = (u32)weap->m_eWeaponType;
        if (reloadAssoc != NULL && (reloadAssoc->m_nFlags & ASSOC_RUNNING) != 0) {
            if (reloadAssoc->m_fBlendAmount > 0.2f) {
                f32 soundStart = 0.75f;
                switch (info->m_AnimToPlay) {
                case 0xD:
                    soundStart = D_00488038;
                    break;
                case 0xE:
                case 0x11:
                    soundStart = D_0048803C;
                    break;
                case 0x12:
                    soundStart = D_00488040;
                    break;
                case 0x13:
                    soundStart = D_00488044;
                    break;
                case 0x14:
                    soundStart = D_00488048;
                    break;
                }
                f32 totalLength = reloadAssoc->m_pHierarchy->m_fTotalTime;
                if (soundStart <= reloadAssoc->m_fCurrentTime / totalLength &&
                    (reloadAssoc->m_fCurrentTime - reloadAssoc->m_fTimeStep) / totalLength < soundStart) {
                    DMAudio_PlayOneShot((f32)(u32)weap->m_eWeaponType, 1.0f, &DMAudio, audioEntity, 0x38);
                }
                if (m_snTimeInMilliseconds <= weap->m_nTimer) {
                    return;
                }
                if (reloadAssoc->m_fCurrentTime / reloadAssoc->m_pHierarchy->m_fTotalTime < 0.9f) {
                    weap->m_nTimer = m_snTimeInMilliseconds;
                }
                if (weap->m_nTimer < m_snTimeInMilliseconds) {
                    CWeapon_Reload(weap);
                    weap->m_eWeaponState = 0;
                }
                return;
            }
        }
        u32 timePassed = weap->m_nTimer - (u32)D_0048A560[weaponType];
        if (m_snPreviousTimeInMilliseconds < timePassed && timePassed <= m_snTimeInMilliseconds) {
            DMAudio_PlayOneShot((f32)weaponType, 1.0f, &DMAudio, audioEntity, 0x38);
        }
        if (weap->m_nTimer < m_snTimeInMilliseconds) {
            CWeapon_Reload(weap);
            weap->m_eWeaponState = 0;
        }
    } else if (state > 2) {
        if (state == 4) {
            weap->m_eWeaponState = 0;
        }
    } else if (state == 1) {
        // Firing
        u32 weaponType = (u32)weap->m_eWeaponType;
        if ((weaponType == 0x17 || weaponType == 0x16 || weaponType == 0x15) &&
            audioEntity >= 0) {
            u32 timePassed = weap->m_nTimer - (u32)D_0048A560[weaponType];
            if (m_snPreviousTimeInMilliseconds < timePassed && timePassed <= m_snTimeInMilliseconds) {
                DMAudio_PlayOneShot((f32)weaponType, 1.0f, &DMAudio, audioEntity, 0x38);
            }
        }
        if (m_snTimeInMilliseconds <= weap->m_nTimer) {
            return;
        }
        if (info->m_eWeaponFire == 0) {
            weap->m_eWeaponState = 0;
            return;
        }
        if (weap->m_nAmmoTotal == 0) {
            weap->m_eWeaponState = 3;
            CPickups_RemoveSameSlotWeaponPickups(weap->m_eWeaponType);
            return;
        }
        weap->m_eWeaponState = 0;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002ce018);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FireOneInstantHitRound(CVectorPad* source, CVectorPad* target, s32 damage) {
    CVectorPad particleDir;
    CVectorPad lightDir;
    CVectorPad hitPos;
    CColPoint colPoint;
    CEntity* hitEnt = NULL;
    f32 waterLevel;

    particleDir.x = 0.0f; particleDir.y = 0.0f; particleDir.z = 0.0f;
    CParticle_AddParticle(0, 0xF, source, &particleDir, 0, 0, 0, 0, 0);

    lightDir = *source;
    particleDir.x = 0.0f; particleDir.y = 0.0f; particleDir.z = 0.0f;
    CPointLights_AddLight(5.0f, 1.0f, 0.8f, 0, 0, &lightDir, &particleDir, 0, 0);

    CWorld_ProcessLineOfSight(source, target, &colPoint, &hitEnt, 1, 1, 1, 1, 0, 0, 0, 0, 0);

    particleDir.x = target->x - source->x;
    particleDir.y = target->y - source->y;
    particleDir.z = target->z - source->z;
    lightDir.x = particleDir.x * 0.15f;
    lightDir.y = particleDir.y * 0.15f;
    lightDir.z = particleDir.z * 0.15f;
    CParticle_AddParticle(0, 0x36, source, &lightDir, 0, 0, 0, 0, 0);

    if (hitEnt == NULL) {
        if (CWaterLevel_GetWaterLevel(target->x, target->y, target->z + 10.0f, &waterLevel, 0) != 0) {
            hitPos.x = target->x;
            hitPos.y = target->y;
            hitPos.z = waterLevel;
            hitPos.pad = target->pad;
            particleDir.x = 0.0f; particleDir.y = 0.0f; particleDir.z = 0.01f;
            CParticle_AddParticle(0, 0x2D, &hitPos, &particleDir, 0, 0, 0, 0, 0);
            PlayOneShotScriptObject(0x4B, &hitPos, 0);
        }
        return;
    }

    if (hitEnt->IsPed()) {
        CPed* victimPed = static_cast<CPed*>(hitEnt);
        if (!victimPed->DyingOrDead()) {
            hitPos = victimPed->m_matrix.pos;
            f32 dxy[2];
            dxy[0] = source->x - hitPos.x;
            dxy[1] = source->y - hitPos.y;
            u32 localDir = CPed_GetLocalDirectionOffset(victimPed, dxy);
            if (CheckPedTaskState(victimPed) != 0) {
                FUN_001d19e8(victimPed);
                if (gAnimManager == NULL) CAnimManager_Alloc(0);
                if (ClumpHasAnimAssociation(gAnimManager, victimPed->m_pRwObject, localDir + 0x20) == NULL) {
                    if (gAnimManager == NULL) CAnimManager_Alloc(0);
                    CAnimBlendAssociation* assoc =
                        CAnimManager_AddAnimation(gAnimManager, victimPed->m_pRwObject, 0, localDir + 0x20);
                    assoc->m_fBlendAmount = 0.0f;
                    assoc->m_fBlendDelta = 8.0f;
                }
            }
            CPed_InflictDamageFromDriveBy((f32)damage, victimPed, NULL, 0x19,
                                          colPoint.m_nPieceTypeB, localDir & 0xFF, 0);
            hitPos.z += 0.8f;
            if (victimPed->GetIsOnScreen() && CGame_nastyGame != 0) {
                for (u32 i = 0; i < 4; i++) {
                    particleDir.x = -0.1f + 0.2f * RandFloat01();
                    particleDir.y = -0.1f + 0.2f * RandFloat01();
                    particleDir.z = -0.1f + 0.2f * RandFloat01();
                    CParticle_AddParticle(0, 6, &hitPos, &particleDir, 0, 0, 0, 0, 0);
                }
            }
        }
    } else if (hitEnt->IsVehicle()) {
        particleDir.x = 0.0f; particleDir.y = 0.0f; particleDir.z = 0.0f;
        CEntity_DamageFromDriveBy((f32)damage, hitEnt, NULL, 0x19, &particleDir);
    }

    switch (hitEnt->GetEntityTypeMask() >> 1) {
    case 1:
    case 5:
        PlayOneShotScriptObject(0x48, &colPoint, 0);
        particleDir.x = 0.0f; particleDir.y = 0.0f; particleDir.z = 0.01f;
        CParticle_AddParticle(0, 0x14, &colPoint, &particleDir, 0, 0, 0, 0, 0);
        break;
    case 2:
        DMAudio_PlayOneShot(1.0f, 1.0f, &DMAudio,
                    static_cast<CPhysical*>(hitEnt)->m_audioEntityId, 0x3E);
        break;
    case 3:
        DMAudio_PlayOneShot(1.0f, 1.0f, &DMAudio,
                    static_cast<CPhysical*>(hitEnt)->m_audioEntityId, 0x3D);
        CPed_Say(static_cast<CPed*>(hitEnt), 0x6A);
        break;
    case 4:
        PlayOneShotScriptObject(0x49, &colPoint, 0);
        break;
    case 6:
        PlayOneShotScriptObject(0x4A, &colPoint, 0);
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002ce4a0);
#endif

extern "C" s32 FUN_002cea70(CWeapon* weap) {
    return *(s32*)((u8*)GetWeaponInfoForType(weap->m_eWeaponType) + 4) == 0;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
bool CWeapon_IsType2Handed(CWeapon* weap) {
    switch (weap->m_eWeaponType) {
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x25:
        return true;
    default:
        return false;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002cea98);
#endif

s32 FUN_002ceb08(CWeapon* weap) {
    s32 t = weap->m_eWeaponType;
    if (t < 0x24) {
        if (t >= 0x13) {
            return 1;
        }
    }
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (exact match)
CPed* CVehicle_FindPlayerOccupant(CVehicle* vehicle) {
    if (vehicle->m_pDriver != NULL && IsPedPlayer(vehicle->m_pDriver) != 0) {
        return vehicle->m_pDriver;
    }
    for (s32 i = 0; i < vehicle->m_nMaxPassengers; i++) {
        CPed* passenger = static_cast<CPed*>(FUN_003f3968(vehicle, i));
        if (passenger != NULL && IsPedPlayer(passenger) != 0) {
            return passenger;
        }
    }
    return NULL;
}
#else
void* FUN_002ceb30(void* veh) {
    u8* v = (u8*)veh;
    if (*(void**)(v + 0x384) != NULL && IsPedPlayer(*(void**)(v + 0x384)) != 0) {
        return *(void**)(v + 0x384);
    }
    for (s32 i = 0; i < *(u8*)(v + 0x235); i++) {
        if (FUN_003f3968(veh, i) != NULL && IsPedPlayer(FUN_003f3968(veh, i)) != 0) {
            return FUN_003f3968(veh, i);
        }
    }
    return NULL;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeapon_DoDriverDriveBy(CAutomobile* vehicle) {
    CPed* driver = static_cast<CPed*>(vehicle->m_pDriver);
    CPed* playerPed = CVehicle_FindPlayerOccupant(vehicle);
    if (playerPed != NULL) {
        CPlayerInfo* playerInfo = CPlayerPed_GetPlayerInfoForThisPlayerPed(playerPed);
        if (playerInfo != NULL && playerInfo->m_bDriveByAllowed == 0) {
            return;
        }
    }
    CVehicle* driverVehicle = driver->m_pMyVehicle;
    CWeapon* weap = driver->GetWeapon();
    if (driverVehicle->m_nModelIndex == 0xC2 || driverVehicle->m_vehType == 9 ||
        driverVehicle->GetVehicleAppearance() == 3) {
        return;
    }
    CWeaponInfo* info = GetWeaponInfoForType(weap->m_eWeaponType);
    if (info->m_nWeaponSlot != 5) {
        return;
    }
    CWeapon_Update(weap, driver->m_audioEntityId, NULL);

    CCam* cam = &TheCamera.Cams[TheCamera.ActiveCam];
    s32 lookLeft = 1;
    s32 lookRight;
    if (cam->Mode == 1 || TheCamera.m_bObbeCinematicCarCamOn != 0) {
        lookLeft = CPad::GetPad(0)->GetLookLeft() != 0;
        lookRight = CPad::GetPad(0)->GetLookRight() != 0;
    } else {
        lookRight = cam->LookingRight != 0;
        if (cam->LookingLeft == 0) lookLeft = 0;
    }

    s32 leftAnim = 0x69;
    s32 rightAnim = 0x6A;
    if (driverVehicle->m_bLowVehicle) {
        leftAnim = 0x6B;
        rightAnim = 0x6C;
    }

    CAnimBlendAssociation* assoc = NULL;
    if (lookLeft == 0) {
        if (!lookRight) {
            CWeapon_Reload(weap);
            CAnimBlendAssociation* a1 = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, leftAnim);
            if (a1 != NULL) a1->m_fBlendDelta = -1000.0f;
            CAnimBlendAssociation* a2 = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, rightAnim);
            if (a2 != NULL) a2->m_fBlendDelta = -1000.0f;
            goto update_look;
        }
        if (driverVehicle->GetPassenger(0) == NULL || cam->Mode != 0x10) {
            CAnimBlendAssociation* a1 = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, leftAnim);
            if (a1 != NULL) a1->m_fBlendDelta = -1000.0f;
            assoc = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, rightAnim);
            if (assoc == NULL || assoc->m_fBlendDelta < 0.0f) {
                if (gAnimManager == NULL) CAnimManager_Alloc(0);
                assoc = CAnimManager_AddAnimation(gAnimManager, driver->m_pRwObject, 0, rightAnim);
                if (assoc != NULL) assoc->m_fSpeed = 0.8f;
            }
        }
    } else {
        CAnimBlendAssociation* a2 = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, rightAnim);
        if (a2 != NULL) a2->m_fBlendDelta = -1000.0f;
        assoc = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, leftAnim);
        if (assoc == NULL || assoc->m_fBlendDelta < 0.0f) {
            if (gAnimManager == NULL) CAnimManager_Alloc(0);
            assoc = CAnimManager_AddAnimation(gAnimManager, driver->m_pRwObject, 0, leftAnim);
            if (assoc != NULL) assoc->m_fSpeed = 0.8f;
        }
    }

    if (assoc == NULL || (assoc->m_nFlags & ASSOC_RUNNING) == 0) {
        if (CPad::GetPad(0)->GetCarGunFired() != 0 && weap->m_nTimer < m_snTimeInMilliseconds) {
            CWeapon_FireFromCar(weap, vehicle, lookLeft, 1);
            weap->m_nTimer = m_snTimeInMilliseconds + GetWeaponInfoForType(weap->m_eWeaponType)->m_nFiringRate;
        }
    }

update_look:
    if (lookLeft == 0 && vehicle->m_fUnk7D4 > 0.0f) {
        f32 timer = vehicle->m_fUnk7D4 - ms_fTimeStep * 0.1f;
        vehicle->m_fUnk7D4 = (timer >= 0.0f) ? timer : 0.0f;
        vehicle->ProcessOpenDoor(10, 0xAD, timer);
    }
    if (!lookRight && vehicle->m_fUnk7D8 > 0.0f) {
        f32 timer = vehicle->m_fUnk7D8 - ms_fTimeStep * 0.1f;
        vehicle->m_fUnk7D8 = (timer >= 0.0f) ? timer : 0.0f;
        vehicle->ProcessOpenDoor(8, 0xAD, timer);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002cebe0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeapon_DoPassengerDriveBy(CVehicle* vehicle, CPed* ped, void* animGroup) {
    s32 canFire = 1;
    CPed* playerPed = CVehicle_FindPlayerOccupant(vehicle);
    if (playerPed != NULL) {
        CPlayerInfo* playerInfo = CPlayerPed_GetPlayerInfoForThisPlayerPed(playerPed);
        if (playerInfo != NULL && playerInfo->m_bDriveByAllowed == 0) {
            canFire = 0;
        }
    }
    CWeapon* weap = ped->GetWeapon();
    if (canFire) {
        if (GetWeaponInfoForType(weap->m_eWeaponType)->m_nWeaponSlot != 5) {
            return;
        }
        CWeapon_Update(weap, ped->m_audioEntityId, NULL);

        CCam* cam = &TheCamera.Cams[TheCamera.ActiveCam];
        s32 lookLeft = 1;
        s32 lookRight;
        if (cam->Mode == 1 || TheCamera.m_bObbeCinematicCarCamOn != 0) {
            lookLeft = CPad::GetPad(0)->GetLookLeft() != 0;
            lookRight = CPad::GetPad(0)->GetLookRight() != 0;
        } else {
            lookRight = cam->LookingRight != 0;
            if (cam->LookingLeft == 0) lookLeft = 0;
        }

        CAnimBlendAssociation* assoc;
        if (lookLeft == 0) {
            if (lookRight == 0) {
                if (CPad::GetPad(0)->GetCarGunFired() == 0) {
                    CWeapon_Reload(weap);
                    goto clear_anims;
                }
                CAnimBlendAssociation* a1 = RpAnimBlendClumpGetAssociation(ped->m_pRwObject, 0xC9);
                if (a1 != NULL) a1->m_fBlendDelta = -1000.0f;
                CAnimBlendAssociation* a2 = RpAnimBlendClumpGetAssociation(ped->m_pRwObject, 0xCA);
                if (a2 != NULL) a2->m_fBlendDelta = -1000.0f;
                assoc = RpAnimBlendClumpGetAssociation(ped->m_pRwObject, 0xCB);
                if (assoc == NULL || assoc->m_fBlendDelta < 0.0f) {
                    if (gAnimManager == NULL) CAnimManager_Alloc(0);
                    assoc = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, (s32)animGroup, 0xCB);
                }
            } else {
                CAnimBlendAssociation* a1 = RpAnimBlendClumpGetAssociation(ped->m_pRwObject, 0xC9);
                if (a1 != NULL) a1->m_fBlendDelta = -1000.0f;
                CAnimBlendAssociation* a2 = RpAnimBlendClumpGetAssociation(ped->m_pRwObject, 0xCB);
                if (a2 != NULL) a2->m_fBlendDelta = -1000.0f;
                assoc = RpAnimBlendClumpGetAssociation(ped->m_pRwObject, 0xCA);
                if (assoc == NULL || assoc->m_fBlendDelta < 0.0f) {
                    if (gAnimManager == NULL) CAnimManager_Alloc(0);
                    assoc = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, (s32)animGroup, 0xCA);
                }
            }
        } else {
            CAnimBlendAssociation* a1 = RpAnimBlendClumpGetAssociation(ped->m_pRwObject, 0xCA);
            if (a1 != NULL) a1->m_fBlendDelta = -1000.0f;
            CAnimBlendAssociation* a2 = RpAnimBlendClumpGetAssociation(ped->m_pRwObject, 0xCB);
            if (a2 != NULL) a2->m_fBlendDelta = -1000.0f;
            assoc = RpAnimBlendClumpGetAssociation(ped->m_pRwObject, 0xC9);
            if (assoc == NULL || assoc->m_fBlendDelta < 0.0f) {
                if (gAnimManager == NULL) CAnimManager_Alloc(0);
                assoc = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, (s32)animGroup, 0xC9);
            }
        }
        if (assoc == NULL || (assoc->m_nFlags & ASSOC_RUNNING) == 0) {
            if (CPad::GetPad(0)->GetCarGunFired() != 0 && weap->m_nTimer < m_snTimeInMilliseconds) {
                CWeapon_FireFromCar(weap, vehicle, lookLeft, lookRight);
                weap->m_nTimer = m_snTimeInMilliseconds + 0x46;
            }
        }
        return;
    }
clear_anims:
    CAnimBlendAssociation* a1 = RpAnimBlendClumpGetAssociation(ped->m_pRwObject, 0xC9);
    if (a1 != NULL) a1->m_fBlendDelta = -1000.0f;
    CAnimBlendAssociation* a2 = RpAnimBlendClumpGetAssociation(ped->m_pRwObject, 0xCA);
    if (a2 != NULL) a2->m_fBlendDelta = -1000.0f;
    CAnimBlendAssociation* a3 = RpAnimBlendClumpGetAssociation(ped->m_pRwObject, 0xCB);
    if (a3 != NULL) a3->m_fBlendDelta = -1000.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002cf078);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CBoat_DoDriveByShootings(CBoat* boat) {
    CPed* driver = static_cast<CPed*>(boat->m_pDriver);
    if (boat->m_vehType == 2) {
        CWeapon_DoPassengerDriveBy(boat, driver,
                                   reinterpret_cast<void*>(static_cast<s32>(boat->m_nUnk460)));
        return;
    }
    if (driver->IsPlayer() != 0) {
        CPlayerInfo* playerInfo = CPlayerPed_GetPlayerInfoForThisPlayerPed(driver);
        if (playerInfo->m_bDriveByAllowed == 0) return;
    }
    CWeapon* weap = driver->GetWeapon();
    if (GetWeaponInfoForType(weap->m_eWeaponType)->m_nWeaponSlot != 5) return;
    CWeapon_Update(weap, driver->m_audioEntityId, NULL);
    CCam& cam = TheCamera.Cams[TheCamera.ActiveCam];
    s32 lookLeft = 1;
    s32 lookRight;
    if (cam.Mode == CCam::MODE_TOPDOWN || TheCamera.m_bObbeCinematicCarCamOn != 0) {
        lookLeft = CPad::GetPad(0)->GetLookLeft() != 0;
        lookRight = CPad::GetPad(0)->GetLookRight() != 0;
    } else {
        lookRight = cam.LookingRight != 0;
        if (cam.LookingLeft == 0) lookLeft = 0;
    }
    CAnimBlendAssociation* assoc = NULL;
    if (lookLeft == 0) {
        if (!lookRight) {
            CWeapon_Reload(weap);
            CAnimBlendAssociation* a1 = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, 0x69);
            if (a1 != NULL) a1->m_fBlendDelta = -1000.0f;
            CAnimBlendAssociation* a2 = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, 0x6A);
            if (a2 != NULL) a2->m_fBlendDelta = -1000.0f;
            return;
        }
        if (static_cast<CVehicle*>(driver->m_pMyVehicle)->GetPassenger(0) == NULL ||
            cam.Mode != CCam::MODE_1STPERSON) {
            CAnimBlendAssociation* a1 = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, 0x69);
            if (a1 != NULL) a1->m_fBlendDelta = -1000.0f;
            assoc = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, 0x6A);
            if (assoc == NULL || assoc->m_fBlendDelta < 0.0f) {
                if (gAnimManager == NULL) CAnimManager_Alloc(0);
                assoc = CAnimManager_AddAnimation(gAnimManager, driver->m_pRwObject, 0, 0x6A);
            }
        }
    } else {
        CAnimBlendAssociation* a2 = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, 0x6A);
        if (a2 != NULL) a2->m_fBlendDelta = -1000.0f;
        assoc = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, 0x69);
        if (assoc == NULL || assoc->m_fBlendDelta < 0.0f) {
            if (gAnimManager == NULL) CAnimManager_Alloc(0);
            assoc = CAnimManager_AddAnimation(gAnimManager, driver->m_pRwObject, 0, 0x69);
        }
    }
    if (assoc == NULL || (assoc->m_nFlags & ASSOC_RUNNING) == 0) {
        if (CPad::GetPad(0)->GetCarGunFired() != 0 && weap->m_nTimer < m_snTimeInMilliseconds) {
            CWeapon_FireFromCar(weap, boat, lookLeft, 1);
            weap->m_nTimer = m_snTimeInMilliseconds + 70;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002cf4a8);
#endif

#ifdef NON_MATCHING
void CVehicle_DoPassengerDriveBy678(CVehicle* vehicle) {
    if (vehicle->m_pDriver != NULL) {
        void* animGroup = *reinterpret_cast<void**>(reinterpret_cast<u8*>(vehicle) + 0x678);
        CWeapon_DoPassengerDriveBy(vehicle, vehicle->m_pDriver, animGroup);
    }
}
#else
void FUN_002cf818(void* veh) {
    u8* v = (u8*)veh;
    if (*(void**)(v + 0x384) != NULL) {
        CWeapon_DoPassengerDriveBy(static_cast<CVehicle*>(veh),
                                   static_cast<CPed*>(*(void**)(v + 0x384)),
                                   *(void**)(v + 0x678));
    }
}
#endif

#ifdef NON_MATCHING
void CVehicle_DoPassengerDriveBy824(CVehicle* vehicle) {
    if (vehicle->m_pDriver != NULL) {
        void* animGroup = *reinterpret_cast<void**>(reinterpret_cast<u8*>(vehicle) + 0x824);
        CWeapon_DoPassengerDriveBy(vehicle, vehicle->m_pDriver, animGroup);
    }
}
#else
void FUN_002cf840(void* veh) {
    u8* v = (u8*)veh;
    if (*(void**)(v + 0x384) != NULL) {
        CWeapon_DoPassengerDriveBy(static_cast<CVehicle*>(veh),
                                   static_cast<CPed*>(*(void**)(v + 0x384)),
                                   *(void**)(v + 0x824));
    }
}
#endif

#ifdef NON_MATCHING
void CBoat_ProcessGun(CBoat* boat) {
    if (TheCamera.Cams[TheCamera.ActiveCam].Mode == 3) {
        CPad* pad = CPad::GetPad(0);
        if (pad->GetCarGunFired() != 0 && (boat->m_nFlags268 & 8) == 0) {
            CBoat_FireGun(boat);
        } else if (m_snTimeInMilliseconds > boat->m_nGunFiringTime + 1400U) {
            boat->m_nAmmoInClip = 20;
        }
    }
}
#else
void FUN_002cf868(void* veh) {
    if (*(s32*)(D_006F44D0 + (u32)D_006F44D0[0x50] * 0x270 + 0xE4) == 3) {
        void* pad = GetPad(0);
        u8* v = (u8*)veh;
        if (FUN_00285f20(pad) != 0 && (*(u64*)(v + 0x268) & 8) == 0) {
            FUN_002cf908(veh);
        } else {
            if (m_snTimeInMilliseconds > *(u32*)(v + 0x28C) + 1400U) {
                *(u8*)(v + 0x271) = 0x14;
            }
        }
    }
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CBoat_FireGun(CBoat* boat) {
    s32 delay = 150;
    if (boat->m_vehType == 1 && boat->m_bIsLawEnforcer != 0) {
        delay = 400;
    }
    if ((u32)(boat->m_nGunFiringTime + delay) < m_snTimeInMilliseconds) {
        const CMatrix& mat = boat->m_matrix;
        f32 ux = mat.up.x;
        f32 uy = mat.up.y;
        f32 len = CVectorSqrt(ux * ux + uy * uy);
        if (len <= 0.1f) len = 0.1f;
        boat->m_nGunFiringTime = m_snTimeInMilliseconds;
        f32 dx = (ux / len) * 60.0f;
        f32 dy = (uy / len) * 60.0f;
        CVectorPad start, end;
        start.x = mat.right.x * 0.95f + mat.up.x * 9.3f + mat.at.x * 0.85f + mat.pos.x;
        start.y = mat.right.y * 0.95f + mat.up.y * 9.3f + mat.at.y * 0.85f + mat.pos.y;
        start.z = mat.right.z * 0.95f + mat.up.z * 9.3f + mat.at.z * 0.85f + mat.pos.z;
        end.x = start.x + dx;
        end.y = start.y + dy;
        end.z = start.z;
        u32 r1 = CGeneral::GetRandomNumber();
        f32 rx = (f32)(s32)((r1 & 0xFF) - 0x80) * 0.015f;
        u32 r2 = CGeneral::GetRandomNumber();
        f32 ry = (f32)(s32)((r2 & 0xFF) - 0x80) * 0.015f;
        u32 r3 = CGeneral::GetRandomNumber();
        f32 rz = (f32)(s32)((r3 & 0xFF) - 0x80) * 0.02f;
        end.x += rx;
        end.y += ry;
        end.z += rz;
        CWeapon_DoTankDoomAiming(boat, static_cast<CEntity*>(boat->m_pDriver), &start, &end);
        FireOneInstantHitRound(&start, &end, 0xF);

        start.x = mat.right.x * -0.95f + mat.up.x * 9.3f + mat.at.x * 0.85f + mat.pos.x;
        start.y = mat.right.y * -0.95f + mat.up.y * 9.3f + mat.at.y * 0.85f + mat.pos.y;
        start.z = mat.right.z * -0.95f + mat.up.z * 9.3f + mat.at.z * 0.85f + mat.pos.z;
        end.x = start.x + dx;
        end.y = start.y + dy;
        end.z = start.z;
        r1 = CGeneral::GetRandomNumber();
        rx = (f32)(s32)((r1 & 0xFF) - 0x80) * 0.015f;
        r2 = CGeneral::GetRandomNumber();
        ry = (f32)(s32)((r2 & 0xFF) - 0x80) * 0.015f;
        r3 = CGeneral::GetRandomNumber();
        rz = (f32)(s32)((r3 & 0xFF) - 0x80) * 0.02f;
        end.x += rx;
        end.y += ry;
        end.z += rz;
        CWeapon_DoTankDoomAiming(boat, static_cast<CEntity*>(boat->m_pDriver), &start, &end);
        FireOneInstantHitRound(&start, &end, 0xF);

        DMAudio_PlayOneShot(0.0f, 1.0f, &DMAudio, boat->m_audioEntityId, 0x37);
        s32 count = (s8)boat->m_nAmmoInClip - 1;
        boat->m_nAmmoInClip = (u8)count;
        if (count == 0) {
            boat->m_nAmmoInClip = 0x14;
            boat->m_nGunFiringTime = m_snTimeInMilliseconds + 1400;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002cf908);
#endif

#ifdef NON_MATCHING
void CWeapon_FireVehicleProjectile(CVehicle* vehicle) {
    if (vehicle->m_pDriver != NULL) {
        CWeapon weapon;
        FUN_002c0ce8(&weapon, 15, 100);
        CVectorPad pos = (vehicle->m_matrix.pos - vehicle->m_matrix.up) + vehicle->m_matrix.at;
        CWeapon_FireProjectile(D_0048804C, &weapon, vehicle, &pos);
    }
}
#else
void FUN_002cfdf8(void* veh) {
    u8* v = (u8*)veh;
    if (*(void**)(v + 0x384) != NULL) {
        CWeapon w;
        FUN_002c0ce8(&w, 0xF, 100);
        CVector* a = (CVector*)(v + 0x30);
        CVector* b = (CVector*)(v + 0x10);
        CVector* c = (CVector*)(v + 0x20);
        CVector pos;
        CVector diff;
        diff.x = a->x - b->x;
        diff.y = a->y - b->y;
        diff.z = a->z - b->z;
        pos.x = diff.x + c->x;
        pos.y = diff.y + c->y;
        pos.z = diff.z + c->z;
        CWeapon_FireProjectile(D_0048804C, &w, static_cast<CEntity*>(veh), reinterpret_cast<CVectorPad*>(&pos));
    }
}
#endif

static inline f32 min_f(f32 a, f32 b) {
    f32 res;
    __asm__("min.s\t%0,%1,%2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}

static inline f32 max_f(f32 a, f32 b) {
    f32 res;
    __asm__("max.s\t%0,%1,%2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (min.s/max.s & scheduling diff only)
void CWeapon_MakePedsJumpAtShot(CEntity* shooter, CVectorPad* source, CVectorPad* target) {
    CPool* pedPool = CPools::GetPedPool();
    f32 minX = min_f(target->x, source->x) - 2.0f;
    f32 maxX = max_f(target->x, source->x) + 2.0f;
    f32 minY = min_f(target->y, source->y) - 2.0f;
    f32 maxY = max_f(target->y, source->y) + 2.0f;
    f32 minZ = min_f(target->z, source->z) - 2.0f;
    f32 maxZ = max_f(target->z, source->z) + 2.0f;
    for (s32 i = pedPool->GetSize() - 1; i >= 0; i--) {
        CPed* ped = pedPool->GetSlot<CPed>(i);
        if (ped != NULL && !ped->bKindaStayInSamePlace) {
            const CVectorPad& pos = ped->m_matrix.pos;
            if (minX < pos.x && pos.x < maxX &&
                minY < pos.y && pos.y < maxY &&
                minZ < pos.z && pos.z < maxZ) {
                if (ped != FindPlayerPed()) {
                    u32 random = CGeneral::GetRandomNumber();
                    if ((((u32)ped->m_nRandomSeed ^ random) & 0x1F) == 0) {
                        SetEvasiveDive(ped, shooter, 1);
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002cfea8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeapon_BlowUpExplosiveThings(CEntity* thing) {
    if (thing == NULL) return;
    s32 modelIndex = thing->m_nModelIndex;
    bool isExplosiveThing = (modelIndex == ((CWeaponSpecialModels*)gpModelIndices)->m_nExplosiveThingModel1 ||
                             modelIndex == ((CWeaponSpecialModels*)gpModelIndices)->m_nExplosiveThingModel2 ||
                             modelIndex == ((CWeaponSpecialModels*)gpModelIndices)->m_nExplosiveThingModel3);
    CWeaponEntityFlags1E0* flags = reinterpret_cast<CWeaponEntityFlags1E0*>(thing);
    if (isExplosiveThing && !flags->m_bCollisionDamaged) {
        if (!thing->IsObject()) return;
        CObject* object = static_cast<CObject*>(thing);
        object->m_bCollisionDamaged = true;
        CVectorPad pos = object->m_matrix.pos;
        pos.z += 0.5f;
        CExplosion::AddExplosion(object, FindPlayerPed(), EXPLOSION_BARREL, &pos, 100, 1, 1, 0);
        CVectorPad vel = object->m_vecFrictionMoveSpeed;
        if (object->m_nModelIndex == ((CWeaponSpecialModels*)gpModelIndices)->m_nExplosiveThingModel1) {
            vel.z += 0.55f;
        } else {
            vel.z += 0.45f;
        }
        vel.x += (f32)(s32)((CGeneral::GetRandomNumber() & 0xFF) - 0x80) * 0.0002f;
        vel.y += (f32)(s32)((CGeneral::GetRandomNumber() & 0xFF) - 0x80) * 0.0002f;
        object->SetFrictionMoveSpeed(vel);
        if (object->GetIsStatic()) {
            object->SetIsStatic(false);
            object->AddToMovingList();
        }
        return;
    }
    typedef s32 (*EntityVirtualFn)(CEntity*);
    void** vtable = reinterpret_cast<void**>(thing->m_vtable);
    s32 virtualResult = ((EntityVirtualFn)vtable[0x14 / 4])(thing);
    if (virtualResult != 0 && flags->m_bFlag26 && !flags->m_bCollisionDamaged) {
        thing->m_nLastWeaponDamaged = 0x2C;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002d00b8);
#endif

s32 FUN_002d0320(CWeapon* weap) {
    s32 wt = weap->m_eWeaponType;
    if (wt < 0xC) {
        if (wt >= 0) {
            return 1;
        }
    }
    return weap->m_nAmmoTotal != 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/weapon", func_002D0348);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeapon_CheckForShootingVehicleOccupant(CEntity** ent, CColPoint* colPoint,
                                             CVectorPad* p1, CVectorPad* p2) {
    CVehicle* vehicle = static_cast<CVehicle*>(*ent);
    if (vehicle == NULL || !vehicle->IsVehicle()) return;
    CColPoint savedPoint;
    CColPoint_Assign(&savedPoint, colPoint);
    s32 hitDriver = 0;
    f32 minDist = 1.0f;
    CColLine line;
    FUN_003931d0(&line, p1, p2);
    CColLine lineCopy = line;
    CColSphere sphere;
    if (vehicle->m_pDriver != NULL && static_cast<CPed*>(vehicle->m_pDriver)->bCanBeShotInVehicle) {
        CVectorPad headPos(0.0f, 0.0f, 0.0f);
        CPed* driver = static_cast<CPed*>(vehicle->m_pDriver);
        void* anim = GetAnimHierarchyFromSkinClump(driver->m_pRwObject);
        s32 idx = RpHAnimIDGetIndex(anim, static_cast<CPed*>(vehicle->m_pDriver)->m_pFrames[2]->m_nBoneId);
        u8* mats = RpHAnimHierarchyGetMatrixArray(anim);
        TransformPoints4f(&headPos, &headPos, 1, mats + idx * 0x40);
        CVectorPad tmp = headPos;
        tmp.z += 0.1f;
        sphere.Set(0.2f, tmp, 0, 6);
        if (FUN_0012a038(&lineCopy, &sphere, colPoint, &minDist) != 0) {
            hitDriver = 1;
            *ent = static_cast<CPed*>(vehicle->m_pDriver);
        }
    }
    for (u16 i = 0; i < vehicle->m_nMaxPassengers; i++) {
        if (vehicle->GetPassenger(i) != NULL && vehicle->GetPassenger(i)->bCanBeShotInVehicle) {
            CVectorPad headPos(0.0f, 0.0f, 0.0f);
            CPed* passenger = vehicle->GetPassenger(i);
            void* anim = GetAnimHierarchyFromSkinClump(passenger->m_pRwObject);
            s32 idx = RpHAnimIDGetIndex(anim, vehicle->GetPassenger(i)->m_pFrames[2]->m_nBoneId);
            u8* mats = RpHAnimHierarchyGetMatrixArray(anim);
            TransformPoints4f(&headPos, &headPos, 1, mats + idx * 0x40);
            CVectorPad tmp = headPos;
            tmp.z += 0.1f;
            sphere.Set(0.2f, tmp, 0, 6);
            if (FUN_0012a038(&lineCopy, &sphere, colPoint, &minDist) != 0) {
                hitDriver = 1;
                *ent = vehicle->GetPassenger(i);
            }
        }
    }
    s32 hitFront = 0;
    if (vehicle->m_vehType == 0) {
        CVectorPad diff;
        diff.x = p2->x - p1->x;
        diff.y = p2->y - p1->y;
        diff.z = p2->z - p1->z;
        if (DotProduct(diff, vehicle->m_matrix.up) < 0.0f &&
            DotProduct(diff, vehicle->m_matrix.at) <= 0.0f) {
            hitFront = 1;
        }
    }
    if (hitFront) {
        CColModel* colModel = CModelInfo::ms_modelInfoPtrs[vehicle->m_nModelIndex]->GetColModel();
        if (colModel->m_nNumTriangles != 0) {
            CAutomobile* car = static_cast<CAutomobile*>(vehicle);
            if (CCollision_TestLineOfSightSurface(&lineCopy, &vehicle->m_matrix, colModel, 7) != 0 &&
                car->m_damageManager.ProgressPanelDamage(VEHPANEL_WINDSCREEN)) {
                if (car->m_damageManager.GetPanelStatus(VEHPANEL_WINDSCREEN) == PANEL_STATUS_SMASHED2) {
                    car->m_damageManager.ProgressPanelDamage(VEHPANEL_WINDSCREEN);
                }
                car->SetPanelDamage(CAR_WINDSCREEN, VEHPANEL_WINDSCREEN, true);
                DMAudio_PlayOneShot(0.0f, 1.0f, &DMAudio, vehicle->m_audioEntityId, 0xC);
            }
        }
    }
    if (hitDriver == 0) {
        *ent = vehicle;
        CColPoint_Assign(colPoint, &savedPoint);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon", FUN_002d0350);
#endif

#ifdef NON_MATCHING
s32 CWeapon_CanUseSniperZoom(CPed* ped) {
    if (ped == FindPlayerPed()) {
        if (ped->m_Weapons[ped->m_nActiveWeaponSlot].m_eWeaponType == 25) {
            CCamera* cam = reinterpret_cast<CCamera*>(reinterpret_cast<u8*>(&TheCamera));
            u8 activeCam = cam->ActiveCam;
            CCam* curCam = reinterpret_cast<CCam*>(reinterpret_cast<u8*>(&TheCamera) + (u32)activeCam * 0x270);
            if (*reinterpret_cast<s32*>(reinterpret_cast<u8*>(curCam) + 0xF8) != 0 ||
                *reinterpret_cast<s32*>(reinterpret_cast<u8*>(curCam) + 0xFC) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

s32 CWeapon_ProcessLineOfSight(CVectorPad* p1, CVectorPad* p2, CColPoint* colPoint,
                               CEntity** entity, s32 weaponType, CEntity* shooter,
                               s32 b, s32 v, s32 p, s32 o, s32 d, s32 unk, s32 ig, s32 rp) {
    (void)weaponType;
    (void)shooter;
    (void)unk;
    return CWorld_ProcessLineOfSight(p1, p2, colPoint, entity, b, v, p, o, d, 0, ig, 1, rp);
}
#else
s32 FUN_002d07f0(void* ped) {
    if (ped == FUN_0024a430()) {
        u8* p = (u8*)ped;
        if (*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578) == 0x19) {
            u8* info = D_006F44D0 + (u32)D_006F44D0[0x50] * 0x270;
            if (*(s32*)(info + 0xF8) != 0 || *(s32*)(info + 0xFC) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

s32 FUN_002d0870(void* p1, void* p2, void* colPoint, void* entity, s32 unk1, s32 unk2, s32 b, s32 v, s32 p, s32 o, s32 d, s32 unk3, s32 ig, s32 rp) {
    return CWorld_ProcessLineOfSight(p1, p2, colPoint, entity, b, v, p, o, d, 0, ig, 1, rp);
}
#endif
