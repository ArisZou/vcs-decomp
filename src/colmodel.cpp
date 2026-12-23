#include "common.h"
#include "CCollision.h"

extern "C" {
    void FUN_0031a1c0(f32 radius, CSphere* sphere, const CVector* center);
    void FUN_001aa8a0(CBox* box, const CVector* min, const CVector* max);
    void FUN_001aa938(CColBox* dst, const CColBox* src);
    void CColTrianglePlane_Set(CColTrianglePlane* plane, const s16* verts, const CColTriangle* tri) __asm__("FUN_0036aa30");
    void FUN_00128e90(CColModel* model);
    void* OperatorNewArray(s32 size) __asm__("FUN_002bd178");
    void FreeMemory(void* ptr) __asm__("FUN_002bd1a8");
    void OperatorDeleteArray(void* ptr) __asm__("FUN_002bd1d8");
}

#ifdef NON_MATCHING
extern "C" {
void FUN_00288b98(CColModel* self);
}

void CColModel_RemoveCollisionVolumes(CColModel* self) __asm__("FUN_00288c30");

CColModel* CColModel_Construct(CColModel* self) __asm__("FUN_00288440");
CColModel* CColModel_Construct(CColModel* self) {
    CVector center;
    center.x = center.y = center.z = 0.0f;
    FUN_0031a1c0(0.0001f, &self->m_boundSphere, &center);

    CVector boxMin;
    CVector boxMax;
    boxMin.x = boxMin.y = boxMin.z = 0.0f;
    boxMax.x = boxMax.y = boxMax.z = 0.0f;
    FUN_001aa8a0(&self->m_boundBox, &boxMin, &boxMax);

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

void CColModel_Destruct(CColModel* self, s32 flags) __asm__("FUN_002884f0");
void CColModel_Destruct(CColModel* self, s32 flags) {
    FUN_00288b98(self);
    CColModel_RemoveCollisionVolumes(self);
    if (flags & 1) {
        FreeMemory(self);
    }
}
#else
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
        FreeMemory(self);
    }
}
} /* extern "C" */
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
CColModel& CColModel::operator=(const CColModel& other) {
    m_boundSphere = other.m_boundSphere;
    m_boundBox = other.m_boundBox;

    // Copy sub-boxes.
    if (other.m_nNumSubBoxes == 0) {
        m_nNumSubBoxes = 0;
        if (m_pSubBoxes) {
            OperatorDeleteArray(m_pSubBoxes);
        }
        m_pSubBoxes = NULL;
    } else {
        if (m_nNumSubBoxes != other.m_nNumSubBoxes) {
            m_nNumSubBoxes = other.m_nNumSubBoxes;
            if (m_pSubBoxes) {
                OperatorDeleteArray(m_pSubBoxes);
            }
            m_pSubBoxes = static_cast<CColSubBox*>(
                OperatorNewArray(static_cast<u32>(m_nNumSubBoxes) * sizeof(CColSubBox)));
        }
        for (u16 i = 0; i < m_nNumSubBoxes; i++) {
            m_pSubBoxes[i].m_vecMin = other.m_pSubBoxes[i].m_vecMin;
            m_pSubBoxes[i].m_vecMax = other.m_pSubBoxes[i].m_vecMax;
            m_pSubBoxes[i].m_nStartTri = other.m_pSubBoxes[i].m_nStartTri;
            m_pSubBoxes[i].m_nEndTri = other.m_pSubBoxes[i].m_nEndTri;
        }
    }

    // Copy spheres.
    if (other.m_nNumSpheres == 0) {
        m_nNumSpheres = 0;
        if (m_pSpheres) {
            OperatorDeleteArray(m_pSpheres);
        }
        m_pSpheres = NULL;
    } else {
        if (m_nNumSpheres != other.m_nNumSpheres) {
            m_nNumSpheres = other.m_nNumSpheres;
            if (m_pSpheres) {
                OperatorDeleteArray(m_pSpheres);
            }
            m_pSpheres = static_cast<CColSphere*>(
                OperatorNewArray(static_cast<u32>(m_nNumSpheres) * sizeof(CColSphere)));
        }
        for (u16 i = 0; i < m_nNumSpheres; i++) {
            m_pSpheres[i] = other.m_pSpheres[i];
        }
    }

    // Copy lines.
    if (other.m_nLevel == 0) {
        m_nLevel = 0;
        if (m_pLines) {
            OperatorDeleteArray(m_pLines);
        }
        m_pLines = NULL;
    } else {
        if (m_nLevel != other.m_nLevel) {
            m_nLevel = other.m_nLevel;
            if (m_pLines) {
                OperatorDeleteArray(m_pLines);
            }
            m_pLines = OperatorNewArray(static_cast<u32>(m_nLevel) * sizeof(CColLine));
        }
        for (u16 i = 0; i < m_nLevel; i++) {
            GetLines()[i] = other.GetLines()[i];
        }
    }

    // Copy boxes.
    if (other.m_nNumBoxes == 0) {
        m_nNumBoxes = 0;
        if (m_pBoxes) {
            OperatorDeleteArray(m_pBoxes);
        }
        m_pBoxes = NULL;
    } else {
        if (m_nNumBoxes != other.m_nNumBoxes) {
            m_nNumBoxes = other.m_nNumBoxes;
            if (m_pBoxes) {
                OperatorDeleteArray(m_pBoxes);
            }
            m_pBoxes = static_cast<CColBox*>(
                OperatorNewArray(static_cast<u32>(m_nNumBoxes) * sizeof(CColBox)));
        }
        for (u16 i = 0; i < m_nNumBoxes; i++) {
            FUN_001aa938(&m_pBoxes[i], &other.m_pBoxes[i]);
        }
    }

    // Copy mesh.
    if (other.m_nNumTriangles == 0) {
        m_nNumTriangles = 0;
        if (m_pTriangles) {
            OperatorDeleteArray(m_pTriangles);
        }
        m_pTriangles = NULL;
        if (m_pVertices) {
            OperatorDeleteArray(m_pVertices);
        }
        m_pVertices = NULL;
    } else {
        s32 maxVert = -1;
        for (u16 i = 0; i < other.m_nNumTriangles; i++) {
            if (static_cast<s32>(other.m_pTriangles[i].a) > maxVert) {
                maxVert = other.m_pTriangles[i].a;
            }
            if (static_cast<s32>(other.m_pTriangles[i].b) > maxVert) {
                maxVert = other.m_pTriangles[i].b;
            }
            if (static_cast<s32>(other.m_pTriangles[i].c) > maxVert) {
                maxVert = other.m_pTriangles[i].c;
            }
        }
        s32 numVerts = maxVert + 1;
        if (m_pVertices) {
            OperatorDeleteArray(m_pVertices);
        }
        if (numVerts > 0) {
            m_pVertices = static_cast<s16*>(OperatorNewArray(numVerts * 6));
            for (u16 i = 0; static_cast<s32>(i) < numVerts; i++) {
                s16* dst = &m_pVertices[i * 3];
                const s16* src = &other.m_pVertices[i * 3];
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
            }
        }
        if (m_nNumTriangles != other.m_nNumTriangles) {
            m_nNumTriangles = other.m_nNumTriangles;
            if (m_pTriangles) {
                OperatorDeleteArray(m_pTriangles);
            }
            m_pTriangles = static_cast<CColTriangle*>(
                OperatorNewArray(static_cast<u32>(m_nNumTriangles) * sizeof(CColTriangle)));
        }
        for (u16 i = 0; i < m_nNumTriangles; i++) {
            m_pTriangles[i] = other.m_pTriangles[i];
        }
    }
    return *this;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/colmodel", FUN_00288540);
#endif

extern "C" {

INCLUDE_ASM("asm/nonmatchings/colmodel", func_00288B00);

#ifdef NON_MATCHING
void CColModel_BuildTrianglePlanes(CColModel* self) __asm__("FUN_00288b08");
void CColModel_BuildTrianglePlanes(CColModel* self) {
    self->m_pTrianglePlanes = static_cast<CColTrianglePlane*>(
        OperatorNewArray((self->m_nNumTriangles + 1) * sizeof(CColTrianglePlane)));
    for (s32 i = 0; i < static_cast<s32>(self->m_nNumTriangles); i++) {
        CColTrianglePlane_Set(&self->m_pTrianglePlanes[i], self->m_pVertices, &self->m_pTriangles[i]);
    }
}
#else
void FUN_00288b08(CColModel* self) {
    self->m_pTrianglePlanes = (CColTrianglePlane*)OperatorNewArray((self->m_nNumTriangles + 1) * sizeof(CColTrianglePlane));
    for (s32 i = 0; i < (s32)self->m_nNumTriangles; i++) {
        CColTrianglePlane_Set(&self->m_pTrianglePlanes[i], self->m_pVertices, &self->m_pTriangles[i]);
    }
}
#endif

void FUN_00288b98(CColModel* self) {
    if (self->m_pTrianglePlanes) {
        OperatorDeleteArray(self->m_pTrianglePlanes);
        self->m_pTrianglePlanes = NULL;
    }
}

void FUN_00288bd0(CColModel* self, void* linkPtr) {
    u32 ptr = (u32)&self->m_pTrianglePlanes[self->m_nNumTriangles];
    ptr = (ptr + 3) & ~3u;
    *(void**)ptr = linkPtr;
}

void* FUN_00288c00(CColModel* self) {
    u32 ptr = (u32)&self->m_pTrianglePlanes[self->m_nNumTriangles];
    ptr = (ptr + 3) & ~3u;
    return *(void**)ptr;
}

#ifdef NON_MATCHING
} /* extern "C" */
void CColModel_RemoveCollisionVolumes(CColModel* self) {
    FUN_00128e90(self);
    self->m_nNumSpheres = 0;
    self->m_nNumSubBoxes = 0;
    self->m_nLevel = 0;
    self->m_nNumBoxes = 0;
    self->m_nNumTriangles = 0;
    self->m_pSpheres = NULL;
    self->m_pLines = NULL;
    self->m_pBoxes = NULL;
    self->m_pVertices = NULL;
    self->m_pTriangles = NULL;
}
extern "C" {
#else
void FUN_00288c30(CColModel* self) {
    FUN_00128e90(self);
    self->m_nNumSpheres = 0;
    self->m_nNumSubBoxes = 0;
    self->m_nLevel = 0;
    self->m_nNumBoxes = 0;
    self->m_nNumTriangles = 0;
    self->m_pSpheres = NULL;
    self->m_pLines = NULL;
    self->m_pBoxes = NULL;
    self->m_pVertices = NULL;
    self->m_pTriangles = NULL;
}
#endif

} /* extern "C" */
