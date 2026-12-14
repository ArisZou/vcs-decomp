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
    u64 flagsPad : 57;          // 0x48 bits 7..63
    u8 unk50[0x24];             // 0x50..0x73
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

    static void Init();
    static void Update();
    static void RenderReflections();
    static void RegisterCorona(u32 id, u8 red, u8 green, u8 blue, u8 alpha,
        const CVectorPad& coors, f32 size, f32 drawDist, u8 type,
        u8 flareType, u8 reflection, u8 LOScheck, u8 drawStreak, f32 someAngle,
        s32 useNearDist, f32 nearDist, void* pAttachedTo);
    static void RegisterCorona(u32 id, u8 red, u8 green, u8 blue, u8 alpha,
        const CVectorPad& coors, f32 size, f32 drawDist, void* tex,
        u8 flareType, u8 reflection, u8 LOScheck, u8 drawStreak, f32 someAngle,
        s32 useNearDist, f32 nearDist, void* pAttachedTo);
    static void UpdateCoronaCoors(u32 id, const CVectorPad& coors, f32 drawDist, f32 someAngle);
    static void DoSunAndMoon();
};
