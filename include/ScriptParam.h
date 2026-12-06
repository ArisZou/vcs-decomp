#ifndef SCRIPTPARAM_H
#define SCRIPTPARAM_H

#include "common.h"

union ScriptParam {
    s32 i;
    u32 u;
    f32 f;
    s16 h;
    u16 uh;
    s8 b;
    u8 ub;
};

#endif
