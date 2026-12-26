#include "common.h"
#include "CPhysical.h"
#include "lua_core.h"
#include "CVector.h"
#include "CMatrix.h"
#include "CEntity.h"
#include "CTimeCycle.h"
#include "CModelInfo.h"
#include "CBoat.h"
#include "CPed.h"
#include "CPad.h"
#include "CWorld.h"
#include "CCollision.h"
#include "CCamera.h"
#include "CObject.h"
#include "CCoronas.h"

typedef char* va_list;
#define va_start(ap, last) ((ap) = (va_list)__builtin_next_arg(last) - ((7 - __builtin_args_info(0)) * 8))
#define va_end(ap) ((void)0)

static inline f32 sqrtf_ps2(f32 x) {
    f32 res;
    __asm__("sqrt.s %0, %1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 fabsf_ps2(f32 x) {
    return x < 0.0f ? -x : x;
}

static inline f32 maxf_ps2(f32 a, f32 b) {
    f32 res;
    __asm__("max.s %0, %1, %2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}

struct CWorld2Light {
    u8 m_nType;          // 0x00
    u8 m_nSubType;       // 0x01
    u8 m_nFlags;         // 0x02
    u8 m_nPrivateFlags;  // 0x03
    RwFrame* m_pFrame;   // 0x04
    u8 m_pad08[0x10];    // 0x08..0x17
    RwRGBAReal m_color;  // 0x18
};

static inline CWorld2Light* World2Light(u8* light) {
    return reinterpret_cast<CWorld2Light*>(light);
}

struct RwIm3DVertex {
    f32 x, y, z;
    f32 u, v;
    u32 color;
};

#define LUAL_BUFFERSIZE 1024

struct luaL_Buffer {
    char* p;                    // 0x00
    s32 lvl;                    // 0x04
    void* L;                    // 0x08
    char buffer[LUAL_BUFFERSIZE]; // 0x0C
};

struct CGenericArray {
    s32 count;      // 0x00
    void** items;   // 0x04
    void* extra;    // 0x08
};

struct CWorld2SlotLayout {
    u8 m_pad00[0x10];   // 0x00..0x0F
    u32 m_nFormat10;    // 0x10
    u32 m_nFormat14;    // 0x14
    u32 m_nFormat18;    // 0x18
    u32 m_nFormat1C;    // 0x1C
    u32 m_nFormat20;    // 0x20
    u32 m_nFormat24;    // 0x24
    u8 m_pad28[0x08];   // 0x28..0x2F
    u32 m_nStride;      // 0x30
    u8 m_pad34[0x0C];   // 0x34..0x3F
};

struct CWorld2MeshDrawDesc {
    u8* m_pPosition;    // 0x00
    u8* m_pAltCoord;    // 0x04
    u8* m_pUnk08;       // 0x08
    u8* m_pTexCoord;    // 0x0C
    u8* m_pUnk10;       // 0x10
    u8* m_pUnk14;       // 0x14
};

struct CWorld2DrawChunk {
    u32 m_nWord0;       // 0x00
    u32 m_nWord1;       // 0x04
    u32 m_nWord2;       // 0x08
    u32 m_nWord3;       // 0x0C
};

struct CWorld2TextState {
    union {
        u32 m_nColorBits; // 0x00
        struct {
            u8 m_nRed;    // 0x00
            u8 m_nGreen;  // 0x01
            u8 m_nBlue;   // 0x02
            u8 m_nFlag03; // 0x03
        };
    };
    u8 m_pad04[0x1B];     // 0x04..0x1E
    u8 m_nToggle1F;       // 0x1F
    u8 m_nToggle20;       // 0x20
    u8 m_pad21[0x2F];     // 0x21..0x4F
    u8 m_nActive;         // 0x50
};

struct RpAtomic {
    u8 m_pad00[0x14];
    void* m_pGeometry;    // 0x14
    u8 m_pad18[0x0C];     // 0x18..0x23
    void (*m_pRenderCallback)(RpAtomic*); // 0x24
};
struct RpGeometry {
    u8 m_pad00[0x34];     // 0x00..0x33
    u32 m_nFlags;         // 0x34
};

struct CWorld2RenderManager {
    u8 m_pad00[0x08];     // 0x00..0x07
    void* m_pRenderState; // 0x08..0x0B
    u8 m_pad0C[0x04];     // 0x0C..0x0F
    u32 m_nPipeline;      // 0x10..0x13
};

enum {
    rpGEOMETRYLIGHT = 0x02,
    rpGEOMETRYPRELIT = 0x08,
};

struct RpSkin {
    u32 m_nNumBones;               // 0x00
    u8 m_pad04[8];                 // 0x04..0x0B
    CMatrix* m_pSkinToBoneMatrices; // 0x0C
};
struct RpClump {
    u8 m_pad00[0x04];             // 0x00..0x03
    RwFrame* m_pFrame;            // 0x04
};
struct RwTexture;
struct RwTexDictionary;

extern "C" {
#ifndef NON_MATCHING
    extern u8* D_004864D0;
    extern u8* D_004864D4;
    extern RwRGBAReal D_004E5BB8;
#endif
    /* External data */
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern s32 m_FrameCounter __asm__("D_004CD124");
    extern u8 bIsRecording __asm__("D_004CD138");
    extern f32 Wind __asm__("D_004CD2A4");
    extern s32 D_004CD2E0;

    extern u32 CObject_nNoTempObjects __asm__("D_004819E8");
    extern u8 gCharTypeTable[] __asm__("D_004CB271");
    extern f32 D_00486478;
    extern f32 D_0048647C;
    extern f32 D_00486480;
    extern f32 D_00486484;
    extern f32 D_00486488;
    extern f32 D_0048648C;
    extern f32 D_00486490;
    extern f32 D_00486494;
    extern f32 D_00486498;
    extern f32 D_0048649C;
    extern f32 D_004864A0;
    extern f32 D_004864A4;
    extern f32 D_004864A8;
    extern f32 D_004864AC;
    extern f32 D_004864B0;
    extern f32 D_004864B4;
    extern f32 D_004864B8;
    extern f32 D_004864BC;
    extern f32 D_004864C0;
    extern s32 D_004864CC;
    extern u8* D_004864D8[];
    extern s32 D_004864E4;
    extern RwRGBAReal D_004864E8;
    extern f32 D_004864F8;
    extern u32* ms_modelInfoPtrs __asm__("D_00486518");
    extern s32 D_0048653C;
    extern s32 gpWaterRaster __asm__("D_004874C8");
    extern s32 D_0048A154;
    extern s32 D_0048A170;
    extern void* gAnimManager __asm__("D_0048F048");
    extern s32 gpMenuPrefs __asm__("D_0048F3D0");
    extern RwRGBAReal D_004A6EE0;
    extern const char D_004A6B50[];
    extern const char D_004A6B58[];
    extern const char D_004A6B60[];
    extern const char D_004A6B80[];
    extern const char D_004A6B88[];
    extern const char D_004A6BA8[];
    extern const char D_004A6BC0[];
    extern const char D_004A6BC8[];
    extern const char D_004A6BD0[];
    extern const char D_004A6BD8[];
    extern const char D_004A6BF0[];
    extern const char D_004A6C00[];
    extern const char D_004A6C08[];
    extern const char D_004A6C10[];
    extern const char D_004A6C28[];
    extern const char D_004A6C30[];
    extern const char D_004A6C38[];
    extern const char D_004A6C40[];
    extern const char D_004A6C48[];
    extern void* D_0048FCD8;
    extern void** D_0048D36C;
    extern u8 D_004E5B00[];
    extern s32 D_004E5B30;
    extern u8 GsState[] __asm__("D_006EDCA0");
    extern u16 KeepWaterOutIndices[] __asm__("D_004E5B40");
    extern RwIm3DVertex KeepWaterOutVertices[] __asm__("D_004E5B50");
    extern RwRGBAReal D_004E5BD8;
    extern RwRGBAReal D_004E5BE8;
    extern RwRGBAReal D_004E5BF8;
#ifdef NON_MATCHING
    extern RwRGBAReal DirectionalLightColourForFrame __asm__("D_004E5BD8");
    extern RwRGBAReal AmbientLightColour __asm__("D_004E5BE8");
    extern RwRGBAReal DirectionalLightColour __asm__("D_004E5BF8");
#endif
    extern s32 D_004E5C08;
    extern s32 D_004E5C10[];
    extern CWorld2TextState D_004E5C20;
    extern u8 DMAudio[] __asm__("D_00520D60");
    extern f32 mod_Buoyancy __asm__("D_006F3F20");
    extern f32 TheCamera_m_matrix_pos_x __asm__("D_006F4500");
    extern f32 TheCamera_m_matrix_pos_y __asm__("D_006F4504");
    extern u16 TheCamera_ActiveCam __asm__("D_006F4520");
    extern u8 TheCamera_Cams[] __asm__("D_006F4540");
    extern f32 D_006F4CA0;
    extern s32 D_006F4D10;
    extern CVector D_00711730;
    extern void* PTR_LAB_004a6d10[];

    /* External functions */
    void* FUN_00130dc8(void*);
    void* CObject_Alloc(s32) __asm__("FUN_00131380");
    s32 FUN_0010a700(void*, const char* (*)(void*, void*, u32*), void*, const char*);
    s32 OpenStreamBuffer(const char*, const char*, s32) __asm__("FUN_0032c890");
    s32 CloseStreamBuffer(s32) __asm__("FUN_0032ca40");
    u32 ReadStreamBuffer(void*, s32, s32, s32) __asm__("FUN_0032ca98");
    u32 SeekStreamBuffer(s32, u32, s32) __asm__("FUN_0032cc08");
    s32 FUN_0032cd08(s32);
    void FUN_003e5ff8(void*, u8);
    void InitHeliDoorData(void*) __asm__("FUN_003e5fa8");
    void FUN_003f3398(void*);
    void FUN_003f3790(void*);
    void* FUN_001778a8(void*);
    void RwV3dTransformPoints(CVector* dst, const CVectorPad* src, s32 numPoints, const CMatrix* matrix) __asm__("FUN_00175280");
    s32 RpSkinGetNumBones(RpSkin* skin) __asm__("FUN_0024e668");
    void FUN_00133258(void*, s16);
    void FUN_001337c8(void);
    void CPed_Say(void*, s32) __asm__("FUN_00174a90");
    void RwRenderStateSet(s32, s32) __asm__("FUN_00175198");
    void FUN_00177c98(void*);
    void CAnimBlendAssociation_SetFinishCallback(CAnimBlendAssociation*, void (*)(void*, void*), void*) __asm__("FUN_0018ece8");
    void OnEnterCarTaskComplete(void*, void*) __asm__("FUN_002fd838");
    void OnJackCarTaskComplete(void*, void*) __asm__("FUN_002fd668");
    void CWorld_Add(void*) __asm__("FUN_0018f8f8");
    void CWorld_Remove(void*, s32) __asm__("FUN_0018fa50");
    s32 CWorld_TestSphereAgainstWorld(f32 radius, const CVectorPad* pos, CEntity* ignore,
                     s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
    RwObject* GetFirstObject(RwFrame* frame) __asm__("FUN_0019b298");
    void FUN_0019c1e8(void);
    void func_0019C1E8(void);
    RwObject* GetFirstVisibleAtomicCallback(RwObject* object, void* data) __asm__("func_001337C8");
    RwObject* BoatWingObjectCB(RwObject* object, void* data) __asm__("func_0019C1E8");
    void RwFrameUpdateObjects(void*) __asm__("FUN_001b4688");
    void* RwFrameCreate(void) __asm__("FUN_001b46b0");
    void FUN_001b47a0(void*, void*, void*);
    void FUN_001b48d8(void*, void*, s32);
    void FUN_001b4918(f32, void*, void*, s32);
    void* RwFrameGetLTM(void*) __asm__("FUN_001b50b0");
    u32 CTimeCycle_GetParticleColour(f32, f32, void*, s32, s32) __asm__("FUN_001ce738");
    void FUN_001cece8(void*, u32, u32, u32, s32, s32);
    void FUN_001ced88(void*, u8, u8, u8);
    void CPed_InflictDamage(f32, CPed*, CEntity*, s32, s32, s32, s32) __asm__("FUN_001d7940");
    void CParticle_AddParticle(f32, s32, void*, void*, s32, void*, s32, s32, s32) __asm__("FUN_001e9040");
    void CParticle_AddParticleColor(f32, s32, void*, void*, s32, void*, s32, s32, s32) __asm__("FUN_001e9078");
    void UpdateStamina(void*) __asm__("FUN_001f3060");
    s32 CPed_GetLocalDirectionOffset(void*, void*) __asm__("FUN_001fbbf0");
    s32 CPed_IsGangMember(CPed*) __asm__("FUN_0020c320");
    void CPed_SetVehicleAnim(CPed*, CAnimBlendAssociation*) __asm__("FUN_00219418");
    CAnimBlendAssociation* CPed_GetVehicleAnim(CPed*) __asm__("FUN_00219438");
    CAnimBlendAssociation* CAnimManager_AddAnimation(void*, RwObject*, s32, s32) __asm__("FUN_00224fd0");
    CAnimBlendAssociation* CAnimManager_BlendAnimation(f32, void*, RwObject*, s32, s32) __asm__("FUN_00225148");
    void AddObject(f32, s32, void*, void*, s32, void*, s32) __asm__("FUN_00228f38");
    u8* FUN_0022c010(void*, s32);
    void FUN_0022c068(f32, void*);
    void CPed_SetWantedLevelNoDrop(void*, s32) __asm__("FUN_002379e0");
    void FUN_00237c30(void*);
    void* FindPlayerCentreOfWorld(void) __asm__("FUN_0024a4d0");
    u32 FUN_0024ebb0(void*);
    void DestroyRwMatrix(void*) __asm__("FUN_002c04c8");
#ifndef NON_MATCHING
    void* FUN_00265880(void);
#endif
    void* GetRenderManager(void) __asm__("FUN_00265880");
    s32 CWaterLevel_GetWaterLevel(f32, f32, f32, f32*, s32) __asm__("FUN_0026ee50");
    void CPad_StartShake(void*, s16, u32) __asm__("FUN_00283908");
    void FUN_002839d0(f32, f32, f32, void*, s32, s32);
    void* GetPad(s32) __asm__("FUN_002852a8");
    s32 CPad_GetSteeringLeftRight(void*) __asm__("FUN_002852c0");
    s32 CPad_GetSteeringUpDown(void*) __asm__("FUN_00285460");
    s32 FUN_00285f20(void*);
    s32 CarGunJustDown(void*) __asm__("FUN_00285f40");
    s32 FUN_00285fa0(void*);
    s32 CPad_GetBrake(void*) __asm__("FUN_00286030");
    s32 CPad_GetAccelerate(void*) __asm__("FUN_002861d0");
    f32 GetPercentageProgress(void) __asm__("FUN_0028b270");
    void RegisterCarBlownUpByPlayer(void*) __asm__("FUN_002aa058");
    u32 FUN_002af108(s32);
    void* AllocMemory(s32) __asm__("FUN_002bd148");
    void CWeapon_Construct(CWeapon*, s32, s32) __asm__("FUN_002c0ce8");
    void CWeapon_FireInstantHit(CWeapon*, void*, CVectorPad*, void*, void*, void*) __asm__("FUN_002c3e48");
    void CWeapon_AddGunshell(f32, void*, CVectorPad*, CVectorPad*) __asm__("FUN_002c5ab0");
    void CBoat_DoDriveByShootings(void*) __asm__("FUN_002cf4a8");
    void CBoat_ProcessGun(void*) __asm__("FUN_002cf868");
    void CWeapon_FireVehicleProjectile(void*) __asm__("FUN_002cfdf8");
    void CExplosion_AddExplosion(void*, void*, s32, void*, s32, s32, s32, s32) __asm__("FUN_002e1140");
    void FUN_002e56d8(RwObject*, s32);
    void FUN_002f40b0(void*, void*);
    void DMAudio_PlayOneShot(f32, f32, void*, u32, s32) __asm__("FUN_002fa458");
    s32 RwIm3DTransform(void*, s32, u32, s32) __asm__("FUN_002fbfa8");
    void RwIm3DEnd(void) __asm__("FUN_002fc1f0");
    void RwIm3DRenderIndexedPrimitive(s32, void*, s32) __asm__("FUN_002fc2e8");
    void SetBeingDraggedFromCar(CPed*, CBoat*, s16, s32) __asm__("FUN_00300818");
    void QuitEnteringCar(CPed*) __asm__("FUN_003021c0");
    void CPed_GetPositionToOpenCarDoor(CVectorPad* out, CBoat* boat, u32 component, s32 unk) __asm__("FUN_00303800");
    void NotifyTargetPedJacked(CPed*, CPed*) __asm__("FUN_00307550");
    s32 FloatToInt(f32) __asm__("FUN_0030c984");
    s32 GetBikeEntryAnimId(CBoat*, s32) __asm__("FUN_00346898");
    void FUN_00346a10(void*, void*, void*);
    void CPhysical_ApplyMoveForce(f32, f32, f32, void*) __asm__("FUN_00347d20");
    void CPhysical_ApplyTurnForce(f32, f32, f32, f32, f32, f32, void*) __asm__("FUN_00347e78");
    void CPhysical_ProcessControl(void*) __asm__("FUN_00348988");
    void SetFrictionMoveSpeed(void*, void*) __asm__("FUN_003562c0");
    void UpdateWakeTrail(u16*, void*) __asm__("FUN_0035aeb8");
    void NormaliseAngle(f32) __asm__("FUN_00369178");
    s32 cBuoyancy_ProcessBuoyancyBoat(f32, void*, void*, void*, void*, u32) __asm__("FUN_0036a090");
    void WaterLevel_SetRenderCallback(RwObject*, s32) __asm__("FUN_0036ebd8");
    f32 FUN_0036f130(void*);
    void FUN_00376a28(f32, f32, f32, f32, void*);
    void CVehicle_UpdateVisualDamage(void*, s32) __asm__("FUN_0038a118");
    void SetVehicleColour(u32, void*, void*) __asm__("FUN_00395190");
    void FUN_0039cd88(f32, f32, f32, f32, f32*);
    RwObject* FUN_0039e3f8(RwObject*, s32);
    void AtomicDefaultRenderCallBack(void*) __asm__("FUN_0039ec18");
    void FUN_0039fb38(RwObject*, RwFrame*);
    void CPlaceable_SetHeading(f32, void*) __asm__("FUN_003a60c8");
    void FUN_003c2b88(void*, s32);
    void CEntity_Render(void*) __asm__("FUN_003c3e58");
    s32 CEntity_IsVisible(void*) __asm__("FUN_003c42c0");
    s32 GetVehicleAppearance(void*) __asm__("FUN_003e6938");
    void FUN_003e86d0(void*);
    void FUN_003e9568(void*, void*);
    void CVehicle_ProcessCarAlarm(void*) __asm__("FUN_003e9e38");
    void CVehicle_ChangeLawEnforcerState(void*, s32) __asm__("FUN_003ea0e0");
    void FUN_003ea6c8(f32, f32, f32, f32, void*, s32);
    void CVehicle_SetAtomicFlagCB(void*, void*, s32) __asm__("FUN_003eee30");
    void FUN_003eee68(void*);
    void CVehicle_PreRenderNoOp(void*) __asm__("FUN_003ef900");
    void CAutomobile_RemoveOccupant(void*, s32, u8, void*, s32) __asm__("FUN_003f0a58");
    void SetComponentRotation(f32, void*, s32, s32) __asm__("FUN_003f2380");
    void FUN_003f29d8(f32, void*, void*, void*);
    void CVehicle_SetHandbrake(void*, s32) __asm__("FUN_003f3718");
    void* CVehicle_GetPassenger(void*, s32) __asm__("FUN_003f3968");
    void CMatrix_DeletingDtor(void*, s32) __asm__("FUN_00403820");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    s32 CCullZones_CamNoRain(void) __asm__("FUN_0040d478");
    void LightSet_SetDirection(u32, u8, void*) __asm__("FUN_0040f428");
    void LightSet_SetColor(u32, s32, u32, u32, u32) __asm__("FUN_0040f4b8");
    void LightSet_SetAmbient(u32, u32, u32, u32) __asm__("FUN_0040f530");
    void LightSet_SetExtraColor(u32, u32, u32, u32) __asm__("FUN_0040f5a0");
    void CCarAI_UpdateCarAI(void*) __asm__("FUN_00428c48");
    void CCarCtrl_SteerAICarWithPhysics(void*) __asm__("FUN_004380e0");
    s64 Mul64(u32, s32) __asm__("FUN_00443bc8");
    f32 GameCos(f32) __asm__("FUN_0044a0e0");
    f32 GameSin(f32) __asm__("FUN_0044a2d0");
    f32 CVectorAtan2(f32, f32) __asm__("FUN_0044a648");
    f32 fmodf(f32, f32) __asm__("FUN_0044a8e8");
    f32 PowF(f32, f32) __asm__("FUN_0044aa28");
    void ZeroMemory(void*, s32, s32) __asm__("FUN_0045cfb8");
    void MemCpy(void*, const void*, u32) __asm__("FUN_0045ce10");
    void FUN_0045e398(void*, const char*, ...);
    void CMatrix_ResetOrientation(void*) __asm__("FUN_004037e8");
    void atexit(void (*fn)(void)) __asm__("FUN_00460530");
    void Timer2_SetTextureMatrix(void*) __asm__("FUN_002f7090");
    void FUN_00317ce8(void*);
    void CAnimManager_Alloc(void) __asm__("FUN_0046fe00");
    void FUN_0046ffa8(void);
    void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
    void CPlaceable_SetPosn(f32, f32, f32, void*) __asm__("FUN_00472688");

    /* Lua auxlib helpers */
    const char* FUN_001099a0(void*, s32);
    s32 lua_type(void*, s32) __asm__("FUN_00109970");
    s32 FUN_00109610(void*, s32);
    s32 luaL_typerror(void*, s32, const char*) __asm__("FUN_00199d68");
    s32 luaL_argerror(void*, s32, const char*) __asm__("FUN_00199ca0");
    void luaL_where(void*, s32) __asm__("FUN_00199e30");
    s32 luaL_findstring(const char*, const char* const*) __asm__("FUN_00199f38");
    const char* FUN_0019a218(void*, s32, u32*);
    s32 FUN_0019a658(void*, s32);
    s32 errfile(void*, s32) __asm__("FUN_0019ad28");
    s32 luaL_error(void*, const char*, ...) __asm__("FUN_00199ea8");
    const char* lua_pushfstring(void*, const char*, ...) __asm__("FUN_00109fe8");
    void lua_pushnumber(void*, f32) __asm__("FUN_00109e80");
    void lua_pushlstring(void*, const char*, s32) __asm__("FUN_00109ea0");
    f32 lua_tonumber(void*, s32) __asm__("FUN_00109b90");
    s32 lua_isnumber(void*, s32) __asm__("FUN_00109a20");
    void lua_settop(void*, s32) __asm__("FUN_00109788");
    void lua_insert(void*, s32) __asm__("FUN_00109860");
    void FUN_001097f0(void*, s32);
    s32 lua_gettop(void*) __asm__("FUN_00109770");
    void lua_pushvalue(void*, s32) __asm__("FUN_00109928");
    void* lua_touserdata(void*, s32) __asm__("FUN_00109d48");
    void FUN_00109f80(void*, const char*, va_list);
    void lua_pushstring(void*, const char*) __asm__("FUN_00109f28");
    const char* lua_tostring(void*, s32) __asm__("FUN_00109c38");
    s32 lua_getmetatable(void*, s32) __asm__("FUN_0010a300");
    void lua_gettable(void*, s32) __asm__("FUN_0010a190");
    void lua_rawget(void*, s32) __asm__("FUN_0010a1e0");
    void lua_rawgeti(void*, s32, s32) __asm__("FUN_0010a228");
    void lua_newtable(void*) __asm__("FUN_0010a288");
    void lua_settable(void*, s32) __asm__("FUN_0010a400");
    void lua_pushcclosure(void*, void*, s32) __asm__("FUN_0010a068");
    void lua_rawset(void*, s32) __asm__("FUN_0010a448");
    void lua_rawseti(void*, s32, s32) __asm__("FUN_0010a4b0");
    void lua_setmetatable(void*, s32) __asm__("FUN_0010a520");
    void lua_call(void*, s32, s32) __asm__("FUN_0010a620");
    s32 FUN_0010a848(void*);
    u32 FUN_00109cd0(void*, s32);
    s32 FUN_002dc048(void*, s32, lua_Debug*);
    s32 FUN_002dc5d0(void*, const char*, lua_Debug*);
    s32 StrCmp(const char*, const char*) __asm__("FUN_0045d41c");
    s32* FUN_0045cc80(void);
    const char* FUN_00461c10(s32);
    void DestroyHeliDoorData(void*, s32) __asm__("FUN_003e5fd0");
    void FUN_003e66f8(void*, s32);
    void CVehicle_DeleteFromPool(void*) __asm__("FUN_003e6910");
    s32 FUN_0010a668(void*, s32, s32, s32);
    u32 StrLen(const char*) __asm__("FUN_0045d680");
    void FUN_0019b070(void*, const char*, u32, const char*);
    RwFrame* GetAnimHierarchyFromClumpCB(RwFrame* frame, void* data) __asm__("FUN_0019b4a8");
    RpHAnimHierarchy* RpHAnimFrameGetHierarchy(RwFrame* frame) __asm__("FUN_0024eb98");
    CMatrix* RpSkinGetSkinToBoneMatrices(RpSkin* skin) __asm__("FUN_0024eb90");
    RwFrame* RwFrameForAllChildren(RwFrame* frame, RwFrame* (*callback)(RwFrame*, void*), void* data) __asm__("FUN_001b4618");
    void* OperatorNewArray(s32) __asm__("FUN_002bd178");
    void CClumpModelInfo_FillFrameArray(void*, void*) __asm__("FUN_001072b8");

    /* Target functions in this batch */
    s32 luaL_newmetatable(void*, const char*) __asm__("FUN_00199fa8");
    void luaL_getmetatable(void*, const char*) __asm__("FUN_0019a058");
    void* luaL_checkudata(void*, s32, const char*) __asm__("FUN_0019a088");
    const char* luaL_optlstring(void*, s32, const char*, u32*) __asm__("FUN_0019a290");
    s32 luaL_getmetafield(void*, s32, const char*) __asm__("FUN_0019a3e8");
    struct luaL_reg {
        const char* name;
        void* func;
    };
    s32 luaL_callmeta(void*, s32, const char*) __asm__("FUN_0019a468");
    void luaL_openlib(void*, const char*, const luaL_reg*, s32) __asm__("FUN_0019a4f8");
    void getsizes(void*) __asm__("FUN_0019a6c8");
    void luaL_setn(void*, s32, s32) __asm__("FUN_0019a788");
    s32 luaL_getn(void*, s32) __asm__("FUN_0019a890");
    char* FUN_0019aad0(luaL_Buffer*);
    void luaL_addlstring(luaL_Buffer*, const char*, u32) __asm__("FUN_0019ab08");
    void luaL_addvalue(luaL_Buffer*) __asm__("FUN_0019abd8");
    void tag_error(void*, s32, s32) __asm__("FUN_00199de8");
    void luaL_checktype(void*, s32, s32) __asm__("FUN_0019a178");
    void FUN_0019a1c8(void*, s32);
    f32 FUN_0019a318(void*, s32);
    f32 luaL_optnumber(void*, s32, f32) __asm__("FUN_0019a390");
    bool emptybuffer(luaL_Buffer*) __asm__("FUN_0019a9a0");
    void CBoat_Destruct(CBoat* self, s32 flags) __asm__("FUN_0019c548");
    void luaL_checkstack(void*, s32, const char*) __asm__("FUN_0019a128");
    void lua_dostring(void*, const char*) __asm__("FUN_0019b0a0");
    RpHAnimHierarchy* GetAnimHierarchyFromClump(RpClump* clump) __asm__("FUN_0019b500");
    CGenericArray* FUN_0019c180(CGenericArray*, s32, void*);
    s32 TestLineIntersection(f32 radius, f32 maxT,
                             const CVectorPad* originA, const CVectorPad* dirA,
                             const CVectorPad* originB, const CVectorPad* dirB,
                             s32 twoD, f32* outT, CVectorPad* outPos) __asm__("FUN_0019b920");
    s32 BuildMeshDrawPackets(CWorld2MeshDrawDesc* desc, u32 count, u32 mask,
                             CWorld2SlotLayout* layout) __asm__("FUN_0019bd10");
    u16* ParseToken(u16*, u8*, s32*, s32*) __asm__("func_001A7778");
    u16* ParseTextColourTag(u16*) __asm__("func_001A7930");

    /* Forward declarations for functions in this unit */
    void luaL_buffinit(void*, luaL_Buffer*) __asm__("FUN_0019aca8");
    s32 luaL_loadfile(void*, const char*) __asm__("FUN_0019ada8");
    s32 luaL_loadbuffer(void*, const char*, u32, const char*) __asm__("FUN_0019af28");
    void callalert(void*, s32) __asm__("FUN_0019af58");
    void World2MatrixCleanup(void) __asm__("FUN_0019b0f0");
    void Init2DRenderState(void) __asm__("FUN_0019b118");
    u32 GetFirstAtomic(void*) __asm__("FUN_0019b258");
    RpHAnimHierarchy* GetAnimHierarchyFromSkinClump(RpClump* clump) __asm__("FUN_0019b478");
    s32 aux_do(void*, s32) __asm__("FUN_0019b018");
    RwTexture* GetFirstTexture(RwTexDictionary* txd) __asm__("FUN_0019b2e8");
    RpAtomic* GetAnimHierarchyCallback(RpAtomic* atomic, void* data) __asm__("FUN_0019b448");
    bool IsClumpSkinned(RpClump* clump) __asm__("FUN_0019b320");
    RpHAnimAnimation* HAnimAnimationCreateForHierarchy(RpHAnimHierarchy* hierarchy) __asm__("FUN_0019b358");
    RwObject* GetFirstObjectCallback(RwObject* object, void* data) __asm__("func_0019B288");
    RwFrame* RwFrameForAllObjects(RwFrame* frame, RwObject* (*callback)(RwObject*, void*), void* data) __asm__("FUN_001b47a0");
    RwTexture* GetFirstTextureCallback(RwTexture* texture, void* data) __asm__("func_0019B2C8 + 0x10");
    RwTexDictionary* RwTexDictionaryForAllTextures(RwTexDictionary* txd, RwTexture* (*callback)(RwTexture*, void*), void* data) __asm__("FUN_00346a10");
    RpSkin* RpSkinGeometryGetSkin(void* geometry) __asm__("FUN_0024e650");
    RpHAnimAnimation* RpHAnimAnimationCreate(s32 typeID, s32 numFrames, s32 flags, f32 duration) __asm__("FUN_0024e7b8");
    RpHAnimHierarchy* RpSkinAtomicGetHAnimHierarchy(RpAtomic* atomic) __asm__("FUN_0024ebb0");
    RpClump* RpClumpForAllAtomics(RpClump* clump, RpAtomic* (*callback)(RpAtomic*, void*), void* data) __asm__("FUN_002c01f8");
    void CopySkinToBoneMatrix(CMatrix* out, RpSkin* skin, s32 index) __asm__("FUN_0019b550");
    void GetInvertedSkinToBoneMatrix(CMatrix* out, RpSkin* skin, s32 index) __asm__("FUN_0019b5b0");
    void* FUN_0019c1d0(void*, s32);
    bool emptybuffer(luaL_Buffer*) __asm__("FUN_0019a9a0");
    void adjuststack(luaL_Buffer*) __asm__("FUN_0019aa08");
    void lua_concat(void*, s32) __asm__("FUN_0010a8c0");
    CMatrix* RwMatrixInvert(CMatrix* out, const CMatrix* in) __asm__("FUN_002c0bd8");
    void SkinGetBonePositionsToTable(RpClump* clump, CVector* boneTable) __asm__("FUN_0019b5e8");
    CVectorPad* ClipSegmentToArea(CVectorPad* out, const CVectorPad* start, const CVectorPad* end,
                                  const f32* areaMin, const f32* areaMax) __asm__("FUN_0019b718");
    void* FUN_0024e7b8(s32, s32, s32, f32);
    void FUN_003e6998(void*, u32);
    const char* func_0019AF00(void*, void*, u32*);
    const char* func_0019ACC8(void*, void*, u32*) __asm__("func_0019ACC0 + 0x8");
    s32 func_0019B248(void*, u32*);
    s32 func_0019B288(void*, u32*);
    void func_0019B2D8(void) __asm__("func_0019B2C8 + 0x10");
    void FUN_0019ecc8(void* boat);
    void FUN_001a4b20(void* boat);
    void FUN_001a6258(f32* col);
    void SetLightsWithTimeOfDayColour(void) __asm__("FUN_001a6310");
    void LightsCreate(void) __asm__("FUN_001a6920");
#ifdef NON_MATCHING
    void SetAmbientLightOnly(f32 val) __asm__("FUN_001a6b30");
    void AddAnExtraDirectionalLight(f32 r, f32 g, f32 b, f32* dir) __asm__("FUN_001a6b80");
    void RemoveExtraDirectionalLights(void) __asm__("FUN_001a6ce0");
    void SetAmbientAndDirectionalColours(f32 mult) __asm__("FUN_001a6d28");
    void SetBrightMarkerColours(void) __asm__("FUN_001a6df0");
#else
    void FUN_001a6b30(f32 val);
    void FUN_001a6b80(f32 r, f32 g, f32 b, f32* dir);
    void FUN_001a6ce0(void);
    void FUN_001a6d28(f32 mult);
    void FUN_001a6df0(void);
#endif
#ifdef NON_MATCHING
    void RestoreWorldLights(void) __asm__("FUN_001a6ed0");
    void DeActivateDirectional(void) __asm__("FUN_001a6f50");
    void ActivateDirectional(void) __asm__("FUN_001a6f60");
#else
    void FUN_001a6ed0(void);
    void FUN_001a6f50(void);
    void FUN_001a6f60(void);
#endif
    void FUN_001a6f78(void);
#ifdef NON_MATCHING
    void SetAmbientColours(void) __asm__("FUN_001a6fb0");
    void FUN_001a7000(void);
    void ResetLights(void) __asm__("FUN_001a7038");
    void SetAmbientLightRenderState(u8* light, void* renderData) __asm__("FUN_001a70b0");
    void SetDirectionalLightRenderState(u8* light, u8 index, void* renderData) __asm__("FUN_001a7260");
    void RenderAtomicLighting(u8* atomic, void* renderData) __asm__("FUN_001a73e0");
    void AsciiToUnicode(const char* src, u16* dst) __asm__("FUN_001a7660");
#else
    void FUN_001a6fb0(void);
    void FUN_001a7000(void);
    void FUN_001a7038(void);
    void SetAmbientLightRenderState(u8* light, void* renderData) __asm__("FUN_001a70b0");
    void SetDirectionalLightRenderState(u8* light, u8 index, void* renderData) __asm__("FUN_001a7260");
    void RenderAtomicLighting(u8* atomic, void* renderData) __asm__("FUN_001a73e0");
    void FUN_001a7660(const char* src, u16* dst);
#endif
    u16* UnicodeStrcat(u16* dst, u16* src) __asm__("FUN_001a7690");
#ifdef NON_MATCHING
    u16* UnicodeStrcpy(u16* dst, u16* src) __asm__("FUN_001a76f8");
    u16* UnicodeStrcpyUpper(u16* dst, u16* src) __asm__("FUN_001a7728");
#else
    u16* FUN_001a76f8(u16* dst, u16* src);
    u16* FUN_001a7728(u16* dst, u16* src);
#endif
}

/* Stock Lua 5.0 lauxlib (non-Rockstar library — kept as INCLUDE_ASM per AGENTS.md) */
#ifdef NON_MATCHING
// luaL_argerror (Lua 5.0 lauxlib)
s32 luaL_argerror(void* L, s32 narg, const char* extramsg) {
    lua_Debug ar;
    FUN_002dc048(L, 0, &ar);
    FUN_002dc5d0(L, D_004A6B50, &ar);
    if (StrCmp(ar.namewhat, D_004A6B58) == 0) {
        narg--;
        if (narg == 0) {
            return luaL_error(L, D_004A6B60, ar.name, extramsg);
        }
    }
    if (ar.name == NULL) {
        ar.name = D_004A6B80;
    }
    return luaL_error(L, D_004A6B88, narg, ar.name, extramsg);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199ca0);
#endif
#ifdef NON_MATCHING
// luaL_typerror (Lua 5.0 lauxlib)
s32 luaL_typerror(void* L, s32 narg, const char* tname) {
    s32 type = lua_type(L, narg);
    const char* got = FUN_001099a0(L, type);
    const char* msg = lua_pushfstring(L, D_004A6BA8, tname, got);
    return luaL_argerror(L, narg, msg);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199d68);
#endif
#ifdef NON_MATCHING
// tag_error (Lua 5.0 lauxlib)
void tag_error(void* L, s32 narg, s32 tag) {
    const char* tname = FUN_001099a0(L, tag);
    luaL_typerror(L, narg, tname);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199de8);
#endif
#ifdef NON_MATCHING
// luaL_where (Lua 5.0 lauxlib)
void luaL_where(void* L, s32 level) {
    lua_Debug ar;
    if (FUN_002dc048(L, level, &ar) != 0) {
        FUN_002dc5d0(L, D_004A6BC0, &ar);
        if (ar.currentline > 0) {
            lua_pushfstring(L, D_004A6BC8, ar.short_src, ar.currentline);
            return;
        }
    }
    lua_pushlstring(L, D_004A6BD0, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199e30);
#endif
#ifdef NON_MATCHING
// luaL_error (Lua 5.0 lauxlib)
s32 luaL_error(void* L, const char* fmt, ...) {
    va_list argp;
    va_start(argp, fmt);
    luaL_where(L, 1);
    FUN_00109f80(L, fmt, argp);
    va_end(argp);
    lua_concat(L, 2);
    return FUN_0010a848(L);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199ea8);
#endif
#ifdef NON_MATCHING
// luaL_findstring (Lua 5.0 lauxlib)
s32 luaL_findstring(const char* name, const char* const* list) {
    for (s32 i = 0; list[i] != 0; i++) {
        if (StrCmp(list[i], name) == 0) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199f38);
#endif
#ifdef NON_MATCHING
// luaL_newmetatable (Lua 5.0 lauxlib)
s32 luaL_newmetatable(void* L, const char* tname) {
    lua_pushstring(L, tname);
    lua_rawget(L, LUA_REGISTRYINDEX);
    if (lua_type(L, -1) != LUA_TNIL) {
        return 0;
    }
    lua_settop(L, -2);
    lua_newtable(L);
    lua_pushstring(L, tname);
    lua_pushvalue(L, -2);
    lua_rawset(L, LUA_REGISTRYINDEX);
    lua_pushvalue(L, -1);
    lua_pushstring(L, tname);
    lua_rawset(L, LUA_REGISTRYINDEX);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199fa8);
#endif
#ifdef NON_MATCHING
// luaL_getmetatable (Lua 5.0 lauxlib)
void luaL_getmetatable(void* L, const char* tname) {
    lua_pushstring(L, tname);
    lua_rawget(L, -10000);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a058);
#endif
#ifdef NON_MATCHING
// luaL_checkudata (Lua 5.0 lauxlib)
void* luaL_checkudata(void* L, s32 ud, const char* tname) {
    if (!lua_getmetatable(L, ud)) {
        return NULL;
    }
    lua_rawget(L, LUA_REGISTRYINDEX);
    const char* tn = lua_tostring(L, -1);
    if (tn != NULL && StrCmp(tn, tname) == 0) {
        lua_settop(L, -2);
        return lua_touserdata(L, ud);
    }
    lua_settop(L, -2);
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a088);
#endif
#ifdef NON_MATCHING
// luaL_checkstack error path
void FUN_0019a128(void* L, s32 size, const char* msg) {
    if (FUN_00109610(L, size) == 0) {
        luaL_error(L, D_004A6BD8, msg);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a128);
#endif
#ifdef NON_MATCHING
// luaL_checktype
void FUN_0019a178(void* L, s32 narg, s32 tag) {
    if (lua_type(L, narg) != tag) {
        tag_error(L, narg, tag);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a178);
#endif
#ifdef NON_MATCHING
// luaL_checkany
void FUN_0019a1c8(void* L, s32 narg) {
    if (lua_type(L, narg) == -1) {
        luaL_argerror(L, narg, D_004A6BF0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a1c8);
#endif
#ifdef NON_MATCHING
// luaL_checklstring (Lua 5.0 lauxlib)
const char* FUN_0019a218(void* L, s32 narg, u32* len) {
    const char* s = lua_tostring(L, narg);
    if (s == NULL) {
        tag_error(L, narg, LUA_TSTRING);
    }
    if (len != NULL) {
        *len = FUN_00109cd0(L, narg);
    }
    return s;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a218);
#endif
#ifdef NON_MATCHING
// luaL_optlstring (Lua 5.0 lauxlib)
const char* luaL_optlstring(void* L, s32 narg, const char* def, u32* len) {
    if (lua_type(L, narg) < 1) {
        if (len != NULL) {
            if (def == NULL) {
                *len = 0;
            } else {
                *len = StrLen(def);
            }
        }
        return def;
    }
    return FUN_0019a218(L, narg, len);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a290);
#endif
#ifdef NON_MATCHING
// luaL_checknumber (Lua 5.0 lauxlib)
f32 FUN_0019a318(void* L, s32 narg) {
    f32 d = lua_tonumber(L, narg);
    if (d == 0.0f && lua_isnumber(L, narg) == 0) {
        tag_error(L, narg, LUA_TNUMBER);
    }
    return d;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a318);
#endif
#ifdef NON_MATCHING
// luaL_optnumber
f32 luaL_optnumber(void* L, s32 narg, f32 def) {
    if (lua_type(L, narg) > 0) {
        return FUN_0019a318(L, narg);
    }
    return def;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a390);
#endif
#ifdef NON_MATCHING
// luaL_getmetafield (Lua 5.0 lauxlib)
s32 luaL_getmetafield(void* L, s32 obj, const char* event) {
    if (!lua_getmetatable(L, obj)) {
        return 0;
    }
    lua_pushstring(L, event);
    lua_rawget(L, -2);
    if (lua_type(L, -1) == LUA_TNIL) {
        lua_settop(L, -3);
        return 0;
    }
    FUN_001097f0(L, -2);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a3e8);
#endif
#ifdef NON_MATCHING
// luaL_callmeta (Lua 5.0 lauxlib)
s32 luaL_callmeta(void* L, s32 obj, const char* event) {
    if (static_cast<u32>(obj + 9999) < 10000) {
        obj = lua_gettop(L) + obj + 1;
    }
    if (!luaL_getmetafield(L, obj, event)) {
        return 0;
    }
    lua_pushvalue(L, obj);
    lua_call(L, 1, 1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a468);
#endif
#ifdef NON_MATCHING
// luaL_openlib (Lua 5.0 lauxlib)
void luaL_openlib(void* L, const char* libname, const luaL_reg* l, s32 nup) {
    if (libname != NULL) {
        lua_pushstring(L, libname);
        lua_gettable(L, LUA_GLOBALSINDEX);
        if (lua_type(L, -1) == LUA_TNIL) {
            lua_settop(L, -2);
            lua_newtable(L);
            lua_pushstring(L, libname);
            lua_pushvalue(L, -2);
            lua_settable(L, LUA_GLOBALSINDEX);
        }
        lua_insert(L, -(nup + 1));
    }
    for (; l->name != NULL; l++) {
        lua_pushstring(L, l->name);
        for (s32 i = 0; i < nup; i++) {
            lua_pushvalue(L, -(nup + 1));
        }
        lua_pushcclosure(L, l->func, nup);
        lua_settable(L, -(nup + 3));
    }
    lua_settop(L, -1 - nup);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a4f8);
#endif
#ifdef NON_MATCHING
// checkint (Lua 5.0 lauxlib)
s32 FUN_0019a658(void* L, s32 topop) {
    s32 n = (s32)lua_tonumber(L, -1);
    if (n == 0 && lua_isnumber(L, -1) == 0) {
        n = -1;
    }
    lua_settop(L, ~topop);
    return n;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a658);
#endif
#ifdef NON_MATCHING
// getsizes (Lua 5.0 lauxlib)
void getsizes(void* L) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, 2);
    if (lua_type(L, -1) == LUA_TNIL) {
        lua_settop(L, -2);
        lua_newtable(L);
        lua_pushvalue(L, -1);
        lua_setmetatable(L, -2);
        lua_pushlstring(L, D_004A6C00, 6);
        lua_pushlstring(L, D_004A6C08, 1);
        lua_rawset(L, -3);
        lua_pushvalue(L, -1);
        lua_rawseti(L, LUA_REGISTRYINDEX, 2);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a6c8);
#endif
#ifdef NON_MATCHING
// luaL_setn (Lua 5.0 lauxlib)
void luaL_setn(void* L, s32 t, s32 n) {
    t = (t > 0 || t <= LUA_REGISTRYINDEX) ? t : lua_gettop(L) + t + 1;
    lua_pushlstring(L, D_004A6B50, 1);
    lua_rawget(L, t);
    if (FUN_0019a658(L, 1) >= 0) {
        lua_pushlstring(L, D_004A6B50, 1);
        lua_pushnumber(L, static_cast<f32>(n));
        lua_rawset(L, t);
    } else {
        getsizes(L);
        lua_pushvalue(L, t);
        lua_pushnumber(L, static_cast<f32>(n));
        lua_rawset(L, -3);
        lua_settop(L, -2);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a788);
#endif
#ifdef NON_MATCHING
// luaL_getn (Lua 5.0 lauxlib)
s32 luaL_getn(void* L, s32 t) {
    s32 n;
    t = (t > 0 || t <= LUA_REGISTRYINDEX) ? t : lua_gettop(L) + t + 1;
    lua_pushlstring(L, D_004A6B50, 1);
    lua_rawget(L, t);
    n = FUN_0019a658(L, 1);
    if (n >= 0) {
        return n;
    }
    getsizes(L);
    lua_pushvalue(L, t);
    lua_rawget(L, -2);
    n = FUN_0019a658(L, 2);
    if (n >= 0) {
        return n;
    }
    for (n = 1; ; n++) {
        lua_rawgeti(L, t, n);
        if (lua_type(L, -1) == LUA_TNIL) {
            break;
        }
        lua_settop(L, -2);
    }
    lua_settop(L, -2);
    return n - 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a890);
#endif
#ifdef NON_MATCHING
// luaL_Buffer emptybuffer
bool emptybuffer(luaL_Buffer* B) {
    s32 len = static_cast<s32>(B->p - B->buffer);
    if (len == 0) {
        return false;
    }
    lua_pushlstring(B->L, B->buffer, len);
    B->p = B->buffer;
    B->lvl++;
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a9a0);
#endif
#ifdef NON_MATCHING
// luaL_Buffer adjuststack (Lua 5.0 lauxlib)
void adjuststack(luaL_Buffer* B) {
    if (B->lvl > 1) {
        void* L = B->L;
        s32 toget = 1;
        u32 toplen = FUN_00109cd0(L, -1);
        s32 next;
        do {
            next = toget + 1;
            u32 len = FUN_00109cd0(L, -next);
            if (B->lvl - toget + 1 < 10 && toplen <= len) {
                break;
            }
            toplen += len;
            toget = next;
        } while (next < B->lvl);
        lua_concat(L, toget);
        B->lvl = B->lvl - toget + 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019aa08);
#endif
#ifdef NON_MATCHING
char* FUN_0019aad0(luaL_Buffer* B) {
    if (emptybuffer(B)) {
        adjuststack(B);
    }
    return B->buffer;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019aad0);
#endif
#ifdef NON_MATCHING
// luaL_addlstring (Lua 5.0 lauxlib)
void luaL_addlstring(luaL_Buffer* B, const char* s, u32 l) {
    while (l--) {
        if (B->p >= B->buffer + LUAL_BUFFERSIZE) {
            FUN_0019aad0(B);
        }
        *B->p++ = *s++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019ab08);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_0019AB98);
#ifdef NON_MATCHING
void FUN_0019aba0(luaL_Buffer* B) {
    emptybuffer(B);
    lua_concat(B->L, B->lvl);
    B->lvl = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019aba0);
#endif
#ifdef NON_MATCHING
// luaL_addvalue (Lua 5.0 lauxlib)
void luaL_addvalue(luaL_Buffer* B) {
    void* L = B->L;
    u32 vl = FUN_00109cd0(L, -1);
    u32 buffree = static_cast<u32>(LUAL_BUFFERSIZE - (B->p - B->buffer));
    if (vl <= buffree) {
        MemCpy(B->p, lua_tostring(L, -1), vl);
        B->p += vl;
        lua_settop(L, -2);
    } else {
        if (emptybuffer(B)) {
            lua_insert(L, -2);
        }
        B->lvl++;
        adjuststack(B);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019abd8);
#endif
#ifdef NON_MATCHING
// luaL_buffinit
void FUN_0019aca8(void* L, luaL_Buffer* B) {
    B->L = L;
    B->p = B->buffer;
    B->lvl = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019aca8);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_0019ACC0);
#ifdef NON_MATCHING
// errfile (Lua 5.0 lauxlib)
s32 errfile(void* L, s32 fnameindex) {
    const char* filename = lua_tostring(L, fnameindex) + 1;
    lua_pushfstring(L, D_004A6C10, filename, FUN_00461c10(*FUN_0045cc80()));
    FUN_001097f0(L, fnameindex);
    return LUA_ERRFILE;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019ad28);
#endif
#ifdef NON_MATCHING
// luaL_loadfile (Lua 5.0 lauxlib)
s32 luaL_loadfile(void* L, const char* filename) {
    s32 fnameindex = lua_gettop(L) + 1;
    lua_pushfstring(L, D_004A6C28, filename);
    s32 stream = OpenStreamBuffer(filename, D_004A6C30, 1);
    if (stream != 0) {
        s8 c;
        ReadStreamBuffer(&c, 1, 1, stream);
        SeekStreamBuffer(stream, static_cast<u32>(-1), 1);
        if ((gCharTypeTable[c] & 8) == 0 && (gCharTypeTable[c] & 0x97) == 0) {
            CloseStreamBuffer(stream);
            stream = OpenStreamBuffer(filename, D_004A6C38, 1);
            if (stream == 0) {
                return errfile(L, fnameindex);
            }
        }
        const char* chunkname = lua_tostring(L, -1);
        s32 status = FUN_0010a700(L, func_0019ACC8, &stream, chunkname);
        s32 readstatus = FUN_0032cd08(stream);
        CloseStreamBuffer(stream);
        if (readstatus == 0) {
            FUN_001097f0(L, fnameindex);
            return status;
        }
        lua_settop(L, fnameindex);
    }
    return errfile(L, fnameindex);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019ada8);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_0019AF00);
#ifdef NON_MATCHING
// luaL_loadbuffer (Lua 5.0 lauxlib)
s32 luaL_loadbuffer(void* L, const char* buff, u32 size, const char* chunkname) {
    struct {
        const char* buff;
        u32 size;
    } readerData;
    readerData.buff = buff;
    readerData.size = size;
    return FUN_0010a700(L, func_0019AF00, &readerData, chunkname);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019af28);
#endif
#ifdef NON_MATCHING
// callalert (Lua 5.0 lauxlib compatibility helper)
void callalert(void* L, s32 status) {
    if (status != 0) {
        lua_pushstring(L, D_004A6C40);
        lua_gettable(L, LUA_GLOBALSINDEX);
        if (lua_type(L, -1) == LUA_TFUNCTION) {
            lua_insert(L, -2);
            lua_call(L, 1, 0);
        } else {
            FUN_0045e398(D_0048D36C[3], D_004A6C48, lua_tostring(L, -2));
            lua_settop(L, -3);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019af58);
#endif
#ifdef NON_MATCHING
s32 aux_do(void* L, s32 status) {
    if (status == 0) {
        status = FUN_0010a668(L, 0, -1, 0);
    }
    callalert(L, status);
    return status;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b018);
#endif
#ifdef NON_MATCHING
void FUN_0019b070(void* L, const char* buff, u32 size, const char* chunkname) {
    s32 status = luaL_loadbuffer(L, buff, size, chunkname);
    aux_do(L, status);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b070);
#endif
#ifdef NON_MATCHING
// luaL_dostring
void lua_dostring(void* L, const char* buff) {
    u32 size = StrLen(buff);
    FUN_0019b070(L, buff, size, buff);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b0a0);
#endif
#ifdef NON_MATCHING
void World2MatrixCleanup(void) {
    CMatrix_DeletingDtor(D_004E5B00, 2);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b0f0);
#endif
#ifdef NON_MATCHING
void Init2DRenderState(void) {
    RwRenderStateSet(2, 0);
    RwRenderStateSet(3, 1);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(5, 2);
    RwRenderStateSet(7, 2);
    RwRenderStateSet(10, 0);
    RwRenderStateSet(8, 5);
    RwRenderStateSet(9, 6);
    RwRenderStateSet(0xE, 0);
    RwRenderStateSet(0xB, 0);
    if (gTimeCycle != NULL) {
        u32 colour = (gTimeCycle->m_nCurrentBelowHorizonGreyBlue << 16) |
                     0xFF000000U |
                     (gTimeCycle->m_nCurrentBelowHorizonGreyGreen << 8) |
                     gTimeCycle->m_nCurrentBelowHorizonGreyRed;
        RwRenderStateSet(0xC, colour);
    }
    RwRenderStateSet(0xD, 1);
    if (D_004E5B30 == 0) {
        CMatrix_ResetOrientation(D_004E5B00);
        D_004E5B30 = 1;
        atexit(World2MatrixCleanup);
    }
    Timer2_SetTextureMatrix(D_004E5B00);
    FUN_00317ce8(GsState);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b118);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_0019B248);
#ifdef NON_MATCHING
u32 GetFirstAtomic(void* clump) {
    u32 result = 0;
    RpClumpForAllAtomics(static_cast<RpClump*>(clump), reinterpret_cast<RpAtomic* (*)(RpAtomic*, void*)>(func_0019B248), &result);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b258);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_0019B288);
#ifdef NON_MATCHING
RwObject* GetFirstObject(RwFrame* frame) {
    RwObject* result = NULL;
    RwFrameForAllObjects(frame, GetFirstObjectCallback, &result);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b298);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_0019B2C8);
#ifdef NON_MATCHING
RwTexture* GetFirstTexture(RwTexDictionary* texDict) {
    RwTexture* result = NULL;
    RwTexDictionaryForAllTextures(texDict, GetFirstTextureCallback, &result);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b2e8);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_0019B318);
#ifdef NON_MATCHING
bool IsClumpSkinned(RpClump* clump) {
    RpAtomic* atomic = reinterpret_cast<RpAtomic*>(GetFirstAtomic(clump));
    if (atomic == NULL) {
        return false;
    }
    return RpSkinGeometryGetSkin(atomic->m_pGeometry) != NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b320);
#endif
#ifdef NON_MATCHING
RpHAnimAnimation* HAnimAnimationCreateForHierarchy(RpHAnimHierarchy* hierarchy) {
    if (hierarchy == NULL) {
        return NULL;
    }
    s32 numFrames = hierarchy->numNodes;
    RpHAnimAnimation* animation = RpHAnimAnimationCreate(1, numFrames, 0, 0.0f);
    if (animation == NULL) {
        return NULL;
    }
    CVector zero;
    ZeroMemory(&zero, 0, sizeof(CVector));
    CQuaternion identity;
    identity.x = 0.0f;
    identity.y = 0.0f;
    identity.z = 0.0f;
    identity.w = 1.0f;
    RpHAnimStdKeyFrame* frame = animation->pFrames;
    for (s32 i = 0; i < numFrames; i++, frame++) {
        frame->prevFrame = NULL;
        frame->time = 0.0f;
        frame->q = identity;
        frame->t = zero;
    }
    return animation;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b358);
#endif
#ifdef NON_MATCHING
RpAtomic* GetAnimHierarchyCallback(RpAtomic* atomic, void* data) {
    *static_cast<RpHAnimHierarchy**>(data) = RpSkinAtomicGetHAnimHierarchy(atomic);
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b448);
#endif
#ifdef NON_MATCHING
RpHAnimHierarchy* GetAnimHierarchyFromSkinClump(RpClump* clump) {
    RpHAnimHierarchy* hierarchy = NULL;
    RpClumpForAllAtomics(clump, GetAnimHierarchyCallback, &hierarchy);
    return hierarchy;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b478);
#endif
#ifdef NON_MATCHING
RwFrame* GetAnimHierarchyFromClumpCB(RwFrame* frame, void* data) {
    RpHAnimHierarchy* hierarchy = RpHAnimFrameGetHierarchy(frame);
    if (hierarchy == NULL) {
        RwFrameForAllChildren(frame, GetAnimHierarchyFromClumpCB, data);
        return frame;
    }
    *static_cast<RpHAnimHierarchy**>(data) = hierarchy;
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b4a8);
#endif
#ifdef NON_MATCHING
RpHAnimHierarchy* GetAnimHierarchyFromClump(RpClump* clump) {
    RwFrame* frame = clump->m_pFrame;
    RpHAnimHierarchy* hierarchy = RpHAnimFrameGetHierarchy(frame);
    if (hierarchy == NULL) {
        RwFrameForAllChildren(frame, GetAnimHierarchyFromClumpCB, &hierarchy);
    }
    return hierarchy;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b500);
#endif
#ifdef NON_MATCHING
struct __attribute__((aligned(16))) World2PackedVec4 {
    f32 x, y, z, w;
};

void CopySkinToBoneMatrix(CMatrix* out, RpSkin* skin, s32 index) {
    World2PackedVec4* dst = reinterpret_cast<World2PackedVec4*>(out);
    World2PackedVec4* src = reinterpret_cast<World2PackedVec4*>(RpSkinGetSkinToBoneMatrices(skin)) + index * 4;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b550);
#endif
#ifdef NON_MATCHING
void GetInvertedSkinToBoneMatrix(CMatrix* out, RpSkin* skin, s32 index) {
    CMatrix matrix;
    CopySkinToBoneMatrix(&matrix, skin, index);
    RwMatrixInvert(out, &matrix);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b5b0);
#endif
#ifdef NON_MATCHING
// SkinGetBonePositionsToTable (RwHelper.cpp)
void SkinGetBonePositionsToTable(RpClump* clump, CVector* boneTable) {
    if (boneTable == NULL) {
        return;
    }
    RpAtomic* atomic = reinterpret_cast<RpAtomic*>(GetFirstAtomic(clump));
    RpSkin* skin = RpSkinGeometryGetSkin(atomic->m_pGeometry);
    RpHAnimHierarchy* hierarchy = GetAnimHierarchyFromSkinClump(clump);

    boneTable[0].x = 0.0f;
    boneTable[0].y = 0.0f;
    boneTable[0].z = 0.0f;

    s32 numBones = RpSkinGetNumBones(skin);
    s32 parent = 0;
    s32 sp = 0;
    s32 patchStack[32];
    for (s32 i = 1; i < numBones; i++) {
        CMatrix invMat;
        CMatrix parentMat;
        GetInvertedSkinToBoneMatrix(&invMat, skin, i);
        CopySkinToBoneMatrix(&parentMat, skin, parent);
        RwV3dTransformPoints(&boneTable[i], &invMat.pos, 1, &parentMat);

        u8 flags = hierarchy->pNodeInfo[i].flags;
        if ((flags & 2) != 0) {
            sp++;
            patchStack[sp] = parent;
        }
        parent = i;
        if ((flags & 1) != 0) {
            parent = patchStack[sp];
            sp--;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b5e8);
#endif
#ifdef NON_MATCHING
CVectorPad* ClipSegmentToArea(CVectorPad* out, const CVectorPad* start, const CVectorPad* end,
                              const f32* areaMin, const f32* areaMax) {
    f32 endX = end->x;
    f32 endY = end->y;
    f32 endZ = end->z;
    f32 endW = end->pad;
    f32 dx = endX - start->x;
    f32 dy = endY - start->y;
    f32 dz = endZ - start->z;
    f32 invLen = 1.0f / sqrtf_ps2(dx * dx + dy * dy + dz * dz);

    if (areaMax[1] < endY || endY < areaMin[1]) {
        f32 diff = (areaMax[1] < endY) ? (endY - areaMax[1]) : (endY - areaMin[1]);
        f32 t = 1.0f - ((diff / (dy * invLen)) * invLen);
        dx *= t;
        dy *= t;
        dz *= t;
        endX = start->x + dx;
        endY = start->y + dy;
        endZ = start->z + dz;
    }
    if (areaMax[0] < endX || endX < areaMin[0]) {
        f32 diff = (areaMax[0] < endX) ? (endX - areaMax[0]) : (endX - areaMin[0]);
        f32 t = 1.0f - ((diff / (dx * invLen)) * invLen);
        dx *= t;
        dy *= t;
        dz *= t;
        endX = start->x + dx;
        endY = start->y + dy;
        endZ = start->z + dz;
    }

    out->x = endX;
    out->y = endY;
    out->z = endZ;
    out->pad = endW;
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b718);
#endif
#ifdef NON_MATCHING
s32 TestLineIntersection(f32 radius, f32 maxT, const CVectorPad* originA, const CVectorPad* dirA,
                         const CVectorPad* originB, const CVectorPad* dirB, s32 twoD,
                         f32* outT, CVectorPad* outPos) {
    f32 dxVel = dirB->x - dirA->x;
    f32 dyVel = dirB->y - dirA->y;
    f32 dxPos = originA->x - originB->x;
    f32 dyPos = originA->y - originB->y;
    f32 radiusSq = radius * radius;

    if (dxVel != 0.0f) {
        f32 t = dxPos / dxVel;
        if (t < 0.0f) {
            return 0;
        }
        if (maxT < t) {
            return 0;
        }
        f32 ax = originA->x + t * dirA->x;
        f32 ay = originA->y + t * dirA->y;
        f32 az = originA->z + t * dirA->z;
        f32 bx = originB->x + t * dirB->x;
        f32 by = originB->y + t * dirB->y;
        f32 bz = originB->z + t * dirB->z;
        f32 diffX = ax - bx;
        f32 diffY = ay - by;
        f32 diffZ = az - bz;
        if (twoD == 0) {
            outPos->x = bx;
            outPos->y = by;
            outPos->z = bz;
            outPos->pad = 0.0f;
            if (diffX * diffX + diffY * diffY + diffZ * diffZ < radiusSq) {
                *outT = t;
                return 1;
            }
        } else {
            if (diffX * diffX + diffY * diffY < radiusSq) {
                outPos->z = 0.0f;
                outPos->x = bx;
                outPos->y = by;
                *outT = t;
                return 1;
            }
        }
    }

    if (dyVel == 0.0f) {
        return 0;
    }
    f32 t = dyPos / dyVel;
    if (t < 0.0f) {
        return 0;
    }
    if (maxT < t) {
        return 0;
    }
    f32 ax = originA->x + t * dirA->x;
    f32 ay = originA->y + t * dirA->y;
    f32 az = originA->z + t * dirA->z;
    f32 bx = originB->x + t * dirB->x;
    f32 by = originB->y + t * dirB->y;
    f32 bz = originB->z + t * dirB->z;
    f32 diffX = ax - bx;
    f32 diffY = ay - by;
    f32 diffZ = az - bz;
    if (twoD == 0) {
        outPos->x = bx;
        outPos->y = by;
        outPos->z = bz;
        outPos->pad = 0.0f;
        if (diffX * diffX + diffY * diffY + diffZ * diffZ < radiusSq) {
            *outT = t;
            return 1;
        }
    } else {
        if (diffX * diffX + diffY * diffY < radiusSq) {
            outPos->z = 0.0f;
            outPos->x = bx;
            outPos->y = by;
            *outT = t;
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b920);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 BuildMeshDrawPackets(CWorld2MeshDrawDesc* desc, u32 count, u32 mask, CWorld2SlotLayout* layout) {
    s32 packetCount = 0;
    if (count != 0) {
        u32 start = 0;
        do {
            u32 next = start + layout->m_nStride;
            u32 newStart = count;
            if (next < count) {
                newStart = next - 2;
            }
            start = newStart;
            packetCount++;
        } while (start != count);
    }

    u32 hasColor = mask & 1;
    u32 hasTexCoord = mask & 4;
    s32 chunksPerPacket = 3;
    for (u32 bits = mask; bits != 0; bits >>= 1) {
        chunksPerPacket += static_cast<s32>(bits & 1);
    }
    if (hasColor != 0) {
        chunksPerPacket += 3;
    }
    if (hasTexCoord != 0) {
        chunksPerPacket += 3;
    }

    void* packetBuffer = OperatorNewArray(chunksPerPacket * packetCount * 0x10);
    void* arrayMemory = AllocMemory(0x0C);
    CGenericArray* array = FUN_0019c180(reinterpret_cast<CGenericArray*>(arrayMemory),
                                       packetCount, packetBuffer);

    if (count != 0) {
        CWorld2DrawChunk* packetCursor = reinterpret_cast<CWorld2DrawChunk*>(packetBuffer);
        u32 start = 0;
        s32 packetIndex = 0;
        do {
            u32 stride = layout->m_nStride;
            u32 len;
            u32 next;
            if (start + stride < count) {
                len = stride;
                next = start + stride - 2;
            } else {
                len = count - start;
                next = count;
            }

            CWorld2DrawChunk* packet = packetCursor;
            array->items[packetIndex++] = packet;

            // Header: vertex stream setup.
            packet->m_nWord0 = 0x10000001;
            packet->m_nWord1 = 0;
            packet->m_nWord2 = 0x10000000;
            packet->m_nWord3 = (layout->m_nFormat10 - 1) | 0x6C010000;
            packet++;

            packet->m_nWord0 = 0;
            packet->m_nWord1 = 0;
            packet->m_nWord2 = len;
            packet->m_nWord3 = len | 0x8000;
            packet++;

            if (hasColor != 0) {
                packet->m_nWord0 = 0x30000000;
                packet->m_nWord1 = 0;
                packet->m_nWord2 = 0x20000000;
                packet->m_nWord3 = 0x40404040;
                packet++;

                packet->m_nWord0 = 0x10000001;
                packet->m_nWord1 = 0;
                packet->m_nWord2 = 0;
                packet->m_nWord3 = 0x30000000;
                packet++;

                union {
                    f32 f[4];
                    u32 u[4];
                } transform;
                FUN_0039cd88(0.0f, 0.0f, 0.0f, 0.0f, transform.f);
                packet->m_nWord0 = transform.u[0];
                packet->m_nWord1 = transform.u[1];
                packet->m_nWord2 = transform.u[2];
                packet->m_nWord3 = transform.u[3];
                packet++;

                packet->m_nWord0 = len | 0x30000000;
                packet->m_nWord1 = reinterpret_cast<u32>(desc->m_pPosition + start * sizeof(CVectorPad));
                packet->m_nWord2 = 0;
                packet->m_nWord3 = (len << 16) | layout->m_nFormat10 | 0x7C000000;
                packet++;
            }

            if ((mask & 2) != 0) {
                packet->m_nWord0 = len | 0x30000000;
                packet->m_nWord1 = reinterpret_cast<u32>(desc->m_pAltCoord + start * sizeof(CVectorPad));
                packet->m_nWord2 = 0;
                packet->m_nWord3 = (len << 16) | layout->m_nFormat14 | 0x6C000000;
                packet++;
            }

            if (hasTexCoord != 0) {
                packet->m_nWord0 = 0x30000000;
                packet->m_nWord1 = 0;
                packet->m_nWord2 = 0x20000000;
                packet->m_nWord3 = 0x50505050;
                packet++;

                packet->m_nWord0 = 0x10000001;
                packet->m_nWord1 = 0;
                packet->m_nWord2 = 0;
                packet->m_nWord3 = 0x30000000;
                packet++;

                union {
                    f32 f[4];
                    u32 u[4];
                } transform;
                FUN_0039cd88(0.0f, 0.0f, 1.0f, 0.0f, transform.f);
                packet->m_nWord0 = transform.u[0];
                packet->m_nWord1 = transform.u[1];
                packet->m_nWord2 = transform.u[2];
                packet->m_nWord3 = transform.u[3];
                packet++;

                packet->m_nWord0 = len | 0x30000000;
                packet->m_nWord1 = reinterpret_cast<u32>(desc->m_pTexCoord + start * sizeof(CVectorPad));
                packet->m_nWord2 = 0;
                packet->m_nWord3 = (len << 16) | layout->m_nFormat18 | 0x7C000000;
                packet++;
            }

            if ((mask & 8) != 0) {
                packet->m_nWord0 = len | 0x30000000;
                packet->m_nWord1 = reinterpret_cast<u32>(desc->m_pUnk08 + start * sizeof(CVectorPad));
                packet->m_nWord2 = 0;
                packet->m_nWord3 = (len << 16) | layout->m_nFormat1C | 0x6C000000;
                packet++;
            }

            if ((mask & 0x10) != 0) {
                packet->m_nWord0 = len | 0x30000000;
                packet->m_nWord1 = reinterpret_cast<u32>(desc->m_pUnk10 + start * sizeof(CVectorPad));
                packet->m_nWord2 = 0;
                packet->m_nWord3 = (len << 16) | layout->m_nFormat20 | 0x6C000000;
                packet++;
            }

            if ((mask & 0x20) != 0) {
                packet->m_nWord0 = len | 0x30000000;
                packet->m_nWord1 = reinterpret_cast<u32>(desc->m_pUnk14 + start * sizeof(CVectorPad));
                packet->m_nWord2 = 0;
                packet->m_nWord3 = (len << 16) | layout->m_nFormat24 | 0x6C000000;
                packet++;
            }

            packet->m_nWord0 = 0x60000000;
            packet->m_nWord1 = 0;
            packet->m_nWord2 = 0;
            packet->m_nWord3 = 0;
            packet++;

            packetCursor = packet;
            start = next;
        } while (start != count);
    }

    return reinterpret_cast<s32>(array);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019bd10);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_0019C178);
#ifdef NON_MATCHING
// CGenericArray constructor helper
CGenericArray* FUN_0019c180(CGenericArray* array, s32 count, void* extra) {
    array->count = count;
    array->items = (void**)OperatorNewArray(count * 4);
    array->extra = extra;
    return array;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c180);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c1c8);
#ifdef NON_MATCHING
void* FUN_0019c1d0(void* array, s32 index) {
    return ((CGenericArray*)array)->items[index];
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c1d0);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_0019C1E8);
#ifdef NON_MATCHING
CBoat* CBoat::Construct(s32 modelIndex, u8 createdBy) {
    FUN_003e5ff8(this, createdBy);
    m_vtable = &D_0048FCD8;
    ZeroMemory(&m_boom, 0, sizeof(m_boom));
    InitHeliDoorData(&m_nUnk460);

    CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(modelIndex));
    m_vehType = (modelIndex == 0xE9) ? 2 : 1;
    m_nUnk444 = 0;
    m_nUnk358 = 1;
    m_bUnk448 = 0;
    m_nUnk47C = 0;
    m_nUnk480 = 0;
    m_nUnk484 = 0;
    m_fMovingRotation = 0.0f;
    m_fMovingSpeed = 0.0f;
    m_fSkimmerThingTimer = 0.0f;
    m_nPoliceShoutTimer = m_snTimeInMilliseconds;
    m_vecUnk450.x = 0.0f;
    m_vecUnk450.y = 0.0f;
    m_vecUnk450.z = 0.0f;
    m_vecUnk450.pad = 0.0f;
    m_nUnk460 = 3;

    SetModelIndex(static_cast<u32>(modelIndex));

    m_pHandlingData = mi->m_pHandlingData;
    m_pFlyingHandlingData = mi->m_pFlyingHandlingData;
    m_pHandling168 = mi->m_pHandling168;
    pBoatHandling = reinterpret_cast<tBoatHandlingData*>(mi->m_pBoatHandlingData);
    FUN_003f3398(this);
    FUN_003f3790(this);

    tHandlingData* handling = reinterpret_cast<tHandlingData*>(m_pHandlingData);
    m_fMass = handling->m_fMass;
    m_fTurnMass = handling->m_fTurnMass * 0.5f;
    m_vecTurnSpeedAvg = handling->m_vecCentreOfMass;
    f32 drag = handling->m_fDragMult;
    if (0.01f < drag) {
        m_fAirResistance = drag * 0.0005f;
    } else {
        m_fAirResistance = drag;
    }
    m_fElasticity = 0.1f;

    m_nBoatFlags = 0x07;
    m_bUnk425 = 0;
    m_fSteerAngle = 0.0f;
    m_fGasPedal = 0.0f;
    m_fBrakePedal = 0.0f;
    m_nUnk428 = 0;
    m_nUnk434 = 0;
    m_fDamage = 0.0f;
    m_pSetOnFireEntity = NULL;
    m_nPhysicalFlags |= 0x0400010000000000ULL;
    m_fPercentSubmerged = handling->m_fBuoyancy;
    m_fPrevVolumeUnderWater = 7.0f;
    m_fOrientation = -9999.99f;
    m_fVolumeUnderWater = 7.0f;

    u16* wakeData = reinterpret_cast<u16*>(AllocMemory(0x184));
    wakeData[0] = 0;
    m_pUnk2CC = wakeData;
    m_nAmmoInClip = 0x14;

    if (m_nModelIndex == 0xF8) {
        m_boom.Init(-0.31415927f, 0.31415927f, 0, 2);
    } else {
        m_boom.Init(-0.62831855f, 0.62831855f, 0, 2);
    }

    m_pUnk170 = FUN_001778a8(AllocMemory(0x760));
    m_pUnk174 = FUN_001778a8(AllocMemory(0x760));
    m_nUnk44C = 0;
    if (m_nModelIndex == 0xDB) {
        m_nFlags268 |= 0x1000000ULL;
    }
    return this;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c200);
#endif
#ifdef NON_MATCHING
void CBoat_Destruct(CBoat* self, s32 flags) {
    self->m_vtable = &D_0048FCD8;
    DestroyHeliDoorData(&self->m_nUnk460, 2);
    FUN_003e66f8(self, 0);
    if (flags & 1) {
        CVehicle_DeleteFromPool(self);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c548);
#endif
#ifdef NON_MATCHING
void CBoat::SetModelIndex(u32 modelIndex) {
    FUN_003e6998(this, modelIndex);
    SetupModelNodes();
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c5b0);
#endif
#ifdef NON_MATCHING
void CBoat::SetupModelNodes() {
    for (s32 i = 10; i >= 0; i--) {
        m_aBoatNodes[i] = NULL;
    }
    CClumpModelInfo_FillFrameArray(m_pRwObject, m_aBoatNodes);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c5e0);
#endif
#ifdef NON_MATCHING
void CBoat::GetComponentWorldPosition(s32 component, CVector4* pos) {
    CMatrix* nodeMatrix = static_cast<CMatrix*>(RwFrameGetLTM(m_aBoatNodes[component]));
    CVectorPad* nodePos = &nodeMatrix->pos;
    CVector4 position;
    position.x = nodePos->x;
    position.y = nodePos->y;
    position.z = nodePos->z;
    *pos = position;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c628);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_0019C688);

/* CBoat & Lights & Unicode */
#ifdef NON_MATCHING
struct CBoatMatrixAttached : public CMatrix {
    CMatrix* m_pMatrix;         // 0x40
    void* m_pEntry;             // 0x44
    u64 m_bOwnsMatrix : 1;      // 0x48 bit 0
    u64 m_nFlagsRest : 63;

    inline CBoatMatrixAttached() {
        m_pMatrix = NULL;
        m_bOwnsMatrix = 0;
    }

    inline ~CBoatMatrixAttached() {
        if (m_bOwnsMatrix && m_pMatrix != NULL) {
            DestroyRwMatrix(m_pMatrix);
        }
    }

    inline void CopyFromMatrix(const CMatrix& rhs) {
        right.x = rhs.right.x; right.y = rhs.right.y; right.z = rhs.right.z;
        up.x = rhs.up.x;       up.y = rhs.up.y;       up.z = rhs.up.z;
        at.x = rhs.at.x;       at.y = rhs.at.y;       at.z = rhs.at.z;
        pos.x = rhs.pos.x;     pos.y = rhs.pos.y;     pos.z = rhs.pos.z;
    }

    inline void Attach(CMatrix* mat, bool owner = false) {
        if (m_pMatrix != NULL && m_bOwnsMatrix) {
            DestroyRwMatrix(m_pMatrix);
        }
        m_pMatrix = mat;
        m_bOwnsMatrix = owner;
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

    inline const CVectorPad& GetForward() const { return up; }
};

// Logic-verified against SLUS_215.90 (CBoat::PreRender)
void CBoat::PreRender() {
    CVehicle_PreRenderNoOp(this);
    CBoatMatrixAttached matrix;
    const s16 modelIndex = m_nModelIndex;

    if (modelIndex == 0x116) { // MI_SKIMMER
        m_fMovingRotation += m_fMovingSpeed * ms_fTimeStep;
        m_fMovingRotation = fmodf(m_fMovingRotation, 6.2831855f);

        f32 alphaScale = (m_fMovingSpeed + m_fMovingSpeed) * 2.546479f;
        if (alphaScale > 1.0f) {
            alphaScale = 1.0f;
        }
        s32 alpha = static_cast<s32>((1.0f - alphaScale) * 255.0f);

        if (m_nEntityStatus == STATUS_PLAYER || m_nEntityStatus == STATUS_PLAYER_REMOTE) {
            if (m_aBoatNodes[BOAT_RUDDER] != NULL) {
                f32 rudderSine = GameSin(m_fSteerAngle) * 0.38397247f;
                matrix.Attach(&m_aBoatNodes[BOAT_RUDDER]->modelling);
                CVectorPad pos = matrix.GetPosition();
                matrix.SetRotate(0.0f, 0.0f, -m_fSteerAngle);
                matrix.Rotate(0.0f, rudderSine, 0.0f);
                matrix.Translate(pos);
                matrix.UpdateRW();
            }
            if (m_aBoatNodes[BOAT_FLAP_LEFT] != NULL) {
                matrix.Attach(&m_aBoatNodes[BOAT_FLAP_LEFT]->modelling);
                CVectorPad pos = matrix.GetPosition();
                matrix.SetRotateX(-m_fSteerAngle);
                matrix.Translate(pos);
                matrix.UpdateRW();
            }
            if (m_aBoatNodes[BOAT_FLAP_RIGHT] != NULL) {
                matrix.Attach(&m_aBoatNodes[BOAT_FLAP_RIGHT]->modelling);
                CVectorPad pos = matrix.GetPosition();
                matrix.SetRotateX(m_fSteerAngle);
                matrix.Translate(pos);
                matrix.UpdateRW();
            }
            if (m_aBoatNodes[BOAT_REARFLAP_LEFT] != NULL) {
                matrix.Attach(&m_aBoatNodes[BOAT_REARFLAP_LEFT]->modelling);
                CVectorPad pos = matrix.GetPosition();
                s32 steeringUpDown = CPad::GetPad(0)->GetSteeringUpDown();
                matrix.SetRotateX(static_cast<f32>(-steeringUpDown) * 0.0078125f);
                matrix.Translate(pos);
                matrix.UpdateRW();
            }
            if (m_aBoatNodes[BOAT_REARFLAP_RIGHT] != NULL) {
                matrix.Attach(&m_aBoatNodes[BOAT_REARFLAP_RIGHT]->modelling);
                CVectorPad pos = matrix.GetPosition();
                s32 steeringUpDown = CPad::GetPad(0)->GetSteeringUpDown();
                matrix.SetRotateX(static_cast<f32>(-steeringUpDown) * 0.0078125f);
                matrix.Translate(pos);
                matrix.UpdateRW();
            }
        }

        f32 dir = 1.0f;
        s32 solidIdx = 9;
        s32 blurIdx = 10;
        do {
            if (m_aBoatNodes[solidIdx] != NULL) {
                SetComponentRotation((dir + dir) * m_fMovingRotation, m_aBoatNodes[solidIdx], 1, 1);
                RwObject* atomic = NULL;
                RwFrameForAllObjects(m_aBoatNodes[solidIdx], GetFirstVisibleAtomicCallback, &atomic);
                if (atomic != NULL) {
                    CVehicle_SetAtomicFlagCB(this, atomic, alpha);
                }
            }
            if (m_aBoatNodes[blurIdx] != NULL) {
                SetComponentRotation(-dir * m_fMovingRotation, m_aBoatNodes[blurIdx], 1, 1);
                RwObject* atomic = NULL;
                RwFrameForAllObjects(m_aBoatNodes[blurIdx], GetFirstVisibleAtomicCallback, &atomic);
                if (atomic != NULL) {
                    s32 blurAlpha = 0x96 - alpha;
                    if (blurAlpha < 0) {
                        blurAlpha = 0;
                    }
                    CVehicle_SetAtomicFlagCB(this, atomic, blurAlpha);
                }
            }
            if (solidIdx == 12) {
                solidIdx = 14;
                dir = -1.0f;
                blurIdx = 15;
            } else {
                solidIdx = 0;
            }
        } while (solidIdx != 0);

        if (m_aBoatNodes[BOAT_MOVING] != NULL) {
            matrix.Attach(&m_aBoatNodes[BOAT_MOVING]->modelling);
            CVectorPad pos = matrix.GetPosition();
            matrix.SetRotateY(m_fMovingRotation);
            matrix.Translate(pos);
            matrix.UpdateRW();

            RwObject* atomic = NULL;
            RwFrameForAllObjects(m_aBoatNodes[BOAT_MOVING], BoatWingObjectCB, &atomic);
            if (atomic != NULL) {
                CVehicle_SetAtomicFlagCB(this, atomic, alpha);
            }
        }
        if (m_aBoatNodes[BOAT_WINDSCREEN] != NULL) {
            matrix.Attach(&m_aBoatNodes[BOAT_WINDSCREEN]->modelling);
            CVectorPad pos = matrix.GetPosition();
            matrix.SetRotateY(-m_fMovingRotation);
            matrix.Translate(pos);
            matrix.UpdateRW();

            RwObject* atomic = NULL;
            RwFrameForAllObjects(m_aBoatNodes[BOAT_WINDSCREEN], BoatWingObjectCB, &atomic);
            if (atomic != NULL) {
                s32 blurAlpha = 0x96 - alpha;
                if (blurAlpha < 0) {
                    blurAlpha = 0;
                }
                CVehicle_SetAtomicFlagCB(this, atomic, blurAlpha);
            }
        }
        CVehicle_UpdateVisualDamage(this, 3);
    } else if (modelIndex == static_cast<s16>(-0x3E5) || modelIndex == 0x115 || modelIndex == 0xF9 ||
               modelIndex == 0x101 || modelIndex == 0xE1 || modelIndex == 0xF8) {
        if (m_aBoatNodes[BOAT_RUDDER] != NULL) {
            matrix.Attach(&m_aBoatNodes[BOAT_RUDDER]->modelling);
            CVectorPad pos = matrix.GetPosition();
            matrix.SetRotateZ(-m_fSteerAngle);
            matrix.Translate(pos);
            matrix.UpdateRW();
        }
        if (m_aBoatNodes[BOAT_REARFLAP_LEFT] != NULL) {
            matrix.Attach(&m_aBoatNodes[BOAT_REARFLAP_LEFT]->modelling);
            CVectorPad pos = matrix.GetPosition();
            matrix.SetRotateZ(-m_fSteerAngle);
            matrix.Translate(pos);
            matrix.UpdateRW();
        }
        if (m_aBoatNodes[BOAT_REARFLAP_RIGHT] != NULL) {
            matrix.Attach(&m_aBoatNodes[BOAT_REARFLAP_RIGHT]->modelling);
            CVectorPad pos = matrix.GetPosition();
            matrix.SetRotateZ(-m_fSteerAngle);
            matrix.Translate(pos);
            matrix.UpdateRW();
        }
    }

    if (modelIndex == 0xF9 || modelIndex == 0xF8) { // MI_RIO / MI_MARQUIS
        if (m_aBoatNodes[BOAT_FLAP_LEFT] != NULL) {
            f32 axes[3];
            ZeroMemory(axes, 0, 0xC);
            FUN_002f40b0(&m_boom, this);
            axes[m_boom.m_nAxis] = m_boom.m_fAngle;

            matrix.Attach(&m_aBoatNodes[BOAT_FLAP_LEFT]->modelling);
            CVectorPad pos = matrix.GetPosition();
            matrix.SetRotate(axes[0], axes[1], axes[2]);
            matrix.Translate(pos);
            matrix.UpdateRW();
        }
    }

    if (modelIndex == 0xF9) { // MI_RIO
        if (m_aBoatNodes[BOAT_FLAP_RIGHT] != NULL) {
            matrix.Attach(&m_aBoatNodes[BOAT_FLAP_RIGHT]->modelling);
            CVectorPad pos = matrix.GetPosition();
            f32 flapHeading = matrix.GetForward().Heading();
            f32 boatHeading = GetForward().Heading();
            f32 rot = -0.7853982f - (flapHeading + boatHeading);
            NormaliseAngle(rot);
            if (rot > 1.5707964f) {
                rot = 3.1415927f - rot;
            } else if (rot < -1.5707964f) {
                rot = -3.1415927f - rot;
            }
            if (rot > 1.0995574f) {
                rot = 1.0995574f;
            } else if (rot < -1.0995574f) {
                rot = -1.0995574f;
            }

            m_fMovingSpeed += (Wind * 0.008f + 0.002f) * rot;
            f32 speed = m_fMovingSpeed;
            f32 speedDecay = PowF(0.9985f, ms_fTimeStep);
            f32 speedDenom = speed * 500.0f;
            speedDenom = speed * speedDenom + 1.0f;
            m_fMovingSpeed = speed * (speedDecay * (1.0f / speedDenom));

            f32 angle = flapHeading + m_fMovingSpeed * ms_fTimeStep;
            matrix.SetRotateZ(angle);
            matrix.Translate(pos);
            matrix.UpdateRW();
        }
        if (m_aBoatNodes[BOAT_MOVING] != NULL) {
            matrix.Attach(&m_aBoatNodes[BOAT_MOVING]->modelling);
            CVectorPad pos = matrix.GetPosition();
            matrix.SetRotateY(m_fMovingRotation);
            matrix.Translate(pos);
            matrix.UpdateRW();

            CVectorPad wind(0.707f, 0.707f, 0.0f);
            wind *= (Wind + 0.15f) * 0.4f;
            CVectorPad move = m_vecFrictionMoveSpeed + wind;
            m_fMovingRotation += move.Magnitude() * ms_fTimeStep;
        }
    } else if (modelIndex == 0xDB || modelIndex == 0xD6) {
        if (m_aBoatNodes[BOAT_MOVING] != NULL) {
            matrix.Attach(&m_aBoatNodes[BOAT_MOVING]->modelling);
            CVectorPad pos = matrix.GetPosition();
            matrix.SetRotateZ(m_fMovingRotation);
            matrix.Translate(pos);
            matrix.UpdateRW();

            if (D_0048A154 != 0) {
                RpAtomic* atomic = reinterpret_cast<RpAtomic*>(GetFirstObject(m_aBoatNodes[BOAT_MOVING]));
                void (*renderFn)(RpAtomic*) = atomic->m_pRenderCallback;
                if (renderFn == NULL || renderFn == (void (*)(RpAtomic*))0xAAAAAAAA) {
                    AtomicDefaultRenderCallBack(atomic);
                } else {
                    renderFn(atomic);
                }
            }
        }
        m_fMovingRotation += ms_fTimeStep * 0.02f;
    }

    if (m_vehType == 2 && m_aBoatNodes[BOAT_MOVING] != NULL) {
        matrix.Attach(&m_aBoatNodes[BOAT_MOVING]->modelling);
        CVectorPad pos = matrix.GetPosition();
        f32 angle = m_vecMoveSpeed.z * D_00486498;
        if (angle < -D_0048649C) {
            angle = -D_0048649C;
        } else if (angle > D_0048649C) {
            angle = D_0048649C;
        }
        matrix.SetRotateY(angle);
        matrix.Translate(pos);
        matrix.UpdateRW();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c690);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CBoat::Render)
void CBoat::Render() {
    extern s32 bWheelsOnlyCheat __asm__("D_0048A154");
    u32 modelInfo = (m_nModelIndex < ms_numModelInfos) ? ms_modelInfoPtrs[m_nModelIndex] : 0;
    SetVehicleColour(modelInfo, m_aColIndices1, m_aColIndices2);
    m_nSetPieceExtendedRangeTime = static_cast<u32>(m_snTimeInMilliseconds) + 3000;
    if (bWheelsOnlyCheat == 0) {
        CEntity_Render(this);
    }
}
#else
void FUN_0019ecc8(void* boat) {
    u8* p = (u8*)boat;
    s16 modelIdx = *(s16*)(p + 0x56);
    u32 mi = (modelIdx < ms_numModelInfos) ? ms_modelInfoPtrs[modelIdx] : 0;
    SetVehicleColour(mi, p + 0x224, p + 0x228);
    *(s32*)(p + 0x288) = (s32)m_snTimeInMilliseconds + 3000;
    if (D_0048A154 == 0) {
        CEntity_Render(boat);
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CBoat::RenderWaterOutPolys)
void CBoat::RenderWaterOutPolys() {
    extern s32 bWheelsOnlyCheat __asm__("D_0048A154");

    if (m_nEntityStatus == STATUS_WRECKED) {
        return;
    }

    const s16 modelIndex = m_nModelIndex;
    if (modelIndex == 0x116 || modelIndex == 0xE9) {
        return;
    }

    KeepWaterOutIndices[0] = 0;
    KeepWaterOutIndices[1] = 2;
    KeepWaterOutIndices[2] = 1;
    KeepWaterOutIndices[3] = 1;
    KeepWaterOutIndices[4] = 2;
    KeepWaterOutIndices[5] = 3;

    for (s32 i = 0; i < 4; i++) {
        KeepWaterOutVertices[i].color = 0x00FFFFFF;
    }

    switch (modelIndex) {
    case 0xF7:
        KeepWaterOutVertices[0].x = -0.8f;
        KeepWaterOutVertices[0].y = 1.5f;
        KeepWaterOutVertices[0].z = 0.8f;
        KeepWaterOutVertices[1].x = 0.8f;
        KeepWaterOutVertices[1].y = 1.5f;
        KeepWaterOutVertices[1].z = 0.8f;
        KeepWaterOutVertices[2].x = -1.0f;
        KeepWaterOutVertices[2].y = -1.367f;
        KeepWaterOutVertices[2].z = 0.65f;
        KeepWaterOutVertices[3].x = 1.0f;
        KeepWaterOutVertices[3].y = -1.367f;
        KeepWaterOutVertices[3].z = 0.65f;
        break;

    case 0xD6:
        KeepWaterOutVertices[0].x = -1.66f;
        KeepWaterOutVertices[0].y = -4.48f;
        KeepWaterOutVertices[0].z = 0.83f;
        KeepWaterOutVertices[1].x = 1.66f;
        KeepWaterOutVertices[1].y = -4.48f;
        KeepWaterOutVertices[1].z = 0.83f;
        KeepWaterOutVertices[2].x = -1.9f;
        KeepWaterOutVertices[2].y = 2.83f;
        KeepWaterOutVertices[2].z = 1.0f;
        KeepWaterOutVertices[3].x = 1.9f;
        KeepWaterOutVertices[3].y = 2.83f;
        KeepWaterOutVertices[3].z = 1.0f;
        break;

    case -997:
        KeepWaterOutVertices[0].x = -0.797f;
        KeepWaterOutVertices[0].y = 1.641f;
        KeepWaterOutVertices[0].z = 0.573f;
        KeepWaterOutVertices[1].x = 0.797f;
        KeepWaterOutVertices[1].y = 1.641f;
        KeepWaterOutVertices[1].z = 0.573f;
        KeepWaterOutVertices[2].x = -0.865f;
        KeepWaterOutVertices[2].y = -1.444f;
        KeepWaterOutVertices[2].z = 0.509f;
        KeepWaterOutVertices[3].x = 0.865f;
        KeepWaterOutVertices[3].y = -1.444f;
        KeepWaterOutVertices[3].z = 0.509f;
        break;

    case 0xB9:
        KeepWaterOutVertices[0].x = -1.222f;
        KeepWaterOutVertices[0].y = 3.7f;
        KeepWaterOutVertices[0].z = 1.0f;
        KeepWaterOutVertices[1].x = 1.222f;
        KeepWaterOutVertices[1].y = 3.7f;
        KeepWaterOutVertices[1].z = 1.0f;
        KeepWaterOutVertices[2].x = -1.2f;
        KeepWaterOutVertices[2].y = -1.3f;
        KeepWaterOutVertices[2].z = 1.0f;
        KeepWaterOutVertices[3].x = 1.2f;
        KeepWaterOutVertices[3].y = -1.3f;
        KeepWaterOutVertices[3].z = 1.0f;
        break;

    case 0xDB:
        KeepWaterOutVertices[0].x = -1.45f;
        KeepWaterOutVertices[0].y = 1.9f;
        KeepWaterOutVertices[0].z = 0.96f;
        KeepWaterOutVertices[1].x = 1.45f;
        KeepWaterOutVertices[1].y = 1.9f;
        KeepWaterOutVertices[1].z = 0.96f;
        KeepWaterOutVertices[2].x = -1.45f;
        KeepWaterOutVertices[2].y = -3.75f;
        KeepWaterOutVertices[2].z = 0.96f;
        KeepWaterOutVertices[3].x = 1.45f;
        KeepWaterOutVertices[3].y = -3.75f;
        KeepWaterOutVertices[3].z = 0.96f;
        break;

    case 0xD7:
        KeepWaterOutVertices[0].x = -1.0f;
        KeepWaterOutVertices[0].y = 3.5f;
        KeepWaterOutVertices[0].z = 1.0f;
        KeepWaterOutVertices[1].x = 1.0f;
        KeepWaterOutVertices[1].y = 3.5f;
        KeepWaterOutVertices[1].z = 1.0f;
        KeepWaterOutVertices[2].x = -1.24f;
        KeepWaterOutVertices[2].y = -1.367f;
        KeepWaterOutVertices[2].z = 1.0f;
        KeepWaterOutVertices[3].x = 1.24f;
        KeepWaterOutVertices[3].y = -1.367f;
        KeepWaterOutVertices[3].z = 1.0f;
        break;

    case 0xE1:
        KeepWaterOutVertices[0].x = -1.4f;
        KeepWaterOutVertices[0].y = -5.7f;
        KeepWaterOutVertices[0].z = 0.6f;
        KeepWaterOutVertices[1].x = 1.4f;
        KeepWaterOutVertices[1].y = -5.7f;
        KeepWaterOutVertices[1].z = 0.6f;
        KeepWaterOutVertices[2].x = -1.7f;
        KeepWaterOutVertices[2].y = 1.0f;
        KeepWaterOutVertices[2].z = 0.6f;
        KeepWaterOutVertices[3].x = 1.7f;
        KeepWaterOutVertices[3].y = 1.0f;
        KeepWaterOutVertices[3].z = 0.6f;
        break;

    case 0x101:
        KeepWaterOutVertices[0].x = -1.2f;
        KeepWaterOutVertices[0].y = 1.0f;
        KeepWaterOutVertices[0].z = 1.6f;
        KeepWaterOutVertices[1].x = 1.2f;
        KeepWaterOutVertices[1].y = 1.0f;
        KeepWaterOutVertices[1].z = 1.6f;
        KeepWaterOutVertices[2].x = -1.24f;
        KeepWaterOutVertices[2].y = -2.5f;
        KeepWaterOutVertices[2].z = 1.2f;
        KeepWaterOutVertices[3].x = 1.24f;
        KeepWaterOutVertices[3].y = -2.5f;
        KeepWaterOutVertices[3].z = 1.2f;
        break;

    case 0xF8:
        KeepWaterOutVertices[0].x = -1.246f;
        KeepWaterOutVertices[0].y = -1.373f;
        KeepWaterOutVertices[0].z = 0.787f;
        KeepWaterOutVertices[1].x = 1.246f;
        KeepWaterOutVertices[1].y = -1.373f;
        KeepWaterOutVertices[1].z = 0.787f;
        KeepWaterOutVertices[2].x = -1.023f;
        KeepWaterOutVertices[2].y = -5.322f;
        KeepWaterOutVertices[2].z = 0.787f;
        KeepWaterOutVertices[3].x = 1.023f;
        KeepWaterOutVertices[3].y = -5.322f;
        KeepWaterOutVertices[3].z = 0.787f;
        break;

    case 0xF9:
        KeepWaterOutVertices[0].x = -1.3f;
        KeepWaterOutVertices[0].y = -1.016f;
        KeepWaterOutVertices[0].z = 0.51f;
        KeepWaterOutVertices[1].x = 1.3f;
        KeepWaterOutVertices[1].y = -1.016f;
        KeepWaterOutVertices[1].z = 0.51f;
        KeepWaterOutVertices[2].x = -1.3f;
        KeepWaterOutVertices[2].y = -2.832f;
        KeepWaterOutVertices[2].z = 0.51f;
        KeepWaterOutVertices[3].x = 1.3f;
        KeepWaterOutVertices[3].y = -2.832f;
        KeepWaterOutVertices[3].z = 0.51f;
        break;

    case 0xFA:
        KeepWaterOutVertices[0].x = -1.886f;
        KeepWaterOutVertices[0].y = -2.347f;
        KeepWaterOutVertices[0].z = -0.3f;
        KeepWaterOutVertices[1].x = 1.886f;
        KeepWaterOutVertices[1].y = -2.347f;
        KeepWaterOutVertices[1].z = -0.3f;
        KeepWaterOutVertices[2].x = -1.886f;
        KeepWaterOutVertices[2].y = -4.67f;
        KeepWaterOutVertices[2].z = -0.2f;
        KeepWaterOutVertices[3].x = 1.886f;
        KeepWaterOutVertices[3].y = -4.67f;
        KeepWaterOutVertices[3].z = -0.2f;
        break;

    case 0x102:
        KeepWaterOutVertices[0].x = -1.8f;
        KeepWaterOutVertices[0].y = 2.5f;
        KeepWaterOutVertices[0].z = 0.9f;
        KeepWaterOutVertices[1].x = 1.8f;
        KeepWaterOutVertices[1].y = 2.5f;
        KeepWaterOutVertices[1].z = 0.9f;
        KeepWaterOutVertices[2].x = -1.8f;
        KeepWaterOutVertices[2].y = -2.0f;
        KeepWaterOutVertices[2].z = 0.9f;
        KeepWaterOutVertices[3].x = 1.8f;
        KeepWaterOutVertices[3].y = -2.0f;
        KeepWaterOutVertices[3].z = 0.9f;
        break;

    case 0x108:
        KeepWaterOutVertices[0].x = -1.4f;
        KeepWaterOutVertices[0].y = 0.0f;
        KeepWaterOutVertices[0].z = 0.7f;
        KeepWaterOutVertices[1].x = 1.4f;
        KeepWaterOutVertices[1].y = 0.0f;
        KeepWaterOutVertices[1].z = 0.7f;
        KeepWaterOutVertices[2].x = -1.5f;
        KeepWaterOutVertices[2].y = -3.8f;
        KeepWaterOutVertices[2].z = 0.4f;
        KeepWaterOutVertices[3].x = 1.5f;
        KeepWaterOutVertices[3].y = -3.8f;
        KeepWaterOutVertices[3].z = 0.4f;
        break;

    case 0x115:
        KeepWaterOutVertices[0].x = -1.22f;
        KeepWaterOutVertices[0].y = -3.0f;
        KeepWaterOutVertices[0].z = 1.0f;
        KeepWaterOutVertices[1].x = 1.22f;
        KeepWaterOutVertices[1].y = -3.0f;
        KeepWaterOutVertices[1].z = 1.0f;
        KeepWaterOutVertices[2].x = -1.24f;
        KeepWaterOutVertices[2].y = 2.0f;
        KeepWaterOutVertices[2].z = 0.846f;
        KeepWaterOutVertices[3].x = 1.24f;
        KeepWaterOutVertices[3].y = 2.0f;
        KeepWaterOutVertices[3].z = 0.846f;
        break;

    default:
        return;
    }

    KeepWaterOutVertices[0].u = 0.0f;
    KeepWaterOutVertices[0].v = 0.0f;
    KeepWaterOutVertices[1].u = 1.0f;
    KeepWaterOutVertices[1].v = 0.0f;
    KeepWaterOutVertices[2].u = 0.0f;
    KeepWaterOutVertices[2].v = 1.0f;
    KeepWaterOutVertices[3].u = 1.0f;
    KeepWaterOutVertices[3].v = 1.0f;

    RwRenderStateSet(1, gpWaterRaster);
    RwRenderStateSet(0xB, 0);
    if (bWheelsOnlyCheat == 0 &&
        RwIm3DTransform(KeepWaterOutVertices, 4, (u32)m_pMatrix, 1) != 0) {
        RwIm3DRenderIndexedPrimitive(3, KeepWaterOutIndices, 6);
        RwIm3DEnd();
    }

    if (modelIndex == 0x115) {
        KeepWaterOutVertices[0].x = -1.087f;
        KeepWaterOutVertices[0].y = 0.831f;
        KeepWaterOutVertices[0].z = 0.381f;
        KeepWaterOutVertices[1].x = 1.087f;
        KeepWaterOutVertices[1].y = 0.831f;
        KeepWaterOutVertices[1].z = 0.381f;
        KeepWaterOutVertices[2].x = -1.097f;
        KeepWaterOutVertices[2].y = -2.977f;
        KeepWaterOutVertices[2].z = 0.381f;
        KeepWaterOutVertices[3].x = 1.097f;
        KeepWaterOutVertices[3].y = -2.977f;
        KeepWaterOutVertices[3].z = 0.381f;

        KeepWaterOutVertices[0].u = 0.0f;
        KeepWaterOutVertices[0].v = 0.0f;
        KeepWaterOutVertices[1].u = 1.0f;
        KeepWaterOutVertices[1].v = 0.0f;
        KeepWaterOutVertices[2].u = 0.0f;
        KeepWaterOutVertices[2].v = 1.0f;
        KeepWaterOutVertices[3].u = 1.0f;
        KeepWaterOutVertices[3].v = 1.0f;

        if (bWheelsOnlyCheat == 0 &&
            RwIm3DTransform(KeepWaterOutVertices, 4, (u32)m_pMatrix, 1) != 0) {
            RwIm3DRenderIndexedPrimitive(3, KeepWaterOutIndices, 6);
            RwIm3DEnd();
        }
    }

    RwRenderStateSet(0xB, 1);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019ed50);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CBoat::ProcessControlInputs)
void CBoat::ProcessControlInputs(u8 padNum) {
    CPad* pad = CPad::GetPad(static_cast<s32>(padNum));
    bool pedalsReset = false;

    if (pad->GetBrake() != 0) {
        pad = CPad::GetPad(static_cast<s32>(padNum));
        if (pad->GetAccelerate() != 0) {
            pad = CPad::GetPad(static_cast<s32>(padNum));
            if (pad->GetHandBrake() == 0) {
                m_fAccelerate = 0.0f;
                m_fBrake = 0.0f;
                pedalsReset = true;
            }
        }
    }

    if (!pedalsReset) {
        pad = CPad::GetPad(static_cast<s32>(padNum));
        if (pad->GetHandBrake() == 0) {
            f32 brake = static_cast<f32>(CPad::GetPad(static_cast<s32>(padNum))->GetBrake()) * 0.003921569f;
            f32 value = m_fBrake + (brake - m_fBrake) * 0.1f;
            if (value < 0.0f) {
                value = 0.0f;
            }
            if (value > 1.0f) {
                value = 1.0f;
            }
            m_fBrake = value;
        } else {
            m_fBrake = 0.0f;
        }

        if (m_fBrake < 0.05f) {
            m_fBrake = 0.0f;
            f32 accelerate = static_cast<f32>(CPad::GetPad(static_cast<s32>(padNum))->GetAccelerate()) * 0.003921569f;
            m_fAccelerate = accelerate;
        } else {
            m_fAccelerate = -m_fBrake * 0.3f;
        }
    }

    f32 steering = static_cast<f32>(CPad::GetPad(static_cast<s32>(padNum))->GetSteeringLeftRight());
    f32 newSteering = m_fSteeringLeftRight +
                      (-steering * 0.0078125f - m_fSteeringLeftRight) * 0.2f;
    if (newSteering < -1.0f) {
        newSteering = -1.0f;
    }
    if (newSteering > 1.0f) {
        newSteering = 1.0f;
    }
    m_fSteeringLeftRight = newSteering;

    if (m_vehType == 2) {
        f32 upDown = static_cast<f32>(CPad::GetPad(static_cast<s32>(padNum))->GetSteeringUpDown());
        f32 value = m_vecUnk450.x +
                    (-upDown * 0.0078125f - m_vecUnk450.x) * ms_fTimeStep * 0.2f;
        if (value < -1.0f) {
            value = -1.0f;
        }
        if (value > 1.0f) {
            value = 1.0f;
        }
        m_vecUnk450.x = value;

        f32 leftRight = static_cast<f32>(CPad::GetPad(static_cast<s32>(padNum))->GetSteeringLeftRight());
        value = m_vecUnk450.y +
                (-leftRight * 0.0078125f - m_vecUnk450.y) * ms_fTimeStep * 0.2f;
        if (value < -1.0f) {
            value = -1.0f;
        }
        if (value > 1.0f) {
            value = 1.0f;
        }
        m_vecUnk450.y = value;
    }

    f32 steer = m_fSteeringLeftRight;
    f32 steeringSq = (steer < 0.0f) ? -(steer * steer) : (steer * steer);
    tHandlingData* handling = reinterpret_cast<tHandlingData*>(m_pHandlingData);
    m_fGasPedal = m_fAccelerate;
    m_fSteerAngle = steeringSq * 0.017453294f * handling->m_fSteeringLock;

    pad = CPad::GetPad(0);
    if (pad->DisablePlayerControls != 0 ||
        CPad::GetPad(0)->bApplyBrakes != 0 ||
        m_bSuperBrake != 0) {
        m_fBrakePedal = 1.0f;
        CVehicle_SetHandbrake(this, 1);
        m_fGasPedal = 0.0f;
        FUN_00237c30(FindPlayerPed());

        CVectorPad speed = m_vecFrictionMoveSpeed;
        f32 magnitude = CVectorSqrt(speed.x * speed.x + speed.y * speed.y + speed.z * speed.z);
        if (magnitude > 0.1f) {
            f32 scale = 0.1f / magnitude;
            CVectorPad clampedSpeed(speed.x * scale, speed.y * scale, speed.z * scale);
            ::SetFrictionMoveSpeed(this, &clampedSpeed);
        }
    }

    if (m_nModelIndex == 0xDB && m_nEntityStatus == STATUS_PLAYER) {
        CVectorPad gunSources[2];
        gunSources[0].x = -1.0f;
        gunSources[0].y = 4.98f;
        gunSources[0].z = 1.46f;
        gunSources[1].x = 1.0f;
        gunSources[1].y = 4.98f;
        gunSources[1].z = 1.46f;

        pad = CPad::GetPad(0);
        if (pad->GetCarGunFired() != 0 &&
            static_cast<u32>(m_nGunFiringTime + 0x5A) < m_snTimeInMilliseconds) {
            CWeapon weapon;
            CWeapon_Construct(&weapon, 0x1C, 5000);

            for (s32 i = 0; i < 2; i++) {
                CVectorPad pos = m_matrix * gunSources[i] +
                                 m_vecFrictionMoveSpeed * ms_fTimeStep;
                CVectorPad dir = pos;
                CWeapon_FireInstantHit(&weapon, this, &pos, 0, 0, 0);
                dir.x = 0.0f;
                dir.y = 0.1f;
                CWeapon_AddGunshell(0.025f, this, &pos, &dir);
                DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, m_audioEntityId, 0x37);
                m_nGunFiringTime = m_snTimeInMilliseconds;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019f728);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CBoat::ProcessControl)
void CBoat::ProcessControl() {
    tHandlingData* handling = static_cast<tHandlingData*>(m_pHandlingData);
    tBoatHandlingData* boatHandling = static_cast<tBoatHandlingData*>(m_pHandling168);

    if (m_pDriver != NULL) {
        UpdateStamina(m_pDriver);
    }
    FUN_00177c98(m_pUnk170);
    FUN_00177c98(m_pUnk174);

    bool onLand = m_fDamageImpulse > 0.0f && DamageNormal().z > 0.1f;

    CPed* playerPed = static_cast<CPed*>(FindPlayerPed());
    if (playerPed->m_nWantedLevel > 0 && m_nModelIndex == 0xDB) {
        CVehicle* playerVehicle = static_cast<CVehicle*>(FindPlayerVehicle());
        if (playerVehicle != NULL &&
            playerVehicle->GetVehicleAppearance() == VEHICLE_APPEARANCE_BOAT &&
            AutoPilot.m_nCarMission > 1 &&
            (AutoPilot.m_nCarMission < 6 || AutoPilot.m_nCarMission == 0x15) &&
            m_nPoliceShoutTimer < m_snTimeInMilliseconds) {
            DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, m_audioEntityId, 0x72);
            u32 random = GetRandomNumber();
            m_nPoliceShoutTimer = m_snTimeInMilliseconds + (random & 0xFFF) + 4500;
        }
    }

    u32 splashColor = CTimeCycle_GetParticleColour(0.5f, 0.5f, gTimeCycle, 0xA0, 0xC4);
    u32 jetColor = CTimeCycle_GetParticleColour(0.9f, 0.85f, gTimeCycle, 0xC4, 0xE4);
    CTimeCycle_GetParticleColour(0.6f, 0.5f, gTimeCycle, 0xC4, 0xE4);

    FUN_003eee68(this);
    CVehicle_ProcessCarAlarm(this);

    switch (m_nEntityStatus) {
    case STATUS_PLAYER:
        m_bIsAnchored = false;
        m_fOrientation = -9999.99f;
        if (m_matrix.at.z < -0.6f) {
            break;
        }
        ProcessControlInputs(0);
        if ((m_nFlags268 & 0x1000000ULL) != 0) {
            CBoat_ProcessGun(this);
        }
        if ((m_nFlags268 & 0x800000ULL) != 0) {
            if (CarGunJustDown(GetPad(0)) != 0) {
                CWeapon_FireVehicleProjectile(this);
            }
        }
        if (bIsRecording != 1) {
            CBoat_DoDriveByShootings(this);
        }
        break;

    case STATUS_SIMPLE:
        m_bIsAnchored = false;
        m_fOrientation = -9999.99f;
        CCarAI_UpdateCarAI(this);
        CPhysical_ProcessControl(this);
        bBoatInWater = true;
        m_nOutOfWaterCounter = 0;
        m_bIsInWater = true;
        bPropellerInWater = true;
        return;

    case STATUS_PHYSICS:
        m_bIsAnchored = false;
        m_fOrientation = -9999.99f;
        CCarAI_UpdateCarAI(this);
        CCarCtrl_SteerAICarWithPhysics(this);
        break;

    case STATUS_ABANDONED:
    case STATUS_WRECKED: {
        bBoatInWater = true;
        m_nOutOfWaterCounter = 0;
        m_bIsInWater = true;
        bPropellerInWater = true;
        if (m_vehType == 2) {
            m_fSteerAngle = handling->m_fSteeringLock * 0.017453294f;
            CVehicle_SetHandbrake(this, 0);
            m_fGasPedal = 0.0f;
            m_fBrakePedal = 1.0f;
            m_vecUnk450.x = 0.0f;
            m_vecUnk450.y = 0.0f;
        } else {
            m_fSteerAngle = 0.0f;
            CVehicle_SetHandbrake(this, 0);
            m_fGasPedal = 0.0f;
            m_fBrakePedal = 0.9f;
        }
        m_vecUnk450.z = 0.0f;
        m_vecUnk450.pad = 0.0f;

        CVectorPad* playerCentre = static_cast<CVectorPad*>(FindPlayerCentreOfWorld());
        CVectorPad diff(m_matrix.pos.x - playerCentre->x,
                        m_matrix.pos.y - playerCentre->y,
                        m_matrix.pos.z - playerCentre->z);
        if (m_nEntityStatus == STATUS_ABANDONED &&
            sqrtf_ps2(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z) > 150.0f) {
            SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
            m_vecMoveSpeed.x = 0.0f;
            m_vecMoveSpeed.y = 0.0f;
            m_vecMoveSpeed.z = 0.0f;
            return;
        }
        break;
    }

    default:
        break;
    }

    typedef void (*VehicleDamageFn)(CBoat*, f32, u16, void*, void*, void*, s32);
    ((VehicleDamageFn)((void**)m_vtable)[0xD4 / 4])(this, 0.0f, 0, NULL, NULL, NULL, 0x2A);
    bool separateTurnForce = m_bHasHitWall;
    CPhysical_ProcessControl(this);

    if (m_nModelIndex == 0x116) {
        CVectorPad speed = m_vecFrictionMoveSpeed;
        if (m_matrix.pos.x > 1550.0f) {
            if (speed.x > 0.0f) {
                speed.x = -speed.x;
            }
            f32 heading = (-m_matrix.up.x == 0.0f && m_matrix.up.y == 0.0f)
                              ? 0.0f
                              : CVectorAtan2(-m_matrix.up.x, m_matrix.up.y);
            if (heading < 0.0f) {
                CPlaceable_SetHeading(-heading, this);
            }
        } else if (m_matrix.pos.x < -2100.0f) {
            if (speed.x < 0.0f) {
                speed.x = -speed.x;
            }
            f32 heading = (-m_matrix.up.x == 0.0f && m_matrix.up.y == 0.0f)
                              ? 0.0f
                              : CVectorAtan2(-m_matrix.up.x, m_matrix.up.y);
            if (heading > 0.0f) {
                CPlaceable_SetHeading(-heading, this);
            }
        }
        if (m_matrix.pos.y > 1900.0f) {
            if (speed.y > 0.0f) {
                speed.y = -speed.y;
            }
            f32 heading = (-m_matrix.up.x == 0.0f && m_matrix.up.y == 0.0f)
                              ? 0.0f
                              : CVectorAtan2(-m_matrix.up.x, m_matrix.up.y);
            if (heading < 1.5707964f && heading > 0.0f) {
                volatile f32 newHeading = 3.1415927f - heading;
                CPlaceable_SetHeading(newHeading, this);
            } else if (heading < -1.5707964f && heading < 0.0f) {
                CPlaceable_SetHeading(-3.1415927f - heading, this);
            }
        } else if (m_matrix.pos.y < -1900.0f) {
            if (speed.y < 0.0f) {
                speed.y = -speed.y;
            }
            f32 heading = (-m_matrix.up.x == 0.0f && m_matrix.up.y == 0.0f)
                              ? 0.0f
                              : CVectorAtan2(-m_matrix.up.x, m_matrix.up.y);
            if (heading > 1.5707964f) {
                CPlaceable_SetHeading(3.1415927f - heading, this);
            } else if (heading < -1.5707964f) {
                CPlaceable_SetHeading(-3.1415927f - heading, this);
            }
        }
        ::SetFrictionMoveSpeed(this, &speed);
    }

    CVectorPad buoyancyPoint;
    buoyancyPoint.x = 0.0f;
    buoyancyPoint.y = 0.0f;
    buoyancyPoint.z = 0.0f;
    buoyancyPoint.pad = 0.0f;
    CVectorPad buoyancyImpulse;
    buoyancyImpulse.x = 0.0f;
    buoyancyImpulse.y = 0.0f;
    buoyancyImpulse.z = 0.0f;
    buoyancyImpulse.pad = 0.0f;

    s32 hasWater = cBuoyancy_ProcessBuoyancyBoat(m_fPercentSubmerged, &mod_Buoyancy, this,
                                &buoyancyPoint, &buoyancyImpulse, separateTurnForce);
    if (hasWater == 0) {
        if (m_nOutOfWaterCounter < 5) {
            m_vecMoveSpeed.x = 0.0f;
            m_vecMoveSpeed.y = 0.0f;
            m_vecMoveSpeed.z = 0.0f;
            m_nOutOfWaterCounter++;
        } else if (m_vehType == 2) {
            m_fSkimmerWakeLevel = -1.0f;
        }
        bBoatInWater = false;
        m_bIsInWater = false;
        if (m_vehType == 2 && !onLand) {
            UpdateSkimmerBuoyancy(1);
        }
    } else {
        m_nOutOfWaterCounter = 0;
        f32 buoyancyThreshold = m_fMass * ms_fTimeStep * 0.00080000004f;
        if (buoyancyThreshold * buoyancyThreshold <
            buoyancyImpulse.x * buoyancyImpulse.x +
            buoyancyImpulse.y * buoyancyImpulse.y +
            buoyancyImpulse.z * buoyancyImpulse.z) {
            if (m_bFlag21 && m_matrix.pos.z > -15.0f) {
                buoyancyImpulse.x *= 0.5f;
                buoyancyImpulse.y *= 0.5f;
                buoyancyImpulse.z *= 0.5f;
            }
            bBoatInWater = true;
            m_bIsInWater = true;
            if (m_matrix.at.z < -0.6f) {
                if (m_vehType == 2) {
                    m_nFlags268 &= ~0x400ULL;
                    FUN_001a4b20(this);
                    f32 impulse = ms_fTimeStep * 10.0f;
                    CPhysical_ApplyTurnForce(impulse * m_matrix.right.x,
                                 impulse * m_matrix.right.y,
                                 impulse * m_matrix.right.z,
                                 m_vecTurnSpeedAvg.x + m_matrix.at.x,
                                 m_vecTurnSpeedAvg.y + m_matrix.at.y,
                                 m_vecTurnSpeedAvg.z + m_matrix.at.z, this);
                } else {
                    m_nFlags268 |= 0x400ULL;
                    if (m_pDriver != NULL) {
                        static_cast<CPed*>(m_pDriver)->m_nPhysicalFlags |= 0x0400000000000000ULL;
                        CPed_InflictDamage(ms_fTimeStep, m_pDriver, 0, 0x2E, 0, 0, 0);
                    }
                }
            } else {
                m_nFlags268 &= ~0x400ULL;
            }
        } else {
            bBoatInWater = false;
            m_bIsInWater = false;
            m_nFlags268 &= ~0x400ULL;
        }

        if (m_vehType == 2) {
            if (separateTurnForce) {
                m_fSkimmerWakeLevel = 0.0f;
            }
            if (m_fSkimmerWakeLevel < 0.0f) {
                CVectorPad forward = m_matrix.up;
                CVectorPad speed = m_vecFrictionMoveSpeed;
                f32 lengthSq = forward.x * forward.x + forward.y * forward.y + forward.z * forward.z;
                if (lengthSq <= 0.0f) {
                    forward.x = 1.0f;
                } else {
                    f32 inv = 1.0f / sqrtf_ps2(lengthSq);
                    forward.x *= inv;
                    forward.y *= inv;
                    forward.z *= inv;
                }
                lengthSq = speed.x * speed.x + speed.y * speed.y + speed.z * speed.z;
                if (lengthSq <= 0.0f) {
                    speed.x = 1.0f;
                } else {
                    f32 inv = 1.0f / sqrtf_ps2(lengthSq);
                    speed.x *= inv;
                    speed.y *= inv;
                    speed.z *= inv;
                }
                f32 t = fabsf_ps2(m_matrix.up.z + D_0048648C);
                if (t < 0.0f) {
                    t = 0.0f;
                } else if (t > 1.0f) {
                    t = 1.0f;
                }
                f32 wake = D_0048647C * (1.0f - fabsf_ps2(m_matrix.right.z)) *
                           (1.0f - t) * DotProduct(forward, speed) *
                           fabsf_ps2(m_matrix.up.z);
                if (wake < 0.0f) {
                    wake = 0.0f;
                } else if (wake > D_0048647C) {
                    wake = D_0048647C;
                }
                m_fSkimmerWakeLevel = wake;
                if (m_nEntityStatus == STATUS_PLAYER) {
                    FUN_002839d0(m_matrix.pos.x, m_matrix.pos.y,
                                 m_matrix.pos.z, GetPad(0), 0xF0, 0x80);
                }
            }
            if (m_fSkimmerWakeLevel > 0.0f) {
                f32 steerX = m_vecUnk450.x;
                f32 next = m_fSkimmerWakeLevel - ms_fTimeStep;
                m_fSkimmerWakeLevel = next;
                if (steerX < 0.0f) {
                    m_fSkimmerWakeLevel = next + steerX * ms_fTimeStep * D_00486484;
                    f32 impulse = -steerX * D_00486490;
                    CPhysical_ApplyTurnForce(impulse * m_matrix.at.x,
                                 impulse * m_matrix.at.y,
                                 impulse * m_matrix.at.z,
                                 m_matrix.up.x, m_matrix.up.y,
                                 m_matrix.up.z, this);
                } else {
                    m_fSkimmerWakeLevel = next + steerX * ms_fTimeStep * D_00486480;
                }
                f32 steerY = m_vecUnk450.y;
                if (fabsf_ps2(steerY) > 0.1f) {
                    m_fSkimmerWakeLevel -= fabsf_ps2(steerY) * ms_fTimeStep * D_00486488;
                }
                if (m_fSkimmerWakeLevel < 0.0f) {
                    m_fSkimmerWakeLevel = 0.0f;
                } else {
                    buoyancyImpulse.x *= D_00486478;
                    buoyancyImpulse.y *= D_00486478;
                    buoyancyImpulse.z *= D_00486478;
                }
            }
        }

        m_fVolumeUnderWater = mod_Buoyancy;
        if (m_nModelIndex == 0x116 && m_matrix.at.z < -0.5f &&
            fabsf_ps2(m_vecFrictionMoveSpeed.x) < 0.2f &&
            fabsf_ps2(m_vecFrictionMoveSpeed.y) < 0.2f) {
            CPhysical_ApplyMoveForce(buoyancyImpulse.x * 0.03f,
                         buoyancyImpulse.y * 0.03f,
                         buoyancyImpulse.z * 0.03f, this);
        } else {
            CPhysical_ApplyMoveForce(buoyancyImpulse.x, buoyancyImpulse.y,
                         buoyancyImpulse.z, this);
        }
        if (separateTurnForce) {
            CPhysical_ApplyTurnForce(buoyancyImpulse.x * 0.4f,
                         buoyancyImpulse.y * 0.4f,
                         buoyancyImpulse.z * 0.4f,
                         buoyancyPoint.x, buoyancyPoint.y,
                         buoyancyPoint.z, this);
        }

        if (m_nModelIndex == 0x116) {
            bool applySkimmerSpecial = false;
            if (m_fSkimmerThingTimer == 0.0f) {
                if (m_matrix.up.z < -0.5f &&
                    m_matrix.at.z > -0.5f &&
                    m_vecFrictionMoveSpeed.z < -0.15f &&
                    m_fMass * ms_fTimeStep * 8.0000005e-05f < buoyancyImpulse.z &&
                    buoyancyImpulse.z < m_fMass * ms_fTimeStep * 0.0032000002f) {
                    applySkimmerSpecial = true;
                }
            } else {
                applySkimmerSpecial = true;
            }
            if (applySkimmerSpecial) {
                f32 turnImpulse = m_matrix.up.z * buoyancyImpulse.z *
                                  -0.00017f * m_fTurnMass * ms_fTimeStep;
                CPhysical_ApplyTurnForce(turnImpulse * m_matrix.up.x,
                             turnImpulse * m_matrix.up.y,
                             turnImpulse * m_matrix.up.z,
                             m_matrix.at.x, m_matrix.at.y,
                             m_matrix.at.z, this);
                bBoatInWater = false;
                f32 moveImpulse = (m_vecFrictionMoveSpeed.x * m_matrix.up.x +
                                   m_vecFrictionMoveSpeed.y * m_matrix.up.y +
                                   m_vecFrictionMoveSpeed.z * m_matrix.up.z) *
                                  m_fTurnMass * -0.5f;
                CPhysical_ApplyMoveForce(moveImpulse * m_matrix.up.x,
                             moveImpulse * m_matrix.up.y,
                             moveImpulse * m_matrix.up.z, this);
                if (m_fSkimmerThingTimer == 0.0f) {
                    m_fSkimmerThingTimer = (f32)m_snTimeInMilliseconds + 300.0f;
                } else if (m_fSkimmerThingTimer < (f32)m_snTimeInMilliseconds) {
                    m_fSkimmerThingTimer = 0.0f;
                }
            }
        }

        if (m_vehType == 2) {
            UpdateSkimmerBuoyancy(0);
        }

        if (!onLand && bBoatInWater && m_matrix.at.z > 0.0f) {
            f32 impulse = boatHandling->m_fAqPlaneForce * buoyancyImpulse.z *
                          (m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                           m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y +
                           m_vecFrictionMoveSpeed.z * m_vecFrictionMoveSpeed.z) *
                          ms_fTimeStep * 0.5f;
            if (m_nModelIndex == 0x116) {
                impulse = m_fGasPedal * impulse + impulse;
            } else if (m_fGasPedal > 0.05f) {
                impulse = impulse * m_fGasPedal;
            } else {
                impulse = 0.0f;
            }
            f32 limit = boatHandling->m_fAqPlaneLimit * m_fMass * 0.008f * ms_fTimeStep;
            if (limit < impulse) {
                impulse = limit;
            }
            CPhysical_ApplyMoveForce(impulse * m_matrix.at.x,
                         impulse * m_matrix.at.y,
                         impulse * m_matrix.at.z, this);
            f32 offset = boatHandling->m_fAqPlaneOffset;
            CPhysical_ApplyTurnForce(impulse * m_matrix.at.x,
                         impulse * m_matrix.at.y,
                         impulse * m_matrix.at.z,
                         buoyancyPoint.x - offset * m_matrix.up.x,
                         buoyancyPoint.y - offset * m_matrix.up.y,
                         buoyancyPoint.z - offset * m_matrix.up.z, this);
        }

        if ((m_nFlags268 & 0x400ULL) == 0) {
            f32 fwdSpeed = 1.0f;
            bool moving = false;
            if (fabsf_ps2(m_fGasPedal) > 0.05f) {
                moving = true;
            } else {
                fwdSpeed = sqrtf_ps2(m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                                     m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y);
                moving = fwdSpeed > 0.01f;
            }

            if (moving) {
                if (bBoatInWater && fwdSpeed > 0.05f && m_pUnk2CC != NULL) {
                    UpdateWakeTrail(m_pUnk2CC, this);
                }

                f32 steerFactor = 1.0f;
                if (m_nEntityStatus == STATUS_PLAYER) {
                    f32 steerLoss = handling->m_fTractionBias *
                                    (m_vecFrictionMoveSpeed.x * m_matrix.up.x +
                                     m_vecFrictionMoveSpeed.y * m_matrix.up.y +
                                     m_vecFrictionMoveSpeed.z * m_matrix.up.z);
                    if (m_vehType != 2) {
                        if (FUN_00285fa0(GetPad(0)) != 0) {
                            steerLoss *= 0.5f;
                        }
                    }
                    steerFactor = 1.0f - steerLoss;
                    if (steerFactor < 0.0f) {
                        steerFactor = 0.0f;
                    } else if (steerFactor > 1.0f) {
                        steerFactor = 1.0f;
                    }
                }

                CColModel* colModel = reinterpret_cast<CBaseModelInfo*>(ms_modelInfoPtrs[m_nModelIndex])->GetColModel();
                f32 boundMinY = colModel->m_boundBox.m_vecMin.y * boatHandling->m_fThrustY;
                f32 boundMinZ = colModel->m_boundBox.m_vecMin.z * boatHandling->m_fThrustZ;
                CVectorPad propeller;
                propeller.x = m_matrix.up.x * boundMinY + m_matrix.at.x * boundMinZ;
                propeller.y = m_matrix.up.y * boundMinY + m_matrix.at.y * boundMinZ;
                propeller.z = m_matrix.up.z * boundMinY + m_matrix.at.z * boundMinZ;
                propeller.pad = 0.0f;

                CVectorPad propellerWorld;
                propellerWorld.x = m_matrix.pos.x + propeller.x;
                propellerWorld.y = m_matrix.pos.y + propeller.y;
                propellerWorld.z = m_matrix.pos.z + propeller.z;
                propellerWorld.pad = 0.0f;

                f32 steerSin = GameSin(-m_fSteerAngle * steerFactor);
                f32 steerCos = GameCos(-m_fSteerAngle * steerFactor);
                f32 waterLevel = 0.0f;
                CWaterLevel_GetWaterLevel(propellerWorld.x, propellerWorld.y, propellerWorld.z, &waterLevel, 1);

                if (waterLevel <= propellerWorld.z - 0.5f) {
                    bPropellerInWater = false;
                } else {
                    f32 propellerDepth = (waterLevel - propellerWorld.z) + 0.5f;
                    if (propellerDepth > 1.0f) {
                        propellerDepth = 1.0f;
                    } else {
                        propellerDepth = propellerDepth * propellerDepth;
                    }
                    bool bSlowAhead = false;
                    bPropellerInWater = true;

                    if (m_nModelIndex == 0x116) {
                        bSlowAhead = true;
                    } else {
                        if (fabsf_ps2(m_fGasPedal) < 0.5f) {
                            bSlowAhead = m_nEntityStatus != STATUS_PLAYER;
                        }

                        f32 speedX = m_vecFrictionMoveSpeed.x;
                        f32 speedY = m_vecFrictionMoveSpeed.y;
                        f32 speedZ = m_vecFrictionMoveSpeed.z;
                        f32 forceFactor = 1.0f;
                        f32 dotForward = speedX * m_matrix.up.x +
                                         speedY * m_matrix.up.y +
                                         speedZ * m_matrix.up.z;

                        if (m_fGasPedal < 0.0f) {
                            if (speedX * speedX + speedY * speedY + speedZ * speedZ > 0.001f &&
                                dotForward > 0.0f) {
                                forceFactor = handling->m_fBrakeDeceleration * 2500.0f;
                            }
                        }

                        f32 dirX = -steerSin;
                        f32 dirY = steerCos;
                        f32 dirZ = -fabsf_ps2(m_fSteerAngle);
                        f32 forceDirX = m_matrix.right.x * dirX +
                                        m_matrix.up.x * dirY +
                                        m_matrix.at.x * dirZ;
                        f32 forceDirY = m_matrix.right.y * dirX +
                                        m_matrix.up.y * dirY +
                                        m_matrix.at.y * dirZ;
                        f32 forceDirZ = m_matrix.right.z * dirX +
                                        m_matrix.up.z * dirY +
                                        m_matrix.at.z * dirZ;

                        forceFactor *= propellerDepth;
                        f32 gasAbs = fabsf_ps2(m_fGasPedal);
                        f32 forceX = forceDirX * forceFactor * gasAbs * 40.0f *
                                     handling->m_fEngineAcceleration * m_fMass;
                        f32 forceY = forceDirY * forceFactor * gasAbs * 40.0f *
                                     handling->m_fEngineAcceleration * m_fMass;
                        f32 forceZ = forceDirZ * forceFactor * gasAbs * 40.0f *
                                     handling->m_fEngineAcceleration * m_fMass;

                        f32 turnForceX = forceX;
                        f32 turnForceY = forceY;
                        f32 turnForceZ = forceZ;
                        if (gasAbs < 0.1f) {
                            f32 speed2D = sqrtf_ps2(speedX * speedX + speedY * speedY);
                            f32 altFactor = 1.0f;
                            if (speed2D < 0.15f) {
                                altFactor = speed2D * 6.6666665f;
                            }
                            if (m_fGasPedal < 0.0f) {
                                altFactor = -altFactor;
                            }
                            altFactor = fabsf_ps2(altFactor);
                            f32 ax = propellerDepth * forceDirX;
                            f32 ay = propellerDepth * forceDirY;
                            f32 az = propellerDepth * forceDirZ;
                            ax = ax * altFactor * 40.0f * handling->m_fEngineAcceleration * m_fMass;
                            ay = ay * altFactor * 40.0f * handling->m_fEngineAcceleration * m_fMass;
                            az = az * altFactor * 40.0f * handling->m_fEngineAcceleration * m_fMass;
                            if (az > 0.2f) {
                                az = (1.2f - az) * (1.2f - az) + 0.2f;
                            }
                            turnForceX = ax;
                            turnForceY = ay;
                            turnForceZ = az;
                        }

                        if (forceZ > 0.8f) {
                            f32 groundZ = 0.0f;
                            s32 hit = CWaterLevel_GetWaterLevel(m_matrix.pos.x, m_matrix.pos.y,
                                                   m_matrix.pos.z, &groundZ, 0);
                            if (hit == 0 || groundZ <= m_matrix.pos.z) {
                                forceX *= D_00486494;
                                forceY *= D_00486494;
                                forceZ = 0.0f;
                            }
                        } else if (forceZ > 0.2f) {
                            forceZ = (1.2f - forceZ) * (1.2f - forceZ) + 0.2f;
                        }

                        if (!onLand) {
                            if (m_fGasPedal < 0.0f) {
                                CPhysical_ApplyMoveForce(ms_fTimeStep * -forceX,
                                             ms_fTimeStep * -forceY,
                                             ms_fTimeStep * -forceZ, this);
                            } else {
                                CPhysical_ApplyMoveForce(ms_fTimeStep * forceX,
                                             ms_fTimeStep * forceY,
                                             ms_fTimeStep * forceZ, this);
                            }

                            f32 thrustAppZ = boatHandling->m_fThrustAppZ;
                            if (dotForward > 0.0f) {
                                CPhysical_ApplyTurnForce(ms_fTimeStep * turnForceX,
                                             ms_fTimeStep * turnForceY,
                                             ms_fTimeStep * turnForceZ,
                                             propeller.x - thrustAppZ * m_matrix.at.x,
                                             propeller.y - thrustAppZ * m_matrix.at.y,
                                             propeller.z - thrustAppZ * m_matrix.at.z, this);
                            } else {
                                CPhysical_ApplyTurnForce(ms_fTimeStep * -turnForceX,
                                             ms_fTimeStep * -turnForceY,
                                             ms_fTimeStep * -turnForceZ,
                                             propeller.x - thrustAppZ * m_matrix.at.x,
                                             propeller.y - thrustAppZ * m_matrix.at.y,
                                             propeller.z - thrustAppZ * m_matrix.at.z, this);
                            }

                            f32 rightForce = -(m_matrix.right.x * turnForceX +
                                               m_matrix.right.y * turnForceY +
                                               m_matrix.right.z * turnForceZ) *
                                             handling->m_fTractionMultiplier;
                            CPhysical_ApplyTurnForce(ms_fTimeStep * rightForce * m_matrix.right.x,
                                         ms_fTimeStep * rightForce * m_matrix.right.y,
                                         ms_fTimeStep * rightForce * m_matrix.right.z,
                                         m_matrix.at.x, m_matrix.at.y,
                                         m_matrix.at.z, this);
                        } else {
                            if (m_fGasPedal < 0.0f) {
                                forceX *= 5.0f;
                                forceY *= 5.0f;
                            }
                            if (forceZ < 0.0f) {
                                forceZ = 0.0f;
                            }
                            CPhysical_ApplyMoveForce(ms_fTimeStep * forceX,
                                         ms_fTimeStep * forceY,
                                         ms_fTimeStep * forceZ, this);
                        }

                        f32 jetX = forceX * -0.04f;
                        f32 jetY = forceY * -0.04f;
                        f32 jetZ = forceZ * -0.04f;
                        if (m_fGasPedal > 0.0f) {
                            if (m_nEntityStatus == STATUS_PLAYER) {
                                volatile bool cameraSpecial =
                                    TheCamera.Cams[TheCamera.ActiveCam].Mode == 1 ||
                                    TheCamera.WhoIsInControlOfTheCamera == 3;
                                CColModel* playerModel =
                                    reinterpret_cast<CBaseModelInfo*>(ms_modelInfoPtrs[m_nModelIndex])->GetColModel();
                                volatile f32 sternY = playerModel->m_boundBox.m_vecMin.y;
                                (void)cameraSpecial;
                                (void)sternY;
                            } else if (CEntity_IsVisible(this) != 0 &&
                                       ((((u32)m_nRandomSeed + m_FrameCounter) & 1) != 0) &&
                                       FUN_0036f130(&propellerWorld) <
                                           D_006F4CA0 * D_006F4CA0 * 4900.0f) {
                                jetX *= 3.5f;
                                jetY *= 3.5f;
                                jetZ = 0.015f;
                                propellerWorld.z += 0.5f;
                                CVectorPad jetDir(jetX, jetY, jetZ);
                                f32 r1 = RandFloat01();
                                f32 r2 = RandFloat01();
                                CParticle_AddParticleColor(1.25f, 0x2D, &propellerWorld, &jetDir, 0,
                                             &jetColor, (s32)(r1 * 5.0f),
                                             (s32)(r2 * 90.0f), 1);
                                CVectorPad scaledJet(jetX * 0.75f, jetY * 0.75f,
                                                     jetZ * 0.75f);
                                f32 r3 = RandFloat01();
                                f32 r4 = RandFloat01();
                                CParticle_AddParticleColor(0.5f, 0x2C, &propellerWorld, &scaledJet, 0,
                                             &splashColor, (s32)(r3 * 30.0f),
                                             (s32)(r4 * 45.0f), 3);
                            }
                        }
                    }

                    if (!onLand && bSlowAhead) {
                        f32 slowForwardSpeed = m_vecFrictionMoveSpeed.x * m_matrix.up.x +
                                               m_vecFrictionMoveSpeed.y * m_matrix.up.y +
                                               m_vecFrictionMoveSpeed.z * m_matrix.up.z;
                        f32 force = handling->m_fTractionLoss * slowForwardSpeed;
                        if (m_fTurnMass * 0.01f < force) {
                            force = m_fTurnMass * 0.01f;
                        }
                        f32 gas = m_fGasPedal;
                        f32 gasAbs2 = fabsf_ps2(gas);
                        if (gasAbs2 > 0.01f) {
                            f32 mult = m_nEntityStatus == STATUS_PLAYER ? 1.3f : 1.5f;
                            force = force * mult * (0.55f - gasAbs2);
                        }
                        if ((gas < 0.0f && force > 0.0f) ||
                            (gas > 0.0f && force < 0.0f)) {
                            force = -force;
                        }
                        f32 rightForce = force * -steerSin;
                        f32 slowX = m_matrix.right.x * rightForce * propellerDepth;
                        f32 slowY = m_matrix.right.y * rightForce * propellerDepth;
                        f32 slowZ = m_matrix.right.z * rightForce * propellerDepth;
                        CPhysical_ApplyMoveForce(ms_fTimeStep * slowX,
                                     ms_fTimeStep * slowY,
                                     ms_fTimeStep * slowZ, this);
                        CPhysical_ApplyTurnForce(ms_fTimeStep * slowX,
                                     ms_fTimeStep * slowY,
                                     ms_fTimeStep * slowZ,
                                     propeller.x, propeller.y, propeller.z, this);
                        f32 steerForce = ((rightForce * 0.75f) / steerFactor) *
                                         maxf_ps2(ms_fTimeStep, 0.5f);
                        CPhysical_ApplyTurnForce(steerForce * m_matrix.right.x,
                                     steerForce * m_matrix.right.y,
                                     steerForce * m_matrix.right.z,
                                     m_matrix.at.x, m_matrix.at.y,
                                     m_matrix.at.z, this);
                    }
                }
            }
        }

        if (handling->m_fSuspensionBias != 0.0f) {
            f32 rightX = m_matrix.up.y;
            f32 rightY = -m_matrix.up.x;
            f32 dotRight = m_vecFrictionMoveSpeed.x * rightX +
                           m_vecFrictionMoveSpeed.y * rightY;
            f32 impulse = -(handling->m_fSuspensionBias * m_fMass * 0.1f *
                            m_fVolumeUnderWater * dotRight * ms_fTimeStep);
            f32 dirX = rightX + 0.3f * m_matrix.up.x;
            f32 dirY = rightY + 0.3f * rightX;
            CPhysical_ApplyMoveForce(impulse * dirX, impulse * dirY, 0.0f, this);
        }

        if (m_nEntityStatus == STATUS_PLAYER) {
            if (FUN_00285fa0(GetPad(0)) != 0 && m_vehType != 2) {
                f32 forwardSpeed = m_vecFrictionMoveSpeed.x * m_matrix.up.x +
                                   m_vecFrictionMoveSpeed.y * m_matrix.up.y +
                                   m_vecFrictionMoveSpeed.z * m_matrix.up.z;
                if (forwardSpeed > 0.0f) {
                    f32 impulse = -handling->m_fSuspensionLowerLimit * forwardSpeed *
                                  m_fMass * 0.1f * m_fVolumeUnderWater * ms_fTimeStep;
                    CPhysical_ApplyMoveForce(impulse * m_matrix.up.x,
                                 impulse * m_matrix.up.y,
                                 impulse * m_matrix.up.z, this);
                }
            }
        }

        CVectorPad clampedSpeed = m_vecFrictionMoveSpeed;
        if (m_nModelIndex != 0x116) {
            f32 upperX = (1550.0f - m_matrix.pos.x) * 0.01f;
            f32 lowerX = (-2100.0f - m_matrix.pos.x) * 0.01f;
            if (clampedSpeed.x > upperX) {
                clampedSpeed.x = upperX;
            }
            if (clampedSpeed.x < lowerX) {
                clampedSpeed.x = lowerX;
            }
            f32 upperY = (1900.0f - m_matrix.pos.y) * 0.01f;
            f32 lowerY = (-1900.0f - m_matrix.pos.y) * 0.01f;
            if (clampedSpeed.y > upperY) {
                clampedSpeed.y = upperY;
            }
            if (clampedSpeed.y < lowerY) {
                clampedSpeed.y = lowerY;
            }
        }
        ::SetFrictionMoveSpeed(this, &clampedSpeed);

        if (bBoatInWater && !onLand && !separateTurnForce) {
            ApplyWaterResistance();
        }

        f32 fwdSpeed2D = sqrtf_ps2(m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                                   m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y);
        if (!((m_nModelIndex == 0x116) && m_fSkimmerThingTimer != 0.0f)) {
            if (!separateTurnForce) {
                f32 turnResX = boatHandling->m_vecTurnRes.x;
                f32 turnResZ = boatHandling->m_vecTurnRes.z;
                if (m_vehType == 2 && fwdSpeed2D > 0.1f) {
                    f32 scale = 1.0f;
                    if (fwdSpeed2D < 0.2f) {
                        scale = (fwdSpeed2D - 0.1f) * 10.0f;
                    }
                    if (FUN_00285fa0(GetPad(0)) == 0) {
                        turnResZ -= m_vecUnk450.x * scale * 0.09f;
                    } else {
                        turnResZ += scale * 0.09f;
                    }
                    if (turnResZ < 0.1f) {
                        turnResZ = 0.1f;
                    } else if (turnResZ >= 0.99f) {
                        turnResZ = 0.99f;
                    }
                }
                f32 fx = PowF(turnResX, ms_fTimeStep);
                f32 fy = PowF(boatHandling->m_vecTurnRes.y, ms_fTimeStep);
                f32 fz = PowF(turnResZ, ms_fTimeStep);
                CVectorPad turnSpeed = m_vecMoveSpeed;
                f32 localX = m_matrix.right.x * turnSpeed.x +
                             m_matrix.right.y * turnSpeed.y +
                             m_matrix.right.z * turnSpeed.z;
                f32 localY = m_matrix.up.x * turnSpeed.x +
                             m_matrix.up.y * turnSpeed.y +
                             m_matrix.up.z * turnSpeed.z;
                f32 localZ = m_matrix.at.x * turnSpeed.x +
                             m_matrix.at.y * turnSpeed.y +
                             m_matrix.at.z * turnSpeed.z;
                localX *= fx;
                localY *= fy;
                localZ *= fz;
                m_vecMoveSpeed.x = m_matrix.right.x * localX +
                                         m_matrix.up.x * localY +
                                         m_matrix.at.x * localZ;
                m_vecMoveSpeed.y = m_matrix.right.y * localX +
                                         m_matrix.up.y * localY +
                                         m_matrix.at.y * localZ;
                m_vecMoveSpeed.z = m_matrix.right.z * localX +
                                         m_matrix.up.z * localY +
                                         m_matrix.at.z * localZ;
            }
        }

        s32 deltaVolume = (s32)((m_fVolumeUnderWater - m_fPrevVolumeUnderWater) * 10000.0f);
        if (!onLand && bBoatInWater && m_matrix.at.z > 0.0f) {
            f32 splash = (f32)deltaVolume * boatHandling->m_fWaveAudioMult;
            if (200.0f < splash) {
                DMAudio_PlayOneShot(splash, 1.0f, DMAudio, m_audioEntityId, 0x18);
                if (m_nEntityStatus == STATUS_PLAYER && 200 < deltaVolume) {
                    f32 strength = ((f32)deltaVolume * 400.0f) / m_fMass + 100.0f;
                    if (strength > 250.0f) {
                        strength = 250.0f;
                    }
                    u32 freq = (u32)(s32)strength & 0xFF;
                    CPad_StartShake(GetPad(0),
                                 (s16)((40000 / (s32)freq) / 3), freq);
                }
            }
        }
        FUN_003f29d8((f32)deltaVolume, this, &jetColor, &splashColor);

        f32 volume = m_fVolumeUnderWater;
        if (m_fPrevVolumeUnderWater == 0.0f && volume > 0.0f &&
            m_nModelIndex != 0x116) {
            CVectorPad splashPos;
            splashPos.x = m_matrix.pos.x;
            splashPos.y = m_matrix.pos.y;
            splashPos.z = m_matrix.pos.z;
            splashPos.pad = m_matrix.pos.pad;
            CVectorPad splashDir;
            splashDir.x = 0.0f;
            splashDir.y = 0.0f;
            splashDir.z = fwdSpeed2D * 0.25f;
            splashDir.pad = 0.0f;
            f32 waterZ = 0.0f;
            CWaterLevel_GetWaterLevel(splashPos.x, splashPos.y, splashPos.z, &waterZ, 1);
            splashPos.z = waterZ;
            AddObject(0.0f, 7, &splashPos, &splashDir, 0x41, &splashColor, 1);
            volume = m_fVolumeUnderWater;
        }
        m_fPrevVolumeUnderWater = volume;
    }

    if (m_nModelIndex == 0x116 && ms_fTimeStep > 0.0f) {
        f32 speed = m_fMovingSpeed;
        if (m_nEntityStatus == STATUS_PLAYER) {
            if (speed < 0.22f) {
                m_fMovingSpeed = speed + ms_fTimeStep * 0.001f;
            }
            FUN_003ea6c8(-9999.99f, -9999.99f, -9999.99f, -9999.99f, this, 3);
        } else {
            if (ms_fTimeStep * 0.0005f < speed) {
                m_fMovingSpeed = speed - ms_fTimeStep * 0.0005f;
            } else {
                m_fMovingSpeed = 0.0f;
            }
        }
    } else if (D_0048A170 != 0) {
        FUN_003ea6c8(-9999.99f, -9999.99f, -9999.99f, -9999.99f, this, 5);
    }

    if (m_bIsAnchored) {
        CVectorPad velocity;
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = m_vecFrictionMoveSpeed.z;
        velocity.pad = m_vecFrictionMoveSpeed.pad;
        ::SetFrictionMoveSpeed(this, &velocity);

        if (m_fOrientation == -9999.99f) {
            f32 heading = (-m_matrix.up.x == 0.0f && m_matrix.up.y == 0.0f)
                              ? 0.0f
                              : CVectorAtan2(-m_matrix.up.x, m_matrix.up.y);
            m_fOrientation = heading;
        } else {
            f32 heading = (-m_matrix.up.x == 0.0f && m_matrix.up.y == 0.0f)
                              ? 0.0f
                              : CVectorAtan2(-m_matrix.up.x, m_matrix.up.y);
            f32 angle = m_fOrientation - heading;
            f32 c = GameCos(angle);
            f32 s = GameSin(angle);
            f32 rightX = m_matrix.right.x;
            f32 rightY = m_matrix.right.y;
            f32 upX = m_matrix.up.x;
            f32 upY = m_matrix.up.y;
            f32 atX = m_matrix.at.x;
            f32 atY = m_matrix.at.y;
            m_matrix.right.x = c * rightX - s * rightY;
            m_matrix.right.y = s * rightX + c * rightY;
            m_matrix.up.x = c * upX - s * upY;
            m_matrix.up.y = s * upX + c * upY;
            m_matrix.at.x = c * atX - s * atY;
            m_matrix.at.y = s * atX + c * atY;
        }
    }

    FUN_003e86d0(this);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019fda0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CBoat::UpdateSkimmerBuoyancy)
void CBoat::UpdateSkimmerBuoyancy(s32 applyForces) {
    if (m_vehType != 2) {
        return;
    }

    tHandlingData* handling = static_cast<tHandlingData*>(m_pHandlingData);
    tBoatHandlingData* boatHandling = pBoatHandling;
    const f32 steerX = m_vecUnk450.x;

    if (steerX < 0.0f) {
        m_vecTurnSpeedAvg.y =
            handling->m_vecCentreOfMass.y + steerX * boatHandling->m_vecMoveRes.x;
        if (applyForces != 0) {
            f32 speedSq = m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                          m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y +
                          m_vecFrictionMoveSpeed.z * m_vecFrictionMoveSpeed.z;
            if (speedSq > 0.1f) {
                speedSq = 0.1f;
            }
            f32 scale = -(steerX * m_fTurnMass * boatHandling->m_vecMoveRes.x * speedSq) *
                        ms_fTimeStep;
            CVectorPad point;
            point.x = m_vecTurnSpeedAvg.x + m_matrix.up.x;
            point.y = m_vecTurnSpeedAvg.y + m_matrix.up.y;
            point.z = m_vecTurnSpeedAvg.z + m_matrix.up.z;
            point.pad = 0.0f;
            ApplyTurnForce(scale * m_matrix.at.x, scale * m_matrix.at.y,
                           scale * m_matrix.at.z, point.x, point.y, point.z);
        }
    } else {
        m_vecTurnSpeedAvg.y =
            handling->m_vecCentreOfMass.y + steerX * boatHandling->m_vecMoveRes.y;
        if (applyForces != 0) {
            f32 speedSq = m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                          m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y +
                          m_vecFrictionMoveSpeed.z * m_vecFrictionMoveSpeed.z;
            if (speedSq > 0.1f) {
                speedSq = 0.1f;
            }
            f32 scale = -(steerX * m_fTurnMass * boatHandling->m_vecMoveRes.y * speedSq) *
                        ms_fTimeStep;
            CVectorPad point;
            point.x = m_vecTurnSpeedAvg.x + m_matrix.up.x;
            point.y = m_vecTurnSpeedAvg.y + m_matrix.up.y;
            point.z = m_vecTurnSpeedAvg.z + m_matrix.up.z;
            point.pad = 0.0f;
            ApplyTurnForce(scale * m_matrix.at.x, scale * m_matrix.at.y,
                           scale * m_matrix.at.z, point.x, point.y, point.z);
        }
    }

    const f32 steerY = m_vecUnk450.y;
    const f32 moveResZ = boatHandling->m_vecMoveRes.z;
    const f32 centreX = handling->m_vecCentreOfMass.x + steerY * moveResZ;
    m_vecTurnSpeedAvg.x = -centreX;

    if (applyForces != 0) {
        f32 speedSq = m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                      m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y +
                      m_vecFrictionMoveSpeed.z * m_vecFrictionMoveSpeed.z;
        if (speedSq > 0.1f) {
            speedSq = 0.1f;
        }
        f32 scale = -(steerY * m_fTurnMass * moveResZ * speedSq * 0.01f) * ms_fTimeStep;
        CVectorPad point;
        point.x = m_vecTurnSpeedAvg.x + m_matrix.up.x;
        point.y = m_vecTurnSpeedAvg.y + m_matrix.up.y;
        point.z = m_vecTurnSpeedAvg.z + m_matrix.up.z;
        point.pad = 0.0f;
        ApplyTurnForce(scale * m_matrix.right.x, scale * m_matrix.right.y,
                       scale * m_matrix.right.z, point.x, point.y, point.z);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a3150);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CBoat::Teleport)
void CBoat::Teleport(const CVectorPad& pos) {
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
    m_vecMoveSpeed.pad = savedPos.pad;
    CWorld_Add(this);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a3498);
#endif
#ifdef NON_MATCHING
static inline f32 ClampWaterResistanceFactor(f32 value) {
    if (value < 0.001f) {
        return 0.001f;
    }
    if (value > 0.99f) {
        return 0.99f;
    }
    return value;
}

// Logic-verified against SLUS_215.90 (CBoat::ApplyWaterResistance)
void CBoat::ApplyWaterResistance() {
    tHandlingData* handling = static_cast<tHandlingData*>(m_pHandlingData);
    tBoatHandlingData* boatHandling = static_cast<tBoatHandlingData*>(m_pHandling168);

    f32 resistance = handling->m_fSuspensionForceLevel * m_fVolumeUnderWater * 0.001f *
                     m_fVolumeUnderWater * m_fMass;
    if (m_nModelIndex == 0x116) {
        resistance *= D_004864A0;
    }

    f32 fwdSpeed = DotProduct(m_vecFrictionMoveSpeed, m_matrix.up);
    f32 magic = 1.0f / fabsf_ps2((fwdSpeed * fwdSpeed + 0.05f) * resistance + 1.0f);
    f32 upZ = m_matrix.at.z;

    f32 factorX = boatHandling->m_vecMoveRes.x;
    if (m_vehType == 2) {
        f32 loss = m_vecUnk450.x * 0.2f;
        CPad* pad = CPad::GetPad(0);
        if (pad->GetHandBrake() == 0) {
            factorX -= loss;
        } else {
            factorX -= -0.2f;
        }
        factorX = ClampWaterResistanceFactor(factorX);
    }
    factorX = ClampWaterResistanceFactor(factorX + (1.0f - factorX) * (1.0f - upZ));

    f32 factorZ = boatHandling->m_vecMoveRes.z;
    factorZ = ClampWaterResistanceFactor(
        factorZ + (1.0f - factorZ) * fabsf_ps2(m_matrix.up.z));

    if (m_nEntityStatus == 4 || m_nEntityStatus == 5) {
        magic *= 0.97f;
    }

    f32 halfTimeStep = ms_fTimeStep * 0.5f;
    f32 fx = PowF(magic * factorX, halfTimeStep);
    f32 fy = PowF(magic * boatHandling->m_vecMoveRes.y, halfTimeStep);
    f32 fz = PowF(magic * factorZ, halfTimeStep);

    f32 localX = DotProduct(m_matrix.right, m_vecFrictionMoveSpeed) * fx;
    f32 localY = DotProduct(m_matrix.up, m_vecFrictionMoveSpeed) * fy;
    f32 localZ = DotProduct(m_matrix.at, m_vecFrictionMoveSpeed) * fz;

    CVectorPad newSpeed;
    newSpeed.x = m_matrix.right.x * localX + m_matrix.up.x * localY +
                 m_matrix.at.x * localZ;
    newSpeed.y = m_matrix.right.y * localX + m_matrix.up.y * localY +
                 m_matrix.at.y * localZ;
    newSpeed.z = m_matrix.right.z * localX + m_matrix.up.z * localY +
                 m_matrix.at.z * localZ;
    newSpeed.pad = 0.0f;

    f32 forceScale = m_fMass * m_vecFrictionMoveSpeed.y * (fy - 1.0f);
    CVectorPad force;
    force.x = forceScale * m_matrix.up.x;
    force.y = forceScale * m_matrix.up.y;
    force.z = forceScale * m_matrix.up.z;
    force.pad = 0.0f;

    CVectorPad point;
    point.x = -m_matrix.at.x;
    point.y = -m_matrix.at.y;
    point.z = -m_matrix.at.z;
    point.pad = 0.0f;

    ApplyTurnForce(force.x, force.y, force.z, point.x, point.y, point.z);

    newSpeed.z *= fz;
    SetFrictionMoveSpeed(newSpeed);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a3650);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CBoat::BlowUpCar)
void CBoat::BlowUpCar(CEntity* culprit) {
    if (!m_bCanBeDamaged) {
        return;
    }
    if (m_nEntityStatus == STATUS_WRECKED) {
        return;
    }

    CVectorPad launchSpeed;
    launchSpeed.x = m_vecFrictionMoveSpeed.x + RandFloat01() * 0.26f - 0.13f;
    launchSpeed.y = m_vecFrictionMoveSpeed.y + RandFloat01() * 0.26f - 0.13f;
    launchSpeed.z = m_vecFrictionMoveSpeed.z + 0.2f;
    launchSpeed.pad = 0.0f;
    SetFrictionMoveSpeed(launchSpeed);

    CVectorPad moveSpeed;
    moveSpeed.x = m_vecMoveSpeed.x + RandFloat01() * 0.26f - 0.13f;
    moveSpeed.y = m_vecMoveSpeed.y + RandFloat01() * 0.26f - 0.13f;
    moveSpeed.z = m_vecMoveSpeed.z + RandFloat01() * 0.26f - 0.13f;
    m_vecMoveSpeed = moveSpeed;

    m_fHealth = 0.0f;
    m_nBombTimer = 0;
    m_nEntityStatus = STATUS_WRECKED;
    m_bFlag21 = 1;

    TheCamera.CamShake(0.7f, m_matrix.pos.x, m_matrix.pos.y, m_matrix.pos.z);
    FUN_003e9568(this, culprit);

    tHandlingData* handling = static_cast<tHandlingData*>(m_pHandlingData);
    m_bEngineOn = 0;
    m_bLightsOn = 0;
    m_fPercentSubmerged = handling->m_fBuoyancy * 0.5f;
    CVehicle_ChangeLawEnforcerState(this, 0);
    CExplosion_AddExplosion(this, culprit, 5, &m_matrix.pos, 0, 1, 1, 0);
    RegisterCarBlownUpByPlayer(this);

    f32 red = gTimeCycle->m_fCurrentAmbientRed_Obj +
              gTimeCycle->m_fCurrentDirectionalRed * 0.5f;
    f32 green = gTimeCycle->m_fCurrentAmbientGreen_Obj +
                gTimeCycle->m_fCurrentDirectionalGreen * 0.5f;
    f32 blue = gTimeCycle->m_fCurrentAmbientBlue_Obj +
               gTimeCycle->m_fCurrentDirectionalBlue * 0.5f;
    s32 alpha = static_cast<s32>((Mul64(GetRandomNumber(), 0x20) << 1) >> 32) + 0x80;
    u32 color = (static_cast<u32>(static_cast<s32>(red * 114.75f)) & 0xFF) |
                ((static_cast<u32>(static_cast<s32>(green * 114.75f)) & 0xFF) << 8) |
                ((static_cast<u32>(static_cast<s32>(blue * 114.75f)) & 0xFF) << 16) |
                ((static_cast<u32>(alpha) & 0xFF) << 24);

    CVectorPad smokePos = m_matrix.pos;
    CVectorPad smokeVel;
    smokeVel.x = 0.0f;
    smokeVel.y = 0.0f;
    smokeVel.z = RandFloat01() * 0.3f + 0.15f;
    smokeVel.pad = 0.0f;
    AddObject(0.0f, 7, &smokePos, &smokeVel, 0x4B, &color, 1);

    u32 now = m_snTimeInMilliseconds;
    u32 fireTime = now + 0x3C;
    u32 splashTime = now + 0x12C;

    CVectorPad sideOffset;
    sideOffset.x = m_matrix.up.y;
    sideOffset.y = -m_matrix.up.x;
    sideOffset.z = 0.0f;

    CVectorPad smokePos2;
    smokePos2.x = smokePos.x + sideOffset.x;
    smokePos2.y = smokePos.y + sideOffset.y;
    smokePos2.z = smokePos.z + sideOffset.z;
    AddObject(0.0f, 7, &smokePos2, &smokeVel, 0x4B, &color, 1);

    smokePos2.x = smokePos.x - sideOffset.x;
    smokePos2.y = smokePos.y - sideOffset.y;
    smokePos2.z = smokePos.z - sideOffset.z;
    AddObject(0.0f, 7, &smokePos2, &smokeVel, 0x4B, &color, 1);

    DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, m_audioEntityId, 0xA5);

    u32 effectColor = 0;
    if (fireTime != 0 && m_snTimeInMilliseconds >= fireTime) {
        CVectorPad firePos = m_matrix.pos;
        f32 groundZ = 0.0f;
        if (CWaterLevel_GetWaterLevel(firePos.x, firePos.y, firePos.z, &groundZ, 0) != 0) {
            firePos.z = groundZ;
        }
        if (firePos.z != 0.0f) {
            firePos.z += 1.0f;
            for (s32 i = 0; i < 3; i++) {
                CVectorPad p = firePos;
                p.x += -2.5f + 5.0f * RandFloat01();
                p.y += -2.5f + 5.0f * RandFloat01();
                CVectorPad vel;
                vel.x = 0.0f;
                vel.y = 0.0f;
                vel.z = 0.1f;
                CParticle_AddParticleColor(0.0f, 0x25, &p, &vel, 0, &effectColor, 0, 0, 0);
            }
        }
    }

    if (splashTime != 0 && m_snTimeInMilliseconds >= splashTime) {
        CVectorPad splashPos = m_matrix.pos;
        f32 waterZ = 0.0f;
        if (CWaterLevel_GetWaterLevel(splashPos.x, splashPos.y, splashPos.z, &waterZ, 0) != 0) {
            splashPos.z = waterZ;
        }
        if (splashPos.z >= 0.0f) {
            CVectorPad dir;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 0.1f;
            splashPos.z += 0.1f;
            AddObject(6.5f, 9, &splashPos, &dir, 0x9C4, &effectColor, 1);
        }
    }

    RwFrame* movingNode = m_aBoatNodes[BOAT_MOVING];
    if (movingNode == NULL) {
        return;
    }

    RwObject* atomic = NULL;
    RwFrameForAllObjects(movingNode, BoatWingObjectCB, &atomic);
    if (atomic == NULL) {
        return;
    }

    CObject* obj = new CObject();
    if (obj == NULL) {
        return;
    }
    typedef void (*SetModelIndexNoCreateFn)(CObject*, s32);
    ((SetModelIndexNoCreateFn)((void**)obj->m_vtable)[0x20 / 4])(obj, 0x13B);
    obj->RefModelInfo(m_nModelIndex);

    CMatrix* srcMatrix = static_cast<CMatrix*>(RwFrameGetLTM(movingNode));
    RwFrame* rwFrame = static_cast<RwFrame*>(RwFrameCreate());
    atomic = FUN_0039e3f8(atomic, 0);
    rwFrame->modelling = *srcMatrix;
    FUN_0039fb38(atomic, rwFrame);
    WaterLevel_SetRenderCallback(atomic, 0);
    FUN_002e56d8(atomic, 0);
    obj->AttachToRwObject(atomic);

    obj->m_bFlag44 = 1;
    obj->m_bFlag11 = 0;
    obj->m_bIsPickup = 0;
    obj->ObjectCreatedBy = TEMP_OBJECT;
    obj->m_fMass = 10.0f;
    obj->m_fTurnMass = 25.0f;
    obj->m_fAirResistance = 0.99f;
    obj->m_fElasticity = 0.1f;
    obj->m_fPercentSubmerged = 10.0f * 0.008f / 0.75f;
    CObject::nNoTempObjects++;
    obj->m_nEndOfLifeTime = m_snTimeInMilliseconds + 20000;

    CVectorPad objSpeed = m_vecFrictionMoveSpeed;
    if (m_matrix.at.z > 0.0f) {
        objSpeed.z = 0.3f;
    } else {
        objSpeed.z = 0.0f;
    }
    obj->SetFrictionMoveSpeed(objSpeed);

    CVectorPad objMoveSpeed;
    objMoveSpeed.x = m_vecMoveSpeed.x * 2.0f;
    objMoveSpeed.y = m_vecMoveSpeed.y * 2.0f;
    objMoveSpeed.z = m_vecMoveSpeed.z * 2.0f;
    objMoveSpeed.pad = 0.0f;
    obj->m_vecMoveSpeed = objMoveSpeed;
    obj->m_vecMoveSpeed.x = 0.5f;

    CVectorPad dist;
    dist.x = obj->m_matrix.pos.x - m_matrix.pos.x;
    dist.y = obj->m_matrix.pos.y - m_matrix.pos.y;
    dist.z = obj->m_matrix.pos.z - m_matrix.pos.z;
    dist.pad = 0.0f;
    dist.Normalise();
    if (m_matrix.at.z > 0.0f) {
        dist.x += m_matrix.at.x;
        dist.y += m_matrix.at.y;
        dist.z += m_matrix.at.z;
    }
    obj->m_matrix.pos.x += dist.x;
    obj->m_matrix.pos.y += dist.y;
    obj->m_matrix.pos.z += dist.z;
    CWorld_Add(obj);

    atomic = NULL;
    RwFrameForAllObjects(movingNode, BoatWingObjectCB, &atomic);
    if (atomic != NULL) {
        atomic->flags = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a3ac8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CBoat::ProcessPedEnterExit(CPed* ped, s32 door) {
    CAnimBlendAssociation* task = NULL;
    CPed* targetPed = NULL;

    if (m_vehType != 2) {
        if (gAnimManager == NULL) {
            CAnimManager_Alloc();
        }
        s32 anim = GetBikeEntryAnimId(this, 0);
        task = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, m_nUnk460, anim);
        CPed_SetVehicleAnim(ped, task);
        CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), OnEnterCarTaskComplete, ped);
        return;
    }

    if (m_nEntityStatus != 4) {
        if (ped->m_vehDoor == 0x14) {
            CPed* driver = m_pDriver;
            if (driver->m_nPedState == 0x37 &&
                (driver->m_nPedFlags0 & 0x4000000000000ULL) == 0) {
                if (gAnimManager == NULL) {
                    CAnimManager_Alloc();
                }
                task = CAnimManager_BlendAnimation(6.0f, gAnimManager, ped->m_pRwObject, m_nUnk460, 0xC4);
                CPed_SetVehicleAnim(ped, task);
                CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), OnEnterCarTaskComplete, ped);
                targetPed = m_pDriver;
            } else {
                QuitEnteringCar(ped);
            }
            goto tail;
        }
        if (static_cast<u32>(door - 2) < 2) {
            CPed* driver = m_pDriver;
            if (driver == NULL) {
                if (door == 2) {
                    goto shared_anim_index1;
                }
                goto shared_anim_index0;
            }
            if (driver->m_nPedState == 0x37 &&
                (driver->m_nPedFlags0 & 0x4000000000000ULL) == 0) {
                if (door == 2) {
                    if (gAnimManager == NULL) {
                        CAnimManager_Alloc();
                    }
                    task = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, 0, 0x76);
                    CPed_SetVehicleAnim(ped, task);
                } else {
                    if (gAnimManager == NULL) {
                        CAnimManager_Alloc();
                    }
                    task = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, 0, 0x77);
                    CPed_SetVehicleAnim(ped, task);
                }
                CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), OnJackCarTaskComplete, ped);
                targetPed = m_pDriver;
                m_nGettingInFlags = -1;
            } else {
                QuitEnteringCar(ped);
            }
            goto tail;
        }
        {
            if (CVehicle_GetPassenger(this, 0) == NULL) {
                if (door == 4) {
                    if (gAnimManager == NULL) {
                        CAnimManager_Alloc();
                    }
                    s32 anim = GetBikeEntryAnimId(this, 1);
                    task = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, m_nUnk460, anim);
                    CPed_SetVehicleAnim(ped, task);
                    goto passenger_null_attach;
                } else {
                    if (gAnimManager == NULL) {
                        CAnimManager_Alloc();
                    }
                    s32 anim = GetBikeEntryAnimId(this, 0);
                    task = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, m_nUnk460, anim);
                    CPed_SetVehicleAnim(ped, task);
                }
            passenger_null_attach:
                CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), OnEnterCarTaskComplete, ped);
            } else if (static_cast<CPed*>(CVehicle_GetPassenger(this, 0))->m_nPedState == 0x37 &&
                       (static_cast<CPed*>(CVehicle_GetPassenger(this, 0))->m_nPedFlags0 & 0x4000000000000ULL) == 0) {
                if (door == 4) {
                    if (gAnimManager == NULL) {
                        CAnimManager_Alloc();
                    }
                    task = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, 0, 0x76);
                    CPed_SetVehicleAnim(ped, task);
                } else {
                    if (gAnimManager == NULL) {
                        CAnimManager_Alloc();
                    }
                    task = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, 0, 0x77);
                    CPed_SetVehicleAnim(ped, task);
                }
                CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), OnJackCarTaskComplete, ped);
                targetPed = static_cast<CPed*>(CVehicle_GetPassenger(this, 0));
                m_nGettingInFlags = -1;
            } else {
                QuitEnteringCar(ped);
            }
            goto tail;
        }
    } else {
        if (ped->m_vehDoor == 0x14) {
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            task = CAnimManager_BlendAnimation(6.0f, gAnimManager, ped->m_pRwObject, m_nUnk460, 0xC4);
            goto assign_2fd838;
        }
        if (door == 2 || door == 4) {
            goto shared_anim_index1;
        }
        goto shared_anim_index0;
    }

shared_anim_index1:
    if (gAnimManager == NULL) {
        CAnimManager_Alloc();
    }
    {
        s32 anim = GetBikeEntryAnimId(this, 1);
        task = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, m_nUnk460, anim);
    }
assign_2fd838:
    CPed_SetVehicleAnim(ped, task);
    goto attach_2fd838;

shared_anim_index0:
    if (gAnimManager == NULL) {
        CAnimManager_Alloc();
    }
    {
        s32 anim = GetBikeEntryAnimId(this, 0);
        task = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, m_nUnk460, anim);
    }
    CPed_SetVehicleAnim(ped, task);

attach_2fd838:
    CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), OnEnterCarTaskComplete, ped);

tail:
    if (targetPed != NULL) {
        SetBeingDraggedFromCar(targetPed, this, ped->m_vehDoor, 0);
        if (CPed_IsGangMember(targetPed) != 0) {
            NotifyTargetPedJacked(targetPed, ped);
        }
        if (ped->m_nPedType == 6 && targetPed == static_cast<CPed*>(FindPlayerPed()) &&
            m_vehType == 6) {
            ped->m_nUnk91C = 1;
        }
        if (targetPed == m_pDriver && CVehicle_GetPassenger(this, 0) != NULL) {
            SetBeingDraggedFromCar(static_cast<CPed*>(CVehicle_GetPassenger(this, 0)), this, 0xB, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a4548);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CBoat::KnockOccupantsOff)
void CBoat::KnockOccupantsOff() {
    CPed* driver = m_pDriver;
    if (driver == NULL) {
        return;
    }
    const s32 state = driver->m_nPedState;
    if (state != 0x37) {
        return;
    }

    f32 dir[2];
    dir[0] = -m_vecFrictionMoveSpeed.x;
    dir[1] = -m_vecFrictionMoveSpeed.y;

    s32 piece = CPed_GetLocalDirectionOffset(driver, dir);
    if (m_pDriver != NULL && m_pDriver->m_nPedState == state) {
        CAutomobile_RemoveOccupant(this, 0x2A, static_cast<u32>(piece) & 0xFF, m_pDriver, 0);
    }

    void* passenger = CVehicle_GetPassenger(this, 0);
    if (passenger == NULL) {
        return;
    }
    if (piece == -10) {
        piece = CPed_GetLocalDirectionOffset(passenger, dir);
    }

    CPed* targetPassenger = static_cast<CPed*>(CVehicle_GetPassenger(this, 0));
    if (targetPassenger == NULL || targetPassenger->m_nPedState != 0x37) {
        return;
    }
    CAutomobile_RemoveOccupant(this, 0x2A, static_cast<u8>(piece), targetPassenger, 0);
}
#else
void FUN_001a4b20(void* boat) {
    u8* p = (u8*)boat;
    u8* driver = *(u8**)(p + 0x384);
    if (driver == NULL) {
        return;
    }
    s32 type = *(s32*)(driver + 0x8c4);
    if (type != 0x37) {
        return;
    }
    f32 dir[2];
    CVector* srcVec = (CVector*)(p + 0x140);
    CVector vec;
    vec.x = -srcVec->x;
    vec.y = -srcVec->y;
    vec.z = -srcVec->z;
    dir[0] = vec.x;
    dir[1] = vec.y;
    s32 piece = CPed_GetLocalDirectionOffset(driver, dir);
    u8* driver2 = *(u8**)(p + 0x384);
    if (driver2 != NULL && *(s32*)(driver2 + 0x8c4) == type) {
        CAutomobile_RemoveOccupant(boat, 0x2a, (u32)piece & 0xff, driver2, 0);
    }
    void* pass = CVehicle_GetPassenger(boat, 0);
    if (pass == NULL) {
        return;
    }
    if (piece == -10) {
        pass = CVehicle_GetPassenger(boat, 0);
        piece = CPed_GetLocalDirectionOffset(pass, dir);
    }
    u8* pass2 = (u8*)CVehicle_GetPassenger(boat, 0);
    if (pass2 == NULL) {
        return;
    }
    u8* pass2b = (u8*)CVehicle_GetPassenger(boat, 0);
    if (*(s32*)(pass2b + 0x8c4) != 0x37) {
        return;
    }
    CAutomobile_RemoveOccupant(boat, 0x2a, (u8)piece, CVehicle_GetPassenger(boat, 0), 0);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CBoat::DamageOccupants() {
    f32 damage = (m_fDamageImpulse * 800.0f) / m_fMass;
    if (m_nEntityStatus == 0) {
        damage *= 0.65f;
    } else if (m_nVehicleCreatedBy == 2) {
        damage *= 0.4f;
    }

    if (!m_bCanBeDamaged) {
        return;
    }

    if (m_nEntityStatus == 0) {
        GetPercentageProgress();
    }

    CVectorPad damageNormal = DamageNormal();
    f32 dir[2];
    dir[0] = -damageNormal.x;
    dir[1] = -damageNormal.y;

    CPed* driver = m_pDriver;
    if (driver == NULL || driver->m_nPedState != 0x37 || !(D_004864A4 < damage)) {
        return;
    }

    f32 coeff;
    if (0.85f < fabsf_ps2(DotProduct(damageNormal, m_matrix.up))) {
        f32 z = maxf_ps2(damageNormal.z, 0.0f);
        if (z < 0.85f) {
            z = 0.0f;
        }
        coeff = D_004864B0 + D_004864AC * z * z;
    } else {
        coeff = D_004864B0;
    }

    f32 atDot = DotProduct(damageNormal, m_matrix.at);
    f32 posDot = maxf_ps2(atDot, 0.0f);
    f32 negDot = atDot < 0.0f ? atDot : 0.0f;
    damage = damage * ((coeff * fabsf_ps2(DotProduct(damageNormal, m_matrix.up)) +
                        D_004864B4 * fabsf_ps2(DotProduct(damageNormal, m_matrix.right)) +
                        D_004864B8 * posDot) -
                       D_004864BC * negDot);

    if (!(D_004864A8 < damage)) {
        return;
    }

    s32 side = -10;
    driver = m_pDriver;
    if (driver != NULL) {
        side = CPed_GetLocalDirectionOffset(driver, dir);
        if (0.0f < driver->m_fHealth) {
            CPed_InflictDamage(D_004864C0 * damage, driver, m_pDamageEntity, 0x2A, 0,
                         static_cast<u8>(side), 0);
        }
        if (driver != NULL && driver->m_nPedState == 0x37) {
            CAutomobile_RemoveOccupant(this, 0x2A, static_cast<u8>(side), driver, 0);
        }
    }

    if (CVehicle_GetPassenger(this, 0) == NULL) {
        return;
    }
    if (side == -10) {
        CPed* passenger = static_cast<CPed*>(CVehicle_GetPassenger(this, 0));
        side = CPed_GetLocalDirectionOffset(passenger, dir);
    }
    CPed* passenger = static_cast<CPed*>(CVehicle_GetPassenger(this, 0));
    if (0.0f < passenger->m_fHealth) {
        CPed_InflictDamage(D_004864C0 * damage, static_cast<CPed*>(CVehicle_GetPassenger(this, 0)),
                     m_pDamageEntity, 0x2A, 0, static_cast<u8>(side), 0);
    }
    if (CVehicle_GetPassenger(this, 0) != NULL &&
        static_cast<CPed*>(CVehicle_GetPassenger(this, 0))->m_nPedState == 0x37) {
        CAutomobile_RemoveOccupant(this, 0x2A, static_cast<u8>(side),
                     static_cast<CPed*>(CVehicle_GetPassenger(this, 0)), 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a4c50);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CBoat::IsRoomForPedToLeaveCar)
bool CBoat::IsRoomForPedToLeaveCar(u32 component, CVectorPad* doorOffset) {
    CColPoint colPoint;
    CEntity* hitEntity = NULL;
    colPoint.m_vecPosition.x = 0.0f;
    colPoint.m_vecPosition.y = 0.0f;
    colPoint.m_vecPosition.z = 0.0f;

    CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
    CVectorPad seatPos;
    if (component == 9 || component == 11) {
        seatPos = mi->m_positions[5];
    } else {
        seatPos = mi->GetFrontSeatPosn();
    }
    if (component - 10 < 2) {
        seatPos.x = -seatPos.x;
    }
    seatPos = m_matrix * seatPos;

    CVectorPad doorPos;
    CPed_GetPositionToOpenCarDoor(&doorPos, this, component, 0);
    if (doorOffset != NULL) {
        CVectorPad off = *doorOffset;
        if (component - 8 < 2) {
            off.x = -off.x;
        }
        CVectorPad rotated = Multiply3x3(m_matrix, off);
        doorPos.x += rotated.x;
        doorPos.y += rotated.y;
        doorPos.z += rotated.z;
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
    f32 length = sqrtf_ps2(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    f32 scale = (length + 0.6f) / length;
    CVectorPad pedPos;
    pedPos.x = seatPos.x + diff.x * scale;
    pedPos.y = seatPos.y + diff.y * scale;
    pedPos.z = seatPos.z + diff.z * scale;

    if (CWorld::GetIsLineOfSightClear(&seatPos, &pedPos, 1, 0, 0, 1, 0, 0, 0, 1) == 0) {
        return false;
    }
    if (CWorld::TestSphereAgainstWorld(0.6f, &doorPos, this, 1, 1, 0, 1, 0, 0, 0, 1) != NULL) {
        return false;
    }

    s32 hitRoof = CWorld::ProcessVerticalLine(1000.0f, &doorPos, &colPoint, &hitEntity,
                                              1, 0, 0, 1, 0, 0, NULL, 1);
    f32 roofZ = colPoint.m_vecPosition.z;
    if (hitRoof != 0 && doorPos.z < roofZ && roofZ < doorPos.z + 0.6f) {
        return false;
    }

    f32 groundZ = 0.0f;
    if (!m_bIsInWater) {
        if (CWorld::ProcessVerticalLine(-1000.0f, &doorPos, &colPoint, &hitEntity,
                                        1, 0, 0, 1, 0, 0, NULL, 1) == 0) {
            return false;
        }
        groundZ = colPoint.m_vecPosition.z;
    } else {
        CWaterLevel_GetWaterLevel(doorPos.x, doorPos.y, doorPos.z, &groundZ, 0);
    }

    if (roofZ != 0.0f && roofZ < groundZ) {
        return false;
    }
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a5068);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CBoat::VehicleDamage)
void CBoat::VehicleDamage(f32 damage, u16 damagedPiece) {
    (void)damagedPiece;
    if (!m_bCanBeDamaged) {
        return;
    }
    if (m_bCollisionProof) {
        return;
    }
    if (m_nEntityStatus != STATUS_PLAYER && m_bOnlyDamagedByPlayer &&
        m_pDamageEntity != static_cast<CEntity*>(FindPlayerPed()) &&
        m_pDamageEntity != static_cast<CEntity*>(FindPlayerVehicle())) {
        return;
    }

    if (damage == 0.0f) {
        tHandlingData* handling = static_cast<tHandlingData*>(m_pHandlingData);
        damage = m_fDamageImpulse * handling->m_fCollisionDamageMultiplier;
    }

    if (m_nEntityStatus == STATUS_PLAYER && damage > 50.0f) {
        f32 freqValue = damage * 800.0f / m_fMass + 100.0f;
        if (freqValue > 250.0f) {
            freqValue = 250.0f;
        }
        u32 freq = static_cast<u32>(static_cast<s32>(freqValue)) & 0xFF;
        CPad* pad = CPad::GetPad(0);
        CPad_StartShake(pad, static_cast<s16>(40000 / freq), freq);
    }

    if (damage > 25.0f) {
        if (m_nEntityStatus != STATUS_WRECKED) {
            f32 prevHealth = m_fHealth;
            if (prevHealth >= 250.0f) {
                if (m_nEntityStatus == STATUS_PLAYER && GetPercentageProgress() >= 100.0f) {
                    damage *= 0.5f;
                }

                if (static_cast<void*>(this) == FindPlayerVehicle()) {
                    f32 scale = m_bTakeLessDamage ? 0.16666667f : 0.5f;
                    m_fHealth -= (damage - 25.0f) * scale;
                } else {
                    if (damage > 60.0f && m_pDriver != NULL) {
                        CPed_Say(m_pDriver, 0x91);
                    }
                    f32 scale = m_bTakeLessDamage ? 0.083333336f : 0.25f;
                    m_fHealth -= (damage - 25.0f) * scale;

                    if (m_bIsLawEnforcer &&
                        FindPlayerVehicle() != NULL &&
                        m_pDamageEntity == static_cast<CEntity*>(FindPlayerVehicle()) &&
                        m_nEntityStatus != STATUS_ABANDONED &&
                        m_vecFrictionMoveSpeed.MagnitudeSqr() <=
                            static_cast<CVehicle*>(FindPlayerVehicle())->m_vecFrictionMoveSpeed.MagnitudeSqr() &&
                        static_cast<CVehicle*>(FindPlayerVehicle())->m_vecFrictionMoveSpeed.MagnitudeSqr() > 0.1f) {
                        CPed_SetWantedLevelNoDrop(FindPlayerPed(), 1);
                    }
                }

                if (m_fHealth <= 0.0f && prevHealth > 0.0f) {
                    m_fHealth = 1.0f;
                    m_pSetOnFireEntity = m_pDamageEntity;
                }
            }
        }
    }

    if (m_vehType == 2) {
        DamageOccupants();
    }

    if (m_fHealth <= 460.0f && m_nEntityStatus != STATUS_WRECKED &&
        fabsf_ps2(m_matrix.pos.x - TheCamera.GetPosition().x) < 200.0f &&
        fabsf_ps2(m_matrix.pos.y - TheCamera.GetPosition().y) < 200.0f) {
        f32 speedSq = m_vecFrictionMoveSpeed.MagnitudeSqr();
        CVectorPad smokeDir;
        smokeDir.x = m_vecFrictionMoveSpeed.x * 0.8f;
        smokeDir.y = m_vecFrictionMoveSpeed.y * 0.8f;
        smokeDir.z = m_vecFrictionMoveSpeed.z * 0.8f;
        smokeDir.pad = 0.0f;

        CVectorPad smokePos;
        switch (m_nModelIndex) {
        case 0xD6:
            smokePos = CVectorPad(-2.1f, -2.0f, 0.6f);
            smokeDir.x -= m_matrix.right.x * 0.07f;
            smokeDir.y -= m_matrix.right.y * 0.07f;
            smokeDir.z -= m_matrix.right.z * 0.07f;
            break;
        case 0xD7:
        case 0x101:
        case 0x102:
            smokePos = CVectorPad(0.4f, -2.4f, 0.8f);
            smokeDir.x += m_matrix.right.x * 0.05f;
            smokeDir.y += m_matrix.right.y * 0.05f;
            smokeDir.z += m_matrix.right.z * 0.05f;
            smokeDir.z += m_vecFrictionMoveSpeed.z * 0.2f;
            break;
        case 0xE9:
            smokePos = CVectorPad(0.0f, 1.1f, 0.5f);
            smokeDir.x -= m_matrix.right.x * 0.08f;
            smokeDir.y -= m_matrix.right.y * 0.08f;
            smokeDir.z -= m_matrix.right.z * 0.08f;
            break;
        case 0x108:
            smokePos = CVectorPad(0.0f, -3.5f, 0.5f);
            smokeDir.x += m_matrix.right.x * 0.05f;
            smokeDir.y += m_matrix.right.y * 0.05f;
            smokeDir.z += m_matrix.right.z * 0.05f;
            smokeDir.z += m_vecFrictionMoveSpeed.z * 0.2f;
            break;
        case 0x115:
            smokePos = CVectorPad(0.2f, -3.5f, 0.8f);
            smokeDir.x += m_matrix.right.x * 0.05f;
            smokeDir.y += m_matrix.right.y * 0.05f;
            smokeDir.z += m_matrix.right.z * 0.05f;
            smokeDir.z += m_vecFrictionMoveSpeed.z * 0.2f;
            break;
        default:
            smokePos = CVectorPad(-1.5f, -0.5f, 1.2f);
            smokeDir.x -= m_matrix.right.x * 0.08f;
            smokeDir.y -= m_matrix.right.y * 0.08f;
            smokeDir.z -= m_matrix.right.z * 0.08f;
            break;
        }

        smokePos = m_matrix * smokePos;

        if (m_fHealth < 250.0f) {
            CVectorPad flameVel;
            flameVel.x = 0.0f;
            flameVel.y = 0.0f;
            flameVel.z = RandFloat01() * 0.07875f + 0.01125f;
            flameVel.pad = 0.0f;
            CParticle_AddParticle(0.9f, 0x1B, &smokePos, &flameVel, 0, 0, 0, 0, 0);

            CVectorPad smokePos2 = smokePos;
            smokePos2.x += RandFloat01() * 1.125f - 0.5625f;
            smokePos2.y += RandFloat01() * 1.125f - 0.5625f;
            smokePos2.z += RandFloat01() * 1.6875f + 0.5625f;
            CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
            CParticle_AddParticle(0.0f, 0x38, &smokePos2, &zeroVel, 0, 0, 0, 0, 0);

            m_fDamage += static_cast<f32>(FloatToInt(ms_fTimeStep * 20.0f));
            if (m_fDamage > 5000.0f) {
                typedef void (*BlowUpCarVirtualFn)(CBoat*, CEntity*, s32);
                union {
                    void* address;
                    BlowUpCarVirtualFn function;
                } blowUpCar;
                blowUpCar.address = reinterpret_cast<void**>(m_vtable)[0xA8 / 4];
                blowUpCar.function(this, m_pSetOnFireEntity, 0);
            }
        }

        if (speedSq < 0.25f &&
            ((static_cast<u64>(m_nRandomSeed) + static_cast<u32>(m_FrameCounter)) & 1) != 0) {
            CParticle_AddParticle(0.0f, 0x21, &smokePos, &smokeDir, 0, 0, 0, 0, 0);
        }
        if (speedSq < 0.25f && m_fHealth <= 390.0f) {
            smokeDir.x *= 1.25f;
            smokeDir.y *= 1.25f;
            smokeDir.z *= 1.25f;
            CParticle_AddParticle(0.0f, 0x37, &smokePos, &smokeDir, 0, 0, 0, 0, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a5648);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_001A5FDC);
INCLUDE_ASM("asm/nonmatchings/world2", func_001A6250);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (SetAmbientColourRGB)
void SetAmbientColourRGB(const f32* col) __asm__("FUN_001a6258");
void SetAmbientColourRGB(const f32* col) {
    const f32 scale = D_004864F8 * 255.0f;
    s32 red = FloatToInt(col[0] * scale);
    s32 green = FloatToInt(col[1] * scale);
    s32 blue = FloatToInt(col[2] * scale);
    D_004E5C08 = red * 0x10000 + green * 0x100 + blue;
}
#else
void FUN_001a6258(f32* col) {
    s32 r = FloatToInt(col[0] * (D_004864F8 * 255.0f));
    s32 g = FloatToInt(col[1] * (D_004864F8 * 255.0f));
    s32 b = FloatToInt(col[2] * (D_004864F8 * 255.0f));
    D_004E5C08 = r * 0x10000 + g * 0x100 + b;
}
#endif

INCLUDE_ASM("asm/nonmatchings/world2", func_001A6300);
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (SetLightsWithTimeOfDayColour)
void SetLightsWithTimeOfDayColour(void) {
    if (pAmbient != NULL) {
        if (D_0048653C == 0) {
            AmbientLightColourForFrame.red = gTimeCycle->m_fCurrentAmbientRed * CCoronas::LightsMult;
            AmbientLightColourForFrame.green = gTimeCycle->m_fCurrentAmbientGreen * CCoronas::LightsMult;
            AmbientLightColourForFrame.blue = gTimeCycle->m_fCurrentAmbientBlue * CCoronas::LightsMult;
        } else {
            AmbientLightColourForFrame.red = gTimeCycle->m_fCurrentAmbientRed_Bl * CCoronas::LightsMult;
            AmbientLightColourForFrame.green = gTimeCycle->m_fCurrentAmbientGreen_Bl * CCoronas::LightsMult;
            AmbientLightColourForFrame.blue = gTimeCycle->m_fCurrentAmbientBlue_Bl * CCoronas::LightsMult;
        }
        if (D_0048653C == 0) {
            AmbientLightColourForFrame_PedsCarsAndObjects.red = gTimeCycle->m_fCurrentAmbientRed_Obj * CCoronas::LightsMult;
            AmbientLightColourForFrame_PedsCarsAndObjects.green = gTimeCycle->m_fCurrentAmbientGreen_Obj * CCoronas::LightsMult;
            AmbientLightColourForFrame_PedsCarsAndObjects.blue = gTimeCycle->m_fCurrentAmbientBlue_Obj * CCoronas::LightsMult;
        } else {
            AmbientLightColourForFrame_PedsCarsAndObjects.red = gTimeCycle->m_fCurrentAmbientRed_Obj_Bl * CCoronas::LightsMult;
            AmbientLightColourForFrame_PedsCarsAndObjects.green = gTimeCycle->m_fCurrentAmbientGreen_Obj_Bl * CCoronas::LightsMult;
            AmbientLightColourForFrame_PedsCarsAndObjects.blue = gTimeCycle->m_fCurrentAmbientBlue_Obj_Bl * CCoronas::LightsMult;
        }
        if (D_004CD2E0 != 0 && CCullZones_CamNoRain() == 0) {
            AmbientLightColourForFrame_PedsCarsAndObjects.red = 1.0f;
            AmbientLightColourForFrame_PedsCarsAndObjects.green = 1.0f;
            AmbientLightColourForFrame_PedsCarsAndObjects.blue = 1.0f;
            AmbientLightColourForFrame.red = 1.0f;
            AmbientLightColourForFrame.green = 1.0f;
            AmbientLightColourForFrame.blue = 1.0f;
        }
        FUN_001a6258(&AmbientLightColourForFrame.red);
        World2Light(pAmbient)->m_color = AmbientLightColourForFrame;
    }
    if (pDirect != NULL) {
        D_004E5BD8.red = gTimeCycle->m_fCurrentDirectionalRed * CCoronas::LightsMult;
        D_004E5BD8.green = gTimeCycle->m_fCurrentDirectionalGreen * CCoronas::LightsMult;
        D_004E5BD8.blue = gTimeCycle->m_fCurrentDirectionalBlue * CCoronas::LightsMult;
        World2Light(pDirect)->m_color = D_004E5BD8;

        CVectorPad zAxis(0.0f, 0.0f, 1.0f);
        CVectorPad tangent = CrossProduct(
            zAxis,
            gTimeCycle->m_vecDir[gTimeCycle->m_nCurrentStoredValue]);
        tangent.Normalise();
        CVectorPad right = CrossProduct(
            tangent,
            gTimeCycle->m_vecDir[gTimeCycle->m_nCurrentStoredValue]);
        CMatrix mat;
        mat.at.x = -gTimeCycle->m_vecDir[gTimeCycle->m_nCurrentStoredValue].x;
        mat.at.y = -gTimeCycle->m_vecDir[gTimeCycle->m_nCurrentStoredValue].y;
        mat.at.z = -gTimeCycle->m_vecDir[gTimeCycle->m_nCurrentStoredValue].z;
        mat.right.x = right.x;
        mat.right.y = right.y;
        mat.right.z = right.z;
        mat.up.x = tangent.x;
        mat.up.y = tangent.y;
        mat.up.z = tangent.z;
        FUN_001b48d8(World2Light(pDirect)->m_pFrame, &mat, 0);
    }
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    u32 brightness = FUN_002af108(gpMenuPrefs);
    if (brightness > 0x100) {
        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        u32 b1 = FUN_002af108(gpMenuPrefs);
        f32 objectFactor = static_cast<f32>(b1) * 0.00390625f - 1.0f;
        objectFactor = (objectFactor + objectFactor) * 0.6f + 1.0f;

        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        u32 b2 = FUN_002af108(gpMenuPrefs);
        f32 ambientFactor = static_cast<f32>(b2) * 0.00390625f - 1.0f;
        ambientFactor = ambientFactor * 1.8f + 1.0f;

        f32 value;
        value = AmbientLightColourForFrame_PedsCarsAndObjects.red * objectFactor;
        if (value > 1.0f) value = 1.0f;
        AmbientLightColourForFrame_PedsCarsAndObjects.red = value;
        value = AmbientLightColourForFrame_PedsCarsAndObjects.green * objectFactor;
        if (value > 1.0f) value = 1.0f;
        AmbientLightColourForFrame_PedsCarsAndObjects.green = value;
        value = AmbientLightColourForFrame_PedsCarsAndObjects.blue * objectFactor;
        if (value > 1.0f) value = 1.0f;
        AmbientLightColourForFrame_PedsCarsAndObjects.blue = value;

        value = AmbientLightColourForFrame.red * ambientFactor;
        if (value > 1.0f) value = 1.0f;
        AmbientLightColourForFrame.red = value;
        value = AmbientLightColourForFrame.green * ambientFactor;
        if (value > 1.0f) value = 1.0f;
        AmbientLightColourForFrame.green = value;
        value = AmbientLightColourForFrame.blue * ambientFactor;
        if (value > 1.0f) value = 1.0f;
        AmbientLightColourForFrame.blue = value;

        value = AmbientLightColourForFrame.red * objectFactor;
        if (value > 1.0f) value = 1.0f;
        D_004E5BD8.red = value;
        value = AmbientLightColourForFrame.green * objectFactor;
        if (value > 1.0f) value = 1.0f;
        D_004E5BD8.green = value;
        value = AmbientLightColourForFrame.blue * objectFactor;
        if (value > 1.0f) value = 1.0f;
        D_004E5BD8.blue = value;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a6310);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (LightsCreate)
void LightsCreate(void) {
    RwRGBAReal col;
    pAmbient = FUN_0022c010(AllocMemory(sizeof(CWorld2Light)), 1);
    World2Light(pAmbient)->m_nFlags = 1;
    col.red = 0.25f;
    col.green = 0.25f;
    col.blue = 0.2f;
    World2Light(pAmbient)->m_color = col;

    pDirect = FUN_0022c010(AllocMemory(sizeof(CWorld2Light)), 0);
    World2Light(pDirect)->m_nFlags = 1;
    col.red = 1.0f;
    col.green = 0.85f;
    col.blue = 0.45f;
    World2Light(pDirect)->m_color = col;
    FUN_0022c068(2.0f, pDirect);
    RwFrame* frame = static_cast<RwFrame*>(RwFrameCreate());
    World2Light(pDirect)->m_pFrame = frame;
    f32 dir[3];
    dir[0] = 1.0f;
    dir[1] = 1.0f;
    dir[2] = 0.0f;
    FUN_001b4918(160.0f, frame, dir, 1);

    for (s32 i = 0; i < 3; i++) {
        D_004864D8[i] = FUN_0022c010(AllocMemory(sizeof(CWorld2Light)), 0);
        World2Light(D_004864D8[i])->m_nFlags = 0;
        col.red = 1.0f;
        col.green = 0.5f;
        col.blue = 0.0f;
        World2Light(D_004864D8[i])->m_color = col;
        FUN_0022c068(2.0f, D_004864D8[i]);
        frame = static_cast<RwFrame*>(RwFrameCreate());
        World2Light(D_004864D8[i])->m_pFrame = frame;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a6920);
#endif

#ifdef NON_MATCHING
void SetAmbientLightOnly(f32 val) {
    CWorld2Light* ambientLight = World2Light(pAmbient);
    CWorld2Light* directLight = World2Light(pDirect);
    RwRGBAReal col;
    col.red = val;
    col.green = val;
    col.blue = val;
    ambientLight->m_color = col;
    directLight->m_nFlags = 0;
}
#else
void FUN_001a6b30(f32 val) {
    RwRGBAReal col;
    col.red = val;
    col.green = val;
    col.blue = val;
    *(RwRGBAReal*)(D_004864D0 + 0x18) = col;
    D_004864D4[2] = 0;
}
#endif

#ifdef NON_MATCHING
void AddAnExtraDirectionalLight(f32 r, f32 g, f32 b, f32* dir) {
    f32 maxChannel = maxf_ps2(g, r);
    s32 strength = (s32)maxf_ps2(b, maxChannel);
    s32 lightIdx = -1;
    if (D_004864E4 < 3) {
        lightIdx = D_004864E4;
    } else {
        s32 minStrength = strength;
        for (s32 i = 0; i < 3; i++) {
            if (D_004E5C10[i] < minStrength) {
                minStrength = D_004E5C10[i];
                lightIdx = i;
            }
        }
    }
    if (lightIdx >= 0) {
        CWorld2Light* light = World2Light(D_004864D8[lightIdx]);
        RwRGBAReal col;
        col.red = r;
        col.green = g;
        col.blue = b;
        light->m_color = col;

        RwFrame* frame = light->m_pFrame;
        frame->modelling.at.x = -dir[0];
        frame->modelling.at.y = -dir[1];
        frame->modelling.at.z = -dir[2];
        RwFrameUpdateObjects(frame);

        light->m_nFlags = 1;
        D_004E5C10[lightIdx] = strength;
        s32 nextCount = D_004864E4 + 1;
        if (nextCount >= 3) {
            nextCount = 3;
        }
        D_004864E4 = nextCount;
    }
}
#else
__asm__(".balign 8\n");
void FUN_001a6b80(f32 r, f32 g, f32 b, f32* dir) {
    f32 maxc = maxf_ps2(g, r);
    s32 strength = (s32)maxf_ps2(b, maxc);
    s32 idx = -1;
    if (D_004864E4 < 3) {
        idx = D_004864E4;
    } else {
        s32 minStrength = strength;
        for (s32 i = 0; i < 3; i++) {
            if (D_004E5C10[i] < minStrength) {
                minStrength = D_004E5C10[i];
                idx = i;
            }
        }
    }
    if (idx >= 0) {
        RwRGBAReal col;
        col.red = r;
        col.green = g;
        col.blue = b;
        *(RwRGBAReal*)(D_004864D8[idx] + 0x18) = col;
        u8* frame = *(u8**)(D_004864D8[idx] + 4);
        CVector negDir;
        negDir.x = -dir[0];
        negDir.y = -dir[1];
        negDir.z = -dir[2];
        *(CVector*)(frame + 0x30) = negDir;
        RwFrameUpdateObjects(frame);
        D_004864D8[idx][2] = 1;
        D_004E5C10[idx] = strength;
        s32 next = D_004864E4 + 1;
        if (next >= 3) {
            next = 3;
        }
        D_004864E4 = next;
    }
}
#endif

#ifdef NON_MATCHING
void RemoveExtraDirectionalLights(void) {
    for (s32 i = 0; i < D_004864E4; i++) {
        World2Light(D_004864D8[i])->m_nFlags = 0;
    }
    D_004864E4 = 0;
}
#else
void FUN_001a6ce0(void) {
    for (s32 i = 0; i < D_004864E4; i++) {
        D_004864D8[i][2] = 0;
    }
    D_004864E4 = 0;
}
#endif

#ifdef NON_MATCHING
void SetAmbientAndDirectionalColours(f32 mult) {
    AmbientLightColour.red = AmbientLightColourForFrame.red * mult;
    AmbientLightColour.green = AmbientLightColourForFrame.green * mult;
    AmbientLightColour.blue = AmbientLightColourForFrame.blue * mult;
    DirectionalLightColour.red = DirectionalLightColourForFrame.red * mult;
    DirectionalLightColour.green = DirectionalLightColourForFrame.green * mult;
    DirectionalLightColour.blue = DirectionalLightColourForFrame.blue * mult;
    World2Light(pAmbient)->m_color = AmbientLightColour;
    World2Light(pDirect)->m_color = DirectionalLightColour;
}

void SetBrightMarkerColours(void) {
    AmbientLightColour.red = 0.6f;
    AmbientLightColour.green = 0.6f;
    AmbientLightColour.blue = 0.6f;
    DirectionalLightColour.red = DirectionalLightColourForFrame.red + (1.0f - DirectionalLightColourForFrame.red) * 0.4f;
    DirectionalLightColour.green = DirectionalLightColourForFrame.green + (1.0f - DirectionalLightColourForFrame.green) * 0.4f;
    DirectionalLightColour.blue = DirectionalLightColourForFrame.blue + (1.0f - DirectionalLightColourForFrame.blue) * 0.4f;
    World2Light(pAmbient)->m_color = AmbientLightColour;
    World2Light(pDirect)->m_color = DirectionalLightColour;
}
#else
void FUN_001a6d28(f32 mult) {
    D_004E5BE8.red = D_004E5BB8.red * mult;
    D_004E5BE8.green = D_004E5BB8.green * mult;
    D_004E5BE8.blue = D_004E5BB8.blue * mult;
    D_004E5BF8.red = D_004E5BD8.red * mult;
    D_004E5BF8.green = D_004E5BD8.green * mult;
    D_004E5BF8.blue = D_004E5BD8.blue * mult;
    *(RwRGBAReal*)(D_004864D0 + 0x18) = D_004E5BE8;
    *(RwRGBAReal*)(D_004864D4 + 0x18) = D_004E5BF8;
    __asm__ __volatile__("nop");
}

void FUN_001a6df0(void) {
    D_004E5BE8.red = 0.6f;
    D_004E5BE8.green = 0.6f;
    D_004E5BE8.blue = 0.6f;
    D_004E5BF8.red = D_004E5BD8.red + (1.0f - D_004E5BD8.red) * 0.4f;
    D_004E5BF8.green = D_004E5BD8.green + (1.0f - D_004E5BD8.green) * 0.4f;
    D_004E5BF8.blue = D_004E5BD8.blue + (1.0f - D_004E5BD8.blue) * 0.4f;
    *(RwRGBAReal*)(D_004864D0 + 0x18) = D_004E5BE8;
    *(RwRGBAReal*)(D_004864D4 + 0x18) = D_004E5BF8;
    __asm__ __volatile__("nop");
}
#endif

#ifdef NON_MATCHING
void RestoreWorldLights(void) {
    struct RpLightHeader {
        u8 pad00[0x18];
        RwRGBAReal color;
    };
    reinterpret_cast<RpLightHeader*>(pAmbient)->color = AmbientLightColourForFrame;
    FUN_001a6258(&AmbientLightColourForFrame.red);
    reinterpret_cast<RpLightHeader*>(pDirect)->color = D_004E5BD8;
}

void DeActivateDirectional(void) {
    pDirect[2] = 0;
}

void ActivateDirectional(void) {
    pDirect[2] = 1;
}
#else
void FUN_001a6ed0(void) {
    *(RwRGBAReal*)(D_004864D0 + 0x18) = D_004E5BB8;
    FUN_001a6258(&D_004E5BB8.red);
    *(RwRGBAReal*)(D_004864D4 + 0x18) = D_004E5BD8;
}

void FUN_001a6f50(void) {
    D_004864D4[2] = 0;
}

void FUN_001a6f60(void) {
    D_004864D4[2] = 1;
}
#endif

void FUN_001a6f78(void) {
    *(RwRGBAReal*)(pAmbient + 0x18) = D_004864E8;
    __asm__ __volatile__("nop");
}

#ifdef NON_MATCHING
void SetAmbientColours(void) {
    World2Light(pAmbient)->m_color = AmbientLightColourForFrame;
    FUN_001a6258(&AmbientLightColourForFrame.red);
}
#else
void FUN_001a6fb0(void) {
    *(RwRGBAReal*)(D_004864D0 + 0x18) = D_004E5BB8;
    FUN_001a6258(&D_004E5BB8.red);
}
#endif

void FUN_001a7000(void) {
    *(RwRGBAReal*)(pAmbient + 0x18) = AmbientLightColourForFrame_PedsCarsAndObjects;
    __asm__ __volatile__("nop");
}

#ifdef NON_MATCHING
void ResetLights(void) {
    CWorld2RenderManager* mgr = static_cast<CWorld2RenderManager*>(GetRenderManager());
    u32 pipeline = mgr->m_nPipeline;
    LightSet_SetAmbient(pipeline, 0, 0, 0);
    for (s32 i = 0; i < 4; i++) {
        LightSet_SetColor(pipeline, i, 0, 0, 0);
    }
}
#else
__asm__(".balign 8\n");
void FUN_001a7038(void) {
    u8* mgr = (u8*)FUN_00265880();
    u32 pipe = *(u32*)(mgr + 0x10);
    LightSet_SetAmbient(pipe, 0, 0, 0);
    s32 i = 0;
    do {
        LightSet_SetColor(pipe, i, 0, 0, 0);
        i++;
    } while (i != 4);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (ee-as delay-slot scheduling diff only)
void SetAmbientLightRenderState(u8* light, void* renderData) {
    (void)renderData;
    if (light == NULL) {
        return;
    }
    RwRGBAReal& col = World2Light(light)->m_color;
    u32 b = static_cast<u32>(FloatToInt(col.blue * 255.0f));
    u32 g = static_cast<u32>(FloatToInt(col.green * 255.0f));
    u32 r = static_cast<u32>(FloatToInt(col.red * 255.0f));
    CWorld2RenderManager* mgr =
        static_cast<CWorld2RenderManager*>(GetRenderManager());
    u32 pipeline = mgr->m_nPipeline;
    r = static_cast<u32>(FloatToInt(static_cast<f32>(r) * 1.6f));
    g = static_cast<u32>(FloatToInt(static_cast<f32>(g) * 1.6f));
    b = static_cast<u32>(FloatToInt(static_cast<f32>(b) * 1.6f));
    if (r > 0xFF) r = 0xFF;
    if (g > 0xFF) g = 0xFF;
    if (b > 0xFF) b = 0xFF;
    LightSet_SetAmbient(pipeline, r & 0xFF, g & 0xFF, b & 0xFF);
    LightSet_SetExtraColor(pipeline, 0xFF, 0xFF, 0xFF);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a70b0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only on clamping)
void SetDirectionalLightRenderState(u8* light, u8 index, void* renderData) {
    (void)renderData;
    CWorld2Light* pLight = World2Light(light);
    CMatrix* frameMatrix = static_cast<CMatrix*>(RwFrameGetLTM(pLight->m_pFrame));
    CVectorPad& at = frameMatrix->at;
    RwRGBAReal& col = pLight->m_color;
    u32 b = static_cast<u32>(FloatToInt(col.blue * 255.0f));
    u32 g = static_cast<u32>(FloatToInt(col.green * 255.0f));
    u32 r = static_cast<u32>(FloatToInt(col.red * 255.0f));
    if (b > 0xFF) b = 0xFF;
    if (r > 0xFF) r = 0xFF;
    if (g > 0xFF) g = 0xFF;
    CVector tmp;
    if (gTimeCycle->m_fExtraColourInter > 0.0f) {
        tmp.x = -D_00711730.x;
        tmp.y = -D_00711730.y;
        tmp.z = -D_00711730.z;
    } else {
        tmp.x = at.x;
        tmp.y = at.y;
        tmp.z = at.z;
    }
    CWorld2RenderManager* mgr =
        static_cast<CWorld2RenderManager*>(GetRenderManager());
    u32 pipeline = mgr->m_nPipeline;
    f32 dir[4];
    dir[0] = at.x;
    dir[1] = at.y;
    dir[2] = at.z;
    dir[3] = 1.0f;
    LightSet_SetDirection(pipeline, index, dir);
    LightSet_SetColor(pipeline, index, r & 0xFF, g & 0xFF, b & 0xFF);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a7260);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (slt/movn vs slti/movz clamp diff only)
void RenderAtomicLighting(u8* atomic, void* renderData) {
    RpAtomic* pAtomic = reinterpret_cast<RpAtomic*>(atomic);
    RpGeometry* geometry = static_cast<RpGeometry*>(pAtomic->m_pGeometry);
    u32 flags = geometry->m_nFlags;
    if ((flags & rpGEOMETRYLIGHT) != 0) {
        if ((World2Light(pDirect)->m_nFlags & 1) != 0) {
            SetAmbientLightRenderState(pAmbient, renderData);
            SetDirectionalLightRenderState(pDirect, 0, renderData);
            for (s32 i = 0; i < D_004864E4; i++) {
                SetDirectionalLightRenderState(
                    D_004864D8[i], static_cast<u8>(i + 1), renderData);
            }
        } else {
            SetAmbientLightRenderState(pAmbient, renderData);
        }
    } else if ((flags & rpGEOMETRYPRELIT) != 0) {
        World2Light(pAmbient)->m_color = D_004A6EE0;
        SetAmbientLightRenderState(pAmbient, renderData);
        if (D_004864CC != 0) {
            s32 rv = static_cast<s32>(gTimeCycle->m_fCurrentAmbientRed * 255.0f);
            u8 r = static_cast<u8>((rv < 0) ? 0 : (rv > 0xFF ? 0xFF : rv));
            s32 gv = static_cast<s32>(gTimeCycle->m_fCurrentAmbientGreen * 255.0f);
            u8 g = static_cast<u8>((gv < 0) ? 0 : (gv > 0xFF ? 0xFF : gv));
            s32 bv = static_cast<s32>(gTimeCycle->m_fCurrentAmbientBlue * 255.0f);
            u8 b = static_cast<u8>((bv < 0) ? 0 : (bv > 0xFF ? 0xFF : bv));
            CWorld2RenderManager* mgr =
                static_cast<CWorld2RenderManager*>(GetRenderManager());
            FUN_001cece8(mgr->m_pRenderState, r, g, b, 1, 1);
        }
        s32 r = FloatToInt(AmbientLightColourForFrame.red * 255.0f);
        s32 g = FloatToInt(AmbientLightColourForFrame.green * 255.0f);
        s32 b = FloatToInt(AmbientLightColourForFrame.blue * 255.0f);
        CWorld2RenderManager* mgr =
            static_cast<CWorld2RenderManager*>(GetRenderManager());
        FUN_001ced88(mgr->m_pRenderState,
                     static_cast<u8>(r), static_cast<u8>(g), static_cast<u8>(b));
    } else {
        ResetLights();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a73e0);
#endif

INCLUDE_ASM("asm/nonmatchings/world2", func_001A7650);

#ifdef NON_MATCHING
void AsciiToUnicode(const char* src, u16* dst) {
    while (*src != '\0') {
        *dst++ = static_cast<u16>(static_cast<u8>(*src++));
    }
    *dst = 0;
}
#else
void FUN_001a7660(const char* src, u16* dst) {
    while (*src != '\0') {
        *dst++ = (u16)(u8)*src++;
    }
    *dst = 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register diff only: a2 copy of src)
u16* UnicodeStrcat(u16* dst, u16* src) {
    u16* p = dst;
    while (*p != 0) {
        p++;
    }
    while (*src != 0) {
        *p++ = *src++;
    }
    *p = 0;
    return dst;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a7690);
#endif

#ifdef NON_MATCHING
u16* UnicodeStrcpy(u16* dst, u16* src) {
    u16* p = dst;
    while (*src != 0) {
        *p++ = *src++;
    }
    *p = 0;
    return dst;
}
#else
u16* FUN_001a76f8(u16* dst, u16* src) {
    u16* p = dst;
    while (*src != 0) {
        *p++ = *src++;
    }
    *p = 0;
    return dst;
}
#endif

#ifdef NON_MATCHING
u16* UnicodeStrcpyUpper(u16* dst, u16* src) {
    u16* p = dst;
    u16 ch = *src;
    while (ch != 0) {
        if (ch >= 'a' && ch <= 'z') {
            ch -= ('a' - 'A');
        }
        *p++ = ch;
        ch = *++src;
    }
    *p = 0;
    return dst;
}
#else
u16* FUN_001a7728(u16* dst, u16* src) {
    u16* p = dst;
    u16 c = *src;
    while (c != 0) {
        if (c >= 'a' && c <= 'z') {
            c = (u16)(c + 0xFFE0u);
            src++;
            *p = c;
        } else {
            *p = c;
            src++;
        }
        p++;
        c = *src;
    }
    *p = 0;
    return dst;
}
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
u16* ParseToken(u16* text, u8* colour, s32* flash, s32* bold) {
    u16* p = text + 1;
    D_004E5C20.m_nActive = 0;
    if ((D_004E5C20.m_nColorBits & 0xFFFFFF) != 0) {
        switch (*p) {
        case 'B':
            *bold ^= 1;
            break;
        case 'Y':
            colour[0] = 0xFF;
            colour[1] = 0xE3;
            colour[2] = 0x4F;
            break;
        case 'b':
            colour[0] = 0x4D;
            colour[1] = 0x9B;
            colour[2] = 0xD2;
            break;
        case 'f':
            *flash ^= 1;
            break;
        case 'g':
            colour[0] = 0xFF;
            colour[1] = 0x96;
            colour[2] = 0xE1;
            break;
        case 'h':
            colour[0] = 0xFF;
            colour[1] = 0xFF;
            colour[2] = 0xFF;
            break;
        case 'l':
            colour[0] = 0;
            colour[1] = 0;
            colour[2] = 0;
            break;
        case 'o':
            colour[0] = 0xE5;
            colour[1] = 0x7D;
            colour[2] = 0x7E;
            break;
        case 'p':
            colour[0] = 0x97;
            colour[1] = 0x52;
            colour[2] = 0xC5;
            break;
        case 'q':
            colour[0] = 0xC7;
            colour[1] = 0x90;
            colour[2] = 0xCB;
            break;
        case 'r':
            colour[0] = 0xAE;
            colour[1] = 0x00;
            colour[2] = 0x00;
            break;
        case 't':
            colour[0] = 0x56;
            colour[1] = 0xD4;
            colour[2] = 0x92;
            break;
        case 'w':
            colour[0] = 0xE1;
            colour[1] = 0xE1;
            colour[2] = 0xE1;
            break;
        case 'x':
            colour[0] = 0x84;
            colour[1] = 0x92;
            colour[2] = 0xC5;
            break;
        case 'y':
            colour[0] = 0xFF;
            colour[1] = 0xFF;
            colour[2] = 0x00;
            break;
        default:
            break;
        }
    }
    while (*p != '~') {
        p++;
    }
    return p + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", func_001A7778);
#endif
#ifdef NON_MATCHING
u16* ParseTextColourTag(u16* text) {
    u16* p = text + 1;
    D_004E5C20.m_nActive = 0;
    if ((D_004E5C20.m_nColorBits & 0xFFFFFF) != 0) {
        switch (*p) {
        case 'B':
            D_004E5C20.m_nToggle20 = (D_004E5C20.m_nToggle20 == 0);
            break;
        case 'b':
            D_004E5C20.m_nRed = 0x1B;
            D_004E5C20.m_nGreen = 0x59;
            D_004E5C20.m_nBlue = 0x82;
            D_004E5C20.m_nActive = 1;
            break;
        case 'f':
            D_004E5C20.m_nToggle1F = (D_004E5C20.m_nToggle1F == 0);
            if (!D_004E5C20.m_nToggle1F) {
                D_004E5C20.m_nFlag03 = 0xFF;
            }
            break;
        case 'g':
            D_004E5C20.m_nRed = 0xFF;
            D_004E5C20.m_nGreen = 0x96;
            D_004E5C20.m_nBlue = 0xE1;
            D_004E5C20.m_nActive = 1;
            break;
        case 'h':
            D_004E5C20.m_nRed = 0xFF;
            D_004E5C20.m_nGreen = 0xFF;
            D_004E5C20.m_nBlue = 0xFF;
            D_004E5C20.m_nActive = 1;
            break;
        case 'l':
            D_004E5C20.m_nRed = 0;
            D_004E5C20.m_nGreen = 0;
            D_004E5C20.m_nBlue = 0;
            D_004E5C20.m_nActive = 1;
            break;
        case 'o':
            D_004E5C20.m_nRed = 0xE5;
            D_004E5C20.m_nGreen = 0x7D;
            D_004E5C20.m_nBlue = 0x7E;
            D_004E5C20.m_nActive = 1;
            break;
        case 'p':
            D_004E5C20.m_nRed = 0xA8;
            D_004E5C20.m_nGreen = 0x6E;
            D_004E5C20.m_nBlue = 0xFC;
            D_004E5C20.m_nActive = 1;
            break;
        case 'q':
            D_004E5C20.m_nRed = 0xC7;
            D_004E5C20.m_nGreen = 0x90;
            D_004E5C20.m_nBlue = 0xCB;
            D_004E5C20.m_nActive = 1;
            break;
        case 'r':
            D_004E5C20.m_nRed = 0xFF;
            D_004E5C20.m_nGreen = 0x48;
            D_004E5C20.m_nBlue = 0x4D;
            D_004E5C20.m_nActive = 1;
            break;
        case 't':
            D_004E5C20.m_nRed = 0x56;
            D_004E5C20.m_nGreen = 0xD4;
            D_004E5C20.m_nBlue = 0x92;
            D_004E5C20.m_nActive = 1;
            break;
        case 'w':
            D_004E5C20.m_nRed = 0xE1;
            D_004E5C20.m_nGreen = 0xE1;
            D_004E5C20.m_nBlue = 0xE1;
            D_004E5C20.m_nActive = 1;
            break;
        case 'x':
            D_004E5C20.m_nRed = 0x84;
            D_004E5C20.m_nGreen = 0x92;
            D_004E5C20.m_nBlue = 0xC5;
            D_004E5C20.m_nActive = 1;
            break;
        case 'y':
            D_004E5C20.m_nRed = 0xFF;
            D_004E5C20.m_nGreen = 0xE3;
            D_004E5C20.m_nBlue = 0x4F;
            D_004E5C20.m_nActive = 1;
            break;
        default:
            break;
        }
    }
    while (*p != '~') {
        p++;
    }
    return p + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", func_001A7930);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_001A7B28);
