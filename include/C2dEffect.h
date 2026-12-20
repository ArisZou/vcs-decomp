#ifndef C2DEFFECT_H
#define C2DEFFECT_H

#include "common.h"
#include "CRGBA.h"
#include "CVector.h"

enum {
    EFFECT_LIGHT = 0,
    EFFECT_PARTICLE,
    EFFECT_ATTRACTOR,
    EFFECT_PED_ATTRACTOR,
    EFFECT_SUNGLARE
};

enum {
    LIGHT_ON = 0,
    LIGHT_ON_NIGHT,
    LIGHT_FLICKER,
    LIGHT_FLICKER_NIGHT,
    LIGHT_FLASH1,
    LIGHT_FLASH1_NIGHT,
    LIGHT_FLASH2,
    LIGHT_FLASH2_NIGHT,
    LIGHT_FLASH3,
    LIGHT_FLASH3_NIGHT,
    LIGHT_RANDOM_FLICKER,
    LIGHT_RANDOM_FLICKER_NIGHT,
    LIGHT_SPECIAL,
    LIGHT_BRIDGE_FLASH1,
    LIGHT_BRIDGE_FLASH2
};

enum {
    LIGHTFLAG_LOSCHECK = 1,
    LIGHTFLAG_FOG_NORMAL = 2,
    LIGHTFLAG_FOG_ALWAYS = 4,
    LIGHTFLAG_HIDE_OBJECT = 8,
    LIGHTFLAG_LONG_DIST = 16,
    LIGHTFLAG_FOG = (LIGHTFLAG_FOG_NORMAL | LIGHTFLAG_FOG_ALWAYS)
};

struct C2dEffect {
    struct Light {
        f32 dist;           // 0x18
        f32 range;          // 0x1C
        f32 size;           // 0x20
        f32 shadowSize;     // 0x24
        u8 lightType;       // 0x28
        u8 roadReflection;  // 0x29
        u8 flareType;       // 0x2A
        u8 shadowIntensity; // 0x2B
        u8 flags;           // 0x2C
        u8 pad2D[3];        // 0x2D..0x2F
        void* corona;       // 0x30
        void* shadow;       // 0x34
    };

    struct Attractor {
        CVector dir;        // 0x18..0x23
        s8 type;            // 0x24
        u8 probability;     // 0x25
    };

    struct PedAttractor {
        CVector queueDir;   // 0x18..0x23
        CVector useDir;     // 0x24..0x2F
        u8 type;            // 0x30
    };

    CVectorPad pos;         // 0x00..0x0F
    CRGBA col;              // 0x10..0x13
    u8 type;                // 0x14
    union {
        Light light;        // 0x18..0x37
        Attractor attractor;
        PedAttractor pedattr;
    };
    u32 pad38[2];           // 0x38..0x3F
};

#endif /* C2DEFFECT_H */
