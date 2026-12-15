#ifndef CWEATHER_H
#define CWEATHER_H

#include "common.h"

class CWeather {
public:
    static f32 WetRoads __asm__("D_004CD13C");
    static f32 SunGlare __asm__("D_004CD434");
};

#endif /* CWEATHER_H */
