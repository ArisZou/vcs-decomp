#pragma once

#include "common.h"

// Register block starting at D_00742AE0 (fields up to 0x4C).
struct Timer2CtrlBlock {
    u8 pad00[0x20];
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2c;
    u32 f30;
    u32 f34;
    u32 f38;
    f32 f3c;
    u32 f40;
    u32 f44;
    f32 f48;
    f32 f4c;
};

// Register block at D_00742B10 (0x20 bytes).
struct Timer2RegBlock {
    u32 f00;
    u32 f04;
    u32 f08;
    f32 f0c;
    u32 f10;
    u32 f14;
    f32 f18;
    f32 f1c;
};
