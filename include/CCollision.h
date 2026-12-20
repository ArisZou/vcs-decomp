#ifndef CCOLLISION_H
#define CCOLLISION_H

#include "common.h"
#include "CVector.h"
#include "CMatrix.h"

enum eSurfaceType {
    SURFACE_DEFAULT = 0,
    SURFACE_TARMAC,
    SURFACE_GRASS,
    SURFACE_GRAVEL,
    SURFACE_MUD_DRY,
    SURFACE_PAVEMENT,
    SURFACE_CAR,
    SURFACE_GLASS,
    SURFACE_TRANSPARENT_CLOTH,
    SURFACE_GARAGE_DOOR,
    SURFACE_CAR_PANEL,
    SURFACE_THICK_METAL_PLATE,
    SURFACE_SCAFFOLD_POLE,
    SURFACE_LAMP_POST,
    SURFACE_FIRE_HYDRANT,
    SURFACE_GIRDER,
    SURFACE_METAL_CHAIN_FENCE,
    SURFACE_PED,
    SURFACE_SAND,
    SURFACE_WATER,
    SURFACE_WOOD_CRATES,
    SURFACE_WOOD_BENCH,
    SURFACE_WOOD_SOLID,
    SURFACE_RUBBER,
    SURFACE_PLASTIC,
    SURFACE_HEDGE,
    SURFACE_STEEP_CLIFF,
    SURFACE_CONTAINER,
    SURFACE_NEWS_VENDOR,
    SURFACE_WHEELBASE,
    SURFACE_CARDBOARDBOX,
    SURFACE_TRANSPARENT_STONE,
    SURFACE_METAL_GATE,
    SURFACE_SAND_BEACH,
    SURFACE_CONCRETE_BEACH,
};

struct CColSphere {
    CVector m_vecCenter; // 0x00..0x0B
    f32 m_fRadius;       // 0x0C..0x0F
    u8 m_nSurface;       // 0x10
    u8 m_nPiece;         // 0x11
    u8 m_pad[0xE];       // 0x12..0x1F

    void Set(f32 radius, const CVectorPad& center, u8 surface, u8 piece) __asm__("FUN_0031a1e0");
    bool IntersectRay(const CVectorPad& from, const CVectorPad& dir, CVectorPad& entry, CVectorPad& exit) __asm__("FUN_0031a208");
};

struct CColBox {
    CVectorPad m_vecMin; // 0x00..0x0F
    CVectorPad m_vecMax; // 0x10..0x1F
    u8 m_nSurface;       // 0x20
    u8 m_nPiece;         // 0x21
    u8 m_pad[0xE];       // 0x22..0x2F
};

struct CColSubBox {
    CVectorPad m_vecMin; // 0x00..0x0F
    CVectorPad m_vecMax; // 0x10..0x1F
    s16 m_nStartTri;     // 0x20..0x21
    s16 m_nEndTri;       // 0x22..0x23
    u8 m_pad[0xC];       // 0x24..0x2F
};

struct CColLine {
    CVectorPad m_vecStart; // 0x00..0x0F
    CVectorPad m_vecEnd;   // 0x10..0x1F
};

struct CColPoint {
    CVectorPad m_vecPosition; // 0x00..0x0F
    f32 m_fDepth;             // 0x10..0x13 (or pad/unknown)
    u8 m_pad14[0xC];          // 0x14..0x1F
    CVectorPad m_vecNormal;   // 0x20..0x2F
    u8 m_nSurfaceTypeA;       // 0x30
    u8 m_nPieceTypeA;         // 0x31
    u8 m_nSurfaceTypeB;       // 0x32
    u8 m_nPieceTypeB;         // 0x33
    f32 m_fDepth2;            // 0x34..0x37
    u8 m_pad38[0x08];         // 0x38..0x3F
}; // 0x40 bytes

struct CColTriangle {
    u16 a;          // 0x00..0x01 (byte offset into vertices)
    u16 b;          // 0x02..0x03
    u16 c;          // 0x04..0x05
    u8 m_nSurface;  // 0x06
    u8 m_nLighting; // 0x07
};

struct CColTrianglePlane {
    s16 normalX; // 0x00..0x01
    s16 normalY; // 0x02..0x03
    s16 normalZ; // 0x04..0x05
    s16 distLo;  // 0x06..0x07
    union {
        s16 distHi; // 0x08..0x09 (VU0)
        u8 dir;     // 0x08 (CPU)
    };
};

struct CStoredCollPoly {
    CVectorPad verts[3]; // 0x00..0x2F
    s32 valid;           // 0x30..0x33
    u8 m_pad34[0x0C];    // 0x34..0x3F (VCS uses 0x40-byte stride)
};

struct CSphere {
    CVector m_vecCenter; // 0x00..0x0B
    f32 m_fRadius;       // 0x0C..0x0F
};

struct CBox {
    CVectorPad m_vecMin; // 0x00..0x0F
    CVectorPad m_vecMax; // 0x10..0x1F
};

struct CColModel {
    CSphere m_boundSphere;               // 0x00..0x0F
    CBox m_boundBox;                     // 0x10..0x2F
    u16 m_nNumBoxes;                     // 0x30..0x31
    u16 m_nNumTriangles;                 // 0x32..0x33
    u8 m_nNumSpheres;                    // 0x34
    union {
        u8 m_nLevel;                     // 0x35
        u8 m_nNumLines;                  // 0x35
    };
    u8 m_nNumSubBoxes;                   // 0x36
    u8 m_nFlags;                         // 0x37
    CColSphere* m_pSpheres;              // 0x38..0x3B
    void* m_pLines;                      // 0x3C..0x3F
    CColBox* m_pBoxes;                   // 0x40..0x43
    CColSubBox* m_pSubBoxes;             // 0x44..0x47
    s16* m_pVertices;                    // 0x48..0x4B
    CColTriangle* m_pTriangles;          // 0x4C..0x4F
    CColTrianglePlane* m_pTrianglePlanes;// 0x50..0x53

    inline CColLine* GetLines() { return (CColLine*)m_pLines; }
    inline const CColLine* GetLines() const { return (const CColLine*)m_pLines; }

    CColModel& operator=(const CColModel& other) __asm__("FUN_00288540");
};

class CCollision {
public:
    static f32 DistToLine(const CVector* l0, const CVector* l1, const CVector* point);
    static bool TestLineSphere(const CColLine& line, const CColSphere& sph);
    static bool TestLineBox(const CColLine& line, const CBox& box);
    static bool TestLineTriangle(const CColLine& line, const s16* verts, const CColTriangle& tri, const CColTrianglePlane& plane);
    static bool ProcessSphereSphere(const CColSphere& s1, const CColSphere& s2, CColPoint& point, f32& minDistSq);
    static bool ProcessSphereBox(const CColSphere& sph, const CColBox& box, CColPoint& point, f32& minDistSq);
    static bool ProcessLineSphere(const CColLine& line, const CColSphere& sphere, CColPoint& point, f32& minDist);
    static bool ProcessLineBox(const CColLine& line, const CColBox& box, CColPoint& point, f32& mindist);
    static bool ProcessLineTriangle(const CColLine& line, const s16* verts, const CColTriangle& tri, const CColTrianglePlane& plane, CColPoint& point, f32& mindist, CStoredCollPoly* poly = NULL);
};

#endif /* CCOLLISION_H */
