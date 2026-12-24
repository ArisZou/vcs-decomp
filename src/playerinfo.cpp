#include "common.h"
#include "CVector.h"
#include "CPtrList.h"
#include "CPlayerInfo.h"
#include "CPed.h"
#include "CAutomobile.h"
#include "CBike.h"
#include "CModelInfo.h"
#include "CTimer.h"
#include "CWorld.h"
#include "CPad.h"
#include "CStats.h"

extern CPlaceable TheCamera __asm__("D_006F44D0");

extern "C" {

extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern f32 ms_fTimeStep __asm__("D_004CD110");
extern u8 m_FrameCounter __asm__("D_004CD124");
extern u8 PlayerInFocus __asm__("D_004CD128");
extern u32 m_snPreviousTimeInMilliseconds __asm__("D_004CD16C");
extern CVehicle* CGameLogic_pShortCutTaxi __asm__("D_004CD358");
extern s32 D_004CD360;
extern f32 D_004CD364;
extern s32 D_004CD368;
extern f32 D_004CD36C;
extern s32 D_004CD370;
extern f32 D_004CD374;
extern f32 D_004CD378;
extern f32 D_004CD37C;
extern f32 D_004CD380;
extern f32 D_004CD384;
extern f32 D_004CD388;
extern f32 D_004CD38C;
extern f32 D_004CD390;
extern s32 TimesDied __asm__("D_004CD394");
extern s32 TimesArrested __asm__("D_004CD398");
extern u16 ms_nCurrentScanCode __asm__("D_00486468");
extern u32* ms_modelInfoPtrs __asm__("D_00486518");
extern u32 D_004873F8;
extern u32 D_004873FC;
extern u32 gThePaths __asm__("D_00487490");
extern u32 CGame_currArea __asm__("D_00489F7C");
extern u8* gTextObject __asm__("D_0048A2A0");
extern s32 D_0048A9A4;
extern u8* TheHud __asm__("D_0048F374");
extern u8 D_004ADE18[];
extern u8 D_004ADE20[];
extern u8 gPlayers[] __asm__("D_004E4910");
extern CVectorPad D_0050BFD0;
extern s32 D_0050BFE0;
extern u8 gFireManager[] __asm__("D_0051D7D0");
extern u8 D_006F44D0[];

void RemoveAllProjectiles(void) __asm__("FUN_00181b78");
s32 CWorld_ProcessLineOfSight(void*, void*, void*, void*, s32, s32, s32, s32) __asm__("FUN_001908c0");
void CWorld_ClearScanCodes(void) __asm__("FUN_001943b8");
void CWorld_SetAllCarsCanBeDamaged(s32) __asm__("FUN_00198c78");
void CWorld_ExtinguishAllCarFiresInArea(f32, void*) __asm__("FUN_00198d20");
void CWorld_StopAllLawEnforcersInTheirTracks(void) __asm__("FUN_00199a20");
u16 FUN_00214ac0(void*);
void SetInVehicle(CPed*, s32) __asm__("FUN_00219cb8");
s32 IsPedInVehicle(void*) __asm__("FUN_00219d50");
void ClearAdrenaline(void*) __asm__("FUN_00238038");
s32 FUN_00247258(void*);
s32 IsThisCarBeingCarriedByAnyCrane(void*) __asm__("FUN_00261280");
s32 FUN_00268880(f32, u32, void*, s32, s32, s32, s32, s32, s32);
void SetPlayerActionState(void*) __asm__("FUN_002749b8");
void FUN_00285230(void);
u8* GetPad(s32) __asm__("FUN_002852a8");
s32 FUN_002860b0(void*);
s32 FUN_00286100(void*);
void FUN_002a9e20(void);
void* AllocMemory(s32) __asm__("FUN_002bd148");
void CFireManager_ExtinguishPoint(f32, void*, void*) __asm__("FUN_002be9f8");
void CExplosion_RemoveExplosionsInRadius(f32, void*) __asm__("FUN_002e3448");
void CTimer_Update(void) __asm__("FUN_002f4960");
void CTimer_Stop(void) __asm__("FUN_002f4d30");
void FUN_003017e0(CPed*, CVehicle*, s16, s32);
void QuitEnteringCar(void) __asm__("FUN_003021c0");
void FUN_00302430(CPed*);
s32 FUN_00303f38(void*, void*, void*);
s32 FUN_00304438(void*, void*, void*);
void FUN_0030a700(CPed*);
s32 FloatToInt(f32) __asm__("FUN_0030c984");
void ClearWeaponChangeState(void) __asm__("FUN_00318f20");
s16* GetBigMessage(void*, s32) __asm__("FUN_0031da80");
void FUN_003606c8(void);
f32 NormaliseAngle(f32) __asm__("FUN_00369178");
void FUN_00376d90(f32, void*, s32);
void FUN_00378dd8(void*);
void FUN_0037c0e8(void*);
void FUN_0037c3f8(void*, s32, s32, s32);
void* FUN_0038e9f8(void*, void*, void*);
void CMessages_AddBigMessage(void*, s32, s32) __asm__("FUN_003af508");
void SetPedObjectiveWithTarget(CPed*, s32, ...) __asm__("FUN_003bb670");
void FUN_003cba50(s32);
void CPed_ClearObjective(void) __asm__("FUN_003bc778");
s32 GetVehicleAppearance(CVehicle*) __asm__("FUN_003e6938");
s32 FUN_003e9930(CVehicle*, ...);
CPed* CVehicle_GetPassenger(CVehicle*, s32) __asm__("FUN_003f3968");
s32 FUN_003f39f0(CVehicle*);
void FUN_003f4828(void*, s32);
void* Text_Get(void*, void*) __asm__("FUN_003fb1a8");
void* CText_Construct(void*) __asm__("FUN_003fb340");
s32 FUN_0040d420(void);
s32 FUN_0040d438(void);
f32 CVectorAtan2(f32, f32) __asm__("FUN_0044a648");
void CHud_Alloc(void) __asm__("FUN_00470cf8");
CVehicleModelInfo* FUN_0047eee8(CVehicle*);

void* FUN_0024a2d0(void);
void* FUN_0024a430(void);
CVectorPad CPlayerInfo_GetPos(u8** p) __asm__("FUN_0024a0d8");
CVectorPad FUN_0024a150(void);
CVectorPad* FindPlayerCentreOfWorld(void) __asm__("FUN_0024a4d0");
void FUN_00248d48(CPlayerInfo* p, u8* veh);

// Named external helpers used by CPlayerInfo::Process. The asm labels keep the
// original retail symbol linkage while giving the C++ code proper names.
CVehicle* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
CVehicle* FindPlayerTrain(void) __asm__("FUN_0024a3e0");
CVectorPad* FindPlayerSpeed(void) __asm__("FUN_0024a238");
CEntity* FindPlayerEntity(void) __asm__("FUN_0024a350");
CPed* FindPlayerPed(void) __asm__("FUN_0024a430");
CVectorPad FindPlayerCoors(void) __asm__("FUN_0024a150");
s32 FloatToInt(f32 value) __asm__("FUN_0030c984");
void SetPedObjectiveWithTarget(CPed* ped, s32 newObjective, ...) __asm__("FUN_003bb670");
s32 CanPedEnterVehicle(CVehicle* vehicle, ...) __asm__("FUN_003e9930");
void SetExitBoat(CPed* ped, CVehicle* vehicle) __asm__("FUN_00302430");
void SetEnterCar(CPed* ped, CVehicle* vehicle, s16 door, s32 flag) __asm__("FUN_003017e0");
void SetSeekBoatPosition(CPed* ped) __asm__("FUN_0030a700");
s32 GetNumPassengers(CVehicle* vehicle) __asm__("FUN_003f39f0");
CVehicleModelInfo* GetVehicleModelInfo(CVehicle* vehicle) __asm__("FUN_0047eee8");
s32 FindNodeClosestToCoors(f32 distLimit, u32 paths, CVectorPad* pos, s32 type,
                           s32 ignoreDisabled, s32 ignoreBetweenLevels,
                           s32 ignoreSelected, s32 bWaterPath, s32 extra) __asm__("FUN_00268880");
s32 CCullZones_NoPolice(void) __asm__("FUN_0040d420");
s32 CCullZones_PoliceAbandonCars(void) __asm__("FUN_0040d438");
void CameraSetFadeColour(CPlaceable* camera, s32 r, s32 g, s32 b) __asm__("FUN_0037c3f8");
void CameraFade(f32 timeout, CPlaceable* camera, s32 direction) __asm__("FUN_00376d90");
void CameraRestoreWithJumpCut(CPlaceable* camera) __asm__("FUN_0037c0e8");
void CameraProcess(CPlaceable* camera) __asm__("FUN_00378dd8");
void RequestObjectsInFrustum(void) __asm__("FUN_003606c8");
void LoadAllRequestedModels(s32 priority) __asm__("FUN_003cba50");

static inline f32 SqrtF(f32 x) {
    f32 r;
    __asm__("sqrt.s\t%0,%1" : "=f"(r) : "f"(x));
    return r;
}

static inline CPedNearObjectState* GetEntityPtr78(CPedNearObject* ent) {
    if (ent->m_pState == NULL) {
        u32 key;
        u8 flags;
        __builtin_memcpy(&key, ent->m_nId, sizeof(key));
        ent->m_pState = static_cast<CPedNearObjectState*>(FUN_0038e9f8(ent, &key, &flags));
        ent->m_nUnk04 = flags;
    }
    return ent->m_pState;
}

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CPlayerInfo::Clear(void) {
    m_pPed = NULL;
    m_pRemoteVehicle = NULL;
    if (m_pVehicleEx != NULL) {
        m_pVehicleEx->m_nFlags260 &= ~0x8000000000000000ULL;
        m_pVehicleEx = NULL;
    }
    m_nVisibleMoney = 0;
    m_fRoadDensity = 1.0f;
    m_nMoney = 0;
    m_WBState = WBSTATE_PLAYING;
    m_nWBTime = 0;
    m_nCarCheckCounter = 0;
    m_nTrafficMultiplier = 0;
    m_bInRemoteMode = 0;
    m_nTimeLostRemoteCar = 0;
    m_nTimeLastHealthLoss = 0;
    m_bUnusedTaxiThing = 0;
    m_nTotalPackages = 0;
    m_nTimeTankShotGun = 0;
    m_nUpsideDownCounter = 0;
    m_nFieldD0 = 0;
    m_nUnusedTaxiTimer = 0;
    m_nSexFrequency = 0;
    m_pHooker = NULL;
    m_nTimeCarSpentOnTwoWheels = 0;
    m_nTimeNotFullyOnGround = 0;
    m_nDistanceCarTravelledOnTwoWheels = 0.0f;
    m_nTimeSpentOnWheelie = 0;
    m_nDistanceTravelledOnWheelie = 0.0f;
    m_nTimeSpentOnStoppie = 0;
    m_nDistanceTravelledOnStoppie = 0.0f;
    m_nCancelWheelStuntTimer = 0;
    m_nLastTimeCarSpentOnTwoWheels = 0;
    m_nLastDistanceCarTravelledOnTwoWheels = 0.0f;
    m_nLastTimeSpentOnWheelie = 0;
    m_nLastDistanceTravelledOnWheelie = 0.0f;
    m_nLastTimeSpentOnStoppie = 0;
    m_nLastDistanceTravelledOnStoppie = 0.0f;
    m_unk138 = 0;
    m_unk13C = 0;
    m_nMaxHealth = 100;
    m_bDriveByAllowed = 1;
    m_nCurrentBustedAudio = 0x14;
    m_unk160 = 0;
    m_unk140 = 0;
    m_bInfiniteSprint = 0;
    m_bFastReload = 0;
    m_bFireproof = 0;
    m_nMaxArmour = 100;
    m_unk164 = 0;
    m_bGetOutOfJailFree = 0;
    m_bGetOutOfHospitalFree = 0;
    m_nPreviousTimeRewardedForExplosion = 0;
    m_nExplosionsSinceLastReward = 0;
    m_nHavocLevel = 0;
    m_fMediaAttention = 0.0f;
    m_nBustedAudioStatus = 0;
}
extern "C" {
#else
void FUN_002472b0(u32* p) {
    u8* remote = (u8*)p[0x1C];
    p[0] = 0;
    p[1] = 0;
    if (remote != NULL) {
        *(u64*)(remote + 0x260) &= ~0x8000000000000000ULL;
        p[0x1C] = 0;
    }
    p[0x30] = 0;
    *(f32*)(p + 0x52) = 1.0f;
    p[0x2F] = 0;
    *(u8*)(p + 0x38) = 0;
    p[0x39] = 0;
    *(u8*)(p + 0x57) = 0;
    *(u16*)(p + 0x51) = 0;
    p[0x3A] = 0;
    p[0x3B] = 0;
    p[0x3C] = 0;
    *(u8*)(p + 0x33) = 0;
    p[0x32] = 0;
    p[0x3E] = 0;
    p[0x3F] = 0;
    p[0x34] = 0;
    p[0x35] = 0;
    p[0x36] = 0;
    p[0x37] = 0;
    p[0x40] = 0;
    p[0x42] = 0;
    p[0x41] = 0;
    p[0x43] = 0;
    p[0x44] = 0;
    p[0x45] = 0;
    p[0x46] = 0;
    p[0x47] = 0;
    p[0x48] = 0;
    p[0x49] = 0;
    p[0x4A] = 0;
    p[0x4B] = 0;
    p[0x4C] = 0;
    p[0x4D] = 0;
    p[0x4E] = 0;
    p[0x4F] = 0;
    p[0x60] = 1;
    *(u16*)((u8*)p + 0x186) = 0x14;
    p[0x58] = 0;
    p[0x50] = 0;
    p[0x5A] = 0;
    p[0x5B] = 0;
    p[0x5C] = 0;
    ((u8*)p)[0x175] = 100;
    p[0x59] = 0;
    p[0x5E] = 0;
    p[0x5F] = 0;
    p[0x53] = 0;
    p[0x54] = 0;
    p[0x55] = 0;
    p[0x56] = 0;
    *(u8*)(p + 0x61) = 0;
    ((u8*)p)[0x174] = 100;
}
#endif


#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
struct CSpecialCarEntity : public CEntity {
    u8 m_pad060[0x100];           // 0x060..0x15F
    CEntity* m_pAttachedEntity;   // 0x160
    u8 m_pad164[0x18];            // 0x164..0x17B
    s32 m_nSubType;               // 0x17C
};

struct CSpecialCarAttachment {
    u8 m_pad00[0x04];             // 0x00..0x03
    u8 m_nUnk04;                  // 0x04
    u8 m_pad05[0x05];             // 0x05..0x09
    u8 m_aKey0A[4];               // 0x0A..0x0D
    u8 m_pad0E[0x6A];             // 0x0E..0x77
    void* m_pData;                // 0x78
    u8 m_pad7C[0x08];             // 0x7C..0x83
    void** m_vtable;              // 0x84
};

struct CSpecialCarAttachmentData {
    u8 m_pad00[0x38];             // 0x00..0x37
    f32 m_fHeight;                // 0x38
    u8 m_pad3C[0x24];             // 0x3C..0x5F
    CVector m_vecSpeed;           // 0x60..0x6B
    u8 m_pad6C[0x55];             // 0x6C..0xC0
    u8 m_nFlagC1;                 // 0xC1
    u8 m_padC2[0x06];             // 0xC2..0xC7
    union {
        u64 m_nFlagsC8;           // 0xC8..0xCF
        struct {
            u8 m_padC8[6];        // 0xC8..0xCD
            s8 m_nModeCE;         // 0xCE
            u8 m_padCF;           // 0xCF
        };
    };
    u8 m_padD0[0x1C0];            // 0xD0..0x28F
    s32 m_nState290;              // 0x290
};

static inline CSpecialCarAttachmentData* GetSpecialCarAttachmentData(CSpecialCarAttachment* attachment) {
    if (attachment->m_pData == NULL) {
        u32 key;
        u8 result;
        __builtin_memcpy(&key, attachment->m_aKey0A, 4);
        attachment->m_pData = FUN_0038e9f8(attachment, &key, &result);
        attachment->m_nUnk04 = result;
    }
    return (CSpecialCarAttachmentData*)attachment->m_pData;
}

void CPlayerInfo::Process(void) {
    CPed* ped = m_pPed;
    bool startTaxiTimer = true;
    if (m_bUnusedTaxiThing != 0 && ped->IsInVehicle()) {
        CVehicle* veh = ped->m_pMyVehicle;
        s16 model = veh->m_nModelIndex;
        if ((model == 0xE2 || model == 0xB7 || model == -0x3BF) &&
            veh->m_pDriver == ped && GetNumPassengers(veh) > 0) {
            u32 timePassed = CTimer::GetTimeInMilliseconds() - m_nUnusedTaxiTimer;
            while (timePassed >= 1000) {
                timePassed -= 1000;
                m_nUnusedTaxiTimer += 1000;
                m_nMoney++;
            }
            startTaxiTimer = false;
        }
    }
    if (startTaxiTimer) {
        m_nUnusedTaxiTimer = CTimer::GetTimeInMilliseconds();
    }

    if (!ped->IsInVehicle() || ped->m_pMyVehicle == NULL) {
        m_nTimeCarSpentOnTwoWheels = 0;
        m_nTimeNotFullyOnGround = 0;
        m_nTimeSpentOnWheelie = 0;
        m_nTimeSpentOnStoppie = 0;
        m_nCancelWheelStuntTimer = 0;
    } else {
        CVehicle* veh = ped->m_pMyVehicle;
        s32 vehType = veh->m_vehType;
        if (vehType == 0) {
            CAutomobile* car = static_cast<CAutomobile*>(veh);
            if (car->m_nWheelsOnGround < 3) {
                m_nTimeNotFullyOnGround += FloatToInt(CTimer::GetTimeStep() * 20.0f);
            } else {
                m_nTimeNotFullyOnGround = 0;
            }
            if (car->m_aWheelSuspHeightsPrev[2] == 1.0f && car->m_aWheelSuspHeightsPrev[3] == 1.0f) {
                if (car->m_aWheelSuspHeightsPrev[0] < 1.0f && car->m_aWheelSuspHeightsPrev[1] < 1.0f &&
                    car->m_fDamageImpulse == 0.0f) {
                    m_nTimeCarSpentOnTwoWheels += FloatToInt(CTimer::GetTimeStep() * 20.0f);
                    m_nDistanceCarTravelledOnTwoWheels += car->m_fDistanceTravelled;
                    f32 t = (f32)m_nCancelWheelStuntTimer - (f32)FloatToInt(CTimer::GetTimeStep() * 20.0f) * 0.5f;
                    m_nCancelWheelStuntTimer = FloatToInt(t > 0.0f ? t : 0.0f);
                } else if (m_nTimeCarSpentOnTwoWheels != 0 && m_nCancelWheelStuntTimer < 500) {
                    m_nCancelWheelStuntTimer += FloatToInt(CTimer::GetTimeStep() * 20.0f);
                } else {
                    if (m_nTimeCarSpentOnTwoWheels >= 2000) {
                        m_nLastTimeCarSpentOnTwoWheels = m_nTimeCarSpentOnTwoWheels;
                        m_nLastDistanceCarTravelledOnTwoWheels = m_nDistanceCarTravelledOnTwoWheels;
                        if (CStats::Longest2Wheel < m_nTimeCarSpentOnTwoWheels / 1000) {
                            CStats::Longest2Wheel = m_nTimeCarSpentOnTwoWheels / 1000;
                        }
                        if (CStats::Longest2WheelDist < m_nDistanceCarTravelledOnTwoWheels) {
                            CStats::Longest2WheelDist = m_nDistanceCarTravelledOnTwoWheels;
                        }
                    }
                    m_nTimeCarSpentOnTwoWheels = 0;
                    m_nDistanceCarTravelledOnTwoWheels = 0.0f;
                    m_nCancelWheelStuntTimer = 0;
                }
            } else if (car->m_aWheelSuspHeightsPrev[0] == 1.0f && car->m_aWheelSuspHeightsPrev[1] == 1.0f) {
                if (m_nTimeCarSpentOnTwoWheels != 0 && m_nCancelWheelStuntTimer < 500) {
                    m_nCancelWheelStuntTimer += FloatToInt(CTimer::GetTimeStep() * 20.0f);
                } else {
                    if (m_nTimeCarSpentOnTwoWheels >= 2000) {
                        m_nLastTimeCarSpentOnTwoWheels = m_nTimeCarSpentOnTwoWheels;
                        m_nLastDistanceCarTravelledOnTwoWheels = m_nDistanceCarTravelledOnTwoWheels;
                        if (CStats::Longest2Wheel < m_nTimeCarSpentOnTwoWheels / 1000) {
                            CStats::Longest2Wheel = m_nTimeCarSpentOnTwoWheels / 1000;
                        }
                        if (CStats::Longest2WheelDist < m_nDistanceCarTravelledOnTwoWheels) {
                            CStats::Longest2WheelDist = m_nDistanceCarTravelledOnTwoWheels;
                        }
                    }
                    m_nTimeCarSpentOnTwoWheels = 0;
                    m_nDistanceCarTravelledOnTwoWheels = 0.0f;
                    m_nCancelWheelStuntTimer = 0;
                }
            } else if (m_nTimeCarSpentOnTwoWheels != 0) {
                if (m_nTimeCarSpentOnTwoWheels >= 2000) {
                    m_nLastTimeCarSpentOnTwoWheels = m_nTimeCarSpentOnTwoWheels;
                    m_nLastDistanceCarTravelledOnTwoWheels = m_nDistanceCarTravelledOnTwoWheels;
                    if (CStats::Longest2Wheel < m_nTimeCarSpentOnTwoWheels / 1000) {
                        CStats::Longest2Wheel = m_nTimeCarSpentOnTwoWheels / 1000;
                    }
                    if (CStats::Longest2WheelDist < m_nDistanceCarTravelledOnTwoWheels) {
                        CStats::Longest2WheelDist = m_nDistanceCarTravelledOnTwoWheels;
                    }
                }
                m_nTimeCarSpentOnTwoWheels = 0;
                m_nDistanceCarTravelledOnTwoWheels = 0.0f;
                m_nCancelWheelStuntTimer = 0;
            }
            m_nTimeSpentOnWheelie = 0;
            m_nTimeSpentOnStoppie = 0;
        } else if (vehType == 6 || vehType == 8) {
            CBike* bike = static_cast<CBike*>(veh);
            if (bike->m_afWheelSuspHeightsPrev[0] == 1.0f && bike->m_afWheelSuspHeightsPrev[1] == 1.0f) {
                if (bike->m_afWheelSuspHeightsPrev[2] < 1.0f ||
                    (bike->m_afWheelSuspHeightsPrev[3] < 1.0f && bike->m_fDamageImpulse == 0.0f)) {
                    m_nTimeSpentOnWheelie += FloatToInt(CTimer::GetTimeStep() * 20.0f);
                    m_nDistanceTravelledOnWheelie += bike->m_fDistanceTravelled;
                    f32 t = (f32)m_nCancelWheelStuntTimer - (f32)FloatToInt(CTimer::GetTimeStep() * 20.0f) * 0.2f;
                    m_nCancelWheelStuntTimer = FloatToInt(t > 0.0f ? t : 0.0f);
                } else if (m_nTimeSpentOnWheelie != 0 && m_nCancelWheelStuntTimer < 500) {
                    m_nCancelWheelStuntTimer += FloatToInt(CTimer::GetTimeStep() * 20.0f);
                } else {
                    if ((f32)m_nTimeSpentOnWheelie >= 3000.0f) {
                        m_nLastTimeSpentOnWheelie = m_nTimeSpentOnWheelie;
                        m_nLastDistanceTravelledOnWheelie = m_nDistanceTravelledOnWheelie;
                        if (CStats::LongestWheelie < m_nTimeSpentOnWheelie / 1000) {
                            CStats::LongestWheelie = m_nTimeSpentOnWheelie / 1000;
                        }
                        if (CStats::LongestWheelieDist < m_nDistanceTravelledOnWheelie) {
                            CStats::LongestWheelieDist = m_nDistanceTravelledOnWheelie;
                        }
                    }
                    m_nTimeSpentOnWheelie = 0;
                    m_nDistanceTravelledOnWheelie = 0.0f;
                    m_nCancelWheelStuntTimer = 0;
                }
            } else if (m_nTimeSpentOnWheelie != 0) {
                if ((f32)m_nTimeSpentOnWheelie >= 3000.0f) {
                    m_nLastTimeSpentOnWheelie = m_nTimeSpentOnWheelie;
                    m_nLastDistanceTravelledOnWheelie = m_nDistanceTravelledOnWheelie;
                    if (CStats::LongestWheelie < m_nTimeSpentOnWheelie / 1000) {
                        CStats::LongestWheelie = m_nTimeSpentOnWheelie / 1000;
                    }
                    if (CStats::LongestWheelieDist < m_nDistanceTravelledOnWheelie) {
                        CStats::LongestWheelieDist = m_nDistanceTravelledOnWheelie;
                    }
                }
                m_nTimeSpentOnWheelie = 0;
                m_nDistanceTravelledOnWheelie = 0.0f;
                m_nCancelWheelStuntTimer = 0;
            } else if (bike->m_afWheelSuspHeightsPrev[2] == 1.0f && bike->m_afWheelSuspHeightsPrev[3] == 1.0f &&
                       bike->m_fDamageImpulse == 0.0f) {
                m_nTimeSpentOnStoppie += FloatToInt(CTimer::GetTimeStep() * 20.0f);
                m_nDistanceTravelledOnStoppie += bike->m_fDistanceTravelled;
                f32 t = (f32)m_nCancelWheelStuntTimer - (f32)FloatToInt(CTimer::GetTimeStep() * 20.0f) * 0.2f;
                m_nCancelWheelStuntTimer = FloatToInt(t > 0.0f ? t : 0.0f);
            } else if (m_nTimeSpentOnStoppie != 0 && m_nCancelWheelStuntTimer < 500) {
                m_nCancelWheelStuntTimer += FloatToInt(CTimer::GetTimeStep() * 20.0f);
            } else {
                if (m_nTimeSpentOnStoppie >= 2000) {
                    m_nLastTimeSpentOnStoppie = m_nTimeSpentOnStoppie;
                    m_nLastDistanceTravelledOnStoppie = m_nDistanceTravelledOnStoppie;
                    if (CStats::LongestStoppie < m_nTimeSpentOnStoppie / 1000) {
                        CStats::LongestStoppie = m_nTimeSpentOnStoppie / 1000;
                    }
                    if (CStats::LongestStoppieDist < m_nDistanceTravelledOnStoppie) {
                        CStats::LongestStoppieDist = m_nDistanceTravelledOnStoppie;
                    }
                }
                m_nTimeSpentOnStoppie = 0;
                m_nDistanceTravelledOnStoppie = 0.0f;
                m_nCancelWheelStuntTimer = 0;
            }
            m_nTimeCarSpentOnTwoWheels = 0;
            m_nTimeNotFullyOnGround = 0;
        } else {
            m_nTimeCarSpentOnTwoWheels = 0;
            m_nTimeNotFullyOnGround = 0;
            m_nTimeSpentOnWheelie = 0;
            m_nTimeSpentOnStoppie = 0;
            m_nCancelWheelStuntTimer = 0;
        }
    }

    if (m_nVisibleMoney != m_nMoney) {
        s32 diff = m_nMoney - m_nVisibleMoney;
        s32 diffAbs = diff < 0 ? -diff : diff;
        s32 changeBy;
        if (diffAbs > 100000) {
            changeBy = 12345;
        } else if (diffAbs > 10000) {
            changeBy = 1234;
        } else if (diffAbs > 1000) {
            changeBy = 123;
        } else if (diffAbs > 50) {
            changeBy = 42;
        } else {
            changeBy = 1;
        }
        if (diff < 0) {
            m_nVisibleMoney -= changeBy;
        } else {
            m_nVisibleMoney += changeBy;
        }
    }

    f32 roadDensity = (m_fRoadDensity - 1.0f) * 0.6f + 1.0f;
    if (roadDensity < 0.5f) roadDensity = 0.5f;
    if (roadDensity > 1.45f) roadDensity = 1.45f;
    m_fRoadDensity = roadDensity;

    s32 enterOrExitVeh;
    if (ped->bVehExitWillBeInstant && ped->IsInVehicle()) {
        enterOrExitVeh = CPad::GetPad(0)->ExitVehicleJustDown();
    } else {
        enterOrExitVeh = CPad::GetPad(0)->GetExitVehicle();
    }
    if (m_nCarCheckCounter != 0) {
        enterOrExitVeh = 1;
        m_nCarCheckCounter--;
    }

    s32 pedState = ped->m_nPedState;
    if (enterOrExitVeh != 0 && pedState != 0x24 && pedState != 0x0C && pedState != 0x3C && pedState != 0x0D &&
        pedState != 0x3A && pedState != 0x39) {
        if (ped->IsInVehicle() && !ped->m_pMyVehicle->m_bIsBeingCarJacked) {
            if (m_pRemoteVehicle == NULL) {
                CVehicle* veh = ped->m_pMyVehicle;
                if (veh->m_vehType == 1 && veh->m_nDoorLock != 4) {
                    SetExitBoat(ped, veh);
                    ped->bTryingToReachDryLand = true;
                } else {
                    u32 status = veh->m_nEntityStatus;
                    if (status != 5 && status != 6 && veh->m_nDoorLock != 4) {
                        s32 canJump = veh->CanPedJumpOutCar();
                        CVehicleModelInfo* mi = GetVehicleModelInfo(veh);
                        f32 speed = SqrtF(veh->m_vecFrictionMoveSpeed.x * veh->m_vecFrictionMoveSpeed.x +
                                          veh->m_vecFrictionMoveSpeed.y * veh->m_vecFrictionMoveSpeed.y +
                                          veh->m_vecFrictionMoveSpeed.z * veh->m_vecFrictionMoveSpeed.z);
                        if ((mi->m_nVehicleFlags & 0x40) != 0 && (canJump != 0 || speed < 0.4f)) {
                            SetPedObjectiveWithTarget(ped, 0x10, veh);
                        } else if ((veh->m_vehType == 4 || veh->m_vehType == 5) ? (canJump != 0) : (canJump != 0 || speed < 0.1f)) {
                            SetPedObjectiveWithTarget(ped, 0x10);
                        } else {
                            if (status != 0 && veh != CGameLogic_pShortCutTaxi) {
                                veh->AutoPilot.m_nTempAction = 1;
                                veh->AutoPilot.m_nTimeTempAction = CTimer::GetTimeInMilliseconds() + 1000;
                            }
                        }
                    }
                }
            }
        } else {
            if (CPad::GetPad(0)->ExitVehicleJustDown() != 0 || m_nCarCheckCounter != 0) {
                s32 ps = ped->m_nPedState;
                if (ps != 0x11 && ps != 0x10 && ps != 0x16) {
                    CVehicle* carBelow = NULL;
                    s32 weAreOnBoat = 0;
                    f32 lastCloseness = 0.0f;
                    CEntity* surfaceBelow = ped->m_pCurrentPhysSurface;
                    if (surfaceBelow != NULL && surfaceBelow->IsVehicle() &&
                        (static_cast<CVehicle*>(surfaceBelow)->m_nFlags268 & 0x400) == 0) {
                        CVehicle* surfaceVehicle = static_cast<CVehicle*>(surfaceBelow);
                        carBelow = surfaceVehicle;
                        if ((surfaceVehicle->m_vehType == 1 || surfaceVehicle->m_vehType == 2) &&
                            surfaceVehicle->m_nModelIndex != 0x116) {
                            weAreOnBoat = 1;
                            ped->bOnBoat = true;
                            if (surfaceVehicle->m_nEntityStatus != 5 && surfaceVehicle->m_matrix.at.z > 0.3f) {
                                SetSeekBoatPosition(ped);
                            }
                        }
                    }
                    if (weAreOnBoat == 0) {
                        f32 px = ped->m_matrix.pos.x;
                        f32 py = ped->m_matrix.pos.y;
                        f32 minX = px - 10.0f;
                        f32 maxX = px + 10.0f;
                        f32 minY = py - 10.0f;
                        f32 maxY = py + 10.0f;
                        s32 minXS = (s32)(minX * 0.0125f + 30.0f);
                        s32 maxXS = (s32)(maxX * 0.0125f + 30.0f);
                        s32 minYS = (s32)(minY * 0.0125f + 25.0f);
                        s32 maxYS = (s32)(maxY * 0.0125f + 25.0f);
                        if (minXS < 0) minXS = 0;
                        if (minXS > 0x31) minXS = 0x31;
                        if (minYS < 0) minYS = 0;
                        if (minYS > 0x31) minYS = 0x31;
                        if (maxXS < 0) maxXS = 0;
                        if (maxXS > 0x31) maxXS = 0x31;
                        if (maxYS < 0) maxYS = 0;
                        if (maxYS > 0x31) maxYS = 0x31;
                        CWorld::AdvanceCurrentScanCode();
                        for (s32 curY = minYS; curY <= maxYS; curY++) {
                            for (s32 curX = minXS; curX <= maxXS; curX++) {
                                CSector* sector = CWorld::GetSector(curX, curY);
                                FindClosestCarSectorList(reinterpret_cast<CPtrList&>(sector->m_vehicles), ped, minX, minY, maxX, maxY, &lastCloseness, &carBelow, 1);
                                FindClosestCarSectorList(reinterpret_cast<CPtrList&>(sector->m_vehiclesOverlap), ped, minX, minY, maxX, maxY, &lastCloseness, &carBelow, 1);
                                FindClosestCarSectorList(reinterpret_cast<CPtrList&>(sector->m_unk08), ped, minX, minY, maxX, maxY, &lastCloseness, &carBelow, 1);
                            }
                        }
                    }
                    if (carBelow != NULL && weAreOnBoat == 0) {
                        if ((carBelow->m_nFlags & 0xE) == 0xE) {
                            CSpecialCarEntity* special = reinterpret_cast<CSpecialCarEntity*>(carBelow);
                            CSpecialCarAttachment* attachment = reinterpret_cast<CSpecialCarAttachment*>(special->m_pAttachedEntity);
                            CSpecialCarAttachmentData* data = GetSpecialCarAttachmentData(attachment);
                            s32 ps2 = ped->m_nPedState;
                            bool ok = (ps2 != 0x2D && ps2 != 0x10 && ps2 != 0x16 && ped->m_pPointGunAt == NULL);
                            if ((data->m_nFlagsC8 & 0x200000000ULL) != 0 &&
                                (special->m_nSubType == 1 || special->m_nSubType == 0xE9)) {
                                ok = false;
                            }
                            if (ok) {
                                CheckSpecialCarEntry(special);
                            }
                        } else if (carBelow->m_nEntityStatus == 7) {
                            SetPedObjectiveWithTarget(ped, 0x11, carBelow);
                        } else if (ped->m_pPointGunAt == NULL) {
                            s32 ps2 = ped->m_nPedState;
                            if (ps2 != 0x16 && ps2 != 0x10 && ps2 != 0x2D) {
                                CVehicle* car = carBelow;
                                bool handled = false;
                                if (car->m_vehType == 2 && !ped->m_bIsInWater && car->m_pDriver == NULL) {
                                    handled = true;
                                    if (CanPedEnterVehicle(car) != 0) {
                                        SetPedObjectiveWithTarget(ped, 0x12, car);
                                        ped->m_vehDoor = 10;
                                        ped->SetInVehicle(1);
                                        SetEnterCar(ped, car, ped->m_vehDoor, 1);
                                    }
                                }
                                if (!handled) {
                                    if (car->m_vehType == 1) {
                                        if (car->m_pDriver == NULL && CanPedEnterVehicle(car, ped) != 0) {
                                            ped->m_vehDoor = 0;
                                            ped->SetInVehicle(1);
                                            SetEnterCar(ped, car, ped->m_vehDoor, 1);
                                        }
                                    } else {
                                        car->m_nFlags268 |= 2ULL;
                                        m_nCarCheckCounter = 0;
                                        SetPedObjectiveWithTarget(ped, 0x12, car);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (m_bInRemoteMode != 0) {
        u32 timeWithoutRemoteCar = CTimer::GetTimeInMilliseconds() - m_nTimeLostRemoteCar;
        if (CTimer::m_snPreviousTimeInMilliseconds - m_nTimeLostRemoteCar < 1000 &&
            timeWithoutRemoteCar >= 1000 && m_WBState == WBSTATE_PLAYING && m_nTimeLastHealthLoss != 0) {
            CameraSetFadeColour(&TheCamera, 0, 0, 0);
            CameraFade(1.0f, &TheCamera, 0);
        }
        if (timeWithoutRemoteCar > 2000) {
            if (m_WBState == WBSTATE_PLAYING && m_nTimeLastHealthLoss != 0) {
                CameraRestoreWithJumpCut(&TheCamera);
                CameraSetFadeColour(&TheCamera, 0, 0, 0);
                CameraFade(1.0f, &TheCamera, 1);
                CameraProcess(&TheCamera);
                CTimer::Stop();
                RequestObjectsInFrustum();
                LoadAllRequestedModels(0);
                CTimer::Update();
            }
            m_bInRemoteMode = 0;
            CPlayerInfo* curPlayer = &reinterpret_cast<CPlayerInfo*>(gPlayers)[PlayerInFocus];
            if (curPlayer->m_pRemoteVehicle != NULL) {
                curPlayer->m_pRemoteVehicle->m_nFlags |= 0x100000000ULL;
                curPlayer->m_pRemoteVehicle = NULL;
            }
            CVehicle* fv = FindPlayerVehicle();
            if (fv != NULL) {
                fv->m_nFlags &= ~0x1F0ULL;
            }
        }
    }

    if ((CTimer::GetFrameCounter() & 0x1F) == 0) {
        CVehicle* fv = FindPlayerVehicle();
        if (fv != NULL && ped->IsInVehicle() && fv->m_matrix.at.z < 0.0f) {
            f32 speed = SqrtF(fv->m_vecFrictionMoveSpeed.x * fv->m_vecFrictionMoveSpeed.x +
                              fv->m_vecFrictionMoveSpeed.y * fv->m_vecFrictionMoveSpeed.y +
                              fv->m_vecFrictionMoveSpeed.z * fv->m_vecFrictionMoveSpeed.z);
            if (speed < 0.050000004f &&
                (fv->m_vehType == 0 || fv->m_vehType == 1 || fv->m_vehType == 2) &&
                !fv->m_bIsInWater) {
                if (fv->m_matrix.at.z < -0.5f) {
                    m_nUpsideDownCounter += 2;
                } else {
                    m_nUpsideDownCounter++;
                }
            } else {
                m_nUpsideDownCounter = 0;
            }
        } else {
            m_nUpsideDownCounter = 0;
        }
        if (m_nUpsideDownCounter > 6) {
            CVehicle* fv2 = FindPlayerVehicle();
            if (fv2->m_bCanBeDamaged) {
                f32 health = fv2->m_fHealth;
                fv2->m_fHealth = health < 249.0f ? health : 249.0f;
                if (fv2->m_vehType == 0) {
                    CAutomobile* car = static_cast<CAutomobile*>(fv2);
                    car->m_damageManager.SetEngineStatus(0xE1);
                    car->m_pSetOnFireEntity = NULL;
                }
            }
        }
    }

    CVehicle* fv = FindPlayerVehicle();
    if (fv == NULL) {
        CPed* fp = FindPlayerPed();
        if (!fp->m_bIsInWater) {
            CStats::DistanceTravelledOnFoot += fp->m_fDistanceTravelled;
        } else {
            CStats::DistanceTravelledBySwimming += fp->m_fDistanceTravelled;
        }
    } else {
        fv->m_nZoneLevel = -1;
        for (s32 i = 0; i < (s32)fv->m_nMaxPassengers; i++) {
            CPed* pass = fv->GetPassenger(i);
            if (pass != NULL) {
                pass->m_nZoneLevel = 0;
            }
        }
        if (fv->m_nModelIndex != -1000) {
            s32 app = fv->GetVehicleAppearance();
            if (app == 5 || app == 3) {
                CStats::DistanceTravelledByHelicopter += fv->m_fDistanceTravelled;
            }
            if (app == 1) {
                CStats::DistanceTravelledByCar += fv->m_fDistanceTravelled;
            }
            if (app == 2) {
                CStats::DistanceTravelledByBike += fv->m_fDistanceTravelled;
            }
            if (app == 4) {
                CStats::DistanceTravelledByBoat += fv->m_fDistanceTravelled;
            }
        }
    }

    CPed* ped2 = m_pPed;
    s32 wantedLevel = ped2->m_nWantedLevel;
    if (wantedLevel == 0) {
        m_fMediaAttention = 0.0f;
    } else {
        f32 maxDelta = 0.0f;
        if (D_0050BFE0 == 0) {
            D_0050BFE0 = 1;
        }
        if (CTimer::GetTimeInMilliseconds() / 20000 != CTimer::m_snPreviousTimeInMilliseconds / 20000) {
            CVectorPad pos = FindPlayerCoors();
            f32 dx = D_0050BFD0.x - pos.x;
            f32 dy = D_0050BFD0.y - pos.y;
            f32 dz = D_0050BFD0.z - pos.z;
            D_004873F8 = (SqrtF(dx * dx + dy * dy + dz * dz) >= 10.0f) ? 1 : 0;
            CVectorPad pos2 = FindPlayerCoors();
            D_0050BFD0 = pos2;
            CVectorPad pos3 = FindPlayerCoors();
            D_004873FC = (FindNodeClosestToCoors(60.0f, gThePaths, &pos3, 0, 1, 0, 0, 0, 0) != 0) ? 1 : 0;
        }
        switch (wantedLevel) {
            case 1: maxDelta = 31.0f; break;
            case 2: maxDelta = 62.0f; break;
            case 3: maxDelta = 125.0f; break;
            case 4: maxDelta = 250.0f; break;
            case 5: maxDelta = 500.0f; break;
            case 6: maxDelta = 1000.0f; break;
            default: break;
        }
        f32 inc = (maxDelta - m_fMediaAttention) * 0.0001f * CTimer::GetTimeStep();
        if (inc < 0.0f || (D_004873F8 != 0 && D_004873FC != 0 && CCullZones_NoPolice() == 0 && CCullZones_PoliceAbandonCars() == 0 && CGame_currArea == 0)) {
            m_fMediaAttention += inc;
        }
    }
    if (m_fMediaAttention >= CStats::HighestChaseValue) {
        CStats::HighestChaseValue = m_fMediaAttention;
    }
    if (m_nMoney > 99999999) {
        m_nMoney = 99999999;
    }
    if (m_nVisibleMoney > 99999999) {
        m_nVisibleMoney = 99999999;
    }
}


extern "C" {
void FUN_002473c0(void) {
    ((CPlayerInfo*)gPlayers)[PlayerInFocus].Process();
}
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_002473c0);
#endif

INCLUDE_ASM("asm/nonmatchings/playerinfo", func_00248D24);

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
bool CPlayerInfo::IsPlayerInRemoteMode(void) {
    return (m_pRemoteVehicle != NULL) || (m_bInRemoteMode != 0);
}
extern "C" {
#else
s32 FUN_00248d28(u8* p) {
    return (*(s32*)(p + 4) != 0) ? 1 : (*(s32*)(p + 0xE8) != 0);
}
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CPlayerInfo::CheckSpecialCarEntry(CSpecialCarEntity* car) {
    CSpecialCarAttachment* attachment = (CSpecialCarAttachment*)car->m_pAttachedEntity;
    CSpecialCarAttachmentData* data = GetSpecialCarAttachmentData(attachment);
    if ((data->m_nFlagsC8 & 0x200000000ULL) == 0) {
        data = GetSpecialCarAttachmentData(attachment);
        if (data->m_nModeCE >= 0) {
            return;
        }
    } else {
        s16 model = car->m_nModelIndex;
        if (model == 0xF6 || model == 0x113) {
            return;
        }
        data = GetSpecialCarAttachmentData(attachment);
        if (data->m_fHeight < 0.7f && car->m_nSubType != 6) {
            return;
        }
        u32 dummy[4];
        if (FUN_00303f38(m_pPed, car, dummy) != 10) {
            return;
        }
        if (FUN_00304438(m_pPed, car, dummy) == 0) {
            return;
        }
        data = GetSpecialCarAttachmentData(attachment);
        f32 vx = data->m_vecSpeed.x;
        f32 vy = data->m_vecSpeed.y;
        if (SqrtF(vx * vx + vy * vy) > 0.0125f) {
            return;
        }
        typedef s32 (*GetAttachmentTypeFn)(CSpecialCarAttachment*);
        s32 attachmentType = ((GetAttachmentTypeFn)attachment->m_vtable[0x24 / 4])(attachment);
        if (attachmentType == 2) {
            s32 playerType = FUN_00214ac0(FUN_0024a430());
            if (playerType == 1) {
                data = GetSpecialCarAttachmentData(attachment);
                if (data->m_nState290 == 7) {
                    return;
                }
            }
            if (playerType == 2) {
                data = GetSpecialCarAttachmentData(attachment);
                if (data->m_nState290 == 8) {
                    return;
                }
            }
        }
    }
    data = GetSpecialCarAttachmentData(attachment);
    if (data->m_nFlagC1 == 0 && m_nCarCheckCounter == 0) {
        m_nCarCheckCounter = 0x14;
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_00248d48);
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CPlayerInfo::SavePlayerInfo(u8* buf, u32* size) {
    CPlayerInfo* player = &((CPlayerInfo*)gPlayers)[PlayerInFocus];
    *size = sizeof(CPlayerInfo);

#define CopyToBuf(buf, data) __builtin_memcpy(buf, &data, sizeof(data)); buf += sizeof(data);
    CopyToBuf(buf, player->m_nMoney);
    CopyToBuf(buf, player->m_WBState);
    CopyToBuf(buf, player->m_nWBTime);
    CopyToBuf(buf, player->m_nTrafficMultiplier);
    CopyToBuf(buf, player->m_fRoadDensity);
    CopyToBuf(buf, player->m_nVisibleMoney);
    CopyToBuf(buf, player->m_bInfiniteSprint);
    CopyToBuf(buf, player->m_bFastReload);
    CopyToBuf(buf, player->m_bFireproof);
    CopyToBuf(buf, player->m_nMaxHealth);
    CopyToBuf(buf, player->m_nMaxArmour);
    CopyToBuf(buf, player->m_bGetOutOfJailFree);
    CopyToBuf(buf, player->m_bGetOutOfHospitalFree);
    CopyToBuf(buf, player->m_bDriveByAllowed);
    CopyToBuf(buf, player->m_aPlayerName);
    CopyToBuf(buf, player->m_nBustedAudioStatus);
    CopyToBuf(buf, player->m_nCurrentBustedAudio);
#undef CopyToBuf
}

extern "C" {
void FUN_00249080(void* p, u8* buf, u32* size) {
    ((CPlayerInfo*)p)->SavePlayerInfo(buf, size);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_00249080);
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CPlayerInfo::LoadPlayerInfo(u8* buf, u32 size) {
    CPlayerInfo* player = &((CPlayerInfo*)gPlayers)[PlayerInFocus];

#define CopyFromBuf(buf, data) __builtin_memcpy(&data, buf, sizeof(data)); buf += sizeof(data);
    CopyFromBuf(buf, player->m_nMoney);
    CopyFromBuf(buf, player->m_WBState);
    CopyFromBuf(buf, player->m_nWBTime);
    CopyFromBuf(buf, player->m_nTrafficMultiplier);
    CopyFromBuf(buf, player->m_fRoadDensity);
    CopyFromBuf(buf, player->m_nVisibleMoney);
    CopyFromBuf(buf, player->m_bInfiniteSprint);
    CopyFromBuf(buf, player->m_bFastReload);
    CopyFromBuf(buf, player->m_bFireproof);
    CopyFromBuf(buf, player->m_nMaxHealth);
    CopyFromBuf(buf, player->m_nMaxArmour);
    CopyFromBuf(buf, player->m_bGetOutOfJailFree);
    CopyFromBuf(buf, player->m_bGetOutOfHospitalFree);
    CopyFromBuf(buf, player->m_bDriveByAllowed);
    CopyFromBuf(buf, player->m_aPlayerName);
    CopyFromBuf(buf, player->m_nBustedAudioStatus);
    CopyFromBuf(buf, player->m_nCurrentBustedAudio);
#undef CopyFromBuf
}

extern "C" {
void FUN_002493b0(void* p, u8* buf, u32 size) {
    ((CPlayerInfo*)p)->LoadPlayerInfo(buf, size);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_002493b0);
#endif

static inline CVectorPad GetEntityBoundCentre(CEntity* ent) {
    CColModel* colModel = CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex]->GetColModel();
    return ent->m_matrix * colModel->m_boundSphere.m_vecCenter;
}

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CPlayerInfo::FindClosestCarSectorList(CPtrList& carList, CPed* ped, f32 minX, f32 minY, f32 maxX, f32 maxY, f32* lastCloseness, CVehicle** closestCarOutput, s32 checkLOS) {
    CPtrNodeDoubleLink* node = carList.m_pNode;
    if (node == NULL) {
        return;
    }
    f32 maxDist = 10.0f;
    do {
        CEntity* ent = (CEntity*)node->pItem;
        node = node->pPrev;
        s32 cond = FUN_00247258(ent);
        if (ent->m_nScanCode != ms_nCurrentScanCode) {
            u64 flags = ent->m_nFlags;
            u64 type = flags & 0xE;
            if (ent->m_bFlag9 && (type == 4 || cond != 0)) {
                ent->m_nScanCode = ms_nCurrentScanCode;
                u64 flags2;
                if (type == 0xE) {
                    CSpecialCarEntity* special = (CSpecialCarEntity*)ent;
                    CSpecialCarAttachment* attachment = (CSpecialCarAttachment*)special->m_pAttachedEntity;
                    CSpecialCarAttachmentData* data = GetSpecialCarAttachmentData(attachment);
                    flags2 = data->m_nFlagsC8 >> 0x23;
                } else {
                    flags2 = ((CVehicle*)ent)->m_nFlags268 >> 10;
                }
                u64 flags3 = ent->m_nFlags;
                u32 status = ent->m_nEntityStatus;
                if (status != 5 && status != 6 && (flags2 & 1) == 0) {
                    bool isSpecial = false;
                    if ((flags3 & 0xE) == 0xE) {
                        if (ent->m_bFlag48) {
                            s32 subtype = ((CSpecialCarEntity*)ent)->m_nSubType;
                            isSpecial = (subtype == 8 || subtype == 6);
                        }
                    } else if ((flags3 & 0xE) == 4) {
                        s32 vehType = ((CVehicle*)ent)->m_vehType;
                        isSpecial = (vehType == 8 || vehType == 6);
                    }
                    f32 upZ = ent->m_matrix.at.z;
                    if (upZ > 0.3f || isSpecial) {
                        f32 zTol = 2.0f;
                        if (ped->m_bIsInWater && (flags3 & 0xE) == 4 && ((CVehicle*)ent)->m_vehType == 1) {
                            zTol = 2.6f;
                        }
                        CVectorPad centre = GetEntityBoundCentre(ent);
                        if (fabsf(ped->m_matrix.pos.z - centre.z) < zTol) {
                            CVectorPad c2 = GetEntityBoundCentre(ent);
                            f32 dx = ped->m_matrix.pos.x - c2.x;
                            f32 dy = ped->m_matrix.pos.y - c2.y;
                            f32 dist = SqrtF(dx * dx + dy * dy);
                            if (dist <= maxDist) {
                                if (checkLOS != 0) {
                                    u8 colPoint[4];
                                    CVectorPad c3 = GetEntityBoundCentre(ent);
                                    if (CWorld_ProcessLineOfSight(&ped->m_matrix.pos, &c3, colPoint, &centre, 1, 0, 0, 0) == 1) {
                                        continue;
                                    }
                                }
                                if (IsThisCarBeingCarriedByAnyCrane(ent) == 0) {
                                    EvaluateCarPosition(dist, ent, ped, lastCloseness, closestCarOutput);
                                }
                            }
                        }
                    }
                }
            }
        }
    } while (node != NULL);
}

extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_002496b8);
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against ee-gcc2.95.3 (mtc1 hazard nop diff only)
void CPlayerInfo::EvaluateCarPosition(f32 dist, CEntity* carToTest, CPed* ped, f32* lastCloseness, CVehicle** closestCarOutput) {
    f32 heading = CVectorAtan2(ped->m_matrix.up.y, ped->m_matrix.up.x);
    if (heading < 0.0f) {
        heading += 6.2831855f;
    }
    f32 dx = carToTest->m_matrix.pos.x - ped->m_matrix.pos.x;
    f32 dy = carToTest->m_matrix.pos.y - ped->m_matrix.pos.y;
    f32 angle = CVectorAtan2(dy, dx);
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    f32 diff = NormaliseAngle(heading - angle);
    f32 score = (10.0f - dist) * (1.0f - fabsf(diff) * 0.15915494f);
    if (*lastCloseness < score) {
        *lastCloseness = score;
        *closestCarOutput = (CVehicle*)carToTest;
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_00249f38);
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
CVectorPad CPlayerInfo::GetSpeed(void) {
    CPed* ped = m_pPed;
    if (ped->IsInVehicle()) {
        CVehicle* veh = ped->m_pMyVehicle;
        if (veh != NULL) {
            return veh->m_vecFrictionMoveSpeed;
        }
    }
    return ped->m_vecFrictionMoveSpeed;
}
extern "C" {
#else
CVectorPad FUN_0024a060(u8** p) {
    if (IsPedInVehicle(*p) != 0) {
        u8* veh = *(u8**)(*p + 0x480);
        if (veh != NULL) {
            return *(CVectorPad*)(veh + 0x140);
        }
    }
    return *(CVectorPad*)(*p + 0x140);
}
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
CVectorPad CPlayerInfo::GetPos(void) {
    CPed* ped = m_pPed;
    if (ped->IsInVehicle()) {
        CVehicle* veh = ped->m_pMyVehicle;
        if (veh != NULL) {
            return veh->m_matrix.pos;
        }
    }
    return ped->m_matrix.pos;
}
extern "C" {
#else
CVectorPad FUN_0024a0d8(u8** p) {
    if (IsPedInVehicle(*p) != 0) {
        u8* veh = *(u8**)(*p + 0x480);
        if (veh != NULL) {
            return *(CVectorPad*)(veh + 0x30);
        }
    }
    return *(CVectorPad*)(*p + 0x30);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CVectorPad FindPlayerCoors(void) {
    CPlayerInfo* players = (CPlayerInfo*)gPlayers;
    if (players[PlayerInFocus].m_pPed->IsInVehicle()) {
        CVehicle* veh = players[PlayerInFocus].m_pPed->m_pMyVehicle;
        if (veh != NULL) {
            return veh->m_matrix.pos;
        }
    }
    return players[PlayerInFocus].m_pPed->m_matrix.pos;
}
#else
CVectorPad FUN_0024a150(void) {
    if (IsPedInVehicle(*(u8**)(gPlayers + (u32)PlayerInFocus * 0x190)) != 0) {
        u8* veh = *(u8**)(*(u8**)(gPlayers + (u32)PlayerInFocus * 0x190) + 0x480);
        if (veh != NULL) {
            return *(CVectorPad*)(veh + 0x30);
        }
    }
    return *(CVectorPad*)(*(u8**)(gPlayers + (u32)PlayerInFocus * 0x190) + 0x30);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CVectorPad* FindPlayerSpeed(void) {
    CPlayerInfo* players = (CPlayerInfo*)gPlayers;
    CPed* ped = players[PlayerInFocus].m_pPed;
    if (ped->IsInVehicle()) {
        CVehicle* veh = ped->m_pMyVehicle;
        if (veh != NULL) {
            return &veh->m_vecFrictionMoveSpeed;
        }
    }
    return &ped->m_vecFrictionMoveSpeed;
}
#else
void* FUN_0024a238(void) {
    if (IsPedInVehicle(*(u8**)(gPlayers + (u32)PlayerInFocus * 0x190)) != 0) {
        u8* veh = *(u8**)(*(u8**)(gPlayers + (u32)PlayerInFocus * 0x190) + 0x480);
        if (veh != NULL) {
            return veh + 0x140;
        }
    }
    return *(u8**)(gPlayers + (u32)PlayerInFocus * 0x190) + 0x140;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CVehicle* FindPlayerVehicle(void) {
    CPlayerInfo* players = (CPlayerInfo*)gPlayers;
    CPed* ped = players[PlayerInFocus].m_pPed;
    if (ped == NULL || !ped->IsInVehicle()) {
        return NULL;
    }
    return ped->m_pMyVehicle;
}
#else
void* FUN_0024a2d0(void) {
    u8* ped = *(u8**)(gPlayers + (u32)PlayerInFocus * 0x190);
    if (ped == NULL) {
        return NULL;
    }
    if (IsPedInVehicle(ped) == 0) {
        return NULL;
    }
    return *(void**)(*(u8**)(gPlayers + (u32)PlayerInFocus * 0x190) + 0x480);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CEntity* FindPlayerEntity(void) {
    CPlayerInfo* players = (CPlayerInfo*)gPlayers;
    CPed* ped = players[PlayerInFocus].m_pPed;
    if (ped->IsInVehicle()) {
        CVehicle* veh = ped->m_pMyVehicle;
        if (veh != NULL) {
            return (CEntity*)veh;
        }
    }
    return (CEntity*)ped;
}
#else
void* FUN_0024a350(void) {
    if (IsPedInVehicle(*(u8**)(gPlayers + (u32)PlayerInFocus * 0x190)) != 0) {
        u8* veh = *(u8**)(*(u8**)(gPlayers + (u32)PlayerInFocus * 0x190) + 0x480);
        if (veh != NULL) {
            return veh;
        }
    }
    return *(u8**)(gPlayers + (u32)PlayerInFocus * 0x190);
}
#endif

#ifdef NON_MATCHING
CVehicle* FindPlayerTrain(void) {
    CVehicle* vehicle = FindPlayerVehicle();
    if (vehicle != NULL && vehicle->m_vehType == 3) {
        return vehicle;
    }
    return NULL;
}
#else
void* FUN_0024a3e0(void) {
    if (FUN_0024a2d0() != NULL && *(s32*)((u8*)FUN_0024a2d0() + 0x354) == 3) {
        return FUN_0024a2d0();
    }
    return NULL;
}
#endif

#ifdef NON_MATCHING
CPed* FindPlayerPed(void) {
    CPlayerInfo* players = reinterpret_cast<CPlayerInfo*>(gPlayers);
    return players[PlayerInFocus].m_pPed;
}
#else
void* FUN_0024a430(void) {
    return *(void**)(gPlayers + (u32)PlayerInFocus * 0x190);
}
#endif

struct CPlayerInfoSlot {
    u8* ped;
    u8* remote;
    u8 pad[0x188];
};

#ifdef NON_MATCHING
static inline f32 GetHeadingInline(u8* ent) {
    const CEntity* entity = reinterpret_cast<const CEntity*>(ent);
    return entity->m_matrix.up.Heading();
}
#else
static inline f32 GetHeadingInline(u8* ent) {
    f32 x = -*(f32*)(ent + 0x10);
    f32 y = *(f32*)(ent + 0x14);
    if (x == 0.0f && y == 0.0f) {
        return 0.0f;
    }
    return CVectorAtan2(x, y);
}
#endif

#ifdef NON_MATCHING
CVectorPad* FindPlayerCentreOfWorldForPlayer(s32 playerId) __asm__("FUN_0024a458");
CVectorPad* FindPlayerCentreOfWorldForPlayer(s32 playerId) {
    if (D_0048A9A4 != 0) {
        return &TheCamera.m_matrix.pos;
    }
    CPlayerInfo* player = &((CPlayerInfo*)gPlayers)[playerId];
    if (player->m_pRemoteVehicle != NULL) {
        return &player->m_pRemoteVehicle->m_matrix.pos;
    }
    if (FUN_0024a2d0() == NULL) {
        return &player->m_pPed->m_matrix.pos;
    }
    return &((CVehicle*)FUN_0024a2d0())->m_matrix.pos;
}
#else
void* FUN_0024a458(s32 idx) {
    u8* ent;
    if (D_0048A9A4 != 0) {
        ent = D_006F44D0;
    } else {
        CPlayerInfoSlot* slot = (CPlayerInfoSlot*)(gPlayers + idx * 0x190);
        if (slot->remote != NULL) {
            return slot->remote + 0x30;
        }
        if (FUN_0024a2d0() == NULL) {
            ent = slot->ped;
        } else {
            ent = (u8*)FUN_0024a2d0();
        }
    }
    return ent + 0x30;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (v0 vs v1 register diff only)
CVectorPad* FindPlayerCentreOfWorld(void) {
    if (D_0048A9A4 != 0) {
        return &TheCamera.m_matrix.pos;
    }
    CPlayerInfo* player = &((CPlayerInfo*)gPlayers)[PlayerInFocus];
    if (player->m_pRemoteVehicle != NULL) {
        return &player->m_pRemoteVehicle->m_matrix.pos;
    }
    if (FUN_0024a2d0() == NULL) {
        return &player->m_pPed->m_matrix.pos;
    } else {
        CVehicle* vehicle = (CVehicle*)FUN_0024a2d0();
        return &vehicle->m_matrix.pos;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_0024a4d0);
#endif

f32 FUN_0024a568(void) {
    CPlayerInfoSlot* slots = (CPlayerInfoSlot*)gPlayers;
    if (slots[PlayerInFocus].remote != NULL) {
        return GetHeadingInline(slots[PlayerInFocus].remote);
    }
    if (FUN_0024a2d0() != NULL) {
        return GetHeadingInline((u8*)FUN_0024a2d0());
    }
    return GetHeadingInline(slots[PlayerInFocus].ped);
}

#ifdef NON_MATCHING
bool IsPlayerWasted(const CPlayerInfo* player) __asm__("FUN_0024a650");
bool IsPlayerWasted(const CPlayerInfo* player) {
    return player->m_WBState == WBSTATE_WASTED;
}

bool IsPlayerBusted(const CPlayerInfo* player) __asm__("FUN_0024a660");
bool IsPlayerBusted(const CPlayerInfo* player) {
    return player->m_WBState == WBSTATE_BUSTED;
}
#else
s32 FUN_0024a650(u8* p) {
    return *(u8*)(p + 0xE0) == 1;
}

s32 FUN_0024a660(u8* p) {
    return *(u8*)(p + 0xE0) == 2;
}
#endif

#ifdef NON_MATCHING
void SetPlayerWasted(CPlayerInfo* player) __asm__("FUN_0024a670");
void SetPlayerWasted(CPlayerInfo* player) {
    if (player->m_WBState == WBSTATE_PLAYING) {
        if (TheHud == NULL) {
            CHud_Alloc();
        }
        u16* scriptVar = (u16*)GetBigMessage(TheHud, 0);
        if (*scriptVar == 0) {
            player->m_WBState = WBSTATE_WASTED;
            player->m_nWBTime = CTimer::m_snTimeInMilliseconds;
            FUN_002a9e20();
            if (gTextObject == NULL) {
                gTextObject = (u8*)CText_Construct(AllocMemory(5000));
            }
            void* msg = Text_Get(gTextObject, D_004ADE18);
            CMessages_AddBigMessage(msg, 4000, 2);
            TimesDied++;
            CPed* ped = (CPed*)FUN_0024a430();
            if (ped != NULL) {
                ped->m_nPedFlags &= ~1ULL;
                ped->m_nPedFlags &= ~0x0000040000000000ULL;
            }
        }
    }
}

void SetPlayerBusted(CPlayerInfo* player) __asm__("FUN_0024a770");
void SetPlayerBusted(CPlayerInfo* player) {
    if (player->m_WBState == WBSTATE_PLAYING) {
        if (TheHud == NULL) {
            CHud_Alloc();
        }
        u16* scriptVar = (u16*)GetBigMessage(TheHud, 0);
        if (*scriptVar == 0) {
            player->m_WBState = WBSTATE_BUSTED;
            player->m_nWBTime = CTimer::m_snTimeInMilliseconds;
            player->m_nBustedAudioStatus = 0;
            FUN_002a9e20();
            if (gTextObject == NULL) {
                gTextObject = (u8*)CText_Construct(AllocMemory(5000));
            }
            void* msg = Text_Get(gTextObject, D_004ADE20);
            ClearWeaponChangeState();
            CMessages_AddBigMessage(msg, 5000, 2);
            TimesArrested++;
            CPed* ped = (CPed*)FUN_0024a430();
            if (ped != NULL) {
                ped->m_nPedFlags &= ~1ULL;
                ped->m_nPedFlags &= ~0x0000040000000000ULL;
            }
        }
    }
}

void SetPlayerFailedCriticalMission(CPlayerInfo* player) __asm__("FUN_0024a880");
void SetPlayerFailedCriticalMission(CPlayerInfo* player) {
    if (player->m_WBState == WBSTATE_PLAYING) {
        player->m_WBState = WBSTATE_FAILED_CRITICAL_MISSION;
        player->m_nWBTime = CTimer::m_snTimeInMilliseconds;
        FUN_002a9e20();
    }
}
#else
void FUN_0024a670(u8* p) {
    if (*(u8*)(p + 0xE0) == 0) {
        if (TheHud == NULL) {
            CHud_Alloc();
        }
        u16* scriptVar = (u16*)GetBigMessage(TheHud, 0);
        if (*scriptVar == 0) {
            *(u8*)(p + 0xE0) = 1;
            *(u32*)(p + 0xE4) = m_snTimeInMilliseconds;
            FUN_002a9e20();
            if (gTextObject == NULL) {
                gTextObject = (u8*)CText_Construct(AllocMemory(5000));
            }
            void* msg = Text_Get(gTextObject, D_004ADE18);
            CMessages_AddBigMessage(msg, 4000, 2);
            TimesDied++;
            u8* ped = (u8*)FUN_0024a430();
            if (ped != NULL) {
                *(u64*)(ped + 0x1D0) &= ~1ULL;
                *(u64*)(ped + 0x1D0) &= ~0x0000040000000000ULL;
            }
        }
    }
}

void FUN_0024a770(u8* p) {
    if (*(u8*)(p + 0xE0) == 0) {
        if (TheHud == NULL) {
            CHud_Alloc();
        }
        u16* scriptVar = (u16*)GetBigMessage(TheHud, 0);
        if (*scriptVar == 0) {
            *(u8*)(p + 0xE0) = 2;
            *(u32*)(p + 0xE4) = m_snTimeInMilliseconds;
            *(u8*)(p + 0x184) = 0;
            FUN_002a9e20();
            if (gTextObject == NULL) {
                gTextObject = (u8*)CText_Construct(AllocMemory(5000));
            }
            void* msg = Text_Get(gTextObject, D_004ADE20);
            ClearWeaponChangeState();
            CMessages_AddBigMessage(msg, 5000, 2);
            TimesArrested++;
            u8* ped = (u8*)FUN_0024a430();
            if (ped != NULL) {
                *(u64*)(ped + 0x1D0) &= ~1ULL;
                *(u64*)(ped + 0x1D0) &= ~0x0000040000000000ULL;
            }
        }
    }
}

void FUN_0024a880(u8* p) {
    if (*(u8*)(p + 0xE0) == 0) {
        *(u8*)(p + 0xE0) = 3;
        *(u32*)(p + 0xE4) = m_snTimeInMilliseconds;
        FUN_002a9e20();
    }
}
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against ee-gcc2.95.3 (sltiu vs beq/bne diff on 0x11/0x12)
void CPlayerInfo::CancelPlayerEnteringCars(CVehicle* car) {
    if (car == NULL || car == m_pPed->m_pMyVehicle) {
        if (m_pPed->m_nPedState == 0x3B || m_pPed->m_nPedState == 0x3D) {
            QuitEnteringCar();
        }
    }
    if (m_pPed->m_objective == 0x11 || m_pPed->m_objective == 0x12) {
        CPed_ClearObjective();
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_0024a8c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling diff around FUN_002e3448 call only)
void CPlayerInfo::MakePlayerSafe(bool toggle) {
    if (toggle) {
        m_pPed->GetWanted()->m_bIgnoredByEveryone = true;
        CWorld_StopAllLawEnforcersInTheirTracks();
        CPad::GetPad(0)->DisablePlayerControls |= 0x20;
        FUN_00285230();
        m_pPed->m_bBulletProof = true;
        m_pPed->m_bFireProof = true;
        m_pPed->m_bCollisionProof = true;
        m_pPed->m_bMeleeProof = true;
        m_pPed->m_bOnlyDamagedByPlayer = true;
        m_pPed->m_bExplosionProof = true;
        m_pPed->m_bCanBeDamaged = false;
        ClearAdrenaline(m_pPed);
        CancelPlayerEnteringCars(NULL);
        {
            CVectorPad pos = CPlayerInfo_GetPos(reinterpret_cast<u8**>(this));
            CFireManager_ExtinguishPoint(4000.0f, gFireManager, &pos);
        }
        {
            CVectorPad pos = CPlayerInfo_GetPos(reinterpret_cast<u8**>(this));
            CExplosion_RemoveExplosionsInRadius(4000.0f, &pos);
        }
        RemoveAllProjectiles();
        CWorld_SetAllCarsCanBeDamaged(0);
        {
            CVectorPad pos = CPlayerInfo_GetPos(reinterpret_cast<u8**>(this));
            CWorld_ExtinguishAllCarFiresInArea(4000.0f, &pos);
        }
    } else {
        m_pPed->GetWanted()->m_bIgnoredByEveryone = false;
        CPad::GetPad(0)->DisablePlayerControls &= ~0x20;
        m_pPed->m_bBulletProof = false;
        m_pPed->m_bFireProof = false;
        m_pPed->m_bCollisionProof = false;
        m_pPed->m_bMeleeProof = false;
        m_pPed->m_bOnlyDamagedByPlayer = false;
        m_pPed->m_bExplosionProof = false;
        m_pPed->m_bCanBeDamaged = true;
        CWorld_SetAllCarsCanBeDamaged(1);
    }
}
extern "C" {
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_0024a940);
#endif

#ifdef NON_MATCHING
} // extern "C"
void CPlayerInfo::BlowUpRCBuggy(bool bExplode) {
    if (!m_pRemoteVehicle || m_pRemoteVehicle->bRemoveFromWorld)
        return;
    SetPlayerActionState((void*)(s32)bExplode);
    if (bExplode) {
        typedef void (*BlowUpCarFn)(CVehicle*, void*, s32);
        ((BlowUpCarFn)((void**)m_pRemoteVehicle->m_vtable)[0xA8 / 4])(m_pRemoteVehicle, FUN_0024a430(), 0);
    }
}
extern "C" {
#else
void FUN_0024abc0(u8* p, u8* attacker) {
    u8* veh = *(u8**)(p + 4);
    if (veh != NULL && (*(u64*)(veh + 0x48) & 0x100000000ULL) == 0) {
        SetPlayerActionState(attacker);
        if (attacker != NULL) {
            void* vt = *(void**)(*(u8**)(p + 4) + 0x5C);
            typedef void (*Fn)(void*, void*, s32);
            ((Fn)(*(void**)((u8*)vt + 0xA8)))(*(void**)(p + 4), FUN_0024a430(), 0);
        }
    }
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerinfo", func_0024AC40);

} // extern "C"
