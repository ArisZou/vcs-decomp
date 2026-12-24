#include "common.h"
#include "CCollision.h"
#include "CPtrList.h"
#include "CRunningScript.h"
#include "CVector.h"
#include "ScriptParam.h"

static inline f32 Fabs(f32 x) {
    return __builtin_fabsf(x);
}

#ifdef NON_MATCHING
f32 CCollision::DistToLine(const CVector* l0, const CVector* l1, const CVector* point) {
    f32 lensq = (*l1 - *l0).MagnitudeSqr();
    f32 dot = DotProduct(*point - *l0, *l1 - *l0);
    if (dot <= 0.0f) {
        return (*point - *l0).Magnitude();
    }
    if (dot >= lensq) {
        return (*point - *l1).Magnitude();
    }
    f32 distSqr = (*point - *l0).MagnitudeSqr() - dot * dot / lensq;
    if (distSqr <= 0.0f) {
        return 0.0f;
    }
    return CVectorSqrt(distSqr);
}

bool CCollision::TestLineSphere(const CColLine& line, const CColSphere& sph) {
    CVector v01;
    v01.x = line.m_vecEnd.x - line.m_vecStart.x;
    v01.y = line.m_vecEnd.y - line.m_vecStart.y;
    v01.z = line.m_vecEnd.z - line.m_vecStart.z;

    CVector v0c;
    v0c.x = sph.m_vecCenter.x - line.m_vecStart.x;
    v0c.y = sph.m_vecCenter.y - line.m_vecStart.y;
    v0c.z = sph.m_vecCenter.z - line.m_vecStart.z;

    f32 lineLen = v01.Magnitude();
    f32 linesq = lineLen * lineLen;
    f32 projline = -2.0f * DotProduct(v0c, v01);
    f32 dotStart = sph.m_vecCenter.x * line.m_vecStart.x + sph.m_vecCenter.y * line.m_vecStart.y + sph.m_vecCenter.z * line.m_vecStart.z;
    f32 startSqr = line.m_vecStart.x * line.m_vecStart.x + line.m_vecStart.y * line.m_vecStart.y + line.m_vecStart.z * line.m_vecStart.z;
    f32 centerSqr = sph.m_vecCenter.MagnitudeSqr();
    f32 tansq = 4.0f * linesq * ((centerSqr + startSqr) - 2.0f * dotStart - sph.m_fRadius * sph.m_fRadius);
    f32 diffsq = projline * projline - tansq;
    if (diffsq < 0.0f) {
        return false;
    }
    f32 f = (-projline - CVectorSqrt(diffsq)) / (2.0f * linesq);
    return f >= 0.0f && f <= 1.0f;
}

bool CCollision::ProcessSphereSphere(const CColSphere& s1, const CColSphere& s2, CColPoint& point, f32& minDistSq) {
    CVector dist = s1.m_vecCenter - s2.m_vecCenter;
    if (dist.x == 0.0f && dist.y == 0.0f && dist.z == 0.0f) {
        return false;
    }
    f32 distSq = dist.MagnitudeSqr();
    f32 len = CVectorSqrt(distSq);
    f32 d = len - s2.m_fRadius;
    f32 depth = s1.m_fRadius - d;
    if (d < 0.0f) {
        d = 0.0f;
    }
    if (d * d < minDistSq && d < s1.m_fRadius) {
        if (distSq <= 0.0f) {
            dist.x = 1.0f;
        } else {
            f32 invLen = 1.0f / len;
            dist.x *= invLen;
            dist.y *= invLen;
            dist.z *= invLen;
        }
        point.m_vecPosition.x = s1.m_vecCenter.x - d * dist.x;
        point.m_vecPosition.y = s1.m_vecCenter.y - d * dist.y;
        point.m_vecPosition.z = s1.m_vecCenter.z - d * dist.z;
        point.m_vecNormal.x = dist.x;
        point.m_vecNormal.y = dist.y;
        point.m_vecNormal.z = dist.z;
        point.m_nSurfaceTypeA = s1.m_nSurface;
        point.m_nPieceTypeA = s1.m_nPiece;
        point.m_nSurfaceTypeB = s2.m_nSurface;
        point.m_nPieceTypeB = s2.m_nPiece;
        point.m_fDepth = depth;
        minDistSq = d * d;
        return true;
    }
    return false;
}

bool CCollision::ProcessLineSphere(const CColLine& line, const CColSphere& sphere, CColPoint& point, f32& minDist) {
    CVector v01;
    v01.x = line.m_vecEnd.x - line.m_vecStart.x;
    v01.y = line.m_vecEnd.y - line.m_vecStart.y;
    v01.z = line.m_vecEnd.z - line.m_vecStart.z;

    CVector v0c;
    v0c.x = sphere.m_vecCenter.x - line.m_vecStart.x;
    v0c.y = sphere.m_vecCenter.y - line.m_vecStart.y;
    v0c.z = sphere.m_vecCenter.z - line.m_vecStart.z;

    f32 linesq = v01.MagnitudeSqr();
    f32 projline = DotProduct(v0c, v01);
    f32 tansq = (v0c.MagnitudeSqr() - sphere.m_fRadius * sphere.m_fRadius) * linesq;
    f32 diffsq = (-projline) * (-projline) - tansq;
    if (diffsq < 0.0f) {
        return false;
    }
    f32 t = (projline - CVectorSqrt(diffsq)) / linesq;
    if (t < 0.0f || t > 1.0f || t >= minDist) {
        return false;
    }
    CVector pos;
    pos.x = line.m_vecStart.x + t * v01.x;
    pos.y = line.m_vecStart.y + t * v01.y;
    pos.z = line.m_vecStart.z + t * v01.z;

    CVector norm = pos - sphere.m_vecCenter;
    f32 normSq = norm.MagnitudeSqr();
    if (normSq <= 0.0f) {
        norm.x = 1.0f;
    } else {
        f32 invLen = 1.0f / CVectorSqrt(normSq);
        norm.x *= invLen;
        norm.y *= invLen;
        norm.z *= invLen;
    }
    point.m_vecPosition.x = pos.x;
    point.m_vecPosition.y = pos.y;
    point.m_vecPosition.z = pos.z;
    point.m_vecNormal.x = norm.x;
    point.m_vecNormal.y = norm.y;
    point.m_vecNormal.z = norm.z;
    point.m_nSurfaceTypeA = 0;
    point.m_nPieceTypeA = 0;
    point.m_nSurfaceTypeB = sphere.m_nSurface;
    point.m_nPieceTypeB = sphere.m_nPiece;
    minDist = t;
    return true;
}

bool CCollision::TestLineBox(const CColLine& line, const CBox& box) {
    f32 t, x, y, z;
    // If either line point is in the box, we have a collision
    if (line.m_vecStart.x > box.m_vecMin.x && line.m_vecStart.x < box.m_vecMax.x &&
        line.m_vecStart.y > box.m_vecMin.y && line.m_vecStart.y < box.m_vecMax.y &&
        line.m_vecStart.z > box.m_vecMin.z && line.m_vecStart.z < box.m_vecMax.z) {
        return true;
    }
    if (line.m_vecEnd.x > box.m_vecMin.x && line.m_vecEnd.x < box.m_vecMax.x &&
        line.m_vecEnd.y > box.m_vecMin.y && line.m_vecEnd.y < box.m_vecMax.y &&
        line.m_vecEnd.z > box.m_vecMin.z && line.m_vecEnd.z < box.m_vecMax.z) {
        return true;
    }

    // Check if points are on opposite sides of min x plane
    if ((box.m_vecMin.x - line.m_vecEnd.x) * (box.m_vecMin.x - line.m_vecStart.x) < 0.0f) {
        t = (box.m_vecMin.x - line.m_vecStart.x) / (line.m_vecEnd.x - line.m_vecStart.x);
        y = line.m_vecStart.y + (line.m_vecEnd.y - line.m_vecStart.y) * t;
        if (y > box.m_vecMin.y && y < box.m_vecMax.y) {
            z = line.m_vecStart.z + (line.m_vecEnd.z - line.m_vecStart.z) * t;
            if (z > box.m_vecMin.z && z < box.m_vecMax.z) {
                return true;
            }
        }
    }

    // Max x plane
    if ((line.m_vecEnd.x - box.m_vecMax.x) * (line.m_vecStart.x - box.m_vecMax.x) < 0.0f) {
        t = (line.m_vecStart.x - box.m_vecMax.x) / (line.m_vecStart.x - line.m_vecEnd.x);
        y = line.m_vecStart.y + (line.m_vecEnd.y - line.m_vecStart.y) * t;
        if (y > box.m_vecMin.y && y < box.m_vecMax.y) {
            z = line.m_vecStart.z + (line.m_vecEnd.z - line.m_vecStart.z) * t;
            if (z > box.m_vecMin.z && z < box.m_vecMax.z) {
                return true;
            }
        }
    }

    // Min y plane
    if ((box.m_vecMin.y - line.m_vecStart.y) * (box.m_vecMin.y - line.m_vecEnd.y) < 0.0f) {
        t = (box.m_vecMin.y - line.m_vecStart.y) / (line.m_vecEnd.y - line.m_vecStart.y);
        x = line.m_vecStart.x + (line.m_vecEnd.x - line.m_vecStart.x) * t;
        if (x > box.m_vecMin.x && x < box.m_vecMax.x) {
            z = line.m_vecStart.z + (line.m_vecEnd.z - line.m_vecStart.z) * t;
            if (z > box.m_vecMin.z && z < box.m_vecMax.z) {
                return true;
            }
        }
    }

    // Max y plane
    if ((line.m_vecStart.y - box.m_vecMax.y) * (line.m_vecEnd.y - box.m_vecMax.y) < 0.0f) {
        t = (line.m_vecStart.y - box.m_vecMax.y) / (line.m_vecStart.y - line.m_vecEnd.y);
        x = line.m_vecStart.x + (line.m_vecEnd.x - line.m_vecStart.x) * t;
        if (x > box.m_vecMin.x && x < box.m_vecMax.x) {
            z = line.m_vecStart.z + (line.m_vecEnd.z - line.m_vecStart.z) * t;
            if (z > box.m_vecMin.z && z < box.m_vecMax.z) {
                return true;
            }
        }
    }

    // Min z plane
    if ((box.m_vecMin.z - line.m_vecStart.z) * (box.m_vecMin.z - line.m_vecEnd.z) < 0.0f) {
        t = (box.m_vecMin.z - line.m_vecStart.z) / (line.m_vecEnd.z - line.m_vecStart.z);
        x = line.m_vecStart.x + (line.m_vecEnd.x - line.m_vecStart.x) * t;
        if (x > box.m_vecMin.x && x < box.m_vecMax.x) {
            y = line.m_vecStart.y + (line.m_vecEnd.y - line.m_vecStart.y) * t;
            if (y > box.m_vecMin.y && y < box.m_vecMax.y) {
                return true;
            }
        }
    }

    // Max z plane
    if ((line.m_vecStart.z - box.m_vecMax.z) * (line.m_vecEnd.z - box.m_vecMax.z) < 0.0f) {
        t = (line.m_vecStart.z - box.m_vecMax.z) / (line.m_vecStart.z - line.m_vecEnd.z);
        x = line.m_vecStart.x + (line.m_vecEnd.x - line.m_vecStart.x) * t;
        if (x > box.m_vecMin.x && x < box.m_vecMax.x) {
            y = line.m_vecStart.y + (line.m_vecEnd.y - line.m_vecStart.y) * t;
            if (y > box.m_vecMin.y && y < box.m_vecMax.y) {
                return true;
            }
        }
    }

    return false;
}

static inline void UnpackTriVert(CVectorPad& out, const s16* verts, u16 byteOffset) {
    const s16* v = (const s16*)((const u8*)verts + byteOffset);
    out.x = (f32)v[0] * (1.0f / 128.0f);
    out.y = (f32)v[1] * (1.0f / 128.0f);
    out.z = (f32)v[2] * (1.0f / 128.0f);
}

static inline bool TestLineTriangleCore(
    const CColLine& line, const s16* verts, const CColTriangle& tri, const CColTrianglePlane& plane,
    CVectorPad& outPos, CVectorPad& outNormal, f32& outT, CVectorPad& outVa, CVectorPad& outVb, CVectorPad& outVc) {
    outNormal.x = (f32)plane.normalX * (1.0f / 4096.0f);
    outNormal.y = (f32)plane.normalY * (1.0f / 4096.0f);
    outNormal.z = (f32)plane.normalZ * (1.0f / 4096.0f);
    f32 planeDist = (f32)plane.distLo * (1.0f / 128.0f);

    f32 d0 = (line.m_vecStart.x * outNormal.x + line.m_vecStart.y * outNormal.y + line.m_vecStart.z * outNormal.z) - planeDist;
    f32 d1 = (line.m_vecEnd.x * outNormal.x + line.m_vecEnd.y * outNormal.y + line.m_vecEnd.z * outNormal.z) - planeDist;
    if (d0 * d1 >= 0.0f) {
        return false;
    }

    f32 dx = line.m_vecEnd.x - line.m_vecStart.x;
    f32 dy = line.m_vecEnd.y - line.m_vecStart.y;
    f32 dz = line.m_vecEnd.z - line.m_vecStart.z;
    outT = -d0 / (outNormal.x * dx + outNormal.y * dy + outNormal.z * dz);

    outPos.x = line.m_vecStart.x + dx * outT;
    outPos.y = line.m_vecStart.y + dy * outT;
    outPos.z = line.m_vecStart.z + dz * outT;

    UnpackTriVert(outVa, verts, tri.a);
    UnpackTriVert(outVb, verts, tri.b);
    UnpackTriVert(outVc, verts, tri.c);

    f32 u1, v1, u2, v2, u3, v3, ut, vt;
    switch (plane.dir) {
    case 0: // DIR_X_POS
        u1 = outVa.y; v1 = outVa.z;
        u2 = outVc.y; v2 = outVc.z;
        u3 = outVb.y; v3 = outVb.z;
        ut = outPos.y; vt = outPos.z;
        break;
    case 1: // DIR_X_NEG
        u1 = outVa.y; v1 = outVa.z;
        u2 = outVb.y; v2 = outVb.z;
        u3 = outVc.y; v3 = outVc.z;
        ut = outPos.y; vt = outPos.z;
        break;
    case 2: // DIR_Y_POS
        u1 = outVa.z; v1 = outVa.x;
        u2 = outVc.z; v2 = outVc.x;
        u3 = outVb.z; v3 = outVb.x;
        ut = outPos.z; vt = outPos.x;
        break;
    case 3: // DIR_Y_NEG
        u1 = outVa.z; v1 = outVa.x;
        u2 = outVb.z; v2 = outVb.x;
        u3 = outVc.z; v3 = outVc.x;
        ut = outPos.z; vt = outPos.x;
        break;
    case 4: // DIR_Z_POS
        u1 = outVa.x; v1 = outVa.y;
        u2 = outVc.x; v2 = outVc.y;
        u3 = outVb.x; v3 = outVb.y;
        ut = outPos.x; vt = outPos.y;
        break;
    case 5: // DIR_Z_NEG
        u1 = outVa.x; v1 = outVa.y;
        u2 = outVb.x; v2 = outVb.y;
        u3 = outVc.x; v3 = outVc.y;
        ut = outPos.x; vt = outPos.y;
        break;
    default:
        break;
    }

    if ((u2 - u1) * (vt - v1) - (v2 - v1) * (ut - u1) < 0.0f) return false;
    if ((u3 - u1) * (vt - v1) - (v3 - v1) * (ut - u1) > 0.0f) return false;
    if ((u3 - u2) * (vt - v2) - (v3 - v2) * (ut - u2) < 0.0f) return false;
    return true;
}

bool CCollision::TestLineTriangle(const CColLine& line, const s16* verts, const CColTriangle& tri, const CColTrianglePlane& plane) {
    CVectorPad pos, normal, va, vb, vc;
    f32 t;
    return TestLineTriangleCore(line, verts, tri, plane, pos, normal, t, va, vb, vc);
}

bool CCollision::ProcessLineTriangle(const CColLine& line, const s16* verts, const CColTriangle& tri, const CColTrianglePlane& plane, CColPoint& point, f32& mindist, CStoredCollPoly* poly) {
    CVectorPad pos, normal, va, vb, vc;
    f32 t;
    if (!TestLineTriangleCore(line, verts, tri, plane, pos, normal, t, va, vb, vc)) {
        return false;
    }
    if (t >= mindist) {
        return false;
    }
    point.m_vecPosition = pos;
    point.m_vecNormal = normal;
    point.m_nSurfaceTypeA = 0;
    point.m_nPieceTypeA = 0;
    point.m_nSurfaceTypeB = tri.m_nSurface;
    point.m_nPieceTypeB = 0;
    mindist = t;
    if (poly != NULL) {
        poly->verts[0] = va;
        poly->verts[1] = vb;
        poly->verts[2] = vc;
        poly->valid = 1;
    }
    return true;
}

bool CCollision::ProcessLineBox(const CColLine& line, const CColBox& box, CColPoint& point, f32& mindist) {
    f32 mint = 1.0f;
    f32 t, x, y, z;
    CVectorPad p;
    CVectorPad normal;

    // Min x plane
    if ((box.m_vecMin.x - line.m_vecEnd.x) * (box.m_vecMin.x - line.m_vecStart.x) < 0.0f) {
        t = (box.m_vecMin.x - line.m_vecStart.x) / (line.m_vecEnd.x - line.m_vecStart.x);
        y = line.m_vecStart.y + (line.m_vecEnd.y - line.m_vecStart.y) * t;
        if (y > box.m_vecMin.y && y < box.m_vecMax.y) {
            z = line.m_vecStart.z + (line.m_vecEnd.z - line.m_vecStart.z) * t;
            if (z > box.m_vecMin.z && z < box.m_vecMax.z) {
                if (t < mint) {
                    mint = t;
                    p = CVectorPad(box.m_vecMin.x, y, z);
                    normal = CVectorPad(-1.0f, 0.0f, 0.0f);
                }
            }
        }
    }

    // Max x plane
    if ((line.m_vecEnd.x - box.m_vecMax.x) * (line.m_vecStart.x - box.m_vecMax.x) < 0.0f) {
        t = (line.m_vecStart.x - box.m_vecMax.x) / (line.m_vecStart.x - line.m_vecEnd.x);
        y = line.m_vecStart.y + (line.m_vecEnd.y - line.m_vecStart.y) * t;
        if (y > box.m_vecMin.y && y < box.m_vecMax.y) {
            z = line.m_vecStart.z + (line.m_vecEnd.z - line.m_vecStart.z) * t;
            if (z > box.m_vecMin.z && z < box.m_vecMax.z) {
                if (t < mint) {
                    mint = t;
                    p = CVectorPad(box.m_vecMax.x, y, z);
                    normal = CVectorPad(1.0f, 0.0f, 0.0f);
                }
            }
        }
    }

    // Min y plane
    if ((box.m_vecMin.y - line.m_vecStart.y) * (box.m_vecMin.y - line.m_vecEnd.y) < 0.0f) {
        t = (box.m_vecMin.y - line.m_vecStart.y) / (line.m_vecEnd.y - line.m_vecStart.y);
        x = line.m_vecStart.x + (line.m_vecEnd.x - line.m_vecStart.x) * t;
        if (x > box.m_vecMin.x && x < box.m_vecMax.x) {
            z = line.m_vecStart.z + (line.m_vecEnd.z - line.m_vecStart.z) * t;
            if (z > box.m_vecMin.z && z < box.m_vecMax.z) {
                if (t < mint) {
                    mint = t;
                    p = CVectorPad(x, box.m_vecMin.y, z);
                    normal = CVectorPad(0.0f, -1.0f, 0.0f);
                }
            }
        }
    }

    // Max y plane
    if ((line.m_vecStart.y - box.m_vecMax.y) * (line.m_vecEnd.y - box.m_vecMax.y) < 0.0f) {
        t = (line.m_vecStart.y - box.m_vecMax.y) / (line.m_vecStart.y - line.m_vecEnd.y);
        x = line.m_vecStart.x + (line.m_vecEnd.x - line.m_vecStart.x) * t;
        if (x > box.m_vecMin.x && x < box.m_vecMax.x) {
            z = line.m_vecStart.z + (line.m_vecEnd.z - line.m_vecStart.z) * t;
            if (z > box.m_vecMin.z && z < box.m_vecMax.z) {
                if (t < mint) {
                    mint = t;
                    p = CVectorPad(x, box.m_vecMax.y, z);
                    normal = CVectorPad(0.0f, 1.0f, 0.0f);
                }
            }
        }
    }

    // Min z plane
    if ((box.m_vecMin.z - line.m_vecStart.z) * (box.m_vecMin.z - line.m_vecEnd.z) < 0.0f) {
        t = (box.m_vecMin.z - line.m_vecStart.z) / (line.m_vecEnd.z - line.m_vecStart.z);
        x = line.m_vecStart.x + (line.m_vecEnd.x - line.m_vecStart.x) * t;
        if (x > box.m_vecMin.x && x < box.m_vecMax.x) {
            y = line.m_vecStart.y + (line.m_vecEnd.y - line.m_vecStart.y) * t;
            if (y > box.m_vecMin.y && y < box.m_vecMax.y) {
                if (t < mint) {
                    mint = t;
                    p = CVectorPad(x, y, box.m_vecMin.z);
                    normal = CVectorPad(0.0f, 0.0f, -1.0f);
                }
            }
        }
    }

    // Max z plane
    if ((line.m_vecStart.z - box.m_vecMax.z) * (line.m_vecEnd.z - box.m_vecMax.z) < 0.0f) {
        t = (line.m_vecStart.z - box.m_vecMax.z) / (line.m_vecStart.z - line.m_vecEnd.z);
        x = line.m_vecStart.x + (line.m_vecEnd.x - line.m_vecStart.x) * t;
        if (x > box.m_vecMin.x && x < box.m_vecMax.x) {
            y = line.m_vecStart.y + (line.m_vecEnd.y - line.m_vecStart.y) * t;
            if (y > box.m_vecMin.y && y < box.m_vecMax.y) {
                if (t < mint) {
                    mint = t;
                    p = CVectorPad(x, y, box.m_vecMax.z);
                    normal = CVectorPad(0.0f, 0.0f, 1.0f);
                }
            }
        }
    }

    if (mint >= mindist) {
        return false;
    }

    point.m_vecPosition = p;
    point.m_vecNormal = normal;
    point.m_nSurfaceTypeA = 0;
    point.m_nPieceTypeA = 0;
    point.m_nSurfaceTypeB = box.m_nSurface;
    point.m_nPieceTypeB = box.m_nPiece;
    mindist = mint;
    return true;
}

bool CCollision::ProcessSphereBox(const CColSphere& sph, const CColBox& box, CColPoint& point, f32& minDistSq) {
    if (sph.m_vecCenter.x + sph.m_fRadius < box.m_vecMin.x) return false;
    if (sph.m_vecCenter.x - sph.m_fRadius > box.m_vecMax.x) return false;
    if (sph.m_vecCenter.y + sph.m_fRadius < box.m_vecMin.y) return false;
    if (sph.m_vecCenter.y - sph.m_fRadius > box.m_vecMax.y) return false;
    if (sph.m_vecCenter.z + sph.m_fRadius < box.m_vecMin.z) return false;
    if (sph.m_vecCenter.z - sph.m_fRadius > box.m_vecMax.z) return false;

    s32 xpos = sph.m_vecCenter.x < box.m_vecMin.x ? 1 : (sph.m_vecCenter.x > box.m_vecMax.x ? 2 : 0);
    s32 ypos = sph.m_vecCenter.y < box.m_vecMin.y ? 1 : (sph.m_vecCenter.y > box.m_vecMax.y ? 2 : 0);
    s32 zpos = sph.m_vecCenter.z < box.m_vecMin.z ? 1 : (sph.m_vecCenter.z > box.m_vecMax.z ? 2 : 0);

    if (xpos == 0 && ypos == 0 && zpos == 0) {
        CVectorPad boxCenter(
            (box.m_vecMin.x + box.m_vecMax.x) * 0.5f,
            (box.m_vecMin.y + box.m_vecMax.y) * 0.5f,
            (box.m_vecMin.z + box.m_vecMax.z) * 0.5f
        );
        CVectorPad diff(
            sph.m_vecCenter.x - boxCenter.x,
            sph.m_vecCenter.y - boxCenter.y,
            sph.m_vecCenter.z - boxCenter.z
        );

        f32 dx = diff.x > 0.0f ? box.m_vecMax.x - sph.m_vecCenter.x : sph.m_vecCenter.x - box.m_vecMin.x;
        f32 dy = diff.y > 0.0f ? box.m_vecMax.y - sph.m_vecCenter.y : sph.m_vecCenter.y - box.m_vecMin.y;
        f32 dz = diff.z > 0.0f ? box.m_vecMax.z - sph.m_vecCenter.z : sph.m_vecCenter.z - box.m_vecMin.z;

        CVectorPad pos(sph.m_vecCenter.x, sph.m_vecCenter.y, sph.m_vecCenter.z);
        CVectorPad normal(0.0f, 0.0f, 0.0f);
        f32 minDepth;

        if (dx < dy && dx < dz) {
            if (!(dx * dx < minDistSq)) {
                return false;
            }
            if (diff.x > 0.0f) {
                pos.x -= sph.m_fRadius;
                normal.x = 1.0f;
            } else {
                pos.x += sph.m_fRadius;
                normal.x = -1.0f;
            }
            minDepth = dx;
        } else if (dy < dx && dy < dz) {
            if (!(dy * dy < minDistSq)) {
                return false;
            }
            if (diff.y > 0.0f) {
                pos.y -= sph.m_fRadius;
                normal.y = 1.0f;
            } else {
                pos.y += sph.m_fRadius;
                normal.y = -1.0f;
            }
            minDepth = dy;
        } else {
            if (!(dz * dz < minDistSq)) {
                return false;
            }
            if (diff.z > 0.0f) {
                pos.z -= sph.m_fRadius;
                normal.z = 1.0f;
            } else {
                pos.z += sph.m_fRadius;
                normal.z = -1.0f;
            }
            minDepth = dz;
        }

        point.m_vecPosition = pos;
        point.m_vecNormal = normal;
        point.m_fDepth = minDepth;
        point.m_nSurfaceTypeA = sph.m_nSurface;
        point.m_nPieceTypeA = sph.m_nPiece;
        point.m_nSurfaceTypeB = box.m_nSurface;
        point.m_nPieceTypeB = box.m_nPiece;
        return true;
    }

    CVector p;
    p.x = xpos == 1 ? box.m_vecMin.x : (xpos == 2 ? box.m_vecMax.x : sph.m_vecCenter.x);
    p.y = ypos == 1 ? box.m_vecMin.y : (ypos == 2 ? box.m_vecMax.y : sph.m_vecCenter.y);
    p.z = zpos == 1 ? box.m_vecMin.z : (zpos == 2 ? box.m_vecMax.z : sph.m_vecCenter.z);

    CVector dist = sph.m_vecCenter - p;
    f32 lensq = dist.MagnitudeSqr();
    if (lensq < minDistSq) {
        f32 len = CVectorSqrt(lensq);
        f32 invLen = 1.0f / len;
        point.m_vecPosition = CVectorPad(p.x, p.y, p.z);
        point.m_vecNormal = CVectorPad(dist.x * invLen, dist.y * invLen, dist.z * invLen);
        point.m_nSurfaceTypeA = sph.m_nSurface;
        point.m_nPieceTypeA = sph.m_nPiece;
        point.m_nSurfaceTypeB = box.m_nSurface;
        point.m_nPieceTypeB = box.m_nPiece;
        point.m_fDepth = sph.m_fRadius - len;
        minDistSq = lensq;
        return true;
    }
    return false;
}
#endif

extern "C" {
    extern u8 D_004DC898;
    extern u8 D_004DC8A0;
    extern char D_0049AF28[];
    extern char D_0049AF48[];
    extern u8 gScriptCommandNames[] __asm__("D_0072A590");
    extern u8 D_00711E50[];
    extern tUsedObject CTheScripts_UsedObjectArray[] __asm__("D_0072A990");
    extern ScriptParam ScriptParams[] __asm__("D_0050DEF8");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern void** ms_modelInfoPtrs __asm__("D_00486518");
    extern u8* CTheScripts_ScriptSpace __asm__("D_0048741C");
    extern void* pWorldLevel __asm__("D_0048F4F8");

    void CRunningScript_CollectParameters(CRunningScript* script, u32* pIp, s16 count, void* params) __asm__("FUN_00254b90");
    void CRunningScript_StoreParameters(CRunningScript* script, u32* pIp, s16 count) __asm__("FUN_00254f70");
    void CStreaming_RequestModel(s32 modelId, s32 flags, void* arg) __asm__("FUN_003cb900");
    void CStreaming_LoadRequestedModelOffset(s32 slot, const char* name, s32 flags) __asm__("FUN_003cb9a0");
    s32 CStreaming_GetOffsetModelStatus(s32 slot) __asm__("FUN_003cbad0");
    s32 CStreaming_ResetRequestList(void) __asm__("FUN_003cbcf8");
    void CStreaming_Call3c68f0(s32 model) __asm__("FUN_003cbf08");
    void CStreaming_Call3c68f0Offset(s32 model) __asm__("FUN_003cbf60");
    void CStreaming_Call3c6ae0(s32 model) __asm__("FUN_003cbf88");
    void CStreaming_Call3c6ae0Offset(s32 model) __asm__("FUN_003cbfe0");
    void FUN_003cc158(s32 model, u16 nextID);
    s32 GetModelInfo(const char* name, s32* outModelId) __asm__("FUN_001a7c50");
    void NavGrid_GetNodePos(CVectorPad* out, void* base, s16 idx) __asm__("FUN_003da510");
    s32 FUN_003da5e8(void* base, s16 node, s32 dir, u16* outNode);
    s32 CStreaming_HasModelLoaded(s32 model) __asm__("FUN_003cba78");
    s32 WorldSectors_ReturnZero(void* worldStream, s32 model, s32 arg) __asm__("FUN_00241a80");
    void CWorldLevel_Alloc(void) __asm__("FUN_00471458");
    s32 WorldSectors_IsIdle(void* p) __asm__("FUN_002419f8");

    void CColModel_BuildTrianglePlanes(CColModel* self) __asm__("FUN_00288b08");
    void FUN_00288b98(void* self);
    void FUN_00288bd0(CColModel* self, void* linkPtr);
    void* FUN_00288c00(void* self);
    void CStreaming_RegisterPointer(void* a, s32 b, s32 c) __asm__("FUN_002e5e88");
    void CStreaming_UnregisterPointer(void* a, s32 b) __asm__("FUN_002e5f50");
    void FUN_00472d40(void* node);
    void FUN_00472d60(void* head, void* node);
    void* FUN_00472d80(void* list, CColModel* const* item);
    void FUN_00472de0(void* list, void* node);
    void CTimer_Stop(void) __asm__("FUN_002f4d30");
    void CTimer_Update(void) __asm__("FUN_002f4960");
    void CStreaming_LoadAllRequestedModels(s32 a) __asm__("FUN_003cba50");
    void* Timer2_GetNodePool(void) __asm__("FUN_002f4ea8");
    void FUN_00128d38(s32 arg0, s32 arg1);

#ifdef NON_MATCHING
    void FUN_00128d38(s32 arg0, s32 arg1) {
        if (arg1 == 0xFFFF && arg0 != 0) {
            u8* base = gScriptCommandNames;
            D_004DC898 = 0x30;
            D_004DC8A0 = 0x31;
            *(char**)(base + 0xC4) = D_0049AF48;
            *(char**)(base + 0xC0) = D_0049AF28;
        }
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_00128d38);
#endif

    void FUN_00128d88(void) {
        FUN_00128d38(1, 0xFFFF);
    }

    INCLUDE_ASM("asm/nonmatchings/player_scripts", func_00128DA8);

#ifdef NON_MATCHING
    // CCollision::CalculateTrianglePlanes — logic-verified against ee-gcc2.95.3 (extra move v1, a0 only)
    void FUN_00128db0(CColModel* model) {
        if (model->m_nNumTriangles == 0) {
            return;
        }
        void* lptr;
        if (model->m_pTrianglePlanes != NULL) {
            lptr = FUN_00288c00(model);
            FUN_00472d40(lptr);
            FUN_00472d60(D_00711E50, lptr);
        } else {
            lptr = FUN_00472d80(D_00711E50, &model);
            if (lptr == NULL) {
                void* tailPrev = *(void**)(D_00711E50 + 0x10);
                FUN_00288b98(*(void**)tailPrev);
                CStreaming_UnregisterPointer(tailPrev, 0);
                FUN_00472de0(D_00711E50, tailPrev);
                lptr = FUN_00472d80(D_00711E50, &model);
            }
            CStreaming_RegisterPointer(lptr, 0, 1);
            CColModel_BuildTrianglePlanes(model);
            FUN_00288bd0(model, lptr);
        }
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_00128db0);
#endif

    void FUN_00128e90(void* param_1) {
        if (*(s32*)((u8*)param_1 + 0x50) != 0) {
            void* p = FUN_00288c00(param_1);
            CStreaming_UnregisterPointer(p, 0);
            FUN_00472de0(&D_00711E50, p);
            FUN_00288b98(param_1);
        }
    }

    __asm__(".balign 8\n");

#ifdef NON_MATCHING
    void FUN_00128ef8(void) {
        CPtrNodeDoubleLink* node = *(CPtrNodeDoubleLink**)(D_00711E50 + 0x10);
        while ((void*)node != (void*)D_00711E50) {
            FUN_00128e90(node->pItem);
            node = *(CPtrNodeDoubleLink**)(D_00711E50 + 0x10);
        }
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_00128ef8);
#endif

    INCLUDE_ASM("asm/nonmatchings/player_scripts", func_00128F58);

#ifdef NON_MATCHING
    // CCollision::ProcessSphereSphere — logic-verified against SLUS_215.90
    s32 FUN_00128f60(const CColSphere* s1, const CColSphere* s2, CColPoint* point, f32* minDistSq) {
        return CCollision::ProcessSphereSphere(*s1, *s2, *point, *minDistSq) ? 1 : 0;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_00128f60);
#endif

#ifdef NON_MATCHING
    // CCollision::ProcessSphereBox — logic-verified against SLUS_215.90
    s32 FUN_00129150(const CColSphere* sph, const CColBox* box, CColPoint* point, f32* minDistSq) {
        return CCollision::ProcessSphereBox(*sph, *box, *point, *minDistSq) ? 1 : 0;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_00129150);
#endif

    INCLUDE_ASM("asm/nonmatchings/player_scripts", func_00129D68);

#ifdef NON_MATCHING
    // CCollision::TestLineSphere — logic-verified against SLUS_215.90
    s32 FUN_00129d70(const CColLine* line, const CColSphere* sphere) {
        return CCollision::TestLineSphere(*line, *sphere) ? 1 : 0;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_00129d70);
#endif

#ifdef NON_MATCHING
    // CCollision::DistToLine — logic-verified against SLUS_215.90
    f32 FUN_00129ef0(const CVector* l0, const CVector* l1, const CVector* point) {
        return CCollision::DistToLine(l0, l1, point);
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_00129ef0);
#endif

#ifdef NON_MATCHING
    // CCollision::ProcessLineSphere — logic-verified against SLUS_215.90
    s32 FUN_0012a038(const CColLine* line, const CColSphere* sphere, CColPoint* point, f32* minDist) {
        return CCollision::ProcessLineSphere(*line, *sphere, *point, *minDist) ? 1 : 0;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012a038);
#endif

#ifdef NON_MATCHING
    // CCollision::TestLineBox — logic-verified against SLUS_215.90
    s32 FUN_0012a278(const CColLine* line, const CColBox* box) {
        return CCollision::TestLineBox(*line, *(const CBox*)box) ? 1 : 0;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012a278);
#endif

#ifdef NON_MATCHING
    s32 FUN_0012a6e0(f32* param_1, f32* param_2) {
        if ((((*param_1 <= *param_2) || (param_1[1] <= param_2[1])) ||
             (param_2[4] <= *param_1)) || (param_2[5] <= param_1[1])) {
            return 0;
        }
        f32 max = param_1[6];
        f32 min = param_1[2];
        if (!(param_1[2] < param_1[6])) {
            max = param_1[2];
            min = param_1[6];
        }
        if (param_2[6] < min) {
            return 0;
        }
        if (max < param_2[2]) {
            return 0;
        }
        return 1;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012a6e0);
#endif

#ifdef NON_MATCHING
    // CCollision::ProcessLineBox — logic-verified against SLUS_215.90
    s32 FUN_0012a798(const CColLine* line, const CColBox* box, CColPoint* point, f32* minDist) {
        return CCollision::ProcessLineBox(*line, *box, *point, *minDist) ? 1 : 0;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012a798);
#endif

#ifdef NON_MATCHING
    // CCollision::TestLineTriangle — logic-verified against SLUS_215.90
    s32 FUN_0012ae48(const CColLine* line, const s16* verts, const CColTriangle* tri, const CColTrianglePlane* plane) {
        return CCollision::TestLineTriangle(*line, verts, *tri, *plane) ? 1 : 0;
    }

    // CCollision::ProcessLineTriangle — logic-verified against SLUS_215.90
    s32 FUN_0012b238(const CColLine* line, const s16* verts, const CColTriangle* tri, const CColTrianglePlane* plane, CColPoint* point, f32* minDist, CStoredCollPoly* poly) {
        return CCollision::ProcessLineTriangle(*line, verts, *tri, *plane, *point, *minDist, poly) ? 1 : 0;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012ae48);

    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012b238);
#endif

#ifdef NON_MATCHING
    f32 FUN_0012b758(u8* param_1, u16 param_2, u16 param_3) {
        u8* base = (u8*)Timer2_GetNodePool();
        u8 count = *(u8*)(base + *(s16*)(param_1 + 4) * 0x1A0 + 0x187);
        if (((s16)param_2 / (s32)count == (s16)param_3 / (s32)count) ||
            ((s16)param_2 % (s32)count == (s16)param_3 % (s32)count)) {
            return 1.0f;
        }
        return 1.41f;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012b758);
#endif

#ifdef NON_MATCHING
    f32 FUN_0012b800(u8* param_1, u16 param_2, u16 param_3) {
        u8* base = (u8*)Timer2_GetNodePool();
        u8 count = *(u8*)(base + *(s16*)(param_1 + 4) * 0x1A0 + 0x187);
        return Fabs((f32)((s16)param_2 / (s32)count - (s16)param_3 / (s32)count)) +
               Fabs((f32)((s16)param_2 % (s32)count - (s16)param_3 % (s32)count));
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012b800);
#endif

    struct CNavNeighbor {
        u16 m_nNode;
        u16 m_nPad;
        f32 m_fCost;
    };

    struct CNavGridContext {
        u32 m_nPad00;
        s16 m_nGridIndex;
    };

#ifdef NON_MATCHING
    void FUN_0012b8b0(CNavGridContext* ctx, s16 node, s32* outCount, CNavNeighbor* outNeighbors, s32* outFlag) {
        u8* base = (u8*)Timer2_GetNodePool() + ctx->m_nGridIndex * 0x1A0;
        *outFlag = 0;
        *outCount = 0;
        for (s32 i = 0; i < 8; i++) {
            u16 neighborNode;
            if (FUN_003da5e8(base, node, i, &neighborNode) != 0) {
                outNeighbors[*outCount].m_fCost = (i == 0 || i == 2 || i == 4 || i == 6) ? 1.0f : 1.41f;
                outNeighbors[*outCount].m_nNode = neighborNode;
                (*outCount)++;
            }
        }
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012b8b0);
#endif

    void FUN_0012ba28(u8* param_1, u16 param_2, u16 param_3, CVectorPad* param_4, CVectorPad* param_5) {
        u8* base = (u8*)Timer2_GetNodePool() + *(s16*)(param_1 + 4) * 0x1A0;
        CVectorPad tmp;
        NavGrid_GetNodePos(&tmp, base, (s16)param_2);
        param_4->x = tmp.x;
        param_4->y = tmp.y;
        param_4->z = tmp.z;
        param_4->pad = tmp.pad;
        NavGrid_GetNodePos(&tmp, base, (s16)param_3);
        param_5->x = tmp.x;
        param_5->y = tmp.y;
        param_5->z = tmp.z;
        param_5->pad = tmp.pad;
    }

#ifdef NON_MATCHING
    // Logic-verified against ee-gcc2.95.3 (v0/v1 register & branch scheduling diff only)
    s32 FUN_0012baf8(CRunningScript* script) {
        CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
        ScriptParams[0].i--;
        s32 offset;
        CRunningScript_CollectParameters(script, &script->m_nIp, 1, &offset);
        char* str;
        if (offset == 0) {
            str = NULL;
        } else {
            str = (char*)(CTheScripts_ScriptSpace + offset);
        }
        if (*str != '\0') {
            u8 i = 0;
            do {
                u8 c = (u8)str[i];
                if ((u8)(c - 'A') < 26) {
                    str[i] = c + 0x20;
                }
                i++;
            } while (str[i] != '\0');
        }
        if (script->m_bIsMissionScript != 0) {
            CStreaming_LoadRequestedModelOffset(ScriptParams[0].i, str, 6);
        } else {
            CStreaming_LoadRequestedModelOffset(ScriptParams[0].i, str, 0x84);
        }
        return 0;
    }
#else
    __asm__(".balign 8\n");
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012baf8);
#endif

#ifdef NON_MATCHING
    // Logic-verified against ee-gcc2.95.3 (UpdateCompareFlag movn/beqz diff only)
    s32 FUN_0012bbe8(CRunningScript* script) {
        CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
        s32 loaded = CStreaming_GetOffsetModelStatus(--ScriptParams[0].i);
        script->UpdateCompareFlag(loaded != 0);
        return 0;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012bbe8);
#endif

    s32 FUN_0012bcb0(CRunningScript* script) {
        CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
        s32 model = ScriptParams[0].i;
        if (model < 0) {
            model = CTheScripts_UsedObjectArray[-model].index;
        }
        if (script->m_bIsMissionScript != 0) {
            CStreaming_RequestModel(model, 0x16, script->m_abScriptName);
        } else {
            CStreaming_RequestModel(model, 0x94, script->m_abScriptName);
        }
        FUN_003cc158(model, *(u16*)((u8*)script + 8));
        if (model == 0x16A) {
            CStreaming_RequestModel(0x16E, 0x16, script->m_abScriptName);
        }
        return 0;
    }

    s32 FUN_0012bd80(CRunningScript* script) {
        s32 model = -1;
        s32 offset;
        CRunningScript_CollectParameters(script, &script->m_nIp, 1, &offset);
        char* name;
        if (offset == 0) {
            name = NULL;
        } else {
            name = (char*)(CTheScripts_ScriptSpace + offset);
        }
        GetModelInfo(name, &model);
        if (script->m_bIsMissionScript != 0) {
            CStreaming_RequestModel(model, 0x16, script->m_abScriptName);
        } else {
            CStreaming_RequestModel(model, 0x94, script->m_abScriptName);
        }
        FUN_003cc158(model, *(u16*)((u8*)script + 8));
        if (model == 0x16A) {
            CStreaming_RequestModel(0x16E, 0x16, script->m_abScriptName);
        }
        ScriptParams[0].i = model;
        CRunningScript_StoreParameters(script, &script->m_nIp, 1);
        return 0;
    }

    __asm__(".balign 8\n");
#ifdef NON_MATCHING
    // COMMAND_HAS_MODEL_LOADED
    s32 FUN_0012be70(CRunningScript* script) {
        CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
        s32 model = ScriptParams[0].i;
        if (model < 0) {
            model = CTheScripts_UsedObjectArray[-model].index;
        }
        bool loaded = false;
        if (CStreaming_HasModelLoaded(model) != 0) {
            loaded = true;
        } else {
            if (pWorldLevel == NULL) {
                CWorldLevel_Alloc();
            }
            if (*(s32*)((u8*)pWorldLevel + 0x1C) != 0) {
                if (pWorldLevel == NULL) {
                    CWorldLevel_Alloc();
                }
                loaded = (WorldSectors_ReturnZero(pWorldLevel, model, 0) != 0);
            }
        }
        script->UpdateCompareFlag(loaded);
        return 0;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012be70);
#endif

    s32 FUN_0012bfc0(void) {
        CTimer_Stop();
        CStreaming_LoadAllRequestedModels(0);
        CTimer_Update();
        return 0;
    }

    s32 FUN_0012bff0(CRunningScript* script) {
        CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
        s32 model = ScriptParams[0].i;
        if (model < 0) {
            model = CTheScripts_UsedObjectArray[-model].index;
        }
        if (script->m_bIsMissionScript != 0) {
            CStreaming_Call3c68f0(model);
        } else {
            CStreaming_Call3c6ae0(model);
        }
        FUN_003cc158(model, 0);
        return 0;
    }

#ifdef NON_MATCHING
    // Logic-verified against ee-gcc2.95.3 (v0 vs v1 register diff only)
    s32 FUN_0012c088(CRunningScript* script) {
        CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
        s32 model = --ScriptParams[0].i;
        if (script->m_bIsMissionScript != 0) {
            CStreaming_Call3c68f0Offset(model);
        } else {
            CStreaming_Call3c6ae0Offset(model);
        }
        return 0;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012c088);
#endif

#ifdef NON_MATCHING
    // Logic-verified against ee-gcc2.95.3 (movn vs beqz/xori diff in UpdateCompareFlag only)
    s32 FUN_0012c0f8(CRunningScript* script) {
        CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
        s32 idx = ScriptParams[0].i;
        void* mi = (idx < ms_numModelInfos) ? ms_modelInfoPtrs[idx] : NULL;
        script->UpdateCompareFlag(mi != NULL);
        return 0;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012c0f8);
#endif

#ifdef NON_MATCHING
    // Logic-verified against ee-gcc2.95.3 (UpdateCompareFlag addiu vs li/addu diff only)
    s32 FUN_0012c1e0(CRunningScript* script) {
        if (pWorldLevel == NULL) {
            CWorldLevel_Alloc();
        }
        if (WorldSectors_IsIdle(pWorldLevel) == 0 || CStreaming_ResetRequestList() >= 6) {
            script->UpdateCompareFlag(true);
        } else {
            script->UpdateCompareFlag(false);
        }
        return 0;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012c1e0);
#endif
}
