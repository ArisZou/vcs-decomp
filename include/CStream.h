#ifndef CSTREAM_H
#define CSTREAM_H

#include "common.h"

class CStream {
public:
    /* 0x00 */ s32   m_nState;
    /* 0x04 */ u8    m_pad04[0x28];
    /* 0x2C */ s32   m_nHeaderOffset;
    /* 0x30 */ void* m_pBuffer;
    /* 0x34 */ s32   m_nReadOffset;
    /* 0x38 */ s32   m_nConsumed;
    /* 0x3C */ s32   m_nLength;
    /* 0x40 */ s32   m_nTotalRead;
    /* 0x44 */ s32   m_nChannel;
    /* 0x48 */ s32   m_nSize;
    /* 0x4C */ s32   m_nWritePos;
    /* 0x50 */ s32   m_nBufferSize;
    /* 0x54 */ s32   m_nPlayPos;
    /* 0x58 */ s32   m_nAuxChannel;
};

#endif /* CSTREAM_H */
