#ifndef COCCLUSION_H
#define COCCLUSION_H

#include "common.h"

struct CLineList;

class COcclusion {
public:
    static s32 NumActiveOccluders __asm__("D_004CD670");
};

extern "C" {
    s32 CActiveOccluder_IsPointWithin(CLineList* self, f32 pX, f32 pY, f32 area) __asm__("FUN_003fcf80");
}

#endif /* COCCLUSION_H */
