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

extern "C" {
    void* SetRGBA(void* out, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_003287d8");
}

#endif /* CRGBA_H */
