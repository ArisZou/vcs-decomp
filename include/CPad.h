#ifndef CPAD_H
#define CPAD_H

#include "common.h"

struct CControllerState {
    s16 LeftStickX;               // 0x00..0x01
    s16 LeftStickY;               // 0x02..0x03
    s16 RightStickX;              // 0x04..0x05
    s16 RightStickY;              // 0x06..0x07
    s16 LeftShoulder1;            // 0x08..0x09 (L1)
    s16 LeftShoulder2;            // 0x0A..0x0B (L2)
    s16 RightShoulder1;           // 0x0C..0x0D (R1)
    s16 RightShoulder2;           // 0x0E..0x0F (R2)
    s16 DPadUp;                   // 0x10..0x11
    s16 DPadDown;                 // 0x12..0x13
    s16 DPadLeft;                 // 0x14..0x15
    s16 DPadRight;                // 0x16..0x17
    s16 m_pad18[4];               // 0x18..0x1F
    s16 Start;                    // 0x20..0x21
    s16 Select;                   // 0x22..0x23
    s16 Square;                   // 0x24..0x25
    s16 Triangle;                 // 0x26..0x27
    s16 Cross;                    // 0x28..0x29
    s16 Circle;                   // 0x2A..0x2B
    s16 LeftShock;                // 0x2C..0x2D (L3)
    s16 RightShock;               // 0x2E..0x2F (R3)
};

struct CPad {
    union {
        u8 pad00[0x92];           // 0x00..0x91
        struct {
            u8 m_pad00[2];             // 0x00..0x01
            CControllerState NewState; // 0x02..0x31
            CControllerState OldState; // 0x32..0x61
            u8 pad62[0x92 - 0x62];     // 0x62..0x91
        };
    };
    s16 Mode;                     // 0x92
    u8 pad94[0x02];               // 0x94..0x95
    u16 DisablePlayerControls;    // 0x96..0x97
    u8 bApplyBrakes;              // 0x98
    u8 ShakeFreq;                 // 0x99
    bool bHornHistory[8];         // 0x9A..0xA1
    u8 iCurrHornHistory;          // 0xA2
    u8 padA3[0xB4 - 0xA3];        // 0xA3..0xB3
    u32 m_nLastInputTime;         // 0xB4..0xB7
    u8 padB8[0xCC - 0xB8];        // 0xB8..0xCB
    f32 m_fSensitivityX;          // 0xCC (default 1.05f)
    f32 m_fSensitivityY;          // 0xD0 (default 0.5f)

    static CPad Pads[2] __asm__("D_005147A8");
    static s32 bHasPlayerCheated __asm__("D_00487A54");
    static s32 bInvertLook4Pad __asm__("D_00487A5C");
    static s32 bDisplayNoControllerMessage __asm__("D_004CD338");
    static s32 bObsoleteControllerMessage __asm__("D_004CD33C");
    static s32 bOldDisplayNoControllerMessage __asm__("D_004CD438");

    static void Initialise(void);
    static CPad* GetPad(s32 padNumber) __asm__("FUN_002852a8");
    void Clear(s32 bResetPlayerControls) __asm__("FUN_002837f0");
    void StartShake(s16 nDur, u8 nFreq) __asm__("FUN_00283908");
    s32 GetSteeringLeftRight(void) __asm__("FUN_002852c0");
    s32 GetSteeringUpDown(void) __asm__("FUN_00285460");
    s32 GetLookBehindForCar(void) __asm__("FUN_00285c20");
    s32 GetLookBehindForPed(void) __asm__("FUN_00285dd0");
    s32 GetLookLeft(void) __asm__("FUN_00285940");
    s32 GetLookRight(void) __asm__("FUN_00285ab0");
    s32 GetCarGunFired(void) __asm__("FUN_00285f20");
    s32 CarGunJustDown(void) __asm__("FUN_00285f40");
    s32 GetCarGunLeftRight(s32 unk = 0) __asm__("FUN_00285600");
    s32 GetCarGunUpDown(void) __asm__("FUN_00285518");
    bool GetHorn(void) __asm__("FUN_00285e08");
    bool HornJustDown(void) __asm__("FUN_00285e80");
    s32 GetHandBrake(void) __asm__("FUN_00285fa0");
    s16 GetBrake(void) __asm__("FUN_00286030");
    s32 GetExitVehicle(void) __asm__("FUN_002860b0");
    s32 ExitVehicleJustDown(void) __asm__("FUN_00286100");
    s16 GetAccelerate(void) __asm__("FUN_002861d0");
};

#endif
