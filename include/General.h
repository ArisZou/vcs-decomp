#ifndef CGENERAL_H
#define CGENERAL_H

#include "common.h"

class CGeneral {
public:
    static bool SolveQuadratic(f32 a, f32 b, f32 c, f32& root1, f32& root2) __asm__("FUN_003692f0");
};

#endif /* CGENERAL_H */
