#include "common.h"
#include "CCollision.h"
#include "CEntity.h"
#include "CModelInfo.h"
#include "CPlayerInfo.h"
#include "CPed.h"
#include "CHud.h"
#include "CAutomobile.h"
#include "CBike.h"
#include "CBoat.h"
#include "CEmpireAircraft.h"
#include "CPlane.h"
#include "CRunningScript.h"
#include "CRect.h"
#include "CRGBA.h"
#include "RwTexture.h"
#include "GsRegPair.h"
#include "CCamera.h"
#include "CPad.h"
#include "CObject.h"

struct CUserDisplayCounterEntry {
    s32 m_nCounterOffset;       // 0x00
    s32 m_nTotal;               // 0x04
    char m_aCounterText1[10];   // 0x08..0x11
    char m_aCounterText2[10];   // 0x12..0x1B
    u16 m_nTypeOfTotal;         // 0x1C..0x1D
    u16 m_nType;                // 0x1E..0x1F
    char m_aCounterBuffer[40];  // 0x20..0x47
    u8 m_pad48[4];              // 0x48..0x4B
    s32 m_bCounterProcessed;    // 0x4C..0x4F
    u8 m_nColorR;               // 0x50
    u8 m_nColorG;               // 0x51
    u8 m_nColorB;               // 0x52
    u8 m_pad53;                 // 0x53
    u8 m_nBarColorR;            // 0x54
    u8 m_nBarColorG;            // 0x55
    u8 m_nBarColorB;            // 0x56
    u8 m_pad57[5];              // 0x57..0x5B
};

struct CMultiplayerHudState {
    u32 m_nUnk00;                 // 0x00
    char m_aText2[10];            // 0x04..0x0D
    char m_aText1[0x2A];          // 0x0E..0x37
    s32 m_nState;                 // 0x38
    u8 m_pad3C[4];                // 0x3C..0x3F
    u8 m_nColorR;                 // 0x40
    u8 m_nColorG;                 // 0x41
    u8 m_nColorB;                 // 0x42
    u8 m_pad43;                   // 0x43
    u8 m_bActiveFlag;             // 0x44
    u8 m_pad45[3];                // 0x45..0x47
    CUserDisplayCounterEntry m_aCounters[3]; // 0x48..0x15B
    u8 m_bFlag15C;                // 0x15C
};

struct TextureUploadPacket {
    u64 m_nHeaderDmaTag;          // 0x00 (REF to TransferNode, qwc = 6)
    u32 m_nHeaderNop;             // 0x08 (0x10000000 or 0)
    u32 m_nHeaderDirect;          // 0x0C (0x51000006 or 0)
    u64 m_nDataDmaTag;            // 0x10 (REF to pixel data, qwc = size >> 4)
    u32 m_nDataNop;               // 0x18 (0)
    u32 m_nDataDirect;            // 0x1C (0x51000000 | (size >> 4) or 0)
};

struct TransferNode {
    u64 m_aTagQwords[12];         // 0x00..0x5F
    u64 m_nKey;                   // 0x60
    u32 m_pLeft;                  // 0x68
    u32 m_pRight;                 // 0x6C
};

struct Vec4f {
    union {
        struct {
            f32 x;
            f32 y;
            f32 z;
            f32 w;
        };
        s32 i[4];
    };
} __attribute__((aligned(16)));

struct ClipFlags {
    u32 m_nFlags[3];
};

struct StreamBuffer {
    s32 m_nStreamIndex;
    s32 m_nHandle;
    u32 m_nPos;
    u32 m_nEnd;
    s32 m_bRefill;
    u8 m_Buffer[0x200];
};

struct Im3DVertex {
    u8 m_pad00[0xC];
    f32 m_fX;
    f32 m_fY;
    f32 m_fZ;
};

struct CColNodeInfo {
    void* m_pName;       // 0x00
    s32 m_nPedNode;      // 0x04
    s32 m_nPieceType;    // 0x08
    f32 m_fX;            // 0x0C
    f32 m_fZ;            // 0x10
    f32 m_fRadius;       // 0x14
};

struct CMultiplayerTaskFlags {
    u32 m_nFlags;         // 0x00
    u32 m_nDisableMask;   // 0x04
    u32 m_nEnableMask;    // 0x08
    f32 m_fValue0C;       // 0x0C
    f32 m_fValue10;       // 0x10
};

struct CMultiplayerAnimInterface {
    void* m_pUnk00;       // 0x00
    void* m_pUnk04;       // 0x04
    s32 (*m_pfnGetType)(void*);                                         // 0x08
    void (*m_pfnPlayAnim)(void*, u8, CPed*, s32, s32, s32, s32);        // 0x0C
    s32 (*m_pfnGetAnimValue)(void*, CPed*);                             // 0x10
    void* m_pUnk14;       // 0x14
    void* m_pUnk18;       // 0x18
    void* m_pUnk1C;       // 0x1C
    s32 (*m_pfnCheckEntry)(void*, void*, s32, CPed*);                   // 0x20
};

struct CMultiplayerAnimSubEntry {
    u8 m_nId;                     // 0x00
    u8 m_nType;                   // 0x01
    u8 m_nRangeStart;             // 0x02
    u8 m_nRangeEnd;               // 0x03
};

struct CMultiplayerAnimEntry {
    u32 m_nUnk00;                 // 0x00
    u32 m_nUnk04;                 // 0x04
    CMultiplayerAnimSubEntry* m_pSubEntries; // 0x08
    u8 m_nGroup;                  // 0x0C
    u8 m_nSubEntryCount;          // 0x0D
    u8 m_pad0E;                   // 0x0E
    u8 m_nFlags;                  // 0x0F
};

struct CMultiplayerAnimState {
    u8 m_pad00[0x08];             // 0x00..0x07
    u8 m_nAnimGroup;              // 0x08
    u8 m_pad09[0x03];             // 0x09..0x0B
    CEntity* m_pEntity;           // 0x0C
    u8 m_pad10[0x04];             // 0x10..0x13
    void* m_pAnimAssoc;           // 0x14
    u8 m_pad18[0x10];             // 0x18..0x27
    CMultiplayerAnimInterface* m_pInterface; // 0x28
    union {
        u32 m_aClipFlags[12];     // 0x2C..0x5B
        u16 m_aClipSlots[24];     // 0x2C..0x5B (5 x 3-bit entries per u16)
    };
    u32 m_nPlayedMask;            // 0x5C
    union {
        struct {
            u32 m_nUnk60;         // 0x60..0x63
            u8 m_pad64[0x30];     // 0x64..0x93
        };
        struct {
            u8 m_pad60[3];        // 0x60..0x62
            u8 m_aSlotAlpha[0x31]; // 0x63..0x93
        };
    };
    u8 m_nLastAnim;               // 0x94
    s8 m_nLastClipX;              // 0x95
    s8 m_nLastClipY;              // 0x96
};

struct CMultiplayerAnimGroupConfig {
    u8 m_pad00[0x08];             // 0x00..0x07
    u8* m_pEntries;               // 0x08
    u8 m_pad0C[0x10];             // 0x0C..0x1B
    u8 m_nDefaultAnimA;           // 0x1C
    u8 m_nDefaultAnimB;           // 0x1D
};

extern "C" {

// Globals
extern CColNodeInfo gMultiplayer_00488670[10] __asm__("D_00488670");
extern f32 gMultiplayer_00488680[] __asm__("D_00488680");
extern u32 gMultiplayer_00488768 __asm__("D_00488768");
extern u8 gMultiplayer_004CB271[] __asm__("D_004CB271");
extern const char gMultiplayer_004B7D40[] __asm__("D_004B7D40");
extern const char gMultiplayer_004B7D48[] __asm__("D_004B7D48");
extern const char gMultiplayer_004B7D50[] __asm__("D_004B7D50");
extern const char gMultiplayer_004B7D58[] __asm__("D_004B7D58");
extern const char gMultiplayer_004B7D60[] __asm__("D_004B7D60");
extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern f32 ms_fTimeStep __asm__("D_004CD110");
extern u8 CHud_m_HideRadar __asm__("D_004CD121");
extern u32 m_FrameCounter __asm__("D_004CD124");
extern u8 PlayerInFocus __asm__("D_004CD128");
extern u32 gMultiplayer_004CD440 __asm__("D_004CD440");
extern f32 gMultiplayer_004CD390 __asm__("D_004CD390");
extern s32 gMultiplayer_004CD588 __asm__("D_004CD588");
extern s32 gMultiplayer_004CD58C __asm__("D_004CD58C");

extern s32 gPlayers[] __asm__("D_004E4910");
extern f32 gMultiplayer_004E4A68[] __asm__("D_004E4A68");

extern s32 CGame_currArea __asm__("D_00489F7C");
extern s32 gMultiplayer_00481960 __asm__("D_00481960");
extern f32 gMultiplayer_00481CE0 __asm__("D_00481CE0");
extern f32 gMultiplayer_00481CE4 __asm__("D_00481CE4");
extern s32 gMultiplayer_00487480 __asm__("D_00487480");
extern s32 ms_pPedPool __asm__("D_00487A94");
extern s32 GsRegQueueCount __asm__("D_00488308");
extern s16 gMultiplayer_004883E0 __asm__("D_004883E0");
extern RwTexture* gMultiplayer_004883E8 __asm__("D_004883E8");
extern RwTexture* gMultiplayer_004883F4 __asm__("D_004883F4");
extern s32 gMultiplayer_004B7D7C __asm__("D_004B7D7C");
extern s32 gMultiplayer_004E4884 __asm__("D_004E4884");
extern u32 gMultiplayer_00488780 __asm__("D_00488780");
extern f32 gMultiplayer_006EDE8C __asm__("D_006EDE8C");
extern s16 gMultiplayer_006EDE90 __asm__("D_006EDE90");
extern u8 DMAudio[] __asm__("D_00520D60");
extern u32 gThePaths __asm__("D_00487490");
extern s32 gMultiplayer_00488654 __asm__("D_00488654");
extern u8 gMultiplayer_00488658 __asm__("D_00488658");
extern s32 gMultiplayer_00488660 __asm__("D_00488660");
extern s32 gMultiplayer_00488664 __asm__("D_00488664");
extern u8 gMultiplayer_00488678 __asm__("D_00488678");
extern s32 gMultiplayer_00488760 __asm__("D_00488760");
extern s32 gMultiplayer_00488764 __asm__("D_00488764");
extern s32 gMultiplayer_0048876C __asm__("D_0048876C");
extern s32 gMultiplayer_00488770 __asm__("D_00488770");
extern u32 gMultiplayer_00488774 __asm__("D_00488774");
extern s32 gMultiplayer_00488778 __asm__("D_00488778");
extern u32 gMultiplayer_0048877C __asm__("D_0048877C");
extern u32** CPedType_ms_apPedType __asm__("D_0048A038");
extern s32 gTextObject __asm__("D_0048A2A0");
extern s32 gMultiplayer_0048F04C __asm__("D_0048F04C");
extern s32 gpMenuPrefs __asm__("D_0048F3D0");
extern void* gRadar __asm__("D_0048F548");
extern s32 gGameState __asm__("D_0048F820");
extern u32 gMultiplayer_00490CA8 __asm__("D_00490CA8");
extern u32 gMultiplayer_00490CE0 __asm__("D_00490CE0");
extern u32 gMultiplayer_00490D70 __asm__("D_00490D70");
extern u32 gMultiplayer_00490DA8 __asm__("D_00490DA8");

extern const char gMultiplayer_004B74A8[] __asm__("D_004B74A8");
extern const char gMultiplayer_004B74B8[] __asm__("D_004B74B8");
extern const char gMultiplayer_004B7508[] __asm__("D_004B7508");
extern const char gMultiplayer_004B7510[] __asm__("D_004B7510");
extern const char gMultiplayer_004B7518[] __asm__("D_004B7518");
extern const char gMultiplayer_004B74C0[] __asm__("D_004B74C0");
extern const char gMultiplayer_004B7690[] __asm__("D_004B7690");
extern const char gMultiplayer_004B77A0[] __asm__("D_004B77A0");
extern const char gMultiplayer_004B7948[] __asm__("D_004B7948");
extern const char gMultiplayer_004B7958[] __asm__("D_004B7958");
extern const char gMultiplayer_004B7968[] __asm__("D_004B7968");
extern const char gMultiplayer_004B7978[] __asm__("D_004B7978");
extern const char gMultiplayer_004B7988[] __asm__("D_004B7988");
extern const char gMultiplayer_004B79A0[] __asm__("D_004B79A0");
extern const char gMultiplayer_004B79C0[] __asm__("D_004B79C0");
extern const char gMultiplayer_004B79D8[] __asm__("D_004B79D8");
extern const char gMultiplayer_004B79E8[] __asm__("D_004B79E8");
extern const char gMultiplayer_004B79F8[] __asm__("D_004B79F8");
extern const char gMultiplayer_004B7A08[] __asm__("D_004B7A08");
extern const char gMultiplayer_004B7A18[] __asm__("D_004B7A18");
extern const char gMultiplayer_004B7A28[] __asm__("D_004B7A28");
extern const char gMultiplayer_004B7A38[] __asm__("D_004B7A38");
extern const char gMultiplayer_004B7A50[] __asm__("D_004B7A50");
extern const char gMultiplayer_004B7A60[] __asm__("D_004B7A60");
extern const char gMultiplayer_004B7A70[] __asm__("D_004B7A70");
extern const char gMultiplayer_004B7A90[] __asm__("D_004B7A90");
extern const char gMultiplayer_004B7AA8[] __asm__("D_004B7AA8");
extern const char gMultiplayer_004B7AC0[] __asm__("D_004B7AC0");
extern const char gMultiplayer_004B7AD0[] __asm__("D_004B7AD0");
extern const char gMultiplayer_004B7AE8[] __asm__("D_004B7AE8");
extern const char gMultiplayer_004B7B00[] __asm__("D_004B7B00");
extern const char gMultiplayer_004B7C58[] __asm__("D_004B7C58");
extern const char gMultiplayer_004B7C88[] __asm__("D_004B7C88");

extern u8 gString[] __asm__("D_004FF1C8");
extern u8 gUString[] __asm__("D_004FF3C8");
extern CMultiplayerHudState CUserDisplay_OnscnTimer __asm__("D_0050AA18");
extern CUserDisplayCounterEntry gMultiplayer_0050AA60[3] __asm__("D_0050AA60");
extern u8 gMultiplayer_0050AB74 __asm__("D_0050AB74");
extern intro_text_line CTheScripts_IntroTextLines[20] __asm__("D_0050D010");
extern intro_script_rectangle gMultiplayer_0050DD30[16] __asm__("D_0050DD30");
extern void* gMultiplayer_0050DEB0[16] __asm__("D_0050DEB0");
extern s32 ScriptParams[] __asm__("D_0050DEF8");
extern u64* gMultiplayer_00520FA8 __asm__("D_00520FA8");
extern u8 GsBuffer[] __asm__("D_00520F90");

extern u8 GsState[] __asm__("D_006EDCA0");
extern s32 gMultiplayer_006EDE20 __asm__("D_006EDE20");
extern f32 gMultiplayer_006EDE28[] __asm__("D_006EDE28");
extern f32 gMultiplayer_006EDE30 __asm__("D_006EDE30");
extern f32 gMultiplayer_006EDE40 __asm__("D_006EDE40");
extern f32 gMultiplayer_006EDE48[] __asm__("D_006EDE48");
extern f32 gMultiplayer_006EDE60 __asm__("D_006EDE60");
extern f32 gMultiplayer_006EDE68[] __asm__("D_006EDE68");
extern f32 gMultiplayer_006EDE70 __asm__("D_006EDE70");
extern s32 gMultiplayer_006EDEA0[3] __asm__("D_006EDEA0");
extern u16 gMultiplayer_006EDEB0[3] __asm__("D_006EDEB0");
extern s32 gMultiplayer_006EDEB8 __asm__("D_006EDEB8");
extern u16 gMultiplayer_006EDF2A __asm__("D_006EDF2A");
extern u32* gMultiplayer_006EDF3C __asm__("D_006EDF3C");
extern u32 gMultiplayer_006EDF40 __asm__("D_006EDF40");
extern u32 gMultiplayer_006EDF44 __asm__("D_006EDF44");
extern u8 gMultiplayer_006EDF48[] __asm__("D_006EDF48");
extern u32* gMultiplayer_006EDF88 __asm__("D_006EDF88");
extern u32 gMultiplayer_006EDF8C __asm__("D_006EDF8C");
extern u32 gMultiplayer_006EDF90 __asm__("D_006EDF90");
extern u8 gMultiplayer_006EDF94[] __asm__("D_006EDF94");
extern u8 gMultiplayer_006EDFBC[] __asm__("D_006EDFBC");
extern s32* gMultiplayer_006EDFF4 __asm__("D_006EDFF4");
extern u8 gMultiplayer_006EE040 __asm__("D_006EE040");
extern u32* gMultiplayer_006EE048[] __asm__("D_006EE048");
extern u32 gMultiplayer_006EE04C __asm__("D_006EE04C");
extern u32 gMultiplayer_006EE0C8[] __asm__("D_006EE0C8");
extern u8 gMultiplayer_006EE1C8[] __asm__("D_006EE1C8");
extern void* gMultiplayer_006EE1EC __asm__("D_006EE1EC");
extern u32 gMultiplayer_006EE1F4 __asm__("D_006EE1F4");
extern u8 gMultiplayer_006EE208[] __asm__("D_006EE208");
extern u8 gMultiplayer_006EE218 __asm__("D_006EE218");
extern void* TheZones __asm__("D_00488C60");
extern u8 gMultiplayer_006EE220 __asm__("D_006EE220");
extern u8 gMultiplayer_006EE228 __asm__("D_006EE228");
extern u8 gMultiplayer_006EE230 __asm__("D_006EE230");
extern u8 gMultiplayer_006EE238 __asm__("D_006EE238");
extern u8 gMultiplayer_006EE240 __asm__("D_006EE240");
extern u8 gMultiplayer_006EE248 __asm__("D_006EE248");
extern u8 gMultiplayer_006EE250 __asm__("D_006EE250");
extern u8 gMultiplayer_006EE258 __asm__("D_006EE258");
extern u8 gMultiplayer_006EE260 __asm__("D_006EE260");
extern u8 gMultiplayer_006EE268 __asm__("D_006EE268");
extern u8 gMultiplayer_006EE270 __asm__("D_006EE270");
extern u8 gMultiplayer_006EE278 __asm__("D_006EE278");
extern u8 gMultiplayer_006EE280 __asm__("D_006EE280");
extern u8 gMultiplayer_006EE288 __asm__("D_006EE288");
extern u8 gMultiplayer_006EE290 __asm__("D_006EE290");
extern u8 gMultiplayer_006EE298 __asm__("D_006EE298");
extern u8 gMultiplayer_006EE2A0 __asm__("D_006EE2A0");
extern u8 gMultiplayer_006EE2A8 __asm__("D_006EE2A8");
extern u8 gMultiplayer_006EE2B0 __asm__("D_006EE2B0");
extern u8 gMultiplayer_006EE2B8 __asm__("D_006EE2B8");
extern u8 gMultiplayer_006EE2C0 __asm__("D_006EE2C0");
extern u8 gMultiplayer_006EE2C8 __asm__("D_006EE2C8");
extern u8 gMultiplayer_006EE2E0[] __asm__("D_006EE2E0");
extern void* gMultiplayer_006EE304 __asm__("D_006EE304");
extern u32 gMultiplayer_006EE30C __asm__("D_006EE30C");
extern u32 gMultiplayer_006EE320 __asm__("D_006EE320");
extern u8 gMultiplayer_006EE3E0[] __asm__("D_006EE3E0");
extern u8 gMultiplayer_006EE3F0[] __asm__("D_006EE3F0");
extern void* gMultiplayer_006EE450 __asm__("D_006EE450");
extern u32 gMultiplayer_006EE458 __asm__("D_006EE458");
extern u32 gMultiplayer_006EE45C __asm__("D_006EE45C");
extern s32 gMultiplayer_006EE460 __asm__("D_006EE460");
extern s32 gMultiplayer_006EE468[] __asm__("D_006EE468");
extern f32 gMultiplayer_006F4CF4 __asm__("D_006F4CF4");
extern s32 TheCamera_m_WideScreenOn __asm__("D_006F4D14");

extern const char* gMultiplayer_0072A5A0 __asm__("D_0072A5A0");
extern const char* gMultiplayer_0072A5A8 __asm__("D_0072A5A8");
extern const char* gMultiplayer_0072A5AC __asm__("D_0072A5AC");
extern const char* gMultiplayer_0072A5B0 __asm__("D_0072A5B0");
extern const char* gMultiplayer_0072A5B4 __asm__("D_0072A5B4");
extern const char* gMultiplayer_0072A5B8 __asm__("D_0072A5B8");
extern const char* gMultiplayer_0072A5BC __asm__("D_0072A5BC");
extern const char* gMultiplayer_0072A5C0 __asm__("D_0072A5C0");
extern const char* gMultiplayer_0072A5C4 __asm__("D_0072A5C4");
extern const char* gMultiplayer_0072A5CC __asm__("D_0072A5CC");
extern const char* gMultiplayer_0072A5DC __asm__("D_0072A5DC");
extern const char* gMultiplayer_0072A5E0 __asm__("D_0072A5E0");
extern const char* gMultiplayer_0072A5F8 __asm__("D_0072A5F8");
extern const char* gMultiplayer_0072A66C __asm__("D_0072A66C");
extern const char* gMultiplayer_0072A670 __asm__("D_0072A670");
extern const char* gMultiplayer_0072A674 __asm__("D_0072A674");
extern const char* gMultiplayer_0072A678 __asm__("D_0072A678");
extern const char* gMultiplayer_0072A680 __asm__("D_0072A680");
extern const char* gMultiplayer_0072A684 __asm__("D_0072A684");
extern const char* gMultiplayer_0072A688 __asm__("D_0072A688");
extern const char* gMultiplayer_0072A68C __asm__("D_0072A68C");
extern const char* gMultiplayer_0072A690 __asm__("D_0072A690");
extern const char* gMultiplayer_0072A694 __asm__("D_0072A694");
extern GsRegPair gMultiplayer_00729510[] __asm__("D_00729510");

// External functions
s32 lua_type(void*, s32) __asm__("FUN_00109970");
s32 lua_isnumber(void*, s32) __asm__("FUN_00109a20");
s32 MultiplayerFn_00109a78(void*, s32) __asm__("FUN_00109a78");
f32 lua_tonumber(void*, s32) __asm__("FUN_00109b90");
s32 lua_toboolean(void*, s32) __asm__("FUN_00109be8");
void* lua_tostring(void*, s32) __asm__("FUN_00109c38");
void lua_pushnumber(f32, void*) __asm__("FUN_00109e80");
void lua_setmetatable(void*, s32) __asm__("FUN_0010a520");
void* lua_newuserdata(void*, s32) __asm__("FUN_0010a980");
void MultiplayerFn_00120dc8(void) __asm__("FUN_00120dc8");
void* MultiplayerFn_00120d50(s32, void*) __asm__("FUN_00120d50");
u64 MultiplayerFn_00121688(void*, void*, s32, s32, s32, void*) __asm__("FUN_00121688");
f32 MultiplayerFn_00121ea8(void*, CPed*) __asm__("FUN_00121ea8");
void MultiplayerFn_00123258(void*, CPed*, CVectorPad*, s32) __asm__("FUN_00123258");
s32 MultiplayerFn_00123ba8(f32, f32, void*, CPed*) __asm__("FUN_00123ba8");
void CPed_TransformToNode(CEntity*, CVectorPad*, s32) __asm__("FUN_001d8e20");
u32 MultiplayerFn_00125fc0(void*, void*) __asm__("FUN_00125fc0");
u8 MultiplayerFn_00122088(void*, void*, u8, u32, void*, void*) __asm__("FUN_00122088");
u32 MultiplayerFn_00121550(void*, void*, void*, s32, void*) __asm__("FUN_00121550");
void MultiplayerFn_001248d8(void*, s32, void*, s32) __asm__("FUN_001248d8");
void MultiplayerFn_00121c90(void*, u32, void*, s32, void*, void*, s32) __asm__("FUN_00121c90");
void* AnimPlugin_GetAnimDataFirstWord(s32) __asm__("FUN_001566e0");
void CPed_Say(void*, s32) __asm__("FUN_00174a90");
void MultiplayerFn_001222c0(void*, void*) __asm__("FUN_001222c0");
void MultiplayerFn_00122cc0(void*, void*, s32) __asm__("FUN_00122cc0");
void MultiplayerFn_00122f08(void*, void*) __asm__("FUN_00122f08");
void MultiplayerFn_00123250(void) __asm__("FUN_00123250");
void MultiplayerFn_00123600(f32, void*) __asm__("FUN_00123600");
s32 MultiplayerFn_00123d88(void*, void*, void*, void*) __asm__("FUN_00123d88");
void* MultiplayerFn_001244a0(s32, s32) __asm__("FUN_001244a0");
s32 MultiplayerFn_001244f8(s32) __asm__("FUN_001244f8");
void MultiplayerFn_00125568(void*) __asm__("FUN_00125568");
s32 MultiplayerFn_00125f78(void*) __asm__("FUN_00125f78");
void TransformPoints4f(void*, void*, s32, void*) __asm__("FUN_00175338");
void Rect_Set(f32, f32, f32, f32, void*) __asm__("FUN_0017a818");
void luaL_getmetatable(void*, const char*) __asm__("FUN_0019a058");
void* luaL_checkudata(void*, s32, const char*) __asm__("FUN_0019a088");
void* GetAnimHierarchyFromSkinClump(void*) __asm__("FUN_0019b478");
s32 IsPedInControl(void*) __asm__("FUN_001fd9e0");
u8* RpHAnimHierarchyGetMatrixArray(void*) __asm__("FUN_0024e878");
s32 RpHAnimIDGetIndex(void*, s32) __asm__("FUN_0024e880");
void MultiplayerFn_002c0988(void*, void*, s32) __asm__("FUN_002c0988");
void MultiplayerFn_002c0bd8(void*, void*) __asm__("FUN_002c0bd8");
s32 MultiplayerFn_003a8270(s32) __asm__("FUN_003a8270");
void CEntity_RegisterReference(void*, void*) __asm__("FUN_0036d480");
void CPed_SetObjectiveTimer(void*, s32) __asm__("FUN_003bb3d8");
void MultiplayerFn_003bb4e0(void*, s32) __asm__("FUN_003bb4e0");
void SetPedObjective(void*, s32, ...) __asm__("FUN_003bb670");
void CPed_ClearObjective(void*) __asm__("FUN_003bc778");
void CVehicle_SetHandbrake(void*, s32) __asm__("FUN_003f3718");
void AsciiToUnicode(u8*, u8*) __asm__("FUN_001a7660");
void MultiplayerFn_001a7728(u8*) __asm__("FUN_001a7728");
void MultiplayerFn_001aa8a0(s32, void*, void*) __asm__("FUN_001aa8a0");
void MultiplayerFn_001ce8e0(void*, s32) __asm__("FUN_001ce8e0");
void MultiplayerFn_001ee918(void*, s32) __asm__("FUN_001ee918");
void MultiplayerFn_001eec70(void*) __asm__("FUN_001eec70");
void CPed_SetCurrentWeapon(void*, s32) __asm__("FUN_00200238");
void CPed_SetTaskTargetEntity(void*, void*) __asm__("FUN_00218478");
s32 MultiplayerFn_002af0f8(s32) __asm__("FUN_002af0f8");
s32 IsPedPlayer(void*) __asm__("FUN_0020c310");
s32 MultiplayerFn_0021a520(void*, s32) __asm__("FUN_0021a520");
void MultiplayerFn_002283a8(void*) __asm__("FUN_002283a8");
void CPed_SetWantedLevelNoDrop(s32, s32) __asm__("FUN_002379e0");
s32 MultiplayerFn_0023ad18(void*) __asm__("FUN_0023ad18");
s32 FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
s32 FindPlayerPed(void) __asm__("FUN_0024a430");
void CRunningScript_CollectParameters(void*, s32, s32, void*) __asm__("FUN_00254b90");
s32 CTheScripts_IsPlayerOnAMission(void) __asm__("FUN_00255da8");
void* CColModel_Construct(void*) __asm__("FUN_00288440");
s16 MultiplayerFn_002875d0(CPad* pad) __asm__("FUN_002875d0");
s16 MultiplayerFn_00287608(CPad* pad) __asm__("FUN_00287608");
s16 CPad_GetLeftStickX(CPad* pad) __asm__("FUN_00287640");
s16 CPad_GetLeftStickY(CPad* pad) __asm__("FUN_00287678");
const char* MultiplayerFn_0028ace0(f32) __asm__("FUN_0028ace0");
s32 MultiplayerFn_002af138(s32) __asm__("FUN_002af138");
s32 MenuPrefs_GetWidescreen(s32) __asm__("FUN_002af658");
u16* MultiplayerFn_0031f3b8(CHud*) __asm__("FUN_0031f3b8");
void MultiplayerFn_00202c68(CPed*) __asm__("FUN_00202c68");
s32 MultiplayerFn_00225ed0(f32, s32, CVectorPad*) __asm__("FUN_00225ed0");
void SetFrictionMoveSpeed(void*, CVectorPad*) __asm__("FUN_003562c0");
void MultiplayerFn_00406ef8(CVectorPad*, s32) __asm__("FUN_00406ef8");
void* MultiplayerFn_0038e9f8(void*, void*, void*) __asm__("FUN_0038e9f8");
f32 NormaliseAngle(f32) __asm__("FUN_00369178");
void Timer2_FlushTexGsRegs(void) __asm__("FUN_002f7908");
void* GetMainHeap(void) __asm__("FUN_002bb658");
void MultiplayerFn_002bca70(void*, void*, u32, s32) __asm__("FUN_002bca70");
void* AllocMemory(s32) __asm__("FUN_002bd148");
void* OperatorNewArray(s32) __asm__("FUN_002bd178");
s32 MultiplayerFn_002e07d8(void*, void*) __asm__("FUN_002e07d8");
void* MultiplayerFn_002e0860(void*) __asm__("FUN_002e0860");
s64 FloatToInt(f32) __asm__("FUN_0030c984");
void CStreaming_Update3c7c58(void) __asm__("FUN_003cbe10");
void CStreaming_RequestModel(s32, s32, const char*) __asm__("FUN_003cb900");
void CStreaming_LoadAllRequestedModels(s32) __asm__("FUN_003cba50");
void* CVehicle_NewFromPool(s32) __asm__("FUN_003e68e0");
CBike* CBike_Construct(void*, s32, u8) __asm__("FUN_00335298");
CBmx* CBmx_Construct(void*, s32, u8) __asm__("FUN_0024ebc8");
CVehicle* CHeli_Create(void*, s32, u8) __asm__("FUN_00401b58");
CEmpireAircraft* CEmpireAircraft_Create(void*, s32, u8) __asm__("FUN_002e62e8");
CPlane* CPlane_Create(void*, s32, u8) __asm__("FUN_003f4c68");
CBoat* CBoat_Create(void*, s32, u8) __asm__("FUN_0019c200");
CAutomobile* CAutomobile_Construct(void*, s32, u8, s32) __asm__("FUN_001337f0");
f32 CWorld_FindGroundZForCoord(f32, f32) __asm__("FUN_00196778");
void CCarCtrl_JoinCarWithRoadSystem(CVehicle*) __asm__("FUN_0043b580");
s32 CTheZones_GetLevelFromPosition(void*, const CVector*) __asm__("FUN_00367880");
void CWorld_Add(CVehicle*) __asm__("FUN_0018f8f8");
void* ScriptCarEntity_Create(void*, CVehicle*) __asm__("FUN_00361bc0");
void* ScriptPlaneEntity_Create(void*, CVehicle*) __asm__("FUN_003998a0");
void* ScriptBmxEntity_Create(void*, CVehicle*) __asm__("FUN_001031c8");
void* ScriptHeliEntity_Create(void*, CVehicle*) __asm__("FUN_002b5e90");
void* ScriptTrainEntity_Create(void*, CVehicle*) __asm__("FUN_00403980");
void* ScriptBikeEntity_Create(void*, CVehicle*) __asm__("FUN_0011d6e0");
void* ScriptBoatEntity_Create(void*, CVehicle*) __asm__("FUN_00176958");
s32 StrCaseCmp(const char*, const char*) __asm__("FUN_00461b00");
void MultiplayerFn_0031a1c0(f32, void*, void*) __asm__("FUN_0031a1c0");
void MultiplayerFn_0031c328(void*, s32, s32) __asm__("FUN_0031c328");
void MultiplayerFn_0031ca18(void*, s32, s32) __asm__("FUN_0031ca18");
void MultiplayerFn_0031db20(void*, s16) __asm__("FUN_0031db20");
void MultiplayerFn_0031ef00(void*) __asm__("FUN_0031ef00");
void MultiplayerFn_0031ef08(f32, f32, void*, void*, s32) __asm__("FUN_0031ef08");
void MultiplayerFn_003590a8(void*) __asm__("FUN_003590a8");
void MultiplayerFn_0039cf48(s32, s32) __asm__("FUN_0039cf48");
void MultiplayerFn_0039d2c8(s32) __asm__("FUN_0039d2c8");
u32 MultiplayerFn_003a3038(const char*) __asm__("FUN_003a3038");
s32 CMenuManager_GetIsMenuActive(void*) __asm__("FUN_003b5130");
s32 MultiplayerFn_003b6b18(void*) __asm__("FUN_003b6b18");
void Font_Reset(void) __asm__("FUN_003f3c30");
void Font_PrintString(void*, s32, s32) __asm__("FUN_003f3d10");
void Font_PrintStringInternal(void*, s32, s32, void*, void*, s32) __asm__("FUN_003f3d88");
void Font_SetStyle(s32) __asm__("FUN_003f4000");
void Font_SetColor(void*) __asm__("FUN_003f4020");
void Font_SetScale(f32) __asm__("FUN_003f40b0");
void Font_SetJustify(s32) __asm__("FUN_003f41e0");
s32 CFont_CountLines(void*, s32, void*, s32) __asm__("FUN_003f4308");
void* MultiplayerFn_003fa808(void*) __asm__("FUN_003fa808");
s32 Text_Get(s32, const char*) __asm__("FUN_003fb1a8");
s32 CText_Construct(void*) __asm__("FUN_003fb340");
void* MultiplayerFn_00406740(f32, f32, f32, f32, void*, s32) __asm__("FUN_00406740");
void MultiplayerFn_00406ac8(void*, u32) __asm__("FUN_00406ac8");
s32 MultiplayerFn_00406b30(void*) __asm__("FUN_00406b30");
void MultiplayerFn_00406b90(f32, void*) __asm__("FUN_00406b90");
f32 MultiplayerFn_00406bf8(void*) __asm__("FUN_00406bf8");
f32 FloorF(f32) __asm__("FUN_0044a1e8");
void MultiplayerFn_00406c58(void*, s32) __asm__("FUN_00406c58");
u64 MultiplayerFn_00406cc0(void*) __asm__("FUN_00406cc0");
void MultiplayerFn_00406d20(void*, u32) __asm__("FUN_00406d20");
void MultiplayerFn_00406d88(void*, void*) __asm__("FUN_00406d88");
void ZeroMemory(void*, s32, s32) __asm__("FUN_0045cfb8");
void MemCpy(void*, const void*, u32) __asm__("FUN_0045ce10");
void strcat(char*, const char*) __asm__("FUN_0045d14c");
const char* strchr(const char*, s32) __asm__("FUN_0045d27c");
char* StrCpy(char*, const char*) __asm__("FUN_0045d568");
void FormatString(u8*, const char*, ...) __asm__("FUN_0045f378");
const char* MultiplayerFn_00462178(const char*, const char*) __asm__("FUN_00462178");
void MultiplayerFn_0046a530(s32) __asm__("FUN_0046a530");
void MultiplayerFn_0046bcf8(void) __asm__("FUN_0046bcf8");
s32 MultiplayerFn_0046bd30(const char*, s32) __asm__("FUN_0046bd30");
void MultiplayerFn_0046bfc0(u32) __asm__("FUN_0046bfc0");
s32 MultiplayerFn_0046c138(s32, s32, s32) __asm__("FUN_0046c138");
s32 MultiplayerFn_0046c378(s32, void*, u32) __asm__("FUN_0046c378");
void MultiplayerFn_0046cea0(void) __asm__("FUN_0046cea0");
void* StlPoolAlloc(s32) __asm__("FUN_0046fc98");
void MultiplayerFn_0046ff70(void) __asm__("FUN_0046ff70");
void RGBA_Make(void*, s32, s32, s32, s32) __asm__("FUN_00470e40");
void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
void* CMenuManager_GetInstance(void) __asm__("FUN_00471400");
void* CPedPool_GetAt(s32, u32) __asm__("FUN_00471788");
u32 GsBuffer_GetFreeSpace(void*) __asm__("FUN_00478628");
void MultiplayerFn_0047ae48(void*) __asm__("FUN_0047ae48");

void MultiplayerFn_00110eb0(void*) __asm__("FUN_00110eb0");
void MultiplayerFn_00113418(void*) __asm__("FUN_00113418");
void RwRenderStateSet(s32, s32) __asm__("FUN_00175198");
void MultiplayerFn_001ed840(CPed*, s32) __asm__("FUN_001ed840");
void MultiplayerFn_001eeca0(CPed*, s32) __asm__("FUN_001eeca0");
void SetMoveState(CPed*, s32) __asm__("FUN_001ef918");
void MultiplayerFn_001fa3d8(CPed*, s32) __asm__("FUN_001fa3d8");
s32 MultiplayerFn_001fdae0(void*) __asm__("FUN_001fdae0");
void MultiplayerFn_001ffe68(CPed*, s32, s32) __asm__("FUN_001ffe68");
void CPed_GiveWeapon(CPed*, s32, s32, s32) __asm__("FUN_001ffe90");
void MultiplayerFn_00204038(f32, CPed*, CVehicle*) __asm__("FUN_00204038");
void CPed_SetFleePos(CPed*, void*, s32) __asm__("FUN_00205a68");
void* CPed_BlendAnimation(f32, CPed*, void*, s32, s32) __asm__("FUN_00215868");
u8* CPed_GetAnimAssociation(CPed*, void*, s32) __asm__("FUN_002159a8");
void ClearNextPathNode(CPed*) __asm__("FUN_00218750");
CPed* CPed_GetSeekTarget(CPed*) __asm__("FUN_00218990");
void CPed_SetLastPedState(CPed*, s32) __asm__("FUN_002190c0");
void SetPedState(CPed*, s32) __asm__("FUN_00219340");
void CPed_SetVehicleAnim(CPed*, s32) __asm__("FUN_00219418");
s32 IsPedInVehicle(CPed*) __asm__("FUN_00219d50");
void MultiplayerFn_00266738(u32, u32, s32, s32, s32, s32, u32, u32) __asm__("FUN_00266738");
s32 MultiplayerFn_002af118(s32) __asm__("FUN_002af118");
s32 MultiplayerFn_004726e8(void*) __asm__("FUN_004726e8");
void CGameState_Alloc(void) __asm__("FUN_00472cf8");
void CRect_Init(CRect*, f32, f32, f32, f32) __asm__("FUN_002bf1d8");
void PlayFrontEndSound(void*, s32, s32) __asm__("FUN_002fa808");
void MultiplayerFn_003f4450(s32, void*) __asm__("FUN_003f4450");
s32 FindNodeClosestToCoors(f32, u32, void*, s32, s32, s32, s32, s32, s32) __asm__("FUN_00268880");
s32 CPed_HasNextPathNode(void*) __asm__("FUN_00218758");
void MultiplayerFn_00218788(void*, void*) __asm__("FUN_00218788");
void MultiplayerFn_0026b200(void*, u32, s32) __asm__("FUN_0026b200");
void MultiplayerFn_0039d340(s32) __asm__("FUN_0039d340");
void MultiplayerFn_0039df08(s32, void*) __asm__("FUN_0039df08");
void MultiplayerFn_002f6968(s32, u32, u32, u32, u32, s32, u32) __asm__("FUN_002f6968");
void MultiplayerFn_002f6e68(s32, u32) __asm__("FUN_002f6e68");
void MultiplayerFn_002f6ee0(s32, u32) __asm__("FUN_002f6ee0");
void Timer2_SetZBuffer(s32, s32, u32, s32) __asm__("FUN_002f72c8");
void MultiplayerFn_002f9ce8(void) __asm__("FUN_002f9ce8");
void MultiplayerFn_00317e80(void*, s32, s32, s32, s32, s32, s32) __asm__("FUN_00317e80");
s32 WaterLevel_GetCurrentDisplayXOffset(void) __asm__("FUN_00370b18");
s32 WaterLevel_GetDisplayXOffset(void) __asm__("FUN_00370b60");
u32 WaterLevel_GetDisplayWidth(void) __asm__("FUN_00370b70");
u32 WaterLevel_GetDisplayHeight(void) __asm__("FUN_00370b80");
u32 WaterLevel_GetDisplayField58(void) __asm__("FUN_00370b90");
u32 WaterLevel_GetDisplayFlags(void) __asm__("FUN_00370ba0");
s32 ParseIntStr(const char*) __asm__("FUN_004605f0");
void MultiplayerFn_002f71a0(s32, s32, u32, u32, u32, u32) __asm__("FUN_002f71a0");
void MultiplayerFn_002fe7e0(CPed*, s32) __asm__("FUN_002fe7e0");
void GsState_SetFlags(void*, s32, s32) __asm__("FUN_00317e20");
f32 MultiplayerFn_0031f270(void) __asm__("FUN_0031f270");
f32 MultiplayerFn_0031f2c0(void) __asm__("FUN_0031f2c0");
f32 MultiplayerFn_0031f2d0(void) __asm__("FUN_0031f2d0");
f32 MultiplayerFn_0031f2e0(void) __asm__("FUN_0031f2e0");
void MultiplayerFn_0031f368(CHud*) __asm__("FUN_0031f368");
s32 MultiplayerFn_0039cf10(void*) __asm__("FUN_0039cf10");
void CSprite2d_Draw(void*, void*, void*) __asm__("FUN_003dff20");
void MultiplayerFn_003dffd0(void*, void*, void*, void*, void*, void*) __asm__("FUN_003dffd0");
void CSprite2d_DrawRect(void*, void*, s32) __asm__("FUN_003e0b10");
void Font_DrawRect(void*) __asm__("FUN_003f4050");
f32 Font_GetHeight(void) __asm__("FUN_003f4138");
void MultiplayerFn_003f4180(s32) __asm__("FUN_003f4180");
s32 Font_GetStringWidth(void*, s32, s32, void*, s32) __asm__("FUN_003f4280");
void MultiplayerFn_003dff80(void*, void*, void*, f32, f32, f32, f32, f32, f32, f32, f32) __asm__("FUN_003dff80");
void CRadar_Alloc(void) __asm__("FUN_00471a48");

struct VtableRegistryEntry {
    u32 m_nHash;      // 0x00
    u32 m_pVtableEnd; // 0x04
    u32 m_nSize;      // 0x08
};

struct RelocChunkHeader {
    u8 m_pad00[0x0C];
    u32 m_nSize;              // 0x0C
    s32 m_nPtrRelocOffset;    // 0x10
    s32 m_nPtrRelocCount;     // 0x14
    s32 m_nVtableRelocOffset; // 0x18
    u16 m_nVtableRelocCount;  // 0x1C
    u16 m_nFuncRelocCount;    // 0x1E
};

// Forward declarations for local functions
void InitMultiplayerLists(s32 enabled, s32 flags) __asm__("FUN_00324840");
void* RegisterVtableEntry(void* entry, const char* typeName, void* vtable, s32 size) __asm__("FUN_00324950");
#ifdef NON_MATCHING
void RelocateResourceChunkDefault(void* context, s32 headerAddr) __asm__("FUN_00324aa0");
#else
void RelocateResourceChunkDefault(void*, s32) __asm__("FUN_00324aa0");
#endif
void RelocateResourceChunk(void* context, s32 headerAddr, s32 baseAddr) __asm__("FUN_00324ac0");
#ifdef NON_MATCHING
void FlushResourceChunkCache(void* context, const RelocChunkHeader* header) __asm__("FUN_00324c00");
void ResetMultiplayerState(s32 enabled, s32 flags) __asm__("FUN_00324c38");
#else
void FlushResourceChunkCache(void*, void*) __asm__("FUN_00324c00");
void ResetMultiplayerState(s32, s32) __asm__("FUN_00324c38");
#endif
void InitMultiplayerModelInfo(s32 enabled, s32 flags) __asm__("FUN_00324c78");
CPed* ConstructCopPed(CPed* ped, s32 copType, s32 modifier) __asm__("FUN_00324d08");
void MultiplayerFn_003271e8(void*) __asm__("FUN_003271e8");
void CCopPed_ClearPursuit(CPed* ped) __asm__("FUN_003271e8");
void* LuaCheckSoundObject(void*, s32) __asm__("FUN_00328278");
void LuaPushSoundObject(void*, void*) __asm__("FUN_003282a8");
void* SetRGBA(void*, u8, u8, u8, u8) __asm__("FUN_003287d8");
void SetupMultiplayerHudIconMappings(s32, s32) __asm__("FUN_00328a48");
u32 GetVehicleColourRGB(s32, s32, s32) __asm__("FUN_00329668");
u32 GetVehicleSecondaryColourRGB(s32, s32, s32) __asm__("FUN_00329708");
void InitMultiplayerTextureStream(s32, s32) __asm__("FUN_003297b0");
void ResetTextureUploadCacheRoot(s32, s32) __asm__("FUN_00329c00");
void ResetPedAnimActionState(void*, s32) __asm__("FUN_0032a040");
void FaceNearestTargetForPedAnim(void*, CPed*) __asm__("FUN_0032ab20");
void AdvancePedAnimSubAction(void*, void*, void*) __asm__("FUN_0032af08");
s32 IsAnimValueInSlotRange(CMultiplayerAnimState* state, u8 value, const CMultiplayerAnimSubEntry* subEntry, s32 slot, s8* outOffset) __asm__("FUN_0032b020");
void SetAnimClipSlotValue(CMultiplayerAnimState* state, u32 index, u32 value) __asm__("FUN_0032b0c8");
u32 GetAnimClipSlotValue(s32, u32) __asm__("FUN_0032b120");
u32 DoesAnimSubEntryMatchState(CMultiplayerAnimState* state, const CMultiplayerAnimSubEntry* subEntry, u32 stateValue) __asm__("FUN_0032b160");
s32 GetAnimSubEntryClipIndex(CMultiplayerAnimState* state, u32 slot, s32 subEntryIndex) __asm__("FUN_0032b220");
void ClearAnimSlotClipState(CMultiplayerAnimState* state, u32 slot) __asm__("FUN_0032b2b8");
s32 ProcessAnimSlot(CMultiplayerAnimState* state, s32 slot, u32 rawAlpha, void* animGroup,
                    CMultiplayerTaskFlags* taskFlags, CPed* ped, s32 isResetPass, u8 rawLastAnim) __asm__("FUN_0032b368");
void UpdateAnimState(void*, void*, CPed*, s32) __asm__("FUN_0032bc90");
void UpdatePedAnimBlendFromTable(void*, void*) __asm__("FUN_0032c130");
void MultiplayerFn_003aea70(void*, const void*, s32) __asm__("FUN_003aea70");
u16 MultiplayerFn_003aea40(const u16*) __asm__("FUN_003aea40");
s32 MultiplayerFn_003aeb18(const void*, const void*, s32) __asm__("FUN_003aeb18");
void MarkAnimNodeDirtyFlags(s32) __asm__("FUN_0032c298");
s32* FindStreamBuffer(s32 streamId) __asm__("FUN_0032c7c8");
void DrawScreenOverlayBorder(u32 color) __asm__("FUN_0032cd60");

// Declarations for CCopPed_ProcessControl helpers
void MultiplayerFn_001f4bf0(CPed*) __asm__("FUN_001f4bf0");
void CPed_SetLookFlag(CPed*, CPed*, s32, s32, s32) __asm__("FUN_001f0d68");
void CPed_ResetPedState(CPed*) __asm__("FUN_00201ef0");
void CPed_SetLookTimer(CPed*, s32) __asm__("FUN_00203a70");
s32 MultiplayerFn_00204c40(CPed*) __asm__("FUN_00204c40");
void SetPedMoveSpeedRatio(f32, CPed*) __asm__("FUN_00218400");
void CPed_GetSeekPosition(CVectorPad*, CPed*) __asm__("FUN_002189e0");
u32 GetRandomNumber(void) __asm__("FUN_00408058");
s64 MultiplayerFn_00443bc8(u64, s32) __asm__("FUN_00443bc8");
s32 CWorld_ProcessLineOfSight(void*, CVectorPad*, void*, void*, s32, s32, s32, s32) __asm__("FUN_001908c0");
s32 CWorld_TestSphereAgainstWorld(f32, CVectorPad*, CPed*, s32, s32, s32, s32, s32, s32) __asm__("FUN_00197908");
void MultiplayerFn_001d0970(CPed*, CPed*) __asm__("FUN_001d0970");
void CPed_SetWeaponSlot(CPed*) __asm__("FUN_00200168");
void CPed_SetWanderPath(CPed*, s8) __asm__("FUN_00206568");
void MultiplayerFn_00206ce8(CPed*) __asm__("FUN_00206ce8");
s32 MultiplayerFn_00212dd0(CPed*) __asm__("FUN_00212dd0");
void MultiplayerFn_00218af8(CPed*) __asm__("FUN_00218af8");
void MultiplayerFn_002ce018(CWeapon*, s32, s32) __asm__("FUN_002ce018");
s32 CWeapon_IsTypeMelee(CWeapon*) __asm__("FUN_002cea70");
s32 MultiplayerFn_002ca5a8(CWeapon*, CVector*, f32*) __asm__("FUN_002ca5a8");
s32 MultiplayerFn_00377520(void*) __asm__("FUN_00377520");
void CSprite_RenderBufferedOneXLUSprite(f32, f32, f32, f32, f32, f32, u8, u8, u8, u8, u8) __asm__("FUN_003a03a8");
void MultiplayerFn_00119918(u8*, f32) __asm__("FUN_00119918");
void MultiplayerFn_00116cd8(u8*, f32, f32, u16, u8, u8, u8, u8) __asm__("FUN_00116cd8");
f32 CGeneral_GetAngleBetweenPoints(f32, f32, f32, f32) __asm__("FUN_003690b0");
void MultiplayerFn_00300368(CPed*, CVehicle*) __asm__("FUN_00300368");
u8* MultiplayerFn_00377460(void*) __asm__("FUN_00377460");
void CPed_RestorePreviousState(CPed*) __asm__("FUN_00392f10");
void CPed_RestorePreviousObjective(CPed*) __asm__("FUN_003bc8f8");
s32 MultiplayerFn_003e99d0(CVehicle*) __asm__("FUN_003e99d0");
void CCopPed_CopAI(CPed*) __asm__("FUN_00325cd8");
void MultiplayerFn_00326e18(s32) __asm__("FUN_00326e18");
void CCopPed_ScanForCrimes(CPed* ped) __asm__("FUN_00326e18");
void CCopPed_SetArrestPlayer(CPed*, CPed*) __asm__("FUN_00327478");
void CCopPed_ArrestPlayer(CPed* ped) __asm__("FUN_00327740");
void CCopPed_ProcessHeliSwat(CPed* ped) __asm__("FUN_003279c8");
void CCopPed_ProcessStinger(CPed* ped) __asm__("FUN_00327d98");
s32 MultiplayerFn_0040d420(void) __asm__("FUN_0040d420");
CWeaponInfo* GetWeaponInfoForType(s32) __asm__("FUN_00407120");
s32 MultiplayerFn_00203e30(CPed*) __asm__("FUN_00203e30");
s32 WeaponInfoHasFlag(CWeaponInfo*, s32) __asm__("FUN_00476098");
void MultiplayerFn_00203ba0(CPed*, s32) __asm__("FUN_00203ba0");
void MultiplayerFn_00203a98(CPed*, s32) __asm__("FUN_00203a98");
CPed* MultiplayerFn_00218a48(CPed*) __asm__("FUN_00218a48");
void CPed_ClearDuck(CPed*, s32) __asm__("FUN_0030a468");
s32 CWorld_GetIsLineOfSightClear(const CVectorPad*, const CVectorPad*, s32, s32, s32, s32, s32, s32) __asm__("FUN_0018fc88");
s32 CVehicle_IsLawEnforcementVehicle(CVehicle*) __asm__("FUN_003ea160");
s32 CPed_IsGangMember(CPed*) __asm__("FUN_0020c320");
void CPed_SetMyVehicle(CPed*, CVehicle*) __asm__("FUN_002195d8");
s32 CPed_GetWeaponSlot(CPed*, s32) __asm__("FUN_00200148");
CVectorPad* FindPlayerSpeed(void) __asm__("FUN_0024a238");
void MultiplayerFn_00326fd8(void*, s32) __asm__("FUN_00326fd8");
void CCopPed_SetPursuit(CPed* ped, s32 force) __asm__("FUN_00326fd8");
void CCopPed_SelectWeapon(void*) __asm__("FUN_00328200");

#ifdef NON_MATCHING
void DrawHudHealth(CHud* hud) __asm__("FUN_0031fce8");
void DrawHudHealth(CHud* hud) {
    CPed* playerPed = reinterpret_cast<CPed*>(gPlayers[PlayerInFocus * 100]);
    s16 health = static_cast<s16>(static_cast<s32>(playerPed->m_fHealth));
    bool flashActive = (m_FrameCounter & 8) != 0;
    if ((hud->m_ItemToFlash != ITEM_HEALTH || flashActive) && (health >= 10 || flashActive)) {
        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        if (MultiplayerFn_002af138(gpMenuPrefs) != 0) {
            MultiplayerFn_0031db20(hud, health);
            MultiplayerFn_0031ef00(hud);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0031fce8);
#endif

#ifdef NON_MATCHING
void DrawHudWantedStars(CHud* hud) __asm__("FUN_0031fdf0");
void DrawHudWantedStars(CHud* hud) {
    CPed* playerPed = reinterpret_cast<CPed*>(gPlayers[PlayerInFocus * 100]);
    s32 wantedLevel = playerPed->m_nWantedLevel;
    s32 prevWantedLevel = playerPed->m_nMinWantedLevel;
    if (hud->m_nLastWanted == wantedLevel) {
        MultiplayerFn_0031c328(hud, 0, 0);
    } else {
        MultiplayerFn_0031c328(hud, 0, 1);
        hud->m_nLastWanted = wantedLevel;
    }
    if (hud->m_nWantedState != 0) {
        u8 starText[2];
        starText[0] = 0x16;
        starText[1] = 0;
        f32 posX = 441.0f;
        for (s32 starIndex = 0; starIndex < 6; starIndex++) {
            if (gpMenuPrefs == 0) {
                MenuPrefs_Initialise();
            }
            if (MultiplayerFn_002af138(gpMenuPrefs) != 0 && hud->m_aHudItems[5] != 0) {
                bool flashOn = (m_FrameCounter & 4) != 0;
                u32 lastChangeTime = static_cast<u32>(playerPed->m_nUnk90C);
                if (starIndex < wantedLevel && (lastChangeTime + 2000U < m_snTimeInMilliseconds || flashOn)) {
                    MultiplayerFn_0031ef08(posX, 63.0f, hud, starText, 0);
                } else if (starIndex < prevWantedLevel && flashOn) {
                    MultiplayerFn_0031ef08(posX, 63.0f, hud, starText, 1);
                }
            }
            if (gpMenuPrefs == 0) {
                MenuPrefs_Initialise();
            }
            f32 stepX = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 11.0f : 13.5f;
            posX -= stepX;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0031fdf0);
#endif

#ifdef NON_MATCHING
void DrawHudCapacityCounter(void) __asm__("FUN_0031fff0");
void DrawHudCapacityCounter(void) {
    u8 color[16];
    if (gMultiplayer_004CD440 == 0) {
        return;
    }

    f32 currentValue = gMultiplayer_004E4A68[PlayerInFocus * 100];
    if (currentValue <= gMultiplayer_004CD390 * 0.7f || currentValue <= 40.0f || CTheScripts_IsPlayerOnAMission() != 0) {
        gMultiplayer_00488654 = 0;
        return;
    }

    if (gTextObject == 0) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    void* labelText = MultiplayerFn_003fa808((void*)Text_Get(gTextObject, gMultiplayer_004B74B8));
    if ((s32)currentValue == (s32)gMultiplayer_004CD390) {
        FormatString(gString, gMultiplayer_004B74C0, labelText, (s32)currentValue);
    } else {
        FormatString(gString, gMultiplayer_004B74A8, labelText, (s32)currentValue, (s32)gMultiplayer_004CD390);
    }

    AsciiToUnicode(gString, gUString);
    Font_SetStyle(2);
    Font_Reset();
    Font_SetJustify(4);
    if ((m_snTimeInMilliseconds & 0x200) == 0) {
        RGBA_Make(color, 0xB2, 0, 0xA2, 0xB4);
    } else {
        RGBA_Make(color, 0xCC, 0, 0xB9, 0xB4);
    }
    Font_SetColor(color);
    Font_PrintString(gUString, 0x1CD, 0x69);

    if (gTextObject == 0) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 statusTextId = Text_Get(gTextObject, MultiplayerFn_0028ace0(gMultiplayer_004E4A68[PlayerInFocus * 100]));
    if (statusTextId != gMultiplayer_006EDE20) {
        gMultiplayer_00488654 = 100;
        gMultiplayer_006EDE20 = statusTextId;
    }
    if (gMultiplayer_00488654 != 0) {
        gMultiplayer_00488654--;
        MultiplayerFn_001a7728(gUString);
        Font_PrintString(gUString, 0x1CD, 0x80);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0031fff0);
#endif

#ifdef NON_MATCHING
void DrawHudZoneName(CHud* hud) __asm__("FUN_00320338");
void DrawHudZoneName(CHud* hud) {
    if (hud->m_aHudItems[6] == 0) {
        return;
    }
    if (MultiplayerFn_0031f3b8(hud) == NULL) {
        return;
    }

    u16* zoneName = MultiplayerFn_0031f3b8(hud);
    s32 state = hud->m_ZoneState;
    if (zoneName != hud->m_pLastZoneName) {
        switch (state) {
            case 0:
                hud->m_nUnk2420 = 0;
                hud->m_nUnk2424 = 0;
                hud->m_ZoneState = 2;
                hud->m_pZoneToPrint = MultiplayerFn_0031f3b8(hud);
                if ((u32)(hud->m_nZoneState - 1) < 2) {
                    hud->m_nZoneState = 3;
                }
                break;
            case 1:
                if (hud->m_nUnk18 == 0) {
                    hud->m_ZoneState = 4;
                }
                hud->m_nUnk2420 = 5;
                hud->m_pZoneToPrint = MultiplayerFn_0031f3b8(hud);
                break;
            case 2:
            case 3:
            case 4:
                hud->m_ZoneState = 4;
                hud->m_nUnk2420 = 5;
                hud->m_pZoneToPrint = MultiplayerFn_0031f3b8(hud);
                break;
            default:
                break;
        }
        hud->m_pLastZoneName = MultiplayerFn_0031f3b8(hud);
        state = hud->m_ZoneState;
    }

    f32 alpha = 255.0f;
    if (state == 0) {
        hud->m_pZoneToPrint = NULL;
        return;
    }
    if (state == 2) {
        s32 delta = (s32)FloatToInt(ms_fTimeStep * 20.0f);
        s32 timer = hud->m_nUnk2424 + delta;
        hud->m_nUnk2424 = timer;
        if (1000.0f < (f32)timer) {
            hud->m_nUnk2424 = 1000;
            hud->m_ZoneState = 1;
        }
        alpha = (f32)hud->m_nUnk2424 * 0.25500003f;
    } else if (state == 1) {
        hud->m_nUnk2424 = 1000;
        if (10000.0f < (f32)hud->m_nUnk2420) {
            hud->m_ZoneState = 3;
        }
    } else if (state == 3) {
        s32 delta = (s32)FloatToInt(ms_fTimeStep * 20.0f);
        s32 timer = hud->m_nUnk2424 - delta;
        hud->m_nUnk2424 = timer;
        if ((f32)timer < 0.0f) {
            hud->m_nUnk2424 = 0;
            hud->m_ZoneState = 0;
        }
        alpha = (f32)hud->m_nUnk2424 * 0.25500003f;
    } else if (state == 4) {
        s32 delta = (s32)FloatToInt(ms_fTimeStep * 20.0f);
        s32 timer = hud->m_nUnk2424 - delta;
        hud->m_nUnk2424 = timer;
        if ((f32)timer < 0.0f) {
            hud->m_ZoneState = 2;
            hud->m_pZoneToPrint = hud->m_pLastZoneName;
            hud->m_nUnk2424 = 0;
        }
        alpha = (f32)hud->m_nUnk2424 * 0.25500003f;
    }

    if (hud->m_Message[0] == 0 &&
        gMultiplayer_006EDE28[1] == 0.0f &&
        gMultiplayer_006EDE28[6] == 0.0f &&
        gMultiplayer_006EDE28[2] == 0.0f) {
        s32 delta = (s32)FloatToInt(ms_fTimeStep * 20.0f);
        hud->m_nUnk2420 += delta;
        Font_SetStyle(0);
        Font_Reset();
        Font_SetJustify(0x14);
        Font_SetScale(1.0f);
        if (CHud_m_HideRadar == 0 && hud->m_pZoneToPrint != NULL) {
            CRGBA color;
            RGBA_Make(&color, 0xFF, 0xFF, 0xFF, (s32)alpha & 0xFF);
            f32 height = Font_GetHeight();
            CRect rect;
            Rect_Set(0.0f, 234.0f, 456.0f, height + 234.0f, &rect);
            Font_PrintStringInternal(hud->m_pZoneToPrint, 0, 0, &color, &rect, 1);
        }
    } else {
        hud->m_ZoneState = 3;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00320338);
#endif
#ifdef NON_MATCHING
void DrawVehicleName(CHud* hud) __asm__("FUN_00320710");
void DrawVehicleName(CHud* hud) {
    if (hud->m_aHudItems[7] == 0) {
        return;
    }

    u16* vehicleName = hud->m_pVehicleName;
    if (vehicleName == NULL) {
        hud->m_pLastVehicleName = NULL;
        hud->m_VehicleState = 0;
        hud->m_VehicleNameTimer = 0;
        hud->m_VehicleFadeTimer = 0;
        return;
    }

    if (vehicleName != hud->m_pLastVehicleName) {
        s32 state = hud->m_VehicleState;
        if (state == 0) {
            hud->m_pVehicleNameToPrint = vehicleName;
            hud->m_VehicleState = 2;
            hud->m_VehicleNameTimer = 0;
            hud->m_VehicleFadeTimer = 0;
            if (hud->m_ZoneState == 1 || hud->m_ZoneState == 2) {
                hud->m_ZoneState = 3;
            }
        } else {
            if (state >= 0 && state < 5) {
                hud->m_VehicleNameTimer = 0;
                hud->m_VehicleState = 4;
            }
        }
        hud->m_pLastVehicleName = hud->m_pVehicleName;
    }

    s32 state = hud->m_VehicleState;
    if (state == 0) {
        return;
    }

    switch (state) {
        case 1:
            if ((f32)hud->m_VehicleNameTimer > 10000.0f) {
                hud->m_VehicleState = 3;
                hud->m_VehicleFadeTimer = 1000;
            }
            break;
        case 2: {
            s32 delta = (s32)FloatToInt(ms_fTimeStep * 20.0f);
            s32 timer = hud->m_VehicleFadeTimer + delta;
            hud->m_VehicleFadeTimer = timer;
            if ((f32)timer > 1000.0f) {
                hud->m_VehicleFadeTimer = 1000;
                hud->m_VehicleState = 1;
            }
            break;
        }
        case 3: {
            s32 delta = (s32)FloatToInt(ms_fTimeStep * 20.0f);
            s32 timer = hud->m_VehicleFadeTimer - delta;
            hud->m_VehicleFadeTimer = timer;
            if (timer < 0) {
                hud->m_VehicleFadeTimer = 0;
                hud->m_VehicleState = 0;
            }
            break;
        }
        case 4: {
            s32 delta = (s32)FloatToInt(ms_fTimeStep * 20.0f);
            s32 timer = hud->m_VehicleFadeTimer - delta;
            hud->m_VehicleFadeTimer = timer;
            if (timer < 0) {
                hud->m_VehicleState = 2;
                hud->m_pVehicleNameToPrint = hud->m_pLastVehicleName;
                hud->m_VehicleFadeTimer = 0;
                hud->m_VehicleNameTimer = 0;
            }
            break;
        }
        default:
            break;
    }

    if (hud->m_Message[0] == 0) {
        s32 delta = (s32)FloatToInt(ms_fTimeStep * 20.0f);
        hud->m_VehicleNameTimer += delta;

        Font_SetStyle(0);
        Font_Reset();
        Font_SetJustify(0x14);
        Font_SetScale(1.0f);

        CRGBA color;
        RGBA_Make(&color, 0xFF, 0xFF, 0xFF, 0xFF);
        f32 height = Font_GetHeight();

        CRect rect;
        Rect_Set(0.0f, 210.0f, 456.0f, height + 210.0f, &rect);
        Font_PrintStringInternal(hud->m_pVehicleNameToPrint, 0, 0, &color, &rect, 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00320710);
#endif

#ifdef NON_MATCHING
void DrawOnscreenCounterLabels(CHud* hud) __asm__("FUN_003209d0");
void DrawOnscreenCounterLabels(CHud* hud) {
    for (s32 i = 0; i < 3; i++) {
        CUserDisplayCounterEntry* counter = &gMultiplayer_0050AA60[i];
        if (counter->m_bCounterProcessed == 1) {
            if (gMultiplayer_006EDEA0[i] == 0) {
                gMultiplayer_006EDEB0[i] = 1;
            }
            s16 flashTimer = (s16)gMultiplayer_006EDEB0[i];
            gMultiplayer_006EDEA0[i] = 1;
            if (flashTimer != 0) {
                s16 next = (s16)(flashTimer + 1);
                gMultiplayer_006EDEB0[i] = (u16)next;
                if (next > 50) {
                    gMultiplayer_006EDEB0[i] = 0;
                }
            }

            bool drawText = false;
            if ((m_FrameCounter & 4) == 0) {
                if ((s16)gMultiplayer_006EDEB0[i] == 0) {
                    drawText = counter->m_aCounterText2[0] != 0;
                }
            } else {
                drawText = counter->m_aCounterText2[0] != 0;
            }

            if (drawText) {
                if (gTextObject == 0) {
                    gTextObject = CText_Construct(AllocMemory(5000));
                }
                s32 text = Text_Get(gTextObject, &counter->m_aCounterText2[0]);

                MultiplayerFn_0031f368(hud);

                CRGBA color;
                RGBA_Make(&color, 0xFF, 0xFF, 0xFF, hud->m_HudAlpha);
                Font_SetColor(&color);

                f32 y = (f32)((u32)hud->m_nBigOnscreenLineCount * 31u
                            + (u32)hud->m_nOnscreenLineCount * 20u + 100u);
                if (gpMenuPrefs == 0) {
                    MenuPrefs_Initialise();
                }
                f32 x = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 415.0f : 405.0f;
                f32 height = Font_GetHeight();

                CRect rect;
                Rect_Set(x, y, 454.0f, y + height, &rect);
                Font_DrawRect(&rect);
                Font_PrintString((void*)text, 0, 0);
            }

            if (counter->m_aCounterText2[0] != 0) {
                hud->m_nBigOnscreenLineCount++;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_003209d0);
#endif
#ifdef NON_MATCHING
void DrawOnscreenTimer(CHud* hud) __asm__("FUN_00320c08");
void DrawOnscreenTimer(CHud* hud) {
    if (CUserDisplay_OnscnTimer.m_nState == 0 || CUserDisplay_OnscnTimer.m_bActiveFlag != 0) {
        gMultiplayer_006EDEB8 = 0;
    }

    for (s32 i = 0; i < 3; i++) {
        if (CUserDisplay_OnscnTimer.m_aCounters[i].m_bCounterProcessed == 0) {
            gMultiplayer_006EDEA0[i] = 0;
        }
    }

    if (CUserDisplay_OnscnTimer.m_bFlag15C == 1 && CUserDisplay_OnscnTimer.m_nState == 1) {
        if (CUserDisplay_OnscnTimer.m_bActiveFlag == 0) {
            MultiplayerFn_0031f368(hud);

            u8 textBuf[400];
            AsciiToUnicode((u8*)CUserDisplay_OnscnTimer.m_aText1, textBuf);
            MultiplayerFn_003f4180(0);

            CRGBA color;
            RGBA_Make(&color, CUserDisplay_OnscnTimer.m_nColorR, CUserDisplay_OnscnTimer.m_nColorG,
                         CUserDisplay_OnscnTimer.m_nColorB, hud->m_HudAlpha);
            Font_SetColor(&color);

            f32 y = (f32)((u32)hud->m_nBigOnscreenLineCount * 0x1F
                        + (u32)hud->m_nOnscreenLineCount * 0x14 + 100);
            f32 h = Font_GetHeight();

            CRect rect;
            Rect_Set(0.0f, y, 456.0f, y + h, &rect);
            Font_DrawRect(&rect);

            Rect_Set(0.0f, 0.0f, 478.0f, 270.0f, &rect);
            s32 width = Font_GetStringWidth(textBuf, 0, 0, &rect, 1);
            Font_PrintString(textBuf, 0, 0);

            if (CUserDisplay_OnscnTimer.m_aText2[0] != 0) {
                if (gTextObject == 0) {
                    gTextObject = CText_Construct(AllocMemory(5000));
                }
                s32 text = Text_Get(gTextObject, CUserDisplay_OnscnTimer.m_aText2);

                MultiplayerFn_003f4180(1);
                RGBA_Make(&color, CUserDisplay_OnscnTimer.m_nColorR, CUserDisplay_OnscnTimer.m_nColorG,
                             CUserDisplay_OnscnTimer.m_nColorB, hud->m_HudAlpha);
                Font_SetColor(&color);

                f32 y2 = (f32)((u32)hud->m_nBigOnscreenLineCount * 0x1F
                             + (u32)hud->m_nOnscreenLineCount * 0x14 + 100);
                if (gpMenuPrefs == 0) {
                    MenuPrefs_Initialise();
                }
                f32 maxX = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 415.0f : 405.0f;
                f32 endX = 456.0f - (f32)(width + 4);
                f32 x = (f32)(s32)(endX < maxX ? endX : maxX);
                f32 h2 = Font_GetHeight();

                Rect_Set(0.0f, y2, x, y2 + h2, &rect);
                Font_DrawRect(&rect);
                Font_PrintString((void*)text, 0, 0);
            }
        }

        if (CUserDisplay_OnscnTimer.m_nState == 1) {
            hud->m_nOnscreenLineCount++;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00320c08);
#endif
#ifdef NON_MATCHING
void DrawOnscreenCounters(CHud* hud) __asm__("FUN_00320f28");
// Draw/update the three multiplayer HUD counters and optional progress bars.
void DrawOnscreenCounters(CHud* hud) {
    if (gMultiplayer_0050AB74 != 1) {
        return;
    }

    for (s32 i = 0; i < 3; i++) {
        CUserDisplayCounterEntry& counter = gMultiplayer_0050AA60[i];
        if (counter.m_bCounterProcessed != 1) {
            continue;
        }

        bool draw;
        if ((m_FrameCounter & 4) != 0) {
            draw = true;
        } else if (gMultiplayer_006EDEB0[i] == 0) {
            draw = true;
        } else {
            draw = counter.m_aCounterText2[0] != 0;
        }

        if (draw) {
            f32 rightOffset;
            if (counter.m_nType == 0) {
                char textBuf[400];
                MultiplayerFn_0031f368(hud);
                AsciiToUnicode((u8*)counter.m_aCounterBuffer, (u8*)textBuf);
                MultiplayerFn_003f4180(0);

                CRGBA color;
                RGBA_Make(&color, counter.m_nColorR, counter.m_nColorG,
                             counter.m_nColorB, hud->m_HudAlpha);
                Font_SetColor(&color);

                f32 y = (f32)((u32)hud->m_nBigOnscreenLineCount * 0x1F
                            + (u32)hud->m_nOnscreenLineCount * 0x14 + 100);
                f32 height = Font_GetHeight();
                CRect rect;
                Rect_Set(0.0f, y, 456.0f, y + height, &rect);
                Font_DrawRect(&rect);

                CRect measureRect;
                Rect_Set(0.0f, 0.0f, 478.0f, 270.0f, &measureRect);
                s32 width = Font_GetStringWidth(textBuf, 0, 0, &measureRect, 1);
                rightOffset = (f32)(width + 4);
                Font_PrintString(textBuf, 0, 0);
            } else {
                s16 progressValue = (s16)ParseIntStr(counter.m_aCounterBuffer);
                f32 y = (f32)((u32)hud->m_nBigOnscreenLineCount * 0x1F
                            + (u32)hud->m_nOnscreenLineCount * 0x14 + 100);
                f32 barTop = y + 1.0f;
                f32 barBottom = barTop + 11.0f;

                if (gpMenuPrefs == 0) {
                    MenuPrefs_Initialise();
                }
                bool widescreen = MenuPrefs_GetWidescreen(gpMenuPrefs) != 0;
                rightOffset = widescreen ? 35.0f : 47.0f;

                if (gpMenuPrefs == 0) {
                    MenuPrefs_Initialise();
                }
                f32 borderX = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 425.0f : 413.0f;
                CRect rect;
                CRect_Init(&rect, borderX, barTop - 1.0f, 456.0f, barBottom + 1.0f);
                CRGBA color;
                SetRGBA(&color, 0, 0, 0, hud->m_HudAlpha);
                CSprite2d_DrawRect(&rect, &color, 1);

                if (gpMenuPrefs == 0) {
                    MenuPrefs_Initialise();
                }
                f32 barX = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 426.0f : 414.0f;
                CRect_Init(&rect, barX, barTop, 455.0f, barBottom);
                SetRGBA(&color, counter.m_nBarColorR, counter.m_nBarColorG,
                             counter.m_nBarColorB, hud->m_HudAlpha);
                CSprite2d_DrawRect(&rect, &color, 1);

                if (gpMenuPrefs == 0) {
                    MenuPrefs_Initialise();
                }
                f32 fillX = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 426.0f : 414.0f;
                f32 progress = (f32)progressValue * 0.01f;

                if (gpMenuPrefs == 0) {
                    MenuPrefs_Initialise();
                }
                f32 fillRight = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 426.0f : 414.0f;

                if (gpMenuPrefs == 0) {
                    MenuPrefs_Initialise();
                }
                if (MenuPrefs_GetWidescreen(gpMenuPrefs) == 0) {
                    progress = progress * 41.0f;
                } else {
                    progress = progress * 29.0f;
                }
                CRect_Init(&rect, fillX, barTop, fillRight + progress, barBottom);
                SetRGBA(&color, counter.m_nColorR, counter.m_nColorG,
                             counter.m_nColorB, hud->m_HudAlpha);
                CSprite2d_DrawRect(&rect, &color, 1);
            }

            if (counter.m_aCounterText1[0] != 0) {
                if (gTextObject == 0) {
                    gTextObject = CText_Construct(AllocMemory(5000));
                }
                s32 text = Text_Get(gTextObject, counter.m_aCounterText1);

                MultiplayerFn_0031f368(hud);
                CRGBA color;
                RGBA_Make(&color, counter.m_nColorR, counter.m_nColorG,
                             counter.m_nColorB, hud->m_HudAlpha);
                Font_SetColor(&color);

                f32 y = (f32)((u32)hud->m_nBigOnscreenLineCount * 0x1F
                            + (u32)hud->m_nOnscreenLineCount * 0x14 + 100);
                if (gpMenuPrefs == 0) {
                    MenuPrefs_Initialise();
                }
                f32 maxX = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 415.0f : 405.0f;
                f32 x = 456.0f - rightOffset;
                if (x > maxX) {
                    x = maxX;
                }
                x = (f32)(s32)x;

                f32 height = Font_GetHeight();
                CRect rect;
                Rect_Set(0.0f, y, x, y + height, &rect);
                Font_DrawRect(&rect);
                Font_PrintString((void*)text, 0, 0);
            }
        }

        hud->m_nOnscreenLineCount++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00320f28);
#endif
#ifdef NON_MATCHING
struct CRadarOverlayState {
    u8 m_pad00[0x1AD4];
    s32 m_bShiftSubtitleForRadar; // 0x1AD4
};

struct CCutsceneSubtitleState {
    u8 m_pad00[0x1C];
    s32 m_bHideSubtitle; // 0x1C
};

void DrawRadar(CHud* hud) __asm__("FUN_00321500");
void DrawRadar(CHud* hud) {
    if (hud->m_aHudItems[8] != 0) {
        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }

        if (MultiplayerFn_002af118(gpMenuPrefs) != 2 &&
            hud->m_nUnk2C20 != 2 &&
            hud->m_nUnk2C24 != 2) {
            if (hud->m_ItemToFlash != 8 || (m_FrameCounter & 8) != 0) {
                RwRenderStateSet(7, 2);

                if (gRadar == NULL) {
                    CRadar_Alloc();
                }
                MultiplayerFn_00110eb0(gRadar);
                if (gRadar == NULL) {
                    CRadar_Alloc();
                }

                f32 x1 = MultiplayerFn_0031f2d0() - 4.0f;
                f32 y1 = MultiplayerFn_0031f2e0() - 4.0f;
                f32 x2 = MultiplayerFn_0031f2d0() + MultiplayerFn_0031f270() + 4.0f;
                f32 y2 = MultiplayerFn_0031f2e0() + MultiplayerFn_0031f2c0() + 4.0f;

                CRect rect;
                CRect_Init(&rect, x1, y1, x2, y2);

                CRGBA c0;
                CRGBA c1;
                CRGBA c2;
                CRGBA c3;
                SetRGBA(&c0, 0xFF, 0xFF, 0xFF, 0xFF);
                SetRGBA(&c1, 0xFF, 0xFF, 0xFF, 0xFF);
                SetRGBA(&c2, 0xFF, 0xFF, 0xFF, 0xFF);
                SetRGBA(&c3, 0xFF, 0xFF, 0xFF, 0xFF);
                MultiplayerFn_003dffd0(&hud->m_Sprites[50], &rect, &c0, &c1, &c2, &c3);

                if (gRadar == NULL) {
                    CRadar_Alloc();
                }
                MultiplayerFn_00113418(gRadar);
            }

            if (gRadar == NULL) {
                CRadar_Alloc();
            }
            ((CRadarOverlayState*)gRadar)->m_bShiftSubtitleForRadar = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00321500);
#endif

#ifdef NON_MATCHING
void DrawScriptTextAndRectsBeforeFade(CHud* hud) __asm__("FUN_00321758");
void DrawScriptTextAndRectsBeforeFade(CHud* hud) {
    (void)hud;

    for (s32 i = 0; i < 20; i++) {
        intro_text_line* line = &CTheScripts_IntroTextLines[i];
        if (line->m_Text[0] != 0 && line->m_bTextBeforeFade) {
            Font_SetStyle(line->m_nFont);
            Font_Reset();
            Font_SetScale(line->m_fScaleY);

            CRGBA color;
            RGBA_Make(&color, line->m_sColor.r, line->m_sColor.g, line->m_sColor.b, line->m_sColor.a);
            Font_SetColor(&color);

            if (line->m_bJustify) {
                Font_SetJustify(1);
            }
            if (line->m_bRightJustify) {
                Font_SetJustify(4);
            }
            if (line->m_bCentered) {
                Font_SetJustify(2);
            }

            s32 atX = (s32)line->m_fAtX;
            s32 wrapX = (s32)line->m_fWrapX;
            CRect rect;
            Rect_Set((f32)atX, 0.0f, (f32)(atX + wrapX), 272.0f, &rect);
            Font_DrawRect(&rect);

            MultiplayerFn_003f4180(line->m_bTextProportional);
            Font_PrintString(line->m_Text, atX, (s32)line->m_fAtY);
        }
    }

    for (s32 i = 0; i < 16; i++) {
        intro_script_rectangle* drawRect = &gMultiplayer_0050DD30[i];
        if (drawRect->m_bIsUsed != 0 && drawRect->m_bBeforeFade != 0) {
            if (drawRect->m_nTextureId < 0) {
                CRect rect;
                CRect_Init(&rect, drawRect->m_sRect.left, drawRect->m_sRect.top,
                             drawRect->m_sRect.right, drawRect->m_sRect.bottom);
                CSprite2d_DrawRect(&rect, &drawRect->m_sColor, 1);
            } else {
                CRect rect;
                CRect_Init(&rect, drawRect->m_sRect.left, drawRect->m_sRect.top,
                             drawRect->m_sRect.right, drawRect->m_sRect.bottom);
                CSprite2d_Draw(&gMultiplayer_0050DEB0[drawRect->m_nTextureId], &rect, &drawRect->m_sColor);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00321758);
#endif
#ifdef NON_MATCHING
void DrawMessage(CHud* hud) __asm__("FUN_003219e0");
void DrawMessage(CHud* hud) {
    if (hud->m_Message[0] == 0 || hud->m_BigMessage[2][0] != 0 || hud->m_bMessageFlag != 0) {
        return;
    }

    if (hud->m_nZoneState != 0) {
        hud->m_nZoneState = 3;
    }
    if (hud->m_nVehicleState != 0) {
        hud->m_nVehicleState = 3;
    }

    Font_SetStyle(1);
    Font_Reset();
    Font_SetJustify(10);
    Font_SetScale(0.61f);

    if (TheCamera_m_WideScreenOn != 0) {
        gMultiplayer_00488658 = 1;
        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        if (MultiplayerFn_002af0f8(gpMenuPrefs) == 0) {
            if (gGameState == 0) {
                CGameState_Alloc();
            }
            if (((CCutsceneSubtitleState*)gGameState)->m_bHideSubtitle != 0) {
                return;
            }
        }

        CRect rect;
        Rect_Set(24.0f, 217.0f, 456.0f, 272.0f, &rect);
        Font_DrawRect(&rect);
        Font_PrintString(hud->m_Message, 0, 0);
        return;
    }

    if (gMultiplayer_00488658 != 0) {
        hud->m_Message[0] = 0;
    }
    gMultiplayer_00488658 = 0;

    CRect rect;
    Rect_Set(0.0f, 221.0f, 10000.0f, 272.0f, &rect);
    Font_DrawRect(&rect);

    Rect_Set(0.0f, 0.0f, 478.0f, 270.0f, &rect);
    s32 width = Font_GetStringWidth(hud->m_Message, 0, 0, &rect, 1);

    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }

    if (MultiplayerFn_002af118(gpMenuPrefs) == 2 ||
        hud->m_nUnk2C20 == 2 ||
        hud->m_nUnk2C24 == 2 ||
        (f32)width <= 292.0f) {
        Rect_Set(24.0f, 221.0f, 456.0f, 267.0f, &rect);
        Font_DrawRect(&rect);
    } else {
        f32 radarX = MultiplayerFn_0031f2d0();
        f32 radarW = MultiplayerFn_0031f270();
        Rect_Set(radarX + 24.0f + radarW, 221.0f, 456.0f, 267.0f, &rect);
        Font_DrawRect(&rect);
    }

    Font_PrintString(hud->m_Message, 0, 0);

    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    ((CRadarOverlayState*)gRadar)->m_bShiftSubtitleForRadar = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_003219e0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void DrawHelpMessage(CHud* hud) __asm__("FUN_00321cf8");
void DrawHelpMessage(CHud* hud) {
    if (hud->m_aHelpText1[0] == 0) {
        hud->m_nHelpState = 0;
        return;
    }

    if (MultiplayerFn_003aeb18(hud->m_aHelpText1, hud->m_aHelpText2, 0x100) == 0) {
        hud->m_nHelpTimer = 5;
        switch (hud->m_nHelpState) {
            case 0:
                hud->m_nHelpTimer = 0;
                hud->m_nHelpFadeTimer = 0;
                hud->m_nHelpState = 2;
                MultiplayerFn_003aea70(hud->m_aHelpText3, hud->m_aHelpText1, 0x100);
                hud->m_fHelpThreshold = (f32)MultiplayerFn_003aea40(hud->m_aHelpText1) * 0.05f + 3.0f;
                if (gMultiplayer_006F4CF4 == 0.0f) {
                    PlayFrontEndSound(DMAudio, 0xB4, 0);
                }
                break;
            case 1:
            case 2:
            case 3:
            case 4:
                hud->m_nHelpState = 4;
                break;
        }
        MultiplayerFn_003aea70(hud->m_aHelpText2, hud->m_aHelpText1, 0x100);
    }

    s32 state = hud->m_nHelpState;
    if (state == 0) {
        return;
    }

    if (state == 2) {
        if (TheCamera.m_WideScreenOn == 0 || hud->m_bHideRadar != 0) {
            s32 delta = (s32)FloatToInt(ms_fTimeStep * 20.0f);
            s32 fade = hud->m_nHelpFadeTimer + delta * 2;
            hud->m_nHelpFadeTimer = fade;
            if (0.0f < (f32)fade) {
                hud->m_nHelpFadeTimer = 0;
                hud->m_nHelpState = 1;
            }
        }
    } else if (state < 3) {
        if (state == 1) {
            hud->m_nHelpFadeTimer = 600;
            if (hud->m_nHelpMode == 0) {
                f32 timer = (f32)hud->m_nHelpTimer;
                if (!(timer <= hud->m_fHelpThreshold * 1000.0f &&
                      (hud->m_nHelpTime == 0 || timer <= 1500.0f))) {
                    hud->m_nHelpState = 3;
                }
            }
        }
    } else if (state == 3) {
        s32 delta = (s32)FloatToInt(ms_fTimeStep * 20.0f);
        s32 fade = hud->m_nHelpFadeTimer - delta * 2;
        hud->m_nHelpFadeTimer = fade;
        if ((f32)fade < 0.0f ||
            (TheCamera.m_WideScreenOn != 0 && hud->m_bHideRadar == 0)) {
            hud->m_nHelpFadeTimer = 0;
            hud->m_nHelpState = 0;
            hud->m_bHideRadar = 0;
        }
    } else if (state == 4) {
        s32 delta = (s32)FloatToInt(ms_fTimeStep * 20.0f);
        s32 fade = hud->m_nHelpFadeTimer - delta * 2;
        hud->m_nHelpFadeTimer = fade;
        if ((f32)fade < 0.0f) {
            hud->m_nHelpState = 2;
            hud->m_nHelpFadeTimer = 0;
            MultiplayerFn_003aea70(hud->m_aHelpText3, hud->m_aHelpText2, 0x100);
        }
    }

    if (TheCamera.m_WideScreenOn != 0 && hud->m_bHideRadar == 0) {
        return;
    }

    s32 delta = (s32)FloatToInt(ms_fTimeStep * 20.0f);
    hud->m_nHelpTimer += delta;

    Font_SetStyle(1);
    Font_Reset();
    Font_SetJustify(9);
    Font_SetScale(0.6f);

    CRGBA color;
    RGBA_Make(&color, 0, 0, 0, 0x80);
    MultiplayerFn_003f4450(1, &color);

    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    bool widescreen = MenuPrefs_GetWidescreen(gpMenuPrefs) != 0;
    f32 right = widescreen ? 193.0f : 248.0f;

    CRect rect;
    Rect_Set(28.0f, 20.0f, right, 272.0f, &rect);
    s32 lines = CFont_CountLines(hud->m_aHelpText3, (s32)rect.left, &rect, 1);
    f32 lineHeight = Font_GetHeight();
    rect.top = (f32)((s32)((f32)lines * lineHeight) + 20);

    RGBA_Make(&color, 0xFF, 0xFF, 0xFF, 0xFF);
    Font_PrintStringInternal(hud->m_aHelpText3, 0, 0, &color, &rect, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00321cf8);
#endif

#ifdef NON_MATCHING
// Draw/update the multiplayer big message in the upper HUD slot.
void DrawMultiplayerBigMessage0(CHud* hud) __asm__("FUN_003221a0");
void DrawMultiplayerBigMessage0(CHud* hud) {
    if (hud->m_BigMessage[0][0] == 0) {
        gMultiplayer_006EDE28[0] = 0.0f;
        return;
    }
    if (gMultiplayer_006EDE28[0] == 0.0f) {
        gMultiplayer_006EDE48[0] = -60.0f;
        gMultiplayer_006EDE28[0] = 1.0f;
        gMultiplayer_006EDE68[0] = 0.0f;
        return;
    }

    Font_SetStyle(2);
    Font_Reset();
    Font_SetJustify(2);

    gMultiplayer_006EDE28[0] += (f32)(u32)FloatToInt(ms_fTimeStep * 20.0f);
    if (gMultiplayer_006EDE48[0] < 460.0f) {
        gMultiplayer_006EDE48[0] += (f32)(u32)FloatToInt(ms_fTimeStep * 20.0f) * 0.3f;
        gMultiplayer_006EDE68[0] += (f32)(u32)FloatToInt(ms_fTimeStep * 20.0f) * 0.4f;
        if (gMultiplayer_006EDE68[0] > 255.0f) {
            gMultiplayer_006EDE68[0] = 255.0f;
        }
    } else {
        if (gMultiplayer_006EDE28[0] >= 5000.0f) {
            gMultiplayer_006EDE28[0] = 5000.0f;
            gMultiplayer_006EDE68[0] -= (f32)(u32)FloatToInt(ms_fTimeStep * 20.0f) * 0.4f;
        }
        if (gMultiplayer_006EDE68[0] <= 0.0f) {
            gMultiplayer_006EDE68[0] = 0.0f;
            hud->m_BigMessage[0][0] = 0;
        }
    }

    u32 alpha = (u32)(s32)gMultiplayer_006EDE68[0] & 0xFF;
    if (hud->m_HudAlpha < alpha) {
        alpha = hud->m_HudAlpha;
    }

    if (gTextObject == 0) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    char str1[256];
    StrCpy(str1, (const char*)MultiplayerFn_003fa808((void*)Text_Get(gTextObject, gMultiplayer_004B7508)));

    if (gTextObject == 0) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    char str2[256];
    StrCpy(str2, (const char*)MultiplayerFn_003fa808((void*)Text_Get(gTextObject, gMultiplayer_004B7510)));

    if (gTextObject == 0) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    char str3[256];
    StrCpy(str3, (const char*)MultiplayerFn_003fa808((void*)Text_Get(gTextObject, gMultiplayer_004B7518)));

    u16* text = &hud->m_BigMessage[0][0];
    f32 y = 135.0f;
    bool different = StrCaseCmp(str1, (const char*)MultiplayerFn_003fa808(text)) != 0 &&
                     StrCaseCmp(str2, (const char*)MultiplayerFn_003fa808(text)) != 0 &&
                     StrCaseCmp(str3, (const char*)MultiplayerFn_003fa808(text)) != 0;

    CRGBA color;
    if (different) {
        RGBA_Make(&color, 0xFF, 0xE3, 0x4F, (s32)alpha);
        Font_SetColor(&color);
        if (hud->m_BigMessage[2][0] == 0) {
            y = 98.0f;
        }
    } else {
        RGBA_Make(&color, 0xED, 0x82, 0xB4, (s32)alpha);
        Font_SetColor(&color);
        if (hud->m_BigMessage[2][0] == 0) {
            y = 110.0f;
        }
    }

    gMultiplayer_00487480 = 1;
    Font_PrintString(text, 0xF0, (s32)y);
    gMultiplayer_00487480 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_003221a0);
#endif

#ifdef NON_MATCHING
void DrawMultiplayerBigMessage7(CHud* hud) __asm__("FUN_00322668");
void DrawMultiplayerBigMessage7(CHud* hud) {
    if (hud->m_BigMessage[7][0] == 0) {
        return;
    }

    u8 alpha = hud->m_HudAlpha;
    f32 y = (hud->m_BigMessage[2][0] == 0) ? 150.0f : 175.0f;

    gMultiplayer_00487480 = 1;
    Font_SetStyle(1);
    Font_Reset();
    Font_SetJustify(2);

    CRGBA color;
    RGBA_Make(&color, 0xED, 0x82, 0xB4, alpha);

    CRect rect;
    Rect_Set(24.0f, 0.0f, 456.0f, 272.0f, &rect);

    Font_PrintStringInternal(hud->m_BigMessage[7], 0, (s32)y, &color, &rect, 1);
    gMultiplayer_00487480 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00322668);
#endif

#ifdef NON_MATCHING
void DrawMultiplayerBigMessage2(CHud* hud) __asm__("FUN_00322760");
void DrawMultiplayerBigMessage2(CHud* hud) {
    if (hud->m_BigMessage[2][0] == 0) {
        gMultiplayer_006EDE30 = 0.0f;
        return;
    }

    MultiplayerFn_0031ca18(hud, 2, 0);
    if (gMultiplayer_006EDE30 == 0.0f) {
        gMultiplayer_006EDE70 = 0.0f;
        gMultiplayer_006EDE30 = 1.0f;
        if (hud->m_VehicleState != 0) {
            hud->m_VehicleState = 0;
        }
        if (hud->m_ZoneState != 0) {
            hud->m_ZoneState = 0;
        }
        return;
    }

    s32 timeStep = (s32)FloatToInt(ms_fTimeStep * 20.0f);
    gMultiplayer_006EDE70 += (f32)timeStep * 0.4f;
    if (gMultiplayer_006EDE70 > 255.0f) {
        gMultiplayer_006EDE70 = 255.0f;
    }

    u32 alpha = (u32)(s32)gMultiplayer_006EDE70 & 0xFF;
    if (hud->m_HudAlpha < alpha) {
        alpha = hud->m_HudAlpha;
    }

    CRGBA color;
    Font_SetStyle(2);
    Font_Reset();
    Font_SetJustify(2);
    RGBA_Make(&color, 0, 0xDC, 0x87, (s32)alpha);
    Font_SetColor(&color);
    Font_PrintString(hud->m_BigMessage[2], 0, 0x4C);
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00322760);
#endif

#ifdef NON_MATCHING
void DrawBigMessage6(CHud* hud) __asm__("FUN_00322900");
void DrawBigMessage6(CHud* hud) {
    if (hud->m_BigMessage[6][0] == 0 || hud->m_BigMessage[1][0] != 0) {
        gMultiplayer_006EDE40 = 0.0f;
        return;
    }

    if (gMultiplayer_006EDE28[6] == 0.0f) {
        gMultiplayer_006EDE60 = -60.0f;
        gMultiplayer_006EDE28[6] = 1.0f;
        hud->m_nUnk2424 = 0;
        hud->m_nVehicleState = 0;
        return;
    }

    Font_SetStyle(0);
    Font_Reset();
    Font_SetJustify(4);

    gMultiplayer_006EDE28[6] += (f32)(u32)FloatToInt(ms_fTimeStep * 20.0f);
    if (gMultiplayer_006EDE48[6] < 620.0f) {
        gMultiplayer_006EDE48[6] += (f32)(u32)FloatToInt(ms_fTimeStep * 20.0f) * 0.3f;
        gMultiplayer_006EDE68[6] += (f32)(u32)FloatToInt(ms_fTimeStep * 20.0f);
        if (gMultiplayer_006EDE68[6] > 255.0f) {
            gMultiplayer_006EDE68[6] = 255.0f;
        }
    } else {
        if (gMultiplayer_006EDE28[6] >= 5000.0f) {
            gMultiplayer_006EDE28[6] = 5000.0f;
            gMultiplayer_006EDE68[6] -= (f32)(u32)FloatToInt(ms_fTimeStep * 20.0f);
        }
        if (gMultiplayer_006EDE68[6] <= 0.0f) {
            gMultiplayer_006EDE68[6] = 0.0f;
            hud->m_BigMessage[6][0] = 0;
            gMultiplayer_006EDE28[6] = 0.0f;
        }
    }

    CRGBA color;
    RGBA_Make(&color, 0xDC, 0xAC, 2, 0xFF);
    Font_SetColor(&color);
    Font_PrintString(hud->m_BigMessage[6], 0, 0x10C);
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00322900);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void DrawPagerMessage(CHud* hud) __asm__("FUN_00322c08");
void DrawPagerMessage(CHud* hud) {
    if (TheCamera_m_WideScreenOn != 0) {
        return;
    }

    if (hud->m_PagerMessage[0] == 0) {
        if (gMultiplayer_004883E0 == 1) {
            gMultiplayer_004883E0 = 2;
            gMultiplayer_006EDE90 = 0;
        }
        if (hud->m_PagerMessage[0] == 0 && gMultiplayer_004883E0 != 2) {
            return;
        }
    }

    if (gMultiplayer_004883E0 == 0) {
        gMultiplayer_004883E0 = 1;
        gMultiplayer_006EDE8C = 150.0f;
    }

    if (gMultiplayer_004883E0 == 1) {
        if (gMultiplayer_006EDE8C > 0.0f) {
            f32 step = gMultiplayer_006EDE8C * 0.1f;
            if (step > 10.0f) {
                step = 10.0f;
            } else if (step < 2.0f) {
                step = 2.0f;
            }
            gMultiplayer_006EDE8C -= step;
            if (gMultiplayer_006EDE8C < 0.0f) {
                gMultiplayer_006EDE8C = 0.0f;
            }
        }
        if (gMultiplayer_006EDE90 == 0) {
            PlayFrontEndSound(DMAudio, 0x65, 0);
            gMultiplayer_006EDE90 = 1;
        }
    } else if (gMultiplayer_004883E0 == 2) {
        f32 step = gMultiplayer_006EDE8C * 0.1f;
        if (step < 2.0f) {
            step = 2.0f;
        }
        gMultiplayer_006EDE8C += step;
        if (gMultiplayer_006EDE8C > 150.0f) {
            gMultiplayer_004883E0 = 0;
            gMultiplayer_006EDE8C = 150.0f;
        }
    }

    f32 timer = gMultiplayer_006EDE8C;
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    bool widescreen = MenuPrefs_GetWidescreen(gpMenuPrefs) != 0;

    CRect rect1;
    CRGBA color;
    CRect rect2;

    f32 rect1Right = (widescreen ? 122.0f : 154.0f) - timer;
    CRect_Init(&rect1, 26.0f - timer, 18.666666f, rect1Right, 63.578941f);
    SetRGBA(&color, 0xFF, 0xFF, 0xFF, 0xFF);
    MultiplayerFn_003dff80(&hud->m_Sprites[32], &rect1, &color,
                 0.001f, 0.0f, 1.0f, 0.0f,
                 0.001f, 0.999f, 1.0f, 0.999f);

    Font_Reset();
    Font_SetStyle(3);
    Font_SetJustify(0);
    Font_SetScale(0.4f);

    RGBA_Make(&color, 0, 0, 0, 0x80);
    MultiplayerFn_003f4450(0, &color);

    s32 textY = (s32)(34.0f - timer);
    RGBA_Make(&color, 0x32, 0x32, 0x32, 0xFF);

    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    widescreen = MenuPrefs_GetWidescreen(gpMenuPrefs) != 0;
    f32 rect2Left = (widescreen ? 34.0f : 38.0f) - timer;

    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    widescreen = MenuPrefs_GetWidescreen(gpMenuPrefs) != 0;
    f32 rect2Right = (widescreen ? 113.0f : 142.0f) - timer;

    Rect_Set(rect2Left, 28.0f, rect2Right, 56.0f, &rect2);
    Font_PrintStringInternal(hud->m_PagerMessage, textY, 0x1C, &rect1, &rect2, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00322c08);
#endif

#ifdef NON_MATCHING
s32 IsHudMessageActive(void) __asm__("FUN_00323008");
s32 IsHudMessageActive(void) {
    return 0 < gMultiplayer_004883E0;
}
#else
extern "C" {
    s32 IsHudMessageActive(void) __asm__("FUN_00323008");
    void MultiplayerFn_00324910(void) __asm__("FUN_00324910");
    void RegisterRelocatableChunk(u32 param_1) __asm__("FUN_00324a18");
    s32 RelocateAndInitResourceChunk(void* param_1, s32 param_2, s32 param_3) __asm__("FUN_00324a50");
    void RelocateResourceChunkDefault(void* param_1, s32 param_2) __asm__("FUN_00324aa0");
    void FlushResourceChunkCache(void* param_1, void* param_2) __asm__("FUN_00324c00");
    void ResetMultiplayerState(s32 param_1, s32 param_2) __asm__("FUN_00324c38");
    void MultiplayerFn_00324c58(void) __asm__("FUN_00324c58");
    void MultiplayerFn_00324ce8(void) __asm__("FUN_00324ce8");
    void CCopPed_Destroy(void* param_1, u32 param_2) __asm__("FUN_00324f50");
    void LuaPushSoundObject(void* param_1, void* param_2) __asm__("FUN_003282a8");
    s32 LuaWidget_ByteValue(void* param_1) __asm__("FUN_003284b0");
    s32 Lua_SetObjectByte(void* param_1) __asm__("FUN_003286f8");
    void* SetRGBA(void* param_1, u8 param_2, u8 param_3, u8 param_4, u8 param_5) __asm__("FUN_003287d8");
    void MultiplayerNoOp_003289b8(void) __asm__("FUN_003289b8");
    void MultiplayerFn_003289c0(void) __asm__("FUN_003289c0");
    void MultiplayerNoOp_003289c0(void) __asm__("FUN_003289c8");
    void MultiplayerNoOp_003289c8(void) __asm__("FUN_003289d0");
    void MultiplayerNoOp_003289d0(void) __asm__("FUN_003289d8");
    void MultiplayerNoOp_003289f0(void) __asm__("FUN_003289f0");
    void MultiplayerNoOp_00328a20(void) __asm__("FUN_00328a20");
    void InitMultiplayerRenderState(void) __asm__("FUN_00328cd8");
    void ApplyVehicleMaterialColours(s32 param_1, s32 param_2) __asm__("FUN_00329630");
    void SetMultiplayerStreamValue(s32 param_1, u32 param_2) __asm__("FUN_003297a8");
    void InitMultiplayerTextureStreamDefault(void) __asm__("FUN_00329820");
    void ResetTextureUploadCacheRoot(s32 param_1, s32 param_2) __asm__("FUN_00329c00");
    void ResetTextureUploadCacheRootDefault(void) __asm__("FUN_00329c28");
    u8 GetPedAnimCurrentGroup(s32 param_1) __asm__("FUN_00329cb0");
    u32 GetAnimClipSlotValue(s32 param_1, u32 param_2) __asm__("FUN_0032b120");
    void UpdatePedAnimBlendFromTable(void* param_1, void* param_2) __asm__("FUN_0032c130");
    s32 ResolveAnimBlendOverride(void* param_1, s32 param_2, s32 param_3, void* param_4) __asm__("FUN_0032c1b0");
    void ResetMultiplayerAnimState(void* param_1) __asm__("FUN_0032c278");
    void MarkAnimNodeDirtyFlags(s32 param_1) __asm__("FUN_0032c298");
    void InitStreamBuffer(s32 param_1) __asm__("FUN_0032c800");
    s32 IsStreamBufferAtEnd(s32 param_1) __asm__("FUN_0032ccd8");
    s32 MultiplayerFn_0032cd08(void) __asm__("FUN_0032cd08");
    void MultiplayerFn_0032cd20(void) __asm__("FUN_0032cd20");
}

s32 IsHudMessageActive(void) {
    return 0 < gMultiplayer_004883E0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (scope / binocular / camera HUD overlays)
void DrawScopeOverlays(CHud* hud) __asm__("FUN_00323018");
void DrawScopeOverlays(CHud* hud) {
    enum {
        MODE_BINOCULARS = 0x2F,
        MODEL_HUNTER = 0x113,
        WEAPON_LASERSCOPE = 0x1F,
        WEAPON_ROCKETLAUNCHER = 0x20,
        WEAPON_CAMERA = 0x26,
        WEAPON_BINOCULARS = 0x27,
        SPRITE_SNIPER_SCOPE = 0x3F,
        SPRITE_CROSSHAIR = 0x40,
        SPRITE_LASER_SCOPE = 0x41,
        SPRITE_CAMERA_OVERLAY = 0x43,
        SPRITE_BINOCULARS = 0x47,
    };

    CRect rect;
    CRGBA color;
    CRGBA crosshairColor;
    void* drawSprite = NULL;
    bool drawCrosshair = false;
    bool drawRocketSight = false;
    u8 rocketRed = 0;
    u8 rocketGreen = 0;

    CPlayerInfo* players = reinterpret_cast<CPlayerInfo*>(gPlayers);
    CPed* ped = players[PlayerInFocus].m_pPed;
    s16 activeMode = TheCamera.Cams[TheCamera.ActiveCam].Mode;

    bool drawWeaponOverlay = false;
    if (activeMode == CCam::MODE_SNIPER || activeMode == CCam::MODE_ROCKETLAUNCHER ||
        activeMode == CCam::MODE_M16_1STPERSON || activeMode == CCam::MODE_HELICANNON_1STPERSON ||
        activeMode == CCam::MODE_CAMERA || activeMode == MODE_BINOCULARS ||
        hud->m_nBinocularsMode != 0) {
        if (ped == NULL || ped->m_Weapons[ped->m_nActiveWeaponSlot].IsTypeMelee()) {
            if (hud->m_nBinocularsMode != 0) {
                drawWeaponOverlay = true;
            }
        } else {
            drawWeaponOverlay = true;
        }
    }

    bool specialCamera = false;
    if (ped != NULL && ped->m_pMyVehicle != NULL &&
        ped->m_pMyVehicle->m_nModelIndex == MODEL_HUNTER) {
        specialCamera = MultiplayerFn_00377520(&TheCamera) != 0;
    }

    if (!drawWeaponOverlay && !specialCamera) {
        hud->m_nSpriteBrightness = 0;
        return;
    }

    RwRenderStateSet(7, 2);
    RwRenderStateSet(6, 0);

    s32 brightness = hud->m_nSpriteBrightness + 1;
    if (brightness > 0x1E) {
        brightness = 0x1E;
    }
    hud->m_nSpriteBrightness = static_cast<u16>(brightness);

    f32 brightnessScale = (GameSin(static_cast<f32>(m_snTimeInMilliseconds & 0x3FF) * 0.0061328127f) * 0.25f + 0.75f) *
                          0.033333335f * static_cast<f32>(hud->m_nSpriteBrightness);

    s16 mode = TheCamera.Cams[TheCamera.ActiveCam].Mode;

    if (mode == CCam::MODE_M16_1STPERSON || mode == CCam::MODE_M16_1STPERSON_RUNABOUT) {
        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        f32 left = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 208.0f : 197.33333f;
        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        f32 right = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 272.0f : 282.66666f;
        CRect_Init(&rect, left, 104.0f, right, 168.0f);
        drawSprite = &hud->m_Sprites[SPRITE_CROSSHAIR];
        drawCrosshair = true;
    } else if (mode == CCam::MODE_HELICANNON_1STPERSON) {
        if (ped->m_Weapons[ped->m_nActiveWeaponSlot].m_eWeaponType == WEAPON_ROCKETLAUNCHER) {
            RwRenderStateSet(10, 1);
            RwRenderStateSet(9, 2);
            RwRenderStateSet(4, 0);
            RwRenderStateSet(1, reinterpret_cast<s32>(gMultiplayer_004883E8->raster));
            rocketRed = static_cast<u8>(static_cast<s32>(brightnessScale * 100.0f));
            rocketGreen = static_cast<u8>(static_cast<s32>(brightnessScale * 200.0f));
            drawRocketSight = true;
        } else {
            if (gRadar == NULL) {
                CRadar_Alloc();
            }
            MultiplayerFn_00119918(reinterpret_cast<u8*>(gRadar), 40.0f);
            if (gpMenuPrefs == 0) {
                MenuPrefs_Initialise();
            }
            f32 left = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 208.0f : 197.33333f;
            if (gpMenuPrefs == 0) {
                MenuPrefs_Initialise();
            }
            f32 right = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 272.0f : 282.66666f;
            CRect_Init(&rect, left, 104.0f, right, 168.0f);
            drawSprite = &hud->m_Sprites[SPRITE_CROSSHAIR];
            drawCrosshair = true;
        }
    } else if (mode == CCam::MODE_1STPERSON_RUNABOUT) {
        if (gRadar == NULL) {
            CRadar_Alloc();
        }
        MultiplayerFn_00119918(reinterpret_cast<u8*>(gRadar), 130.0f);
        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        f32 left = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 217.6f : 210.13333f;
        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        f32 right = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 262.4f : 269.86667f;
        CRect_Init(&rect, left, 113.6f, right, 158.4f);
        drawSprite = &hud->m_Sprites[SPRITE_CROSSHAIR];
        drawCrosshair = true;
    } else if (specialCamera || mode == CCam::MODE_ROCKETLAUNCHER ||
               mode == CCam::MODE_ROCKETLAUNCHER_RUNABOUT) {
        rocketRed = static_cast<u8>(static_cast<s32>(brightnessScale * 100.0f));
        rocketGreen = static_cast<u8>(static_cast<s32>(brightnessScale * 200.0f));
        RwRenderStateSet(10, 1);
        RwRenderStateSet(9, 2);
        RwRenderStateSet(4, 0);
        RwRenderStateSet(1, reinterpret_cast<s32>(gMultiplayer_004883E8->raster));
        drawRocketSight = true;
    } else {
        s32 spriteIndex = SPRITE_SNIPER_SCOPE;
        f32 xOffset = 280.0f;
        f32 yOffset = 210.0f;

        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        if (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) {
            xOffset = 210.0f;
        }

        CPed* weaponPed = reinterpret_cast<CPed*>(FindPlayerPed());
        s32 weaponType = weaponPed->m_Weapons[weaponPed->m_nActiveWeaponSlot].m_eWeaponType;
        if (weaponType == WEAPON_LASERSCOPE) {
            spriteIndex = SPRITE_LASER_SCOPE;
        } else {
            weaponPed = reinterpret_cast<CPed*>(FindPlayerPed());
            weaponType = weaponPed->m_Weapons[weaponPed->m_nActiveWeaponSlot].m_eWeaponType;
            if (weaponType == WEAPON_CAMERA) {
                hud->m_nHudFadeTimer = 5;
                spriteIndex = SPRITE_CAMERA_OVERLAY;
                if (gpMenuPrefs == 0) {
                    MenuPrefs_Initialise();
                }
                xOffset = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 178.5f : 238.0f;
                yOffset = 102.0f;
            } else {
                weaponPed = reinterpret_cast<CPed*>(FindPlayerPed());
                weaponType = weaponPed->m_Weapons[weaponPed->m_nActiveWeaponSlot].m_eWeaponType;
                if (weaponType == WEAPON_BINOCULARS || hud->m_nBinocularsMode != 0) {
                    hud->m_nHudFadeTimer = 5;
                    spriteIndex = SPRITE_BINOCULARS;
                    if (gpMenuPrefs == 0) {
                        MenuPrefs_Initialise();
                    }
                    xOffset = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 180.75f : 241.0f;
                    yOffset = 102.0f;
                }
            }
        }

        f32 left = 240.0f - xOffset;
        f32 top = 136.0f - yOffset;
        f32 right = 240.0f + xOffset;
        f32 bottom = 136.0f + yOffset;
        void* sprite = &hud->m_Sprites[spriteIndex];

        CRect_Init(&rect, left, top, 240.0f, 136.0f);
        SetRGBA(&color, 0xFF, 0xFF, 0xFF, 0xFF);
        MultiplayerFn_003dff80(sprite, &rect, &color, 0.01f, 0.01f, 1.0f, 0.0f,
                     0.01f, 1.0f, 1.0f, 1.0f);

        CRect_Init(&rect, 240.0f, top, right, 136.0f);
        SetRGBA(&color, 0xFF, 0xFF, 0xFF, 0xFF);
        MultiplayerFn_003dff80(sprite, &rect, &color, 0.99f, 0.0f, 0.01f, 0.01f,
                     0.99f, 1.0f, 0.01f, 1.0f);

        CRect_Init(&rect, left, 136.0f, 240.0f, bottom);
        SetRGBA(&color, 0xFF, 0xFF, 0xFF, 0xFF);
        MultiplayerFn_003dff80(sprite, &rect, &color, 0.01f, 0.99f, 1.0f, 0.99f,
                     0.01f, 0.01f, 1.0f, 0.01f);

        CRect_Init(&rect, 240.0f, 136.0f, right, bottom);
        SetRGBA(&color, 0xFF, 0xFF, 0xFF, 0xFF);
        MultiplayerFn_003dff80(sprite, &rect, &color, 0.99f, 0.99f, 0.01f, 0.99f,
                     0.99f, 0.01f, 0.01f, 0.01f);

        if (gRadar == NULL) {
            CRadar_Alloc();
        }
        MultiplayerFn_00119918(reinterpret_cast<u8*>(gRadar), 130.0f);

        CPed* dotPed = reinterpret_cast<CPed*>(FindPlayerPed());
        if (dotPed->m_Weapons[dotPed->m_nActiveWeaponSlot].m_eWeaponType == WEAPON_LASERSCOPE) {
            CVector dotPos;
            dotPos.x = 256.0f;
            dotPos.y = 160.0f;
            dotPos.z = 90.0f;
            f32 dotSize = 3.0f;

            CPed* activePed = reinterpret_cast<CPed*>(FindPlayerPed());
            MultiplayerFn_002ca5a8(&activePed->m_Weapons[activePed->m_nActiveWeaponSlot],
                         &dotPos, &dotSize);

            RwRenderStateSet(4, 0);
            RwRenderStateSet(10, 1);
            RwRenderStateSet(6, 0);
            RwRenderStateSet(9, 2);
            RwRenderStateSet(1, reinterpret_cast<s32>(gMultiplayer_004883F4->raster));

            u8 intensity = static_cast<u8>(static_cast<s32>(50.0f / (dotSize - 1.99f)));
            s32 red = 0xF5 - static_cast<s32>(static_cast<f32>(intensity) * 1.5f);
            u32 rnd = GetRandomNumber();
            s64 randVal = MultiplayerFn_00443bc8(rnd, (0xFF - intensity) - red);
            red += static_cast<s32>((randVal << 1) >> 32);
            red &= 0xFF;

            if (dotPos.x < 150.0f || dotPos.x > 350.0f) {
                dotPos.x = 256.0f;
                dotPos.y = 160.0f;
                dotPos.z = 90.0f;
                dotSize = 8.0f;
            }
            dotPos.x = 320.0f;
            dotPos.y = 224.0f;
            dotPos.z = 90.0f;

            if (gpMenuPrefs == 0) {
                MenuPrefs_Initialise();
            }
            if (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) {
                dotSize *= 0.75f;
            }

            CSprite_RenderBufferedOneXLUSprite(dotPos.x, dotPos.y, dotPos.z, dotSize, dotSize, 1.0f,
                         0xFF, 0, 0, static_cast<u8>(red), 0xFF);
            RwRenderStateSet(10, 0);
        } else {
            CPed* binocularPed = reinterpret_cast<CPed*>(FindPlayerPed());
            if (binocularPed->m_Weapons[binocularPed->m_nActiveWeaponSlot].m_eWeaponType == WEAPON_BINOCULARS ||
                hud->m_nBinocularsMode != 0) {
                CRect_Init(&rect, 140.0f, 27.0f, 340.0f, 29.0f);
                SetRGBA(&color, 0, 0xDC, 0, 100);
                CSprite2d_DrawRect(&rect, &color, 1);

                for (s32 i = 0; i < 0x29; i += 5) {
                    f32 x = static_cast<f32>(140 + (i / 5) * 25);
                    if (((i / 5) % 2) == 1) {
                        CRect_Init(&rect, x, 23.0f, x + 1.0f, 33.0f);
                        SetRGBA(&color, 0, 0xDC, 0, 100);
                        CSprite2d_DrawRect(&rect, &color, 1);
                    } else {
                        CRect_Init(&rect, x, 18.0f, x + 1.0f, 38.0f);
                        SetRGBA(&color, 0, 0xDC, 0, 100);
                        CSprite2d_DrawRect(&rect, &color, 1);
                    }
                }

                f32 heading = CGeneral_GetAngleBetweenPoints(0.0f, 0.0f,
                                           -TheCamera.m_matrix.up.x,
                                           -TheCamera.m_matrix.up.y) + 180.0f;
                for (s32 angle = 0; angle < 360; angle += 45) {
                    f32 rel = heading - static_cast<f32>(angle);
                    if (315.0f <= rel) {
                        rel -= 360.0f;
                    }
                    if (-20.0f < rel && rel < 20.0f) {
                        rel = rel * 5.0f + 240.0f;
                        CRect_Init(&rect, rel - 2.0f, 18.0f, rel + 2.0f, 38.0f);
                        SetRGBA(&color, 0, 0xDC, 0, 0x96);
                        CSprite2d_DrawRect(&rect, &color, 1);
                        if (160.0f < heading && heading < 200.0f) {
                            if (gRadar == NULL) {
                                CRadar_Alloc();
                            }
                            MultiplayerFn_00116cd8(reinterpret_cast<u8*>(gRadar), rel, 16.0f, 3, 0x96, 0, 0xFF, 0);
                        }
                        break;
                    }
                }
            }
        }
    }

    if (drawRocketSight) {
        CSprite_RenderBufferedOneXLUSprite(320.0f, 224.0f, 1.0f, 40.0f, 40.0f, 1.0f,
                     rocketRed, rocketGreen, rocketRed, 0xFF, 0xFF);
        RwRenderStateSet(10, 0);
        RwRenderStateSet(6, 1);
    } else if (drawCrosshair) {
        SetRGBA(&crosshairColor, 0xFF, 0xFF, 0xFF, 0xFF);
        MultiplayerFn_003dff80(drawSprite, &rect, &crosshairColor, 0.0f, 0.0f, 1.0f, 0.0f,
                     0.0f, 1.0f, 1.0f, 1.0f);
    }

    RwRenderStateSet(8, 5);
    RwRenderStateSet(9, 6);
    RwRenderStateSet(6, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00323018);
#endif
#ifdef NON_MATCHING
void DrawHudVignetteOverlay(CHud* hud) __asm__("FUN_00323fe8");
void DrawHudVignetteOverlay(CHud* hud) {
    CRGBA color;
    SetRGBA(&color, 0xFF, 0xFF, 0xFF, 0xC8);

    f32 a = gMultiplayer_00481CE4 * 0.33333334f;
    f32 b = gMultiplayer_00481CE0 * 0.33333334f;
    f32 right = 0.99f - a;
    f32 bottom = 1.0f - b;
    f32 left = 0.99f - b;
    f32 top = 1.0f - a;

    void* sprite = &hud->m_Sprites[70];
    CRect rect;

    CRect_Init(&rect, 0.0f, 136.0f, 240.0f, 0.0f);
    MultiplayerFn_003dff80(sprite, &rect, &color, 0.01f, right, bottom, right, 0.01f, 0.01f, bottom, 0.01f);

    CRect_Init(&rect, 240.0f, 136.0f, 480.0f, 0.0f);
    MultiplayerFn_003dff80(sprite, &rect, &color, left, right, 0.01f, right, left, 0.01f, 0.01f, 0.01f);

    CRect_Init(&rect, 0.0f, 272.0f, 240.0f, 136.0f);
    MultiplayerFn_003dff80(sprite, &rect, &color, 0.01f, 0.01f, bottom, 0.0f, 0.01f, top, bottom, top);

    CRect_Init(&rect, 240.0f, 272.0f, 480.0f, 136.0f);
    MultiplayerFn_003dff80(sprite, &rect, &color, left, 0.0f, 0.01f, 0.01f, left, top, 0.01f, top);

    a = 0.05f - a;
    b = 0.05f - b;
    right = 0.99f - a;
    bottom = 1.0f - b;
    left = 0.99f - b;
    top = 1.0f - a;

    CRect_Init(&rect, 0.0f, 136.0f, 240.0f, 0.0f);
    MultiplayerFn_003dff80(sprite, &rect, &color, 0.01f, right, bottom, right, 0.01f, 0.01f, bottom, 0.01f);

    CRect_Init(&rect, 240.0f, 136.0f, 480.0f, 0.0f);
    MultiplayerFn_003dff80(sprite, &rect, &color, left, right, 0.01f, right, left, 0.01f, 0.01f, 0.01f);

    CRect_Init(&rect, 0.0f, 272.0f, 240.0f, 136.0f);
    MultiplayerFn_003dff80(sprite, &rect, &color, 0.01f, 0.01f, bottom, 0.0f, 0.01f, top, bottom, top);

    CRect_Init(&rect, 240.0f, 272.0f, 480.0f, 136.0f);
    MultiplayerFn_003dff80(sprite, &rect, &color, left, 0.0f, 0.01f, 0.01f, left, top, 0.01f, top);
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00323fe8);
#endif
INCLUDE_ASM("asm/nonmatchings/multiplayer", func_00324380);

#ifdef NON_MATCHING
// Create a mission vehicle at a position/heading and return its script entity wrapper.
void* CreateMissionVehicle(s32 modelIndex, const CVector* pos, f32 heading) __asm__("FUN_00324388");
void* CreateMissionVehicle(s32 modelIndex, const CVector* pos, f32 heading) {
    CStreaming_Update3c7c58();
    CStreaming_RequestModel(modelIndex, 0x16, NULL);
    CStreaming_LoadAllRequestedModels(0);

    CVehicle* vehicle = NULL;
    if (CModelInfo::IsPlaneModel(modelIndex)) {
        CBike* bike = CBike_Construct(CVehicle_NewFromPool(0x6C0), modelIndex, 2);
        bike->BikeFlags64() |= 0x200000000ULL;
        vehicle = bike;
    } else if (CModelInfo::IsBmxModel(modelIndex)) {
        CBmx* bike = CBmx_Construct(CVehicle_NewFromPool(0x6F0), modelIndex, 2);
        bike->BikeFlags64() |= 0x200000000ULL;
        vehicle = bike;
    } else if (CModelInfo::IsHeliModel(modelIndex)) {
        vehicle = CHeli_Create(CVehicle_NewFromPool(0x860), modelIndex, 2);
    } else if (CModelInfo::IsTrainModel(modelIndex)) {
        CEmpireAircraft* aircraft = CEmpireAircraft_Create(CVehicle_NewFromPool(0x8C0), modelIndex, 2);
        aircraft->m_nFlags820Low = 0;
        vehicle = aircraft;
    } else if (CModelInfo::IsBikeModel(modelIndex)) {
        vehicle = CPlane_Create(CVehicle_NewFromPool(0x8B0), modelIndex, 2);
    } else if (CModelInfo::IsBoatModel(modelIndex)) {
        vehicle = CBoat_Create(CVehicle_NewFromPool(0x4A0), modelIndex, 2);
    } else if (CModelInfo::IsCarModel(modelIndex)) {
        vehicle = CAutomobile_Construct(CVehicle_NewFromPool(0x820), modelIndex, 2, 1);
    }

    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;
    if (z <= -100.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    z += vehicle->GetDistanceFromCentreOfMassToBaseOfModel();
    vehicle->SetPosn(x, y, z);
    vehicle->SetHeading(heading * 0.017453294f);

    vehicle->m_nFlags = (vehicle->m_nFlags & ~0x1F0ULL) | 0x30ULL;
    vehicle->m_nFlags260 |= 0x80000000000ULL;
    CCarCtrl_JoinCarWithRoadSystem(vehicle);

    vehicle->AutoPilot.m_aPathNodeInfo[0].m_nLane = 0;
    vehicle->AutoPilot.m_fMaxTrafficSpeed = 9.0f;
    vehicle->AutoPilot.m_nCruiseSpeed = 9;
    vehicle->AutoPilot.m_nCarMission = 0;
    vehicle->AutoPilot.m_nTempAction = 0;
    vehicle->AutoPilot.m_nDrivingStyle = 0;
    vehicle->AutoPilot.m_nextPathNode.m_nLane = 0;
    vehicle->AutoPilot.m_aPathNodeInfo[2].m_nLane = 0;
    vehicle->AutoPilot.m_aPathNodeInfo[1].m_nLane = 0;
    vehicle->m_nFlags260 &= 0xFFFFEFFFFFFFFFFFULL;

    CVector zonePos;
    zonePos.x = x;
    zonePos.y = y;
    zonePos.z = z;
    vehicle->m_nZoneLevel = static_cast<s8>(CTheZones_GetLevelFromPosition(TheZones, &zonePos));
    vehicle->m_nFlags260 |= 0x400000000000000ULL;
    vehicle->m_nCreatedBy = 1;
    CWorld_Add(vehicle);

    if (CModelInfo::IsCarModel(modelIndex)) {
        return ScriptCarEntity_Create(AllocMemory(0x1D8), vehicle);
    }
    if (CModelInfo::IsPlaneModel(modelIndex)) {
        return ScriptPlaneEntity_Create(AllocMemory(0x120), vehicle);
    }
    if (CModelInfo::IsBmxModel(modelIndex)) {
        return ScriptBmxEntity_Create(AllocMemory(0x108), vehicle);
    }
    if (CModelInfo::IsHeliModel(modelIndex)) {
        return ScriptHeliEntity_Create(AllocMemory(0x1A8), vehicle);
    }
    if (CModelInfo::IsTrainModel(modelIndex)) {
        return ScriptTrainEntity_Create(AllocMemory(0x1A8), vehicle);
    }
    if (CModelInfo::IsBikeModel(modelIndex)) {
        return ScriptBikeEntity_Create(AllocMemory(0x1A8), vehicle);
    }
    if (CModelInfo::IsBoatModel(modelIndex)) {
        return ScriptBoatEntity_Create(AllocMemory(0xD0), vehicle);
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00324388);
#endif

#ifdef NON_MATCHING
void InitMultiplayerLists(s32 enabled, s32 flags) {
    if (flags == 0xFFFF && enabled != 0) {
        gMultiplayer_006EDF2A = 0;
        gMultiplayer_006EDF3C = 0;
        gMultiplayer_006EDF3C = (u32*)StlPoolAlloc(0x18);
        gMultiplayer_006EDF40 = 0;
        gMultiplayer_006EDF44 = 0;
        gMultiplayer_006EDF3C[0] = 0;
        gMultiplayer_006EDF3C[1] = 0;
        gMultiplayer_006EDF3C[2] = (u32)gMultiplayer_006EDF3C;
        gMultiplayer_006EDF3C[3] = (u32)gMultiplayer_006EDF3C;
        MultiplayerFn_0047ae48(gMultiplayer_006EDF48);
        gMultiplayer_006EDF88 = 0;
        gMultiplayer_006EDF88 = (u32*)StlPoolAlloc(0x18);
        gMultiplayer_006EDF8C = 0;
        gMultiplayer_006EDF90 = 0;
        gMultiplayer_006EDF88[0] = 0;
        gMultiplayer_006EDF88[1] = 0;
        gMultiplayer_006EDF88[2] = (u32)gMultiplayer_006EDF88;
        gMultiplayer_006EDF88[3] = (u32)gMultiplayer_006EDF88;
        MultiplayerFn_003590a8(gMultiplayer_006EDF94);
        MultiplayerFn_002283a8(gMultiplayer_006EDFBC);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00324840);
#endif

void MultiplayerFn_00324910(void) {
    InitMultiplayerLists(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/multiplayer", func_00324930);

#ifdef NON_MATCHING
void* RegisterVtableEntry(void* entry, const char* typeName, void* vtable, s32 size) {
    u32 nameHash = MultiplayerFn_003a3038(typeName);
    VtableRegistryEntry* regEntry = (VtableRegistryEntry*)entry;
    regEntry->m_pVtableEnd = (u32)vtable;
    regEntry->m_nSize = (u32)size;
    regEntry->m_nHash = nameHash;
    gMultiplayer_006EE048[gMultiplayer_00488660++] = (u32*)regEntry;

    regEntry->m_pVtableEnd = regEntry->m_pVtableEnd + regEntry->m_nSize - 4;
    u32 trimCount = 0;
    while (*(s32*)regEntry->m_pVtableEnd == 0) {
        trimCount++;
        regEntry->m_nSize -= 4;
        regEntry->m_pVtableEnd -= 4;
        if (trimCount > 2) {
            break;
        }
    }
    return entry;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00324950);
#endif

#ifdef NON_MATCHING
void RegisterRelocatableChunk(u32 chunkPtr) __asm__("FUN_00324a18");
void RegisterRelocatableChunk(u32 chunkPtr) {
    gMultiplayer_006EE0C8[gMultiplayer_00488664++] = chunkPtr;
}
#else
void RegisterRelocatableChunk(u32 param_1) {
    gMultiplayer_006EE0C8[gMultiplayer_00488664++] = param_1;
}
#endif

INCLUDE_ASM("asm/nonmatchings/multiplayer", func_00324A40);

#ifdef NON_MATCHING
s32 RelocateAndInitResourceChunk(void* context, s32 headerAddr, s32 initAfterReloc) __asm__("FUN_00324a50");
s32 RelocateAndInitResourceChunk(void* context, s32 headerAddr, s32 initAfterReloc) {
    RelocateResourceChunkDefault(context, headerAddr);
    if (initAfterReloc != 0) {
        FlushResourceChunkCache(context, (const RelocChunkHeader*)headerAddr);
    }
    return headerAddr + 0x20;
}
#else
s32 RelocateAndInitResourceChunk(void* param_1, s32 param_2, s32 param_3) {
    RelocateResourceChunkDefault(param_1, param_2);
    if (param_3 != 0) {
        FlushResourceChunkCache(param_1, (void*)param_2);
    }
    return param_2 + 0x20;
}
#endif

#ifdef NON_MATCHING
void RelocateResourceChunkDefault(void* context, s32 headerAddr) {
    RelocateResourceChunk(context, headerAddr, headerAddr + 0x20);
}
#else
void RelocateResourceChunkDefault(void* param_1, s32 param_2) {
    RelocateResourceChunk(param_1, param_2, param_2 + 0x20);
}
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
void RelocateResourceChunk(void* context, s32 headerAddr, s32 baseAddr) {
    (void)context;
    const RelocChunkHeader* header = (const RelocChunkHeader*)headerAddr;
    u8* chunkBase = (u8*)(baseAddr - 0x20);

    s32* ptrRelocs = (s32*)(chunkBase + header->m_nPtrRelocOffset);
    s32* ptrRelocsEnd = ptrRelocs + header->m_nPtrRelocCount;
    for (; ptrRelocs != ptrRelocsEnd; ptrRelocs++) {
        s32 offset = *ptrRelocs;
        s32* target = (s32*)(chunkBase + offset);
        *target = (s32)chunkBase + *target;
    }

    u32* vtableRelocs = (u32*)(chunkBase + header->m_nVtableRelocOffset);
    u32* vtableRelocsEnd = vtableRelocs + header->m_nVtableRelocCount;
    for (; vtableRelocs != vtableRelocsEnd; vtableRelocs++) {
        s32* target = (s32*)*vtableRelocs;
        VtableRegistryEntry** regPtr = (VtableRegistryEntry**)gMultiplayer_006EE048;
        while ((s32)(*regPtr)->m_nHash != *target) {
            regPtr++;
        }
        *target = *(s32*)(*regPtr)->m_pVtableEnd;
    }

    u32* funcRelocs = vtableRelocsEnd;
    u32* funcRelocsEnd = funcRelocs + header->m_nFuncRelocCount;
    for (; funcRelocs != funcRelocsEnd; funcRelocs++) {
        s32* target = (s32*)*funcRelocs;
        *target = gMultiplayer_006EE0C8[*target];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00324ac0);
#endif

#ifdef NON_MATCHING
void FlushResourceChunkCache(void* context, const RelocChunkHeader* header) {
    (void)context;
    void* cacheCtx = GetMainHeap();
    MultiplayerFn_002bca70(cacheCtx, (void*)header, header->m_nSize, 0);
}
#else
void FlushResourceChunkCache(void* param_1, void* param_2) {
    void* uVar1 = GetMainHeap();
    MultiplayerFn_002bca70(uVar1, param_2, *(u32*)((u8*)param_2 + 0xC), 0);
}
#endif

#ifdef NON_MATCHING
void ResetMultiplayerState(s32 enabled, s32 flags) {
    if (flags == 0xFFFF && enabled != 0) {
        gMultiplayer_006EE040 = 0;
    }
}
#else
void ResetMultiplayerState(s32 param_1, s32 param_2) {
    if (param_2 == 0xFFFF && param_1 != 0) {
        gMultiplayer_006EE040 = 0;
    }
}
#endif

void MultiplayerFn_00324c58(void) {
#ifdef NON_MATCHING
    ResetMultiplayerState(1, 0xFFFF);
#else
    ResetMultiplayerState(1, 0xFFFF);
#endif
}

#ifdef NON_MATCHING
void InitMultiplayerModelInfo(s32 enabled, s32 flags) {
    if (flags == 0xFFFF && enabled != 0) {
        CXtraCompsModelInfo* modelInfo = (CXtraCompsModelInfo*)gMultiplayer_006EE1C8;
        MultiplayerFn_001ce8e0(modelInfo, 2);
        modelInfo->field_2C = -1;
        modelInfo->m_vtable = &gMultiplayer_00490CA8;
        RegisterVtableEntry(gMultiplayer_006EE208, gMultiplayer_004B7690, modelInfo, 0x28);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00324c78);
#endif

void MultiplayerFn_00324ce8(void) {
    InitMultiplayerModelInfo(1, 0xFFFF);
}

#ifdef NON_MATCHING
CPed* ConstructCopPed(CPed* ped, s32 copType, s32 modifier) {
    MultiplayerFn_001ed840(ped, 6);
    ped->m_nUnk928 = copType;
    ped->m_vtable = &gMultiplayer_00490CE0;

    s32 secondaryWeapon;
    s32 defaultWeapon;
    switch (copType) {
        case 0:
            defaultWeapon = 8;
            goto init_default_ped;
        case 1:
            MultiplayerFn_001eeca0(ped, 10);
            MultiplayerFn_001ffe68(ped, 0x1B, 1000);
            secondaryWeapon = 0x1B;
            goto init_secondary_weapon;
        case 2:
        case 3:
            MultiplayerFn_001eeca0(ped, 9);
            MultiplayerFn_001ffe68(ped, 0x19, 1000);
            CPed_SetCurrentWeapon(ped, 0x19);
            ped->m_nWeaponSkill = 800;
            ped->m_fArmour = 50.0f;
            ped->m_nWeaponAccuracy = 0x55;
            break;
        case 4:
            MultiplayerFn_001eeca0(ped, 0x0B);
            MultiplayerFn_001ffe68(ped, 0x1B, 1000);
            CPed_SetCurrentWeapon(ped, 0x1B);
            ped->m_nWeaponSkill = 800;
            ped->m_fArmour = 100.0f;
            ped->m_nWeaponAccuracy = 100;
            break;
        case 5:
            if (modifier < 0 || modifier > 3) {
                MultiplayerFn_001eeca0(ped, 0x76);
            } else {
                MultiplayerFn_001eeca0(ped, 0x75);
            }
            MultiplayerFn_001ffe68(ped, 0x19, 1000);
            secondaryWeapon = 0x19;
        init_secondary_weapon:
            CPed_SetCurrentWeapon(ped, secondaryWeapon);
            ped->m_nWeaponSkill = 0x4B0;
            ped->m_fArmour = 100.0f;
            ped->m_nWeaponAccuracy = 0x5F;
            break;
        case 6:
            defaultWeapon = 0x77;
        init_default_ped:
            MultiplayerFn_001eeca0(ped, defaultWeapon);
            CPed_GiveWeapon(ped, 4, 1000, 1);
            MultiplayerFn_001ffe68(ped, 0x13, 1000);
            ped->m_nWeaponSkill = 2000;
            ped->m_nWeaponAccuracy = 0x4B;
            ped->m_nActiveWeaponSlot = 0;
            ped->m_fArmour = 0.0f;
            break;
        default:
            break;
    }

    ped->m_nUnk908 = 0;
    ped->m_nUnk90C = 0;
    ped->m_attackTimer = 0;
    ped->m_nUnk914 = 0;
    ped->m_nCopsState = 0;
    ped->m_nUnk91C = 0;
    ped->m_nWantedLevel = 0;
    ped->m_nUnk900 = 0;
    ped->m_nUnk92C = 0;
    ped->m_nUnk930 = 0;
    ped->m_nMinWantedLevel = 0;
    ped->m_nUnk938 = 0;
    ped->m_nUnk93C = 0;
    ped->m_nUnk944 = 0;
    ped->m_nUnk910 = 1;
    ped->m_nUnk948 = 0xFF;

    void* mem = AllocMemory(0x240);
    ped->m_nUnk940 = MultiplayerFn_0039cf10(mem);
    MultiplayerFn_001fa3d8(ped, 0);
    return ped;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00324d08);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CCopPed::~CCopPed)
void CCopPed_Destroy(CPed* ped, u32 flags) __asm__("FUN_00324f50");
void CCopPed_Destroy(CPed* ped, u32 flags) {
    ped->m_vtable = &gMultiplayer_00490CE0;
    CCopPed_ClearPursuit(ped);
    MultiplayerFn_0039d2c8(ped->m_nUnk940);
    if (ped->m_nUnk940 != 0) {
        MultiplayerFn_0039cf48(ped->m_nUnk940, 3);
    }
    MultiplayerFn_001ee918(ped, 0);
    if ((flags & 1) != 0) {
        MultiplayerFn_001eec70(ped);
    }
}
#else
void CCopPed_Destroy(void* param_1, u32 param_2) {
    s32 iVar1 = (s32)param_1;
    *(void**)(iVar1 + 0x5C) = &gMultiplayer_00490CE0;
    MultiplayerFn_003271e8(param_1);
    MultiplayerFn_0039d2c8(*(s32*)(iVar1 + 0x940));
    if (*(s32*)(iVar1 + 0x940) != 0) {
        MultiplayerFn_0039cf48(*(s32*)(iVar1 + 0x940), 3);
    }
    MultiplayerFn_001ee918(param_1, 0);
    if ((param_2 & 1) != 0) {
        MultiplayerFn_001eec70(param_1);
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CCopPed::ProcessControl)
void CCopPed_ProcessControl(CPed* ped) __asm__("FUN_00324fc8");
void CCopPed_ProcessControl(CPed* ped) {
    enum {
        AREA_MALL = 4,
        OBJECTIVE_NONE = 0,
        OBJECTIVE_KILL_CHAR_ON_FOOT = 8,
        PED_IDLE = 0x01,
        PED_SEEK_POS = 0x06,
        PED_SEEK_ENTITY = 0x07,
        PED_ATTACK = 0x10,
        PED_AIM_GUN = 0x16,
        PED_ARREST_PLAYER = 0x36,
        PED_DRIVING = 0x37,
        PED_DIE = 0x39,
        PED_DEAD = 0x3A,
        PED_CARJACK = 0x3B,
        PED_ENTER_CAR = 0x3D,
        PED_ARRESTED = 0x41,
        PEDTYPE_COP = 6,
        MISSION_NONE = 0,
        MISSION_CRUISE = 1,
        MISSION_VEHICLE = 2,
        DRIVINGSTYLE_STOP_FOR_CARS = 0,
        SOUND_PED_COP_TARGETING = 0x80,
        SOUND_PED_COP_MANYCOPSAROUND = 0x81,
        SOUND_PED_COP_ALONE = 0x83,
        SOUND_PED_COP_LITTLECOPSAROUND = 0x86,
        SOUND_PED_PLAYER_FARFROMCOPS = 0x87,
    };

    if (ped->m_nCopType == COP_HELI_SWAT) {
        CCopPed_ProcessHeliSwat(ped);
    }
    MultiplayerFn_001f4bf0(ped);

    if (ped->m_bThrowsSpikeTrap != 0) {
        if (CGame_currArea == AREA_MALL) {
            return;
        }
        CCopPed_ProcessStinger(ped);
        return;
    }

    CStinger* stinger = ped->m_pStinger;
    if (stinger != NULL && stinger->m_bIsDeployed != 0 &&
        stinger->m_nSpikeState == STINGERSTATE_DEPLOYED && CGame_currArea != AREA_MALL) {
        stinger->Process();
    }

    if (ped->bWasPostponed) {
        return;
    }

    s32 pedState = ped->m_nPedState;
    if (pedState == PED_DEAD) {
        MultiplayerFn_003271e8(ped);
        ped->m_objective = OBJECTIVE_NONE;
        return;
    }
    if (pedState == PED_DIE) {
        return;
    }
    if (pedState == PED_ARREST_PLAYER) {
        CCopPed_ArrestPlayer(ped);
        return;
    }

    MultiplayerFn_002ce018(ped->GetWeapon(), ped->m_audioEntityId, 0);
    if (CVectorSqrt(ped->m_fTargetMoveSpeedX * ped->m_fTargetMoveSpeedX +
                    ped->m_fTargetMoveSpeedY * ped->m_fTargetMoveSpeedY) > 0.0f) {
        MultiplayerFn_00206ce8(ped);
    }

    CPlayerInfo* players = reinterpret_cast<CPlayerInfo*>(gPlayers);
    CPlaceable* playerOrHisVeh;
    if (FindPlayerVehicle() == 0) {
        playerOrHisVeh = players[PlayerInFocus].m_pPed;
    } else {
        playerOrHisVeh = reinterpret_cast<CPlaceable*>(FindPlayerVehicle());
    }
    f32 dx = playerOrHisVeh->m_matrix.pos.x - ped->m_matrix.pos.x;
    f32 dy = playerOrHisVeh->m_matrix.pos.y - ped->m_matrix.pos.y;
    f32 dz = playerOrHisVeh->m_matrix.pos.z - ped->m_matrix.pos.z;
    ped->m_fDistanceToTarget = CVectorSqrt(dx * dx + dy * dy + dz * dz);

    CPed* playerPed = players[PlayerInFocus].m_pPed;
    if (playerPed->m_nPedState == PED_ARRESTED || playerPed->DyingOrDead()) {
        if (ped->m_fDistanceToTarget < 5.0f) {
            CCopPed_SetArrestPlayer(ped, playerPed);
            return;
        }
        if (IsPedInControl(ped) != 0) {
            CPedHostInfo* hostInfo = ped->GetPedHostInfo();
            s32 animGroupId = hostInfo->GetAnimGroupId();
            CPedAnimGroupInfo* animGroupTable =
                *reinterpret_cast<CPedAnimGroupInfo**>(gMultiplayer_00481960 + 8);
            if (((animGroupTable[animGroupId].m_nFlags >> 34) & 1) == 0) {
                ped->GetPedHostInfo()->SetPartner(ped, NULL, 1);
                CPed_ResetPedState(ped);
            }
        }
    }

    CPed* player = reinterpret_cast<CPed*>(FindPlayerPed());
    if (ped->m_bIsInPursuit != 0) {
        if (player->m_nPedState != PED_ARRESTED && !player->DyingOrDead()) {
            if (player->m_nCurrentCops == 1) {
                CPed_Say(ped, SOUND_PED_COP_ALONE);
            } else {
                s32 numCopsNear = 0;
                for (u32 i = 0; i < static_cast<u32>(player->m_nNumNearPeds); i++) {
                    CPed* nearPed = player->m_apNearPeds[i];
                    if (nearPed->m_nPedType == PEDTYPE_COP && nearPed->m_nPedState != PED_DEAD) {
                        numCopsNear++;
                    }
                }
                if (numCopsNear < 4) {
                    CPed_Say(ped, SOUND_PED_COP_LITTLECOPSAROUND);
                    if (IsPedInVehicle(player) == 0) {
                        f32 distX = player->m_matrix.pos.x - ped->m_matrix.pos.x;
                        f32 distY = player->m_matrix.pos.y - ped->m_matrix.pos.y;
                        f32 distZ = player->m_matrix.pos.z - ped->m_matrix.pos.z;
                        if (distX * distX + distY * distY + distZ * distZ < 400.0f) {
                            CPed_Say(player, SOUND_PED_PLAYER_FARFROMCOPS);
                            if (player->m_nPedState != PED_ATTACK &&
                                player->m_nPedState != PED_AIM_GUN) {
                                CPed_SetLookFlag(player, ped, 0, 0, 0);
                                CPed_SetLookTimer(player, 1000);
                            }
                        }
                    }
                } else {
                    if ((GetRandomNumber() & 0xF) == 1) {
                        CPed_Say(ped, SOUND_PED_COP_MANYCOPSAROUND);
                    }
                }
            }
        }
    }

    if (IsPedInControl(ped) != 0) {
        s32 copType = ped->m_nCopType;
        if (copType >= COP_STREET &&
            (copType < COP_HELI_SWAT || (copType >= COP_ARMY && copType < 7))) {
            CCopPed_CopAI(ped);
        }
    } else if (IsPedInVehicle(ped) != 0 &&
               ped->m_pMyVehicle != NULL &&
               reinterpret_cast<CPed*>(ped->m_pMyVehicle->m_pDriver) == ped &&
               ped->m_pMyVehicle->AutoPilot.m_nCarMission == MISSION_NONE &&
               MultiplayerFn_00212dd0(ped) != 0 &&
               ped->m_pMyVehicle->m_nVehicleCreatedBy != MISSION_VEHICLE) {
        CCarCtrl_JoinCarWithRoadSystem(ped->m_pMyVehicle);
        ped->m_pMyVehicle->AutoPilot.m_nCarMission = MISSION_CRUISE;
        ped->m_pMyVehicle->AutoPilot.m_nDrivingStyle = DRIVINGSTYLE_STOP_FOR_CARS;
        ped->m_pMyVehicle->AutoPilot.m_nCruiseSpeed = 17;
    }

    if (IsPedInControl(ped) != 0 || ped->m_nPedState == PED_DRIVING) {
        MultiplayerFn_00326e18(reinterpret_cast<s32>(ped));
    }

    s32 state = ped->m_nPedState;
    if (state == PED_SEEK_ENTITY) {
        if (CPed_GetSeekTarget(ped) == NULL) {
            CPed_RestorePreviousState(ped);
        } else {
            MultiplayerFn_00218af8(ped);
            SetPedMoveSpeedRatio(1.0f, ped);
            if (MultiplayerFn_00204c40(ped) != 0) {
                if (ped->m_objective == OBJECTIVE_KILL_CHAR_ON_FOOT &&
                    ped->m_fDistanceToTarget < 2.5f &&
                    FindPlayerPed() != 0 &&
                    (reinterpret_cast<CPed*>(FindPlayerPed())->m_nPedState == PED_ARRESTED ||
                     (ped->m_fDistanceToTarget < 1.3f &&
                      (reinterpret_cast<CPed*>(FindPlayerPed())->m_nPedState == PED_ENTER_CAR ||
                       reinterpret_cast<CPed*>(FindPlayerPed())->m_nPedState == PED_CARJACK)))) {
                    CCopPed_SetArrestPlayer(ped, reinterpret_cast<CPed*>(FindPlayerPed()));
                } else {
                    CPed_RestorePreviousState(ped);
                }
            }
        }
    } else if (state == PED_SEEK_POS) {
        if (reinterpret_cast<CPed*>(FindPlayerPed())->m_nPedState == PED_ARRESTED) {
            CPed_ResetPedState(ped);
            CPed_SetLookFlag(ped, players[PlayerInFocus].m_pPed, 0, 0, 0);
            CPed_SetLookTimer(ped, 1000);
            CPed_RestorePreviousObjective(ped);
        } else {
            if (reinterpret_cast<CPed*>(FindPlayerPed())->m_pMyVehicle != NULL &&
                reinterpret_cast<CPed*>(FindPlayerPed())->m_pMyVehicle->m_nUnk232 == 0) {
                SetPedMoveSpeedRatio(1.3f, ped);
            }
            if (!ped->bDuckAndCover && MultiplayerFn_00204c40(ped) != 0) {
                if (FindPlayerVehicle() == 0 &&
                    FindPlayerPed() != 0 &&
                    (reinterpret_cast<CPed*>(FindPlayerPed())->m_nPedState == PED_ENTER_CAR ||
                     reinterpret_cast<CPed*>(FindPlayerPed())->m_nPedState == PED_CARJACK)) {
                    CCopPed_SetArrestPlayer(ped, players[PlayerInFocus].m_pPed);
                } else {
                    CVectorPad seekPos1;
                    CVectorPad seekPos2;
                    CPed_GetSeekPosition(&seekPos1, ped);
                    bool nearZ = false;
                    if (seekPos1.z < ped->m_matrix.pos.z + 1.5f) {
                        CPed_GetSeekPosition(&seekPos2, ped);
                        if (ped->m_matrix.pos.z - 0.3f < seekPos2.z) {
                            nearZ = true;
                        }
                    }
                    if (nearZ) {
                        if (FindPlayerVehicle() != 0) {
                            if (MultiplayerFn_003e99d0(reinterpret_cast<CVehicle*>(FindPlayerVehicle())) != 0 &&
                                reinterpret_cast<CVehicle*>(FindPlayerVehicle())->m_nUnk232 == 0 &&
                                reinterpret_cast<CVehicle*>(FindPlayerVehicle())->m_nUnk354 != 3) {
                                MultiplayerFn_00300368(ped, reinterpret_cast<CVehicle*>(FindPlayerVehicle()));
                            }
                        }
                    } else {
                        SetMoveState(ped, CPed::PEDMOVE_STILL);
                    }
                }
            }
        }
    } else if (state == PED_IDLE || state == PED_ATTACK) {
        if (ped->m_objective == OBJECTIVE_KILL_CHAR_ON_FOOT &&
            FindPlayerPed() != 0 &&
            (reinterpret_cast<CPed*>(FindPlayerPed())->m_nPedState == PED_ENTER_CAR ||
             reinterpret_cast<CPed*>(FindPlayerPed())->m_nPedState == PED_CARJACK)) {
            if (ped->m_fDistanceToTarget < 1.3f) {
                CCopPed_SetArrestPlayer(ped, reinterpret_cast<CPed*>(FindPlayerPed()));
            }
        }
    }

    if (ped->m_pPointGunAt != NULL) {
        CPed_Say(ped, SOUND_PED_COP_TARGETING);
    }

    if (ped->m_bStopAndShootDisabledZone != 0) {
        bool dontShoot = false;
        if (!ped->GetIsOnScreen()) {
            dontShoot = true;
            ped->CEntity::FlagToDestroyWhenNextProcessed();
        } else if (((static_cast<u32>(ped->m_nRandomSeed) + m_FrameCounter) & 0x1F) == 17) {
            s32 foundBuilding = 0;
            CVectorPad lookPos;
            lookPos.x = ped->m_matrix.pos.x;
            lookPos.y = ped->m_matrix.pos.y;
            lookPos.z = ped->m_matrix.pos.z + 0.7f;
            u8 foundCol[64];
            u8* camPos = MultiplayerFn_00377460(&TheCamera);
            CWorld_ProcessLineOfSight(camPos, &lookPos, foundCol, &foundBuilding, 1, 0, 0, 0);
            if (foundBuilding != 0) {
                dontShoot = true;
                ped->CEntity::FlagToDestroyWhenNextProcessed();
            }
        }
        if (!dontShoot) {
            ped->bStopAndShoot = true;
            ped->bKindaStayInSamePlace = true;
            ped->bIsPointingGunAt = true;
            MultiplayerFn_001d0970(ped, ped->m_pedInObjective);
        }
    }

    if (ped->m_nStuckCounter < 2 || ped->m_objective != OBJECTIVE_KILL_CHAR_ON_FOOT) {
        if (ms_fTimeStep * 0.01f <= ped->m_fDistanceTravelled) {
            ped->m_nStuckCounter = 0;
        }
    } else {
        CVectorPad centre;
        centre.x = ped->m_matrix.pos.x;
        centre.y = ped->m_matrix.pos.y;
        centre.z = ped->m_matrix.pos.z + 0.65f;
        if (CWorld_TestSphereAgainstWorld(0.35f, &centre, ped, 1, 0, 0, 0, 0, 0) == 0) {
            ped->m_nStuckCounter = 0;
            if (CWeapon_IsTypeMelee(ped->GetWeapon()) != 0) {
                for (s32 i = 3; i < 7; i++) {
                    if (ped->m_Weapons[i].m_eWeaponType != 0) {
                        CPed_SetWeaponSlot(ped);
                        break;
                    }
                }
                SetMoveState(ped, CPed::PEDMOVE_STILL);
                ped->bStopAndShoot = true;
            }
        } else {
            ped->m_nStuckCounter = 0;
            ped->m_bStopAndShootDisabledZone = 1;
            MultiplayerFn_003271e8(ped);
            MultiplayerFn_003bb4e0(ped, OBJECTIVE_NONE);
            if (IsPedInVehicle(ped) == 0) {
                s64 rnd = MultiplayerFn_00443bc8(GetRandomNumber(), 8);
                CPed_SetWanderPath(ped, static_cast<s8>((rnd << 1) >> 32));
            } else {
                if (reinterpret_cast<CPed*>(ped->m_pMyVehicle->m_pDriver) == ped) {
                    SetPedState(ped, PED_DRIVING);
                }
                CCarCtrl_JoinCarWithRoadSystem(ped->m_pMyVehicle);
                ped->m_pMyVehicle->AutoPilot.m_nCarMission = MISSION_CRUISE;
                ped->m_pMyVehicle->AutoPilot.m_nDrivingStyle = DRIVINGSTYLE_STOP_FOR_CARS;
                ped->m_pMyVehicle->AutoPilot.m_nCruiseSpeed = 17;
            }
            ped->m_nStopAndShootTimer = m_snTimeInMilliseconds + 30000;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00324fc8);
#endif
INCLUDE_ASM("asm/nonmatchings/multiplayer", func_00325CD4);
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CCopPed::CopAI)
void CCopPed_CopAI(CPed* ped) __asm__("FUN_00325cd8");
void CCopPed_CopAI(CPed* ped) {
    enum {
        CHAR_CREATED_RANDOM = 1,
        PEDTYPE_COP = 6,
        PEDTYPE_CRIMINAL = 0x12,
        PED_WANDER_PATH = 5,
        PED_FLEE_ENTITY = 9,
        PED_ATTACK = 0x10,
        PED_FIGHT = 0x11,
        PED_AIM_GUN = 0x16,
        PED_ARREST_PLAYER = 0x36,
        OBJECTIVE_NONE = 0,
        OBJECTIVE_WAIT_ON_FOOT_FOR_COP = 2,
        OBJECTIVE_KILL_CHAR_ON_FOOT = 8,
        OBJECTIVE_KILL_CHAR_ANY_MEANS = 9,
        OBJECTIVE_FLEE_CHAR_ON_FOOT_TILL_SAFE = 10,
        OBJECTIVE_HASSLE_CHAR = 0x0E,
        OBJECTIVE_ENTER_CAR_AS_PASSENGER = 0x11,
        OBJECTIVE_ENTER_CAR_AS_DRIVER = 0x12,
        WEAPONTYPE_UNARMED = 0,
        WEAPONTYPE_NIGHTSTICK = 4,
        WEAPONTYPE_COLT45 = 0x13,
        WEAPONFLAG_CROUCH_FIRE = 0x20000,
        WANTED_IGNORED_MASK = 0x30000,
        SOUND_PED_PULLOUTWEAPON = 0x70,
        SOUND_PED_COP_ASK_FOR_ID = 0x85,
        PEDMOVE_STILL = 1,
    };

    CPlayerInfo* players = reinterpret_cast<CPlayerInfo*>(gPlayers);
    CPed* localPlayer = players[PlayerInFocus].m_pPed;
    s32 wantedLevel = localPlayer->m_nWantedLevel;
    CPhysical* targetEntity = (FindPlayerVehicle() == 0) ? static_cast<CPhysical*>(localPlayer)
                                                    : reinterpret_cast<CPhysical*>(FindPlayerVehicle());

    if ((localPlayer->m_nWantedFlags & WANTED_IGNORED_MASK) != 0) {
        if (ped->m_nPedState == PED_ARREST_PLAYER) {
            return;
        }
    } else {

    bool checkZoneClear = false;
    if (MultiplayerFn_0040d420() == 0) {
        checkZoneClear = true;
    } else if (ped->m_bIsInPursuit == 0) {
        checkZoneClear = true;
    } else if (ped->m_bIsDisabledCop != 0) {
        checkZoneClear = true;
    } else if (ped->bHitSomethingLastFrame) {
        ped->m_bZoneDisabled = 1;
        ped->m_bIsDisabledCop = 1;
        ped->bKindaStayInSamePlace = true;
        ped->bIsRunning = false;
        ped->bNotAllowedToDuck = false;
        ped->bCrouchWhenShooting = false;
        CPed_ResetPedState(ped);
        CPed_ClearObjective(ped);
        MultiplayerFn_003271e8(ped);
        ped->m_prevObjective = OBJECTIVE_NONE;
        CPed_SetLastPedState(ped, 0);
        MultiplayerFn_00203a98(ped, 0);
        if (ped->m_fDistanceToTarget > 15.0f) {
            ped->m_bStopAndShootDisabledZone = 1;
        }
    }

    if (checkZoneClear && ped->m_bZoneDisabled != 0 && MultiplayerFn_0040d420() == 0) {
        ped->m_bZoneDisabled = 0;
        ped->m_bIsDisabledCop = 0;
        ped->m_bStopAndShootDisabledZone = 0;
        ped->bKindaStayInSamePlace = false;
        ped->bCrouchWhenShooting = false;
        ped->bDuckAndCover = false;
        MultiplayerFn_003271e8(ped);
    }

    if (wantedLevel < 1) {
        if (ped->m_bIsDisabledCop != 0 && ped->m_bZoneDisabled == 0) {
            if (ped->m_bIsInPursuit != 0 && ped->m_nPedState != PED_AIM_GUN) {
                MultiplayerFn_003271e8(ped);
            }
            bool wasDucking = ped->bIsDucking;
            ped->m_bIsDisabledCop = 0;
            ped->bKindaStayInSamePlace = false;
            ped->bNotAllowedToDuck = false;
            ped->bCrouchWhenShooting = false;
            ped->bDuckAndCover = false;
            if (wasDucking) {
                CPed_ClearDuck(ped, 0);
            }
            if (ped->m_pMyVehicle != NULL) {
                SetPedObjective(ped, OBJECTIVE_ENTER_CAR_AS_DRIVER);
            }
            return;
        }

        if (ped->m_nPedState == PED_AIM_GUN) {
            return;
        }
        if (ped->m_bIsInPursuit != 0) {
            MultiplayerFn_003271e8(ped);
        }
        if (IsPedInControl(ped) == 0) {
            return;
        }

        if (ped->m_pMyVehicle != NULL && IsPedInVehicle(ped) == 0) {
            if (CVehicle_IsLawEnforcementVehicle(ped->m_pMyVehicle) == 0) {
                CPed_ClearObjective(ped);
                CPed_SetMyVehicle(ped, NULL);
                u32 rnd = GetRandomNumber();
                CPed_SetWanderPath(ped, static_cast<s8>(rnd & 7));
                return;
            }
            CPed* driver = reinterpret_cast<CPed*>(ped->m_pMyVehicle->m_pDriver);
            if (driver != NULL) {
                if (driver->m_nPedType != PEDTYPE_COP) {
                    if (IsPedPlayer(driver) != 0) {
                        CPed_SetWantedLevelNoDrop(FindPlayerPed(), 1);
                    }
                    return;
                }
                if (ped->m_objective != OBJECTIVE_ENTER_CAR_AS_PASSENGER) {
                    SetPedObjective(ped, OBJECTIVE_ENTER_CAR_AS_PASSENGER);
                }
                return;
            }
            if (ped->m_objective != OBJECTIVE_ENTER_CAR_AS_DRIVER) {
                SetPedObjective(ped, OBJECTIVE_ENTER_CAR_AS_DRIVER);
            }
            return;
        }

        if (ped->m_objective == OBJECTIVE_KILL_CHAR_ON_FOOT ||
            ped->m_objective == OBJECTIVE_HASSLE_CHAR) {
            return;
        }
        if (ped->CharCreatedBy != CHAR_CREATED_RANDOM) {
            return;
        }

        for (s32 i = 0; i < static_cast<s32>(ped->m_nNumNearPeds); i++) {
            CPed* nearPed = ped->m_apNearPeds[i];
            if (nearPed->CharCreatedBy != CHAR_CREATED_RANDOM) {
                continue;
            }

            bool isCriminalOrGang = (nearPed->m_nPedType == PEDTYPE_CRIMINAL) ||
                                    CPed_IsGangMember(nearPed) != 0;
            if (isCriminalOrGang && IsPedInControl(nearPed) != 0) {
                if ((CPedType_ms_apPedType[PEDTYPE_COP][2] & CPedType_ms_apPedType[nearPed->m_nPedType][0]) == 0) {
                    bool anotherCopChasesHim = false;
                    if (nearPed->m_nPedState == PED_FLEE_ENTITY &&
                        MultiplayerFn_00218a48(nearPed) != NULL) {
                        CPed* fleeFrom = MultiplayerFn_00218a48(nearPed);
                        if (fleeFrom->IsPed() && MultiplayerFn_00218a48(nearPed)->m_nPedType == PEDTYPE_COP) {
                            anotherCopChasesHim = true;
                        }
                    }
                    if (!anotherCopChasesHim) {
                        SetPedObjective(ped, OBJECTIVE_KILL_CHAR_ON_FOOT, nearPed);
                        SetPedObjective(nearPed, OBJECTIVE_FLEE_CHAR_ON_FOOT_TILL_SAFE, ped);
                        nearPed->bBeingChasedByPolice = true;
                        return;
                    }
                    continue;
                }
            }

            if (nearPed->m_nPedType == PEDTYPE_COP ||
                IsPedPlayer(nearPed) != 0 ||
                IsPedInControl(nearPed) == 0 ||
                ped->m_nHassleTimer >= static_cast<u32>(m_snTimeInMilliseconds)) {
                continue;
            }
            if (nearPed->m_objective != OBJECTIVE_NONE ||
                nearPed->m_nPedState != PED_WANDER_PATH ||
                nearPed->m_pSeekTarget != NULL ||
                nearPed->m_lookTimer >= static_cast<u32>(m_snTimeInMilliseconds)) {
                continue;
            }

            f32 dx = ped->m_matrix.pos.x - nearPed->m_matrix.pos.x;
            f32 dy = ped->m_matrix.pos.y - nearPed->m_matrix.pos.y;
            f32 dz = ped->m_matrix.pos.z - nearPed->m_matrix.pos.z;
            if (dx * dx + dy * dy + dz * dz < 25.0f &&
                CWorld_GetIsLineOfSightClear(&ped->m_matrix.pos, &nearPed->m_matrix.pos, 1, 0, 0, 0, 0, 0) != 0) {
                CPed_Say(ped, SOUND_PED_COP_ASK_FOR_ID);
                SetPedObjective(ped, OBJECTIVE_HASSLE_CHAR, nearPed);
                SetPedObjective(nearPed, OBJECTIVE_WAIT_ON_FOOT_FOR_COP, ped);
                ped->m_nHassleTimer = m_snTimeInMilliseconds + 100000;
                return;
            }
        }
        return;
    }

    if (ped->m_bIsDisabledCop != 0) {
        CCopPed_SelectWeapon(ped);
        CWeaponInfo* weaponInfo = GetWeaponInfoForType(ped->m_Weapons[ped->m_nActiveWeaponSlot].m_eWeaponType);
        f32 weaponRange = weaponInfo->m_fRange;
        CPed_SetLookFlag(ped, static_cast<CPed*>(targetEntity), 1, 0, 0);
        MultiplayerFn_00203e30(ped);
        if (ped->bIsDucking) {
            if (!ped->bCrouchWhenShooting ||
                WeaponInfoHasFlag(weaponInfo, WEAPONFLAG_CROUCH_FIRE) == 0) {
                return;
            }
        }

        if (ped->m_attackTimer < static_cast<u32>(m_snTimeInMilliseconds)) {
            if (ped->m_fDistanceToTarget < weaponRange) {
                CVectorPad gunPos = weaponInfo->m_vecFireOffset;
                RpHAnimHierarchy* hierarchy = reinterpret_cast<RpHAnimHierarchy*>(GetAnimHierarchyFromSkinClump(ped->m_pRwObject));
                s32 boneIdx = RpHAnimIDGetIndex(hierarchy, ped->m_pBoneNodeInfo->m_nBoneId);
                u8* matrices = RpHAnimHierarchyGetMatrixArray(hierarchy);
                TransformPoints4f(&gunPos, &gunPos, 1, matrices + boneIdx * 0x40);

                u8 foundCol[64];
                s32 foundEnt = 0;
                s32 hit = CWorld_ProcessLineOfSight(&gunPos, &targetEntity->m_matrix.pos, foundCol,
                                       &foundEnt, 0, 1, 0, 0);
                if (hit == 0 || (foundEnt != 0 && foundEnt == reinterpret_cast<s32>(targetEntity))) {
                    ped->SetWeaponLockOnTarget(targetEntity);
                    MultiplayerFn_001d0970(ped, static_cast<CPed*>(targetEntity));
                    s64 rnd = MultiplayerFn_00443bc8(GetRandomNumber(), 500);
                    MultiplayerFn_00203ba0(ped, static_cast<s32>((rnd << 1) >> 32) + 500);
                }
                s64 rnd = MultiplayerFn_00443bc8(GetRandomNumber(), 100);
                MultiplayerFn_00203a98(ped, static_cast<s32>((rnd << 1) >> 32) + 200);
            }
            SetMoveState(ped, PEDMOVE_STILL);
            return;
        }

        if (ped->m_nPedState == PED_ATTACK || ped->m_nPedState == PED_FIGHT) {
            return;
        }
        if (ped->m_bZoneDisabled != 0) {
            return;
        }

        CVectorPad targetDiff = targetEntity->m_matrix.pos - ped->m_matrix.pos;
        if (ped->m_fDistanceToTarget > 50.0f) {
            if (ped->bIsDucking) {
                CPed_ClearDuck(ped, 0);
            }
            if (targetEntity->m_vecFrictionMoveSpeed.x * targetDiff.x +
                targetEntity->m_vecFrictionMoveSpeed.y * targetDiff.y +
                targetEntity->m_vecFrictionMoveSpeed.z * targetDiff.z <= 0.0f) {
                return;
            }
            ped->m_bIsDisabledCop = 0;
            ped->bKindaStayInSamePlace = false;
            ped->bDuckAndCover = false;
            MultiplayerFn_00326fd8(ped, 0);
            SetPedObjective(ped, OBJECTIVE_KILL_CHAR_ANY_MEANS, FindPlayerPed());
            return;
        }

        bool stayOrReposition = (ped->m_fDistanceToTarget >= 5.0f);
        if (!stayOrReposition && FindPlayerVehicle() != 0) {
            CVehicle* playerVeh = reinterpret_cast<CVehicle*>(FindPlayerVehicle());
            if (playerVeh->m_vecFrictionMoveSpeed.MagnitudeSqr() >= 2.5e-05f) {
                stayOrReposition = true;
            }
        }
        if (!stayOrReposition) {
            ped->m_bIsDisabledCop = 0;
            ped->bKindaStayInSamePlace = false;
            ped->bCrouchWhenShooting = false;
            ped->bDuckAndCover = false;
            return;
        }

        CPhysical* roadblockVeh = ped->m_pRoadblockVeh;
        f32 dotProd;
        if (roadblockVeh == NULL) {
            dotProd = -1.0f;
        } else {
            dotProd = (ped->m_matrix.pos.x - roadblockVeh->m_matrix.pos.x) *
                          (targetEntity->m_matrix.pos.x - roadblockVeh->m_matrix.pos.x) +
                      (ped->m_matrix.pos.y - roadblockVeh->m_matrix.pos.y) *
                          (targetEntity->m_matrix.pos.y - roadblockVeh->m_matrix.pos.y);
        }
        if (dotProd >= 0.0f) {
            ped->bIsPointingGunAt = true;
            return;
        }
        if (ped->bIsDucking) {
            CPed_ClearDuck(ped, 0);
        }
        ped->m_bIsDisabledCop = 0;
        ped->bKindaStayInSamePlace = false;
        ped->bNotAllowedToDuck = false;
        ped->bCrouchWhenShooting = false;
        ped->bDuckAndCover = false;
        MultiplayerFn_00326fd8(ped, 0);
        return;
    }

    if (ped->m_bIsInPursuit == 0 &&
        CWeapon_IsTypeMelee(&ped->m_Weapons[ped->m_nActiveWeaponSlot]) == 0 &&
        FindPlayerVehicle() != 0) {
        CWeaponInfo* weaponInfo =
            GetWeaponInfoForType(ped->m_Weapons[ped->m_nActiveWeaponSlot].m_eWeaponType);
        if (ped->m_fDistanceToTarget < weaponInfo->m_fRange) {
            CVehicle* playerVeh = reinterpret_cast<CVehicle*>(FindPlayerVehicle());
            f32 vx = playerVeh->m_vecFrictionMoveSpeed.x;
            f32 vy = playerVeh->m_vecFrictionMoveSpeed.y;
            if (CVectorSqrt(vx * vx + vy * vy) > 0.1f) {
                playerVeh = reinterpret_cast<CVehicle*>(FindPlayerVehicle());
                f32 dx = ped->m_matrix.pos.x - playerVeh->m_matrix.pos.x;
                f32 dy = ped->m_matrix.pos.y - playerVeh->m_matrix.pos.y;
                f32 lenSq = dx * dx + dy * dy;
                f32 dirX = 1.0f;
                f32 dirY = dy;
                if (lenSq > 0.0f) {
                    f32 inv = 1.0f / CVectorSqrt(lenSq);
                    dirX = dx * inv;
                    dirY = dy * inv;
                }

                f32 speedSq = vx * vx + vy * vy;
                if (speedSq > 0.0f) {
                    f32 inv = 1.0f / CVectorSqrt(speedSq);
                    vx *= inv;
                    vy *= inv;
                } else {
                    vx = 1.0f;
                }

                if (dirX * vx + dirY * vy > 0.8f) {
                    CPed_SetLookFlag(ped, static_cast<CPed*>(targetEntity), 1, 0, 0);
                    SetMoveState(ped, PEDMOVE_STILL);
                    if (MultiplayerFn_00203e30(ped) != 0) {
                        MultiplayerFn_001d0970(ped, reinterpret_cast<CPed*>(FindPlayerVehicle()));
                        s64 rnd = MultiplayerFn_00443bc8(GetRandomNumber(), 500);
                        MultiplayerFn_00203ba0(ped, static_cast<s32>((rnd << 1) >> 32) + 500);
                        rnd = MultiplayerFn_00443bc8(GetRandomNumber(), 100);
                        MultiplayerFn_00203a98(ped, static_cast<s32>((rnd << 1) >> 32) + 200);
                    }
                } else if (ped->m_nPedState == PED_ATTACK) {
                    CPed_RestorePreviousState(ped);
                }
            }
        }
    }

    u32 currentCops = localPlayer->m_nCurrentCops;
    u32 maxCops = localPlayer->m_nMaxCops;
    bool isPursuing = ped->m_bIsInPursuit != 0;
    if (!isPursuing || currentCops > maxCops) {
        CPed* farthestCop = NULL;
        u32 slotCount = (currentCops < maxCops) ? maxCops : currentCops;
        f32 pedDist = ped->m_fDistanceToTarget;
        f32 farthestDist = pedDist;
        for (u32 i = 0; i < slotCount; i++) {
            CPed* cop = localPlayer->m_apCops[i];
            if (cop != NULL && cop->m_fDistanceToTarget > farthestDist) {
                farthestDist = cop->m_fDistanceToTarget;
                farthestCop = cop;
            }
        }

        if (isPursuing) {
            if (farthestCop != NULL && currentCops > maxCops) {
                if (farthestCop == ped && pedDist > 10.0f) {
                    MultiplayerFn_003271e8(farthestCop);
                } else if (farthestDist > 10.0f) {
                    MultiplayerFn_003271e8(farthestCop);
                }
            }
        } else {
            if (currentCops < maxCops) {
                MultiplayerFn_00326fd8(ped, 1);
            } else if (pedDist <= 10.0f || (farthestCop != NULL && pedDist < farthestDist)) {
                if (farthestCop != NULL && farthestDist > 10.0f) {
                    MultiplayerFn_003271e8(farthestCop);
                }
                MultiplayerFn_00326fd8(ped, 1);
            }
        }
    } else {
        MultiplayerFn_00326fd8(ped, 0);
    }

    if (ped->m_bIsInPursuit == 0) {
        return;
    }

    s32 weaponType = ped->m_Weapons[ped->m_nActiveWeaponSlot].m_eWeaponType;
    if (wantedLevel > 1 && weaponType == WEAPONTYPE_UNARMED) {
        CPed_SetCurrentWeapon(ped, WEAPONTYPE_COLT45);
    } else if (wantedLevel == 1 && weaponType == WEAPONTYPE_UNARMED) {
        CPed* local = reinterpret_cast<CPed*>(FindPlayerPed());
        if (local->m_pCurrentPhysSurface == NULL) {
            s32 slot = CPed_GetWeaponSlot(ped, WEAPONTYPE_NIGHTSTICK);
            if (slot < 0) {
                CPed_SetCurrentWeapon(ped, WEAPONTYPE_UNARMED);
            } else {
                CPed_SetCurrentWeapon(ped, WEAPONTYPE_NIGHTSTICK);
            }
        }
    }

    if (ped->m_bBeatingSuspect != 0 && weaponType == WEAPONTYPE_NIGHTSTICK) {
        CPed_Say(ped, SOUND_PED_PULLOUTWEAPON);
    }

    if (FindPlayerVehicle() == 0) {
        return;
    }
    if (ped->m_bBeatingSuspect != 0) {
        localPlayer->m_nCopsBeatingSuspect--;
        ped->m_bBeatingSuspect = 0;
    }
    CVectorPad* speed = FindPlayerSpeed();
    if (ped->m_fDistanceToTarget * CVectorSqrt(speed->x * speed->x +
                                                speed->y * speed->y +
                                                speed->z * speed->z) <= 4.0f) {
        return;
    }
    }
    MultiplayerFn_003271e8(ped);
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00325cd8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CCopPed::ScanForCrimes)
void MultiplayerFn_00326e18(s32) __asm__("FUN_00326e18");
void CCopPed_ScanForCrimes(CPed* ped) __asm__("FUN_00326e18");
void CCopPed_ScanForCrimes(CPed* ped) {
    CPlayerInfo* player = &reinterpret_cast<CPlayerInfo*>(gPlayers)[PlayerInFocus];
    CVehicle* playerVeh = reinterpret_cast<CVehicle*>(FindPlayerVehicle());
    if (playerVeh != NULL) {
        if (playerVeh->m_nVehicleCreatedBy == 0) {
            bool isStolenActiveVeh = false;
            if (playerVeh->m_nAlarmState != 0 && playerVeh->m_nAlarmState != 0xFFFF) {
                isStolenActiveVeh = (((playerVeh->m_nFlags << 0x1C) >> 0x20) & 0x1F) != STATUS_WRECKED;
            }
            if (isStolenActiveVeh) {
                f32 dx = playerVeh->m_matrix.pos.x - ped->m_matrix.pos.x;
                f32 dy = playerVeh->m_matrix.pos.y - ped->m_matrix.pos.y;
                f32 dz = playerVeh->m_matrix.pos.z - ped->m_matrix.pos.z;
                if (dx * dx + dy * dy + dz * dz < 400.0f) {
                    CPed_SetWantedLevelNoDrop(reinterpret_cast<s32>(player), 1);
                }
            }
        }
    }

    CPed* playerPed = reinterpret_cast<CPed*>(FindPlayerPed());
    if (ped->m_nUnk908 == 0 &&
        (ped->m_objective == 0x12 || ped->m_objective == 0x11) &&
        playerPed->m_nWantedLevel == 0 &&
        playerPed->m_pMyVehicle != NULL &&
        playerPed->m_pMyVehicle->m_bIsLawEnforcer) {
        CPed_SetWantedLevelNoDrop(reinterpret_cast<s32>(player), 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00326e18);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CCopPed::SetPursuit)
void MultiplayerFn_00326fd8(void*, s32) __asm__("FUN_00326fd8");
void CCopPed_SetPursuit(CPed* ped, s32 force) __asm__("FUN_00326fd8");
void CCopPed_SetPursuit(CPed* ped, s32 force) {
    CPlayerInfo* player = &reinterpret_cast<CPlayerInfo*>(gPlayers)[PlayerInFocus];
    CPed* playerPed = player->m_pPed;

    if (ped->m_nUnk93C > m_snTimeInMilliseconds) {
        return;
    }
    if (ped->m_nUnk908 != 0) {
        return;
    }
    if (IsPedInControl(ped) == 0) {
        return;
    }
    if (playerPed->m_nCurrentCops >= playerPed->m_nMaxCops && force == 0) {
        return;
    }

    CPedHostInfo* info = ped->GetPedHostInfo();
    s32 infoIdx = info->GetAnimGroupId();
    CPedAnimGroupInfo* animGroupTable =
        *reinterpret_cast<CPedAnimGroupInfo**>(gMultiplayer_00481960 + 8);
    if (((animGroupTable[infoIdx].m_nFlags >> 34) & 1) != 0) {
        return;
    }

    if (playerPed->m_nMaxCops != 0) {
        if (playerPed->m_apUnkC30[0] == NULL) {
            ped->m_nUnk908 = 1;
            playerPed->m_nCurrentCops++;
            playerPed->m_apUnkC30[0] = ped;
        } else {
            for (s32 i = 1; i < static_cast<s32>(playerPed->m_nMaxCops); i++) {
                if (playerPed->m_apUnkC30[i] == NULL) {
                    ped->m_nUnk908 = 1;
                    playerPed->m_nCurrentCops++;
                    playerPed->m_apUnkC30[i] = ped;
                    break;
                }
            }
        }
    }

    if (ped->m_nUnk908 != 0) {
        CPedHostInfo* info2 = ped->GetPedHostInfo();
        info2->SetPartner(ped, 0, 1);
        CPed_ClearObjective(ped);
        ped->m_prevObjective = 0;
        SetPedObjective(ped, 8, player->m_pPed);
        CPed_SetObjectiveTimer(ped, 0);
        ped->m_nCopsState = 0;
        ped->m_nPedFlags0 |= 0x80000004000ULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00326fd8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CCopPed::ClearPursuit)
void MultiplayerFn_003271e8(void*) __asm__("FUN_003271e8");
void CCopPed_ClearPursuit(CPed* ped) __asm__("FUN_003271e8");
void CCopPed_ClearPursuit(CPed* ped) {
    CPlayerInfo* player = &reinterpret_cast<CPlayerInfo*>(gPlayers)[PlayerInFocus];
    CPed* playerPed = player->m_pPed;
    if (playerPed == NULL) {
        return;
    }

    s32 count = playerPed->m_nMaxCops;
    if (playerPed->m_nCurrentCops > count) {
        count = playerPed->m_nCurrentCops;
    }

    if (ped->m_nUnk908 != 1) {
        return;
    }
    ped->m_nUnk908 = 0;

    bool found = false;
    s32 removedIdx = 0;
    s32 lastIdx = 0;
    for (s32 i = 0; i < count; i++) {
        CPed* cop = playerPed->m_apUnkC30[i];
        if (found || cop != ped) {
            if (cop != NULL) {
                lastIdx = i;
            }
        } else {
            playerPed->m_apUnkC30[i] = NULL;
            removedIdx = i;
            found = true;
            playerPed->m_nCurrentCops--;
            lastIdx = removedIdx;
        }
    }

    if (found && removedIdx < lastIdx) {
        CPed* temp = playerPed->m_apUnkC30[lastIdx];
        playerPed->m_apUnkC30[removedIdx] = temp;
        playerPed->m_apUnkC30[lastIdx] = NULL;
    }

    ped->m_objective = 0;
    ped->m_prevObjective = 0;
    CPed_SetLastPedState(ped, 0);
    ped->m_nCopsState = 0;
    ped->m_nUnk91C = 0;
    ped->m_nWantedLevel = 0;
    ped->m_nPedFlags0 &= 0xFFFFF5FFFFFFBFFFULL;
    CPed_ClearObjective(ped);

    if (IsPedInControl(ped) != 0) {
        CVehicle* veh = ped->m_pMyVehicle;
        if (veh != NULL) {
            if (playerPed->m_nWantedLevel == 0) {
                SetPedObjective(ped, 0x12);
                return;
            }

            f32 dx = veh->m_matrix.pos.x - ped->m_matrix.pos.x;
            f32 dy = veh->m_matrix.pos.y - ped->m_matrix.pos.y;
            f32 dz = veh->m_matrix.pos.z - ped->m_matrix.pos.z;
            if (dx * dx + dy * dy + dz * dz < 25.0f) {
                CPed_SetLastPedState(ped, 1);
                MultiplayerFn_00204038(2.5f, ped, veh);
                return;
            }
        }

        CPed_SetLastPedState(ped, 5);
        CPed* leader = reinterpret_cast<CPed*>(FindPlayerPed());
        f32 pos[2];
        pos[0] = leader->m_matrix.pos.x;
        pos[1] = leader->m_matrix.pos.y;
        CPed_SetFleePos(ped, pos, 10000);
        ped->m_nPedFlags0 |= 0x40000000ULL;
        ClearNextPathNode(ped);
        SetMoveState(ped, 2);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_003271e8);
#endif
#ifdef NON_MATCHING
void CCopPed_SetArrestPlayer(CPed* ped, CPed* target) __asm__("FUN_00327478");
void CCopPed_SetArrestPlayer(CPed* ped, CPed* target) {
    if (IsPedInControl(ped) == 0) {
        return;
    }
    if (target == NULL) {
        return;
    }

    CPedHostInfo* hostInfo = ped->GetPedHostInfo();
    s32 animGroupId = hostInfo->GetAnimGroupId();
    CPedAnimGroupInfo* animGroupTable =
        *reinterpret_cast<CPedAnimGroupInfo**>(gMultiplayer_00481960 + 8);
    if (((animGroupTable[animGroupId].m_nFlags >> 34) & 1) != 0) {
        return;
    }

    CPed_Say(target, 0x6C);
    bool hadVehicle = false;
    CPed_Say(ped, 0x6D);

    s32 state = target->m_nPedState;
    bool attachEntity = true;
    if (state == 0x3D || state == 0x3B) {
        if (ped->m_nPedStateTimer < m_snTimeInMilliseconds) {
            return;
        }
        target->m_nPedFlags0 |= 0x4000000000000000ULL;
    } else if (state == 0x11) {
        CPed_SetLastPedState(target, 1);
        MarkAnimNodeDirtyFlags(target->m_nUnkCEC + 4);
        SetPedState(target, 0x41);
    } else if (state != 0x39 && state != 0x3A && state != 0x41) {
        if (state == 0x37) {
            CPed_SetLastPedState(target, 0);
        } else {
            CPed_SetLastPedState(target, state);
        }
        hadVehicle = IsPedInVehicle(target) != 0;
        SetPedState(target, 0x41);

        CPed* leader = reinterpret_cast<CPed*>(FindPlayerPed());
        leader->m_nPlayerFlagsCC8 &= 0xFFFFEFFFFFFFFFFFULL;
        target->m_apUnkC30[12] = ped;
        if (ped != NULL) {
            CEntity_RegisterReference(ped, &target->m_apUnkC30[12]);
        }
        attachEntity = false;
    } else {
        attachEntity = false;
    }

    if (attachEntity) {
        CPed* leader = reinterpret_cast<CPed*>(FindPlayerPed());
        leader->m_nPlayerFlagsCC8 &= 0xFFFFEFFFFFFFFFFFULL;
        target->m_apUnkC30[12] = ped;
        if (ped != NULL) {
            CEntity_RegisterReference(ped, &target->m_apUnkC30[12]);
        }
    }

    CPedHostInfo* hostInfo2 = ped->GetPedHostInfo();
    hostInfo2->SetPartner(ped, NULL, 1);

    SetPedState(ped, 0x36);
    MultiplayerFn_003bb4e0(ped, 0);
    ped->m_prevObjective = 0;
    ped->m_nPedFlags0 &= ~8ULL;
    CPed_SetTaskTargetEntity(ped, target);
    CPed_SetCurrentWeapon(ped, 0x13);

    if (hadVehicle) {
        CVehicle* veh = target->m_pMyVehicle;
        if (veh != NULL) {
            veh->m_nUnk232 = 0;
            veh->m_nGettingInDoorFlags = 0;
            CVehicle_SetHandbrake(veh, 1);
            veh->m_nFlags = (veh->m_nFlags & ~0x1F0ULL) | 0xD0ULL;
        }
    }

    s32 slot = ped->m_nActiveWeaponSlot;
    if (ped->m_Weapons[slot].m_eWeaponType == 0) {
        CPed_SetCurrentWeapon(ped, 0x13);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00327478);
#endif

#ifdef NON_MATCHING
struct CAnimBlendAssocStub {
    u8 m_pad00[0x24];
    f32 m_fBlendDelta; // 0x24
};

void CCopPed_ArrestPlayer(CPed* ped) __asm__("FUN_00327740");
void CCopPed_ArrestPlayer(CPed* ped) {
    CPed_SetVehicleAnim(ped, 0);

    CPed* target = CPed_GetSeekTarget(ped);
    if (target == NULL) {
        MultiplayerFn_003271e8(ped);
        return;
    }

    if (MultiplayerFn_001fdae0(target) != 0) {
        SetPedState(target, 0x41);
    }

    if (IsPedInVehicle(target) != 0 &&
        ped->m_pMyVehicle != NULL &&
        target->m_pMyVehicle == ped->m_pMyVehicle) {
        MultiplayerFn_002fe7e0(ped, 2);
    }

    s32 targetState = target->m_nPedState;
    if (targetState != 0x41 &&
        targetState != 0x39 &&
        targetState != 0x3A &&
        targetState != 0x3D &&
        targetState != 0x3B) {
        MultiplayerFn_003271e8(ped);
        return;
    }

    void* clump = ped->m_pRwObject;
    CAnimBlendAssocStub* anim = (CAnimBlendAssocStub*)CPed_GetAnimAssociation(ped, clump, 0x97);
    if (anim == NULL || anim->m_fBlendDelta < 0.0f) {
        CPed_BlendAnimation(4.0f, ped, clump, 0, 0x97);
    }

    CPed* objectivePed = CPed_GetSeekTarget(ped);
    CVectorPad bonePos;
    objectivePed->m_pedIK.GetComponentPosition(bonePos, 1);

    f32 angle = CVectorAtan2(ped->m_matrix.pos.x - bonePos.x,
                             bonePos.y - ped->m_matrix.pos.y);
    f32 oldX = ped->m_matrix.pos.x;
    f32 oldY = ped->m_matrix.pos.y;
    f32 oldZ = ped->m_matrix.pos.z;

    ped->m_fRotationDest = angle;
    ped->m_fRotationCur = angle;

    f32 c0_1 = GameCos(0.0f);
    f32 s0_1 = GameSin(0.0f);
    f32 c0_2 = GameCos(0.0f);
    f32 s0_2 = GameSin(0.0f);
    f32 cA = GameCos(angle);
    f32 sA = GameSin(angle);

    ped->m_matrix.right.x = cA * c0_2 - sA * s0_1 * s0_2;
    ped->m_matrix.right.y = sA * c0_2 + cA * s0_1 * s0_2;
    ped->m_matrix.right.z = -c0_1 * s0_2;
    ped->m_matrix.up.x = -sA * c0_1;
    ped->m_matrix.up.y = cA * c0_1;
    ped->m_matrix.up.z = s0_1;
    ped->m_matrix.at.x = cA * s0_2 + sA * s0_1 * c0_2;
    ped->m_matrix.at.y = sA * s0_2 - cA * s0_1 * c0_2;
    ped->m_matrix.at.z = c0_1 * c0_2;
    ped->m_matrix.pos.x = oldX;
    ped->m_matrix.pos.y = oldY;
    ped->m_matrix.pos.z = oldZ;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00327740);
#endif
#ifdef NON_MATCHING
void CCopPed_ProcessHeliSwat(CPed* ped) __asm__("FUN_003279c8");
void CCopPed_ProcessHeliSwat(CPed* ped) {
    CVectorPad groundPos = ped->m_matrix.pos;
    SetPedState(ped, 0x29);
    MultiplayerFn_00406ef8(&groundPos, 0);

    if (ped->m_matrix.pos.z - 2.0f < groundPos.z || ped->m_nUnk930 == 0) {
        ped->m_nFlags = (ped->m_nFlags & ~0x200ULL) | 0x200ULL;
        CVectorPad zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        zero.pad = 0.0f;
        SetFrictionMoveSpeed(ped, &zero);
        SetPedState(ped, 1);
        ped->m_nUnk928 = 2;
        MultiplayerFn_00202c68(ped);
        ped->m_nPedFlags |= 1ULL;
        return;
    }

    ped->m_fUnk924 += ms_fTimeStep * 0.003f;

    CVectorPad velocity;
    velocity.x = ped->m_vecFrictionMoveSpeed.x;
    velocity.y = ped->m_vecFrictionMoveSpeed.y;
    velocity.z = -0.03f;
    velocity.pad = ped->m_vecFrictionMoveSpeed.pad;
    SetFrictionMoveSpeed(ped, &velocity);

    f32 slope = (f32)(s32)((ped->m_nFlags >> 54) & 0x1F) * 0.003f - 0.05f;
    ped->m_vecMoveSpeed.x = 0.0f;
    ped->m_vecMoveSpeed.y = 0.0f;
    ped->m_vecMoveSpeed.z = slope;
    ped->m_vecMoveSpeed.pad = 0.0f;

    typedef void (*PedUpdateFn)(CPed*);
    ((PedUpdateFn)((void**)ped->m_vtable)[0x68 / 4])(ped);

    f32 rx = ped->m_matrix.right.x;
    f32 ry = ped->m_matrix.right.y;
    f32 rz = ped->m_matrix.right.z;
    f32 ux = ped->m_matrix.up.x;
    f32 uy = ped->m_matrix.up.y;
    f32 uz = ped->m_matrix.up.z;

    f32 ax = ry * uz - rz * uy;
    f32 ay = rz * ux - rx * uz;
    f32 az = rx * uy - ry * ux;
    f32 inv = 1.0f / CVectorSqrt(ax * ax + ay * ay + az * az);
    ax *= inv;
    ay *= inv;
    az *= inv;
    ped->m_matrix.at.x = ax;
    ped->m_matrix.at.y = ay;
    ped->m_matrix.at.z = az;

    f32 nrx = az * uy - ay * uz;
    f32 nry = ax * uz - az * ux;
    f32 nrz = ay * ux - ax * uy;
    inv = 1.0f / CVectorSqrt(nrx * nrx + nry * nry + nrz * nrz);
    nrx *= inv;
    nry *= inv;
    nrz *= inv;
    ped->m_matrix.right.x = nrx;
    ped->m_matrix.right.y = nry;
    ped->m_matrix.right.z = nrz;

    ped->m_matrix.up.x = ay * nrz - az * nry;
    ped->m_matrix.up.y = az * nrx - ax * nrz;
    ped->m_matrix.up.z = ax * nry - ay * nrx;

    CVectorPad pathPos;
    s32 pathOk = MultiplayerFn_00225ed0(ped->m_fUnk924, ped->m_nUnk934, &pathPos);
    if (pathOk != 0 && 0.0f < ped->m_fHealth) {
        ped->SetPosn(pathPos.x, pathPos.y, pathPos.z);
    } else {
        ped->m_nFlags = (ped->m_nFlags & ~0x200ULL) | 0x200ULL;
        CVectorPad zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        zero.pad = 0.0f;
        SetFrictionMoveSpeed(ped, &zero);
        SetPedState(ped, 1);
        ped->m_nUnk928 = 2;
        MultiplayerFn_00202c68(ped);
        ped->m_nPedFlags |= 1ULL;
    }
    CPed_Say(ped, 0x6f);
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_003279c8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CCopPed_ProcessStinger(CPed* ped) __asm__("FUN_00327d98");
void CCopPed_ProcessStinger(CPed* ped) {
    CStinger* stinger = ped->m_pStinger;
    if (stinger->m_bIsDeployed != 0) {
        MultiplayerFn_0039d340((s32)stinger);
        return;
    }

    CVehicle* playerVehicle = (CVehicle*)FindPlayerVehicle();
    if (playerVehicle == NULL) {
        MultiplayerFn_003271e8(ped);
        return;
    }
    if (playerVehicle->m_nUnk354 != 0 && playerVehicle->m_nUnk354 != 6) {
        MultiplayerFn_003271e8(ped);
        return;
    }

    stinger = ped->m_pStinger;
    if (stinger->m_bIsDeployed != 0) {
        MultiplayerFn_0039d340((s32)stinger);
        return;
    }

    CPlayerInfo* player = &((CPlayerInfo*)gPlayers)[PlayerInFocus];
    if (player->m_pPed->m_nWantedLevel < 1) {
        return;
    }

    f32 dx = ped->m_matrix.pos.x - playerVehicle->m_matrix.pos.x;
    f32 dy = ped->m_matrix.pos.y - playerVehicle->m_matrix.pos.y;
    f32 vx = playerVehicle->m_vecFrictionMoveSpeed.x;
    f32 vy = playerVehicle->m_vecFrictionMoveSpeed.y;

    f32 distSq = dx * dx + dy * dy;
    if (900.0f <= distSq) {
        return;
    }
    if (vx * vx + vy * vy <= 0.0f) {
        return;
    }
    if (0.0f < distSq) {
        f32 inv = 1.0f / CVectorSqrt(distSq);
        dy *= inv;
        dx *= inv;
    } else {
        dx = 1.0f;
    }

    f32 speedSq = vx * vx + vy * vy;
    if (0.0f < speedSq) {
        f32 inv = 1.0f / CVectorSqrt(speedSq);
        vy *= inv;
        vx *= inv;
    } else {
        vx = 1.0f;
    }

    if (dx * vx + dy * vy <= 0.8f) {
        return;
    }

    CVectorPad searchPos = ped->m_matrix.pos;
    s32 node = FindNodeClosestToCoors(5.0f, gThePaths, &searchPos, 0, 1, 1, 1, 0, 0);
    if (node == -1) {
        return;
    }
    if (CPed_HasNextPathNode(ped) == 0) {
        return;
    }
    MultiplayerFn_00218788(ped, &searchPos);

    CVectorPad toTarget;
    toTarget.x = ped->m_matrix.pos.x - searchPos.x;
    toTarget.y = ped->m_matrix.pos.y - searchPos.y;
    toTarget.z = 0.0f;
    toTarget.pad = ped->m_matrix.pos.pad;
    if (CVectorSqrt(toTarget.x * toTarget.x + toTarget.y * toTarget.y) <= 1.0f) {
        return;
    }

    CVectorPad pathPos;
    MultiplayerFn_0026b200(&pathPos, gThePaths, node);

    f32 pathDx = ped->m_matrix.pos.x - pathPos.x;
    f32 pathDy = ped->m_matrix.pos.y - pathPos.y;
    f32 cross = toTarget.x * pathDy - toTarget.y * pathDx;

    f32 angle = 0.0f;
    bool hasHeading = false;
    if (cross < 0.0f) {
        if (-toTarget.x != 0.0f || toTarget.y != 0.0f) {
            angle = CVectorAtan2(-toTarget.x, toTarget.y);
        }
        angle += 1.5707964f;
        hasHeading = true;
    } else if (cross > 0.0f) {
        if (-toTarget.x != 0.0f || toTarget.y != 0.0f) {
            angle = CVectorAtan2(-toTarget.x, toTarget.y);
        }
        angle -= 1.5707964f;
        hasHeading = true;
    }
    if (!hasHeading) {
        return;
    }

    ped->SetHeading(angle);
    ped->m_fRotationDest = angle;
    ped->m_fRotationCur = angle;
    MultiplayerFn_0039df08((s32)ped->m_pStinger, ped);
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00327d98);
#endif

#ifdef NON_MATCHING
void CCopPed_SelectWeapon(CPed* ped) __asm__("FUN_00328200");
void CCopPed_SelectWeapon(CPed* ped) {
    switch (ped->m_nCopType) {
        case 0:
        case 6:
            CPed_SetCurrentWeapon(ped, 0x13);
            break;
        case 2:
        case 3:
        case 5:
            CPed_SetCurrentWeapon(ped, 0x19);
            break;
        case 1:
        case 4:
            CPed_SetCurrentWeapon(ped, 0x1B);
            break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00328200);
#endif

#ifdef NON_MATCHING
void* LuaCheckSoundObject(void* luaState, s32 argIndex) __asm__("FUN_00328278");
void* LuaCheckSoundObject(void* luaState, s32 argIndex) {
    luaL_checkudata(luaState, argIndex, gMultiplayer_004B77A0);
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00328278);
#endif

struct LuaSoundObject {
    u8 m_pad00[8]; // 0x00..0x07
    u16 m_nId;     // 0x08
};

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void LuaPushSoundObject(void* luaState, const LuaSoundObject* obj) __asm__("FUN_003282a8");
void LuaPushSoundObject(void* luaState, const LuaSoundObject* obj) {
    u32* userdata = static_cast<u32*>(lua_newuserdata(luaState, 4));
    *userdata = obj->m_nId;
    luaL_getmetatable(luaState, gMultiplayer_004B77A0);
    lua_setmetatable(luaState, -2);
}
#else
void LuaPushSoundObject(void* param_1, void* param_2) {
    u32* puVar1 = (u32*)lua_newuserdata(param_1, 4);
    *puVar1 = *(u16*)((u8*)param_2 + 8);
    luaL_getmetatable(param_1, gMultiplayer_004B77A0);
    lua_setmetatable(param_1, -2);
}
#endif

#ifdef NON_MATCHING
s32 LuaCreateSoundObject(void* luaState) __asm__("FUN_00328300");
s32 LuaCreateSoundObject(void* luaState) {
    s32 type = (s32)lua_tonumber(luaState, 1);
    f32 x = lua_tonumber(luaState, 2);
    f32 y = lua_tonumber(luaState, 3);
    f32 z = lua_tonumber(luaState, 4);
    f32 w = lua_tonumber(luaState, 5);
    void* obj = AllocMemory(0x8C);
    obj = MultiplayerFn_00406740(x, y, z, w, obj, type);
    LuaPushSoundObject(luaState, obj);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00328300);
#endif

#ifdef NON_MATCHING
s32 LuaWidget_Alpha(void* luaState) __asm__("FUN_003283d0");
s32 LuaWidget_Alpha(void* luaState) {
    void* widget = LuaCheckSoundObject(luaState, 1);
    if (widget == NULL) {
        return 0;
    }
    if (lua_isnumber(luaState, 2) == 0) {
        lua_pushnumber(MultiplayerFn_00406bf8(widget), luaState);
        return 1;
    }
    f32 alpha = lua_tonumber(luaState, 2);
    if (alpha > 1.0f) {
        alpha = 1.0f;
    }
    if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    MultiplayerFn_00406b90(alpha, widget);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_003283d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 LuaWidget_ByteValue(void* luaState) __asm__("FUN_003284b0");
s32 LuaWidget_ByteValue(void* luaState) {
    void* widget = LuaCheckSoundObject(luaState, 1);
    if (widget == NULL) {
        return 0;
    }
    if (lua_isnumber(luaState, 2) == 0) {
        s32 value = MultiplayerFn_00406b30(widget);
        lua_pushnumber(static_cast<f32>(value), luaState);
        return 1;
    }
    f32 value = lua_tonumber(luaState, 2);
    MultiplayerFn_00406ac8(widget, static_cast<s32>(value) & 0xFF);
    return 0;
}
#else
s32 LuaWidget_ByteValue(void* param_1) {
    void* lVar2 = LuaCheckSoundObject(param_1, 1);
    if (lVar2 != 0) {
        if (lua_isnumber(param_1, 2) == 0) {
            lua_pushnumber((f32)MultiplayerFn_00406b30(lVar2), param_1);
            return 1;
        }
        f32 fVar4 = lua_tonumber(param_1, 2);
        MultiplayerFn_00406ac8(lVar2, (s32)fVar4 & 0xFF);
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 LuaWidget_Flag(void* luaState) __asm__("FUN_00328540");
s32 LuaWidget_Flag(void* luaState) {
    void* widget = LuaCheckSoundObject(luaState, 1);
    if (widget == NULL) {
        return 0;
    }
    if (lua_type(luaState, 2) == 1) {
        s32 flag = lua_toboolean(luaState, 2);
        MultiplayerFn_00406c58(widget, flag != 0);
        return 0;
    }
    u32 value = static_cast<u32>(MultiplayerFn_00406cc0(widget));
    lua_pushnumber(static_cast<f32>(value), luaState);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00328540);
#endif

#ifdef NON_MATCHING
s32 LuaWidget_Color(void* luaState) __asm__("FUN_00328600");
s32 LuaWidget_Color(void* luaState) {
    void* widget = LuaCheckSoundObject(luaState, 1);
    if (widget == NULL) {
        return 0;
    }
    if (lua_isnumber(luaState, 2) == 0) {
        u8* rgba = static_cast<u8*>(MultiplayerFn_002e0860(widget));
        f32 rgb = static_cast<f32>(rgba[0] * 0x10000 + rgba[1] * 0x100 + rgba[2]);
        lua_pushnumber(rgb, luaState);
        return 1;
    }
    u32 packed = static_cast<u32>(MultiplayerFn_0021a520(luaState, 2) * 0x100 + 0xFF);
    u8 rgba[4];
    rgba[0] = static_cast<u8>(packed >> 24);
    rgba[1] = static_cast<u8>(packed >> 16);
    rgba[2] = static_cast<u8>(packed >> 8);
    rgba[3] = static_cast<u8>(packed);
    MultiplayerFn_002e07d8(widget, rgba);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00328600);
#endif

#ifdef NON_MATCHING
s32 Lua_SetObjectByte(void* state) __asm__("FUN_003286f8");
s32 Lua_SetObjectByte(void* state) {
    void* target = LuaCheckSoundObject(state, 1);
    if (target != NULL && lua_isnumber(state, 2) != 0) {
        f32 value = lua_tonumber(state, 2);
        MultiplayerFn_00406d20(target, static_cast<s32>(value) & 0xFF);
    }
    return 0;
}
#else
s32 Lua_SetObjectByte(void* param_1) {
    void* lVar1 = LuaCheckSoundObject(param_1, 1);
    if (lVar1 != 0) {
        if (lua_isnumber(param_1, 2) == 0) {
            return 0;
        }
        f32 fVar3 = lua_tonumber(param_1, 2);
        MultiplayerFn_00406d20(lVar1, (s32)fVar3 & 0xFF);
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 Lua_SetObjectString(void* state) __asm__("FUN_00328768");
s32 Lua_SetObjectString(void* state) {
    void* target = LuaCheckSoundObject(state, 1);
    if (target != NULL && MultiplayerFn_00109a78(state, 2) != 0) {
        MultiplayerFn_00406d88(target, lua_tostring(state, 2));
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00328768);
#endif

INCLUDE_ASM("asm/nonmatchings/multiplayer", func_003287D0);

#ifdef NON_MATCHING
void* SetRGBA(void* outColor, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_003287d8");
void* SetRGBA(void* outColor, u8 r, u8 g, u8 b, u8 a) {
    CRGBA* color = static_cast<CRGBA*>(outColor);
    color->r = r;
    color->g = g;
    color->b = b;
    color->a = a;
    return outColor;
}
#else
void* SetRGBA(void* param_1, u8 param_2, u8 param_3, u8 param_4, u8 param_5) {
    u8* puVar1 = (u8*)param_1;
    puVar1[0] = param_2;
    puVar1[1] = param_3;
    puVar1[2] = param_4;
    puVar1[3] = param_5;
    return param_1;
}
#endif

#ifdef NON_MATCHING
void ConvertHsvToRgb(f32* outR, f32* outG, f32* outB, f32 hue, f32 saturation, f32 value) __asm__("func_003287F0");
void ConvertHsvToRgb(f32* outR, f32* outG, f32* outB, f32 hue, f32 saturation, f32 value) {
    if (saturation == 0.0f) {
        *outB = value;
        *outG = value;
        *outR = value;
        return;
    }

    f32 scaledHue = hue * (1.0f / 60.0f);
    s32 sector = (s32)FloorF(scaledHue);
    f32 frac = scaledHue - (f32)sector;
    f32 p = value * (1.0f - saturation);
    f32 q = value * (1.0f - saturation * frac);
    f32 t = value * (1.0f - saturation * (1.0f - frac));

    switch (sector) {
    case 0:
        *outR = value;
        *outG = t;
        *outB = p;
        break;
    case 1:
        *outR = q;
        *outG = value;
        *outB = p;
        break;
    case 2:
        *outR = p;
        *outG = value;
        *outB = t;
        break;
    case 3:
        *outR = p;
        *outG = q;
        *outB = value;
        break;
    case 4:
        *outR = t;
        *outG = p;
        *outB = value;
        break;
    default:
        *outR = value;
        *outG = p;
        *outB = q;
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", func_003287F0);
#endif
INCLUDE_ASM("asm/nonmatchings/multiplayer", func_00328970);

#ifdef NON_MATCHING
    struct UnalignedS32 { u8 pad[4]; s32 val; } __attribute__((packed));
    void MultiplayerFn_00328978(void* param_1) {
        s32* piVar1 = gMultiplayer_006EDFF4;
        u32 uVar2 = (u32)gMultiplayer_006EDFF4[1] + 1;
        if (uVar2 < (u32)gMultiplayer_006EDFF4[2]) {
            *(s32*)(gMultiplayer_006EDFF4[1] * 4 + gMultiplayer_006EDFF4[0]) = ((UnalignedS32*)param_1)->val;
            piVar1[1] = (s32)uVar2;
        }
    }
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00328978);
#endif

#ifdef NON_MATCHING
void MultiplayerNoOp_003289b8(void) __asm__("FUN_003289b8");
void MultiplayerNoOp_003289b8(void) {}
#else
void MultiplayerNoOp_003289b8(void) {}
#endif
#ifdef NON_MATCHING
void MultiplayerNoOp_003289c0(void) __asm__("FUN_003289c0");
void MultiplayerNoOp_003289c0(void) {}
#else
void MultiplayerFn_003289c0(void) {}
#endif
#ifdef NON_MATCHING
void MultiplayerNoOp_003289c8(void) __asm__("FUN_003289c8");
void MultiplayerNoOp_003289c8(void) {}
#else
void MultiplayerNoOp_003289c0(void) {}
#endif
#ifdef NON_MATCHING
void MultiplayerNoOp_003289d0(void) __asm__("FUN_003289d0");
void MultiplayerNoOp_003289d0(void) {}
#else
void MultiplayerNoOp_003289c8(void) {}
#endif
#ifdef NON_MATCHING
void MultiplayerNoOp_003289d8(void) __asm__("FUN_003289d8");
void MultiplayerNoOp_003289d8(void) {}
#else
void MultiplayerNoOp_003289d0(void) {}
#endif
INCLUDE_ASM("asm/nonmatchings/multiplayer", func_003289E0);
#ifdef NON_MATCHING
void MultiplayerNoOp_003289f0(void) __asm__("FUN_003289f0");
void MultiplayerNoOp_003289f0(void) {}
#else
void MultiplayerNoOp_003289f0(void) {}
#endif
#ifdef NON_MATCHING
void CopyIm3DVertexPos(Im3DVertex* vertex) __asm__("FUN_003289f8");
void CopyIm3DVertexPos(Im3DVertex* vertex) {
    CVector pos;
    pos.x = vertex->m_fX;
    pos.y = vertex->m_fY;
    pos.z = vertex->m_fZ;
    (void)pos;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_003289f8);
#endif
#ifdef NON_MATCHING
void MultiplayerNoOp_00328a20(void) __asm__("FUN_00328a20");
void MultiplayerNoOp_00328a20(void) {}
#else
void MultiplayerNoOp_00328a20(void) {}
#endif
INCLUDE_ASM("asm/nonmatchings/multiplayer", func_00328A28);

#ifdef NON_MATCHING
void SetupMultiplayerHudIconMappings(s32 enable, s32 mode) __asm__("FUN_00328a48");
void SetupMultiplayerHudIconMappings(s32 enable, s32 mode) {
    if (mode == 0xFFFF && enable != 0) {
        gMultiplayer_006EE250 = 0xB;
        gMultiplayer_006EE218 = 0x3D;
        gMultiplayer_006EE248 = 10;
        gMultiplayer_006EE258 = 0xD;
        gMultiplayer_006EE260 = 0xC;
        gMultiplayer_006EE268 = 0x13;
        gMultiplayer_006EE270 = 0x14;
        gMultiplayer_006EE278 = 4;
        gMultiplayer_006EE280 = 0x3C;
        gMultiplayer_006EE288 = 0x3E;
        gMultiplayer_006EE290 = 0x3A;
        gMultiplayer_006EE298 = 0x39;
        gMultiplayer_006EE220 = 0xF;
        gMultiplayer_006EE228 = 6;
        gMultiplayer_006EE230 = 7;
        gMultiplayer_006EE238 = 8;
        gMultiplayer_006EE240 = 9;
        gMultiplayer_0072A5CC = gMultiplayer_004B7958;
        gMultiplayer_0072A5AC = gMultiplayer_004B7978;
        gMultiplayer_0072A5B0 = gMultiplayer_004B7988;
        gMultiplayer_0072A5B8 = gMultiplayer_004B79C0;
        gMultiplayer_0072A684 = gMultiplayer_004B7948;
        gMultiplayer_0072A5BC = gMultiplayer_004B79D8;
        gMultiplayer_0072A5C0 = gMultiplayer_004B79F8;
        gMultiplayer_0072A5A8 = gMultiplayer_004B7968;
        gMultiplayer_0072A5DC = gMultiplayer_004B7A08;
        gMultiplayer_0072A5E0 = gMultiplayer_004B7A18;
        gMultiplayer_0072A5B4 = gMultiplayer_004B79A0;
        gMultiplayer_0072A5A0 = gMultiplayer_004B7A28;
        gMultiplayer_0072A680 = gMultiplayer_004B7A38;
        gMultiplayer_0072A5C4 = gMultiplayer_004B79E8;
        gMultiplayer_0072A688 = gMultiplayer_004B7A50;
        gMultiplayer_0072A678 = gMultiplayer_004B7A60;
        gMultiplayer_0072A674 = gMultiplayer_004B7A70;
        gMultiplayer_006EE2A0 = 0x3F;
        gMultiplayer_006EE2A8 = 0x38;
        gMultiplayer_006EE2B0 = 0x37;
        gMultiplayer_006EE2B8 = 0x1A;
        gMultiplayer_006EE2C0 = 0x40;
        gMultiplayer_006EE2C8 = 0x41;
        gMultiplayer_0072A694 = gMultiplayer_004B7B00;
        gMultiplayer_0072A68C = gMultiplayer_004B7A90;
        gMultiplayer_0072A670 = gMultiplayer_004B7AA8;
        gMultiplayer_0072A66C = gMultiplayer_004B7AC0;
        gMultiplayer_0072A5F8 = gMultiplayer_004B7AD0;
        gMultiplayer_0072A690 = gMultiplayer_004B7AE8;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00328a48);
#endif

#ifdef NON_MATCHING
void InitMultiplayerRenderState(void) __asm__("FUN_00328cd8");
void InitMultiplayerRenderState(void) {
    SetupMultiplayerHudIconMappings(1, 0xFFFF);
}
#else
void InitMultiplayerRenderState(void) {
    SetupMultiplayerHudIconMappings(1, 0xFFFF);
}
#endif

INCLUDE_ASM("asm/nonmatchings/multiplayer", func_00328CF8);
INCLUDE_ASM("asm/nonmatchings/multiplayer", func_00328D88);

#ifdef NON_MATCHING
s32 CreatePedHitColModel(CPedModelInfo* modelInfo, void* clump) __asm__("FUN_00328e68");
s32 CreatePedHitColModel(CPedModelInfo* modelInfo, void* clump) {
    GetAnimHierarchyFromSkinClump(clump);
    CColModel* colModel = static_cast<CColModel*>(CColModel_Construct(AllocMemory(sizeof(CColModel))));
    CColSphere* spheres = static_cast<CColSphere*>(OperatorNewArray(10 * sizeof(CColSphere)));
    CColNodeInfo* nodeInfo = gMultiplayer_00488670;

    for (s32 i = 0; i < 10; i++) {
        spheres[i].m_vecCenter.x = 0.0f;
        spheres[i].m_vecCenter.y = 0.0f;
        spheres[i].m_vecCenter.z = 0.0f;
        spheres[i].m_fRadius = nodeInfo[i].m_fRadius;
        spheres[i].m_nPiece = static_cast<u8>(nodeInfo[i].m_nPieceType);
        spheres[i].m_nSurface = SURFACE_PED;
    }

    colModel->m_pSpheres = spheres;
    colModel->m_nNumSpheres = 10;

    CVector center;
    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    MultiplayerFn_0031a1c0(2.0f, colModel, &center);

    CVector boxMin;
    boxMin.x = -0.5f;
    boxMin.y = -0.5f;
    boxMin.z = -1.2f;
    CVector boxMax;
    boxMax.x = 0.5f;
    boxMax.y = 0.5f;
    boxMax.z = 1.2f;
    MultiplayerFn_001aa8a0(reinterpret_cast<s32>(&colModel->m_boundBox), &boxMin, &boxMax);

    colModel->m_nFlags = 0;
    modelInfo->m_hitColModel = colModel;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00328e68);
#endif

#ifdef NON_MATCHING
CColModel* AnimatePedColModelSkinned(CPedModelInfo* modelInfo, void* clump) __asm__("FUN_00328fe8");
CColModel* AnimatePedColModelSkinned(CPedModelInfo* modelInfo, void* clump) {
    if (modelInfo->m_hitColModel == NULL) {
        CreatePedHitColModel(modelInfo, clump);
        return modelInfo->m_hitColModel;
    }

    RwObject* rwObj = static_cast<RwObject*>(clump);
    RpHAnimHierarchy* hier = static_cast<RpHAnimHierarchy*>(GetAnimHierarchyFromSkinClump(clump));
    CMatrix invMat;
    MultiplayerFn_002c0bd8(&invMat, &reinterpret_cast<RwFrame*>(rwObj->parent)->modelling);
    CColSphere* spheres = modelInfo->m_hitColModel->m_pSpheres;
    CColNodeInfo* nodeInfo = gMultiplayer_00488670;

    for (s32 i = 0; i < 10; i++) {
        CMatrix mat = invMat;
        s32 boneId = MultiplayerFn_003a8270(nodeInfo[i].m_nPedNode);
        s32 idx = RpHAnimIDGetIndex(hier, boneId);
        u8* mats = RpHAnimHierarchyGetMatrixArray(hier);
        MultiplayerFn_002c0988(&mat, mats + idx * sizeof(CMatrix), 1);

        CVector pos;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        TransformPoints4f(&pos, &pos, 1, &mat);

        CVector center;
        center.x = pos.x + nodeInfo[i].m_fX;
        center.y = pos.y;
        center.z = pos.z + nodeInfo[i].m_fZ;
        spheres[i].m_vecCenter = center;
    }
    return modelInfo->m_hitColModel;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00328fe8);
#endif

#ifdef NON_MATCHING
CColModel* AnimatePedColModelSkinnedWorld(CPedModelInfo* modelInfo, void* clump) __asm__("FUN_003291b8");
CColModel* AnimatePedColModelSkinnedWorld(CPedModelInfo* modelInfo, void* clump) {
    if (modelInfo->m_hitColModel == NULL) {
        CreatePedHitColModel(modelInfo, clump);
    }

    RpHAnimHierarchy* hier = static_cast<RpHAnimHierarchy*>(GetAnimHierarchyFromSkinClump(clump));
    CColSphere* spheres = modelInfo->m_hitColModel->m_pSpheres;
    CColNodeInfo* nodeInfo = gMultiplayer_00488670;

    for (s32 i = 0; i < 10; i++) {
        CVector pos;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        s32 boneId = MultiplayerFn_003a8270(nodeInfo[i].m_nPedNode);
        s32 idx = RpHAnimIDGetIndex(hier, boneId);
        u8* mats = RpHAnimHierarchyGetMatrixArray(hier);
        TransformPoints4f(&pos, &pos, 1, mats + idx * sizeof(CMatrix));

        CVector center;
        center.x = pos.x + nodeInfo[i].m_fX;
        center.y = pos.y;
        center.z = pos.z + nodeInfo[i].m_fZ;
        spheres[i].m_vecCenter = center;
    }
    return modelInfo->m_hitColModel;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_003291b8);
#endif

struct CModelColourRGB {
    u8 r;
    u8 g;
    u8 b;
};

struct CModelColourData {
    u8 m_pad00[0x46];                       // 0x00..0x45
    u8 m_nLastColour;                       // 0x46
    u8 m_nNumColours;                       // 0x47
    u8 m_pad48;                             // 0x48
    u8 m_aPrimaryColours[16][4];            // 0x49..0x88
    u8 m_aSecondaryColours[4][4];           // 0x89..0x98
    CModelColourRGB m_aCustomColours[16];   // 0x99..0xC8
};

#ifdef NON_MATCHING
u8 ChooseVehicleColour(CModelColourData* colourData, CRGBA* outColours) __asm__("FUN_00329330");
u8 ChooseVehicleColour(CModelColourData* colourData, CRGBA* outColours) {
    u8 nextColour = colourData->m_nLastColour + 1;
    colourData->m_nLastColour = nextColour;
    if (nextColour >= colourData->m_nNumColours ||
        (CMenuManager_GetIsMenuActive(CMenuManager_GetInstance()) != 0 && MultiplayerFn_003b6b18(CMenuManager_GetInstance()) != 0)) {
        colourData->m_nLastColour = 0;
    }
    for (s32 i = 0; i < 6; i++) {
        u32 col;
        if (colourData->m_nNumColours == 0) {
            SetRGBA(&col, 0xFF, 0xFF, 0xFF, 0xFF);
        } else {
            col = GetVehicleColourRGB(reinterpret_cast<s32>(colourData), colourData->m_nLastColour, i);
        }
        *reinterpret_cast<u32*>(&outColours[i]) = col;
    }
    return colourData->m_nLastColour;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00329330);
#endif

#ifdef NON_MATCHING
void GetVehicleColourPalette(CModelColourData* colourData, s32 variation, CRGBA* outColours) __asm__("FUN_00329458");
void GetVehicleColourPalette(CModelColourData* colourData, s32 variation, CRGBA* outColours) {
    for (s32 i = 0; i < 6; i++) {
        u32 col;
        if (colourData->m_nNumColours == 0) {
            SetRGBA(&col, 0xFF, 0xFF, 0xFF, 0xFF);
        } else {
            col = GetVehicleColourRGB(reinterpret_cast<s32>(colourData), variation, i);
        }
        *reinterpret_cast<u32*>(&outColours[i]) = col;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00329458);
#endif

#ifdef NON_MATCHING
u32 GetVehicleColourRGB(CModelColourData* colourData, s32 variation, s32 index) __asm__("FUN_00329668");
u32 GetVehicleSecondaryColourRGB(CModelColourData* colourData, s32 variation, s32 index) __asm__("FUN_00329708");
void GetVehicleSecondaryColourPalette(CModelColourData* colourData, s32 variation, CRGBA* outColours) __asm__("FUN_00329540");
void GetVehicleSecondaryColourPalette(CModelColourData* colourData, s32 variation, CRGBA* outColours) {
    for (s32 i = 0; i < 6; i++) {
        u32 col;
        if (colourData->m_nNumColours == 0) {
            SetRGBA(&col, 0xFF, 0xFF, 0xFF, 0xFF);
        } else {
            col = GetVehicleSecondaryColourRGB(colourData, variation, i);
        }
        *reinterpret_cast<u32*>(&outColours[i]) = col;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00329540);
#endif

INCLUDE_ASM("asm/nonmatchings/multiplayer", func_00329628);

#ifdef NON_MATCHING
struct MaterialColourTarget {
    u32 m_nPad00;
    u32 m_nColour;
};

struct VehicleMaterialColourSlot {
    MaterialColourTarget* m_pMaterial;
    u8 m_nColourIndex;
    u8 m_pad05[3];
};

struct VehicleMaterialColourBlock {
    u8 m_pad00[0xB4];
    VehicleMaterialColourSlot m_aSlots[6];
};

void ApplyVehicleMaterialColours(VehicleMaterialColourBlock* block, const u32* palette) __asm__("FUN_00329630");
void ApplyVehicleMaterialColours(VehicleMaterialColourBlock* block, const u32* palette) {
    for (s32 i = 0; i < 6; i++) {
        MaterialColourTarget* material = block->m_aSlots[i].m_pMaterial;
        if (material != NULL) {
            material->m_nColour = palette[block->m_aSlots[i].m_nColourIndex];
        }
    }
}
#else
void ApplyVehicleMaterialColours(s32 param_1, s32 param_2) {
    u8* pbVar1 = (u8*)(param_1 + 0xB8);
    for (s32 i = 5; i >= 0; i--) {
        if (*(s32*)(pbVar1 - 4) != 0) {
            *(u32*)(*(s32*)(pbVar1 - 4) + 4) = *(u32*)(*pbVar1 * 4 + param_2);
        }
        pbVar1 += 8;
    }
}
#endif

#ifdef NON_MATCHING
u32 GetVehicleColourRGB(CModelColourData* colourData, s32 variation, s32 index) {
    u8 colourIdx = colourData->m_aPrimaryColours[variation][index];
    const u8* rgb;
    if (colourIdx < 0xF0) {
        if (gMultiplayer_0048F04C == 0) {
            MultiplayerFn_0046ff70();
        }
        const u8* palette = *reinterpret_cast<const u8* const*>(gMultiplayer_0048F04C + 0xC);
        rgb = palette + static_cast<u32>(colourIdx) * 3;
    } else {
        rgb = reinterpret_cast<const u8*>(&colourData->m_aCustomColours[colourIdx - 0xF0]);
    }
    return (0xFFU << 24) | (rgb[2] << 16) | (rgb[1] << 8) | rgb[0];
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00329668);
#endif

#ifdef NON_MATCHING
u32 GetVehicleSecondaryColourRGB(CModelColourData* colourData, s32 variation, s32 index) {
    u8 colourIdx = colourData->m_aSecondaryColours[variation][index];
    const u8* rgb;
    if (colourIdx < 0xF0) {
        if (gMultiplayer_0048F04C == 0) {
            MultiplayerFn_0046ff70();
        }
        const u8* palette = *reinterpret_cast<const u8* const*>(gMultiplayer_0048F04C + 0xC);
        rgb = palette + static_cast<u32>(colourIdx) * 3;
    } else {
        rgb = reinterpret_cast<const u8*>(&colourData->m_aCustomColours[colourIdx - 0xF0]);
    }
    return (0xFFU << 24) | (rgb[2] << 16) | (rgb[1] << 8) | rgb[0];
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00329708);
#endif

#ifdef NON_MATCHING
struct MultiplayerStreamParam {
    u8 m_pad00[0xC];
    u32 m_nValue;
};

void SetMultiplayerStreamValue(MultiplayerStreamParam* obj, u32 value) __asm__("FUN_003297a8");
void SetMultiplayerStreamValue(MultiplayerStreamParam* obj, u32 value) {
    obj->m_nValue = value;
}
#else
void SetMultiplayerStreamValue(s32 param_1, u32 param_2) {
    *(u32*)(param_1 + 0xC) = param_2;
}
#endif

#ifdef NON_MATCHING
void InitMultiplayerTextureStream(s32 enabled, s32 flags) __asm__("FUN_003297b0");
void InitMultiplayerTextureStream(s32 enabled, s32 flags) {
    if (flags == 0xFFFF && enabled != 0) {
        u8* streamObj = gMultiplayer_006EE2E0;
        MultiplayerFn_001ce8e0(streamObj, 7);
        *reinterpret_cast<s32*>(streamObj + 0x2C) = -1;
        *reinterpret_cast<void**>(streamObj + 0x24) = &gMultiplayer_00490D70;
        *reinterpret_cast<u32*>(streamObj + 0x40) = 0;
        RegisterVtableEntry(gMultiplayer_006EE3E0, gMultiplayer_004B7C58, streamObj, 0x28);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_003297b0);
#endif

#ifdef NON_MATCHING
void InitMultiplayerTextureStreamDefault(void) __asm__("FUN_00329820");
void InitMultiplayerTextureStreamDefault(void) {
    InitMultiplayerTextureStream(1, 0xFFFF);
}
#else
void InitMultiplayerTextureStreamDefault(void) {
    InitMultiplayerTextureStream(1, 0xFFFF);
}
#endif

#ifdef NON_MATCHING
void InitTextureUploadCache(s32 maxNodes, void* allocatorCtx) __asm__("FUN_00329840");
void InitTextureUploadCache(s32 maxNodes, void* allocatorCtx) {
    gMultiplayer_006EE450 = allocatorCtx;
    s32* header = reinterpret_cast<s32*>(OperatorNewArray(maxNodes * static_cast<s32>(sizeof(TransferNode)) + 0x10));
    *header = maxNodes;
    TransferNode* nodes = reinterpret_cast<TransferNode*>(header + 4);
    for (s32 i = 0; i < maxNodes; i++) {
        nodes[i].m_pLeft = 0;
        nodes[i].m_pRight = 0;
    }
    gMultiplayer_00488760 = reinterpret_cast<s32>(nodes);
    gMultiplayer_004CD588 = maxNodes;
    gMultiplayer_004CD58C = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00329840);
#endif

INCLUDE_ASM("asm/nonmatchings/multiplayer", func_003298D0);
#ifdef NON_MATCHING
void BuildTextureUploadPacket(void* pktBuf, u32 psm, u32 log2Width, u32 log2Height, u32 byteSize, u8* srcData, u32 destAddr) __asm__("FUN_003298d8");
void BuildTextureUploadPacket(void* pktBuf, u32 psm, u32 log2Width, u32 log2Height, u32 byteSize, u8* srcData, u32 destAddr) {
    u64 key = (static_cast<u64>(destAddr >> 6) << 48)
            | (static_cast<u64>(psm & 0xFFFF) << 32)
            | (static_cast<u64>(log2Height & 0xFFFF) << 16)
            | static_cast<u64>(log2Width & 0xFFFF);
    u32 dbwShift = (log2Width >= 6) ? (log2Width - 6) : 0;

    TransferNode* root = reinterpret_cast<TransferNode*>(gMultiplayer_006EE3F0);
    TransferNode* node = root;
    s32 findDir;
    while (true) {
        if (node->m_nKey > key) {
            if (node->m_pLeft == 0) {
                findDir = 1;
                break;
            }
            node = reinterpret_cast<TransferNode*>(node->m_pLeft);
        } else if (node->m_nKey == key) {
            findDir = 0;
            break;
        } else {
            if (node->m_pRight == 0) {
                findDir = 2;
                break;
            }
            node = reinterpret_cast<TransferNode*>(node->m_pRight);
        }
    }

    TransferNode* found = (findDir == 0) ? node : NULL;
    if (found == NULL && gMultiplayer_004CD58C < gMultiplayer_004CD588) {
        TransferNode* pool = reinterpret_cast<TransferNode*>(gMultiplayer_00488760);
        TransferNode* newNode = &pool[gMultiplayer_004CD58C];
        gMultiplayer_004CD58C++;
        newNode->m_nKey = key;

        node = root;
        s32 insertDir;
        while (true) {
            if (key < node->m_nKey) {
                if (node->m_pLeft == 0) {
                    insertDir = 1;
                    break;
                }
                node = reinterpret_cast<TransferNode*>(node->m_pLeft);
            } else if (key <= node->m_nKey) {
                insertDir = 0;
                break;
            } else {
                if (node->m_pRight == 0) {
                    insertDir = 2;
                    break;
                }
                node = reinterpret_cast<TransferNode*>(node->m_pRight);
            }
        }
        if (insertDir == 1) {
            node->m_pLeft = reinterpret_cast<u32>(newNode);
        } else if (insertDir == 2) {
            node->m_pRight = reinterpret_cast<u32>(newNode);
        }

        newNode->m_aTagQwords[0] = 0x1000000000000004ULL;
        newNode->m_aTagQwords[1] = 0x0E;
        newNode->m_aTagQwords[2] = (static_cast<u64>(psm) << 56)
            | (static_cast<u64>(1u << (dbwShift & 0x1F)) << 48)
            | (static_cast<u64>(destAddr >> 6) << 32)
            | (static_cast<u64>(psm) << 24);
        newNode->m_aTagQwords[3] = 0x50;
        newNode->m_aTagQwords[4] = 0;
        newNode->m_aTagQwords[5] = 0x51;
        newNode->m_aTagQwords[6] = (static_cast<u64>(1u << (log2Height & 0x1F)) << 32)
            | static_cast<u64>(1u << (log2Width & 0x1F));
        newNode->m_aTagQwords[7] = 0x52;
        newNode->m_aTagQwords[8] = 0;
        newNode->m_aTagQwords[9] = 0x53;
        newNode->m_aTagQwords[10] = static_cast<u64>(byteSize >> 4) | 0x0800000000000000ULL;
        newNode->m_aTagQwords[11] = 0;
        found = newNode;
    }

    TextureUploadPacket* out = reinterpret_cast<TextureUploadPacket*>(pktBuf);
    u32 qwc = byteSize >> 4;
    if (found == NULL) {
        out->m_nHeaderNop = 0;
        out->m_nDataDmaTag = 0x30000000ULL;
        out->m_nHeaderDmaTag = 0x30000000ULL;
        out->m_nHeaderDirect = 0;
        out->m_nDataDirect = 0;
    } else {
        out->m_nDataDmaTag = static_cast<u64>(qwc) | 0x30000000ULL
            | (static_cast<u64>(reinterpret_cast<u32>(srcData)) << 32);
        out->m_nHeaderDmaTag = (static_cast<u64>(reinterpret_cast<u32>(found)) << 32) | 0x30000006ULL;
        out->m_nHeaderNop = 0x10000000;
        out->m_nHeaderDirect = 0x51000006;
        out->m_nDataDirect = qwc | 0x51000000;
    }
    out->m_nDataNop = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_003298d8);
#endif

#ifdef NON_MATCHING
void ResetTextureUploadCacheRoot(s32 enabled, s32 flags) __asm__("FUN_00329c00");
void ResetTextureUploadCacheRoot(s32 enabled, s32 flags) {
    if (flags == 0xFFFF && enabled != 0) {
        TransferNode* node = reinterpret_cast<TransferNode*>(gMultiplayer_006EE3F0);
        node->m_pLeft = 0;
        node->m_pRight = 0;
    }
}
#else
void ResetTextureUploadCacheRoot(s32 param_1, s32 param_2) {
    if (param_2 == 0xFFFF && param_1 != 0) {
        u8* p = gMultiplayer_006EE3F0;
        *(u32*)(p + 0x68) = 0;
        *(u32*)(p + 0x6C) = 0;
    }
}
#endif

#ifdef NON_MATCHING
void ResetTextureUploadCacheRootDefault(void) __asm__("FUN_00329c28");
void ResetTextureUploadCacheRootDefault(void) {
    ResetTextureUploadCacheRoot(1, 0xFFFF);
}
#else
void ResetTextureUploadCacheRootDefault(void) {
    ResetTextureUploadCacheRoot(1, 0xFFFF);
}
#endif

#ifdef NON_MATCHING
struct CMultiplayerStringEntry {
    u8 m_pad00[0xA8];          // 0x00..0xA7
    const char* m_pString;     // 0xA8..0xAB
};

extern "C" const char* GetMultiplayerEntryName(const CMultiplayerStringEntry* entry) __asm__("FUN_00329c48");
const char* GetMultiplayerEntryName(const CMultiplayerStringEntry* entry) {
    const char* name = entry->m_pString;
    return name != NULL ? name : gMultiplayer_004B7C88;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00329c48);
#endif

#ifdef NON_MATCHING
struct CPedAnimActionState {
    union {
        u32 m_nField00;                  // 0x00..0x03
        f32 m_fAlpha;                    // 0x00..0x03
    };
    CAnimBlendAssociation* m_pAnimAssoc; // 0x04..0x07
    union {
        u8 m_nCurrentGroup;              // 0x08
        u32 m_nActionFlags;              // 0x08..0x0B
    };
    CEntity* m_pPartner;                 // 0x0C..0x0F
    u8 m_pad10[0x04];                    // 0x10..0x13
    void* m_pCurrentSubAction;           // 0x14..0x17
    u8 m_pad18[0x10];                    // 0x18..0x27
    void* m_vtable;                      // 0x28..0x2B
    u8 m_aResetBuffer2C[0x30];           // 0x2C..0x5B
    u32 m_nField5C;                      // 0x5C..0x5F
    u32 m_nField60;                      // 0x60..0x63
    u8 m_aResetBuffer64[0x30];           // 0x64..0x93
    u8 m_nField94;                       // 0x94
    u8 m_nFlag95;                        // 0x95
    u8 m_nFlag96;                        // 0x96
};

struct CPedAnimTable {
    u8 m_pad00[0x08];              // 0x00..0x07
    CPedAnimGroupInfo* m_pEntries; // 0x08..0x0B
    u8 m_pad0C[0x10];              // 0x0C..0x1B
    u8 m_nDefaultGroup;            // 0x1C
    u8 m_nAltGroup;                // 0x1D
};

struct CAnimBlendNode {
    CAnimBlendNode* m_pNext; // 0x00
    u32 m_nPad04;            // 0x04
    u32 m_nFlags;            // 0x08
    u8 m_pad0C[0x18];        // 0x0C..0x23
    f32 m_fBlendDelta;       // 0x24
};

extern "C" CPedAnimActionState* InitPedAnimActionState(CPedAnimActionState* state) __asm__("FUN_00329c68");
CPedAnimActionState* InitPedAnimActionState(CPedAnimActionState* state) {
    MultiplayerFn_00120dc8();
    state->m_nFlag95 = 0;
    state->m_nFlag96 = 0;
    state->m_vtable = &gMultiplayer_00490DA8;
    ResetPedAnimActionState(state, 0);
    return state;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00329c68);
#endif

#ifdef NON_MATCHING
u8 GetPedAnimCurrentGroup(const CPedAnimActionState* state) __asm__("FUN_00329cb0");
u8 GetPedAnimCurrentGroup(const CPedAnimActionState* state) {
    return state->m_nCurrentGroup;
}
#else
u8 GetPedAnimCurrentGroup(s32 param_1) {
    return *(u8*)(param_1 + 8);
}
#endif

#ifdef NON_MATCHING
extern "C" u64 StartPedAnimAction(CPedAnimActionState* state, u32 groupId, CPed* ped, s32 actionParam,
                                  void* targetData, CEntity* targetEntity) __asm__("FUN_00329cb8");
u64 StartPedAnimAction(CPedAnimActionState* state, u32 groupId, CPed* ped, s32 actionParam,
                       void* targetData, CEntity* targetEntity) {
    gMultiplayer_00488764++;
    groupId &= 0xFF;

    void* activeTargetData = (ped->m_pPointGunAt != NULL) ? targetData : NULL;
    u32 prevAnimId = MultiplayerFn_00125fc0(state, ped);
    s32 localActionParam = actionParam;
    u32 localFlags = 0;
    CPedAnimTable* animTable = reinterpret_cast<CPedAnimTable*>(gMultiplayer_00481960);
    u8 defaultGroup = animTable->m_nDefaultGroup;
    u8 altGroup = animTable->m_nAltGroup;

    u8 newGroup = MultiplayerFn_00122088(state, ped, state->m_nCurrentGroup,
                               groupId, activeTargetData, targetEntity);
    state->m_nCurrentGroup = newGroup;

    u32 lookupGroup = groupId;
    u64 entryFlags = animTable->m_pEntries[groupId].m_nFlags;
    if (((entryFlags >> 0x25) & 1) == 0) {
        lookupGroup = state->m_nCurrentGroup;
    }

    u32 animId = MultiplayerFn_00121550(state, ped, &localFlags, lookupGroup, &localActionParam);
    u64 animFlags = animTable->m_pEntries[state->m_nCurrentGroup].m_nFlags;

    bool skipSetup = (((animFlags << 12) >> 32) & 1) == 0
                  || state->m_pPartner != NULL;
    if (!skipSetup && targetEntity != NULL) {
        if (!targetEntity->IsPed()) {
            skipSetup = true;
        } else {
            CPedHostInfo* host = static_cast<CPed*>(targetEntity)->GetPedHostInfo();
            s32 hostGroupIdx = host->GetAnimGroupId();
            if (MultiplayerFn_004726e8(&animTable->m_pEntries[hostGroupIdx]) != 0) {
                skipSetup = true;
            }
        }
    }

    if (!skipSetup) {
        MultiplayerFn_001248d8(state, 0, ped, 0);
    }

    ResetPedAnimActionState(state, 0);
    CPedAnimGroupInfo* groupEntry = &animTable->m_pEntries[state->m_nCurrentGroup];
    MultiplayerFn_00122cc0(state, ped, (groupEntry->m_nFlags >> 0x15) & 0x1F);
    u64 result = MultiplayerFn_00121688(state, ped, static_cast<s32>(animId), static_cast<s32>(prevAnimId),
                              static_cast<s32>(localFlags), &localActionParam);
    MultiplayerFn_00121c90(state, groupId, ped, localActionParam, activeTargetData, targetEntity, 0);

    if (state->m_nCurrentGroup == defaultGroup || state->m_nCurrentGroup == altGroup) {
        if (MultiplayerFn_0023ad18(ped) == 0) {
            CAnimBlendNode* node = reinterpret_cast<CAnimBlendNode*>(
                AnimPlugin_GetAnimDataFirstWord(reinterpret_cast<s32>(ped->m_pRwObject)));
            while (node != NULL) {
                u32 flags = node->m_nFlags;
                if ((flags & 0x10000) != 0) {
                    node->m_fBlendDelta = -1.0f;
                    node->m_nFlags = flags | 0xC;
                }
                node = node->m_pNext;
            }
        }
    }

    if ((groupEntry->m_nFlags >> 0x2C) & 1) {
        f32 totalTime = state->m_pAnimAssoc->m_pHierarchy->m_fTotalTime;
        ped->m_nField6C4 = static_cast<u32>(static_cast<s32>(static_cast<f32>(m_snTimeInMilliseconds) + totalTime * 1000.0f));
    }

    if (ped->m_nPedState != CPed::PED_FIGHT
        && state->m_nCurrentGroup != animTable->m_nDefaultGroup) {
        FaceNearestTargetForPedAnim(state, ped);
    }

    MultiplayerFn_001222c0(state, ped);
    gMultiplayer_00488764--;
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00329cb8);
#endif

#ifdef NON_MATCHING
void ResetPedAnimActionState(CPedAnimActionState* state, s32 preserveBuffer) __asm__("FUN_0032a040");
void ResetPedAnimActionState(CPedAnimActionState* state, s32 preserveBuffer) {
    MultiplayerFn_00123250();
    state->m_nField94 = 0xFF;
    state->m_nField5C = 0;
    state->m_nField60 = 0;
    state->m_nActionFlags &= ~0x8000u;
    ZeroMemory(state->m_aResetBuffer2C, 0, sizeof(state->m_aResetBuffer2C));
    if (preserveBuffer == 0) {
        ZeroMemory(state->m_aResetBuffer64, 0xFF, sizeof(state->m_aResetBuffer64));
    }
    MultiplayerFn_00125568(state);
    CEntity* partner = state->m_pPartner;
    if (partner != NULL && partner->IsPed()) {
        typedef void* (*GetHostInfoFn)(CEntity*);
        void** vtable = (void**)partner->m_vtable;
        void* hostInfo = ((GetHostInfoFn)vtable[0x70 / 4])(partner);
        if (MultiplayerFn_00125f78(hostInfo) == 1) {
            state->m_nActionFlags &= ~0x100u;
            return;
        }
    }
    state->m_nActionFlags &= ~0x1000u;
    state->m_nActionFlags &= ~0x100u;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032a040);
#endif

#ifdef NON_MATCHING
static inline void UpdateClipPair(u32* flags, s32 first, s32 second, u32 negBitIndex, u32 posBitIndex) {
    bool firstNeg = first < -27;
    bool firstPos = first >= 28;
    bool secondNeg = second < -27;
    bool secondPos = second >= 28;

    if (firstNeg) {
        u32 bit = 1u << negBitIndex;
        flags[2] |= bit;
        if (!secondNeg) {
            flags[1] |= bit;
        }
    } else if (firstPos) {
        u32 bit = 1u << posBitIndex;
        flags[2] |= bit;
        if (!secondPos) {
            flags[1] |= bit;
        }
    }
    if (secondNeg && !firstNeg) {
        flags[0] |= 1u << negBitIndex;
    }
    if (secondPos && !firstPos) {
        flags[0] |= 1u << posBitIndex;
    }
}

void MultiplayerFn_0032a130(void* unused, u32* flags, s32 a, s32 b, s32 c, s32 d,
                  u32 negBitA, u32 posBitA, u32 negBitB, u32 posBitB) {
    UpdateClipPair(flags, a, c, negBitA, posBitA);
    UpdateClipPair(flags, b, d, negBitB, posBitB);
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032a130);
#endif
#ifdef NON_MATCHING
static inline void UpdateButtonTransition(CMultiplayerTaskFlags* task, s16 cur, s16 prev, u32 bit) {
    if (cur > 0) {
        if (prev == 0) {
            task->m_nDisableMask |= bit;
        }
        task->m_nEnableMask |= bit;
    } else if (cur == 0 && prev != 0) {
        task->m_nFlags |= bit;
    }
}

void UpdatePedAnimInputFlags(CMultiplayerAnimState* state, CPed* ped, CPad* pad, CMultiplayerTaskFlags* task) __asm__("FUN_0032a288");
void UpdatePedAnimInputFlags(CMultiplayerAnimState* state, CPed* ped, CPad* pad, CMultiplayerTaskFlags* task) {
    task->m_nFlags = 0;
    task->m_nDisableMask = 0;
    task->m_nEnableMask = 0;

    if (pad->DisablePlayerControls != 0) {
        return;
    }

    UpdateButtonTransition(task, pad->NewState.Square, pad->OldState.Square, 0x8);
    UpdateButtonTransition(task, pad->NewState.Triangle, pad->OldState.Triangle, 0x10);
    UpdateButtonTransition(task, pad->NewState.Circle, pad->OldState.Circle, 0x4);
    UpdateButtonTransition(task, pad->NewState.Cross, pad->OldState.Cross, 0x2);
    UpdateButtonTransition(task, pad->NewState.LeftShoulder1, pad->OldState.LeftShoulder1, 0x20);
    UpdateButtonTransition(task, pad->NewState.RightShoulder1, pad->OldState.RightShoulder1, 0x40);

    s16 stickX = CPad_GetLeftStickX(pad);
    s16 stickY = CPad_GetLeftStickY(pad);
    s16 oldStickX = MultiplayerFn_002875d0(pad);
    s16 oldStickY = MultiplayerFn_00287608(pad);

    MultiplayerFn_0032a130(state, (u32*)task, stickX, stickY, oldStickX, oldStickY, 0x10, 0x11, 0x12, 0x13);

    f32 axisX0 = (f32)stickX;
    f32 axisY0 = (f32)stickY;
    if (__builtin_fabsf(axisY0) < __builtin_fabsf(axisX0)) {
        axisY0 = 0.0f;
    } else {
        axisX0 = 0.0f;
    }

    f32 axisX1 = (f32)oldStickX;
    f32 axisY1 = (f32)oldStickY;
    if (__builtin_fabsf(axisY1) < __builtin_fabsf(axisX1)) {
        axisY1 = 0.0f;
    } else {
        axisX1 = 0.0f;
    }

    MultiplayerFn_0032a130(state, (u32*)task, (s32)axisX0, (s32)axisY0, (s32)axisX1, (s32)axisY1, 0xb, 0xc, 0xd, 0xe);

    CMatrix* camMat = &TheCamera.m_matrix;
    CVectorPad camForward = camMat->at;
    camForward.z = 0.0f;
    camForward.Normalise();

    CVectorPad camRight = camMat->right;
    camRight.z = 0.0f;
    camRight.Normalise();

    CVectorPad cameraOffset;
    cameraOffset.x = camForward.x * -(f32)stickY + camRight.x * -(f32)stickX;
    cameraOffset.y = camForward.y * -(f32)stickY + camRight.y * -(f32)stickX;
    cameraOffset.z = camForward.z * -(f32)stickY + camRight.z * -(f32)stickX;

    CObjectPlaceable placeable;
    placeable.m_bOwnsMatrix = 0;
    placeable.m_pMatrix = NULL;

    CMatrix* pedMat = &ped->m_matrix;
    placeable.m_matrix.right.x = pedMat->right.x;
    placeable.m_matrix.right.y = pedMat->up.x;
    placeable.m_matrix.right.z = pedMat->at.x;
    placeable.m_matrix.right.pad = 0.0f;
    placeable.m_matrix.up.x = pedMat->right.y;
    placeable.m_matrix.up.y = pedMat->up.y;
    placeable.m_matrix.up.z = pedMat->at.y;
    placeable.m_matrix.up.pad = 0.0f;
    placeable.m_matrix.at.x = pedMat->right.z;
    placeable.m_matrix.at.y = pedMat->up.z;
    placeable.m_matrix.at.z = pedMat->at.z;
    placeable.m_matrix.at.pad = 0.0f;
    placeable.m_matrix.pos.x = -(pedMat->right.x * pedMat->pos.x + pedMat->right.y * pedMat->pos.y + pedMat->right.z * pedMat->pos.z);
    placeable.m_matrix.pos.y = -(pedMat->up.x * pedMat->pos.x + pedMat->up.y * pedMat->pos.y + pedMat->up.z * pedMat->pos.z);
    placeable.m_matrix.pos.z = -(pedMat->at.x * pedMat->pos.x + pedMat->at.y * pedMat->pos.y + pedMat->at.z * pedMat->pos.z);
    placeable.m_matrix.pos.pad = 1.0f;

    CVectorPad localOffset = Multiply3x3(placeable.m_matrix, cameraOffset);

    f32 clipX = localOffset.x;
    if (clipX < -128.0f) {
        clipX = -128.0f;
    } else if (clipX > 127.0f) {
        clipX = 127.0f;
    }

    f32 clipY = localOffset.y;
    if (clipY < -128.0f) {
        clipY = -128.0f;
    } else if (clipY > 127.0f) {
        clipY = 127.0f;
    }

    MultiplayerFn_0032a130(state, (u32*)task, (s32)clipX, (s32)clipY,
                 (s32)state->m_nLastClipX, (s32)state->m_nLastClipY, 7, 8, 9, 10);

    task->m_fValue0C = clipX * 0.0078125f;
    task->m_fValue10 = clipY * 0.0078125f;
    state->m_nLastClipY = (s8)(s32)clipY;
    state->m_nLastClipX = (s8)(s32)clipX;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032a288);
#endif

#ifdef NON_MATCHING
extern "C" void ResetPedAnimActionToDefault(CPedAnimActionState* state, CPed* ped) __asm__("FUN_0032aa78");
void ResetPedAnimActionToDefault(CPedAnimActionState* state, CPed* ped) {
    CPedAnimTable* animTable = reinterpret_cast<CPedAnimTable*>(gMultiplayer_00481960);
    state->m_fAlpha = 255.0f;
    state->m_nCurrentGroup = animTable->m_nDefaultGroup;
    ResetPedAnimActionState(state, 0);
    CPedAnimGroupInfo* groupInfo = &animTable->m_pEntries[state->m_nCurrentGroup];
    u32 animSlot = (groupInfo->m_nFlags >> 0x15) & 0x1F;
    MultiplayerFn_00122cc0(state, ped, animSlot);
    MultiplayerFn_00121688(state, ped, 0, 0, 0, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032aa78);
#endif

#ifdef NON_MATCHING
extern "C" void FaceNearestTargetForPedAnim(void* unused, CPed* ped) __asm__("FUN_0032ab20");
void FaceNearestTargetForPedAnim(void* unused, CPed* ped) {
    (void)unused;
    CPedNearObject* bestObject = NULL;
    CPed* bestPed = NULL;
    f32 bestDistSq = 1.0e12f;
    CVector direction;
    direction.x = 0.0f;
    direction.y = 0.0f;
    direction.z = 0.0f;
    f32 cosThreshold = GameCos(15.0f);

    if (ped->m_nNumNearObjects != 0) {
        for (s32 i = 0; i < (s32)ped->m_nNumNearObjects; i++) {
            CPedNearObject* obj = ped->m_apNearObjects[i];
            CPedNearObjectState* state = obj->m_pState;
            if (state == NULL) {
                u32 id;
                __builtin_memcpy(&id, obj->m_nId, 4);
                u8 tmp;
                state = (CPedNearObjectState*)MultiplayerFn_0038e9f8(obj, &id, &tmp);
                obj->m_pState = state;
                obj->m_nUnk04 = tmp;
            }
            f32 dx = state->m_fPosX - ped->m_matrix.pos.x;
            f32 dy = state->m_fPosY - ped->m_matrix.pos.y;
            f32 dz = state->m_fPosZ - ped->m_matrix.pos.z;
            f32 distSq = dx * dx + dy * dy + dz * dz;
            if (distSq < 4.0f) {
                if (obj->m_pState == NULL) {
                    u32 id;
                    __builtin_memcpy(&id, obj->m_nId, 4);
                    u8 tmp;
                    obj->m_pState = (CPedNearObjectState*)MultiplayerFn_0038e9f8(obj, &id, &tmp);
                    obj->m_nUnk04 = tmp;
                }
                state = obj->m_pState;
                if (state->m_nType != ':') {
                    f32 inv = 1.0f / CVectorSqrt(distSq);
                    f32 nx = dx * inv;
                    f32 ny = dy * inv;
                    f32 nz = dz * inv;
                    f32 dot = nx * ped->m_matrix.up.x + ny * ped->m_matrix.up.y + nz * ped->m_matrix.up.z;
                    if (cosThreshold < dot && distSq < bestDistSq) {
                        bestDistSq = distSq;
                        bestObject = obj;
                        direction.x = nx;
                        direction.y = ny;
                        direction.z = nz;
                    }
                }
            }
        }
    }

    if (bestObject == NULL) {
        u32 count = ped->m_nNumNearPeds;
        if (count != 0) {
            for (u32 i = 0; i < count; i++) {
                CPed* other = ped->m_apNearPeds[i];
                f32 dx = other->m_matrix.pos.x - ped->m_matrix.pos.x;
                f32 dy = other->m_matrix.pos.y - ped->m_matrix.pos.y;
                f32 dz = other->m_matrix.pos.z - ped->m_matrix.pos.z;
                f32 distSq = dx * dx + dy * dy + dz * dz;
                if (distSq < 4.0f && other->m_nPedState != 0x3A) {
                    f32 inv = 1.0f / CVectorSqrt(distSq);
                    f32 nx = dx * inv;
                    f32 ny = dy * inv;
                    f32 nz = dz * inv;
                    f32 dot = nx * ped->m_matrix.up.x + ny * ped->m_matrix.up.y + nz * ped->m_matrix.up.z;
                    if (cosThreshold < dot && distSq < bestDistSq &&
                        (other->m_nPedFlags & 0x10000000000ULL) == 0) {
                        bestDistSq = distSq;
                        bestPed = other;
                        direction.x = nx;
                        direction.y = ny;
                        direction.z = nz;
                    }
                }
            }
        }
        if (bestPed == NULL) {
            return;
        }
    }

    f32 angle;
    if (-direction.x == 0.0f && direction.y == 0.0f) {
        angle = 0.0f;
    } else {
        angle = CVectorAtan2(-direction.x, direction.y);
    }
    angle = NormaliseAngle(angle);
    ped->m_fRotationDest = angle;
    ped->m_fRotationCur = angle;
    ped->SetHeading(angle);
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032ab20);
#endif

#ifdef NON_MATCHING
struct CPedAnimSubAction {
    u8 m_pad00[0x0C];
    u8 m_nActionId; // 0x0C
};

extern "C" void AdvancePedAnimSubAction(CPedAnimActionState* state, void* unused, CPed* ped) __asm__("FUN_0032af08");
void AdvancePedAnimSubAction(CPedAnimActionState* state, void* unused, CPed* ped) {
    (void)unused;
    typedef void (*SetSubActionFn)(CPedAnimActionState*, u32, CPed*, s32, s32, s32, s32);

    u32 index = 1;
    MultiplayerFn_00122f08(state, ped);

    CPedAnimTable* animTable = reinterpret_cast<CPedAnimTable*>(gMultiplayer_00481960);
    CPedAnimGroupInfo* groupInfo = &animTable->m_pEntries[state->m_nCurrentGroup];
    s32 groupInfoAddr = reinterpret_cast<s32>(groupInfo);
    s32 subActionCount = MultiplayerFn_001244f8(groupInfoAddr);
    u8 actionId = 0;

    while (true) {
        if (subActionCount <= static_cast<s32>(index)) {
            if (index == static_cast<u32>(MultiplayerFn_001244f8(groupInfoAddr))) {
                CPedAnimSubAction* subAction = static_cast<CPedAnimSubAction*>(MultiplayerFn_001244a0(groupInfoAddr, 0));
                index = 0;
                actionId = subAction->m_nActionId;
            }
            break;
        }
        if ((state->m_nField5C & (1u << (index & 0x1F))) != 0) {
            CPedAnimSubAction* subAction = static_cast<CPedAnimSubAction*>(MultiplayerFn_001244a0(groupInfoAddr, index));
            actionId = subAction->m_nActionId;
            break;
        }
        index++;
    }

    state->m_pCurrentSubAction = MultiplayerFn_001244a0(groupInfoAddr, index);
    UpdatePedAnimBlendFromTable(state, ped);
    SetSubActionFn setSubAction = *reinterpret_cast<SetSubActionFn*>(
        static_cast<u8*>(state->m_vtable) + 0x0C);
    setSubAction(state, actionId, ped, 4, 1, 0, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032af08);
#endif

#ifdef NON_MATCHING
s32 IsAnimValueInSlotRange(CMultiplayerAnimState* state, u8 value, const CMultiplayerAnimSubEntry* subEntry, s32 slot, s8* outOffset) {
    u8 baseAlpha = state->m_aSlotAlpha[slot];
    u32 baseOffset = baseAlpha;
    if (baseAlpha == 0xFF) {
        baseOffset = 0;
    }
    u32 end = (subEntry->m_nRangeEnd + baseOffset) % 0xFF;
    u32 start = (subEntry->m_nRangeStart + baseOffset) % 0xFF;
    u32 val = value;
    if (end < start) {
        if (val < end) {
            *outOffset = static_cast<s8>(value - static_cast<s8>(start) - 1);
            return 1;
        }
        if (val < start) {
            return 0;
        }
    } else {
        if (val < start) {
            return 0;
        }
        if (end <= val) {
            return 0;
        }
    }
    *outOffset = static_cast<s8>(value - static_cast<s8>(start));
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032b020);
#endif

#ifdef NON_MATCHING
void SetAnimClipSlotValue(CMultiplayerAnimState* state, u32 index, u32 value) {
    u16* slotPtr = &state->m_aClipSlots[index / 5];
    u32 shift = (index % 5) * 3;
    u32 mask = static_cast<u16>(7 << shift);
    *slotPtr = (*slotPtr & ~mask) | ((value & 0xFFFF) << shift);
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032b0c8);
#endif

#ifdef NON_MATCHING
u32 GetAnimClipSlotValue(const CMultiplayerAnimState* state, u32 index) __asm__("FUN_0032b120");
u32 GetAnimClipSlotValue(const CMultiplayerAnimState* state, u32 index) {
    u16 slot = state->m_aClipSlots[index / 5];
    u32 shift = (index % 5) * 3;
    return (slot >> shift) & 7;
}
#else
u32 GetAnimClipSlotValue(s32 param_1, u32 param_2) {
    u16* puVar2 = (u16*)((u8*)param_1 + (param_2 / 5) * 2);
    return (*(u16*)((u8*)puVar2 + 0x2C) >> ((param_2 % 5) * 3)) & 7;
}
#endif

#ifdef NON_MATCHING
u32 DoesAnimSubEntryMatchState(CMultiplayerAnimState* state, const CMultiplayerAnimSubEntry* subEntry, u32 stateValue) {
    (void)state;
    u32 masked = stateValue & 0xFFFF;
    if (subEntry->m_nId == 0x14) {
        return 1;
    }
    u32 expected;
    switch (subEntry->m_nType) {
        case 0:
            return masked == 1;
        case 1:
            return masked == 3;
        case 2:
            return masked == 5;
        case 3:
            return masked == 7;
        case 4:
            expected = 1;
            break;
        case 5:
            return masked == 0;
        case 6:
            return ((masked >> 2) ^ 1) & 1;
        case 7:
            expected = 7;
            break;
        default:
            return 0;
    }
    return (masked == expected || masked == 5) ? 1 : 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032b160);
#endif

#ifdef NON_MATCHING
s32 GetAnimSubEntryClipIndex(CMultiplayerAnimState* state, u32 slot, s32 subEntryIndex) {
    CMultiplayerAnimGroupConfig* config =
        reinterpret_cast<CMultiplayerAnimGroupConfig*>(gMultiplayer_00481960);
    s32 groupEntryAddr = reinterpret_cast<s32>(config->m_pEntries) + state->m_nAnimGroup * 0x40;
    s32 clipOffset = 0;
    for (u32 i = 1; i < slot; i++) {
        CMultiplayerAnimEntry* entry =
            static_cast<CMultiplayerAnimEntry*>(MultiplayerFn_001244a0(groupEntryAddr, i));
        clipOffset += entry->m_nSubEntryCount;
    }
    return clipOffset + subEntryIndex;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032b220);
#endif

#ifdef NON_MATCHING
void ClearAnimSlotClipState(CMultiplayerAnimState* state, u32 slot) {
    s32 baseIndex = GetAnimSubEntryClipIndex(state, slot, 0);
    CMultiplayerAnimGroupConfig* config =
        reinterpret_cast<CMultiplayerAnimGroupConfig*>(gMultiplayer_00481960);
    s32 groupEntryAddr = reinterpret_cast<s32>(config->m_pEntries) + state->m_nAnimGroup * 0x40;
    CMultiplayerAnimEntry* entry =
        static_cast<CMultiplayerAnimEntry*>(MultiplayerFn_001244a0(groupEntryAddr, slot));
    s32 subEntryCount = entry->m_nSubEntryCount;
    for (s32 i = 0; i < subEntryCount; i++) {
        SetAnimClipSlotValue(state, baseIndex + i, 0);
    }
    state->m_aSlotAlpha[slot] = 0xFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032b2b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 ProcessAnimSlot(CMultiplayerAnimState* state, s32 slot, u32 rawAlpha, void* animGroup,
                    CMultiplayerTaskFlags* taskFlags, CPed* ped, s32 isResetPass, u8 rawLastAnim) {
    CMultiplayerAnimEntry* entry =
        static_cast<CMultiplayerAnimEntry*>(MultiplayerFn_001244a0(reinterpret_cast<s32>(animGroup), slot));

    u32 alpha = rawAlpha & 0xFF;
    u32 lastAnim = rawLastAnim & 0xFF;
    u32 slotBit = 1u << (slot & 0x1F);

    if (isResetPass == 0 &&
        state->m_pInterface->m_pfnCheckEntry(state, animGroup, slot, ped) != 0) {
        ClearAnimSlotClipState(state, slot);

        CMultiplayerTaskFlags temp;
        temp.m_nFlags = 0;
        temp.m_nDisableMask = 0;
        temp.m_nEnableMask = taskFlags->m_nEnableMask;
        temp.m_fValue0C = 0.0f;
        temp.m_fValue10 = 0.0f;

        ProcessAnimSlot(state, slot, alpha, animGroup, &temp, ped, 1, lastAnim);
        state->m_nPlayedMask &= ~slotBit;
        return 0;
    }

    s32 skipSlotCheck = 0;
    if ((entry->m_nFlags & 0x10) == 0) {
        skipSlotCheck = (state->m_aSlotAlpha[slot] == 0xFF) ? 1 : 0;
    }

    s32 matchedCount = 0;
    s32 hasValidEntry = 0;
    s32 numSubEntries = entry->m_nSubEntryCount;

    for (s32 i = 0; i < numSubEntries; i++) {
        s32 baseIndex = GetAnimSubEntryClipIndex(state, slot, i);
        u32 stateValue = GetAnimClipSlotValue(reinterpret_cast<s32>(state), baseIndex);
        CMultiplayerAnimSubEntry* subEntry = &entry->m_pSubEntries[i];

        u32 alreadyMatched = DoesAnimSubEntryMatchState(state, subEntry, stateValue);

        s32 condAlpha = 0;
        s32 condLast = 0;
        if (skipSlotCheck == 0) {
            s8 outAlpha;
            s8 outLast;
            condAlpha = IsAnimValueInSlotRange(state, alpha, subEntry, slot, &outAlpha);
            condLast = IsAnimValueInSlotRange(state, lastAnim, subEntry, slot, &outLast);
        }

        s32 cond = condAlpha;
        if ((entry->m_nFlags & 0x30) == 0x20) {
            cond = 0;
            if (alreadyMatched == 0) {
                cond = (i == matchedCount) ? 1 : 0;
            } else if (i < numSubEntries - 1) {
                u32 nextValue = GetAnimClipSlotValue(reinterpret_cast<s32>(state), baseIndex + 1);
                cond = 1;
                if (DoesAnimSubEntryMatchState(state, &entry->m_pSubEntries[i + 1], nextValue) != 0) {
                    cond = 0;
                }
            }
        }

        s32 combinedCond = (i != 0) ? cond : 1;
        if (skipSlotCheck != 0) {
            cond = combinedCond;
        }

        if (isResetPass == 0 && i == 0) {
            if (cond == 0) {
                if (condLast != 0) {
                    state->m_nUnk60 |= slotBit;
                }
            } else if (condLast == 0 && (state->m_nUnk60 & slotBit) != 0) {
                if ((state->m_nPlayedMask & slotBit) == 0) {
                    if ((entry->m_nFlags & 0x20) == 0) {
                        ClearAnimSlotClipState(state, slot);

                        CMultiplayerTaskFlags temp;
                        temp.m_nFlags = 0;
                        temp.m_nDisableMask = 0;
                        temp.m_nEnableMask = taskFlags->m_nFlags |
                            (taskFlags->m_nEnableMask & ~taskFlags->m_nDisableMask);
                        temp.m_fValue0C = 0.0f;
                        temp.m_fValue10 = 0.0f;

                        ProcessAnimSlot(state, slot, alpha, animGroup, &temp, ped,
                                        1, lastAnim);
                        state->m_nUnk60 &= ~slotBit;
                        return ProcessAnimSlot(state, slot, alpha, animGroup, taskFlags,
                                               ped, 0, alpha);
                    }
                    return 0;
                }

                AdvancePedAnimSubAction(state, taskFlags, ped);

                CMultiplayerTaskFlags temp;
                temp.m_nFlags = 0;
                temp.m_nDisableMask = 0;
                temp.m_nEnableMask = taskFlags->m_nFlags |
                    (taskFlags->m_nEnableMask & ~taskFlags->m_nDisableMask);
                temp.m_fValue0C = 0.0f;
                temp.m_fValue10 = 0.0f;

                UpdateAnimState(state, &temp, ped, 1);
                UpdateAnimState(state, taskFlags, ped, 0);
                return 1;
            }
        }

        if (cond != 0) {
            if (matchedCount < i && (entry->m_nFlags & 0x30) == 0) {
                ClearAnimSlotClipState(state, slot);
                return 0;
            }

            hasValidEntry = 1;
            u32 resultCode = 0;
            u32 flagBit = 1u << (subEntry->m_nId & 0x1F);

            if ((taskFlags->m_nFlags & flagBit) != 0) {
                if ((stateValue & 1) != 0) {
                    resultCode = 2;
                }
            } else if ((taskFlags->m_nDisableMask & flagBit) != 0) {
                resultCode = 5;
            } else if ((taskFlags->m_nEnableMask & flagBit) != 0) {
                bool shouldPlay = true;
                if (i == 0) {
                    u8 type = subEntry->m_nType;
                    shouldPlay = (type < 2 || type == 4 || type == 5 ||
                                  (stateValue & 4) != 0);
                }
                if (shouldPlay) {
                    resultCode = 1;
                }
            }

            if (subEntry->m_nType == 5) {
                stateValue &= 0xFFFE;
            }

            if (isResetPass == 0 && (entry->m_nFlags & 0x10) == 0 && i == 0 &&
                stateValue != resultCode && state->m_aSlotAlpha[slot] == 0xFF) {
                state->m_aSlotAlpha[slot] = alpha;
            }

            stateValue = (stateValue | resultCode) & 0xFFFF;
            SetAnimClipSlotValue(state, baseIndex, stateValue);
        }

        if (isResetPass == 0) {
            if (DoesAnimSubEntryMatchState(state, subEntry, stateValue) != 0) {
                matchedCount++;
            }
            if (cond == 0 && condLast != 0 && i == numSubEntries - 1 &&
                matchedCount != numSubEntries && (entry->m_nFlags & 0x38) == 0x08) {
                ClearAnimSlotClipState(state, slot);
                return 0;
            }
        }
    }

    s32 result = 0;
    if (isResetPass == 0) {
        if (matchedCount == numSubEntries) {
            state->m_nPlayedMask |= slotBit;
            result = 0;
            if ((entry->m_nFlags & 0x08) != 0 &&
                ((entry->m_nFlags & 0x20) != 0 || hasValidEntry == 0)) {
                AdvancePedAnimSubAction(state, taskFlags, ped);

                if ((entry->m_nFlags & 0x20) == 0 ||
                    (state->m_nPlayedMask & (slotBit - 1)) != 0) {
                    CMultiplayerTaskFlags temp;
                    temp.m_nFlags = 0;
                    temp.m_nDisableMask = 0;
                    temp.m_nEnableMask = taskFlags->m_nFlags |
                        (taskFlags->m_nEnableMask & ~taskFlags->m_nDisableMask);
                    temp.m_fValue0C = 0.0f;
                    temp.m_fValue10 = 0.0f;

                    UpdateAnimState(state, &temp, ped, 1);
                    UpdateAnimState(state, taskFlags, ped, 0);
                    result = 1;
                } else {
                    CMultiplayerTaskFlags temp;
                    temp.m_nFlags = taskFlags->m_nFlags;
                    temp.m_nDisableMask = taskFlags->m_nDisableMask;
                    temp.m_nEnableMask = taskFlags->m_nEnableMask;
                    temp.m_fValue0C = 0.0f;
                    temp.m_fValue10 = 0.0f;

                    CMultiplayerAnimSubEntry* lastEntry =
                        &entry->m_pSubEntries[numSubEntries - 1];
                    u32 lastBit = 1u << (lastEntry->m_nId & 0x1F);
                    u8 type = lastEntry->m_nType;

                    if ((temp.m_nFlags & lastBit) == 0) {
                        if (type == 4 || type == 2 || type == 7) {
                            temp.m_nDisableMask &= ~lastBit;
                        }
                    }
                    if (type == 1 || type == 3) {
                        temp.m_nFlags &= ~lastBit;
                    }

                    UpdateAnimState(state, &temp, ped, 0);
                    result = 1;
                }
            }
        } else {
            state->m_nPlayedMask &= ~slotBit;
            result = 0;
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032b368);
#endif

#ifdef NON_MATCHING
u32 GetAnimSlotMode(CMultiplayerAnimState* state, void* ped) __asm__("FUN_0032bb80");
u32 GetAnimSlotMode(CMultiplayerAnimState* state, void* ped) {
    CEntity* entity = state->m_pEntity;
    CMultiplayerAnimGroupConfig* config = (CMultiplayerAnimGroupConfig*)gMultiplayer_00481960;
    CPedAnimGroupInfo* animEntry = (CPedAnimGroupInfo*)(config->m_pEntries + state->m_nAnimGroup * 0x40);
    if (entity == NULL) {
        return 5;
    }
    bool allowMode = true;
    if (entity->IsPed()) {
        s32 pedState = ((CPed*)entity)->m_nPedState;
        if (pedState == CPed::PED_DEAD || pedState == CPed::PED_DIE) {
            allowMode = false;
        }
    }
    u32 mode = (u32)(animEntry->m_nFlags >> 16) & 7;
    if (mode == 4) {
        if (MultiplayerFn_0023ad18(ped) == 0) {
            return 2;
        }
        allowMode = false;
    } else if (mode == 5) {
        allowMode = false;
    }
    return allowMode ? mode : 5;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032bb80);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void UpdateAnimState(CMultiplayerAnimState* state, CMultiplayerTaskFlags* taskFlags, CPed* ped, s32 isNested) __asm__("FUN_0032bc90");
void UpdateAnimState(CMultiplayerAnimState* state, CMultiplayerTaskFlags* taskFlags, CPed* ped, s32 isNested) {
    struct CAnimGroupSlotInfo {
        u8 m_pad00[0x0C];
        u8 m_nGroupId; // 0x0C
    };
    CMultiplayerAnimGroupConfig* config = (CMultiplayerAnimGroupConfig*)gMultiplayer_00481960;

    s32 initResult = 0;
    if (isNested == 0) {
        initResult = MultiplayerFn_00123ba8(taskFlags->m_fValue0C, taskFlags->m_fValue10, state, ped);
    }

    f32 blend = MultiplayerFn_00121ea8(state, ped);
    u8 alpha = (u8)(s32)(blend * 254.0f);
    u8* animEntry = config->m_pEntries + state->m_nAnimGroup * 0x40;

    if (isNested == 0 && initResult != 0) {
        s32 handled = state->m_pInterface->m_pfnCheckEntry(state, animEntry, 0, ped) != 0;
        CAnimGroupSlotInfo* slotInfo = (CAnimGroupSlotInfo*)MultiplayerFn_001244a0((s32)animEntry, 0);
        u8 entryGroup = slotInfo->m_nGroupId;

        if (state->m_nAnimGroup == entryGroup || handled != 0) {
            u32 savedClipFlags[12];
            if (handled == 0) {
                for (s32 i = 0; i < 12; i++) {
                    savedClipFlags[i] = state->m_aClipFlags[i];
                }
                UpdatePedAnimBlendFromTable(state, ped);
                ResetPedAnimActionState(state, 0);
            } else {
                state->m_pInterface->m_pfnPlayAnim(state, config->m_nDefaultAnimA,
                                                   ped, 0, 1, 0, 0);
                ResetPedAnimActionState(state, 0);
                for (s32 i = 0; i < 12; i++) {
                    savedClipFlags[i] = state->m_aClipFlags[i];
                }
            }

            state->m_pInterface->m_pfnPlayAnim(state, state->m_nAnimGroup,
                                               ped, 4, 1, 0, 0);

            CMultiplayerTaskFlags tempFlags;
            tempFlags.m_nFlags = 0;
            tempFlags.m_nDisableMask = 0;
            tempFlags.m_nEnableMask = taskFlags->m_nFlags
                | (taskFlags->m_nEnableMask & ~taskFlags->m_nDisableMask);
            tempFlags.m_fValue0C = 0.0f;
            tempFlags.m_fValue10 = 0.0f;

            UpdateAnimState(state, &tempFlags, ped, 1);
            for (s32 i = 0; i < 12; i++) {
                state->m_aClipFlags[i] = savedClipFlags[i];
            }
            UpdateAnimState(state, taskFlags, ped, 0);
            volatile u8 keepAlive = state->m_nLastAnim;
            (void)keepAlive;
            return;
        } else {
            s32 resetResult = ((s32 (*)(CMultiplayerAnimState*, CMultiplayerTaskFlags*, CPed*))AdvancePedAnimSubAction)(
                state, taskFlags, ped);
            if (resetResult != 0) {
                UpdateAnimState(state, taskFlags, ped, 0);
            }
            return;
        }
    } else {
        bool shouldUpdate = true;
        if (MultiplayerFn_0023ad18(ped) == 0) {
            if (config->m_nDefaultAnimA == state->m_pInterface->m_pfnGetType(state) ||
                config->m_nDefaultAnimB == state->m_pInterface->m_pfnGetType(state)) {
                shouldUpdate = false;
            }
        }

        if (isNested == 0 && shouldUpdate) {
            CEntity* entity = state->m_pEntity;
            if (entity != NULL) {
                CVectorPad pos;
                if (entity->IsPed()) {
                    CPed_TransformToNode(entity, &pos, 2);
                } else {
                    pos = entity->m_matrix.pos;
                }
                s32 animValue = state->m_pInterface->m_pfnGetAnimValue(state, ped);
                MultiplayerFn_00123258(state, ped, &pos, animValue);
            }
        }

        if (state->m_nLastAnim == 0xFF) {
            state->m_nLastAnim = alpha;
        }

        s32 count = MultiplayerFn_001244f8((s32)animEntry);
        if (count < 2) {
            state->m_nLastAnim = alpha;
        } else {
            s32 i;
            for (i = 1; i < count; i++) {
                if (ProcessAnimSlot(state, i, alpha, animEntry, taskFlags,
                                    ped, isNested, state->m_nLastAnim) != 0) {
                    break;
                }
            }
            if (i >= count) {
                state->m_nLastAnim = alpha;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032bc90);
#endif
INCLUDE_ASM("asm/nonmatchings/multiplayer", func_0032C128);

#ifdef NON_MATCHING
void UpdatePedAnimBlendFromTable(CPedAnimActionState* state, void* ped) __asm__("FUN_0032c130");
void UpdatePedAnimBlendFromTable(CPedAnimActionState* state, void* ped) {
    typedef s32 (*GetGroupFn)(CPedAnimActionState*);
    GetGroupFn getGroup = *reinterpret_cast<GetGroupFn*>(
        static_cast<u8*>(state->m_vtable) + 0x08);
    s32 groupId = getGroup(state);

    CPedAnimTable* animTable = reinterpret_cast<CPedAnimTable*>(gMultiplayer_00481960);
    struct AnimBlendEntry {
        u32 m_nUnk00;
        f32 m_fBlendValue;
        u8 m_pad08[0x18];
    };
    AnimBlendEntry entry = *reinterpret_cast<AnimBlendEntry*>(
        MultiplayerFn_00120d50(reinterpret_cast<s32>(&animTable->m_pEntries[groupId]), ped));
    MultiplayerFn_00123600(entry.m_fBlendValue, state);
}
#else
void UpdatePedAnimBlendFromTable(void* param_1, void* param_2) {
    typedef s32 (*Fn8)(void*);
    s32 iVar1 = (*(Fn8)(*(s32*)(*(s32*)((s32)param_1 + 0x28) + 8)))(param_1);
    struct AnimEntry32 { u64 d[4]; };
    AnimEntry32 entry = *(AnimEntry32*)MultiplayerFn_00120d50(*(s32*)(gMultiplayer_00481960 + 8) + iVar1 * 0x40, param_2);
    MultiplayerFn_00123600(*(f32*)((u8*)&entry + 4), param_1);
}
#endif

#ifdef NON_MATCHING
struct CMultiplayerAnimGlobalConfig {
    u8 m_pad00[0x22];
    u8 m_nGroupId22;
    u8 m_nGroupId23;
    u8 m_nGroupId24;
    u8 m_nGroupId25;
};

struct CMultiplayerAnimClipHeader {
    u8 m_pad00[0x0C];
    u8 m_nGroupId;
};

s32 ResolveAnimBlendOverride(void* animCtx, s32 groupIndex, s32 clipIndex, void* entity) __asm__("FUN_0032c1b0");
s32 ResolveAnimBlendOverride(void* animCtx, s32 groupIndex, s32 clipIndex, void* entity) {
    CMultiplayerAnimClipHeader* clipHeader =
        reinterpret_cast<CMultiplayerAnimClipHeader*>(MultiplayerFn_001244a0(groupIndex, clipIndex));
    CMultiplayerAnimGlobalConfig* config =
        reinterpret_cast<CMultiplayerAnimGlobalConfig*>(gMultiplayer_00481960);
    u8 groupId = clipHeader->m_nGroupId;
    if ((groupId == config->m_nGroupId23 || groupId == config->m_nGroupId22 ||
         groupId == config->m_nGroupId24 || groupId == config->m_nGroupId25) &&
        IsPedPlayer(entity) != 0 && MultiplayerFn_0023ad18(entity) == 0) {
        return 0xC;
    }
    return MultiplayerFn_00123d88(animCtx, reinterpret_cast<void*>(groupIndex),
                        reinterpret_cast<void*>(clipIndex), entity);
}
#else
s32 ResolveAnimBlendOverride(void* param_1, s32 param_2, s32 param_3, void* param_4) {
    s32 iVar2 = (s32)MultiplayerFn_001244a0(param_2, param_3);
    u8 cVar1 = *(u8*)(iVar2 + 0xC);
    if ((cVar1 == *(u8*)(gMultiplayer_00481960 + 0x23) || cVar1 == *(u8*)(gMultiplayer_00481960 + 0x22) ||
         cVar1 == *(u8*)(gMultiplayer_00481960 + 0x24) || cVar1 == *(u8*)(gMultiplayer_00481960 + 0x25)) &&
        IsPedPlayer(param_4) != 0 && MultiplayerFn_0023ad18(param_4) == 0) {
        return 0xC;
    }
    return MultiplayerFn_00123d88(param_1, (void*)param_2, (void*)param_3, param_4);
}
#endif

#ifdef NON_MATCHING
void ResetMultiplayerAnimState(void* animState) __asm__("FUN_0032c278");
void ResetMultiplayerAnimState(void* animState) {
    ResetPedAnimActionState(animState, 0);
}
#else
void ResetMultiplayerAnimState(void* param_1) {
    ResetPedAnimActionState(param_1, 0);
}
#endif

#ifdef NON_MATCHING
struct CMultiplayerAnimChildFlags {
    u8 m_pad00[0x08];
    u32 m_nFlags;
};

struct CMultiplayerAnimNode {
    u8 m_pad00[0x04];
    CMultiplayerAnimChildFlags* m_pChild;
};

void MarkAnimNodeDirtyFlags(CMultiplayerAnimNode* node) __asm__("FUN_0032c298");
void MarkAnimNodeDirtyFlags(CMultiplayerAnimNode* node) {
    CMultiplayerAnimChildFlags* child = node->m_pChild;
    if (child != NULL) {
        child->m_nFlags |= 2;
        node->m_pChild->m_nFlags |= 8;
        node->m_pChild->m_nFlags |= 4;
    }
}
#else
void MarkAnimNodeDirtyFlags(s32 param_1) {
    s32 iVar1 = *(s32*)(param_1 + 4);
    if (iVar1 != 0) {
        *(u32*)(iVar1 + 8) |= 2;
        *(u32*)(*(s32*)(param_1 + 4) + 8) |= 8;
        *(u32*)(*(s32*)(param_1 + 4) + 8) |= 4;
    }
}
#endif

#ifdef NON_MATCHING
s32 ScriptSetEntityFlag40(CRunningScript* script) __asm__("FUN_0032c2d8");
s32 ScriptSetEntityFlag40(CRunningScript* script) {
    CRunningScript_CollectParameters(script, (s32)&script->m_nIp, 2, ScriptParams);
    CPed* ped = (CPed*)CPedPool_GetAt(ms_pPedPool, ScriptParams[0]);
    if (ScriptParams[1] != 0) {
        ped->m_nPedFlags2 |= 0x40ULL;
    } else {
        ped->m_nPedFlags2 &= ~0x40ULL;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032c2d8);
#endif

#ifdef NON_MATCHING
s32 ScriptSetEntityTarget(CRunningScript* script) __asm__("FUN_0032c358");
s32 ScriptSetEntityTarget(CRunningScript* script) {
    struct CEntityControllerVtbl {
        u8 pad00[0x18];
        void (*m_pfnSetTarget)(void*, CEntity*, void*, s32); // 0x18
    };
    struct CEntityController {
        u8 pad00[0x28];
        CEntityControllerVtbl* m_vtable; // 0x28
    };
    typedef CEntityController* (*GetControllerFn)(CEntity*);

    CRunningScript_CollectParameters(script, (s32)&script->m_nIp, 2, ScriptParams);
    CEntity* entity = (CEntity*)CPedPool_GetAt(ms_pPedPool, ScriptParams[0]);
    void* target = (*(f32*)&ScriptParams[1] == -1.0f) ? NULL : CPedPool_GetAt(ms_pPedPool, ScriptParams[1]);
    CEntityController* controller = ((GetControllerFn)((void**)entity->m_vtable)[0x70 / 4])(entity);
    controller->m_vtable->m_pfnSetTarget(controller, entity, target, 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032c358);
#endif

#ifdef NON_MATCHING
s32 ScriptCheckEntityState11(CRunningScript* script) __asm__("FUN_0032c438");
s32 ScriptCheckEntityState11(CRunningScript* script) {
    struct CEntityState {
        u8 pad00[0x8C4];
        s32 m_nState; // 0x8C4
    };

    CRunningScript_CollectParameters(script, (s32)&script->m_nIp, 1, ScriptParams);
    CEntityState* entity = (CEntityState*)CPedPool_GetAt(ms_pPedPool, ScriptParams[0]);
    bool matches = (entity != NULL) && (entity->m_nState == 0x11);
    script->UpdateCompareFlag(matches);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032c438);
#endif

#ifdef NON_MATCHING
s32 ScriptCheckEntityFlag9Ped(CRunningScript* script) __asm__("FUN_0032c518");
s32 ScriptCheckEntityFlag9Ped(CRunningScript* script) {
    struct CEntityController {
        u8 pad00[0x08];
        u32 m_nFlags;      // 0x08
        CEntity* m_pTarget; // 0x0C
    };
    typedef CEntityController* (*GetControllerFn)(CEntity*);

    CRunningScript_CollectParameters(script, (s32)&script->m_nIp, 1, ScriptParams);
    CEntity* entity = (CEntity*)CPedPool_GetAt(ms_pPedPool, ScriptParams[0]);
    bool matches = false;
    if (entity != NULL) {
        GetControllerFn getController = (GetControllerFn)((void**)entity->m_vtable)[0x70 / 4];
        CEntityController* controller = getController(entity);
        if ((controller->m_nFlags >> 9) & 1) {
            controller = getController(entity);
            if (controller->m_pTarget != NULL) {
                controller = getController(entity);
                if (controller->m_pTarget->IsPed()) {
                    matches = true;
                }
            }
        }
    }
    script->UpdateCompareFlag(matches);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032c518);
#endif

#ifdef NON_MATCHING
s32 ScriptCheckEntityFlag10Ped(CRunningScript* script) __asm__("FUN_0032c670");
s32 ScriptCheckEntityFlag10Ped(CRunningScript* script) {
    struct CEntityController {
        u8 pad00[0x08];
        u32 m_nFlags;       // 0x08
        CEntity* m_pTarget; // 0x0C
    };
    typedef CEntityController* (*GetControllerFn)(CEntity*);

    CRunningScript_CollectParameters(script, (s32)&script->m_nIp, 1, ScriptParams);
    CEntity* entity = (CEntity*)CPedPool_GetAt(ms_pPedPool, ScriptParams[0]);
    bool matches = false;
    if (entity != NULL) {
        GetControllerFn getController = (GetControllerFn)((void**)entity->m_vtable)[0x70 / 4];
        CEntityController* controller = getController(entity);
        if ((controller->m_nFlags >> 10) & 1) {
            controller = getController(entity);
            if (controller->m_pTarget != NULL) {
                controller = getController(entity);
                if (controller->m_pTarget->IsPed()) {
                    matches = true;
                }
            }
        }
    }
    script->UpdateCompareFlag(matches);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032c670);
#endif

#ifdef NON_MATCHING
s32* FindStreamBuffer(s32 streamId) __asm__("FUN_0032c7c8");
s32* FindStreamBuffer(s32 streamId) {
    s32* entry = gMultiplayer_006EE468;
    for (s32 i = 0; i < 0x20; i++) {
        if (*entry == streamId) {
            return entry;
        }
        entry += 0x85;
    }
    return gMultiplayer_006EE468;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032c7c8);
#endif

#ifdef NON_MATCHING
void InitStreamBuffer(s32 streamId) __asm__("FUN_0032c800");
void InitStreamBuffer(s32 streamId) {
    StreamBuffer* streams = (StreamBuffer*)gMultiplayer_006EE468;
    for (s32 i = 0; i < 0x20; i++) {
        StreamBuffer* stream = &streams[i];
        if (stream->m_nStreamIndex == 0) {
            s32 handle = streamId - 1;
            stream->m_nStreamIndex = streamId;
            stream->m_nHandle = handle;
            stream->m_nPos = 0;
            stream->m_nEnd = MultiplayerFn_0046c138(handle, 0, 2);
            MultiplayerFn_0046c138(stream->m_nHandle, 0, 0);
            stream->m_bRefill = 1;
            return;
        }
    }
}
#else
void InitStreamBuffer(s32 param_1) {
    s32* piVar2 = gMultiplayer_006EE468;
    for (s32 i = 0; i != 0x20; i++) {
        if (*piVar2 == 0) {
            *piVar2 = param_1;
            piVar2[1] = param_1 - 1;
            piVar2[2] = 0;
            piVar2[3] = MultiplayerFn_0046c138(param_1 - 1, 0, 2);
            MultiplayerFn_0046c138(piVar2[1], 0, 0);
            piVar2[4] = 1;
            return;
        }
        piVar2 += 0x85;
    }
}
#endif

#ifdef NON_MATCHING
s32 MultiplayerFn_0032c890(const char* pathIn, const char* mode) {
    if (gMultiplayer_00488768 == 0) {
        MultiplayerFn_0046a530(0);
        MultiplayerFn_0046cea0();
        MultiplayerFn_0046bcf8();
        gMultiplayer_00488768 = 1;
    }
    if (MultiplayerFn_00462178(mode, gMultiplayer_004B7D48) != 0) {
        __asm__("break 0");
    }

    u32 flags = 0;
    if (strchr(mode, 'w') != 0) {
        flags = 0x602;
    }
    if (strchr(mode, 'r') != 0) {
        flags = 1;
    }

    char path[1024];
    const char* openPath = pathIn;
    if (MultiplayerFn_00462178(pathIn, gMultiplayer_004B7D50) != 0) {
        const char* runData = MultiplayerFn_00462178(pathIn, gMultiplayer_004B7D58);
        if (runData == 0) {
            StrCpy(path, pathIn);
        } else {
            FormatString((u8*)path, gMultiplayer_004B7D60, runData + 7);
        }
        strcat(path, gMultiplayer_004B7D40);
        for (char* p = path + 7; *p != '\0'; p++) {
            char c = *p;
            if ((gMultiplayer_004CB271[(s32)c] & 2) != 0) {
                c -= 0x20;
            }
            if (c == '/') {
                c = '\\';
            }
            *p = c;
        }
        openPath = path;
    }

    s32 fd = MultiplayerFn_0046bd30(openPath, flags);
    if (fd < 0) {
        return 0;
    }
    s32 streamId = fd + 1;
    gMultiplayer_006EE460++;
    InitStreamBuffer(streamId);
    return streamId;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032c890);
#endif

#ifdef NON_MATCHING
s32 CloseStreamBuffer(s32 streamId) __asm__("FUN_0032ca40");
s32 CloseStreamBuffer(s32 streamId) {
    StreamBuffer* stream = (StreamBuffer*)FindStreamBuffer(streamId);
    gMultiplayer_006EE460--;
    MultiplayerFn_0046bfc0(stream->m_nHandle);
    ZeroMemory(stream, 0, 0x214);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032ca40);
#endif

#ifdef NON_MATCHING
u32 ReadStreamBuffer(void* dstBase, s32 count, s32 elemSize, s32 streamId) __asm__("FUN_0032ca98");
u32 ReadStreamBuffer(void* dstBase, s32 count, s32 elemSize, s32 streamId) {
    StreamBuffer* stream = (StreamBuffer*)FindStreamBuffer(streamId);
    u32 startPos = stream->m_nPos;
    u32 endPos = startPos + (u32)(count * elemSize);
    if (endPos > stream->m_nEnd) {
        endPos = stream->m_nEnd;
    }
    u32 remaining = endPos - startPos;
    u8* dst = (u8*)dstBase;

    if (stream->m_bRefill != 0) {
        stream->m_bRefill = 0;
        MultiplayerFn_0046c378(stream->m_nHandle, stream->m_Buffer, 0x200);
    }

    if ((startPos >> 9) != (endPos >> 9)) {
        u32 offsetInBlock = startPos & 0x1FF;
        u32 chunk = 0x200 - offsetInBlock;
        if (remaining < chunk) {
            chunk = remaining;
        }
        remaining -= chunk;
        MemCpy(dst, stream->m_Buffer + offsetInBlock, chunk);
        dst += chunk;
        stream->m_nPos += chunk;

        u32 fullBlocks = remaining >> 9;
        if (fullBlocks != 0) {
            u32 fullSize = fullBlocks * 0x200;
            MultiplayerFn_0046c378(stream->m_nHandle, dst, fullSize);
            dst += fullSize;
            remaining -= fullSize;
            stream->m_nPos += fullSize;
        }
        if (remaining != 0) {
            MultiplayerFn_0046c378(stream->m_nHandle, stream->m_Buffer, 0x200);
        }
    }

    MemCpy(dst, stream->m_Buffer + (stream->m_nPos & 0x1FF), remaining);
    stream->m_nPos += remaining;
    if ((stream->m_nPos & 0x1FF) == 0) {
        stream->m_bRefill = 1;
    }
    return stream->m_nPos - startPos;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032ca98);
#endif

#ifdef NON_MATCHING
u32 MultiplayerFn_0032cc08(s32 param_1, u32 param_2, s32 param_3) {
    s32* iVar1 = FindStreamBuffer(param_1);
    if (param_3 == 1) {
        param_2 += iVar1[2];
    } else if (param_3 == 2) {
        __asm__("break 0");
    } else if (param_3 != 0) {
        __asm__("break 0");
    }
    iVar1[2] = param_2 & 0xFFFFFE00;
    MultiplayerFn_0046c138(iVar1[1], param_2 & 0xFFFFFE00, 0);
    iVar1[2] = param_2;
    iVar1[4] = 1;
    return param_2;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032cc08);
#endif

INCLUDE_ASM("asm/nonmatchings/multiplayer", func_0032CCC8);

#ifdef NON_MATCHING
s32 IsStreamBufferAtEnd(s32 streamId) __asm__("FUN_0032ccd8");
s32 IsStreamBufferAtEnd(s32 streamId) {
    StreamBuffer* stream = (StreamBuffer*)FindStreamBuffer(streamId);
    return stream->m_nPos == stream->m_nEnd;
}
#else
s32 IsStreamBufferAtEnd(s32 param_1) {
    s32* iVar1 = FindStreamBuffer(param_1);
    return iVar1[2] == iVar1[3];
}
#endif

__asm__(".balign 8\n");
s32 MultiplayerFn_0032cd08(void) {
    __asm__("break 0");
    return 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/multiplayer", func_0032CD18);

void MultiplayerFn_0032cd20(void) {
    u32 auStack_20[4];
    if (gMultiplayer_0048876C != 0) {
        SetRGBA(auStack_20, 0xFF, 0xFF, 0xFF, 0xFF);
        DrawScreenOverlayBorder(auStack_20[0]);
    }
}

#ifdef NON_MATCHING
// Draw the rounded rectangular screen-overlay border with a tinted colour.
void DrawScreenOverlayBorder(u32 color) __asm__("FUN_0032cd60");
void DrawScreenOverlayBorder(u32 color) {
    s32 fbAddr = WaterLevel_GetCurrentDisplayXOffset();
    WaterLevel_GetCurrentDisplayXOffset();
    u32 width = WaterLevel_GetDisplayWidth();
    u32 height = WaterLevel_GetDisplayHeight();
    u32 psm = WaterLevel_GetDisplayField58();
    s32 zbp = WaterLevel_GetDisplayXOffset();
    u32 zpsm = WaterLevel_GetDisplayFlags();

    Timer2_SetZBuffer(0, zbp << 0xB, zpsm, 1);

    u32 tw = 0;
    if (width > 1) {
        for (tw = 1; (1u << tw) < width; tw++) {
        }
    }
    u32 widthBlocks = width >> 5;
    u32 th = 0;
    if (height > 1) {
        for (th = 1; (1u << th) < height; th++) {
        }
    }

    MultiplayerFn_002f6968(0, psm, width >> 6, tw, th, 0, (u32)(fbAddr << 0xB));
    MultiplayerFn_00317e80(GsState, 1, 1, 0, width - 1, 0, height - 1);

    s32 idx = GsRegQueueCount;
    gMultiplayer_00729510[idx].reg = 0x47;
    gMultiplayer_00729510[idx].val = 0x50003;
    gMultiplayer_00729510[idx + 1].reg = 0;
    gMultiplayer_00729510[idx + 1].val = 0x11C;
    GsRegQueueCount = idx + 2;

    MultiplayerFn_002f6e68(0, 0);
    MultiplayerFn_002f6ee0(0, 0);
    Timer2_FlushTexGsRegs();

    s32 numStrips = static_cast<s32>(widthBlocks) + 1;
    struct GsPacketBuffer {
        u8 m_pad00[0x18];
        u64* m_pCursor;
    };
    struct GsPacketHeader {
        u64 m_dmaTag;
        u32 m_nop;
        u32 m_direct;
        u64 m_gifTag;
        u64 m_adReg;
    };
    GsPacketBuffer* gfxBuf = reinterpret_cast<GsPacketBuffer*>(GsBuffer);
    u64* oldPtr = gfxBuf->m_pCursor;
    u32 space = GsBuffer_GetFreeSpace(GsBuffer);
    u64* dst = NULL;
    if (static_cast<u32>(numStrips * 0x60 + 0x20) <= space) {
        gfxBuf->m_pCursor = oldPtr + numStrips * 0xC + 4;
        dst = oldPtr;
    }

    GsPacketHeader* header = reinterpret_cast<GsPacketHeader*>(dst);
    u32 headerCount = numStrips * 6 + 1;
    header->m_direct = headerCount | 0x51000000;
    header->m_dmaTag = static_cast<u64>(headerCount) | 0x10000000ULL;
    header->m_gifTag = static_cast<u64>(static_cast<u32>(numStrips * 6)) | 0x1000000000008000ULL;
    header->m_adReg = 0xE;
    header->m_nop = 0;

    u32 r = (color & 0xFF) >> 1;
    u32 g = ((color >> 8) & 0xFF) >> 1;
    u32 b = ((color >> 16) & 0xFF) >> 1;
    u64 packedColor = (u64)r | ((u64)g << 8) | ((u64)b << 16);

    s32 centerY = 0x800 - (s32)(height >> 1);
    u32 edgeX = (0x800 - (width >> 1)) * 0x10;
    f32 v = (f32)gMultiplayer_00488778;
    f32 vStep = (f32)gMultiplayer_00488770 / (f32)(width >> 5) + 512.0f;
    u32 texBase = gMultiplayer_0048877C;
    u64 texU = (u64)texBase;
    u32 texV = texBase + height * 0x10 + gMultiplayer_00488774;

    u64* p = dst + 4;
    u32 i = 0;
    do {
        p[1] = 3;
        i++;
        p[4] = ((u64)(u32)(centerY * 0x10) << 16) | edgeX;
        p[10] = ((u64)(u32)((centerY + (s32)height) * 0x10) << 16) | edgeX;
        p[6] = ((u64)texV << 16) | (u64)(u32)(s32)v;
        p[0] = (texU << 16) | (u64)(u32)(s32)v;
        edgeX += 0x200;
        p[3] = 1;
        v = v + vStep;
        p[2] = packedColor;
        p[5] = 5;
        p[7] = 3;
        p[9] = 1;
        p[8] = packedColor;
        p[11] = 5;
        p += 0xC;
    } while (i <= widthBlocks);

    Timer2_FlushTexGsRegs();
    MultiplayerFn_002f9ce8();
    Timer2_SetZBuffer(0, zbp << 0xB, zpsm, 0);

    idx = GsRegQueueCount;
    gMultiplayer_00729510[idx].reg = 0x47;
    gMultiplayer_00729510[idx].val = 0x50003;
    gMultiplayer_00729510[idx + 1].reg = 0;
    gMultiplayer_00729510[idx + 1].val = 0x15C;
    GsRegQueueCount = idx + 2;

    MultiplayerFn_002f6e68(0, 5);
    MultiplayerFn_002f6ee0(0, 1);
    GsState_SetFlags(GsState, 0, 0);
    Timer2_FlushTexGsRegs();
    MultiplayerFn_002f9ce8();
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032cd60);
#endif
#ifdef NON_MATCHING
void BeginScreenBlurPass(s32 srcTexAddr, s32 dstFbAddr, u32 width, s32 height,
                         s32 tw, s32 th, u32 psm, s32 unused) __asm__("FUN_0032d258");
void BeginScreenBlurPass(s32 srcTexAddr, s32 dstFbAddr, u32 width, s32 height,
                         s32 tw, s32 th, u32 psm, s32 unused) {
    (void)unused;

    MultiplayerFn_002f71a0(0, dstFbAddr, width, (u32)height, psm, 0);

    u32 x = 0x800 - (width >> 1);
    u32 y = 0x800 - ((u32)height >> 1);

    s32 idx = GsRegQueueCount;
    gMultiplayer_00729510[idx].val = ((u64)(u32)(y * 0x10) << 32) | (u32)(x * 0x10);
    gMultiplayer_00729510[idx].reg = 0x18;
    gMultiplayer_00729510[idx + 1].val = ((u64)(u32)height << 48) | ((u64)width << 16);
    gMultiplayer_00729510[idx + 1].reg = 0x40;
    gMultiplayer_00729510[idx + 2].val = 0xFFFFFF80000000A8ULL;
    gMultiplayer_00729510[idx + 2].reg = 0x42;
    GsRegQueueCount = idx + 3;

    Timer2_FlushTexGsRegs();
    MultiplayerFn_00266738(width, (u32)height, 0x80, 0, 0, 0, x, y);
    Timer2_FlushTexGsRegs();

    idx = GsRegQueueCount;
    gMultiplayer_00729510[idx].val = 0x30003;
    gMultiplayer_00729510[idx].reg = 0x47;
    gMultiplayer_00729510[idx + 1].val = 0x5C;
    gMultiplayer_00729510[idx + 1].reg = 0;
    gMultiplayer_00729510[idx + 2].val = 0xFFFFFF8000000068ULL;
    gMultiplayer_00729510[idx + 2].reg = 0x42;
    GsRegQueueCount = idx + 3;

    MultiplayerFn_002f6968(0, psm, width >> 6, (u32)tw, (u32)th, 0, (u32)srcTexAddr);
    GsState_SetFlags(GsState, 1, 1);
    MultiplayerFn_002f6e68(0, 0);
    MultiplayerFn_002f6ee0(0, 0);
    Timer2_FlushTexGsRegs();
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032d258);
#endif
struct GsDmaBuffer {
    u8 m_pad00[0x18];
    u64* m_pCursor;
};

struct GsDirectPacketHeader {
    u64 m_nDmaTag;
    u32 m_nVifNop;
    u32 m_nVifDirect;
    u64 m_nGifTagLo;
    u64 m_nGifTagHi;
};

struct GsBlurStripVert {
    u64 m_nSt;
    u64 m_nStReg;
    u64 m_nRgbaq;
    u64 m_nRgbaqReg;
    u64 m_nXyz2;
    u64 m_nXyz2Reg;
};

struct GsBlurStripPair {
    GsBlurStripVert m_top;
    GsBlurStripVert m_bottom;
};

struct GsUvStripVert {
    u64 m_nUv;
    u64 m_nUvReg;
    u64 m_nRgbaq;
    u64 m_nRgbaqReg;
    u64 m_nXyz2;
    u64 m_nXyz2Reg;
};

struct GsUvStripPair {
    GsUvStripVert m_top;
    GsUvStripVert m_bottom;
};

#ifdef NON_MATCHING
void DrawScreenBlurStrips(u32 width, u32 height, s32 xOff, s32 yOff, u32 colour) __asm__("FUN_0032d480");
void DrawScreenBlurStrips(u32 width, u32 height, s32 xOff, s32 yOff, u32 colour) {
    GsDmaBuffer* dmaBuf = reinterpret_cast<GsDmaBuffer*>(GsBuffer);
    u64* oldPtr = dmaBuf->m_pCursor;
    s32 stripCount = (width >> 5) + 1;
    u32 availableSpace = GsBuffer_GetFreeSpace(dmaBuf);
    GsDirectPacketHeader* header = NULL;
    if ((u32)(stripCount * 0x60 + 0x20) <= availableSpace) {
        dmaBuf->m_pCursor = oldPtr + stripCount * 12 + 4;
        header = reinterpret_cast<GsDirectPacketHeader*>(oldPtr);
    }

    u32 headerCount = stripCount * 6 + 1;
    s32 centerY = 0x800 - (height >> 1);
    header->m_nDmaTag = (u64)headerCount | 0x10000000ULL;
    header->m_nVifNop = 0;
    header->m_nVifDirect = headerCount | 0x51000000;
    header->m_nGifTagLo = (u64)(stripCount * 6) | 0x1000000000008000ULL;
    header->m_nGifTagHi = 0xE;

    GsBlurStripPair* strip = reinterpret_cast<GsBlurStripPair*>(header + 1);
    f32 texCoordX = (f32)(xOff + 8);
    colour &= 0xFF;
    u64 rgbaq = ((u64)colour << 16) | 0x3F80000080000000ULL | ((u64)colour << 8) | (u64)colour;

    u32 screenX = (0x800 - (width >> 1)) * 0x10;
    u32 stripIdx = 0;
    do {
        f32 stU = texCoordX / ((f32)width * 16.0f);
        f32 fHeightTop = (f32)height;
        f32 fHeightBottom = (f32)height;
        u64 posX = (u64)screenX;
        stripIdx++;
        screenX += 0x200;
        texCoordX += 512.0f;

        union {
            struct { f32 u; f32 v; } f;
            u64 bits;
        } stPair;

        stPair.f.u = stU;
        stPair.f.v = (f32)(yOff + 8) / (fHeightTop * 16.0f);
        strip->m_top.m_nSt = stPair.bits;
        strip->m_top.m_nStReg = 2;
        strip->m_top.m_nRgbaq = rgbaq;
        strip->m_top.m_nRgbaqReg = 1;
        strip->m_top.m_nXyz2 = ((u64)(u32)(centerY * 0x10) << 16) | posX;
        strip->m_top.m_nXyz2Reg = 5;

        stPair.f.u = stU;
        stPair.f.v = (f32)(yOff + 8 + (s32)height * 0x10) / (fHeightBottom * 16.0f);
        strip->m_bottom.m_nSt = stPair.bits;
        strip->m_bottom.m_nStReg = 2;
        strip->m_bottom.m_nRgbaq = rgbaq;
        strip->m_bottom.m_nRgbaqReg = 1;
        strip->m_bottom.m_nXyz2 = ((u64)(u32)((centerY + (s32)height) * 0x10) << 16) | posX;
        strip->m_bottom.m_nXyz2Reg = 5;

        strip++;
    } while (stripIdx <= (width >> 5));

    Timer2_FlushTexGsRegs();
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032d480);
#endif

#ifdef NON_MATCHING
void EndScreenBlurPass(void) __asm__("FUN_0032d7c8");
void EndScreenBlurPass(void) {
    GsDmaBuffer* dmaBuf = reinterpret_cast<GsDmaBuffer*>(GsBuffer);
    dmaBuf->m_pCursor[0] = 0x10000002ULL;
    dmaBuf->m_pCursor[1] = 0x5100000200000000ULL;
    u64* oldPtr = dmaBuf->m_pCursor + 2;
    dmaBuf->m_pCursor = oldPtr;

    u64 availableSpace = GsBuffer_GetFreeSpace(dmaBuf);
    GsRegPair* packet = NULL;
    if (availableSpace > 0x1F) {
        dmaBuf->m_pCursor += 4;
        packet = reinterpret_cast<GsRegPair*>(oldPtr);
    }

    packet[0].val = 0x1000000000008001ULL;
    packet[0].reg = 0xE;
    packet[1].val = 0x42;
    packet[1].reg = 0x3F;
    Timer2_FlushTexGsRegs();
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032d7c8);
#endif

#ifdef NON_MATCHING
// Render the screen blur/bloom post-processing effect using ping-pong 256x256 passes.
void RenderScreenBlurEffect(s32 compositeAlpha, s32 accumAlpha) __asm__("FUN_0032d880");
void RenderScreenBlurEffect(s32 compositeAlpha, s32 accumAlpha) {
    s32 alpha = compositeAlpha << 2;
    s32 blendAlpha = accumAlpha;

    s32 screenFbAddr = WaterLevel_GetCurrentDisplayXOffset();
    (void)WaterLevel_GetCurrentDisplayXOffset();
    u32 width = WaterLevel_GetDisplayWidth();
    u32 height = WaterLevel_GetDisplayHeight();
    u32 psm = WaterLevel_GetDisplayField58();
    s32 zbp = WaterLevel_GetDisplayXOffset() << 11;
    u32 zpsm = WaterLevel_GetDisplayFlags();

    if (blendAlpha < 0) {
        blendAlpha += 3;
    }
    blendAlpha >>= 2;
    if (alpha < 0) {
        alpha = 0;
    }
    if (blendAlpha < 0) {
        blendAlpha = 0;
    }
    if (alpha > 0xFF) {
        alpha = 0xFF;
    }
    if (blendAlpha > 0x80) {
        blendAlpha = 0x80;
    }

    u32 texWidthLog2 = 0;
    if (width > 1) {
        for (texWidthLog2 = 1; (1u << texWidthLog2) < width; texWidthLog2++) {
        }
    }
    u32 texHeightLog2 = 0;
    if (height > 1) {
        for (texHeightLog2 = 1; (1u << texHeightLog2) < height; texHeightLog2++) {
        }
    }

    s32 scratchFbBase = gMultiplayer_004E4884;
    GsDmaBuffer* dmaBuf = reinterpret_cast<GsDmaBuffer*>(GsBuffer);
    MultiplayerFn_002f71a0(0, scratchFbBase, 0x100, 0x100, gMultiplayer_00488780, 0);
    Timer2_SetZBuffer(0, zbp, zpsm, 1);

    s32 idx = GsRegQueueCount;
    gMultiplayer_00729510[idx].reg = 0x18;
    gMultiplayer_00729510[idx].val = 0x780000007800ULL;
    gMultiplayer_00729510[idx + 1].reg = 0x40;
    gMultiplayer_00729510[idx + 1].val = 0x100000001000000ULL;
    GsRegQueueCount = idx + 2;

    MultiplayerFn_002f6968(0, psm, width >> 6, texWidthLog2, texHeightLog2, 0, (u32)(screenFbAddr << 11));
    GsState_SetFlags(GsState, 1, 1);

    idx = GsRegQueueCount;
    gMultiplayer_00729510[idx].reg = 0x47;
    gMultiplayer_00729510[idx].val = 0x30003ULL;
    gMultiplayer_00729510[idx + 1].reg = 0;
    gMultiplayer_00729510[idx + 1].val = 0x11CULL;
    GsRegQueueCount = idx + 2;

    MultiplayerFn_002f6e68(0, 1);
    MultiplayerFn_002f6ee0(0, 1);
    Timer2_FlushTexGsRegs();

    u64* oldPtr = dmaBuf->m_pCursor;
    u32 availableSpace = GsBuffer_GetFreeSpace(dmaBuf);
    GsDirectPacketHeader* header = NULL;
    if (availableSpace > 0x37F) {
        dmaBuf->m_pCursor = oldPtr + 0x70;
        header = reinterpret_cast<GsDirectPacketHeader*>(oldPtr);
    }

    f32 downsampleWidth = (f32)gMultiplayer_004B7D7C;
    header->m_nDmaTag = 0x10000037ULL;
    header->m_nVifNop = 0;
    header->m_nVifDirect = 0x51000037;
    header->m_nGifTagLo = 0x1000000000008036ULL;
    header->m_nGifTagHi = 0xEULL;

    GsUvStripPair* uvStrip = reinterpret_cast<GsUvStripPair*>(header + 1);
    f32 texU = 8.0f;
    u32 screenX = 0x7800;
    u32 stripIdx = 0;
    do {
        stripIdx++;
        u64 posX = (u64)screenX;
        u64 uCoord = (u64)(u32)(s32)texU;
        uvStrip->m_top.m_nUv = uCoord | 0x80000ULL;
        uvStrip->m_top.m_nUvReg = 3;
        uvStrip->m_top.m_nRgbaq = 0x80808080ULL;
        uvStrip->m_top.m_nRgbaqReg = 1;
        uvStrip->m_top.m_nXyz2 = posX | 0x78000000ULL;
        uvStrip->m_top.m_nXyz2Reg = 5;

        uvStrip->m_bottom.m_nUv = ((u64)(u32)(height * 0x10 + 8) << 16) | uCoord;
        uvStrip->m_bottom.m_nUvReg = 3;
        uvStrip->m_bottom.m_nRgbaq = 0x80808080ULL;
        uvStrip->m_bottom.m_nRgbaqReg = 1;
        uvStrip->m_bottom.m_nXyz2 = posX | 0x88000000ULL;
        uvStrip->m_bottom.m_nXyz2Reg = 5;

        screenX += 0x200;
        texU += ((f32)width * 512.0f) / downsampleWidth;
        uvStrip++;
    } while (stripIdx < 9);

    Timer2_FlushTexGsRegs();
    MultiplayerFn_002f9ce8();

    MultiplayerFn_002f71a0(0, scratchFbBase, 0x100, 0x100, gMultiplayer_00488780, 0);
    idx = GsRegQueueCount;
    gMultiplayer_00729510[idx].reg = 0x18;
    gMultiplayer_00729510[idx].val = 0x780000007800ULL;
    GsRegQueueCount = idx + 1;

    Timer2_SetZBuffer(0, zbp, zpsm, 1);

    idx = GsRegQueueCount;
    gMultiplayer_00729510[idx].reg = 0x47;
    gMultiplayer_00729510[idx].val = 0x30003ULL;
    gMultiplayer_00729510[idx + 1].reg = 0x42;
    gMultiplayer_00729510[idx + 1].val = (((u64)(s64)(s8)blendAlpha) << 32) | 0x62ULL;
    GsRegQueueCount = idx + 2;

    Timer2_FlushTexGsRegs();
    MultiplayerFn_00266738(0x100, 0x100, 0x80, 0xFF, 0xFF, 0xFF, 0x780, 0x780);
    Timer2_FlushTexGsRegs();
    EndScreenBlurPass();

    u32 pass = 0;
    do {
        BeginScreenBlurPass(scratchFbBase, scratchFbBase + 0x10000, 0x100, 0x100, 8, 8, gMultiplayer_00488780, 0x13);
        DrawScreenBlurStrips(0x100, 0x100, -0x10, 0, 0x13);
        DrawScreenBlurStrips(0x100, 0x100, 0x10, 0, 0x13);
        DrawScreenBlurStrips(0x100, 0x100, 0, -0x10, 0x13);
        DrawScreenBlurStrips(0x100, 0x100, 0, 0x10, 0x13);
        EndScreenBlurPass();

        BeginScreenBlurPass(scratchFbBase + 0x10000, scratchFbBase, 0x100, 0x100, 8, 8, gMultiplayer_00488780, 0x13);
        DrawScreenBlurStrips(0x100, 0x100, -0x10, -0x10, 0x13);
        DrawScreenBlurStrips(0x100, 0x100, 0x10, -0x10, 0x13);
        DrawScreenBlurStrips(0x100, 0x100, -0x10, 0x10, 0x13);
        DrawScreenBlurStrips(0x100, 0x100, 0x10, 0x10, 0x13);
        EndScreenBlurPass();
        pass++;
    } while (pass < 2);

    MultiplayerFn_002f71a0(0, screenFbAddr << 11, width, height, psm, 0);
    Timer2_SetZBuffer(0, zbp, zpsm, 1);

    idx = GsRegQueueCount;
    gMultiplayer_00729510[idx].reg = 0x18;
    gMultiplayer_00729510[idx].val =
        ((u64)(u32)((0x800 - (height >> 1)) * 0x10) << 32) |
        (u64)(u32)((0x800 - (width >> 1)) * 0x10);
    gMultiplayer_00729510[idx + 1].reg = 0x40;
    gMultiplayer_00729510[idx + 1].val = ((u64)height << 48) | ((u64)width << 16);
    GsRegQueueCount = idx + 2;

    MultiplayerFn_002f6968(0, gMultiplayer_00488780, 4, 8, 8, 0, (u32)scratchFbBase);
    idx = GsRegQueueCount;
    gMultiplayer_00729510[idx].reg = 0;
    gMultiplayer_00729510[idx].val = 0x15CULL;
    gMultiplayer_00729510[idx + 1].reg = 0x42;
    gMultiplayer_00729510[idx + 1].val = (((u64)(s64)(s8)alpha) << 32) | 0x68ULL;
    GsRegQueueCount = idx + 2;

    MultiplayerFn_002f6e68(0, 1);
    MultiplayerFn_002f6ee0(0, 1);
    Timer2_FlushTexGsRegs();

    oldPtr = dmaBuf->m_pCursor;
    s32 stripCount = (s32)(width >> 5) + 1;
    availableSpace = GsBuffer_GetFreeSpace(dmaBuf);
    header = NULL;
    if ((u32)(stripCount * 0x60 + 0x20) <= availableSpace) {
        dmaBuf->m_pCursor = oldPtr + stripCount * 12 + 4;
        header = reinterpret_cast<GsDirectPacketHeader*>(oldPtr);
    }

    downsampleWidth = (f32)gMultiplayer_004B7D7C;
    u32 headerCount = (u32)(stripCount * 6 + 1);
    s32 centerY = 0x800 - (s32)(height >> 1);
    header->m_nDmaTag = (u64)headerCount | 0x10000000ULL;
    header->m_nVifNop = 0;
    header->m_nVifDirect = headerCount | 0x51000000;
    header->m_nGifTagLo = (u64)(u32)(stripCount * 6) | 0x1000000000008000ULL;
    header->m_nGifTagHi = 0xEULL;

    uvStrip = reinterpret_cast<GsUvStripPair*>(header + 1);
    f32 texUComposite = 8.0f;
    u32 edgeX = (u32)((0x800 - (s32)(width >> 1)) * 0x10);
    stripIdx = 0;
    do {
        u64 uCoord = (u64)(u32)(s32)texUComposite;
        uvStrip->m_top.m_nUv = uCoord | 0x80000ULL;
        uvStrip->m_top.m_nUvReg = 3;
        uvStrip->m_top.m_nRgbaq = 0x80808080ULL;
        uvStrip->m_top.m_nRgbaqReg = 1;
        uvStrip->m_top.m_nXyz2 = ((u64)(u32)(centerY * 0x10) << 16) | (u64)edgeX;
        uvStrip->m_top.m_nXyz2Reg = 5;

        uvStrip->m_bottom.m_nUv = uCoord | 0x10080000ULL;
        uvStrip->m_bottom.m_nUvReg = 3;
        uvStrip->m_bottom.m_nRgbaq = 0x80808080ULL;
        uvStrip->m_bottom.m_nRgbaqReg = 1;
        uvStrip->m_bottom.m_nXyz2 = ((u64)(u32)((centerY + (s32)height) * 0x10) << 16) | (u64)edgeX;
        uvStrip->m_bottom.m_nXyz2Reg = 5;

        stripIdx++;
        edgeX += 0x200;
        texUComposite += (downsampleWidth * 512.0f) / (f32)width;
        uvStrip++;
    } while (stripIdx <= (width >> 5));

    Timer2_FlushTexGsRegs();
    MultiplayerFn_002f9ce8();
    Timer2_SetZBuffer(0, zbp, zpsm, 0);

    idx = GsRegQueueCount;
    gMultiplayer_00729510[idx].reg = 0x47;
    gMultiplayer_00729510[idx].val = 0x50003ULL;
    gMultiplayer_00729510[idx + 1].reg = 0;
    gMultiplayer_00729510[idx + 1].val = 0x15CULL;
    GsRegQueueCount = idx + 2;

    MultiplayerFn_002f6e68(0, 5);
    MultiplayerFn_002f6ee0(0, 1);
    GsState_SetFlags(GsState, 0, 0);
    Timer2_FlushTexGsRegs();
    MultiplayerFn_002f9ce8();
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032d880);
#endif
#ifdef NON_MATCHING
void Vec4fAdd(Vec4f* out, const Vec4f* a, const Vec4f* b) __asm__("FUN_0032e388");
void Vec4fAdd(Vec4f* out, const Vec4f* a, const Vec4f* b) {
    f32 x = a->x + b->x;
    f32 y = a->y + b->y;
    f32 z = a->z + b->z;
    f32 w = a->w + b->w;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032e388);
#endif
INCLUDE_ASM("asm/nonmatchings/multiplayer", func_0032E3AC);
__asm__(
    ".globl FUN_0032e3d0\n"
    "FUN_0032e3d0:\n"
    ".set push\n.set noat\n.set noreorder\n"
    ".word 0x4B000103\n"
    ".word 0xD8810000\n"
    ".word 0xD8A20000\n"
    ".word 0x4BE110EA\n"
    ".word 0x4B0321BC\n"
    ".word 0x4B0320BD\n"
    ".word 0x4B0320BE\n"
    ".word 0x4B03208B\n"
    ".word 0x00000000\n"
    ".word 0x00000000\n"
    ".word 0x00000000\n"
    ".word 0x48221000\n"
    ".word 0x00000000\n"
    ".word 0x44820000\n"
    ".word 0x03E00008\n"
    ".word 0x00000000\n"
    ".set pop\n"
);
__asm__(
    ".globl func_0032E410\n"
    "func_0032E410:\n"
    ".set push\n.set noat\n.set noreorder\n"
    ".word 0xD8A10000\n"
    ".word 0xD8C20000\n"
    ".word 0x4BC20AFE\n"
    ".word 0x4BC110EE\n"
    ".word 0x00000000\n"
    ".word 0x00000000\n"
    ".word 0x00000000\n"
    ".word 0x00000000\n"
    ".word 0xF8830000\n"
    ".word 0x03E00008\n"
    ".word 0xAC80000C\n"
    ".word 0x00000000\n"
    ".set pop\n"
);
__asm__(
    ".globl FUN_0032e440\n"
    "FUN_0032e440:\n"
    ".set push\n.set noat\n.set noreorder\n"
    ".word 0xD8810000\n"
    ".word 0x4BC108AA\n"
    ".word 0x4A2201BC\n"
    ".word 0x4A2200BD\n"
    ".word 0x4A22008A\n"
    ".word 0x4BE203BE\n"
    ".word 0x4A0003BF\n"
    ".word 0x4BE0085C\n"
    ".word 0xF8810000\n"
    ".word 0x03E00008\n"
    ".word 0xAC80000C\n"
    ".set pop\n"
);
__asm__(
    ".globl func_0032E46C\n"
    "func_0032E46C:\n"
    ".set push\n.set noat\n.set noreorder\n"
    ".word 0xD8810000\n"
    ".word 0x4BC108AA\n"
    ".word 0x4A2201BC\n"
    ".word 0x4A2200BD\n"
    ".word 0x4A22008A\n"
    ".word 0x4BE203BE\n"
    ".word 0x4A0003BF\n"
    ".word 0x4BE008DC\n"
    ".word 0x4B8203BD\n"
    ".word 0x4A0003BF\n"
    ".word 0x4B0000A0\n"
    ".word 0x00000000\n"
    ".word 0x48221000\n"
    ".word 0x00000000\n"
    ".word 0x44820000\n"
    ".word 0xF8830000\n"
    ".word 0x03E00008\n"
    ".word 0xAC80000C\n"
    ".set pop\n"
);
#ifdef NON_MATCHING
void Vec4fToInt(Vec4f* v) __asm__("FUN_0032e4b4");
void Vec4fToInt(Vec4f* v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 w = v->w;
    v->i[0] = (s32)x;
    v->i[1] = (s32)y;
    v->i[2] = (s32)z;
    v->i[3] = (s32)w;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032e4b4);
#endif

#ifdef NON_MATCHING
void Vec4fFromInt(Vec4f* v) __asm__("FUN_0032e4d0");
void Vec4fFromInt(Vec4f* v) {
    s32 x = v->i[0];
    s32 y = v->i[1];
    s32 z = v->i[2];
    s32 w = v->i[3];
    v->x = (f32)x;
    v->y = (f32)y;
    v->z = (f32)z;
    v->w = (f32)w;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032e4d0);
#endif

#ifdef NON_MATCHING
void Vec4f_FloatToFixed4(Vec4f* v) __asm__("FUN_0032e4ec");
void Vec4f_FloatToFixed4(Vec4f* v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 w = v->w;
    v->i[0] = (s32)(x * 16.0f);
    v->i[1] = (s32)(y * 16.0f);
    v->i[2] = (s32)(z * 16.0f);
    v->i[3] = (s32)(w * 16.0f);
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032e4ec);
#endif

#ifdef NON_MATCHING
u32 MultiplayerFn_0032e508(const Vec4f* v) {
    u32 flags;
    __asm__ volatile(
        "ctc2.ni $0, $vi18\n"
        "lqc2 $vf1, 0(%1)\n"
        ".word 0x4BC109FF\n"
        ".word 0x4A0002FF\n"
        ".word 0x4A0002FF\n"
        ".word 0x4A0002FF\n"
        ".word 0x4A0002FF\n"
        "cfc2.ni %0, $vi18\n"
        : "=r"(flags) : "r"(v));
    return flags;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032e508);
#endif

#ifdef NON_MATCHING
void Vec4f_Scale(f32 scale, Vec4f* out, const Vec4f* in) __asm__("FUN_0032e530");
void Vec4f_Scale(f32 scale, Vec4f* out, const Vec4f* in) {
    f32 x = in->x * scale;
    f32 y = in->y * scale;
    f32 z = in->z * scale;
    f32 w = in->w * scale;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032e530);
#endif

#ifdef NON_MATCHING
void Vec4f_Min(Vec4f* out, const Vec4f* a, const Vec4f* b) __asm__("FUN_0032e54c");
void Vec4f_Min(Vec4f* out, const Vec4f* a, const Vec4f* b) {
    f32 x = (a->x < b->x) ? a->x : b->x;
    f32 y = (a->y < b->y) ? a->y : b->y;
    f32 z = (a->z < b->z) ? a->z : b->z;
    f32 w = (a->w < b->w) ? a->w : b->w;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032e54c);
#endif

#ifdef NON_MATCHING
void Vec4Max(Vec4f* out, const Vec4f* a, const Vec4f* b) __asm__("FUN_0032e560");
void Vec4Max(Vec4f* out, const Vec4f* a, const Vec4f* b) {
    f32 x = (a->x > b->x) ? a->x : b->x;
    f32 y = (a->y > b->y) ? a->y : b->y;
    f32 z = (a->z > b->z) ? a->z : b->z;
    f32 w = (a->w > b->w) ? a->w : b->w;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032e560);
#endif

} // extern "C"
