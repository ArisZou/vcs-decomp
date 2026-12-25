#ifndef CAUDIOMANAGER_H
#define CAUDIOMANAGER_H

#include "common.h"
#include "CVector.h"

class CPed;
class CVehicle;

struct tGear {
    f32 m_fMaxVelocity;           // 0x00
    f32 m_fShiftUpVelocity;       // 0x04
    f32 m_fShiftDownVelocity;     // 0x08
};

struct cTransmission {
    tGear m_aGears[6];            // 0x00..0x47
    u8 m_pad48[0x08];             // 0x48..0x4F
    f32 m_fMaxVelocity;           // 0x50
    u8 m_pad54[0x04];             // 0x54..0x57
    f32 m_fMaxReverseVelocity;    // 0x58
    s8 m_nDriveType;              // 0x5C
    s8 m_nEngineType;             // 0x5D
    u8 m_nNumberOfGears;          // 0x5E
    u8 m_nFlags;                  // 0x5F
};

struct cVehicleParams {
    s32 m_VehicleType;            // 0x00
    u8 m_bDistanceCalculated;     // 0x04
    u8 m_pad05[3];                // 0x05..0x07
    f32 m_fDistance;              // 0x08
    CVehicle* m_pVehicle;         // 0x0C
    cTransmission* m_pTransmission; // 0x10
    u32 m_nIndex;                 // 0x14
    f32 m_fVelocityChange;        // 0x18
}; // 0x1C bytes

struct tSound {
    s32 m_nEntityIndex;           // 0x00 (0x30)
    u32 m_nCounter;               // 0x04 (0x34)
    u32 m_nSampleIndex;           // 0x08 (0x38)
    u8 m_nBankIndex;              // 0x0C (0x3C)
    u8 m_bIs2D;                   // 0x0D (0x3D)
    u8 m_pad0E[2];                // 0x0E..0x0F
    u32 m_nPriority;              // 0x10 (0x40)
    u32 m_nFrequency;             // 0x14 (0x44)
    u8 m_nVolume;                 // 0x18 (0x48)
    u8 m_pad19[3];                // 0x19..0x1B
    f32 m_fDistance;              // 0x1C (0x4C)
    u32 m_nLoopCount;             // 0x20 (0x50)
    f32 m_fSpeedMultiplier;       // 0x24 (0x54)
    f32 m_MaxDistance;            // 0x28 (0x58)
    u8 m_bStatic;                 // 0x2C (0x5C)
    u8 m_pad2D[3];                // 0x2D..0x2F
    CVectorPad m_vecPos;          // 0x30..0x3F (0x60..0x6F)
    union {
        u8 m_bReverb;             // 0x40 (0x70)
        u8 m_nReflectionDelay;    // 0x40 (0x70)
    };
    u8 m_bReflections;            // 0x41 (0x71)
    u8 m_nPan;                    // 0x42 (0x72)
    u8 m_nFrontRearPan;           // 0x43 (0x73)
    u32 m_nFramesToPlay;          // 0x44 (0x74)
    u8 m_bIsBeingPlayed;          // 0x48 (0x78)
    u8 m_bIsPlayingFinished;      // 0x49 (0x79)
    u8 m_pad4A[2];                // 0x4A..0x4B (0x7A..0x7B)
    u32 m_nFinalPriority;         // 0x4C (0x7C)
    s8 m_nVolumeChange;           // 0x50 (0x80)
    u8 field_51_lcs;              // 0x51 (0x81)
    u8 m_pad52[0x0E];             // 0x52..0x5F (0x82..0x8F)
}; // 0x60 bytes

struct tPedComment {
    u8 pad00[0x25];               // 0x00..0x24
    s8 m_nLoadingTimeout;         // 0x25
    u8 m_nEmittingVolume;         // 0x26
    u8 pad27[0x09];               // 0x27..0x2F
}; // 0x30 bytes

struct cPedComments {
    tPedComment m_aPedCommentQueue[2][20]; // 0x000..0x77F
    u8 m_aPedCommentOrderList[2][20];      // 0x780..0x7A7
    u8 m_nPedCommentCount[2];              // 0x7A8..0x7A9
    u8 m_nActiveQueue;                     // 0x7AA
    u8 pad7AB[0x0D];                       // 0x7AB..0x7B7
}; // 0x7B8 bytes

struct cAudioScriptObject {
    s16 AudioId;                  // 0x00
    u8 pad02[0x0E];               // 0x02..0x0F
    CVectorPad Posn;              // 0x10..0x1F
    s32 AudioEntity;              // 0x20
    s32 m_nOwner;                 // 0x24
    u8 pad28[0x08];               // 0x28..0x2F
}; // 0x30 bytes

struct cAMCrime {
    s32 type;                     // 0x00
    u8 pad04[0x0C];               // 0x04..0x0F
    CVectorPad position;          // 0x10..0x1F
    u16 timer;                    // 0x20..0x21
    u8 pad22[0x0E];               // 0x22..0x2F
}; // 0x30 bytes

struct tPoliceRadioZone {
    union {
        char m_aName[8];          // 0x00
        u64 m_nName64;            // 0x00
    };
    u32 m_nSampleIndex;           // 0x08
    s32 field_12;                 // 0x0C
}; // 0x10 bytes

struct cPoliceRadioQueue {
    u32 m_aSamples[60];           // 0x00..0xEF
    u8 m_nSamplesInQueue;         // 0xF0
    u8 m_nAddOffset;              // 0xF1
    u8 m_nRemoveOffset;           // 0xF2
    u8 padF3;                     // 0xF3

    bool Add(u32 sample) {
        if (m_nSamplesInQueue != 60) {
            m_aSamples[m_nAddOffset] = sample;
            m_nSamplesInQueue++;
            m_nAddOffset = (m_nAddOffset + 1) % 60;
            return true;
        }
        return false;
    }
}; // 0xF4 bytes

struct tAudioScriptQueueEntry {
    s32 m_nOwner;                 // 0x00
    u8 m_pad04[0x0C];             // 0x04..0x0F
    CVectorPad m_vecPos;          // 0x10..0x1F
    u8 m_nSoundId;                // 0x20
    u8 m_pad21[3];                // 0x21..0x23
    u32 m_nExpireTime;            // 0x24
    u8 m_pad28[0x08];             // 0x28..0x2F
}; // 0x30 bytes

struct tAudioScriptOneShotSlot {
    u32 m_nOwner;                 // 0x00
    u32 m_nSoundId;               // 0x04
    u32 m_nExpireTime;            // 0x08
}; // 0x0C bytes

struct tAudioEntity {
    s32 m_nType;                  // 0x00
    void* m_pEntity;              // 0x04
    u8 m_bIsUsed;                 // 0x08
    u8 m_bStatus;                 // 0x09
    s16 m_awAudioEvent[4];        // 0x0A..0x11
    u8 m_pad12[2];                // 0x12..0x13
    f32 m_afVolume[4];            // 0x14..0x23
    f32 m_afPitch[4];             // 0x24..0x33
    u8 m_AudioEvents;             // 0x34
    u8 m_pad35[3];                // 0x35..0x37
}; // 0x38 bytes

typedef s32 (*VehicleTypeCheckFunc)(void*, const void*);

struct cVehicleDoorAudioState {
    f32 m_fAngle;                   // 0x00
    f32 m_fPrevAngle;               // 0x04
    f32 m_fVelAngle;                // 0x08
    u8 m_pad0C[0x14];               // 0x0C..0x1F
}; // 0x20 bytes

struct cVehicleDoorHandling {
    f32 m_fClosedAngle;             // 0x00
    u8 m_pad04[0x0C];               // 0x04..0x0F
}; // 0x10 bytes

struct cVehicleAudioState {
    u8 m_pad00[0x04];               // 0x00..0x03
    f32 m_fDoorAngleLimit;          // 0x04
    u8 m_pad08[0x58];               // 0x08..0x5F
    CVector m_vecVelocity;          // 0x60..0x6B
    u8 m_pad6C[0x04];               // 0x6C..0x6F
    CVector m_vecAcceleration;      // 0x70..0x7B
    u8 m_pad7C[0x34];               // 0x7C..0xAF
    u8 m_bSirenOrAlarm;             // 0xB0
    u8 m_padB1[0x07];               // 0xB1..0xB7
    f32 m_fGasPedal;                // 0xB8
    u8 m_padBC[0x04];               // 0xBC..0xBF
    u8 m_bIsHandbrakeOn;            // 0xC0
    u8 m_padC1;                     // 0xC1
    u8 m_nStatus;                   // 0xC2
    u8 m_nCarHornTimer;             // 0xC3
    u8 m_nCurrentGear;              // 0xC4
    u8 m_padC5[0x03];               // 0xC5..0xC7
    union {
        u64 m_nFlags;               // 0xC8..0xCF
        struct {
            u64 m_nFlagsPad0_34 : 35;
            u64 m_bIsDrowning : 1;  // bit 35
            u64 m_nFlagsPad36_63 : 28;
        };
    };
    u8 m_padD0;                     // 0xD0
    u8 m_abWheelsOnGround[4];       // 0xD1..0xD4
    u8 m_padD5[0x03];               // 0xD5..0xD7
    union {
        s32 m_aWheelState[4];       // 0xD8..0xE7
        struct {
            s32 m_nFrontLeftWheelState;   // 0xD8
            s32 m_nRearLeftWheelState;    // 0xDC
            s32 m_nFrontRightWheelState;  // 0xE0
            s32 m_nRearRightWheelState;   // 0xE4
        };
    };
    u8 m_padE8[0x160 - 0xE8];       // 0xE8..0x15F
    u8 m_nSurfaceTouched;           // 0x160
    u8 m_pad161[0xE7];              // 0x161..0x247
    f32 m_fHealth;                  // 0x248
    u8 m_pad24C[0x64];              // 0x24C..0x2AF
    cVehicleDoorAudioState m_aDoors[6]; // 0x2B0..0x36F
    u8 m_pad370[0x08];              // 0x370..0x377
    u8 m_anDoorStatus[6];           // 0x378..0x37D
    u8 m_pad37E[0x02];              // 0x37E..0x37F
};

struct cVehicleAudioHandling {
    u8 m_pad00[0x03];               // 0x00..0x02
    s8 m_nUnk03;                    // 0x03
    u8 m_nUnk04;                    // 0x04
    u8 m_pad05[0x05];               // 0x05..0x09
    u8 m_aUnk0A[4];                 // 0x0A..0x0D
    u8 m_pad0E[0x6A];               // 0x0E..0x77
    cVehicleAudioState* m_pAudioState; // 0x78
    u8 m_pad7C[0x08];               // 0x7C..0x83
    VehicleTypeCheckFunc* m_pTypeCheckTable; // 0x84
    u8 m_pad88[0xBC];               // 0x88..0x143
    cVehicleDoorHandling m_aDoorHandling[6]; // 0x144..0x1A3
};

struct cAudioManager {
    u8 m_bIsInitialised;          // 0x00
    u8 m_bIsSurround;             // 0x01
    u8 m_bUnk02;                  // 0x02
    u8 m_bReduceReleasingPriority; // 0x03
    u8 m_nActiveSamples;          // 0x04
    u8 m_bUnk05;                  // 0x05
    u8 m_bDynamicAcousticModelingStatus; // 0x06
    u8 m_nChannelOffset;          // 0x07
    f32 m_fSpeedOfSound;          // 0x08
    u8 m_bTimerJustReset;         // 0x0C
    u8 pad0D[3];                  // 0x0D..0x0F
    u32 m_nTimer;                 // 0x10
    u32 m_nUnk14;                 // 0x14
    u8 pad18[0x18];               // 0x18..0x2F
    tSound m_sQueueSample;        // 0x30..0x8F
    u8 m_nActiveQueue;            // 0x90
    u8 pad91[0x0F];               // 0x91..0x9F
    tSound m_aRequestedQueue[2][0x25]; // 0xA0..0x1C5F
    u8 m_aRequestedOrderList[2][0x25]; // 0x1C60
    u8 m_nRequestedCount[2];      // 0x1CAA
    u8 pad1CAC[0x04];             // 0x1CAC..0x1CAF
    tSound m_asActiveSamples[0x25]; // 0x1CB0..0x2A8F
    tAudioEntity m_asAudioEntities[250]; // 0x2A90
    u32 m_aAudioEntityOrderList[250]; // 0x6140
    u32 m_nActiveEntities;        // 0x6528
    u8 pad652C[4];                // 0x652C..0x652F
    CVectorPad m_avecReflectionsPos[5];    // 0x6530..0x657F
    f32 m_afReflectionsDistances[5];       // 0x6580..0x6593
    s32 m_anScriptObjectEntityIndices[40]; // 0x6594..0x6633
    s32 m_nScriptObjectEntityTotal; // 0x6634
    u8 m_bUnk6638;                // 0x6638
    u8 m_pad6639[0x6650 - 0x6639]; // 0x6639..0x664F
    cPedComments m_sPedComments;  // 0x6650..0x6E07
    s32 m_nPoliceChannelEntity;   // 0x6E08
    cPoliceRadioQueue m_sPoliceRadioQueue; // 0x6E0C..0x6EFF
    cAMCrime m_aCrimes[10];       // 0x6F00..0x70DF
    u8 pad70E0[4];                // 0x70E0..0x70E3
    s32 m_nLastAudioEntity;       // 0x70E4..0x70E7
    u8 pad70E8[8];                // 0x70E8..0x70EF
    u8 m_aAudio70F0[13][0x40];    // 0x70F0..0x742F
    u8 pad7430[0x40];             // 0x7430..0x746F
    u8 m_aAudio7470[13][0x40];    // 0x7470..0x77AF
    u8 pad77B0[0x50];             // 0x77B0..0x77FF
    u8 m_aAudio7800[0x40];        // 0x7800..0x783F
    u8 pad7840[0xA5];             // 0x7840..0x78E4
    u8 m_abMissionAudioPhoneCall[5]; // 0x78E5..0x78E9
    u8 pad78EA[5];                // 0x78EA..0x78EE
    u8 m_nGlobalSfxVolumeMultiplier; // 0x78EF
    u32 m_anRandomTable[5];       // 0x78F0
    u8 m_nTimeSpent;              // 0x7904
    u8 m_bIsPaused;               // 0x7905
    u8 m_bWasPaused;              // 0x7906
    u8 pad7907;                   // 0x7907
    u32 m_FrameCounter;           // 0x7908
    u32 m_nUnk790C;               // 0x790C
    u32 m_nUnk7910;               // 0x7910
    u8 pad7914[0x0C];             // 0x7914..0x791F
    tAudioScriptQueueEntry m_aScriptSoundQueue[10];   // 0x7920..0x7AFF
    tAudioScriptOneShotSlot m_aScriptOneShotSlots[15]; // 0x7B00..0x7BB3
    u32 m_nUnk7BB4;               // 0x7BB4

    void Initialise() __asm__("FUN_002a6330");
    void Terminate() __asm__("FUN_002a6458");
    void Service() __asm__("FUN_002a6538");
    s32 CreateEntity(s32 type, void* entity) __asm__("FUN_002a65f8");
    void DestroyEntity(s32 id) __asm__("FUN_002a68c0");
    void SetEntityStatus(s32 id, u8 status) __asm__("FUN_002a69a8");
    void SetAudioFlag4(u8 value) __asm__("FUN_002a6c10");
    void SetAudioFlag5(u8 value) __asm__("FUN_002a6c38");
    void SetAudioFlag6(u8 value) __asm__("FUN_002a6c60");
    void SetAudioFlag7(u8 value) __asm__("FUN_002a6c88");
    void QueueScriptSound(u8 soundId, const CVectorPad& pos, s32 owner) __asm__("FUN_002a66d0");
    s32 IsScriptSoundPlaying(u32 soundId, const CVectorPad& pos, s32 owner) __asm__("FUN_002a6740");
    void AddScriptOneShot(u32 soundId, u32 owner) __asm__("FUN_002a67e8");
    s32 IsScriptOneShotPlaying(u32 soundId, u32 owner) __asm__("FUN_002a6838");
    void DMAudio_PlayOneShot(f32 volume, f32 pitch, s32 audioEntity, u16 soundId) __asm__("FUN_002a69e0");
    void PlayOneShot(f32 volume, f32 pitch, s32 audioEntity, u16 soundId) __asm__("FUN_002a69e0");
    void ResetTimers(u32 time) __asm__("FUN_002a6cb0");
    void DestroyAllGameCreatedEntities() __asm__("FUN_002a6e18");
    void ServiceSoundEffects() __asm__("FUN_002a6ed0");
    u8 ComputeVolume(u8 emittingVolume, f32 maxDistance, f32 distance) __asm__("FUN_002a7120");
    void TranslateEntity(const CVector* in, CVector* out) __asm__("FUN_002a71c0");
    s32 ComputeFrontRearMix(f32 dist, CVector* vec) __asm__("FUN_002a72c8");
    s32 ComputePan(f32 dist, CVector* vec) __asm__("FUN_002a7370");
    u32 ComputeDopplerEffectedFrequency(u32 oldFreq, f32 position1, f32 position2, f32 speedMultiplier) __asm__("FUN_002a7410");
    s32 RandomDisplacement(u32 seed) __asm__("FUN_002a7560");
    void InterrogateAudioEntities() __asm__("FUN_002a75d8");
    void DoPoliceRadioCrackle();
    void InitialisePoliceRadio() __asm__("FUN_0027f1e8");
    void ResetPoliceRadio();
    s32 SetupCrimeReport() __asm__("func_0027F3D0");
    void AgeCrimes() __asm__("FUN_0027ff60");
    void ReportCrime(s32 type, const CVectorPad& pos);
    void PlaySuspectLastSeen(f32 x, f32 y, f32 z);
    void AddSampleToRequestedQueue(u8 lcsFlag) __asm__("FUN_002a7658");
    void AddDetailsToRequestedOrderList(u8 sample) __asm__("FUN_002a78b0");
    void AddReflectionsToRequestedQueue() __asm__("FUN_002a7998");
    void UpdateReflections() __asm__("FUN_002a7cc8");
    void AddReleasingSounds() __asm__("FUN_002a8218");
    void ProcessActiveQueues() __asm__("FUN_002a84c0");
    void ClearRequestedQueue() __asm__("FUN_002a8e70");
    void ClearActiveSamples() __asm__("FUN_002a8ec8");
    void GenerateIntegerRandomNumberTable() __asm__("FUN_002a8f90");
    s32 LoadBankIfNecessary(u8 bank) __asm__("FUN_002a8fd8");
    void DirectlyEnqueueSample(u32 sample, u8 bank, u32 counter, u32 priority, u32 freq, u8 volume, u8 framesToPlay, u32 notStereo = 0) __asm__("FUN_002a9030");
    void ProcessVehicle(CVehicle* veh) __asm__("FUN_00356448");
    void UpdateGasPedalAudio(CVehicle* veh, s32 vehType) __asm__("FUN_00356808");
    s32 ProcessVehicleEngine(cVehicleParams& params) __asm__("FUN_003568c8");
    s32 ProcessReverseGear(cVehicleParams& params) __asm__("FUN_003573e8");
    s32 ProcessVehicleRoadNoise(cVehicleParams& params) __asm__("FUN_00357d90");
    s32 ProcessVehicleSkidding(cVehicleParams& params) __asm__("FUN_003578e0");
    f32 GetVehicleDriveWheelSkidValue(CVehicle* veh, s32 wheelState, f32 gasPedalAudio, cTransmission* transmission, f32 velocityChange) __asm__("FUN_00357658");
    f32 GetVehicleNonDriveWheelSkidValue(CVehicle* veh, s32 wheelState, cTransmission* transmission, f32 velocityChange) __asm__("FUN_00357818");
    s32 ProcessEngineDamage(cVehicleParams& params) __asm__("FUN_00358110");
    s32 ProcessVehicleDoors(cVehicleParams& params) __asm__("FUN_00358358");
    s32 ProcessVehicleBurstTyre(cVehicleParams& params) __asm__("FUN_00358628");
    s32 ProcessVehicleHorn(cVehicleParams& params) __asm__("FUN_003589b0");
    s32 ProcessVehicleSirenOrAlarm(cVehicleParams& params) __asm__("FUN_00358d18");
    void GetPhrase(s32* phrase, void* prevPhrase, u32 sample, s32 maxOffset) __asm__("FUN_001c87d8");
    s32 GetGenericMaleTalkSfx(CPed* ped, u16 sound) __asm__("FUN_001c2d08");
    s32 GetGenericFemaleTalkSfx(CPed* ped, u16 sound) __asm__("FUN_001c2de0");
};

struct CSfxCtrl {
    s32 unk00[2];                 // 0x00
    s32 unk08;                    // 0x08
    u32 unk0c[2];                 // 0x0C
    u32 unk14[2];                 // 0x14
    s32 unk1c[2];                 // 0x1C
    s32 sampleId[44];             // 0x24
    u32 unkD4[44];                // 0xD4
    s32 unk184[44];               // 0x184
    s32 unk234[44];               // 0x234
    s32 freq[44];                 // 0x2E4
    s32 pan[44];                  // 0x394
    s32 vol[44];                  // 0x444
    u8 pad4f4[0x5A4 - 0x4F4];     // 0x4F4
};

extern "C" {
#ifdef NON_MATCHING
    extern cAudioManager AudioManager __asm__("D_00514A90");
#else
    extern u8 AudioManager[] __asm__("D_00514A90");
#endif
    extern u8 DMAudio[] __asm__("D_00520D60");
}

#endif
