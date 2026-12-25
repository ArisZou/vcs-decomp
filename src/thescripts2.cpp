#include "common.h"
#include "CEntity.h"
#include "CModelInfo.h"
#include "CPool.h"
#include "CAutomobile.h"
#include "CPed.h"
#include "CObject.h"
#include "CGarage.h"
#include "CCrane.h"
#include "CRunningScript.h"
#include "CHud.h"
#include "CRGBA.h"
#include "CRect.h"
#include "waypoints.h"

static inline f32 Sqrt(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 Abs(f32 x) {
    f32 res;
    __asm__("abs.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 MinF(f32 a, f32 b) {
    f32 res;
    __asm__("min.s\t%0,%1,%2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}

static inline f32 MaxF(f32 a, f32 b) {
    f32 res;
    __asm__("max.s\t%0,%1,%2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}

static inline void UpdateCompareFlag(u8* scriptRaw, bool flag) {
    CRunningScript* script = reinterpret_cast<CRunningScript*>(scriptRaw);
    if (script->m_bNotFlag) {
        flag = !flag;
    }
    u16 op = script->m_nAndOrState;
    if (op == 0) {
        script->m_bCondResult = flag ? 1 : 0;
    } else {
        script->m_nAndOrState = op - 1;
        if (op < 9) {
            script->m_bCondResult = script->m_bCondResult ? (flag ? 1 : 0) : 0;
        } else {
            script->m_bCondResult = script->m_bCondResult == 0 ? (flag ? 1 : 0) : 1;
            if (script->m_nAndOrState < 0x15) {
                script->m_nAndOrState = 0;
            }
        }
    }
}

struct tCleanupEntity {
    s32 m_nHandle; // 0x00
    u8 m_nType;    // 0x04
    u8 m_pad[3];   // 0x05
};

// TheCamera begins with CCamera::m_matrix; alias only the matrix so this
// translation unit's legacy raw TheCamera uses stay untouched.
struct CCameraMatrixView {
    CMatrix m_matrix; // 0x00..0x3F
};

struct RwIm3DVertexStub {
    f32 x, y, z;
    f32 u, v;
    u8 r, g, b, a;
}; // 0x18 bytes

struct CPathSearchNode {
    CPathSearchNode* m_pNext; // 0x00
    u8 m_pad04[0x30];         // 0x04..0x33 (embedded containers)
}; // 0x34 bytes

struct CPathSearchNodeList {
    CPathSearchNode* m_pHead;    // 0x00
    CPathSearchNode m_aNodes[1]; // 0x04..0x37
}; // 0x38 bytes

struct CPathSearchState {
    u16 m_nTargetNode;  // 0x00
    u16 m_nStartNode;   // 0x02
    s32 m_nState;       // 0x04
    u16* m_pPathNodes;  // 0x08
    u16 m_nMaxNodes;    // 0x0C
    u16 m_nNumNodes;    // 0x0E
    f32 m_fCost;        // 0x10
};

struct CFontGlyph {
    s16 m_nLeft;              // 0x00
    s16 m_nWidth;             // 0x02
    s16 m_nRight;             // 0x04
    u16 m_nHeight;            // 0x06
    u16 m_nCharacter;         // 0x08
    u16 m_nU;                 // 0x0A
    u16 m_nV;                 // 0x0C
};

struct CFontData {
    u16 m_nLetterCount;       // 0x00
    u16 m_nButtonGlyphCount;  // 0x02
    u16 m_nLetterHeight;      // 0x04
    u16 m_nButtonHeight;      // 0x06
    void* m_pLetterGlyphs;    // 0x08
    void* m_pButtonGlyphs;    // 0x0C
    u8 m_nEncoding;           // 0x10
    u8 m_pad11[3];            // 0x11..0x13
    u32 m_nTxdSlot;           // 0x14
    u16 m_nAtlasWidth;        // 0x18
    u16 m_nAtlasHeight;       // 0x1A
    CRGBA m_color;            // 0x1C..0x1F
    f32 m_fScale;             // 0x20..0x23
    u32 m_nProportional;      // 0x24..0x27
    u32 m_nJustify;           // 0x28..0x2B
    char m_szName[0x10];      // 0x2C..0x3B
    u32 m_nOutlineEnabled;    // 0x3C..0x3F
    CRGBA m_outlineColor;     // 0x40..0x43
    u32 m_nShadowEnabled;     // 0x44..0x47
    CRGBA m_shadowColor;      // 0x48..0x4B
    u32 m_nShadowOffset;      // 0x4C..0x4F
};

extern "C" {
    extern s32 CObject_nNoTempObjects __asm__("D_004819E8");
    extern s16 ms_nCurrentScanCode __asm__("D_00486468");
    extern u8* gWorldLists __asm__("D_0048646C");
    extern u8** ms_modelInfoPtrs __asm__("D_00486518");
    extern u8* CTheScripts_ScriptSpace __asm__("D_0048741C");
    extern u8* D_00487420;
    extern s32 D_00487430;
    extern u32 D_00487434;
    extern u32 D_00487438;
    extern s32 gGarageNumGarages __asm__("D_00487430");
    extern u32 gGarageMessageStartTime __asm__("D_00487434");
    extern u32 gGarageMessageEndTime __asm__("D_00487438");
    extern u32 D_0048743C;
    extern u32 D_00487440;
    extern u32 D_00487444;
    extern u32 D_00487448;
    extern u32 D_0048744C;
    extern u32 D_00487450;
    extern u32 D_00487454;
    extern u32 D_00487458;
    extern u32 D_0048745C;
    extern s32 D_00487460;
    extern u32 D_00487464;
    extern u32 D_00487468;
    extern s32 D_0048746C;
    extern s32 D_00487470;
    extern s32 D_00487478;
    extern s32 gScriptCraneCount __asm__("D_00487478");
    extern u32 D_0048747C;
    extern u32 gScriptMilitaryCraneCarsCollected __asm__("D_0048747C");
    extern s32 D_00487480;
    extern CPool* ms_pPedPool __asm__("D_00487A94");
    extern CPool* ms_pVehiclePool __asm__("D_00487A98");
    extern CPool* ms_pBuildingPool __asm__("D_00487A9C");
    extern CPool* D_00487AA0;
    extern CPool* ms_pObjectPool __asm__("D_00487AA4");
    extern CPool* gDummyPool __asm__("D_00487AAC");
    extern u8* D_0048A040;
    extern s32 gTextObject __asm__("D_0048A2A0");
    extern s32 CCarCtrl_NumRandomCars __asm__("D_0048A96C");
    extern s32 CCarCtrl_NumMissionCars __asm__("D_0048A974");
    extern CHud* TheHud __asm__("D_0048F374");
    extern s32 gpMenuPrefs __asm__("D_0048F3D0");
    extern CRadar* gRadar __asm__("D_0048F548");
    extern u32 D_00490528[];
    extern char D_004AE6C0[];
    extern char D_004AE6E8[];
    extern char D_004AE6F0[];
    extern char D_004AE6F8[];
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern u32 m_FrameCounter __asm__("D_004CD124");
    extern u32 PlayerInFocus __asm__("D_004CD128");
    extern u32 D_004CD1CC;
    extern u8 D_004CD2A8;
    extern CRunningScript* CTheScripts_pActiveScripts __asm__("D_004CD3C4");
    extern s32 D_004CD3CC;
    extern s32 D_004CD3D4;
    extern u32 D_004CD3D8;
    extern u16 D_004CD3E4;
    extern u8 D_004CD3E6;
    extern u32 D_004CD3E8;
    extern u16 D_004CD3EC;
    extern s16 D_004CD3EE;
    extern u16 D_004CD404;
    extern u16 D_004CD406;
    extern u32 D_004CD40C;
    extern s32 gGarageMessageNumberInString2 __asm__("D_004CD410");
    extern char gGarageMessageIDString[] __asm__("D_004CD418");
    extern s32 gGarageMessageNumberInString __asm__("D_004CD420");
    extern u8 SampleManager[] __asm__("D_004CDA08");
    extern u8 gPlayers[] __asm__("D_004E4910");
    extern u8 gUString[] __asm__("D_004FF3C8");
    extern u8 D_0050C150[];
    extern s32 D_0050C950;
    extern s32 D_0050C960[];
    extern tCleanupEntity CTheScripts_MissionCleanUp[] __asm__("D_0050C970");
    extern u8 D_0050DEB0[];
    extern u32 D_0050DEF0[];
    extern s32 ScriptParams[] __asm__("D_0050DEF8");
    extern f32* ScriptParamPointers[] __asm__("D_0050DEF8");
    extern u8 D_0050DF80[];
    extern u8 D_0050F980[];
#ifdef NON_MATCHING
    extern CPathSearchNodeList gPathSearchNodeList __asm__("D_00510280");
#else
    extern u8 D_00510280[];
#endif
    extern s32 D_005102B8;
    extern u8 AudioManager[] __asm__("D_00514A90");
    extern u8 DMAudio[] __asm__("D_00520D60");
    extern u8 TheCamera[] __asm__("D_006F44D0");
    extern CCameraMatrixView TheCameraMatrix __asm__("D_006F44D0");
    extern RwIm3DVertexStub TempBufferRenderVertices[] __asm__("D_00709650");
    extern u8 CTheScripts_UsedObjectArray[] __asm__("D_0072A990");
    extern u32 D_007404D0[];
    extern s32 D_00740728[];
    extern s32 D_00740AE8[];
    extern u8 D_00741390[];
    extern CCrane gScriptCranes[] __asm__("D_00741390");

    // External functions
    s32 GetSampleInfoUnk08(void*, s32) __asm__("FUN_0010df48");
    s32 FUN_0011b3f0(void*, s32, void*);
    void* FUN_0011b608(void*, s32, s32);
    void* FUN_0011b680(void);
    void FUN_0011ca40(void*);
    void FUN_0011cf50(void*);
    void FUN_00130dc8(void*);
    void* CObject_Construct(void*, s16, s32) __asm__("FUN_00130f40");
    void FUN_00131248(void*, s32);
    void* CObject_Alloc(s32) __asm__("FUN_00131380");
    void FUN_001313d0(void*);
    void RwRenderStateSet(s32, s32) __asm__("FUN_00175198");
    void Rect_Set(f32, f32, f32, f32, void*) __asm__("FUN_0017a818");
    void FUN_00181ed8(void*);
    void CWorld_Add(void*) __asm__("FUN_0018f8f8");
    void CWorld_Remove(void*, s32) __asm__("FUN_0018fa50");
    s32 CWorld_ProcessLineOfSight(void*, void*, void*, void*, s32, s32, s32, s32) __asm__("FUN_001908c0");
    void CWorld_ClearScanCodes(void) __asm__("FUN_001943b8");
    void CWorld_FindObjectsInRange(f32, void*, s32, s16*, s32, void*, s32, s32, s32) __asm__("FUN_00194858");
    void CWorld_FindObjectsKindaColliding(f32 radius, const void* pos, s32 b2D, s16* outCount, s16 maxCount, void* outEntities, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies) __asm__("FUN_00195380");
    f32 CWorld_FindGroundZForCoord(f32, f32) __asm__("FUN_00196778");
    void CWorld_RemoveReferencesToDeletedObject(CEntity* entity) __asm__("FUN_00196940");
    void FUN_001a7c50(void*, void*);
    s32 FUN_001b56c0(void*, void*);
    s32 FUN_001d8d78(f32, void*);
    void SetMoveState(void*, u32) __asm__("FUN_001ef918");
    s32 IsPedInControl(void*) __asm__("FUN_001fd9e0");
    s32 FUN_001ffa80(void*);
    s32 CPed_GiveWeapon(CPed*, s32, s32, s32) __asm__("FUN_001ffe90");
    void CPed_SetWanderPath(void*, u32) __asm__("FUN_00206568");
    s32 IsPedPlayer(void*) __asm__("FUN_0020c310");
    void CPed_SetWaitState(void*, s32, s32, s32, s32) __asm__("FUN_0020ed50");
    void SetPedState(void*, s32) __asm__("FUN_00219340");
    void CPed_SetCharCreatedBy(void*, s32) __asm__("FUN_00219590");
    s32 IsPedInVehicle(void*) __asm__("FUN_00219d50");
    void RemovePedFromVehicle(CPed* ped, s32 taskState) __asm__("FUN_00219f08");
    void FindPlayerCoors(void*) __asm__("FUN_0024a150");
    CPed* FindPlayerPed(void) __asm__("FUN_0024a430");
    s32 IsPlayerWasted(void*) __asm__("FUN_0024a650");
    s32 IsPlayerBusted(void*) __asm__("FUN_0024a660");
    void CMissionCleanup_ctor(void*) __asm__("FUN_00253980");
    s32 CRunningScript_CollectParameters(void*, u32*, s16, s32*) __asm__("FUN_00254b90");
    s32 CTheScripts_FindScriptIndexByHash(u32) __asm__("FUN_00255188");
    void CRunningScript_ReturnFromGosubOrFunction(void*) __asm__("FUN_00256180");
    s32 CRunningScript_CollectLocateParameters(void*, u32*, s32) __asm__("FUN_00256b58");
    void* GetPad(s16) __asm__("FUN_002852a8");
    s32 FUN_00287410(void*);
    s32 FUN_00287430(void*);
    s32 FUN_00287450(void*);
    s32 FUN_00287470(void*);
    s32 CPad_GetLeftStickX(void*) __asm__("FUN_00287640");
    s32 CPad_GetLeftStickY(void*) __asm__("FUN_00287678");
    s32 ComputeVolume(f32, f32, void*, s32) __asm__("FUN_002a7120");
    void DirectlyEnqueueSample(void*, s32, s32, s32, s32, s32, u32, s32) __asm__("FUN_002a9030");
    s32 MenuPrefs_GetWidescreen(s32) __asm__("FUN_002af658");
    void CPopulation_RemovePed(void*) __asm__("FUN_002b33a0");
    s32 CCollision_ProcessColModels(void*, void*, void*, void*, void*, void*, void*) __asm__("FUN_002b8ed0");
    void* AllocMemory(s32) __asm__("FUN_002bd148");
    s32 AudioManager_CreateEntity(void*, s32, s32) __asm__("FUN_002fa3f0");
    void Audio_DestroyEntity(void*, s32) __asm__("FUN_002fa410");
    void AudioManager_SetEntityStatus(void*, s32, s32) __asm__("FUN_002fa430");
    s32 RwIm3DTransform(void*, s32, s32, s32) __asm__("FUN_002fbfa8");
    void RwIm3DRenderLine(s32, s32) __asm__("FUN_002fc0f8");
    void RwIm3DEnd(void) __asm__("FUN_002fc1f0");
    void FUN_00347740(void*);
    void FUN_00347ca0(void*);
    void FUN_00356288(f32, f32, f32, void*);
    void CEntity_RegisterReference(void*, void*) __asm__("FUN_0036d480");
    void CleanUpOldReference(void*, void*) __asm__("FUN_0036d4f8");
    f32* GetGameCamPosition(void*) __asm__("FUN_00377460");
    void FUN_0038e020(f32, s32, s32, f32, u32, s32, s32, void*, s32);
    s32 CSprite_CalcScreenCoors(void*, f32*, void*, void*, s32) __asm__("FUN_0039fc48");
    void FUN_003af468(void);
    void CMessages_AddToPreviousBriefArray(void*, s32, s32, s32, s32, s32, s32, s32) __asm__("FUN_003af768");
    void CMessages_InsertNumberInString(void*, s32, s32, s32, s32, s32, s32, void*) __asm__("FUN_003af9b8");
    void Font_BindTexture(void*) __asm__("FUN_003b8ce8");
    void Font_EndBatch(void*) __asm__("FUN_003b8dc0");
    void Font_DrawBackgroundRect(void*, void*) __asm__("FUN_003b8dc8");
    void Font_ResetScissorRect(void*) __asm__("FUN_003b8e78");
    void Font_DrawGlyph(f32, void*, void*, void*, void*) __asm__("FUN_003b8ea0");
    void Font_EndDraw(void*) __asm__("FUN_003b9368");
    void Font_DrawFilledRect(void*, void*, u32, void*) __asm__("FUN_003b9390");
    void Font_DrawBorder(void*, void*, u32, void*) __asm__("FUN_003b9418");
    void SetPedObjectiveWithTarget(void*, s32, void*) __asm__("FUN_003bb670");
    void CPed_ClearObjective(void*, s32) __asm__("FUN_003bc778");
    void FUN_003c2730(void*, void*);
    void UpdateRwFrame(void*) __asm__("FUN_003c3208");
    void CStreaming_RequestModel(s16, s32, s32) __asm__("FUN_003cb900");
    void CSprite2d_ctor(void*) __asm__("FUN_003dfb58");
    s32 FUN_003e5d88(void*);
    s32 GlyphSet_GetHeight(void*) __asm__("FUN_003e5d90");
    void* GlyphSet_GetGlyphByCode(void*, s16) __asm__("FUN_003e5d98");
    void* GlyphSet_GetAltGlyphByCode(void*, s16) __asm__("FUN_003e5e58");
    s32 FUN_003e5f60(void*);
    s32 CVehicle_CanBeDeleted(void*) __asm__("FUN_003e69f0");
    void CVehicle_ChangeLawEnforcerState(void*, s32) __asm__("FUN_003ea0e0");
    s32 CVehicle_IsLawEnforcementVehicle(void*) __asm__("FUN_003ea160");
    void CVehicle_SetDriver(void*, s32) __asm__("FUN_003f3918");
    void* CVehicle_GetPassenger(void*, s32) __asm__("FUN_003f3968");
    void FUN_003f3978(void*, s32, s32);
    void Font_Reset(void) __asm__("FUN_003f3c30");
    void Font_PrintString(void*, s32, s32) __asm__("FUN_003f3d10");
    void Font_SetStyle(s32) __asm__("FUN_003f4000");
    void Font_SetColor(void*) __asm__("FUN_003f4020");
    void Font_DrawRect(void*) __asm__("FUN_003f4050");
    void Font_SetJustify(s32) __asm__("FUN_003f41e0");
    void* Text_Get(s32, const char*) __asm__("FUN_003fb1a8");
    s32 CText_Construct(void*) __asm__("FUN_003fb340");
    void FUN_00403798(void*, void*, s32);
    CWeaponInfo* GetWeaponInfoForType(s32) __asm__("FUN_00407120");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    void CGarage_Construct(void*) __asm__("FUN_0041e658");
    void FUN_0041e738(void*);
    void FUN_00422b18(void*, f32);
    void FUN_00423e88(void*);
    void FUN_00423fe8(void*);
    void FUN_00424270(s32, void*, void*);
    void FUN_00424350(void*);
    void FUN_00424490(void*, s32);
    void FUN_00424e18(void*, void*, s32);
    void FUN_004250f8(void*);
    void FUN_00425268(void*);
    void FUN_004254e0(void*);
    s32 FUN_004256f8(void*, void*);
    s32 FUN_004257c8(f32, void*, void*);
    void CCarCtrl_RemoveFromInterestingVehicleList(void*) __asm__("FUN_0043b4e0");
    void CCarCtrl_JoinCarWithRoadSystem(void*) __asm__("FUN_0043b580");
    f32 GameCos(f32) __asm__("FUN_0044a0e0");
    f32 FloorF(f32) __asm__("FUN_0044a1e8");
    f32 GameSin(f32) __asm__("FUN_0044a2d0");
    f32 CVectorAtan2(f32, f32) __asm__("FUN_0044a648");
    f32 PowF(f32, f32) __asm__("FUN_0044aa28");
    void ZeroMemory(void*, s32, s32) __asm__("FUN_0045cfb8");
    s32 StrCmp(const char*, const char*) __asm__("FUN_0045d41c");
    void StrCpy(char*, const char*) __asm__("FUN_0045d568");
    void CHud_Alloc(void) __asm__("FUN_00470cf8");
    void RGBA_Make(void*, u8, u8, u8, u8) __asm__("FUN_00470e40");
    void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
    void* CPedPool_GetAt(CPool*, s32) __asm__("FUN_00471788");
    void* CVehiclePool_GetAt(CPool*, s32) __asm__("FUN_004717d0");
    void* CObjectPool_GetAt(CPool*, s32) __asm__("FUN_00471818");
    void CRadar_Alloc(void) __asm__("FUN_00471a48");
    void CPlaceable_SetPosn(f32, f32, f32, void*) __asm__("FUN_00472688");
    s32 FUN_00478980(CPool*, void*);
    s32 FUN_004789a0(CPool*, void*);
    s32 FUN_004789c0(CPool*, void*);
    s32 FUN_004789e0(CPool*, void*);

    // Forward declarations for unit functions
    void FUN_00256e60(u8* script, s32 opcode, u32* pIp);
    void FUN_00257280(u8* script, s32 opcode, u32* pIp);
    void FUN_00257620(u8* script, s32 opcode, u32* pIp);
    void FUN_002579a0(u8* script, s32 opcode, u32* pIp);
    void FUN_00257d20(u8* script, s32 opcode, u32* pIp);
    void FUN_00258000(u8* script, s32 opcode, u32* pIp);
    void FUN_00258258(u8* script, s32 opcode, u32* pIp);
    void FUN_002586b0(u8* script, s32 opcode, u32* pIp);
    void FUN_002589a8(u8* script, s32 opcode, u32* pIp);
    void FUN_00258c18(u8* script);
    s32 FUN_00258d38(void* a, s16 b, s16 c);
    s32 FUN_00258e60(void* a, s32 b, s32 c);
    void LocateGroupCommand(CRunningScript* script, s32 opcode, u32* pIp) __asm__("FUN_00258ed0");
    void LocateGroupCharCommand(CRunningScript* script, s32 opcode, u32* pIp) __asm__("FUN_002592b0");
    void LocateGroupCarCommand(CRunningScript* script, s32 opcode, u32* pIp) __asm__("FUN_002596e8");
    void CollectiveInAreaCheckCommand(CRunningScript* script, s32 opcode, u32* pIp) __asm__("FUN_00259af8");
    void SaveAllScripts(u8* buf, s32* size) __asm__("FUN_00259f70");
    bool LoadAllScripts(u8* buf) __asm__("FUN_0025a348");
    void ClearSpaceForMissionEntity(const CVectorPad& pos, CEntity* entity, CRunningScript* script) __asm__("FUN_0025a428");
    void HighlightImportantArea(f32 x1, f32 y1, f32 x2, f32 y2, f32 z, u32 id) __asm__("FUN_0025a810");
    s32 AddPedsInAreaToCollective(s32 groupIndex, f32 x, f32 y, f32 z, f32 radius) __asm__("FUN_0025a930");
    s32 AddPedsInVehicleToCollective(s32 groupIndex, s32 vehicleIndex) __asm__("FUN_0025ab70");
    bool IsPedStopped(CPed* ped) __asm__("FUN_0025acc0");
    bool IsVehicleStopped(CVehicle* vehicle) __asm__("FUN_0025ada0");
    void RemoveThisPed(CPed* ped) __asm__("FUN_0025add8");
    void CleanUpThisPed(CPed* ped, s32 bKeepWeapon) __asm__("FUN_0025aee0");
#ifndef NON_MATCHING
    void FUN_0025b178(u8* veh);
#endif
    void CleanUpThisVehicle(CVehicle* vehicle) __asm__("FUN_0025b178");
    void CleanUpThisObject(CObject* object) __asm__("FUN_0025b1f8");
    void ReadObjectNamesFromScript(void) __asm__("FUN_0025b260");
    void UpdateObjectIndices(void) __asm__("FUN_0025b380");
    void ReadMultiScriptFileOffsetsFromScript(void) __asm__("FUN_0025b420");
    s32 ThisIsAValidRandomCop(CRunningScript* script, u32 modelIndex, s32 cop, s32 swat, s32 fbi, s32 army, s32 miami) __asm__("FUN_0025b5b8");
    s32 ThisIsAValidRandomPed(CRunningScript* script, s32 pedType, s32 civ, s32 gang, s32 criminal) __asm__("FUN_0025b668");
    s32 GetScreenCoordsIfVisible(CRunningScript* script, void* point, f32* screenX, f32* screenXFromRight, f32* screenYFromBottom, f32* screenYFromTop) __asm__("FUN_0025b6c8");
#ifndef NON_MATCHING
    s32 FUN_0025b8a8(s32* a, s32 b, s8 c);
#endif
    s32 IsEntityInCleanupList(tCleanupEntity* entries, s32 handle, u8 type) __asm__("FUN_0025b8a8");
#ifndef NON_MATCHING
    void FUN_0025b8f0(s32 a, s32 b);
#endif
    void ResetMissionData(s32 reset, s32 mask) __asm__("FUN_0025b8f0");
#ifndef NON_MATCHING
    void FUN_0025ba20(void);
#endif
    void ResetMissionDataDefault(void) __asm__("FUN_0025ba20");
    void InitScriptGarageSystem(void) __asm__("FUN_0025ba40");
    void ShutdownScriptGarageSystem(void) __asm__("FUN_0025bb58");
    void UpdateScriptGarages(void) __asm__("FUN_0025bba8");
    s16 CreateScriptGarage(f32 angle, f32* pos) __asm__("FUN_0025bd10");
    s16 AddScriptGarage(f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 x3, f32 y3, f32 z2, u8 type, s32 model) __asm__("FUN_0025c8f8");
    bool SetupScriptGarage(s32 index, u8 type) __asm__("FUN_0025caa0");
#ifndef NON_MATCHING
    void FUN_0025cc80(void);
    void FUN_0025cd00(s16 index, u8 type, s32 model);
    void FUN_0025cd30(s16 index, s32 target);
    void FUN_0025cd98(void);
    s32 FUN_0025cf90(u8* veh);
#endif
    void SetupAnyGaragesForThisIsland(void) __asm__("FUN_0025cc80");
    void ChangeGarageType(s16 index, u8 type, s32 model) __asm__("FUN_0025cd00");
    void LockGarage(s16 index, s32 target) __asm__("FUN_0025cd30");
    void PrintMessages(void) __asm__("FUN_0025cd98");
    s32 IsCarSprayable(CVehicle* vehicle) __asm__("FUN_0025cf90");
    void TriggerMessage(const char* text, s16 a, u32 duration, s16 b) __asm__("FUN_0025d090");
    void TriggerMessage(const char* text, s16 num1, u32 duration, s16 num2) __asm__("FUN_0025d090");
#ifndef NON_MATCHING
    void FUN_0025d228(s16 index, u8* entity);
    void FUN_0025d2a8(u8 a, s16 index, u8* entity);
    s32 FUN_0025d310(s16 index);
    bool FUN_0025d338(s16 index);
    bool FUN_0025d368(s16 index, u32 bit);
    s32 FUN_0025d428(s16 index);
    bool FUN_0025d470(s16 index);
    void FUN_0025d4c8(s16 index);
    void FUN_0025d550(s16 index);
    void FUN_0025d578(s16 index);
    bool FUN_0025d5b0(s32 index);
    s32 FUN_0025d5c8(f32* pos);
#endif
    void SetTargetCarForMissonGarage(s16 index, CVehicle* vehicle) __asm__("FUN_0025d228");
    void SetVehicleForSSGarage(bool state, s16 index, CSSVehicle* pSSVehicle) __asm__("FUN_0025d2a8");
    s32 HasSSGarageAcceptedVehicle(s16 index) __asm__("FUN_0025d310");
    bool HasCarBeenDroppedOffYet(s16 index) __asm__("FUN_0025d338");
    bool HasImportExportGarageCollectedThisCar(s16 index, u32 bit) __asm__("FUN_0025d368");
    bool IsGarageOpen(s16 index) __asm__("FUN_0025d428");
    bool IsGarageClosed(s16 index) __asm__("FUN_0025d470");
    s32 FUN_0025d4a0(s16 index);
    void SetGarageDoorToRotate(s16 index) __asm__("FUN_0025d4c8");
    void DeActivateGarage(s16 index) __asm__("FUN_0025d550");
    s32 IsThisCarWithinGarageArea(s16 index, CEntity* vehicle) __asm__("FUN_0025d578");
    bool HasCarBeenCrushed(s32 handle) __asm__("FUN_0025d5b0");
    bool IsPointInAGarageCameraZone(const CVectorPad* pos) __asm__("FUN_0025d5c8");
#ifdef NON_MATCHING
    u32 IsPlayerInGarage(void) __asm__("FUN_0025d6b8");
#else
    u32 FUN_0025d6b8(void);
#endif
    void GivePlayerDetonator(void) __asm__("FUN_0025d6c8");
#ifdef NON_MATCHING
    f32 FindDoorHeightForMI(s32 model) __asm__("FUN_0025d740");
#else
    f32 FUN_0025d740(s32 model);
#endif
#ifdef NON_MATCHING
    void PlayerArrestedOrDied(void) __asm__("FUN_0025d778");
#else
    void FUN_0025d778(void);
#endif
    void CloseHideOutGaragesBeforeSave(void) __asm__("FUN_0025d7e0");
#ifdef NON_MATCHING
    s32 CountCarsInHideoutGarage(u8 type) __asm__("FUN_0025d900");
#else
    s32 FUN_0025d900(u8 type);
#endif
#ifdef NON_MATCHING
    s32 IsPointWithinHideOutGarage(const CVectorPad& point) __asm__("FUN_0025d998");
    s32 IsPointWithinAnyGarage(const CVectorPad& point) __asm__("FUN_0025da50");
    void SetAllDoorsBackToOriginalHeight(void) __asm__("FUN_0025dae0");
    s32 FindSafeHouseIndexForGarageType(u8 type) __asm__("FUN_0025df78");
    void SaveScriptGarages(u32* buf, u32* size) __asm__("FUN_0025e008");
    void LoadScriptGarages(u32* buf) __asm__("FUN_0025e2e8");
#else
    s32 FUN_0025d998(f32* pos);
    s32 FUN_0025da50(f32* pos);
    void FUN_0025dae0(void);
    s32 FUN_0025df78(u8 type);
    void FUN_0025e008(u32* buf, u32* size);
    void FUN_0025e2e8(u32* buf);
#endif
#ifdef NON_MATCHING
    bool CGarages_IsModelIndexADoor(u32 model) __asm__("FUN_0025e6a0");
    void ScriptGaragesStaticInit(s32 initialize, s32 priority) __asm__("FUN_0025e7d0");
    void ScriptGaragesGlobalInit(void) __asm__("FUN_0025e870");
    void CCranes_ResetCranes(void) __asm__("FUN_0025ea40");
    void CCranes_InitCranes(void) __asm__("FUN_0025eab8");
    void CCranes_AddThisOneCrane(CEntity* entity) __asm__("FUN_0025ec40");
#else
    bool FUN_0025e6a0(u32 model);
    void FUN_0025e7d0(s32 a, s32 b);
    void FUN_0025e870(void);
    void FUN_0025ea40(void);
    void FUN_0025eab8(void);
    void FUN_0025ec40(u8* obj);
#endif
#ifdef NON_MATCHING
    void CCranes_ClearHook(CCrane* crane) __asm__("FUN_0025edd0");
    void CCranes_ActivateCrane(f32 infX, f32 supX, f32 infY, f32 supY, f32 dropX, f32 dropY, f32 dropZ, f32 heading, s32 isCrusher, s32 isMilitary, f32 posX, f32 posY) __asm__("FUN_0025edd8");
    s32 CCranes_IsThisCarPickedUp(f32 x, f32 y, CVehicle* pVehicle) __asm__("FUN_0025f088");
    void CCranes_UpdateCranes(void) __asm__("FUN_0025f140");
    void CCranes_DrawHookLines(void) __asm__("FUN_0025f260");
#else
    void FUN_0025edd0(u8* crane);
    void FUN_0025edd8(f32 x1, f32 x2, f32 y1, f32 y2, f32 dropX, f32 dropY, f32 dropZ, f32 heading, s32 isCrusher, s32 isMilitary, f32 px, f32 py);
    s32 FUN_0025f088(f32 x, f32 y, s32 status);
    void FUN_0025f140(void);
    void FUN_0025f260(void);
#endif
#ifdef NON_MATCHING
    bool CCranes_DoesMilitaryCraneHaveThisOneAlready(s32 model) __asm__("FUN_00260920");
    void CCranes_RegisterCarForMilitaryCrane(s32 model) __asm__("FUN_002609d8");
    bool CCranes_HaveAllCarsBeenCollectedByMilitaryCrane(void) __asm__("FUN_00260a78");
#else
    s32 FUN_00260920(s32 model);
    s32 FUN_002609d8(s32 model);
    bool FUN_00260a78(void);
#endif
#ifdef NON_MATCHING
    CPathSearchNodeList* PathSearchNodeList_Initialise(CPathSearchNodeList* list) __asm__("FUN_00261358");
    CPathSearchNodeList* PathSearchNodeList_GetInstance(void) __asm__("FUN_002613d8");
    void PathSearchNodeList_MoveNodeToFront(CPathSearchNodeList* list, s8 index) __asm__("FUN_00261428");
    CPathSearchState* PathSearchState_Initialise(CPathSearchState* state, u16 targetNode, u16 startNode,
                                                 u16* pathNodes, u16 maxNodes) __asm__("FUN_002615b0");
#else
    void* FUN_00261358(void* self);
    void* FUN_002613d8(void);
    void FUN_00261428(u32* self, s8 idx);
    void* FUN_00261498(u8* self, void* a, s32 b);
    void FUN_00261558(u8* self, u32 flags);
    void* FUN_002615b0(u16* self, u16 a, u16 b, u32 c, u16 d);
#endif
#ifdef NON_MATCHING
    CFontData* Font_GetFontData(CFontData* font) __asm__("FUN_002615d0");
    void* FUN_002615d0(void* self);
    u32 Font_GetTxdSlot(CFontData* font) __asm__("FUN_002615d8");
    void Font_SetAtlasWidth(CFontData* font, u16 width) __asm__("FUN_002615e0");
    s16 Font_GetAtlasWidth(CFontData* font) __asm__("FUN_002615e8");
    void Font_SetAtlasHeight(CFontData* font, u16 height) __asm__("FUN_002615f0");
    s16 Font_GetAtlasHeight(CFontData* font) __asm__("FUN_002615f8");
#else
    void* FUN_002615d0(void* self);
    u32 FUN_002615d8(u8* self);
    void FUN_002615e0(u8* self, u16 val);
    s16 FUN_002615e8(u8* self);
    void FUN_002615f0(u8* self, u16 val);
    s16 FUN_002615f8(u8* self);
#endif
    s32 Font_RenderGlyph(f32 scale, CFontData* font, CFontGlyph* glyph, s32 x, s32 y, CRGBA* color, CRect* rect) __asm__("FUN_00261600");
    s32 Font_RenderChar(CFontData* font, u16 ch, s32 x, s32 y, CRGBA* color, CRect* rect) __asm__("FUN_00261a58");
    s32 Font_RenderButtonGlyph(CFontData* font, u16 ch, s32 x, s32 y, CRGBA* color, CRect* rect) __asm__("FUN_00261af8");
    void Font_RenderString(CFontData* font, s16* str, s32 x, s32 y, CRGBA* color, CRect* rect, s32 wrap, s32 noColor) __asm__("FUN_00261be8");
    s16 FUN_00262370(void* font, s16* str);
    void Font_ApplyColorTag(CFontData* font, s32 tag) __asm__("FUN_00262398");
    void Font_SetRenderColor(CFontData* font, CRGBA* color) __asm__("FUN_00262550");
#ifdef NON_MATCHING
    CRGBA* Font_GetRenderColor(CFontData* font) __asm__("FUN_00262568");
    void Font_SetScale(f32 scale, CFontData* font) __asm__("FUN_00262570");
    f32 Font_GetScale(CFontData* font) __asm__("FUN_00262578");
#else
    u8* FUN_00262568(u8* font);
    void FUN_00262570(f32 scale, u8* font);
    f32 FUN_00262578(u8* font);
#endif
    f32 FUN_00262580(void);
#ifdef NON_MATCHING
    void Font_SetProportional(CFontData* font, u32 val) __asm__("FUN_002625d0");
    u32 Font_IsProportional(CFontData* font) __asm__("FUN_002625d8");
    void Font_SetJustifyFlags(CFontData* font, u32 val) __asm__("FUN_002625e0");
#else
    void FUN_002625d0(u8* font, u32 val);
    u32 FUN_002625d8(u8* font);
    void FUN_002625e0(u8* font, u32 val);
#endif
#ifdef NON_MATCHING
    u32 Font_GetJustify(CFontData* font) __asm__("FUN_002625e8");
    s32 Font_GetStringWidth(CFontData* font, s16* str, s32* outChars) __asm__("FUN_002625f0");
    s32 Font_MeasureString(CFontData* font, s16* str, s32* outChars, s32 x, CRect* rect, s32 wrap) __asm__("FUN_00262818");
    s32 Font_CountLines(CFontData* font, s16* str, s32 x, CRect* rect, s32 wrap) __asm__("FUN_00262ac0");
    char* Font_GetName(CFontData* font) __asm__("FUN_00262c70");
    void Font_SetOutline(CFontData* font, u32 enabled, CRGBA* color) __asm__("FUN_00262c78");
#else
    u32 FUN_002625e8(u8* font);
    s32 FUN_002625f0(void* font, s16* str, s32* outChars);
    s32 FUN_00262818(void* font, s16* str, s32* outChars, s32 x, u8* rect, s32 wrap);
    s32 FUN_00262ac0(void* font, s16* str, s32 x, f32* rect, s32 wrap);
    u8* FUN_00262c70(u8* font);
    void FUN_00262c78(u8* font, u32 a, u32* b);
#endif
#ifdef NON_MATCHING
    u32 Font_IsOutlineEnabled(CFontData* font) __asm__("FUN_00262c98");
    CRGBA* Font_GetOutlineColor(CFontData* font) __asm__("FUN_00262ca0");
    void Font_SetShadow(CFontData* font, u32 enabled, CRGBA* color) __asm__("FUN_00262ca8");
    u32 Font_IsShadowEnabled(CFontData* font) __asm__("FUN_00262cc8");
    CRGBA* Font_GetShadowColor(CFontData* font) __asm__("FUN_00262cd0");
    void Font_SetShadowOffset(CFontData* font, u32 val) __asm__("FUN_00262cd8");
    u32 Font_GetShadowOffset(CFontData* font) __asm__("FUN_00262ce0");
#else
    u32 FUN_00262c98(u8* font);
    u8* FUN_00262ca0(u8* font);
    void FUN_00262ca8(u8* font, u32 a, u32* b);
    u32 FUN_00262cc8(u8* font);
    u8* FUN_00262cd0(u8* font);
    void FUN_00262cd8(u8* font, u32 val);
    u32 FUN_00262ce0(u8* font);
#endif
}

#ifdef NON_MATCHING
static inline f32 Font_GetAspectScale(void) {
    return FUN_00262580();
}

static inline s32 Font_GetMaxGlyphWidth(CFontData* font) {
    return FUN_003e5d88(Font_GetFontData(font));
}

static inline s32 Font_GetLineHeight(CFontData* font) {
    return GlyphSet_GetHeight(Font_GetFontData(font));
}

static inline s32 Font_GetFontDataFlag(CFontData* font) {
    return FUN_003e5f60(Font_GetFontData(font));
}

static inline CFontGlyph* Font_FindLetterGlyph(CFontData* font, u16 ch) {
    return static_cast<CFontGlyph*>(GlyphSet_GetGlyphByCode(Font_GetFontData(font), static_cast<s16>(ch)));
}

static inline CFontGlyph* Font_FindButtonGlyph(CFontData* font, u16 ch) {
    return static_cast<CFontGlyph*>(GlyphSet_GetAltGlyphByCode(Font_GetFontData(font), static_cast<s16>(ch)));
}

#endif

#ifdef NON_MATCHING
struct ScriptGroup {
    s32 m_nNumPeds;     // 0x00
    u8 pad04[0x18];     // 0x04..0x1B
}; // 0x1C bytes

struct ScriptGroupManager {
    u8 pad00[0x108];            // 0x000..0x107
    ScriptGroup m_aGroups[1];   // 0x108
};

struct ScriptBuildingSwap {
    CEntity* m_pBuilding;       // 0x00
    s32 m_nNewModel;            // 0x04
    s32 m_nOldModel;            // 0x08
};

static inline CEntity* GetPedOrVehicleEntity(CPed* ped) {
    if (IsPedInVehicle(ped) != 0 && ped->m_pMyVehicle != NULL) {
        return ped->m_pMyVehicle;
    }
    return ped;
}

static inline CEntity* GetPedOrVehicleEntity(u8* pedRaw) {
    return GetPedOrVehicleEntity(reinterpret_cast<CPed*>(pedRaw));
}

static inline f32 ScriptParamFloat(s32 index) {
    return *(f32*)&ScriptParams[index];
}

void LocateCharCommand(u8* script, s32 opcode, u32* pIp) __asm__("FUN_00256e60");
void LocateCharCommand(u8* script, s32 opcode, u32* pIp) {
    bool skipCheck = false;
    bool is3d = (opcode > 0x88 && opcode < 0x8F);
    s32 debugFlag = CRunningScript_CollectLocateParameters(script, pIp, is3d);
    u8* ped = (u8*)CPedPool_GetAt(ms_pPedPool, ScriptParams[0]);
    if (!ped) {
        return;
    }
    CEntity* posEntity = GetPedOrVehicleEntity(ped);
    f32 x = posEntity->m_matrix.pos.x;
    f32 y = posEntity->m_matrix.pos.y;
    f32 z = posEntity->m_matrix.pos.z;
    s32 subOpcode = opcode - 0x80;
    bool result = false;
    switch (subOpcode) {
    case 3:
    case 4:
    case 5:
    case 12:
    case 13:
    case 14:
        if (!IsPedStopped(reinterpret_cast<CPed*>(ped))) {
            result = false;
            skipCheck = true;
        }
        break;
    }
    f32 targetX = ScriptParamFloat(1);
    f32 targetY = ScriptParamFloat(2);
    f32 targetZ = 0.0f;
    f32 radiusX, radiusY, radiusZ = 0.0f, drawDebug;
    if (is3d) {
        targetZ = ScriptParamFloat(3);
        if (targetZ == -100.0f || targetZ <= -250.0f) {
            targetZ = CWorld_FindGroundZForCoord(targetX, targetY);
        }
        radiusX = ScriptParamFloat(4);
        radiusY = ScriptParamFloat(5);
        radiusZ = ScriptParamFloat(6);
        drawDebug = ScriptParamFloat(7);
    } else {
        radiusX = ScriptParamFloat(3);
        radiusY = ScriptParamFloat(4);
        drawDebug = ScriptParamFloat(5);
    }
    if (!skipCheck) {
        bool inArea = false;
        if (is3d) {
            if (x >= targetX - radiusX && x <= targetX + radiusX &&
                y >= targetY - radiusY && y <= targetY + radiusY &&
                z >= targetZ - radiusZ && z <= targetZ + radiusZ) {
                inArea = true;
            }
        } else {
            if (x >= targetX - radiusX && x <= targetX + radiusX &&
                y >= targetY - radiusY && y <= targetY + radiusY) {
                inArea = true;
            }
        }
        if (inArea) {
            switch (subOpcode) {
            case 0:
            case 3:
            case 9:
            case 12:
                result = true;
                break;
            case 1:
            case 4:
            case 10:
            case 13:
                result = (IsPedInVehicle(ped) == 0);
                break;
            case 2:
            case 5:
            case 11:
            case 14:
                result = (IsPedInVehicle(ped) != 0);
                break;
            }
        }
    }
    UpdateCompareFlag(script, result);
    if (drawDebug != 0.0f) {
        if (is3d) {
            if (targetZ == -100.0f || targetZ <= -250.0f) {
                targetZ = CWorld_FindGroundZForCoord(targetX, targetY);
            }
            HighlightImportantArea(targetX - radiusX, targetY - radiusY, targetX + radiusX, targetY + radiusY, targetZ, debugFlag);
        } else {
            HighlightImportantArea(targetX - radiusX, targetY - radiusY, targetX + radiusX, targetY + radiusY, -100.0f, debugFlag);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00256e60);
#endif

#ifdef NON_MATCHING
void LocateCharCharCommand(CRunningScript* script, s32 opcode, u32* pIp) __asm__("FUN_00257280");
void LocateCharCharCommand(CRunningScript* script, s32 opcode, u32* pIp) {
    bool is3d = (opcode >= 0x8F && opcode <= 0x91);
    if (is3d) {
        CRunningScript_CollectParameters(script, pIp, 6, ScriptParams);
    } else {
        CRunningScript_CollectParameters(script, pIp, 5, ScriptParams);
    }
    CPed* ped1 = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0]));
    CPed* ped2 = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[1]));
    CEntity* entity1 = GetPedOrVehicleEntity(ped1);
    f32 x1 = entity1->m_matrix.pos.x;
    f32 y1 = entity1->m_matrix.pos.y;
    f32 z1 = entity1->m_matrix.pos.z;
    CEntity* entity2 = GetPedOrVehicleEntity(ped2);
    f32 x2 = entity2->m_matrix.pos.x;
    f32 y2 = entity2->m_matrix.pos.y;
    f32 z2 = entity2->m_matrix.pos.z;
    f32 radiusX = ScriptParamFloat(2);
    f32 radiusY = ScriptParamFloat(3);
    f32 radiusZ = 0.0f;
    f32 drawDebug;
    if (is3d) {
        radiusZ = ScriptParamFloat(4);
        drawDebug = ScriptParamFloat(5);
    } else {
        drawDebug = ScriptParamFloat(4);
    }
    bool inArea = false;
    if (is3d) {
        inArea = x1 >= x2 - radiusX && x1 <= x2 + radiusX &&
                 y1 >= y2 - radiusY && y1 <= y2 + radiusY &&
                 z1 >= z2 - radiusZ && z1 <= z2 + radiusZ;
    } else {
        inArea = x1 >= x2 - radiusX && x1 <= x2 + radiusX &&
                 y1 >= y2 - radiusY && y1 <= y2 + radiusY;
    }
    bool result = false;
    if (inArea) {
        switch (opcode) {
        case 0x86:
        case 0x8F:
            result = true;
            break;
        case 0x87:
        case 0x90:
            result = IsPedInVehicle(ped1) == 0;
            break;
        case 0x88:
        case 0x91:
            result = IsPedInVehicle(ped1) != 0;
            break;
        }
    }
    UpdateCompareFlag(reinterpret_cast<u8*>(script), result);
    if (drawDebug != 0.0f) {
        u32 debugId = reinterpret_cast<u32>(script) + reinterpret_cast<u32>(ped2) + script->m_nIp;
        if (is3d) {
            HighlightImportantArea(x2 - radiusX, y2 - radiusY, x2 + radiusX, y2 + radiusY, z2, debugId);
        } else {
            HighlightImportantArea(x2 - radiusX, y2 - radiusY, x2 + radiusX, y2 + radiusY, -100.0f, debugId);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00257280);
#endif

#ifdef NON_MATCHING
void LocateCharCarCommand(CRunningScript* script, s32 opcode, u32* pIp) __asm__("FUN_00257620");
void LocateCharCarCommand(CRunningScript* script, s32 opcode, u32* pIp) {
    bool is3d = (opcode >= 0x135 && opcode <= 0x137);
    if (is3d) {
        CRunningScript_CollectParameters(script, pIp, 6, ScriptParams);
    } else {
        CRunningScript_CollectParameters(script, pIp, 5, ScriptParams);
    }
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0]));
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1]));
    CEntity* posEntity = GetPedOrVehicleEntity(ped);
    f32 x1 = posEntity->m_matrix.pos.x;
    f32 y1 = posEntity->m_matrix.pos.y;
    f32 z1 = posEntity->m_matrix.pos.z;
    f32 x2 = vehicle->m_matrix.pos.x;
    f32 y2 = vehicle->m_matrix.pos.y;
    f32 z2 = vehicle->m_matrix.pos.z;
    f32 radiusX = ScriptParamFloat(2);
    f32 radiusY = ScriptParamFloat(3);
    f32 radiusZ = 0.0f;
    f32 drawDebug;
    if (is3d) {
        radiusZ = ScriptParamFloat(4);
        drawDebug = ScriptParamFloat(5);
    } else {
        drawDebug = ScriptParamFloat(4);
    }
    bool inArea = false;
    if (is3d) {
        inArea = x1 >= x2 - radiusX && x1 <= x2 + radiusX &&
                 y1 >= y2 - radiusY && y1 <= y2 + radiusY &&
                 z1 >= z2 - radiusZ && z1 <= z2 + radiusZ;
    } else {
        inArea = x1 >= x2 - radiusX && x1 <= x2 + radiusX &&
                 y1 >= y2 - radiusY && y1 <= y2 + radiusY;
    }
    bool result = false;
    if (inArea) {
        switch (opcode) {
        case 0x132:
        case 0x135:
            result = true;
            break;
        case 0x133:
        case 0x136:
            result = IsPedInVehicle(ped) == 0;
            break;
        case 0x134:
        case 0x137:
            result = IsPedInVehicle(ped) != 0;
            break;
        }
    }
    UpdateCompareFlag(reinterpret_cast<u8*>(script), result);
    if (drawDebug != 0.0f) {
        u32 debugId = reinterpret_cast<u32>(script) + reinterpret_cast<u32>(vehicle) + script->m_nIp;
        if (is3d) {
            HighlightImportantArea(x2 - radiusX, y2 - radiusY, x2 + radiusX, y2 + radiusY, z2, debugId);
        } else {
            HighlightImportantArea(x2 - radiusX, y2 - radiusY, x2 + radiusX, y2 + radiusY, -100.0f, debugId);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00257620);
#endif

#ifdef NON_MATCHING
void LocateCharObjectCommand(CRunningScript* script, s32 opcode, u32* pIp) __asm__("FUN_002579a0");
void LocateCharObjectCommand(CRunningScript* script, s32 opcode, u32* pIp) {
    bool is3d = (opcode >= 0x2C4 && opcode <= 0x2C6);
    if (is3d) {
        CRunningScript_CollectParameters(script, pIp, 6, ScriptParams);
    } else {
        CRunningScript_CollectParameters(script, pIp, 5, ScriptParams);
    }
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[0]));
    CObject* object = static_cast<CObject*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[1]));
    CEntity* posEntity = GetPedOrVehicleEntity(ped);
    f32 x1 = posEntity->m_matrix.pos.x;
    f32 y1 = posEntity->m_matrix.pos.y;
    f32 z1 = posEntity->m_matrix.pos.z;
    f32 x2 = object->m_matrix.pos.x;
    f32 y2 = object->m_matrix.pos.y;
    f32 z2 = object->m_matrix.pos.z;
    f32 radiusX = ScriptParamFloat(2);
    f32 radiusY = ScriptParamFloat(3);
    f32 radiusZ = 0.0f;
    f32 drawDebug;
    if (is3d) {
        radiusZ = ScriptParamFloat(4);
        drawDebug = ScriptParamFloat(5);
    } else {
        drawDebug = ScriptParamFloat(4);
    }
    bool inArea = false;
    if (is3d) {
        inArea = x1 >= x2 - radiusX && x1 <= x2 + radiusX &&
                 y1 >= y2 - radiusY && y1 <= y2 + radiusY &&
                 z1 >= z2 - radiusZ && z1 <= z2 + radiusZ;
    } else {
        inArea = x1 >= x2 - radiusX && x1 <= x2 + radiusX &&
                 y1 >= y2 - radiusY && y1 <= y2 + radiusY;
    }
    bool result = false;
    if (inArea) {
        switch (opcode) {
        case 0x2C1:
        case 0x2C4:
            result = true;
            break;
        case 0x2C2:
        case 0x2C5:
            result = IsPedInVehicle(ped) == 0;
            break;
        case 0x2C3:
        case 0x2C6:
            result = IsPedInVehicle(ped) != 0;
            break;
        }
    }
    UpdateCompareFlag(reinterpret_cast<u8*>(script), result);
    if (drawDebug != 0.0f) {
        u32 debugId = reinterpret_cast<u32>(script) + reinterpret_cast<u32>(object) + script->m_nIp;
        if (is3d) {
            HighlightImportantArea(x2 - radiusX, y2 - radiusY, x2 + radiusX, y2 + radiusY, z2, debugId);
        } else {
            HighlightImportantArea(x2 - radiusX, y2 - radiusY, x2 + radiusX, y2 + radiusY, -100.0f, debugId);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_002579a0);
#endif

#ifdef NON_MATCHING
void LocateCarCommand(u8* script, s32 opcode, u32* pIp) __asm__("FUN_00257d20");
void LocateCarCommand(u8* script, s32 opcode, u32* pIp) {
    bool skipCheck = false;
    bool is3d = (opcode > 0x103 && opcode < 0x106);
    s32 debugFlag = CRunningScript_CollectLocateParameters(script, pIp, is3d);
    u8* vehRaw = (u8*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    CEntity* vehicle = (CEntity*)vehRaw;
    if ((opcode == 0x103 || opcode == 0x105) && !IsVehicleStopped(reinterpret_cast<CVehicle*>(vehRaw))) {
        skipCheck = true;
    }
    f32 targetX = ScriptParamFloat(1);
    f32 targetY = ScriptParamFloat(2);
    f32 targetZ = 0.0f;
    f32 radiusX, radiusY, radiusZ = 0.0f, drawDebug;
    if (is3d) {
        targetZ = ScriptParamFloat(3);
        radiusX = ScriptParamFloat(4);
        radiusY = ScriptParamFloat(5);
        radiusZ = ScriptParamFloat(6);
        drawDebug = ScriptParamFloat(7);
    } else {
        radiusX = ScriptParamFloat(3);
        radiusY = ScriptParamFloat(4);
        drawDebug = ScriptParamFloat(5);
    }
    bool result = false;
    if (!skipCheck) {
        f32 x = vehicle->m_matrix.pos.x;
        f32 y = vehicle->m_matrix.pos.y;
        if (is3d) {
            f32 z = vehicle->m_matrix.pos.z;
            if (x >= targetX - radiusX && x <= targetX + radiusX &&
                y >= targetY - radiusY && y <= targetY + radiusY &&
                z >= targetZ - radiusZ && z <= targetZ + radiusZ) {
                result = true;
            }
        } else {
            if (x >= targetX - radiusX && x <= targetX + radiusX &&
                y >= targetY - radiusY && y <= targetY + radiusY) {
                result = true;
            }
        }
    }
    UpdateCompareFlag(script, result);
    if (drawDebug != 0.0f) {
        if (is3d) {
            HighlightImportantArea(targetX - radiusX, targetY - radiusY, targetX + radiusX, targetY + radiusY, targetZ, debugFlag);
        } else {
            HighlightImportantArea(targetX - radiusX, targetY - radiusY, targetX + radiusX, targetY + radiusY, -100.0f, debugFlag);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00257d20);
#endif

#ifdef NON_MATCHING
void LocateObjectCommand(u8* script, s32 opcode, u32* pIp) __asm__("FUN_00258000");
void LocateObjectCommand(u8* script, s32 opcode, u32* pIp) {
    bool is3d = (opcode == 0x305);
    s32 debugFlag = CRunningScript_CollectLocateParameters(script, pIp, is3d);
    CEntity* object = (CEntity*)CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]);
    f32 targetX = ScriptParamFloat(1);
    f32 targetY = ScriptParamFloat(2);
    f32 targetZ = 0.0f;
    f32 radiusX, radiusY, radiusZ = 0.0f, drawDebug;
    if (is3d) {
        targetZ = ScriptParamFloat(3);
        radiusX = ScriptParamFloat(4);
        radiusY = ScriptParamFloat(5);
        radiusZ = ScriptParamFloat(6);
        drawDebug = ScriptParamFloat(7);
    } else {
        radiusX = ScriptParamFloat(3);
        radiusY = ScriptParamFloat(4);
        drawDebug = ScriptParamFloat(5);
    }
    f32 x = object->m_matrix.pos.x;
    f32 y = object->m_matrix.pos.y;
    bool result = false;
    if (is3d) {
        f32 z = object->m_matrix.pos.z;
        if (x >= targetX - radiusX && x <= targetX + radiusX &&
            y >= targetY - radiusY && y <= targetY + radiusY &&
            z >= targetZ - radiusZ && z <= targetZ + radiusZ) {
            result = true;
        }
    } else {
        if (x >= targetX - radiusX && x <= targetX + radiusX &&
            y >= targetY - radiusY && y <= targetY + radiusY) {
            result = true;
        }
    }
    UpdateCompareFlag(script, result);
    if (drawDebug != 0.0f) {
        if (is3d) {
            HighlightImportantArea(targetX - radiusX, targetY - radiusY, targetX + radiusX, targetY + radiusY, targetZ, debugFlag);
        } else {
            HighlightImportantArea(targetX - radiusX, targetY - radiusY, targetX + radiusX, targetY + radiusY, -100.0f, debugFlag);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00258000);
#endif

#ifdef NON_MATCHING
void CharInAreaCheckCommand(u8* script, s32 opcode, u32* pIp) __asm__("FUN_00258258");
void CharInAreaCheckCommand(u8* script, s32 opcode, u32* pIp) {
    bool skipCheck = false;
    bool is3d = (opcode == 0x47 || (opcode > 0xFA && opcode < 0x100));
    s32 debugFlag = CRunningScript_CollectLocateParameters(script, pIp, is3d);
    u8* ped = (u8*)CPedPool_GetAt(ms_pPedPool, ScriptParams[0]);
    CEntity* posEntity = GetPedOrVehicleEntity(ped);
    f32 x = posEntity->m_matrix.pos.x;
    f32 y = posEntity->m_matrix.pos.y;
    f32 z = posEntity->m_matrix.pos.z;
    if ((opcode >= 0xF8 && opcode <= 0xFA) || (opcode >= 0xFD && opcode <= 0xFF)) {
        if (!IsPedStopped(reinterpret_cast<CPed*>(ped))) {
            skipCheck = true;
        }
    }
    f32 minZ = 0.0f;
    f32 maxZ = 0.0f;
    f32 x2, y2, drawDebug;
    if (is3d) {
        minZ = MinF(ScriptParamFloat(3), ScriptParamFloat(6));
        maxZ = MaxF(ScriptParamFloat(3), ScriptParamFloat(6));
        x2 = ScriptParamFloat(4);
        y2 = ScriptParamFloat(5);
        drawDebug = ScriptParamFloat(7);
    } else {
        x2 = ScriptParamFloat(3);
        y2 = ScriptParamFloat(4);
        drawDebug = ScriptParamFloat(5);
    }
    f32 minX = MinF(ScriptParamFloat(1), x2);
    f32 maxX = MaxF(ScriptParamFloat(1), x2);
    f32 minY = MinF(ScriptParamFloat(2), y2);
    f32 maxY = MaxF(ScriptParamFloat(2), y2);
    bool result = false;
    if (!skipCheck) {
        bool inArea = false;
        if (is3d) {
            if (x >= minX && x <= maxX && y >= minY && y <= maxY && z >= minZ && z <= maxZ) {
                inArea = true;
            }
        } else {
            if (x >= minX && x <= maxX && y >= minY && y <= maxY) {
                inArea = true;
            }
        }
        if (inArea) {
            switch (opcode) {
            case 0x46:
            case 0x47:
            case 0xF8:
            case 0xFD:
                result = true;
                break;
            case 0xF6:
            case 0xF9:
            case 0xFB:
            case 0xFE:
                result = (IsPedInVehicle(ped) == 0);
                break;
            case 0xF7:
            case 0xFA:
            case 0xFC:
            case 0xFF:
                result = (IsPedInVehicle(ped) != 0);
                break;
            }
        }
    }
    UpdateCompareFlag(script, result);
    if (drawDebug != 0.0f) {
        if (is3d) {
            HighlightImportantArea(minX, minY, maxX, maxY, (minZ + maxZ) * 0.5f, debugFlag);
        } else {
            HighlightImportantArea(minX, minY, maxX, maxY, -100.0f, debugFlag);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00258258);
#endif

#ifdef NON_MATCHING
void CarInAreaCheckCommand(u8* script, s32 opcode, u32* pIp) __asm__("FUN_002586b0");
void CarInAreaCheckCommand(u8* script, s32 opcode, u32* pIp) {
    bool skipCheck = false;
    bool is3d = (opcode == 0x54 || opcode == 0x101);
    s32 debugFlag = CRunningScript_CollectLocateParameters(script, pIp, is3d);
    u8* vehRaw = (u8*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    CEntity* vehicle = (CEntity*)vehRaw;
    if ((opcode == 0x100 || opcode == 0x101) && !IsVehicleStopped(reinterpret_cast<CVehicle*>(vehRaw))) {
        skipCheck = true;
    }
    f32 minZ = 0.0f;
    f32 maxZ = 0.0f;
    f32 x2, y2, drawDebug;
    if (is3d) {
        minZ = MinF(ScriptParamFloat(3), ScriptParamFloat(6));
        maxZ = MaxF(ScriptParamFloat(3), ScriptParamFloat(6));
        x2 = ScriptParamFloat(4);
        y2 = ScriptParamFloat(5);
        drawDebug = ScriptParamFloat(7);
    } else {
        x2 = ScriptParamFloat(3);
        y2 = ScriptParamFloat(4);
        drawDebug = ScriptParamFloat(5);
    }
    f32 minX = MinF(ScriptParamFloat(1), x2);
    f32 maxX = MaxF(ScriptParamFloat(1), x2);
    f32 minY = MinF(ScriptParamFloat(2), y2);
    f32 maxY = MaxF(ScriptParamFloat(2), y2);
    bool result = false;
    if (!skipCheck) {
        f32 x = vehicle->m_matrix.pos.x;
        f32 y = vehicle->m_matrix.pos.y;
        if (is3d) {
            f32 z = vehicle->m_matrix.pos.z;
            if (x >= minX && x <= maxX && y >= minY && y <= maxY && z >= minZ && z <= maxZ) {
                result = true;
            }
        } else {
            if (x >= minX && x <= maxX && y >= minY && y <= maxY) {
                result = true;
            }
        }
    }
    UpdateCompareFlag(script, result);
    if (drawDebug != 0.0f) {
        if (is3d) {
            HighlightImportantArea(minX, minY, maxX, maxY, (minZ + maxZ) * 0.5f, debugFlag);
        } else {
            HighlightImportantArea(minX, minY, maxX, maxY, -100.0f, debugFlag);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_002586b0);
#endif

#ifdef NON_MATCHING
void ObjectInAreaCheckCommand(u8* script, s32 opcode, u32* pIp) __asm__("FUN_002589a8");
void ObjectInAreaCheckCommand(u8* script, s32 opcode, u32* pIp) {
    bool is3d = (opcode == 0x308);
    s32 debugFlag = CRunningScript_CollectLocateParameters(script, pIp, is3d);
    CEntity* object = (CEntity*)CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]);
    f32 minZ = 0.0f;
    f32 maxZ = 0.0f;
    f32 x2, y2, drawDebug;
    if (is3d) {
        minZ = MinF(ScriptParamFloat(3), ScriptParamFloat(6));
        maxZ = MaxF(ScriptParamFloat(3), ScriptParamFloat(6));
        x2 = ScriptParamFloat(4);
        y2 = ScriptParamFloat(5);
        drawDebug = ScriptParamFloat(7);
    } else {
        x2 = ScriptParamFloat(3);
        y2 = ScriptParamFloat(4);
        drawDebug = ScriptParamFloat(5);
    }
    f32 minX = MinF(ScriptParamFloat(1), x2);
    f32 maxX = MaxF(ScriptParamFloat(1), x2);
    f32 minY = MinF(ScriptParamFloat(2), y2);
    f32 maxY = MaxF(ScriptParamFloat(2), y2);
    f32 x = object->m_matrix.pos.x;
    f32 y = object->m_matrix.pos.y;
    bool result = false;
    if (is3d) {
        f32 z = object->m_matrix.pos.z;
        if (x >= minX && x <= maxX && y >= minY && y <= maxY && z >= minZ && z <= maxZ) {
            result = true;
        }
    } else {
        if (x >= minX && x <= maxX && y >= minY && y <= maxY) {
            result = true;
        }
    }
    UpdateCompareFlag(script, result);
    if (drawDebug != 0.0f) {
        if (is3d) {
            HighlightImportantArea(minX, minY, maxX, maxY, (minZ + maxZ) * 0.5f, debugFlag);
        } else {
            HighlightImportantArea(minX, minY, maxX, maxY, -100.0f, debugFlag);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_002589a8);
#endif

#ifdef NON_MATCHING
struct RunningScriptView {
    u8 pad00[0x1FC];
    u32 m_nField1FC;   // 0x1FC
    u32 m_nField200;   // 0x200
    u16 m_nSP;         // 0x204
    u8 pad206[0x07];   // 0x206
    u8 m_bFlag20D;     // 0x20D
    u8 m_bFlag20E;     // 0x20E
};

void CheckMissionSkip(u8* scriptRaw) __asm__("FUN_00258c18");
void CheckMissionSkip(u8* scriptRaw) {
    RunningScriptView* script = (RunningScriptView*)scriptRaw;
    if (script->m_bFlag20D != 0 && D_004CD3D4 != 0 && *(s32*)(CTheScripts_ScriptSpace + D_004CD3D4) == 1) {
        u8* playerEntry = gPlayers + (u8)PlayerInFocus * 100;
        if (IsPlayerWasted(playerEntry) != 0 || IsPlayerBusted(playerEntry) != 0) {
            u16 stackDepth = script->m_nSP;
            while (stackDepth > 1) {
                stackDepth--;
            }
            script->m_nSP = stackDepth;
            CRunningScript_ReturnFromGosubOrFunction(scriptRaw);
            script->m_nField1FC = 0;
            FUN_003af468();
            *(u32*)(CTheScripts_ScriptSpace + D_004CD3D4) = 0;
            script->m_bFlag20E = 1;
            script->m_nField200 = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00258c18);
#endif

#ifdef NON_MATCHING
struct ScriptStatEntry {
    u8 pad00[0x06];
    s16 m_nStat2;      // 0x06
    s16 m_nStat3;      // 0x08
    s16 m_nStat4;      // 0x0A
    s16 m_nStat5;      // 0x0C
    s16 m_nStat6;      // 0x0E
    s16 m_nStat7;      // 0x10
    u8 pad12[0x10];    // 0x12
    s16 m_nStat12;     // 0x22
    s16 m_nStat13;     // 0x24
    s16 m_nStat14;     // 0x26
    s16 m_nStat15;     // 0x28
    s16 m_nStat16;     // 0x2A
    s16 m_nStat17;     // 0x2C
    s16 m_nStat18;     // 0x2E
    s16 m_nStat19;     // 0x30
};

s32 GetScriptZoneStat(void* unused, s16 zoneIndex, s16 statId) __asm__("FUN_00258d38");
s32 GetScriptZoneStat(void* unused, s16 zoneIndex, s16 statId) {
    (void)unused;
    ScriptStatEntry* entry = (ScriptStatEntry*)GetPad(zoneIndex);
    switch (statId) {
    case 0: return CPad_GetLeftStickX(entry);
    case 1: return CPad_GetLeftStickY(entry);
    case 2: return entry->m_nStat2;
    case 3: return entry->m_nStat3;
    case 4: return entry->m_nStat4;
    case 5: return entry->m_nStat5;
    case 6: return entry->m_nStat6;
    case 7: return entry->m_nStat7;
    case 8: return (s16)FUN_00287410(entry);
    case 9: return (s16)FUN_00287430(entry);
    case 10: return (s16)FUN_00287450(entry);
    case 11: return (s16)FUN_00287470(entry);
    case 12: return entry->m_nStat12;
    case 13: return entry->m_nStat13;
    case 14: return entry->m_nStat14;
    case 15: return entry->m_nStat15;
    case 16: return entry->m_nStat16;
    case 17: return entry->m_nStat17;
    case 18: return entry->m_nStat18;
    case 19: return entry->m_nStat19;
    default: return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00258d38);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (jump table in rodata)
s32 CheckMissionZonePair(void* unused, s32 zoneId, s32 category) __asm__("FUN_00258e60");
s32 CheckMissionZonePair(void* unused, s32 zoneId, s32 category) {
    (void)unused;
    if (zoneId == -1) {
        return 0;
    }
    if (category == 0x31) {
        if (zoneId >= 0) {
            if (zoneId < 0xC) {
                return 1;
            }
            if (zoneId < 0x31) {
                return 0;
            }
        }
    } else if (category == 0x32) {
        switch (zoneId) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
        case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23:
        case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31:
        case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39:
        case 44: case 45:
            return 1;
        case 40: case 41: case 42: case 43:
        case 46: case 47: case 48:
            return 0;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00258e60);
#endif

#ifdef NON_MATCHING
void LocateGroupCommand(CRunningScript* script, s32 opcode, u32* pIp) __asm__("FUN_00258ed0");
void LocateGroupCommand(CRunningScript* script, s32 opcode, u32* pIp) {
    bool skipCheck = false;
    bool is3d = !(opcode >= 0x190 && opcode < 0x196);
    s32 debugFlag = CRunningScript_CollectLocateParameters(script, pIp, is3d);
    f32 targetX = *ScriptParamPointers[1];
    f32 targetY = *ScriptParamPointers[2];
    f32 targetZ = 0.0f;
    f32 radiusX, radiusY, radiusZ = 0.0f, drawDebug;
    if (is3d) {
        targetZ = ScriptParamFloat(3);
        radiusX = ScriptParamFloat(4);
        radiusY = ScriptParamFloat(5);
        radiusZ = ScriptParamFloat(6);
        drawDebug = ScriptParamFloat(7);
    } else {
        radiusX = ScriptParamFloat(3);
        radiusY = ScriptParamFloat(4);
        drawDebug = ScriptParamFloat(5);
    }
    ScriptGroupManager* groupMgr = static_cast<ScriptGroupManager*>(FUN_0011b680());
    s32 groupIndex = ScriptParams[0];
    s32 count = groupMgr->m_aGroups[groupIndex].m_nNumPeds;
    bool allMatch = true;
    for (s32 i = 0; i < count; i++) {
        CPed* ped = static_cast<CPed*>(FUN_0011b608(groupMgr, groupIndex, i));
        if (ped->IsPed()) {
            CEntity* posEntity = GetPedOrVehicleEntity(ped);
            f32 x = posEntity->m_matrix.pos.x;
            f32 y = posEntity->m_matrix.pos.y;
            f32 z = posEntity->m_matrix.pos.z;
            if (opcode >= 0x193 && opcode < 0x196 &&
                !IsPedStopped(ped)) {
                allMatch = false;
                skipCheck = true;
            }
            if (!skipCheck) {
                bool inArea = false;
                if (is3d) {
                    inArea = x >= targetX - radiusX && x <= targetX + radiusX &&
                             y >= targetY - radiusY && y <= targetY + radiusY &&
                             z >= targetZ - radiusZ && z <= targetZ + radiusZ;
                } else {
                    inArea = x >= targetX - radiusX && x <= targetX + radiusX &&
                             y >= targetY - radiusY && y <= targetY + radiusY;
                }
                bool match = false;
                if (inArea) {
                    switch (opcode) {
                    case 0x190:
                    case 0x193:
                        match = true;
                        break;
                    case 0x191:
                    case 0x194:
                        match = IsPedInVehicle(ped) == 0;
                        break;
                    case 0x192:
                    case 0x195:
                        match = IsPedInVehicle(ped) != 0;
                        break;
                    }
                }
                if (!match) {
                    allMatch = false;
                }
            }
        }
    }
    UpdateCompareFlag(reinterpret_cast<u8*>(script), allMatch);
    if (drawDebug != 0.0f) {
        if (is3d) {
            HighlightImportantArea(targetX - radiusX, targetY - radiusY, targetX + radiusX, targetY + radiusY, targetZ, debugFlag);
        } else {
            HighlightImportantArea(targetX - radiusX, targetY - radiusY, targetX + radiusX, targetY + radiusY, -100.0f, debugFlag);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00258ed0);
#endif

#ifdef NON_MATCHING
void LocateGroupCharCommand(CRunningScript* script, s32 opcode, u32* pIp) __asm__("FUN_002592b0");
void LocateGroupCharCommand(CRunningScript* script, s32 opcode, u32* pIp) {
    bool is3d = !(opcode > 0x195 && opcode < 0x199);
    if (is3d) {
        CRunningScript_CollectParameters(script, pIp, 6, ScriptParams);
    } else {
        CRunningScript_CollectParameters(script, pIp, 5, ScriptParams);
    }
    CPed* targetPed = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[1]));
    CEntity* targetEntity = GetPedOrVehicleEntity(targetPed);
    f32 targetX = targetEntity->m_matrix.pos.x;
    f32 targetY = targetEntity->m_matrix.pos.y;
    f32 targetZ = targetEntity->m_matrix.pos.z;
    f32 radiusX = ScriptParamFloat(2);
    f32 radiusY = ScriptParamFloat(3);
    f32 radiusZ = 0.0f;
    f32 drawDebug;
    if (is3d) {
        radiusZ = ScriptParamFloat(4);
        drawDebug = ScriptParamFloat(5);
    } else {
        drawDebug = ScriptParamFloat(4);
    }
    bool allMatch = true;
    ScriptGroupManager* groupMgr = static_cast<ScriptGroupManager*>(FUN_0011b680());
    s32 groupIndex = ScriptParams[0];
    s32 count = groupMgr->m_aGroups[groupIndex].m_nNumPeds;
    for (u16 i = 0; (s32)i < count && allMatch; i++) {
        CPed* ped = static_cast<CPed*>(FUN_0011b608(groupMgr, groupIndex, i));
        if (!ped->IsPed()) {
            continue;
        }
        CEntity* posEntity = GetPedOrVehicleEntity(ped);
        f32 x = posEntity->m_matrix.pos.x;
        f32 y = posEntity->m_matrix.pos.y;
        bool inArea = false;
        if (is3d) {
            f32 z = posEntity->m_matrix.pos.z;
            inArea = x >= targetX - radiusX && x <= targetX + radiusX &&
                     y >= targetY - radiusY && y <= targetY + radiusY &&
                     z >= targetZ - radiusZ && z <= targetZ + radiusZ;
        } else {
            inArea = x >= targetX - radiusX && x <= targetX + radiusX &&
                     y >= targetY - radiusY && y <= targetY + radiusY;
        }
        bool match = false;
        if (inArea) {
            if (opcode == 0x197) {
                match = IsPedInVehicle(ped) == 0;
            } else if (opcode == 0x196) {
                match = true;
            } else if (opcode == 0x198) {
                match = IsPedInVehicle(ped) != 0;
            } else {
                allMatch = false;
                continue;
            }
        }
        if (!match) {
            allMatch = false;
        }
    }
    UpdateCompareFlag(reinterpret_cast<u8*>(script), allMatch);
    if (drawDebug != 0.0f) {
        u32 debugId = reinterpret_cast<u32>(script) + script->m_nIp;
        if (is3d) {
            HighlightImportantArea(targetX - radiusX, targetY - radiusY, targetX + radiusX, targetY + radiusY, targetZ, debugId);
        } else {
            HighlightImportantArea(targetX - radiusX, targetY - radiusY, targetX + radiusX, targetY + radiusY, -100.0f, debugId);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_002592b0);
#endif

#ifdef NON_MATCHING
void LocateGroupCarCommand(CRunningScript* script, s32 opcode, u32* pIp) __asm__("FUN_002596e8");
void LocateGroupCarCommand(CRunningScript* script, s32 opcode, u32* pIp) {
    bool is3d = !(opcode > 0x198 && opcode < 0x19C);
    if (is3d) {
        CRunningScript_CollectParameters(script, pIp, 6, ScriptParams);
    } else {
        CRunningScript_CollectParameters(script, pIp, 5, ScriptParams);
    }
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1]));
    f32 targetX = vehicle->m_matrix.pos.x;
    f32 targetY = vehicle->m_matrix.pos.y;
    f32 targetZ = vehicle->m_matrix.pos.z;
    f32 radiusX = ScriptParamFloat(2);
    f32 radiusY = ScriptParamFloat(3);
    f32 radiusZ = 0.0f;
    f32 drawDebug;
    if (is3d) {
        radiusZ = ScriptParamFloat(4);
        drawDebug = ScriptParamFloat(5);
    } else {
        drawDebug = ScriptParamFloat(4);
    }
    bool allMatch = true;
    ScriptGroupManager* groupMgr = static_cast<ScriptGroupManager*>(FUN_0011b680());
    s32 groupIndex = ScriptParams[0];
    s32 count = groupMgr->m_aGroups[groupIndex].m_nNumPeds;
    for (u16 i = 0; (s32)i < count && allMatch; i += 2) {
        CPed* ped = static_cast<CPed*>(FUN_0011b608(groupMgr, groupIndex, i));
        if (!ped->IsPed()) {
            continue;
        }
        CEntity* posEntity = ped;
        if (IsPedInVehicle(ped) != 0) {
            posEntity = ped->m_pMyVehicle;
        }
        f32 x = posEntity->m_matrix.pos.x;
        f32 y = posEntity->m_matrix.pos.y;
        bool inArea = false;
        if (is3d) {
            f32 z = posEntity->m_matrix.pos.z;
            inArea = x >= targetX - radiusX && x <= targetX + radiusX &&
                     y >= targetY - radiusY && y <= targetY + radiusY &&
                     z >= targetZ - radiusZ && z <= targetZ + radiusZ;
        } else {
            inArea = x >= targetX - radiusX && x <= targetX + radiusX &&
                     y >= targetY - radiusY && y <= targetY + radiusY;
        }
        bool match = false;
        if (inArea) {
            if (opcode == 0x19A) {
                match = (IsPedInVehicle(ped) == 0);
            } else if (opcode == 0x199) {
                match = true;
            } else if (opcode == 0x19B) {
                match = (IsPedInVehicle(ped) != 0);
            } else {
                allMatch = false;
                continue;
            }
        }
        if (!match) {
            allMatch = false;
        }
    }
    script->UpdateCompareFlag(allMatch);
    if (drawDebug != 0.0f) {
        u32 debugId = reinterpret_cast<u32>(script) + script->m_nIp;
        if (is3d) {
            HighlightImportantArea(targetX - radiusX, targetY - radiusY, targetX + radiusX, targetY + radiusY,
                         targetZ, debugId);
        } else {
            HighlightImportantArea(targetX - radiusX, targetY - radiusY, targetX + radiusX, targetY + radiusY,
                         -100.0f, debugId);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_002596e8);
#endif

#ifdef NON_MATCHING
void CollectiveInAreaCheckCommand(CRunningScript* script, s32 opcode, u32* pIp) __asm__("FUN_00259af8");
void CollectiveInAreaCheckCommand(CRunningScript* script, s32 opcode, u32* pIp) {
    bool skipCheck = false;
    bool is3d = !(opcode == 0x19C || (opcode > 0x19D && opcode < 0x1A3));
    f32 minZ = 0.0f;
    f32 maxZ = 0.0f;
    f32 x2, y2, drawDebug;
    if (is3d) {
        CRunningScript_CollectParameters(script, pIp, 8, ScriptParams);
        minZ = MinF(ScriptParamFloat(3), ScriptParamFloat(6));
        maxZ = MaxF(ScriptParamFloat(3), ScriptParamFloat(6));
        x2 = ScriptParamFloat(4);
        y2 = ScriptParamFloat(5);
        drawDebug = ScriptParamFloat(7);
    } else {
        CRunningScript_CollectParameters(script, pIp, 6, ScriptParams);
        x2 = ScriptParamFloat(3);
        y2 = ScriptParamFloat(4);
        drawDebug = ScriptParamFloat(5);
    }
    f32 minX = MinF(ScriptParamFloat(1), x2);
    f32 maxX = MaxF(ScriptParamFloat(1), x2);
    f32 minY = MinF(ScriptParamFloat(2), y2);
    f32 maxY = MaxF(ScriptParamFloat(2), y2);
    bool allMatch = true;
    ScriptGroupManager* groupMgr = static_cast<ScriptGroupManager*>(FUN_0011b680());
    s32 groupIndex = ScriptParams[0];
    s32 count = groupMgr->m_aGroups[groupIndex].m_nNumPeds;
    for (u16 i = 0; (s32)i < count && allMatch; i += 2) {
        CPed* ped = static_cast<CPed*>(FUN_0011b608(groupMgr, groupIndex, i));
        if (!ped->IsPed()) {
            continue;
        }
        CEntity* posEntity = ped;
        if (IsPedInVehicle(ped) != 0) {
            posEntity = ped->m_pMyVehicle;
        }
        f32 x = posEntity->m_matrix.pos.x;
        f32 y = posEntity->m_matrix.pos.y;
        f32 z = posEntity->m_matrix.pos.z;
        s32 subOpcode = opcode - 0x19C;
        switch (subOpcode) {
        case 4:
        case 5:
        case 6:
            if (!IsPedStopped(ped)) {
                allMatch = false;
                skipCheck = true;
            }
            break;
        }
        if (!skipCheck) {
            bool inArea = false;
            if (is3d) {
                inArea = x >= minX && x <= maxX && y >= minY && y <= maxY &&
                         z >= minZ && z <= maxZ;
            } else {
                inArea = x >= minX && x <= maxX && y >= minY && y <= maxY;
            }
            bool match = false;
            if (inArea) {
                switch (subOpcode) {
                case 0:
                case 4:
                    match = true;
                    break;
                case 2:
                case 5:
                    match = (IsPedInVehicle(ped) == 0);
                    break;
                case 3:
                case 6:
                    match = (IsPedInVehicle(ped) != 0);
                    break;
                }
            }
            if (!match) {
                allMatch = false;
            }
        }
    }
    script->UpdateCompareFlag(allMatch);
    if (drawDebug != 0.0f) {
        u32 debugId = reinterpret_cast<u32>(script) + script->m_nIp;
        if (is3d) {
            HighlightImportantArea(minX, minY, maxX, maxY, (minZ + maxZ) * 0.5f, debugId);
        } else {
            HighlightImportantArea(minX, minY, maxX, maxY, -100.0f, debugId);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00259af8);
#endif

#ifdef NON_MATCHING
void SaveAllScripts(u8* buf, s32* size) __asm__("FUN_00259f70");
void SaveAllScripts(u8* buf, s32* size) {
    s32 numScripts = 0;
    u32 varSpaceSize = *reinterpret_cast<u32*>(CTheScripts_ScriptSpace + 3);
    for (CRunningScript* script = CTheScripts_pActiveScripts; script != NULL; script = script->m_pNext) {
        numScripts++;
    }
    s32 totalSize = numScripts * 0x218 + varSpaceSize;
    *size = totalSize + 0x6CC;
    buf[0] = 'S';
    buf[1] = 'C';
    buf[2] = 'R';
    buf[3] = 0;
    *reinterpret_cast<s32*>(buf + 4) = totalSize + 0x6C4;
    *reinterpret_cast<u32*>(buf + 8) = varSpaceSize;
    u8* dst = buf + 0xC;
    for (u32 i = 0; i < varSpaceSize; i++) {
        *dst++ = CTheScripts_ScriptSpace[i];
    }
    u32* dst32 = reinterpret_cast<u32*>(dst);
    dst32[0] = 0x6B8;
    dst32[1] = D_004CD3D4;
    dst32[2] = D_004CD1CC;
    dst32 += 3;
    ScriptBuildingSwap* swaps = reinterpret_cast<ScriptBuildingSwap*>(D_00740728);
    for (s32 i = 0; i < 80; i++) {
        CEntity* entity = swaps[i].m_pBuilding;
        u32 type = 0;
        s32 handle = 0;
        if (entity != NULL) {
            if (entity->GetIsATreadable()) {
                type = 1;
                handle = FUN_00478980(D_00487AA0, entity) + 1;
            } else {
                type = 2;
                handle = FUN_004789a0(ms_pBuildingPool, entity) + 1;
            }
        }
        dst32[0] = type;
        dst32[1] = handle;
        dst32[2] = swaps[i].m_nNewModel;
        dst32[3] = swaps[i].m_nOldModel;
        dst32 += 4;
    }
    CEntity** invisibleEntities = reinterpret_cast<CEntity**>(D_00740AE8);
    for (s32 i = 0; i < 52; i++) {
        CEntity* entity = invisibleEntities[i];
        u32 type = 0;
        s32 handle = 0;
        if (entity != NULL) {
            u32 entityType = entity->GetEntityTypeMask();
            if (entityType == 0x2) {
                if (entity->GetIsATreadable()) {
                    type = 1;
                    handle = FUN_00478980(D_00487AA0, entity) + 1;
                } else {
                    type = 2;
                    handle = FUN_004789a0(ms_pBuildingPool, entity) + 1;
                }
            } else if (entityType == 0x8) {
                type = 3;
                handle = FUN_004789c0(ms_pObjectPool, entity) + 1;
            } else if (entityType == 0xC) {
                type = 4;
                handle = FUN_004789e0(gDummyPool, entity) + 1;
            }
        }
        dst32[0] = type;
        dst32[1] = handle;
        dst32 += 2;
    }
    *reinterpret_cast<u8*>(dst32) = D_004CD3E6;
    *(reinterpret_cast<u8*>(dst32) + 1) = D_004CD2A8;
    *reinterpret_cast<u16*>(reinterpret_cast<u8*>(dst32) + 2) = 0;
    dst32[1] = D_004CD3D8;
    dst32[2] = D_004CD3E8;
    *reinterpret_cast<u16*>(dst32 + 3) = D_004CD3EE;
    *reinterpret_cast<u16*>(reinterpret_cast<u8*>(dst32 + 3) + 2) = D_004CD3EC;
    dst32[4] = numScripts;
    u8* scriptDst = reinterpret_cast<u8*>(dst32 + 5);
    for (CRunningScript* script = CTheScripts_pActiveScripts; script != NULL; script = script->m_pNext) {
        u8* scriptSrc = reinterpret_cast<u8*>(script);
        for (u32 i = 0; i < 0x218; i++) {
            *scriptDst++ = scriptSrc[i];
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00259f70);
#endif

#ifdef NON_MATCHING
bool LoadAllScripts(u8* buf) __asm__("FUN_0025a348");
bool LoadAllScripts(u8* buf) {
    u32 varSpaceSize = *reinterpret_cast<u32*>(buf + 8);
    u8* src = buf + 0xC;
    if (CTheScripts_ScriptSpace[0] == src[0] && CTheScripts_ScriptSpace[4] == src[4]) {
        for (u32 offset = 0; offset < varSpaceSize; offset += 4, src += 4) {
            if (offset < 8 || CTheScripts_FindScriptIndexByHash(offset) != -1) {
                *reinterpret_cast<u32*>(CTheScripts_ScriptSpace + offset) = *reinterpret_cast<u32*>(src);
            } else {
                ZeroMemory(CTheScripts_ScriptSpace + offset, 0, 4);
            }
        }
        return true;
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025a348);
#endif

#ifdef NON_MATCHING
void ClearSpaceForMissionEntity(const CVectorPad& pos, CEntity* entity, CRunningScript* script) __asm__("FUN_0025a428");
void ClearSpaceForMissionEntity(const CVectorPad& pos, CEntity* entity, CRunningScript* script) {
    (void)script;
    s16 count = 0;
    CEntity* entities[16];
    CColPoint colPoints[4];
    f32 lineValues[4];

    if (D_0050C950 == 0) {
        D_0050C950 = 1;
    }
    CBaseModelInfo* entityModel = CModelInfo::GetModelInfo(entity->m_nModelIndex);
    f32 boundRadius = entityModel->GetColModel()->m_boundSphere.m_fRadius;
    CWorld_FindObjectsKindaColliding(boundRadius, &pos, 0, &count, 16, entities, 0, 1, 1, 0, 0);
    if (count > 0) {
        for (s32 i = 0; i < count; i++) {
            CEntity* found = entities[i];
            if (found != entity && found->IsPed()) {
                if (IsPedInVehicle(found) != 0) {
                    entities[i] = NULL;
                }
            }
        }
        for (s32 i = 0; i < count; i++) {
            CEntity* found = entities[i];
            if (found == entity || found == NULL) {
                continue;
            }
            CBaseModelInfo* foundModel = CModelInfo::GetModelInfo(found->m_nModelIndex);
            s32 colRes;
            if (entityModel->GetColModel()->m_nLevel == 0) {
                colRes = CCollision_ProcessColModels(entity, entityModel->GetColModel(), found, foundModel->GetColModel(),
                                      D_0050C150, NULL, NULL);
            } else {
                for (u16 j = 0; j < 4; j++) {
                    lineValues[j] = 1.0f;
                }
                colRes = CCollision_ProcessColModels(entity, entityModel->GetColModel(), found, foundModel->GetColModel(),
                                      D_0050C150, colPoints, lineValues);
            }
            if (colRes > 0) {
                if (found->IsVehicle()) {
                    CVehicle* vehicle = static_cast<CVehicle*>(found);
                    if (!vehicle->m_bIsLocked && vehicle->CanBeDeleted()) {
                        if (vehicle->m_pDriver != NULL) {
                            CPopulation_RemovePed(vehicle->m_pDriver);
                            vehicle->SetDriver(NULL);
                        }
                        for (s32 p = 0; p < vehicle->m_nMaxPassengers; p++) {
                            if (vehicle->GetPassenger(p) != NULL) {
                                CPopulation_RemovePed(vehicle->GetPassenger(p));
                                vehicle->SetPassenger(p, NULL);
                            }
                        }
                        CCarCtrl_RemoveFromInterestingVehicleList(vehicle);
                        CWorld_Remove(vehicle, 1);
                        if (vehicle != NULL) {
                            vehicle->DestroyEntity(3);
                        }
                    }
                } else if (found->IsPed()) {
                    if (IsPedPlayer(found) == 0 && FUN_001ffa80(found) != 0) {
                        CPopulation_RemovePed(found);
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025a428);
#endif

#ifdef NON_MATCHING
void HighlightImportantArea(f32 x1, f32 y1, f32 x2, f32 y2, f32 z, u32 id) __asm__("FUN_0025a810");
void HighlightImportantArea(f32 x1, f32 y1, f32 x2, f32 y2, f32 z, u32 id) {
    f32 minX = MinF(x1, x2);
    f32 maxX = MaxF(x1, x2);
    f32 minY = MinF(y1, y2);
    f32 maxY = MaxF(y1, y2);
    f32 pos[3];
    pos[0] = (minX + maxX) * 0.5f;
    pos[1] = (minY + maxY) * 0.5f;
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(pos[0], pos[1]) + 2.0f;
    }
    pos[2] = z;
    FUN_0038e020(maxX - pos[0], 0, 0, pos[1] - maxY, id, 2, 0, pos, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025a810);
#endif

INCLUDE_ASM("asm/nonmatchings/thescripts2", func_0025A928);

#ifdef NON_MATCHING
s32 AddPedsInAreaToCollective(s32 groupIndex, f32 x, f32 y, f32 z, f32 radius) __asm__("FUN_0025a930");
s32 AddPedsInAreaToCollective(s32 groupIndex, f32 x, f32 y, f32 z, f32 radius) {
    s16 count;
    CEntity* entities[64];
    f32 pos[3];
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    CWorld_FindObjectsInRange(radius, pos, 1, &count, 64, entities, 0, 1, 1);
    for (u32 i = 0; i < (u16)count; i++) {
        CEntity* entity = entities[i];
        if (entity->IsVehicle()) {
            CVehicle* vehicle = static_cast<CVehicle*>(entity);
            CPed* driver = vehicle->m_pDriver;
            if (driver != NULL && IsPedPlayer(driver) == 0 &&
                driver->CharCreatedBy != CPed::MISSION_CHAR && driver->m_nPedType != PEDTYPE_COP) {
                if (FUN_0011b3f0(FUN_0011b680(), groupIndex, driver) == 0) {
                    return 0;
                }
            }
            for (u32 p = 0; p < vehicle->m_nMaxPassengers; p++) {
                if (vehicle->GetPassenger(p) != NULL) {
                    CPed* passenger = vehicle->GetPassenger(p);
                    if (IsPedPlayer(passenger) == 0 &&
                        passenger->CharCreatedBy != CPed::MISSION_CHAR && passenger->m_nPedType != PEDTYPE_COP) {
                        if (FUN_0011b3f0(FUN_0011b680(), groupIndex, passenger) == 0) {
                            return 0;
                        }
                    }
                }
            }
        } else if (entity->IsPed()) {
            CPed* ped = static_cast<CPed*>(entity);
            if (IsPedPlayer(ped) == 0 && ped->CharCreatedBy != CPed::MISSION_CHAR && ped->m_nPedType != PEDTYPE_COP) {
                if (FUN_0011b3f0(FUN_0011b680(), groupIndex, ped) == 0) {
                    return 0;
                }
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025a930);
#endif

#ifdef NON_MATCHING
s32 AddPedsInVehicleToCollective(s32 groupIndex, s32 vehicleIndex) __asm__("FUN_0025ab70");
s32 AddPedsInVehicleToCollective(s32 groupIndex, s32 vehicleIndex) {
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, vehicleIndex));
    CPed* driver = vehicle->m_pDriver;
    if (driver != NULL && IsPedPlayer(driver) == 0 &&
        driver->CharCreatedBy != CPed::MISSION_CHAR && driver->m_nPedType != PEDTYPE_COP) {
        if (FUN_0011b3f0(FUN_0011b680(), groupIndex, driver) == 0) {
            return 0;
        }
    }
    for (u32 p = 0; p < vehicle->m_nMaxPassengers; p++) {
        if (vehicle->GetPassenger(p) != NULL) {
            CPed* passenger = vehicle->GetPassenger(p);
            if (IsPedPlayer(passenger) == 0 &&
                passenger->CharCreatedBy != CPed::MISSION_CHAR && passenger->m_nPedType != PEDTYPE_COP) {
                if (FUN_0011b3f0(FUN_0011b680(), groupIndex, passenger) == 0) {
                    return 0;
                }
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025ab70);
#endif

#ifdef NON_MATCHING
bool IsPedStopped(CPed* ped) __asm__("FUN_0025acc0");
bool IsPedStopped(CPed* ped) {
    if (ped->IsPedInVehicle() != 0 && ped->m_pMyVehicle != NULL) {
        if (ped->m_pMyVehicle->m_fDistanceTravelled > ms_fTimeStep * 0.01f) {
            return false;
        }
        return true;
    }
    if (ped->m_nMoveState < CPed::PEDMOVE_STILL) {
        if (ped->m_nPedState == CPed::PED_FIGHT) {
            return false;
        }
        if (ped->bIsInTheAir || ped->bIsLanding) {
            return false;
        }
        if (!ped->bIsStanding) {
            return false;
        }
        if (ped->m_vecAnimMoveDelta.x != 0.0f) {
            return false;
        }
        if (ped->m_vecAnimMoveDelta.y == 0.0f) {
            return true;
        }
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025acc0);
#endif

INCLUDE_ASM("asm/nonmatchings/thescripts2", func_0025AD98);

#ifdef NON_MATCHING
bool IsVehicleStopped(CVehicle* vehicle) __asm__("FUN_0025ada0");
bool IsVehicleStopped(CVehicle* vehicle) {
    return vehicle->m_fDistanceTravelled <= ms_fTimeStep * 0.01f;
}
__asm__(".balign 8\n");
#else
extern "C" s32 FUN_0025ada0(u8* veh, void* script) {
    return *(f32*)(veh + 0x108) <= ms_fTimeStep * 0.01f;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void RemoveThisPed(CPed* ped) __asm__("FUN_0025add8");
void RemoveThisPed(CPed* ped) {
    if (ped == NULL) {
        return;
    }
    if (ped->IsPedInVehicle() != 0) {
        CVehicle* vehicle = ped->m_pMyVehicle;
        if (vehicle != NULL && vehicle->m_pDriver == ped) {
            vehicle->m_nEntityStatus = STATUS_ABANDONED;
            if (vehicle->m_nDoorLock == CARLOCK_LOCKED_INITIALLY) {
                vehicle->m_nDoorLock = CARLOCK_UNLOCKED;
            }
            if (ped->m_nPedType == PEDTYPE_COP && vehicle->IsLawEnforcementVehicle()) {
                CVehicle_ChangeLawEnforcerState(vehicle, 0);
            }
        }
        RemovePedFromVehicle(ped, 1);
    }
    CWorld_RemoveReferencesToDeletedObject(ped);
    if (!ped->GetIsStatic()) {
        ped->RemoveFromMovingList();
    }
    ped->DestroyEntity(3);
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025add8);
#endif

#ifdef NON_MATCHING
void CleanUpThisPed(CPed* ped, s32 bKeepWeapon) __asm__("FUN_0025aee0");
void CleanUpThisPed(CPed* ped, s32 bKeepWeapon) {
    if (ped == NULL || ped->CharCreatedBy != CPed::MISSION_CHAR) {
        return;
    }
    ped->SetCharCreatedBy(CPed::RANDOM_CHAR);
    if (ped->m_nPedType == PEDTYPE_PROSTITUTE) {
        ped->m_objectiveTimer = m_snTimeInMilliseconds + 30000;
    }
    if (ped->IsPedInVehicle() != 0) {
        CVehicle* vehicle = ped->m_pMyVehicle;
        if (vehicle != NULL && vehicle->m_vehType == 0) {
            if (vehicle->m_pDriver == ped) {
                CCarCtrl_JoinCarWithRoadSystem(vehicle);
                vehicle->AutoPilot.m_nCarMission = MISSION_CRUISE;
            } else {
                if (ped->m_fHealth < 1.0f || !ped->IsPedHeadAbovePos(-0.3f) ||
                    (ped->m_nPedFlags0 & 0x400000ULL) != 0) {
                    SetPedObjectiveWithTarget(ped, 0x26, vehicle);
                    ped->bWanderPathAfterExitingCar = false;
                } else {
                    SetPedObjectiveWithTarget(ped, 0x10, vehicle);
                    ped->bWanderPathAfterExitingCar = true;
                }
            }
        }
    }
    s32 pedState = ped->m_nPedState;
    bool restoreFleeState = false;
    s32 moveState = 0;
    if (pedState == CPed::PED_FLEE_POS || pedState == CPed::PED_FLEE_ENTITY) {
        moveState = ped->m_nMoveState;
        restoreFleeState = true;
    }
    if ((ped->m_nPedFlags & 0x0080000000000000ULL) == 0) {
        ped->ClearObjective();
    }
    ped->SetWaitState(0, NULL, 0, 0);
    ped->bRespondsToThreats = true;
    ped->bScriptObjectiveCompleted = false;
    ped->bKindaStayInSamePlace = false;
    ped->ClearLeader();
    ped->m_nPedFlags &= ~0x0000010000000000ULL;
    ped->m_fHealth = 100.0f;
    ped->m_fField828 = 100.0f;
    if (ped->IsPedInControl() && bKeepWeapon == 0) {
        u32 randomNumber = GetRandomNumber();
        ped->SetWanderPath(static_cast<s8>(randomNumber & 7));
    }
    if (restoreFleeState) {
        ped->SetPedState(pedState);
        ped->SetMoveState(moveState);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025aee0);
#endif

#ifdef NON_MATCHING
void CleanUpThisVehicle(CVehicle* vehicle) __asm__("FUN_0025b178");
void CleanUpThisVehicle(CVehicle* vehicle) {
    if (vehicle == NULL || vehicle->m_nVehicleCreatedBy != MISSION_VEHICLE) {
        return;
    }
    vehicle->m_bIsLocked = false;
    CCarCtrl_RemoveFromInterestingVehicleList(vehicle);
    vehicle->m_nVehicleCreatedBy = RANDOM_VEHICLE;
    CCarCtrl_NumRandomCars++;
    CCarCtrl_NumMissionCars--;
}
__asm__(".balign 8\n");
#else
void FUN_0025b178(u8* veh) {
    if (veh != NULL && veh[0x264] == 2) {
        *(u64*)(veh + 0x260) &= ~0x80000000000ULL;
        CCarCtrl_RemoveFromInterestingVehicleList(veh);
        veh[0x264] = 1;
        CCarCtrl_NumRandomCars++;
        CCarCtrl_NumMissionCars--;
    }
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void CleanUpThisObject(CObject* object) __asm__("FUN_0025b1f8");
void CleanUpThisObject(CObject* object) {
    if (object == NULL || object->ObjectCreatedBy != MISSION_OBJECT) {
        return;
    }
    object->ObjectCreatedBy = TEMP_OBJECT;
    object->m_nEndOfLifeTime = m_snTimeInMilliseconds + 20000000;
    object->m_bIsLightObject = false;
    object->m_nRefModelIndex = -1;
    CObject::nNoTempObjects++;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025b1f8);
#endif

#ifdef NON_MATCHING
static inline u32 ReadScriptU32(const u8* p) {
    return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}

static inline s32 ReadScriptS32(const u8* p) {
    return static_cast<s32>(ReadScriptU32(p));
}

static inline u16 ReadScriptU16(const u8* p) {
    return static_cast<u16>(p[0] | (p[1] << 8));
}

void ReadObjectNamesFromScript(void) __asm__("FUN_0025b260");
void ReadObjectNamesFromScript(void) {
    u8* scriptSpace = CTheScripts_ScriptSpace;
    s32 varSpaceSize = ReadScriptS32(scriptSpace + 3);
    s32 ip = varSpaceSize + 0xC;
    D_00487420 = scriptSpace + ip;
    D_004CD3CC = ReadScriptS32(scriptSpace + varSpaceSize + 8);
    ip += D_004CD3CC * 2;
    D_004CD3E4 = ReadScriptU16(scriptSpace + ip);
    ip += 4;
    tUsedObject* usedObjects = reinterpret_cast<tUsedObject*>(CTheScripts_UsedObjectArray);
    for (u16 i = 0; i < D_004CD3E4; i++) {
        for (u16 j = 0; j < 0x18; j++) {
            usedObjects[i].name[j] = scriptSpace[ip++];
        }
        usedObjects[i].index = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025b260);
#endif

#ifdef NON_MATCHING
void UpdateObjectIndices(void) __asm__("FUN_0025b380");
void UpdateObjectIndices(void) {
    tUsedObject* usedObjects = reinterpret_cast<tUsedObject*>(CTheScripts_UsedObjectArray);
    for (u16 i = 1; i < D_004CD3E4; i++) {
        usedObjects[i].index = -1;
        CModelInfo::GetModelInfo(usedObjects[i].name, &usedObjects[i].index);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025b380);
#endif

#ifdef NON_MATCHING
void ReadMultiScriptFileOffsetsFromScript(void) __asm__("FUN_0025b420");
void ReadMultiScriptFileOffsetsFromScript(void) {
    u8* scriptSpace = CTheScripts_ScriptSpace;
    s32 varSpaceSize = ReadScriptS32(scriptSpace + 3);
    s32 ip = ReadScriptS32(scriptSpace + varSpaceSize + 3);
    D_004CD404 = ReadScriptU16(scriptSpace + ip + 8);
    D_004CD406 = ReadScriptU16(scriptSpace + ip + 10);
    D_004CD3E8 = ReadScriptU32(scriptSpace + ip + 12);
    D_004CD3EE = static_cast<s16>(ReadScriptU16(scriptSpace + ip + 16));
    D_004CD3EC = ReadScriptU16(scriptSpace + ip + 18);
    ip += 0x14;
    for (u16 i = 0; (s32)i < D_004CD3EE; i++) {
        D_007404D0[i] = ReadScriptU32(scriptSpace + ip);
        ip += 4;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025b420);
#endif

#ifdef NON_MATCHING
s32 ThisIsAValidRandomCop(CRunningScript* script, u32 modelIndex, s32 cop, s32 swat, s32 fbi, s32 army, s32 miami) __asm__("FUN_0025b5b8");
s32 ThisIsAValidRandomCop(CRunningScript* script, u32 modelIndex, s32 cop, s32 swat, s32 fbi, s32 army, s32 miami) {
    (void)script;
    switch (modelIndex) {
    case 8:
    case 0x77:
        return cop != 0;
    case 9:
        return swat != 0;
    case 10:
        return fbi != 0;
    case 11:
        return army != 0;
    case 0x75:
    case 0x76:
        return miami != 0;
    default:
        return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025b5b8);
#endif

#ifdef NON_MATCHING
s32 ThisIsAValidRandomPed(CRunningScript* script, s32 pedType, s32 civ, s32 gang, s32 criminal) __asm__("FUN_0025b668");
s32 ThisIsAValidRandomPed(CRunningScript* script, s32 pedType, s32 civ, s32 gang, s32 criminal) {
    (void)script;
    switch (pedType) {
    case 4:
    case 5:
        return civ != 0;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        return gang != 0;
    case 18:
    case 20:
        return criminal != 0;
    default:
        return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025b668);
#endif

#ifdef NON_MATCHING
s32 GetScreenCoordsIfVisible(CRunningScript* script, void* point, f32* screenX, f32* screenXFromRight, f32* screenYFromBottom, f32* screenYFromTop) __asm__("FUN_0025b6c8");
s32 GetScreenCoordsIfVisible(CRunningScript* script, void* point, f32* screenX, f32* screenXFromRight, f32* screenYFromBottom, f32* screenYFromTop) {
    (void)script;
    f32 pos2d[2];
    f32 w, h;
    u8 colBuf[64];
    u8 tmp[8];
    f32 ray[6];
    *screenX = 0.0f;
    *screenXFromRight = 0.0f;
    *screenYFromBottom = 0.0f;
    *screenYFromTop = 0.0f;
    if (CSprite_CalcScreenCoors(point, pos2d, &w, &h, 0) != 0) {
        if (pos2d[0] > 6.3999996f && pos2d[0] < 633.6f && pos2d[1] > 4.48f && pos2d[1] < 443.52002f) {
            *screenX = pos2d[0];
            *screenXFromRight = 640.0f - pos2d[0];
            *screenYFromBottom = 448.0f - pos2d[1];
            *screenYFromTop = pos2d[1];
            const CMatrix& camMatrix = TheCameraMatrix.m_matrix;
            ray[0] = camMatrix.pos.x + camMatrix.up.x + camMatrix.up.x;
            ray[1] = camMatrix.pos.y + camMatrix.up.y + camMatrix.up.y;
            ray[2] = camMatrix.pos.z + camMatrix.up.z + camMatrix.up.z;
            if (CWorld_ProcessLineOfSight(ray, point, colBuf, tmp, 1, 1, 1, 1) != 1) {
                return 1;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025b6c8);
#endif

INCLUDE_ASM("asm/nonmatchings/thescripts2", func_0025B8A0);

#ifdef NON_MATCHING
s32 IsEntityInCleanupList(tCleanupEntity* entries, s32 handle, u8 type) __asm__("FUN_0025b8a8");
s32 IsEntityInCleanupList(tCleanupEntity* entries, s32 handle, u8 type) {
    for (u16 i = 0; i < 50; i++) {
        if (entries[i].m_nType == type && entries[i].m_nHandle == handle) {
            return 1;
        }
    }
    return 0;
}
#else
s32 FUN_0025b8a8(s32* a, s32 b, s8 c) {
    for (u16 i = 0; i < 0x32; i++) {
        if ((u8)a[1] == (u8)c && *a == b) {
            return 1;
        }
        a += 2;
    }
    return 0;
}
#endif

INCLUDE_ASM("asm/nonmatchings/thescripts2", func_0025B8E8);

#ifdef NON_MATCHING
void ResetMissionData(s32 reset, s32 mask) __asm__("FUN_0025b8f0");
void ResetMissionData(s32 reset, s32 mask) {
    if (mask == 0xFFFF && reset != 0) {
        D_0050C960[0] = 0;
        D_0050C960[2] = 0;
        D_0050C960[1] = 0;
        CMissionCleanup_ctor(CTheScripts_MissionCleanUp);
        for (s32 i = 0; i < 16; i++) {
            CSprite2d_ctor(D_0050DEB0 + i * 4);
        }
        D_0050DEF0[1] = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025b8f0);
#endif

#ifdef NON_MATCHING
void ResetMissionDataDefault(void) __asm__("FUN_0025ba20");
void ResetMissionDataDefault(void) {
    ResetMissionData(1, 0xFFFF);
}
#else
void FUN_0025ba20(void) {
    FUN_0025b8f0(1, 0xFFFF);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
struct ScriptStoredCar {
    u32 m_nModelIndex; // 0x00
    u8 pad04[0x2C];    // 0x04..0x2F
};

struct ScriptCameraGarageView {
    CMatrix m_matrix; // 0x00..0x3F
    u8 pad40[0x7FC - 0x40];
    CGarage* pToGarageWeAreIn; // 0x7FC
    CGarage* pToGarageWeAreInForHackAvoidFirstPerson; // 0x800
};

extern CGarage gScriptGarages[] __asm__("D_0050DF80");
extern ScriptCameraGarageView gTheCameraGarageView __asm__("D_006F44D0");
extern u16* gpModelIndices __asm__("D_0048A040");
extern ScriptStoredCar gScriptStoredCars[12][4] __asm__("D_0050F980");
extern u32 gScriptTextState[4] __asm__("D_00487450");

void CGarage_Update(CGarage* garage) __asm__("FUN_0041e738");
void CGarage_TidyUpGarage(CGarage* garage) __asm__("FUN_004250f8");
void CGarage_TidyUpGarageClose(CGarage* garage) __asm__("FUN_00425268");
void CGarage_RefreshDoorPointers(CGarage* garage, s32 create) __asm__("FUN_00424490");
void CGarage_UpdateDoorsHeight(CGarage* garage) __asm__("FUN_00423fe8");
void CGarage_UpdateCrusherAngle(CGarage* garage) __asm__("FUN_00424350");
void CGarage_PlayerArrestedOrDied(CGarage* garage) __asm__("FUN_004254e0");
void CGarage_RemoveCarsBlockingDoorNotInside(CGarage* garage) __asm__("FUN_00423e88");
void CGarage_StoreAndRemoveCarsForThisHideout(CGarage* garage, ScriptStoredCar* cars, s32 maxCars) __asm__("FUN_00424e18");
s32 CGarage_IsEntityEntirelyInside3D(f32 margin, CGarage* garage, CEntity* ent) __asm__("FUN_00422b18");
s32 CGarage_IsPointInsideGarage(CGarage* garage, CVectorPad point) __asm__("FUN_004256f8");
s32 CGarage_IsPointInsideGarageWithMargin(f32 margin, CGarage* garage, const CVectorPad& pos) __asm__("FUN_004257c8");
void CGarage_BuildRotatedDoorMatrix(f32 position, CGarage* garage, CEntity* door) __asm__("FUN_00424270");

static inline void UpdateObjectDoorHeight(CObject* object, f32 height) {
    CObjectPlaceable placeable;
    placeable.m_pMatrix = NULL;
    placeable.m_bOwnsMatrix = 0;
    placeable.m_matrix = object->m_objectPlaceable.m_matrix;
    placeable.m_matrix.pos.z = height;
    object->m_objectPlaceable.m_matrix = placeable.m_matrix;
    if (object->m_objectPlaceable.m_pMatrix != NULL) {
        *object->m_objectPlaceable.m_pMatrix = object->m_objectPlaceable.m_matrix;
    }
}
#endif

#ifdef NON_MATCHING
void InitScriptGarageSystem(void) {
    D_00487460 = -1;
    D_00487430 = 0;
    D_00487468 = 1;
    D_00487438 = 0;
    D_00487434 = 0;
    D_0048743C = 0;
    D_00487440 = 0;
    D_00487444 = 0;
    D_00487448 = 0;
    D_0048744C = 0;
    gScriptTextState[0] = 0;
    gScriptTextState[3] = 0;
    D_00487464 = 0;
    gScriptTextState[1] = 0;
    gScriptTextState[2] = 0;
    for (s32 i = 0; i < 4; i++) {
        for (s32 j = 0; j < 12; j++) {
            gScriptStoredCars[j][i].m_nModelIndex = 0;
        }
    }
    D_0048746C = AudioManager_CreateEntity(DMAudio, 9, 1);
    if (D_0048746C >= 0) {
        AudioManager_SetEntityStatus(DMAudio, D_0048746C, 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025ba40);
#endif

#ifdef NON_MATCHING
void ShutdownScriptGarageSystem(void) {
    D_00487430 = 0;
    if (D_0048746C >= 0) {
        Audio_DestroyEntity(DMAudio, D_0048746C);
        D_0048746C = -5;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025bb58);
#endif

#ifdef NON_MATCHING
void UpdateScriptGarages(void) {
    D_004CD40C = 0;
    gTheCameraGarageView.pToGarageWeAreInForHackAvoidFirstPerson = NULL;
    gTheCameraGarageView.pToGarageWeAreIn = NULL;
    for (s32 i = 0; i < 32; i++) {
        CGarage* garage = &gScriptGarages[i];
        if (garage->m_eGarageType != 0) {
            CGarage_Update(garage);
        }
    }
    if ((m_FrameCounter & 0xF) == 12) {
        D_00487470++;
        if (D_00487470 >= 32) {
            D_00487470 = 0;
        }
        CGarage* garage = &gScriptGarages[D_00487470];
        if (garage->m_eGarageType != 0) {
            const CVectorPad& camPos = gTheCameraGarageView.m_matrix.pos;
            if (Abs(camPos.x - garage->m_fInfX) > 40.0f ||
                Abs(camPos.y - garage->m_fInfY) > 40.0f) {
                CGarage_TidyUpGarage(garage);
            } else {
                CGarage_TidyUpGarageClose(garage);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025bba8);
#endif

#ifdef NON_MATCHING
s16 CreateScriptGarage(f32 angle, f32* pos) {
    f32 rad = angle * 0.017453294f;
    f32 c = GameCos(rad);
    f32 s = GameSin(rad);
    f32 ns = -s;

    s16 model0 = static_cast<s16>(gpModelIndices[0x126 / 2]);
    CStreaming_RequestModel(model0, 4, 0);
    CObject* door1 = static_cast<CObject*>(CObject_Construct(CObject_Alloc(0x1F0), model0, 0));
    door1->ObjectCreatedBy = 2;
    CPlaceable_SetPosn(pos[0], pos[1], pos[2], door1);
    CVectorPad savedPos = door1->m_matrix.pos;
    door1->m_matrix.SetRotate(0.0f, 0.0f, rad);
    door1->m_matrix.pos = savedPos;
    door1->UpdateRW();
    UpdateRwFrame(door1);
    door1->m_bAffectedByGravity = false;
    door1->m_phy_flagA08 = true;
    door1->m_bFlag9 = true;
    door1->m_bFlag18 = true;

    s16 model1 = static_cast<s16>(gpModelIndices[0x128 / 2]);
    CStreaming_RequestModel(model1, 4, 0);
    CObject* door2 = static_cast<CObject*>(CObject_Construct(CObject_Alloc(0x1F0), model1, 0));
    door2->ObjectCreatedBy = 2;
    CPlaceable_SetPosn(pos[0] + ns * 5.64f, pos[1] + c * 5.64f, pos[2] + 5.168f, door2);
    savedPos = door2->m_matrix.pos;
    door2->m_matrix.SetRotate(0.0f, 0.0f, rad);
    door2->m_matrix.pos = savedPos;
    door2->UpdateRW();
    UpdateRwFrame(door2);
    door2->m_bAffectedByGravity = false;
    door2->m_phy_flagA08 = true;
    door2->m_bFlag9 = true;
    door2->m_bFlag18 = true;

    s16 model2 = static_cast<s16>(gpModelIndices[0x12A / 2]);
    CStreaming_RequestModel(model2, 4, 0);
    CObject* door3 = static_cast<CObject*>(CObject_Construct(CObject_Alloc(0x1F0), model2, 0));
    door3->ObjectCreatedBy = 2;
    CPlaceable_SetPosn(pos[0] + ns * -5.64f, pos[1] + c * -5.64f, pos[2] + 5.168f, door3);
    savedPos = door3->m_matrix.pos;
    door3->m_matrix.SetRotate(0.0f, 0.0f, rad);
    door3->m_matrix.pos = savedPos;
    door3->UpdateRW();
    door3->m_phy_flagA08 = true;
    UpdateRwFrame(door3);
    door3->m_bAffectedByGravity = false;
    door3->m_phy_flagA08 = true;
    door3->m_bFlag9 = true;
    door3->m_bFlag18 = true;

    CWorld_Add(door1);
    CWorld_Add(door2);
    CWorld_Add(door3);
    s16 idx = AddScriptGarage(
        c * -3.0f + ns * -3.5f + pos[0],
        s * -3.0f + c * -3.5f + pos[1],
        pos[2] - 0.5f,
        ns * 2.0f + pos[0],
        c * 2.0f + pos[1],
        pos[0], pos[1], pos[2] + 4.0f,
        10, 0
    );
    DeActivateGarage(idx);
    CGarage* garage = &gScriptGarages[idx];
    garage->m_bSSGarageAcceptedVehicle = 0;
    garage->m_bSSGarageStateChanging = 0;
    garage->m_vecSSGaragePos.x = pos[0];
    garage->m_vecSSGaragePos.y = pos[1];
    garage->m_vecSSGaragePos.z = pos[2];
    garage->m_fSSGarageAngle = pos[3];

    volatile u64 matrixOwnershipFlags = 0;
    matrixOwnershipFlags &= ~1ULL;
    if ((matrixOwnershipFlags & 1ULL) != 0) {
        DestroyRwMatrix(NULL);
    }
    return idx;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025bd10);
#endif

#ifdef NON_MATCHING
s16 AddScriptGarage(f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 x3, f32 y3, f32 z2, u8 type, s32 model) {
    s32 idx = D_00487430;
    f32 dx3 = x3 - x1;
    f32 dy3 = y3 - y1;
    f32 dx2 = x2 - x1;
    f32 dy2 = y2 - y1;
    f32 x4 = (x2 + x3) - x1;
    f32 y4 = (y2 + y3) - y1;
    f32 minX = MinF(MinF(MinF(x1, x2), x3), x4);
    f32 maxX = MaxF(MaxF(MaxF(x1, x2), x3), x4);
    f32 minY = MinF(MinF(MinF(y1, y2), y3), y4);
    f32 maxY = MaxF(MaxF(MaxF(y1, y2), y3), y4);
    f32 len2 = Sqrt(dx2 * dx2 + dy2 * dy2);
    f32 len3 = Sqrt(dx3 * dx3 + dy3 * dy3);

    CGarage* garage = &gScriptGarages[idx];
    garage->m_nModelIndex = model;
    garage->m_fInfX = minX;
    garage->m_fSupX = maxX;
    garage->m_fInfY = minY;
    garage->m_fSupY = maxY;
    garage->m_fSupZ = z2;
    garage->m_nMaxStoredCars = 4;
    garage->m_vDir1X = dx2 / len2;
    garage->m_vDir1Y = dy2 / len2;
    garage->m_vDir2X = dx3 / len3;
    garage->m_vDir2Y = dy3 / len3;
    garage->m_fDoor2Z = z1;
    garage->m_fCorner1X = x1;
    garage->m_fCorner1Y = y1;
    garage->m_fInfZ = z1;
    garage->m_fDir1Len = len2;
    garage->m_fDir2Len = len3;
    garage->m_fDoor1Z = z1;
    garage->m_eGarageType = type;
    garage->field_B8 = 0;
    garage->m_pDoor1 = NULL;
    garage->m_pDoor2 = NULL;
    garage->field_5C = 0;
    garage->m_bRotatedDoor = 0;
    garage->m_bDeactivated = 0;
    garage->m_nTimeToStartAction = 0;
    garage->field_B0 = 0;
    garage->m_nTargetModelIndex = 0;
    garage->m_bResprayHappened = 0;
    garage->m_bSSGarageAcceptedVehicle = 0;
    garage->m_bSSGarageStateChanging = 0;
    garage->field_B8 = SetupScriptGarage(idx, type);
    D_00487430++;
    return static_cast<s16>(idx);
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025c8f8);
#endif

#ifdef NON_MATCHING
bool SetupScriptGarage(s32 index, u8 type) {
    CGarage* garage = &gScriptGarages[index];
    CGarage_RefreshDoorPointers(garage, 1);
    CEntity* door1 = garage->m_pDoor1;
    if (door1 != NULL) {
        garage->m_fDoor1Z = door1->m_matrix.pos.z;
        garage->m_fDoor1X = door1->m_matrix.pos.x;
        garage->m_fDoor1Y = door1->m_matrix.pos.y;
    }
    CEntity* door2 = garage->m_pDoor2;
    if (door2 != NULL) {
        garage->m_fDoor2Z = door2->m_matrix.pos.z;
        garage->m_fDoor2X = door2->m_matrix.pos.x;
        garage->m_fDoor2Y = door2->m_matrix.pos.y;
    }
    if (door1 == NULL) {
        garage->m_fDoorHeight = 4.0f;
    } else {
        garage->m_fDoorHeight = FindDoorHeightForMI(door1->m_nModelIndex);
    }
    garage->m_eGarageState = 0;
    garage->m_fDoorPos2 = 0.0f;
    switch (type) {
    case 1: case 6: case 7: case 8: case 9:
    case 12: case 13: case 14: case 15: case 16:
    case 17: case 18: case 19: case 20: case 21:
    case 22: case 23: case 24: case 25: case 26:
    case 27: case 28: case 29: case 30:
        garage->m_fDoorPos2 = 0.0f;
        garage->m_eGarageState = 0;
        break;
    case 2: case 3: case 4: case 5: case 10:
        garage->m_eGarageState = 1;
        garage->m_fDoorPos2 = garage->m_fDoorHeight;
        break;
    case 11:
        garage->m_fDoorPos2 = 1.5707964f;
        garage->m_eGarageState = 1;
        break;
    }
    if (type == 11) {
        CGarage_UpdateCrusherAngle(garage);
    } else {
        CGarage_UpdateDoorsHeight(garage);
    }
    return garage->m_fDoorHeight > 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025caa0);
#endif

#ifdef NON_MATCHING
void SetupAnyGaragesForThisIsland(void) __asm__("FUN_0025cc80");
void SetupAnyGaragesForThisIsland(void) {
    for (u32 i = 0; i < (u32)gGarageNumGarages; i++) {
        CGarage* garage = &gScriptGarages[i];
        if (!garage->m_bInitialized) {
            garage->m_bInitialized = SetupScriptGarage(i, garage->m_eGarageType);
        }
    }
}
#else
void FUN_0025cc80(void) {
    for (u32 i = 0; i < (u32)D_00487430; i++) {
        u8* g = D_0050DF80 + i * 0xD0;
        if (g[0xB8] == 0) {
            g[0xB8] = SetupScriptGarage(i, g[0x3D]);
        }
    }
}
#endif

INCLUDE_ASM("asm/nonmatchings/thescripts2", func_0025CCF8);

#ifdef NON_MATCHING
void ChangeGarageType(s16 index, u8 type, s32 model) __asm__("FUN_0025cd00");
void ChangeGarageType(s16 index, u8 type, s32 model) {
    CGarage* garage = &gScriptGarages[index];
    garage->m_eGarageType = type;
    garage->m_nModelIndex = model;
    garage->m_eGarageState = GS_FULLYCLOSED;
}
#else
void FUN_0025cd00(s16 index, u8 type, s32 model) {
    u8* g = D_0050DF80 + index * 0xD0;
    g[0x3D] = type;
    *(s32*)(g + 0x4C) = model;
    g[0x3E] = 0;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void LockGarage(s16 index, s32 target) __asm__("FUN_0025cd30");
void LockGarage(s16 index, s32 target) {
    CGarage* garage = &gScriptGarages[index];
    garage->m_bLocked = target;
    if (target == 0) {
        garage->m_eGarageState = GS_OPENING;
    } else {
        garage->m_fDoorPos = 0.0f;
        garage->m_eGarageState = GS_FULLYCLOSED;
        garage->m_nTimeToStartAction = m_snTimeInMilliseconds + 2000;
        CGarage_UpdateDoorsHeight(garage);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025cd30);
#endif

#ifdef NON_MATCHING
void PrintMessages(void) __asm__("FUN_0025cd98");
void PrintMessages(void) {
    CRGBA color;
    CRect rect;
    if (gGarageMessageStartTime < m_snTimeInMilliseconds && m_snTimeInMilliseconds < gGarageMessageEndTime) {
        if (gRadar == NULL) {
            CRadar_Alloc();
        }
        gRadar->m_bHudMessageActive = 1;
        Font_SetStyle(1);
        Font_Reset();
        Font_SetJustify(2);
        RGBA_Make(&color, 0x1B, 0x59, 0x82, 0xFF);
        Font_SetColor(&color);
        Rect_Set(24.0f, 0.0f, 456.0f, 272.0f, &rect);
        Font_DrawRect(&rect);
        if (gGarageMessageNumberInString2 >= 0) {
            if (gTextObject == 0) {
                gTextObject = CText_Construct(AllocMemory(5000));
            }
            CMessages_InsertNumberInString(Text_Get(gTextObject, gGarageMessageIDString),
                gGarageMessageNumberInString, gGarageMessageNumberInString2, -1, -1, -1, -1, gUString);
        } else if (gGarageMessageNumberInString >= 0) {
            if (gTextObject == 0) {
                gTextObject = CText_Construct(AllocMemory(5000));
            }
            CMessages_InsertNumberInString(Text_Get(gTextObject, gGarageMessageIDString),
                gGarageMessageNumberInString, -1, -1, -1, -1, -1, gUString);
        } else {
            if (gTextObject == 0) {
                gTextObject = CText_Construct(AllocMemory(5000));
            }
            Font_PrintString(Text_Get(gTextObject, gGarageMessageIDString), 0, 0xAA);
            return;
        }
        Font_PrintString(gUString, 0, 0x8C);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025cd98);
#endif

#ifdef NON_MATCHING
s32 IsCarSprayable(CVehicle* vehicle) __asm__("FUN_0025cf90");
s32 IsCarSprayable(CVehicle* vehicle) {
    u16 modelIndex = static_cast<u16>(vehicle->m_nModelIndex);
    switch (modelIndex) {
    case 0xBF:
    case 0xC1:
    case 0xC2:
    case 0xCC:
    case 0xCF:
    case 0xD1:
    case 0xDA:
    case 0xE3:
    case 0xEA:
    case 0xED:
    case 0xF6:
    case 0xFC3A:
    case 0xFC4A:
        return 0;
    default:
        if (vehicle->m_vehType != 4 && vehicle->m_vehType != 5) {
            return 1;
        }
        return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025cf90);
#endif

#ifdef NON_MATCHING
void TriggerMessage(const char* text, s16 num1, u32 duration, s16 num2) __asm__("FUN_0025d090");
void TriggerMessage(const char* text, s16 num1, u32 duration, s16 num2) {
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    if (TheHud->m_BigMessage[0][0] == 0) {
        if (StrCmp(text, gGarageMessageIDString) == 0 &&
            gGarageMessageStartTime <= m_snTimeInMilliseconds &&
            m_snTimeInMilliseconds <= gGarageMessageEndTime) {
            if (m_snTimeInMilliseconds - gGarageMessageStartTime < 501) {
                return;
            }
            gGarageMessageStartTime = m_snTimeInMilliseconds - 500;
            gGarageMessageEndTime = gGarageMessageStartTime + (duration & 0xFFFF);
            gGarageMessageNumberInString = num1;
            gGarageMessageNumberInString2 = num2;
        } else {
            if (gTextObject == 0) {
                gTextObject = CText_Construct(AllocMemory(5000));
            }
            CMessages_AddToPreviousBriefArray(Text_Get(gTextObject, text), -1, -1, -1, -1, -1, -1, NULL);
            StrCpy(gGarageMessageIDString, text);
            gGarageMessageStartTime = m_snTimeInMilliseconds;
            gGarageMessageEndTime = gGarageMessageStartTime + (duration & 0xFFFF);
            gGarageMessageNumberInString2 = num2;
            gGarageMessageNumberInString = num1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025d090);
#endif

#ifdef NON_MATCHING
void SetTargetCarForMissonGarage(s16 index, CVehicle* vehicle) {
    CGarage* garage = &gScriptGarages[index];
    if (vehicle == NULL) {
        garage->m_pTarget = NULL;
    } else {
        garage->m_pTarget = vehicle;
        CEntity_RegisterReference(vehicle, &garage->m_pTarget);
        if (garage->m_eGarageState == GS_CLOSEDCONTAINSCAR) {
            garage->m_eGarageState = GS_FULLYCLOSED;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025d228);
#endif

#ifdef NON_MATCHING
void SetVehicleForSSGarage(bool state, s16 index, CSSVehicle* pSSVehicle) {
    CGarage* garage = &gScriptGarages[index];
    garage->m_nSSGarageState = state;
    garage->m_pSSVehicle = pSSVehicle;
    garage->m_bSSGarageAcceptedVehicle = 0;
    if (pSSVehicle == NULL) {
        if (garage->m_pSSTargetCar != NULL) {
            CleanUpOldReference(garage->m_pSSTargetCar, &garage->m_pSSTargetCar);
        }
        garage->m_pSSTargetCar = NULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025d2a8);
#endif

#ifdef NON_MATCHING
s32 HasSSGarageAcceptedVehicle(s16 index) {
    return gScriptGarages[index].m_bSSGarageAcceptedVehicle;
}
#else
s32 FUN_0025d310(s16 index) {
    return ((CGarage*)D_0050DF80)[index].m_bSSGarageAcceptedVehicle;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
bool HasCarBeenDroppedOffYet(s16 index) {
    return gScriptGarages[index].m_eGarageState == GS_CLOSEDCONTAINSCAR;
}
#else
bool FUN_0025d338(s16 index) {
    return D_0050DF80[index * 0xD0 + 0x3E] == 5;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
bool HasImportExportGarageCollectedThisCar(s16 index, u32 bit) {
    CGarage* garage = &gScriptGarages[index];
    u32 mask;
    switch (garage->m_eGarageType) {
    case 7:
        mask = D_00487454;
        break;
    case 6:
        mask = D_00487450;
        break;
    case 8:
        mask = D_00487458;
        break;
    case 0x14:
        mask = D_0048745C;
        break;
    default:
        return false;
    }
    return (mask & (1u << (bit & 0x1F))) != 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025d368);
#endif

#ifdef NON_MATCHING
bool IsGarageOpen(s16 index) {
    u8 state = gScriptGarages[index].m_eGarageState;
    return state == GS_OPENED || state == GS_OPENEDCONTAINSCAR;
}
#else
s32 FUN_0025d428(s16 index) {
    u8 st = D_0050DF80[index * 0xD0 + 0x3E];
    if (st == 1 || st == 4) {
        return 1;
    }
    return 0;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
bool IsGarageClosed(s16 index) {
    return gScriptGarages[index].m_eGarageState == GS_FULLYCLOSED;
}
#else
bool FUN_0025d470(s16 index) {
    return D_0050DF80[index * 0xD0 + 0x3E] == 0;
}
__asm__(".balign 8\n");
#endif

INCLUDE_ASM("asm/nonmatchings/thescripts2", func_0025D498);

s32 FUN_0025d4a0(s16 index) {
    CGarage* g = &((CGarage*)D_0050DF80)[index];
    s32 val = g->m_bResprayHappened;
    g->m_bResprayHappened = 0;
    return val;
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
void SetGarageDoorToRotate(s16 index) {
    CGarage* garage = &gScriptGarages[index];
    if (!garage->m_bRotatedDoor) {
        garage->m_bRotatedDoor = 1;
        garage->m_fDoorHeight = garage->m_fDoorHeight * 0.5f - 0.1f;
        garage->m_fDoorPos = MinF(garage->m_fDoorPos, garage->m_fDoorHeight);
        CGarage_UpdateDoorsHeight(garage);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025d4c8);
#endif

#ifdef NON_MATCHING
void DeActivateGarage(s16 index) {
    gScriptGarages[index].m_bDeactivated = 1;
}
#else
void FUN_0025d550(s16 index) {
    ((CGarage*)D_0050DF80)[index].m_bDeactivated = 1;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
s32 IsThisCarWithinGarageArea(s16 index, CEntity* vehicle) {
    return CGarage_IsEntityEntirelyInside3D(0.0f, &gScriptGarages[index], vehicle);
}
#else
void FUN_0025d578(s16 index) {
    FUN_00422b18(D_0050DF80 + index * 0xD0, 0.0f);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
bool HasCarBeenCrushed(s32 handle) {
    return D_00487460 == handle;
}
#else
bool FUN_0025d5b0(s32 index) {
    return D_00487460 == index;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
bool IsPointInAGarageCameraZone(const CVectorPad* pos) {
    for (s32 i = 0; i < 32; i++) {
        CGarage* garage = &gScriptGarages[i];
        if (garage->m_eGarageType != 0) {
            if (CGarage_IsPointInsideGarageWithMargin(0.5f, garage, *pos) != 0) {
                return true;
            }
        }
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025d5c8);
#endif

#ifdef NON_MATCHING
u32 IsPlayerInGarage(void) {
    return D_004CD40C;
}
#else
u32 FUN_0025d6b8(void) {
    return D_004CD40C;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void GivePlayerDetonator(void) {
    CPed* player = FindPlayerPed();
    CWeaponInfo* weaponInfo = GetWeaponInfoForType(0x24);
    s32 slot = weaponInfo->m_nWeaponSlot;
    CPed_GiveWeapon(player, 0x24, 1, 1);
    player->m_Weapons[slot].m_eWeaponState = 0;
    player->m_nChosenWeapon = static_cast<s8>(slot);
    if (player->m_nStoredWeapon != 0x30) {
        player->m_nStoredWeapon = 0x24;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025d6c8);
#endif

#ifdef NON_MATCHING
f32 FindDoorHeightForMI(s32 model) {
    CColModel* colModel = CModelInfo::ms_modelInfoPtrs[model]->GetColModel();
    return colModel->m_boundBox.m_vecMax.z - colModel->m_boundBox.m_vecMin.z - 0.1f;
}
#else
f32 FUN_0025d740(s32 model) {
    u8* col = *(u8**)(ms_modelInfoPtrs[model] + 0x14);
    return (*(f32*)(col + 0x28) - *(f32*)(col + 0x18)) - 0.1f;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void PlayerArrestedOrDied(void) {
    for (s32 i = 0; i < 32; i++) {
        CGarage* garage = &gScriptGarages[i];
        if (garage->m_eGarageType != 0) {
            CGarage_PlayerArrestedOrDied(garage);
        }
    }
    D_00487438 = 0;
    D_00487434 = 0;
}
#else
void FUN_0025d778(void) {
    for (s32 i = 0; i < 32; i++) {
        u8* g = D_0050DF80 + i * 0xD0;
        if (g[0x3D] != 0) {
            FUN_004254e0(g);
        }
    }
    D_00487438 = 0;
    D_00487434 = 0;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void CloseHideOutGaragesBeforeSave(void) {
    for (s32 i = 0; i < 32; i++) {
        CGarage* garage = &gScriptGarages[i];
        u8 type = garage->m_eGarageType;
        if ((type >= 0xE && type <= 0x10) || (type >= 0x16 && type <= 0x1E)) {
            if (garage->m_eGarageState != GS_FULLYCLOSED) {
                garage->m_eGarageState = GS_FULLYCLOSED;
                s32 idx = FindSafeHouseIndexForGarageType(type);
                CGarage_StoreAndRemoveCarsForThisHideout(garage, &gScriptStoredCars[idx][0], 4);
                CGarage_RemoveCarsBlockingDoorNotInside(garage);
                garage->m_fDoorPos = 0.0f;
                CGarage_UpdateDoorsHeight(garage);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025d7e0);
#endif

#ifdef NON_MATCHING
s32 CountCarsInHideoutGarage(u8 type) {
    s32 count = 0;
    for (s32 i = 0; i < 4; i++) {
        s32 idx = FindSafeHouseIndexForGarageType(type);
        if (gScriptStoredCars[idx][i].m_nModelIndex != 0) {
            count++;
        }
    }
    return count;
}
#else
s32 FUN_0025d900(u8 type) {
    s32 count = 0;
    for (s32 i = 0; i < 4; i++) {
        s32 idx = FUN_0025df78(type);
        if (*(s32*)(D_0050F980 + idx * 0xC0 + i * 0x30) != 0) {
            count++;
        }
    }
    return count;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
s32 IsPointWithinHideOutGarage(const CVectorPad& point) {
    for (s32 i = 0; i < 32; i++) {
        CGarage* garage = &gScriptGarages[i];
        u8 type = garage->m_eGarageType;
        if ((type >= 0x0E && type <= 0x10) || (type >= 0x16 && type <= 0x1E)) {
            if (CGarage_IsPointInsideGarage(garage, point) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025d998);
#endif

#ifdef NON_MATCHING
s32 IsPointWithinAnyGarage(const CVectorPad& point) {
    for (s32 i = 0; i < 32; i++) {
        CGarage* garage = &gScriptGarages[i];
        if (garage->m_eGarageType != 0) {
            if (CGarage_IsPointInsideGarage(garage, point) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
#else
s32 FUN_0025da50(f32* pos) {
    f32 v[4];
    for (s32 i = 0; i < 32; i++) {
        u8* g = D_0050DF80 + i * 0xD0;
        if (g[0x3D] != 0) {
            v[0] = pos[0];
            v[1] = pos[1];
            v[2] = pos[2];
            v[3] = pos[3];
            if (FUN_004256f8(g, v) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void SetAllDoorsBackToOriginalHeight(void) {
    for (s32 i = 0; i < 32; i++) {
        CGarage* garage = &gScriptGarages[i];
        if (garage->m_eGarageType != 0) {
            CGarage_RefreshDoorPointers(garage, 1);
            if (garage->m_pDoor1 != NULL) {
                garage->m_pDoor1->m_matrix.pos.x = garage->m_fDoor1X;
                garage->m_pDoor1->m_matrix.pos.y = garage->m_fDoor1Y;
                garage->m_pDoor1->m_matrix.pos.z = garage->m_fDoor1Z;
                if (garage->m_pDoor1->IsObject()) {
                    UpdateObjectDoorHeight(static_cast<CObject*>(garage->m_pDoor1), garage->m_fDoor1Z);
                }
                if (garage->m_bRotatedDoor != 0) {
                    CGarage_BuildRotatedDoorMatrix(0.0f, garage, garage->m_pDoor1);
                }
                garage->m_pDoor1->UpdateRW();
                garage->m_pDoor1->UpdateRwFrame();
            }
            if (garage->m_pDoor2 != NULL) {
                garage->m_pDoor2->m_matrix.pos.x = garage->m_fDoor2X;
                garage->m_pDoor2->m_matrix.pos.y = garage->m_fDoor2Y;
                garage->m_pDoor2->m_matrix.pos.z = garage->m_fDoor2Z;
                if (garage->m_pDoor2->IsObject()) {
                    UpdateObjectDoorHeight(static_cast<CObject*>(garage->m_pDoor2), garage->m_fDoor2Z);
                }
                if (garage->m_bRotatedDoor != 0) {
                    CGarage_BuildRotatedDoorMatrix(0.0f, garage, garage->m_pDoor2);
                }
                garage->m_pDoor2->UpdateRW();
                garage->m_pDoor2->UpdateRwFrame();
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025dae0);
#endif

#ifdef NON_MATCHING
s32 FindSafeHouseIndexForGarageType(u8 type) {
    switch (type) {
    case 0x0E: return 0;
    case 0x0F: return 1;
    case 0x10: return 2;
    case 0x16: return 3;
    case 0x17: return 4;
    case 0x18: return 5;
    case 0x19: return 6;
    case 0x1A: return 7;
    case 0x1B: return 8;
    case 0x1C: return 9;
    case 0x1D: return 10;
    case 0x1E: return 11;
    default: return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025df78);
#endif

#ifdef NON_MATCHING
void SaveScriptGarages(u32* buf, u32* size) {
    CloseHideOutGaragesBeforeSave();
    *size = 0x23C4;
    buf[0] = gGarageNumGarages;
    buf[1] = (D_0048743C != 0) ? 1 : 0;
    buf[2] = (D_00487440 != 0) ? 1 : 0;
    buf[3] = D_00487444;
    buf[4] = D_00487448;
    buf[5] = D_0048744C;
    buf[6] = gScriptTextState[0];
    buf[7] = gScriptTextState[1];
    buf[8] = gScriptTextState[2];
    buf[9] = gScriptTextState[3];
    buf[10] = D_00487464;
    u8* dst = reinterpret_cast<u8*>(buf + 11);
    for (s32 i = 0; i < 4; i++) {
        for (s32 j = 0; j < 12; j++) {
            const u8* src = reinterpret_cast<const u8*>(&gScriptStoredCars[j][i]);
            for (s32 k = 0; k < static_cast<s32>(sizeof(ScriptStoredCar)); k++) {
                dst[k] = src[k];
            }
            dst += sizeof(ScriptStoredCar);
        }
    }
    for (s32 i = 0; i < 32; i++) {
        const u8* src = reinterpret_cast<const u8*>(&gScriptGarages[i]);
        for (s32 k = 0; k < static_cast<s32>(sizeof(CGarage)); k++) {
            dst[k] = src[k];
        }
        dst += sizeof(CGarage);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025e008);
#endif

#ifdef NON_MATCHING
void LoadScriptGarages(u32* buf) {
    CloseHideOutGaragesBeforeSave();
    gGarageNumGarages = buf[0];
    if (buf[1] != 0) {
        D_0048743C = 1;
    } else {
        D_0048743C = 0;
    }
    if (buf[2] != 0) {
        D_00487440 = 1;
    } else {
        D_00487440 = 0;
    }
    D_00487444 = buf[3];
    D_00487448 = buf[4];
    D_0048744C = buf[5];
    gScriptTextState[0] = buf[6];
    gScriptTextState[1] = buf[7];
    gScriptTextState[2] = buf[8];
    gScriptTextState[3] = buf[9];
    D_00487464 = buf[10];
    const u8* src = reinterpret_cast<const u8*>(buf + 11);
    for (s32 i = 0; i < 4; i++) {
        for (s32 j = 0; j < 12; j++) {
            u8* dst = reinterpret_cast<u8*>(&gScriptStoredCars[j][i]);
            for (s32 k = 0; k < static_cast<s32>(sizeof(ScriptStoredCar)); k++) {
                dst[k] = src[k];
            }
            src += sizeof(ScriptStoredCar);
        }
    }
    for (s32 i = 0; i < 32; i++) {
        CGarage* garage = &gScriptGarages[i];
        u8* dst = reinterpret_cast<u8*>(garage);
        for (s32 k = 0; k < static_cast<s32>(sizeof(CGarage)); k++) {
            dst[k] = src[k];
        }
        src += sizeof(CGarage);
        garage->m_pDoor1 = NULL;
        garage->m_pDoor2 = NULL;
        garage->m_pTarget = NULL;
        garage->field_5C = 1;
        CGarage_RefreshDoorPointers(garage, 1);
        if (garage->m_eGarageType == 11) {
            CGarage_UpdateCrusherAngle(garage);
        } else {
            CGarage_UpdateDoorsHeight(garage);
        }
    }
    gGarageMessageEndTime = 0;
    gGarageMessageStartTime = 0;
    D_004CD40C = 0;
    if (D_0048746C == -5) {
        D_0048746C = AudioManager_CreateEntity(DMAudio, 9, 1);
        if (D_0048746C >= 0) {
            AudioManager_SetEntityStatus(DMAudio, D_0048746C, 1);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025e2e8);
#endif

#ifdef NON_MATCHING
struct ScriptCraneSpecialModels {
    u8 pad00[0x1E];
    u16 m_nCraneModel1;          // 0x1E
    u16 m_nCraneModel2;          // 0x20
    u16 m_nCraneModel3;          // 0x22
    u8 pad24[2];                 // 0x24..0x25
    u16 m_nCraneModel4;          // 0x26
    u16 m_nCraneModel5;          // 0x28
    u8 pad2A[0x54 - 0x2A];       // 0x2A..0x53
    u16 m_aGarageDoorModels[23]; // 0x54..0x81
    u8 pad82[0x12A - 0x82];      // 0x82..0x129
    u16 m_nExtraGarageDoorModel; // 0x12A
};

bool CGarages_IsModelIndexADoor(u32 model) {
    const ScriptCraneSpecialModels* specialModels =
        reinterpret_cast<const ScriptCraneSpecialModels*>(D_0048A040);
    for (s32 i = 0; i < 23; i++) {
        if (model == specialModels->m_aGarageDoorModels[i]) {
            return true;
        }
    }
    return model == specialModels->m_nExtraGarageDoorModel;
}
__asm__(".balign 8\n");
#else
bool FUN_0025e6a0(u32 model) {
    u16* m = (u16*)D_0048A040;
    if (model == m[0x54 / 2] || model == m[0x56 / 2] || model == m[0x58 / 2] || model == m[0x5A / 2] ||
        model == m[0x5C / 2] || model == m[0x5E / 2] || model == m[0x60 / 2] || model == m[0x62 / 2] ||
        model == m[0x64 / 2] || model == m[0x66 / 2] || model == m[0x68 / 2] || model == m[0x6A / 2] ||
        model == m[0x6C / 2] || model == m[0x6E / 2] || model == m[0x70 / 2] || model == m[0x72 / 2] ||
        model == m[0x74 / 2] || model == m[0x76 / 2] || model == m[0x78 / 2] || model == m[0x7A / 2] ||
        model == m[0x7C / 2] || model == m[0x7E / 2] || model == m[0x80 / 2]) {
        return true;
    }
    return model == m[0x12A / 2];
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void ScriptGaragesStaticInit(s32 initialize, s32 priority) {
    if (priority == 0xFFFF && initialize != 0) {
        for (s32 i = 0; i < 32; i++) {
            CGarage_Construct(&gScriptGarages[i]);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025e7d0);
#endif

#ifdef NON_MATCHING
void ScriptGaragesGlobalInit(void) {
    ScriptGaragesStaticInit(1, 0xFFFF);
}
__asm__(".balign 8\n");
#else
void FUN_0025e870(void) {
    FUN_0025e7d0(1, 0xFFFF);
}
__asm__(".balign 8\n");
#endif

INCLUDE_ASM("asm/nonmatchings/thescripts2", func_0025E890);
INCLUDE_ASM("asm/nonmatchings/thescripts2", func_0025E8B8);
INCLUDE_ASM("asm/nonmatchings/thescripts2", func_0025E8C8);
INCLUDE_ASM("asm/nonmatchings/thescripts2", func_0025E8D8);
INCLUDE_ASM("asm/nonmatchings/thescripts2", func_0025E8E8);

#ifdef NON_MATCHING
void CCranes_ResetCranes(void) {
    for (s32 i = 0; i < gScriptCraneCount; i++) {
        CCrane* crane = &gScriptCranes[i];
        crane->m_nCraneState = crane->m_nSavedCraneState;
        crane->m_nCraneStatus = crane->m_nSavedCraneStatus;
        CCranes_ClearHook(crane);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025ea40);
#endif

#ifdef NON_MATCHING
void CCranes_InitCranes(void) {
    if (gScriptCraneCount != 0) {
        CCranes_ResetCranes();
        return;
    }
    gScriptCraneCount = 0;
    gScriptMilitaryCraneCarsCollected = 0;
    for (s16 y = 0; y < 50; y++) {
        for (s16 x = 0; x < 50; x++) {
            CSector* sector = CWorld_GetSector(x, y);
            for (CPtrNodeDoubleLink* node = sector->m_buildings.m_pNode; node != NULL; node = node->pPrev) {
                CEntity* entity = static_cast<CEntity*>(node->pItem);
                const ScriptCraneSpecialModels* specialModels =
                    reinterpret_cast<const ScriptCraneSpecialModels*>(D_0048A040);
                s16 model = entity->m_nModelIndex;
                if (model == specialModels->m_nCraneModel1 || model == specialModels->m_nCraneModel2 ||
                    model == specialModels->m_nCraneModel3 || model == specialModels->m_nCraneModel4 ||
                    model == specialModels->m_nCraneModel5) {
                    CCranes_AddThisOneCrane(entity);
                }
            }
        }
    }
    CPtrNodeDoubleLink** bigBuildingLists = reinterpret_cast<CPtrNodeDoubleLink**>(gWorldLists);
    for (CPtrNodeDoubleLink* node = bigBuildingLists[2]; node != NULL; node = node->pPrev) {
        CEntity* entity = static_cast<CEntity*>(node->pItem);
        const ScriptCraneSpecialModels* specialModels =
            reinterpret_cast<const ScriptCraneSpecialModels*>(D_0048A040);
        s16 model = entity->m_nModelIndex;
        if (model == specialModels->m_nCraneModel1 || model == specialModels->m_nCraneModel2 ||
            model == specialModels->m_nCraneModel3 || model == specialModels->m_nCraneModel4 ||
            model == specialModels->m_nCraneModel5) {
            CCranes_AddThisOneCrane(entity);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025eab8);
#endif

#ifdef NON_MATCHING
void CCranes_AddThisOneCrane(CEntity* entity) {
    entity->m_matrix.right.x = 1.0f;
    entity->m_matrix.right.y = 0.0f;
    entity->m_matrix.right.z = 0.0f;
    entity->m_matrix.up.x = 0.0f;
    entity->m_matrix.up.y = 1.0f;
    entity->m_matrix.up.z = 0.0f;
    entity->m_matrix.at.x = 0.0f;
    entity->m_matrix.at.y = 0.0f;
    entity->m_matrix.at.z = 1.0f;
    if (gScriptCraneCount < 11) {
        CCrane* crane = &gScriptCranes[gScriptCraneCount];
        ZeroMemory(crane, 0, sizeof(CCrane));
        crane->m_nCraneStatus = 0;
        crane->m_pCraneEntity = entity;
        f32 hookAngle = static_cast<f32>(gScriptCraneCount);
        while (hookAngle > 6.283f) {
            hookAngle -= 6.283f;
        }
        crane->m_fHookAngle = hookAngle;
        crane->m_fHookOffset = 20.0f;
        crane->m_fHookHeight = 20.0f;
        crane->m_nTimeForNextCheck = 0;
        crane->m_nCraneState = 0;
        crane->m_bWasMilitaryCrane = 0;
        const ScriptCraneSpecialModels* specialModels =
            reinterpret_cast<const ScriptCraneSpecialModels*>(D_0048A040);
        if (entity->m_nModelIndex == specialModels->m_nCraneModel1) {
            crane->m_bIsTop = 0;
        } else {
            crane->m_bIsTop = 1;
        }
        CCranes_ClearHook(crane);
        gScriptCraneCount++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025ec40);
#endif

#ifdef NON_MATCHING
void CCranes_ClearHook(CCrane* crane) {
    crane->m_pHook = NULL;
}
#else
void FUN_0025edd0(u8* crane) {
    *(u32*)(crane + 0x04) = 0;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void CCranes_ActivateCrane(f32 infX, f32 supX, f32 infY, f32 supY, f32 dropX, f32 dropY, f32 dropZ, f32 heading, s32 isCrusher, s32 isMilitary, f32 posX, f32 posY) {
    if (posX <= -10000.0f || posY <= -10000.0f) {
        posX = dropX;
        posY = dropY;
    }
    s32 bestIdx = -1;
    f32 bestDist = 99999.9f;
    for (s32 i = 0; i < gScriptCraneCount; i++) {
        CCrane* crane = &gScriptCranes[i];
        f32 dx = posX - crane->m_pCraneEntity->m_matrix.pos.x;
        f32 dy = posY - crane->m_pCraneEntity->m_matrix.pos.y;
        f32 dist = Sqrt(dx * dx + dy * dy);
        if (dist < bestDist && dist < 100.0f) {
            bestDist = dist;
            bestIdx = i;
        }
    }
    CCrane* crane = &gScriptCranes[bestIdx];
    crane->m_fPickupX1 = infX;
    crane->m_fPickupX2 = supX;
    crane->m_fPickupY1 = infY;
    crane->m_fPickupY2 = supY;
    crane->m_vecDropoffTarget.x = dropX;
    crane->m_vecDropoffTarget.y = dropY;
    crane->m_vecDropoffTarget.z = dropZ;
    crane->m_nCraneStatus = 1;
    crane->m_pVehiclePickedUp = NULL;
    crane->m_nVehiclesCollected = 0;
    crane->m_fDropoffHeading = heading;
    crane->m_bIsCrusher = isCrusher;
    crane->m_bIsMilitaryCrane = isMilitary;
    crane->m_bWasMilitaryCrane = (isMilitary != 0 || crane->m_bWasMilitaryCrane != 0) ? 1 : 0;
    crane->m_nTimeForNextCheck = 0;
    crane->m_nCraneState = 0;
    f32 midX = (infX + supX) * 0.5f;
    f32 midY = (infY + supY) * 0.5f;
    f32 midZ;
    if (isCrusher != 0) {
        midZ = -0.951f;
    } else if (isMilitary != 0) {
        midZ = 10.7862f;
    } else {
        midZ = CWorld_FindGroundZForCoord(midX, midY);
    }
    crane->FindParametersForTarget(midX, midY, midZ,
                                   &crane->m_fPickupAngle, &crane->m_fPickupDistance, &crane->m_fPickupHeight);
    crane->FindParametersForTarget(dropX, dropY, dropZ,
                                   &crane->m_fDropoffAngle, &crane->m_fDropoffDistance, &crane->m_fDropoffHeight);
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025edd8);
#endif

INCLUDE_ASM("asm/nonmatchings/thescripts2", func_0025F078);

#ifdef NON_MATCHING
s32 CCranes_IsThisCarPickedUp(f32 x, f32 y, CVehicle* pVehicle) {
    s32 result = 0;
    for (s16 i = 0; i < gScriptCraneCount; i++) {
        CCrane* crane = &gScriptCranes[i];
        f32 dx = x - crane->m_pCraneEntity->m_matrix.pos.x;
        f32 dy = y - crane->m_pCraneEntity->m_matrix.pos.y;
        if (Sqrt(dx * dx + dy * dy) < 100.0f && crane->m_pVehiclePickedUp == pVehicle) {
            if (crane->m_nCraneState == 2 || crane->m_nCraneState == 4) {
                result = 1;
            }
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025f088);
#endif

#ifdef NON_MATCHING
void CCranes_UpdateCranes(void) {
    for (s16 i = 0; i < gScriptCraneCount; i++) {
        CCrane* crane = &gScriptCranes[i];
        bool shouldUpdate = crane->m_bIsTop || crane->m_bIsCrusher;
        if (!shouldUpdate) {
            f32 x = crane->m_pCraneEntity->m_matrix.pos.x;
            f32 y = crane->m_pCraneEntity->m_matrix.pos.y;
            f32 camX = TheCameraMatrix.m_matrix.pos.x;
            f32 camY = TheCameraMatrix.m_matrix.pos.y;
            shouldUpdate = (x < camX + 300.0f && x > camX - 300.0f &&
                            y < camY + 300.0f && y > camY - 300.0f);
        }
        if (shouldUpdate) {
            crane->Update();
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025f140);
#endif

#ifdef NON_MATCHING
void CCranes_DrawHookLines(void) {
    RwRenderStateSet(6, 1);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(10, 1);
    RwRenderStateSet(8, 5);
    RwRenderStateSet(9, 6);
    RwRenderStateSet(7, 2);
    RwRenderStateSet(1, 0);
    for (s32 i = 0; i < gScriptCraneCount; i++) {
        CCrane* crane = &gScriptCranes[i];
        CEntity* hook = crane->m_pHook;
        if (hook != NULL) {
            CEntity* entity = crane->m_pCraneEntity;
            f32 x = entity->m_matrix.pos.x;
            f32 y = entity->m_matrix.pos.y;
            f32 camX = TheCameraMatrix.m_matrix.pos.x;
            f32 camY = TheCameraMatrix.m_matrix.pos.y;
            if (x < camX + 300.0f && x > camX - 300.0f &&
                y < camY + 300.0f && y > camY - 300.0f) {
                RwIm3DVertexStub* line = TempBufferRenderVertices;
                line[0].x = hook->m_matrix.pos.x;
                line[0].y = hook->m_matrix.pos.y;
                line[0].z = hook->m_matrix.pos.z;
                line[0].r = 0;
                line[0].g = 0;
                line[0].b = 0;
                line[0].a = 0xFF;
                line[1].r = 0;
                line[1].g = 0;
                line[1].b = 0;
                line[1].a = 0xFF;
                line[1].x = entity->m_matrix.right.x * 23.832f + entity->m_matrix.at.x * 8.437f + entity->m_matrix.pos.x;
                line[1].y = entity->m_matrix.right.y * 23.832f + entity->m_matrix.at.y * 8.437f + entity->m_matrix.pos.y;
                line[1].z = entity->m_matrix.right.z * 23.832f + entity->m_matrix.at.z * 8.437f + entity->m_matrix.pos.z;
                if (RwIm3DTransform(TempBufferRenderVertices, 2, 0, 0) != 0) {
                    RwIm3DRenderLine(0, 1);
                    RwIm3DEnd();
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025f260);
#endif

#ifdef NON_MATCHING
void CCrane::Update() {
    CEntity* craneEntity = m_pCraneEntity;
    u8* craneBytes = reinterpret_cast<u8*>(this);
    const u64 kUsesCollision = 0x200ULL;
    const u64 kCollisionProof = 0x10000000ULL;
    const u64 kLightsOn = 0x400000000000ULL;
    const s32 kPedEnterCarState = 0x3D;

    bool active = false;
    if (m_nCraneStatus == ACTIVATED || m_nCraneStatus == DEACTIVATED) {
        if (Abs(GetGameCamPosition(TheCamera)[0] - craneEntity->m_matrix.pos.x) < 150.0f &&
            Abs(GetGameCamPosition(TheCamera)[1] - craneEntity->m_matrix.pos.y) < 150.0f) {
            active = true;
        }
    }
    if (!active && m_nCraneState != IDLE) {
        active = true;
    }
    if (active) {
        switch (m_nCraneState) {
        case IDLE: {
            f32 hz = m_fPickupHeight + 4.0f;
            if (m_bIsCrusher != 0) {
                hz += 4.5f;
            }
            if (GoTowardsTarget(m_fPickupAngle, m_fPickupDistance, hz, 1.0f) != 0 &&
                m_nTimeForNextCheck < m_snTimeInMilliseconds) {
                if (static_cast<u16>(ms_nCurrentScanCode) < 0xFFFF) {
                    ms_nCurrentScanCode = static_cast<s16>(static_cast<u16>(ms_nCurrentScanCode) + 1);
                } else {
                    CWorld_ClearScanCodes();
                    ms_nCurrentScanCode = 1;
                }
                s32 minX = static_cast<s32>(m_fPickupX1 * 0.0125f + 30.0f);
                s32 maxX = static_cast<s32>(m_fPickupX2 * 0.0125f + 30.0f);
                s32 minY = static_cast<s32>(m_fPickupY1 * 0.0125f + 25.0f);
                s32 maxY = static_cast<s32>(m_fPickupY2 * 0.0125f + 25.0f);
                if (minX < 0) minX = 0;
                if (minX > 49) minX = 49;
                if (maxX < 0) maxX = 0;
                if (maxX > 49) maxX = 49;
                if (minY < 0) minY = 0;
                if (minY > 49) minY = 49;
                if (maxY < 0) maxY = 0;
                if (maxY > 49) maxY = 49;
                for (u32 x = static_cast<u32>(minX); x <= static_cast<u32>(maxX); x++) {
                    for (u32 y = static_cast<u32>(minY); y <= static_cast<u32>(maxY); y++) {
                        FindCarInSectorList(&CWorld_GetSector(x, y)->m_vehicles);
                        FindCarInSectorList(&CWorld_GetSector(x, y)->m_vehiclesOverlap);
                    }
                }
            }
            break;
        }
        case GOING_TOWARDS_TARGET: {
            CVehicle* veh = m_pVehiclePickedUp;
            if (veh == NULL) {
                m_nCraneState = IDLE;
            } else {
                f32 vx = veh->m_matrix.pos.x;
                f32 vy = veh->m_matrix.pos.y;
                if (vx >= m_fPickupX1 && vx <= m_fPickupX2 &&
                    vy >= m_fPickupY1 && vy <= m_fPickupY2 &&
                    veh->m_pDriver == NULL &&
                    Abs(veh->m_vecFrictionMoveSpeed.x) <= 0.01f &&
                    Abs(veh->m_vecFrictionMoveSpeed.y) <= 0.01f &&
                    Abs(veh->m_vecFrictionMoveSpeed.z) <= 0.01f &&
                    !(FindPlayerPed()->m_nPedState == kPedEnterCarState &&
                      FindPlayerPed()->m_carInObjective == veh)) {
                    f32 maxZ = CModelInfo::ms_modelInfoPtrs[veh->m_nModelIndex]->GetColModel()->m_boundBox.m_vecMax.z;
                    f32 targetAngle;
                    f32 targetDistance;
                    f32 targetHeight;
                    FindParametersForTarget(vx, vy, veh->m_matrix.pos.z + maxZ,
                                            &targetAngle, &targetDistance, &targetHeight);
                    if (GoTowardsTarget(targetAngle, targetDistance, targetHeight, 1.0f) != 0) {
                        f32 dx = vx - m_vecHookCurPos.x;
                        f32 dy = vy - m_vecHookCurPos.y;
                        f32 dz = (veh->m_matrix.pos.z + maxZ) - m_vecHookCurPos.z;
                        if (dx * dx + dy * dy + dz * dz < 0.25f) {
                            m_nCraneState = GOING_TOWARDS_TARGET_ONLY_HEIGHT;
                            m_vecHookVelocity.x *= 0.4f;
                            m_vecHookVelocity.y *= 0.4f;
                            veh->m_nFlags260 &= ~kLightsOn;
                            veh->m_nFlags &= ~kUsesCollision;
                            if (m_bIsCrusher != 0) {
                                veh->m_nFlags |= kCollisionProof;
                            }
                            s32 distance = FUN_001b56c0(AudioManager, &craneEntity->m_matrix.pos.x);
                            if (distance < 10000) {
                                s32 volume = ComputeVolume(10000.0f, Sqrt(static_cast<f32>(distance)),
                                                           AudioManager, 100);
                                if (volume > 0) {
                                    DirectlyEnqueueSample(AudioManager, 0x61, 0, 0, 1,
                                                 GetSampleInfoUnk08(SampleManager, 0x61),
                                                 volume & 0xFF, 0x23);
                                }
                            }
                        }
                    }
                } else {
                    m_pVehiclePickedUp = NULL;
                    m_nCraneState = IDLE;
                }
            }
            break;
        }
        case LIFTING_TARGET: {
            RotateCarriedCarProperly();
            f32 hz = m_fDropoffHeight + 2.0f;
            if (m_bIsCrusher != 0) {
                hz += 3.0f;
            }
            if (GoTowardsTarget(m_fDropoffAngle, m_fDropoffDistance, hz, 0.3f) != 0) {
                m_nCraneState = ROTATING_TARGET;
            }
            CVehicle* veh = m_pVehiclePickedUp;
            if (veh == NULL || veh->m_pDriver != NULL) {
                m_pVehiclePickedUp = NULL;
                m_nCraneState = IDLE;
            }
            break;
        }
        case GOING_TOWARDS_TARGET_ONLY_HEIGHT: {
            RotateCarriedCarProperly();
            f32 hz = (m_bIsCrusher != 0) ? 7.0f : 4.0f;
            if (GoTowardsHeightTarget(m_fPickupHeight + hz, 0.3f)) {
                m_nCraneState = LIFTING_TARGET;
            }
            CVehicle* veh = m_pVehiclePickedUp;
            if (veh == NULL || veh->m_pDriver != NULL) {
                m_pVehiclePickedUp = NULL;
                m_nCraneState = IDLE;
            }
            break;
        }
        case ROTATING_TARGET: {
            bool rotated = RotateCarriedCarProperly();
            if (GoTowardsTarget(m_fDropoffAngle, m_fDropoffDistance, m_fDropoffHeight, 0.3f) != 0 &&
                rotated) {
                CVehicle* veh = m_pVehiclePickedUp;
                f32 distanceFromPlayer = 0.0f;
                if (veh != NULL) {
                    f32 pPos1[4], pPos2[4], pPos3[4], pPos4[4];
                    FindPlayerCoors(pPos1);
                    FindPlayerCoors(pPos2);
                    FindPlayerCoors(pPos3);
                    FindPlayerCoors(pPos4);
                    f32 dx = pPos1[0] - veh->m_matrix.pos.x;
                    f32 dx2 = pPos2[0] - veh->m_matrix.pos.x;
                    f32 dy = pPos3[1] - veh->m_matrix.pos.y;
                    f32 dy2 = pPos4[1] - veh->m_matrix.pos.y;
                    distanceFromPlayer = Sqrt(dx * dx2 + dy * dy2);
                }
                if (distanceFromPlayer > 5.0f || m_bWasMilitaryCrane == 0) {
                    m_nCraneState = DROPPING_TARGET;
                    if (veh != NULL) {
                        veh->m_nFlags |= kUsesCollision;
                        veh->m_nStaticFrames = 0;
                        m_nVehiclesCollected++;
                        if (m_bIsMilitaryCrane != 0) {
                            CCranes_RegisterCarForMilitaryCrane(veh->m_nModelIndex);
                            if (!CCranes_HaveAllCarsBeenCollectedByMilitaryCrane()) {
                                reinterpret_cast<CPlayerInfo*>(gPlayers)[static_cast<u8>(PlayerInFocus)].m_nMoney += 1500;
                                TriggerMessage(D_004AE6C0, 1500, 4000, -1);
                            }
                            CWorld_Remove(veh, 1);
                            veh->DestroyEntity(3);
                        }
                    }
                    m_pVehiclePickedUp = NULL;
                }
            }
            break;
        }
        case DROPPING_TARGET: {
            f32 speed = (m_bIsCrusher != 0) ? 0.6f : 0.3f;
            f32 hz = (m_bIsCrusher != 0) ? 7.0f : 2.0f;
            if (GoTowardsTarget(m_fDropoffAngle, m_fDropoffDistance, m_fDropoffHeight + hz,
                                speed) != 0) {
                m_nCraneState = IDLE;
                m_nTimeForNextCheck = m_snTimeInMilliseconds + 10000;
            }
            break;
        }
        }
        f32 targetX, targetY, targetZ;
        CalcHookCoordinates(&targetX, &targetY, &targetZ);
        m_vecHookVelocity.x += (targetX - m_vecHookCurPos.x) * ms_fTimeStep * 0.001f;
        m_vecHookVelocity.y += (targetY - m_vecHookCurPos.y) * ms_fTimeStep * 0.001f;
        f32 damp = PowF(0.98f, ms_fTimeStep);
        m_vecHookVelocity.x *= damp;
        m_vecHookVelocity.y *= damp;
        m_vecHookCurPos.x += m_vecHookVelocity.x * ms_fTimeStep;
        m_vecHookCurPos.y += m_vecHookVelocity.y * ms_fTimeStep;
        m_vecHookCurPos.z = targetZ;
        if (m_nCraneState > GOING_TOWARDS_TARGET && m_nCraneState < DROPPING_TARGET &&
            m_pVehiclePickedUp != NULL) {
            CVehicle* veh = m_pVehiclePickedUp;
            f32 maxZ = CModelInfo::ms_modelInfoPtrs[veh->m_nModelIndex]->GetColModel()->m_boundBox.m_vecMax.z;
            veh->m_matrix.pos.x = m_vecHookCurPos.x;
            veh->m_matrix.pos.y = m_vecHookCurPos.y;
            veh->m_matrix.pos.z = targetZ - maxZ;
            veh->SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
            f32 ux = targetX - m_vecHookCurPos.x;
            f32 uy = targetY - m_vecHookCurPos.y;
            f32 uz = 20.0f;
            f32 len2 = ux * ux + uy * uy + 400.0f;
            if (len2 <= 0.0f) {
                ux = 1.0f;
            } else {
                f32 inv = 1.0f / Sqrt(len2);
                ux *= inv;
                uy *= inv;
                uz *= inv;
            }
            f32 rx = veh->m_matrix.up.y * uz - veh->m_matrix.up.z * uy;
            f32 ry = -veh->m_matrix.up.x * uz + veh->m_matrix.up.z * ux;
            f32 rz = veh->m_matrix.up.x * uy - veh->m_matrix.up.y * ux;
            f32 fx = uy * rz - uz * ry;
            f32 fy = -ux * rz + uz * rx;
            f32 fz = ux * ry - uy * rx;
            veh->m_matrix.right.x = rx;
            veh->m_matrix.right.y = ry;
            veh->m_matrix.right.z = rz;
            veh->m_matrix.up.x = fx;
            veh->m_matrix.up.y = fy;
            veh->m_matrix.up.z = fz;
            veh->m_matrix.at.x = ux;
            veh->m_matrix.at.y = uy;
            veh->m_matrix.at.z = uz;
        }
    } else {
        u32 r = (static_cast<u32>(craneEntity->m_nRandomSeed) + (m_snTimeInMilliseconds >> 11)) & 0xF;
        if (r < 4) {
            m_fHookAngle -= ms_fTimeStep * 0.002f;
            if (m_fHookAngle < 0.0f) {
                m_fHookAngle += 6.283f;
            }
        } else if (r >= 6 && r < 12) {
            m_fHookAngle += ms_fTimeStep * 0.002f;
            if (m_fHookAngle > 6.283f) {
                m_fHookAngle -= 6.283f;
            }
        }
        CalcHookCoordinates(&m_vecHookCurPos.x, &m_vecHookCurPos.y, &m_vecHookCurPos.z);
        m_vecHookVelocity.x = 0.0f;
        m_vecHookVelocity.y = 0.0f;
    }
    f32 c = GameCos(m_fHookAngle);
    f32 s = GameSin(m_fHookAngle);
    craneEntity->m_matrix.right.x = c;
    craneEntity->m_matrix.right.y = s;
    craneEntity->m_matrix.up.x = -s;
    craneEntity->m_matrix.up.y = c;
    CMatrix* rw = craneEntity->m_pMatrix;
    if (rw != NULL) {
        rw->right.x = craneEntity->m_matrix.right.x;
        rw->right.y = craneEntity->m_matrix.right.y;
        rw->right.z = craneEntity->m_matrix.right.z;
        rw->up.x = craneEntity->m_matrix.up.x;
        rw->up.y = craneEntity->m_matrix.up.y;
        rw->up.z = craneEntity->m_matrix.up.z;
        rw->at.x = craneEntity->m_matrix.at.x;
        rw->at.y = craneEntity->m_matrix.at.y;
        rw->at.z = craneEntity->m_matrix.at.z;
        rw->pos.x = craneEntity->m_matrix.pos.x;
        rw->pos.y = craneEntity->m_matrix.pos.y;
        rw->pos.z = craneEntity->m_matrix.pos.z;
    }
    craneEntity->UpdateRwFrame();
    SetHookMatrix();
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_0025f570);
#endif

#ifdef NON_MATCHING
bool CCrane::RotateCarriedCarProperly() {
    if (m_fDropoffHeading > 0.0f) {
        CVehicle* veh = m_pVehiclePickedUp;
        if (veh != NULL) {
            f32 currentAngle = CVectorAtan2(veh->m_matrix.up.y, veh->m_matrix.up.x);
            if (currentAngle < 0.0f) {
                currentAngle += 6.2831855f;
            }
            f32 angleDelta = m_fDropoffHeading - currentAngle;
            while (angleDelta < -1.5707964f) {
                angleDelta += 3.1415927f;
            }
            while (angleDelta > 1.5707964f) {
                angleDelta -= 3.1415927f;
            }
            f32 deltaThisFrame = ms_fTimeStep * 0.0035f;
            if (Abs(angleDelta) > deltaThisFrame) {
                if (angleDelta < 0.0f) {
                    deltaThisFrame = -deltaThisFrame;
                }
                f32 c = GameCos(deltaThisFrame);
                f32 s = GameSin(deltaThisFrame);
                for (s32 row = 0; row < 4; row++) {
                    f32* v = &veh->m_matrix.right.x + row * 4;
                    f32 x = v[0];
                    f32 y = v[1];
                    v[0] = c * x - s * y;
                    v[1] = s * x + c * y;
                }
                return false;
            }
        }
    }
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00260398);
#endif

#ifdef NON_MATCHING
void CCrane::FindCarInSectorList(CPtrListDoubleLink* pList) {
    for (CPtrNodeDoubleLink* node = pList->m_pNode; node != NULL; node = node->pPrev) {
        CVehicle* vehicle = static_cast<CVehicle*>(node->pItem);
        if (vehicle->m_nScanCode != ms_nCurrentScanCode) {
            vehicle->m_nScanCode = ms_nCurrentScanCode;
            f32 vx = vehicle->m_matrix.pos.x;
            f32 vy = vehicle->m_matrix.pos.y;
            if (vx > m_fPickupX1 && vx < m_fPickupX2 &&
                vy > m_fPickupY1 && vy < m_fPickupY2 &&
                vehicle->m_pDriver == NULL &&
                Abs(vehicle->m_vecFrictionMoveSpeed.x) < 0.01f &&
                Abs(vehicle->m_vecFrictionMoveSpeed.y) < 0.01f &&
                Abs(vehicle->m_vecFrictionMoveSpeed.z) < 0.01f &&
                (vehicle->m_vehType == 0 || vehicle->m_vehType == 6) &&
                vehicle->m_nEntityStatus != STATUS_WRECKED &&
                vehicle->m_fHealth >= 250.0f) {
                s16 model = vehicle->m_nModelIndex;
                if (DoesCranePickUpThisCarType(model) &&
                    (m_bIsMilitaryCrane == 0 || !CCranes_DoesMilitaryCraneHaveThisOneAlready(model))) {
                    m_pVehiclePickedUp = vehicle;
                    if (vehicle != NULL) {
                        CEntity_RegisterReference(vehicle, &m_pVehiclePickedUp);
                    }
                    m_nCraneState = GOING_TOWARDS_TARGET;
                } else {
                    if ((vehicle->m_nFlags260 & 0x40000000000000ULL) == 0) {
                        vehicle->m_nFlags260 |= 0x40000000000000ULL;
                        if (m_bIsMilitaryCrane == 0) {
                            TriggerMessage(D_004AE6F8, -1, 4000, -1);
                        } else {
                            const char* msg = DoesCranePickUpThisCarType(model) ? D_004AE6E8 : D_004AE6F0;
                            TriggerMessage(msg, -1, 4000, -1);
                        }
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00260610);
#endif

#ifdef NON_MATCHING
bool CCrane::DoesCranePickUpThisCarType(s32 model) {
    if (m_bIsCrusher == 0) {
        if (m_bIsMilitaryCrane == 0) {
            return true;
        }
        return model == 0xC2 || model == 0xE3 || model == 0xEA || model == 0xC1 ||
               model == 0xF6 || model == 0xDA || model == 0xCF;
    }
    return model != 0xC2 && model != 0xF1 && model != -0x3BE && model != -0x3C6 &&
           model != -0x3B6 && model != 0xED && model != 0xEA && model != 0xDC &&
           model != 0xD8 && model != 0xF6;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00260848);
#endif

#ifdef NON_MATCHING
bool CCranes_DoesMilitaryCraneHaveThisOneAlready(s32 model) {
    switch (model) {
    case 0xC1: return (gScriptMilitaryCraneCarsCollected & 8) != 0;
    case 0xC2: return (gScriptMilitaryCraneCarsCollected & 1) != 0;
    case 0xCF: return (gScriptMilitaryCraneCarsCollected & 0x40) != 0;
    case 0xDA: return (gScriptMilitaryCraneCarsCollected & 0x20) != 0;
    case 0xE3: return (gScriptMilitaryCraneCarsCollected & 2) != 0;
    case 0xEA: return (gScriptMilitaryCraneCarsCollected & 4) != 0;
    case 0xF6: return (gScriptMilitaryCraneCarsCollected & 0x10) != 0;
    default: return false;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00260920);
#endif

#ifdef NON_MATCHING
void CCranes_RegisterCarForMilitaryCrane(s32 model) {
    switch (model) {
    case 0xC1: gScriptMilitaryCraneCarsCollected |= 8; break;
    case 0xC2: gScriptMilitaryCraneCarsCollected |= 1; break;
    case 0xCF: gScriptMilitaryCraneCarsCollected |= 0x40; break;
    case 0xDA: gScriptMilitaryCraneCarsCollected |= 0x20; break;
    case 0xE3: gScriptMilitaryCraneCarsCollected |= 2; break;
    case 0xEA: gScriptMilitaryCraneCarsCollected |= 4; break;
    case 0xF6: gScriptMilitaryCraneCarsCollected |= 0x10; break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_002609d8);
#endif

#ifdef NON_MATCHING
bool CCranes_HaveAllCarsBeenCollectedByMilitaryCrane(void) {
    return (gScriptMilitaryCraneCarsCollected & 0x7F) == 0x7F;
}
__asm__(".balign 8\n");
#else
bool FUN_00260a78(void) {
    return (D_0048747C & 0x7F) == 0x7F;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
bool CCrane::GoTowardsTarget(f32 rot, f32 ext, f32 hookZ, f32 speed) {
    f32 dRot = rot - m_fHookAngle;
    while (dRot > 3.1415f) dRot -= 6.283f;
    while (dRot < -3.1415f) dRot += 6.283f;
    f32 stepRot = ms_fTimeStep * speed * 0.004f;
    bool okRot;
    if (Abs(dRot) < stepRot) {
        m_fHookAngle = rot;
        okRot = true;
    } else {
        if (dRot < 0.0f) {
            m_fHookAngle -= stepRot;
            if (m_fHookAngle < 0.0f) {
                m_fHookAngle += 6.283f;
            }
        } else {
            m_fHookAngle += stepRot;
            if (m_fHookAngle > 6.283f) {
                m_fHookAngle -= 6.283f;
            }
        }
        okRot = false;
    }

    f32 dExt = ext - m_fHookOffset;
    f32 stepExt = ms_fTimeStep * speed * 0.1f;
    bool okExt;
    if (Abs(dExt) < stepExt) {
        m_fHookOffset = ext;
        okExt = true;
    } else {
        if (dExt < 0.0f) {
            m_fHookOffset -= stepExt;
        } else {
            m_fHookOffset += stepExt;
        }
        okExt = false;
    }

    f32 dZ = hookZ - m_fHookHeight;
    f32 stepZ = ms_fTimeStep * speed * 0.06f;
    bool okZ;
    if (Abs(dZ) < stepZ) {
        m_fHookHeight = hookZ;
        okZ = true;
    } else {
        if (dZ < 0.0f) {
            m_fHookHeight -= stepZ;
        } else {
            m_fHookHeight += stepZ;
        }
        okZ = false;
    }

    return okRot && okExt && okZ;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00260a90);
#endif

#ifdef NON_MATCHING
bool CCrane::GoTowardsHeightTarget(f32 fTargetHeight, f32 fSpeedMultiplier) {
    f32 fHeightDelta = fTargetHeight - m_fHookHeight;
    f32 fHeightChange = ms_fTimeStep * fSpeedMultiplier * 0.06f;
    if (Abs(fHeightDelta) < fHeightChange) {
        m_fHookHeight = fTargetHeight;
        return true;
    }
    if (fHeightDelta < 0.0f) {
        m_fHookHeight -= fHeightChange;
    } else {
        m_fHookHeight += fHeightChange;
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00260ca8);
#endif

#ifdef NON_MATCHING
void CCrane::FindParametersForTarget(f32 x, f32 y, f32 z, f32* pAngle, f32* pDistance, f32* pHeight) {
    f32 dx = x - m_pCraneEntity->m_matrix.pos.x;
    f32 dy = y - m_pCraneEntity->m_matrix.pos.y;
    f32 angle = CVectorAtan2(dy, dx);
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    *pAngle = angle;
    *pDistance = Sqrt(dx * dx + dy * dy);
    *pHeight = z;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00260d10);
#endif

#ifdef NON_MATCHING
void CCrane::CalcHookCoordinates(f32* pX, f32* pY, f32* pZ) {
    *pX = m_pCraneEntity->m_matrix.pos.x + GameCos(m_fHookAngle) * m_fHookOffset;
    *pY = m_pCraneEntity->m_matrix.pos.y + GameSin(m_fHookAngle) * m_fHookOffset;
    *pZ = m_fHookHeight;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00260df8);
#endif

#ifdef NON_MATCHING
void CCrane::SetHookMatrix() {
    if (m_pHook == NULL) {
        return;
    }
    m_pHook->m_matrix.pos.x = m_vecHookCurPos.x;
    m_pHook->m_matrix.pos.y = m_vecHookCurPos.y;
    m_pHook->m_matrix.pos.z = m_vecHookCurPos.z;

    f32 upX = m_vecHookInitPos.x - m_vecHookCurPos.x;
    f32 upY = m_vecHookInitPos.y - m_vecHookCurPos.y;
    f32 upZ = 20.0f;
    f32 lenSq = upX * upX + upY * upY + 400.0f;
    if (lenSq <= 0.0f) {
        upX = 1.0f;
    } else {
        f32 invLen = 1.0f / Sqrt(lenSq);
        upX *= invLen;
        upY *= invLen;
        upZ *= invLen;
    }

    f32 rightX = upZ;
    f32 rightY = 0.0f;
    f32 rightZ = -upX;
    f32 forwardX = upY * rightZ - upZ * rightY;
    f32 forwardY = -upX * rightZ + upZ * rightX;
    f32 forwardZ = upX * rightY - upY * rightX;
    m_pHook->m_matrix.right.x = rightX;
    m_pHook->m_matrix.right.y = rightY;
    m_pHook->m_matrix.right.z = rightZ;
    m_pHook->m_matrix.up.x = forwardX;
    m_pHook->m_matrix.up.y = forwardY;
    m_pHook->m_matrix.up.z = forwardZ;
    m_pHook->m_matrix.at.x = upX;
    m_pHook->m_matrix.at.y = upY;
    m_pHook->m_matrix.at.z = upZ;

    m_pHook->m_matrix.SetRotate(0.0f, 0.0f, -1.5707964f);
    m_pHook->m_matrix.pos.x = m_vecHookCurPos.x;
    m_pHook->m_matrix.pos.y = m_vecHookCurPos.y;
    m_pHook->m_matrix.pos.z = m_vecHookCurPos.z;

    CMatrix* rw = m_pHook->m_pMatrix;
    if (rw != NULL) {
        rw->right.x = m_pHook->m_matrix.right.x;
        rw->right.y = m_pHook->m_matrix.right.y;
        rw->right.z = m_pHook->m_matrix.right.z;
        rw->up.x = m_pHook->m_matrix.up.x;
        rw->up.y = m_pHook->m_matrix.up.y;
        rw->up.z = m_pHook->m_matrix.up.z;
        rw->at.x = m_pHook->m_matrix.at.x;
        rw->at.y = m_pHook->m_matrix.at.y;
        rw->at.z = m_pHook->m_matrix.at.z;
        rw->pos.x = m_pHook->m_matrix.pos.x;
        rw->pos.y = m_pHook->m_matrix.pos.y;
        rw->pos.z = m_pHook->m_matrix.pos.z;
    }
    m_pHook->UpdateRwFrame();
    static_cast<CPhysical*>(m_pHook)->RemoveAndAdd();
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00260e90);
#endif

#ifdef NON_MATCHING
bool CCranes::IsThisCarBeingCarriedByAnyCrane(CVehicle* pVehicle) {
    for (s32 i = 0; i < gScriptCraneCount; i++) {
        CCrane* crane = &gScriptCranes[i];
        if (crane->m_pVehiclePickedUp == pVehicle &&
            (crane->m_nCraneState == CCrane::LIFTING_TARGET ||
             crane->m_nCraneState == CCrane::GOING_TOWARDS_TARGET_ONLY_HEIGHT ||
             crane->m_nCraneState == CCrane::ROTATING_TARGET)) {
            return true;
        }
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00261280);
#endif

#ifdef NON_MATCHING
bool CCranes::IsThisCarBeingTargettedByAnyCrane(CVehicle* pVehicle) {
    for (s32 i = 0; i < gScriptCraneCount; i++) {
        if (gScriptCranes[i].m_pVehiclePickedUp == pVehicle) {
            return true;
        }
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_002612e8);
#endif

INCLUDE_ASM("asm/nonmatchings/thescripts2", func_00261338);

#ifdef NON_MATCHING
CPathSearchNodeList* PathSearchNodeList_Initialise(CPathSearchNodeList* list) {
    FUN_0011ca40(&list->m_aNodes[0]);
    list->m_aNodes[0].m_pNext = NULL;
    list->m_pHead = &list->m_aNodes[0];
    u8 buf[16];
    FUN_00403798(buf, reinterpret_cast<u8*>(list) + sizeof(CPathSearchNodeList), 0);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00261358);
#endif

#ifdef NON_MATCHING
CPathSearchNodeList* PathSearchNodeList_GetInstance(void) {
    if (D_005102B8 == 0) {
        PathSearchNodeList_Initialise(&gPathSearchNodeList);
        D_005102B8 = 1;
    }
    return &gPathSearchNodeList;
}
__asm__(".balign 8\n");
#else
void* FUN_002613d8(void) {
    if (D_005102B8 == 0) {
        FUN_00261358(D_00510280);
        D_005102B8 = 1;
    }
    return D_00510280;
}
__asm__(".balign 8\n");
#endif

INCLUDE_ASM("asm/nonmatchings/thescripts2", func_00261420);

#ifdef NON_MATCHING
void PathSearchNodeList_MoveNodeToFront(CPathSearchNodeList* list, s8 index) {
    CPathSearchNode* base = &list->m_aNodes[0];
    CPathSearchNode* node = (index == -1) ? NULL : (base + index);
    FUN_0011cf50(node);
    node->m_pNext = list->m_pHead;
    list->m_pHead = node;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00261428);
#endif

INCLUDE_ASM("asm/nonmatchings/thescripts2", func_00261490);

#ifdef NON_MATCHING
CProjectile::CProjectile(s32 modelIndex, s32 projectileParam) : CObject() {
    m_nProjectileParam = projectileParam;
    m_vtable = D_00490528;
    m_fTurnMass = 1.0f;
    m_fAirResistance = 0.99999f;
    m_fElasticity = 0.75f;
    m_fPercentSubmerged = 0.0008f;
    m_bExplosionProof = true;
    m_fMass = 1.0f;
    SetModelIndex(modelIndex);
    ObjectCreatedBy = MISSION_OBJECT;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00261498);
#endif

#ifdef NON_MATCHING
void CProjectile::Destroy(u32 flags) {
    m_vtable = D_00490528;
    FUN_00131248(this, 0);
    if ((flags & 1) != 0) {
        FUN_001313d0(this);
    }
}
__asm__(".balign 8\n");
#else
void FUN_00261558(u8* self, u32 flags) {
    *(u32**)(self + 0x5C) = D_00490528;
    FUN_00131248(self, 0);
    if ((flags & 1) != 0) {
        FUN_001313d0(self);
    }
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
CPathSearchState* PathSearchState_Initialise(CPathSearchState* state, u16 targetNode, u16 startNode,
                                             u16* pathNodes, u16 maxNodes) {
    state->m_nTargetNode = targetNode;
    state->m_nStartNode = startNode;
    state->m_pPathNodes = pathNodes;
    state->m_nMaxNodes = maxNodes;
    state->m_nState = 0;
    state->m_nNumNodes = 0;
    return state;
}
__asm__(".balign 8\n");
#else
void* FUN_002615b0(u16* self, u16 a, u16 b, u32 c, u16 d) {
    self[0] = a;
    self[1] = b;
    *(u32*)(self + 4) = c;
    self[6] = d;
    *(u32*)(self + 2) = 0;
    self[7] = 0;
    return self;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
CFontData* Font_GetFontData(CFontData* font) {
    return font;
}
__asm__(".balign 8\n");
#else
void* FUN_002615d0(void* self) {
    return self;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
u32 Font_GetTxdSlot(CFontData* font) {
    return font->m_nTxdSlot;
}
__asm__(".balign 8\n");
#else
u32 FUN_002615d8(u8* self) {
    return *(u32*)(self + 0x14);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void Font_SetAtlasWidth(CFontData* font, u16 width) {
    font->m_nAtlasWidth = width;
}
__asm__(".balign 8\n");
#else
void FUN_002615e0(u8* self, u16 val) {
    *(u16*)(self + 0x18) = val;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
s16 Font_GetAtlasWidth(CFontData* font) {
    return static_cast<s16>(font->m_nAtlasWidth);
}
__asm__(".balign 8\n");
#else
s16 FUN_002615e8(u8* self) {
    return *(s16*)(self + 0x18);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void Font_SetAtlasHeight(CFontData* font, u16 height) {
    font->m_nAtlasHeight = height;
}
__asm__(".balign 8\n");
#else
void FUN_002615f0(u8* self, u16 val) {
    *(u16*)(self + 0x1A) = val;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
s16 Font_GetAtlasHeight(CFontData* font) {
    return static_cast<s16>(font->m_nAtlasHeight);
}
__asm__(".balign 8\n");
#else
s16 FUN_002615f8(u8* self) {
    return *(s16*)(self + 0x1A);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
s32 Font_RenderGlyph(f32 scale, CFontData* font, CFontGlyph* glyph, s32 x, s32 y, CRGBA* color, CRect* rect) {
    if (glyph != NULL) {
        f32 centeringOffset = 0.0f;
        if (Font_IsProportional(font) == 0) {
            s32 maxWidth = Font_GetMaxGlyphWidth(font);
            f32 scaleX1 = Font_GetScale(font);
            f32 aspect1 = Font_GetAspectScale();
            f32 scaleX2 = Font_GetScale(font);
            f32 aspect2 = Font_GetAspectScale();
            centeringOffset = ((f32)maxWidth * scaleX1 * aspect1
                             - (f32)glyph->m_nWidth * scaleX2 * aspect2) * 0.5f;
        }
        CRect glyphRect;
        f32 scaleX3 = Font_GetScale(font);
        f32 aspect3 = Font_GetAspectScale();
        f32 left = ((f32)x - (f32)glyph->m_nLeft * scaleX3 * aspect3) + centeringOffset;
        f32 scaleX4 = Font_GetScale(font);
        f32 aspect4 = Font_GetAspectScale();
        f32 right = (f32)x + (f32)(glyph->m_nWidth + glyph->m_nRight) * scaleX4 * aspect4 + centeringOffset;
        f32 bottom = (f32)y + (f32)glyph->m_nHeight * Font_GetScale(font);
        Rect_Set(left, (f32)y, right, bottom, &glyphRect);
        bool visible = false;
        if ((glyphRect.left >= rect->left && glyphRect.left <= rect->right &&
             glyphRect.top >= rect->bottom && glyphRect.top <= rect->top) ||
            (glyphRect.left >= rect->left && glyphRect.left <= rect->right &&
             glyphRect.bottom >= rect->bottom && glyphRect.bottom <= rect->top) ||
            (glyphRect.right >= rect->left && glyphRect.right <= rect->right &&
             glyphRect.top >= rect->bottom && glyphRect.top <= rect->top) ||
            (glyphRect.right >= rect->left && glyphRect.right <= rect->right &&
             glyphRect.bottom >= rect->bottom && glyphRect.bottom <= rect->top)) {
            visible = true;
        }
        if (visible) {
            Font_DrawGlyph(scale, font, glyph, &glyphRect, color);
        }
        s32 advance;
        if (Font_IsProportional(font) == 0) {
            advance = Font_GetMaxGlyphWidth(font);
        } else {
            advance = glyph->m_nWidth;
        }
        f32 scaleX5 = Font_GetScale(font);
        f32 aspect5 = Font_GetAspectScale();
        x = (s32)((f32)x - FloorF(-((f32)advance * scaleX5 * aspect5)));
    }
    return x;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00261600);
#endif

#ifdef NON_MATCHING
s32 Font_RenderChar(CFontData* font, u16 ch, s32 x, s32 y, CRGBA* color, CRect* rect) {
    if (Font_GetFontData(font) != NULL) {
        CFontGlyph* glyph = Font_FindLetterGlyph(font, ch);
        x = Font_RenderGlyph(1.0f, font, glyph, x, y, color, rect);
    }
    return x;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00261a58);
#endif

#ifdef NON_MATCHING
s32 Font_RenderButtonGlyph(CFontData* font, u16 ch, s32 x, s32 y, CRGBA* color, CRect* rect) {
    if (Font_GetFontData(font) != NULL) {
        s8 character = (s8)ch;
        f32 scale = (character == 'X' || character == 'O' || character == 'T' || character == 'S') ? 1.33f : 1.0f;
        CFontGlyph* glyph = Font_FindButtonGlyph(font, ch);
        x = Font_RenderGlyph(scale, font, glyph, x, y, color, rect);
    }
    return x;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00261af8);
#endif

#ifdef NON_MATCHING
void Font_RenderString(CFontData* font, s16* str, s32 x, s32 y, CRGBA* color, CRect* rect, s32 wrap, s32 noColor) {
    s32 characterCount = 0;
    u32 shadowOffset = Font_GetShadowOffset(font);
    if (Font_IsShadowEnabled(font) != 0) {
        Font_DrawFilledRect(font, rect, shadowOffset, Font_GetShadowColor(font));
    }
    if (Font_IsOutlineEnabled(font) != 0) {
        Font_DrawBorder(font, rect, shadowOffset, Font_GetOutlineColor(font));
    }
    Font_DrawBackgroundRect(font, rect);
    Font_BindTexture(font);
    Font_SetRenderColor(font, color);
    s32 currentX = x;
    if ((Font_GetJustify(font) & 1) != 0) {
        currentX = (s32)rect->left;
    } else if ((Font_GetJustify(font) & 2) != 0) {
        s32 lineWidth = Font_MeasureString(font, str, &characterCount, (s32)rect->left, rect, wrap);
        currentX = (s32)(rect->left + ((rect->right - rect->left) * 0.5f - (f32)(lineWidth / 2)));
    } else if ((Font_GetJustify(font) & 4) != 0) {
        if (Font_GetFontDataFlag(font) == 0) {
            CRect adjustedRect;
            adjustedRect.left = rect->left;
            adjustedRect.top = rect->top;
            adjustedRect.right = rect->right + 5.0f;
            adjustedRect.bottom = rect->bottom;
            Font_DrawBackgroundRect(font, &adjustedRect);
        }
        s32 lineWidth = Font_MeasureString(font, str, &characterCount, (s32)rect->left, rect, wrap);
        currentX = (s32)(rect->right - (f32)lineWidth);
    }
    s32 numLines = Font_CountLines(font, str, currentX, rect, wrap);
    if ((Font_GetJustify(font) & 8) != 0) {
        y = (s32)rect->bottom;
    } else if ((Font_GetJustify(font) & 0x10) != 0) {
        s32 lineHeight = Font_GetLineHeight(font);
        f32 scaleX = Font_GetScale(font);
        f32 lineStep = FloorF(-((f32)lineHeight * scaleX));
        y = (s32)(rect->bottom + ((rect->top - rect->bottom) * 0.5f
                                   - (f32)numLines * (-lineStep) * 0.5f));
    } else if ((Font_GetJustify(font) & 0x20) != 0) {
        s32 lineHeight = Font_GetLineHeight(font);
        f32 scaleX = Font_GetScale(font);
        f32 lineStep = FloorF(-((f32)lineHeight * scaleX));
        y = (s32)(rect->top - (f32)numLines * (-lineStep));
    }
    while (*str != 0) {
        s16 tag = FUN_00262370(font, str);
        s8 previousChar = 0;
        if (tag == 0) {
            currentX = Font_RenderChar(font, *str, currentX, y, Font_GetRenderColor(font), rect);
            previousChar = (s8)*str;
            str++;
        } else {
            str += 3;
            switch (tag) {
            case 'Y': case 'b': case 'g': case 'h': case 'l':
            case 'p': case 'r': case 't': case 'w': case 'y':
                if (noColor == 0) {
                    Font_ApplyColorTag(font, tag);
                }
                break;
            case 'n': {
                if ((Font_GetJustify(font) & 1) != 0) {
                    currentX = (s32)rect->left;
                } else if ((Font_GetJustify(font) & 2) != 0) {
                    s32 lineWidth = Font_MeasureString(font, str, &characterCount, (s32)rect->left, rect, wrap);
                    currentX = (s32)(rect->left + ((rect->right - rect->left) * 0.5f - (f32)(lineWidth / 2)));
                } else if ((Font_GetJustify(font) & 4) != 0) {
                    s32 lineWidth = Font_MeasureString(font, str, &characterCount, (s32)rect->left, rect, wrap);
                    currentX = (s32)(rect->right - (f32)lineWidth);
                } else {
                    currentX = x;
                }
                s32 lineHeight = Font_GetLineHeight(font);
                f32 scaleX = Font_GetScale(font);
                y = (s32)((f32)y - FloorF(-((f32)lineHeight * scaleX)));
                break;
            }
            default:
                if (Font_FindButtonGlyph(font, static_cast<u16>(tag)) != NULL) {
                    CRGBA* textColor = Font_GetRenderColor(font);
                    CRGBA whiteColor;
                    RGBA_Make(&whiteColor, 0xFF, 0xFF, 0xFF, textColor->a);
                    currentX = Font_RenderButtonGlyph(font, static_cast<u16>(tag), currentX, y,
                                                      &whiteColor, rect);
                }
                break;
            }
        }
        if (wrap != 0 && previousChar == ' ') {
            s32 wordWidth = Font_GetStringWidth(font, str, NULL);
            if ((f32)(currentX + wordWidth) > rect->right) {
                if ((Font_GetJustify(font) & 1) != 0) {
                    currentX = (s32)rect->left;
                } else if ((Font_GetJustify(font) & 2) != 0) {
                    s32 lineWidth = Font_MeasureString(font, str, &characterCount, (s32)rect->left, rect, wrap);
                    currentX = (s32)(rect->left + ((rect->right - rect->left) * 0.5f - (f32)(lineWidth / 2)));
                } else if ((Font_GetJustify(font) & 4) != 0) {
                    s32 lineWidth = Font_MeasureString(font, str, &characterCount, (s32)rect->left, rect, wrap);
                    currentX = (s32)(rect->right - (f32)lineWidth);
                } else {
                    currentX = x;
                }
                s32 lineHeight = Font_GetLineHeight(font);
                f32 scaleX = Font_GetScale(font);
                y = (s32)((f32)y - FloorF(-((f32)lineHeight * scaleX)));
            }
        }
    }
    Font_EndDraw(font);
    Font_EndBatch(font);
    Font_ResetScissorRect(font);
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00261be8);
#endif

#ifdef NON_MATCHING
s16 FUN_00262370(void* font, s16* str) {
    if (str[0] == '~' && str[2] == '~') {
        return str[1];
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00262370);
#endif

#ifdef NON_MATCHING
void Font_ApplyColorTag(CFontData* font, s32 tag) {
    u8 red;
    u8 green;
    u8 blue;
    volatile u8 alpha;
    CRGBA color;
    switch (tag) {
    case 'Y':
    case 'y':
        alpha = Font_GetRenderColor(font)->a;
        red = 0xED; green = 0x82; blue = 0xB4;
        break;
    case 'b':
        alpha = Font_GetRenderColor(font)->a;
        red = 0x4D; green = 0x9B; blue = 0xD2;
        break;
    case 'g':
        alpha = Font_GetRenderColor(font)->a;
        red = 0x4B; green = 0x97; blue = 0x4B;
        break;
    case 'h':
        alpha = Font_GetRenderColor(font)->a;
        red = 0x1E; green = 0xFF; blue = 0xFF;
        break;
    case 'l':
        alpha = Font_GetRenderColor(font)->a;
        red = 0; green = 0; blue = 0;
        break;
    case 'p':
        alpha = Font_GetRenderColor(font)->a;
        red = 0x97; green = 0x52; blue = 0xC5;
        break;
    case 'r':
        if (D_00487480 != 0) {
            alpha = Font_GetRenderColor(font)->a;
            red = 0xED; green = 0x82; blue = 0xB4;
        } else {
            alpha = Font_GetRenderColor(font)->a;
            red = 0xAE; green = 0; blue = 0;
        }
        break;
    case 't':
        alpha = Font_GetRenderColor(font)->a;
        RGBA_Make(&color, 0x1E, 0xFF, 0xFF, alpha);
        Font_SetRenderColor(font, &color);
        return;
    case 'w':
        alpha = Font_GetRenderColor(font)->a;
        red = 0xFF; green = 0xFF; blue = 0xFF;
        break;
    default:
        return;
    }
    RGBA_Make(&color, red, green, blue, alpha);
    Font_SetRenderColor(font, &color);
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00262398);
#endif

struct CRGBA_s {
    u8 r, g, b, a;
};

#ifdef NON_MATCHING
void Font_SetRenderColor(CFontData* font, CRGBA* color) {
    font->m_color = *color;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00262550);
#endif

#ifdef NON_MATCHING
CRGBA* Font_GetRenderColor(CFontData* font) {
    return &font->m_color;
}
#else
u8* FUN_00262568(u8* font) {
    return font + 0x1C;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void Font_SetScale(f32 scale, CFontData* font) {
    font->m_fScale = scale;
}
#else
void FUN_00262570(f32 scale, u8* font) {
    *(f32*)(font + 0x20) = scale;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
f32 Font_GetScale(CFontData* font) {
    return font->m_fScale;
}
#else
f32 FUN_00262578(u8* font) {
    return *(f32*)(font + 0x20);
}
__asm__(".balign 8\n");
#endif

f32 FUN_00262580(void) {
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    return MenuPrefs_GetWidescreen(gpMenuPrefs) == 0 ? 1.0f : 0.75f;
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
void Font_SetProportional(CFontData* font, u32 val) {
    font->m_nProportional = val;
}
#else
void FUN_002625d0(u8* font, u32 val) {
    *(u32*)(font + 0x24) = val;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
u32 Font_IsProportional(CFontData* font) {
    return font->m_nProportional;
}
#else
u32 FUN_002625d8(u8* font) {
    return *(u32*)(font + 0x24);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void Font_SetJustifyFlags(CFontData* font, u32 val) {
    font->m_nJustify = val;
}
#else
void FUN_002625e0(u8* font, u32 val) {
    *(u32*)(font + 0x28) = val;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
u32 Font_GetJustify(CFontData* font) {
    return font->m_nJustify;
}
#else
u32 FUN_002625e8(u8* font) {
    return *(u32*)(font + 0x28);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
s32 Font_GetStringWidth(CFontData* font, s16* str, s32* outChars) {
    s32 width = 0;
    if (outChars != NULL) {
        *outChars = 0;
    }
    while (*str != 0 && *str != ' ') {
        s16 tag = FUN_00262370(font, str);
        if (tag == 0) {
            CFontGlyph* glyph = Font_FindLetterGlyph(font, *str);
            if (glyph != NULL) {
                s32 advance = Font_IsProportional(font) == 0 ? Font_GetMaxGlyphWidth(font) : glyph->m_nWidth;
                f32 scale = Font_GetScale(font);
                f32 aspect = Font_GetAspectScale();
                width = (s32)((f32)width - FloorF(-((f32)advance * scale * aspect)));
            }
            str++;
            if (outChars != NULL) {
                (*outChars)++;
            }
        } else {
            switch (tag) {
            case 'Y': case 'b': case 'g': case 'h': case 'l':
            case 'p': case 'r': case 't': case 'w': case 'y':
                break;
            case 'n':
                if (outChars != NULL) {
                    *outChars += 3;
                }
                return width == 0 ? 1 : width;
            default: {
                CFontGlyph* glyph = Font_FindButtonGlyph(font, tag);
                if (glyph != NULL) {
                    s32 advance = Font_IsProportional(font) == 0 ? Font_GetMaxGlyphWidth(font) : glyph->m_nWidth;
                    f32 scale = Font_GetScale(font);
                    f32 aspect = Font_GetAspectScale();
                    width = (s32)((f32)width - FloorF(-((f32)advance * scale * aspect)));
                }
                break;
            }
            }
            str += 3;
            if (outChars != NULL) {
                *outChars += 3;
            }
        }
    }
    return width;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_002625f0);
#endif

INCLUDE_ASM("asm/nonmatchings/thescripts2", func_00262810);

#ifdef NON_MATCHING
s32 Font_MeasureString(CFontData* font, s16* str, s32* outChars, s32 x, CRect* rect, s32 wrap) {
    s32 width = 0;
    s32 wordChars = 0;
    if (outChars != NULL) {
        *outChars = 0;
    }
    while (*str != 0) {
        s32 wordWidth = Font_GetStringWidth(font, str, &wordChars);
        if (wordChars > 0) {
            if ((f32)(x + width + wordWidth) > rect->right && wrap != 0) {
                if (width != 0) {
                    str--;
                    break;
                }
                width = wordWidth;
                if (outChars != NULL) {
                    *outChars += wordChars;
                }
                str--;
                break;
            }
            str += wordChars;
            if (outChars != NULL) {
                *outChars += wordChars;
            }
            width += wordWidth;
            if (FUN_00262370(font, str - 3) == 'n') {
                str--;
                break;
            }
        } else if (*str == ' ') {
            CFontGlyph* glyph = Font_FindLetterGlyph(font, *str);
            if (glyph != NULL) {
                s32 advance = Font_IsProportional(font) == 0 ? Font_GetMaxGlyphWidth(font) : glyph->m_nWidth;
                f32 scale = Font_GetScale(font);
                f32 aspect = Font_GetAspectScale();
                width = (s32)((f32)width - FloorF(-((f32)advance * scale * aspect)));
            }
            str++;
            if (outChars != NULL) {
                (*outChars)++;
            }
        }
    }
    if (*str == 0) {
        str--;
    }
    while (*str == ' ') {
        CFontGlyph* glyph = Font_FindLetterGlyph(font, *str);
        if (glyph != NULL) {
            s32 advance = Font_IsProportional(font) == 0 ? Font_GetMaxGlyphWidth(font) : glyph->m_nWidth;
            f32 scale = Font_GetScale(font);
            f32 aspect = Font_GetAspectScale();
            width = (s32)((f32)width + FloorF(-((f32)advance * scale * aspect)));
        }
        str--;
    }
    return width;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00262818);
#endif

#ifdef NON_MATCHING
s32 Font_CountLines(CFontData* font, s16* str, s32 x, CRect* rect, s32 wrap) {
    s32 lines = 0;
    s32 lineChars = 0;
    s32 dummy = 0;
    s32 curX = x;
    while (*str != 0 && Font_MeasureString(font, str, &lineChars, curX, rect, wrap) >= 1) {
        lines++;
        str += lineChars;
        if ((Font_GetJustify(font) & 1) != 0) {
            curX = (s32)rect->left;
        } else if ((Font_GetJustify(font) & 2) != 0) {
            s32 lineWidth = Font_MeasureString(font, str, &dummy, (s32)rect->left, rect, wrap);
            curX = (s32)(rect->left + ((rect->right - rect->left) * 0.5f - (f32)(lineWidth / 2)));
        } else if ((Font_GetJustify(font) & 4) != 0) {
            s32 lineWidth = Font_MeasureString(font, str, &dummy, (s32)rect->left, rect, wrap);
            curX = (s32)(rect->right - (f32)lineWidth);
        } else {
            curX = x;
        }
    }
    return lines;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00262ac0);
#endif

INCLUDE_ASM("asm/nonmatchings/thescripts2", func_00262C64);

#ifdef NON_MATCHING
char* Font_GetName(CFontData* font) {
    return font->m_szName;
}
#else
u8* FUN_00262c70(u8* font) {
    return font + 0x2C;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void Font_SetOutline(CFontData* font, u32 enabled, CRGBA* color) {
    font->m_nOutlineEnabled = enabled;
    font->m_outlineColor = *color;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00262c78);
#endif

#ifdef NON_MATCHING
u32 Font_IsOutlineEnabled(CFontData* font) {
    return font->m_nOutlineEnabled;
}
__asm__(".balign 8\n");
#else
u32 FUN_00262c98(u8* font) {
    return *(u32*)(font + 0x3C);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
CRGBA* Font_GetOutlineColor(CFontData* font) {
    return &font->m_outlineColor;
}
__asm__(".balign 8\n");
#else
u8* FUN_00262ca0(u8* font) {
    return font + 0x40;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void Font_SetShadow(CFontData* font, u32 enabled, CRGBA* color) {
    font->m_nShadowEnabled = enabled;
    font->m_shadowColor = *color;
}
#else
INCLUDE_ASM("asm/nonmatchings/thescripts2", FUN_00262ca8);
#endif

#ifdef NON_MATCHING
u32 Font_IsShadowEnabled(CFontData* font) {
    return font->m_nShadowEnabled;
}
#else
u32 FUN_00262cc8(u8* font) {
    return *(u32*)(font + 0x44);
}
#endif

#ifdef NON_MATCHING
CRGBA* Font_GetShadowColor(CFontData* font) {
    return &font->m_shadowColor;
}
#else
u8* FUN_00262cd0(u8* font) {
    return font + 0x48;
}
#endif

#ifdef NON_MATCHING
void Font_SetShadowOffset(CFontData* font, u32 val) {
    font->m_nShadowOffset = val;
}
#else
void FUN_00262cd8(u8* font, u32 val) {
    *(u32*)(font + 0x4C) = val;
}
#endif

#ifdef NON_MATCHING
u32 Font_GetShadowOffset(CFontData* font) {
    return font->m_nShadowOffset;
}
#else
u32 FUN_00262ce0(u8* font) {
    return *(u32*)(font + 0x4C);
}
#endif
