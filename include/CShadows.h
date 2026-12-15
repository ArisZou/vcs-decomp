#ifndef CSHADOWS_H
#define CSHADOWS_H

#include "common.h"
#include "CVector.h"

#define MAX_STOREDSHADOWS    48
#define MAX_STATICSHADOWS    48
#define MAX_PERMANENTSHADOWS 48

struct CStoredShadow {
    CVectorPad m_vecPos;     // 0x00..0x0F
    f32 m_fFrontX;           // 0x10
    f32 m_fFrontY;           // 0x14
    f32 m_fSideX;            // 0x18
    f32 m_fSideY;            // 0x1C
    f32 m_fZDistance;        // 0x20
    f32 m_fScale;            // 0x24
    f32 m_fDrawDistance;     // 0x28
    void* m_pTexture;        // 0x2C
    s16 m_nIntensity;        // 0x30
    u8 m_ShadowType;         // 0x32
    u8 m_nRed;               // 0x33
    u8 m_nGreen;             // 0x34
    u8 m_nBlue;              // 0x35
    u8 m_nFlags;             // 0x36 (bit 0: bDrawOnWater, bit 1: bRendered, bit 2: bDrawOnBuildings)
    u8 m_nPad37;             // 0x37
    u32 m_nPad38[2];         // 0x38..0x3F
};

struct CStaticShadow {
    u32 m_nId;               // 0x00
    void* m_pPolyData;       // 0x04
    s32 m_nNumVerts;         // 0x08
    u32 m_nTimeCreated;      // 0x0C
    CVector m_vecCenter;     // 0x10..0x1B
    f32 m_fRadius;           // 0x1C
    f32 m_vecOffset[4];      // 0x20..0x2F
    CVectorPad m_vecPosn;    // 0x30..0x3F
    f32 m_fFrontX;           // 0x40
    f32 m_fFrontY;           // 0x44
    f32 m_fSideX;            // 0x48
    f32 m_fSideY;            // 0x4C
    f32 m_fZDistance;        // 0x50
    f32 m_fScale;            // 0x54
    void* m_pTexture;        // 0x58
    s16 m_nIntensity;        // 0x5C
    u8 m_nType;              // 0x5E
    u8 m_nRed;               // 0x5F
    u8 m_nGreen;             // 0x60
    u8 m_nBlue;              // 0x61
    u8 m_bJustCreated;       // 0x62
    u8 m_nPad63;             // 0x63
    f32 m_fSomething;        // 0x64
    u32 m_bRendered;         // 0x68
    u32 m_bTemp;             // 0x6C
    f32 m_fUpDistance;       // 0x70
    u32 m_nPad74[3];         // 0x74..0x7F
};

struct CPermanentShadow {
    CVectorPad m_vecPos;     // 0x00..0x0F
    f32 m_fFrontX;           // 0x10
    f32 m_fFrontY;           // 0x14
    f32 m_fSideX;            // 0x18
    f32 m_fSideY;            // 0x1C
    f32 m_fZDistance;        // 0x20
    f32 m_fScale;            // 0x24
    u32 m_nTimeCreated;      // 0x28
    u32 m_nLifeTime;         // 0x2C
    void* m_pTexture;        // 0x30
    s16 m_nIntensity;        // 0x34
    u8 m_nType;              // 0x36
    u8 m_nRed;               // 0x37
    u8 m_nGreen;             // 0x38
    u8 m_nBlue;              // 0x39
    u8 m_nPad3A[6];          // 0x3A..0x3F
};

enum eShadowType {
    SHADOWTYPE_NONE = 0,
    SHADOWTYPE_DARK,
    SHADOWTYPE_ADDITIVE,
    SHADOWTYPE_INVCOLOR
};

struct CShadowPolyVert {
    f32 u;                   // 0x00
    f32 v;                   // 0x04
    CVector pos;             // 0x08..0x13
};

class CShadows {
public:
    static s32 StoreStaticShadow(u32 id, u8 type, void* texture, const CVectorPad* pos,
        f32 frontX, f32 frontY, f32 sideX, f32 sideY,
        s16 intensity, u8 red, u8 green, u8 blue,
        f32 zDist, f32 scale, f32 drawDist, f32 unk8,
        s32 temp, f32 upDist, f32 unk19) __asm__("FUN_003899b0");
};

#endif
