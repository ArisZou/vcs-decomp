#include "common.h"

static inline f32 SqrtF(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

extern "C" {
    f32 FUN_0044a648(f32 y, f32 x);
    f32 FUN_0044a8e8(f32 x, f32 y);
    f32 FUN_0044a1e8(f32 x);

    f32 FUN_003690b0(f32 x1, f32 y1, f32 x2, f32 y2);
    f32 FUN_003690e0(f32 angle);
    f32 FUN_00369178(f32 angle);
    u16 FUN_00369258(f32 x, f32 y);
    s32 FUN_003692f0(f32 a, f32 b, f32 c, f32* r1, f32* r2);
}

f32 FUN_003690b0(f32 x1, f32 y1, f32 x2, f32 y2) {
    return FUN_0044a648(x2 - x1, y1 - y2) * 57.295776f;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (mtc1/div.s hazard nop diffs only)
f32 FUN_003690e0(f32 angle) {
    while (angle >= 180.0f) {
        angle -= 360.0f;
    }
    while (angle < -180.0f) {
        angle += 360.0f;
    }
    return angle;
}

// Logic-verified against ee-gcc2.95.3 (mtc1 hazard nop/branch diff only)
f32 FUN_00369178(f32 angle) {
    if (angle < -3.1415927f || angle >= 3.1415927f) {
        if (angle < -25.0f) {
            angle = -25.0f;
        } else if (angle >= 25.0f) {
            angle = 25.0f;
        }
        angle = FUN_0044a8e8(angle, 6.2831855f);
        if (angle < -3.1415927f) {
            angle += 6.2831855f;
        }
        if (angle >= 3.1415927f) {
            angle -= 6.2831855f;
        }
    }
    return angle;
}

// Logic-verified against ee-gcc2.95.3 (mtc1 hazard nop diff only)
u16 FUN_00369258(f32 x, f32 y) {
    f32 angle = FUN_0044a648(-x, y);
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    angle = (6.2831855f - angle) + 0.3926991f;
    if (angle >= 6.2831855f) {
        angle -= 6.2831855f;
    }
    return (u16)(s32)FUN_0044a1e8(angle * 1.2732395f);
}

// Logic-verified against ee-gcc2.95.3 (div.s hazard nop/scheduling diff only)
s32 FUN_003692f0(f32 a, f32 b, f32 c, f32* r1, f32* r2) {
    f32 disc = b * b - a * (c * 4.0f);
    if (disc < 0.0f) {
        return 0;
    }
    f32 s = SqrtF(disc);
    *r2 = ((-b + s) * 0.5f) / a;
    *r1 = ((-b - s) * 0.5f) / a;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/general", FUN_003690e0);
INCLUDE_ASM("asm/nonmatchings/general", FUN_00369178);
INCLUDE_ASM("asm/nonmatchings/general", FUN_00369258);
INCLUDE_ASM("asm/nonmatchings/general", FUN_003692f0);
#endif
