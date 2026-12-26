#include "common.h"
#include "CPool.h"
#include "CVector.h"
#include "misc_00408380.h"
#include "CCamera.h"
#include "CTimeCycle.h"
#include "CAutomobile.h"
#include "CModelInfo.h"
#include "CPlayerInfo.h"
#include "CHud.h"
#include "CTheZones.h"
#include "CCutsceneMgr.h"

template <class ForwardIter, class T>
inline void ws_fill(ForwardIter first, ForwardIter last, const T& val) {
    for (; first != last; ++first) {
        *first = val;
    }
}

struct WorldSectorGroup;

struct WorldSectorPair {
    s32 m_index;        // 0x00
    s32 m_value;        // 0x04
}; // 0x08

struct WorldSectorNode {
    u16 m_flags;        // 0x00 (low 15 bits: slot index; bit 15: disabled)
    u16 m_worldIndex;   // 0x02
    u16 m_param0;       // 0x04
    u16 m_param1;       // 0x06
    u16 m_param2;       // 0x08
    u16 m_param3;       // 0x0A
    f32* m_pMatrix;     // 0x0C
    f32 m_matrix[16];   // 0x10..0x4F
}; // 0x50

struct WorldSectorGroup {
    WorldSectorPair* m_pPairs;          // 0x00
    u16 m_nPairs;                       // 0x04
    u16 m_pad06;                        // 0x06
    WorldSectorNode* m_pNodeBounds[9];  // 0x08..0x2B
}; // 0x2C

struct WorldSectorCell {
    s32 m_field00;      // 0x00
    s32 m_field04;      // 0x04
    s32 m_field08;      // 0x08, grid x
    s32 m_field0C;      // 0x0C, grid y
    union {
        s32 m_field10;  // 0x10
        void* m_pData;  // 0x10
    };
    f32 m_waterOffset;  // 0x14
    s32 m_field18;      // 0x18, loaded flag
    s32 m_field1C;      // 0x1C, number of groups
    WorldSectorGroup* m_groups[32]; // 0x20..0x9F
}; // 0xA0

struct WorldSectorQuad {
    s32 m_field00;      // 0x00
    s32 m_field04;      // 0x04
    s32 m_field08;      // 0x08
    s32 m_field0C;      // 0x0C
    union {
        s32 m_field10;  // 0x10
        void* m_pData;  // 0x10
    };
}; // 0x14

struct WorldSectorSlot {
    CMatrix m_matrix;           // 0x00..0x3F
    s32 m_field40;              // 0x40
    u32 m_field44;              // 0x44
    u64 m_flags48;              // 0x48
    CVectorPad m_vec50;         // 0x50..0x5F
    f32 m_scaleX;               // 0x60
    f32 m_scaleY;               // 0x64
    f32 m_scaleZ;               // 0x68
    u32 m_pad6C;                // 0x6C
    CMatrix m_backupMatrix;     // 0x70..0xAF
    void* m_pBackupTarget;      // 0xB0
    u32 m_padB4;                // 0xB4
    u64 m_flagsB8;              // 0xB8
    s32 m_bInitialized;         // 0xC0
    s32 m_bSkipBackup;          // 0xC4
    u32 m_padC8;                // 0xC8
    u32 m_padCC;                // 0xCC
}; // 0xD0

struct OverlayEntry {
    f32 m_distance;     // 0x00
    s16 m_next;         // 0x04
    u16 m_model;        // 0x06
    u32 m_pMatrix;      // 0x08
    u32 m_time;         // 0x0C
}; // 0x10

struct OverlayModelInfo {
    f32 m_scaleX;       // 0x00
    f32 m_scaleY;       // 0x04
    f32 m_scaleZ;       // 0x08
    u16 m_pad0C;        // 0x0C
    u16 m_model;        // 0x0E
    f32 m_translateX;   // 0x10
    f32 m_translateY;   // 0x14
    f32 m_translateZ;   // 0x18
    u8 m_pad1C;         // 0x1C
    u8 m_nodeIndex;     // 0x1D
    u16 m_childModel;   // 0x1E
}; // 0x20

struct WorldSectorOverlayPacket {
    f32 m_distance;     // 0x00
    void* m_pSource;    // 0x04: sector node or OverlayEntry
    union {
        u32 m_packed;   // 0x08: time (4 bits), range (4 bits), alpha (8 bits), mode (8 bits)
        struct {
            u8 m_rangeTime; // 0x08: low nibble time, high nibble range
            u8 m_alpha;     // 0x09
            u8 m_source;    // 0x0A
            u8 m_kind;      // 0x0B: 0 = sector node, 1 = overlay entry
        } m_fields;
    };
}; // 0x0C

struct WsRenderManager {
    u8* m_pBuffer;          // 0x00
    u8 m_pad04[4];          // 0x04
    void* m_pRenderState;   // 0x08
};


struct WorldSectorPendingEvent {
    s32 m_type;         // 0x00
    u32 m_data;         // 0x04
}; // 0x08

struct WorldSectorRequestDesc {
    u32 m_tag;              // 0x00
    s32 m_field04;          // 0x04
    s32 m_size;             // 0x08
    u32 m_advanceSize;      // 0x0C
    u32 m_pad10[2];         // 0x10..0x17
    s32 m_version;          // 0x18
}; // 0x1C

struct WorldSectors {
    u8 m_pad00[0x08];               // 0x00
    u8* m_pStaticDesc;              // 0x08
    u8 m_archiveDesc[4];            // 0x0C
    s32 m_10;                       // 0x10
    union {
        s32 m_14;                   // 0x14
        s32 m_nWorldMemSize;        // 0x14
    };
    s32 m_nLevel;                   // 0x18
    void* m_pWorld;                 // 0x1C
    void* m_pWorldMem;              // 0x20
    void* m_pWorldMemAux;           // 0x24
    void* m_pSectorMem;             // 0x28
    WorldSectorCell m_cells[3];     // 0x2C
    WorldSectorQuad m_quads[3];     // 0x20C
    WorldSectorCell* m_pCell0;      // 0x248
    WorldSectorQuad* m_pQuad0;      // 0x24C
    WorldSectorCell* m_pCell1;      // 0x250
    WorldSectorQuad* m_pQuad1;      // 0x254
    WorldSectorCell* m_pCell2;      // 0x258
    WorldSectorQuad* m_pQuad2;      // 0x25C
    void* m_pOverride;              // 0x260
    s32 m_264;                      // 0x264
    s32 m_268;                      // 0x268
    s32 m_26c;                      // 0x26C
    u32 m_270;                      // 0x270
    s32 m_274;                      // 0x274
    union {
        s32 m_278;                  // 0x278
        void* m_pArchive;           // 0x278
    };
    s32 m_27c;                      // 0x27C
    u32 m_requestCursor;            // 0x280
    s32 m_requestMode;              // 0x284
    void* m_pRequestDesc;           // 0x288
    s32 m_requestVersion;           // 0x28C
    s32 m_requestSize;              // 0x290
    WorldSectorPendingEvent m_pendingEvents[48]; // 0x294..0x413
    s32 m_nPendingCount;            // 0x414
    u32 m_slotValues[100];          // 0x418..0x5A7
    s32 m_cachedBytes;              // 0x5A8
    void* m_pQueue;                 // 0x5AC
    u32 m_queueHead;                // 0x5B0
    u32 m_queueTail;                // 0x5B4
    u32 m_queueTail2;               // 0x5B8
    u32 m_queueHead2;               // 0x5BC
    s32 m_queueSize;                // 0x5C0
    u8 m_pad5C4[4];                 // 0x5C4
    f32 m_drawLevel;                // 0x5C8
    s32 m_drawState;                // 0x5CC
    f32 m_width;                    // 0x5D0
    f32 m_height;                   // 0x5D4
    u8 m_pad5D8[8];                 // 0x5D8..0x5DF
    WorldSectorSlot m_slots[32];    // 0x5E0..0x1FDF
    s32 m_nOverlayCount;            // 0x1FE0
    OverlayEntry m_overlayEntries[300]; // 0x1FE4..0x32A3
    s16 m_overlayHeads[8];          // 0x32A4..0x32B3
    void* m_pOverlayBuffer;         // 0x32B4
    void* m_pOverlayWrite;          // 0x32B8
    u8 m_pad32BC[4];                // 0x32BC..0x32BF
}; // 0x32C0

struct CPlaceName {
    CZone* m_pZone;                 // 0x00
    CZone* m_pZone2;                // 0x04
    s16 m_nAdditionalTimer;         // 0x08
};

struct CCurrentVehicle {
    CVehicle* m_pCurrentVehicle;    // 0x00
};

struct WsRefCounted {
    s32 m_nRefCount;                // 0x00
    u8* m_pData;                    // 0x04
};

struct WsHeapTail {
    u8 m_pad0000[0x130];
    s32 m_bRegisteredHook;          // 0x130
    s32 m_pad0134;                  // 0x134
    WsRefCounted** m_vecBegin;      // 0x138
    WsRefCounted** m_vecEnd;        // 0x13C
    void* m_pad0140;                // 0x140
    WsRefCounted** m_vecCap;        // 0x144
};

struct SectorDrawEntry {
    u32 m_flags;                    // 0x00
    u16 m_modelIndex;               // 0x04
    u16 m_width;                    // 0x06
    u16 m_height;                   // 0x08
    s16 m_lightA;                   // 0x0A
    s16 m_minX;                     // 0x0C
    s16 m_minY;                     // 0x0E
    s16 m_minZ;                     // 0x10
    s16 m_maxX;                     // 0x12
    s16 m_maxY;                     // 0x14
    s16 m_maxZ;                     // 0x16
}; // 0x18

struct SectorHeader {
    u16 m_nEntries;                 // 0x00
    u16 m_extraOffset;              // 0x02
};

struct WorldModelEntry {
    u8* m_pModel;                   // 0x00
    void* m_pCachedBlock;           // 0x04
    u32 m_unk08;                    // 0x08
}; // 0x0C

struct WorldSectorModelData {
    u8 m_pad00[4];                  // 0x00
    u32 m_flags;                    // 0x04
    u8 m_pad08[4];                  // 0x08
    u32 m_flags2;                   // 0x0C
};

struct GsTagPacket {
    u32 m_tag;                      // 0x00
    u32 m_data0;                    // 0x04
    u32 m_data1;                    // 0x08
    u32 m_data2;                    // 0x0C
}; // 0x10

struct WorldHeader {
    WorldModelEntry* m_pEntries;    // 0x00
};

struct WorldSectorEventDef {
    u8 m_column;        // 0x00
    u8 m_row;           // 0x01
    u8 m_slot;          // 0x02
    u8 m_value;         // 0x03
    u16 m_requestIndex; // 0x04
}; // 0x06

struct WorldSectorEventEntry {
    u8 m_condition;     // 0x00
    u8 m_arg;           // 0x01
    u16 m_index;        // 0x02
}; // 0x04

struct WorldSectorCellEvents {
    WorldSectorPair* m_pPairs;          // 0x00
    u16 m_nPairs;                       // 0x04
    u16 m_pad06;                        // 0x06
    WorldSectorNode* m_pNodeBounds[9];  // 0x08..0x2B
    u16 m_nEvents;                      // 0x2C
    u16 m_pad2E;                        // 0x2E
    WorldSectorEventEntry* m_pEvents;   // 0x30
}; // 0x34

struct WorldSectorBuilding {
    u8* m_pInstance;    // 0x00
    s32 m_id;           // 0x04
    s32 m_value;        // 0x08
    s32 m_modelOff;     // 0x0C
    s32 m_modelOn;      // 0x10
    s32 m_slot;         // 0x14
    u8 m_pad18[4];      // 0x18
}; // 0x1C

struct WorldSectorBuildingModel {
    CMatrix m_matrix;       // 0x00..0x3F
    u8 m_pad40[0x16];       // 0x40..0x55
    s16 m_nModelIndex;      // 0x56
}; // 0x58

struct WorldSectorModelPlacement {
    f32 m_x;            // 0x00
    f32 m_y;            // 0x04
    f32 m_z;            // 0x08
    u32 m_modelId;      // 0x0C
};

struct WorldSectorRowRange;
struct WorldSectorCellDesc;

struct WorldSectorWorld {
    WorldModelEntry* m_pEntries;    // 0x00
    u8 m_pad04[0x12C - 0x04];       // 0x04..0x12B
    s32 m_nModelEntries;            // 0x12C
    f32 m_slotOffsets[32][3];       // 0x130..0x2AF
    s32 m_nBuildings;               // 0x2B0
    WorldSectorBuilding* m_pBuildings; // 0x2B4
    s32 m_nEvents;                  // 0x2B8
    WorldSectorEventEntry* m_pEvents; // 0x2BC
    s32 m_nEventDefs;               // 0x2C0
    WorldSectorEventDef* m_pEventDefs; // 0x2C4
    u8 m_pad2C8[0x2D0 - 0x2C8];     // 0x2C8..0x2CF
    s32 m_nCells;                   // 0x2D0
    WorldSectorCellDesc* m_pCells;  // 0x2D4

    inline WorldSectorRowRange* GetRowRange(s32 row) {
        return reinterpret_cast<WorldSectorRowRange*>(
            reinterpret_cast<u8*>(this) + row * 8 + 4);
    }
};

struct WorldSectorCellDesc {
    u16 m_x;                        // 0x00
    u16 m_y;                        // 0x02
    u32 m_pad04;                    // 0x04
    s32 m_field08;                  // 0x08
    u8 m_pad0C[4];                  // 0x0C
}; // 0x10

struct WorldSectorRowRange {
    s32 m_base;                     // 0x00
    s32 m_minColumn;                // 0x04
    u32 m_limit;                    // 0x08
};

struct WsChunkHeader {
    u32 m_tag;                      // 0x00
    u32 m_reserved;                 // 0x04
};

struct WorldSectorInfoEntry {
    u16 m_index;                    // 0x00
    u16 m_pad02;                    // 0x02
    u32 m_value;                    // 0x04
}; // 0x08

struct WorldSectorInfoHeader {
    s32 m_nEntries;                 // 0x00
    WorldSectorInfoEntry* m_pEntries; // 0x04
};

struct WsAllocManager {
    u8 m_pad000[0x12C];             // 0x00..0x12B
    u32 m_bInitialized;             // 0x12C
};

struct WorldSectorDisplayState {
    u32 m_field00;                  // 0x00
    u32 m_field04;                  // 0x04
    u32 m_field08;                  // 0x08
    u32 m_field0C;                  // 0x0C
};


extern "C" {
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern u8* gPlayers[] __asm__("D_004E4910");
    extern u8 D_0050AA08[];
    extern u8 CUserDisplay_OnscnTimer[] __asm__("D_0050AA18");
    extern u8 D_0072F658[];
    extern u8 D_0050AB78[];
    extern u8 D_0050AB88[];
    extern u8 D_0050ABC0[];
    extern u8 D_0050ABD0[];
    extern u8 gVolatileHeap[] __asm__("D_0051C660");
    extern u8 GsBuffer[] __asm__("D_00520F90");
    extern CPool* ms_pBuildingPool __asm__("D_00487A9C");
    extern CVector4 gWorldOriginOffset __asm__("D_006FE980");
    extern void* pWorldLevel __asm__("D_0048F4F8");
    extern s32 D_0048702C;
    extern s32 D_00487014;
    extern s32 D_00487018;
    extern f32 D_004ADB9C;
    extern f32 ms_fTimeStepNonClipped __asm__("D_004CD300");
    extern u8 D_006F3DB8[];
    extern u8 D_004ADC80[];
    extern s32 D_00487024;
    extern CHud* TheHud __asm__("D_0048F374");
    extern CVehicle* CGameLogic_pShortCutTaxi __asm__("D_004CD358");
    extern u8** ms_modelInfoPtrs __asm__("D_00486518");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern void* gTextObject __asm__("D_0048A2A0");
    extern s32 D_0050ABB8;
    extern GsState006EDCA0 GsState __asm__("D_006EDCA0");
    extern u8 D_004ADC90[];

    s32 IsPedInVehicle(void*) __asm__("FUN_00219d50");
    void WorldSectors_InitWorld(void* p, s32 mode) __asm__("FUN_0023b8e8");
    void WorldSectors_InitWorldMemory(void* p) __asm__("FUN_0023ba70");
    void WorldSectors_LoadLevel(void* p, s32 newLevel, s32 reloadCell) __asm__("FUN_0023baf0");
    s32 WorldSectors_BeginCellLoad(void* p, s32 x, s32 y) __asm__("FUN_0023bdf8");
    void WorldSectors_LoadArea(void* p, void* buf) __asm__("FUN_0023bf38");
    void WorldSectors_ApplyCellDescriptor(void* p, void* info, u32 flags) __asm__("FUN_0023c018");
    void CCurrentVehicle_Display(void* p) __asm__("FUN_0023b128");
    void FUN_00396450(void*);
    void FUN_00126668(void*);
    void CPlaceName_Process(void* p) __asm__("FUN_0023ae88");
    void CPlaceName_Display(CPlaceName* placeName) __asm__("FUN_0023afb0");
    void ResetUserDisplayState(s32 flag, s32 id) __asm__("FUN_0023b2a8");
    WorldSectors* WorldSectors_Construct(WorldSectors* ws) __asm__("FUN_0023b3a8");
    void WorldSectors_Reset(WorldSectors* ws) __asm__("FUN_0023b860");
    void FUN_00396750(void*);
    void FUN_00126698(void*);
    void WorldSectors_CancelLoad(WorldSectors* ws, s32 unload) __asm__("FUN_002418f0");
    void* WorldSectors_GetDictionaryBuffer(WorldSectors* ws) __asm__("FUN_00241a18");
    void WorldSectors_DrawOverlayEntry(WorldSectors* ws, OverlayEntry* entry) __asm__("FUN_00241a88");
    void WorldSectors_ComposeOverlayMatrix(CMatrix* out, const CMatrix* matrix,
                                           const CVectorPad* scale,
                                           const CVectorPad* translation) __asm__("FUN_00241b58");
    void WorldSectors_AddOverlayEntry(WorldSectors* ws, OverlayModelInfo* modelInfo,
                                      CEntity* entity) __asm__("FUN_00241d28");
    void WorldSectors_GridToWorld(f32 gridX, f32 gridY, CVector4* out) __asm__("FUN_00241f00");
    void WorldSectors_ResetBuildingStates(WorldSectors* ws) __asm__("FUN_0023d4d0");
    void* GetMainHeap(void) __asm__("FUN_002bb658");
    void* HeapAlloc(void*, s32) __asm__("FUN_002bc730");
    void FUN_002aac20(void*, s32);
    void* RelocateAndInitResourceChunk(void*, void*, s32) __asm__("FUN_00324a50");
#ifndef NON_MATCHING
    void FUN_00403820(void*, s32);
#endif
    void CMatrix_DeletingDtor(void*, s32) __asm__("FUN_00403820");
    void WorldSectors_ReleaseCellDescriptor(void* p, void* info) __asm__("FUN_0023c0d0");
    void WorldSectors_TickCellTimers(void* p) __asm__("FUN_0023c530");
    void WorldSectors_FlushQueue(void* p) __asm__("FUN_0023c5b0");
    void WorldSectors_DrawSectorQuad(f32 width, f32 height) __asm__("FUN_0023c728");
    void WorldSectors_Process(void* p) __asm__("FUN_0023c820");
    void WorldSectors_UpdateOverride(WorldSectors* ws, s32 slotIndex) __asm__("FUN_0023d0b8");
    u64 WorldSectors_FindBuildingIndex(WorldSectors* ws, u32 buildingId) __asm__("FUN_0023d158");
    void WorldSectors_GetBuildingPosition(WorldSectors* ws, s32 buildingId,
                                          CVector4* outPos, u32* outModel) __asm__("FUN_0023d1f0");
    void WorldSectors_UpdateBuildingState(WorldSectors* ws, s32 buildingId,
                                          s32 value) __asm__("FUN_0023d3a0");
    void FUN_002411c0(void*);
    s32 WorldSectors_LoadCell(WorldSectors* ws, s32 x, s32 y) __asm__("FUN_002415b0");
    void FUN_0018ed28(CVector4*);
    void FUN_00317c90(void*, s32, u32);
    void FUN_002f5c80(s32);
    void FUN_002f5c38(f32, f32);
    void CWorldLevel_Alloc(void) __asm__("FUN_00471458");
    void WorldSectors_OnLoadComplete(WorldSectors* ws, s32 handle) __asm__("FUN_00241278");
    void WorldSectors_RequestCellLoad(WorldSectors* ws, WorldSectorRequestDesc* desc) __asm__("FUN_002417d0");
    void WorldSectors_RequestAreaLoad(WorldSectors* ws, WorldSectorRequestDesc* desc) __asm__("FUN_002414e8");
    s32 FUN_00476770(void*);
    void WorldSectors_DrawSectorNode(WorldSectors* ws, WorldSectorNode* node) __asm__("FUN_00240ed8");
    bool WorldSectors_SetSlotValue(WorldSectors* ws, s32 idx, u32 val) __asm__("FUN_0023d570");
    void ReplaceWithNewModel(s32, s32) __asm__("FUN_0032e660");
    void UpdateLoadingScreenFrame(void) __asm__("FUN_0021d9e0");
    void DelayThread(s32) __asm__("FUN_00468318");
    s32 CdStreamGetStatus(s32) __asm__("FUN_002218f0");
    void ProcessLightsForEntity(s32, s32) __asm__("FUN_0032e750");
    void WorldSectors_UnloadCell(WorldSectors* ws) __asm__("FUN_0023ced0");
    void HeapFree(void*, void*) __asm__("FUN_002bc9f8");
    void WorldSectors_UpdateRequest(WorldSectors* ws, s32 wait) __asm__("FUN_002411d0");
    void FUN_002419c8(void);
    void FUN_002419d0(void);
    void FUN_002413f8(s32);
    void FileSeek(s32, s32, s32) __asm__("FUN_00220730");
    s32 CFileMgr_RequestRead(s32, s32, s32, s32, void (*)(s32), s32) __asm__("FUN_002213d0");
    void CFileMgr_SetReadRequestName(s32, const char*) __asm__("FUN_00221540");
    void* GetRenderManager(void) __asm__("FUN_00265880");
    void FUN_001cece8(void*, s32, s32, s32, s32, s32);
    void FUN_001cedf8(void*, s32);
    void FUN_001ced88(void*, s32, s32, s32);
    void CHud_Alloc(void) __asm__("FUN_00470cf8");
    s32 CHud_GetUnk18(CHud* hud) __asm__("FUN_0031c178");
    void CHud_SetZoneName(CHud* hud, s32 val) __asm__("FUN_0031c168");
    s32 FUN_003673f8(CZone* zone);
    void CHud_SetVehicleName(CHud* hud, void* text) __asm__("FUN_0031c320");
    void* AllocMemory(s32) __asm__("FUN_002bd148");
    void* CText_Construct(void*) __asm__("FUN_003fb340");
    void* Text_Get(void*, void*) __asm__("FUN_003fb1a8");
    void CMatrix_ResetOrientation(void*) __asm__("FUN_004037e8");
    void atexit(void (*fn)(void)) __asm__("FUN_00460530");
    void FUN_00317e00(GsState006EDCA0*, u32*, u32*);
    f32 FloorF(f32) __asm__("FUN_0044a1e8");
    void Set2DScaleTranslate(f32, f32, f32, f32, void*) __asm__("FUN_00403848");
    void Timer2_SetTextureMatrix(void*) __asm__("FUN_002f7090");
    s32 FUN_00242078(void*, s32, s32);
    s32 WorldSectors_IsCellCurrent(WorldSectors* ws, s32 x, s32 y) __asm__("FUN_00242078");
    void FUN_0023cfe8(void*);
    void WorldSectors_ReleaseQuad(WorldSectors* ws) __asm__("FUN_0023cfe8");
    bool WorldSectors_ReloadCurrentCell(WorldSectors* ws) __asm__("FUN_0023d050");
    bool FUN_002419f8(void*);
    void CFileMgr_CancelReadRequest(s32) __asm__("FUN_002208d0");

    // World streaming/rendering helpers used by the sector pipeline.
    void* CFileMgr_OpenFile(const char*) __asm__("FUN_002206f0");
    void FileClose(void*) __asm__("FUN_00220710");
    s32 FileGetSize(void*) __asm__("FUN_00220750");
    s32 FileRead(void*, void*, s32) __asm__("FUN_00220778");
    void ZlibInflate(void*, s32, s32, void*) __asm__("FUN_0021fa38");
    void FUN_0023bf70(void*);
    void WorldSectors_ResolveBuildingPointers(WorldSectors* ws) __asm__("FUN_0023bf70");
    void WorldSectors_UpdateFocus(void* p, CVector4* pos) __asm__("FUN_0023c188");
    void FUN_0023c528(void);
    void WorldSectors_Noop(void) __asm__("FUN_0023c528");
    void FUN_0023c6b0(void*);
    void WorldSectors_FlushAndTick(void* p) __asm__("FUN_0023c6b0");
    void WorldSectors_ShutdownSectorQuad(void) __asm__("FUN_0023c700");
    void WorldSectors_UnloadWorld(WorldSectors* ws) __asm__("FUN_0023ce30");
    u32 CSimpleAllocator_GetFreeSpace(void*) __asm__("FUN_002bc1a8");
    CVectorPad GetSpeed(u8**) __asm__("FUN_0024a060");
    void* FindPlayerPed(void) __asm__("FUN_0024a430");
    void WorldSectors_SwapCells(WorldSectors* ws) __asm__("FUN_0023d740");
    void WorldSectors_UpdateCellOffset(WorldSectors* ws) __asm__("FUN_0023e328");
    void WorldSectors_Draw(void* p, s32 pass) __asm__("FUN_0023e748");
    void WorldSectors_DrawOverlayPacket(void* p, WorldSectorOverlayPacket* entry,
                                        u32 alpha, CVector4* pos, s32 prevMode)
        __asm__("func_002404C8");
    void WorldSectors_UpdateSectorQuadState(f32 width, f32 height, f32 drawWidth,
                                            f32 drawHeight, WorldSectorModelData* model,
                                            s32* curState, s32* outFlag, s32* outClose)
        __asm__("FUN_002407b8");
    s32 WorldSectors_DrawSector(void* p, void* sectorPtr, s32 pass) __asm__("FUN_002409c8");
    f32 FUN_00471e20(u16);
    void Timer2_FlushTexGsRegs(void) __asm__("FUN_002f7908");
    void Timer2_SetInstanceMatrixRef(void*) __asm__("FUN_002f55b0");
    s32 Timer2_TestBoxVisibility(void*, s32) __asm__("FUN_002f7528");
    void FUN_00317ce8(void*);
    void Timer2_SetRenderState(u32) __asm__("FUN_002f7388");
    void Timer2_ResetCounters(void) __asm__("FUN_002f7348");
    u32 CSimpleAllocator_GetLargestFreeBlock(void*) __asm__("FUN_002bbb00");
    s32 FUN_002bb8f0(void*, void*);
    void MemCpy(void*, void*, s32) __asm__("FUN_0045ce10");
    u32 GsBuffer_GetFreeSpace(void*) __asm__("FUN_00478628");
    void FUN_002f7d58(void*);
    s32 Timer2_GetLastVisibility(void) __asm__("FUN_002f7420");
    s32 FUN_00242198(void*, s32, s32);
    s32 WorldSectors_IsCellLoaded(WorldSectors* ws, s32 x, s32 y) __asm__("FUN_00242198");
    void WorldSectors_UpdateBuildings(WorldSectors* ws) __asm__("FUN_002422a8");
    void ResetWorldSectorDisplayState(s32 flag, s32 id) __asm__("FUN_00242368");
    u32 GetScreenFadeStatus(void*) __asm__("FUN_00377418");
    u8 GetJustSwitched(void*) __asm__("FUN_00377410");
    void DestroyRwMatrix(void*) __asm__("FUN_002c04c8");

    // World-sector init / sector draw helpers.
    void* FUN_004777f0(void*, u64, void*);
    void* OperatorNewArray(s32) __asm__("FUN_002bd178");
    void FreeMemory(void*) __asm__("FUN_002bd1a8");
    void* StlPoolAlloc(u32) __asm__("FUN_0046fc98");
    void StlPoolFree(void*, u32) __asm__("FUN_0046fcf0");
    void FUN_00241b08(void*);
    void FUN_0039cda0(f32, void*);
    void Timer2_SetStateMode(s32) __asm__("FUN_002f5e30");
    void Timer2_SubmitWorldGeometry(void*, u32) __asm__("FUN_002f7eb0");
    void FUN_002f7b30(void);
    void FUN_002f73c0(u32);
    void FUN_0047a850(s32, s32);
    void FUN_00408f30(f32, void*);
    void FUN_00317f10(GsState006EDCA0*, s16);
    void GsState_SetFlags(GsState006EDCA0*, s32, s32) __asm__("FUN_00317e20");
    extern u32 D_0050ABE0;
    extern u8 D_00490348[];
    extern u64 D_004ADAD8;

    extern f32 D_00487020;
    extern s32 D_00487010;
    extern f32 CDraw_ms_fFOV __asm__("D_00487484");
    extern char D_004ADAE0[];
    extern char D_004ADB00[];
    extern char D_004ADB20[];
    extern char D_004ADB40[];
    extern char D_004ADB60[];
    extern char D_004ADB80[];

    extern f32 TheCamera_m_matrix_pos_z __asm__("D_006F4508");
    extern s32 CGame_currLevel __asm__("D_004CD118");
    extern CTheZones* TheZones __asm__("D_00488C60");
    extern CCutsceneMgr* gGameState __asm__("D_0048F820");

    CVectorPad CPlayerInfo_GetPos(u8**) __asm__("FUN_0024a0d8");
    CZone* CTheZones_FindSmallestNavigationZoneForPosition(CTheZones* self, const CVectorPad* pos, s32 checkType0, s32 checkType1) __asm__("FUN_00367c98");
    s32 GetIsTimeInRange(u8, u32) __asm__("FUN_002287e8");
    void CWaterDataBuffer_Initialise(void*) __asm__("FUN_003693a0");
    void ZeroMemory(void*, s32, s32) __asm__("FUN_0045cfb8");
    void* CMenuManager_GetInstance(void) __asm__("FUN_00471400");
    void FUN_003b6890(void*, s32);
    void CMenuManager_UnloadTextures(void*, s32) __asm__("FUN_003b6890");
    void RelocateResourceChunk(void*, s32, s32) __asm__("FUN_00324ac0");
    void FileReleaseRequest(s32, s32*) __asm__("FUN_00220840");
    void CGameState_Alloc(void) __asm__("FUN_00472cf8");
    void FUN_002419d8(void*);
    void FUN_002419e8(void*);
    void WorldSectors_DispatchPendingEvent(WorldSectors* ws, WorldSectorPendingEvent* event) __asm__("FUN_00241488");
    void WorldSectors_QueueCellEvents(WorldSectors* ws) __asm__("FUN_0023d600");
}

bool WorldSectors_IsIdle(WorldSectors* ws) __asm__("FUN_002419f8");

extern "C" void FUN_0023ae78(void* p);

#ifdef NON_MATCHING
extern "C" CPlaceName* CPlaceName_Construct(CPlaceName* placeName) __asm__("FUN_0023ae50");
extern "C" void CPlaceName_Init(CPlaceName* placeName) __asm__("FUN_0023ae78");

// Logic-verified against SLUS_215.90.
CPlaceName* CPlaceName_Construct(CPlaceName* placeName) {
    CPlaceName_Init(placeName);
    return placeName;
}

// Logic-verified against SLUS_215.90.
void CPlaceName_Init(CPlaceName* placeName) {
    placeName->m_nAdditionalTimer = 0;
    placeName->m_pZone = NULL;
    placeName->m_pZone2 = NULL;
}
#else
extern "C" void* FUN_0023ae50(void* p) {
    FUN_0023ae78(p);
    return p;
}

extern "C" void FUN_0023ae78(void* p) {
    volatile u8* q = (volatile u8*)p;
    *(volatile u16*)(q + 0x8) = 0;
    *(volatile u32*)(q + 0x0) = 0;
    *(volatile u32*)(q + 0x4) = 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPlaceName_Process(void* p) {
    CPlaceName* placeName = static_cast<CPlaceName*>(p);
    u8** player = &gPlayers[(u32)PlayerInFocus * 100];
    CVectorPad pos = CPlayerInfo_GetPos(player);
    CZone* navigZone = CTheZones_FindSmallestNavigationZoneForPosition(TheZones, &pos, 0, 1);
    CZone* defaultZone = CTheZones_FindSmallestNavigationZoneForPosition(TheZones, &pos, 1, 0);

    if (navigZone == NULL) {
        placeName->m_pZone = NULL;
    }
    if (defaultZone == NULL) {
        placeName->m_pZone2 = NULL;
    }

    if (navigZone == placeName->m_pZone) {
        if (defaultZone == placeName->m_pZone2 || placeName->m_pZone != NULL) {
            if (navigZone != NULL || defaultZone != NULL) {
                if (placeName->m_nAdditionalTimer != 0) {
                    placeName->m_nAdditionalTimer--;
                }
            } else {
                placeName->m_nAdditionalTimer = 0;
                placeName->m_pZone = NULL;
                placeName->m_pZone2 = NULL;
            }
        } else {
            placeName->m_pZone2 = defaultZone;
            placeName->m_nAdditionalTimer = 250;
        }
    } else {
        placeName->m_pZone = navigZone;
        placeName->m_nAdditionalTimer = 250;
    }
    CPlaceName_Display(placeName);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023ae88);
#endif

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_0023AFA8);

#ifdef NON_MATCHING
void CPlaceName_Display(CPlaceName* placeName) {
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    if (CHud_GetUnk18(TheHud) != 0) {
        if (TheHud == NULL) {
            CHud_Alloc();
        }
        CHud* hud = TheHud;
        if (TheHud == NULL) {
            CHud_Alloc();
        }
        CHud_SetZoneName(hud, CHud_GetUnk18(TheHud));
        return;
    }

    s32 value = 0;
    if (placeName->m_pZone != NULL) {
        value = FUN_003673f8(placeName->m_pZone);
    } else if (placeName->m_pZone2 != NULL) {
        value = FUN_003673f8(placeName->m_pZone2);
    }
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    CHud_SetZoneName(TheHud, value);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023afb0);
#endif

extern "C" void FUN_0023b0b8(void* p);
extern "C" void FUN_0023b0c0(void** p);

#ifdef NON_MATCHING
extern "C" CCurrentVehicle* CCurrentVehicle_Construct(CCurrentVehicle* currentVehicle) __asm__("FUN_0023b090");

// Logic-verified against SLUS_215.90.
CCurrentVehicle* CCurrentVehicle_Construct(CCurrentVehicle* currentVehicle) {
    FUN_0023b0b8(currentVehicle);
    return currentVehicle;
}
#else
extern "C" void* FUN_0023b090(void* p) {
    FUN_0023b0b8(p);
    return p;
}
#endif

#ifdef NON_MATCHING
extern "C" void CCurrentVehicle_Init(CCurrentVehicle* currentVehicle) __asm__("FUN_0023b0b8");

// Logic-verified against SLUS_215.90.
void CCurrentVehicle_Init(CCurrentVehicle* currentVehicle) {
    currentVehicle->m_pCurrentVehicle = NULL;
}
#else
extern "C" void FUN_0023b0b8(void* p) {
    *(u32*)p = 0;
}
#endif

#ifdef NON_MATCHING
extern "C" void CCurrentVehicle_Process(CCurrentVehicle* currentVehicle) __asm__("FUN_0023b0c0");

// Logic-verified against SLUS_215.90.
void CCurrentVehicle_Process(CCurrentVehicle* currentVehicle) {
    u8** player = &gPlayers[(u32)PlayerInFocus * 100];
    if (IsPedInVehicle(*player) != 0) {
        currentVehicle->m_pCurrentVehicle = *reinterpret_cast<CVehicle**>(*player + 0x480);
    } else {
        currentVehicle->m_pCurrentVehicle = NULL;
    }
    CCurrentVehicle_Display(currentVehicle);
}
#else
extern "C" void FUN_0023b0c0(void** p) {
    u8** player = &gPlayers[(u32)PlayerInFocus * 100];
    if (IsPedInVehicle(*player) != 0) {
        *p = *(void**)(*player + 0x480);
    } else {
        *p = NULL;
    }
    CCurrentVehicle_Display(p);
}
#endif

#ifdef NON_MATCHING
void CCurrentVehicle_Display(void* p) {
    CCurrentVehicle* currentVehicle = static_cast<CCurrentVehicle*>(p);
    CVehicle* vehicle = currentVehicle->m_pCurrentVehicle;
    if (vehicle == NULL || vehicle == CGameLogic_pShortCutTaxi) {
        if (TheHud == NULL) {
            CHud_Alloc();
        }
        CHud_SetVehicleName(TheHud, NULL);
        return;
    }

    s32 modelIndex = vehicle->m_nModelIndex;
    CVehicleModelInfo* modelInfo = NULL;
    if (modelIndex < ms_numModelInfos) {
        modelInfo = reinterpret_cast<CVehicleModelInfo*>(ms_modelInfoPtrs[modelIndex]);
    }
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    void* text = Text_Get(gTextObject, modelInfo->m_gameName);
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    CHud_SetVehicleName(TheHud, text);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023b128);
#endif

#ifdef NON_MATCHING
extern "C" void CUserDisplay_Init(void) __asm__("FUN_0023b218");

// Logic-verified against SLUS_215.90.
void CUserDisplay_Init(void) {
    FUN_0023ae78(D_0050AA08);
    FUN_00396450(CUserDisplay_OnscnTimer);
    FUN_00126668(D_0072F658);
    FUN_0023b0b8(D_0050AB78);
}
#else
extern "C" void FUN_0023b218(void) {
    FUN_0023ae78(D_0050AA08);
    FUN_00396450(CUserDisplay_OnscnTimer);
    FUN_00126668(D_0072F658);
    FUN_0023b0b8(D_0050AB78);
}
#endif

extern "C" void FUN_0023b260(void) {
    CPlaceName_Process(D_0050AA08);
    FUN_00396750(CUserDisplay_OnscnTimer);
    FUN_00126698(D_0072F658);
    FUN_0023b0c0((void**)D_0050AB78);
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (delay-loop / scheduling diff only)
void ResetUserDisplayState(s32 flag, s32 id) {
    if (id == 0xffff && flag != 0) {
        CPlaceName_Construct(reinterpret_cast<CPlaceName*>(D_0050AA08));
        CCurrentVehicle_Construct(reinterpret_cast<CCurrentVehicle*>(D_0050AB78));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023b2a8);
#endif

extern "C" void FUN_0023b330(void) {
    ResetUserDisplayState(1, 0xffff);
}

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_0023B350);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90.
WorldSectors* WorldSectors_Construct(WorldSectors* ws) {
    ws->m_pStaticDesc = D_00490348;
    ws->m_10 = 0;
    ws->m_14 = 0;
    ws->m_pWorld = NULL;
    ws->m_pWorldMem = NULL;

    for (s32 i = 0; i < 3; i++) {
        ws->m_cells[i].m_field00 = 0;
        ws->m_cells[i].m_field04 = 0;
        ws->m_cells[i].m_field08 = -1;
        ws->m_cells[i].m_field10 = 0;
        ws->m_cells[i].m_field1C = 0;
    }
    for (s32 i = 0; i < 3; i++) {
        ws->m_quads[i].m_field00 = 0;
        ws->m_quads[i].m_field04 = 0;
        ws->m_quads[i].m_field08 = -1;
        ws->m_quads[i].m_field10 = 0;
    }

    ws->m_pOverride = NULL;
    ws->m_264 = 0;
    ws->m_268 = 0;
    ws->m_26c = 0;
    ws->m_27c = 0;

    for (s32 i = 0; i < 32; i++) {
        ws->m_slots[i].m_field40 = 0;
        ws->m_slots[i].m_flags48 &= ~1ULL;
        ws->m_slots[i].m_pBackupTarget = 0;
        ws->m_slots[i].m_flagsB8 &= ~1ULL;
        ws->m_slots[i].m_bInitialized = 0;
        ws->m_slots[i].m_bSkipBackup = 0;
    }

    ws->m_queueSize = 0x2000;
    for (s32 i = 0; i < 100; i++) {
        ws->m_slotValues[i] = 0;
    }
    ws->m_nPendingCount = 0;

    FUN_00241b08(ws);

    ws->m_pCell0 = &ws->m_cells[0];
    ws->m_pCell1 = &ws->m_cells[1];
    ws->m_pCell2 = &ws->m_cells[2];
    ws->m_pQuad0 = &ws->m_quads[0];
    ws->m_pQuad1 = &ws->m_quads[1];
    ws->m_pQuad2 = &ws->m_quads[2];
    ws->m_cachedBytes = 0;

    WsHeapTail* heap = reinterpret_cast<WsHeapTail*>(gVolatileHeap);
    void* callbackMem = AllocMemory(0x14);
    WsRefCounted* cb = static_cast<WsRefCounted*>(FUN_004777f0(callbackMem, D_004ADAD8, ws));
    if (cb != NULL) {
        cb->m_nRefCount++;
    }

    WsRefCounted** cur = heap->m_vecEnd;
    if (cur == heap->m_vecCap) {
        s32 sz = static_cast<s32>(cur - heap->m_vecBegin);
        s32 capacity = (sz != 0) ? sz * 2 : 1;
        u32 bytes = static_cast<u32>(capacity) * 4;
        WsRefCounted** newBuf;
        if (bytes < 0x101) {
            newBuf = static_cast<WsRefCounted**>(StlPoolAlloc(bytes));
        } else {
            newBuf = static_cast<WsRefCounted**>(AllocMemory(bytes));
        }

        WsRefCounted** dst = newBuf;
        for (WsRefCounted** src = heap->m_vecBegin; src != cur; ++src, ++dst) {
            if (dst != NULL) {
                WsRefCounted* elem = *src;
                *dst = elem;
                if (elem != NULL) {
                    elem->m_nRefCount++;
                }
            }
        }
        if (dst != NULL) {
            *dst = cb;
            if (cb != NULL) {
                cb->m_nRefCount++;
            }
            ++dst;
        }

        WsRefCounted** oldEnd = heap->m_vecEnd;
        for (WsRefCounted** src = heap->m_vecBegin; src != oldEnd; ++src) {
            WsRefCounted* elem = *src;
            if (elem != NULL) {
                elem->m_nRefCount--;
                if (elem->m_nRefCount == 0) {
                    FreeMemory(elem);
                }
            }
        }

        if (heap->m_vecBegin != NULL) {
            u32 oldBytes = static_cast<u32>(reinterpret_cast<u8*>(heap->m_vecCap) -
                                            reinterpret_cast<u8*>(heap->m_vecBegin));
            if (oldBytes < 0x101) {
                StlPoolFree(heap->m_vecBegin, oldBytes);
            } else {
                FreeMemory(heap->m_vecBegin);
            }
        }
        heap->m_vecCap = reinterpret_cast<WsRefCounted**>(reinterpret_cast<u8*>(newBuf) + bytes);
        heap->m_vecBegin = newBuf;
        heap->m_vecEnd = dst;
    } else {
        if (cur != NULL) {
            *cur = cb;
            if (cb != NULL) {
                cb->m_nRefCount++;
            }
        }
        heap->m_vecEnd = cur + 1;
    }

    if (heap->m_bRegisteredHook != 0) {
        typedef void (*WsCallbackFn)(WsRefCounted*, s32);
        WsCallbackFn callback = *reinterpret_cast<WsCallbackFn*>(cb->m_pData + 8);
        callback(cb, 0);
    }
    if (cb != NULL) {
        cb->m_nRefCount--;
        if (cb->m_nRefCount == 0) {
            FreeMemory(cb);
        }
    }

    ws->m_pOverlayBuffer = OperatorNewArray(0x3000);
    return ws;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023b3a8);
#endif

#ifdef NON_MATCHING
extern "C" s32 WorldSectors_GetEntryAddr(WorldSectors* ws, s32 index) __asm__("FUN_0023b810");
extern "C" s32 WorldSectors_GetEntryAddr(WorldSectors* ws, s32 index) {
    s32 base = *static_cast<s32*>(ws->m_pWorld);
    return base + index * 0xc;
}
extern "C" int FUN_0023b810(void* p, int index);
#else
extern "C" int FUN_0023b810(void* p, int index) {
    return **(int**)((u8*)p + 0x1c) + index * 0xc;
}
#endif

#ifdef NON_MATCHING
extern "C" s32 WorldSectors_Identity(WorldSectors* ws, s32 value) __asm__("FUN_0023b828");
extern "C" s32 WorldSectors_Identity(WorldSectors* ws, s32 value) {
    (void)ws;
    return value;
}
extern "C" int FUN_0023b828(void* p, int value);
#else
extern "C" int FUN_0023b828(void* p, int value) {
    return value;
}
#endif

#ifdef NON_MATCHING
extern "C" void WorldSectors_PushQueue(WorldSectors* ws, u32 value) __asm__("FUN_0023b830");
extern "C" void WorldSectors_PushQueue(WorldSectors* ws, u32 value) {
    u32* queue = static_cast<u32*>(ws->m_pQueue);
    queue[ws->m_queueHead2] = value;
    ws->m_queueHead2 = (ws->m_queueHead2 + 1) & static_cast<u32>(ws->m_queueSize - 1);
}
extern "C" void FUN_0023b830(void* p, u32 value);
#else
extern "C" void FUN_0023b830(void* p, u32 value) {
    *(u32*)(*(u32*)((u8*)p + 0x5ac) + *(u32*)((u8*)p + 0x5bc) * 4) = value;
    *(u32*)((u8*)p + 0x5bc) = (*(u32*)((u8*)p + 0x5bc) + 1) & (*(u32*)((u8*)p + 0x5c0) - 1);
}
#endif

#ifdef NON_MATCHING
void WorldSectors_Reset(WorldSectors* ws) {
    WorldSectors_CancelLoad(ws, 1);
    WorldSectors_ResetBuildingStates(ws);

    ws_fill(ws->m_slotValues, ws->m_slotValues + 100, 0u);
    ws->m_pCell0->m_field18 = 0;
    ws->m_pCell1->m_field18 = 0;
    ws->m_pCell2->m_field18 = 0;
    ws->m_height = 0.0f;
    ws->m_pOverride = NULL;
    ws->m_width = 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023b860);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void WorldSectors_InitWorld(void* p, s32 mode) {
    WorldSectors* ws = static_cast<WorldSectors*>(p);
    WsAllocManager* alloc = reinterpret_cast<WsAllocManager*>(D_006F3DB8);
    if (alloc->m_bInitialized == 0) {
        CWaterDataBuffer_Initialise(D_006F3DB8);
    }
    if (mode == 3 || mode == 0) {
        u8* mem = static_cast<u8*>(HeapAlloc(GetMainHeap(), 0x370000));
        ws->m_pSectorMem = mem;
        if (ws->m_pCell0->m_pData == NULL) {
            ws->m_cells[1].m_pData = mem + 0xdc000;
            ws->m_cells[2].m_pData = mem + 0x1b8000;
            ws->m_quads[1].m_pData = mem + 0x294000;
            ws->m_cells[0].m_pData = mem;
        }
        u8* buffer = static_cast<u8*>(HeapAlloc(D_006F3DB8, ws->m_queueSize << 2));
        ws->m_pQueue = buffer;
        ZeroMemory(buffer, 0, ws->m_queueSize << 2);
        ws->m_queueHead2 = 0;
        ws->m_queueHead = 0;
        ws->m_queueTail = 0;
        ws->m_queueTail2 = 0;
    } else {
        WorldSectors_CancelLoad(ws, 1);
        WorldSectors_UnloadCell(ws);
        ws->m_pCell2->m_field00 = 0;
        ws->m_pCell2->m_field08 = -1;
        ws->m_pQuad2->m_field00 = 0;
        ws->m_pQuad2->m_field08 = -1;
        ws->m_pCell1->m_field00 = 0;
        ws->m_pCell1->m_field08 = -1;
        ws->m_pQuad1->m_field00 = 0;
        ws->m_pQuad1->m_field08 = -1;
        WorldSectorWorld* world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
        if (world != NULL) {
            for (s32 i = 0; i < world->m_nModelEntries; i++) {
                world->m_pEntries[i].m_pCachedBlock = NULL;
                world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023b8e8);
#endif

#ifdef NON_MATCHING
void WorldSectors_InitWorldMemory(void* p) {
    WorldSectors* ws = static_cast<WorldSectors*>(p);
    if (ws->m_pWorldMem == NULL) {
        ws->m_nWorldMemSize = 0x63d400;
        u8* mem = static_cast<u8*>(HeapAlloc(GetMainHeap(), ws->m_nWorldMemSize));
        ws->m_pWorldMem = mem;
        ws->m_270 = 0;
        ws->m_quads[0].m_pData = mem + 0x561400;
        ws->m_pWorldMemAux = mem + 0x561400;
        WsHeapTail* heap = reinterpret_cast<WsHeapTail*>(gVolatileHeap);
        if (heap->m_bRegisteredHook == 0) {
            FUN_002aac20(gVolatileHeap, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023ba70);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90.
void WorldSectors_LoadLevel(void* p, s32 newLevel, s32 reloadCell) {
    WorldSectors* ws = static_cast<WorldSectors*>(p);
    WorldSectors_CancelLoad(ws, 1);
    if (ws->m_nLevel == newLevel) {
        return;
    }

    const char* levelFile = NULL;
    const char* archiveFile = NULL;
    if (newLevel == 2) {
        levelFile = D_004ADB20;
        archiveFile = D_004ADB40;
    } else if (newLevel < 3) {
        if (newLevel == 1) {
            levelFile = D_004ADAE0;
            archiveFile = D_004ADB00;
        }
    } else if (newLevel == 3) {
        levelFile = D_004ADB60;
        archiveFile = D_004ADB80;
    }

    WorldSectorWorld* world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
    if (world != NULL) {
        ws->m_264 = 0;
        FUN_0023c6b0(p);
        world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
        s32 modelCount = world->m_nModelEntries;
        if (modelCount < 1) {
            ws->m_pWorld = NULL;
        } else {
            for (s32 i = 0; i < modelCount; i++) {
                WorldModelEntry* entry = &world->m_pEntries[i];
                if (entry->m_pCachedBlock != NULL) {
                    HeapFree(D_006F3DB8, entry->m_pCachedBlock);
                }
                world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
                entry = &world->m_pEntries[i];
                entry->m_pCachedBlock = NULL;
                world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
            }
            ws->m_pWorld = NULL;
        }
        FileClose(ws->m_pArchive);
    }

    void* file = CFileMgr_OpenFile(levelFile);
    s32 fileSize = FileGetSize(file);
    s32 destOffset = (static_cast<s32>(reinterpret_cast<u32>(ws->m_pWorldMem)) + ws->m_nWorldMemSize) -
                     ((fileSize + 0xf) & ~0xf);
    FileGetSize(file);
    s32 readSize = FileGetSize(file);
    FileRead(file, reinterpret_cast<void*>(static_cast<u32>(destOffset)), readSize);
    FileClose(file);
    ZlibInflate(ws->m_pWorldMem, destOffset, ws->m_nWorldMemSize, ws->m_archiveDesc);

    WsChunkHeader header;
    header.m_tag = 0x57524c44;
    header.m_reserved = 0;
    u8* loaded = static_cast<u8*>(RelocateAndInitResourceChunk(&header, ws->m_pWorldMem, 0));
    ws->m_pWorld = loaded;

    world = reinterpret_cast<WorldSectorWorld*>(loaded);
    s32 count = world->m_nModelEntries;
    if (count > 0) {
        WorldModelEntry* entry = world->m_pEntries;
        for (s32 i = 0; i < count; i++) {
            FUN_0023b828(p, static_cast<s32>(reinterpret_cast<u32>(entry)));
            entry++;
        }
    }

    ws->m_pArchive = CFileMgr_OpenFile(archiveFile);
    FUN_0023bf70(p);

    s32 wantsFixup = 0;
    if (reloadCell != 0) {
        wantsFixup = ws->m_pCell0->m_field08 > 0;
    }
    s32 cellX = ws->m_pCell0->m_field08;
    s32 cellY = ws->m_pCell0->m_field0C;

    ws->m_nLevel = newLevel;
    ws->m_264 = 0;

    ws->m_pCell0->m_field00 = 0;
    ws->m_pCell0->m_field08 = -1;
    ws->m_pQuad0->m_field00 = 0;
    ws->m_pQuad0->m_field08 = -1;
    ws->m_pCell1->m_field00 = 0;
    ws->m_pCell1->m_field08 = -1;
    ws->m_pQuad1->m_field00 = 0;
    ws->m_pQuad1->m_field08 = -1;
    ws->m_pCell2->m_field00 = 0;
    ws->m_pCell2->m_field08 = -1;
    ws->m_pQuad2->m_field08 = -1;
    ws->m_pQuad2->m_field00 = 0;

    WorldSectors_UpdateOverride(ws, -1);
    if (wantsFixup) {
        CVector4 pos;
        WorldSectors_GridToWorld((f32)cellX, (f32)cellY, &pos);
        WorldSectors_UpdateFocus(p, &pos);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023baf0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 WorldSectors_BeginCellLoad(void* p, s32 x, s32 y) {
    WorldSectors* ws = static_cast<WorldSectors*>(p);
    void* mgr = CMenuManager_GetInstance();
    FUN_003b6890(mgr, 0);
    if (FUN_00242078(p, x, y) != 0) {
        return 1;
    }
    WorldSectorQuad* sector = ws->m_pQuad2;
    if (sector->m_pData == NULL) {
        WorldSectorCell* queue = ws->m_pCell2;
        if (queue->m_field04 != 0) {
            return 0;
        }
        sector->m_field00 = 0;
        sector->m_field08 = -1;
        queue = ws->m_pCell2;
        queue->m_field08 = -1;
        queue->m_field00 = 0;
        void* tmp = sector->m_pData;
        sector->m_pData = queue->m_pData;
        queue->m_pData = tmp;
    }
    WorldSectorWorld* world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
    if (world == NULL) {
        return 1;
    }
    WorldSectorCellDesc* entry = NULL;
    if ((u32)x < 11 && y >= 0 && y < 13) {
        s32 count = world->m_nCells;
        if (count > 0) {
            WorldSectorCellDesc* list = world->m_pCells;
            for (s32 i = 0; i < count; i++) {
                WorldSectorCellDesc* candidate = &list[i];
                if (candidate->m_x == static_cast<u16>(x) &&
                    candidate->m_y == static_cast<u16>(y)) {
                    entry = candidate;
                    break;
                }
            }
        }
    }
    if (entry == NULL) {
        return 1;
    }
    if (entry->m_field08 != 0) {
        sector = ws->m_pQuad2;
        sector->m_field08 = x;
        sector->m_field0C = y;
        WorldSectors_RequestAreaLoad(static_cast<WorldSectors*>(p),
                                     reinterpret_cast<WorldSectorRequestDesc*>(entry));
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023bdf8);
#endif

#ifdef NON_MATCHING
void WorldSectors_LoadArea(void* p, void* buf) {
    WsChunkHeader header;
    header.m_tag = 0x41524541;
    header.m_reserved = 0;
    void* volatile result = RelocateAndInitResourceChunk(&header, buf, 0);
    (void)result;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023bf38);
#endif

struct DummyBuilding { u8 pad[0x60]; };

#ifdef NON_MATCHING
void WorldSectors_ResolveBuildingPointers(WorldSectors* ws) {
    CPool* pool = CPools::GetBuildingPool();
    WorldSectorWorld* world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
    for (s32 i = 0; i < world->m_nBuildings; i++) {
        WorldSectorBuilding* building = &world->m_pBuildings[i];
        s32 slotIdx = static_cast<s32>(reinterpret_cast<u32>(building->m_pInstance));
        building->m_pInstance = reinterpret_cast<u8*>(pool->GetSlot<DummyBuilding>(slotIdx));
        world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
    }
}
#else
extern "C" void FUN_0023bf70(void* p) {
    CPool* pool = ms_pBuildingPool;
    u8* obj = *(u8**)((u8*)p + 0x1c);
    for (s32 i = 0; i < *(s32*)(obj + 0x2b0); i++) {
        s32 idx = *(s32*)(*(u8**)(obj + 0x2b4) + i * 0x1c);
        *(DummyBuilding**)(*(u8**)(*(u8**)((u8*)p + 0x1c) + 0x2b4) + i * 0x1c) = pool->GetSlot<DummyBuilding>(idx);
        obj = *(u8**)((u8*)p + 0x1c);
    }
}
#endif

#ifdef NON_MATCHING
void WorldSectors_ApplyCellDescriptor(void* p, void* info, u32 flags) {
    WorldSectorInfoHeader* header = static_cast<WorldSectorInfoHeader*>(info);
    u32 tagged = flags | 0x80000000u;
    WorldSectorInfoEntry* list = header->m_pEntries;
    for (s32 i = 0; i < header->m_nEntries; i++) {
        WorldSectorInfoEntry* item = &list[i];
        int entryAddr = FUN_0023b810(p, item->m_index);
        WorldModelEntry* entry = reinterpret_cast<WorldModelEntry*>(static_cast<u32>(entryAddr));
        if (entry->m_pCachedBlock != NULL) {
            FUN_0023b830(p, reinterpret_cast<u32>(entry->m_pCachedBlock));
            entry->m_pCachedBlock = NULL;
        }
        entry->m_unk08 = tagged;
        entry->m_pModel = reinterpret_cast<u8*>(item->m_value);
        FUN_0023b828(p, entryAddr);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c018);
#endif

#ifdef NON_MATCHING
void WorldSectors_ReleaseCellDescriptor(void* p, void* info) {
    if (info != NULL) {
        WorldSectorInfoHeader* header = static_cast<WorldSectorInfoHeader*>(info);
        for (s32 i = 0; i < header->m_nEntries; i++) {
            WorldSectorInfoEntry* item = &header->m_pEntries[i];
            int entryAddr = FUN_0023b810(p, item->m_index);
            WorldModelEntry* entry = reinterpret_cast<WorldModelEntry*>(
                static_cast<u32>(FUN_0023b828(p, entryAddr)));
            if (reinterpret_cast<u32>(entry->m_pModel) == item->m_value) {
                FUN_0023b830(p, reinterpret_cast<u32>(entry->m_pCachedBlock));
                entry->m_pModel = NULL;
                entry->m_pCachedBlock = NULL;
            }
        }
    }
    FUN_002411c0(p);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c0d0);
#endif

#ifdef NON_MATCHING
// Updates the streaming focus cell from the camera/world position.
void WorldSectors_UpdateFocus(void* p, CVector4* pos) {
    WorldSectors* ws = static_cast<WorldSectors*>(p);
    if (ws->m_nLevel != CGame_currLevel) {
        WorldSectors_LoadLevel(p, CGame_currLevel, 0);
    }

    s32 rowInt = (s32)((pos->y + 2000.0f) * 0.009237875f);
    s32 colInt = (s32)((pos->x + 2400.0f) * 0.008f + (f32)(rowInt & 1) * 0.5f);
    u32 row = (u32)rowInt;
    u32 col = (u32)colInt;
    u8* override = static_cast<u8*>(ws->m_pOverride);
    if (override != NULL) {
        row = override[1];
        col = override[0];
    }
    s32 cellX = (s32)(col / 3);
    s32 cellY = (s32)(row / 3);

    bool valid = false;
    if (row < 0x24) {
        WorldSectorWorld* world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
        WorldSectorRowRange* entry = world->GetRowRange(static_cast<s32>(row));
        s32 diff = (s32)col - entry->m_minColumn;
        if (diff >= 0) {
            u32 val = (u32)entry->m_base + (u32)diff * 0x20;
            valid = val < entry->m_limit;
        }
    }
    if (!valid) {
        return;
    }

    WorldSectorCell* nextCell = ws->m_pCell1;
    bool sameNext = (u32)nextCell->m_field08 == col && (u32)nextCell->m_field0C == row;
    if (sameNext && nextCell->m_field18 != 0 && FUN_00242078(p, cellX, cellY) != 0) {
        WorldSectors_SwapCells(ws);
    }

    WorldSectors_UnloadCell(ws);

    WorldSectorCell* curCell = ws->m_pCell0;
    bool sameCur = (u32)curCell->m_field08 == col && (u32)curCell->m_field0C == row;
    if (!sameCur || curCell->m_field18 == 0) {
        if (!FUN_002419f8(p)) {
            WorldSectorQuad* slot = ws->m_pQuad2;
            if (slot->m_field10 == 0) {
                WorldSectorCell* swapSlot = ws->m_pCell2;
                bool sameSlot = (u32)swapSlot->m_field08 == col && (u32)swapSlot->m_field0C == row;
                if (!sameSlot || swapSlot->m_field18 == 0) {
                    WorldSectors_CancelLoad(ws, 0);
                }
            } else {
                bool sameSlot = slot->m_field08 == cellX && slot->m_field0C == cellY;
                if (!sameSlot) {
                    WorldSectors_CancelLoad(ws, 0);
                }
            }
            while (!FUN_002419f8(p)) {
                WorldSectors_UpdateRequest(static_cast<WorldSectors*>(p), 1);
            }
        }

        while (!WorldSectors_BeginCellLoad(p, cellX, cellY)) {
            FUN_0023c6b0(p);
        }
        while (!FUN_002419f8(p)) {
            WorldSectors_UpdateRequest(static_cast<WorldSectors*>(p), 1);
        }
        while (!WorldSectors_LoadCell(ws, (s32)col, (s32)row)) {
            FUN_0023c6b0(p);
        }
        while (!FUN_002419f8(p)) {
            WorldSectors_UpdateRequest(static_cast<WorldSectors*>(p), 1);
        }
        while (!FUN_00242198(p, (s32)col, (s32)row)) {
            while (!WorldSectors_LoadCell(ws, (s32)col, (s32)row)) {
                FUN_0023c6b0(p);
            }
            while (!FUN_002419f8(p)) {
                WorldSectors_UpdateRequest(static_cast<WorldSectors*>(p), 1);
            }
        }

        WorldSectorCell* swapCell = ws->m_pCell2;
        if ((u32)swapCell->m_field08 == col && (u32)swapCell->m_field0C == row) {
            WorldSectorCell* other = ws->m_pCell1;
            ws->m_pCell1 = swapCell;
            ws->m_pCell2 = other;
        }
        WorldSectors_SwapCells(ws);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c188);
#endif

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_0023C520);

#ifdef NON_MATCHING
void WorldSectors_Noop(void) {
}
#else
extern "C" void FUN_0023c528(void) {
}
#endif

#ifdef NON_MATCHING
void WorldSectors_TickCellTimers(void* p) {
    WorldSectors* ws = static_cast<WorldSectors*>(p);
    if (ws->m_pCell0->m_field04 != 0) ws->m_pCell0->m_field04--;
    if (ws->m_pCell1->m_field04 != 0) ws->m_pCell1->m_field04--;
    if (ws->m_pCell2->m_field04 != 0) ws->m_pCell2->m_field04--;
    if (ws->m_pQuad0->m_field04 != 0) ws->m_pQuad0->m_field04--;
    if (ws->m_pQuad1->m_field04 != 0) ws->m_pQuad1->m_field04--;
    if (ws->m_pQuad2->m_field04 != 0) ws->m_pQuad2->m_field04--;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c530);
#endif

#ifdef NON_MATCHING
void WorldSectors_FlushQueue(void* p) {
    WorldSectors* ws = static_cast<WorldSectors*>(p);
    if (ws->m_264 != 0) {
        return;
    }
    u32 head = ws->m_queueHead;
    u32 tail = ws->m_queueTail;
    if (head != tail) {
        s32* buffer = static_cast<s32*>(ws->m_pQueue);
        s32* cur = buffer + head;
        if (tail < head) {
            s32 size = ws->m_queueSize;
            s32* end = buffer + size;
            while (cur != end) {
                s32 value = *cur;
                if (value != 0) {
                    HeapFree(D_006F3DB8, reinterpret_cast<void*>(static_cast<u32>(value)));
                }
                *cur = 0;
                cur++;
            }
            buffer = static_cast<s32*>(ws->m_pQueue);
            tail = ws->m_queueTail;
            cur = buffer;
        }
        s32* end = buffer + tail;
        while (cur != end) {
            s32 value = *cur;
            if (value != 0) {
                HeapFree(D_006F3DB8, reinterpret_cast<void*>(static_cast<u32>(value)));
            }
            *cur = 0;
            cur++;
        }
    }
    u32 mid = ws->m_queueTail2;
    ws->m_queueHead = ws->m_queueTail;
    ws->m_queueTail2 = ws->m_queueHead2;
    ws->m_queueTail = mid;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c5b0);
#endif

extern "C" void FrontendXfer_ClearAll(void* p) __asm__("FUN_003cd8a0");

#ifdef NON_MATCHING
void WorldSectors_FlushAndTick(void* p) {
    FrontendXfer_ClearAll(p);
    for (s32 i = 2; i >= 0; i--) {
        WorldSectors_TickCellTimers(p);
        WorldSectors_FlushQueue(p);
    }
}
#else
extern "C" void FUN_0023c6b0(void* p) {
    FrontendXfer_ClearAll(p);
    for (int i = 2; i >= 0; i--) {
        WorldSectors_TickCellTimers(p);
        WorldSectors_FlushQueue(p);
    }
}
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
void WorldSectors_ShutdownSectorQuad(void) {
    CMatrix_DeletingDtor(D_0050AB88, 2);
}
#else
extern "C" void FUN_0023c700(void) {
    FUN_00403820(D_0050AB88, 2);
}
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
void WorldSectors_DrawSectorQuad(f32 width, f32 height) {
    if (D_0050ABB8 == 0) {
        CMatrix_ResetOrientation(D_0050AB88);
        D_0050ABB8 = 1;
        atexit(WorldSectors_ShutdownSectorQuad);
    }
    u32 flags[2];
    FUN_00317e00(&GsState, &flags[0], &flags[1]);
    f32 offsetX = 0.0f;
    if (flags[0] == 0) {
        offsetX = -FloorF(width * 0.5f);
    }
    f32 offsetY = 0.0f;
    if (flags[1] == 0) {
        offsetY = -FloorF(height * 0.5f);
    }
    Set2DScaleTranslate(width, offsetX, height, offsetY, D_0050AB88);
    Timer2_SetTextureMatrix(D_0050AB88);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c728);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only).
void WorldSectors_Process(void* p) {
    WorldSectors* ws = static_cast<WorldSectors*>(p);

    WorldSectors_TickCellTimers(p);
    FUN_002411c0(p);
    if (ws->m_pWorld == NULL) {
        return;
    }

    if (CSimpleAllocator_GetFreeSpace(D_006F3DB8) < 0x10000 || CSimpleAllocator_GetLargestFreeBlock(D_006F3DB8) < 0x200) {
        if (ws->m_264 == 0) {
            WorldSectors_UnloadWorld(ws);
        }
    }

    if (ws->m_27c != 0) {
        if (CdStreamGetStatus(4) == 0) {
            if (pWorldLevel == NULL) {
                CWorldLevel_Alloc();
            }
            WorldSectors_OnLoadComplete(static_cast<WorldSectors*>(pWorldLevel), ws->m_27c);
        }
    }

    if (ws->m_264 == 0) {
        WorldSectors_FlushQueue(p);
    } else {
        s32 fade = (s32)((f32)ws->m_264 - ms_fTimeStepNonClipped * (f32)D_00487018);
        ws->m_264 = fade;
        if (fade > 0x1ff) {
            ws->m_264 = 0x1ff;
            D_00487018 = -D_00487018;
        }
        if (ws->m_264 < 1) {
            if (D_00487014 == 0) {
                WorldSectors_UnloadCell(ws);
            } else {
                ws->m_264 = 1 - ws->m_264;
                D_00487018 = -D_00487018;
            }
        }
    }

    CVector4 camPos;
    camPos.x = TheCamera.m_matrix.pos.x;
    camPos.y = TheCamera.m_matrix.pos.y;
    camPos.z = TheCamera.m_matrix.pos.z;
    camPos.pad = TheCamera.m_matrix.pos.pad;

    if (ws->m_pCell0->m_field08 < 1) {
        WorldSectors_UpdateFocus(p, &camPos);
    }

    CVector4 cellPos;
    WorldSectors_GridToWorld((f32)ws->m_pCell0->m_field08, (f32)ws->m_pCell0->m_field0C, &cellPos);

    f32 dx = cellPos.x - camPos.x;
    f32 dy = cellPos.y - camPos.y;
    f32 dz = cellPos.z - camPos.z;
    f32 cell0DistSq = dx * dx + dy * dy;
    f32 cell0Dist = CVectorSqrt(cell0DistSq);

    f32 bestDist = D_004ADB9C;
    WorldSectorCell* nextCell = ws->m_pCell1;
    if (nextCell->m_field08 > 0 && nextCell->m_field18 != 0) {
        if (FUN_00242078(p, nextCell->m_field08 / 3, nextCell->m_field0C / 3) != 0) {
            WorldSectors_GridToWorld((f32)nextCell->m_field08, (f32)nextCell->m_field0C, &cellPos);
            dx = cellPos.x - camPos.x;
            dy = cellPos.y - camPos.y;
            dz = cellPos.z - camPos.z;
            bestDist = CVectorSqrt(dx * dx + dy * dy);
        }
    }

    WorldSectorCell* thirdCell = ws->m_pCell2;
    f32 thirdDist = D_004ADB9C;
    if (thirdCell->m_field08 > 0 && thirdCell->m_field18 != 0 && FUN_002419f8(p)) {
        if (FUN_00242078(p, thirdCell->m_field08 / 3, thirdCell->m_field0C / 3) != 0) {
            WorldSectors_GridToWorld((f32)thirdCell->m_field08, (f32)thirdCell->m_field0C, &cellPos);
            dx = cellPos.x - camPos.x;
            dy = cellPos.y - camPos.y;
            dz = cellPos.z - camPos.z;
            thirdDist = CVectorSqrt(dx * dx + dy * dy);
            if (thirdDist < bestDist && ws->m_264 == 0) {
                WorldSectorCell* tmp = ws->m_pCell1;
                ws->m_pCell1 = ws->m_pCell2;
                ws->m_pCell2 = tmp;
                bestDist = thirdDist;
            }
        }
    }

    if (bestDist < cell0Dist || (ws->m_pCell0->m_field18 == 0 && bestDist < D_004ADB9C)) {
        WorldSectors_SwapCells(ws);
    }

    if (thirdDist < bestDist) {
        return;
    }

    if (ws->m_pOverride != NULL && ws->m_pCell0->m_field08 > 0 && ws->m_pCell0->m_field18 != 0) {
        return;
    }
    if (ws->m_pCell2->m_field04 != 0) {
        return;
    }
    if (ws->m_pQuad2->m_field04 != 0) {
        return;
    }
    if (ws->m_268 != 0) {
        return;
    }

    if (!FUN_002419f8(p)) {
        WorldSectors_UpdateRequest(static_cast<WorldSectors*>(p), 0);
        FUN_002411c0(p);
        return;
    }

    if (FindPlayerPed() == NULL) {
        return;
    }

    CVectorPad leaderPos;
    leaderPos.x = camPos.x + TheCamera.m_matrix.up.x * 50.0f;
    leaderPos.y = camPos.y + TheCamera.m_matrix.up.y * 50.0f;
    leaderPos.z = camPos.z + TheCamera.m_matrix.up.z * 50.0f;

    CVectorPad playerOffset = GetSpeed(&gPlayers[(u32)PlayerInFocus * 100]);
    f32 targetX = leaderPos.x + playerOffset.x * 150.0f;
    f32 targetY = leaderPos.y + playerOffset.y * 150.0f;
    f32 targetZ = leaderPos.z + playerOffset.z * 150.0f;

    s32 row = (s32)((targetY + 2000.0f) * 0.009237875f);
    s32 col = (s32)((targetX + 2400.0f) * 0.008f + (f32)(row & 1) * 0.5f);
    WorldSectors_LoadCell(ws, col, row);
    FUN_0023c528();
    FUN_002411c0(p);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c820);
#endif

#ifdef NON_MATCHING
void WorldSectors_UnloadWorld(WorldSectors* ws) {
    WorldSectors_UnloadCell(ws);
    FUN_0023c6b0(ws);
    WorldSectorWorld* world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
    for (s32 i = 0; i < world->m_nModelEntries; i++) {
        WorldModelEntry* entry = &world->m_pEntries[i];
        if (entry->m_pCachedBlock != NULL) {
            HeapFree(D_006F3DB8, entry->m_pCachedBlock);
            world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
            entry = &world->m_pEntries[i];
        }
        entry->m_pCachedBlock = NULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023ce30);
#endif

#ifdef NON_MATCHING
void WorldSectors_UnloadCell(WorldSectors* ws) {
    if (ws->m_pWorld == NULL) {
        return;
    }
    ws->m_264 = 0;
    WorldSectorCell* cell = ws->m_pCell1;
    if (cell->m_field00 != 0) {
        WorldSectorWorld* world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
        for (s32 i = 0; i < cell->m_field1C; i++) {
            WorldSectorGroup* group = cell->m_groups[i];
            if (group == NULL) {
                continue;
            }
            WorldSectorPair* pairs = group->m_pPairs;
            s32 numPairs = group->m_nPairs;
            for (s32 j = 0; j < numPairs; j++) {
                WorldSectorPair* pair = &pairs[j];
                WorldModelEntry* entry = &world->m_pEntries[pair->m_index];
                if (reinterpret_cast<u32>(entry->m_pModel) ==
                    static_cast<u32>(pair->m_value)) {
                    entry->m_pModel = NULL;
                    if (entry->m_pCachedBlock != NULL) {
                        FUN_0023b830(ws, reinterpret_cast<u32>(entry->m_pCachedBlock));
                        entry->m_pCachedBlock = NULL;
                    }
                }
            }
        }
        cell->m_field00 = 0;
    }
    FUN_0023cfe8(ws);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023ced0);
#endif

#ifdef NON_MATCHING
void WorldSectors_ReleaseQuad(WorldSectors* ws) {
    WorldSectorQuad* quad = ws->m_pQuad1;
    u8* data = static_cast<u8*>(quad->m_pData);
    if (data != NULL && quad->m_field00 != 0) {
        WorldSectors_ReleaseCellDescriptor(ws, data + 0x20);
        ws->m_pQuad1->m_field00 = 0;
        FUN_002411c0(ws);
    }
}
#else
extern "C" void FUN_0023cfe8(void* p) {
    u8* base = (u8*)p;
    u8* sub = *(u8**)(base + 0x254);
    u8* ptr = *(u8**)(sub + 0x10);
    if (ptr != NULL && *(s32*)sub != 0) {
        WorldSectors_ReleaseCellDescriptor(p, ptr + 0x20);
        **(u32**)(base + 0x254) = 0;
        FUN_002411c0(p);
    }
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/world_sectors", func_0023D040);

#ifdef NON_MATCHING
bool WorldSectors_ReloadCurrentCell(WorldSectors* ws) {
    FUN_002411c0(ws);
    if (ws->m_264 != 0) {
        return false;
    }
    WorldSectors_CancelLoad(ws, 1);
    ws->m_268 = 1;
    WorldSectorCell* cell = ws->m_pCell0;
    WorldSectors_LoadCell(ws, cell->m_field08, cell->m_field0C);
    FUN_002411c0(ws);
    return true;
}
#else
extern "C" bool FUN_0023d050(void* p) {
    u8* base = (u8*)p;
    FUN_002411c0(p);
    if (*(s32*)(base + 0x264) != 0) {
        return false;
    }
    WorldSectors_CancelLoad(static_cast<WorldSectors*>(p), 1);
    *(s32*)(base + 0x268) = 1;
    s32* sub = *(s32**)(base + 0x248);
    WorldSectors_LoadCell(static_cast<WorldSectors*>(p), sub[2], sub[3]);
    FUN_002411c0(p);
    return true;
}
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
void WorldSectors_UpdateOverride(WorldSectors* ws, s32 slotIndex) {
    WorldSectorWorld* world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
    if (world == NULL) {
        return;
    }
    ws->m_pOverride = NULL;
    for (s32 i = 0; i < world->m_nEventDefs; i++) {
        WorldSectorEventDef* eventDef = &world->m_pEventDefs[i];
        u8 slot = eventDef->m_slot;
        if (ws->m_slotValues[slot] == eventDef->m_value) {
            WorldSectorEventDef* current =
                static_cast<WorldSectorEventDef*>(ws->m_pOverride);
            if (current == NULL) {
                ws->m_pOverride = eventDef;
            } else if (slot == slotIndex) {
                ws->m_slotValues[current->m_slot] = 0;
                ws->m_pOverride = eventDef;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d0b8);
#endif

#ifdef NON_MATCHING
u64 WorldSectors_FindBuildingIndex(WorldSectors* ws, u32 buildingId) {
    FUN_002411c0(ws);
    WorldSectorWorld* world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
    for (s32 i = 0; i < world->m_nBuildings; i++) {
        WorldSectorBuilding* building = &world->m_pBuildings[i];
        if (building->m_pInstance != NULL &&
            static_cast<u32>(building->m_id) == buildingId) {
            return static_cast<u64>(static_cast<u32>(
                GetBuildingPoolIndex(ms_pBuildingPool, building->m_pInstance)));
        }
    }
    return static_cast<u64>(-1);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d158);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90.
void WorldSectors_GetBuildingPosition(WorldSectors* ws, s32 buildingId,
                                      CVector4* outPos, u32* outModel) {
    FUN_002411c0(ws);
    WorldSectorWorld* world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
    for (s32 i = 0; i < world->m_nBuildings; i++) {
        WorldSectorBuilding* building = &world->m_pBuildings[i];
        if (building->m_pInstance == NULL) {
            continue;
        }
        if (buildingId != building->m_id) {
            continue;
        }
        WorldSectorBuildingModel* model =
            reinterpret_cast<WorldSectorBuildingModel*>(building->m_pInstance);
        s16 modelIndex = model->m_nModelIndex;
        CBaseModelInfo* modelInfo =
            reinterpret_cast<CBaseModelInfo*>(ms_modelInfoPtrs[modelIndex]);
        WorldSectorModelPlacement* placement =
            reinterpret_cast<WorldSectorModelPlacement*>(modelInfo->m_pColModel);
        const CMatrix& matrix = model->m_matrix;
        *outModel = placement->m_modelId;
        outPos->x = matrix.right.x * placement->m_x + matrix.up.x * placement->m_y +
                    matrix.at.x * placement->m_z + matrix.pos.x;
        outPos->y = matrix.right.y * placement->m_x + matrix.up.y * placement->m_y +
                    matrix.at.y * placement->m_z + matrix.pos.y;
        outPos->z = matrix.right.z * placement->m_x + matrix.up.z * placement->m_y +
                    matrix.at.z * placement->m_z + matrix.pos.z;
        outPos->pad = 1.0f;
        return;
    }
    *outModel = 0;
    outPos->x = 0.0f;
    outPos->y = 0.0f;
    outPos->z = 0.0f;
    outPos->pad = 1.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d1f0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void WorldSectors_UpdateBuildingState(WorldSectors* ws, s32 buildingId, s32 value) {
    FUN_002411c0(ws);
    WorldSectorWorld* world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
    bool matched = false;
    for (s32 i = 0; i < world->m_nBuildings; i++) {
        WorldSectorBuilding* building = &world->m_pBuildings[i];
        if (building->m_pInstance != NULL) {
            if (buildingId == building->m_id) {
                if (value == 0) {
                    matched = true;
                    WorldSectors_SetSlotValue(ws, building->m_slot, 0);
                    world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
                    building = &world->m_pBuildings[i];
                    ReplaceWithNewModel(
                        static_cast<s32>(reinterpret_cast<u32>(building->m_pInstance)),
                        building->m_modelOff);
                } else if (building->m_value == value) {
                    matched = true;
                    WorldSectors_SetSlotValue(ws, building->m_slot, static_cast<u32>(value));
                    world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
                    building = &world->m_pBuildings[i];
                    ReplaceWithNewModel(
                        static_cast<s32>(reinterpret_cast<u32>(building->m_pInstance)),
                        building->m_modelOn);
                }
            } else if (matched) {
                FUN_002411c0(ws);
                return;
            }
        }
        world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d3a0);
#endif

#ifdef NON_MATCHING
// Resets all world buildings to their inactive state.
void WorldSectors_ResetBuildingStates(WorldSectors* ws) {
    FUN_002411c0(ws);
    WorldSectorWorld* world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
    for (s32 i = 0; i < world->m_nBuildings; i++) {
        WorldSectorBuilding* building = &world->m_pBuildings[i];
        if (building->m_pInstance != NULL) {
            WorldSectors_SetSlotValue(ws, building->m_slot, 0);
            world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
            building = &world->m_pBuildings[i];
            ReplaceWithNewModel(static_cast<s32>(reinterpret_cast<u32>(building->m_pInstance)),
                         building->m_modelOff);
        }
        world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d4d0);
#endif

#ifdef NON_MATCHING
// Updates one event slot value and invalidates cached cells.
bool WorldSectors_SetSlotValue(WorldSectors* ws, s32 idx, u32 val) {
    FUN_002411c0(ws);
    if (ws->m_slotValues[idx] != val) {
        ws->m_slotValues[idx] = val;
        ws->m_pCell2->m_field18 = 0;
        ws->m_pCell1->m_field18 = 0;
        ws->m_pCell0->m_field18 = 0;
        WorldSectors_UpdateOverride(ws, idx);
        FUN_002411c0(ws);
        return true;
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d570);
#endif

#ifdef NON_MATCHING
// Queues cell events whose conditions are currently satisfied.
void WorldSectors_QueueCellEvents(WorldSectors* ws) {
    FUN_002411c0(ws);
    WorldSectorCellEvents* events = reinterpret_cast<WorldSectorCellEvents*>(
        ws->m_pCell2->m_groups[0]);
    s32 count = static_cast<s32>(events->m_nEvents);
    for (s32 i = count - 1; i >= 0; i--) {
        WorldSectorEventEntry* event = &events->m_pEvents[i];
        bool active;
        if (event->m_condition == 0xff) {
            active = true;
        } else if ((event->m_condition & 0x80) == 0) {
            active = (event->m_arg == ws->m_slotValues[event->m_condition]);
        } else {
            active = GetIsTimeInRange(event->m_arg, event->m_condition & 0x7f) != 0;
        }
        if (active) {
            s32 index = ws->m_nPendingCount;
            ws->m_pendingEvents[index].m_type = 1;
            WorldSectorWorld* world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
            ws->m_pendingEvents[index].m_data =
                static_cast<u32>(world->GetRowRange(0)->m_base) +
                static_cast<u32>(event->m_index) * 0x20;
            ws->m_nPendingCount = index + 1;
        }
    }
    FUN_002411c0(ws);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d600);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only).
// Promotes the queued sector cell to active, retiring the previous cell.
void WorldSectors_SwapCells(WorldSectors* ws) {
    FUN_002411c0(ws);

    CVector4 sectorPos;
    WorldSectors_GridToWorld((f32)ws->m_pCell1->m_field08,
                 (f32)ws->m_pCell1->m_field0C, &sectorPos);

    WorldSectorCell* oldCell0 = ws->m_pCell0;
    WorldSectorCell* oldCell1 = ws->m_pCell1;
    ws->m_pCell1 = oldCell0;
    ws->m_pCell0 = oldCell1;
    FUN_0023c528();

    s32 cellX = ws->m_pCell0->m_field08 / 3;
    s32 cellY = ws->m_pCell0->m_field0C / 3;

    WorldSectorCellDesc* cellDesc = NULL;
    WorldSectorWorld* world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
    if ((u32)cellX < 0xB && cellY >= 0 && cellY < 0xD) {
        s32 count = world->m_nCells;
        if (count > 0) {
            WorldSectorCellDesc* list = world->m_pCells;
            for (s32 i = 0; i < count; i++) {
                WorldSectorCellDesc* candidate = &list[i];
                if (candidate->m_x == (u16)cellX &&
                    candidate->m_y == (u16)cellY) {
                    cellDesc = candidate;
                    break;
                }
            }
        }
    }

    bool refreshQuad = false;
    if (cellDesc == NULL) {
        WorldSectorQuad* oldQuad0 = ws->m_pQuad0;
        WorldSectorQuad* oldQuad1 = ws->m_pQuad1;
        ws->m_pQuad1 = oldQuad0;
        ws->m_pQuad0 = oldQuad1;
        oldQuad1->m_field08 = -1;
        oldQuad1->m_field00 = 0;
    } else {
        WorldSectorQuad* q0 = ws->m_pQuad0;
        if (q0->m_field08 == cellX && q0->m_field0C == cellY) {
            refreshQuad = (q0->m_field00 == 0);
        } else {
            if (FUN_002419f8(ws)) {
                WorldSectorQuad* q2 = ws->m_pQuad2;
                if (q2->m_field08 == cellX && q2->m_field0C == cellY) {
                    WorldSectorQuad* oldQuad1 = ws->m_pQuad1;
                    ws->m_pQuad1 = q2;
                    ws->m_pQuad2 = oldQuad1;
                }
            }
            WorldSectorQuad* oldQuad0 = ws->m_pQuad0;
            ws->m_pQuad0 = ws->m_pQuad1;
            ws->m_pQuad1 = oldQuad0;
            refreshQuad = true;
        }
    }

    if (ws->m_pCell1->m_field08 <= 0 || ws->m_pCell1->m_field00 == 0 ||
        ws->m_268 != 0 ||
        GetScreenFadeStatus(&TheCamera) == 2 ||
        GetJustSwitched(&TheCamera) != 0) {
        WorldSectors_UnloadCell(ws);
    } else if (ws->m_264 <= 0) {
        ws->m_264 = 0x1DF;
    } else {
        ws->m_264 = 0x1FE - ws->m_264;
    }

    if (ws->m_264 > 0) {
        WorldSectorCell* cell1 = ws->m_pCell1;
        WorldSectorWorld* currentWorld =
            static_cast<WorldSectorWorld*>(ws->m_pWorld);
        WorldModelEntry* worldEntries = currentWorld->m_pEntries;
        for (s32 i = 0; i < cell1->m_field1C; i++) {
            WorldSectorGroup* group = cell1->m_groups[i];
            if (group != NULL) {
                WorldSectorPair* pair = group->m_pPairs;
                WorldSectorPair* end = pair + group->m_nPairs;
                for (; pair != end; pair++) {
                    worldEntries[pair->m_index].m_pModel = NULL;
                }
            }
        }
    }

    WorldSectorCell* cell = ws->m_pCell0;
    for (s32 i = 0; i < cell->m_field1C; i++) {
        WorldSectorGroup* group = cell->m_groups[i];
        if (group != NULL) {
            WorldSectorPair* pair = group->m_pPairs;
            WorldSectorPair* end = pair + group->m_nPairs;
            for (; pair != end; pair++) {
                WorldSectorWorld* currentWorld =
                    static_cast<WorldSectorWorld*>(ws->m_pWorld);
                WorldModelEntry* entry =
                    &currentWorld->m_pEntries[pair->m_index];
                entry->m_pModel = reinterpret_cast<u8*>(pair->m_value);
                WorldSectorCell* curCell = ws->m_pCell0;
                entry->m_unk08 = (u32)curCell->m_field08 | 0x40000000u |
                                 ((u32)curCell->m_field0C << 16);
                if (entry->m_pCachedBlock != NULL) {
                    FUN_0023b830(ws, reinterpret_cast<u32>(entry->m_pCachedBlock));
                    entry->m_pCachedBlock = NULL;
                }
            }
        }
        cell = ws->m_pCell0;
    }
    ws->m_pCell0->m_field00 = 1;

    if (refreshQuad) {
        u8* quadDescriptor =
            static_cast<u8*>(ws->m_pQuad0->m_pData) + 0x20;
        WorldSectors_ApplyCellDescriptor(ws, quadDescriptor,
                                         ((u32)cellY << 16) | (u32)cellX);
        ws->m_pQuad0->m_field00 = 1;
    }

    WorldSectorGroup* group0 = ws->m_pCell0->m_groups[0];
    WorldSectorNode* node = group0->m_pNodeBounds[0];
    WorldSectorNode* nodeEnd = group0->m_pNodeBounds[8];
    while (node != nodeEnd) {
        WorldSectorWorld* currentWorld =
            static_cast<WorldSectorWorld*>(ws->m_pWorld);
        if (currentWorld->m_pEntries[node->m_worldIndex].m_pModel == NULL) {
            node->m_flags |= 0x8000;
        } else {
            node->m_flags &= 0x7FFF;
            WorldSectorEventEntry* event = currentWorld->m_pEvents;
            WorldSectorEventEntry* eventEnd =
                event + currentWorld->m_nEvents;
            while (event != eventEnd) {
                if (event->m_index == (node->m_flags & 0x7FFF)) {
                    u8 kind = event->m_condition;
                    if (kind == 0xFF) {
                        node->m_flags |= 0x8000;
                    } else if ((kind & 0x80) == 0) {
                        u32 inactive =
                            (ws->m_slotValues[kind] != (u32)event->m_arg)
                                ? 1u
                                : 0u;
                        node->m_flags =
                            (u16)((node->m_flags & 0x7FFF) | (inactive << 15));
                    } else {
                        s32 result =
                            GetIsTimeInRange(event->m_arg, (u32)(kind & 0x7F));
                        u32 inactive = (u32)((result ^ 1) & 1);
                        node->m_flags =
                            (u16)((node->m_flags & 0x7FFF) | (inactive << 15));
                    }
                }
                event++;
            }
        }
        node++;
    }

    if (ws->m_264 > 0) {
        WorldSectorCell* cell1 = ws->m_pCell1;
        for (s32 i = 0; i < cell1->m_field1C; i++) {
            WorldSectorGroup* group = cell1->m_groups[i];
            if (group != NULL) {
                WorldSectorWorld* currentWorld =
                    static_cast<WorldSectorWorld*>(ws->m_pWorld);
                WorldModelEntry* worldEntries = currentWorld->m_pEntries;
                WorldSectorPair* pair = group->m_pPairs;
                WorldSectorPair* end = pair + group->m_nPairs;
                for (; pair != end; pair++) {
                    if (worldEntries[pair->m_index].m_pModel == NULL) {
                        worldEntries[pair->m_index].m_pModel =
                            reinterpret_cast<u8*>(pair->m_value);
                    }
                }
            }
        }
    }

    FUN_002411c0(ws);

    cell = ws->m_pCell0;
    group0 = cell->m_groups[0];
    for (s32 range = 0; range < 8; range++) {
        WorldSectorNode* renderNode = group0->m_pNodeBounds[range];
        WorldSectorNode* renderEnd = group0->m_pNodeBounds[range + 1];
        while (renderNode != renderEnd) {
            u32 slotIndex = renderNode->m_flags & 0x7FFF;
            if (slotIndex >= 32) {
                break;
            }
            WorldSectorSlot* slot = &ws->m_slots[slotIndex];
            if (slot->m_bInitialized != 0) {
                renderNode++;
                continue;
            }

            const f32* src = renderNode->m_pMatrix;
            if (src == NULL) {
                src = renderNode->m_matrix;
            }
            renderNode->m_pMatrix = NULL;
            slot->m_bInitialized = 1;

            CMatrix& mat = slot->m_matrix;
            mat.right.x = src[0];
            mat.right.y = src[1];
            mat.right.z = src[2];
            mat.up.x = src[4];
            mat.up.y = src[5];
            mat.up.z = src[6];
            mat.at.x = src[8];
            mat.at.y = src[9];
            mat.at.z = src[10];
            mat.pos.x = src[12] + sectorPos.x;
            mat.pos.y = src[13] + sectorPos.y;
            mat.pos.z = src[14];

            f32 lenRight = CVectorSqrt(mat.right.x * mat.right.x +
                                       mat.right.y * mat.right.y +
                                       mat.right.z * mat.right.z);
            f32 lenUp = CVectorSqrt(mat.up.x * mat.up.x +
                                    mat.up.y * mat.up.y +
                                    mat.up.z * mat.up.z);
            f32 lenAt = CVectorSqrt(mat.at.x * mat.at.x +
                                    mat.at.y * mat.at.y +
                                    mat.at.z * mat.at.z);
            slot->m_scaleX = lenRight;
            slot->m_scaleY = lenUp;
            slot->m_scaleZ = lenAt;
            f32 invRight = 1.0f / lenRight;
            f32 invUp = 1.0f / lenUp;
            f32 invAt = 1.0f / lenAt;
            mat.right.x *= invRight;
            mat.right.y *= invRight;
            mat.right.z *= invRight;
            mat.up.x *= invUp;
            mat.up.y *= invUp;
            mat.up.z *= invUp;
            mat.at.x *= invAt;
            mat.at.y *= invAt;
            mat.at.z *= invAt;

            WorldSectorWorld* currentWorld =
                static_cast<WorldSectorWorld*>(ws->m_pWorld);
            f32 vx = currentWorld->m_slotOffsets[slotIndex][0];
            f32 vy = currentWorld->m_slotOffsets[slotIndex][1];
            f32 vz = currentWorld->m_slotOffsets[slotIndex][2];
            f32 dotRight =
                mat.right.x * vx + mat.right.y * vy + mat.right.z * vz;
            f32 dotUp = mat.up.x * vx + mat.up.y * vy + mat.up.z * vz;
            f32 dotAt = mat.at.x * vx + mat.at.y * vy + mat.at.z * vz;
            mat.pos.x -= dotRight;
            mat.pos.y -= dotUp;
            mat.pos.z -= dotAt;

            CMatrix inv;
            inv.right.x = mat.right.x;
            inv.right.y = mat.up.x;
            inv.right.z = mat.at.x;
            inv.up.x = mat.right.y;
            inv.up.y = mat.up.y;
            inv.up.z = mat.at.y;
            inv.at.x = mat.right.z;
            inv.at.y = mat.up.z;
            inv.at.z = mat.at.z;
            inv.pos.x = -DotProduct(mat.right, mat.pos);
            inv.pos.y = -DotProduct(mat.up, mat.pos);
            inv.pos.z = -DotProduct(mat.at, mat.pos);
            inv.pos.pad = 1.0f;

            slot->m_vec50.x = FUN_00471e20(renderNode->m_param0);
            slot->m_vec50.y = FUN_00471e20(renderNode->m_param1);
            slot->m_vec50.z = FUN_00471e20(renderNode->m_param2);
            slot->m_vec50.pad = FUN_00471e20(renderNode->m_param3) * 1.1f;

            CVectorPad localPos = inv * slot->m_vec50;
            slot->m_vec50.x = localPos.x;
            slot->m_vec50.y = localPos.y;
            slot->m_vec50.z = localPos.z;

            if (slot->m_bSkipBackup == 0) {
                slot->m_backupMatrix = mat;
                if (slot->m_pBackupTarget != NULL) {
                    CVectorPad* dst =
                        static_cast<CVectorPad*>(slot->m_pBackupTarget);
                    dst[0].x = slot->m_backupMatrix.right.x;
                    dst[0].y = slot->m_backupMatrix.right.y;
                    dst[0].z = slot->m_backupMatrix.right.z;
                    dst[1].x = slot->m_backupMatrix.up.x;
                    dst[1].y = slot->m_backupMatrix.up.y;
                    dst[1].z = slot->m_backupMatrix.up.z;
                    dst[2].x = slot->m_backupMatrix.at.x;
                    dst[2].y = slot->m_backupMatrix.at.y;
                    dst[2].z = slot->m_backupMatrix.at.z;
                    dst[3].x = slot->m_backupMatrix.pos.x;
                    dst[3].y = slot->m_backupMatrix.pos.y;
                    dst[3].z = slot->m_backupMatrix.pos.z;
                }
            }

            // The original routine clears an unused local bit before this
            // unreachable refresh call; keep the symbol for oracle parity.
            volatile u32 unusedRefresh = 0;
            if ((unusedRefresh & 1) != 0) {
                DestroyRwMatrix(NULL);
            }
            renderNode++;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d740);
#endif

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_0023E324);

#ifdef NON_MATCHING
// Shifts the world origin to the negated centre of the active sector cell.
void WorldSectors_UpdateCellOffset(WorldSectors* ws) {
    CVector4 cellPos;
    WorldSectorCell* cell = ws->m_pCell0;
    WorldSectors_GridToWorld((f32)cell->m_field08, (f32)cell->m_field0C, &cellPos);
    CVector4 negPos(-cellPos.x, -cellPos.y, -cellPos.z);
    gWorldOriginOffset = negPos;
    FUN_0018ed28(&negPos);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023e328);
#endif

extern "C" void WorldSectors_SetTestRegister(u32 mode, u32 control, u32 alpha, s32 enableDate)
    __asm__("FUN_0023e3c0");
extern "C" void RwRenderStateSet(s32, s32) __asm__("FUN_00175198");

#ifdef NON_MATCHING
extern "C" void FUN_0023e3a0(s32 value);
extern "C" void WorldSectors_SetRenderStateFlag(s32 disable) __asm__("FUN_0023e3a0");

// Logic-verified against SLUS_215.90.
void WorldSectors_SetRenderStateFlag(s32 disable) {
    RwRenderStateSet(6, disable ^ 1);
}
#else
extern "C" void FUN_0023e3a0(s32 value) {
    RwRenderStateSet(6, value ^ 1);
}
#endif

#ifdef NON_MATCHING
// Queues a GS TEST (0x47) register write for the sector draw state.
void WorldSectors_SetTestRegister(u32 mode, u32 control, u32 alpha, s32 enableDate) {
    u32 test = 1;
    switch (mode) {
    case 1:
        test = 2;
        break;
    case 2:
        test = 8;
        break;
    case 3:
        test = 14;
        break;
    case 4:
        test = 4;
        break;
    case 5:
        test = 6;
        break;
    case 6:
        test = 12;
        break;
    case 7:
        test = 10;
        break;
    default:
        goto done;
    }
    test |= 1;
done:
    test |= (control << 3) & 0xff0;
    if (enableDate != 0) {
        test |= 0x1000;
    }
    FUN_00317c90(GsBuffer, 0x47, test | 0x50000);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023e3c0);
#endif

extern "C" void FUN_0023e470(void) {
    WorldSectors_SetTestRegister(7, 0xf0, 0xff, 1);
}

extern "C" void FUN_0023e498(void) {
    WorldSectors_SetTestRegister(7, 0x10, 0xff, 0);
}

#ifdef NON_MATCHING
extern "C" void FUN_0023e4c0(void);
extern "C" void FUN_0023e4c8(f32 val);
extern "C" void WorldSectors_NoopRenderState(void) __asm__("FUN_0023e4c0");
extern "C" void WorldSectors_SetDepthBias(f32 bias) __asm__("FUN_0023e4c8");

// Logic-verified against SLUS_215.90.
void WorldSectors_NoopRenderState(void) {
}

// Logic-verified against SLUS_215.90.
void WorldSectors_SetDepthBias(f32 bias) {
    if (bias == 0.0f) {
        FUN_002f5c80(0);
    } else {
        FUN_002f5c80(1);
        f32 offset = bias * 1e-6f;
        FUN_002f5c38(0.01f - offset, 0.99f - offset);
    }
}
#else
extern "C" void FUN_0023e4c0(void) {
}

extern "C" void FUN_0023e4c8(f32 val) {
    if (val == 0.0f) {
        FUN_002f5c80(0);
    } else {
        FUN_002f5c80(1);
        f32 off = val * 1e-6f;
        FUN_002f5c38(0.01f - off, 0.99f - off);
    }
}
#endif

__asm__(".balign 8\n");
extern "C" void WorldSectors_QueueSectorNode(WorldSectors* ws, WorldSectorNode* node, u32 range,
                                              u8 alpha, u8 mode) __asm__("FUN_0023e548");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90.
// Appends a visible sector node to the per-frame overlay draw buffer.
void WorldSectors_QueueSectorNode(WorldSectors* ws, WorldSectorNode* node, u32 range,
                                  u8 alpha, u8 mode) {
    s32 space = FUN_00476770(GsBuffer);
    if (0xe6670U - (u32)space <= 0x12bffU) {
        return;
    }

    CVectorPad pos;
    pos.x = FUN_00471e20(node->m_param0);
    pos.y = FUN_00471e20(node->m_param1);
    pos.z = FUN_00471e20(node->m_param2);
    f32 radius = FUN_00471e20(node->m_param3) * D_00487020;
    if (!TheCamera.IsSphereVisible(radius, &pos, &TheCamera.m_cameraMatrix)) {
        return;
    }

    WorldSectorOverlayPacket* entry =
        static_cast<WorldSectorOverlayPacket*>(ws->m_pOverlayWrite);
    entry->m_pSource = node;

    f32 dx = pos.x - TheCamera.m_matrix.pos.x;
    f32 dy = pos.y - TheCamera.m_matrix.pos.y;
    f32 dz = pos.z - TheCamera.m_matrix.pos.z;
    entry->m_distance = dx * dx + dy * dy + dz * dz;

    u32 packed = (range & 0xf) << 4;
    packed |= (u32)Timer2_GetLastVisibility() & 0xf;
    packed |= (u32)alpha << 8;
    packed |= (u32)mode << 16;
    entry->m_packed = packed;
    ws->m_pOverlayWrite = entry + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023e548);
#endif

extern "C" void FUN_002f6268(s32, s32, void*);

#ifdef NON_MATCHING
extern "C" void WorldSectors_SetRenderFlag40(void* value) __asm__("FUN_0023e6f8");
void WorldSectors_SetRenderFlag40(void* value) {
    FUN_002f6268(0, 0x40, value);
}
#else
extern "C" void FUN_0023e6f8(void* p) {
    FUN_002f6268(0, 0x40, p);
}
#endif

#ifdef NON_MATCHING
extern "C" void WorldSectors_SetRenderFlag10(void* value) __asm__("FUN_0023e720");
void WorldSectors_SetRenderFlag10(void* value) {
    FUN_002f6268(0, 0x10, value);
}
#else
extern "C" void FUN_0023e720(void* p) {
    FUN_002f6268(0, 0x10, p);
}
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90. Merges the split tail fragment
// func_002404C8 back into the sector draw pass.
extern "C" {
    s32 FUN_00478528(void*);
    void FUN_00478410(void*, void*);
    u16 FUN_00471e70(f32);
    void DeActivateDirectional(void) __asm__("FUN_001a6f50");
    void SetAmbientColours(void) __asm__("FUN_001a6fb0");
    void FUN_001cebe0(void*);
    void Timer2_SetShaderProgram(u8*) __asm__("FUN_002f5cd8");
    void Timer2_SetRenderMode(s32) __asm__("FUN_002f5d40");
    void Timer2_SetBackgroundColor(u32) __asm__("FUN_002f5ea0");
    extern u32 D_0048701C;
    extern s32 D_00487028;
    extern s32 D_004E5C08;
}

static inline void WsApplyRangeMode(WorldSectors* ws, s32 mode) {
    switch (mode) {
    case 0:
        ws->m_drawState = 1;
        FUN_0023e4c0();
        // fall through
    case 1: {
        f32 level = -4.0f;
        ws->m_drawLevel = level;
        FUN_0023e4c8(level);
        break;
    }
    case 2: {
        f32 level = -2.0f;
        ws->m_drawLevel = level;
        FUN_0023e4c8(level);
        break;
    }
    case 5:
        FUN_0023e3a0(1);
        ws->m_drawLevel = 2.0f;
        FUN_0023e4c8(2.0f);
        ws->m_drawState = 1;
        FUN_0023e4c0();
        break;
    case 6:
        ws->m_drawState = 1;
        FUN_0023e4c0();
        WorldSectors_SetTestRegister(7, 0x10, 0xff, 0);
        RwRenderStateSet(8, 5);
        RwRenderStateSet(9, 2);
        ws->m_drawLevel = 2.0f;
        FUN_0023e4c8(2.0f);
        FUN_0023e3a0(1);
        break;
    default:
        break;
    }
}

static inline void WsResetRangeMode(WorldSectors* ws, s32 mode) {
    switch (mode) {
    case 0:
        ws->m_drawState = 0;
        FUN_0023e4c0();
        // fall through
    case 1:
        ws->m_drawLevel = 0.0f;
        FUN_0023e4c8(ws->m_drawLevel);
        break;
    case 2:
        ws->m_drawLevel = 0.0f;
        FUN_0023e4c8(ws->m_drawLevel);
        WorldSectors_SetTestRegister(7, 0x10, 0xff, 0);
        break;
    case 5:
        FUN_0023e3a0(0);
        ws->m_drawLevel = 0.0f;
        FUN_0023e4c8(ws->m_drawLevel);
        ws->m_drawState = 0;
        FUN_0023e4c0();
        break;
    case 6:
        WorldSectors_SetTestRegister(7, 0x10, 0xff, 0);
        RwRenderStateSet(8, 5);
        RwRenderStateSet(9, 6);
        ws->m_drawState = 0;
        FUN_0023e4c0();
        ws->m_drawLevel = 0.0f;
        FUN_0023e4c8(ws->m_drawLevel);
        FUN_0023e3a0(0);
        break;
    case 7:
        WorldSectors_SetTestRegister(7, 0x10, 0xff, 0);
        break;
    default:
        break;
    }
}

static inline void WsFinishRanges(WorldSectors* ws) {
    ws->m_drawState = 0;
    FUN_0023e4c0();
    FUN_0023e3a0(0);
    ws->m_drawLevel = 0.0f;
    FUN_0023e4c8(ws->m_drawLevel);
    FUN_00317ce8(&GsState);
    GsState_SetFlags(&GsState, 0, 0);
    WorldSectors_SetTestRegister(7, 0x10, 0xff, 0);
}

static inline void WsRenderNodeVisible(void* p, WorldSectorNode* node) {
    if (0xe6670U - (u32)FUN_00476770(GsBuffer) > 0x12bffU) {
        CVectorPad pos;
        pos.x = FUN_00471e20(node->m_param0);
        pos.y = FUN_00471e20(node->m_param1);
        pos.z = FUN_00471e20(node->m_param2);
        f32 radius = FUN_00471e20(node->m_param3);
        if (TheCamera.IsSphereVisible(radius, &pos, &TheCamera.m_cameraMatrix) &&
            node != (WorldSectorNode*)D_0048701C) {
            WorldSectors_DrawSectorNode(static_cast<WorldSectors*>(p), node);
        }
    }
}

static inline void WsProcessOverlayHeads(WorldSectors* ws, void* p, s32 range) {
    s16 idx = ws->m_overlayHeads[range];
    if (range < 6) {
        while (idx >= 0) {
            OverlayEntry* entry = &ws->m_overlayEntries[idx];
            WorldSectors_DrawOverlayEntry(ws, entry);
            idx = entry->m_next;
        }
    } else {
        while (idx >= 0) {
            OverlayEntry* entry = &ws->m_overlayEntries[idx];
            if (0xe6670U - (u32)FUN_00476770(GsBuffer) > 0x12bffU) {
                u8* overlay = (u8*)ws->m_pOverlayWrite;
                *(f32*)(overlay + 0) = entry->m_distance;
                *(OverlayEntry**)(overlay + 4) = entry;
                *(u32*)(overlay + 8) = (*(u32*)(overlay + 8) & 0xffffff0fU) | 0x70U;
                overlay[9] = 0xff;
                overlay[10] = 0;
                overlay[11] = 1;
                ws->m_pOverlayWrite = overlay + 0xc;
            }
            idx = entry->m_next;
        }
    }
}

void WorldSectors_Draw(void* p, s32 pass) {
    WorldSectors* ws = static_cast<WorldSectors*>(p);

    while (FUN_00478528(gVolatileHeap) == 0) {
        FUN_002aac20(gVolatileHeap, 0);
    }

    if (pass == 0) {
        ws->m_width += 0.05f;
        if (ws->m_width >= 1.0f) {
            ws->m_width -= 1.0f;
        }
        ws->m_height += 0.05f;
        if (ws->m_height >= 1.0f) {
            ws->m_height -= 1.0f;
        }
    }

    WorldSectorCell* cell = ws->m_pCell0;
    if (cell->m_field08 <= 0) {
        return;
    }

    if (cell->m_waterOffset != -gWorldOriginOffset.z) {
        WorldSectorGroup* group0 = cell->m_groups[0];
        WorldSectorNode* node = group0->m_pNodeBounds[0];
        WorldSectorNode* end = group0->m_pNodeBounds[8];
        f32 delta = cell->m_waterOffset + gWorldOriginOffset.z;
        for (; node != end; node++) {
            node->m_matrix[14] += delta;
        }
        ws->m_pCell0->m_waterOffset = -gWorldOriginOffset.z;
    }

    s32 rangeStart = 0;
    s32 rangeEnd = 8;
    if (pass == 1) {
        rangeStart = 4;
        rangeEnd = 6;
    } else if (pass < 2) {
        if (pass == 0) {
            rangeStart = 0;
            rangeEnd = 4;
        }
    } else if (pass == 2) {
        rangeStart = 6;
    }

    CVector4 cellPos;
    WorldSectors_GridToWorld(static_cast<f32>(cell->m_field08),
                 static_cast<f32>(cell->m_field0C), &cellPos);
    f32 negCellX = -cellPos.x;
    f32 negCellY = -cellPos.y;
    f32 negCellZ = -cellPos.z;

    for (s32 range = rangeStart; range < rangeEnd; range++) {
        WorldSectorGroup* group0 = ws->m_pCell0->m_groups[0];
        WorldSectorNode* node = group0->m_pNodeBounds[range];
        WorldSectorNode* end = group0->m_pNodeBounds[range + 1];
        if (node != end && (node->m_flags & 0x7fff) < 32) {
            do {
                u32 slotIdx = node->m_flags & 0x7fff;
                WorldSectorSlot* slot = &ws->m_slots[slotIdx];
                if (slot->m_bSkipBackup != 0) {
                    CMatrix mat = slot->m_backupMatrix;
                    WorldSectorWorld* world =
                        static_cast<WorldSectorWorld*>(ws->m_pWorld);
                    f32 vx = world->m_slotOffsets[slotIdx][0];
                    f32 vy = world->m_slotOffsets[slotIdx][1];
                    f32 vz = world->m_slotOffsets[slotIdx][2];

                    f32 posX = mat.right.x * vx + mat.up.x * vy + mat.at.x * vz + mat.pos.x;
                    f32 posY = mat.right.y * vx + mat.up.y * vy + mat.at.y * vz + mat.pos.y;
                    f32 posZ = mat.right.z * vx + mat.up.z * vy + mat.at.z * vz + mat.pos.z;

                    mat.right.x *= slot->m_scaleX;
                    mat.right.y *= slot->m_scaleX;
                    mat.right.z *= slot->m_scaleX;
                    mat.up.x *= slot->m_scaleY;
                    mat.up.y *= slot->m_scaleY;
                    mat.up.z *= slot->m_scaleY;
                    mat.at.x *= slot->m_scaleZ;
                    mat.at.y *= slot->m_scaleZ;
                    mat.at.z *= slot->m_scaleZ;

                    negCellZ = negCellZ + ws->m_pCell0->m_waterOffset + gWorldOriginOffset.z;
                    posX += negCellX;
                    posY += negCellY;
                    posZ += negCellZ;

                    mat.right.pad = 0.0f;
                    mat.up.pad = 0.0f;
                    mat.at.pad = 0.0f;
                    mat.pos.x = posX;
                    mat.pos.y = posY;
                    mat.pos.z = posZ;
                    mat.pos.pad = 1.0f;
                    *reinterpret_cast<CMatrix*>(node->m_matrix) = mat;

                    f32 localX = slot->m_backupMatrix.right.x * slot->m_vec50.x +
                                 slot->m_backupMatrix.up.x * slot->m_vec50.y +
                                 slot->m_backupMatrix.at.x * slot->m_vec50.z +
                                 slot->m_backupMatrix.pos.x;
                    f32 localY = slot->m_backupMatrix.right.y * slot->m_vec50.x +
                                 slot->m_backupMatrix.up.y * slot->m_vec50.y +
                                 slot->m_backupMatrix.at.y * slot->m_vec50.z +
                                 slot->m_backupMatrix.pos.y;
                    f32 localZ = slot->m_backupMatrix.right.z * slot->m_vec50.x +
                                 slot->m_backupMatrix.up.z * slot->m_vec50.y +
                                 slot->m_backupMatrix.at.z * slot->m_vec50.z +
                                 slot->m_backupMatrix.pos.z;

                    node->m_param0 = FUN_00471e70(localX);
                    node->m_param1 = FUN_00471e70(localY);
                    node->m_param2 = FUN_00471e70(localZ);
                    node->m_param3 = FUN_00471e70(slot->m_vec50.pad);

                    volatile u32 unusedRefresh = 0;
                    if ((unusedRefresh & 1) != 0) {
                        DestroyRwMatrix(NULL);
                    }
                }
                node++;
            } while (node != end && (node->m_flags & 0x7fff) < 32);
        }
    }

    RwRenderStateSet(0xb, 1);
    RwRenderStateSet(8, 5);
    RwRenderStateSet(9, 6);
    DeActivateDirectional();
    SetAmbientColours();

    CVector4 cellPos2;
    WorldSectors_GridToWorld(static_cast<f32>(ws->m_pCell0->m_field08),
                 static_cast<f32>(ws->m_pCell0->m_field0C), &cellPos2);
    CVector4 negCellPos;
    negCellPos.x = -cellPos2.x;
    negCellPos.y = -cellPos2.y;
    negCellPos.z = -cellPos2.z;
    negCellPos.pad = 0.0f;
    FUN_001cebe0(&cellPos2);

    s32 red = static_cast<s32>(gTimeCycle->m_fCurrentAmbientRed * 255.0f);
    if (red < 0) {
        red = 0;
    } else if (red > 0xff) {
        red = 0xff;
    }
    s32 green = static_cast<s32>(gTimeCycle->m_fCurrentAmbientGreen * 255.0f);
    if (green < 0) {
        green = 0;
    } else if (green > 0xff) {
        green = 0xff;
    }
    s32 blue = static_cast<s32>(gTimeCycle->m_fCurrentAmbientBlue * 255.0f);
    if (blue < 0) {
        blue = 0;
    } else if (blue > 0xff) {
        blue = 0xff;
    }
    u32 ambientPacked = (static_cast<u32>(red) << 16) |
                        (static_cast<u32>(green) << 8) |
                        static_cast<u32>(blue);
    D_0050ABE0 = ambientPacked;
    WsRenderManager* render =
        static_cast<WsRenderManager*>(GetRenderManager());
    FUN_001cece8(render->m_pRenderState,
                 static_cast<s32>((ambientPacked >> 16) & 0xff),
                 static_cast<s32>((ambientPacked >> 8) & 0xff),
                 static_cast<s32>(ambientPacked & 0xff), 1, 1);

    u32 bgColor = static_cast<u32>(D_004E5C08);
    render = static_cast<WsRenderManager*>(GetRenderManager());
    FUN_001ced88(render->m_pRenderState,
                 static_cast<s32>((bgColor >> 16) & 0xff),
                 static_cast<s32>((bgColor >> 8) & 0xff),
                 static_cast<s32>(bgColor & 0xff));

    WorldSectors_SetRenderFlag10(reinterpret_cast<void*>(1));
    Timer2_SetRenderMode(0xd);
    Timer2_SetBackgroundColor(0x80ffffffU);
    render = static_cast<WsRenderManager*>(GetRenderManager());
    Timer2_SetShaderProgram(render->m_pBuffer);
    Timer2_SetStateMode(0);

    if (pass == 0) {
        ws->m_pOverlayWrite = ws->m_pOverlayBuffer;
    }

    WorldSectorCell* nextCell = ws->m_pCell1;
    CVector4 nextCellPos;
    WorldSectors_GridToWorld(static_cast<f32>(nextCell->m_field08),
                 static_cast<f32>(nextCell->m_field0C), &nextCellPos);
    CVector4 negNextCellPos;
    negNextCellPos.x = -nextCellPos.x;
    negNextCellPos.y = -nextCellPos.y;
    negNextCellPos.z = -nextCellPos.z;
    negNextCellPos.pad = 0.0f;

    ws->m_pCell0->m_field04 = 3;
    ws->m_pQuad0->m_field04 = 3;

    if (ws->m_264 < 1 || ws->m_pCell1->m_field08 < 1) {
        FUN_002411c0(p);
        WorldSectorNode* node = ws->m_pCell0->m_groups[0]->m_pNodeBounds[rangeStart];
        for (s32 range = rangeStart; range < rangeEnd; range++) {
            bool less6 = (range < 6);
            bool less8 = (range < 8);
            if (less6) {
                WorldSectors_SetTestRegister(7, 0x10, 0xff, 0);
                if (less8) {
                    WsApplyRangeMode(ws, range);
                }
            }
            WorldSectorNode* rangeEndNode = ws->m_pCell0->m_groups[0]->m_pNodeBounds[range + 1];
            if (less6) {
                for (; node != rangeEndNode; node++) {
                    if ((node->m_flags & 0x8000) == 0) {
                        WsRenderNodeVisible(p, node);
                    }
                }
            } else {
                for (; node != rangeEndNode; node++) {
                    if ((node->m_flags & 0x8000) == 0) {
                        WorldSectors_QueueSectorNode(ws, node, range, 0xff, 0);
                    }
                }
            }
            WsProcessOverlayHeads(ws, p, range);
            if (less8) {
                WsResetRangeMode(ws, range);
            }
        }
        WsFinishRanges(ws);
    } else {
        ws->m_pCell1->m_field04 = 3;
        if (ws->m_pQuad1->m_field00 != 0) {
            ws->m_pQuad1->m_field04 = 3;
        }

        f32 fade = static_cast<f32>(ws->m_264);
        if (ws->m_264 >= 0xff) {
            s32 tmp = 0x200 - ws->m_264;
            fade = 0xff;
            if (tmp < 0x100) {
                fade = static_cast<f32>(tmp);
            }
        }

        for (s32 range = rangeStart; range < rangeEnd; range++) {
            bool less6 = (range < 6);
            bool less8 = (range < 8);
            if (less6) {
                WorldSectors_SetTestRegister(7, 0x10, 0xff, 0);
                if (less8) {
                    WsApplyRangeMode(ws, range);
                }
            }

            WorldSectorNode* a = ws->m_pCell1->m_groups[0]->m_pNodeBounds[range];
            WorldSectorNode* aEnd = ws->m_pCell1->m_groups[0]->m_pNodeBounds[range + 1];
            WorldSectorNode* b = ws->m_pCell0->m_groups[0]->m_pNodeBounds[range];
            WorldSectorNode* bEnd = ws->m_pCell0->m_groups[0]->m_pNodeBounds[range + 1];

            if (ws->m_264 < 0xff) {
                while (a != aEnd || b != bEnd) {
                    if (less6) {
                        while (b != bEnd && (a == aEnd ||
                               (b->m_flags & 0x7fff) < (a->m_flags & 0x7fff))) {
                            if ((b->m_flags & 0x8000) == 0) {
                                WsRenderNodeVisible(p, b);
                            }
                            b++;
                        }
                        while (a != aEnd && (b == bEnd ||
                               (a->m_flags & 0x7fff) < (b->m_flags & 0x7fff))) {
                            if ((a->m_flags & 0x8000) == 0) {
                                WorldSectors_QueueSectorNode(ws, a, range, static_cast<u8>(fade), 1);
                            }
                            a++;
                        }
                        while (a != aEnd && b != bEnd &&
                               (a->m_flags & 0x7fff) == (b->m_flags & 0x7fff)) {
                            if ((b->m_flags & 0x8000) == 0) {
                                WsRenderNodeVisible(p, b);
                            } else if ((a->m_flags & 0x8000) == 0) {
                                WorldSectors_QueueSectorNode(ws, b, range, static_cast<u8>(fade), 0);
                            }
                            a++;
                            b++;
                        }
                    } else {
                        while (b != bEnd && (a == aEnd ||
                               (b->m_flags & 0x7fff) < (a->m_flags & 0x7fff))) {
                            if ((b->m_flags & 0x8000) == 0) {
                                WorldSectors_QueueSectorNode(ws, b, range, 0xff, 0);
                            }
                            b++;
                        }
                        while (a != aEnd && (b == bEnd ||
                               (a->m_flags & 0x7fff) < (b->m_flags & 0x7fff))) {
                            if ((a->m_flags & 0x8000) == 0) {
                                WorldSectors_QueueSectorNode(ws, a, range, static_cast<u8>(fade), 1);
                            }
                            a++;
                        }
                        while (a != aEnd && b != bEnd &&
                               (a->m_flags & 0x7fff) == (b->m_flags & 0x7fff)) {
                            if ((b->m_flags & 0x8000) == 0) {
                                WorldSectors_QueueSectorNode(ws, b, range, 0xff, 0);
                            } else if ((a->m_flags & 0x8000) == 0) {
                                WorldSectors_QueueSectorNode(ws, b, range, static_cast<u8>(fade), 0);
                            }
                            a++;
                            b++;
                        }
                    }
                }
            } else {
                gWorldOriginOffset = negNextCellPos;
                FUN_0018ed28(&negNextCellPos);
                gWorldOriginOffset = negNextCellPos;

                while (a != aEnd || b != bEnd) {
                    while (b != bEnd && (a == aEnd ||
                           (b->m_flags & 0x7fff) < (a->m_flags & 0x7fff))) {
                        if ((b->m_flags & 0x8000) == 0) {
                            WorldSectors_QueueSectorNode(ws, b, range, static_cast<u8>(fade), 0);
                        }
                        b++;
                    }
                    if (less6) {
                        while (a != aEnd && (b == bEnd ||
                               (a->m_flags & 0x7fff) < (b->m_flags & 0x7fff))) {
                            if ((a->m_flags & 0x8000) == 0) {
                                WsRenderNodeVisible(p, a);
                            }
                            a++;
                        }
                        while (a != aEnd && b != bEnd &&
                               (a->m_flags & 0x7fff) == (b->m_flags & 0x7fff)) {
                            if ((a->m_flags & 0x8000) == 0) {
                                WsRenderNodeVisible(p, a);
                            } else if ((b->m_flags & 0x8000) == 0) {
                                WorldSectors_QueueSectorNode(ws, b, range, static_cast<u8>(fade), 0);
                            }
                            a++;
                            b++;
                        }
                    } else {
                        while (a != aEnd && (b == bEnd ||
                               (a->m_flags & 0x7fff) < (b->m_flags & 0x7fff))) {
                            if ((a->m_flags & 0x8000) == 0) {
                                WorldSectors_QueueSectorNode(ws, a, range, 0xff, 1);
                            }
                            a++;
                        }
                        while (a != aEnd && b != bEnd &&
                               (a->m_flags & 0x7fff) == (b->m_flags & 0x7fff)) {
                            if ((a->m_flags & 0x8000) == 0) {
                                WorldSectors_QueueSectorNode(ws, b, range, 0xff, 0);
                            } else if ((b->m_flags & 0x8000) == 0) {
                                WorldSectors_QueueSectorNode(ws, b, range, static_cast<u8>(fade), 0);
                            }
                            a++;
                            b++;
                        }
                    }
                }
                FUN_0018ed28(&negCellPos);
                gWorldOriginOffset = negCellPos;
            }

            WsProcessOverlayHeads(ws, p, range);
            if (less8) {
                WsResetRangeMode(ws, range);
            }
        }
        WsFinishRanges(ws);
    }

    if (pass == 2) {
        WorldSectorOverlayPacket* overlayBegin =
            static_cast<WorldSectorOverlayPacket*>(ws->m_pOverlayBuffer);
        WorldSectorOverlayPacket* overlayEnd =
            static_cast<WorldSectorOverlayPacket*>(ws->m_pOverlayWrite);
        s32 entryCount = static_cast<s32>(overlayEnd - overlayBegin);
        if (D_00487028 <= entryCount) {
            D_00487028 = entryCount;
        }
        FUN_00478410(ws->m_pOverlayBuffer, ws->m_pOverlayWrite);

        WorldSectorOverlayPacket* entry = overlayBegin;
        if (entry != overlayEnd) {
            u8 prevSource = 0;
            u8 prevAlpha = 0xff;
            s32 prevRange = -1;
            s32 clampAlpha = 0xf0;
            do {
                u8 source = entry->m_fields.m_source;
                u8 alpha;
                if (source == prevSource) {
                    alpha = entry->m_fields.m_alpha;
                } else {
                    if (source == 0) {
                        FUN_0018ed28(&negCellPos);
                        gWorldOriginOffset = negCellPos;
                    } else {
                        FUN_0018ed28(&negNextCellPos);
                        gWorldOriginOffset = negNextCellPos;
                    }
                    alpha = entry->m_fields.m_alpha;
                    prevSource = source;
                }
                if (alpha != prevAlpha) {
                    prevAlpha = alpha;
                    render = static_cast<WsRenderManager*>(GetRenderManager());
                    FUN_001cedf8(render->m_pRenderState, static_cast<s32>(prevAlpha));
                    s32 tmp = static_cast<s32>(prevAlpha) - 0x10;
                    s32 clamped = 0;
                    if (tmp >= 0) {
                        clamped = tmp;
                        if (clamped > 0xf0) {
                            clamped = 0xf0;
                        }
                    }
                    clampAlpha = clamped;
                }

                s32 newRange = static_cast<s32>(entry->m_fields.m_rangeTime >> 4);
                if (newRange != prevRange) {
                    if (prevRange >= 0 && prevRange < 8) {
                        WsResetRangeMode(ws, prevRange);
                    }
                    WorldSectors_SetTestRegister(7, 0x10, 0xff, 0);
                    prevRange = newRange;
                    WsApplyRangeMode(ws, newRange);
                    if (newRange == 7) {
                        WorldSectors_SetTestRegister(
                            7, static_cast<u32>(clampAlpha), 0xff, 1);
                    }
                }

                if (entry->m_fields.m_kind == 0) {
                    WorldSectors_DrawSectorNode(static_cast<WorldSectors*>(p),
                                                static_cast<WorldSectorNode*>(entry->m_pSource));
                } else {
                    WorldSectors_DrawOverlayEntry(
                        ws, static_cast<OverlayEntry*>(entry->m_pSource));
                }
                entry++;
            } while (entry != overlayEnd);
        }
    }

    WorldSectors_SetTestRegister(6, 0x10, 0xff, 0);
    FUN_0023e3a0(0);
    ws->m_drawLevel = 0.0f;
    FUN_0023e4c8(ws->m_drawLevel);
    FUN_0018ed28(&negCellPos);
    gWorldOriginOffset = negCellPos;
    if (D_00487024 == 0) {
        render = static_cast<WsRenderManager*>(GetRenderManager());
        FUN_001cece8(render->m_pRenderState, 0xff, 0xff, 0xff, 0, 0);
    } else {
        render = static_cast<WsRenderManager*>(GetRenderManager());
        FUN_001cece8(render->m_pRenderState, 0x80, 0x80, 0x80, 0, 0);
    }
    render = static_cast<WsRenderManager*>(GetRenderManager());
    FUN_001cedf8(render->m_pRenderState, 0xff);
    render = static_cast<WsRenderManager*>(GetRenderManager());
    FUN_001ced88(render->m_pRenderState, 0, 0, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023e748);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (tail fragment of FUN_0023e748).
// Processes one overlay entry and performs the final draw-state cleanup
// when the entry cursor reaches the end of the list.
// Processes one overlay entry and performs the final draw-state cleanup
// when the entry cursor reaches the end of the list.
void WorldSectors_DrawOverlayPacket(void* p, WorldSectorOverlayPacket* entry,
                                    u32 alpha, CVector4* pos, s32 prevMode) {
    WorldSectors* ws = static_cast<WorldSectors*>(p);

    if (prevMode == 6) {
        WorldSectors_SetTestRegister(7, 0x10, 0xff, 0);
        RwRenderStateSet(8, 5);
        RwRenderStateSet(9, 6);
        ws->m_drawState = 0;
        FUN_0023e4c0();
        ws->m_drawLevel = 0.0f;
        FUN_0023e4c8(ws->m_drawLevel);
        FUN_0023e3a0(0);
    } else if (prevMode == 7) {
        WorldSectors_SetTestRegister(7, 0x10, 0xff, 0);
    }

    u8 mode = entry->m_fields.m_rangeTime >> 4;
    WorldSectors_SetTestRegister(7, 0x10, 0xff, 0);

    bool commonDraw = true;
    f32 drawLevel = 0.0f;
    switch (mode) {
    case 0:
        FUN_0023e4c0();
        ws->m_drawState = 1;
        drawLevel = -4.0f;
        break;
    case 1:
        drawLevel = -4.0f;
        break;
    case 2:
        drawLevel = -2.0f;
        break;
    case 5:
        FUN_0023e3a0(1);
        ws->m_drawLevel = 2.0f;
        FUN_0023e4c8(2.0f);
        ws->m_drawState = 1;
        FUN_0023e4c0();
        commonDraw = false;
        break;
    case 6:
        ws->m_drawState = 1;
        FUN_0023e4c0();
        WorldSectors_SetTestRegister(7, 0x10, 0xff, 0);
        RwRenderStateSet(8, 5);
        RwRenderStateSet(9, 2);
        ws->m_drawLevel = 2.0f;
        FUN_0023e4c8(2.0f);
        FUN_0023e3a0(1);
        commonDraw = false;
        break;
    default:
        commonDraw = false;
        break;
    }

    if (commonDraw) {
        ws->m_drawLevel = drawLevel;
        FUN_0023e4c8(drawLevel);
    }
    if (mode == 7) {
        WorldSectors_SetTestRegister(7, alpha, 0xff, 1);
    }

    if (entry->m_fields.m_kind == 0) {
        WorldSectors_DrawSectorNode(static_cast<WorldSectors*>(p),
                                                static_cast<WorldSectorNode*>(entry->m_pSource));
    } else {
        WorldSectors_DrawOverlayEntry(
            ws, static_cast<OverlayEntry*>(entry->m_pSource));
    }

    WorldSectorOverlayPacket* next = entry + 1;
    if (next != static_cast<WorldSectorOverlayPacket*>(ws->m_pOverlayWrite)) {
        return;
    }

    WorldSectors_SetTestRegister(6, 0x10, 0xff, 0);
    FUN_0023e3a0(0);
    ws->m_drawLevel = 0.0f;
    FUN_0023e4c8(0.0f);
    FUN_0018ed28(pos);
    gWorldOriginOffset.x = pos->x;
    gWorldOriginOffset.y = pos->y;
    gWorldOriginOffset.z = pos->z;
    gWorldOriginOffset.pad = pos->pad;
    if (D_00487024 == 0) {
        WsRenderManager* render = static_cast<WsRenderManager*>(GetRenderManager());
        FUN_001cece8(render->m_pRenderState, 0xff, 0xff, 0xff, 0, 0);
    } else {
        WsRenderManager* render = static_cast<WsRenderManager*>(GetRenderManager());
        FUN_001cece8(render->m_pRenderState, 0x80, 0x80, 0x80, 0, 0);
    }
    WsRenderManager* render = static_cast<WsRenderManager*>(GetRenderManager());
    FUN_001cedf8(render->m_pRenderState, 0xff);
    render = static_cast<WsRenderManager*>(GetRenderManager());
    FUN_001ced88(render->m_pRenderState, 0, 0, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", func_002404C8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90.
// Updates the sector-quad state for a model whose flags select an offset quad.
void WorldSectors_UpdateSectorQuadState(f32 width, f32 height, f32 drawWidth,
                                        f32 drawHeight, WorldSectorModelData* model,
                                        s32* curState, s32* outFlag, s32* outClose) {
    u32 flags = model->m_flags;
    s32 newState = ((flags & 0x0c000000u) != 0 || ((flags >> 22) & 0xc) != 0) ? 1 : 0;
    s32 oldState = *curState;
    if (newState == oldState) {
        return;
    }

    if (newState == 0) {
        WorldSectors_DrawSectorQuad(drawWidth, drawHeight);
        *curState = 0;
    } else {
        u32 vertical = (flags >> 26) & 3;
        u32 horizontal = (flags >> 24) & 3;
        f32 offsetX = 0.0f;
        if (horizontal == 1) {
            offsetX = width;
        } else if (horizontal == 2) {
            offsetX = static_cast<f32>(static_cast<s32>(width + width)) * 0.25f;
        }
        f32 offsetY = 0.0f;
        if (vertical == 1) {
            offsetY = height;
        } else if (vertical == 2) {
            offsetY = static_cast<f32>(static_cast<s32>(height + height)) * 0.25f;
        }

        if (horizontal == 3 || vertical == 3) {
            WorldSectors_DrawSectorQuad(drawWidth, drawHeight);
        } else {
            u8 matrix[48];
            CMatrix_ResetOrientation(matrix);
            Set2DScaleTranslate(drawWidth, offsetX, drawHeight, offsetY, matrix);
            Timer2_SetTextureMatrix(matrix);
            *outFlag = 1;
            CMatrix_DeletingDtor(matrix, 2);
        }

        s32 level = static_cast<s32>(gTimeCycle->m_fCurrentSpriteBrightness * 255.0f);
        u32 color = 0;
        if (level >= 0) {
            color = static_cast<u32>(level);
            if (level > 0xff) {
                color = 0xff;
            }
        }
        WsRenderManager* render = static_cast<WsRenderManager*>(GetRenderManager());
        color &= 0xff;
        FUN_001cece8(render->m_pRenderState,
                     static_cast<s32>(color), static_cast<s32>(color), static_cast<s32>(color),
                     1, 1);
        *outClose = 1;
        *curState = newState;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002407b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90.
// Draws one sector, caching per-model material setup blocks and restoring
// the ambient colour when a quad state was opened.
s32 WorldSectors_DrawSector(void* p, void* sectorPtr, s32 pass) {
    GsBuffer00520F90* gs = reinterpret_cast<GsBuffer00520F90*>(GsBuffer);
    s32 space = FUN_00476770(gs);
    if (static_cast<u32>(0xe6670 - static_cast<u32>(space)) <= 0x12bffU) {
        return 1;
    }

    WorldSectors* ws = static_cast<WorldSectors*>(p);
    SectorHeader* sector = static_cast<SectorHeader*>(sectorPtr);
    SectorDrawEntry* entry = reinterpret_cast<SectorDrawEntry*>(sector + 1);
    u8* extraData = reinterpret_cast<u8*>(entry) + sector->m_extraOffset;
    SectorDrawEntry* end = entry + sector->m_nEntries;

    s32 state = -1;
    s32 flag = 0;
    s32 close = 0;

    while (entry != end) {
        if (pass != 0) {
            CVector4 box[2];
            const f32 kScale = 0.000030517578125f; // 1/32768
            box[0].x = static_cast<f32>(entry->m_minX);
            box[0].y = static_cast<f32>(entry->m_minY);
            box[0].z = static_cast<f32>(entry->m_minZ);
            box[1].x = static_cast<f32>(entry->m_maxX);
            box[1].y = static_cast<f32>(entry->m_maxY);
            box[1].z = static_cast<f32>(entry->m_maxZ);
            FUN_0039cda0(kScale, &box[0]);
            FUN_0039cda0(kScale, &box[1]);
            box[0].pad = 1.0f;
            box[1].pad = 1.0f;
            s32 visible = Timer2_TestBoxVisibility(box, 1);
            if (visible == 0) {
                extraData += entry->m_flags >> 1;
                entry++;
                continue;
            }
            Timer2_SetStateMode(visible == 2 ? 1 : 0);
        }

        if (entry->m_modelIndex == 0xffff) {
            FUN_00408f30(1.0f, NULL);
        } else {
            WorldSectorWorld* world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
            WorldModelEntry* modelEntry = &world->m_pEntries[entry->m_modelIndex];
            WorldSectorModelData* model =
                reinterpret_cast<WorldSectorModelData*>(modelEntry->m_pModel);
            if (model == NULL) {
                FUN_00408f30(1.0f, NULL);
            } else {
                FUN_00317f10(&GsState, entry->m_lightA);
                if (modelEntry->m_pCachedBlock == NULL) {
                    Timer2_SetRenderState(0x80);
                    Timer2_ResetCounters();
                    FUN_00317ce8(&GsState);
                    u32 modelFlags = model->m_flags2;
                    GsState_SetFlags(&GsState, (modelFlags >> 18) & 1, (modelFlags >> 19) & 1);
                    f32 w = FUN_00471e20(entry->m_width);
                    f32 h = FUN_00471e20(entry->m_height);
                    if ((model->m_flags & 0x0f000000) == 0) {
                        WorldSectors_DrawSectorQuad(w + w, h + h);
                    } else {
                        WorldSectors_UpdateSectorQuadState(ws->m_width, ws->m_height,
                                                           w + w, h + h, model,
                                                           &state, &flag, &close);
                    }
                    u32 before = gs->unk18;
                    FUN_00408f30(1.0f, model);
                    FUN_002f7b30();
                    u32 after = gs->unk18;
                    u32 allocSize = (after - before) + 0x10;
                    if (static_cast<u32>(D_00487010) < allocSize &&
                        allocSize < CSimpleAllocator_GetLargestFreeBlock(D_006F3DB8)) {
                        GsTagPacket* endTag = reinterpret_cast<GsTagPacket*>(after);
                        endTag->m_tag = 0x60000000;
                        endTag->m_data0 = 0;
                        endTag->m_data1 = 0;
                        endTag->m_data2 = 0;
                        void* block = HeapAlloc(D_006F3DB8, static_cast<s32>(allocSize));
                        modelEntry->m_pCachedBlock = block;
                        void* heap = GetMainHeap();
                        s32 used = FUN_002bb8f0(heap, block);
                        ws->m_cachedBytes += used;
                        MemCpy(block, reinterpret_cast<void*>(before),
                                     static_cast<s32>(allocSize));
                    }
                } else {
                    FUN_00317ce8(&GsState);
                    u32 modelFlags = model->m_flags2;
                    GsState_SetFlags(&GsState, (modelFlags >> 18) & 1, (modelFlags >> 19) & 1);
                    f32 w = FUN_00471e20(entry->m_width);
                    f32 h = FUN_00471e20(entry->m_height);
                    if ((model->m_flags & 0x0f000000) == 0) {
                        WorldSectors_DrawSectorQuad(w + w, h + h);
                    } else {
                        WorldSectors_UpdateSectorQuadState(ws->m_width, ws->m_height,
                                                           w + w, h + h, model,
                                                           &state, &flag, &close);
                    }
                    u32 pkt = gs->unk18;
                    GsTagPacket* refTag = reinterpret_cast<GsTagPacket*>(pkt);
                    refTag->m_tag = 0x50000000;
                    refTag->m_data0 = reinterpret_cast<u32>(modelEntry->m_pCachedBlock);
                    refTag->m_data1 = 0;
                    refTag->m_data2 = 0;
                    gs->unk18 = pkt + 0x10;
                    FUN_002f73c0(0x80);
                    FUN_0047a850(0, (model->m_flags2 >> 20) & 0xf);
                }
            }
        }

        u32 flags = entry->m_flags;
        if (flags & 1) {
            FUN_0023e4c8(ws->m_drawLevel + 2.0f);
            ws->m_drawState = 1;
            ((void (*)(s32))FUN_0023e4c0)(1);
        }
        Timer2_SubmitWorldGeometry(extraData, entry->m_flags >> 5);
        if (entry->m_flags & 1) {
            FUN_0023e4c8(ws->m_drawLevel);
            ws->m_drawState = 0;
            ((void (*)(s32))FUN_0023e4c0)(0);
        }
        extraData += entry->m_flags >> 1;
        entry++;
    }

    if (pass != 0) {
        Timer2_SetStateMode(0);
    }
    if (close != 0) {
        u32 color = D_0050ABE0;
        u32 r = color & 0xff;
        u32 g = (color >> 8) & 0xff;
        u32 b = (color >> 16) & 0xff;
        WsRenderManager* render = static_cast<WsRenderManager*>(GetRenderManager());
        FUN_001cece8(render->m_pRenderState,
                     static_cast<s32>(b), static_cast<s32>(g), static_cast<s32>(r), 1, 1);
    }
    return (flag != 0 || close != 0) ? 1 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002409c8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90.
void WorldSectors_DrawSectorNode(WorldSectors* ws, WorldSectorNode* node) {
    s32 space = FUN_00476770(GsBuffer);
    if (0xe6670U - (u32)space <= 0x12bffU) {
        return;
    }
    if (node == NULL) {
        return;
    }
    u16 sectorIndex = node->m_worldIndex;
    if (sectorIndex == 0) {
        return;
    }

    WorldSectorWorld* world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
    WorldModelEntry* modelEntry = &world->m_pEntries[sectorIndex];
    u8* modelPtr = modelEntry->m_pModel;
    if (modelPtr == NULL) {
        return;
    }

    Timer2_FlushTexGsRegs();
    void* matrixPtr = node->m_pMatrix != NULL
        ? static_cast<void*>(node->m_pMatrix)
        : static_cast<void*>(node->m_matrix);
    Timer2_SetInstanceMatrixRef(matrixPtr);

    f32 box[8];
    box[0] = -1.0f;
    box[1] = -1.0f;
    box[2] = -1.0f;
    box[3] = 1.0f;
    box[4] = 1.0f;
    box[5] = 1.0f;
    box[6] = 1.0f;
    box[7] = 1.0f;
    s32 visible = Timer2_TestBoxVisibility(box, 1);
    if (visible == 0) {
        return;
    }
    if (visible == 2) {
        WorldSectors_DrawSector(ws, modelPtr, 1);
        return;
    }
    if (CDraw_ms_fFOV < 60.0f) {
        WorldSectors_DrawSector(ws, modelPtr, 0);
        return;
    }

    GsBuffer00520F90* gs = reinterpret_cast<GsBuffer00520F90*>(GsBuffer);
    u32 cached = 1;
    if (modelEntry->m_pCachedBlock == NULL) {
        FUN_00317ce8(&GsState);
        Timer2_SetRenderState(0xa0);
        Timer2_ResetCounters();

        u32 before = gs->unk18;
        s32 drawn = WorldSectors_DrawSector(ws, modelPtr, 0);
        u32 after = gs->unk18;
        cached = static_cast<u32>(drawn) ^ 1;
        if (cached != 0) {
            u32 range = after - before;
            s32 allocSize = static_cast<s32>(range) + 0x10;
            if (D_00487010 < allocSize && static_cast<u32>(allocSize) < CSimpleAllocator_GetLargestFreeBlock(&D_006F3DB8)) {
                GsTagPacket* tail = reinterpret_cast<GsTagPacket*>(after);
                tail->m_tag = 0x60000000u;
                tail->m_data0 = 0;
                tail->m_data1 = 0;
                tail->m_data2 = 0;

                void* block = HeapAlloc(&D_006F3DB8, allocSize);
                modelEntry->m_pCachedBlock = block;
                void* heap = GetMainHeap();
                s32 used = FUN_002bb8f0(heap, block);
                ws->m_cachedBytes += used;
                MemCpy(block, reinterpret_cast<void*>(before), allocSize);

                s32 roundedSize = allocSize >= 0 ? allocSize : static_cast<s32>(range + 0x1f);
                s32 delta = 1 - (roundedSize >> 4);
                u32 freeSpace = GsBuffer_GetFreeSpace(GsBuffer);
                if (static_cast<u32>(delta * 16) <= freeSpace) {
                    gs->unk18 += static_cast<u32>(delta * 16);
                }
            } else {
                cached = 0;
            }
        }
    }

    if (cached != 0) {
        FUN_002f7d58(modelEntry->m_pCachedBlock);
    } else {
        WorldSectors_DrawSector(ws, modelPtr, 0);
    }

    FUN_00317ce8(&GsState);
    Timer2_SetRenderState(0xa0);
    Timer2_ResetCounters();
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00240ed8);
#endif

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_002411B8);

#ifdef NON_MATCHING
extern "C" void WorldSectors_NoOp(void* worldSectors) __asm__("FUN_002411c0");
void WorldSectors_NoOp(void* worldSectors) {
}
#else
extern "C" void FUN_002411c0(void* p) {
}
#endif

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_002411C8);

#ifdef NON_MATCHING
void WorldSectors_UpdateRequest(WorldSectors* ws, s32 wait) {
    if (wait == 0) {
        if ((ws->m_270 & 3) != 0) {
            ws->m_270 = 0;
        }
    } else if (ws->m_27c == 0) {
        ws->m_270 = 0;
    } else {
        do {
            UpdateLoadingScreenFrame();
            DelayThread(1000);
        } while (CdStreamGetStatus(4) != 0);
        if (ws->m_26c == 0) {
            if (pWorldLevel == NULL) {
                CWorldLevel_Alloc();
            }
            WorldSectors_OnLoadComplete(static_cast<WorldSectors*>(pWorldLevel), ws->m_27c);
            ws->m_270 = 0;
        } else {
            ws->m_270 = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002411d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void WorldSectors_OnLoadComplete(WorldSectors* ws, s32 handle) {
    s32 status = -1;
    FileReleaseRequest(handle, &status);
    if (ws->m_27c != handle) {
        return;
    }
    if (FUN_002419f8(ws)) {
        return;
    }
    s32 mode = ws->m_requestMode;
    s32 count;
    ws->m_27c = 0;
    s32 requiredSize = ws->m_requestSize;
    if (mode == 1) {
        WorldSectorRequestDesc* desc = static_cast<WorldSectorRequestDesc*>(ws->m_pRequestDesc);
        if (desc->m_tag == 0x746578) {
            requiredSize -= 0x20;
        }
    }
    if (status < requiredSize) {
        goto setFlag2;
    }
    if (mode == 1) {
        WorldSectorCell* queue = ws->m_pCell2;
        s32 requestCount = queue->m_field1C;
        if (requestCount == 0) {
            return;
        }
        WorldSectorRequestDesc* desc = static_cast<WorldSectorRequestDesc*>(ws->m_pRequestDesc);
        u32 entry = reinterpret_cast<u32*>(queue->m_groups)[requestCount - 1];
        struct {
            u32 desc0;
            u32 desc1;
            u32 entry;
        } args;
        args.desc0 = desc->m_tag;
        args.desc1 = static_cast<u32>(desc->m_field04);
        args.entry = entry;
        RelocateResourceChunk(&args, reinterpret_cast<s32>(desc), static_cast<s32>(entry));
        if (args.entry == 0) {
            goto setFlag2;
        }
        queue = ws->m_pCell2;
        if (queue->m_field1C == mode) {
            WorldSectors_QueueCellEvents(ws);
        }
    } else if (mode == 2) {
        WorldSectors_LoadArea(ws, ws->m_pQuad2->m_pData);
    }
    ws->m_requestMode = 0;
    ws->m_pRequestDesc = NULL;
    count = ws->m_nPendingCount;
    if (count == 0) {
        FUN_002419e8(ws);
        return;
    }
    count--;
    ws->m_nPendingCount = count;
    WorldSectors_DispatchPendingEvent(ws, &ws->m_pendingEvents[count]);
    if (ws->m_27c != 0) {
        return;
    }
setFlag2:
    FUN_002419d8(ws);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241278);
#endif

extern "C" void FUN_002413f8(s32 val) {
    if (pWorldLevel == NULL) {
        CWorldLevel_Alloc();
    }
    WorldSectors_OnLoadComplete(static_cast<WorldSectors*>(pWorldLevel), val);
}

extern "C" void FUN_00241440(s32 val) {
    if (pWorldLevel == NULL) {
        CWorldLevel_Alloc();
    }
    WorldSectors_OnLoadComplete(static_cast<WorldSectors*>(pWorldLevel), val);
}

#ifdef NON_MATCHING
void WorldSectors_DispatchPendingEvent(WorldSectors* ws, WorldSectorPendingEvent* event) {
    if (event != NULL) {
        switch (event->m_type) {
        case 1:
            WorldSectors_RequestCellLoad(ws, reinterpret_cast<WorldSectorRequestDesc*>(event->m_data));
            break;
        case 2:
            WorldSectors_RequestAreaLoad(ws, reinterpret_cast<WorldSectorRequestDesc*>(event->m_data));
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241488);
#endif

#ifdef NON_MATCHING
void WorldSectors_RequestAreaLoad(WorldSectors* ws, WorldSectorRequestDesc* desc) {
    if (desc == NULL) {
        return;
    }
    if (ws->m_26c != 0) {
        return;
    }
    FUN_002419c8();
    if (ws->m_27c != 0) {
        WorldSectors_UpdateRequest(ws, 1);
    }
    ws->m_pRequestDesc = desc;
    ws->m_requestMode = 2;
    s32 version = desc->m_field04;
    ws->m_requestVersion = version;
    s32 size = desc->m_size;
    ws->m_requestSize = size;
    FileSeek(ws->m_278, version, 0);
    WorldSectorQuad* area = ws->m_pQuad2;
    s32 handle = CFileMgr_RequestRead(ws->m_278, reinterpret_cast<s32>(area->m_pData), size,
                              500, FUN_002413f8, 0);
    ws->m_27c = handle;
    CFileMgr_SetReadRequestName(handle, reinterpret_cast<const char*>(D_004ADC80));
    FUN_002419d0();
    ws->m_270 = 4;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002414e8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90.
s32 WorldSectors_LoadCell(WorldSectors* ws, s32 x, s32 y) {
    if (WorldSectors_IsCellLoaded(ws, x, y) != 0) {
        return 1;
    }
    void* menuMgr = CMenuManager_GetInstance();
    CMenuManager_UnloadTextures(menuMgr, 0);

    s32 areaY = y / 3;
    s32 areaX = x / 3;
    WorldSectors_BeginCellLoad(ws, areaX, areaY);
    if (!WorldSectors_IsIdle(ws)) {
        return 1;
    }

    WorldSectorQuad* quad = ws->m_pQuad2;
    bool sameArea = quad->m_field08 == areaX && quad->m_field0C == areaY;
    if (sameArea) {
        WorldSectorQuad* prevQuad = ws->m_pQuad1;
        if (prevQuad->m_field00 != 0) {
            return 0;
        }
        ws->m_pQuad1 = quad;
        ws->m_pQuad2 = prevQuad;
    }

    WorldSectorCell* cell = ws->m_pCell2;
    if (cell->m_pData == NULL) {
        WorldSectorQuad* curQuad = ws->m_pQuad2;
        if (curQuad->m_field04 != 0) {
            return 0;
        }
        curQuad->m_field00 = 0;
        curQuad->m_field08 = -1;
        cell = ws->m_pCell2;
        cell->m_field08 = -1;
        cell->m_field00 = 0;
        void* tmpData = curQuad->m_pData;
        curQuad->m_pData = cell->m_pData;
        cell->m_pData = tmpData;
        cell = ws->m_pCell2;
    }

    if (cell->m_field04 != 0) {
        return 0;
    }

    ws->m_nPendingCount = 0;
    ws->m_requestCursor = reinterpret_cast<u32>(cell->m_pData);
    cell->m_field1C = 0;
    ws->m_pCell2->m_waterOffset = 0.0f;
    ws->m_pCell2->m_field18 = 1;

    WorldSectorEventDef* selected = static_cast<WorldSectorEventDef*>(ws->m_pOverride);
    if (selected == NULL) {
        ws->m_pCell2->m_field08 = x;
        ws->m_pCell2->m_field0C = y;

        WorldSectorRequestDesc* desc = NULL;
        if ((u32)y < 0x24) {
            WorldSectorWorld* world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
            WorldSectorRowRange* row = world->GetRowRange(y);
            s32 dx = x - row->m_minColumn;
            if (dx >= 0) {
                u32 addr = static_cast<u32>(row->m_base) + static_cast<u32>(dx) * 0x20;
                if (addr < row->m_limit) {
                    desc = reinterpret_cast<WorldSectorRequestDesc*>(addr);
                }
            }
        }
        WorldSectors_RequestCellLoad(ws, desc);
        return 1;
    }

    ws->m_pCell2->m_field08 = selected->m_column;
    ws->m_pCell2->m_field0C = selected->m_row;
    WorldSectorWorld* world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
    u32 addr = static_cast<u32>(world->GetRowRange(0)->m_base) +
               static_cast<u32>(selected->m_requestIndex) * 0x20;
    WorldSectors_RequestCellLoad(ws, reinterpret_cast<WorldSectorRequestDesc*>(addr));
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002415b0);
#endif

#ifdef NON_MATCHING
void WorldSectors_RequestCellLoad(WorldSectors* ws, WorldSectorRequestDesc* desc) {
    if (desc == NULL) {
        WorldSectorCell* queue = ws->m_pCell2;
        queue->m_field08 = -1;
        queue->m_field00 = 0;
        return;
    }
    if (ws->m_26c != 0) {
        return;
    }
    if (ws->m_27c != 0) {
        WorldSectors_UpdateRequest(ws, 1);
    }
    FUN_002419c8();
    ws->m_pRequestDesc = desc;
    ws->m_requestMode = 1;
    s32 version = desc->m_version;
    ws->m_requestVersion = version;
    ws->m_requestSize = desc->m_size;
    FileSeek(ws->m_278, version, 0);
    WorldSectorCell* queue = ws->m_pCell2;
    u32 addr = ws->m_requestCursor;
    s32 count = queue->m_field1C;
    reinterpret_cast<u32*>(queue->m_groups)[count] = addr;
    queue->m_field1C = count + 1;
    ws->m_requestCursor = addr + ((desc->m_advanceSize + 0xfU) & ~0xfU);
    s32 handle = CFileMgr_RequestRead(ws->m_278, static_cast<s32>(addr), ws->m_requestSize,
                              500, FUN_00241440, 0);
    ws->m_27c = handle;
    CFileMgr_SetReadRequestName(handle, reinterpret_cast<const char*>(D_004ADC90));
    FUN_002419d0();
    ws->m_270 = 4;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002417d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90.
void WorldSectors_CancelLoad(WorldSectors* ws, s32 unload) {
    if (unload != 0) {
        if (ws->m_pCell1->m_field04 != 0 || ws->m_pCell0->m_field04 != 0) {
            FUN_0023c6b0(ws);
        }
        if (ws->m_264 != 0) {
            WorldSectors_UnloadCell(ws);
        }
    }
    if (!FUN_002419f8(ws)) {
        FUN_002419c8();
        ws->m_26c = 1;
        CFileMgr_CancelReadRequest(ws->m_27c);
        FUN_002419d0();
        WorldSectors_UpdateRequest(ws, 1);
        ws->m_pQuad2->m_field00 = 0;
        ws->m_pQuad2->m_field08 = -1;
        ws->m_requestMode = 0;
        ws->m_26c = 0;
        ws->m_pCell2->m_field08 = -1;
        ws->m_pCell2->m_field00 = 0;
        ws->m_27c = 0;
    } else {
        ws->m_27c = 0;
    }
    ws->m_requestMode = 0;
    ws->m_pRequestDesc = NULL;
    ws->m_nPendingCount = 0;
    ws->m_270 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002418f0);
#endif

#ifdef NON_MATCHING
void WorldSectors_Noop1(void) __asm__("FUN_002419c8");
void WorldSectors_Noop1(void) {
}
#else
extern "C" void FUN_002419c8(void) {
}
#endif

#ifdef NON_MATCHING
void WorldSectors_Noop2(void) __asm__("FUN_002419d0");
void WorldSectors_Noop2(void) {
}
#else
extern "C" void FUN_002419d0(void) {
}
#endif

#ifdef NON_MATCHING
void WorldSectors_SetFlag2(WorldSectors* ws) __asm__("FUN_002419d8");
void WorldSectors_SetFlag2(WorldSectors* ws) {
    ws->m_270 |= 2;
}
#else
extern "C" void FUN_002419d8(void* p) {
    *(u32*)((u8*)p + 0x270) |= 2;
}
#endif

#ifdef NON_MATCHING
void WorldSectors_SetFlag1(WorldSectors* ws) __asm__("FUN_002419e8");
void WorldSectors_SetFlag1(WorldSectors* ws) {
    ws->m_270 |= 1;
}
#else
extern "C" void FUN_002419e8(void* p) {
    *(u32*)((u8*)p + 0x270) |= 1;
}
#endif

#ifdef NON_MATCHING
bool WorldSectors_IsIdle(WorldSectors* ws) __asm__("FUN_002419f8");
bool WorldSectors_IsIdle(WorldSectors* ws) {
    return ws->m_270 == 0 && ws->m_27c == 0;
}
#else
extern "C" bool FUN_002419f8(void* p) {
    bool result = false;
    if (*(u32*)((u8*)p + 0x270) == 0) {
        result = *(u32*)((u8*)p + 0x27c) == 0;
    }
    return result;
}
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90.
void* WorldSectors_GetDictionaryBuffer(WorldSectors* ws) {
    WorldSectors_CancelLoad(ws, 1);
    ws->m_pCell2->m_field00 = 0;
    ws->m_pCell2->m_field08 = -1;
    ws->m_pQuad2->m_field08 = -1;
    ws->m_pQuad2->m_field00 = 0;
    void* data = ws->m_pCell2->m_pData;
    if (data == NULL) {
        data = ws->m_pQuad2->m_pData;
    }
    return data;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241a18);
#endif

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_00241A78);

#ifdef NON_MATCHING
s32 WorldSectors_ReturnZero(void) __asm__("FUN_00241a80");
s32 WorldSectors_ReturnZero(void) {
    return 0;
}
#else
extern "C" s32 FUN_00241a80(void) {
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90.
void WorldSectors_DrawOverlayEntry(WorldSectors* ws, OverlayEntry* entry) {
    if (0xe6670U - static_cast<u32>(FUN_00476770(GsBuffer)) > 0x12bffU &&
        D_0048702C != 0) {
        WorldSectorNode node;
        node.m_worldIndex = entry->m_model;
        node.m_pMatrix = reinterpret_cast<f32*>(static_cast<u32>(entry->m_pMatrix));
        WorldSectors_DrawSectorNode(ws, &node);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241a88);
#endif

#ifdef NON_MATCHING
void WorldSectors_ResetOverlays(WorldSectors* ws) __asm__("FUN_00241b08");
void WorldSectors_ResetOverlays(WorldSectors* ws) {
    ws_fill(ws->m_overlayHeads, ws->m_overlayHeads + 8, (s16)-1);
    ws->m_nOverlayCount = 0;
}
#else
extern "C" void FUN_00241b08(void* p) {
    u8* base = (u8*)p;
    ws_fill((u16*)(base + 0x32a4), (u16*)(base + 0x32b4), -1);
    *(u32*)(base + 0x1fe0) = 0;
}
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90.
void WorldSectors_ComposeOverlayMatrix(CMatrix* out, const CMatrix* matrix,
                                       const CVectorPad* scale,
                                       const CVectorPad* translation) {
    f32 tx = translation->x;
    f32 ty = translation->y;
    f32 tz = translation->z;

    out->right.x = matrix->right.x * scale->x;
    out->right.y = matrix->right.y * scale->x;
    out->right.z = matrix->right.z * scale->x;
    out->right.pad = 0.0f;
    out->up.x = matrix->up.x * scale->y;
    out->up.y = matrix->up.y * scale->y;
    out->up.z = matrix->up.z * scale->y;
    out->up.pad = 0.0f;
    out->at.x = matrix->at.x * scale->z;
    out->at.y = matrix->at.y * scale->z;
    out->at.z = matrix->at.z * scale->z;
    out->at.pad = 0.0f;

    out->pos.x = matrix->pos.x + matrix->right.x * tx + matrix->up.x * ty +
                 matrix->at.x * tz + gWorldOriginOffset.x;
    out->pos.y = matrix->pos.y + matrix->right.y * tx + matrix->up.y * ty +
                 matrix->at.y * tz + gWorldOriginOffset.y;
    out->pos.z = matrix->pos.z + matrix->right.z * tx + matrix->up.z * ty +
                 matrix->at.z * tz + gWorldOriginOffset.z;
    out->pos.pad = 1.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241b58);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90.
void WorldSectors_AddOverlayEntry(WorldSectors* ws, OverlayModelInfo* modelInfo,
                                  CEntity* entity) {
    s32 count = ws->m_nOverlayCount;
    if (count >= 300) {
        return;
    }

    f32 dx = entity->m_matrix.pos.x - TheCamera.m_matrix.pos.x;
    f32 dy = entity->m_matrix.pos.y - TheCamera.m_matrix.pos.y;
    f32 dz = entity->m_matrix.pos.z - TheCamera.m_matrix.pos.z;
    f32 distSq = dx * dx + dy * dy + dz * dz;
    if (distSq > 10000.0f) {
        return;
    }

    OverlayEntry* entry = &ws->m_overlayEntries[count];
    entry->m_model = modelInfo->m_model;
    entry->m_time = static_cast<u32>(Timer2_GetLastVisibility());

    GsBuffer00520F90* gs = reinterpret_cast<GsBuffer00520F90*>(GsBuffer);
    gs->unk1C -= 0x400;
    u32 freeSpace = GsBuffer_GetFreeSpace(GsBuffer);
    u32 matrixPtr = 0;
    if (freeSpace > 0x3ff) {
        matrixPtr = gs->unk1C;
    }
    entry->m_pMatrix = matrixPtr;

    WorldSectors_ComposeOverlayMatrix(
        reinterpret_cast<CMatrix*>(matrixPtr),
        &entity->m_matrix,
        reinterpret_cast<const CVectorPad*>(&modelInfo->m_scaleX),
        reinterpret_cast<const CVectorPad*>(&modelInfo->m_translateX));

    u8 node = modelInfo->m_nodeIndex;
    entry->m_next = ws->m_overlayHeads[node];
    ws->m_overlayHeads[node] = static_cast<s16>(count);
    s32 newCount = count + 1;
    ws->m_nOverlayCount = newCount;

    if (node == 7) {
        entry->m_distance = CVectorSqrt(distSq);
    } else if (modelInfo->m_childModel != 0 && newCount < 300) {
        OverlayEntry* child = &ws->m_overlayEntries[newCount];
        child->m_model = modelInfo->m_childModel;
        child->m_time = entry->m_time;
        child->m_pMatrix = entry->m_pMatrix;
        child->m_next = ws->m_overlayHeads[7];
        entry->m_distance = CVectorSqrt(distSq);
        ws->m_overlayHeads[7] = static_cast<s16>(newCount);
        ws->m_nOverlayCount = newCount + 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241d28);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void WorldSectors_GridToWorld(f32 gridX, f32 gridY, CVector4* out) {
    f32 z = static_cast<f32>(static_cast<s32>(TheCamera_m_matrix_pos_z + 16.0f) & ~0x1f);
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    if (gGameState->m_nState != 2) {
        z = 0.0f;
    }
    if (CGame_currLevel == 3) {
        z = -230.0f;
    }
    f32 parity = static_cast<f32>(static_cast<s32>(gridY) & 1);
    out->z = z;
    out->y = (gridY + 0.5f) * 108.25f - 2000.0f;
    out->x = (gridX + 0.5f - parity * 0.5f) * 125.0f - 2400.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241f00);
#endif

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_00242030);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// Returns true when no sector cell descriptor exists for (x, y) or one of the
// active sector quads already represents that cell.
s32 WorldSectors_IsCellCurrent(WorldSectors* ws, s32 x, s32 y) {
    WorldSectorWorld* world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
    WorldSectorCellDesc* entry = NULL;
    if ((u32)x < 11 && y >= 0 && y < 13) {
        s32 count = world->m_nCells;
        if (count > 0) {
            WorldSectorCellDesc* list = world->m_pCells;
            for (s32 i = 0; i < count; i++) {
                WorldSectorCellDesc* candidate = &list[i];
                if (candidate->m_x == static_cast<u16>(x) &&
                    candidate->m_y == static_cast<u16>(y)) {
                    entry = candidate;
                    break;
                }
            }
        }
    }
    if (entry == NULL) {
        return 1;
    }

    WorldSectorQuad* quad = ws->m_pQuad0;
    if (quad->m_field08 == x && quad->m_field0C == y) {
        return 1;
    }
    quad = ws->m_pQuad1;
    if (quad->m_field08 == x && quad->m_field0C == y) {
        return 1;
    }
    if (!FUN_002419f8(ws)) {
        return 0;
    }
    quad = ws->m_pQuad2;
    if (quad->m_field08 == x && quad->m_field0C == y) {
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00242078);
#endif

#ifdef NON_MATCHING
// Returns true when the sector cell at (x, y) is resident in any of the cell
// buffers and has finished loading.
s32 WorldSectors_IsCellLoaded(WorldSectors* ws, s32 x, s32 y) {
    WorldSectorCell* cell = ws->m_pCell0;
    if (cell->m_field08 == x && cell->m_field0C == y &&
        cell->m_field18 != 0) {
        return 1;
    }
    if (!WorldSectors_IsCellCurrent(ws, x / 3, y / 3)) {
        return 0;
    }
    cell = ws->m_pCell1;
    if (cell->m_field08 == x && cell->m_field0C == y &&
        cell->m_field18 != 0) {
        return 1;
    }
    if (!FUN_002419f8(ws)) {
        return 0;
    }
    cell = ws->m_pCell2;
    if (cell->m_field08 == x && cell->m_field0C == y &&
        cell->m_field18 != 0) {
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00242198);
#endif

#ifdef NON_MATCHING
// Re-applies the inactive model state to all buildings when enough command
// buffer space is available.
void WorldSectors_UpdateBuildings(WorldSectors* ws) {
    if (0xe6670U - static_cast<u32>(FUN_00476770(GsBuffer)) > 0x12bffU) {
        WorldSectorWorld* world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
        if (world != NULL && world->m_pBuildings != NULL) {
            for (s32 i = 0; i < world->m_nBuildings; i++) {
                WorldSectorBuilding* building = &world->m_pBuildings[i];
                if (building->m_pInstance != NULL) {
                    ProcessLightsForEntity(reinterpret_cast<s32>(building->m_pInstance),
                                 building->m_modelOff);
                }
                world = static_cast<WorldSectorWorld*>(ws->m_pWorld);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002422a8);
#endif

#ifdef NON_MATCHING
// Resets the pair of world-sector display state blocks.
void ResetWorldSectorDisplayState(s32 flag, s32 id) {
    if (id == 0xffff && flag != 0) {
        WorldSectorDisplayState* state0 =
            reinterpret_cast<WorldSectorDisplayState*>(D_0050ABC0);
        WorldSectorDisplayState* state1 =
            reinterpret_cast<WorldSectorDisplayState*>(D_0050ABD0);
        state0->m_field00 = 0;
        state0->m_field0C = 0;
        state1->m_field00 = 0;
        state1->m_field0C = 0;
        state0->m_field04 = 0;
        state1->m_field04 = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00242368);
#endif

extern "C" void FUN_00242368(s32, s32);

#ifdef NON_MATCHING
void WorldSectors_InitDefault(void) __asm__("FUN_002423a8");
void WorldSectors_InitDefault(void) {
    FUN_00242368(1, 0xffff);
}
#else
extern "C" void FUN_002423a8(void) {
    FUN_00242368(1, 0xffff);
}
#endif
