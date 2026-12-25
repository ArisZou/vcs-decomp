#include "common.h"
#include "CCollision.h"

struct VuTriangle;

static inline CVectorPad operator+(CVectorPad a, CVectorPad b) {
    CVectorPad r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline CVectorPad operator-(CVectorPad a, CVectorPad b) {
    CVectorPad r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline CVectorPad operator*(f32 s, CVectorPad a) {
    CVectorPad r;
    r.x = s * a.x;
    r.y = s * a.y;
    r.z = s * a.z;
    return r;
}

extern "C" {
    void DestroyRwMatrix(void*) __asm__("FUN_002c04c8");
    f32 sqrtf(f32);
}

struct CMatrixOwned {
    CVectorPad right;
    CVectorPad up;
    CVectorPad at;
    CVectorPad pos;
    void* m_pMatrix;
    void* m_pEntry;
    u64 m_bOwnsMatrix : 1;
    u64 m_nFlagsRest : 63;

    inline ~CMatrixOwned() {
        if (m_bOwnsMatrix) {
            if (m_pMatrix != NULL) {
                DestroyRwMatrix(m_pMatrix);
            }
        }
    }
};

extern "C" {
    extern f32 D_0051CFE0;
    void FUN_00128db0(CColModel* model);
    s32 FUN_00128f60(const CColSphere* s1, const CColSphere* s2, CColPoint* point, f32* minDistSq);
    s32 FUN_00129150(const CColSphere* sph, const CColBox* box, CColPoint* point, f32* minDistSq);
    s32 FUN_00129d70(const CColLine* line, const CColSphere* sphere);
    s32 FUN_0012a038(const void* line, const CColSphere* sphere, CColPoint* point, f32* minDist);
    s32 FUN_0012a278(const CColLine* line, const CColBox* box);
    s32 FUN_0012a6e0(const CColLine* line, const CColBox* box);
    s32 FUN_0012a798(const void* line, const CColBox* box, CColPoint* point, f32* minDist);
    void FUN_0039dfe0(void* dst, s32 count, const void* mat, const void* src, s32 stride);
    void FUN_0039e050(void* dst, s32 count, const void* mat, const void* src, s32 stride);
    void CCollision_ProcessLineOfSightTriangles(CColModel* model, s32 startTri, s32 endTri, s32 ignoreSeeThrough, s32 ignoreShootThrough, const CColLine* line, CColPoint* point, f32* minDist) __asm__("FUN_002b6ae0");
    s32 CCollision_TestLineOfSightTriangles(CColModel* model, s32 startTri, s32 endTri, s32 ignoreSeeThrough, s32 ignoreShootThrough, const CColLine* line) __asm__("FUN_002b6fa0");
    void CCollision_ProcessVerticalLineTriangles(CColModel* model, const CColLine* line, CColPoint* point, f32* minDist, CStoredCollPoly* poly, s32 startTri, s32 endTri) __asm__("FUN_002b7300");
    void CCollision_CollectSphereTriangles(CColTriangle* tris, s16* verts, CColModel* model, const CColSphere* sphere, s32 startTri, s32 endTri, s32* outIndices, s32* outCount, VuTriangle* vutri) __asm__("FUN_002b78d0");
    s32 CCollision_TestLineOfSight(const CColLine* line, const CMatrix* mat, CColModel* model, s32 ignoreSeeThrough, s32 ignoreShootThrough) __asm__("FUN_002b7a10");
    s32 CCollision_ProcessLineOfSight(const CColLine* line, const CMatrix* mat, CColModel* model, CColPoint* point, f32* minDist, s32 ignoreSeeThrough, s32 ignoreShootThrough) __asm__("FUN_002b7e88");
    s32 CCollision_ProcessVerticalLine(const CColLine* line, const CMatrix* mat, CColModel* model, CColPoint* point, f32* minDist, s32 ignoreSeeThrough, s32 ignoreShootThrough, CStoredCollPoly* poly) __asm__("FUN_002b8508");
    s32 CCollision_IsStoredPolyStillValidVerticalLine(f32 z, const CVectorPad* pos, CColPoint* point, CStoredCollPoly* poly) __asm__("FUN_002b8d00");
    s32 CCollision_ProcessColModels(const CMatrix* matA, CColModel* modelA, const CMatrix* matB, CColModel* modelB, CColPoint* colPoints, CColPoint* linePoints, f32* lineDists) __asm__("FUN_002b8ed0");
    s32 CCollision_TestSphereTriangle(const CColSphere* sph, const s16* verts, const CColTriangle* tri, const CColTrianglePlane* plane) __asm__("FUN_002baac0");
    s32 CCollision_TestLineOfSightSurface(const CColLine* line, const CMatrix* mat, CColModel* model, u8 surfaceFilter) __asm__("FUN_002bab80");
}

static inline void InvertMatrixTo(CMatrixOwned& invMat, const CMatrix* mat) {
    invMat.m_bOwnsMatrix = 0;
    invMat.m_pMatrix = NULL;

    invMat.right.x = mat->right.x;
    invMat.right.y = mat->up.x;
    invMat.right.z = mat->at.x;
    invMat.right.pad = 0.0f;

    invMat.up.x = mat->right.y;
    invMat.up.y = mat->up.y;
    invMat.up.z = mat->at.y;
    invMat.up.pad = 0.0f;

    invMat.at.x = mat->right.z;
    invMat.at.y = mat->up.z;
    invMat.at.z = mat->at.z;
    invMat.at.pad = 0.0f;

    f32 px = mat->pos.x;
    f32 py = mat->pos.y;
    f32 pz = mat->pos.z;
    invMat.pos.x = -(invMat.right.x * px + invMat.up.x * py + invMat.at.x * pz);
    invMat.pos.y = -(invMat.right.y * px + invMat.up.y * py + invMat.at.y * pz);
    invMat.pos.z = -(invMat.right.z * px + invMat.up.z * py + invMat.at.z * pz);
    invMat.pos.pad = 1.0f;
}

static inline void TransformVecByMatrix(CVector& out, const CMatrix* mat, const CVector& in) {
    f32 x = in.x, y = in.y, z = in.z;
    out.x = mat->right.x * x + mat->up.x * y + mat->at.x * z + mat->pos.x;
    out.y = mat->right.y * x + mat->up.y * y + mat->at.y * z + mat->pos.y;
    out.z = mat->right.z * x + mat->up.z * y + mat->at.z * z + mat->pos.z;
}

static inline void TransformColPointBack(CColPoint* point, const CMatrix* mat) {
    CVector pos;
    TransformVecByMatrix(pos, mat, *(const CVector*)&point->m_vecPosition);
    point->m_vecPosition.x = pos.x;
    point->m_vecPosition.y = pos.y;
    point->m_vecPosition.z = pos.z;

    f32 nx = point->m_vecNormal.x;
    f32 ny = point->m_vecNormal.y;
    f32 nz = point->m_vecNormal.z;
    point->m_vecNormal.x = mat->right.x * nx + mat->up.x * ny + mat->at.x * nz;
    point->m_vecNormal.y = mat->right.y * nx + mat->up.y * ny + mat->at.y * nz;
    point->m_vecNormal.z = mat->right.z * nx + mat->up.z * ny + mat->at.z * nz;
}

static inline bool IsSeeThrough(u8 surf) {
    return surf == 7 || surf == 8 || surf == 16 || surf == 31 || surf == 12;
}

static inline bool IsShootThrough(u8 surf) {
    return surf == 8 || surf == 16 || surf == 31 || surf == 12;
}

static inline bool SkipSurface(u8 surf, s32 ignoreSeeThrough, s32 ignoreShootThrough) {
    if (ignoreSeeThrough && (surf == 7 || surf == 8 || surf == 16 || surf == 31 || surf == 12)) {
        return true;
    }
    if (ignoreShootThrough && (surf == 8 || surf == 16 || surf == 31 || surf == 12)) {
        return true;
    }
    return false;
}

static inline const s16* GetVertexPointer(const s16* verts, u16 byteOffset) {
    return reinterpret_cast<const s16*>(reinterpret_cast<const u8*>(verts) + byteOffset);
}

static inline const CColBox* AsColBox(const CBox& box) {
    return reinterpret_cast<const CColBox*>(&box);
}

static inline void ShortenLine(CColLine& line, f32 d) {
    line.m_vecEnd.x = line.m_vecStart.x + d * (line.m_vecEnd.x - line.m_vecStart.x);
    line.m_vecEnd.y = line.m_vecStart.y + d * (line.m_vecEnd.y - line.m_vecStart.y);
    line.m_vecEnd.z = line.m_vecStart.z + d * (line.m_vecEnd.z - line.m_vecStart.z);
}

static inline void UnpackVertex(CVector& out, const s16* verts, u16 byteOffset) {
    const s16* v = GetVertexPointer(verts, byteOffset);
    out.x = (f32)v[0] / 128.0f;
    out.y = (f32)v[1] / 128.0f;
    out.z = (f32)v[2] / 128.0f;
}

static inline void UnpackTriPlane(CVector& normal, f32& dist, const CColTrianglePlane& plane) {
    normal.x = (f32)plane.normalX / 4096.0f;
    normal.y = (f32)plane.normalY / 4096.0f;
    normal.z = (f32)plane.normalZ / 4096.0f;
    s32 d = ((s32)plane.distHi << 16) | (u16)plane.distLo;
    dist = (f32)d / 128.0f;
}

static inline bool PointInTriangle(const CVector& pt, const CVector& v0, const CVector& v1, const CVector& v2, const CVector& normal) {
    f32 ax = normal.x < 0.0f ? -normal.x : normal.x;
    f32 ay = normal.y < 0.0f ? -normal.y : normal.y;
    f32 az = normal.z < 0.0f ? -normal.z : normal.z;

    f32 u0, u1, u2, up, w0, w1, w2, wp;
    if (ax >= ay && ax >= az) {
        u0 = v0.y; u1 = v1.y; u2 = v2.y; up = pt.y;
        w0 = v0.z; w1 = v1.z; w2 = v2.z; wp = pt.z;
        if (normal.x < 0.0f) { f32 t = u1; u1 = u2; u2 = t; t = w1; w1 = w2; w2 = t; }
    } else if (ay >= ax && ay >= az) {
        u0 = v0.z; u1 = v1.z; u2 = v2.z; up = pt.z;
        w0 = v0.x; w1 = v1.x; w2 = v2.x; wp = pt.x;
        if (normal.y < 0.0f) { f32 t = u1; u1 = u2; u2 = t; t = w1; w1 = w2; w2 = t; }
    } else {
        u0 = v0.x; u1 = v1.x; u2 = v2.x; up = pt.x;
        w0 = v0.y; w1 = v1.y; w2 = v2.y; wp = pt.y;
        if (normal.z < 0.0f) { f32 t = u1; u1 = u2; u2 = t; t = w1; w1 = w2; w2 = t; }
    }

    f32 c0 = (u1 - u0) * (wp - w0) - (w1 - w0) * (up - u0);
    f32 c1 = (u2 - u1) * (wp - w1) - (w2 - w1) * (up - u1);
    f32 c2 = (u0 - u2) * (wp - w2) - (w0 - w2) * (up - u2);
    return (c0 >= 0.0f && c1 >= 0.0f && c2 >= 0.0f) || (c0 <= 0.0f && c1 <= 0.0f && c2 <= 0.0f);
}

static inline bool IntersectLineTriangle(const CColLine& line, const CVector& v0, const CVector& v1, const CVector& v2, const CVector& normal, f32 planeDist, f32& outT, CVector& outPt) {
    f32 d0 = line.m_vecStart.x * normal.x + line.m_vecStart.y * normal.y + line.m_vecStart.z * normal.z - planeDist;
    f32 d1 = line.m_vecEnd.x * normal.x + line.m_vecEnd.y * normal.y + line.m_vecEnd.z * normal.z - planeDist;
    if (d0 * d1 > 0.0f || d0 == d1) {
        return false;
    }
    f32 t = d0 / (d0 - d1);
    if (t < 0.0f || t > 1.0f) {
        return false;
    }
    outPt.x = line.m_vecStart.x + (line.m_vecEnd.x - line.m_vecStart.x) * t;
    outPt.y = line.m_vecStart.y + (line.m_vecEnd.y - line.m_vecStart.y) * t;
    outPt.z = line.m_vecStart.z + (line.m_vecEnd.z - line.m_vecStart.z) * t;
    if (!PointInTriangle(outPt, v0, v1, v2, normal)) {
        return false;
    }
    outT = t;
    return true;
}

static inline void ClosestPointOnSegment(CVector& out, const CVector& a, const CVector& b, const CVector& p) {
    f32 abx = b.x - a.x, aby = b.y - a.y, abz = b.z - a.z;
    f32 apx = p.x - a.x, apy = p.y - a.y, apz = p.z - a.z;
    f32 lenSq = abx * abx + aby * aby + abz * abz;
    f32 t = lenSq > 0.0f ? (apx * abx + apy * aby + apz * abz) / lenSq : 0.0f;
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    out.x = a.x + abx * t;
    out.y = a.y + aby * t;
    out.z = a.z + abz * t;
}

static inline bool ProcessSphereTriangleCPP(const CColSphere& sph, const CVector& v0, const CVector& v1, const CVector& v2, const CVector& normal, f32 planeDist, CVector& outPt, CVector& outNormal, f32& outDistSq) {
    f32 dist = sph.m_vecCenter.x * normal.x + sph.m_vecCenter.y * normal.y + sph.m_vecCenter.z * normal.z - planeDist;
    if (dist < -sph.m_fRadius || dist > sph.m_fRadius) {
        return false;
    }
    CVector proj;
    proj.x = sph.m_vecCenter.x - normal.x * dist;
    proj.y = sph.m_vecCenter.y - normal.y * dist;
    proj.z = sph.m_vecCenter.z - normal.z * dist;

    if (PointInTriangle(proj, v0, v1, v2, normal)) {
        f32 dSq = dist * dist;
        if (dSq < outDistSq) {
            outDistSq = dSq;
            outPt = proj;
            outNormal = normal;
            return true;
        }
        return false;
    }

    CVector c0, c1, c2;
    ClosestPointOnSegment(c0, v0, v1, sph.m_vecCenter);
    ClosestPointOnSegment(c1, v1, v2, sph.m_vecCenter);
    ClosestPointOnSegment(c2, v2, v0, sph.m_vecCenter);

    CVector* best = &c0;
    f32 bestSq = (sph.m_vecCenter.x - c0.x) * (sph.m_vecCenter.x - c0.x) +
                 (sph.m_vecCenter.y - c0.y) * (sph.m_vecCenter.y - c0.y) +
                 (sph.m_vecCenter.z - c0.z) * (sph.m_vecCenter.z - c0.z);
    f32 sq1 = (sph.m_vecCenter.x - c1.x) * (sph.m_vecCenter.x - c1.x) +
              (sph.m_vecCenter.y - c1.y) * (sph.m_vecCenter.y - c1.y) +
              (sph.m_vecCenter.z - c1.z) * (sph.m_vecCenter.z - c1.z);
    if (sq1 < bestSq) { bestSq = sq1; best = &c1; }
    f32 sq2 = (sph.m_vecCenter.x - c2.x) * (sph.m_vecCenter.x - c2.x) +
              (sph.m_vecCenter.y - c2.y) * (sph.m_vecCenter.y - c2.y) +
              (sph.m_vecCenter.z - c2.z) * (sph.m_vecCenter.z - c2.z);
    if (sq2 < bestSq) { bestSq = sq2; best = &c2; }

    if (bestSq < sph.m_fRadius * sph.m_fRadius && bestSq < outDistSq) {
        outDistSq = bestSq;
        outPt = *best;
        f32 invLen = bestSq > 0.0f ? 1.0f / sqrtf(bestSq) : 0.0f;
        outNormal.x = (sph.m_vecCenter.x - best->x) * invLen;
        outNormal.y = (sph.m_vecCenter.y - best->y) * invLen;
        outNormal.z = (sph.m_vecCenter.z - best->z) * invLen;
        return true;
    }
    return false;
}

extern "C" {

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (VU0 microprogram 0x20 equivalent)
void CCollision_ProcessLineOfSightTriangles(CColModel* model, s32 startTri, s32 endTri, s32 ignoreSeeThrough, s32 ignoreShootThrough, const CColLine* line, CColPoint* point, f32* minDist) {
    for (s32 i = startTri; i < endTri; i++) {
        CColTriangle* tri = &model->m_pTriangles[i];
        if (SkipSurface(tri->m_nSurface, ignoreSeeThrough, ignoreShootThrough)) {
            continue;
        }
        CVector v0, v1, v2, normal;
        f32 planeDist, t;
        CVector hitPt;
        UnpackVertex(v0, model->m_pVertices, tri->a);
        UnpackVertex(v1, model->m_pVertices, tri->b);
        UnpackVertex(v2, model->m_pVertices, tri->c);
        UnpackTriPlane(normal, planeDist, model->m_pTrianglePlanes[i]);
        if (IntersectLineTriangle(*line, v0, v1, v2, normal, planeDist, t, hitPt) && t < *minDist) {
            *minDist = t;
            point->m_vecPosition.x = hitPt.x;
            point->m_vecPosition.y = hitPt.y;
            point->m_vecPosition.z = hitPt.z;
            point->m_vecNormal.x = normal.x;
            point->m_vecNormal.y = normal.y;
            point->m_vecNormal.z = normal.z;
            point->m_nSurfaceTypeB = tri->m_nSurface;
            point->m_nPieceTypeB = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/collision", FUN_002b6ae0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (VU0 microprogram 0x20 equivalent)
s32 CCollision_TestLineOfSightTriangles(CColModel* model, s32 startTri, s32 endTri, s32 ignoreSeeThrough, s32 ignoreShootThrough, const CColLine* line) {
    for (s32 i = startTri; i < endTri; i++) {
        CColTriangle* tri = &model->m_pTriangles[i];
        if (SkipSurface(tri->m_nSurface, ignoreSeeThrough, ignoreShootThrough)) {
            continue;
        }
        CVector v0, v1, v2, normal, hitPt;
        f32 planeDist, t;
        UnpackVertex(v0, model->m_pVertices, tri->a);
        UnpackVertex(v1, model->m_pVertices, tri->b);
        UnpackVertex(v2, model->m_pVertices, tri->c);
        UnpackTriPlane(normal, planeDist, model->m_pTrianglePlanes[i]);
        if (IntersectLineTriangle(*line, v0, v1, v2, normal, planeDist, t, hitPt)) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/collision", FUN_002b6fa0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (VU0 microprogram 0x20 equivalent)
void CCollision_ProcessVerticalLineTriangles(CColModel* model, const CColLine* line, CColPoint* point, f32* minDist, CStoredCollPoly* poly, s32 startTri, s32 endTri) {
    for (s32 i = startTri; i < endTri; i++) {
        CColTriangle* tri = &model->m_pTriangles[i];
        CVector v0, v1, v2, normal, hitPt;
        f32 planeDist, t;
        UnpackVertex(v0, model->m_pVertices, tri->a);
        UnpackVertex(v1, model->m_pVertices, tri->b);
        UnpackVertex(v2, model->m_pVertices, tri->c);
        UnpackTriPlane(normal, planeDist, model->m_pTrianglePlanes[i]);
        if (IntersectLineTriangle(*line, v0, v1, v2, normal, planeDist, t, hitPt) && t < *minDist) {
            *minDist = t;
            point->m_vecPosition.x = hitPt.x;
            point->m_vecPosition.y = hitPt.y;
            point->m_vecPosition.z = hitPt.z;
            point->m_vecNormal.x = normal.x;
            point->m_vecNormal.y = normal.y;
            point->m_vecNormal.z = normal.z;
            point->m_nSurfaceTypeB = tri->m_nSurface;
            point->m_nPieceTypeB = 0;
            if (poly != NULL) {
                poly->verts[0].x = v0.x; poly->verts[0].y = v0.y; poly->verts[0].z = v0.z;
                poly->verts[1].x = v1.x; poly->verts[1].y = v1.y; poly->verts[1].z = v1.z;
                poly->verts[2].x = v2.x; poly->verts[2].y = v2.y; poly->verts[2].z = v2.z;
                poly->valid = 1;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/collision", FUN_002b7300);
#endif

struct VuVector {
    f32 x, y, z, w;
} __attribute__((aligned(16)));

struct VuTriangle {
    VuVector v0, v1, v2, plane;
} __attribute__((aligned(16)));

static inline void UnpackVuVec(VuVector& q, const s16* v) {
    __asm__ __volatile__(
        ".set noreorder\n"
        "lh $8, 0(%1)\n"
        "lh $9, 2(%1)\n"
        "lh $10, 4(%1)\n"
        "pextlw $10, $10, $8\n"
        "pextlw $2, $9, $10\n"
        "sq $2, %0\n"
        ".set reorder\n"
        : "=m"(q) : "r"(v) : "$8", "$9", "$10", "$2", "memory");
}

static inline void UnpackVuVec3(VuVector& q, const s16* v) {
    __asm__ __volatile__(
        ".set noreorder\n"
        "lh $8, 0(%1)\n"
        "lh $9, 2(%1)\n"
        "lh $10, 4(%1)\n"
        "pextlw $10, $10, $8\n"
        "pextlw $3, $9, $10\n"
        "sq $3, %0\n"
        ".set reorder\n"
        : "=m"(q) : "r"(v) : "$8", "$9", "$10", "memory");
}

static inline void UnpackVuPlane(VuVector& q, const CColTrianglePlane* p) {
    __asm__ __volatile__(
        ".set noreorder\n"
        "lh $8, 0(%1)\n"
        "lh $9, 2(%1)\n"
        "lh $10, 4(%1)\n"
        "lh $11, 6(%1)\n"
        "pextlw $10, $10, $8\n"
        "pextlw $11, $11, $9\n"
        "pextlw $3, $11, $10\n"
        "sq $3, %0\n"
        ".set reorder\n"
        : "=m"(q) : "r"(p) : "$8", "$9", "$10", "$11", "$3", "memory");
}

static inline void SphereToTriangleCompressed(const void* sphere, const VuTriangle* tri) {
    __asm__ __volatile__(
        ".set noreorder\n"
        "lqc2 $vf12, 0x0(%0)\n"
        "lqc2 $vf14, 0x0(%1)\n"
        "lqc2 $vf15, 0x10(%1)\n"
        "lqc2 $vf16, 0x20(%1)\n"
        "lqc2 $vf17, 0x30(%1)\n"
        "vcallms 0x3A0\n"
        ".set reorder\n"
        : : "r"(sphere), "r"(tri) : "memory");
}

static inline s32 GetVUresult() {
    s32 r;
    __asm__ __volatile__("cfc2.i %0, $vi1" : "=r"(r));
    return r;
}

static inline s32 GetVUresultFull(VuVector& point, VuVector& normal, f32& dist) {
    s32 ret;
    __asm__ __volatile__(
        ".set noreorder\n"
        "cfc2.i %0, $vi1\n"
        "sqc2 $vf1, 0x0(%1)\n"
        "sqc2 $vf2, 0x0(%2)\n"
        "qmfc2.ni $12, $vf3\n"
        "sw $12, 0x0(%3)\n"
        ".set reorder\n"
        : "=&r"(ret)
        : "r"(&point), "r"(&normal), "r"(&dist)
        : "$12", "memory");
    return ret;
}

static inline void LineToTriangleCompressedVu(const VuVector& p0, const VuVector& p1, const VuTriangle& tri) {
    __asm__ __volatile__(
        ".set noreorder\n"
        "lqc2 $vf12, 0x0(%0)\n"
        "lqc2 $vf13, 0x0(%1)\n"
        "lqc2 $vf14, 0x0(%2)\n"
        "lqc2 $vf15, 0x10(%2)\n"
        "lqc2 $vf16, 0x20(%2)\n"
        "lqc2 $vf17, 0x30(%2)\n"
        "vcallms 0x20\n"
        ".set reorder\n"
        : : "r"(&p0), "r"(&p1), "r"(&tri) : "memory");
}

static inline void LineToTriangleCompressedLine(const CColLine& line, const VuTriangle& tri) {
    __asm__ __volatile__(
        ".set noreorder\n"
        "lqc2 $vf12, 0x0(%0)\n"
        "lqc2 $vf13, 0x10(%0)\n"
        "lqc2 $vf14, 0x0(%1)\n"
        "lqc2 $vf15, 0x10(%1)\n"
        "lqc2 $vf16, 0x20(%1)\n"
        "lqc2 $vf17, 0x30(%1)\n"
        "vcallms 0x20\n"
        ".set reorder\n"
        : : "r"(&line), "r"(&tri) : "memory");
}

static inline s32 LineToTriangleCollisionVu(const VuVector& p0, const VuVector& p1, const VuVector& v0, const VuVector& v1, const VuVector& v2, const VuVector& plane, VuVector& outPoint) {
    s32 ret;
    __asm__ __volatile__(
        ".set noreorder\n"
        "lqc2 $vf12, 0x0(%1)\n"
        "lqc2 $vf13, 0x0(%2)\n"
        "lqc2 $vf14, 0x0(%3)\n"
        "lqc2 $vf15, 0x0(%4)\n"
        "lqc2 $vf16, 0x0(%5)\n"
        "lqc2 $vf17, 0x0(%6)\n"
        "vcallms 0x68\n"
        "cfc2.i %0, $vi1\n"
        "sqc2 $vf1, 0x0(%7)\n"
        ".set reorder\n"
        : "=&r"(ret)
        : "r"(&p0), "r"(&p1), "r"(&v0), "r"(&v1), "r"(&v2), "r"(&plane), "r"(&outPoint)
        : "memory");
    return ret;
}

static inline void UnpackTriangleVu(VuTriangle& out, const s16* verts, const CColTriangle& tri, const CColTrianglePlane& plane) {
    UnpackVuVec(out.v0, GetVertexPointer(verts, tri.a));
    UnpackVuVec3(out.v1, GetVertexPointer(verts, tri.b));
    UnpackVuVec(out.v2, GetVertexPointer(verts, tri.c));
    UnpackVuPlane(out.plane, &plane);
}

static inline bool TestSphereBoxVuBox(const VuVector& sph, const CBox& box) {
    if (sph.x + sph.w < box.m_vecMin.x) return false;
    if (sph.x - sph.w > box.m_vecMax.x) return false;
    if (sph.y + sph.w < box.m_vecMin.y) return false;
    if (sph.y - sph.w > box.m_vecMax.y) return false;
    if (sph.z + sph.w < box.m_vecMin.z) return false;
    if (sph.z - sph.w > box.m_vecMax.z) return false;
    return true;
}

static inline bool TestSphereBoxVuColBox(const VuVector& sph, const CColBox& box) {
    if (sph.x + sph.w < box.m_vecMin.x) return false;
    if (sph.x - sph.w > box.m_vecMax.x) return false;
    if (sph.y + sph.w < box.m_vecMin.y) return false;
    if (sph.y - sph.w > box.m_vecMax.y) return false;
    if (sph.z + sph.w < box.m_vecMin.z) return false;
    if (sph.z - sph.w > box.m_vecMax.z) return false;
    return true;
}

static inline bool TestSphereBoxVuSubBox(const VuVector& sph, const CColSubBox& box) {
    if (sph.x + sph.w < box.m_vecMin.x) return false;
    if (sph.x - sph.w > box.m_vecMax.x) return false;
    if (sph.y + sph.w < box.m_vecMin.y) return false;
    if (sph.y - sph.w > box.m_vecMax.y) return false;
    if (sph.z + sph.w < box.m_vecMin.z) return false;
    if (sph.z - sph.w > box.m_vecMax.z) return false;
    return true;
}

static inline void MultiplyMatrixOwned(CMatrix& dst, const CMatrixOwned& lhs, const CMatrix& rhs) {
    dst.right.x = lhs.right.x * rhs.right.x + lhs.up.x * rhs.right.y + lhs.at.x * rhs.right.z;
    dst.right.y = lhs.right.y * rhs.right.x + lhs.up.y * rhs.right.y + lhs.at.y * rhs.right.z;
    dst.right.z = lhs.right.z * rhs.right.x + lhs.up.z * rhs.right.y + lhs.at.z * rhs.right.z;
    dst.right.pad = 0.0f;

    dst.up.x = lhs.right.x * rhs.up.x + lhs.up.x * rhs.up.y + lhs.at.x * rhs.up.z;
    dst.up.y = lhs.right.y * rhs.up.x + lhs.up.y * rhs.up.y + lhs.at.y * rhs.up.z;
    dst.up.z = lhs.right.z * rhs.up.x + lhs.up.z * rhs.up.y + lhs.at.z * rhs.up.z;
    dst.up.pad = 0.0f;

    dst.at.x = lhs.right.x * rhs.at.x + lhs.up.x * rhs.at.y + lhs.at.x * rhs.at.z;
    dst.at.y = lhs.right.y * rhs.at.x + lhs.up.y * rhs.at.y + lhs.at.y * rhs.at.z;
    dst.at.z = lhs.right.z * rhs.at.x + lhs.up.z * rhs.at.y + lhs.at.z * rhs.at.z;
    dst.at.pad = 0.0f;

    dst.pos.x = lhs.right.x * rhs.pos.x + lhs.up.x * rhs.pos.y + lhs.at.x * rhs.pos.z + lhs.pos.x;
    dst.pos.y = lhs.right.y * rhs.pos.x + lhs.up.y * rhs.pos.y + lhs.at.y * rhs.pos.z + lhs.pos.y;
    dst.pos.z = lhs.right.z * rhs.pos.x + lhs.up.z * rhs.pos.y + lhs.at.z * rhs.pos.z + lhs.pos.z;
    dst.pos.pad = 1.0f;
}

static inline void TransformPadByMatrix(CVectorPad& out, const CMatrix& mat, const CVectorPad& in) {
    out.x = mat.right.x * in.x + mat.up.x * in.y + mat.at.x * in.z + mat.pos.x;
    out.y = mat.right.y * in.x + mat.up.y * in.y + mat.at.y * in.z + mat.pos.y;
    out.z = mat.right.z * in.x + mat.up.z * in.y + mat.at.z * in.z + mat.pos.z;
}

static inline void TransformNormalByMatrix(CVectorPad& out, const CMatrix& mat, const CVectorPad& in) {
    out.x = mat.right.x * in.x + mat.up.x * in.y + mat.at.x * in.z;
    out.y = mat.right.y * in.x + mat.up.y * in.y + mat.at.y * in.z;
    out.z = mat.right.z * in.x + mat.up.z * in.y + mat.at.z * in.z;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (VU0 microprogram 0x3A0)
void CCollision_CollectSphereTriangles(CColTriangle* tris, s16* verts, CColModel* model, const CColSphere* sphere, s32 startTri, s32 endTri, s32* outIndices, s32* outCount, VuTriangle* vutri) {
    for (s32 i = startTri; i < endTri; i++) {
        CColTriangle* tri = &tris[i];
        const s16* va = GetVertexPointer(verts, tri->a);
        const s16* vb = GetVertexPointer(verts, tri->b);
        const s16* vc = GetVertexPointer(verts, tri->c);
        const CColTrianglePlane* plane = &model->m_pTrianglePlanes[i];
        UnpackVuVec(vutri->v0, va);
        UnpackVuVec3(vutri->v1, vb);
        UnpackVuVec(vutri->v2, vc);
        UnpackVuPlane(vutri->plane, plane);
        SphereToTriangleCompressed(sphere, vutri);
        if (GetVUresult()) {
            outIndices[*outCount] = i;
            (*outCount)++;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/collision", FUN_002b78d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CCollision_TestLineOfSight(const CColLine* line, const CMatrix* mat, CColModel* model, s32 ignoreSeeThrough, s32 ignoreShootThrough) {
    CMatrixOwned invMat;
    InvertMatrixTo(invMat, mat);

    CColLine localLine;
    FUN_0039e050(&localLine, 2, &invMat, line, 0x10);

    if (!FUN_0012a278(&localLine, AsColBox(model->m_boundBox))) {
        return 0;
    }

    for (s32 i = 0; i < (s32)model->m_nNumSpheres; i++) {
        if (ignoreSeeThrough && IsSeeThrough(model->m_pSpheres[i].m_nSurface)) {
            continue;
        }
        if (ignoreShootThrough && IsShootThrough(model->m_pSpheres[i].m_nSurface)) {
            continue;
        }
        if (FUN_00129d70(&localLine, &model->m_pSpheres[i])) {
            return 1;
        }
    }

    for (s32 i = 0; i < (s32)model->m_nNumBoxes; i++) {
        if (ignoreSeeThrough && IsSeeThrough(model->m_pBoxes[i].m_nSurface)) {
            continue;
        }
        if (ignoreShootThrough && IsShootThrough(model->m_pBoxes[i].m_nSurface)) {
            continue;
        }
        if (FUN_0012a278(&localLine, &model->m_pBoxes[i])) {
            return 1;
        }
    }

    FUN_00128db0(model);

    if (model->m_nNumTriangles != 0) {
        s32 numSubBoxes = model->m_nNumSubBoxes;
        if (numSubBoxes >= 2) {
            for (s32 i = 0; i < numSubBoxes; i++) {
                CColSubBox* sub = &model->m_pSubBoxes[i];
                CBox subBox;
                subBox.m_vecMin = sub->m_vecMin;
                subBox.m_vecMax = sub->m_vecMax;
                if (FUN_0012a278(&localLine, AsColBox(subBox))) {
                    return CCollision_TestLineOfSightTriangles(model, sub->m_nStartTri, sub->m_nEndTri + 1, ignoreSeeThrough, ignoreShootThrough, &localLine);
                }
            }
        } else {
            return CCollision_TestLineOfSightTriangles(model, 0, model->m_nNumTriangles, ignoreSeeThrough, ignoreShootThrough, &localLine);
        }
    }
    return 0;
}
#else
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_002b7a10(const CColLine* line, const CMatrix* mat, CColModel* model, s32 ignoreSeeThrough, s32 ignoreShootThrough) {
    CMatrixOwned invMat;
    InvertMatrixTo(invMat, mat);

    CColLine localLine;
    FUN_0039e050(&localLine, 2, &invMat, line, 0x10);

    if (!FUN_0012a278(&localLine, (const CColBox*)((u8*)model + 0x10))) {
        return 0;
    }

    for (s32 i = 0; i < (s32)model->m_nNumSpheres; i++) {
        if (ignoreSeeThrough && IsSeeThrough(model->m_pSpheres[i].m_nSurface)) {
            continue;
        }
        if (ignoreShootThrough && IsShootThrough(model->m_pSpheres[i].m_nSurface)) {
            continue;
        }
        if (FUN_00129d70(&localLine, &model->m_pSpheres[i])) {
            return 1;
        }
    }

    for (s32 i = 0; i < (s32)model->m_nNumBoxes; i++) {
        if (ignoreSeeThrough && IsSeeThrough(model->m_pBoxes[i].m_nSurface)) {
            continue;
        }
        if (ignoreShootThrough && IsShootThrough(model->m_pBoxes[i].m_nSurface)) {
            continue;
        }
        if (FUN_0012a278(&localLine, &model->m_pBoxes[i])) {
            return 1;
        }
    }

    FUN_00128db0(model);

    if (model->m_nNumTriangles != 0) {
        s32 numSubBoxes = model->m_nNumSubBoxes;
        if (numSubBoxes >= 2) {
            for (s32 i = 0; i < numSubBoxes; i++) {
                CColSubBox* sub = &model->m_pSubBoxes[i];
                CBox subBox = *(const CBox*)sub;
                if (FUN_0012a278(&localLine, (const CColBox*)&subBox)) {
                    return CCollision_TestLineOfSightTriangles(model, sub->m_nStartTri, sub->m_nEndTri + 1, ignoreSeeThrough, ignoreShootThrough, &localLine);
                }
            }
        } else {
            return CCollision_TestLineOfSightTriangles(model, 0, model->m_nNumTriangles, ignoreSeeThrough, ignoreShootThrough, &localLine);
        }
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CCollision_ProcessLineOfSight(const CColLine* line, const CMatrix* mat, CColModel* model, CColPoint* point, f32* minDist, s32 ignoreSeeThrough, s32 ignoreShootThrough) {
    CMatrixOwned invMat;
    InvertMatrixTo(invMat, mat);

    CColLine localLine;
    FUN_0039e050(&localLine, 2, &invMat, line, 0x10);

    f32 d = *minDist;
    if (d < 1.0f) {
        ShortenLine(localLine, d);
    }

    if (!FUN_0012a278(&localLine, AsColBox(model->m_boundBox))) {
        return 0;
    }

    f32 localDist = 1.0f;
    for (s32 i = 0; i < (s32)model->m_nNumSpheres; i++) {
        if (ignoreSeeThrough && IsSeeThrough(model->m_pSpheres[i].m_nSurface)) {
            continue;
        }
        if (ignoreShootThrough && IsShootThrough(model->m_pSpheres[i].m_nSurface)) {
            continue;
        }
        FUN_0012a038(&localLine, &model->m_pSpheres[i], point, &localDist);
    }

    for (s32 i = 0; i < (s32)model->m_nNumBoxes; i++) {
        if (ignoreSeeThrough && IsSeeThrough(model->m_pBoxes[i].m_nSurface)) {
            continue;
        }
        if (ignoreShootThrough && IsShootThrough(model->m_pBoxes[i].m_nSurface)) {
            continue;
        }
        FUN_0012a798(&localLine, &model->m_pBoxes[i], point, &localDist);
    }

    FUN_00128db0(model);

    if (model->m_nNumTriangles != 0) {
        s32 numSubBoxes = model->m_nNumSubBoxes;
        if (numSubBoxes >= 2) {
            for (s32 i = 0; i < numSubBoxes; i++) {
                CColSubBox* sub = &model->m_pSubBoxes[i];
                CBox subBox;
                subBox.m_vecMin = sub->m_vecMin;
                subBox.m_vecMax = sub->m_vecMax;
                if (FUN_0012a278(&localLine, AsColBox(subBox))) {
                    CCollision_ProcessLineOfSightTriangles(model, sub->m_nStartTri, sub->m_nEndTri + 1, ignoreSeeThrough, ignoreShootThrough, &localLine, point, &localDist);
                }
            }
        } else {
            CCollision_ProcessLineOfSightTriangles(model, 0, model->m_nNumTriangles, ignoreSeeThrough, ignoreShootThrough, &localLine, point, &localDist);
        }
    }

    if (localDist < 1.0f) {
        TransformColPointBack(point, mat);
        *minDist *= localDist;
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/collision", FUN_002b7e88);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CCollision_ProcessVerticalLine(const CColLine* line, const CMatrix* mat, CColModel* model, CColPoint* point, f32* minDist, s32 ignoreSeeThrough, s32 ignoreShootThrough, CStoredCollPoly* poly) {
    CMatrixOwned invMat;
    InvertMatrixTo(invMat, mat);

    CStoredCollPoly localPoly;
    CColLine localLine;
    FUN_0039e050(&localLine, 2, &invMat, line, 0x10);

    f32 d = *minDist;
    if (d < 1.0f) {
        ShortenLine(localLine, d);
    }

    if (!FUN_0012a278(&localLine, AsColBox(model->m_boundBox))) {
        return 0;
    }

    f32 localDist = 1.0f;
    for (s32 i = 0; i < (s32)model->m_nNumSpheres; i++) {
        FUN_0012a038(&localLine, &model->m_pSpheres[i], point, &localDist);
    }

    for (s32 i = 0; i < (s32)model->m_nNumBoxes; i++) {
        FUN_0012a798(&localLine, &model->m_pBoxes[i], point, &localDist);
    }

    FUN_00128db0(model);

    localPoly.valid = 0;
    if (model->m_nNumTriangles != 0) {
        s32 numSubBoxes = model->m_nNumSubBoxes;
        if (numSubBoxes >= 2) {
            for (s32 i = 0; i < numSubBoxes; i++) {
                CColSubBox* sub = &model->m_pSubBoxes[i];
                CBox subBox;
                subBox.m_vecMin = sub->m_vecMin;
                subBox.m_vecMax = sub->m_vecMax;
                if (FUN_0012a6e0(&localLine, AsColBox(subBox))) {
                    CCollision_ProcessVerticalLineTriangles(model, &localLine, point, &localDist, &localPoly, sub->m_nStartTri, sub->m_nEndTri + 1);
                }
            }
        } else {
            CCollision_ProcessVerticalLineTriangles(model, &localLine, point, &localDist, &localPoly, 0, model->m_nNumTriangles);
        }
    }

    if (localDist < 1.0f) {
        TransformColPointBack(point, mat);
        if (localPoly.valid && poly != NULL) {
            *poly = localPoly;
            for (s32 i = 0; i < 3; i++) {
                CVector localVertex;
                localVertex.x = poly->verts[i].x;
                localVertex.y = poly->verts[i].y;
                localVertex.z = poly->verts[i].z;
                CVector worldVertex;
                TransformVecByMatrix(worldVertex, mat, localVertex);
                poly->verts[i].x = worldVertex.x;
                poly->verts[i].y = worldVertex.y;
                poly->verts[i].z = worldVertex.z;
            }
        }
        *minDist *= localDist;
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/collision", FUN_002b8508);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (VU0 microprogram 0x68)
s32 CCollision_IsStoredPolyStillValidVerticalLine(f32 z, const CVectorPad* pos, CColPoint* point, CStoredCollPoly* poly) {
    if (!poly->valid) {
        return 0;
    }

    VuVector v0, v1, v2;
    v0.x = poly->verts[0].x; v0.y = poly->verts[0].y; v0.z = poly->verts[0].z;
    v1.x = poly->verts[1].x; v1.y = poly->verts[1].y; v1.z = poly->verts[1].z;
    v2.x = poly->verts[2].x; v2.y = poly->verts[2].y; v2.z = poly->verts[2].z;

    VuVector edge1, edge2, plane;
    edge1.x = v1.x - v0.x; edge1.y = v1.y - v0.y; edge1.z = v1.z - v0.z;
    edge2.x = v2.x - v0.x; edge2.y = v2.y - v0.y; edge2.z = v2.z - v0.z;

    plane.x = edge2.y * edge1.z - edge2.z * edge1.y;
    plane.y = edge2.z * edge1.x - edge2.x * edge1.z;
    plane.z = edge2.x * edge1.y - edge2.y * edge1.x;

    f32 lenSq = plane.x * plane.x + plane.y * plane.y + plane.z * plane.z;
    f32 invLen;
    __asm__("rsqrt.s\t%0,%1,%2" : "=f"(invLen) : "f"(1.0f), "f"(lenSq));
    plane.x *= invLen;
    plane.y *= invLen;
    plane.z *= invLen;
    plane.w = plane.x * v0.x + plane.y * v0.y + plane.z * v0.z;

    VuVector p0, p1, hit;
    p0.x = pos->x; p0.y = pos->y; p0.z = pos->z; p0.w = pos->pad;
    p1 = p0;
    p1.z = z;

    if (LineToTriangleCollisionVu(p0, p1, v0, v1, v2, plane, hit)) {
        point->m_vecPosition.x = hit.x;
        point->m_vecPosition.y = hit.y;
        point->m_vecPosition.z = hit.z;
        point->m_vecPosition.pad = hit.w;
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/collision", FUN_002b8d00);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (VU0-accelerated ProcessColModels)
s32 CCollision_ProcessColModels(const CMatrix* matA, CColModel* modelA, const CMatrix* matB, CColModel* modelB, CColPoint* colPoints, CColPoint* linePoints, f32* lineDists) {
    VuVector* aSpheresA = reinterpret_cast<VuVector*>(0x70000000);
    VuVector* aSpheresB = reinterpret_cast<VuVector*>(0x70000800);
    VuVector* aLinesA = reinterpret_cast<VuVector*>(0x70001000);
    s32* aSphereIndicesA = reinterpret_cast<s32*>(0x70001200);
    s32* aSphereIndicesB = reinterpret_cast<s32*>(0x70001400);
    s32* aBoxIndicesB = reinterpret_cast<s32*>(0x70001600);
    s32* aTriangleIndicesB = reinterpret_cast<s32*>(0x70001680);
    s32* aCollided = reinterpret_cast<s32*>(0x70001FE0);
    CMatrix* matAB = reinterpret_cast<CMatrix*>(0x70002020);
    CMatrix* matBA = reinterpret_cast<CMatrix*>(0x70002070);

    {
        CMatrixOwned invB;
        InvertMatrixTo(invB, matB);
        MultiplyMatrixOwned(*matAB, invB, *matA);
    }

    VuVector bsphereAB;
    bsphereAB.x = matAB->right.x * modelA->m_boundSphere.m_vecCenter.x +
                  matAB->up.x * modelA->m_boundSphere.m_vecCenter.y +
                  matAB->at.x * modelA->m_boundSphere.m_vecCenter.z + matAB->pos.x;
    bsphereAB.y = matAB->right.y * modelA->m_boundSphere.m_vecCenter.x +
                  matAB->up.y * modelA->m_boundSphere.m_vecCenter.y +
                  matAB->at.y * modelA->m_boundSphere.m_vecCenter.z + matAB->pos.y;
    bsphereAB.z = matAB->right.z * modelA->m_boundSphere.m_vecCenter.x +
                  matAB->up.z * modelA->m_boundSphere.m_vecCenter.y +
                  matAB->at.z * modelA->m_boundSphere.m_vecCenter.z + matAB->pos.z;
    bsphereAB.w = modelA->m_boundSphere.m_fRadius;

    if (!TestSphereBoxVuBox(bsphereAB, modelB->m_boundBox)) {
        return 0;
    }

    if (modelA->m_nNumSpheres != 0) {
        FUN_0039dfe0(aSpheresA, modelA->m_nNumSpheres, matAB, modelA->m_pSpheres, 0x20);
        for (s32 i = 0; i < (s32)modelA->m_nNumSpheres; i++) {
            aSpheresA[i].w = modelA->m_pSpheres[i].m_fRadius;
        }
    }

    s32 numSpheresA = 0;
    for (s32 i = 0; i < (s32)modelA->m_nNumSpheres; i++) {
        if (TestSphereBoxVuBox(aSpheresA[i], modelB->m_boundBox)) {
            aSphereIndicesA[numSpheresA++] = i;
        }
    }

    if (numSpheresA == 0 && modelA->m_nNumLines == 0) {
        return 0;
    }

    {
        CMatrixOwned invA;
        InvertMatrixTo(invA, matA);
        MultiplyMatrixOwned(*matBA, invA, *matB);
    }

    s32 numSpheresB = 0;
    if (modelB->m_nNumSpheres != 0) {
        FUN_0039dfe0(aSpheresB, modelB->m_nNumSpheres, matBA, modelB->m_pSpheres, 0x20);
        for (s32 i = 0; i < (s32)modelB->m_nNumSpheres; i++) {
            aSpheresB[i].w = modelB->m_pSpheres[i].m_fRadius;
        }
        for (s32 i = 0; i < (s32)modelB->m_nNumSpheres; i++) {
            if (TestSphereBoxVuBox(aSpheresB[i], modelA->m_boundBox)) {
                aSphereIndicesB[numSpheresB++] = i;
            }
        }
    }

    s32 numBoxesB = 0;
    for (s32 i = 0; i < (s32)modelB->m_nNumBoxes; i++) {
        if (TestSphereBoxVuColBox(bsphereAB, modelB->m_pBoxes[i])) {
            aBoxIndicesB[numBoxesB++] = i;
        }
    }

    FUN_00128db0(modelB);

    s32 numTrianglesB = 0;
    VuTriangle collectTri;
    CColSphere bsphereCol;
    bsphereCol.m_vecCenter.x = bsphereAB.x;
    bsphereCol.m_vecCenter.y = bsphereAB.y;
    bsphereCol.m_vecCenter.z = bsphereAB.z;
    bsphereCol.m_fRadius = bsphereAB.w;
    if (modelB->m_nNumTriangles != 0) {
        if (modelB->m_nNumSubBoxes < 2) {
            CCollision_CollectSphereTriangles(modelB->m_pTriangles, modelB->m_pVertices, modelB,
                &bsphereCol, 0, modelB->m_nNumTriangles, aTriangleIndicesB, &numTrianglesB, &collectTri);
        } else {
            for (s32 i = 0; i < (s32)modelB->m_nNumSubBoxes; i++) {
                CColSubBox* sub = &modelB->m_pSubBoxes[i];
                if (TestSphereBoxVuSubBox(bsphereAB, *sub)) {
                    CCollision_CollectSphereTriangles(modelB->m_pTriangles, modelB->m_pVertices, modelB,
                        &bsphereCol, sub->m_nStartTri, sub->m_nEndTri + 1, aTriangleIndicesB, &numTrianglesB, &collectTri);
                }
            }
        }
    }

    if (numSpheresB == 0 && numBoxesB == 0 && numTrianglesB == 0) {
        return 0;
    }

    s32 numCollisions = 0;
    colPoints[0].m_fDepth = -1.0f;

    for (s32 i = 0; i < numSpheresA; i++) {
        s32 indexA = aSphereIndicesA[i];
        CColSphere* sphA = &modelA->m_pSpheres[indexA];
        VuVector* vusphA = &aSpheresA[indexA];
        CColPoint* curPoint = &colPoints[numCollisions];

        f32 coldist = 1.0e24f;
        s32 hasCollided = 0;

        CColSphere sphereVu;
        sphereVu.m_vecCenter.x = vusphA->x;
        sphereVu.m_vecCenter.y = vusphA->y;
        sphereVu.m_vecCenter.z = vusphA->z;
        sphereVu.m_fRadius = vusphA->w;

        for (s32 j = 0; j < numSpheresB; j++) {
            s32 indexB = aSphereIndicesB[j];
            if (FUN_00128f60(&sphereVu, &modelB->m_pSpheres[indexB], curPoint, &coldist)) {
                curPoint->m_nSurfaceTypeA = sphA->m_nSurface;
                curPoint->m_nPieceTypeA = sphA->m_nPiece;
                hasCollided = 1;
            }
        }
        for (s32 j = 0; j < numBoxesB; j++) {
            s32 indexB = aBoxIndicesB[j];
            if (FUN_00129150(&sphereVu, &modelB->m_pBoxes[indexB], curPoint, &coldist)) {
                curPoint->m_nSurfaceTypeA = sphA->m_nSurface;
                curPoint->m_nPieceTypeA = sphA->m_nPiece;
                hasCollided = 1;
            }
        }

        if (numTrianglesB != 0) {
            VuTriangle vutri;
            s32 k = aTriangleIndicesB[0];
            CColTriangle* tri = &modelB->m_pTriangles[k];
            UnpackTriangleVu(vutri, modelB->m_pVertices, *tri, modelB->m_pTrianglePlanes[k]);
            SphereToTriangleCompressed(vusphA, &vutri);
            CColTriangle* lastTri = tri;

            for (s32 j = 1; j < numTrianglesB; j++) {
                k = aTriangleIndicesB[j];
                tri = &modelB->m_pTriangles[k];
                UnpackTriangleVu(vutri, modelB->m_pVertices, *tri, modelB->m_pTrianglePlanes[k]);

                VuVector point, normal;
                f32 depth;
                s32 registered = 0;
                if (GetVUresultFull(point, normal, depth)) {
                    depth = sphA->m_fRadius - depth;
                    if (depth > curPoint->m_fDepth) {
                        curPoint->m_vecPosition.x = point.x;
                        curPoint->m_vecPosition.y = point.y;
                        curPoint->m_vecPosition.z = point.z;
                        curPoint->m_vecPosition.pad = point.w;
                        curPoint->m_vecNormal.x = normal.x;
                        curPoint->m_vecNormal.y = normal.y;
                        curPoint->m_vecNormal.z = normal.z;
                        curPoint->m_vecNormal.pad = normal.w;
                        curPoint->m_fDepth = depth;
                        curPoint->m_nSurfaceTypeA = sphA->m_nSurface;
                        curPoint->m_nPieceTypeA = sphA->m_nPiece;
                        curPoint->m_nSurfaceTypeB = lastTri->m_nSurface;
                        curPoint->m_nPieceTypeB = 0;
                        registered = 1;
                    }
                }
                if (registered) {
                    hasCollided = 1;
                }

                SphereToTriangleCompressed(vusphA, &vutri);
                lastTri = tri;
            }

            VuVector point, normal;
            f32 depth;
            if (GetVUresultFull(point, normal, depth)) {
                depth = sphA->m_fRadius - depth;
                if (depth > curPoint->m_fDepth) {
                    curPoint->m_vecPosition.x = point.x;
                    curPoint->m_vecPosition.y = point.y;
                    curPoint->m_vecPosition.z = point.z;
                    curPoint->m_vecPosition.pad = point.w;
                    curPoint->m_vecNormal.x = normal.x;
                    curPoint->m_vecNormal.y = normal.y;
                    curPoint->m_vecNormal.z = normal.z;
                    curPoint->m_vecNormal.pad = normal.w;
                    curPoint->m_fDepth = depth;
                    curPoint->m_nSurfaceTypeA = sphA->m_nSurface;
                    curPoint->m_nPieceTypeA = sphA->m_nPiece;
                    curPoint->m_nSurfaceTypeB = lastTri->m_nSurface;
                    curPoint->m_nPieceTypeB = 0;
                    hasCollided = 1;
                }
            }
        }

        if (hasCollided) {
            numCollisions++;
            if (numCollisions == 32) {
                break;
            }
            colPoints[numCollisions].m_fDepth = -1.0f;
        }
    }

    for (s32 i = 0; i < numCollisions; i++) {
        CVectorPad pos;
        pos.x = colPoints[i].m_vecPosition.x;
        pos.y = colPoints[i].m_vecPosition.y;
        pos.z = colPoints[i].m_vecPosition.z;
        CVectorPad worldPos;
        TransformPadByMatrix(worldPos, *matB, pos);
        colPoints[i].m_vecPosition.x = worldPos.x;
        colPoints[i].m_vecPosition.y = worldPos.y;
        colPoints[i].m_vecPosition.z = worldPos.z;

        CVectorPad normal;
        normal.x = colPoints[i].m_vecNormal.x;
        normal.y = colPoints[i].m_vecNormal.y;
        normal.z = colPoints[i].m_vecNormal.z;
        CVectorPad worldNormal;
        TransformNormalByMatrix(worldNormal, *matB, normal);
        colPoints[i].m_vecNormal.x = worldNormal.x;
        colPoints[i].m_vecNormal.y = worldNormal.y;
        colPoints[i].m_vecNormal.z = worldNormal.z;
    }

    if (modelA->m_nNumLines != 0) {
        FUN_0039e050(aLinesA, modelA->m_nNumLines * 2, matAB, modelA->m_pLines, 0x10);
    }

    for (s32 i = 0; i < (s32)modelA->m_nNumLines; i++) {
        aCollided[i] = 0;
        VuVector* lineA = &aLinesA[i * 2];

        for (s32 j = 0; j < numSpheresB; j++) {
            s32 indexB = aSphereIndicesB[j];
            if (FUN_0012a038(lineA, &modelB->m_pSpheres[indexB], &linePoints[i], &lineDists[i])) {
                aCollided[i] = 1;
            }
        }
        for (s32 j = 0; j < numBoxesB; j++) {
            s32 indexB = aBoxIndicesB[j];
            if (FUN_0012a798(lineA, &modelB->m_pBoxes[indexB], &linePoints[i], &lineDists[i])) {
                aCollided[i] = 1;
            }
        }

        if (numTrianglesB != 0) {
            VuTriangle vutri;
            s32 k = aTriangleIndicesB[0];
            CColTriangle* tri = &modelB->m_pTriangles[k];
            UnpackTriangleVu(vutri, modelB->m_pVertices, *tri, modelB->m_pTrianglePlanes[k]);
            LineToTriangleCompressedVu(lineA[0], lineA[1], vutri);
            CColTriangle* lastTri = tri;

            for (s32 j = 1; j < numTrianglesB; j++) {
                k = aTriangleIndicesB[j];
                tri = &modelB->m_pTriangles[k];
                UnpackTriangleVu(vutri, modelB->m_pVertices, *tri, modelB->m_pTrianglePlanes[k]);

                VuVector point, normal;
                s32 registered = 0;
                if (GetVUresultFull(point, normal, D_0051CFE0)) {
                    if (D_0051CFE0 < lineDists[i]) {
                        linePoints[i].m_vecPosition.x = point.x;
                        linePoints[i].m_vecPosition.y = point.y;
                        linePoints[i].m_vecPosition.z = point.z;
                        linePoints[i].m_vecPosition.pad = point.w;
                        linePoints[i].m_vecNormal.x = normal.x;
                        linePoints[i].m_vecNormal.y = normal.y;
                        linePoints[i].m_vecNormal.z = normal.z;
                        linePoints[i].m_vecNormal.pad = normal.w;
                        lineDists[i] = D_0051CFE0;
                        linePoints[i].m_nSurfaceTypeA = 0;
                        linePoints[i].m_nPieceTypeA = 0;
                        linePoints[i].m_nSurfaceTypeB = lastTri->m_nSurface;
                        linePoints[i].m_nPieceTypeB = 0;
                        registered = 1;
                    }
                }
                if (registered) {
                    aCollided[i] = 1;
                }

                LineToTriangleCompressedVu(lineA[0], lineA[1], vutri);
                lastTri = tri;
            }

            VuVector point, normal;
            if (GetVUresultFull(point, normal, D_0051CFE0)) {
                if (D_0051CFE0 < lineDists[i]) {
                    linePoints[i].m_vecPosition.x = point.x;
                    linePoints[i].m_vecPosition.y = point.y;
                    linePoints[i].m_vecPosition.z = point.z;
                    linePoints[i].m_vecPosition.pad = point.w;
                    linePoints[i].m_vecNormal.x = normal.x;
                    linePoints[i].m_vecNormal.y = normal.y;
                    linePoints[i].m_vecNormal.z = normal.z;
                    linePoints[i].m_vecNormal.pad = normal.w;
                    lineDists[i] = D_0051CFE0;
                    linePoints[i].m_nSurfaceTypeA = 0;
                    linePoints[i].m_nPieceTypeA = 0;
                    linePoints[i].m_nSurfaceTypeB = lastTri->m_nSurface;
                    linePoints[i].m_nPieceTypeB = 0;
                    aCollided[i] = 1;
                }
            }
        }

        if (aCollided[i]) {
            CVectorPad pos;
            pos.x = linePoints[i].m_vecPosition.x;
            pos.y = linePoints[i].m_vecPosition.y;
            pos.z = linePoints[i].m_vecPosition.z;
            CVectorPad worldPos;
            TransformPadByMatrix(worldPos, *matB, pos);
            linePoints[i].m_vecPosition.x = worldPos.x;
            linePoints[i].m_vecPosition.y = worldPos.y;
            linePoints[i].m_vecPosition.z = worldPos.z;

            CVectorPad normal;
            normal.x = linePoints[i].m_vecNormal.x;
            normal.y = linePoints[i].m_vecNormal.y;
            normal.z = linePoints[i].m_vecNormal.z;
            CVectorPad worldNormal;
            TransformNormalByMatrix(worldNormal, *matB, normal);
            linePoints[i].m_vecNormal.x = worldNormal.x;
            linePoints[i].m_vecNormal.y = worldNormal.y;
            linePoints[i].m_vecNormal.z = worldNormal.z;
        }
    }

    return numCollisions;
}
#else
INCLUDE_ASM("asm/nonmatchings/collision", FUN_002b8ed0);
#endif

// Logic-verified against ee-gcc2.95.3 (VU0 microprogram 0x3A0)
s32 CCollision_TestSphereTriangle(const CColSphere* sph, const s16* verts, const CColTriangle* tri, const CColTrianglePlane* plane) {
    VuTriangle vuTri;
    VuVector sphereVec;
    __asm__ __volatile__(
        ".set noreorder\n"
        "lq $8, 0(%0)\n"
        "sq $8, 0(%1)\n"
        ".set reorder\n"
        : : "r"(sph), "r"(&sphereVec) : "$8", "memory");
    sphereVec.w = sph->m_fRadius;
    u16 offsetA = tri->a, offsetB = tri->b, offsetC = tri->c;
    const s16* vertA = GetVertexPointer(verts, offsetA);
    const s16* vertB = GetVertexPointer(verts, offsetB);
    const s16* vertC = GetVertexPointer(verts, offsetC);
    UnpackVuVec(vuTri.v0, vertA);
    UnpackVuVec3(vuTri.v1, vertB);
    UnpackVuVec(vuTri.v2, vertC);
    UnpackVuPlane(vuTri.plane, plane);
    SphereToTriangleCompressed(&sphereVec, &vuTri);
    s32 hit;
    __asm__ __volatile__(".set noreorder\ncfc2.i %0, $vi1\nsltu %0, $0, %0\n.set reorder\n" : "=r"(hit));
    return hit;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (VU0 line/triangle test with surface filter)
s32 CCollision_TestLineOfSightSurface(const CColLine* line, const CMatrix* mat, CColModel* model, u8 surfaceFilter) {
    CMatrixOwned invMat;
    InvertMatrixTo(invMat, mat);

    CColLine localLine;
    FUN_0039e050(&localLine, 2, &invMat, line, 0x10);

    if (!FUN_0012a278(&localLine, AsColBox(model->m_boundBox))) {
        return 0;
    }

    FUN_00128db0(model);

    s32 numTriangles = model->m_nNumTriangles;
    if (numTriangles != 0) {
        VuTriangle vutri;
        s32 lastTri = -1;
        for (s32 i = 0; i < numTriangles; i++) {
            CColTriangle* tri = &model->m_pTriangles[i];
            if (tri->m_nSurface != surfaceFilter) {
                continue;
            }
            if (lastTri >= 0 && GetVUresult()) {
                return 1;
            }
            UnpackTriangleVu(vutri, model->m_pVertices, *tri, model->m_pTrianglePlanes[i]);
            LineToTriangleCompressedLine(localLine, vutri);
            lastTri = i;
        }
        if (lastTri >= 0 && GetVUresult()) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/collision", FUN_002bab80);
#endif

}
