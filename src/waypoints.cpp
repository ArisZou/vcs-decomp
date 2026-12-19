#include "common.h"
#include "CVector.h"
#include "CEntity.h"
#include "CAutomobile.h"
#include "cAudioManager.h"
#include "CModelInfo.h"
#include "waypoints.h"

typedef struct {
    u8 b[4];
} Unaligned4;

typedef struct {
    Unaligned4 v;
    u8 pad[12];
} Unaligned4Pad;

extern "C" {

// External functions
void* FUN_0038e9f8(void*, void*, void*);
f32 FUN_001b56c0(void*, void*);
void FUN_001b5740(void*, void*, f32);
s32 FUN_0030c984(f32);
s8 FUN_002a7120(f32, f32, void*, u32);
s32 FUN_002a7560(void*, s32);
void FUN_002a7658(void*, s32);
u32 FUN_0010df48(void*, s32);
void* FUN_0046fc98(u32);
void FUN_0046fcf0(void*, u32);
void FUN_0046fd90(void*, void*);
void FUN_0047b5a8(void*, void*, void*, void*);
void* FUN_004766a8(void*);
void* FUN_00476eb8(void*, void*, void*, void*);
void* FUN_002bd148(u32);
void FUN_002bd1a8(void*);
void* FUN_0045cebc(void*, const void*, s32);
void FUN_0045cfb8(void*, s32, u32);
f32 FUN_00196778(f32, f32);
void FUN_0017c438(f32, f32, f32);
void FUN_0017c4e0(s32);
f32 FUN_0044a2d0(f32);
f32 FUN_0044a0e0(f32);
f32 FUN_0044a648(f32, f32);
f32 FUN_0044a1e8(f32);
f32 FUN_00369178(f32);
f32 FUN_0011b088(f32, f32, f32);
void FUN_00175198(s32, s32);
void FUN_002719f8(s32);
void FUN_00254b90(void*, void*, s16, void*);
s32 FUN_00254dc8(void*, u32);
void FUN_00254f70(void*, void*, s16);
void FUN_00471a48(void);
s32 FUN_00110e78(void*, s32);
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
void FUN_004717d0(void*, s32);
void FUN_00471788(void*, s32);
void FUN_00471818(void*, s32);
s32 FUN_001e2ce0(s32);
s32 FUN_00472e20(void*, s32);

// External data
extern u8 D_0047B310[];
extern u8 func_0047B320[];
extern u8 func_00473B58[];
extern u8 func_0047B330[];
extern u8 func_00472510[];
extern u8 func_00470CA0[];
extern u8 func_00479810[];
extern u8* D_00486518;
extern u8 D_004865C8[];
extern u8* D_00486838;
extern s32 D_004874E0;
extern f32 D_00487504;
extern void* D_00487A94;
extern s32* D_00487A98;
extern void* D_00487AA4;
extern f32 D_004887D0[];
extern f32 D_004887E0;
extern f32 D_004887E4;
extern f32 D_004887E8;
extern f32 D_004887EC;
extern s32 D_00489F7C;
extern void* D_0048F548;
extern u32 D_004B86A0[];
extern const char D_004B8798[];
extern const char D_004B87A8[];
extern const char D_004B87B8[];
extern s32 D_004CD10C;
extern f32 D_004CD110;
extern s32 D_004CD11C;
extern s32 D_004CD2AC;
extern f32 D_004CD42C;
extern u8 D_004CDA08[];
extern u8 D_004EA740[];
extern s32 D_0050DEF8[];
extern u8 D_00514A90[];
extern u8 D_006EDEC0[];
extern u8* D_006EDF34;
extern s32 D_006EDFB8;
extern u8 D_006F3BA0;
extern u8 D_006F3BA8;
extern u8 D_006F3BB0;
extern f32 D_006F44D0[];
extern f32 D_00709650[];
extern f32 D_00709668[];
extern f32 D_00709680[];
extern f32 D_00709698[];
extern s16 D_0070C650[];
extern s32 D_0070CE50;
extern s32 D_0070CE54;
extern const char* D_0072A590[];
extern s32 D_00742B60[];

static inline f32 Sqrt(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline u8* GetVehicleAudioState(CVehicle* veh) {
    u8* p160 = (u8*)veh->m_pHandlingData;
    u8* p78 = *(u8**)(p160 + 0x78);
    if (p78 == NULL) {
        Unaligned4Pad tmp1;
        u8 tmp2[16];
        tmp1.v = *(Unaligned4*)(p160 + 10);
        p78 = (u8*)FUN_0038e9f8(p160, &tmp1, tmp2);
        *(u8**)(p160 + 0x78) = p78;
        p160[4] = tmp2[0];
    }
    return p78;
}

static inline cVehicleAudioState* GetVehicleAudioStateData(CVehicle* veh) {
    return reinterpret_cast<cVehicleAudioState*>(GetVehicleAudioState(veh));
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
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    return (CRadar*)D_0048F548;
}

// Forward declarations for internal functions
s32 FUN_003573e8(void* param_1, s32* param_2);
f32 FUN_00357658(f32 param_1, f32 param_2, void* param_3, u8* param_4, s32 param_5, u8* param_6);
f32 FUN_00357818(f32 param_1, void* param_2, u8* param_3, s32 param_4, u8* param_5);
s32 FUN_003578e0(void* param_1, s32* param_2);
s32 FUN_00357d90(void* param_1, s32* param_2);
s32 FUN_00358110(void* param_1, s32* param_2);
s32 FUN_00358358(void* param_1, s32* param_2);
s32 FUN_00358628(void* param_1, s32* param_2);
s32 FUN_003589b0(void* param_1, s32* param_2);
s32 FUN_00358d18(void* param_1, s32* param_2);
s32 FUN_00358fe8(void* param_1, s32* param_2);
void FUN_00359380(sWaypointManager* mgr, s32 key);
void FUN_003596e0(u8* param_1, u32 param_2, u32 param_3);
void FUN_003597d0(sWaypointManager* mgr, const sWaypointData* data, u16 id);
sWaypointEntry* FUN_00359a08(sWaypointEntry* entry, u16 id, u16 type,
                             const CVectorPad* pos, const CVectorPad* dir, const CVectorPad* right,
                             f32 f40, u32 flags, f32 f48, u32 unk4C, u32 unk50);
void FUN_00359b38(s32 param_1, s32 param_2);
void FUN_0035a358(f32*, f32*, f32*, f32*, f32*, f32*, f32*, f32*, f32*);
void FUN_0035abd8(void);
void FUN_0035ae48(u16* param_1);

#ifdef NON_MATCHING
} // extern "C"

void cAudioManager::ProcessVehicle(CVehicle* veh) {
    cVehicleAudioHandling* audioHandling = static_cast<cVehicleAudioHandling*>(veh->m_pHandlingData);
    if (audioHandling->m_nUnk03 == static_cast<s32>(*reinterpret_cast<u16*>(D_006EDF34 + 0x3c))) {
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

    switch (D_00489F7C) {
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

    s32* paramsStorage = reinterpret_cast<s32*>(&params);
    if (params.m_VehicleType == 0) {
        UpdateGasPedalAudio(veh, 0);
        if (FUN_00357d90(this, paramsStorage) != 0) {
            FUN_003573e8(this, paramsStorage);
            FUN_003578e0(this, paramsStorage);
            FUN_00358628(this, paramsStorage);
            FUN_003589b0(this, paramsStorage);
            FUN_00358d18(this, paramsStorage);
            ProcessVehicleEngine(params);
            FUN_00358110(this, paramsStorage);
            FUN_00358358(this, paramsStorage);
        }
    } else {
        if (params.m_VehicleType != 6) {
            return;
        }
        UpdateGasPedalAudio(veh, 6);
        if (FUN_00357d90(this, paramsStorage) != 0) {
            FUN_003578e0(this, paramsStorage);
            FUN_003589b0(this, paramsStorage);
            FUN_00358d18(this, paramsStorage);
            FUN_00358110(this, paramsStorage);
            ProcessVehicleEngine(params);
            FUN_00358628(this, paramsStorage);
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
                freq = FUN_0030c984(modificator * 13000.0f) + 14000;
            }
        } else {
            freq = FUN_0030c984(modificator * 18000.0f) + 14000 + currentGear * 1200;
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
        freq = FUN_0030c984(modificator * 2130.0f) + 0x10AE;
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
            freq = FUN_0030c984(modificator * 10000.0f) + 22050;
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
    FUN_002a7658(D_00514A90, 0);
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

    u8* state = GetVehicleAudioState(veh);
    if (*(f32*)(state + 0xB8) >= 0.0f) {
        state = GetVehicleAudioState(params.m_pVehicle);
        if (state[0xC4] != 0) {
            return 1;
        }
    }

    FUN_001b5740(this, &params.m_bDistanceCalculated, params.m_fDistance);
    f32 modificator = params.m_fVelocityChange / params.m_pTransmission->m_fMaxReverseVelocity;
    if (modificator < 0.0f) {
        modificator = -modificator;
    }

    u8 vol = (u8)(s32)(modificator * 24.0f);
    m_sQueueSample.m_nVolume = (u8)FUN_002a7120(30.0f, m_sQueueSample.m_fDistance, this, vol);
    if (m_sQueueSample.m_nVolume == 0) {
        return 1;
    }

    state = GetVehicleAudioState(params.m_pVehicle);
    if (*(f32*)(state + 0xB8) < 0.0f) {
        m_sQueueSample.m_nCounter = 0x3D;
        m_sQueueSample.m_nSampleIndex = 0xF0;
    } else {
        m_sQueueSample.m_nCounter = 0x3E;
        m_sQueueSample.m_nSampleIndex = 0xF1;
    }

    m_sQueueSample.m_nBankIndex = 0;
    m_sQueueSample.m_bIs2D = 0;
    m_sQueueSample.m_nPriority = 3;
    m_sQueueSample.m_nFrequency = FUN_0030c984(modificator * 6000.0f) + 0x1B58;
    m_sQueueSample.m_bReflections = 0;
    m_sQueueSample.m_nLoopCount = 0;
    m_sQueueSample.m_bStatic = 0;
    m_sQueueSample.m_fSpeedMultiplier = 3.0f;
    m_sQueueSample.m_MaxDistance = 30.0f;
    m_sQueueSample.m_nFramesToPlay = 5;
    FUN_002a7658(D_00514A90, 0);
    return 1;
}

extern "C" {
s32 FUN_003573e8(void* param_1, s32* param_2) {
    return ((cAudioManager*)param_1)->ProcessReverseGear(*(cVehicleParams*)param_2);
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003573e8);
#endif

#ifdef NON_MATCHING
f32 FUN_00357658(f32 param_1, f32 param_2, void* param_3, u8* param_4, s32 param_5, u8* param_6) {
    CVectorPad v;
    f32 fVar5 = 0.0f;
    if (param_5 == 2) {
        fVar5 = MinF(Fabs(param_2) / *(f32*)(param_6 + 0x50), 1.0f);
    } else if (param_5 < 3) {
        if (param_5 == 1 && param_1 > 0.4f) {
            fVar5 = (param_1 - 0.4f) * 1.6666666f * 0.75f;
        }
    } else if (param_5 == 3) {
        if (param_1 > 0.4f) {
            param_1 = (param_1 - 0.4f) * 1.6666666f;
        }
        param_2 = Fabs(param_2);
        if (param_2 > 0.04f) {
            fVar5 = MinF(param_2 / *(f32*)(param_6 + 0x50), 1.0f);
        }
        if (fVar5 < param_1) {
            fVar5 = param_1;
        }
    }

    u8* p160 = *(u8**)(param_4 + 0x160);
    u8* p78 = *(u8**)(p160 + 0x78);
    if (p78 == NULL) {
        Unaligned4Pad tmp1;
        u8 tmp2[16];
        tmp1.v = *(Unaligned4*)(p160 + 10);
        *(u8**)(p160 + 0x78) = (u8*)FUN_0038e9f8(p160, &tmp1, tmp2);
        p160[4] = tmp2[0];
        p78 = *(u8**)(p160 + 0x78);
    }
    v = *(CVectorPad*)(p78 + 0x70);
    f32 fVar4 = MinF(Fabs(v.z) * 20.0f, 1.0f);
    return MaxF(fVar4, fVar5);
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00357658);
#endif

#ifdef NON_MATCHING
f32 FUN_00357818(f32 param_1, void* param_2, u8* param_3, s32 param_4, u8* param_5) {
    CVectorPad v;
    f32 fVar5 = 0.0f;
    if (param_4 == 2) {
        fVar5 = MinF(Fabs(param_1) / *(f32*)(param_5 + 0x50), 1.0f);
    }
    u8* p160 = *(u8**)(param_3 + 0x160);
    u8* p78 = *(u8**)(p160 + 0x78);
    if (p78 == NULL) {
        Unaligned4Pad tmp1;
        u8 tmp2[16];
        tmp1.v = *(Unaligned4*)(p160 + 10);
        *(u8**)(p160 + 0x78) = (u8*)FUN_0038e9f8(p160, &tmp1, tmp2);
        p160[4] = tmp2[0];
        p78 = *(u8**)(p160 + 0x78);
    }
    v = *(CVectorPad*)(p78 + 0x70);
    f32 fVar4 = MinF(Fabs(v.z) * 20.0f, 1.0f);
    return MaxF(fVar4, fVar5);
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00357818);
#endif

#ifdef NON_MATCHING
s32 FUN_003578e0(void* param_1, s32* param_2) {
    u8 count = 0;
    f32 maxVal = 0.0f;
    f32 curVal = 0.0f;

    if (*(f32*)&param_2[2] >= 1600.0f) {
        return 0;
    }

    u32 numWheels;
    if (param_2[0] == 0) {
        for (s32 i = 0; i < 4; i++) {
            u8* p160 = *(u8**)((u8*)param_2[3] + 0x160);
            u8* p78 = *(u8**)(p160 + 0x78);
            if (p78 == NULL) {
                Unaligned4Pad tmp1;
                u8 tmp2[16];
                tmp1.v = *(Unaligned4*)(p160 + 10);
                p78 = (u8*)FUN_0038e9f8(p160, &tmp1, tmp2);
                *(u8**)(p160 + 0x78) = p78;
                p160[4] = tmp2[0];
            }
            if (p78[(u8)i + 0xd1] != 0) {
                count++;
            }
        }
        numWheels = 4;
    } else if (param_2[0] == 6) {
        for (s32 i = 0; i < 2; i++) {
            u8* p160 = *(u8**)((u8*)param_2[3] + 0x160);
            u8* p78 = *(u8**)(p160 + 0x78);
            if (p78 == NULL) {
                Unaligned4Pad tmp1;
                u8 tmp2[16];
                tmp1.v = *(Unaligned4*)(p160 + 10);
                p78 = (u8*)FUN_0038e9f8(p160, &tmp1, tmp2);
                *(u8**)(p160 + 0x78) = p78;
                p160[4] = tmp2[0];
            }
            if (p78[(u8)i + 0xd1] != 0) {
                count++;
            }
        }
        numWheels = 2;
    } else {
        return 1;
    }

    f32 f178 = *(f32*)((u8*)param_2[3] + 0x178);
    if (count != 0) {
        FUN_001b5740(param_1, &param_2[1], *(f32*)&param_2[2]);
        for (u32 i = 0; i < numWheels; i++) {
            u8* p160 = *(u8**)((u8*)param_2[3] + 0x160);
            u8* p78 = *(u8**)(p160 + 0x78);
            if (p78 == NULL) {
                Unaligned4Pad tmp1;
                u8 tmp2[16];
                tmp1.v = *(Unaligned4*)(p160 + 10);
                p78 = (u8*)FUN_0038e9f8(p160, &tmp1, tmp2);
                *(u8**)(p160 + 0x78) = p78;
                p160[4] = tmp2[0];
            }
            s32 surface = *(s32*)(p78 + i * 4 + 0xd8);
            if (surface != 0) {
                u8* handling = (u8*)param_2[4];
                s8 driveType = *(s8*)(handling + 0x5c);
                if (driveType == 'F') {
                    if (i == 0 || i == 2) {
                        curVal = FUN_00357658(f178, *(f32*)&param_2[6], param_1, (u8*)param_2[3], surface, handling);
                    } else {
                        curVal = FUN_00357818(*(f32*)&param_2[6], param_1, (u8*)param_2[3], surface, handling);
                    }
                } else if (driveType == '4') {
                    curVal = FUN_00357658(f178, *(f32*)&param_2[6], param_1, (u8*)param_2[3], surface, handling);
                } else if (driveType == 'R') {
                    if (i == 1 || i == 3) {
                        curVal = FUN_00357658(f178, *(f32*)&param_2[6], param_1, (u8*)param_2[3], surface, handling);
                    } else {
                        curVal = FUN_00357818(*(f32*)&param_2[6], param_1, (u8*)param_2[3], surface, handling);
                    }
                }
                if (maxVal < curVal) {
                    maxVal = curVal;
                }
            }
        }

        if (maxVal > 0.0f) {
            u8* pAudio = (u8*)param_1;
            s8 vol = FUN_002a7120(40.0f, *(f32*)(pAudio + 0x4c), param_1, (u8)(s32)(maxVal * 55.0f));
            pAudio[0x48] = (u8)vol;
            if ((u8)vol != 0) {
                *(s32*)(pAudio + 0x34) = 3;
                u8* p160 = *(u8**)((u8*)param_2[3] + 0x160);
                u8* p78 = *(u8**)(p160 + 0x78);
                if (p78 == NULL) {
                    Unaligned4Pad tmp1;
                    u8 tmp2[16];
                    tmp1.v = *(Unaligned4*)(p160 + 10);
                    p78 = (u8*)FUN_0038e9f8(p160, &tmp1, tmp2);
                    *(u8**)(p160 + 0x78) = p78;
                    p160[4] = tmp2[0];
                }
                u8 type = p78[0x160];
                switch (type) {
                case 2:
                case 0x19:
                    *(s32*)(pAudio + 0x38) = 0xef;
                    *(s32*)(pAudio + 0x44) = FUN_0030c984(maxVal * 13000.0f + 35000.0f);
                    pAudio[0x48] >>= 2;
                    if (pAudio[0x48] == 0) {
                        return 1;
                    }
                    break;
                case 3:
                case 4:
                case 0x12:
                case 0x13:
                case 0x21:
                    *(s32*)(pAudio + 0x38) = 0xaf;
                    *(s32*)(pAudio + 0x44) = FUN_0030c984(maxVal * 3000.0f + 5000.0f);
                    break;
                default:
                    *(s32*)(pAudio + 0x38) = 0x104;
                    s32 freq = FUN_0030c984(maxVal * 5000.0f + 11000.0f);
                    *(s32*)(pAudio + 0x44) = freq;
                    if (param_2[0] == 6) {
                        *(s32*)(pAudio + 0x44) = freq + 2000;
                    }
                    break;
                }
                pAudio[0x71] = 0;
                pAudio[0x3c] = 0;
                pAudio[0x3d] = 0;
                *(s32*)(pAudio + 0x50) = 0;
                pAudio[0x5c] = 0;
                *(s32*)(pAudio + 0x40) = 8;
                *(f32*)(pAudio + 0x54) = 3.0f;
                *(f32*)(pAudio + 0x58) = 40.0f;
                *(s32*)(pAudio + 0x74) = 3;
                FUN_002a7658(D_00514A90, 0);
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003578e0);
#endif

#ifdef NON_MATCHING
} // extern "C"

s32 cAudioManager::ProcessVehicleFlatTyre(cVehicleParams& params) {
    if (params.m_fDistance >= 4900.0f) {
        return 0;
    }

    u8 wheelBurst = 0;
    switch (params.m_VehicleType) {
    case 0:
        for (s32 i = 0; i < 4; i++) {
            u8* state = GetVehicleAudioState(params.m_pVehicle);
            if (state[0xD1 + (u8)i] != 0) {
                wheelBurst++;
            }
        }
        break;
    case 6:
        for (s32 i = 0; i < 2; i++) {
            u8* state = GetVehicleAudioState(params.m_pVehicle);
            if (state[0xD1 + (u8)i] != 0) {
                wheelBurst++;
            }
        }
        break;
    default:
        wheelBurst = 4;
        break;
    }

    if (params.m_pTransmission == NULL) {
        return 1;
    }
    if (wheelBurst == 0) {
        return 1;
    }

    f32 absVel = Fabs(params.m_fVelocityChange);
    if (absVel <= 0.0f) {
        return 1;
    }

    FUN_001b5740(this, &params.m_bDistanceCalculated, params.m_fDistance);
    f32 modifier = MinF(absVel / (params.m_pTransmission->m_fMaxVelocity * 0.5f), 1.0f);
    u8 vol = (u8)(s32)(modifier * 30.0f);
    m_sQueueSample.m_nVolume = (u8)FUN_002a7120(70.0f, m_sQueueSample.m_fDistance, this, vol);
    if (m_sQueueSample.m_nVolume != 0) {
        m_sQueueSample.m_nCounter = 0;
        m_sQueueSample.m_nPriority = 3;
        m_sQueueSample.m_nBankIndex = 0;
        m_sQueueSample.m_bIs2D = 0;

        u8* state = GetVehicleAudioState(params.m_pVehicle);
        if (state[0x160] == 0x13) {
            m_sQueueSample.m_nSampleIndex = 0x14;
            m_sQueueSample.m_nFrequency = ((u32)(0x17A2 * vol) / 0x1E) + 0x3E80;
        } else {
            m_sQueueSample.m_nSampleIndex = 0xF4;
            u32 baseFreq = (u32)FUN_0010df48(D_004CDA08, 0xF4);
            m_sQueueSample.m_nFrequency = ((baseFreq * 3) >> 2) + FUN_0030c984((m_sQueueSample.m_fDistance * (1.0f / 140.0f)) * (f32)baseFreq);
        }

        m_sQueueSample.m_bReflections = 0;
        m_sQueueSample.m_nLoopCount = 0;
        m_sQueueSample.m_bStatic = 0;
        m_sQueueSample.m_fSpeedMultiplier = 6.0f;
        m_sQueueSample.m_MaxDistance = 70.0f;
        m_sQueueSample.m_nFramesToPlay = 4;
        FUN_002a7658(D_00514A90, 0);
    }
    return 1;
}

extern "C" {
s32 FUN_00357d90(void* param_1, s32* param_2) {
    return ((cAudioManager*)param_1)->ProcessVehicleFlatTyre(*(cVehicleParams*)param_2);
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00357d90);
#endif

#ifdef NON_MATCHING
} // extern "C"

s32 cAudioManager::ProcessEngineDamage(cVehicleParams& params) {
    if (params.m_fDistance >= 900.0f) {
        return 0;
    }

    CVehicle* veh = params.m_pVehicle;
    if (veh->m_nModelIndex == -0x3E8) {
        return 1;
    }

    u8* state = GetVehicleAudioState(veh);
    if (state[0xC2] == 5) {
        return 1;
    }

    state = GetVehicleAudioState(params.m_pVehicle);
    if (*(f32*)(state + 0x248) >= 390.0f) {
        return 1;
    }

    u8 vol;
    state = GetVehicleAudioState(params.m_pVehicle);
    if (*(f32*)(state + 0x248) < 250.0f) {
        m_sQueueSample.m_nSampleIndex = 0x44;
        m_sQueueSample.m_nPriority = 7;
        m_sQueueSample.m_nFrequency = FUN_0010df48(D_004CDA08, 0x44);
        vol = 0x3C;
    } else {
        m_sQueueSample.m_nSampleIndex = 0xDC;
        m_sQueueSample.m_nPriority = 7;
        m_sQueueSample.m_nFrequency = 0x6978;
        vol = 0x1E;
    }

    FUN_001b5740(this, &params.m_bDistanceCalculated, params.m_fDistance);
    m_sQueueSample.m_nVolume = (u8)FUN_002a7120(30.0f, m_sQueueSample.m_fDistance, this, vol);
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
        FUN_002a7658(D_00514A90, 0);
    }
    return 1;
}

extern "C" {
s32 FUN_00358110(void* param_1, s32* param_2) {
    return ((cAudioManager*)param_1)->ProcessEngineDamage(*(cVehicleParams*)param_2);
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00358110);
#endif

#ifdef NON_MATCHING
} // extern "C"

s32 cAudioManager::ProcessVehicleDoors(cVehicleParams& params) {
    if (params.m_fDistance >= 1600.0f) {
        return 0;
    }

    FUN_001b5740(this, &params.m_bDistanceCalculated, params.m_fDistance);
    for (u8 i = 0; i < 6; i++) {
        u8* state = GetVehicleAudioState(params.m_pVehicle);
        if (state[0x378 + i] != 2) {
            continue;
        }

        state = GetVehicleAudioState(params.m_pVehicle);
        f32 doorAngle = *(f32*)(state + 0x2B0 + (i << 5));
        f32 closedAngle = *(f32*)((u8*)params.m_pVehicle->m_pHandlingData + 0x144 + (i << 4));
        if (!(doorAngle > closedAngle)) {
            if (!(doorAngle < *(f32*)(state + 4))) {
                continue;
            }
        }

        state = GetVehicleAudioState(params.m_pVehicle);
        f32 vel = Fabs(*(f32*)(state + 0x2B8 + (i << 5)));
        if (vel <= 0.0035f) {
            continue;
        }
        if (vel > 0.3f) {
            vel = 0.3f;
        }

        u8 vol = (u8)(s32)(vel * (100.0f / 0.3f));
        m_sQueueSample.m_nVolume = (u8)FUN_002a7120(40.0f, m_sQueueSample.m_fDistance, this, vol);
        if (m_sQueueSample.m_nVolume != 0) {
            m_sQueueSample.m_nCounter = i + 6;
            u32 sampleIdx = (m_anRandomTable[1] & 3) + 0x63;
            m_sQueueSample.m_nSampleIndex = sampleIdx;
            m_sQueueSample.m_nFrequency = FUN_0010df48(D_004CDA08, sampleIdx) + FUN_002a7560(this, 1000);
            m_sQueueSample.m_nBankIndex = 0;
            m_sQueueSample.m_bIs2D = 0;
            m_sQueueSample.m_nPriority = 10;
            m_sQueueSample.m_nLoopCount = 1;
            m_sQueueSample.m_fSpeedMultiplier = 1.0f;
            m_sQueueSample.m_MaxDistance = 40.0f;
            m_sQueueSample.m_bStatic = 1;
            m_sQueueSample.m_bReflections = 1;
            FUN_002a7658(D_00514A90, 0);
        }
    }
    return 1;
}

extern "C" {
s32 FUN_00358358(void* param_1, s32* param_2) {
    return ((cAudioManager*)param_1)->ProcessVehicleDoors(*(cVehicleParams*)param_2);
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00358358);
#endif

#ifdef NON_MATCHING
} // extern "C"

s32 cAudioManager::ProcessVehicleBurstTyre(cVehicleParams& params) {
    if (params.m_fDistance >= 900.0f) {
        return 0;
    }

    s32 wheelBurst = 0;
    if (params.m_VehicleType == 0) {
        for (u8 i = 0; i < 4; i++) {
            u8* state = GetVehicleAudioState(params.m_pVehicle);
            if (*(s32*)(state + 0xD8 + i * 4) == 1) {
                state = GetVehicleAudioState(params.m_pVehicle);
                if ((f32)state[0xD1 + i] > 0.0f) {
                    wheelBurst = 1;
                    break;
                }
            }
        }
    } else if (params.m_VehicleType == 6) {
        for (u8 i = 0; i < 2; i++) {
            u8* state = GetVehicleAudioState(params.m_pVehicle);
            if (*(s32*)(state + 0xD8 + i * 4) == 1) {
                state = GetVehicleAudioState(params.m_pVehicle);
                if ((f32)state[0xD1 + i] > 0.0f) {
                    wheelBurst = 1;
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
        u8 vol = (u8)(s32)(modifier * 100.0f);
        m_sQueueSample.m_nVolume = (u8)FUN_002a7120(30.0f, m_sQueueSample.m_fDistance, this, vol);
        if (m_sQueueSample.m_nVolume != 0) {
            m_sQueueSample.m_nCounter = 0x5F;
            m_sQueueSample.m_nSampleIndex = 0x11B;
            m_sQueueSample.m_nBankIndex = 0;
            m_sQueueSample.m_bIs2D = 0;
            m_sQueueSample.m_nPriority = 5;
            m_sQueueSample.m_nFrequency = FUN_0030c984(modifier * 5500.0f) + 8000;
            m_sQueueSample.m_nLoopCount = 0;
            m_sQueueSample.m_fSpeedMultiplier = 2.0f;
            m_sQueueSample.m_MaxDistance = 30.0f;
            m_sQueueSample.m_bStatic = 0;
            m_sQueueSample.m_bReflections = 0;
            m_sQueueSample.m_nFramesToPlay = 3;
            FUN_002a7658(D_00514A90, 0);
        }
    }
    return 1;
}

extern "C" {
s32 FUN_00358628(void* param_1, s32* param_2) {
    return ((cAudioManager*)param_1)->ProcessVehicleBurstTyre(*(cVehicleParams*)param_2);
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00358628);
#endif

#ifdef NON_MATCHING
} // extern "C"

s32 cAudioManager::ProcessVehicleHorn(cVehicleParams& params) {
    if (params.m_fDistance >= 1600.0f) {
        return 0;
    }

    u32 pattern = 0;
    CVehicle* veh = params.m_pVehicle;
    if (veh->m_nModelIndex == 0xF4 || veh->m_nModelIndex == 0xE3) {
        return 1;
    }

    u8* state = GetVehicleAudioState(veh);
    if (state[0xC3] == 0) {
        return 1;
    }

    state = GetVehicleAudioState(params.m_pVehicle);
    if (state[0xC2] != 0) {
        state = GetVehicleAudioState(params.m_pVehicle);
        if (state[0xC3] >= 0x2D) {
            state = GetVehicleAudioState(params.m_pVehicle);
            state[0xC3] = 0x2C;
        }

        state = GetVehicleAudioState(params.m_pVehicle);
        if (state[0xC3] == 0x2C) {
            pattern = (m_sQueueSample.m_nEntityIndex + m_FrameCounter) & 7;
        }

        state = GetVehicleAudioState(params.m_pVehicle);
        if (D_004865C8[pattern * 0x2C + (0x2C - state[0xC3])] == 0) {
            return 1;
        }
    }

    FUN_001b5740(this, &params.m_bDistanceCalculated, params.m_fDistance);
    m_sQueueSample.m_nVolume = (u8)FUN_002a7120(40.0f, m_sQueueSample.m_fDistance, this, 0x50);

    s16 modelId = params.m_pVehicle->m_nModelIndex;
    u8* modelInfo = NULL;
    if ((s32)modelId < D_004CD10C) {
        modelInfo = *(u8**)(D_00486518 + modelId * 4);
    }

    if (m_sQueueSample.m_nVolume == 0) {
        return 1;
    }

    m_sQueueSample.m_nCounter = 4;
    m_sQueueSample.m_nPriority = 2;
    m_sQueueSample.m_nSampleIndex = *(u32*)(modelInfo + 0x28C);
    m_sQueueSample.m_nBankIndex = 0;
    m_sQueueSample.m_bIs2D = 0;
    m_sQueueSample.m_fSpeedMultiplier = 5.0f;
    m_sQueueSample.m_MaxDistance = 40.0f;
    m_sQueueSample.m_nFrequency = *(u32*)(modelInfo + 0x290);
    m_sQueueSample.m_bReflections = 0;
    m_sQueueSample.m_nLoopCount = 0;
    m_sQueueSample.m_bStatic = 0;
    m_sQueueSample.m_nFramesToPlay = 4;
    FUN_002a7658(D_00514A90, 0);
    return 1;
}

extern "C" {
s32 FUN_003589b0(void* param_1, s32* param_2) {
    return ((cAudioManager*)param_1)->ProcessVehicleHorn(*(cVehicleParams*)param_2);
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003589b0);
#endif

#ifdef NON_MATCHING
} // extern "C"

s32 cAudioManager::ProcessVehicleSirenOrAlarm(cVehicleParams& params) {
    if (params.m_fDistance >= 12100.0f) {
        return 0;
    }

    u8* state = GetVehicleAudioState(params.m_pVehicle);
    if (state[0xB0] == 0) {
        return 1;
    }

    FUN_001b5740(this, &params.m_bDistanceCalculated, params.m_fDistance);
    state = GetVehicleAudioState(params.m_pVehicle);
    u8 vol = ((*(u64*)(state + 0xC8) >> 35) & 1) ? 0x14 : 0x50;
    m_sQueueSample.m_nVolume = (u8)FUN_002a7120(110.0f, m_sQueueSample.m_fDistance, this, vol);

    s16 modelId = params.m_pVehicle->m_nModelIndex;
    u8* modelInfo = NULL;
    if ((s32)modelId < D_004CD10C) {
        modelInfo = *(u8**)(D_00486518 + modelId * 4);
    }

    if (m_sQueueSample.m_nVolume == 0) {
        return 1;
    }

    m_sQueueSample.m_nCounter = 5;
    if (FUN_00358fe8(this, (s32*)&params) == 0) {
        m_sQueueSample.m_nSampleIndex = *(u32*)(modelInfo + 0x28C);
        m_sQueueSample.m_nFrequency = *(u32*)(modelInfo + 0x290);
    } else {
        if (params.m_pVehicle->m_nEntityStatus == 4) {
            return 1;
        }
        state = GetVehicleAudioState(params.m_pVehicle);
        if (state[0xC3] != 0 && params.m_nIndex != 0x18 && params.m_nIndex != 0x4A) {
            m_sQueueSample.m_nSampleIndex = 0x101;
            if (params.m_nIndex == 0x17) {
                m_sQueueSample.m_nFrequency = 0x317C;
            } else {
                m_sQueueSample.m_nFrequency = FUN_0010df48(D_004CDA08, 0x101);
            }
            m_sQueueSample.m_nCounter = 0x3C;
        } else if (params.m_nIndex == 0x22) {
            m_sQueueSample.m_nSampleIndex = 0xE5;
            m_sQueueSample.m_nFrequency = 0x2CB0;
        } else {
            m_sQueueSample.m_nSampleIndex = *(u32*)(modelInfo + 0x294);
            m_sQueueSample.m_nFrequency = *(u32*)(modelInfo + 0x298);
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
    FUN_002a7658(D_00514A90, 0);
    return 1;
}

extern "C" {
s32 FUN_00358d18(void* param_1, s32* param_2) {
    return ((cAudioManager*)param_1)->ProcessVehicleSirenOrAlarm(*(cVehicleParams*)param_2);
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00358d18);
#endif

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

#ifdef NON_MATCHING
void* FUN_003590a8(void* param_1) {
    u16* p = (u16*)param_1;
    p[0] = 0;
    *(u32*)(p + 4) = 0;
    u32* node = (u32*)FUN_0046fc98(0x1c);
    *(u32*)(p + 6) = 0;
    *(u32**)(p + 4) = node;
    *(u8*)(p + 8) = 0;
    node[0] = 0;
    node[1] = 0;
    node[2] = (u32)node;
    node[3] = (u32)node;
    *(u32*)(p + 0x12) = 1;
    *(u32*)(p + 10) = 0;
    *(u32*)(p + 0xc) = 0;
    *(u32*)(p + 0x10) = 0;
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003590a8);
#endif

#ifdef NON_MATCHING
u32 FUN_00359128(sWaypointManager* mgr, u32 type, const CVector* pos, const CVector* dir,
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
        struct {
            s32 key;
            s32 pad04;
            s32 pad08;
            s32 pad0C;
            s32 val;
            s32 pad14;
        } entry;
        entry.key = (s32)id;
        entry.pad04 = 0;
        entry.pad08 = 0;
        entry.val = 0;
        entry.pad14 = 0;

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

    if (type == *(u16*)(*(u8**)(D_006EDEC0 + 0x74) + 0x3C)) {
        FUN_003597d0(mgr, &data, (u16)type);
    }

    return id;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00359128);
#endif

#ifdef NON_MATCHING
void FUN_00359380(sWaypointManager* mgr, s32 key) {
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
        struct {
            s32 key;
            s32 pad04;
            s32 pad08;
            s32 pad0C;
            s32 val;
            s32 pad14;
        } entry;
        entry.key = key;
        entry.pad04 = 0;
        entry.pad08 = 0;
        entry.val = 0;
        entry.pad14 = 0;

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
void FUN_00359450(sWaypointManager* mgr, s32 key) {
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
        struct {
            s32 key;
            s32 pad04;
            s32 pad08;
            s32 pad0C;
            s32 val;
            s32 pad14;
        } entry;
        entry.key = key;
        entry.pad04 = 0;
        entry.pad08 = 0;
        entry.val = 0;
        entry.pad14 = 0;

        sWaypointMapNode* outIter[4];
        sWaypointMapNode* hint = y;
        FUN_0047b5a8(outIter, map, &hint, &entry);
        y = outIter[0];
    }

    if (y->m_pad14 == *(u16*)(*(u8**)(D_006EDEC0 + 0x74) + 0x3C)) {
        FUN_003596e0((u8*)mgr, y->m_pad14, key);
    } else {
        struct {
            u16 m_nHeader;
            u8 m_nUnk02;
            u8 m_pad03;
            u16 m_nId;
        } pkt;
        pkt.m_nHeader = 6;
        pkt.m_nUnk02 = D_006F3BA8;
        pkt.m_nId = (u16)key;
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

    for (sWaypointMapNode* it = first; it != last; it = (sWaypointMapNode*)FUN_004766a8(it)) {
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
            first = (sWaypointMapNode*)FUN_004766a8(first);
            sWaypointMapNode* head = map->m_head;
            void* node = FUN_00476eb8(toErase, &head->m_parent, &head->m_left, &head->m_right);
            if (node != NULL) {
                FUN_0046fcf0(node, 0x1c);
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
void FUN_003596e0(u8* param_1, u32 param_2, u32 param_3) {
    u32* begin = *(u32**)(param_1 + 0x14);
    u32* end = *(u32**)(param_1 + 0x18);
    while (begin != end) {
        u16* item = (u16*)*begin;
        if (item[0] == param_2 && item[1] == param_3) {
            FUN_002bd1a8(item);
            u32* curEnd = *(u32**)(param_1 + 0x18);
            u32* next = begin + 1;
            if (next != curEnd) {
                FUN_0045cebc(begin, next, (u8*)curEnd - (u8*)next);
            }
            *(u8**)(param_1 + 0x18) = (u8*)curEnd - 4;
            return;
        }
        begin++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003596e0);
#endif

INCLUDE_ASM("asm/nonmatchings/waypoints", func_00359780);

void FUN_003597a8(u8* param_1, u8* param_2, u32 param_3) {
    FUN_003596e0(param_1, param_3, *(u16*)(param_2 + 4));
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
void FUN_003597d0(sWaypointManager* mgr, const sWaypointData* data, u16 id) {
    sWaypointEntry* raw = (sWaypointEntry*)FUN_002bd148(sizeof(sWaypointEntry));
    CVectorPad pos(data->m_vecPos.x, data->m_vecPos.y, data->m_vecPos.z);
    CVectorPad dir(data->m_vecDir.x, data->m_vecDir.y, data->m_vecDir.z);
    CVectorPad right(data->m_vecRight.x, data->m_vecRight.y, data->m_vecRight.z);
    sWaypointEntry* entry = FUN_00359a08(
        raw, id, data->m_nType, &pos, &dir, &right,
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
        newBegin = (sWaypointEntry**)FUN_0046fc98(newBytes);
    } else {
        newBegin = (sWaypointEntry**)FUN_002bd148(newBytes);
    }

    sWaypointEntry** oldBegin = mgr->m_begin;
    sWaypointEntry** newEnd;
    if (pEnd == oldBegin) {
        newEnd = newBegin;
    } else {
        s32 copyBytes = (u8*)pEnd - (u8*)oldBegin;
        newEnd = (sWaypointEntry**)((u8*)FUN_0045cebc(newBegin, oldBegin, copyBytes) + copyBytes);
    }

    *newEnd = entry;
    newEnd++;

    if (oldBegin != NULL) {
        u32 oldBytes = (u32)((mgr->m_capEnd - oldBegin) * 4);
        if (oldBytes < 0x101) {
            FUN_0046fcf0(oldBegin, oldBytes);
        } else {
            FUN_002bd1a8(oldBegin);
        }
    }

    mgr->m_begin = newBegin;
    mgr->m_capEnd = (sWaypointEntry**)((u8*)newBegin + newBytes);
    mgr->m_end = newEnd;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003597d0);
#endif

void FUN_00359a00(u8* param_1, u32 param_2) {
    *(u32*)(param_1 + 0x24) = param_2;
}

#ifdef NON_MATCHING
sWaypointEntry* FUN_00359a08(sWaypointEntry* entry, u16 id, u16 type,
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
        entry->m_vecPos.z = FUN_00196778(entry->m_vecPos.x, entry->m_vecPos.y);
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
void FUN_00359b38(s32 param_1, s32 param_2) {
    if (param_2 == 0xffff && param_1 != 0) {
        D_006F3BA0 = 0x34;
        D_0072A590[0x34] = D_004B8798;
        D_006F3BA8 = 0x35;
        D_0072A590[0x35] = D_004B87A8;
        D_006F3BB0 = 0x36;
        D_0072A590[0x36] = D_004B87B8;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00359b38);
#endif

void FUN_00359ba0(void) {
    FUN_00359b38(1, 0xffff);
}

#ifdef NON_MATCHING
void FUN_00359bc0(f32 param_1, f32 param_2) {
    if (D_004CD2AC == 0 && D_004CD11C == 0) {
        D_004887E0 -= param_1 + FUN_0044a2d0(param_2) * 0.0003f;
        D_004887E4 += param_1 + FUN_0044a0e0(param_2 * 0.7f) * 0.0003f;
    }
    if (D_004887E0 <= 0.0f) {
        D_004887E0 = 1.0f;
    }
    if (D_004887E4 >= 1.0f) {
        D_004887E4 = 0.0f;
    }
    for (s32 i = 0; D_00742B60[i] != 0 && i < 4; i++) {
        FUN_0035ae48(*(u16**)(D_00742B60[i] + 0x2cc));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00359bc0);
#endif

#ifdef NON_MATCHING
void FUN_00359d08(void) {
    FUN_00175198(1, D_004874E0);
    FUN_00175198(11, 1);
    FUN_00175198(8, 5);
    FUN_00175198(9, 6);
    FUN_0035abd8();

    f32 invMaxAgeScale = 0.01f / D_004887EC;
    if (D_00742B60[0] != 0) {
        s16 boatIdx = 0;
        do {
            CVehicle* veh = (CVehicle*)D_00742B60[boatIdx];
            CWaypointTrail* trail = (CWaypointTrail*)veh->m_pUnk2CC;

            f32 dir[2];
            dir[0] = veh->m_matrix.up.x;
            dir[1] = veh->m_matrix.up.y;
            f32 prevDir[2];
            prevDir[0] = dir[0];
            prevDir[1] = dir[1];

            s16 modelId = veh->m_nModelIndex;
            u8* modelInfo = *(u8**)(D_00486518 + modelId * 4);
            f32 baseWidth = *(f32*)(*(u8**)(modelInfo + 0x14) + 0x20) * 0.65f;
            if (modelId == 0x116) {
                baseWidth *= 0.4f;
            }
            f32 w0 = baseWidth;
            f32 a0 = 255.0f;
            if (modelId == 0xE9) {
                w0 = baseWidth + baseWidth;
            }

            f32 buf[4];
            FUN_0045cfb8(buf, 0, sizeof(buf));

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
                    prevDir[0] = dx;
                    prevDir[1] = dy;
                    if (distSq > 13.0f) {
                        draw = 0;
                    }
                }

                f32 p0[2];
                f32 p1[2];
                if (ptIdx == 1) {
                    f32 toTrailX = trail->pos[0][0] - veh->m_matrix.pos.x;
                    f32 toTrailY = trail->pos[0][1] - veh->m_matrix.pos.y;
                    f32 ang1 = FUN_0044a648(toTrailX, -toTrailY);
                    f32 ang2 = 0.0f;
                    if (-veh->m_matrix.up.x != 0.0f || veh->m_matrix.up.y != 0.0f) {
                        ang2 = FUN_0044a648(-veh->m_matrix.up.x, veh->m_matrix.up.y);
                    }
                    f32 diff = FUN_00369178(ang1 - ang2);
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
                        FUN_0035a358(p0, p1, p2, p3, &w0, &w1, &firstAlpha, &a1, buf);
                    } else {
                        FUN_0035a358(p0, p1, p2, p3, &w0, &w1, &a0, &a1, buf);
                    }
                }

                ptIdx++;
                dir[0] = dx;
                dir[1] = dy;
                w0 = w1;
                a0 = a1;
            } while (ptIdx < (s32)trail->count || ptIdx == 1);
        } while (boatIdx < 4 && D_00742B60[boatIdx] != 0);
    }

    FUN_002719f8(0);
    FUN_00175198(6, 1);
    FUN_00175198(4, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00359d08);
#endif

#ifdef NON_MATCHING
void FUN_0035a358(f32* p0, f32* p1, f32* p2, f32* p3, f32* w0, f32* w1, f32* a0, f32* a1, f32* outZ) {
    struct WakeVertex {
        f32 x;
        f32 y;
        f32 z;
        f32 u;
        f32 v;
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    };

    u32 useWaterLevel = (outZ[0] == 0.0f);
    f32 fade = 1.0f;
    f32 zOut[4];
    FUN_0045cfb8(zOut, 0, sizeof(zOut));

    f32 dx = p0[0] - D_006F44D0[12];
    f32 dy = p0[1] - D_006F44D0[13];
    f32 dz = -D_006F44D0[14];
    f32 distSq = dx * dx + dy * dy + dz * dz;

    u8 r = (u8)(s32)MaxF(MinF(*(f32*)(D_00486838 + 0x3350) + 64.0f, 255.0f), 0.0f);
    u8 g = (u8)(s32)MaxF(MinF(*(f32*)(D_00486838 + 0x3354) + 64.0f, 255.0f), 0.0f);
    u8 b = (u8)(s32)MaxF(MinF(*(f32*)(D_00486838 + 0x3358) + 64.0f, 255.0f), 0.0f);
    f32 waveBias = D_004CD42C * 0.2f;

    if (distSq > 4800.0f && distSq < 6400.0f) {
        fade = MinF(MaxF(fade - (distSq - 4800.0f) * 0.00067934784f, 0.0f), fade);
    } else if (distSq >= 6400.0f) {
        fade = 0.0f;
    }

    for (s32 i = 0; i < 3; i++) {
        if (D_0070CE50 > 0x3F9 || D_0070CE54 > 0x1FB) {
            FUN_002719f8(0);
        }

        s32 idx = D_0070CE54;
        WakeVertex* v0 = (WakeVertex*)(D_00709650 + idx * 6);
        WakeVertex* v1 = (WakeVertex*)(D_00709668 + idx * 6);
        WakeVertex* v2 = (WakeVertex*)(D_00709680 + idx * 6);
        WakeVertex* v3 = (WakeVertex*)(D_00709698 + idx * 6);

        f32 t0 = (f32)i * (1.0f / 3.0f);
        f32 t1 = (f32)(i + 1) * (1.0f / 3.0f);
        f32 invT0 = 1.0f - t0;
        f32 invT1 = 1.0f - t1;

        v0->r = r;
        v0->g = g;
        v0->b = b;
        v0->a = (u8)(s32)(fade * *a0 * D_004887D0[i]);

        v1->r = r;
        v1->g = g;
        v1->b = b;
        v1->a = (u8)(s32)(fade * *a0 * D_004887D0[i + 1]);

        v2->r = r;
        v2->g = g;
        v2->b = b;
        v2->a = (u8)(s32)(fade * *a1 * D_004887D0[i + 1]);

        v3->r = r;
        v3->g = g;
        v3->b = b;
        v3->a = (u8)(s32)(fade * *a1 * D_004887D0[i]);

        f32 x0 = invT0 * p0[0] + t0 * p1[0];
        f32 y0 = invT0 * p0[1] + t0 * p1[1];
        f32 x1 = invT1 * p0[0] + t1 * p1[0];
        f32 y1 = invT1 * p0[1] + t1 * p1[1];
        f32 x3 = invT0 * p3[0] + t0 * p2[0];
        f32 y3 = invT0 * p3[1] + t0 * p2[1];
        f32 x2 = invT1 * p3[0] + t1 * p2[0];
        f32 y2 = invT1 * p3[1] + t1 * p2[1];

        f32 u0 = x0 * 0.25f + D_004887E0;
        f32 u1 = x1 * 0.25f + D_004887E0;
        f32 u2 = x2 * 0.25f + D_004887E0;
        f32 u3 = x3 * 0.25f + D_004887E0;
        f32 uBase = FUN_0044a1e8(MinF(MinF(MinF(u3, u2), u1), u0));

        f32 v0_uv = y0 * 0.25f + D_004887E4;
        f32 v1_uv = y1 * 0.25f + D_004887E4;
        f32 v2_uv = y2 * 0.25f + D_004887E4;
        f32 v3_uv = y3 * 0.25f + D_004887E4;
        f32 vBase = FUN_0044a1e8(MinF(MinF(MinF(v3_uv, v2_uv), v1_uv), v0_uv));

        v0->u = u0 - uBase;
        v0->v = v0_uv - vBase;
        v1->u = u1 - uBase;
        v1->v = v1_uv - vBase;
        v2->u = u2 - uBase;
        v2->v = v2_uv - vBase;
        v3->u = u3 - uBase;
        v3->v = v3_uv - vBase;

        f32 z0 = useWaterLevel ? (FUN_0011b088(x0, y0, D_00487504) + waveBias) : outZ[i];
        v0->x = x0;
        v0->y = y0;
        v0->z = z0 + 6.0755f;

        f32 z1 = useWaterLevel ? (FUN_0011b088(x1, y1, D_00487504) + waveBias) : outZ[i + 1];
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

        s16 base = (s16)D_0070CE54;
        s32 idxPos = D_0070CE50;
        D_0070C650[idxPos + 0] = base;
        D_0070C650[idxPos + 1] = base + 2;
        D_0070C650[idxPos + 2] = base + 1;
        D_0070C650[idxPos + 3] = base;
        D_0070C650[idxPos + 4] = base + 3;
        D_0070C650[idxPos + 5] = base + 2;

        D_0070CE54 += 4;
        D_0070CE50 += 6;
    }

    outZ[0] = zOut[0];
    outZ[3] = zOut[3];
    outZ[1] = zOut[1];
    outZ[2] = zOut[2];
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035a358);
#endif
INCLUDE_ASM("asm/nonmatchings/waypoints", func_0035ABD0);

#ifdef NON_MATCHING
void FUN_0035abd8(void) {
    for (s32 i = 0; i < 4; i++) {
        D_00742B60[i] = 0;
    }

    f32 camX = D_006F44D0[12];
    f32 camY = D_006F44D0[13];
    f32 fwdX = D_006F44D0[4];
    f32 fwdY = D_006F44D0[5];
    f32 len = Sqrt(fwdX * fwdX + fwdY * fwdY);
    if (len > 0.0f) {
        fwdX /= len;
        fwdY /= len;
    }

    s32 count = 0;
    s32* pool = D_00487A98;
    for (s32 i = pool[2] - 1; i != -1; i--) {
        CVehicle* veh = NULL;
        if (i >= 0 && i < pool[2] && (((u8*)pool[1])[i] & 0x80) == 0) {
            veh = (CVehicle*)((u8*)pool[0] + i * 0x8C0);
        }
        if (veh == NULL) {
            continue;
        }
        CWaypointTrail* trail = (CWaypointTrail*)veh->m_pUnk2CC;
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
            D_00742B60[count++] = (s32)veh;
        } else {
            f32 minDistSq = 999999.9f;
            s32 bestIdx = -1;
            for (s32 j = 0; j < 4; j++) {
                CVehicle* v = (CVehicle*)D_00742B60[j];
                f32 vx = v->m_matrix.pos.x - camX;
                f32 vy = v->m_matrix.pos.y - camY;
                f32 dSq = vx * vx + vy * vy;
                if (dSq < minDistSq) {
                    minDistSq = dSq;
                    bestIdx = j;
                }
            }
            if (bestIdx != -1 && (distSq < minDistSq || veh->m_nEntityStatus == 0)) {
                D_00742B60[bestIdx] = (s32)veh;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035abd8);
#endif

void FUN_0035ae48(u16* param_1) {
    CWaypointTrail* trail = (CWaypointTrail*)param_1;
    u8* pf = (u8*)trail->timer;
    for (u16 i = 0; i < 0x20; i++) {
        f32* pTimer = (f32*)(pf + i * 4);
        f32 val = *pTimer;
        if (val > 0.0f) {
            if (val > D_004CD110) {
                *pTimer = val - D_004CD110;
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

#ifdef NON_MATCHING
void FUN_0035aeb8(u16* param_1, u8* param_2) {
    CWaypointTrail* trail = (CWaypointTrail*)param_1;
    CEntity* ent = (CEntity*)param_2;
    f32 distSq = D_004887E8 * D_004887E8;
    if (ent->m_nModelIndex == 0xaa) {
        distSq *= 0.125f;
    }
    if (trail->timer[0] <= 0.0f) {
        trail->pos[0][0] = ent->m_matrix.pos.x;
        trail->pos[0][1] = ent->m_matrix.pos.y;
        trail->count = 1;
        trail->timer[0] = D_004887EC;
        return;
    }
    f32 dx = ent->m_matrix.pos.x - trail->pos[0][0];
    f32 dy = ent->m_matrix.pos.y - trail->pos[0][1];
    if (dx * dx + dy * dy > distSq) {
        s32 maxPts;
        if (ent->m_nEntityStatus == 0) {
            maxPts = (trail->count < 0x1f) ? (s32)trail->count : 0x1f;
        } else if (*(u8*)(param_2 + 0x264) == 2) {
            maxPts = (trail->count < 0x14) ? (s32)trail->count : 0x14;
        } else {
            maxPts = (trail->count < 0xf) ? (s32)trail->count : 0xf;
        }
        for (u16 i = maxPts; i != 0; i--) {
            trail->pos[i][0] = trail->pos[i - 1][0];
            trail->pos[i][1] = trail->pos[i - 1][1];
            trail->timer[i] = trail->timer[i - 1];
        }
        trail->pos[0][0] = ent->m_matrix.pos.x;
        trail->pos[0][1] = ent->m_matrix.pos.y;
        trail->timer[0] = D_004887EC;
        if (trail->count < 0x20) {
            trail->count++;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035aeb8);
#endif

s32 FUN_0035b038(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 1, D_0050DEF8);
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_001153b0(D_0048F548, D_0050DEF8[0]);
    return 0;
}

s32 FUN_0035b098(void) {
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_00115430(D_0048F548);
    return 0;
}

#ifdef NON_MATCHING
s32 FUN_0035b0d8(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 2, D_0050DEF8);
    GetRadar()->ChangeBlipColour(D_0050DEF8[0], D_0050DEF8[1]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b0d8);
#endif

#ifdef NON_MATCHING
s32 FUN_0035b148(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 2, D_0050DEF8);
    GetRadar()->ChangeBlipBrightness(D_0050DEF8[0], D_0050DEF8[1]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b148);
#endif

s32 FUN_0035b1b8(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 5, D_0050DEF8);
    f32 x = *(f32*)&D_0050DEF8[0];
    f32 y = *(f32*)&D_0050DEF8[1];
    f32 z = *(f32*)&D_0050DEF8[2];
    if (z == -100.0f || z <= LoadFpuConst(-250.0f)) {
        z = FUN_00196778(x, y);
    }
    s32 thread = FUN_00254dc8(param_1, *(u32*)(param_1 + 0x10));
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    D_0050DEF8[0] = GetRadar()->SetCoordBlip(4, &pos, D_0050DEF8[3], D_0050DEF8[4]);
    FUN_00254f70(param_1, param_1 + 0x10, 1);
    return 0;
}

#ifdef NON_MATCHING
s32 FUN_0035b310(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 2, D_0050DEF8);
    GetRadar()->ChangeBlipDisplay(D_0050DEF8[0], D_0050DEF8[1]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b310);
#endif

#ifdef NON_MATCHING
s32 FUN_0035b380(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 1, D_0050DEF8);
    FUN_004717d0(D_00487A98, D_0050DEF8[0]);
    s32 thread = FUN_00254dc8(param_1, *(u32*)(param_1 + 0x10));
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    s32 blip = GetRadar()->SetEntityBlip(1, D_0050DEF8[0], 0, 3);
    GetRadar()->ChangeBlipDisplay(blip, 3);
    D_0050DEF8[0] = blip;
    FUN_00254f70(param_1, param_1 + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b380);
#endif

#ifdef NON_MATCHING
s32 FUN_0035b498(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 1, D_0050DEF8);
    FUN_00471788(D_00487A94, D_0050DEF8[0]);
    s32 thread = FUN_00254dc8(param_1, *(u32*)(param_1 + 0x10));
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    s32 blip = GetRadar()->SetEntityBlip(2, D_0050DEF8[0], 0, 3);
    GetRadar()->ChangeBlipDisplay(blip, 3);
    D_0050DEF8[0] = blip;
    FUN_00254f70(param_1, param_1 + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b498);
#endif

#ifdef NON_MATCHING
s32 FUN_0035b5b0(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 1, D_0050DEF8);
    FUN_00471818(D_00487AA4, D_0050DEF8[0]);
    s32 thread = FUN_00254dc8(param_1, *(u32*)(param_1 + 0x10));
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    s32 blip = GetRadar()->SetEntityBlip(3, D_0050DEF8[0], 1, 3);
    GetRadar()->ChangeBlipDisplay(blip, 3);
    D_0050DEF8[0] = blip;
    FUN_00254f70(param_1, param_1 + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b5b0);
#endif

#ifdef NON_MATCHING
s32 FUN_0035b6c8(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 3, D_0050DEF8);
    f32 x = *(f32*)&D_0050DEF8[0];
    f32 y = *(f32*)&D_0050DEF8[1];
    f32 z = *(f32*)&D_0050DEF8[2];
    if (z == -100.0f || z <= -250.0f) {
        z = FUN_00196778(x, y);
    }
    s32 thread = FUN_00254dc8(param_1, *(u32*)(param_1 + 0x10));
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    s32 blip = GetRadar()->SetCoordBlip(4, &pos, 5, 3);
    GetRadar()->ChangeBlipDisplay(blip, 3);
    D_0050DEF8[0] = blip;
    FUN_00254f70(param_1, param_1 + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b6c8);
#endif

#ifdef NON_MATCHING
s32 FUN_0035b840(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 2, D_0050DEF8);
    GetRadar()->ChangeBlipScale(D_0050DEF8[0], D_0050DEF8[1]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b840);
#endif

#ifdef NON_MATCHING
s32 FUN_0035b8b0(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 4, D_0050DEF8);
    f32 x = *(f32*)&D_0050DEF8[0];
    f32 y = *(f32*)&D_0050DEF8[1];
    f32 z = *(f32*)&D_0050DEF8[2];
    if (z == -100.0f || z <= -250.0f) {
        z = FUN_00196778(x, y);
    }
    s32 thread = FUN_00254dc8(param_1, *(u32*)(param_1 + 0x10));
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    s32 blip = GetRadar()->SetCoordBlip(5, &pos, 2, 3);
    GetRadar()->SetBlipSprite(blip, D_0050DEF8[3]);
    D_0050DEF8[0] = blip;
    FUN_00254f70(param_1, param_1 + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b8b0);
#endif

#ifdef NON_MATCHING
s32 FUN_0035ba30(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 4, D_0050DEF8);
    f32 x = *(f32*)&D_0050DEF8[0];
    f32 y = *(f32*)&D_0050DEF8[1];
    f32 z = *(f32*)&D_0050DEF8[2];
    if (z == -100.0f || z <= -250.0f) {
        z = FUN_00196778(x, y);
    }
    s32 thread = FUN_00254dc8(param_1, *(u32*)(param_1 + 0x10));
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    s32 blip = GetRadar()->SetCoordBlip(4, &pos, 5, 3);
    GetRadar()->SetBlipSprite(blip, D_0050DEF8[3]);
    D_0050DEF8[0] = blip;
    FUN_00254f70(param_1, param_1 + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035ba30);
#endif

#ifdef NON_MATCHING
s32 FUN_0035bbb0(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 4, D_0050DEF8);
    f32 x = *(f32*)&D_0050DEF8[0];
    f32 y = *(f32*)&D_0050DEF8[1];
    f32 z = *(f32*)&D_0050DEF8[2];
    if (z == -100.0f || z <= -250.0f) {
        z = FUN_00196778(x, y);
    }
    s32 thread = FUN_00254dc8(param_1, *(u32*)(param_1 + 0x10));
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    s32 blip = GetRadar()->SetShortRangeCoordBlip(4, &pos, 5, 3);
    GetRadar()->SetBlipSprite(blip, D_0050DEF8[3]);
    D_0050DEF8[0] = blip;
    FUN_00254f70(param_1, param_1 + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035bbb0);
#endif

#ifdef NON_MATCHING
s32 FUN_0035bd30(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 1, D_0050DEF8);
    s32 idx = FUN_001e2ce0(D_0050DEF8[0]);
    u8* pickup = D_004EA740 + idx * 0x40;
    s32 handle = *(s32*)(pickup + 0x20);
    s32 thread = FUN_00254dc8(param_1, *(u32*)(param_1 + 0x10));
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    s32 obj = FUN_00472e20(D_00487AA4, handle);
    s32 blip = GetRadar()->SetEntityBlip(3, obj, 1, 3);
    GetRadar()->ChangeBlipDisplay(blip, 3);
    D_0050DEF8[0] = blip;
    FUN_00254f70(param_1, param_1 + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035bd30);
#endif

#ifdef NON_MATCHING
s32 FUN_0035be70(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 4, D_0050DEF8);
    f32 x = *(f32*)&D_0050DEF8[0];
    f32 y = *(f32*)&D_0050DEF8[1];
    f32 z = *(f32*)&D_0050DEF8[2];
    if (z == -100.0f || z <= -250.0f) {
        z = FUN_00196778(x, y);
    }
    s32 thread = FUN_00254dc8(param_1, *(u32*)(param_1 + 0x10));
    if (GetRadar()->GetBlipIndex(thread) != -1) {
        GetRadar();
    }
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    s32 blip = GetRadar()->SetShortRangeCoordBlip(5, &pos, 2, 3);
    GetRadar()->SetBlipSprite(blip, D_0050DEF8[3]);
    D_0050DEF8[0] = blip;
    FUN_00254f70(param_1, param_1 + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035be70);
#endif

s32 FUN_0035bff0(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 1, D_0050DEF8);
    f32 value = *(f32*)&D_0050DEF8[0];
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_00111128(D_0048F548, value);
    return 0;
}

} // extern "C"
