#include "CStreaming.h"
#include "CModelInfo.h"
#include "CPool.h"
#include "RwTexture.h"
#include "CAnimManager.h"

extern "C" {
    extern char gString[] __asm__("D_004FF1C8");
    extern char gStreaming_004BD928[] __asm__("D_004BD928");
    extern char gStreaming_004B8038[] __asm__("D_004B8038");
    extern char gStreaming_004BD950[] __asm__("D_004BD950");
    extern char gStreaming_004BD980[] __asm__("D_004BD980");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern u8** ms_modelInfoPtrs __asm__("D_00486518");
    extern s32 m_UserPause __asm__("D_004CD2AC");
    extern s32 m_CodePause __asm__("D_004CD11C");
    extern void* pWorldLevel __asm__("D_0048F4F8");
    extern void* gStreaming_0048F4FC __asm__("D_0048F4FC");
    extern void* gGameState __asm__("D_0048F820");
    extern u8* gPlayers[] __asm__("D_004E4910");
    extern s32* TheZones __asm__("D_00488C60");
    extern s32 CGame_currLevel __asm__("D_004CD118");
    extern u8 DMAudio[] __asm__("D_00520D60");
    extern s32 gStreaming_00486DE4 __asm__("D_00486DE4");
    extern u32 gStreaming_0048A000[] __asm__("D_0048A000");
    extern s32 gStreaming_0048A010 __asm__("D_0048A010");
    extern s32 gStreaming_004CD5AC __asm__("D_004CD5AC");
    extern s32 CGame_currArea __asm__("D_00489F7C");
    extern u8 gStreamingHeap[] __asm__("D_0051F420");
    extern CPool* CTxdStore_ms_pTxdPool __asm__("D_00489ECC");
    extern CAnimManager* gAnimManager __asm__("D_0048F048");

    void FormatString(char* dst, const char* fmt, const char* arg) __asm__("FUN_0045f378");
    s32 CFileMgr_OpenFile(const char* path) __asm__("FUN_002206f0");
    void StreamingFn_003c7c58(CStreaming* self) __asm__("FUN_003c7c58");
    void StreamingFn_003cb1d0(CStreaming* self) __asm__("FUN_003cb1d0");
    void StreamingFn_003c88e0(CStreaming* self) __asm__("FUN_003c88e0");
    void StreamingFn_003c8618(CStreaming* self, s32 model) __asm__("FUN_003c8618");
    s32 StreamingFn_003c8cd8(CStreaming* self, s32 model) __asm__("FUN_003c8cd8");
    s32 StreamingFn_003cbb48(s32 txd) __asm__("FUN_003cbb48");
    void StreamingFn_00476968(const char* fmt, s32 arg) __asm__("FUN_00476968");
    void CWorldLevel_Alloc(void) __asm__("FUN_00471458");
    void StreamingFn_004714a0(void) __asm__("FUN_004714a0");
    void CGameState_Alloc(void) __asm__("FUN_00472cf8");
    void CAnimManager_Alloc(void) __asm__("FUN_0046fe00");
    void StreamingFn_0023c820(void* obj) __asm__("FUN_0023c820");
    void FindPlayerCoors(void* vec) __asm__("FUN_0024a150");
    void StreamingFn_0010d138(void* vec, s32 arg) __asm__("FUN_0010d138");
    void StreamingFn_0010d100(void* vec) __asm__("FUN_0010d100");
    void CTimer_Suspend(void) __asm__("FUN_002f4ca8");
    void CTimer_Resume(void) __asm__("FUN_002f4cc0");
    void cDMAudio_ChangeMusicMode(void* obj, s32 arg) __asm__("FUN_002fa908");
    void StreamingFn_002fa628(void* obj, s32 arg) __asm__("FUN_002fa628");
    void StreamingFn_002fa3d0(void* obj) __asm__("FUN_002fa3d0");
    void StreamingFn_00285230(void) __asm__("FUN_00285230");
    void StreamingFn_0021e590(u32 arg) __asm__("FUN_0021e590");
    void StreamingFn_00108e98(void* obj) __asm__("FUN_00108e98");
    s32 StreamingFn_0021df78(s32 level) __asm__("FUN_0021df78");
    void StreamingFn_0021dbf0(s32 arg) __asm__("FUN_0021dbf0");
    void StreamingFn_0023baf0(void* obj, s32 a, s32 b) __asm__("FUN_0023baf0");
    void CStreaming_LoadAllRequestedModels(s32 arg) __asm__("FUN_003cba50");
    s32 StreamingFn_002419f8(void* obj) __asm__("FUN_002419f8");
    u32 StreamingFn_0047ebf8(void* obj) __asm__("FUN_0047ebf8");
    void StreamingFn_003c90e8(CStreaming* self) __asm__("FUN_003c90e8");
    void StreamingFn_003c95d0(CStreaming* self, void* vec) __asm__("FUN_003c95d0");
    void StreamingFn_003c6510(void* req, s32 flags) __asm__("FUN_003c6510");
    s32 StreamingFn_003c7d00(CStreaming* self, s32 model) __asm__("FUN_003c7d00");
    s32 StreamingFn_00220918(s32 handle, s32* outSize) __asm__("FUN_00220918");
    s32 StreamingFn_00220970(s32 handle) __asm__("FUN_00220970");
    void CSimpleAllocator_SetNodeLock(void* heap, void* ptr, s32 flag) __asm__("FUN_002bcf88");
    void StreamingFn_003c7ed8(CStreaming* self, s32 model, u32 flags, s32 arg) __asm__("FUN_003c7ed8");
    s32 StreamingFn_003c7918(CStreaming* self, s32 model, void* buf, s32 arg) __asm__("FUN_003c7918");
    s32 StreamingFn_003c79a8(CStreaming* self, s32 model, void* buf, s32 arg) __asm__("FUN_003c79a8");
    s32 StreamingFn_003c7ad8(CStreaming* self, s32 model, void* buf, s32 arg) __asm__("FUN_003c7ad8");
    void StreamingFn_003a5b98(s16 txd) __asm__("FUN_003a5b98");
    void CTxdStore_SetCurrentTxd(s16 txd) __asm__("FUN_003a5ad8");
    void StreamingFn_003a5da8(s16 txd) __asm__("FUN_003a5da8");
    void StreamingFn_00225888(void* animMgr, s32 animGroup) __asm__("FUN_00225888");
    void StreamingFn_00225910(void* animMgr, s32 animGroup) __asm__("FUN_00225910");
    s32 StreamingFn_003c7678(CStreaming* self, void* buf, s32 model) __asm__("FUN_003c7678");

    void CStreaming_OpenImageFile(CStreaming* self) __asm__("FUN_003c6598");
    void CStreaming_ReInit(CStreaming* self) __asm__("FUN_003c65f0");
    void CStreaming_SetModelIsDeletable(CStreaming* self, s32 model) __asm__("FUN_003c6780");
    void CStreaming_SetModelTxdIsDeletable(CStreaming* self, s32 model) __asm__("FUN_003c6890");
    void CStreaming_SetMissionDoesntRequireModel(CStreaming* self, s32 model) __asm__("FUN_003c68f0");
    void CStreaming_SetModelNotKeepInMemory(CStreaming* self, s32 model) __asm__("FUN_003c6ae0");
    void CStreaming_Update(CStreaming* self) __asm__("FUN_003c6c78");
    void CStreaming_UpdateIslandLoading(CStreaming* self) __asm__("FUN_003c6d08");
    void CStreaming_UpdateRequests(CStreaming* self) __asm__("FUN_003c6eb8");
    void CStreaming_UpdateStreamingPos(CStreaming* self) __asm__("FUN_003c6fb0");
    s32 CStreaming_LoadRequestedModels(CStreaming* self, s32 bBlocking, s32 bPriority) __asm__("FUN_003c7048");
    s32 CStreaming_ConvertBufferToObject(CStreaming* self, s32 model, void* buf) __asm__("FUN_003c72a8");
    void StreamingFn_003c7488(CStreaming* self, s32 id, s32 size) __asm__("FUN_003c7488");
    s32 CStreaming_LoadModelFromBuffer(CStreaming* self, s32 model, void* buf, s32 arg) __asm__("FUN_003c7498");
    void* CStreaming_SetAtomicModelIndex(void* atomic, s32 modelIndex) __asm__("FUN_003c7660");
}

static inline u8* GetModelInfo(s32 id) {
    return (id < ms_numModelInfos) ? ms_modelInfoPtrs[id] : NULL;
}

static inline void LinkLoaded(CStreaming* self, CStreamingInfo* info) {
    CStreamingInfo* end = &self->m_loadedListEnd;
    CStreamingInfo* prev = end->m_prev;
    info->m_next = end;
    info->m_prev = prev;
    end->m_prev->m_next = info;
    end->m_prev = info;
}

static inline TxdDef* GetTxdSlot(s16 txd) {
    return CTxdStore_ms_pTxdPool->GetSlot<TxdDef>(txd);
}

struct CStreamingCutsceneState {
    u8 m_pad00[0x20];
    s32 m_bRunning;
};

static inline CStreamingCutsceneState* GetCutsceneState() {
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    return static_cast<CStreamingCutsceneState*>(gGameState);
}

extern "C" {

#ifdef NON_MATCHING
void CStreaming_OpenImageFile(CStreaming* self) {
    FormatString(gString, gStreaming_004BD928, gStreaming_004B8038);
    self->m_imageId = CFileMgr_OpenFile(gString);
    self->m_bLoadingRequestedModels = 0;
}
#else
extern "C" {
    CStreamingInfo* StreamingFn_003c66b0(CStreaming* self, s32 id) __asm__("FUN_003c66b0");
    s32 StreamingFn_003c66d0(CStreaming* self, s32 id) __asm__("FUN_003c66d0");
    s32 StreamingFn_003c66e0(CStreaming* self, s32 id) __asm__("FUN_003c66e0");
    s32 StreamingFn_003c66f0(CStreaming* self, s32 id) __asm__("FUN_003c66f0");
    s32 StreamingFn_003c6700(CStreaming* self, s32 id) __asm__("FUN_003c6700");
    s32 StreamingFn_003c6710(CStreaming* self, s32 id) __asm__("FUN_003c6710");
    s32 StreamingFn_003c6720(CStreaming* self, s32 id) __asm__("FUN_003c6720");
    s32 StreamingFn_003c6738(CStreaming* self, s32 id) __asm__("FUN_003c6738");
    void StreamingFn_003c6760(CStreaming* self) __asm__("FUN_003c6760");
    void StreamingFn_003c6768(CStreaming* self) __asm__("FUN_003c6768");
    s32 StreamingFn_003c6778(CStreaming* self) __asm__("FUN_003c6778");
    void* StreamingFn_003c6c70(CStreaming* self) __asm__("FUN_003c6c70");
}
void CStreaming_OpenImageFile(CStreaming* self) {
    FormatString(gString, gStreaming_004BD928, gStreaming_004B8038);
    self->m_imageId = CFileMgr_OpenFile(gString);
    *(s32*)((u8*)self + 0xF4) = 0;
}
#endif

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
#ifdef NON_MATCHING
void CStreaming_ReInit(CStreaming* self) {
    StreamingFn_003c7c58(self);
    StreamingFn_003cb1d0(self);
    for (s32 i = 0; i < ms_numModelInfos; i++) {
        if (GetModelInfo(i) != NULL) {
            CStreaming_SetMissionDoesntRequireModel(self, i);
            CStreaming_SetModelNotKeepInMemory(self, i);
        }
    }
    StreamingFn_003c88e0(self);
    self->m_disableStreaming = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming", FUN_003c65f0);
#endif


CStreamingInfo* StreamingFn_003c66b0(CStreaming* self, s32 id) {
    return &self->m_aInfoForModel[id];
}

asm(".align 3");
INCLUDE_ASM("asm/nonmatchings/streaming", func_003C66C8);

s32 StreamingFn_003c66d0(CStreaming* self, s32 id) {
    return id + self->m_colOffset;
}

s32 StreamingFn_003c66e0(CStreaming* self, s32 id) {
    return id + self->m_txdOffset;
}

s32 StreamingFn_003c66f0(CStreaming* self, s32 id) {
    return id + self->m_animOffset;
}

s32 StreamingFn_003c6700(CStreaming* self, s32 id) {
    return id - self->m_colOffset;
}

s32 StreamingFn_003c6710(CStreaming* self, s32 id) {
    return id - self->m_txdOffset;
}

s32 StreamingFn_003c6720(CStreaming* self, s32 id) {
    return id - self->m_animOffset;
}

asm(".align 3");
INCLUDE_ASM("asm/nonmatchings/streaming", func_003C6730);

s32 StreamingFn_003c6738(CStreaming* self, s32 id) {
    return StreamingFn_003c66b0(self, id)->m_loadState == 1;
}

void StreamingFn_003c6760(CStreaming* self) {
    self->m_disableStreaming = 0;
}

void StreamingFn_003c6768(CStreaming* self) {
    self->m_disableStreaming = 1;
}

s32 StreamingFn_003c6778(CStreaming* self) {
    return self->m_disableStreaming;
}

#ifdef NON_MATCHING
void CStreaming_SetModelIsDeletable(CStreaming* self, s32 model) {
    CStreamingInfo* info = StreamingFn_003c66b0(self, model);
    info->m_flags &= ~0x01;
    if (model < self->m_txdOffset || model >= self->m_animOffset) {
        CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
        if (mi->m_type == MITYPE_VEHICLE) {
            return;
        }
    }
    if ((StreamingFn_003c66b0(self, model)->m_flags & 0x82) == 0) {
        if (StreamingFn_003c6738(self, model) != 0) {
            if (StreamingFn_003c66b0(self, model)->m_next == NULL) {
                LinkLoaded(self, StreamingFn_003c66b0(self, model));
            }
        } else {
            StreamingFn_003c8618(self, model);
        }
    }
}
#else
void CStreaming_SetModelIsDeletable(CStreaming* self, s32 model) {
    CStreamingInfo* info = StreamingFn_003c66b0(self, model);
    info->m_flags &= ~0x01;
    if (model < self->m_txdOffset || model >= self->m_animOffset) {
        u8* mi = GetModelInfo(model);
        if (*(u8*)(mi + 0x10) == 6) {
            return;
        }
    }
    if ((StreamingFn_003c66b0(self, model)->m_flags & 0x82) == 0) {
        if (StreamingFn_003c6738(self, model) != 0) {
            if (StreamingFn_003c66b0(self, model)->m_next == NULL) {
                LinkLoaded(self, StreamingFn_003c66b0(self, model));
            }
        } else {
            StreamingFn_003c8618(self, model);
        }
    }
}
#endif

#ifdef NON_MATCHING
void CStreaming_SetModelTxdIsDeletable(CStreaming* self, s32 id) {
    CBaseModelInfo* mi = CModelInfo::GetModelInfo(id);
    s32 txd = mi->m_txdSlot;
    CStreaming_SetModelIsDeletable(self, StreamingFn_003cbb48(txd));
}
#else
void CStreaming_SetModelTxdIsDeletable(CStreaming* self, s32 id) {
    u8* mi = GetModelInfo(id);
    s32 txd = *(s16*)(mi + 0x1E);
    CStreaming_SetModelIsDeletable(self, StreamingFn_003cbb48(txd));
}
#endif

#ifdef NON_MATCHING
void CStreaming_SetMissionDoesntRequireModel(CStreaming* self, s32 model) {
    if (model >= self->m_numStreamInfo) {
        return;
    }
    if ((StreamingFn_003c66b0(self, model)->m_flags & 0x02) != 0) {
        StreamingFn_00476968(gStreaming_004BD950, model);
    }
    StreamingFn_003c66b0(self, model)->m_flags &= ~0x02;

    bool isVehicle = false;
    if (model < self->m_txdOffset) {
        CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
        if (mi != NULL && CModelInfo::GetModelInfo(model)->m_type == MITYPE_VEHICLE) {
            isVehicle = true;
        }
    }
    if ((model >= self->m_txdOffset && model < self->m_colOffset) || !isVehicle) {
        if ((StreamingFn_003c66b0(self, model)->m_flags & 0x81) == 0) {
            if (StreamingFn_003c6738(self, model) != 0) {
                if (StreamingFn_003c66b0(self, model)->m_next == NULL) {
                    LinkLoaded(self, StreamingFn_003c66b0(self, model));
                }
            } else {
                StreamingFn_003c8618(self, model);
            }
        }
    }
    if (model < self->m_txdOffset) {
        CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
        if (mi->m_txdSlot != -1) {
            CStreaming_SetMissionDoesntRequireModel(self, StreamingFn_003c66e0(self, mi->m_txdSlot));
        }
    }
}
#else
void CStreaming_SetMissionDoesntRequireModel(CStreaming* self, s32 model) {
    if (model >= self->m_numStreamInfo) {
        return;
    }
    if ((StreamingFn_003c66b0(self, model)->m_flags & 0x02) != 0) {
        StreamingFn_00476968(gStreaming_004BD950, model);
    }
    StreamingFn_003c66b0(self, model)->m_flags &= ~0x02;

    bool isPed = false;
    if (model < self->m_txdOffset) {
        u8* mi = GetModelInfo(model);
        if (mi != NULL && *(u8*)(GetModelInfo(model) + 0x10) == 6) {
            isPed = true;
        }
    }
    if ((model >= self->m_txdOffset && model < self->m_colOffset) || !isPed) {
        if ((StreamingFn_003c66b0(self, model)->m_flags & 0x81) == 0) {
            if (StreamingFn_003c6738(self, model) != 0) {
                if (StreamingFn_003c66b0(self, model)->m_next == NULL) {
                    LinkLoaded(self, StreamingFn_003c66b0(self, model));
                }
            } else {
                StreamingFn_003c8618(self, model);
            }
        }
    }
    if (model < self->m_txdOffset) {
        u8* mi = GetModelInfo(model);
        if (*(s16*)(mi + 0x1E) != -1) {
            CStreaming_SetMissionDoesntRequireModel(self, StreamingFn_003c66e0(self, *(s16*)(mi + 0x1E)));
        }
    }
}
#endif

#ifdef NON_MATCHING
void CStreaming_SetModelNotKeepInMemory(CStreaming* self, s32 model) {
    if ((StreamingFn_003c66b0(self, model)->m_flags & 0x80) != 0) {
        StreamingFn_00476968(gStreaming_004BD980, model);
    }
    StreamingFn_003c66b0(self, model)->m_flags &= ~0x80;

    if (model < self->m_txdOffset || model >= self->m_colOffset) {
        CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
        if (mi->m_type == MITYPE_VEHICLE) {
            goto check_txd;
        }
    }
    if ((StreamingFn_003c66b0(self, model)->m_flags & 0x03) == 0) {
        if (StreamingFn_003c6738(self, model) != 0) {
            if (StreamingFn_003c66b0(self, model)->m_next == NULL) {
                LinkLoaded(self, StreamingFn_003c66b0(self, model));
            }
        } else {
            StreamingFn_003c8618(self, model);
        }
    }
check_txd:
    if (model < self->m_txdOffset) {
        CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
        if (mi->m_txdSlot != -1) {
            CStreaming_SetModelNotKeepInMemory(self, StreamingFn_003c66e0(self, mi->m_txdSlot));
        }
    }
}
#else
void CStreaming_SetModelNotKeepInMemory(CStreaming* self, s32 model) {
    if ((StreamingFn_003c66b0(self, model)->m_flags & 0x80) != 0) {
        StreamingFn_00476968(gStreaming_004BD980, model);
    }
    StreamingFn_003c66b0(self, model)->m_flags &= ~0x80;

    if (model < self->m_txdOffset || model >= self->m_colOffset) {
        u8* mi = GetModelInfo(model);
        if (*(u8*)(mi + 0x10) == 6) {
            goto check_txd;
        }
    }
    if ((StreamingFn_003c66b0(self, model)->m_flags & 0x03) == 0) {
        if (StreamingFn_003c6738(self, model) != 0) {
            if (StreamingFn_003c66b0(self, model)->m_next == NULL) {
                LinkLoaded(self, StreamingFn_003c66b0(self, model));
            }
        } else {
            StreamingFn_003c8618(self, model);
        }
    }
check_txd:
    if (model < self->m_txdOffset) {
        u8* mi = GetModelInfo(model);
        if (*(s16*)(mi + 0x1E) != -1) {
            CStreaming_SetModelNotKeepInMemory(self, StreamingFn_003c66e0(self, *(s16*)(mi + 0x1E)));
        }
    }
}
#endif

void* StreamingFn_003c6c70(CStreaming* self) {
    return &self->m_extraObjectsDir;
}

#ifdef NON_MATCHING
void CStreaming_Update(CStreaming* self) {
    if (m_UserPause == 0 && m_CodePause == 0) {
        if (pWorldLevel == NULL) {
            CWorldLevel_Alloc();
        }
        StreamingFn_0023c820(pWorldLevel);
        CStreaming_UpdateIslandLoading(self);
        CStreaming_UpdateRequests(self);
        CStreaming_UpdateStreamingPos(self);
        CStreaming_LoadRequestedModels(self, 0, 0);
    }
}
#else
void CStreaming_Update(CStreaming* self) {
    if (m_UserPause == 0 && m_CodePause == 0) {
        if (pWorldLevel == NULL) {
            CWorldLevel_Alloc();
        }
        StreamingFn_0023c820(pWorldLevel);
        CStreaming_UpdateIslandLoading(self);
        CStreaming_UpdateRequests(self);
        CStreaming_UpdateStreamingPos(self);
        CStreaming_LoadRequestedModels(self, 0, 0);
    }
}
#endif

#ifdef NON_MATCHING
void CStreaming_UpdateIslandLoading(CStreaming* self) {
    if (GetCutsceneState()->m_bRunning != 0) {
        return;
    }

    s32 targetIsland = *TheZones;
    if (targetIsland == 0 || targetIsland == CGame_currLevel) {
        return;
    }

    bool isLevel3Transition = (targetIsland == 3 || CGame_currLevel == 3);
    CTimer_Suspend();
    CGame_currLevel = targetIsland;
    cDMAudio_ChangeMusicMode(DMAudio, 2);
    StreamingFn_002fa628(DMAudio, 0);
    StreamingFn_00285230();

    if (!isLevel3Transition && self->m_bDisableIslandLoad == 0 && gStreaming_00486DE4 == 0) {
        StreamingFn_002fa3d0(DMAudio);
        StreamingFn_0021e590(gStreaming_0048A000[CGame_currLevel]);
        if (gStreaming_0048F4FC == NULL) {
            StreamingFn_004714a0();
        }
        StreamingFn_00108e98(gStreaming_0048F4FC);
        if (CGame_currLevel != 0) {
            StreamingFn_0021dbf0(StreamingFn_0021df78(CGame_currLevel));
        }
    }

    if (pWorldLevel == NULL) {
        CWorldLevel_Alloc();
    }
    StreamingFn_0023baf0(pWorldLevel, CGame_currLevel, 1);
    CStreaming_LoadAllRequestedModels(0);
    CTimer_Resume();
    cDMAudio_ChangeMusicMode(DMAudio, 1);
    StreamingFn_002fa628(DMAudio, 0x7F);
}
#else
void CStreaming_UpdateIslandLoading(CStreaming* self) {
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    if (*(s32*)((u8*)gGameState + 0x20) == 0) {
        s32 island = *TheZones;
        if (island != 0 && island != CGame_currLevel) {
            bool isLevel3 = (island == 3 || CGame_currLevel == 3);
            CTimer_Suspend();
            CGame_currLevel = island;
            cDMAudio_ChangeMusicMode(DMAudio, 2);
            StreamingFn_002fa628(DMAudio, 0);
            StreamingFn_00285230();
            if (!isLevel3 && *(s32*)((u8*)self + 0xF0) == 0 && gStreaming_00486DE4 == 0) {
                StreamingFn_002fa3d0(DMAudio);
                StreamingFn_0021e590(gStreaming_0048A000[CGame_currLevel]);
                if (gStreaming_0048F4FC == NULL) {
                    StreamingFn_004714a0();
                }
                StreamingFn_00108e98(gStreaming_0048F4FC);
                if (CGame_currLevel != 0) {
                    StreamingFn_0021dbf0(StreamingFn_0021df78(CGame_currLevel));
                }
            }
            if (pWorldLevel == NULL) {
                CWorldLevel_Alloc();
            }
            StreamingFn_0023baf0(pWorldLevel, CGame_currLevel, 1);
            CStreaming_LoadAllRequestedModels(0);
            CTimer_Resume();
            cDMAudio_ChangeMusicMode(DMAudio, 1);
            StreamingFn_002fa628(DMAudio, 0x7F);
        }
    }
}
#endif

#ifdef NON_MATCHING
void CStreaming_UpdateRequests(CStreaming* self) {
    u8 pos[16];
    if (pWorldLevel == NULL) {
        CWorldLevel_Alloc();
    }
    if (StreamingFn_002419f8(pWorldLevel) == 0) {
        gStreaming_0048A010 = 3;
    } else if (gStreaming_0048A010 != 0) {
        gStreaming_0048A010--;
    }
    if (gStreaming_0048A010 != 0 || self->m_disableStreaming != 0) {
        return;
    }
    if (GetCutsceneState()->m_bRunning == 0 &&
        StreamingFn_0047ebf8(&self->m_requestList) < 5 &&
        gStreaming_004CD5AC == 0 &&
        CGame_currArea == 0) {
        StreamingFn_003c90e8(self);
        FindPlayerCoors(pos);
        StreamingFn_003c95d0(self, pos);
    }
}
#else
void CStreaming_UpdateRequests(CStreaming* self) {
    u8 buf[16];
    if (pWorldLevel == NULL) {
        CWorldLevel_Alloc();
    }
    if (StreamingFn_002419f8(pWorldLevel) == 0) {
        gStreaming_0048A010 = 3;
    } else if (gStreaming_0048A010 != 0) {
        gStreaming_0048A010--;
    }
    if (gStreaming_0048A010 != 0) {
        return;
    }
    if (self->m_disableStreaming == 0) {
        if (gGameState == NULL) {
            CGameState_Alloc();
        }
        if (*(s32*)((u8*)gGameState + 0x20) == 0 &&
            StreamingFn_0047ebf8((u8*)self + 0xD8) < 5 &&
            gStreaming_004CD5AC == 0 &&
            CGame_currArea == 0) {
            StreamingFn_003c90e8(self);
            FindPlayerCoors(buf);
            StreamingFn_003c95d0(self, buf);
        }
    }
}
#endif

#ifdef NON_MATCHING
void CStreaming_UpdateStreamingPos(CStreaming* self) {
    (void)self;
    u8 pos[16];
    if (GetCutsceneState()->m_bRunning != 0) {
        return;
    }
    if (gPlayers[1] != NULL) {
        FindPlayerCoors(pos);
        StreamingFn_0010d100(pos);
        StreamingFn_0010d138(gPlayers[1] + 0x30, 0);
    } else {
        FindPlayerCoors(pos);
        StreamingFn_0010d138(pos, 0);
    }
}
#else
void CStreaming_UpdateStreamingPos(CStreaming* self) {
    u8 buf[16];
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    if (*(s32*)((u8*)gGameState + 0x20) == 0) {
        if (gPlayers[1] != NULL) {
            FindPlayerCoors(buf);
            StreamingFn_0010d100(buf);
            StreamingFn_0010d138(gPlayers[1] + 0x30, 0);
        } else {
            FindPlayerCoors(buf);
            StreamingFn_0010d138(buf, 0);
        }
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CStreaming_LoadRequestedModels(CStreaming* self, s32 bBlocking, s32 bPriority) {
    s32 modelIds[64];
    u32 modelFlags[64];
    s32 size;
    s32 ret = 0;

    self->m_bLoadingRequestedModels = 1;
    do {
        s32 done = 1;
        s32 numReqs = 0;
        CStreamingRequest* sentinel = &self->m_requestList;
        CStreamingRequest* req = sentinel->m_next;
        while (req != sentinel) {
            CStreamingRequest* next = req->m_next;
            s32 modelId = req->m_modelIndex;
            CStreamingInfo* info = (modelId < 0) ? NULL : StreamingFn_003c66b0(self, modelId);

            if (bPriority == 0 || (info != NULL && (info->m_flags & 0x20) != 0)) {
                done = 0;
                if (req->m_buffer == NULL) {
                    if (req != NULL) {
                        StreamingFn_003c6510(req, 3);
                    }
                    modelIds[numReqs] = modelId;
                    modelFlags[numReqs] = info->m_flags;
                    numReqs++;
                } else if (StreamingFn_003c7d00(self, modelId) != 0) {
                    size = 0;
                    if (bBlocking == 0) {
                        if (StreamingFn_00220918(req->m_requestHandle, &size) == 0) {
                            goto next_req;
                        }
                        req->m_requestHandle = 0;
                    } else {
                        size = StreamingFn_00220970(req->m_requestHandle);
                        req->m_requestHandle = 0;
                    }
                    CSimpleAllocator_SetNodeLock(gStreamingHeap, req->m_buffer, 0);
                    if (info == NULL) {
                        if (req != NULL) {
                            StreamingFn_003c6510(req, 3);
                        }
                    } else {
                        s32 sectors = (size + 0x7FF) / 0x800;
                        if (sectors != info->m_size || CStreaming_ConvertBufferToObject(self, modelId, req->m_buffer) == 0) {
                            StreamingFn_003c8618(self, modelId);
                            modelIds[numReqs] = modelId;
                            modelFlags[numReqs] = info->m_flags;
                            numReqs++;
                        } else {
                            req->m_buffer = NULL;
                            if (req != NULL) {
                                StreamingFn_003c6510(req, 3);
                            }
                            ret = 1;
                        }
                    }
                } else {
                    if (req->m_buffer == NULL) {
                        if (req != NULL) {
                            StreamingFn_003c6510(req, 3);
                        }
                    }
                    modelIds[numReqs] = modelId;
                    modelFlags[numReqs] = info->m_flags;
                    numReqs++;
                }
            }
next_req:
            req = next;
        }
        for (s32 i = 0; i < numReqs; i++) {
            StreamingFn_003c7ed8(self, modelIds[i], modelFlags[i], 0);
        }
        if (bBlocking == 0 || done != 0) {
            self->m_bLoadingRequestedModels = 0;
            return ret;
        }
    } while (true);
}
#else
asm(".align 3");
INCLUDE_ASM("asm/nonmatchings/streaming", FUN_003c7048);
#endif

#ifdef NON_MATCHING
s32 CStreaming_ConvertBufferToObject(CStreaming* self, s32 model, void* buf) {
    CStreamingInfo* info = StreamingFn_003c66b0(self, model);
    s32 size = info->m_size << 11;
    s32 ok;

    if (model < self->m_txdOffset) {
        ok = CStreaming_LoadModelFromBuffer(self, model, buf, 0);
    } else if (model < self->m_colOffset) {
        ok = StreamingFn_003c7918(self, model, buf, 0);
    } else if (model < self->m_animOffset) {
        ok = StreamingFn_003c79a8(self, model, buf, 0);
    } else {
        ok = StreamingFn_003c7ad8(self, model, buf, 0);
    }

    if (ok == 0) {
        return 0;
    }

    u8 prevState = info->m_loadState;
    info->m_loadState = 1;
    if (info->m_next != NULL) {
        info->m_next->m_prev = info->m_prev;
        info->m_prev->m_next = info->m_next;
        info->m_next = NULL;
    }

    if (model < self->m_txdOffset) {
        CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
        if (mi->m_type == MITYPE_VEHICLE) {
            if (StreamingFn_003c8cd8(self, model) == 0) {
                info->m_loadState = prevState;
                return 0;
            }
        } else if (mi->m_type != MITYPE_PED && (info->m_flags & 0x83) == 0) {
            LinkLoaded(self, info);
        }
    } else if ((info->m_flags & 0x01) == 0) {
        LinkLoaded(self, info);
    }

    StreamingFn_003c7488(self, model, size);
    return 1;
}
#else
s32 CStreaming_ConvertBufferToObject(CStreaming* self, s32 model, void* buf) {
    CStreamingInfo* info = StreamingFn_003c66b0(self, model);
    s32 size = info->m_size << 11;
    s32 ok;

    if (model < self->m_txdOffset) {
        ok = CStreaming_LoadModelFromBuffer(self, model, buf, 0);
    } else if (model < self->m_colOffset) {
        ok = StreamingFn_003c7918(self, model, buf, 0);
    } else if (model < self->m_animOffset) {
        ok = StreamingFn_003c79a8(self, model, buf, 0);
    } else {
        ok = StreamingFn_003c7ad8(self, model, buf, 0);
    }

    if (ok == 0) {
        return 0;
    }

    u8 prevState = info->m_loadState;
    info->m_loadState = 1;
    if (info->m_next != NULL) {
        info->m_next->m_prev = info->m_prev;
        info->m_prev->m_next = info->m_next;
        info->m_next = NULL;
    }

    if (model < self->m_txdOffset) {
        u8* mi = GetModelInfo(model);
        if (*(u8*)(mi + 0x10) == 6) {
            if (StreamingFn_003c8cd8(self, model) == 0) {
                info->m_loadState = prevState;
                return 0;
            }
        } else {
            if (*(u8*)(mi + 0x10) != 7 && (info->m_flags & 0x83) == 0) {
                LinkLoaded(self, info);
            }
        }
    } else {
        if (!(info->m_flags & 0x01)) {
            LinkLoaded(self, info);
        }
    }

    StreamingFn_003c7488(self, model, size);
    return 1;
}
#endif

void StreamingFn_003c7488(CStreaming* self, s32 id, s32 size) {
    self->m_memoryUsed += size;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CStreaming_LoadModelFromBuffer(CStreaming* self, s32 model, void* buf, s32 arg) {
    (void)arg;
    CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
    s32 animGroup = mi->GetAnimFileIndex();
    s16 txd = mi->GetTxdSlot();
    TxdDef* txdDef = GetTxdSlot(txd);

    if (txdDef->texDict == NULL) {
        return 0;
    }

    if (animGroup != -1) {
        if (gAnimManager == NULL) {
            CAnimManager_Alloc();
        }
        CAnimBlock* block = gAnimManager->GetAnimBlock(animGroup);
        if (block->m_bLoaded == 0) {
            return 0;
        }
    }

    StreamingFn_003a5b98(txd);
    if (animGroup != -1) {
        if (gAnimManager == NULL) {
            CAnimManager_Alloc();
        }
        StreamingFn_00225888(gAnimManager, animGroup);
    }
    CTxdStore_SetCurrentTxd(txd);
    s32 ret = StreamingFn_003c7678(self, buf, model);
    StreamingFn_003a5da8(txd);
    if (animGroup != -1) {
        if (gAnimManager == NULL) {
            CAnimManager_Alloc();
        }
        StreamingFn_00225910(gAnimManager, animGroup);
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming", FUN_003c7498);
#endif

#ifdef NON_MATCHING
struct CStreamingAtomic {
    u8 m_pad00[0x28];
    s16 m_modelIndex;
};

void* CStreaming_SetAtomicModelIndex(void* atomic, s32 modelIndex) {
    CStreamingAtomic* atom = static_cast<CStreamingAtomic*>(atomic);
    if (atom->m_modelIndex == -1) {
        atom->m_modelIndex = static_cast<s16>(modelIndex);
    }
    return atomic;
}
#else
void* CStreaming_SetAtomicModelIndex(void* atomic, s32 modelIndex) {
    if (*(s16*)((u8*)atomic + 0x28) == -1) {
        *(s16*)((u8*)atomic + 0x28) = modelIndex;
    }
    return atomic;
}
#endif

} // extern "C"
