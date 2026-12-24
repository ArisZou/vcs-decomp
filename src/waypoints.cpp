#include "common.h"
#include "CVector.h"
#include "CEntity.h"
#include "CAutomobile.h"
#include "cAudioManager.h"
#include "CModelInfo.h"
#include "CCollision.h"
#include "CPool.h"
#include "CCamera.h"
#include "CTimeCycle.h"
#include "RwTexture.h"
#include "CRunningScript.h"
#include "waypoints.h"

typedef struct {
    u8 b[4];
} Unaligned4;

typedef struct {
    Unaligned4 v;
    u8 pad[12];
} Unaligned4Pad;

struct CPickup {
    CVectorPad m_vecPos;       // 0x00
    u8 m_pad10[0x10];          // 0x10..0x1F
    CEntity* m_pObject;        // 0x20
    u8 m_pad24[0x1C];          // 0x24..0x3F
};

extern "C" {

// External functions
void* FUN_0038e9f8(void*, void*, void*);
f32 FUN_001b56c0(void*, void*);
void FUN_001b5740(void*, void*, f32);
s32 FloatToInt(f32) __asm__("FUN_0030c984");
s8 FUN_002a7120(f32, f32, void*, u32);
s32 FUN_002a7560(void*, s32);
void FUN_002a7658(void*, s32);
u32 GetSampleInfoUnk08(void*, s32) __asm__("FUN_0010df48");
void* StlPoolAlloc(u32) __asm__("FUN_0046fc98");
void StlPoolFree(void*, u32) __asm__("FUN_0046fcf0");
void FUN_0046fd90(void*, void*);
void FUN_0047b5a8(void*, void*, void*, void*);
void* FUN_004766a8(void*);
void* FUN_00476eb8(void*, void*, void*, void*);
void* AllocMemory(u32) __asm__("FUN_002bd148");
void FreeMemory(void*) __asm__("FUN_002bd1a8");
void* MemMoveBytes(void*, const void*, s32) __asm__("FUN_0045cebc");
void ZeroMemory(void*, s32, u32) __asm__("FUN_0045cfb8");
f32 CWorld_FindGroundZForCoord(f32, f32) __asm__("FUN_00196778");
void FUN_0017c438(f32, f32, f32);
void FUN_0017c4e0(s32);
f32 GameSin(f32) __asm__("FUN_0044a2d0");
f32 GameCos(f32) __asm__("FUN_0044a0e0");
f32 CVectorAtan2(f32, f32) __asm__("FUN_0044a648");
f32 FloorF(f32) __asm__("FUN_0044a1e8");
f32 NormaliseAngle(f32) __asm__("FUN_00369178");
f32 FUN_0011b088(f32, f32, u32);
void RwRenderStateSet(s32, s32) __asm__("FUN_00175198");
void FlushWaterRenderBatch(s32) __asm__("FUN_002719f8");
void CRunningScript_CollectParameters(void*, void*, s16, void*) __asm__("FUN_00254b90");
s32 CRunningScript_CollectNextParameterWithoutIncreasingPC(void*, u32) __asm__("FUN_00254dc8");
void CRunningScript_StoreParameters(void*, void*, s16) __asm__("FUN_00254f70");
void CRadar_Alloc(void) __asm__("FUN_00471a48");
s32 CRadar_GetActualBlipArrayIndex(void*, s32) __asm__("FUN_00110e78");
void FUN_00111128(void*, f32);
s32 FUN_00114f00(void*, s32, void*, s32, s32);
s32 FUN_00115150(void*, s32, void*, s32, s32);
s32 FUN_001151e0(void*, s32, s32, s32, s32);
void FUN_001153b0(void*, s32);
void FUN_00115430(void*);
void FUN_001154c8(void*, s32, s32);
void FUN_00115518(void*, s32, s32);
void FUN_00115590(void*, s32, s32);
void FUN_001155e8(void*, s32, s32);
void FUN_00115650(void*, s32, s32);
void CVehiclePool_GetAt(void*, s32) __asm__("FUN_004717d0");
void CPedPool_GetAt(void*, s32) __asm__("FUN_00471788");
void CObjectPool_GetAt(void*, s32) __asm__("FUN_00471818");
s32 CPickups_GetActualPickupIndex(s32) __asm__("FUN_001e2ce0");
s32 CPool_GetObjectIndex(void*, void*) __asm__("FUN_00472e20");

// External data
extern u8 D_0047B310[];
extern u8 func_0047B320[];
extern u8 func_00473B58[];
extern u8 func_0047B330[];
extern u8 func_00472510[];
extern u8 func_00470CA0[];
extern u8 func_00479810[];
extern u8 D_004865C8[];
extern s32 D_004874E0;
extern u32 D_00487504;
extern void* ms_pPedPool __asm__("D_00487A94");
extern s32* ms_pVehiclePool __asm__("D_00487A98");
extern void* ms_pObjectPool __asm__("D_00487AA4");
extern f32 aWakeAlphaFade[] __asm__("D_004887D0");
extern f32 TextureWakeAddU __asm__("D_004887E0");
extern f32 TextureWakeAddV __asm__("D_004887E4");
extern f32 D_004887E8;
extern f32 D_004887EC;
extern s32 CGame_currArea __asm__("D_00489F7C");
extern void* gRadar __asm__("D_0048F548");
extern u32 D_004B86A0[];
extern const char D_004B8798[];
extern const char D_004B87A8[];
extern const char D_004B87B8[];
extern s32 ms_numModelInfos __asm__("D_004CD10C");
extern f32 ms_fTimeStep __asm__("D_004CD110");
extern s32 m_CodePause __asm__("D_004CD11C");
extern s32 m_UserPause __asm__("D_004CD2AC");
extern f32 WindClipped __asm__("D_004CD42C");
extern u8 SampleManager[] __asm__("D_004CDA08");
extern CPickup CPickups_aPickUps[] __asm__("D_004EA740");
extern s32 ScriptParams[] __asm__("D_0050DEF8");
extern u8 AudioManager[] __asm__("D_00514A90");
extern u8 D_006EDEC0[];
extern u8* gNetworkSession __asm__("D_006EDF34");
extern s32 D_006EDFB8;
extern u8 D_006F3BA0;
extern u8 D_006F3BA8;
extern u8 D_006F3BB0;
extern RwIm3DVertexStub TempBufferRenderVertices[] __asm__("D_00709650");
extern s16 TempBufferRenderIndexList[] __asm__("D_0070C650");
extern s32 TempBufferIndicesStored __asm__("D_0070CE50");
extern s32 TempBufferVerticesStored __asm__("D_0070CE54");
extern const char* gScriptCommandNames[] __asm__("D_0072A590");
extern CVehicle* apFrameWakeGeneratingBoats[] __asm__("D_00742B60");

static inline f32 Sqrt(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline cVehicleAudioState* GetVehicleAudioState(CVehicle* veh) {
    cVehicleAudioHandling* audioHandling = reinterpret_cast<cVehicleAudioHandling*>(veh->m_pHandlingData);
    cVehicleAudioState* audioState = audioHandling->m_pAudioState;
    if (audioState == NULL) {
        Unaligned4Pad key;
        u8 outFlags[16];
        key.v = *reinterpret_cast<Unaligned4*>(audioHandling->m_aUnk0A);
        audioState = static_cast<cVehicleAudioState*>(FUN_0038e9f8(audioHandling, &key, outFlags));
        audioHandling->m_pAudioState = audioState;
        audioHandling->m_nUnk04 = outFlags[0];
    }
    return audioState;
}

static inline cVehicleAudioState* GetVehicleAudioStateData(CVehicle* veh) {
    return GetVehicleAudioState(veh);
}

static inline f32 Fabs(f32 x) {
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

static inline f32 LoadFpuConst(f32 v) {
    __asm__("nop" : "+f"(v));
    return v;
}

static inline CRadar* GetRadar(void) {
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    return (CRadar*)gRadar;
}

static inline f32 GetScriptFloatParam(s32 index) {
    union {
        s32 integer;
        f32 real;
    } value;
    value.integer = ScriptParams[index];
    return value.real;
}

// Forward declarations for internal functions
sWaypointManager* InitWaypointManager(sWaypointManager* mgr) __asm__("FUN_003590a8");
u32 AddWaypoint(sWaypointManager* mgr, u32 type, const CVector* pos, const CVector* dir,
                const CVector* right, f32 f2A, u32 flags, f32 f32Val, u32 unk36, u32 unk3A) __asm__("FUN_00359128");
s32 UsesSiren(cAudioManager* audioMgr, const cVehicleParams* params) __asm__("FUN_00358fe8");
void RemoveWaypointByData(sWaypointManager* mgr, const sWaypointData* data, u32 type) __asm__("FUN_003597a8");
void MarkWaypointHit(sWaypointManager* mgr, s32 key) __asm__("FUN_00359380");
void RemoveWaypoint(sWaypointManager* mgr, s32 key) __asm__("FUN_00359450");
void RemoveWaypointEntry(sWaypointManager* mgr, u32 type, u32 id) __asm__("FUN_003596e0");
void AddWaypointEntry(sWaypointManager* mgr, const sWaypointData* data, u16 id) __asm__("FUN_003597d0");
void SetWaypointManagerUnk24(sWaypointManager* mgr, u32 value) __asm__("FUN_00359a00");
sWaypointEntry* InitWaypointEntry(sWaypointEntry* entry, u16 id, u16 type,
                                  const CVectorPad* pos, const CVectorPad* dir, const CVectorPad* right,
                                  f32 f40, u32 flags, f32 f48, u32 unk4C, u32 unk50) __asm__("FUN_00359a08");
void RegisterWaypointScriptCommands(s32 enabled, s32 command) __asm__("FUN_00359b38");
void UpdateBoatWakes(f32 windAddUV, f32 angle) __asm__("FUN_00359bc0");
void RenderBoatWakes(void) __asm__("FUN_00359d08");
void RenderWakeSegment(f32*, f32*, f32*, f32*, f32*, f32*, f32*, f32*, f32*) __asm__("FUN_0035a358");
void FillBoatList(void) __asm__("FUN_0035abd8");
void DecayWakeTrail(CWaypointTrail* trail) __asm__("FUN_0035ae48");
void UpdateWakeTrail(CWaypointTrail* trail, CVehicle* vehicle) __asm__("FUN_0035aeb8");
s32 ScriptRemoveBlip(CRunningScript* script) __asm__("FUN_0035b038");
s32 ScriptChangeBlipColour(CRunningScript* script) __asm__("FUN_0035b0d8");
s32 ScriptChangeBlipBrightness(CRunningScript* script) __asm__("FUN_0035b148");
s32 ScriptChangeBlipDisplay(CRunningScript* script) __asm__("FUN_0035b310");
s32 ScriptAddBlipForCar(CRunningScript* script) __asm__("FUN_0035b380");
s32 ScriptAddBlipForChar(CRunningScript* script) __asm__("FUN_0035b498");
s32 ScriptAddBlipForObject(CRunningScript* script) __asm__("FUN_0035b5b0");
s32 ScriptAddBlipForCoord(CRunningScript* script) __asm__("FUN_0035b6c8");
s32 ScriptChangeBlipScale(CRunningScript* script) __asm__("FUN_0035b840");
s32 ScriptAddSpriteBlipForContactPoint(CRunningScript* script) __asm__("FUN_0035b8b0");
s32 ScriptAddSpriteBlipForCoord(CRunningScript* script) __asm__("FUN_0035ba30");
s32 ScriptAddShortRangeSpriteBlipForCoord(CRunningScript* script) __asm__("FUN_0035bbb0");
s32 ScriptAddBlipForPickup(CRunningScript* script) __asm__("FUN_0035bd30");
s32 ScriptAddShortRangeSpriteBlipForContactPoint(CRunningScript* script) __asm__("FUN_0035be70");

#ifdef NON_MATCHING
} // extern "C"

void cAudioManager::ProcessVehicle(CVehicle* veh) {
    cVehicleAudioHandling* audioHandling = static_cast<cVehicleAudioHandling*>(veh->m_pHandlingData);
    if (audioHandling->m_nUnk03 == static_cast<s32>(*reinterpret_cast<u16*>(gNetworkSession + 0x3c))) {
        return;
    }

    cVehicleParams params;
    params.m_VehicleType = -1;
    params.m_bDistanceCalculated = 0;
    params.m_fDistance = 0.0f;
    params.m_pVehicle = NULL;
    params.m_pTransmission = NULL;
    params.m_nIndex = 0;
    params.m_fVelocityChange = 0.0f;

    switch (CGame_currArea) {
    case 0:
    case 2:
    case 4:
    case 13:
    case 14:
    case 15:
    case 16:
        break;
    default:
        return;
    }

    s16 modelId = veh->m_nModelIndex;
    CVehicleModelInfo* modelInfo = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(modelId));
    cTransmission* transmission = static_cast<cTransmission*>(modelInfo->m_pHandlingData);

    m_sQueueSample.m_vecPos = veh->m_matrix.pos;
    params.m_bDistanceCalculated = 0;
    params.m_fDistance = FUN_001b56c0(this, &m_sQueueSample.m_vecPos);
    params.m_pTransmission = transmission;
    params.m_nIndex = modelId - 0xaa;
    params.m_pVehicle = veh;

    cVehicleAudioState* audioState = GetVehicleAudioStateData(veh);
    params.m_fVelocityChange = Sqrt(
        audioState->m_vecVelocity.x * audioState->m_vecVelocity.x +
        audioState->m_vecVelocity.y * audioState->m_vecVelocity.y +
        audioState->m_vecVelocity.z * audioState->m_vecVelocity.z);

    VehicleTypeCheckFunc checkType = audioHandling->m_pTypeCheckTable[3];
    if (checkType(audioHandling, D_0047B310)) {
        params.m_VehicleType = 0;
    } else if (checkType(audioHandling, func_0047B320)) {
        params.m_VehicleType = 6;
    } else if (checkType(audioHandling, func_00473B58)) {
        params.m_VehicleType = 1;
    } else if (checkType(audioHandling, func_0047B330)) {
        params.m_VehicleType = 4;
    } else if (checkType(audioHandling, func_00472510)) {
        params.m_VehicleType = 5;
    } else if (checkType(audioHandling, func_00470CA0)) {
        params.m_VehicleType = 8;
    } else if (checkType(audioHandling, func_00479810)) {
        params.m_VehicleType = 9;
    }

    if (params.m_VehicleType == 0) {
        UpdateGasPedalAudio(veh, 0);
        if (ProcessVehicleRoadNoise(params) != 0) {
            ProcessReverseGear(params);
            ProcessVehicleSkidding(params);
            ProcessVehicleBurstTyre(params);
            ProcessVehicleHorn(params);
            ProcessVehicleSirenOrAlarm(params);
            ProcessVehicleEngine(params);
            ProcessEngineDamage(params);
            ProcessVehicleDoors(params);
        }
    } else {
        if (params.m_VehicleType != 6) {
            return;
        }
        UpdateGasPedalAudio(veh, 6);
        if (ProcessVehicleRoadNoise(params) != 0) {
            ProcessVehicleSkidding(params);
            ProcessVehicleHorn(params);
            ProcessVehicleSirenOrAlarm(params);
            ProcessEngineDamage(params);
            ProcessVehicleEngine(params);
            ProcessVehicleBurstTyre(params);
        }
    }
    veh->m_fAudioVelocityChange = params.m_fVelocityChange;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00356448);
#endif

#ifdef NON_MATCHING
void cAudioManager::UpdateGasPedalAudio(CVehicle* veh, s32 vehType) {
    (void)vehType;
    cVehicleAudioState* audioState = GetVehicleAudioStateData(veh);
    f32 current = veh->m_fGasPedalAudio;
    f32 target = Fabs(audioState->m_fGasPedal);
    if (current < target) {
        current = MinF(target, current + 0.09f);
    } else {
        current = MaxF(target, current - 0.07f);
    }
    veh->m_fGasPedalAudio = current;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00356808);
#endif

#ifdef NON_MATCHING
s32 cAudioManager::ProcessVehicleEngine(cVehicleParams& params) {
    bool isMoped = false;
    bool isGolfCart = false;
    f32 traction = 0.0f;
    u32 freq = 0;
    u8 vol;
    u8 currentGear;
    f32 modificator;

    if (params.m_fDistance >= 1369.0f) {
        return 0;
    }

    FUN_001b5740(this, &params.m_bDistanceCalculated, params.m_fDistance);

    cTransmission* transmission = params.m_pTransmission;
    if (transmission != NULL) {
        CVehicle* veh = params.m_pVehicle;
        switch (veh->m_nModelIndex) {
        case -0x3C9:
        case -0x3C8:
        case 0xE5:
            isMoped = true;
            currentGear = transmission->m_nNumberOfGears;
            break;
        case -0x3E8:
        case 0xAE:
        case 0xB8:
        case 0xD0:
            isGolfCart = true;
            currentGear = transmission->m_nNumberOfGears;
            break;
        default:
            currentGear = GetVehicleAudioStateData(veh)->m_nCurrentGear;
            break;
        }

        u32 wheelsOnGround;
        u32 wheelsOnGroundPrev;
        switch (params.m_VehicleType) {
        case 0:
            wheelsOnGround = 4;
            wheelsOnGroundPrev = 4;
            break;
        case 6:
            wheelsOnGround = 2;
            wheelsOnGroundPrev = 2;
            break;
        default:
            return 1;
        }

        f32* gasPedalAudioPtr = &params.m_pVehicle->m_fGasPedalAudio;
        if (wheelsOnGround > 0) {
            if (GetVehicleAudioStateData(params.m_pVehicle)->m_bIsHandbrakeOn != 0 && (!isMoped || !isGolfCart)) {
                if (params.m_fVelocityChange == 0.0f) {
                    traction = 0.9f;
                }
            } else if (GetVehicleAudioStateData(params.m_pVehicle)->m_nStatus == STATUS_SIMPLE || isMoped || isGolfCart) {
                traction = 0.0f;
            } else {
                switch (params.m_pTransmission->m_nDriveType) {
                case '4':
                    if (params.m_VehicleType == 6) {
                        for (u8 i = 0; i < 2; i++) {
                            if (GetVehicleAudioStateData(params.m_pVehicle)->m_aWheelState[i] == WHEEL_STATE_SPINNING) {
                                traction += 0.1f;
                            }
                        }
                    } else {
                        for (u8 i = 0; i < 4; i++) {
                            if (GetVehicleAudioStateData(params.m_pVehicle)->m_aWheelState[i] == WHEEL_STATE_SPINNING) {
                                traction += 0.05f;
                            }
                        }
                    }
                    break;
                case 'F':
                    if (params.m_VehicleType == 6) {
                        if (GetVehicleAudioStateData(params.m_pVehicle)->m_nFrontLeftWheelState == WHEEL_STATE_SPINNING) {
                            traction += 0.2f;
                        }
                    } else {
                        if (GetVehicleAudioStateData(params.m_pVehicle)->m_nFrontLeftWheelState == WHEEL_STATE_SPINNING) {
                            traction += 0.1f;
                        }
                        if (GetVehicleAudioStateData(params.m_pVehicle)->m_nFrontRightWheelState == WHEEL_STATE_SPINNING) {
                            traction += 0.1f;
                        }
                    }
                    break;
                case 'R':
                    if (params.m_VehicleType == 6) {
                        if (GetVehicleAudioStateData(params.m_pVehicle)->m_nRearLeftWheelState == WHEEL_STATE_SPINNING) {
                            traction += 0.2f;
                        }
                    } else {
                        if (GetVehicleAudioStateData(params.m_pVehicle)->m_nRearLeftWheelState == WHEEL_STATE_SPINNING) {
                            traction += 0.1f;
                        }
                        if (GetVehicleAudioStateData(params.m_pVehicle)->m_nRearRightWheelState == WHEEL_STATE_SPINNING) {
                            traction += 0.1f;
                        }
                    }
                    break;
                default:
                    break;
                }
            }

            cTransmission* trans = params.m_pTransmission;
            if (trans->m_fMaxVelocity > 0.0f) {
                if (isMoped || isGolfCart) {
                    modificator = MinF(Fabs(params.m_fVelocityChange / trans->m_fMaxVelocity), 1.0f);
                } else if (currentGear > 0) {
                    f32 relativeGearChange = MinF(
                        (params.m_fVelocityChange - trans->m_aGears[currentGear].m_fShiftDownVelocity) / trans->m_fMaxVelocity * 2.5f,
                        1.0f);
                    if (traction == 0.0f &&
                        GetVehicleAudioStateData(params.m_pVehicle)->m_nStatus != STATUS_SIMPLE &&
                        params.m_fVelocityChange < params.m_pTransmission->m_aGears[1].m_fShiftUpVelocity) {
                        traction = 0.7f;
                    }
                    modificator = traction * (*gasPedalAudioPtr) * 0.95f + (1.0f - traction) * relativeGearChange;
                } else {
                    modificator = MinF(
                        1.0f - Fabs((params.m_fVelocityChange - trans->m_aGears[0].m_fShiftDownVelocity) / trans->m_fMaxReverseVelocity),
                        1.0f);
                }
            } else {
                modificator = 0.0f;
            }
        } else {
            if (wheelsOnGroundPrev > 0) {
                *gasPedalAudioPtr *= 0.4f;
            }
            modificator = *gasPedalAudioPtr;
        }

        if (currentGear == 0 && wheelsOnGround != 0) {
            if (params.m_VehicleType == 6) {
                freq = 22050;
            } else {
                freq = FloatToInt(modificator * 13000.0f) + 14000;
            }
        } else {
            freq = FloatToInt(modificator * 18000.0f) + 14000 + currentGear * 1200;
        }

        if (modificator < 0.75f) {
            vol = static_cast<u8>(static_cast<s32>(modificator * 20.0f + 90.0f));
        } else {
            vol = 0x69;
        }
    } else {
        modificator = traction;
        vol = 0x5A;
    }

    if (isGolfCart) {
        vol = static_cast<u8>(static_cast<s32>(modificator * 100.0f));
        freq = FloatToInt(modificator * 2130.0f) + 0x10AE;
        m_sQueueSample.m_nCounter = 2;
    }

    m_sQueueSample.m_nVolume = static_cast<u8>(FUN_002a7120(37.0f, m_sQueueSample.m_fDistance, this, vol));
    if (m_sQueueSample.m_nVolume == 0) {
        return 1;
    }

    if (isGolfCart) {
        m_sQueueSample.m_nSampleIndex = 0x4A;
        m_sQueueSample.m_nBankIndex = 0;
        m_sQueueSample.m_nFrequency = freq + (m_sQueueSample.m_nEntityIndex * 20) % 100;
    } else {
        s16 modelId = params.m_pVehicle->m_nModelIndex;
        CVehicleModelInfo* modelInfo = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(modelId));
        u8 bank = modelInfo->m_nBank;
        bool useIdle = false;
        if (GetVehicleAudioStateData(params.m_pVehicle)->m_nStatus == STATUS_SIMPLE) {
            if (modificator < 0.02f) {
                useIdle = true;
            }
        } else {
            if (GetVehicleAudioStateData(params.m_pVehicle)->m_fGasPedal < 0.02f) {
                useIdle = true;
            }
        }
        if (useIdle) {
            m_sQueueSample.m_nSampleIndex = D_004B86A0[(bank - 4) * 2];
            freq = FloatToInt(modificator * 10000.0f) + 22050;
            m_sQueueSample.m_nCounter = 52;
        } else {
            m_sQueueSample.m_nSampleIndex = modelInfo->m_nAccelerationSampleIndex;
            m_sQueueSample.m_nCounter = 2;
        }
        m_sQueueSample.m_nBankIndex = 0;
        m_sQueueSample.m_nFrequency = freq + (m_sQueueSample.m_nEntityIndex * 100) % 1000;
    }

    m_sQueueSample.m_bIs2D = 0;
    m_sQueueSample.m_nPriority = 3;
    if (m_sQueueSample.m_nSampleIndex == 0x40 || m_sQueueSample.m_nSampleIndex == 0x57) {
        m_sQueueSample.m_nFrequency >>= 1;
    }
    m_sQueueSample.m_nLoopCount = 0;
    m_sQueueSample.m_fSpeedMultiplier = 6.0f;
    m_sQueueSample.m_MaxDistance = 37.0f;
    m_sQueueSample.m_bStatic = 0;
    m_sQueueSample.m_nFramesToPlay = 8;
    m_sQueueSample.m_bReflections = 0;
    FUN_002a7658(AudioManager, 0);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003568c8);
#endif

#ifdef NON_MATCHING
s32 cAudioManager::ProcessReverseGear(cVehicleParams& params) {
    if (params.m_fDistance >= 900.0f) {
        return 0;
    }

    CVehicle* veh = params.m_pVehicle;
    if (veh->m_nModelIndex == -0x3E8) {
        return 1;
    }

    cVehicleAudioState* audioState = GetVehicleAudioStateData(veh);
    if (audioState->m_fGasPedal >= 0.0f) {
        audioState = GetVehicleAudioStateData(params.m_pVehicle);
        if (audioState->m_nCurrentGear != 0) {
            return 1;
        }
    }

    FUN_001b5740(this, &params.m_bDistanceCalculated, params.m_fDistance);
    f32 modificator = Fabs(params.m_fVelocityChange / params.m_pTransmission->m_fMaxReverseVelocity);

    u8 vol = static_cast<u8>(static_cast<s32>(modificator * 24.0f));
    m_sQueueSample.m_nVolume = static_cast<u8>(FUN_002a7120(30.0f, m_sQueueSample.m_fDistance, this, vol));
    if (m_sQueueSample.m_nVolume == 0) {
        return 1;
    }

    audioState = GetVehicleAudioStateData(params.m_pVehicle);
    if (audioState->m_fGasPedal < 0.0f) {
        m_sQueueSample.m_nCounter = 0x3D;
        m_sQueueSample.m_nSampleIndex = 0xF0;
    } else {
        m_sQueueSample.m_nCounter = 0x3E;
        m_sQueueSample.m_nSampleIndex = 0xF1;
    }

    m_sQueueSample.m_nBankIndex = 0;
    m_sQueueSample.m_bIs2D = 0;
    m_sQueueSample.m_nPriority = 3;
    m_sQueueSample.m_nFrequency = FloatToInt(modificator * 6000.0f) + 0x1B58;
    m_sQueueSample.m_bReflections = 0;
    m_sQueueSample.m_nLoopCount = 0;
    m_sQueueSample.m_bStatic = 0;
    m_sQueueSample.m_fSpeedMultiplier = 3.0f;
    m_sQueueSample.m_MaxDistance = 30.0f;
    m_sQueueSample.m_nFramesToPlay = 5;
    FUN_002a7658(AudioManager, 0);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003573e8);
#endif

#ifdef NON_MATCHING
f32 cAudioManager::GetVehicleDriveWheelSkidValue(CVehicle* veh, s32 wheelState, f32 gasPedalAudio, cTransmission* transmission, f32 velocityChange) {
    f32 relativeVelChange = 0.0f;
    switch (wheelState) {
    case WHEEL_STATE_SPINNING:
        if (gasPedalAudio > 0.4f) {
            relativeVelChange = (gasPedalAudio - 0.4f) * 1.6666666f * 0.75f;
        }
        break;
    case WHEEL_STATE_SKIDDING:
        relativeVelChange = MinF(Fabs(velocityChange) / transmission->m_fMaxVelocity, 1.0f);
        break;
    case WHEEL_STATE_FIXED: {
        f32 relativeVel = gasPedalAudio;
        if (relativeVel > 0.4f) {
            relativeVel = (gasPedalAudio - 0.4f) * 1.6666666f;
        }
        f32 velChange = Fabs(velocityChange);
        if (velChange > 0.04f) {
            relativeVelChange = MinF(velChange / transmission->m_fMaxVelocity, 1.0f);
        }
        if (relativeVel > relativeVelChange) {
            relativeVelChange = relativeVel;
        }
        break;
    }
    default:
        break;
    }

    cVehicleAudioState* audioState = GetVehicleAudioStateData(veh);
    f32 turnSkid = MinF(Fabs(audioState->m_vecAcceleration.z) * 20.0f, 1.0f);
    return MaxF(turnSkid, relativeVelChange);
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00357658);
#endif

#ifdef NON_MATCHING
f32 cAudioManager::GetVehicleNonDriveWheelSkidValue(CVehicle* veh, s32 wheelState, cTransmission* transmission, f32 velocityChange) {
    f32 relativeVelChange = 0.0f;
    if (wheelState == WHEEL_STATE_SKIDDING) {
        relativeVelChange = MinF(Fabs(velocityChange) / transmission->m_fMaxVelocity, 1.0f);
    }

    cVehicleAudioState* audioState = GetVehicleAudioStateData(veh);
    f32 turnSkid = MinF(Fabs(audioState->m_vecAcceleration.z) * 20.0f, 1.0f);
    return MaxF(turnSkid, relativeVelChange);
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00357818);
#endif

#ifdef NON_MATCHING
s32 cAudioManager::ProcessVehicleSkidding(cVehicleParams& params) {
    if (params.m_fDistance >= 1600.0f) {
        return 0;
    }

    u8 wheelsOnGround = 0;
    u32 numWheels;
    if (params.m_VehicleType == 0) {
        for (s32 i = 0; i < 4; i++) {
            cVehicleAudioState* audioState = GetVehicleAudioStateData(params.m_pVehicle);
            if (audioState->m_abWheelsOnGround[i] != 0) {
                wheelsOnGround++;
            }
        }
        numWheels = 4;
    } else if (params.m_VehicleType == 6) {
        for (s32 i = 0; i < 2; i++) {
            cVehicleAudioState* audioState = GetVehicleAudioStateData(params.m_pVehicle);
            if (audioState->m_abWheelsOnGround[i] != 0) {
                wheelsOnGround++;
            }
        }
        numWheels = 2;
    } else {
        return 1;
    }

    f32 gasPedalAudio = params.m_pVehicle->m_fGasPedalAudio;
    if (wheelsOnGround != 0) {
        FUN_001b5740(this, &params.m_bDistanceCalculated, params.m_fDistance);
        f32 skidVal = 0.0f;
        f32 newSkidVal = 0.0f;
        for (u32 i = 0; i < numWheels; i++) {
            cVehicleAudioState* audioState = GetVehicleAudioStateData(params.m_pVehicle);
            s32 wheelState = audioState->m_aWheelState[i];
            if (wheelState == WHEEL_STATE_NORMAL) {
                continue;
            }
            cTransmission* transmission = params.m_pTransmission;
            s8 driveType = transmission->m_nDriveType;
            bool isDriveWheel = false;
            switch (driveType) {
            case '4':
                isDriveWheel = true;
                break;
            case 'F':
                isDriveWheel = (i == 0 || i == 2);
                break;
            case 'R':
                isDriveWheel = (i == 1 || i == 3);
                break;
            default:
                break;
            }
            if (isDriveWheel) {
                newSkidVal = GetVehicleDriveWheelSkidValue(params.m_pVehicle, wheelState, gasPedalAudio, transmission, params.m_fVelocityChange);
            } else if (driveType == 'F' || driveType == 'R') {
                newSkidVal = GetVehicleNonDriveWheelSkidValue(params.m_pVehicle, wheelState, transmission, params.m_fVelocityChange);
            }
            if (skidVal < newSkidVal) {
                skidVal = newSkidVal;
            }
        }

        if (skidVal > 0.0f) {
            u8 vol = static_cast<u8>(FUN_002a7120(40.0f, m_sQueueSample.m_fDistance, this, static_cast<u8>(static_cast<s32>(skidVal * 55.0f))));
            m_sQueueSample.m_nVolume = vol;
            if (vol != 0) {
                m_sQueueSample.m_nCounter = 3;
                u8 surface = GetVehicleAudioStateData(params.m_pVehicle)->m_nSurfaceTouched;
                switch (surface) {
                case SURFACE_GRASS:
                case SURFACE_HEDGE:
                    m_sQueueSample.m_nSampleIndex = 0xef;
                    m_sQueueSample.m_nFrequency = FloatToInt(skidVal * 13000.0f + 35000.0f);
                    m_sQueueSample.m_nVolume >>= 2;
                    if (m_sQueueSample.m_nVolume == 0) {
                        return 1;
                    }
                    break;
                case SURFACE_GRAVEL:
                case SURFACE_MUD_DRY:
                case SURFACE_SAND:
                case SURFACE_WATER:
                case SURFACE_SAND_BEACH:
                    m_sQueueSample.m_nSampleIndex = 0xaf;
                    m_sQueueSample.m_nFrequency = FloatToInt(skidVal * 3000.0f + 5000.0f);
                    break;
                default:
                    m_sQueueSample.m_nSampleIndex = 0x104;
                    s32 freq = FloatToInt(skidVal * 5000.0f + 11000.0f);
                    m_sQueueSample.m_nFrequency = freq;
                    if (params.m_VehicleType == 6) {
                        m_sQueueSample.m_nFrequency = freq + 2000;
                    }
                    break;
                }
                m_sQueueSample.m_bReflections = 0;
                m_sQueueSample.m_nBankIndex = 0;
                m_sQueueSample.m_bIs2D = 0;
                m_sQueueSample.m_nLoopCount = 0;
                m_sQueueSample.m_bStatic = 0;
                m_sQueueSample.m_nPriority = 8;
                m_sQueueSample.m_fSpeedMultiplier = 3.0f;
                m_sQueueSample.m_MaxDistance = 40.0f;
                m_sQueueSample.m_nFramesToPlay = 3;
                FUN_002a7658(AudioManager, 0);
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003578e0);
#endif

#ifdef NON_MATCHING
s32 cAudioManager::ProcessVehicleRoadNoise(cVehicleParams& params) {
    if (params.m_fDistance >= 4900.0f) {
        return 0;
    }

    u8 wheelsOnGround = 0;
    switch (params.m_VehicleType) {
    case 0:
        for (s32 i = 0; i < 4; i++) {
            cVehicleAudioState* audioState = GetVehicleAudioStateData(params.m_pVehicle);
            if (audioState->m_abWheelsOnGround[i] != 0) {
                wheelsOnGround++;
            }
        }
        break;
    case 6:
        for (s32 i = 0; i < 2; i++) {
            cVehicleAudioState* audioState = GetVehicleAudioStateData(params.m_pVehicle);
            if (audioState->m_abWheelsOnGround[i] != 0) {
                wheelsOnGround++;
            }
        }
        break;
    default:
        wheelsOnGround = 4;
        break;
    }

    if (params.m_pTransmission == NULL) {
        return 1;
    }
    if (wheelsOnGround == 0) {
        return 1;
    }

    f32 absVel = Fabs(params.m_fVelocityChange);
    if (absVel <= 0.0f) {
        return 1;
    }

    FUN_001b5740(this, &params.m_bDistanceCalculated, params.m_fDistance);
    f32 modifier = MinF(absVel / (params.m_pTransmission->m_fMaxVelocity * 0.5f), 1.0f);
    u8 vol = static_cast<u8>(static_cast<s32>(modifier * 30.0f));
    m_sQueueSample.m_nVolume = static_cast<u8>(FUN_002a7120(70.0f, m_sQueueSample.m_fDistance, this, vol));
    if (m_sQueueSample.m_nVolume != 0) {
        m_sQueueSample.m_nCounter = 0;
        m_sQueueSample.m_nPriority = 3;
        m_sQueueSample.m_nBankIndex = 0;
        m_sQueueSample.m_bIs2D = 0;

        cVehicleAudioState* audioState = GetVehicleAudioStateData(params.m_pVehicle);
        if (audioState->m_nSurfaceTouched == SURFACE_WATER) {
            m_sQueueSample.m_nSampleIndex = 0x14;
            m_sQueueSample.m_nFrequency = ((u32)(0x17A2 * vol) / 0x1E) + 0x3E80;
        } else {
            m_sQueueSample.m_nSampleIndex = 0xF4;
            u32 baseFreq = (u32)GetSampleInfoUnk08(SampleManager, 0xF4);
            m_sQueueSample.m_nFrequency = ((baseFreq * 3) >> 2) + FloatToInt((m_sQueueSample.m_fDistance * (1.0f / 140.0f)) * (f32)baseFreq);
        }

        m_sQueueSample.m_bReflections = 0;
        m_sQueueSample.m_nLoopCount = 0;
        m_sQueueSample.m_bStatic = 0;
        m_sQueueSample.m_fSpeedMultiplier = 6.0f;
        m_sQueueSample.m_MaxDistance = 70.0f;
        m_sQueueSample.m_nFramesToPlay = 4;
        FUN_002a7658(AudioManager, 0);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00357d90);
#endif

#ifdef NON_MATCHING
s32 cAudioManager::ProcessEngineDamage(cVehicleParams& params) {
    if (params.m_fDistance >= 900.0f) {
        return 0;
    }

    CVehicle* veh = params.m_pVehicle;
    if (veh->m_nModelIndex == -0x3E8) {
        return 1;
    }

    cVehicleAudioState* audioState = GetVehicleAudioStateData(veh);
    if (audioState->m_nStatus == STATUS_WRECKED) {
        return 1;
    }

    audioState = GetVehicleAudioStateData(params.m_pVehicle);
    if (audioState->m_fHealth >= 390.0f) {
        return 1;
    }

    u8 vol;
    audioState = GetVehicleAudioStateData(params.m_pVehicle);
    if (audioState->m_fHealth < 250.0f) {
        m_sQueueSample.m_nSampleIndex = 0x44;
        m_sQueueSample.m_nPriority = 7;
        m_sQueueSample.m_nFrequency = GetSampleInfoUnk08(SampleManager, 0x44);
        vol = 0x3C;
    } else {
        m_sQueueSample.m_nSampleIndex = 0xDC;
        m_sQueueSample.m_nPriority = 7;
        m_sQueueSample.m_nFrequency = 0x6978;
        vol = 0x1E;
    }

    FUN_001b5740(this, &params.m_bDistanceCalculated, params.m_fDistance);
    m_sQueueSample.m_nVolume = static_cast<u8>(FUN_002a7120(30.0f, m_sQueueSample.m_fDistance, this, vol));
    if (m_sQueueSample.m_nVolume != 0) {
        m_sQueueSample.m_MaxDistance = 30.0f;
        m_sQueueSample.m_bReflections = 0;
        m_sQueueSample.m_nBankIndex = 0;
        m_sQueueSample.m_bIs2D = 0;
        m_sQueueSample.m_nLoopCount = 0;
        m_sQueueSample.m_bStatic = 0;
        m_sQueueSample.m_nCounter = 0x1C;
        m_sQueueSample.m_fSpeedMultiplier = 2.0f;
        m_sQueueSample.m_nFramesToPlay = 3;
        FUN_002a7658(AudioManager, 0);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00358110);
#endif

#ifdef NON_MATCHING
s32 cAudioManager::ProcessVehicleDoors(cVehicleParams& params) {
    if (params.m_fDistance >= 1600.0f) {
        return 0;
    }

    FUN_001b5740(this, &params.m_bDistanceCalculated, params.m_fDistance);
    for (u8 i = 0; i < 6; i++) {
        cVehicleAudioState* audioState = GetVehicleAudioStateData(params.m_pVehicle);
        if (audioState->m_anDoorStatus[i] != DOOR_STATUS_SWINGING) {
            continue;
        }

        audioState = GetVehicleAudioStateData(params.m_pVehicle);
        f32 doorAngle = audioState->m_aDoors[i].m_fAngle;
        cVehicleAudioHandling* audioHandling = static_cast<cVehicleAudioHandling*>(params.m_pVehicle->m_pHandlingData);
        f32 closedAngle = audioHandling->m_aDoorHandling[i].m_fClosedAngle;
        if (!(doorAngle > closedAngle)) {
            if (!(doorAngle < audioState->m_fDoorAngleLimit)) {
                continue;
            }
        }

        audioState = GetVehicleAudioStateData(params.m_pVehicle);
        f32 vel = Fabs(audioState->m_aDoors[i].m_fVelAngle);
        if (vel <= 0.0035f) {
            continue;
        }
        if (vel > 0.3f) {
            vel = 0.3f;
        }

        u8 vol = static_cast<u8>(static_cast<s32>(vel * (100.0f / 0.3f)));
        m_sQueueSample.m_nVolume = static_cast<u8>(FUN_002a7120(40.0f, m_sQueueSample.m_fDistance, this, vol));
        if (m_sQueueSample.m_nVolume != 0) {
            m_sQueueSample.m_nCounter = i + 6;
            u32 sampleIdx = (m_anRandomTable[1] & 3) + 0x63;
            m_sQueueSample.m_nSampleIndex = sampleIdx;
            m_sQueueSample.m_nFrequency = GetSampleInfoUnk08(SampleManager, sampleIdx) + FUN_002a7560(this, 1000);
            m_sQueueSample.m_nBankIndex = 0;
            m_sQueueSample.m_bIs2D = 0;
            m_sQueueSample.m_nPriority = 10;
            m_sQueueSample.m_nLoopCount = 1;
            m_sQueueSample.m_fSpeedMultiplier = 1.0f;
            m_sQueueSample.m_MaxDistance = 40.0f;
            m_sQueueSample.m_bStatic = 1;
            m_sQueueSample.m_bReflections = 1;
            FUN_002a7658(AudioManager, 0);
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00358358);
#endif

#ifdef NON_MATCHING
s32 cAudioManager::ProcessVehicleBurstTyre(cVehicleParams& params) {
    if (params.m_fDistance >= 900.0f) {
        return 0;
    }

    bool wheelBurst = false;
    if (params.m_VehicleType == 0) {
        for (u8 i = 0; i < 4; i++) {
            cVehicleAudioState* audioState = GetVehicleAudioStateData(params.m_pVehicle);
            if (audioState->m_aWheelState[i] == WHEEL_STATE_SPINNING) {
                audioState = GetVehicleAudioStateData(params.m_pVehicle);
                if (audioState->m_abWheelsOnGround[i] != 0) {
                    wheelBurst = true;
                    break;
                }
            }
        }
    } else if (params.m_VehicleType == 6) {
        for (u8 i = 0; i < 2; i++) {
            cVehicleAudioState* audioState = GetVehicleAudioStateData(params.m_pVehicle);
            if (audioState->m_aWheelState[i] == WHEEL_STATE_SPINNING) {
                audioState = GetVehicleAudioStateData(params.m_pVehicle);
                if (audioState->m_abWheelsOnGround[i] != 0) {
                    wheelBurst = true;
                    break;
                }
            }
        }
    } else {
        return 1;
    }

    if (!wheelBurst) {
        return 1;
    }

    f32 modifier = MinF(Fabs(params.m_fVelocityChange) / (params.m_pTransmission->m_fMaxVelocity * 0.3f), 1.0f);
    if (modifier > 0.01f) {
        FUN_001b5740(this, &params.m_bDistanceCalculated, params.m_fDistance);
        u8 vol = static_cast<u8>(static_cast<s32>(modifier * 100.0f));
        m_sQueueSample.m_nVolume = static_cast<u8>(FUN_002a7120(30.0f, m_sQueueSample.m_fDistance, this, vol));
        if (m_sQueueSample.m_nVolume != 0) {
            m_sQueueSample.m_nCounter = 0x5F;
            m_sQueueSample.m_nSampleIndex = 0x11B;
            m_sQueueSample.m_nBankIndex = 0;
            m_sQueueSample.m_bIs2D = 0;
            m_sQueueSample.m_nPriority = 5;
            m_sQueueSample.m_nFrequency = FloatToInt(modifier * 5500.0f) + 8000;
            m_sQueueSample.m_nLoopCount = 0;
            m_sQueueSample.m_fSpeedMultiplier = 2.0f;
            m_sQueueSample.m_MaxDistance = 30.0f;
            m_sQueueSample.m_bStatic = 0;
            m_sQueueSample.m_bReflections = 0;
            m_sQueueSample.m_nFramesToPlay = 3;
            FUN_002a7658(AudioManager, 0);
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00358628);
#endif

#ifdef NON_MATCHING
s32 cAudioManager::ProcessVehicleHorn(cVehicleParams& params) {
    if (params.m_fDistance >= 1600.0f) {
        return 0;
    }

    u32 pattern = 0;
    CVehicle* veh = params.m_pVehicle;
    if (veh->m_nModelIndex == 0xF4 || veh->m_nModelIndex == 0xE3) {
        return 1;
    }

    cVehicleAudioState* state = GetVehicleAudioStateData(veh);
    if (state->m_nCarHornTimer == 0) {
        return 1;
    }

    state = GetVehicleAudioStateData(params.m_pVehicle);
    if (state->m_nStatus != 0) {
        state = GetVehicleAudioStateData(params.m_pVehicle);
        if (state->m_nCarHornTimer >= 0x2D) {
            state = GetVehicleAudioStateData(params.m_pVehicle);
            state->m_nCarHornTimer = 0x2C;
        }

        state = GetVehicleAudioStateData(params.m_pVehicle);
        if (state->m_nCarHornTimer == 0x2C) {
            pattern = (m_sQueueSample.m_nEntityIndex + m_FrameCounter) & 7;
        }

        state = GetVehicleAudioStateData(params.m_pVehicle);
        if (D_004865C8[pattern * 0x2C + (0x2C - state->m_nCarHornTimer)] == 0) {
            return 1;
        }
    }

    FUN_001b5740(this, &params.m_bDistanceCalculated, params.m_fDistance);
    m_sQueueSample.m_nVolume = static_cast<u8>(FUN_002a7120(40.0f, m_sQueueSample.m_fDistance, this, 0x50));

    s16 modelId = params.m_pVehicle->m_nModelIndex;
    CVehicleModelInfo* modelInfo = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(modelId));

    if (m_sQueueSample.m_nVolume == 0) {
        return 1;
    }

    m_sQueueSample.m_nCounter = 4;
    m_sQueueSample.m_nPriority = 2;
    m_sQueueSample.m_nSampleIndex = modelInfo->m_nHornSample;
    m_sQueueSample.m_nBankIndex = 0;
    m_sQueueSample.m_bIs2D = 0;
    m_sQueueSample.m_fSpeedMultiplier = 5.0f;
    m_sQueueSample.m_MaxDistance = 40.0f;
    m_sQueueSample.m_nFrequency = modelInfo->m_nHornFrequency;
    m_sQueueSample.m_bReflections = 0;
    m_sQueueSample.m_nLoopCount = 0;
    m_sQueueSample.m_bStatic = 0;
    m_sQueueSample.m_nFramesToPlay = 4;
    FUN_002a7658(AudioManager, 0);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003589b0);
#endif

#ifdef NON_MATCHING
s32 cAudioManager::ProcessVehicleSirenOrAlarm(cVehicleParams& params) {
    if (params.m_fDistance >= 12100.0f) {
        return 0;
    }

    cVehicleAudioState* state = GetVehicleAudioStateData(params.m_pVehicle);
    if (state->m_bSirenOrAlarm == 0) {
        return 1;
    }

    FUN_001b5740(this, &params.m_bDistanceCalculated, params.m_fDistance);
    state = GetVehicleAudioStateData(params.m_pVehicle);
    u8 vol = state->m_bIsDrowning ? 0x14 : 0x50;
    m_sQueueSample.m_nVolume = static_cast<u8>(FUN_002a7120(110.0f, m_sQueueSample.m_fDistance, this, vol));

    s16 modelId = params.m_pVehicle->m_nModelIndex;
    CVehicleModelInfo* modelInfo = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(modelId));

    if (m_sQueueSample.m_nVolume == 0) {
        return 1;
    }

    m_sQueueSample.m_nCounter = 5;
    if (UsesSiren(this, &params) == 0) {
        m_sQueueSample.m_nSampleIndex = modelInfo->m_nHornSample;
        m_sQueueSample.m_nFrequency = modelInfo->m_nHornFrequency;
    } else {
        if (params.m_pVehicle->m_nEntityStatus == STATUS_ABANDONED) {
            return 1;
        }
        state = GetVehicleAudioStateData(params.m_pVehicle);
        if (state->m_nCarHornTimer != 0 && params.m_nIndex != 0x18 && params.m_nIndex != 0x4A) {
            m_sQueueSample.m_nSampleIndex = 0x101;
            if (params.m_nIndex == 0x17) {
                m_sQueueSample.m_nFrequency = 0x317C;
            } else {
                m_sQueueSample.m_nFrequency = GetSampleInfoUnk08(SampleManager, 0x101);
            }
            m_sQueueSample.m_nCounter = 0x3C;
        } else if (params.m_nIndex == 0x22) {
            m_sQueueSample.m_nSampleIndex = 0xE5;
            m_sQueueSample.m_nFrequency = 0x2CB0;
        } else {
            m_sQueueSample.m_nSampleIndex = modelInfo->m_nSirenOrAlarmSample;
            m_sQueueSample.m_nFrequency = modelInfo->m_nSirenOrAlarmFrequency;
        }
    }

    m_sQueueSample.m_bReflections = 0;
    m_sQueueSample.m_nBankIndex = 0;
    m_sQueueSample.m_bIs2D = 0;
    m_sQueueSample.m_nLoopCount = 0;
    m_sQueueSample.m_fSpeedMultiplier = 0.0f;
    m_sQueueSample.m_bStatic = 0;
    m_sQueueSample.m_nPriority = 1;
    m_sQueueSample.m_MaxDistance = 110.0f;
    m_sQueueSample.m_nFramesToPlay = 5;
    FUN_002a7658(AudioManager, 0);
    return 1;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00358d18);
#endif

#ifdef NON_MATCHING
s32 UsesSiren(cAudioManager* audioMgr, const cVehicleParams* params) {
    (void)audioMgr;
    s16 model = params->m_pVehicle->m_nModelIndex;
    switch (model) {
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
        return 1;
    default:
        return 0;
    }
}
#else
s32 FUN_00358fe8(void* param_1, s32* param_2) {
    s16 model = *(s16*)(*(u8**)&param_2[3] + 0x56);
    switch (model) {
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
        return 1;
    default:
        return 0;
    }
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
sWaypointManager* InitWaypointManager(sWaypointManager* mgr) {
    mgr->m_nNextId = 0;
    mgr->m_map.m_head = NULL;

    sWaypointMapNode* head = reinterpret_cast<sWaypointMapNode*>(StlPoolAlloc(sizeof(sWaypointMapNode)));
    mgr->m_map.m_size = 0;
    mgr->m_map.m_head = head;
    mgr->m_map.m_unk0C = 0;

    head->m_color = 0;
    head->m_parent = NULL;
    head->m_left = head;
    head->m_right = head;

    mgr->m_unk24 = 1;
    mgr->m_begin = NULL;
    mgr->m_end = NULL;
    mgr->m_capEnd = NULL;
    return mgr;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003590a8);
#endif

#ifdef NON_MATCHING
struct sWaypointNetworkPlayer {
    u8 m_pad00[0x3C];
    u16 m_nId;                      // 0x3C
};

struct sWaypointNetworkData {
    u8 m_pad00[0x74];
    sWaypointNetworkPlayer* m_pPlayer; // 0x74
};

struct sWaypointMapInsertEntry {
    s32 m_nKey;
    s32 m_nPad04;
    s32 m_nPad08;
    s32 m_nPad0C;
    s32 m_nValue;
    s32 m_nPad14;
};

u32 AddWaypoint(sWaypointManager* mgr, u32 type, const CVector* pos, const CVector* dir,
                const CVector* right, f32 f2A, u32 flags, f32 f32Val, u32 unk36, u32 unk3A) {
    u32 id = mgr->m_nNextId;
    mgr->m_nNextId = (mgr->m_nNextId + 1) & 0x7FFF;

    sWaypointMap* map = &mgr->m_map;
    sWaypointMapNode* y = map->m_head;
    sWaypointMapNode* cur = y->m_parent;
    while (cur != NULL) {
        if (cur->m_key < (s32)id) {
            cur = cur->m_right;
        } else {
            y = cur;
            cur = cur->m_left;
        }
    }

    bool shouldInsert = (y == map->m_head) || ((s32)id < y->m_key);
    if (shouldInsert) {
        sWaypointMapInsertEntry entry;
        entry.m_nKey = (s32)id;
        entry.m_nPad04 = 0;
        entry.m_nPad08 = 0;
        entry.m_nValue = 0;
        entry.m_nPad14 = 0;

        sWaypointMapNode* outIter[4];
        sWaypointMapNode* hint = y;
        FUN_0047b5a8(outIter, map, &hint, &entry);
        y = outIter[0];
    }

    y->m_value64 = (u64)type;

    sWaypointData data;
    data.m_nHeader = 0x3E;
    data.m_nUnk02 = D_006F3BA0;
    data.m_nId = (u16)id;
    data.m_vecPos = *pos;
    data.m_vecDir = *dir;
    data.m_vecRight = *right;
    data.m_fUnk2A = f2A;
    data.m_nFlags = flags;
    data.m_fUnk32 = f32Val;
    data.m_nUnk36 = unk36;
    data.m_nUnk3A = unk3A;

    const sWaypointNetworkData* networkData = reinterpret_cast<const sWaypointNetworkData*>(D_006EDEC0);
    if (type == networkData->m_pPlayer->m_nId) {
        AddWaypointEntry(mgr, &data, (u16)type);
    }

    return id;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00359128);
#endif

#ifdef NON_MATCHING
void MarkWaypointHit(sWaypointManager* mgr, s32 key) {
    sWaypointMap* map = &mgr->m_map;
    sWaypointMapNode* y = map->m_head;
    sWaypointMapNode* cur = y->m_parent;
    while (cur != NULL) {
        if (cur->m_key < key) {
            cur = cur->m_right;
        } else {
            y = cur;
            cur = cur->m_left;
        }
    }

    bool shouldInsert = (y == map->m_head) || (key < y->m_key);
    if (shouldInsert) {
        sWaypointMapInsertEntry entry;
        entry.m_nKey = key;
        entry.m_nPad04 = 0;
        entry.m_nPad08 = 0;
        entry.m_nValue = 0;
        entry.m_nPad14 = 0;

        sWaypointMapNode* outIter[4];
        sWaypointMapNode* hint = y;
        FUN_0047b5a8(outIter, map, &hint, &entry);
        y = outIter[0];
    }
    y->m_value = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00359380);
#endif

#ifdef NON_MATCHING
void RemoveWaypoint(sWaypointManager* mgr, s32 key) {
    sWaypointMap* map = &mgr->m_map;
    sWaypointMapNode* y = map->m_head;
    sWaypointMapNode* cur = y->m_parent;
    while (cur != NULL) {
        if (cur->m_key < key) {
            cur = cur->m_right;
        } else {
            y = cur;
            cur = cur->m_left;
        }
    }

    if (y == map->m_head || key < y->m_key) {
        sWaypointMapInsertEntry entry;
        entry.m_nKey = key;
        entry.m_nPad04 = 0;
        entry.m_nPad08 = 0;
        entry.m_nValue = 0;
        entry.m_nPad14 = 0;

        sWaypointMapNode* outIter[4];
        sWaypointMapNode* hint = y;
        FUN_0047b5a8(outIter, map, &hint, &entry);
        y = outIter[0];
    }

    if (y->m_pad14 == reinterpret_cast<const sWaypointNetworkData*>(D_006EDEC0)->m_pPlayer->m_nId) {
        RemoveWaypointEntry(mgr, y->m_pad14, key);
    } else {
        struct {
            u16 m_nHeader;
            u8 m_nCommand;
            u8 m_pad03;
            u16 m_nId;
        } packet;
        packet.m_nHeader = 6;
        packet.m_nCommand = D_006F3BA8;
        packet.m_nId = (u16)key;
    }

    sWaypointMapNode* first = map->m_head;
    cur = first->m_parent;
    while (cur != NULL) {
        if (cur->m_key < key) {
            cur = cur->m_right;
        } else {
            first = cur;
            cur = cur->m_left;
        }
    }

    sWaypointMapNode* last = map->m_head;
    cur = last->m_parent;
    while (cur != NULL) {
        if (key < cur->m_key) {
            last = cur;
            cur = cur->m_left;
        } else {
            cur = cur->m_right;
        }
    }

    for (sWaypointMapNode* it = first; it != last;
         it = static_cast<sWaypointMapNode*>(FUN_004766a8(it))) {
    }

    if (first == map->m_head->m_left && last == map->m_head) {
        if (map->m_size != 0) {
            FUN_0046fd90(map, map->m_head->m_parent);
            map->m_head->m_left = map->m_head;
            map->m_head->m_parent = NULL;
            map->m_head->m_right = map->m_head;
            map->m_size = 0;
        }
    } else {
        while (first != last) {
            sWaypointMapNode* toErase = first;
            first = static_cast<sWaypointMapNode*>(FUN_004766a8(first));
            sWaypointMapNode* head = map->m_head;
            void* node = FUN_00476eb8(toErase, &head->m_parent, &head->m_left, &head->m_right);
            if (node != NULL) {
                StlPoolFree(node, 0x1c);
            }
            map->m_size--;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00359450);
INCLUDE_ASM("asm/nonmatchings/waypoints", func_003596D8);
#endif

#ifdef NON_MATCHING
void RemoveWaypointEntry(sWaypointManager* mgr, u32 type, u32 id) {
    sWaypointEntry** it = mgr->m_begin;
    sWaypointEntry** end = mgr->m_end;
    while (it != end) {
        sWaypointEntry* entry = *it;
        if (entry->m_nId == type && entry->m_nType == id) {
            FreeMemory(entry);
            end = mgr->m_end;
            sWaypointEntry** next = it + 1;
            if (next != end) {
                MemMoveBytes(it, next, static_cast<s32>(end - next) * 4);
            }
            mgr->m_end = end - 1;
            return;
        }
        it++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003596e0);
#endif

INCLUDE_ASM("asm/nonmatchings/waypoints", func_00359780);

#ifdef NON_MATCHING
void RemoveWaypointByData(sWaypointManager* mgr, const sWaypointData* data, u32 type) {
    RemoveWaypointEntry(mgr, type, data->m_nId);
}
#else
void FUN_003597a8(u8* param_1, u8* param_2, u32 param_3) {
    RemoveWaypointEntry(reinterpret_cast<sWaypointManager*>(param_1), param_3, *(u16*)(param_2 + 4));
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void AddWaypointEntry(sWaypointManager* mgr, const sWaypointData* data, u16 id) {
    sWaypointEntry* entry = static_cast<sWaypointEntry*>(AllocMemory(sizeof(sWaypointEntry)));
    CVectorPad pos(data->m_vecPos.x, data->m_vecPos.y, data->m_vecPos.z);
    CVectorPad dir(data->m_vecDir.x, data->m_vecDir.y, data->m_vecDir.z);
    CVectorPad right(data->m_vecRight.x, data->m_vecRight.y, data->m_vecRight.z);
    InitWaypointEntry(
        entry, id, data->m_nType, &pos, &dir, &right,
        data->m_fUnk2A, data->m_nFlags, data->m_fUnk32, data->m_nUnk36, data->m_nUnk3A);

    sWaypointEntry** pEnd = mgr->m_end;
    if (pEnd != mgr->m_capEnd) {
        if (pEnd != NULL) {
            *pEnd = entry;
        }
        mgr->m_end = pEnd + 1;
        return;
    }

    s32 oldSize = pEnd - mgr->m_begin;
    s32 growBy = (oldSize != 0) ? oldSize : 1;
    s32 newCap = oldSize + growBy;
    u32 newBytes = (u32)(newCap * 4);

    sWaypointEntry** newBegin;
    if (newCap == 0) {
        newBegin = NULL;
        newBytes = 0;
    } else if (newBytes < 0x101) {
        newBegin = static_cast<sWaypointEntry**>(StlPoolAlloc(newBytes));
    } else {
        newBegin = static_cast<sWaypointEntry**>(AllocMemory(newBytes));
    }

    sWaypointEntry** oldBegin = mgr->m_begin;
    sWaypointEntry** newEnd;
    if (pEnd == oldBegin) {
        newEnd = newBegin;
    } else {
        s32 oldCount = static_cast<s32>(pEnd - oldBegin);
        newEnd = static_cast<sWaypointEntry**>(MemMoveBytes(newBegin, oldBegin, oldCount * 4)) + oldCount;
    }

    *newEnd = entry;
    newEnd++;

    if (oldBegin != NULL) {
        u32 oldBytes = (u32)((mgr->m_capEnd - oldBegin) * 4);
        if (oldBytes < 0x101) {
            StlPoolFree(oldBegin, oldBytes);
        } else {
            FreeMemory(oldBegin);
        }
    }

    mgr->m_begin = newBegin;
    mgr->m_capEnd = newBegin + newCap;
    mgr->m_end = newEnd;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003597d0);
#endif

#ifdef NON_MATCHING
void SetWaypointManagerUnk24(sWaypointManager* mgr, u32 value) {
    mgr->m_unk24 = value;
}
#else
void FUN_00359a00(u8* param_1, u32 param_2) {
    *(u32*)(param_1 + 0x24) = param_2;
}
#endif

#ifdef NON_MATCHING
void SetWaypointManagerUnk24(sWaypointManager* mgr, u32 value) __asm__("FUN_00359a00");
sWaypointEntry* InitWaypointEntry(sWaypointEntry* entry, u16 id, u16 type,
                                  const CVectorPad* pos, const CVectorPad* dir, const CVectorPad* right,
                                  f32 f40, u32 flags, f32 f48, u32 unk4C, u32 unk50) {
    entry->m_nId = id;
    entry->m_nType = type;
    entry->m_vecPos = *pos;
    entry->m_vecDir = *dir;
    entry->m_vecRight = *right;
    entry->m_fUnk40 = f40;
    entry->m_nFlags[0] = (u8)flags;
    entry->m_nFlags[1] = (u8)(flags >> 8);
    entry->m_nFlags[2] = (u8)(flags >> 16);
    entry->m_nFlags[3] = (u8)(flags >> 24);
    entry->m_fUnk48 = f48;
    entry->m_nUnk4C = unk4C;
    entry->m_nUnk50 = unk50;
    if (entry->m_vecPos.z <= -100.0f) {
        entry->m_vecPos.z = CWorld_FindGroundZForCoord(entry->m_vecPos.x, entry->m_vecPos.y);
    }
    if (D_006EDFB8 == 1) {
        FUN_0017c438(entry->m_vecPos.x, entry->m_vecPos.y, entry->m_vecPos.z);
    } else {
        FUN_0017c4e0(0);
    }
    return entry;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00359a08);
#endif
INCLUDE_ASM("asm/nonmatchings/waypoints", func_00359B30);

#ifdef NON_MATCHING
void RegisterWaypointScriptCommands(s32 enabled, s32 command) {
    if (command == 0xffff && enabled != 0) {
        D_006F3BA0 = 0x34;
        gScriptCommandNames[0x34] = D_004B8798;
        D_006F3BA8 = 0x35;
        gScriptCommandNames[0x35] = D_004B87A8;
        D_006F3BB0 = 0x36;
        gScriptCommandNames[0x36] = D_004B87B8;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00359b38);
#endif

void FUN_00359ba0(void) {
    RegisterWaypointScriptCommands(1, 0xffff);
}

#ifdef NON_MATCHING
void UpdateBoatWakes(f32 windAddUV, f32 angle) {
    if (m_UserPause == 0 && m_CodePause == 0) {
        TextureWakeAddU -= windAddUV + GameSin(angle) * 0.0003f;
        TextureWakeAddV += windAddUV + GameCos(angle * 0.7f) * 0.0003f;
    }
    if (TextureWakeAddU <= 0.0f) {
        TextureWakeAddU = 1.0f;
    }
    if (TextureWakeAddV >= 1.0f) {
        TextureWakeAddV = 0.0f;
    }
    for (s32 i = 0; apFrameWakeGeneratingBoats[i] != NULL && i < 4; i++) {
        DecayWakeTrail(reinterpret_cast<CWaypointTrail*>(apFrameWakeGeneratingBoats[i]->m_pUnk2CC));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00359bc0);
#endif

#ifdef NON_MATCHING
void RenderBoatWakes(void) {
    RwRenderStateSet(1, D_004874E0);
    RwRenderStateSet(11, 1);
    RwRenderStateSet(8, 5);
    RwRenderStateSet(9, 6);
    FillBoatList();

    f32 invMaxAgeScale = 0.01f / D_004887EC;
    if (apFrameWakeGeneratingBoats[0] != NULL) {
        s16 boatIdx = 0;
        do {
            CVehicle* veh = apFrameWakeGeneratingBoats[boatIdx];
            CWaypointTrail* trail = reinterpret_cast<CWaypointTrail*>(veh->m_pUnk2CC);

            f32 dir[2];
            dir[0] = veh->m_matrix.up.x;
            dir[1] = veh->m_matrix.up.y;

            s16 modelId = veh->m_nModelIndex;
            CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[modelId];
            f32 baseWidth = modelInfo->GetColModel()->m_boundBox.m_vecMax.x * 0.65f;
            if (modelId == 0x116) {
                baseWidth *= 0.4f;
            }
            f32 w0 = baseWidth;
            f32 a0 = 255.0f;
            if (modelId == 0xE9) {
                w0 = baseWidth + baseWidth;
            }

            f32 buf[4];
            ZeroMemory(buf, 0, sizeof(buf));

            boatIdx++;
            s16 ptIdx = 1;
            do {
                u8 draw = 1;
                f32 age = D_004887EC - trail->timer[ptIdx];
                f32 w1 = ((baseWidth + (age * 3.8f) / D_004887EC) - invMaxAgeScale * MaxF(age, 0.0f)) / D_004887E8;
                if (w1 < 0.0f) {
                    w1 = 1.0f;
                }

                f32 a1;
                if (ptIdx == trail->count - 1) {
                    a1 = 0.0f;
                } else {
                    a1 = MaxF(MinF(500.0f - (age * 600.0f) / D_004887EC, 140.0f), 0.0f);
                }

                f32 dx = trail->pos[ptIdx - 1][0] - trail->pos[ptIdx][0];
                f32 dy = trail->pos[ptIdx - 1][1] - trail->pos[ptIdx][1];
                f32 distSq = dx * dx + dy * dy;
                if (distSq > 9.0f) {
                    f32 invDist = 1.0f / Sqrt(distSq);
                    dx *= invDist;
                    dy *= invDist;
                    if (distSq > 13.0f) {
                        draw = 0;
                    }
                }

                f32 p0[2];
                f32 p1[2];
                if (ptIdx == 1) {
                    f32 toTrailX = trail->pos[0][0] - veh->m_matrix.pos.x;
                    f32 toTrailY = trail->pos[0][1] - veh->m_matrix.pos.y;
                    f32 ang1 = CVectorAtan2(toTrailX, -toTrailY);
                    f32 ang2 = 0.0f;
                    if (-veh->m_matrix.up.x != 0.0f || veh->m_matrix.up.y != 0.0f) {
                        ang2 = CVectorAtan2(-veh->m_matrix.up.x, veh->m_matrix.up.y);
                    }
                    f32 diff = NormaliseAngle(ang1 - ang2);
                    if (diff >= -1.5707964f && diff <= 1.5707964f) {
                        p0[0] = veh->m_matrix.pos.x - w0 * dir[1];
                        p0[1] = veh->m_matrix.pos.y + w0 * dir[0];
                        p1[0] = veh->m_matrix.pos.x + w0 * dir[1];
                        p1[1] = veh->m_matrix.pos.y - w0 * dir[0];
                    } else {
                        p1[0] = veh->m_matrix.pos.x - w0 * dir[1];
                        p1[1] = veh->m_matrix.pos.y + w0 * dir[0];
                        p0[0] = veh->m_matrix.pos.x + w0 * dir[1];
                        p0[1] = veh->m_matrix.pos.y - w0 * dir[0];
                    }
                } else {
                    f32* prevPt = trail->pos[ptIdx - 1];
                    p0[0] = prevPt[0] - w0 * dir[1];
                    p0[1] = prevPt[1] + w0 * dir[0];
                    p1[0] = prevPt[0] + w0 * dir[1];
                    p1[1] = prevPt[1] - w0 * dir[0];
                }

                f32 p2[2];
                f32 p3[2];
                p2[0] = trail->pos[ptIdx][0] + w1 * dy;
                p2[1] = trail->pos[ptIdx][1] - w1 * dx;
                p3[0] = trail->pos[ptIdx][0] - w1 * dy;
                p3[1] = trail->pos[ptIdx][1] + w1 * dx;

                if (draw) {
                    if (ptIdx == 1 && trail->count < 4) {
                        f32 firstAlpha = MaxF(MinF((trail->timer[0] / (D_004887EC * 0.2f)) * a0, 255.0f), 0.0f);
                        RenderWakeSegment(p0, p1, p2, p3, &w0, &w1, &firstAlpha, &a1, buf);
                    } else {
                        RenderWakeSegment(p0, p1, p2, p3, &w0, &w1, &a0, &a1, buf);
                    }
                }

                ptIdx++;
                dir[0] = dx;
                dir[1] = dy;
                w0 = w1;
                a0 = a1;
            } while (ptIdx < (s32)trail->count || ptIdx == 1);
        } while (boatIdx < 4 && apFrameWakeGeneratingBoats[boatIdx] != NULL);
    }

    FlushWaterRenderBatch(0);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(4, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00359d08);
#endif

#ifdef NON_MATCHING
void RenderWakeSegment(f32* vecA, f32* vecB, f32* vecC, f32* vecD,
                       f32* fSizeA, f32* fSizeB, f32* fAlphaA, f32* fAlphaB,
                       f32* fWakeZ) {
    bool useWaterLevel = (fWakeZ[0] == 0.0f);
    f32 fade = 1.0f;
    f32 zOut[4];
    ZeroMemory(zOut, 0, sizeof(zOut));

    const CVectorPad& camPos = TheCamera.m_matrix.pos;
    f32 dx = vecA[0] - camPos.x;
    f32 dy = vecA[1] - camPos.y;
    f32 dz = -camPos.z;
    f32 distSq = dx * dx + dy * dy + dz * dz;

    u8 r = static_cast<u8>(static_cast<s32>(MaxF(MinF(gTimeCycle->m_fCurrentWaterRed + 64.0f, 255.0f), 0.0f)));
    u8 g = static_cast<u8>(static_cast<s32>(MaxF(MinF(gTimeCycle->m_fCurrentWaterGreen + 64.0f, 255.0f), 0.0f)));
    u8 b = static_cast<u8>(static_cast<s32>(MaxF(MinF(gTimeCycle->m_fCurrentWaterBlue + 64.0f, 255.0f), 0.0f)));
    f32 waveBias = WindClipped * 0.2f;

    if (distSq > 4800.0f && distSq < 6400.0f) {
        fade = MinF(MaxF(fade - (distSq - 4800.0f) * 0.00067934784f, 0.0f), fade);
    } else if (distSq >= 6400.0f) {
        fade = 0.0f;
    }

    for (s32 i = 0; i < 3; i++) {
        if (TempBufferIndicesStored > 0x3F9 || TempBufferVerticesStored > 0x1FB) {
            FlushWaterRenderBatch(0);
        }

        s32 vertexIndex = TempBufferVerticesStored;
        RwIm3DVertexStub* v0 = &TempBufferRenderVertices[vertexIndex];
        RwIm3DVertexStub* v1 = &TempBufferRenderVertices[vertexIndex + 1];
        RwIm3DVertexStub* v2 = &TempBufferRenderVertices[vertexIndex + 2];
        RwIm3DVertexStub* v3 = &TempBufferRenderVertices[vertexIndex + 3];

        f32 t0 = (f32)i * (1.0f / 3.0f);
        f32 t1 = (f32)(i + 1) * (1.0f / 3.0f);
        f32 invT0 = 1.0f - t0;
        f32 invT1 = 1.0f - t1;

        v0->r = r;
        v0->g = g;
        v0->b = b;
        v0->a = static_cast<u8>(static_cast<s32>(fade * *fAlphaA * aWakeAlphaFade[i]));

        v1->r = r;
        v1->g = g;
        v1->b = b;
        v1->a = static_cast<u8>(static_cast<s32>(fade * *fAlphaA * aWakeAlphaFade[i + 1]));

        v2->r = r;
        v2->g = g;
        v2->b = b;
        v2->a = static_cast<u8>(static_cast<s32>(fade * *fAlphaB * aWakeAlphaFade[i + 1]));

        v3->r = r;
        v3->g = g;
        v3->b = b;
        v3->a = static_cast<u8>(static_cast<s32>(fade * *fAlphaB * aWakeAlphaFade[i]));

        f32 x0 = invT0 * vecA[0] + t0 * vecB[0];
        f32 y0 = invT0 * vecA[1] + t0 * vecB[1];
        f32 x1 = invT1 * vecA[0] + t1 * vecB[0];
        f32 y1 = invT1 * vecA[1] + t1 * vecB[1];
        f32 x3 = invT0 * vecD[0] + t0 * vecC[0];
        f32 y3 = invT0 * vecD[1] + t0 * vecC[1];
        f32 x2 = invT1 * vecD[0] + t1 * vecC[0];
        f32 y2 = invT1 * vecD[1] + t1 * vecC[1];

        f32 u0 = x0 * 0.25f + TextureWakeAddU;
        f32 u1 = x1 * 0.25f + TextureWakeAddU;
        f32 u2 = x2 * 0.25f + TextureWakeAddU;
        f32 u3 = x3 * 0.25f + TextureWakeAddU;
        f32 uBase = FloorF(MinF(MinF(MinF(u3, u2), u1), u0));

        f32 v0_uv = y0 * 0.25f + TextureWakeAddV;
        f32 v1_uv = y1 * 0.25f + TextureWakeAddV;
        f32 v2_uv = y2 * 0.25f + TextureWakeAddV;
        f32 v3_uv = y3 * 0.25f + TextureWakeAddV;
        f32 vBase = FloorF(MinF(MinF(MinF(v3_uv, v2_uv), v1_uv), v0_uv));

        v0->u = u0 - uBase;
        v0->v = v0_uv - vBase;
        v1->u = u1 - uBase;
        v1->v = v1_uv - vBase;
        v2->u = u2 - uBase;
        v2->v = v2_uv - vBase;
        v3->u = u3 - uBase;
        v3->v = v3_uv - vBase;

        f32 z0 = useWaterLevel ? (FUN_0011b088(x0, y0, D_00487504) + waveBias) : fWakeZ[i];
        v0->x = x0;
        v0->y = y0;
        v0->z = z0 + 6.0755f;

        f32 z1 = useWaterLevel ? (FUN_0011b088(x1, y1, D_00487504) + waveBias) : fWakeZ[i + 1];
        v1->x = x1;
        v1->y = y1;
        v1->z = z1 + 6.0755f;

        f32 z2 = FUN_0011b088(x2, y2, D_00487504) + waveBias;
        zOut[i + 1] = z2;
        v2->x = x2;
        v2->y = y2;
        v2->z = z2 + 6.0755f;

        if (i == 0) {
            zOut[0] = FUN_0011b088(x3, y3, D_00487504) + waveBias;
        }
        v3->x = x3;
        v3->y = y3;
        v3->z = zOut[i] + 6.0755f;

        s16 base = static_cast<s16>(TempBufferVerticesStored);
        s32 idxPos = TempBufferIndicesStored;
        TempBufferRenderIndexList[idxPos + 0] = base;
        TempBufferRenderIndexList[idxPos + 1] = base + 2;
        TempBufferRenderIndexList[idxPos + 2] = base + 1;
        TempBufferRenderIndexList[idxPos + 3] = base;
        TempBufferRenderIndexList[idxPos + 4] = base + 3;
        TempBufferRenderIndexList[idxPos + 5] = base + 2;

        TempBufferVerticesStored += 4;
        TempBufferIndicesStored += 6;
    }

    fWakeZ[0] = zOut[0];
    fWakeZ[3] = zOut[3];
    fWakeZ[1] = zOut[1];
    fWakeZ[2] = zOut[2];
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035a358);
#endif
INCLUDE_ASM("asm/nonmatchings/waypoints", func_0035ABD0);

#ifdef NON_MATCHING
void FillBoatList(void) {
    for (s32 i = 0; i < 4; i++) {
        apFrameWakeGeneratingBoats[i] = NULL;
    }

    f32 camX = TheCamera.m_matrix.pos.x;
    f32 camY = TheCamera.m_matrix.pos.y;
    f32 fwdX = TheCamera.m_matrix.up.x;
    f32 fwdY = TheCamera.m_matrix.up.y;
    f32 len = Sqrt(fwdX * fwdX + fwdY * fwdY);
    if (len > 0.0f) {
        fwdX /= len;
        fwdY /= len;
    }

    s32 count = 0;
    CPool* pool = CPools::ms_pVehiclePool;
    for (s32 i = pool->m_nSize - 1; i != -1; i--) {
        CVehicle* veh = pool->GetSlot<CVehicle>(i, 0x8C0);
        if (veh == NULL) {
            continue;
        }
        CWaypointTrail* trail = reinterpret_cast<CWaypointTrail*>(veh->m_pUnk2CC);
        if (trail == NULL || trail->count == 0) {
            continue;
        }
        f32 dx = veh->m_matrix.pos.x - camX;
        f32 dy = veh->m_matrix.pos.y - camY;
        f32 dot = fwdX * dx + fwdY * dy;
        if (dot > 100.0f || dot < -15.0f) {
            continue;
        }
        f32 distSq = dx * dx + dy * dy;
        if (distSq > 10000.0f) {
            continue;
        }
        if (count < 4) {
            apFrameWakeGeneratingBoats[count++] = veh;
        } else {
            f32 minDistSq = 999999.9f;
            s32 bestIdx = -1;
            for (s32 j = 0; j < 4; j++) {
                CVehicle* v = apFrameWakeGeneratingBoats[j];
                f32 vx = v->m_matrix.pos.x - camX;
                f32 vy = v->m_matrix.pos.y - camY;
                f32 dSq = vx * vx + vy * vy;
                if (dSq < minDistSq) {
                    minDistSq = dSq;
                    bestIdx = j;
                }
            }
            if (bestIdx != -1 && (distSq < minDistSq || veh->m_nEntityStatus == STATUS_PLAYER)) {
                apFrameWakeGeneratingBoats[bestIdx] = veh;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035abd8);
#endif

#ifdef NON_MATCHING
void DecayWakeTrail(CWaypointTrail* trail) {
    for (u16 i = 0; i < 32; i++) {
        f32 val = trail->timer[i];
        if (val > 0.0f) {
            if (val > ms_fTimeStep) {
                trail->timer[i] = val - ms_fTimeStep;
            } else {
                trail->timer[i] = 0.0f;
                trail->count = i;
                return;
            }
        } else {
            trail->count = i;
            return;
        }
    }
}
#else
void FUN_0035ae48(u16* param_1) {
    CWaypointTrail* trail = (CWaypointTrail*)param_1;
    u8* pf = (u8*)trail->timer;
    for (u16 i = 0; i < 0x20; i++) {
        f32* pTimer = (f32*)(pf + i * 4);
        f32 val = *pTimer;
        if (val > 0.0f) {
            if (val > ms_fTimeStep) {
                *pTimer = val - ms_fTimeStep;
            } else {
                *pTimer = 0.0f;
                trail->count = i;
                return;
            }
        } else {
            trail->count = i;
            return;
        }
    }
}
#endif

#ifdef NON_MATCHING
void UpdateWakeTrail(CWaypointTrail* trail, CVehicle* vehicle) {
    f32 distSq = D_004887E8 * D_004887E8;
    if (vehicle->m_nModelIndex == 0xaa) {
        distSq *= 0.125f;
    }
    if (trail->timer[0] <= 0.0f) {
        trail->pos[0][0] = vehicle->m_matrix.pos.x;
        trail->pos[0][1] = vehicle->m_matrix.pos.y;
        trail->count = 1;
        trail->timer[0] = D_004887EC;
        return;
    }
    f32 dx = vehicle->m_matrix.pos.x - trail->pos[0][0];
    f32 dy = vehicle->m_matrix.pos.y - trail->pos[0][1];
    if (dx * dx + dy * dy > distSq) {
        s32 maxPoints;
        if (vehicle->m_nEntityStatus == STATUS_PLAYER) {
            maxPoints = (trail->count < 0x1f) ? (s32)trail->count : 0x1f;
        } else if (vehicle->m_nVehicleCreatedBy == 2) {
            maxPoints = (trail->count < 0x14) ? (s32)trail->count : 0x14;
        } else {
            maxPoints = (trail->count < 0xf) ? (s32)trail->count : 0xf;
        }
        for (u16 i = maxPoints; i != 0; i--) {
            trail->pos[i][0] = trail->pos[i - 1][0];
            trail->pos[i][1] = trail->pos[i - 1][1];
            trail->timer[i] = trail->timer[i - 1];
        }
        trail->pos[0][0] = vehicle->m_matrix.pos.x;
        trail->pos[0][1] = vehicle->m_matrix.pos.y;
        trail->timer[0] = D_004887EC;
        if (trail->count < 0x20) {
            trail->count++;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035aeb8);
#endif

#ifdef NON_MATCHING
s32 ScriptRemoveBlip(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    GetRadar()->ClearBlip(ScriptParams[0]);
    return 0;
}
#else
s32 FUN_0035b038(u8* param_1) {
    CRunningScript_CollectParameters(param_1, param_1 + 0x10, 1, ScriptParams);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    FUN_001153b0(gRadar, ScriptParams[0]);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptClearAllBlips(void) __asm__("FUN_0035b098");
s32 ScriptClearAllBlips(void) {
    GetRadar()->ClearAllBlips();
    return 0;
}
#else
s32 FUN_0035b098(void) {
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    FUN_00115430(gRadar);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptChangeBlipColour(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    GetRadar()->ChangeBlipColour(ScriptParams[0], ScriptParams[1]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b0d8);
#endif

#ifdef NON_MATCHING
s32 ScriptChangeBlipBrightness(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    GetRadar()->ChangeBlipBrightness(ScriptParams[0], ScriptParams[1]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b148);
#endif

#ifdef NON_MATCHING
s32 ScriptAddBlipForCoordOld(CRunningScript* script) __asm__("FUN_0035b1b8");
s32 ScriptAddBlipForCoordOld(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 5, ScriptParams);
    f32 x = *(f32*)&ScriptParams[0];
    f32 y = *(f32*)&ScriptParams[1];
    f32 z = *(f32*)&ScriptParams[2];
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    s32 thread = CRunningScript_CollectNextParameterWithoutIncreasingPC(script, script->m_nIp);
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    ScriptParams[0] = GetRadar()->SetCoordBlip(4, &pos, ScriptParams[3], ScriptParams[4]);
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
s32 FUN_0035b1b8(u8* param_1) {
    CRunningScript_CollectParameters(param_1, param_1 + 0x10, 5, ScriptParams);
    f32 x = *(f32*)&ScriptParams[0];
    f32 y = *(f32*)&ScriptParams[1];
    f32 z = *(f32*)&ScriptParams[2];
    if (z == -100.0f || z <= LoadFpuConst(-250.0f)) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    s32 thread = CRunningScript_CollectNextParameterWithoutIncreasingPC(param_1, *(u32*)(param_1 + 0x10));
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    ScriptParams[0] = GetRadar()->SetCoordBlip(4, &pos, ScriptParams[3], ScriptParams[4]);
    CRunningScript_StoreParameters(param_1, param_1 + 0x10, 1);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptChangeBlipDisplay(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    GetRadar()->ChangeBlipDisplay(ScriptParams[0], ScriptParams[1]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b310);
#endif

#ifdef NON_MATCHING
s32 ScriptAddBlipForCar(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehiclePool_GetAt(CPools::ms_pVehiclePool, ScriptParams[0]);
    s32 thread = CRunningScript_CollectNextParameterWithoutIncreasingPC(script, script->m_nIp);
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    s32 blip = GetRadar()->SetEntityBlip(1, ScriptParams[0], 0, 3);
    GetRadar()->ChangeBlipDisplay(blip, 3);
    ScriptParams[0] = blip;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b380);
#endif

#ifdef NON_MATCHING
s32 ScriptAddBlipForChar(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CPedPool_GetAt(CPools::ms_pPedPool, ScriptParams[0]);
    s32 thread = CRunningScript_CollectNextParameterWithoutIncreasingPC(script, script->m_nIp);
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    s32 blip = GetRadar()->SetEntityBlip(2, ScriptParams[0], 0, 3);
    GetRadar()->ChangeBlipDisplay(blip, 3);
    ScriptParams[0] = blip;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b498);
#endif

#ifdef NON_MATCHING
s32 ScriptAddBlipForObject(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CObjectPool_GetAt(CPools::ms_pObjectPool, ScriptParams[0]);
    s32 thread = CRunningScript_CollectNextParameterWithoutIncreasingPC(script, script->m_nIp);
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    s32 blip = GetRadar()->SetEntityBlip(3, ScriptParams[0], 1, 3);
    GetRadar()->ChangeBlipDisplay(blip, 3);
    ScriptParams[0] = blip;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b5b0);
#endif

#ifdef NON_MATCHING
s32 ScriptAddBlipForCoord(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    f32 x = GetScriptFloatParam(0);
    f32 y = GetScriptFloatParam(1);
    f32 z = GetScriptFloatParam(2);
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    s32 thread = CRunningScript_CollectNextParameterWithoutIncreasingPC(script, script->m_nIp);
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    s32 blip = GetRadar()->SetCoordBlip(4, &pos, 5, 3);
    GetRadar()->ChangeBlipDisplay(blip, 3);
    ScriptParams[0] = blip;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b6c8);
#endif

#ifdef NON_MATCHING
s32 ScriptChangeBlipScale(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    GetRadar()->ChangeBlipScale(ScriptParams[0], ScriptParams[1]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b840);
#endif

#ifdef NON_MATCHING
s32 ScriptAddSpriteBlipForContactPoint(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    f32 x = GetScriptFloatParam(0);
    f32 y = GetScriptFloatParam(1);
    f32 z = GetScriptFloatParam(2);
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    s32 thread = CRunningScript_CollectNextParameterWithoutIncreasingPC(script, script->m_nIp);
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    s32 blip = GetRadar()->SetCoordBlip(5, &pos, 2, 3);
    GetRadar()->SetBlipSprite(blip, ScriptParams[3]);
    ScriptParams[0] = blip;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b8b0);
#endif

#ifdef NON_MATCHING
s32 ScriptAddSpriteBlipForCoord(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    f32 x = GetScriptFloatParam(0);
    f32 y = GetScriptFloatParam(1);
    f32 z = GetScriptFloatParam(2);
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    s32 thread = CRunningScript_CollectNextParameterWithoutIncreasingPC(script, script->m_nIp);
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    s32 blip = GetRadar()->SetCoordBlip(4, &pos, 5, 3);
    GetRadar()->SetBlipSprite(blip, ScriptParams[3]);
    ScriptParams[0] = blip;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035ba30);
#endif

#ifdef NON_MATCHING
s32 ScriptAddShortRangeSpriteBlipForCoord(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    f32 x = GetScriptFloatParam(0);
    f32 y = GetScriptFloatParam(1);
    f32 z = GetScriptFloatParam(2);
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    s32 thread = CRunningScript_CollectNextParameterWithoutIncreasingPC(script, script->m_nIp);
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    s32 blip = GetRadar()->SetShortRangeCoordBlip(4, &pos, 5, 3);
    GetRadar()->SetBlipSprite(blip, ScriptParams[3]);
    ScriptParams[0] = blip;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035bbb0);
#endif

#ifdef NON_MATCHING
s32 ScriptAddBlipForPickup(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    s32 pickupIndex = CPickups_GetActualPickupIndex(ScriptParams[0]);
    CEntity* pickupObject = CPickups_aPickUps[pickupIndex].m_pObject;
    s32 thread = CRunningScript_CollectNextParameterWithoutIncreasingPC(script, script->m_nIp);
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    s32 objectIndex = CPool_GetObjectIndex(ms_pObjectPool, pickupObject);
    s32 blip = GetRadar()->SetEntityBlip(3, objectIndex, 1, 3);
    GetRadar()->ChangeBlipDisplay(blip, 3);
    ScriptParams[0] = blip;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035bd30);
#endif

#ifdef NON_MATCHING
s32 ScriptAddShortRangeSpriteBlipForContactPoint(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    f32 x = GetScriptFloatParam(0);
    f32 y = GetScriptFloatParam(1);
    f32 z = GetScriptFloatParam(2);
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    s32 thread = CRunningScript_CollectNextParameterWithoutIncreasingPC(script, script->m_nIp);
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    s32 blip = GetRadar()->SetShortRangeCoordBlip(5, &pos, 2, 3);
    GetRadar()->SetBlipSprite(blip, ScriptParams[3]);
    ScriptParams[0] = blip;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035be70);
#endif

#ifdef NON_MATCHING
s32 ScriptSetRadarRange(CRunningScript* script) __asm__("FUN_0035bff0");
s32 ScriptSetRadarRange(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    f32 range = *(f32*)&ScriptParams[0];
    GetRadar()->SetRadarRange(range);
    return 0;
}
#else
s32 FUN_0035bff0(u8* param_1) {
    CRunningScript_CollectParameters(param_1, param_1 + 0x10, 1, ScriptParams);
    f32 value = *(f32*)&ScriptParams[0];
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    FUN_00111128(gRadar, value);
    return 0;
}
#endif

} // extern "C"
