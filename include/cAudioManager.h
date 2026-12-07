#ifndef CAUDIOMANAGER_H
#define CAUDIOMANAGER_H

#include "common.h"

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

#endif
