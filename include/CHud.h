#ifndef CHUD_H
#define CHUD_H

#include "common.h"

enum DRAW_FADE_STATE {
    HUD_WANTED_FADING = 0,
    HUD_ENERGY_FADING,
    HUD_SCORE_FADING,
    HUD_WEAPON_FADING,
};

enum eFadeOperation {
    FADED_OUT = 0,
    START_FADE_OUT,
    FADING_IN,
    FADING_OUT,
    FADE_DISABLED = 5,
};

enum eItems {
    ITEM_NONE = -1,
    ITEM_ARMOUR = 3,
    ITEM_HEALTH = 4,
    ITEM_RADAR = 8,
};

struct CHudFadeBar {
    u8 m_nAlpha;
    u8 m_nState;
    u8 m_nTimer;
};

class CHud {
public:
    static f32 BigMessageInUse[8] __asm__("D_006EDE28");
    static f32 BigMessageX[8] __asm__("D_006EDE48");
    static f32 BigMessageAlpha[8] __asm__("D_006EDE68");
    u8 m_pad00[0x0C];                  // 0x0000..0x000B
    u16* m_pZoneName;                  // 0x000C
    u16* m_pLastZoneName;              // 0x0010
    u16* m_pZoneToPrint;               // 0x0014
    s32 m_nUnk18;                      // 0x0018
    u16 m_Message[256];                // 0x001C
    u8 m_bMessageFlag;                 // 0x021C
    u8 m_pad21D;                       // 0x021D
    u16 m_BigMessage[8][256];          // 0x021E
    u16 m_LastBigMessage[8][256];      // 0x121E
    u16 m_PagerMessage[256];           // 0x221E
    u8 m_pad241E[2];                   // 0x241E
    s32 m_nUnk2420;                    // 0x2420
    s32 m_nUnk2424;                    // 0x2424
    union {
        s32 m_nVehicleState;           // 0x2428 (legacy name used by hud.cpp)
        s32 m_ZoneState;               // 0x2428
    };
    s32 m_bDrawRadar;                  // 0x242C
    s32 m_bHideRadar;                  // 0x2430
    s32 m_bWantsToDrawHud;             // 0x2434
    s16 m_ItemToFlash;                 // 0x2438
    u8 m_pad243A[2];                   // 0x243A
    s32 m_aHudItems[13];               // 0x243C
    u16 m_aHelpText1[256];             // 0x2470..0x266F
    u16 m_aHelpText2[256];             // 0x2670..0x286F
    u16 m_aHelpText3[256];             // 0x2870..0x2A6F
    s32 m_nHelpTimer;                  // 0x2A70
    s32 m_nHelpFadeTimer;              // 0x2A74
    s32 m_nHelpState;                  // 0x2A78
    s32 m_nHelpTime;                   // 0x2A7C
    s32 m_nHelpMode;                   // 0x2A80
    f32 m_fHelpThreshold;              // 0x2A84
    u16* m_pVehicleName;               // 0x2A88
    u16* m_pLastVehicleName;           // 0x2A8C
    s32 m_VehicleNameTimer;            // 0x2A90
    s32 m_VehicleFadeTimer;            // 0x2A94
    union {
        s32 m_nZoneState;              // 0x2A98 (legacy name used by hud.cpp)
        s32 m_VehicleState;            // 0x2A98
    };
    union {
        s32 m_nUnk2A9C;                // 0x2A9C
        u16* m_pVehicleNameToPrint;    // 0x2A9C
    };
    s32 m_nLastTimeEnergyLost;         // 0x2AA0
    s32 m_nEnergyLostTimer;            // 0x2AA4
    s32 m_nEnergyLostFadeTimer;        // 0x2AA8
    s32 m_nEnergyLostState;            // 0x2AAC
    s32 m_nLastDisplayScore;           // 0x2AB0
    s32 m_nDisplayScoreTimer;          // 0x2AB4
    s32 m_nDisplayScoreFadeTimer;      // 0x2AB8
    s32 m_nDisplayScoreState;          // 0x2ABC
    s32 m_nLastWanted;                 // 0x2AC0
    s32 m_nWantedTimer;                // 0x2AC4
    s32 m_nWantedFadeTimer;            // 0x2AC8
    s32 m_nWantedState;                // 0x2ACC
    s32 m_nLastWeapon;                 // 0x2AD0
    s32 m_nWeaponTimer;                // 0x2AD4
    s32 m_nWeaponFadeTimer;            // 0x2AD8
    s32 m_nWeaponState;                // 0x2ADC
    s32 m_nClockState;                 // 0x2AE0
    void* m_Sprites[72];               // 0x2AE4
    CHudFadeBar m_StaminaFade;         // 0x2C04
    CHudFadeBar m_BreathFade;          // 0x2C07
    u16 m_nSpriteBrightness;           // 0x2C0A
    u8 m_HudAlpha;                     // 0x2C0C
    u8 m_nClockTargetHour;             // 0x2C0D
    u8 m_nClockTargetMinute;           // 0x2C0E
    u8 m_pad2C0F;                      // 0x2C0F
    u16 m_nClockTargetDuration;        // 0x2C10
    u8 m_bClockTargetActive;           // 0x2C12
    u8 m_pad2C13;                      // 0x2C13
    s32 m_nUnk2C14;                    // 0x2C14..0x2C17
    s32 m_nHudFadeTimer;               // 0x2C18..0x2C1B
    union {
        u8 m_bUnk2C1C;                 // 0x2C1C (legacy name used by hud.cpp)
        u8 m_nOnscreenLineCount;       // 0x2C1C
    };
    union {
        u8 m_bUnk2C1D;                 // 0x2C1D (legacy name used by hud.cpp)
        u8 m_nBigOnscreenLineCount;    // 0x2C1D
    };
    u8 m_pad2C1E[2];                   // 0x2C1E
    s32 m_nUnk2C20;                    // 0x2C20
    s32 m_nUnk2C24;                    // 0x2C24
    union {
        s32 m_nUnk2C28;                // 0x2C28 (legacy name used by hud.cpp)
        s32 m_nBinocularsMode;         // 0x2C28 (SET_BINOCULARS_MODE)
    };
    union {
        s32 m_nUnk2C2C;                // 0x2C2C (legacy name used by hud.cpp)
        f32 m_fBinocularsFOV;          // 0x2C2C
    };
    s32 m_bShowTopMoney;               // 0x2C30
    s32 m_nClockBeepState;             // 0x2C34

    f32 DrawFadeState(DRAW_FADE_STATE fadingElement, s32 forceFadingIn);
    void Draw();
    void DrawAfterFade();
    void SetMessage(u16* message, u8 flag) __asm__("FUN_0031d8a8");
    void SetBigMessage(u16* message, u16 style);
    u16* GetBigMessage(u16 style) __asm__("FUN_0031da80");
    void SetPagerMessage(u16* message) __asm__("FUN_0031da98");
    s32 DrawMeters();
    void DrawHealthBar(s16 value);
    void DrawArmourBar();
    void DrawMoneyCounter();
    void DrawClock();
    void DrawTimeAndCashNumbers(const char* str, f32 x, f32 y, u8 secondSet);
    void DrawWeaponIcon();
    void SetHudItemState(u8 item, s32 state) __asm__("FUN_0031f430");
    s32 GetUnk2C14() __asm__("FUN_0031f448");
    void SetUnk2C14(s32 val) __asm__("FUN_0031f450");
    void SetHideRadar(s32 hide) __asm__("FUN_0031f458");
    void SetClockTargetHour(u8 hour) __asm__("FUN_0031f460");
    void SetClockTargetMinute(u8 minute) __asm__("FUN_0031f468");
    s32 GetVehicleState() __asm__("FUN_0031f470");
};

extern "C" {
    extern CHud* TheHud __asm__("D_0048F374");
}

#endif /* CHUD_H */
