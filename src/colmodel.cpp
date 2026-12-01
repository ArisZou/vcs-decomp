#include "common.h"
#include "CCollision.h"

extern "C" {
    void FUN_0031a1c0(f32 radius, CSphere* sphere, const CVector* center);
    void FUN_001aa8a0(CBox* box, const CVector* min, const CVector* max);
    void FUN_001aa938(CColBox* dst, const CColBox* src);
    void FUN_0036aa30(CColTrianglePlane* plane, const s16* verts, const CColTriangle* tri);
    void FUN_00128e90(CColModel* model);
    void* FUN_002bd178(s32 size);
    void FUN_002bd1a8(void* ptr);
    void FUN_002bd1d8(void* ptr);
}

extern "C" {

CColModel* FUN_00288440(CColModel* self) {
    CBox* box = &self->m_boundBox;
    CVector zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    FUN_0031a1c0(0.0001f, &self->m_boundSphere, &zero);

    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    CVector zeroMax;
    zeroMax.x = 0.0f;
    zeroMax.y = 0.0f;
    zeroMax.z = 0.0f;
    FUN_001aa8a0(box, &zero, &zeroMax);

    self->m_nNumSubBoxes = 0;
    self->m_pSubBoxes = NULL;
    self->m_nNumSpheres = 0;
    self->m_pSpheres = NULL;
    self->m_nLevel = 0;
    self->m_pLines = NULL;
    self->m_nNumBoxes = 0;
    self->m_pBoxes = NULL;
    self->m_nNumTriangles = 0;
    self->m_pVertices = NULL;
    self->m_pTriangles = NULL;
    self->m_pTrianglePlanes = NULL;
    self->m_nFlags = 0;
    return self;
}

void FUN_00288b98(CColModel* self);
void FUN_00288c30(CColModel* self);

void FUN_002884f0(CColModel* self, s32 __in_chrg) {
    FUN_00288b98(self);
    FUN_00288c30(self);
    if (__in_chrg & 1) {
        FUN_002bd1a8(self);
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CColModel* FUN_00288540(CColModel* self, const CColModel* other) {
    self->m_boundSphere = other->m_boundSphere;
    self->m_boundBox = other->m_boundBox;

    u8 numSubBoxes = other->m_nNumSubBoxes;
    if (numSubBoxes == 0) {
        self->m_nNumSubBoxes = 0;
        if (self->m_pSubBoxes) {
            FUN_002bd1d8(self->m_pSubBoxes);
        }
        self->m_pSubBoxes = NULL;
    } else {
        if (self->m_nNumSubBoxes != numSubBoxes) {
            self->m_nNumSubBoxes = numSubBoxes;
            if (self->m_pSubBoxes) {
                FUN_002bd1d8(self->m_pSubBoxes);
            }
            u8 cnt = self->m_nNumSubBoxes;
            self->m_pSubBoxes = (CColSubBox*)FUN_002bd178((u32)cnt * sizeof(CColSubBox));
        }
        for (u16 i = 0; i < self->m_nNumSubBoxes; i++) {
            self->m_pSubBoxes[i].m_vecMin = other->m_pSubBoxes[i].m_vecMin;
            self->m_pSubBoxes[i].m_vecMax = other->m_pSubBoxes[i].m_vecMax;
            self->m_pSubBoxes[i].m_nStartTri = other->m_pSubBoxes[i].m_nStartTri;
            self->m_pSubBoxes[i].m_nEndTri = other->m_pSubBoxes[i].m_nEndTri;
        }
    }

    u8 numSpheres = other->m_nNumSpheres;
    if (numSpheres == 0) {
        self->m_nNumSpheres = 0;
        if (self->m_pSpheres) {
            FUN_002bd1d8(self->m_pSpheres);
        }
        self->m_pSpheres = NULL;
    } else {
        if (self->m_nNumSpheres != numSpheres) {
            self->m_nNumSpheres = numSpheres;
            if (self->m_pSpheres) {
                FUN_002bd1d8(self->m_pSpheres);
            }
            self->m_pSpheres = (CColSphere*)FUN_002bd178((u32)self->m_nNumSpheres * sizeof(CColSphere));
        }
        for (u16 i = 0; i < self->m_nNumSpheres; i++) {
            self->m_pSpheres[i] = other->m_pSpheres[i];
        }
    }

    u8 numLines = other->m_nLevel;
    if (numLines == 0) {
        self->m_nLevel = 0;
        if (self->m_pLines) {
            FUN_002bd1d8(self->m_pLines);
        }
        self->m_pLines = NULL;
    } else {
        if (self->m_nLevel != numLines) {
            self->m_nLevel = numLines;
            if (self->m_pLines) {
                FUN_002bd1d8(self->m_pLines);
            }
            self->m_pLines = FUN_002bd178((u32)self->m_nLevel * sizeof(CColLine));
        }
        for (u16 i = 0; i < self->m_nLevel; i++) {
            ((CColLine*)self->m_pLines)[i] = ((CColLine*)other->m_pLines)[i];
        }
    }

    u16 numBoxes = other->m_nNumBoxes;
    if (numBoxes == 0) {
        self->m_nNumBoxes = 0;
        if (self->m_pBoxes) {
            FUN_002bd1d8(self->m_pBoxes);
        }
        self->m_pBoxes = NULL;
    } else {
        if (self->m_nNumBoxes != numBoxes) {
            self->m_nNumBoxes = numBoxes;
            if (self->m_pBoxes) {
                FUN_002bd1d8(self->m_pBoxes);
            }
            self->m_pBoxes = (CColBox*)FUN_002bd178((u32)self->m_nNumBoxes * sizeof(CColBox));
        }
        for (u16 i = 0; i < self->m_nNumBoxes; i++) {
            FUN_001aa938(&self->m_pBoxes[i], &other->m_pBoxes[i]);
        }
    }

    u16 numTris = other->m_nNumTriangles;
    if (numTris == 0) {
        self->m_nNumTriangles = 0;
        if (self->m_pTriangles) {
            FUN_002bd1d8(self->m_pTriangles);
        }
        self->m_pTriangles = NULL;
        if (self->m_pVertices) {
            FUN_002bd1d8(self->m_pVertices);
        }
        self->m_pVertices = NULL;
    } else {
        s32 maxVert = -1;
        for (u16 i = 0; i < numTris; i++) {
            if ((s32)other->m_pTriangles[i].a > maxVert) {
                maxVert = other->m_pTriangles[i].a;
            }
            if ((s32)other->m_pTriangles[i].b > maxVert) {
                maxVert = other->m_pTriangles[i].b;
            }
            if ((s32)other->m_pTriangles[i].c > maxVert) {
                maxVert = other->m_pTriangles[i].c;
            }
        }
        s32 numVerts = maxVert + 1;
        if (self->m_pVertices) {
            FUN_002bd1d8(self->m_pVertices);
        }
        if (numVerts > 0) {
            self->m_pVertices = (s16*)FUN_002bd178(numVerts * 6);
            for (u16 i = 0; (s32)i < numVerts; i++) {
                s16* dst = &self->m_pVertices[i * 3];
                const s16* src = &other->m_pVertices[i * 3];
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
            }
        }
        if (self->m_nNumTriangles != other->m_nNumTriangles) {
            self->m_nNumTriangles = other->m_nNumTriangles;
            if (self->m_pTriangles) {
                FUN_002bd1d8(self->m_pTriangles);
            }
            self->m_pTriangles = (CColTriangle*)FUN_002bd178((u32)self->m_nNumTriangles * sizeof(CColTriangle));
        }
        for (u16 i = 0; i < self->m_nNumTriangles; i++) {
            self->m_pTriangles[i] = other->m_pTriangles[i];
        }
    }
    return self;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/colmodel", FUN_00288540);
#endif

INCLUDE_ASM("asm/nonmatchings/colmodel", func_00288B00);

void FUN_00288b08(CColModel* self) {
    self->m_pTrianglePlanes = (CColTrianglePlane*)FUN_002bd178((self->m_nNumTriangles + 1) * sizeof(CColTrianglePlane));
    for (s32 i = 0; i < (s32)self->m_nNumTriangles; i++) {
        FUN_0036aa30(&self->m_pTrianglePlanes[i], self->m_pVertices, &self->m_pTriangles[i]);
    }
}

void FUN_00288b98(CColModel* self) {
    if (self->m_pTrianglePlanes) {
        FUN_002bd1d8(self->m_pTrianglePlanes);
        self->m_pTrianglePlanes = NULL;
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00288bd0(CColModel* self, void* linkPtr) {
    u16 n = self->m_nNumTriangles;
    u32 base = (u32)self->m_pTrianglePlanes;
    *(void**)((base + n * sizeof(CColTrianglePlane) + 3) & ~3) = linkPtr;
}
#else
INCLUDE_ASM("asm/nonmatchings/colmodel", FUN_00288bd0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_00288c00(CColModel* self) {
    u16 n = self->m_nNumTriangles;
    u32 base = (u32)self->m_pTrianglePlanes;
    return *(void**)((base + n * sizeof(CColTrianglePlane) + 3) & ~3);
}
#else
INCLUDE_ASM("asm/nonmatchings/colmodel", FUN_00288c00);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00288c30(CColModel* self) {
    FUN_00128e90(self);
    self->m_pTriangles = NULL;
    self->m_nNumSpheres = 0;
    self->m_nNumSubBoxes = 0;
    self->m_nLevel = 0;
    self->m_nNumBoxes = 0;
    self->m_nNumTriangles = 0;
    self->m_pSpheres = NULL;
    self->m_pLines = NULL;
    self->m_pBoxes = NULL;
    self->m_pVertices = NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/colmodel", FUN_00288c30);
#endif

} /* extern "C" */
