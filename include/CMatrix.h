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

    inline void Scale(f32 scale) {
        for (s32 i = 0; i < 3; i++) {
            f32* row = &right.x + i * 4;
            row[0] *= scale;
            row[1] *= scale;
            row[2] *= scale;
        }
    }

    inline void Scale(f32 sx, f32 sy, f32 sz) {
        for (s32 i = 0; i < 3; i++) {
            f32* row = &right.x + i * 4;
            row[0] *= sx;
            row[1] *= sy;
            row[2] *= sz;
        }
    }

    inline void RotateY(f32 angle) {
        f32 c = FUN_0044a0e0(angle);
        f32 s = FUN_0044a2d0(angle);
        f32 rx = right.x, rz = right.z;
        f32 ux = up.x, uz = up.z;
        f32 ax = at.x, az = at.z;
        f32 px = pos.x, pz = pos.z;
        right.x = c * rx + s * rz;
        right.z = c * rz - s * rx;
        up.x = c * ux + s * uz;
        up.z = c * uz - s * ux;
        at.x = c * ax + s * az;
        at.z = c * az - s * ax;
        pos.x = c * px + s * pz;
        pos.z = c * pz - s * px;
    }

    inline void Rotate(f32 xAngle, f32 yAngle, f32 zAngle) {
        f32 cX = FUN_0044a0e0(xAngle);
        f32 sX = FUN_0044a2d0(xAngle);
        f32 cY = FUN_0044a0e0(yAngle);
        f32 sY = FUN_0044a2d0(yAngle);
        f32 cZ = FUN_0044a0e0(zAngle);
        f32 sZ = FUN_0044a2d0(zAngle);

        f32 x1 = cZ * cY - (sZ * sX) * sY;
        f32 x2 = (cZ * sX) * sY + sZ * cY;
        f32 x3 = -cX * sY;
        f32 y1 = -sZ * cX;
        f32 y2 = cZ * cX;
        f32 y3 = sX;
        f32 z1 = (sZ * sX) * cY + cZ * sY;
        f32 z2 = sZ * sY - (cZ * sX) * cY;
        f32 z3 = cX * cY;

        f32 rx = right.x, ry = right.y, rz = right.z;
        f32 ux = up.x, uy = up.y, uz = up.z;
        f32 ax = at.x, ay = at.y, az = at.z;
        f32 px = pos.x, py = pos.y, pz = pos.z;

        right.x = x1 * rx + y1 * ry + z1 * rz;
        right.y = x2 * rx + y2 * ry + z2 * rz;
        right.z = x3 * rx + y3 * ry + z3 * rz;
        up.x = x1 * ux + y1 * uy + z1 * uz;
        up.y = x2 * ux + y2 * uy + z2 * uz;
        up.z = x3 * ux + y3 * uy + z3 * uz;
        at.x = x1 * ax + y1 * ay + z1 * az;
        at.y = x2 * ax + y2 * ay + z2 * az;
        at.z = x3 * ax + y3 * ay + z3 * az;
        pos.x = x1 * px + y1 * py + z1 * pz;
        pos.y = x2 * px + y2 * py + z2 * pz;
        pos.z = x3 * px + y3 * py + z3 * pz;
    }

    inline CVectorPad& GetPosition() {
        return pos;
    }

    inline CMatrix Multiply(const CMatrix& m) const {
        CMatrix res;
        res.right.x = right.x * m.right.x + up.x * m.right.y + at.x * m.right.z;
        res.right.y = right.y * m.right.x + up.y * m.right.y + at.y * m.right.z;
        res.right.z = right.z * m.right.x + up.z * m.right.y + at.z * m.right.z;

        res.up.x = right.x * m.up.x + up.x * m.up.y + at.x * m.up.z;
        res.up.y = right.y * m.up.x + up.y * m.up.y + at.y * m.up.z;
        res.up.z = right.z * m.up.x + up.z * m.up.y + at.z * m.up.z;

        res.at.x = right.x * m.at.x + up.x * m.at.y + at.x * m.at.z;
        res.at.y = right.y * m.at.x + up.y * m.at.y + at.y * m.at.z;
        res.at.z = right.z * m.at.x + up.z * m.at.y + at.z * m.at.z;

        res.pos.x = right.x * m.pos.x + up.x * m.pos.y + at.x * m.pos.z + pos.x;
        res.pos.y = right.y * m.pos.x + up.y * m.pos.y + at.y * m.pos.z + pos.y;
        res.pos.z = right.z * m.pos.x + up.z * m.pos.y + at.z * m.pos.z + pos.z;
        return res;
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
