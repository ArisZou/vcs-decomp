#ifndef CAUDIOMANAGER_H
#define CAUDIOMANAGER_H

#include "common.h"
#include "CVector.h"

struct cAudioScriptObject {
    s16 AudioId;                  // 0x00
    u8 pad02[0x0E];               // 0x02..0x0F
    CVectorPad Posn;              // 0x10..0x1F
    s32 AudioEntity;              // 0x20
    u8 pad24[0x0C];               // 0x24..0x2F
}; // 0x30 bytes

struct cAudioManager {
    u8 pad00[0x04];
    u8 m_nActiveSamples;          // 0x04
    u8 pad05[0x8B];
    u8 m_nActiveQueue;            // 0x90
    u8 pad91[0x1BCF];
    u8 m_aRequestedOrderList[2][0x25]; // 0x1C60
    u8 m_nRequestedCount[2];      // 0x1CAA
    u8 pad1CAC[0xDE4];
    u8 m_asAudioEntities[250 * 0x38]; // 0x2A90
    u32 m_aAudioEntityOrderList[250]; // 0x6140
    u32 m_nActiveEntities;        // 0x6528
    u8 pad652C[0x13C4];
    u32 m_anRandomTable[5];       // 0x78F0
};

struct CSfxCtrl {
    s32 unk00[2];                 // 0x00
    s32 unk08;                    // 0x08
    u32 unk0c[2];                 // 0x0C
    u32 unk14[2];                 // 0x14
    s32 unk1c[2];                 // 0x1C
    s32 sampleId[44];             // 0x24
    u32 unkD4[44];                // 0xD4
    s32 unk184[44];               // 0x184
    s32 unk234[44];               // 0x234
    s32 freq[44];                 // 0x2E4
    s32 pan[44];                  // 0x394
    s32 vol[44];                  // 0x444
    u8 pad4f4[0x5A4 - 0x4F4];     // 0x4F4
};

#endif
