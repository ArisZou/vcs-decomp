#include "common.h"
#ifdef NON_MATCHING
#include "CPtrList.h"
#endif
#include "CPool.h"
#include "cAudioManager.h"
#include "CRunningScript.h"
#include "General.h"

class CPed {
public:
    u8 m_pad00[0x30];
    CVector m_vecPos; // 0x30..0x3B
    u8 m_pad3C[0x1C8 - 0x3C];
    union {
        u64 m_nPedFlags0; // 0x1C8..0x1CF
        struct {
            u64 m_nPedFlags0Pad0_39 : 40;
            u64 bScriptObjectiveCompleted : 1; // 0x1C8 bit 40
            u64 m_nPedFlags0Pad41_63 : 23;
        };
    };
    u64 m_nPedFlags1; // 0x1D0..0x1D7
    u8 m_pad1D8[0x280 - 0x1D8];
    s32 m_prevObjective; // 0x280..0x283
    u8 m_pad284[0x480 - 0x284];
    void* m_pMyVehicle; // 0x480..0x483
    u8 m_pad484[0x8A4 - 0x484];
    s32 m_nPedState; // 0x8A4..0x8A7
    u8 m_pad8A8[0x8C4 - 0x8A8];
    s32 m_nActionState; // 0x8C4..0x8C7

    void ClearAll() __asm__("FUN_001f2f40");
    bool SetWanderPath(s8 pathStateDest) __asm__("FUN_00206568");
    void SetPedObjectiveWithTarget(s32 objective) __asm__("FUN_003bb4e0");
    void SetPedObjectiveWithTarget(s32 objective, void* entity) __asm__("FUN_003bb670");
    void SetPedObjectiveWithTarget(s32 objective, const CVector& target) __asm__("FUN_003bc148");
    void SetPedObjectiveWithTarget(s32 objective, const CVector& target, f32 radius) __asm__("FUN_003bbd68");
    void SetPedObjectiveWithTarget(s32 objective, s16 param1, s16 param2) __asm__("FUN_003bc028");
    void ClearObjective() __asm__("FUN_003bc778");
};

extern "C" {

union ScriptParam {
    s32 i;
    u32 u;
    f32 f;
};

struct ZoneSlot {
    u8 pad00[4];
    s32 unk04;
    f32 rect[4];
    u8 pad18[0x2C];
    s32 unk44;
};

struct ZoneBuildingData {
    u8 pad00[0x37];
    u8 m_nZoneIndex; // 0x37
};

struct ZoneBuilding {
    u8 pad00[0x12];
    u8 m_bHasZoneData; // 0x12
    u8 pad13;
    ZoneBuildingData* m_pZoneData; // 0x14
};

struct ZoneBuildingPair {
    s32 m_nBuildingIndex;
    ZoneBuildingData* m_pData;
};

extern char D_00499728[];
extern char D_00499738[];
extern char D_00499748[];
extern char D_00499750[];
extern const char D_00499770[];
extern const char D_004998F0[];
extern const char D_00499908[];
extern const char D_00499918[];
extern const char D_00499930[];
extern const char D_00499960[];
extern const char D_00499988[];
extern const char D_004999A8[];
extern const char D_004999C0[];
extern const char D_004999D8[];
extern const char D_004999F8[];

extern u8 gCharTypeTable[] __asm__("D_004CB271");
extern char* D_004CD7C0;
extern s32 D_004CD7C4;
extern s32 D_004CD7C8;
extern s32 D_004CD7D0[];
extern s32 D_004CD894;
extern s32 D_004CD898;
extern char D_004CD8D8[];
extern s32 D_004CD918;

extern s32 D_004818C8;
extern void (*D_004818DC)(s32);
extern CPool* D_004818F8;
extern s32 D_004818FC;
extern s32 gAudioDisabled __asm__("D_00481900");
extern s32 D_00481904;
extern s32 D_00481908;
extern s32 D_0048190C;
extern s32 gSfxSampleCount __asm__("D_00481910");
extern f32 D_00481914;
extern f32 D_00481918;
extern s32 D_0048191C;
extern s32 D_00481920;

extern u32* ms_modelInfoPtrs __asm__("D_00486518");
extern void* gPtrNodePool __asm__("D_00487A8C");
extern void* ms_pPedPool __asm__("D_00487A94");
extern void* ms_pVehiclePool __asm__("D_00487A98");
extern void* ms_pObjectPool __asm__("D_00487AA4");
extern void* TheZones __asm__("D_00488C60");
extern s32 gpMenuPrefs __asm__("D_0048F3D0");

extern s32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern s32 ms_numModelInfos __asm__("D_004CD10C");
extern s32 CGame_currLevel __asm__("D_004CD118");
extern s32 m_CodePause __asm__("D_004CD11C");
extern u32 D_004CD980[];

extern void** D_0048D36C;
extern const char D_00499A30[];
extern const char D_00499A40[];
extern const char D_00499A70[];
extern const char D_00499A78[];
extern const char D_00499A80[];
extern const char D_00499A98[];
extern const char D_00499AE8[];
extern const char D_00499B08[];
extern const char D_00499B18[];
extern const char D_00499B20[];
extern const char D_00499B58[];
extern const char D_00499B60[];
extern const char D_00499B90[];
extern const char D_00499BC8[];
extern const char D_00499BD0[];
extern const char D_00499C10[];
extern const char D_00499C20[];
extern const char D_00499C28[];
extern const char D_00499C30[];
extern const char D_00499C40[];
extern const char D_00499C50[];
extern const char D_00499C60[];
extern const char D_00499C70[];
extern const char D_00499CA8[];
extern const char D_00499D10[];
extern const char D_00499D30[];
extern const char D_00499D40[];
extern const char D_00499D70[];
extern const char D_00499E20[];
extern const char D_00499E28[];
extern const char D_00499E38[];
extern const char D_00499E48[];
extern const char D_00499E58[];
extern const char D_00499E60[];
extern u8 D_00499F60[];
void FUN_0019a1c8(void*, s32);
void luaL_checktype(void*, s32, s32) __asm__("FUN_0019a178");
s32 luaL_getmetafield(void*, s32, const char*) __asm__("FUN_0019a3e8");
s32 FUN_00109aa8(void*, s32, s32);
s32 lua_isnumber(void*, s32) __asm__("FUN_00109a20");
f32 lua_tonumber(void*, s32) __asm__("FUN_00109b90");
void lua_pushnumber(void*, f32) __asm__("FUN_00109e80");
void lua_pushboolean(void*, s32) __asm__("FUN_0010a148");
s32 lua_getmetatable(void*, s32) __asm__("FUN_0010a300");
void FUN_0010a398(void*, s32);
void lua_rawset(void*, s32) __asm__("FUN_0010a448");
s32 FUN_0010a668(void*, s32, s32, s32);
s32 FUN_0010a7b8(void*);
s32 FUN_0010a7d0(void*);
s32 FUN_0010a868(void*, s32);
s32 luaL_callmeta(void*, s32, const char*) __asm__("FUN_0019a468");
const char* luaL_optlstring(void*, s32, const char*, u32*) __asm__("FUN_0019a290");
f32 luaL_optnumber(void*, s32, f32) __asm__("FUN_0019a390");
s32 luaL_loadfile(void*, const char*) __asm__("FUN_0019ada8");
u32 lua_type(void*, s32) __asm__("FUN_00109970");
const char* FUN_001099a0(void*, s32);
void lua_settop(void*, s32) __asm__("FUN_00109788");
s32 lua_gettop(void*) __asm__("FUN_00109770");
void lua_pushcclosure(void*, void*, s32) __asm__("FUN_0010a068");
void lua_rawget(void*, s32) __asm__("FUN_0010a1e0");
void FUN_0010a7e8(void*, s32);
void FUN_0010eee0(void*);
s32 FUN_0010efc8(void*);
void FUN_00334f68(void*, s32);
s32 FUN_001100a0(void*);
s32 FUN_00110138(void*);
void lua_pushlstring(void*, const char*, s32) __asm__("FUN_00109ea0");
s32 lua_toboolean(void*, s32) __asm__("FUN_00109be8");
s32 lua_touserdata(void*, s32) __asm__("FUN_00109d48");
const char* lua_tostring(void*, s32) __asm__("FUN_00109c38");
void lua_pushvalue(void*, s32) __asm__("FUN_00109928");
s32 FUN_00109de0(void*, s32);
void* FUN_00109da0(void*, s32);
s32 FUN_00109a78(void*, s32);
s32 lua_setmetatable(void*, s32) __asm__("FUN_0010a520");
s32 FUN_0010a5a8(void*, s32);
void lua_concat(void*, s32) __asm__("FUN_0010a8c0");
void* lua_newuserdata(void*, u32) __asm__("FUN_0010a980");
void lua_rawgeti(void*, s32, s32) __asm__("FUN_0010a228");
void lua_pushstring(void*, const char*) __asm__("FUN_00109f28");
void lua_pushnil(void*) __asm__("FUN_00109e68");
void lua_insert(void*, s32) __asm__("FUN_00109860");
void FUN_001098d8(void*, s32);
void lua_gettable(void*, s32) __asm__("FUN_0010a190");
void lua_newtable(void*) __asm__("FUN_0010a288");
void lua_settable(void*, s32) __asm__("FUN_0010a400");
void lua_call(void*, s32, s32) __asm__("FUN_0010a620");
void FUN_0010a848(void*);
s32 luaL_error(void*, const char*, ...) __asm__("FUN_00199ea8");
const char* luaL_checklstring(void*, s32, u32*) __asm__("FUN_0019a218");
s32 luaL_loadbuffer(void*, const char*, u32, const char*) __asm__("FUN_0019af28");
void luaL_openlib(void*, const char*, void*, s32) __asm__("FUN_0019a4f8");
void* FUN_00109708(void*);
s32 FUN_001099d0(void*, s32);
void FUN_001096a0(void*, void*, s32);
s32 luaL_argerror(void*, s32, const char*) __asm__("FUN_00199ca0");
void base_open(void*) __asm__("FUN_00110300");
const char* strchr(const char*, s32) __asm__("FUN_0045d27c");
s32 luaL_getn(void*, s32) __asm__("FUN_0019a890");
void luaL_checkstack(void*, s32, const char*) __asm__("FUN_0019a128");
void luaL_where(void*, s32) __asm__("FUN_00199e30");
s32 FUN_002dc048(void*, s32, void*);
void FUN_002dc5d0(void*, const char*, void*);
s32 FUN_00109610(void*, s32);
s32 FUN_00334e70(void*, s32);
s32 LuaB_AuxResume(void*, void*, s32) __asm__("FUN_0010ff20");
void FUN_0045e3e0(const char*, void*);
u64 FUN_00461aa8(const char*, char**, s32);
f32 S64ToFloat(s64) __asm__("FUN_00443ae8");
const char* FUN_0010fae8(void*);
const char* FUN_0010fb58(void*, const char*);
void LuaB_ReplacePathWildcard(void*) __asm__("FUN_0010fbe0");

extern const char D_00499BD8[];
extern const char D_00499BE0[];
extern const char D_00499CC8[];
extern const char D_00499CD8[];
extern const char D_00499D08[];
extern const char D_00499DE8[];
extern const char D_00499BF8[];
extern const char D_00499CE0[];
extern const char D_00499D90[];
extern const char D_00499DB0[];
extern const char D_00499DD0[];
extern const char D_00499E00[];
extern const char D_00499E08[];
extern const char D_00499E10[];
extern const char D_00499AA8[];
extern const char D_00499AC0[];
extern const char D_00499E68[];
extern u8 D_0049A058[];

#define D_004CD984 (D_004CD980[1])
#define D_004CD988 (D_004CD980[2])
#define D_004CD98C (D_004CD980[3])
extern u8 D_004CD990;
extern s32 D_004CD9F0;
extern u8 SampleManager[] __asm__("D_004CDA08");
extern u8 D_004CDA20[];
extern f32 D_004CDA24;
extern f32 D_004CDA28;
extern s32 D_004CDB00[];
extern CSfxCtrl D_004CDC40;
extern s32 D_004CE280;
extern u8 D_004CE2C0[];
#define D_004CE2E4 (*(s32*)(D_004CE2C0 + 0x24))
extern s32 D_004CE300;
extern u8 D_004D3D40[];
#define D_004D3D64 (*(s32*)(D_004D3D40 + 0x24))

extern u8 MusicManager[] __asm__("D_004E41E0");
extern ScriptParam ScriptParams[] __asm__("D_0050DEF8");
extern u8 gStreamingHeap[] __asm__("D_0051F420");
extern u8 D_006F4FD4;

void FUN_00128ef8(void);
f32 CWorld_FindGroundZForCoord(f32 x, f32 y) __asm__("FUN_00196778");
s32 FUN_001c7138(void*, u32);
s32 FUN_001c71b0(void*, u32);
void FUN_001f2f40(void*);
s32 IsPedInControl(void*) __asm__("FUN_001fd9e0");
void FUN_00206568(void*, s8);
void SetFollowPath(s32, void*, void*, s32, s32, s32, s32) __asm__("FUN_002071a0");
void CPed_ResetPathNodes(void*) __asm__("FUN_002097b8");
void SetPedPathNodeTimer(void*, s32) __asm__("FUN_002188e0");
s32 CFileMgr_OpenFile(const char*) __asm__("FUN_002206f0");
void FileClose(s32) __asm__("FUN_00220710");
s32 FileGetSize(s32) __asm__("FUN_00220750");
s32 FileRead(s32, s32, s32) __asm__("FUN_00220778");
void* FindPlayerPed(void) __asm__("FUN_0024a430");
void CRunningScript_CollectParameters(void*, void*, s16, void*) __asm__("FUN_00254b90");
void CRunningScript_StoreParameters(void*, void*, s16) __asm__("FUN_00254f70");
void SetupAnyGaragesForThisIsland(void) __asm__("FUN_0025cc80");
void CColModel_Construct(void*) __asm__("FUN_00288440");
void CColModel_RemoveCollisionVolumes(void*) __asm__("FUN_00288c30");
s32 FUN_002af450(s32);
void HeapFree(void*, s32) __asm__("FUN_002bc9f8");
s32 OperatorNewArray(s32) __asm__("FUN_002bd178");
void CStreaming_RegisterPointer(void*, s32, s32) __asm__("FUN_002e5e88");
void CStreaming_UnregisterPointer(void*, s32) __asm__("FUN_002e5f50");
void CTimer_Suspend(void) __asm__("FUN_002f4ca8");
void CTimer_Resume(void) __asm__("FUN_002f4cc0");
s32 CTheZones_GetLevelFromPosition2D(void*, void*) __asm__("FUN_003679d8");
void CPed_RestorePreviousState(void*) __asm__("FUN_00392f10");
s32 CMenuManager_GetIsMenuActive(void*) __asm__("FUN_003b5130");
void SetPedObjective(void*, s32) __asm__("FUN_003bb4e0");
void SetPedObjectiveWithTarget(void*, s32, void*) __asm__("FUN_003bb670");
void FUN_003bbd68(f32, void*, s32, void*);
void FUN_003bc028(void*, s32, s16, s16);
void CPed_ClearObjective(void*) __asm__("FUN_003bc778");
void CStreaming_LoadAllRequestedModels(s32) __asm__("FUN_003cba50");
s32 CStreaming_HasModelLoaded(void*) __asm__("FUN_003cba78");
u32 CStreaming_IsModelLoadedById(s32) __asm__("FUN_003cbaf8");
void* CStreaming_GetStreamIndexType0(s32) __asm__("FUN_003cbb20");
void CStreaming_RequestModelType0(s32, s32) __asm__("FUN_003cbbe8");
void SetModelIsDeletable(void*) __asm__("FUN_003cbeb8");
s32 CStreaming_Call3c6778(void) __asm__("FUN_003cc008");
s32 CPedAttractorManager_GetEffectForIceCreamVan(void*, void*, void*) __asm__("FUN_003fe038");
void* GetPedAttractorManager(void) __asm__("FUN_003fe718");
s32 CPedAttractorManager_RegisterPedWithAttractor(void*, void*, s32, void*) __asm__("FUN_003ffdb0");
s32 CPedAttractorManager_HasEmptySlot(void*, s32) __asm__("FUN_00401338");
s32 CPedAttractorManager_IsApproachable(s32, void*, s32, void*) __asm__("FUN_00401458");
void FUN_004016a8(s32, void*, void*);
void PedAI_SetFormationType(void*, s32) __asm__("FUN_0040f7c0");
s64 Mul64(u32, s32) __asm__("FUN_00443bc8");
void FUN_0044e860(s32);
s32 FUN_0044f040(void);
void FUN_0044f120(s32);
void strcat(char*, const char*) __asm__("FUN_0045d14c");
void StrCpy(char*, const char*) __asm__("FUN_0045d568");
s32 StrLen(const char*) __asm__("FUN_0045d680");
void FormatString(char*, const char*, ...) __asm__("FUN_0045f378");
void FUN_00468a08(void);
void sceSifInitRpc(s32) __asm__("FUN_0046a530");
s32 sceSifBindRpc(void*, s32, s32) __asm__("FUN_0046ab78");
void sceSifCallRpc(void*, u32, s32, void*, s32, void*, s32, s32, s32) __asm__("FUN_0046ad58");
void sceFsReset(void) __asm__("FUN_0046bcf8");
s32 sceOpen(const char*, s32, s32) __asm__("FUN_0046bd30");
void FUN_0046bfc0(s32);
void sceSifLoadFileReset(void) __asm__("FUN_0046cea0");
s32 FUN_0046ced8(const char*);
s32 FUN_0046d1b0(const char*, s32, s32, void*);
s32 FUN_0046d348(void);
s32 FUN_0046d398(const char*);
void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
void* CMenuManager_GetInstance(void) __asm__("FUN_00471400");
#ifdef NON_MATCHING
void* FUN_004716a8(void*);
#else
void FUN_004716a8(void*);
#endif
void FUN_00471740(void*, s32);
void* CPedPool_GetAt(void*, s32) __asm__("FUN_00471788");
void* CVehiclePool_GetAt(void*, s32) __asm__("FUN_004717d0");
void* CObjectPool_GetAt(void*, s32) __asm__("FUN_00471818");
void DPRINT(const char*, ...) __asm__("FUN_004719a8");
s32 MusicMgr_StartGame(void*, s32) __asm__("FUN_00189078");

/* Forward declarations within missionaudio */
void BuildIopImagePath(char* outPath) __asm__("FUN_0010ab68");
s32 FindModuleFile(const char* name, char* outPath) __asm__("FUN_0010ad58");
void InitIopFileSystem(s32 mode, s32 rebootIop, char* searchPath, const char* hostPrefix) __asm__("FUN_0010aff0");
s32 LoadIopModule(const char* name, s32 argLen, s32 args, s32* outResult) __asm__("FUN_0010b270");
s32 IsIopFileSystemReady(void) __asm__("FUN_0010afa8");
s32 FUN_0010ad58(const char* name, char* outPath);
void FUN_0010b500(s32);
void InvokeIopCallback(s32 arg) __asm__("FUN_0010b500");

struct LinkedListNode16 {
    u8 pad00[0x0C];
    u16 nextIndex;
    u16 pad0E;
};

LinkedListNode16* FindLastNode(LinkedListNode16* node, LinkedListNode16* base) __asm__("FUN_0010b598");
s32 CmdCharWanderDir(CRunningScript* script) __asm__("FUN_0010b5d8");
void FUN_0010d678(void*, const char*, ...);
void FUN_0010d6b0(s32, u32);
s32 MapChannelToCore(s32 channel, s32* outVoice, s32* outCore) __asm__("FUN_0010d6d8");
struct SfxSampleInfo {
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

struct SfxDriverState {
    u32 m_nUnk00;                   // 0x00
    u8 m_nUnk04;                    // 0x04
    u8 m_nUnk05;                    // 0x05
    u8 m_nMasterVolume;             // 0x06
    u8 m_nSfxVolume;                // 0x07
    u8 m_nMusicVolume;              // 0x08
    u8 m_pad09[3];                  // 0x09..0x0B
    u32 m_nUnk0C;                   // 0x0C
    u8 m_nUnk10;                    // 0x10
    u8 m_nUnk11;                    // 0x11
    u8 m_nUnk12;                    // 0x12
    u8 m_pad13;                     // 0x13
    SfxSampleInfo* m_pSampleInfo;   // 0x14
};

SfxDriverState* InitSfxDriver(SfxDriverState* driver) __asm__("FUN_0010d718");
s32 LoadSampleBankHeader(void) __asm__("FUN_0010d788");
s32 InitialiseSfxSystem(SfxDriverState* driver) __asm__("FUN_0010d868");
s32 FUN_0010dce8(void);
s32 FUN_0010dd50(u32, s32);
s32 SendSfxRpcCommand(u32 command, s32 value) __asm__("FUN_0010dd50");
void SetChannelVolume(SfxDriverState* driver, s32 channel, u32 volume, s32 useAltVolume) __asm__("FUN_0010df98");
void SetChannelPan(SfxDriverState* driver, s32 channel, u32 pan) __asm__("FUN_0010e128");
void FUN_0010e320(u8*, u8);
s8 FUN_0010e418(s32, u32);
s32 QuerySfxRpcStatus(void) __asm__("FUN_0010e8d0");
void SetSfxRpcParam(void* unused, s32 value) __asm__("FUN_0010e8f8");
s32 FUN_0010e918(void);
s32 BindIopAudioRpc(void) __asm__("FUN_0010e918");
s32 FUN_0010e970(u32, s32);
s32 SendIopAudioRpcCommand(u32 command, s32 value) __asm__("FUN_0010e970");
void FUN_0010e9c8(s32, s32);
s32 FUN_0010d598(s32);
s32 FUN_0010d458(void*);

/* ================================================================
 * PS2 CD / IOP File Helpers (0x0010ab68 .. 0x0010b528)
 * ================================================================ */

static inline char ToUpperAscii(char c) {
    return (gCharTypeTable[static_cast<u8>(c)] & 2) ? static_cast<char>(c - 0x20) : c;
}

static inline char ToLowerAscii(char c) {
    return (gCharTypeTable[static_cast<s32>(c)] & 1) ? static_cast<char>(c + ' ') : c;
}

#ifdef NON_MATCHING
void BuildIopImagePath(char* outPath) {
    if (D_004CD7C8 != 0) {
        for (s32 i = 0; i < 9; i++) {
            outPath[i] = D_00499728[i];
        }
        char* p = outPath + 8;
        const char* src = D_004CD7C0;
        while (*src != '\0' && *src != ';') {
            *p++ = ToUpperAscii(*src++);
        }
        if (D_004CD7C0[0] != '\0' && D_004CD7C0[0] != ';') {
            *p++ = '\\';
        }
        src = D_00499738;
        while (*src != '\0') {
            *p++ = ToUpperAscii(*src++);
        }
        *p++ = ';';
        *p++ = '1';
        *p = '\0';
        return;
    }

    for (s32 i = 0; i < 7; i++) {
        outPath[i] = D_00499748[i];
    }
    const char* src = D_004CD7C0;
    char* p = outPath + 6;
    while (*src != '\0' && *src != ';') {
        *p++ = *src++;
    }
    if (D_004CD7C0[0] != '\0' && D_004CD7C0[0] != ';') {
        *p++ = '/';
    }
    src = D_00499750;
    while (*src != '\0') {
        *p++ = *src++;
    }
    *p = '\0';
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010ab68);
#endif

#ifdef NON_MATCHING
s32 FindModuleFile(const char* name, char* outPath) {
    const char* dir = D_004CD7C0;
    while (true) {
        if (D_004CD7C8 == 0) {
            StrCpy(outPath, D_004CD8D8);
            char* base = outPath + D_004CD918;
            char* p = base;
            while (*dir != '\0' && *dir != ';') {
                *p++ = *dir++;
            }
            *p = '\0';
            if (p != base) {
                *p++ = '/';
                *p = '\0';
            }
            strcat(p, name);
        } else {
            for (s32 i = 0; i < 9; i++) {
                outPath[i] = D_00499728[i];
            }
            char* base = outPath + 8;
            char* p = base;
            while (*dir != '\0' && *dir != ';') {
                char out = ToUpperAscii(*dir++);
                if (out == '/') {
                    out = '\\';
                }
                *p++ = out;
            }
            if (p != base) {
                *p++ = '\\';
                *p = '\0';
            }
            const char* n = name;
            while (*n != '\0') {
                *p++ = ToUpperAscii(*n++);
            }
            *p++ = ';';
            *p++ = '1';
            *p = '\0';
        }
        s32 fd = sceOpen(outPath, 1, 0);
        if (fd >= 0) {
            FUN_0046bfc0(fd);
            return 1;
        }
        if (*dir++ == '\0') {
            return 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010ad58);
INCLUDE_ASM("asm/nonmatchings/missionaudio", func_0010AF88);
#endif

#ifdef NON_MATCHING
s32 IsIopFileSystemReady(void) {
    return 1;
}
#else
s32 FUN_0010afa8(void) {
    return 1;
}
#endif
INCLUDE_ASM("asm/nonmatchings/missionaudio", func_0010AFB0);

#ifdef NON_MATCHING
void InitIopFileSystem(s32 mode, s32 rebootIop, char* searchPath, const char* hostPrefix) {
    char buf[128];
    D_004CD7C4 = mode;
    if (mode == 0) {
        for (s32 i = 0; i < 7; i++) {
            D_004CD8D8[i] = D_00499748[i];
        }
        D_004CD918 = StrLen(D_004CD8D8);
        D_004CD7C8 = 0;
    } else if (mode == 4) {
        s32 i = 0;
        while (*hostPrefix != ',') {
            D_004CD8D8[i++] = *hostPrefix++;
        }
        D_004CD8D8[i] = ',';
        D_004CD8D8[i + 1] = '\0';
        D_004CD918 = StrLen(D_004CD8D8);
        D_004CD7C8 = 0;
    } else {
        D_004CD7C8 = 1;
    }

    D_004CD894 = 10;
    D_004CD898 = 0;
    D_004CD7C0 = searchPath;
    for (s32 i = 0; i < 16; i++) {
        D_004CD7D0[i * 3] = -1;
        D_004CD7D0[i * 3 + 1] = 0;
    }

    if (rebootIop != 0) {
        if (D_004CD7C8 != 0) {
            FUN_0044e860(0);
        }
        BuildIopImagePath(buf);
        while (FUN_0046d398(buf) == 0) {}
        while (FUN_0046d348() == 0) {}
        FUN_00468a08();
    }

    sceSifInitRpc(0);
    sceSifLoadFileReset();
    sceFsReset();

    if (D_004CD7C8 != 0) {
        s32 media;
        if (D_004CD7C4 == 1) {
            media = 1;
        } else {
            media = 2;
            if (D_004CD7C4 != 2 && FUN_0044f040() == 0x12) {
                media = 1;
            }
        }
        FUN_0044e860(0);
        FUN_0044f120(media);
        sceFsReset();
    }
    D_004818C8 = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010aff0);
INCLUDE_ASM("asm/nonmatchings/missionaudio", func_0010B268);
#endif

#ifdef NON_MATCHING
s32 LoadIopModule(const char* name, s32 argLen, s32 args, s32* outResult) {
    char lower[128];
    char path[128];

    FUN_0010b500(0);
    const char* src = name;
    char* dst = lower;
    while (*src != '\0') {
        *dst++ = ToLowerAscii(*src++);
    }
    *dst = '\0';

    s32 moduleId = FUN_0046ced8(lower);
    s32 slot;
    if (moduleId < 0) {
        slot = 0;
        while (slot < 16 && D_004CD7D0[slot * 3] != -1) {
            slot++;
        }
        StrCpy(lower, name);
        strcat(lower, D_00499770);
        if (FindModuleFile(lower, path) != 0) {
            moduleId = FUN_0046d1b0(path, argLen, args, &D_004CD7D0[slot * 3 + 2]);
            if (moduleId < 0) {
                return moduleId;
            }
            D_004CD7D0[slot * 3] = moduleId;
            D_004CD7D0[slot * 3 + 1] = 1;
        }
    } else {
        for (s32 i = 0; i < 16; i++) {
            if (D_004CD7D0[i * 3] == moduleId) {
                D_004CD7D0[i * 3 + 1]++;
                break;
            }
        }
        slot = 0;
        while (slot < 16 && D_004CD7D0[slot * 3] != -1) {
            slot++;
        }
        D_004CD7D0[slot * 3] = moduleId;
        D_004CD7D0[slot * 3 + 1] = 1;
    }

    if (outResult != NULL) {
        *outResult = D_004CD7D0[slot * 3 + 2];
    }
    return moduleId;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010b270);
INCLUDE_ASM("asm/nonmatchings/missionaudio", func_0010B4A8);
#endif

#ifdef NON_MATCHING
void InvokeIopCallback(s32 arg) {
    D_004818DC(arg);
}
#else
void FUN_0010b500(s32 param_1) {
    D_004818DC(param_1);
}
#endif
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/missionaudio", func_0010B528);

/* ================================================================
 * Pool / Tree Helpers (0x0010b548 .. 0x0010b598)
 * ================================================================ */

#ifdef NON_MATCHING
} // extern "C"
void* CPtrNodeDoubleLink::operator new(u32 size) {
    (void)size;
    return FUN_004716a8(gPtrNodePool);
}
extern "C" {
#else
void FUN_0010b548(void) {
    FUN_004716a8(gPtrNodePool);
}
#endif

#ifdef NON_MATCHING
} // extern "C"
void CPtrNodeDoubleLink::operator delete(void* node) {
    FUN_00471740(gPtrNodePool, reinterpret_cast<s32>(node));
}
extern "C" {
#else
void FUN_0010b570(s32 param_1) {
    FUN_00471740(gPtrNodePool, param_1);
}
#endif

#ifdef NON_MATCHING
LinkedListNode16* FindLastNode(LinkedListNode16* node, LinkedListNode16* base) {
    u16 next = node->nextIndex;
    if (next == 0) {
        return node;
    }
    return FindLastNode(&base[next], base);
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010b598);
#endif

/* ================================================================
 * Script Commands (0x0010b5d8 .. 0x0010ccc0)
 * ================================================================ */

static inline void UpdateCompareFlag(u8* script, u8 flag) {
    CRunningScript* runningScript = reinterpret_cast<CRunningScript*>(script);
    runningScript->UpdateCompareFlag(flag != 0);
}

#ifdef NON_MATCHING
s32 CmdCharWanderDir(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    ped->ClearAll();
    u32 pathDir = ScriptParams[1].u;
    if (pathDir > 7) {
        pathDir = static_cast<u32>(static_cast<u64>(Mul64(CGeneral::GetRandomNumber(), 7) << 1) >> 32);
    }
    ped->SetWanderPath(static_cast<s8>(pathDir));
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010b5d8);
#endif

#ifdef NON_MATCHING
s32 CmdCharSetIdle(CRunningScript* script) __asm__("FUN_0010b680");
s32 CmdCharSetIdle(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    ped->bScriptObjectiveCompleted = 0;
    SetPedObjective(ped, 1); // OBJECTIVE_WAIT_ON_FOOT
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010b680);
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjNoObj(CRunningScript* script) __asm__("FUN_0010b6f0");
s32 CmdSetCharObjNoObj(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    ped->bScriptObjectiveCompleted = 0;
    ped->ClearObjective();
    ped->m_prevObjective = 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010b6f0);
#endif

#ifdef NON_MATCHING
s32 CmdIsCharObjectivePassed(CRunningScript* script) __asm__("FUN_0010b760");
s32 CmdIsCharObjectivePassed(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    script->UpdateCompareFlag(ped->bScriptObjectiveCompleted);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010b760);
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjWaitOnFoot(CRunningScript* script) __asm__("FUN_0010b840");
s32 CmdSetCharObjWaitOnFoot(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(1); // OBJECTIVE_WAIT_ON_FOOT
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010b840);
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjFleeOnFootTillSafe(CRunningScript* script) __asm__("FUN_0010b8b0");
s32 CmdSetCharObjFleeOnFootTillSafe(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(3); // OBJECTIVE_FLEE_ON_FOOT_TILL_SAFE
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010b8b0);
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjGuardSpot(CRunningScript* script) __asm__("FUN_0010b920");
s32 CmdSetCharObjGuardSpot(CRunningScript* script) {
    CVector pos;
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    pos.x = ScriptParams[1].f;
    pos.y = ScriptParams[2].f;
    pos.z = ScriptParams[3].f;
    if (pos.z == -100.0f || pos.z <= -250.0f) {
        pos.z = CWorld_FindGroundZForCoord(pos.x, pos.y);
    }
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(4, pos); // OBJECTIVE_GUARD_SPOT
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010b920);
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjGuardArea(CRunningScript* script) __asm__("FUN_0010ba10");
s32 CmdSetCharObjGuardArea(CRunningScript* script) {
    CVector pos;
    CRunningScript_CollectParameters(script, &script->m_nIp, 5, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    f32 infX = ScriptParams[1].f;
    f32 supX = ScriptParams[3].f;
    if (supX < infX) {
        f32 tmp = infX;
        infX = supX;
        supX = tmp;
    }
    f32 infY = ScriptParams[2].f;
    f32 supY = ScriptParams[4].f;
    if (supY < infY) {
        f32 tmp = infY;
        infY = supY;
        supY = tmp;
    }
    f32 centerX = (infX + supX) * 0.5f;
    f32 centerY = (infY + supY) * 0.5f;
    CPed* player = static_cast<CPed*>(FindPlayerPed());
    f32 dx = centerX - infX;
    f32 dy = centerY - infY;
    pos.z = (player->m_vecPos.z - 1.04f) + 0.1f;
    f32 radius = (dy < dx) ? dx : dy;
    ped->bScriptObjectiveCompleted = 0;
    pos.x = centerX;
    pos.y = centerY;
    ped->SetPedObjectiveWithTarget(4, pos, radius); // OBJECTIVE_GUARD_SPOT
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010ba10);
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjWaitInCar(CRunningScript* script) __asm__("FUN_0010bb58");
s32 CmdSetCharObjWaitInCar(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(6); // OBJECTIVE_WAIT_IN_CAR
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010bb58);
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjFollowChar(CRunningScript* script) __asm__("FUN_0010bbc8");
s32 CmdSetCharObjFollowChar(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    void* targetPed = CPedPool_GetAt(ms_pPedPool, ScriptParams[1].i);
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(8, targetPed);
    return 0;
}
#else
s32 FUN_0010bbc8(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 2, ScriptParams);
    u8* ped = (u8*)CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i);
    void* ped2 = CPedPool_GetAt(ms_pPedPool, ScriptParams[1].i);
    *(u64*)(ped + 0x1c8) &= ~0x10000000000ULL;
    SetPedObjectiveWithTarget(ped, 8, ped2);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjKillCharAnyMeans(CRunningScript* script) __asm__("FUN_0010bc60");
s32 CmdSetCharObjKillCharAnyMeans(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    void* targetPed = CPedPool_GetAt(ms_pPedPool, ScriptParams[1].i);
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(9, targetPed); // OBJECTIVE_KILL_CHAR_ANY_MEANS
    return 0;
}
#else
s32 FUN_0010bc60(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 2, ScriptParams);
    u8* ped = (u8*)CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i);
    void* ped2 = CPedPool_GetAt(ms_pPedPool, ScriptParams[1].i);
    *(u64*)(ped + 0x1c8) &= ~0x10000000000ULL;
    SetPedObjectiveWithTarget(ped, 9, ped2);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjFleeCharOnFootAlways(CRunningScript* script) __asm__("FUN_0010bcf8");
s32 CmdSetCharObjFleeCharOnFootAlways(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    void* targetPed = CPedPool_GetAt(ms_pPedPool, ScriptParams[1].i);
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(11, targetPed); // OBJECTIVE_FLEE_CHAR_ON_FOOT_ALWAYS
    return 0;
}
#else
s32 FUN_0010bcf8(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 2, ScriptParams);
    u8* ped = (u8*)CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i);
    void* ped2 = CPedPool_GetAt(ms_pPedPool, ScriptParams[1].i);
    *(u64*)(ped + 0x1c8) &= ~0x10000000000ULL;
    SetPedObjectiveWithTarget(ped, 11, ped2);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjGotoCharOnFoot(CRunningScript* script) __asm__("FUN_0010bd90");
s32 CmdSetCharObjGotoCharOnFoot(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    void* targetPed = CPedPool_GetAt(ms_pPedPool, ScriptParams[1].i);
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(12, targetPed); // OBJECTIVE_GOTO_CHAR_ON_FOOT
    return 0;
}
#else
s32 FUN_0010bd90(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 2, ScriptParams);
    u8* ped = (u8*)CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i);
    void* ped2 = CPedPool_GetAt(ms_pPedPool, ScriptParams[1].i);
    *(u64*)(ped + 0x1c8) &= ~0x10000000000ULL;
    SetPedObjectiveWithTarget(ped, 12, ped2);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjLeaveCar(CRunningScript* script) __asm__("FUN_0010be28");
s32 CmdSetCharObjLeaveCar(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    void* vehicle = CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1].i);
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(16, vehicle); // OBJECTIVE_LEAVE_CAR
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010be28);
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjEnterCarAsPassenger(CRunningScript* script) __asm__("FUN_0010beb8");
s32 CmdSetCharObjEnterCarAsPassenger(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    void* vehicle = CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1].i);
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(17, vehicle); // OBJECTIVE_ENTER_CAR_AS_PASSENGER
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010beb8);
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjEnterCarAsDriver(CRunningScript* script) __asm__("FUN_0010bf48");
s32 CmdSetCharObjEnterCarAsDriver(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    void* vehicle = CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1].i);
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(18, vehicle); // OBJECTIVE_ENTER_CAR_AS_DRIVER
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010bf48);
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjDestroyObject(CRunningScript* script) __asm__("FUN_0010bfd8");
s32 CmdSetCharObjDestroyObject(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    void* object = CObjectPool_GetAt(ms_pObjectPool, ScriptParams[1].i);
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(21, object); // OBJECTIVE_DESTROY_OBJECT
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010bfd8);
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjDestroyCar(CRunningScript* script) __asm__("FUN_0010c068");
s32 CmdSetCharObjDestroyCar(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    void* vehicle = CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1].i);
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(22, vehicle); // OBJECTIVE_DESTROY_CAR
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010c068);
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjGotoAreaOnFoot(CRunningScript* script) __asm__("FUN_0010c0f8");
s32 CmdSetCharObjGotoAreaOnFoot(CRunningScript* script) {
    CVector pos;
    CRunningScript_CollectParameters(script, &script->m_nIp, 5, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    f32 infX = ScriptParams[1].f;
    f32 supX = ScriptParams[3].f;
    if (supX < infX) {
        f32 tmp = infX;
        infX = supX;
        supX = tmp;
    }
    f32 infY = ScriptParams[2].f;
    f32 supY = ScriptParams[4].f;
    if (supY < infY) {
        f32 tmp = infY;
        infY = supY;
        supY = tmp;
    }
    f32 centerX = (infX + supX) * 0.5f;
    f32 centerY = (infY + supY) * 0.5f;
    CPed* player = static_cast<CPed*>(FindPlayerPed());
    f32 dx = centerX - infX;
    f32 dy = centerY - infY;
    pos.z = (player->m_vecPos.z - 1.04f) + 0.1f;
    f32 radius = (dy < dx) ? dx : dy;
    ped->bScriptObjectiveCompleted = 0;
    pos.x = centerX;
    pos.y = centerY;
    ped->SetPedObjectiveWithTarget(24, pos, radius); // OBJECTIVE_GOTO_AREA_ON_FOOT
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010c0f8);
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjGotoCoordOnFoot(CRunningScript* script) __asm__("FUN_0010c240");
s32 CmdSetCharObjGotoCoordOnFoot(CRunningScript* script) {
    CVector pos;
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    pos.x = ScriptParams[1].f;
    pos.y = ScriptParams[2].f;
    CPed* player = static_cast<CPed*>(FindPlayerPed());
    pos.z = (player->m_vecPos.z - 1.04f) + 0.1f;
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(24, pos); // OBJECTIVE_GOTO_AREA_ON_FOOT
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010c240);
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjFollowCharInFormation(CRunningScript* script) __asm__("FUN_0010c310");
s32 CmdSetCharObjFollowCharInFormation(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    void* target = CPedPool_GetAt(ms_pPedPool, ScriptParams[1].i);
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(15, target);
    PedAI_SetFormationType(ped, ScriptParams[2].i);
    return 0;
}
#else
s32 FUN_0010c310(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 3, ScriptParams);
    u8* ped = (u8*)CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i);
    void* ped2 = CPedPool_GetAt(ms_pPedPool, ScriptParams[1].i);
    *(u64*)(ped + 0x1c8) &= ~0x10000000000ULL;
    SetPedObjectiveWithTarget(ped, 15, ped2);
    PedAI_SetFormationType(ped, ScriptParams[2].i);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjStealAnyCar(CRunningScript* script) __asm__("FUN_0010c3b0");
s32 CmdSetCharObjStealAnyCar(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(35); // OBJECTIVE_STEAL_ANY_CAR
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010c3b0);
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjLeaveAnyCar(CRunningScript* script) __asm__("FUN_0010c420");
s32 CmdSetCharObjLeaveAnyCar(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(16, ped->m_pMyVehicle); // OBJECTIVE_LEAVE_CAR
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010c420);
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjFleeCar(CRunningScript* script) __asm__("FUN_0010c490");
s32 CmdSetCharObjFleeCar(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    void* vehicle = CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1].i);
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(41, vehicle); // OBJECTIVE_FLEE_CAR
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010c490);
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjKillCharOnFoot(CRunningScript* script) __asm__("FUN_0010c520");
s32 CmdSetCharObjKillCharOnFoot(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    void* target = CPedPool_GetAt(ms_pPedPool, ScriptParams[1].i);
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(13, target);
    return 0;
}
#else
s32 FUN_0010c520(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 2, ScriptParams);
    u8* ped = (u8*)CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i);
    void* ped2 = CPedPool_GetAt(ms_pPedPool, ScriptParams[1].i);
    *(u64*)(ped + 0x1c8) &= ~0x10000000000ULL;
    SetPedObjectiveWithTarget(ped, 13, ped2);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjAimGunAtChar(CRunningScript* script) __asm__("FUN_0010c5b8");
s32 CmdSetCharObjAimGunAtChar(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    void* target = CPedPool_GetAt(ms_pPedPool, ScriptParams[1].i);
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(46, target);
    return 0;
}
#else
s32 FUN_0010c5b8(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 2, ScriptParams);
    u8* ped = (u8*)CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i);
    void* ped2 = CPedPool_GetAt(ms_pPedPool, ScriptParams[1].i);
    *(u64*)(ped + 0x1c8) &= ~0x10000000000ULL;
    SetPedObjectiveWithTarget(ped, 46, ped2);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjSprintToCoord(CRunningScript* script) __asm__("FUN_0010c650");
s32 CmdSetCharObjSprintToCoord(CRunningScript* script) {
    CVector pos;
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    pos.x = ScriptParams[1].f;
    pos.y = ScriptParams[2].f;
    CPed* player = static_cast<CPed*>(FindPlayerPed());
    pos.z = (player->m_vecPos.z - 1.04f) + 0.1f;
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(49, pos); // OBJECTIVE_SPRINT_TO_AREA
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010c650);
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjFollowRoute(CRunningScript* script) __asm__("FUN_0010c720");
s32 CmdSetCharObjFollowRoute(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(30, static_cast<s16>(ScriptParams[1].i), static_cast<s16>(ScriptParams[2].i)); // OBJECTIVE_FOLLOW_ROUTE
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010c720);
#endif

#ifdef NON_MATCHING
s32 CmdSetCharObjRunToCoord(CRunningScript* script) __asm__("FUN_0010c7a0");
s32 CmdSetCharObjRunToCoord(CRunningScript* script) {
    CVector pos;
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    pos.x = ScriptParams[1].f;
    pos.y = ScriptParams[2].f;
    CPed* player = static_cast<CPed*>(FindPlayerPed());
    pos.z = (player->m_vecPos.z - 1.04f) + 0.1f;
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(25, pos); // OBJECTIVE_RUN_TO_AREA
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010c7a0);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_ClearCharObjective(u8* script) __asm__("FUN_0010c870");
s32 ScriptCmd_ClearCharObjective(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 1, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    ped->bScriptObjectiveCompleted = 0;
    ped->SetPedObjectiveWithTarget(32);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010c870);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_IsCharObjectiveClear(u8* script) __asm__("FUN_0010c8e0");
s32 ScriptCmd_IsCharObjectiveClear(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 1, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    u8 flag = (ped->m_prevObjective == 0 && ped->m_nPedState == 0);
    UpdateCompareFlag(script, flag);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010c8e0);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_TryPutCharInCarSeat(u8* script) __asm__("FUN_0010c9c0");
s32 ScriptCmd_TryPutCharInCarSeat(u8* script) {
    CVector seatPos;
    CVector diff;
    CRunningScript_CollectParameters(script, script + 0x10, 2, ScriptParams);
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i));
    void* veh = CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1].i);
    ScriptParams[0].i = 0;
    if (ped->m_nPedState == 0 && (ped->m_nPedFlags1 & 0x10000) == 0) {
        s32 seat = CPedAttractorManager_GetEffectForIceCreamVan(GetPedAttractorManager(), veh, &ped->m_vecPos);
        if (seat != 0) {
            FUN_004016a8(seat, veh, &seatPos);
            diff.x = ped->m_vecPos.x - seatPos.x;
            diff.y = ped->m_vecPos.y - seatPos.y;
            diff.z = ped->m_vecPos.z - seatPos.z;
            if (diff.x * diff.x + diff.y * diff.y + diff.z * diff.z < 400.0f) {
                if (CPedAttractorManager_HasEmptySlot(GetPedAttractorManager(), seat) != 0 &&
                    CPedAttractorManager_IsApproachable(seat, veh, 0, ped) != 0) {
                    if (CPedAttractorManager_RegisterPedWithAttractor(GetPedAttractorManager(), ped, seat, veh) != 0) {
                        ScriptParams[0].i = 1;
                    }
                }
            }
        }
    }
    CRunningScript_StoreParameters(script, script + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010c9c0);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharGoToCoord(u8* script) __asm__("FUN_0010cb68");
s32 ScriptCmd_SetCharGoToCoord(u8* script) {
    f32 targetPos[3];
    CRunningScript_CollectParameters(script, script + 0x10, 6, ScriptParams);
    CPed* ped = (CPed*)CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i);
    if (ped->m_nActionState != 16 && IsPedInControl(ped) != 0 && ped->m_nActionState != 17) {
        targetPos[0] = ScriptParams[1].f;
        targetPos[1] = ScriptParams[2].f;
        targetPos[2] = ScriptParams[3].f;
        if (targetPos[2] == -100.0f || targetPos[2] <= -250.0f) {
            targetPos[2] = CWorld_FindGroundZForCoord(targetPos[0], targetPos[1]);
        }
        s32 moveMode = 2;
        if (ScriptParams[5].i != 0 && ScriptParams[5].i == 1) {
            moveMode = 4;
        }
        s32 speed = ScriptParams[4].i;
        ped->ClearAll();
        SetPedPathNodeTimer(ped, 0);
        SetFollowPath(speed, ped, targetPos, moveMode, 0, 0, 999999);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010cb68);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_StopCharAction(u8* script) __asm__("FUN_0010ccc0");
s32 ScriptCmd_StopCharAction(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 1, ScriptParams);
    CPed* ped = (CPed*)CPedPool_GetAt(ms_pPedPool, ScriptParams[0].i);
    if (ped->m_nActionState == 11) {
        CPed_RestorePreviousState(ped);
        CPed_ResetPathNodes(ped);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010ccc0);
#endif

/* ================================================================
 * Zone / Building / Empire Helpers (0x0010cd28 .. 0x0010d668)
 * ================================================================ */

#ifdef NON_MATCHING
void ClearZoneStreamingFlag(void) __asm__("FUN_0010cd28");
void ClearZoneStreamingFlag(void) {
    D_004CD9F0 = 0;
}
#else
void FUN_0010cd28(void) {
    D_004CD9F0 = 0;
}
#endif
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/missionaudio", func_0010CD38);

static inline u8* GetZoneSlot(s32 idx) {
    return (u8*)D_004818F8->GetSlot<ZoneSlot>(idx);
}

#ifdef NON_MATCHING
void SetupZoneBuildings(s32 zoneIndex, ZoneBuildingPair* pairs, s32 zoneValue) __asm__("FUN_0010cd48");
void SetupZoneBuildings(s32 zoneIndex, ZoneBuildingPair* pairs, s32 zoneValue) {
    ZoneSlot* slot = D_004818F8->GetSlot<ZoneSlot>(zoneIndex);
    slot->unk44 = zoneValue;
    CStreaming_RegisterPointer(&slot->unk44, 1, 1);
    while (pairs->m_nBuildingIndex != -1) {
        s32 buildingIndex = pairs->m_nBuildingIndex;
        ZoneBuilding* building = (buildingIndex < ms_numModelInfos)
            ? (ZoneBuilding*)ms_modelInfoPtrs[buildingIndex]
            : NULL;
        ZoneBuildingData* data = pairs->m_pData;
        data->m_nZoneIndex = (u8)zoneIndex;
        building->m_bHasZoneData = 1;
        pairs++;
        building->m_pZoneData = data;
        CStreaming_RegisterPointer(&building->m_pZoneData, 1, 1);
    }
    slot->unk04 = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010cd48);
#endif

#ifdef NON_MATCHING
void ClearZoneBuildings(u32 zoneIndex) __asm__("FUN_0010ce80");
void ClearZoneBuildings(u32 zoneIndex) {
    ZoneSlot* slot = D_004818F8->GetSlot<ZoneSlot>((s32)zoneIndex);
    slot->unk04 = 0;
    for (s32 i = 0; i < 9000; i++) {
        ZoneBuilding* building = (i < ms_numModelInfos)
            ? (ZoneBuilding*)ms_modelInfoPtrs[i]
            : NULL;
        if (building != NULL && building->m_pZoneData != NULL && building->m_pZoneData->m_nZoneIndex == zoneIndex) {
            CColModel_RemoveCollisionVolumes(building);
        }
    }
    for (s32 i = 0; i < 9000; i++) {
        ZoneBuilding* building = (i < ms_numModelInfos)
            ? (ZoneBuilding*)ms_modelInfoPtrs[i]
            : NULL;
        if (building != NULL && building->m_pZoneData != NULL && building->m_pZoneData->m_nZoneIndex == zoneIndex) {
            building->m_pZoneData = (ZoneBuildingData*)&D_004CD990;
            building->m_bHasZoneData = 0;
            CStreaming_UnregisterPointer(&building->m_pZoneData, 1);
        }
    }
    if (slot->unk44 != 0) {
        FUN_00128ef8();
        CStreaming_UnregisterPointer(&slot->unk44, 1);
        HeapFree(gStreamingHeap, slot->unk44);
        slot->unk44 = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010ce80);
#endif

#ifdef NON_MATCHING
u8* GetZoneStreamRect(s32 zoneIndex) __asm__("FUN_0010d0a0");
u8* GetZoneStreamRect(s32 zoneIndex) {
    return GetZoneSlot(zoneIndex) + 8;
}
#else
u8* FUN_0010d0a0(s32 param_1) {
    return GetZoneSlot(param_1) + 8;
}
#endif
INCLUDE_ASM("asm/nonmatchings/missionaudio", func_0010D0F0);

#ifdef NON_MATCHING
void SetZoneStreamingRect(const f32* rect) __asm__("FUN_0010d100");
void SetZoneStreamingRect(const f32* rect) {
    f32* streamRect = (f32*)D_004CD980;
    D_004CD9F0 = 1;
    streamRect[0] = rect[0];
    streamRect[1] = rect[1];
    streamRect[2] = rect[2];
    streamRect[3] = rect[3];
}
#else
void FUN_0010d100(f32* param_1) {
    D_004CD9F0 = 1;
    ((f32*)D_004CD980)[0] = param_1[0];
    ((f32*)D_004CD980)[1] = param_1[1];
    ((f32*)D_004CD980)[2] = param_1[2];
    ((f32*)D_004CD980)[3] = param_1[3];
}
#endif

#ifdef NON_MATCHING
void UpdateZoneStreaming(f32* pos) __asm__("FUN_0010d138");
void UpdateZoneStreaming(f32* pos) {
    u8 found = 0;
    if (CStreaming_Call3c6778() == 0) {
        for (s32 i = 1; i < D_004818F8->m_nSize; i++) {
            ZoneSlot* slot = D_004818F8->GetSlot<ZoneSlot>(i);
            if (slot != NULL && FUN_0010d598(i) == 0) {
                SetModelIsDeletable(CStreaming_GetStreamIndexType0(i));
            }
        }
        for (s32 i = 1; i < D_004818F8->m_nSize; i++) {
            ZoneSlot* slot = D_004818F8->GetSlot<ZoneSlot>(i);
            if (slot != NULL && FUN_0010d598(i) != 0) {
                void* p = CStreaming_GetStreamIndexType0(i);
                if (CStreaming_HasModelLoaded(p) == 0) {
                    f32* rect = (f32*)GetZoneStreamRect(i);
                    f32 x = pos[0];
                    f32 y = pos[1];
                    if (rect[0] <= x && x <= rect[2] && rect[3] <= y && y <= rect[1]) {
                        found = 1;
                    }
                }
                CStreaming_RequestModelType0(i, 0x21);
            }
        }
        D_004CD9F0 = 0;
        if (found) {
            CTimer_Suspend();
            CStreaming_LoadAllRequestedModels(1);
            SetupAnyGaragesForThisIsland();
            CTimer_Resume();
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010d138);
INCLUDE_ASM("asm/nonmatchings/missionaudio", func_0010D364);
#endif

#ifdef NON_MATCHING
void ReleaseZoneStreaming(s32 arg) __asm__("FUN_0010d368");
void ReleaseZoneStreaming(s32 arg) {
    (void)arg;
    for (s32 i = 1; i < D_004818F8->m_nSize; i++) {
        ZoneSlot* slot = D_004818F8->GetSlot<ZoneSlot>(i);
        if (slot != NULL && FUN_0010d598(i) != 0) {
            CStreaming_RequestModelType0(i, 9);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010d368);
#endif

#ifdef NON_MATCHING
s32 IsPosInCurrentZone(void* pos) __asm__("FUN_0010d458");
s32 IsEntityInCurrentZone(CPed* entity) __asm__("FUN_0010d438");

s32 IsEntityInCurrentZone(CPed* entity) {
    return IsPosInCurrentZone(&entity->m_vecPos);
}
#else
s32 FUN_0010d438(s32 param_1) {
    return FUN_0010d458((void*)(param_1 + 0x30));
}
#endif

#ifdef NON_MATCHING
s32 IsPosInCurrentZone(void* pos) {
    return CTheZones_GetLevelFromPosition2D(TheZones, pos) == CGame_currLevel;
}
#else
s32 FUN_0010d458(void* param_1) {
    return CTheZones_GetLevelFromPosition2D(TheZones, param_1) == CGame_currLevel;
}
#endif

#ifdef NON_MATCHING
s32 IsZoneAudioReady(void) __asm__("FUN_0010d490");
s32 IsZoneAudioReady(void) {
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010d490);
#endif

#ifdef NON_MATCHING
void UpdateZoneAudio(void) __asm__("FUN_0010d4a0");
void UpdateZoneAudio(void) {
    for (s32 i = 1; i < D_004818F8->m_nSize; i++) {
        u8* slot = GetZoneSlot(i);
        if (slot != NULL && (CStreaming_IsModelLoadedById(i) & 0x82) == 0) {
            SetModelIsDeletable(CStreaming_GetStreamIndexType0(i));
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010d4a0);
INCLUDE_ASM("asm/nonmatchings/missionaudio", func_0010D570);
#endif

#ifdef NON_MATCHING
void SetZonePool(s32 zoneCount, CPool* zonePool) __asm__("FUN_0010d580");
void SetZonePool(s32 zoneCount, CPool* zonePool) {
    D_004818F8 = zonePool;
    D_004818FC = zoneCount;
}
#else
void FUN_0010d580(s32 param_1, CPool* param_2) {
    D_004818F8 = param_2;
    D_004818FC = param_1;
}
#endif

#ifdef NON_MATCHING
s32 IsZoneSlotActive(s32 zoneIndex) __asm__("FUN_0010d598");
s32 IsZoneSlotActive(s32 zoneIndex) {
    if (GetZoneSlot(zoneIndex) != NULL) {
        if (zoneIndex < 0x18) {
            return 1;
        }
        return zoneIndex == CGame_currLevel + 0x17;
    }
    return 0;
}
#else
s32 FUN_0010d598(s32 param_1) {
    if (GetZoneSlot(param_1) != NULL) {
        if (param_1 < 0x18) {
            return 1;
        }
        return param_1 == CGame_currLevel + 0x17;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
void ResetAudioStateOnEvent(s32 enabled, s32 eventId) __asm__("FUN_0010d618");
void ResetAudioStateOnEvent(s32 enabled, s32 eventId) {
    if (eventId == 0xffff && enabled != 0) {
        CColModel_Construct(&D_004CD990);
    }
}
#else
void FUN_0010d618(s32 param_1, s32 param_2) {
    if (param_2 == 0xffff && param_1 != 0) {
        CColModel_Construct(&D_004CD990);
    }
}
#endif

#ifdef NON_MATCHING
void TriggerAudioReset(void) __asm__("FUN_0010d648");
void TriggerAudioReset(void) {
    ResetAudioStateOnEvent(1, 0xffff);
}
#else
void FUN_0010d648(void) {
    FUN_0010d618(1, 0xffff);
}
#endif
INCLUDE_ASM("asm/nonmatchings/missionaudio", func_0010D668);

/* ================================================================
 * cMusicManager (0x0010d670 .. 0x0010ea50)
 * ================================================================ */

#ifdef NON_MATCHING
void* SfxDriverIdentity(void* driver) __asm__("FUN_0010d670");
void* SfxDriverIdentity(void* driver) {
    return driver;
}
extern "C" void* FUN_0010d670(void*);
#else
void* FUN_0010d670(void* param_1) {
    return param_1;
}
#endif

#ifdef NON_MATCHING
void SfxDriverLog(void* driver, const char* fmt, ...) __asm__("FUN_0010d678");
void SfxDriverLog(void* driver, const char* fmt, ...) {
    (void)driver;
    (void)fmt;
}
extern "C" void FUN_0010d678(void*, const char*, ...);
#else
void FUN_0010d678(void* param_1, const char* param_2, ...) {
    (void)param_1;
    (void)param_2;
}
#endif

#ifdef NON_MATCHING
void SetSfxRegisterParam(s32 regIndex, u32 value) __asm__("FUN_0010d6b0");
void SetSfxRegisterParam(s32 regIndex, u32 value) {
    FUN_0010e970(0xb0300, (regIndex << 8) | value);
}
#else
void FUN_0010d6b0(s32 param_1, u32 param_2) {
    FUN_0010e970(0xb0300, (param_1 << 8) | param_2);
}
#endif

#ifdef NON_MATCHING
s32 MapChannelToCore(s32 channel, s32* outVoice, s32* outCore) {
    if (channel >= 0x2c) {
        return 0;
    }
    if (channel < 0x18) {
        *outVoice = channel;
        *outCore = 0;
        return 1;
    }
    *outVoice = channel - 0x18;
    *outCore = 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010d6d8);
#endif

#ifdef NON_MATCHING
SfxDriverState* InitSfxDriver(SfxDriverState* driver) {
    driver->m_nUnk04 = 0x70;
    driver->m_nUnk05 = 0x50;
    driver->m_nMusicVolume = 0x7f;
    driver->m_nUnk00 = 0;
    driver->m_nMasterVolume = 0x7f;
    driver->m_nSfxVolume = 0x7f;
    driver->m_nUnk0C = 0;
    driver->m_nUnk10 = 0;
    driver->m_nUnk11 = 0;
    driver->m_nUnk12 = 0;
    return driver;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010d718);
INCLUDE_ASM("asm/nonmatchings/missionaudio", func_0010D758);
#endif

#ifdef NON_MATCHING
s32 IsMusicSampleId(SfxDriverState* driver, s32 sampleId) __asm__("FUN_0010d770");
s32 IsMusicSampleId(SfxDriverState* driver, s32 sampleId) {
    (void)driver;
    return static_cast<u32>(sampleId - 0xeb) < 4;
}
#else
s32 FUN_0010d770(void* param_1, s32 param_2) {
    (void)param_1;
    return (u32)(param_2 - 0xeb) < 4;
}
#endif
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/missionaudio", func_0010D780);

#ifdef NON_MATCHING
s32 LoadSampleBankHeader(void) {
    char buf[80];
    FormatString(buf, D_004998F0, D_00499908);
    s32 fp = CFileMgr_OpenFile(buf);
    if (fp == 0) {
        DPRINT(D_00499918, buf);
        return 0;
    }
    s32 size = FileGetSize(fp);
    gSfxSampleCount = (u32)size >> 2;
    s32 mem = OperatorNewArray(gSfxSampleCount << 2);
    D_0048190C = mem;
    if (mem == 0) {
        DPRINT(D_00499930);
        return 0;
    }
    if (FileRead(fp, mem, size) == size) {
        FileClose(fp);
        return 1;
    }
    DPRINT(D_00499960);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010d788);
#endif

#ifdef NON_MATCHING
s32 InitialiseSfxSystem(SfxDriverState* driver) {
    if (gAudioDisabled != 0) {
        return 1;
    }
    FUN_0010d678(D_004CDA20, D_00499988);
    FUN_0010d678(D_004CDA20, D_004999A8);
    driver->m_nMusicVolume = 0x7f;
    driver->m_nMasterVolume = 0x7f;
    driver->m_nSfxVolume = 0x7f;
    D_004CDB00[0] = 0;
    D_004CDB00[2] = 0x125;
    D_004CDB00[0x13] = 0x16ef;
    D_004CDB00[0x15] = 0x16f4;
    D_004CDB00[0x16] = 0x16f8;
    D_004CDB00[0x17] = 0x16fc;
    D_004CDB00[0x18] = 0x1700;
    D_004CDB00[0x19] = 0x1703;
    D_004CDB00[0x1a] = 0x1707;
    D_004CDB00[0x1b] = 0x1708;
    D_004CDB00[1] = 0x124;
    D_004CDB00[3] = 0x16bb;
    D_004CDB00[4] = 0x16c3;
    D_004CDB00[5] = 0x16c6;
    D_004CDB00[6] = 0x16c9;
    D_004CDB00[7] = 0x16cc;
    D_004CDB00[8] = 0x16cf;
    D_004CDB00[9] = 0x16d2;
    D_004CDB00[10] = 0x16d5;
    D_004CDB00[11] = 0x16d8;
    D_004CDB00[12] = 0x16db;
    D_004CDB00[13] = 0x16de;
    D_004CDB00[14] = 0x16e1;
    D_004CDB00[15] = 0x16e4;
    D_004CDB00[16] = 0x16e7;
    D_004CDB00[17] = 0x16ea;
    D_004CDB00[18] = 0x16ed;
    D_004CDB00[0x1c] = 0x1709;
    D_004CDB00[0x1d] = 0x170a;
    D_004CDB00[0x14] = 0x16f0;
    D_004CDB00[0x1e] = 0x170b;
    D_004CDB00[0x21] = 0x1711;
    D_004CDB00[0x20] = 0x1710;
    D_004CDB00[0x23] = 0x1713;
    D_004CDB00[0x1f] = 0x170f;
    D_004CDB00[0x24] = 0x1718;
    D_004CDB00[0x22] = 0x1712;
    D_004CDB00[0x25] = 0x1719;
    D_004CDB00[0x2f] = 0x1723;
    D_004CDB00[0x26] = 0x171a;
    D_004CDB00[0x30] = 0x1724;
    D_004CDB00[0x27] = 0x171b;
    D_004CDB00[0x31] = 0x1725;
    D_004CDB00[0x28] = 0x171c;
    D_004CDB00[0x32] = 0x1726;
    D_004CDB00[0x29] = 0x171d;
    D_004CDB00[0x33] = 0x1727;
    D_004CDB00[0x2a] = 0x171e;
    D_004CDB00[0x34] = 0x1728;
    D_004CDB00[0x2b] = 0x171f;
    D_004CDB00[0x35] = 0x1729;
    D_004CDB00[0x2c] = 0x1720;
    D_004CDB00[0x36] = 0x172a;
    D_004CDB00[0x2d] = 0x1721;
    D_004CDB00[0x37] = 0x172d;
    D_004CDB00[0x2e] = 0x1722;
    D_004CDB00[0x38] = 0x172e;
    D_004CDB00[0x39] = 0x1732;
    D_004CDB00[0x3a] = 0x1733;
    D_004CDB00[0x3b] = 0x1734;
    D_004CDB00[0x3c] = 0x1735;
    D_004CDB00[0x3d] = 0x1736;
    D_004CDB00[0x3e] = 0x173a;
    D_004CDB00[0x3f] = 0x173f;
    D_004CDB00[0x40] = 0x1744;
    D_004CDB00[0x43] = 0x1751;
    D_004CDB00[0x41] = 0x1749;
    D_004CDB00[0x42] = 0x174d;

    if (LoadSampleBankHeader() != 0) {
        driver->m_pSampleInfo = reinterpret_cast<SfxSampleInfo*>(
            OperatorNewArray((gSfxSampleCount + 0x1752) * sizeof(SfxSampleInfo)));
        for (s32 i = 0; i < 2; i++) {
            D_004CDC40.unk0c[i] = 0;
            D_004CDC40.unk14[i] = 0;
        }
        for (s32 i = 0; i < 0x2c; i++) {
            D_004CDC40.sampleId[i] = -1;
            D_004CDC40.unk234[i] = 0;
            D_004CDC40.unkD4[i] = -1;
            D_004CDC40.freq[i] = -1;
            D_004CDC40.pan[i] = -1;
            D_004CDC40.vol[i] = -1;
        }
        D_00481904 = 0;
        if (FUN_0010e918() >= 0) {
            if (FUN_0010e970(0xa0000, gSfxSampleCount) > 0) {
                D_004CDC40.unk08 = 0;
                for (s32 i = 0; i < 2; i++) {
                    D_004CDC40.unk00[i] = 0;
                    D_004CDC40.unk0c[i] = 0;
                    D_004CDC40.unk14[i] = 0;
                    D_004CDC40.unk1c[i] = 0;
                }
                for (s32 i = 0; i < 0x2c; i++) {
                    D_004CDC40.sampleId[i] = -1;
                    D_004CDC40.unkD4[i] = -1;
                    D_004CDC40.freq[i] = -1;
                    D_004CDC40.pan[i] = -1;
                    D_004CDC40.vol[i] = -1;
                }
                for (s32 i = 0; i < gSfxSampleCount + 0x1752; i++) {
                    SfxSampleInfo* info = &driver->m_pSampleInfo[i];
                    info->unk04 = FUN_0010e970(0xa0b00, i);
                    info->unk08 = FUN_0010e970(0xa0c00, i);
                }
                if (FUN_0010dce8() < 0) {
                    DPRINT(D_004999C0);
                } else if (FUN_0010dd50(0x80000, 0) > 0) {
                    return 1;
                } else {
                    DPRINT(D_004999D8);
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010d868);
#endif

#ifdef NON_MATCHING
s32 BindMusicRpcClient(void) __asm__("FUN_0010dce8");
s32 BindMusicRpcClient(void) {
    sceSifInitRpc(0);
    do {
        if (sceSifBindRpc(D_004CE2C0, 0x65686578, 0) < 0) {
            DPRINT(D_004999F8);
            return -1;
        }
    } while (D_004CE2E4 == 0);
    return 0;
}
#else
s32 FUN_0010dce8(void) {
    sceSifInitRpc(0);
    do {
        if (sceSifBindRpc(D_004CE2C0, 0x65686578, 0) < 0) {
            DPRINT(D_004999F8);
            return -1;
        }
    } while (D_004CE2E4 == 0);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 SendSfxRpcCommand(u32 command, s32 value) {
    D_004CE280 = value;
    sceSifCallRpc(D_004CE2C0, command, 0, &D_004CE280, 0x10, &D_004CE280, 0x40, 0, 0);
    return D_004CE280;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010dd50);
#endif

#ifdef NON_MATCHING
s8 TriggerAudioChannel(SfxDriverState* driver, u32 channelIndex) __asm__("FUN_0010de00");
s8 TriggerAudioChannel(SfxDriverState* driver, u32 channelIndex) {
    (void)driver;
    u8 idx = static_cast<u8>(channelIndex);
    if (m_CodePause != 0 || (MusicManager[0] != 0 && MusicManager[0x578] == 2 && idx >= 2)) {
        return 0;
    }
    return SendIopAudioRpcCommand(0xa0d00, (idx << 8) | 0xff);
}
#else
s8 FUN_0010de00(void* param_1, u32 param_2) {
    (void)param_1;
    u8 idx = (u8)param_2;
    if (m_CodePause != 0 || (MusicManager[0] != 0 && MusicManager[0x578] == 2 && idx >= 2)) {
        return 0;
    }
    return FUN_0010e970(0xa0d00, (idx << 8) | 0xff);
}
#endif

#ifdef NON_MATCHING
s8 QueryAudioChannelStatus(SfxDriverState* driver, u32 channelIndex) __asm__("FUN_0010de78");
s8 QueryAudioChannelStatus(SfxDriverState* driver, u32 channelIndex) {
    (void)driver;
    u8 idx = static_cast<u8>(channelIndex);
    return static_cast<s8>(SendIopAudioRpcCommand(0xb0100, (idx << 8) | 0xff));
}
#else
s8 FUN_0010de78(void* param_1, u32 param_2) {
    (void)param_1;
    return (s8)FUN_0010e970(0xb0100, ((param_2 & 0xff) << 8) | 0xff);
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
s8 StartAudioChannel(SfxDriverState* driver, s32 channelIndex) __asm__("FUN_0010deb0");
s8 StartAudioChannel(SfxDriverState* driver, s32 channelIndex) {
    (void)driver;
    if (m_CodePause != 0 || (MusicManager[0] != 0 && MusicManager[0x578] == 2)) {
        return 0;
    }
    return SendIopAudioRpcCommand(0xb0300, (channelIndex << 8) | 0xff);
}
#else
s8 FUN_0010deb0(void* param_1, s32 param_2) {
    (void)param_1;
    if (m_CodePause != 0 || (MusicManager[0] != 0 && MusicManager[0x578] == 2)) {
        return 0;
    }
    return FUN_0010e970(0xb0300, (param_2 << 8) | 0xff);
}
#endif

#ifdef NON_MATCHING
s8 StopAudioChannel(SfxDriverState* driver, s32 channelIndex) __asm__("FUN_0010df18");
s8 StopAudioChannel(SfxDriverState* driver, s32 channelIndex) {
    (void)driver;
    return static_cast<s8>(SendIopAudioRpcCommand(0xb0200, (channelIndex << 8) | 0xff));
}
#else
s8 FUN_0010df18(void* param_1, s32 param_2) {
    (void)param_1;
    return (s8)FUN_0010e970(0xb0200, (param_2 << 8) | 0xff);
}
#endif

#ifdef NON_MATCHING
s32 GetSampleInfoUnk08(SfxDriverState* driver, s32 sampleIndex) __asm__("FUN_0010df48");
s32 GetSampleInfoUnk08(SfxDriverState* driver, s32 sampleIndex) {
    if (driver->m_pSampleInfo == NULL) {
        return 0;
    }
    return driver->m_pSampleInfo[sampleIndex].unk08;
}
#else
s32 FUN_0010df48(u8* param_1, s32 param_2) {
    s32 base = *(s32*)(param_1 + 0x14);
    if (base == 0) {
        return 0;
    }
    return *(s32*)(base + param_2 * 0xc + 8);
}
#endif

#ifdef NON_MATCHING
s32 GetSampleInfoUnk04(SfxDriverState* driver, s32 sampleIndex) __asm__("FUN_0010df70");
s32 GetSampleInfoUnk04(SfxDriverState* driver, s32 sampleIndex) {
    if (driver->m_pSampleInfo == NULL) {
        return 0;
    }
    return driver->m_pSampleInfo[sampleIndex].unk04;
}
#else
s32 FUN_0010df70(u8* param_1, s32 param_2) {
    s32 base = *(s32*)(param_1 + 0x14);
    if (base == 0) {
        return 0;
    }
    return *(s32*)(base + param_2 * 0xc + 4);
}
#endif

#ifdef NON_MATCHING
void SetChannelVolume(SfxDriverState* driver, s32 channel, u32 volume, s32 useAltVolume) {
    u32 driverVolume = (useAltVolume != 0) ? driver->m_nUnk05 : driver->m_nUnk04;
    if (volume > 0x7f) {
        volume = 0x7f;
    }
    if ((u32)(channel - 0x26) < 5) {
        if (D_006F4FD4 == 0) {
            D_004CDC40.vol[channel] = (s32)(volume * driverVolume) / 0x7f;
            return;
        }
        D_004CDC40.vol[channel] = (s32)(volume * driverVolume * driver->m_nMasterVolume) / 0x5358;
        D_004CDC40.pan[channel] = 0x40;
        return;
    }
    if (D_004CDC40.unkD4[channel] == 3) {
        D_004CDC40.vol[channel] = (s32)(volume * driverVolume) / 0xa8;
        return;
    }
    if (D_004CDC40.unk184[channel] == 0) {
        D_004CDC40.vol[channel] = (s32)((f32)(volume * driverVolume * driver->m_nMasterVolume) * D_00481918 * (1.0f / 21336.0f));
        return;
    }
    D_004CDC40.vol[channel] = (s32)(volume * driverVolume * driver->m_nMasterVolume) / 0x5358;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010df98);
#endif

#ifdef NON_MATCHING
void SetChannelPan(SfxDriverState* driver, s32 channel, u32 pan) {
    (void)driver;
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    if (FUN_002af450(gpMenuPrefs) != 0) {
        pan = 0x3f;
    }
    if (pan > 0x7e) {
        pan = 0x7f;
    }
    D_004CDC40.pan[channel] = (s32)pan;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010e128);
#endif

#ifdef NON_MATCHING
void SetChannelFrequency(SfxDriverState* driver, s32 channel, u32 frequency) __asm__("FUN_0010e1a0");
void SetChannelFrequency(SfxDriverState* driver, s32 channel, u32 frequency) {
    (void)driver;
    if (frequency > 44000) {
        frequency = 44000;
    }
    D_004CDC40.freq[channel] = static_cast<s32>(frequency);
}
#else
void FUN_0010e1a0(void* param_1, s32 param_2, u32 param_3) {
    (void)param_1;
    if (param_3 > 44000) {
        param_3 = 44000;
    }
    D_004CDC40.freq[param_2] = (s32)param_3;
}
#endif

#ifdef NON_MATCHING
u8 QuerySfxChannel(void* self, u32 channel) __asm__("FUN_0010e1c8");
u8 QuerySfxChannel(void* self, u32 channel) {
    (void)self;
    return static_cast<u8>(FUN_0010e970(channel | 0xA0A00, 0));
}
#else
u8 FUN_0010e1c8(void* param_1, u32 param_2) {
    (void)param_1;
    return (u8)FUN_0010e970(param_2 | 0xa0a00, 0);
}
#endif

#ifdef NON_MATCHING
void SetSfxChannelFlag0C(void* self, s32 channel) __asm__("FUN_0010e1f8");
void SetSfxChannelFlag0C(void* self, s32 channel) {
    (void)self;
    s32 bit;
    s32 word = 0;
    if (MapChannelToCore(channel, &bit, &word) != 0) {
        D_004CDC40.unk0c[word] |= (1u << bit);
    }
}
#else
void FUN_0010e1f8(void* param_1, s32 param_2) {
    (void)param_1;
    s32 bit;
    s32 word = 0;
    if (MapChannelToCore(param_2, &bit, &word) != 0) {
        D_004CDC40.unk0c[word] |= (1 << bit);
    }
}
#endif

#ifdef NON_MATCHING
void SetSfxChannelFlag14(void* self, s32 channel) __asm__("FUN_0010e258");
void SetSfxChannelFlag14(void* self, s32 channel) {
    (void)self;
    s32 bit;
    s32 word = 0;
    if (MapChannelToCore(channel, &bit, &word) != 0) {
        D_004CDC40.unk14[word] |= (1u << bit);
    }
}
#else
void FUN_0010e258(void* param_1, s32 param_2) {
    (void)param_1;
    s32 bit;
    s32 word = 0;
    if (MapChannelToCore(param_2, &bit, &word) != 0) {
        D_004CDC40.unk14[word] |= (1 << bit);
    }
}
#endif

#ifdef NON_MATCHING
void SetAudioFlag4(u8* audioState, u8 value) __asm__("FUN_0010e2b8");
void SetAudioFlag4(u8* audioState, u8 value) {
    audioState[4] = value;
}
#else
void FUN_0010e2b8(u8* param_1, u8 param_2) {
    param_1[4] = param_2;
}
#endif

#ifdef NON_MATCHING
void SetAudioFlag5(u8* audioState, u8 value) __asm__("FUN_0010e2c0");
void SetAudioFlag5(u8* audioState, u8 value) {
    audioState[5] = value;
}
#else
void FUN_0010e2c0(u8* param_1, u8 param_2) {
    param_1[5] = param_2;
}
#endif

#ifdef NON_MATCHING
void SetAudioFlag6(u8* audioState, u8 value) __asm__("FUN_0010e2c8");
void SetAudioFlag6(u8* audioState, u8 value) {
    audioState[6] = value;
}
#else
void FUN_0010e2c8(u8* param_1, u8 param_2) {
    param_1[6] = param_2;
}
#endif

#ifdef NON_MATCHING
void SetMasterVolume(u8* audioState, u8 volume) __asm__("FUN_0010e2d0");
void SetMasterVolume(u8* audioState, u8 volume) {
    audioState[7] = volume;
}
#else
void FUN_0010e2d0(u8* param_1, u8 param_2) {
    param_1[7] = param_2;
}
#endif

#ifdef NON_MATCHING
u8 GetEffectiveMasterVolume(u8* audioState) __asm__("FUN_0010e2d8");
u8 GetEffectiveMasterVolume(u8* audioState) {
    if (CMenuManager_GetIsMenuActive(CMenuManager_GetInstance()) != 0) {
        return 0x7f;
    }
    if (audioState[8] < 0x7f) {
        return audioState[8];
    }
    return audioState[7];
}
#else
u8 FUN_0010e2d8(u8* param_1) {
    if (CMenuManager_GetIsMenuActive(CMenuManager_GetInstance()) != 0) {
        return 0x7f;
    }
    if (param_1[8] < 0x7f) {
        return param_1[8];
    }
    return param_1[7];
}
#endif

#ifdef NON_MATCHING
void SetFadeVolume(u8* audioState, u8 volume) __asm__("FUN_0010e320");
void SetFadeVolume(u8* audioState, u8 volume) {
    audioState[8] = volume;
}
#else
void FUN_0010e320(u8* param_1, u8 param_2) {
    param_1[8] = param_2;
}
#endif

#ifdef NON_MATCHING
void SetSfxChannelParams(void* audioState, s32 channel, s32 sampleId, u32 flags, s32 unk234, s32 unk184) __asm__("FUN_0010e328");
void SetSfxChannelParams(void* audioState, s32 channel, s32 sampleId, u32 flags, s32 unk234, s32 unk184) {
    (void)audioState;
    D_004CDC40.sampleId[channel] = sampleId;
    D_004CDC40.unkD4[channel] = flags & 0xff;
    D_004CDC40.unk184[channel] = unk184;
    D_004CDC40.unk234[channel] = unk234;
}
#else
void FUN_0010e328(void* param_1, s32 param_2, s32 param_3, u32 param_4, s32 param_5, s32 param_6) {
    (void)param_1;
    D_004CDC40.sampleId[param_2] = param_3;
    D_004CDC40.unkD4[param_2] = param_4 & 0xff;
    D_004CDC40.unk184[param_2] = param_6;
    D_004CDC40.unk234[param_2] = param_5;
}
#endif

struct MissionAudioState {
    u8 pad00[0x04];         // 0x00
    u8 m_nMusicVolume;      // 0x04
    u8 m_nSfxVolume;        // 0x05
    u8 pad06;               // 0x06
    u8 m_nMasterVolume;     // 0x07
    u8 m_nFadeVolume;       // 0x08
    u8 pad09[0x03];         // 0x09
    s32 m_nLastActiveTime;  // 0x0C
    u8 m_nStreamVolume;     // 0x10
    u8 m_nStreamPan;        // 0x11
    u8 m_bUseMusicVolume;   // 0x12
};

#ifdef NON_MATCHING
s32 StartMissionAudioSlot(void* audioState, u8 slot, s32 sampleId) __asm__("FUN_0010e360");
s32 StartMissionAudioSlot(void* audioState, u8 slot, s32 sampleId) {
    (void)audioState;
    if (slot < 8) {
        D_00481908 = 300;
        FUN_0010d6b0(sampleId, slot);
        return 1;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010e360);
#endif

#ifdef NON_MATCHING
s32 QueueMissionAudioSlot(void* audioState, u8 slot, s32 sampleId) __asm__("FUN_0010e3a8");
s32 QueueMissionAudioSlot(void* audioState, u8 slot, s32 sampleId) {
    (void)audioState;
    if (slot < 8) {
        return FUN_0010e418(sampleId, slot);
    }
    return 0;
}
#else
s32 FUN_0010e3a8(void* param_1, u8 param_2, s32 param_3) {
    (void)param_1;
    if (param_2 < 8) {
        return FUN_0010e418(param_3, param_2);
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
void MissionAudioNoOp(void) __asm__("FUN_0010e3e0");
void MissionAudioNoOp(void) {
}
#else
void FUN_0010e3e0(void) {
}
#endif

#ifdef NON_MATCHING
void ResetIopAudio(void) __asm__("FUN_0010e3e8");
void ResetIopAudio(void) {
    SendIopAudioRpcCommand(0xa0200, 0);
}
#else
void FUN_0010e3e8(void) {
    FUN_0010e970(0xa0200, 0);
}
#endif

#ifdef NON_MATCHING
void MissionAudioStub(void) __asm__("FUN_0010e410");
void MissionAudioStub(void) {
}
#else
void FUN_0010e410(void) {
}
#endif

#ifdef NON_MATCHING
s8 SetIopAudioChannelParam(s32 channel, u32 value) __asm__("FUN_0010e418");
s8 SetIopAudioChannelParam(s32 channel, u32 value) {
    return static_cast<s8>(SendIopAudioRpcCommand(0xb0200, (channel << 8) | value));
}
#else
s8 FUN_0010e418(s32 param_1, u32 param_2) {
    return (s8)FUN_0010e970(0xb0200, (param_1 << 8) | param_2);
}
#endif

#ifdef NON_MATCHING
void ServiceMissionAudio(MissionAudioState* state) __asm__("FUN_0010e448");
void ServiceMissionAudio(MissionAudioState* state) {
    if (gAudioDisabled != 0) {
        return;
    }
    u8 fadeVolume = state->m_nFadeVolume;
    u32 newFadeVolume = fadeVolume;
    if (fadeVolume < 0x7f) {
        newFadeVolume = fadeVolume + 4;
        if (newFadeVolume > 0x7f) {
            newFadeVolume = 0x7f;
        }
    }
    FUN_0010e320(reinterpret_cast<u8*>(state), newFadeVolume & 0xff);

    u8 active = 0;
    for (u32 i = 0; i < 5; i++) {
        if (FUN_001c71b0(&AudioManager, i) != 0 && FUN_001c7138(&AudioManager, i) != 0) {
            active = 1;
            break;
        }
    }

    if (active) {
        state->m_nLastActiveTime = m_snTimeInMilliseconds;
        f32 volumeScale = D_00481918 - D_004CDA24;
        if (volumeScale < D_00481914) {
            volumeScale = D_00481914;
        }
        D_00481918 = volumeScale;
    } else {
        f32 volumeScale = D_00481918 + D_004CDA28;
        if (volumeScale > 1.0f) {
            volumeScale = 1.0f;
        }
        D_00481918 = volumeScale;
    }

    sceSifCallRpc(D_004D3D40, 0xb0000, 0, &D_004CDC40, 0x5a4, &D_004CE300, 0x5a4, 0, 0);
    D_004CDC40.unk08 = 0;
    for (s32 i = 0; i < 2; i++) {
        D_004CDC40.unk0c[i] = 0;
        D_004CDC40.unk14[i] = 0;
    }
    for (s32 i = 0; i < 0x2c; i++) {
        D_004CDC40.sampleId[i] = -1;
        D_004CDC40.unkD4[i] = -1;
        D_004CDC40.freq[i] = -1;
        D_004CDC40.pan[i] = -1;
        D_004CDC40.vol[i] = -1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010e448);
#endif

#ifdef NON_MATCHING
void PlayMissionAudioTrack(MissionAudioState* state, u32 trackId) __asm__("FUN_0010e618");
void PlayMissionAudioTrack(MissionAudioState* state, u32 trackId) {
    (void)state;
    FUN_0010dd50((trackId & 0xff) | 0x90200, 0);
}
#else
void FUN_0010e618(void* param_1, u32 param_2) {
    (void)param_1;
    FUN_0010dd50((param_2 & 0xff) | 0x90200, 0);
}
#endif

#ifdef NON_MATCHING
void StopMissionAudioTrack(void) __asm__("FUN_0010e648");
void StopMissionAudioTrack(void) {
    FUN_0010dd50(0x90300, 0);
}
#else
void FUN_0010e648(void) {
    FUN_0010dd50(0x90300, 0);
}
#endif
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/missionaudio", func_0010E670);

#ifdef NON_MATCHING
s32 StartMissionAudioStreamAtOffset(MissionAudioState* state, u32 trackId, s32 offsetMs) __asm__("FUN_0010e678");
s32 StartMissionAudioStreamAtOffset(MissionAudioState* state, u32 trackId, s32 offsetMs) {
    (void)state;
    return FUN_0010dd50((trackId & 0xff) | 0x80200, (u32)(offsetMs * 7) >> 8) == 1;
}
#else
s32 FUN_0010e678(void* param_1, u32 param_2, s32 param_3) {
    (void)param_1;
    return FUN_0010dd50((param_2 & 0xff) | 0x80200, (u32)(param_3 * 7) >> 8) == 1;
}
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
void StopMissionAudioStreamIfPlaying(void) __asm__("FUN_0010e6b8");
void StopMissionAudioStreamIfPlaying(void) {
    if (FUN_0010dd50(0x80e00, 0) != 0) {
        FUN_0010dd50(0x80700, 0);
    }
}
#else
void FUN_0010e6b8(void) {
    if (FUN_0010dd50(0x80e00, 0) != 0) {
        FUN_0010dd50(0x80700, 0);
    }
}
#endif

#ifdef NON_MATCHING
s32 GetMissionAudioStreamPositionMs(void) __asm__("FUN_0010e6f0");
s32 GetMissionAudioStreamPositionMs(void) {
    s32 streamPos = FUN_0010dd50(0x90100, 0);
    if (MusicMgr_StartGame(MusicManager, 0x17) != 0) {
        if (streamPos != D_0048191C) {
            D_00481920 = m_snTimeInMilliseconds;
            D_0048191C = streamPos;
        }
        streamPos += m_snTimeInMilliseconds - D_00481920;
    }
    return (streamPos << 8) / 7;
}
#else
s32 FUN_0010e6f0(void) {
    s32 pos = FUN_0010dd50(0x90100, 0);
    if (MusicMgr_StartGame(MusicManager, 0x17) != 0) {
        if (pos != D_0048191C) {
            D_00481920 = m_snTimeInMilliseconds;
            D_0048191C = pos;
        }
        pos += m_snTimeInMilliseconds - D_00481920;
    }
    return (pos << 8) / 7;
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
void SetMissionAudioStreamVolume(MissionAudioState* state, u8 volume, u8 pan, s32 unused, u8 useMusicVolume, u8 isSecondary) __asm__("FUN_0010e780");
void SetMissionAudioStreamVolume(MissionAudioState* state, u8 volume, u8 pan, s32 unused, u8 useMusicVolume, u8 isSecondary) {
    (void)unused;
    state->m_nStreamVolume = volume;
    state->m_nStreamPan = pan;
    state->m_bUseMusicVolume = useMusicVolume;

    u32 vol = volume;
    u32 left;
    u32 right;
    if (pan < 0x40) {
        right = (pan * 2 * vol) / 0x7f;
        left = vol;
    } else {
        left = (s32)((0x7f - pan) * vol) >> 6;
        right = vol;
    }

    u8 categoryVolume = (useMusicVolume == 0) ? state->m_nSfxVolume : state->m_nMusicVolume;
    u32 masterVolume = state->m_nMasterVolume;
    u32 leftOut = ((left * categoryVolume * masterVolume) / 0x3f01) << 8;
    u32 rightOut = ((right * categoryVolume * masterVolume) / 0x3f01) << 8;
    if (leftOut > 0x3fff) {
        leftOut = 0x3fff;
    }
    if (rightOut > 0x3fff) {
        rightOut = 0x3fff;
    }
    u32 packedVolume = (leftOut << 16) | rightOut;
    if (isSecondary != 0) {
        FUN_0010dd50(0xc00, packedVolume);
    } else {
        FUN_0010dd50(0xb00, packedVolume);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010e780);
#endif

#ifdef NON_MATCHING
s32 GetMissionAudioStreamLengthMs(MissionAudioState* state, u8 trackId) __asm__("FUN_0010e880");
s32 GetMissionAudioStreamLengthMs(MissionAudioState* state, u8 trackId) {
    (void)state;
    s32 length = FUN_0010dd50(0x90000, trackId);
    if (length == -1) {
        return 0;
    }
    return (length << 8) / 7;
}
#else
s32 FUN_0010e880(void* param_1, u8 param_2) {
    (void)param_1;
    s32 res = FUN_0010dd50(0x90000, param_2);
    if (res == -1) {
        return 0;
    }
    return (res << 8) / 7;
}
#endif

#ifdef NON_MATCHING
s32 QuerySfxRpcStatus(void) {
    return SendSfxRpcCommand(0x80e00, 0) != 0;
}
#else
s32 FUN_0010e8d0(void) {
    return FUN_0010dd50(0x80e00, 0) != 0;
}
#endif

#ifdef NON_MATCHING
void SetSfxRpcParam(void* unused, s32 value) {
    (void)unused;
    SendSfxRpcCommand(0x90400, value);
}
#else
void FUN_0010e8f8(void* param_1, s32 param_2) {
    (void)param_1;
    FUN_0010dd50(0x90400, param_2);
}
#endif

#ifdef NON_MATCHING
s32 BindIopAudioRpc(void) {
    sceSifInitRpc(0);
    do {
        if (sceSifBindRpc(D_004D3D40, 0x65686579, 0) < 0) {
            return -1;
        }
    } while (D_004D3D64 == 0);
    return 0;
}
#else
s32 FUN_0010e918(void) {
    sceSifInitRpc(0);
    do {
        if (sceSifBindRpc(D_004D3D40, 0x65686579, 0) < 0) {
            return -1;
        }
    } while (D_004D3D64 == 0);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 SendIopAudioRpcCommand(u32 command, s32 value) {
    D_004CE300 = value;
    sceSifCallRpc(D_004D3D40, command, 0, &D_004CE300, 0x10, &D_004CE300, 0x40, 0, 0);
    return D_004CE300;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010e970);
#endif

#ifdef NON_MATCHING
void InitSfxDriverOnEvent(s32 enabled, s32 eventId) __asm__("FUN_0010e9c8");
void InitSfxDriverOnEvent(s32 enabled, s32 eventId) {
    if (eventId == 0xffff && enabled != 0) {
        InitSfxDriver(reinterpret_cast<SfxDriverState*>(SampleManager));
        SfxDriverIdentity(D_004CDA20);
        D_004CDA24 = (1.0f - D_00481914) * (1.0f / 3.0f);
        D_004CDA28 = (1.0f - D_00481914) * (1.0f / 12.0f);
    }
}
#else
void FUN_0010e9c8(s32 param_1, s32 param_2) {
    if (param_2 == 0xffff && param_1 != 0) {
        InitSfxDriver(reinterpret_cast<SfxDriverState*>(SampleManager));
        ((void* (*)(void*, s32, s32))FUN_0010d670)(D_004CDA20, 0x4000, 0x20);
        D_004CDA24 = (1.0f - D_00481914) * (1.0f / 3.0f);
        D_004CDA28 = (1.0f - D_00481914) * (1.0f / 12.0f);
    }
}
#endif

#ifdef NON_MATCHING
void TriggerSfxDriverInit(void) __asm__("FUN_0010ea50");
void TriggerSfxDriverInit(void) {
    InitSfxDriverOnEvent(1, 0xffff);
}
#else
void FUN_0010ea50(void) {
    FUN_0010e9c8(1, 0xffff);
}
#endif

/* ================================================================
 * Stock Lua 5.0 lbaselib.c (0x0010ea70 .. 0x00110498) - skipped per AGENTS.md
 * ================================================================ */

#ifdef NON_MATCHING
static s32 luaB_print(void* L) __asm__("FUN_0010ea70");
static s32 luaB_print(void* L) {
    s32 n = lua_gettop(L);
    lua_pushstring(L, D_00499A30);
    lua_gettable(L, -0x2711);
    for (s32 i = 1; i <= n; i++) {
        lua_pushvalue(L, -1);
        lua_pushvalue(L, i);
        lua_call(L, 1, 1);
        const char* s = lua_tostring(L, -1);
        if (s == NULL)
            return luaL_error(L, D_00499A40);
        if (i > 1)
            FUN_0045e3e0(D_00499A70, D_0048D36C[2]);
        FUN_0045e3e0(s, D_0048D36C[2]);
        lua_settop(L, -2);
    }
    FUN_0045e3e0(D_00499A78, D_0048D36C[2]);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010ea70);
#endif
#ifdef NON_MATCHING
static s32 luaB_tonumber(void* L) __asm__("FUN_0010ebb8");
static s32 luaB_tonumber(void* L) {
    s32 base = static_cast<s32>(luaL_optnumber(L, 2, 10.0f));
    if (base == 10) {
        FUN_0019a1c8(L, 1);
        if (lua_isnumber(L, 1) != 0) {
            lua_pushnumber(L, lua_tonumber(L, 1));
            return 1;
        }
    } else {
        const char* s1 = luaL_checklstring(L, 1, NULL);
        char* s2;
        if (base < 2 || base > 36)
            luaL_argerror(L, 2, D_00499A80);
        u64 n = FUN_00461aa8(s1, &s2, base);
        if (s1 != s2) {
            while (gCharTypeTable[static_cast<u8>(*s2)] & 8)
                s2++;
            if (*s2 == '\0') {
                f32 value;
                if (static_cast<s64>(n) < 0) {
                    value = S64ToFloat(static_cast<s64>((n >> 1) | (n & 1)));
                    value += value;
                } else {
                    value = S64ToFloat(static_cast<s64>(n));
                }
                lua_pushnumber(L, value);
                return 1;
            }
        }
    }
    lua_pushnil(L);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010ebb8);
#endif
#ifdef NON_MATCHING
void luaB_error(void* L) __asm__("FUN_0010ed30");
void luaB_error(void* L) {
    s32 level = (s32)luaL_optnumber(L, 2, 1.0f);
    FUN_0019a1c8(L, 1);
    if (FUN_00109a78(L, 1) == 0 || level == 0) {
        lua_pushvalue(L, 1);
    } else {
        luaL_where(L, level);
        lua_pushvalue(L, 1);
        lua_concat(L, 2);
    }
    FUN_0010a848(L);
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010ed30);
#endif
#ifdef NON_MATCHING
s32 luaB_getmetatable(void* L) __asm__("FUN_0010edd8");
s32 luaB_getmetatable(void* L) {
    FUN_0019a1c8(L, 1);
    if (lua_getmetatable(L, 1) != 0)
        luaL_getmetafield(L, 1, D_00499A98);
    else
        lua_pushnil(L);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010edd8);
#endif
#ifdef NON_MATCHING
s32 luaB_setmetatable(void* L) __asm__("FUN_0010ee38");
s32 luaB_setmetatable(void* L) {
    u32 type = lua_type(L, 2);
    luaL_checktype(L, 1, 5);
    if (type != 0 && type != 5)
        luaL_argerror(L, 2, D_00499AA8);
    if (luaL_getmetafield(L, 1, D_00499A98) != 0)
        luaL_error(L, D_00499AC0);
    lua_settop(L, 2);
    lua_setmetatable(L, 1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010ee38);
#endif
#ifdef NON_MATCHING
// getfunc
void LuaGetFunc(void* L) __asm__("FUN_0010eee0");
void LuaGetFunc(void* L) {
    if (lua_type(L, 1) == 6) {
        lua_pushvalue(L, 1);
    } else {
        u8 debugInfo[96];
        s32 level = (s32)luaL_optnumber(L, 1, 1.0f);
        if (level < 0)
            luaL_argerror(L, 1, D_00499AE8);
        if (FUN_002dc048(L, level, debugInfo) == 0)
            luaL_argerror(L, 1, D_00499B08);
        FUN_002dc5d0(L, D_00499B18, debugInfo);
        if (lua_type(L, -1) == 0)
            luaL_error(L, D_00499B20, level);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010eee0);
#endif
#ifdef NON_MATCHING
s32 LuaGetFuncEnv(void* L) __asm__("FUN_0010efc8");
s32 LuaGetFuncEnv(void* L) {
    FUN_0010a398(L, -1);
    lua_pushlstring(L, D_00499B58, 6);
    lua_rawget(L, -2);
    return lua_type(L, -1) != 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010efc8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 luaB_getfenv(void* L) __asm__("FUN_0010f020");
s32 luaB_getfenv(void* L) {
    LuaGetFunc(L);
    if (LuaGetFuncEnv(L) == 0)
        lua_settop(L, -2);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f020);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 luaB_setfenv(void* L) __asm__("FUN_0010f068");
s32 luaB_setfenv(void* L) {
    luaL_checktype(L, 2, 5);
    LuaGetFunc(L);
    if (LuaGetFuncEnv(L) != 0) {
        luaL_error(L, D_00499B60);
    } else {
        lua_settop(L, -3);
    }
    lua_pushvalue(L, 2);
    if (lua_isnumber(L, 1) != 0 && lua_tonumber(L, 1) == 0.0f) {
        FUN_001098d8(L, -0x2711);
    } else if (FUN_0010a5a8(L, -2) == 0) {
        luaL_error(L, D_00499B90);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f068);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 luaB_rawequal(void* L) __asm__("FUN_0010f148");
s32 luaB_rawequal(void* L) {
    FUN_0019a1c8(L, 1);
    FUN_0019a1c8(L, 2);
    lua_pushboolean(L, FUN_00109aa8(L, 1, 2));
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f148);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 luaB_rawget(void* L) __asm__("FUN_0010f1a0");
s32 luaB_rawget(void* L) {
    luaL_checktype(L, 1, 5);
    FUN_0019a1c8(L, 2);
    lua_rawget(L, 1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f1a0);
#endif
#ifdef NON_MATCHING
s32 luaB_rawset(void* L) __asm__("FUN_0010f1e8");
s32 luaB_rawset(void* L) {
    luaL_checktype(L, 1, 5);
    FUN_0019a1c8(L, 2);
    FUN_0019a1c8(L, 3);
    lua_rawset(L, 1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f1e8);
#endif
#ifdef NON_MATCHING
s32 luaB_gcinfo(void* L) __asm__("FUN_0010f240");
s32 luaB_gcinfo(void* L) {
    lua_pushnumber(L, (f32)FUN_0010a7d0(L));
    lua_pushnumber(L, (f32)FUN_0010a7b8(L));
    return 2;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f240);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 luaB_collectgarbage(void* L) __asm__("FUN_0010f298");
s32 luaB_collectgarbage(void* L) {
    FUN_0010a7e8(L, (s32)luaL_optnumber(L, 1, 0.0f));
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f298);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 luaB_type(void* L) __asm__("FUN_0010f2d8");
s32 luaB_type(void* L) {
    FUN_0019a1c8(L, 1);
    lua_pushstring(L, FUN_001099a0(L, lua_type(L, 1)));
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f2d8);
#endif
#ifdef NON_MATCHING
s32 luaB_next(void* L) __asm__("FUN_0010f328");
s32 luaB_next(void* L) {
    luaL_checktype(L, 1, 5);
    lua_settop(L, 2);
    s32 result = 2;
    if (FUN_0010a868(L, 1) == 0) {
        lua_pushnil(L);
        result = 1;
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f328);
#endif
#ifdef NON_MATCHING
s32 luaB_pairs(void* L) __asm__("FUN_0010f380");
s32 luaB_pairs(void* L) {
    luaL_checktype(L, 1, 5);
    lua_pushlstring(L, D_00499BC8, 4);
    lua_rawget(L, -0x2711);
    lua_pushvalue(L, 1);
    lua_pushnil(L);
    return 3;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f380);
#endif
#ifdef NON_MATCHING
// luaB_ipairs
s32 luaB_ipairs(void* L) __asm__("FUN_0010f3e8");
s32 luaB_ipairs(void* L) {
    f32 i = lua_tonumber(L, 2);
    luaL_checktype(L, 1, 5);
    if (i == 0.0f && lua_type(L, 2) == -1) {
        lua_pushlstring(L, D_00499BD0, 6);
        lua_rawget(L, -0x2711);
        lua_pushvalue(L, 1);
        lua_pushnumber(L, 0.0f);
        return 3;
    }
    i += 1.0f;
    lua_pushnumber(L, i);
    lua_rawgeti(L, 1, (s32)i);
    return (lua_type(L, -1) == 0) ? 0 : 2;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f3e8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 load_aux(void* L, s32 status) __asm__("FUN_0010f4e0");
s32 load_aux(void* L, s32 status) {
    if (status == 0)
        return 1;
    lua_pushnil(L);
    lua_insert(L, -2);
    return 2;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f4e0);
#endif
#ifdef NON_MATCHING
// luaB_loadstring
s32 luaB_loadstring(void* L) __asm__("FUN_0010f528");
s32 luaB_loadstring(void* L) {
    u32 len;
    const char* s = luaL_checklstring(L, 1, &len);
    const char* chunkname = luaL_optlstring(L, 2, s, NULL);
    return load_aux(L, luaL_loadbuffer(L, s, len, chunkname));
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f528);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 FUN_0010f598(void* L) {
    const char* fname = luaL_optlstring(L, 1, NULL, NULL);
    return load_aux(L, luaL_loadfile(L, fname));
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f598);
#endif
#ifdef NON_MATCHING
// luaB_dofile
s32 luaB_dofile(void* L) __asm__("FUN_0010f5e0");
s32 luaB_dofile(void* L) {
    const char* fname = luaL_optlstring(L, 1, NULL, NULL);
    s32 nargs = lua_gettop(L);
    s32 status = luaL_loadfile(L, fname);
    if (status != 0)
        FUN_0010a848(L);
    lua_call(L, 0, -1);
    return lua_gettop(L) - nargs;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f5e0);
#endif
#ifdef NON_MATCHING
// luaB_assert
s32 luaB_assert(void* L) __asm__("FUN_0010f668");
s32 luaB_assert(void* L) {
    FUN_0019a1c8(L, 1);
    if (lua_toboolean(L, 1) == 0) {
        const char* msg = luaL_optlstring(L, 2, D_00499BE0, NULL);
        return luaL_error(L, D_00499BD8, msg);
    }
    lua_settop(L, 1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f668);
#endif
#ifdef NON_MATCHING
// luaB_unpack
s32 luaB_unpack(void* L) __asm__("FUN_0010f6e8");
s32 luaB_unpack(void* L) {
    luaL_checktype(L, 1, 5);
    s32 n = luaL_getn(L, 1);
    luaL_checkstack(L, n, D_00499BF8);
    for (s32 i = 1; i <= n; i++)
        lua_rawgeti(L, 1, i);
    return n;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f6e8);
#endif
#ifdef NON_MATCHING
s32 luaB_pcall(void* L) __asm__("FUN_0010f778");
s32 luaB_pcall(void* L) {
    FUN_0019a1c8(L, 1);
    s32 nargs = lua_gettop(L);
    s32 status = FUN_0010a668(L, nargs - 1, -1, 0);
    lua_pushboolean(L, status == 0);
    lua_insert(L, 1);
    return lua_gettop(L);
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f778);
#endif
#ifdef NON_MATCHING
s32 luaB_xpcall(void* L) __asm__("FUN_0010f7e0");
s32 luaB_xpcall(void* L) {
    FUN_0019a1c8(L, 2);
    lua_settop(L, 2);
    lua_insert(L, 1);
    s32 status = FUN_0010a668(L, 0, -1, 1);
    lua_pushboolean(L, status == 0);
    FUN_001098d8(L, 1);
    return lua_gettop(L);
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f7e0);
#endif
#ifdef NON_MATCHING
s32 luaB_tostring(void* L) __asm__("FUN_0010f858");
s32 luaB_tostring(void* L) {
    char buf[128];
    const char* str = buf;

    FUN_0019a1c8(L, 1);
    if (luaL_callmeta(L, 1, D_00499C10) != 0) {
        return 1;
    }

    switch (lua_type(L, 1)) {
    case 0:
        lua_pushlstring(L, D_00499C70, 3);
        return 1;
    case 1:
        str = (lua_toboolean(L, 1) != 0) ? D_00499C20 : D_00499C28;
        break;
    case 2:
    case 7:
        FormatString(buf, D_00499C50, lua_touserdata(L, 1));
        break;
    case 3:
        str = lua_tostring(L, 1);
        break;
    case 4:
        lua_pushvalue(L, 1);
        return 1;
    case 5:
        FormatString(buf, D_00499C30, FUN_00109de0(L, 1));
        break;
    case 6:
        FormatString(buf, D_00499C40, FUN_00109de0(L, 1));
        break;
    case 8:
        FormatString(buf, D_00499C60, FUN_00109da0(L, 1));
        break;
    default:
        break;
    }

    lua_pushstring(L, str);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f858);
#endif
#ifdef NON_MATCHING
// luaB_newproxy
s32 luaB_newproxy(void* L) __asm__("FUN_0010f9e0");
s32 luaB_newproxy(void* L) {
    lua_settop(L, 1);
    lua_newuserdata(L, 0);
    if (lua_toboolean(L, 1) == 0)
        return 1;
    if (lua_type(L, 1) == 1) {
        lua_newtable(L);
        lua_pushvalue(L, -1);
        lua_pushboolean(L, 1);
        lua_rawset(L, -0x2712);
    } else {
        s32 validproxy = 0;
        if (lua_getmetatable(L, 1) != 0) {
            lua_rawget(L, -0x2712);
            validproxy = lua_toboolean(L, -1);
            lua_settop(L, -2);
        }
        if (validproxy == 0)
            luaL_argerror(L, 1, D_00499CA8);
        lua_getmetatable(L, 1);
    }
    lua_setmetatable(L, 2);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010f9e0);
#endif
#ifdef NON_MATCHING
// getpath
const char* getpath(void* L) __asm__("FUN_0010fae8");
const char* getpath(void* L) {
    lua_pushstring(L, D_00499CC8);
    lua_gettable(L, -10001);
    const char* path = lua_tostring(L, -1);
    lua_settop(L, -2);
    if (path == NULL)
        path = D_00499CD8;
    return path;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010fae8);
#endif
#ifdef NON_MATCHING
// pushnextpath
const char* pushnextpath(void* L, const char* path) __asm__("FUN_0010fb58");
const char* pushnextpath(void* L, const char* path) {
    if (*path == '\0')
        return NULL;
    if (*path == ';')
        path++;
    const char* l = strchr(path, ';');
    if (l == NULL)
        l = path + StrLen(path);
    lua_pushlstring(L, path, l - path);
    return l;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010fb58);
#endif
#ifdef NON_MATCHING
// luaB_loadfile path splitting helper
void LuaB_ReplacePathWildcard(void* L) {
    s32 n = 1;
    const char* path = lua_tostring(L, -1);
    for (;;) {
        const char* sep = strchr(path, '?');
        if (sep == NULL)
            break;
        n += 2;
        luaL_checkstack(L, 3, D_00499CE0);
        lua_pushlstring(L, path, (s32)(sep - path));
        lua_pushvalue(L, 1);
        path = sep + 1;
    }
    lua_pushstring(L, path);
    lua_concat(L, n);
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010fbe0);
#endif
#ifdef NON_MATCHING
// luaB_require
s32 LuaB_Require(void* L) __asm__("FUN_0010fc98");
s32 LuaB_Require(void* L) {
    (void)luaL_checklstring(L, 1, NULL);
    lua_settop(L, 1);
    lua_pushstring(L, D_00499D08);
    lua_gettable(L, -0x2711);
    if (lua_type(L, 2) != 5)
        return luaL_error(L, D_00499D10);

    const char* path = FUN_0010fae8(L);
    lua_pushvalue(L, 1);
    lua_rawget(L, 2);
    if (lua_toboolean(L, -1) != 0)
        return 1;

    s32 status = 2; // LUA_ERRFILE
    while (status == 2) {
        lua_settop(L, 3);
        path = FUN_0010fb58(L, path);
        if (path == NULL)
            break;
        LuaB_ReplacePathWildcard(L);
        const char* filename = lua_tostring(L, -1);
        status = luaL_loadfile(L, filename);
    }

    if (status == 0) {
        lua_pushstring(L, D_00499D30);
        lua_gettable(L, -0x2711);
        lua_insert(L, -2);
        lua_pushvalue(L, 1);
        lua_pushstring(L, D_00499D30);
        lua_insert(L, -2);
        lua_settable(L, -0x2711);
        lua_call(L, 0, 1);
        lua_insert(L, -2);
        lua_pushstring(L, D_00499D30);
        lua_insert(L, -2);
        lua_settable(L, -0x2711);
        if (lua_type(L, -1) == 0) {
            lua_pushboolean(L, 1);
            FUN_001098d8(L, -2);
        }
        lua_pushvalue(L, 1);
        lua_pushvalue(L, -2);
        lua_rawset(L, 2);
        return 1;
    }

    if (status == 2) {
        const char* name = lua_tostring(L, 1);
        const char* currentPath = FUN_0010fae8(L);
        return luaL_error(L, D_00499D40, name, currentPath);
    }
    const char* name = lua_tostring(L, 1);
    const char* err = lua_tostring(L, -1);
    return luaL_error(L, D_00499D70, name, err);
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010fc98);
#endif
#ifdef NON_MATCHING
// auxresume
s32 LuaB_AuxResume(void* L, void* NL, s32 nargs) {
    if (FUN_00109610(NL, nargs) == 0)
        luaL_error(L, D_00499D90);
    FUN_001096a0(L, NL, nargs);
    if (FUN_00334e70(NL, nargs) == 0) {
        s32 nresults = lua_gettop(NL);
        if (FUN_00109610(L, nresults) == 0)
            luaL_error(L, D_00499DB0);
        FUN_001096a0(NL, L, nresults);
        return nresults;
    }
    FUN_001096a0(NL, L, 1);
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010ff20);
#endif
#ifdef NON_MATCHING
// luaB_coresume
s32 LuaB_CoResume(void* L) __asm__("FUN_0010fff8");
s32 LuaB_CoResume(void* L) {
    void* NL = FUN_00109da0(L, 1);
    if (NL == NULL)
        luaL_argerror(L, 1, D_00499DD0);
    s32 nargs = lua_gettop(L);
    s32 status = LuaB_AuxResume(L, NL, nargs - 1);
    if (status < 0) {
        lua_pushboolean(L, 0);
        lua_insert(L, -2);
        nargs = 2;
    } else {
        lua_pushboolean(L, 1);
        nargs = status + 1;
        lua_insert(L, -nargs);
    }
    return nargs;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_0010fff8);
#endif
#ifdef NON_MATCHING
// luaB_auxwrap
s32 LuaB_AuxWrap(void* L) __asm__("FUN_001100a0");
s32 LuaB_AuxWrap(void* L) {
    void* NL = FUN_00109da0(L, -10002);
    s32 nargs = lua_gettop(L);
    s32 status = LuaB_AuxResume(L, NL, nargs);
    if (status < 0) {
        if (FUN_00109a78(L, -1) != 0) {
            luaL_where(L, 1);
            lua_insert(L, -2);
            lua_concat(L, 2);
        }
        FUN_0010a848(L);
    }
    return status;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_001100a0);
#endif
#ifdef NON_MATCHING
// luaB_cocreate
s32 LuaB_CoCreate(void* L) __asm__("FUN_00110138");
s32 LuaB_CoCreate(void* L) {
    void* NL = FUN_00109708(L);
    s32 type = lua_type(L, 1);
    if (type != 6 || FUN_001099d0(L, 1) != 0)
        luaL_argerror(L, 1, D_00499DE8);
    lua_pushvalue(L, 1);
    FUN_001096a0(L, NL, 1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_00110138);
#endif
#ifdef NON_MATCHING
// luaB_cowrap
s32 luaB_cowrap(void* L) __asm__("FUN_001101c8");
s32 luaB_cowrap(void* L) {
    FUN_00110138(L);
    lua_pushcclosure(L, (void*)FUN_001100a0, 1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_001101c8);
#endif
#ifdef NON_MATCHING
// luaB_yield
void luaB_yield(void* L) __asm__("FUN_00110208");
void luaB_yield(void* L) {
    FUN_00334f68(L, lua_gettop(L));
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_00110208);
#endif
#ifdef NON_MATCHING
// luaB_costatus
s32 luaB_costatus(void* L) __asm__("FUN_00110238");
s32 luaB_costatus(void* L) {
    u8 debugInfo[96];
    void* thread = FUN_00109da0(L, 1);
    if (thread == NULL)
        luaL_argerror(L, 1, D_00499DD0);
    if (L == thread) {
        lua_pushlstring(L, D_00499E00, 7);
    } else if (FUN_002dc048(thread, 0, debugInfo) == 0 && lua_gettop(thread) == 0) {
        lua_pushlstring(L, D_00499E08, 4);
    } else {
        lua_pushlstring(L, D_00499E10, 9);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_00110238);
#endif
#ifdef NON_MATCHING
// base_open
void base_open(void* L) __asm__("FUN_00110300");
void base_open(void* L) {
    lua_pushlstring(L, D_00499E20, 2);
    lua_pushvalue(L, -0x2711);
    luaL_openlib(L, NULL, D_00499F60, 0);
    lua_pushlstring(L, D_00499E28, 8);
    lua_pushlstring(L, D_00499E38, 9);
    lua_rawset(L, -3);
    lua_pushlstring(L, D_00499E48, 8);
    lua_newtable(L);
    lua_pushvalue(L, -1);
    lua_setmetatable(L, -2);
    lua_pushlstring(L, D_00499E58, 6);
    lua_pushlstring(L, D_00499E60, 1);
    lua_rawset(L, -3);
    lua_pushcclosure(L, (void*)luaB_newproxy, 1);
    lua_rawset(L, -3);
    lua_rawset(L, -1);
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_00110300);
#endif
#ifdef NON_MATCHING
// luaopen_base
s32 luaopen_base(void* L) __asm__("FUN_00110420");
s32 luaopen_base(void* L) {
    base_open(L);
    luaL_openlib(L, D_00499E68, D_0049A058, 0);
    lua_newtable(L);
    lua_pushstring(L, D_00499D08);
    lua_insert(L, -2);
    lua_settable(L, -10001);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/missionaudio", FUN_00110420);
#endif
INCLUDE_ASM("asm/nonmatchings/missionaudio", func_00110498);

} // extern "C"
