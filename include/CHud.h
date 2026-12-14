#ifndef CHUD_H
#define CHUD_H

#include "common.h"

class CHud {
public:
    u8 m_pad00[0x1C];                  // 0x0000
    u16 m_HelpMessage[256];            // 0x001C
    u8 m_bHelpMessageFlag;             // 0x021C
    u8 m_pad21D;                       // 0x021D
    u16 m_BigMessage[8][256];          // 0x021E
    u16 m_LastBigMessage[8][256];      // 0x121E
    u16 m_PagerMessage[256];           // 0x221E
    u8 m_pad241E[0x0E];                // 0x241E
    s32 m_bDrawRadar;                  // 0x242C
    s32 m_bHideRadar;                  // 0x2430
    s32 m_bWantsToDrawHud;             // 0x2434
    s16 m_ItemToFlash;                 // 0x2438
    u8 m_pad243A[2];                   // 0x243A
    s32 m_aHudItems[13];               // 0x243C
    u8 m_pad2470[0x640];               // 0x2470
    s32 m_nLastDisplayScore;           // 0x2AB0
    u8 m_pad2AB4[8];                   // 0x2AB4
    s32 m_nDisplayScoreState;          // 0x2ABC
    u8 m_pad2AC0[0x14D];               // 0x2AC0
    u8 m_nClockTargetHour;             // 0x2C0D
    u8 m_nClockTargetMinute;           // 0x2C0E
    u8 m_pad2C0F;                      // 0x2C0F
    u16 m_nClockTargetDuration;        // 0x2C10
    u8 m_bClockTargetActive;           // 0x2C12
    u8 m_pad2C13[0x1D];                // 0x2C13
    s32 m_bShowTopMoney;               // 0x2C30
    s32 m_nClockBeepState;             // 0x2C34

    void SetBigMessage(u16* message, u16 style);
    void DrawMoneyCounter();
    void DrawClock();
};

#endif /* CHUD_H */
