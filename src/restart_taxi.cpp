#include "common.h"
#include "CVector.h"
#include "CQuaternion.h"
#include "CMatrix.h"
#include "CAutomobile.h"
#include "CBike.h"
#include "CPed.h"
#include "CPad.h"
#include "CPlayerInfo.h"
#include "CHud.h"
#include "CModelInfo.h"
#include "CCutsceneMgr.h"
#include "waypoints.h"

static inline f32 sqrtf_ee(f32 x) {
    f32 r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

enum eShortCutState {
    SHORTCUT_NONE = 0,
    SHORTCUT_INIT,
    SHORTCUT_IDLE,
    SHORTCUT_GETTING_IN,
    SHORTCUT_TRANSITION,
    SHORTCUT_ARRIVING,
    SHORTCUT_GETTING_OUT
};

struct PlayerInfoStub {
    u8* m_pPed;
    u8 pad[0x190 - 4];
};

struct UnkListNode {
    u16 next;
    u16 prev;
    u32 flags;
    void (**vtable)();
};

struct UnkListMgr {
    UnkListNode* pool0;
    UnkListNode* pool1;
    UnkListNode* pool2;
    UnkListNode* pool3;
    s16 free0;
    s16 free1;
    s16 free2;
    s16 free3;
};

struct UnkTextElem {
    u8 pad00[4];
    u8 field_04;
    u8 pad05[5];
    u32 field_0A_packed; // at 0x0A
};

struct UnkTextData {
    u8 pad00[4];
    void* m_vtable;
    u8 pad08[4];
    f32 field_0C;
    f32 field_10;
    u8 pad14[0x0C];
    s32 field_20;
    void* field_24;
    u8 field_28;
    u8 pad29[3];
    f32 field_2C;
    f32 field_30;
    s32 field_34;
    u8 field_38;
    u8 pad39[3];
    f32 field_3C;
    f32 field_40;
    f32 field_44;
    f32 field_48;
    s32 field_4C;
    s32 field_50;
};

struct UnkDirtyFlags {
    u16 flags;
    u16 baseFlags;
};

struct UnkSkelData;

struct UnkStream {
    u32 pad00;
    u8* ptr;

    inline u8 ReadU8() {
        u8 v = *ptr;
        ptr++;
        return v;
    }

    inline u32 ReadU32() {
        u8 b0 = ReadU8();
        u8 b1 = ReadU8();
        u8 b2 = ReadU8();
        u8 b3 = ReadU8();
        return (u32)b0 | ((u32)b1 << 8) | (((u32)b2 | ((u32)b3 << 8)) << 16);
    }
};

struct UnkTextObj {
    u8 pad00[4];
    u8 field_04;
    u8 pad05[5];
    u8 key[4];              // 0x0A..0x0D
    u8 pad0E[0x0A];         // 0x0E..0x17
    UnkDirtyFlags* m_pDirtyFlags; // 0x18
    u8 pad1C[0x5C];         // 0x1C..0x77
    UnkTextData* m_pData;   // 0x78
    u8 pad7C[8];            // 0x7C..0x83
    void* m_vtable;         // 0x84
};

struct PackedKey4 {
    u8 b[4];

    inline u16 GetSequence() const {
        return *reinterpret_cast<const u16*>(b + 2);
    }
} __attribute__((packed));

extern "C" {
    extern UnkListMgr gRestartTaxi_0050BFF0 __asm__("D_0050BFF0");
    extern s32 gRestartTaxi_0050C008 __asm__("D_0050C008");
    extern void* gRestartTaxi_00490428 __asm__("D_00490428");
    extern void* gEmptyString __asm__("D_004CD030");
    extern void* gRestartTaxi_00490368 __asm__("D_00490368");
    extern void* gRestartTaxi_004903C8 __asm__("D_004903C8");

    extern u8 gRestartTaxi_004CD39C __asm__("D_004CD39C");
    extern u8 gRestartTaxi_004CD39D __asm__("D_004CD39D");
    extern CVehicle* CGameLogic_pShortCutTaxi __asm__("D_004CD358");
    extern s32 gRestartTaxi_004CD3A0 __asm__("D_004CD3A0");
    extern CVector4 gRestartTaxi_0050C010 __asm__("D_0050C010");
    extern CVector4 gRestartTaxi_0050C020 __asm__("D_0050C020");
    extern CVector4 gRestartTaxi_0050C030[16] __asm__("D_0050C030");
    extern CVector4 gRestartTaxi_0050C130 __asm__("D_0050C130");
    extern f32 gRestartTaxi_004CD3A4 __asm__("D_004CD3A4");
    extern f32 gRestartTaxi_004CD3A8 __asm__("D_004CD3A8");
    extern f32 gRestartTaxi_004CD3B0 __asm__("D_004CD3B0");
    extern s32 gRestartTaxi_004CD3B4 __asm__("D_004CD3B4");
    extern f32 gRestartTaxi_0072F860[16] __asm__("D_0072F860");
    extern char gRestartTaxi_004ADF90[] __asm__("D_004ADF90");

    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern PlayerInfoStub gPlayers[] __asm__("D_004E4910");
    extern u8 ms_nGameClockHours __asm__("D_004CD148");
    extern u8 ms_nGameClockMinutes __asm__("D_004CD149");
    extern s32 CStats_DaysPassed __asm__("D_004CD354");

    extern s32 CCarCtrl_NumMissionCars __asm__("D_0048A974");
    extern s32 CCarCtrl_NumRandomCars __asm__("D_0048A96C");
    extern CRadar* gRadar __asm__("D_0048F548");
    extern void* ms_pVehiclePool __asm__("D_00487A98");

    void ZeroMemory(void*, s32, s32) __asm__("FUN_0045cfb8");
    UnkListNode* RestartTaxiFn_0040d618(void*) __asm__("FUN_0040d618");
    UnkListNode* RestartTaxiFn_0040d648(void*) __asm__("FUN_0040d648");
    void RestartTaxiFn_002dfec8(void*) __asm__("FUN_002dfec8");
    void RestartTaxiFn_002e0010(void*) __asm__("FUN_002e0010");
    void RestartTaxiFn_0038e778(void*) __asm__("FUN_0038e778");
    void RestartTaxiFn_002e01b0(void*, void*) __asm__("FUN_002e01b0");
    void* RestartTaxiFn_0038e9f8(void*, PackedKey4, u8*) __asm__("FUN_0038e9f8");
    void String_Assign(void*, s32, s32) __asm__("FUN_0046fe48");
    void CTimer_Stop(void*) __asm__("FUN_002f4d30");
    void RestartTaxiFn_003cbe10(void) __asm__("FUN_003cbe10");
    void RestartTaxiFn_003cc058(void*) __asm__("FUN_003cc058");
    void CTimer_Update(void) __asm__("FUN_002f4960");
    void RestartTaxiFn_0010d138(void*, s32) __asm__("FUN_0010d138");
    void RestartTaxiFn_00228750(u8, u8) __asm__("FUN_00228750");
    void RestartTaxiFn_001e2348(s32) __asm__("FUN_001e2348");
    void CStreaming_RequestModel(s32, s32, const char*) __asm__("FUN_003cb900");
    void CStreaming_LoadAllRequestedModels(s32) __asm__("FUN_003cba50");
    void CRadar_Alloc(void) __asm__("FUN_00471a48");
    s32 CPool_GetIndex(void*, void*) __asm__("FUN_00478928");
    void CRadar_ClearBlipForEntity(void*, s32, s32) __asm__("FUN_001152e8");
    CPed* RestartTaxiFn_0024a430(void) __asm__("FUN_0024a430");
    void RestartTaxiFn_0024a8c0(CPed*, CVehicle*) __asm__("FUN_0024a8c0");
    void CCarCtrl_JoinCarWithRoadSystem(CVehicle*) __asm__("FUN_0043b580");
    void* GetPad(s32) __asm__("FUN_002852a8");
    void FindPlayerCoors(CVectorPad*) __asm__("FUN_0024a150");
    void* OperatorNewArray(s32) __asm__("FUN_002bd178");
    void OperatorDeleteArray(void*) __asm__("FUN_002bd1d8");
    void RestartTaxiFn_00335a20(void*, s32) __asm__("FUN_00335a20");
    void CVehicle_DeleteFromPool(void*) __asm__("FUN_003e6910");
    void RestartTaxiFn_00337208(void*) __asm__("FUN_00337208");
    extern void* gRestartTaxi_00490438 __asm__("D_00490438");
    UnkListMgr* PoolList_Init(UnkListMgr* self) __asm__("FUN_0024ac48");
    void PoolList_DestroyNodes(UnkListMgr* mgr, UnkListNode* node) __asm__("FUN_0024ace8");
    void PoolList_ReleaseNode(UnkListMgr* mgr, UnkListNode* node) __asm__("FUN_0024ad58");
    void PoolList_InsertAfter(UnkListMgr* mgr, UnkListNode* node, UnkListNode* after) __asm__("FUN_0024aef8");
    u16 PoolList_GetIndex(UnkListMgr* mgr, UnkListNode* node) __asm__("FUN_0024af80");
    UnkListNode* PoolList_GetNode(UnkListMgr* mgr, u16 index) __asm__("FUN_0024b080");
    UnkTextData* TextData_InitBase(UnkTextData* self) __asm__("FUN_0024b130");
    UnkTextData* TextData_Init(UnkTextData* self, u8 style, f32 x, f32 y) __asm__("FUN_0024b178");
    bool TextData_Equals(const UnkTextData* lhs, const UnkTextData* rhs) __asm__("FUN_0024b240");
    UnkTextObj* TextObj_Create(UnkTextObj* self, void* owner, u8 style, f32 x, f32 y) __asm__("FUN_0024b3a0");
    s32 TextObj_ProcessStateUpdate(UnkTextObj* self, void* outBuf, PackedKey4* keyA, PackedKey4* keyB) __asm__("FUN_0024b4f0");
    void TextData_BuildDirtyFlags(void* self, UnkTextData* cur, UnkTextData* prev, UnkDirtyFlags* dirty) __asm__("FUN_0024b638");
    void RestartTaxiFn_0024e3c0(s32, s32) __asm__("FUN_0024e3c0");
    void RestartTaxiFn_00473238(f32, f32, f32, f32, CQuaternion*) __asm__("FUN_00473238");
    void RestartTaxiFn_00404d70(const CQuaternion*, CMatrix*) __asm__("FUN_00404d70");

    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern u32 gRestartTaxi_004CD3AC __asm__("D_004CD3AC");
    extern u8 TheCamera[] __asm__("D_006F44D0");
    extern void* gTextObject __asm__("D_0048A2A0");
    extern const char gRestartTaxi_004ADFA0[] __asm__("D_004ADFA0");
    extern void* TheHud __asm__("D_0048F374");

    s32 CStreaming_HasModelLoaded(s32) __asm__("FUN_003cba78");
    void* CVehicle_NewFromPool(s32) __asm__("FUN_003e68e0");
    CVehicle* CAutomobile_Construct(void*, s32, s32, s32) __asm__("FUN_001337f0");
    void CPlaceable_SetPosn(void*, f32, f32, f32) __asm__("FUN_00472688");
    void CPlaceable_SetHeading(void*, f32) __asm__("FUN_003a60c8");
    void RestartTaxiFn_00151a88(void*) __asm__("FUN_00151a88");
    void CTheScripts_ClearSpaceForMissionEntity(void*, void*, s32) __asm__("FUN_0025a428");
    void CWorld_Add(void*) __asm__("FUN_0018f8f8");
    void RestartTaxiFn_003e90e8(void*) __asm__("FUN_003e90e8");
    void RestartTaxiFn_001151e0(void*, s32, s32, s32, s32) __asm__("FUN_001151e0");
    void SetPedObjective(void*, s32, void*) __asm__("FUN_003bb670");
    void CGameLogic_AbandonShortCutIfTaxiHasBeenMessedWith(void) __asm__("FUN_0024df60");
    void CGameLogic_AbandonShortCutIfPlayerMilesAway(void) __asm__("FUN_0024e090");
    void CGameLogic_AddShortCutPointAfterDeath(CVector4 pos, f32 angle) __asm__("FUN_0024e168");
    void CGameLogic_AddShortCutDropOffPointForMission(CVector4 pos, f32 angle) __asm__("FUN_0024e1d0");
    void CGameLogic_AfterDeathArrestSetUpShortCutTaxi(void) __asm__("FUN_0024e220");
    UnkSkelData* RpHAnimHierarchyCreate(s32 count, u32* arr2, u32* arr1, u32 flags) __asm__("FUN_0024e670");
    s32 RpHAnimIDGetIndex(UnkSkelData* hierarchy, u32 id) __asm__("FUN_0024e880");
    CBmx* CBmx_Construct(CBmx* self, s32 modelIndex, u8 createdBy) __asm__("FUN_0024ebc8");
    CPed* CVehicle_GetPassenger(void*, s32) __asm__("FUN_003f3968");
    void CCamera_SetFadeColour(void*, s32, s32, s32) __asm__("FUN_0037c3f8");
    void CCamera_Fade(void*, f32, s32) __asm__("FUN_00376d90");
    void* AllocMemory(s32) __asm__("FUN_002bd148");
    void* CText_Construct(void*) __asm__("FUN_003fb340");
    void* Text_Get(void*, const char*) __asm__("FUN_003fb1a8");
    void CMessages_AddBigMessage(void*, s32, s32) __asm__("FUN_003af508");
    void CTimer_Suspend(void) __asm__("FUN_002f4ca8");
    void RestartTaxiFn_0010d368(void*) __asm__("FUN_0010d368");
    void RestartTaxiFn_003cbe68(void*) __asm__("FUN_003cbe68");
    void RestartTaxiFn_003cbe90(void*) __asm__("FUN_003cbe90");
    void SetFrictionMoveSpeed(void*, void*) __asm__("FUN_003562c0");
    void RestartTaxiFn_003af4a0(void) __asm__("FUN_003af4a0");
    void CHud_Alloc(s32) __asm__("FUN_00470cf8");
    void RestartTaxiFn_0031ca18(void*, s32, s32) __asm__("FUN_0031ca18");
    void CTimer_Resume(void) __asm__("FUN_002f4cc0");
    void RestartTaxiFn_00219688(void*, void*) __asm__("FUN_00219688");
    f32 CVectorAtan2(f32, f32) __asm__("FUN_0044a648");
    void RestartTaxiFn_002dff28(void*, f32, f32, f32, f32) __asm__("FUN_002dff28");
    s32 TextObj_ProcessDirtyData(UnkTextObj*, void*, UnkTextData*, UnkTextData*) __asm__("FUN_0024b818");
    void TextData_WriteDirty(UnkTextObj*, void*, UnkTextData*, const UnkDirtyFlags&) __asm__("FUN_0024b8c0");
    void TextData_ReadDirty(UnkTextObj*, UnkStream*, UnkTextData*) __asm__("FUN_0024bad8");
    void TextData_UpdateMotion(UnkTextData*, void*) __asm__("FUN_0024bca0");
    void TextObj_SetTargetPosition(UnkTextObj*, f32, f32, f32) __asm__("FUN_0024bda8");
    void* TextObj_GetTargetPosition(UnkTextObj*) __asm__("FUN_0024bec0");
    void* TextObj_GetString(UnkTextObj*) __asm__("FUN_0024bf90");
    void TextObj_SetScale(f32, f32, UnkTextObj*) __asm__("FUN_0024bff0");
    void* TextObj_GetScale(UnkTextObj*) __asm__("FUN_0024c070");
    void TextObj_SetOption(UnkTextObj*, u8) __asm__("FUN_0024c0d0");
    void TextObj_SetStyle(UnkTextObj*, u8) __asm__("FUN_0024c198");
    void TextObj_SetWidth(UnkTextObj*, s32) __asm__("FUN_0024c260");
    void TextObj_NoOp(void) __asm__("FUN_0024c328");
    void TextObj_SetIntValue(UnkTextObj*, s32) __asm__("FUN_0024c338");
    void CGameLogic_Update(void) __asm__("FUN_0024c428");
    void CGameLogic_RestorePlayerAfterRespawn(CPed*, CVectorPad, f32) __asm__("FUN_0024cf50");
    void RestartTaxiFn_0038e350(void*) __asm__("FUN_0038e350");
    void* HeapAlloc(void*, s32) __asm__("FUN_002bc730");
    void RestartTaxiFn_0038f5c0(void*, PackedKey4, void*) __asm__("FUN_0038f5c0");
    void* RestartTaxiFn_0021bf50(void*, void*) __asm__("FUN_0021bf50");
    void RestartTaxiFn_001adc18(void*, void*) __asm__("FUN_001adc18");
    void CPhysical_ApplyMoveForce(f32, f32, f32, CPhysical*) __asm__("FUN_00347d20");
    void* RestartTaxiFn_0038e928(void*, PackedKey4) __asm__("FUN_0038e928");
    s32 RestartTaxiFn_0045cd7c(const void*, const void*, s32) __asm__("FUN_0045cd7c");
    void RestartTaxiFn_002e0270(void*, UnkTextData*, UnkTextData*, u16*) __asm__("FUN_002e0270");
    void RestartTaxiFn_002e0420(void*, void*, UnkTextData*, u16) __asm__("FUN_002e0420");
    void RestartTaxiFn_001b1c80(void*, void*) __asm__("FUN_001b1c80");
    void RestartTaxiFn_001b1de8(void*, void*) __asm__("FUN_001b1de8");
    f32 GameCos(f32) __asm__("FUN_0044a0e0");
    f32 GameSin(f32) __asm__("FUN_0044a2d0");
    void RestartTaxiFn_002e0638(void*, UnkStream*, UnkTextData*) __asm__("FUN_002e0638");
    void RestartTaxiFn_001b2010(UnkStream*, void*) __asm__("FUN_001b2010");
    void RestartTaxiFn_001b1f60(UnkStream*, void*) __asm__("FUN_001b1f60");
    void CBike_Construct(CBmx*, s32, u8) __asm__("FUN_00335298");
    void RestartTaxiFn_002c0988(void*, void*, s32) __asm__("FUN_002c0988");
    void CPhysical_ApplyTurnForce(f32, f32, f32, f32, f32, f32, CPhysical*) __asm__("FUN_00347e78");
    void RestartTaxiFn_003e9568(CVehicle*, CEntity*) __asm__("FUN_003e9568");
    extern u8 gRestartTaxi_007094E8[] __asm__("D_007094E8");
    extern u8 gRestartTaxi_006EDEC0[] __asm__("D_006EDEC0");

    void RestartTaxiFn_0036d548(void*) __asm__("FUN_0036d548");
    void RestartTaxiFn_00238038(CPed*) __asm__("FUN_00238038");
    void CFire_Extinguish(CFire*) __asm__("FUN_002be8d0");
    void QuitEnteringCar(CPed*) __asm__("FUN_003021c0");
    void SetInVehicle(CPed*, s32) __asm__("FUN_00219cb8");
    void SetPedState(CPed*, s32) __asm__("FUN_00219340");
    void CPed_SetMyVehicle(CPed*, s32) __asm__("FUN_002195d8");
    void CPed_SetVehicleAnim(CPed*, CAnimBlendAssociation*) __asm__("FUN_00219418");
    void RestartTaxiFn_003aa730(void*) __asm__("FUN_003aa730");
    void CPed_RestartNonPartialAnims(CPed*) __asm__("FUN_001eff60");
    void* CPlayerPed_GetPlayerInfoForThisPlayerPed(CPed*) __asm__("FUN_00237fb0");
    void CPlayerInfo_MakePlayerSafe(void*, s32) __asm__("FUN_0024a940");
    void CPed_ClearWeapons(CPed*) __asm__("FUN_00200440");
    void RestartTaxiFn_0023a320(CPed*, s32) __asm__("FUN_0023a320");
    void RestartTaxiFn_0022ff20(CPed*) __asm__("FUN_0022ff20");
    void RestartTaxiFn_00356288(f32, f32, f32, CPed*) __asm__("FUN_00356288");
    void CPed_RestoreHeadingRate(CPed*) __asm__("FUN_00210720");
    void CWorld_Remove(CPed*, s32) __asm__("FUN_0018fa50");
    void CGameLogic_ClearShortCut(void) __asm__("FUN_0024d728");
    void CGameLogic_SetUpShortCut(CVector4 startPos, f32 startAngle, CVector4 endPos, f32 endAngle) __asm__("FUN_0024d658");
    void RestartTaxiFn_0031db00(void*) __asm__("FUN_0031db00");
    void RestartTaxiFn_003af3d0(void) __asm__("FUN_003af3d0");
    void RestartTaxiFn_001ad600(void*) __asm__("FUN_001ad600");
    void RestartTaxiFn_0043b520(void) __asm__("FUN_0043b520");
    void RestartTaxiFn_001984a8(f32, const void*, s32) __asm__("FUN_001984a8");
    extern u32 CGame_currArea __asm__("D_00489F7C");
    void RestartTaxiFn_003cc0d0(s32) __asm__("FUN_003cc0d0");
    void RestartTaxiFn_0037c2c8(void*) __asm__("FUN_0037c2c8");
    void CCamera_Restore(void*) __asm__("FUN_0037bf30");
    void RestartTaxiFn_0036d640(void) __asm__("FUN_0036d640");
    void RestartTaxiFn_0025d778(void) __asm__("FUN_0025d778");
    void RestartTaxiFn_0028b0c0(void) __asm__("FUN_0028b0c0");
    extern char gRestartTaxi_00487400[] __asm__("D_00487400");
    void RestartTaxiFn_00214900(void*, const char*) __asm__("FUN_00214900");
    void RestartTaxiFn_00214a08(void*) __asm__("FUN_00214a08");
    void RestartTaxiFn_0031c170(void*, s32) __asm__("FUN_0031c170");
    extern u8 gRestartTaxi_0050AA08[] __asm__("D_0050AA08");
    void RestartTaxiFn_0023afb0(void*) __asm__("FUN_0023afb0");
    s32 RestartTaxiFn_0031f3b8(void*) __asm__("FUN_0031f3b8");
    void RestartTaxiFn_0031f3c0(void*, s32) __asm__("FUN_0031f3c0");
    void RestartTaxiFn_00174848(CPed*) __asm__("FUN_00174848");
    extern u8 MusicManager[] __asm__("D_004E41E0");
    void RestartTaxiFn_00188a20(void*) __asm__("FUN_00188a20");
    void RestartTaxiFn_003cc0a8(const void*) __asm__("FUN_003cc0a8");
    s32 RestartTaxiFn_00346898(CBike*, s32) __asm__("FUN_00346898");
    CAnimBlendAssociation* CAnimManager_AddAnimation(void*, void*, s32, s32) __asm__("FUN_00224fd0");
    CAnimBlendAssociation* CPed_GetVehicleAnim(CPed*) __asm__("FUN_00219438");
    void RestartTaxiFn_002fd098(void*, void*) __asm__("FUN_002fd098");
    void OnEnterCarTaskComplete(void*, void*) __asm__("FUN_002fd838");
    void RestartTaxiFn_002fd668(void*, void*) __asm__("FUN_002fd668");
    void CPed_SetFall(CPed*, s32, s32, s32) __asm__("FUN_002022f0");
    void RestartTaxiFn_00300818(void*, void*, u16, s32) __asm__("FUN_00300818");
    s32 CPed_IsGangMember(void*) __asm__("FUN_0020c320");
    void NotifyTargetPedJacked(void*, CPed*) __asm__("FUN_00307550");
    extern CCutsceneMgr* gGameState __asm__("D_0048F820");
    void CGameState_Alloc(void) __asm__("FUN_00472cf8");
    void CGameLogic_UpdateShortCut(void) __asm__("FUN_0024d7d8");
    extern s32 CMenuManager_m_bWantToLoad __asm__("D_0048A650");
    void RestartTaxiFn_0024a670(CPlayerInfo*) __asm__("FUN_0024a670");
    void RestartTaxiFn_0024a770(CPlayerInfo*) __asm__("FUN_0024a770");
    extern u32 m_snPreviousTimeInMilliseconds __asm__("D_004CD16C");
    void RestartTaxiFn_00255de0(void) __asm__("FUN_00255de0");
    s32 IsPedInVehicle(CPed*) __asm__("FUN_00219d50");
    void CVehicle_SetDriver(CVehicle*, s32) __asm__("FUN_003f3918");
    void CVehicle_RemovePassenger(CVehicle*, CPed*) __asm__("FUN_003e8ab8");
    void RestartTaxiFn_002791d0(void) __asm__("FUN_002791d0");
    CVectorPad CPlayerInfo_GetPos(CPlayerInfo*) __asm__("FUN_0024a0d8");
    void RestartTaxiFn_00370fb0(const CVectorPad*, CVectorPad*, f32*) __asm__("FUN_00370fb0");
    void RestartTaxiFn_00371370(const CVectorPad*, CVectorPad*, f32*) __asm__("FUN_00371370");
    extern u8 gRestartTaxi_004CD3B8 __asm__("D_004CD3B8");
    extern u8 gRestartTaxi_004CD3B9 __asm__("D_004CD3B9");
    void CGameLogic_PassTime(s32 time) __asm__("FUN_0024d5b8");
    extern f32 CCarCtrl_CarDensityMultiplier __asm__("D_0048A968");
    void RestartTaxiFn_0036c4e8(s32) __asm__("FUN_0036c4e8");
    void RestartTaxiFn_00378dd8(void*) __asm__("FUN_00378dd8");
    extern void* gpEmpireMgr __asm__("D_0048F050");
    void CEmpireMgr_Alloc(void) __asm__("FUN_0046ffb8");
    void RestartTaxiFn_002e4428(void*) __asm__("FUN_002e4428");
    void CGameLogic_LoadSceneAtPos(void*) __asm__("FUN_0024cee8");
    void CGameLogic_RemoveShortCutDropOffPointForMission(void) __asm__("FUN_0024e210");
    extern f32 gRestartTaxi_006F4C90 __asm__("D_006F4C90");
    void RestartTaxiFn_001abae0(void*) __asm__("FUN_001abae0");
    extern u8 gRestartTaxi_0048A994 __asm__("D_0048A994");
    extern u8 gRestartTaxi_004CD3BA __asm__("D_004CD3BA");
    void RestartTaxiFn_0022fef0(CPed*) __asm__("FUN_0022fef0");
    extern u8 gRestartTaxi_004CD3BB __asm__("D_004CD3BB");
    extern u8 gRestartTaxi_004CD3BC __asm__("D_004CD3BC");
    s32 CTheScripts_IsPlayerOnAMission(void) __asm__("FUN_00255da8");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    s64 RestartTaxiFn_00443bc8(u64, u64) __asm__("FUN_00443bc8");
    extern const char gRestartTaxi_004ADF38[] __asm__("D_004ADF38");
    extern const char gRestartTaxi_004ADF48[] __asm__("D_004ADF48");
    void FormatString(char*, const char*, ...) __asm__("FUN_0045f378");

    s32 RestartTaxiFn_001b4fa8(RwFrame*) __asm__("FUN_001b4fa8");
    CMatrix* RwFrameGetLTM(RwFrame*) __asm__("FUN_001b50b0");
    void RestartTaxiFn_002c0a40(CMatrix*, const CMatrix*, const CMatrix*) __asm__("FUN_002c0a40");
    void RestartTaxiFn_0024e420(const CQuaternion*, CMatrix*) __asm__("FUN_0024e420");

    CAnimBlendAssociation* RpAnimBlendClumpGetAssociation(RwObject*, s32) __asm__("FUN_001787e8");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern void* gAnimManager __asm__("D_0048F048");
    void CAnimManager_Alloc(void) __asm__("FUN_0046fe00");
    CAnimBlendAssociation* CAnimManager_BlendAnimation(void*, RwObject*, s32, s32, f32) __asm__("FUN_00225148");
    void CAnimBlendAssociation_SetCurrentTime(CAnimBlendAssociation*, f32) __asm__("FUN_0018eb70");
    void CAnimBlendAssociation_SetFinishCallback(CAnimBlendAssociation*, void (*)(void*, void*), void*) __asm__("FUN_0018ece8");
    void CBmx_ApplySprintImpulse(void*, void*) __asm__("FUN_00250a88");
    void CBmx_CalcWheelSuspension(CBmx*, f32*, f32*) __asm__("FUN_00250b68");
    void CBmx_ProcessPedEnterExit(CBmx*, CPed*, s32) __asm__("FUN_00253118");
    void CBmx_ProcessSprint(CBmx*) __asm__("FUN_002507a8");
    void SetMoveState(CPed*, s32) __asm__("FUN_001ef918");
    void RestartTaxiFn_0033e238(CPed*, CBike*, s32*, tBikeHandlingData*, s32) __asm__("FUN_0033e238");
    f32 PowF(f32, f32) __asm__("FUN_0044aa28");
    void CEntity_PruneReferences(CEntity*) __asm__("FUN_0036d5e8");
    void RestartTaxiFn_002cf818(CBike*, s32*) __asm__("FUN_002cf818");
    void RestartTaxiFn_00345078(CBike*, s32*) __asm__("FUN_00345078");
    s32 CPad_GetSteeringLeftRight(CPad*) __asm__("FUN_002852c0");
    f32 RestartTaxiFn_0023a948(CPed*, s32) __asm__("FUN_0023a948");
    f32 RestartTaxiFn_0023ab80(CPed*, s32) __asm__("FUN_0023ab80");
    s32 CPad_GetAccelerate(CPad*) __asm__("FUN_002861d0");
    s32 RestartTaxiFn_0023a870(f32, CPed*, s64) __asm__("FUN_0023a870");
    s32 RestartTaxiFn_002861f0(CPad*) __asm__("FUN_002861f0");
    void RestartTaxiFn_00428c48(CVehicle*) __asm__("FUN_00428c48");
    void CPhysical_ProcessControl(CPhysical*) __asm__("FUN_00348988");
    void RestartTaxiFn_00433918(CVehicle*, s32) __asm__("FUN_00433918");
    void RestartTaxiFn_001c8e58(f32, void*, u8*) __asm__("FUN_001c8e58");
    f32 RestartTaxiFn_003e6b68(f32, s32, f32*, f32*) __asm__("FUN_003e6b68");
    void RestartTaxiFn_003451a8(CBike*) __asm__("FUN_003451a8");
    void RestartTaxiFn_00336ca0(CBike*) __asm__("FUN_00336ca0");
    void RestartTaxiFn_004380e0(CVehicle*) __asm__("FUN_004380e0");
    void CVehicle_SetHandbrake(CVehicle*, s32) __asm__("FUN_003f3718");

    extern s32 gRestartTaxi_00487410 __asm__("D_00487410");
    void CVehicle_PreRenderNoOp(void) __asm__("FUN_003ef900");
    void CVehicle_UpdateVisualDamage(void*, s32) __asm__("FUN_0038a118");
    void DestroyRwMatrix(void*) __asm__("FUN_002c04c8");
    void RestartTaxiFn_00404ce8(CQuaternion*, CVectorPad*, f32) __asm__("FUN_00404ce8");
    f32 Asin(f32) __asm__("FUN_0044a548");
}

extern "C" {

#ifdef NON_MATCHING
UnkListMgr* PoolList_Init(UnkListMgr* self) {
    self->pool0->next = 0xFFFF;
    self->pool1->next = 0xFFFF;
    self->pool2->next = 0xFFFF;
    self->pool3->next = 0xFFFF;
    ZeroMemory(&self->free0, 0, 8);
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024ac48);
#endif

extern "C" {
    UnkListMgr* RestartTaxiFn_0024aca0(void) __asm__("FUN_0024aca0");
    void PoolList_UnlinkNode(UnkListMgr* mgr, UnkListNode* node) __asm__("FUN_0024ae88");
    bool PoolList_HasCountRemaining(u32 unused, u8* base, u32 idx, s32 count) __asm__("FUN_0024b0f0");
    UnkTextObj* RestartTaxiFn_0024b470(UnkTextObj* self) __asm__("FUN_0024b470");
    void RestartTaxiFn_0024b4a8(UnkTextObj* self, void* arg) __asm__("FUN_0024b4a8");
    void RestartTaxiFn_0024bc80(void* unused, UnkTextData* a, void* b) __asm__("FUN_0024bc80");
    void RestartTaxi_ResetState(void) __asm__("FUN_0024c400");
    void CGameLogic_LoadSceneAtPos(void* pos) __asm__("FUN_0024cee8");
    void CGameLogic_RemoveShortCutDropOffPointForMission(void) __asm__("FUN_0024e210");
    void CGameLogic_ResetShortCutDropOff(void) __asm__("FUN_0024e400");
    u32 AnimObj_GetUserData(u8* self) __asm__("FUN_0024e650");
    u8* AnimObj_SetUserData(u8* self, u32 val) __asm__("FUN_0024e658");
    u32 AnimHeader_GetFlags(u32* self) __asm__("FUN_0024e668");
    void* RtAnimAnimationCreate(u32 a, s32 b, s32 c, f32 d) __asm__("FUN_0024e7b8");
    s32 RpHAnimHierarchyDestroy(u8* self) __asm__("FUN_0024e818");
    u32 RpHAnimHierarchyGetMatrixArray(u8* self) __asm__("FUN_0024e878");
    s32 ReleaseObjectIfNotNull(void* ptr) __asm__("FUN_0024eb68");
    u32 GetObjectField0C(u8* self) __asm__("FUN_0024eb90");
    u32 GetObjectFieldA4(u8* self) __asm__("FUN_0024eb98");
    s32 SetObjectField08(u8* self, u32 val) __asm__("FUN_0024eba0");
    u32 GetObjectField2C(u8* self) __asm__("FUN_0024ebb0");
    u8* SetObjectField2C(u8* self, u32 val) __asm__("FUN_0024ebb8");
    void RestartTaxiFn_0024ed78(u8* self, u32 flags) __asm__("FUN_0024ed78");
    void RestartTaxiFn_0024edd0(u8* self) __asm__("FUN_0024edd0");
    f32 RestartTaxiFn_00252F80(void) __asm__("func_00252F80");
}

UnkListMgr* RestartTaxiFn_0024aca0(void) {
    if (gRestartTaxi_0050C008 == 0) {
        PoolList_Init(&gRestartTaxi_0050BFF0);
        gRestartTaxi_0050C008 = 1;
    }
    return &gRestartTaxi_0050BFF0;
}

#ifdef NON_MATCHING
void PoolList_UnlinkNode(UnkListMgr* mgr, UnkListNode* node) __asm__("FUN_0024ae88");

void PoolList_DestroyNodes(UnkListMgr* mgr, UnkListNode* node) {
    while (node != NULL) {
        UnkListNode* next = RestartTaxiFn_0040d618(node);
        PoolList_UnlinkNode(mgr, node);
        PoolList_ReleaseNode(mgr, node);
        node = next;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024ace8);
#endif

#ifdef NON_MATCHING
void PoolList_ReleaseNode(UnkListMgr* mgr, UnkListNode* node) {
    typedef void (*DestroyNodeFn)(UnkListNode*);
    reinterpret_cast<DestroyNodeFn>(node->vtable[0x38 / 4])(node);
    node->flags &= ~1u;

    u8* nodeAddr = reinterpret_cast<u8*>(node);
    u8* pool1 = reinterpret_cast<u8*>(mgr->pool1);
    u8* pool0 = reinterpret_cast<u8*>(mgr->pool0);
    u8* pool3 = reinterpret_cast<u8*>(mgr->pool3);
    u8* pool2 = reinterpret_cast<u8*>(mgr->pool2);
    if (nodeAddr >= pool1 && nodeAddr < pool1 + 0x14) {
        node->next = static_cast<u16>(mgr->free1);
        mgr->free1 = static_cast<s16>((nodeAddr - pool1) / 0x14);
    } else if (nodeAddr >= pool0 && nodeAddr < pool0 + 0x20) {
        node->next = static_cast<u16>(mgr->free0);
        mgr->free0 = static_cast<s16>((nodeAddr - pool0) / 0x20);
    } else if (nodeAddr >= pool3 && nodeAddr < pool3 + 0x80) {
        node->next = static_cast<u16>(mgr->free3);
        mgr->free3 = static_cast<s16>((nodeAddr - pool3) / 0x80);
    } else {
        node->next = static_cast<u16>(mgr->free2);
        mgr->free2 = static_cast<s16>((nodeAddr - pool2) / 0x60);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024ad58);
#endif

#ifdef NON_MATCHING
void PoolList_UnlinkNode(UnkListMgr* mgr, UnkListNode* node) __asm__("FUN_0024ae88");

void PoolList_UnlinkNode(UnkListMgr* mgr, UnkListNode* node) {
    (void)mgr;
    UnkListNode* prev = RestartTaxiFn_0040d648(node);
    UnkListNode* next = RestartTaxiFn_0040d618(node);
    if (prev != NULL) {
        prev->next = node->next;
    }
    if (next != NULL) {
        next->prev = node->prev;
    }
    node->next = 0xFFFF;
    node->prev = 0xFFFF;
}
#else
void PoolList_UnlinkNode(UnkListMgr* mgr, UnkListNode* node) {
    UnkListNode* prev = (UnkListNode*)RestartTaxiFn_0040d648(node);
    UnkListNode* next = (UnkListNode*)RestartTaxiFn_0040d618(node);
    if (prev != NULL) {
        prev->next = node->next;
    }
    if (next != NULL) {
        next->prev = node->prev;
    }
    node->next = 0xFFFF;
    node->prev = 0xFFFF;
}
#endif

INCLUDE_ASM("asm/nonmatchings/restart_taxi", func_0024AEF0);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void PoolList_InsertAfter(UnkListMgr* mgr, UnkListNode* node, UnkListNode* after) {
    u16 nodeIndex = PoolList_GetIndex(mgr, node);
    UnkListNode* prevNode = PoolList_GetNode(mgr, after->prev);
    node->next = PoolList_GetIndex(mgr, after);
    node->prev = after->prev;
    if (prevNode != NULL) {
        prevNode->next = nodeIndex;
    }
    after->prev = nodeIndex;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024aef8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u16 PoolList_GetIndex(UnkListMgr* mgr, UnkListNode* node) {
    if (node == NULL) {
        return 0xFFFF;
    }

    u8* p = reinterpret_cast<u8*>(node);
    u8* pool1 = reinterpret_cast<u8*>(mgr->pool1);
    if (p >= pool1 && p < pool1 + 0x14) {
        return static_cast<u16>((p - pool1) / 0x14);
    }

    u8* pool0 = reinterpret_cast<u8*>(mgr->pool0);
    if (p >= pool0 && p < pool0 + 0x20) {
        return static_cast<u16>(1 + (p - pool0) / 0x20);
    }

    u8* pool2 = reinterpret_cast<u8*>(mgr->pool2);
    if (p >= pool2 && p < pool2 + 0x60) {
        return static_cast<u16>(2 + (p - pool2) / 0x60);
    }

    u8* pool3 = reinterpret_cast<u8*>(mgr->pool3);
    u8* inPool3 = (p >= pool3 && p < pool3 + 0x80) ? p : NULL;
    s32 delta = static_cast<s32>(
        reinterpret_cast<u32>(inPool3) - reinterpret_cast<u32>(pool3));
    return static_cast<u16>(3 + (delta >> 7));
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024af80);
#endif

INCLUDE_ASM("asm/nonmatchings/restart_taxi", func_0024B070);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
UnkListNode* PoolList_GetNode(UnkListMgr* mgr, u16 index) {
    if (index == 0xFFFF) {
        return NULL;
    }
    if (index < 3) {
        if (index < 2) {
            if (index == 0) {
                return mgr->pool1;
            }
            return reinterpret_cast<UnkListNode*>(
                reinterpret_cast<u8*>(mgr->pool0) + (index - 1) * 0x20);
        }
        return reinterpret_cast<UnkListNode*>(
            reinterpret_cast<u8*>(mgr->pool2) + (index - 2) * 0x60);
    }
    return reinterpret_cast<UnkListNode*>(
        reinterpret_cast<u8*>(mgr->pool3) + (index - 3) * 0x80);
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024b080);
#endif

#ifdef NON_MATCHING
struct PoolListLinkEntry {
    u16 next;
    u8 pad02[0x0A];
};

bool PoolList_HasCountRemaining(u32 unused, PoolListLinkEntry* entries, u32 index, s32 count) __asm__("FUN_0024b0f0");

bool PoolList_HasCountRemaining(u32 unused, PoolListLinkEntry* entries, u32 index, s32 count) {
    (void)unused;
    u16 nextIndex;
    index &= 0xFFFF;
    if (count > 0 && index != 0xFFFF) {
        do {
            count--;
            nextIndex = entries[index].next;
            if (count < 1) {
                break;
            }
            index = nextIndex;
        } while (nextIndex != 0xFFFF);
    }
    return count == 0;
}
#else
bool PoolList_HasCountRemaining(u32 unused, u8* base, u32 idx, s32 count) {
    u16 next;
    idx &= 0xFFFF;
    if (count > 0 && idx != 0xFFFF) {
        do {
            count--;
            next = *(u16*)(base + idx * 0xC);
            if (count < 1)
                break;
            idx = next;
        } while (next != 0xFFFF);
    }
    return count == 0;
}
#endif

#ifdef NON_MATCHING
UnkTextData* TextData_InitBase(UnkTextData* self) {
    RestartTaxiFn_002dfec8(self);
    self->m_vtable = &gRestartTaxi_00490428;
    self->field_24 = &gEmptyString;
    self->field_20 = 0;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024b130);
#endif

#ifdef NON_MATCHING
UnkTextData* TextData_Init(UnkTextData* self, u8 style, f32 x, f32 y) {
    RestartTaxiFn_002dff28(self, x, y, 0.0f, 0.0f);
    self->field_38 = style;
    self->field_40 = 0.0f;
    self->field_44 = x;
    self->field_48 = y;
    self->field_3C = 0.0f;
    self->m_vtable = &gRestartTaxi_00490428;
    self->field_24 = &gEmptyString;
    self->field_2C = 0.7f;
    self->field_30 = 0.8f;
    self->field_34 = 480;
    self->field_50 = 1;
    self->field_20 = 0;
    self->field_28 = 0;
    self->field_4C = 0;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024b178);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
bool TextData_Equals(const UnkTextData* lhs, const UnkTextData* rhs) {
    if (lhs->field_28 != rhs->field_28) {
        return false;
    }
    if (lhs->field_2C != rhs->field_2C || lhs->field_30 != rhs->field_30) {
        return false;
    }
    if (lhs->field_34 != rhs->field_34) {
        return false;
    }
    if (lhs->field_38 != rhs->field_38) {
        return false;
    }
    if (lhs->field_3C != rhs->field_3C || lhs->field_40 != rhs->field_40) {
        return false;
    }
    if (lhs->field_44 != rhs->field_44 || lhs->field_48 != rhs->field_48) {
        return false;
    }
    if (lhs->field_20 != rhs->field_20 ||
        RestartTaxiFn_0045cd7c(lhs->field_24, rhs->field_24, lhs->field_20) != 0) {
        return false;
    }
    return lhs->field_4C == rhs->field_4C;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024b240);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
UnkTextObj* TextObj_Create(UnkTextObj* self, void* owner, u8 style, f32 x, f32 y) {
    RestartTaxiFn_002e0010(self);
    self->m_vtable = &gRestartTaxi_00490368;
    RestartTaxiFn_0038e350(self);
    PackedKey4 key = *reinterpret_cast<PackedKey4*>(self->key);
    UnkTextData* data = static_cast<UnkTextData*>(HeapAlloc(gRestartTaxi_007094E8, sizeof(UnkTextData)));
    data = TextData_Init(data, style, x, y);
    RestartTaxiFn_0038f5c0(self, key, data);
    RestartTaxiFn_001adc18(RestartTaxiFn_0021bf50(gRestartTaxi_006EDEC0 + 0x88, owner), self);
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024b3a0);
#endif

UnkTextObj* RestartTaxiFn_0024b470(UnkTextObj* self) {
    RestartTaxiFn_002e0010(self);
    self->m_vtable = &gRestartTaxi_00490368;
    return self;
}

void RestartTaxiFn_0024b4a8(UnkTextObj* self, void* arg) {
    self->m_vtable = &gRestartTaxi_004903C8;
    RestartTaxiFn_0038e778(self);
    RestartTaxiFn_002e01b0(self, arg);
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 TextObj_ProcessStateUpdate(UnkTextObj* self, void* outBuf, PackedKey4* keyA, PackedKey4* keyB) {
    UnkDirtyFlags dirty = *self->m_pDirtyFlags;
    if (static_cast<s16>(keyB->GetSequence() - dirty.baseFlags) < 0) {
        ZeroMemory(&dirty, -1, sizeof(dirty));
        UnkTextData* cur = static_cast<UnkTextData*>(RestartTaxiFn_0038e9f8(self, *keyA, NULL));
        TextData_WriteDirty(self, outBuf, cur, dirty);
        return 1;
    }
    UnkTextData* cur = static_cast<UnkTextData*>(RestartTaxiFn_0038e9f8(self, *keyA, NULL));
    UnkTextData* prev = static_cast<UnkTextData*>(RestartTaxiFn_0038e928(self, *keyB));
    return TextObj_ProcessDirtyData(self, outBuf, cur, prev);
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024b4f0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
static inline bool TextStrEq(const UnkTextData* lhs, const UnkTextData* rhs) {
    return lhs->field_20 == rhs->field_20 &&
           RestartTaxiFn_0045cd7c(lhs->field_24, rhs->field_24, lhs->field_20) == 0;
}

static inline bool TextVec2Eq(f32 lhsX, f32 lhsY, f32 rhsX, f32 rhsY) {
    return lhsX == rhsX && lhsY == rhsY;
}

void TextData_BuildDirtyFlags(void* self, UnkTextData* cur, UnkTextData* prev, UnkDirtyFlags* dirty) {
    RestartTaxiFn_002e0270(self, cur, prev, &dirty->baseFlags);
    if (!TextStrEq(prev, cur)) {
        dirty->flags |= 0x2;
    }
    if (!TextVec2Eq(prev->field_2C, prev->field_30, cur->field_2C, cur->field_30)) {
        dirty->flags |= 0x8;
    }
    if (prev->field_34 != cur->field_34) {
        dirty->flags |= 0x10;
    }
    if (!TextVec2Eq(prev->field_3C, prev->field_40, cur->field_3C, cur->field_40)) {
        dirty->flags |= 0x20;
    }
    if (!TextVec2Eq(prev->field_44, prev->field_48, cur->field_44, cur->field_48)) {
        dirty->flags |= 0x40;
    }
    if (prev->field_38 != cur->field_38) {
        dirty->flags |= 0x80;
    }
    if (prev->field_28 != cur->field_28) {
        dirty->flags |= 0x4;
    }
    if (prev->field_4C != cur->field_4C) {
        dirty->flags |= 0x100;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024b638);
#endif

#ifdef NON_MATCHING
s32 TextObj_ProcessDirtyData(UnkTextObj* self, void* outBuf, UnkTextData* cur, UnkTextData* prev) {
    UnkDirtyFlags dirty;
    ZeroMemory(&dirty, 0, sizeof(dirty));
    TextData_BuildDirtyFlags(self, cur, prev, &dirty);
    if (dirty.flags != 0 || dirty.baseFlags != 0) {
        TextData_WriteDirty(self, outBuf, cur, dirty);
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024b818);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
static inline void WriteU8(u8* buf, u8 v) {
    buf[(*(u16*)buf)++] = v;
}

static inline void WriteU32(u8* buf, u32 v) {
    WriteU8(buf, (u8)v);
    WriteU8(buf, (u8)(v >> 8));
    WriteU8(buf, (u8)(v >> 16));
    WriteU8(buf, (u8)(v >> 24));
}

void TextData_WriteDirty(UnkTextObj* self, void* outBuf, UnkTextData* data, const UnkDirtyFlags& dirty) {
    u8* buf = static_cast<u8*>(outBuf);
    u16 flags = dirty.flags;
    WriteU8(buf, (u8)flags);
    WriteU8(buf, (u8)(flags >> 8));
    RestartTaxiFn_002e0420(self, outBuf, data, dirty.baseFlags);
    if ((flags & 0x2) != 0) {
        RestartTaxiFn_001b1de8(outBuf, &data->field_20);
    }
    if ((flags & 0x8) != 0) {
        RestartTaxiFn_001b1c80(outBuf, &data->field_2C);
    }
    if ((flags & 0x10) != 0) {
        WriteU32(buf, (u32)data->field_34);
    }
    if ((flags & 0x20) != 0) {
        RestartTaxiFn_001b1c80(outBuf, &data->field_3C);
    }
    if ((flags & 0x40) != 0) {
        RestartTaxiFn_001b1c80(outBuf, &data->field_44);
    }
    if ((flags & 0x80) != 0) {
        WriteU8(buf, data->field_38);
    }
    if ((flags & 0x4) != 0) {
        WriteU8(buf, data->field_28);
    }
    if ((flags & 0x100) != 0) {
        WriteU32(buf, (u32)data->field_4C);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024b8c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void TextData_ReadDirty(UnkTextObj* self, UnkStream* stream, UnkTextData* data) {
    u16 flags = stream->ReadU8() | (stream->ReadU8() << 8);
    RestartTaxiFn_002e0638(self, stream, data);
    if ((flags & 0x002) != 0) {
        RestartTaxiFn_001b2010(stream, &data->field_20);
    }
    if ((flags & 0x008) != 0) {
        RestartTaxiFn_001b1f60(stream, &data->field_2C);
    }
    if ((flags & 0x010) != 0) {
        data->field_34 = (s32)stream->ReadU32();
    }
    if ((flags & 0x020) != 0) {
        RestartTaxiFn_001b1f60(stream, &data->field_3C);
    }
    if ((flags & 0x040) != 0) {
        RestartTaxiFn_001b1f60(stream, &data->field_44);
    }
    if ((flags & 0x080) != 0) {
        data->field_38 = stream->ReadU8();
    }
    if ((flags & 0x004) != 0) {
        data->field_28 = stream->ReadU8();
    }
    if ((flags & 0x100) != 0) {
        data->field_4C = (s32)stream->ReadU32();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024bad8);
#endif

void RestartTaxiFn_0024bc80(void* unused, UnkTextData* a, void* b) {
    TextData_UpdateMotion(a, b);
}

#ifdef NON_MATCHING
void TextData_UpdateMotion(UnkTextData* self, void* unused) {
    self->field_0C += self->field_3C;
    self->field_10 += self->field_40;

    if ((self->field_3C < 0.0f && self->field_0C <= self->field_44) ||
        (self->field_3C > 0.0f && self->field_0C >= self->field_44) ||
        (self->field_40 < 0.0f && self->field_10 <= self->field_48) ||
        (self->field_40 > 0.0f && self->field_10 >= self->field_48)) {
        self->field_0C = self->field_44;
        self->field_10 = self->field_48;
        self->field_3C = 0.0f;
        self->field_40 = 0.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024bca0);
#endif

INCLUDE_ASM("asm/nonmatchings/restart_taxi", func_0024BDA0);

#ifdef NON_MATCHING
void TextObj_SetTargetPosition(UnkTextObj* self, f32 x, f32 y, f32 duration) {
    UnkTextData* data = self->m_pData;
    if (data == NULL) {
        u8 out;
        self->m_pData = static_cast<UnkTextData*>(RestartTaxiFn_0038e9f8(self, *reinterpret_cast<PackedKey4*>(self->key), &out));
        self->field_04 = out;
        data = self->m_pData;
    }
    data->field_44 = x;
    data->field_48 = y;
    if (duration > 0.0f) {
        f32 inv = 1.0f / duration;
        data->field_3C = inv * (data->field_44 - data->field_0C);
        data->field_40 = inv * (y - data->field_10);
    } else {
        data->field_3C = 0.0f;
        data->field_0C = data->field_44;
        data->field_40 = 0.0f;
        data->field_10 = data->field_48;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024bda8);
#endif

#ifdef NON_MATCHING
void* TextObj_GetTargetPosition(UnkTextObj* self) {
    UnkTextData* data = self->m_pData;
    if (data == NULL) {
        u8 out;
        self->m_pData = static_cast<UnkTextData*>(RestartTaxiFn_0038e9f8(self, *reinterpret_cast<PackedKey4*>(self->key), &out));
        self->field_04 = out;
        data = self->m_pData;
    }
    return &data->field_44;
}

void RestartTaxiFn_0024bf20(UnkTextObj* self, s32* pair) {
    if (self->m_pData == NULL) {
        u8 out;
        self->m_pData = (UnkTextData*)RestartTaxiFn_0038e9f8(self, *(PackedKey4*)self->key, &out);
        self->field_04 = out;
    }
    String_Assign((u8*)self->m_pData + 0x20, pair[1], pair[0]);
}

void* TextObj_GetString(UnkTextObj* self) {
    UnkTextData* data = self->m_pData;
    if (data == NULL) {
        u8 out;
        self->m_pData = static_cast<UnkTextData*>(
            RestartTaxiFn_0038e9f8(self, *reinterpret_cast<PackedKey4*>(self->key), &out));
        self->field_04 = out;
        data = self->m_pData;
    }
    return &data->field_20;
}

void TextObj_SetScale(f32 scaleX, f32 scaleY, UnkTextObj* self) {
    UnkTextData* data = self->m_pData;
    if (data == NULL) {
        u8 out;
        self->m_pData = static_cast<UnkTextData*>(
            RestartTaxiFn_0038e9f8(self, *reinterpret_cast<PackedKey4*>(self->key), &out));
        self->field_04 = out;
        data = self->m_pData;
    }
    data->field_2C = scaleX;
    data->field_30 = scaleY;
}

void* TextObj_GetScale(UnkTextObj* self) {
    UnkTextData* data = self->m_pData;
    if (data == NULL) {
        u8 out;
        self->m_pData = static_cast<UnkTextData*>(
            RestartTaxiFn_0038e9f8(self, *reinterpret_cast<PackedKey4*>(self->key), &out));
        self->field_04 = out;
        data = self->m_pData;
    }
    return &data->field_2C;
}

void TextObj_SetOption(UnkTextObj* self, u8 val) {
    UnkTextData* data = self->m_pData;
    if (data == NULL) {
        u8 out;
        self->m_pData = static_cast<UnkTextData*>(
            RestartTaxiFn_0038e9f8(self, *reinterpret_cast<PackedKey4*>(self->key), &out));
        self->field_04 = out;
        data = self->m_pData;
    }
    data->field_28 = val;
}

u8 RestartTaxiFn_0024c138(UnkTextObj* self) {
    if (self->m_pData == NULL) {
        u8 out;
        self->m_pData = (UnkTextData*)RestartTaxiFn_0038e9f8(self, *(PackedKey4*)self->key, &out);
        self->field_04 = out;
    }
    return self->m_pData->field_28;
}

void TextObj_SetStyle(UnkTextObj* self, u8 val) {
    UnkTextData* data = self->m_pData;
    if (data == NULL) {
        u8 out;
        self->m_pData = static_cast<UnkTextData*>(
            RestartTaxiFn_0038e9f8(self, *reinterpret_cast<PackedKey4*>(self->key), &out));
        self->field_04 = out;
        data = self->m_pData;
    }
    data->field_38 = val;
}

u8 RestartTaxiFn_0024c200(UnkTextObj* self) {
    if (self->m_pData == NULL) {
        u8 out;
        self->m_pData = (UnkTextData*)RestartTaxiFn_0038e9f8(self, *(PackedKey4*)self->key, &out);
        self->field_04 = out;
    }
    return self->m_pData->field_38;
}

void TextObj_SetWidth(UnkTextObj* self, s32 val) {
    UnkTextData* data = self->m_pData;
    if (data == NULL) {
        u8 out;
        self->m_pData = static_cast<UnkTextData*>(
            RestartTaxiFn_0038e9f8(self, *reinterpret_cast<PackedKey4*>(self->key), &out));
        self->field_04 = out;
        data = self->m_pData;
    }
    data->field_34 = val;
}

s32 RestartTaxiFn_0024c2c8(UnkTextObj* self) {
    if (self->m_pData == NULL) {
        u8 out;
        self->m_pData = (UnkTextData*)RestartTaxiFn_0038e9f8(self, *(PackedKey4*)self->key, &out);
        self->field_04 = out;
    }
    return self->m_pData->field_34;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024bec0);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024bf20);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024bf90);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024bff0);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c070);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c0d0);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c138);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c198);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c200);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c260);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c2c8);
#endif

#ifdef NON_MATCHING
void TextObj_NoOp(void) {
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c328);
#endif

#ifdef NON_MATCHING
void TextObj_SetIntValue(UnkTextObj* self, s32 val) {
    UnkTextData* data = self->m_pData;
    if (data == NULL) {
        u8 out;
        self->m_pData = static_cast<UnkTextData*>(
            RestartTaxiFn_0038e9f8(self, *reinterpret_cast<PackedKey4*>(self->key), &out));
        self->field_04 = out;
        data = self->m_pData;
    }
    data->field_4C = val;
}

s32 RestartTaxiFn_0024c3a0(UnkTextObj* self) {
    if (self->m_pData == NULL) {
        u8 out;
        self->m_pData = (UnkTextData*)RestartTaxiFn_0038e9f8(self, *(PackedKey4*)self->key, &out);
        self->field_04 = out;
    }
    return self->m_pData->field_4C;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c338);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c3a0);
#endif

#ifdef NON_MATCHING
void RestartTaxi_ResetState(void) __asm__("FUN_0024c400");

void RestartTaxi_ResetState(void) {
    gRestartTaxi_004CD39C = 1;
    gRestartTaxi_004CD39D = 0;
    CGameLogic_pShortCutTaxi = NULL;
    gRestartTaxi_004CD3A0 = 0;
}
#else
void RestartTaxi_ResetState(void) {
    gRestartTaxi_004CD39C = 1;
    gRestartTaxi_004CD39D = 0;
    CGameLogic_pShortCutTaxi = NULL;
    gRestartTaxi_004CD3A0 = 0;
}
#endif

static inline CHud* GetHud(void) {
    if (TheHud == NULL) {
        CHud_Alloc(0);
    }
    return (CHud*)TheHud;
}

static inline CPed* GetPlayerPed(void) {
    return RestartTaxiFn_0024a430();
}

static inline void RemovePlayerFromVehicleOnWB(CPed* ped) {
    if (IsPedInVehicle(ped) != 0) {
        CVehicle* veh = ped->m_pMyVehicle;
        if (veh != NULL) {
            if (veh->m_pDriver == ped) {
                CVehicle_SetDriver(veh, 0);
                if (((veh->m_nFlags >> 4) & 0x1F) != 5) {
                    veh->m_nFlags = (veh->m_nFlags & ~0x1F0ULL) | 0x40ULL;
                }
            } else {
                CVehicle_RemovePassenger(veh, ped);
            }
        }
    }
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CGameLogic_Update(void) {
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    if (gGameState->m_bLoaded != 0) {
        return;
    }
    CGameLogic_UpdateShortCut();
    if (CMenuManager_m_bWantToLoad != 0) {
        return;
    }

    CPlayerInfo* pPlayerInfo = reinterpret_cast<CPlayerInfo*>(&gPlayers[PlayerInFocus]);
    CVectorPad vecRestartPos;
    f32 fRestartFloat;

    switch (pPlayerInfo->m_WBState) {
    case WBSTATE_PLAYING: {
        s32 pedState = pPlayerInfo->m_pPed->m_nPedState;
        if (pedState == 0x3A) {
            RestartTaxiFn_00238038(pPlayerInfo->m_pPed);
            RestartTaxiFn_0024a670(pPlayerInfo);
            pedState = pPlayerInfo->m_pPed->m_nPedState;
        }
        if (pedState == 0x41) {
            RestartTaxiFn_00238038(pPlayerInfo->m_pPed);
            RestartTaxiFn_0024a770(pPlayerInfo);
        }
        break;
    }
    case WBSTATE_WASTED: {
        u32 timeSinceWB = m_snTimeInMilliseconds - pPlayerInfo->m_nWBTime;
        u32 prevTimeSinceWB = m_snPreviousTimeInMilliseconds - pPlayerInfo->m_nWBTime;
        if (timeSinceWB > 0x800 && prevTimeSinceWB <= 0x800) {
            CCamera_SetFadeColour(TheCamera, 200, 200, 200);
            CCamera_Fade(TheCamera, 2.0f, 0);
        }
        if (timeSinceWB >= 0x1000 && prevTimeSinceWB <= 0x1000) {
            if (pPlayerInfo->m_bGetOutOfHospitalFree == 0) {
                s32 money = pPlayerInfo->m_nMoney - 100;
                if (money < 0) {
                    money = 0;
                }
                pPlayerInfo->m_nMoney = money;
                RestartTaxiFn_00255de0();
                CPed_ClearWeapons(pPlayerInfo->m_pPed);
            } else {
                pPlayerInfo->m_bGetOutOfHospitalFree = 0;
            }
            RemovePlayerFromVehicleOnWB(pPlayerInfo->m_pPed);
            RestartTaxiFn_002791d0();
            RestartTaxiFn_003af3d0();
            RestartTaxiFn_0043b520();
            CVectorPad playerPos = CPlayerInfo_GetPos(pPlayerInfo);
            RestartTaxiFn_001984a8(4000.0f, &playerPos, 1);
            if (gRadar == NULL) {
                CRadar_Alloc();
            }
            CVectorPad overridePos = gRadar->m_vecRadarOrigin;
            if (overridePos.x != 0.0f || overridePos.y != 0.0f || overridePos.z != 0.0f) {
                if (gRadar == NULL) {
                    CRadar_Alloc();
                }
                CVectorPad pos2 = gRadar->m_vecRadarOrigin;
                RestartTaxiFn_00370fb0(&pos2, &vecRestartPos, &fRestartFloat);
            } else {
                RestartTaxiFn_00370fb0(&pPlayerInfo->m_pPed->m_matrix.pos, &vecRestartPos, &fRestartFloat);
            }
            gRestartTaxi_004CD3B8 = 0;
            gRestartTaxi_004CD3B9 = 0;
            CGameLogic_PassTime(720);
            GetHud()->m_nUnk2C20 = 0;
            GetHud()->m_nUnk2C24 = 0;
            CCarCtrl_CarDensityMultiplier = 1.0f;
            RestartTaxiFn_0036c4e8(1);
            CGameLogic_RestorePlayerAfterRespawn(pPlayerInfo->m_pPed, vecRestartPos, fRestartFloat);
            RestartTaxiFn_00378dd8(TheCamera);
            if (gpEmpireMgr == NULL) {
                CEmpireMgr_Alloc();
            }
            RestartTaxiFn_002e4428(gpEmpireMgr);
            CGameLogic_LoadSceneAtPos(&pPlayerInfo->m_pPed->m_matrix.pos);
            CGameLogic_AfterDeathArrestSetUpShortCutTaxi();
            gRestartTaxi_006F4C90 = 0.0f;
            RestartTaxiFn_001abae0(TheCamera + 0xBD8);
            RestartTaxiFn_0036d640();
            gRestartTaxi_0048A994 = 10;
            gRestartTaxi_004CD3BA = 10;
        }
        if (timeSinceWB < 0x1200) {
            return;
        }
        pPlayerInfo->m_WBState = WBSTATE_PLAYING;
        if (pPlayerInfo->m_pPed != NULL && pPlayerInfo->m_pPed->m_nUnkCEC != 0) {
            RestartTaxiFn_0022fef0(pPlayerInfo->m_pPed);
        }
        CPad::GetPad(PlayerInFocus)->DisablePlayerControls = 0;
        if (gRestartTaxi_004CD3BB != 0) {
            CCamera_SetFadeColour(TheCamera, 200, 200, 200);
            CCamera_Fade(TheCamera, 3.0f, 1);
            return;
        }
        gRestartTaxi_004CD3BB = 1;
        break;
    }
    case WBSTATE_BUSTED: {
        u32 timeSinceWB = m_snTimeInMilliseconds - pPlayerInfo->m_nWBTime;
        u32 prevTimeSinceWB = m_snPreviousTimeInMilliseconds - pPlayerInfo->m_nWBTime;
        if (timeSinceWB > 0x800 && prevTimeSinceWB <= 0x800) {
            CCamera_SetFadeColour(TheCamera, 0, 0, 0);
            CCamera_Fade(TheCamera, 2.0f, 0);
        }
        if (CTheScripts_IsPlayerOnAMission() == 0 && pPlayerInfo->m_nBustedAudioStatus == 0) {
            u32 r = GetRandomNumber();
            if ((s32)RestartTaxiFn_00443bc8(r, 4) == 0) {
                char name[16];
                pPlayerInfo->m_nBustedAudioStatus = 1;
                if ((u16)pPlayerInfo->m_nCurrentBustedAudio < 10) {
                    FormatString(name, gRestartTaxi_004ADF38, (u16)pPlayerInfo->m_nCurrentBustedAudio);
                } else {
                    FormatString(name, gRestartTaxi_004ADF48, (u16)pPlayerInfo->m_nCurrentBustedAudio);
                }
                u16 nextAudio = (u16)pPlayerInfo->m_nCurrentBustedAudio + 1;
                pPlayerInfo->m_nCurrentBustedAudio = (s16)nextAudio;
                if (nextAudio >= 0x1D) {
                    pPlayerInfo->m_nCurrentBustedAudio = 0x14;
                }
            } else {
                pPlayerInfo->m_nBustedAudioStatus = 2;
            }
        }
        if (timeSinceWB > 4000 && pPlayerInfo->m_nBustedAudioStatus == 1) {
            pPlayerInfo->m_nBustedAudioStatus = 2;
        }
        if (timeSinceWB >= 0x1000 && prevTimeSinceWB <= 0x1000) {
            s32 takeMoney;
            switch (pPlayerInfo->m_pPed->m_nWantedLevel) {
            default:
                takeMoney = 100;
                break;
            case 2:
                takeMoney = 200;
                break;
            case 3:
                takeMoney = 400;
                break;
            case 4:
                takeMoney = 600;
                break;
            case 5:
                takeMoney = 900;
                break;
            case 6:
                takeMoney = 1500;
                break;
            }
            if (pPlayerInfo->m_bGetOutOfJailFree == 0) {
                s32 money = pPlayerInfo->m_nMoney - takeMoney;
                if (money < 0) {
                    money = 0;
                }
                pPlayerInfo->m_nMoney = money;
                RestartTaxiFn_00255de0();
                CPed_ClearWeapons(pPlayerInfo->m_pPed);
            } else {
                pPlayerInfo->m_bGetOutOfJailFree = 0;
            }
            RemovePlayerFromVehicleOnWB(pPlayerInfo->m_pPed);
            RestartTaxiFn_002791d0();
            RestartTaxiFn_003af3d0();
            RestartTaxiFn_0043b520();
            CVectorPad playerPos = CPlayerInfo_GetPos(pPlayerInfo);
            RestartTaxiFn_001984a8(4000.0f, &playerPos, 1);
            RestartTaxiFn_00371370(&pPlayerInfo->m_pPed->m_matrix.pos, &vecRestartPos, &fRestartFloat);
            gRestartTaxi_004CD3B8 = 0;
            gRestartTaxi_004CD3B9 = 0;
            CGameLogic_PassTime(720);
            CGameLogic_RestorePlayerAfterRespawn(pPlayerInfo->m_pPed, vecRestartPos, fRestartFloat);
            CPed_ClearWeapons(pPlayerInfo->m_pPed);
            CGameLogic_AfterDeathArrestSetUpShortCutTaxi();
            RestartTaxiFn_00378dd8(TheCamera);
            if (gpEmpireMgr == NULL) {
                CEmpireMgr_Alloc();
            }
            RestartTaxiFn_002e4428(gpEmpireMgr);
            CGameLogic_LoadSceneAtPos(&pPlayerInfo->m_pPed->m_matrix.pos);
            gRestartTaxi_006F4C90 = 0.0f;
            RestartTaxiFn_001abae0(TheCamera + 0xBD8);
            RestartTaxiFn_0036d640();
            gRestartTaxi_0048A994 = 10;
            gRestartTaxi_004CD3BA = 10;
        }
        if (timeSinceWB < 0x1200) {
            return;
        }
        pPlayerInfo->m_WBState = WBSTATE_PLAYING;
        CPad::GetPad(PlayerInFocus)->DisablePlayerControls = 0;
        if (gRestartTaxi_004CD3BC == 0) {
            gRestartTaxi_004CD3BC = 1;
            return;
        }
        CCamera_SetFadeColour(TheCamera, 0, 0, 0);
        CCamera_Fade(TheCamera, 3.0f, 1);
        break;
    }
    case WBSTATE_FAILED_CRITICAL_MISSION: {
        u32 timeSinceWB = m_snTimeInMilliseconds - pPlayerInfo->m_nWBTime;
        u32 prevTimeSinceWB = m_snPreviousTimeInMilliseconds - pPlayerInfo->m_nWBTime;
        if (timeSinceWB > 0x800 && prevTimeSinceWB <= 0x800) {
            CCamera_SetFadeColour(TheCamera, 0, 0, 0);
            CCamera_Fade(TheCamera, 2.0f, 0);
        }
        if (timeSinceWB >= 0x1000 && prevTimeSinceWB <= 0x1000) {
            RemovePlayerFromVehicleOnWB(pPlayerInfo->m_pPed);
            RestartTaxiFn_002791d0();
            RestartTaxiFn_003af3d0();
            RestartTaxiFn_0043b520();
            CVectorPad playerPos = CPlayerInfo_GetPos(pPlayerInfo);
            RestartTaxiFn_001984a8(4000.0f, &playerPos, 1);
            RestartTaxiFn_00371370(&pPlayerInfo->m_pPed->m_matrix.pos, &vecRestartPos, &fRestartFloat);
            gRestartTaxi_004CD3B8 = 0;
            gRestartTaxi_004CD3B9 = 0;
            CGameLogic_RestorePlayerAfterRespawn(pPlayerInfo->m_pPed, vecRestartPos, fRestartFloat);
            CGameLogic_RemoveShortCutDropOffPointForMission();
            RestartTaxiFn_00378dd8(TheCamera);
            if (gpEmpireMgr == NULL) {
                CEmpireMgr_Alloc();
            }
            RestartTaxiFn_002e4428(gpEmpireMgr);
            CGameLogic_LoadSceneAtPos(&pPlayerInfo->m_pPed->m_matrix.pos);
            gRestartTaxi_006F4C90 = 0.0f;
            RestartTaxiFn_001abae0(TheCamera + 0xBD8);
            RestartTaxiFn_0036d640();
            gRestartTaxi_0048A994 = 10;
            gRestartTaxi_004CD3BA = 10;
        }
        if (timeSinceWB < 0x1200) {
            return;
        }
        pPlayerInfo->m_WBState = WBSTATE_PLAYING;
        CPad::GetPad(PlayerInFocus)->DisablePlayerControls = 0;
        CCamera_SetFadeColour(TheCamera, 0, 0, 0);
        CCamera_Fade(TheCamera, 3.0f, 1);
        break;
    }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c428);
#endif

#ifdef NON_MATCHING
void CGameLogic_LoadSceneAtPos(void* pos) __asm__("FUN_0024cee8");
void CGameLogic_LoadSceneAtPos(void* pos) {
    CTimer_Stop(pos);
    RestartTaxiFn_003cbe10();
    RestartTaxiFn_003cc058(pos);
    CTimer_Update();
    RestartTaxiFn_0010d138(gPlayers[PlayerInFocus].m_pPed + 0x30, 0);
}
#else
void CGameLogic_LoadSceneAtPos(void* pos) {
    CTimer_Stop(pos);
    RestartTaxiFn_003cbe10();
    RestartTaxiFn_003cc058(pos);
    CTimer_Update();
    RestartTaxiFn_0010d138(gPlayers[PlayerInFocus].m_pPed + 0x30, 0);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CGameLogic_RestorePlayerAfterRespawn(CPed* pPlayerPed, CVectorPad pos, f32 angle) {
    CGameLogic_ClearShortCut();
    pPlayerPed->m_nDrunkenness = 0;
    pPlayerPed->m_nFlags |= 0x80000ULL;
    pPlayerPed->m_nPedFlags2 &= ~0x3000ULL;
    pPlayerPed->m_nPhysicalFlags &= ~0x4000000000000000ULL;
    pPlayerPed->m_nPlayerFlagsCC8 &= ~0x10000000000ULL;
    pPlayerPed->m_fArmour = 0.0f;
    pPlayerPed->m_nDeathTime = 0;
    pPlayerPed->m_fHealth = 100.0f;
    RestartTaxiFn_001ad600(TheCamera + 0xBD8);
    pPlayerPed->m_nFadeDrunkenness = 0;
    RestartTaxiFn_00238038(pPlayerPed);
    pPlayerPed->m_fBreath = pPlayerPed->m_fMaxBreath;
    if (pPlayerPed->m_pFire != NULL) {
        CFire_Extinguish(pPlayerPed->m_pFire);
    }
    if (pPlayerPed->m_objective == 0x11 || pPlayerPed->m_objective == 0x12) {
        QuitEnteringCar(pPlayerPed);
    }
    SetInVehicle(pPlayerPed, 0);
    if (pPlayerPed->m_nPedState == 0x37) {
        SetPedState(pPlayerPed, 1);
    }
    CPed_SetMyVehicle(pPlayerPed, 0);
    CPed_SetVehicleAnim(pPlayerPed, 0);
    RestartTaxiFn_003aa730(pPlayerPed->GetWanted());
    CPed_RestartNonPartialAnims(pPlayerPed);
    CPlayerInfo* pPlayerInfo = reinterpret_cast<CPlayerInfo*>(CPlayerPed_GetPlayerInfoForThisPlayerPed(pPlayerPed));
    pPlayerInfo->MakePlayerSafe(false);
    pPlayerPed->m_fHealth = (f32)pPlayerInfo->m_nMaxHealth;
    pPlayerPed->m_nFlags &= ~0x100000000ULL;
    RestartTaxiFn_0023a320(pPlayerPed, 0);
    RestartTaxiFn_0022ff20(pPlayerPed);
    RestartTaxiFn_0043b520();
    CVectorPad offset;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 1.0f;
    CVectorPad dest;
    dest.x = pos.x + offset.x;
    dest.y = pos.y + offset.y;
    dest.z = pos.z + offset.z;
    pPlayerPed->Teleport(dest);
    RestartTaxiFn_00356288(0.0f, 0.0f, 0.0f, pPlayerPed);
    f32 rad = angle * 0.017453294f;
    pPlayerPed->m_fRotationCur = rad;
    pPlayerPed->m_fRotationDest = rad;
    CPlaceable_SetHeading(pPlayerPed, rad);
    CTheScripts_ClearSpaceForMissionEntity(&pos, pPlayerPed, 0);
    RestartTaxiFn_001984a8(4000.0f, &pos, 1);
    CPed_RestoreHeadingRate(pPlayerPed);
    CGame_currArea = 0;
    RestartTaxiFn_003cc0d0(0);
    RestartTaxiFn_0037c2c8(TheCamera);
    CCamera_Restore(TheCamera);
    RestartTaxiFn_0036d640();
    RestartTaxiFn_0025d778();
    RestartTaxiFn_0028b0c0();
    CWorld_Remove(pPlayerPed, 2);
    CWorld_Add(pPlayerPed);
    RestartTaxiFn_00214900(gPlayers[PlayerInFocus].m_pPed, gRestartTaxi_00487400);
    RestartTaxiFn_003cbe68(&pos);
    RestartTaxiFn_00214a08(gPlayers[PlayerInFocus].m_pPed);
    CTimer_Update();
    RestartTaxiFn_0031db00(GetHud());
    RestartTaxiFn_0031c170(GetHud(), 0);
    RestartTaxiFn_0023afb0(gRestartTaxi_0050AA08);
    CHud* hud = GetHud();
    RestartTaxiFn_0031f3c0(hud, RestartTaxiFn_0031f3b8(GetHud()));
    GetHud()->m_nVehicleState = 3;
    RestartTaxiFn_00174848(pPlayerPed);
    RestartTaxiFn_00188a20(MusicManager);
    RestartTaxiFn_003cc0a8(&pos);
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024cf50);
#endif

#ifdef NON_MATCHING
void RestorePlayerStuffDuringResurrection(CPed* pPlayerPed, const CVector& pos, f32 angle) {
    if (pPlayerPed->m_pMyVehicle != NULL) {
        RestartTaxiFn_0036d548(pPlayerPed->m_pMyVehicle);
    }
    RestartTaxiFn_0036d548(pPlayerPed);
    pPlayerPed->m_fArmour = 0.0f;
    pPlayerPed->m_nDeathTime = 0;
    pPlayerPed->m_fHealth = 100.0f;
    pPlayerPed->m_nFlags |= 0x80000ULL;
    pPlayerPed->m_nPedFlags2 &= ~0x3000ULL;
    RestartTaxiFn_00238038(pPlayerPed);
    pPlayerPed->m_fBreath = pPlayerPed->m_fMaxBreath;
    if (pPlayerPed->m_pFire != NULL) {
        CFire_Extinguish(pPlayerPed->m_pFire);
        pPlayerPed->m_pFire = NULL;
    }
    if (pPlayerPed->m_objective == 0x11 || pPlayerPed->m_objective == 0x12) {
        QuitEnteringCar(pPlayerPed);
    }
    SetInVehicle(pPlayerPed, 0);
    s32 state = pPlayerPed->m_nPedState;
    if (state == CPed::PED_DRIVING || state == CPed::PED_DIE || state == CPed::PED_DEAD) {
        SetPedState(pPlayerPed, 1);
    }
    CPed_SetMyVehicle(pPlayerPed, 0);
    CPed_SetVehicleAnim(pPlayerPed, 0);
    RestartTaxiFn_003aa730(&pPlayerPed->m_nUnk900);
    CPed_RestartNonPartialAnims(pPlayerPed);
    pPlayerPed->m_nFlags &= ~0x200000ULL;
    CPlayerInfo_MakePlayerSafe(CPlayerPed_GetPlayerInfoForThisPlayerPed(pPlayerPed), 0);
    CPed_ClearWeapons(pPlayerPed);
    pPlayerPed->m_nFlags &= ~0x100000000ULL;
    RestartTaxiFn_0023a320(pPlayerPed, 0);
    RestartTaxiFn_0022ff20(pPlayerPed);
    CVectorPad offset;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 1.0f;
    CVectorPad dest;
    dest.x = pos.x + offset.x;
    dest.y = pos.y + offset.y;
    dest.z = pos.z + offset.z;
    pPlayerPed->Teleport(dest);
    RestartTaxiFn_00356288(0.0f, 0.0f, 0.0f, pPlayerPed);
    f32 rad = angle * 0.017453294f;
    pPlayerPed->m_fRotationCur = rad;
    pPlayerPed->m_fRotationDest = rad;
    CPlaceable_SetHeading(pPlayerPed, rad);
    CPed_RestoreHeadingRate(pPlayerPed);
    CWorld_Remove(pPlayerPed, 2);
    CWorld_Add(pPlayerPed);
    if (TheHud == NULL) {
        CHud_Alloc(0);
    }
    RestartTaxiFn_0031db00(TheHud);
    RestartTaxiFn_003af3d0();
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024d350);
#endif

#ifdef NON_MATCHING
void CGameLogic_PassTime(s32 time) {
    s32 minutes = ms_nGameClockMinutes + time;
    s32 hours = ms_nGameClockHours;
    for (; minutes >= 60; minutes -= 60) {
        hours++;
    }
    if (hours > 23) {
        s32 days = CStats_DaysPassed;
        for (; hours >= 24; hours -= 24) {
            days++;
        }
        CStats_DaysPassed = days;
    }
    RestartTaxiFn_00228750((u8)hours, (u8)minutes);
    RestartTaxiFn_001e2348(time * 1000);
}

void CGameLogic_SetUpShortCut(CVector4 startPos, f32 startAngle, CVector4 endPos, f32 endAngle) {
    CGameLogic_ClearShortCut();
    gRestartTaxi_004CD39D = SHORTCUT_INIT;
    gRestartTaxi_0050C010 = startPos;
    gRestartTaxi_004CD3A4 = startAngle;
    gRestartTaxi_0050C020 = endPos;
    gRestartTaxi_004CD3A8 = endAngle;
    CStreaming_RequestModel(0xB7, 8, gRestartTaxi_004ADF90);
    CStreaming_LoadAllRequestedModels(0);
}

void CGameLogic_ClearShortCut(void) {
    if (CGameLogic_pShortCutTaxi != NULL) {
        if (CGameLogic_pShortCutTaxi->m_nVehicleCreatedBy == 2) {
            CGameLogic_pShortCutTaxi->m_nVehicleCreatedBy = 1;
            CCarCtrl_NumMissionCars--;
            CCarCtrl_NumRandomCars++;
        }
        CRadar* radar = gRadar;
        if (radar == NULL) {
            CRadar_Alloc();
            radar = gRadar;
        }
        CRadar_ClearBlipForEntity(radar, 1, CPool_GetIndex(ms_pVehiclePool, CGameLogic_pShortCutTaxi));
        CGameLogic_pShortCutTaxi = NULL;
    }
    gRestartTaxi_004CD39D = SHORTCUT_NONE;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024d5b8);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024d658);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024d728);
#endif

#ifdef NON_MATCHING
void CGameLogic_UpdateShortCut(void) {
    switch (gRestartTaxi_004CD39D) {
    case SHORTCUT_INIT: {
        if (CStreaming_HasModelLoaded(0xb7) == 0) {
            CStreaming_RequestModel(0xb7, 8, gRestartTaxi_004ADF90);
            CStreaming_LoadAllRequestedModels(0);
            return;
        }
        CVehicle* taxi = CAutomobile_Construct(CVehicle_NewFromPool(0x820), 0xb7, 1, 1);
        CGameLogic_pShortCutTaxi = taxi;
        if (taxi != NULL) {
            taxi->SetPosn(gRestartTaxi_0050C010.x, gRestartTaxi_0050C010.y, gRestartTaxi_0050C010.z);
            taxi->SetHeading(gRestartTaxi_004CD3A4 * 0.017453294f);
            RestartTaxiFn_00151a88(taxi);
            taxi->m_nFlags = (taxi->m_nFlags & ~0x1f0ULL) | 0x30ULL;
            taxi->AutoPilot.m_nCarMission = 0xb;
            taxi->AutoPilot.m_nCruiseSpeed = 0;
            CCarCtrl_NumMissionCars++;
            CCarCtrl_NumRandomCars--;
            CTheScripts_ClearSpaceForMissionEntity(&gRestartTaxi_0050C010, taxi, 0);
            CWorld_Add(taxi);
            RestartTaxiFn_003e90e8(taxi);
            taxi->m_nVehicleCreatedBy = 2;
            if (gRadar == NULL) {
                CRadar_Alloc();
            }
            s32 handle = CPool_GetIndex(ms_pVehiclePool, taxi);
            gRadar->SetEntityBlip(1, handle, 2, 1);
            gRestartTaxi_004CD39D = SHORTCUT_IDLE;
        }
        break;
    }
    case SHORTCUT_IDLE: {
        CPed* ped = GetPlayerPed();
        if ((ped->m_objective == 0x12 || GetPlayerPed()->m_objective == 0x11) &&
            GetPlayerPed()->m_carInObjective == CGameLogic_pShortCutTaxi) {
            CPed* p = GetPlayerPed();
            p->m_nPedFlags |= 0x1000000000000ULL;
            SetPedObjective(GetPlayerPed(), 0x11, CGameLogic_pShortCutTaxi);
            if (GetPlayerPed()->m_nPedState == 0x3d) {
                CPed* p2 = GetPlayerPed();
                if (p2->m_carInObjective == CGameLogic_pShortCutTaxi && CGameLogic_pShortCutTaxi->m_pDriver != NULL) {
                    gRestartTaxi_004CD39D = SHORTCUT_GETTING_IN;
                    CPad* pad = CPad::GetPad(0);
                    pad->DisablePlayerControls |= 0x100;
                    CPed* p3 = GetPlayerPed();
                    p3->m_nPedFlags3 |= 0x1000000000000ULL;
                }
            }
        }
        CGameLogic_AbandonShortCutIfTaxiHasBeenMessedWith();
        CGameLogic_AbandonShortCutIfPlayerMilesAway();
        break;
    }
    case SHORTCUT_GETTING_IN: {
        CPed* player = GetPlayerPed();
        if (CGameLogic_pShortCutTaxi->GetPassenger(0) == player ||
            CGameLogic_pShortCutTaxi->GetPassenger(1) == GetPlayerPed() ||
            CGameLogic_pShortCutTaxi->GetPassenger(2) == GetPlayerPed()) {
            if (CGameLogic_pShortCutTaxi->m_pDriver != NULL) {
                if (GetPlayerPed() == NULL ||
                    CGameLogic_pShortCutTaxi->m_fMaxHealth <= CGameLogic_pShortCutTaxi->m_fHealth) {
                    CGameLogic_pShortCutTaxi->AutoPilot.m_nTempAction = 8;
                    CGameLogic_pShortCutTaxi->AutoPilot.m_nTimeTempAction = m_snTimeInMilliseconds + 0x9c4;
                    CCamera_SetFadeColour(TheCamera, 0, 0, 0);
                    CCamera_Fade(TheCamera, 2.5f, 0);
                    gRestartTaxi_004CD3AC = m_snTimeInMilliseconds + 3000;
                    gRestartTaxi_004CD39D = SHORTCUT_TRANSITION;
                    if (gTextObject == NULL) {
                        gTextObject = CText_Construct(AllocMemory(5000));
                    }
                    void* txt = Text_Get(gTextObject, gRestartTaxi_004ADFA0);
                    CMessages_AddBigMessage(txt, 0x1194, 6);
                    if (gRadar == NULL) {
                        CRadar_Alloc();
                    }
                    s32 handle = CPool_GetIndex(ms_pVehiclePool, CGameLogic_pShortCutTaxi);
                    CRadar_ClearBlipForEntity(gRadar, 1, handle);
                    return;
                }
                SetPedObjective(GetPlayerPed(), 0x10, CGameLogic_pShortCutTaxi);
            }
        }
        CGameLogic_AbandonShortCutIfTaxiHasBeenMessedWith();
        break;
    }
    case SHORTCUT_TRANSITION: {
        if (m_snTimeInMilliseconds <= gRestartTaxi_004CD3AC) {
            return;
        }
        CTimer_Suspend();
        RestartTaxiFn_0010d368(&gRestartTaxi_0050C020);
        RestartTaxiFn_003cbe68(&gRestartTaxi_0050C020);
        RestartTaxiFn_003cbe90(&gRestartTaxi_0050C020);
        CTheScripts_ClearSpaceForMissionEntity(&gRestartTaxi_0050C020, CGameLogic_pShortCutTaxi, 0);
        CVectorPad pos;
        pos.x = gRestartTaxi_0050C020.x;
        pos.y = gRestartTaxi_0050C020.y;
        pos.z = gRestartTaxi_0050C020.z;
        pos.pad = gRestartTaxi_0050C020.pad;
        CGameLogic_pShortCutTaxi->Teleport(pos);
        CGameLogic_pShortCutTaxi->SetHeading(gRestartTaxi_004CD3A8 * 0.017453294f);
        RestartTaxiFn_00151a88(CGameLogic_pShortCutTaxi);
        const CVectorPad& forward = CGameLogic_pShortCutTaxi->GetForward();
        CVectorPad vel;
        vel.x = forward.x * 0.4f;
        vel.y = forward.y * 0.4f;
        vel.z = forward.z * 0.4f;
        CGameLogic_pShortCutTaxi->SetFrictionMoveSpeed(vel);
        gRestartTaxi_004CD3AC = m_snTimeInMilliseconds + 500;
        RestartTaxiFn_003af4a0();
        RestartTaxiFn_0031ca18(GetHud(), 2, 2);
        CCamera_SetFadeColour(TheCamera, 0, 0, 0);
        CCamera_Fade(TheCamera, 1.5f, 1);
        gRestartTaxi_004CD39D = SHORTCUT_ARRIVING;
        CTimer_Resume();
        break;
    }
    case SHORTCUT_ARRIVING: {
        if (gRestartTaxi_004CD3AC < m_snTimeInMilliseconds) {
            CPlayerInfo* pPlayerInfo = reinterpret_cast<CPlayerInfo*>(&gPlayers[PlayerInFocus]);
            s32 money = pPlayerInfo->m_nMoney - 9;
            if (money < 0) {
                money = 0;
            }
            pPlayerInfo->m_nMoney = money;
            SetPedObjective(GetPlayerPed(), 0x10, CGameLogic_pShortCutTaxi);
            RestartTaxiFn_00219688(GetPlayerPed(), CGameLogic_pShortCutTaxi);
            gRestartTaxi_004CD39D = SHORTCUT_GETTING_OUT;
            CPed* p = GetPlayerPed();
            p->m_nPedFlags &= ~0x1000000000000ULL;
            CPed* p2 = GetPlayerPed();
            p2->m_nPedFlags3 &= ~0x1000000000000ULL;
        }
        break;
    }
    case SHORTCUT_GETTING_OUT: {
        if (CGameLogic_pShortCutTaxi->GetPassenger(0) != GetPlayerPed() &&
            CGameLogic_pShortCutTaxi->GetPassenger(1) != GetPlayerPed() &&
            CGameLogic_pShortCutTaxi->GetPassenger(2) != GetPlayerPed()) {
            CPad* pad = CPad::GetPad(0);
            pad->DisablePlayerControls &= ~0x100;
            CGameLogic_pShortCutTaxi->AutoPilot.m_nCarMission = 1;
            CGameLogic_pShortCutTaxi->AutoPilot.m_nCruiseSpeed = 0x12;
            CCarCtrl_JoinCarWithRoadSystem(CGameLogic_pShortCutTaxi);
            if (CGameLogic_pShortCutTaxi->m_nVehicleCreatedBy == 2) {
                CGameLogic_pShortCutTaxi->m_nVehicleCreatedBy = 1;
                CCarCtrl_NumMissionCars--;
                CCarCtrl_NumRandomCars++;
            }
            CGameLogic_pShortCutTaxi = NULL;
            gRestartTaxi_004CD39D = SHORTCUT_NONE;
        }
        break;
    }
    default:
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024d7d8);
#endif

#ifdef NON_MATCHING
void CGameLogic_AbandonShortCutIfTaxiHasBeenMessedWith(void) {
    CVehicle* taxi = CGameLogic_pShortCutTaxi;
    if (taxi == NULL) {
        return;
    }
    CPed* driver = static_cast<CPed*>(taxi->m_pDriver);
    if (driver == NULL ||
        driver->m_nPedState == 0x3A ||
        driver->m_nPedState == 0x39 ||
        driver->m_nPedState == 0x3C ||
        driver->m_nPedState == 0x20 ||
        driver->m_objective == 0x26 ||
        taxi->m_fHealth < taxi->m_fMaxHealth ||
        (taxi->m_nFlags & 0x200000) != 0) {
        if (GetPlayerPed() != NULL) {
            CPlayerInfo* pPlayerInfo = reinterpret_cast<CPlayerInfo*>(&gPlayers[PlayerInFocus]);
            RestartTaxiFn_0024a8c0(pPlayerInfo->m_pPed, CGameLogic_pShortCutTaxi);
        }
        if (CGameLogic_pShortCutTaxi->m_pDriver != NULL) {
            CGameLogic_pShortCutTaxi->AutoPilot.m_nCarMission = 1;
            CGameLogic_pShortCutTaxi->AutoPilot.m_nCruiseSpeed = 0x12;
            CCarCtrl_JoinCarWithRoadSystem(CGameLogic_pShortCutTaxi);
        }
        CGameLogic_ClearShortCut();
        CPad* pad = CPad::GetPad(0);
        pad->DisablePlayerControls &= 0xFEFF;
        CPed* ped = GetPlayerPed();
        ped->m_nPedFlags3 &= ~1ULL;
    }
}

void CGameLogic_AbandonShortCutIfPlayerMilesAway(void) {
    CVehicle* taxi = CGameLogic_pShortCutTaxi;
    if (taxi == NULL) {
        return;
    }
    CVectorPad playerPos;
    FindPlayerCoors(&playerPos);
    const CVectorPad& taxiPos = taxi->GetPosition();
    CVectorPad diff;
    diff.x = taxiPos.x - playerPos.x;
    diff.y = taxiPos.y - playerPos.y;
    diff.z = taxiPos.z - playerPos.z;
    if (sqrtf_ee(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z) > 200.0f) {
        if (CGameLogic_pShortCutTaxi->m_pDriver != NULL) {
            CGameLogic_pShortCutTaxi->AutoPilot.m_nCarMission = 1;
            CGameLogic_pShortCutTaxi->AutoPilot.m_nCruiseSpeed = 0x12;
            CCarCtrl_JoinCarWithRoadSystem(CGameLogic_pShortCutTaxi);
        }
        CGameLogic_ClearShortCut();
    }
}

void CGameLogic_AddShortCutPointAfterDeath(CVector4 pos, f32 angle) {
    if (gRestartTaxi_004CD3A0 < 16) {
        gRestartTaxi_0050C030[gRestartTaxi_004CD3A0] = pos;
        gRestartTaxi_0072F860[gRestartTaxi_004CD3A0] = angle;
        gRestartTaxi_004CD3A0++;
    }
}

void CGameLogic_AddShortCutDropOffPointForMission(CVector4 pos, f32 angle) {
    gRestartTaxi_0050C130 = pos;
    gRestartTaxi_004CD3B0 = angle;
    gRestartTaxi_004CD3B4 = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024df60);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024e090);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024e168);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024e1d0);
#endif

#ifdef NON_MATCHING
void CGameLogic_RemoveShortCutDropOffPointForMission(void) __asm__("FUN_0024e210");
void CGameLogic_RemoveShortCutDropOffPointForMission(void) {
    gRestartTaxi_004CD3B4 = 0;
}
#else
void CGameLogic_RemoveShortCutDropOffPointForMission(void) {
    gRestartTaxi_004CD3B4 = 0;
}
#endif

__asm__(".balign 8\n");

#ifdef NON_MATCHING
void CGameLogic_AfterDeathArrestSetUpShortCutTaxi(void) {
    if (gRestartTaxi_004CD3B4 == 0) {
        return;
    }
    s32 closest = -1;
    f32 minDist = 99999.9f;
    for (s32 i = 0; i < gRestartTaxi_004CD3A0; i++) {
        CVectorPad diff;
        CVectorPad playerPos;
        FindPlayerCoors(&playerPos);
        diff.x = gRestartTaxi_0050C030[i].x - playerPos.x;
        diff.y = gRestartTaxi_0050C030[i].y - playerPos.y;
        diff.z = gRestartTaxi_0050C030[i].z - playerPos.z;
        f32 dist = sqrtf_ee(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (dist < minDist) {
            minDist = dist;
            closest = i;
        }
    }
    if (minDist < 100.0f) {
        CGameLogic_SetUpShortCut(gRestartTaxi_0050C030[closest], gRestartTaxi_0072F860[closest], gRestartTaxi_0050C130, gRestartTaxi_004CD3B0);
    }
    gRestartTaxi_004CD3B4 = 0;
}

void RestartTaxiFn_0024e3c0(s32 a, s32 b) {
    if (b == 0xFFFF && a != 0) {
        s32 i = 15;
        while (--i != -1) {
            __asm__("nop; nop; nop; nop");
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024e220);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024e3c0);
#endif

#ifdef NON_MATCHING
void CGameLogic_ResetShortCutDropOff(void) __asm__("FUN_0024e400");
void CGameLogic_ResetShortCutDropOff(void) {
    RestartTaxiFn_0024e3c0(1, 0xFFFF);
}
#else
void CGameLogic_ResetShortCutDropOff(void) {
    RestartTaxiFn_0024e3c0(1, 0xFFFF);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void RestartTaxiFn_0024e420(const CQuaternion* src, CMatrix* dst) {
    CQuaternion q;
    RestartTaxiFn_00473238(src->x, src->y, src->z, src->w, &q);
    RestartTaxiFn_00404d70(&q, dst);
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024e420);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CQuaternion* RtQuatRotate(f32 angle, CQuaternion* quat, const CVector* axis, s32 combineOp) {
    f32 halfAngle = angle * 0.008726647f;
    f32 c = GameCos(halfAngle);
    f32 s = GameSin(halfAngle);

    CQuaternion rot;
    rot.x = axis->x * s;
    rot.y = axis->y * s;
    rot.z = axis->z * s;
    rot.w = c;

    if (combineOp == 0) {
        *quat = rot;
    } else {
        CQuaternion cur = *quat;
        f32 lx, ly, lz, lw;
        f32 rx, ry, rz, rw;
        if (combineOp == 1) {
            lx = cur.x; ly = cur.y; lz = cur.z; lw = cur.w;
            rx = rot.x; ry = rot.y; rz = rot.z; rw = rot.w;
        } else {
            lx = rot.x; ly = rot.y; lz = rot.z; lw = rot.w;
            rx = cur.x; ry = cur.y; rz = cur.z; rw = cur.w;
        }
        quat->x = (ly * rz - lz * ry) + rx * lw + lx * rw;
        quat->y = (lz * rx - lx * rz) + ry * lw + ly * rw;
        quat->z = (lx * ry - ly * rx) + rz * lw + lz * rw;
        quat->w = lw * rw - (lx * rx + ly * ry + lz * rz);
    }
    return quat;
}

CQuaternion* RestartTaxiFn_0024e468(f32 angle, CQuaternion* quat, const CVector* axis, s32 combineOp) {
    return RtQuatRotate(angle, quat, axis, combineOp);
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024e468);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
struct AnimUserDataObj {
    u8 pad00[0x18];
    u32 userData;
};

struct AnimHeader {
    u32 flags;
};

u32 AnimObj_GetUserData(const AnimUserDataObj* obj) __asm__("FUN_0024e650");
u32 AnimObj_GetUserData(const AnimUserDataObj* obj) {
    return obj->userData;
}

AnimUserDataObj* AnimObj_SetUserData(AnimUserDataObj* obj, u32 value) __asm__("FUN_0024e658");
AnimUserDataObj* AnimObj_SetUserData(AnimUserDataObj* obj, u32 value) {
    obj->userData = value;
    return obj;
}

u32 AnimHeader_GetFlags(const AnimHeader* header) __asm__("FUN_0024e668");
u32 AnimHeader_GetFlags(const AnimHeader* header) {
    return header->flags;
}
#else
u32 AnimObj_GetUserData(u8* self) {
    return *(u32*)(self + 0x18);
}

u8* AnimObj_SetUserData(u8* self, u32 val) {
    *(u32*)(self + 0x18) = val;
    return self;
}

u32 AnimHeader_GetFlags(u32* self) {
    return *self;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
struct UnkSkelNodeInfo {
    u8 nodeId;      // 0x00
    u8 nodeIndex;   // 0x01
    u8 nodeFlags;   // 0x02
    u8 unk03;       // 0x03
    u32 unk04;      // 0x04
};

struct UnkSkelTransform {
    u32 unk00;
    u32 unk04;
    u32 unk08;
    f32 qW;
    f32 posX;
    f32 posY;
    f32 posZ;
    u32 unk1C;
    u32 unk20;
};

struct UnkSkelData {
    u32 flags;                  // 0x00
    s32 count;                  // 0x04
    u8 pad08[0x20];             // 0x08..0x27
    void* matrices;             // 0x28
    u32 pad2C;                  // 0x2C
    UnkSkelNodeInfo* nodeInfo;  // 0x30
    u32 unk34;                  // 0x34
    u8 pad38[0x08];             // 0x38..0x3F
    UnkSkelTransform transforms[1]; // 0x40
};

UnkSkelData* RpHAnimHierarchyCreate(s32 count, u32* arr2, u32* arr1, u32 flags) {
    UnkSkelData* skel = static_cast<UnkSkelData*>(OperatorNewArray(count * 0x24 + 0x38));
    ZeroMemory(skel, 0, 0x38);
    skel->flags = flags;
    skel->count = count;
    skel->unk34 = 0;
    if ((flags & 2) == 0) {
        skel->matrices = OperatorNewArray(count << 6);
    } else {
        skel->matrices = NULL;
    }
    skel->nodeInfo = static_cast<UnkSkelNodeInfo*>(OperatorNewArray(count << 3));

    UnkSkelTransform* xform = skel->transforms;
    for (s32 i = 0; i < count; i++) {
        skel->nodeInfo[i].unk04 = 0;
        if (arr1 != NULL) {
            skel->nodeInfo[i].nodeId = (u8)arr1[i];
        }
        skel->nodeInfo[i].nodeIndex = (u8)i;
        if (arr2 != NULL) {
            skel->nodeInfo[i].nodeFlags = (u8)arr2[i];
        }
        xform->unk00 = 0;
        xform->unk04 = 0;
        xform->unk08 = 0;
        xform->qW = 1.0f;
        xform->posZ = 0.0f;
        xform->posY = 0.0f;
        xform->posX = 0.0f;
        xform++;
    }
    return skel;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024e670);
#endif

#ifdef NON_MATCHING
struct RtAnimAnimation {
    u32 interpInfo;   // 0x00
    s32 numFrames;    // 0x04
    s32 flags;        // 0x08
    f32 duration;     // 0x0C
    void* pFrames;    // 0x10
};

extern "C" RtAnimAnimation* RtAnimAnimationCreate(u32 unused, s32 numFrames, s32 flags, f32 duration) __asm__("FUN_0024e7b8");
RtAnimAnimation* RtAnimAnimationCreate(u32 unused, s32 numFrames, s32 flags, f32 duration) {
    RtAnimAnimation* anim = static_cast<RtAnimAnimation*>(OperatorNewArray(numFrames * 0x24 + sizeof(RtAnimAnimation)));
    anim->numFrames = numFrames;
    anim->flags = flags;
    anim->duration = duration;
    anim->pFrames = anim + 1;
    return anim;
}
#else
void* RtAnimAnimationCreate(u32 a, s32 b, s32 c, f32 d) {
    u8* ptr = (u8*)OperatorNewArray(b * 0x24 + 0x14);
    *(s32*)(ptr + 4) = b;
    *(f32*)(ptr + 0xC) = d;
    *(s32*)(ptr + 8) = c;
    *(void**)(ptr + 0x10) = ptr + 0x14;
    return ptr;
}
#endif

#ifdef NON_MATCHING
extern "C" s32 RpHAnimHierarchyDestroy(UnkSkelData* hierarchy) __asm__("FUN_0024e818");
s32 RpHAnimHierarchyDestroy(UnkSkelData* hierarchy) {
    if (hierarchy->matrices != NULL) {
        OperatorDeleteArray(hierarchy->matrices);
    }
    if (hierarchy->nodeInfo != NULL) {
        OperatorDeleteArray(hierarchy->nodeInfo);
    }
    if (hierarchy != NULL) {
        OperatorDeleteArray(hierarchy);
    }
    return 0;
}
#else
s32 RpHAnimHierarchyDestroy(u8* self) {
    if (*(void**)(self + 0x28) != NULL) {
        OperatorDeleteArray(*(void**)(self + 0x28));
    }
    if (*(void**)(self + 0x30) != NULL) {
        OperatorDeleteArray(*(void**)(self + 0x30));
    }
    if (self != NULL) {
        OperatorDeleteArray(self);
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
extern "C" void* RpHAnimHierarchyGetMatrixArray(UnkSkelData* hierarchy) __asm__("FUN_0024e878");
void* RpHAnimHierarchyGetMatrixArray(UnkSkelData* hierarchy) {
    return hierarchy->matrices;
}
#else
u32 RpHAnimHierarchyGetMatrixArray(u8* self) {
    return *(u32*)(self + 0x28);
}
#endif

#ifdef NON_MATCHING
s32 RpHAnimIDGetIndex(UnkSkelData* hierarchy, u32 id) {
    UnkSkelNodeInfo* node = hierarchy->nodeInfo;
    UnkSkelNodeInfo* end = node + hierarchy->count;
    if (node != end) {
        do {
            if (node->nodeId == id) {
                return node - hierarchy->nodeInfo;
            }
            node++;
        } while (node != end);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024e880);
#endif

#ifdef NON_MATCHING
s32 RpHAnimHierarchyUpdateMatrices(RpHAnimHierarchy* hierarchy) {
    CMatrix* stack[31];
    CMatrix** stackPtr = stack;
    CMatrix parentMat;
    CMatrix tmpMat;
    RwFrame* parentFrame = hierarchy->parentFrame;
    RwFrame* curFrame;

    if (parentFrame != NULL && (curFrame = (RwFrame*)parentFrame->object.parent) != NULL) {
        if (RestartTaxiFn_001b4fa8(curFrame) == 0) {
            parentMat = *RwFrameGetLTM(curFrame);
        } else {
            parentMat = curFrame->modelling;
            curFrame = (RwFrame*)curFrame->object.parent;
            while (curFrame != NULL) {
                tmpMat = parentMat;
                RestartTaxiFn_002c0a40(&parentMat, &tmpMat, &curFrame->modelling);
                curFrame = (RwFrame*)curFrame->object.parent;
            }
        }
    } else {
        parentMat.right.x = 1.0f;
        parentMat.right.y = 0.0f;
        parentMat.right.z = 0.0f;
        parentMat.up.x = 0.0f;
        parentMat.up.y = 1.0f;
        parentMat.up.z = 0.0f;
        parentMat.at.x = 0.0f;
        parentMat.at.y = 0.0f;
        parentMat.at.z = 1.0f;
        parentMat.pos.x = 0.0f;
        parentMat.pos.y = 0.0f;
        parentMat.pos.z = 0.0f;
    }

    s32 numNodes = hierarchy->numNodes;
    RpHAnimNodeInfo* nodeInfo = hierarchy->pNodeInfo;
    CMatrix* mat = hierarchy->pMatrixArray;
    RpHAnimStdKeyFrame* kf = hierarchy->currentAnim;
    CMatrix* parentMatPtr = &parentMat;

    for (s32 i = 0; i < numNodes; i++, kf++, mat++, nodeInfo++) {
        RestartTaxiFn_0024e420(&kf->q, &tmpMat);
        tmpMat.pos.x = kf->t.x;
        tmpMat.pos.y = kf->t.y;
        tmpMat.pos.z = kf->t.z;
        RestartTaxiFn_002c0a40(mat, &tmpMat, parentMatPtr);

        RwFrame* frame = nodeInfo->pFrame;
        if (frame != NULL) {
            frame->modelling = tmpMat;
            frame->ltm = *mat;
            frame->object.privateFlags &= 0xFD;
        }

        switch (nodeInfo->flags & 3) {
            case 0:
                parentMatPtr = mat;
                break;
            case 1:
                --stackPtr;
                parentMatPtr = *stackPtr;
                break;
            case 2:
                *stackPtr++ = parentMatPtr;
                parentMatPtr = mat;
                break;
        }
    }
    return 1;
}

s32 RestartTaxiFn_0024e8d0(void* p) {
    return RpHAnimHierarchyUpdateMatrices((RpHAnimHierarchy*)p);
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024e8d0);
#endif

#ifdef NON_MATCHING
struct UnkObject24EB {
    u8 m_pad00[0x08];
    u32 m_nField08;
    u32 m_nField0C;
    u8 m_pad10[0x1C];
    u32 m_nField2C;
    u8 m_pad30[0x74];
    u32 m_nFieldA4;
};

s32 ReleaseObjectIfNotNull(void* obj) __asm__("FUN_0024eb68");
u32 GetObjectField0C(const UnkObject24EB* obj) __asm__("FUN_0024eb90");
u32 GetObjectFieldA4(const UnkObject24EB* obj) __asm__("FUN_0024eb98");
s32 SetObjectField08(UnkObject24EB* obj, u32 value) __asm__("FUN_0024eba0");
u32 GetObjectField2C(const UnkObject24EB* obj) __asm__("FUN_0024ebb0");
UnkObject24EB* SetObjectField2C(UnkObject24EB* obj, u32 value) __asm__("FUN_0024ebb8");

s32 ReleaseObjectIfNotNull(void* obj) {
    if (obj != NULL) {
        OperatorDeleteArray(obj);
    }
    return 0;
}

u32 GetObjectField0C(const UnkObject24EB* obj) {
    return obj->m_nField0C;
}

u32 GetObjectFieldA4(const UnkObject24EB* obj) {
    return obj->m_nFieldA4;
}

s32 SetObjectField08(UnkObject24EB* obj, u32 value) {
    obj->m_nField08 = value;
    return 1;
}

u32 GetObjectField2C(const UnkObject24EB* obj) {
    return obj->m_nField2C;
}

UnkObject24EB* SetObjectField2C(UnkObject24EB* obj, u32 value) {
    obj->m_nField2C = value;
    return obj;
}
#else
s32 ReleaseObjectIfNotNull(void* ptr) {
    if (ptr != NULL) {
        OperatorDeleteArray(ptr);
    }
    return 0;
}

u32 GetObjectField0C(u8* self) {
    return *(u32*)(self + 0xC);
}

u32 GetObjectFieldA4(u8* self) {
    return *(u32*)(self + 0xA4);
}

s32 SetObjectField08(u8* self, u32 val) {
    *(u32*)(self + 8) = val;
    return 1;
}

u32 GetObjectField2C(u8* self) {
    return *(u32*)(self + 0x2C);
}

u8* SetObjectField2C(u8* self, u32 val) {
    *(u32*)(self + 0x2C) = val;
    return self;
}
#endif

__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CBmx* CBmx_Construct(CBmx* self, s32 modelIndex, u8 createdBy) {
    self->Construct(modelIndex, createdBy);
    self->m_vehType = 8;
    self->m_vtable = &gRestartTaxi_00490438;
    self->m_nBikeAnimType = 0x3E;
    self->m_fUnk6C0 = 0.0f;
    self->m_fUnk6C4 = 0.0f;
    self->m_fUnk6C8 = 0.0f;
    self->m_fUnk6CC = 0.0f;
    self->m_fUnk6D0 = 0.0f;
    self->m_fUnk6D4 = 0.0f;
    self->m_nUnk5E8 = 0;
    self->m_nUnk5E9 = 0;
    self->m_fUnk6E0 = 0.0f;

    RwFrame* frontWheel = static_cast<RwFrame*>(self->m_aBikeNodes[4]);
    CMatrix mat = frontWheel->modelling;
    for (RwFrame* frame = reinterpret_cast<RwFrame*>(frontWheel->object.parent); frame != NULL; ) {
        RestartTaxiFn_002c0988(&mat, &frame->modelling, 2);
        frame = reinterpret_cast<RwFrame*>(frame->object.parent);
        if (frame == frontWheel) {
            frame = NULL;
        }
    }
    CVectorPad frontPos = mat.pos;

    RwFrame* rearWheel = static_cast<RwFrame*>(self->m_aBikeNodes[5]);
    mat = rearWheel->modelling;
    for (RwFrame* frame = reinterpret_cast<RwFrame*>(rearWheel->object.parent); frame != NULL; ) {
        RestartTaxiFn_002c0988(&mat, &frame->modelling, 2);
        frame = reinterpret_cast<RwFrame*>(frame->object.parent);
        if (frame == rearWheel) {
            frame = NULL;
        }
    }
    CVectorPad rearPos = mat.pos;

    f32 wheelBase = frontPos.y - rearPos.y;
    self->m_fPedalOffsetRatio = frontPos.y / wheelBase;
    self->m_fWheelBase = wheelBase;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024ebc8);
#endif

} // extern "C"

#ifdef NON_MATCHING
void CBmx::Destroy(s32 inChrg) {
    m_vtable = &gRestartTaxi_00490438;
    CBike::Destroy(0);
    if ((inChrg & 1) != 0) {
        CVehicle_DeleteFromPool(this);
    }
}

void CBmx::ProcessControl(void) {
    CBike::ProcessControl();
    CPed* driver = (CPed*)m_pDriver;
    if (driver != NULL && driver->m_objective != 0x10) {
        void** vtbl = (void**)m_vtable;
        ((void (*)(CBmx*, CPed*, s32))vtbl[0xE0 / 4])(this, driver, 0);
    }
}
#else
extern "C" {

void RestartTaxiFn_0024ed78(u8* self, u32 flags) {
    *(void**)(self + 0x5C) = &gRestartTaxi_00490438;
    RestartTaxiFn_00335a20(self, 0);
    if ((flags & 1) != 0) {
        CVehicle_DeleteFromPool(self);
    }
}

void RestartTaxiFn_0024edd0(u8* self) {
    RestartTaxiFn_00337208(self);
    u8* driver = *(u8**)(self + 0x384);
    if (driver != NULL && *(s32*)(driver + 0x8A4) != 0x10) {
        void** vtbl = *(void***)(self + 0x5C);
        ((void (*)(u8*, u8*, s32))vtbl[0xE0 / 4])(self, driver, 0);
    }
}

} // extern "C"
#endif

__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CBmx::ProcessControlSwitch(s32* pFlags, s32 bInit) {
    CVehicleModelInfo* mi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    CAutoPilot* ap = &AutoPilot;
    ap->m_nFlags &= ~0x30000ULL;
    m_nUnk6E0 = 0;

    switch (m_nEntityStatus) {
    case 0: {
        *pFlags += 2;
        BikeFlags64() &= ~0x0000000100000000ULL;
        if (m_pDriver != NULL && ((CPed*)m_pDriver)->IsPlayer()) {
            ProcessControlInputs((u8)((CPed*)m_pDriver)->m_nPedType);
            CPad* pad = CPad::GetPad(0);
            CPed* driver = (CPed*)m_pDriver;
            if (m_fLeanInput < 0.0f) {
                tHandlingData* handling = (tHandlingData*)m_pHandlingData;
                m_vecTurnSpeedAvg.y = handling->m_vecCentreOfMass.y + m_fLeanInput * m_pBikeHandling->fLeanBakCOM;
                if ((m_fBrakePedal == 0.0f && !m_bUnk45) || m_nWheelsOnGround == 0) {
                    f32 spd = m_vecFrictionMoveSpeed.Magnitude();
                    if (spd > 0.1f) {
                        spd = 0.1f;
                    }
                    f32 force = -((m_fGasPedal * 0.5f + 0.5f) * m_fLeanInput * m_fTurnMass *
                                  m_pBikeHandling->fLeanBackForce * spd) * ms_fTimeStep;
                    const CVectorPad& up = GetUp();
                    const CVectorPad& fwd = GetForward();
                    const CVectorPad& com = CentreOfMass();
                    CPhysical_ApplyTurnForce(force * up.x, force * up.y, force * up.z,
                                 com.x + fwd.x,
                                 com.y + fwd.y,
                                 com.z + fwd.z,
                                 this);
                }
            } else {
                tHandlingData* handling = (tHandlingData*)m_pHandlingData;
                m_vecTurnSpeedAvg.y = handling->m_vecCentreOfMass.y + m_fLeanInput * m_pBikeHandling->fLeanFwdCOM;
                if (m_fBrakePedal < 0.0f || m_nWheelsOnGround == 0) {
                    f32 spd = m_vecFrictionMoveSpeed.Magnitude();
                    if (spd > 0.1f) {
                        spd = 0.1f;
                    }
                    f32 force = -(m_fLeanInput * m_fTurnMass * m_pBikeHandling->fLeanFwdForce * spd) * ms_fTimeStep;
                    const CVectorPad& up = GetUp();
                    const CVectorPad& fwd = GetForward();
                    const CVectorPad& com = CentreOfMass();
                    CPhysical_ApplyTurnForce(force * up.x, force * up.y, force * up.z,
                                 com.x + fwd.x,
                                 com.y + fwd.y,
                                 com.z + fwd.z,
                                 this);
                }
            }

            CEntity_PruneReferences(this);
            if (m_nEntityStatus == 0) {
                RestartTaxiFn_002cf818(this, pFlags);
            }
            RestartTaxiFn_00345078(this, pFlags);

            if (m_afWheelSuspHeights[0] == 1.0f && m_afWheelSuspHeights[1] == 1.0f &&
                m_afWheelSuspHeights[2] == 1.0f && m_afWheelSuspHeights[3] == 1.0f) {
                f32 vertTurn = DotProduct(m_vecMoveSpeed, GetUp());
                if ((vertTurn < 0.04f && (f32)CPad_GetSteeringLeftRight(pad) < 0.0f) ||
                    (vertTurn > -0.04f && (f32)CPad_GetSteeringLeftRight(pad) > 0.0f)) {
                    f32 steerForce = (f32)CPad_GetSteeringLeftRight(pad) * (ms_fTimeStep * 0.0078125f) * (m_fTurnMass * 0.002f);
                    const CVectorPad& right = GetRight();
                    const CVectorPad& fwd = GetForward();
                    CPhysical_ApplyTurnForce(steerForce * right.x,
                                 steerForce * right.y,
                                 steerForce * right.z,
                                 fwd.x, fwd.y, fwd.z,
                                 this);
                }
            }

            CBmx_ProcessSprint(this);
            CAnimBlendAssociation* sprintPedal = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, 0xCF);
            if (RestartTaxiFn_0023a948(driver, 1) > 1.2f ||
                (RestartTaxiFn_0023ab80(driver, 1) > 1.0f && sprintPedal != NULL && sprintPedal->m_fBlendAmount > 0.5f)) {
                BikeFlags64() |= 0x0000000400000000ULL;
                m_fUnk6C4 = driver->m_fSprintEnergy;
            } else {
                f32 rec = 1.0f - (f32)CPad_GetAccelerate(pad) * 0.0019607844f;
                if (rec < 0.5f) {
                    rec = 0.5f;
                }
                RestartTaxiFn_0023a870(rec * 0.3f, driver, 0);
                if (RestartTaxiFn_0023ab80(driver, 1) > 0.0f) {
                    m_fUnk6C4 = 4.9f;
                    if (m_fGasPedal == 0.0f && m_fBrakePedal == 0.0f) {
                        m_fGasPedal = 1.0f;
                    }
                } else if (driver->m_fBreath < 0.0f) {
                    if (RestartTaxiFn_002861f0(pad) != 0) {
                        m_fUnk6C4 = 4.9f;
                    } else {
                        f32 dec = m_fUnk6C4 - 0.4f;
                        m_fUnk6C4 = (dec > 0.0f) ? dec : 0.0f;
                    }
                } else {
                    m_fUnk6C4 = 0.0f;
                }
            }
        }
        break;
    }

    case 1:
        *pFlags += 2;
        break;

    case 2: {
        RestartTaxiFn_00428c48(this);
        CPhysical_ProcessControl(this);
        RestartTaxiFn_00433918(this, bInit);
        m_nDriveWheelsOnGroundPrev = m_nDriveWheelsOnGround;
        m_nDriveWheelsOnGround = 2;
        m_nWheelsOnGround = 2;
        RestartTaxiFn_001c8e58(ap->m_fMaxTrafficSpeed * 0.02f, m_pHandlingData, &m_nCurrentGear);
        const CVectorPad& fwd = GetForward();
        const CVectorPad& moveSpeed = m_vecFrictionMoveSpeed;
        m_afWheelRotation[0] += RestartTaxiFn_003e6b68(mi->m_wheelScale * 0.5f, 0, (f32*)&fwd.x, (f32*)&moveSpeed.x);
        m_afWheelRotation[1] += RestartTaxiFn_003e6b68(mi->m_wheelScaleRear * 0.5f, 0, (f32*)&fwd.x, (f32*)&moveSpeed.x);
        RestartTaxiFn_003451a8(this);
        RestartTaxiFn_00336ca0(this);
        m_nFlags268 &= ~0x210ULL;
        BikeFlags64() &= ~0x0000001000000000ULL;
        m_fUnk6C4 = 0.0f;
        break;
    }

    case 3: {
        RestartTaxiFn_00428c48(this);
        RestartTaxiFn_004380e0(this);
        RestartTaxiFn_003451a8(this);
        *pFlags += 2;
        BikeFlags64() &= ~0x0000001000000000ULL;
        if (m_nFlags260 & 0x1000000000000000ULL) {
            m_fGasPedal = 0.0f;
            m_fBrakePedal = 1.0f;
            CVehicle_SetHandbrake(this, 1);
        } else {
            BikeFlags64() &= ~0x0000000100000000ULL;
        }
        if (m_fUnk6C4 > 0.0f) {
            f32 decay = (m_fUnk6C4 > 5.0f) ? 0.02f : 0.01f;
            m_fUnk6C4 -= ms_fTimeStep * decay;
            if (m_fUnk6C4 < 0.0f) {
                m_fUnk6C4 = 0.0f;
            }
        }
        break;
    }

    case 4: {
        m_fBrakePedal = 0.0f;
        f32 spdSq = m_vecFrictionMoveSpeed.MagnitudeSqr();
        if (spdSq < 0.01f || (BikeFlags64() & 0x0000000200000000ULL)) {
            CVehicle_SetHandbrake(this, 1);
        } else {
            CVehicle_SetHandbrake(this, 0);
        }
        m_fGasPedal = 0.0f;
        m_nCarHornTimer = 0;
        if (m_pDriver != NULL ||
            (m_nMaxPassengers != 0 && CVehicle_GetPassenger(this, 0) != NULL) ||
            (m_nFlags260 & 0x1000000000000000ULL)) {
            if ((BikeFlags64() & 0x0000000200000000ULL) == 0) {
                *pFlags += 2;
            }
        }
        BikeFlags64() &= ~0x0000001000000000ULL;
        m_fPedLeanAmountLR = 0.0f;
        m_fPedLeanAmountUD = 0.0f;
        m_fUnk6C4 = 0.0f;
        if (m_nFlags260 & 0x1000000000000000ULL) {
            m_fGasPedal = 0.0f;
            m_fBrakePedal = 1.0f;
            CVehicle_SetHandbrake(this, 1);
        }
        break;
    }

    case 5: {
        m_fBrakePedal = 0.05f;
        CVehicle_SetHandbrake(this, 1);
        m_fSteerAngle = 0.0f;
        m_fGasPedal = 0.0f;
        m_nCarHornTimer = 0;
        BikeFlags64() &= ~0x0000000200000000ULL;
        BikeFlags64() &= ~0x0000001000000000ULL;
        m_fUnk6C4 = 0.0f;
        m_fPedLeanAmountLR = 0.0f;
        m_fPedLeanAmountUD = 0.0f;
        break;
    }

    case 0xD: {
        f32 spdSq = m_vecFrictionMoveSpeed.MagnitudeSqr();
        if (spdSq < 0.01f) {
            m_fBrakePedal = 1.0f;
            CVehicle_SetHandbrake(this, 1);
        } else {
            m_fBrakePedal = 0.0f;
            CVehicle_SetHandbrake(this, 0);
        }
        m_fSteerAngle = 0.0f;
        m_fGasPedal = 0.0f;
        m_nCarHornTimer = 0;
        *pFlags += 2;
        m_fUnk6C4 = 0.0f;
        BikeFlags64() &= ~0x0000001000000000ULL;
        break;
    }
    }

    CAnimBlendAssociation* leanAssoc = NULL;
    CAnimBlendAssociation* lookAssoc = NULL;
    if (m_pDriver != NULL) {
        leanAssoc = RpAnimBlendClumpGetAssociation(((CPed*)m_pDriver)->m_pRwObject, 0xC0);
        if (leanAssoc == NULL || leanAssoc->m_fBlendAmount < 0.5f) {
            leanAssoc = RpAnimBlendClumpGetAssociation(((CPed*)m_pDriver)->m_pRwObject, 0xBF);
        }
        lookAssoc = RpAnimBlendClumpGetAssociation(((CPed*)m_pDriver)->m_pRwObject, 0xC9);
        if (lookAssoc == NULL || lookAssoc->m_fBlendAmount < 0.5f) {
            lookAssoc = RpAnimBlendClumpGetAssociation(((CPed*)m_pDriver)->m_pRwObject, 0xCA);
        }
        if (lookAssoc == NULL || lookAssoc->m_fBlendAmount < 0.5f) {
            lookAssoc = RpAnimBlendClumpGetAssociation(((CPed*)m_pDriver)->m_pRwObject, 0xCB);
        }
    }

    if ((leanAssoc != NULL && leanAssoc->m_fBlendAmount > 0.5f) ||
        (lookAssoc != NULL && lookAssoc->m_fBlendAmount > 0.5f)) {
        m_fGasPedal = 0.0f;
        if (!m_bUnk45) {
            if (m_afWheelSuspHeights[0] < 1.0f ||
                m_afWheelSuspHeights[1] < 1.0f ||
                m_afWheelSuspHeights[2] < 1.0f ||
                m_afWheelSuspHeights[3] < 1.0f) {
                m_nUnk6E0 = 1;
            }
        }
    } else if (m_fUnk6C4 > 5.0f) {
        if (m_afWheelSuspHeights[2] < 1.0f || m_afWheelSuspHeights[3] < 1.0f) {
            const CVectorPad& fwd = GetForward();
            f32 fwdSpeed = DotProduct(m_vecFrictionMoveSpeed, fwd);
            f32 boost = 2.4f - (fwdSpeed / ((tHandlingData*)m_pHandlingData)->m_fMaxCruiseVelocity) * 1.5f;
            if (boost > 2.0f) {
                boost = 2.0f;
            } else if (boost < 0.0f) {
                boost = 0.0f;
            }
            f32 force = boost * (m_fMass * 0.3f) * (ms_fTimeStep * 0.008f);
            CPhysical_ApplyMoveForce(force * fwd.x,
                         force * fwd.y,
                         force * fwd.z,
                         this);
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024ee20);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CBmx::ProcessRiderAnims(CPed* driver, s32 unused) {
    (void)unused;
    if ((m_nFlags & 0x40000000000ULL) != 0) {
        if (driver == NULL || !driver->IsPlayer()) {
            return;
        }
    }

    m_nUnk5E9 = 1;
    m_nUnk5E8 = 1;

    CAnimBlendAssociation* sprintAssoc = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, 0xCD);
    if (sprintAssoc != NULL) {
        f32 blend = sprintAssoc->m_fBlendAmount;
        f32 angle = (1.0f - blend) * m_fUnk6CC + blend * 1.5707964f;
        m_fUnk6CC = angle;
        m_fUnk6D4 = -angle;
        m_fUnk6D0 = -angle;
        return;
    }

    if (driver->IsPlayer()) {
        SetMoveState(driver, 0);
    }

    const CVectorPad& fwd = GetForward();
    f32 fwdSpeed = DotProduct(m_vecFrictionMoveSpeed, fwd);

    CAnimBlendAssociation* pedalAssoc = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, 0xCE);
    CAnimBlendAssociation* sprintPedalAssoc = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, 0xCF);
    CAnimBlendAssociation* leanL = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, 0xBD);
    CAnimBlendAssociation* leanR = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, 0xBE);
    CAnimBlendAssociation* leanF = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, 0xC0);
    CAnimBlendAssociation* lookAssoc = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, 0xC9);
    if (lookAssoc == NULL) {
        lookAssoc = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, 0xCA);
        if (lookAssoc == NULL) {
            lookAssoc = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, 0xCB);
        }
    }

    f32 maxLean = (m_fUnk6C4 > 5.0f) ? 0.7f : 0.4f;
    f32 absLeanLR = __builtin_fabsf(m_fLeanLRAngle);

    if (absLeanLR < maxLean && m_fLeanInput < maxLean && fwdSpeed > 0.01f && lookAssoc == NULL) {
        bool bCreatedAnim = false;
        f32 animSpeed = fwdSpeed * 3.0f;

        if (m_fUnk6C4 > 5.0f && animSpeed < 2.5f) {
            if (sprintPedalAssoc == NULL ||
                (sprintPedalAssoc->m_fBlendAmount < 1.0f && sprintPedalAssoc->m_fBlendDelta <= 0.0f)) {
                if (gAnimManager == NULL) {
                    CAnimManager_Alloc();
                }
                sprintPedalAssoc = CAnimManager_BlendAnimation(gAnimManager, driver->m_pRwObject, m_nBikeAnimType, 0xCF, 4.0f);
                bCreatedAnim = true;
            }
            sprintPedalAssoc->m_nFlags |= 1U;
            if (pedalAssoc != NULL) {
                pedalAssoc->m_fSpeed = animSpeed;
                pedalAssoc->m_nFlags |= 1U;
            } else {
                pedalAssoc = sprintPedalAssoc;
                sprintPedalAssoc->m_fSpeed = animSpeed * 0.5f;
            }
        } else if (m_fGasPedal != 0.0f || m_fUnk6C4 > 0.0f || m_nEntityStatus == 2) {
            if (pedalAssoc == NULL ||
                (pedalAssoc->m_fBlendAmount < 1.0f && pedalAssoc->m_fBlendDelta <= 0.0f)) {
                if (gAnimManager == NULL) {
                    CAnimManager_Alloc();
                }
                pedalAssoc = CAnimManager_BlendAnimation(gAnimManager, driver->m_pRwObject, m_nBikeAnimType, 0xCE, 4.0f);
                bCreatedAnim = true;
            }
            pedalAssoc->m_fSpeed = animSpeed;
            pedalAssoc->m_nFlags |= 1U;
        } else {
            if (pedalAssoc == NULL ||
                (pedalAssoc->m_fBlendAmount < 1.0f && pedalAssoc->m_fBlendDelta <= 0.0f)) {
                if (gAnimManager == NULL) {
                    CAnimManager_Alloc();
                }
                pedalAssoc = CAnimManager_BlendAnimation(gAnimManager, driver->m_pRwObject, m_nBikeAnimType, 0xCE, 4.0f);
                bCreatedAnim = true;
            }
            pedalAssoc->m_nFlags &= ~1U;
            if (!m_bUnk45) {
                if (m_afWheelSuspHeightsPrev[0] < 1.0f ||
                    m_afWheelSuspHeightsPrev[1] < 1.0f ||
                    m_afWheelSuspHeightsPrev[2] < 1.0f ||
                    m_afWheelSuspHeightsPrev[3] < 1.0f) {
                    m_nUnk6E0 = 1;
                }
            }
        }

        if (pedalAssoc != NULL) {
            f32 targetAngle = -1000.0f;
            if (bCreatedAnim) {
                if (leanL != NULL && leanL->m_fBlendAmount > 0.5f) {
                    targetAngle = 3.1415927f;
                } else if (leanR != NULL && leanR->m_fBlendAmount > 0.5f) {
                    targetAngle = 0.0f;
                } else if (leanF != NULL && leanF->m_fBlendAmount > 0.5f) {
                    targetAngle = 1.5707964f;
                }
            }
            if (targetAngle > -1000.0f) {
                f32 norm = -targetAngle * 0.15915494f;
                if (norm < 0.0f) {
                    norm += 1.0f;
                }
                CAnimBlendAssociation_SetCurrentTime(pedalAssoc, norm * pedalAssoc->m_pHierarchy->m_fTotalTime);
                m_fUnk6CC = norm;
            } else {
                m_fUnk6CC = -((pedalAssoc->m_fCurrentTime * 6.2831855f) /
                              pedalAssoc->m_pHierarchy->m_fTotalTime);
            }
        } else {
            m_fUnk6CC *= PowF(0.97f, ms_fTimeStep);
        }

        if (__builtin_fabsf(m_fPedLeanAmountLR) > 0.05f || __builtin_fabsf(m_fPedLeanAmountUD) > 0.05f) {
            m_fPedLeanAmountLR *= 0.95f;
            m_fPedLeanAmountUD *= 0.95f;
        }
    } else {
        if ((pedalAssoc != NULL && pedalAssoc->m_fBlendDelta >= 0.0f && pedalAssoc->m_fBlendAmount > 0.0f) ||
            (sprintPedalAssoc != NULL && sprintPedalAssoc->m_fBlendDelta >= 0.0f && sprintPedalAssoc->m_fBlendAmount > 0.0f)) {
            if (pedalAssoc != NULL) {
                pedalAssoc->m_fBlendDelta = -8.0f;
                pedalAssoc->m_nFlags &= ~1U;
            }
            if (sprintPedalAssoc != NULL) {
                sprintPedalAssoc->m_fBlendDelta = -8.0f;
                sprintPedalAssoc->m_nFlags &= ~1U;
            }
            m_fPedLeanAmountLR *= 0.95f;
            m_fPedLeanAmountUD *= 0.95f;
        } else {
            RestartTaxiFn_0033e238(driver, this, &m_nBikeAnimType, m_pBikeHandling, 0);
        }

        CAnimBlendAssociation* activeAssoc = (pedalAssoc != NULL) ? pedalAssoc : sprintPedalAssoc;
        if (activeAssoc == NULL) {
            m_fUnk6CC = 0.0f;
        } else {
            m_fUnk6CC = -((activeAssoc->m_fCurrentTime * 6.2831855f) /
                          activeAssoc->m_pHierarchy->m_fTotalTime);
        }

        if (leanL != NULL && leanL->m_fBlendAmount > 0.1f) {
            f32 blend = leanL->m_fBlendAmount;
            m_nUnk6E0 = 1;
            m_fUnk6CC = blend * 3.1415927f + (1.0f - blend) * m_fUnk6CC;
        } else if (leanR != NULL && leanR->m_fBlendAmount > 0.1f) {
            f32 blend = leanR->m_fBlendAmount;
            m_nUnk6E0 = 1;
            m_fUnk6CC = (1.0f - blend) * m_fUnk6CC;
        } else if (leanF != NULL && leanF->m_fBlendAmount > 0.1f) {
            f32 blend = leanF->m_fBlendAmount;
            m_fUnk6CC = blend * 1.5707964f + (1.0f - blend) * m_fUnk6CC;
        } else {
            m_fUnk6CC *= PowF(0.97f, ms_fTimeStep);
        }

        if (lookAssoc != NULL) {
            m_nUnk5E9 = 0;
            m_nUnk6E0 = 1;
        }
    }

    if (driver->IsPlayer()) {
        BikeFlags64() &= ~0x0000001000000000ULL;
        if (m_afWheelTimer[0] <= 0.0f && m_afWheelTimer[1] <= 0.0f && fwd.z > 0.0f &&
            (m_afWheelTimer[2] > 0.0f || m_afWheelTimer[3] > 0.0f)) {
            if (m_pBikeHandling->fWheelieAng - fwd.z < m_pBikeHandling->fWheelieAng * 0.5f) {
                BikeFlags64() |= 0x0000001000000000ULL;
            }
        } else if (m_afWheelTimer[2] <= 0.0f && m_afWheelTimer[3] <= 0.0f && fwd.z < 0.0f &&
                   (m_afWheelTimer[0] > 0.0f || m_afWheelTimer[1] > 0.0f)) {
            if (m_pBikeHandling->fStoppieAng - fwd.z > m_pBikeHandling->fStoppieAng * 0.6f) {
                BikeFlags64() |= 0x0000001000000000ULL;
            }
        }
    }

    m_fUnk6D4 = -m_fUnk6CC;
    m_fUnk6D0 = -m_fUnk6CC;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024fcd8);
#endif

extern "C" {

#ifdef NON_MATCHING
void CBmx_ProcessSprint(CBmx* self) {
    CAnimBlendAssociation* assoc = NULL;
    CPed* driver = static_cast<CPed*>(self->m_pDriver);
    if (driver != NULL) {
        assoc = RpAnimBlendClumpGetAssociation(driver->m_pRwObject, 0xCD);
    }
    if (self->m_nEntityStatus == 0 && driver != NULL && driver->IsPlayer()) {
        CPad* pad = CPad::GetPad(0);
        if ((pad->NewState.Cross != 0 && pad->OldState.Cross == 0) &&
            pad->DisablePlayerControls == 0 &&
            self->m_fUnk6C0 == 0.0f) {
            self->m_fUnk6C0 += ms_fTimeStep;
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            assoc = CAnimManager_BlendAnimation(gAnimManager, driver->m_pRwObject, self->m_nBikeAnimType, 0xCD, 8.0f);
            CAnimBlendAssociation_SetCurrentTime(assoc, 0.0f);
            assoc->m_nFlags &= ~1U;
        }
        if (self->m_fUnk6C0 > 0.0f) {
            if (pad->DisablePlayerControls != 0) {
                self->m_fUnk6C0 = 0.0f;
            } else if (assoc == NULL) {
                self->m_fUnk6C0 = 0.0f;
            } else if (pad->NewState.Cross != 0) {
                self->m_fUnk6C0 += ms_fTimeStep;
                if (self->m_fUnk6C0 > 25.0f) {
                    self->m_fUnk6C0 = 25.0f;
                }
                CAnimBlendAssociation_SetCurrentTime(assoc, 0.06f);
            } else {
                assoc->m_nFlags |= 1U;
                CAnimBlendAssociation_SetFinishCallback(assoc, CBmx_ApplySprintImpulse, self);
            }
        } else if (assoc != NULL) {
            assoc->m_nFlags |= 5U;
            assoc->m_fBlendDelta = -8.0f;
        }
        if (assoc != NULL && assoc->m_fBlendAmount > 0.5f) {
            self->m_fGasPedal = 0.0f;
            GetPlayerPed()->m_fSprintEnergy = 0.0f;
            if (!self->m_bUnk45) {
                if (self->m_afWheelSuspHeights[0] < 1.0f ||
                    self->m_afWheelSuspHeights[1] < 1.0f ||
                    self->m_afWheelSuspHeights[2] < 1.0f ||
                    self->m_afWheelSuspHeights[3] < 1.0f) {
                    self->m_nUnk6E0 = 1;
                }
            }
        }
    } else if (assoc != NULL) {
        assoc->m_nFlags |= 5U;
        assoc->m_fBlendDelta = -8.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_002507a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CBmx_ApplySprintImpulse(void* unused, void* selfPtr) {
    (void)unused;
    CBmx* self = static_cast<CBmx*>(selfPtr);
    if ((self->m_afWheelTimer[0] > 0.0f || self->m_afWheelTimer[1] > 0.0f) &&
        (self->m_afWheelTimer[2] > 0.0f || self->m_afWheelTimer[3] > 0.0f)) {
        f32 scale = self->m_fUnk6C0 * 0.04f;
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        f32 impulse = (scale + 1.0f) * (self->m_fMass * 0.06f);
        CPhysical_ApplyMoveForce(impulse * self->m_matrix.at.x,
                     impulse * self->m_matrix.at.y,
                     impulse * self->m_matrix.at.z,
                     self);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_00250a88);
#endif

#ifdef NON_MATCHING
void CBmx_CalcWheelSuspension(CBmx* self, f32* outWheelPos, f32* outAngle) {
    f32 frontDelta = self->m_afWheelPosition[0] - self->m_afWheelBasePosition[0];
    f32 rearDelta = self->m_afWheelPosition[1] - self->m_afWheelBasePosition[1];
    f32 t = self->m_fUnk6DC;
    *outWheelPos = t * rearDelta + (1.0f - t) * frontDelta;
    f32 dx = frontDelta - rearDelta;
    f32 dy = self->m_fUnk6D8;
    *outAngle = (dx != 0.0f || dy != 0.0f) ? CVectorAtan2(dx, dy) : 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_00250b68);
#endif

} // extern "C"

#ifdef NON_MATCHING
namespace {

struct CMatrixAttached : public CMatrix {
    CMatrix* m_pMatrix;
    void* m_pEntry;
    u64 m_bOwnsMatrix : 1;
    u64 m_nFlagsRest : 63;

    inline void CopyFromMatrix(const CMatrix& rhs) {
        right.x = rhs.right.x;
        right.y = rhs.right.y;
        right.z = rhs.right.z;
        up.x = rhs.up.x;
        up.y = rhs.up.y;
        up.z = rhs.up.z;
        at.x = rhs.at.x;
        at.y = rhs.at.y;
        at.z = rhs.at.z;
        pos.x = rhs.pos.x;
        pos.y = rhs.pos.y;
        pos.z = rhs.pos.z;
    }

    inline void CopyToMatrix(CMatrix* dst) const {
        dst->right.x = right.x;
        dst->right.y = right.y;
        dst->right.z = right.z;
        dst->up.x = up.x;
        dst->up.y = up.y;
        dst->up.z = up.z;
        dst->at.x = at.x;
        dst->at.y = at.y;
        dst->at.z = at.z;
        dst->pos.x = pos.x;
        dst->pos.y = pos.y;
        dst->pos.z = pos.z;
    }

    inline CMatrixAttached() {
        m_pMatrix = NULL;
        m_bOwnsMatrix = 0;
    }

    inline CMatrixAttached(
        f32 rx, f32 ry, f32 rz,
        f32 ux, f32 uy, f32 uz,
        f32 ax, f32 ay, f32 az,
        f32 px, f32 py, f32 pz
    ) {
        m_pMatrix = NULL;
        m_bOwnsMatrix = 0;
        right.x = rx; right.y = ry; right.z = rz;
        up.x = ux;    up.y = uy;    up.z = uz;
        at.x = ax;    at.y = ay;    at.z = az;
        pos.x = px;   pos.y = py;   pos.z = pz;
    }

    inline CMatrixAttached(const CMatrix& rhs) {
        m_pMatrix = NULL;
        m_bOwnsMatrix = 0;
        CopyFromMatrix(rhs);
    }

    inline CMatrixAttached(CMatrix* mat, bool owner = false) {
        m_bOwnsMatrix = owner;
        m_pMatrix = mat;
        CopyFromMatrix(*m_pMatrix);
    }

    inline ~CMatrixAttached() {
        if (m_bOwnsMatrix && m_pMatrix != NULL) {
            DestroyRwMatrix(m_pMatrix);
        }
    }

    inline void Attach(CMatrix* mat, bool owner = false) {
        if (m_pMatrix != NULL && m_bOwnsMatrix) {
            DestroyRwMatrix(m_pMatrix);
        }
        m_bOwnsMatrix = owner;
        m_pMatrix = mat;
        CopyFromMatrix(*m_pMatrix);
    }

    inline void Update() {
        if (m_pMatrix != NULL) {
            CopyFromMatrix(*m_pMatrix);
        }
    }

    inline void UpdateRW() {
        if (m_pMatrix != NULL) {
            CopyToMatrix(m_pMatrix);
        }
    }

    inline CMatrixAttached& operator=(const CMatrix& rhs) {
        CopyFromMatrix(rhs);
        if (m_pMatrix != NULL) {
            CopyToMatrix(m_pMatrix);
        }
        return *this;
    }

    inline void RotateY(f32 angle) {
        f32 c = GameCos(angle);
        f32 s = GameSin(angle);
        f32 rx = right.x, rz = right.z;
        f32 ux = up.x, uz = up.z;
        f32 ax = at.x, az = at.z;
        f32 px = pos.x, pz = pos.z;

        right.x = c * rx + s * rz;
        right.z = -s * rx + c * rz;
        up.x = c * ux + s * uz;
        up.z = -s * ux + c * uz;
        at.x = c * ax + s * az;
        at.z = -s * ax + c * az;
        pos.x = c * px + s * pz;
        pos.z = -s * px + c * pz;
    }
};

static inline CMatrixAttached BmxMultiplyMatrices(const CMatrix& m1, const CMatrix& m2) {
    return CMatrixAttached(
        m1.right.x * m2.right.x + m1.up.x * m2.right.y + m1.at.x * m2.right.z,
        m1.right.y * m2.right.x + m1.up.y * m2.right.y + m1.at.y * m2.right.z,
        m1.right.z * m2.right.x + m1.up.z * m2.right.y + m1.at.z * m2.right.z,
        m1.right.x * m2.up.x + m1.up.x * m2.up.y + m1.at.x * m2.up.z,
        m1.right.y * m2.up.x + m1.up.y * m2.up.y + m1.at.y * m2.up.z,
        m1.right.z * m2.up.x + m1.up.z * m2.up.y + m1.at.z * m2.up.z,
        m1.right.x * m2.at.x + m1.up.x * m2.at.y + m1.at.x * m2.at.z,
        m1.right.y * m2.at.x + m1.up.y * m2.at.y + m1.at.y * m2.at.z,
        m1.right.z * m2.at.x + m1.up.z * m2.at.y + m1.at.z * m2.at.z,
        m1.right.x * m2.pos.x + m1.up.x * m2.pos.y + m1.at.x * m2.pos.z + m1.pos.x,
        m1.right.y * m2.pos.x + m1.up.y * m2.pos.y + m1.at.y * m2.pos.z + m1.pos.y,
        m1.right.z * m2.pos.x + m1.up.z * m2.pos.y + m1.at.z * m2.pos.z + m1.pos.z
    );
}

static inline f32 BmxClampF(f32 x, f32 lo, f32 hi) {
    if (x < lo) return lo;
    if (x < hi) return x;
    return hi;
}

static inline f32 BmxMinF(f32 a, f32 b) {
    return (b < a) ? b : a;
}

static inline f32 BmxCalcWheelSuspensionTarget(f32 h0, f32 h1, f32 springLen, f32 lineLen, f32 baseZ) {
    f32 suspMin = 1.0f - springLen / lineLen;
    f32 h = BmxMinF(h0, h1);
    f32 t = (h - suspMin) / (1.0f - suspMin);
    f32 targetZ = baseZ;
    if (t > 0.0f) {
        targetZ -= t * springLen;
    }
    return targetZ;
}

} // namespace

// Logic-verified against SLUS_215.90
void CBmx::PreRender(void) {
    CVehicle_PreRenderNoOp();

    CVehicleModelInfo* mi = (CVehicleModelInfo*)CModelInfo::ms_modelInfoPtrs[m_nModelIndex];
    CColModel* colModel = mi->base.GetColModel();

    if ((m_nFlags268 & 0x10) != 0) {
        f32 targetF = BmxCalcWheelSuspensionTarget(
            m_afWheelSuspHeights[0],
            m_afWheelSuspHeights[1],
            m_afSuspensionSpringLength[0],
            m_afSuspensionLineLength[0],
            ((CColLine*)colModel->m_pLines)[0].m_vecStart.z
        );
        m_afWheelPosition[0] += (targetF - m_afWheelPosition[0]) * 0.75f;

        f32 targetR = BmxCalcWheelSuspensionTarget(
            m_afWheelSuspHeights[2],
            m_afWheelSuspHeights[3],
            m_afSuspensionSpringLength[2],
            m_afSuspensionLineLength[2],
            ((CColLine*)colModel->m_pLines)[2].m_vecStart.z
        );
        m_afWheelPosition[1] += (targetR - m_afWheelPosition[1]) * 0.75f;
    }

    if (m_nEntityStatus == 0 || m_nEntityStatus == 1 || m_nEntityStatus == 2 || m_nEntityStatus == 3) {
        for (s32 i = 0; i < 2; i++) {
            f32 h0 = (i == 0) ? *(volatile f32*)&m_afWheelSuspHeightsPrev[0] : *(volatile f32*)&m_afWheelSuspHeightsPrev[2];
            f32 h1 = (i == 0) ? *(volatile f32*)&m_afWheelSuspHeightsPrev[1] : *(volatile f32*)&m_afWheelSuspHeightsPrev[3];
            if (h0 >= 1.0f && h1 < 1.0f) {
                // Intentionally empty (stripped particle check)
            }
        }
    }

    m_bLeanMatrixClean = 0;
    CalculateLeanMatrix();
    CVehicle_UpdateVisualDamage(this, 1);

    CMatrixAttached compMat;
    mi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);

    f32 sinSteer = -GameSin(m_fSteerAngle);
    f32 cosSteer = GameCos(m_fSteerAngle);
    CVectorPad frontWheelFwd(
        m_matrix.right.x * sinSteer + m_matrix.up.x * cosSteer,
        m_matrix.right.y * sinSteer + m_matrix.up.y * cosSteer,
        m_matrix.right.z * sinSteer + m_matrix.up.z * cosSteer
    );
    CVectorPad rearWheelFwd = m_matrix.up;

    if (m_afWheelTimer[0] > 0.0f || m_afWheelTimer[1] > 0.0f) {
        f32 minSusp = BmxMinF(m_afWheelSuspHeightsPrev[0], m_afWheelSuspHeightsPrev[1]);
        f32 cy = (((CColLine*)colModel->m_pLines)[0].m_vecStart.y + ((CColLine*)colModel->m_pLines)[1].m_vecStart.y) * 0.5f;
        f32 cz = (((CColLine*)colModel->m_pLines)[0].m_vecStart.z - minSusp * m_afSuspensionSpringLength[0]) - mi->m_wheelScale * 0.5f;
        CVectorPad ptVel = GetSpeed(CVectorPad(0.0f, cy, cz));
        m_afWheelSpeed[0] = RestartTaxiFn_003e6b68(mi->m_wheelScale * 0.5f, 0, &frontWheelFwd.x, &ptVel.x);
        m_afWheelRotation[0] += m_afWheelSpeed[0] * ms_fTimeStep;
    }

    if (m_afWheelTimer[2] > 0.0f || m_afWheelTimer[3] > 0.0f) {
        f32 minSusp = BmxMinF(m_afWheelSuspHeightsPrev[2], m_afWheelSuspHeightsPrev[3]);
        f32 cy = (((CColLine*)colModel->m_pLines)[2].m_vecStart.y + ((CColLine*)colModel->m_pLines)[3].m_vecStart.y) * 0.5f;
        f32 cz = (((CColLine*)colModel->m_pLines)[2].m_vecStart.z - minSusp * m_afSuspensionSpringLength[2]) - mi->m_wheelScale * 0.5f;
        CVectorPad ptVel = GetSpeed(CVectorPad(0.0f, cy, cz));
        m_afWheelSpeed[1] = RestartTaxiFn_003e6b68(mi->m_wheelScaleRear * 0.5f, m_anWheelState[1], &rearWheelFwd.x, &ptVel.x);
        m_afWheelRotation[1] += m_afWheelSpeed[1] * ms_fTimeStep;
    }

    if (m_aBikeNodes[2] != NULL) {
        compMat.Attach((CMatrix*)((u8*)m_aBikeNodes[2] + 0x10));
        CVectorPad origPos = compMat.pos;
        CMatrix rwrot;
        CMatrixAttached forkRot;
        forkRot.m_bOwnsMatrix = 0;
        forkRot.m_pMatrix = &rwrot;
        forkRot.SetUnity();
        forkRot.UpdateRW();

        f32 s = GameSin(mi->m_bikeSteerAngle * 0.017453294f);
        f32 c = -GameCos(mi->m_bikeSteerAngle * 0.017453294f);
        CVectorPad axis(0.0f, s, c);
        axis.Normalise();

        CQuaternion quat;
        RestartTaxiFn_00404ce8(&quat, &axis, -m_fWheelAngle);
        RestartTaxiFn_00404d70(&quat, forkRot.m_pMatrix);
        forkRot.Update();

        compMat.SetUnity();
        compMat = BmxMultiplyMatrices(compMat, forkRot);
        compMat.Translate(origPos);
        compMat.UpdateRW();

        if (m_aBikeNodes[6] != NULL) {
            compMat.Attach((CMatrix*)((u8*)m_aBikeNodes[6] + 0x10));
            CVectorPad handlePos = compMat.pos;
            if (m_nEntityStatus == 4 || m_nEntityStatus == 5) {
                compMat.SetUnity();
                compMat = BmxMultiplyMatrices(compMat, forkRot);
                compMat.Translate(handlePos);
            } else {
                compMat.SetTranslate(handlePos);
            }
            compMat.UpdateRW();
        }
    }

    if (m_aBikeNodes[3] != NULL) {
        f32 ratio = BmxClampF((m_afWheelPosition[1] - m_afWheelBasePosition[1]) / m_fRearForkLength, -1.0f, 1.0f);
        f32 swingAngle = Asin(ratio);
        compMat.Attach((CMatrix*)((u8*)m_aBikeNodes[3] + 0x10));
        CVectorPad origPos = compMat.pos;
        compMat.SetRotate(-swingAngle, 0.0f, 0.0f);
        compMat.Translate(origPos);
        compMat.UpdateRW();
    }

    {
        compMat.Attach((CMatrix*)((u8*)m_aBikeNodes[4] + 0x10));
        CVectorPad pos = compMat.pos;
        if (gRestartTaxi_00487410 != 0) {
            CColLine* colLines = (CColLine*)colModel->m_pLines;
            pos.z = m_afWheelPosition[0] - m_fFrontForkZ;
            pos.y = ((colLines[0].m_vecStart.y + colLines[1].m_vecStart.y) * 0.5f - m_fFrontForkY) -
                    (m_afWheelPosition[0] - m_afWheelBasePosition[0]) * m_fFrontForkSlope;
        }
        if (m_anWheelStatus[0] == 1) {
            compMat.SetRotate(m_afWheelRotation[0], 0.0f, GameSin(m_afWheelRotation[0]) * 0.02f);
        } else {
            compMat.SetRotateX(m_afWheelRotation[0]);
        }
        compMat.Translate(pos);
        compMat.UpdateRW();
    }

    {
        compMat.Attach((CMatrix*)((u8*)m_aBikeNodes[5] + 0x10));
        CVectorPad pos = compMat.pos;
        if (gRestartTaxi_00487410 != 0 && m_aBikeNodes[3] == NULL) {
            pos.z = m_afWheelPosition[1];
        }
        if (m_anWheelStatus[1] == 1) {
            compMat.SetRotate(m_afWheelRotation[1], 0.0f, GameSin(m_afWheelRotation[1]) * 0.04f);
        } else {
            compMat.SetRotateX(m_afWheelRotation[1]);
        }
        compMat.Translate(pos);
        compMat.UpdateRW();
    }

    if (m_aBikeNodes[1] != NULL) {
        f32 wheelPos = 0.0f;
        f32 wheelAngle = 0.0f;
        if (gRestartTaxi_00487410 == 0) {
            CBmx_CalcWheelSuspension(this, &wheelPos, &wheelAngle);
        }
        compMat.Attach((CMatrix*)((u8*)m_aBikeNodes[1] + 0x10));
        CVectorPad pos = compMat.pos;
        pos.z = wheelPos + colModel->m_boundBox.m_vecMin.z * (1.0f - GameCos(m_fLeanLRAngle)) * 0.9f;
        compMat.SetRotateX(0.0f);
        compMat.RotateY(m_fLeanLRAngle + m_fUnk6C8);
        compMat.Translate(pos);
        compMat.UpdateRW();
    }

    if (m_aBikeNodes[7] != NULL) {
        compMat.Attach((CMatrix*)((u8*)m_aBikeNodes[7] + 0x10));
        CVectorPad origPos = compMat.pos;
        compMat.SetRotate(m_fUnk6CC, 0.0f, 0.0f);
        compMat.Translate(origPos);
        compMat.UpdateRW();
    }

    if (m_aBikeNodes[8] != NULL) {
        compMat.Attach((CMatrix*)((u8*)m_aBikeNodes[8] + 0x10));
        CVectorPad origPos = compMat.pos;
        compMat.SetRotate(m_fUnk6D0, 0.0f, 0.0f);
        compMat.Translate(origPos);
        compMat.UpdateRW();
    }

    if (m_aBikeNodes[9] != NULL) {
        compMat.Attach((CMatrix*)((u8*)m_aBikeNodes[9] + 0x10));
        CVectorPad origPos = compMat.pos;
        compMat.SetRotate(m_fUnk6D4, 0.0f, 0.0f);
        compMat.Translate(origPos);
        compMat.UpdateRW();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_00250bf0);
#endif

#ifdef NON_MATCHING
f32 CBmx::GetUnk00252F80(void) {
    return 0.07f;
}
#else
extern "C" {

f32 RestartTaxiFn_00252F80(void) {
    return 0.07f;
}

} // extern "C"
#endif

__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CBmx::BlowUpCar(CEntity* culprit) {
    if (!m_bCanBeDamaged || m_nEntityStatus == 5) {
        return;
    }

    CVectorPad newSpeed;
    newSpeed.x = m_vecFrictionMoveSpeed.x;
    newSpeed.y = m_vecFrictionMoveSpeed.y;
    newSpeed.z = m_vecFrictionMoveSpeed.z + 0.1f;
    ::SetFrictionMoveSpeed(this, &newSpeed);
    BikeFlags64() &= ~0x0000000200000000ULL;

    f32 turnScale = m_fTurnMass * 0.1f;
    m_fHealth = 0.0f;
    f32 moveScale = m_fTurnMass * 0.01f;
    CPhysical_ApplyTurnForce(turnScale * m_matrix.at.x,
                 turnScale * m_matrix.at.y,
                 turnScale * m_matrix.at.z,
                 moveScale * m_matrix.right.x,
                 moveScale * m_matrix.right.y,
                 moveScale * m_matrix.right.z,
                 this);
    RestartTaxiFn_003e9568(this, culprit);
    m_nEntityStatus = 5;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_00252f98);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void CBmx_ProcessPedEnterExit(CBmx* self, CPed* ped, s32 door) {
    CPed* target = NULL;
    u16 state = ped->m_vehDoor;

    if (((self->m_nFlags >> 4) & 0x1F) == 4) {
        if (state == 0x14) {
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            CAnimBlendAssociation* assoc = CAnimManager_BlendAnimation(gAnimManager, ped->m_pRwObject, self->m_nBikeAnimType, 0xC4, 6.0f);
            CPed_SetVehicleAnim(ped, assoc);
        } else {
            f32 rz = self->m_matrix.right.z;
            if (rz < 0.5f && rz > -0.5f && self->m_matrix.at.z > 0.0f) {
                if (door == 2 || door == 4) {
                    if (gAnimManager == NULL) {
                        CAnimManager_Alloc();
                    }
                    s32 anim = RestartTaxiFn_00346898(self, 1);
                    CAnimBlendAssociation* assoc = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, self->m_nBikeAnimType, anim);
                    CPed_SetVehicleAnim(ped, assoc);
                } else {
                    if (gAnimManager == NULL) {
                        CAnimManager_Alloc();
                    }
                    s32 anim = RestartTaxiFn_00346898(self, 0);
                    CAnimBlendAssociation* assoc = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, self->m_nBikeAnimType, anim);
                    CPed_SetVehicleAnim(ped, assoc);
                }
            } else {
                s32 anim;
                if (door == 2 || door == 4) {
                    anim = (rz > 0.0f) ? 0x72 : 0x74;
                } else {
                    anim = (rz < 0.0f) ? 0x73 : 0x75;
                }
                if (gAnimManager == NULL) {
                    CAnimManager_Alloc();
                }
                CAnimBlendAssociation* assoc = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, 0, anim);
                CPed_SetVehicleAnim(ped, assoc);
                CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), RestartTaxiFn_002fd098, ped);
                return;
            }
        }
        CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), OnEnterCarTaskComplete, ped);
        self->BikeFlags64() |= 0x100000000ULL;
        return;
    }

    if (state == 0x14) {
        CPed* drv = static_cast<CPed*>(self->m_pDriver);
        if (drv == NULL) {
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            CAnimBlendAssociation* assoc = CAnimManager_BlendAnimation(gAnimManager, ped->m_pRwObject, self->m_nBikeAnimType, 0xC4, 6.0f);
            CPed_SetVehicleAnim(ped, assoc);
            CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), OnEnterCarTaskComplete, ped);
            self->BikeFlags64() |= 0x100000000ULL;
            return;
        }
        if (drv->m_nPedState != 0x37 || (drv->m_nPedFlags0 & 0x0004000000000000ULL)) {
            QuitEnteringCar(ped);
            self->BikeFlags64() |= 0x100000000ULL;
            return;
        }
        if (gAnimManager == NULL) {
            CAnimManager_Alloc();
        }
        CAnimBlendAssociation* assoc = CAnimManager_BlendAnimation(gAnimManager, ped->m_pRwObject, self->m_nBikeAnimType, 0xC4, 6.0f);
        ped->m_pVehicleAnim = assoc;
        CAnimBlendAssociation_SetFinishCallback(assoc, OnEnterCarTaskComplete, ped);
        target = drv;
    } else if ((u32)(door - 2) < 2) {
        CPed* drv = static_cast<CPed*>(self->m_pDriver);
        if (drv == NULL) {
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            s32 anim = RestartTaxiFn_00346898(self, door == 2 ? 1 : 0);
            CAnimBlendAssociation* assoc = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, self->m_nBikeAnimType, anim);
            CPed_SetVehicleAnim(ped, assoc);
            CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), OnEnterCarTaskComplete, ped);
            self->BikeFlags64() |= 0x100000000ULL;
            return;
        }
        f32 spd = sqrtf_ee(self->m_vecFrictionMoveSpeed.x * self->m_vecFrictionMoveSpeed.x
                         + self->m_vecFrictionMoveSpeed.y * self->m_vecFrictionMoveSpeed.y
                         + self->m_vecFrictionMoveSpeed.z * self->m_vecFrictionMoveSpeed.z);
        if (spd > 0.2f) {
            QuitEnteringCar(ped);
            CPed_SetFall(ped, 1000, (state == 10 || state == 11) ? 0x1F : 0x1D, 0);
            return;
        }
        if (drv->m_nPedState != 0x37 || (drv->m_nPedFlags0 & 0x0004000000000000ULL)) {
            QuitEnteringCar(ped);
            self->BikeFlags64() |= 0x100000000ULL;
            return;
        }
        if (door == 2) {
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            CAnimBlendAssociation* assoc = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, 0, 0x76);
            CPed_SetVehicleAnim(ped, assoc);
        } else {
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            CAnimBlendAssociation* assoc = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, 0, 0x77);
            CPed_SetVehicleAnim(ped, assoc);
        }
        CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), RestartTaxiFn_002fd668, ped);
        target = drv;
        self->m_nGettingInFlags = -1;
    } else {
        CPed* pass = CVehicle_GetPassenger(self, 0);
        if (pass == NULL) {
            if (door == 4) {
                if (gAnimManager == NULL) {
                    CAnimManager_Alloc();
                }
                s32 anim = RestartTaxiFn_00346898(self, 1);
                CAnimBlendAssociation* assoc = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, self->m_nBikeAnimType, anim);
                CPed_SetVehicleAnim(ped, assoc);
            } else {
                if (gAnimManager == NULL) {
                    CAnimManager_Alloc();
                }
                s32 anim = RestartTaxiFn_00346898(self, 0);
                CAnimBlendAssociation* assoc = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, self->m_nBikeAnimType, anim);
                CPed_SetVehicleAnim(ped, assoc);
            }
            CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), OnEnterCarTaskComplete, ped);
        } else {
            f32 spd = sqrtf_ee(self->m_vecFrictionMoveSpeed.x * self->m_vecFrictionMoveSpeed.x
                             + self->m_vecFrictionMoveSpeed.y * self->m_vecFrictionMoveSpeed.y
                             + self->m_vecFrictionMoveSpeed.z * self->m_vecFrictionMoveSpeed.z);
            if (spd > 0.2f) {
                QuitEnteringCar(ped);
                CPed_SetFall(ped, 1000, (state == 10 || state == 11) ? 0x1F : 0x1D, 0);
                return;
            }
            if (CVehicle_GetPassenger(self, 0)->m_nPedState != 0x37 ||
                (CVehicle_GetPassenger(self, 0)->m_nPedFlags0 & 0x0004000000000000ULL)) {
                QuitEnteringCar(ped);
                self->BikeFlags64() |= 0x100000000ULL;
                return;
            }
            if (door == 4) {
                if (gAnimManager == NULL) {
                    CAnimManager_Alloc();
                }
                CAnimBlendAssociation* assoc = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, 0, 0x76);
                CPed_SetVehicleAnim(ped, assoc);
            } else {
                if (gAnimManager == NULL) {
                    CAnimManager_Alloc();
                }
                CAnimBlendAssociation* assoc = CAnimManager_AddAnimation(gAnimManager, ped->m_pRwObject, 0, 0x77);
                CPed_SetVehicleAnim(ped, assoc);
            }
            CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), RestartTaxiFn_002fd668, ped);
            target = CVehicle_GetPassenger(self, 0);
            self->m_nGettingInFlags = -1;
        }
    }

    self->BikeFlags64() |= 0x100000000ULL;
    if (target != NULL) {
        RestartTaxiFn_00300818(target, self, state, 0);
        if (CPed_IsGangMember(target) != 0) {
            NotifyTargetPedJacked(target, ped);
        }
        if (ped->m_nPedType == 6 && target == RestartTaxiFn_0024a430() && self->m_vehType == 6) {
            ped->m_nUnk91C = 1;
        }
        if (target == self->m_pDriver && CVehicle_GetPassenger(self, 0) != NULL) {
            RestartTaxiFn_00300818(CVehicle_GetPassenger(self, 0), self, 0xB, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_00253118);
#endif
