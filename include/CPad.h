#ifndef CPAD_H
#define CPAD_H

#include "common.h"

struct CPad {
    u8 pad00[0x92];               // 0x00..0x91
    s16 Mode;                     // 0x92
    u8 pad94[0xCC - 0x94];        // 0x94..0xCB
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
};

#endif
