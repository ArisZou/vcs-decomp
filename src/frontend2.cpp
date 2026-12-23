#include "common.h"
#include "TiXml.h"
#include "FrontendMenu.h"
#include "FrontendXtra.h"
#include "CAutomobile.h"
#include "CBike.h"
#include "CPed.h"
#include "CRunningScript.h"
#include "ScriptParam.h"
#include "CarGen.h"
#include "CModelInfo.h"
#include "CStats.h"
#include "CTimer.h"

struct FrontendEffect {
    u16 m_nUnk00;            // 0x00
    u16 m_nUnk02;            // 0x02
    u32 m_nFlags04;          // 0x04
    void** m_pVtable08;      // 0x08
    f32 m_fUnk0C;            // 0x0C
    f32 m_fUnk10;            // 0x10
    CEntity* m_pEntity;      // 0x14
    u8 m_pad18[0x04];        // 0x18..0x1B
    void* m_pField1C;        // 0x1C
    f32 m_fTimer20;          // 0x20
    u8 m_pad24[0x0C];        // 0x24..0x2F
    CVectorPad m_vec30;      // 0x30..0x3F
    CVectorPad m_vecPos;     // 0x40..0x4F
    union {
        u64 m_nFlags50;      // 0x50
        f32 m_fRadius50;     // 0x50
    };
};

struct FrontendColLine {
    u8 m_pad00[0x40];         // 0x00..0x3F
    u64 m_nFlags40;           // 0x40..0x47
    u8 m_pad48[0x08];         // 0x48..0x4F
    FrontendEffect* m_pStart; // 0x50
    FrontendEffect* m_pEnd;   // 0x54
    f32 m_fLength58;          // 0x58
    u8 m_pad5C[0x14];         // 0x5C..0x6F
    union {
        u64 m_nFlags70;       // 0x70
        f32 m_fRadius70;      // 0x70
    };
};

struct FrontendTarget {
    u16 m_nHandle0;           // 0x00
    u16 m_nHandle1;           // 0x02
    u16 m_nHandle2;           // 0x04
    u8 m_pad06[0x15];         // 0x06..0x1A
    u8 m_nScale1B;            // 0x1B
    u8 m_pad1C[0x08];         // 0x1C..0x23
    u32 m_nFlags24;           // 0x24
};

struct FrontendCheckState {
    FrontendTarget* m_pTarget; // 0x00
    u32 m_nState;              // 0x04
};

struct FrontendColorPair {
    f32 r;                   // 0x00
    f32 g;                   // 0x04
};

struct FrontendXferNode {
    FrontendXferNode* m_apNext[2]; // 0x00..0x07
    u8 m_pad08[0x04];              // 0x08..0x0B
    s32 m_nId;                     // 0x0C
};

struct FrontendActionTable {
    u8 m_pad00[0x0C];               // 0x00..0x0B
    const char* m_pPlayerKill;      // 0x0C
    u8 m_pad10[0x28];               // 0x10..0x37
    const char* m_pGameState;       // 0x38
    u8 m_pad3C[0x04];               // 0x3C..0x3F
    const char* m_pHeartbeat;       // 0x40
    const char* m_pTransfer;        // 0x44
    u8 m_pad48[0x84];               // 0x48..0xCB
};

struct FrontendAnimCategory {
    u8 m_pad00[0x28];              // 0x00..0x27
    u64 m_nFlags28;                // 0x28..0x2F
    u8 m_pad30[0x10];              // 0x30..0x3F
}; // 0x40 bytes

struct FrontendAnimItem {
    u8 m_nId;                      // 0x00
    u8 m_nCondition;               // 0x01
    u8 m_nValue2;                  // 0x02
    u8 m_nValue3;                  // 0x03
};

struct FrontendAnimEntry {
    u8 m_pad00[8];                 // 0x00..0x07
    union {
        struct {
            FrontendAnimItem* m_pItems; // 0x08
            u8 m_nAnimId;               // 0x0C
            u8 m_nItemCount;            // 0x0D
            u8 m_pad0E;                 // 0x0E
            u8 m_nFlags0F;              // 0x0F
        };
        u64 m_nPacked08;                // 0x08..0x0F
    };
    u8 m_nRequiredLevel;           // 0x10

    bool UsesFirstItemOffset() const { return (m_nPacked08 & (1ULL << 60)) != 0; }
    bool UsesValue2End() const { return (m_nPacked08 & (1ULL << 61)) != 0; }
    bool SuppressesFadeOffset() const { return (m_nPacked08 & (1ULL << 59)) != 0; }
};

struct FrontendTaskOutput {
    u32 m_nUnk00;                  // 0x00
    u32 m_nUnk04;                  // 0x04
    u32 m_nUnk08;                  // 0x08
    f32 m_fColorR;                 // 0x0C
    f32 m_fColorG;                 // 0x10
};

struct FrontendAnimColorTableEntry {
    u8 m_pad00[4];                 // 0x00..0x03
    u8* m_pColorLevels;            // 0x04..0x07
};

struct FrontendAnimColorData {
    u8 m_pad00[4];                 // 0x00..0x03
    u8 m_nScale;                   // 0x04
    u8 m_pad05[7];                 // 0x05..0x0B
    FrontendAnimColorTableEntry* m_pColorTable; // 0x0C..0x0F
    u8 m_pad10[0x1C];              // 0x10..0x2B
}; // 0x2C bytes

struct FrontendAnimColorStore {
    FrontendAnimColorData* m_pColorData; // 0x00
};

struct FrontendAnimPlayback {
    u32 m_nUnk00;                  // 0x00
    f32 m_fDuration;               // 0x04
};

struct FrontendAnimGroupConfig {
    u8 m_pad00[0x08];              // 0x00..0x07
    FrontendAnimCategory* m_pCategories; // 0x08..0x0B
    u8 m_pad0C[0x10];              // 0x0C..0x1B
    u8 m_nCurrentCategory;         // 0x1C
    u8 m_nAltCategory;             // 0x1D
    u8 m_nActiveAnimId;            // 0x1E
    u8 m_pad1F;                    // 0x1F
};

struct FrontendWidgetAnimState {
    f32 m_fAlpha;                  // 0x00
    u32 m_nField04;                // 0x04
    union {
        u32 m_nFlags08;            // 0x08
        struct {
            u8 m_nAnimCategory;    // 0x08
            u8 m_pad09[3];         // 0x09..0x0B
        };
    };
    CEntity* m_pEntity;            // 0x0C
    u8 m_pad10[0x04];              // 0x10..0x13
    FrontendAnimEntry* m_pAnimEntry; // 0x14
    u8 m_pad18[0x10];              // 0x18..0x27
    void** m_pVtable;              // 0x28
    union {
        u32 m_nFlags2C;            // 0x2C
        struct {
            u8 m_nAnimIndex;       // 0x2C (0xFF = none)
            u8 m_nAlphaTimer;      // 0x2D (0xFF = disabled)
            u8 m_nColorIndex;      // 0x2E
            u8 m_nPad2F;           // 0x2F
        };
    };

    typedef s32 (*GetAnimIdFn)(FrontendWidgetAnimState*);
    typedef void (*PlayAnimFn)(FrontendWidgetAnimState*, u8, CPed*, s32, s32, s32, s32);
    typedef u64 (*GetAnimValueFn)(FrontendWidgetAnimState*, CPed*);
    typedef u64 (*CheckAnimEntryFn)(FrontendWidgetAnimState*, FrontendAnimCategory*, u8, CPed*);

    s32 GetAnimId() {
        return ((GetAnimIdFn)m_pVtable[2])(this);
    }
    void PlayAnimation(u8 animId, CPed* ped, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
        ((PlayAnimFn)m_pVtable[3])(this, animId, ped, arg3, arg4, arg5, arg6);
    }
    u64 GetAnimValue(CPed* ped) {
        return ((GetAnimValueFn)m_pVtable[4])(this, ped);
    }
    bool CheckAnimEntry(FrontendAnimCategory* category, u8 index, CPed* ped) {
        return ((CheckAnimEntryFn)m_pVtable[8])(this, category, index, ped) != 0;
    }
};

extern "C" {

extern u8 ScriptParams[] __asm__("D_0050DEF8");
extern ScriptParam gFrontend2_0050DEFC[] __asm__("D_0050DEFC");
extern u8 TheZones[] __asm__("D_00488C60");
extern u8 CCarCtrl_CarDensityMultiplier[] __asm__("D_0048A968");
extern u8 GsBuffer[] __asm__("D_00520F90");
extern void* ms_pVehiclePool __asm__("D_00487A98");
extern u8 gFrontend2_0072F8A0[] __asm__("D_0072F8A0");
extern u8 CTheScripts_MissionCleanUp[] __asm__("D_0050C970");
extern void* gFrontend2_00481960 __asm__("D_00481960");
extern u8 gFrontend2_0047FA50[] __asm__("D_0047FA50");
extern u8 gFrontend2_0047A7D0[] __asm__("D_0047A7D0");
extern u8 gFrontend2_004916E8[] __asm__("D_004916E8");
extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern s32 gFrontend2_00520FA4 __asm__("D_00520FA4");
extern FrontendXferNode* gFrontend2_0048A028[] __asm__("D_0048A028");
extern s32 gFrontend2_0048A030[] __asm__("D_0048A030");
extern s32 gFrontend2_0048A020 __asm__("D_0048A020");
extern u32 gFrontend2_00710C48[] __asm__("D_00710C48");
extern f32 gFrontend2_004C79E4 __asm__("D_004C79E4");
extern u8 gStreamingHeap[] __asm__("D_0051F420");
extern u8 gFrontend2_00710CD0 __asm__("D_00710CD0");
extern u8 gFrontend2_00710CD8 __asm__("D_00710CD8");
extern u8 gFrontend2_00710CE0 __asm__("D_00710CE0");
extern u8 gFrontend2_00710CE8 __asm__("D_00710CE8");
extern FrontendActionTable gFrontend2_0072A590 __asm__("D_0072A590");
extern const char gFrontend2_004BDCA8[] __asm__("D_004BDCA8");
extern const char gFrontend2_004BDCB8[] __asm__("D_004BDCB8");
extern const char gFrontend2_004BDCC8[] __asm__("D_004BDCC8");
extern const char gFrontend2_004BDCD8[] __asm__("D_004BDCD8");
extern const char gFrontend2_004BDD10[] __asm__("D_004BDD10");
extern u8 gFrontend2_004BDEA8[] __asm__("D_004BDEA8");
extern u8 gFrontend2_004BDEC0[] __asm__("D_004BDEC0");
extern u8 gFrontend2_004BDED8[] __asm__("D_004BDED8");
extern u8 gFrontend2_004BDEE8[] __asm__("D_004BDEE8");
extern u8 gFrontend2_004BDEF8[] __asm__("D_004BDEF8");
extern u8 gFrontend2_004BDF10[] __asm__("D_004BDF10");
extern u8 gFrontend2_004BDF20[] __asm__("D_004BDF20");
extern u8 gFrontend2_004BDF30[] __asm__("D_004BDF30");
extern u8 gFrontend2_004BDF48[] __asm__("D_004BDF48");
extern u8 gFrontend2_004BDF60[] __asm__("D_004BDF60");
extern u8 gFrontend2_004BDF78[] __asm__("D_004BDF78");
extern u8 gFrontend2_004BDF90[] __asm__("D_004BDF90");
extern u8 gFrontend2_004BDFA8[] __asm__("D_004BDFA8");
extern u8 gFrontend2_004BDFC0[] __asm__("D_004BDFC0");
extern u8 gFrontend2_004BDFD8[] __asm__("D_004BDFD8");
extern u8 gFrontend2_004BDFF0[] __asm__("D_004BDFF0");
extern u8 gFrontend2_004BE008[] __asm__("D_004BE008");
extern u8 gFrontend2_004BE020[] __asm__("D_004BE020");
extern u8 gFrontend2_004BE038[] __asm__("D_004BE038");
extern u8 gFrontend2_004BE050[] __asm__("D_004BE050");
extern u8 gFrontend2_004BE068[] __asm__("D_004BE068");
extern u8 gFrontend2_004BE088[] __asm__("D_004BE088");
extern const char gFrontend2_004BDD90[] __asm__("D_004BDD90");
extern const char gFrontend2_004BDDA0[] __asm__("D_004BDDA0");
extern const char gFrontend2_004BDDB0[] __asm__("D_004BDDB0");
extern const char gFrontend2_004BDDC0[] __asm__("D_004BDDC0");
extern const char gFrontend2_004BDDD0[] __asm__("D_004BDDD0");
extern const char gFrontend2_004BDDD8[] __asm__("D_004BDDD8");
extern const char gFrontend2_004BDDF8[] __asm__("D_004BDDF8");
extern const char gFrontend2_004BDE08[] __asm__("D_004BDE08");
extern const char gFrontend2_004BDE48[] __asm__("D_004BDE48");
extern const char gFrontend2_004BDE68[] __asm__("D_004BDE68");
extern CCarGenerator gFrontend2_00749168[] __asm__("D_00749168");
extern u8 gFrontend2_00491718[] __asm__("D_00491718");
extern u8 gFrontend2_00491E78[] __asm__("D_00491E78");
extern void* gAnimGroups __asm__("D_004860E0");
extern FrontendColorPair gFrontend2_004BDBB0[5] __asm__("D_004BDBB0");

struct FrontendPage {
    FXString m_sName;                    // 0x00..0x0F
    union {
        u32 m_anUnk10[3];                // 0x10..0x1B
        struct {
            u32 m_nWidth;                // 0x10
            u32 m_nHeight;               // 0x14
            u32 m_nUnk18;                // 0x18
        };
    };
    FXString m_sSubName;                 // 0x1C..0x2B
    CFrontendWidget** m_ppChildrenBegin; // 0x2C
    CFrontendWidget** m_ppChildrenEnd;   // 0x30
    u8 m_pad34[0x04];                    // 0x34..0x37
    CFrontendWidget** m_ppChildrenCap;   // 0x38
    CFrontendWidget* m_pFocusedItem;     // 0x3C
    u8 m_pad40[0x04];                    // 0x40..0x43
    s32 m_nUnk44;                        // 0x44
    s32 m_nUnk48;                        // 0x48
};

void Frontend2Fn_003cfae0(void* self) __asm__("FUN_003cfae0");
void* Frontend2Fn_00317b50(void* pool, s32 idx) __asm__("FUN_00317b50");
void Frontend2Fn_003a5d10(u32 id) __asm__("FUN_003a5d10");
s32 Frontend2Fn_0043b858(CVehicle* veh, CVectorPad* pos, s32 flag) __asm__("FUN_0043b858");
void CTheScripts_ClearSpaceForMissionEntity(CVectorPad* pos, CVehicle* veh, CRunningScript* script) __asm__("FUN_0025a428");
void FindPlayerCoors(CVectorPad* pos) __asm__("FUN_0024a150");
f32 Frontend2Fn_003c4b08(void* ent) __asm__("FUN_003c4b08");
void Frontend2Fn_004727f0(FrontendColLine* colLine) __asm__("FUN_004727f0");
void Frontend2Fn_00472790(FrontendColLine* colLine, FrontendEffect* self) __asm__("FUN_00472790");
u8 Frontend2Fn_00122088(void* self, void* arg, u8 a, u8 b, void* c, void* d) __asm__("FUN_00122088");
u64 Frontend2Fn_00121550(void* self, void* arg, u32* out0, s32 idx, u32* out4) __asm__("FUN_00121550");
u64 Frontend2Fn_00125fc0(void* self, void* arg) __asm__("FUN_00125fc0");
void Frontend2Fn_00121c90(void* self, u32 param2, void* arg, u32 arg4, void* p5, void* p6, s32 z) __asm__("FUN_00121c90");
void Frontend2Fn_001222c0(void* self, void* arg) __asm__("FUN_001222c0");
u64 Frontend2Fn_00123ba8(f32 x, f32 y, void* self, void* ped) __asm__("FUN_00123ba8");
f32 Frontend2Fn_00121ea8(void* self, void* ped) __asm__("FUN_00121ea8");
void Frontend2Fn_001248d8(void* self, s32 a, void* ped, s32 b) __asm__("FUN_001248d8");
void CPed_ClearLookFlag(void* ped) __asm__("FUN_001f0e48");
void CPed_TransformToNode(void* ent, CVectorPad* outPos, s32 mode) __asm__("FUN_001d8e20");
void Frontend2Fn_00123258(void* self, void* ped, CVectorPad* pos, u64 val) __asm__("FUN_00123258");
s32 Frontend2Fn_003cc6d0(FrontendWidgetAnimState* self, FrontendTaskOutput* taskOut, void* ped) __asm__("FUN_003cc6d0");
void Frontend2Fn_0040d678(CVectorPad* vec, void* other) __asm__("FUN_0040d678");
void CBaseModelInfo_RemoveRef(void* node) __asm__("FUN_001ceb28");
void Frontend2Fn_001ceae0(void* node) __asm__("FUN_001ceae0");
void Frontend2Fn_002586b0(void* self, u64 arg, void* p) __asm__("FUN_002586b0");
void Frontend2Fn_003cc210(void* self) __asm__("FUN_003cc210");
void FrontendActionTable_SetupDefaults(int a, int b) __asm__("FUN_003cd8d0");
void CRunningScript_CollectParameters(void* self, void* p, int n, void* dst) __asm__("FUN_00254b90");
void CRunningScript_StoreParameters(void* script, u32* pIp, s16 count) __asm__("FUN_00254f70");
void Frontend2Fn_00254680(void* a, s32 handle, void* script) __asm__("FUN_00254680");
void Frontend2Fn_002546f0(void* a, s32 handle) __asm__("FUN_002546f0");
void CMissionCleanup_RemoveEntityFromList(void* a, s32 handle, s32 b, void* script, s32 c) __asm__("FUN_00253de0");
void* CVehiclePool_GetAt(void* pool, s32 handle) __asm__("FUN_004717d0");
s32 CAutomobile_GetNumPassengers(void* veh) __asm__("FUN_003f39f0");
void Frontend2Fn_00317ae0(void* p) __asm__("FUN_00317ae0");
void FrontendXfer_Flush() __asm__("FUN_003cd710");
void FrontendWidget_GetAnimColor(CFrontendWidget* self, CPed* ped, f32* outR, f32* outG)
    __asm__("FUN_003cd058");
s32 Frontend2Fn_00123530(void* a, u32 b) __asm__("FUN_00123530");
void Frontend2Fn_0025a810(f32 x1, f32 y1, f32 x2, f32 y2, f32 z, s32 dbg) __asm__("FUN_0025a810");
void* Frontend2Fn_0040d648(void* self) __asm__("FUN_0040d648");
void Frontend2Fn_0040d718() __asm__("FUN_0040d718");
void Frontend2Fn_00120dc8(void* self) __asm__("FUN_00120dc8");
void* Frontend2Fn_001244a0(void* a, s32 b) __asm__("FUN_001244a0");
void Frontend2Fn_00123250(void* self) __asm__("FUN_00123250");
void Frontend2Fn_00125568(void* self) __asm__("FUN_00125568");
s32 Frontend2Fn_00125f78(void* p) __asm__("FUN_00125f78");
void Frontend2Fn_00122cc0(void* a, void* b, s32 c) __asm__("FUN_00122cc0");
u64 Frontend2Fn_00121688(void* a, void* b, u64 c, u64 d, s32 e, void* f) __asm__("FUN_00121688");
u8 Frontend2Fn_00179578(void* a, void* b) __asm__("FUN_00179578");
void CleanUpOldReference(void* a, void* b) __asm__("FUN_0036d4f8");
void CWorld_Remove(void* a, s32 b) __asm__("FUN_0018fa50");
void CWorld_RemoveReferencesToDeletedObject(void* a) __asm__("FUN_00196940");
s32 StrCmp(const char* a, const char* b) __asm__("FUN_0045d41c");
s32 Frontend2Fn_00123d88(FrontendWidgetAnimState* self, FrontendAnimCategory* animBase, s32 index,
                 CPed* ped);
void Frontend2Fn_003d9418(CCarGenerator* gen) __asm__("FUN_003d9418");
void Frontend2Fn_003d9430(CCarGenerator* gen) __asm__("FUN_003d9430");
void Frontend2Fn_00121fa0(void* a, void* b, u8 c, u8 d, s32 e) __asm__("FUN_00121fa0");
void* Frontend2Fn_003ce150(void* self, void* arg) __asm__("FUN_003ce150");
s32 FrontendPage_LoadFromXml(FrontendPage* page, const char* path) __asm__("FUN_003ce550");
void CEntity_RegisterReference(void* ent, void** refPtr) __asm__("FUN_0036d480");
s32 FormatString(char* buf, const char* fmt, ...) __asm__("FUN_0045f378");
void* CMenuPrefs_GetInstance() __asm__("FUN_004769a0");
s32 CFileMgr_OpenFile(const char* path) __asm__("FUN_002206f0");
void FileClose(s32 fp) __asm__("FUN_00220710");
void* Frontend2Fn_00396bc0(f32 radius, void* colLine) __asm__("FUN_00396bc0");
f32 Frontend2Fn_00396e00(void* colLine) __asm__("FUN_00396e00");
f32 Frontend2Fn_0017bac8(void* target, void* self) __asm__("FUN_0017bac8");
s32 Frontend2Fn_0017ace8(void* target, void* entity) __asm__("FUN_0017ace8");
s32 Frontend2Fn_0017ad48(void* target, void* entity) __asm__("FUN_0017ad48");
s32 Frontend2Fn_0017ad90(void* target, void* entity) __asm__("FUN_0017ad90");
s32 Frontend2Fn_0017b800(void* target) __asm__("FUN_0017b800");
void Frontend2Fn_0040d740(void* a, void* b, void* c) __asm__("FUN_0040d740");
void CPlaceable_SetHeading(void* self, f32 heading) __asm__("FUN_003a60c8");
void Frontend2Fn_00126110(void* self) __asm__("FUN_00126110");
void SetMoveState(void* ent, s32 a) __asm__("FUN_001ef918");
void* CMenuManager_GetInstance() __asm__("FUN_00471400");
s32 CMenuManager_GetIsMenuActive(CMenuManager* self) __asm__("FUN_003b5130");
void* CMenuManager_GetFocusPage(CMenuManager* self) __asm__("FUN_003b5ba8");
f32 CWorld_FindGroundZForCoord(f32 x, f32 y) __asm__("FUN_00196778");
void CRunningScript_SetCarCoordinatesInternal(f32 x, f32 y, f32 z, CRunningScript* script,
                                             CVehicle* veh, s32 skipModelOffset)
    __asm__("FUN_003d0c80");
s32 Frontend2Fn_003b5758(void* a, s32* out) __asm__("FUN_003b5758");
void Frontend2Fn_003cf570(CMenuWidget* self, s32 value) __asm__("FUN_003cf570");
void StlPoolFree(void* ptr, u32 size) __asm__("FUN_0046fcf0");
void FreeMemory(void* ptr) __asm__("FUN_002bd1a8");
void* StlPoolAlloc(u32 size) __asm__("FUN_0046fc98");
void* AllocMemory(s32 size) __asm__("FUN_002bd148");
void* MemMoveBytes(void* dst, const void* src, s32 size) __asm__("FUN_0045cebc");
void FrontendEffect_SyncFromEntity(FrontendEffect* self) __asm__("FUN_003cf8a8");
void InitFXString(FXString* out, const char* str, void* allocTmp) __asm__("FUN_00471070");
s32 Frontend2Fn_00254738(void* self, s32 carHandle, void* script) __asm__("FUN_00254738");
void Frontend2Fn_00122f08(void* self, void* arg) __asm__("FUN_00122f08");
void* Frontend2Fn_00120d50(void* animEntry, void* arg) __asm__("FUN_00120d50");
void Frontend2Fn_00123600(f32 value, void* self) __asm__("FUN_00123600");
s32 Frontend2Fn_0025d5b0(s32 handle) __asm__("FUN_0025d5b0");
s32 Frontend2Fn_0025ada0(void* veh, void* script) __asm__("FUN_0025ada0");
void Frontend2Fn_0025b178(void* veh) __asm__("FUN_0025b178");
void CBaseModelInfo_AddRef() __asm__("FUN_001ceb00");
void Frontend2Fn_001cea90(void* self) __asm__("FUN_001cea90");
void CSimpleAllocator_SetNodeLock(void* a, s32 b, s32 c) __asm__("FUN_002bcf88");
void CCarCtrl_JoinCarWithRoadSystem(CVehicle* veh) __asm__("FUN_0043b580");
s32 Frontend2Fn_003da360(f32 x, f32 y, f32 z, f32 angle, s32 modelId, s32 color1, s32 color2,
                 u8 forceSpawn, u8 alarm, u8 doorlock, u16 minDelay, u16 maxDelay);

void* CVehicle_NewFromPool(s32 size) __asm__("FUN_003e68e0");
CVehicle* Frontend2Fn_0019c200(void* mem, s32 model, s32 createdBy) __asm__("FUN_0019c200");
CVehicle* CBike_Construct(void* mem, s32 model, s32 createdBy) __asm__("FUN_00335298");
CVehicle* CBmx_Construct(void* mem, s32 model, s32 createdBy) __asm__("FUN_0024ebc8");
CVehicle* Frontend2Fn_00401b58(void* mem, s32 model, s32 createdBy) __asm__("FUN_00401b58");
CVehicle* Frontend2Fn_002e62e8(void* mem, s32 model, s32 createdBy) __asm__("FUN_002e62e8");
CVehicle* Frontend2Fn_003f4c68(void* mem, s32 model, s32 createdBy) __asm__("FUN_003f4c68");
CVehicle* CAutomobile_Construct(void* mem, s32 model, s32 createdBy, s32 flag) __asm__("FUN_001337f0");
void CWorld_Add(CVehicle* veh) __asm__("FUN_0018f8f8");
s32 CPool_GetIndex(void* pool, CVehicle* veh) __asm__("FUN_00478928");
u8 CTheZones_GetLevelFromPosition(void* zones, CVectorPad* pos) __asm__("FUN_00367880");
void CMissionCleanup_AddEntityToList(void* a, s32 handle, s32 b, CRunningScript* script) __asm__("FUN_00253d80");
bool FrontendAnimEntry_CalculateTiming(f32 ratio, FrontendWidgetAnimState* self,
                                       FrontendAnimCategory* animBase, u8 index,
                                       u8* outA, u8* outB, s8* outC)
    __asm__("FUN_003ccda0");
u32 FUN_003ccd30_Ret(u8* self, void* arg1, u8 arg2) __asm__("FUN_003ccd30");
u32 Frontend2Fn_00179450(FrontendAnimColorData* data, void* ped, void* entity) __asm__("FUN_00179450");
u8 Frontend2Fn_00179410(FrontendAnimColorData* data, FrontendAnimEntry* entry) __asm__("FUN_00179410");
s32 Frontend2Fn_001244f8(void* animCat) __asm__("FUN_001244f8");
u32 GetRandomNumber(void) __asm__("FUN_00408058");

FrontendWidgetAnimState* FrontendWidgetAnim_Init(FrontendWidgetAnimState* self)
    __asm__("FUN_003cc198");
void FrontendWidgetAnim_Reset(FrontendWidgetAnimState* self) __asm__("FUN_003cc210");
u64 FrontendWidgetAnim_Update(FrontendWidgetAnimState* self, u8 animGroup, CPed* ped,
                              u32 taskFlags, void* arg5, void* arg6)
    __asm__("FUN_003cc2b8");
void FrontendWidgetAnim_ResetCategory(FrontendWidgetAnimState* self, CPed* ped)
    __asm__("FUN_003cc4d8");
s32 FrontendAnimEntry_CheckConditions(void* self, void* animBase, u8 index,
                                      FrontendTaskOutput* taskOut) __asm__("FUN_003cc580");
s32 FrontendWidgetAnim_SelectAnimation(FrontendWidgetAnimState* self,
                                       FrontendTaskOutput* taskOut, CPed* ped)
    __asm__("FUN_003cc6d0");
void FrontendWidgetAnim_ApplyAnimation(FrontendWidgetAnimState* self, CPed* ped)
    __asm__("FUN_003ccf70");
void FrontendWidgetAnim_UpdateFrame(FrontendWidgetAnimState* self,
                                    FrontendTaskOutput* taskOut, CPed* ped)
    __asm__("FUN_003cd208");
s32 FrontendWidgetAnim_CheckEntryAvailability(FrontendWidgetAnimState* self,
                                              FrontendAnimCategory* animBase, s32 index,
                                              CPed* ped)
    __asm__("FUN_003cd500");
void FrontendWidgetAnim_Stop(FrontendWidgetAnimState* self, CPed* ped)
    __asm__("FUN_003cd5f0");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
FrontendWidgetAnimState* FrontendWidgetAnim_Init(FrontendWidgetAnimState* self) {
    Frontend2Fn_00120dc8(self);
    self->m_nColorIndex = 0;
    self->m_nAlphaTimer = 0xFF;
    self->m_nAnimIndex = 0xFF;
    self->m_nFlags2C = (self->m_nFlags2C | 0x0F000000U) & 0x0FFFFFFFU;
    self->m_pVtable = reinterpret_cast<void**>(gFrontend2_004916E8);
    self->m_fAlpha = 255.0f;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cc198);
#endif

extern "C" {
    u8 Frontend2Fn_003CC208(CMenuWidget* self) __asm__("func_003CC208");
    void Frontend2Fn_003cd4e0(CMenuWidget* self) __asm__("FUN_003cd4e0");
    void Frontend2Fn_003cd5c0(void* a, void* b, u32* c) __asm__("FUN_003cd5c0");
    void Frontend2Fn_003cdff8(u8* self) __asm__("FUN_003cdff8");
    s32 Frontend2Fn_003ce1f8(u8* self, void* arg) __asm__("FUN_003ce1f8");
    void Frontend2Fn_003cf570(CMenuWidget* self, s32 value) __asm__("FUN_003cf570");
    u8* Frontend2Fn_003CFCD0(u8* dst, u8* src) __asm__("func_003CFCD0");
    f32 Frontend2Fn_003cfd48(CMenuWidget* self) __asm__("FUN_003cfd48");
    u32 Frontend2Fn_003cfd50(CMenuWidget* self) __asm__("FUN_003cfd50");
    void Frontend2Fn_003cfd78(CMenuWidget* self) __asm__("FUN_003cfd78");
    u64 Frontend2Fn_003d1dd8(CRunningScript* script) __asm__("FUN_003d1dd8");
    u64 Frontend2Fn_003d1e20(CMenuWidget* self, u64 arg) __asm__("FUN_003d1e20");
    u64 Frontend2Fn_003d20f8(CMenuWidget* self) __asm__("FUN_003d20f8");
}

u8 Frontend2Fn_003CC208(CMenuWidget* self) {
    return self->m_nType;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendWidgetAnim_Reset(FrontendWidgetAnimState* self) {
    Frontend2Fn_00123250(self);
    self->m_nFlags08 &= ~0x8100U;
    Frontend2Fn_00125568(self);

    CEntity* entity = self->m_pEntity;
    if (entity != NULL && entity->IsPed()) {
        typedef void* (*GetHostInfoFn)(CEntity*);
        void** entityVtable = reinterpret_cast<void**>(entity->m_vtable);
        void* hostInfo = ((GetHostInfoFn)entityVtable[0x70 / 4])(entity);
        if (Frontend2Fn_00125f78(hostInfo) == 1) {
            return;
        }
    }
    self->m_nFlags08 &= ~0x1000U;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cc210);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u64 FrontendWidgetAnim_Update(FrontendWidgetAnimState* self, u8 animGroup, CPed* ped,
                              u32 taskFlags, void* arg5, void* arg6) {
    gFrontend2_0048A020 += 1;
    u32 outAnimId = 0;
    u32 outTaskFlags = taskFlags;

    u64 baseAnim = Frontend2Fn_00125fc0(self, ped);
    self->m_nAnimCategory =
        Frontend2Fn_00122088(self, ped, self->m_nAnimCategory, animGroup, arg5, arg6);

    FrontendAnimGroupConfig* config =
        reinterpret_cast<FrontendAnimGroupConfig*>(gFrontend2_00481960);
    FrontendAnimCategory* requestedCategory = &config->m_pCategories[animGroup];
    s32 callCategory;
    if ((requestedCategory->m_nFlags28 & (1ULL << 37)) != 0) {
        callCategory = animGroup;
    } else {
        callCategory = self->m_nAnimCategory;
    }
    u64 selectedAnim = Frontend2Fn_00121550(self, ped, &outAnimId, callCategory, &outTaskFlags);

    FrontendWidgetAnim_Reset(self);

    FrontendAnimCategory* activeCategory =
        &config->m_pCategories[self->m_nAnimCategory];
    s32 animIndex = static_cast<s32>((activeCategory->m_nFlags28 >> 21) & 0x1F);
    Frontend2Fn_00122cc0(self, ped, animIndex);

    u64 result = Frontend2Fn_00121688(self, ped, selectedAnim, baseAnim,
                              static_cast<s32>(outAnimId), &outTaskFlags);
    self->m_nAnimIndex = 0xFF;
    CEntity* entity = self->m_pEntity;
    if (entity != NULL && entity->IsPed()) {
        typedef void* (*GetHostInfoFn)(CEntity*);
        typedef void (*HostUpdateFn)(void*, void*);
        void** entityVtable = reinterpret_cast<void**>(entity->m_vtable);
        void* hostInfo = ((GetHostInfoFn)entityVtable[0x78 / 4])(entity);
        void** hostVtable = *reinterpret_cast<void***>(hostInfo);
        ((HostUpdateFn)hostVtable[0x0C / 4])(hostInfo, ped);
    }
    self->m_nColorIndex = Frontend2Fn_00179578(gAnimGroups, ped);
    Frontend2Fn_00121c90(self, animGroup, ped, outTaskFlags, arg5, arg6, 0);
    Frontend2Fn_001222c0(self, ped);
    gFrontend2_0048A020 -= 1;
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cc2b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendWidgetAnim_ResetCategory(FrontendWidgetAnimState* self, CPed* ped) {
    FrontendWidgetAnim_Reset(self);
    FrontendAnimGroupConfig* config =
        reinterpret_cast<FrontendAnimGroupConfig*>(gFrontend2_00481960);
    u8 category = config->m_nCurrentCategory;
    self->m_nAnimCategory = category;
    FrontendAnimCategory* animCategory = &config->m_pCategories[category];
    Frontend2Fn_00122cc0(self, ped,
                 static_cast<s32>((animCategory->m_nFlags28 >> 21) & 0x1F));
    Frontend2Fn_00121688(self, ped, 0, 0, 0, NULL);
    self->m_nAnimIndex = 0xFF;
    self->m_nColorIndex = Frontend2Fn_00179578(gAnimGroups, ped);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cc4d8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FrontendAnimEntry_CheckConditions(void* self, void* animBase, u8 index,
                                      FrontendTaskOutput* taskOut) {
    (void)self;
    FrontendAnimEntry* entry =
        reinterpret_cast<FrontendAnimEntry*>(Frontend2Fn_001244a0(animBase, index));
    if (entry->m_nItemCount == 0) {
        return 1;
    }
    for (u32 i = 0; i < entry->m_nItemCount; i++) {
        FrontendAnimItem* item = &entry->m_pItems[i];
        if (item->m_nId < 0x15) {
            continue;
        }
        u32 bit = 1U << (item->m_nId & 0x1F);
        u32 status = 1;
        if (taskOut->m_nUnk00 & bit) {
            status = 2;
        } else if (taskOut->m_nUnk04 & bit) {
            status = 5;
        } else if ((taskOut->m_nUnk08 & bit) == 0) {
            status = 0;
        }
        switch (item->m_nCondition) {
        case 0:
            return status == 1;
        case 1:
            return status == 3;
        case 2:
            return status == 5;
        case 3:
            return status == 7;
        case 4:
            return status == 1 || status == 5;
        case 5:
            return status == 0;
        case 6:
            return (status >> 2) ^ 1;
        case 7:
            return status == 7 || status == 5;
        default:
            break;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cc580);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 FrontendWidgetAnim_SelectAnimation(FrontendWidgetAnimState* self,
                                       FrontendTaskOutput* taskOut, CPed* ped) {
    struct Candidate {
        f32 m_fProb;
        u8 m_nOutA;
        u8 m_nOutB;
        s8 m_nOutC;
        u8 m_nIndex;
        u8 m_nColor;
        u8 m_pad[3];
    };
    typedef u32 (*CheckAnimEntryFn)(FrontendWidgetAnimState*, FrontendAnimCategory*,
                                    u8, void*);

    FrontendAnimColorStore* colorStore =
        reinterpret_cast<FrontendAnimColorStore*>(gAnimGroups);
    FrontendAnimColorData* colorData =
        &colorStore->m_pColorData[self->m_nColorIndex];
    FrontendAnimCategory* animBase =
        &reinterpret_cast<FrontendAnimGroupConfig*>(gFrontend2_00481960)
             ->m_pCategories[self->m_nAnimCategory];
    u32 level = Frontend2Fn_00179450(colorData, ped, self->m_pEntity);

    if (self->m_nAnimIndex != 0xFF) {
        if ((self->m_nFlags2C & 0xF0000000) != 0) {
            return 0;
        }
        if (level == ((self->m_nFlags2C >> 24) & 0xF) &&
            ((CheckAnimEntryFn)self->m_pVtable[0x20 / 4])(
                self, animBase, self->m_nAnimIndex, ped) == 0) {
            return 0;
        }
    }

    s32 candidateCount = 0;
    f32 ratio = Frontend2Fn_00121ea8(self, ped);
    u8 scaled = static_cast<u8>(static_cast<s32>(ratio * 254.0f));
    s32 entryCount = Frontend2Fn_001244f8(animBase);
    Candidate candidates[48];

    if (entryCount > 0) {
        u8 invScaled = static_cast<u8>(0xFE - scaled);
        for (s32 i = 0; i < entryCount; i++) {
            FrontendAnimEntry* entry =
                reinterpret_cast<FrontendAnimEntry*>(Frontend2Fn_001244a0(animBase, i));
            bool valid;
            Candidate& candidate = candidates[candidateCount];

            if (i == 0) {
                candidate.m_nOutA = 0;
                candidate.m_nOutB = 0;
                candidate.m_nOutC = static_cast<s8>(invScaled);
                valid = true;
            } else {
                if (FrontendAnimEntry_CheckConditions(self, animBase,
                                                      static_cast<u8>(i), taskOut) == 0) {
                    continue;
                }
                valid = FrontendAnimEntry_CalculateTiming(
                    ratio, self, animBase, static_cast<u8>(i),
                    &candidate.m_nOutA, &candidate.m_nOutB, &candidate.m_nOutC);
            }
            if (!valid) {
                continue;
            }
            if (reinterpret_cast<FrontendAnimGroupConfig*>(gFrontend2_00481960)
                    ->m_nActiveAnimId == entry->m_nAnimId) {
                continue;
            }
            if (((CheckAnimEntryFn)self->m_pVtable[0x20 / 4])(
                    self, animBase, static_cast<u8>(i), ped) != 0) {
                continue;
            }

            bool isDuplicate = false;
            for (s32 j = 0; j < candidateCount; j++) {
                FrontendAnimEntry* prev = reinterpret_cast<FrontendAnimEntry*>(
                    Frontend2Fn_001244a0(animBase, candidates[j].m_nIndex));
                if (prev->m_nItemCount == entry->m_nItemCount) {
                    bool sameItems = true;
                    for (s32 k = 0; k < entry->m_nItemCount; k++) {
                        FrontendAnimItem* prevItem = &prev->m_pItems[k];
                        FrontendAnimItem* item = &entry->m_pItems[k];
                        if (prevItem->m_nId != item->m_nId ||
                            prevItem->m_nCondition != item->m_nCondition) {
                            sameItems = false;
                            break;
                        }
                    }
                    if (sameItems) {
                        isDuplicate = true;
                        break;
                    }
                }
            }
            if (isDuplicate) {
                continue;
            }

            candidate.m_nColor = Frontend2Fn_00179410(colorData, entry);
            candidate.m_nIndex = static_cast<u8>(i);
            bool addCandidate = true;
            for (s32 j = 0; j < candidateCount; j++) {
                u32 newAnimId = FUN_003ccd30_Ret(reinterpret_cast<u8*>(self), ped,
                                                static_cast<u8>(i));
                u32 oldAnimId = FUN_003ccd30_Ret(reinterpret_cast<u8*>(self), ped,
                                                candidates[j].m_nIndex);
                if (newAnimId == oldAnimId) {
                    addCandidate = false;
                    bool compareOffsets = false;
                    bool replaceCandidate = false;
                    if (newAnimId == entry->m_nAnimId) {
                        FrontendAnimEntry* oldEntry =
                            reinterpret_cast<FrontendAnimEntry*>(Frontend2Fn_001244a0(
                                animBase, candidates[j].m_nIndex));
                        if (newAnimId == oldEntry->m_nAnimId) {
                            compareOffsets = true;
                        } else {
                            replaceCandidate = true;
                        }
                    } else {
                        compareOffsets = true;
                        FrontendAnimEntry* oldEntry =
                            reinterpret_cast<FrontendAnimEntry*>(Frontend2Fn_001244a0(
                                animBase, candidates[j].m_nIndex));
                        if (newAnimId == oldEntry->m_nAnimId) {
                            compareOffsets = false;
                        }
                    }
                    if (compareOffsets &&
                        static_cast<u32>(candidate.m_nOutA + candidate.m_nOutB) <
                            static_cast<u32>(candidates[j].m_nOutA +
                                             candidates[j].m_nOutB)) {
                        replaceCandidate = true;
                    }
                    if (replaceCandidate) {
                        candidates[j].m_nOutA = candidate.m_nOutA;
                        candidates[j].m_nOutB = candidate.m_nOutB;
                        candidates[j].m_nOutC = candidate.m_nOutC;
                        candidates[j].m_nIndex = candidate.m_nIndex;
                    }
                    break;
                }
            }
            if (addCandidate) {
                candidateCount++;
            }
        }
    }

    if (candidateCount == 0) {
        self->m_nAnimIndex = 0;
        self->m_nAlphaTimer = 0xFF;
    } else {
        self->m_nFlags2C = (self->m_nFlags2C & 0xF0FFFFFF) |
                           ((level & 0xF) << 24) | 0xF0000000;

        f32 total = 0.0f;
        for (s32 i = 0; i < candidateCount; i++) {
            Candidate& cand = candidates[i];
            if (cand.m_nColor == 0xFF) {
                if (i == 0) {
                    if (candidateCount < 2) {
                        cand.m_fProb = 0.001f;
                    } else {
                        candidates[0].m_fProb = 0.0f;
                    }
                } else {
                    cand.m_fProb = 0.001f;
                }
            } else {
                FrontendAnimColorTableEntry* colorEntry =
                    &colorData->m_pColorTable[cand.m_nColor];
                cand.m_fProb = static_cast<f32>(colorEntry->m_pColorLevels[level]);
            }
            FrontendAnimEntry* entry = reinterpret_cast<FrontendAnimEntry*>(
                Frontend2Fn_001244a0(animBase, cand.m_nIndex));
            if (entry->m_nAnimId == self->m_nAnimCategory) {
                cand.m_fProb *= 0.16666667f;
            }
            total += cand.m_fProb;
        }

        s32 selected = 0;
        if (total != 0.0f) {
            for (s32 i = 0; i < candidateCount; i++) {
                Candidate& cand = candidates[i];
                cand.m_fProb = cand.m_fProb * (100.0f / total);
                if (i != 0) {
                    cand.m_fProb = cand.m_fProb + candidates[i - 1].m_fProb;
                }
            }
            u32 rnd = GetRandomNumber();
            f32 target = static_cast<f32>(static_cast<s32>((rnd & 0xFFFF) % 100));
            if (candidateCount > 0 && !(target < candidates[0].m_fProb)) {
                selected = 1;
                while (selected < candidateCount &&
                       !(target < candidates[selected].m_fProb)) {
                    selected++;
                }
            }
        }

        Candidate& chosen = candidates[selected];
        self->m_nAnimIndex = chosen.m_nIndex;
        if (chosen.m_nIndex == 0) {
            self->m_nAlphaTimer = 0xFF;
        } else {
            self->m_nAlphaTimer =
                chosen.m_nOutA + chosen.m_nOutB + scaled + chosen.m_nOutC;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cc6d0);
#endif

void FrontendWidgetAnim_GetEntryAnimId(FrontendWidgetAnimState* self, CPed* ped, u8 index)
    __asm__("FUN_003ccd30");
#ifdef NON_MATCHING
void FrontendWidgetAnim_GetEntryAnimId(FrontendWidgetAnimState* self, CPed* ped, u8 index) {
    u8 animCategory = self->m_nAnimCategory;
    FrontendAnimGroupConfig* config = reinterpret_cast<FrontendAnimGroupConfig*>(gFrontend2_00481960);
    FrontendAnimEntry* entry =
        static_cast<FrontendAnimEntry*>(Frontend2Fn_001244a0(&config->m_pCategories[animCategory], index));
    Frontend2Fn_00121fa0(self, ped, animCategory, entry->m_nAnimId, 1);
}
#else
void FUN_003ccd30(u8* self, void* arg1, u8 arg2) {
    u8 idx = self[0x08];
    void* obj = *(void**)((u8*)gFrontend2_00481960 + 0x08);
    u8* res = (u8*)Frontend2Fn_001244a0((u8*)obj + (idx << 6), arg2);
    Frontend2Fn_00121fa0(self, arg1, idx, res[0x0C], 1);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
bool FrontendAnimEntry_CalculateTiming(f32 ratio, FrontendWidgetAnimState* self,
                                       FrontendAnimCategory* animBase, u8 index,
                                       u8* outA, u8* outB, s8* outC) {
    u8 scaled = static_cast<u8>(static_cast<s32>(ratio * 254.0f));
    FrontendAnimEntry* entry =
        static_cast<FrontendAnimEntry*>(Frontend2Fn_001244a0(animBase, index));
    FrontendAnimItem* firstItem = entry->m_pItems;
    FrontendAnimItem* lastItem = entry->m_pItems + entry->m_nItemCount - 1;

    if (!entry->UsesFirstItemOffset()) {
        *outA = 0;
        if (!entry->UsesValue2End()) {
            *outB = lastItem->m_nValue3;
        } else {
            *outB = 2;
        }
    } else {
        *outA = firstItem->m_nValue2;
        if (!entry->UsesValue2End()) {
            *outB = lastItem->m_nValue3 - firstItem->m_nValue2;
        } else {
            *outB = lastItem->m_nValue2 - firstItem->m_nValue2;
        }
    }

    bool result = true;
    if (!entry->UsesFirstItemOffset()) {
        FrontendAnimEntry* subEntry =
            static_cast<FrontendAnimEntry*>(Frontend2Fn_001244a0(animBase, 0));
        u8 subAnim = subEntry->m_nAnimId;
        s32 curAnim = self->GetAnimId();
        if (subAnim != curAnim &&
            static_cast<s32>(0xFE - (*outA + *outB)) < static_cast<s32>(scaled)) {
            result = false;
        }
    } else {
        result = scaled <= static_cast<u32>(*outA + *outB);
    }

    if (entry->SuppressesFadeOffset() || !result) {
        *outC = 0;
    } else {
        *outC = static_cast<s8>(0xFE - *outB - *outA - scaled);
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003ccda0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendWidgetAnim_ApplyAnimation(FrontendWidgetAnimState* self, CPed* ped) {
    FrontendAnimGroupConfig* config = reinterpret_cast<FrontendAnimGroupConfig*>(gFrontend2_00481960);
    FrontendAnimCategory* animCategory = &config->m_pCategories[self->m_nAnimCategory];
    Frontend2Fn_00122f08(self, ped);
    FrontendAnimPlayback* playback =
        static_cast<FrontendAnimPlayback*>(Frontend2Fn_00120d50(animCategory, ped));
    Frontend2Fn_00123600(playback->m_fDuration, self);

    s32 animBefore = self->GetAnimId();

    FrontendAnimEntry* subEntry =
        static_cast<FrontendAnimEntry*>(Frontend2Fn_001244a0(animCategory, self->m_nAnimIndex));
    self->m_pAnimEntry = subEntry;
    subEntry = static_cast<FrontendAnimEntry*>(
        Frontend2Fn_001244a0(animCategory, self->m_nAnimIndex));
    self->PlayAnimation(subEntry->m_nAnimId, ped, 4, 1, 0, 0);

    s32 animAfter = self->GetAnimId();
    if (animBefore == animAfter) {
        self->m_nAnimIndex = 0xFF;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003ccf70);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendWidget_GetAnimColor(CFrontendWidget* self, CPed* ped, f32* outR, f32* outG) {
    FrontendAnimColorStore* colorStore =
        reinterpret_cast<FrontendAnimColorStore*>(gAnimGroups);
    s32 dataIdx = Frontend2Fn_00179578(colorStore, ped);
    FrontendAnimColorData* colorData = &colorStore->m_pColorData[dataIdx];
    typedef u32 (*GetWidgetValueFn)(CFrontendWidget*);
    u32 value = ((GetWidgetValueFn)self->m_vtable[2])(self);
    s32 colorIdx = Frontend2Fn_00123530(gFrontend2_00481960, value);
    f32 colorScale = static_cast<f32>(colorData->m_nScale) * 0.003921569f;
    *outR = gFrontend2_004BDBB0[colorIdx].r * colorScale;
    *outG = gFrontend2_004BDBB0[colorIdx].g * colorScale;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cd058);
#endif

INCLUDE_ASM("asm/nonmatchings/frontend2", func_003CD180);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FrontendWidgetAnim_UpdateFrame(FrontendWidgetAnimState* self,
                                    FrontendTaskOutput* taskOut, CPed* ped) {
    u64 colorFlag = Frontend2Fn_00123ba8(taskOut->m_fColorR, taskOut->m_fColorG, self, ped);
    f32 animRatio = Frontend2Fn_00121ea8(self, ped);

    FrontendAnimGroupConfig* config = reinterpret_cast<FrontendAnimGroupConfig*>(gFrontend2_00481960);
    FrontendAnimCategory* category = &config->m_pCategories[self->m_nAnimCategory];
    if ((category->m_nFlags28 & (1ULL << 19)) != 0) {
        if (((self->m_nFlags08 >> 10) & 1) == 0 &&
            ((self->m_nFlags08 >> 9) & 1) == 0) {
            Frontend2Fn_001248d8(self, 0, ped, 1);
            return;
        }
    }

    CEntity* target = self->m_pEntity;
    if (target == NULL) {
        if (ped->m_nPedState == CPed::PED_FIGHT) {
            CPed_ClearLookFlag(ped);
        }
        self->m_nFlags2C &= 0x0FFFFFFF;
    } else {
        CVectorPad pos;
        if (target->IsPed()) {
            CPed_TransformToNode(target, &pos, 2);
        } else {
            pos = target->GetPosition();
        }
        u64 value = self->GetAnimValue(ped);
        Frontend2Fn_00123258(self, ped, &pos, value);
        u32 flags2C = self->m_nFlags2C;
        if ((flags2C & 0xF0000000) != 0) {
            self->m_nFlags2C = (flags2C & 0x0FFFFFFF) | (((flags2C >> 28) - 1) << 28);
        }
    }

    Frontend2Fn_00122cc0(self, ped, static_cast<s32>((category->m_nFlags28 >> 21) & 0x1F));
    FrontendWidgetAnim_SelectAnimation(self, taskOut, ped);

    bool needFade = false;
    if (self->m_nAlphaTimer != 0xFF &&
        static_cast<f32>(self->m_nAlphaTimer) * 0.003937008f <= animRatio &&
        self->m_nAnimIndex != 0xFF) {
        needFade = true;
        if (self->CheckAnimEntry(category, self->m_nAnimIndex, ped)) {
            needFade = false;
            self->m_nFlags2C &= 0x0FFFFFFF;
            FrontendWidgetAnim_SelectAnimation(self, taskOut, ped);
        }
    }

    if (colorFlag != 0) {
        if (!self->CheckAnimEntry(category, self->m_nAnimIndex, ped)) {
            needFade = true;
        } else {
            self->m_nAnimIndex = 0xFF;
        }
    }

    if (needFade) {
        FrontendWidgetAnim_ApplyAnimation(self, ped);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cd208);
#endif

void FrontendWidgetAnim_Clear(FrontendWidgetAnimState* self) __asm__("FUN_003cd4e0");
#ifdef NON_MATCHING
void FrontendWidgetAnim_Clear(FrontendWidgetAnimState* self) {
    Frontend2Fn_003cc210(self);
}
#else
void Frontend2Fn_003cd4e0(CMenuWidget* self) {
    Frontend2Fn_003cc210(self);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FrontendWidgetAnim_CheckEntryAvailability(FrontendWidgetAnimState* self,
                                              FrontendAnimCategory* animBase, s32 index,
                                              CPed* ped) {
    FrontendAnimEntry* entry =
        static_cast<FrontendAnimEntry*>(Frontend2Fn_001244a0(animBase, index));
    FrontendAnimGroupConfig* config = reinterpret_cast<FrontendAnimGroupConfig*>(gFrontend2_00481960);
    if (self->m_nAnimCategory == config->m_nCurrentCategory) {
        if (index != 0 && ped->m_nPedState != CPed::PED_FIGHT) {
            return 0xD;
        }
    }
    if (((self->m_nFlags08 >> 17) & 0xF) < (entry->m_nRequiredLevel & 0xF)) {
        return 0xF;
    }
    return Frontend2Fn_00123d88(self, animBase, index, ped);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cd500);
#endif

void Frontend2Fn_003cd5c0(void* a, void* b, u32* c) {
    c[1] = 0;
    c[0] = 0;
    c[2] = 0;
    FrontendWidget_GetAnimColor(reinterpret_cast<CFrontendWidget*>(a),
                                reinterpret_cast<CPed*>(b),
                                reinterpret_cast<f32*>(c + 3),
                                reinterpret_cast<f32*>(c + 4));
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendWidgetAnim_Stop(FrontendWidgetAnimState* self, CPed* ped) {
    Frontend2Fn_00126110(self);
    if (((self->m_nFlags08 >> 10) & 1) == 0 &&
        ((self->m_nFlags08 >> 9) & 1) == 0 &&
        self->m_nField04 == 0) {
        SetMoveState(ped, 1);
        ped->SetMoveAnim(0);
    }
    self->m_nAnimIndex = 0xFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cd5f0);
#endif

void FrontendXferNode_Queue(FrontendXferNode* self) __asm__("FUN_003cd678");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendXferNode_Queue(FrontendXferNode* self) {
    if (self->m_nId != 0) {
        s32 channel = gFrontend2_00520FA4;
        FrontendXferNode** slot = &self->m_apNext[channel];
        if (*slot == NULL) {
            CBaseModelInfo_AddRef();
            Frontend2Fn_001cea90(self);
            *slot = gFrontend2_0048A028[channel];
            gFrontend2_0048A028[channel] = self;
            CSimpleAllocator_SetNodeLock(gStreamingHeap, self->m_nId, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cd678);
#endif

INCLUDE_ASM("asm/nonmatchings/frontend2", func_003CD708);

void FrontendXfer_Flush() __asm__("FUN_003cd710");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FrontendXfer_Flush() {
    for (s32 channel = 0; channel < 2; channel++) {
        if (Frontend2Fn_00317b50(GsBuffer, channel) == NULL) {
            if (gFrontend2_0048A028[channel] != (FrontendXferNode*)-1) {
                FrontendXferNode* node = gFrontend2_0048A028[channel];
                do {
                    FrontendXferNode* next = node->m_apNext[channel];
                    node->m_apNext[channel] = NULL;
                    if (node->m_apNext[channel ^ 1] == NULL && node->m_nId != 0) {
                        CSimpleAllocator_SetNodeLock(gStreamingHeap, node->m_nId, 1);
                    }
                    CBaseModelInfo_RemoveRef(node);
                    Frontend2Fn_001ceae0(node);
                    node = next;
                } while (node != (FrontendXferNode*)-1);
            }
            gFrontend2_0048A028[channel] = (FrontendXferNode*)-1;
            if (gFrontend2_0048A030[channel] > 0) {
                u32* ids = &gFrontend2_00710C48[channel * 16];
                for (s32 j = 0; j < gFrontend2_0048A030[channel]; j++) {
                    Frontend2Fn_003a5d10(ids[j]);
                }
            }
            gFrontend2_0048A030[channel] = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cd710);
#endif

void FrontendXfer_ClearAll() __asm__("FUN_003cd8a0");
#ifdef NON_MATCHING
void FrontendXfer_ClearAll() {
    Frontend2Fn_00317ae0(GsBuffer);
    FrontendXfer_Flush();
}
#else
void FrontendXfer_ClearAll() {
    Frontend2Fn_00317ae0(GsBuffer);
    FrontendXfer_Flush();
}
#endif

INCLUDE_ASM("asm/nonmatchings/frontend2", func_003CD8C8);

void FrontendActionTable_SetupDefaults(int enabled, int id) __asm__("FUN_003cd8d0");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendActionTable_SetupDefaults(int enabled, int id) {
    if (id == 0xFFFF && enabled != 0) {
        gFrontend2_00710CD0 = 3;
        gFrontend2_00710CD8 = 0xE;
        gFrontend2_00710CE0 = 0x10;
        gFrontend2_00710CE8 = 0x11;
        gFrontend2_0072A590.m_pTransfer = gFrontend2_004BDCD8;
        gFrontend2_0072A590.m_pPlayerKill = gFrontend2_004BDCA8;
        gFrontend2_0072A590.m_pGameState = gFrontend2_004BDCB8;
        gFrontend2_0072A590.m_pHeartbeat = gFrontend2_004BDCC8;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cd8d0);
#endif

void FrontendActionTable_InitAll() __asm__("FUN_003cd950");
#ifdef NON_MATCHING
void FrontendActionTable_InitAll() {
    FrontendActionTable_SetupDefaults(1, 0xFFFF);
}
#else
void FrontendActionTable_InitAll() {
    FrontendActionTable_SetupDefaults(1, 0xFFFF);
}
#endif

INCLUDE_ASM("asm/nonmatchings/frontend2", func_003CD970);

FrontendPage* FrontendPage_Init(FrontendPage* self, const char* name) __asm__("FUN_003cd978");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
FrontendPage* FrontendPage_Init(FrontendPage* self, const char* name) {
    u8 allocTmp1[16];
    u8 allocTmp2[16];
    char path[1024];
    InitFXString(&self->m_sName, gFrontend2_004BDD10, allocTmp1);
    self->m_nWidth = 0;
    self->m_nHeight = 0;
    self->m_nUnk18 = 0;
    InitFXString(&self->m_sSubName, gFrontend2_004BDD10, allocTmp2);
    self->m_ppChildrenBegin = NULL;
    self->m_ppChildrenEnd = NULL;
    self->m_ppChildrenCap = NULL;
    self->m_pFocusedItem = NULL;
    self->m_nUnk44 = 6;

    s32 language = reinterpret_cast<CMenuPrefs*>(CMenuPrefs_GetInstance())->m_nLanguage;
    const char* langDir;
    switch (language) {
    case 0:
        langDir = gFrontend2_004BDD90;
        break;
    case 1:
        langDir = gFrontend2_004BDDA0;
        break;
    case 2:
        langDir = gFrontend2_004BDDB0;
        break;
    case 3:
        langDir = gFrontend2_004BDDC0;
        break;
    case 4:
        langDir = gFrontend2_004BDDD0;
        break;
    default:
        langDir = gFrontend2_004BDD10;
        break;
    }
    FormatString(path, gFrontend2_004BDDD8, gFrontend2_004BDDF8, langDir, name);
    s32 fp = CFileMgr_OpenFile(path);
    if (fp == 0) {
        FormatString(path, gFrontend2_004BDE08, gFrontend2_004BDDF8, name);
    } else {
        FileClose(fp);
    }
    FrontendPage_LoadFromXml(self, path);
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cd978);
#endif

FrontendPage* FrontendPage_InitSubPage(FrontendPage* self, const char* name,
                                       const char* subName) __asm__("FUN_003cdae0");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
FrontendPage* FrontendPage_InitSubPage(FrontendPage* self, const char* name,
                                       const char* subName) {
    u8 allocTmp1[16];
    u8 allocTmp2[16];
    char path[1024];
    InitFXString(&self->m_sName, gFrontend2_004BDD10, allocTmp1);
    self->m_nWidth = 0;
    self->m_nHeight = 0;
    self->m_nUnk18 = 0;
    InitFXString(&self->m_sSubName, gFrontend2_004BDD10, allocTmp2);
    self->m_ppChildrenBegin = NULL;
    self->m_ppChildrenEnd = NULL;
    self->m_ppChildrenCap = NULL;
    self->m_pFocusedItem = NULL;
    self->m_nUnk44 = 6;

    s32 language = reinterpret_cast<CMenuPrefs*>(CMenuPrefs_GetInstance())->m_nLanguage;
    const char* langDir;
    switch (language) {
    case 0:
        langDir = gFrontend2_004BDD90;
        break;
    case 1:
        langDir = gFrontend2_004BDDA0;
        break;
    case 2:
        langDir = gFrontend2_004BDDB0;
        break;
    case 3:
        langDir = gFrontend2_004BDDC0;
        break;
    case 4:
        langDir = gFrontend2_004BDDD0;
        break;
    default:
        langDir = gFrontend2_004BDD10;
        break;
    }
    FormatString(path, gFrontend2_004BDE48, gFrontend2_004BDDF8, langDir, name, subName);
    s32 fp = CFileMgr_OpenFile(path);
    if (fp == 0) {
        FormatString(path, gFrontend2_004BDE68, gFrontend2_004BDDF8, name, subName);
    } else {
        FileClose(fp);
    }
    FrontendPage_LoadFromXml(self, path);
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cdae0);
#endif

void FrontendPage_Destroy(FrontendPage* page, u32 flags) __asm__("FUN_003cdc58");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendPage_Destroy(FrontendPage* page, u32 flags) {
    u32 count = static_cast<u32>(page->m_ppChildrenEnd - page->m_ppChildrenBegin);
    for (u32 i = 0; i < count; i++) {
        CFrontendWidget* widget = page->m_ppChildrenBegin[i];
        if (widget != NULL) {
            ((void (*)(CFrontendWidget*, s32))widget->m_vtable[4])(widget, 3);
        }
    }
    page->m_ppChildrenEnd = page->m_ppChildrenBegin;
    page->m_pFocusedItem = NULL;

    if (page->m_ppChildrenBegin != NULL) {
        u32 size = static_cast<u32>(page->m_ppChildrenCap - page->m_ppChildrenBegin) * 4;
        if (size < 0x101) {
            StlPoolFree(page->m_ppChildrenBegin, size);
        } else {
            FreeMemory(page->m_ppChildrenBegin);
        }
    }
    if (page->m_sSubName.m_pBegin != NULL) {
        u32 size = static_cast<u32>(page->m_sSubName.m_pCap - page->m_sSubName.m_pBegin);
        if (size < 0x101) {
            StlPoolFree(page->m_sSubName.m_pBegin, size);
        } else {
            FreeMemory(page->m_sSubName.m_pBegin);
        }
    }
    if (page->m_sName.m_pBegin != NULL) {
        u32 size = static_cast<u32>(page->m_sName.m_pCap - page->m_sName.m_pBegin);
        if (size < 0x101) {
            StlPoolFree(page->m_sName.m_pBegin, size);
        } else {
            FreeMemory(page->m_sName.m_pBegin);
        }
    }
    if (flags & 1) {
        FreeMemory(page);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cdc58);
#endif

void FrontendPage_Update(FrontendPage* page) __asm__("FUN_003cddd0");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendPage_Update(FrontendPage* page) {
    typedef void (*UpdateWidgetFn)(CFrontendWidget*);
    u32 i = 0;
    if (static_cast<u32>(page->m_ppChildrenEnd - page->m_ppChildrenBegin) != 0) {
        do {
            CFrontendWidget* widget = page->m_ppChildrenBegin[i];
            ((UpdateWidgetFn)widget->m_vtable[0x18 / 4])(widget);
            if (CMenuManager_GetIsMenuActive(static_cast<CMenuManager*>(CMenuManager_GetInstance())) == 0) {
                return;
            }
            if (static_cast<CMenuManager*>(CMenuManager_GetInstance())->m_unk68 != 0) {
                return;
            }
            i++;
        } while (i < static_cast<u32>(page->m_ppChildrenEnd - page->m_ppChildrenBegin));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cddd0);
#endif

void FrontendPage_ResetWidgets(FrontendPage* page) __asm__("FUN_003cde90");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendPage_ResetWidgets(FrontendPage* page) {
    typedef void (*ResetWidgetFn)(CFrontendWidget*);
    u32 i = 0;
    if (static_cast<u32>(page->m_ppChildrenEnd - page->m_ppChildrenBegin) != 0) {
        do {
            CFrontendWidget* widget = page->m_ppChildrenBegin[i];
            ((ResetWidgetFn)widget->m_vtable[0x1C / 4])(widget);
            i++;
        } while (i < static_cast<u32>(page->m_ppChildrenEnd - page->m_ppChildrenBegin));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cde90);
#endif

void FrontendPage_Draw(FrontendPage* page) __asm__("FUN_003cdf20");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendPage_Draw(FrontendPage* page) {
    typedef void (*DrawWidgetFn)(CFrontendWidget*);
    u32 i = 0;
    if (static_cast<u32>(page->m_ppChildrenEnd - page->m_ppChildrenBegin) != 0) {
        do {
            CFrontendWidget* widget = page->m_ppChildrenBegin[i];
            if (widget->m_bVisible != 0) {
                if (CMenuManager_GetFocusPage(static_cast<CMenuManager*>(CMenuManager_GetInstance())) ==
                        static_cast<void*>(page) &&
                    widget == page->m_pFocusedItem) {
                    ((DrawWidgetFn)widget->m_vtable[0x2C / 4])(widget);
                } else {
                    ((DrawWidgetFn)widget->m_vtable[0x14 / 4])(widget);
                }
            }
            i++;
        } while (i < static_cast<u32>(page->m_ppChildrenEnd - page->m_ppChildrenBegin));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cdf20);
#endif

void FrontendPage_ProcessInput(FrontendPage* page) __asm__("FUN_003cdff8");
#ifdef NON_MATCHING
void FrontendPage_ProcessInput(FrontendPage* page) {
    typedef void (*HandleInputFn)(CFrontendWidget*, s32);
    s32 direction;
    if (Frontend2Fn_003b5758(CMenuManager_GetInstance(), &direction) == 0) {
        page->m_nUnk18 = 0;
    } else if (page->m_nUnk18 == 0) {
        page->m_nUnk18 = 1;
        Frontend2Fn_003cf570((CMenuWidget*)page, direction);
        CFrontendWidget* focused = page->m_pFocusedItem;
        ((HandleInputFn)focused->m_vtable[0x3C / 4])(focused, direction);
    }
}
#else
void Frontend2Fn_003cdff8(u8* self) {
    s32 val;
    if (Frontend2Fn_003b5758(CMenuManager_GetInstance(), &val) == 0) {
        *(s32*)(self + 0x18) = 0;
    } else if (*(s32*)(self + 0x18) == 0) {
        *(s32*)(self + 0x18) = 1;
        Frontend2Fn_003cf570((CMenuWidget*)self, val);
        u8* obj = *(u8**)(self + 0x3C);
        ((void (*)(void*, s32))(*(void***)(obj + 0x28))[0x3C / 4])(obj, val);
    }
}
#endif
__asm__(".balign 8\n");

CFrontendWidget* FrontendPage_FindWidget(FrontendPage* page, const FXString* key)
    __asm__("FUN_003ce150");
s32 FrontendPage_SetWidgetSelection(FrontendPage* page, const char* name, u8 selected)
    __asm__("FUN_003ce068");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FrontendPage_SetWidgetSelection(FrontendPage* page, const char* name, u8 selected) {
    typedef s64 (*IsAWidgetFn)(CFrontendWidget*, void*);
    FXString key;
    u8 allocTmp[16];
    InitFXString(&key, name, allocTmp);
    CFrontendWidget* widget = FrontendPage_FindWidget(page, &key);
    if (widget == NULL) {
        if (key.m_pBegin != NULL) {
            u32 size = static_cast<u32>(key.m_pCap - key.m_pBegin);
            if (size < 0x101) {
                StlPoolFree(key.m_pBegin, size);
            } else {
                FreeMemory(key.m_pBegin);
            }
        }
        return 0;
    }

    CFrontendXtraWidget* xtraWidget = NULL;
    if (((IsAWidgetFn)widget->m_vtable[3])(widget, gFrontend2_0047A7D0) != 0) {
        xtraWidget = static_cast<CFrontendXtraWidget*>(widget);
    }
    xtraWidget->m_nSelected = selected;

    if (key.m_pBegin != NULL) {
        u32 size = static_cast<u32>(key.m_pCap - key.m_pBegin);
        if (size < 0x101) {
            StlPoolFree(key.m_pBegin, size);
        } else {
            FreeMemory(key.m_pBegin);
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003ce068);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CFrontendWidget* FrontendPage_FindWidget(FrontendPage* page, const FXString* key) {
    const char* name = key->m_pBegin;
    s32 count = static_cast<s32>(page->m_ppChildrenEnd - page->m_ppChildrenBegin);
    for (s32 i = 0; i < count; i++) {
        CFrontendWidget* widget = page->m_ppChildrenBegin[i];
        if (StrCmp(widget->m_name.m_pBegin, name) == 0) {
            return widget;
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003ce150);
#endif

s32 FrontendPage_SetFocusedWidget(FrontendPage* page, const FXString* key) __asm__("FUN_003ce1f8");
#ifdef NON_MATCHING
s32 FrontendPage_SetFocusedWidget(FrontendPage* page, const FXString* key) {
    typedef s64 (*IsAWidgetFn)(CFrontendWidget*, void*);
    CFrontendWidget* widget = FrontendPage_FindWidget(page, key);
    if (widget != NULL) {
        CFrontendWidget* focused = NULL;
        if (((IsAWidgetFn)widget->m_vtable[0xC / 4])(widget, gFrontend2_0047FA50) != 0) {
            focused = widget;
        }
        page->m_pFocusedItem = focused;
        if (focused != NULL) {
            return 1;
        }
    }
    return 0;
}
#else
s32 Frontend2Fn_003ce1f8(u8* self, void* arg) {
    u8* obj = (u8*)Frontend2Fn_003ce150(self, arg);
    if (obj != NULL) {
        void* p = NULL;
        if (((s64 (*)(void*, void*))(*(void***)(obj + 0x28))[0xC / 4])(obj, gFrontend2_0047FA50) != 0) {
            p = obj;
        }
        *(void**)(self + 0x3C) = p;
        if (p != NULL) {
            return 1;
        }
    }
    return 0;
}
#endif
__asm__(".balign 8\n");

void FrontendPage_ResetSelectionWidgets(FrontendPage* page) __asm__("FUN_003ce260");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendPage_ResetSelectionWidgets(FrontendPage* page) {
    typedef s64 (*IsAWidgetFn)(CFrontendWidget*, void*);
    typedef void (*ResetWidgetFn)(CFrontendWidget*);
    u32 i = 0;
    if (static_cast<u32>(page->m_ppChildrenEnd - page->m_ppChildrenBegin) != 0) {
        do {
            CFrontendWidget* widget = page->m_ppChildrenBegin[i];
            CFrontendWidget* matched = NULL;
            if (widget != NULL) {
                if (((IsAWidgetFn)widget->m_vtable[0xC / 4])(widget, gFrontend2_0047FA50) != 0) {
                    matched = widget;
                }
            }
            if (matched != NULL) {
                ((ResetWidgetFn)matched->m_vtable[0x38 / 4])(matched);
            }
            i++;
        } while (i < static_cast<u32>(page->m_ppChildrenEnd - page->m_ppChildrenBegin));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003ce260);
#endif

void FrontendPage_FocusDefaultWidget(FrontendPage* page)
    __asm__("FUN_003ce330");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FrontendPage_FocusDefaultWidget(FrontendPage* page) {
    typedef void (*FocusFn)(CFrontendWidget*, s32);
    CFrontendWidget* item = static_cast<CFrontendWidget*>(
        Frontend2Fn_003ce150(page, &page->m_sSubName));
    page->m_pFocusedItem = item;
    ((FocusFn)item->m_vtable[0x3C / 4])(item, 6);
}
#else
void FUN_003ce330(u8* self) {
    u8* obj = (u8*)Frontend2Fn_003ce150(self, self + 0x1C);
    *(void**)(self + 0x3C) = obj;
    ((void (*)(void*, s32))(*(void***)(obj + 0x28))[0x3C / 4])(obj, 6);
}
#endif

void FrontendPage_FocusWidgetByName(FrontendPage* page, FXString* name)
    __asm__("FUN_003ce370");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendPage_FocusWidgetByName(FrontendPage* page, FXString* name) {
    page->m_pFocusedItem = static_cast<CFrontendWidget*>(
        Frontend2Fn_003ce150(page, name));
    char* ptr = name->m_pBegin;
    if (ptr != NULL) {
        u32 size = static_cast<u32>(name->m_pCap - ptr);
        if (size >= 0x101) {
            FreeMemory(ptr);
        } else {
            StlPoolFree(ptr, size);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003ce370);
#endif

void FrontendPage_AddWidget(FrontendPage* page, CFrontendWidget* widget)
    __asm__("FUN_003ce3d8");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendPage_AddWidget(FrontendPage* page, CFrontendWidget* widget) {
    if (page->m_ppChildrenEnd != page->m_ppChildrenCap) {
        if (page->m_ppChildrenEnd != NULL) {
            *page->m_ppChildrenEnd = widget;
        }
        page->m_ppChildrenEnd++;
        return;
    }

    u32 count = static_cast<u32>(page->m_ppChildrenEnd - page->m_ppChildrenBegin);
    u32 newCount = count + (count != 0 ? count : 1);
    u32 bytes = newCount * sizeof(CFrontendWidget*);
    CFrontendWidget** newBuf;
    if (bytes == 0) {
        newBuf = NULL;
    } else if (bytes < 0x101) {
        newBuf = static_cast<CFrontendWidget**>(StlPoolAlloc(bytes));
    } else {
        newBuf = static_cast<CFrontendWidget**>(AllocMemory(bytes));
    }

    CFrontendWidget** oldBegin = page->m_ppChildrenBegin;
    CFrontendWidget** newFinish;
    if (page->m_ppChildrenEnd == oldBegin) {
        newFinish = newBuf;
    } else {
        u32 oldBytes = static_cast<u32>(page->m_ppChildrenEnd - oldBegin) *
                       sizeof(CFrontendWidget*);
        newFinish = static_cast<CFrontendWidget**>(
            MemMoveBytes(newBuf, oldBegin, oldBytes)) +
            (oldBytes / sizeof(CFrontendWidget*));
    }
    *newFinish = widget;
    newFinish++;

    if (oldBegin != NULL) {
        u32 oldSize = static_cast<u32>(page->m_ppChildrenCap - oldBegin) *
                      sizeof(CFrontendWidget*);
        if (oldSize < 0x101) {
            StlPoolFree(oldBegin, oldSize);
        } else {
            FreeMemory(oldBegin);
        }
    }
    page->m_ppChildrenBegin = newBuf;
    page->m_ppChildrenCap = newBuf + newCount;
    page->m_ppChildrenEnd = newFinish;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003ce3d8);
#endif

#ifdef NON_MATCHING
extern void* gFrontend2_00490020[] __asm__("D_00490020");

TiXmlDocument* Frontend2Fn_00388308(TiXmlDocument* self, const char* documentName) __asm__("FUN_00388308");
s32 Frontend2Fn_003883a8(TiXmlDocument* self, void* encoding) __asm__("FUN_003883a8");
TiXmlElement* Frontend2Fn_00387bc8(TiXmlNode* self) __asm__("FUN_00387bc8");
TiXmlNode* Frontend2Fn_00387ad0(TiXmlNode* self, const char* value) __asm__("FUN_00387ad0");
TiXmlNode* Frontend2Fn_00387c38(TiXmlNode* self, const char* value) __asm__("FUN_00387c38");
const char* Frontend2Fn_00387e40(TiXmlElement* self, const char* name) __asm__("FUN_00387e40");
void Frontend2Fn_003e29f8(FXString* out, s32 token, s32 unk) __asm__("FUN_003e29f8");
s32 StrCaseCmp(const char* a, const char* b) __asm__("FUN_00461b00");
s32 ParseIntStr(const char* str) __asm__("FUN_004605f0");
u32 StrLen(const char* str) __asm__("FUN_0045d680");
void* MemCpy(void* dst, const void* src, u32 size) __asm__("FUN_0045ce10");
void Frontend2Fn_00470f88(void* str) __asm__("FUN_00470f88");
void Frontend2Fn_00476180(TiXmlString* str) __asm__("FUN_00476180");
void Frontend2Fn_00387930(TiXmlNode* self, u32 flags) __asm__("FUN_00387930");
CFrontendWidget* Frontend2Fn_002f0768(void* mem) __asm__("FUN_002f0768");
CFrontendWidget* Frontend2Fn_002ab508(void* mem) __asm__("FUN_002ab508");
CFrontendWidget* Frontend2Fn_001aad80(void* mem) __asm__("FUN_001aad80");
CFrontendWidget* Frontend2Fn_001568f8(void* mem) __asm__("FUN_001568f8");
CFrontendWidget* Frontend2Fn_0042db68(void* mem) __asm__("FUN_0042db68");
CFrontendWidget* Frontend2Fn_0026b678(void* mem) __asm__("FUN_0026b678");
CFrontendWidget* Frontend2Fn_0043f988(void* mem) __asm__("FUN_0043f988");
CFrontendWidget* Frontend2Fn_0042d508(void* mem) __asm__("FUN_0042d508");
CFrontendWidget* Frontend2Fn_00262f78(void* mem) __asm__("FUN_00262f78");
CFrontendWidget* Frontend2Fn_00107438(void* mem, u32 slot) __asm__("FUN_00107438");
CFrontendWidget* Frontend2Fn_00107a00(void* mem) __asm__("FUN_00107a00");
CFrontendWidget* Frontend2Fn_00107a60(void* mem) __asm__("FUN_00107a60");
CFrontendWidget* Frontend2Fn_00107ac0(void* mem) __asm__("FUN_00107ac0");
CFrontendWidget* Frontend2Fn_001a8268(void* mem) __asm__("FUN_001a8268");

static inline void FXString_Free(FXString* str) {
    if (str->m_pBegin != NULL) {
        u32 size = (u32)(str->m_pCap - str->m_pBegin);
        if (size < 0x101) {
            StlPoolFree(str->m_pBegin, size);
        } else {
            FreeMemory(str->m_pBegin);
        }
    }
}

static inline void FXString_Assign(FXString* str, const char* src, u32 len) {
    char* begin = str->m_pBegin;
    char* end = str->m_pEnd;
    u32 oldLen = (u32)(end - begin);

    if (oldLen >= len) {
        if (len != 0) {
            MemCpy(begin, src, len);
        }
        char* newEnd = begin + len;
        if (newEnd != end) {
            MemMoveBytes(newEnd, end, 1);
            str->m_pEnd = newEnd;
        }
        return;
    }

    if (oldLen != 0) {
        MemCpy(begin, src, oldLen);
    }
    const char* srcCur = src + oldLen;
    const char* srcEnd = src + len;
    if (srcCur == srcEnd) {
        return;
    }

    u32 remaining = (u32)(srcEnd - srcCur);
    if (remaining > 0xFFFFFFFEU || oldLen > 0xFFFFFFFEU - remaining) {
        Frontend2Fn_00470f88(str);
    }

    if ((u32)(str->m_pCap - str->m_pBegin) - 1 < oldLen + remaining) {
        u32 maxGrow = (remaining > oldLen) ? remaining : oldLen;
        u32 newCap = oldLen + maxGrow + 1;
        char* newBuf;
        if (newCap == 0) {
            newBuf = NULL;
        } else if (newCap < 0x101) {
            newBuf = (char*)StlPoolAlloc(newCap);
        } else {
            newBuf = (char*)AllocMemory((s32)newCap);
        }

        char* writePos = newBuf;
        if (str->m_pEnd != str->m_pBegin) {
            u32 curLen = (u32)(str->m_pEnd - str->m_pBegin);
            writePos = (char*)MemMoveBytes(newBuf, str->m_pBegin, (s32)curLen) + curLen;
        }
        if (srcCur != srcEnd) {
            u32 rem = (u32)(srcEnd - srcCur);
            writePos = (char*)MemMoveBytes(writePos, srcCur, (s32)rem) + rem;
        }
        *writePos = '\0';

        if (str->m_pBegin != NULL) {
            u32 oldCap = (u32)(str->m_pCap - str->m_pBegin);
            if (oldCap < 0x101) {
                StlPoolFree(str->m_pBegin, oldCap);
            } else {
                FreeMemory(str->m_pBegin);
            }
        }
        str->m_pEnd = writePos;
        str->m_pCap = newBuf + newCap;
        str->m_pBegin = newBuf;
    } else {
        char* oldEnd = str->m_pEnd;
        char* srcNext = (char*)srcCur + 1;
        if (srcEnd != srcNext) {
            MemMoveBytes(oldEnd + 1, srcNext, (s32)(srcEnd - srcNext));
            oldEnd = str->m_pEnd;
        }
        oldEnd[remaining] = '\0';
        *oldEnd = *srcCur;
        str->m_pEnd = oldEnd + remaining;
    }
}

static inline void DestroyFrontendXmlDocument(TiXmlDocument* doc) {
    doc->node.base.vtbl = gFrontend2_00490020;
    Frontend2Fn_00476180(&doc->errorDesc);
    Frontend2Fn_00387930(&doc->node, 2);
}

// Logic-verified against SLUS_215.90
s32 FrontendPage_LoadFromXml(FrontendPage* page, const char* path) {
    typedef void (*WidgetLoadXmlFn)(CFrontendWidget*, TiXmlNode*);

    TiXmlDocument doc;
    FXString key;
    TiXmlNode* root;
    TiXmlNode* node;
    TiXmlNode* container;
    TiXmlNode* customNode;
    TiXmlNode* typeNode;
    const char* attr;
    const char* attr2;
    const char* typeName;
    const char* customType;
    CFrontendWidget* widget;
    s32 value;

    Frontend2Fn_00388308(&doc, path);
    while (Frontend2Fn_003883a8(&doc, NULL) == 0) {
    }
    root = reinterpret_cast<TiXmlNode*>(Frontend2Fn_00387bc8(&doc.node));

    Frontend2Fn_003e29f8(&key, 0x83, 0);
    node = Frontend2Fn_00387ad0(root, key.m_pBegin);
    FXString_Free(&key);
    if (node == NULL) {
        goto fail;
    }

    Frontend2Fn_003e29f8(&key, 0xAD, 0);
    attr = Frontend2Fn_00387e40(reinterpret_cast<TiXmlElement*>(node), key.m_pBegin);
    FXString_Assign(&page->m_sName, attr, StrLen(attr));
    FXString_Free(&key);

    Frontend2Fn_003e29f8(&key, 0x82, 0);
    node = Frontend2Fn_00387ad0(root, key.m_pBegin);
    FXString_Free(&key);
    if (node == NULL) {
        goto fail;
    }

    Frontend2Fn_003e29f8(&key, 0xB1, 0);
    attr = Frontend2Fn_00387e40(reinterpret_cast<TiXmlElement*>(node), key.m_pBegin);
    page->m_nWidth = static_cast<u32>(ParseIntStr(attr));
    FXString_Free(&key);

    Frontend2Fn_003e29f8(&key, 0xB2, 0);
    attr = Frontend2Fn_00387e40(reinterpret_cast<TiXmlElement*>(node), key.m_pBegin);
    page->m_nHeight = static_cast<u32>(ParseIntStr(attr));
    FXString_Free(&key);

    Frontend2Fn_003e29f8(&key, 0x84, 0);
    node = Frontend2Fn_00387ad0(root, key.m_pBegin);
    FXString_Free(&key);
    if (node == NULL) {
        goto fail;
    }

    Frontend2Fn_003e29f8(&key, 0xAD, 0);
    attr = Frontend2Fn_00387e40(reinterpret_cast<TiXmlElement*>(node), key.m_pBegin);
    FXString_Assign(&page->m_sSubName, attr, StrLen(attr));
    FXString_Free(&key);

    Frontend2Fn_003e29f8(&key, 0xAB, 0);
    node = Frontend2Fn_00387ad0(root, key.m_pBegin);
    FXString_Free(&key);
    if (node != NULL) {
        value = 0;
        Frontend2Fn_003e29f8(&key, 0xAD, 0);
        attr = Frontend2Fn_00387e40(reinterpret_cast<TiXmlElement*>(node), key.m_pBegin);
        FXString_Free(&key);
        if (attr != NULL) {
            Frontend2Fn_003e29f8(&key, 0xAD, 0);
            attr2 = Frontend2Fn_00387e40(reinterpret_cast<TiXmlElement*>(node), key.m_pBegin);
            value = ParseIntStr(attr2);
            FXString_Free(&key);
        }
        page->m_nUnk44 = value;
    }

    Frontend2Fn_003e29f8(&key, 0xAC, 0);
    node = Frontend2Fn_00387ad0(root, key.m_pBegin);
    FXString_Free(&key);
    if (node != NULL) {
        value = 0;
        Frontend2Fn_003e29f8(&key, 0xAD, 0);
        attr = Frontend2Fn_00387e40(reinterpret_cast<TiXmlElement*>(node), key.m_pBegin);
        FXString_Free(&key);
        if (attr != NULL) {
            Frontend2Fn_003e29f8(&key, 0xAD, 0);
            attr2 = Frontend2Fn_00387e40(reinterpret_cast<TiXmlElement*>(node), key.m_pBegin);
            value = ParseIntStr(attr2);
            FXString_Free(&key);
        }
        page->m_nUnk48 = value;
    }

    Frontend2Fn_003e29f8(&key, 0x85, 0);
    container = Frontend2Fn_00387ad0(root, key.m_pBegin);
    FXString_Free(&key);
    if (container == NULL) {
        goto success;
    }

    do {
        Frontend2Fn_003e29f8(&key, 0x86, 0);
        typeNode = Frontend2Fn_00387ad0(container, key.m_pBegin);
        FXString_Free(&key);
        typeNode = typeNode->firstChild;
        typeName = typeNode->value.m_cap
                       ? typeNode->value.m_data
                       : reinterpret_cast<const char*>(gFrontend2_004BDD10);

        widget = NULL;
        if (StrCaseCmp(typeName, reinterpret_cast<const char*>(gFrontend2_004BDEA8)) == 0) {
            widget = Frontend2Fn_002f0768(AllocMemory(0xF0));
        } else if (StrCaseCmp(typeName, reinterpret_cast<const char*>(gFrontend2_004BDEC0)) == 0) {
            widget = Frontend2Fn_002ab508(AllocMemory(0xEC));
        } else if (StrCaseCmp(typeName, reinterpret_cast<const char*>(gFrontend2_004BDED8)) == 0) {
            widget = Frontend2Fn_001aad80(AllocMemory(0x100));
        } else if (StrCaseCmp(typeName, reinterpret_cast<const char*>(gFrontend2_004BDEE8)) == 0) {
            widget = Frontend2Fn_001568f8(AllocMemory(0x12C));
        } else if (StrCaseCmp(typeName, reinterpret_cast<const char*>(gFrontend2_004BDEF8)) == 0) {
            widget = Frontend2Fn_0042db68(AllocMemory(0x14C));
        } else if (StrCaseCmp(typeName, reinterpret_cast<const char*>(gFrontend2_004BDF10)) == 0) {
            Frontend2Fn_003e29f8(&key, 0xAA, 0);
            customNode = Frontend2Fn_00387ad0(container, key.m_pBegin);
            FXString_Free(&key);
            Frontend2Fn_003e29f8(&key, 0xAD, 0);
            customType = Frontend2Fn_00387e40(reinterpret_cast<TiXmlElement*>(customNode), key.m_pBegin);
            FXString_Free(&key);
            if (StrCaseCmp(customType, reinterpret_cast<const char*>(gFrontend2_004BDF20)) == 0) {
                widget = Frontend2Fn_0026b678(AllocMemory(0x114));
            } else if (StrCaseCmp(customType, reinterpret_cast<const char*>(gFrontend2_004BDF30)) == 0) {
                widget = Frontend2Fn_0043f988(AllocMemory(0x134));
            } else if (StrCaseCmp(customType, reinterpret_cast<const char*>(gFrontend2_004BDF48)) == 0) {
                widget = Frontend2Fn_0042d508(AllocMemory(0xDC));
            } else if (StrCaseCmp(customType, reinterpret_cast<const char*>(gFrontend2_004BDF60)) == 0) {
                widget = Frontend2Fn_00262f78(AllocMemory(0xFC));
            } else if (StrCaseCmp(customType, reinterpret_cast<const char*>(gFrontend2_004BDF78)) == 0) {
                widget = Frontend2Fn_00107438(AllocMemory(0xE0), 1);
            } else if (StrCaseCmp(customType, reinterpret_cast<const char*>(gFrontend2_004BDF90)) == 0) {
                widget = Frontend2Fn_00107438(AllocMemory(0xE0), 2);
            } else if (StrCaseCmp(customType, reinterpret_cast<const char*>(gFrontend2_004BDFA8)) == 0) {
                widget = Frontend2Fn_00107438(AllocMemory(0xE0), 3);
            } else if (StrCaseCmp(customType, reinterpret_cast<const char*>(gFrontend2_004BDFC0)) == 0) {
                widget = Frontend2Fn_00107438(AllocMemory(0xE0), 4);
            } else if (StrCaseCmp(customType, reinterpret_cast<const char*>(gFrontend2_004BDFD8)) == 0) {
                widget = Frontend2Fn_00107438(AllocMemory(0xE0), 5);
            } else if (StrCaseCmp(customType, reinterpret_cast<const char*>(gFrontend2_004BDFF0)) == 0) {
                widget = Frontend2Fn_00107438(AllocMemory(0xE0), 6);
            } else if (StrCaseCmp(customType, reinterpret_cast<const char*>(gFrontend2_004BE008)) == 0) {
                widget = Frontend2Fn_00107438(AllocMemory(0xE0), 7);
            } else if (StrCaseCmp(customType, reinterpret_cast<const char*>(gFrontend2_004BE020)) == 0) {
                widget = Frontend2Fn_00107438(AllocMemory(0xE0), 8);
            } else if (StrCaseCmp(customType, reinterpret_cast<const char*>(gFrontend2_004BE038)) == 0) {
                widget = Frontend2Fn_00107a00(AllocMemory(0xE0));
            } else if (StrCaseCmp(customType, reinterpret_cast<const char*>(gFrontend2_004BE050)) == 0) {
                widget = Frontend2Fn_00107a60(AllocMemory(0xE0));
            } else if (StrCaseCmp(customType, reinterpret_cast<const char*>(gFrontend2_004BE068)) == 0) {
                widget = Frontend2Fn_00107ac0(AllocMemory(0xE0));
            } else if (StrCaseCmp(customType, reinterpret_cast<const char*>(gFrontend2_004BE088)) == 0) {
                widget = Frontend2Fn_001a8268(AllocMemory(0x194));
            }
        }

        if (widget != NULL) {
            ((WidgetLoadXmlFn)widget->m_vtable[0x24 / 4])(widget, container);
            FrontendPage_AddWidget(page, widget);
        }

        Frontend2Fn_003e29f8(&key, 0x85, 0);
        container = Frontend2Fn_00387c38(container, key.m_pBegin);
        FXString_Free(&key);
    } while (container != NULL);

success:
    DestroyFrontendXmlDocument(&doc);
    return 1;

fail:
    DestroyFrontendXmlDocument(&doc);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003ce550);
#endif

void FrontendPage_InitWidgets(FrontendPage* page) __asm__("FUN_003cf4e0");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendPage_InitWidgets(FrontendPage* page) {
    typedef void (*InitWidgetFn)(CFrontendWidget*);
    u32 count = static_cast<u32>(page->m_ppChildrenEnd - page->m_ppChildrenBegin);
    for (u32 i = 0; i < count; i++) {
        CFrontendWidget* widget = page->m_ppChildrenBegin[i];
        ((InitWidgetFn)widget->m_vtable[0x28 / 4])(widget);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cf4e0);
#endif

void Frontend2Fn_003cf570(CMenuWidget* self, s32 value) {
    if ((u32)(value - 2) < 2)
        self->m_nState = value;
}

void FrontendPage_ShutdownWidgets(FrontendPage* page) __asm__("FUN_003cf588");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendPage_ShutdownWidgets(FrontendPage* page) {
    typedef void (*ShutdownWidgetFn)(CFrontendWidget*);
    u32 count = static_cast<u32>(page->m_ppChildrenEnd - page->m_ppChildrenBegin);
    for (u32 i = 0; i < count; i++) {
        CFrontendWidget* widget = page->m_ppChildrenBegin[i];
        ((ShutdownWidgetFn)widget->m_vtable[0x20 / 4])(widget);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cf588);
#endif

FrontendEffect* FrontendEffect_Reset(FrontendEffect* self) __asm__("FUN_003cf618");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
FrontendEffect* FrontendEffect_Reset(FrontendEffect* self) {
    self->m_nFlags04 = (self->m_nFlags04 & 0xFFFFFEC0U) | 0xC0U;
    self->m_nUnk02 = 0xFFFF;
    self->m_pVtable08 = reinterpret_cast<void**>(gFrontend2_00491718);
    self->m_nFlags50 = (self->m_nFlags50 & 0xFFFFFEE3FFFFFFFFULL) | 0x300000000ULL;
    self->m_nUnk00 = 0xFFFF;
    self->m_fUnk0C = 0.0f;
    self->m_fUnk10 = 0.0f;
    self->m_pEntity = NULL;
    self->m_pField1C = NULL;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cf618);
#endif

FrontendEffect* FrontendEffect_Init(FrontendEffect* self, CEntity* entity)
    __asm__("FUN_003cf700");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
FrontendEffect* FrontendEffect_Init(FrontendEffect* self, CEntity* entity) {
    typedef void (*RefreshFn)(FrontendEffect*);
    self->m_nFlags04 = (self->m_nFlags04 & 0xFFFFFEC0U) | 0xC0U;
    self->m_nUnk02 = 0xFFFF;
    self->m_pVtable08 = reinterpret_cast<void**>(gFrontend2_00491718);
    self->m_nFlags50 = (self->m_nFlags50 & 0xFFFFFEEBFFFFFFFFULL) | 0x300000000ULL;
    self->m_nUnk00 = 0xFFFF;
    self->m_fUnk0C = 0.0f;
    self->m_fUnk10 = 0.0f;
    self->m_pEntity = NULL;
    self->m_pField1C = NULL;
    if (entity != NULL) {
        ((RefreshFn)self->m_pVtable08[0x20 / 4])(self);
        self->m_pEntity = entity;
        FrontendEffect_SyncFromEntity(self);
        if (self->m_pEntity != NULL) {
            CEntity_RegisterReference(self->m_pEntity, reinterpret_cast<void**>(&self->m_pEntity));
        }
    }
    FrontendEffect_SyncFromEntity(self);
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cf700);
#endif

INCLUDE_ASM("asm/nonmatchings/frontend2", func_003CF838);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendEffect_SyncFromEntity(FrontendEffect* self) {
    CEntity* entity = self->m_pEntity;
    CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[entity->m_nModelIndex];
    f32 radius = modelInfo->GetColModel()->m_boundSphere.m_fRadius;
    self->m_fRadius50 = radius;
    u64 type = entity->m_nFlags & 0xE;
    if (type == 6) {
        self->m_nFlags50 |= 0x800000000ULL;
        self->m_fRadius50 = radius * 0.3f;
    } else if (type == 4) {
        self->m_nFlags50 |= 0x800000000ULL;
        self->m_fRadius50 = radius * 0.8f;
    } else {
        self->m_fRadius50 = radius;
        self->m_nFlags50 &= ~0x800000000ULL;
    }
    self->m_vecPos = self->m_pEntity->GetPosition();
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cf8a8);
#endif

void FrontendEffect_Destroy(FrontendEffect* self, u64 flags)
    __asm__("FUN_003cf9d8");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendEffect_Destroy(FrontendEffect* self, u64 flags) {
    self->m_pVtable08 = reinterpret_cast<void**>(gFrontend2_00491718);
    if (self->m_pEntity != NULL) {
        CleanUpOldReference(self->m_pEntity, reinterpret_cast<void*>(&self->m_pEntity));
    }
    if (self->m_pField1C != NULL) {
        CleanUpOldReference(self->m_pField1C, reinterpret_cast<void*>(&self->m_pField1C));
    }
    self->m_nFlags50 &= ~0x8000000000ULL;
    self->m_fTimer20 = 90000000.0f;
    self->m_pVtable08 = reinterpret_cast<void**>(gFrontend2_00491E78);
    self->m_pField1C = NULL;
    if (flags & 1) {
        FreeMemory(self);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cf9d8);
#endif

CVectorPad* FrontendEffect_GetPosition(CVectorPad* out, FrontendEffect* self)
    __asm__("FUN_003cfa80");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CVectorPad* FrontendEffect_GetPosition(CVectorPad* out, FrontendEffect* self) {
    Frontend2Fn_003cfae0(self);
    *out = self->m_vec30;
    return out;
}
#else
CVectorPad* FUN_003cfa80(CVectorPad* out, CMenuWidget* self) {
    Frontend2Fn_003cfae0(self);
    CVectorPad* vec = (CVectorPad*)((char*)self + 0x30);
    out->x = vec->x;
    out->y = vec->y;
    out->z = vec->z;
    out->pad = vec->pad;
    return out;
}
#endif
__asm__(".balign 8\n");

void FrontendEffect_UpdatePosition(FrontendEffect* self) __asm__("FUN_003cfae0");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FrontendEffect_UpdatePosition(FrontendEffect* self) {
    typedef void (*GetVelocityFn)(CVectorPad*, FrontendEffect*);
    CVectorPad vec;
    if (self->m_nFlags50 & 0x200000000ULL) {
        if (self->m_nFlags50 & 0x100000000ULL) {
            if (self->m_pEntity != NULL) {
                self->m_vec30 = self->m_pEntity->GetPosition();
                if (self->m_nFlags50 & 0x400000000ULL) {
                    f32 f0 = self->m_fUnk0C;
                    f32 f1 = self->m_fUnk10;
                    const CMatrix& mat = self->m_pEntity->m_matrix;
                    vec.x = mat.right.x * f0 + mat.up.x * f1;
                    vec.y = mat.right.y * f0 + mat.up.y * f1;
                    vec.z = mat.right.z * f0 + mat.up.z * f1;
                    self->m_vec30.x += vec.x;
                    self->m_vec30.y += vec.y;
                    self->m_vec30.z += vec.z;
                }
            }
            self->m_nFlags50 &= ~0x100000000ULL;
        }
        if (self->m_nFlags50 & 0x1000000000ULL) {
            ((GetVelocityFn)self->m_pVtable08[4])(&vec, self);
            self->m_vec30.x += vec.x + vec.x;
            self->m_vec30.y += vec.y + vec.y;
            self->m_vec30.z += vec.z + vec.z;
        }
        Frontend2Fn_0040d678(&self->m_vec30, self->m_pad18);
        self->m_nFlags50 &= ~0x200000000ULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cfae0);
#endif

u8* Frontend2Fn_003CFCD0(u8* dst, u8* src) {
    __builtin_memcpy(dst, src + 0xC, 8);
    return dst;
}

CVectorPad* FrontendEffect_GetEntityVelocity(CVectorPad* out, FrontendEffect* self)
    __asm__("func_003CFCE8");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CVectorPad* FrontendEffect_GetEntityVelocity(CVectorPad* out, FrontendEffect* self) {
    CPhysical* ent = static_cast<CPhysical*>(self->m_pEntity);
    if (ent != NULL && (self->m_nFlags50 & 0x800000000ULL)) {
        *out = ent->m_vecMoveSpeed;
    } else {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    }
    return out;
}
#else
CVectorPad* func_003CFCE8(CVectorPad* out, CMenuWidget* self) {
    u8* p = (u8*)self->m_pUnk14;
    if (p != NULL && (self->m_nFlags & 0x800000000ULL)) {
        CVectorPad* vec = (CVectorPad*)(p + 0x140);
        out->x = vec->x;
        out->y = vec->y;
        out->z = vec->z;
        out->pad = vec->pad;
    } else {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    }
    return out;
}
#endif
__asm__(".balign 8\n");

f32 Frontend2Fn_003cfd48(CMenuWidget* self) {
    return self->m_fValue;
}

u32 Frontend2Fn_003cfd50(CMenuWidget* self) {
    Frontend2Fn_003cfae0(self);
    return self->m_nId;
}

void Frontend2Fn_003cfd78(CMenuWidget* self) {
    self->m_nFlags |= 0x100000000ULL;
    self->m_nFlags |= 0x200000000ULL;
}
__asm__(".balign 8\n");

u32 FrontendEffect_TestCollision(FrontendEffect* self, FrontendEffect* other, u32* outFlag)
    __asm__("FUN_003cfda0");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u32 FrontendEffect_TestCollision(FrontendEffect* self, FrontendEffect* other, u32* outFlag) {
    typedef void (*GetEffectPosFn)(CVectorPad*, FrontendEffect*);
    typedef f32 (*GetEffectRadiusFn)(FrontendEffect*);
    typedef void (*RefreshEffectFn)(FrontendEffect*);
    *outFlag = 0;
    if (((other->m_nFlags04 & 0xC0U) >> 6) == ((self->m_nFlags04 & 0xC0U) >> 6)) {
        if (other->m_pEntity == self->m_pEntity) {
            CVectorPad posOther;
            CVectorPad posSelf;
            ((GetEffectPosFn)other->m_pVtable08[0x3C / 4])(&posOther, other);
            ((GetEffectPosFn)self->m_pVtable08[0x3C / 4])(&posSelf, self);
            if (posOther.x == posSelf.x && posOther.y == posSelf.y) {
                *outFlag = 1;
                return 1;
            }
        }

        FrontendColLine colLine;
        f32 radius =
            ((GetEffectRadiusFn)self->m_pVtable08[0x14 / 4])(self);
        colLine.m_fRadius70 = radius;
        colLine.m_pStart = NULL;
        colLine.m_pEnd = NULL;
        colLine.m_nFlags70 = (colLine.m_nFlags70 & ~0x400000000ULL) | 0x800000000ULL;
        Frontend2Fn_004727f0(&colLine);
        Frontend2Fn_00472790(&colLine, self);
        if (colLine.m_pEnd != other) {
            Frontend2Fn_004727f0(&colLine);
            colLine.m_pEnd = other;
        }
        colLine.m_nFlags70 = (colLine.m_nFlags70 & ~0x400000000ULL) | 0x400000000ULL;

        if (Frontend2Fn_00396e00(&colLine) < gFrontend2_004C79E4) {
            FrontendEffect* hit =
                reinterpret_cast<FrontendEffect*>(Frontend2Fn_0040d648(self));
            hit->m_nFlags04 &= ~2U;

            CEntity* otherEntity = other->m_pEntity;
            if (self->m_pEntity != otherEntity) {
                if (self->m_pEntity != NULL) {
                    CleanUpOldReference(self->m_pEntity,
                                 reinterpret_cast<void*>(&self->m_pEntity));
                }
                ((RefreshEffectFn)self->m_pVtable08[0x20 / 4])(self);
                self->m_pEntity = otherEntity;
                FrontendEffect_SyncFromEntity(self);
                if (self->m_pEntity != NULL) {
                    CEntity_RegisterReference(self->m_pEntity,
                                 reinterpret_cast<void**>(&self->m_pEntity));
                }
            }
            CVectorPad posOther;
            ((GetEffectPosFn)other->m_pVtable08[0x3C / 4])(&posOther, other);
            ((RefreshEffectFn)self->m_pVtable08[0x20 / 4])(self);
            self->m_nFlags50 |= 0x400000000ULL;
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cfda0);
#endif

void FrontendEffect_Clear(FrontendEffect* self) __asm__("FUN_003cffc0");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendEffect_Clear(FrontendEffect* self) {
    typedef void (*GetVelocityFn)(CVectorPad*, FrontendEffect*);
    if (self->m_nFlags04 & 1) {
        Frontend2Fn_0040d718();
        CVectorPad vec;
        ((GetVelocityFn)self->m_pVtable08[4])(&vec, self);
        if (vec.MagnitudeSqr() > 0.0f) {
            FrontendEffect* other =
                reinterpret_cast<FrontendEffect*>(Frontend2Fn_0040d648(self));
            if (other != NULL) {
                other->m_nFlags04 = (other->m_nFlags04 & ~2U) | 0x10;
            }
            self->m_nFlags04 = (self->m_nFlags04 & ~2U) | 0x10;
        }
    }
    if (self->m_pField1C != NULL) {
        CleanUpOldReference(self->m_pField1C,
                     reinterpret_cast<void*>(&self->m_pField1C));
    }
    self->m_pField1C = NULL;
    self->m_fTimer20 = 90000000.0f;
    self->m_nFlags50 &= ~0x8000000000ULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cffc0);
#endif

void FrontendEffect_ClearCheckState(FrontendEffect*, FrontendColLine*,
                                    FrontendCheckState* state) __asm__("func_003D00D0");
#ifdef NON_MATCHING
void FrontendEffect_ClearCheckState(FrontendEffect*, FrontendColLine*,
                                    FrontendCheckState* state) {
    state->m_nState = 0;
}
#else
void func_003D00D0(void*, void*, u32* out) {
    out[1] = 0;
}
#endif

void FrontendEffect_CheckTarget(FrontendEffect* self, FrontendColLine* colLine,
                                FrontendCheckState* state) __asm__("FUN_003d00d8");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendEffect_CheckTarget(FrontendEffect* self, FrontendColLine* colLine,
                                FrontendCheckState* state) {
    typedef void (*RefreshEffectFn)(FrontendEffect*);
    ((RefreshEffectFn)self->m_pVtable08[0x14 / 4])(self);

    if ((colLine->m_pEnd->m_nFlags04 & 0xC0U) == 0x40U) {
        struct AvoidanceRayResult {
            u8 m_pad00[0x40];
            u64 m_nFlags40;
        };
        AvoidanceRayResult* hit = reinterpret_cast<AvoidanceRayResult*>(
            Frontend2Fn_00396bc0(colLine->m_fRadius70, colLine));
        if ((hit->m_nFlags40 & 0x100000000ULL) == 0) {
            state->m_nState = 1;
            colLine->m_pStart->m_nFlags04 &= ~2U;
            return;
        }
    }
    if (state->m_nState < 2) {
        return;
    }
    f32 lineLength = Frontend2Fn_00396e00(colLine);
    f32 targetDistance = Frontend2Fn_0017bac8(state->m_pTarget, self);
    if (lineLength < targetDistance) {
        if (Frontend2Fn_0017ad90(state->m_pTarget, colLine->m_pEnd) != 0 &&
            Frontend2Fn_0017ad48(state->m_pTarget, colLine->m_pStart) != 0) {
            state->m_nState = 4;
            return;
        }
        if (Frontend2Fn_0017b800(state->m_pTarget) != 0) {
            if (Frontend2Fn_0017ad48(state->m_pTarget, self) == 0) {
                return;
            }
            state->m_nState = 1;
            return;
        }
    }
    if (Frontend2Fn_0017ad90(state->m_pTarget, colLine->m_pEnd) == 0) {
        if (((state->m_pTarget->m_nFlags24 >> 5) & 0xF) != 0 &&
            Frontend2Fn_0017ace8(state->m_pTarget, self) != 0) {
            state->m_nState = 0;
        }
        Frontend2Fn_0040d740(self, colLine, state);
    } else {
        state->m_nState = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d00d8);
#endif

u64 FrontendEffect_ReturnZero() __asm__("func_003D0258");
#ifdef NON_MATCHING
u64 FrontendEffect_ReturnZero() {
    return 0;
}
#else
u64 FrontendEffect_ReturnZero() {
    return 0;
}
#endif

INCLUDE_ASM("asm/nonmatchings/frontend2", func_003D0260);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
bool Frontend2Fn_003d0370(CVehicle* veh) {
    return veh == NULL || ((((s64)veh->m_nFlags << 28) >> 32) & 0x1F) == 5 || (veh->m_nFlags268 & 0x400) != 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d0370);
#endif

u64 CRunningScript_CreateCar(CRunningScript* script) __asm__("FUN_003d03b0");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u64 CRunningScript_CreateCar(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, params);
    s32 model = params[0].i;
    CVehicle* veh;

    if (CModelInfo::IsBoatModel(model)) {
        veh = Frontend2Fn_0019c200(CVehicle_NewFromPool(0x4A0), model, 2);

        f32 x = params[1].f;
        f32 y = params[2].f;
        f32 z = params[3].f;
        if (z == -100.0f || z <= -250.0f) {
            z = CWorld_FindGroundZForCoord(x, y);
        }
        z += veh->GetDistanceFromCentreOfMassToBaseOfModel();

        veh->m_matrix.pos.x = x;
        veh->m_matrix.pos.y = y;
        veh->m_matrix.pos.z = z;
        CVectorPad pos(x, y, z);
        CTheScripts_ClearSpaceForMissionEntity(&pos, veh, script);

        veh->m_nFlags = (veh->m_nFlags & ~0x1F0ULL) | 0x40ULL;
        veh->m_nFlags260 |= 0x80000000000ULL;
        veh->AutoPilot.m_fMaxTrafficSpeed = 20.0f;
        veh->AutoPilot.m_nCruiseSpeed = 20;
        veh->AutoPilot.m_nCarMission = MISSION_NONE;
        veh->AutoPilot.m_nTempAction = TEMPACT_NONE;
        if (script->m_bIsMissionScript) {
            veh->m_nFlags |= 0x80000000000ULL;
        }

        CWorld_Add(veh);
        params[0].i = CPool_GetIndex(ms_pVehiclePool, veh);
        CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    } else {
        if (CModelInfo::IsPlaneModel(model)) {
            veh = CBike_Construct(CVehicle_NewFromPool(0x6C0), model, 2);
            reinterpret_cast<CBike*>(veh)->BikeFlags64() |= 0x200000000ULL;
        } else if (CModelInfo::IsBmxModel(model)) {
            veh = CBmx_Construct(CVehicle_NewFromPool(0x6F0), model, 2);
            reinterpret_cast<CBike*>(veh)->BikeFlags64() |= 0x200000000ULL;
        } else if (CModelInfo::IsHeliModel(model)) {
            veh = Frontend2Fn_00401b58(CVehicle_NewFromPool(0x860), model, 2);
        } else if (CModelInfo::IsTrainModel(model)) {
            veh = Frontend2Fn_002e62e8(CVehicle_NewFromPool(0x8C0), model, 2);
        } else if (CModelInfo::IsBikeModel(model)) {
            veh = Frontend2Fn_003f4c68(CVehicle_NewFromPool(0x8B0), model, 2);
        } else {
            veh = CAutomobile_Construct(CVehicle_NewFromPool(0x820), model, 2, 1);
        }

        f32 x = gFrontend2_0050DEFC[0].f;
        f32 y = gFrontend2_0050DEFC[1].f;
        f32 z = gFrontend2_0050DEFC[2].f;
        if (z == -100.0f || z <= -250.0f) {
            z = CWorld_FindGroundZForCoord(x, y);
        }
        z += veh->GetDistanceFromCentreOfMassToBaseOfModel();

        veh->SetPosn(x, y, z);
        CVectorPad pos(x, y, z);
        CTheScripts_ClearSpaceForMissionEntity(&pos, veh, script);

        veh->m_nFlags = (veh->m_nFlags & ~0x1F0ULL) | 0x40ULL;
        veh->m_nFlags260 |= 0x80000000000ULL;
        CCarCtrl_JoinCarWithRoadSystem(veh);

        veh->AutoPilot.m_nCruiseSpeed = 9;
        veh->AutoPilot.m_fMaxTrafficSpeed = 9.0f;
        veh->AutoPilot.m_nCarMission = MISSION_NONE;
        veh->AutoPilot.m_nTempAction = TEMPACT_NONE;
        veh->AutoPilot.m_nDrivingStyle = 0;
        veh->AutoPilot.m_aPathNodeInfo[0].m_nLane = 0;
        veh->AutoPilot.m_aPathNodeInfo[1].m_nLane = 0;
        veh->AutoPilot.m_aPathNodeInfo[2].m_nLane = 0;
        veh->AutoPilot.m_nextPathNode.m_nLane = 0;
        veh->m_nFlags260 &= ~0x100000000000ULL;
        veh->m_nZoneLevel = static_cast<s8>(CTheZones_GetLevelFromPosition(TheZones, &pos));
        veh->m_nFlags260 |= 0x400000000000000ULL;
        if (script->m_bIsMissionScript) {
            veh->m_nFlags |= 0x80000000000ULL;
        }

        CWorld_Add(veh);
        params[0].i = CPool_GetIndex(ms_pVehiclePool, veh);
        CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    }

    if (script->m_bIsMissionScript) {
        CMissionCleanup_AddEntityToList(CTheScripts_MissionCleanUp, params[0].i, 1, script);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d03b0);
#endif

u64 CRunningScript_DeleteCar(CRunningScript* script) __asm__("FUN_003d0860");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_DeleteCar(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    if (script->m_bIsMissionScript) {
        CMissionCleanup_RemoveEntityFromList(CTheScripts_MissionCleanUp, params[0].i, 1, script, 0);
    }
    if (veh != NULL) {
        CWorld_Remove(veh, 1);
        CWorld_RemoveReferencesToDeletedObject(veh);
        veh->DestroyEntity(3);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d0860);
#endif

u64 CRunningScript_CarGotoCoordinates(CRunningScript* script) __asm__("FUN_003d0910");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u64 CRunningScript_CarGotoCoordinates(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    f32 x = params[1].f;
    f32 y = params[2].f;
    f32 z = params[3].f;
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    z += veh->GetDistanceFromCentreOfMassToBaseOfModel();
    CVectorPad target(x, y, z);

    u8 mission = veh->AutoPilot.m_nCarMission;
    if (mission >= MISSION_GOTOCOORDS && mission <= MISSION_GOTOCOORDS_STRAIGHT) {
        const CVector& dest = veh->AutoPilot.m_vecDestinationCoors;
        f32 dx = dest.x - x;
        f32 dy = dest.y - y;
        f32 dz = dest.z - z;
        if (dx * dx + dy * dy + dz * dz < 0.010000001f) {
            return 0;
        }
    }

    s32 pathOk = Frontend2Fn_0043b858(veh, &target, 0);
    veh->AutoPilot.m_nCarMission =
        (pathOk == 0) ? MISSION_GOTOCOORDS : MISSION_GOTOCOORDS_STRAIGHT;
    veh->m_nFlags = (veh->m_nFlags & ~0x1F0ULL) | 0x30ULL;
    veh->m_bEngineOn = true;
    if (veh->AutoPilot.m_nCruiseSpeed < 2) {
        veh->AutoPilot.m_nCruiseSpeed = 1;
    }
    veh->AutoPilot.m_nAntiReverseTimer = CTimer::GetTimeInMilliseconds();
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d0910);
#endif

u64 CRunningScript_CarWanderRandomly(CRunningScript* script) __asm__("FUN_003d0af0");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_CarWanderRandomly(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    CCarCtrl_JoinCarWithRoadSystem(veh);
    veh->AutoPilot.m_nCarMission = MISSION_CRUISE;
    veh->m_bEngineOn = true;
    if (veh->AutoPilot.m_nCruiseSpeed < 1) {
        veh->AutoPilot.m_nCruiseSpeed = 1;
    }
    veh->AutoPilot.m_nAntiReverseTimer = CTimer::GetTimeInMilliseconds();
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d0af0);
#endif

u64 CRunningScript_CarSetIdle(CRunningScript* script) __asm__("FUN_003d0b80");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_CarSetIdle(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    veh->AutoPilot.m_nCarMission = MISSION_NONE;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d0b80);
#endif

u64 CRunningScript_GetCarCoordinates(CRunningScript* script) __asm__("FUN_003d0bc8");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_GetCarCoordinates(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    CVectorPad pos = veh->GetPosition();
    params[0].f = pos.x;
    params[1].f = pos.y;
    params[2].f = pos.z;
    CRunningScript_StoreParameters(script, &script->m_nIp, 3);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d0bc8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CRunningScript_SetCarCoordinatesInternal(f32 x, f32 y, f32 z, CRunningScript* script,
                                             CVehicle* veh, s32 skipModelOffset) {
    if (skipModelOffset == 0) {
        z += veh->GetDistanceFromCentreOfMassToBaseOfModel();
    }
    veh->SetIsStatic(false);

    CVectorPad pos(x, y, z);

    if (veh->m_vehType == 1 || veh->m_vehType == 2) {
        veh->Teleport(pos);
        pos.x = x;
        pos.y = y;
        pos.z = z;
        CTheScripts_ClearSpaceForMissionEntity(&pos, veh, script);
    } else {
        veh->Teleport(pos);
        pos.x = x;
        pos.y = y;
        pos.z = z;
        CTheScripts_ClearSpaceForMissionEntity(&pos, veh, script);

        switch (veh->AutoPilot.m_nCarMission) {
        case MISSION_CRUISE:
            CCarCtrl_JoinCarWithRoadSystem(veh);
            break;
        case MISSION_RAMPLAYER_FARAWAY:
        case MISSION_RAMPLAYER_CLOSE:
        case MISSION_BLOCKPLAYER_FARAWAY:
        case MISSION_BLOCKPLAYER_CLOSE:
        case MISSION_BLOCKPLAYER_HANDBRAKESTOP:
            FindPlayerCoors(&pos);
            Frontend2Fn_0043b858(veh, &pos, 0);
            break;
        case MISSION_GOTOCOORDS:
        case MISSION_GOTOCOORDS_STRAIGHT:
        case MISSION_GOTOCOORDS_ACCURATE:
        case MISSION_GOTO_COORDS_STRAIGHT_ACCURATE:
        {
            const CVector& dest = veh->AutoPilot.m_vecDestinationCoors;
            pos.x = dest.x;
            pos.y = dest.y;
            pos.z = dest.z;
            Frontend2Fn_0043b858(veh, &pos, 0);
            break;
        }
        case MISSION_RAMCAR_FARAWAY:
        case MISSION_RAMCAR_CLOSE:
        case MISSION_BLOCKCAR_FARAWAY:
        case MISSION_BLOCKCAR_CLOSE:
        case MISSION_BLOCKCAR_HANDBRAKESTOP:
            if (veh->AutoPilot.m_pTargetCar != NULL) {
                pos = veh->AutoPilot.m_pTargetCar->GetPosition();
                Frontend2Fn_0043b858(veh, &pos, 0);
                return;
            }
            {
                const CVector& dest = veh->AutoPilot.m_vecDestinationCoors;
                pos.x = dest.x;
                pos.y = dest.y;
                pos.z = dest.z;
            }
            Frontend2Fn_0043b858(veh, &pos, 0);
            break;
        default:
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d0c80);
#endif

u64 CRunningScript_SetCarCoordinates(CRunningScript* script) __asm__("FUN_003d0e98");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_SetCarCoordinates(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    f32 x = params[1].f;
    f32 y = params[2].f;
    f32 z = params[3].f;
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    CRunningScript_SetCarCoordinatesInternal(x, y, z, script, veh, 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d0e98);
#endif

u64 CRunningScript_SetCarCoordinatesNoOffset(CRunningScript* script) __asm__("FUN_003d0f70");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_SetCarCoordinatesNoOffset(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    f32 x = params[1].f;
    f32 y = params[2].f;
    f32 z = params[3].f;
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    CRunningScript_SetCarCoordinatesInternal(x, y, z, script, veh, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d0f70);
#endif

u64 CRunningScript_IsCarStillAlive(CRunningScript* script) __asm__("FUN_003d1048");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_IsCarStillAlive(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    bool alive = false;
    if (veh != NULL) {
        alive = Frontend2Fn_003d0370(veh) == 0;
    }
    script->UpdateCompareFlag(alive);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1048);
#endif

u64 CRunningScript_SetCarCruiseSpeed(CRunningScript* script) __asm__("FUN_003d1128");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_SetCarCruiseSpeed(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    s8 cruiseSpeed = static_cast<s8>(static_cast<s32>(params[1].f));
    veh->AutoPilot.m_nCruiseSpeed = cruiseSpeed;
    tHandlingData* handling = static_cast<tHandlingData*>(veh->m_pHandlingData);
    f32 maxSpeed = handling->m_fMaxCruiseVelocity * 60.0f;
    f32 speed = static_cast<f32>(cruiseSpeed);
    veh->AutoPilot.m_nCruiseSpeed =
        static_cast<s8>(static_cast<s32>(speed < maxSpeed ? speed : maxSpeed));
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1128);
#endif

u64 CRunningScript_SetCarIgnoreDisabledPathNodes(CRunningScript* script)
    __asm__("FUN_003d11c8");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_SetCarIgnoreDisabledPathNodes(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    veh->m_nFlags268 = (veh->m_nFlags268 & ~0x10000000ULL) |
                       (static_cast<u64>(params[1].ub & 1) << 28);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d11c8);
#endif

u64 CRunningScript_SetCarDrivingStyle(CRunningScript* script) __asm__("FUN_003d1240");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_SetCarDrivingStyle(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    veh->AutoPilot.m_nDrivingStyle = params[1].b;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1240);
#endif

u64 CRunningScript_SetCarMission(CRunningScript* script) __asm__("FUN_003d1298");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_SetCarMission(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    s32 mission = params[1].i;
    s8 currentMission = static_cast<s8>(veh->AutoPilot.m_nCarMission);
    bool same = false;
    if (currentMission == mission) {
        same = true;
    } else if (static_cast<u32>(currentMission - 0x11) < 2) {
        same = static_cast<u32>(mission - 0x11) < 2;
    }
    if (!same) {
        veh->AutoPilot.m_nCarMission = static_cast<u8>(mission);
        if (mission != MISSION_EMERGENCYVEHICLE_STOP) {
            CCarCtrl_JoinCarWithRoadSystem(veh);
        }
        veh->AutoPilot.m_nAntiReverseTimer = CTimer::GetTimeInMilliseconds();
    }
    veh->m_bEngineOn = true;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1298);
#endif

u64 CRunningScript_IsCarInArea2D(CRunningScript* script) __asm__("FUN_003d1370");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_IsCarInArea2D(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 6, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    script->UpdateCompareFlag(veh->IsWithinArea(params[1].f, params[2].f, params[3].f, params[4].f));
    if (params[5].i != 0) {
        Frontend2Fn_0025a810(params[1].f, params[2].f, params[3].f, params[4].f, -100.0f,
                     reinterpret_cast<s32>(reinterpret_cast<u8*>(script) + script->m_nIp));
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1370);
#endif

u64 CRunningScript_IsCarInArea3D(CRunningScript* script) __asm__("FUN_003d1490");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_IsCarInArea3D(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 8, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    bool inArea = veh->IsWithinArea(params[1].f, params[2].f, params[3].f,
                                    params[4].f, params[5].f, params[6].f);
    script->UpdateCompareFlag(inArea);
    if (params[7].i != 0) {
        Frontend2Fn_0025a810(params[1].f, params[2].f, params[4].f, params[5].f,
                     (params[3].f + params[6].f) * 0.5f,
                     reinterpret_cast<s32>(reinterpret_cast<u8*>(script) + script->m_nIp));
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1490);
#endif

u64 CRunningScript_IsCarDead(CRunningScript* script) __asm__("FUN_003d15c8");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_IsCarDead(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    bool flag = true;
    if (veh != NULL) {
        flag = Frontend2Fn_003d0370(veh) != 0;
    }
    script->UpdateCompareFlag(flag);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d15c8);
#endif

u64 CRunningScript_IsCarModel(CRunningScript* script) __asm__("FUN_003d16a8");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_IsCarModel(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    script->UpdateCompareFlag(veh->m_nModelIndex == params[1].i);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d16a8);
#endif

u64 CRunningScript_GiveCarAlarm(CRunningScript* script) __asm__("FUN_003d1788");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_GiveCarAlarm(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    veh->m_nAlarmState = 0xFFFF;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1788);
#endif

u64 CRunningScript_SetCarAlarm(CRunningScript* script) __asm__("FUN_003d17d8");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_SetCarAlarm(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    veh->m_nAlarmState = 15000;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d17d8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 Frontend2Fn_003d1828(CRunningScript* script) {
    ScriptParam* params = (ScriptParam*)ScriptParams;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    script->UpdateCompareFlag(Frontend2Fn_0025d5b0(params[0].i) != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1828);
#endif

u64 CRunningScript_CreateCarGenerator(CRunningScript* script) __asm__("FUN_003d18e8");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_CreateCarGenerator(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 12, params);
    params[0].i = Frontend2Fn_003da360(params[0].f, params[1].f, params[2].f, params[3].f,
                               params[4].i, params[5].i, params[6].i,
                               params[7].ub, params[8].ub, params[9].ub,
                               params[10].uh, params[11].uh);
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d18e8);
#endif

u64 CRunningScript_SwitchCarGenerator(CRunningScript* script) __asm__("FUN_003d1988");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_SwitchCarGenerator(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, params);
    CCarGenerator* gen = &gFrontend2_00749168[params[0].uh];
    if (params[1].i == 0) {
        Frontend2Fn_003d9418(gen);
    } else if (params[1].i < 0x65) {
        Frontend2Fn_003d9430(gen);
        gen->m_nUsesRemaining = params[1].uh;
    } else {
        Frontend2Fn_003d9430(gen);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1988);
#endif

u64 CRunningScript_GetCarHeading(CRunningScript* script) __asm__("FUN_003d1a28");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_GetCarHeading(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    f32 heading = veh->GetForward().Heading();
    heading *= 57.295776f;
    if (heading < 0.0f) {
        heading += 360.0f;
    }
    if (heading > 360.0f) {
        heading -= 360.0f;
    }
    params[0].f = heading;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1a28);
#endif

u64 CRunningScript_SetCarHeading(CRunningScript* script) __asm__("FUN_003d1b28");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_SetCarHeading(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    veh->SetHeading(params[1].f * 0.017453294f);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1b28);
#endif

u64 CRunningScript_IsCarHealthGreater(CRunningScript* script) __asm__("FUN_003d1b98");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_IsCarHealthGreater(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    script->UpdateCompareFlag(veh->m_fHealth > static_cast<f32>(params[1].i));
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1b98);
#endif

u64 CRunningScript_IsCarStuckOnRoof(CRunningScript* script) __asm__("FUN_003d1c90");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_IsCarStuckOnRoof(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehiclePool_GetAt(ms_pVehiclePool, params[0].i);
    script->UpdateCompareFlag(Frontend2Fn_00254738(gFrontend2_0072F8A0, params[0].i, script) != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1c90);
#endif

u64 CRunningScript_AddUpsideDownCarCheck(CRunningScript* script) __asm__("FUN_003d1d70");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_AddUpsideDownCarCheck(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehiclePool_GetAt(ms_pVehiclePool, params[0].i);
    Frontend2Fn_00254680(gFrontend2_0072F8A0, params[0].i, script);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1d70);
#endif

u64 Frontend2Fn_003d1dd8(CRunningScript* script) {
    ScriptParam* params = (ScriptParam*)ScriptParams;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    Frontend2Fn_002546f0(gFrontend2_0072F8A0, params[0].i);
    return 0;
}
__asm__(".balign 8\n");

u64 Frontend2Fn_003d1e20(CMenuWidget* self, u64 arg) {
    Frontend2Fn_002586b0(self, arg, self->m_pad10);
    return 0;
}

u64 CRunningScript_IsCarStopped(CRunningScript* script) __asm__("FUN_003d1e40");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_IsCarStopped(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    script->UpdateCompareFlag(Frontend2Fn_0025ada0(veh, script) != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1e40);
#endif

u64 CRunningScript_MarkCarAsNoLongerNeeded(CRunningScript* script) __asm__("FUN_003d1f18");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_MarkCarAsNoLongerNeeded(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    Frontend2Fn_0025b178(veh);
    if (script->m_bIsMissionScript) {
        CMissionCleanup_RemoveEntityFromList(CTheScripts_MissionCleanUp, params[0].i, 1, script, 0);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1f18);
#endif

u64 CRunningScript_RemoveCarFromMissionCleanup(CRunningScript* script) __asm__("FUN_003d1f98");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_RemoveCarFromMissionCleanup(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehiclePool_GetAt(ms_pVehiclePool, params[0].i);
    CMissionCleanup_RemoveEntityFromList(CTheScripts_MissionCleanUp, params[0].i, 1, script, 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1f98);
#endif

u64 CRunningScript_GetNumberOfPassengers(CRunningScript* script) __asm__("FUN_003d2008");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_GetNumberOfPassengers(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    params[0].i = veh->GetNumPassengers();
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d2008);
#endif

u64 CRunningScript_GetMaximumNumberOfPassengers(CRunningScript* script) __asm__("FUN_003d2080");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u64 CRunningScript_GetMaximumNumberOfPassengers(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    params[0].i = veh->m_nMaxPassengers;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d2080);
#endif

u64 Frontend2Fn_003d20f8(CMenuWidget* self) {
    CRunningScript_CollectParameters(self, self->m_pad10, 1, ScriptParams);
    *(f32*)CCarCtrl_CarDensityMultiplier = *(f32*)ScriptParams;
    return 0;
}

#ifdef NON_MATCHING
u64 CRunningScript_SetCarHeavy(CRunningScript* script) __asm__("FUN_003d2138");
u64 CRunningScript_SetCarHeavy(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    tHandlingData* handling = static_cast<tHandlingData*>(veh->m_pHandlingData);
    if (params[1].i == 0) {
        veh->m_bIsHeavy = 0;
        veh->m_fMass = handling->m_fMass;
        veh->m_fTurnMass = handling->m_fTurnMass;
    } else {
        veh->m_bIsHeavy = 1;
        veh->m_fMass = handling->m_fMass * 3.0f;
        veh->m_fTurnMass = handling->m_fTurnMass * 5.0f;
    }
    if (veh->m_vehType == VEHICLE_APPEARANCE_CAR || veh->m_vehType == VEHICLE_APPEARANCE_BIKE) {
        handling = static_cast<tHandlingData*>(veh->m_pHandlingData);
        veh->m_fPercentSubmerged = (veh->m_fMass * 0.8f) / static_cast<f32>(handling->m_nPercentSubmerged);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d2138);
#endif

#ifdef NON_MATCHING
u64 CRunningScript_SetCarMassMultipliers(CRunningScript* script) __asm__("FUN_003d2248");
u64 CRunningScript_SetCarMassMultipliers(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, params);
    f32 massScale = params[1].f;
    f32 turnMassScale = params[2].f;
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    if (massScale == 1.0f && turnMassScale == 1.0f) {
        veh->m_bIsHeavy = 0;
    } else {
        veh->m_bIsHeavy = 1;
    }
    tHandlingData* handling = static_cast<tHandlingData*>(veh->m_pHandlingData);
    veh->m_fMass = massScale * handling->m_fMass;
    veh->m_fTurnMass = turnMassScale * handling->m_fTurnMass;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d2248);
#endif

#ifdef NON_MATCHING
u64 CRunningScript_IsCarInAirProper(CRunningScript* script) __asm__("FUN_003d2328");
u64 CRunningScript_IsCarInAirProper(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    script->UpdateCompareFlag(veh->m_nCollisionRecords == 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d2328);
#endif

#ifdef NON_MATCHING
u64 CRunningScript_IsCarUpsideDown(CRunningScript* script) __asm__("FUN_003d23f8");
u64 CRunningScript_IsCarUpsideDown(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    script->UpdateCompareFlag(veh->GetUp().z <= -0.97f);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d23f8);
#endif

#ifdef NON_MATCHING
u64 CRunningScript_LockCarDoors(CRunningScript* script) __asm__("FUN_003d2500");
u64 CRunningScript_LockCarDoors(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    veh->m_nDoorLock = params[1].i;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d2500);
#endif

#ifdef NON_MATCHING
u64 CRunningScript_ExplodeCar(CRunningScript* script) __asm__("FUN_003d2558");
u64 CRunningScript_ExplodeCar(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    veh->m_bCanBeDamaged = 1;
    veh->BlowUpCar(NULL, 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d2558);
#endif

#ifdef NON_MATCHING
u64 CRunningScript_IsCarUpright(CRunningScript* script) __asm__("FUN_003d25c8");
u64 CRunningScript_IsCarUpright(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    script->UpdateCompareFlag(veh->GetUp().z >= 0.0f);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d25c8);
#endif

#ifdef NON_MATCHING
u64 CRunningScript_IsCarArmedWithAnyBomb(CRunningScript* script) __asm__("FUN_003d26c8");
u64 CRunningScript_IsCarArmedWithAnyBomb(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CAutomobile* veh = static_cast<CAutomobile*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    script->UpdateCompareFlag(veh->m_nBombType != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d26c8);
#endif

#ifdef NON_MATCHING
u64 CRunningScript_SetCarHealth(CRunningScript* script) __asm__("FUN_003d27a8");
u64 CRunningScript_SetCarHealth(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    veh->m_fHealth = static_cast<f32>(params[1].i);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d27a8);
#endif

#ifdef NON_MATCHING
u64 CRunningScript_GetCarHealth(CRunningScript* script) __asm__("FUN_003d2808");
u64 CRunningScript_GetCarHealth(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, params);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    params[0].i = static_cast<s32>(veh->m_fHealth);
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d2808);
#endif

#ifdef NON_MATCHING
u64 CRunningScript_IsCarArmedWithBomb(CRunningScript* script) __asm__("FUN_003d2880");
u64 CRunningScript_IsCarArmedWithBomb(CRunningScript* script) {
    ScriptParam* params = reinterpret_cast<ScriptParam*>(ScriptParams);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, params);
    CAutomobile* veh = static_cast<CAutomobile*>(CVehiclePool_GetAt(ms_pVehiclePool, params[0].i));
    script->UpdateCompareFlag(static_cast<s32>(veh->m_nBombType) == params[1].i);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d2880);
#endif

}
