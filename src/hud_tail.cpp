#include "common.h"
#include "CPad.h"
#include "CModelInfo.h"
#include "CPhysical.h"
#include "CAutomobile.h"
#include "CHud.h"
#include "FrontendXtra.h"
#include "CRGBA.h"
#include "waypoints.h"

struct DpParts {
    u32 cls;
    s32 sign;
    s32 exp;
    u32 pad;
    u64 mantissa;
};

struct FpParts {
    u32 cls;
    s32 sign;
    s32 exp;
    u32 mantissa;
};

struct EhContext {
    u32 m_nUnk00;
    u32 m_pUnk04;
    u32 m_nUnk08;
    u32 m_nUnk0C;
    u32 m_nUnk10;
    u32 m_nUnk14;
};

struct EhContextStatic {
    u32 m_nUnk00;
    u32 m_pUnk04;
    u32 m_nUnk08;
    u32 m_nUnk0C;
};

struct EhRegSlot {
    union {
        struct {
            u32 m_nOffset;
            u32 m_nPad;
        };
        u64 m_nValue;
    };
};

struct EhRegContext {
    u32 m_nBase;              // 0x00
    u32 m_nUnk04;             // 0x04
    union {
        struct {
            u32 m_nUnk08;     // 0x08
            u32 m_nUnk0C;     // 0x0C
        };
        u64 m_nCfaOffset;     // 0x08..0x0F
    };
    union {
        struct {
            u32 m_nUnk10;     // 0x10
            u32 m_nUnk14;     // 0x14
        };
        u64 m_nRaOffset;      // 0x10..0x17
    };
    EhRegSlot m_aSlots[0x50]; // 0x18..0x297
    u16 m_nUnk298;            // 0x298
    u16 m_nReturnReg;         // 0x29A
    s8 m_abRegType[0x50];     // 0x29C..0x2EB
    u8 m_pad2EC[4];           // 0x2EC..0x2EF
};

// GCC DWARF unwind state working buffer (0x2F8 bytes incl. remember/restore slot)
// and the public frame state copied out by __frame_state_for (0x2F0 bytes).
struct EhFrameState {
    EhRegContext m_Context;
    void* m_pRememberedState; // 0x2F0
};

struct EhFrameStateOut {
    EhRegContext m_Context;
};

struct EhUnwindContext {
    s32 m_nResult;            // 0x00
    s32 m_nUnk04;             // 0x04
    s32 m_nPc;                // 0x08
    s32 m_nHandlerTable;      // 0x0C
};

struct EhFrameListNode {
    u32 m_nUnk00;            // 0x00
    u32 m_nUnk04;            // 0x04
    u32 m_nObject;           // 0x08
    u32 m_pData;             // 0x0C
    u32 m_nUnk10;            // 0x10
    EhFrameListNode* m_pNext; // 0x14
};

struct ScriptHandleState {
    u8 m_pad00[0xC2];        // 0x00..0xC1
    u8 m_nUnkC2;             // 0xC2
    u8 m_padC3[0xC8 - 0xC3]; // 0xC3..0xC7
    union {
        u64 m_nFlags;        // 0xC8..0xCF
        struct {
            u8 m_padC8[4];   // 0xC8..0xCB
            union {
                s32 m_nUnkCC; // 0xCC..0xCF
                struct {
                    u8 m_padCC;  // 0xCC
                    s8 m_nUnkCD; // 0xCD
                    s8 m_nUnkCE; // 0xCE
                    u8 m_padCF;  // 0xCF
                };
            };
        };
    };
    u8 m_padD0[0x248 - 0xD0]; // 0xD0..0x247
    f32 m_fUnk248;            // 0x248
    f32 m_fUnk24C;            // 0x24C
    s8 m_nUnk250;             // 0x250
};

struct ScriptHandle {
    u8 m_pad00[3];           // 0x00..0x02
    s8 m_nIndex03;           // 0x03
    u8 m_nUnk04;             // 0x04
    u8 m_pad05[3];           // 0x05..0x07
    u16 m_nId08;             // 0x08..0x09
    u8 m_abId[4];            // 0x0A..0x0D
    u8 m_pad0E[0x78 - 0x0E]; // 0x0E..0x77
    ScriptHandleState* m_pState; // 0x78
    u8 m_pad7C[4];           // 0x7C..0x7F
    CPhysical* m_pPhysical80; // 0x80
    u8 m_pad84[4];           // 0x84..0x87
    CPhysical* m_pPhysical88; // 0x88 (bike/alternate entity)
    u8 m_pad8C[0x14];        // 0x8C..0x9F
    u8 m_abColor1[4];        // 0xA0..0xA3
    u8 m_abColor2[4];        // 0xA4..0xA7
};

struct ScriptMessageHeader {
    u16 m_nSize;     // 0x00
    u8 m_nType;      // 0x02
    u8 m_pad03;      // 0x03
    s32 m_nIndex;    // 0x04
    u32 m_nId;       // 0x08
};

struct ScriptMessageInt : ScriptMessageHeader {
    s32 m_nValue;    // 0x0C
};

struct ScriptMessageVec3 : ScriptMessageHeader {
    f32 m_afVec[3];  // 0x0C..0x17
};

struct ScriptMessageFloat : ScriptMessageHeader {
    f32 m_fValue;    // 0x0C
};

struct ScriptMessageExtra {
    u8 m_pad00[2];   // 0x00..0x01
    u16 m_nValue;    // 0x02..0x03
    u8 m_pad04[0x0C]; // 0x04..0x0F
};

struct NetworkSessionInfo {
    u8 m_pad00[0x3C];
    u16 m_nLocalPlayerIndex; // 0x3C
};

struct VehicleColourTableMgr {
    u8 m_pad00[0x0C];
    u8* m_pColourTable;      // 0x0C
};

struct FrontendPageState {
    u8 m_pad00[0x40];
    s32 m_nAction;           // 0x40
};

struct FrontendCustomWidgetItem {
    u32 m_nId;            // 0x00
    f32 m_fValue;         // 0x04
    u32 m_nUnk08;         // 0x08
    union {
        u32 m_nUnk0C;     // 0x0C
        f32 m_fUnk0C;     // 0x0C
    };
    u32 m_nUnk10;         // 0x10
};

struct CPickup {
    CVectorPad m_vecPos;       // 0x00..0x0F
    u8 m_pad10[0x10];          // 0x10..0x1F
    void* m_pObject;           // 0x20
    void* m_pExtraObject;      // 0x24
    void* m_pUnk28;            // 0x28
    u32 m_nQuantity;           // 0x2C
    u32 m_nTimer;              // 0x30
    u16 m_eModelIndex;         // 0x34
    u16 m_nIndex;              // 0x36
    u8 m_eType;                // 0x38
    u8 m_bRemoved;             // 0x39
    u8 m_pad3A[2];             // 0x3A..0x3B
    s8 m_nUnk3C;               // 0x3C
    u8 m_pad3D[3];             // 0x3D..0x3F
};

struct SpecialModels {
    u8 m_pad00[0x84];          // 0x00..0x83
    u16 m_nPickupModel84;      // 0x84
    u8 m_pad86[0x12];          // 0x86..0x97
    u16 m_nPickupModel98;      // 0x98
    u16 m_nPickupModel9A;      // 0x9A
    u16 m_nPickupModel9C;      // 0x9C
    u16 m_nPickupModel9E;      // 0x9E
    u16 m_nPickupModelA0;      // 0xA0
    u16 m_nPickupModelA2;      // 0xA2
};

struct FrontendSourceEntry {
    u32 m_nUnk00;
    u32 m_nUnk04;
    u32 m_nUnk08;
    u32 m_nUnk0C;
};

struct FrontendSource {
    u8 m_pad00[0x18];                         // 0x00..0x17
    FrontendSourceEntry* m_pEntriesBegin;     // 0x18
    FrontendSourceEntry* m_pEntriesEnd;       // 0x1C
    u8 m_pad20[0x18];                         // 0x20..0x37
    u32* m_pIds;                              // 0x38
};

struct TextStringPair {
    s32 m_nLen;           // 0x00
    const char* m_pText;  // 0x04
};

struct FloatPair {
    f32 x; // 0x00
    f32 y; // 0x04
};

struct TextSprite {
    u8 m_pad00[0x08];     // 0x00..0x07
    u16 m_nHandle;        // 0x08..0x09
    u8 m_pad0A[0x7E];     // 0x0A..0x87
};

struct TextSpriteMessage {
    u16 m_nSize;          // 0x00..0x01
    u8 m_nType;           // 0x02
    u8 m_pad03;           // 0x03
    s32 m_nX;             // 0x04..0x07
    s32 m_nY;             // 0x08..0x0B
    char m_szText[0x114]; // 0x0C..0x11F
};

union CallbackTableEntry {
    s32 m_nCount;
    void (*m_pCallback)(void);
};

struct FrontendCustomWidget : CFrontendWidget {
    u8 m_pad2C[0xDC - 0x2C];                // 0x2C..0xDB
    s32 m_nUnkDC;                           // 0xDC
    s32 m_nUnkE0;                           // 0xE0
    s32 m_nUnkE4;                           // 0xE4
    s32 m_nUnkE8;                           // 0xE8
    s32 m_nUnkEC;                           // 0xEC
    FrontendCustomWidgetItem* m_pItemsBegin; // 0xF0
    FrontendCustomWidgetItem* m_pItemsEnd;   // 0xF4
    u8 m_padF8[4];                          // 0xF8..0xFB
    FrontendCustomWidgetItem* m_pItemsCap;   // 0xFC
    s32 m_nSelected;                        // 0x100
    f32 m_fUnk104;                          // 0x104
    CRGBA m_Color108;                       // 0x108..0x10B
    CRGBA m_Color10C;                       // 0x10C..0x10F
    CRGBA m_Color110;                       // 0x110..0x113
    CRGBA m_Color114;                       // 0x114..0x117
    f32 m_fUnk118;                          // 0x118
    s32 m_nUnk11C;                          // 0x11C
    u8 m_pad120[0x124 - 0x120];             // 0x120..0x123
    s32 m_nUnk124;                          // 0x124
    s32 m_nFlag128;                         // 0x128
    s32 m_nState12C;                        // 0x12C
    s32 m_nTimer130;                        // 0x130
};

struct EhFrameFDE;
struct EhFrameFDEList;

extern "C" {
void* lua_newuserdata(void*, s32) __asm__("FUN_0010a980");
void  FrontendCustomWidget_UpdateSound(FrontendCustomWidget* self) __asm__("FUN_00440e08");
s32   FloatToInt(f32) __asm__("FUN_0030c984");
s32   HudTailFn_00110e78(void*, s32) __asm__("FUN_00110e78");
void  CRadar_Alloc(void) __asm__("FUN_00471a48");
void  HudTailFn_002fac40(void*, u32) __asm__("FUN_002fac40");
s32   LuaGetHandlePosition(void* luaState) __asm__("FUN_00441460");
s32   LuaSetHandleColours(void* luaState) __asm__("FUN_00441ee0");
s32   LuaGetVehicleColour(void* luaState) __asm__("FUN_00442010");
s32   LuaSendHandleColourMessage(void* luaState) __asm__("FUN_00442108");
s32   LuaCheckHandleFlag35(void* luaState) __asm__("FUN_00442180");
s32   LuaGetHandleFloat24C(void* luaState) __asm__("FUN_00442270");
s32   LuaGetHandleStateByte250(void* luaState) __asm__("FUN_00442308");
s32   LuaScaleHandleFrictionMoveSpeed(void* luaState) __asm__("FUN_004423e8");
s32   LuaDampHandleFrictionMoveSpeed(void* luaState) __asm__("FUN_00442470");
s32   LuaDampHandleFrictionMoveSpeedByParam(void* luaState) __asm__("FUN_00442530");
s32   LuaTextSprite_Order(void* luaState) __asm__("FUN_00442f58");
u32   HudTailFn_00445d28(s32, EhRegContext*) __asm__("FUN_00445d28");
void  HudTailFn_00445db0(s32, EhRegContext*, EhRegContext*) __asm__("FUN_00445db0");
EhFrameListNode* HudTailFn_00447180(u32) __asm__("FUN_00447180");
void  HudTailFn_004604f0(void) __asm__("FUN_004604f0") __attribute__((noreturn));
void  HudTailFn_00444870(u64*, DpParts*) __asm__("FUN_00444870");
DpParts* HudTailFn_00444910(DpParts*, DpParts*, DpParts*) __asm__("FUN_00444910");
s32   HudTailFn_00445020(void*, void*) __asm__("FUN_00445020");
void  luaL_getmetatable(void*, const char*) __asm__("FUN_0019a058");
void  lua_setmetatable(void*, s32) __asm__("FUN_0010a520");
s32   lua_isnumber(void*, s32) __asm__("FUN_00109a20");
const char* luaL_checklstring(void*, s32, s32) __asm__("FUN_0019a218");
f32   luaL_checknumber(void*, s32) __asm__("FUN_0019a318");
void  HudTailFn_00328a20(void*, s32, void*, s32) __asm__("FUN_00328a20");
void  StrCpy(char*, const char*) __asm__("FUN_0045d568");
s32   StrLen(const char*) __asm__("FUN_0045d680");
void* AllocMemory(s32) __asm__("FUN_002bd148");
TextSprite* TextObj_Create(TextSprite*, void*, u8, f32, f32) __asm__("FUN_0024b3a0");
s32   HudTailFn_00410ab0(void*) __asm__("FUN_00410ab0");
u8*   HudTailFn_0042baa8(void*, s32) __asm__("FUN_0042baa8");
ScriptHandle* GetScriptHandle(void*, s32) __asm__("FUN_0042baa8");
u32   HudTailFn_002af270(void*) __asm__("FUN_002af270");
void  HudTailFn_002fa898(void*, s32, s32, s32) __asm__("FUN_002fa898");
void  lua_pushnil(void*) __asm__("FUN_00109e68");
void  HudTailFn_0021a2b0(void*, void*) __asm__("FUN_0021a2b0");
void  HudTailFn_003289c0(void*, u32, void*, s32) __asm__("FUN_003289c0");
void  HudTailFn_003289c8(void*, u32, void*, s32) __asm__("FUN_003289c8");
void  HudTailFn_003289b8(void*, u32, void*, s32) __asm__("FUN_003289b8");
void  HudTailFn_003289d8(void*, u32, void*, s32) __asm__("FUN_003289d8");
void  HudTailFn_003289f8(void*, s32, void*, s32) __asm__("FUN_003289f8");
void  HudTailFn_0021a2d8(void*, void*, s32, s32) __asm__("FUN_0021a2d8");
s32   lua_type(void*, s32) __asm__("FUN_00109970");
s32   lua_toboolean(void*, s32) __asm__("FUN_00109be8");
f32   lua_tonumber(void*, s32) __asm__("FUN_00109b90");
void  SetFrictionMoveSpeed(CPhysical* phys, const CVector* speed) __asm__("FUN_003562c0");
void  HudTailFn_002bd310(void*) __asm__("FUN_002bd310");
void  MemCpy(void*, const void*, s32) __asm__("FUN_0045ce10");
s32   lua_gettop(void*) __asm__("FUN_00109770");
void  lua_pushnumber(void*, f32) __asm__("FUN_00109e80");
void  HudTailFn_002e08c0(void*, f32) __asm__("FUN_002e08c0");
f32   HudTailFn_002e0928(void*) __asm__("FUN_002e0928");
extern u8* gHudTail_006EDF34 __asm__("D_006EDF34");
extern NetworkSessionInfo* gNetworkSession __asm__("D_006EDF34");
extern u8  gHudTail_006EE240 __asm__("D_006EE240");
extern u8  gHudTail_006EE250 __asm__("D_006EE250");
extern u8  gHudTail_006EE260 __asm__("D_006EE260");
extern u8  gHudTail_006EE298 __asm__("D_006EE298");
extern FrontendCustomWidget* gHudTail_0048A9CC __asm__("D_0048A9CC");
extern void* gHudTail_00491FB0[] __asm__("D_00491FB0");
s64   HudTailFn_00443958(float) __asm__("FUN_00443958");
u64   HudTailFn_00444740(void*) __asm__("FUN_00444740");
f32   HudTailFn_00445400(void*) __asm__("FUN_00445400");
void  HudTailFn_00445510(float*, void*) __asm__("FUN_00445510");
s32   StrCmp(void*, void*) __asm__("FUN_0045d41c");
void* HudTailFn_002bd208(s32) __asm__("FUN_002bd208");
void  ZeroMemory(void*, s32, s32) __asm__("FUN_0045cfb8");
s32   LuaCheckHudObjectType1(void*) __asm__("FUN_0043f308");
s32   LuaDrawBlip(void* luaState) __asm__("FUN_0043f3f0");
void  FrontendCustomWidget_OnDeactivate(FrontendCustomWidget* self) __asm__("FUN_0043fcb8");
FrontendCustomWidget* FrontendCustomWidget_Ctor(FrontendCustomWidget* self) __asm__("FUN_0043f988");
void FrontendCustomWidget_Dtor(FrontendCustomWidget* self, s32 flags) __asm__("FUN_0043fb88");
void FrontendCustomWidget_OnActivate(void* self) __asm__("FUN_0043fc50");
void  FrontendCustomWidget_Update(FrontendCustomWidget* self) __asm__("FUN_0043fce0");
s32   FrontendCustomWidget_RefreshBounds(FrontendCustomWidget* self) __asm__("FUN_0043fe58");
s32   LuaResetHandleHornPattern(void* luaState) __asm__("FUN_004423b0");
void* LuaTextSprite_GetUserData(void*) __asm__("FUN_004427d8");
void  LuaPushTextSpriteHandle(void*, TextSprite*) __asm__("FUN_00442808");
void  HudTailFn_004431d8(void) __asm__("FUN_004431d8");
s64   HudTailFn_00443918(float) __asm__("FUN_00443918");
u64   HudTailFn_00443bc8(u64, u64) __asm__("FUN_00443bc8");
u64   HudTailFn_00445378(u32, u32, u32, u64) __asm__("FUN_00445378");
f32   HudTailFn_004453a8(u64) __asm__("FUN_004453a8");
f32   HudTailFn_004455d0(u32, u32, u32, u32) __asm__("FUN_004455d0");
u64   fptodp(float) __asm__("FUN_00445600");
u64   HudTailFn_00444b50(u64, u64) __asm__("FUN_00444b50");
u64   HudTailFn_00444ba8(u64, u64) __asm__("FUN_00444ba8");
void* HudTailFn_004456c0(void) __asm__("FUN_004456c0");
u8*   HudTailFn_00446608(u8*, u32*) __asm__("FUN_00446608");
extern void (**gHudTail_0048A9D0)(void);
extern s32  gHudTail_00718E98 __asm__("D_00718E98");
extern u8 gHudTail_00718E88[] __asm__("D_00718E88");
extern u32  gHudTail_00718EA0 __asm__("D_00718EA0");
void HudTailFn_00411d88(void*) __asm__("FUN_00411d88");
void* luaL_checkudata(void*, s32, const char*) __asm__("FUN_0019a088");
void  HudTailFn_002fa8c8(void*) __asm__("FUN_002fa8c8");
void  FrontendSource_Alloc(void) __asm__("FUN_00473e30");
void  CHud_Alloc(void) __asm__("FUN_00470cf8");
void  MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
void  GaragesNode_Destroy(void*, s32) __asm__("FUN_00410448");
void* StlPoolAlloc(void) __asm__("FUN_0046fc98");
void  StlPoolFree(void*) __asm__("FUN_0046fcf0");
void  FreeMemory(void*) __asm__("FUN_002bd1a8");
s32   HudTailFn_002af330(void*) __asm__("FUN_002af330");
void  HudTailFn_0031ca18(void*, s32, s32) __asm__("FUN_0031ca18");
s32 LuaSetBlipVisibleForPlayerState(void* luaState) __asm__("FUN_0043f330");
s32 LuaSetRadarBlipColour(void* luaState) __asm__("FUN_0043f358");
s32 LuaSetRadarToTeamColour(void* luaState) __asm__("FUN_0043f380");
s32 LuaRemoveBlip(void* luaState) __asm__("FUN_0043f3a8");
void HudTailFn_00440ac8(s32, s32) __asm__("FUN_00440ac8");
void FrontendCustomWidget_EnsureSource(FrontendCustomWidget*, s32) __asm__("FUN_00440ac8");
void FrontendCustomWidget_HandleBack(FrontendCustomWidget* self, s32 bForce) __asm__("FUN_00440af8");
void HudTailFn_00440dd0(u8*) __asm__("FUN_00440dd0");
void FrontendCustomWidget_ResetSoundTimer(FrontendCustomWidget* self) __asm__("FUN_00440dd0");
s32 LuaTextSprite_Scale(void*) __asm__("FUN_00442ab8");
s32 LuaTextSprite_Color(void*) __asm__("FUN_00442b88");
s32 LuaTextSprite_Width(void*) __asm__("FUN_00442d18");
s32 LuaTextSprite_Option(void*) __asm__("FUN_00442da8");
s32 LuaTextSprite_Style(void*) __asm__("FUN_00442e38");
s32 LuaTextSprite_Remove(void*) __asm__("FUN_00442ec8");
s32 HudTailFn_00442f10(void) __asm__("FUN_00442f10");
void RegisterPrintNowMessage(u32, u32) __asm__("FUN_00443078");
u8* HudTailFn_004465c0(u8*, u32*) __asm__("FUN_004465c0");
void Font_SetScale(float) __asm__("FUN_003f40b0");
void HudTailFn_003f4090(s32) __asm__("FUN_003f4090");
void HudTailFn_0045e370(void) __asm__("FUN_0045e370");
void HudTailFn_0046d928(u32) __asm__("FUN_0046d928");
void RunShutdownCallbacks(void) __asm__("FUN_00443128");
void RunStartupCallbacks(void) __asm__("FUN_004430d0");
void* HudTailFn_00445790(void) __asm__("FUN_00445790");
void HudTailFn_004405b0(int) __asm__("FUN_004405b0");
void FrontendCustomWidget_ApplyFontScale(FrontendCustomWidget*) __asm__("FUN_004405b0");
void InitialisePrintNowMessage(void) __asm__("FUN_004430b0");
void HudTailFn_004431d8(void) __asm__("FUN_004431d8");
void HudTailFn_004438e8(u32) __asm__("FUN_004438e8");
void HudTailFn_00445660(void) __asm__("FUN_00445660");
void HudTailFn_00445718(void) __asm__("FUN_00445718");
s32 HudTailFn_00445740(void) __asm__("FUN_00445740");
void HudTailFn_00445768(void) __asm__("FUN_00445768");
s32 HudTailFn_004457f8(void) __asm__("FUN_004457f8");
void HudTailFn_00447158(u32, u32*) __asm__("FUN_00447158");
extern void (*gHudTail_0048A9D4)(void) __asm__("D_0048A9D4");
extern void* (*gHudTail_0048A9D8)(void) __asm__("D_0048A9D8");
extern u32  gHudTail_00718E58 __asm__("D_00718E58");
extern u32  gHudTail_00718EA8 __asm__("D_00718EA8");
extern const char gHudTail_004C8D18[] __asm__("D_004C8D18");
extern const char gHudTail_004C94B8[] __asm__("D_004C94B8");
extern const char gHudTail_004C94C8[] __asm__("D_004C94C8");
extern u8   DMAudio[] __asm__("D_00520D60");
extern u8   gHudTail_00718E50 __asm__("D_00718E50");
extern u32  gHudTail_0072A65C __asm__("D_0072A65C");
extern FrontendSource* gpFrontendSource __asm__("D_0048FCB0");
extern CHud* TheHud __asm__("D_0048F374");
extern void* gpMenuPrefs __asm__("D_0048F3D0");
void FrontendCustomWidget_FinishActivate(FrontendCustomWidget*) __asm__("FUN_00440090");
void FrontendCustomWidget_UpdateInput(FrontendCustomWidget* self) __asm__("FUN_00440d20");
s32  LuaSendHandleIntMessage(void* luaState) __asm__("FUN_00441778");
s32  Lua_SendVehicleIntMessage(void*) __asm__("FUN_00441d68");
s32  LuaCheckVehicleModelType(void* luaState) __asm__("FUN_00442688");
s32  LuaTextSprite_BuildPrintNowMessage(void*) __asm__("FUN_00442730");
s32  LuaTextSprite_Create(void*) __asm__("FUN_00442860");
s32  LuaTextSprite_Pos(void*) __asm__("FUN_00442918");
s32  LuaTextSprite_Text(void*) __asm__("FUN_004429e8");
void  lua_pushboolean(void*, s32) __asm__("FUN_0010a148");
void* HudTailFn_0038e9f8(void*, void*, u8*) __asm__("FUN_0038e9f8");
s32   HudTailFn_0024c2c8(void*) __asm__("FUN_0024c2c8");
void  HudTailFn_0024c260(void*, s32) __asm__("FUN_0024c260");
void  HudTailFn_0024c0d0(void*, s32) __asm__("FUN_0024c0d0");
s32   HudTailFn_0024c138(void*) __asm__("FUN_0024c138");
void  HudTailFn_0024c198(void*, s32) __asm__("FUN_0024c198");
s32   HudTailFn_0024c200(void*) __asm__("FUN_0024c200");
EhRegContext* HudTailFn_004471f8(u32, EhRegContext*) __asm__("FUN_004471f8");
u32   HudTailFn_0024c3a0(void*) __asm__("FUN_0024c3a0");
void  HudTailFn_0024c338(void*, s32) __asm__("FUN_0024c338");
void  HudTailFn_003289d0(void*, u32, void*, s32) __asm__("FUN_003289d0");
void  HudTailFn_0045f180(const char*) __asm__("FUN_0045f180");
void  HudTailFn_003028b8(void*, void*, s32) __asm__("FUN_003028b8");
CPed* CVehicle_GetPassenger(CVehicle*, s32) __asm__("FUN_003f3968");
FloatPair* TextObj_GetTargetPosition(TextSprite*) __asm__("FUN_0024bec0");
void  TextObj_SetTargetPosition(TextSprite*, f32, f32, f32) __asm__("FUN_0024bda8");
TextStringPair* TextObj_GetString(TextSprite*) __asm__("FUN_0024bf90");
void  TextObj_SetString(TextSprite*, FXString*) __asm__("FUN_0024bf20");
void  TextObj_SetScale(f32, f32, TextSprite*) __asm__("FUN_0024bff0");
void* TextObj_GetScale(TextSprite*) __asm__("FUN_0024c070");
void  HudTailFn_0046f8c0(void*, const char*, s32) __asm__("FUN_0046f8c0");
void* GetMainHeap(void) __asm__("FUN_002bb658");
void  HeapFree(void*, void*) __asm__("FUN_002bc9f8");
extern u8 gHudTail_004C8F58[] __asm__("D_004C8F58");
extern char gEmptyString[] __asm__("D_004CD030");
extern u8 gHudTail_006EE238 __asm__("D_006EE238");
extern u8 gHudTail_006EE258 __asm__("D_006EE258");
extern u8 gHudTail_006EE2A0 __asm__("D_006EE2A0");
extern u8 gHudTail_006EE2A8 __asm__("D_006EE2A8");
extern u8 gHudTail_006EE248 __asm__("D_006EE248");
extern VehicleColourTableMgr* gHudTail_0048F04C __asm__("D_0048F04C");
extern CallbackTableEntry gHudTail_0048EDE4[] __asm__("D_0048EDE4");
u64   HudTailFn_00444c10(u64, u64) __asm__("FUN_00444c10");
u64   HudTailFn_00445188(u64) __asm__("FUN_00445188");
f32   FrontendCustomWidget_GetSelectedItemY(FrontendCustomWidget*) __asm__("FUN_0043feb8");
s32   ScriptCmdSendVehicleMsg(void*) __asm__("FUN_00441158");
s32   LuaGetHandleModelIndex(void* luaState) __asm__("FUN_004425f0");
s32   LuaTextSprite_Flash(void* luaState) __asm__("FUN_00442fe0");
u64   HudTailFn_00443a50(s64) __asm__("FUN_00443a50");
s32   HudTailFn_00445240(u64) __asm__("FUN_00445240");
s32   HudTailFn_004452d8(u64) __asm__("FUN_004452d8");
void  HudTailFn_00411e70(void*, s32) __asm__("FUN_00411e70");
void* CMenuManager_GetInstance(void) __asm__("FUN_00471400");
s32   HudTailFn_003b62d8(void*) __asm__("FUN_003b62d8");
s32   MenuWidget_IsFocused(void*) __asm__("FUN_004109a0");
s32   HudTailFn_00114f00(void*, s32, void*, s32, s32) __asm__("FUN_00114f00");
void  HudTailFn_001153b0(void*, s32) __asm__("FUN_001153b0");
void  HudTailFn_00115650(void*, s32, s32) __asm__("FUN_00115650");
void  HudTailFn_00115590(void*, s32, s32) __asm__("FUN_00115590");
s32   HudTailFn_00287490(CPad*) __asm__("FUN_00287490");
s32   HudTailFn_002874e0(CPad*) __asm__("FUN_002874e0");
CEntity* FindPlayerPed(void) __asm__("FUN_0024a430");
void  FrontendCustomWidget_ReorderSelection(FrontendCustomWidget*) __asm__("FUN_004405d8");
void  FrontendCustomWidget_ApplyReorderState(FrontendCustomWidget*) __asm__("FUN_00440ab8");
void  FrontendCustomWidget_UpdateReorderVisuals(FrontendCustomWidget*) __asm__("FUN_00440ac0");
void  FrontendCustomWidget_SyncMode(FrontendCustomWidget* self) __asm__("FUN_00440b60");
void  FrontendCustomWidget_PreUpdateSelection(void) __asm__("FUN_0043feb0");
void  FrontendCustomWidget_UpdateSelection(FrontendCustomWidget*) __asm__("FUN_0043ff50");
void  FrontendCustomWidget_ScrollUp(FrontendCustomWidget*, s32) __asm__("FUN_00440420");
void  FrontendCustomWidget_ScrollDown(FrontendCustomWidget*, s32) __asm__("FUN_004404e8");
void  HudTailFn_00445820(void) __asm__("FUN_00445820");
u32   HudTailFn_00445be0(u32*, u32, void*, u32, u32*) __asm__("FUN_00445be0");
s32   HudTailFn_004469c0(EhFrameFDE*) __asm__("FUN_004469c0");
void  HudTailFn_00446a08(EhFrameFDE*, EhFrameFDEList*, u32*, u32*) __asm__("FUN_00446a08");
u32   HudTailFn_00446758(EhFrameFDEList*, s32) __asm__("FUN_00446758");
u64   HudTailFn_00444eb8(u64, u64) __asm__("FUN_00444eb8");
void  HudTailFn_004473d0(EhFrameFDEList*, EhFrameFDEList*) __asm__("FUN_004473d0");
extern DpParts gHudTail_00718E60 __asm__("D_00718E60");
u8*   CMenuManager_GetFocusPage(void*) __asm__("FUN_003b5ba8");
void  HudTailFn_00331590(void*, s32, void*, s32) __asm__("FUN_00331590");
void  HudTailFn_003315f8(void*, s32, void*, s32) __asm__("FUN_003315f8");
void  lua_pushstring(void*, const char*) __asm__("FUN_00109f28");
void  HudTailFn_003289f0(void*, s32, void*, s32) __asm__("FUN_003289f0");
void  SetRGBA(CRGBA*, u8, u8, u8, u8) __asm__("FUN_003287d8");
void  HudTailFn_0046ff70(void) __asm__("FUN_0046ff70");
s32   HudTailFn_00445138(u64, u64) __asm__("FUN_00445138");
void  HudTailFn_00446a90(EhFrameListNode*) __asm__("FUN_00446a90");
extern u8 gHudTail_006F2760 __asm__("D_006F2760");
extern u8 gHudTail_006F2768 __asm__("D_006F2768");
extern const char gHudTail_004C9028[] __asm__("D_004C9028");
extern const char gHudTail_004C98F0[] __asm__("D_004C98F0");
extern const char gHudTail_004C98F8[] __asm__("D_004C98F8");
extern u8 gHudTail_0048AFD0[] __asm__("D_0048AFD0");
extern u8 gHudTail_0048AFE0[] __asm__("D_0048AFE0");
extern CRadar* gRadar __asm__("D_0048F548");
extern s32 gHudTail_0048A9C8 __asm__("D_0048A9C8");
extern s32 gHudTail_00718910[0x150] __asm__("D_00718910");
extern CPickup CPickups_aPickUps[336] __asm__("D_004EA740");
extern SpecialModels* gpModelIndices __asm__("D_0048A040");
void  LuaPushBlipHandle(void* luaState, u32 handle) __asm__("FUN_0043ec10");
s32   LuaCreateBlipType5(void* luaState) __asm__("FUN_0043ec68");
s32   LuaCreateBlipType4(void* luaState) __asm__("FUN_0043edf0");
void  HudTailFn_00446658(EhFrameFDEList*, EhFrameFDEList*) __asm__("FUN_00446658");
extern u8 gHudTail_006EDEC0[] __asm__("D_006EDEC0");
extern u8 gHudTail_00446368[] __asm__("D_00446368");
extern u8 gHudTail_00446484[] __asm__("D_00446484");
extern u8 gHudTail_00446550[] __asm__("D_00446550");
s32   HudTailFn_0021a520(void*, s32) __asm__("FUN_0021a520");
void  HudTailFn_002e07d8(void*, void*) __asm__("FUN_002e07d8");
void* HudTailFn_002e0860(void*) __asm__("FUN_002e0860");
void* HudTailFn_00330a38(void*, s32) __asm__("FUN_00330a38");
void* HudTailFn_0021bf50(void*, s32) __asm__("FUN_0021bf50");
void  HudTailFn_001adc18(void*, void*) __asm__("FUN_001adc18");
void  GaragesNode_Init(void*) __asm__("FUN_00410380");
void  FrontendCustomWidget_PopulateItems(FrontendCustomWidget*) __asm__("FUN_004400a0");
EhFrameFDE* HudTailFn_00446bd0(u32) __asm__("FUN_00446bd0");
u8*   HudTailFn_00446cb8(u8*, s32*) __asm__("FUN_00446cb8");
u8*   HudTailFn_00446dc0(u8*, void*, void*, u32*) __asm__("FUN_00446dc0");
u32   HudTailFn_00445ec8(void*, u32, void*, void**) __asm__("FUN_00445ec8");
void  HudTailFn_0042bbd0(void*, void*) __asm__("FUN_0042bbd0");
void* HudTailFn_00324388(f32, s32, void*) __asm__("FUN_00324388");
u32   HudTailFn_00395e08(void*, u32) __asm__("FUN_00395e08");
u32   HudTailFn_00395ed0(void*, u32) __asm__("FUN_00395ed0");
u32   GetRandomNumber(void) __asm__("FUN_00408058");
}

struct BlipAttachment {
    u8 pad00[0x08];
    u16 m_handle;
};

struct BlipEntry {
    union {
        u64 m_flags;
        struct {
            u32 m_flagsLow;
            u32 m_flagsHigh;
        };
    };
    u8 m_pad08;
    u8 m_nUnk09;
    u8 m_pad0A[0x26];
};

static inline BlipEntry* GetBlipEntry(s32 index) {
    return reinterpret_cast<BlipEntry*>(&gRadar->m_RadarTrace[index].m_nFlags);
}

#ifdef NON_MATCHING
void LuaPushBlipHandle(void* luaState, u32 handle) {
    u32* userdata = (u32*)lua_newuserdata(luaState, 4);
    *userdata = handle;
    luaL_getmetatable(luaState, gHudTail_004C8D18);
    lua_setmetatable(luaState, -2);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_0043ec10);
#endif

#ifdef NON_MATCHING
s32 LuaCreateBlipType5(void* luaState) {
    s32 ownerId = (s32)lua_tonumber(luaState, 1);
    f32 rawPos[4];
    HudTailFn_0021a2d8(rawPos, luaState, 1, 1);
    luaL_checknumber(luaState, 2);

    f32 pos[4];
    pos[0] = rawPos[0];
    pos[1] = rawPos[1];
    pos[2] = rawPos[2];
    pos[3] = rawPos[3];

    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    s32 blipHandle = HudTailFn_00114f00(gRadar, 5, pos, 5, 3);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    HudTailFn_00115590(gRadar, blipHandle, 3);

    void* blipObj = AllocMemory(0x8C);
    BlipAttachment* attached = (BlipAttachment*)HudTailFn_00330a38(blipObj, blipHandle);
    void* owner = HudTailFn_0021bf50(gHudTail_006EDEC0 + 0x88, ownerId);
    HudTailFn_001adc18(owner, attached);

    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    s32 blipIndex = HudTailFn_00110e78(gRadar, blipHandle);
    BlipEntry* entry = GetBlipEntry(blipIndex);
    entry->m_flags = (entry->m_flags & ~1ULL) | 1ULL;
    LuaPushBlipHandle(luaState, attached->m_handle);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_0043ec68);
#endif

#ifdef NON_MATCHING
s32 LuaCreateBlipType4(void* luaState) {
    s32 sprite = 5;
    s32 ownerId = (s32)lua_tonumber(luaState, 1);

    f32 rawPos[4];
    HudTailFn_0021a2d8(rawPos, luaState, 2, 1);
    if (lua_gettop(luaState) > 1) {
        sprite = (s32)lua_tonumber(luaState, 3);
    }

    f32 pos[4];
    pos[0] = rawPos[0];
    pos[1] = rawPos[1];
    pos[2] = rawPos[2];
    pos[3] = rawPos[3];

    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    s32 blipHandle = HudTailFn_00114f00(gRadar, 4, pos, sprite, 3);

    if (lua_gettop(luaState) > 1) {
        s32 displayMode = (s32)lua_tonumber(luaState, 4);
        if (gRadar == NULL) {
            CRadar_Alloc();
        }
        HudTailFn_00115650(gRadar, blipHandle, displayMode);
        if (gRadar == NULL) {
            CRadar_Alloc();
        }
        HudTailFn_00115590(gRadar, blipHandle, 2);
    }

    if (lua_gettop(luaState) > 3 && lua_type(luaState, 5) == 1) {
        if (gRadar == NULL) {
            CRadar_Alloc();
        }
        if (gRadar == NULL) {
            CRadar_Alloc();
        }
        s32 blipIndex = HudTailFn_00110e78(gRadar, blipHandle);
        u64 flagBit = (u64)(lua_toboolean(luaState, 5) & 1);
        BlipEntry* entry = GetBlipEntry(blipIndex);
        entry->m_flags = (entry->m_flags & ~8ULL) | (flagBit << 3);
    }

    void* blipObj = AllocMemory(0x8C);
    BlipAttachment* attached = (BlipAttachment*)HudTailFn_00330a38(blipObj, blipHandle);
    void* owner = HudTailFn_0021bf50(gHudTail_006EDEC0 + 0x88, ownerId);
    HudTailFn_001adc18(owner, attached);

    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    s32 blipIndex = HudTailFn_00110e78(gRadar, blipHandle);
    BlipEntry* entry = GetBlipEntry(blipIndex);
    entry->m_flags = (entry->m_flags & ~1ULL) | 1ULL;
    LuaPushBlipHandle(luaState, attached->m_handle);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_0043edf0);
#endif

#ifdef NON_MATCHING
s32 LuaCreateBlipType4NoOwner(void* luaState) __asm__("FUN_0043f080");
s32 LuaCreateBlipType4NoOwner(void* luaState) {
    if (lua_type(luaState, 1) != 5) {
        return 0;
    }
    f32 rawPos[4];
    HudTailFn_0021a2d8(rawPos, luaState, 1, 1);
    s32 sprite = 5;
    if (lua_gettop(luaState) > 1) {
        sprite = (s32)lua_tonumber(luaState, 2);
    }
    f32 pos[4];
    pos[0] = rawPos[0];
    pos[1] = rawPos[1];
    pos[2] = rawPos[2];
    pos[3] = rawPos[3];
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    s32 blipHandle = HudTailFn_00114f00(gRadar, 4, pos, sprite, 3);
    if (lua_gettop(luaState) > 1) {
        s32 displayMode = (s32)lua_tonumber(luaState, 3);
        if (gRadar == NULL) {
            CRadar_Alloc();
        }
        HudTailFn_00115650(gRadar, blipHandle, displayMode);
        if (gRadar == NULL) {
            CRadar_Alloc();
        }
        HudTailFn_00115590(gRadar, blipHandle, 2);
    }
    lua_pushnumber(luaState, (f32)blipHandle);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_0043f080);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 LuaClearBlipFlags(void* luaState) __asm__("FUN_0043f1e0");
s32 LuaClearBlipFlags(void* luaState) {
    f32 blipArg = lua_tonumber(luaState, 1);
    s32 blipHandle = FloatToInt(blipArg);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    s32 blipIndex = HudTailFn_00110e78(gRadar, blipHandle);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    BlipEntry* entry = GetBlipEntry(blipIndex);
    entry->m_flags &= ~0x4ULL;
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    entry = GetBlipEntry(blipIndex);
    entry->m_flagsHigh = 0;
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    entry = GetBlipEntry(blipIndex);
    entry->m_flags &= ~0xE0ULL;
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    entry = GetBlipEntry(blipIndex);
    entry->m_flags &= ~0x10ULL;
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    entry = GetBlipEntry(blipIndex);
    entry->m_nUnk09 = 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_0043f1e0);
#endif

#ifdef NON_MATCHING
s32 LuaCheckHudObjectType1(void* luaState) __asm__("FUN_0043f308");
s32 LuaCheckHudObjectType1(void* luaState) {
    luaL_checkudata(luaState, 1, gHudTail_004C8D18);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_0043f308);
#endif

#ifdef NON_MATCHING
s32 LuaSetBlipVisibleForPlayerState(void* luaState) {
    luaL_checkudata(luaState, 1, gHudTail_004C8D18);
    return 0;
}
#else
extern "C" {
    void HudTailFn_00440090(void* param_1) __asm__("FUN_00440090");
    void HudTailFn_004405b0(int param_1) __asm__("FUN_004405b0");
    void HudTailFn_00440ab8(void* param_1) __asm__("FUN_00440ab8");
    void HudTailFn_00440ac0(void* param_1) __asm__("FUN_00440ac0");
    void HudTailFn_00440ac8(s32 param_1, s32 param_2) __asm__("FUN_00440ac8");
    void HudTailFn_00440dd0(u8* param_1) __asm__("FUN_00440dd0");
    void HudTailFn_00442808(void* param_1, u8* param_2) __asm__("FUN_00442808");
    s32 HudTailFn_00442f10(void) __asm__("FUN_00442f10");
    s64 HudTailFn_00443918(float param_1) __asm__("FUN_00443918");
    u64 HudTailFn_00445378(u32 a, u32 b, u32 c, u64 d) __asm__("FUN_00445378");
    f32 HudTailFn_004455d0(u32 a, u32 b, u32 c, u32 d) __asm__("FUN_004455d0");
    void HudTailFn_00445640(void) __asm__("FUN_00445640");
    void HudTailFn_00445648(void) __asm__("func_00445648");
    void HudTailFn_00445660(void) __asm__("FUN_00445660");
    void HudTailFn_004456B8(void) __asm__("func_004456B8");
    void HudTailFn_00445718(void) __asm__("FUN_00445718");
    s32 HudTailFn_00445740(void) __asm__("FUN_00445740");
    void HudTailFn_00445768(void) __asm__("FUN_00445768");
    s32 HudTailFn_004457f8(void) __asm__("FUN_004457f8");
    void HudTailFn_00445ec0(void) __asm__("FUN_00445ec0");
    u8* HudTailFn_004465c0(u8* param_1, u32* param_2) __asm__("FUN_004465c0");
    u8* HudTailFn_00446608(u8* param_1, u32* param_2) __asm__("FUN_00446608");
}

extern "C" s32 LuaSetBlipVisibleForPlayerState(void* param_1) {
    luaL_checkudata(param_1, 1, gHudTail_004C8D18);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 LuaSetRadarBlipColour(void* luaState) {
    luaL_checkudata(luaState, 1, gHudTail_004C8D18);
    return 0;
}
#else
extern "C" s32 LuaSetRadarBlipColour(void* param_1) {
    luaL_checkudata(param_1, 1, gHudTail_004C8D18);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 LuaSetRadarToTeamColour(void* luaState) {
    luaL_checkudata(luaState, 1, gHudTail_004C8D18);
    return 0;
}
#else
extern "C" s32 LuaSetRadarToTeamColour(void* param_1) {
    luaL_checkudata(param_1, 1, gHudTail_004C8D18);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 LuaRemoveBlip(void* luaState) {
    s32* blip = static_cast<s32*>(luaL_checkudata(luaState, 1, gHudTail_004C8D18));
    if (blip != NULL && *blip != -1) {
        *blip = -1;
    }
    return 0;
}
#else
extern "C" s32 LuaRemoveBlip(void* param_1) {
    s32* p = (s32*)luaL_checkudata(param_1, 1, gHudTail_004C8D18);
    if (p != 0 && *p != -1) {
        *p = -1;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 LuaDrawBlip(void* luaState) {
    luaL_checknumber(luaState, 2);
    luaL_checknumber(luaState, 3);
    return 0;
}
#else
__asm__(".balign 8\n");
extern "C" s32 LuaDrawBlip(void* param_1) {
    luaL_checknumber(param_1, 2);
    luaL_checknumber(param_1, 3);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 LuaCreatePickupBlips(void* script) __asm__("FUN_0043f428");
s32 LuaCreatePickupBlips(void* script) {
    if (gHudTail_0048A9C8 == 0) {
        ZeroMemory(gHudTail_00718910, 0, 0x540);
        gHudTail_0048A9C8 = 1;
    }

    for (u32 i = 0; i < 0x150; i++) {
        s32& blip = gHudTail_00718910[i];
        if (blip != 0) {
            if (gRadar == NULL) {
                CRadar_Alloc();
            }
            HudTailFn_001153b0(gRadar, blip);
            blip = 0;
        }

        CEntity* player = FindPlayerPed();
        CPickup& pickup = CPickups_aPickUps[i];
        if (pickup.m_bRemoved != 0 || pickup.m_eType == 0) {
            continue;
        }

        f32 pos[4] = {
            pickup.m_vecPos.x,
            pickup.m_vecPos.y,
            pickup.m_vecPos.z,
            pickup.m_vecPos.pad
        };

        if (pickup.m_eType == 0x0F &&
            pickup.m_eModelIndex == gpModelIndices->m_nPickupModel84) {
            if (gRadar == NULL) {
                CRadar_Alloc();
            }
            s32 handle = HudTailFn_00114f00(gRadar, 4, pos, 4, 3);
            if (gRadar == NULL) {
                CRadar_Alloc();
            }
            HudTailFn_00115650(gRadar, handle, 0x34);
            if (gRadar == NULL) {
                CRadar_Alloc();
            }
            HudTailFn_00115590(gRadar, handle, 2);
            blip = handle;
        } else if ((u8)(pickup.m_eType - 0x0F) < 2) {
            if (gRadar == NULL) {
                CRadar_Alloc();
            }
            s32 handle = HudTailFn_00114f00(gRadar, 4, pos, 4, 3);
            if (gRadar == NULL) {
                CRadar_Alloc();
            }
            HudTailFn_00115650(gRadar, handle, 0x0C);
            if (gRadar == NULL) {
                CRadar_Alloc();
            }
            HudTailFn_00115590(gRadar, handle, 2);
            blip = handle;
        } else {
            f32 dx = player->GetPosition().x - pickup.m_vecPos.x;
            f32 dy = player->GetPosition().y - pickup.m_vecPos.y;
            f32 dz = player->GetPosition().z - pickup.m_vecPos.z;
            f32 distanceSq = dx * dx + dy * dy + dz * dz;
            f32 maxRange = luaL_checknumber(script, 1);
            if (!(maxRange * maxRange > distanceSq)) {
                continue;
            }

            u16 model = pickup.m_eModelIndex;
            s32 display = 2;
            u32 color = 1;

            if (model == gpModelIndices->m_nPickupModelA2) {
                color = 0xFFDFDFFFu;
            } else if (model == gpModelIndices->m_nPickupModel9E) {
                color = 0xBFFFBFFFu;
            } else if ((u32)(model - 0x14B) < 0x0B) {
                color = 0xCFCFFFFFu;
            } else if ((u32)(model - 0x156) < 3) {
                color = 0x9F9FFFFFu;
            } else if ((u32)(model - 0x15A) < 2) {
                color = 0xCFFF00FFu;
            } else if ((u32)(model - 0x15D) < 3) {
                color = 0x7FFF7FFFu;
            } else if ((u32)(model - 0x161) < 4) {
                color = 0xFFFF7FFFu;
            } else if (model == 0x160 || model == 0x15C) {
                color = 0xFFCF7FFFu;
            } else if ((u32)(model - 0x167) < 4) {
                color = 0xFF9FFFFFu;
            } else if ((u32)(model - 0x165) < 2) {
                color = 0xFF7FCFFFu;
            } else if (model == gpModelIndices->m_nPickupModel98 ||
                       model == gpModelIndices->m_nPickupModel9A) {
                display = 3;
                color = 0xB5FC00FFu;
            }

            if (gRadar == NULL) {
                CRadar_Alloc();
            }
            s32 handle = HudTailFn_00114f00(gRadar, 4, pos, color, 3);
            if (gRadar == NULL) {
                CRadar_Alloc();
            }
            HudTailFn_00115590(gRadar, handle, display);
            blip = handle;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_0043f428);
#endif

#ifdef NON_MATCHING
s32 LuaHudEnableToggle(void* luaState) __asm__("FUN_0043f8b0");
s32 LuaHudEnableToggle(void* luaState) {
    if (lua_type(luaState, 1) == 1) {
        if (lua_toboolean(luaState, 1) == 0) {
            if (TheHud == NULL) {
                CHud_Alloc();
            }
            TheHud->m_nUnk2C20 = 2;
        } else {
            if (TheHud == NULL) {
                CHud_Alloc();
            }
            TheHud->m_nUnk2C20 = 0;
        }
        return 0;
    }
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    lua_pushboolean(luaState, TheHud->m_nUnk2C20 != 2);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_0043f8b0);
#endif

INCLUDE_ASM("asm/nonmatchings/hud_tail", func_0043F978);

#ifdef NON_MATCHING
FrontendCustomWidget* FrontendCustomWidget_Ctor(FrontendCustomWidget* self) {
    GaragesNode_Init(self);
    self->m_pItemsBegin = NULL;
    self->m_pItemsEnd = NULL;
    self->m_pItemsCap = NULL;
    self->m_nSelected = 0;
    self->m_fUnk104 = 2.0f;
    self->m_vtable = gHudTail_00491FB0;
    self->m_nUnkDC = 0x50;
    self->m_nUnkE0 = 0x14;
    self->m_nUnkE4 = 300;
    self->m_nUnkE8 = 0x48;
    self->m_nUnkEC = 0x10;
    SetRGBA(&self->m_Color108, 0xFF, 0xFF, 0xFF, 0xFF);
    self->m_nUnk11C = 0;
    self->m_fUnk118 = 0.7f;
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    s32 mode = HudTailFn_002af330(gpMenuPrefs);
    self->m_nFlag128 = 0;
    self->m_nState12C = 0;
    self->m_nUnk124 = mode ^ 1;
    FrontendCustomWidget_PopulateItems(self);
    gHudTail_0048A9CC = self;

    CRGBA color;
    SetRGBA(&color, 0xFF, 0xFF, 0xFF, 200);
    self->m_Color108 = color;
    SetRGBA(&color, 0xF9, 0xE8, 0x5B, 0xFF);
    self->m_Color10C = color;
    SetRGBA(&color, 0x20, 0x20, 0x20, 0xFF);
    self->m_Color110 = color;
    SetRGBA(&color, 0xFF, 0x00, 0x00, 0xFF);
    self->m_Color114 = color;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_0043f988);
#endif

#ifdef NON_MATCHING
void FrontendCustomWidget_Dtor(FrontendCustomWidget* self, s32 flags) {
    self->m_vtable = gHudTail_00491FB0;
    gHudTail_0048A9CC = NULL;
    for (FrontendCustomWidgetItem* item = self->m_pItemsBegin; item != self->m_pItemsEnd; item++) {
    }
    FrontendCustomWidgetItem* begin = self->m_pItemsBegin;
    if (begin != NULL) {
        u32 oldBytes = (u32)(self->m_pItemsCap - begin) * sizeof(FrontendCustomWidgetItem);
        if (oldBytes < 0x101) {
            StlPoolFree(begin);
        } else {
            FreeMemory(begin);
        }
    }
    GaragesNode_Destroy(self, flags);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_0043fb88);
#endif

#ifdef NON_MATCHING
void FrontendCustomWidget_OnActivate(void* self) {
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (HudTailFn_002af330(gpMenuPrefs) == 1) {
        HudTailFn_00411d88(self);
        FrontendCustomWidget_ApplyFontScale(static_cast<FrontendCustomWidget*>(self));
        FrontendCustomWidget_FinishActivate(static_cast<FrontendCustomWidget*>(self));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_0043fc50);
#endif

#ifdef NON_MATCHING
void FrontendCustomWidget_OnDeactivate(FrontendCustomWidget* self) {
    ((void (*)(void))self->m_vtable[5])();
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_0043fcb8);
#endif

#ifdef NON_MATCHING
void FrontendCustomWidget_Update(FrontendCustomWidget* self) {
    HudTailFn_00411d88(self);
    void* manager = CMenuManager_GetInstance();
    if (HudTailFn_003b62d8(manager) == 1) {
        self->m_nState12C = 0;
        return;
    }
    FrontendCustomWidget_ApplyFontScale(self);
    FrontendCustomWidget_SyncMode(self);
    FrontendCustomWidget_UpdateSound(self);
    s32 count = (s32)(self->m_pItemsEnd - self->m_pItemsBegin);
    if (count != 0 && MenuWidget_IsFocused(self) != 0) {
        FrontendCustomWidget_UpdateInput(self);
        if (self->m_nFlag128 != 0) {
            self->m_nUnk11C = 0;
            FrontendCustomWidget_PreUpdateSelection();
            FrontendCustomWidget_UpdateSelection(self);
            FrontendCustomWidget_ReorderSelection(self);
            FrontendCustomWidget_ApplyReorderState(self);
            FrontendCustomWidget_UpdateReorderVisuals(self);
            FrontendCustomWidget_HandleBack(self, 0);
            FrontendCustomWidget_EnsureSource(self, self->m_nUnk11C);
        }
    } else if (self->m_nState12C == 0) {
        if (gpMenuPrefs == NULL) {
            MenuPrefs_Initialise();
        }
        u32 radio = HudTailFn_002af270(gpMenuPrefs);
        HudTailFn_002fac40(DMAudio, radio);
        if (gpMenuPrefs == NULL) {
            MenuPrefs_Initialise();
        }
        u32 language = HudTailFn_002af270(gpMenuPrefs) & 0xFF;
        HudTailFn_002fa898(DMAudio, language, 1, 0);
    }
    self->m_nState12C = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_0043fce0);
#endif

#ifdef NON_MATCHING
s32 FrontendCustomWidget_RefreshBounds(FrontendCustomWidget* self) {
    s32 result = HudTailFn_00410ab0(self);
    if (result != 0) {
        self->m_nUnkDC = self->m_y;
        self->m_nUnkE8 = self->m_h;
        self->m_nUnkE0 = self->m_x;
        self->m_nUnkE4 = self->m_w;
    }
    return result != 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_0043fe58);
#endif

#ifdef NON_MATCHING
void FrontendCustomWidget_PreUpdateSelection(void) __asm__("FUN_0043feb0");
void FrontendCustomWidget_PreUpdateSelection(void) {
}
#else
extern "C" void FrontendCustomWidget_PreUpdateSelection(void) {
}
#endif

#ifdef NON_MATCHING
f32 FrontendCustomWidget_GetSelectedItemY(FrontendCustomWidget* self) {
    u32 itemCount = (u32)(self->m_pItemsEnd - self->m_pItemsBegin);
    f32 scale = (f32)self->m_nSelected / (f32)itemCount;
    return scale * (f32)(self->m_nUnkE8 - self->m_nUnkEC / 2);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_0043feb8);
#endif

#ifdef NON_MATCHING
void FrontendCustomWidget_UpdateSelection(FrontendCustomWidget* self) {
    s32 count = (s32)(self->m_pItemsEnd - self->m_pItemsBegin);
    s32 index = self->m_nSelected;
    if ((u32)index >= (u32)count) {
        HudTailFn_0045f180((const char*)gHudTail_004C8F58);
        HudTailFn_004604f0();
    }
    s32 current = (s32)self->m_pItemsBegin[index].m_fValue;
    s32 target = (s32)FrontendCustomWidget_GetSelectedItemY(self);
    if (target < current) {
        FrontendCustomWidget_ScrollUp(self, current - target);
    } else if (current < target) {
        FrontendCustomWidget_ScrollDown(self, target - current);
    }
    if (HudTailFn_002874e0(CPad::GetPad(0)) != 0) {
        index = self->m_nSelected + 1;
        self->m_nSelected = (index > count - 1) ? (count - 1) : index;
    } else if (HudTailFn_00287490(CPad::GetPad(0)) != 0) {
        index = self->m_nSelected - 1;
        self->m_nSelected = (index >= 0) ? index : 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_0043ff50);
#endif

#ifdef NON_MATCHING
void FrontendCustomWidget_FinishActivate(FrontendCustomWidget* self) __asm__("FUN_00440090");
void FrontendCustomWidget_FinishActivate(FrontendCustomWidget* self) {
    (void)self;
}
#else
extern "C" void HudTailFn_00440090(void* param_1) {
    (void)param_1;
}
#endif

INCLUDE_ASM("asm/nonmatchings/hud_tail", func_00440098);

#ifdef NON_MATCHING
void FrontendCustomWidget_PopulateItems(FrontendCustomWidget* self) {
    self->m_pItemsEnd = self->m_pItemsBegin;

    s32 index = 0;
    while (true) {
        if (gpFrontendSource == NULL) {
            FrontendSource_Alloc();
        }
        s32 sourceCount = (s32)(gpFrontendSource->m_pEntriesEnd - gpFrontendSource->m_pEntriesBegin);
        if ((u32)sourceCount <= (u32)index) {
            break;
        }
        if (gpFrontendSource == NULL) {
            FrontendSource_Alloc();
        }

        FrontendCustomWidgetItem item;
        item.m_nId = gpFrontendSource->m_pIds[index];
        item.m_fValue = (f32)(index * self->m_nUnkEC);
        item.m_nUnk08 = 0;
        item.m_nUnk0C = 0;
        item.m_nUnk10 = 1;

        FrontendCustomWidgetItem* begin = self->m_pItemsBegin;
        FrontendCustomWidgetItem* end = self->m_pItemsEnd;
        if (end == self->m_pItemsCap) {
            s32 oldCount = (s32)(end - begin);
            s32 newCount = (oldCount != 0) ? (oldCount * 2) : 1;
            u32 newBytes = (u32)newCount * sizeof(FrontendCustomWidgetItem);

            FrontendCustomWidgetItem* newBuf;
            if (newBytes <= 0x100) {
                newBuf = (FrontendCustomWidgetItem*)StlPoolAlloc();
            } else {
                newBuf = (FrontendCustomWidgetItem*)AllocMemory(newBytes);
            }

            FrontendCustomWidgetItem* dst = newBuf;
            for (FrontendCustomWidgetItem* src = begin; src != end; src++) {
                if (dst != NULL) {
                    *dst = *src;
                }
                dst++;
            }
            if (dst != NULL) {
                *dst = item;
            }
            dst++;

            FrontendCustomWidgetItem* oldBegin = self->m_pItemsBegin;
            u32 oldBytes = (u32)(self->m_pItemsCap - oldBegin) * sizeof(FrontendCustomWidgetItem);
            if (oldBegin != NULL) {
                if (oldBytes <= 0x100) {
                    StlPoolFree(oldBegin);
                } else {
                    FreeMemory(oldBegin);
                }
            }
            self->m_pItemsBegin = newBuf;
            self->m_pItemsEnd = dst;
            self->m_pItemsCap = newBuf + newCount;
        } else {
            if (end != NULL) {
                *end = item;
            }
            self->m_pItemsEnd = end + 1;
        }
        index++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004400a0);
#endif

INCLUDE_ASM("asm/nonmatchings/hud_tail", func_00440418);

#ifdef NON_MATCHING
void FrontendCustomWidget_ScrollUp(FrontendCustomWidget* self, s32 delta) {
    s32 step = (delta >> 2) + 1;
    s32 count = (s32)(self->m_pItemsEnd - self->m_pItemsBegin);
    if (count == 0) {
        return;
    }
    for (s32 i = 0; i < count; i++) {
        if (i >= (s32)(self->m_pItemsEnd - self->m_pItemsBegin)) {
            HudTailFn_0045f180((const char*)gHudTail_004C8F58);
            HudTailFn_004604f0();
        }
        self->m_pItemsBegin[i].m_fValue -= (f32)step;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00440420);
#endif

#ifdef NON_MATCHING
void FrontendCustomWidget_ScrollDown(FrontendCustomWidget* self, s32 delta) {
    s32 step = (delta >> 2) + 1;
    s32 count = (s32)(self->m_pItemsEnd - self->m_pItemsBegin);
    if (count == 0) {
        return;
    }
    for (s32 i = 0; i < count; i++) {
        if (i >= (s32)(self->m_pItemsEnd - self->m_pItemsBegin)) {
            HudTailFn_0045f180((const char*)gHudTail_004C8F58);
            HudTailFn_004604f0();
        }
        self->m_pItemsBegin[i].m_fValue += (f32)step;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004404e8);
#endif

#ifdef NON_MATCHING
void FrontendCustomWidget_ApplyFontScale(FrontendCustomWidget* self) __asm__("FUN_004405b0");
void FrontendCustomWidget_ApplyFontScale(FrontendCustomWidget* self) {
    Font_SetScale(self->m_fUnk118);
    HudTailFn_003f4090(0);
}
#else
void HudTailFn_004405b0(int param_1) {
    Font_SetScale(*(float*)(param_1 + 0x118));
    HudTailFn_003f4090(0);
}
#endif

static inline FrontendCustomWidgetItem& CheckedWidgetItem(FrontendCustomWidget* self, s32 index) {
    s32 count = (s32)(self->m_pItemsEnd - self->m_pItemsBegin);
    if ((u32)index >= (u32)count) {
        HudTailFn_0045f180((const char*)gHudTail_004C8F58);
        HudTailFn_004604f0();
    }
    return self->m_pItemsBegin[index];
}

static inline void CheckedWidgetItemBounds(FrontendCustomWidget* self, s32 index) {
    FrontendCustomWidgetItem* begin = *(FrontendCustomWidgetItem* volatile*)&self->m_pItemsBegin;
    FrontendCustomWidgetItem* end = *(FrontendCustomWidgetItem* volatile*)&self->m_pItemsEnd;
    if ((u32)index >= (u32)(s32)(end - begin)) {
        HudTailFn_0045f180((const char*)gHudTail_004C8F58);
        HudTailFn_004604f0();
    }
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
void FrontendCustomWidget_ReorderSelection(FrontendCustomWidget* self) {
    s32 count = (s32)(self->m_pItemsEnd - self->m_pItemsBegin);
    if ((u32)count < 2) {
        return;
    }

    CPad* pad = CPad::GetPad(0);
    s32 bMoveUp = 0;
    if (pad->NewState.RightShoulder2 != 0) {
        bMoveUp = (pad->OldState.RightShoulder2 == 0);
    }

    pad = CPad::GetPad(0);
    s32 bMoveDown = 0;
    if (pad->NewState.LeftShoulder2 != 0) {
        bMoveDown = (pad->OldState.LeftShoulder2 == 0);
    }

    for (s32 i = 0; (u32)i < (u32)count; i++) {
        if (i != self->m_nSelected) {
            continue;
        }

        if (bMoveUp && i != count - 1) {
            FrontendCustomWidgetItem& curId = CheckedWidgetItem(self, i);
            u32 id = curId.m_nId;
            CheckedWidgetItemBounds(self, i);
            FrontendCustomWidgetItem& nextId = CheckedWidgetItem(self, i + 1);
            curId.m_nId = nextId.m_nId;
            CheckedWidgetItem(self, i + 1).m_nId = id;

            FrontendCustomWidgetItem& curUnk10 = CheckedWidgetItem(self, i);
            FrontendCustomWidgetItem& nextUnk10 = CheckedWidgetItem(self, i + 1);
            u32 unk10 = curUnk10.m_nUnk10;
            curUnk10.m_nUnk10 = nextUnk10.m_nUnk10;
            CheckedWidgetItem(self, i + 1).m_nUnk10 = unk10;

            FrontendCustomWidgetItem& curUnk0C = CheckedWidgetItem(self, i);
            FrontendCustomWidgetItem& nextUnk0C = CheckedWidgetItem(self, i + 1);
            f32 unk0C = curUnk0C.m_fUnk0C;
            curUnk0C.m_fUnk0C = nextUnk0C.m_fUnk0C;
            CheckedWidgetItem(self, i + 1).m_fUnk0C = unk0C;

            self->m_nUnk11C = 1;
            self->m_nSelected = self->m_nSelected + 1;
            return;
        }

        if (bMoveDown && i != 0) {
            FrontendCustomWidgetItem& curId = CheckedWidgetItem(self, i);
            u32 id = curId.m_nId;
            FrontendCustomWidgetItem& prevId = CheckedWidgetItem(self, i - 1);
            curId.m_nId = prevId.m_nId;
            CheckedWidgetItem(self, i - 1).m_nId = id;

            FrontendCustomWidgetItem& curUnk10 = CheckedWidgetItem(self, i);
            FrontendCustomWidgetItem& prevUnk10 = CheckedWidgetItem(self, i - 1);
            u32 unk10 = curUnk10.m_nUnk10;
            curUnk10.m_nUnk10 = prevUnk10.m_nUnk10;
            CheckedWidgetItem(self, i - 1).m_nUnk10 = unk10;

            FrontendCustomWidgetItem& curUnk0C = CheckedWidgetItem(self, i);
            FrontendCustomWidgetItem& prevUnk0C = CheckedWidgetItem(self, i - 1);
            f32 unk0C = curUnk0C.m_fUnk0C;
            curUnk0C.m_fUnk0C = prevUnk0C.m_fUnk0C;
            CheckedWidgetItem(self, i - 1).m_fUnk0C = unk0C;

            self->m_nUnk11C = 1;
            self->m_nSelected = self->m_nSelected - 1;
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004405d8);
#endif

#ifdef NON_MATCHING
void FrontendCustomWidget_ApplyReorderState(FrontendCustomWidget* self) __asm__("FUN_00440ab8");
void FrontendCustomWidget_ApplyReorderState(FrontendCustomWidget* self) {
    (void)self;
}
#else
extern "C" void HudTailFn_00440ab8(void* param_1) {
    (void)param_1;
}
#endif

#ifdef NON_MATCHING
void FrontendCustomWidget_UpdateReorderVisuals(FrontendCustomWidget* self) __asm__("FUN_00440ac0");
void FrontendCustomWidget_UpdateReorderVisuals(FrontendCustomWidget* self) {
    (void)self;
}
#else
extern "C" void HudTailFn_00440ac0(void* param_1) {
    (void)param_1;
}
#endif

#ifdef NON_MATCHING
void FrontendCustomWidget_EnsureSource(FrontendCustomWidget* self, s32 bChanged) __asm__("FUN_00440ac8");
void FrontendCustomWidget_EnsureSource(FrontendCustomWidget* self, s32 bChanged) {
    (void)self;
    if (bChanged != 0 && gpFrontendSource == NULL) {
        FrontendSource_Alloc();
    }
}
#else
void HudTailFn_00440ac8(s32 param_1, s32 param_2) {
    if (param_2 != 0 && gpFrontendSource == 0) {
        FrontendSource_Alloc();
    }
}
#endif

#ifdef NON_MATCHING
void FrontendCustomWidget_HandleBack(FrontendCustomWidget* self, s32 bForce) __asm__("FUN_00440af8");
void FrontendCustomWidget_HandleBack(FrontendCustomWidget* self, s32 bForce) {
    (void)self;
    CPad* pad = CPad::GetPad(0);
    bool bCircleJustPressed = false;
    if (pad->NewState.Circle != 0) {
        bCircleJustPressed = (pad->OldState.Circle == 0);
    }
    if ((bCircleJustPressed || bForce != 0) && gpFrontendSource == NULL) {
        FrontendSource_Alloc();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00440af8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void FrontendCustomWidget_SyncMode(FrontendCustomWidget* self) __asm__("FUN_00440b60");
void FrontendCustomWidget_SyncMode(FrontendCustomWidget* self) {
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    s32 mode = HudTailFn_002af330(gpMenuPrefs);
    if (mode == self->m_nUnk124) {
        return;
    }
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    self->m_nUnk124 = HudTailFn_002af330(gpMenuPrefs);
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    mode = HudTailFn_002af330(gpMenuPrefs);
    if (mode == 1) {
        if (gpFrontendSource == NULL) {
            FrontendSource_Alloc();
        }
    } else {
        if (gpFrontendSource == NULL) {
            FrontendSource_Alloc();
        }
        if (gpMenuPrefs == NULL) {
            MenuPrefs_Initialise();
        }
        u32 radio = HudTailFn_002af270(gpMenuPrefs);
        HudTailFn_002fac40(DMAudio, radio);
        if (gpMenuPrefs == NULL) {
            MenuPrefs_Initialise();
        }
        u32 language = HudTailFn_002af270(gpMenuPrefs) & 0xFF;
        HudTailFn_002fa898(DMAudio, language, 1, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00440b60);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void FrontendCustomWidget_OnAction(FrontendCustomWidget* self, s32 action) __asm__("FUN_00440c80");
void FrontendCustomWidget_OnAction(FrontendCustomWidget* self, s32 action) {
    if (self->m_nFlag128 == 0) {
        HudTailFn_00411e70(self, action);
    }
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (HudTailFn_002af330(gpMenuPrefs) != 1) {
        FrontendPageState* page = (FrontendPageState*)CMenuManager_GetFocusPage(CMenuManager_GetInstance());
        if (action == 6) {
            HudTailFn_00411e70(self, page->m_nAction);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00440c80);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void FrontendCustomWidget_UpdateInput(FrontendCustomWidget* self) __asm__("FUN_00440d20");
void FrontendCustomWidget_UpdateInput(FrontendCustomWidget* self) {
    if (self->m_nFlag128 != 0) {
        CPad* pad = CPad::GetPad(0);
        if (pad->NewState.Cross == 0 && pad->OldState.Cross != 0) {
            self->m_nFlag128 = 0;
        } else {
            pad = CPad::GetPad(0);
            if (pad->NewState.LeftShock == 0 && pad->OldState.LeftShock != 0) {
                self->m_nFlag128 = 0;
            }
        }
    } else {
        CPad* pad = CPad::GetPad(0);
        if (pad->NewState.Circle == 0 && pad->OldState.Circle != 0) {
            self->m_nFlag128 = 1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00440d20);
#endif

#ifdef NON_MATCHING
void FrontendCustomWidget_ResetSoundTimer(FrontendCustomWidget* self) __asm__("FUN_00440dd0");
void FrontendCustomWidget_ResetSoundTimer(FrontendCustomWidget* self) {
    HudTailFn_002fa8c8(DMAudio);
    self->m_nTimer130 = 0x14;
}
#else
void HudTailFn_00440dd0(u8* param_1) {
    HudTailFn_002fa8c8(DMAudio);
    *(u32*)(param_1 + 0x130) = 0x14;
}
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
void FrontendCustomWidget_UpdateSound(FrontendCustomWidget* self) __asm__("FUN_00440e08");
void FrontendCustomWidget_UpdateSound(FrontendCustomWidget* self) {
    if (self->m_nTimer130 > 0) {
        self->m_nTimer130 -= 1;
        return;
    }
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    u32 sound = HudTailFn_002af270(gpMenuPrefs) & 0xFF;
    HudTailFn_002fa898(DMAudio, sound, 1, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00440e08);
#endif

#ifdef NON_MATCHING
s32 ScriptCmdCreateVehicle(void* luaState) __asm__("FUN_00440e78");
s32 ScriptCmdCreateVehicle(void* luaState) {
    s32 modelId = (s32)luaL_checknumber(luaState, 1);
    f32 vec[4];
    HudTailFn_0021a2d8(vec, luaState, 2, 1);
    f32 angle = lua_tonumber(luaState, 3);

    f32 pos[4];
    pos[0] = vec[0];
    pos[1] = vec[1];
    pos[2] = vec[2];
    pos[3] = vec[3];

    ScriptHandle* handle = (ScriptHandle*)HudTailFn_00324388(angle, modelId, pos);
    HudTailFn_0042bbd0(luaState, handle);

    if (lua_isnumber(luaState, 4) == 0) {
        CVehicleModelInfo* model = NULL;
        if (modelId < CModelInfo::ms_numModelInfos) {
            CVehicleModelInfo** modelTable = (CVehicleModelInfo**)CModelInfo::ms_modelInfoPtrs;
            model = modelTable[modelId];
        }
        u8 colourCount = model->m_numColours;
        u32 randomColour = GetRandomNumber();
        u64 product = HudTailFn_00443bc8(randomColour, colourCount);
        u32 colourIndex = (u32)((product << 1) >> 32) & 0xFF;
        u32 colour1 = HudTailFn_00395e08(model, colourIndex);
        u32 colour2 = HudTailFn_00395ed0(model, colourIndex);
        handle->m_abColor1[0] = (u8)colour1;
        handle->m_abColor1[1] = (u8)(colour1 >> 8);
        handle->m_abColor1[2] = (u8)(colour1 >> 16);
        handle->m_abColor1[3] = (u8)(colour1 >> 24);
        handle->m_abColor2[0] = (u8)colour2;
        handle->m_abColor2[1] = (u8)(colour2 >> 8);
        handle->m_abColor2[2] = (u8)(colour2 >> 16);
        handle->m_abColor2[3] = (u8)(colour2 >> 24);
    } else {
        u32 colour1 = (u32)FloatToInt(lua_tonumber(luaState, 4));
        handle->m_abColor1[0] = (u8)(colour1 >> 24);
        handle->m_abColor1[1] = (u8)(colour1 >> 16);
        handle->m_abColor1[2] = (u8)(colour1 >> 8);
        handle->m_abColor1[3] = (u8)colour1;
        if (lua_isnumber(luaState, 5) != 0) {
            u32 colour2 = (u32)FloatToInt(lua_tonumber(luaState, 5));
            handle->m_abColor2[0] = (u8)(colour2 >> 24);
            handle->m_abColor2[1] = (u8)(colour2 >> 16);
            handle->m_abColor2[2] = (u8)(colour2 >> 8);
            handle->m_abColor2[3] = (u8)colour2;
        }
    }

    if (lua_type(luaState, 6) == 1 && lua_toboolean(luaState, 6) != 0) {
        handle->m_pPhysical88->m_nUnk154 |= 4;
        handle->m_pPhysical80->m_nUnk154 |= 4;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00440e78);
#endif

#ifdef NON_MATCHING
s32 ScriptCmdSendVehicleMsg(void* luaState) __asm__("FUN_00441158");
s32 ScriptCmdSendVehicleMsg(void* luaState) {
    ScriptHandle* handle = (ScriptHandle*)HudTailFn_0042baa8(luaState, 1);
    lua_tonumber(luaState, 2);
    if (handle != NULL) {
        ScriptMessageHeader msg;
        ScriptMessageExtra extra;
        msg.m_nSize = 0x0C;
        msg.m_nType = gHudTail_006EE258;
        msg.m_nIndex = handle->m_nIndex03;
        msg.m_nId = handle->m_nId08;
        if (handle->m_nIndex03 == ((NetworkSessionInfo*)gHudTail_006EDF34)->m_nLocalPlayerIndex) {
            extra.m_nValue = 0;
            HudTailFn_003289d0(&msg, handle->m_nIndex03, &extra, 1);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00441158);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 ScriptCmdSendVehicleActionA(void* luaState) __asm__("FUN_004411f0");
s32 ScriptCmdSendVehicleActionA(void* luaState) {
    ScriptHandle* handle = (ScriptHandle*)HudTailFn_0042baa8(luaState, 1);
    s32 result = 0;
    if (handle != NULL && handle->m_pPhysical80 != NULL) {
        ScriptMessageHeader msg;
        ScriptMessageExtra extra;
        msg.m_nSize = 0x0C;
        msg.m_nType = gHudTail_006F2760;
        msg.m_nIndex = handle->m_nIndex03;
        msg.m_nId = handle->m_nId08;
        if (handle->m_nIndex03 == ((NetworkSessionInfo*)gHudTail_006EDF34)->m_nLocalPlayerIndex) {
            extra.m_nValue = 0;
            HudTailFn_00331590(&msg, handle->m_nIndex03, &extra, 1);
        }
        result = 1;
    }
    lua_pushboolean(luaState, result);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004411f0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 ScriptCmdSendVehicleActionB(void* luaState) __asm__("FUN_00441298");
s32 ScriptCmdSendVehicleActionB(void* luaState) {
    ScriptHandle* handle = (ScriptHandle*)HudTailFn_0042baa8(luaState, 1);
    s32 result = 0;
    if (handle != NULL && handle->m_pPhysical80 != NULL) {
        ScriptMessageHeader msg;
        ScriptMessageExtra extra;
        msg.m_nSize = 0x0C;
        msg.m_nType = gHudTail_006F2768;
        msg.m_nIndex = handle->m_nIndex03;
        msg.m_nId = handle->m_nId08;
        if (handle->m_nIndex03 == ((NetworkSessionInfo*)gHudTail_006EDF34)->m_nLocalPlayerIndex) {
            extra.m_nValue = 0;
            HudTailFn_003315f8(&msg, handle->m_nIndex03, &extra, 1);
        }
        result = 1;
    }
    lua_pushboolean(luaState, result);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00441298);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 ScriptCmdCheckHandleFlag33(void* luaState) __asm__("FUN_00441340");
s32 ScriptCmdCheckHandleFlag33(void* luaState) {
    ScriptHandle* handle = (ScriptHandle*)HudTailFn_0042baa8(luaState, 1);
    if (handle == NULL) {
        return 0;
    }
    if (handle->m_pState == NULL) {
        u32 key;
        __builtin_memcpy(&key, handle->m_abId, 4);
        u8 out[0x10];
        handle->m_pState = (ScriptHandleState*)HudTailFn_0038e9f8(handle, &key, out);
        handle->m_nUnk04 = out[0];
    }
    lua_pushboolean(luaState, (s32)((handle->m_pState->m_nFlags >> 33) & 1));
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00441340);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 ScriptCmdCheckHandleStateCE(void* luaState) __asm__("FUN_004413d0");
s32 ScriptCmdCheckHandleStateCE(void* luaState) {
    ScriptHandle* handle = (ScriptHandle*)HudTailFn_0042baa8(luaState, 1);
    if (handle == NULL) {
        return 0;
    }
    if (handle->m_pState == NULL) {
        u32 key;
        __builtin_memcpy(&key, handle->m_abId, 4);
        u8 out[0x10];
        handle->m_pState = (ScriptHandleState*)HudTailFn_0038e9f8(handle, &key, out);
        handle->m_nUnk04 = out[0];
    }
    lua_pushboolean(luaState, handle->m_pState->m_nUnkCE >= 0);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004413d0);
#endif

#ifdef NON_MATCHING
s32 LuaGetHandlePosition(void* luaState) {
    ScriptHandle* handle = (ScriptHandle*)HudTailFn_0042baa8(luaState, 1);
    if (handle == NULL) {
        lua_pushnil(luaState);
    } else {
        CVectorPad pos = handle->m_pPhysical88->m_matrix.pos;
        HudTailFn_0021a2b0(luaState, &pos);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00441460);
#endif

#ifdef NON_MATCHING
s32 LuaGetHandleHealth(void* luaState) __asm__("FUN_004414d8");
s32 LuaGetHandleHealth(void* luaState) {
    ScriptHandle* handle = (ScriptHandle*)HudTailFn_0042baa8(luaState, 1);
    f32 health;
    if (handle == NULL) {
        health = -1.0f;
    } else {
        if (handle->m_pState == NULL) {
            u32 key;
            __builtin_memcpy(&key, handle->m_abId, 4);
            u8 out[0x10];
            handle->m_pState = (ScriptHandleState*)HudTailFn_0038e9f8(handle, &key, out);
            handle->m_nUnk04 = out[0];
        }
        if (handle->m_pState == NULL) {
            u32 key;
            __builtin_memcpy(&key, handle->m_abId, 4);
            u8 out[0x10];
            handle->m_pState = (ScriptHandleState*)HudTailFn_0038e9f8(handle, &key, out);
            handle->m_nUnk04 = out[0];
        }
        health = handle->m_pState->m_fUnk248;
        if (handle->m_pState->m_nUnkC2 == 5) {
            health = 0.0f;
        }
    }
    lua_pushnumber(luaState, health);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004414d8);
#endif

#ifdef NON_MATCHING
s32 LuaSetHandleHealth(void* luaState) __asm__("FUN_004415c0");
s32 LuaSetHandleHealth(void* luaState) {
    ScriptHandle* handle = (ScriptHandle*)HudTailFn_0042baa8(luaState, 1);
    f32 health = lua_tonumber(luaState, 2);
    if (handle != NULL) {
        if (handle->m_pState == NULL) {
            u32 key;
            __builtin_memcpy(&key, handle->m_abId, 4);
            u8 out[0x10];
            handle->m_pState = (ScriptHandleState*)HudTailFn_0038e9f8(handle, &key, out);
            handle->m_nUnk04 = out[0];
        }
        if (handle->m_pState->m_fUnk248 > 0.0f) {
            ScriptMessageFloat msg;
            ScriptMessageExtra extra;
            msg.m_nSize = 0x10;
            msg.m_nType = gHudTail_006EE2A8;
            msg.m_nIndex = handle->m_nIndex03;
            msg.m_nId = handle->m_nId08;
            msg.m_fValue = health;
            if (handle->m_nIndex03 == ((NetworkSessionInfo*)gHudTail_006EDF34)->m_nLocalPlayerIndex) {
                extra.m_nValue = 0;
                HudTailFn_003289f0(&msg, handle->m_nIndex03, &extra, 1);
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004415c0);
#endif

#ifdef NON_MATCHING
s32 LuaSendHandleVec3Message(void* luaState) __asm__("FUN_004416b8");
s32 LuaSendHandleVec3Message(void* luaState) {
    ScriptHandle* handle = (ScriptHandle*)HudTailFn_0042baa8(luaState, 1);
    f32 vec[4];
    HudTailFn_0021a2d8(vec, luaState, 2, 1);
    if (handle != NULL) {
        ScriptMessageVec3 msg;
        ScriptMessageExtra extra;
        msg.m_nSize = 0x18;
        msg.m_nType = gHudTail_006EE298;
        msg.m_nIndex = handle->m_nIndex03;
        msg.m_nId = handle->m_nId08;
        msg.m_afVec[0] = vec[0];
        msg.m_afVec[1] = vec[1];
        msg.m_afVec[2] = vec[2];
        if (handle->m_nIndex03 == ((NetworkSessionInfo*)gHudTail_006EDF34)->m_nLocalPlayerIndex) {
            extra.m_nValue = 0;
            HudTailFn_003289f8(&msg, handle->m_nIndex03, &extra, 1);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004416b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 LuaSendHandleIntMessage(void* luaState) {
    ScriptHandle* handle = GetScriptHandle(luaState, 1);
    lua_isnumber(luaState, 2);
    s32 value = static_cast<s32>(lua_tonumber(luaState, 2));
    if (handle != NULL) {
        ScriptMessageInt msg;
        ScriptMessageExtra extra;
        msg.m_nSize = 0x10;
        msg.m_nType = gHudTail_006EE2A0;
        msg.m_nIndex = handle->m_nIndex03;
        msg.m_nId = handle->m_nId08;
        msg.m_nValue = value;
        if (handle->m_nIndex03 == gNetworkSession->m_nLocalPlayerIndex) {
            extra.m_nValue = 0;
            HudTailFn_00328a20(&msg, handle->m_nIndex03, &extra, 1);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00441778);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 LuaGetHandleStateValue(void* luaState) __asm__("FUN_00441828");
s32 LuaGetHandleStateValue(void* luaState) {
    ScriptHandle* handle = (ScriptHandle*)HudTailFn_0042baa8(luaState, 1);
    if (handle == NULL) {
        return 0;
    }
    if (handle->m_pState == NULL) {
        u32 key;
        __builtin_memcpy(&key, handle->m_abId, 4);
        u8 out[0x10];
        handle->m_pState = (ScriptHandleState*)HudTailFn_0038e9f8(handle, &key, out);
        handle->m_nUnk04 = out[0];
    }
    s32 value = handle->m_pState->m_nUnkCD;
    if (value == -1) {
        if (handle->m_pState == NULL) {
            u32 key;
            __builtin_memcpy(&key, handle->m_abId, 4);
            u8 out[0x10];
            handle->m_pState = (ScriptHandleState*)HudTailFn_0038e9f8(handle, &key, out);
            handle->m_nUnk04 = out[0];
        }
        if (handle->m_pState->m_nUnkCE >= 0) {
            if (handle->m_pState == NULL) {
                u32 key;
                __builtin_memcpy(&key, handle->m_abId, 4);
                u8 out[0x10];
                handle->m_pState = (ScriptHandleState*)HudTailFn_0038e9f8(handle, &key, out);
                handle->m_nUnk04 = out[0];
            }
            value = 0;
        }
    }
    lua_pushnumber(luaState, (f32)value);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00441828);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 Lua_PushScriptHandleFlag(void* luaState) __asm__("FUN_00441950");
s32 Lua_PushScriptHandleFlag(void* luaState) {
    ScriptHandle* handle = (ScriptHandle*)HudTailFn_0042baa8(luaState, 1);
    if (handle == NULL) {
        return 0;
    }
    if (handle->m_pState == NULL) {
        u32 key;
        __builtin_memcpy(&key, handle->m_abId, 4);
        u8 out[0x10];
        handle->m_pState = (ScriptHandleState*)HudTailFn_0038e9f8(handle, &key, out);
        handle->m_nUnk04 = out[0];
    }
    if (handle->m_pState->m_nUnkCD == -1) {
        lua_pushstring(luaState, gHudTail_004C9028);
    } else {
        lua_pushstring(luaState, 0);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00441950);
#endif

#ifdef NON_MATCHING
s32 Lua_GetScriptHandleIndex(void* luaState) __asm__("FUN_004419f8");
s32 Lua_GetScriptHandleIndex(void* luaState) {
    ScriptHandle* handle = (ScriptHandle*)HudTailFn_0042baa8(luaState, 1);
    if (handle == NULL) {
        return 0;
    }
    if (handle->m_pState == NULL) {
        u32 key;
        __builtin_memcpy(&key, handle->m_abId, 4);
        u8 out[0x10];
        handle->m_pState = (ScriptHandleState*)HudTailFn_0038e9f8(handle, &key, out);
        handle->m_nUnk04 = out[0];
    }
    if ((handle->m_pState->m_nUnkCC & 1) == 0) {
        lua_pushnumber(luaState, -1.0f);
    } else {
        lua_pushnumber(luaState, (f32)handle->m_nIndex03);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004419f8);
#endif

#ifdef NON_MATCHING
s32 Lua_CheckScriptHandleActive(void* luaState) __asm__("FUN_00441ac0");
s32 Lua_CheckScriptHandleActive(void* luaState) {
    ScriptHandle* handle = (ScriptHandle*)HudTailFn_0042baa8(luaState, 1);
    f32 value;
    if (handle == NULL) {
        value = -1.0f;
    } else {
        if (handle->m_pState == NULL) {
            u32 key;
            __builtin_memcpy(&key, handle->m_abId, 4);
            u8 out[0x10];
            handle->m_pState = (ScriptHandleState*)HudTailFn_0038e9f8(handle, &key, out);
            handle->m_nUnk04 = out[0];
        }
        if ((handle->m_pState->m_nUnkCC & 1) == 0) {
            lua_pushnumber(luaState, -1.0f);
            return 1;
        }
        value = 0.0f;
    }
    lua_pushnumber(luaState, value);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00441ac0);
#endif

#ifdef NON_MATCHING
s32 Lua_EjectVehicleOccupants(void* luaState) __asm__("FUN_00441bc8");
s32 Lua_EjectVehicleOccupants(void* luaState) {
    ScriptHandle* handle = GetScriptHandle(luaState, 1);
    if (handle != NULL) {
        if (handle->m_nIndex03 == gNetworkSession->m_nLocalPlayerIndex) {
            CVehicle* veh = static_cast<CVehicle*>(handle->m_pPhysical80);
            if (veh->m_pDriver != NULL) {
                HudTailFn_003028b8(veh->m_pDriver, veh, 0);
            }
            for (s32 i = 0; i < static_cast<s32>(veh->m_nMaxPassengers); i++) {
                CPed* passenger = CVehicle_GetPassenger(veh, i);
                if (passenger != NULL) {
                    passenger = CVehicle_GetPassenger(veh, i);
                    HudTailFn_003028b8(passenger, veh, 0);
                }
            }
        } else {
            ScriptMessageInt msg;
            msg.m_nSize = 0x0C;
            msg.m_nType = gHudTail_006EE238;
            msg.m_nIndex = handle->m_nIndex03;
            msg.m_nId = handle->m_nId08;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00441bc8);
#endif

#ifdef NON_MATCHING
s32 Lua_SendVehicleBoolMessage(void* luaState) __asm__("FUN_00441ca8");
s32 Lua_SendVehicleBoolMessage(void* luaState) {
    ScriptHandle* handle = GetScriptHandle(luaState, 1);
    if (lua_type(luaState, 2) != 1 || handle == NULL) {
        return 0;
    }
    ScriptMessageInt msg;
    ScriptMessageExtra extra;
    msg.m_nSize = 0x10;
    msg.m_nType = gHudTail_006EE240;
    msg.m_nIndex = handle->m_nIndex03;
    msg.m_nId = handle->m_nId08;
    msg.m_nValue = (lua_toboolean(luaState, 2) != 0);
    if (handle->m_nIndex03 == gNetworkSession->m_nLocalPlayerIndex) {
        extra.m_nValue = 0;
        HudTailFn_003289b8(&msg, handle->m_nIndex03, &extra, 1);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00441ca8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 Lua_SendVehicleIntMessage(void* luaState) __asm__("FUN_00441d68");
s32 Lua_SendVehicleIntMessage(void* luaState) {
    ScriptHandle* handle = GetScriptHandle(luaState, 1);
    if (lua_isnumber(luaState, -1) == 0 || handle == NULL) {
        return 0;
    }
    ScriptMessageInt msg;
    ScriptMessageExtra extra;
    msg.m_nSize = 0x10;
    msg.m_nType = gHudTail_006EE248;
    msg.m_nIndex = handle->m_nIndex03;
    msg.m_nId = handle->m_nId08;
    msg.m_nValue = static_cast<s32>(lua_tonumber(luaState, -1));
    if (handle->m_nIndex03 == gNetworkSession->m_nLocalPlayerIndex) {
        extra.m_nValue = 0;
        HudTailFn_003289c0(&msg, handle->m_nIndex03, &extra, 1);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00441d68);
#endif

#ifdef NON_MATCHING
s32 Lua_SendVehicleBoolMessageFromStack(void* luaState) __asm__("FUN_00441e20");
s32 Lua_SendVehicleBoolMessageFromStack(void* luaState) {
    ScriptHandle* handle = GetScriptHandle(luaState, 1);
    if (lua_type(luaState, -1) != 1 || handle == NULL) {
        return 0;
    }
    ScriptMessageInt msg;
    ScriptMessageExtra extra;
    msg.m_nSize = 0x10;
    msg.m_nType = gHudTail_006EE260;
    msg.m_nIndex = handle->m_nIndex03;
    msg.m_nId = handle->m_nId08;
    msg.m_nValue = (lua_toboolean(luaState, -1) != 0);
    if (handle->m_nIndex03 == gNetworkSession->m_nLocalPlayerIndex) {
        extra.m_nValue = 0;
        HudTailFn_003289d8(&msg, handle->m_nIndex03, &extra, 1);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00441e20);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 LuaSetHandleColours(void* luaState) {
    ScriptHandle* handle = reinterpret_cast<ScriptHandle*>(HudTailFn_0042baa8(luaState, 1));
    if (lua_isnumber(luaState, 2) == 0) {
        return 0;
    }
    if (lua_isnumber(luaState, 3) == 0) {
        return 0;
    }
    if (handle == NULL) {
        return 0;
    }
    if (handle->m_nIndex03 != (s32)gNetworkSession->m_nLocalPlayerIndex) {
        return 0;
    }
    u32 color1 = (u32)FloatToInt(lua_tonumber(luaState, 2));
    u32 color2 = (u32)FloatToInt(lua_tonumber(luaState, 3));
    handle->m_abColor1[0] = (u8)(color1 >> 24);
    handle->m_abColor1[1] = (u8)(color1 >> 16);
    handle->m_abColor1[2] = (u8)(color1 >> 8);
    handle->m_abColor1[3] = (u8)color1;
    handle->m_abColor2[0] = (u8)(color2 >> 24);
    handle->m_abColor2[1] = (u8)(color2 >> 16);
    handle->m_abColor2[2] = (u8)(color2 >> 8);
    handle->m_abColor2[3] = (u8)color2;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00441ee0);
#endif

#ifdef NON_MATCHING
s32 LuaGetVehicleColour(void* luaState) {
    s32 index = (s32)lua_tonumber(luaState, 1);
    if (gHudTail_0048F04C == NULL) {
        HudTailFn_0046ff70();
    }
    u8* colors = gHudTail_0048F04C->m_pColourTable;
    u8* entry = colors + (index + 0x80) * 3;
    CRGBA col;
    SetRGBA(&col, entry[0], entry[1], entry[2], 0xFF);
    u8* bytes = reinterpret_cast<u8*>(&col);
    u32 value = ((u32)bytes[0] << 24) | ((u32)bytes[1] << 16) | ((u32)bytes[2] << 8) | (u32)bytes[3];
    lua_pushnumber(luaState, (f32)value);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00442010);
#endif

#ifdef NON_MATCHING
s32 LuaSendHandleColourMessage(void* luaState) {
    ScriptHandle* handle = reinterpret_cast<ScriptHandle*>(HudTailFn_0042baa8(luaState, 1));
    if (handle != NULL) {
        ScriptMessageHeader msg;
        ScriptMessageExtra extra;
        msg.m_nSize = 0x0C;
        msg.m_nType = gHudTail_006EE250;
        msg.m_nIndex = handle->m_nIndex03;
        msg.m_nId = handle->m_nId08;
        if (handle->m_nIndex03 == (s32)gNetworkSession->m_nLocalPlayerIndex) {
            extra.m_nValue = 0;
            HudTailFn_003289c8(&msg, handle->m_nIndex03, &extra, 1);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00442108);
#endif

#ifdef NON_MATCHING
s32 LuaCheckHandleFlag35(void* luaState) {
    ScriptHandle* handle = reinterpret_cast<ScriptHandle*>(HudTailFn_0042baa8(luaState, 1));
    if (handle != NULL) {
        if (handle->m_pState == NULL) {
            u32 key;
            __builtin_memcpy(&key, handle->m_abId, 4);
            u8 stateData[0x10];
            handle->m_pState = static_cast<ScriptHandleState*>(HudTailFn_0038e9f8(handle, &key, stateData));
            handle->m_nUnk04 = stateData[0];
        }
        if (handle->m_pState->m_nUnkC2 != 5) {
            if (handle->m_pState == NULL) {
                u32 key;
                __builtin_memcpy(&key, handle->m_abId, 4);
                u8 stateData[0x10];
                handle->m_pState = static_cast<ScriptHandleState*>(HudTailFn_0038e9f8(handle, &key, stateData));
                handle->m_nUnk04 = stateData[0];
            }
            if (((handle->m_pState->m_nFlags >> 35) & 1) == 0) {
                lua_pushboolean(luaState, 0);
            } else {
                lua_pushboolean(luaState, 1);
            }
            return 1;
        }
    }
    lua_pushboolean(luaState, 1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00442180);
#endif

#ifdef NON_MATCHING
s32 LuaGetHandleFloat24C(void* luaState) {
    ScriptHandle* handle = reinterpret_cast<ScriptHandle*>(HudTailFn_0042baa8(luaState, 1));
    f32 value;
    if (handle == NULL) {
        value = -1.0f;
    } else {
        if (handle->m_pState == NULL) {
            u32 key;
            __builtin_memcpy(&key, handle->m_abId, 4);
            u8 stateData[0x10];
            handle->m_pState = static_cast<ScriptHandleState*>(HudTailFn_0038e9f8(handle, &key, stateData));
            handle->m_nUnk04 = stateData[0];
        }
        value = handle->m_pState->m_fUnk24C;
    }
    lua_pushnumber(luaState, value);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00442270);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 LuaGetHandleStateByte250(void* luaState) {
    ScriptHandle* handle = reinterpret_cast<ScriptHandle*>(HudTailFn_0042baa8(luaState, 1));
    if (handle == NULL) {
        lua_pushnumber(luaState, -1.0f);
    } else {
        if (handle->m_pState == NULL) {
            u32 key;
            __builtin_memcpy(&key, handle->m_abId, 4);
            u8 stateData[0x10];
            handle->m_pState = static_cast<ScriptHandleState*>(HudTailFn_0038e9f8(handle, &key, stateData));
            handle->m_nUnk04 = stateData[0];
        }
        lua_pushnumber(luaState, (f32)handle->m_pState->m_nUnk250);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00442308);
#endif

#ifdef NON_MATCHING
s32 LuaResetHandleHornPattern(void* luaState) {
    ScriptHandle* handle = reinterpret_cast<ScriptHandle*>(HudTailFn_0042baa8(luaState, 1));
    if (handle != NULL && handle->m_pPhysical80 != NULL) {
        static_cast<CAutomobile*>(handle->m_pPhysical80)->m_nCarHornPattern = 0xFF;
    }
    return 0;
}
#else
extern "C" s32 LuaResetHandleHornPattern(void* param_1) {
    u8* p = HudTailFn_0042baa8(param_1, 1);
    if (p != 0) {
        u8* sub = *(u8**)(p + 0x80);
        if (sub != 0) {
            *(s8*)(sub + 0x2B8) = -1;
        }
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 LuaScaleHandleFrictionMoveSpeed(void* luaState) {
    ScriptHandle* handle = reinterpret_cast<ScriptHandle*>(HudTailFn_0042baa8(luaState, 1));
    f32 scale = lua_tonumber(luaState, 2);
    if (handle != NULL && handle->m_pPhysical80 != NULL) {
        CPhysical* phys = handle->m_pPhysical80;
        CVector vec;
        vec.x = phys->m_vecFrictionMoveSpeed.x * scale;
        vec.y = phys->m_vecFrictionMoveSpeed.y * scale;
        vec.z = phys->m_vecFrictionMoveSpeed.z * scale;
        SetFrictionMoveSpeed(phys, &vec);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004423e8);
#endif

#ifdef NON_MATCHING
s32 LuaDampHandleFrictionMoveSpeed(void* luaState) {
    ScriptHandle* handle = reinterpret_cast<ScriptHandle*>(HudTailFn_0042baa8(luaState, 1));
    lua_tonumber(luaState, 2);
    if (handle != NULL && handle->m_pPhysical80 != NULL) {
        CPhysical* phys = handle->m_pPhysical80;
        if (phys->m_vecFrictionMoveSpeed.MagnitudeSqr() <= 0.35f) {
            CVector vec;
            vec.x = phys->m_vecFrictionMoveSpeed.x * 0.925f;
            vec.y = phys->m_vecFrictionMoveSpeed.y * 0.925f;
            vec.z = phys->m_vecFrictionMoveSpeed.z * 0.925f;
            SetFrictionMoveSpeed(phys, &vec);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00442470);
#endif

#ifdef NON_MATCHING
s32 LuaDampHandleFrictionMoveSpeedByParam(void* luaState) {
    ScriptHandle* handle = reinterpret_cast<ScriptHandle*>(HudTailFn_0042baa8(luaState, 1));
    f32 threshold = lua_tonumber(luaState, 2);
    f32 scale = lua_tonumber(luaState, 3);
    if (handle != NULL && handle->m_pPhysical80 != NULL) {
        CPhysical* phys = handle->m_pPhysical80;
        if (phys->m_vecFrictionMoveSpeed.MagnitudeSqr() <= threshold) {
            CVector vec;
            vec.x = phys->m_vecFrictionMoveSpeed.x * scale;
            vec.y = phys->m_vecFrictionMoveSpeed.y * scale;
            vec.z = phys->m_vecFrictionMoveSpeed.z * scale;
            SetFrictionMoveSpeed(phys, &vec);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00442530);
#endif

#ifdef NON_MATCHING
s32 LuaGetHandleModelIndex(void* luaState) {
    ScriptHandle* handle = reinterpret_cast<ScriptHandle*>(HudTailFn_0042baa8(luaState, 1));
    f32 value;
    if (handle == NULL) {
        value = 0.0f;
    } else {
        CPhysical* phys;
        if (handle->m_nIndex03 == gNetworkSession->m_nLocalPlayerIndex) {
            phys = handle->m_pPhysical80;
        } else {
            phys = handle->m_pPhysical88;
        }
        s32 modelIndex = phys->m_nModelIndex;
        value = static_cast<f32>(static_cast<u32>(modelIndex));
    }
    lua_pushnumber(luaState, value);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004425f0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 LuaCheckVehicleModelType(void* luaState) {
    if (lua_isnumber(luaState, 1) == 0) {
        lua_pushboolean(luaState, 0);
    } else {
        s32 modelId = static_cast<s32>(lua_tonumber(luaState, 1));
        CVehicleModelInfo* model = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(modelId));
        if (model->m_vehicleType == 4) {
            lua_pushboolean(luaState, 1);
        } else {
            lua_pushboolean(luaState, 0);
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00442688);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 LuaTextSprite_BuildPrintNowMessage(void* luaState) {
    luaL_checknumber(luaState, 1);
    const char* text = luaL_checklstring(luaState, 2, 0);
    s32 x = static_cast<s32>(luaL_checknumber(luaState, 3));
    s32 y = static_cast<s32>(luaL_checknumber(luaState, 4));
    TextSpriteMessage msg;
    msg.m_nSize = static_cast<u16>(StrLen(text) + 0x0D);
    msg.m_nType = gHudTail_00718E50;
    msg.m_nX = x;
    msg.m_nY = y;
    StrCpy(msg.m_szText, text);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00442730);
#endif

#ifdef NON_MATCHING
void* LuaTextSprite_GetUserData(void* luaState) {
    luaL_checkudata(luaState, 1, gHudTail_004C94B8);
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004427d8);
#endif

#ifdef NON_MATCHING
void LuaPushTextSpriteHandle(void* luaState, TextSprite* sprite) {
    u32* userdata = static_cast<u32*>(lua_newuserdata(luaState, 4));
    *userdata = sprite->m_nHandle;
    luaL_getmetatable(luaState, gHudTail_004C94B8);
    lua_setmetatable(luaState, -2);
}
#else
extern "C" void HudTailFn_00442808(void* param_1, u8* param_2) {
    u32* p = (u32*)lua_newuserdata(param_1, 4);
    *p = *(u16*)(param_2 + 8);
    luaL_getmetatable(param_1, gHudTail_004C94B8);
    lua_setmetatable(param_1, -2);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 LuaTextSprite_Create(void* luaState) {
    s32 ownerId = static_cast<s32>(lua_tonumber(luaState, 1));
    f32 x = lua_tonumber(luaState, 2);
    f32 y = lua_tonumber(luaState, 3);
    TextSprite* sprite = static_cast<TextSprite*>(AllocMemory(sizeof(TextSprite)));
    s32 style = static_cast<s32>(lua_tonumber(luaState, 4));
    TextSprite* textObj = TextObj_Create(
        sprite, reinterpret_cast<void*>(ownerId), static_cast<u8>(style), x, y);
    LuaPushTextSpriteHandle(luaState, textObj);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00442860);
#endif

#ifdef NON_MATCHING
s32 LuaTextSprite_Pos(void* luaState) {
    TextSprite* sprite = static_cast<TextSprite*>(LuaTextSprite_GetUserData(luaState));
    if (sprite == NULL) {
        return 0;
    }
    if (lua_gettop(luaState) < 2) {
        FloatPair* pos = TextObj_GetTargetPosition(sprite);
        lua_pushnumber(luaState, pos->x);
        pos = TextObj_GetTargetPosition(sprite);
        lua_pushnumber(luaState, pos->y);
        return 2;
    }
    f32 x = luaL_checknumber(luaState, 2);
    f32 y = luaL_checknumber(luaState, 3);
    f32 duration = lua_tonumber(luaState, 4);
    TextObj_SetTargetPosition(sprite, x, y, duration);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00442918);
#endif

#ifdef NON_MATCHING
s32 LuaTextSprite_Text(void* luaState) {
    TextSprite* sprite = static_cast<TextSprite*>(LuaTextSprite_GetUserData(luaState));
    if (sprite == NULL) {
        return 0;
    }
    if (lua_gettop(luaState) < 2) {
        TextStringPair* pair = TextObj_GetString(sprite);
        lua_pushstring(luaState, pair->m_pText);
        return 1;
    }
    const char* text = luaL_checklstring(luaState, 2, 0);
    s32 len = StrLen(text);
    FXString outStr;
    HudTailFn_0046f8c0(&outStr, text, len);
    TextObj_SetString(sprite, &outStr);
    if (outStr.m_pEnd != gEmptyString) {
        void* heap = GetMainHeap();
        HeapFree(heap, outStr.m_pEnd);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004429e8);
#endif

#ifdef NON_MATCHING
s32 LuaTextSprite_Scale(void* luaState) {
    TextSprite* sprite = static_cast<TextSprite*>(LuaTextSprite_GetUserData(luaState));
    if (sprite == NULL) {
        return 0;
    }
    if (lua_gettop(luaState) < 2) {
        FloatPair* scale = static_cast<FloatPair*>(TextObj_GetScale(sprite));
        lua_pushnumber(luaState, scale->x);
        scale = static_cast<FloatPair*>(TextObj_GetScale(sprite));
        lua_pushnumber(luaState, scale->y);
        return 2;
    }
    f32 x = lua_tonumber(luaState, 2);
    f32 y = lua_tonumber(luaState, 3);
    f32 yScale = (y != 0.0f) ? y : x;
    TextObj_SetScale(x, yScale, sprite);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00442ab8);
#endif

#ifdef NON_MATCHING
s32 LuaTextSprite_Color(void* luaState) {
    TextSprite* sprite = static_cast<TextSprite*>(LuaTextSprite_GetUserData(luaState));
    s32 result = 0;
    if (sprite != NULL) {
        if (lua_gettop(luaState) < 2) {
            CRGBA* color = static_cast<CRGBA*>(HudTailFn_002e0860(sprite));
            u32 packed = (static_cast<u32>(color->r) << 24) |
                         (static_cast<u32>(color->g) << 16) |
                         (static_cast<u32>(color->b) << 8) |
                         static_cast<u32>(color->a);
            lua_pushnumber(luaState, static_cast<f32>(packed));
            result = 1;
        } else if (lua_gettop(luaState) < 3) {
            s32 value = HudTailFn_0021a520(luaState, 2);
            u32 packed = static_cast<u32>(value * 0x100 + 0xFF);
            CRGBA color;
            color.r = static_cast<u8>(packed >> 24);
            color.g = static_cast<u8>(packed >> 16);
            color.b = static_cast<u8>(packed >> 8);
            color.a = static_cast<u8>(packed);
            HudTailFn_002e07d8(sprite, &color);
            result = 0;
        } else {
            CRGBA color;
            color.r = static_cast<u8>(static_cast<s32>(luaL_checknumber(luaState, 2)));
            color.g = static_cast<u8>(static_cast<s32>(luaL_checknumber(luaState, 3)));
            color.b = static_cast<u8>(static_cast<s32>(luaL_checknumber(luaState, 4)));
            color.a = static_cast<u8>(static_cast<s32>(luaL_checknumber(luaState, 5)));
            HudTailFn_002e07d8(sprite, &color);
            result = 0;
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00442b88);
#endif

#ifdef NON_MATCHING
s32 LuaTextSprite_Width(void* luaState) {
    TextSprite* sprite = static_cast<TextSprite*>(LuaTextSprite_GetUserData(luaState));
    if (sprite == NULL) {
        return 0;
    }
    if (lua_gettop(luaState) < 2) {
        s32 value = HudTailFn_0024c2c8(sprite);
        lua_pushnumber(luaState, static_cast<f32>(value));
        return 1;
    }
    f32 value = luaL_checknumber(luaState, 2);
    HudTailFn_0024c260(sprite, static_cast<s32>(value));
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00442d18);
#endif

#ifdef NON_MATCHING
s32 LuaTextSprite_Option(void* luaState) {
    TextSprite* sprite = static_cast<TextSprite*>(LuaTextSprite_GetUserData(luaState));
    if (sprite == NULL) {
        return 0;
    }
    if (lua_gettop(luaState) < 2) {
        s32 value = HudTailFn_0024c138(sprite);
        lua_pushnumber(luaState, static_cast<f32>(value));
        return 1;
    }
    f32 value = luaL_checknumber(luaState, 2);
    HudTailFn_0024c0d0(sprite, static_cast<s32>(value));
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00442da8);
#endif

#ifdef NON_MATCHING
s32 LuaTextSprite_Style(void* luaState) {
    TextSprite* sprite = static_cast<TextSprite*>(LuaTextSprite_GetUserData(luaState));
    if (sprite == NULL) {
        return 0;
    }
    if (lua_gettop(luaState) < 2) {
        s32 value = HudTailFn_0024c200(sprite);
        lua_pushnumber(luaState, static_cast<f32>(value));
        return 1;
    }
    f32 value = luaL_checknumber(luaState, 2);
    HudTailFn_0024c198(sprite, static_cast<s32>(value));
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00442e38);
#endif

#ifdef NON_MATCHING
s32 LuaTextSprite_Remove(void* luaState) {
    s32* handle = static_cast<s32*>(luaL_checkudata(luaState, 1, gHudTail_004C94B8));
    if (handle != NULL && *handle != -1) {
        *handle = -1;
    }
    return 0;
}
#else
extern "C" s32 LuaTextSprite_Remove(void* param_1) {
    s32* p = (s32*)luaL_checkudata(param_1, 1, gHudTail_004C94B8);
    if (p != 0 && *p != -1) {
        *p = -1;
    }
    return 0;
}
#endif

s32 HudTailFn_00442f10(void) {
    if (TheHud == 0) {
        CHud_Alloc();
    }
    HudTailFn_0031ca18(TheHud, -1, -1);
    return 0;
}

#ifdef NON_MATCHING
s32 LuaTextSprite_Order(void* luaState) {
    TextSprite* sprite = static_cast<TextSprite*>(LuaTextSprite_GetUserData(luaState));
    if (sprite == NULL) {
        return 0;
    }
    if (lua_gettop(luaState) < 2) {
        f32 value = HudTailFn_002e0928(sprite);
        lua_pushnumber(luaState, value);
        return 1;
    }
    f32 value = luaL_checknumber(luaState, 2);
    HudTailFn_002e08c0(sprite, value);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00442f58);
#endif

#ifdef NON_MATCHING
s32 LuaTextSprite_Flash(void* luaState) {
    TextSprite* sprite = static_cast<TextSprite*>(LuaTextSprite_GetUserData(luaState));
    if (sprite == NULL) {
        return 0;
    }
    if (lua_gettop(luaState) < 2) {
        s32 value = static_cast<s32>(HudTailFn_0024c3a0(sprite));
        lua_pushnumber(luaState, static_cast<f32>(value));
        return 1;
    }
    s32 value = static_cast<s32>(luaL_checknumber(luaState, 2));
    HudTailFn_0024c338(sprite, value);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00442fe0);
#endif

INCLUDE_ASM("asm/nonmatchings/hud_tail", func_00443070);

#ifdef NON_MATCHING
void RegisterPrintNowMessage(u32 enabled, u32 messageId) {
    if (messageId == 0xFFFF && enabled != 0) {
        gHudTail_00718E50 = 0x33;
        gHudTail_0072A65C = reinterpret_cast<u32>(gHudTail_004C94C8);
    }
}
#else
extern "C" void RegisterPrintNowMessage(u32 param_1, u32 param_2) {
    if (param_2 == 0xFFFF && param_1 != 0) {
        gHudTail_00718E50 = 0x33;
        gHudTail_0072A65C = (u32)gHudTail_004C94C8;
    }
}
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
void InitialisePrintNowMessage(void) {
    RegisterPrintNowMessage(1, 0xFFFF);
}
#else
extern "C" void InitialisePrintNowMessage(void) {
    RegisterPrintNowMessage(1, 0xFFFF);
}
#endif

#ifdef NON_MATCHING
void RunStartupCallbacks(void) {
    while (*gHudTail_0048A9D0 != NULL) {
        void (*callback)(void) = *gHudTail_0048A9D0++;
        callback();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004430d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void RunShutdownCallbacks(void) {
    s32 count = gHudTail_0048EDE4[0].m_nCount;
    if (count == -1) {
        count = 0;
        for (s32 i = 1; gHudTail_0048EDE4[i].m_nCount != 0; i++) {
            count = i;
        }
    }
    for (s32 i = count; i > 0; i--) {
        gHudTail_0048EDE4[i].m_pCallback();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00443128);
#endif

#ifdef NON_MATCHING
void HudTailFn_004431d8(void) {
    if (gHudTail_00718E58 == 0) {
        gHudTail_00718E58 = 1;
        return RunShutdownCallbacks();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004431d8);
#endif

#ifdef NON_MATCHING
extern const u8 gHudTail_004C96F0[] __asm__("D_004C96F0");
extern const u8 gHudTail_004C97F0[] __asm__("D_004C97F0");
extern const u8 gHudTail_004C95F0[] __asm__("D_004C95F0");

union LibgccDiUnion {
    struct {
        u32 high;
        u32 low;
    } s;
    u64 ll;
};

#define LIBGCC_LL_B 0x10000UL
#define LIBGCC_LL_LOWPART(t)  ((u32)(t) % LIBGCC_LL_B)
#define LIBGCC_LL_HIGHPART(t) ((u32)(t) / LIBGCC_LL_B)

#define LIBGCC_UDIV_QRND(q, r, n1, n0, d) \
    do { \
        u32 __d1 = LIBGCC_LL_HIGHPART(d); \
        u32 __d0 = LIBGCC_LL_LOWPART(d); \
        u32 __q1 = (n1) / __d1; \
        u32 __r1 = (n1) % __d1; \
        u32 __m = __q1 * __d0; \
        __r1 = __r1 * LIBGCC_LL_B | LIBGCC_LL_HIGHPART(n0); \
        if (__r1 < __m) { \
            __q1--; \
            __r1 += (d); \
            if (__r1 >= (d)) { \
                if (__r1 < __m) { \
                    __q1--; \
                    __r1 += (d); \
                } \
            } \
        } \
        __r1 -= __m; \
        u32 __q0 = __r1 / __d1; \
        u32 __r0 = __r1 % __d1; \
        __m = __q0 * __d0; \
        __r0 = __r0 * LIBGCC_LL_B | LIBGCC_LL_LOWPART(n0); \
        if (__r0 < __m) { \
            __q0--; \
            __r0 += (d); \
            if (__r0 >= (d)) { \
                if (__r0 < __m) { \
                    __q0--; \
                    __r0 += (d); \
                } \
            } \
        } \
        __r0 -= __m; \
        (q) = __q1 * LIBGCC_LL_B | __q0; \
        (r) = __r0; \
    } while (0)

#define LIBGCC_SUB_DDMMSS(sh, sl, ah, al, bh, bl) \
    do { \
        u32 __x = (al) - (bl); \
        (sh) = (ah) - (bh) - (__x > (al)); \
        (sl) = __x; \
    } while (0)

#define LIBGCC_CLZ(count, x, table) \
    do { \
        u32 __xr = (x); \
        u32 __a; \
        __a = __xr < (1U << 8) ? (__xr < (1U << 4) ? 0 : 4) \
            : (__xr < (1U << 12) ? 8 : 12); \
        (count) = 32 - ((table)[__xr >> __a] + __a); \
    } while (0)

template <const u8* ClzTable>
static inline u64 LibgccUdivmoddi4(u64 n, u64 d, u64* rp) {
    LibgccDiUnion ww;
    LibgccDiUnion nn;
    LibgccDiUnion dd;
    LibgccDiUnion rr;
    u32 d0, d1, n0, n1, n2;
    u32 q0, q1;
    u32 b, bm;

    nn.ll = n;
    dd.ll = d;

    d0 = dd.s.low;
    d1 = dd.s.high;
    n0 = nn.s.low;
    n1 = nn.s.high;

    if (d1 == 0) {
        if (d0 > n1) {
            LIBGCC_CLZ(bm, d0, ClzTable);
            if (bm != 0) {
                d0 = d0 << bm;
                n1 = (n1 << bm) | (n0 >> (32 - bm));
                n0 = n0 << bm;
            }
            LIBGCC_UDIV_QRND(q0, n0, n1, n0, d0);
            q1 = 0;
        } else {
            if (d0 == 0) {
                d0 = 1 / d0;
            }
            LIBGCC_CLZ(bm, d0, ClzTable);
            if (bm == 0) {
                n1 -= d0;
                q1 = 1;
            } else {
                b = 32 - bm;
                d0 = d0 << bm;
                n2 = n1 >> b;
                n1 = (n1 << bm) | (n0 >> b);
                n0 = n0 << bm;
                LIBGCC_UDIV_QRND(q1, n1, n2, n1, d0);
            }
            LIBGCC_UDIV_QRND(q0, n0, n1, n0, d0);
        }
        if (rp != 0) {
            rr.s.low = n0 >> bm;
            rr.s.high = 0;
            *rp = rr.ll;
        }
    } else {
        if (d1 > n1) {
            q0 = 0;
            q1 = 0;
            if (rp != 0) {
                rr.s.low = n0;
                rr.s.high = n1;
                *rp = rr.ll;
            }
        } else {
            LIBGCC_CLZ(bm, d1, ClzTable);
            if (bm == 0) {
                if (n1 > d1 || n0 >= d0) {
                    q0 = 1;
                    LIBGCC_SUB_DDMMSS(n1, n0, n1, n0, d1, d0);
                } else {
                    q0 = 0;
                }
                q1 = 0;
                if (rp != 0) {
                    rr.s.low = n0;
                    rr.s.high = n1;
                    *rp = rr.ll;
                }
            } else {
                u32 m1, m0;
                b = 32 - bm;
                d1 = (d1 << bm) | (d0 >> b);
                d0 = d0 << bm;
                n2 = n1 >> b;
                n1 = (n1 << bm) | (n0 >> b);
                n0 = n0 << bm;
                LIBGCC_UDIV_QRND(q0, n1, n2, n1, d1);
                u64 prod = (u64)q0 * d0;
                m1 = (u32)(prod >> 32);
                m0 = (u32)prod;
                if (m1 > n1 || (m1 == n1 && m0 > n0)) {
                    q0--;
                    LIBGCC_SUB_DDMMSS(m1, m0, m1, m0, d1, d0);
                }
                q1 = 0;
                if (rp != 0) {
                    LIBGCC_SUB_DDMMSS(n1, n0, n1, n0, m1, m0);
                    rr.s.low = (n1 << b) | (n0 >> bm);
                    rr.s.high = n1 >> bm;
                    *rp = rr.ll;
                }
            }
        }
    }

    ww.s.low = q0;
    ww.s.high = q1;
    return ww.ll;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s64 HudTailFn_004431f8(s64 a, s64 b) {
    u64 u = (u64)a;
    u64 v = (u64)b;
    bool neg = false;
    if (a < 0) {
        u = 0 - u;
        neg = true;
    }
    if (b < 0) {
        v = 0 - v;
        neg = !neg;
    }
    u64 q = LibgccUdivmoddi4<gHudTail_004C95F0>(u, v, (u64*)0);
    if (neg) {
        q = 0 - q;
    }
    return (s64)q;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004431f8);
#endif

#ifdef NON_MATCHING
void HudTailFn_004438e8(u32 param_1) {
    RunStartupCallbacks();
    HudTailFn_0045e370();
    return HudTailFn_0046d928(param_1);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004438e8);
#endif

s64 HudTailFn_00443918(float param_1) {
    s64 res;
    if (param_1 < 0.0f) {
        res = -HudTailFn_00443958(-param_1);
    } else {
        res = HudTailFn_00443958(param_1);
    }
    return res;
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
s64 HudTailFn_00443958(float param_1) {
    u64 value = fptodp(param_1);
    if (HudTailFn_00445138(value, 0) < 0) {
        return 0;
    }
    u64 scaled = HudTailFn_00444c10(value, 0x3DF0000000000000ULL);
    u64 shifted = (u64)(u32)HudTailFn_004452d8(scaled) << 32;
    u64 adjusted;
    if ((s64)shifted < 0) {
        u64 half = (shifted >> 1) | (shifted & 1);
        u64 conv = HudTailFn_00443a50((s64)half);
        adjusted = HudTailFn_00444b50(conv, conv);
    } else {
        adjusted = HudTailFn_00443a50((s64)shifted);
    }
    u64 result = HudTailFn_00444ba8(value, adjusted);
    if (HudTailFn_00445138(result, 0) >= 0) {
        shifted += (u32)HudTailFn_004452d8(result);
    } else {
        u64 neg = HudTailFn_00444ba8(0, result);
        shifted -= (u32)HudTailFn_004452d8(neg);
    }
    return (s64)shifted;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00443958);
#endif

#ifdef NON_MATCHING
u64 HudTailFn_00443a50(s64 param_1) {
    u64 hi = HudTailFn_00445188((u64)(param_1 >> 32));
    hi = HudTailFn_00444c10(hi, 0x40F0000000000000ULL);
    hi = HudTailFn_00444c10(hi, 0x40F0000000000000ULL);
    s32 lo = (s32)param_1;
    u64 loVal = HudTailFn_00445188((u64)(s64)lo);
    if (lo < 0) {
        loVal = HudTailFn_00444b50(loVal, 0x41F0000000000000ULL);
    }
    return HudTailFn_00444b50(hi, loVal);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00443a50);
#endif

#ifdef NON_MATCHING
f32 HudTailFn_00443ae8(s64 param_1) {
    u64 bits = (u64)param_1;
    if ((bits >= 0x0020000000000000ULL && bits <= 0xFFE0000000000000ULL) && ((bits & 0x7FF) != 0)) {
        bits |= 0x800;
    }
    u64 hi = HudTailFn_00445188((u64)(s64)(s32)(bits >> 32));
    hi = HudTailFn_00444c10(hi, 0x40F0000000000000ULL);
    hi = HudTailFn_00444c10(hi, 0x40F0000000000000ULL);
    s32 lo = (s32)(u32)bits;
    u64 loVal = HudTailFn_00445188((u64)(s64)lo);
    if (lo < 0) {
        loVal = HudTailFn_00444b50(loVal, 0x41F0000000000000ULL);
    }
    u64 result = HudTailFn_00444b50(hi, loVal);
    return HudTailFn_004453a8(result);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00443ae8);
#endif

#ifdef NON_MATCHING
u64 HudTailFn_00443bc8(u64 a, u64 b) {
    u32 aLo = (u32)a;
    u32 aHi = (u32)(a >> 32);
    u32 bLo = (u32)b;
    u32 bHi = (u32)(b >> 32);
    u64 lo = (u64)aLo * (u64)bLo;
    s64 hi = (s32)(lo >> 32) + (s64)(s32)aLo * (s32)bHi + (s64)(s32)aHi * (s32)bLo;
    return ((u64)hi << 32) | (u32)lo;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00443bc8);
#endif

INCLUDE_ASM("asm/nonmatchings/hud_tail", func_00443C28);

#ifdef NON_MATCHING
extern const u8 gHudTail_004C96F0[] __asm__("D_004C96F0");
extern const u8 gHudTail_004C97F0[] __asm__("D_004C97F0");

extern const u8 gHudTail_004C96F0[] __asm__("D_004C96F0");
extern const u8 gHudTail_004C97F0[] __asm__("D_004C97F0");


extern "C" u64 HudTailFn_00443c30(u64 n, u64 d) {
    return LibgccUdivmoddi4<gHudTail_004C96F0>(n, d, (u64*)0);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00443c30);
#endif

INCLUDE_ASM("asm/nonmatchings/hud_tail", func_004441FC);

#ifdef NON_MATCHING
extern "C" u64 HudTailFn_00444200(u64 u, u64 v) {
    u64 w;
    (void)LibgccUdivmoddi4<gHudTail_004C97F0>(u, v, &w);
    return w;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00444200);
#endif

INCLUDE_ASM("asm/nonmatchings/hud_tail", func_00444734);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
u64 HudTailFn_00444740(void* param_1) {
    DpParts* parts = (DpParts*)param_1;
    u32 cls = parts->cls;
    u64 mantissa = parts->mantissa;
    u32 exp = 0;
    u64 frac = 0;
    if (cls < 2) {
        exp = 0x7FF;
        frac = mantissa | 0x8000000000000ULL;
    } else if (cls == 4) {
        exp = 0x7FF;
        frac = 0;
    } else if (cls == 2) {
        frac = 0;
    } else if (mantissa == 0) {
        frac = 0;
    } else {
        s32 e = parts->exp;
        if (e < -0x3FE) {
            u32 shift = (u32)(-0x3FE - e);
            if (shift < 0x39) {
                mantissa >>= shift;
            } else {
                mantissa = 0;
            }
            frac = mantissa >> 8;
        } else if (e >= 0x400) {
            exp = 0x7FF;
            frac = 0;
        } else {
            exp = (u32)(e + 0x3FF);
            if ((mantissa & 0xFF) == 0x80) {
                if ((mantissa & 0x100) != 0) {
                    mantissa += 0x80;
                }
            } else {
                mantissa += 0x7F;
            }
            if (mantissa < 0x2000000000000000ULL) {
                frac = mantissa >> 8;
            } else {
                mantissa >>= 1;
                exp = (u32)(e + 0x400);
                frac = mantissa >> 8;
            }
        }
    }
    return (frac & 0x000FFFFFFFFFFFFFULL) |
           ((u64)(exp & 0x7FF) << 52) |
           ((u64)(u32)parts->sign << 63);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00444740);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void HudTailFn_00444870(u64* src, DpParts* dst) {
    u64 bits = *src;
    u64 mantissa = bits & 0x000FFFFFFFFFFFFFULL;
    dst->sign = (s32)(bits >> 63);
    u32 exp = (u32)((bits >> 52) & 0x7FF);
    if (exp == 0) {
        dst->cls = 2;
        return;
    }
    if (exp != 0x7FF) {
        dst->mantissa = (mantissa << 8) | 0x1000000000000000ULL;
        dst->exp = (s32)exp - 0x3FF;
        dst->cls = 3;
        return;
    }
    if (mantissa == 0) {
        dst->cls = 4;
        return;
    }
    if ((bits & 0x0008000000000000ULL) != 0) {
        dst->cls = 1;
    } else {
        dst->cls = 0;
    }
    dst->mantissa = mantissa;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00444870);
#endif

INCLUDE_ASM("asm/nonmatchings/hud_tail", func_00444908);

#ifdef NON_MATCHING
DpParts* HudTailFn_00444910(DpParts* a, DpParts* b, DpParts* res) {
    u32 acls = a->cls;
    if (acls < 2) {
        return a;
    }
    u32 bcls = b->cls;
    if (bcls < 2) {
        return b;
    }
    if (acls == 4) {
        if (bcls != 4) {
            return a;
        }
        if (a->sign == b->sign) {
            return a;
        }
        return &gHudTail_00718E60;
    }
    if (bcls == 4) {
        return b;
    }
    if (bcls == 2) {
        if (acls == 2) {
            *res = *a;
            res->sign = a->sign & b->sign;
            return res;
        }
        return a;
    }
    if (acls == 2) {
        return b;
    }

    s32 aexp = a->exp;
    s32 bexp = b->exp;
    u64 amant = a->mantissa;
    u64 bmant = b->mantissa;
    s32 expDiff = aexp - bexp;
    if (expDiff < 0) {
        expDiff = -expDiff;
    }
    s32 outExp;
    if (expDiff < 0x40) {
        if (bexp < aexp) {
            do {
                bexp++;
                bmant = (bmant >> 1) | (bmant & 1);
            } while (bexp < aexp);
            outExp = bexp;
        } else {
            outExp = bexp;
            if (aexp < bexp) {
                s32 shift = bexp - aexp;
                do {
                    amant = (amant >> 1) | (amant & 1);
                    shift--;
                } while (shift != 0);
            }
        }
    } else {
        if (bexp < aexp) {
            bmant = 0;
            outExp = aexp;
        } else {
            amant = 0;
            outExp = bexp;
        }
    }

    s32 asign = a->sign;
    s32 bsign = b->sign;
    u64 mant;
    if (asign == bsign) {
        res->sign = asign;
        res->exp = outExp;
        mant = amant + bmant;
        res->mantissa = mant;
    } else {
        s64 diff = (asign != 0) ? ((s64)bmant - (s64)amant)
                                : ((s64)amant - (s64)bmant);
        if (diff < 0) {
            res->sign = 1;
            res->exp = outExp;
            res->mantissa = (u64)(-diff);
        } else {
            res->sign = 0;
            res->exp = outExp;
            res->mantissa = (u64)diff;
        }
        mant = res->mantissa;
        if (mant - 1 < 0x0FFFFFFFFFFFFFFFULL) {
            do {
                mant <<= 1;
                res->mantissa = mant;
                res->exp = res->exp - 1;
            } while (mant - 1 < 0x0FFFFFFFFFFFFFFFULL);
        }
    }
    res->cls = 3;
    if (mant > 0x1FFFFFFFFFFFFFFFULL) {
        res->mantissa = (mant >> 1) | (mant & 1);
        res->exp = res->exp + 1;
    }
    return res;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00444910);
#endif

#ifdef NON_MATCHING
u64 HudTailFn_00444b50(u64 a, u64 b) {
    DpParts pa;
    DpParts pb;
    DpParts pr;
    HudTailFn_00444870(&a, &pa);
    HudTailFn_00444870(&b, &pb);
    void* r = HudTailFn_00444910(&pa, &pb, &pr);
    return HudTailFn_00444740(r);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00444b50);
#endif

#ifdef NON_MATCHING
u64 HudTailFn_00444ba8(u64 a, u64 b) {
    DpParts pa;
    DpParts pb;
    DpParts pr;
    HudTailFn_00444870(&a, &pa);
    HudTailFn_00444870(&b, &pb);
    pb.sign ^= 1;
    void* r = HudTailFn_00444910(&pa, &pb, &pr);
    return HudTailFn_00444740(r);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00444ba8);
#endif

#ifdef NON_MATCHING
u64 HudTailFn_00444c10(u64 a, u64 b) {
    DpParts pa;
    DpParts pb;
    DpParts out;
    HudTailFn_00444870(&a, &pa);
    HudTailFn_00444870(&b, &pb);

    DpParts* result = &out;
    if (pa.cls < 2) {
        pa.sign = (pa.sign != pb.sign);
        result = &pa;
    } else if (pb.cls < 2) {
        pb.sign = (pa.sign != pb.sign);
        result = &pb;
    } else if (pa.cls == 4) {
        if (pb.cls == 2) {
            result = &gHudTail_00718E60;
        } else {
            pa.sign = (pa.sign != pb.sign);
            result = &pa;
        }
    } else if (pb.cls == 4) {
        if (pa.cls == 2) {
            result = &gHudTail_00718E60;
        } else {
            pb.sign = (pa.sign != pb.sign);
            result = &pb;
        }
    } else if (pa.cls == 2) {
        pa.sign = (pa.sign != pb.sign);
        result = &pa;
    } else if (pb.cls == 2) {
        pb.sign = (pb.sign != pa.sign);
        result = &pb;
    } else {
        u64 paLow = pa.mantissa & 0xFFFFFFFFULL;
        u64 paHigh = pa.mantissa >> 32;
        u64 pbLow = pb.mantissa & 0xFFFFFFFFULL;
        u64 pbHigh = pb.mantissa >> 32;

        u64 p0 = HudTailFn_00443bc8(pbLow, paLow);
        u64 p1 = HudTailFn_00443bc8(pbHigh, paLow);
        u64 p2 = HudTailFn_00443bc8(pbLow, paHigh);
        u64 p3 = HudTailFn_00443bc8(pbHigh, paHigh);

        u64 cross = p1 + p2;
        u64 lo = p0 + (cross << 32);
        s32 exp = pa.exp + pb.exp + 4;
        u64 hi = (((u64)(cross < p1) << 32) | (u64)(lo < p0)) + (cross >> 32) + p3;
        s32 sign = (pa.sign != pb.sign);

        if (hi > 0x1FFFFFFFFFFFFFFFULL) {
            do {
                exp++;
                if ((hi & 1) != 0) {
                    lo = (lo >> 1) | 0x8000000000000000ULL;
                }
                hi >>= 1;
            } while (hi > 0x1FFFFFFFFFFFFFFFULL);
        }
        if (hi < 0x1000000000000000ULL) {
            do {
                hi <<= 1;
                exp--;
                if ((lo & 0x8000000000000000ULL) != 0) {
                    hi |= 1;
                }
                lo <<= 1;
            } while (hi < 0x1000000000000000ULL);
        }
        if ((hi & 0xFF) == 0x80) {
            if ((hi & 0x100) == 0) {
                if (lo != 0) {
                    hi += 0x80;
                }
            } else {
                hi += 0x80;
            }
        }
        out.cls = 3;
        out.sign = sign;
        out.exp = exp;
        out.mantissa = hi;
        result = &out;
    }
    return HudTailFn_00444740(result);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00444c10);
#endif

#ifdef NON_MATCHING
u64 HudTailFn_00444eb8(u64 a, u64 b) {
    DpParts pa;
    DpParts pb;
    HudTailFn_00444870(&a, &pa);
    HudTailFn_00444870(&b, &pb);
    if (pa.cls < 2) {
        return HudTailFn_00444740(&pa);
    }
    if (pb.cls < 2) {
        return HudTailFn_00444740(&pb);
    }
    pa.sign ^= pb.sign;
    if (pa.cls == 4) {
        if (pb.cls == 4) {
            return HudTailFn_00444740(&gHudTail_00718E60);
        }
        return HudTailFn_00444740(&pa);
    }
    if (pa.cls == 2) {
        if (pb.cls == 2) {
            return HudTailFn_00444740(&gHudTail_00718E60);
        }
        return HudTailFn_00444740(&pa);
    }
    if (pb.cls == 4) {
        pa.mantissa = 0;
        pa.exp = 0;
        return HudTailFn_00444740(&pa);
    }
    if (pb.cls == 2) {
        pa.cls = 4;
        return HudTailFn_00444740(&pa);
    }

    u64 rem = pa.mantissa;
    u64 den = pb.mantissa;
    pa.exp = pa.exp - pb.exp;
    if (rem < den) {
        pa.exp -= 1;
        rem <<= 1;
    }
    u64 quot = 0;
    u64 bit = 1ULL << 60;
    bool cond = rem < den;
    while (true) {
        if (!cond) {
            quot |= bit;
            rem -= den;
        }
        bit >>= 1;
        rem <<= 1;
        if (bit == 0) {
            break;
        }
        cond = rem < den;
    }
    if ((quot & 0xFF) == 0x80) {
        if ((quot & 0x100) != 0) {
            quot += 0x80;
        } else if (rem != 0) {
            quot += 0x80;
        }
    }
    pa.mantissa = quot;
    return HudTailFn_00444740(&pa);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00444eb8);
#endif

INCLUDE_ASM("asm/nonmatchings/hud_tail", func_0044501C);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 HudTailFn_00445020(void* param_1, void* param_2) {
    DpParts* a = (DpParts*)param_1;
    DpParts* b = (DpParts*)param_2;
    u32 aCls = a->cls;
    u32 bCls = b->cls;
    if (aCls < 2 || bCls < 2) {
        return 1;
    }
    if (aCls == 4) {
        if (bCls == 4) {
            return b->sign - a->sign;
        }
        return (a->sign == 0) ? 1 : -1;
    }
    if (bCls == 4) {
        return (b->sign == 0) ? -1 : 1;
    }
    if (aCls == 2) {
        if (bCls == 2) {
            return 0;
        }
        return (b->sign != 0) ? 1 : -1;
    }
    if (bCls == 2) {
        return (a->sign == 0) ? 1 : -1;
    }
    if (a->sign != b->sign) {
        return (a->sign == 0) ? 1 : -1;
    }
    if (a->exp != b->exp) {
        if (a->exp < b->exp) {
            return (a->sign == 0) ? -1 : 1;
        }
        return (a->sign == 0) ? 1 : -1;
    }
    if (a->mantissa == b->mantissa) {
        return 0;
    }
    if (a->mantissa < b->mantissa) {
        return (a->sign == 0) ? -1 : 1;
    }
    return (a->sign == 0) ? 1 : -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00445020);
#endif

#ifdef NON_MATCHING
s32 HudTailFn_00445138(u64 a, u64 b) {
    DpParts pa;
    DpParts pb;
    HudTailFn_00444870(&a, &pa);
    HudTailFn_00444870(&b, &pb);
    return HudTailFn_00445020(&pa, &pb);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00445138);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
u64 HudTailFn_00445188(u64 param) {
    s32 value = (s32)param;
    DpParts d;
    d.cls = 3;
    d.sign = (s32)((u32)value >> 31);
    if (value == 0) {
        d.cls = 2;
        return HudTailFn_00444740(&d);
    }
    d.exp = 0x3C;
    if (d.sign != 0) {
        if (value == (s32)0x80000000) {
            return 0xC1E0000000000000ULL;
        }
        d.mantissa = (u64)(s64)(-value);
    } else {
        d.mantissa = (u64)(s64)value;
    }
    while (d.mantissa <= 0x0FFFFFFFFFFFFFFFULL) {
        d.mantissa <<= 1;
        d.exp--;
    }
    return HudTailFn_00444740(&d);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00445188);
#endif

#ifdef NON_MATCHING
s32 HudTailFn_00445240(u64 a) {
    DpParts p;
    HudTailFn_00444870(&a, &p);
    if (p.cls <= 2) {
        return 0;
    }
    if (p.cls != 4) {
        if (p.exp < 0) {
            return 0;
        }
        if (p.exp < 0x1F) {
            s32 value = (s32)(p.mantissa >> (0x3C - p.exp));
            if (p.sign != 0) {
                return (s32)(0u - (u32)value);
            }
            return value;
        }
    }
    return (p.sign != 0) ? (s32)0x80000000u : 0x7FFFFFFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00445240);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 HudTailFn_004452d8(u64 value) {
    DpParts p;
    HudTailFn_00444870(&value, &p);
    if (p.cls == 2 || p.cls < 2) {
        return 0;
    }
    if (p.sign != 0) {
        return 0;
    }
    if (p.cls != 4) {
        if (p.exp < 0) {
            return 0;
        }
        if (p.exp < 0x20) {
            if (p.exp < 0x3D) {
                return (s32)(p.mantissa >> (0x3C - p.exp));
            }
            return (s32)(p.mantissa << (p.exp - 0x3C));
        }
    }
    return 0xFFFFFFFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004452d8);
#endif

struct UnkPackD {
    u32 a, b, c;
    u64 d;
};
u64 HudTailFn_00445378(u32 a, u32 b, u32 c, u64 d) {
    UnkPackD s;
    s.a = a;
    s.b = b;
    s.c = c;
    s.d = d;
    return HudTailFn_00444740(&s);
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
f32 HudTailFn_004453a8(u64 a) {
    DpParts pa;
    HudTailFn_00444870(&a, &pa);
    u32 mant = (u32)(pa.mantissa >> 30);
    if ((pa.mantissa & 0x3FFFFFFF) != 0) {
        mant |= 1;
    }
    return HudTailFn_004455d0(pa.cls, pa.sign, pa.exp, mant);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004453a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
f32 HudTailFn_00445400(void* param_1) {
    FpParts* parts = (FpParts*)param_1;
    u32 cls = parts->cls;
    u32 mantissa = parts->mantissa;
    u32 exp = 0;
    u32 frac = 0;
    if (cls < 2) {
        exp = 0xFF;
        frac = mantissa | 0x100000;
    } else if (cls == 4) {
        exp = 0xFF;
        frac = 0;
    } else if (cls == 2) {
        frac = 0;
    } else if (mantissa == 0) {
        frac = 0;
    } else {
        s32 e = parts->exp;
        if (e < -0x7E) {
            u32 shift = (u32)(-0x7E - e);
            if (shift < 0x1A) {
                mantissa >>= shift;
            } else {
                mantissa = 0;
            }
            frac = mantissa >> 7;
        } else if (e >= 0x80) {
            exp = 0xFF;
            frac = 0;
        } else {
            exp = (u32)(e + 0x7F);
            if ((mantissa & 0x7F) == 0x40) {
                if ((mantissa & 0x80) != 0) {
                    mantissa += 0x40;
                }
            } else {
                mantissa += 0x3F;
            }
            if ((s32)mantissa >= 0) {
                frac = mantissa >> 7;
            } else {
                mantissa >>= 1;
                exp = (u32)(e + 0x80);
                frac = mantissa >> 7;
            }
        }
    }
    u32 bits = (frac & 0x7FFFFF) |
               ((exp & 0xFF) << 23) |
               ((u32)parts->sign << 31);
    f32 result;
    __builtin_memcpy(&result, &bits, sizeof(bits));
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00445400);
#endif

#ifdef NON_MATCHING
void HudTailFn_00445510(float* param_1, void* param_2) {
    u32* out = (u32*)param_2;
    u32 bits = *(u32*)param_1;
    u32 frac = bits & 0x7FFFFF;
    u32 exp = (bits >> 23) & 0xFF;
    out[1] = bits >> 31;
    if (exp == 0) {
        out[0] = 2;
        return;
    }
    if (exp != 0xFF) {
        out[3] = (frac << 7) | 0x40000000;
        out[2] = exp - 0x7F;
        out[0] = 3;
        return;
    }
    if (frac == 0) {
        out[0] = 4;
        return;
    }
    out[0] = (bits & 0x100000) ? 1 : 0;
    out[3] = frac;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00445510);
#endif

INCLUDE_ASM("asm/nonmatchings/hud_tail", func_004455A0);

struct UnkPackF {
    u32 a, b, c, d;
};
f32 HudTailFn_004455d0(u32 a, u32 b, u32 c, u32 d) {
    UnkPackF s;
    s.a = a;
    s.b = b;
    s.c = c;
    s.d = d;
    return HudTailFn_00445400(&s);
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
u64 fptodp(float f) {
    float val = f;
    UnkPackF s;
    HudTailFn_00445510(&val, &s);
    return HudTailFn_00445378(s.a, s.b, s.c, (u64)s.d << 30);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00445600);
#endif

extern "C" void HudTailFn_00445640(void) {
}

extern "C" void HudTailFn_00445648(void) {
}

#ifdef NON_MATCHING
void HudTailFn_00445650(void) {
    HudTailFn_004604f0();
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00445650);
#endif

void HudTailFn_00445660(void) {
    gHudTail_0048A9D4();
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
u64 HudTailFn_00445688(u32 a, u32 b, u64 c) {
    return StrCmp((void*)a, (void*)b) ? 0 : c;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00445688);
#endif

extern "C" void HudTailFn_004456B8(void) {
}

#ifdef NON_MATCHING
void* HudTailFn_004456c0(void) {
    EhContext* ctx = (EhContext*)HudTailFn_002bd208(sizeof(EhContext));
    if (ctx == 0) {
        HudTailFn_00445660();
    }
    ZeroMemory(ctx, 0, sizeof(EhContext));
    ctx->m_pUnk04 = (u32)&ctx->m_nUnk10;
    return ctx;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004456c0);
#endif

void HudTailFn_00445718(void) {
    gHudTail_0048A9D8();
}

__asm__(".balign 8\n");
s32 HudTailFn_00445740(void) {
    return (s32)gHudTail_0048A9D8() + 8;
}

void HudTailFn_00445768(void) {
    void* (*p)(void) = HudTailFn_00445790;
    gHudTail_0048A9D8 = p;
    p();
}

#ifdef NON_MATCHING
void* HudTailFn_00445790(void) {
    if (gHudTail_00718E98 == 0) {
        gHudTail_00718E98 = 1;
        ZeroMemory(gHudTail_00718E88, 0, sizeof(EhContextStatic));
        EhContextStatic* ctx = (EhContextStatic*)gHudTail_00718E88;
        ctx->m_pUnk04 = (u32)&gHudTail_00718EA0;
    }
    return gHudTail_00718E88;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00445790);
#endif

s32 HudTailFn_004457f8(void) {
    return (s32)gHudTail_0048A9D8() + 4;
}

#ifdef NON_MATCHING
void HudTailFn_00445820(void) {
    struct CleanupNode {
        u32 m_pNext;
        u32 m_pFunc;
        u32 m_nArg;
    };
    struct UnwindFrame {
        u32 m_pPrev;
        u32 m_nUnk04;
        u32 m_pSavedFp;
        u32 m_pLanding;
        u32 m_pSavedSp;
    };
    struct EhContext {
        u32 m_nUnk00;
        u32 m_pFrame;
        u32 m_nUnk08;
    };
    EhContext* ctx = (EhContext*)gHudTail_0048A9D8();
    UnwindFrame* curFrame = (UnwindFrame*)ctx->m_pFrame;
    UnwindFrame frame;
    if (curFrame->m_nUnk04 != 0) {
        frame.m_pPrev = (u32)curFrame;
        frame.m_nUnk04 = 0;
        frame.m_pSavedFp = (u32)&frame;
        frame.m_pLanding = (u32)&&landing;
        frame.m_pSavedSp = (u32)&frame;
        ctx->m_pFrame = (u32)&frame;
        CleanupNode* node = (CleanupNode*)curFrame->m_nUnk04;
        while (node != NULL) {
            CleanupNode* next = (CleanupNode*)node->m_pNext;
            u32 arg = node->m_nArg;
            void (*fn)(u32, s32) = (void (*)(u32, s32))node->m_pFunc;
            curFrame->m_nUnk04 = (u32)next;
            fn(arg, 2);
            node = (CleanupNode*)curFrame->m_nUnk04;
        }
        ctx->m_pFrame = (u32)curFrame;
    }
    goto unwind;
landing:
    HudTailFn_00445660();
unwind:
    {
        UnwindFrame* top;
        u32 prev;
        if (ctx->m_nUnk08 == 0) {
            goto call_terminate;
        }
        top = (UnwindFrame*)ctx->m_pFrame;
        prev = top->m_pPrev;
        if (prev != 0) {
            goto pop;
        }
    call_terminate:
        HudTailFn_00445660();
        top = (UnwindFrame*)ctx->m_pFrame;
        prev = top->m_pPrev;
    pop:
        ctx->m_pFrame = prev;
        void* landingTarget = (void*)top->m_pLanding;
        goto *landingTarget;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00445820);
#endif

INCLUDE_ASM("asm/nonmatchings/hud_tail", func_00445994);

INCLUDE_ASM("asm/nonmatchings/hud_tail", func_00445AF8);

INCLUDE_ASM("asm/nonmatchings/hud_tail", func_00445B00);

#ifdef NON_MATCHING
struct RangeTableEntry {
    u32 m_nStart;
    u32 m_nEnd;
    u32 m_nValue;
};

extern "C" u32 HudTailFn_00445b08(u32 key, RangeTableEntry* table);

u32 HudTailFn_00445b08(u32 key, RangeTableEntry* table) {
    s32 best = -1;
    if (table != NULL) {
        s32 index = 0;
        RangeTableEntry* entry = table;
        if (entry->m_nStart != 0xFFFFFFFF) {
            do {
                if (key >= entry->m_nStart && key < entry->m_nEnd) {
                    if (best == -1 ||
                        (entry->m_nEnd <= table[best].m_nEnd && entry->m_nStart >= table[best].m_nStart)) {
                        best = index;
                    }
                } else {
                    if (best >= 0 && key < entry->m_nStart) {
                        break;
                    }
                }
                entry++;
                index++;
            } while (entry->m_nStart != 0xFFFFFFFF);
        }
        if (best != -1) {
            return table[best].m_nValue;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00445b08);
#endif

#ifdef NON_MATCHING
struct EhHandlerTableEntry {
    u32 m_nStart;
    u32 m_nEnd;
    u32 m_nValue;
    u32 m_pTypeInfo;
};

struct EhSearchFrameArg {
    u32 m_nUnk00;
    u32 m_nPc;
};

u32 HudTailFn_00445be0(u32* frameArg, u32 tableBase, void* context, u32 flag, u32* output) {
    typedef u32 (*EhMatchHandler)(void*, u32, u32);
    u32 result = 0;
    *output = 1;
    if (tableBase == 0) {
        return result;
    }
    u32 entriesBase = tableBase + 8;
    s32 index = 0;
    u32 key;
    if (flag != 0) {
        index = ((s32)((u32)frameArg - entriesBase)) >> 4;
        key = ((EhSearchFrameArg*)frameArg)->m_nPc - 1;
        EhHandlerTableEntry* first = (EhHandlerTableEntry*)(entriesBase + index * 16);
        if (first->m_nStart != 0xFFFFFFFF) {
            index++;
        }
    } else {
        key = (u32)frameArg - 1;
    }
    EhHandlerTableEntry* entry = (EhHandlerTableEntry*)(entriesBase + index * 16);
    if (entry->m_nStart == 0xFFFFFFFF) {
        return result;
    }
    do {
        if (key >= entry->m_nStart && key < entry->m_nEnd) {
            if (entry->m_pTypeInfo == 0) {
                if (result == 0) {
                    result = entry->m_nValue;
                }
            } else {
                EhMatchHandler handler = *(EhMatchHandler*)context;
                if (handler != 0 && handler(context, entry->m_pTypeInfo, tableBase) != 0) {
                    if (result == 0) {
                        result = entry->m_nValue;
                    }
                    *output = 0;
                    return result;
                }
            }
        }
        entry++;
    } while (entry->m_nStart != 0xFFFFFFFF);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00445be0);
#endif

#ifdef NON_MATCHING
u32 HudTailFn_00445d28(s32 reg, EhRegContext* ctx) {
    while (ctx->m_abRegType[reg] == 2) {
        reg = (s32)ctx->m_aSlots[reg].m_nOffset;
    }
    if (ctx->m_abRegType[reg] != 1) {
        HudTailFn_004604f0();
    }
    return ctx->m_nBase + ctx->m_aSlots[reg].m_nOffset;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00445d28);
#endif

#ifdef NON_MATCHING
void HudTailFn_00445db0(s32 reg, EhRegContext* srcCtx, EhRegContext* dstCtx) {
    u32* src = (u32*)HudTailFn_00445d28(reg, srcCtx);
    u32* dst = (u32*)HudTailFn_00445d28(reg, dstCtx);
    s32 size;
    if (reg < 0x1F) {
        size = 0x10;
    } else if (reg > 0x3F) {
        size = 4;
    } else {
        size = 8;
    }
    MemCpy(dst, src, size);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00445db0);
#endif

#ifdef NON_MATCHING
extern "C" EhRegContext* HudTailFn_00445e30(u32 param_1, EhRegContext* param_2, EhRegContext* param_3);

EhRegContext* HudTailFn_00445e30(u32 param_1, EhRegContext* param_2, EhRegContext* param_3) {
    EhRegContext* result = HudTailFn_004471f8(param_1, param_3);
    if (result == NULL) {
        return NULL;
    }
    u16 reg = result->m_nUnk298;
    if (param_2->m_abRegType[reg] == 0) {
        result->m_nBase = param_2->m_nBase;
    } else {
        u32 value = *(u32*)HudTailFn_00445d28(reg, param_2);
        result->m_nBase = value;
    }
    result->m_nBase += result->m_nUnk08;
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00445e30);
#endif

extern "C" void HudTailFn_00445ec0(void) {
}

#ifdef NON_MATCHING
u32 HudTailFn_00445ec8(void* ctxArg, u32 pcArg, void* fallbackArg, void** framePtrArg) {
    EhUnwindContext* ctx = (EhUnwindContext*)ctxArg;
    s32 originalPc = (s32)pcArg;
    EhRegContext* fallbackState = (EhRegContext*)fallbackArg;
    EhRegContext** framePtr = (EhRegContext**)framePtrArg;

    s32 result = 0;
    s32 ctxPc = ctx->m_nPc;
    s32 pendingHandler = (ctx->m_nHandlerTable != 0);
    s32 savedAc = 0;
    s32 savedA8 = 0;
    s32 savedResult = 0;
    s32 savedPc = 0;
    s32 outputFlag = 0;

    EhFrameStateOut bufA;
    EhFrameStateOut bufB;
    EhRegContext* state = *framePtr;
    EhRegContext* buffer = &bufA.m_Context;
    s32 curPc = originalPc;
    EhRegContext* frame = NULL;

    while (true) {
        EhRegContext* oldState = state;
        frame = (EhRegContext*)HudTailFn_00445e30(curPc, oldState, buffer);
        buffer = oldState;
        if (frame == NULL) {
            break;
        }

        bool isPersonality = false;
        if (frame->m_nUnk04 != 0) {
            isPersonality = (*(s32*)frame->m_nUnk04 == -2);
        }

        s32 handlerResult;
        if (pendingHandler) {
            pendingHandler = 0;
            handlerResult = (s32)HudTailFn_00445be0((u32*)ctx->m_nHandlerTable, frame->m_nUnk04,
                                              (void*)(u32)ctxPc, 1, (u32*)&outputFlag);
            ctx->m_nHandlerTable = 0;
        } else if (isPersonality) {
            handlerResult = (s32)HudTailFn_00445be0((u32*)(u32)curPc, frame->m_nUnk04,
                                              (void*)(u32)ctxPc, 0, (u32*)&outputFlag);
        } else {
            handlerResult = (s32)HudTailFn_00445b08((u32)curPc, (RangeTableEntry*)frame->m_nUnk04);
        }
        result = handlerResult;

        if (result != 0) {
            if (outputFlag == 0) {
                savedAc = 0;
                break;
            }
            if (savedA8 == 0) {
                for (s32 i = 0; i < (s32)(0x2F0 / 4); i++) {
                    ((u32*)&bufB.m_Context)[i] = ((u32*)frame)[i];
                }
                savedA8 = 1;
                savedAc = 1;
                savedResult = result;
                savedPc = curPc;
            }
        }

        s32 returnReg = frame->m_nReturnReg;
        u32* slot = (u32*)(u32)HudTailFn_00445d28(returnReg, frame);
        curPc = (s32)slot[0] - 1;
        state = frame;
    }

    if (savedA8 != 0) {
        frame = &bufB.m_Context;
        curPc = savedPc;
        result = savedResult;
        if (savedAc != 0) {
            HudTailFn_00445ec0();
        }
    }

    if (result == 0) {
        HudTailFn_00445660();
        ctx->m_nResult = 0;
    } else {
        ctx->m_nResult = result;
    }

    EhRegContext* outState = fallbackState;
    if (curPc != originalPc) {
        for (s32 i = 0; i < (s32)(0x2F0 / 4); i++) {
            ((u32*)frame)[i] = ((u32*)fallbackState)[i];
        }
        outState = frame;
        if (originalPc != curPc) {
            s32 walkPc = originalPc;
            EhRegContext* walkState = outState;
            EhRegContext* walkBuf = buffer;
            while (true) {
                EhRegContext* res = (EhRegContext*)HudTailFn_00445e30(walkPc, walkState, walkBuf);
                EhRegContext* oldWalkState = walkState;
                walkState = res;
                walkBuf = oldWalkState;

                u16 returnReg = res->m_nReturnReg;
                for (s32 reg = 0; reg < 0x4F; reg++) {
                    if (reg != (s32)returnReg && res->m_abRegType[reg] != 0) {
                        HudTailFn_00445db0(reg, res, fallbackState);
                        returnReg = res->m_nReturnReg;
                    }
                }
                u32* slot = (u32*)(u32)HudTailFn_00445d28(returnReg, res);
                s32 nextPc = (s32)slot[0] - 1;
                if (nextPc == curPc) {
                    outState = res;
                    break;
                }
                walkPc = nextPc;
            }
        }
    }
    *framePtr = outState;
    return (u32)result;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00445ec8);
#endif

#ifdef NON_MATCHING
s32 HudTailFn_004461f8(void) {
    u8* ctx = (u8*)gHudTail_0048A9D8();
    if (*(s32*)(ctx + 8) == 0) {
        HudTailFn_00445660();
    }
    EhFrameStateOut state;
    EhFrameStateOut copy;
fde_pc:
    EhRegContext* result = HudTailFn_004471f8((u32)&&fde_pc, &state.m_Context);
    if (result == NULL) {
        HudTailFn_00445660();
    }
    result->m_nBase = (u32)((u8*)&state + 0x6F0);
    for (s32 i = 0; i < (s32)(0x2F0 / 4); i++) {
        ((u32*)&copy)[i] = ((u32*)result)[i];
    }
    volatile u32 target = HudTailFn_00445ec8(ctx,
                                       (u32)__builtin_return_address(0) - 1,
                                       &copy,
                                       (void**)&result);
    // The original unwinder returns through this local landing label.
    u32 landingPad = (u32)gHudTail_00446368;
    if (landingPad == 0x12345678) {
        target = landingPad;
    }
    return (s32)ctx;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004461f8);
#endif

INCLUDE_ASM("asm/nonmatchings/hud_tail", func_004463CC);

#ifdef NON_MATCHING
s32 HudTailFn_004463d8(s32 param_1) {
    u8* ctx = (u8*)gHudTail_0048A9D8();
    if (*(s32*)(ctx + 8) == 0) {
        HudTailFn_00445660();
    }
    *(s32*)(ctx + 0xC) = param_1;
    EhFrameStateOut state;
    EhFrameStateOut copy;
    EhRegContext* result = HudTailFn_004471f8((u32)gHudTail_00446484, &state.m_Context);
    if (result == NULL) {
        HudTailFn_00445660();
    }
    result->m_nBase = (u32)((u8*)&state + 0x700);
    for (s32 i = 0; i < (s32)(0x2F0 / 4); i++) {
        ((u32*)&copy)[i] = ((u32*)result)[i];
    }
    volatile u32 target = HudTailFn_00445ec8(ctx,
                                       (u32)__builtin_return_address(0) - 1,
                                       &copy,
                                       (void**)&result);
    // The original unwinder returns through this local landing label.
    u32 landingPad = (u32)gHudTail_00446550;
    if (landingPad == 0x12345678) {
        target = landingPad;
    }
    return (s32)ctx;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004463d8);
#endif

INCLUDE_ASM("asm/nonmatchings/hud_tail", func_004465B4);

u8* HudTailFn_004465c0(u8* param_1, u32* param_2) {
    u8 b = *param_1++;
    u32 result = b & 0x7F;
    s32 shift = 0;
    while (b & 0x80) {
        b = *param_1++;
        shift += 7;
        result |= (u32)(b & 0x7F) << shift;
    }
    *param_2 = result;
    return param_1;
}

__asm__(".balign 8\n");
u8* HudTailFn_00446608(u8* param_1, u32* param_2) {
    u32 shift = 0;
    u32 result = 0;
    u8 b;
    do {
        b = *param_1++;
        result |= (u32)(b & 0x7F) << shift;
        shift += 7;
    } while (b & 0x80);
    if (shift < 0x20 && (b & 0x40)) {
        result |= (s32)(-1) << shift;
    }
    *param_2 = result;
    return param_1;
}

struct EhFrameFDE {
    s32 length;
    s32 cie_offset;
    u32 pc_begin;
    u32 pc_range;
};

struct EhFrameFDEList {
    EhFrameFDE** m_ppEntries;
    u32 m_nCount;
};

#ifdef NON_MATCHING
void HudTailFn_00446658(EhFrameFDEList* dst, EhFrameFDEList* src) {
    u32 srcCount = src->m_nCount;
    if (srcCount == 0) {
        return;
    }
    u32 dstCount = dst->m_nCount;
    EhFrameFDE** dstEntries = dst->m_ppEntries;
    EhFrameFDE** srcEntries = src->m_ppEntries;
    u32 remainingSrc = srcCount;
    u32 dstPos = dstCount;
    do {
        remainingSrc--;
        EhFrameFDE* fde = srcEntries[remainingSrc];
        while (dstPos != 0 && (s32)(dstEntries[dstPos - 1]->pc_begin - fde->pc_begin) > 0) {
            dstEntries[remainingSrc + dstPos] = dstEntries[dstPos - 1];
            dstPos--;
        }
        dstEntries[remainingSrc + dstPos] = fde;
    } while (remainingSrc != 0);
    dst->m_nCount = dstCount + srcCount;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00446658);
#endif

#ifdef NON_MATCHING
u32 HudTailFn_00446758(EhFrameFDEList* list, s32 count) {
    EhFrameFDEList* split = (EhFrameFDEList*)((u8*)list + 8);
    s32 expected = (s32)list->m_nCount;
    if (expected != count) {
        HudTailFn_004604f0();
    }
    HudTailFn_004473d0(list, split);
    if ((s32)(list->m_nCount + split->m_nCount) != expected) {
        HudTailFn_004604f0();
    }

    EhFrameFDE** a = split->m_ppEntries;
    s32 n = (s32)split->m_nCount;
    if (n > 1) {
        // Build a max-heap from the unsorted FDE array.
        for (s32 i = n - 1; i >= 0; --i) {
            s32 idx = i;
            for (s32 child = idx * 2 + 1; child < n; child = idx * 2 + 1) {
                if (child + 1 < n) {
                    s32 right = child + 1;
                    s32 diffRightLeft = (s32)(a[right]->pc_begin - a[child]->pc_begin);
                    if (diffRightLeft > 0) {
                        s32 diffRightCur = (s32)(a[right]->pc_begin - a[idx]->pc_begin);
                        if (diffRightCur > 0) {
                            EhFrameFDE* tmp = a[idx];
                            a[idx] = a[right];
                            a[right] = tmp;
                            idx = right;
                            continue;
                        }
                    }
                }
                EhFrameFDE* tmp = a[idx];
                if ((s32)(a[child]->pc_begin - tmp->pc_begin) < 1) {
                    break;
                }
                a[idx] = a[child];
                a[child] = tmp;
                idx = child;
            }
        }
        // Extract the maximum repeatedly.
        for (s32 m = n - 1; m >= 1; --m) {
            EhFrameFDE* tmp = a[0];
            a[0] = a[m];
            a[m] = tmp;
            s32 idx = 0;
            for (s32 child = 1; child < m; child = idx * 2 + 1) {
                if (child + 1 < m) {
                    s32 right = child + 1;
                    s32 diffRightLeft = (s32)(a[right]->pc_begin - a[child]->pc_begin);
                    if (diffRightLeft > 0) {
                        s32 diffRightCur = (s32)(a[right]->pc_begin - a[idx]->pc_begin);
                        if (diffRightCur > 0) {
                            tmp = a[idx];
                            a[idx] = a[right];
                            a[right] = tmp;
                            idx = right;
                            continue;
                        }
                    }
                }
                tmp = a[idx];
                if ((s32)(a[child]->pc_begin - tmp->pc_begin) < 1) {
                    break;
                }
                a[idx] = a[child];
                a[child] = tmp;
                idx = child;
            }
        }
    }

    HudTailFn_00446658(list, split);
    HudTailFn_002bd310(split->m_ppEntries);
    return (u32)list->m_ppEntries;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00446758);
#endif

INCLUDE_ASM("asm/nonmatchings/hud_tail", func_004469B4);

#ifdef NON_MATCHING
s32 HudTailFn_004469c0(EhFrameFDE* fde) {
    s32 count = 0;
    if (fde->length == 0) {
        return 0;
    }
    do {
        if (fde->cie_offset != 0 && fde->pc_begin != 0) {
            count++;
        }
        fde = (EhFrameFDE*)((u8*)fde + fde->length + 4);
    } while (fde->length != 0);
    return count;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004469c0);
#endif

INCLUDE_ASM("asm/nonmatchings/hud_tail", func_00446A04);

#ifdef NON_MATCHING
void HudTailFn_00446a08(EhFrameFDE* fde, EhFrameFDEList* list, u32* pMin, u32* pMax) {
    u32 minPc = *pMin;
    u32 maxPc = *pMax;
    while (fde->length != 0) {
        if (fde->cie_offset != 0 && fde->pc_begin != 0) {
            list->m_ppEntries[list->m_nCount++] = fde;
            u32 pc = fde->pc_begin;
            if (pc < minPc) {
                minPc = pc;
            }
            u32 endPc = pc + fde->pc_range;
            if (maxPc < endPc) {
                maxPc = endPc;
            }
        }
        fde = (EhFrameFDE*)((u8*)fde + fde->length + 4);
    }
    *pMin = minPc;
    *pMax = maxPc;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00446a08);
#endif

#ifdef NON_MATCHING
struct EhFrameBuildContext {
    EhFrameFDEList m_List;
    EhFrameFDEList m_TempList;
    u32 m_nMinPc;
    u32 m_nMaxPc;
};

void HudTailFn_00446a90(EhFrameListNode* node) {
    s32 count;
    if (node->m_pData == 0) {
        count = HudTailFn_004469c0((EhFrameFDE*)node->m_nObject);
    } else {
        count = 0;
        u32* fdes = (u32*)node->m_pData;
        if (*fdes != 0) {
            do {
                count += HudTailFn_004469c0((EhFrameFDE*)*fdes);
                fdes++;
            } while (*fdes != 0);
        }
    }
    node->m_nUnk10 = (u32)count;
    u32 allocSize = (u32)count * 4;
    EhFrameBuildContext ctx;
    ctx.m_List.m_ppEntries = (EhFrameFDE**)HudTailFn_002bd208(allocSize);
    ctx.m_List.m_nCount = 0;
    ctx.m_TempList.m_ppEntries = (EhFrameFDE**)HudTailFn_002bd208(allocSize);
    ctx.m_TempList.m_nCount = 0;
    ctx.m_nMinPc = 0xFFFFFFFF;
    ctx.m_nMaxPc = 0;
    if (node->m_pData == 0) {
        HudTailFn_00446a08((EhFrameFDE*)node->m_nObject, &ctx.m_List, &ctx.m_nMinPc, &ctx.m_nMaxPc);
    } else {
        u32* fdes = (u32*)node->m_pData;
        if (*fdes != 0) {
            do {
                HudTailFn_00446a08((EhFrameFDE*)*fdes, &ctx.m_List, &ctx.m_nMinPc, &ctx.m_nMaxPc);
                fdes++;
            } while (*fdes != 0);
        }
    }
    node->m_pData = HudTailFn_00446758(&ctx.m_List, count);
    node->m_nUnk04 = ctx.m_nMaxPc;
    node->m_nUnk00 = ctx.m_nMinPc;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00446a90);
#endif

#ifdef NON_MATCHING
EhFrameFDE* HudTailFn_00446bd0(u32 param_1) {
    EhFrameListNode* node = (EhFrameListNode*)gHudTail_00718EA8;
    while (node != NULL) {
        if (node->m_nUnk00 == 0) {
            HudTailFn_00446a90(node);
        }
        if (param_1 >= node->m_nUnk00 && param_1 < node->m_nUnk04) {
            break;
        }
        node = node->m_pNext;
    }
    if (node == NULL) {
        return NULL;
    }
    EhFrameFDE** entries = (EhFrameFDE**)node->m_pData;
    u32 hi = node->m_nUnk10;
    u32 lo = 0;
    while (lo < hi) {
        u32 mid = (lo + hi) >> 1;
        EhFrameFDE* fde = entries[mid];
        if (param_1 < fde->pc_begin) {
            hi = mid;
        } else if (param_1 < fde->pc_begin + fde->pc_range) {
            return fde;
        } else {
            lo = mid + 1;
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00446bd0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
u8* HudTailFn_00446cb8(u8* param_1, s32* param_2) {
    u8* cie = param_1 - *(s32*)(param_1 + 4) + 0xD;
    *param_2 = (s32)cie;
    s32 cmp = StrCmp((void*)cie, (void*)gHudTail_004C98F0);
    if (cmp != 0) {
        cmp = StrCmp((void*)cie, (void*)gHudTail_004C98F8);
        if (cmp != 0 && *(char*)cie != 'z') {
            return NULL;
        }
    }
    u8* p = cie + StrLen((const char*)cie) + 1;
    if (StrCmp((void*)cie, (void*)gHudTail_004C98F8) == 0) {
        param_2[1] = *(s32*)p;
        p += 4;
    } else {
        param_2[1] = 0;
    }
    u8* p2 = HudTailFn_004465c0(p, (u32*)(param_2 + 2));
    u8* p3 = HudTailFn_00446608(p2, (u32*)(param_2 + 3));
    param_2[4] = *p3;
    p3++;
    if (*(char*)cie == 'z') {
        u32 length;
        p3 = HudTailFn_004465c0(p3, &length) + length;
    }
    return p3;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00446cb8);
#endif

#ifdef NON_MATCHING
u8* HudTailFn_00446dc0(u8* param_1, void* param_2, void* param_3, u32* param_4) {
    EhFrameState* frameState = (EhFrameState*)param_2;
    EhRegContext* ctx = &frameState->m_Context;
    s32* cieInfo = (s32*)param_3;

    u32 reg = 0;
    u32 offset = 0;
    u8 b = *param_1++;

    if (b & 0x40) {
        *param_4 += (u32)(b & 0x3F) * (u32)cieInfo[2];
        return param_1;
    }
    if (b & 0x80) {
        reg = b & 0x3F;
        goto parse_offset;
    }
    if (b & 0xC0) {
        ctx->m_abRegType[b & 0x3F] = 0;
        return param_1;
    }

    switch (b) {
    case 0:
    case 7:
    case 8:
        break;
    case 1:
        *param_4 = *(u32*)param_1;
        param_1 += 4;
        break;
    case 2:
        *param_4 += (u32)*param_1;
        param_1 += 1;
        break;
    case 3:
        *param_4 += (u32)*(u16*)param_1;
        param_1 += 2;
        break;
    case 4:
        *param_4 += *(u32*)param_1;
        param_1 += 4;
        break;
    case 5:
        param_1 = HudTailFn_004465c0(param_1, &reg);
        goto parse_offset;
    case 6:
        param_1 = HudTailFn_004465c0(param_1, &reg);
        ctx->m_abRegType[reg] = 0;
        break;
    case 9:
        param_1 = HudTailFn_004465c0(param_1, &reg);
        param_1 = HudTailFn_004465c0(param_1, &offset);
        ctx->m_abRegType[reg] = 2;
        ctx->m_aSlots[reg].m_nValue = (u64)offset;
        break;
    case 10: {
        EhFrameState* saved = (EhFrameState*)HudTailFn_002bd208(0x2F8);
        for (s32 i = 0; i < (s32)(0x2F8 / 4); i++) {
            ((u32*)saved)[i] = ((u32*)frameState)[i];
        }
        frameState->m_pRememberedState = saved;
        break;
    }
    case 0xB: {
        EhFrameState* saved = (EhFrameState*)frameState->m_pRememberedState;
        for (s32 i = 0; i < (s32)(0x2F8 / 4); i++) {
            ((u32*)frameState)[i] = ((u32*)saved)[i];
        }
        HudTailFn_002bd310(saved);
        break;
    }
    case 0xC:
        param_1 = HudTailFn_004465c0(param_1, &reg);
        param_1 = HudTailFn_004465c0(param_1, &offset);
        ctx->m_nUnk298 = (u16)reg;
        ctx->m_nCfaOffset = (s64)(s32)offset;
        break;
    case 0xD:
        param_1 = HudTailFn_004465c0(param_1, &offset);
        ctx->m_nUnk298 = (u16)offset;
        break;
    case 0xE:
        param_1 = HudTailFn_004465c0(param_1, &offset);
        ctx->m_nCfaOffset = (s64)(s32)offset;
        break;
    case 0x2D:
        for (u32 r = 0x10; r < 0x20; r++) {
            ctx->m_abRegType[r] = 1;
            ctx->m_aSlots[r].m_nValue = (u64)((r - 0x10) * 4);
        }
        break;
    case 0x2E:
        param_1 = HudTailFn_004465c0(param_1, &offset);
        ctx->m_nRaOffset = (s64)(s32)offset;
        break;
    default:
        HudTailFn_004604f0();
    }
    return param_1;

parse_offset:
    param_1 = HudTailFn_004465c0(param_1, &offset);
    ctx->m_abRegType[reg] = 1;
    ctx->m_aSlots[reg].m_nValue = (u64)offset * (u64)(u32)cieInfo[3];
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00446dc0);
#endif

#ifdef NON_MATCHING
void HudTailFn_00447158(u32 param_1, u32* param_2) {
    param_2[3] = param_1;
    param_2[5] = gHudTail_00718EA8;
    gHudTail_00718EA8 = (u32)param_2;
    param_2[2] = param_1;
    param_2[1] = 0;
    param_2[0] = 0;
    param_2[4] = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00447158);
#endif

#ifdef NON_MATCHING
EhFrameListNode* HudTailFn_00447180(u32 param_1) {
    EhFrameListNode** link = (EhFrameListNode**)&gHudTail_00718EA8;
    EhFrameListNode* node = *link;
    while (true) {
        if (node == NULL) {
            HudTailFn_004604f0();
        }
        EhFrameListNode* next = node->m_pNext;
        if (node->m_nObject == param_1) {
            *link = next;
            if (node->m_nUnk00 != 0) {
                HudTailFn_002bd310((void*)node->m_pData);
            }
            return node;
        }
        link = &node->m_pNext;
        node = next;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00447180);
#endif

#ifdef NON_MATCHING
EhRegContext* HudTailFn_004471f8(u32 pc, EhRegContext* outState) {
    EhFrameFDE* fde = HudTailFn_00446bd0(pc);
    if (fde == NULL) {
        return NULL;
    }
    s32 cieInfo[5];
    u8* instr = HudTailFn_00446cb8((u8*)fde, cieInfo);
    if (instr == NULL) {
        return NULL;
    }

    EhFrameState state;
    ZeroMemory(&state, 0, 0x2F8);
    u8* fdeBytes = (u8*)fde;
    state.m_Context.m_nReturnReg = (u16)cieInfo[4];
    u32 cieOffset = (u32)fde->cie_offset;
    u8* cieBase = fdeBytes - (cieOffset - 4);
    u8* cieEnd = cieBase + *(u32*)cieBase + 4;
    state.m_Context.m_nUnk04 = (u32)cieInfo[1];
    while (instr < cieEnd) {
        instr = HudTailFn_00446dc0(instr, &state.m_Context, cieInfo, NULL);
    }

    u8* cie = (u8*)cieInfo[0];
    u8* fdeInstr = fdeBytes + 0x10;
    if (*cie == 'z') {
        u32 augLen;
        u8* p = HudTailFn_004465c0(fdeInstr, &augLen);
        fdeInstr = p + augLen;
    }
    u32 location = fde->pc_begin;
    u8* fdeEnd = fdeBytes + (u32)fde->length + 4;
    if (fdeInstr < fdeEnd && location <= pc) {
        do {
            fdeInstr = HudTailFn_00446dc0(fdeInstr, &state.m_Context, cieInfo, &location);
            if (fdeInstr >= fdeEnd) {
                break;
            }
        } while (location <= pc);
    }

    for (s32 i = 0; i < (s32)(0x2F0 / 4); i++) {
        ((u32*)outState)[i] = ((u32*)&state)[i];
    }
    return outState;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004471f8);
#endif

#ifdef NON_MATCHING
void HudTailFn_004473d0(EhFrameFDEList* list, EhFrameFDEList* split) {
    u32 count = list->m_nCount;
    s32* chain = (s32*)__builtin_alloca(count * sizeof(s32));
    EhFrameFDE** entries = list->m_ppEntries;
    s32 prev = -1;
    if (count != 0) {
        for (u32 i = 0; i < count; i++) {
            s32 p = prev;
            if (p != -1 && (s32)(entries[i]->pc_begin - entries[p]->pc_begin) < 0) {
                while (p != -1 && (s32)(entries[i]->pc_begin - entries[p]->pc_begin) < 0) {
                    split->m_ppEntries[split->m_nCount++] = entries[p];
                    entries[p] = NULL;
                    p = chain[p];
                }
            }
            chain[i] = p;
            prev = (s32)i;
        }
    }
    u32 out = 0;
    if (count != 0) {
        for (u32 i = 0; i < count; i++) {
            if (entries[i] != NULL) {
                entries[out++] = entries[i];
            }
        }
    }
    list->m_nCount = out;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004473d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void HudTailFn_00447548(void) {
    volatile u32* vif1Fbrst = (volatile u32*)0x10003C10;
    volatile u32* vif1Err = (volatile u32*)0x10003C20;
    volatile u32* gifCtrl = (volatile u32*)0x10003000;
    volatile u32* vif1Fifo = (volatile u32*)0x10005000;

    *vif1Fbrst = 1;
    *vif1Err = 2;
    __asm__ __volatile__("sync");
    u32 vif1Stat;
    __asm__ __volatile__("cfc2.ni %0, $vi28" : "=r"(vif1Stat));
    vif1Stat |= 0x200;
    __asm__ __volatile__("ctc2.ni %0, $vi28" : : "r"(vif1Stat));
    __asm__ __volatile__("sync.p");
    do {
        __asm__ __volatile__("cfc2.ni %0, $vi29" : "=r"(vif1Stat));
    } while ((vif1Stat & 0x100) != 0);
    u32 vif1Reset = 0x404;
    __asm__ __volatile__("ctc2.ni %0, $vi28" : : "r"(vif1Reset));

    volatile u32* src = (volatile u32*)gHudTail_0048AFD0;
    vif1Fifo[0] = src[0];
    vif1Fifo[1] = src[1];
    vif1Fifo[2] = src[2];
    vif1Fifo[3] = src[3];
    src = (volatile u32*)gHudTail_0048AFE0;
    vif1Fifo[0] = src[0];
    vif1Fifo[1] = src[1];
    vif1Fifo[2] = src[2];
    vif1Fifo[3] = src[3];
    *gifCtrl = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_00447548);
#endif

#ifdef NON_MATCHING
s32 HudTailFn_004475e8(void) {
    volatile u32* vif1ChcrReg = (volatile u32*)0x10009000;
    volatile u32* gifChcrReg = (volatile u32*)0x1000A000;
    volatile u32* vif1StatReg = (volatile u32*)0x10003C00;
    volatile u32* gifStatReg = (volatile u32*)0x10003020;
    u32 busy;
    do {
        busy = 0;
        if (*vif1ChcrReg & 0x100) {
            busy |= 1;
        }
        if (*gifChcrReg & 0x100) {
            busy |= 2;
        }
        if (*vif1StatReg & 3) {
            busy |= 4;
        }
        u32 vif1Chcr;
        __asm__ __volatile__("cfc2.ni %0, $vi29" : "=r"(vif1Chcr));
        if (vif1Chcr & 0x100) {
            busy |= 8;
        }
        if (*gifStatReg & 0xC00) {
            busy |= 0x10;
        }
    } while (busy != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud_tail", FUN_004475e8);
#endif
