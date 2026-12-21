#ifndef CWEATHER_H
#define CWEATHER_H

#include "common.h"

class CWeather {
public:
    static f32 WetRoads __asm__("D_004CD13C");
    static f32 Rain __asm__("D_004CD144");
    static f32 SunGlare __asm__("D_004CD434");
    static f32 InterpolationValue __asm__("D_004CD2F0");
    static s32 bScriptsForceRain __asm__("D_004CD2F4");
};

#endif /* CWEATHER_H */
