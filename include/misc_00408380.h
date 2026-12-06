#ifndef MISC_00408380_H
#define MISC_00408380_H

#include "common.h"

struct UnkEntry00511960 {
    u8 pad0[0x8];
    void* unk8;
    u8 padC[0x24];
};

struct UnkEntry007166F0 {
    u8 pad0[0x20];
    u32 unk20;
    u8 pad24[0x0C];
};

struct GsBuffer00520F90 {
    u8 pad0[0x18];
    u32 unk18;
};

struct GsRGBA {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

#endif /* MISC_00408380_H */
