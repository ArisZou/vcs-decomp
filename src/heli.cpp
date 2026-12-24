#include "common.h"
#include "CAutomobile.h"

extern "C" {
    extern void* D_00491AC0;
    extern s32 D_004CD10C;
    extern void** D_00486518;
    extern s32 D_0048A4B4;
    extern CVector D_007124B0;
    extern f32 D_004CD110;
    extern f32 D_0048A4B8;
    extern s32 D_0048F048;

    void CAutomobile_Construct(void* self, s32 modelIndex, u8 createdBy, s32 unk) __asm__("FUN_001337f0");
    void FUN_003e5fa8(void* door);
    void FUN_003e5fd0(void* door, s32 inChrg);
    void FUN_001344d0(void* self, s32 inChrg);
    void FUN_003e6910(void* self);
    void FUN_001345a0(void* self);
    void FUN_00140af0(void* self);
    f32 FUN_0044aa28(f32 a, f32 b);
    void CPhysical_ApplyTurnForce(f32 jx, f32 jy, f32 jz, f32 px, f32 py, f32 pz, void* self) __asm__("FUN_00347e78");
    void FUN_0013a0a0(void* self);
    void FUN_003f0a58(void* self, s32 a, s32 b, void* ped, s32 c);
    s32 FUN_0020c310(void* ped);
    void FUN_0036d5e8(void* self);
    void* FUN_002852a8(s32 pad);
    void FUN_0014ca80(void* self, u8 a);
    s32 FUN_00285460(void* pad);
    void FUN_0033e238(void* a, void* self, void* door, u32 b, s32 c);
    void FUN_00141fe8(void* self);
    void FUN_00394ba0(void* mi, s32 a, void* out, s32 b);
    void FUN_003f1fa8(f32 a, f32 b, void* node, void* pos, s32 c);
    f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648");
    f32 GameCos(f32 a) __asm__("FUN_0044a0e0");
    f32 GameSin(f32 a) __asm__("FUN_0044a2d0");
    void FUN_003f46a8(void* dm);
    void CDamageManager_SetDoorStatus(void* dm, s32 a, s32 b) __asm__("FUN_003f47b0");
    void FUN_002c01f8(void* a, void* b, s32 c);
    void FUN_00394210(void);
    void CDamageManager_SetWheelStatus(void* dm, s32 a, s32 b) __asm__("FUN_003f4790");
    void FUN_00137e28(void* self, s32 a, s32 b, s32 c);
    void FUN_00137ff8(void* self, s32 a, s32 b, s32 c);
    void FUN_0046fe00(void);
    s32 FUN_00225148(f32 a, s32 b, void* c, s32 d, s32 e);
    void FUN_00219418(void* a, s32 b);
    void* FUN_00219438(void* a);
    void FUN_0018ece8(void* a, void* b, void* c);
    void FUN_002fd838(void);
    void FUN_002fd668(void);
    void FUN_002fd098(void);
    void FUN_003021c0(void* a);
    void FUN_002022f0(void* a, s32 b, s32 c, s32 d);
    s32 FUN_00224fd0(s32 a, void* b, s32 c, s32 d);
    void* CVehicle_GetPassenger(void* self, s32 idx) __asm__("FUN_003f3968");
    void FUN_00300818(void* a, void* self, s16 b, s32 c);
    s32 FUN_0020c320(void* a);
    void FUN_00307550(void* a, void* b);
    void* FUN_0024a430(void);
}

struct CHeliPadState {
    u8 m_pad00[0x96];
    u16 m_bDisableThrottle;                 // 0x96
};

struct CHeliModelInfo {
    u8 m_pad00[0x3C];
    tFlyingHandlingData* m_pFlyingHandling; // 0x3C
};

struct CHeliPed : public CEntity {
    u8 m_pad60[0x168];
    u64 m_nPedFlags;                        // 0x1C8
    u8 m_pad1D0[0x13C];
    s32 m_nEnterTask;                       // 0x30C
    u8 m_pad310[0x240];
    s32 m_nPedType;                         // 0x550
    u8 m_pad554[0x370];
    s32 m_nPedState;                        // 0x8C4
    u8 m_pad8C8[0x2A];
    u16 m_nDoorNode;                        // 0x8F2
    u8 m_pad8F4[0x28];
    s32 m_bJackingPlayer;                   // 0x91C
};

struct CHeli : public CAutomobile {
    tFlyingHandlingData* m_pFlyingHandling; // 0x820
    s32 m_nUnk824;                          // 0x824
    u8 m_pad828[0x04];                      // 0x828..0x82B
    f32 m_fRollFactor;                      // 0x82C
    u8 m_pad830[0x04];                      // 0x830..0x833
    f32 m_fThrottle;                        // 0x834
    u8 m_pad838[0x08];                      // 0x838..0x83F
    f32 m_fRotorSpeed;                      // 0x840
    f32 m_fRotorUnk844;                     // 0x844
    f32 m_fRotorUnk848;                     // 0x848
    f32 m_fRotorUnk84C;                     // 0x84C
    u64 m_nHeliFlags;                       // 0x850

    inline void ProcessHeliControl() {
        typedef void (*HeliControlFn)(CHeli*);
        HeliControlFn* vtbl = static_cast<HeliControlFn*>(m_vtable);
        vtbl[0xF4 / 4](this);
    }
};

extern "C" {
    extern void* gHeliVtable __asm__("D_00491AC0");
    extern s32 gNumModelInfos __asm__("D_004CD10C");
    extern CHeliModelInfo** gModelInfoPtrs __asm__("D_00486518");
    extern s32 gHeliWindEnabled __asm__("D_0048A4B4");
    extern CVector gHeliWindDamping __asm__("D_007124B0");
    extern f32 gTimeStep __asm__("D_004CD110");
    extern f32 gHeliThrustScale __asm__("D_0048A4B8");
    extern s32 gPedAnimGroup __asm__("D_0048F048");

    void DestroyRwMatrix(void* matrix) __asm__("FUN_002c04c8");
    void InitHeliDoorData(s32* doorData) __asm__("FUN_003e5fa8");
    void DestroyHeliDoorData(s32* doorData, s32 inCharge) __asm__("FUN_003e5fd0");
    void DestroyAutomobile(CHeli* heli, s32 inCharge) __asm__("FUN_001344d0");
    void FreeVehicleMemory(CHeli* heli) __asm__("FUN_003e6910");
    void FixAutomobile(CHeli* heli) __asm__("FUN_001345a0");
    void ProcessHeliBase(CHeli* heli) __asm__("FUN_00140af0");
    f32 PowF(f32 base, f32 exponent) __asm__("FUN_0044aa28");
    void UpdateHeliDriverState(CHeli* heli) __asm__("FUN_0036d5e8");
    s32 IsPedPlayer(CHeliPed* ped) __asm__("FUN_0020c310");
    void GetVehicleModelDummyPos(CHeliModelInfo* modelInfo, s32 dummyId, CVectorPad* outPos, s32 flags) __asm__("FUN_00394ba0");
    void EnsurePedAnimGroup() __asm__("FUN_0046fe00");
    s32 CreateEnterCarTaskWithTimeout(f32 timeout, s32 animGroup, RwObject* rwObj, s32 unk824, s32 animId) __asm__("FUN_00225148");
    s32 CAnimManager_AddAnimation(s32 animGroup, RwObject* rwObj, s32 unk824, s32 animId) __asm__("FUN_00224fd0");
    void SetPedPrimaryTask(CHeliPed* ped, s32 task) __asm__("FUN_00219418");
    void* GetPedPrimaryTask(CHeliPed* ped) __asm__("FUN_00219438");
    void SetTaskCallback(void* task, void (*callback)(), CHeliPed* ped) __asm__("FUN_0018ece8");
    void OnEnterCarTaskComplete() __asm__("FUN_002fd838");
    void OnJackCarTaskComplete() __asm__("FUN_002fd668");
    void OnPullOutTaskComplete() __asm__("FUN_002fd098");
    void ClearPedEnterCarState(CHeliPed* ped) __asm__("FUN_003021c0");
    void AddPedEvent(CHeliPed* ped, s32 duration, s32 eventType, s32 flags) __asm__("FUN_002022f0");
    void NotifyPedRemovedFromCar(CHeliPed* targetPed, CHeli* heli, u16 doorNode, s32 flags) __asm__("FUN_00300818");
    s32 IsPedTargetValid(CHeliPed* ped) __asm__("FUN_0020c320");
    void ProcessAutomobileControlInputs(CHeli* heli, u8 padNum) __asm__("FUN_0014ca80");
    CHeliPadState* GetPad(s32 padNum) __asm__("FUN_002852a8");
    s32 GetHeliThrottleInput(CHeliPadState* pad) __asm__("FUN_00285460");
    void AddHeliDoorAnimation(void* animInfo, CHeli* heli, s32* doorData, tFlyingHandlingData* handling, s32 flags) __asm__("FUN_0033e238");
    void ClumpForAllAtomics(RwObject* rwObject, void (*callback)(), s32 data) __asm__("FUN_002c01f8");
    void SetAtomicRenderCallback() __asm__("FUN_00394210");
    void SetupHeliRotorNode(CHeli* heli, s32 nodeId, s32 a, s32 b) __asm__("FUN_00137e28");
    void SetupHeliRearRotorNode(CHeli* heli, s32 nodeId, s32 a, s32 b) __asm__("FUN_00137ff8");
    void NotifyTargetPedJacked(CHeliPed* targetPed, CHeliPed* attackerPed) __asm__("FUN_00307550");
    CHeliPed* FindPlayerPed() __asm__("FUN_0024a430");
}

static inline f32 sqrtf_ee(f32 x) {
    f32 res;
    __asm__("sqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

extern "C" {
void FUN_00401c90(void* self);
void FUN_00402d28(void* self);

#ifdef NON_MATCHING
CHeli* CHeli_Construct(CHeli* heli, s32 modelIndex, u8 createdBy) __asm__("FUN_00401b58");
CHeli* CHeli_Construct(CHeli* heli, s32 modelIndex, u8 createdBy) {
    heli->Construct(modelIndex, createdBy, 0);
    heli->m_vtable = &gHeliVtable;
    InitHeliDoorData(&heli->m_nUnk824);
    CHeliModelInfo* modelInfo = (modelIndex < gNumModelInfos) ? gModelInfoPtrs[modelIndex] : NULL;
    heli->m_nUnk824 = 0x3D;
    heli->m_pFlyingHandling = modelInfo->m_pFlyingHandling;
    heli->m_vehType = 9;
    heli->m_fRotorSpeed = 0.0f;
    heli->m_fRotorUnk844 = 0.0f;
    heli->m_fRotorUnk848 = 0.0f;
    heli->m_fRotorUnk84C = 0.0f;
    heli->m_pFlyingHandling = modelInfo->m_pFlyingHandling;
    FUN_00401c90(heli);
    heli->m_fSteerAngle = 0.0f;
    heli->m_nHeliFlags &= ~1ULL;
    FUN_00402d28(heli);
    return heli;
}
#else
INCLUDE_ASM("asm/nonmatchings/heli", FUN_00401b58);
#endif

#ifdef NON_MATCHING
void CHeli_Destroy(CHeli* heli, s32 inCharge) __asm__("FUN_00401c28");
void CHeli_Destroy(CHeli* heli, s32 inCharge) {
    heli->m_vtable = &gHeliVtable;
    DestroyHeliDoorData(&heli->m_nUnk824, 2);
    DestroyAutomobile(heli, 0);
    if (inCharge & 1) {
        FreeVehicleMemory(heli);
    }
}
#else
void FUN_00401c28(void* self, s32 inChrg) {
    u8* p = (u8*)self;
    *(void**)(p + 0x5C) = &D_00491AC0;
    FUN_003e5fd0(p + 0x824, 2);
    FUN_001344d0(self, 0);
    if (inChrg & 1) {
        FUN_003e6910(self);
    }
}
#endif

#ifdef NON_MATCHING
void CHeli_Fix(CHeli* heli) __asm__("FUN_00401c90");
void CHeli_Fix(CHeli* heli) {
    heli->m_fRotorSpeed = 1.0f;
    FixAutomobile(heli);
}
#else
void FUN_00401c90(void* self) {
    *(f32*)((u8*)self + 0x840) = 1.0f;
    FUN_001345a0(self);
}
#endif

#ifdef NON_MATCHING
void CHeli_CallBase140af0(CHeli* heli) __asm__("FUN_00401cb8");
void CHeli_CallBase140af0(CHeli* heli) {
    ProcessHeliBase(heli);
}
#else
void FUN_00401cb8(void* self) {
    FUN_00140af0(self);
}
#endif

#ifdef NON_MATCHING
void CHeli_ProcessControl(CHeli* heli) __asm__("FUN_00401cd8");
void CHeli_ProcessControl(CHeli* heli) {
    if (heli->m_nEntityStatus == STATUS_PLAYER && gHeliWindEnabled != 0) {
        CVector wind = gHeliWindDamping;
        f32 damping = wind.x;
        f32 sideDamping = 0.5f;
        f32 dotRight = DotProduct(heli->m_matrix.right, heli->m_vecMoveSpeed);
        f32 dotUp = DotProduct(heli->m_matrix.up, heli->m_vecMoveSpeed);
        tFlyingHandlingData* flyingHandling = heli->m_pFlyingHandling;
        if (heli->m_aWheelSuspHeights[0] == 1.0f && heli->m_aWheelSuspHeights[2] == 1.0f) {
            sideDamping = 0.995f;
            if ((heli->m_aWheelSuspHeights[1] >= 1.0f && heli->m_aWheelSuspHeights[3] >= 1.0f) || heli->m_matrix.up.z <= 0.0f) {
                damping = 0.995f;
            } else {
                f32 diff = __builtin_fabsf(flyingHandling->m_fAttackLift - heli->m_matrix.up.z) * 0.25f;
                if (diff >= 0.07f) {
                    diff = 0.07f;
                }
                damping = gHeliWindDamping.x - diff;
            }
        } else if (heli->m_aWheelTimer[1] == 1.0f && heli->m_aWheelTimer[3] == 1.0f) {
            sideDamping = 0.995f;
            if (heli->m_matrix.up.z < 0.0f) {
                f32 diff = __builtin_fabsf(flyingHandling->m_fMoveRes - heli->m_matrix.up.z) * 0.3f;
                if (diff >= 0.1f) {
                    diff = 0.1f;
                }
                damping = gHeliWindDamping.x * (diff + 0.9f);
            }
        }
        f32 vertFactor = wind.y * (1.0f / (dotUp * 1.0f * dotUp + 1.0f));
        f32 sidePow = PowF(damping * (1.0f / (sideDamping * dotRight * dotRight + 1.0f)), gTimeStep);
        f32 vertPow = PowF(vertFactor, gTimeStep);
        f32 deltaUp = dotUp * vertPow - dotUp;
        f32 deltaRight = dotRight * sidePow - dotRight;
        f32 turnMass = heli->m_fTurnMass;
        const CVectorPad& centreOfMass = heli->CentreOfMass();
        heli->ApplyTurnForce(
            turnMass * deltaUp * -heli->m_matrix.at.x,
            turnMass * deltaUp * -heli->m_matrix.at.y,
            turnMass * deltaUp * -heli->m_matrix.at.z,
            heli->m_matrix.right.x + heli->m_matrix.right.x * centreOfMass.x + heli->m_matrix.up.x * centreOfMass.y + heli->m_matrix.at.x * centreOfMass.z,
            heli->m_matrix.right.y + heli->m_matrix.right.y * centreOfMass.x + heli->m_matrix.up.y * centreOfMass.y + heli->m_matrix.at.y * centreOfMass.z,
            heli->m_matrix.right.z + heli->m_matrix.right.z * centreOfMass.x + heli->m_matrix.up.z * centreOfMass.y + heli->m_matrix.at.z * centreOfMass.z
        );
        turnMass = heli->m_fTurnMass;
        heli->ApplyTurnForce(
            turnMass * deltaRight * heli->m_matrix.at.x,
            turnMass * deltaRight * heli->m_matrix.at.y,
            turnMass * deltaRight * heli->m_matrix.at.z,
            heli->m_matrix.up.x + heli->m_matrix.right.x * centreOfMass.x + heli->m_matrix.up.x * centreOfMass.y + heli->m_matrix.at.x * centreOfMass.z,
            heli->m_matrix.up.y + heli->m_matrix.right.y * centreOfMass.x + heli->m_matrix.up.y * centreOfMass.y + heli->m_matrix.at.y * centreOfMass.z,
            heli->m_matrix.up.z + heli->m_matrix.right.z * centreOfMass.x + heli->m_matrix.up.z * centreOfMass.y + heli->m_matrix.at.z * centreOfMass.z
        );
    }
    heli->ProcessControl();
    if (heli->m_matrix.at.z < 0.0f && heli->m_pDriver != NULL) {
        heli->RemoveOccupant(0x2F, 0, heli->m_pDriver, 0);
    }
}
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/heli", FUN_00401cd8);
#endif

#ifdef NON_MATCHING
s32 CHeli_ProcessPlayerControl(CHeli* heli) __asm__("FUN_004022d8");
s32 CHeli_ProcessPlayerControl(CHeli* heli) {
    heli->AutoPilot.m_bSlowedDownBecauseOfPeds = 0;
    heli->AutoPilot.m_bSlowedDownBecauseOfCars = 0;
    tHandlingData* handling = static_cast<tHandlingData*>(heli->m_pHandlingData);
    heli->CentreOfMass() = handling->m_vecCentreOfMass;
    CHeliPed* driver = reinterpret_cast<CHeliPed*>(heli->m_pDriver);
    if (driver == NULL) {
        return 0;
    }
    if (IsPedPlayer(driver) == 0) {
        return 0;
    }
    UpdateHeliDriverState(heli);
    driver = reinterpret_cast<CHeliPed*>(heli->m_pDriver);
    if (driver != NULL && IsPedPlayer(driver) != 0) {
        heli->ProcessControlInputs(static_cast<u8>(driver->m_nPedType));
        FUN_002852a8(0);
    }
    f32 forwardSpeed = DotProduct(heli->m_vecMoveSpeed, heli->m_matrix.right);
    f32 throttle = heli->m_fThrottle;
    tFlyingHandlingData* flyingHandling = heli->m_pFlyingHandling;
    if (throttle < 0.0f && forwardSpeed < flyingHandling->m_fYaw) {
        f32 force;
        if (heli->m_nWheelsOnGround == 0) {
            force = throttle * heli->m_fTurnMass * gHeliThrustScale;
        } else if (heli->m_fBrakePedal == 0.0f && !heli->m_bUnk45) {
            f32 speedSq = heli->m_vecFrictionMoveSpeed.MagnitudeSqr();
            if (speedSq > 0.1f) {
                speedSq = 0.1f;
            }
            force = throttle * heli->m_fTurnMass * flyingHandling->m_fYawStab * speedSq;
        } else {
            force = 0.0f;
        }
        f32 impulse = -force * gTimeStep;
        const CVectorPad& centreOfMass = heli->CentreOfMass();
        heli->ApplyTurnForce(
            impulse * heli->m_matrix.at.x,
            impulse * heli->m_matrix.at.y,
            impulse * heli->m_matrix.at.z,
            centreOfMass.x + heli->m_matrix.up.x,
            centreOfMass.y + heli->m_matrix.up.y,
            centreOfMass.z + heli->m_matrix.up.z
        );
    } else if (throttle > 0.0f && forwardSpeed > -flyingHandling->m_fThrust) {
        f32 force = 0.0f;
        if (heli->m_nWheelsOnGround == 0) {
            force = throttle * heli->m_fTurnMass * gHeliThrustScale;
        } else if (heli->m_fBrakePedal > 0.0f) {
            f32 speedSq = heli->m_vecFrictionMoveSpeed.MagnitudeSqr();
            if (speedSq > 0.1f) {
                speedSq = 0.1f;
            }
            force = throttle * heli->m_fTurnMass * flyingHandling->m_fThrustFallOff * speedSq;
        }
        f32 impulse = -force * gTimeStep;
        const CVectorPad& centreOfMass = heli->CentreOfMass();
        heli->ApplyTurnForce(
            impulse * heli->m_matrix.at.x,
            impulse * heli->m_matrix.at.y,
            impulse * heli->m_matrix.at.z,
            centreOfMass.x + heli->m_matrix.up.x,
            centreOfMass.y + heli->m_matrix.up.y,
            centreOfMass.z + heli->m_matrix.up.z
        );
    }
    flyingHandling = heli->m_pFlyingHandling;
    f32 rollDamp = PowF(flyingHandling->m_fRollStab, gTimeStep);
    handling = static_cast<tHandlingData*>(heli->m_pHandlingData);
    heli->m_fRollFactor = rollDamp * heli->m_fRollFactor
        - (1.0f - rollDamp) * ((flyingHandling->m_fRoll * heli->m_fSteerAngle) / (handling->m_fSteeringLock * 0.017453294f));
    heli->ProcessHeliControl();
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/heli", FUN_004022d8);
#endif

#ifdef NON_MATCHING
void CHeli_ProcessControlInputs(CHeli* heli, u8 padNum) __asm__("FUN_004026e8");
void CHeli_ProcessControlInputs(CHeli* heli, u8 padNum) {
    ProcessAutomobileControlInputs(heli, padNum);
    s32 input = GetHeliThrottleInput(GetPad(padNum));
    f32 hi = 1.0f;
    f32 lo = -1.0f;
    f32 val = heli->m_fThrottle + ((f32)(-input) * 0.0078125f - heli->m_fThrottle) * (gTimeStep * 0.2f);
    heli->m_fThrottle = hi <? (lo >? val);
    CHeliPadState* pad = GetPad(padNum);
    if (pad->m_bDisableThrottle != 0) {
        heli->m_fThrottle = 0.0f;
    }
}
#else
void FUN_004026e8(void* self, u8 padNum) {
    FUN_0014ca80(self, padNum);
    s32 input = FUN_00285460(FUN_002852a8(padNum));
    u8* p = (u8*)self;
    f32 hi = 1.0f;
    f32 lo = -1.0f;
    f32 val = *(f32*)(p + 0x834) + ((f32)(-input) * 0.0078125f - *(f32*)(p + 0x834)) * (D_004CD110 * 0.2f);
    *(f32*)(p + 0x834) = hi <? (lo >? val);
    u8* pad = (u8*)FUN_002852a8(padNum);
    if (*(u16*)(pad + 0x96) != 0) {
        *(f32*)(p + 0x834) = 0.0f;
    }
}
#endif

#ifdef NON_MATCHING
void CHeli_UpdateDoorAnimation(CHeli* heli, void* animInfo) __asm__("FUN_004027a0");
void CHeli_UpdateDoorAnimation(CHeli* heli, void* animInfo) {
    if ((heli->m_nFlags & 0x40000000000ULL) == 0) {
        AddHeliDoorAnimation(animInfo, heli, &heli->m_nUnk824, heli->m_pFlyingHandling, 0);
    }
}
#else
void FUN_004027a0(void* self, void* a1) {
    u8* p = (u8*)self;
    if ((*(u64*)(p + 0x48) & 0x40000000000ULL) == 0) {
        FUN_0033e238(a1, self, p + 0x824, *(u32*)(p + 0x820), 0);
    }
}
#endif

#ifdef NON_MATCHING
struct CHeliMatrixAttached : public CMatrix {
    CMatrix* m_pMatrix;
    void* m_pEntry;
    u64 m_bOwnsMatrix : 1;
    u64 m_nFlagsRest : 63;

    inline CHeliMatrixAttached() {
        m_pMatrix = NULL;
        m_bOwnsMatrix = 0;
    }

    inline ~CHeliMatrixAttached() {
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
        right.x = mat->right.x;
        right.y = mat->right.y;
        right.z = mat->right.z;
        up.x = mat->up.x;
        up.y = mat->up.y;
        up.z = mat->up.z;
        at.x = mat->at.x;
        at.y = mat->at.y;
        at.z = mat->at.z;
        pos.x = mat->pos.x;
        pos.y = mat->pos.y;
        pos.z = mat->pos.z;
    }

    inline void UpdateBasis() const {
        if (m_pMatrix != NULL) {
            m_pMatrix->right.x = right.x;
            m_pMatrix->right.y = right.y;
            m_pMatrix->right.z = right.z;
            m_pMatrix->up.x = up.x;
            m_pMatrix->up.y = up.y;
            m_pMatrix->up.z = up.z;
            m_pMatrix->at.x = at.x;
            m_pMatrix->at.y = at.y;
            m_pMatrix->at.z = at.z;
        }
    }
};

void CHeli_PreRender(CHeli* heli) __asm__("FUN_004027e8");
void CHeli_PreRender(CHeli* heli) {
    heli->PreRender();
    s16 modelIndex = heli->m_nModelIndex;
    CHeliModelInfo* modelInfo = (modelIndex < gNumModelInfos) ? gModelInfoPtrs[modelIndex] : NULL;
    CHeliMatrixAttached nodeMatrix;
    CVectorPad dummyPos;
    GetVehicleModelDummyPos(modelInfo, 1, &dummyPos, 0);
    CVectorPad rotorPos = dummyPos;
    CVehicle::SetRotorMatrix(
        heli->m_aWheelPosition[1],
        heli->m_aWheelPosition[3],
        static_cast<RwFrame*>(heli->m_aCarNodes[17]),
        &rotorPos,
        0
    );
    GetVehicleModelDummyPos(modelInfo, 0, &dummyPos, 0);

    RwFrame* leftNode = static_cast<RwFrame*>(heli->m_aCarNodes[16]);
    if (leftNode != NULL) {
        nodeMatrix.Attach(&leftNode->modelling, false);
        CVectorPad savedPos = nodeMatrix.GetPosition();
        f32 angle = 0.0f;
        f32 absX = __builtin_fabsf(dummyPos.x);
        f32 deltaZ = heli->m_aWheelPosition[0] - dummyPos.z;
        if (deltaZ != 0.0f || absX != 0.0f) {
            angle = CVectorAtan2(deltaZ, absX);
        }
        nodeMatrix.SetRotateY(angle);
        nodeMatrix.Translate(savedPos);
        nodeMatrix.UpdateBasis();
    }

    RwFrame* rightNode = static_cast<RwFrame*>(heli->m_aCarNodes[15]);
    if (rightNode != NULL) {
        nodeMatrix.Attach(&rightNode->modelling, false);
        CVectorPad savedPos = nodeMatrix.GetPosition();
        f32 angle = -0.0f;
        f32 absX = __builtin_fabsf(dummyPos.x);
        f32 deltaZ = heli->m_aWheelPosition[2] - dummyPos.z;
        if (deltaZ != 0.0f || absX != 0.0f) {
            angle = -CVectorAtan2(deltaZ, absX);
        }
        nodeMatrix.SetRotateY(angle);
        nodeMatrix.Translate(savedPos);
        nodeMatrix.UpdateBasis();
    }
}
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/heli", FUN_004027e8);
#endif

#ifdef NON_MATCHING
void CHeli_SetupModel(CHeli* heli) __asm__("FUN_00402d28");
void CHeli_SetupModel(CHeli* heli) {
    CDamageManager& damage = heli->m_damageManager;
    damage.ResetDamageStatus();
    damage.SetDoorStatus(2, DOOR_STATUS_MISSING);
    damage.SetDoorStatus(3, DOOR_STATUS_MISSING);
    damage.SetDoorStatus(4, DOOR_STATUS_MISSING);
    damage.SetDoorStatus(5, DOOR_STATUS_MISSING);
    heli->m_nFlags260 &= ~0x0200000000000000ULL;
    ClumpForAllAtomics(heli->m_pRwObject, SetAtomicRenderCallback, 2);
    damage.SetWheelStatus(0, WHEEL_STATUS_OK);
    damage.SetWheelStatus(1, WHEEL_STATUS_OK);
    damage.SetWheelStatus(2, WHEEL_STATUS_OK);
    damage.SetWheelStatus(3, WHEEL_STATUS_OK);
}
#else
void FUN_00402d28(void* self) {
    u8* p = (u8*)self;
    u8* dm = p + 0x3B0;
    FUN_003f46a8(dm);
    CDamageManager_SetDoorStatus(dm, 2, 3);
    CDamageManager_SetDoorStatus(dm, 3, 3);
    CDamageManager_SetDoorStatus(dm, 4, 3);
    CDamageManager_SetDoorStatus(dm, 5, 3);
    *(u64*)(p + 0x260) &= ~0x0200000000000000ULL;
    FUN_002c01f8(*(void**)(p + 0x50), (void*)FUN_00394210, 2);
    CDamageManager_SetWheelStatus(dm, 0, 0);
    CDamageManager_SetWheelStatus(dm, 1, 0);
    CDamageManager_SetWheelStatus(dm, 2, 0);
    CDamageManager_SetWheelStatus(dm, 3, 0);
}
#endif

#ifdef NON_MATCHING
void CHeli_RenderRotorEffects(CHeli* heli) __asm__("FUN_00402e18");
void CHeli_RenderRotorEffects(CHeli* heli) {
    if (heli->m_aCarNodes[0xD] != NULL) {
        SetupHeliRotorNode(heli, 0xD, 5, 0);
    }
    if (heli->m_aCarNodes[0xE] != NULL) {
        SetupHeliRearRotorNode(heli, 0xE, 0, 0);
    }
}
#else
void FUN_00402e18(void* self) {
    u8* p = (u8*)self;
    if (*(s32*)(p + 0x524) != 0) {
        FUN_00137e28(self, 0xD, 5, 0);
    }
    if (*(s32*)(p + 0x528) != 0) {
        FUN_00137ff8(self, 0xE, 0, 0);
    }
}
#endif

#ifdef NON_MATCHING
void CHeli_StartPedEnterCarAnim(CHeli* heli, CHeliPed* ped, s32 door) __asm__("FUN_00402e70");
void CHeli_StartPedEnterCarAnim(CHeli* heli, CHeliPed* ped, s32 door) {
    const s32 PED_DRIVING = 0x37;
    const u64 PED_FLAG_CANT_BE_DRAGGED = 0x4000000000000ULL;
    const s32 PEDTYPE_COP = 6;
    const s32 VEHTYPE_BIKE = 6;
    const u16 DOOR_NODE_TOP = 0x14;
    const u16 DOOR_NODE_LEFT_ALT = 10;
    const u16 DOOR_NODE_RIGHT_ALT = 11;

    CHeliPed* targetPed = NULL;

    if (heli->m_nEntityStatus == STATUS_ABANDONED) {
        if (ped->m_nDoorNode == DOOR_NODE_TOP) {
            if (gPedAnimGroup == 0) {
                EnsurePedAnimGroup();
            }
            s32 task = CreateEnterCarTaskWithTimeout(6.0f, gPedAnimGroup, ped->m_pRwObject, heli->m_nUnk824, 0xC4);
            SetPedPrimaryTask(ped, task);
            SetTaskCallback(GetPedPrimaryTask(ped), OnEnterCarTaskComplete, ped);
        } else if (heli->m_matrix.right.z < 0.5f && heli->m_matrix.right.z > -0.5f && heli->m_matrix.at.z > 0.0f) {
            if (door == DOOR_FRONT_LEFT || door == DOOR_REAR_LEFT) {
                if (gPedAnimGroup == 0) {
                    EnsurePedAnimGroup();
                }
                s32 task = CAnimManager_AddAnimation(gPedAnimGroup, ped->m_pRwObject, heli->m_nUnk824, 0xC2);
                SetPedPrimaryTask(ped, task);
            } else {
                if (gPedAnimGroup == 0) {
                    EnsurePedAnimGroup();
                }
                s32 task = CAnimManager_AddAnimation(gPedAnimGroup, ped->m_pRwObject, heli->m_nUnk824, 0xC3);
                SetPedPrimaryTask(ped, task);
            }
            SetTaskCallback(GetPedPrimaryTask(ped), OnEnterCarTaskComplete, ped);
        } else {
            if (door == DOOR_FRONT_LEFT || door == DOOR_REAR_LEFT) {
                if (heli->m_matrix.right.z > 0.0f) {
                    if (gPedAnimGroup == 0) {
                        EnsurePedAnimGroup();
                    }
                    s32 task = CAnimManager_AddAnimation(gPedAnimGroup, ped->m_pRwObject, 0, 0x72);
                    SetPedPrimaryTask(ped, task);
                } else {
                    if (gPedAnimGroup == 0) {
                        EnsurePedAnimGroup();
                    }
                    s32 task = CAnimManager_AddAnimation(gPedAnimGroup, ped->m_pRwObject, 0, 0x74);
                    SetPedPrimaryTask(ped, task);
                }
            } else {
                if (heli->m_matrix.right.z < 0.0f) {
                    if (gPedAnimGroup == 0) {
                        EnsurePedAnimGroup();
                    }
                    s32 task = CAnimManager_AddAnimation(gPedAnimGroup, ped->m_pRwObject, 0, 0x73);
                    SetPedPrimaryTask(ped, task);
                } else {
                    if (gPedAnimGroup == 0) {
                        EnsurePedAnimGroup();
                    }
                    s32 task = CAnimManager_AddAnimation(gPedAnimGroup, ped->m_pRwObject, 0, 0x75);
                    SetPedPrimaryTask(ped, task);
                }
            }
            SetTaskCallback(GetPedPrimaryTask(ped), OnPullOutTaskComplete, ped);
        }
    } else if (ped->m_nDoorNode == DOOR_NODE_TOP) {
        CHeliPed* driver = reinterpret_cast<CHeliPed*>(heli->m_pDriver);
        if (driver == NULL) {
            if (gPedAnimGroup == 0) {
                EnsurePedAnimGroup();
            }
            s32 task = CreateEnterCarTaskWithTimeout(6.0f, gPedAnimGroup, ped->m_pRwObject, heli->m_nUnk824, 0xC4);
            SetPedPrimaryTask(ped, task);
            SetTaskCallback(GetPedPrimaryTask(ped), OnEnterCarTaskComplete, ped);
        } else if (driver->m_nPedState == PED_DRIVING && (driver->m_nPedFlags & PED_FLAG_CANT_BE_DRAGGED) == 0) {
            if (gPedAnimGroup == 0) {
                EnsurePedAnimGroup();
            }
            s32 task = CreateEnterCarTaskWithTimeout(6.0f, gPedAnimGroup, ped->m_pRwObject, heli->m_nUnk824, 0xC4);
            ped->m_nEnterTask = task;
            SetTaskCallback(reinterpret_cast<void*>(task), OnEnterCarTaskComplete, ped);
            targetPed = driver;
        } else {
            ClearPedEnterCarState(ped);
        }
    } else if (door == DOOR_FRONT_LEFT || door == DOOR_FRONT_RIGHT) {
        CHeliPed* driver = reinterpret_cast<CHeliPed*>(heli->m_pDriver);
        if (driver == NULL) {
            if (door == DOOR_FRONT_LEFT) {
                if (gPedAnimGroup == 0) {
                    EnsurePedAnimGroup();
                }
                s32 task = CAnimManager_AddAnimation(gPedAnimGroup, ped->m_pRwObject, heli->m_nUnk824, 0xC2);
                SetPedPrimaryTask(ped, task);
            } else {
                if (gPedAnimGroup == 0) {
                    EnsurePedAnimGroup();
                }
                s32 task = CAnimManager_AddAnimation(gPedAnimGroup, ped->m_pRwObject, heli->m_nUnk824, 0xC3);
                SetPedPrimaryTask(ped, task);
            }
            SetTaskCallback(GetPedPrimaryTask(ped), OnEnterCarTaskComplete, ped);
        } else if (heli->m_vecFrictionMoveSpeed.Magnitude() > 0.2f) {
            ClearPedEnterCarState(ped);
            s32 eventType = (ped->m_nDoorNode == DOOR_NODE_LEFT_ALT || ped->m_nDoorNode == DOOR_NODE_RIGHT_ALT) ? 0x1F : 0x1D;
            AddPedEvent(ped, 1000, eventType, 0);
            return;
        } else if (driver->m_nPedState == PED_DRIVING && (driver->m_nPedFlags & PED_FLAG_CANT_BE_DRAGGED) == 0) {
            if (door == DOOR_FRONT_LEFT) {
                if (gPedAnimGroup == 0) {
                    EnsurePedAnimGroup();
                }
                s32 task = CAnimManager_AddAnimation(gPedAnimGroup, ped->m_pRwObject, 0, 0x76);
                SetPedPrimaryTask(ped, task);
            } else {
                if (gPedAnimGroup == 0) {
                    EnsurePedAnimGroup();
                }
                s32 task = CAnimManager_AddAnimation(gPedAnimGroup, ped->m_pRwObject, 0, 0x77);
                SetPedPrimaryTask(ped, task);
            }
            SetTaskCallback(GetPedPrimaryTask(ped), OnJackCarTaskComplete, ped);
            targetPed = driver;
            heli->m_nGettingInFlags = -1;
        } else {
            ClearPedEnterCarState(ped);
        }
    } else {
        if (heli->GetPassenger(0) == NULL) {
            if (door == DOOR_REAR_LEFT) {
                if (gPedAnimGroup == 0) {
                    EnsurePedAnimGroup();
                }
                s32 task = CAnimManager_AddAnimation(gPedAnimGroup, ped->m_pRwObject, heli->m_nUnk824, 0xC2);
                SetPedPrimaryTask(ped, task);
            } else {
                if (gPedAnimGroup == 0) {
                    EnsurePedAnimGroup();
                }
                s32 task = CAnimManager_AddAnimation(gPedAnimGroup, ped->m_pRwObject, heli->m_nUnk824, 0xC3);
                SetPedPrimaryTask(ped, task);
            }
            SetTaskCallback(GetPedPrimaryTask(ped), OnEnterCarTaskComplete, ped);
        } else if (heli->m_vecFrictionMoveSpeed.Magnitude() > 0.2f) {
            ClearPedEnterCarState(ped);
            s32 eventType = (ped->m_nDoorNode == DOOR_NODE_LEFT_ALT || ped->m_nDoorNode == DOOR_NODE_RIGHT_ALT) ? 0x1F : 0x1D;
            AddPedEvent(ped, 1000, eventType, 0);
            return;
        } else if (reinterpret_cast<CHeliPed*>(heli->GetPassenger(0))->m_nPedState == PED_DRIVING &&
                   (reinterpret_cast<CHeliPed*>(heli->GetPassenger(0))->m_nPedFlags & PED_FLAG_CANT_BE_DRAGGED) == 0) {
            if (door == DOOR_REAR_LEFT) {
                if (gPedAnimGroup == 0) {
                    EnsurePedAnimGroup();
                }
                s32 task = CAnimManager_AddAnimation(gPedAnimGroup, ped->m_pRwObject, 0, 0x76);
                SetPedPrimaryTask(ped, task);
            } else {
                if (gPedAnimGroup == 0) {
                    EnsurePedAnimGroup();
                }
                s32 task = CAnimManager_AddAnimation(gPedAnimGroup, ped->m_pRwObject, 0, 0x77);
                SetPedPrimaryTask(ped, task);
            }
            SetTaskCallback(GetPedPrimaryTask(ped), OnJackCarTaskComplete, ped);
            targetPed = reinterpret_cast<CHeliPed*>(heli->GetPassenger(0));
            heli->m_nGettingInFlags = -1;
        } else {
            ClearPedEnterCarState(ped);
        }
    }

    if (targetPed != NULL) {
        NotifyPedRemovedFromCar(targetPed, heli, ped->m_nDoorNode, 0);
        if (IsPedTargetValid(targetPed) != 0) {
            NotifyTargetPedJacked(targetPed, ped);
        }
        if (ped->m_nPedType == PEDTYPE_COP && targetPed == FindPlayerPed() && heli->m_vehType == VEHTYPE_BIKE) {
            ped->m_bJackingPlayer = 1;
        }
        if (targetPed == reinterpret_cast<CHeliPed*>(heli->m_pDriver) && heli->GetPassenger(0) != NULL) {
            NotifyPedRemovedFromCar(reinterpret_cast<CHeliPed*>(heli->GetPassenger(0)), heli, DOOR_NODE_RIGHT_ALT, 0);
        }
    }
}
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/heli", FUN_00402e70);
#endif

#ifdef NON_MATCHING
void CHeli_StartPedExitCarAnim(CHeli* heli, CHeliPed* ped) __asm__("FUN_00403640");
void CHeli_StartPedExitCarAnim(CHeli* heli, CHeliPed* ped) {
    const u16 DOOR_NODE_LEFT_ALT = 10;
    const u16 DOOR_NODE_RIGHT_ALT = 11;

    s32 animId = (ped->m_nDoorNode == DOOR_NODE_LEFT_ALT || ped->m_nDoorNode == DOOR_NODE_RIGHT_ALT) ? 0xC2 : 0xC3;
    if (gPedAnimGroup == 0) {
        EnsurePedAnimGroup();
    }
    s32 task = CAnimManager_AddAnimation(gPedAnimGroup, ped->m_pRwObject, heli->m_nUnk824, animId);
    SetPedPrimaryTask(ped, task);
    SetTaskCallback(GetPedPrimaryTask(ped), OnEnterCarTaskComplete, ped);
    heli->m_nGettingInFlags = -1;
    heli->m_bIsBeingCarJacked = 1;
}
#else
void FUN_00403640(void* self, void* ped) {
    u8* p = (u8*)self;
    u8* pedPtr = (u8*)ped;
    s32 doorNode = *(u16*)(pedPtr + 0x8F2);
    s32 task;
    if (doorNode == 10) {
        goto front;
    }
    if (doorNode != 11) {
        goto other;
    }
front:
    if (D_0048F048 == 0) {
        FUN_0046fe00();
    }
    task = FUN_00224fd0(D_0048F048, *(void**)(pedPtr + 0x50), *(s32*)(p + 0x824), 0xC2);
    FUN_00219418(ped, task);
    goto done;
other:
    if (D_0048F048 == 0) {
        FUN_0046fe00();
    }
    task = FUN_00224fd0(D_0048F048, *(void**)(pedPtr + 0x50), *(s32*)(p + 0x824), 0xC3);
    FUN_00219418(ped, task);
done:;
    FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd838, ped);
    *(s8*)(p + 0x26C) = -1;
    *(u64*)(p + 0x260) |= 0x1000000000000000ULL;
}
#endif
}
