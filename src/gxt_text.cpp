#include "common.h"
#include "CText.h"
#include "CVector.h"
#include "CMatrix.h"
#include "C2dEffect.h"
#include "CPed.h"
#include "CCamera.h"
#include "CEntity.h"
#include "CModelInfo.h"
#include "CCollision.h"
#include "CStats.h"

extern "C" {
    typedef C2dEffect CEffectPart;
    struct CEffectEntry {
        union {
            u32 id;
            CPlaceable* m_pVehicle;
        };
        u8 pad04[0xC];
        CEffectPart parts[4];
    };
    typedef CEffectEntry CVehicleToEffect;

    struct CEffectEntryList {
        u8 pad60[0x60];
        CEffectEntry* begin;     // 0x60
        CEffectEntry* end;       // 0x64
        u32 pad68;               // 0x68
        CEffectEntry* capacity;  // 0x6C
    };

    struct CListBlock {
        CListBlock* m_pNext;     // 0x00
        CListBlock* m_pPrev;     // 0x04
        s32 m_nCount;            // 0x08
        s32 m_nField0C;          // 0x0C
        u8* m_pEntries;          // 0x10
    };

    struct CLine {
        f32 x1;                 // 0x00
        f32 y1;                 // 0x04
        f32 x2;                 // 0x08
        f32 y2;                 // 0x0C
        f32 pad10;              // 0x10
    };

    struct CLineList {
        CLine lines[6];         // 0x00..0x77
        s32 count;              // 0x78
    };

    struct CLineListEntry {
        CLineList lines;        // 0x00..0x7B
        f32 distance;           // 0x7C
    };

    struct CRadarNode {
        s16 length;             // 0x00
        s16 width;              // 0x02
        s16 height;             // 0x04
        s16 x;                  // 0x06
        s16 y;                  // 0x08
        s16 z;                  // 0x0A
        s16 angle;              // 0x0C
        s16 listIndex;          // 0x0E
    };

    struct CRadarState {
        u32 unk00;              // 0x00
        f32 unk04;              // 0x04
        f32 unk08;              // 0x08
        f32 unk0C;              // 0x0C
        f32 unk10;              // 0x10
        f32 unk14;              // 0x14
        f32 unk18;              // 0x18
        f32 unk1C;              // 0x1C
        f32 unk20;              // 0x20
        f32 unk24;              // 0x24
    };

    struct CVectorPadVector {
        CVectorPad* begin;      // 0x00
        CVectorPad* end;        // 0x04
        u32 pad08;              // 0x08
        CVectorPad* capacity;   // 0x0C
    };
    extern CVectorPadVector g_ShelterDisplacements __asm__("D_007124A0");

    extern u8 gGxtText_0074B6E8[256] __asm__("D_0074B6E8");
    extern u8 gGxtText_0074B7E8[256] __asm__("D_0074B7E8");
    extern CText* gTextObject __asm__("D_0048A2A0");
    extern CBaseModelInfo** ms_modelInfoPtrs __asm__("D_00486518");
    extern u32 gGxtText_004CD668 __asm__("D_004CD668");
    extern u32 gGxtText_004CD66C __asm__("D_004CD66C");
    extern s32 gGxtText_004CD670 __asm__("D_004CD670");
    extern CLineListEntry gGxtText_0074B8E8[] __asm__("D_0074B8E8");
    extern CRadarState gGxtText_00712450 __asm__("D_00712450");
    extern CRadarState gGxtText_00712478 __asm__("D_00712478");
    extern s16 gGxtText_0048A4A8 __asm__("D_0048A4A8");
    extern s16 gGxtText_0048A4AA __asm__("D_0048A4AA");
    extern s16 gGxtText_0048A4AC __asm__("D_0048A4AC");
    extern s16 gGxtText_0048A4AE __asm__("D_0048A4AE");
    extern char gGxtText_004C2D68[] __asm__("D_004C2D68");
    extern char gGxtText_004C2DB0[] __asm__("D_004C2DB0");
    extern char gGxtText_004C2DB8[] __asm__("D_004C2DB8");
    extern char gGxtText_004C2DC8[] __asm__("D_004C2DC8");
    extern char gGxtText_004C2DD8[] __asm__("D_004C2DD8");
    extern char gGxtText_004C2DE8[] __asm__("D_004C2DE8");
    extern char gGxtText_004C2DF8[] __asm__("D_004C2DF8");
    extern char gGxtText_004C2E08[] __asm__("D_004C2E08");
    extern char gGxtText_004C2E10[] __asm__("D_004C2E10");
    extern char gGxtText_004C2E18[] __asm__("D_004C2E18");
    extern char gGxtText_004C2E20[] __asm__("D_004C2E20");
    extern char gGxtText_004C2E28[] __asm__("D_004C2E28");
    extern char gGxtText_004C2E30[] __asm__("D_004C2E30");
    extern char gGxtText_004C2E38[] __asm__("D_004C2E38");
    extern char gGxtText_004C2E40[] __asm__("D_004C2E40");
    extern char gGxtText_004C2E48[] __asm__("D_004C2E48");
    extern char gGxtText_004C2E68[] __asm__("D_004C2E68");
    extern char gGxtText_004C2E98[] __asm__("D_004C2E98");
    extern char gGxtText_004C2F50[] __asm__("D_004C2F50");
    extern char gGxtText_004C2F58[] __asm__("D_004C2F58");
    extern u32 gAnimManager __asm__("D_0048F048");
    extern void* gGxtText_00491938[] __asm__("D_00491938");
    extern char gGxtText_00711F78[256] __asm__("D_00711F78");
    extern char gGxtText_00712078[256] __asm__("D_00712078");
    extern char gGxtText_00712178[256] __asm__("D_00712178");
    extern u16 gGxtText_00712278[25] __asm__("D_00712278");
    extern CWeaponModelInfo gGxtText_007122B0 __asm__("D_007122B0");
    extern u8 gGxtText_007122F8[] __asm__("D_007122F8");

    extern CPedAttractorManager* gGxtText_0048A4B0 __asm__("D_0048A4B0");
    extern u16 gGxtText_0048A2A8[128] __asm__("D_0048A2A8");
    extern u16 gGxtText_0048A3A8[128] __asm__("D_0048A3A8");
    extern void* gGxtText_00491970[] __asm__("D_00491970");
    extern u32 gGxtText_004919A0[] __asm__("D_004919A0");
    extern u32 gGxtText_004919D0[] __asm__("D_004919D0");
    extern u32 gGxtText_00491A00[] __asm__("D_00491A00");
    extern u32 gGxtText_00491A30[] __asm__("D_00491A30");
    extern u32 gGxtText_00491A60[] __asm__("D_00491A60");
    extern void* gGxtText_00491A90[] __asm__("D_00491A90");
    extern f32 CDraw_ms_fFOV __asm__("D_00487484");
    extern f32 gGxtText_004C32E4 __asm__("D_004C32E4");

    extern CVectorPad gGxtText_00712310[8] __asm__("D_00712310");
    extern CVectorPad gGxtText_00712390 __asm__("D_00712390");
    extern CVectorPad gGxtText_007123A0[8] __asm__("D_007123A0");
    extern u32 gGxtText_00712420[8] __asm__("D_00712420");
    extern f32 gGxtText_00712440 __asm__("D_00712440");
    extern f32 gGxtText_00712444 __asm__("D_00712444");
    extern f32 gGxtText_00712448 __asm__("D_00712448");
    extern f32 gGxtText_0071244C __asm__("D_0071244C");

    extern s32 gGxtText_004C3218 __asm__("D_004C3218");
    extern f32 gGxtText_004C321C __asm__("D_004C321C");
    extern f32 gGxtText_004C3220 __asm__("D_004C3220");
    extern f32 gGxtText_004C3224 __asm__("D_004C3224");
    extern f32 gGxtText_004C3228 __asm__("D_004C3228");
    extern f32 gGxtText_004C322C __asm__("D_004C322C");
    extern f32 gGxtText_004C3230 __asm__("D_004C3230");
    extern f32 gGxtText_004C3234 __asm__("D_004C3234");
    extern s32 gGxtText_004C3238 __asm__("D_004C3238");
    extern f32 gGxtText_004C323C __asm__("D_004C323C");
    extern f32 gGxtText_004C3240 __asm__("D_004C3240");
    extern f32 gGxtText_004C3244 __asm__("D_004C3244");
    extern f32 gGxtText_004C3248 __asm__("D_004C3248");
    extern f32 gGxtText_004C324C __asm__("D_004C324C");
    extern f32 gGxtText_004C3250 __asm__("D_004C3250");
    extern f32 gGxtText_004C3254 __asm__("D_004C3254");
    extern s32 gGxtText_004C3258 __asm__("D_004C3258");
    extern f32 gGxtText_004C325C __asm__("D_004C325C");
    extern f32 gGxtText_004C3260 __asm__("D_004C3260");
    extern f32 gGxtText_004C3264 __asm__("D_004C3264");
    extern f32 gGxtText_004C3268 __asm__("D_004C3268");
    extern f32 gGxtText_004C326C __asm__("D_004C326C");
    extern f32 gGxtText_004C3270 __asm__("D_004C3270");
    extern f32 gGxtText_004C3274 __asm__("D_004C3274");
    extern s32 gGxtText_004C3278 __asm__("D_004C3278");
    extern f32 gGxtText_004C327C __asm__("D_004C327C");
    extern f32 gGxtText_004C3280 __asm__("D_004C3280");
    extern f32 gGxtText_004C3284 __asm__("D_004C3284");
    extern f32 gGxtText_004C3288 __asm__("D_004C3288");
    extern f32 gGxtText_004C328C __asm__("D_004C328C");
    extern f32 gGxtText_004C3290 __asm__("D_004C3290");
    extern f32 gGxtText_004C3294 __asm__("D_004C3294");
    extern s32 gGxtText_004C329C __asm__("D_004C329C");
    extern f32 gGxtText_004C32A0 __asm__("D_004C32A0");
    extern f32 gGxtText_004C32A4 __asm__("D_004C32A4");
    extern f32 gGxtText_004C32A8 __asm__("D_004C32A8");
    extern f32 gGxtText_004C32AC __asm__("D_004C32AC");
    extern f32 gGxtText_004C32B0 __asm__("D_004C32B0");
    extern f32 gGxtText_004C32B4 __asm__("D_004C32B4");
    extern f32 gGxtText_004C32B8 __asm__("D_004C32B8");
    extern s32 gGxtText_004C32BC __asm__("D_004C32BC");
    extern f32 gGxtText_004C32C0 __asm__("D_004C32C0");
    extern f32 gGxtText_004C32C4 __asm__("D_004C32C4");
    extern f32 gGxtText_004C32C8 __asm__("D_004C32C8");
    extern f32 gGxtText_004C32CC __asm__("D_004C32CC");
    extern f32 gGxtText_004C32D0 __asm__("D_004C32D0");
    extern f32 gGxtText_004C32D4 __asm__("D_004C32D4");
    extern f32 gGxtText_004C32D8 __asm__("D_004C32D8");

    s32 CFileMgr_Read(s32 fd, void* buf, s32 size) __asm__("FUN_001791a8");
    void GxtTextFn_001790f0(const char* dir) __asm__("FUN_001790f0");
    s32 GxtTextFn_00179188(const char* path, const char* mode) __asm__("FUN_00179188");
    void GxtTextFn_001791d8(s32 fd, s32 offset, s32 whence) __asm__("FUN_001791d8");
    void GxtTextFn_00179208(s32 fd) __asm__("FUN_00179208");
    void CTimer_Suspend(void) __asm__("FUN_002f4ca8");
    void CTimer_Resume(void) __asm__("FUN_002f4cc0");
    void* CMenuPrefs_GetInstance(void) __asm__("FUN_004769a0");
    void GxtTextFn_001a76f8(u16* dst, const u16* src) __asm__("FUN_001a76f8");
    void GxtTextFn_001ce8e0(void* p, s32 n) __asm__("FUN_001ce8e0");
    s32 CAnimManager_GetAnimationBlockIndex(u32 a, s32 b) __asm__("FUN_00224e48");
    void* GetMainHeap(void) __asm__("FUN_002bb658");
    void HeapFree(void* a, void* b) __asm__("FUN_002bc9f8");
    void* AllocMemory(s32 size) __asm__("FUN_002bd148");
    void* OperatorNewArray(s32 size) __asm__("FUN_002bd178");
    void FreeMemory(void* p) __asm__("FUN_002bd1a8");
    void OperatorDeleteArray(void* p) __asm__("FUN_002bd1d8");
    void GxtTextFn_00324950(void* a, void* b, void* c, s32 d) __asm__("FUN_00324950");
    void GxtTextFn_003b1070(void) __asm__("FUN_003b1070");
    void GxtTextFn_003aea70(u16* dst, const u16* src, s32 count) __asm__("FUN_003aea70");
    void CText_Unload(CText* self) __asm__("FUN_003fb130");
    void CText_Unload(CText* self) __asm__("FUN_003fb130");
    u16* Text_Get(CText* self, const char* key) __asm__("FUN_003fb1a8");
    CText* CText_Construct(CText* self) __asm__("FUN_003fb340");
    CText* CText_Construct(CText* self) __asm__("FUN_003fb340");
    u16* CText_GetCDErrorText(CText* self) __asm__("FUN_003fb3d8");
    void CMissionTextOffsets_Load(CMissionTextOffsets* self, u32 length, s32 file, s32* offset) __asm__("FUN_003fa598");
    u16 CText_GetUpperCase(CText* self, u16 c) __asm__("func_003FA6D8");
    char* UnicodeToAscii(u16* src) __asm__("FUN_003fa798");
    char* UnicodeToAsciiTruncated(u16* src) __asm__("FUN_003fa808");
    char* UnicodeToAsciiForSaveLoad(u16* src) __asm__("FUN_003fa868");
    void CText_Load(CText* self) __asm__("FUN_003fa960");
    void CText_LoadMissionText(CText* self, const char* missionTableName) __asm__("FUN_003fadb0");
    void StripTextFormatting(u16* str) __asm__("FUN_003fb290");
    void InitOcclusionTables(void) __asm__("FUN_003fb408");
    void CWeaponModelInfo_StaticInit(s32 initialize, u32 priority) __asm__("FUN_003fb580");
    s32 CEntity_IsEntityOccluded(CEntity* self) __asm__("FUN_003fd028");
    s32 COcclusion_IsPositionOccluded(f32 scale, CVectorPad* pos) __asm__("FUN_003fd528");
    s32 COcclusion_IsAABoxOccluded(f32 dx, f32 dy, f32 dz, const CVectorPad* pos) __asm__("FUN_003fd650");
    void StaticInit_NoOp(s32 initialize, s32 priority) __asm__("FUN_003fd978");
    void StaticInit_DefaultStates(s32 initialize, s32 priority) __asm__("FUN_003fda10");
    CEffectEntry* CVehicleToEffect_Construct(CEffectEntry* self, CPlaceable* pVehicle) __asm__("FUN_003fdb28");
    CEffectEntry* CVehicleToEffect_Copy(CEffectEntry* dst, const CEffectEntry* src) __asm__("FUN_003fdd70");
    void CVehicleToEffect_Destructor(CEffectEntry* self, u32 flags) __asm__("FUN_003fddc8");
    void CVehicleToEffect_From(CEffectEntry* dst, const CEffectEntry* src) __asm__("FUN_003fde50");
    C2dEffect* CVehicleToEffect_ChooseEffect(CVehicleToEffect* self, const CVector& pos) __asm__("FUN_003fdf00");
    C2dEffect* CPedAttractorManager_GetEffectForIceCreamVan(CPedAttractorManager* self, CPlaceable* pVehicle, const CVector& pos) __asm__("FUN_003fe038");
    u32 CPedAttractorManager_GetIceCreamVanForEffect(CEffectEntryList* self, const C2dEffect* part) __asm__("FUN_003fe2f0");
    void CPedAttractorManager_RemoveIceCreamVanEffects(CPedAttractorManager* manager, C2dEffect* pEffect) __asm__("FUN_003fe378");
    void CPedIceCreamAttractor_Destructor(CPedAttractor* self, u32 flags) __asm__("FUN_003fe4d8");
    CPedAttractor* CPedAttractor_Construct(CPedAttractor* self, C2dEffect* pEffect,
                                           const CMatrix& matrix, s32 maxPeds, f32 qDist,
                                           f32 waitTime, f32 approachTime, f32 distance,
                                           f32 headingDiff, f32 posDisp, f32 headDisp) __asm__("FUN_003fe5c0");
    bool CPedAttractor_IsInQueue(CPedAttractor* self, CPed* pPed) __asm__("FUN_003fe698");
    CPedAttractorManager* GetPedAttractorManager(void) __asm__("FUN_003fe718");
    void CPedShelterAttractor_ComputeAttractPos(CPedAttractor* self, s32 qid, CVectorPad* pos) __asm__("FUN_003fe898");
    void GxtTextFn_003fe7a8(CPedAttractor* self, s32 qid, CVectorPad* pos) __asm__("FUN_003fe7a8");
    CVectorPad* CPedShelterAttractor_GetDisplacement(s32 qid) __asm__("FUN_003fe928");
    void CPedAttractor_ComputeAttractHeading(CPedAttractor* self, s32 qid, f32* out) __asm__("FUN_003fed40");
    void CPedShelterAttractor_ComputeAttractHeading(CPedAttractor* self, s32 qid, f32* out) __asm__("FUN_003fede0");
    s32 CPedAttractor_RegisterPed(CPedAttractor* self, CPed* pPed) __asm__("FUN_003feeb0");
    s32 CPedAttractor_DeRegisterPed(CPedAttractor* self, CPed* pPed, s32 flag) __asm__("FUN_003ff148");
    s32 CPedAttractor_BroadcastArrival(CPedAttractor* self, CPed* pPed) __asm__("FUN_003ff348");
    s32 GxtTextFn_003fe6d8(u32 p) __asm__("FUN_003fe6d8");
    s32 GxtTextFn_003fe700(u32 p) __asm__("FUN_003fe700");
    void GxtTextFn_003fee20(u32 p, s32 a1, s32 flag, f32* out) __asm__("FUN_003fee20");
    f32 GxtTextFn_003fee40(u32 p) __asm__("FUN_003fee40");
    f32 GxtTextFn_003fee78(u32 p) __asm__("FUN_003fee78");
    f32 CPedAttractor_ComputeDeltaPos(CPedAttractor* self) __asm__("FUN_003fee40");
    f32 CPedAttractor_ComputeDeltaHeading(CPedAttractor* self) __asm__("FUN_003fee78");
    s32 CPedAttractor_GetNoOfRegisteredPeds(CPedAttractor* self) __asm__("FUN_003fe6d8");
    s32 CPedAttractor_ComputeFreeSlot(CPedAttractor* self) __asm__("FUN_003fe700");
    void CPedAttractor_ComputeAttractTime(CPedAttractor* self, s32 qid, s32 flag, f32* out) __asm__("FUN_003fee20");
    s32 CPedAttractor_BroadcastDeparture(CPedAttractor* self, CPed* pPed) __asm__("FUN_003ff608");
    s32 CPedShelterAttractor_BroadcastDeparture(CPedAttractor* self, CPed* pPed) __asm__("FUN_003ffa00");
    bool CPedAttractor_IsRegisteredWithPed(CPedAttractor* self, CPed* pPed) __asm__("FUN_003ffd40");
    CPedAttractor* CPedAttractorManager_RegisterPedWithAttractor(CPedAttractorManager* self, CPed* pPed,
                                                                 C2dEffect* pEffect,
                                                                 const CMatrix& matrix) __asm__("FUN_003ffdb0");
    s32 CPedAttractorManager_DeRegisterPed(CPedAttractorManager* self, CPed* pPed,
                                           CPedAttractor* pAttractor, s32 flag) __asm__("FUN_003ffee8");
    s32 CPedAttractorManager_BroadcastArrival(CPedAttractorManager* self, CPed* pPed,
                                              CPedAttractor* pAttractor) __asm__("FUN_003ffff8");
    s32 CPedAttractorManager_BroadcastDeparture(CPedAttractorManager* self, CPed* pPed,
                                                CPedAttractor* pAttractor) __asm__("FUN_00400120");
    s32 CPedAttractorManager_IsAtHeadOfQueue(CPedAttractorManager* self, CPed* pPed,
                                             CPedAttractor* pAttractor) __asm__("FUN_00400248");
    s32 CPedAttractorManager_IsInQueue(CPedAttractorManager* self, CPed* pPed,
                                       CPedAttractor* pAttractor) __asm__("FUN_00400370");
    s32 CPedAttractorManager_IsPedRegistered(CPed* pPed, CPedAttractorVector* vec) __asm__("FUN_00400538");
    bool CPedAttractorManager_HasEmptySlot(CPedAttractorManager* self, const C2dEffect* pEffect) __asm__("FUN_00401338");
    CPedAttractor* CPedAttractorManager_FindAssociatedAttractor(const C2dEffect* pEffect,
                                                                 CPedAttractorVector* vec) __asm__("FUN_00401408");
    void GxtTextFn_004016a8(const C2dEffect* pEffect, const CMatrix& matrix, CVectorPad* out) __asm__("FUN_004016a8");
    void GxtTextFn_00401778(const C2dEffect* pEffect, const CMatrix& matrix, CVectorPad* out) __asm__("FUN_00401778");
    void GxtTextFn_00401830(const C2dEffect* pEffect, const CMatrix& matrix, CVectorPad* out) __asm__("FUN_00401830");
    void CPedAtmAttractor_UpdatePedStateOnDeparture(CPedAttractor* self, CPed* pPed) __asm__("FUN_004018e8");
    void StaticInit_ShelterDisplacements(s32 initialize, s32 priority) __asm__("FUN_00401980");
    void CListBlock_ForEach(CListBlock* list, void (*callback)(void*, s32), s32 arg) __asm__("FUN_00401ad8");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    u64 GxtTextFn_00443bc8(u32 a, s32 b) __asm__("FUN_00443bc8");
    s32 StrCmp(const char* a, const char* b) __asm__("FUN_0045d41c");
    char* StrCpy(char* dst, const char* src) __asm__("FUN_0045d568");
    s32 StrLen(const char* s) __asm__("FUN_0045d680");
    s32 GxtTextFn_0045d980(const char* a, const char* b, u32 n) __asm__("FUN_0045d980");
    void FormatString(char* dst, const char* fmt, ...) __asm__("FUN_0045f378");
    s32 StrCaseCmp(const char* s, const char* sub) __asm__("FUN_00461b00");
    void StlPoolFree(void* p, u32 size) __asm__("FUN_0046fcf0");
    void* StlPoolAlloc(u32 size) __asm__("FUN_0046fc98");
    void CAnimManager_Alloc(void) __asm__("FUN_0046fe00");
    bool CalcScreenCoors(const CVectorPad* in, CVectorPad* out, f32* outWidth, f32* outHeight) __asm__("FUN_003fb610");
    bool CalcScreenCoorsNoSize(const CVectorPad* in, CVectorPad* out) __asm__("FUN_003fb778");
    s32 DoesInfiniteLineCrossFiniteLine(f32 p1X, f32 p1Y, f32 p2X, f32 p2Y,
                                         f32 lineX, f32 lineY, f32 lineDX, f32 lineDY) __asm__("FUN_003fb898");
    bool DoesInfiniteLineTouchScreen(f32 lineX, f32 lineY, f32 lineDX, f32 lineDY) __asm__("FUN_003fb8e8");
    void COcclusion_Init(u32 numOccluders, u32 occluders) __asm__("FUN_003fba58");
    bool IsPointInsideLine(f32 lineX, f32 lineY, f32 lineDX, f32 lineDY,
                           f32 pX, f32 pY, f32 area) __asm__("FUN_003fba90");
    s32 CActiveOccluder_IsPointWithin(CLineList* self, f32 pX, f32 pY, f32 area) __asm__("FUN_003fcf80");
    s32 CActiveOccluder_IsPointWithin(CLineList* self, f32 pX, f32 pY, f32 area) __asm__("FUN_003fcf80");
    void COcclusion_ProcessBeforeRendering(void) __asm__("FUN_003fbac0");
    bool COcclusion_OccluderHidesBehind(CLineList* occ1, CLineList* occ2) __asm__("FUN_003fbec0");
    s32 COccluder_ProcessOneOccluder(CRadarNode* node, CLineListEntry* entry) __asm__("FUN_003fbfc8");
    bool COccluder_ProcessLineSegment(CRadarNode* node, s32 corner1, s32 corner2, CLineListEntry* entry) __asm__("FUN_003fc978");
    bool COccluder_NearCamera(CRadarNode* node) __asm__("FUN_003fce88");
    s32 CPedAttractorManager_IsPedRegisteredWithAnyAttractor(CPedAttractorManager* self, CPed* pPed) __asm__("FUN_00400498");
    CPedAttractor* CPedAttractorManager_RegisterPed(CPed* pPed, C2dEffect* pEffect,
                                                    const CMatrix& matrix,
                                                    CPedAttractorVector* vec) __asm__("FUN_004005c8");
    s32 CPedAttractorManager_DeRegisterPedFromVector(CPed* pPed, CPedAttractor* pAttractor,
                                                     CPedAttractorVector* vec,
                                                     s32 flag) __asm__("FUN_00400f38");
    s32 CPedAttractorManager_BroadcastArrivalFromVector(CPed* pPed, CPedAttractor* pAttractor,
                                                         CPedAttractorVector* vec) __asm__("FUN_00401058");
    s32 CPedAttractorManager_BroadcastDepartureFromVector(CPed* pPed, CPedAttractor* pAttractor,
                                                           CPedAttractorVector* vec) __asm__("FUN_004010e8");
    s32 CPedAttractorManager_IsAtHeadOfQueueFromVector(CPed* pPed, CPedAttractor* pAttractor,
                                                        CPedAttractorVector* vec) __asm__("FUN_00401210");
    s32 CPedAttractorManager_IsInQueueFromVector(CPed* pPed, CPedAttractor* pAttractor,
                                                  CPedAttractorVector* vec) __asm__("FUN_004012a8");
    void* MemMoveBytes(void* dst, void* src, u32 size) __asm__("FUN_0045cebc");
    bool CPedAttractorManager_IsApproachable(const C2dEffect* pEffect, const CMatrix& matrix, s32 slot, CPed* pPed) __asm__("FUN_00401458");
    void GxtTextFn_003bb4e0(CPed* pPed, s32 objective) __asm__("FUN_003bb4e0");
    u16 GxtTextFn_00369258(f32 x, f32 y) __asm__("FUN_00369258");
    void CPed_SetWanderPath(CPed* pPed, s8 heading) __asm__("FUN_00206568");
    void GxtTextFn_00213658(CPed* pPed, CPedAttractor* self, CVectorPad* pos, s32 qid, f32 heading, f32 time) __asm__("FUN_00213658");
    s32 CWorld_GetIsLineOfSightClear(const CVectorPad* p1, const CVectorPad* p2, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) __asm__("FUN_0018fc88");
    s32 GxtTextFn_00199600(f32 maxZDiff, const CVectorPad* p1, const CVectorPad* p2, s32 maxSteps) __asm__("FUN_00199600");

#ifdef NON_MATCHING
void CKeyArray_Load(CKeyArray* self, u32 length, s32 file, s32* offset) __asm__("FUN_003fa1e8");
void CKeyArray_Load(CKeyArray* self, u32 length, s32 file, s32* offset) __asm__("FUN_003fa1e8");
void CKeyArray_Load(CKeyArray* self, u32 length, s32 file, s32* offset) {
    u32 i = 0;
    self->numEntries = static_cast<s32>(length / sizeof(CKeyEntry));
    self->entries = static_cast<CKeyEntry*>(OperatorNewArray(self->numEntries * sizeof(CKeyEntry)));
    if (length != 0) {
        u8* dst = reinterpret_cast<u8*>(self->entries);
        do {
            u8 byte;
            CFileMgr_Read(file, &byte, 1);
            dst[i] = byte;
            i++;
            (*offset)++;
        } while (i < length);
    }
}
#else
extern "C" {
    void CKeyArray_Load(CKeyArray* self, u32 length, s32 file, s32* offset) __asm__("FUN_003fa1e8");
    void GxtTextFn_003fa298(CKeyArray* self) __asm__("FUN_003fa298");
    void CKeyArray_Update(CKeyArray* self, u32 chars) __asm__("FUN_003fa2d8");
    u16* CKeyArray_Search(CKeyArray* self, const char* key, u8* result) __asm__("FUN_003fa310");
    CKeyEntry* CKeyArray_BinarySearch(CKeyArray* self, const char* key, CKeyEntry* entries, s16 low, s16 high) __asm__("FUN_003fa3b8");
    void CData_Load(CData* self, u32 length, s32 file, s32* offset) __asm__("FUN_003fa4b8");
    void GxtTextFn_003fa558(CData* self) __asm__("FUN_003fa558");
    void CText_ReadChunkHeader(CText* self, ChunkHeader* buf, s32 file, s32* offset) __asm__("FUN_003fa8e0");
    void GxtTextFn_003fad88(CText* self, char* outName) __asm__("FUN_003fad88");
    u8 GxtTextFn_003fb218(CText* self, const char* key) __asm__("FUN_003fb218");
    s32 GxtTextFn_003fb3d8(s32 p) __asm__("FUN_003fb3d8");
    s32 CText_GetLoadIn2Text(s32 p) __asm__("FUN_003fb3e0");
    s32 CText_GetWrongCDText(s32 p) __asm__("FUN_003fb3e8");
    s32 CText_GetOpenCDText(s32 p) __asm__("FUN_003fb3f0");
    s32 CText_GetNoCDText(s32 p) __asm__("FUN_003fb3f8");
    u8 CText_GetUnknown991(u32 p) __asm__("FUN_003fb400");
    u32 CSimpleModelInfo_GetRelatedModel(u32 p) __asm__("FUN_003fb4a0");
    void CWeaponModelInfo_SetAnimFile(u8* p, const char* s) __asm__("FUN_003fb4a8");
    void CWeaponModelInfo_ConvertAnimFileIndex(u8* p) __asm__("FUN_003fb510");
    void GxtTextFn_003fb5f0(void) __asm__("FUN_003fb5f0");
    void GxtTextFn_003fd9e0(void) __asm__("FUN_003fd9e0");
    void GxtTextFn_003fdb08(void) __asm__("FUN_003fdb08");
    void* GxtTextFn_003fde28(void* dst, void* src) __asm__("FUN_003fde28");
    u32 CPedAttractor_IsAtHeadOfQueue(u32 p, u32 key) __asm__("func_003FE678");
    u32 CPedAttractor_AlwaysTrue(void) __asm__("func_003FE690");
    s32 GxtTextFn_003fe6d8(u32 p) __asm__("FUN_003fe6d8");
    s32 GxtTextFn_003fe700(u32 p) __asm__("FUN_003fe700");
    void GxtTextFn_003fee20(u32 p, s32 a1, s32 flag, f32* out) __asm__("FUN_003fee20");
    f32 GxtTextFn_003fee40(u32 p) __asm__("FUN_003fee40");
    f32 GxtTextFn_003fee78(u32 p) __asm__("FUN_003fee78");
    void CPedAttractorManager_UnusedStub_00401940(void) __asm__("func_00401940");
    void GxtTextFn_00401948(void) __asm__("func_00401948");
    void CPedAttractorManager_UnusedStub_00401948(void) __asm__("func_00401950");
    void CPedAttractorManager_UnusedStub_00401950(void) __asm__("func_00401958");
    void CPedAttractorManager_UnusedStub_00401958(u32 a, u8* b) __asm__("func_00401960");
    void GxtTextFn_004019b0(void) __asm__("FUN_004019b0");
    void* CListBlock_Init(void* p) __asm__("FUN_004019d0");
    void CListBlock_Destroy(u32* p, u32 flags) __asm__("FUN_004019f0");
    void CListBlock_Allocate(u32* p, s32 count) __asm__("FUN_00401a78");
}

void CKeyArray_Load(CKeyArray* self, u32 length, s32 file, s32* offset) {
    u32 i = 0;
    self->numEntries = length / sizeof(CKeyEntry);
    self->entries = (CKeyEntry*)OperatorNewArray(self->numEntries * sizeof(CKeyEntry));
    if (length != 0) {
        do {
            u8 byte;
            CFileMgr_Read(file, &byte, 1);
            ((u8*)self->entries)[i] = byte;
            i++;
            (*offset)++;
        } while (i < length);
    }
}
#endif

void GxtTextFn_003fa298(CKeyArray* self) {
    if (self->entries != NULL) {
        OperatorDeleteArray(self->entries);
        self->entries = NULL;
    }
    self->numEntries = 0;
}

#ifdef NON_MATCHING
void CKeyArray_Update(CKeyArray* self, u32 chars) __asm__("FUN_003fa2d8");
void CKeyArray_Update(CKeyArray* self, u32 chars) __asm__("FUN_003fa2d8");
void CKeyArray_Update(CKeyArray* self, u32 chars) {
    u32 i = 0;
    CKeyEntry* entry = self->entries;
    if (self->numEntries != 0) {
        do {
            i++;
            entry->value = reinterpret_cast<u16*>(chars + reinterpret_cast<u32>(entry->value));
            entry++;
        } while (i < static_cast<u32>(self->numEntries));
    }
}
#else
void CKeyArray_Update(CKeyArray* self, u32 chars) {
    u32 i = 0;
    CKeyEntry* entry = self->entries;
    if (self->numEntries != 0) {
        do {
            i++;
            entry->value = (u16*)(chars + (u32)entry->value);
            entry++;
        } while (i < (u32)self->numEntries);
    }
}
#endif

CKeyEntry* CKeyArray_BinarySearch(CKeyArray* self, const char* key, CKeyEntry* entries, s16 low, s16 high) __asm__("FUN_003fa3b8");

#ifdef NON_MATCHING
u16* CKeyArray_Search(CKeyArray* self, const char* key, u8* result) __asm__("FUN_003fa310");
u16* CKeyArray_Search(CKeyArray* self, const char* key, u8* result) __asm__("FUN_003fa310");
u16* CKeyArray_Search(CKeyArray* self, const char* key, u8* result) {
    char errstr[25];
    CKeyEntry* found = CKeyArray_BinarySearch(self, key, self->entries, 0, static_cast<s16>(self->numEntries - 1));
    if (found == NULL) {
        *result = 0;
        FormatString(errstr, gGxtText_004C2D68);
        for (u16 i = 0; i < 25; i++) {
            gGxtText_00712278[i] = errstr[i];
        }
        return gGxtText_00712278;
    }
    *result = 1;
    return found->value;
}
#else
u16* CKeyArray_Search(CKeyArray* self, const char* key, u8* result) {
    char errstr[25];
    CKeyEntry* found = CKeyArray_BinarySearch(self, key, self->entries, 0, (s16)(self->numEntries - 1));
    if (found == NULL) {
        *result = 0;
        FormatString(errstr, gGxtText_004C2D68);
        for (u16 i = 0; i < 25; i++) {
            gGxtText_00712278[i] = errstr[i];
        }
        return gGxtText_00712278;
    }
    *result = 1;
    return found->value;
}
#endif

#ifdef NON_MATCHING
CKeyEntry* CKeyArray_BinarySearch(CKeyArray* self, const char* key, CKeyEntry* entries, s16 low, s16 high) __asm__("FUN_003fa3b8");
CKeyEntry* CKeyArray_BinarySearch(CKeyArray* self, const char* key, CKeyEntry* entries, s16 low, s16 high) {
    if (low > high) {
        return NULL;
    }
    u16 mid = static_cast<u16>((low + high) / 2);
    CKeyEntry* entry = &entries[mid];
    s32 diff = StrCmp(key, entry->key);
    if (diff == 0) {
        return entry;
    }
    if (diff < 0) {
        return CKeyArray_BinarySearch(self, key, entries, low, static_cast<s16>(mid - 1));
    }
    if (diff > 0) {
        return CKeyArray_BinarySearch(self, key, entries, static_cast<s16>(mid + 1), high);
    }
    return NULL;
}

void CData_Load(CData* self, u32 length, s32 file, s32* offset) __asm__("FUN_003fa4b8");
void CData_Load(CData* self, u32 length, s32 file, s32* offset) {
    self->numChars = static_cast<s32>(length >> 1);
    self->chars = static_cast<u16*>(OperatorNewArray(self->numChars * sizeof(u16)));
    u8* rawChars = reinterpret_cast<u8*>(self->chars);
    for (u32 i = 0; i < length; i++) {
        u8 byte;
        CFileMgr_Read(file, &byte, 1);
        rawChars[i] = byte;
        (*offset)++;
    }
}
#else
CKeyEntry* CKeyArray_BinarySearch(CKeyArray* self, const char* key, CKeyEntry* entries, s16 low, s16 high) {
    if (low > high) {
        return NULL;
    }
    u16 mid = (low + high) / 2;
    CKeyEntry* entry = &entries[mid];
    s32 diff = StrCmp(key, entry->key);
    if (diff == 0) {
        return entry;
    }
    if (diff < 0) {
        return CKeyArray_BinarySearch(self, key, entries, low, (s16)(mid - 1));
    }
    if (diff > 0) {
        return CKeyArray_BinarySearch(self, key, entries, (s16)(mid + 1), high);
    }
    return NULL;
}

void CData_Load(CData* self, u32 length, s32 file, s32* offset) {
    self->numChars = length >> 1;
    self->chars = (u16*)OperatorNewArray(self->numChars * 2);
    u32 i = 0;
    if (length != 0) {
        do {
            u8 byte;
            CFileMgr_Read(file, &byte, 1);
            ((u8*)self->chars)[i] = byte;
            i++;
            (*offset)++;
        } while (i < length);
    }
}
#endif

void GxtTextFn_003fa558(CData* self) {
    if (self->chars != NULL) {
        OperatorDeleteArray(self->chars);
        self->chars = NULL;
    }
    self->numChars = 0;
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
void CMissionTextOffsets_Load(CMissionTextOffsets* self, u32 length, s32 file, s32* offset) {
    u32 numEntries = length / sizeof(CMissionTextOffsetEntry);
    for (u32 i = 0; i < numEntries; i++) {
        for (u16 j = 0; j < sizeof(self->data[i].szMissionName); j++) {
            u8 byte;
            CFileMgr_Read(file, &byte, 1);
            self->data[i].szMissionName[j] = static_cast<char>(byte);
            (*offset)++;
        }
        u8 offsetBytes[4];
        for (u16 k = 0; k < sizeof(offsetBytes); k++) {
            CFileMgr_Read(file, &offsetBytes[k], 1);
            (*offset)++;
        }
        u32 missionOffset = static_cast<u32>(offsetBytes[0])
                          | (static_cast<u32>(offsetBytes[1]) << 8)
                          | (static_cast<u32>(offsetBytes[2]) << 16)
                          | (static_cast<u32>(offsetBytes[3]) << 24);
        self->data[i].offset = missionOffset;
    }
    self->size = static_cast<u16>(numEntries);
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fa598);
#endif

#ifdef NON_MATCHING
u16 CText_GetUpperCase(CText* self, u16 c) {
    switch (self->encoding) {
    case 'e':
        if (c >= 'a' && c <= 'z') {
            return static_cast<u16>(c - 32);
        }
        break;
    case 'f':
        if (c >= 'a' && c <= 'z') {
            return static_cast<u16>(c - 32);
        }
        if (c >= 128 && c <= 255) {
            return gGxtText_0048A3A8[c - 128];
        }
        break;
    case 'g':
    case 'i':
    case 's':
        if (c >= 'a' && c <= 'z') {
            return static_cast<u16>(c - 32);
        }
        if (c >= 128 && c <= 255) {
            return gGxtText_0048A2A8[c - 128];
        }
        break;
    default:
        break;
    }
    return c;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", func_003FA6D8);
#endif

#ifdef NON_MATCHING
char* UnicodeToAscii(u16* src) {
    s32 len = 0;
    if (src != NULL && *src != 0) {
        char* dst = gGxtText_00711F78;
        for (; src != NULL && len < 255 && *src != 0; src++, dst++, len++) {
            if (*src < 128) {
                *dst = static_cast<char>(*src);
            } else {
                *dst = '#';
            }
        }
    }
    gGxtText_00711F78[len] = '\0';
    return gGxtText_00711F78;
}

char* UnicodeToAsciiTruncated(u16* src) {
    s32 len = 0;
    if (src != NULL && *src != 0) {
        char* dst = gGxtText_00712078;
        for (; src != NULL && len < 255 && *src != 0; src++, dst++, len++) {
            *dst = static_cast<char>(*src);
        }
    }
    gGxtText_00712078[len] = '\0';
    return gGxtText_00712078;
}

char* UnicodeToAsciiForSaveLoad(u16* src) {
    s32 len = 0;
    if (src != NULL && *src != 0) {
        char* dst = gGxtText_00712178;
        for (; src != NULL && len < 256 && *src != 0; src++, dst++, len++) {
            if (*src < 256) {
                *dst = static_cast<char>(*src);
            } else {
                *dst = '#';
            }
        }
    }
    gGxtText_00712178[len] = '\0';
    return gGxtText_00712178;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fa798);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fa808);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fa868);
#endif

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_003FA8D8);

#ifdef NON_MATCHING
void CText_ReadChunkHeader(CText* self, ChunkHeader* buf, s32 file, s32* offset) __asm__("FUN_003fa8e0");
void CText_ReadChunkHeader(CText* self, ChunkHeader* buf, s32 file, s32* offset) {
    u8* raw = reinterpret_cast<u8*>(buf);
    for (u16 i = 0; i < sizeof(ChunkHeader); i++) {
        u8 byte;
        CFileMgr_Read(file, &byte, 1);
        raw[i] = byte;
        (*offset)++;
    }
}
#else
void CText_ReadChunkHeader(CText* self, ChunkHeader* buf, s32 file, s32* offset) {
    u8* raw = (u8*)buf;
    for (u16 i = 0; i < sizeof(ChunkHeader); i++) {
        u8 byte;
        CFileMgr_Read(file, &byte, 1);
        raw[i] = byte;
        (*offset)++;
    }
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
void CText_Load(CText* self) {
    char filename[32];
    ChunkHeader header;
    u8 dummy;
    s32 offset = 0;
    bool tkeyLoaded = false;
    bool tdatLoaded = false;

    self->bIsMissionTextLoaded = 0;
    self->bHasMissionTextOffsets = 0;
    CText_Unload(self);
    GxtTextFn_001790f0(gGxtText_004C2DB0);

    s32 language = static_cast<CMenuPrefs*>(CMenuPrefs_GetInstance())->m_nLanguage;
    switch (language) {
    case 0:
        FormatString(filename, gGxtText_004C2DB8);
        break;
    case 1:
        FormatString(filename, gGxtText_004C2DC8);
        break;
    case 2:
        FormatString(filename, gGxtText_004C2DD8);
        break;
    case 3:
        FormatString(filename, gGxtText_004C2DE8);
        break;
    case 4:
        FormatString(filename, gGxtText_004C2DF8);
        break;
    }

    s32 file = GxtTextFn_00179188(filename, gGxtText_004C2E08);

    do {
        CText_ReadChunkHeader(self, &header, file, &offset);
        if (header.size != 0) {
            if (GxtTextFn_0045d980(header.magic, gGxtText_004C2E10, 4) == 0) {
                CMissionTextOffsets_Load(&self->MissionTextOffsets, static_cast<u32>(header.size), file, &offset);
                self->bHasMissionTextOffsets = 1;
            } else if (GxtTextFn_0045d980(header.magic, gGxtText_004C2E18, 4) == 0) {
                CKeyArray_Load(&self->keyArray, static_cast<u32>(header.size), file, &offset);
                tkeyLoaded = true;
            } else if (GxtTextFn_0045d980(header.magic, gGxtText_004C2E20, 4) == 0) {
                CData_Load(&self->data, static_cast<u32>(header.size), file, &offset);
                tdatLoaded = true;
            } else {
                u32 skip = static_cast<u32>(header.size);
                u32 i = 0;
                if (skip != 0) {
                    do {
                        CFileMgr_Read(file, &dummy, 1);
                        i++;
                        offset++;
                    } while (i < skip);
                }
            }
        }
    } while (!tkeyLoaded || !tdatLoaded);

    CKeyArray_Update(&self->keyArray, reinterpret_cast<u32>(self->data.chars));
    GxtTextFn_00179208(file);
    GxtTextFn_001790f0(gGxtText_004C2D68);
    self->bIsLoaded = 1;

    if (gTextObject == NULL) {
        gTextObject = CText_Construct(static_cast<CText*>(AllocMemory(5000)));
    }
    GxtTextFn_003aea70(self->m_aOpenCDText, Text_Get(gTextObject, gGxtText_004C2E28), 0xFF);

    if (gTextObject == NULL) {
        gTextObject = CText_Construct(static_cast<CText*>(AllocMemory(5000)));
    }
    GxtTextFn_003aea70(self->m_aWrongCDText, Text_Get(gTextObject, gGxtText_004C2E30), 0xFF);

    if (gTextObject == NULL) {
        gTextObject = CText_Construct(static_cast<CText*>(AllocMemory(5000)));
    }
    GxtTextFn_003aea70(self->m_aNoCDText, Text_Get(gTextObject, gGxtText_004C2E38), 0xFF);

    if (gTextObject == NULL) {
        gTextObject = CText_Construct(static_cast<CText*>(AllocMemory(5000)));
    }
    GxtTextFn_003aea70(self->m_aLoadIn2Text, Text_Get(gTextObject, gGxtText_004C2E40), 0xFF);

    if (gTextObject == NULL) {
        gTextObject = CText_Construct(static_cast<CText*>(AllocMemory(5000)));
    }
    GxtTextFn_003aea70(self->m_aCDErrorText, Text_Get(gTextObject, gGxtText_004C2E48), 0xFF);

    self->m_bUnknown991 = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fa960);
#endif

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_003FAD80);

void GxtTextFn_003fad88(CText* self, char* outName) {
    StrCpy(outName, self->szMissionTableName);
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
void CText_LoadMissionText(CText* self, const char* missionTableName) {
    char message[112];
    char filename[32];
    char tableCheck[8];
    u8 dummy;
    s32 offset;
    bool found = false;
    bool tkeyLoaded = false;
    bool tdatLoaded = false;

    GxtTextFn_003b1070();
    GxtTextFn_003fa298(&self->mission_keyArray);
    GxtTextFn_003fa558(&self->mission_data);
    self->bIsMissionTextLoaded = 0;
    for (u16 i = 0; i < 8; i++) {
        self->szMissionTableName[i] = 0;
    }

    u16 missionTableId = 0;
    for (; missionTableId < self->MissionTextOffsets.size; missionTableId++) {
        if (StrCmp(self->MissionTextOffsets.data[missionTableId].szMissionName,
                         missionTableName) == 0) {
            found = true;
            break;
        }
    }

    FormatString(message, gGxtText_004C2E68, missionTableName);
    if (!found) {
        return;
    }

    GxtTextFn_001790f0(gGxtText_004C2DB0);
    s32 language = static_cast<CMenuPrefs*>(CMenuPrefs_GetInstance())->m_nLanguage;
    switch (language) {
    case 0:
        FormatString(filename, gGxtText_004C2DB8);
        break;
    case 1:
        FormatString(filename, gGxtText_004C2DC8);
        break;
    case 2:
        FormatString(filename, gGxtText_004C2DD8);
        break;
    case 3:
        FormatString(filename, gGxtText_004C2DE8);
        break;
    case 4:
        FormatString(filename, gGxtText_004C2DF8);
        break;
    default:
        break;
    }

    CTimer_Suspend();
    u32 fileOffset = self->MissionTextOffsets.data[static_cast<s16>(missionTableId)].offset;
    s32 file = GxtTextFn_00179188(filename, gGxtText_004C2E08);
    GxtTextFn_001791d8(file, static_cast<s32>(fileOffset), 0);
    offset = 0;
    for (u16 i = 0; i < 8; i++) {
        CFileMgr_Read(file, &tableCheck[i], 1);
        offset++;
    }
    if (GxtTextFn_0045d980(tableCheck, missionTableName, 8) != 0) {
        FormatString(message, gGxtText_004C2E98, missionTableName);
    }

    do {
        ChunkHeader header;
        CText_ReadChunkHeader(self, &header, file, &offset);
        if (header.size != 0) {
            if (GxtTextFn_0045d980(header.magic, gGxtText_004C2E18, 4) == 0) {
                CKeyArray_Load(&self->mission_keyArray, static_cast<u32>(header.size), file, &offset);
                tkeyLoaded = true;
            } else if (GxtTextFn_0045d980(header.magic, gGxtText_004C2E20, 4) == 0) {
                CData_Load(&self->mission_data, static_cast<u32>(header.size), file, &offset);
                tdatLoaded = true;
            } else {
                u32 skip = static_cast<u32>(header.size);
                for (u32 j = 0; j < skip; j++) {
                    CFileMgr_Read(file, &dummy, 1);
                    offset++;
                }
            }
        }
    } while (!tkeyLoaded || !tdatLoaded);

    CKeyArray_Update(&self->mission_keyArray, reinterpret_cast<u32>(self->mission_data.chars));
    GxtTextFn_00179208(file);
    CTimer_Resume();
    GxtTextFn_001790f0(gGxtText_004C2D68);
    StrCpy(self->szMissionTableName, missionTableName);
    self->bIsMissionTextLoaded = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fadb0);
#endif

#ifdef NON_MATCHING
void CText_Unload(CText* self) {
    self->bIsLoaded = 0;
    GxtTextFn_003b1070();
    GxtTextFn_003fa298(&self->keyArray);
    GxtTextFn_003fa558(&self->data);
    GxtTextFn_003fa298(&self->mission_keyArray);
    GxtTextFn_003fa558(&self->mission_data);
    self->bIsMissionTextLoaded = 0;
    for (u16 i = 0; i < 8; i++) {
        self->szMissionTableName[i] = 0;
    }
}
#else
void CText_Unload(CText* self) {
    self->bIsLoaded = 0;
    GxtTextFn_003b1070();
    GxtTextFn_003fa298(&self->keyArray);
    GxtTextFn_003fa558(&self->data);
    GxtTextFn_003fa298(&self->mission_keyArray);
    GxtTextFn_003fa558(&self->mission_data);
    self->bIsMissionTextLoaded = 0;
    for (u16 i = 0; i < 8; i++) {
        self->szMissionTableName[i] = 0;
    }
}
#endif
__asm__(".balign 16\n");

u16* Text_Get(CText* self, const char* key) {
    u8 result = 0;
    u16* outstr = CKeyArray_Search(&self->keyArray, key, &result);
    if (!result && self->bHasMissionTextOffsets && self->bIsMissionTextLoaded) {
        outstr = CKeyArray_Search(&self->mission_keyArray, key, &result);
    }
    return outstr;
}

u8 GxtTextFn_003fb218(CText* self, const char* key) {
    u8 result = 0;
    CKeyArray_Search(&self->keyArray, key, &result);
    if (!result && self->bHasMissionTextOffsets && self->bIsMissionTextLoaded) {
        CKeyArray_Search(&self->mission_keyArray, key, &result);
    }
    return result;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_003FB288);

#ifdef NON_MATCHING
void StripTextFormatting(u16* str) {
    u16 buffer[256];
    GxtTextFn_001a76f8(buffer, str);

    s32 length = 0;
    u16* src = buffer;
    while (*src != 0) {
        if (*src == '~') {
            src++;
            if (*src == '~') {
                src++;
            } else {
                src++;
                while (*src != '~') {
                    src++;
                }
                src++;
            }
        } else {
            str[length++] = *src++;
        }
    }
    str[length] = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fb290);
#endif

#ifdef NON_MATCHING
CText* CText_Construct(CText* self) {
    self->keyArray.entries = NULL;
    self->keyArray.numEntries = 0;
    self->data.chars = NULL;
    self->data.numChars = 0;
    self->mission_keyArray.entries = NULL;
    self->mission_keyArray.numEntries = 0;
    self->mission_data.chars = NULL;
    self->mission_data.numChars = 0;
    self->MissionTextOffsets.size = 0;
    self->encoding = 'e';
    self->bIsMissionTextLoaded = 0;
    self->bHasMissionTextOffsets = 0;
    self->m_bUnknown991 = 0;
    self->bIsLoaded = 0;
    for (u16 i = 0; i < 8; i++) {
        self->szMissionTableName[i] = 0;
    }
    for (u16 i = 0; i < 25; i++) {
        gGxtText_00712278[i] = 0;
    }
    return self;
}
#else
CText* CText_Construct(CText* self) {
    self->keyArray.entries = NULL;
    self->keyArray.numEntries = 0;
    self->data.chars = NULL;
    self->data.numChars = 0;
    self->mission_keyArray.entries = NULL;
    self->mission_keyArray.numEntries = 0;
    self->mission_data.chars = NULL;
    self->mission_data.numChars = 0;
    self->MissionTextOffsets.size = 0;
    self->encoding = 'e';
    self->bIsMissionTextLoaded = 0;
    self->bHasMissionTextOffsets = 0;
    self->m_bUnknown991 = 0;
    self->bIsLoaded = 0;
    for (u16 i = 0; i < 8; i++) {
        self->szMissionTableName[i] = 0;
    }
    for (u16 i = 0; i < 25; i++) {
        gGxtText_00712278[i] = 0;
    }
    return self;
}
#endif

#ifdef NON_MATCHING
u16* CText_GetCDErrorText(CText* self) {
    return self->m_aCDErrorText;
}
#else
s32 GxtTextFn_003fb3d8(s32 p) { return p + 0x992; }
#endif

#ifdef NON_MATCHING
u16* CText_GetLoadIn2Text(CText* self) __asm__("FUN_003fb3e0");
u16* CText_GetLoadIn2Text(CText* self) {
    return self->m_aLoadIn2Text;
}
#else
s32 CText_GetLoadIn2Text(s32 p) { return p + 0xB90; }
#endif

#ifdef NON_MATCHING
u16* CText_GetWrongCDText(CText* self) __asm__("FUN_003fb3e8");
u16* CText_GetWrongCDText(CText* self) {
    return self->m_aWrongCDText;
}
#else
s32 CText_GetWrongCDText(s32 p) { return p + 0xD8E; }
#endif

#ifdef NON_MATCHING
u16* CText_GetOpenCDText(CText* self) __asm__("FUN_003fb3f0");
u16* CText_GetOpenCDText(CText* self) {
    return self->m_aOpenCDText;
}
#else
s32 CText_GetOpenCDText(s32 p) { return p + 0xF8C; }
#endif

#ifdef NON_MATCHING
u16* CText_GetNoCDText(CText* self) __asm__("FUN_003fb3f8");
u16* CText_GetNoCDText(CText* self) {
    return self->m_aNoCDText;
}
#else
s32 CText_GetNoCDText(s32 p) { return p + 0x118A; }
#endif

#ifdef NON_MATCHING
u8 CText_GetUnknown991(CText* self) __asm__("FUN_003fb400");
u8 CText_GetUnknown991(CText* self) {
    return self->m_bUnknown991;
}
#else
u8 CText_GetUnknown991(u32 p) { return *(u8*)(p + 0x991); }
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void InitOcclusionTables(void) {
    for (u32 i = 0; i < 256; i++) {
        gGxtText_0074B6E8[i] = 0;
        gGxtText_0074B7E8[i] = 0;
    }
    gGxtText_0074B7E8[0x88] = 1;
    gGxtText_0074B6E8[0x88] = 1;
    gGxtText_0074B6E8[0x45] = 1;
    gGxtText_0074B6E8[0x55] = 1;
    gGxtText_0074B6E8[0x56] = 1;
    gGxtText_0074B6E8[0x66] = 1;
    gGxtText_0074B6E8[0x47] = 1;
    gGxtText_0074B6E8[0x67] = 1;
    gGxtText_0074B6E8[0x77] = 1;
    gGxtText_0074B6E8[0x78] = 1;
    gGxtText_0074B7E8[0x44] = 1;
    gGxtText_0074B7E8[0x45] = 1;
    gGxtText_0074B7E8[0x55] = 1;
    gGxtText_0074B7E8[0x56] = 1;
    gGxtText_0074B7E8[0x66] = 1;
    gGxtText_0074B7E8[0x67] = 1;
    gGxtText_0074B7E8[0x77] = 1;
    gGxtText_0074B7E8[0x87] = 1;
    gGxtText_0074B7E8[0x68] = 1;
    gGxtText_0074B7E8[0x78] = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fb408);
#endif

#ifdef NON_MATCHING
CSimpleModelInfo* CSimpleModelInfo_GetRelatedModel(CSimpleModelInfo* self) __asm__("FUN_003fb4a0");
CSimpleModelInfo* CSimpleModelInfo_GetRelatedModel(CSimpleModelInfo* self) {
    return self->m_relatedModel;
}
#else
u32 CSimpleModelInfo_GetRelatedModel(u32 p) { return *(u32*)(p + 0x3c); }
#endif

#ifdef NON_MATCHING
void CWeaponModelInfo_SetAnimFile(CWeaponModelInfo* self, const char* name) __asm__("FUN_003fb4a8");
void CWeaponModelInfo_SetAnimFile(CWeaponModelInfo* self, const char* name) {
    if (StrCaseCmp(name, gGxtText_004C2F50) != 0) {
        char* copy = static_cast<char*>(OperatorNewArray(StrLen(name) + 1));
        self->m_animFileName = copy;
        StrCpy(copy, name);
    }
}
#else
void CWeaponModelInfo_SetAnimFile(u8* p, const char* s) {
    if (StrCaseCmp(s, gGxtText_004C2F50) != 0) {
        char* copy = (char*)OperatorNewArray(StrLen(s) + 1);
        *(char**)(p + 0x40) = copy;
        StrCpy(copy, s);
    }
}
#endif

#ifdef NON_MATCHING
void CWeaponModelInfo_ConvertAnimFileIndex(CWeaponModelInfo* self) __asm__("FUN_003fb510");
void CWeaponModelInfo_ConvertAnimFileIndex(CWeaponModelInfo* self) {
    if (self->m_animFileIndex != -1) {
        if (gAnimManager == 0) {
            CAnimManager_Alloc();
        }
        s32 animFileIndex = CAnimManager_GetAnimationBlockIndex(gAnimManager, self->m_animFileIndex);
        if (self->m_animFileName != NULL) {
            OperatorDeleteArray(self->m_animFileName);
        }
        self->m_animFileIndex = animFileIndex;
    }
}
#else
void CWeaponModelInfo_ConvertAnimFileIndex(u8* p) {
    if (*(s32*)(p + 0x40) != -1) {
        if (gAnimManager == 0) {
            CAnimManager_Alloc();
        }
        s32 res = CAnimManager_GetAnimationBlockIndex(gAnimManager, *(s32*)(p + 0x40));
        if (*(void**)(p + 0x40) != NULL) {
            OperatorDeleteArray(*(void**)(p + 0x40));
        }
        *(s32*)(p + 0x40) = res;
    }
}
#endif

#ifdef NON_MATCHING
void CWeaponModelInfo_StaticInit(s32 initialize, u32 priority) {
    if (priority == 0xFFFF && initialize != 0) {
        GxtTextFn_001ce8e0(&gGxtText_007122B0, MITYPE_WEAPON);
        gGxtText_007122B0.m_animFileIndex = -1;
        gGxtText_007122B0.vtable = gGxtText_00491938;
        GxtTextFn_00324950(gGxtText_007122F8, gGxtText_004C2F58, &gGxtText_007122B0, sizeof(CBaseModelInfo));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fb580);
#endif

void GxtTextFn_003fb5f0(void) { CWeaponModelInfo_StaticInit(1, 0xFFFF); }

#ifdef NON_MATCHING
bool CalcScreenCoors(const CVectorPad* in, CVectorPad* out, f32* outWidth, f32* outHeight) {
    const CMatrix& mat = TheCamera.m_placeable.m_matrix;
    CVectorPad projected = mat * *in;
    *out = projected;
    if (projected.z > 1.0f) {
        f32 invZ = 1.0f / projected.z;
        out->x = projected.x * 640.0f * invZ;
        out->y = projected.y * 448.0f * invZ;
        *outWidth = invZ * 640.0f;
        *outHeight = invZ * 448.0f;
        *outWidth = *outWidth * (70.0f / CDraw_ms_fFOV);
        *outHeight = *outHeight * (70.0f / CDraw_ms_fFOV);
        return true;
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fb610);
#endif

#ifdef NON_MATCHING
bool CalcScreenCoorsNoSize(const CVectorPad* in, CVectorPad* out) {
    const CMatrix& mat = TheCamera.m_placeable.m_matrix;
    *out = mat * *in;
    if (out->z > 1.0f) {
        f32 invZ = 1.0f / out->z;
        out->x = out->x * 640.0f * invZ;
        out->y = out->y * 448.0f * invZ;
    }
    return out->z > 1.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fb778);
#endif

#ifdef NON_MATCHING
s32 DoesInfiniteLineCrossFiniteLine(f32 p1X, f32 p1Y, f32 p2X, f32 p2Y,
                                    f32 lineX, f32 lineY, f32 lineDX, f32 lineDY) {
    f32 d1 = (p1X - lineX) * lineDY - (p1Y - lineY) * lineDX;
    f32 d2 = (p2X - lineX) * lineDY - (p2Y - lineY) * lineDX;
    return (d1 * d2) < 0.0f;
}
#else
s32 DoesInfiniteLineCrossFiniteLine(f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 dx, f32 dy) {
    f32 d1 = (x1 - x3) * dy - (y1 - y3) * dx;
    f32 d2 = (x2 - x3) * dy - (y2 - y3) * dx;
    return (d1 * d2) < 0.0f;
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
bool DoesInfiniteLineTouchScreen(f32 lineX, f32 lineY, f32 lineDX, f32 lineDY) {
    const f32 screenWidth = 640.0f;
    const f32 screenHeight = 448.0f;

    if (lineX > 0.0f && lineY > 0.0f && lineX < screenWidth && lineY < screenHeight) {
        return true;
    }
    if (DoesInfiniteLineCrossFiniteLine(0.0f, 0.0f, screenWidth, 0.0f,
                                        lineX, lineY, lineDX, lineDY) != 0) {
        return true;
    }
    if (DoesInfiniteLineCrossFiniteLine(0.0f, 0.0f, 0.0f, screenHeight,
                                        lineX, lineY, lineDX, lineDY) != 0) {
        return true;
    }
    if (DoesInfiniteLineCrossFiniteLine(screenWidth, 0.0f, screenWidth, screenHeight,
                                        lineX, lineY, lineDX, lineDY) != 0) {
        return true;
    }
    if (DoesInfiniteLineCrossFiniteLine(0.0f, screenHeight, screenWidth, screenHeight,
                                        lineX, lineY, lineDX, lineDY) != 0) {
        return true;
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fb8e8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void COcclusion_Init(u32 numOccluders, u32 occluders) {
    gGxtText_004CD668 = numOccluders;
    gGxtText_004CD66C = occluders;
    gGxtText_0048A4A8 = -1;
    gGxtText_0048A4AA = -1;
    gGxtText_0048A4AC = -1;
    gGxtText_0048A4AE = -1;
}
#else
void COcclusion_Init(u32 a, u32 b) {
    gGxtText_004CD668 = a;
    gGxtText_004CD66C = b;
    gGxtText_0048A4A8 = -1;
    gGxtText_0048A4AA = -1;
    gGxtText_0048A4AC = -1;
    gGxtText_0048A4AE = -1;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
bool IsPointInsideLine(f32 lineX, f32 lineY, f32 lineDX, f32 lineDY,
                       f32 pX, f32 pY, f32 area) {
    f32 dist = (pX - lineX) * lineDY - (pY - lineY) * lineDX;
    if (dist < area) {
        return false;
    }
    return true;
}
#else
s32 FUN_003fba90(f32 p1, f32 p2, f32 p3, f32 p4, f32 p5, f32 p6, f32 p7) {
    f32 r = (p5 - p1) * p4 - (p6 - p2) * p3;
    if (r < p7)
        return 0;
    return 1;
}
#endif

#ifdef NON_MATCHING
static inline CRadarNode* GetOccluder(s16 index) {
    return reinterpret_cast<CRadarNode*>(gGxtText_004CD66C) + index;
}

void COcclusion_ProcessBeforeRendering(void) {
    extern u32 CGame_currArea __asm__("D_00489F7C");
    extern f32 gGxtText_0074B964[];
    enum { kEntryFloatStride = sizeof(CLineListEntry) / sizeof(f32) };

    gGxtText_004CD670 = 0;
    if (CGame_currArea != 0) {
        return;
    }

    if (gGxtText_0048A4AC == -1) {
        gGxtText_0048A4AE = -1;
        gGxtText_0048A4AC = gGxtText_0048A4A8;
    }

    if (gGxtText_0048A4AC != -1) {
        for (s32 i = 0; i < 16 && gGxtText_0048A4AC != -1; i++) {
            s16 currentIndex = gGxtText_0048A4AC;
            if (COccluder_NearCamera(GetOccluder(currentIndex)) == 0) {
                gGxtText_0048A4AE = currentIndex;
                gGxtText_0048A4AC = GetOccluder(currentIndex)->listIndex;
            } else {
                s16 nextIndex = GetOccluder(currentIndex)->listIndex;
                if (gGxtText_0048A4AE == -1) {
                    gGxtText_0048A4A8 = nextIndex;
                } else {
                    GetOccluder(gGxtText_0048A4AE)->listIndex = nextIndex;
                }
                gGxtText_0048A4AC = nextIndex;
                GetOccluder(currentIndex)->listIndex = gGxtText_0048A4AA;
                gGxtText_0048A4AA = currentIndex;
            }
        }
    }

    s16 prevIndex = -1;
    s16 currentIndex = gGxtText_0048A4AA;
    while (currentIndex != -1) {
        s16 nodeIndex = currentIndex;

        if (gGxtText_004CD670 < 0x30) {
            if (COccluder_ProcessOneOccluder(GetOccluder(nodeIndex), &gGxtText_0074B8E8[gGxtText_004CD670]) != 0) {
                gGxtText_004CD670++;
            }
        }

        if (COccluder_NearCamera(GetOccluder(nodeIndex)) == 0) {
            s16 nextIndex = GetOccluder(nodeIndex)->listIndex;
            if (prevIndex == -1) {
                gGxtText_0048A4AA = nextIndex;
            } else {
                GetOccluder(prevIndex)->listIndex = nextIndex;
            }
            GetOccluder(nodeIndex)->listIndex = gGxtText_0048A4A8;
            gGxtText_0048A4A8 = nodeIndex;
            currentIndex = nextIndex;
        } else {
            prevIndex = nodeIndex;
            currentIndex = GetOccluder(nodeIndex)->listIndex;
        }
    }

    for (s32 i = 0; i < gGxtText_004CD670; i++) {
        for (s32 j = 0; j < gGxtText_004CD670; j++) {
            if (i != j) {
                if (gGxtText_0074B964[j * kEntryFloatStride] < gGxtText_0074B964[i * kEntryFloatStride]) {
                    if (COcclusion_OccluderHidesBehind(&gGxtText_0074B8E8[i].lines, &gGxtText_0074B8E8[j].lines) != 0) {
                        for (s32 k = i; k < gGxtText_004CD670 - 1; k++) {
                            gGxtText_0074B8E8[k] = gGxtText_0074B8E8[k + 1];
                        }
                        gGxtText_004CD670--;
                        i--;
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fbac0);
#endif

#ifdef NON_MATCHING
bool COcclusion_OccluderHidesBehind(CLineList* occ1, CLineList* occ2) {
    for (s32 i = 0; i < occ1->count; i++) {
        CLine* line1 = &occ1->lines[i];
        for (s32 j = 0; j < occ2->count; j++) {
            CLine* line2 = &occ2->lines[j];
            if (!IsPointInsideLine(line2->x1, line2->y1, line2->x2, line2->y2,
                                   line1->x1, line1->y1, 0.0f)) {
                return false;
            }
            f32 length = line1->pad10;
            f32 endX = line1->x1 + line1->x2 * length;
            f32 endY = line1->y1 + line1->y2 * length;
            if (!IsPointInsideLine(line2->x1, line2->y1, line2->x2, line2->y2,
                                   endX, endY, 0.0f)) {
                return false;
            }
        }
    }
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fbec0);
#endif

#ifdef NON_MATCHING
s32 COccluder_ProcessOneOccluder(CRadarNode* node, CLineListEntry* entry) {
    const f32 kRadarAngleScale = 9.58738e-5f;
    f32 scaleX;
    f32 scaleY;

    entry->lines.count = 0;

    CVectorPad center((f32)node->x, (f32)node->y, (f32)node->z);
    if (CalcScreenCoors(&center, &gGxtText_00712390, &scaleX, &scaleY) == 0) {
        return 0;
    }
    if (gGxtText_00712390.z < -150.0f || gGxtText_00712390.z > 300.0f) {
        return 0;
    }

    s16 extent = node->width < node->length ? node->length : node->width;
    entry->distance = gGxtText_00712390.z + (f32)extent * 0.35f;

    f32 angle = (f32)(u16)node->angle * kRadarAngleScale;
    f32 sinHalf = GameSin(angle) * 0.5f;
    f32 cosHalf = GameCos(angle) * 0.5f;

    CVectorPad axis0((f32)node->length * sinHalf,
                     -(f32)node->length * cosHalf, 0.0f);
    CVectorPad axis1((f32)node->width * cosHalf,
                     (f32)node->width * sinHalf, 0.0f);
    CVectorPad axis2(0.0f, 0.0f, (f32)node->height * 0.5f);

    const CVectorPad& camPos = TheCamera.m_matrix.pos;
    CVectorPad rel = center - camPos;

    bool facePos0 = ((rel.x + axis0.x) * axis0.x +
                     (rel.y + axis0.y) * axis0.y) < 0.0f;
    bool faceNeg0 = ((rel.x - axis0.x) * -axis0.x +
                     (rel.y - axis0.y) * -axis0.y) < 0.0f;
    bool facePos1 = ((rel.x + axis1.x) * axis1.x +
                     (rel.y + axis1.y) * axis1.y) < 0.0f;
    bool faceNeg1 = ((rel.x - axis1.x) * -axis1.x +
                     (rel.y - axis1.y) * -axis1.y) < 0.0f;
    bool facePos2 = (rel.z + axis2.z) * axis2.z < 0.0f;
    bool faceNeg2 = (rel.z - axis2.z) * -axis2.z < 0.0f;

    gGxtText_00712310[0] = center + axis0 + axis1 + axis2;
    gGxtText_00712310[1] = center - axis0 + axis1 + axis2;
    gGxtText_00712310[2] = center + axis0 - axis1 + axis2;
    gGxtText_00712310[3] = center - axis0 - axis1 + axis2;
    gGxtText_00712310[4] = center + axis0 + axis1 - axis2;
    gGxtText_00712310[5] = center - axis0 + axis1 - axis2;
    gGxtText_00712310[6] = center + axis0 - axis1 - axis2;
    gGxtText_00712310[7] = center - axis0 - axis1 - axis2;

    for (s32 i = 0; i < 8; i++) {
        gGxtText_00712420[i] = CalcScreenCoors(&gGxtText_00712310[i], &gGxtText_007123A0[i], &scaleX, &scaleY);
    }

    gGxtText_00712440 = 999999.875f;
    gGxtText_00712444 = -999999.875f;
    gGxtText_00712448 = 999999.875f;
    gGxtText_0071244C = -999999.875f;

    if (facePos0 != facePos1 && COccluder_ProcessLineSegment(node, 0, 4, entry) != 0) return 0;
    if (facePos0 != faceNeg1 && COccluder_ProcessLineSegment(node, 2, 6, entry) != 0) return 0;
    if (facePos0 != facePos2 && COccluder_ProcessLineSegment(node, 0, 2, entry) != 0) return 0;
    if (facePos0 != faceNeg2 && COccluder_ProcessLineSegment(node, 4, 6, entry) != 0) return 0;
    if (faceNeg0 != facePos1 && COccluder_ProcessLineSegment(node, 1, 5, entry) != 0) return 0;
    if (faceNeg0 != faceNeg1 && COccluder_ProcessLineSegment(node, 3, 7, entry) != 0) return 0;
    if (faceNeg0 != facePos2 && COccluder_ProcessLineSegment(node, 1, 3, entry) != 0) return 0;
    if (faceNeg0 != faceNeg2 && COccluder_ProcessLineSegment(node, 5, 7, entry) != 0) return 0;
    if (facePos1 != facePos2 && COccluder_ProcessLineSegment(node, 0, 1, entry) != 0) return 0;
    if (faceNeg1 != facePos2 && COccluder_ProcessLineSegment(node, 2, 3, entry) != 0) return 0;
    if (faceNeg1 != faceNeg2 && COccluder_ProcessLineSegment(node, 6, 7, entry) != 0) return 0;
    if (facePos1 != faceNeg2 && COccluder_ProcessLineSegment(node, 4, 5, entry) != 0) return 0;

    if (gGxtText_00712444 - gGxtText_00712440 < 64.0f) {
        return 0;
    }
    if (gGxtText_0071244C - gGxtText_00712448 < 31.36f) {
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fbfc8);
#endif

#ifdef NON_MATCHING
static inline f32 AbsF32(f32 value) {
    return value < 0.0f ? -value : value;
}

static inline f32 GetCameraSpaceZ(const CMatrix& mat, const CVectorPad& pos) {
    return mat.right.z * pos.x + mat.up.z * pos.y + mat.at.z * pos.z + mat.pos.z;
}

bool COccluder_ProcessLineSegment(CRadarNode* node, s32 corner1, s32 corner2, CLineListEntry* entry) {
    (void)node;
    CVectorPad screen1;
    CVectorPad screen2;
    f32 minX = gGxtText_00712440;
    f32 maxX = gGxtText_00712444;
    f32 minY = gGxtText_00712448;
    f32 maxY = gGxtText_0071244C;

    if (gGxtText_00712420[corner1] == 0) {
        if (gGxtText_00712420[corner2] == 0) {
            return false;
        }
        const CMatrix& mat = TheCamera.m_placeable.m_matrix;
        f32 clipDist2 = AbsF32(GetCameraSpaceZ(mat, gGxtText_00712310[corner2]) - 1.1f);
        f32 clipDist1 = AbsF32(GetCameraSpaceZ(mat, gGxtText_00712310[corner1]) - 1.1f);
        f32 ratio = clipDist2 / (clipDist1 + clipDist2);
        f32 invRatio = 1.0f - ratio;
        CVectorPad clipped;
        clipped.x = ratio * gGxtText_00712310[corner1].x + invRatio * gGxtText_00712310[corner2].x;
        clipped.y = ratio * gGxtText_00712310[corner1].y + invRatio * gGxtText_00712310[corner2].y;
        clipped.z = ratio * gGxtText_00712310[corner1].z + invRatio * gGxtText_00712310[corner2].z;
        f32 scaleX;
        f32 scaleY;
        if (CalcScreenCoors(&clipped, &screen1, &scaleX, &scaleY) == 0) {
            return true;
        }
    } else {
        screen1 = gGxtText_007123A0[corner1];
    }

    if (gGxtText_00712420[corner2] == 0) {
        const CMatrix& mat = TheCamera.m_placeable.m_matrix;
        f32 clipDist1 = AbsF32(GetCameraSpaceZ(mat, gGxtText_00712310[corner1]) - 1.1f);
        f32 clipDist2 = AbsF32(GetCameraSpaceZ(mat, gGxtText_00712310[corner2]) - 1.1f);
        f32 ratio = clipDist1 / (clipDist1 + clipDist2);
        f32 invRatio = 1.0f - ratio;
        CVectorPad clipped;
        clipped.x = ratio * gGxtText_00712310[corner1].x + invRatio * gGxtText_00712310[corner2].x;
        clipped.y = ratio * gGxtText_00712310[corner1].y + invRatio * gGxtText_00712310[corner2].y;
        clipped.z = ratio * gGxtText_00712310[corner1].z + invRatio * gGxtText_00712310[corner2].z;
        f32 scaleX;
        f32 scaleY;
        if (CalcScreenCoors(&clipped, &screen2, &scaleX, &scaleY) == 0) {
            return true;
        }
    } else {
        screen2 = gGxtText_007123A0[corner2];
    }

    if (screen1.x < minX) minX = screen1.x;
    if (screen2.x < minX) minX = screen2.x;
    if (screen1.x > maxX) maxX = screen1.x;
    if (screen2.x > maxX) maxX = screen2.x;
    if (screen1.y < minY) minY = screen1.y;
    if (screen2.y < minY) minY = screen2.y;
    if (screen1.y > maxY) maxY = screen1.y;
    if (screen2.y > maxY) maxY = screen2.y;
    gGxtText_00712440 = minX;
    gGxtText_00712444 = maxX;
    gGxtText_00712448 = minY;
    gGxtText_0071244C = maxY;

    f32 originX = screen1.x;
    f32 originY = screen1.y;
    f32 dx = screen2.x - screen1.x;
    f32 dy = screen2.y - screen1.y;

    if (!IsPointInsideLine(originX, originY, dx, dy, gGxtText_00712390.x, gGxtText_00712390.y, 0.0f)) {
        originX += dx;
        originY += dy;
        dx = -dx;
        dy = -dy;
    }

    f32 magnitude = CVectorSqrt(dx * dx + dy * dy);
    f32 directionX = dx / magnitude;
    f32 directionY = dy / magnitude;
    CLine* line = &entry->lines.lines[entry->lines.count];
    line->x1 = originX;
    line->y1 = originY;
    line->x2 = directionX;
    line->y2 = directionY;
    line->pad10 = magnitude;

    if (!DoesInfiniteLineTouchScreen(originX, originY, directionX, directionY)) {
        return !IsPointInsideLine(originX, originY, directionX, directionY, 320.0f, 224.0f, 0.0f);
    }
    entry->lines.count++;
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fc978);
#endif

#ifdef NON_MATCHING
bool COccluder_NearCamera(CRadarNode* node) {
    f32 x = (f32)node->x;
    f32 y = (f32)node->y;
    f32 z = (f32)node->z;
    f32 dx = TheCamera.m_matrix.pos.x - x;
    f32 dy = TheCamera.m_matrix.pos.y - y;
    f32 dz = TheCamera.m_matrix.pos.z - z;
    f32 dist = CVectorSqrt(dx * dx + dy * dy + dz * dz);
    s16 extent = node->width < node->length ? node->length : node->width;
    return dist - (f32)extent * 0.5f < 250.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fce88);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CActiveOccluder_IsPointWithin(CLineList* self, f32 pX, f32 pY, f32 area) {
    for (s32 i = 0; i < self->count; i++) {
        CLine* line = &self->lines[i];
        if (!IsPointInsideLine(line->x1, line->y1, line->x2, line->y2, pX, pY, area)) {
            return 0;
        }
    }
    return 1;
}
#else
s32 CActiveOccluder_IsPointWithin(CLineList* self, f32 p1, f32 p2, f32 p3) {
    for (s32 i = 0; i < self->count; i++) {
        CLine* line = &self->lines[i];
        if (FUN_003fba90(line->x1, line->y1, line->x2, line->y2, p1, p2, p3) == 0) {
            return 0;
        }
    }
    return 1;
}
#endif

#ifdef NON_MATCHING
s32 CEntity_IsEntityOccluded(CEntity* self) {
    if (gGxtText_004CD670 == 0) {
        return 0;
    }

    CColModel* colModel = ms_modelInfoPtrs[self->m_nModelIndex]->GetColModel();
    const CMatrix& matrix = self->m_matrix;

    CVectorPad centerWorld = matrix * colModel->m_boundSphere.m_vecCenter;
    CVectorPad screen;
    f32 scaleX;
    f32 scaleY;
    if (CalcScreenCoors(&centerWorld, &screen, &scaleX, &scaleY) == 0) {
        return 0;
    }

    f32 maxScale = scaleX < scaleY ? scaleY : scaleX;
    f32 extent = maxScale * colModel->m_boundSphere.m_fRadius * 0.9f;
    f32 margin = colModel->m_boundSphere.m_fRadius * 0.85f;

    for (s32 i = 0; i < gGxtText_004CD670; i++) {
        CLineListEntry* entry = &gGxtText_0074B8E8[i];
        if (entry->distance < screen.z - margin) {
            if (CActiveOccluder_IsPointWithin(&entry->lines, screen.x, screen.y, extent) != 0) {
                return 1;
            }
            if (CActiveOccluder_IsPointWithin(&entry->lines, screen.x, screen.y, 0.0f) != 0) {
                CVectorPad minWorld = matrix * colModel->m_boundBox.m_vecMin;
                CVectorPad maxWorld = matrix * colModel->m_boundBox.m_vecMax;
                bool occluded = false;

                CVectorPad test = minWorld;
                if (CalcScreenCoorsNoSize(&test, &screen) != 0) {
                    if (CActiveOccluder_IsPointWithin(&entry->lines, screen.x, screen.y, 0.0f) == 0) {
                        occluded = true;
                    }
                }
                if (!occluded) {
                    test = CVectorPad(maxWorld.x, maxWorld.y, minWorld.z);
                    if (CalcScreenCoorsNoSize(&test, &screen) != 0) {
                        if (CActiveOccluder_IsPointWithin(&entry->lines, screen.x, screen.y, 0.0f) == 0) {
                            occluded = true;
                        }
                    }
                }
                if (!occluded) {
                    test = CVectorPad(maxWorld.x, minWorld.y, maxWorld.z);
                    if (CalcScreenCoorsNoSize(&test, &screen) != 0) {
                        if (CActiveOccluder_IsPointWithin(&entry->lines, screen.x, screen.y, 0.0f) == 0) {
                            occluded = true;
                        }
                    }
                }
                if (!occluded) {
                    test = CVectorPad(minWorld.x, maxWorld.y, maxWorld.z);
                    if (CalcScreenCoorsNoSize(&test, &screen) != 0) {
                        if (CActiveOccluder_IsPointWithin(&entry->lines, screen.x, screen.y, 0.0f) == 0) {
                            occluded = true;
                        }
                    }
                }
                if (!occluded) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fd028);
#endif

#ifdef NON_MATCHING
s32 COcclusion_IsPositionOccluded(f32 scale, CVectorPad* pos) {
    if (gGxtText_004CD670 == 0) {
        return 0;
    }
    CVectorPad input = *pos;
    CVectorPad screen;
    f32 scaleX;
    f32 scaleY;
    if (CalcScreenCoors(&input, &screen, &scaleX, &scaleY) == 0) {
        return 0;
    }
    f32 maxScale = scaleX < scaleY ? scaleY : scaleX;
    f32 extent = maxScale * scale;
    f32 margin = scale * 0.85f;
    for (s32 i = 0; i < gGxtText_004CD670; i++) {
        CLineListEntry* entry = &gGxtText_0074B8E8[i];
        if (entry->distance < screen.z - margin) {
            if (CActiveOccluder_IsPointWithin(&entry->lines, screen.x, screen.y, extent) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fd528);
#endif

#ifdef NON_MATCHING
s32 COcclusion_IsAABoxOccluded(f32 dx, f32 dy, f32 dz, const CVectorPad* pos) {
    if (gGxtText_004CD670 == 0) {
        return 0;
    }

    CVectorPad screen;
    f32 scaleX;
    f32 scaleY;
    if (CalcScreenCoors(pos, &screen, &scaleX, &scaleY) == 0) {
        return 0;
    }

    f32 radius = CVectorSqrt(dx * dx + dy * dy + dz * dz) * 0.25f;
    f32 maxScale = scaleX < scaleY ? scaleY : scaleX;
    f32 extent = maxScale * radius;
    f32 margin = radius * 0.85f;

    f32 halfX = dx * 0.5f;
    f32 halfY = dy * 0.5f;
    f32 halfZ = dz * 0.5f;
    CVectorPad plus(pos->x + halfX, pos->y + halfY, pos->z + halfZ);
    CVectorPad minus(pos->x - halfX, pos->y - halfY, pos->z - halfZ);

    for (s32 i = 0; i < gGxtText_004CD670; i++) {
        CLineListEntry* entry = &gGxtText_0074B8E8[i];
        if (entry->distance < screen.z - margin) {
            if (CActiveOccluder_IsPointWithin(&entry->lines, screen.x, screen.y, extent) != 0) {
                return 1;
            }
            if (CActiveOccluder_IsPointWithin(&entry->lines, screen.x, screen.y, 0.0f) != 0) {
                bool occluded = false;
                CVectorPad test = minus;
                if (CalcScreenCoorsNoSize(&test, &screen) != 0) {
                    if (CActiveOccluder_IsPointWithin(&entry->lines, screen.x, screen.y, 0.0f) == 0) {
                        occluded = true;
                    }
                }
                if (!occluded) {
                    test = CVectorPad(plus.x, plus.y, minus.z);
                    if (CalcScreenCoorsNoSize(&test, &screen) != 0) {
                        if (CActiveOccluder_IsPointWithin(&entry->lines, screen.x, screen.y, 0.0f) == 0) {
                            occluded = true;
                        }
                    }
                }
                if (!occluded) {
                    test = CVectorPad(plus.x, minus.y, plus.z);
                    if (CalcScreenCoorsNoSize(&test, &screen) != 0) {
                        if (CActiveOccluder_IsPointWithin(&entry->lines, screen.x, screen.y, 0.0f) == 0) {
                            occluded = true;
                        }
                    }
                }
                if (!occluded) {
                    test = CVectorPad(minus.x, plus.y, plus.z);
                    if (CalcScreenCoors(&test, &screen, &scaleX, &scaleY) != 0) {
                        if (CActiveOccluder_IsPointWithin(&entry->lines, screen.x, screen.y, 0.0f) == 0) {
                            occluded = true;
                        }
                    }
                }
                if (!occluded) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fd650);
#endif

#ifdef NON_MATCHING
void StaticInit_NoOp(s32 initialize, s32 priority) {
    if (priority == 0xFFFF && initialize != 0) {
        // The original body runs two seven-iteration trivial initialization
        // loops with no memory or call side effects.
        for (s32 i = 0; i < 7; i++) {
        }
        for (s32 i = 0; i < 7; i++) {
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fd978);
#endif

void GxtTextFn_003fd9e0(void) { StaticInit_NoOp(1, 0xFFFF); }

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_003FDA00);

#ifdef NON_MATCHING
void StaticInit_DefaultStates(s32 initialize, s32 priority) {
    if (priority == 0xFFFF && initialize != 0) {
        gGxtText_00712450.unk04 = 0.0f;
        gGxtText_00712450.unk08 = 0.0f;
        gGxtText_00712450.unk0C = 0.0f;
        gGxtText_00712450.unk10 = 0.0f;
        gGxtText_00712450.unk14 = 0.0f;
        gGxtText_00712450.unk18 = 0.0f;
        gGxtText_00712450.unk1C = 0.0f;
        gGxtText_00712450.unk20 = 0.0f;
        gGxtText_00712450.unk24 = 0.0f;

        gGxtText_00712478.unk04 = 0.0f;
        gGxtText_00712478.unk08 = 1.0f;
        gGxtText_00712478.unk0C = 0.0f;
        gGxtText_00712478.unk10 = 0.0f;
        gGxtText_00712478.unk14 = 0.0f;
        gGxtText_00712478.unk18 = 1.0f;
        gGxtText_00712478.unk1C = 0.0f;
        gGxtText_00712478.unk20 = 0.0f;
        gGxtText_00712478.unk24 = 1.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fda10);
#endif

void GxtTextFn_003fdb08(void) { StaticInit_DefaultStates(1, 0xFFFF); }

#ifdef NON_MATCHING
CEffectEntry* CVehicleToEffect_Construct(CEffectEntry* self, CPlaceable* pVehicle) {
    self->m_pVehicle = pVehicle;

    CRGBA col;
    col.r = 0;
    col.g = 0;
    col.b = 0;
    col.a = 0;

    CVector dir;
    dir.x = -1.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;

    // Effect slot 1
    self->parts[1].pos = CVectorPad(2.0f, 1.0f, 0.0f);
    self->parts[1].col = col;
    self->parts[1].type = EFFECT_PED_ATTRACTOR;
    self->parts[1].pedattr.queueDir = dir;
    self->parts[1].pedattr.useDir = dir;
    self->parts[1].pedattr.type = ATTRACTOR_ICECREAM;

    // Effect slot 3
    self->parts[3].pos = CVectorPad(2.0f, -0.5f, 0.0f);
    self->parts[3].col = col;
    self->parts[3].type = EFFECT_PED_ATTRACTOR;
    self->parts[3].pedattr.queueDir = dir;
    self->parts[3].pedattr.useDir = dir;
    self->parts[3].pedattr.type = ATTRACTOR_ICECREAM;

    dir.x = 1.0f;

    // Effect slot 0
    self->parts[0].pos = CVectorPad(-2.0f, 1.0f, 0.0f);
    self->parts[0].col = col;
    self->parts[0].type = EFFECT_PED_ATTRACTOR;
    self->parts[0].pedattr.queueDir = dir;
    self->parts[0].pedattr.useDir = dir;
    self->parts[0].pedattr.type = ATTRACTOR_ICECREAM;

    // Effect slot 2
    self->parts[2].pos = CVectorPad(-2.0f, -0.5f, 0.0f);
    self->parts[2].col = col;
    self->parts[2].type = EFFECT_PED_ATTRACTOR;
    self->parts[2].pedattr.queueDir = dir;
    self->parts[2].pedattr.useDir = dir;
    self->parts[2].pedattr.type = ATTRACTOR_ICECREAM;

    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fdb28);
#endif

#ifdef NON_MATCHING
CEffectEntry* CVehicleToEffect_Copy(CEffectEntry* dst, const CEffectEntry* src) {
    CVehicleToEffect_From(dst, src);
    return dst;
}

void CVehicleToEffect_Destructor(CEffectEntry* self, u32 flags) {
    self->id = 0;
    if (flags & 1) {
        FreeMemory(self);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fdd70);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fddc8);
#endif

void* GxtTextFn_003fde28(void* dst, void* src) {
    CVehicleToEffect_From(static_cast<CEffectEntry*>(dst), static_cast<CEffectEntry*>(src));
    return dst;
}

#ifdef NON_MATCHING
void CVehicleToEffect_From(CEffectEntry* dEntry, const CEffectEntry* sEntry) {
    dEntry->id = sEntry->id;
    for (s32 i = 0; i < 4; i++) {
        C2dEffect& d = dEntry->parts[i];
        const C2dEffect& s = sEntry->parts[i];
        d.pos = s.pos;
        d.col = s.col;
        d.type = s.type;
        d.pedattr.queueDir = s.pedattr.queueDir;
        d.pedattr.useDir = s.pedattr.useDir;
        d.pedattr.type = s.pedattr.type;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fde50);
#endif

#ifdef NON_MATCHING
C2dEffect* CVehicleToEffect_ChooseEffect(CVehicleToEffect* self, const CVector& pos) {
    if (self->m_pVehicle == NULL) {
        return NULL;
    }
    const CMatrix& matrix = self->m_pVehicle->GetMatrix();
    f32 dx = pos.x - matrix.pos.x;
    f32 dy = pos.y - matrix.pos.y;
    f32 dz = pos.z - matrix.pos.z;
    if (dx * matrix.right.x + dy * matrix.right.y + dz * matrix.right.z > 0.0f) {
        if (dx * matrix.up.x + dy * matrix.up.y + dz * matrix.up.z > 0.0f) {
            return &self->parts[1];
        }
        return &self->parts[3];
    }
    if (dx * matrix.up.x + dy * matrix.up.y + dz * matrix.up.z > 0.0f) {
        return &self->parts[0];
    }
    return &self->parts[2];
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fdf00);
#endif

#ifdef NON_MATCHING
C2dEffect* CPedAttractorManager_GetEffectForIceCreamVan(CPedAttractorManager* self, CPlaceable* pVehicle, const CVector& pos) {
    CEffectEntryList* list = reinterpret_cast<CEffectEntryList*>(self);
    s32 count = list->end - list->begin;
    for (s32 i = 0; i < count; i++) {
        CEffectEntry* entry = &list->begin[i];
        if (entry->m_pVehicle == pVehicle) {
            return CVehicleToEffect_ChooseEffect(entry, pos);
        }
    }

    CEffectEntry temp;
    CVehicleToEffect_Construct(&temp, pVehicle);
    C2dEffect* result = CVehicleToEffect_ChooseEffect(&temp, pos);

    if (list->end == list->capacity) {
        s32 oldCount = list->end - list->begin;
        volatile s32 append = 1;
        s32 newCount = oldCount + (oldCount != 0 ? oldCount : append);
        u32 bytes = static_cast<u32>(newCount * sizeof(CEffectEntry));
        CEffectEntry* newBuf;
        if (newCount == 0) {
            newBuf = NULL;
            bytes = 0;
        } else if (bytes < 0x101) {
            newBuf = static_cast<CEffectEntry*>(StlPoolAlloc(bytes));
        } else {
            newBuf = static_cast<CEffectEntry*>(AllocMemory(bytes));
        }

        CEffectEntry* dst = newBuf;
        for (CEffectEntry* src = list->begin; src != list->end; ++src, ++dst) {
            if (dst != NULL) {
                CVehicleToEffect_Copy(dst, src);
            }
        }
        if (append == 1) {
            if (dst != NULL) {
                CVehicleToEffect_Copy(dst, &temp);
            }
            dst++;
        } else {
            for (s32 i = append; i != 0; --i) {
                if (dst != NULL) {
                    CVehicleToEffect_Copy(dst, &temp);
                }
                dst++;
            }
        }

        for (CEffectEntry* old = list->begin; old != list->end; ++old) {
            CVehicleToEffect_Destructor(old, 2);
        }
        if (list->begin != NULL) {
            u32 oldBytes = static_cast<u32>((list->capacity - list->begin) * sizeof(CEffectEntry));
            if (oldBytes < 0x101) {
                StlPoolFree(list->begin, oldBytes);
            } else {
                FreeMemory(list->begin);
            }
        }
        list->begin = newBuf;
        list->end = dst;
        list->capacity = newBuf + newCount;
    } else {
        if (list->end != NULL) {
            CVehicleToEffect_Copy(list->end, &temp);
        }
        list->end++;
    }

    CVehicleToEffect_Destructor(&temp, 2);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fe038);
#endif

#ifdef NON_MATCHING
u32 CPedAttractorManager_GetIceCreamVanForEffect(CEffectEntryList* self, const C2dEffect* part) {
    CEffectEntry* entry = self->begin;
    s32 count = self->end - entry;
    for (s32 i = 0; i < count; i++, entry++) {
        if (part == &entry->parts[0] ||
            part == &entry->parts[1] ||
            part == &entry->parts[2] ||
            part == &entry->parts[3]) {
            return entry->id;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fe2f0);
#endif

#ifdef NON_MATCHING
void CPedAttractorManager_RemoveIceCreamVanEffects(CPedAttractorManager* self, C2dEffect* pEffect) {
    CEffectEntryList* list = reinterpret_cast<CEffectEntryList*>(self);
    u32 id = CPedAttractorManager_GetIceCreamVanForEffect(list, pEffect);
    if (id == 0) {
        return;
    }

    CEffectEntry* entry = list->begin;
    while (entry != list->end) {
        if (entry->id == id) {
            s32 used = 0;
            if (CPedAttractorManager_FindAssociatedAttractor(&entry->parts[0], &self->m_iceCreamAttractors) != NULL) {
                used++;
            }
            if (CPedAttractorManager_FindAssociatedAttractor(&entry->parts[1], &self->m_iceCreamAttractors) != NULL) {
                used++;
            }
            if (CPedAttractorManager_FindAssociatedAttractor(&entry->parts[2], &self->m_iceCreamAttractors) != NULL) {
                used++;
            }
            if (CPedAttractorManager_FindAssociatedAttractor(&entry->parts[3], &self->m_iceCreamAttractors) != NULL) {
                used++;
            }
            if (used == 0) {
                CEffectEntry* dest = entry;
                for (CEffectEntry* src = entry + 1; src != list->end; ++src, ++dest) {
                    GxtTextFn_003fde28(dest, src);
                }
                list->end--;
                CVehicleToEffect_Destructor(list->end, 2);
                continue;
            }
        }
        ++entry;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fe378);
#endif

#ifdef NON_MATCHING
void CPedIceCreamAttractor_Destructor(CPedAttractor* self, u32 flags) {
    self->m_vtable = gGxtText_00491970;
    CPedAttractorManager* manager = GetPedAttractorManager();
    CPedAttractorManager_RemoveIceCreamVanEffects(manager, self->m_pEffect);
    self->m_vtable = gGxtText_00491A90;

    if (self->m_waitingQueue.m_begin != NULL) {
        u32 size = static_cast<u32>(self->m_waitingQueue.m_capacity - self->m_waitingQueue.m_begin) * sizeof(CPed*);
        if (size > 0x100) {
            FreeMemory(self->m_waitingQueue.m_begin);
        } else {
            StlPoolFree(self->m_waitingQueue.m_begin, size);
        }
    }

    if (self->m_approachingQueue.m_begin != NULL) {
        u32 size = static_cast<u32>(self->m_approachingQueue.m_capacity - self->m_approachingQueue.m_begin) * sizeof(CPed*);
        if (size > 0x100) {
            FreeMemory(self->m_approachingQueue.m_begin);
        } else {
            StlPoolFree(self->m_approachingQueue.m_begin, size);
        }
    }

    if (flags & 1) {
        FreeMemory(self);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fe4d8);
#endif

#ifdef NON_MATCHING
CPedAttractor* CPedAttractor_Construct(CPedAttractor* self, C2dEffect* pEffect,
                                       const CMatrix& matrix, s32 maxPeds, f32 qDist,
                                       f32 waitTime, f32 approachTime, f32 distance,
                                       f32 headingDiff, f32 posDisp, f32 headDisp) {
    self->m_pEffect = pEffect;
    self->m_approachingQueue.m_begin = NULL;
    self->m_approachingQueue.m_end = NULL;
    self->m_approachingQueue.m_capacity = NULL;
    self->m_waitingQueue.m_begin = NULL;
    self->m_waitingQueue.m_end = NULL;
    self->m_waitingQueue.m_capacity = NULL;
    self->m_nMaxPedsInAttractor = maxPeds;
    self->m_fQueueDistance = qDist;
    self->m_fTimeInWaitQueue = waitTime;
    self->m_fTimeInApproachingQueue = approachTime;
    self->m_fDistanceToCountSeekDone = distance;
    self->m_fAcceptableHeading = headingDiff;
    self->m_fMaxPositionDisplacement = posDisp;
    self->m_fMaxHeadingDisplacement = headDisp;
    self->m_vtable = gGxtText_00491A90;
    GxtTextFn_004016a8(pEffect, matrix, &self->m_vecEffectPos);
    GxtTextFn_00401830(pEffect, matrix, &self->m_vecQueueDir);
    GxtTextFn_00401778(pEffect, matrix, &self->m_vecUseDir);
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fe5c0);
#endif

#ifdef NON_MATCHING
extern "C" bool CPedAttractor_IsAtHeadOfQueue(CPedAttractor* self, CPed* pPed) __asm__("func_003FE678");
bool CPedAttractor_IsAtHeadOfQueue(CPedAttractor* self, CPed* pPed) {
    return *self->m_waitingQueue.m_begin == pPed;
}
#else
u32 CPedAttractor_IsAtHeadOfQueue(u32 p, u32 key) {
    u32 ptr = *(u32*)(p + 0x14);
    return ((*(u32*)ptr ^ key) < 1);
}
#endif

#ifdef NON_MATCHING
extern "C" u32 CPedAttractor_AlwaysTrue(void) __asm__("func_003FE690");
u32 CPedAttractor_AlwaysTrue(void) {
    return 1;
}
#else
u32 CPedAttractor_AlwaysTrue(void) { return 1; }
#endif

#ifdef NON_MATCHING
bool CPedAttractor_IsInQueue(CPedAttractor* self, CPed* pPed) {
    CPed** it = self->m_waitingQueue.m_begin;
    s32 count = static_cast<s32>(self->m_waitingQueue.m_end - it);
    for (s32 i = 0; i < count; i++, it++) {
        if (*it == pPed) {
            return true;
        }
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fe698);
#endif

#ifdef NON_MATCHING
s32 CPedAttractor_GetNoOfRegisteredPeds(CPedAttractor* self) {
    return static_cast<s32>(self->m_waitingQueue.m_end - self->m_waitingQueue.m_begin) +
           static_cast<s32>(self->m_approachingQueue.m_end - self->m_approachingQueue.m_begin);
}
#else
s32 GxtTextFn_003fe6d8(u32 p) {
    return ((*(s32*)(p + 0x18) - *(s32*)(p + 0x14)) >> 2) +
           ((*(s32*)(p + 8) - *(s32*)(p + 4)) >> 2);
}
#endif

#ifdef NON_MATCHING
s32 CPedAttractor_ComputeFreeSlot(CPedAttractor* self) {
    return static_cast<s32>(self->m_waitingQueue.m_end - self->m_waitingQueue.m_begin);
}
#else
s32 GxtTextFn_003fe700(u32 p) {
    return (*(s32*)(p + 0x18) - *(s32*)(p + 0x14)) >> 2;
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
CPedAttractorManager* GetPedAttractorManager(void) {
    if (gGxtText_0048A4B0 == NULL) {
        CPedAttractorManager* manager = static_cast<CPedAttractorManager*>(AllocMemory(0x70));
        gGxtText_0048A4B0 = manager;

        manager->m_seatAttractors.m_begin = NULL;
        manager->m_seatAttractors.m_end = NULL;
        manager->m_seatAttractors.m_capacity = NULL;
        manager->m_atmAttractors.m_begin = NULL;
        manager->m_atmAttractors.m_end = NULL;
        manager->m_atmAttractors.m_capacity = NULL;
        manager->m_stopAttractors.m_begin = NULL;
        manager->m_stopAttractors.m_end = NULL;
        manager->m_stopAttractors.m_capacity = NULL;
        manager->m_pizzaAttractors.m_begin = NULL;
        manager->m_pizzaAttractors.m_end = NULL;
        manager->m_pizzaAttractors.m_capacity = NULL;
        manager->m_shelterAttractors.m_begin = NULL;
        manager->m_shelterAttractors.m_end = NULL;
        manager->m_shelterAttractors.m_capacity = NULL;
        manager->m_iceCreamAttractors.m_begin = NULL;
        manager->m_iceCreamAttractors.m_end = NULL;
        manager->m_iceCreamAttractors.m_capacity = NULL;

        CEffectEntryList* vehicleEffects = reinterpret_cast<CEffectEntryList*>(manager);
        vehicleEffects->begin = NULL;
        vehicleEffects->end = NULL;
        vehicleEffects->capacity = NULL;
    }
    return gGxtText_0048A4B0;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fe718);
#endif

#ifdef NON_MATCHING
void GxtTextFn_003fe7a8(CPedAttractor* self, s32 qid, CVectorPad* pos) {
    if (self->m_pEffect == NULL) {
        return;
    }
    *pos = self->m_vecEffectPos - qid * self->m_vecQueueDir * self->m_fQueueDistance;
    if (qid != 0) {
        pos->x += GxtTextFn_003fee40((u32)self);
        pos->y += GxtTextFn_003fee40((u32)self);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fe7a8);
#endif

#ifdef NON_MATCHING
void CPedShelterAttractor_ComputeAttractPos(CPedAttractor* self, s32 qid, CVectorPad* pos) {
    if (self->m_pEffect != NULL) {
        CVectorPad* displacement = CPedShelterAttractor_GetDisplacement(qid);
        *pos = self->m_vecEffectPos + *displacement;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fe898);
#endif

#ifdef NON_MATCHING
CVectorPad* CPedShelterAttractor_GetDisplacement(s32 qid) {
    CVectorPadVector* list = &g_ShelterDisplacements;

    if (list->end == list->begin && gGxtText_004C329C > 0) {
        s32 iter = 0;
        do {
            CVectorPad point;
            bool overlap;
            do {
                overlap = false;
                f32 angle = RandFloat01() * 6.2831855f;
                f32 cosAngle = GameCos(angle);
                f32 sinAngle = GameSin(angle);
                f32 radius = 2.0f * RandFloat01();
                point.x = radius * cosAngle;
                point.y = radius * sinAngle;
                point.z = 0.0f;

                s32 numPoints = static_cast<s32>(list->end - list->begin);
                for (s32 i = 0; i < numPoints; i++) {
                    const CVectorPad& p = list->begin[i];
                    f32 dx = p.x - point.x;
                    f32 dy = p.y - point.y;
                    f32 dz = p.z - point.z;
                    if (dx * dx + dy * dy + dz * dz < 1.0f) {
                        overlap = true;
                        break;
                    }
                }
            } while (overlap);

            if (list->end == list->capacity) {
                s32 oldCount = static_cast<s32>(list->end - list->begin);
                s32 appendCount = oldCount != 0 ? oldCount : 1;
                s32 newCount = oldCount + appendCount;
                u32 bytes = static_cast<u32>(newCount) * sizeof(CVectorPad);
                CVectorPad* newBuf;
                if (newCount == 0) {
                    newBuf = NULL;
                    bytes = 0;
                } else if (bytes < 0x101) {
                    newBuf = static_cast<CVectorPad*>(StlPoolAlloc(bytes));
                } else {
                    newBuf = static_cast<CVectorPad*>(AllocMemory(static_cast<s32>(bytes)));
                }

                CVectorPad* newDst = newBuf;
                for (CVectorPad* src = list->begin; src != list->end; ++src, ++newDst) {
                    if (newDst != NULL) {
                        *newDst = *src;
                    }
                }
                for (s32 k = 0; k < appendCount; k++) {
                    if (newDst != NULL) {
                        *newDst = point;
                    }
                    newDst++;
                }

                if (list->begin != NULL) {
                    u32 oldBytes = static_cast<u32>(list->capacity - list->begin) * sizeof(CVectorPad);
                    if (oldBytes < 0x101) {
                        StlPoolFree(list->begin, oldBytes);
                    } else {
                        FreeMemory(list->begin);
                    }
                }
                list->begin = newBuf;
                list->capacity = newBuf + newCount;
                list->end = newDst;
            } else {
                if (list->end != NULL) {
                    *list->end = point;
                }
                list->end++;
            }
            iter++;
        } while (iter < gGxtText_004C329C);
    }

    return list->begin + qid;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fe928);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPedAttractor_ComputeAttractHeading(CPedAttractor* self, s32 qid, f32* out) {
    if (self->m_pEffect != NULL) {
        f32 x;
        f32 y;
        if (qid != 0) {
            x = self->m_vecQueueDir.x;
            y = self->m_vecQueueDir.y;
        } else {
            x = self->m_vecUseDir.x;
            y = self->m_vecUseDir.y;
        }
        *out = CVectorAtan2(-x, y);
        if (qid != 0) {
            *out += CPedAttractor_ComputeDeltaHeading(self);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fed40);
#endif

#ifdef NON_MATCHING
void CPedShelterAttractor_ComputeAttractHeading(CPedAttractor* self, s32 qid, f32* out) {
    (void)self;
    (void)qid;
    *out = 6.2831855f * RandFloat01();
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fede0);
#endif

#ifdef NON_MATCHING
void CPedAttractor_ComputeAttractTime(CPedAttractor* self, s32 qid, s32 flag, f32* out) {
    (void)qid;
    *out = (flag != 0) ? self->m_fTimeInApproachingQueue : self->m_fTimeInWaitQueue;
}
#else
void GxtTextFn_003fee20(u32 p, s32 a1, s32 flag, f32* out) {
    *out = (flag != 0) ? *(f32*)(p + 0x30) : *(f32*)(p + 0x2c);
}
#endif

#ifdef NON_MATCHING
f32 CPedAttractor_ComputeDeltaPos(CPedAttractor* self) {
    f32 maxDisp = self->m_fMaxPositionDisplacement;
    f32 randVal = RandFloat01();
    f32 minDisp = -maxDisp;
    return minDisp + (maxDisp - minDisp) * randVal;
}
#else
f32 GxtTextFn_003fee40(u32 p) {
    f32 v = *(f32*)(p + 0x3c);
    f32 r = RandFloat01();
    f32 f = -v;
    return f + (v - f) * r;
}
#endif

#ifdef NON_MATCHING
f32 CPedAttractor_ComputeDeltaHeading(CPedAttractor* self) {
    f32 maxDisp = self->m_fMaxHeadingDisplacement;
    f32 randVal = RandFloat01();
    f32 minDisp = -maxDisp;
    return minDisp + (maxDisp - minDisp) * randVal;
}
#else
f32 GxtTextFn_003fee78(u32 p) {
    f32 v = *(f32*)(p + 0x40);
    f32 r = RandFloat01();
    f32 f = -v;
    return f + (v - f) * r;
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
s32 CPedAttractor_RegisterPed(CPedAttractor* self, CPed* pPed) {
    CPedAttractorQueue* queue = &self->m_approachingQueue;
    for (CPed** it = queue->m_begin; it != queue->m_end; ++it) {
        if (*it == pPed) {
            CPed** next = it + 1;
            if (next != queue->m_end) {
                MemMoveBytes(it, next, static_cast<u32>(queue->m_end - next) * sizeof(CPed*));
            }
            queue->m_end--;
            return 0;
        }
    }

    if (CPedAttractor_GetNoOfRegisteredPeds(self) < self->m_nMaxPedsInAttractor) {
        if (queue->m_end == queue->m_capacity) {
            s32 oldCount = static_cast<s32>(queue->m_end - queue->m_begin);
            s32 appendCount = 1;
            s32 newCount = oldCount + (oldCount != 0 ? oldCount : appendCount);
            u32 bytes = static_cast<u32>(newCount) * sizeof(CPed*);
            CPed** newBuf;
            if (newCount == 0) {
                newBuf = NULL;
                bytes = 0;
            } else if (bytes < 0x101) {
                newBuf = static_cast<CPed**>(StlPoolAlloc(bytes));
            } else {
                newBuf = static_cast<CPed**>(AllocMemory(static_cast<s32>(bytes)));
            }

            CPed** dst = newBuf;
            if (queue->m_end != queue->m_begin) {
                u32 oldBytes = static_cast<u32>(queue->m_end - queue->m_begin) * sizeof(CPed*);
                MemMoveBytes(newBuf, queue->m_begin, oldBytes);
                dst = newBuf + oldCount;
            }
            for (s32 i = appendCount; i != 0; --i) {
                *dst = pPed;
                dst++;
            }

            if (queue->m_begin != NULL) {
                u32 oldBytes = static_cast<u32>(queue->m_capacity - queue->m_begin) * sizeof(CPed*);
                if (oldBytes < 0x101) {
                    StlPoolFree(queue->m_begin, oldBytes);
                } else {
                    FreeMemory(queue->m_begin);
                }
            }
            queue->m_begin = newBuf;
            queue->m_capacity = newBuf + newCount;
            queue->m_end = dst;
        } else {
            if (queue->m_end != NULL) {
                *queue->m_end = pPed;
            }
            queue->m_end++;
        }

        s32 slot = CPedAttractor_ComputeFreeSlot(self);
        CVectorPad pos;
        f32 heading;
        f32 time;
        self->ComputeAttractPos(slot, pos);
        self->ComputeAttractHeading(slot, heading);
        CPedAttractor_ComputeAttractTime(self, slot, 0, &time);
        GxtTextFn_00213658(pPed, self, &pos, slot, heading, time);
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003feeb0);
#endif

#ifdef NON_MATCHING
s32 CPedAttractor_DeRegisterPed(CPedAttractor* self, CPed* pPed, s32 flag) {
    CPedAttractorQueue* queue = &self->m_approachingQueue;
    CPed** it = queue->m_begin;
    while (it != queue->m_end && *it != pPed) {
        ++it;
    }
    if (it == queue->m_end) {
        return self->BroadcastDeparture(pPed);
    }

    pPed->m_attractor = NULL;
    pPed->m_positionInQueue = -1;
    pPed->bHasAlreadyUsedAttractor = true;

    bool isUsing = false;
    switch (self->m_pEffect->pedattr.type) {
    case ATTRACTOR_ATM:
        isUsing = (pPed->m_objective == 0x28); // OBJECTIVE_GOTO_ATM_ON_FOOT
        break;
    case ATTRACTOR_SEAT:
        isUsing = (pPed->m_objective == 0x27); // OBJECTIVE_GOTO_SEAT_ON_FOOT
        break;
    case ATTRACTOR_STOP:
        isUsing = (pPed->m_objective == 0x2b || pPed->m_objective == 0x34 ||
                   pPed->m_objective == 0x1); // GOTO_BUS_STOP / WAIT_AT_BUS_STOP / WAIT_ON_FOOT
        break;
    case ATTRACTOR_PIZZA:
        isUsing = (pPed->m_objective == 0x2c ||
                   pPed->m_objective == 0x1); // GOTO_PIZZA / WAIT_ON_FOOT
        break;
    case ATTRACTOR_SHELTER:
        isUsing = (pPed->m_objective == 0x2d ||
                   pPed->m_objective == 0x30); // GOTO_SHELTER / WAIT_AT_SHELTER
        break;
    case ATTRACTOR_ICECREAM:
        isUsing = (pPed->m_objective == 0x35 ||
                   pPed->m_objective == 0x36); // GOTO_ICE_CREAM_VAN / WAIT_AT_ICE_CREAM_VAN
        break;
    default:
        break;
    }

    if (flag == 0) {
        if (isUsing) {
            GxtTextFn_003bb4e0(pPed, 0);
            s8 heading = static_cast<s8>(GxtTextFn_00369258(-self->m_vecQueueDir.x, -self->m_vecQueueDir.y));
            CPed_SetWanderPath(pPed, heading);
        } else if (pPed->m_nPedState == 1 || pPed->m_nPedState == 0) {
            s8 heading = static_cast<s8>(GxtTextFn_00369258(-self->m_vecQueueDir.x, -self->m_vecQueueDir.y));
            CPed_SetWanderPath(pPed, heading);
        }
    }

    CPed** next = it + 1;
    if (next != queue->m_end) {
        MemMoveBytes(it, next, static_cast<u32>(queue->m_end - next) * sizeof(CPed*));
    }
    queue->m_end--;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003ff148);
#endif

#ifdef NON_MATCHING
s32 CPedAttractor_BroadcastArrival(CPedAttractor* self, CPed* pPed) {
    CPedAttractorQueue* waiting = &self->m_waitingQueue;
    for (CPed** it = waiting->m_begin; it != waiting->m_end; ++it) {
        if (*it == pPed) {
            return 0;
        }
    }

    if (waiting->m_end == waiting->m_capacity) {
        s32 oldCount = static_cast<s32>(waiting->m_end - waiting->m_begin);
        s32 appendCount = 1;
        s32 newCount = oldCount + (oldCount != 0 ? oldCount : appendCount);
        u32 bytes = static_cast<u32>(newCount) * sizeof(CPed*);
        CPed** newBuf;
        if (newCount == 0) {
            newBuf = NULL;
            bytes = 0;
        } else if (bytes < 0x101) {
            newBuf = static_cast<CPed**>(StlPoolAlloc(bytes));
        } else {
            newBuf = static_cast<CPed**>(AllocMemory(static_cast<s32>(bytes)));
        }

        CPed** dst = newBuf;
        if (waiting->m_end != waiting->m_begin) {
            u32 oldBytes = static_cast<u32>(waiting->m_end - waiting->m_begin) * sizeof(CPed*);
            MemMoveBytes(newBuf, waiting->m_begin, oldBytes);
            dst = newBuf + oldCount;
        }
        for (s32 i = appendCount; i != 0; --i) {
            *dst = pPed;
            dst++;
        }

        if (waiting->m_begin != NULL) {
            u32 oldBytes = static_cast<u32>(waiting->m_capacity - waiting->m_begin) * sizeof(CPed*);
            if (oldBytes < 0x101) {
                StlPoolFree(waiting->m_begin, oldBytes);
            } else {
                FreeMemory(waiting->m_begin);
            }
        }
        waiting->m_begin = newBuf;
        waiting->m_capacity = newBuf + newCount;
        waiting->m_end = dst;
    } else {
        if (waiting->m_end != NULL) {
            *waiting->m_end = pPed;
        }
        waiting->m_end++;
    }

    CPedAttractorQueue* approaching = &self->m_approachingQueue;
    CPed** found = approaching->m_begin;
    while (found != approaching->m_end && *found != pPed) {
        ++found;
    }
    if (found != approaching->m_end) {
        CPed** next = found + 1;
        if (next != approaching->m_end) {
            MemMoveBytes(found, next, static_cast<u32>(approaching->m_end - next) * sizeof(CPed*));
        }
        approaching->m_end--;
    }

    if (approaching->m_begin != approaching->m_end) {
        for (CPed** cur = approaching->m_begin; cur != approaching->m_end; ++cur) {
            CPed* pending = *cur;
            s32 slot = CPedAttractor_ComputeFreeSlot(self);
            CVectorPad pos;
            f32 heading;
            f32 time;
            self->ComputeAttractPos(slot, pos);
            self->ComputeAttractHeading(slot, heading);
            CPedAttractor_ComputeAttractTime(self, slot, 0, &time);
            GxtTextFn_00213658(pending, self, &pos, slot, heading, time);
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003ff348);
#endif

#ifdef NON_MATCHING
s32 CPedAttractor_BroadcastDeparture(CPedAttractor* self, CPed* pPed) {
    CPedAttractorQueue* waiting = &self->m_waitingQueue;
    s32 count = static_cast<s32>(waiting->m_end - waiting->m_begin);
    s32 qid = -1;
    if (count > 0) {
        if (waiting->m_begin[0] == pPed) {
            qid = 0;
        } else {
            for (s32 i = 1; i < count; i++) {
                if (waiting->m_begin[i] == pPed) {
                    qid = i;
                    break;
                }
            }
        }
    }
    if (qid < 0) {
        return 0;
    }

    for (s32 idx = qid + 1; idx < count; idx++) {
        s32 slot = idx - 1;
        CPed* pending = waiting->m_begin[idx];
        CVectorPad pos;
        f32 heading;
        f32 time;
        self->ComputeAttractPos(slot, pos);
        self->ComputeAttractHeading(slot, heading);
        CPedAttractor_ComputeAttractTime(self, slot, 1, &time);
        GxtTextFn_00213658(pending, self, &pos, slot, heading, time);
    }

    pPed->m_attractor = NULL;
    pPed->m_positionInQueue = -1;
    pPed->bHasAlreadyUsedAttractor = true;

    bool isUsing = false;
    switch (self->m_pEffect->pedattr.type) {
    case ATTRACTOR_ATM:
        isUsing = (pPed->m_objective == 0x28);
        break;
    case ATTRACTOR_SEAT:
        isUsing = (pPed->m_objective == 0x27);
        break;
    case ATTRACTOR_STOP:
        isUsing = (pPed->m_objective == 0x2b || pPed->m_objective == 0x34 ||
                   pPed->m_objective == 1);
        break;
    case ATTRACTOR_PIZZA:
        isUsing = (pPed->m_objective == 0x2c || pPed->m_objective == 1);
        break;
    case ATTRACTOR_SHELTER:
        isUsing = (pPed->m_objective == 0x2d || pPed->m_objective == 0x30);
        break;
    case ATTRACTOR_ICECREAM:
        isUsing = (pPed->m_objective == 0x35 || pPed->m_objective == 0x36);
        break;
    default:
        break;
    }

    if (isUsing) {
        GxtTextFn_003bb4e0(pPed, 0);
        if (qid == 0) {
            s8 heading = static_cast<s8>(GxtTextFn_00369258(self->m_vecQueueDir.x, self->m_vecQueueDir.y));
            CPed_SetWanderPath(pPed, heading);
        } else if (qid == count - 1) {
            s8 heading = static_cast<s8>(GxtTextFn_00369258(-self->m_vecQueueDir.x, -self->m_vecQueueDir.y));
            CPed_SetWanderPath(pPed, heading);
        } else {
            s8 heading = static_cast<s8>(GxtTextFn_00369258(-self->m_vecQueueDir.y, -self->m_vecQueueDir.x));
            CPed_SetWanderPath(pPed, heading);
        }
        self->UpdatePedStateOnDeparture(pPed);
    } else if (pPed->m_nPedState == 1 || pPed->m_nPedState == 0) {
        s8 heading = static_cast<s8>(GxtTextFn_00369258(-self->m_vecQueueDir.x, -self->m_vecQueueDir.y));
        CPed_SetWanderPath(pPed, heading);
    }

    CPed** it = waiting->m_begin + qid;
    CPed** next = it + 1;
    if (next != waiting->m_end) {
        MemMoveBytes(it, next, static_cast<u32>(waiting->m_end - next) * sizeof(CPed*));
    }
    waiting->m_end--;

    CPedAttractorQueue* approaching = &self->m_approachingQueue;
    s32 numApproaching = static_cast<s32>(approaching->m_end - approaching->m_begin);
    for (s32 i = 0; i < numApproaching; i++) {
        CPed* pending = approaching->m_begin[i];
        s32 slot = CPedAttractor_ComputeFreeSlot(self);
        CVectorPad pos;
        f32 heading;
        f32 time;
        self->ComputeAttractPos(slot, pos);
        self->ComputeAttractHeading(slot, heading);
        CPedAttractor_ComputeAttractTime(self, slot, 0, &time);
        GxtTextFn_00213658(pending, self, &pos, slot, heading, time);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003ff608);
#endif

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_003FF9F8);

#ifdef NON_MATCHING
s32 CPedShelterAttractor_BroadcastDeparture(CPedAttractor* self, CPed* pPed) {
    CPedAttractorQueue* waiting = &self->m_waitingQueue;
    s32 count = static_cast<s32>(waiting->m_end - waiting->m_begin);
    s32 qid = -1;
    if (count > 0) {
        if (waiting->m_begin[0] == pPed) {
            qid = 0;
        } else {
            for (s32 i = 1; i < count; i++) {
                if (waiting->m_begin[i] == pPed) {
                    qid = i;
                    break;
                }
            }
        }
    }
    if (qid < 0) {
        return 0;
    }

    pPed->m_attractor = NULL;
    pPed->m_positionInQueue = -1;
    pPed->bHasAlreadyUsedAttractor = true;

    bool isUsing = false;
    switch (self->m_pEffect->pedattr.type) {
    case ATTRACTOR_ATM:
        isUsing = (pPed->m_objective == 0x28);
        break;
    case ATTRACTOR_SEAT:
        isUsing = (pPed->m_objective == 0x27);
        break;
    case ATTRACTOR_STOP:
        isUsing = (pPed->m_objective == 0x2b || pPed->m_objective == 0x34 ||
                   pPed->m_objective == 1);
        break;
    case ATTRACTOR_PIZZA:
        isUsing = (pPed->m_objective == 0x2c || pPed->m_objective == 1);
        break;
    case ATTRACTOR_SHELTER:
        isUsing = (pPed->m_objective == 0x2d || pPed->m_objective == 0x30);
        break;
    case ATTRACTOR_ICECREAM:
        isUsing = (pPed->m_objective == 0x35 || pPed->m_objective == 0x36);
        break;
    default:
        break;
    }

    if (isUsing) {
        GxtTextFn_003bb4e0(pPed, 0);
        if (qid == 0) {
            s8 heading = static_cast<s8>(GxtTextFn_00369258(self->m_vecQueueDir.x, self->m_vecQueueDir.y));
            CPed_SetWanderPath(pPed, heading);
        } else if (qid == count - 1) {
            s8 heading = static_cast<s8>(GxtTextFn_00369258(-self->m_vecQueueDir.x, -self->m_vecQueueDir.y));
            CPed_SetWanderPath(pPed, heading);
        } else {
            s8 heading = static_cast<s8>(GxtTextFn_00369258(-self->m_vecQueueDir.y, -self->m_vecQueueDir.x));
            CPed_SetWanderPath(pPed, heading);
        }
        self->UpdatePedStateOnDeparture(pPed);
    } else if (pPed->m_nPedState == 1 || pPed->m_nPedState == 0) {
        s8 heading = static_cast<s8>(GxtTextFn_00369258(-self->m_vecQueueDir.x, -self->m_vecQueueDir.y));
        CPed_SetWanderPath(pPed, heading);
    }

    CPed** it = waiting->m_begin + qid;
    CPed** next = it + 1;
    if (next != waiting->m_end) {
        MemMoveBytes(it, next, static_cast<u32>(waiting->m_end - next) * sizeof(CPed*));
    }
    waiting->m_end--;

    CPedAttractorQueue* approaching = &self->m_approachingQueue;
    s32 numApproaching = static_cast<s32>(approaching->m_end - approaching->m_begin);
    for (s32 i = 0; i < numApproaching; i++) {
        CPed* pending = approaching->m_begin[i];
        s32 slot = CPedAttractor_ComputeFreeSlot(self);
        CVectorPad pos;
        f32 heading;
        f32 time;
        self->ComputeAttractPos(slot, pos);
        self->ComputeAttractHeading(slot, heading);
        CPedAttractor_ComputeAttractTime(self, slot, 0, &time);
        GxtTextFn_00213658(pending, self, &pos, slot, heading, time);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003ffa00);
#endif

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_003FFD38);

#ifdef NON_MATCHING
bool CPedAttractor_IsRegisteredWithPed(CPedAttractor* self, CPed* pPed) {
    for (s32 i = 0; i < static_cast<s32>(self->m_approachingQueue.m_end -
                                        self->m_approachingQueue.m_begin); i++) {
        if (self->m_approachingQueue.m_begin[i] == pPed) {
            return true;
        }
    }
    for (s32 i = 0; i < static_cast<s32>(self->m_waitingQueue.m_end -
                                        self->m_waitingQueue.m_begin); i++) {
        if (self->m_waitingQueue.m_begin[i] == pPed) {
            return true;
        }
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003ffd40);
#endif

#ifdef NON_MATCHING
CPedAttractor* CPedAttractorManager_RegisterPedWithAttractor(CPedAttractorManager* self, CPed* pPed,
                                                             C2dEffect* pEffect,
                                                             const CMatrix& matrix) {
    if (pEffect->type != EFFECT_PED_ATTRACTOR || CPedAttractorManager_IsPedRegisteredWithAnyAttractor(self, pPed) != 0) {
        return NULL;
    }
    switch (pEffect->pedattr.type) {
    case ATTRACTOR_ATM:
        return CPedAttractorManager_RegisterPed(pPed, pEffect, matrix, &self->m_atmAttractors);
    case ATTRACTOR_SEAT:
        return CPedAttractorManager_RegisterPed(pPed, pEffect, matrix, &self->m_seatAttractors);
    case ATTRACTOR_STOP:
        return CPedAttractorManager_RegisterPed(pPed, pEffect, matrix, &self->m_stopAttractors);
    case ATTRACTOR_PIZZA:
        return CPedAttractorManager_RegisterPed(pPed, pEffect, matrix, &self->m_pizzaAttractors);
    case ATTRACTOR_SHELTER:
        return CPedAttractorManager_RegisterPed(pPed, pEffect, matrix, &self->m_shelterAttractors);
    case ATTRACTOR_ICECREAM:
        return CPedAttractorManager_RegisterPed(pPed, pEffect, matrix, &self->m_iceCreamAttractors);
    default:
        return NULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003ffdb0);
#endif

#ifdef NON_MATCHING
s32 CPedAttractorManager_DeRegisterPed(CPedAttractorManager* self, CPed* pPed,
                                       CPedAttractor* pAttractor, s32 flag) {
    if (pAttractor == NULL || pAttractor->m_pEffect->type != EFFECT_PED_ATTRACTOR ||
        CPedAttractorManager_IsPedRegisteredWithAnyAttractor(self, pPed) == 0) {
        return 0;
    }
    CPedAttractorVector* vec;
    switch (pAttractor->m_pEffect->pedattr.type) {
    case ATTRACTOR_ATM:
        vec = &self->m_atmAttractors;
        break;
    case ATTRACTOR_SEAT:
        vec = &self->m_seatAttractors;
        break;
    case ATTRACTOR_STOP:
        vec = &self->m_stopAttractors;
        break;
    case ATTRACTOR_PIZZA:
        vec = &self->m_pizzaAttractors;
        break;
    case ATTRACTOR_SHELTER:
        vec = &self->m_shelterAttractors;
        break;
    case ATTRACTOR_ICECREAM:
        vec = &self->m_iceCreamAttractors;
        break;
    default:
        return 0;
    }
    return CPedAttractorManager_DeRegisterPedFromVector(pPed, pAttractor, vec, flag);
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003ffee8);
#endif

#ifdef NON_MATCHING
s32 CPedAttractorManager_BroadcastArrival(CPedAttractorManager* self, CPed* pPed,
                                          CPedAttractor* pAttractor) {
    if (pAttractor == NULL || pAttractor->m_pEffect->type != EFFECT_PED_ATTRACTOR ||
        CPedAttractorManager_IsPedRegisteredWithAnyAttractor(self, pPed) == 0) {
        return 0;
    }
    switch (pAttractor->m_pEffect->pedattr.type) {
    case ATTRACTOR_ATM:
        return CPedAttractorManager_BroadcastArrivalFromVector(pPed, pAttractor, &self->m_atmAttractors);
    case ATTRACTOR_SEAT:
        return CPedAttractorManager_BroadcastArrivalFromVector(pPed, pAttractor, &self->m_seatAttractors);
    case ATTRACTOR_STOP:
        return CPedAttractorManager_BroadcastArrivalFromVector(pPed, pAttractor, &self->m_stopAttractors);
    case ATTRACTOR_PIZZA:
        return CPedAttractorManager_BroadcastArrivalFromVector(pPed, pAttractor, &self->m_pizzaAttractors);
    case ATTRACTOR_SHELTER:
        return CPedAttractorManager_BroadcastArrivalFromVector(pPed, pAttractor, &self->m_shelterAttractors);
    case ATTRACTOR_ICECREAM:
        return CPedAttractorManager_BroadcastArrivalFromVector(pPed, pAttractor, &self->m_iceCreamAttractors);
    default:
        return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003ffff8);
#endif

#ifdef NON_MATCHING
s32 CPedAttractorManager_BroadcastDeparture(CPedAttractorManager* self, CPed* pPed,
                                            CPedAttractor* pAttractor) {
    if (pAttractor == NULL || pAttractor->m_pEffect->type != EFFECT_PED_ATTRACTOR ||
        CPedAttractorManager_IsPedRegisteredWithAnyAttractor(self, pPed) == 0) {
        return 0;
    }
    switch (pAttractor->m_pEffect->pedattr.type) {
    case ATTRACTOR_ATM:
        return CPedAttractorManager_BroadcastDepartureFromVector(pPed, pAttractor, &self->m_atmAttractors);
    case ATTRACTOR_SEAT:
        return CPedAttractorManager_BroadcastDepartureFromVector(pPed, pAttractor, &self->m_seatAttractors);
    case ATTRACTOR_STOP:
        return CPedAttractorManager_BroadcastDepartureFromVector(pPed, pAttractor, &self->m_stopAttractors);
    case ATTRACTOR_PIZZA:
        return CPedAttractorManager_BroadcastDepartureFromVector(pPed, pAttractor, &self->m_pizzaAttractors);
    case ATTRACTOR_SHELTER:
        return CPedAttractorManager_BroadcastDepartureFromVector(pPed, pAttractor, &self->m_shelterAttractors);
    case ATTRACTOR_ICECREAM:
        return CPedAttractorManager_BroadcastDepartureFromVector(pPed, pAttractor, &self->m_iceCreamAttractors);
    default:
        return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00400120);
#endif

#ifdef NON_MATCHING
s32 CPedAttractorManager_IsAtHeadOfQueue(CPedAttractorManager* self, CPed* pPed,
                                         CPedAttractor* pAttractor) {
    if (pAttractor == NULL || pAttractor->m_pEffect->type != EFFECT_PED_ATTRACTOR ||
        CPedAttractorManager_IsPedRegisteredWithAnyAttractor(self, pPed) == 0) {
        return 0;
    }
    switch (pAttractor->m_pEffect->pedattr.type) {
    case ATTRACTOR_ATM:
        return CPedAttractorManager_IsAtHeadOfQueueFromVector(pPed, pAttractor, &self->m_atmAttractors);
    case ATTRACTOR_SEAT:
        return CPedAttractorManager_IsAtHeadOfQueueFromVector(pPed, pAttractor, &self->m_seatAttractors);
    case ATTRACTOR_STOP:
        return CPedAttractorManager_IsAtHeadOfQueueFromVector(pPed, pAttractor, &self->m_stopAttractors);
    case ATTRACTOR_PIZZA:
        return CPedAttractorManager_IsAtHeadOfQueueFromVector(pPed, pAttractor, &self->m_pizzaAttractors);
    case ATTRACTOR_SHELTER:
        return CPedAttractorManager_IsAtHeadOfQueueFromVector(pPed, pAttractor, &self->m_shelterAttractors);
    case ATTRACTOR_ICECREAM:
        return CPedAttractorManager_IsAtHeadOfQueueFromVector(pPed, pAttractor, &self->m_iceCreamAttractors);
    default:
        return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00400248);
#endif

#ifdef NON_MATCHING
s32 CPedAttractorManager_IsInQueue(CPedAttractorManager* self, CPed* pPed,
                                   CPedAttractor* pAttractor) {
    if (pAttractor == NULL || pAttractor->m_pEffect->type != EFFECT_PED_ATTRACTOR ||
        CPedAttractorManager_IsPedRegisteredWithAnyAttractor(self, pPed) == 0) {
        return 0;
    }
    switch (pAttractor->m_pEffect->pedattr.type) {
    case ATTRACTOR_ATM:
        return CPedAttractorManager_IsInQueueFromVector(pPed, pAttractor, &self->m_atmAttractors);
    case ATTRACTOR_SEAT:
        return CPedAttractorManager_IsInQueueFromVector(pPed, pAttractor, &self->m_seatAttractors);
    case ATTRACTOR_STOP:
        return CPedAttractorManager_IsInQueueFromVector(pPed, pAttractor, &self->m_stopAttractors);
    case ATTRACTOR_PIZZA:
        return CPedAttractorManager_IsInQueueFromVector(pPed, pAttractor, &self->m_pizzaAttractors);
    case ATTRACTOR_SHELTER:
        return CPedAttractorManager_IsInQueueFromVector(pPed, pAttractor, &self->m_shelterAttractors);
    case ATTRACTOR_ICECREAM:
        return CPedAttractorManager_IsInQueueFromVector(pPed, pAttractor, &self->m_iceCreamAttractors);
    default:
        return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00400370);
#endif

#ifdef NON_MATCHING
s32 CPedAttractorManager_IsPedRegisteredWithAnyAttractor(CPedAttractorManager* self, CPed* pPed) {
    if (CPedAttractorManager_IsPedRegistered(pPed, &self->m_seatAttractors) != 0) {
        return 1;
    }
    if (CPedAttractorManager_IsPedRegistered(pPed, &self->m_atmAttractors) != 0) {
        return 1;
    }
    if (CPedAttractorManager_IsPedRegistered(pPed, &self->m_stopAttractors) != 0) {
        return 1;
    }
    if (CPedAttractorManager_IsPedRegistered(pPed, &self->m_pizzaAttractors) != 0) {
        return 1;
    }
    if (CPedAttractorManager_IsPedRegistered(pPed, &self->m_shelterAttractors) != 0) {
        return 1;
    }
    return CPedAttractorManager_IsPedRegistered(pPed, &self->m_iceCreamAttractors) != 0;
}
#else
s32 CPedAttractorManager_IsPedRegisteredWithAnyAttractor(CPedAttractorManager* self, CPed* pPed) {
    if (CPedAttractorManager_IsPedRegistered(pPed, &self->m_seatAttractors) != 0) {
        return 1;
    }
    if (CPedAttractorManager_IsPedRegistered(pPed, &self->m_atmAttractors) != 0) {
        return 1;
    }
    if (CPedAttractorManager_IsPedRegistered(pPed, &self->m_stopAttractors) != 0) {
        return 1;
    }
    if (CPedAttractorManager_IsPedRegistered(pPed, &self->m_pizzaAttractors) != 0) {
        return 1;
    }
    if (CPedAttractorManager_IsPedRegistered(pPed, &self->m_shelterAttractors) != 0) {
        return 1;
    }
    return CPedAttractorManager_IsPedRegistered(pPed, &self->m_iceCreamAttractors) != 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CPedAttractorManager_IsPedRegistered(CPed* pPed, CPedAttractorVector* vec) {
    s32 count = static_cast<s32>(vec->m_end - vec->m_begin);
    for (s32 i = 0; i < count; i++) {
        CPedAttractor* attractor = vec->m_begin[i];
        if (CPedAttractor_IsRegisteredWithPed(attractor, pPed)) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00400538);
#endif

#ifdef NON_MATCHING
#define PUSH_ATTRACTOR(vec, attr) \
    do { \
        if ((vec)->m_end == (vec)->m_capacity) { \
            s32 oldCount = static_cast<s32>((vec)->m_end - (vec)->m_begin); \
            s32 newCount = oldCount + (oldCount != 0 ? oldCount : 1); \
            u32 bytes = static_cast<u32>(newCount) * sizeof(CPedAttractor*); \
            CPedAttractor** newBuf; \
            if (newCount == 0) { \
                newBuf = NULL; \
                bytes = 0; \
            } else if (bytes < 0x101) { \
                newBuf = static_cast<CPedAttractor**>(StlPoolAlloc(bytes)); \
            } else { \
                newBuf = static_cast<CPedAttractor**>(AllocMemory(static_cast<s32>(bytes))); \
            } \
            CPedAttractor** dst = newBuf; \
            if ((vec)->m_end != (vec)->m_begin) { \
                u32 oldSize = static_cast<u32>(reinterpret_cast<u8*>((vec)->m_end) - reinterpret_cast<u8*>((vec)->m_begin)); \
                dst = reinterpret_cast<CPedAttractor**>(static_cast<u8*>(MemMoveBytes(newBuf, (vec)->m_begin, oldSize)) + oldSize); \
            } \
            if (dst != NULL) { \
                *dst = (attr); \
            } \
            dst++; \
            if ((vec)->m_begin != NULL) { \
                u32 oldBytes = static_cast<u32>(reinterpret_cast<u8*>((vec)->m_capacity) - reinterpret_cast<u8*>((vec)->m_begin)); \
                if (oldBytes < 0x101) { \
                    StlPoolFree((vec)->m_begin, oldBytes); \
                } else { \
                    FreeMemory((vec)->m_begin); \
                } \
            } \
            (vec)->m_begin = newBuf; \
            (vec)->m_end = dst; \
            (vec)->m_capacity = reinterpret_cast<CPedAttractor**>(reinterpret_cast<u8*>(newBuf) + bytes); \
        } else { \
            if ((vec)->m_end != NULL) { \
                *(vec)->m_end = (attr); \
            } \
            (vec)->m_end++; \
        } \
    } while (0)

CPedAttractor* CPedAttractorManager_RegisterPed(CPed* pPed, C2dEffect* pEffect,
                                                const CMatrix& matrix,
                                                CPedAttractorVector* vec) {
    CPedAttractor* attractor = NULL;
    s32 count = static_cast<s32>(vec->m_end - vec->m_begin);
    for (s32 i = 0; i < count; i++) {
        CPedAttractor* existing = vec->m_begin[i];
        CVectorPad effectPos;
        GxtTextFn_004016a8(pEffect, matrix, &effectPos);
        if (existing->m_pEffect == pEffect &&
            effectPos.x == existing->m_vecEffectPos.x &&
            effectPos.y == existing->m_vecEffectPos.y &&
            effectPos.z == existing->m_vecEffectPos.z) {
            s32 slot = CPedAttractor_ComputeFreeSlot(existing);
            if (CPedAttractorManager_IsApproachable(pEffect, matrix, slot, pPed) == 0) {
                return NULL;
            }
            attractor = existing;
            break;
        }
    }

    if (attractor != NULL) {
        goto register_attractor;
    }

    if (CPedAttractorManager_IsApproachable(pEffect, matrix, 0, pPed) == 0) {
        return NULL;
    }

    switch (pEffect->pedattr.type) {
    case ATTRACTOR_ATM: {
        CPedAttractor* created = static_cast<CPedAttractor*>(AllocMemory(0x90));
        CPedAttractor_Construct(created, pEffect, matrix, gGxtText_004C3218, gGxtText_004C321C, gGxtText_004C3220,
                     gGxtText_004C3224, gGxtText_004C3228, gGxtText_004C322C, gGxtText_004C3230, gGxtText_004C3234);
        created->m_vtable = reinterpret_cast<void**>(gGxtText_00491A60);
        attractor = created;
        PUSH_ATTRACTOR(vec, attractor);
        break;
    }
    case ATTRACTOR_SEAT: {
        CPedAttractor* created = static_cast<CPedAttractor*>(AllocMemory(0x90));
        CPedAttractor_Construct(created, pEffect, matrix, gGxtText_004C3238, gGxtText_004C323C, gGxtText_004C3240,
                     gGxtText_004C3244, gGxtText_004C3248, gGxtText_004C324C, gGxtText_004C3250, gGxtText_004C3254);
        created->m_vtable = reinterpret_cast<void**>(gGxtText_00491A30);
        attractor = created;
        PUSH_ATTRACTOR(vec, attractor);
        break;
    }
    case ATTRACTOR_STOP: {
        CPedAttractor* created = static_cast<CPedAttractor*>(AllocMemory(0x90));
        CPedAttractor_Construct(created, pEffect, matrix, gGxtText_004C3258, gGxtText_004C325C, gGxtText_004C3260,
                     gGxtText_004C3264, gGxtText_004C3268, gGxtText_004C326C, gGxtText_004C3270, gGxtText_004C3274);
        created->m_vtable = reinterpret_cast<void**>(gGxtText_00491A00);
        attractor = created;
        PUSH_ATTRACTOR(vec, attractor);
        break;
    }
    case ATTRACTOR_PIZZA: {
        CPedAttractor* created = static_cast<CPedAttractor*>(AllocMemory(0x90));
        CPedAttractor_Construct(created, pEffect, matrix, gGxtText_004C3278, gGxtText_004C327C, gGxtText_004C3280,
                     gGxtText_004C3284, gGxtText_004C3288, gGxtText_004C328C, gGxtText_004C3290, gGxtText_004C3294);
        created->m_vtable = reinterpret_cast<void**>(gGxtText_004919D0);
        attractor = created;
        PUSH_ATTRACTOR(vec, attractor);
        break;
    }
    case ATTRACTOR_SHELTER: {
        CPedAttractor* created = static_cast<CPedAttractor*>(AllocMemory(0x90));
        CPedAttractor_Construct(created, pEffect, matrix, gGxtText_004C329C, gGxtText_004C32A0, gGxtText_004C32A4,
                     gGxtText_004C32A8, gGxtText_004C32AC, gGxtText_004C32B0, gGxtText_004C32B4, gGxtText_004C32B8);
        created->m_vtable = reinterpret_cast<void**>(gGxtText_004919A0);
        attractor = created;
        PUSH_ATTRACTOR(vec, attractor);
        break;
    }
    case ATTRACTOR_ICECREAM: {
        CPedAttractor* created = static_cast<CPedAttractor*>(AllocMemory(0x90));
        CPedAttractor_Construct(created, pEffect, matrix, gGxtText_004C32BC, gGxtText_004C32C0, gGxtText_004C32C4,
                     gGxtText_004C32C8, gGxtText_004C32CC, gGxtText_004C32D0, gGxtText_004C32D4, gGxtText_004C32D8);
        created->m_vtable = reinterpret_cast<void**>(gGxtText_00491970);
        attractor = created;
        PUSH_ATTRACTOR(vec, attractor);
        break;
    }
    default:
        break;
    }

register_attractor:
    if (attractor != NULL) {
        CPedAttractor_RegisterPed(attractor, pPed);
    }
    return attractor;
}
#undef PUSH_ATTRACTOR
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_004005c8);
#endif

#ifdef NON_MATCHING
s32 CPedAttractorManager_DeRegisterPedFromVector(CPed* pPed, CPedAttractor* pAttractor,
                                                 CPedAttractorVector* vec,
                                                 s32 flag) {
    if (pAttractor == NULL) {
        return 0;
    }
    CPedAttractor* found = NULL;
    s32 count = static_cast<s32>(vec->m_end - vec->m_begin);
    for (s32 i = 0; i < count; i++) {
        if (vec->m_begin[i] == pAttractor) {
            found = vec->m_begin[i];
            break;
        }
    }
    if (found == NULL) {
        return 0;
    }
    CPedAttractor_DeRegisterPed(found, pPed, flag);
    if (CPedAttractor_GetNoOfRegisteredPeds(found) != 0) {
        return 1;
    }
    for (CPedAttractor** it = vec->m_begin; it != vec->m_end; ++it) {
        if (*it == found) {
            if (it + 1 != vec->m_end) {
                u32 remaining = static_cast<u32>(reinterpret_cast<u8*>(vec->m_end) - reinterpret_cast<u8*>(it + 1));
                MemMoveBytes(it, it + 1, remaining);
            }
            --vec->m_end;
            break;
        }
    }
    if (found != NULL) {
        ((void (*)(CPedAttractor*, s32))found->m_vtable[3])(found, 3);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00400f38);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CPedAttractorManager_BroadcastArrivalFromVector(CPed* pPed, CPedAttractor* pAttractor, CPedAttractorVector* vec) {
    if (pAttractor == NULL) {
        return 0;
    }
    CPedAttractor* found = NULL;
    s32 count = (s32)(vec->m_end - vec->m_begin);
    for (s32 i = 0; i < count; i++) {
        if (vec->m_begin[i] == pAttractor) {
            found = vec->m_begin[i];
            break;
        }
    }
    if (found == NULL) {
        return 0;
    }
    CPedAttractor_BroadcastArrival(found, pPed);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00401058);
#endif

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_004010E4);

#ifdef NON_MATCHING
s32 CPedAttractorManager_BroadcastDepartureFromVector(CPed* pPed, CPedAttractor* pAttractor, CPedAttractorVector* vec) {
    if (pAttractor == NULL) {
        return 0;
    }
    CPedAttractor* found = NULL;
    s32 count = (s32)(vec->m_end - vec->m_begin);
    for (s32 i = 0; i < count; i++) {
        if (vec->m_begin[i] == pAttractor) {
            found = vec->m_begin[i];
            break;
        }
    }
    if (found == NULL) {
        return 0;
    }
    found->BroadcastDeparture(pPed);
    if (CPedAttractor_GetNoOfRegisteredPeds(found) != 0) {
        return 1;
    }
    for (CPedAttractor** it = vec->m_begin; it != vec->m_end; ++it) {
        if (*it == found) {
            if (it + 1 != vec->m_end) {
                MemMoveBytes(it, it + 1, (u8*)vec->m_end - (u8*)(it + 1));
            }
            --vec->m_end;
            break;
        }
    }
    if (found != NULL) {
        ((void (*)(CPedAttractor*, s32))found->m_vtable[3])(found, 3);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_004010e8);
#endif

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_0040120C);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CPedAttractorManager_IsAtHeadOfQueueFromVector(CPed* pPed, CPedAttractor* pAttractor, CPedAttractorVector* vec) {
    if (pAttractor == NULL) {
        return 0;
    }
    CPedAttractor* found = NULL;
    s32 count = (s32)(vec->m_end - vec->m_begin);
    for (s32 i = 0; i < count; i++) {
        if (vec->m_begin[i] == pAttractor) {
            found = vec->m_begin[i];
            break;
        }
    }
    if (found == NULL) {
        return 0;
    }
    return found->IsAtHeadOfQueue(pPed);
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00401210);
#endif

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_004012A4);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CPedAttractorManager_IsInQueueFromVector(CPed* pPed, CPedAttractor* pAttractor, CPedAttractorVector* vec) {
    if (pAttractor == NULL) {
        return 0;
    }
    CPedAttractor* found = NULL;
    s32 count = (s32)(vec->m_end - vec->m_begin);
    for (s32 i = 0; i < count; i++) {
        if (vec->m_begin[i] == pAttractor) {
            found = vec->m_begin[i];
            break;
        }
    }
    if (found == NULL) {
        return 0;
    }
    return CPedAttractor_IsInQueue(found, pPed);
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_004012a8);
#endif

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_00401334);

#ifdef NON_MATCHING
bool CPedAttractorManager_HasEmptySlot(CPedAttractorManager* self, const C2dEffect* pEffect) {
    if (pEffect == NULL || pEffect->type != EFFECT_PED_ATTRACTOR) {
        return false;
    }

    CPedAttractor* pAttractor = NULL;
    switch (pEffect->pedattr.type) {
    case ATTRACTOR_ATM:
        pAttractor = CPedAttractorManager_FindAssociatedAttractor(pEffect, &self->m_atmAttractors);
        break;
    case ATTRACTOR_SEAT:
        pAttractor = CPedAttractorManager_FindAssociatedAttractor(pEffect, &self->m_seatAttractors);
        break;
    case ATTRACTOR_STOP:
        pAttractor = CPedAttractorManager_FindAssociatedAttractor(pEffect, &self->m_stopAttractors);
        break;
    case ATTRACTOR_PIZZA:
        pAttractor = CPedAttractorManager_FindAssociatedAttractor(pEffect, &self->m_pizzaAttractors);
        break;
    case ATTRACTOR_SHELTER:
        pAttractor = CPedAttractorManager_FindAssociatedAttractor(pEffect, &self->m_shelterAttractors);
        break;
    case ATTRACTOR_ICECREAM:
        pAttractor = CPedAttractorManager_FindAssociatedAttractor(pEffect, &self->m_iceCreamAttractors);
        break;
    default:
        break;
    }

    if (pAttractor == NULL) {
        return true;
    }
    return CPedAttractor_GetNoOfRegisteredPeds(pAttractor) < pAttractor->m_nMaxPedsInAttractor;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00401338);
#endif

#ifdef NON_MATCHING
CPedAttractor* CPedAttractorManager_FindAssociatedAttractor(const C2dEffect* pEffect, CPedAttractorVector* vec) {
    s32 count = (s32)(vec->m_end - vec->m_begin);
    for (s32 i = 0; i < count; i++) {
        CPedAttractor* pAttractor = vec->m_begin[i];
        if (pAttractor->m_pEffect == pEffect) {
            return pAttractor;
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00401408);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
bool CPedAttractorManager_IsApproachable(const C2dEffect* pEffect, const CMatrix& matrix,
                                         s32 slot, CPed* pPed) {
    (void)slot;
    if (pEffect->pedattr.type == ATTRACTOR_SHELTER) {
        CVectorPad effectPos;
        GxtTextFn_004016a8(pEffect, matrix, &effectPos);
        return CWorld_GetIsLineOfSightClear(&pPed->m_matrix.pos, &effectPos, 1, 0, 0, 0, 0, 0) != 0;
    }

    CVectorPad useDir;
    GxtTextFn_00401778(pEffect, matrix, &useDir);
    CVectorPad effectPos;
    GxtTextFn_004016a8(pEffect, matrix, &effectPos);

    u8 type = pEffect->pedattr.type;
    f32 dp = -(useDir.x * effectPos.x + useDir.y * effectPos.y + useDir.z * effectPos.z);
    if (type == ATTRACTOR_ATM || type == ATTRACTOR_PIZZA || type == ATTRACTOR_ICECREAM) {
        dp = -dp;
        useDir.x = -useDir.x;
        useDir.y = -useDir.y;
        useDir.z = -useDir.z;
    }

    f32 facing = useDir.x * pPed->m_matrix.pos.x + useDir.y * pPed->m_matrix.pos.y +
                 useDir.z * pPed->m_matrix.pos.z + dp;
    if (facing > 0.0f) {
        CVectorPad pedToAttractor = pPed->m_matrix.pos - effectPos;
        pedToAttractor.Normalise();
        f32 dot = pedToAttractor.x * useDir.x + pedToAttractor.y * useDir.y +
                  pedToAttractor.z * useDir.z;
        if (dot <= gGxtText_004C32E4) {
            return false;
        }
        if (GxtTextFn_00199600(2.0f, &pPed->m_matrix.pos, &effectPos, 0) != 0) {
            return true;
        }
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00401458);
#endif

#ifdef NON_MATCHING
void GxtTextFn_004016a8(const C2dEffect* pEffect, const CMatrix& matrix, CVectorPad* out) {
    *out = matrix.pos + Multiply3x3(matrix, pEffect->pos);
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_004016a8);
#endif

#ifdef NON_MATCHING
void GxtTextFn_00401778(const C2dEffect* pEffect, const CMatrix& matrix, CVectorPad* out) {
    *out = Multiply3x3(matrix, CVectorPad(pEffect->pedattr.useDir.x, pEffect->pedattr.useDir.y, pEffect->pedattr.useDir.z));
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00401778);
#endif

#ifdef NON_MATCHING
void GxtTextFn_00401830(const C2dEffect* pEffect, const CMatrix& matrix, CVectorPad* out) {
    *out = Multiply3x3(matrix, CVectorPad(pEffect->pedattr.queueDir.x, pEffect->pedattr.queueDir.y, pEffect->pedattr.queueDir.z));
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00401830);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPedAtmAttractor_UpdatePedStateOnDeparture(CPedAttractor* self, CPed* pPed) {
    (void)self;
    s32 amount = static_cast<s32>((GxtTextFn_00443bc8(GetRandomNumber(), 50) << 1) >> 32) + 1;
    pPed->m_nPedMoney = static_cast<u16>(pPed->m_nPedMoney + amount * 20);
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_004018e8);
#endif

#ifdef NON_MATCHING
extern "C" void CPedAttractorManager_UnusedStub_00401940(void) __asm__("func_00401940");
extern "C" void CPedAttractorManager_UnusedStub_00401940(void) {
}
#else
extern "C" void CPedAttractorManager_UnusedStub_00401940(void) {
}
#endif

#ifdef NON_MATCHING
extern "C" void CPedAttractorManager_UnusedStub_00401948(void) __asm__("func_00401948");
extern "C" void CPedAttractorManager_UnusedStub_00401948(void) {
}
#else
extern "C" void GxtTextFn_00401948(void) {
}
#endif

#ifdef NON_MATCHING
extern "C" void CPedAttractorManager_UnusedStub_00401950(void) __asm__("func_00401950");
extern "C" void CPedAttractorManager_UnusedStub_00401950(void) {
}
#else
extern "C" void CPedAttractorManager_UnusedStub_00401948(void) {
}
#endif

#ifdef NON_MATCHING
extern "C" void CPedAttractorManager_UnusedStub_00401958(void) __asm__("func_00401958");
extern "C" void CPedAttractorManager_UnusedStub_00401958(void) {
}
#else
extern "C" void CPedAttractorManager_UnusedStub_00401950(void) {
}
#endif

#ifdef NON_MATCHING
void ClampDecrementU16_00401960(u32 unused, u8* data) __asm__("func_00401960");
void ClampDecrementU16_00401960(u32 unused, u8* data) {
    u16* value = reinterpret_cast<u16*>(data + 0x77E);
    if (*value >= 11) {
        *value = static_cast<u16>(*value - 10);
    } else {
        *value = 0;
    }
}
#else
void CPedAttractorManager_UnusedStub_00401958(u32 a, u8* b) {
    if (*(u16*)(b + 0x77E) >= 0xB) {
        *(u16*)(b + 0x77E) = *(u16*)(b + 0x77E) - 0xA;
    } else {
        *(u16*)(b + 0x77E) = 0;
    }
}
#endif

#ifdef NON_MATCHING
void StaticInit_ShelterDisplacements(s32 initialize, s32 priority) {
    if (priority == 0xFFFF && initialize != 0) {
        g_ShelterDisplacements.begin = NULL;
        g_ShelterDisplacements.capacity = NULL;
        g_ShelterDisplacements.end = NULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00401980);
#endif

void GxtTextFn_004019b0(void) { StaticInit_ShelterDisplacements(1, 0xFFFF); }

#ifdef NON_MATCHING
CListBlock* CListBlock_Init(CListBlock* block) __asm__("FUN_004019d0");
CListBlock* CListBlock_Init(CListBlock* block) {
    block->m_nField0C = 0;
    block->m_pEntries = NULL;
    block->m_nCount = 0;
    block->m_pNext = NULL;
    block->m_pPrev = NULL;
    return block;
}
#else
void* CListBlock_Init(void* p) {
    u32* w = (u32*)p;
    w[3] = 0;
    w[4] = 0;
    w[2] = 0;
    w[0] = 0;
    w[1] = 0;
    return p;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void CListBlock_Destroy(CListBlock* block, u32 flags) __asm__("FUN_004019f0");
void CListBlock_Destroy(CListBlock* block, u32 flags) {
    if (block->m_pPrev != NULL) {
        block->m_pPrev->m_pNext = block->m_pNext;
    }
    if (block->m_pNext != NULL) {
        block->m_pNext->m_pPrev = block->m_pPrev;
    }
    u8* entries = block->m_pEntries;
    block->m_pNext = NULL;
    block->m_pPrev = NULL;
    if (entries != NULL) {
        HeapFree(GetMainHeap(), block->m_pEntries);
    }
    if (flags & 1) {
        FreeMemory(block);
    }
}
#else
void CListBlock_Destroy(u32* p, u32 flags) {
    if ((u32*)p[1] != NULL) {
        *(u32*)p[1] = p[0];
    }
    if (p[0] != 0) {
        *(u32*)(p[0] + 4) = p[1];
    }
    void* buf = (void*)p[4];
    p[0] = 0;
    p[1] = 0;
    if (buf != NULL) {
        HeapFree(GetMainHeap(), (void*)p[4]);
    }
    if (flags & 1) {
        FreeMemory(p);
    }
}
#endif

#ifdef NON_MATCHING
void CListBlock_Allocate(CListBlock* list, s32 count) __asm__("FUN_00401a78");
void CListBlock_Allocate(CListBlock* list, s32 count) {
    if (list->m_pEntries != NULL) {
        HeapFree(GetMainHeap(), list->m_pEntries);
    }
    u8* entries = (u8*)OperatorNewArray(count * 0x18);
    list->m_nCount = count;
    list->m_pEntries = entries;
}
#else
void CListBlock_Allocate(u32* p, s32 count) {
    if (p[4] != 0) {
        HeapFree(GetMainHeap(), (void*)p[4]);
    }
    void* buf = OperatorNewArray(count * 0x18);
    p[2] = count;
    p[4] = (u32)buf;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void CListBlock_ForEach(CListBlock* list, void (*callback)(void*, s32), s32 arg) {
    s32 i = 0;
    if (list->m_nCount > 0) {
        s32 offset = 0;
        do {
            i++;
            callback(list->m_pEntries + offset, arg);
            offset += 0x18;
        } while (i < list->m_nCount);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00401ad8);
#endif
}
