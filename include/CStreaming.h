#ifndef CSTREAMING_H
#define CSTREAMING_H

#include "common.h"

class CStreamingInfo {
public:
    /* 0x00 */ u32 m_unk00;
    /* 0x04 */ CStreamingInfo* m_next;
    /* 0x08 */ CStreamingInfo* m_prev;
    /* 0x0C */ u8 m_loadState;
    /* 0x0D */ u8 m_flags;
    /* 0x0E */ s16 m_nextID;
    /* 0x10 */ u32 m_position;
    /* 0x14 */ s32 m_size;
};

class CStreamingRequest {
public:
    /* 0x00 */ u32 m_unk00;
    /* 0x04 */ CStreamingRequest* m_next;
    /* 0x08 */ CStreamingRequest* m_prev;
    /* 0x0C */ s32 m_modelIndex;
    /* 0x10 */ void* m_buffer;
    /* 0x14 */ s32 m_requestHandle;
};

class CStreaming {
public:
    /* 0x00 */ s32 m_disableStreaming;
    /* 0x04 */ s32 m_memoryUsed;
    /* 0x08 */ s32 m_txdOffset;
    /* 0x0C */ s32 m_colOffset;
    /* 0x10 */ s32 m_animOffset;
    /* 0x14 */ s32 m_numStreamInfo;
    /* 0x18 */ s32 m_numVehiclesLoaded;
    /* 0x1C */ s32 m_desiredNumVehiclesLoaded;
    /* 0x20 */ s32 m_vehiclesLoaded[20];
    /* 0x70 */ s32 m_lastVehicleIndex;
    /* 0x74 */ u8 m_pad74[0x50];
    /* 0xC4 */ s32 m_imageId;
    /* 0xC8 */ CStreamingInfo* m_aInfoForModel;
    /* 0xCC */ CStreamingInfo m_loadedListEnd;
    /* 0xE4 */ CStreamingRequest m_requestList;
    /* 0xFC */
};

#endif /* CSTREAMING_H */
