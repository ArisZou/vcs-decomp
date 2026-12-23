#include "common.h"
#include "CEntity.h"
#include "CBuilding.h"
#include "CPool.h"
#include "CAutomobile.h"
#include "CPed.h"
#include "CObject.h"
#include "CPad.h"
#include "CPlayerInfo.h"
#include "CRunningScript.h"

struct tCleanupEntity {
    s32 m_nHandle; // 0x00
    u8 m_nType;    // 0x04
    u8 m_pad[3];   // 0x05
};

struct CMissionCleanup {
    tCleanupEntity m_sEntities[50]; // 0x000
    u8 m_nCount;                    // 0x190
    u8 m_pad191[3];                 // 0x191
};

struct tUpsideDownCar {
    s32 m_nVehicleIndex; // 0x00
    u32 m_nTime;         // 0x04
};

struct CUpsideDownCarCheck {
    tUpsideDownCar m_sCars[6]; // 0x00
};

struct tStuckCar {
    s32 m_nVehicleIndex; // 0x00
    u8 m_pad04[0x0C];    // 0x04
    CVectorPad m_vecPos; // 0x10
    u32 m_nLastCheckTime;// 0x20
    f32 m_fRadius;       // 0x24
    u32 m_nCheckTime;    // 0x28
    u8 m_bStuck;         // 0x2C
    u8 m_pad2D[3];       // 0x2D
};

struct CStuckCarCheck {
    tStuckCar m_sCars[16]; // 0x000
};

struct CSavedWeapons {
    s32 m_aWeaponIds[10]; // 0x00
    s32 m_aAmmo[10];      // 0x28
    s32 m_nCount;         // 0x50
};

struct tBuildingSwap {
    union {
        CBuilding* m_pBuilding;
        u32 building;
    };
    union {
        s32 m_nNewModel;
        s32 newModel;
    };
    union {
        s32 m_nOldModel;
        s32 oldModel;
    };
};

struct tScriptMarkerPos {
    f32 x, y, z, pad;
};

struct tScriptMarker {
    CVectorPad pos; // 0x00
    s32 id;         // 0x10
    union {
        f32 m_fSize; // 0x14
        u32 unk14;
    };
    u16 gen;        // 0x18
    u8 active;      // 0x1A
    u8 pad1B;       // 0x1B
    u8 type;        // 0x1C
    u8 pad1D[3];    // 0x1D
};

struct tScriptSphere {
    u32 m_nPrev;          // 0x00
    tScriptSphere* m_pNext; // 0x04
    u32 m_nId;            // 0x08
    f32 m_fX;             // 0x0C
    f32 m_fY;             // 0x10
    f32 m_fZ;             // 0x14
    f32 m_fSize;          // 0x18
    u8 m_nType;           // 0x1C
    u8 m_pad1D[3];        // 0x1D
    u8 m_nFlareType;      // 0x20
    u8 m_pad21[3];        // 0x21
    u8 m_nRed;            // 0x24
    u8 m_nGreen;          // 0x25
    u8 m_nBlue;           // 0x26
    u8 m_pad27;           // 0x27
};

struct CScriptSphereList {
    u32 m_nUnused;          // 0x00
    tScriptSphere* m_pHead; // 0x04
};

static inline f32 Sqrt(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

extern "C" {
    extern CPool* ms_pPedPool __asm__("D_00487A94");
    extern CPool* ms_pVehiclePool __asm__("D_00487A98");
    extern CPool* ms_pObjectPool __asm__("D_00487AA4");
    extern void* TheZones __asm__("D_00488C60");
    extern s32 CGame_currLevel __asm__("D_004CD118");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern u32 gTheScripts_004CD330 __asm__("D_004CD330");
    extern u32 gTheScripts_004CD334 __asm__("D_004CD334");
    extern s32 CPopulation_m_AllRandomPedsThisType __asm__("D_00487FFC");
    extern s16 gTheScripts_004883AE __asm__("D_004883AE");
    extern s16 gTheScripts_004883AC __asm__("D_004883AC");
    extern f32 gTheScripts_00487FF8 __asm__("D_00487FF8");
    extern f32 CCarCtrl_CarDensityMultiplier __asm__("D_0048A968");
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern s32 TheHud __asm__("D_0048F374");
    extern s32 CGame_currArea __asm__("D_00489F7C");
    extern void* gTimeCycle __asm__("D_00486838");
    extern u8 gTheScripts_0050AB75 __asm__("D_0050AB75");
    extern f32 gTheScripts_00489EC4 __asm__("D_00489EC4");
    extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
    extern u8 gTheScripts_004CD3BD __asm__("D_004CD3BD");
    extern s32 gTheScripts_004CD3C0 __asm__("D_004CD3C0");
    extern s32 gTheScripts_0048A17C __asm__("D_0048A17C");
    extern s32 gTheScripts_0048A180 __asm__("D_0048A180");
    extern s32 gTheScripts_004CD29C __asm__("D_004CD29C");
    extern u8 TheCamera[] __asm__("D_006F44D0");
    extern u8 DMAudio[] __asm__("D_00520D60");
    extern u8 gTheScripts_0072F8A0[] __asm__("D_0072F8A0");
    extern u8 gTheScripts_0050CB10[] __asm__("D_0050CB10");

    void* CPedPool_GetAt(CPool* pool, s32 handle) __asm__("FUN_00471788");
    void* CVehiclePool_GetAt(CPool* pool, s32 handle) __asm__("FUN_004717d0");
    void* CObjectPool_GetAt(CPool* pool, s32 handle) __asm__("FUN_00471818");
    s32 CTheZones_GetLevelFromPosition(void* zones, CVectorPad* pos) __asm__("FUN_00367880");
    s32 TheScriptsFn_0010d490(s32 level) __asm__("FUN_0010d490");
    u8* FindPlayerPed(void) __asm__("FUN_0024a430");
    void TheScriptsFn_0040c340(void) __asm__("FUN_0040c340");
    void TheScriptsFn_003ab6d8(void) __asm__("FUN_003ab6d8");
    void CCamera_Restore(void* cam) __asm__("FUN_0037bf30");
    void TheScriptsFn_0037c800(void* cam) __asm__("FUN_0037c800");
    void CHud_Alloc(void) __asm__("FUN_00470cf8");
    void TheScriptsFn_0031f3d0(s32 a, s32 b) __asm__("FUN_0031f3d0");
    void TheScriptsFn_0031f3d8(s32 a, s32 b) __asm__("FUN_0031f3d8");
    void TheScriptsFn_001ce6c8(void* a, s32 b) __asm__("FUN_001ce6c8");
    void TheScriptsFn_002fabe8(void* a, u8 b) __asm__("FUN_002fabe8");
    void TheScriptsFn_003e4260(void) __asm__("FUN_003e4260");
    void TheScriptsFn_003cbd78(void) __asm__("FUN_003cbd78");
    s32 TheScriptsFn_0031f3e8(s32 a) __asm__("FUN_0031f3e8");
    void TheScriptsFn_0031f3f0(s32 a, s32 b) __asm__("FUN_0031f3f0");
    void CHud_SetHelpMessage(s32 a, s32 b, s32 c, s32 d, s32 e) __asm__("FUN_0031c180");
    void CPlayerInfo_MakePlayerSafe(void* a, s32 b) __asm__("FUN_0024a940");
    u8* GetPad(s32 a) __asm__("FUN_002852a8");
    void TheScriptsFn_00283900(void* a, s32 b) __asm__("FUN_00283900");
    void TheScriptsFn_002fad40(void* a, s32 b) __asm__("FUN_002fad40");
    void TheScriptsFn_00181b78(void) __asm__("FUN_00181b78");
    void TheScriptsFn_0025aee0(void* ped, s32 b, void* c) __asm__("FUN_0025aee0");
    void TheScriptsFn_0025b178(void* veh) __asm__("FUN_0025b178");
    void TheScriptsFn_0025b1f8(void* obj) __asm__("FUN_0025b1f8");
    s32 TheScriptsFn_003cbdf8(void) __asm__("FUN_003cbdf8");
    u64 CStreaming_GetModelFlags(s32 model) __asm__("FUN_003cbdc8");
    void TheScriptsFn_003cbf08(s32 model) __asm__("FUN_003cbf08");
    s32 FloatToInt(f32 val) __asm__("FUN_0030c984");
    s32 StrLen(const char* s) __asm__("FUN_0045d680");
    void FormatString(char* dst, const char* fmt, ...) __asm__("FUN_0045f378");
    void TheScriptsFn_00179208(void) __asm__("FUN_00179208");
    void* GetMainHeap(void) __asm__("FUN_002bb658");
    void HeapFree(void* heap, void* ptr) __asm__("FUN_002bc9f8");

#ifdef NON_MATCHING
    CMissionCleanup* CMissionCleanup_ctor(CMissionCleanup* self) __asm__("FUN_00253980");
    void CMissionCleanup_Init(CMissionCleanup* self) __asm__("FUN_002539a8");
    tCleanupEntity* CMissionCleanup_FindFree(CMissionCleanup* self, void* unused) __asm__("FUN_002539d8");
#endif
    void CMissionCleanup_Init(CMissionCleanup* self) __asm__("FUN_002539a8");
    tCleanupEntity* CMissionCleanup_FindFree(CMissionCleanup* self, void* param) __asm__("FUN_002539d8");
    void CMissionCleanup_CheckIfCollisionHasLoadedForMissionObjects(CMissionCleanup* self) __asm__("FUN_00253a10");
    void CMissionCleanup_RemoveEntityFromList(CMissionCleanup* self, s32 handle, u8 type, void* pScript, s32 bDontRemove) __asm__("FUN_00253de0");
    void CMissionCleanup_Process(CMissionCleanup* self, void* pScript, s32 bForce) __asm__("FUN_00253f98");
#ifdef NON_MATCHING
    void CUpsideDownCarCheck_Init(CUpsideDownCarCheck* self) __asm__("FUN_00254440");
#endif
    void CUpsideDownCarCheck_Init(CUpsideDownCarCheck* self) __asm__("FUN_00254440");
    s32 CUpsideDownCarCheck_IsCarUpsideDown(CUpsideDownCarCheck* self, s32 carHandle) __asm__("FUN_00254480");
    void CUpsideDownCarCheck_UpdateTimers(CUpsideDownCarCheck* self) __asm__("FUN_00254580");
    bool CUpsideDownCarCheck_HasCarBeenUpsideDownForAWhile(CUpsideDownCarCheck* self, s32 carHandle) __asm__("FUN_00254738");
    void CStuckCarCheck_Init(CStuckCarCheck* self) __asm__("FUN_00254790");
    void CStuckCarCheck_Process(CStuckCarCheck* self) __asm__("FUN_00254810");
    void CStuckCarCheck_AddCarToCheck(f32 radius, CStuckCarCheck* self, s32 carHandle, u32 checkTime) __asm__("FUN_002549b0");
    void CStuckCarCheck_RemoveCarFromCheck(CStuckCarCheck* self, s32 carHandle) __asm__("FUN_00254ab0");
    bool CStuckCarCheck_IsCarStuck(CStuckCarCheck* self, s32 carHandle) __asm__("FUN_00254b40");
    void CRunningScript_StoreParameters(CRunningScript* script, u32* pIp, s16 count) __asm__("FUN_00254f70");
    void* GetPointerToScriptVariable(CRunningScript* script, u32* pIp) __asm__("FUN_00254ff8");
    s32 CRunningScript_GetScriptSpaceOffset(CRunningScript* script, s32 ptr) __asm__("FUN_00254fe8");
    void* TheScriptsFn_00255168(void* script, u32* pIp, s16 type) __asm__("FUN_00255168");
    s32 CTheScripts_FindScriptIndexByHash(u64 hash) __asm__("FUN_00255188");
    void CRunningScript_Init(CRunningScript* script) __asm__("FUN_002551d0");
    void CTheScripts_Shutdown(void) __asm__("FUN_00255290");
    s32 CTheScripts_Init(s32 bLoadData) __asm__("FUN_00255308");
    void CTheScripts_Process(void) __asm__("FUN_002559c8");
    void CTheScripts_SavePlayerWeapons(void) __asm__("FUN_00255de0");
    void CTheScripts_RestorePlayerWeapons(void) __asm__("FUN_00255e70");
    s32 CRunningScript_CollectParameters(CRunningScript* script, u32* pIp, s16 count, s32* params) __asm__("FUN_00254b90");
    s32 CRunningScript_CollectNextParameterWithoutIncreasingPC(CRunningScript* script, u32 ip) __asm__("FUN_00254dc8");
    void CRunningScript_RemoveScriptFromList(CRunningScript* script, CRunningScript** list) __asm__("FUN_002558f0");
    void CRunningScript_AddScriptToList(CRunningScript* script, CRunningScript** list) __asm__("FUN_00255928");
    CRunningScript* CTheScripts_StartNewScript(u32 ip) __asm__("FUN_00255950");
    void CTheScripts_StartTestScript(void) __asm__("FUN_00255d88");
    void CRunningScript_Process(CRunningScript* script) __asm__("FUN_00255fa8");
    s32 CTheScripts_IsPlayerOnAMission(void) __asm__("FUN_00255da8");
    s8 TheScriptsFn_002560d8(void* script) __asm__("FUN_002560d8");
    s8 CRunningScript_ProcessOneCommand(CRunningScript* script) __asm__("FUN_002560d8");
    void CRunningScript_ReturnFromGosubOrFunction(CRunningScript* script) __asm__("FUN_00256180");
    s32 CTheScripts_GetNewScriptMarkerHandle(u32 idx) __asm__("FUN_002562a8");
    s32 CTheScripts_GetNewScriptMarkerHandle(u32 idx) __asm__("FUN_002562a8");
    s32 CTheScripts_GetScriptMarkerIndex(s32 handle) __asm__("FUN_002562f8");
    s32 CTheScripts_GetScriptMarkerIndex(s32 handle) __asm__("FUN_002562f8");
    void CTheScripts_RenderScriptMarkers(void) __asm__("FUN_00256338");
    s32 CTheScripts_CreateScriptMarker(s32 baseId, tScriptMarkerPos* pos, u8 type, f32 size) __asm__("FUN_002564a8");
    void CTheScripts_RemoveScriptMarker(s32 handle) __asm__("FUN_00256548");
    void CTheScripts_SwapNearestBuildingModel(f32 x, f32 y, f32 z, f32 radius, s32 oldModel, s32 newModel) __asm__("FUN_00256588");
    void CTheScripts_AddToBuildingSwapArray(CBuilding* pBuilding, s32 oldModel, s32 newModel) __asm__("FUN_00256868");
    void CTheScripts_UndoBuildingSwaps(void) __asm__("FUN_00256a48");
    s32 CRunningScript_CollectLocateParameters(CRunningScript* script, u32* pIp, s32 b3d) __asm__("FUN_00256b58");
    void CRunningScript_CharInAngledArea2DCheck(CRunningScript* script) __asm__("FUN_00256c20");
    void* TheScriptsFn_0016eb38(f32 size, f32 pulseFraction, u32 id, u16 type, CVectorPad* pos, u8 r, u8 g, u8 bl, u8 al, u16 pulsePeriod) __asm__("FUN_0016eb38");
    void* TheScriptsFn_0016c4b0(f32 size, f32 pulseFraction, f32 brightness, u32 id, u16 type, CVectorPad* pos, u8 r, u8 g, u8 bl, u8 al, u16 pulsePeriod, s16 rotateRate, CVectorPad* dir, u8 forcePos, u8 active) __asm__("FUN_0016c4b0");
    f32 CWorld_FindGroundZForCoord(f32 x, f32 y) __asm__("FUN_00196778");
    void TheScriptsFn_00194ec8(f32 radius, s32 model, CVectorPad* pos, s32 a, s16* outCount, s32 maxCount, CEntity** outEnts, s32 b, s32 c) __asm__("FUN_00194ec8");
    void TheScriptsFn_00195288(f32 radius, s32 model, void* sectorList, CVectorPad* pos, s32 a, s16* outCount, s32 maxCount, CEntity** outEnts) __asm__("FUN_00195288");
    void TheScriptsFn_0032e660(CBuilding* building, s32 model) __asm__("FUN_0032e660");
    void TheScriptsFn_0018c3d0(void* a) __asm__("FUN_0018c3d0");
    void TheScriptsFn_001790f0(const char* a) __asm__("FUN_001790f0");
    s32 TheScriptsFn_00179188(const char* a, const char* b) __asm__("FUN_00179188");
    void CFileMgr_Read(s32 fd, void* buf, s32 size) __asm__("FUN_001791a8");
    void TheScriptsFn_002e5688(void) __asm__("FUN_002e5688");
    void* HeapAlloc(void* heap, s32 size) __asm__("FUN_002bc730");
    void ZeroMemory(void* dst, s32 val, s32 size) __asm__("FUN_0045cfb8");
    void TheScriptsFn_0025b260(s32 a) __asm__("FUN_0025b260");
    void TheScriptsFn_0025b380(s32 a) __asm__("FUN_0025b380");
    void TheScriptsFn_0025b420(void) __asm__("FUN_0025b420");
    void SetRGBA(CRGBA* col, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_003287d8");
    s32 TheScriptsFn_003adae0(void) __asm__("FUN_003adae0");
    void CCoronas_RegisterCorona(f32 a, f32 b, s32 c, f32 d, void* e, u8 r, u8 g, u8 b2, u8 a2, void* pos, u8 f, u8 g2) __asm__("FUN_0027dd10");
    u8* GetWeaponInfoForType(s32 weapon) __asm__("FUN_00407120");
    void CStreaming_RequestModel(s32 model, s32 a, s32 b) __asm__("FUN_003cb900");
    void CStreaming_LoadAllRequestedModels(s32 a) __asm__("FUN_003cba50");
    void SetModelIsDeletable(s32 model) __asm__("FUN_003cbeb8");
    void CPed_GiveWeapon(void* ped, s32 weapon, s32 ammo, s32 b) __asm__("FUN_001ffe90");
    void TheScriptsFn_00258c18(void* script) __asm__("FUN_00258c18");
}

extern "C" {

#ifdef NON_MATCHING
CMissionCleanup* CMissionCleanup_ctor(CMissionCleanup* self) {
    CMissionCleanup_Init(self);
    return self;
}

void CMissionCleanup_Init(CMissionCleanup* self) {
    self->m_nCount = 0;
    for (u16 i = 0; i < 50; i++) {
        self->m_sEntities[i].m_nType = 0;
        self->m_sEntities[i].m_nHandle = 0;
    }
}

tCleanupEntity* CMissionCleanup_FindFree(CMissionCleanup* self, void*) {
    tCleanupEntity* entry = self->m_sEntities;
    for (u16 i = 0; i < 50; i++, entry++) {
        if (entry->m_nType == 0) {
            return entry;
        }
    }
    return NULL;
}
#else
extern "C" {
    CMissionCleanup* CMissionCleanup_ctor(CMissionCleanup* self) __asm__("FUN_00253980");
    void CMissionCleanup_Init(CMissionCleanup* self) __asm__("FUN_002539a8");
    tCleanupEntity* CMissionCleanup_FindFree(CMissionCleanup* self, void*) __asm__("FUN_002539d8");
    void TheScriptsFn_00253d80(CMissionCleanup* self, s32 handle, u8 type, void* param4) __asm__("FUN_00253d80");
    void CUpsideDownCarCheck_Init(CUpsideDownCarCheck* self) __asm__("FUN_00254440");
    void CUpsideDownCarCheck_AddCarToCheck(CUpsideDownCarCheck* self, s32 carHandle) __asm__("FUN_00254680");
    void CUpsideDownCarCheck_RemoveCarFromCheck(CUpsideDownCarCheck* self, s32 carHandle) __asm__("FUN_002546f0");
    void TheScriptsFn_00254f70(void* script, u32* pIp, s16 count) __asm__("FUN_00254f70");
    s32 TheScriptsFn_00254fe8(void* script, s32 ptr) __asm__("FUN_00254fe8");
    void* TheScriptsFn_00255168(void* script, u32* pIp, s16 type) __asm__("FUN_00255168");
    void TheScriptsFn_002558f0(void* script, void* list) __asm__("FUN_002558f0");
    void TheScriptsFn_00255928(void* script, void* list) __asm__("FUN_00255928");
    void* TheScriptsFn_00255950(u32 ip) __asm__("FUN_00255950");
    s8 TheScriptsFn_002560d8(void* script) __asm__("FUN_002560d8");
    void CTheScripts_AddToInvisibilitySwapArray(void* entity, s32 bVisible) __asm__("FUN_00256978");
    void CTheScripts_UndoEntityInvisibilitySettings(void) __asm__("FUN_00256b08");
}

CMissionCleanup* CMissionCleanup_ctor(CMissionCleanup* self) {
    CMissionCleanup_Init(self);
    return self;
}

void CMissionCleanup_Init(CMissionCleanup* self) {
    self->m_nCount = 0;
    for (u16 i = 0; i < 50; i++) {
        self->m_sEntities[i].m_nType = 0;
        self->m_sEntities[i].m_nHandle = 0;
    }
}

tCleanupEntity* CMissionCleanup_FindFree(CMissionCleanup* self, void*) {
    tCleanupEntity* p = self->m_sEntities;
    for (u16 i = 0; i < 50; i++) {
        if (p->m_nType == 0) {
            return p;
        }
        p++;
    }
    return NULL;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CMissionCleanup_CheckIfCollisionHasLoadedForMissionObjects(CMissionCleanup* self) {
    tCleanupEntity* p = self->m_sEntities;
    for (s32 i = 0; i < 50; i++, p++) {
        u8 type = p->m_nType;
        if (type == 0) continue;
        switch (type) {
        case 1: {
            CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, p->m_nHandle));
            if (veh != NULL) {
                s32 level = CTheZones_GetLevelFromPosition(TheZones, &veh->m_matrix.pos);
                if (level == 0) level = CGame_currLevel;
                if (TheScriptsFn_0010d490(level) != 0) {
                    if (veh->m_bFlag43) {
                        veh->m_bFlag43 = 0;
                        if (!veh->m_bFlag11) {
                            veh->AddToMovingList();
                        }
                    }
                } else if (!veh->m_bFlag43 &&
                           veh->m_vehType != 4 && veh->m_vehType != 5 &&
                           veh->GetVehicleAppearance() != 3 &&
                           veh->GetVehicleAppearance() != 4 &&
                           veh->GetVehicleAppearance() != 5) {
                    if (!veh->m_bFlag43 && !veh->m_bFlag11) {
                        veh->RemoveFromMovingList();
                    }
                    veh->m_bFlag43 = 1;
                }
            }
            break;
        }
        case 2: {
            CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, p->m_nHandle));
            if (ped != NULL) {
                s32 level = CTheZones_GetLevelFromPosition(TheZones, &ped->m_matrix.pos);
                if (level == 0) level = CGame_currLevel;
                CEntity* attached = ped->m_attachedTo;
                if (!ped->m_bFlag43) {
                    if ((attached == NULL || attached->m_bFlag43 || attached->m_bFlag11) &&
                        TheScriptsFn_0010d490(level) == 0) {
                        if (!ped->m_bFlag43 && !ped->m_bFlag11) {
                            ped->RemoveFromMovingList();
                        }
                        ped->m_bFlag43 = 1;
                    }
                } else {
                    if ((attached == NULL || attached->m_bFlag43 || attached->m_bFlag11) &&
                        TheScriptsFn_0010d490(level) == 0) {
                        continue;
                    }
                    ped->m_bFlag43 = 0;
                    if (!ped->m_bFlag11) {
                        ped->AddToMovingList();
                    }
                }
            }
            break;
        }
        case 3: {
            CObject* obj = static_cast<CObject*>(CObjectPool_GetAt(ms_pObjectPool, p->m_nHandle));
            if (obj != NULL) {
                s32 level = CTheZones_GetLevelFromPosition(TheZones, &obj->m_matrix.pos);
                if (level == 0) level = CGame_currLevel;
                if (TheScriptsFn_0010d490(level) == 0) {
                    if (!obj->m_bFlag43 && !obj->m_bFlag11) {
                        obj->RemoveFromMovingList();
                    }
                    obj->m_bFlag43 = 1;
                } else if (obj->m_bFlag43) {
                    obj->m_bFlag43 = 0;
                    if (!obj->m_bFlag11) {
                        obj->AddToMovingList();
                    }
                }
            }
            break;
        }
        }
    }
}

#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00253a10);
#endif

extern "C" void TheScriptsFn_00253d80(CMissionCleanup* self, s32 handle, u8 type, void* param4) {
    tCleanupEntity* e = CMissionCleanup_FindFree(self, param4);
    if (e != NULL) {
        e->m_nHandle = handle;
        e->m_nType = type;
        self->m_nCount++;
    }
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CMissionCleanup_RemoveEntityFromList(CMissionCleanup* self, s32 handle, u8 type, void* pScript, s32 bDontRemove) {
    (void)pScript;
    tCleanupEntity* p = self->m_sEntities;
    for (u16 i = 0; i < 50; i++, p++) {
        u8 t = p->m_nType;
        if (t == type && p->m_nHandle == handle) {
            CPhysical* phys = NULL;
            switch (t) {
            case 2:
                phys = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, handle));
                break;
            case 1:
                phys = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, handle));
                break;
            case 3:
                phys = static_cast<CObject*>(CObjectPool_GetAt(ms_pObjectPool, handle));
                break;
            default:
                break;
            }
            if (phys != NULL && phys->m_bFlag43) {
                phys->m_bFlag43 = 0;
                if (!phys->m_bFlag11 && bDontRemove == 0) {
                    phys->AddToMovingList();
                }
            }
            p->m_nHandle = 0;
            p->m_nType = 0;
            self->m_nCount--;
        }
    }
}

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CMissionCleanup_Process(CMissionCleanup* self, void* pScript, s32 bForce) {
    gTheScripts_004CD330 = 0;
    CPopulation_m_AllRandomPedsThisType = -1;
    gTheScripts_004883AE = 1;
    gTheScripts_004CD334 = 0;
    gTheScripts_004883AC = 1;
    gTheScripts_00487FF8 = 1.0f;
    CCarCtrl_CarDensityMultiplier = 1.0f;
    CPed* playerPed = reinterpret_cast<CPed*>(FindPlayerPed());
    playerPed->GetWanted()->m_fCrimeSensitivity = 1.0f;
    TheScriptsFn_0040c340();
    TheScriptsFn_003ab6d8();
    if (gPlayers[PlayerInFocus].m_pRemoteVehicle == NULL) {
        CCamera_Restore(TheCamera);
    }
    TheScriptsFn_0037c800(TheCamera);
    if (TheHud == 0) CHud_Alloc();
    TheScriptsFn_0031f3d0(TheHud, 0);
    if (TheHud == 0) CHud_Alloc();
    TheScriptsFn_0031f3d8(TheHud, 0);
    if (CGame_currArea == 0 || bForce != 0) {
        TheScriptsFn_001ce6c8(gTimeCycle, 0);
    }
    for (u16 i = 0; i < 5; i++) {
        TheScriptsFn_002fabe8(DMAudio, (u8)i);
    }
    TheScriptsFn_003e4260();
    TheScriptsFn_003cbd78();
    if (TheHud == 0) CHud_Alloc();
    if (TheScriptsFn_0031f3e8(TheHud) != 4) {
        if (TheHud == 0) CHud_Alloc();
        if (TheScriptsFn_0031f3e8(TheHud) != 3) {
            if (TheHud == 0) CHud_Alloc();
            TheScriptsFn_0031f3f0(TheHud, -1);
        }
    }
    if (TheHud == 0) CHud_Alloc();
    CHud_SetHelpMessage(TheHud, 0, 0, 0, 1);
    gTheScripts_0050AB75 = 0;
    gTheScripts_00489EC4 = 1.0f;
    playerPed = gPlayers[0].m_pPed;
    playerPed->GetWanted()->m_bIgnoredByCops = false;
    playerPed->GetWanted()->m_bIgnoredByEveryone = false;
    gPlayers[0].MakePlayerSafe(false);
    playerPed->m_nPlayerFlagsCC8 |= 0x10000000000ULL;
    playerPed->m_nFadeDrunkenness = 0;
    TheScriptsFn_00283900(CPad::GetPad(0), 0);
    gPlayers[0].m_bDriveByAllowed = 1;
    CPad::GetPad(0)->m_fSensitivityX = 1.05f;
    CPad::GetPad(0)->m_fSensitivityY = 0.5f;
    TheScriptsFn_002fad40(DMAudio, 0);
    gTheScripts_004CD3BD = 1;
    gTheScripts_004CD3C0 = -1;
    gTheScripts_0048A17C = 0;
    gTheScripts_0048A180 = 0;
    gTheScripts_004CD29C = 0;
    CUpsideDownCarCheck_Init(reinterpret_cast<CUpsideDownCarCheck*>(gTheScripts_0072F8A0));
    CStuckCarCheck_Init(reinterpret_cast<CStuckCarCheck*>(gTheScripts_0050CB10));
    TheScriptsFn_00181b78();

    for (u16 i = 0; i < 50; i++) {
        u8 type = self->m_sEntities[i].m_nType;
        if (type != 0) {
            if (type == 2) {
                CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, self->m_sEntities[i].m_nHandle));
                if (ped != NULL) {
                    TheScriptsFn_0025aee0(ped, 0, pScript);
                }
            } else if (type == 1) {
                CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, self->m_sEntities[i].m_nHandle));
                if (veh != NULL) {
                    TheScriptsFn_0025b178(veh);
                }
            } else if (type == 3) {
                CObject* obj = static_cast<CObject*>(CObjectPool_GetAt(ms_pObjectPool, self->m_sEntities[i].m_nHandle));
                if (obj != NULL) {
                    TheScriptsFn_0025b1f8(obj);
                }
            }
            CMissionCleanup_RemoveEntityFromList(self, self->m_sEntities[i].m_nHandle, type, pScript, 0);
        }
    }

    s32 maxModels = TheScriptsFn_003cbdf8();
    for (s32 i = 1; i < maxModels; i++) {
        if ((CStreaming_GetModelFlags(i) & 2) != 0) {
            TheScriptsFn_003cbf08(i);
        }
    }
}

#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00253de0);
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00253f98);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CUpsideDownCarCheck_Init(CUpsideDownCarCheck* self) {
    for (u16 i = 0; i < 6; i++) {
        self->m_sCars[i].m_nVehicleIndex = -1;
        self->m_sCars[i].m_nTime = 0;
    }
}
#else
void CUpsideDownCarCheck_Init(CUpsideDownCarCheck* self) {
    for (u16 i = 0; i < 6; i++) {
        self->m_sCars[i].m_nVehicleIndex = -1;
        self->m_sCars[i].m_nTime = 0;
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CUpsideDownCarCheck_IsCarUpsideDown(CUpsideDownCarCheck* self, s32 carHandle) {
    (void)self;
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, carHandle));
    CVectorPad up = veh->GetUp();
    if (up.z <= -0.97f) {
        const CVectorPad& frictionSpeed = veh->m_vecFrictionMoveSpeed;
        if (Sqrt(frictionSpeed.x * frictionSpeed.x +
                 frictionSpeed.y * frictionSpeed.y +
                 frictionSpeed.z * frictionSpeed.z) < 0.01f) {
            const CVectorPad& moveSpeed = veh->m_vecMoveSpeed;
            if (Sqrt(moveSpeed.x * moveSpeed.x +
                     moveSpeed.y * moveSpeed.y +
                     moveSpeed.z * moveSpeed.z) < 0.02f) {
                return 1;
            }
        }
    }
    return 0;
}

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CUpsideDownCarCheck_UpdateTimers(CUpsideDownCarCheck* self) {
    s32 ms = FloatToInt(ms_fTimeStep * 20.0f);
    for (u16 i = 0; i < 6; i++) {
        CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, self->m_sCars[i].m_nVehicleIndex));
        if (veh != NULL) {
            if (CUpsideDownCarCheck_IsCarUpsideDown(self, self->m_sCars[i].m_nVehicleIndex) != 0) {
                self->m_sCars[i].m_nTime += ms;
            } else {
                self->m_sCars[i].m_nTime = 0;
            }
        } else {
            self->m_sCars[i].m_nVehicleIndex = -1;
            self->m_sCars[i].m_nTime = 0;
        }
    }
}

#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00254480);
INCLUDE_ASM("asm/nonmatchings/thescripts", func_00254578);
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00254580);
INCLUDE_ASM("asm/nonmatchings/thescripts", func_00254678);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CUpsideDownCarCheck_AddCarToCheck(CUpsideDownCarCheck* self, s32 carHandle) __asm__("FUN_00254680");
void CUpsideDownCarCheck_RemoveCarFromCheck(CUpsideDownCarCheck* self, s32 carHandle) __asm__("FUN_002546f0");

void CUpsideDownCarCheck_AddCarToCheck(CUpsideDownCarCheck* self, s32 carHandle) {
    u16 i = 0;
    while (i < 6) {
        i++;
    }
    i = 0;
    while (i < 6) {
        if (self->m_sCars[i].m_nVehicleIndex < 0) {
            break;
        }
        i++;
    }
    self->m_sCars[i].m_nVehicleIndex = carHandle;
    self->m_sCars[i].m_nTime = 0;
}

void CUpsideDownCarCheck_RemoveCarFromCheck(CUpsideDownCarCheck* self, s32 carHandle) {
    for (u16 i = 0; i < 6; i++) {
        if (self->m_sCars[i].m_nVehicleIndex == carHandle) {
            self->m_sCars[i].m_nVehicleIndex = -1;
            self->m_sCars[i].m_nTime = 0;
        }
    }
}
#else
void CUpsideDownCarCheck_AddCarToCheck(CUpsideDownCarCheck* self, s32 carHandle) {
    u16 i = 0;
    while (i < 6) i++;
    i = 0;
    while (i < 6) {
        if (self->m_sCars[i].m_nVehicleIndex < 0) break;
        i++;
    }
    self->m_sCars[i].m_nVehicleIndex = carHandle;
    self->m_sCars[i].m_nTime = 0;
}

void CUpsideDownCarCheck_RemoveCarFromCheck(CUpsideDownCarCheck* self, s32 carHandle) {
    for (u16 i = 0; i < 6; i++) {
        if (self->m_sCars[i].m_nVehicleIndex == carHandle) {
            self->m_sCars[i].m_nVehicleIndex = -1;
            self->m_sCars[i].m_nTime = 0;
        }
    }
}
#endif

#ifdef NON_MATCHING
bool CUpsideDownCarCheck_HasCarBeenUpsideDownForAWhile(CUpsideDownCarCheck* self, s32 carHandle) {
    for (u16 i = 0; i < 6; i++) {
        if (self->m_sCars[i].m_nVehicleIndex == carHandle) {
            return self->m_sCars[i].m_nTime > 1000;
        }
    }
    return false;
}
#else
bool CUpsideDownCarCheck_HasCarBeenUpsideDownForAWhile(CUpsideDownCarCheck* self, s32 carHandle) {
    for (u16 i = 0; i < 6; i++) {
        if (self->m_sCars[i].m_nVehicleIndex == carHandle) {
            if (self->m_sCars[i].m_nTime > 1000) {
                return true;
            }
            return false;
        }
    }
    return false;
}
#endif

extern s32 CTheScripts_ScriptSpace __asm__("D_0048741C");
extern u8 gTheScripts_0050C140[] __asm__("D_0050C140");
extern s32 ScriptParams[] __asm__("D_0050DEF8");
extern s32 gTheScripts_0050DEFC[] __asm__("D_0050DEFC");
extern s32 gTheScripts_004CD3CC __asm__("D_004CD3CC");
extern u16* gTheScripts_00487420 __asm__("D_00487420");
extern s32 gTheScripts_00487418 __asm__("D_00487418");
extern s32 gTheScripts_004CD3D0 __asm__("D_004CD3D0");
extern s32 gTheScripts_004CD3D4 __asm__("D_004CD3D4");
extern const char gTheScripts_004AE178[] __asm__("D_004AE178");
extern u8 gTheScripts_0072F8D0[] __asm__("D_0072F8D0");
extern u8* CTheScripts_pActiveScripts __asm__("D_004CD3C4");
extern u8* CTheScripts_pIdleScripts __asm__("D_004CD3C8");
extern CMissionCleanup CTheScripts_MissionCleanUp __asm__("D_0050C970");
extern u8 MusicManager[] __asm__("D_004E41E0");
extern s32 gTheScripts_004CD3E0 __asm__("D_004CD3E0");
extern s32 gTheScripts_004CD1CC __asm__("D_004CD1CC");
extern u8 CTheScripts_UsedObjectArray[] __asm__("D_0072A990");
extern s32 gTheScripts_004CD3E4 __asm__("D_004CD3E4");
extern const char gTheScripts_004AE190[] __asm__("D_004AE190");
extern const char gTheScripts_004AE198[] __asm__("D_004AE198");
extern const char gTheScripts_004AE1A8[] __asm__("D_004AE1A8");
extern const char gTheScripts_004AE0A0[] __asm__("D_004AE0A0");
extern s32 gTheScripts_004CD3D8 __asm__("D_004CD3D8");
extern s32 gTheScripts_004CD3DC __asm__("D_004CD3DC");
extern s32 gStreamingHeap[] __asm__("D_0051F420");
extern u8 gTheScripts_004CD3E6 __asm__("D_004CD3E6");
extern u8 gTheScripts_004CD3E7 __asm__("D_004CD3E7");
extern u32 gTheScripts_007404D0[] __asm__("D_007404D0");
extern u16 gTheScripts_004CD3E8 __asm__("D_004CD3E8");
extern u16 gTheScripts_004CD3EC __asm__("D_004CD3EC");
extern u16 gTheScripts_004CD3EE __asm__("D_004CD3EE");
extern u8 gTheScripts_004CD3F0 __asm__("D_004CD3F0");
extern s32 gTheScripts_004CD3F4 __asm__("D_004CD3F4");
extern s32 gTheScripts_004CD2A8 __asm__("D_004CD2A8");
extern u8 CHud_m_HideRadar __asm__("D_004CD121");
extern u8 gTheScripts_004CD120 __asm__("D_004CD120");
extern tScriptMarker gTheScripts_0050CE10[] __asm__("D_0050CE10");
extern intro_text_line CTheScripts_IntroTextLines[20] __asm__("D_0050D010");
extern u16 CTheScripts_NumberOfIntroTextLinesThisFrame __asm__("D_004CD3F8");
extern u16 gTheScripts_004CD3FA __asm__("D_004CD3FA");
extern intro_script_rectangle gTheScripts_0050DD30[16] __asm__("D_0050DD30");
extern u16 gTheScripts_004CD3FC __asm__("D_004CD3FC");
extern u32 gTheScripts_00740728[] __asm__("D_00740728");
extern s32 gTheScripts_0048742C __asm__("D_0048742C");
extern u8 gTheScripts_00487428 __asm__("D_00487428");
extern CScriptSphereList gTheScripts_0050DEF0 __asm__("D_0050DEF0");
extern CSavedWeapons gTheScripts_00740BB8 __asm__("D_00740BB8");
extern CRunningScript* gTheScripts_004CD400 __asm__("D_004CD400");
extern u8 gTheScripts_005147D2 __asm__("D_005147D2");
extern u8 gTheScripts_00514802 __asm__("D_00514802");
extern u32 gTheScripts_00740C10[] __asm__("D_00740C10");
extern s32 gTheScripts_00741210[] __asm__("D_00741210");
extern s32 gTheScripts_0074121C __asm__("D_0074121C");
extern u64 gTheScripts_004BEAF0[] __asm__("D_004BEAF0");
extern u8 gTheScripts_004AE4C0[] __asm__("D_004AE4C0");
extern u8 gTheScripts_004AE4C8[] __asm__("D_004AE4C8");
extern u8 gTheScripts_004AE4D0[] __asm__("D_004AE4D0");
extern u8* gWorldLists __asm__("D_0048646C");
extern u32 gTheScripts_00740AE8[] __asm__("D_00740AE8");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CStuckCarCheck_Init(CStuckCarCheck* self) {
    for (u16 i = 0; i < 16; i++) {
        tStuckCar* car = &self->m_sCars[i];
        CVectorPad resetPos(-5000.0f, -5000.0f, -5000.0f);
        car->m_nVehicleIndex = -1;
        car->m_vecPos = resetPos;
        car->m_bStuck = 0;
        car->m_nLastCheckTime = -1;
        car->m_fRadius = 0.0f;
        car->m_nCheckTime = 0;
    }
}

void CStuckCarCheck_Process(CStuckCarCheck* self) {
    u32 curTime = m_snTimeInMilliseconds;
    for (u16 i = 0; i < 16; i++) {
        tStuckCar* car = &self->m_sCars[i];
        if (car->m_nVehicleIndex < 0 || curTime <= car->m_nLastCheckTime + car->m_nCheckTime)
            continue;
        CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, car->m_nVehicleIndex));
        if (veh == NULL) {
            car->m_nVehicleIndex = -1;
            car->m_vecPos = CVectorPad(-5000.0f, -5000.0f, -5000.0f);
            car->m_nLastCheckTime = -1;
            car->m_fRadius = 0.0f;
            car->m_nCheckTime = 0;
            car->m_bStuck = 0;
        } else {
            const CVectorPad& pos = veh->m_matrix.pos;
            f32 dx = pos.x - car->m_vecPos.x;
            f32 dy = pos.y - car->m_vecPos.y;
            f32 dz = pos.z - car->m_vecPos.z;
            car->m_bStuck = Sqrt(dx * dx + dy * dy + dz * dz) < car->m_fRadius;
            car->m_vecPos = pos;
            car->m_nLastCheckTime = curTime;
        }
    }
}

void CStuckCarCheck_AddCarToCheck(f32 radius, CStuckCarCheck* self, s32 carHandle, u32 checkTime) {
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, carHandle));
    if (veh == NULL)
        return;
    s32 index = 0;
    while (index < 16 && self->m_sCars[index].m_nVehicleIndex >= 0)
        index++;
    tStuckCar* car = &self->m_sCars[index];
    car->m_nVehicleIndex = carHandle;
    car->m_vecPos = veh->m_matrix.pos;
    car->m_nLastCheckTime = m_snTimeInMilliseconds;
    car->m_fRadius = radius;
    car->m_nCheckTime = checkTime;
    car->m_bStuck = 0;
}

void CStuckCarCheck_RemoveCarFromCheck(CStuckCarCheck* self, s32 carHandle) {
    for (u16 i = 0; i < 16; i++) {
        tStuckCar* car = &self->m_sCars[i];
        if (car->m_nVehicleIndex != carHandle)
            continue;
        car->m_nVehicleIndex = -1;
        car->m_vecPos = CVectorPad(-5000.0f, -5000.0f, -5000.0f);
        car->m_bStuck = 0;
        car->m_nLastCheckTime = -1;
        car->m_fRadius = 0.0f;
        car->m_nCheckTime = 0;
    }
}

#else
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00254790);
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00254810);
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_002549b0);
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00254ab0);
#endif

#ifdef NON_MATCHING
bool CStuckCarCheck_IsCarStuck(CStuckCarCheck* self, s32 carHandle) {
    for (u16 i = 0; i < 16; i++) {
        if (self->m_sCars[i].m_nVehicleIndex == carHandle) {
            return self->m_sCars[i].m_bStuck != 0;
        }
    }
    return false;
}
#else
bool CStuckCarCheck_IsCarStuck(CStuckCarCheck* self, s32 carHandle) {
    for (u16 i = 0; i < 16; i++) {
        if (self->m_sCars[i].m_nVehicleIndex == carHandle) {
            if (self->m_sCars[i].m_bStuck != 0) {
                return true;
            }
            return false;
        }
    }
    return false;
}
#endif

#ifdef NON_MATCHING
s32 CRunningScript_CollectParameters(CRunningScript* script, u32* pIp, s16 count, s32* params) {
    s32 remaining = count;
    while (remaining != 0) {
        remaining--;
        u32 ip = *pIp;
        u8* scriptSpace = (u8*)CTheScripts_ScriptSpace;
        u8 type = scriptSpace[ip];
        *pIp = ip + 1;
        switch (type) {
        case 0:
            return remaining;
        case 1:
        case 2:
            *params = 0;
            break;
        case 3:
            *params = (u32)scriptSpace[*pIp] << 24;
            *pIp += 1;
            break;
        case 4:
            *params = (u32)(*(u16*)(scriptSpace + *pIp)) << 16;
            *pIp += 2;
            break;
        case 5: {
            u32 cur = *pIp;
            u8 byte = scriptSpace[cur];
            *pIp = cur + 1;
            u16 halfword = *(u16*)(scriptSpace + cur + 1);
            *pIp = cur + 3;
            *params = ((u32)byte << 8) | ((u32)halfword << 16);
            break;
        }
        case 6:
        case 9:
            *params = *(s32*)(scriptSpace + *pIp);
            *pIp += 4;
            break;
        case 7:
            *params = *(s8*)(scriptSpace + *pIp);
            *pIp += 1;
            break;
        case 8:
            *params = *(s16*)(scriptSpace + *pIp);
            *pIp += 2;
            break;
        case 10: {
            u32 cur = *pIp;
            *params = cur;
            *pIp = cur + 1 + StrLen((const char*)(scriptSpace + cur));
            break;
        }
        default:
            *pIp = ip;
            *params = *(s32*)TheScriptsFn_00255168(script, pIp, 0);
            break;
        }
        params++;
    }
    return 0;
}

s32 CRunningScript_CollectNextParameterWithoutIncreasingPC(CRunningScript* script, u32 ip) {
    u8* scriptSpace = (u8*)CTheScripts_ScriptSpace;
    u8 type = scriptSpace[ip];
    u32 next = ip + 1;
    switch (type) {
    case 1:
    case 2:
        return 0;
    case 3:
        return (s32)((u32)scriptSpace[next] << 24);
    case 4:
        return (s32)((u32)(*(u16*)(scriptSpace + next)) << 16);
    case 5:
        return (s32)(((u32)scriptSpace[next] << 8) | ((u32)(*(u16*)(scriptSpace + ip + 2)) << 16));
    case 6:
    case 9: {
        u8* p = scriptSpace + next;
        return (s32)((u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)(s8)p[3] << 24));
    }
    case 7:
        return *(s8*)(scriptSpace + next);
    case 8: {
        u8* p = scriptSpace + next;
        return (s32)((u32)p[0] | ((s32)(s8)p[1] << 8));
    }
    default: {
        u32 tmpIp = ip;
        return *(s32*)TheScriptsFn_00255168(script, &tmpIp, 0);
    }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00254b90);
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00254dc8);
#endif

#ifdef NON_MATCHING
void CRunningScript_StoreParameters(CRunningScript* script, u32* pIp, s16 count) {
    if (count > 0) {
        s32* src = ScriptParams;
        s32 remaining = count;
        do {
            remaining--;
            s32* dst = reinterpret_cast<s32*>(TheScriptsFn_00255168(script, pIp, 0));
            *dst = *src++;
        } while (remaining != 0);
    }
}
#else
void TheScriptsFn_00254f70(void* script, u32* pIp, s16 count) {
    if (count > 0) {
        s32* src = ScriptParams;
        s32 i = count;
        do {
            i--;
            s32* dst = (s32*)TheScriptsFn_00255168(script, pIp, 0);
            *dst = *src++;
        } while (i != 0);
    }
}
#endif

#ifdef NON_MATCHING
s32 CRunningScript_GetScriptSpaceOffset(CRunningScript* script, s32 ptr) {
    (void)script;
    return ptr - CTheScripts_ScriptSpace;
}
#else
s32 TheScriptsFn_00254fe8(void* script, s32 ptr) {
    return ptr - CTheScripts_ScriptSpace;
}
#endif

#ifdef NON_MATCHING
void* GetPointerToScriptVariable(CRunningScript* script, u32* pIp) {
    u8* scriptSpace = (u8*)CTheScripts_ScriptSpace;
    u32 ip = *pIp;
    u8 type = scriptSpace[ip];
    *pIp = ip + 1;
    if (type < 0xCD) {
        s32 varIndex;
        if (type < 0x6D) {
            if (type < 0x0D) {
                varIndex = type + 0x5D;
            } else {
                varIndex = type + script->m_nLocalsPointer - 0x0D;
            }
        } else {
            u8 indexLocal = scriptSpace[(*pIp)++];
            u8 arraySize = scriptSpace[(*pIp)++];
            s32 index = script->m_anLocalVariables[indexLocal + script->m_nLocalsPointer];
            if (index < 0 || index >= (s32)arraySize) {
                return gTheScripts_0050C140;
            }
            varIndex = type + script->m_nLocalsPointer - 0x6D + index;
        }
        return &script->m_anLocalVariables[varIndex];
    } else {
        u8 blockIndex = scriptSpace[(*pIp)++];
        s32 index;
        if (type < 0xE6) {
            index = (type - 0xCD) * 0x100;
        } else {
            u8 indexLocal = scriptSpace[(*pIp)++];
            u8 arraySize = scriptSpace[(*pIp)++];
            index = script->m_anLocalVariables[indexLocal + script->m_nLocalsPointer];
            if (index < 0 || index >= (s32)arraySize) {
                return gTheScripts_0050C140;
            }
            index = (type - 0xE6) * 0x100 + index;
        }
        return scriptSpace + ((u32)blockIndex + index) * 4;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00254ff8);
#endif

void* TheScriptsFn_00255168(void* script, u32* pIp, s16 type) {
    return GetPointerToScriptVariable((CRunningScript*)script, pIp);
}

#ifdef NON_MATCHING
s32 CTheScripts_FindScriptIndexByHash(u64 hash) {
    for (s32 i = 0; i < gTheScripts_004CD3CC; i++) {
        if (gTheScripts_00487420[i] == hash) {
            return i;
        }
    }
    return -1;
}
#else
s32 CTheScripts_FindScriptIndexByHash(u64 val) {
    for (s32 i = 0; i < gTheScripts_004CD3CC; i++) {
        if (gTheScripts_00487420[i] == val) {
            return i;
        }
    }
    return -1;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CRunningScript_Init(CRunningScript* script) {
    FormatString(script->m_abScriptName, gTheScripts_004AE178, script->m_nId);
    script->m_pPrev = NULL;
    script->m_pNext = NULL;
    script->m_nIp = 0;
    for (u16 i = 0; i < 16; i++) {
        script->m_anStack[i] = 0;
    }
    script->m_nStackPointer = 0;
    script->m_nWakeTime = 0;
    script->m_bIsActive = 0;
    script->m_bCondResult = 0;
    script->m_bIsMissionScript = 0;
    script->m_bSkipWakeTime = 0;
    for (u16 i = 0; i < 0x6A; i++) {
        script->m_anLocalVariables[i] = 0;
    }
    script->m_bMissionFlag = 0;
    script->m_bDeatharrestEnabled = 1;
    script->m_nLocalsPointer = 0;
    script->m_nAndOrState = 0;
    script->m_bNotFlag = 0;
    script->m_bDeatharrestExecuted = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_002551d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CTheScripts_Shutdown(void) {
    if (gTheScripts_00487418 != -1) {
        TheScriptsFn_00179208();
        gTheScripts_00487418 = -1;
    }
    if (CTheScripts_ScriptSpace != 0) {
        void* scriptSpace = reinterpret_cast<void*>(CTheScripts_ScriptSpace);
        HeapFree(GetMainHeap(), scriptSpace);
        gTheScripts_004CD3D0 = 0;
        gTheScripts_004CD3D4 = 0;
        CTheScripts_ScriptSpace = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00255290);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CTheScripts_Init(s32 bLoadData) {
    s32 ret = 0;
    CTheScripts_pActiveScripts = NULL;
    CTheScripts_pIdleScripts = NULL;
    CRunningScript* script = reinterpret_cast<CRunningScript*>(gTheScripts_0072F8D0);
    do {
        CRunningScript_Init(script);
        CRunningScript_AddScriptToList(script, reinterpret_cast<CRunningScript**>(&CTheScripts_pIdleScripts));
        script++;
    } while (reinterpret_cast<u32>(script) < 0x7404D0);

    CMissionCleanup_Init(&CTheScripts_MissionCleanUp);
    CUpsideDownCarCheck_Init(reinterpret_cast<CUpsideDownCarCheck*>(gTheScripts_0072F8A0));
    CStuckCarCheck_Init(reinterpret_cast<CStuckCarCheck*>(gTheScripts_0050CB10));
    TheScriptsFn_0018c3d0(MusicManager);
    gTheScripts_004CD3BD = 1;
    gTheScripts_004CD3E0 = -1;
    gTheScripts_004CD1CC = -1;
    gTheScripts_004CD3C0 = -1;
    gTheScripts_004CD3D4 = 0;
    gTheScripts_004CD3D0 = 0;

    tUsedObject* usedObjects = reinterpret_cast<tUsedObject*>(CTheScripts_UsedObjectArray);
    for (s32 i = 0; i < 0x131; i++) {
        for (s32 j = 0x17; j >= 0; j--) {
            usedObjects[i].name[j] = 0;
        }
        usedObjects[i].index = 0;
    }

    gTheScripts_004CD3E4 = 0;
    if (CTheScripts_ScriptSpace != 0) {
        CTheScripts_Shutdown();
    }
    TheScriptsFn_001790f0(gTheScripts_004AE190);
    s32 fd = TheScriptsFn_00179188(gTheScripts_004AE198, gTheScripts_004AE1A8);
    CFileMgr_Read(fd, &gTheScripts_004CD3D8, 4);
    gTheScripts_004CD3DC = 0;
    CFileMgr_Read(fd, &gTheScripts_004CD3DC, 4);
    if (gStreamingHeap[0x12C / 4] == 0) {
        TheScriptsFn_002e5688();
    }
    s32 totalSize = gTheScripts_004CD3D8 + gTheScripts_004CD3DC;
    void* buf = HeapAlloc(GetMainHeap(), totalSize);
    CTheScripts_ScriptSpace = reinterpret_cast<s32>(buf);
    ZeroMemory(buf, 0, gTheScripts_004CD3D8 + gTheScripts_004CD3DC);
    CFileMgr_Read(fd, reinterpret_cast<void*>(CTheScripts_ScriptSpace), gTheScripts_004CD3D8);
    gTheScripts_00487418 = fd;
    TheScriptsFn_001790f0(gTheScripts_004AE0A0);
    TheScriptsFn_0025b260(0);
    TheScriptsFn_0025b380(0);
    gTheScripts_004CD3E6 = 1;
    gTheScripts_004CD3E7 = 0;
    for (s32 i = 0x95; i >= 0; i--) {
        gTheScripts_007404D0[i] = 0;
    }
    gTheScripts_004CD3E8 = 0;
    gTheScripts_004CD3EC = 0;
    gTheScripts_004CD3EE = 0;
    TheScriptsFn_0025b420();
    gTheScripts_004CD3F0 = 0;
    gTheScripts_004CD3F4 = 0;
    gTheScripts_004CD29C = 0;
    gTheScripts_004CD2A8 = 0;
    CHud_m_HideRadar = 0;
    gTheScripts_004CD120 = 0;

    tScriptMarker* marker = gTheScripts_0050CE10;
    for (s32 i = 0xF; i >= 0; i--) {
        marker->active = 0;
        marker->gen = 1;
        marker->id = 0;
        marker->pos.x = 0.0f;
        marker->pos.y = 0.0f;
        marker->pos.z = 0.0f;
        marker->unk14 = 0;
        marker->type = 9;
        marker++;
    }

    for (s32 i = 0; i < 20; i++) {
        intro_text_line& line = CTheScripts_IntroTextLines[i];
        line.m_fScaleX = 0.48f;
        line.m_fScaleY = 1.12f;
        CRGBA col;
        SetRGBA(&col, 0xE1, 0xE1, 0xE1, 0xFF);
        line.m_sColor = col;
        line.m_bJustify = false;
        line.m_bCentered = false;
        line.m_bBackground = false;
        line.m_bBackgroundOnly = false;
        line.m_bRightJustify = false;
        line.m_fWrapX = 478.0f;
        line.m_fCenterSize = 640.0f;
        SetRGBA(&col, 0x80, 0x80, 0x80, 0x80);
        line.m_sBackgroundColor = col;
        line.m_nFont = 1;
        line.m_bTextBeforeFade = false;
        line.m_bTextProportional = true;
        line.m_fAtX = 0.0f;
        line.m_fAtY = 0.0f;
        for (s32 j = 0; j < 0x40; j++) {
            line.m_Text[j] = 0;
        }
    }

    CTheScripts_NumberOfIntroTextLinesThisFrame = 0;
    gTheScripts_004CD3FA = 0;
    for (s32 i = 0; i < 16; i++) {
        intro_script_rectangle& rect = gTheScripts_0050DD30[i];
        rect.m_bIsUsed = false;
        rect.m_bBeforeFade = false;
        rect.m_nTextureId = -1;
        rect.m_sRect.left = 0.0f;
        rect.m_sRect.top = 0.0f;
        rect.m_sRect.right = 0.0f;
        rect.m_sRect.bottom = 0.0f;
        CRGBA col;
        SetRGBA(&col, 0xFF, 0xFF, 0xFF, 0xFF);
        rect.m_sColor = col;
        rect.m_bIsUsed = false;
    }

    gTheScripts_004CD3FC = 0;
    tBuildingSwap* swaps = reinterpret_cast<tBuildingSwap*>(gTheScripts_00740728);
    for (s32 i = 0; i < 80; i++) {
        swaps[i].building = 0;
        swaps[i].newModel = -1;
        swaps[i].oldModel = -1;
    }
    for (s32 i = 0x33; i >= 0; i--) {
        gTheScripts_00740AE8[i] = 0;
    }
    if (bLoadData != 0) {
        ret = TheScriptsFn_003adae0();
    }
    gTheScripts_004CD330 = 0;
    gTheScripts_004CD334 = 0;
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00255308);
#endif

#ifdef NON_MATCHING
void CRunningScript_RemoveScriptFromList(CRunningScript* script, CRunningScript** list) {
    if (script->m_pPrev != NULL) {
        script->m_pPrev->m_pNext = script->m_pNext;
    } else {
        *list = script->m_pNext;
    }
    if (script->m_pNext != NULL) {
        script->m_pNext->m_pPrev = script->m_pPrev;
    }
}
#else
void TheScriptsFn_002558f0(void* script, void* list) {
    u32* s = (u32*)script;
    u32* head = (u32*)list;
    if ((u32*)s[1] != NULL) {
        *(u32*)s[1] = s[0];
    } else {
        *head = s[0];
    }
    if (s[0] != 0) {
        *(u32*)(s[0] + 4) = s[1];
    }
}
#endif

#ifdef NON_MATCHING
void CRunningScript_AddScriptToList(CRunningScript* script, CRunningScript** list) {
    script->m_pPrev = NULL;
    script->m_pNext = *list;
    if (*list != NULL) {
        (*list)->m_pPrev = script;
    }
    *list = script;
}
#else
void TheScriptsFn_00255928(void* script, void* list) {
    u32* s = (u32*)script;
    u32* head = (u32*)list;
    u32 oldHead = *head;
    s[1] = 0;
    s[0] = oldHead;
    if (*head != 0) {
        *(u32**)(*head + 4) = s;
    }
    *head = (u32)s;
}
#endif

INCLUDE_ASM("asm/nonmatchings/thescripts", func_00255948);

#ifdef NON_MATCHING
CRunningScript* CTheScripts_StartNewScript(u32 ip) {
    CRunningScript* script = reinterpret_cast<CRunningScript*>(CTheScripts_pIdleScripts);
    CRunningScript_RemoveScriptFromList(script, reinterpret_cast<CRunningScript**>(&CTheScripts_pIdleScripts));
    script->m_nId = gTheScripts_0048742C++;
    CRunningScript_Init(script);
    script->m_nIp = ip;
    CRunningScript_AddScriptToList(script, reinterpret_cast<CRunningScript**>(&CTheScripts_pActiveScripts));
    script->m_bIsActive = 1;
    return script;
}
#else
void* TheScriptsFn_00255950(u32 ip) {
    u8* script = CTheScripts_pIdleScripts;
    CRunningScript_RemoveScriptFromList((CRunningScript*)script, (CRunningScript**)&CTheScripts_pIdleScripts);
    *(s32*)(script + 8) = gTheScripts_0048742C++;
    CRunningScript_Init(reinterpret_cast<CRunningScript*>(script));
    *(u32*)(script + 0x10) = ip;
    TheScriptsFn_00255928(script, &CTheScripts_pActiveScripts);
    script[0x208] = 1;
    return script;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CTheScripts_Process(void) {
    if (CTheScripts_ScriptSpace == 0) return;

    s32 ms = FloatToInt(ms_fTimeStep * 20.0f);
    CUpsideDownCarCheck_UpdateTimers(reinterpret_cast<CUpsideDownCarCheck*>(gTheScripts_0072F8A0));
    CStuckCarCheck_Process(reinterpret_cast<CStuckCarCheck*>(gTheScripts_0050CB10));
    CMissionCleanup_CheckIfCollisionHasLoadedForMissionObjects(&CTheScripts_MissionCleanUp);
    CTheScripts_RenderScriptMarkers();
    if (gTheScripts_004CD3F0 != 0) {
        gTheScripts_004CD3F0--;
    }

    for (u16 i = 0; i < 20; i++) {
        intro_text_line& line = CTheScripts_IntroTextLines[i];
        line.m_fScaleX = 0.48f;
        line.m_fScaleY = 1.12f;
        CRGBA col;
        SetRGBA(&col, 0xE1, 0xE1, 0xE1, 0xFF);
        line.m_sColor = col;
        line.m_bJustify = false;
        line.m_bCentered = false;
        line.m_bBackground = false;
        line.m_bBackgroundOnly = false;
        line.m_bRightJustify = false;
        line.m_fWrapX = 478.0f;
        line.m_fCenterSize = 640.0f;
        SetRGBA(&col, 0x80, 0x80, 0x80, 0x80);
        line.m_sBackgroundColor = col;
        line.m_nFont = 1;
        line.m_bTextBeforeFade = false;
        line.m_bTextProportional = true;
        line.m_fAtX = 0.0f;
        line.m_fAtY = 0.0f;
        for (u16 j = 0; j < 0x40; j++) {
            line.m_Text[j] = 0;
        }
    }

    CTheScripts_NumberOfIntroTextLinesThisFrame = 0;
    for (u16 i = 0; i < 16; i++) {
        gTheScripts_0050DD30[i].m_bIsUsed = false;
        gTheScripts_0050DD30[i].m_bBeforeFade = false;
    }

    gTheScripts_00487428 = 1;
    gTheScripts_004CD3FC = 0;

    CRunningScript* script = reinterpret_cast<CRunningScript*>(CTheScripts_pActiveScripts);
    while (script != NULL) {
        CRunningScript* next = script->m_pNext;
        script->m_anLocalVariables[104] += ms;
        script->m_anLocalVariables[105] += ms;
        CRunningScript_Process(script);
        script = (next != NULL && next->m_bIsActive != 0) ? next : NULL;
    }

    gTheScripts_00487428 = 0;
    tScriptSphere* sphere = gTheScripts_0050DEF0.m_pHead;
    while (sphere != NULL) {
        f32 pos[3];
        pos[0] = sphere->m_fX;
        pos[1] = sphere->m_fY;
        pos[2] = sphere->m_fZ;
        CCoronas_RegisterCorona(-sphere->m_fSize, 450.0f, 0, 1.5f, sphere,
                     sphere->m_nRed, sphere->m_nGreen, sphere->m_nBlue, 0xFF, pos,
                     sphere->m_nType, sphere->m_nFlareType);
        sphere = sphere->m_pNext;
    }
    gTheScripts_004CD120 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_002559c8);
#endif

#ifdef NON_MATCHING
void CTheScripts_StartTestScript(void) {
    CTheScripts_StartNewScript(0);
}
#else
void CTheScripts_StartTestScript(void) {
    TheScriptsFn_00255950(0);
}
#endif

#ifdef NON_MATCHING
s32 CTheScripts_IsPlayerOnAMission(void) {
    u8* scriptSpace = reinterpret_cast<u8*>(CTheScripts_ScriptSpace);
    if (gTheScripts_004CD3D4 != 0 && *reinterpret_cast<s32*>(scriptSpace + gTheScripts_004CD3D4) == 1) {
        return 1;
    }
    return 0;
}
#else
s32 CTheScripts_IsPlayerOnAMission(void) {
    if (gTheScripts_004CD3D4 != 0 && *(s32*)(CTheScripts_ScriptSpace + gTheScripts_004CD3D4) == 1) {
        return 1;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CTheScripts_SavePlayerWeapons(void) {
    CPed* playerPed = reinterpret_cast<CPed*>(FindPlayerPed());
    gTheScripts_00740BB8.m_nCount = 0;
    for (s32 i = 0; i < 10; i++) {
        CWeapon& weapon = playerPed->m_Weapons[i];
        if (weapon.m_eWeaponType != 0 && weapon.m_nAmmoTotal > 0) {
            gTheScripts_00740BB8.m_aWeaponIds[gTheScripts_00740BB8.m_nCount] = weapon.m_eWeaponType;
            gTheScripts_00740BB8.m_aAmmo[gTheScripts_00740BB8.m_nCount] = weapon.m_nAmmoTotal;
            gTheScripts_00740BB8.m_nCount++;
        }
    }
}

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CTheScripts_RestorePlayerWeapons(void) {
    CPed* playerPed = reinterpret_cast<CPed*>(FindPlayerPed());
    for (s32 i = 0; i < gTheScripts_00740BB8.m_nCount; i++) {
        s32 weapon = gTheScripts_00740BB8.m_aWeaponIds[i];
        CWeaponInfo* pWeaponInfo = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(weapon));
        s32 model = pWeaponInfo->m_nModelId;
        u64 flags = CStreaming_GetModelFlags(model);
        CStreaming_RequestModel(model, 1, 0);
        CStreaming_LoadAllRequestedModels(0);
        pWeaponInfo = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(weapon));
        if (pWeaponInfo->m_nModelId2 != -1) {
            pWeaponInfo = reinterpret_cast<CWeaponInfo*>(GetWeaponInfoForType(weapon));
            CStreaming_RequestModel(pWeaponInfo->m_nModelId2, 0, 0);
            CStreaming_LoadAllRequestedModels(0);
        }
        if ((flags & 1) == 0) {
            SetModelIsDeletable(model);
        }
        CPed_GiveWeapon(playerPed, weapon, gTheScripts_00740BB8.m_aAmmo[i], 1);
    }
    gTheScripts_00740BB8.m_nCount = 0;
}

void CRunningScript_Process(CRunningScript* script) {
    gTheScripts_004CD400 = script;
    if (script->m_bIsMissionScript != 0) {
        TheScriptsFn_00258c18(script);
    }
    if (script->m_bMissionFlag != 0 && gTheScripts_004CD3F0 == 1 && script->m_nStackPointer == 1) {
        u16 sp = --script->m_nStackPointer;
        script->m_nIp = script->m_anStack[sp];
    }
    if (m_snTimeInMilliseconds >= script->m_nWakeTime) {
        while (TheScriptsFn_002560d8(script) == 0) {
        }
    } else if (script->m_bSkipWakeTime != 0 &&
               CPad::Pads[0].NewState.Cross != 0 &&
               CPad::Pads[0].OldState.Cross == 0) {
        script->m_nWakeTime = 0;
        u32* p = gTheScripts_00740C10;
        for (s32 i = 0; i < 8; i++) {
            if (p[0] != 0) {
                p[3] = 0;
            }
            p += 0x30;
        }
        if (gTheScripts_00741210[0] != 0) {
            gTheScripts_00741210[3] = 0;
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00255de0);
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00255e70);
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00255fa8);
#endif

__asm__(".balign 8\n");

struct tScriptHandler {
    s16 delta;
    s16 idx;
    s32 (*fn)(void*);
};

#ifdef NON_MATCHING
s8 CRunningScript_ProcessOneCommand(CRunningScript* script) {
    u8* scriptSpace = reinterpret_cast<u8*>(CTheScripts_ScriptSpace);
    u8* instruction = scriptSpace + script->m_nIp;
    u32 opcode = instruction[0] | (static_cast<s8>(instruction[1]) << 8);
    script->m_nIp += 2;
    script->m_bNotFlag = ((opcode & 0x8000) != 0) ? 1 : 0;
    opcode &= 0x7FFF;
    tScriptHandler entry = reinterpret_cast<tScriptHandler*>(gTheScripts_004BEAF0)[opcode];
    if (entry.idx != 0) {
        u8* target = reinterpret_cast<u8*>(script) + entry.delta;
        return static_cast<s8>(entry.fn(target));
    }
    return -1;
}
#else
s8 TheScriptsFn_002560d8(void* script) {
    u8* s = (u8*)script;
    u8* p = (u8*)CTheScripts_ScriptSpace + *(u32*)(s + 0x10);
    u8 b0 = p[0];
    s32 b1 = (s8)p[1] << 8;
    u32 opcode = b0 | b1;
    *(u32*)(s + 0x10) += 2;
    if ((opcode & 0x8000) != 0) {
        s[0x20C] = 1;
    } else {
        s[0x20C] = 0;
    }
    opcode &= 0x7FFF;
    tScriptHandler entry = ((tScriptHandler*)gTheScripts_004BEAF0)[opcode];
    s8 ret = -1;
    if (entry.idx != 0) {
        ret = entry.fn(s + entry.delta);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
void CRunningScript_ReturnFromGosubOrFunction(CRunningScript* script) {
    u8* scriptSpace = reinterpret_cast<u8*>(CTheScripts_ScriptSpace);
    u16 sp = --script->m_nStackPointer;
    u32 retIp = script->m_anStack[sp];
    script->m_nIp = retIp;
    if ((retIp & 0x800000) != 0) {
        if ((retIp & 0x400000) != 0) {
            script->m_bCondResult = (script->m_bCondResult == 0);
        }
        u32 nSkip = script->m_nIp >> 24;
        script->m_nIp &= 0x3FFFFF;
        u8 argBase = scriptSpace[script->m_nIp++];
        s32* src = &script->m_anLocalVariables[script->m_nLocalsPointer + argBase];
        u32 count = scriptSpace[script->m_nIp++];
        u8 popCount = scriptSpace[script->m_nIp++];
        s32* dst = ScriptParams;
        if (count != 0) {
            u32 i = count;
            do {
                *dst++ = *src++;
                i--;
            } while (i != 0);
        }
        script->m_nIp += nSkip;
        script->m_nLocalsPointer -= popCount;
        CRunningScript_StoreParameters(script, &script->m_nIp, (s16)count);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00256180);
#endif

#ifdef NON_MATCHING
s32 CTheScripts_GetNewScriptMarkerHandle(u32 idx) {
    tScriptMarker& marker = gTheScripts_0050CE10[idx];
    if (marker.gen < 0xFFFE) {
        marker.gen++;
    } else {
        marker.gen = 1;
    }
    return idx | (static_cast<u32>(marker.gen) << 16);
}
#else
s32 CTheScripts_GetNewScriptMarkerHandle(u32 idx) {
    if (((tScriptMarker*)gTheScripts_0050CE10)[idx].gen < 0xFFFE) {
        ((tScriptMarker*)gTheScripts_0050CE10)[idx].gen += 1;
    } else {
        ((tScriptMarker*)gTheScripts_0050CE10)[idx].gen = 1;
    }
    return idx | ((u32)((tScriptMarker*)gTheScripts_0050CE10)[idx].gen << 16);
}
#endif

#ifdef NON_MATCHING
s32 CTheScripts_GetScriptMarkerIndex(s32 handle) {
    if (handle == -1) {
        return -1;
    }
    s32 idx = handle & 0xFFFF;
    if (static_cast<u32>(handle) >> 16 != gTheScripts_0050CE10[idx].gen) {
        return -1;
    }
    return idx;
}
#else
s32 CTheScripts_GetScriptMarkerIndex(s32 handle) {
    s32 idx = handle & 0xFFFF;
    if (handle == -1)
        return -1;
    if (((u32)handle >> 16) != ((tScriptMarker*)gTheScripts_0050CE10)[idx].gen)
        return -1;
    return idx;
}
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
void CTheScripts_RenderScriptMarkers(void) {
    for (u32 i = 0; i < 16; i++) {
        tScriptMarker* marker = &gTheScripts_0050CE10[i];
        if (marker->active != 0) {
            u8 type = marker->type;
            if (type == 6) {
                TheScriptsFn_0016eb38(marker->m_fSize, 0.1f, marker->id, 6, &marker->pos,
                             gTheScripts_004AE4C0[0], gTheScripts_004AE4C0[1], gTheScripts_004AE4C0[2], 0xE4, 0x800);
            } else if (type == 7) {
                TheScriptsFn_0016c4b0(marker->m_fSize, 0.1f, 0.0f, marker->id, type, &marker->pos,
                             gTheScripts_004AE4C8[0], gTheScripts_004AE4C8[1], gTheScripts_004AE4C8[2], 0xE4, 0x400,
                             0, NULL, 0, 0);
            } else {
                TheScriptsFn_0016c4b0(marker->m_fSize, 0.1f, 0.0f, marker->id, type, &marker->pos,
                             gTheScripts_004AE4D0[0], gTheScripts_004AE4D0[1], gTheScripts_004AE4D0[2], 0xE4, 0x800,
                             0, NULL, 0, 0);
            }
        }
    }
}

#else
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00256338);
#endif

#ifdef NON_MATCHING
s32 CTheScripts_CreateScriptMarker(s32 baseId, tScriptMarkerPos* pos, u8 type, f32 size) {
    u32 idx = 0;
    while (gTheScripts_0050CE10[idx].active != 0 && idx < 16) {
        idx++;
    }
    tScriptMarker& marker = gTheScripts_0050CE10[idx];
    marker.id = baseId + idx;
    marker.active = 1;
    marker.pos.x = pos->x;
    marker.pos.y = pos->y;
    marker.pos.z = pos->z;
    marker.pos.pad = pos->pad;
    marker.m_fSize = size;
    marker.type = type;
    return CTheScripts_GetNewScriptMarkerHandle(idx);
}
#else
s32 CTheScripts_CreateScriptMarker(s32 b, tScriptMarkerPos* pos, u8 type, float a) {
    u32 i = 0;
    while (((tScriptMarker*)gTheScripts_0050CE10)[i].active != 0 && i < 16)
        i++;
    tScriptMarker* marker = &((tScriptMarker*)gTheScripts_0050CE10)[i];
    marker->id = b + i;
    marker->active = 1;
    marker->pos.x = pos->x;
    marker->pos.y = pos->y;
    marker->pos.z = pos->z;
    marker->pos.pad = pos->pad;
    *(f32*)&marker->unk14 = a;
    marker->type = type;
    return CTheScripts_GetNewScriptMarkerHandle(i);
}
#endif

#ifdef NON_MATCHING
void CTheScripts_RemoveScriptMarker(s32 handle) {
    s32 idx = CTheScripts_GetScriptMarkerIndex(handle);
    if (idx != -1) {
        gTheScripts_0050CE10[idx].active = 0;
        gTheScripts_0050CE10[idx].id = 0;
    }
}
#else
void CTheScripts_RemoveScriptMarker(s32 handle) {
    s32 idx = CTheScripts_GetScriptMarkerIndex(handle);
    if (idx != -1) {
        ((tScriptMarker*)gTheScripts_0050CE10)[idx].active = 0;
        ((tScriptMarker*)gTheScripts_0050CE10)[idx].id = 0;
    }
}
#endif

#ifdef NON_MATCHING

void CTheScripts_SwapNearestBuildingModel(f32 x, f32 y, f32 z, f32 radius, s32 oldModel, s32 newModel) {
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    f32 minDist = radius + radius;
    CBuilding* best = NULL;
    tUsedObject* usedObjects = reinterpret_cast<tUsedObject*>(CTheScripts_UsedObjectArray);
    if (oldModel < 0) {
        oldModel = usedObjects[-oldModel].index;
    }
    if (newModel < 0) {
        newModel = usedObjects[-newModel].index;
    }
    CVectorPad pos(x, y, z);
    s16 count = 0;
    CEntity* ents[16];
    TheScriptsFn_00194ec8(radius, oldModel, &pos, 1, &count, 16, ents, 1, 0);
    if (count == 0) {
        TheScriptsFn_00195288(radius, oldModel, gWorldLists, &pos, 1, &count, 16, ents);
        if (count == 0) {
            s32 level = CTheZones_GetLevelFromPosition(TheZones, &pos);
            TheScriptsFn_00195288(radius, oldModel, gWorldLists + level * 4, &pos, 1, &count, 16, ents);
        }
    }
    for (s32 i = 0; i < count; i++) {
        CBuilding* ent = static_cast<CBuilding*>(ents[i]);
        f32 dx = ent->m_matrix.pos.x - x;
        f32 dy = ent->m_matrix.pos.y - y;
        f32 dz = ent->m_matrix.pos.z - z;
        f32 dist = Sqrt(dx * dx + dy * dy + dz * dz);
        if (dist < minDist) {
            best = ent;
            minDist = dist;
        }
    }
    if (best != NULL) {
        TheScriptsFn_0032e660(best, newModel);
        CTheScripts_AddToBuildingSwapArray(best, oldModel, newModel);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00256588);
#endif

#ifdef NON_MATCHING

void CTheScripts_AddToBuildingSwapArray(CBuilding* pBuilding, s32 oldModel, s32 newModel) {
    tBuildingSwap* swaps = reinterpret_cast<tBuildingSwap*>(gTheScripts_00740728);
    u16 i = 0;
    bool found = false;
    while (i < 80 && !found) {
        if (swaps[i].m_pBuilding == pBuilding) {
            found = true;
        } else {
            i++;
        }
    }
    if (found) {
        if (newModel == swaps[i].m_nOldModel) {
            swaps[i].m_pBuilding = NULL;
            swaps[i].m_nNewModel = -1;
            swaps[i].m_nOldModel = -1;
        } else {
            swaps[i].m_nNewModel = newModel;
        }
        return;
    }
    i = 0;
    found = false;
    while (i < 80 && !found) {
        if (swaps[i].m_pBuilding == NULL) {
            found = true;
        } else {
            i++;
        }
    }
    if (found) {
        swaps[i].m_pBuilding = pBuilding;
        swaps[i].m_nNewModel = newModel;
        swaps[i].m_nOldModel = oldModel;
    }
}

#else
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00256868);
#endif

#ifdef NON_MATCHING
void CTheScripts_AddToInvisibilitySwapArray(CEntity* pEntity, s32 bVisible) __asm__("FUN_00256978");
void CTheScripts_AddToInvisibilitySwapArray(CEntity* pEntity, s32 bVisible) {
    CEntity** invisibilitySwapArray = reinterpret_cast<CEntity**>(gTheScripts_00740AE8);
    u16 i = 0;
    bool found = false;
    while (i < 52 && !found) {
        if (invisibilitySwapArray[i] == pEntity) {
            found = true;
        } else {
            i++;
        }
    }
    if (found) {
        if (bVisible != 0) {
            invisibilitySwapArray[i] = NULL;
        }
    } else if (bVisible == 0) {
        i = 0;
        while (i < 52 && !found) {
            if (invisibilitySwapArray[i] == NULL) {
                found = true;
            } else {
                i++;
            }
        }
        if (found) {
            invisibilitySwapArray[i] = pEntity;
        }
    }
}
#else
void CTheScripts_AddToInvisibilitySwapArray(void* entity, s32 bVisible) {
    u16 i = 0;
    bool found = false;
    while (i < 52 && !found) {
        if (gTheScripts_00740AE8[i] == (u32)entity) {
            found = true;
        } else {
            i++;
        }
    }
    if (found) {
        if (bVisible != 0) {
            gTheScripts_00740AE8[i] = 0;
        }
    } else if (bVisible == 0) {
        i = 0;
        while (i < 52 && !found) {
            if (gTheScripts_00740AE8[i] == 0) {
                found = true;
            } else {
                i++;
            }
        }
        if (found) {
            gTheScripts_00740AE8[i] = (u32)entity;
        }
    }
}
#endif

#ifdef NON_MATCHING
void CTheScripts_UndoBuildingSwaps(void) {
    tBuildingSwap* swaps = reinterpret_cast<tBuildingSwap*>(gTheScripts_00740728);
    for (u16 i = 0; i < 80; i++) {
        CBuilding* pBuilding = swaps[i].m_pBuilding;
        if (pBuilding != NULL) {
            TheScriptsFn_0032e660(pBuilding, swaps[i].m_nOldModel);
            swaps[i].m_pBuilding = NULL;
            swaps[i].m_nNewModel = -1;
            swaps[i].m_nOldModel = -1;
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00256a48);
#endif

#ifdef NON_MATCHING
void CTheScripts_UndoEntityInvisibilitySettings(void) __asm__("FUN_00256b08");
void CTheScripts_UndoEntityInvisibilitySettings(void) {
    CEntity** invisibilitySwapArray = reinterpret_cast<CEntity**>(gTheScripts_00740AE8);
    for (u16 i = 0; i < 52; i++) {
        CEntity* pEntity = invisibilitySwapArray[i];
        if (pEntity != NULL) {
            pEntity->m_bUsesCollision = 1;
            invisibilitySwapArray[i] = NULL;
        }
    }
}
#else
void CTheScripts_UndoEntityInvisibilitySettings(void) {
    for (u16 i = 0; i < 52; i++) {
        u32 entity = gTheScripts_00740AE8[i];
        if (entity != 0) {
            ((CEntity*)entity)->m_bUsesCollision = 1;
            gTheScripts_00740AE8[i] = 0;
        }
    }
}
#endif

#ifdef NON_MATCHING
s32 CRunningScript_CollectLocateParameters(CRunningScript* script, u32* pIp, s32 b3d) {
    CRunningScript_CollectParameters(script, pIp, 1, ScriptParams);
    u32 ip = *pIp;
    u8* scriptSpace = reinterpret_cast<u8*>(CTheScripts_ScriptSpace);
    s32 parameterPtr = reinterpret_cast<s32>(script) + ip;
    if (scriptSpace[ip] > 12) {
        u32 tmpIp = ip;
        parameterPtr = reinterpret_cast<s32>(TheScriptsFn_00255168(script, &tmpIp, 0));
    }
    if (b3d != 0) {
        CRunningScript_CollectParameters(script, pIp, 7, gTheScripts_0050DEFC);
    } else {
        CRunningScript_CollectParameters(script, pIp, 5, gTheScripts_0050DEFC);
    }
    return parameterPtr;
}

void CRunningScript_CharInAngledArea2DCheck(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 9, ScriptParams);
    CPed* pPed = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0]));
    if (pPed != NULL) {
        const CVectorPad& pedPos = pPed->m_matrix.pos;
        f32* params = reinterpret_cast<f32*>(ScriptParams);
        f32 baseX = params[1];
        f32 baseY = params[2];
        f32 baseZ = params[3];
        f32 side1X = params[4] - baseX;
        f32 side1Y = params[5] - baseY;
        f32 side2X = params[6] - baseX;
        f32 side2Y = params[7] - baseY;
        f32 side1Length = Sqrt(side1X * side1X + side1Y * side1Y);
        f32 side2Length = Sqrt(side2X * side2X + side2Y * side2Y);
        f32 height = params[8];
        bool inArea = false;
        if (pedPos.z >= baseZ - 0.2f && pedPos.z <= baseZ + height + 0.2f) {
            f32 offsetX = pedPos.x - baseX;
            f32 offsetY = pedPos.y - baseY;
            f32 posAlongSide1 = offsetX * (side1X / side1Length) + offsetY * (side1Y / side1Length);
            if (posAlongSide1 >= -0.2f && posAlongSide1 <= side1Length + 0.2f) {
                f32 posAlongSide2 = offsetX * (side2X / side2Length) + offsetY * (side2Y / side2Length);
                if (posAlongSide2 >= -0.2f && posAlongSide2 <= side2Length + 0.2f) {
                    inArea = true;
                }
            }
        }
        script->UpdateCompareFlag(inArea);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00256b58);
INCLUDE_ASM("asm/nonmatchings/thescripts", FUN_00256c20);
#endif

} // extern "C"
