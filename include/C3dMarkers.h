#ifndef C3DMARKERS_H
#define C3DMARKERS_H

#include "common.h"
#include "CMatrix.h"
#include "CVector.h"
#include "RwTexture.h"

struct CRegisteredMotionBlurStreak {
    u32 m_id;               // 0x00
    u8 m_red;               // 0x04
    u8 m_green;             // 0x05
    u8 m_blue;              // 0x06
    u8 m_pad07;             // 0x07
    u8 m_pad08[8];          // 0x08
    CVectorPad m_pos1[3];   // 0x10
    CVectorPad m_pos2[3];   // 0x40
    s32 m_isValid[3];       // 0x70
    u32 m_pad7C;            // 0x7C
}; // 0x80 bytes

struct C3dMarker {
    CMatrix m_Matrix;         // 0x00
    CMatrix* m_pMatrix;       // 0x40
    void* m_pEntry;           // 0x44
    u64 m_nFlags;             // 0x48
    void* m_pAtomic;          // 0x50
    void* m_pMaterial;        // 0x54
    u32 m_nIdentifier;        // 0x58
    u8 m_r;                   // 0x5C
    u8 m_g;                   // 0x5D
    u8 m_b;                   // 0x5E
    u8 m_a;                   // 0x5F
    u32 m_nStartTime;         // 0x60
    f32 m_fPulseFraction;     // 0x64
    f32 m_fStdSize;           // 0x68
    f32 m_fSize;              // 0x6C
    f32 m_fBrightness;        // 0x70
    f32 m_fCameraRange;       // 0x74
    f32 m_fRotateZ;           // 0x78
    u16 m_nType;              // 0x7C
    u16 m_nPulsePeriod;       // 0x7E
    union {
        u64 m_nFlags2;        // 0x80
        struct {
            s16 m_nRotateRate; // 0x80
            u16 m_pad80;       // 0x82
            u32 m_pad84;       // 0x84
        } m_rate;
    };
    u8 m_pad88[8];            // 0x88
}; // 0x90 bytes

class CMotionBlurStreaks {
public:
    static CRegisteredMotionBlurStreak aStreaks[4] __asm__("D_004DE7D0");
};

class C3dMarkers {
public:
    static C3dMarker m_aMarkerArray[32] __asm__("D_004E01D0");
};

class CBrightLights {
public:
    static s32 NumBrightLights __asm__("D_004CD158");
};

extern "C" {
    extern RwIm3DVertexStub TraceVertices[10] __asm__("D_004E18D0");
    extern RwIm3DVertexStub StreakVertices[4] __asm__("D_004E19E0");
    extern RwIm3DVertexStub WaterCannonVertices[4] __asm__("D_004E4170");
}

struct CNetMarkerId {
    u16 m_nId;
    u16 m_nSeq;

    inline CNetMarkerId() {}
    inline CNetMarkerId(const CNetMarkerId& other) : m_nId(other.m_nId), m_nSeq(other.m_nSeq) {}
};

struct C3dMarkerData {
    u32 m_nIdentifier;      // 0x00
    u32 m_nType;            // 0x04
    u32 m_nUnk08;           // 0x08
    u32 m_nPad0C;           // 0x0C
    CVectorPad m_vecPos;    // 0x10..0x1F
    union {
        struct {
            u64 m_bIsUsed : 1;      // 0x20 bit 0
            u64 m_nBits1_4 : 4;     // 0x20 bits 1..4
            u64 m_nBits5_7 : 3;     // 0x20 bits 5..7
        };
        struct {
            u64 m_bBit0 : 1;
            u64 m_bBit1 : 1;
            u64 m_bBit2 : 1;
            u64 m_bBit3 : 1;
            u64 m_bBit4 : 1;
            u64 m_nBits5_7_b : 3;
        };
        struct {
            u8 m_nFlagsByte;        // 0x20
            u8 m_nPad21[3];         // 0x21
            f32 m_fSize;            // 0x24
        };
    };
    union {
        struct {
            u64 m_nLowByte : 8;     // 0x28
            u64 m_nByte29 : 8;      // 0x29
            u64 m_nShort2A : 16;    // 0x2A
            u64 m_nByte2C : 8;      // 0x2C
        };
        struct {
            u8 m_nUnk28;            // 0x28
            u8 m_nUnk29;            // 0x29
            u16 m_nUnk2A;           // 0x2A
            u8 m_nUnk2C;            // 0x2C
            u8 m_nPad2D[3];         // 0x2D
        };
    };
};

class CNet3dMarkerState {
public:
    u8 m_bUnk00;            // 0x00
    u8 m_nPad01[3];         // 0x01
    void* m_pVtbl;          // 0x04
    u8 m_nPad08[8];         // 0x08
    C3dMarkerData m_data;   // 0x10..0x3F
};

#endif /* C3DMARKERS_H */
