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

struct CDirectory {
    /* 0x00 */ void* m_entries;
    /* 0x04 */ s32 m_maxEntries;
    /* 0x08 */ s32 m_numEntries;
};

struct CStreamingBufferHeader {
    /* 0x00 */ u32 m_magic;
    /* 0x04 */ u32 m_unk04;
    /* 0x08 */ u32 m_size;
    /* 0x0C */ u32 m_dataSize;
    /* 0x10 */ u32 m_pointerOffset;
    /* 0x14 */ u32 m_pointerCount;
    /* 0x18 */ u8 m_pad18[0x08];
};

struct CStreamingBufferTag {
    /* 0x00 */ u32 m_magic;
    /* 0x04 */ u32 m_flags;
    /* 0x08 */ void* m_data;
};

struct CStreamingPointerNode {
    /* 0x00 */ CStreamingPointerNode* m_pNext;
    /* 0x04 */ void* m_pPointer; // address of a registered pointer field
};

struct CStreamingPointerMap {
    /* 0x00 */ u8 m_unk00;
    /* 0x01 */ u8 m_unk01;
    /* 0x02 */ u8 m_unk02;
    /* 0x03 */ u8 m_pad03;
    /* 0x04 */ CStreamingPointerNode** m_pBuckets;
    /* 0x08 */ CStreamingPointerNode** m_pBucketsEnd;
    /* 0x0C */ CStreamingPointerNode** m_pBucketsCap;
    /* 0x10 */ u32 m_unk10;
    /* 0x14 */ u8 m_pad14[0x04];
    /* 0x18 */ s32 m_nNumEntries;
};

struct CStreamingPointerMapIterator {
    /* 0x00 */ CStreamingPointerNode* m_pNode;
    /* 0x04 */ CStreamingPointerMap* m_pMap;
};

struct CStreamingPointerMapInsertResult {
    /* 0x00 */ CStreamingPointerNode* m_pNode;
    /* 0x04 */ CStreamingPointerMap* m_pMap;
    /* 0x08 */ u32 m_bInserted;
};

struct CStreamingPointerSubObject {
    /* 0x00 */ u8 m_pad00[0x04];
    /* 0x04 */ void* m_pPointer;
};

struct CStreamingPointerListItem {
    /* 0x00 */ void* m_pPointer;
    /* 0x04 */ u8 m_pad04[0x08];
    /* 0x0C */ CStreamingPointerSubObject* m_pSubObject;
};

struct CStreamingPointerList {
    /* 0x00 */ u8 m_pad00[0x0C];
    /* 0x0C */ CStreamingPointerListItem** m_pItems;
    /* 0x10 */ s32 m_nCount;
};

struct CStreamingPointerListOwner {
    /* 0x00 */ u8 m_pad00[0x14];
    /* 0x14 */ CStreamingPointerList* m_pList;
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
    /* 0x74 */ s32 m_numPedsLoaded;
    /* 0x78 */ s32 m_currentPedGrp;
    /* 0x7C */ s32 m_bIsPedFromPedGroupLoaded[16];
    /* 0xBC */ u32 m_loadedGangs;
    /* 0xC0 */ u32 m_loadedGangCars;
    /* 0xC4 */ s32 m_imageId;
    /* 0xC8 */ CStreamingInfo* m_aInfoForModel;
    /* 0xCC */
    union {
        CStreamingInfo m_loadedListEnd;
        struct {
            u8 m_loadedListEndPad[0x0C];
            union {
                CStreamingRequest m_requestList;
                struct {
                    u8 m_requestListPad[0x0C];
                    CDirectory m_extraObjectsDir;
                };
            };
        };
    };
    /* 0xF0 */ s32 m_bDisableIslandLoad;
    /* 0xF4 */ s32 m_bLoadingRequestedModels;
    /* 0xF8 */ u8 m_padF8[0x04];
    /* 0xFC */

    static void RegisterPointer(void* ptr, s32 category, bool flag) __asm__("FUN_002e5e88");
    static void UnregisterPointer(void* ptr, s32 category) __asm__("FUN_002e5f50");
    static void RelocatePointers(void) __asm__("FUN_002e5900");
    static u8* RegisterAtomicPointers(u8* self) __asm__("FUN_002e6050");
    static u8* UnregisterAtomicPointers(u8* self) __asm__("FUN_002e6110");
    static void InitPointerMap(s64 init, s64 magic) __asm__("FUN_002e6220");

    CStreamingInfo* GetInfoForModel(s32 id) __asm__("FUN_003c66b0");
    s32 HasModelLoaded(s32 id) __asm__("FUN_003c6738");
    void RequestModel(s32 model, u32 flags, const char* name) __asm__("FUN_003c7ed8");
    void RemoveModel(s32 model) __asm__("FUN_003c8618");
};

extern "C" {
    extern CStreaming* gpStreaming __asm__("D_00489FF8");
    s32 CStreaming_HasModelLoaded(s32 model) __asm__("FUN_003cba78");
}

#endif /* CSTREAMING_H */
