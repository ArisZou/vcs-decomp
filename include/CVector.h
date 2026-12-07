#ifndef CVECTOR_H
#define CVECTOR_H

#include "common.h"

struct CVector {
    f32 x;
    f32 y;
    f32 z;
};

inline CVector operator-(const CVector& a, const CVector& b) {
    CVector res;
    res.x = a.x - b.x;
    res.y = a.y - b.y;
    res.z = a.z - b.z;
    return res;
}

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

struct CVector4 {
    f32 x;
    f32 y;
    f32 z;
    f32 pad;

    inline CVector4() {}
    inline CVector4(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    inline CVector4& operator=(const CVector4& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        pad = o.pad;
        return *this;
    }
};

#endif /* CVECTOR_H */
