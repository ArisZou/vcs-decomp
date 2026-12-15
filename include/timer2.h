#pragma once

#include "common.h"

struct Timer2RegEntry {
    u64 f00;
    u32 f08;
    u32 f0c;
};

// Register block starting at D_00742AE0 (fields up to 0x4C).
struct Timer2CtrlBlock {
    Timer2RegEntry regs[2];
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

struct Timer2GsRegPair {
    u64 val;
    u64 reg;
};

struct Timer2FlagPair {
    u32 f[2];
};

struct Timer2GsRegTable {
    u64 reg[2];
};

struct Timer2NodePool {
    u32 count;
    u8 pad04[0x19C];
    u32* head;
};

struct Timer2MatBlock {
    u8 pad00[0x28];
    f32 f28;
    f32 f2c;
    u8 pad30[0x08];
    f32 f38;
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

struct Timer2VUState {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0c;
};

struct Timer2Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

struct Timer2Pair32 {
    u32 f00;
    u32 f04;
};

struct Timer2Im3dVertex {
    f32 x;
    f32 y;
    f32 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    f32 u;
    f32 v;
};

struct Timer2ClipVertex {
    Timer2Vec4 pos;
    Timer2Vec4 color;
    Timer2Vec4 uv;
    u32 outcode;
    u32 pad34[3];
};
