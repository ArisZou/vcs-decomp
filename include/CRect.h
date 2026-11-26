#ifndef CRECT_H
#define CRECT_H

#include "common.h"

struct CRect {
    f32 left;   // 0x00
    f32 top;    // 0x04
    f32 right;  // 0x08
    f32 bottom; // 0x0C
};

#endif /* CRECT_H */
