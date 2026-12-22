#ifndef CPLAYERINFO_H
#define CPLAYERINFO_H

#include "common.h"
#include "CCollision.h"

enum eWastedBustedState {
    WBSTATE_PLAYING = 0,
    WBSTATE_WASTED = 1,
    WBSTATE_BUSTED = 2,
    WBSTATE_FAILED_CRITICAL_MISSION = 3
};

class CEntity;
class CPed;
class CVehicle;
class CPlayerPed;
class CPtrList;
struct CSpecialCarEntity;
struct CVectorPad;

class CPlayerInfo {
public:
    CPlayerPed* m_pPed;                         // 0x00
    CVehicle* m_pRemoteVehicle;                 // 0x04
    u8 m_pad08[0x08];                           // 0x08..0x0F
    CColModel m_ColModel;                       // 0x10..0x63
    u8 m_pad64[0x0C];                           // 0x64..0x6F
    CVehicle* m_pVehicleEx;                     // 0x70
    char m_aPlayerName[70];                     // 0x74..0xB9
    u8 m_padBA[2];                              // 0xBA..0xBB
    s32 m_nMoney;                               // 0xBC
    s32 m_nVisibleMoney;                        // 0xC0
    union {
        s32 m_nCollectedPackages;               // 0xC4
        u32 m_nLastBumpPlayerCarTimer;          // 0xC4 (VCS bump timer)
    };
    s32 m_nTotalPackages;                       // 0xC8
    u8 m_bUnusedTaxiThing;                      // 0xCC
    u8 m_padCD[3];                              // 0xCD..0xCF
    union {
        u32 m_nFieldD0;                         // 0xD0 (legacy alias)
        u32 m_nNextSexFrequencyUpdateTime;      // 0xD0
    };
    union {
        u32 m_nUnusedTaxiTimer;                 // 0xD4 (legacy alias)
        u32 m_nNextSexMoneyUpdateTime;          // 0xD4
    };
    u32 m_nSexFrequency;                        // 0xD8
    CPed* m_pHooker;                            // 0xDC
    s8 m_WBState;                               // 0xE0
    u8 m_padE1[3];                              // 0xE1..0xE3
    u32 m_nWBTime;                              // 0xE4
    s32 m_bInRemoteMode;                        // 0xE8
    u32 m_nTimeLostRemoteCar;                   // 0xEC
    u32 m_nTimeLastHealthLoss;                  // 0xF0
    u32 m_nTimeLastArmourLoss;                  // 0xF4
    u32 m_nTimeTankShotGun;                     // 0xF8
    s32 m_nUpsideDownCounter;                   // 0xFC
    union {
        s32 m_nTimeCarSpentOnTwoWheels;         // 0x100
        u32 m_nTankShotTimer;                   // 0x100 (VCS tank cannon cooldown)
    };
    f32 m_nDistanceCarTravelledOnTwoWheels;     // 0x104
    s32 m_nTimeNotFullyOnGround;                // 0x108
    s32 m_nTimeSpentOnWheelie;                  // 0x10C
    f32 m_nDistanceTravelledOnWheelie;          // 0x110
    union {
        s32 m_nTimeSpentOnStoppie;              // 0x114
        s32 m_nTimeOnTwoWheels;                 // 0x114 (used by CAutomobile::ProcessControl balance tweak)
    };
    f32 m_nDistanceTravelledOnStoppie;          // 0x118
    s32 m_nCancelWheelStuntTimer;               // 0x11C
    s32 m_nLastTimeCarSpentOnTwoWheels;         // 0x120
    f32 m_nLastDistanceCarTravelledOnTwoWheels; // 0x124
    s32 m_nLastTimeSpentOnWheelie;              // 0x128
    f32 m_nLastDistanceTravelledOnWheelie;      // 0x12C
    s32 m_nLastTimeSpentOnStoppie;              // 0x130
    f32 m_nLastDistanceTravelledOnStoppie;      // 0x134
    u32 m_unk138;                               // 0x138
    u32 m_unk13C;                               // 0x13C
    u32 m_unk140;                               // 0x140
    s16 m_nTrafficMultiplier;                   // 0x144
    s16 m_unk146;                               // 0x146
    f32 m_fRoadDensity;                         // 0x148
    u32 m_nPreviousTimeRewardedForExplosion;    // 0x14C
    u32 m_nExplosionsSinceLastReward;           // 0x150
    u32 m_nHavocLevel;                          // 0x154
    f32 m_fMediaAttention;                      // 0x158
    u8 m_nCarCheckCounter;                      // 0x15C
    u8 m_pad15D[3];                             // 0x15D..0x15F
    u32 m_unk160;                               // 0x160
    u32 m_unk164;                               // 0x164
    s32 m_bInfiniteSprint;                      // 0x168
    s32 m_bFastReload;                          // 0x16C
    s32 m_bFireproof;                           // 0x170
    u8 m_nMaxHealth;                            // 0x174
    u8 m_nMaxArmour;                            // 0x175
    u8 m_pad176[2];                             // 0x176..0x177
    s32 m_bGetOutOfJailFree;                    // 0x178
    s32 m_bGetOutOfHospitalFree;                // 0x17C
    s32 m_bDriveByAllowed;                      // 0x180
    u8 m_nBustedAudioStatus;                    // 0x184
    u8 m_pad185;                                // 0x185
    s16 m_nCurrentBustedAudio;                  // 0x186
    u8 m_pad188[8];                             // 0x188..0x18F

    void Clear(void) __asm__("FUN_002472b0");
    bool IsPlayerInRemoteMode(void) __asm__("FUN_00248d28");
    void Process(void);
    void SavePlayerInfo(u8* buf, u32* size);
    void LoadPlayerInfo(u8* buf, u32 size);
    void CheckSpecialCarEntry(CSpecialCarEntity* car) __asm__("FUN_00248d48");
    void FindClosestCarSectorList(CPtrList& carList, CPed* ped, f32 minX, f32 minY, f32 maxX, f32 maxY, f32* lastCloseness, CVehicle** closestCarOutput, s32 checkLOS) __asm__("FUN_002496b8");
    void EvaluateCarPosition(f32 dist, CEntity* carToTest, CPed* ped, f32* lastCloseness, CVehicle** closestCarOutput) __asm__("FUN_00249f38");
    CVectorPad GetSpeed(void) __asm__("FUN_0024a060");
    CVectorPad GetPos(void) __asm__("FUN_0024a0d8");
    void CancelPlayerEnteringCars(CVehicle* car) __asm__("FUN_0024a8c0");
    void MakePlayerSafe(bool toggle) __asm__("FUN_0024a940");
    void BlowUpRCBuggy(bool bExplode) __asm__("FUN_0024abc0");
};

#endif /* CPLAYERINFO_H */
