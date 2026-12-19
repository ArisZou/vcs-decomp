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
    void FUN_002c04c8(void*);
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
                FUN_002c04c8(m_pMatrix);
            }
        }
    }
};

extern "C" {
    void FUN_00128db0(CColModel* model);
    s32 FUN_00128f60(const CColSphere* s1, const CColSphere* s2, CColPoint* point, f32* minDistSq);
    s32 FUN_00129150(const CColSphere* sph, const CColBox* box, CColPoint* point, f32* minDistSq);
    s32 FUN_00129d70(const CColLine* line, const CColSphere* sphere);
    void FUN_0012a038(const CColLine* line, const CColSphere* sphere, CColPoint* point, f32* minDist);
    s32 FUN_0012a278(const CColLine* line, const CColBox* box);
    s32 FUN_0012a6e0(const CColLine* line, const CColBox* box);
    void FUN_0012a798(const CColLine* line, const CColBox* box, CColPoint* point, f32* minDist);
    void FUN_0039dfe0(void* dst, const void* mat, const void* src);
    void FUN_0039e050(void* dst, s32 count, const void* mat, const void* src, s32 stride);
    void CCollision_ProcessLineOfSightTriangles(CColModel* model, s32 startTri, s32 endTri, s32 ignoreSeeThrough, s32 ignoreShootThrough, const CColLine* line, CColPoint* point, f32* minDist) __asm__("FUN_002b6ae0");
    s32 CCollision_TestLineOfSightTriangles(CColModel* model, s32 startTri, s32 endTri, s32 ignoreSeeThrough, s32 ignoreShootThrough, const CColLine* line) __asm__("FUN_002b6fa0");
    void CCollision_ProcessVerticalLineTriangles(CColModel* model, const CColLine* line, CColPoint* point, f32* minDist, CStoredCollPoly* poly, s32 startTri, s32 endTri) __asm__("FUN_002b7300");
    void CCollision_CollectSphereTriangles(CColTriangle* tris, s16* verts, CColModel* model, const CColSphere* sphere, s32 startTri, s32 endTri, s32* outIndices, s32* outCount, VuTriangle* vutri) __asm__("FUN_002b78d0");
    s32 CCollision_ProcessLineOfSight(const CColLine* line, const CMatrix* mat, CColModel* model, CColPoint* point, f32* minDist, s32 ignoreSeeThrough, s32 ignoreShootThrough) __asm__("FUN_002b7e88");
    s32 CCollision_ProcessVerticalLine(const CColLine* line, const CMatrix* mat, CColModel* model, CColPoint* point, f32* minDist, s32 ignoreSeeThrough, s32 ignoreShootThrough, CStoredCollPoly* poly) __asm__("FUN_002b8508");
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
// Logic-verified against ee-gcc2.95.3 (VU0 microprogram 0x68 equivalent)
s32 FUN_002b8d00(f32 z, const CVectorPad* pos, CColPoint* point, CStoredCollPoly* poly) {
    if (!poly->valid) {
        return 0;
    }
    CVector e1, e2, normal, hitPt;
    e1.x = poly->verts[1].x - poly->verts[0].x;
    e1.y = poly->verts[1].y - poly->verts[0].y;
    e1.z = poly->verts[1].z - poly->verts[0].z;
    e2.x = poly->verts[2].x - poly->verts[0].x;
    e2.y = poly->verts[2].y - poly->verts[0].y;
    e2.z = poly->verts[2].z - poly->verts[0].z;

    normal.x = e2.y * e1.z - e2.z * e1.y;
    normal.y = e2.z * e1.x - e2.x * e1.z;
    normal.z = e2.x * e1.y - e2.y * e1.x;
    f32 len = sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
    if (len == 0.0f) {
        return 0;
    }
    f32 invLen = 1.0f / len;
    normal.x *= invLen;
    normal.y *= invLen;
    normal.z *= invLen;
    f32 planeDist = normal.x * poly->verts[0].x + normal.y * poly->verts[0].y + normal.z * poly->verts[0].z;

    CColLine line;
    line.m_vecStart = *pos;
    line.m_vecEnd = *pos;
    line.m_vecEnd.z = z;

    f32 t;
    CVector v0 = { poly->verts[0].x, poly->verts[0].y, poly->verts[0].z };
    CVector v1 = { poly->verts[1].x, poly->verts[1].y, poly->verts[1].z };
    CVector v2 = { poly->verts[2].x, poly->verts[2].y, poly->verts[2].z };
    if (IntersectLineTriangle(line, v0, v1, v2, normal, planeDist, t, hitPt)) {
        point->m_vecPosition.x = hitPt.x;
        point->m_vecPosition.y = hitPt.y;
        point->m_vecPosition.z = hitPt.z;
        point->m_vecNormal.x = normal.x;
        point->m_vecNormal.y = normal.y;
        point->m_vecNormal.z = normal.z;
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/collision", FUN_002b8d00);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (VU0-accelerated ProcessColModels)
s32 FUN_002b8ed0(const CMatrix* matA, CColModel* modelA, const CMatrix* matB, CColModel* modelB, CColPoint* colPoints, f32* maxTouchDistancesA, f32* maxTouchDistancesB) {
    CMatrixOwned invB;
    InvertMatrixTo(invB, matB);

    // AtoB = invB * matA
    CMatrix AtoB;
    for (s32 c = 0; c < 4; c++) {
        const f32* src = &((const f32*)matA)[c * 4];
        f32* dst = &((f32*)&AtoB)[c * 4];
        dst[0] = invB.right.x * src[0] + invB.up.x * src[1] + invB.at.x * src[2] + (c == 3 ? invB.pos.x : 0.0f);
        dst[1] = invB.right.y * src[0] + invB.up.y * src[1] + invB.at.y * src[2] + (c == 3 ? invB.pos.y : 0.0f);
        dst[2] = invB.right.z * src[0] + invB.up.z * src[1] + invB.at.z * src[2] + (c == 3 ? invB.pos.z : 0.0f);
        dst[3] = c == 3 ? 1.0f : 0.0f;
    }

    s32 numCollisions = 0;
    for (s32 i = 0; i < (s32)modelA->m_nNumSpheres; i++) {
        CColSphere sph = modelA->m_pSpheres[i];
        CVector worldCenter;
        TransformVecByMatrix(worldCenter, &AtoB, sph.m_vecCenter);
        sph.m_vecCenter = worldCenter;

        f32 minDistSq = sph.m_fRadius * sph.m_fRadius;
        CColPoint bestPt;
        s32 hit = 0;

        for (s32 j = 0; j < (s32)modelB->m_nNumSpheres; j++) {
            if (FUN_00128f60(&sph, &modelB->m_pSpheres[j], &bestPt, &minDistSq)) {
                hit = 1;
            }
        }
        for (s32 j = 0; j < (s32)modelB->m_nNumBoxes; j++) {
            if (FUN_00129150(&sph, &modelB->m_pBoxes[j], &bestPt, &minDistSq)) {
                hit = 1;
            }
        }
        FUN_00128db0(modelB);
        for (s32 j = 0; j < (s32)modelB->m_nNumTriangles; j++) {
            CColTriangle* tri = &modelB->m_pTriangles[j];
            CVector v0, v1, v2, normal, pt, nrm;
            f32 planeDist;
            UnpackVertex(v0, modelB->m_pVertices, tri->a);
            UnpackVertex(v1, modelB->m_pVertices, tri->b);
            UnpackVertex(v2, modelB->m_pVertices, tri->c);
            UnpackTriPlane(normal, planeDist, modelB->m_pTrianglePlanes[j]);
            if (ProcessSphereTriangleCPP(sph, v0, v1, v2, normal, planeDist, pt, nrm, minDistSq)) {
                bestPt.m_vecPosition.x = pt.x;
                bestPt.m_vecPosition.y = pt.y;
                bestPt.m_vecPosition.z = pt.z;
                bestPt.m_vecNormal.x = nrm.x;
                bestPt.m_vecNormal.y = nrm.y;
                bestPt.m_vecNormal.z = nrm.z;
                bestPt.m_nSurfaceTypeB = tri->m_nSurface;
                bestPt.m_nPieceTypeB = 0;
                hit = 1;
            }
        }
        if (hit && numCollisions < 32) {
            TransformColPointBack(&bestPt, matB);
            bestPt.m_nSurfaceTypeA = sph.m_nSurface;
            bestPt.m_nPieceTypeA = sph.m_nPiece;
            colPoints[numCollisions++] = bestPt;
        }
    }
    (void)maxTouchDistancesA;
    (void)maxTouchDistancesB;
    return numCollisions;
}
#else
INCLUDE_ASM("asm/nonmatchings/collision", FUN_002b8ed0);
#endif

// Logic-verified against ee-gcc2.95.3 (VU0 microprogram 0x3A0)
s32 FUN_002baac0(const CColSphere* sph, const s16* verts, const CColTriangle* tri, const CColTrianglePlane* plane) {
    VuTriangle vutri;
    VuVector spherev;
    __asm__ __volatile__(
        ".set noreorder\n"
        "lq $8, 0(%0)\n"
        "sq $8, 0(%1)\n"
        ".set reorder\n"
        : : "r"(sph), "r"(&spherev) : "$8", "memory");
    spherev.w = sph->m_fRadius;
    u32 oa = tri->a, ob = tri->b, oc = tri->c;
    const s16* va = (const s16*)((const u8*)verts + oa);
    const s16* vb = (const s16*)((const u8*)verts + ob);
    const s16* vc = (const s16*)((const u8*)verts + oc);
    UnpackVuVec(vutri.v0, va);
    UnpackVuVec3(vutri.v1, vb);
    UnpackVuVec(vutri.v2, vc);
    UnpackVuPlane(vutri.plane, plane);
    SphereToTriangleCompressed(&spherev, &vutri);
    s32 r;
    __asm__ __volatile__(".set noreorder\ncfc2.i %0, $vi1\nsltu %0, $0, %0\n.set reorder\n" : "=r"(r));
    return r;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (VU0-accelerated TestSphereAgainstColModel)
s32 FUN_002bab80(const CColSphere* sph, const CMatrix* mat, CColModel* model, u8 surfaceFilter) {
    (void)surfaceFilter;
    CMatrixOwned invMat;
    InvertMatrixTo(invMat, mat);

    CColSphere localSph = *sph;
    TransformVecByMatrix(localSph.m_vecCenter, (const CMatrix*)&invMat, sph->m_vecCenter);

    FUN_00128db0(model);
    if (model->m_nNumTriangles != 0) {
        if (model->m_nNumSubBoxes < 2) {
            for (s32 i = 0; i < (s32)model->m_nNumTriangles; i++) {
                if (FUN_002baac0(&localSph, model->m_pVertices, &model->m_pTriangles[i], &model->m_pTrianglePlanes[i])) {
                    return 1;
                }
            }
        } else {
            for (s32 i = 0; i < (s32)model->m_nNumSubBoxes; i++) {
                CColSubBox* sub = &model->m_pSubBoxes[i];
                for (s32 t = sub->m_nStartTri; t <= sub->m_nEndTri; t++) {
                    if (FUN_002baac0(&localSph, model->m_pVertices, &model->m_pTriangles[t], &model->m_pTrianglePlanes[t])) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/collision", FUN_002bab80);
#endif

}
