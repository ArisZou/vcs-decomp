#include "CStreaming.h"
#include "CPool.h"
#include "CModelInfo.h"
#include "CPed.h"
#include "CObject.h"
#include "CWorld.h"
#include "CCutsceneMgr.h"
#include "RwTexture.h"
#include "CTheZones.h"

extern "C" {
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern u8** ms_modelInfoPtrs __asm__("D_00486518");
    extern s32* TheZones __asm__("D_00488C60");
    extern s32 CGame_currLevel __asm__("D_004CD118");
    extern u16 gStreaming2_004CD444 __asm__("D_004CD444");
    extern void* pWorldLevel __asm__("D_0048F4F8");
    extern void* gStreaming2_0048F4FC __asm__("D_0048F4FC");
    extern CCutsceneMgr* gGameState __asm__("D_0048F820");
    extern s32 gStreaming2_004CD5AC __asm__("D_004CD5AC");
    extern s32 CGame_currArea __asm__("D_00489F7C");
    extern s32 gStreaming2_0048A014 __asm__("D_0048A014");
    extern char* gStreaming2_0048A048[] __asm__("D_0048A048");
    extern char* gStreaming2_0048A090[] __asm__("D_0048A090");
    extern s32* gStreamingInfo __asm__("D_0048A9A0");
    extern s32 gStreaming2_0048A9AC __asm__("D_0048A9AC");
    extern s32 gStreaming2_0048800C __asm__("D_0048800C");
    extern CPool* ms_pPedPool __asm__("D_00487A94");
    extern CPool* ms_pObjectPool __asm__("D_00487AA4");
    extern CPool* CTxdStore_ms_pTxdPool __asm__("D_00489ECC");
    extern void* gAnimManager __asm__("D_0048F048");
    extern u8 gStreamingHeap[] __asm__("D_0051F420");
    extern s32 gStreaming2_00749130[] __asm__("D_00749130");
    extern char gStreaming2_00487408[] __asm__("D_00487408");
    extern char gStreaming2_004BD9C8[] __asm__("D_004BD9C8");
    extern char gStreaming2_004BD9D0[] __asm__("D_004BD9D0");
    extern char gStreaming2_004BD9D8[] __asm__("D_004BD9D8");
    extern char gStreaming2_004BD9E8[] __asm__("D_004BD9E8");
    extern char gStreaming2_004BD9F0[] __asm__("D_004BD9F0");
    extern char gStreaming2_004BD9F8[] __asm__("D_004BD9F8");
    extern char gStreaming2_004BDA00[] __asm__("D_004BDA00");
    extern char gStreaming2_004BDA18[] __asm__("D_004BDA18");
    extern char gStreaming2_004BDA28[] __asm__("D_004BDA28");
    extern char gStreaming2_004BDA38[] __asm__("D_004BDA38");
    extern char gStreaming2_004BDA40[] __asm__("D_004BDA40");
    extern char gStreaming2_004BDA50[] __asm__("D_004BDA50");
    extern char gStreaming2_004BDA58[] __asm__("D_004BDA58");
    extern char gStreaming2_004BDA60[] __asm__("D_004BDA60");
    extern char gStreaming2_004BDA68[] __asm__("D_004BDA68");
    extern char gStreaming2_004BDA70[] __asm__("D_004BDA70");
    extern char gStreaming2_004BDA80[] __asm__("D_004BDA80");
    extern char gStreaming2_004BDA88[] __asm__("D_004BDA88");
    extern char gStreaming2_004BDA98[] __asm__("D_004BDA98");
    extern char gStreaming2_004BDAA0[] __asm__("D_004BDAA0");

    CStreamingRequest* Streaming2Fn_003c6478(void* mem, s32 model, s32 size) __asm__("FUN_003c6478");
    void Streaming2Fn_003c6510(CStreamingRequest* req, s32 flags) __asm__("FUN_003c6510");
    CStreamingInfo* Streaming2Fn_003c66b0(CStreaming* self, s32 id) __asm__("FUN_003c66b0");
    s32 Streaming2Fn_003c6700(CStreaming* self, s32 id) __asm__("FUN_003c6700");
    s32 Streaming2Fn_003c6710(CStreaming* self, s32 id) __asm__("FUN_003c6710");
    s32 Streaming2Fn_003c6720(CStreaming* self, s32 id) __asm__("FUN_003c6720");
    s32 Streaming2Fn_003c6738(CStreaming* self, s32 id) __asm__("FUN_003c6738");
    void Streaming2Fn_003c6780(CStreaming* self, s32 model) __asm__("FUN_003c6780");
    void* Streaming2Fn_003c6c70(CStreaming* self) __asm__("FUN_003c6c70");
    s32 Streaming2Fn_003c7048(CStreaming* self, s32 bBlocking, s32 bPriority) __asm__("FUN_003c7048");
    void Streaming2Fn_003c7488(CStreaming* self, s32 id, s32 size) __asm__("FUN_003c7488");
    void Streaming2Fn_003c7660(void* clump, s32 model) __asm__("FUN_003c7660");
    s32 CStreaming_ConvertModelBuffer(CStreaming* self, void* buf, s32 model) __asm__("FUN_003c7678");
    s32 CStreaming_ConvertTxdBufferThunk(CStreaming* self, s32 model, void* buf) __asm__("FUN_003c7918");
    s32 CStreaming_ConvertTxdBufferThunk(CStreaming* self, s32 model, void* buf) __asm__("FUN_003c7918");
    s32 CStreaming_ConvertTxdBuffer(CStreaming* self, void* buf, s32 model) __asm__("FUN_003c7940");
    s32 CStreaming_ConvertTxdBuffer(CStreaming* self, void* buf, s32 model) __asm__("FUN_003c7940");
    s32 CStreaming_ConvertColBufferThunk(CStreaming* self, s32 model, void* buf) __asm__("FUN_003c79a8");
    s32 CStreaming_ConvertColBufferThunk(CStreaming* self, s32 model, void* buf) __asm__("FUN_003c79a8");
    s32 CStreaming_ConvertColBuffer(CStreaming* self, void* buf, s32 model) __asm__("FUN_003c79d0");
    s32 CStreaming_ConvertColBuffer(CStreaming* self, void* buf, s32 model) __asm__("FUN_003c79d0");
    s32 CStreaming_ConvertAnimBufferThunk(CStreaming* self, s32 model, void* buf) __asm__("FUN_003c7ad8");
    s32 CStreaming_ConvertAnimBufferThunk(CStreaming* self, s32 model, void* buf) __asm__("FUN_003c7ad8");
    s32 CStreaming_ConvertAnimBuffer(CStreaming* self, void* buf, s32 model) __asm__("FUN_003c7b28");
    s32 CStreaming_ConvertAnimBuffer(CStreaming* self, void* buf, s32 model) __asm__("FUN_003c7b28");
    void CStreaming_FlushRequestList(CStreaming* self) __asm__("FUN_003c7c58");
    void CStreaming_FlushRequestList(CStreaming* self) __asm__("FUN_003c7c58");
    s32 CStreaming_AreDependenciesLoaded(CStreaming* self, s32 model) __asm__("FUN_003c7d00");
    s32 CStreaming_AreDependenciesLoaded(CStreaming* self, s32 model) __asm__("FUN_003c7d00");
    void CStreaming_RequestModelDependencies(CStreaming* self, s32 model) __asm__("FUN_003c7df8");
    void CStreaming_RequestModelDependencies(CStreaming* self, s32 model) __asm__("FUN_003c7df8");
    void CStreaming_RequestModel(CStreaming* self, s32 model, u32 flags, const char* name) __asm__("FUN_003c7ed8");
    void CStreaming_RequestModel(CStreaming* self, s32 model, u32 flags, const char* name) __asm__("FUN_003c7ed8");
    void CStreaming_RequestSpecialModel(CStreaming* self, s32 model, const char* name, u32 flags) __asm__("FUN_003c81b0");
    void CStreaming_RemoveModel(CStreaming* self, s32 model) __asm__("FUN_003c8618");
    void CStreaming_RemoveModel(CStreaming* self, s32 model) __asm__("FUN_003c8618");
    void CStreaming_RemoveAllUnusedModels(CStreaming* self) __asm__("FUN_003c88e0");
    void CStreaming_RemoveAllUnusedModels(CStreaming* self) __asm__("FUN_003c88e0");
    void CStreaming_LoadSceneCollision(CStreaming* self, void* pos) __asm__("FUN_003c89c0");
    void CStreaming_LoadSceneCollision(CStreaming* self, void* pos) __asm__("FUN_003c89c0");
    void CStreaming_LoadScene(CStreaming* self, void* pos) __asm__("FUN_003c8a00");
    void CStreaming_LoadScene(CStreaming* self, void* pos) __asm__("FUN_003c8a00");
    s32 CStreaming_IsTxdUsedByRequestedModels(CStreaming* self, s32 txd) __asm__("FUN_003c8b48");
    s32 CStreaming_IsTxdUsedByRequestedModels(CStreaming* self, s32 txd) __asm__("FUN_003c8b48");
    s32 CStreaming_AreAnimsUsedByRequestedModels(CStreaming* self, s32 animGroup) __asm__("FUN_003c8bc8");
    s32 CStreaming_AreAnimsUsedByRequestedModels(CStreaming* self, s32 animGroup) __asm__("FUN_003c8bc8");
    void Streaming2Fn_003c8ca8(CStreaming* self) __asm__("FUN_003c8ca8");
    s32 CStreaming_AddToLoadedVehiclesList(CStreaming* self, s32 model) __asm__("FUN_003c8cd8");
    s32 CStreaming_AddToLoadedVehiclesList(CStreaming* self, s32 model) __asm__("FUN_003c8cd8");
    s32 CStreaming_FindFreeVehicleSlot(CStreaming* self) __asm__("FUN_003c8f28");
    s32 CStreaming_FindFreeVehicleSlot(CStreaming* self) __asm__("FUN_003c8f28");
    s32 CStreaming_RemoveLoadedVehicle(CStreaming* self) __asm__("FUN_003c8f60");
    s32 CStreaming_RemoveLoadedVehicle(CStreaming* self) __asm__("FUN_003c8f60");
    s32 Streaming2Fn_003c9080(CStreaming* self, s32 idx) __asm__("FUN_003c9080");
    void CStreaming_StreamZoneCar(CStreaming* self, void* pos) __asm__("FUN_003c9090");
    void CStreaming_StreamZoneCar(CStreaming* self, void* pos) __asm__("FUN_003c9090");
    void CStreaming_StreamVehiclesAndPeds(CStreaming* self) __asm__("FUN_003c90e8");
    void Streaming2Fn_003c95d0(CStreaming* self, void* pos) __asm__("FUN_003c95d0");
    s32 Streaming2Fn_003c9de8(CStreaming* self, u32 flags) __asm__("FUN_003c9de8");
    void Streaming2Fn_003cb1d0(CStreaming* self) __asm__("FUN_003cb1d0");
    void Streaming2Fn_003cb760(CStreaming* self, s32 size) __asm__("FUN_003cb760");
    void Streaming2Fn_003cbb98(s32 animGroup, u32 flags) __asm__("FUN_003cbb98");
    void Streaming2Fn_003cbc38(s16 txd, u32 flags) __asm__("FUN_003cbc38");
    void Streaming2Fn_003cbd20(void) __asm__("FUN_003cbd20");

    void Streaming2Fn_0010cd48(s32 colIndex, void* data, void* buf) __asm__("FUN_0010cd48");
    void Streaming2Fn_0010ce80(s32 colIndex) __asm__("FUN_0010ce80");
    void Streaming2Fn_0010d138(void* pos, s32 arg) __asm__("FUN_0010d138");
    void Streaming2Fn_00108e98(void* obj) __asm__("FUN_00108e98");
    s32 Streaming2Fn_00131708(void* ped) __asm__("FUN_00131708");
    void Streaming2Fn_001754c0(void* dir, const char* name, u32* outPos, s32* outSize) __asm__("FUN_001754c0");
    void CWorld_Remove(void* ped, s32 arg) __asm__("FUN_0018fa50");
    void CWorld_RemoveReferencesToDeletedObject(void* ped) __asm__("FUN_00196940");
    void* Streaming2Fn_001a7ce8(u32 hash, s32 arg) __asm__("FUN_001a7ce8");
    void Streaming2Fn_001ce9d8(CBaseModelInfo* mi, const char* name) __asm__("FUN_001ce9d8");
    void Streaming2Fn_001cea30(CBaseModelInfo* mi) __asm__("FUN_001cea30");
    void Streaming2Fn_001cea40(CBaseModelInfo* mi) __asm__("FUN_001cea40");
    void Streaming2Fn_001cea60(CBaseModelInfo* mi) __asm__("FUN_001cea60");
    void Streaming2Fn_001ceb60(CBaseModelInfo* mi, const char* name) __asm__("FUN_001ceb60");
    s32 Streaming2Fn_001ffad8(void* veh) __asm__("FUN_001ffad8");
    s32 IsPedPlayer(void* veh) __asm__("FUN_0020c310");
    void Streaming2Fn_00220730(s32 imageId, u32 offset, s32 arg) __asm__("FUN_00220730");
    void Streaming2Fn_002208d0(s32 handle) __asm__("FUN_002208d0");
    s32 Streaming2Fn_002213d0(s32 imageId, void* buf, s32 size, u32 prio, s32 a, s32 b) __asm__("FUN_002213d0");
    void Streaming2Fn_00221540(s32 handle, const char* name) __asm__("FUN_00221540");
    void Streaming2Fn_00225378(void* animMgr) __asm__("FUN_00225378");
    void Streaming2Fn_00225610(void* animMgr, s32 animGroup) __asm__("FUN_00225610");
    void Streaming2Fn_00225888(void* animMgr, s32 animGroup) __asm__("FUN_00225888");
    void Streaming2Fn_002259a8(void* animMgr, s32 animGroup, void* data, void* buf) __asm__("FUN_002259a8");
    void Streaming2Fn_0023c188(void* obj, void* pos) __asm__("FUN_0023c188");
    s32 Streaming2Fn_00241a80(void* obj, s32 model, s32 arg) __asm__("FUN_00241a80");
    void FindPlayerCoors(void* outPos) __asm__("FUN_0024a150");
    CPed* FindPlayerPed(void) __asm__("FUN_0024a430");
    void Streaming2Fn_0025add8(void* veh) __asm__("FUN_0025add8");
    void Streaming2Fn_002bca70(void* heap, void* ptr, s32 size, s32 flag) __asm__("FUN_002bca70");
    void CSimpleAllocator_SetNodeLock(void* heap, void* ptr, s32 flag) __asm__("FUN_002bcf88");
    void* AllocMemory(s32 size) __asm__("FUN_002bd148");
    void RpClumpForAllAtomics(void* clump, void (*cb)(void*, s32), s32 model) __asm__("FUN_002c01f8");
    void* Streaming2Fn_00324a50(void* hdr, void* buf, s32 arg) __asm__("FUN_00324a50");
    void Streaming2Fn_003606c8(void) __asm__("FUN_003606c8");
    u32 CKeyGen_GetUppercaseKey(const char* str) __asm__("FUN_00366480");
    s32 CTheZones_GetLevelFromPosition(s32* islandPtr) __asm__("FUN_00367880");
    void CTheZones_GetZoneInfoForTimeOfDay(s32* islandPtr, void* pos, void* outZone) __asm__("FUN_00368260");
    s32 CTxdStore_FindTxdSlot(const char* name) __asm__("FUN_003a5830");
    void Streaming2Fn_003a5a30(s32 txdIndex) __asm__("FUN_003a5a30");
    void Streaming2Fn_003a5b98(s32 txdIndex) __asm__("FUN_003a5b98");
    void Streaming2Fn_003a5da8(s32 txdIndex) __asm__("FUN_003a5da8");
    void Streaming2Fn_003a5f60(void* buf, s32 txdIndex) __asm__("FUN_003a5f60");
    s32 Streaming2Fn_003aada0(void* wanted) __asm__("FUN_003aada0");
    s32 Streaming2Fn_003aadb0(void* wanted) __asm__("FUN_003aadb0");
    s32 Streaming2Fn_003aade8(void* wanted) __asm__("FUN_003aade8");
    s32 Streaming2Fn_003aae20(void* wanted) __asm__("FUN_003aae20");
    s32 Streaming2Fn_003aae58(void* wanted) __asm__("FUN_003aae58");
    void Streaming2Fn_003b6b20(void* obj, s32 arg) __asm__("FUN_003b6b20");
    s32 Streaming2Fn_00432788(void* zone) __asm__("FUN_00432788");
    s32 Streaming2Fn_00432b38(s32 group) __asm__("FUN_00432b38");
    void Streaming2Fn_00432e90(s32 model, s32 a, s32 b) __asm__("FUN_00432e90");
    void Streaming2Fn_00432f08(s32 model) __asm__("FUN_00432f08");
    void CAnimManager_Alloc(void) __asm__("FUN_0046fe00");
    void* CMenuManager_GetInstance(void) __asm__("FUN_00471400");
    void CWorldLevel_Alloc(void) __asm__("FUN_00471458");
    void Streaming2Fn_004714a0(void) __asm__("FUN_004714a0");
    void CGameState_Alloc(void) __asm__("FUN_00472cf8");
    void Streaming2Fn_00476968(const char* fmt, s32 arg) __asm__("FUN_00476968");
    u32 Streaming2Fn_0047ebf8(void* list) __asm__("FUN_0047ebf8");
}

static inline u8* GetModelInfo(s32 id) {
    return (id < ms_numModelInfos) ? ms_modelInfoPtrs[id] : NULL;
}

extern "C" {

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CStreaming_ConvertModelBuffer(CStreaming* self, void* buf, s32 model) {
    CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
    CStreamingInfo* info = Streaming2Fn_003c66b0(self, model);
    CStreamingBufferHeader* hdr = static_cast<CStreamingBufferHeader*>(buf);
    if (hdr->m_magic == 0x6d646c) {
        u32 size = static_cast<u32>(info->m_size << 11);
        if (size >= hdr->m_size && size >= hdr->m_pointerOffset &&
            size >= hdr->m_pointerOffset + hdr->m_pointerCount * 4) {
            CStreamingBufferTag tag;
            tag.m_magic = 0x6d646c;
            tag.m_flags = 0;
            void* data = Streaming2Fn_00324a50(&tag, buf, 0);
            tag.m_data = data;
            mi->LoadModel(data, buf);
            RwObject* rwObject = static_cast<RwObject*>(mi->GetRwObject());
            if (rwObject->type == 2) {
                RpClumpForAllAtomics(static_cast<RwObject*>(mi->GetRwObject()), Streaming2Fn_003c7660, model);
            } else {
                rwObject = static_cast<RwObject*>(mi->GetRwObject());
                if (rwObject->type == 1) {
                    Streaming2Fn_003c7660(static_cast<RwObject*>(mi->GetRwObject()), model);
                }
            }
            mi->GetRwObject();
            Streaming2Fn_001cea40(mi);
            Streaming2Fn_001cea40(mi);
            Streaming2Fn_001cea60(mi);
            s32 animGroup = mi->GetAnimFileIndex();
            if (animGroup != -1) {
                if (gAnimManager == NULL) {
                    CAnimManager_Alloc();
                }
                Streaming2Fn_00225888(gAnimManager, mi->GetAnimFileIndex());
            }
            u8* base = static_cast<u8*>(buf);
            u32* ptrs = reinterpret_cast<u32*>(base + hdr->m_pointerOffset);
            u32* end = ptrs + hdr->m_pointerCount;
            for (u32* p = ptrs; p != end; p++) {
                u32 off = *p;
                if (off < 0x20 || off >= hdr->m_dataSize) {
                    *p = 0;
                } else {
                    u8* target = *reinterpret_cast<u8**>(base + off);
                    if (target < reinterpret_cast<u8*>(hdr + 1) || target >= base + hdr->m_dataSize) {
                        *p = 0;
                    }
                }
            }
            Streaming2Fn_002bca70(gStreamingHeap, buf, hdr->m_size, 0);
            CSimpleAllocator_SetNodeLock(gStreamingHeap, buf, 1);
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming2", FUN_003c7678);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CStreaming_ConvertTxdBufferThunk(CStreaming* self, s32 model, void* buf) {
    return CStreaming_ConvertTxdBuffer(self, buf, model);
}
#else
s32 CStreaming_ConvertTxdBufferThunk(CStreaming* self, s32 model, void* buf) {
    return CStreaming_ConvertTxdBuffer(self, buf, model);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CStreaming_ConvertTxdBuffer(CStreaming* self, void* buf, s32 model) {
    CStreamingBufferHeader* hdr = static_cast<CStreamingBufferHeader*>(buf);
    Streaming2Fn_002bca70(gStreamingHeap, buf, hdr->m_size, 0);
    Streaming2Fn_003a5f60(buf, Streaming2Fn_003c6710(self, model));
    return 1;
}
#else
s32 CStreaming_ConvertTxdBuffer(CStreaming* self, void* buf, s32 model) {
    Streaming2Fn_002bca70(gStreamingHeap, buf, *(s32*)((u8*)buf + 8), 0);
    Streaming2Fn_003a5f60(buf, Streaming2Fn_003c6710(self, model));
    return 1;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CStreaming_ConvertColBufferThunk(CStreaming* self, s32 model, void* buf) {
    return CStreaming_ConvertColBuffer(self, buf, model);
}
#else
s32 CStreaming_ConvertColBufferThunk(CStreaming* self, s32 model, void* buf) {
    return CStreaming_ConvertColBuffer(self, buf, model);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (scheduling diff only)
s32 CStreaming_ConvertColBuffer(CStreaming* self, void* buf, s32 model) {
    CStreamingInfo* info = Streaming2Fn_003c66b0(self, model);
    u32 size = static_cast<u32>(info->m_size << 11);
    CStreamingBufferHeader* hdr = static_cast<CStreamingBufferHeader*>(buf);
    u32 magic = hdr->m_magic;
    if (magic == 0x636f6c32) {
        if (size < hdr->m_size) {
            return 0;
        }
        if (size < hdr->m_pointerOffset) {
            return 0;
        }
        if (size < hdr->m_pointerOffset + hdr->m_pointerCount * 4) {
            return 0;
        }
        CStreamingBufferTag tag;
        tag.m_magic = magic;
        tag.m_flags = 0;
        void* data = Streaming2Fn_00324a50(&tag, buf, 0);
        tag.m_data = data;
        Streaming2Fn_0010cd48(Streaming2Fn_003c6700(self, model), data, buf);
        Streaming2Fn_002bca70(gStreamingHeap, buf, hdr->m_size, 0);
        CSimpleAllocator_SetNodeLock(gStreamingHeap, buf, 1);
        return 1;
    }
    return 0;
}
#else
asm(".align 3");
INCLUDE_ASM("asm/nonmatchings/streaming2", FUN_003c79d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CStreaming_ConvertAnimBufferThunk(CStreaming* self, s32 model, void* buf) {
    CStreaming_ConvertAnimBuffer(self, buf, model);
    if (gAnimManager == NULL) {
        CAnimManager_Alloc();
    }
    Streaming2Fn_00225378(gAnimManager);
    return 1;
}
#else
s32 CStreaming_ConvertAnimBufferThunk(CStreaming* self, s32 model, void* buf) {
    CStreaming_ConvertAnimBuffer(self, buf, model);
    if (gAnimManager == NULL) {
        CAnimManager_Alloc();
    }
    Streaming2Fn_00225378(gAnimManager);
    return 1;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (scheduling diff only)
s32 CStreaming_ConvertAnimBuffer(CStreaming* self, void* buf, s32 model) {
    CStreamingInfo* info = Streaming2Fn_003c66b0(self, model);
    u32 size = static_cast<u32>(info->m_size << 11);
    CStreamingBufferHeader* hdr = static_cast<CStreamingBufferHeader*>(buf);
    u32 magic = hdr->m_magic;
    if (magic == 0x616e696d) {
        if (size < hdr->m_size) {
            return 0;
        }
        if (size < hdr->m_pointerOffset) {
            return 0;
        }
        if (size < hdr->m_pointerOffset + hdr->m_pointerCount * 4) {
            return 0;
        }
        CStreamingBufferTag tag;
        tag.m_magic = magic;
        tag.m_flags = 0;
        void* data = Streaming2Fn_00324a50(&tag, buf, 0);
        tag.m_data = data;
        if (gAnimManager == NULL) {
            CAnimManager_Alloc();
        }
        void* animMgr = gAnimManager;
        s32 animGroup = Streaming2Fn_003c6720(self, model);
        Streaming2Fn_002259a8(animMgr, animGroup, data, buf);
        Streaming2Fn_002bca70(gStreamingHeap, buf, hdr->m_size, 0);
        CSimpleAllocator_SetNodeLock(gStreamingHeap, buf, 1);
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming2", FUN_003c7b28);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CStreaming_FlushRequestList(CStreaming* self) {
    CStreamingRequest* sentinel = &self->m_requestList;
    CStreamingRequest* req = sentinel->m_next;
    while (req != sentinel) {
        if (req->m_modelIndex != -1) {
            CStreamingInfo* info = Streaming2Fn_003c66b0(self, req->m_modelIndex);
            if (info->m_loadState == 3 && (info->m_flags & 0x83) == 0) {
                Streaming2Fn_003c66b0(self, req->m_modelIndex)->m_loadState = 0;
                req->m_modelIndex = -1;
                Streaming2Fn_002208d0(req->m_requestHandle);
            }
        }
        req = req->m_next;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming2", FUN_003c7c58);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CStreaming_AreDependenciesLoaded(CStreaming* self, s32 model) {
    if (model < 0 || model >= self->m_txdOffset) {
        return 1;
    }
    CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
    s16 txd = mi->GetTxdSlot();
    if (txd != -1) {
        CStreamingInfo* txdInfo = Streaming2Fn_003c66b0(self, self->m_txdOffset + txd);
        if (txdInfo != NULL && txdInfo->m_size != 0) {
            if (Streaming2Fn_003c6738(self, self->m_txdOffset + txd) == 0) {
                return 0;
            }
        }
    }
    s32 animGroup = mi->GetAnimFileIndex();
    if (animGroup != -1) {
        if (Streaming2Fn_003c6738(self, self->m_animOffset + animGroup) == 0) {
            return 0;
        }
    }
    return 1;
}
#else
s32 CStreaming_AreDependenciesLoaded(CStreaming* self, s32 model) {
    if (model < 0 || model >= self->m_txdOffset) {
        return 1;
    }
    u8* mi = GetModelInfo(model);
    s16 txd = *(s16*)(mi + 0x1E);
    if (txd != -1) {
        CStreamingInfo* txdInfo = Streaming2Fn_003c66b0(self, self->m_txdOffset + txd);
        if (txdInfo != NULL && txdInfo->m_size != 0) {
            if (Streaming2Fn_003c6738(self, self->m_txdOffset + txd) == 0) {
                return 0;
            }
        }
    }
    s32 animGroup = (*(s32 (**)(u8*))(*(s32*)(mi + 0x24) + 0x28))(mi);
    if (animGroup != -1) {
        if (Streaming2Fn_003c6738(self, self->m_animOffset + animGroup) == 0) {
            return 0;
        }
    }
    return 1;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CStreaming_RequestModelDependencies(CStreaming* self, s32 model) {
    if (model < self->m_txdOffset) {
        CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
        s16 txd = mi->GetTxdSlot();
        if (txd != -1) {
            CStreamingInfo* info = Streaming2Fn_003c66b0(self, model);
            Streaming2Fn_003cbc38(txd, info->m_flags);
        }
        s32 animGroup = mi->GetAnimFileIndex();
        if (animGroup != -1) {
            CStreamingInfo* info = Streaming2Fn_003c66b0(self, model);
            Streaming2Fn_003cbb98(animGroup, (info->m_flags & 0x20) | 4);
        }
    }
}
#else
void CStreaming_RequestModelDependencies(CStreaming* self, s32 model) {
    if (model < self->m_txdOffset) {
        u8* mi = GetModelInfo(model);
        s16 txd = *(s16*)(mi + 0x1E);
        if (txd != -1) {
            CStreamingInfo* info = Streaming2Fn_003c66b0(self, model);
            Streaming2Fn_003cbc38(txd, info->m_flags);
        }
        s32 animGroup = (*(s32 (**)(u8*))(*(s32*)(mi + 0x24) + 0x28))(mi);
        if (animGroup != -1) {
            CStreamingInfo* info = Streaming2Fn_003c66b0(self, model);
            Streaming2Fn_003cbb98(animGroup, (info->m_flags & 0x20) | 4);
        }
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CStreaming_RequestModel(CStreaming* self, s32 model, u32 flags, const char* name) {
    if (model < self->m_txdOffset) {
        if (pWorldLevel == NULL) {
            CWorldLevel_Alloc();
        }
        CWorldLevel* level = static_cast<CWorldLevel*>(pWorldLevel);
        if (level->m_pWrldImage != NULL) {
            if (pWorldLevel == NULL) {
                CWorldLevel_Alloc();
            }
            level = static_cast<CWorldLevel*>(pWorldLevel);
            if (Streaming2Fn_00241a80(level, model, 0) != 0) {
                return;
            }
        }
    }
    CStreamingInfo* info = Streaming2Fn_003c66b0(self, model);
    if (info != NULL && info->m_size != 0) {
        if (info->m_next != NULL) {
            info->m_next->m_prev = info->m_prev;
            info->m_prev->m_next = info->m_next;
            info->m_next = NULL;
            if ((flags & 0x83) == 0) {
                CStreamingInfo* loadedEnd = &self->m_loadedListEnd;
                CStreamingInfo* prev = loadedEnd->m_prev;
                info->m_next = loadedEnd;
                info->m_prev = prev;
                prev->m_next = info;
                loadedEnd->m_prev = info;
            }
        }
        info->m_flags |= static_cast<u8>(flags);
        if (info->m_loadState == 0) {
            info->m_flags = (info->m_flags & 0xD7) | static_cast<u8>(flags);
            info->m_loadState = 3;
            if (Streaming2Fn_0047ebf8(&self->m_requestList) >= 0x33) {
                Streaming2Fn_003c9de8(self, 0x83);
            }
            s32 byteSize = info->m_size << 11;
            Streaming2Fn_003cb760(self, byteSize);
            CStreamingRequest* req = Streaming2Fn_003c6478(AllocMemory(0x18), model, byteSize);
            s32 imageId = self->m_imageId;
            Streaming2Fn_00220730(imageId, info->m_position << 11, 0);
            u32 prio = ((flags & 0x20) != 0);
            if (model >= self->m_colOffset && model < self->m_animOffset && prio == 0) {
                prio = 500;
            }
            s32 handle = Streaming2Fn_002213d0(imageId, req->m_buffer, byteSize, prio, 0, 1);
            if (name == NULL) {
                if (model < self->m_txdOffset) {
                    Streaming2Fn_00221540(handle, gStreaming2_004BD9C8);
                } else if (model < self->m_colOffset) {
                    Streaming2Fn_00221540(handle, gStreaming2_004BD9D0);
                } else if (model < self->m_animOffset) {
                    Streaming2Fn_00221540(handle, gStreaming2_004BD9D8);
                } else {
                    Streaming2Fn_00221540(handle, gStreaming2_004BD9E8);
                }
            } else {
                Streaming2Fn_00221540(handle, name);
            }
            req->m_requestHandle = handle;
            CStreamingRequest* requestList = &self->m_requestList;
            CStreamingRequest* prev = requestList->m_prev;
            req->m_next = requestList;
            req->m_prev = prev;
            prev->m_next = req;
            requestList->m_prev = req;
        }
        CStreaming_RequestModelDependencies(self, model);
    }
}
#else
asm(".align 3");
INCLUDE_ASM("asm/nonmatchings/streaming2", FUN_003c7ed8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CStreaming_RequestSpecialModel(CStreaming* self, s32 model, const char* name, u32 flags) {
    CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
    u32 nameHash = CKeyGen_GetUppercaseKey(name);
    u32 playerHash = CKeyGen_GetUppercaseKey(gStreaming2_00487408);
    u32 csplrHash = CKeyGen_GetUppercaseKey(gStreaming2_004BD9F0);
    if (nameHash == csplrHash) {
        for (s32 i = 0; *gStreaming2_0048A090[i] != '\0'; i++) {
            if (playerHash == CKeyGen_GetUppercaseKey(gStreaming2_0048A048[i])) {
                name = gStreaming2_0048A090[i];
                break;
            }
        }
    }
    u32 finalHash = CKeyGen_GetUppercaseKey(name);
    if (finalHash == mi->m_hashKey) {
        CStreaming_RequestModel(self, model, flags, NULL);
        return;
    }
    for (char** p = gStreaming2_0048A048; **p != '\0'; p++) {
        if (finalHash == CKeyGen_GetUppercaseKey(*p)) {
            CStreaming_RequestModel(self, model, flags, NULL);
            return;
        }
    }
    if (mi->m_refCount > 0) {
        for (s32 i = ms_pPedPool->m_nSize - 1; i != -1 && mi->m_refCount > 0; i--) {
            CPed* ped = ms_pPedPool->GetSlot<CPed>(i, 0xD20);
            if (ped != NULL && ped->m_nModelIndex == model &&
                ped->IsPlayer() == 0 && Streaming2Fn_001ffad8(ped) != 0) {
                Streaming2Fn_0025add8(ped);
            }
        }
        for (s32 i = ms_pObjectPool->m_nSize - 1; i != -1 && mi->m_refCount > 0; i--) {
            CObject* obj = ms_pObjectPool->GetSlot<CObject>(i, 0x220);
            if (obj != NULL && obj->m_nModelIndex == model && obj->CanBeDeleted()) {
                CWorld_Remove(obj, 1);
                CWorld_RemoveReferencesToDeletedObject(obj);
                obj->DestroyEntity(3);
            }
        }
    }
    u32 oldHash = mi->m_hashKey;
    Streaming2Fn_001ceb60(mi, name);
    CBaseModelInfo* oldMi = CModelInfo::GetModelInfoFromHashKey(oldHash, NULL);
    if (oldMi != NULL) {
        s16 txd = oldMi->m_txdSlot;
        if (txd != -1) {
            TxdDef* txdDef = CTxdStore_ms_pTxdPool->GetSlot<TxdDef>(txd);
            if (txdDef->texDict != 0) {
                Streaming2Fn_003a5b98(txd);
                CStreaming_RemoveModel(self, model);
                Streaming2Fn_003a5da8(txd);
                goto lookup;
            }
        }
    }
    CStreaming_RemoveModel(self, model);
lookup:
    u32 pos;
    s32 size;
    Streaming2Fn_001754c0(Streaming2Fn_003c6c70(self), name, &pos, &size);
    Streaming2Fn_001cea30(mi);
    if (CTxdStore_FindTxdSlot(name) == -1) {
        Streaming2Fn_001ce9d8(mi, gStreaming2_004BD9F8);
    } else {
        Streaming2Fn_001ce9d8(mi, name);
    }
    self->m_aInfoForModel[model].m_position = pos;
    self->m_aInfoForModel[model].m_size = size;
    self->m_aInfoForModel[model].m_loadState = 0;
    CStreaming_RequestModel(self, model, flags, NULL);
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming2", FUN_003c81b0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3
void CStreaming_RemoveModel(CStreaming* self, s32 model) {
    for (s32 i = 0; i < 20; i++) {
        if (self->m_vehiclesLoaded[i] == model) {
            self->m_lastVehicleIndex = i;
            self->m_numVehiclesLoaded--;
            self->m_vehiclesLoaded[i] = -1;
            CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(model));
            if (mi->m_vehicleClass != -1) {
                Streaming2Fn_00432f08(model);
            }
            break;
        }
    }
    CStreamingInfo* info = Streaming2Fn_003c66b0(self, model);
    if (info->m_loadState == 0) {
        if (info->m_next != NULL) {
            info->m_next->m_prev = info->m_prev;
            info->m_prev->m_next = info->m_next;
            info->m_next = NULL;
        }
        return;
    }
    if (model >= self->m_animOffset) {
        if (CStreaming_AreAnimsUsedByRequestedModels(self, Streaming2Fn_003c6720(self, model)) != 0) {
            return;
        }
    }
    if (info->m_loadState == 1) {
        if (model < self->m_txdOffset) {
            CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
            mi->DeleteRwObject();
            Streaming2Fn_00476968(gStreaming2_004BDA00, model);
        } else if (model < self->m_colOffset) {
            Streaming2Fn_003a5a30(Streaming2Fn_003c6710(self, model));
        } else if (model < self->m_animOffset) {
            Streaming2Fn_0010ce80(Streaming2Fn_003c6700(self, model));
        } else {
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            Streaming2Fn_00225610(gAnimManager, Streaming2Fn_003c6720(self, model));
        }
        if (info->m_next != NULL) {
            info->m_next->m_prev = info->m_prev;
            info->m_prev->m_next = info->m_next;
            info->m_next = NULL;
        }
        info->m_loadState = 0;
        CStreamingInfo* reloaded = Streaming2Fn_003c66b0(self, model);
        Streaming2Fn_003c7488(self, model, reloaded->m_size * -0x800);
    } else {
        CStreamingRequest* sentinel = &self->m_requestList;
        for (CStreamingRequest* req = sentinel->m_next; req != sentinel; req = req->m_next) {
            if (req->m_modelIndex == model) {
                if (req->m_requestHandle != 0) {
                    req->m_modelIndex = -1;
                    Streaming2Fn_002208d0(req->m_requestHandle);
                    info->m_loadState = 0;
                    return;
                }
                if (req != NULL) {
                    Streaming2Fn_003c6510(req, 3);
                    info->m_loadState = 0;
                    return;
                }
                break;
            }
        }
        info->m_loadState = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming2", FUN_003c8618);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling diff only)
void CStreaming_RemoveAllUnusedModels(CStreaming* self) {
    for (s32 i = 19; i >= 0; i--) {
        Streaming2Fn_003cbd20();
    }
    for (s32 model = 400; model < self->m_txdOffset; model++) {
        if (Streaming2Fn_003c6738(self, model) != 0) {
            CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
            if (mi->GetNumRefs() == 0) {
                CStreaming_RemoveModel(self, model);
                Streaming2Fn_003c66b0(self, model)->m_flags = 0;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming2", FUN_003c88e0);
#endif

#ifdef NON_MATCHING
void CStreaming_LoadSceneCollision(CStreaming* self, void* pos) {
    Streaming2Fn_0010d138(pos, 0);
    Streaming2Fn_003c7048(self, 1, 0);
}
#else
void CStreaming_LoadSceneCollision(CStreaming* self, void* pos) {
    Streaming2Fn_0010d138(pos, 0);
    Streaming2Fn_003c7048(self, 1, 0);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CStreaming_LoadScene(CStreaming* self, void* pos) {
    s32 island = CTheZones_GetLevelFromPosition(TheZones);
    if (island == 0) {
        island = CGame_currLevel;
    }
    CGame_currLevel = island;
    if (pWorldLevel == NULL) {
        CWorldLevel_Alloc();
    }
    Streaming2Fn_0023c188(pWorldLevel, pos);
    if (gStreaming2_0048F4FC == NULL) {
        Streaming2Fn_004714a0();
    }
    Streaming2Fn_00108e98(gStreaming2_0048F4FC);
    CStreaming_FlushRequestList(self);
    gStreaming2_004CD5AC = 0;
    Streaming2Fn_003cb1d0(self);
    Streaming2Fn_003606c8();
    if (CGame_currArea == 0) {
        for (s32 i = 4; i >= 0; i--) {
            CStreaming_StreamZoneCar(self, pos);
        }
    }
    Streaming2Fn_003c95d0(self, pos);
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    if (gGameState->m_bLoaded == 0) {
        Streaming2Fn_0010d138(pos, 0);
    }
    Streaming2Fn_003c7048(self, 1, 0);
    Streaming2Fn_003b6b20(CMenuManager_GetInstance(), 0);
}
#else
asm(".align 3");
INCLUDE_ASM("asm/nonmatchings/streaming2", FUN_003c8a00);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register diff only)
s32 CStreaming_IsTxdUsedByRequestedModels(CStreaming* self, s32 txd) {
    CStreamingRequest* sentinel = &self->m_requestList;
    CStreamingRequest* req = sentinel->m_next;
    while (req != sentinel) {
        s32 model = req->m_modelIndex;
        if (model != -1 && model < self->m_txdOffset) {
            CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
            if (mi->GetTxdSlot() == txd) {
                return 1;
            }
        }
        req = req->m_next;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming2", FUN_003c8b48);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register diff only)
s32 CStreaming_AreAnimsUsedByRequestedModels(CStreaming* self, s32 animGroup) {
    CStreamingRequest* sentinel = &self->m_requestList;
    CStreamingRequest* req = sentinel->m_next;
    while (req != sentinel) {
        s32 model = req->m_modelIndex;
        if (model != -1 && model < self->m_txdOffset) {
            CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
            if (mi->GetAnimFileIndex() == animGroup) {
                return 1;
            }
        }
        req = req->m_next;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming2", FUN_003c8bc8);
#endif

void Streaming2Fn_003c8ca8(CStreaming* self) {
    self->m_numVehiclesLoaded = 0;
    self->m_lastVehicleIndex = 0;
    CStreaming_RequestModel(self, 0xCF, 1, NULL);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3
s32 CStreaming_AddToLoadedVehiclesList(CStreaming* self, s32 model) {
    if (self->m_numVehiclesLoaded < self->m_desiredNumVehiclesLoaded) {
        s32 i = 0;
        while (self->m_vehiclesLoaded[self->m_lastVehicleIndex] != -1) {
            self->m_lastVehicleIndex++;
            if (self->m_lastVehicleIndex == 20) {
                self->m_lastVehicleIndex = 0;
            }
            i++;
            if (i >= 20) {
                break;
            }
        }
    } else {
        s32 i = 0;
        s32 evict = -1;
        while (true) {
            s32 v = self->m_vehiclesLoaded[self->m_lastVehicleIndex];
            if (v != -1 && (Streaming2Fn_003c66b0(self, v)->m_flags & 0x83) == 0) {
                CBaseModelInfo* mi = CModelInfo::GetModelInfo(v);
                if (mi->GetNumRefs() == 0) {
                    evict = v;
                    break;
                }
            }
            self->m_lastVehicleIndex++;
            if (self->m_lastVehicleIndex == 20) {
                self->m_lastVehicleIndex = 0;
            }
            i++;
            if (i >= 20) {
                evict = -1;
                break;
            }
        }
        if (evict == -1) {
            s32 freeSlot = CStreaming_FindFreeVehicleSlot(self);
            if (freeSlot == -1) {
                return 0;
            }
            self->m_lastVehicleIndex = freeSlot;
        } else {
            CStreaming_RemoveModel(self, evict);
        }
    }
    self->m_numVehiclesLoaded++;
    self->m_vehiclesLoaded[self->m_lastVehicleIndex] = model;
    self->m_lastVehicleIndex++;
    if (self->m_lastVehicleIndex == 20) {
        self->m_lastVehicleIndex = 0;
    }
    CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(model));
    if (mi->m_vehicleClass != -1) {
        Streaming2Fn_00432e90(model, mi->m_vehicleClass, mi->m_frequency);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming2", FUN_003c8cd8);
#endif

#ifdef NON_MATCHING
s32 CStreaming_FindFreeVehicleSlot(CStreaming* self) {
    for (s32 i = 0; i < 20; i++) {
        if (self->m_vehiclesLoaded[i] == -1) {
            return i;
        }
    }
    return -1;
}
#else
s32 CStreaming_FindFreeVehicleSlot(CStreaming* self) {
    for (s32 i = 0; i < 20; i++) {
        if (self->m_vehiclesLoaded[i] == -1) {
            return i;
        }
    }
    return -1;
}
#endif

#ifdef NON_MATCHING
s32 CStreaming_RemoveLoadedVehicle(CStreaming* self) {
    s32 i = 0;
    do {
        self->m_lastVehicleIndex++;
        if (self->m_lastVehicleIndex == 20) {
            self->m_lastVehicleIndex = 0;
        }
        s32 model = self->m_vehiclesLoaded[self->m_lastVehicleIndex];
        i++;
        if (i >= 21) {
            return 0;
        }
        if (model != -1) {
            if ((Streaming2Fn_003c66b0(self, model)->m_flags & 0x83) == 0) {
                CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
                if (mi->GetNumRefs() <= 0) {
                    if (Streaming2Fn_003c6738(self, model) != 0) {
                        CStreaming_RemoveModel(self, model);
                        return 1;
                    }
                }
            }
        }
    } while (true);
}
#else
s32 CStreaming_RemoveLoadedVehicle(CStreaming* self) {
    s32 i = 0;
    do {
        self->m_lastVehicleIndex++;
        if (self->m_lastVehicleIndex == 20) {
            self->m_lastVehicleIndex = 0;
        }
        s32 model = self->m_vehiclesLoaded[self->m_lastVehicleIndex];
        i++;
        if (i >= 21) {
            return 0;
        }
        if (model != -1) {
            if ((Streaming2Fn_003c66b0(self, model)->m_flags & 0x83) == 0) {
                u8* mi = GetModelInfo(model);
                if (*(s16*)(mi + 0x1C) <= 0) {
                    if (Streaming2Fn_003c6738(self, model) != 0) {
                        CStreaming_RemoveModel(self, model);
                        return 1;
                    }
                }
            }
        }
    } while (true);
}
#endif

s32 Streaming2Fn_003c9080(CStreaming* self, s32 idx) {
    return self->m_vehiclesLoaded[idx];
}

#ifdef NON_MATCHING
void CStreaming_StreamZoneCar(CStreaming* self, void* pos) {
    u8 zone[80];
    CTheZones_GetZoneInfoForTimeOfDay(TheZones, pos, zone);
    s32 carGroup = Streaming2Fn_00432788(zone);
    s32 modelIndex = Streaming2Fn_00432b38(carGroup);
    CStreaming_RequestModel(self, modelIndex, 4, gStreaming2_004BDA18);
}
#else
void CStreaming_StreamZoneCar(CStreaming* self, void* pos) {
    u8 zone[80];
    CTheZones_GetZoneInfoForTimeOfDay(TheZones, pos, zone);
    s32 group = Streaming2Fn_00432788(zone);
    s32 model = Streaming2Fn_00432b38(group);
    CStreaming_RequestModel(self, model, 4, gStreaming2_004BDA18);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CStreaming_StreamVehiclesAndPeds(CStreaming* self) {
    enum {
        MI_POLICEBIKE = 0xBF,
        MI_BIKECOP = 0x77,
        MI_ENFORCER = 0xEA,
        MI_SWAT = 9,
        MI_FBICAR = 0xC1,
        MI_FBI = 10,
        MI_RHINO = 0xF6,
        MI_BARRACKS = 0xDA,
        MI_ARMY = 0x0B,
        MI_POLICEHELI = 0x105,
        MI_VICECHEE = 0xCC,
        MI_VICE1 = 0x75,
        MI_VICE2 = 0x76,
    };
    enum {
        FLAG_DONT_REMOVE = 0x01,
        FLAG_DEPENDENCY = 0x04,
    };

    // No ambient vehicle/ped streaming while recording or replaying.
    if (gStreaming2_004CD444 == 1 || gStreaming2_004CD444 == 2) {
        return;
    }

    CStreaming_RequestModel(self, MI_POLICEBIKE, FLAG_DONT_REMOVE, gStreaming2_004BDA28);
    CStreaming_RequestModel(self, MI_BIKECOP, FLAG_DONT_REMOVE, gStreaming2_004BDA38);

    if (FindPlayerPed() != NULL && Streaming2Fn_003aadb0(FindPlayerPed()->GetWanted()) != 0) {
        CStreaming_RequestModel(self, MI_ENFORCER, FLAG_DONT_REMOVE, gStreaming2_004BDA40);
        CStreaming_RequestModel(self, MI_SWAT, FLAG_DONT_REMOVE, gStreaming2_004BDA50);
    } else {
        Streaming2Fn_003c6780(self, MI_ENFORCER);
        if (Streaming2Fn_003c6738(self, MI_ENFORCER) == 0) {
            Streaming2Fn_003c6780(self, MI_SWAT);
        }
    }

    if (FindPlayerPed() != NULL && Streaming2Fn_003aade8(FindPlayerPed()->GetWanted()) != 0) {
        CStreaming_RequestModel(self, MI_FBICAR, FLAG_DONT_REMOVE, gStreaming2_004BDA58);
        CStreaming_RequestModel(self, MI_FBI, FLAG_DONT_REMOVE, gStreaming2_004BDA60);
    } else {
        Streaming2Fn_003c6780(self, MI_FBICAR);
        if (Streaming2Fn_003c6738(self, MI_FBICAR) == 0) {
            Streaming2Fn_003c6780(self, MI_FBI);
        }
    }

    if (FindPlayerPed() != NULL && Streaming2Fn_003aae20(FindPlayerPed()->GetWanted()) != 0) {
        CStreaming_RequestModel(self, MI_RHINO, FLAG_DONT_REMOVE, gStreaming2_004BDA68);
        CStreaming_RequestModel(self, MI_BARRACKS, FLAG_DONT_REMOVE, gStreaming2_004BDA70);
        CStreaming_RequestModel(self, MI_ARMY, FLAG_DONT_REMOVE, gStreaming2_004BDA80);
    } else {
        Streaming2Fn_003c6780(self, MI_BARRACKS);
        Streaming2Fn_003c6780(self, MI_RHINO);
        if (Streaming2Fn_003c6738(self, MI_BARRACKS) == 0 && Streaming2Fn_003c6738(self, MI_RHINO) == 0) {
            Streaming2Fn_003c6780(self, MI_ARMY);
        }
    }

    if (FindPlayerPed() != NULL && Streaming2Fn_003aae58(FindPlayerPed()->GetWanted()) > 0) {
        CStreaming_RequestModel(self, MI_POLICEHELI, FLAG_DONT_REMOVE, gStreaming2_004BDA88);
    } else {
        Streaming2Fn_003c6780(self, MI_POLICEHELI);
    }

    if (FindPlayerPed() != NULL && Streaming2Fn_003aada0(FindPlayerPed()->GetWanted()) != 0) {
        Streaming2Fn_003c6780(self, MI_VICE1);
        Streaming2Fn_003c6780(self, MI_VICE2);
        CStreaming_RequestModel(self, MI_VICECHEE, FLAG_DONT_REMOVE, NULL);
        if (gStreaming2_0048800C == 0 && gStreaming2_0048A9AC < 4 && gStreaming2_0048A9AC >= 0) {
            CStreaming_RequestModel(self, MI_VICE1, FLAG_DONT_REMOVE, gStreaming2_004BDA98);
            CStreaming_RequestModel(self, MI_VICE2, FLAG_DONT_REMOVE, gStreaming2_004BDA98);
        }
    } else {
        Streaming2Fn_003c6780(self, MI_VICECHEE);
        Streaming2Fn_003c6780(self, MI_VICE1);
        Streaming2Fn_003c6780(self, MI_VICE2);
    }

    if (gStreaming2_0048A014 < 0) {
        if (self->m_numVehiclesLoaded <= self->m_desiredNumVehiclesLoaded) {
            CVectorPad playerPos;
            CZoneInfo zone;
            FindPlayerCoors(&playerPos);
            CTheZones_GetZoneInfoForTimeOfDay(TheZones, &playerPos, &zone);

            s32 bestGroup = -1;
            s32 bestScore = -1;
            for (s32 i = 1; i < 13; i++) {
                if (gStreamingInfo[i] != 0 && bestScore < gStreaming2_00749130[i] &&
                    zone.carThreshold[i] != zone.carThreshold[i - 1]) {
                    bestScore = gStreaming2_00749130[i];
                    bestGroup = i;
                }
            }

            s32 model = Streaming2Fn_00432b38(bestGroup);
            if (Streaming2Fn_003c6738(self, model) == 0) {
                CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(model));
                if ((mi->m_nLevelFlags & (1 << ((CGame_currLevel - 1) & 0x1F))) != 0) {
                    CStreaming_RequestModel(self, model, FLAG_DEPENDENCY, gStreaming2_004BDAA0);
                    gStreaming2_0048A014 = 0x15E;
                }
            }
            gStreaming2_00749130[bestGroup] = 0;
        }
    } else {
        gStreaming2_0048A014--;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming2", FUN_003c90e8);
#endif

INCLUDE_ASM("asm/nonmatchings/streaming2", func_003C95C8);

}
