#ifndef CPOINTLIGHTS_H
#define CPOINTLIGHTS_H

#include "common.h"
#include "CVector.h"

class CPointLights {
public:
    enum {
        LIGHT_POINT = 0,
        LIGHT_DIRECTIONAL,
        LIGHT_DARKEN,
        LIGHT_FOGONLY_ALWAYS,
        LIGHT_FOGONLY
    };

    enum {
        FOG_NONE = 0,
        FOG_NORMAL,
        FOG_ALWAYS
    };

    static void AddLight(u8 type, const CVectorPad& coors, const CVectorPad& dir,
        f32 radius, f32 red, f32 green, f32 blue, u8 fogType,
        bool castExtraShadows) __asm__("FUN_0040e1d0");
};

#endif /* CPOINTLIGHTS_H */
