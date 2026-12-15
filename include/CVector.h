#ifndef CVECTOR_H
#define CVECTOR_H

#include "common.h"

extern "C" {
    f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648"); // atan2f
}

static inline f32 CVectorSqrt(f32 x) {
    f32 res;
    __asm__("sqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

struct CVector {
    f32 x;
    f32 y;
    f32 z;

    inline f32 MagnitudeSqr() const {
        return x * x + y * y + z * z;
    }
    inline f32 Magnitude2D() const {
        return CVectorSqrt(x * x + y * y);
    }
    inline f32 Magnitude() const {
        return CVectorSqrt(x * x + y * y + z * z);
    }
    inline f32 Heading() const {
        return (-x == 0.0f && y == 0.0f) ? 0.0f : CVectorAtan2(-x, y);
    }
};

inline f32 DotProduct(const CVector& a, const CVector& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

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
    inline bool operator==(const CVectorPad& other) const {
        return x == other.x && y == other.y && z == other.z;
    }
    inline f32 MagnitudeSqr2D() const {
        return x * x + y * y;
    }
    inline f32 MagnitudeSqr() const {
        return x * x + y * y + z * z;
    }
    inline f32 Magnitude2D() const {
        return CVectorSqrt(x * x + y * y);
    }
    inline f32 Magnitude() const {
        return CVectorSqrt(x * x + y * y + z * z);
    }
    inline f32 Heading() const {
        return (-x == 0.0f && y == 0.0f) ? 0.0f : CVectorAtan2(-x, y);
    }
    inline void Normalise() {
        f32 lenSq = x * x + y * y + z * z;
        if (lenSq <= 0.0f) {
            x = 1.0f;
        } else {
            f32 inv;
            __asm__("rsqrt.s\t%0,%1,%2" : "=f"(inv) : "f"(1.0f), "f"(lenSq));
            x *= inv;
            y *= inv;
            z *= inv;
        }
    }
    inline CVectorPad& operator+=(const CVectorPad& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    inline CVectorPad& operator*=(f32 scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
};

inline CVectorPad operator+(const CVectorPad& a, const CVectorPad& b) {
    return CVectorPad(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline CVectorPad operator-(const CVectorPad& a, const CVectorPad& b) {
    return CVectorPad(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline CVectorPad operator*(const CVectorPad& v, f32 s) {
    return CVectorPad(v.x * s, v.y * s, v.z * s);
}

inline CVectorPad operator*(f32 s, const CVectorPad& v) {
    return CVectorPad(v.x * s, v.y * s, v.z * s);
}

inline CVectorPad CrossProduct(const CVectorPad& a, const CVectorPad& b) {
    return CVectorPad(
        a.y * b.z - a.z * b.y,
        -a.x * b.z + a.z * b.x,
        a.x * b.y - a.y * b.x
    );
}

inline f32 DotProduct(const CVectorPad& a, const CVectorPad& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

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
