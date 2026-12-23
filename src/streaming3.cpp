#include "CStreaming.h"
#include "CPool.h"
#include "CVector.h"
#include "CTheZones.h"
#include "CGangs.h"
#include "CModelInfo.h"
#include "CWorld.h"
#include "CCamera.h"
#include "CPed.h"
#include "CAutomobile.h"

extern "C" {
    s32 DeleteRwObjectsInSectorList(CStreaming* self, void** list, u32 size) __asm__("FUN_003caec8");
    void DeleteAllRwObjectsInSectorList(CStreaming* self, void** list) __asm__("FUN_003cb168");
    void DeleteAllRwObjects(CStreaming* self) __asm__("FUN_003cb1d0");
    s32 RemoveUnusedTxds(CStreaming* self, u32 size) __asm__("FUN_003cb640");
    void MakeSpaceFor(CStreaming* self, u32 size) __asm__("FUN_003cb760");
    void StreamingNoOp(CStreaming* self) __asm__("FUN_003cb7d8");
    void InitStreamingInstance(CStreaming* instance) __asm__("FUN_003cb7e0");
    void ShutdownStreamingInstance(void) __asm__("FUN_003cb800");
    void CStreaming_RequestInitialPeds(void) __asm__("FUN_003cb828");
    void CStreaming_ProcessQueuedRequests(void) __asm__("FUN_003cb880");
    void CStreaming_RequestInitialVehicles(void) __asm__("FUN_003cb8a8");
    void CStreaming_RequestModelWithFlags(s32 model, u32 flags, const char* name) __asm__("FUN_003cb900");
    void CStreaming_RequestModel(s32 model, const char* name) __asm__("FUN_003cb938");
    void CStreaming_LoadRequestedModel(s32 model, const char* name, u32 flags) __asm__("FUN_003cb968");
    void CStreaming_LoadRequestedModelOffset(s32 model, const char* name, u32 flags) __asm__("FUN_003cb9a0");
    void CStreaming_Process(void) __asm__("FUN_003cb9d8");
    void CStreaming_RemoveModel(s32 model) __asm__("FUN_003cba00");
    void CStreaming_Update(void) __asm__("FUN_003cba28");
    void CStreaming_UpdateWithPriority(s32 bPriority) __asm__("FUN_003cba50");
    s32 CStreaming_GetModelStatus(s32 model) __asm__("FUN_003cba78");
    s32 CStreaming_GetModelStatusById(s32 idx) __asm__("FUN_003cbaa0");
    s32 CStreaming_GetOffsetModelStatus(s32 model) __asm__("FUN_003cbad0");
    u8 CStreaming_IsModelLoadedById(s32 idx) __asm__("FUN_003cbaf8");
    s32 CStreaming_GetStreamIndexType0(s32 idx) __asm__("FUN_003cbb20");
    s32 CStreaming_GetStreamIndexType1(s32 idx) __asm__("FUN_003cbb48");
    s32 CStreaming_GetStreamIndexType2(s32 idx) __asm__("FUN_003cbb70");
    void CStreaming_RequestModelType2(s32 idx, u32 flags) __asm__("FUN_003cbb98");
    void CStreaming_RequestModelType0(s32 idx, u32 flags) __asm__("FUN_003cbbe8");
    void CStreaming_RequestModelType1(s32 idx, u32 flags) __asm__("FUN_003cbc38");
    void CStreaming_RemoveModelType2(s32 idx) __asm__("FUN_003cbc88");
    void CStreaming_RemoveModelType1(s32 idx) __asm__("FUN_003cbcc0");
    void CStreaming_ResetRequestList(void) __asm__("FUN_003cbcf8");
    void RemoveLoadedVehicle(void) __asm__("FUN_003cbd20");
    void Streaming3Fn_003cbd50(void) __asm__("FUN_003cbd50");
    void EnableStreaming(void) __asm__("FUN_003cbd78");
    void DisableStreaming(void) __asm__("FUN_003cbda0");
    u8 Streaming3Fn_003cbdc8(s32 model) __asm__("FUN_003cbdc8");
    s32 Streaming3Fn_003cbdf8(void) __asm__("FUN_003cbdf8");
    void CStreaming_Update3c7c58(void) __asm__("FUN_003cbe10");
    void CStreaming_Update3cb7d8(void) __asm__("FUN_003cbe38");
    void CStreaming_RequestAtPos3c89c0(void* pos) __asm__("FUN_003cbe68");
    void CStreaming_RequestAtPos3c8a00(void* pos) __asm__("FUN_003cbe90");
    void CStreaming_Call3c6780(s32 model) __asm__("FUN_003cbeb8");
    void CStreaming_Call3c6890(s32 model) __asm__("FUN_003cbee0");
    void CStreaming_Call3c68f0(s32 model) __asm__("FUN_003cbf08");
    void CStreaming_Call3c68f0ByIndex(s32 idx) __asm__("FUN_003cbf30");
    void CStreaming_Call3c68f0Offset(s32 model) __asm__("FUN_003cbf60");
    void CStreaming_Call3c6ae0(s32 model) __asm__("FUN_003cbf88");
    void CStreaming_Call3c68f0FromMappedIndex(s32 idx) __asm__("FUN_003cbfb0");
    void CStreaming_Call3c6ae0Offset(s32 model) __asm__("FUN_003cbfe0");
    void CStreaming_Call3c6778(void) __asm__("FUN_003cc008");
    void Streaming3Fn_003cc030(u32 size) __asm__("FUN_003cc030");
    void Streaming3Fn_003cc058(f32* pos) __asm__("FUN_003cc058");
    void Streaming3Fn_003cc080(void) __asm__("FUN_003cc080");
    void Streaming3Fn_003cc0a8(void* pos) __asm__("FUN_003cc0a8");
    void CStreaming_LoadAllRequestedModelsStub(void) __asm__("FUN_003cc0d0");
    void Streaming3Fn_003cc0d8(void) __asm__("FUN_003cc0d8");
    void CStreaming_UnusedStub_3cc0d8(void) __asm__("FUN_003cc0e0");
    s32 CStreaming_UnusedStub_3cc0e0(s32 idx) __asm__("FUN_003cc0e8");
    void Streaming3Fn_003cc118(void) __asm__("FUN_003cc118");
    void CStreaming_SetDisableIslandLoad(s32 val) __asm__("FUN_003cc148");
    void Streaming3Fn_003cc158(s32 model, u16 nextID) __asm__("FUN_003cc158");
}

extern "C" {
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern u8** ms_modelInfoPtrs __asm__("D_00486518");
    extern CTheZones* TheZones __asm__("D_00488C60");
    extern s32 (*gStreaming3_00488014)[16];
    extern s32 gStreaming3_0048A01C __asm__("D_0048A01C");
    extern CStreaming* gStreaming3_00489FF8 __asm__("D_00489FF8");
    extern CPool* ms_pPedPool __asm__("D_00487A94");
    extern CPool* ms_pObjectPool __asm__("D_00487AA4");
    extern CPool* ms_pVehiclePool __asm__("D_00487A98");
    extern void* gAnimManager __asm__("D_0048F048");
    extern u8 gStreamingHeap[] __asm__("D_0051F420");
    extern CGangInfo CGangs_Gang[] __asm__("D_006F3CA8");

    extern char gStreaming3_004BDAB0[] __asm__("D_004BDAB0");
    extern char gStreaming3_004BDAC0[] __asm__("D_004BDAC0");
    extern char gStreaming3_004BDAC8[] __asm__("D_004BDAC8");
    extern char gStreaming3_004BDAD8[] __asm__("D_004BDAD8");
    extern char gStreaming3_004BDAE8[] __asm__("D_004BDAE8");
    extern char gStreaming3_004BDAF0[] __asm__("D_004BDAF0");
    extern char gStreaming3_004BDB20[] __asm__("D_004BDB20");
    extern char gStreaming3_004BDB30[] __asm__("D_004BDB30");

    void Streaming3Fn_003c6598(CStreaming* self) __asm__("FUN_003c6598");
    void Streaming3Fn_003c65f0(CStreaming* self) __asm__("FUN_003c65f0");
    CStreamingInfo* Streaming3Fn_003c66b0(CStreaming* self, s32 id) __asm__("FUN_003c66b0");
    s32 Streaming3Fn_003c66d0(CStreaming* self, s32 id) __asm__("FUN_003c66d0");
    s32 Streaming3Fn_003c66e0(CStreaming* self, s32 id) __asm__("FUN_003c66e0");
    s32 Streaming3Fn_003c66f0(CStreaming* self, s32 id) __asm__("FUN_003c66f0");
    s32 Streaming3Fn_003c6700(CStreaming* self, s32 id) __asm__("FUN_003c6700");
    s32 Streaming3Fn_003c6710(CStreaming* self, s32 id) __asm__("FUN_003c6710");
    s32 Streaming3Fn_003c6720(CStreaming* self, s32 id) __asm__("FUN_003c6720");
    s32 Streaming3Fn_003c6738(CStreaming* self, s32 id) __asm__("FUN_003c6738");
    void CStreaming_EnableStreaming(CStreaming* self) __asm__("FUN_003c6760");
    void CStreaming_DisableStreaming(CStreaming* self) __asm__("FUN_003c6768");
    void Streaming3Fn_003c6778(CStreaming* self) __asm__("FUN_003c6778");
    void Streaming3Fn_003c6780(CStreaming* self, s32 model) __asm__("FUN_003c6780");
    void Streaming3Fn_003c6890(CStreaming* self, s32 model) __asm__("FUN_003c6890");
    void Streaming3Fn_003c68f0(CStreaming* self, s32 model) __asm__("FUN_003c68f0");
    void Streaming3Fn_003c6ae0(CStreaming* self, s32 model) __asm__("FUN_003c6ae0");
    void Streaming3Fn_003c6c78(CStreaming* self) __asm__("FUN_003c6c78");
    s32 Streaming3Fn_003c7048(CStreaming* self, s32 bBlocking, s32 bPriority) __asm__("FUN_003c7048");
    void Streaming3Fn_003c7c58(CStreaming* self) __asm__("FUN_003c7c58");
    void Streaming3Fn_003c7ed8(CStreaming* self, s32 model, u32 flags, const char* name) __asm__("FUN_003c7ed8");
    void Streaming3Fn_003c81b0(CStreaming* self, s32 model, const char* name, u32 flags) __asm__("FUN_003c81b0");
    void Streaming3Fn_003c8618(CStreaming* self, s32 model) __asm__("FUN_003c8618");
    void Streaming3Fn_003c89c0(CStreaming* self, void* pos) __asm__("FUN_003c89c0");
    void Streaming3Fn_003c8a00(CStreaming* self, void* pos) __asm__("FUN_003c8a00");
    s32 Streaming3Fn_003c8b48(CStreaming* self, s32 txd) __asm__("FUN_003c8b48");
    s32 Streaming3Fn_003c8bc8(CStreaming* self, s32 animGroup) __asm__("FUN_003c8bc8");
    void Streaming3Fn_003c8ca8(CStreaming* self) __asm__("FUN_003c8ca8");
    s32 CStreaming_RemoveLoadedVehicle(CStreaming* self) __asm__("FUN_003c8f60");
    s32 Streaming3Fn_003c9080(CStreaming* self, s32 idx) __asm__("FUN_003c9080");

    void CWorld_Remove(void* ped, s32 arg) __asm__("FUN_0018fa50");
    s32 Streaming3Fn_001ffa80(void* veh) __asm__("FUN_001ffa80");
    s32 Streaming3Fn_00225940(void* animMgr, s32 animGroup) __asm__("FUN_00225940");
    u8* FindPlayerPed(void) __asm__("FUN_0024a430");
    void Streaming3Fn_002b33a0(void* veh) __asm__("FUN_002b33a0");
    u32 CSimpleAllocator_GetLargestFreeBlock(void* heap) __asm__("FUN_002bbb00");
    void Streaming3Fn_002e5790(u32 size, s32 flag) __asm__("FUN_002e5790");
    void CTheZones_GetZoneInfoForTimeOfDay(CTheZones* zones, const CVector* pos, CZoneInfo* outZone) __asm__("FUN_00368260");
    s32 Streaming3Fn_003a5e00(s32 txdIndex) __asm__("FUN_003a5e00");
    void Streaming3Fn_003cd710(void) __asm__("FUN_003cd710");
    s32 CVehicle_CanBeDeleted(void* ped) __asm__("FUN_003e69f0");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    s64 Streaming3Fn_00443bc8(u32 a, s32 b) __asm__("FUN_00443bc8");
    void CAnimManager_Alloc(void) __asm__("FUN_0046fe00");
    void Streaming3Fn_0047ebf8(void* list) __asm__("FUN_0047ebf8");

    void StreamZoneModels(CStreaming* self, const CVector* pos) __asm__("FUN_003c95d0");
    void RemoveCurrentZonesModels(CStreaming* self) __asm__("FUN_003c9b08");
    s32 RemoveLoadedZoneModel(CStreaming* self) __asm__("FUN_003c9c90");
    s32 RemoveUnusedRequestedModels(CStreaming* self, u32 flags) __asm__("FUN_003c9de8");
    s32 RemoveLeastUsedModel(CStreaming* self, u32 flags) __asm__("FUN_003c9f10");
    void DeleteRwObjectsBehindCamera(CStreaming* self, u32 size) __asm__("FUN_003ca188");
#ifdef NON_MATCHING
    s32 DeleteRwObjectsInSectorList(CStreaming* self, CPtrListDoubleLink* list, u32 size) __asm__("FUN_003caec8");
#else
    s32 DeleteRwObjectsInSectorList(CStreaming* self, void** list, u32 size) __asm__("FUN_003caec8");
#endif
    s32 DeleteRwObjectsNotInFrustumInSectorList(CStreaming* self, CPtrListDoubleLink* list, u32 size) __asm__("FUN_003cb010");
#ifdef NON_MATCHING
    void DeleteAllRwObjectsInSectorList(CStreaming* self, CPtrListDoubleLink* list) __asm__("FUN_003cb168");
#else
    void DeleteAllRwObjectsInSectorList(CStreaming* self, void** list) __asm__("FUN_003cb168");
#endif
#ifdef NON_MATCHING
    void DeleteAllRwObjects(CStreaming* self) __asm__("FUN_003cb1d0");
#else
    void DeleteAllRwObjects(CStreaming* self) __asm__("FUN_003cb1d0");
#endif
    void DeleteRwObjectsAfterDeath(CStreaming* self, const CVector* pos) __asm__("FUN_003cb2c8");
    void RemoveAllUnusedModels(CStreaming* self) __asm__("FUN_003cb4d0");
#ifdef NON_MATCHING
    s32 RemoveUnusedTxds(CStreaming* self, u32 size) __asm__("FUN_003cb640");
    void MakeSpaceFor(CStreaming* self, u32 size) __asm__("FUN_003cb760");
#else
    s32 RemoveUnusedTxds(CStreaming* self, u32 size) __asm__("FUN_003cb640");
    void MakeSpaceFor(CStreaming* self, u32 size) __asm__("FUN_003cb760");
#endif
#ifdef NON_MATCHING
    void StreamingNoOp(CStreaming* self) __asm__("FUN_003cb7d8");
    void InitStreamingInstance(CStreaming* instance) __asm__("FUN_003cb7e0");
    void ShutdownStreamingInstance(void) __asm__("FUN_003cb800");
    s32 CStreaming_RemoveLoadedVehicle(CStreaming* self) __asm__("FUN_003c8f60");
    void CStreaming_EnableStreaming(CStreaming* self) __asm__("FUN_003c6760");
    void CStreaming_DisableStreaming(CStreaming* self) __asm__("FUN_003c6768");
    void RemoveLoadedVehicle(void) __asm__("FUN_003cbd20");
    void EnableStreaming(void) __asm__("FUN_003cbd78");
    void DisableStreaming(void) __asm__("FUN_003cbda0");
#endif
    void StreamingNoOp(CStreaming* self) __asm__("FUN_003cb7d8");
    void CStreaming_RequestModelWithFlags(s32 model, u32 flags, const char* name) __asm__("FUN_003cb900");
    s32 CStreaming_GetModelStatus(s32 model) __asm__("FUN_003cba78");
    s32 CStreaming_GetStreamIndexType0(s32 idx) __asm__("FUN_003cbb20");
    s32 CStreaming_GetStreamIndexType1(s32 idx) __asm__("FUN_003cbb48");
    s32 CStreaming_GetStreamIndexType2(s32 idx) __asm__("FUN_003cbb70");
    void RemoveLoadedVehicle(void) __asm__("FUN_003cbd20");
    u8 Streaming3Fn_003cbdc8(s32 model) __asm__("FUN_003cbdc8");
    void CStreaming_Call3c6780(s32 model) __asm__("FUN_003cbeb8");
}

static inline u8* GetModelInfo(s32 id) {
    return (id < ms_numModelInfos) ? ms_modelInfoPtrs[id] : NULL;
}

static inline f32 absf(f32 x) {
    return __builtin_fabsf(x);
}

static inline void CallEntityDeleteRwObject(CEntity* entity) {
    typedef void (*DeleteRwObjectFn)(CEntity*);
    ((DeleteRwObjectFn)((void**)entity->m_vtable)[0x28 / 4])(entity);
}

static inline void CallEntityVirtual10(CEntity* entity, s32 arg) {
    typedef void (*VtblFn)(CEntity*, s32);
    ((VtblFn)((void**)entity->m_vtable)[0x10 / 4])(entity, arg);
}

static inline bool DeleteRwObjectsBehindCameraInSector(CStreaming* self, s32 x, s32 y, u32 size) {
    CSector* sector = CWorld::GetSector(x, y);
#ifdef NON_MATCHING
    if (DeleteRwObjectsInSectorList(self, &sector->m_buildings, size) != 0) return true;
    sector = CWorld::GetSector(x, y);
    if (DeleteRwObjectsInSectorList(self, &sector->m_dummies, size) != 0) return true;
    sector = CWorld::GetSector(x, y);
    if (DeleteRwObjectsInSectorList(self, &sector->m_objects, size) != 0) return true;
#else
    if (DeleteRwObjectsInSectorList(self, (void**)&sector->m_buildings, size) != 0) return true;
    sector = CWorld::GetSector(x, y);
    if (DeleteRwObjectsInSectorList(self, (void**)&sector->m_dummies, size) != 0) return true;
    sector = CWorld::GetSector(x, y);
    if (DeleteRwObjectsInSectorList(self, (void**)&sector->m_objects, size) != 0) return true;
#endif
    return false;
}

static inline bool DeleteRwObjectsNotInFrustumInSector(CStreaming* self, s32 x, s32 y, u32 size) {
    CSector* sector = CWorld::GetSector(x, y);
    if (DeleteRwObjectsNotInFrustumInSectorList(self, &sector->m_buildings, size) != 0) return true;
    sector = CWorld::GetSector(x, y);
    if (DeleteRwObjectsNotInFrustumInSectorList(self, &sector->m_dummies, size) != 0) return true;
    sector = CWorld::GetSector(x, y);
    if (DeleteRwObjectsNotInFrustumInSectorList(self, &sector->m_objects, size) != 0) return true;
    return false;
}

extern "C" {

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void StreamZoneModels(CStreaming* self, const CVector* pos) {
    CZoneInfo zone;

    CTheZones_GetZoneInfoForTimeOfDay(TheZones, pos, &zone);
    u16 newGroup = zone.pedGroup;
    if ((u32)newGroup != (u32)self->m_currentPedGrp) {
        if (self->m_currentPedGrp != -1) {
            for (s32 i = 0; i < 16; i++) {
                self->m_bIsPedFromPedGroupLoaded[i] = 0;
                s32 model = gStreaming3_00488014[self->m_currentPedGrp][i];
                if (model != -1) {
                    Streaming3Fn_003c6780(self, model);
                    Streaming3Fn_003c6890(self, model);
                }
            }
        }
        self->m_currentPedGrp = newGroup;
        for (s32 i = 1; i <= 8; i++) {
            s32 idx;
            do {
                idx = (s32)((Streaming3Fn_00443bc8(GetRandomNumber(), 16) << 1) >> 32);
            } while (self->m_bIsPedFromPedGroupLoaded[idx] != 0);
            self->m_bIsPedFromPedGroupLoaded[idx] = 1;
            s32 model = gStreaming3_00488014[self->m_currentPedGrp][idx];
            if (model != -1) {
                Streaming3Fn_003c7ed8(self, model, 4, gStreaming3_004BDAB0);
            }
        }
        gStreaming3_0048A01C = 300;
        self->m_numPedsLoaded = 8;
    }

    if (gStreaming3_0048A01C < 0) {
        s32 oldModel = -1;
        s32 i;
        for (i = 0; i < 16; i++) {
            if (self->m_bIsPedFromPedGroupLoaded[i] != 0) {
                oldModel = gStreaming3_00488014[self->m_currentPedGrp][i];
                if (oldModel != -1) {
                    CBaseModelInfo* mi = CModelInfo::GetModelInfo(oldModel);
                    if (mi->m_refCount == 0) {
                        break;
                    }
                }
            }
        }
        if (i != 16 || self->m_numPedsLoaded < 8) {
            s32 idx;
            do {
                idx = (s32)((Streaming3Fn_00443bc8(GetRandomNumber(), 16) << 1) >> 32);
            } while (self->m_bIsPedFromPedGroupLoaded[idx] != 0);
            if (self->m_numPedsLoaded == 8) {
                self->m_bIsPedFromPedGroupLoaded[i] = 0;
            }
            self->m_bIsPedFromPedGroupLoaded[idx] = 1;
            s32 newModel = gStreaming3_00488014[self->m_currentPedGrp][idx];
            if (newModel != oldModel) {
                Streaming3Fn_003c7ed8(self, newModel, 4, gStreaming3_004BDAC0);
                if (self->m_numPedsLoaded == 8) {
                    Streaming3Fn_003c6780(self, oldModel);
                    Streaming3Fn_003c6890(self, oldModel);
                } else {
                    self->m_numPedsLoaded += 1;
                }
                gStreaming3_0048A01C = 300;
            }
        }
    } else {
        gStreaming3_0048A01C--;
    }

    if (CStreaming_GetModelStatus(0xE) == 0) {
        Streaming3Fn_003c7ed8(self, 0xE, 1, gStreaming3_004BDAC8);
    }
    if (CStreaming_GetModelStatus(0x23) == 0) {
        Streaming3Fn_003c7ed8(self, 0x23, 1, gStreaming3_004BDAD8);
    }

    u32 dayMask = (zone.copThreshold[0] != zone.gangPedDensity) ? 1U : 0U;
    for (s32 i = 1; i < 9; i++) {
        if (zone.copThreshold[i] != zone.copThreshold[i - 1]) {
            dayMask |= (1U << (i & 0x1F));
        }
    }
    u32 nightMask = (zone.pedThreshold[0] != zone.copPedDensity) ? 1U : 0U;
    for (s32 i = 1; i < 9; i++) {
        if (zone.pedThreshold[i] != zone.pedThreshold[i - 1]) {
            nightMask |= (1U << (i & 0x1F));
        }
    }

    u32 combinedMask = dayMask | nightMask;
    if (combinedMask != self->m_loadedGangs || dayMask != self->m_loadedGangCars) {
        for (s32 i = 0; i < 9; i++) {
            CGangInfo* gang = &CGangs_Gang[i];
            u32 bit = 1U << (i & 0x1F);
            if ((combinedMask & bit) == 0) {
                if ((self->m_loadedGangs & bit) != 0) {
                    Streaming3Fn_003c6780(self, gang->m_nPedModel1MI);
                    Streaming3Fn_003c6780(self, gang->m_nPedModel2MI);
                    Streaming3Fn_003c6890(self, gang->m_nPedModel1MI);
                    Streaming3Fn_003c6890(self, gang->m_nPedModel2MI);
                    self->m_loadedGangs &= ~bit;
                }
            } else if ((self->m_loadedGangs & bit) == 0) {
                Streaming3Fn_003c7ed8(self, gang->m_nPedModel1MI, 4, gStreaming3_004BDAE8);
                Streaming3Fn_003c7ed8(self, gang->m_nPedModel2MI, 4, gStreaming3_004BDAE8);
                self->m_loadedGangs |= bit;
            }
            if (gang->m_nVehicleMI != -1) {
                if ((dayMask & bit) == 0) {
                    if ((self->m_loadedGangCars & bit) != 0) {
                        Streaming3Fn_003c6780(self, gang->m_nVehicleMI);
                        Streaming3Fn_003c6890(self, gang->m_nVehicleMI);
                    }
                } else if ((self->m_loadedGangCars & bit) == 0) {
                    Streaming3Fn_003c7ed8(self, gang->m_nVehicleMI, 4, gStreaming3_004BDAF0);
                }
            }
        }
        self->m_loadedGangCars = dayMask;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming3", FUN_003c95d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void RemoveCurrentZonesModels(CStreaming* self) {
    if (self->m_currentPedGrp != -1) {
        for (s32 i = 0; i < 16; i++) {
            self->m_bIsPedFromPedGroupLoaded[i] = 0;
            s32 model = gStreaming3_00488014[self->m_currentPedGrp][i];
            if (model != -1) {
                Streaming3Fn_003c6780(self, model);
                Streaming3Fn_003c6890(self, model);
            }
        }
    }
    Streaming3Fn_003c7ed8(self, 0xE, 1, gStreaming3_004BDAC8);
    Streaming3Fn_003c7ed8(self, 0x23, 1, gStreaming3_004BDAD8);
    for (s32 i = 0; i < 9; i++) {
        CGangInfo* gang = &CGangs_Gang[i];
        if (gang->m_nPedModel1MI != -1) {
            Streaming3Fn_003c6780(self, gang->m_nPedModel1MI);
            Streaming3Fn_003c6890(self, gang->m_nPedModel1MI);
        }
        if (gang->m_nPedModel2MI != -1) {
            Streaming3Fn_003c6780(self, gang->m_nPedModel2MI);
            Streaming3Fn_003c6890(self, gang->m_nPedModel2MI);
        }
        if (gang->m_nVehicleMI != -1) {
            Streaming3Fn_003c6780(self, gang->m_nVehicleMI);
            Streaming3Fn_003c6890(self, gang->m_nVehicleMI);
        }
    }
    self->m_loadedGangCars = 0;
    self->m_currentPedGrp = -1;
    self->m_loadedGangs = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming3", FUN_003c9b08);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 RemoveLoadedZoneModel(CStreaming* self) {
    s32 loadedGroup = self->m_currentPedGrp;
    if (loadedGroup != -1) {
        for (s32 i = 0; i < 16; i++) {
            s32 model = gStreaming3_00488014[loadedGroup][i];
            if (model != -1 &&
                self->m_bIsPedFromPedGroupLoaded[i] != 0 &&
                Streaming3Fn_003c6738(self, model) != 0) {
                CStreamingInfo* info = Streaming3Fn_003c66b0(self, model);
                if ((info->m_flags & 0x83) == 0) {
                    CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
                    if (mi->m_refCount == 0) {
                        Streaming3Fn_003c8618(self, model);
                        self->m_bIsPedFromPedGroupLoaded[i] = 0;
                        self->m_numPedsLoaded -= 1;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming3", FUN_003c9c90);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 RemoveUnusedRequestedModels(CStreaming* self, u32 flags) {
    if (self->m_bLoadingRequestedModels == 0) {
        CStreamingRequest* req = self->m_requestList.m_next;
        while (req != &self->m_requestList) {
            s32 model = req->m_modelIndex;
            if (model < 0) {
                req = req->m_next;
                continue;
            }
            CStreamingInfo* info = Streaming3Fn_003c66b0(self, model);
            if ((info->m_flags & flags) != 0) {
                req = req->m_next;
                continue;
            }
            bool shouldRemove;
            if (model < self->m_txdOffset) {
                shouldRemove = true;
            } else if (model < self->m_colOffset) {
                s32 txd = Streaming3Fn_003c6710(self, model);
                shouldRemove = (Streaming3Fn_003c8b48(self, txd) == 0);
            } else if (model < self->m_animOffset) {
                shouldRemove = true;
            } else {
                s32 anim = Streaming3Fn_003c6720(self, model);
                shouldRemove = (Streaming3Fn_003c8bc8(self, anim) == 0);
            }
            if (!shouldRemove) {
                req = req->m_next;
                continue;
            }
            Streaming3Fn_003c8618(self, model);
            Streaming3Fn_003c7048(self, 0, 0);
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming3", FUN_003c9de8);
#endif

#ifdef NON_MATCHING
s32 RemoveLeastUsedModel(CStreaming* self, u32 flags) {
    CStreamingInfo* end = &self->m_loadedListEnd;
    CStreamingInfo* info = end->m_next;
    while (info != end) {
        if ((info->m_flags & flags) == 0 && info->m_loadState != 0) {
            s32 model = (s32)(info - self->m_aInfoForModel);
            if (model < self->m_txdOffset) {
                CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
                if (mi->m_refCount < 1) {
                    Streaming3Fn_003c8618(self, model);
                    return 1;
                }
            } else if (model < self->m_colOffset) {
                s32 txd = Streaming3Fn_003c6710(self, model);
                if (Streaming3Fn_003a5e00(txd) < 1 && Streaming3Fn_003c8b48(self, txd) == 0) {
                    Streaming3Fn_003c8618(self, model);
                    return 1;
                }
            } else if (model < self->m_animOffset) {
                Streaming3Fn_003c8618(self, model);
                return 1;
            } else {
                s32 anim = Streaming3Fn_003c6720(self, model);
                if (gAnimManager == NULL) {
                    CAnimManager_Alloc();
                }
                if (Streaming3Fn_00225940(gAnimManager, anim) < 1 && Streaming3Fn_003c8bc8(self, anim) == 0) {
                    Streaming3Fn_003c8618(self, model);
                    return 1;
                }
            }
        }
        info = info->m_next;
    }

    if (self->m_numVehiclesLoaded > 4 && CStreaming_RemoveLoadedVehicle(self) != 0) {
        return 1;
    }
    if (RemoveUnusedRequestedModels(self, flags) != 0) {
        return 1;
    }

    for (s32 i = self->m_txdOffset - 1; i > 0; i--) {
        if (Streaming3Fn_003c6738(self, i) != 0) {
            CStreamingInfo* iInfo = Streaming3Fn_003c66b0(self, i);
            if ((iInfo->m_flags & flags) == 0) {
                CBaseModelInfo* mi = CModelInfo::GetModelInfo(i);
                if (mi->m_refCount == 0) {
                    Streaming3Fn_003c8618(self, i);
                    return 1;
                }
            }
        }
    }
    return 0;
}
#else
extern "C" s32 RemoveLeastUsedModel(CStreaming* self, u32 flags) {
    CStreamingInfo* end = &self->m_loadedListEnd;
    CStreamingInfo* info = end->m_next;
    while (info != &self->m_loadedListEnd) {
        if ((info->m_flags & flags) == 0 && info->m_loadState != 0) {
            s32 model = (s32)(info - self->m_aInfoForModel);
            if (model < self->m_txdOffset) {
                u8* mi = GetModelInfo(model);
                if (*(s16*)(mi + 0x1C) < 1) {
                    Streaming3Fn_003c8618(self, model);
                    return 1;
                }
            } else if (model < self->m_colOffset) {
                s32 txd = Streaming3Fn_003c6710(self, model);
                if (Streaming3Fn_003a5e00(txd) < 1 && Streaming3Fn_003c8b48(self, txd) == 0) {
                    Streaming3Fn_003c8618(self, model);
                    return 1;
                }
            } else if (model < self->m_animOffset) {
                Streaming3Fn_003c8618(self, model);
                return 1;
            } else {
                s32 anim = Streaming3Fn_003c6720(self, model);
                if (gAnimManager == NULL) {
                    CAnimManager_Alloc();
                }
                if (Streaming3Fn_00225940(gAnimManager, anim) < 1 && Streaming3Fn_003c8bc8(self, anim) == 0) {
                    Streaming3Fn_003c8618(self, model);
                    return 1;
                }
            }
        }
        info = info->m_next;
    }

    if (self->m_numVehiclesLoaded > 4 && CStreaming_RemoveLoadedVehicle(self) != 0) {
        return 1;
    }
    if (RemoveUnusedRequestedModels(self, flags) != 0) {
        return 1;
    }

    s32 i = self->m_txdOffset - 1;
    while (i > 0) {
        if (Streaming3Fn_003c6738(self, i) != 0) {
            CStreamingInfo* iInfo = Streaming3Fn_003c66b0(self, i);
            if ((iInfo->m_flags & flags) == 0) {
                u8* mi = GetModelInfo(i);
                if (*(s16*)(mi + 0x1C) == 0) {
                    Streaming3Fn_003c8618(self, i);
                    return 1;
                }
            }
        }
        i--;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void DeleteRwObjectsBehindCamera(CStreaming* self, u32 size) {
    s32 models[32];
    s32 scores[32];
    s32 i;
    s32 j;
    s32 numModels;

    Streaming3Fn_002e5790(size, 0);
    if (size <= CSimpleAllocator_GetLargestFreeBlock(gStreamingHeap)) {
        return;
    }

    s32 sx = CWorld::GetSectorIndexX(TheCamera.GetPosition().x);
    s32 sy = CWorld::GetSectorIndexY(TheCamera.GetPosition().y);
    if (sx > 49) sx = 49;
    if (sy > 49) sy = 49;
    if (sx < 0) sx = 0;
    if (sy < 0) sy = 0;

    f32 forwardX = TheCamera.GetForward().x;
    f32 forwardY = TheCamera.GetForward().y;
    if (absf(forwardY) < absf(forwardX)) {
        s32 minY = sy - 10;
        if (minY < 1) minY = 0;
        s32 maxY = sy + 10;
        if (maxY >= 49) maxY = 49;

        s32 startX, endX, stepX;
        if (forwardX > 0.0f) {
            startX = sx - 10;
            endX = sx - 2;
            if (startX < 1) startX = 0;
            if (endX < 1) endX = 0;
            stepX = 1;
        } else {
            startX = sx + 10;
            if (startX > 48) startX = 49;
            endX = sx + 2;
            if (endX > 48) endX = 49;
            stepX = -1;
        }
        for (i = startX; i != endX; i += stepX) {
            for (j = minY; j <= maxY; j++) {
                if (DeleteRwObjectsBehindCameraInSector(self, i, j, size)) return;
            }
        }

        while (RemoveLoadedZoneModel(self) != 0) {
            Streaming3Fn_002e5790(size, 0);
            if (size <= CSimpleAllocator_GetLargestFreeBlock(gStreamingHeap)) return;
        }

        s32 endX2 = sx - 2;
        s32 startX2, stepX2;
        if (forwardX > 0.0f) {
            if (endX2 < 1) endX2 = 0;
            startX2 = sx + 10;
            if (startX2 > 48) startX2 = 49;
            stepX2 = 1;
        } else {
            startX2 = sx - 10;
            if (startX2 < 1) startX2 = 0;
            endX2 = sx + 2;
            if (endX2 > 48) endX2 = 49;
            stepX2 = -1;
        }
        for (i = startX2; i != endX2; i -= stepX2) {
            for (j = minY; j <= maxY; j++) {
                if (DeleteRwObjectsNotInFrustumInSector(self, i, j, size)) return;
            }
        }
#ifdef NON_MATCHING
        if (RemoveUnusedTxds(self, size) != 0) return;
#else
        if (RemoveUnusedTxds(self, size) != 0) return;
#endif
        for (i = startX2; i != endX2; i -= stepX2) {
            for (j = minY; j <= maxY; j++) {
                if (DeleteRwObjectsBehindCameraInSector(self, i, j, size)) return;
            }
        }
    } else {
        s32 minX = sx - 10;
        if (minX < 1) minX = 0;
        s32 maxX = sx + 10;
        if (maxX >= 49) maxX = 49;

        s32 startY, endY, stepY;
        if (forwardY > 0.0f) {
            startY = sy - 10;
            endY = sy - 2;
            if (startY < 1) startY = 0;
            if (endY < 1) endY = 0;
            stepY = 1;
        } else {
            startY = sy + 10;
            if (startY > 48) startY = 49;
            endY = sy + 2;
            if (endY > 48) endY = 49;
            stepY = -1;
        }
        for (i = startY; i != endY; i += stepY) {
            for (j = minX; j <= maxX; j++) {
                if (DeleteRwObjectsBehindCameraInSector(self, j, i, size)) return;
            }
        }

        while (RemoveLoadedZoneModel(self) != 0) {
            Streaming3Fn_002e5790(size, 0);
            if (size <= CSimpleAllocator_GetLargestFreeBlock(gStreamingHeap)) return;
        }

        s32 endY2 = sy - 2;
        s32 startY2, stepY2;
        if (forwardY > 0.0f) {
            if (endY2 < 1) endY2 = 0;
            startY2 = sy + 10;
            if (startY2 > 48) startY2 = 49;
            stepY2 = 1;
        } else {
            startY2 = sy - 10;
            if (startY2 < 1) startY2 = 0;
            endY2 = sy + 2;
            if (endY2 > 48) endY2 = 49;
            stepY2 = -1;
        }
        for (i = startY2; i != endY2; i -= stepY2) {
            for (j = minX; j <= maxX; j++) {
                if (DeleteRwObjectsNotInFrustumInSector(self, j, i, size)) return;
            }
        }
#ifdef NON_MATCHING
        if (RemoveUnusedTxds(self, size) != 0) return;
#else
        if (RemoveUnusedTxds(self, size) != 0) return;
#endif
        for (i = startY2; i != endY2; i -= stepY2) {
            for (j = minX; j <= maxX; j++) {
                if (DeleteRwObjectsBehindCameraInSector(self, j, i, size)) return;
            }
        }
    }

    while (CSimpleAllocator_GetLargestFreeBlock(gStreamingHeap) < size && RemoveLeastUsedModel(self, 0x83) != 0) {
        Streaming3Fn_002e5790(size, 0);
    }
    Streaming3Fn_002e5790(size, 1);
    while (CSimpleAllocator_GetLargestFreeBlock(gStreamingHeap) < size && RemoveLeastUsedModel(self, 0x83) != 0) {
        Streaming3Fn_002e5790(size, 0);
    }

    if (CSimpleAllocator_GetLargestFreeBlock(gStreamingHeap) < size) {
        CPool* pedPool = ms_pPedPool;
        numModels = 0;
        for (i = 0; i < pedPool->m_nSize && numModels < 32; i++) {
            CPed* ped = pedPool->GetSlot<CPed>(i, 0xD20);
            if (ped != NULL && Streaming3Fn_001ffa80(ped) != 0) {
                s16 model = ped->m_nModelIndex;
                CStreamingInfo* info = Streaming3Fn_003c66b0(self, model);
                if ((info->m_flags & 0x83) == 0) {
                    s32 k;
                    for (k = 0; k < numModels; k++) {
                        if (models[k] == model) break;
                    }
                    if (k == numModels) {
                        models[numModels] = model;
                        scores[numModels] = 0;
                        numModels++;
                    }
                    if (ped->GetIsOnScreen()) {
                        scores[k] += 5;
                    } else {
                        scores[k] += 1;
                    }
                }
            }
        }
        while (CSimpleAllocator_GetLargestFreeBlock(gStreamingHeap) < size) {
            s32 bestIdx = -1;
            s32 bestScore = 10000;
            for (i = 0; i < numModels; i++) {
                if (models[i] != -1 && scores[i] < bestScore) {
                    bestScore = scores[i];
                    bestIdx = i;
                }
            }
            if (bestIdx == -1) break;
            s32 delModel = models[bestIdx];
            Streaming3Fn_003c6780(self, delModel);
            Streaming3Fn_003c6890(self, delModel);
            for (i = 0; i < pedPool->m_nSize; i++) {
                CPed* ped = pedPool->GetSlot<CPed>(i, 0xD20);
                if (ped != NULL && Streaming3Fn_001ffa80(ped) != 0 && ped->m_nModelIndex == delModel) {
                    Streaming3Fn_002b33a0(ped);
                }
            }
            models[bestIdx] = -1;
            if (RemoveLoadedZoneModel(self) != 0 || RemoveLeastUsedModel(self, 0x83) != 0) {
                Streaming3Fn_002e5790(size, 1);
            }
        }
    }

    s32 done = 0;
    CPool* vehiclePool = ms_pVehiclePool;
    while (CSimpleAllocator_GetLargestFreeBlock(gStreamingHeap) < size && !done) {
        for (i = 0; i < 20; i++) {
            models[i] = 0;
        }
        while (true) {
            s32 bestIdx = -1;
            s32 bestScore = 10000;
            for (i = 0; i < 20; i++) {
                s32 model = self->m_vehiclesLoaded[i];
                if (model != -1 && models[i] == 0 && Streaming3Fn_003c6738(self, model) != 0) {
                    CStreamingInfo* info = Streaming3Fn_003c66b0(self, model);
                    if ((info->m_flags & 0x83) == 0) {
                        CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
                        s32 score = mi->m_refCount;
                        for (j = 0; j < vehiclePool->m_nSize; j++) {
                            CVehicle* vehicle = vehiclePool->GetSlot<CVehicle>(j, 0x8C0);
                            if (vehicle != NULL && vehicle->m_nModelIndex == model) {
                                if (vehicle->GetIsOnScreen()) {
                                    score += 5;
                                }
                            }
                        }
                        if (score < bestScore) {
                            bestScore = score;
                            bestIdx = i;
                        }
                    }
                }
            }
            if (bestIdx == -1) {
                done = 1;
                break;
            }
            s32 targetModel = self->m_vehiclesLoaded[bestIdx];
            for (j = 0; j < vehiclePool->m_nSize; j++) {
                CVehicle* vehicle = vehiclePool->GetSlot<CVehicle>(j, 0x8C0);
                if (vehicle != NULL && vehicle->m_nModelIndex == targetModel) {
                    if (CVehicle_CanBeDeleted(vehicle) != 0) {
                        CWorld_Remove(vehicle, 1);
                        CallEntityVirtual10(vehicle, 3);
                    }
                }
            }
            if (CStreaming_RemoveLoadedVehicle(self) != 0 || RemoveLeastUsedModel(self, 0x83) != 0) {
                break;
            }
            models[bestIdx] = 1;
        }
        if (!done) {
            Streaming3Fn_002e5790(size, 1);
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/streaming3", FUN_003ca188);
#endif

INCLUDE_ASM("asm/nonmatchings/streaming3", func_003CAEC0);

#ifdef NON_MATCHING
s32 DeleteRwObjectsInSectorList(CStreaming* self, CPtrListDoubleLink* list, u32 size) {
    CPtrNodeDoubleLink* node = list->m_pNode;
    while (node != NULL) {
        CEntity* entity = (CEntity*)node->pItem;
        node = node->pPrev;
        if (!entity->bStreamingDontDelete && !entity->bImBeingRendered && entity->m_pRwObject != NULL) {
            s16 model = entity->m_nModelIndex;
            CStreamingInfo* info = Streaming3Fn_003c66b0(self, model);
            if (info->m_next != NULL && *(CEntity**)(FindPlayerPed() + 0x530) != entity) {
                CallEntityDeleteRwObject(entity);
                CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
                if (mi->m_refCount == 0) {
                    Streaming3Fn_003c8618(self, model);
                    Streaming3Fn_002e5790(size, 0);
                    if (size <= CSimpleAllocator_GetLargestFreeBlock(gStreamingHeap)) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
#else
extern "C" s32 DeleteRwObjectsInSectorList(CStreaming* self, void** list, u32 size) {
    u8** node = (u8**)*list;
    while (node != NULL) {
        u8* entity = node[0];
        node = (u8**)node[2];
        if ((*(u64*)(entity + 0x48) & 0x480000000ULL) == 0 && *(s32*)(entity + 0x50) != 0) {
            s16 model = *(s16*)(entity + 0x56);
            CStreamingInfo* info = Streaming3Fn_003c66b0(self, model);
            if (info->m_next != NULL && *(u8**)(FindPlayerPed() + 0x530) != entity) {
                typedef void (*VtblFn)(void*);
                (*(VtblFn*)(*(u8**)(entity + 0x5C) + 0x28))(entity);
                u8* mi = GetModelInfo(model);
                if (*(s16*)(mi + 0x1C) == 0) {
                    Streaming3Fn_003c8618(self, model);
                    Streaming3Fn_002e5790(size, 0);
                    if (size <= CSimpleAllocator_GetLargestFreeBlock(gStreamingHeap)) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 DeleteRwObjectsNotInFrustumInSectorList(CStreaming* self, CPtrListDoubleLink* list, u32 size) {
    CPtrNodeDoubleLink* node = list->m_pNode;
    while (node != NULL) {
        CEntity* entity = (CEntity*)node->pItem;
        node = node->pPrev;
        if (entity->bStreamingDontDelete || entity->bImBeingRendered || entity->m_pRwObject == NULL) {
            continue;
        }
        if (!entity->IsVisible() || entity->bOffscreen) {
            s16 model = entity->m_nModelIndex;
            CStreamingInfo* info = Streaming3Fn_003c66b0(self, model);
            if (info->m_next != NULL) {
                CallEntityDeleteRwObject(entity);
                CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
                if (mi->m_refCount == 0) {
                    Streaming3Fn_003c8618(self, model);
                    Streaming3Fn_002e5790(size, 0);
                    if (size <= CSimpleAllocator_GetLargestFreeBlock(gStreamingHeap)) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/streaming3", FUN_003cb010);
#endif

#ifdef NON_MATCHING
void DeleteAllRwObjectsInSectorList(CStreaming* self, CPtrListDoubleLink* list) {
    CPtrNodeDoubleLink* node = list->m_pNode;
    while (node != NULL) {
        CEntity* entity = (CEntity*)node->pItem;
        node = node->pPrev;
        if (!entity->bStreamingDontDelete && !entity->bImBeingRendered) {
            CallEntityDeleteRwObject(entity);
        }
    }
}
#else
extern "C" void DeleteAllRwObjectsInSectorList(CStreaming* self, void** list) {
    u8** node = (u8**)*list;
    while (node != NULL) {
        u8* entity = node[0];
        node = (u8**)node[2];
        if ((*(u64*)(entity + 0x48) & 0x480000000ULL) == 0) {
            typedef void (*VtblFn)(void*);
            (*(VtblFn*)(*(u8**)(entity + 0x5C) + 0x28))(entity);
        }
    }
}
#endif

#ifdef NON_MATCHING
void DeleteAllRwObjects(CStreaming* self) {
    for (s32 x = 0; x < 50; x++) {
        for (s32 y = 0; y < 50; y++) {
            CSector* sector = CWorld::GetSector(x, y);
            DeleteAllRwObjectsInSectorList(self, &sector->m_buildings);
            sector = CWorld::GetSector(x, y);
            DeleteAllRwObjectsInSectorList(self, &sector->m_buildingsOverlap);
            sector = CWorld::GetSector(x, y);
            DeleteAllRwObjectsInSectorList(self, &sector->m_objects);
            sector = CWorld::GetSector(x, y);
            DeleteAllRwObjectsInSectorList(self, &sector->m_objectsOverlap);
            sector = CWorld::GetSector(x, y);
            DeleteAllRwObjectsInSectorList(self, &sector->m_dummies);
            sector = CWorld::GetSector(x, y);
            DeleteAllRwObjectsInSectorList(self, &sector->m_dummiesOverlap);
        }
    }
}
#else
void DeleteAllRwObjects(CStreaming* self) {
    s32 x, y;
    for (x = 0; x < 50; x++) {
        for (y = 0; y < 50; y++) {
            DeleteAllRwObjectsInSectorList(self, (void**)CWorld_GetSector(x, y));
            DeleteAllRwObjectsInSectorList(self, (void**)((u8*)CWorld_GetSector(x, y) + 0x04));
            DeleteAllRwObjectsInSectorList(self, (void**)((u8*)CWorld_GetSector(x, y) + 0x0C));
            DeleteAllRwObjectsInSectorList(self, (void**)((u8*)CWorld_GetSector(x, y) + 0x10));
            DeleteAllRwObjectsInSectorList(self, (void**)((u8*)CWorld_GetSector(x, y) + 0x30));
            DeleteAllRwObjectsInSectorList(self, (void**)((u8*)CWorld_GetSector(x, y) + 0x34));
        }
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void DeleteRwObjectsAfterDeath(CStreaming* self, const CVector* pos) {
    CVectorPad camPos(TheCamera.GetPosition());
    (void)camPos;
    s32 sx = CWorld::GetSectorIndexX(pos->x);
    s32 sy = CWorld::GetSectorIndexY(pos->y);
    if (sx > 49) sx = 49;
    if (sy > 49) sy = 49;
    if (sx < 0) sx = 0;
    if (sy < 0) sy = 0;

    for (s32 x = 0; x < 50; x++) {
        for (s32 y = 0; y < 50; y++) {
            if (absf((f32)(sx - x)) <= 3.0f) continue;
            if (absf((f32)(sy - y)) <= 3.0f) continue;
            CSector* sector = CWorld::GetSector(x, y);
            DeleteAllRwObjectsInSectorList(self, &sector->m_buildings);
            sector = CWorld::GetSector(x, y);
            DeleteAllRwObjectsInSectorList(self, &sector->m_buildingsOverlap);
            sector = CWorld::GetSector(x, y);
            DeleteAllRwObjectsInSectorList(self, &sector->m_objects);
            sector = CWorld::GetSector(x, y);
            DeleteAllRwObjectsInSectorList(self, &sector->m_objectsOverlap);
            sector = CWorld::GetSector(x, y);
            DeleteAllRwObjectsInSectorList(self, &sector->m_dummies);
            sector = CWorld::GetSector(x, y);
            DeleteAllRwObjectsInSectorList(self, &sector->m_dummiesOverlap);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming3", FUN_003cb2c8);
#endif

INCLUDE_ASM("asm/nonmatchings/streaming3", func_003CB4C8);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void RemoveAllUnusedModels(CStreaming* self) {
    for (s32 i = 19; i >= 0; i--) {
        RemoveLoadedVehicle();
    }
    CStreamingInfo* info = self->m_loadedListEnd.m_next;
    while (info != &self->m_loadedListEnd) {
        s32 model = (s32)(info - self->m_aInfoForModel);
        info = info->m_next;
        if (model < self->m_txdOffset) {
            CBaseModelInfo* mi = CModelInfo::GetModelInfo(model);
            if (mi->m_refCount == 0) {
                Streaming3Fn_003c8618(self, model);
                info = self->m_loadedListEnd.m_next;
            }
        } else if (model < self->m_colOffset) {
            s32 txd = Streaming3Fn_003c6710(self, model);
            if (Streaming3Fn_003a5e00(txd) == 0 && Streaming3Fn_003c8b48(self, txd) == 0) {
                Streaming3Fn_003c8618(self, model);
            }
        } else if (model < self->m_animOffset) {
            Streaming3Fn_003c6700(self, model);
            Streaming3Fn_003c8618(self, model);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming3", FUN_003cb4d0);
#endif

#ifdef NON_MATCHING
s32 RemoveUnusedTxds(CStreaming* self, u32 size) {
    CStreamingInfo* end = &self->m_loadedListEnd;
    CStreamingInfo* info = end->m_next;
    while (info != &self->m_loadedListEnd) {
        CStreamingInfo* next = info->m_next;
        s32 model = static_cast<s32>(info - self->m_aInfoForModel);
        if (model >= self->m_txdOffset && model < self->m_colOffset) {
            s32 txd = Streaming3Fn_003c6710(self, model);
            if (Streaming3Fn_003a5e00(txd) == 0 && Streaming3Fn_003c8b48(self, txd) == 0) {
                Streaming3Fn_003c8618(self, model);
                Streaming3Fn_002e5790(size, 0);
                if (size <= CSimpleAllocator_GetLargestFreeBlock(gStreamingHeap)) {
                    return 1;
                }
            }
        }
        info = next;
    }
    return 0;
}

void MakeSpaceFor(CStreaming* self, u32 size) {
    Streaming3Fn_003cd710();
    while (size > CSimpleAllocator_GetLargestFreeBlock(gStreamingHeap)) {
        if (RemoveLeastUsedModel(self, 0x83) == 0) {
            DeleteRwObjectsBehindCamera(self, size);
            return;
        }
        Streaming3Fn_002e5790(size, 0);
    }
}
#else
s32 RemoveUnusedTxds(CStreaming* self, u32 size) {
    CStreamingInfo* end = &self->m_loadedListEnd;
    CStreamingInfo* info = end->m_next;
    while (info != &self->m_loadedListEnd) {
        CStreamingInfo* next = info->m_next;
        s32 model = (s32)(info - self->m_aInfoForModel);
        if (model >= self->m_txdOffset && model < self->m_colOffset) {
            s32 txd = Streaming3Fn_003c6710(self, model);
            if (Streaming3Fn_003a5e00(txd) == 0 && Streaming3Fn_003c8b48(self, txd) == 0) {
                Streaming3Fn_003c8618(self, model);
                Streaming3Fn_002e5790(size, 0);
                if (size <= CSimpleAllocator_GetLargestFreeBlock(gStreamingHeap)) {
                    return 1;
                }
            }
        }
        info = next;
    }
    return 0;
}

void MakeSpaceFor(CStreaming* self, u32 size) {
    Streaming3Fn_003cd710();
    while (true) {
        if (size <= CSimpleAllocator_GetLargestFreeBlock(gStreamingHeap)) {
            return;
        }
        if (RemoveLeastUsedModel(self, 0x83) == 0) {
            break;
        }
        Streaming3Fn_002e5790(size, 0);
    }
    DeleteRwObjectsBehindCamera(self, size);
}
#endif

#ifdef NON_MATCHING
void StreamingNoOp(CStreaming* self) {
    (void)self;
}

void InitStreamingInstance(CStreaming* instance) {
    gStreaming3_00489FF8 = instance;
    Streaming3Fn_003c6598(instance);
}

void ShutdownStreamingInstance(void) {
    Streaming3Fn_003c65f0(gStreaming3_00489FF8);
}
#else
void StreamingNoOp(CStreaming* self) {
    (void)self;
}

void InitStreamingInstance(CStreaming* instance) {
    gStreaming3_00489FF8 = instance;
    Streaming3Fn_003c6598(instance);
}

void ShutdownStreamingInstance(void) {
    Streaming3Fn_003c65f0(gStreaming3_00489FF8);
}
#endif

#ifdef NON_MATCHING
void CStreaming_RequestInitialPeds(void) __asm__("FUN_003cb828");
void CStreaming_RequestInitialPeds(void) {
    CStreaming_RequestModelWithFlags(0x0E, 1, gStreaming3_004BDB20);
    CStreaming_RequestModelWithFlags(0x08, 1, gStreaming3_004BDB20);
    CStreaming_RequestModelWithFlags(0x23, 1, gStreaming3_004BDB20);
}

void CStreaming_ProcessQueuedRequests(void) __asm__("FUN_003cb880");
void CStreaming_ProcessQueuedRequests(void) {
    Streaming3Fn_003c8ca8(gStreaming3_00489FF8);
}

void CStreaming_RequestInitialVehicles(void) __asm__("FUN_003cb8a8");
void CStreaming_RequestInitialVehicles(void) {
    CStreaming_RequestModelWithFlags(0x14E, 1, gStreaming3_004BDB30);
    CStreaming_RequestModelWithFlags(0x16C, 1, gStreaming3_004BDB30);
    CStreaming_RequestModelWithFlags(0x159, 1, gStreaming3_004BDB30);
}
#else
void CStreaming_RequestInitialPeds(void) {
    CStreaming_RequestModelWithFlags(0xE, 1, gStreaming3_004BDB20);
    CStreaming_RequestModelWithFlags(0x8, 1, gStreaming3_004BDB20);
    CStreaming_RequestModelWithFlags(0x23, 1, gStreaming3_004BDB20);
}

void CStreaming_ProcessQueuedRequests(void) {
    Streaming3Fn_003c8ca8(gStreaming3_00489FF8);
}

void CStreaming_RequestInitialVehicles(void) {
    CStreaming_RequestModelWithFlags(0x14E, 1, gStreaming3_004BDB30);
    CStreaming_RequestModelWithFlags(0x16C, 1, gStreaming3_004BDB30);
    CStreaming_RequestModelWithFlags(0x159, 1, gStreaming3_004BDB30);
}
#endif

#ifdef NON_MATCHING
void CStreaming_RequestModelWithFlags(s32 model, u32 flags, const char* name) __asm__("FUN_003cb900");
void CStreaming_RequestModelWithFlags(s32 model, u32 flags, const char* name) {
    Streaming3Fn_003c7ed8(gStreaming3_00489FF8, model, flags, name);
}

void CStreaming_RequestModel(s32 model, const char* name) __asm__("FUN_003cb938");
void CStreaming_RequestModel(s32 model, const char* name) {
    Streaming3Fn_003c7ed8(gStreaming3_00489FF8, model, 0, name);
}

void CStreaming_LoadRequestedModel(s32 model, const char* name, u32 flags) __asm__("FUN_003cb968");
void CStreaming_LoadRequestedModel(s32 model, const char* name, u32 flags) {
    Streaming3Fn_003c81b0(gStreaming3_00489FF8, model, name, flags);
}
#else
void CStreaming_RequestModelWithFlags(s32 model, u32 flags, const char* name) {
    Streaming3Fn_003c7ed8(gStreaming3_00489FF8, model, flags, name);
}

void CStreaming_RequestModel(s32 model, const char* name) {
    Streaming3Fn_003c7ed8(gStreaming3_00489FF8, model, 0, name);
}

void CStreaming_LoadRequestedModel(s32 model, const char* name, u32 flags) {
    Streaming3Fn_003c81b0(gStreaming3_00489FF8, model, name, flags);
}
#endif

#ifdef NON_MATCHING
void CStreaming_LoadRequestedModelOffset(s32 model, const char* name, u32 flags) __asm__("FUN_003cb9a0");
void CStreaming_LoadRequestedModelOffset(s32 model, const char* name, u32 flags) {
    Streaming3Fn_003c81b0(gStreaming3_00489FF8, model + 0xF, name, flags);
}

void CStreaming_Process(void) __asm__("FUN_003cb9d8");
void CStreaming_Process(void) {
    Streaming3Fn_003c6c78(gStreaming3_00489FF8);
}

void CStreaming_RemoveModel(s32 model) __asm__("FUN_003cba00");
void CStreaming_RemoveModel(s32 model) {
    Streaming3Fn_003c8618(gStreaming3_00489FF8, model);
}
#else
void CStreaming_LoadRequestedModelOffset(s32 model, const char* name, u32 flags) {
    Streaming3Fn_003c81b0(gStreaming3_00489FF8, model + 0xF, name, flags);
}

void CStreaming_Process(void) {
    Streaming3Fn_003c6c78(gStreaming3_00489FF8);
}

void CStreaming_RemoveModel(s32 model) {
    Streaming3Fn_003c8618(gStreaming3_00489FF8, model);
}
#endif

#ifdef NON_MATCHING
void CStreaming_Update(void) __asm__("FUN_003cba28");
void CStreaming_Update(void) {
    Streaming3Fn_003c7048(gStreaming3_00489FF8, 0, 0);
}

void CStreaming_UpdateWithPriority(s32 bPriority) __asm__("FUN_003cba50");
void CStreaming_UpdateWithPriority(s32 bPriority) {
    Streaming3Fn_003c7048(gStreaming3_00489FF8, 1, bPriority);
}

s32 CStreaming_GetModelStatus(s32 model) __asm__("FUN_003cba78");
s32 CStreaming_GetModelStatus(s32 model) {
    return Streaming3Fn_003c6738(gStreaming3_00489FF8, model);
}
#else
void CStreaming_Update(void) {
    Streaming3Fn_003c7048(gStreaming3_00489FF8, 0, 0);
}

void CStreaming_UpdateWithPriority(s32 bPriority) {
    Streaming3Fn_003c7048(gStreaming3_00489FF8, 1, bPriority);
}

s32 CStreaming_GetModelStatus(s32 model) {
    return Streaming3Fn_003c6738(gStreaming3_00489FF8, model);
}
#endif

#ifdef NON_MATCHING
s32 CStreaming_GetModelStatusById(s32 idx) __asm__("FUN_003cbaa0");
s32 CStreaming_GetModelStatusById(s32 idx) {
    return Streaming3Fn_003c6738(gStreaming3_00489FF8, CStreaming_GetStreamIndexType2(idx));
}

s32 CStreaming_GetOffsetModelStatus(s32 model) __asm__("FUN_003cbad0");
s32 CStreaming_GetOffsetModelStatus(s32 model) {
    return Streaming3Fn_003c6738(gStreaming3_00489FF8, model + 0xF);
}

u8 CStreaming_IsModelLoadedById(s32 idx) __asm__("FUN_003cbaf8");
u8 CStreaming_IsModelLoadedById(s32 idx) {
    return Streaming3Fn_003cbdc8(CStreaming_GetStreamIndexType0(idx));
}
#else
s32 CStreaming_GetModelStatusById(s32 idx) {
    return Streaming3Fn_003c6738(gStreaming3_00489FF8, CStreaming_GetStreamIndexType2(idx));
}

s32 CStreaming_GetOffsetModelStatus(s32 model) {
    return Streaming3Fn_003c6738(gStreaming3_00489FF8, model + 0xF);
}

u8 CStreaming_IsModelLoadedById(s32 idx) {
    return Streaming3Fn_003cbdc8(CStreaming_GetStreamIndexType0(idx));
}
#endif

#ifdef NON_MATCHING
s32 CStreaming_GetStreamIndexType0(s32 idx) __asm__("FUN_003cbb20");
s32 CStreaming_GetStreamIndexType0(s32 idx) {
    return Streaming3Fn_003c66d0(gStreaming3_00489FF8, idx);
}

s32 CStreaming_GetStreamIndexType1(s32 idx) __asm__("FUN_003cbb48");
s32 CStreaming_GetStreamIndexType1(s32 idx) {
    return Streaming3Fn_003c66e0(gStreaming3_00489FF8, idx);
}

s32 CStreaming_GetStreamIndexType2(s32 idx) __asm__("FUN_003cbb70");
s32 CStreaming_GetStreamIndexType2(s32 idx) {
    return Streaming3Fn_003c66f0(gStreaming3_00489FF8, idx);
}
#else
s32 CStreaming_GetStreamIndexType0(s32 idx) {
    return Streaming3Fn_003c66d0(gStreaming3_00489FF8, idx);
}

s32 CStreaming_GetStreamIndexType1(s32 idx) {
    return Streaming3Fn_003c66e0(gStreaming3_00489FF8, idx);
}

s32 CStreaming_GetStreamIndexType2(s32 idx) {
    return Streaming3Fn_003c66f0(gStreaming3_00489FF8, idx);
}
#endif

#ifdef NON_MATCHING
void CStreaming_RequestModelType2(s32 idx, u32 flags) __asm__("FUN_003cbb98");
void CStreaming_RequestModelType2(s32 idx, u32 flags) {
    Streaming3Fn_003c7ed8(gStreaming3_00489FF8, Streaming3Fn_003c66f0(gStreaming3_00489FF8, idx), flags, NULL);
}

void CStreaming_RequestModelType0(s32 idx, u32 flags) __asm__("FUN_003cbbe8");
void CStreaming_RequestModelType0(s32 idx, u32 flags) {
    Streaming3Fn_003c7ed8(gStreaming3_00489FF8, Streaming3Fn_003c66d0(gStreaming3_00489FF8, idx), flags, NULL);
}

void CStreaming_RequestModelType1(s32 idx, u32 flags) __asm__("FUN_003cbc38");
void CStreaming_RequestModelType1(s32 idx, u32 flags) {
    Streaming3Fn_003c7ed8(gStreaming3_00489FF8, Streaming3Fn_003c66e0(gStreaming3_00489FF8, idx), flags, NULL);
}
#else
void CStreaming_RequestModelType2(s32 idx, u32 flags) {
    Streaming3Fn_003c7ed8(gStreaming3_00489FF8, Streaming3Fn_003c66f0(gStreaming3_00489FF8, idx), flags, NULL);
}

void CStreaming_RequestModelType0(s32 idx, u32 flags) {
    Streaming3Fn_003c7ed8(gStreaming3_00489FF8, Streaming3Fn_003c66d0(gStreaming3_00489FF8, idx), flags, NULL);
}

void CStreaming_RequestModelType1(s32 idx, u32 flags) {
    Streaming3Fn_003c7ed8(gStreaming3_00489FF8, Streaming3Fn_003c66e0(gStreaming3_00489FF8, idx), flags, NULL);
}
#endif

#ifdef NON_MATCHING
void CStreaming_RemoveModelType2(s32 idx) __asm__("FUN_003cbc88");
void CStreaming_RemoveModelType2(s32 idx) {
    Streaming3Fn_003c8618(gStreaming3_00489FF8, Streaming3Fn_003c66f0(gStreaming3_00489FF8, idx));
}

void CStreaming_RemoveModelType1(s32 idx) __asm__("FUN_003cbcc0");
void CStreaming_RemoveModelType1(s32 idx) {
    Streaming3Fn_003c8618(gStreaming3_00489FF8, Streaming3Fn_003c66e0(gStreaming3_00489FF8, idx));
}

void CStreaming_ResetRequestList(void) __asm__("FUN_003cbcf8");
void CStreaming_ResetRequestList(void) {
    Streaming3Fn_0047ebf8(&gStreaming3_00489FF8->m_requestList);
}
#else
void CStreaming_RemoveModelType2(s32 idx) {
    Streaming3Fn_003c8618(gStreaming3_00489FF8, Streaming3Fn_003c66f0(gStreaming3_00489FF8, idx));
}

void CStreaming_RemoveModelType1(s32 idx) {
    Streaming3Fn_003c8618(gStreaming3_00489FF8, Streaming3Fn_003c66e0(gStreaming3_00489FF8, idx));
}

void CStreaming_ResetRequestList(void) {
    Streaming3Fn_0047ebf8((u8*)gStreaming3_00489FF8 + 0xD8);
}
#endif

#ifdef NON_MATCHING
void RemoveLoadedVehicle(void) {
    CStreaming_RemoveLoadedVehicle(gStreaming3_00489FF8);
}
#else
void RemoveLoadedVehicle(void) {
    CStreaming_RemoveLoadedVehicle(gStreaming3_00489FF8);
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/streaming3", func_003CBD48);

void Streaming3Fn_003cbd50(void) {
    RemoveAllUnusedModels(gStreaming3_00489FF8);
}

#ifdef NON_MATCHING
void EnableStreaming(void) {
    CStreaming_EnableStreaming(gStreaming3_00489FF8);
}

void DisableStreaming(void) {
    CStreaming_DisableStreaming(gStreaming3_00489FF8);
}
#else
void EnableStreaming(void) {
    CStreaming_EnableStreaming(gStreaming3_00489FF8);
}

void DisableStreaming(void) {
    CStreaming_DisableStreaming(gStreaming3_00489FF8);
}
#endif

u8 Streaming3Fn_003cbdc8(s32 model) {
    return Streaming3Fn_003c66b0(gStreaming3_00489FF8, model)->m_flags;
}

s32 Streaming3Fn_003cbdf8(void) {
    return gStreaming3_00489FF8->m_numStreamInfo;
}

INCLUDE_ASM("asm/nonmatchings/streaming3", func_003CBE08);

#ifdef NON_MATCHING
void CStreaming_Update3c7c58(void) __asm__("FUN_003cbe10");
void CStreaming_Update3c7c58(void) {
    Streaming3Fn_003c7c58(gStreaming3_00489FF8);
}
#else
void CStreaming_Update3c7c58(void) {
    Streaming3Fn_003c7c58(gStreaming3_00489FF8);
}
#endif

#ifdef NON_MATCHING
void CStreaming_Update3cb7d8(void) __asm__("FUN_003cbe38");
void CStreaming_Update3cb7d8(void) {
    StreamingNoOp(gStreaming3_00489FF8);
}
#else
void CStreaming_Update3cb7d8(void) {
    StreamingNoOp(gStreaming3_00489FF8);
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/streaming3", func_003CBE60);

#ifdef NON_MATCHING
void CStreaming_RequestAtPos3c89c0(void* pPos) __asm__("FUN_003cbe68");
void CStreaming_RequestAtPos3c89c0(void* pPos) {
    Streaming3Fn_003c89c0(gStreaming3_00489FF8, pPos);
}
#else
void CStreaming_RequestAtPos3c89c0(void* pos) {
    Streaming3Fn_003c89c0(gStreaming3_00489FF8, pos);
}
#endif

#ifdef NON_MATCHING
void CStreaming_RequestAtPos3c8a00(void* pPos) __asm__("FUN_003cbe90");
void CStreaming_RequestAtPos3c8a00(void* pPos) {
    Streaming3Fn_003c8a00(gStreaming3_00489FF8, pPos);
}
#else
void CStreaming_RequestAtPos3c8a00(void* pos) {
    Streaming3Fn_003c8a00(gStreaming3_00489FF8, pos);
}
#endif

#ifdef NON_MATCHING
void CStreaming_Call3c6780(s32 modelIndex) __asm__("FUN_003cbeb8");
void CStreaming_Call3c6780(s32 modelIndex) {
    Streaming3Fn_003c6780(gStreaming3_00489FF8, modelIndex);
}
#else
void CStreaming_Call3c6780(s32 model) {
    Streaming3Fn_003c6780(gStreaming3_00489FF8, model);
}
#endif

#ifdef NON_MATCHING
void CStreaming_Call3c6890(s32 modelIndex) __asm__("FUN_003cbee0");
void CStreaming_Call3c6890(s32 modelIndex) {
    Streaming3Fn_003c6890(gStreaming3_00489FF8, modelIndex);
}
#else
void CStreaming_Call3c6890(s32 model) {
    Streaming3Fn_003c6890(gStreaming3_00489FF8, model);
}
#endif

#ifdef NON_MATCHING
void CStreaming_Call3c68f0(s32 modelIndex) __asm__("FUN_003cbf08");
void CStreaming_Call3c68f0(s32 modelIndex) {
    Streaming3Fn_003c68f0(gStreaming3_00489FF8, modelIndex);
}
#else
void CStreaming_Call3c68f0(s32 model) {
    Streaming3Fn_003c68f0(gStreaming3_00489FF8, model);
}
#endif

#ifdef NON_MATCHING
void CStreaming_Call3c68f0ByIndex(s32 index) __asm__("FUN_003cbf30");
void CStreaming_Call3c68f0ByIndex(s32 index) {
    Streaming3Fn_003c68f0(gStreaming3_00489FF8, CStreaming_GetStreamIndexType2(index));
}
#else
void CStreaming_Call3c68f0ByIndex(s32 idx) {
    Streaming3Fn_003c68f0(gStreaming3_00489FF8, CStreaming_GetStreamIndexType2(idx));
}
#endif

#ifdef NON_MATCHING
void CStreaming_Call3c68f0Offset(s32 modelIndex) __asm__("FUN_003cbf60");
void CStreaming_Call3c68f0Offset(s32 modelIndex) {
    Streaming3Fn_003c68f0(gStreaming3_00489FF8, modelIndex + 0xF);
}
#else
void CStreaming_Call3c68f0Offset(s32 model) {
    Streaming3Fn_003c68f0(gStreaming3_00489FF8, model + 0xF);
}
#endif

#ifdef NON_MATCHING
void CStreaming_Call3c6ae0(s32 modelIndex) __asm__("FUN_003cbf88");
void CStreaming_Call3c6ae0(s32 modelIndex) {
    Streaming3Fn_003c6ae0(gStreaming3_00489FF8, modelIndex);
}
#else
void CStreaming_Call3c6ae0(s32 model) {
    Streaming3Fn_003c6ae0(gStreaming3_00489FF8, model);
}
#endif

#ifdef NON_MATCHING
void CStreaming_Call3c68f0FromMappedIndex(s32 index) __asm__("FUN_003cbfb0");
void CStreaming_Call3c68f0FromMappedIndex(s32 index) {
    Streaming3Fn_003c68f0(gStreaming3_00489FF8, CStreaming_GetStreamIndexType2(index));
}
#else
void CStreaming_Call3c68f0FromMappedIndex(s32 idx) {
    Streaming3Fn_003c68f0(gStreaming3_00489FF8, CStreaming_GetStreamIndexType2(idx));
}
#endif

#ifdef NON_MATCHING
void CStreaming_Call3c6ae0Offset(s32 modelIndex) __asm__("FUN_003cbfe0");
void CStreaming_Call3c6ae0Offset(s32 modelIndex) {
    Streaming3Fn_003c6ae0(gStreaming3_00489FF8, modelIndex + 0xF);
}
#else
void CStreaming_Call3c6ae0Offset(s32 model) {
    Streaming3Fn_003c6ae0(gStreaming3_00489FF8, model + 0xF);
}
#endif

#ifdef NON_MATCHING
void CStreaming_Call3c6778(void) __asm__("FUN_003cc008");
void CStreaming_Call3c6778(void) {
    Streaming3Fn_003c6778(gStreaming3_00489FF8);
}
#else
void CStreaming_Call3c6778(void) {
    Streaming3Fn_003c6778(gStreaming3_00489FF8);
}
#endif

void Streaming3Fn_003cc030(u32 size) {
#ifdef NON_MATCHING
    MakeSpaceFor(gStreaming3_00489FF8, size);
#else
    MakeSpaceFor(gStreaming3_00489FF8, size);
#endif
}

void Streaming3Fn_003cc058(f32* pos) {
    DeleteRwObjectsAfterDeath(gStreaming3_00489FF8, reinterpret_cast<const CVector*>(pos));
}

void Streaming3Fn_003cc080(void) {
    RemoveCurrentZonesModels(gStreaming3_00489FF8);
}

void Streaming3Fn_003cc0a8(void* pos) {
    StreamZoneModels(gStreaming3_00489FF8, static_cast<CVector*>(pos));
}

#ifdef NON_MATCHING
void CStreaming_LoadAllRequestedModelsStub(void) __asm__("FUN_003cc0d0");
void CStreaming_LoadAllRequestedModelsStub(void) {
}
#else
void CStreaming_LoadAllRequestedModelsStub(void) {
}
#endif

#ifdef NON_MATCHING
void CStreaming_UnusedStub_3cc0d8(void) __asm__("FUN_003cc0d8");
void CStreaming_UnusedStub_3cc0d8(void) {
}
#else
void Streaming3Fn_003cc0d8(void) {
}
#endif

#ifdef NON_MATCHING
void CStreaming_UnusedStub_3cc0e0(void) __asm__("FUN_003cc0e0");
void CStreaming_UnusedStub_3cc0e0(void) {
}
#else
void CStreaming_UnusedStub_3cc0d8(void) {
}
#endif

#ifdef NON_MATCHING
s32 CStreaming_Call3c9080(s32 modelIndex) __asm__("FUN_003cc0e8");
s32 CStreaming_Call3c9080(s32 modelIndex) {
    return Streaming3Fn_003c9080(gStreaming3_00489FF8, modelIndex);
}
#else
s32 CStreaming_UnusedStub_3cc0e0(s32 idx) {
    return Streaming3Fn_003c9080(gStreaming3_00489FF8, idx);
}
#endif

INCLUDE_ASM("asm/nonmatchings/streaming3", func_003CC110);

void Streaming3Fn_003cc118(void) {
#ifdef NON_MATCHING
    DeleteAllRwObjects(gStreaming3_00489FF8);
#else
    DeleteAllRwObjects(gStreaming3_00489FF8);
#endif
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/streaming3", func_003CC140);

#ifdef NON_MATCHING
void CStreaming_SetDisableIslandLoad(s32 bDisable) __asm__("FUN_003cc148");
void CStreaming_SetDisableIslandLoad(s32 bDisable) {
    gStreaming3_00489FF8->m_bDisableIslandLoad = bDisable;
}
#else
void CStreaming_SetDisableIslandLoad(s32 val) {
    *(s32*)((u8*)gStreaming3_00489FF8 + 0xF0) = val;
}
#endif

void Streaming3Fn_003cc158(s32 model, u16 nextID) {
    Streaming3Fn_003c66b0(gStreaming3_00489FF8, model)->m_nextID = nextID;
}

INCLUDE_ASM("asm/nonmatchings/streaming3", func_003CC190);

}
