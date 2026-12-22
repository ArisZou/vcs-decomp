#ifndef CEMPIREAIRCRAFT_H
#define CEMPIREAIRCRAFT_H

#include "CAutomobile.h"

struct CEmpireAircraft : public CAutomobile {
    union {
        u32 m_nFlags820;        // 0x820 (bits 8/9 cleared on construction)
        struct {
            u8 m_nFlags820Low;  // 0x820
            u8 m_pad821[3];     // 0x821..0x823
        };
    };
    f32 m_fGunYaw;              // 0x824
    f32 m_fGunPitch;            // 0x828
    f32 m_fGunRoll;             // 0x82C
    f32 m_fPropSpeed;           // 0x830
    u32 m_nUnk834;              // 0x834
    f32 m_fRotorAngle;          // 0x838
    f32 m_fTailRotorAngle;      // 0x83C
    f32 m_fUnk840;              // 0x840
    f32 m_fUnk844;              // 0x844
    f32 m_fUnk848;              // 0x848
    f32 m_fUnk84C;              // 0x84C
    u8 m_nUnk850;               // 0x850
    u8 m_nActiveSlots;          // 0x851 (init 4)
    u8 m_aSlotTimers[4];        // 0x852..0x855
    u8 m_pad856[0x02];          // 0x856..0x857
    f32 m_aTrackHistoryX[6];    // 0x858..0x86F
    f32 m_aTrackHistoryY[6];    // 0x870..0x887
    s32 m_nLastHistoryUpdate;   // 0x888
    f32 m_fTrackPosX;           // 0x88C
    f32 m_fTrackPosY;           // 0x890
    f32 m_fTrackPosZ;           // 0x894
    f32 m_fTrackCloseness;      // 0x898
    s32 m_nDeliveryTimer;       // 0x89C
    s32 m_nNextDropoffTime;     // 0x8A0
    u8 m_nUnk8A4;               // 0x8A4
    u8 m_bTrackTarget;          // 0x8A5
    u8 m_pad8A6[0x02];          // 0x8A6..0x8A7
    f32 m_fSpawnTimer;          // 0x8A8
    s32 m_nUnk8AC;              // 0x8AC
    s32 m_nTrackProgress;       // 0x8B0
    u8 m_pad8B4[0x0C];          // 0x8B4..0x8BF

    CEmpireAircraft* Construct(s32 modelIndex, u8 createdBy) __asm__("FUN_002e62e8");
    void ProcessControl() __asm__("FUN_002e64b8");
    void ProcessControlInputs(u8 padNum) __asm__("FUN_002e7068");
    void PreRender() __asm__("FUN_002e8aa0");
    void Render() __asm__("FUN_002e9970");
    void BlowUpCar(CEntity* culprit) __asm__("FUN_002eabb8");
};

#endif /* CEMPIREAIRCRAFT_H */
