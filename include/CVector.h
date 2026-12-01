#ifndef CVECTOR_H
#define CVECTOR_H

#include "common.h"

struct CVector {
    f32 x;
    f32 y;
    f32 z;
};

struct CVectorPad {
    f32 x;
    f32 y;
    f32 z;
    f32 pad;

    inline CVectorPad() {}
    inline CVectorPad(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    inline CVectorPad(const CVectorPad& other)
        : x(other.x), y(other.y), z(other.z), pad(other.pad) {}
};

#endif /* CVECTOR_H */
