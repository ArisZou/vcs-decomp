#include "common.h"
#include "General.h"

static inline f32 SqrtF(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 DelayF(f32 x) {
    __asm__("nop" : "+f"(x));
    return x;
}

static inline f32 MinF(f32 a, f32 b) {
    f32 res;
    __asm__("min.s\t%0,%1,%2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}

extern "C" {
    f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648");
    f32 fmodf(f32 x, f32 y) __asm__("FUN_0044a8e8");
    f32 FloorF(f32 x) __asm__("FUN_0044a1e8");

    f32 CGeneral_GetAngleBetweenPoints(f32 x1, f32 y1, f32 x2, f32 y2) __asm__("FUN_003690b0");
    f32 FUN_003690e0(f32 angle);
    f32 NormaliseAngle(f32 angle) __asm__("FUN_00369178");
    u16 FUN_00369258(f32 x, f32 y);
}

#ifdef NON_MATCHING
f32 CGeneral::GetAngleBetweenPoints(f32 x1, f32 y1, f32 x2, f32 y2) {
    return CVectorAtan2(x2 - x1, y1 - y2) * 57.295776f;
}
#else
extern "C" f32 FUN_003690b0(f32 x1, f32 y1, f32 x2, f32 y2) {
    return CVectorAtan2(x2 - x1, y1 - y2) * 57.295776f;
}
#endif

f32 FUN_003690e0(f32 angle) {
    register f32 hi __asm__("$f1") = 180.0f;
    while (angle >= hi) {
        f32 step = 360.0f;
        __asm__("nop" : "+f"(step));
        angle -= step;
    }
    register f32 lo __asm__("$f1") = -180.0f;
    __asm__("nop" : "+f"(lo));
    while (angle < lo) {
        f32 step = 360.0f;
        __asm__("nop" : "+f"(step));
        angle += step;
    }
    return angle;
}

#ifdef NON_MATCHING
f32 CGeneral::LimitRadianAngle(f32 angle) {
    if (angle < -3.1415927f || angle >= 3.1415927f) {
        if (angle < -25.0f) {
            angle = -25.0f;
        } else if (angle > 25.0f) {
            angle = 25.0f;
        }
        angle = fmodf(angle, 6.2831855f);
        if (angle < -3.1415927f) {
            angle += 6.2831855f;
        }
        if (angle >= 3.1415927f) {
            angle -= 6.2831855f;
        }
    }
    return angle;
}
#else
extern "C" f32 FUN_00369178(f32 angle) {
    if (angle < -3.1415927f || angle >= DelayF(3.1415927f)) {
        f32 negLimit = DelayF(-25.0f);
        if (angle < negLimit) {
            angle = negLimit;
        } else {
            angle = MinF(angle, DelayF(25.0f));
        }
        angle = fmodf(angle, 6.2831855f);
        if (angle < -3.1415927f) {
            angle += 6.2831855f;
        }
        if (angle >= DelayF(3.1415927f)) {
            angle -= 6.2831855f;
        }
    }
    return angle;
}
#endif

#ifdef NON_MATCHING
u16 CGeneral::GetNodeHeadingFromVector(f32 x, f32 y) {
    f32 angle = CVectorAtan2(-x, y);
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    angle = (6.2831855f - angle) + 0.3926991f;
    if (angle >= 6.2831855f) {
        angle -= 6.2831855f;
    }
    return static_cast<u16>(static_cast<s32>(FloorF(angle * 1.2732395f)));
}
#else
u16 FUN_00369258(f32 x, f32 y) {
    f32 angle = CVectorAtan2(-x, y);
    if (angle < 0.0f) {
        angle = angle + DelayF(6.2831855f);
    }
    angle = 6.2831855f - angle;
    angle = angle + 0.3926991f;
    if (angle >= 6.2831855f) {
        angle = angle - 6.2831855f;
    }
    return (u16)(s32)FloorF(angle * 1.2732395f);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (div.s hazard nop/scheduling diff only)
bool CGeneral::SolveQuadratic(f32 a, f32 b, f32 c, f32& root1, f32& root2) {
    f32 discriminant = b * b - a * (c * 4.0f);
    if (discriminant < 0.0f) {
        return false;
    }
    f32 discriminantSqrt = SqrtF(discriminant);
    root2 = ((-b + discriminantSqrt) * 0.5f) / a;
    root1 = ((-b - discriminantSqrt) * 0.5f) / a;
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/general", FUN_003692f0);
#endif
