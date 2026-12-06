#ifndef C3DMARKERS_H
#define C3DMARKERS_H

#include "common.h"
#include "CVector.h"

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
