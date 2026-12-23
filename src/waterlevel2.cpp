#include "common.h"
#include "CVector.h"
#include "CEntity.h"
#include "CRunningScript.h"
#include "CPathFind.h"
#include "CModelInfo.h"
#include "CTimer.h"
#include "CCamera.h"
#include "CCollision.h"
#include "CPool.h"
#include "CPad.h"
#include "CPed.h"
#include "CPlayerInfo.h"
#include "CGarage.h"
#include "CCullZones.h"
#include "CWorld.h"
#include "CAutomobile.h"

#define NUM_RESTART_POINTS 8

struct WaterNode {
    WaterNode* next;
    CEntity** ref;
};

struct AlphaNode {
    void* item;
    f32 dist;
    AlphaNode* next;
    AlphaNode* prev;
};

struct AlphaList {
    u8 pad00[4];        // 0x00..0x03
    s32 count;          // 0x04
    u8 pad08[0x0C];     // 0x08..0x13
    f32 maxDist;        // 0x14
    AlphaNode* head;    // 0x18
};

struct WaterDmaPacket {
    u64 pad00[2];       // 0x00..0x0F
    u64 chain10;        // 0x10
    u64 pad18;          // 0x18
    u64 chain20;        // 0x20
    u64 pad28;          // 0x28
    u64 chain30;        // 0x30
    u64 pad38;          // 0x38
    u64 chain40;        // 0x40
    u64 pad48[7];       // 0x48..0x7F
    u64 chain80;        // 0x80
    u64 pad88[3];       // 0x88..0x9F
    u64 slotA0;         // 0xA0
    u64 slotA8;         // 0xA8
    u64 slotB0;         // 0xB0
    u64 slotB8;         // 0xB8
    u64 slotC0;         // 0xC0
    u64 slotC8;         // 0xC8
    u64 slotD0;         // 0xD0
    u64 slotD8;         // 0xD8
    u64 slotE0;         // 0xE0
    u64 slotE8;         // 0xE8
};

struct EntityListKey {
    CEntity* entity;    // 0x00
    f32 dist;           // 0x04
};

struct WaterAnimNode {
    u8 pad00[4];        // 0x00..0x03
    RwFrame* frame;     // 0x04
    u8 pad08[0x0C];     // 0x08..0x13
    s32 alpha;          // 0x14
};

struct WaterFrameExt {
    u8 pad00[0xAC];     // 0x00..0xAB
    s32 userData;       // 0xAC
};

struct WaterAtomic {
    u8 pad00[0x24];                     // 0x00..0x23
    void (*renderCallback)(void*);      // 0x24
};

struct WaterRenderGroup {
    u8 pad00[2];        // 0x00..0x01
    u8 flags;           // 0x02
    u8 pad03[9];        // 0x03..0x0B
    void** objects;     // 0x0C
    s32 numObjects;     // 0x10
};

struct WaterRenderNode {
    u8 type;            // 0x00
    u8 pad01[3];        // 0x01..0x03
    RwFrame* rwFrame;   // 0x04
    u8 pad08[0x0C];     // 0x08..0x13
    WaterRenderGroup* frame; // 0x14
    WaterAnimNode* anim; // 0x18
    u8 pad1C[0x0C];     // 0x1C..0x27
    s16 modelIndex;     // 0x28
    u16 flags;          // 0x2A
};

struct WaterAlphaKey {
    WaterRenderNode* renderNode; // 0x00
    f32 dist;                    // 0x04
    u8 alpha;                    // 0x08
    u8 pad09[3];                 // 0x09..0x0B
};

struct WaterAlphaNode {
    WaterRenderNode* renderNode; // 0x00
    f32 dist;                    // 0x04
    u8 alpha;                    // 0x08
    u8 pad09[3];                 // 0x09..0x0B
    WaterAlphaNode* next;        // 0x0C
};

struct WaterAlphaListPool {
    u8 pad00[4];                 // 0x00..0x03
    s32 count;                   // 0x04
    u8 pad08[0x10];              // 0x08..0x17
    f32 maxDist;                 // 0x18
    u8 pad1C[4];                 // 0x1C..0x1F
    WaterAlphaNode* head;        // 0x20
};

struct WaterDisplayMode {
    u64 tag00;                   // 0x00
    u64 tag08;                   // 0x08
    u64 tag10;                   // 0x10
    u64 tag18;                   // 0x18
    u64 tag20;                   // 0x20
    u64 tag28;                   // 0x28
    u64 tag30;                   // 0x30
    u64 tag38;                   // 0x38
    s16 field40;                 // 0x40
    s16 field42;                 // 0x42
    s32 field44;                 // 0x44  display buffer index
    s32 field48;                 // 0x48
    s16 xOffset;                 // 0x4C
    s16 field4E;                 // 0x4E
    s16 field50;                 // 0x50
    s16 field52;                 // 0x52
    s16 field54;                 // 0x54
    s16 field56;                 // 0x56
    s16 field58;                 // 0x58
    s16 width;                   // 0x5A
    s16 height;                  // 0x5C
    u16 flags;                   // 0x5E
    s32 field60;                 // 0x60
    s32 field64;                 // 0x64
    s32 field68;                 // 0x68
    s32 field6C;                 // 0x6C
    s32 field70;                 // 0x70
    s32 field74;                 // 0x74
    s32 field78;                 // 0x78
    s32 field7C;                 // 0x7C
};

struct WaterDmaSetup {
    u64 tag00;                   // 0x00
    u64 tag08;                   // 0x08
    u64 data10;                  // 0x10
    u64 cmd18;                   // 0x18
    u64 data20;                  // 0x20
    u64 cmd28;                   // 0x28
    u64 pad30;                   // 0x30
    u64 cmd38;                   // 0x38
    u64 bounds40;                // 0x40
    u64 cmd48;                   // 0x48
    u64 flags50;                 // 0x50
    u64 cmd58;                   // 0x58
    u64 flags60;                 // 0x60
    u64 cmd68;                   // 0x68
    u64 flags70;                 // 0x70
    u64 cmd78;                   // 0x78
    u64 flags80;                 // 0x80
    u64 cmd88;                   // 0x88
    u64 const90;                 // 0x90
    u64 cmd98;                   // 0x98
};

struct WaterDmaTagPacket {
    u64 tag00;                   // 0x00
    u64 pad08;                   // 0x08
    u64 tag10;                   // 0x10
    u64 pad18;                   // 0x18
    u64 tag20;                   // 0x20
    u64 pad28;                   // 0x28
    u64 tag30;                   // 0x30
    u64 pad38;                   // 0x38
    u64 tag40;                   // 0x40
    u64 pad48;                   // 0x48
    u64 tag50;                   // 0x50
    u64 pad58;                   // 0x58
    u64 tag60;                   // 0x60
    u64 pad68;                   // 0x68
    u64 tag70;                   // 0x70
    u64 pad78;                   // 0x78
};

struct WaterVifPacket {
    u64 field00;                 // 0x00
    u32 pad08;                   // 0x08
    s32 field0C;                 // 0x0C
    u32 field10;                 // 0x10
    u32 field14;                 // 0x14
    u32 field18;                 // 0x18
    u32 field1C;                 // 0x1C
    u32 field20;                 // 0x20
    u32 field24;                 // 0x24
    u32 pad28;                   // 0x28
    u32 pad2C;                   // 0x2C
    u32 field30;                 // 0x30
    u32 field34;                 // 0x34
    u32 pad38;                   // 0x38
    u32 pad3C;                   // 0x3C
    f32 field40;                 // 0x40
    s32 field44;                 // 0x44
    u32 pad48;                   // 0x48
    u32 pad4C;                   // 0x4C
    u32 field50;                 // 0x50
    s32 field54;                 // 0x54
    u32 pad58;                   // 0x58
    u32 pad5C;                   // 0x5C
};

struct WaterDisplaySlot {
    void* packet;                // 0x00  DMA/display packet shared with the flip
    u32 chain1Addr;              // 0x04
    u32 chain1Tag;               // 0x08
    u32 chain2Addr;              // 0x0C
    u32 chain2Tag;               // 0x10
    u32 chain3Addr;              // 0x14
    u32 chain3Tag;               // 0x18
    u32 chain4Addr;              // 0x1C
    u32 chain4Tag;               // 0x20
    u32 animVif;                 // 0x24
    u32 animVifCopy;             // 0x28
    u32 animDmaTag;              // 0x2C
    u32 vifData;                 // 0x30
    u32 vifDataCopy;             // 0x34
    u32 dmaTag;                  // 0x38
};

struct WaterSemaParam {
    s32 attr;                    // 0x00
    s32 initCount;               // 0x04
    s32 maxCount;                // 0x08
};

struct WaterRenderMesh {
    u8 pad00[4];                 // 0x00
    s32 m_size;                  // 0x04
};

struct WaterRenderMeshSet {
    WaterRenderMesh* mesh[3];    // 0x00..0x0B
    s32 m_totalSize;             // 0x0C
};

extern "C" {
    extern u8* gWaterLevel2_00488E88 __asm__("D_00488E88");
    extern s32 gWaterLevel2_00488E8C __asm__("D_00488E8C");
    extern u32 gWaterLevel2_00488E10[30] __asm__("D_00488E10");
    extern s32 gWaterLevel2_00488E90 __asm__("D_00488E90");
    extern s32 gWaterLevel2_00488E94 __asm__("D_00488E94");
    extern s32 gWaterLevel2_00488E98 __asm__("D_00488E98");
    extern s32 gWaterLevel2_00488E9C __asm__("D_00488E9C");
    extern s32 gWaterLevel2_00488EA0 __asm__("D_00488EA0");
    extern void* TheZones __asm__("D_00488C60");
    extern u8 gWaterLevel2_006F41C0[] __asm__("D_006F41C0");
    extern WaterSemaParam gWaterLevel2_006F4180 __asm__("D_006F4180");
    extern s32 gWaterLevel2_006F4240 __asm__("D_006F4240");
    extern u64 gWaterLevel2_004CD5E0 __asm__("D_004CD5E0");
    extern void* gWaterLevel2_00488E08 __asm__("D_00488E08");
    extern f32* gWaterLevel2_00488E0C __asm__("D_00488E0C");
    extern void** ms_modelInfoPtrs __asm__("D_00486518");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern f32 WetRoads __asm__("D_004CD13C");
    extern f32* gWaterLevel2_004CD594 __asm__("D_004CD594");
    extern WaterNode* gWaterLevel2_004CD5B8 __asm__("D_004CD5B8");
    extern f32 gWaterLevel2_004CD5CC __asm__("D_004CD5CC");
    extern u16 gWaterLevel2_004CD5EC __asm__("D_004CD5EC");
    extern u16 gWaterLevel2_004CD5EE __asm__("D_004CD5EE");
    extern f32 gWaterLevel2_004CD5E8 __asm__("D_004CD5E8");
    extern u8 gWaterLevel2_004CD5F0 __asm__("D_004CD5F0");
    extern u8 gWaterLevel2_004CD3B8 __asm__("D_004CD3B8");
    extern u8 gWaterLevel2_004CD3B9 __asm__("D_004CD3B9");
    extern u8 gWaterLevel2_004CD3BB __asm__("D_004CD3BB");
    extern u8 gWaterLevel2_004CD3BC __asm__("D_004CD3BC");
    extern f32 gWaterLevel2_004CD5BC __asm__("D_004CD5BC");
    extern f32 gWaterLevel2_004CD5C0 __asm__("D_004CD5C0");
    extern f32 gWaterLevel2_004CD5C4 __asm__("D_004CD5C4");
    extern f32 gWaterLevel2_004CD5C8 __asm__("D_004CD5C8");
    extern f32 gWaterLevel2_004CD5D0 __asm__("D_004CD5D0");
    extern f32 gWaterLevel2_004CD5D4 __asm__("D_004CD5D4");
    extern f32 gWaterLevel2_004CD5D8 __asm__("D_004CD5D8");
    extern u8 gWaterLevel2_002AC920[] __asm__("D_002AC920");
    extern u8 gWaterLevel2_002ACD68[] __asm__("D_002ACD68");
    extern u8 gWaterLevel2_002AD570[] __asm__("D_002AD570");
    extern u8 WaterLevel2Fn_002AC130[] __asm__("func_002AC130");
    extern f32 ScriptParams[] __asm__("D_0050DEF8");
    extern AlphaList gWaterLevel2_006F4030 __asm__("D_006F4030");
    extern s32 gWaterLevel2_006F4070 __asm__("D_006F4070");
    extern u8 gWaterLevel2_006F4078[] __asm__("D_006F4078");
    extern s32 gWaterLevel2_006F40C8 __asm__("D_006F40C8");
    extern u8 gWaterLevel2_006F40D0[] __asm__("D_006F40D0");
    extern s32 gWaterLevel2_006F4110 __asm__("D_006F4110");
    extern u8 gWaterLevel2_006F4118[] __asm__("D_006F4118");
    extern s32 gWaterLevel2_006F4158 __asm__("D_006F4158");
    extern f32 gWaterLevel2_006F415C __asm__("D_006F415C");
    extern f32 gWaterLevel2_006F4160 __asm__("D_006F4160");
    extern void (*gWaterLevel2_006F4248[8])(s32);
    extern volatile s32 gWaterLevel2_006F4268 __asm__("D_006F4268");
    extern CVector4 gWaterLevel2_006F42D0[] __asm__("D_006F42D0");
    extern CVector4 gWaterLevel2_006F4350[] __asm__("D_006F4350");
    extern f32 gWaterLevel2_006F43D0[] __asm__("D_006F43D0");
    extern s32 gWaterLevel2_007490B0[8] __asm__("D_007490B0");
    extern f32 gWaterLevel2_007490D0[] __asm__("D_007490D0");
    extern f32 gWaterLevel2_007490F0[] __asm__("D_007490F0");
    extern WaterNode gWaterLevel2_007477B0[] __asm__("D_007477B0");
    extern f32 CDraw_ms_fAspectRatio __asm__("D_00487488");
    extern f32 gWaterLevel2_00488EB8 __asm__("D_00488EB8");
    extern f32 gWaterLevel2_00488EBC __asm__("D_00488EBC");
    extern f32 gWaterLevel2_00488EC0 __asm__("D_00488EC0");
    extern f32 gWaterLevel2_00488EC4 __asm__("D_00488EC4");
    extern void* gpMenuPrefs __asm__("D_0048F3D0");
    extern CEntity* CWorld_pIgnoreEntity __asm__("D_004CD184");
    extern void* Scene_camera __asm__("D_0051E490");
    extern CColPoint gTempColPoint __asm__("D_004E52B0");

    CMatrix* RwFrameGetLTM(void*) __asm__("FUN_001b50b0");
    RwFrame* WaterLevel2Fn_0018f440(void*) __asm__("FUN_0018f440");
    void WaterLevel2Fn_00120c40(void*, void*, u32) __asm__("FUN_00120c40");
    f32 CWorld_FindGroundZForCoord(f32, f32) __asm__("FUN_00196778");
    void RwRenderStateSet(s32, s32) __asm__("FUN_00175198");
    void* AllocMemory(s32) __asm__("FUN_002bd148");
    void* WaterLevel2Fn_001ec3a8(void*, void*, void*, u32, s32) __asm__("FUN_001ec3a8");
    void* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
    void* WaterLevel2Fn_0024a430(void) __asm__("FUN_0024a430");
    void CRunningScript_CollectParameters(CRunningScript*, u32*, s16, void*) __asm__("FUN_00254b90");
    void CRunningScript_StoreParameters(CRunningScript*, u32*, s16) __asm__("FUN_00254f70");
    s32 FindNodeClosestToCoors(f32, CPathFind*, CVector*, s32, s32, s32, s32, s32, s32) __asm__("FUN_00268880");
    s32 WaterLevel2Fn_00268cf0(f32, CPathFind*, CVector*, s32, s32, s32, s32, s32) __asm__("FUN_00268cf0");
    s32 WaterLevel2Fn_00269978(f32, f32, CPathFind*, CVector*, s32, u32*, u32*, f32*, s32, s32, s32) __asm__("FUN_00269978");
    f32 WaterLevel2Fn_0026a0d8(CPathFind*, s32) __asm__("FUN_0026a0d8");
    void WaterLevel2Fn_0026b200(CVector*, CPathFind*, s32) __asm__("FUN_0026b200");
    void WaterLevel2Fn_002f4758(s32, s32) __asm__("FUN_002f4758");
    s32 WaterLevel2Fn_002f46f8(s32, void*, s32, s32) __asm__("FUN_002f46f8");
    s32 CreateSema(void*);
    void WaterLevel2Fn_002722c8(u32 addr, s32 tag) __asm__("FUN_002722c8");
    void WaterLevel2Fn_002721f8(void) __asm__("FUN_002721f8");
    void WaterLevel2Fn_00317900(void) __asm__("FUN_00317900");
    void WaterLevel2Fn_00447548(void) __asm__("FUN_00447548");
    s32 CTheZones_GetLevelFromPosition(void*, const void*) __asm__("FUN_00367880");
    void WaterLevel2Fn_0026a388(f32, f32, f32, f32, f32, f32, CPathFind*, u32) __asm__("FUN_0026a388");
    void WaterLevel2Fn_0026a530(f32, f32, f32, f32, f32, f32, CPathFind*, u32) __asm__("FUN_0026a530");
    void WaterLevel2Fn_0026a6e0(f32, f32, f32, f32, f32, f32, f32, CPathFind*, u8, u8) __asm__("FUN_0026a6e0");
    void WaterLevel2Fn_0026ac98(f32, f32, f32, f32, f32, f32, CPathFind*) __asm__("FUN_0026ac98");
    void WaterLevel2Fn_0035d610(CEntity*, s32) __asm__("FUN_0035d610");
    void WaterLevel_PruneEntityReferences(void) __asm__("FUN_0036d698");
    void WaterLevel_InitialiseRenderLists(void) __asm__("FUN_0036d838");
    void* WaterLevel_GetRenderNodeModelInfo(WaterRenderNode*) __asm__("FUN_0036da30");
    void WaterLevel_UpdateNodeCameraDistance(WaterRenderNode*) __asm__("FUN_0036daa8");
    WaterRenderNode* WaterLevel_UpdateNodeLod(WaterRenderNode*) __asm__("FUN_0036db80");
    void WaterLevel_SetNodeAlpha(WaterRenderNode*, s32) __asm__("FUN_0036dbf8");
    void WaterLevel_SetNodeAlpha(WaterRenderNode*, s32) __asm__("FUN_0036dbf8");
    WaterRenderNode* WaterLevel_ProcessNodeVisibilityNear(WaterRenderNode*) __asm__("FUN_0036de58");
    WaterRenderNode* WaterLevel_ProcessNodeVisibilityFront(WaterRenderNode*) __asm__("FUN_0036e100");
    WaterRenderNode* WaterLevel_ProcessNodeVisibilitySide(WaterRenderNode*) __asm__("FUN_0036e1f8");
    WaterRenderNode* WaterLevel_ProcessNodeVisibilityFar(WaterRenderNode*) __asm__("FUN_0036e2e8");
    WaterRenderNode* WaterLevel_ProcessNodeAlpha(WaterRenderNode*) __asm__("FUN_0036eb70");
    void WaterLevel2Fn_0036DC78(WaterRenderNode*) __asm__("func_0036DC78");
    void WaterLevel2Fn_0036DF88(WaterRenderNode*) __asm__("func_0036DF88");
    void WaterLevel2Fn_0036E418(WaterRenderNode*) __asm__("func_0036E418");
    void WaterLevel2Fn_0036E580(WaterRenderNode*) __asm__("func_0036E580");
    void WaterLevel2Fn_0036E5C8(WaterRenderNode*) __asm__("func_0036E5C8");
    void WaterLevel2Fn_0036E6C8(WaterRenderNode*) __asm__("func_0036E6C8");
    void WaterLevel2Fn_0036E7B8(WaterRenderNode*) __asm__("func_0036E7B8");
    void WaterLevel2Fn_0036E8F0(WaterRenderNode*) __asm__("func_0036E8F0");
    void WaterLevel2Fn_0036EA40(WaterRenderNode*) __asm__("func_0036EA40");
    void WaterLevel2Fn_0036EA90(WaterRenderNode*) __asm__("func_0036EA90");
    void WaterLevel2Fn_0036EAD8(WaterRenderNode*) __asm__("func_0036EAD8");
    void WaterLevel2Fn_0036EB28(WaterRenderNode*) __asm__("func_0036EB28");
    s32 WaterLevel_GetAnimNodeAlpha(u8*) __asm__("FUN_0036ed68");
    f32 NormaliseAngle(f32) __asm__("FUN_00369178");
    f32 WaterLevel_GetFrameDistanceSqr(void*) __asm__("FUN_0036f0c0");
    f32 WaterLevel_GetNodeViewDistance(CMatrix*, CMatrix*, u32) __asm__("FUN_0036dcc8");
    void WaterLevel_SetRenderCallback(WaterAtomic*, void (*)(void*)) __asm__("FUN_0036ebd8");
    void WaterLevel_SetupCamera(void*) __asm__("FUN_0036ebf8");
    s32 WaterLevel_IsNodeInRenderList(f32, WaterRenderNode*, s32) __asm__("FUN_0036edf0");
    s32 WaterLevel_IsEntityInRenderList(f32, CEntity*) __asm__("FUN_0036ee70");
    void WaterLevel_RenderNodeList(void) __asm__("FUN_0036eed0");
    void WaterLevel_RenderAlphaList(void) __asm__("FUN_0036ef38");
    void WaterLevel_RenderAlphaEntities(AlphaList*) __asm__("FUN_0036efa8");
    void WaterLevel2Fn_00447670(s32, s16, s16, s16) __asm__("FUN_00447670");
    void WaterLevel_ClearListCounts(s32, s32) __asm__("FUN_0036f188");
    void WaterLevel_BuildDisplayTags(WaterDisplayMode*) __asm__("FUN_0036f1e0");
    void WaterLevel_InitDisplayTags(WaterDisplayMode*) __asm__("FUN_0036f598");
    void WaterLevel_InitDmaPacket(WaterDmaPacket*) __asm__("FUN_0036f688");
    void WaterLevel_InitVifPacket(WaterDisplayMode*) __asm__("FUN_0036f900");
    void WaterLevel_UpdateVifPacket(WaterDisplayMode*, s32) __asm__("FUN_0036fba0");
    void WaterLevel_SetDisplayMode(s32, s32) __asm__("FUN_00370058");
    void WaterLevel_InitialiseDisplay(s16, s16, u16, s16, s16, u16, u16) __asm__("FUN_00370160");
    s32 GetVBlankCount(void) __asm__("FUN_003703a8");
    void WaitVBlank(void) __asm__("FUN_003703b8");
    void RegisterVBlankCallback(void (*)(s32), s32) __asm__("FUN_003703f0");
    void WaterLevel_InitialiseDisplaySystem(s32, s32, s16, s16, s16, s16, s16, s16, s16) __asm__("FUN_00370480");
    s32 WaterLevel_ShutdownDisplaySystem(void) __asm__("FUN_00370668");
    void WaterLevel_FlipDisplay(void) __asm__("FUN_003706c8");
    s16 WaterLevel_GetCurrentDisplayXOffset(void) __asm__("FUN_00370b18");
    u32 WaterLevel_GetNextDisplayBufferBase(void) __asm__("FUN_00370b38");
    s32 WaterLevel_GetDisplayVertexCount(void) __asm__("FUN_00370bb0");
    void CRestart_Initialise(void) __asm__("FUN_00370db0");
    void CRestart_AddHospitalRestartPoint(const CVector4&, f32) __asm__("FUN_00370ef0");
    void CRestart_AddPoliceRestartPoint(const CVector4&, f32) __asm__("FUN_00370f50");
    void CRestart_FindClosestHospitalRestartPoint(const CVectorPad*, CVectorPad*, f32*) __asm__("FUN_00370fb0");
    void CRestart_FindClosestPoliceRestartPoint(const CVectorPad*, CVectorPad*, f32*) __asm__("FUN_00371370");
    WaterRenderMeshSet* Renderer_CreateVuCodePacketSet(
        WaterRenderMeshSet*, void*, void*, void*, void*, void*, void*) __asm__("FUN_00371808");
    void WellBufferMe(f32, f32, f32, f32*, f32*, s32) __asm__("FUN_00371938");
    void CCamera_AvoidTheGeometry(f32, CCamera*, const CVectorPad*, const CVectorPad*,
                                  CVectorPad*) __asm__("FUN_00371a98");
    f32 NormaliseAngle(f32) __asm__("FUN_00369178");
    f32 RwCameraGetNearClipPlane(void*) __asm__("FUN_0018f448");
    void RwCameraSetNearClipPlane(f32, void*) __asm__("FUN_0018f3b0");
    CPed* FindPlayerPed(void) __asm__("FUN_0024a430");
    f32 Cos(f32) __asm__("FUN_0044a0e0");
    f32 Sin(f32) __asm__("FUN_0044a2d0");
    f32 Tan(f32) __asm__("FUN_0044a3c0");
    f32 CamATan2(f32, f32) __asm__("FUN_0044a648");
    f32 Pow(f32, f32) __asm__("FUN_0044aa28");
    s32 MenuPrefs_GetWidescreen(void*) __asm__("FUN_002af658");
    void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
    s32 CWorld_ProcessLineOfSight(const CVectorPad*, const CVectorPad*, CColPoint*, CEntity**,
                                  s32, s32, s32, s32, s32, s32, s32, s32, s32)
        __asm__("FUN_001908c0");
    s32 CWorld_TestSphereAgainstWorld(f32, const CVectorPad*, void*,
                                      s32, s32, s32, s32, s32, s32)
        __asm__("FUN_00197908");
    void WaterLevel2Fn_00371780(s32, s32) __asm__("FUN_00371780");
    void WaterLevel2Fn_0039e160(void*, void*, s32) __asm__("FUN_0039e160");
    void AtomicDefaultRenderCallBack(void*) __asm__("FUN_0039ec18");
    WaterRenderNode* WaterLevel2Fn_003a52f8(f32, void*) __asm__("FUN_003a52f8");
    void WaterLevel2Fn_0036DB70(void*, s32) __asm__("func_0036DB70");
    void WaterLevel2Fn_0036EDE0(void*, u8*) __asm__("func_0036EDE0");
    void* WaterLevel2Fn_0036EF28(void*, s32) __asm__("func_0036EF28");
    f32 RwCameraGetNearClipPlane(void*) __asm__("FUN_0018f448");
    void RwCameraSetNearClipPlane(f32, void*) __asm__("FUN_0018f3b0");
    s32 CWorld_ProcessLineOfSight(const CVectorPad*, const CVectorPad*, CColPoint*, CEntity**,
                     s32, s32, s32, s32, s32, s32, s32, s32, s32);
    s32 CWorld_TestSphereAgainstWorld(f32, const CVectorPad*, void*, s32, s32, s32, s32, s32, s32) __asm__("FUN_00197908");
    s32 MenuPrefs_GetWidescreen(void*) __asm__("FUN_002af658");
    void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
    f32 Tan(f32) __asm__("FUN_0044a3c0");
    f32 CamATan2(f32, f32) __asm__("FUN_0044a648");
    f32 Pow(f32, f32) __asm__("FUN_0044aa28");
    void WaterLevel2Fn_0046d4a8(void) __asm__("FUN_0046d4a8");
    void WaterLevel2Fn_0046d4f8(void) __asm__("FUN_0046d4f8");
    void WaterLevel2Fn_0047bf98(void*, s32) __asm__("FUN_0047bf98");
    void WaterLevel2Fn_0047c048(void*, s32) __asm__("FUN_0047c048");
    void* WaterLevel2Fn_0047c2f0(void*, void*) __asm__("FUN_0047c2f0");
    void* WaterLevel2Fn_0047c250(void*, void*) __asm__("FUN_0047c250");
    void WaterLevel2Fn_0047c140(void*) __asm__("FUN_0047c140");
    void WaterLevel2Fn_0047c1f8(void*) __asm__("FUN_0047c1f8");
    void WaterLevel2Fn_00324a18(u32) __asm__("FUN_00324a18");

    extern s16 gWaterLevel2_006F43E0 __asm__("D_006F43E0");
    extern s32 gWaterLevel2_006F43E4 __asm__("D_006F43E4");
    extern s32 gWaterLevel2_006F43E8 __asm__("D_006F43E8");
    extern s32 gWaterLevel2_00488F8C __asm__("D_00488F8C");
    extern s32 gWaterLevel2_00488F70 __asm__("D_00488F70");
    extern s32 gWaterLevel2_00488F84 __asm__("D_00488F84");
    extern f32 gWaterLevel2_00488F88 __asm__("D_00488F88");
    extern s32 gWaterLevel2_00488EB4 __asm__("D_00488EB4");
    extern s32 CGame_currArea __asm__("D_00489F7C");
    extern s32 gWaterLevel2_0048A658 __asm__("D_0048A658");
    extern s32 m_UserPause __asm__("D_004CD2AC");
    extern s32 m_CodePause __asm__("D_004CD11C");
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern f32 gWaterLevel2_004B9288[] __asm__("D_004B9288");
    extern f32 gWaterLevel2_004B92A0[] __asm__("D_004B92A0");
    extern f32 gWaterLevel2_004B92B8[] __asm__("D_004B92B8");
    extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
    extern u8 DMAudio[] __asm__("D_00520D60");

    s32 CWorld_GetIsLineOfSightClear(const CVectorPad* p1, const CVectorPad* p2, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) __asm__("FUN_0018fc88");
    f32 CWorld_FindGroundZFor3DCoord(f32 x, f32 y, f32 z, s32* found) __asm__("FUN_001967f8");
    s32 WaterLevel2Fn_0025d5c8(const CVectorPad* pos) __asm__("FUN_0025d5c8");
    u32 WaterLevel2Fn_0025d6b8(void) __asm__("FUN_0025d6b8");
    s32 WaterLevel2Fn_00286220(CPad* pad) __asm__("FUN_00286220");
    s32 WaterLevel2Fn_00286290(CPad* pad) __asm__("FUN_00286290");
    s32 WaterLevel2Fn_002862d8(CPad* pad) __asm__("FUN_002862d8");
    s32 WaterLevel2Fn_002864a8(CPad* pad) __asm__("FUN_002864a8");
    s32 WaterLevel2Fn_00292b00(CCam* cam) __asm__("FUN_00292b00");
    s32 WaterLevel2Fn_00292cf0(CCam* cam) __asm__("FUN_00292cf0");
    void PlayFrontEndSound(void* audio, s32 sound, s32 arg3) __asm__("FUN_002fa808");
    s32 GetVehicleAppearance(CEntity* veh) __asm__("FUN_003e6938");
    u8 WaterLevel2Fn_001f1698(CPed* ped) __asm__("FUN_001f1698");
    s32 WaterLevel2Fn_0040d3e0(void) __asm__("FUN_0040d3e0");
    s32 WaterLevel2Fn_0040d3f0(void) __asm__("FUN_0040d3f0");
    CCullZone* WaterLevel2Fn_0040d130(void) __asm__("FUN_0040d130");
    s32 WaterLevel2Fn_0040d408(void) __asm__("FUN_0040d408");
    s32 CCullZones_CamNoRain(void) __asm__("FUN_0040d478");
    s32 CCullZones_PlayerNoRain(void) __asm__("FUN_0040d490");
    void WaterLevel2Fn_00376c90(void) __asm__("FUN_00376c90");
    s32 WaterLevel2Fn_00377560(CCamera* cam, s32 inMode, s32* outMode) __asm__("FUN_00377560");
    void WaterLevel2Fn_0037b938(CCamera* cam) __asm__("FUN_0037b938");
    void WaterLevel2Fn_0037bab8(CCamera* cam) __asm__("FUN_0037bab8");
    void WaterLevel2Fn_0037bc38(CCamera* cam) __asm__("FUN_0037bc38");
    void WaterLevel2Fn_0037bdc0(CCamera* cam) __asm__("FUN_0037bdc0");
    void CCamera_Restore(CCamera* cam) __asm__("FUN_0037bf30");
    void WaterLevel2Fn_0037c0e8(CCamera* cam) __asm__("FUN_0037c0e8");
    void WaterLevel2Fn_0037c2c8(CCamera* cam) __asm__("FUN_0037c2c8");
    void WaterLevel2Fn_0037c3a8(CCamera* cam, const CVectorPad* v1, const CVectorPad* v2) __asm__("FUN_0037c3a8");
    void WaterLevel2Fn_0037c800(CCamera* cam) __asm__("FUN_0037c800");
    void WaterLevel2Fn_0037c9c8(CCamera* cam, s16 mode) __asm__("FUN_0037c9c8");
}

enum eAdhesiveGroup {
    ADHESIVE_RUBBER = 0,
    ADHESIVE_HARD,
    ADHESIVE_ROAD,
    ADHESIVE_LOOSE,
    ADHESIVE_SAND,
    ADHESIVE_WET,
};

extern "C" s32 FUN_0036c558(u8 surface);
extern "C" {
    s32 CSurfaceTable_GetAdhesionGroup(u8 surface) __asm__("FUN_0036c558");
    f32 CSurfaceTable_GetWetMultiplier(u8 surface) __asm__("FUN_0036c5b8");
    s32 CSurfaceTable_IsSoftLanding(u8 surface) __asm__("FUN_0036c650");
    s32 CommandSwitchRoadsOn(CRunningScript* script) __asm__("FUN_0036c698");
    s32 CommandSwitchRoadsOff(CRunningScript* script) __asm__("FUN_0036c748");
    s32 CommandSwitchPedRoadsOn(CRunningScript* script) __asm__("FUN_0036c7f8");
    s32 CommandSwitchPedRoadsOff(CRunningScript* script) __asm__("FUN_0036c8a8");
    s32 CommandGetClosestCharNode(CRunningScript* script) __asm__("FUN_0036c958");
    s32 CommandGetClosestCarNode(CRunningScript* script) __asm__("FUN_0036caf0");
    s32 CommandGetClosestCarNodeWithHeading(CRunningScript* script) __asm__("FUN_0036cc98");
    s32 CommandMarkRoadsBetweenLevels(CRunningScript* script) __asm__("FUN_0036cdf0");
    s32 CommandGetClosestStraightRoad(CRunningScript* script) __asm__("FUN_0036ce98");
    s32 CommandGetNthClosestCarNode(CRunningScript* script) __asm__("FUN_0036d008");
    s32 CommandGetNthClosestCharNode(CRunningScript* script) __asm__("FUN_0036d140");
    s32 CommandGetClosestWaterNode(CRunningScript* script) __asm__("FUN_0036d2f0");
}

#ifdef NON_MATCHING
extern "C" f32 CSurfaceTable_GetAdhesiveLimit(const CColPoint* colPoint) __asm__("FUN_0036c4f8");
extern "C" f32 CSurfaceTable_GetAdhesiveLimit(const CColPoint* colPoint) {
    s32 groupA = FUN_0036c558(colPoint->m_nSurfaceTypeA);
    s32 groupB = FUN_0036c558(colPoint->m_nSurfaceTypeB);
    return gWaterLevel2_004CD594[groupB * 6 + groupA];
}
#else
extern "C" {
    f32 CSurfaceTable_GetAdhesiveLimit(u8* param_1) __asm__("FUN_0036c4f8");
    void CReferences_Init(void) __asm__("FUN_0036d428");
    void CEntity_PruneReferences(CEntity* param_1) __asm__("FUN_0036d5e8");
    void WaterLevel2Fn_0036d640(void) __asm__("FUN_0036d640");
    void WaterLevel_SetRenderNodeModelInfo(u8* param_1, void* param_2) __asm__("FUN_0036d9d0");
    void WaterLevel_SetRenderNodeFlags(u8* self, u32 flags) __asm__("FUN_0036da78");
    void WaterLevel_ClearRenderNodeFlags(u8* self, u32 flags) __asm__("FUN_0036da88");
    s16 WaterLevel_GetRenderNodeFlags(u8* self) __asm__("FUN_0036daa0");
    s32 WaterLevel_GetFrameUserData(u8* rwObj) __asm__("FUN_0036ed38");
    void WaterLevel_SetAnimNodeAlpha(u8* rwObj, s32 alpha) __asm__("FUN_0036ed60");
    s32 WaterLevel_GetAnimNodeAlpha(u8* rwObj) __asm__("FUN_0036ed68");
    void WaterLevel_ClearNodeRenderList(void) __asm__("FUN_0036ed70");
    void WaterLevel_ClearAlphaNodeRenderList(void) __asm__("FUN_0036ed90");
    void WaterLevel_ClearEntityRenderLists(void) __asm__("FUN_0036edb0");
    void WaterLevel2Fn_0036f0a0(void) __asm__("FUN_0036f0a0");
    f32 WaterLevel_GetFrameDistanceSqr(void* param_1) __asm__("FUN_0036f0c0");
    f32 WaterLevel_GetPointDistanceSqr(CVector* param_1) __asm__("FUN_0036f130");
    void WaterLevel_ClearListCounts(s32 param_1, s32 param_2) __asm__("FUN_0036f188");
    void WaterLevel_ResetListCounts(void) __asm__("FUN_0036f1c0");
    void WaterLevel_SetDisplayModeState(u32 param) __asm__("FUN_00370af0");
    s16 WaterLevel_GetDisplayXOffset(void) __asm__("FUN_00370b60");
    s16 WaterLevel_GetDisplayWidth(void) __asm__("FUN_00370b70");
    s16 WaterLevel_GetDisplayHeight(void) __asm__("FUN_00370b80");
    s16 WaterLevel_GetDisplayField58(void) __asm__("FUN_00370b90");
    s16 WaterLevel_GetDisplayFlags(void) __asm__("FUN_00370ba0");
    void WaterLevel_SetDisplayParams(s16 param_1, s16 param_2) __asm__("FUN_00370c38");
    void SetWaterColorAndLevel(f32 param_1, f32* param_2) __asm__("FUN_00371730");
    void FlushVuPipeline(void) __asm__("FUN_003717e8");
    void NormaliseAnglePtr(f32* param_1) __asm__("FUN_00371a68");
    bool IsSpecialZoomVehicleModel(u32 param) __asm__("FUN_00372440");
}

extern "C" f32 CSurfaceTable_GetAdhesiveLimit(u8* param_1) {
    s32 a = FUN_0036c558(param_1[0x30]);
    s32 b = FUN_0036c558(param_1[0x32]);
    return gWaterLevel2_004CD594[b * 6 + a];
}
#endif

__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (jump table / branch ordering diff)
s32 CSurfaceTable_GetAdhesionGroup(u8 surface) {
    switch (surface) {
        case SURFACE_PED:
        case SURFACE_RUBBER:
        case SURFACE_WHEELBASE:
            return ADHESIVE_RUBBER;
        case SURFACE_MUD_DRY:
        case SURFACE_CAR:
        case SURFACE_GLASS:
        case SURFACE_TRANSPARENT_CLOTH:
        case SURFACE_GARAGE_DOOR:
        case SURFACE_CAR_PANEL:
        case SURFACE_THICK_METAL_PLATE:
        case SURFACE_SCAFFOLD_POLE:
        case SURFACE_LAMP_POST:
        case SURFACE_FIRE_HYDRANT:
        case SURFACE_GIRDER:
        case SURFACE_METAL_CHAIN_FENCE:
        case SURFACE_PLASTIC:
        case SURFACE_CONTAINER:
        case SURFACE_NEWS_VENDOR:
        case SURFACE_TRANSPARENT_STONE:
        case SURFACE_METAL_GATE:
            return ADHESIVE_HARD;
        case SURFACE_DEFAULT:
        case SURFACE_TARMAC:
        case SURFACE_PAVEMENT:
        case SURFACE_WOOD_CRATES:
        case SURFACE_WOOD_BENCH:
        case SURFACE_WOOD_SOLID:
        case SURFACE_CONCRETE_BEACH:
            return ADHESIVE_ROAD;
        case SURFACE_GRASS:
        case SURFACE_GRAVEL:
        case SURFACE_HEDGE:
        case SURFACE_STEEP_CLIFF:
        case SURFACE_CARDBOARDBOX:
            return ADHESIVE_LOOSE;
        case SURFACE_SAND:
        case SURFACE_SAND_BEACH:
            return ADHESIVE_SAND;
        case SURFACE_WATER:
            return ADHESIVE_WET;
        default:
            return ADHESIVE_ROAD;
    }
}

// Logic-verified against ee-gcc2.95.3 (jump table ordering diff)
f32 CSurfaceTable_GetWetMultiplier(u8 surface) {
    f32 wetRoadsScale;
    switch (surface) {
        case SURFACE_GRASS:
        case SURFACE_CAR:
        case SURFACE_GLASS:
        case SURFACE_GARAGE_DOOR:
        case SURFACE_CAR_PANEL:
        case SURFACE_THICK_METAL_PLATE:
        case SURFACE_SCAFFOLD_POLE:
        case SURFACE_LAMP_POST:
        case SURFACE_FIRE_HYDRANT:
        case SURFACE_GIRDER:
        case SURFACE_METAL_CHAIN_FENCE:
        case SURFACE_PED:
        case SURFACE_RUBBER:
        case SURFACE_PLASTIC:
        case SURFACE_STEEP_CLIFF:
        case SURFACE_CONTAINER:
        case SURFACE_NEWS_VENDOR:
        case SURFACE_WHEELBASE:
        case SURFACE_METAL_GATE:
            wetRoadsScale = 0.3f;
            break;
        case SURFACE_DEFAULT:
        case SURFACE_TARMAC:
        case SURFACE_MUD_DRY:
        case SURFACE_PAVEMENT:
        case SURFACE_TRANSPARENT_CLOTH:
        case SURFACE_WOOD_CRATES:
        case SURFACE_WOOD_BENCH:
        case SURFACE_WOOD_SOLID:
        case SURFACE_HEDGE:
        case SURFACE_CARDBOARDBOX:
        case SURFACE_TRANSPARENT_STONE:
        case SURFACE_CONCRETE_BEACH:
            wetRoadsScale = 0.2f;
            break;
        case SURFACE_SAND:
        case SURFACE_SAND_BEACH:
            return WetRoads * 0.5f + 1.0f;
        default:
            return 1.0f;
    }
    return 1.0f - WetRoads * wetRoadsScale;
}

// Logic-verified against ee-gcc2.95.3 (slti vs sltiu diff)
s32 CSurfaceTable_IsSoftLanding(u8 surface) {
    return surface == SURFACE_SAND || surface == SURFACE_GRASS || surface == SURFACE_SAND_BEACH;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c558);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c5b8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c650);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CommandSwitchRoadsOn(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 6, ScriptParams);

    f32 minX = ScriptParams[0];
    f32 maxX = ScriptParams[3];
    if (maxX < minX) {
        f32 tmp = minX;
        minX = maxX;
        maxX = tmp;
    }

    f32 minY = ScriptParams[1];
    f32 maxY = ScriptParams[4];
    if (maxY < minY) {
        f32 tmp = minY;
        minY = maxY;
        maxY = tmp;
    }

    f32 minZ = ScriptParams[2];
    f32 maxZ = ScriptParams[5];
    if (maxZ < minZ) {
        f32 tmp = minZ;
        minZ = maxZ;
        maxZ = tmp;
    }

    WaterLevel2Fn_0026a388(minX, maxX, minY, maxY, minZ, maxZ, gThePaths, 0);
    return 0;
}

// Logic-verified against SLUS_215.90
s32 CommandSwitchRoadsOff(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 6, ScriptParams);

    f32 minX = ScriptParams[0];
    f32 maxX = ScriptParams[3];
    if (maxX < minX) {
        f32 tmp = minX;
        minX = maxX;
        maxX = tmp;
    }

    f32 minY = ScriptParams[1];
    f32 maxY = ScriptParams[4];
    if (maxY < minY) {
        f32 tmp = minY;
        minY = maxY;
        maxY = tmp;
    }

    f32 minZ = ScriptParams[2];
    f32 maxZ = ScriptParams[5];
    if (maxZ < minZ) {
        f32 tmp = minZ;
        minZ = maxZ;
        maxZ = tmp;
    }

    WaterLevel2Fn_0026a388(minX, maxX, minY, maxY, minZ, maxZ, gThePaths, 1);
    return 0;
}

// Logic-verified against SLUS_215.90
s32 CommandSwitchPedRoadsOn(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 6, ScriptParams);

    f32 minX = ScriptParams[0];
    f32 maxX = ScriptParams[3];
    if (maxX < minX) {
        f32 tmp = minX;
        minX = maxX;
        maxX = tmp;
    }

    f32 minY = ScriptParams[1];
    f32 maxY = ScriptParams[4];
    if (maxY < minY) {
        f32 tmp = minY;
        minY = maxY;
        maxY = tmp;
    }

    f32 minZ = ScriptParams[2];
    f32 maxZ = ScriptParams[5];
    if (maxZ < minZ) {
        f32 tmp = minZ;
        minZ = maxZ;
        maxZ = tmp;
    }

    WaterLevel2Fn_0026a530(minX, maxX, minY, maxY, minZ, maxZ, gThePaths, 0);
    return 0;
}

// Logic-verified against SLUS_215.90
s32 CommandSwitchPedRoadsOff(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 6, ScriptParams);

    f32 x1 = ScriptParams[0];
    f32 x2 = ScriptParams[3];
    if (x2 < x1) {
        f32 tmp = x1;
        x1 = x2;
        x2 = tmp;
    }

    f32 y1 = ScriptParams[1];
    f32 y2 = ScriptParams[4];
    if (y2 < y1) {
        f32 tmp = y1;
        y1 = y2;
        y2 = tmp;
    }

    f32 z1 = ScriptParams[2];
    f32 z2 = ScriptParams[5];
    if (z2 < z1) {
        f32 tmp = z1;
        z1 = z2;
        z2 = tmp;
    }

    WaterLevel2Fn_0026a530(x1, x2, y1, y2, z1, z2, gThePaths, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c698);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c748);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c7f8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c8a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CommandGetClosestCharNode(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);

    f32 x = ScriptParams[0];
    f32 y = ScriptParams[1];
    f32 z = ScriptParams[2];
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }

    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;

    s32 nodeIdx = FindNodeClosestToCoors(800.0f, gThePaths, &pos, 1, 1, 0, 0, 0, 0);
    CPathNode* node = &gThePaths->m_pathNodes[nodeIdx];
    ScriptParams[0] = node->GetX();
    ScriptParams[1] = node->GetY();
    ScriptParams[2] = node->GetZ();
    CRunningScript_StoreParameters(script, &script->m_nIp, 3);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c958);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CommandGetClosestCarNode(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);

    f32 x = ScriptParams[0];
    f32 y = ScriptParams[1];
    f32 z = ScriptParams[2];
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }

    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;

    s32 result = FindNodeClosestToCoors(800.0f, gThePaths, &pos, 0, 1, 1, 0, 0, 0);
    WaterLevel2Fn_0026b200(&pos, gThePaths, result);

    ScriptParams[0] = pos.x;
    ScriptParams[1] = pos.y;
    ScriptParams[2] = pos.z;
    CRunningScript_StoreParameters(script, &script->m_nIp, 3);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036caf0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 WaterLevel2Fn_0036cc28(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 7, (s32*)ScriptParams);
    WaterLevel2Fn_0026a6e0(
        ScriptParams[0], ScriptParams[1], ScriptParams[2],
        ScriptParams[3], ScriptParams[4], ScriptParams[5],
        ScriptParams[6], gThePaths, 0, 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036cc28);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CommandGetClosestCarNodeWithHeading(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);

    f32 x = ScriptParams[0];
    f32 y = ScriptParams[1];
    f32 z = ScriptParams[2];
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }

    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;

    s32 result = FindNodeClosestToCoors(800.0f, gThePaths, &pos, 0, 1, 1, 0, 0, 0);
    WaterLevel2Fn_0026b200(&pos, gThePaths, result);

    ScriptParams[0] = pos.x;
    ScriptParams[1] = pos.y;
    ScriptParams[2] = pos.z;
    ScriptParams[3] = WaterLevel2Fn_0026a0d8(gThePaths, result);
    CRunningScript_StoreParameters(script, &script->m_nIp, 4);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036cc98);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CommandMarkRoadsBetweenLevels(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 6, ScriptParams);

    f32 x1 = ScriptParams[0];
    f32 x2 = ScriptParams[3];
    if (x2 < x1) {
        f32 tmp = x1;
        x1 = x2;
        x2 = tmp;
    }

    f32 y1 = ScriptParams[1];
    f32 y2 = ScriptParams[4];
    if (y2 < y1) {
        f32 tmp = y1;
        y1 = y2;
        y2 = tmp;
    }

    f32 z1 = ScriptParams[2];
    f32 z2 = ScriptParams[5];
    if (z2 < z1) {
        f32 tmp = z1;
        z1 = z2;
        z2 = tmp;
    }

    WaterLevel2Fn_0026ac98(x1, x2, y1, y2, z1, z2, gThePaths);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036cdf0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CommandGetClosestStraightRoad(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 5, ScriptParams);

    CVector pos;
    pos.x = ScriptParams[0];
    pos.y = ScriptParams[1];
    pos.z = ScriptParams[2];

    u32 node1;
    u32 node2;
    f32 angle;
    WaterLevel2Fn_00269978(
        ScriptParams[3], ScriptParams[4], gThePaths, &pos,
        0, &node1, &node2, &angle, 1, 1, 0);

    if (node1 == 0xFFFFFFFFu) {
        ScriptParams[0] = 0.0f;
        ScriptParams[1] = 0.0f;
        ScriptParams[2] = 0.0f;
        ScriptParams[3] = 0.0f;
        ScriptParams[4] = 0.0f;
        ScriptParams[5] = 0.0f;
        ScriptParams[6] = 0.0f;
    } else {
        WaterLevel2Fn_0026b200(&pos, gThePaths, node1);
        ScriptParams[0] = pos.x;
        ScriptParams[1] = pos.y;
        ScriptParams[2] = pos.z;

        CVector pos2;
        WaterLevel2Fn_0026b200(&pos2, gThePaths, node2);
        ScriptParams[3] = pos2.x;
        ScriptParams[4] = pos2.y;
        ScriptParams[5] = pos2.z;
        ScriptParams[6] = angle;
    }
    CRunningScript_StoreParameters(script, &script->m_nIp, 7);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036ce98);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CommandGetNthClosestCarNode(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);

    f32 x = ScriptParams[0];
    f32 y = ScriptParams[1];
    f32 z = ScriptParams[2];
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }

    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;

    s32 skipCount = reinterpret_cast<s32*>(ScriptParams)[3] - 1;
    s32 result = WaterLevel2Fn_00268cf0(999999.9f, gThePaths, &pos, 0, 1, 1, skipCount, 0);
    WaterLevel2Fn_0026b200(&pos, gThePaths, result);

    ScriptParams[0] = pos.x;
    ScriptParams[1] = pos.y;
    ScriptParams[2] = pos.z;
    CRunningScript_StoreParameters(script, &script->m_nIp, 3);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d008);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CommandGetNthClosestCharNode(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);

    f32 x = ScriptParams[0];
    f32 y = ScriptParams[1];
    f32 z = ScriptParams[2];
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }

    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;

    s32 skipCount = reinterpret_cast<s32*>(ScriptParams)[3] - 1;
    s32 nodeIdx = WaterLevel2Fn_00268cf0(999999.9f, gThePaths, &pos, 1, 1, 1, skipCount, 0);
    CPathNode* node = &gThePaths->m_pathNodes[nodeIdx];
    pos.x = node->GetX();
    pos.y = node->GetY();
    pos.z = node->GetZ();

    ScriptParams[0] = pos.x;
    ScriptParams[1] = pos.y;
    ScriptParams[2] = pos.z;
    CRunningScript_StoreParameters(script, &script->m_nIp, 3);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d140);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CommandGetClosestWaterNode(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);

    f32 x = ScriptParams[0];
    f32 y = ScriptParams[1];
    f32 z = ScriptParams[2];
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }

    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;

    s32 result = FindNodeClosestToCoors(800.0f, gThePaths, &pos, 0, 1, 1, 0, 1, 0);
    WaterLevel2Fn_0026b200(&pos, gThePaths, result);

    ScriptParams[0] = pos.x;
    ScriptParams[1] = pos.y;
    ScriptParams[2] = pos.z;
    CRunningScript_StoreParameters(script, &script->m_nIp, 3);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d2f0);
#endif

#ifdef NON_MATCHING
extern "C" void CReferences_Init(void) __asm__("FUN_0036d428");
extern "C" void CReferences_Init(void) {
    gWaterLevel2_004CD5B8 = gWaterLevel2_007477B0;
    for (s16 i = 0; i < 800; i++) {
        gWaterLevel2_007477B0[i].next = &gWaterLevel2_007477B0[i + 1];
        gWaterLevel2_007477B0[i].ref = NULL;
    }
    gWaterLevel2_007477B0[799].next = NULL;
}
#else
extern "C" void CReferences_Init(void) {
    gWaterLevel2_004CD5B8 = gWaterLevel2_007477B0;
    for (s16 i = 0; i < 800; i++) {
        gWaterLevel2_007477B0[i].next = &gWaterLevel2_007477B0[i + 1];
        gWaterLevel2_007477B0[i].ref = NULL;
    }
    gWaterLevel2_007477B0[799].next = NULL;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CEntity::RegisterReference(CEntity** ref) {
    if (m_nFlags1_3 == 1) {
        return;
    }
    WaterNode* node = static_cast<WaterNode*>(m_pEntry);
    while (node != NULL) {
        if (node->ref == ref) {
            return;
        }
        node = node->next;
    }
    WaterNode* freeNode = gWaterLevel2_004CD5B8;
    if (freeNode != NULL) {
        gWaterLevel2_004CD5B8 = freeNode->next;
        freeNode->next = static_cast<WaterNode*>(m_pEntry);
        m_pEntry = freeNode;
        freeNode->ref = ref;
    }
}

// Logic-verified against SLUS_215.90
void CEntity::CleanUpOldReference(CEntity** ref) {
    WaterNode* node = static_cast<WaterNode*>(m_pEntry);
    if (node != NULL) {
        WaterNode* prev = NULL;
        while (true) {
            if (node->ref == ref) {
                if (prev == NULL) {
                    m_pEntry = node->next;
                } else {
                    prev->next = node->next;
                }
                node->next = gWaterLevel2_004CD5B8;
                gWaterLevel2_004CD5B8 = node;
                return;
            }
            prev = node;
            node = node->next;
            if (node == NULL) {
                break;
            }
        }
    }
}

// Logic-verified against SLUS_215.90
void CEntity::ResolveReferences() {
    if (m_nFlags1_3 == 6) {
        return;
    }
    WaterNode* node = static_cast<WaterNode*>(m_pEntry);
    while (node != NULL) {
        CEntity** ptr = node->ref;
        if (*ptr == this) {
            *ptr = NULL;
        }
        node = node->next;
    }
    node = static_cast<WaterNode*>(m_pEntry);
    if (node != NULL) {
        while (node->next != NULL) {
            node = node->next;
        }
        node->next = gWaterLevel2_004CD5B8;
        gWaterLevel2_004CD5B8 = static_cast<WaterNode*>(m_pEntry);
        m_pEntry = NULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d480);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d4f8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d548);
#endif

#ifdef NON_MATCHING
extern "C" void CEntity_PruneReferences(CEntity* entity) __asm__("FUN_0036d5e8");
extern "C" void CEntity_PruneReferences(CEntity* entity) {
    WaterNode* node = static_cast<WaterNode*>(entity->m_pEntry);
    WaterNode** prev = reinterpret_cast<WaterNode**>(&entity->m_pEntry);
    while (node != NULL) {
        CEntity** refPtr = node->ref;
        if (*refPtr != entity) {
            WaterNode* next = node->next;
            *prev = next;
            node->next = gWaterLevel2_004CD5B8;
            gWaterLevel2_004CD5B8 = node;
            node = next;
        } else {
            prev = &node->next;
            node = node->next;
        }
    }
}
#else
extern "C" void CEntity_PruneReferences(CEntity* param_1) {
    WaterNode* node = (WaterNode*)param_1->m_pEntry;
    WaterNode** prev = (WaterNode**)&param_1->m_pEntry;
    while (node != NULL) {
        CEntity** ptr = node->ref;
        if (*ptr != param_1) {
            WaterNode* next = node->next;
            *prev = next;
            node->next = gWaterLevel2_004CD5B8;
            gWaterLevel2_004CD5B8 = node;
            node = next;
        } else {
            prev = &node->next;
            node = node->next;
        }
    }
}
#endif

extern "C" void WaterLevel2Fn_0036d640(void) {
    if (FindPlayerVehicle() != NULL) {
        static_cast<CEntity*>(FindPlayerVehicle())->ResolveReferences();
    }
    if (WaterLevel2Fn_0024a430() != NULL) {
        static_cast<CEntity*>(WaterLevel2Fn_0024a430())->ResolveReferences();
    }
}

__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void WaterLevel_PruneEntityReferences(void) {
    CPool* pedPool = CPools::GetPedPool();
    for (s32 i = pedPool->GetSize() - 1; i >= 0; i--) {
        CEntity* ped = pedPool->GetSlot<CEntity>(i, 0xD20);
        if (ped != NULL) {
            CEntity_PruneReferences(ped);
        }
    }

    CPool* vehiclePool = CPools::GetVehiclePool();
    for (s32 i = vehiclePool->GetSize() - 1; i >= 0; i--) {
        CEntity* vehicle = vehiclePool->GetSlot<CEntity>(i, 0x8C0);
        if (vehicle != NULL) {
            CEntity_PruneReferences(vehicle);
        }
    }

    CPool* objectPool = CPools::GetObjectPool();
    for (s32 i = objectPool->GetSize() - 1; i >= 0; i--) {
        CEntity* object = objectPool->GetSlot<CEntity>(i, 0x220);
        if (object != NULL) {
            CEntity_PruneReferences(object);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d698);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void WaterLevel_InitialiseRenderLists(void) {
    WaterLevel2Fn_0047bf98(&gWaterLevel2_006F4030, 0x14);
    gWaterLevel2_006F4030.maxDist = 100000000.0f;
    gWaterLevel2_006F4030.count = 0;

    WaterAlphaListPool* alphaPool = reinterpret_cast<WaterAlphaListPool*>(gWaterLevel2_006F4078);
    WaterLevel2Fn_0047c048(alphaPool, 0x10);
    alphaPool->maxDist = 100000000.0f;
    alphaPool->count = 0;

    AlphaList* entityList = reinterpret_cast<AlphaList*>(gWaterLevel2_006F40D0);
    WaterLevel2Fn_0047bf98(entityList, 200);
    entityList->maxDist = 100000000.0f;
    entityList->count = 0;

    AlphaList* flaggedEntityList = reinterpret_cast<AlphaList*>(gWaterLevel2_006F4118);
    WaterLevel2Fn_0047bf98(flaggedEntityList, 0x1E);
    flaggedEntityList->maxDist = 100000000.0f;
    flaggedEntityList->count = 0;

    WaterLevel2Fn_00324a18(reinterpret_cast<u32>(AtomicDefaultRenderCallBack));
    WaterLevel2Fn_00324a18(reinterpret_cast<u32>(WaterLevel2Fn_0036DC78));
    WaterLevel2Fn_00324a18(reinterpret_cast<u32>(WaterLevel_ProcessNodeVisibilityNear));
    WaterLevel2Fn_00324a18(reinterpret_cast<u32>(WaterLevel2Fn_0036DF88));
    WaterLevel2Fn_00324a18(reinterpret_cast<u32>(WaterLevel_ProcessNodeVisibilityFar));
    WaterLevel2Fn_00324a18(reinterpret_cast<u32>(WaterLevel2Fn_0036E418));
    WaterLevel2Fn_00324a18(reinterpret_cast<u32>(WaterLevel_UpdateNodeLod));
    WaterLevel2Fn_00324a18(reinterpret_cast<u32>(WaterLevel_ProcessNodeVisibilityFront));
    WaterLevel2Fn_00324a18(reinterpret_cast<u32>(WaterLevel_ProcessNodeVisibilitySide));
    WaterLevel2Fn_00324a18(reinterpret_cast<u32>(WaterLevel2Fn_0036E580));
    WaterLevel2Fn_00324a18(reinterpret_cast<u32>(WaterLevel2Fn_0036E5C8));
    WaterLevel2Fn_00324a18(reinterpret_cast<u32>(WaterLevel2Fn_0036E6C8));
    WaterLevel2Fn_00324a18(reinterpret_cast<u32>(WaterLevel2Fn_0036E7B8));
    WaterLevel2Fn_00324a18(reinterpret_cast<u32>(WaterLevel2Fn_0036E8F0));
    WaterLevel2Fn_00324a18(reinterpret_cast<u32>(WaterLevel2Fn_0036EA90));
    WaterLevel2Fn_00324a18(reinterpret_cast<u32>(WaterLevel2Fn_0036EA40));
    WaterLevel2Fn_00324a18(reinterpret_cast<u32>(WaterLevel2Fn_0036EB28));
    WaterLevel2Fn_00324a18(reinterpret_cast<u32>(WaterLevel2Fn_0036EAD8));
    WaterLevel2Fn_00324a18(reinterpret_cast<u32>(WaterLevel_ProcessNodeAlpha));
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d838);
#endif

#ifdef NON_MATCHING
void WaterLevel_SetRenderNodeModelInfo(WaterRenderNode* node, void* modelInfo) __asm__("FUN_0036d9d0");
void WaterLevel_SetRenderNodeModelInfo(WaterRenderNode* node, void* modelInfo) {
    if (modelInfo != NULL) {
        for (s32 i = 0; i < 9000; i++) {
            void* candidate = (i < ms_numModelInfos) ? ms_modelInfoPtrs[i] : NULL;
            if (modelInfo == candidate) {
                node->modelIndex = (s16)i;
                return;
            }
        }
    }
    node->modelIndex = -1;
}
#else
extern "C" void WaterLevel_SetRenderNodeModelInfo(u8* param_1, void* param_2) {
    if (param_2 != NULL) {
        for (s32 i = 0; i < 9000; i++) {
            void* mi = (i < ms_numModelInfos) ? ms_modelInfoPtrs[i] : NULL;
            if (param_2 == mi) {
                *(s16*)(param_1 + 0x28) = (s16)i;
                return;
            }
        }
    }
    *(s16*)(param_1 + 0x28) = -1;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (branch inversion diff)
void* WaterLevel_GetRenderNodeModelInfo(WaterRenderNode* node) {
    s16 modelIndex = node->modelIndex;
    if (modelIndex != -1 && modelIndex < ms_numModelInfos) {
        return ms_modelInfoPtrs[modelIndex];
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036da30);
#endif

#ifdef NON_MATCHING
void WaterLevel_SetRenderNodeFlags(WaterRenderNode* node, u32 flags) __asm__("FUN_0036da78");
void WaterLevel_SetRenderNodeFlags(WaterRenderNode* node, u32 flags) {
    node->flags |= flags;
}
#else
extern "C" void WaterLevel_SetRenderNodeFlags(u8* self, u32 flags) {
    *(u16*)(self + 0x2A) |= flags;
}
#endif

#ifdef NON_MATCHING
void WaterLevel_ClearRenderNodeFlags(WaterRenderNode* node, u32 flags) __asm__("FUN_0036da88");
void WaterLevel_ClearRenderNodeFlags(WaterRenderNode* node, u32 flags) {
    node->flags &= ~flags;
}
#else
extern "C" void WaterLevel_ClearRenderNodeFlags(u8* self, u32 flags) {
    *(u16*)(self + 0x2A) &= ~flags;
}
#endif

#ifdef NON_MATCHING
s16 WaterLevel_GetRenderNodeFlags(WaterRenderNode* node) __asm__("FUN_0036daa0");
s16 WaterLevel_GetRenderNodeFlags(WaterRenderNode* node) {
    return (s16)node->flags;
}
#else
extern "C" s16 WaterLevel_GetRenderNodeFlags(u8* self) {
    return *(s16*)(self + 0x2A);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void WaterLevel_UpdateNodeCameraDistance(WaterRenderNode* node) {
    if (node->type == 2) {
        RwFrame* frame = node->rwFrame;
        gWaterLevel2_006F415C = WaterLevel_GetFrameDistanceSqr(frame);
        f32 dx = gWaterLevel2_00488E0C[0] - frame->modelling.pos.x;
        f32 dy = gWaterLevel2_00488E0C[1] - frame->modelling.pos.y;
        f32 dz = gWaterLevel2_00488E0C[2] - frame->modelling.pos.z;
        f32 horizontal = CVectorSqrt(dx * dx + dy * dy);
        f32 angle;
        if (dz != 0.0f || horizontal != 0.0f) {
            angle = CVectorAtan2(dz, horizontal);
        } else {
            angle = 0.0f;
        }
        gWaterLevel2_006F4160 = angle;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036daa8);
#endif

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036DB70);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
WaterRenderNode* WaterLevel_UpdateNodeLod(WaterRenderNode* node) {
    void* modelInfo = WaterLevel_GetRenderNodeModelInfo(node);
    WaterRenderNode* lod = WaterLevel2Fn_003a52f8(CVectorSqrt(gWaterLevel2_006F415C), modelInfo);
    if (lod != NULL) {
        WaterRenderGroup* frame = lod->frame;
        if (frame != node->frame) {
            WaterLevel2Fn_0039e160(node, frame, 4);
        }
        AtomicDefaultRenderCallBack(node);
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036db80);
#endif

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036DBF0);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void WaterLevel_SetNodeAlpha(WaterRenderNode* node, s32 alpha) {
    WaterRenderGroup* group = node->frame;
    u8 savedFlags = group->flags;
    group->flags = savedFlags | 0x40;
    WaterLevel2Fn_00120c40(group, (void*)WaterLevel2Fn_0036DB70, alpha);
    AtomicDefaultRenderCallBack(node);
    WaterLevel2Fn_00120c40(group, (void*)WaterLevel2Fn_0036DB70, 0xFF);
    group->flags = savedFlags;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036dbf8);
#endif

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036DC78);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
f32 WaterLevel_GetNodeViewDistance(CMatrix* mat1, CMatrix* mat2, u32 flags) {
    f32 dx = mat1->pos.x - gWaterLevel2_00488E0C[0];
    f32 dy = mat1->pos.y - gWaterLevel2_00488E0C[1];
    f32 dz = mat1->pos.z - gWaterLevel2_00488E0C[2];

    f32 dist;
    if ((flags & 0x30) != 0) {
        dist = dx * mat2->up.x + dy * mat2->up.y + dz * mat2->up.z;
    } else if ((flags & 0xC) != 0) {
        dist = dx * mat2->right.x + dy * mat2->right.y + dz * mat2->right.z;
    } else {
        dist = 0.0f;
    }

    if ((flags & 0x24) != 0) {
        dist = -dist;
    }

    if ((flags & 0x600) != 0) {
        f32 other;
        if ((flags & 0x200) != 0) {
            other = -(dx * mat2->up.x + dy * mat2->up.y + dz * mat2->up.z);
        } else {
            other = dx * mat2->up.x + dy * mat2->up.y + dz * mat2->up.z;
        }
        if (dist < 0.0f && other < 0.0f) {
            dist += other;
        }
        if (dist <= 0.0f) {
            return dist;
        }
        if (0.0f < other) {
            dist += other;
        }
    }
    return dist;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036dcc8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
WaterRenderNode* WaterLevel_ProcessNodeVisibilityNear(WaterRenderNode* node) {
    if (gWaterLevel2_006F415C < gWaterLevel2_004CD5BC) {
        RwFrame* animFrame = node->anim->frame;
        s32 flags = WaterLevel_GetRenderNodeFlags(node);
        if (gWaterLevel2_004CD5C0 < gWaterLevel2_006F415C && (flags & 0x800) == 0 && gWaterLevel2_006F4160 < 0.2f) {
            CMatrix* mat = RwFrameGetLTM(node->rwFrame);
            CMatrix* animMat = RwFrameGetLTM(animFrame);
            f32 dist = WaterLevel_GetNodeViewDistance(mat, animMat, (u32)flags);
            if (0.0f < dist) {
                if ((flags & 0x100) != 0) {
                    return node;
                }
                if (gWaterLevel2_006F415C * 0.1f < dist * dist) {
                    return node;
                }
            }
        }
        AtomicDefaultRenderCallBack(node);
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036de58);
#endif

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036DF88);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
WaterRenderNode* WaterLevel_ProcessNodeVisibilityFront(WaterRenderNode* node) {
    if (gWaterLevel2_006F415C < gWaterLevel2_004CD5C4) {
        RwFrame* animFrame = node->anim->frame;
        CMatrix* mat = RwFrameGetLTM(node->rwFrame);
        CMatrix* animMat = RwFrameGetLTM(animFrame);
        f32 dist = gWaterLevel2_006F415C +
            (mat->pos.x - gWaterLevel2_00488E0C[0]) * animMat->at.x +
            (mat->pos.y - gWaterLevel2_00488E0C[1]) * animMat->at.y +
            (mat->pos.z - gWaterLevel2_00488E0C[2]) * animMat->at.z;
        if (WaterLevel_IsNodeInRenderList(dist, node, 1) == 0) {
            AtomicDefaultRenderCallBack(node);
        }
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036e100);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
WaterRenderNode* WaterLevel_ProcessNodeVisibilitySide(WaterRenderNode* node) {
    if (gWaterLevel2_006F415C < gWaterLevel2_004CD5BC) {
        RwFrame* animFrame = node->anim->frame;
        CMatrix* mat = RwFrameGetLTM(node->rwFrame);
        CMatrix* animMat = RwFrameGetLTM(animFrame);
        f32 dist = gWaterLevel2_006F415C -
            ((mat->pos.x - gWaterLevel2_00488E0C[0]) * animMat->right.x +
             (mat->pos.y - gWaterLevel2_00488E0C[1]) * animMat->right.y +
             (mat->pos.z - gWaterLevel2_00488E0C[2]) * animMat->right.z);
        if (WaterLevel_IsNodeInRenderList(dist, node, 1) == 0) {
            AtomicDefaultRenderCallBack(node);
        }
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036e1f8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
WaterRenderNode* WaterLevel_ProcessNodeVisibilityFar(WaterRenderNode* node) {
    if (gWaterLevel2_006F415C < gWaterLevel2_004CD5C4) {
        RwFrame* animFrame = node->anim->frame;
        s32 flags = WaterLevel_GetRenderNodeFlags(node);
        if (gWaterLevel2_004CD5C0 < gWaterLevel2_006F415C && (flags & 0x800) == 0 && gWaterLevel2_006F4160 < 0.2f) {
            CMatrix* mat = RwFrameGetLTM(node->rwFrame);
            CMatrix* animMat = RwFrameGetLTM(animFrame);
            f32 dist = WaterLevel_GetNodeViewDistance(mat, animMat, (u32)flags);
            if (0.0f < dist) {
                if ((flags & 0x100) != 0) {
                    return node;
                }
                if (gWaterLevel2_006F415C * 0.1f < dist * dist) {
                    return node;
                }
            }
        }
        AtomicDefaultRenderCallBack(node);
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036e2e8);
#endif

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036E418);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036E580);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036E5C8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036E6C8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036E7B8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036E8F0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036EA40);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036EA90);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036EAD8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036EB28);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
WaterRenderNode* WaterLevel_ProcessNodeAlpha(WaterRenderNode* node) {
    WaterAnimNode* anim = node->anim;
    f32 dist = WaterLevel_GetFrameDistanceSqr(anim->frame);
    if (dist < gWaterLevel2_004CD5CC) {
        s32 alpha = WaterLevel_GetAnimNodeAlpha(reinterpret_cast<u8*>(anim));
        WaterLevel_SetNodeAlpha(node, alpha);
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036eb70);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (redundant null check optimized out)
void WaterLevel_SetRenderCallback(WaterAtomic* atomic, void (*renderCallback)(void*)) {
    if (renderCallback == NULL) {
        renderCallback = AtomicDefaultRenderCallBack;
    }
    atomic->renderCallback = renderCallback;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036ebd8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void WaterLevel_SetupCamera(void* camera) {
    gWaterLevel2_00488E08 = camera;
    RwFrame* cameraFrame = WaterLevel2Fn_0018f440(camera);
    gWaterLevel2_00488E0C = &cameraFrame->modelling.pos.x;

    f32 lod = TheCamera.LODDistMultiplier;
    s16 camMode = TheCamera.Cams[TheCamera.ActiveCam].Mode;
    if (camMode == CCam::MODE_TOPDOWN || camMode == CCam::MODE_TOP_DOWN_PED) {
        gWaterLevel2_004CD5C0 = 1000000.0f;
    } else {
        gWaterLevel2_004CD5C0 = lod * lod * 400.0f;
    }

    f32 gen = TheCamera.GenerationDistMultiplier;
    gWaterLevel2_004CD5D8 = lod * lod * 4900.0f;
    gWaterLevel2_004CD5BC = gen * gen * 4900.0f;
    gWaterLevel2_004CD5C4 = gen * gen * 22500.0f;
    gWaterLevel2_004CD5D0 = gen * gen * 8100.0f;
    gWaterLevel2_004CD5D4 = gen * gen * 10000.0f;
    gWaterLevel2_004CD5C8 = gen * gen * 3600.0f;
    gWaterLevel2_004CD5CC = gWaterLevel2_004CD5D8;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036ebf8);
#endif

#ifdef NON_MATCHING
s32 WaterLevel_GetFrameUserData(WaterFrameExt* frame) __asm__("FUN_0036ed38");
s32 WaterLevel_GetFrameUserData(WaterFrameExt* frame) {
    return frame->userData;
}
#else
extern "C" s32 WaterLevel_GetFrameUserData(u8* rwObj) {
    return *(s32*)(rwObj + 0xAC);
}
#endif

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036ED40);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036ED48);

#ifdef NON_MATCHING
void WaterLevel_SetAnimNodeAlpha(WaterAnimNode* node, s32 alpha) __asm__("FUN_0036ed60");
void WaterLevel_SetAnimNodeAlpha(WaterAnimNode* node, s32 alpha) {
    node->alpha = alpha;
}
#else
extern "C" void WaterLevel_SetAnimNodeAlpha(u8* rwObj, s32 alpha) {
    *(s32*)(rwObj + 0x14) = alpha;
}
#endif

#ifdef NON_MATCHING
s32 WaterLevel_GetAnimNodeAlpha(WaterAnimNode* node) __asm__("FUN_0036ed68");
s32 WaterLevel_GetAnimNodeAlpha(WaterAnimNode* node) {
    return node->alpha;
}
#else
extern "C" s32 WaterLevel_GetAnimNodeAlpha(u8* rwObj) {
    return *(s32*)(rwObj + 0x14);
}
#endif

#ifdef NON_MATCHING
void WaterLevel_ClearNodeRenderList(void) __asm__("FUN_0036ed70");
void WaterLevel_ClearNodeRenderList(void) {
    WaterLevel2Fn_0047c140(&gWaterLevel2_006F4030);
}
#else
extern "C" void WaterLevel_ClearNodeRenderList(void) {
    WaterLevel2Fn_0047c140(&gWaterLevel2_006F4030);
}
#endif

#ifdef NON_MATCHING
void WaterLevel_ClearAlphaNodeRenderList(void) __asm__("FUN_0036ed90");
void WaterLevel_ClearAlphaNodeRenderList(void) {
    WaterLevel2Fn_0047c1f8(gWaterLevel2_006F4078);
}
#else
extern "C" void WaterLevel_ClearAlphaNodeRenderList(void) {
    WaterLevel2Fn_0047c1f8(gWaterLevel2_006F4078);
}
#endif

#ifdef NON_MATCHING
void WaterLevel_ClearEntityRenderLists(void) __asm__("FUN_0036edb0");
void WaterLevel_ClearEntityRenderLists(void) {
    WaterLevel2Fn_0047c140(gWaterLevel2_006F40D0);
    WaterLevel2Fn_0047c140(gWaterLevel2_006F4118);
}
#else
extern "C" void WaterLevel_ClearEntityRenderLists(void) {
    WaterLevel2Fn_0047c140(gWaterLevel2_006F40D0);
    WaterLevel2Fn_0047c140(gWaterLevel2_006F4118);
}
#endif

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036EDE0);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 WaterLevel_IsNodeInRenderList(f32 dist, WaterRenderNode* renderNode, s32 useAlpha) {
    WaterAlphaKey key;
    key.renderNode = renderNode;
    key.dist = dist;
    if (useAlpha == 0) {
        return WaterLevel2Fn_0047c2f0(&gWaterLevel2_006F4030, &key) != NULL;
    }

    u8 alpha = 0xFF;
    WaterLevel2Fn_00120c40(renderNode->frame, (void*)WaterLevel2Fn_0036EDE0, reinterpret_cast<u32>(&alpha));
    key.alpha = alpha;
    return WaterLevel2Fn_0047c250(gWaterLevel2_006F4078, &key) != NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036edf0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 WaterLevel_IsEntityInRenderList(f32 dist, CEntity* ent) {
    EntityListKey key;
    key.entity = ent;
    key.dist = dist;
    if (ent->m_bFlag45 &&
        WaterLevel2Fn_0047c2f0(gWaterLevel2_006F4118, &key) != NULL) {
        return 1;
    }
    return WaterLevel2Fn_0047c2f0(gWaterLevel2_006F40D0, &key) != NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036ee70);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (load-delay nop scheduling diff)
void WaterLevel_RenderNodeList(void) {
    AlphaNode* sentinel = reinterpret_cast<AlphaNode*>(&gWaterLevel2_006F4030);
    for (AlphaNode* node = gWaterLevel2_006F4030.head; node != sentinel; node = node->next) {
        AtomicDefaultRenderCallBack(node->item);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036eed0);
#endif

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036EF28);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void WaterLevel_RenderAlphaList(void) {
    WaterAlphaListPool* pool = reinterpret_cast<WaterAlphaListPool*>(gWaterLevel2_006F4078);
    WaterAlphaNode* sentinel = reinterpret_cast<WaterAlphaNode*>(pool);
    WaterAlphaNode* node = pool->head;
    if (node == sentinel) {
        return;
    }
    do {
        WaterRenderNode* renderNode = node->renderNode;
        WaterLevel2Fn_00120c40(renderNode->frame, (void*)WaterLevel2Fn_0036EF28, node->alpha);
        AtomicDefaultRenderCallBack(renderNode);
        node = node->next;
    } while (node != sentinel);
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036ef38);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void WaterLevel_RenderAlphaEntities(AlphaList* list) {
    AlphaNode* sentinel = reinterpret_cast<AlphaNode*>(list);
    AlphaNode* node = list->head;
    if (node == sentinel) {
        return;
    }
    do {
        CEntity* entity = static_cast<CEntity*>(node->item);
        if (entity->m_pRwObject != NULL) {
            CSimpleModelInfo* mi = static_cast<CSimpleModelInfo*>(
                CModelInfo::GetModelInfo(entity->m_nModelIndex));
            if (mi->m_type == MITYPE_SIMPLE && mi->IsNoZwrite()) {
                RwRenderStateSet(6, 0);
            }
            WaterLevel2Fn_0035d610(entity, 1);
            if (mi->m_type == MITYPE_SIMPLE) {
                if (mi->IsNoZwrite()) {
                    RwRenderStateSet(6, 1);
                }
            }
        }
        node = node->next;
    } while (node != sentinel);
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036efa8);
#endif

extern "C" void WaterLevel2Fn_0036f0a0(void) {
    WaterLevel_RenderAlphaEntities(reinterpret_cast<AlphaList*>(gWaterLevel2_006F40D0));
}

#ifdef NON_MATCHING
f32 WaterLevel_GetFrameDistanceSqr(RwFrame* frame) __asm__("FUN_0036f0c0");
f32 WaterLevel_GetFrameDistanceSqr(RwFrame* frame) {
    CMatrix* matrix = static_cast<CMatrix*>(RwFrameGetLTM(frame));
    CVector* pos = reinterpret_cast<CVector*>(&matrix->pos);
    CVector diff;
    diff.x = pos->x - gWaterLevel2_00488E0C[0];
    diff.y = pos->y - gWaterLevel2_00488E0C[1];
    diff.z = pos->z - gWaterLevel2_00488E0C[2];
    return diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
}
#else
extern "C" f32 WaterLevel_GetFrameDistanceSqr(void* param_1) {
    u8* m = (u8*)RwFrameGetLTM(param_1);
    CVector* pos = (CVector*)(m + 0x30);
    CVector diff;
    diff.x = pos->x - gWaterLevel2_00488E0C[0];
    diff.y = pos->y - gWaterLevel2_00488E0C[1];
    diff.z = pos->z - gWaterLevel2_00488E0C[2];
    return diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
}
#endif

#ifdef NON_MATCHING
f32 WaterLevel_GetPointDistanceSqr(const CVector* pos) __asm__("FUN_0036f130");
f32 WaterLevel_GetPointDistanceSqr(const CVector* pos) {
    CVector diff;
    diff.x = pos->x - gWaterLevel2_00488E0C[0];
    diff.y = pos->y - gWaterLevel2_00488E0C[1];
    diff.z = pos->z - gWaterLevel2_00488E0C[2];
    return diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
}
#else
extern "C" f32 WaterLevel_GetPointDistanceSqr(CVector* param_1) {
    CVector diff;
    diff.x = param_1->x - gWaterLevel2_00488E0C[0];
    diff.y = param_1->y - gWaterLevel2_00488E0C[1];
    diff.z = param_1->z - gWaterLevel2_00488E0C[2];
    return diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
}
#endif

#ifdef NON_MATCHING
extern "C" void WaterLevel_ClearListCounts(s32 enabled, s32 mask) __asm__("FUN_0036f188");
extern "C" void WaterLevel_ClearListCounts(s32 enabled, s32 mask) {
    if (mask == 0xFFFF && enabled != 0) {
        gWaterLevel2_006F4070 = 0;
        gWaterLevel2_006F40C8 = 0;
        gWaterLevel2_006F4110 = 0;
        gWaterLevel2_006F4158 = 0;
    }
}
#else
extern "C" void WaterLevel_ClearListCounts(s32 param_1, s32 param_2) {
    if (param_2 == 0xFFFF && param_1 != 0) {
        gWaterLevel2_006F4070 = 0;
        gWaterLevel2_006F40C8 = 0;
        gWaterLevel2_006F4110 = 0;
        gWaterLevel2_006F4158 = 0;
    }
}
#endif

#ifdef NON_MATCHING
extern "C" void WaterLevel_ResetListCounts(void) __asm__("FUN_0036f1c0");
extern "C" void WaterLevel_ResetListCounts(void) {
    WaterLevel_ClearListCounts(1, 0xFFFF);
}
#else
extern "C" void WaterLevel_ResetListCounts(void) {
    WaterLevel_ClearListCounts(1, 0xFFFF);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void WaterLevel_BuildDisplayTags(WaterDisplayMode* mode) {
    mode->tag00 = 0x8026;
    if (mode->field64 == 1) {
        mode->tag08 = (mode->field60 == 1) ? 3 : 1;
    } else {
        mode->tag08 = 2;
    }

    u64 oldTag20 = mode->tag20;
    s32 size = static_cast<s16>(mode->field50);
    u64 bits50 = ((static_cast<u64>(static_cast<s32>(static_cast<u32>(
                      static_cast<u16>(mode->field50)) << 16) >> 22) & 0x3F) << 9);
    u64 bits4E = ((static_cast<u64>(mode->field4E) & 0x1F) << 15);
    mode->tag20 = (oldTag20 & 0xFFFFF800FFF001FFULL) | bits50 | bits4E;

    s32 horizontalTrim;
    if (mode->field6C == 0) {
        mode->tag28 = (mode->tag28 & 0xFFC007FFFFFFFE00ULL) | 0x80000000000ULL;
        horizontalTrim = 3;
        mode->tag20 = (oldTag20 & 0xFFC00000FFF00000ULL) | bits50 | bits4E | 0x80000000000ULL;
    } else {
        mode->tag28 = (mode->tag28 & 0xFFC007FFFFFFFE00ULL) |
                      (static_cast<u64>(static_cast<s64>(mode->field42)) & 0x1FF);
        mode->tag20 = (oldTag20 & 0xFFC00000FFF00000ULL) | bits50 | bits4E |
                      (static_cast<u64>(static_cast<s64>(mode->field40)) & 0x1FF);
        horizontalTrim = 1;
    }
    mode->tag28 = (mode->tag28 & 0xFFFFF800FFF001FFULL) | bits50 | bits4E;

    s32 field56 = static_cast<s16>(mode->field56);
    s32 field54 = static_cast<s16>(mode->field54);
    s32 field52 = static_cast<s16>(mode->field52);

    if (mode->field68 == 2) {
        if (mode->field64 != 1) {
            field56 += 0x19;
            s32 blocks = (size + 0x9FF) / size;
            u64 packed = static_cast<u64>(field54 * blocks + 0x27C);
            mode->tag10 = (packed & 0xFFF) |
                          (static_cast<u64>(field56 & 0xFFF) << 12) |
                          (static_cast<u64>(blocks - 1) << 23) |
                          (static_cast<u64>(blocks * size - 1) << 32) |
                          (static_cast<u64>(field52 - horizontalTrim) << 44);
        } else {
            s32 blocks = (size + 0x9FF) / size;
            u64 packed = (static_cast<u64>(field54 * blocks + 0x27C) & 0xFFF) |
                         (static_cast<u64>(static_cast<s16>(mode->field56) + 0x32) & 0xFFF) << 12 |
                         (static_cast<u64>(blocks - 1) << 23) |
                         (static_cast<u64>(blocks * size - 1) << 32);
            s32 horizontal = (mode->field60 == 0) ? (field52 - horizontalTrim)
                                                  : (field52 * 2 - horizontalTrim);
            mode->tag10 = packed | (static_cast<u64>(horizontal) << 44);
        }
    } else if (mode->field68 == 3) {
        if (mode->field64 != 1) {
            field56 += 0x24;
            s32 blocks = (size + 0x9FF) / size;
            u64 packed = static_cast<u64>(field54 * blocks + 0x290);
            mode->tag10 = (packed & 0xFFF) |
                          (static_cast<u64>(field56 & 0xFFF) << 12) |
                          (static_cast<u64>(blocks - 1) << 23) |
                          (static_cast<u64>(blocks * size - 1) << 32) |
                          (static_cast<u64>(field52 - horizontalTrim) << 44);
        } else {
            s32 blocks = (size + 0x9FF) / size;
            u64 packed = (static_cast<u64>(field54 * blocks + 0x290) & 0xFFF) |
                         (static_cast<u64>(static_cast<s16>(mode->field56) + 0x48) & 0xFFF) << 12 |
                         (static_cast<u64>(blocks - 1) << 23) |
                         (static_cast<u64>(blocks * size - 1) << 32);
            s32 horizontal = (mode->field60 == 0) ? (field52 - horizontalTrim)
                                                  : (field52 * 2 - horizontalTrim);
            mode->tag10 = packed | (static_cast<u64>(horizontal) << 44);
        }
    } else {
        s32 blocks = 0x60E / size;
        mode->tag10 = static_cast<u64>(static_cast<s64>(field54 + 0xE8)) |
                      (static_cast<u64>(static_cast<s64>(field56 + 0x23)) << 12) |
                      (static_cast<u64>(static_cast<s64>(blocks - 1)) << 23) |
                      (static_cast<u64>(static_cast<s64>(size * blocks - 1)) << 32) |
                      (static_cast<u64>(static_cast<s64>(field52 - horizontalTrim)) << 44);
    }

    WaterDisplayMode* globalMode = reinterpret_cast<WaterDisplayMode*>(gWaterLevel2_00488E88);
    if (globalMode->field7C != 0) {
        globalMode->tag00 |= 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036f1e0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void WaterLevel_InitDisplayTags(WaterDisplayMode* mode) {
    WaterLevel_BuildDisplayTags(mode);

    mode->tag30 = mode->tag20;
    mode->tag38 = mode->tag28;
    mode->tag18 = mode->tag10;

    u64 next = (((mode->tag20 >> 43) & 0x7FF) + 1) & 0x7FF;
    u64 prev = (((mode->tag10 >> 44) & 0x7FF) - 1) & 0x7FF;

    mode->tag28 = (mode->tag28 & 0xFFC007FFFFFFFFFFULL) | (next << 43);
    mode->tag10 = (mode->tag10 & 0xFF800FFFFFFFFFFFULL) | (prev << 44);
    mode->tag20 = (mode->tag20 & 0xFFC007FFFFFFFFFFULL) | (next << 43);
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036f598);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void WaterLevel_InitDmaPacket(WaterDmaPacket* packet) {
    packet->slotA0 = packet->chain10;
    packet->slotA8 = 0x4D;
    packet->slotB0 = packet->chain20;
    packet->slotB8 = 0x4F;
    packet->slotC0 = packet->chain30;
    packet->slotC8 = 0x19;
    packet->slotD0 = packet->chain40;
    packet->slotD8 = 0x41;
    packet->slotE0 = packet->chain80;
    packet->slotE8 = 0x48;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036f688);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void WaterLevel2Fn_0036f6e0(WaterDmaSetup* packet, s16 param_2, s16 param_3,
                             s16 param_4, s16 param_5, s16 param_6, s16 param_7) {
    packet->tag00 = 0x100000000000800EULL;
    packet->tag08 = 0xE;
    packet->cmd18 = 0x4C;
    packet->cmd28 = 0x4E;
    packet->cmd38 = 0x18;
    packet->cmd48 = 0x40;
    packet->cmd58 = 0x1A;
    packet->cmd68 = 0x46;
    packet->cmd78 = 0x45;
    packet->cmd88 = 0x47;
    packet->cmd98 = 0x44;

    packet->data10 = (u64)(s64)param_2 |
                     (((u64)(((s32)param_4 + 0x3F) >> 6) & 0x3F) << 16) |
                     ((u64)(param_3 & 0xF) << 24);

    u64 data20 = (u64)(s64)param_6 | ((u64)(param_7 & 0xF) << 24);
    if (((packet->flags80 >> 16) & 1) == 0) {
        packet->data20 = data20 | 0x100000000ULL;
        packet->flags80 = (packet->flags80 & ~0x60000ULL) | 0x30000ULL;
    } else {
        packet->data20 = data20;
    }

    packet->bounds40 = ((u64)(s64)(param_4 - 1) << 16) |
                       ((u64)(s64)(param_5 - 1) << 48);

    packet->flags50 |= 1;
    packet->flags60 |= 1;
    if (param_3 & 2) {
        packet->flags70 |= 1;
    } else {
        packet->flags70 &= ~1ULL;
    }
    packet->const90 = 0x0716524334256170ULL;
    __asm__ volatile("sync");
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036f6e0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void WaterLevel_InitVifPacket(WaterDisplayMode* mode) {
    WaterDisplaySlot* slot = reinterpret_cast<WaterDisplaySlot*>(
        &gWaterLevel2_00488E10[mode->field44 * 15]);
    WaterDmaTagPacket* tag = reinterpret_cast<WaterDmaTagPacket*>(slot->dmaTag);
    WaterVifPacket* vif = reinterpret_cast<WaterVifPacket*>(slot->vifData);
    WaterVifPacket* vifCopy = reinterpret_cast<WaterVifPacket*>(slot->vifDataCopy);

    s32 field50Scaled = static_cast<s32>(static_cast<u32>(
        static_cast<u16>(mode->field50)) << 16) >> 22;

    tag->tag00 = 0;
    tag->tag10 = 0x30000;
    tag->tag20 = static_cast<u64>(static_cast<s64>(mode->xOffset)) |
                 (static_cast<u64>(static_cast<u16>(mode->field4E)) & 0xF) << 24 |
                 0x100000000ULL;
    tag->tag30 = (static_cast<u64>(static_cast<s64>(field50Scaled)) << 16) |
                 (static_cast<u64>(static_cast<s64>(mode->field4E)) << 24);
    tag->tag40 = static_cast<u64>((static_cast<u16>(mode->field4E) >> 1) & 1);
    tag->tag60 = 0x100000261ULL;
    tag->tag50 = (static_cast<u64>(static_cast<s64>(
                     static_cast<s16>(mode->field50) - 1)) << 16) |
                 (static_cast<u64>(static_cast<s64>(
                     static_cast<s16>(mode->field52) - 1)) << 48);
    tag->tag70 = (static_cast<u64>(static_cast<s64>(mode->field40)) << 5) |
                 (static_cast<u64>(static_cast<s64>(static_cast<s32>(
                     static_cast<u32>(static_cast<u16>(mode->width)) << 16) >> 22)) << 14) |
                 (static_cast<u64>(static_cast<s64>(mode->field58)) << 20) |
                 0xEA8000000ULL;

    vif->field00 = 0x508B400000008001ULL;
    vif->field0C = field50Scaled;
    vif->field10 = 0x80;
    vif->field14 = 0x80;
    vif->field18 = 0x80;
    vif->field1C = 0x80;
    vif->field20 = 0x3F800008;
    vif->field24 = 8;
    vif->field30 = 0x3F800000;
    vif->field34 = 0;

    union {
        s32 i;
        f32 f;
    } scaleBits;
    s32 quotient = (static_cast<s32>(mode->width) << 4) / (field50Scaled * 2);
    scaleBits.i = quotient + 0x3F800000;
    vif->field40 = scaleBits.f - 1.0f;
    vif->field44 = (static_cast<s32>(mode->height) << 4) + 8;
    vif->field50 = 0x38800000;
    vif->field54 = static_cast<s32>(mode->field52) << 4;

    u64* src = reinterpret_cast<u64*>(vif);
    u64* dst = reinterpret_cast<u64*>(vifCopy);
    for (s32 i = 0; i < 12; i++) {
        dst[i] = src[i];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036f900);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void WaterLevel_UpdateVifPacket(WaterDisplayMode* mode, s32 renderMode) {
    s32 widthPlus63 = mode->width + 0x3F;
    s32 widthRounded = (widthPlus63 >= 0) ? widthPlus63 : mode->width + 0x7E;
    s32 blocksX = widthRounded >> 6;

    s32 blocksY;
    if ((mode->flags & 2) == 0) {
        s32 heightPlus31 = mode->height + 0x1F;
        s32 heightRounded = (heightPlus31 >= 0) ? heightPlus31 : mode->height + 0x3E;
        blocksY = (heightRounded << 11) >> 16;
    } else {
        s32 heightPlus63 = mode->height + 0x3F;
        s32 heightRounded = (heightPlus63 >= 0) ? heightPlus63 : mode->height + 0x7E;
        blocksY = heightRounded >> 6;
    }
    s32 blockHalf1 = static_cast<s32>(
        static_cast<u32>(blocksX * blocksY) << 16) >> 17;

    s32 widthPlus63B = mode->width + 0x3F;
    s32 widthRoundedB = (widthPlus63B >= 0) ? widthPlus63B : mode->width + 0x7E;
    s32 blocksXB = widthRoundedB >> 6;

    s32 blocksYB;
    if ((mode->field58 & 2) == 0) {
        s32 heightPlus31 = mode->height + 0x1F;
        s32 heightRounded = (heightPlus31 >= 0) ? heightPlus31 : mode->height + 0x3E;
        blocksYB = (heightRounded << 11) >> 16;
    } else {
        s32 heightPlus63 = mode->height + 0x3F;
        s32 heightRounded = (heightPlus63 >= 0) ? heightPlus63 : mode->height + 0x7E;
        blocksYB = heightRounded >> 6;
    }
    s32 blockHalf2 = static_cast<s32>(
        static_cast<u32>(blocksXB * blocksYB) << 16) >> 17;

    s32 widthScaled = static_cast<s32>(
        static_cast<u32>(static_cast<u16>(mode->width)) << 16) >> 22;
    s32 bufferIndex = mode->field44;
    WaterDisplaySlot* slots = reinterpret_cast<WaterDisplaySlot*>(gWaterLevel2_00488E10);
    WaterDisplaySlot* slot = &slots[bufferIndex];
    WaterVifPacket* vif = reinterpret_cast<WaterVifPacket*>(slot->animVif);
    WaterVifPacket* vifCopy = reinterpret_cast<WaterVifPacket*>(slot->animVifCopy);
    WaterDmaTagPacket* tag = reinterpret_cast<WaterDmaTagPacket*>(slot->animDmaTag);
    s16 otherBlocks = (bufferIndex == 0) ? mode->field42 : mode->field40;

    vif->field10 = 0;
    vif->field14 = 0;
    vif->field18 = 0;
    vif->field1C = 0;
    vif->pad28 = 0;
    vif->pad38 = 0;

    if (mode->field58 & 2) {
        mode->field78 &= static_cast<s32>(0xFFF8F8F8u);
    }

    s32 vifHeight = mode->height;

    if (renderMode == 1) {
        bool tall = (mode->field58 & 2) != 0 || (mode->flags & 2) != 0;
        u16 maskedHeight = static_cast<u16>(mode->height) & (tall ? 0x7F : 0x3F);
        if (maskedHeight == 0) {
            tag->tag10 = static_cast<u64>(static_cast<s64>(
                             static_cast<s32>(mode->xOffset) + blockHalf1)) |
                         (static_cast<u64>(static_cast<s64>(
                             static_cast<s16>(mode->flags))) << 24);
            tag->tag20 = static_cast<u64>(static_cast<s64>(mode->xOffset)) |
                         (static_cast<u64>(static_cast<s64>(widthScaled)) << 16) |
                         (static_cast<u64>(static_cast<s64>(mode->field58)) << 24);
            vifHeight = static_cast<s32>(
                static_cast<u32>(static_cast<u16>(mode->height)) << 16) >> 17;
        } else {
            tag->tag10 = static_cast<u64>(static_cast<s64>(mode->xOffset)) |
                         (static_cast<u64>(static_cast<s64>(
                             static_cast<s16>(mode->flags))) << 24);
            tag->tag20 = static_cast<u64>(static_cast<s64>(otherBlocks)) |
                         (static_cast<u64>(static_cast<s64>(widthScaled)) << 16) |
                         (static_cast<u64>(static_cast<s64>(mode->field58)) << 24) |
                         0xFFFFFFFF00000000ULL;
        }
    } else if (renderMode == 2) {
        bool tall = (mode->field58 & 2) != 0 || (mode->flags & 2) != 0;
        u16 maskedHeight = static_cast<u16>(mode->height) & (tall ? 0x7F : 0x3F);
        if (maskedHeight != 0) {
            tag->tag10 = static_cast<u64>(static_cast<s64>(mode->xOffset)) |
                         (static_cast<u64>(static_cast<s64>(
                             static_cast<s16>(mode->flags))) << 24) |
                         0x100000000ULL;
        } else {
            tag->tag10 = static_cast<u64>(static_cast<s64>(otherBlocks + blockHalf2)) |
                         (static_cast<u64>(static_cast<s64>(
                             static_cast<s16>(mode->flags))) << 24);
            vifHeight = static_cast<s32>(
                static_cast<u32>(static_cast<u16>(mode->height)) << 16) >> 17;
        }
        tag->tag20 = static_cast<u64>(static_cast<s64>(otherBlocks)) |
                     (static_cast<u64>(static_cast<s64>(widthScaled)) << 16) |
                     (static_cast<u64>(static_cast<s64>(mode->field58)) << 24);
    } else if (renderMode == 3) {
        u8* colorBytes = reinterpret_cast<u8*>(&mode->field78);
        vif->field10 = colorBytes[0];
        vif->field14 = colorBytes[1];
        vif->field18 = colorBytes[2];
        vif->field1C = colorBytes[3];

        bool tall = (mode->field58 & 2) != 0 || (mode->flags & 2) != 0;
        u16 maskedHeight = static_cast<u16>(mode->height) & (tall ? 0x3F : 0x1F);
        bool bothFlags = (mode->field58 & 2) != 0 && (mode->flags & 2) != 0;
        if (bothFlags && maskedHeight == 0 && mode->field78 == 0) {
            vifHeight = mode->height >> 1;
            tag->tag20 = static_cast<u64>(static_cast<s64>(otherBlocks)) |
                         (static_cast<u64>(static_cast<s64>(widthScaled)) << 16);
            tag->tag10 = static_cast<u64>(static_cast<s64>(mode->xOffset)) |
                         0x30000000ULL;
        } else {
            tag->tag20 = static_cast<u64>(static_cast<s64>(otherBlocks)) |
                         (static_cast<u64>(static_cast<s64>(widthScaled)) << 16) |
                         (static_cast<u64>(static_cast<s64>(mode->field58)) << 24);
            tag->tag10 = static_cast<u64>(static_cast<s64>(mode->xOffset)) |
                         (static_cast<u64>(static_cast<s64>(
                             static_cast<s16>(mode->flags))) << 24);
        }
    }

    if (renderMode != 0) {
        tag->tag30 = 0;
        tag->tag00 = 0x30000;
        tag->tag40 = 0;
        tag->tag50 = (static_cast<u64>(static_cast<s64>(mode->width - 1)) << 16) |
                     (static_cast<u64>(static_cast<s64>(mode->height - 1)) << 48);

        vif->field00 = 0x3003400000008001ULL;
        vif->field0C = widthScaled;
        vif->field30 = 0x200;
        vif->field34 = vifHeight << 4;
        vif->field20 = 0;
        vif->field24 = 0;

        u64* src = reinterpret_cast<u64*>(vif);
        u64* dst = reinterpret_cast<u64*>(vifCopy);
        for (s32 i = 0; i < 8; i++) {
            dst[i] = src[i];
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036fba0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void WaterLevel_SetDisplayMode(s32 displayType, s32 displayFlags) {
    WaterDisplayMode* mode = reinterpret_cast<WaterDisplayMode*>(gWaterLevel2_00488E88);
    s32 oldField64 = mode->field64;

    s32 newMode = 2;
    if (displayType == 2) {
        newMode = 3;
    } else if (displayType == 4) {
        newMode = 0x50;
        displayFlags = 0;
    }

    if (displayFlags == 1) {
        mode->field64 = 1;
        mode->field60 = 1;
        mode->field70 = 1;
    } else if (displayFlags == 0) {
        mode->field64 = 0;
        mode->field60 = 1;
        mode->field70 = 0;
    } else if (displayFlags < 4) {
        mode->field64 = 1;
        mode->field60 = 0;
        mode->field70 = 0;
    }

    if (mode->field68 != newMode || oldField64 != mode->field64) {
        mode->field68 = newMode;
        WaterLevel2Fn_00447670(0, static_cast<s16>(mode->field64),
                     static_cast<s16>(mode->field68),
                     static_cast<s16>(mode->field60));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370058);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void WaterLevel_InitialiseDisplay(s16 viewWidth, s16 viewHeight, u16 viewFlags,
                                  s16 width, s16 height, u16 formatFlags,
                                  u16 flags) {
    WaterDisplayMode* mode = reinterpret_cast<WaterDisplayMode*>(gWaterLevel2_00488E88);

    mode->field78 = 0;
    mode->field50 = viewWidth;
    mode->field52 = viewHeight;
    mode->field4E = static_cast<s16>(viewFlags);
    mode->width = width;
    mode->height = height;
    mode->field58 = static_cast<s16>(formatFlags);
    mode->flags = flags;
    mode->field74 = 3;

    s32 widthPlus63 = viewWidth + 0x3F;
    s32 blocksX = (widthPlus63 >= 0) ? widthPlus63 : viewWidth + 0x7E;
    blocksX >>= 6;

    s32 blocksY;
    if ((viewFlags & 2) == 0) {
        s32 heightPlus31 = viewHeight + 0x1F;
        s32 heightRounded = (heightPlus31 >= 0) ? heightPlus31 : viewHeight + 0x3E;
        blocksY = heightRounded >> 5;
    } else {
        s32 heightPlus63 = viewHeight + 0x3F;
        s32 heightRounded = (heightPlus63 >= 0) ? heightPlus63 : viewHeight + 0x7E;
        blocksY = heightRounded >> 6;
    }

    s16 blockCount = static_cast<s16>(blocksX * blocksY);
    mode->field42 = blockCount;
    mode->field40 = blockCount;

    s32 widthPlus63B = width + 0x3F;
    s32 blocksXB = (widthPlus63B >= 0) ? widthPlus63B : width + 0x7E;
    blocksXB >>= 6;

    s32 blocksYB;
    if ((formatFlags & 2) == 0) {
        s32 heightPlus31 = height + 0x1F;
        s32 heightRounded = (heightPlus31 >= 0) ? heightPlus31 : height + 0x3E;
        blocksYB = heightRounded >> 5;
    } else {
        s32 heightPlus63 = height + 0x3F;
        s32 heightRounded = (heightPlus63 >= 0) ? heightPlus63 : height + 0x7E;
        blocksYB = heightRounded >> 6;
    }
    mode->xOffset = static_cast<s16>(
        mode->field40 + static_cast<s16>(blocksXB * blocksYB));

    if (height > 0x120) {
        mode->field70 = 0;
    }
    mode->field6C = 0;
    mode->field48 = 2;
    WaterLevel_InitDisplayTags(mode);
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370160);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 WaterLevel2Fn_00370300(s32 cause) {
    if (cause == 2) {
        gWaterLevel2_006F4268 = 1;
        gWaterLevel2_00488EA0 = gWaterLevel2_00488EA0 + 1;
        for (s32 i = 0; i < 8; i++) {
            if (gWaterLevel2_006F4248[i] != NULL) {
                gWaterLevel2_006F4248[i](gWaterLevel2_007490B0[i]);
            }
        }
    } else {
        gWaterLevel2_006F4268 = 0;
    }
    __asm__ volatile("sync");
    __asm__ volatile("ei");
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370300);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (delay slot scheduling diff)
s32 GetVBlankCount(void) {
    return gWaterLevel2_00488EA0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_003703a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (delay slot scheduling diff)
void WaitVBlank(void) {
    do {
    } while (gWaterLevel2_006F4268 == 0);
    gWaterLevel2_006F4268 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_003703b8);
#endif

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_003703E8);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void RegisterVBlankCallback(void (*callback)(s32), s32 arg) {
    WaterLevel2Fn_0046d4a8();
    if (gWaterLevel2_006F4248[0] == NULL) {
        gWaterLevel2_006F4248[0] = callback;
        gWaterLevel2_007490B0[0] = arg;
    } else {
        for (s32 i = 1; i < 8; i++) {
            if (gWaterLevel2_006F4248[i] == NULL) {
                gWaterLevel2_006F4248[i] = callback;
                gWaterLevel2_007490B0[i] = arg;
                break;
            }
        }
    }
    WaterLevel2Fn_0046d4f8();
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_003703f0);
#endif

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00370478);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void WaterLevel_InitialiseDisplaySystem(s32 displayFlags, s32 displayType,
                                        s16 viewWidth, s16 viewHeight, s16 viewFlags,
                                        s16 width, s16 height, s16 formatFlags,
                                        s16 flags) {
    gWaterLevel2_006F4240 = 1;

    if (gWaterLevel2_00488E98 == 0) {
        WaterDisplayMode* mode = reinterpret_cast<WaterDisplayMode*>(
            reinterpret_cast<u32>(gWaterLevel2_006F41C0) | 0x20000000u);
        gWaterLevel2_00488E88 = reinterpret_cast<u8*>(mode);
        mode->field68 = -1;
        mode->field64 = -1;
        mode->field54 = 0;
        mode->field56 = 0;
        mode->field44 = 0;
    }

    WaterDisplayMode* mode = reinterpret_cast<WaterDisplayMode*>(gWaterLevel2_00488E88);
    if (displayFlags == 3) {
        mode->field7C = 1;
    } else {
        mode->field7C = 0;
    }

    WaterLevel_SetDisplayMode(displayType, displayFlags);

    if (gWaterLevel2_00488E98 == 0) {
        for (u32 i = 0; i < 0x1E; i++) {
            gWaterLevel2_00488E10[i] |= 0x20000000u;
        }
        WaterLevel2Fn_00447548();
        gWaterLevel2_006F4180.maxCount = 0;
        gWaterLevel2_006F4180.initCount = 1;
        gWaterLevel2_00488E9C = CreateSema(&gWaterLevel2_006F4180);
        gWaterLevel2_00488E90 = WaterLevel2Fn_002f46f8(2, (void*)WaterLevel2Fn_00370300, 0, 0);
        gWaterLevel2_00488E94 = WaterLevel2Fn_002f46f8(3, (void*)WaterLevel2Fn_00370300, 0, 0);
        gWaterLevel2_00488E98 = 1;
        gWaterLevel2_004CD5E0 = 0x50000;
    }

    WaterLevel_InitialiseDisplay(viewWidth, viewHeight, (u16)viewFlags, width, height,
                                 (u16)formatFlags, (u16)flags);
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370480);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (branch/register allocation diff)
s32 WaterLevel_ShutdownDisplaySystem(void) {
    if (gWaterLevel2_00488E90 < 0 || gWaterLevel2_00488E94 < 0) {
        return 0;
    }
    gWaterLevel2_00488E98 = 0;
    WaterLevel2Fn_002f4758(2, gWaterLevel2_00488E90);
    WaterLevel2Fn_002f4758(3, gWaterLevel2_00488E94);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370668);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void WaterLevel_FlipDisplay(void) {
    WaterDisplayMode* mode = reinterpret_cast<WaterDisplayMode*>(gWaterLevel2_00488E88);
    WaterDisplaySlot* slots = reinterpret_cast<WaterDisplaySlot*>(gWaterLevel2_00488E10);

    gWaterLevel2_00488E8C++;
    s32 renderMode = mode->field74;
    mode->field44 ^= 1;

    u64 csr = *(volatile u64*)0x12001000ULL;
    u32 fieldBit = (u32)((csr >> 13) & 1);

    if (gWaterLevel2_006F4240 == 0) {
        *(volatile u64*)0x12000000ULL = mode->tag00;
        *(volatile u64*)0x12000020ULL = mode->tag08;
        *(volatile u64*)0x12000080ULL = mode->tag10;
        *(volatile u64*)0x120000A0ULL = mode->tag18;
        *(volatile u64*)0x12000070ULL = (mode->field44 == 0) ? mode->tag20 : mode->tag28;
        *(volatile u64*)0x12000090ULL = (mode->field44 == 0) ? mode->tag30 : mode->tag38;
    } else {
        *(volatile u64*)0x12000000ULL = 4;
        gWaterLevel2_006F4240 = 0;
    }

    WaterDisplaySlot* slot = &slots[mode->field44];
    WaterDmaPacket* packet = (WaterDmaPacket*)slot->packet;
    packet->chain80 = gWaterLevel2_004CD5E0;

    if (mode->field48 != 0) {
        if (mode->field44 == 0) {
            WaterLevel2Fn_0036f6e0((WaterDmaSetup*)slots[0].packet,
                         mode->field42, mode->field58,
                         mode->width, mode->height, mode->xOffset, (s16)mode->flags);
            WaterLevel_InitDmaPacket(reinterpret_cast<WaterDmaPacket*>(slots[0].packet));
        } else {
            WaterLevel2Fn_0036f6e0((WaterDmaSetup*)slots[1].packet,
                         mode->field40, mode->field58,
                         mode->width, mode->height, mode->xOffset, (s16)mode->flags);
            WaterLevel_InitDmaPacket(reinterpret_cast<WaterDmaPacket*>(slots[1].packet));
        }
        WaterLevel_InitVifPacket(mode);
        WaterLevel_UpdateVifPacket(mode, renderMode);
        mode->field48--;
    }

    s32 widthHalf = (s32)((u32)(u16)mode->width << 16) >> 17;
    s32 heightHalf = (s32)((u32)(u16)mode->height << 16) >> 17;
    u64 displayWindow = ((u64)(s64)(0x800 - widthHalf) << 4) |
                        ((u64)(s64)(0x800 - heightHalf) << 36);
    if (mode->field70 != 0 && fieldBit == 0) {
        displayWindow += (u64)8 << 32;
    }
    WaterDmaPacket* displayPacket = reinterpret_cast<WaterDmaPacket*>(slot->packet);
    displayPacket->chain30 = displayWindow;
    displayPacket->slotC0 = displayPacket->chain30;

    if (mode->field6C == 0) {
        WaterDisplaySlot* current = &slots[mode->field44];
        WaterVifPacket* vif = (WaterVifPacket*)current->vifData;
        WaterVifPacket* vifCopy = (WaterVifPacket*)current->vifDataCopy;
        WaterDmaTagPacket* tag = (WaterDmaTagPacket*)current->dmaTag;

        s32 value;
        if (mode->height == mode->field52) {
            value = 0;
        } else {
            value = 3;
            if (mode->field64 != 0 && fieldBit == 0) {
                value = 0xC;
            }
        }
        vif->field34 = value;
        vif->field54 = value + (s32)mode->field52 * 0x10;
        vifCopy->field34 = value;
        vifCopy->field54 = value + (s32)mode->field52 * 0x10;
        tag->tag60 = 0x100000261ULL;

        if (renderMode == 0) {
            WaterLevel2Fn_002722c8(current->chain3Addr, (s32)current->chain3Tag);
        } else {
            WaterLevel2Fn_002722c8(current->chain1Addr, (s32)current->chain1Tag);
        }
    } else {
        WaterDisplaySlot* current = &slots[mode->field44];
        if (renderMode == 0) {
            WaterLevel2Fn_002722c8(current->chain4Addr, (s32)current->chain4Tag);
        } else {
            WaterLevel2Fn_002722c8(current->chain2Addr, (s32)current->chain2Tag);
        }
    }

    WaterLevel2Fn_00317900();
    WaterLevel2Fn_002721f8();
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_003706c8);
#endif

#ifdef NON_MATCHING
extern "C" void WaterLevel_SetDisplayModeState(u32 value) __asm__("FUN_00370af0");
extern "C" void WaterLevel_SetDisplayModeState(u32 value) {
    WaterDisplayMode* mode = reinterpret_cast<WaterDisplayMode*>(gWaterLevel2_00488E88);
    mode->field74 = value;
    mode->field48 = 2;
}
#else
extern "C" void WaterLevel_SetDisplayModeState(u32 param) {
    *(s32*)(gWaterLevel2_00488E88 + 0x74) = param;
    *(s32*)(gWaterLevel2_00488E88 + 0x48) = 2;
}
#endif

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00370B10);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register allocation diff)
s16 WaterLevel_GetCurrentDisplayXOffset(void) {
    WaterDisplayMode* mode = reinterpret_cast<WaterDisplayMode*>(gWaterLevel2_00488E88);
    return (mode->field44 == 0) ? mode->field40 : mode->field42;
}

// Logic-verified against ee-gcc2.95.3 (register allocation diff)
u32 WaterLevel_GetNextDisplayBufferBase(void) {
    WaterDisplayMode* mode = reinterpret_cast<WaterDisplayMode*>(gWaterLevel2_00488E88);
    u64 displayBuffer = (mode->field44 == 0) ? mode->tag28 : mode->tag20;
    return static_cast<u32>(displayBuffer) & 0x1FF;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370b18);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370b38);
#endif

#ifdef NON_MATCHING
s16 WaterLevel_GetDisplayXOffset(void) __asm__("FUN_00370b60");
s16 WaterLevel_GetDisplayXOffset(void) {
    WaterDisplayMode* mode = reinterpret_cast<WaterDisplayMode*>(gWaterLevel2_00488E88);
    return mode->xOffset;
}

s16 WaterLevel_GetDisplayWidth(void) __asm__("FUN_00370b70");
s16 WaterLevel_GetDisplayWidth(void) {
    WaterDisplayMode* mode = reinterpret_cast<WaterDisplayMode*>(gWaterLevel2_00488E88);
    return mode->width;
}

s16 WaterLevel_GetDisplayHeight(void) __asm__("FUN_00370b80");
s16 WaterLevel_GetDisplayHeight(void) {
    WaterDisplayMode* mode = reinterpret_cast<WaterDisplayMode*>(gWaterLevel2_00488E88);
    return mode->height;
}
#else
extern "C" s16 WaterLevel_GetDisplayXOffset(void) {
    return *(s16*)(gWaterLevel2_00488E88 + 0x4C);
}

extern "C" s16 WaterLevel_GetDisplayWidth(void) {
    return *(s16*)(gWaterLevel2_00488E88 + 0x5A);
}

extern "C" s16 WaterLevel_GetDisplayHeight(void) {
    return *(s16*)(gWaterLevel2_00488E88 + 0x5C);
}
#endif

#ifdef NON_MATCHING
s16 WaterLevel_GetDisplayField58(void) __asm__("FUN_00370b90");
s16 WaterLevel_GetDisplayField58(void) {
    WaterDisplayMode* mode = reinterpret_cast<WaterDisplayMode*>(gWaterLevel2_00488E88);
    return mode->field58;
}

s16 WaterLevel_GetDisplayFlags(void) __asm__("FUN_00370ba0");
s16 WaterLevel_GetDisplayFlags(void) {
    WaterDisplayMode* mode = reinterpret_cast<WaterDisplayMode*>(gWaterLevel2_00488E88);
    return static_cast<s16>(mode->flags);
}
#else
extern "C" s16 WaterLevel_GetDisplayField58(void) {
    return *(s16*)(gWaterLevel2_00488E88 + 0x58);
}

extern "C" s16 WaterLevel_GetDisplayFlags(void) {
    return *(s16*)(gWaterLevel2_00488E88 + 0x5E);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 WaterLevel_GetDisplayVertexCount(void) {
    WaterDisplayMode* mode = reinterpret_cast<WaterDisplayMode*>(gWaterLevel2_00488E88);

    s32 widthRounded = mode->width + 0x3F;
    s32 blocksX = (widthRounded >= 0) ? widthRounded : mode->width + 0x7E;
    blocksX >>= 6;

    s32 blocksY;
    if ((mode->flags & 2) == 0) {
        s32 heightRounded = mode->height + 0x1F;
        s32 t = (heightRounded >= 0) ? heightRounded : mode->height + 0x3E;
        blocksY = (t << 11) >> 16;
    } else {
        s32 heightRounded = mode->height + 0x3F;
        s32 t = (heightRounded >= 0) ? heightRounded : mode->height + 0x7E;
        blocksY = t >> 6;
    }

    return static_cast<s32>(mode->xOffset) + static_cast<s16>(blocksX * blocksY);
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370bb0);
#endif

#ifdef NON_MATCHING
void WaterLevel_SetDisplayParams(s16 field54, s16 field56) __asm__("FUN_00370c38");
void WaterLevel_SetDisplayParams(s16 field54, s16 field56) {
    WaterDisplayMode* mode = reinterpret_cast<WaterDisplayMode*>(gWaterLevel2_00488E88);
    mode->field54 = field54;
    mode->field56 = field56;
    WaterLevel_InitDisplayTags(mode);
}
#else
extern "C" void WaterLevel_SetDisplayParams(s16 param_1, s16 param_2) {
    *(s16*)(gWaterLevel2_00488E88 + 0x54) = param_1;
    *(s16*)(gWaterLevel2_00488E88 + 0x56) = param_2;
    WaterLevel_InitDisplayTags(reinterpret_cast<WaterDisplayMode*>(gWaterLevel2_00488E88));
}
#endif

__asm__("nop\nnop\n");

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00370C70);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00370C80);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00370C90);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00370CA0);

#ifdef NON_MATCHING
// CRestart::Initialise (logic-verified against SLUS_215.90)
void CRestart_Initialise(void) {
    CVector4 zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    zero.pad = 0.0f;

    for (u16 i = 0; i < NUM_RESTART_POINTS; i++) {
        gWaterLevel2_006F42D0[i] = zero;
        gWaterLevel2_007490D0[i] = 0.0f;
    }
    for (u16 i = 0; i < NUM_RESTART_POINTS; i++) {
        gWaterLevel2_006F4350[i] = zero;
        gWaterLevel2_007490F0[i] = 0.0f;
    }

    gWaterLevel2_004CD3BC = 1;
    gWaterLevel2_004CD5EC = 0;
    gWaterLevel2_004CD5EE = 0;
    gWaterLevel2_004CD5F0 = 0;
    gWaterLevel2_004CD3BB = 1;
    gWaterLevel2_004CD3B8 = 0;
    gWaterLevel2_004CD3B9 = 0;
    gWaterLevel2_006F43D0[1] = 0.0f;
    gWaterLevel2_006F43D0[2] = 0.0f;
    gWaterLevel2_004CD5E8 = 0.0f;
    gWaterLevel2_006F43D0[0] = 0.0f;
    gWaterLevel2_006F43D0[3] = 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370db0);
#endif

#ifdef NON_MATCHING
// CRestart::AddHospitalRestartPoint (logic-verified against SLUS_215.90)
void CRestart_AddHospitalRestartPoint(const CVector4& pos, f32 heading) {
    gWaterLevel2_006F42D0[gWaterLevel2_004CD5EC] = pos;
    gWaterLevel2_007490D0[gWaterLevel2_004CD5EC] = heading;
    gWaterLevel2_004CD5EC = gWaterLevel2_004CD5EC + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370ef0);
#endif

#ifdef NON_MATCHING
// CRestart::AddPoliceRestartPoint (logic-verified against SLUS_215.90)
void CRestart_AddPoliceRestartPoint(const CVector4& pos, f32 heading) {
    gWaterLevel2_006F4350[gWaterLevel2_004CD5EE] = pos;
    gWaterLevel2_007490F0[gWaterLevel2_004CD5EE] = heading;
    gWaterLevel2_004CD5EE = gWaterLevel2_004CD5EE + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370f50);
#endif

#ifdef NON_MATCHING
// CRestart::FindClosestHospitalRestartPoint (logic-verified against SLUS_215.90)
void CRestart_FindClosestHospitalRestartPoint(const CVectorPad* pos,
                                              CVectorPad* outPos, f32* outHeading) {
    s32 zone = CTheZones_GetLevelFromPosition(TheZones, pos);

    if (gWaterLevel2_004CD5F0 != 0) {
        outPos->x = gWaterLevel2_006F43D0[0];
        outPos->y = gWaterLevel2_006F43D0[1];
        outPos->z = gWaterLevel2_006F43D0[2];
        outPos->pad = gWaterLevel2_006F43D0[3];
        *outHeading = gWaterLevel2_004CD5E8;
        gWaterLevel2_004CD5F0 = 0;
        return;
    }

    f32 bestDist = 16000000.0f;
    u16 bestIndex = NUM_RESTART_POINTS;
    if (gWaterLevel2_004CD5EC != 0) {
        for (u16 i = 0; i < gWaterLevel2_004CD5EC; i++) {
            s32 sampleZone = CTheZones_GetLevelFromPosition(TheZones, &gWaterLevel2_006F42D0[i]);
            bool matches;
            if (gWaterLevel2_004CD3B8 == 0) {
                matches = (sampleZone == zone) || (zone == 0);
            } else {
                matches = (sampleZone == static_cast<s32>(gWaterLevel2_004CD3B8));
            }
            if (matches) {
                f32 dx = pos->x - gWaterLevel2_006F42D0[i].x;
                f32 dy = pos->y - gWaterLevel2_006F42D0[i].y;
                f32 dz = pos->z - gWaterLevel2_006F42D0[i].z;
                f32 dist = dx * dx + dy * dy + dz * dz;
                if (dist < bestDist) {
                    bestDist = dist;
                    bestIndex = i;
                }
            }
        }
    }

    if (bestIndex == NUM_RESTART_POINTS) {
        if (gWaterLevel2_004CD5EC != 0) {
            for (u16 i = 0; i < gWaterLevel2_004CD5EC; i++) {
                f32 dx = pos->x - gWaterLevel2_006F42D0[i].x;
                f32 dy = pos->y - gWaterLevel2_006F42D0[i].y;
                f32 dz = pos->z - gWaterLevel2_006F42D0[i].z;
                f32 dist = dx * dx + dy * dy + dz * dz;
                if (dist < bestDist) {
                    bestDist = dist;
                    bestIndex = i;
                }
            }
        }
        if (bestIndex == NUM_RESTART_POINTS) {
            CVector pathPos;
            pathPos.x = pos->x;
            pathPos.y = pos->y;
            pathPos.z = pos->z;
            s32 nodeIdx = FindNodeClosestToCoors(999999.9f, gThePaths, &pathPos,
                                       1, 0, 0, 0, 0, 0);
            CPathNode* node = &gThePaths->m_pathNodes[nodeIdx];
            outPos->x = node->GetX();
            outPos->y = node->GetY();
            outPos->z = node->GetZ();
            outPos->pad = pos->pad;
            *outHeading = 0.0f;
            return;
        }
    }

    outPos->x = gWaterLevel2_006F42D0[bestIndex].x;
    outPos->y = gWaterLevel2_006F42D0[bestIndex].y;
    outPos->z = gWaterLevel2_006F42D0[bestIndex].z;
    outPos->pad = gWaterLevel2_006F42D0[bestIndex].pad;
    *outHeading = gWaterLevel2_007490D0[bestIndex];
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370fb0);
#endif

#ifdef NON_MATCHING
// CRestart::FindClosestPoliceRestartPoint (logic-verified against SLUS_215.90)
void CRestart_FindClosestPoliceRestartPoint(const CVectorPad* pos,
                                             CVectorPad* outPos, f32* outHeading) {
    s32 zone = CTheZones_GetLevelFromPosition(TheZones, pos);

    if (gWaterLevel2_004CD5F0 != 0) {
        outPos->x = gWaterLevel2_006F43D0[0];
        outPos->y = gWaterLevel2_006F43D0[1];
        outPos->z = gWaterLevel2_006F43D0[2];
        outPos->pad = gWaterLevel2_006F43D0[3];
        *outHeading = gWaterLevel2_004CD5E8;
        gWaterLevel2_004CD5F0 = 0;
        return;
    }

    f32 bestDist = 16000000.0f;
    u16 bestIndex = NUM_RESTART_POINTS;
    if (gWaterLevel2_004CD5EE != 0) {
        for (u16 i = 0; i < gWaterLevel2_004CD5EE; i++) {
            s32 sampleZone = CTheZones_GetLevelFromPosition(TheZones, &gWaterLevel2_006F4350[i]);
            s32 targetZone = (gWaterLevel2_004CD3B9 != 0)
                                 ? static_cast<s32>(gWaterLevel2_004CD3B9)
                                 : zone;
            if (sampleZone == targetZone) {
                f32 dx = pos->x - gWaterLevel2_006F4350[i].x;
                f32 dy = pos->y - gWaterLevel2_006F4350[i].y;
                f32 dz = pos->z - gWaterLevel2_006F4350[i].z;
                f32 dist = dx * dx + dy * dy + dz * dz;
                if (dist < bestDist) {
                    bestDist = dist;
                    bestIndex = i;
                }
            }
        }
    }

    if (bestIndex == NUM_RESTART_POINTS) {
        if (gWaterLevel2_004CD5EE != 0) {
            for (u16 i = 0; i < gWaterLevel2_004CD5EE; i++) {
                f32 dx = pos->x - gWaterLevel2_006F4350[i].x;
                f32 dy = pos->y - gWaterLevel2_006F4350[i].y;
                f32 dz = pos->z - gWaterLevel2_006F4350[i].z;
                f32 dist = dx * dx + dy * dy + dz * dz;
                if (dist < bestDist) {
                    bestDist = dist;
                    bestIndex = i;
                }
            }
        }
        if (bestIndex == NUM_RESTART_POINTS) {
            CVector pathPos;
            pathPos.x = pos->x;
            pathPos.y = pos->y;
            pathPos.z = pos->z;
            s32 nodeIdx = FindNodeClosestToCoors(999999.9f, gThePaths, &pathPos,
                                       1, 0, 0, 0, 0, 0);
            CPathNode* node = &gThePaths->m_pathNodes[nodeIdx];
            outPos->x = node->GetX();
            outPos->y = node->GetY();
            outPos->z = node->GetZ();
            outPos->pad = pos->pad;
            *outHeading = 0.0f;
            return;
        }
    }

    outPos->x = gWaterLevel2_006F4350[bestIndex].x;
    outPos->y = gWaterLevel2_006F4350[bestIndex].y;
    outPos->z = gWaterLevel2_006F4350[bestIndex].z;
    outPos->pad = gWaterLevel2_006F4350[bestIndex].pad;
    *outHeading = gWaterLevel2_007490F0[bestIndex];
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00371370);
#endif

#ifdef NON_MATCHING
extern "C" void SetWaterColorAndLevel(f32 level, const f32* color) __asm__("FUN_00371730");
extern "C" void SetWaterColorAndLevel(f32 level, const f32* color) {
    gWaterLevel2_006F43D0[0] = color[0];
    gWaterLevel2_006F43D0[1] = color[1];
    gWaterLevel2_006F43D0[2] = color[2];
    gWaterLevel2_006F43D0[3] = color[3];
    gWaterLevel2_004CD5E8 = level;
    gWaterLevel2_004CD5F0 = 1;
}
#else
extern "C" void SetWaterColorAndLevel(f32 param_1, f32* param_2) {
    gWaterLevel2_006F43D0[0] = param_2[0];
    gWaterLevel2_006F43D0[1] = param_2[1];
    gWaterLevel2_006F43D0[2] = param_2[2];
    gWaterLevel2_006F43D0[3] = param_2[3];
    gWaterLevel2_004CD5E8 = param_1;
    gWaterLevel2_004CD5F0 = 1;
}
#endif

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00371770);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (loop counter/scheduling diff)
extern "C" void WaterLevel2Fn_00371780(s32 param_1, s32 param_2) {
    if (param_2 == 0xFFFF && param_1 != 0) {
        for (s32 i = 0; i < 8; i++) {
            __asm__("nop\n\tnop\n\tnop\n\tnop");
        }
        for (s32 i = 0; i < 8; i++) {
            __asm__("nop\n\tnop\n\tnop\n\tnop");
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00371780);
#endif

#ifdef NON_MATCHING
extern "C" void FlushVuPipeline(void) __asm__("FUN_003717e8");
extern "C" void FlushVuPipeline(void) {
    WaterLevel2Fn_00371780(1, 0xFFFF);
}
#else
extern "C" void FlushVuPipeline(void) {
    WaterLevel2Fn_00371780(1, 0xFFFF);
}
#endif

#ifdef NON_MATCHING
// Builds three VU1 microcode upload packet lists (logic-verified against SLUS_215.90)
WaterRenderMeshSet* Renderer_CreateVuCodePacketSet(
    WaterRenderMeshSet* result,
    void* codeAStart, void* codeAEnd,
    void* codeBStart, void* codeBEnd,
    void* codeCStart, void* codeCEnd) {
    u32 vuAddrA = (reinterpret_cast<u32>(gWaterLevel2_002AC920) -
                   reinterpret_cast<u32>(WaterLevel2Fn_002AC130)) >> 3;
    u32 vuAddrB = (reinterpret_cast<u32>(gWaterLevel2_002ACD68) -
                   reinterpret_cast<u32>(WaterLevel2Fn_002AC130)) >> 3;
    u32 vuAddrC = (reinterpret_cast<u32>(gWaterLevel2_002AD570) -
                   reinterpret_cast<u32>(WaterLevel2Fn_002AC130)) >> 3;

    result->mesh[0] = static_cast<WaterRenderMesh*>(
        WaterLevel2Fn_001ec3a8(AllocMemory(8), codeAStart, codeAEnd, vuAddrA, 0));
    result->mesh[1] = static_cast<WaterRenderMesh*>(
        WaterLevel2Fn_001ec3a8(AllocMemory(8), codeBStart, codeBEnd, vuAddrB, 0));
    result->mesh[2] = static_cast<WaterRenderMesh*>(
        WaterLevel2Fn_001ec3a8(AllocMemory(8), codeCStart, codeCEnd, vuAddrC, 0));
    result->m_totalSize =
        result->mesh[0]->m_size + result->mesh[1]->m_size + result->mesh[2]->m_size;
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00371808);
#endif

#ifdef NON_MATCHING
// WellBufferMe (logic-verified against SLUS_215.90)
void WellBufferMe(f32 Target, f32 MaxSpeed, f32 Acceleration,
                  f32* CurrentValue, f32* CurrentSpeed, s32 IsAngle) {
    f32 Delta = Target - *CurrentValue;
    if (IsAngle == 1) {
        Delta = NormaliseAngle(Delta);
    }
    f32 TargetSpeed = Delta * MaxSpeed;

    f32 SpeedDiff = TargetSpeed - *CurrentSpeed;
    if (0.0f < SpeedDiff) {
        *CurrentSpeed = *CurrentSpeed
                      + Acceleration * __builtin_fabsf(SpeedDiff) * CTimer::ms_fTimeStep;
    } else {
        *CurrentSpeed = *CurrentSpeed
                      - Acceleration * __builtin_fabsf(SpeedDiff) * CTimer::ms_fTimeStep;
    }

    if (TargetSpeed < 0.0f) {
        if (*CurrentSpeed < TargetSpeed) {
            *CurrentSpeed = TargetSpeed;
        }
    } else {
        if (0.0f < TargetSpeed && TargetSpeed < *CurrentSpeed) {
            *CurrentSpeed = TargetSpeed;
        }
    }

    f32 TimeStep = CTimer::ms_fTimeStep;
    if (TimeStep > 10.0f) {
        TimeStep = 10.0f;
    }
    *CurrentValue = *CurrentValue + *CurrentSpeed * TimeStep;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00371938);
#endif

#ifdef NON_MATCHING
extern "C" void NormaliseAnglePtr(f32* angle) __asm__("FUN_00371a68");
extern "C" void NormaliseAnglePtr(f32* angle) {
    *angle = NormaliseAngle(*angle);
}
#else
extern "C" void NormaliseAnglePtr(f32* param_1) {
    *param_1 = NormaliseAngle(*param_1);
}
#endif

__asm__(".balign 8\n");

#ifdef NON_MATCHING
// CCamera::AvoidTheGeometry (logic-verified against SLUS_215.90)
void CCamera_AvoidTheGeometry(f32 FOV, CCamera* cam, const CVectorPad* Source,
                              const CVectorPad* TargetPos, CVectorPad* NewSource) {
    CVectorPad vDist = *TargetPos - *Source;
    cam->m_vecClearGeometryVec = CVectorPad(0.0f, 0.0f, 0.0f);

    f32 fDist = vDist.Magnitude();
    f32 fDistOnGround = vDist.Magnitude2D();

    f32 Beta;
    if (vDist.x == 0.0f && vDist.y == 0.0f) {
        Beta = CamATan2(cam->m_matrix.up.y, cam->m_matrix.up.x);
    } else {
        Beta = CamATan2(vDist.y, vDist.x);
    }
    if (Beta < 0.0f) {
        Beta += 6.2831855f;
    }

    f32 Alpha = 0.0f;
    if (fDistOnGround != 0.0f || vDist.z != 0.0f) {
        Alpha = CamATan2(vDist.z, fDistOnGround);
        if (Alpha < 0.0f) {
            Alpha += 6.2831855f;
        }
    }

    f32 cosBeta = Cos(Beta);
    f32 cosAlpha = Cos(Alpha);
    f32 frontX = cosBeta * cosAlpha;
    f32 sinBeta = Sin(Beta);
    f32 cosAlpha2 = Cos(Alpha);
    f32 frontY = sinBeta * cosAlpha2;
    f32 frontZ = Sin(Alpha);

    CVectorPad Front(frontX, frontY, frontZ);
    *NewSource = *TargetPos - Front * fDist;
    Front.Normalise();

    CColPoint colPoint;
    CEntity* hitEntity = NULL;
    CWorld_pIgnoreEntity = static_cast<CEntity*>(cam->m_pTargetEntity);
    if (CWorld_ProcessLineOfSight(TargetPos, NewSource, &colPoint, &hitEntity,
                                  1, 0, 0, 1, 0, 0, 1, 0, 0) != 0) {
        *NewSource = colPoint.m_vecPosition;
    }
    CWorld_pIgnoreEntity = NULL;

    f32 targetDist = (*TargetPos - *NewSource).Magnitude();
    if (FindPlayerPed() != NULL) {
        f32 d = targetDist - 0.5f;
        f32 nearClip = RwCameraGetNearClipPlane(Scene_camera);
        if (d < nearClip) {
            RwCameraSetNearClipPlane(d < 0.15f ? 0.15f : d, Scene_camera);
        }
    }

    f32 tanHalfFov = Tan(FOV * 0.008726647f);
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    MenuPrefs_GetWidescreen(gpMenuPrefs);
    f32 viewPlaneWidth = tanHalfFov * (gWaterLevel2_00488EC4 * CDraw_ms_fAspectRatio);
    f32 near = RwCameraGetNearClipPlane(Scene_camera);
    f32 radius = near * viewPlaneWidth;
    CVectorPad center = *NewSource + Front * near;

    if (CWorld_TestSphereAgainstWorld(radius, &center, NULL, 1, 0, 0, 1, 0, 1) != 0) {
        CVectorPad camToCol = gTempColPoint.m_vecPosition - *NewSource;
        CVectorPad centerToCol = gTempColPoint.m_vecPosition - center;
        f32 frontDist = DotProduct(camToCol, Front);

        if (frontDist > 0.15f && frontDist < 0.9f) {
            f32 nearClip2 = RwCameraGetNearClipPlane(Scene_camera);
            if (frontDist < nearClip2) {
                RwCameraSetNearClipPlane(frontDist, Scene_camera);
            }
        } else if (frontDist < 0.15f) {
            RwCameraSetNearClipPlane(0.15f, Scene_camera);
        }

        f32 colDepth = radius - centerToCol.Magnitude();
        centerToCol.Normalise();

        CVectorPad Normal = gTempColPoint.m_vecNormal;
        Normal.Normalise();
        if (DotProduct(Normal, centerToCol * -1.0f) < 0.0f) {
            Normal *= -1.0f;
        }
        f32 distToMove = DotProduct(centerToCol * -colDepth, Normal);
        cam->m_vecClearGeometryVec = Normal * distToMove;

        CEntity* target = static_cast<CEntity*>(cam->m_pTargetEntity);
        if (target != NULL && target->IsPed() && RwCameraGetNearClipPlane(Scene_camera) < 0.3f) {
            f32 dir = DotProduct(Normal, target->m_matrix.up);
            if (dir < 0.0f) {
                if (cam->m_fAvoidTheGeometryProbsTimer < 0.0f) {
                    cam->m_fAvoidTheGeometryProbsTimer = 0.0f;
                }
                cam->m_fAvoidTheGeometryProbsTimer += CTimer::ms_fTimeStep;
            } else if (dir > 0.5f) {
                if (cam->m_fAvoidTheGeometryProbsTimer > 0.0f) {
                    cam->m_fAvoidTheGeometryProbsTimer = 0.0f;
                }
                cam->m_fAvoidTheGeometryProbsTimer -= CTimer::ms_fTimeStep;
            }
        }
    }

    f32 damp = Pow(gWaterLevel2_00488EC0, CTimer::ms_fTimeStep);
    cam->m_fAvoidTheGeometryProbsTimer *= damp;
    WellBufferMe(1.0f, 0.2f, 0.05f, &gWaterLevel2_00488EB8, &gWaterLevel2_00488EBC, 0);
    cam->m_vecClearGeometryVec = cam->m_vecClearGeometryVec * gWaterLevel2_00488EB8;
    cam->m_bMoveCamToAvoidGeom = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00371a98);
#endif

#ifdef NON_MATCHING
extern "C" bool IsSpecialZoomVehicleModel(u32 modelIndex) __asm__("FUN_00372440");
bool IsSpecialZoomVehicleModel(u32 modelIndex) {
    return modelIndex == 0xAD;
}
#else
extern "C" bool IsSpecialZoomVehicleModel(u32 param) {
    return param == 0xAD;
}
#endif

__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CCamera::CamControl)
void CCamera::CamControl(void) {
    CCamera* cam = this;
    const s32 prevMode = cam->Cams[cam->ActiveCam].Mode;
    bool switchByJumpCut = false;
    bool stairs = false;
    bool boatTarget = false;
    bool stopArrestCam = false;
    bool canUseObbeCam = true;
    bool useWeaponMode = false;
    bool jumpCutTo1stPrs = false;
    bool switchedFromObbe = false;
    f32 closeInCarHeightTarget = 0.0f;
    f32 closeInPedHeightTarget = 0.0f;
    s16 transitionMode = 0;
    s32 enableFirstPerson = 0;
    CEntity* refEntity = NULL;
    CVectorPad zeroVec(0.0f, 0.0f, 0.0f);
    CColPoint colPoint;
    s32 foundGround = 0;
    s32 foundGround2 = 0;
    CEntity* hitEntity = NULL;
    CPed* player = NULL;
    CEntity* target = NULL;

    cam->m_bObbeCinematicPedCamOn = 0;
    cam->m_bObbeCinematicCarCamOn = 0;
    cam->m_bUseTransitionBeta = 0;
    cam->m_bUseSpecialFovTrain = 0;
    cam->m_bJustCameOutOfGarage = 0;
    cam->m_bTargetJustCameOffTrain = 0;
    cam->m_bInATunnelAndABigVehicle = 0;
    cam->m_bJustJumpedOutOf1stPersonBecauseOfTarget = 0;
    gWaterLevel2_00488F70 = 0;

    if (cam->Cams[cam->ActiveCam].CamTargetEntity == NULL && cam->m_pTargetEntity == NULL) {
        cam->m_pTargetEntity = gPlayers[PlayerInFocus].m_pPed;
    }

    cam->m_iZoneCullFrameNumWereAt++;
    if (cam->m_iZoneCullFrameNumWereAt > 6) {
        cam->m_iZoneCullFrameNumWereAt = 1;
    }
    cam->m_bCullZoneChecksOn = (cam->m_iZoneCullFrameNumWereAt == 6);
    if (cam->m_bCullZoneChecksOn == 1 || cam->m_bRestoreByJumpCut != 0) {
        cam->m_bFailedCullZoneTestPreviously = (WaterLevel2Fn_0040d3e0() != 0);
    }
    if (cam->m_bLookingAtPlayer == 1) {
        CPad* pad = CPad::GetPad(0);
        pad->DisablePlayerControls &= 0xFFFE;
        player = FindPlayerPed();
        player->m_bIsVisible = true;
    }

    if (m_UserPause == 0 && m_CodePause == 0 && cam->m_bIdleOn == 0) {
        if (cam->m_bTargetJustBeenOnTrain == 1) {
            target = static_cast<CEntity*>(cam->m_pTargetEntity);
            bool notTrain = true;
            if (target->IsVehicle()) {
                notTrain = (static_cast<CVehicle*>(target)->m_vehType != 3);
            }
            if (notTrain) {
                CCamera_Restore(cam);
                cam->m_bTargetJustBeenOnTrain = 0;
                cam->m_bTargetJustCameOffTrain = 1;
                WaterLevel2Fn_0037c800(cam);
            }
        }
        player = FindPlayerPed();
        if (player->m_nPedState == 0x32 || FindPlayerPed()->m_nLastPedState == 0x32) {
            gWaterLevel2_006F43E0 = 0xB;
            cam->m_pTargetEntity = FindPlayerPed();
        } else {
            target = static_cast<CEntity*>(cam->m_pTargetEntity);
            if (target->IsVehicle()) {
                CVehicle* vehicle = static_cast<CVehicle*>(target);
                if (vehicle->m_vehType == 1 || vehicle->m_vehType == 2) {
                    boatTarget = (target->m_nModelIndex != 0x116);
                }

                CPad* pad = CPad::GetPad(0);
                if (WaterLevel2Fn_00286220(pad) != 0 && cam->m_bFreezePedZoomSwitch == 0 &&
                    (cam->m_bLookingAtPlayer == 1 || cam->WhoIsInControlOfTheCamera == 3) &&
                    cam->m_WideScreenOn == 0) {
                    f32 zoom = cam->CarZoomIndicator - 1.0f;
                    cam->CarZoomIndicator = zoom;
                    if (zoom == 4.0f) {
                        cam->CarZoomIndicator = zoom - 1.0f;
                    }
                    if (cam->CarZoomIndicator == 1.0f && IsSpecialZoomVehicleModel(target->m_nModelIndex)) {
                        cam->CarZoomIndicator = cam->CarZoomIndicator - 1.0f;
                    }
                }
                pad = CPad::GetPad(0);
                if (WaterLevel2Fn_00286290(pad) != 0 && cam->m_bFreezePedZoomSwitch == 0 &&
                    (cam->m_bLookingAtPlayer == 1 || cam->WhoIsInControlOfTheCamera == 3) &&
                    cam->m_WideScreenOn == 0) {
                    f32 zoom = cam->CarZoomIndicator + 1.0f;
                    cam->CarZoomIndicator = zoom;
                    if (zoom == 4.0f) {
                        cam->CarZoomIndicator = zoom + 1.0f;
                    }
                }

                if (cam->m_bFailedCullZoneTestPreviously == 0) {
                    if (cam->CarZoomIndicator > 5.0f) {
                        cam->CarZoomIndicator = 0.0f;
                    } else if (cam->CarZoomIndicator < 0.0f) {
                        cam->CarZoomIndicator = 5.0f;
                    }
                } else if (cam->CarZoomIndicator != 4.0f && cam->CarZoomIndicator != 0.0f) {
                    gWaterLevel2_006F43E0 = 0x12;
                }

                s32 vehType = vehicle->m_vehType;
                if (vehType >= 1 && vehType < 3 && target->m_nModelIndex == 0x116) {
                    vehType = 0;
                }
                if (vehType >= 4 && vehType < 6) {
                    vehType = 0;
                }
                if (vehType >= 8 && vehType < 10) {
                    vehType = 6;
                }

                if (vehType == 0 || vehType == 6) {
                    CCullZone* stairsZone = NULL;
                    if (vehType == 6) {
                        if (WaterLevel2Fn_0040d3f0() != 0) {
                            stairsZone = WaterLevel2Fn_0040d130();
                            stairs = (stairsZone != NULL);
                        }
                    }

                    CVectorPad targetPos = target->m_matrix.pos;
                    bool inGarageCamZone = false;
                    if (WaterLevel2Fn_0025d5c8(&targetPos) != 0) {
                        inGarageCamZone = true;
                    } else if (stairs) {
                        inGarageCamZone = true;
                    }

                    if (inGarageCamZone) {
                        CGarage* garage = cam->pToGarageWeAreIn;
                        bool doFixedSetup = false;
                        if (cam->m_bGarageFixedCamPositionSet == 0 && cam->m_bLookingAtPlayer == 1) {
                            doFixedSetup = true;
                        } else if (cam->WhoIsInControlOfTheCamera == 3) {
                            doFixedSetup = true;
                        }

                        if (doFixedSetup && (garage != NULL || stairsZone != NULL)) {
                            s32 whichDoor = 1;
                            CVectorPad doorPos1(0.0f, 0.0f, 0.0f);
                            CVectorPad doorPos2(0.0f, 0.0f, 0.0f);
                            CVectorPad garageCenter(0.0f, 0.0f, 0.0f);

                            if (garage == NULL) {
                                whichDoor = 1;
                                doorPos1 = cam->Cams[cam->ActiveCam].Source;
                                garageCenter.x = static_cast<f32>((static_cast<s32>(stairsZone->minx) + static_cast<s32>(stairsZone->maxx)) / 2);
                                garageCenter.y = static_cast<f32>((static_cast<s32>(stairsZone->miny) + static_cast<s32>(stairsZone->maxy)) / 2);
                                garageCenter.z = 0.0f;

                                CVectorPad centerToDoor = garageCenter - doorPos1;
                                if (CVectorSqrt(centerToDoor.x * centerToDoor.x + centerToDoor.y * centerToDoor.y) > 15.0f) {
                                    bool clearView = true;
                                    f32 dx = target->m_matrix.pos.x - garageCenter.x;
                                    f32 dy = target->m_matrix.pos.y - garageCenter.y;
                                    f32 lenSq = dx * dx + dy * dy;
                                    f32 dirX = 1.0f;
                                    f32 dirY = dy;
                                    if (lenSq > 0.0f) {
                                        f32 inv = 1.0f / CVectorSqrt(lenSq);
                                        dirY = dy * inv;
                                        dirX = dx * inv;
                                    }
                                    s32 zoneDim = static_cast<s32>(stairsZone->maxx) - static_cast<s32>(stairsZone->minx);
                                    if (static_cast<s32>(stairsZone->maxx) - static_cast<s32>(stairsZone->minx) <= static_cast<s32>(stairsZone->maxy) - static_cast<s32>(stairsZone->miny)) {
                                        zoneDim = static_cast<s32>(stairsZone->maxy) - static_cast<s32>(stairsZone->miny);
                                    }
                                    f32 twiceDim = static_cast<f32>(zoneDim) + static_cast<f32>(zoneDim);
                                    f32 offX = twiceDim * dirX;
                                    f32 offY = twiceDim * dirY;
                                    CVectorPad posOutside(targetPos.x + offX, targetPos.y + offY, targetPos.z + twiceDim * 0.0f);
                                    if (CWorld_GetIsLineOfSightClear(&target->m_matrix.pos, &posOutside, 1, 0, 0, 0, 0, 0) == 0) {
                                        posOutside.x = targetPos.x - offX;
                                        posOutside.y = targetPos.y - offY;
                                        posOutside.z = targetPos.z - twiceDim * 0.0f;
                                        if (CWorld_GetIsLineOfSightClear(&target->m_matrix.pos, &posOutside, 1, 0, 0, 0, 0, 0) == 0) {
                                            clearView = false;
                                        }
                                    }
                                    if (clearView) {
                                        doorPos1 = posOutside;
                                    }
                                }
                            } else if (garage->m_pDoor1 == NULL) {
                                if (garage->m_pDoor2 == NULL) {
                                    doorPos1.x = target->m_matrix.pos.x;
                                    whichDoor = 1;
                                    doorPos1.y = target->m_matrix.pos.y;
                                    doorPos2.z = 0.0f;
                                } else {
                                    whichDoor = 2;
                                }
                            } else {
                                doorPos1.x = garage->m_fDoor1X;
                                whichDoor = 1;
                                doorPos1.y = garage->m_fDoor1Y;
                                doorPos1.z = 0.0f;
                            }

                            if (garage == NULL) {
                                doorPos1.z = 0.0f;
                                if (stairsZone == NULL) {
                                    garageCenter.x = target->m_matrix.pos.x;
                                    garageCenter.y = target->m_matrix.pos.y;
                                    garageCenter.z = 0.0f;
                                }
                            } else {
                                garageCenter.x = (garage->m_fInfX + garage->m_fSupX) * 0.5f;
                                garageCenter.y = (garage->m_fInfY + garage->m_fSupY) * 0.5f;
                                garageCenter.z = 0.0f;
                            }

                            f32 doorDirX;
                            f32 doorDirY;
                            if (whichDoor == 1) {
                                doorDirX = doorPos1.x - garageCenter.x;
                                doorDirY = doorPos1.y - garageCenter.y;
                            } else {
                                doorDirX = doorPos2.x - garageCenter.x;
                                doorDirY = doorPos2.y - garageCenter.y;
                            }
                            f32 targetX = target->m_matrix.pos.x;
                            f32 targetY = target->m_matrix.pos.y;
                            f32 targetZ = target->m_matrix.pos.z;
                            foundGround = 0;
                            f32 ground = CWorld_FindGroundZFor3DCoord(targetX, targetY, targetZ, &foundGround);
                            if (foundGround == 0) {
                                ground = targetZ - 0.2f;
                            }
                            f32 lenSq = doorDirX * doorDirX + doorDirY * doorDirY;
                            f32 dirX = doorDirX;
                            f32 dirY = doorDirY;
                            if (lenSq > 0.0f) {
                                f32 inv = 1.0f / CVectorSqrt(lenSq);
                                dirY = doorDirY * inv;
                                dirX = doorDirX * inv;
                            }
                            f32 camDist = 12.0f;
                            f32 camPosX;
                            f32 camPosY;
                            f32 camPosZ;
                            if (whichDoor == 1) {
                                if (garage == NULL && stairsZone != NULL) {
                                    s32 zoneDim = static_cast<s32>(stairsZone->maxx) - static_cast<s32>(stairsZone->minx);
                                    if (static_cast<s32>(stairsZone->maxx) - static_cast<s32>(stairsZone->minx) <= static_cast<s32>(stairsZone->maxy) - static_cast<s32>(stairsZone->miny)) {
                                        zoneDim = static_cast<s32>(stairsZone->maxy) - static_cast<s32>(stairsZone->miny);
                                    }
                                    camDist = static_cast<f32>(zoneDim) * 0.7f + 3.75f;
                                    camPosX = garageCenter.x + camDist * dirX;
                                    camPosY = garageCenter.y + camDist * dirY;
                                } else {
                                    camPosX = doorPos1.x + camDist * dirX;
                                    camPosY = doorPos1.y + camDist * dirY;
                                }
                            } else {
                                camPosX = doorPos2.x + camDist * dirX;
                                camPosY = doorPos2.y + camDist * dirY;
                            }
                            camPosZ = ground + 3.1f;

                            if (garage != NULL && garage->m_eGarageType == 5) {
                                CVectorPad corners[4];
                                corners[0].x = garage->m_fInfX;
                                corners[0].y = garage->m_fInfY;
                                corners[0].z = 0.0f;
                                corners[1].x = garage->m_fInfX;
                                corners[1].y = garage->m_fSupY;
                                corners[1].z = 0.0f;
                                corners[2].x = garage->m_fSupX;
                                corners[2].y = garage->m_fInfY;
                                corners[2].z = 0.0f;
                                corners[3].x = garage->m_fSupX;
                                corners[3].y = garage->m_fSupY;
                                corners[3].z = 0.0f;

                                f32 midX = (garage->m_fInfX + garage->m_fSupX) * 0.5f;
                                f32 midY = (garage->m_fInfY + garage->m_fSupY) * 0.5f;
                                CVectorPad mids[4];
                                mids[0].x = midX;
                                mids[0].y = garage->m_fInfY;
                                mids[0].z = 0.0f;
                                mids[1].x = garage->m_fInfX;
                                mids[1].y = midY;
                                mids[1].z = 0.0f;
                                mids[2].x = midX;
                                mids[2].y = garage->m_fSupY;
                                mids[2].z = 0.0f;
                                mids[3].x = garage->m_fSupX;
                                mids[3].y = midY;
                                mids[3].z = 0.0f;
                                CVectorPad center(midX, midY, 0.0f);

                                s32 bestCorner = 0;
                                s32 bestMid = 0;
                                for (s32 i = 1; i < 4; i++) {
                                    f32 cdx = corners[i].x - targetX;
                                    f32 cdy = corners[i].y - targetY;
                                    f32 cdz = corners[i].z - targetZ;
                                    f32 bdx = corners[bestCorner].x - targetX;
                                    f32 bdy = corners[bestCorner].y - targetY;
                                    f32 bdz = corners[bestCorner].z - targetZ;
                                    if (cdx * cdx + cdy * cdy + cdz * cdz < bdx * bdx + bdy * bdy + bdz * bdz) {
                                        bestCorner = i;
                                    }
                                    f32 mdx = mids[i].x - targetX;
                                    f32 mdy = mids[i].y - targetY;
                                    f32 mdz = mids[i].z - targetZ;
                                    f32 bmx = mids[bestMid].x - targetX;
                                    f32 bmy = mids[bestMid].y - targetY;
                                    f32 bmz = mids[bestMid].z - targetZ;
                                    if (mdx * mdx + mdy * mdy + mdz * mdz < bmx * bmx + bmy * bmy + bmz * bmz) {
                                        bestMid = i;
                                    }
                                }
                                CVectorPad direction(mids[bestMid].x - center.x,
                                                      mids[bestMid].y - center.y,
                                                      mids[bestMid].z - center.z);
                                f32 dirLenSq = direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
                                if (dirLenSq <= 0.0f) {
                                    direction.x = 1.0f;
                                } else {
                                    f32 inv = 1.0f / CVectorSqrt(dirLenSq);
                                    direction.x *= inv;
                                    direction.y *= inv;
                                    direction.z *= inv;
                                }
                                CVectorPad corner(mids[bestMid].x + direction.x * 13.0f,
                                                  mids[bestMid].y + direction.y * 13.0f,
                                                  mids[bestMid].z + direction.z * 13.0f);
                                CVectorPad diff(mids[bestMid].x - corners[bestCorner].x,
                                                mids[bestMid].y - corners[bestCorner].y,
                                                mids[bestMid].z - corners[bestCorner].z);
                                camPosX = corner.x - diff.x * 0.7f;
                                camPosY = corner.y - diff.y * 0.7f;
                                camPosZ = corner.z - diff.z * 0.7f;
                                foundGround2 = 0;
                                f32 ground2 = CWorld_FindGroundZFor3DCoord(targetX, targetY, targetZ, &foundGround2);
                                if (foundGround2 == 0) {
                                    ground2 = targetZ - 0.2f;
                                }
                                f32 tanHalfFov = Tan(cam->Cams[cam->ActiveCam].FOV * 0.008726647f);
                                camPosZ = ground2 + cam->m_fNearClipScript * tanHalfFov + 3.6f;
                            }

                            CVectorPad camPos(camPosX, camPosY, camPosZ);
                            zeroVec = CVectorPad(0.0f, 0.0f, 0.0f);
                            WaterLevel2Fn_0037c3a8(cam, &camPos, &zeroVec);
                            cam->m_bGarageFixedCamPositionSet = 1;
                        }

                        bool outsideOrStairs = (WaterLevel2Fn_0025d6b8() != 0) || stairs;
                        if (outsideOrStairs && cam->m_bGarageFixedCamPositionSet == 1 &&
                            (cam->m_bLookingAtPlayer == 1 || cam->WhoIsInControlOfTheCamera == 3)) {
                            if (cam->pToGarageWeAreIn != NULL || stairsZone != NULL) {
                                gWaterLevel2_006F43E0 = 0xF;
                                cam->m_bPlayerIsInGarage = 1;
                            }
                        } else {
                            if (cam->m_bPlayerIsInGarage != 0) {
                                cam->m_bPlayerIsInGarage = 0;
                                cam->m_bJustCameOutOfGarage = 1;
                            }
                            gWaterLevel2_006F43E0 = 0x12;
                        }
                    } else {
                        if (cam->m_bPlayerIsInGarage != 0) {
                            cam->m_bPlayerIsInGarage = 0;
                            cam->m_bJustCameOutOfGarage = 1;
                        }
                        cam->m_bGarageFixedCamPositionSet = 0;
                        gWaterLevel2_006F43E0 = 0x12;
                    }
                } else if (vehType == 1 || vehType == 2) {
                    gWaterLevel2_006F43E0 = 0x16;
                }

                s32 vehicleAppearance = GetVehicleAppearance(static_cast<CEntity*>(cam->m_pTargetEntity));
                s32 arrPos = 0;
                WaterLevel2Fn_00377560(cam, vehicleAppearance, &arrPos);
                if (cam->CarZoomIndicator == 0.0f) {
                    if (cam->m_bPlayerIsInGarage != 0) {
                        // keep current zoom value
                    } else {
                        cam->CarZoomValue = 0.0f;
                        gWaterLevel2_006F43E0 = 0x10;
                    }
                } else {
                    f32 zoomIndicator = cam->CarZoomIndicator;
                    if (zoomIndicator == 1.0f) {
                        cam->CarZoomValue = gWaterLevel2_004B9288[arrPos];
                    } else if (zoomIndicator == 2.0f) {
                        cam->CarZoomValue = gWaterLevel2_004B92A0[arrPos];
                    } else if (zoomIndicator == 3.0f) {
                        cam->CarZoomValue = gWaterLevel2_004B92B8[arrPos];
                    }
                }
                if (cam->CarZoomIndicator == 4.0f && cam->m_bPlayerIsInGarage == 0) {
                    cam->CarZoomValue = 1.0f;
                    gWaterLevel2_006F43E0 = 1;
                }
                if (vehType == 0 && cam->m_bPlayerIsInGarage == 0) {
                    CBaseModelInfo* modelInfo = static_cast<CBaseModelInfo*>(ms_modelInfoPtrs[target->m_nModelIndex]);
                    CColModel* col = modelInfo->GetColModel();
                    f32 height = col->m_boundBox.m_vecMax.z - col->m_boundBox.m_vecMin.z;
                    if (WaterLevel2Fn_0040d408() != 0 && height >= 3.026f &&
                        cam->pToGarageWeAreInForHackAvoidFirstPerson == NULL) {
                        gWaterLevel2_006F43E0 = 0x10;
                        cam->m_bInATunnelAndABigVehicle = 1;
                    }
                }
                if (gWaterLevel2_006F43E0 == 1) {
                    if (WaterLevel2Fn_0040d408() != 0 || CCullZones_CamNoRain() != 0 || CCullZones_PlayerNoRain() != 0) {
                        gWaterLevel2_006F43E0 = 0x10;
                    }
                }
                if (cam->m_bUseScriptZoomValueCar == 1) {
                    f32 targetVal = cam->m_fCarZoomValueScript;
                    f32 cur = cam->CarZoomValueSmooth;
                    if (cur < targetVal) {
                        cur += CTimer::ms_fTimeStep * 0.12f;
                        cam->CarZoomValueSmooth = (cur < targetVal) ? cur : targetVal;
                    } else {
                        cur -= CTimer::ms_fTimeStep * 0.12f;
                        cam->CarZoomValueSmooth = (targetVal < cur) ? cur : targetVal;
                    }
                } else if (cam->m_bFailedCullZoneTestPreviously != 0) {
                    closeInCarHeightTarget = 0.65f;
                    f32 cur = cam->CarZoomValueSmooth;
                    if (cur < -0.65f) {
                        cur += CTimer::ms_fTimeStep * 0.12f;
                        cam->CarZoomValueSmooth = (cur < -0.65f) ? cur : -0.65f;
                    } else {
                        cur -= CTimer::ms_fTimeStep * 0.12f;
                        cam->CarZoomValueSmooth = (-0.65f < cur) ? cur : -0.65f;
                    }
                } else if (cam->m_bUseScriptZoomValueCar == 0) {
                    f32 targetVal = cam->CarZoomValue;
                    f32 cur = cam->CarZoomValueSmooth;
                    if (cur < targetVal) {
                        cur += CTimer::ms_fTimeStep * 0.12f;
                        cam->CarZoomValueSmooth = (cur < targetVal) ? cur : targetVal;
                    } else {
                        cur -= CTimer::ms_fTimeStep * 0.12f;
                        cam->CarZoomValueSmooth = (targetVal < cur) ? cur : targetVal;
                    }
                    if (cam->CarZoomIndicator == 3.0f && cam->CarZoomValue == 0.0f) {
                        cam->CarZoomValueSmooth = cam->CarZoomValue;
                    }
                }
                CCam* activeCam = &cam->Cams[cam->ActiveCam];
                WellBufferMe(closeInCarHeightTarget, 0.1f, 0.25f,
                             &activeCam->m_fCloseInCarHeightOffset,
                             &activeCam->m_fCloseInCarHeightOffsetSpeed, 0);
                if (WaterLevel2Fn_00292cf0(activeCam) == 0) {
                    activeCam->m_vecLastAboveWaterCamPosition = activeCam->Source;
                } else if (!boatTarget && !(activeCam->CamTargetEntity)->IsPed()) {
                    gWaterLevel2_006F43E0 = 0x17;
                }
            } else if (target->IsPed()) {
                CPad* pad = CPad::GetPad(0);
                if (WaterLevel2Fn_00286220(pad) != 0 &&
                    (cam->m_bLookingAtPlayer == 1 || cam->WhoIsInControlOfTheCamera == 3) &&
                    cam->m_WideScreenOn == 0 && cam->m_bFailedCullZoneTestPreviously == 0 &&
                    cam->m_bFirstPersonBeingUsed == 0 && cam->m_bFreezePedZoomSwitch == 0 &&
                    CGame_currArea == 0) {
                    cam->PedZoomIndicator -= 1.0f;
                }
                pad = CPad::GetPad(0);
                if (WaterLevel2Fn_00286290(pad) != 0 &&
                    (cam->m_bLookingAtPlayer == 1 || cam->WhoIsInControlOfTheCamera == 3) &&
                    cam->m_WideScreenOn == 0 && cam->m_bFailedCullZoneTestPreviously == 0 &&
                    cam->m_bFirstPersonBeingUsed == 0 && cam->m_bFreezePedZoomSwitch == 0 &&
                    CGame_currArea == 0) {
                    cam->PedZoomIndicator += 1.0f;
                }
                if (cam->PedZoomIndicator > 3.0f) {
                    cam->PedZoomIndicator = 1.0f;
                } else if (cam->PedZoomIndicator < 1.0f) {
                    cam->PedZoomIndicator = 3.0f;
                }
                gWaterLevel2_006F43E0 = 4;
                if (cam->PedZoomIndicator == 1.0f) {
                    cam->m_fPedZoomValue = 0.0f;
                } else if (cam->PedZoomIndicator == 2.0f) {
                    cam->m_fPedZoomValue = 2.5f;
                } else if (cam->PedZoomIndicator == 3.0f) {
                    cam->m_fPedZoomValue = 3.5f;
                }
                player = FindPlayerPed();
                if (player->m_nPedState == 0x3D) {
                    if (cam->m_pTargetEntity != NULL &&
                        (static_cast<CEntity*>(cam->m_pTargetEntity))->m_nModelIndex == 0xF6) {
                        cam->m_fPedZoomValue = 3.5f;
                    }
                }
                if (cam->m_bUseScriptZoomValuePed == 1) {
                    f32 targetVal = cam->m_fPedZoomValueScript;
                    f32 cur = cam->m_fPedZoomValueSmooth;
                    if (cur < targetVal) {
                        cur += CTimer::ms_fTimeStep * 0.12f;
                        cam->m_fPedZoomValueSmooth = (cur < targetVal) ? cur : targetVal;
                    } else {
                        cur -= CTimer::ms_fTimeStep * 0.12f;
                        cam->m_fPedZoomValueSmooth = (targetVal < cur) ? cur : targetVal;
                    }
                } else if (cam->m_bFailedCullZoneTestPreviously != 0) {
                    closeInPedHeightTarget = 0.7f;
                    cam->m_fPedZoomValue = 0.5f;
                    f32 cur = cam->m_fPedZoomValueSmooth;
                    if (cur < 0.5f) {
                        cur += CTimer::ms_fTimeStep * 0.12f;
                        cam->m_fPedZoomValueSmooth = (cur < 0.5f) ? cur : 0.5f;
                    } else {
                        cur -= CTimer::ms_fTimeStep * 0.12f;
                        cam->m_fPedZoomValueSmooth = (0.5f < cur) ? cur : 0.5f;
                    }
                } else if (cam->m_bUseScriptZoomValuePed == 0) {
                    f32 targetVal = cam->m_fPedZoomValue;
                    f32 cur = cam->m_fPedZoomValueSmooth;
                    if (cur < targetVal) {
                        cur += CTimer::ms_fTimeStep * 0.12f;
                        cam->m_fPedZoomValueSmooth = (cur < targetVal) ? cur : targetVal;
                    } else {
                        cur -= CTimer::ms_fTimeStep * 0.12f;
                        cam->m_fPedZoomValueSmooth = (targetVal < cur) ? cur : targetVal;
                    }
                    if (cam->PedZoomIndicator == 3.0f && cam->m_fPedZoomValue == 0.0f) {
                        cam->m_fPedZoomValueSmooth = cam->m_fPedZoomValue;
                    }
                }
                CCam* activeCam = &cam->Cams[cam->ActiveCam];
                WellBufferMe(closeInPedHeightTarget, 0.1f, 0.025f,
                             &activeCam->m_fCloseInPedHeightOffset,
                             &activeCam->m_fCloseInPedHeightOffsetSpeed, 0);

                CCullZone* stairsZone = NULL;
                if (WaterLevel2Fn_0040d3f0() != 0) {
                    stairsZone = WaterLevel2Fn_0040d130();
                    stairs = (stairsZone != NULL);
                }
                target = static_cast<CEntity*>(cam->m_pTargetEntity);
                CVectorPad targetPos = target->m_matrix.pos;
                bool inGarageCamZone = false;
                if (WaterLevel2Fn_0025d5c8(&targetPos) != 0) {
                    inGarageCamZone = true;
                } else if (stairs) {
                    inGarageCamZone = true;
                }

                if (inGarageCamZone) {
                    CGarage* garage = cam->pToGarageWeAreIn;
                    if (cam->m_bGarageFixedCamPositionSet == 0 && cam->m_bLookingAtPlayer == 1) {
                        if (garage != NULL || stairsZone != NULL) {
                            CVectorPad doorPos1(0.0f, 0.0f, 0.0f);
                            CVectorPad doorPos2(0.0f, 0.0f, 0.0f);
                            CVectorPad garageCenter(0.0f, 0.0f, 0.0f);
                            s32 whichDoor = 1;

                            if (garage == NULL) {
                                if (stairsZone != NULL) {
                                    whichDoor = 1;
                                    doorPos1 = cam->Cams[cam->ActiveCam].Source;
                                    garageCenter.x = static_cast<f32>((static_cast<s32>(stairsZone->minx) + static_cast<s32>(stairsZone->maxx)) / 2);
                                    garageCenter.y = static_cast<f32>((static_cast<s32>(stairsZone->miny) + static_cast<s32>(stairsZone->maxy)) / 2);
                                    garageCenter.z = 0.0f;

                                    CVectorPad centerToDoor = garageCenter - doorPos1;
                                    if (CVectorSqrt(centerToDoor.x * centerToDoor.x + centerToDoor.y * centerToDoor.y) > 15.0f) {
                                        bool clearView = true;
                                        f32 dx = target->m_matrix.pos.x - garageCenter.x;
                                        f32 dy = target->m_matrix.pos.y - garageCenter.y;
                                        f32 lenSq = dx * dx + dy * dy;
                                        f32 dirX = 1.0f;
                                        f32 dirY = dy;
                                        if (lenSq > 0.0f) {
                                            f32 inv = 1.0f / CVectorSqrt(lenSq);
                                            dirY = dy * inv;
                                            dirX = dx * inv;
                                        }
                                        s32 zoneDim = static_cast<s32>(stairsZone->maxx) - static_cast<s32>(stairsZone->minx);
                                        if (static_cast<s32>(stairsZone->maxx) - static_cast<s32>(stairsZone->minx) <= static_cast<s32>(stairsZone->maxy) - static_cast<s32>(stairsZone->miny)) {
                                            zoneDim = static_cast<s32>(stairsZone->maxy) - static_cast<s32>(stairsZone->miny);
                                        }
                                        f32 twiceDim = static_cast<f32>(zoneDim) + static_cast<f32>(zoneDim);
                                        f32 offX = twiceDim * dirX;
                                        f32 offY = twiceDim * dirY;
                                        CVectorPad posOutside(targetPos.x + offX, targetPos.y + offY, targetPos.z + twiceDim * 0.0f);
                                        if (CWorld_GetIsLineOfSightClear(&target->m_matrix.pos, &posOutside, 1, 0, 0, 0, 0, 0) == 0) {
                                            posOutside.x = targetPos.x - offX;
                                            posOutside.y = targetPos.y - offY;
                                            posOutside.z = targetPos.z - twiceDim * 0.0f;
                                            if (CWorld_GetIsLineOfSightClear(&target->m_matrix.pos, &posOutside, 1, 0, 0, 0, 0, 0) == 0) {
                                                clearView = false;
                                            }
                                        }
                                        if (clearView) {
                                            doorPos1 = posOutside;
                                        }
                                    }
                                }
                            } else if (garage->m_pDoor1 == NULL) {
                                if (garage->m_pDoor2 == NULL) {
                                    doorPos1.x = target->m_matrix.pos.x;
                                    whichDoor = 1;
                                    doorPos1.y = target->m_matrix.pos.y;
                                    doorPos2.z = 0.0f;
                                } else {
                                    whichDoor = 2;
                                }
                            } else {
                                doorPos1.x = garage->m_fDoor1X;
                                whichDoor = 1;
                                doorPos1.y = garage->m_fDoor1Y;
                                doorPos1.z = 0.0f;
                            }

                            if (garage == NULL) {
                                doorPos1.z = 0.0f;
                                if (stairsZone == NULL) {
                                    garageCenter.x = target->m_matrix.pos.x;
                                    garageCenter.y = target->m_matrix.pos.y;
                                    garageCenter.z = 0.0f;
                                }
                            } else {
                                garageCenter.x = (garage->m_fInfX + garage->m_fSupX) * 0.5f;
                                garageCenter.y = (garage->m_fInfY + garage->m_fSupY) * 0.5f;
                                garageCenter.z = 0.0f;
                            }

                            f32 doorDirX;
                            f32 doorDirY;
                            if (whichDoor == 1) {
                                doorDirX = doorPos1.x - garageCenter.x;
                                doorDirY = doorPos1.y - garageCenter.y;
                            } else {
                                doorDirX = doorPos2.x - garageCenter.x;
                                doorDirY = doorPos2.y - garageCenter.y;
                            }
                            f32 targetX = target->m_matrix.pos.x;
                            f32 targetY = target->m_matrix.pos.y;
                            f32 targetZ = target->m_matrix.pos.z;
                            foundGround = 0;
                            f32 ground = CWorld_FindGroundZFor3DCoord(targetX, targetY, targetZ, &foundGround);
                            if (foundGround == 0) {
                                ground = targetZ - 0.2f;
                            }

                            f32 dirX = doorDirX;
                            f32 dirY = doorDirY;
                            f32 dirZ = 0.0f;
                            CVectorPad camPos(0.0f, 0.0f, 0.0f);
                            if (whichDoor == 1 && (garage != NULL || !stairs)) {
                                f32 lenSq = doorDirX * doorDirX + doorDirY * doorDirY;
                                if (lenSq <= 0.0f) {
                                    dirX = 1.0f;
                                } else {
                                    f32 inv = 1.0f / CVectorSqrt(lenSq);
                                    dirZ = inv * 0.0f;
                                    dirX = doorDirX * inv;
                                    dirY = doorDirY * inv;
                                }
                                f32 camDist = 12.0f;
                                camPos.x = doorPos1.x + camDist * dirX;
                                camPos.y = doorPos1.y + camDist * dirY;
                                camPos.z = doorPos1.z + camDist * dirZ;
                            } else if (whichDoor == 1) {
                                f32 lenSq = doorDirX * doorDirX + doorDirY * doorDirY;
                                f32 nx = 1.0f;
                                f32 ny = doorDirY;
                                if (lenSq > 0.0f) {
                                    f32 inv = 1.0f / CVectorSqrt(lenSq);
                                    ny = doorDirY * inv;
                                    nx = doorDirX * inv;
                                }
                                if (stairsZone == NULL) {
                                    f32 offX = nx * 3.75f;
                                    f32 offY = ny * 3.75f;
                                    camPos.x = doorPos1.x + offX;
                                    camPos.y = doorPos1.y + offY;
                                    camPos.z = doorPos1.z;
                                } else {
                                    s32 zoneDim = static_cast<s32>(stairsZone->maxx) - static_cast<s32>(stairsZone->minx);
                                    if (static_cast<s32>(stairsZone->maxx) - static_cast<s32>(stairsZone->minx) <= static_cast<s32>(stairsZone->maxy) - static_cast<s32>(stairsZone->miny)) {
                                        zoneDim = static_cast<s32>(stairsZone->maxy) - static_cast<s32>(stairsZone->miny);
                                    }
                                    f32 dist = static_cast<f32>(zoneDim) * 0.7f + 3.75f;
                                    camPos.x = garageCenter.x + dist * nx;
                                    camPos.y = garageCenter.y + dist * ny;
                                    camPos.z = garageCenter.z + dist * 0.0f;
                                }
                            } else {
                                f32 lenSq = doorDirX * doorDirX + doorDirY * doorDirY;
                                if (lenSq > 0.0f) {
                                    f32 inv = 1.0f / CVectorSqrt(lenSq);
                                    dirY = doorDirY * inv;
                                    dirX = doorDirX * inv;
                                } else {
                                    dirX = 1.0f;
                                }
                                f32 camDist = 12.0f;
                                camPos.x = doorPos2.x + camDist * dirX;
                                camPos.y = doorPos2.y + camDist * dirY;
                                camPos.z = doorPos2.z + camDist * 0.0f;
                            }

                            if (cam->PedZoomIndicator == 4.0f && !stairs) {
                                camPos.x = garageCenter.x;
                                camPos.y = garageCenter.y;
                                camPos.z = garageCenter.z;
                                player = FindPlayerPed();
                                camPos.z = camPos.z + player->m_matrix.pos.z + 2.1f;
                                if (garage != NULL && garage->m_fSupX < camPos.z) {
                                    camPos.z = garage->m_fSupX;
                                }
                            } else {
                                camPos.z = ground + 3.1f;
                            }
                            zeroVec = CVectorPad(0.0f, 0.0f, 0.0f);
                            WaterLevel2Fn_0037c3a8(cam, &camPos, &zeroVec);
                            cam->m_bGarageFixedCamPositionSet = 1;
                        }
                    }

                    bool outsideOrStairs = (WaterLevel2Fn_0025d6b8() != 0) || stairs;
                    if (outsideOrStairs && cam->m_bLookingAtPlayer == 1 &&
                        cam->m_bGarageFixedCamPositionSet == 1) {
                        if (garage != NULL || stairsZone != NULL) {
                            gWaterLevel2_006F43E0 = 0xF;
                            cam->m_bPlayerIsInGarage = 1;
                        }
                    } else {
                        if (cam->m_bPlayerIsInGarage != 0) {
                            cam->m_bPlayerIsInGarage = 0;
                            cam->m_bJustCameOutOfGarage = 1;
                        }
                        gWaterLevel2_006F43E0 = 4;
                    }
                } else {
                    if (cam->m_bPlayerIsInGarage != 0) {
                        cam->m_bPlayerIsInGarage = 0;
                        cam->m_bJustCameOutOfGarage = 1;
                    }
                    cam->m_bGarageFixedCamPositionSet = 0;
                }

                if (WaterLevel2Fn_00292cf0(&cam->Cams[cam->ActiveCam]) == 0) {
                    cam->Cams[cam->ActiveCam].m_vecLastAboveWaterCamPosition = cam->Cams[cam->ActiveCam].Source;
                } else if (cam->Cams[cam->ActiveCam].CamTargetEntity->IsPed()) {
                    gWaterLevel2_006F43E0 = 0x17;
                }

                if (cam->PedZoomIndicator == 4.0f) {
                    if (WaterLevel2Fn_0040d408() == 0 && CCullZones_CamNoRain() == 0 && CCullZones_PlayerNoRain() == 0 &&
                        cam->m_bFirstPersonBeingUsed == 0 && cam->m_bPlayerIsInGarage == 0) {
                        gWaterLevel2_006F43E0 = 0x25;
                    }
                }
                if (cam->m_PlayerMode_Mode != 0) {
                    gWaterLevel2_006F43E0 = cam->m_PlayerMode_Mode;
                }
                s16 weaponMode = cam->m_PlayerWeaponMode_Mode;
                if (weaponMode != 0 && !stairs) {
                    if (static_cast<u16>(weaponMode - 7) < 2 || weaponMode == 0x22 || weaponMode == 0x2D ||
                        weaponMode == 0x2E || weaponMode == 0x2F ||
                        WaterLevel2Fn_00292b00(&cam->Cams[cam->ActiveCam]) != 0) {
                        if (gPlayers[PlayerInFocus].m_pPed->m_nPedState == 0x18) {
                            if (gWaterLevel2_006F43E0 == 0x25) {
                                gWaterLevel2_006F43E0 = weaponMode;
                            } else {
                                if (WaterLevel2Fn_00292b00(&cam->Cams[cam->ActiveCam]) == 0) {
                                    gWaterLevel2_006F43E0 = 4;
                                } else {
                                    gWaterLevel2_006F43E0 = weaponMode;
                                }
                            }
                        } else {
                            gWaterLevel2_006F43E0 = weaponMode;
                        }
                    } else if (gWaterLevel2_006F43E0 != 0x25) {
                        target = static_cast<CEntity*>(cam->m_pTargetEntity);
                        bool targetDead = false;
                        CVectorPad targetPos = target->m_matrix.pos;
                        CVectorPad playerToTarget = cam->m_cvecAimingTargetCoors - targetPos;
                        CVectorPad playerToCam = cam->Cams[cam->ActiveCam].Source - targetPos;
                        f32 deadPedDist = 4.0f;
                        if (cam->PedZoomIndicator == 1.0f) {
                            deadPedDist = 2.25f;
                        }
                        player = FindPlayerPed();
                        if (player->m_pPointGunAt != NULL ||
                            (FindPlayerPed()->m_nPlayerFlagsCC8 & 0x20000000000000ULL) != 0) {
                            player = FindPlayerPed();
                            if (player->m_pPointGunAt == NULL ||
                                (static_cast<CPed*>(player->m_pPointGunAt)->m_nPedState != 0x3A &&
                                 (static_cast<CPed*>(player->m_pPointGunAt))->m_nPedState != 0x39)) {
                                deadPedDist = gWaterLevel2_00488F88;
                            } else {
                                targetDead = true;
                            }
                            f32 targetDist = CVectorSqrt(playerToTarget.x * playerToTarget.x +
                                                         playerToTarget.y * playerToTarget.y);
                            f32 camAngle = CamATan2(playerToCam.y, playerToCam.x);
                            gWaterLevel2_006F43E0 = cam->m_PlayerWeaponMode_Mode;
                            if (camAngle < 0.0f) {
                                camAngle += 6.2831855f;
                            }
                            f32 fixedModeDist = 0.0f;
                            if ((gWaterLevel2_006F43E0 == 0x1C || gWaterLevel2_006F43E0 == 0xB) &&
                                (cam->m_uiTransitionState == 0 ||
                                 cam->Cams[cam->ActiveCam].Mode == 0x23) &&
                                targetDist < deadPedDist && targetDead) {
                                fixedModeDist = 5.6f;
                                if (gWaterLevel2_006F43E0 == 0x1C) {
                                    fixedModeDist = 5.0f;
                                }
                                gWaterLevel2_006F43E0 = 0x23;
                            }
                            if (gWaterLevel2_006F43E0 == 0x23) {
                                if (gWaterLevel2_00488F84 == 0) {
                                    hitEntity = NULL;
                                    CVectorPad fixedPos = target->m_matrix.pos;
                                    fixedPos.x += GameCos(camAngle) * fixedModeDist;
                                    fixedPos.y += GameSin(camAngle) * fixedModeDist;
                                    fixedPos.z += 1.15f;
                                    if (CWorld_ProcessLineOfSight(&target->m_matrix.pos, &fixedPos, &colPoint,
                                                     &hitEntity, 1, 0, 0, 1, 0, 1, 1, 0, 0) == 0) {
                                        zeroVec = CVectorPad(0.0f, 0.0f, 0.0f);
                                        WaterLevel2Fn_0037c3a8(cam, &fixedPos, &zeroVec);
                                    } else {
                                        zeroVec = CVectorPad(0.0f, 0.0f, 0.0f);
                                        WaterLevel2Fn_0037c3a8(cam, &colPoint.m_vecPosition, &zeroVec);
                                    }
                                    gWaterLevel2_00488F84 = 1;
                                }
                            } else {
                                gWaterLevel2_00488F84 = 0;
                            }
                        }
                    }
                }
            } else {
                // neither vehicle nor ped: skip main control processing
            }
        }
    }

    // Process arrested player
    CPlayerInfo* playerInfo = &gPlayers[PlayerInFocus];
    player = playerInfo->m_pPed;
    bool startArrestCam = false;
    if (player->m_nPedState == 0x41) {
        gWaterLevel2_00488F8C = 1;
    } else if (gWaterLevel2_00488F8C != 0) {
        gWaterLevel2_00488F8C = 0;
        stopArrestCam = true;
    }
    bool wasArrested = (gWaterLevel2_006F43E4 == 0x41);
    gWaterLevel2_006F43E4 = player->m_nPedState;
    if (wasArrested) {
        startArrestCam = false;
    } else if (gWaterLevel2_006F43E4 == 0x41) {
        if (cam->CarZoomIndicator == 0.0f) {
            if (!(static_cast<CEntity*>(cam->m_pTargetEntity))->IsVehicle()) {
                startArrestCam = true;
            }
        } else {
            startArrestCam = true;
        }
    } else {
        startArrestCam = false;
    }
    if (startArrestCam) {
        gWaterLevel2_006F43E8 = 0x20;
        gWaterLevel2_006F43E0 = 0x20;
        cam->Cams[cam->ActiveCam].ResetStatics = 1;
    } else if (player->m_nPedState == 0x41) {
        gWaterLevel2_006F43E0 = static_cast<s16>(gWaterLevel2_006F43E8);
    }

    // Process dead player
    if (gPlayers[PlayerInFocus].m_pPed->m_nPedState == 0x3A) {
        if (cam->Cams[cam->ActiveCam].Mode == 0x1D) {
            gWaterLevel2_006F43E0 = 0x1D;
        } else {
            target = static_cast<CEntity*>(cam->m_pTargetEntity);
            bool useArrestCam = false;
            if (target->IsPed()) {
                CPed* targetPed = static_cast<CPed*>(target);
                for (s32 i = 0; i < static_cast<s32>(targetPed->m_nNumNearPeds); i++) {
                    CPed* nearPed = targetPed->m_apNearPeds[i];
                    if (nearPed != NULL && nearPed->m_nPedState == 0x36) {
                        CVectorPad dist = nearPed->m_matrix.pos - target->m_matrix.pos;
                        if (dist.Magnitude() < 4.0f) {
                            gWaterLevel2_006F43E0 = 0x20;
                            useArrestCam = true;
                            cam->Cams[cam->ActiveCam].ResetStatics = 1;
                            break;
                        }
                    }
                }
            }
            if (!useArrestCam) {
                if (WaterLevel2Fn_0024a430() != NULL &&
                    (FindPlayerPed()->m_pMyVehicle != NULL) &&
                    (FindPlayerPed()->m_pMyVehicle->m_vehType == 4)) {
                    cam->m_bLookingAtPlayer = 1;
                }
                gWaterLevel2_006F43E0 = 0x1D;
                cam->Cams[cam->ActiveCam].ResetStatics = 1;
            }
        }
    }

    // Restore with a jump cut
    if (cam->m_bRestoreByJumpCut == 1) {
        if (gWaterLevel2_006F43E0 != 4 && gWaterLevel2_006F43E0 != 0x22 && gWaterLevel2_006F43E0 != 7 &&
            gWaterLevel2_006F43E0 != 8 && gWaterLevel2_006F43E0 != 0x2E && gWaterLevel2_006F43E0 != 0x2F &&
            gWaterLevel2_006F43E0 != 0xB && gWaterLevel2_006F43E0 != 0x1C && gWaterLevel2_006F43E0 != 0x23 &&
            gWaterLevel2_006F43E0 != 0x12 && gWaterLevel2_006F43E0 != 3 && gWaterLevel2_006F43E0 != 0x16) {
            if (gWaterLevel2_00488EB4 == 0) {
                WaterLevel2Fn_0037c2c8(cam);
            }
        }
        gWaterLevel2_006F43E0 = cam->m_iModeToGoTo;
        cam->Cams[cam->ActiveCam].Mode = gWaterLevel2_006F43E0;
        cam->m_bJust_Switched = 1;
        cam->Cams[cam->ActiveCam].ResetStatics = 1;
        cam->Cams[cam->ActiveCam].m_cvecCamFixedModeVector = cam->m_vecFixedModeVector;
        cam->Cams[cam->ActiveCam].CamTargetEntity = static_cast<CEntity*>(cam->m_pTargetEntity);
        cam->Cams[cam->ActiveCam].m_cvecCamFixedModeSource = cam->m_vecFixedModeSource;
        cam->Cams[cam->ActiveCam].m_cvecCamFixedModeUpOffSet = cam->m_vecFixedModeUpOffSet;
        cam->Cams[cam->ActiveCam].m_bCamLookingAtVector = 0;
        {
            CVectorPad otherAboveWater =
                cam->Cams[(cam->ActiveCam + 1) & 1].m_vecLastAboveWaterCamPosition;
            if (otherAboveWater.x != 0.0f || otherAboveWater.y != 0.0f ||
                otherAboveWater.z != 0.0f) {
                cam->Cams[cam->ActiveCam].m_vecLastAboveWaterCamPosition = otherAboveWater;
            }
        }
        cam->m_bRestoreByJumpCut = 0;
        cam->Cams[cam->ActiveCam].ResetStatics = 1;
        if (cam->m_pTargetEntity != NULL) {
            static_cast<CEntity*>(cam->m_pTargetEntity)->RegisterReference(
                reinterpret_cast<CEntity**>(&cam->m_pTargetEntity));
        }
        if (cam->Cams[cam->ActiveCam].CamTargetEntity != NULL) {
            cam->Cams[cam->ActiveCam].CamTargetEntity->RegisterReference(
                &cam->Cams[cam->ActiveCam].CamTargetEntity);
        }
        cam->CarZoomValueSmooth = cam->CarZoomValue;
        cam->m_fPedZoomValueSmooth = cam->m_fPedZoomValue;
        cam->m_uiTransitionState = 0;
        cam->m_vecDoingSpecialInterPolation = 0;
    }

    if (gWaterLevel2_0048A658 != 0) {
        gWaterLevel2_006F43E0 = 9;
    }

    // Obbe cinema cameras
    canUseObbeCam = true;
    target = static_cast<CEntity*>(cam->m_pTargetEntity);
    if (target != NULL) {
        if (target->IsVehicle()) {
            if (cam->CarZoomIndicator == 5.0f) {
                cam->m_bObbeCinematicCarCamOn = 1;
            }
        } else {
            if (cam->PedZoomIndicator == 5.0f) {
                cam->m_bObbeCinematicPedCamOn = 1;
            }
        }
    }
    if (cam->m_bTargetJustBeenOnTrain == 1 || gWaterLevel2_006F43E0 == 0x1D ||
        gWaterLevel2_006F43E0 == 0x17 || gWaterLevel2_006F43E0 == 0x1C || gWaterLevel2_006F43E0 == 0xB ||
        gWaterLevel2_006F43E0 == 7 || gWaterLevel2_006F43E0 == 0x23 || gWaterLevel2_006F43E0 == 8 ||
        gWaterLevel2_006F43E0 == 0x17 ||
        gWaterLevel2_006F43E0 == 0x20 || gWaterLevel2_006F43E0 == 0x21 || gWaterLevel2_006F43E0 == 0x22 ||
        gWaterLevel2_006F43E0 == 0x24 || gWaterLevel2_006F43E0 == 0x27 || gWaterLevel2_006F43E0 == 0x28 ||
        gWaterLevel2_006F43E0 == 0x2A || gWaterLevel2_006F43E0 == 0x2B || gWaterLevel2_006F43E0 == 0x29 ||
        gWaterLevel2_006F43E0 == 0x2D || gWaterLevel2_006F43E0 == 0x2E || gWaterLevel2_006F43E0 == 0x2F ||
        cam->WhoIsInControlOfTheCamera == 1 || cam->m_bJustCameOutOfGarage != 0 ||
        cam->m_bPlayerIsInGarage != 0) {
        canUseObbeCam = false;
    }

    bool obbePedCamera = (cam->m_bObbeCinematicPedCamOn != 0 && canUseObbeCam);
    if (!obbePedCamera) {
        bool skipToSelection = false;
        if (cam->m_bTargetIsEntity != 0) {
            if (target->IsVehicle()) {
                skipToSelection = true;
            } else {
                goto do_ped_obbe_camera;
            }
        } else {
            if (cam->m_bObbeCinematicCarCamOn != 0 && canUseObbeCam) {
                skipToSelection = true;
            } else {
                switchByJumpCut = (cam->m_bPlayerIsInGarage != 0 &&
                                   cam->m_bObbeCinematicCarCamOn != 0);
                canUseObbeCam = false;
                WaterLevel2Fn_00376c90();
                goto obbe_done;
            }
        }
        if (skipToSelection) {
            target = static_cast<CEntity*>(cam->m_pTargetEntity);
            if (target->IsVehicle()) {
                s32 app = GetVehicleAppearance(target);
                if (app == 3 || GetVehicleAppearance(static_cast<CEntity*>(cam->m_pTargetEntity)) == 5) {
                    WaterLevel2Fn_0037bc38(cam);
                    goto obbe_done;
                }
                target = static_cast<CEntity*>(cam->m_pTargetEntity);
            } else {
                target = static_cast<CEntity*>(cam->m_pTargetEntity);
            }
            if (target->IsVehicle() &&
                (static_cast<CVehicle*>(target)->m_vehType == 1 || (static_cast<CVehicle*>(target))->m_vehType == 2)) {
                WaterLevel2Fn_0037bab8(cam);
            } else {
                WaterLevel2Fn_0037b938(cam);
            }
            goto obbe_done;
        }
    } else {
        goto do_ped_obbe_camera;
    }

do_ped_obbe_camera:
    WaterLevel2Fn_0037bdc0(cam);
obbe_done:
    (void)obbePedCamera;

    // Transition selection
    if (cam->m_bLookingAtPlayer == 1) {
        if (gWaterLevel2_006F43E0 == 1 || gWaterLevel2_006F43E0 == 0x10 || gWaterLevel2_006F43E0 == 0x25) {
            switchByJumpCut = true;
        } else if (gWaterLevel2_006F43E0 == 0x12 || gWaterLevel2_006F43E0 == 0x16) {
            s16 mode = cam->Cams[cam->ActiveCam].Mode;
            if (mode == 0x10 || mode == 1 || mode == 0x25) {
                switchByJumpCut = true;
            }
        } else if (gWaterLevel2_006F43E0 == 0xF && cam->Cams[cam->ActiveCam].Mode == 1) {
            switchByJumpCut = true;
        }

        target = static_cast<CEntity*>(cam->m_pTargetEntity);
        if ((gWaterLevel2_006F43E0 == 0xB || gWaterLevel2_006F43E0 == 0x1C) &&
            target != NULL && target->IsPed()) {
            if (gWaterLevel2_006F43E0 == 0xB && cam->Cams[cam->ActiveCam].Mode == 4) {
                CPed* targetPed = static_cast<CPed*>(target);
                f32 angle;
                if (targetPed->m_pPointGunAt == NULL) {
                    if (-targetPed->m_matrix.up.x == 0.0f && targetPed->m_matrix.up.y == 0.0f) {
                        angle = 0.0f;
                    } else {
                        angle = CamATan2(-targetPed->m_matrix.up.x, targetPed->m_matrix.up.y);
                    }
                } else {
                    CVectorPad diff = targetPed->m_pPointGunAt->GetPosition() - targetPed->GetPosition();
                    if (-diff.x == 0.0f && diff.y == 0.0f) {
                        angle = 0.0f;
                    } else {
                        angle = CamATan2(-diff.x, diff.y);
                    }
                }
                angle -= 1.5707964f;
                f32 beta = cam->Cams[cam->ActiveCam].Beta;
                if (beta + 3.1415927f < angle) {
                    angle -= 6.2831855f;
                } else if (angle < beta - 3.1415927f) {
                    angle += 6.2831855f;
                }
                if (__builtin_fabsf(angle - cam->Cams[cam->ActiveCam].Beta) > 0.5235988f) {
                    switchByJumpCut = true;
                }
            } else {
                switchByJumpCut = true;
            }
        }

        if (gWaterLevel2_006F43E0 == 1) {
            if (cam->Cams[cam->ActiveCam].Mode == 0x25) {
                switchByJumpCut = false;
            } else if (cam->Cams[cam->ActiveCam].Mode == 0x1D) {
                switchByJumpCut = false;
            }
        } else if (gWaterLevel2_006F43E0 == 0x25 &&
                   (cam->Cams[cam->ActiveCam].Mode == 1 ||
                    cam->Cams[cam->ActiveCam].Mode == 0x1D)) {
            switchByJumpCut = false;
        }

        bool classified = false;
        if ((gWaterLevel2_006F43E0 == 0x10 || gWaterLevel2_006F43E0 == 7 || gWaterLevel2_006F43E0 == 0x22 ||
             gWaterLevel2_006F43E0 == 8 || gWaterLevel2_006F43E0 == 0x27 || gWaterLevel2_006F43E0 == 0x28 ||
             gWaterLevel2_006F43E0 == 0x2A || gWaterLevel2_006F43E0 == 0x2B || gWaterLevel2_006F43E0 == 0x29 ||
             gWaterLevel2_006F43E0 == 0x2D || gWaterLevel2_006F43E0 == 0x20 || gWaterLevel2_006F43E0 == 0x21 ||
             gWaterLevel2_006F43E0 == 0x2E || gWaterLevel2_006F43E0 == 0x2F) &&
            target != NULL && target->IsPed()) {
            switchByJumpCut = true;
            classified = true;
        } else if (gWaterLevel2_006F43E0 == 0xF && cam->m_bPlayerIsInGarage == 1) {
            s16 oldMode = cam->Cams[cam->ActiveCam].Mode;
            bool checkTarget = false;
            if (oldMode == 7 || oldMode == 0x2D || oldMode == 8 ||
                oldMode == 0x22 || oldMode == 0x25) {
                checkTarget = true;
            } else if (!stairs) {
                if (oldMode == 0x10 || oldMode == 0x27 || oldMode == 0x28 ||
                    oldMode == 0x2A || oldMode == 0x2B || oldMode == 0x29 ||
                    oldMode == 0x2E || oldMode == 0x2F) {
                    checkTarget = true;
                } else {
                    classified = true;
                }
            } else {
                checkTarget = true;
            }
            if (checkTarget) {
                if (target != NULL && target->IsVehicle()) {
                    switchByJumpCut = true;
                }
            }
            if (!classified) {
                classified = true;
            }
        } else if (gWaterLevel2_006F43E0 != 4) {
            if (gWaterLevel2_006F43E0 == 0x24) {
                if (cam->Cams[cam->ActiveCam].Mode == 0x10) {
                    switchByJumpCut = true;
                }
            } else {
                if (gWaterLevel2_006F43E0 == 0x26 || static_cast<u16>(gWaterLevel2_006F43E0 - 0x20) < 2 ||
                    gWaterLevel2_006F43E0 == 0x1D) {
                    switchByJumpCut = true;
                } else if (cam->Cams[cam->ActiveCam].Mode == 0x1D) {
                    if (gWaterLevel2_006F43E0 != 0x1D) {
                        switchByJumpCut = true;
                    }
                }
            }
            classified = true;
        } else {
            s16 oldMode = cam->Cams[cam->ActiveCam].Mode;
            bool syphonJumpCut = false;
            if (oldMode == 0xB || oldMode == 0x1C) {
                syphonJumpCut = (WaterLevel2Fn_001f1698(static_cast<CPed*>(target)) == 0);
            }
            s16 modeNow = cam->Cams[cam->ActiveCam].Mode;
            bool pathA = false;
            if (modeNow == 0x10 || modeNow == 7 || modeNow == 0x22 || modeNow == 0x20 ||
                modeNow == 8 || modeNow == 0x1D || modeNow == 0x21 || modeNow == 0x1E ||
                modeNow == 0x27 || modeNow == 0x28 || modeNow == 0x2A || modeNow == 0x2B ||
                modeNow == 0x29 || modeNow == 0x2D || modeNow == 1 || modeNow == 0x25 ||
                modeNow == 0x2E) {
                pathA = true;
            } else if (modeNow == 0x2F || syphonJumpCut || stopArrestCam) {
                pathA = true;
            }
            s32 restored = cam->m_bCameraJustRestored;
            if (pathA) {
                if (cam->m_bJustCameOutOfGarage == 0) {
                    if (modeNow - 7 < 2 || modeNow == 0x22 || modeNow == 0x10 ||
                        modeNow == 0x27 || modeNow == 0x28 || modeNow == 0x2A ||
                        modeNow == 0x2B || modeNow == 0x29 || modeNow == 0x2D ||
                        modeNow == 0x2F) {
                        f32 ang = CamATan2(cam->Cams[cam->ActiveCam].Front.y,
                                               cam->Cams[cam->ActiveCam].Front.x);
                        if (ang < 0.0f) {
                            ang += 6.2831855f;
                        }
                        (static_cast<CPed*>(target))->m_fRotationCur = ang - 1.5707964f;
                        (static_cast<CPed*>(target))->m_fRotationDest = ang - 1.5707964f;
                    }
                    switchByJumpCut = true;
                    cam->m_bUseTransitionBeta = 1;
                    if (cam->Cams[cam->ActiveCam].Mode == 0x25) {
                        player = FindPlayerPed();
                        f32 dx = cam->Cams[cam->ActiveCam].Source.x - player->m_matrix.pos.x;
                        f32 dy = cam->Cams[cam->ActiveCam].Source.y - player->m_matrix.pos.y;
                        f32 lenSq = dx * dx + dy * dy;
                        f32 vx = 1.0f;
                        f32 vy = dy;
                        if (lenSq > 0.0f) {
                            f32 inv = 1.0f / CVectorSqrt(lenSq);
                            vy = dy * inv;
                            vx = dx * inv;
                        }
                        if (vx == 0.001f && vy == 0.001f) {
                            vy = 1.0f;
                        }
                        f32 ang = CamATan2(vy, vx);
                        if (ang < 0.0f) {
                            ang += 6.2831855f;
                        }
                        cam->Cams[cam->ActiveCam].m_fTransitionBeta = ang;
                    } else {
                        f32 ang = CamATan2(cam->Cams[cam->ActiveCam].Front.y,
                                               cam->Cams[cam->ActiveCam].Front.x);
                        if (ang < 0.0f) {
                            ang += 6.2831855f;
                        }
                        cam->Cams[cam->ActiveCam].m_fTransitionBeta = ang + 3.1415927f;
                    }
                    restored = cam->m_bCameraJustRestored;
                }
            }
            if (restored != 0) {
                switchByJumpCut = true;
            }
            classified = true;
        }

        if (gWaterLevel2_006F43E0 != cam->Cams[cam->ActiveCam].Mode) {
            if (cam->Cams[cam->ActiveCam].CamTargetEntity == NULL) {
                switchByJumpCut = true;
            }
        }
        bool inBombShop = false;
        if (cam->m_bPlayerIsInGarage != 0 && cam->pToGarageWeAreIn != NULL &&
            static_cast<u8>(cam->pToGarageWeAreIn->m_eGarageType - 2) < 3) {
            if (target != NULL && target->IsVehicle()) {
                if (target->m_nModelIndex != 0xF4) {
                    // leave inBombShop false
                } else {
                    if (gWaterLevel2_006F43E0 != cam->Cams[cam->ActiveCam].Mode) {
                        switchByJumpCut = true;
                    }
                }
            }
        }
        // Build the condition with inBombShop to keep structure clear.
        (void)inBombShop;

        u8 transitionState = cam->m_uiTransitionState;
        if ((transitionState == 0 || switchByJumpCut) &&
            gWaterLevel2_006F43E0 != cam->Cams[cam->ActiveCam].Mode) {
            if (switchByJumpCut) {
                if ((cam->m_bPlayerIsInGarage == 0 || cam->m_bJustCameOutOfGarage != 0) &&
                    gWaterLevel2_006F43E0 != 4 && gWaterLevel2_006F43E0 != 0x22 && gWaterLevel2_006F43E0 != 7 &&
                    gWaterLevel2_006F43E0 != 8 && gWaterLevel2_006F43E0 != 0x2E && gWaterLevel2_006F43E0 != 0x2F &&
                    gWaterLevel2_006F43E0 != 0xB && gWaterLevel2_006F43E0 != 0x10 && gWaterLevel2_006F43E0 != 0x1C &&
                    gWaterLevel2_006F43E0 != 0x23) {
                    if (gWaterLevel2_00488EB4 == 0) {
                        WaterLevel2Fn_0037c2c8(cam);
                    }
                }
                cam->Cams[cam->ActiveCam].Mode = gWaterLevel2_006F43E0;
                cam->m_bJust_Switched = 1;
                cam->Cams[cam->ActiveCam].m_cvecCamFixedModeVector = cam->m_vecFixedModeVector;
                cam->Cams[cam->ActiveCam].CamTargetEntity = static_cast<CEntity*>(cam->m_pTargetEntity);
                cam->Cams[cam->ActiveCam].m_cvecCamFixedModeSource = cam->m_vecFixedModeSource;
                cam->Cams[cam->ActiveCam].m_cvecCamFixedModeUpOffSet = cam->m_vecFixedModeUpOffSet;
                cam->Cams[cam->ActiveCam].m_bCamLookingAtVector = cam->m_bLookingAtVector;
                cam->Cams[cam->ActiveCam].m_vecLastAboveWaterCamPosition =
                    cam->Cams[(cam->ActiveCam + 1) & 1].m_vecLastAboveWaterCamPosition;
                cam->m_uiTransitionState = 0;
                cam->CarZoomValueSmooth = cam->CarZoomValue;
                cam->m_fPedZoomValueSmooth = cam->m_fPedZoomValue;
                cam->m_vecDoingSpecialInterPolation = 0;
                cam->m_bStartInterScript = 0;
                cam->Cams[cam->ActiveCam].ResetStatics = 1;
                refEntity = cam->Cams[cam->ActiveCam].CamTargetEntity;
                if (cam->m_pTargetEntity != NULL) {
                    static_cast<CEntity*>(cam->m_pTargetEntity)->RegisterReference(
                reinterpret_cast<CEntity**>(&cam->m_pTargetEntity));
                }
                if (refEntity != NULL) {
                    goto shared_cam_target_ref;
                }
                goto done_transition_update;
            } else {
                if (cam->m_bWaitForInterpolToFinish != 0) {
                    goto done_transition_update;
                }
                WaterLevel2Fn_0037c9c8(cam, gWaterLevel2_006F43E0);
                if (cam->m_pTargetEntity != NULL) {
                    static_cast<CEntity*>(cam->m_pTargetEntity)->RegisterReference(
                reinterpret_cast<CEntity**>(&cam->m_pTargetEntity));
                }
                refEntity = cam->Cams[cam->ActiveCam].CamTargetEntity;
                if (refEntity != NULL) {
                    goto shared_cam_target_ref;
                }
                goto done_transition_update;
            }
        }

        if (transitionState != 0 && gWaterLevel2_006F43E0 != cam->Cams[cam->ActiveCam].Mode) {
            bool startTransition = true;
            s16 currentMode = cam->Cams[cam->ActiveCam].Mode;
            if (gWaterLevel2_006F43E0 == 0x24 || currentMode == 0x24) {
                startTransition = false;
            }
            if (gWaterLevel2_006F43E0 == 4) {
                if (cam->Cams[cam->ActiveCam].Mode == 0x24) {
                    startTransition = false;
                }
            }
            if (cam->m_bWaitForInterpolToFinish == 0) {
                if (cam->m_bLookingAtPlayer == 0) {
                    // no distance check
                } else if (transitionState == 0) {
                    // unreachable here
                } else {
                    player = FindPlayerPed();
                    f32 dx = player->m_matrix.pos.x - cam->m_matrix.pos.x;
                    player = FindPlayerPed();
                    f32 dy = player->m_matrix.pos.y - cam->m_matrix.pos.y;
                    player = FindPlayerPed();
                    f32 dz = player->m_matrix.pos.z - cam->m_matrix.pos.z;
                    if (cam->m_pTargetEntity != NULL &&
                        (static_cast<CEntity*>(cam->m_pTargetEntity))->IsPed() &&
                        CVectorSqrt(dx * dx + dy * dy + dz * dz) > 17.5f) {
                        if (gWaterLevel2_006F43E0 == 0xB || gWaterLevel2_006F43E0 == 0x1C) {
                            cam->m_bWaitForInterpolToFinish = 1;
                        }
                    }
                }
            }
            if (cam->m_bWaitForInterpolToFinish == 1) {
                startTransition = false;
            }
            if (startTransition) {
                cam->m_vecDoingSpecialInterPolation = 1;
                transitionMode = gWaterLevel2_006F43E0;
                goto call_start_transition_shared;
            }
            goto done_transition_update;
        }

        if (gWaterLevel2_006F43E0 == 0xF &&
            static_cast<CEntity*>(cam->m_pTargetEntity) != cam->Cams[cam->ActiveCam].CamTargetEntity &&
            cam->m_bPlayerIsInGarage != 0) {
            if (transitionState == 0) {
                transitionMode = 0xF;
                goto call_start_transition_shared;
            }
            cam->m_vecDoingSpecialInterPolation = 1;
            WaterLevel2Fn_0037c9c8(cam, gWaterLevel2_006F43E0);
            goto shared_target_refs;
        }
        goto done_transition_update;
    } else {
        bool useWeaponModeLocal = false;
        jumpCutTo1stPrs = false;
        if (cam->m_bEnable1rstPersonCamCntrlsScript == 1 ||
            cam->m_bAllow1rstPersonWeaponsCamera == 1) {
            if (gWaterLevel2_006F43E0 == 0x10) {
                jumpCutTo1stPrs = (cam->Cams[cam->ActiveCam].Mode != 0x10);
            } else {
                s16 wm = cam->m_PlayerWeaponMode_Mode;
                if (wm == 7 || wm == 0x10 || wm == 8) {
                    CPad* pad = CPad::GetPad(0);
                    if (WaterLevel2Fn_002864a8(pad) != 0 && cam->m_bAllow1rstPersonWeaponsCamera != 0) {
                        jumpCutTo1stPrs = true;
                        useWeaponModeLocal = true;
                    }
                }
                if (!useWeaponModeLocal) {
                    if (cam->Cams[cam->ActiveCam].Mode != cam->m_iModeToGoTo) {
                        cam->m_iTypeOfSwitch = 2;
                        cam->m_bStartInterScript = 1;
                        CPad* pad = CPad::GetPad(0);
                        pad->DisablePlayerControls &= 0xFFFE;
                    }
                }
            }
        }
        u8 transitionState = cam->m_uiTransitionState;
        s32 startInter = cam->m_bStartInterScript;
        if (transitionState == 0) {
            if (startInter == 1 && cam->m_iTypeOfSwitch == 1) {
                gWaterLevel2_006F43E0 = cam->m_iModeToGoTo;
                transitionMode = gWaterLevel2_006F43E0;
                goto call_start_transition_shared;
            }
            if (startInter == 1 && cam->m_iTypeOfSwitch == 2) {
                enableFirstPerson = cam->m_bEnable1rstPersonCamCntrlsScript;
                useWeaponMode = useWeaponModeLocal;
                goto apply_jumpcut;
            }
            if (jumpCutTo1stPrs) {
                enableFirstPerson = cam->m_bEnable1rstPersonCamCntrlsScript;
                useWeaponMode = useWeaponModeLocal;
                goto apply_jumpcut;
            }
            goto done_transition_update;
        } else {
            if (startInter != 1) {
                if (jumpCutTo1stPrs) {
                    enableFirstPerson = cam->m_bEnable1rstPersonCamCntrlsScript;
                    useWeaponMode = useWeaponModeLocal;
                    goto apply_jumpcut;
                }
                goto done_transition_update;
            }
            if (cam->m_iTypeOfSwitch != 1) {
                if (cam->m_iTypeOfSwitch == 2) {
                    enableFirstPerson = cam->m_bEnable1rstPersonCamCntrlsScript;
                    useWeaponMode = useWeaponModeLocal;
                    goto apply_jumpcut;
                }
                if (jumpCutTo1stPrs) {
                    enableFirstPerson = cam->m_bEnable1rstPersonCamCntrlsScript;
                    useWeaponMode = useWeaponModeLocal;
                    goto apply_jumpcut;
                }
                goto done_transition_update;
            }
            gWaterLevel2_006F43E0 = cam->m_iModeToGoTo;
            cam->m_vecDoingSpecialInterPolation = 1;
            transitionMode = gWaterLevel2_006F43E0;
            goto call_start_transition_shared;
        }
    }
call_start_transition_shared:
    WaterLevel2Fn_0037c9c8(cam, transitionMode);
shared_target_refs:
    if (cam->m_pTargetEntity != NULL) {
        static_cast<CEntity*>(cam->m_pTargetEntity)->RegisterReference(
                reinterpret_cast<CEntity**>(&cam->m_pTargetEntity));
    }
    refEntity = cam->Cams[cam->ActiveCam].CamTargetEntity;
    if (refEntity != NULL) {
        goto shared_cam_target_ref;
    }
    goto done_transition_update;

shared_cam_target_ref:
    refEntity->RegisterReference(&cam->Cams[cam->ActiveCam].CamTargetEntity);
    goto done_transition_update;

apply_jumpcut:
    cam->m_uiTransitionState = 0;
    cam->m_vecDoingSpecialInterPolation = 0;
    if (enableFirstPerson == 1 && gWaterLevel2_006F43E0 == 0x10) {
        cam->Cams[cam->ActiveCam].Mode = 0x10;
    } else {
        if (useWeaponMode) {
            cam->Cams[cam->ActiveCam].Mode = cam->m_PlayerWeaponMode_Mode;
        } else {
            cam->Cams[cam->ActiveCam].Mode = cam->m_iModeToGoTo;
        }
    }
    cam->m_bJust_Switched = 1;
    cam->Cams[cam->ActiveCam].ResetStatics = 1;
    cam->Cams[cam->ActiveCam].m_cvecCamFixedModeVector = cam->m_vecFixedModeVector;
    cam->Cams[cam->ActiveCam].CamTargetEntity = static_cast<CEntity*>(cam->m_pTargetEntity);
    cam->Cams[cam->ActiveCam].m_cvecCamFixedModeSource = cam->m_vecFixedModeSource;
    cam->Cams[cam->ActiveCam].m_cvecCamFixedModeUpOffSet = cam->m_vecFixedModeUpOffSet;
    cam->Cams[cam->ActiveCam].m_bCamLookingAtVector = cam->m_bLookingAtVector;
    cam->Cams[cam->ActiveCam].m_vecLastAboveWaterCamPosition =
        cam->Cams[(cam->ActiveCam + 1) & 1].m_vecLastAboveWaterCamPosition;
    cam->m_bJust_Switched = 1;
    if (cam->m_pTargetEntity != NULL) {
        static_cast<CEntity*>(cam->m_pTargetEntity)->RegisterReference(
                reinterpret_cast<CEntity**>(&cam->m_pTargetEntity));
    }
    if (cam->Cams[cam->ActiveCam].CamTargetEntity != NULL) {
        cam->Cams[cam->ActiveCam].CamTargetEntity->RegisterReference(
            &cam->Cams[cam->ActiveCam].CamTargetEntity);
    }
    cam->CarZoomValueSmooth = cam->CarZoomValue;
    cam->m_fPedZoomValueSmooth = cam->m_fPedZoomValue;
    goto done_transition_update;

done_transition_update:
    cam->m_bStartInterScript = 0;
    if (cam->Cams[cam->ActiveCam].CamTargetEntity == NULL) {
        cam->Cams[cam->ActiveCam].CamTargetEntity = static_cast<CEntity*>(cam->m_pTargetEntity);
    }
    {
        s16 mode = cam->Cams[cam->ActiveCam].Mode;
        if (mode == 0x11 ||
            (static_cast<CEntity*>(cam->m_pTargetEntity)->IsPed() &&
             (mode == 0x10 || mode == 7 || mode == 0x22 || mode == 0x2E ||
              mode == 0x2F || mode == 0x2D || mode == 8))) {
            player = FindPlayerPed();
            player->m_bIsVisible = false;
        } else {
            player = FindPlayerPed();
            player->m_bIsVisible = true;
        }
    }

    switchedFromObbe = false;
    if (!canUseObbeCam) {
        if (cam->WhoIsInControlOfTheCamera == 3) {
            switchedFromObbe = true;
            WaterLevel2Fn_0037c0e8(cam);
            WaterLevel2Fn_0037c2c8(cam);
        }
    }
    if (prevMode != cam->Cams[cam->ActiveCam].Mode || switchedFromObbe ||
        prevMode == 4 || prevMode == 0x12) {
        CPad* pad = CPad::GetPad(0);
        if (WaterLevel2Fn_002862d8(pad) != 0 &&
            (cam->m_bLookingAtPlayer == 1 || cam->WhoIsInControlOfTheCamera == 3) &&
            cam->m_WideScreenOn == 0) {
            if (cam->WhoIsInControlOfTheCamera == 3) {
                if (gWaterLevel2_00488F70 == 1) {
                    PlayFrontEndSound(DMAudio, 0xB4, 0);
                }
            } else {
                PlayFrontEndSound(DMAudio, 0xB4, 0);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00372450);
#endif
