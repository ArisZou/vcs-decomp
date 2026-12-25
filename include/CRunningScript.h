#ifndef CRUNNINGSCRIPT_H
#define CRUNNINGSCRIPT_H

#include "common.h"
#include "CRect.h"
#include "CRGBA.h"

struct intro_script_rectangle {
    CRect m_sRect;          // 0x00..0x0F
    CRGBA m_sColor;         // 0x10..0x13
    u8 m_bIsUsed;           // 0x14
    u8 m_bBeforeFade;       // 0x15
    s16 m_nTextureId;       // 0x16
};

struct intro_text_line {
    CRGBA m_sColor;                 // 0x00
    CRGBA m_sBackgroundColor;       // 0x04
    f32 m_fScaleX;                  // 0x08
    f32 m_fScaleY;                  // 0x0C
    f32 m_fWrapX;                   // 0x10
    f32 m_fCenterSize;              // 0x14
    u8 m_nFont;                     // 0x18
    u8 m_pad19[3];                  // 0x19
    f32 m_fAtX;                     // 0x1C
    f32 m_fAtY;                     // 0x20
    u32 m_bJustify : 1;             // 0x24 bit 0
    u32 m_bCentered : 1;            // 0x24 bit 1
    u32 m_bBackground : 1;          // 0x24 bit 2
    u32 m_bBackgroundOnly : 1;      // 0x24 bit 3
    u32 m_bTextProportional : 1;    // 0x24 bit 4
    u32 m_bTextBeforeFade : 1;      // 0x24 bit 5
    u32 m_bRightJustify : 1;        // 0x24 bit 6
    u16 m_Text[64];                 // 0x26..0xA5
    u8 m_padA6[2];                  // 0xA6..0xA7
};

struct CScriptCommandDef {
    u8 m_nPad00[0xB0];
    const char* m_pNameA;
    const char* m_pNameB;
};

struct CScriptCommandParam {
    u16 m_nSize;
    u8 m_nCommand;
    u8 m_nPad03;
    s32 m_nParam0;
    u32 m_nParam1;
} __attribute__((packed));

class CRunningScript {
public:
    CRunningScript* m_pNext;
    CRunningScript* m_pPrev;
    s32 m_nId;
    u32 m_nUnused0C;
    u32 m_nIp;
    u32 m_anStack[16];
    s32 m_anLocalVariables[106];
    s32 m_nLocalsPointer;
    u32 m_nWakeTime;
    u16 m_nStackPointer;
    u16 m_nAndOrState;
    u8 m_bIsActive;
    u8 m_bCondResult;
    u8 m_bIsMissionScript;
    u8 m_bSkipWakeTime;
    u8 m_bNotFlag;
    u8 m_bDeatharrestEnabled;
    u8 m_bDeatharrestExecuted;
    char m_abScriptName[8];
    u8 m_bMissionFlag;

    void CollectParameters(u32* pIp, s16 count, void* params) __asm__("FUN_00254b90");
    void* GetPointerToScriptVariable(u32* pIp, s16 type) __asm__("FUN_00255168");

    inline void UpdateCompareFlag(bool flag) {
        if (m_bNotFlag) {
            flag = !flag;
        }
        if (m_nAndOrState == 0) {
            m_bCondResult = flag;
            return;
        }
        if (m_nAndOrState-- <= 8) {
            m_bCondResult = m_bCondResult && flag;
            return;
        }
        m_bCondResult = m_bCondResult ? 1 : (u8)flag;
        if (m_nAndOrState < 21) {
            m_nAndOrState = 0;
        }
    }
};

struct tUsedObject {
    char name[24];
    s32 index;
};

#endif
