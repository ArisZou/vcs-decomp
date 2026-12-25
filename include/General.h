#ifndef CGENERAL_H
#define CGENERAL_H

#include "common.h"

class CGeneral {
public:
    static f32 GetAngleBetweenPoints(f32 x1, f32 y1, f32 x2, f32 y2) __asm__("FUN_003690b0");
    static f32 LimitAngle(f32 angle) __asm__("FUN_003690e0");
    static f32 NormaliseAngle(f32 angle) __asm__("FUN_00369178");
    static f32 LimitRadianAngle(f32 angle) __asm__("FUN_00369178");
    static u16 GetNodeHeadingFromVector(f32 x, f32 y) __asm__("FUN_00369258");
    static bool SolveQuadratic(f32 a, f32 b, f32 c, f32& root1, f32& root2) __asm__("FUN_003692f0");
    static u32 GetRandomNumber(void) __asm__("FUN_00408058");
};

extern "C" {
    f32 RandFloat01(void) __asm__("FUN_004080b8");
}

#endif /* CGENERAL_H */
