#ifndef CMATRIX_H
#define CMATRIX_H

#include "CVector.h"

extern "C" {
    f32 FUN_0044a0e0(f32 angle); // cosf
    f32 FUN_0044a2d0(f32 angle); // sinf
}

struct CMatrix {
    CVectorPad right; // 0x00..0x0F
    CVectorPad up;    // 0x10..0x1F
    CVectorPad at;    // 0x20..0x2F
    CVectorPad pos;   // 0x30..0x3F

    inline void SetRotateXOnly(f32 angle) {
        f32 c = FUN_0044a0e0(angle);
        f32 s = FUN_0044a2d0(angle);
        right.x = 1.0f;
        right.y = 0.0f;
        right.z = 0.0f;
        up.x = 0.0f;
        up.y = c;
        up.z = s;
        at.x = 0.0f;
        at.y = -s;
        at.z = c;
    }

    inline void SetRotateYOnly(f32 angle) {
        f32 c = FUN_0044a0e0(angle);
        f32 s = FUN_0044a2d0(angle);
        right.x = c;
        right.y = 0.0f;
        right.z = -s;
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        at.x = s;
        at.y = 0.0f;
        at.z = c;
    }

    inline void SetRotateZOnly(f32 angle) {
        f32 c = FUN_0044a0e0(angle);
        f32 s = FUN_0044a2d0(angle);
        right.x = c;
        right.y = s;
        right.z = 0.0f;
        up.x = -s;
        up.y = c;
        up.z = 0.0f;
        at.x = 0.0f;
        at.y = 0.0f;
        at.z = 1.0f;
    }

    inline void SetRotateX(f32 angle) {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        SetRotateXOnly(angle);
    }

    inline void SetRotateY(f32 angle) {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        SetRotateYOnly(angle);
    }

    inline void SetRotateZ(f32 angle) {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        SetRotateZOnly(angle);
    }

    inline void SetRotate(f32 x, f32 y, f32 z) {
        f32 cx = FUN_0044a0e0(x);
        f32 sx = FUN_0044a2d0(x);
        f32 cy = FUN_0044a0e0(y);
        f32 sy = FUN_0044a2d0(y);
        f32 cz = FUN_0044a0e0(z);
        f32 sz = FUN_0044a2d0(z);

        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        right.x = cz * cy - sz * sx * sy;
        right.y = sz * cy + cz * sx * sy;
        right.z = -cx * sy;
        up.x = -sz * cx;
        up.y = cz * cx;
        up.z = sx;
        at.x = cz * sy + sz * sx * cy;
        at.y = sz * sy - cz * sx * cy;
        at.z = cx * cy;
    }

    inline CVectorPad& GetPosition() {
        return pos;
    }

    inline void SetUnity() {
        right.x = 1.0f; right.y = 0.0f; right.z = 0.0f;
        up.x = 0.0f;    up.y = 1.0f;    up.z = 0.0f;
        at.x = 0.0f;    at.y = 0.0f;    at.z = 1.0f;
        pos.x = 0.0f;   pos.y = 0.0f;   pos.z = 0.0f;
    }

    inline void SetTranslate(f32 x, f32 y, f32 z) {
        right.x = 1.0f; right.y = 0.0f; right.z = 0.0f;
        up.x = 0.0f;    up.y = 1.0f;    up.z = 0.0f;
        at.x = 0.0f;    at.y = 0.0f;    at.z = 1.0f;
        pos.x = x;      pos.y = y;      pos.z = z;
    }

    inline void SetTranslate(const CVectorPad& trans) {
        SetTranslate(trans.x, trans.y, trans.z);
    }

    inline void Translate(f32 x, f32 y, f32 z) {
        pos.x += x;
        pos.y += y;
        pos.z += z;
    }

    inline void Translate(const CVectorPad& trans) {
        Translate(trans.x, trans.y, trans.z);
    }

    inline void Translate(const CVector& trans) {
        Translate(trans.x, trans.y, trans.z);
    }
};

inline CVectorPad Multiply3x3(const CMatrix& mat, const CVectorPad& v) {
    return CVectorPad(
        mat.right.x * v.x + mat.up.x * v.y + mat.at.x * v.z,
        mat.right.y * v.x + mat.up.y * v.y + mat.at.y * v.z,
        mat.right.z * v.x + mat.up.z * v.y + mat.at.z * v.z
    );
}

inline CVectorPad operator*(const CMatrix& mat, const CVector& v) {
    return CVectorPad(
        mat.right.x * v.x + mat.up.x * v.y + mat.at.x * v.z + mat.pos.x,
        mat.right.y * v.x + mat.up.y * v.y + mat.at.y * v.z + mat.pos.y,
        mat.right.z * v.x + mat.up.z * v.y + mat.at.z * v.z + mat.pos.z
    );
}

inline CVectorPad operator*(const CMatrix& mat, const CVectorPad& v) {
    return CVectorPad(
        mat.right.x * v.x + mat.up.x * v.y + mat.at.x * v.z + mat.pos.x,
        mat.right.y * v.x + mat.up.y * v.y + mat.at.y * v.z + mat.pos.y,
        mat.right.z * v.x + mat.up.z * v.y + mat.at.z * v.z + mat.pos.z
    );
}

#endif /* CMATRIX_H */
