#ifndef CRGBA_H
#define CRGBA_H

#include "common.h"

struct CRGBA {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

struct CRGBA32 {
    union {
        u32 color32;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 a;
        };
    };
};

#endif /* CRGBA_H */
