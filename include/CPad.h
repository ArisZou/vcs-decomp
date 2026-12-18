#ifndef CPAD_H
#define CPAD_H

#include "common.h"

struct CControllerState {
    u8 pad00[0x0A];               // 0x00..0x09
    s16 Cross;                    // 0x0A..0x0B
    u8 pad0C[0x24];               // 0x0C..0x2F
};

struct CPad {
    union {
        u8 pad00[0x92];           // 0x00..0x91
        struct {
            CControllerState NewState; // 0x00..0x2F
            CControllerState OldState; // 0x30..0x5F
            u8 pad60[0x32];            // 0x60..0x91
        };
    };
    s16 Mode;                     // 0x92
    u8 pad94[0x02];               // 0x94..0x95
    u16 DisablePlayerControls;    // 0x96..0x97
    u8 bApplyBrakes;              // 0x98
    u8 pad99[0xCC - 0x99];        // 0x99..0xCB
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
    s32 GetSteeringLeftRight(void) __asm__("FUN_002852c0");
    s32 GetSteeringUpDown(void) __asm__("FUN_00285460");
    s32 CarGunJustDown(void) __asm__("FUN_00285f40");
    s32 GetCarGunLeftRight(s32 unk = 0) __asm__("FUN_00285600");
    s32 GetCarGunUpDown(void) __asm__("FUN_00285518");
    bool HornJustDown(void) __asm__("FUN_00285e80");
    s32 GetHandBrake(void) __asm__("FUN_00285fa0");
    s16 GetBrake(void) __asm__("FUN_00286030");
    s32 GetExitVehicle(void) __asm__("FUN_002860b0");
    s16 GetAccelerate(void) __asm__("FUN_002861d0");
};

#endif
