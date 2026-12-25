#pragma once

#include "common.h"
#include "CVector.h"

struct CRegisteredCorona {
    void* m_pAttachedTo;        // 0x00
    u32 pad04[3];               // 0x04..0x0F
    CVectorPad coors;           // 0x10..0x1F
    u32 id;                     // 0x20
    u32 lastLOScheck;           // 0x24
    void* texture;              // 0x28
    f32 size;                   // 0x2C
    f32 someAngle;              // 0x30
    f32 drawDist;               // 0x34
    f32 nearDist;               // 0x38
    f32 heightAboveRoad;        // 0x3C
    u8 red;                     // 0x40
    u8 green;                   // 0x41
    u8 blue;                    // 0x42
    u8 alpha;                   // 0x43
    u8 fadeAlpha;               // 0x44
    u8 registeredThisFrame;     // 0x45
    u8 flareType;               // 0x46
    u8 reflection;              // 0x47
    u64 LOScheck : 1;           // 0x48 bit 0
    u64 offScreen : 1;          // 0x48 bit 1
    u64 firstUpdate : 1;        // 0x48 bit 2
    u64 drawStreak : 1;         // 0x48 bit 3
    u64 sightClear : 1;         // 0x48 bit 4
    u64 useNearDist : 1;        // 0x48 bit 5
    u64 renderReflection : 1;   // 0x48 bit 6
    s16 prevX[6];               // 0x4A..0x55
    s16 prevY[6];               // 0x56..0x61
    u8 prevRed[6];              // 0x62..0x67
    u8 prevGreen[6];            // 0x68..0x6D
    u8 prevBlue[6];             // 0x6E..0x73
    u32 hasValue[6];            // 0x74..0x8B
    u32 unk8C;                  // 0x8C..0x8F

    void Update();
};

class CCoronas {
public:
    enum {
        SUN_CORE = 1,
        SUN_CORONA = 2
    };
    enum {
        TYPE_STAR = 0,
        TYPE_NORMAL,
        TYPE_MOON,
        TYPE_REFLECT,
        TYPE_HEADLIGHT,
        TYPE_HEX,
        TYPE_CIRCLE,
        TYPE_RING,
        TYPE_STREAK
    };
    enum {
        FLARE_NONE = 0,
        FLARE_SUN,
        FLARE_HEADLIGHTS
    };
    enum {
        REFLECTION_OFF = 0,
        REFLECTION_ON
    };
    enum {
        LOSCHECK_OFF = 0,
        LOSCHECK_ON
    };
    enum {
        STREAK_OFF = 0,
        STREAK_ON
    };

    static f32 LightsMult __asm__("D_004878A0");

    static void Init();
    static void Update();
    static void Render();
    static void RenderReflections();
    static void RenderSunReflection();
    static void RegisterCorona(u32 id, u8 red, u8 green, u8 blue, u8 alpha,
        const CVectorPad& coors, f32 size, f32 drawDist, u8 type,
        u8 flareType, u8 reflection, u8 LOScheck, u8 drawStreak, f32 someAngle,
        s32 useNearDist, f32 nearDist, void* pAttachedTo) __asm__("FUN_0027dd10");
    static void RegisterCorona(u32 id, u8 red, u8 green, u8 blue, u8 alpha,
        const CVectorPad& coors, f32 size, f32 drawDist, void* tex,
        u8 flareType, u8 reflection, u8 LOScheck, u8 drawStreak, f32 someAngle,
        s32 useNearDist, f32 nearDist, void* pAttachedTo) __asm__("FUN_0027dd80");
    static void UpdateCoronaCoors(u32 id, const CVectorPad& coors, f32 drawDist, f32 someAngle);
    static void DoSunAndMoon();
};
