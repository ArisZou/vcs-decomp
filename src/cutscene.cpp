#include "common.h"
#include "CCutsceneMgr.h"
#include "CCollision.h"
#include "CModelInfo.h"
#include "CPtrList.h"
#include "CVector.h"
#include "CPlayerInfo.h"
#include "CPed.h"
#include "CPad.h"
#include "CTimeCycle.h"
#define CCAMERA_NO_RAW_CAMERA_GLOBAL
#include "CCamera.h"
#include "CInstanceList.h"

extern "C" {
    s32 FUN_0045cc68(s32 c); // islower
    void CTimer_Suspend(void) __asm__("FUN_002f4ca8");
    void CTimer_Resume(void) __asm__("FUN_002f4cc0");
    void FUN_003cc080(void);
    void StrCpy(char* dst, const char* src) __asm__("FUN_0045d568");
    void LoadCutsceneData_preload(CCutsceneMgr* mgr) __asm__("FUN_00426220");
    void* FUN_0039fb60(void* atomic);
    void RwV3dTransformPoints(void* dst, void* src, s32 count, void* mat) __asm__("FUN_00175280");
    void RpClumpForAllAtomics(void* clump, void* (*callback)(void*, f32*), void* data) __asm__("FUN_002c01f8");
    void* CObject_Alloc(s32 size) __asm__("FUN_00131380");
    CObject* FUN_0031acd8(void* mem);
    void FUN_0031ae30(CObject* obj);
    CEntryInfoNode* FUN_001cfa48(void* group);
    void CAnimBlendAssociation_SetCurrentTime(CEntryInfoNode* node, f32 time) __asm__("FUN_0018eb70");
    void* GetAnimHierarchyFromSkinClump(void* clump) __asm__("FUN_0019b478");
    void* RpHAnimIDGetIndex(void* hier, s32 boneId) __asm__("FUN_0024e880");
    void SetTargetPosition(void* cam, CVectorPad* pos) __asm__("FUN_0037c2a0");
    void TakeControlWithSpline(void* cam, s32 mode) __asm__("FUN_0037df20");
    void SetWideScreenOn(void* cam) __asm__("FUN_0037c7b8");
    void CHud_Alloc(void) __asm__("FUN_00470cf8");
    void CHud_SetHelpMessage(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) __asm__("FUN_0031c180");
    s32 FUN_001a7c50(const char* name, s32* outModelId);
    void CWorld_FindObjectsOfTypeInRange(f32 radius, s32 modelId, CVector* pos, s32, s16* outCount, s32 maxCount, CEntity** outEntities, s32, s32) __asm__("FUN_00194ec8");
    void CEntity_RegisterReference(CEntity* ent, CEntity** ref) __asm__("FUN_0036d480");
    void CleanUpOldReference(CEntity* ent, CEntity** ref) __asm__("FUN_0036d4f8");
    void FUN_003b0fe8(s32 arg);
    void EnableStreaming(void) __asm__("FUN_003cbd78");
    void FormatString(char* dst, const char* fmt, ...) __asm__("FUN_0045f378");
    s32 CustomStreamOpen(s32 a, s32 b, const char* path) __asm__("FUN_002728b8");
    s32 FUN_001754c0(s32 dir, const char* name, s32* outPos, s32* outSize);
    void CStreaming_MakeSpaceFor(s32 size) __asm__("FUN_003cc030");
    void CustomStreamSkip(s32 handle, s32 pos) __asm__("FUN_00272a00");
    void CustomStreamRead(s32 handle, void* buf, s32 size) __asm__("FUN_00272a78");
    void CustomStreamClose(s32 handle, s32 flag) __asm__("FUN_002729a8");
    void* HeapAlloc(void* heap, s32 size) __asm__("FUN_002bc730");
    void CSimpleAllocator_SetNodeLock(void* heap, void* ptr, s32 flag) __asm__("FUN_002bcf88");
    void* RelocateAndInitResourceChunk(void* hdr, void* buf, s32 flag) __asm__("FUN_00324a50");
    void CAnimManager_Alloc(void) __asm__("FUN_0046fe00");
    s32 CAnimManager_GetAnimationBlockIndex(s32 mgr, const char* name) __asm__("FUN_00224e48");
    void CAnimManager_LoadAnimBlock(s32 mgr, s32 idx, void* anim, void* buf) __asm__("FUN_002259a8");
    void RemoveAnimBlock(s32 mgr, s32 idx) __asm__("FUN_00225610");
    void FUN_001cf380(void* grp, const char* name, void* a, void* b, s32 count);
    s32 CFileMgr_OpenFileMode(const char* path, const char* mode) __asm__("FUN_00179188");
    void FUN_001791d8(s32 fd, s32 pos, s32 whence);
    void CFileMgr_Read(s32 fd, void* buf, s32 size) __asm__("FUN_001791a8");
    void CFileMgr_CloseFile(s32 fd) __asm__("FUN_00179208");
    void LoadPathSplines(void* cam, void* data) __asm__("FUN_00378d90");
    u8* FindPlayerPed(void) __asm__("FUN_0024a430");
    void FUN_003ab280(void* wanted);
    s32 CStreaming_HasModelLoaded(s32 modelId) __asm__("FUN_003cba78");
    void CTimeCycle_StopExtraColour(void* tc, s32 a) __asm__("FUN_001ce6c8");
    void FUN_001ce6a0(void* tc, s32 hour, s32 a);
    void FUN_003af3d0(void);
    void CWorld_Remove(CObject* obj, s32 flag) __asm__("FUN_0018fa50");
    void DestroyAssociations(void* grp) __asm__("FUN_001cf848");
    void FUN_0037c0e8(void* cam);
    void SetWideScreenOff(void* cam) __asm__("FUN_0037c800");
    void DeleteCutSceneCamDataMemory(void* cam) __asm__("FUN_00376c40");
    u8* GetPad(s32 pad) __asm__("FUN_002852a8");
    void CPad_Clear(u8* pad, s32 a) __asm__("FUN_002837f0");
    void CPlayerInfo_MakePlayerSafe(void* playerInfo, s32 a) __asm__("FUN_0024a940");
    void Audio_MusicCallB4B8(void* audio) __asm__("FUN_002fa978");
    void cDMAudio_ChangeMusicMode(void* audio, s32 a) __asm__("FUN_002fa908");
    void Audio_MusicCallB450(void* audio) __asm__("FUN_002fa958");
    void CStreaming_RequestInitialPeds(void) __asm__("FUN_003cb828");
    void CStreaming_RequestInitialVehicles(void) __asm__("FUN_003cb8a8");
    void CStreaming_ProcessQueuedRequests(void) __asm__("FUN_003cb880");
    CWeaponInfo* GetWeaponInfoForType(s32 weaponType) __asm__("FUN_00407120");
    u64 CStreaming_GetModelFlags(s32 modelId) __asm__("FUN_003cbdc8");
    void CStreaming_RequestModel(s32 modelId, s32 flags, const char* msg) __asm__("FUN_003cb900");
    void CStreaming_LoadAllRequestedModels(s32 a) __asm__("FUN_003cba50");
    void SetModelIsDeletable(s32 modelId) __asm__("FUN_003cbeb8");
    void CPed_GiveWeapon(CPed* ped, s32 weapon, s32 ammo, s32 a) __asm__("FUN_001ffe90");
    void CStreaming_Call3c68f0(s32 modelId) __asm__("FUN_003cbf08");
    void FUN_00280308(CCutsceneMgr* mgr);
    void FreeMemory(void* ptr) __asm__("FUN_002bd1a8");
    void FindPlayerCoors(void* pos) __asm__("FUN_0024a150");
    void FUN_003cc0a8(void* pos);
    CAnimBlendAssociation* AnimPlugin_GetAnimDataFirstWord(void* rwObj) __asm__("FUN_001566e0");
    void CPlaceable_SetPosn(f32 x, f32 y, f32 z, CObject* ent) __asm__("FUN_00472688");
    f32 FUN_00478ef8(void* vec);
    void CWorld_Add(CObject* obj) __asm__("FUN_0018f8f8");
    void CEntity_UpdateRpHAnim(CObject* obj) __asm__("FUN_003c3250");
    void CTimer_Update(void) __asm__("FUN_002f4960");
    u32 FUN_00428a98(CCutsceneMgr* mgr);
    void* AllocMemory(s32 size) __asm__("FUN_002bd148");
    void* CText_Construct(void* mem) __asm__("FUN_003fb340");
    void* Text_Get(void* text, const char* key) __asm__("FUN_003fb1a8");
    void FUN_003af160(void* str, u32 duration, s32 a, s32 b, s32 c);
    u32 GetCutSceneFinishTime(void* cam) __asm__("FUN_003773b0");
    void CCamera_Fade(f32 a, void* cam, s32 b) __asm__("FUN_00376d90");
    s32 IsSkipCutsceneJustPressed(CCutsceneMgr* mgr) __asm__("FUN_00280478");
    s32 FloatToInt(f32 val) __asm__("FUN_0030c984");
    void FUN_0031d910(s32 a, s32 b, s32 c);
    void FUN_004289d0(CCutsceneMgr* mgr);
    void SetVisibility(s32 flag) __asm__("FUN_0036c4e8");
}

extern "C" {
CObject* CreateCutsceneObject(CCutsceneMgr* mgr, s32 modelId) __asm__("FUN_00427f50");
void AddCutsceneAnimation(CCutsceneMgr* mgr, const char* unused, CObject* obj) __asm__("FUN_00428098");
void AttachObjectToBone(CCutsceneMgr* mgr, CObject* child, CObject* parent, s32 boneId) __asm__("FUN_00428110");

s32 FindCutsceneAudioTrackId(const char* name) __asm__("FUN_00426088");
char* ReadCutsceneLine(char* src, char* dst) __asm__("FUN_00426188");
void HideRequestedObjects(CCutsceneMgr* mgr) __asm__("FUN_00427170");
void LoadCutsceneData_postload(CCutsceneMgr* mgr) __asm__("FUN_00427318");
void LoadCutsceneData_loading(CCutsceneMgr* mgr) __asm__("FUN_00427640");
void LoadCutsceneData(CCutsceneMgr* mgr, const char* name) __asm__("FUN_004277b8");
void DeleteCutsceneData_overlay(CCutsceneMgr* mgr) __asm__("FUN_00427820");
void* ComputeAtomicBoundingRadius(void* atomic, f32* maxRadius) __asm__("FUN_00427d50");
void UpdateCutsceneObjectBoundingBox(void* clump, s32 modelId) __asm__("FUN_00427e38");
void StartCutscene(CCutsceneMgr* mgr) __asm__("FUN_00428170");
void SetupCutsceneToStart(CCutsceneMgr* mgr) __asm__("FUN_00428200");
void UpdateCutscene(CCutsceneMgr* mgr) __asm__("FUN_00428470");
}

struct CCutsceneNameEntry {
    const char* name;
    s32 id;
};

struct CCutsceneColModelEntry {
    CColModel col;
    u8 pad[0x0C];
};

extern CCutsceneNameEntry D_0048A788[];
extern CCutsceneColModelEntry D_004DD550[];
extern s32 ms_numModelInfos __asm__("D_004CD10C");
extern CBaseModelInfo** ms_modelInfoPtrs __asm__("D_00486518");
#ifndef NON_MATCHING
extern u8 D_006F44D0[];
#endif
extern s32 TheHud __asm__("D_0048F374");
extern s32 CCarCtrl_CarDensityMultiplier __asm__("D_0048A968");
extern s32 D_00487FF8;
extern char gString[] __asm__("D_004FF1C8");
extern const char D_004C82B0[];
extern const char D_004B8038[];
extern const char D_004C83B8[];
extern const char D_004C83C0[];
extern const char D_004C83C8[];
extern u8 gStreamingHeap[] __asm__("D_0051F420");
extern s32 gAnimManager __asm__("D_0048F048");
extern u8 DMAudio[] __asm__("D_00520D60");
extern u8 PlayerInFocus __asm__("D_004CD128");
extern u8 gPlayers[] __asm__("D_004E4910");
extern const char D_004C8298[];
extern u8 D_004CD2D4;
extern f32 ms_fTimeStepNonClipped __asm__("D_004CD300");
extern f32 ms_fTimeStep __asm__("D_004CD110");
extern void* gTextObject __asm__("D_0048A2A0");
extern const char D_004C8220[];
extern const char D_004C8120[];
extern const char D_004C8058[];
extern const char D_004C82A0[];
extern const char D_004C82A8[];
extern const char D_004C82C8[];
extern const char D_004C82D0[];
extern const char D_004C82D8[];
extern const char D_004C82E0[];
extern const char D_004C82E8[];
extern const char D_004C82F8[];
extern const char D_004C8300[];
extern const char D_004C8308[];
extern const char D_004C8310[];
extern const char D_004C8320[];
extern const char D_004C8328[];
extern const char D_004C8338[];
extern const char D_004C8340[];
extern const char D_004C8370[];
extern const char D_004C8350[];
extern const char D_004C8360[];
extern const char D_004C8378[];
extern const char D_004C8380[];
extern "C" {
extern u8 D_00637574[];

void FUN_002801f8(void*);
void Audio_MusicSetFlagB358(void*, u8) __asm__("FUN_002fa930");
void CStreaming_RemoveModel(s32) __asm__("FUN_003cba00");
void FUN_001ceb60(void*, const char*);
void SetVisibility(s32) __asm__("FUN_0036c4e8");
void* AllocMemory(s32) __asm__("FUN_002bd148");
void* OperatorNewArray(s32) __asm__("FUN_002bd178");
void OperatorDeleteArray(void*) __asm__("FUN_002bd1d8");
void IsPedInVehicle(void*) __asm__("FUN_00219d50");
s32 FUN_0045f400(const char*, const char*, ...);
char* FUN_004621f0(char*, const char*);
void FUN_00461fb0(char*);
u32 StrLen(const char*) __asm__("FUN_0045d680");
void LoadAnimationUncompressed(void*, const char*) __asm__("FUN_00280160");
void ZeroMemory(void*, s32, s32) __asm__("FUN_0045cfb8");
void strncpy(char*, const char*, s32) __asm__("FUN_0045db48");
s32 ParseIntStr(const char*) __asm__("FUN_004605f0");
double ParseDoubleStr(const char*, char**) __asm__("FUN_004605d0");
s32 StrCaseCmp(const char*, const char*) __asm__("FUN_00461b00");
void CStreaming_LoadRequestedModel(s32, const char*, s32) __asm__("FUN_003cb968");
void LoadCutsceneData_postload(CCutsceneMgr* mgr) __asm__("FUN_00427318");
}

static inline f32 cs_sqrtf(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline s32 cs_toupper(u8 c) {
    if (FUN_0045cc68(c)) {
        return (s8)(c - 0x20);
    }
    return (s8)c;
}

static inline bool cs_stricmp_ne(const char* a, const char* b) {
    while (*a != '\0') {
        s32 c1 = cs_toupper((u8)*a);
        s32 c2 = cs_toupper((u8)*b);
        a++;
        if (c1 != c2) {
            return true;
        }
        b++;
    }
    return (*b != '\0');
}

static inline void CutsceneDeleteRwObject(CEntity* entity) {
    typedef void (*DeleteRwObjectFn)(CEntity*);
    ((DeleteRwObjectFn)((void**)entity->m_vtable)[0x28 / 4])(entity);
}

static inline void CutsceneDestroyEntity(CEntity* entity) {
    typedef void (*DestroyFn)(CEntity*, s32);
    ((DestroyFn)((void**)entity->m_vtable)[0x10 / 4])(entity, 3);
}

static inline void CutsceneSetModelIndex(CEntity* entity, s32 modelIndex) {
    typedef void (*SetModelIndexFn)(CEntity*, s32);
    ((SetModelIndexFn)((void**)entity->m_vtable)[0x1C / 4])(entity, modelIndex);
}

#ifdef NON_MATCHING
s32 FindCutsceneAudioTrackId(const char* name) {
    for (CCutsceneNameEntry* entry = D_0048A788; entry->name != NULL; entry++) {
        if (!cs_stricmp_ne(name, entry->name)) {
            return entry->id;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/cutscene", FUN_00426088);
#endif

#ifdef NON_MATCHING
char* ReadCutsceneLine(char* src, char* dst) {
    while (*src == '\n' || *src == '\r') {
        src++;
    }
    if (*src == '\0') {
        return NULL;
    }
    while (*src != '\n' && *src != '\r' && *src != '\0') {
        *dst++ = *src++;
    }
    *dst = '\0';
    return src;
}
#else
extern "C" char* FUN_00426188(char* src, char* dst) {
    while (*src == '\n' || *src == '\r') {
        src++;
    }
    if (*src == '\0') {
        return NULL;
    }
    while (*src != '\n' && *src != '\r' && *src != '\0') {
        *dst++ = *src++;
    }
    *dst = '\0';
    return src;
}
#endif

#ifdef NON_MATCHING
static bool cs_strcmp_eq(const char* a, const char* b) {
    while (*a != '\0') {
        if (*a != *b) {
            return false;
        }
        a++;
        b++;
    }
    return (*b == '\0');
}

enum eCutsceneSection {
    CUTSECTION_NONE = 0,
    CUTSECTION_INFO,
    CUTSECTION_MODEL,
    CUTSECTION_TEXT,
    CUTSECTION_UNCOMPRESS,
    CUTSECTION_ATTACH,
    CUTSECTION_REMOVE,
    CUTSECTION_PARTICLE_EFFECT,
    CUTSECTION_EXTRA_COLOR,
};

enum eCutsceneModelType {
    CUTMODEL_PLAYER = 1,
    CUTMODEL_SIMPLE = 2,
    CUTMODEL_REPEATED = 3,
};

void LoadCutsceneData_preload(CCutsceneMgr* mgr) {
    s32 specialId = 0;
    mgr->m_pData = static_cast<CCutsceneData*>(AllocMemory(sizeof(CCutsceneData)));
    FUN_002801f8(mgr);

    if (cs_stricmp_ne(mgr->m_szCutsceneName, D_004C8298)) {
        cDMAudio_ChangeMusicMode(DMAudio, 2);
        s32 trackId = FindCutsceneAudioTrackId(mgr->m_szCutsceneName);
        if (trackId != -1) {
            Audio_MusicSetFlagB358(DMAudio, static_cast<u8>(trackId));
        }
    }

    for (s32 i = 0x17c; i < 0x186; i++) {
        CBaseModelInfo* modelInfo = CModelInfo::GetModelInfo(i);
        if (modelInfo->m_refCount < 1) {
            if (CStreaming_HasModelLoaded(i) != 0) {
                CStreaming_RemoveModel(i);
            }
            modelInfo = CModelInfo::GetModelInfo(i);
            FUN_001ceb60(modelInfo, D_004C82A0);
        }
    }

    mgr->m_nOldHour = gTimeCycle->m_nExtraColour;
    mgr->m_bOldWeather = (gTimeCycle->m_bExtraColourOn != 0);
    mgr->m_nOldExtraColour = D_00487FF8;
    mgr->m_nOldExtraColourOn = CCarCtrl_CarDensityMultiplier;
    mgr->m_vecOffset.x = 0.0f;
    mgr->m_vecOffset.y = 0.0f;
    mgr->m_vecOffset.z = 0.0f;
    mgr->m_numSubtitles = 0;
    mgr->m_currSubtitle = 0;
    mgr->m_numCutsceneObjs = 0;
    mgr->unk_80 = 0;
    mgr->m_numAttachments = 0;
    mgr->m_numRemovedEntities = 0;
    mgr->unk_64 = 0;
    mgr->m_bFading = 0;

    for (s32 i = 0; i < 8; i++) {
        mgr->m_pData->m_aEffects[i][0] = 0;
    }
    for (s32 i = 0; i < 50; i++) {
        mgr->m_pData->m_aModelIds[i] = 0;
    }

    SetVisibility(0);
    CPed* playerPed = reinterpret_cast<CPed*>(FindPlayerPed());
    FUN_003ab280(playerPed->GetWanted());
    playerPed->m_fBreath = playerPed->m_fMaxBreath;
    playerPed->m_bIsVisible = false;
    CPad* pad = CPad::GetPad(0);
    pad->DisablePlayerControls |= 0x80;
    u32 playerIdx = PlayerInFocus;
    reinterpret_cast<CPlayerInfo*>(gPlayers)[playerIdx].MakePlayerSafe(true);

    FormatString(gString, D_004C82A8, mgr->m_szCutsceneName);
    s32 offset, size;
    if (FUN_001754c0(mgr->m_nArchiveHandle, gString, &offset, &size) >= 0) {
        offset <<= 11;
        size <<= 11;
        void* buf = OperatorNewArray(size);
        FormatString(gString, D_004C82B0, D_004B8038, D_004B8038);
        s32 handle = CustomStreamOpen(2, 1, gString);
        CustomStreamSkip(handle, offset);
        CustomStreamRead(handle, buf, size);

        struct {
            u8* hdr;
            u32 zero;
            void* stream;
        } streamCtx;
        streamCtx.hdr = D_00637574;
        streamCtx.zero = 0;
        streamCtx.stream = RelocateAndInitResourceChunk(&streamCtx, buf, 0);
        char* curLine = static_cast<char*>(streamCtx.stream);
        CustomStreamClose(handle, 0);

        s32 section = CUTSECTION_NONE;
        bool bExtraColSet = false;
        char line[1024];
        while ((curLine = ReadCutsceneLine(curLine, line)) != NULL) {
            if (cs_strcmp_eq(line, D_004C82C8)) {
                section = CUTSECTION_NONE;
                continue;
            }
            switch (section) {
            case CUTSECTION_NONE:
                if (cs_strcmp_eq(line, D_004C82D0)) section = CUTSECTION_INFO;
                if (cs_strcmp_eq(line, D_004C82D8)) section = CUTSECTION_MODEL;
                if (cs_strcmp_eq(line, D_004C82E0)) section = CUTSECTION_TEXT;
                if (cs_strcmp_eq(line, D_004C82E8)) section = CUTSECTION_UNCOMPRESS;
                if (cs_strcmp_eq(line, D_004C82F8)) section = CUTSECTION_ATTACH;
                if (cs_strcmp_eq(line, D_004C8300)) section = CUTSECTION_REMOVE;
                if (cs_strcmp_eq(line, D_004C8308)) section = CUTSECTION_PARTICLE_EFFECT;
                if (cs_strcmp_eq(line, D_004C8310)) section = CUTSECTION_EXTRA_COLOR;
                break;
            case CUTSECTION_INFO: {
                bool match = true;
                for (s32 k = 0; k < 6; k++) {
                    if (line[k] != D_004C8320[k]) {
                        match = false;
                        break;
                    }
                }
                if (match) {
                    f32 x, y, z;
                    FUN_0045f400(line + 7, D_004C8328, &x, &y, &z);
                    IsPedInVehicle(FindPlayerPed());
                    mgr->m_vecOffset.x = x;
                    mgr->m_vecOffset.y = y;
                    mgr->m_vecOffset.z = z;
                }
                break;
            }
            case CUTSECTION_MODEL: {
                s32 num;
                char objName[32];
                char animName[32];
                FUN_0045f400(FUN_004621f0(line, D_004C8338), D_004C8058, &num);
                StrCpy(objName, FUN_004621f0(NULL, D_004C8338));
                char* pAnim = FUN_004621f0(NULL, D_004C8338);
                FUN_00461fb0(objName);
                bool first = true;
                if (pAnim != NULL) {
                    do {
                        StrCpy(animName, pAnim);
                        FUN_00461fb0(animName);
                        s32 idx = mgr->m_numCutsceneObjs;
                        StrCpy(mgr->m_pData->m_aAnimNames[idx], objName);
                        StrCpy(mgr->m_pData->m_aAttachNames[idx], animName);
                        if (first) {
                            first = false;
                            mgr->m_pData->m_aEntitySlots[idx] = 0;
                            mgr->m_pData->m_aModelIds[idx] = CUTMODEL_SIMPLE;
                        } else {
                            mgr->m_pData->m_aEntitySlots[idx] = 1;
                            mgr->m_pData->m_aModelIds[idx] = CUTMODEL_REPEATED;
                        }
                        mgr->m_numCutsceneObjs++;
                        pAnim = FUN_004621f0(NULL, D_004C8338);
                    } while (pAnim != NULL);
                }
                break;
            }
            case CUTSECTION_TEXT: {
                s32 startTime, endTime;
                char textKey[8];
                FUN_0045f400(line, D_004C8340, &startTime, &endTime, textKey);
                for (u32 k = 0; k < StrLen(textKey); k++) {
                    if (static_cast<u8>(textKey[k] - 'a') < 26) {
                        textKey[k] -= 0x20;
                    }
                }
                s32 idx = mgr->m_numSubtitles;
                StrCpy(mgr->m_pData->m_aSubtitleKeys[idx], textKey);
                mgr->m_pData->m_aSubtitleStartTimes[idx] = startTime;
                mgr->m_pData->m_aSubtitleDurations[idx] = endTime - startTime;
                mgr->m_numSubtitles++;
                break;
            }
            case CUTSECTION_UNCOMPRESS:
                LoadAnimationUncompressed(mgr, FUN_004621f0(line, D_004C8338));
                break;
            case CUTSECTION_ATTACH: {
                CCutsceneAttachment* attachment = &mgr->m_pData->m_aAttachments[mgr->m_numAttachments];
                FUN_0045f400(line, D_004C8350, &attachment->childIdx, &attachment->parentIdx, &attachment->boneId);
                mgr->m_numAttachments++;
                break;
            }
            case CUTSECTION_REMOVE: {
                f32 x, y, z;
                char name[32];
                FUN_0045f400(line, D_004C8360, &x, &y, &z, name);
                CCutsceneRemoveInfo* removeInfo = &mgr->m_pData->m_aRemoveInfo[mgr->m_numRemovedEntities];
                removeInfo->pos.x = x;
                removeInfo->pos.y = y;
                removeInfo->pos.z = z;
                StrCpy(removeInfo->name, name);
                mgr->m_numRemovedEntities++;
                break;
            }
            case CUTSECTION_PARTICLE_EFFECT: {
                char name[32];
                char name2[32];
                ZeroMemory(name, 0, 32);
                ZeroMemory(name2, 0, 32);
                strncpy(name, FUN_004621f0(line, D_004C8370), 31);
                s32 iTime = ParseIntStr(FUN_004621f0(NULL, D_004C8370));
                s32 unk1 = ParseIntStr(FUN_004621f0(NULL, D_004C8370));
                s32 unk2 = ParseIntStr(FUN_004621f0(NULL, D_004C8370));
                strncpy(name2, FUN_004621f0(NULL, D_004C8370), 31);
                f32 x = static_cast<f32>(ParseDoubleStr(FUN_004621f0(NULL, D_004C8370), NULL));
                f32 y = static_cast<f32>(ParseDoubleStr(FUN_004621f0(NULL, D_004C8370), NULL));
                f32 z = static_cast<f32>(ParseDoubleStr(FUN_004621f0(NULL, D_004C8370), NULL));
                f32 ux = static_cast<f32>(ParseDoubleStr(FUN_004621f0(NULL, D_004C8370), NULL));
                f32 uy = static_cast<f32>(ParseDoubleStr(FUN_004621f0(NULL, D_004C8370), NULL));
                f32 uz = static_cast<f32>(ParseDoubleStr(FUN_004621f0(NULL, D_004C8370), NULL));
                CCutsceneParticleEffect* effect = &mgr->m_pData->m_aParticleEffects[mgr->unk_64];
                effect->bPlayed = 0;
                effect->iTime = iTime;
                effect->unk1 = unk1;
                effect->unk2 = unk2;
                StrCpy(effect->name2, name2);
                effect->x = x;
                effect->y = y;
                effect->z = z;
                effect->unkX = ux;
                effect->unkY = uy;
                effect->unkZ = uz;
                effect->unk10 = 0;
                effect->unk11 = 0;
                StrCpy(effect->name, name);
                mgr->unk_64++;
                break;
            }
            case CUTSECTION_EXTRA_COLOR:
                if (!bExtraColSet) {
                    s32 colorId;
                    FUN_0045f400(line, D_004C8058, &colorId);
                    if (colorId != 0) {
                        FUN_001ce6a0(gTimeCycle, colorId - 1, 0);
                        bExtraColSet = true;
                    }
                }
                break;
            default:
                break;
            }
        }

        if (buf != NULL) {
            OperatorDeleteArray(buf);
        }

        if (mgr->m_numCutsceneObjs != 0) {
            for (s32 i = 0; i < mgr->m_numCutsceneObjs; i++) {
                const char* objName = mgr->m_pData->m_aAnimNames[i];
                if (StrCaseCmp(objName, D_004C8378) == 0) {
                    mgr->m_pData->m_aModelIds[i] = CUTMODEL_PLAYER;
                } else if (mgr->m_pData->m_aModelIds[i] == CUTMODEL_SIMPLE) {
                    s32 modelId;
                    if (FUN_001a7c50(objName, &modelId) == 0) {
                        mgr->m_pData->m_aModelIds[i] = specialId + 0x17c;
                        specialId++;
                        CStreaming_LoadRequestedModel(mgr->m_pData->m_aModelIds[i], objName, 0xe);
                        while (CStreaming_HasModelLoaded(specialId + 0x17c) != 0) {
                            specialId++;
                        }
                    } else {
                        mgr->m_pData->m_aModelIds[i] = modelId;
                        CStreaming_RequestModel(modelId, 0xe, D_004C8380);
                    }
                } else if (mgr->m_pData->m_aModelIds[i] == CUTMODEL_REPEATED) {
                    mgr->m_pData->m_aModelIds[i] = mgr->m_pData->m_aModelIds[i - 1];
                }
            }
            CStreaming_LoadAllRequestedModels(0);
            mgr->m_nState = 1;
            return;
        }
    }

    LoadCutsceneData_postload(mgr);
}
#else
INCLUDE_ASM("asm/nonmatchings/cutscene", FUN_00426220);

INCLUDE_ASM("asm/nonmatchings/cutscene", func_00426858);
#endif

#ifdef NON_MATCHING
void HideRequestedObjects(CCutsceneMgr* mgr) {
    s32 numRemoved = mgr->m_numRemovedEntities;
    mgr->m_numRemovedEntities = 0;

    for (s32 i = 0; i < numRemoved; i++) {
        CCutsceneRemoveInfo& removeInfo = mgr->m_pData->m_aRemoveInfo[i];
        s32 modelId;
        if (FUN_001a7c50(removeInfo.name, &modelId) == 0) {
            continue;
        }

        CVector pos = removeInfo.pos;
        s16 foundCount;
        CEntity* found[32];
        CWorld_FindObjectsOfTypeInRange(1.5f, modelId, &pos, 1, &foundCount, 32, found, 1, 0);

        for (s32 j = 0; j < foundCount; j++) {
            CEntity* entity = found[j];
            if (!entity->m_bUsesCollision) {
                continue;
            }

            CEntity*& storedEntity = mgr->m_pData->m_aRemovedEntities[mgr->m_numRemovedEntities];
            storedEntity = entity;
            if (storedEntity != NULL) {
                CEntity_RegisterReference(storedEntity, &storedEntity);
            }
            storedEntity->m_bUsesCollision = 0;
            mgr->m_numRemovedEntities++;
        }
    }
}

void LoadCutsceneData_postload(CCutsceneMgr* mgr) {
    struct CutsceneStreamHeader {
        u32 magic;
        u32 zero;
        void* data;
    };

    s32 offset;
    s32 size;
    FUN_003b0fe8(0);
    CCarCtrl_CarDensityMultiplier = 0;
    D_00487FF8 = 0;
    EnableStreaming();
    FormatString(gString, D_004C82B0, D_004B8038, D_004B8038);
    s32 handle = CustomStreamOpen(2, 1, gString);
    FormatString(gString, D_004C83B8, mgr->m_szCutsceneName);
    if (FUN_001754c0(mgr->m_nArchiveHandle, gString, &offset, &size) >= 0) {
        CStreaming_MakeSpaceFor(size << 11);
        CustomStreamSkip(handle, offset << 11);
    }
    if (size != 0) {
        s32 byteSize = size << 11;
        CStreaming_MakeSpaceFor(byteSize);
        void* buf = HeapAlloc(gStreamingHeap, byteSize);
        CustomStreamRead(handle, buf, byteSize);

        CutsceneStreamHeader header;
        header.magic = 0x616E696D;
        header.zero = 0;
        void* anim = RelocateAndInitResourceChunk(&header, buf, 0);
        header.data = anim;
        if (gAnimManager == 0) {
            CAnimManager_Alloc();
        }
        s32 idx = CAnimManager_GetAnimationBlockIndex(gAnimManager, mgr->m_szCutsceneName);
        if (gAnimManager == 0) {
            CAnimManager_Alloc();
        }
        CAnimManager_LoadAnimBlock(gAnimManager, idx, anim, buf);
        CSimpleAllocator_SetNodeLock(gStreamingHeap, buf, 1);
        CustomStreamClose(handle, 0);
        FUN_001cf380(mgr->m_animGroup, mgr->m_szCutsceneName,
                     mgr->m_pData->m_aAttachNames, mgr->m_pData->m_aAnimNames, 32);
        mgr->m_bAnimLoaded = 1;
    } else {
        mgr->m_bAnimLoaded = 0;
    }

    FormatString(gString, D_004C82B0, D_004B8038, D_004B8038);
    s32 fd = CFileMgr_OpenFileMode(gString, D_004C83C0);
    FormatString(gString, D_004C83C8, mgr->m_szCutsceneName);
    if (FUN_001754c0(mgr->m_nArchiveHandle, gString, &offset, &size) >= 0) {
        FUN_001791d8(fd, offset << 11, 0);
        s32 camSize = size << 11;
        CStreaming_MakeSpaceFor(camSize);
        void* buf = HeapAlloc(gStreamingHeap, camSize);
        CFileMgr_Read(fd, buf, camSize);

        CutsceneStreamHeader header;
        header.magic = 0x0063616D;
        header.zero = 0;
        void* camData = RelocateAndInitResourceChunk(&header, buf, 0);
        header.data = camData;
        LoadPathSplines(&TheCamera, camData);
        CSimpleAllocator_SetNodeLock(gStreamingHeap, buf, 1);
        mgr->m_bHasCam = 1;
    } else {
        mgr->m_bHasCam = 0;
    }
    CFileMgr_CloseFile(fd);
    mgr->m_fTime = 0.0f;
    mgr->m_nState = 2;
    CPed* playerPed = reinterpret_cast<CPed*>(FindPlayerPed());
    FUN_003ab280(playerPed->GetWanted());
}

void LoadCutsceneData_loading(CCutsceneMgr* mgr) {
    for (s32 i = 0; i < mgr->m_numCutsceneObjs; i++) {
        s32 modelId = mgr->m_pData->m_aModelIds[i];
        if ((u32)(modelId - 0x17C) < 10 && CStreaming_HasModelLoaded(modelId) == 0) {
            return;
        }
    }

    LoadCutsceneData_postload(mgr);

    CObject* lastObj = NULL;
    for (s32 i = 0; i < mgr->m_numCutsceneObjs; i++) {
        if (mgr->m_pData->m_aEntitySlots[i] == 0) {
            lastObj = CreateCutsceneObject(mgr, mgr->m_pData->m_aModelIds[i]);
        }
        if (mgr->m_pData->m_aAttachNames[i][0] != '\0') {
            AddCutsceneAnimation(mgr, mgr->m_pData->m_aAttachNames[i], lastObj);
        }
    }

    for (s32 i = 0; i < mgr->m_numAttachments; i++) {
        CCutsceneAttachment& attachment = mgr->m_pData->m_aAttachments[i];
        AttachObjectToBone(mgr,
            mgr->m_pData->m_aEntities[attachment.parentIdx],
            mgr->m_pData->m_aEntities[attachment.childIdx],
            attachment.boneId);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cutscene", FUN_00427170);

INCLUDE_ASM("asm/nonmatchings/cutscene", FUN_00427318);

INCLUDE_ASM("asm/nonmatchings/cutscene", FUN_00427640);
#endif

#ifdef NON_MATCHING
void LoadCutsceneData(CCutsceneMgr* mgr, const char* name) {
    CTimer_Suspend();
    mgr->m_bLoaded = 1;
    mgr->m_bCutsceneFinished = 0;
    if (mgr->m_bHasStoredWeapons == 0) {
        FUN_003cc080();
    }
    StrCpy(mgr->m_szCutsceneName, name);
    LoadCutsceneData_preload(mgr);
    CTimer_Resume();
}
#else
extern "C" void FUN_004277b8(CCutsceneMgr* mgr, const char* name) {
    CTimer_Suspend();
    mgr->m_bLoaded = 1;
    mgr->m_bCutsceneFinished = 0;
    if (mgr->m_bHasStoredWeapons == 0) {
        FUN_003cc080();
    }
    StrCpy(mgr->m_szCutsceneName, name);
    LoadCutsceneData_preload(mgr);
    CTimer_Resume();
}
#endif

#ifdef NON_MATCHING
void DeleteCutsceneData_overlay(CCutsceneMgr* mgr) {
    if (mgr->m_nState == 0) {
        return;
    }
    CTimer_Suspend();
    D_00487FF8 = mgr->m_nOldExtraColour;
    CCarCtrl_CarDensityMultiplier = mgr->m_nOldExtraColourOn;
    if (mgr->m_bOldWeather == 0) {
        CTimeCycle_StopExtraColour(gTimeCycle, 0);
    } else {
        FUN_001ce6a0(gTimeCycle, mgr->m_nOldHour, 0);
    }

    for (s32 i = 0; i < mgr->m_numRemovedEntities; i++) {
        CEntity*& entity = mgr->m_pData->m_aRemovedEntities[i];
        if (entity != NULL) {
            CleanUpOldReference(entity, &entity);
            entity->m_bUsesCollision = 1;
        }
    }
    mgr->m_numRemovedEntities = 0;
    mgr->unk_64 = 0;
    FUN_003af3d0();
    SetVisibility(1);
    mgr->m_bLoaded = 0;
    mgr->unk_24 = 0;
    mgr->m_bForceCull = 0;

    mgr->m_numEntities--;
    while (mgr->m_numEntities != -1) {
        CWorld_Remove(mgr->m_pData->m_aEntities[mgr->m_numEntities], 1);
        CObject* obj = mgr->m_pData->m_aEntities[mgr->m_numEntities];
        CutsceneDeleteRwObject(obj);
        obj = mgr->m_pData->m_aEntities[mgr->m_numEntities];
        if (obj != NULL) {
            CutsceneDestroyEntity(obj);
        }
        mgr->m_pData->m_aEntities[mgr->m_numEntities] = NULL;
        mgr->m_numEntities--;
    }
    mgr->m_numEntities = 0;

    DestroyAssociations(mgr->m_animGroup);
    if (mgr->m_bAnimLoaded != 0) {
        if (gAnimManager == 0) {
            CAnimManager_Alloc();
        }
        s32 idx = CAnimManager_GetAnimationBlockIndex(gAnimManager, mgr->m_szCutsceneName);
        if (gAnimManager == 0) {
            CAnimManager_Alloc();
        }
        RemoveAnimBlock(gAnimManager, idx);
    }
    mgr->m_bAnimLoaded = 0;
    mgr->m_pData->m_aEffects[0][0] = 0;
    mgr->unk_80 = 0;
    if (mgr->m_bHasCam != 0) {
        FUN_0037c0e8(&TheCamera);
        SetWideScreenOff(&TheCamera);
        DeleteCutSceneCamDataMemory(&TheCamera);
    }
    mgr->m_nState = 0;
    mgr->m_bRunning = 0;

    CPed* playerPed = reinterpret_cast<CPed*>(FindPlayerPed());
    u32 playerIdx = PlayerInFocus;
    playerPed->m_bIsVisible = true;
    CPad::GetPad(0)->DisablePlayerControls &= 0xFF7F;
    reinterpret_cast<CPlayerInfo*>(gPlayers)[playerIdx].MakePlayerSafe(false);

    if (cs_stricmp_ne(mgr->m_szCutsceneName, D_004C8298)) {
        Audio_MusicCallB4B8(DMAudio);
        cDMAudio_ChangeMusicMode(DMAudio, 1);
    }
    EnableStreaming();
    D_004CD2D4 = 0;
    CPad::GetPad(0)->Clear(false);

    if (mgr->m_bHasStoredWeapons != 0) {
        CStreaming_RequestInitialPeds();
        CStreaming_RequestInitialVehicles();
        CStreaming_ProcessQueuedRequests();
        mgr->m_bHasStoredWeapons = 0;

        CPed* restoredPed = reinterpret_cast<CPed*>(FindPlayerPed());
        for (s32 i = 0; i < mgr->m_numRestoreItems; i++) {
            s32 weaponType = mgr->m_pData->m_aRestoreModels[i];
            CWeaponInfo* weaponInfo = GetWeaponInfoForType(weaponType);
            s32 weaponModelId = weaponInfo->m_nModelId;
            u64 flags = CStreaming_GetModelFlags(weaponModelId);
            CStreaming_RequestModel(weaponModelId, 1, NULL);
            CStreaming_LoadAllRequestedModels(0);
            if (GetWeaponInfoForType(mgr->m_pData->m_aRestoreModels[i])->m_nModelId2 != -1) {
                CStreaming_RequestModel(GetWeaponInfoForType(mgr->m_pData->m_aRestoreModels[i])->m_nModelId2, 0, NULL);
                CStreaming_LoadAllRequestedModels(0);
            }
            if (!(flags & 1)) {
                SetModelIsDeletable(weaponModelId);
            }
            CPed_GiveWeapon(restoredPed,
                mgr->m_pData->m_aRestoreModels[i],
                mgr->m_pData->m_aRestoreTypes[i], 1);
        }
        mgr->m_numRestoreItems = 0;
    }

    for (s32 i = 0; i < mgr->m_numCutsceneObjs; i++) {
        CStreaming_Call3c68f0(mgr->m_pData->m_aModelIds[i]);
    }

    if (mgr->m_pData != NULL) {
        FUN_00280308(mgr);
        FreeMemory(mgr->m_pData);
        mgr->m_pData = NULL;
    }

    CVectorPad pos;
    FindPlayerCoors(&pos);
    FUN_003cc0a8(&pos);
    CStreaming_LoadAllRequestedModels(0);
    CTimer_Resume();
}
#else
INCLUDE_ASM("asm/nonmatchings/cutscene", FUN_00427820);
#endif

#ifdef NON_MATCHING
struct RwCutsceneSphere {
    CVector center;
    f32 radius;
};

struct RwCutsceneFrame {
    u8 pad_00[0x04];
    RwCutsceneFrame* parent;
    u8 pad_08[0x08];
    u8 modelling[0x40];
};

struct RpCutsceneAtomic {
    u8 pad_00[0x04];
    RwCutsceneFrame* frame;
};

void* ComputeAtomicBoundingRadius(void* atomicPtr, f32* maxRadius) {
    RpCutsceneAtomic* atomic = static_cast<RpCutsceneAtomic*>(atomicPtr);
    RwCutsceneSphere* sphere = static_cast<RwCutsceneSphere*>(FUN_0039fb60(atomic));
    f32 radius = sphere->radius;
    RwCutsceneSphere* centerSphere = static_cast<RwCutsceneSphere*>(FUN_0039fb60(atomic));
    CVector pos = centerSphere->center;
    RwCutsceneFrame* frame = atomic->frame;
    while (frame->parent != NULL) {
        RwV3dTransformPoints(&pos, &pos, 1, frame->modelling);
        frame = frame->parent;
    }
    radius += cs_sqrtf(pos.x * pos.x + pos.y * pos.y + pos.z * pos.z);
    if (radius > *maxRadius) {
        *maxRadius = radius;
    }
    return atomic;
}
#else
extern "C" void* FUN_00427d50(void* atomic, f32* maxRadius) {
    f32* sphere = (f32*)FUN_0039fb60(atomic);
    f32 radius = sphere[3];
    CVector* center = (CVector*)FUN_0039fb60(atomic);
    CVector pos = *center;
    u8* frame = *(u8**)((u8*)atomic + 4);
    while (*(u8**)(frame + 4) != NULL) {
        RwV3dTransformPoints(&pos, &pos, 1, frame + 0x10);
        frame = *(u8**)(frame + 4);
    }
    radius += cs_sqrtf(pos.x * pos.x + pos.y * pos.y + pos.z * pos.z);
    if (radius > *maxRadius) {
        *maxRadius = radius;
    }
    return atomic;
}
#endif

#ifdef NON_MATCHING
void UpdateCutsceneObjectBoundingBox(void* clump, s32 modelId) {
    f32 maxRadius = D_004DD550[modelId].col.m_boundSphere.m_fRadius;
    f32 radius = maxRadius;
    RpClumpForAllAtomics(clump, ComputeAtomicBoundingRadius, &radius);
    if (maxRadius < 20.0f) {
        maxRadius = 20.0f;
    }
    if (radius > maxRadius) {
        radius = maxRadius;
    }

    CColModel* col = &D_004DD550[modelId].col;
    col->m_boundSphere.m_fRadius = radius;
    CVectorPad v;
    v.x = -radius;
    v.y = -radius;
    v.z = -radius;
    col->m_boundBox.m_vecMin = v;
    v.x = radius;
    v.y = radius;
    v.z = radius;
    col->m_boundBox.m_vecMax = v;
}

CObject* CreateCutsceneObject(CCutsceneMgr* mgr, s32 modelId) {
    if ((u32)(modelId - 0x17C) < 10) {
        CBaseModelInfo* modelInfo = CModelInfo::GetModelInfo(modelId);
        modelInfo->m_bOwnsColModel = 0;
        modelInfo->m_pColModel = &D_004DD550[modelId].col;
        modelInfo = CModelInfo::GetModelInfo(modelId);
        void* clump = modelInfo->GetRwObject();
        D_004DD550[modelId].col.m_boundSphere.m_fRadius = 0.0f;
        UpdateCutsceneObjectBoundingBox(clump, modelId);
    }

    CObject* obj = static_cast<CObject*>(CObject_Alloc(0x220));
    obj = FUN_0031acd8(obj);
    CutsceneSetModelIndex(obj, modelId);
    if (mgr->m_bForceCull != 0) {
        FUN_0031ae30(obj);
    }
    mgr->m_pData->m_aEntities[mgr->m_numEntities] = obj;
    mgr->m_numEntities++;
    return obj;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cutscene", FUN_00427e38);

INCLUDE_ASM("asm/nonmatchings/cutscene", FUN_00427f50);
#endif

#ifdef NON_MATCHING
void AddCutsceneAnimation(CCutsceneMgr* mgr, const char* unused, CObject* obj) {
    u8* rwObj = reinterpret_cast<u8*>(obj->m_pRwObject);
    CAnimBlendAssociation* assoc = reinterpret_cast<CAnimBlendAssociation*>(FUN_001cfa48(mgr->m_animGroup));
    CAnimBlendAssociation_SetCurrentTime(reinterpret_cast<CEntryInfoNode*>(assoc), 0.0f);
    assoc->m_nFlags = (assoc->m_nFlags | 0x40) & ~1;
    CAnimBlendAssociation** headPtr = *reinterpret_cast<CAnimBlendAssociation***>(rwObj + 0x18);
    if (*headPtr != NULL) {
        (*headPtr)->m_pPrev = assoc;
    }
    assoc->m_pNext = *headPtr;
    assoc->m_pPrev = reinterpret_cast<CAnimBlendAssociation*>(headPtr);
    *headPtr = assoc;
}
#else
extern "C" void FUN_00428098(CCutsceneMgr* mgr, void* unused, CObject* obj) {
    u8* rwObj = *(u8**)((u8*)obj + 0x50);
    s32* assoc = (s32*)FUN_001cfa48(mgr->m_animGroup);
    CAnimBlendAssociation_SetCurrentTime((CEntryInfoNode*)assoc, 0.0f);
    assoc[2] = (assoc[2] | 0x40) & ~1;
    s32* headPtr = *(s32**)(rwObj + 0x18);
    if (*headPtr != 0) {
        *(s32**)(*headPtr + 4) = assoc;
    }
    assoc[0] = *headPtr;
    assoc[1] = (s32)headPtr;
    *headPtr = (s32)assoc;
}
#endif

#ifdef NON_MATCHING
void AttachObjectToBone(CCutsceneMgr* mgr, CObject* child, CObject* parent, s32 boneId) {
    void* hierarchy = GetAnimHierarchyFromSkinClump(parent->m_pRwObject);
    void* boneMatrix = RpHAnimIDGetIndex(hierarchy, boneId);
    child->m_pAttachmentObject = parent;
    child->m_pAttachTo = boneMatrix;
}
#else
extern "C" void FUN_00428110(CCutsceneMgr* mgr, CObject* child, CObject* parent, s32 boneId) {
    void* hier = GetAnimHierarchyFromSkinClump(*(void**)((u8*)parent + 0x50));
    void* mat = RpHAnimIDGetIndex(hier, boneId);
    *(CObject**)((u8*)child + 0x1F4) = parent;
    *(void**)((u8*)child + 0x1F0) = mat;
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cutscene", func_00428168);

#ifdef NON_MATCHING
void StartCutscene(CCutsceneMgr* mgr) {
    mgr->m_nStartStep = 1;
    if (mgr->m_bHasCam != 0) {
        SetTargetPosition(&TheCamera, &mgr->m_vecOffset);
        TakeControlWithSpline(&TheCamera, 2);
        SetWideScreenOn(&TheCamera);
        if (TheHud == 0) {
            CHud_Alloc();
        }
        CHud_SetHelpMessage(TheHud, 0, 1, 0, 1);
    }
}
#else
extern "C" void FUN_00428170(CCutsceneMgr* mgr) {
    mgr->m_nStartStep = 1;
    if (mgr->m_bHasCam != 0) {
        SetTargetPosition(D_006F44D0, &mgr->m_vecOffset);
        TakeControlWithSpline(D_006F44D0, 2);
        SetWideScreenOn(D_006F44D0);
        if (TheHud == 0) {
            CHud_Alloc();
        }
        CHud_SetHelpMessage(TheHud, 0, 1, 0, 1);
    }
}
#endif

#ifdef NON_MATCHING
void SetupCutsceneToStart(CCutsceneMgr* mgr) {
    s32 idx = mgr->m_numEntities - 1;
    mgr->m_vecOffset.z += 1.0f;
    while (idx != -1) {
        CObject* obj = mgr->m_pData->m_aEntities[idx];
        CAnimBlendAssociation* assoc = AnimPlugin_GetAnimDataFirstWord(obj->m_pRwObject);
        if (assoc == NULL) {
            obj->SetPosn(mgr->m_vecOffset.x, mgr->m_vecOffset.y, mgr->m_vecOffset.z);
            mgr->m_pData->m_aEntities[idx]->m_vecCutscenePos = mgr->m_vecOffset;
        } else {
            if (obj->m_pAttachTo == NULL) {
                CAnimBlendSequence* sequence = assoc->m_pHierarchy->m_pSequences;
                CAnimBlendKeyFrameTransCompressed* keyFrame =
                    reinterpret_cast<CAnimBlendKeyFrameTransCompressed*>(sequence->m_pKeyFrames);
                f32 transX = FUN_00478ef8(&keyFrame->m_aTranslation[0]);
                f32 transY = FUN_00478ef8(&keyFrame->m_aTranslation[1]);
                f32 transZ = FUN_00478ef8(&keyFrame->m_aTranslation[2]);
                CVectorPad pos;
                pos.x = mgr->m_vecOffset.x + transX;
                pos.y = mgr->m_vecOffset.y + transY;
                pos.z = mgr->m_vecOffset.z + transZ;
                obj->SetPosn(pos.x, pos.y, pos.z);
                pos.x = mgr->m_vecOffset.x + transX;
                pos.y = mgr->m_vecOffset.y + transY;
                pos.z = mgr->m_vecOffset.z + transZ;
                mgr->m_pData->m_aEntities[idx]->m_vecCutscenePos = pos;
            } else {
                assoc->m_nFlags &= ~ASSOC_HAS_TRANSLATION;
            }
            assoc->m_nFlags |= ASSOC_RUNNING;
        }
        CWorld_Add(mgr->m_pData->m_aEntities[idx]);
        CObject* entity = mgr->m_pData->m_aEntities[idx];
        if (entity->m_pRwObject->type == 2) {
            entity->UpdateRpHAnim();
        }
        idx--;
    }
    CTimer_Update();
    CTimer_Update();
    mgr->m_bSkipping = 0;
    mgr->m_bRunning = 1;
    mgr->m_fTime = 0.0f;
    mgr->m_nSkipFadeTimer = 0;
}

void UpdateCutscene(CCutsceneMgr* mgr) {
    if (mgr->m_nState == 1) {
        CTimer_Suspend();
        LoadCutsceneData_loading(mgr);
        CTimer_Resume();
        return;
    }
    if (mgr->m_nState != 2) {
        return;
    }
    switch (mgr->m_nStartStep) {
    case 1:
        SetupCutsceneToStart(mgr);
        HideRequestedObjects(mgr);
        mgr->m_nStartStep++;
        break;
    case 2:
    case 3:
        mgr->m_nStartStep++;
        break;
    case 4:
        mgr->m_nStartStep = 0;
        if (!cs_stricmp_ne(mgr->m_szCutsceneName, D_004C8298)) {
            goto check_running;
        }
        Audio_MusicCallB450(DMAudio);
        break;
    }
check_running:
    if (mgr->m_bRunning == 0) {
        return;
    }
    mgr->m_fTime += ms_fTimeStepNonClipped * 0.02f;
    u32 ms = FUN_00428a98(mgr);
    if (mgr->m_currSubtitle < mgr->m_numSubtitles &&
        mgr->m_pData->m_aSubtitleStartTimes[mgr->m_currSubtitle] < ms) {
        if (gTextObject == NULL) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        void* str = Text_Get(gTextObject, mgr->m_pData->m_aSubtitleKeys[mgr->m_currSubtitle]);
        FUN_003af160(str, mgr->m_pData->m_aSubtitleDurations[mgr->m_currSubtitle], 1, 0, 1);
        mgr->m_currSubtitle++;
    }
    for (s32 i = 0; i < mgr->m_numEntities; i++) {
        CObject* obj = mgr->m_pData->m_aEntities[i];
        if (static_cast<u32>(obj->m_nModelIndex - 0x17C) < 10) {
            UpdateCutsceneObjectBoundingBox(obj->m_pRwObject, obj->m_nModelIndex);
        }
    }
    if (mgr->m_bHasCam != 0 && cs_stricmp_ne(mgr->m_szCutsceneName, D_004C8298)) {
        CCamera* camera = &TheCamera;
        if (camera->Cams[camera->ActiveCam].Mode == CCam::MODE_FLYBY && mgr->m_nState == 2) {
            s32 fadeOffset = 1000;
            u32 camTime = GetCutSceneFinishTime(camera);
            if (!cs_stricmp_ne(mgr->m_szCutsceneName, D_004C8220)) {
                fadeOffset = 1400;
            }
            if (!cs_stricmp_ne(mgr->m_szCutsceneName, D_004C8120)) {
                fadeOffset = 5000;
            }
            if (camTime < ms + fadeOffset) {
                if (mgr->m_bFading == 0) {
                    mgr->m_bFading = 1;
                    CCamera_Fade(1.0f, camera, 0);
                }
            }
            if (mgr->m_bSkipping == 0) {
                if (IsSkipCutsceneJustPressed(mgr) != 0) {
                    mgr->m_nSkipFadeTimer = 1000;
                    mgr->m_bSkipping = 1;
                    CCamera_Fade(1.0f, camera, 0);
                }
            } else {
                mgr->m_nSkipFadeTimer -= FloatToInt(ms_fTimeStep * 20.0f);
                if (mgr->m_nSkipFadeTimer < 0) {
                    if (TheHud == 0) {
                        CHud_Alloc();
                    }
                    FUN_0031d910(TheHud, 0, 1);
                    mgr->m_bCutsceneFinished = 1;
                    FUN_004289d0(mgr);
                    mgr->m_nSkipFadeTimer = 0;
                    mgr->m_bSkipping = 0;
                }
            }
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cutscene", FUN_00428200);

INCLUDE_ASM("asm/nonmatchings/cutscene", FUN_00428470);
#endif
