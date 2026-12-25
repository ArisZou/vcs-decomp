#include "common.h"
#include "powerups.h"
#include "CEntity.h"
#include "CObject.h"
#include "CPed.h"
#include "CAutomobile.h"
#include "CPad.h"
#include "FrontendMenu.h"
#include "FrontendXtra.h"
#include "CRunningScript.h"
#include "cAudioManager.h"
#include "CPool.h"
#include "CModelInfo.h"
#include "CPathFind.h"
#include "CTimeCycle.h"

// Power-up script entry holding two 16-byte SGI STL strings.
struct PowerUpDualString {
    s32 m_nType;        // 0x00
    FXString m_str0;    // 0x04..0x13
    FXString m_str1;    // 0x14..0x23
    void** m_vtable;    // 0x24
};

// Projectile-pool record layout (matches CProjectileInfo in projectile.cpp).
struct CProjectileInfo {
    s32 m_eWeaponType;     // 0x00
    CEntity* m_pSource;    // 0x04
    u32 m_nExplosionTime;  // 0x08
    u32 m_bInUse;          // 0x0C
    CVectorPad m_vecPos;   // 0x10..0x1F
    u32 m_nUnk20;          // 0x20
    s32 m_nUnk24;          // 0x24
    u8 m_nPad28[8];        // 0x28..0x2F
};

// Pickup-pool record layout (matches CPickup in pickups.cpp).
struct PowerUpPickup {
    CVectorPad m_vecPos;       // 0x00..0x0F
    u8 m_pad10[0x10];          // 0x10..0x1F
    CEntity* m_pObject;        // 0x20
    CEntity* m_pExtraObject;   // 0x24
    void* m_pUnk28;            // 0x28
    u32 m_nQuantity;           // 0x2C
    u32 m_nTimer;              // 0x30
    u16 m_eModelIndex;         // 0x34
    u16 m_nIndex;              // 0x36
    u8 m_eType;                // 0x38
    u8 m_bRemoved;             // 0x39
    u8 m_nFlags3A;             // 0x3A
    u8 m_bUnk3B;               // 0x3B
    s8 m_nUnk3C;               // 0x3C
    u8 m_pad3D[3];             // 0x3D..0x3F
};

// Synchronised pickup entity fields accessed by the power-up snapshot code.
struct PowerUpSyncEntity {
    u8 m_pad00[0x8C];
    u8 m_nPickupType;       // 0x8C
    u8 m_nQuantity;         // 0x8D
    u16 m_nModelIndex;      // 0x8E
};

// Bit-stream reader wrapper used by the power-up snapshot serialisation.
struct PowerUpBitReader {
    u32 m_nUnk00;           // 0x00
    u8* m_pCursor;          // 0x04
};

// Bit-stream writer wrapper used by the power-up snapshot serialisation.
struct PowerUpBitWriter {
    u16 m_nOffset;          // 0x00: current write offset in the stream

    inline void WriteU8(u8 value) {
        ((u8*)this)[m_nOffset++] = value;
    }
};

// 4-byte packed network object key used by the power-up object sync helpers.
struct PowerUpKey {
    u8 m_abBytes[4];
} __attribute__((packed));

// Local sound-trigger descriptor filled by the power-up sync handler.
struct PowerUpSoundInfo {
    u16 m_nType;            // 0x00
    u8 m_nSoundId;          // 0x02
    u8 m_pad03;             // 0x03
    union {
        struct {
            u8 m_nAction;       // 0x04
            u8 m_nParam;        // 0x05
            u8 m_nEntity;       // 0x06
            u8 m_pad07;         // 0x07
            u8 m_pad08;         // 0x08
            u8 m_pad09;         // 0x09
        };
        struct {
            u16 m_nSecondaryType; // 0x04
            u8 m_pad06;           // 0x06
            u8 m_nModelLow;       // 0x07
            u8 m_nModelHigh;      // 0x08
            u8 m_pad09b;          // 0x09
        };
    };
};

// Dirty-state header pointed to by a synchronised object at offset 0x18.
struct PowerUpDirtyFlags {
    u16 m_nFlags;           // 0x00
    u16 m_nBaseFlags;       // 0x02
};

// Entry in a power-up script command table (8 bytes per entry).
struct PowerUpCommandEntry {
    s32 m_nType;            // 0x00
    union {
        f32 m_fValue;       // 0x04
        void* m_pValue;     // 0x04
    };
};

// Named attribute entry serialized by FUN_0030c448 (12 bytes per entry).
struct PowerUpNamedAttr {
    u8* m_pName;                        // 0x00
    u32 m_nValue0;                      // 0x04
    u32 m_nValue1;                      // 0x08
};

// Length-prefixed string buffer serialized by FUN_0030c388.
struct PowerUpStringBuffer {
    u8 m_pad00[0x0C];                   // 0x00..0x0B
    s32 m_nLength;                      // 0x0C
    char m_szData[1];                   // 0x10
};

// Power-up command list view (offsets 0x08..0x3B).
struct PowerUpCommandSet {
    u8 pad00[8];                        // 0x00..0x07
    PowerUpCommandEntry* m_pEntries;    // 0x08
    u32 m_nUnk0C;                       // 0x0C
    u32* m_pLevelEntries;               // 0x10
    u32 m_nIntArray;                    // 0x14
    PowerUpNamedAttr* m_pAttrs;         // 0x18
    u8** m_pStrings;                    // 0x1C
    u32 m_nExcluded;                    // 0x20
    s32 m_nStringCount;                 // 0x24
    s32 m_nEntryCount;                  // 0x28
    s32 m_nPairCount;                   // 0x2C
    s32 m_nIntCount;                    // 0x30
    s32 m_nLevelCount;                  // 0x34
    s32 m_nAttrCount;                   // 0x38
    u32 m_nId;                          // 0x3C
    u8 pad40[4];                        // 0x40..0x43
    u8 m_aFlags[4];                     // 0x44..0x47
};

// Audio script event queued by the power-up/script audio system (0x40 bytes).
struct PowerUpAudioEvent {
    u32 m_nOwnerA;          // 0x00
    u32 m_nOwnerB;          // 0x04
    u8 m_nEventA;           // 0x08
    u8 m_nEventB;           // 0x09
    u8 m_pad0A[2];          // 0x0A..0x0B
    f32 m_fUnk0C;           // 0x0C
    f32 m_fLevel;           // 0x10
    u8 m_pad14[0x0C];       // 0x14..0x1F
    CVectorPad m_vecPos;    // 0x20..0x2F
    f32 m_fDistanceSqr;     // 0x30
    u32 m_nFadeInTicks;     // 0x34..0x37
    u8 m_pad38[8];          // 0x38..0x3F
};

// View of cAudioManager starting at m_aAudio70F0 (14 event slots, order list,
// and staging event at cAudioManager::m_aAudio7800).
struct PowerUpAudioEventTable {
    PowerUpAudioEvent m_aSlots[14];    // 0x000..0x37F
    PowerUpAudioEvent m_aSlotsAlt[14]; // 0x380..0x6FF
    u8 m_aOrder[14];                   // 0x700..0x70D
    u8 m_nCount;                       // 0x70E
    u8 m_pad70F;                       // 0x70F
    PowerUpAudioEvent m_sStaging;      // 0x710..0x74F
};

extern "C" {
    void FUN_0047aac8(void*, f32, f32, f32);
    void RemoveFromMovingList(CEntity*) __asm__("FUN_00347ca0");
    void CPhysical_AddToMovingList(CEntity*) __asm__("FUN_00347c28");
    void* FUN_002159a8(CEntity*, void*, s32);
    void* FUN_00215868(f32, CEntity*, void*, s32, s32);
    s32 AddProjectileTowardTarget(f32, void*, s32, CVector*, CVector*, s32) __asm__("FUN_00180568");
    s32 CCamera_IsSphereVisible(f32, void*, void*, void*) __asm__("FUN_003816f8");
    void CPed_RestorePreviousState(CPed*) __asm__("FUN_00392f10");
    s32 CAutomobile_CanPedOpenLocks(CVehicle*, CPed*) __asm__("FUN_003e9930");
    s32 FUN_00204c40(CPed*);
    void SetPedSeekPos(CPed*, CVectorPad*) __asm__("FUN_00218500");
    CEntity* FUN_00218990(CPed*);
    void FUN_002189e0(CVectorPad*, CPed*);
    void FUN_00203e90(f32, CPed*, CVectorPad*);
    void FUN_001f1358(CPed*, CEntity*);
    void FUN_001d0820(CPed*);
    void CWorld_FindObjectsInRange(f32, CVectorPad*, s32, s16*, s32, CEntity**, s32, s32, s32) __asm__("FUN_00194858");
    s32 CWorld_TestSphereAgainstWorld(f32, CVectorPad*, CEntity*, s32, s32, s32, s32, s32, s32) __asm__("FUN_00197908");
    u32 FUN_00408058(void);
    s64 Mul64(u32, s32) __asm__("FUN_00443bc8");
    void SetEnterCar(CPed*, CVehicle*, s32, s32) __asm__("FUN_003017e0");
    s32 PowerUpCmdSetPageFocus(u8* cmd) __asm__("FUN_003159d8");
    s32 PowerUpCmdTriggerElementActionA(u8* cmd) __asm__("FUN_00315a50");
    s32 PowerUpCmdTriggerElementActionB(u8* cmd) __asm__("FUN_00315ae0");
    s32 PowerUpCmdSetMenuPage(u8* cmd) __asm__("FUN_00315b70");
    s32 PowerUpCmdResetMenuState(void) __asm__("FUN_00315ba8");
    s32 PowerUpCmdMenuBack(void) __asm__("FUN_00315bd0");
    s32 PowerUpCmdMenuSelect(void) __asm__("FUN_00315c88");
    s32 PowerUpCmdActivateElement(u8* cmd) __asm__("FUN_00315d78");
    u64 PowerUpCmdNoOp(void) __asm__("FUN_00315e00");
    s32 PowerUpCmdTriggerFrontendReset(void) __asm__("FUN_00315e08");
    void PowerUpCmdSetMenuFlag(void) __asm__("FUN_00315e60");
    s32 PowerUpCmdRefreshCurrentPage(void) __asm__("FUN_00315e90");
    s32 PowerUpCmdReturnOne(void) __asm__("FUN_00315ec0");
    s32 PowerUpCmdSetElementEnabled(u8* cmd) __asm__("FUN_00315ec8");
    s32 PowerUpCmdSetMenuFlag58(void) __asm__("FUN_00315f28");
    s32 MemcardUI_CheckSlot(void) __asm__("FUN_00315f50");
    s32 MemcardUI_CheckSlotReady(void) __asm__("FUN_00315fc0");
    s32 MemcardUI_ClearWantToLoad(void) __asm__("FUN_00315ff0");
    s32 MemcardUI_SetState1(void) __asm__("FUN_00316000");
    s32 MemcardUI_SetState2(void) __asm__("FUN_00316010");
    s32 MemcardUI_OpenPage(void*) __asm__("FUN_00316028");
    s32 MemcardUI_OnSaveComplete(void) __asm__("FUN_003161c8");
    s32 MemcardUI_OnLoadComplete(void) __asm__("FUN_00316298");
    void MemcardUI_Cleanup(void) __asm__("FUN_00316368");
    s32 MemcardUI_ApplySlider(void*) __asm__("FUN_00316388");
    s32 MemcardUI_ResetOptions(void) __asm__("FUN_003163d8");
    bool MemcardUI_TestVibration(void*) __asm__("FUN_00316490");
    void FreeMemory(void*) __asm__("FUN_002bd1a8");
    void StlPoolFree(void*) __asm__("FUN_0046fcf0");
    void WritePowerUpStrings(PowerUpCommandSet* cmdSet, PowerUpCommand* cmd) __asm__("FUN_0030c538");
    void WritePowerUpEntries(PowerUpCommandSet* cmdSet, PowerUpCommand* cmd) __asm__("FUN_0030c5b8");
    void CreatePowerUpOverlay(s32 enable, s32 mode) __asm__("FUN_0030b3a0");
    void FUN_0030c230(s32, s32);
    void FUN_00312b98(s32, s32);
    s32 FUN_00310e90(u8*);
    void* CMenuManager_GetInstance(void) __asm__("FUN_00471400");
    void* CMenuManager_GetFocusPage(void*) __asm__("FUN_003b5ba8");
    void FUN_003b5bd8(void*, u32);
    void FrontendPage_ResetSelectionWidgets(void*) __asm__("FUN_003ce260");
    void* MenuPage_FindElement(void*, u8*) __asm__("FUN_003ce150");
    void FUN_003b8568(void*, u8);
    void ObjectInAreaCheckCommand(u8*, s32, u32*) __asm__("FUN_002589a8");
    void CRunningScript_CollectParameters(u8*, u8*, s32, s32*) __asm__("FUN_00254b90");
    void CMissionCleanup_AddEntityToList(u8*, s32, s32, u8*) __asm__("FUN_00253d80");
    void* CObject_Alloc(u32) __asm__("FUN_00131380");
    void* CObject_Construct(void*, s32, s32) __asm__("FUN_00130f40");
    void FUN_00180f70(s32, s32);
    void* CObjectPool_GetAt(void*, s32) __asm__("FUN_00471818");
    void* CPedPool_GetAt(void*, s32) __asm__("FUN_00471788");
    void CWorld_FindObjectsIntersectingAngledCollisionBox(f32, f32, f32, f32, const CBox*, const CMatrix*, const CVectorPad*,
                      s16*, s32, CEntity**, s32, s32, s32, s32, s32);
    CEntity* FUN_00132198(CObject*, CEntity*, CVector*, s32);
    void* AllocMemory(s32) __asm__("FUN_002bd148");
    UnkPowerUpB2D0* InitPowerUpOverlay(UnkPowerUpB2D0*, const void*, f32, f32) __asm__("FUN_0030b2d0");
    void PlacePhysicalRelativeToOtherPhysical(CPhysical*, CPhysical*, const CVector*) __asm__("FUN_00355f10");
    s32 StrLen(const void*) __asm__("FUN_0045d680");
    void String_Assign(void*, const void*, s32) __asm__("FUN_0046fe48");
    void FUN_0038e1f8(void*);
    void FUN_0030c798(u32*);
    s32 FloatToInt(f32) __asm__("FUN_0030c984");
    void WritePowerUpCommandSet(PowerUpCommandSet* cmdSet, u32 excluded, PowerUpCommand* cmd) __asm__("FUN_0030c6e0");
    void FUN_004710f8(void*, u32);
    s32 ParseIntStr(u32) __asm__("FUN_004605f0");
    void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
    void FUN_002af140(void*, s32);
    void ResetGameForRestart(void) __asm__("FUN_003bad28");
    void FUN_00132318(u8*);
    void CPickups_RemovePickUp(s32) __asm__("FUN_001de0b8");
    void FUN_0038e778(void*);
    void FUN_0038e368(void*, u32);
    void CRunningScript_StoreParameters(u8*, u8*, s32, s32*) __asm__("FUN_00254f70");
    void* RpAnimBlendClumpGetFirstAssociation(void*, s32) __asm__("FUN_00178828");
    void* RpAnimBlendGetNextAssociation(void*, s32) __asm__("FUN_00178868");
    void CMissionCleanup_RemoveEntityFromList(u8*, s32, s32, u8*, s32) __asm__("FUN_00253de0");
    void AddTargettableObject(u32, s32) __asm__("FUN_0023a6d0");
    u32 CVehiclePool_GetAt(void*, u32) __asm__("FUN_004717d0");
    void PlayFrontEndSound(void*, s32, s32) __asm__("FUN_002fa808");
    s32 FrontendPage_SetFocusedWidget(void*, u8*) __asm__("FUN_003ce1f8");
    void CleanUpThisObject(void*) __asm__("FUN_0025b1f8");
    void FUN_00356288(f32, f32, f32, void*);
    void SetFrictionMoveSpeed(CPhysical*, const CVectorPad*) __asm__("FUN_003562c0");
    s32 CGlass_HasGlassBeenShatteredAtCoors(f32, f32, f32) __asm__("FUN_00130280");
    s32 GetBikeEntryAnimId(CVehicle*, s32) __asm__("FUN_00346898");
    s32 FUN_003efd00(CVehicle*);
    void FUN_00154468(CVehicle*, s32);
    u8* FUN_0030b280(u8*, s32, s32);
    CVectorPad GetCarPathLinkCentrePosition(CCarPathLink* link) __asm__("FUN_00266bc0");
    void GetCarPathLinkDirection(CCarPathLink* link, s8* outX, s8* outY) __asm__("FUN_00266cf0");
    CVectorPad* FUN_00309ae0(f32 seatPosMult, CVectorPad* out, CVehicle* veh, s32 component, CPed* pPed, s32 arg);
    void FUN_003f1b80(CVehicle* bike, CVectorPad* out, CVectorPad* doorOffset, CVectorPad* doorPos);
    void FUN_0030c388(u8*, PowerUpCommand*);
    void FUN_0030be60(void*, void*, UnkPowerUpB418*, u8);
    bool FUN_0030bd98(void*, void*, UnkPowerUpB418*, UnkPowerUpB418*);
    void FUN_0030a468(CPed*, s32);
    void FUN_0030a150(CPed*, s32, s32);
    void CWorld_Add(CEntity*) __asm__("FUN_0018f8f8");
    void FUN_001b1b20(PowerUpBitWriter*, void*);
    void* FUN_0038e9f8(void*, PowerUpKey, void*);
    void* FUN_0038e928(void*, PowerUpKey);
    void* GetWeaponInfoForType(s32) __asm__("FUN_00407120");
    s32 CPool_GetObjectIndex(CPool*, void*) __asm__("FUN_00472e20");
    s32 FUN_00476098(void*, s32);
    void CWorld_Remove(CEntity*, s32) __asm__("FUN_0018fa50");
    void CWorld_RemoveReferencesToDeletedObject(CEntity*) __asm__("FUN_00196940");
    void FUN_001b1e58(PowerUpBitReader*, void*);
    CAnimBlendAssociation* CPed_GetVehicleAnim(CPed*) __asm__("FUN_00219438");
    void FUN_00214ad0(CPed*, CVectorPad*);
    void FUN_00406ef8(CVectorPad*, s32);
    f32 DispatchCollisionSoundStrength(void*, s32, f32) __asm__("FUN_003127e0");
    s32 RandomDisplacement(void*, u32) __asm__("FUN_002a7560");
    void FUN_00312b40(u8*, s32, CEntity**);
    s32 FUN_0034aa58(void*, void*);
    s32 FUN_002af668(void*);
    void FUN_003b6218(CMenuManager*);
    void CMenuManager_ReloadPages(CMenuManager*) __asm__("FUN_003b7938");
    s32 IsPedInControl(CPed*) __asm__("FUN_001fd9e0");
    void SetPedMoveSpeedRatio(f32, CPed*) __asm__("FUN_00218400");
    void SetPedState(CPed*, s32) __asm__("FUN_00219340");
    void SetCarInObjective(CPed*, CVehicle*) __asm__("FUN_00219688");
    void SetStoredState(CPed*) __asm__("FUN_00392e68");
    void FUN_003b6250(CMenuManager*);
    s32 IsPosInCurrentZone(void*) __asm__("FUN_0010d458");
    s32 CheckMissionZonePair(void*, s32, s32) __asm__("FUN_00258e60");
    f32 CWorld_FindGroundZForCoord(f32, f32) __asm__("FUN_00196778");
    void CTheScripts_ClearSpaceForMissionEntity(const CVectorPad*, CEntity*, u8*) __asm__("FUN_0025a428");
    u8 AddProjectile(f32, CEntity*, s32, const CVectorPad*, u32) __asm__("FUN_0017f008");
    u32 ComputeVolume(f32, f32, void*, u32) __asm__("FUN_002a7120");
    void AddSampleToRequestedQueue(void*, s32) __asm__("FUN_002a7658");
    u32 CalcScrapeCollisionVolume(cAudioManager*, PowerUpAudioEvent*) __asm__("FUN_00312560");
    void CPed_SetObjectiveTimer(CPed*, s32) __asm__("FUN_003bb3d8");
    void SetPedObjectiveWithTarget(CPed*, s32, CPed*) __asm__("FUN_003bb670");
    void* MemMoveBytes(void*, const void*, s32) __asm__("FUN_0045cebc");
    s32 FUN_002dbef0(void);
    s32 CPickups_GetActualPickupIndex(s32) __asm__("FUN_001e2ce0");
    void* HeapAlloc(void*, s32) __asm__("FUN_002bc730");
    void FUN_0038e350(void*);
    void FUN_0038f5c0(void*, void*, void*);
    void func_00473250(void);
    extern u8 DMAudio[] __asm__("D_00520D60");
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern s32 ScriptParams[] __asm__("D_0050DEF8");
    extern f32 D_0050DEFC;
    extern s32 D_0050DF08;
    extern s32 D_0050DF10;
    extern s32 D_0050DF14;
    extern s32 D_0050DF1C;
    extern u8 TheCamera[] __asm__("D_006F44D0");
    extern CPool* ms_pObjectPool __asm__("D_00487AA4");
    extern CPool* gDummyPool __asm__("D_00487AAC");
    extern void* ms_pPedPool __asm__("D_00487A94");
    extern UnkPowerUpB2D0* D_00520EE0;
    extern u8 D_004B5400[];
    extern u8 gEmptyString[] __asm__("D_004CD030");
    extern u8 D_0047FA50;
    extern u32 D_00490B60;
    extern u32 D_00490AA0;
    extern u32 D_00490B00;
    extern u32 D_00490B70;
    extern u8 gMemcardSlot __asm__("D_004818AC");
    extern void* gpMenuPrefs __asm__("D_0048F3D0");
    extern s32 D_00486DDC;
    extern f32 Wind __asm__("D_004CD2A4");
    extern s32 D_004883C0;
    extern void* ms_pVehiclePool __asm__("D_00487A98");
    extern u8 D_00520EE8;
    extern u8 D_00520EF0;
    extern u8 D_00520EF8;
    extern u8 D_004B5520[];
    extern u8 D_004B5530[];
    extern u8 D_004B5540[];
    extern u8 D_004B5570[];
    extern u8 gScriptCommandNames[] __asm__("D_0072A590");
    extern u8 D_007094E8[];
    extern PowerUpPickup CPickups_aPickUps[] __asm__("D_004EA740");
    extern u8 CTheScripts_MissionCleanUp[] __asm__("D_0050C970");
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern u8 gPlayers[] __asm__("D_004E4910");
    extern CProjectileInfo D_004E3460[32];
    extern u32 D_004883A8;
    extern f32 D_004883B0;
    extern f32 D_004883B4;
    extern u16 D_004883BC;
    extern u32 D_004B57C0[];
    extern CVectorPad D_00520F00[5];
    f32 NormalizeCollisionValue(f32 value, f32 minVal, f32 maxVal, f32 range) __asm__("FUN_00312b00");
    f32 GetCollisionSoundStrength(void* ctx, s32 type, f32 value) __asm__("func_00312820");
    s32 FUN_003132b0(void);
    s32 FUN_00313318(void);
    f32 Asin(f32) __asm__("FUN_0044a548");
    f32 CVectorAtan2(f32, f32) __asm__("FUN_0044a648");
    void SetField78B(CPed*) __asm__("FUN_00215150");
    void CPed_SetVehicleAnim(CPed*, void*) __asm__("FUN_00219418");
    s32 FUN_0047eed8(CVehicle*);
    void StopNonPartialAnims(CPed*) __asm__("FUN_001eff08");
    void CPickup_Collect(void*, void*, void*, s32, s32, s16) __asm__("FUN_001ded90");
    void* FindPlayerPed(void) __asm__("FUN_0024a430");
    s32 IsPowerupActive(CPed*) __asm__("FUN_002393a8");
    void CPlayerPed_Stub2394a8(CPed*, s32) __asm__("FUN_002394a8");
    void CPlayerPed_Stub2394b0(CPed*, s32) __asm__("FUN_002394b0");
    void CPlayerPed_Stub2394b8(CPed*, s32) __asm__("FUN_002394b8");
    void CPlayerPed_Stub23adb0(CPed*) __asm__("FUN_0023adb0");
    void StartFrenzyTimed(s32, s32) __asm__("FUN_002aa180");
    void* CText_Construct(void*) __asm__("FUN_003fb340");
    void* Text_Get(void*, const void*) __asm__("FUN_003fb1a8");
    void CMessages_AddBigMessage(void*, s32, s32) __asm__("FUN_003af508");
    s32 GetSampleInfoUnk08(u8*, u32) __asm__("FUN_0010df48");
    void FormatString(void*, const void*, ...) __asm__("FUN_0045f378");
    void FUN_0046f8c0(void*, const void*, s32);
    void LuaTaskError_ExecuteString(void*, void*) __asm__("FUN_00221c50");
    void* GetMainHeap(void) __asm__("FUN_002bb658");
    void HeapFree(void*, void*) __asm__("FUN_002bc9f8");
    void FUN_00473b68(void);
    void DirectlyEnqueueSample(void*, s32, s32, s32, s32, s32, u32, s32, s32) __asm__("FUN_002a9030");
    void CWorld_FindObjectsOfTypeInRange(f32, s32, f32*, s32, s16*, s32, void**, s32, s32) __asm__("FUN_00194ec8");
    void CWorld_FindObjectsOfTypeInRangeSectorList(f32, s32, void*, f32*, s32, s16*, s32, void**) __asm__("FUN_00195288");
    s32 CTheZones_GetLevelFromPosition(void*, void*) __asm__("FUN_00367880");
    void CTheScripts_AddToInvisibilitySwapArray(void*, s32, void*) __asm__("FUN_00256978");
    f32 FUN_001b56c0(void*, void*);
    void AddAudioCollisionEvent(PowerUpAudioEventTable*) __asm__("FUN_00311cb0");
    void ProcessImpactCollisionSound(cAudioManager*, PowerUpAudioEvent*) __asm__("FUN_00312070");
    void ProcessScrapeCollisionSound(cAudioManager*, PowerUpAudioEvent*, u32) __asm__("FUN_00312450");
    extern u8 D_004B5458[];
    extern u8 D_004B5460[];
    extern u8 D_004B5468[];
    extern u8 D_004B5470[];
    extern u8 D_004B5478[];
    extern u8 SampleManager[] __asm__("D_004CDA08");
    extern u8 AudioManager[] __asm__("D_00514A90");
    extern s32 D_0050DF04;
    extern u8 CTheScripts_UsedObjectArray[] __asm__("D_0072A990");
    extern u8* gWorldLists __asm__("D_0048646C");
    extern void* TheZones __asm__("D_00488C60");
    extern u8* gpModelIndices __asm__("D_0048A040");
    extern u8* gNetworkSession __asm__("D_006EDF34");
    extern void* gTextObject __asm__("D_0048A2A0");
    extern void* D_0048FB70;
    extern u8 D_006EE220;
}

// Apply the already-computed comparison flag to a script's AND/OR latch.
static inline void UpdatePowerUpCompareFlag(CRunningScript* script, bool flag) {
    if (script->m_nAndOrState == 0) {
        script->m_bCondResult = flag;
        return;
    }
    u16 state = script->m_nAndOrState;
    script->m_nAndOrState = state - 1;
    if (state < 9) {
        script->m_bCondResult = script->m_bCondResult && flag;
    } else {
        script->m_bCondResult = script->m_bCondResult ? 1 : (u8)flag;
        if (script->m_nAndOrState < 21) {
            script->m_nAndOrState = 0;
        }
    }
}

extern "C" {
    void FUN_00218750(CPed* ped);
    s32 FUN_00218758(CPed* ped);
    void FUN_00218788(CPed* ped, CVectorPad* outPos);
    void FUN_00218818(CPed* ped, CVectorPad* outPos);
    s32 FUN_00268880(f32 distLimit, CPathFind* paths, CVectorPad* pos, u8 type,
                     s32 ignoreDisabled, s32 ignoreBetweenLevels, s32 ignoreSelected,
                     s32 bWaterPath, s32 extra);
}

#ifdef NON_MATCHING
namespace {
    extern "C" {
        void SetPedNextPathNode(CPed* ped, CPathNode* node) __asm__("FUN_002186b0");
        void ClearNextPathNode(CPed* ped) __asm__("FUN_00218750");
        s32 HasNextPathNode(CPed* ped) __asm__("FUN_00218758");
        void GetNextPathNodeOffset(CPed* ped, CVectorPad* outOffset) __asm__("FUN_00218788");
        void GetNextPathNodePos(CPed* ped, CVectorPad* outPos) __asm__("FUN_00218818");
        void GetPedSeekPos(CVectorPad* outPos, CPed* ped) __asm__("FUN_002189e0");
        s32 FindNodeClosestToCoors(f32 distLimit, CPathFind* paths, CVectorPad* pos,
                                   u8 type, s32 ignoreDisabled, s32 ignoreBetweenLevels,
                                   s32 ignoreSelected, s32 bWaterPath, s32 extra) __asm__("FUN_00268880");
        s32 CWorld_GetIsLineOfSightClear(const CVectorPad* p1, const CVectorPad* p2,
                                  s32 buildings, s32 vehicles, s32 peds,
                                  s32 objects, s32 dummies, s32 doSeeThroughCheck) __asm__("FUN_0018fc88");
    }

    inline CPathNode* GetConnectedPathNode(const CPathNode* node, s32 linkIndex) {
        CPathFind* paths = gThePaths;
        const u16 nodeIdx = paths->m_connections[node->m_firstLink + linkIndex] & 0x3FFF;
        return &paths->m_pathNodes[nodeIdx];
    }

    inline void TestSeekCandidateNode(CPed* ped, CPathNode* candidate,
                                      CPathNode* firstHop, CPathNode* closestNode,
                                      f32& farDistX, f32& farDistY,
                                      f32& closeDistX, f32& closeDistY) {
        CVectorPad seekPos;
        GetPedSeekPos(&seekPos, ped);
        const CVectorPad candidatePos = candidate->GetPos();
        const f32 dx = seekPos.x - candidatePos.x;
        const f32 dy = seekPos.y - candidatePos.y;
        const f32 distSq = dx * dx + dy * dy;

        if (distSq < farDistX * farDistX + farDistY * farDistY) {
            if (distSq < closeDistX * closeDistX + closeDistY * closeDistY) {
                SetPedNextPathNode(ped, firstHop);
                farDistX = dx;
                farDistY = dy;
            } else {
                SetPedNextPathNode(ped, closestNode);
                closeDistX = dx;
                closeDistY = dy;
            }
        }
    }
}

s32 FindBestCoordsFromNodes(CPed* ped, CVectorPad* seekPos, CVectorPad* outPos) __asm__("FUN_00307900");

// Logic-verified against SLUS_215.90 (CPed::FindBestCoordsFromNodes).
// Searches up to four connected path-node hops from the nearest node to the
// ped and stores the first hop toward the closest reachable node.
s32 FindBestCoordsFromNodes(CPed* ped, CVectorPad* seekPos, CVectorPad* outPos) {
    (void)seekPos;

    if (HasNextPathNode(ped) != 0 || !ped->bUsePedNodeSeek) {
        return 0;
    }

    CPedModelInfo* modelInfo = static_cast<CPedModelInfo*>(CModelInfo::GetModelInfo(ped->m_nModelIndex));
    CVectorPad searchPos = ped->m_matrix.pos;
    const s32 closestNodeIdx = FindNodeClosestToCoors(999999.875f, gThePaths, &searchPos, 1,
                                                      0, 0, 0, 0,
                                                      modelInfo->m_pedStatType == 0x27 ? 1 : 0);

    CVectorPad losTarget;
    CVectorPad tmpSeekPos;
    GetPedSeekPos(&tmpSeekPos, ped);
    losTarget.x = tmpSeekPos.x;
    GetPedSeekPos(&tmpSeekPos, ped);
    losTarget.y = tmpSeekPos.y;
    GetPedSeekPos(&tmpSeekPos, ped);
    losTarget.z = tmpSeekPos.z + 1.0f;

    if (CWorld_GetIsLineOfSightClear(&ped->m_matrix.pos, &losTarget, 1, 0, 0, 1, 0, 0) != 0) {
        return 0;
    }

    CPathNode* closestNode = &gThePaths->m_pathNodes[closestNodeIdx];
    ClearNextPathNode(ped);

    CVectorPad pedSeekPos;
    GetPedSeekPos(&pedSeekPos, ped);
    const f32 baseDistX = pedSeekPos.x - ped->m_matrix.pos.x;
    const f32 baseDistY = pedSeekPos.y - ped->m_matrix.pos.y;

    f32 farDistX = baseDistX;
    f32 farDistY = baseDistY;

    CVectorPad closestSeekPos;
    GetPedSeekPos(&closestSeekPos, ped);
    const CVectorPad closestNodePos = closestNode->GetPos();
    f32 closeDistX = closestSeekPos.x - closestNodePos.x;
    f32 closeDistY = closestSeekPos.y - closestNodePos.y;

    const s32 numLinks0 = static_cast<s32>(closestNode->NumLinks());
    for (s32 link0 = 0; link0 < numLinks0; link0++) {
        CPathNode* hop1 = GetConnectedPathNode(closestNode, link0);
        if (hop1 == NULL) {
            continue;
        }
        TestSeekCandidateNode(ped, hop1, hop1, closestNode,
                              farDistX, farDistY, closeDistX, closeDistY);

        const s32 numLinks1 = static_cast<s32>(hop1->NumLinks());
        for (s32 link1 = 0; link1 < numLinks1; link1++) {
            CPathNode* hop2 = GetConnectedPathNode(hop1, link1);
            if (hop2 == NULL || hop2 == closestNode) {
                continue;
            }
            TestSeekCandidateNode(ped, hop2, hop1, closestNode,
                                  farDistX, farDistY, closeDistX, closeDistY);

            const s32 numLinks2 = static_cast<s32>(hop2->NumLinks());
            for (s32 link2 = 0; link2 < numLinks2; link2++) {
                CPathNode* hop3 = GetConnectedPathNode(hop2, link2);
                if (hop3 == NULL || hop3 == hop1) {
                    continue;
                }
                TestSeekCandidateNode(ped, hop3, hop1, closestNode,
                                      farDistX, farDistY, closeDistX, closeDistY);

                const s32 numLinks3 = static_cast<s32>(hop3->NumLinks());
                for (s32 link3 = 0; link3 < numLinks3; link3++) {
                    CPathNode* hop4 = GetConnectedPathNode(hop3, link3);
                    if (hop4 == NULL || hop4 == hop2) {
                        continue;
                    }
                    TestSeekCandidateNode(ped, hop4, hop1, closestNode,
                                          farDistX, farDistY, closeDistX, closeDistY);
                }
            }
        }
    }

    if (HasNextPathNode(ped) != 0) {
        CVectorPad foundOffset;
        GetNextPathNodeOffset(ped, &foundOffset);
        if (foundOffset.x * foundOffset.x + foundOffset.y * foundOffset.y <
            baseDistX * baseDistX + baseDistY * baseDistY) {
            GetNextPathNodePos(ped, outPos);
            return 1;
        }
        ClearNextPathNode(ped);
    }

    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00307900);
#endif

#ifdef NON_MATCHING
namespace {
    extern "C" {
        u32 GetRandomNumber(void) __asm__("FUN_00408058");
        s64 Mul64(u32 seed, s32 range) __asm__("FUN_00443bc8");
        void ClearDuck(CPed* ped, s32 arg) __asm__("FUN_0030a468");
        void SetDuck(CPed* ped, s32 time, s32 force) __asm__("FUN_0030a150");
        CEntity* GetSeekTarget(CPed* ped) __asm__("FUN_00218990");
        void CPed_SetTaskTargetEntity(CPed* ped, CEntity* target) __asm__("FUN_00218478");
        void SetPedSeekPos(CPed* ped, CVectorPad* pos) __asm__("FUN_00218500");
        void CEntity_RegisterReference(CEntity* entity, CEntity** ref) __asm__("FUN_0036d480");
        void SetAimFlag(CPed* ped, CEntity* target) __asm__("FUN_001f1358");
        void SetSeek(f32 radius, CPed* ped, CVectorPad* pos) __asm__("FUN_00203e90");
        void ClearPointGunAt(CPed* ped) __asm__("FUN_001d0820");
        void FindObjectsInRange(f32 radius, CVectorPad* pos, s32 ignoreTemp, s16* outCount,
                                s32 maxCount, CEntity** outEntities, s32 buildings,
                                s32 vehicles, s32 peds) __asm__("FUN_00194858");
        s32 TestSphereAgainstWorld(f32 radius, CVectorPad* pos, CEntity* ignoreEntity,
                                   s32 buildings, s32 vehicles, s32 peds, s32 objects,
                                   s32 dummies, s32 checkSeeThrough) __asm__("FUN_00197908");
        void SetCarInObjective(CPed* ped, CVehicle* veh) __asm__("FUN_00219688");
        s32 PedSeek(CPed* ped) __asm__("FUN_00204c40");
        void CPed_ResetPedState(CPed* ped) __asm__("FUN_00201ef0");
    }

    inline s32 GetRandomRangeOffset(s32 range) {
        return static_cast<s32>((Mul64(GetRandomNumber(), range) << 1) >> 32);
    }

    inline void SetMoveAnim(CPed* ped, s32 arg) {
        typedef void (*SetMoveAnimFn)(CPed*, s32);
        reinterpret_cast<SetMoveAnimFn*>(ped->m_vtable)[0x80 / 4](ped, arg);
    }
}

s32 DuckAndCover(CPed* ped) __asm__("FUN_003087b8");

// Logic-verified against SLUS_215.90 (CPed::DuckAndCover).
s32 DuckAndCover(CPed* ped) {
    CPed* target = ped->m_pedInObjective;
    if (target == NULL) {
        return 0;
    }
    if (m_snTimeInMilliseconds <= ped->m_duckAndCoverTimer) {
        return 0;
    }

    if (ped->bKindaStayInSamePlace) {
        if (ped->m_leaveCarTimer < m_snTimeInMilliseconds) {
            if (ped->bIsDucking) {
                ClearDuck(ped, 1);
            }
            ped->m_headingRate = 10.0f;
            ped->bCrouchWhenShooting = 0;
            ped->bDuckAndCover = 0;
            const u32 now = m_snTimeInMilliseconds;
            const s32 delay = GetRandomRangeOffset(4000);
            ped->m_duckAndCoverTimer = now + static_cast<u32>(delay) + 9000;

            CEntity* seekTarget = GetSeekTarget(ped);
            if (seekTarget == NULL) {
                return 0;
            }
            if (GetSeekTarget(ped)->IsVehicle()) {
                static_cast<CVehicle*>(GetSeekTarget(ped))->m_numPedsUseItAsCover--;
            }
            return 0;
        }

        if (ped->m_pSeekTarget == NULL || ped->m_pSeekTarget != static_cast<CEntity*>(target)) {
            ped->m_pSeekTarget = static_cast<CEntity*>(target);
            CEntity_RegisterReference(target, &ped->m_pSeekTarget);
        }
        if (!ped->bIsAimingGun) {
            SetAimFlag(ped, target);
            return 0;
        }
        return 0;
    }

    s16 vehicleCount = 0;
    CEntity* vehicles[8];
    bool justDucked = false;
    f32 bestDistSq = 225.0f;
    CVehicle* bestVehicle = NULL;

    if (ped->bIsDucking) {
        ClearDuck(ped, 1);
    }
    ped->bCrouchWhenShooting = 0;

    bool duckingWithoutVeh = false;
    if (ped->m_leaveCarTimer < m_snTimeInMilliseconds) {
        CPlayerPedData* targetData = target->m_pPlayerData;

        for (s32 i = 0; i < 6; i++) {
            CPlayerPedDataSlot* slot = &targetData->m_aSlots[i];
            if (slot->m_pEntity == static_cast<CEntity*>(ped)) {
                CVectorPad seekPos;
                GetPedSeekPos(&seekPos, ped);
                duckingWithoutVeh = true;
                if (!(seekPos == slot->m_vecPos)) {
                    CVectorPad slotPos = slot->m_vecPos;
                    SetSeek(1.0f, ped, &slotPos);
                    if ((slot->m_nFlags & 1) == 0) {
                        ped->bCrouchWhenShooting = 0;
                    } else {
                        const s32 rnd = GetRandomRangeOffset(100);
                        ped->bCrouchWhenShooting = (rnd < 15) ? 1 : 0;
                    }
                    ped->m_attackTimer = m_snTimeInMilliseconds + 1000;
                    ped->bDuckAndCover = 1;
                }
                break;
            }
        }

        if (!duckingWithoutVeh) {
            for (s32 i = 0; i < 6; i++) {
                CPlayerPedDataSlot* slot = &targetData->m_aSlots[i];
                if (slot->m_pEntity == NULL && slot->m_vecPos.x != 0.0f) {
                    slot->m_pEntity = static_cast<CEntity*>(ped);
                    if ((slot->m_nFlags & 1) == 0) {
                        ped->bCrouchWhenShooting = 0;
                    } else {
                        const s32 rnd = GetRandomRangeOffset(100);
                        ped->bCrouchWhenShooting = (rnd < 25) ? 1 : 0;
                    }
                    justDucked = true;
                    duckingWithoutVeh = true;
                    CVectorPad slotPos = slot->m_vecPos;
                    SetSeek(1.0f, ped, &slotPos);
                    ped->m_headingRate = 15.0f;
                    ClearPointGunAt(ped);
                    ped->bIsRunning = 1;
                    ped->bDuckAndCover = 1;
                    ped->m_leaveCarTimer = m_snTimeInMilliseconds + 500;
                    break;
                }
            }

            if (!duckingWithoutVeh) {
                CVectorPad searchPos = ped->m_matrix.pos;
                FindObjectsInRange(15.0f, &searchPos, 1, &vehicleCount, 6, vehicles, 0, 1, 0);
            }
        }

        if (vehicleCount > 0) {
            const CVectorPad myPos = ped->m_matrix.pos;
            for (s32 i = 0; i < static_cast<s32>(vehicleCount); i++) {
                CVehicle* veh = static_cast<CVehicle*>(vehicles[i]);
                if (veh->m_vehType == 0 &&
                    veh->m_vecFrictionMoveSpeed.Magnitude() <= 0.02f &&
                    !veh->m_bIsVan && !veh->m_bIsBus && !veh->m_bIsBig &&
                    veh->m_numPedsUseItAsCover < 3) {
                    const f32 distSq = (myPos - veh->m_matrix.pos).MagnitudeSqr();
                    if (distSq < bestDistSq) {
                        bestDistSq = distSq;
                        bestVehicle = veh;
                    }
                }
            }
        }
    }

    if (bestVehicle == NULL) {
        if (!duckingWithoutVeh) {
            ped->bDuckAndCover = 0;
        }
    } else {
        CAutomobile* vehicle = static_cast<CAutomobile*>(bestVehicle);
        CVectorPad doorPos1;
        CVectorPad doorPos2;
        vehicle->GetComponentWorldPosition(2, doorPos1);
        vehicle->GetComponentWorldPosition(5, doorPos2);

        CVectorPad midPos;
        midPos.x = (doorPos1.x + doorPos2.x) * 0.5f;
        midPos.y = (doorPos1.y + doorPos2.y) * 0.5f;
        midPos.z = (doorPos1.z + doorPos2.z) * 0.5f;
        midPos.pad = vehicle->m_matrix.pos.pad;

        f32 sideY;
        if (vehicle->m_numPedsUseItAsCover == 1) {
            sideY = 0.5f;
        } else if (vehicle->m_numPedsUseItAsCover == 2) {
            sideY = -0.5f;
        } else {
            sideY = 0.0f;
        }

        CVectorPad rightOffset(1.5f, sideY, 0.0f);
        CVectorPad leftOffset(-1.5f, sideY, 0.0f);
        rightOffset.pad = midPos.pad;
        leftOffset.pad = midPos.pad;

        CObjectPlaceable placeable;
        placeable.m_matrix = vehicle->m_matrix;
        placeable.m_pMatrix = NULL;
        placeable.m_bOwnsMatrix = 0;

        const CVectorPad rightPos = placeable.m_matrix * rightOffset;
        const CVectorPad leftPos = placeable.m_matrix * leftOffset;
        const CVectorPad targetPos = target->m_matrix.pos;
        const f32 distRightSq = (targetPos - rightPos).MagnitudeSqr();
        const f32 distLeftSq = (targetPos - leftPos).MagnitudeSqr();
        CVectorPad duckPos = (distLeftSq < distRightSq) ? rightPos : leftPos;

        if (TestSphereAgainstWorld(0.5f, &duckPos, NULL, 1, 1, 1, 0, 0, 0) == 0) {
            const u32 now = m_snTimeInMilliseconds;
            const s32 delay = GetRandomRangeOffset(5000);
            ped->m_duckAndCoverTimer = now + static_cast<u32>(delay) + 10000;
            ped->bDuckAndCover = 0;
        } else {
            justDucked = true;
            CVectorPad movePos = duckPos;
            SetSeek(1.0f, ped, &movePos);
            ped->m_headingRate = 15.0f;
            ped->bIsRunning = 1;
            ped->bDuckAndCover = 1;
            ped->m_leaveCarTimer = m_snTimeInMilliseconds + 500;
            if (vehicle->m_bIsLawEnforcer) {
                SetCarInObjective(ped, vehicle);
            }
            CPed_SetTaskTargetEntity(ped, vehicle);
            ClearPointGunAt(ped);
        }
    }

    if (!justDucked && !ped->bDuckAndCover) {
        return 0;
    }

    if (PedSeek(ped) == 0) {
        if (ped->m_nMoveState == CPed::PEDMOVE_STILL) {
            ped->bDuckAndCover = 0;
            return 0;
        }
        return 1;
    }

    CVectorPad zeroPos(0.0f, 0.0f, 0.0f);
    zeroPos.pad = 0.0f;
    ped->bDuckAndCover = 0;
    ped->bKindaStayInSamePlace = 1;
    SetPedSeekPos(ped, &zeroPos);

    CEntity* seekTarget = GetSeekTarget(ped);
    if (seekTarget != NULL && GetSeekTarget(ped)->IsVehicle()) {
        static_cast<CVehicle*>(GetSeekTarget(ped))->m_numPedsUseItAsCover++;
    }

    CPed_ResetPedState(ped);
    ped->SetMoveState(CPed::PEDMOVE_STILL);
    SetMoveAnim(ped, 0);

    if (ped->m_pSeekTarget != static_cast<CEntity*>(target)) {
        ped->m_pSeekTarget = static_cast<CEntity*>(target);
        if (target != NULL) {
            CEntity_RegisterReference(target, &ped->m_pSeekTarget);
        }
    }

    const u32 now = m_snTimeInMilliseconds;
    s32 delay = GetRandomRangeOffset(3000);
    ped->bCrouchWhenShooting = 1;
    ped->m_leaveCarTimer = now + static_cast<u32>(delay) + 3000;
    delay = GetRandomRangeOffset(3000);
    SetDuck(ped, delay + 2000, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003087b8);
#endif

#ifdef NON_MATCHING
namespace {
    extern "C" {
        s32 GetVehicleSubType(CVehicle* veh) __asm__("FUN_0047eed8");
        void AdjustBikeSeatPos(CPed* ped, CVectorPad* seatPos) __asm__("FUN_00214ad0");
        f32* GetAnimOffset(u8* table, s32 animType, s32 animId) __asm__("FUN_0030b280");
        CAnimBlendAssociation* CPed_GetVehicleAnim(CPed* ped) __asm__("FUN_00219438");
        s32 GetBikeEntryAnimId(CVehicle* veh, s32 arg) __asm__("FUN_00346898");
        void GetCorrectedWorldDoorPosition(CVehicle* bike, CVectorPad* out,
                                           CVectorPad* doorOffset, CVectorPad* doorPos) __asm__("FUN_003f1b80");
        CVectorPad* GetLocalPositionToOpenCarDoor(f32 seatPosMult, CVectorPad* out, CVehicle* veh,
                                                  s32 component, CPed* ped, s32 arg) __asm__("FUN_00309ae0");
    }

    inline s32 GetBikeAnimType(CVehicle* veh) {
        typedef s32 (*GetBikeAnimTypeFn)(CVehicle*);
        return reinterpret_cast<GetBikeAnimTypeFn*>(veh->m_vtable)[0xC0 / 4](veh);
    }

    inline bool IsBikeLikeVehicle(CVehicle* veh) {
        if (GetVehicleSubType(veh) == 6) {
            return true;
        }
        if (GetVehicleSubType(veh) == 8) {
            return true;
        }
        if (GetVehicleSubType(veh) == 9) {
            return true;
        }
        return GetVehicleSubType(veh) == 2;
    }
}

CVectorPad GetPositionToOpenCarDoor(CVehicle* vehicle, s32 component, f32 seatPosMult, CPed* ped) __asm__("FUN_003095d8");

// Logic-verified against SLUS_215.90 (CPed::GetPositionToOpenCarDoor).
CVectorPad GetPositionToOpenCarDoor(CVehicle* vehicle, s32 component, f32 seatPosMult, CPed* ped) {
    CObjectPlaceable placeable;
    placeable.m_matrix = vehicle->m_matrix;
    placeable.m_pMatrix = NULL;
    placeable.m_bOwnsMatrix = 0;

    CVectorPad result;
    if (IsBikeLikeVehicle(vehicle)) {
        CVehicleModelInfo* modelInfo = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(vehicle->m_nModelIndex));
        CVectorPad doorPos = modelInfo->GetFrontSeatPosn();
        if (ped != NULL) {
            AdjustBikeSeatPos(ped, &doorPos);
        }
        if (component == CAR_WINDSCREEN) {
            const f32* animOffset = GetAnimOffset(reinterpret_cast<u8*>(D_004883A8), 5, 0xC4);
            CVectorPad localPos;
            localPos.x = doorPos.x + animOffset[0];
            localPos.y = doorPos.y + animOffset[1];
            localPos.z = doorPos.z + animOffset[2];
            localPos.pad = animOffset[3];
            result = vehicle->m_matrix * localPos;
            result.pad = localPos.pad;
        } else {
            const s32 animType = GetBikeAnimType(vehicle);
            s32 animId;
            if (animType == 5 && ped != NULL && CPed_GetVehicleAnim(ped) != NULL &&
                CPed_GetVehicleAnim(ped)->m_nAnimId == 0xC6) {
                animId = 0xC7;
            } else {
                animId = GetBikeEntryAnimId(vehicle, 1);
            }

            const f32* animOffset = GetAnimOffset(reinterpret_cast<u8*>(D_004883A8), animType, animId);
            CVectorPad doorOffset;
            doorOffset.x = animOffset[0];
            doorOffset.y = animOffset[1];
            doorOffset.z = animOffset[2];
            doorOffset.pad = animOffset[3];
            const tHandlingData* handling = static_cast<tHandlingData*>(vehicle->m_pHandlingData);
            doorOffset.x += seatPosMult * handling->m_fSeatOffsetDistance;
            if (component == CAR_DOOR_LR || component == CAR_DOOR_RR) {
                doorPos = modelInfo->m_positions[5];
            }
            if (component == CAR_DOOR_LF || component == CAR_DOOR_LR) {
                doorOffset.x = -doorOffset.x;
            }
            GetCorrectedWorldDoorPosition(vehicle, &result, &doorOffset, &doorPos);
        }
    } else {
        CVectorPad localPos;
        GetLocalPositionToOpenCarDoor(seatPosMult, &localPos, vehicle, component, ped, 0);
        result = placeable.m_matrix * localPos;
        result.pad = localPos.pad;
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003095d8);
#endif

#ifdef NON_MATCHING
namespace {
    extern "C" {
        s32 IsVehicleSpecialDoor(CVehicle* veh) __asm__("FUN_003efd00");
        void AdjustBikeSeatPosForDoor(CPed* ped, CVectorPad* seatPos) __asm__("FUN_00214ad0");
        f32* GetDoorAnimOffset(u8* table, s32 animType, s32 animId) __asm__("FUN_0030b280");
        s32 GetBikeEntryAnimId(CVehicle* veh, s32 arg) __asm__("FUN_00346898");
    }

    inline s32 GetVehicleAnimType(CVehicle* veh) {
        typedef s32 (*GetVehicleAnimTypeFn)(CVehicle*);
        return reinterpret_cast<GetVehicleAnimTypeFn*>(veh->m_vtable)[0xC0 / 4](veh);
    }
}

CVectorPad* GetLocalPositionToOpenCarDoor(f32 seatPosMult, CVectorPad* out, CVehicle* veh,
                                          s32 component, CPed* ped, s32 returnLocal) __asm__("FUN_00309ae0");

// Logic-verified against SLUS_215.90 (CPed::GetLocalPositionToOpenCarDoor).
CVectorPad* GetLocalPositionToOpenCarDoor(f32 seatPosMult, CVectorPad* out, CVehicle* veh,
                                          s32 component, CPed* ped, s32 returnLocal) {
    CVehicleModelInfo* modelInfo = (veh->m_nModelIndex < CModelInfo::ms_numModelInfos)
        ? reinterpret_cast<CVehicleModelInfo*>(CModelInfo::ms_modelInfoPtrs[veh->m_nModelIndex])
        : NULL;

    if (veh->m_vehType == 6) {
        CVectorPad doorPos = modelInfo->GetFrontSeatPosn();
        if (ped != NULL) {
            AdjustBikeSeatPosForDoor(ped, &doorPos);
        }

        CVectorPad localPos;
        if (component == CAR_WINDSCREEN) {
            f32* animOffset = GetDoorAnimOffset(reinterpret_cast<u8*>(D_004883A8), 5, 0xC4);
            localPos.x = doorPos.x + animOffset[0];
            localPos.y = doorPos.y + animOffset[1];
            localPos.z = doorPos.z + animOffset[2];
            localPos.pad = animOffset[3];
        } else {
            s32 animType = GetVehicleAnimType(veh);
            s32 animId = GetBikeEntryAnimId(veh, 1);
            f32* animOffset = GetDoorAnimOffset(reinterpret_cast<u8*>(D_004883A8), animType, animId);
            CVectorPad doorOffset;
            doorOffset.x = animOffset[0];
            doorOffset.y = animOffset[1];
            doorOffset.z = animOffset[2];
            doorOffset.pad = animOffset[3];
            tHandlingData* handling = static_cast<tHandlingData*>(veh->m_pHandlingData);
            doorOffset.x += seatPosMult * handling->m_fSeatOffsetDistance;
            if (component == CAR_DOOR_LR || component == CAR_DOOR_RR) {
                doorPos = modelInfo->m_positions[5];
            }
            if (component == CAR_DOOR_LF || component == CAR_DOOR_LR) {
                doorOffset.x = -doorOffset.x;
            }
            localPos.x = doorPos.x + doorOffset.x;
            localPos.y = doorPos.y + doorOffset.y;
            localPos.z = doorPos.z + doorOffset.z;
            localPos.pad = doorPos.pad;
        }

        if (returnLocal != 0) {
            *out = localPos;
            return out;
        }
        CVectorPad result = veh->m_matrix * localPos;
        result.pad = localPos.pad;
        *out = result;
        return out;
    }

    f32 seatOffset = seatPosMult;
    s32 group = 0;
    s32 animId = 0;
    bool isVanRearDoor = false;
    if (veh->m_bIsVan && (component == CAR_DOOR_LR || component == CAR_DOOR_RR)) {
        group = 1;
        animId = 0xAF;
        seatOffset = 0.0f;
        isVanRearDoor = true;
    }
    if (!isVanRearDoor) {
        tHandlingData* handling = static_cast<tHandlingData*>(veh->m_pHandlingData);
        seatOffset = seatPosMult * handling->m_fSeatOffsetDistance;
        group = 0;
        if (veh->m_bLowVehicle) {
            animId = 0x48;
        } else if (IsVehicleSpecialDoor(veh) != 0) {
            animId = 0x4E;
        } else {
            animId = 0x47;
        }
    }

    f32* animOffset = GetDoorAnimOffset(reinterpret_cast<u8*>(D_004883A8), group, animId);
    CVectorPad doorOffset;
    doorOffset.x = animOffset[0];
    doorOffset.y = animOffset[1];
    doorOffset.z = animOffset[2];
    doorOffset.pad = animOffset[3];

    CVectorPad doorPos;
    if (component == CAR_DOOR_RR) {
        doorPos = modelInfo->m_positions[5];
        doorPos.x = doorPos.x + seatOffset;
        doorOffset.x = -doorOffset.x;
    } else if (component == CAR_DOOR_LF) {
        doorPos = modelInfo->GetFrontSeatPosn();
        doorPos.x = -(doorPos.x + seatOffset);
    } else if (component == CAR_DOOR_RF) {
        doorPos = modelInfo->GetFrontSeatPosn();
        doorPos.x = doorPos.x + seatOffset;
        doorOffset.x = -doorOffset.x;
    } else if (component == CAR_DOOR_LR) {
        doorPos = modelInfo->m_positions[5];
        doorPos.x = -(doorPos.x + seatOffset);
    } else {
        doorPos = modelInfo->GetFrontSeatPosn();
        doorOffset.x = 0.0f;
        doorOffset.y = 0.0f;
        doorOffset.z = 0.0f;
    }

    CVectorPad result;
    result.x = doorPos.x - doorOffset.x;
    result.y = doorPos.y - doorOffset.y;
    result.z = doorPos.z - doorOffset.z;
    result.pad = doorPos.pad;
    *out = result;
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00309ae0);
#endif

#ifdef NON_MATCHING
namespace {
    extern "C" {
        CAnimBlendAssociation* CPed_GetAnimAssociation(CPed* ped, RwObject* rwObj, s32 animId) __asm__("FUN_002159a8");
        CAnimBlendAssociation* BlendPedAnimation(f32 delta, CPed* ped, RwObject* rwObj, s32 group, s32 animId) __asm__("FUN_00215868");
        void ClearPedDuck(CPed* ped, s32 clearDuckTimer) __asm__("FUN_0030a468");
        void* GetWeaponInfoForType(s32 weaponType) __asm__("FUN_00407120");
        s32 WeaponInfoHasFlag(void* weaponInfo, s32 flag) __asm__("FUN_00476098");
    }
}

void SetDuck(CPed* ped, s32 duration, s32 refresh) __asm__("FUN_0030a150");

// Logic-verified against SLUS_215.90 (CPed::SetDuck).
void SetDuck(CPed* ped, s32 duration, s32 refresh) {
    if (duration == -1) {
        CAnimBlendAssociation* anim = CPed_GetAnimAssociation(ped, ped->m_pRwObject, 0x99);
        if (anim != NULL && anim->m_fBlendDelta >= 0.0f) {
            return;
        }
        CAnimBlendAssociation* anim2 = BlendPedAnimation(2.0f, ped, ped->m_pRwObject, 0, 0x9b);
        anim2->m_nFlags &= ~ASSOC_FADEOUTWHENDONE;
        ped->m_duckTimer = static_cast<u32>(duration);
        ped->m_nPedFlags0 |= 0x200000000000ULL;
    } else if ((ped->m_nPedFlags0 & 0x200000000000ULL) == 0) {
        if (ped->m_duckTimer < m_snTimeInMilliseconds || refresh != 0) {
            if ((ped->m_nPedFlags0 & 0x100000000000ULL) == 0) {
                CAnimBlendAssociation* anim = CPed_GetAnimAssociation(ped, ped->m_pRwObject, 0x99);
                if (anim != NULL && anim->m_fBlendDelta >= 0.0f) {
                    return;
                }
                BlendPedAnimation(2.0f, ped, ped->m_pRwObject, 0, 0x99);
            } else {
                CAnimBlendAssociation* anim = BlendPedAnimation(2.0f, ped, ped->m_pRwObject, 0, 0x9b);
                anim->m_nFlags &= ~ASSOC_FADEOUTWHENDONE;
            }
            ped->m_nPedFlags0 |= 0x200000000000ULL;
            ped->m_duckTimer = m_snTimeInMilliseconds + static_cast<u32>(duration);
        }
    } else if (refresh != 0 && ped->m_duckTimer < m_snTimeInMilliseconds + static_cast<u32>(duration)) {
        ped->m_duckTimer = m_snTimeInMilliseconds + static_cast<u32>(duration);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030a150);
#endif

#ifdef NON_MATCHING
void ProcessDuck(CPed* ped) __asm__("FUN_0030a318");

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void ProcessDuck(CPed* ped) {
    if (ped->m_duckTimer != 0xffffffffu && ped->m_duckTimer < m_snTimeInMilliseconds) {
        ClearPedDuck(ped, 0);
        return;
    }
    if ((ped->m_nPedFlags0 & 0x300000000000ULL) != 0x300000000000ULL) {
        return;
    }

    void* weaponInfo = GetWeaponInfoForType(ped->m_Weapons[ped->m_nActiveWeaponSlot].m_eWeaponType);
    if (CPed_GetAnimAssociation(ped, ped->m_pRwObject, 0x9b) != NULL) {
        return;
    }

    bool found = false;
    if (WeaponInfoHasFlag(weaponInfo, 0x20000) != 0) {
        s32 animId = WeaponInfoHasFlag(weaponInfo, 0x20000) != 0 ? 0xd7 : 0;
        if (CPed_GetAnimAssociation(ped, ped->m_pRwObject, animId) != NULL) {
            found = true;
        }
    }
    if (!found) {
        if (WeaponInfoHasFlag(weaponInfo, 0x8000) != 0) {
            s32 animId = WeaponInfoHasFlag(weaponInfo, 0x8000) != 0 ? 0xd9 : 0;
            if (CPed_GetAnimAssociation(ped, ped->m_pRwObject, animId) != NULL) {
                found = true;
            }
        }
        if (!found) {
            ped->bIsDucking = false;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030a318);
#endif

#ifdef NON_MATCHING
void ClearDuck(CPed* ped, s32 clearDuckTimer) __asm__("FUN_0030a468");

// Logic-verified against SLUS_215.90 (CPed::ClearDuck)
void ClearDuck(CPed* ped, s32 clearDuckTimer) {
    CAnimBlendAssociation* anim = CPed_GetAnimAssociation(ped, ped->m_pRwObject, 0x99);
    if (anim == NULL) {
        anim = CPed_GetAnimAssociation(ped, ped->m_pRwObject, 0x9a);
        if (anim == NULL) {
            anim = CPed_GetAnimAssociation(ped, ped->m_pRwObject, 0x9b);
        }
    }
    if (anim != NULL) {
        anim->m_fBlendDelta = -1000.0f;
        anim->m_nFlags |= ASSOC_DELETEFADEDOUT;
    }
    ped->bIsDucking = false;
    if (clearDuckTimer != 0) {
        ped->m_duckTimer = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030a468);
#endif

#ifdef NON_MATCHING
void SetGroupAttackTarget(CPed* ped, CEntity* entity) __asm__("FUN_0030a520");

// Logic-verified against SLUS_215.90
void SetGroupAttackTarget(CPed* ped, CEntity* entity) {
    if (ped->m_objective == 8 || ped->m_objective == 9) {
        return;
    }

    CPed* target;
    u32 entityType = static_cast<u32>(entity->m_nFlags1_3);
    if (entityType == 3) {
        target = static_cast<CPed*>(entity);
    } else if (entityType == 2) {
        CVehicle* veh = static_cast<CVehicle*>(entity);
        target = static_cast<CPed*>(veh->m_pDriver);
        if (target == NULL) {
            return;
        }
    } else {
        return;
    }

    if (target->m_nPedType == PEDTYPE_COP) {
        return;
    }
    if (ped->m_nNumNearPeds == 0) {
        return;
    }

    for (s32 i = 0; i < static_cast<s32>(ped->m_nNumNearPeds); i++) {
        CPed* nearPed = ped->m_apNearPeds[i];
        if (nearPed == ped) {
            continue;
        }
        if (nearPed->m_leader == NULL || nearPed->m_leader != ped) {
            continue;
        }
        CPedStats* stats = static_cast<CPedStats*>(nearPed->m_pedStats);
        if (stats->m_fear < stats->m_temper) {
            SetPedObjectiveWithTarget(nearPed, 8, target);
            CPed_SetObjectiveTimer(nearPed, 30000);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030a520);
#endif

#ifdef NON_MATCHING
void FinishExitVehicleCB(CAnimBlendAssociation* assoc, CPed* ped) __asm__("FUN_0030a628");

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void FinishExitVehicleCB(CAnimBlendAssociation* assoc, CPed* ped) {
    CVehicle* veh = ped->m_pMyVehicle;
    if (assoc != NULL) {
        assoc->m_fBlendDelta = -1000.0f;
    }
    if (veh != NULL) {
        tHandlingData* handling = static_cast<tHandlingData*>(veh->m_pHandlingData);
        if (!handling->m_bNoDoors) {
            s32 animId = veh->m_bLowVehicle ? 0x4C : 0x4B;
            typedef void (*VehDoorAnimFn)(f32, void*, s32, s32);
            reinterpret_cast<VehDoorAnimFn*>(veh->m_vtable)[0x8C / 4](1.0f, veh, 10, animId);
        }
        veh->m_nDoorOpenFlags &= ~1;
        if (static_cast<CAutomobile*>(veh)->m_damageManager.GetDoorStatus(2) == 2) {
            FUN_00154468(veh, 2);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030a628);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void StartPedEnteringVehicleAsDriver(CPed* ped, CVehicle* vehicle) __asm__("FUN_0030a700");
extern "C" void StartPedEnteringVehicleAsDriver(CPed* ped, CVehicle* vehicle) {
    if (IsPedInControl(ped) != 0 &&
        ped->m_nPedState != 0x19 &&
        vehicle->m_pDriver == NULL) {
        SetStoredState(ped);
        SetCarInObjective(ped, vehicle);
        if (vehicle == NULL || vehicle->m_nModelIndex != 0xfa) {
            SetPedMoveSpeedRatio(0.5f, ped);
        } else {
            CEntity* surface = ped->m_pCurrentPhysSurface;
            f32 dist = 3.0f;
            if (surface != NULL && surface->m_nModelIndex == 0xfa) {
                dist = 7.0f;
            }
            SetPedMoveSpeedRatio(dist, ped);
        }
        SetPedState(ped, 0x19);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030a700);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void ProcessEnterCarAsDriver(CPed* ped) __asm__("FUN_0030a7d0");
extern "C" void ProcessEnterCarAsDriver(CPed* ped) {
    CVehicle* veh = ped->m_carInObjective;
    if (veh == NULL || veh->m_pDriver != NULL || CAutomobile_CanPedOpenLocks(veh, ped) == 0) {
        CPed_RestorePreviousState(ped);
        return;
    }

    CVehicleModelInfo* modelInfo = (veh->m_nModelIndex < CModelInfo::ms_numModelInfos)
        ? (CVehicleModelInfo*)CModelInfo::ms_modelInfoPtrs[veh->m_nModelIndex]
        : NULL;
    CVectorPad seatPos = modelInfo->GetFrontSeatPosn();
    seatPos.x = 0.0f;

    CObjectPlaceable placeable;
    placeable.m_matrix = veh->m_matrix;
    placeable.m_pMatrix = NULL;
    placeable.m_nFlags &= ~1ULL;

    CVectorPad pos;
    pos.x = placeable.m_matrix.up.x * seatPos.y + placeable.m_matrix.at.x * seatPos.z +
        placeable.m_matrix.pos.x;
    pos.y = placeable.m_matrix.up.y * seatPos.y + placeable.m_matrix.at.y * seatPos.z +
        placeable.m_matrix.pos.y;
    pos.z = placeable.m_matrix.up.z * seatPos.y + placeable.m_matrix.at.z * seatPos.z +
        placeable.m_matrix.pos.z;

    ped->SetMoveState(2);
    SetPedSeekPos(ped, &pos);
    if (FUN_00204c40(ped) != 0) {
        SetEnterCar(ped, veh, ped->m_vehDoor, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030a7d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 HasRoomForPedToEnterVehicle(CPed* ped, CVehicle* veh) __asm__("FUN_0030a9e8");
extern "C" s32 HasRoomForPedToEnterVehicle(CPed* ped, CVehicle* veh) {
    s32 group;
    s32 animId;
    if (veh->m_vehType == 6 || veh->m_vehType == 8) {
        animId = GetBikeEntryAnimId(veh, 1);
        group = 3;
    } else if (!veh->m_bLowVehicle && ped->m_nPedType != 6) {
        animId = 0x40;
        group = 0;
    } else {
        animId = 0x3D;
        group = 0;
    }
    const f32* params = reinterpret_cast<const f32*>(FUN_0030b280(reinterpret_cast<u8*>(D_004883A8), group, animId));
    CVectorPad pos;
    pos.x = params[0];
    pos.y = params[1];
    pos.z = params[2];
    pos.pad = params[3];
    pos.z = 0.0f;
    typedef s32 (*RoomForPedFn)(CVehicle*, s32, CVectorPad*);
    void** vtable = static_cast<void**>(veh->m_vtable);
    RoomForPedFn fn = (RoomForPedFn)vtable[0xB4 / 4];
    return fn(veh, 10, &pos) != 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030a9e8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void SetPedInCarAnims(CPed* ped, CVehicle* veh, s32 isDriver) __asm__("FUN_0030aac8");
extern "C" void SetPedInCarAnims(CPed* ped, CVehicle* veh, s32 isDriver) {
    SetField78B(ped);
    s32 animGroup = 0;
    void* assoc;
    s32 animId;
    if (veh->m_vehType == 1) {
        tHandlingData* handling = static_cast<tHandlingData*>(veh->m_pHandlingData);
        if ((handling->m_nModelFlags & 0x400) == 0) {
            assoc = FUN_00215868(100.0f, ped, ped->m_pRwObject, 0, 0x6e);
            CPed_SetVehicleAnim(ped, assoc);
            goto finish;
        }
        animId = 0x61;
    } else if (isDriver == 0) {
        if (veh->m_vehType == 2 || veh->m_vehType == 6 ||
            veh->m_vehType == 8 || veh->m_vehType == 9) {
            typedef s32 (*GetAnimGroupFn)(CVehicle*);
            void** vtable = static_cast<void**>(veh->m_vtable);
            animGroup = ((GetAnimGroupFn)vtable[0xC0 / 4])(veh);
            animId = 0xcc;
        } else {
            animId = veh->m_bLowVehicle ? 0x64 : 0x63;
        }
    } else {
        bool special = false;
        if (FUN_0047eed8(veh) == 6) {
            special = true;
        } else if (FUN_0047eed8(veh) == 8) {
            special = true;
        } else if (FUN_0047eed8(veh) == 9) {
            special = true;
        } else if (FUN_0047eed8(veh) == 2) {
            special = true;
        }
        if (special) {
            typedef s32 (*GetAnimGroupFn)(CVehicle*);
            void** vtable = static_cast<void**>(veh->m_vtable);
            animGroup = ((GetAnimGroupFn)vtable[0xC0 / 4])(veh);
            animId = 0xbb;
        } else {
            animId = veh->m_bLowVehicle ? 0x62 : 0x61;
        }
    }
    assoc = FUN_00215868(100.0f, ped, ped->m_pRwObject, animGroup, animId);
    CPed_SetVehicleAnim(ped, assoc);
finish:
    StopNonPartialAnims(ped);
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030aac8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void RemoveCarOpenDoorAnims(CPed* ped) __asm__("FUN_0030ad28");
extern "C" void RemoveCarOpenDoorAnims(CPed* ped) {
    CVehicle* veh = ped->m_pMyVehicle;
    tHandlingData* handling = static_cast<tHandlingData*>(veh->m_pHandlingData);
    s32 anim1;
    s32 anim2;
    if ((handling->m_nModelFlags & 0x1000000) == 0) {
        if (!veh->m_bLowVehicle) {
            anim1 = 0x69;
            anim2 = 0x6A;
            goto find_anims;
        }
        anim1 = 0x6B;
        anim2 = 0x6C;
    } else {
        anim1 = 0xC9;
        anim2 = 0xCA;
    }
find_anims:
    CAnimBlendAssociation* assoc =
        static_cast<CAnimBlendAssociation*>(FUN_002159a8(ped, ped->m_pRwObject, anim1));
    if (assoc != NULL) {
        assoc->m_fBlendDelta = -1000.0f;
    }
    assoc = static_cast<CAnimBlendAssociation*>(FUN_002159a8(ped, ped->m_pRwObject, anim2));
    if (assoc != NULL) {
        assoc->m_fBlendDelta = -1000.0f;
    }
    assoc = static_cast<CAnimBlendAssociation*>(FUN_002159a8(ped, ped->m_pRwObject, 0xCB));
    if (assoc != NULL) {
        assoc->m_fBlendDelta = -1000.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030ad28);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" void StopDrivingAnims(CEntity* entity) __asm__("FUN_0030ae08");
extern "C" void StopDrivingAnims(CEntity* entity) {
    CAnimBlendAssociation* assoc =
        static_cast<CAnimBlendAssociation*>(RpAnimBlendClumpGetFirstAssociation(entity->m_pRwObject, ASSOC_DRIVING));
    while (assoc != NULL) {
        assoc->m_fBlendDelta = -1000.0f;
        assoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
        assoc = static_cast<CAnimBlendAssociation*>(RpAnimBlendGetNextAssociation(assoc, ASSOC_DRIVING));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030ae08);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" s32 CheckEntityFlagBit(const u8* flagsData, const u8* indexData) __asm__("FUN_0030ae70");
extern "C" s32 CheckEntityFlagBit(const u8* flagsData, const u8* indexData) {
    const u16 flags = *reinterpret_cast<const u16*>(flagsData + 0x1DE);
    const s32 bitIndex = *reinterpret_cast<const s32*>(indexData + 0x550) - 7;
    return (flags & static_cast<u16>(1 << bitIndex)) != 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030ae70);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void UpdatePedAnimPosition(CPed* ped) __asm__("FUN_0030ae98");
extern "C" void UpdatePedAnimPosition(CPed* ped) {
    CObjectPlaceable placeable;
    placeable.m_matrix = ped->m_animMatrix;
    placeable.m_pMatrix = NULL;
    placeable.m_nFlags &= ~1ULL;

    CVectorPad pos;
    if (ped->m_nAnimPosMode == 6) {
        s32 model = ped->m_nAnimSeatModelIndex;
        CBaseModelInfo* modelInfo = (model < CModelInfo::ms_numModelInfos)
            ? CModelInfo::ms_modelInfoPtrs[model]
            : NULL;
        pos = reinterpret_cast<CVehicleModelInfo*>(modelInfo)->GetFrontSeatPosn();
        FUN_00214ad0(ped, &pos);
    } else {
        pos = ped->m_vecAnimPos;
    }

    CAnimBlendAssociation* assoc = CPed_GetVehicleAnim(ped);
    f32 progress = assoc->m_fCurrentTime;
    assoc = CPed_GetVehicleAnim(ped);
    progress = progress / assoc->m_pHierarchy->m_fTotalTime;
    if (progress < 0.0f) {
        progress = 0.0f;
    }
    pos.x += progress * ped->m_fAnimPosSpeed;

    f32 blend = 1.0f;
    if (ped->m_nAnimPosMode != 6) {
        assoc = CPed_GetVehicleAnim(ped);
        if (assoc->m_nAnimId == 0x3E) {
            assoc = CPed_GetVehicleAnim(ped);
            f32 current = assoc->m_fCurrentTime;
            assoc = CPed_GetVehicleAnim(ped);
            f32 total = assoc->m_pHierarchy->m_fTotalTime;
            f32 fadeStart = D_004883B4;
            f32 t = current / total - fadeStart;
            if (t < 0.0f) {
                t = 0.0f;
            }
            blend = t / (1.0f - fadeStart);
        } else {
            assoc = CPed_GetVehicleAnim(ped);
            f32 current = assoc->m_fCurrentTime;
            assoc = CPed_GetVehicleAnim(ped);
            f32 total = assoc->m_pHierarchy->m_fTotalTime;
            f32 fadeStart = D_004883B0;
            f32 t = current / total - fadeStart;
            if (t < 0.0f) {
                t = 0.0f;
            }
            blend = t / (1.0f - fadeStart);
        }
    }

    CVectorPad worldPos = placeable.m_matrix * pos;
    worldPos.pad = placeable.m_matrix.pos.pad;
    f32 originalZ = worldPos.z;
    CVectorPad groundPos = worldPos;
    FUN_00406ef8(&groundPos, 0);
    worldPos.z = originalZ + blend * (groundPos.z - originalZ);

    ped->m_matrix = placeable.m_matrix;
    ped->m_matrix.pos = worldPos;
    ped->UpdateRW();
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030ae98);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
struct AnimOffsetEntry {
    s32 m_nAnimType;        // 0x00 (table + 0x10)
    s32 m_nAnimId;          // 0x04 (table + 0x14)
    u8 m_pad08[8];          // 0x08..0x0F
    CVectorPad m_vecOffset; // 0x10..0x1F (table + 0x20)
};

struct AnimOffsetTable {
    s32 m_nCount;                  // 0x00
    u8 m_pad04[0x0C];              // 0x04..0x0F
    AnimOffsetEntry m_aEntries[1]; // 0x10
};

extern "C" u8* FindAnimOffsetEntry(u8* tableData, s32 animType, s32 animId) __asm__("FUN_0030b280");
extern "C" u8* FindAnimOffsetEntry(u8* tableData, s32 animType, s32 animId) {
    AnimOffsetTable* table = reinterpret_cast<AnimOffsetTable*>(tableData);
    s32 count = table->m_nCount;
    if (count <= 0) {
        return reinterpret_cast<u8*>(&table->m_aEntries[0].m_vecOffset);
    }
    for (s32 i = 0; i < count; i++) {
        AnimOffsetEntry* entry = &table->m_aEntries[i];
        if (entry->m_nAnimType == animType && entry->m_nAnimId == animId) {
            return reinterpret_cast<u8*>(&entry->m_vecOffset);
        }
    }
    return reinterpret_cast<u8*>(&table->m_aEntries[0].m_vecOffset);
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030b280);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" UnkPowerUpB2D0* InitPowerUpOverlay(UnkPowerUpB2D0* entry, const void* str, f32 x, f32 y) __asm__("FUN_0030b2d0");
extern "C" UnkPowerUpB2D0* InitPowerUpOverlay(UnkPowerUpB2D0* entry, const void* str, f32 x, f32 y) {
    entry->m_fX = x;
    entry->m_fY = y;
    entry->m_nUnk08 = 0;
    entry->m_nUnk0C = 0;
    entry->m_nUnk10 = 0;
    entry->m_nUnk14 = 0;
    entry->m_nUnk1C = 0;
    entry->m_nUnk20 = 0;
    entry->m_nStrLen = 0;
    entry->m_pStr = gEmptyString;
    s32 len = 0;
    if (str != NULL) {
        len = StrLen(str);
    }
    String_Assign(&entry->m_nStrLen, str, len);
    entry->m_nUnk2C = 0;
    return entry;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030b2d0);
#endif

INCLUDE_ASM("asm/nonmatchings/powerups", func_0030B368);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" void CreatePowerUpOverlay(s32 enable, s32 mode) __asm__("FUN_0030b3a0");
extern "C" void CreatePowerUpOverlay(s32 enable, s32 mode) {
    if (mode == 0xffff && enable != 0) {
        D_00520EE0 = InitPowerUpOverlay(static_cast<UnkPowerUpB2D0*>(AllocMemory(0x30)), D_004B5400, 8.0f, 8.0f);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030b3a0);
#endif

extern "C" void FUN_0030b3f8(void) {
    CreatePowerUpOverlay(1, 0xffff);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" UnkPowerUpB418* InitPowerUpState(UnkPowerUpB418* state) __asm__("FUN_0030b418");
extern "C" UnkPowerUpB418* InitPowerUpState(UnkPowerUpB418* state) {
    state->m_nUnk0 = 0;
    state->m_pVtbl = &D_00490B60;
    state->m_vecPos.x = 0.0f;
    state->m_vecPos.z = 0.0f;
    state->m_vecPos.y = 0.0f;
    state->m_nUnk20 = 1;
    state->m_nUnk21 = -1;
    return state;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030b418);
#endif

#ifdef NON_MATCHING
extern "C" UnkPowerUpB418* InitPowerUpSnapshot(UnkPowerUpB418* snapshot, const PowerUpPickup* pickup) __asm__("FUN_0030b450");
extern "C" UnkPowerUpB418* InitPowerUpSnapshot(UnkPowerUpB418* snapshot, const PowerUpPickup* pickup) {
    snapshot->m_nUnk0 = 0;
    snapshot->m_pVtbl = &D_00490B60;
    snapshot->m_vecPos.x = pickup->m_vecPos.x;
    snapshot->m_vecPos.y = pickup->m_vecPos.y;
    snapshot->m_vecPos.z = pickup->m_vecPos.z;
    snapshot->m_vecPos.pad = pickup->m_vecPos.pad;
    snapshot->m_nUnk20 = pickup->m_bRemoved;
    snapshot->m_nUnk21 = pickup->m_nUnk3C;
    return snapshot;
}
#else
extern "C" UnkPowerUpB418* FUN_0030b450(UnkPowerUpB418* p, u8* src) {
    p->m_nUnk0 = 0;
    p->m_pVtbl = &D_00490B60;
    p->m_vecPos = *(CVector4*)src;
    p->m_nUnk20 = *(u8*)(src + 0x39);
    p->m_nUnk21 = *(s8*)(src + 0x3c);
    return p;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" bool FUN_0030b4a0(UnkPowerUpB418* a, UnkPowerUpB418* b) {
    if (a->m_vecPos.x == b->m_vecPos.x &&
        a->m_vecPos.y == b->m_vecPos.y &&
        a->m_vecPos.z == b->m_vecPos.z) {
        return a->m_nUnk20 == b->m_nUnk20;
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030b4a0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
struct PowerUpNetObject {
    u8 m_pad00[0x0A];       // 0x00..0x09
    u32 m_nNetId __attribute__((packed)); // 0x0A..0x0D (unaligned)
    u8 m_pad0E[0x76];       // 0x0E..0x83
    void* m_pVtbl;          // 0x84
    s32 m_nPickupHandle;    // 0x88
    u8 m_nPickupType;       // 0x8C
    u8 m_nQuantity;         // 0x8D
    u16 m_nModelIndex;      // 0x8E
    u32 m_bPendingCollect;  // 0x90
    u8 m_pad94[2];          // 0x94..0x95
    u16 m_nUnk96;           // 0x96
    u8 m_pad98[2];          // 0x98..0x99
    u16 m_nUnk9A;           // 0x9A
};

extern "C" void* InitPowerUpNetObject(PowerUpNetObject* netObj, u32 pickupHandle) __asm__("FUN_0030b518");
extern "C" void* InitPowerUpNetObject(PowerUpNetObject* netObj, u32 pickupHandle) {
    FUN_0038e1f8(netObj);
    netObj->m_nPickupHandle = (s32)pickupHandle;
    netObj->m_bPendingCollect = 0;
    netObj->m_nUnk96 = 0;
    netObj->m_nUnk9A = 0;
    netObj->m_pVtbl = &D_00490AA0;
    FUN_0038e350(netObj);
    s32 index = CPickups_GetActualPickupIndex(netObj->m_nPickupHandle);
    PowerUpPickup* pickup = &CPickups_aPickUps[index];
    pickup->m_pUnk28 = netObj;
    netObj->m_nPickupType = pickup->m_eType;
    netObj->m_nModelIndex = pickup->m_eModelIndex;
    netObj->m_nQuantity = (u8)pickup->m_nQuantity;
    u32 id = netObj->m_nNetId;
    void* state = HeapAlloc(D_007094E8, 0x30);
    state = InitPowerUpSnapshot((UnkPowerUpB418*)state, pickup);
    FUN_0038f5c0(netObj, &id, state);
    return netObj;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030b518);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" void* ResetPowerUpNetObject(PowerUpNetObject* netObj) __asm__("FUN_0030b5e0");
extern "C" void* ResetPowerUpNetObject(PowerUpNetObject* netObj) {
    FUN_0038e1f8(netObj);
    netObj->m_nPickupHandle = -1;
    netObj->m_pVtbl = &D_00490AA0;
    netObj->m_bPendingCollect = 0;
    netObj->m_nUnk96 = 0;
    netObj->m_nUnk9A = 0;
    return netObj;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030b5e0);
#endif

#ifdef NON_MATCHING
extern "C" void DestroyPowerUpNetObject(PowerUpNetObject* netObj, u32 deleteFlag) __asm__("FUN_0030b628");
extern "C" void DestroyPowerUpNetObject(PowerUpNetObject* netObj, u32 deleteFlag) {
    netObj->m_pVtbl = &D_00490AA0;
    if (netObj->m_nPickupHandle != -1) {
        CPickups_RemovePickUp(netObj->m_nPickupHandle);
    }
    netObj->m_pVtbl = &D_00490B00;
    FUN_0038e778(netObj);
    FUN_0038e368(netObj, deleteFlag);
}
#else
extern "C" void FUN_0030b628(u8* p, u32 a) {
    *(void**)(p + 0x84) = &D_00490AA0;
    if (*(s32*)(p + 0x88) != -1) {
        CPickups_RemovePickUp(*(s32*)(p + 0x88));
    }
    *(void**)(p + 0x84) = &D_00490B00;
    FUN_0038e778(p);
    FUN_0038e368(p, a);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
extern "C" void OnPowerUpNetCollect(void) __asm__("FUN_0030b698");
extern "C" void OnPowerUpNetCollect(void) {
}
#else
extern "C" void FUN_0030b698(void) {
}
#endif

INCLUDE_ASM("asm/nonmatchings/powerups", func_0030B6A0);

// Local helper views for network power-up sync state, model indices, and sync object.
struct PowerUpNetSyncState {
    u8 m_pad00[0x3C];
    u16 m_nLocalPlayerId;   // 0x3C
    u8 m_pad3E[0x2A];
    u32 m_nSyncKey;         // 0x68
};

struct PowerUpModelTable {
    u8 m_pad00[0x84];
    u16 m_nModel84;         // 0x84
    u8 m_pad86[0x0C];
    u16 m_nModel92;         // 0x92
    u16 m_nModel94;         // 0x94
    u16 m_nModel96;         // 0x96
    u8 m_pad98[0x10];
    u16 m_nModelA8;         // 0xA8
};

struct PowerUpSyncObject {
    u8 m_pad00[0x08];
    u16 m_nSecondaryType;             // 0x08
    u8 m_pad0A[0x0E];
    PowerUpDirtyFlags** m_ppDirtyFlags; // 0x18
    u8 m_pad1C[0x6C];
    u32 m_nPickupHandle;              // 0x88
    u8 m_pad8C[0x04];
    u32 m_bPendingCollect;            // 0x90
    u32 m_nCollectKey;                // 0x94
    u8 m_pad98[0x04];
    u32 m_nCollectorId;               // 0x9C
};

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void ProcessPowerUpEffect(PowerUpSoundInfo* info, u32 tag, u32* key, s32 flag) __asm__("FUN_0030b6a8");
extern "C" void ProcessPowerUpEffect(PowerUpSoundInfo* info, u32 tag, u32* key, s32 flag) {
    (void)tag;
    (void)key;
    (void)flag;
    (void)*(volatile u8*)&D_006EE220;
    PowerUpNetSyncState* netState = (PowerUpNetSyncState*)gNetworkSession;
    CPed* ped = (CPed*)FindPlayerPed();
    if ((u32)info->m_nEntity != (u32)netState->m_nLocalPlayerId) {
        if (info->m_nAction == 0x20) {
            return;
        }
        char textBuf[256];
        FXString outStr;
        FormatString(textBuf, D_004B5478, 0);
        if (D_0048FB70 == NULL) {
            FUN_00473b68();
        }
        s32 len = StrLen(textBuf);
        FUN_0046f8c0(&outStr, textBuf, len);
        LuaTaskError_ExecuteString(D_0048FB70, &outStr);
        if (outStr.m_pEnd == (char*)gEmptyString) {
            return;
        }
        void* obj = GetMainHeap();
        HeapFree(obj, outStr.m_pEnd);
        return;
    }
    if (ped == NULL) {
        return;
    }
    if (ped->m_nPedState == 0x39 || ped->m_nPedState == 0x3a) {
        return;
    }
    u8 action = info->m_nAction;
    if ((u8)(action - 1) > 0x1f) {
        return;
    }
    u8 value = info->m_nParam;
    s32 delay = (s32)value * 1000;
    const void* textKey = NULL;
    switch (action) {
    case 1:
        if (IsPowerupActive(ped) != 0) {
            return;
        }
        CPlayerPed_Stub2394a8(ped, delay);
        if (gTextObject == NULL) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        textKey = D_004B5458;
        break;
    case 2:
        if (IsPowerupActive(ped) != 0) {
            return;
        }
        CPlayerPed_Stub2394b0(ped, delay);
        if (gTextObject == NULL) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        textKey = D_004B5460;
        break;
    case 4:
        if (IsPowerupActive(ped) != 0) {
            return;
        }
        CPlayerPed_Stub2394b8(ped, delay);
        if (gTextObject == NULL) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        textKey = D_004B5468;
        break;
    case 8:
        if (IsPowerupActive(ped) != 0) {
            return;
        }
        StartFrenzyTimed(0x20, delay);
        if (gTextObject == NULL) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        textKey = D_004B5470;
        break;
    case 0x20:
        CPlayerPed_Stub23adb0(ped);
        return;
    default:
        return;
    }
    void* msg = Text_Get(gTextObject, textKey);
    CMessages_AddBigMessage(msg, 1000, 1);
    s32 frequency = GetSampleInfoUnk08(SampleManager, 0xB5);
    DirectlyEnqueueSample(AudioManager, 0xB5, 0, 0, 1, frequency, 0x7f, 0x14, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030b6a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void UpdatePowerUpSyncState(PowerUpSyncObject* self, PowerUpKey* key) __asm__("FUN_0030b9d8");
extern "C" void UpdatePowerUpSyncState(PowerUpSyncObject* self, PowerUpKey* key) {
    u32 selfKey = self->m_nCollectKey;
    u16 keySeq = (u16)(key->m_abBytes[2] | (key->m_abBytes[3] << 8));
    if (self->m_bPendingCollect != 0 &&
        (s16)(keySeq - (u16)(selfKey >> 16)) >= 0) {
        self->m_bPendingCollect = 0;
        s32 index = CPickups_GetActualPickupIndex(self->m_nPickupHandle);
        PowerUpPickup* pickup = &CPickups_aPickUps[index];
        PowerUpNetSyncState* netState = (PowerUpNetSyncState*)gNetworkSession;
        if (pickup->m_bRemoved != 1) {
            if ((u8)(pickup->m_eType - 0x0f) < 2) {
                PowerUpModelTable* models = (PowerUpModelTable*)gpModelIndices;
                u16 model = pickup->m_eModelIndex;
                u8 mask = 0;
                if (model == models->m_nModel92) {
                    mask = 1;
                } else if (model == models->m_nModel94) {
                    mask = 2;
                } else if (model == models->m_nModel96) {
                    mask = 4;
                } else if (model == models->m_nModelA8) {
                    mask = 8;
                } else if (model == models->m_nModel84) {
                    mask = 0x20;
                }
                PowerUpSoundInfo info;
                info.m_nType = 8;
                info.m_nSoundId = D_00520EF8;
                info.m_nAction = mask;
                info.m_nParam = (u8)pickup->m_nQuantity;
                info.m_nEntity = (u8)self->m_nCollectorId;
                u32 syncKey = netState->m_nSyncKey;
                ProcessPowerUpEffect(&info, self->m_nCollectorId, &syncKey, 1);
                pickup->m_nUnk3C = (s8)self->m_nCollectorId;
                CPickup_Collect(pickup, NULL, NULL, -1, 100, -1);
            } else {
                u16 model = 0xffff;
                CEntity* obj = pickup->m_pObject;
                pickup->m_nUnk3C = (s8)self->m_nCollectorId;
                if (obj != NULL) {
                    model = (u16)obj->m_nModelIndex;
                }
                PowerUpSoundInfo info;
                info.m_nType = 10;
                info.m_nSoundId = D_00520EE8;
                info.m_nSecondaryType = self->m_nSecondaryType;
                info.m_pad06 = 0;
                info.m_nModelLow = (u8)model;
                info.m_nModelHigh = (u8)(model >> 8);
                if (self->m_nCollectorId == (u32)netState->m_nLocalPlayerId) {
                    u32 syncKey = netState->m_nSyncKey;
                    (void)syncKey;
                    OnPowerUpNetCollect();
                } else {
                    CPickup_Collect(pickup, NULL, NULL, -1, (s32)(u8)self->m_nCollectorId, -1);
                }
            }
        }
    }
    PowerUpKey id = *key;
    void* state = HeapAlloc(D_007094E8, 0x30);
    s32 index = CPickups_GetActualPickupIndex(self->m_nPickupHandle);
    state = InitPowerUpSnapshot((UnkPowerUpB418*)state, &CPickups_aPickUps[index]);
    FUN_0038f5c0(self, &id, state);
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030b9d8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" bool WritePowerUpSyncDelta(PowerUpSyncObject* self, PowerUpBitWriter* writer, PowerUpKey* keyA, PowerUpKey* keyB) __asm__("FUN_0030bc70");
extern "C" bool WritePowerUpSyncDelta(PowerUpSyncObject* self, PowerUpBitWriter* writer, PowerUpKey* keyA, PowerUpKey* keyB) {
    PowerUpDirtyFlags dirty = **self->m_ppDirtyFlags;
    u16 keyBSeq = (u16)(keyB->m_abBytes[2] | (keyB->m_abBytes[3] << 8));
    if ((s16)(keyBSeq - dirty.m_nBaseFlags) < 0) {
        UnkPowerUpB418* state = (UnkPowerUpB418*)FUN_0038e9f8(self, *keyA, NULL);
        FUN_0030be60(self, writer, state, 0xff);
        return true;
    }
    UnkPowerUpB418* cur = (UnkPowerUpB418*)FUN_0038e9f8(self, *keyA, NULL);
    UnkPowerUpB418* prev = (UnkPowerUpB418*)FUN_0038e928(self, *keyB);
    return FUN_0030bd98(self, writer, cur, prev);
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030bc70);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" bool WritePowerUpSyncDiff(PowerUpSyncEntity* entity, PowerUpBitWriter* writer, UnkPowerUpB418* cur, UnkPowerUpB418* prev) __asm__("FUN_0030bd98");
extern "C" bool WritePowerUpSyncDiff(PowerUpSyncEntity* entity, PowerUpBitWriter* writer, UnkPowerUpB418* cur, UnkPowerUpB418* prev) {
    u32 diff = 0;
    if (cur->m_vecPos.x != prev->m_vecPos.x ||
        cur->m_vecPos.y != prev->m_vecPos.y ||
        cur->m_vecPos.z != prev->m_vecPos.z) {
        diff = 2;
    }
    if (cur->m_nUnk20 != prev->m_nUnk20) {
        diff |= 4;
    }
    if (cur->m_nUnk21 != prev->m_nUnk21) {
        diff |= 8;
    }
    if (diff != 0) {
        FUN_0030be60(entity, writer, cur, (u8)diff);
        return true;
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030bd98);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void WritePowerUpSyncData(PowerUpSyncEntity* entity, PowerUpBitWriter* writer, UnkPowerUpB418* state, u8 flags) __asm__("FUN_0030be60");
extern "C" void WritePowerUpSyncData(PowerUpSyncEntity* entity, PowerUpBitWriter* writer, UnkPowerUpB418* state, u8 flags) {
    writer->WriteU8(flags);
    if (flags & 1) {
        u16 modelIndex = entity->m_nModelIndex;
        writer->WriteU8((u8)modelIndex);
        writer->WriteU8((u8)(modelIndex >> 8));
        writer->WriteU8(entity->m_nQuantity);
        writer->WriteU8(entity->m_nPickupType);
    }
    if (flags & 2) {
        FUN_001b1b20(writer, &state->m_vecPos);
    }
    if (flags & 4) {
        writer->WriteU8(state->m_nUnk20);
    }
    if (flags & 8) {
        writer->WriteU8((u8)state->m_nUnk21);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030be60);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void ReadPowerUpSyncData(PowerUpSyncEntity* entity, PowerUpBitReader* reader, UnkPowerUpB418* state) __asm__("FUN_0030bf90");
extern "C" void ReadPowerUpSyncData(PowerUpSyncEntity* entity, PowerUpBitReader* reader, UnkPowerUpB418* state) {
    u8 flags = *reader->m_pCursor++;
    if (flags & 1) {
        u8 lo = reader->m_pCursor[0];
        u8 hi = reader->m_pCursor[1];
        reader->m_pCursor += 2;
        entity->m_nModelIndex = (u16)(lo | (hi << 8));
        entity->m_nQuantity = *reader->m_pCursor++;
        entity->m_nPickupType = *reader->m_pCursor++;
    }
    if (flags & 2) {
        FUN_001b1e58(reader, &state->m_vecPos);
    }
    if (flags & 4) {
        state->m_nUnk20 = *reader->m_pCursor++;
    }
    if (flags & 8) {
        state->m_nUnk21 = (s8)*reader->m_pCursor++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030bf90);
#endif

INCLUDE_ASM("asm/nonmatchings/powerups", func_0030C088);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" void InitPowerUpSoundSlots(s32 enable, s32 targetId) __asm__("FUN_0030c230");
extern "C" void InitPowerUpSoundSlots(s32 enable, s32 targetId) {
    if (targetId == 0xFFFF && enable != 0) {
        D_00520EE8 = 0x17;
        D_00520EF0 = 0x18;
        D_00520EF8 = 0x19;
        void** soundSlots = (void**)(gScriptCommandNames + 0x5C);
        soundSlots[0] = D_004B5520;
        soundSlots[1] = D_004B5530;
        soundSlots[2] = D_004B5540;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c230);
#endif

#ifdef NON_MATCHING
extern "C" void ResetPowerUpSlots(void) __asm__("FUN_0030c298");
extern "C" void ResetPowerUpSlots(void) {
    FUN_0030c230(1, 0xffff);
}
#else
extern "C" void FUN_0030c298(void) {
    FUN_0030c230(1, 0xffff);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" void FUN_0030c2b8(u32 a, u32 b, PowerUpCommand* cmd) {
    cmd->m_pfn(cmd->m_nArg0, a, b, cmd->m_nArg2);
}
#else
extern "C" void FUN_0030c2b8(u32, u32, PowerUpCommand*);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c2b8);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_0030c2e8(u8 value, PowerUpCommand* cmd);
extern "C" void WritePowerUpU8(u8 value, PowerUpCommand* cmd) __asm__("FUN_0030c2e8");
extern "C" void WritePowerUpU8(u8 value, PowerUpCommand* cmd) {
    u8 byte = value;
    FUN_0030c2b8(reinterpret_cast<u32>(&byte), 1, cmd);
}
#else
extern "C" void FUN_0030c2e8(u8 a, PowerUpCommand* cmd) {
    u8 v = a;
    FUN_0030c2b8((u32)&v, 1, cmd);
}
#endif

#ifdef NON_MATCHING
extern "C" void FUN_0030c310(u32 value, PowerUpCommand* cmd);
extern "C" void WritePowerUpU32(u32 value, PowerUpCommand* cmd) __asm__("FUN_0030c310");
extern "C" void WritePowerUpU32(u32 value, PowerUpCommand* cmd) {
    u32 word = value;
    FUN_0030c2b8(reinterpret_cast<u32>(&word), 4, cmd);
}
#else
extern "C" void FUN_0030c310(u32 a, PowerUpCommand* cmd) {
    u32 v = a;
    FUN_0030c2b8((u32)&v, 4, cmd);
}
#endif

#ifdef NON_MATCHING
extern "C" void FUN_0030c338(u32 value, PowerUpCommand* cmd);
extern "C" void WritePowerUpLength(u32 value, PowerUpCommand* cmd) __asm__("FUN_0030c338");
extern "C" void WritePowerUpLength(u32 value, PowerUpCommand* cmd) {
    u32 length = value;
    FUN_0030c2b8(reinterpret_cast<u32>(&length), 4, cmd);
}
#else
extern "C" void FUN_0030c338(u32 a, PowerUpCommand* cmd) {
    u32 v = a;
    FUN_0030c2b8((u32)&v, 4, cmd);
}
#endif

#ifdef NON_MATCHING
extern "C" void FUN_0030c360(u32 cmdPtr, f32 value);
extern "C" void WritePowerUpFloat(u32 cmdPtr, f32 value) __asm__("FUN_0030c360");
extern "C" void WritePowerUpFloat(u32 cmdPtr, f32 value) {
    f32 floatVal = value;
    FUN_0030c2b8(reinterpret_cast<u32>(&floatVal), 4, reinterpret_cast<PowerUpCommand*>(cmdPtr));
}
#else
extern "C" void FUN_0030c360(u32 a, f32 f) {
    f32 v = f;
    FUN_0030c2b8((u32)&v, 4, (PowerUpCommand*)a);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" void WritePowerUpString(u8* rawStr, PowerUpCommand* cmd) __asm__("FUN_0030c388");
extern "C" void WritePowerUpString(u8* rawStr, PowerUpCommand* cmd) {
    PowerUpStringBuffer* str = (PowerUpStringBuffer*)rawStr;
    if (str != NULL && str->m_szData != NULL) {
        s32 byteCount = str->m_nLength + 1;
        FUN_0030c338(byteCount, cmd);
        FUN_0030c2b8((u32)str->m_szData, byteCount, cmd);
    } else {
        FUN_0030c338(0, cmd);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c388);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_0030c400(u8* rawSet, PowerUpCommand* cmd);
extern "C" void WritePowerUpPairs(PowerUpCommandSet* cmdSet, PowerUpCommand* cmd) __asm__("FUN_0030c400");
extern "C" void WritePowerUpPairs(PowerUpCommandSet* cmdSet, PowerUpCommand* cmd) {
    FUN_0030c310(cmdSet->m_nPairCount, cmd);
    FUN_0030c2b8(cmdSet->m_nUnk0C, cmdSet->m_nPairCount << 3, cmd);
}
#else
extern "C" void FUN_0030c400(u8* p, PowerUpCommand* cmd) {
    FUN_0030c310(*(u32*)(p + 0x2c), cmd);
    FUN_0030c2b8(*(u32*)(p + 0xc), *(u32*)(p + 0x2c) << 3, cmd);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void WritePowerUpAttrs(u8* rawSet, PowerUpCommand* cmd) __asm__("FUN_0030c448");
extern "C" void WritePowerUpAttrs(u8* rawSet, PowerUpCommand* cmd) {
    PowerUpCommandSet* set = (PowerUpCommandSet*)rawSet;
    s32 count = set->m_nAttrCount;
    FUN_0030c310(count, cmd);
    for (s32 i = 0; i < count; i++) {
        PowerUpNamedAttr* attr = &set->m_pAttrs[i];
        FUN_0030c388(attr->m_pName, cmd);
        FUN_0030c310(attr->m_nValue0, cmd);
        FUN_0030c310(attr->m_nValue1, cmd);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c448);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void WritePowerUpInts(PowerUpCommandSet* cmdSet, PowerUpCommand* cmd) __asm__("FUN_0030c4f0");
extern "C" void WritePowerUpInts(PowerUpCommandSet* cmdSet, PowerUpCommand* cmd) {
    FUN_0030c310(cmdSet->m_nIntCount, cmd);
    FUN_0030c2b8(cmdSet->m_nIntArray, cmdSet->m_nIntCount * sizeof(u32), cmd);
}
#else
extern "C" void FUN_0030c4f0(u8* p, PowerUpCommand* cmd) {
    FUN_0030c310(*(u32*)(p + 0x30), cmd);
    FUN_0030c2b8(*(u32*)(p + 0x14), *(u32*)(p + 0x30) << 2, cmd);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void WritePowerUpStrings(PowerUpCommandSet* cmdSet, PowerUpCommand* cmd) {
    s32 count = cmdSet->m_nStringCount;
    FUN_0030c310(count, cmd);
    for (s32 i = 0; i < count; i++) {
        FUN_0030c388(cmdSet->m_pStrings[i], cmd);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c538);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void WritePowerUpEntries(PowerUpCommandSet* cmdSet, PowerUpCommand* cmd) {
    s32 entryCount = cmdSet->m_nEntryCount;
    FUN_0030c310(entryCount, cmd);
    if (entryCount > 0) {
        for (s32 i = 0; i < entryCount; i++) {
            PowerUpCommandEntry* entry = &cmdSet->m_pEntries[i];
            FUN_0030c2e8((u8)entry->m_nType, cmd);
            if (entry->m_nType == 3) {
                FUN_0030c360((u32)cmd, entry->m_fValue);
            } else if (entry->m_nType == 4) {
                FUN_0030c388((u8*)entry->m_pValue, cmd);
            }
        }
    }
    s32 levelCount = cmdSet->m_nLevelCount;
    FUN_0030c310(levelCount, cmd);
    if (levelCount > 0) {
        for (s32 i = 0; i < levelCount; i++) {
            WritePowerUpCommandSet((PowerUpCommandSet*)cmdSet->m_pLevelEntries[i], cmdSet->m_nExcluded, cmd);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c5b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void WritePowerUpCommandSet(PowerUpCommandSet* cmdSet, u32 excluded, PowerUpCommand* cmd) {
    u32 entry = cmdSet->m_nExcluded;
    FUN_0030c388(entry != excluded ? (u8*)entry : NULL, cmd);
    FUN_0030c310(cmdSet->m_nId, cmd);
    FUN_0030c2e8(cmdSet->m_aFlags[0], cmd);
    FUN_0030c2e8(cmdSet->m_aFlags[1], cmd);
    FUN_0030c2e8(cmdSet->m_aFlags[2], cmd);
    FUN_0030c2e8(cmdSet->m_aFlags[3], cmd);
    WritePowerUpInts(cmdSet, cmd);
    WritePowerUpAttrs((u8*)cmdSet, cmd);
    WritePowerUpStrings(cmdSet, cmd);
    WritePowerUpEntries(cmdSet, cmd);
    FUN_0030c400((u8*)cmdSet, cmd);
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c6e0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void WritePowerUpHeader(PowerUpCommand* cmd) __asm__("FUN_0030c798");
extern "C" void WritePowerUpHeader(PowerUpCommand* cmd) {
    FUN_0030c2b8((u32)&D_004B5570[0], 4, cmd);
    FUN_0030c2e8(0x50, cmd);
    FUN_0030c2e8((u8)FUN_002dbef0(), cmd);
    FUN_0030c2e8(4, cmd);
    FUN_0030c2e8(4, cmd);
    FUN_0030c2e8(8, cmd);
    FUN_0030c2e8(6, cmd);
    FUN_0030c2e8(8, cmd);
    FUN_0030c2e8(9, cmd);
    FUN_0030c2e8(9, cmd);
    FUN_0030c2e8(4, cmd);
    FUN_0030c360((u32)cmd, 31415926.0f);
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c798);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void WritePowerUpDocument(u32 headerArg0, PowerUpCommandSet* cmdSet, u32 headerArg1, u32 headerArg2) __asm__("FUN_0030c860");
extern "C" void WritePowerUpDocument(u32 headerArg0, PowerUpCommandSet* cmdSet, u32 headerArg1, u32 headerArg2) {
    u32 writer[3];
    writer[0] = headerArg0;
    writer[1] = headerArg1;
    writer[2] = headerArg2;
    FUN_0030c798(writer);
    WritePowerUpCommandSet(cmdSet, 0, (PowerUpCommand*)writer);
}
#else
extern "C" void FUN_0030c860(u32 a, u32 b, u32 c, u32 d) {
    u32 s[3];
    s[0] = a;
    s[1] = c;
    s[2] = d;
    FUN_0030c798(s);
    WritePowerUpCommandSet((PowerUpCommandSet*)b, 0, (PowerUpCommand*)s);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void Vu0TestSphereVisibility(u32 prog, const void* sphere, s32* out0, s32* out1) __asm__("FUN_0030c8a8");
extern "C" void Vu0TestSphereVisibility(u32 prog, const void* sphere, s32* out0, s32* out1) {
    s32 res0, res1;
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "ctc2.i %2, $vi27\n\t"
        "lqc2 $vf1, 0x0(%3)\n\t"
        ".word 0x4A0002FF\n\t"
        ".word 0x4A00D839\n\t"
        "cfc2.i %0, $vi1\n\t"
        "cfc2.ni %1, $vi2\n\t"
        ".set reorder\n\t"
        : "=r"(res0), "=r"(res1)
        : "r"(prog), "r"(sphere)
        : "memory");
    *out0 = res0 >> 4;
    *out1 = res1 >> 4;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c8a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void Vu0TestBoxVisibility(u32 prog, const void* box, s32* out0, s32* out1) __asm__("FUN_0030c8d4");
extern "C" void Vu0TestBoxVisibility(u32 prog, const void* box, s32* out0, s32* out1) {
    s32 res0, res1;
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "ctc2.i %2, $vi27\n\t"
        "lqc2 $vf1, 0x0(%3)\n\t"
        "lqc2 $vf2, 0x10(%3)\n\t"
        ".word 0x4A00D839\n\t"
        "cfc2.i %0, $vi1\n\t"
        "cfc2.ni %1, $vi2\n\t"
        ".set reorder\n\t"
        : "=r"(res0), "=r"(res1)
        : "r"(prog), "r"(box)
        : "memory");
    *out0 = res0 >> 4;
    *out1 = res1 >> 4;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c8d4);
#endif

extern "C" void Vu0Upload3Matrices(u32 prog, const void* matrices) __asm__("FUN_0030c900");
extern "C" void Vu0Upload3Matrices(u32 prog, const void* matrices) {
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "ctc2.i %0, $vi27\n\t"
        "lqc2 $vf1, 0x0(%1)\n\t"
        "lqc2 $vf2, 0x10(%1)\n\t"
        "lqc2 $vf3, 0x20(%1)\n\t"
        "lqc2 $vf4, 0x30(%1)\n\t"
        "lqc2 $vf5, 0x40(%1)\n\t"
        "lqc2 $vf6, 0x50(%1)\n\t"
        "lqc2 $vf7, 0x60(%1)\n\t"
        "lqc2 $vf8, 0x70(%1)\n\t"
        "lqc2 $vf9, 0x80(%1)\n\t"
        "lqc2 $vf10, 0x90(%1)\n\t"
        "lqc2 $vf11, 0xA0(%1)\n\t"
        "lqc2 $vf12, 0xB0(%1)\n\t"
        ".word 0x4A00D839\n\t"
        ".set reorder\n\t"
        :
        : "r"(prog), "r"(matrices)
        : "memory");
}

extern "C" void Vu0UploadMatrix(u32 prog, const void* matrix) __asm__("FUN_0030c940");
extern "C" void Vu0UploadMatrix(u32 prog, const void* matrix) {
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "ctc2.i %0, $vi27\n\t"
        "lqc2 $vf1, 0x0(%1)\n\t"
        "lqc2 $vf2, 0x10(%1)\n\t"
        "lqc2 $vf3, 0x20(%1)\n\t"
        "lqc2 $vf4, 0x30(%1)\n\t"
        ".word 0x4A00D839\n\t"
        ".set reorder\n\t"
        :
        : "r"(prog), "r"(matrix)
        : "memory");
}

INCLUDE_ASM("asm/nonmatchings/powerups", func_0030C960);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c978);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" s32 FloatToInt(f32 value) __asm__("FUN_0030c984");
extern "C" s32 FloatToInt(f32 value) {
    return (s32)value;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c984);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 ProcessCreateObjectScriptCommand(CRunningScript* script) __asm__("FUN_0030c990");
extern "C" s32 ProcessCreateObjectScriptCommand(CRunningScript* script) {
    CRunningScript_CollectParameters((u8*)script, (u8*)&script->m_nIp, 4, ScriptParams);
    s32 modelIndex = ScriptParams[0];
    if (modelIndex < 0) {
        const tUsedObject* usedObjects = (const tUsedObject*)CTheScripts_UsedObjectArray;
        modelIndex = usedObjects[-modelIndex].index;
    }
    CObject* object = (CObject*)CObject_Construct(CObject_Alloc(0x1f0), modelIndex, 0);
    object->ObjectCreatedBy = MISSION_OBJECT;

    const f32* posParams = &D_0050DEFC;
    f32 x = posParams[0];
    f32 y = posParams[1];
    f32 z = posParams[2];
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    z += object->GetDistanceFromCentreOfMassToBaseOfModel();

    object->m_matrix.SetRotate(0.0f, 0.0f, 0.0f);
    object->m_matrix.pos.x = x;
    object->m_matrix.pos.y = y;
    object->m_matrix.pos.z = z;
    object->UpdateRW();
    object->UpdateRwFrame();

    CVectorPad pos = object->m_matrix.pos;
    CTheScripts_ClearSpaceForMissionEntity(&pos, object, (u8*)script);
    CWorld_Add(object);
    ScriptParams[0] = CPool_GetObjectIndex(ms_pObjectPool, object);
    CRunningScript_StoreParameters((u8*)script, (u8*)&script->m_nIp, 1, NULL);
    if (script->m_bIsMissionScript != 0) {
        CMissionCleanup_AddEntityToList(CTheScripts_MissionCleanUp, ScriptParams[0], 3, (u8*)script);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c990);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 ProcessCreatePickupScriptCommand(CRunningScript* script) __asm__("FUN_0030cce0");
extern "C" s32 ProcessCreatePickupScriptCommand(CRunningScript* script) {
    CRunningScript_CollectParameters((u8*)script, (u8*)&script->m_nIp, 7, ScriptParams);
    s32 weaponType = ScriptParams[0];
    const f32* floatParams = (const f32*)ScriptParams;
    f32 x = floatParams[1];
    f32 y = floatParams[2];
    f32 z = floatParams[3];
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    f32 speed = floatParams[4];
    s32 entityHandle = ScriptParams[5];
    if (entityHandle != -1) {
        CPedPool_GetAt(ms_pPedPool, entityHandle);
    }
    CVectorPad pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    u8 pickupIndex = AddProjectile(speed, NULL, weaponType, &pos, (u32)D_0050DF10);
    ScriptParams[0] = pickupIndex;
    CRunningScript_StoreParameters((u8*)script, (u8*)&script->m_nIp, 1, NULL);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030cce0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 ProcessSetProjectileStateScriptCommand(CRunningScript* script) __asm__("FUN_0030ce00");
extern "C" s32 ProcessSetProjectileStateScriptCommand(CRunningScript* script) {
    CRunningScript_CollectParameters((u8*)script, (u8*)&script->m_nIp, 2, ScriptParams);
    FUN_00180f70(ScriptParams[0], ScriptParams[1] != 0);
    return 0;
}
#else
extern "C" s32 FUN_0030ce00(u8* p) {
    CRunningScript_CollectParameters(p, p + 0x10, 2, ScriptParams);
    FUN_00180f70(ScriptParams[0], ScriptParams[1] != 0);
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 ProcessIsProjectileTypeScriptCommand(CRunningScript* script) __asm__("FUN_0030ce50");
extern "C" s32 ProcessIsProjectileTypeScriptCommand(CRunningScript* script) {
    CRunningScript_CollectParameters((u8*)script, (u8*)&script->m_nIp, 2, ScriptParams);
    s32 projectileIndex = ScriptParams[0];
    bool matches = D_004E3460[projectileIndex].m_eWeaponType == ScriptParams[1];
    if (script->m_bNotFlag != 0) {
        matches = !matches;
    }
    UpdatePowerUpCompareFlag(script, matches);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030ce50);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 IsProjectileInUse(CRunningScript* script) __asm__("FUN_0030cf40");
extern "C" s32 IsProjectileInUse(CRunningScript* script) {
    CRunningScript_CollectParameters(
        reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 1, ScriptParams);
    const s32 projectileIndex = ScriptParams[0];
    const u32 bInUse = D_004E3460[projectileIndex].m_bInUse;
    const bool flag = script->m_bNotFlag == 0 ? (bInUse != 0) : (bInUse != 1);
    UpdatePowerUpCompareFlag(script, flag);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030cf40);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 DeletePowerUpObject(CRunningScript* script) __asm__("FUN_0030d018");
extern "C" s32 DeletePowerUpObject(CRunningScript* script) {
    u8* raw = (u8*)script;
    CRunningScript_CollectParameters(raw, raw + 0x10, 1, ScriptParams);
    if (ScriptParams[0] > 0x1dd00) {
        return 0;
    }
    CEntity* obj = (CEntity*)CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]);
    if (script->m_bIsMissionScript != 0) {
        CMissionCleanup_RemoveEntityFromList(CTheScripts_MissionCleanUp, ScriptParams[0], 3, raw, 0);
    }
    if (obj != NULL) {
        CWorld_Remove(obj, 1);
        CWorld_RemoveReferencesToDeletedObject(obj);
        obj->DestroyEntity(3);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030d018);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 GetPowerUpObjectHeading(CRunningScript* script) __asm__("FUN_0030d0e0");
extern "C" s32 GetPowerUpObjectHeading(CRunningScript* script) {
    u8* raw = (u8*)script;
    CRunningScript_CollectParameters(raw, raw + 0x10, 1, ScriptParams);
    CEntity* obj = (CEntity*)CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]);
    f32 x = obj->m_matrix.up.x;
    f32 y = obj->m_matrix.up.y;
    f32 angle = (-x == 0.0f && y == 0.0f) ? 0.0f : CVectorAtan2(-x, y);
    angle *= 57.295776f;
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    if (angle > 360.0f) {
        angle -= 360.0f;
    }
    *(f32*)&ScriptParams[0] = angle;
    ((void (*)(u8*, u8*, s32))CRunningScript_StoreParameters)(raw, raw + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030d0e0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 Command_SetObjectHeading(u8* script) __asm__("FUN_0030d1e0");
extern "C" s32 Command_SetObjectHeading(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 2, ScriptParams);
    CEntity* entity = static_cast<CEntity*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    CWorld_Remove(entity, 2);
    f32 headingDeg = *reinterpret_cast<f32*>(&ScriptParams[1]);
    entity->SetHeading(headingDeg * 0.017453294f);
    entity->UpdateRW();
    entity->UpdateRwFrame();
    CWorld_Add(entity);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030d1e0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 Command_GetObjectCoordinates(u8* script) __asm__("FUN_0030d308");
extern "C" s32 Command_GetObjectCoordinates(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 1, ScriptParams);
    CEntity* entity = static_cast<CEntity*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    f32* outParams = reinterpret_cast<f32*>(ScriptParams);
    outParams[0] = entity->m_matrix.pos.x;
    outParams[1] = entity->m_matrix.pos.y;
    outParams[2] = entity->m_matrix.pos.z;
    CRunningScript_StoreParameters(script, script + 0x10, 3, ScriptParams);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030d308);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 Command_SetObjectCoordinates(u8* script) __asm__("FUN_0030d3c0");
extern "C" s32 Command_SetObjectCoordinates(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 4, ScriptParams);
    CEntity* entity = static_cast<CEntity*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    f32* params = reinterpret_cast<f32*>(ScriptParams);
    f32 x = params[1];
    f32 y = params[2];
    f32 z = params[3];
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    CVectorPad pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    entity->Teleport(pos);
    CTheScripts_ClearSpaceForMissionEntity(&pos, entity, script);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030d3c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 Command_DeleteObject(u8* script) __asm__("FUN_0030d4c8");
extern "C" s32 Command_DeleteObject(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 1, ScriptParams);
    void* object = CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]);
    CleanUpThisObject(object);
    if (script[0x20A] != 0) {
        CMissionCleanup_RemoveEntityFromList(CTheScripts_MissionCleanUp, ScriptParams[0], 3, script, 0);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030d4c8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" s32 Command_MarkObjectAsNoLongerNeeded(u8* script) __asm__("FUN_0030d548");
extern "C" s32 Command_MarkObjectAsNoLongerNeeded(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 1, ScriptParams);
    CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]);
    CMissionCleanup_RemoveEntityFromList(CTheScripts_MissionCleanUp, ScriptParams[0], 3, script, 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030d548);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 Command_CreateObject(u8* script) __asm__("FUN_0030d5b8");
extern "C" s32 Command_CreateObject(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 4, ScriptParams);
    s32 model = ScriptParams[0];
    if (model < 0) {
        model = *reinterpret_cast<s32*>(CTheScripts_UsedObjectArray + (-model) * 0x1C + 0x18);
    }
    CObject* object = static_cast<CObject*>(CObject_Construct(CObject_Alloc(0x1F0), model, 0));
    object->ObjectCreatedBy = MISSION_OBJECT;

    f32* params = reinterpret_cast<f32*>(ScriptParams);
    f32 x = params[1];
    f32 y = params[2];
    f32 z = params[3];
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }

    object->m_matrix.SetRotate(0.0f, 0.0f, 0.0f);
    object->m_matrix.pos.x = x;
    object->m_matrix.pos.y = y;
    object->m_matrix.pos.z = z;
    object->UpdateRW();
    object->UpdateRwFrame();

    CVectorPad pos = object->m_matrix.pos;
    CTheScripts_ClearSpaceForMissionEntity(&pos, object, script);
    CWorld_Add(object);
    ScriptParams[0] = CPool_GetObjectIndex(ms_pObjectPool, object);
    CRunningScript_StoreParameters(script, script + 0x10, 1, ScriptParams);
    if (script[0x20A] != 0) {
        CMissionCleanup_AddEntityToList(CTheScripts_MissionCleanUp, ScriptParams[0], 3, script);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030d5b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 CommandIsObjectOnScreen(CRunningScript* script) __asm__("FUN_0030d8f8");
extern "C" s32 CommandIsObjectOnScreen(CRunningScript* script) {
    CRunningScript_CollectParameters(
        reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 1, ScriptParams);
    CEntity* entity = static_cast<CEntity*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));

    CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[entity->m_nModelIndex];
    CColModel* colModel = modelInfo->GetColModel();
    CVectorPad center = entity->m_matrix * colModel->m_boundSphere.m_vecCenter;
    const bool isVisible = CCamera_IsSphereVisible(
        colModel->m_boundSphere.m_fRadius,
        TheCamera, &center, TheCamera + 0xAA0) != 0;
    script->UpdateCompareFlag(isVisible);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030d8f8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 CommandRotateObject(CRunningScript* script) __asm__("FUN_0030dad8");
extern "C" s32 CommandRotateObject(CRunningScript* script) {
    CObjectPlaceable placeable;
    placeable.m_pMatrix = NULL;
    placeable.m_nFlags &= ~1ULL;

    CRunningScript_CollectParameters(
        reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 4, ScriptParams);
    CEntity* obj = static_cast<CEntity*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));

    f32 heading = obj->m_matrix.up.Heading() * 57.295776f;
    if (heading < 0.0f) {
        heading += 360.0f;
    }

    const f32* floatParams = &D_0050DEFC;
    const f32 targetHeading = floatParams[0];
    const f32 step = floatParams[1];
    s32 checkCollision = ScriptParams[3];
    bool reached = true;

    if (heading != targetHeading) {
        f32 clockwise = targetHeading - heading;
        f32 counterClockwise = heading - targetHeading;
        if (clockwise < 0.0f) {
            clockwise += 360.0f;
        }
        if (counterClockwise < 0.0f) {
            counterClockwise += 360.0f;
        }

        f32 newHeading = targetHeading;
        if (clockwise < counterClockwise) {
            if (step <= clockwise) {
                newHeading = heading + step;
            }
        } else if (step <= counterClockwise) {
            newHeading = heading - step;
        }

        bool blocked = false;
        if (checkCollision != 0) {
            CVectorPad pos = obj->m_matrix.pos;
            placeable.m_matrix.SetRotateZ(newHeading * 0.017453294f);
            placeable.m_matrix.pos.x += pos.x;
            placeable.m_matrix.pos.y += pos.y;
            placeable.m_matrix.pos.z += pos.z;

            CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[obj->m_nModelIndex];
            CColModel* colModel = modelInfo->GetColModel();
            const CBox& box = colModel->m_boundBox;

            const CVectorPad corners[4] = {
                CVectorPad(box.m_vecMin.x, box.m_vecMin.y, box.m_vecMin.z),
                CVectorPad(box.m_vecMax.x, box.m_vecMin.y, box.m_vecMax.z),
                CVectorPad(box.m_vecMax.x, box.m_vecMax.y, box.m_vecMin.z),
                CVectorPad(box.m_vecMin.x, box.m_vecMax.y, box.m_vecMax.z),
            };

            const CVectorPad p0 = placeable.m_matrix * corners[0];
            const CVectorPad p1 = placeable.m_matrix * corners[1];
            const CVectorPad p2 = placeable.m_matrix * corners[2];
            const CVectorPad p3 = placeable.m_matrix * corners[3];

            f32 minX = p0.x;
            if (p1.x < minX) minX = p1.x;
            if (p2.x < minX) minX = p2.x;
            if (p3.x < minX) minX = p3.x;
            f32 maxX = p0.x;
            if (p1.x > maxX) maxX = p1.x;
            if (p2.x > maxX) maxX = p2.x;
            if (p3.x > maxX) maxX = p3.x;
            f32 minY = p0.y;
            if (p1.y < minY) minY = p1.y;
            if (p2.y < minY) minY = p2.y;
            if (p3.y < minY) minY = p3.y;
            f32 maxY = p0.y;
            if (p1.y > maxY) maxY = p1.y;
            if (p2.y > maxY) maxY = p2.y;
            if (p3.y > maxY) maxY = p3.y;

            s16 count = 0;
            CWorld_FindObjectsIntersectingAngledCollisionBox(minX, minY, maxX, maxY, &colModel->m_boundBox,
                         &placeable.m_matrix, &pos, &count, 2, NULL, 0, 1, 1, 0, 0);
            if (count >= 1) {
                blocked = true;
            }
        }

        if (!blocked) {
            obj->SetHeading(newHeading * 0.017453294f);
            obj->UpdateRW();
            obj->UpdateRwFrame();
            reached = (newHeading == targetHeading);
        }
    }

    if (script->m_bNotFlag != 0) {
        reached = !reached;
    }
    UpdatePowerUpCompareFlag(script, reached);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030dad8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 CommandSlideObject(CRunningScript* script) __asm__("FUN_0030e2d0");
extern "C" s32 CommandSlideObject(CRunningScript* script) {
    CObjectPlaceable placeable;
    placeable.m_pMatrix = NULL;
    placeable.m_nFlags &= ~1ULL;

    CRunningScript_CollectParameters(
        reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 8, ScriptParams);
    CEntity* obj = static_cast<CEntity*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));

    const f32* scriptParams = reinterpret_cast<const f32*>(ScriptParams);
    const f32* stepParams = reinterpret_cast<const f32*>(&D_0050DF08);
    const f32 targetX = scriptParams[1];
    const f32 targetY = scriptParams[2];
    const f32 targetZ = scriptParams[3];
    const f32 stepX = stepParams[0];
    const f32 stepY = stepParams[1];
    const f32 stepZ = stepParams[2];
    s32 checkCollision = ScriptParams[7];

    CVectorPad pos = obj->m_matrix.pos;
    bool reached;

    if (pos.x == targetX && pos.y == targetY && pos.z == targetZ) {
        reached = true;
    } else {
        f32 dx = pos.x - targetX;
        if (dx >= 0.0f) {
            if (stepX < dx) {
                pos.x -= stepX;
            } else {
                pos.x = targetX;
            }
        } else {
            if (stepX < -dx) {
                pos.x += stepX;
            } else {
                pos.x = targetX;
            }
        }

        f32 dy = pos.y - targetY;
        if (dy >= 0.0f) {
            if (stepY < dy) {
                pos.y -= stepY;
            } else {
                pos.y = targetY;
            }
        } else {
            if (stepY < -dy) {
                pos.y += stepY;
            } else {
                pos.y = targetY;
            }
        }

        f32 dz = pos.z - targetZ;
        if (dz >= 0.0f) {
            if (stepZ < dz) {
                pos.z -= stepZ;
            } else {
                pos.z = targetZ;
            }
        } else {
            if (stepZ < -dz) {
                pos.z += stepZ;
            } else {
                pos.z = targetZ;
            }
        }

        bool blocked = false;
        if (checkCollision != 0) {
            placeable.m_matrix = obj->m_matrix;
            placeable.m_matrix.pos.x = pos.x;
            placeable.m_matrix.pos.y = pos.y;
            placeable.m_matrix.pos.z = pos.z;

            CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[obj->m_nModelIndex];
            CColModel* colModel = modelInfo->GetColModel();
            const CBox& box = colModel->m_boundBox;

            const CVectorPad corners[4] = {
                CVectorPad(box.m_vecMin.x, box.m_vecMin.y, box.m_vecMin.z),
                CVectorPad(box.m_vecMax.x, box.m_vecMin.y, box.m_vecMax.z),
                CVectorPad(box.m_vecMax.x, box.m_vecMax.y, box.m_vecMin.z),
                CVectorPad(box.m_vecMin.x, box.m_vecMax.y, box.m_vecMax.z),
            };

            const CVectorPad p0 = placeable.m_matrix * corners[0];
            const CVectorPad p1 = placeable.m_matrix * corners[1];
            const CVectorPad p2 = placeable.m_matrix * corners[2];
            const CVectorPad p3 = placeable.m_matrix * corners[3];

            f32 minX = p0.x;
            if (p1.x < minX) minX = p1.x;
            if (p2.x < minX) minX = p2.x;
            if (p3.x < minX) minX = p3.x;
            f32 maxX = p0.x;
            if (p1.x > maxX) maxX = p1.x;
            if (p2.x > maxX) maxX = p2.x;
            if (p3.x > maxX) maxX = p3.x;
            f32 minY = p0.y;
            if (p1.y < minY) minY = p1.y;
            if (p2.y < minY) minY = p2.y;
            if (p3.y < minY) minY = p3.y;
            f32 maxY = p0.y;
            if (p1.y > maxY) maxY = p1.y;
            if (p2.y > maxY) maxY = p2.y;
            if (p3.y > maxY) maxY = p3.y;

            s16 count = 0;
            CWorld_FindObjectsIntersectingAngledCollisionBox(minX, minY, maxX, maxY, &colModel->m_boundBox,
                         &placeable.m_matrix, &pos, &count, 2, NULL, 0, 1, 1, 0, 0);
            if (count >= 1) {
                blocked = true;
            }
        }

        if (blocked) {
            reached = true;
        } else {
            obj->Teleport(pos);
            reached = (pos.x == targetX && pos.y == targetY && pos.z == targetZ);
        }
    }

    if (script->m_bNotFlag != 0) {
        reached = !reached;
    }
    UpdatePowerUpCompareFlag(script, reached);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030e2d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 ScriptCmd_SlideObject(CRunningScript* script) __asm__("FUN_0030eaf0");
extern "C" s32 ScriptCmd_SlideObject(CRunningScript* script) {
    CObjectPlaceable placeable;
    CObjectPlaceable placeableCollision;
    placeable.m_pMatrix = NULL;
    placeable.m_nFlags &= ~1ULL;
    placeableCollision.m_pMatrix = NULL;
    placeableCollision.m_nFlags &= ~1ULL;

    f32* scriptParamsF = reinterpret_cast<f32*>(ScriptParams);
    CRunningScript_CollectParameters(reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 8, ScriptParams);
    CEntity* obj = reinterpret_cast<CEntity*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));

    f32 targetX = scriptParamsF[1];
    f32 targetY = scriptParamsF[2];
    f32 targetZ = scriptParamsF[3];
    f32 stepX = scriptParamsF[4];
    f32 stepY = scriptParamsF[5];
    f32 stepZ = scriptParamsF[6];
    s32 checkCollision = ScriptParams[7];

    placeable.m_matrix = obj->m_matrix;
    CVectorPad worldStep = placeable.m_matrix * CVectorPad(stepX, stepY, stepZ);
    f32 absStepX = __builtin_fabsf(worldStep.x);
    f32 absStepY = __builtin_fabsf(worldStep.y);
    f32 absStepZ = __builtin_fabsf(worldStep.z);

    CVectorPad pos = obj->m_matrix.pos;
    bool reached;

    if (pos.x == targetX && pos.y == targetY && pos.z == targetZ) {
        reached = true;
    } else {
        f32 dx = pos.x - targetX;
        if (dx >= 0.0f) {
            pos.x = (absStepX < dx) ? (pos.x - absStepX) : targetX;
        } else {
            pos.x = (absStepX < -dx) ? (pos.x + absStepX) : targetX;
        }

        f32 dy = pos.y - targetY;
        if (dy >= 0.0f) {
            pos.y = (absStepY < dy) ? (pos.y - absStepY) : targetY;
        } else {
            pos.y = (absStepY < -dy) ? (pos.y + absStepY) : targetY;
        }

        f32 dz = pos.z - targetZ;
        if (dz >= 0.0f) {
            pos.z = (absStepZ < dz) ? (pos.z - absStepZ) : targetZ;
        } else {
            pos.z = (absStepZ < -dz) ? (pos.z + absStepZ) : targetZ;
        }

        bool blocked = false;
        if (checkCollision != 0) {
            placeableCollision.m_matrix = obj->m_matrix;
            placeableCollision.m_matrix.pos.x = pos.x;
            placeableCollision.m_matrix.pos.y = pos.y;
            placeableCollision.m_matrix.pos.z = pos.z;

            CColModel* colModel =
                CModelInfo::ms_modelInfoPtrs[obj->m_nModelIndex]->GetColModel();
            CBox box = colModel->m_boundBox;

            CVectorPad corners[4];
            corners[0].x = box.m_vecMin.x;
            corners[0].y = box.m_vecMin.y;
            corners[0].z = box.m_vecMin.z;
            corners[1].x = box.m_vecMax.x;
            corners[1].y = box.m_vecMin.y;
            corners[1].z = box.m_vecMax.z;
            corners[2].x = box.m_vecMax.x;
            corners[2].y = box.m_vecMax.y;
            corners[2].z = box.m_vecMin.z;
            corners[3].x = box.m_vecMin.x;
            corners[3].y = box.m_vecMax.y;
            corners[3].z = box.m_vecMax.z;

            CVectorPad p0 = placeableCollision.m_matrix * corners[0];
            CVectorPad p1 = placeableCollision.m_matrix * corners[1];
            CVectorPad p2 = placeableCollision.m_matrix * corners[2];
            CVectorPad p3 = placeableCollision.m_matrix * corners[3];

            f32 minX = p0.x;
            if (p1.x < minX) minX = p1.x;
            if (p2.x < minX) minX = p2.x;
            if (p3.x < minX) minX = p3.x;
            f32 maxX = p0.x;
            if (p1.x > maxX) maxX = p1.x;
            if (p2.x > maxX) maxX = p2.x;
            if (p3.x > maxX) maxX = p3.x;
            f32 minY = p0.y;
            if (p1.y < minY) minY = p1.y;
            if (p2.y < minY) minY = p2.y;
            if (p3.y < minY) minY = p3.y;
            f32 maxY = p0.y;
            if (p1.y > maxY) maxY = p1.y;
            if (p2.y > maxY) maxY = p2.y;
            if (p3.y > maxY) maxY = p3.y;

            s16 count = 0;
            CWorld_FindObjectsIntersectingAngledCollisionBox(minX, minY, maxX, maxY, &colModel->m_boundBox,
                         &placeableCollision.m_matrix, &pos, &count, 2, NULL, 0, 1, 1, 0, 0);
            if (count >= 1) {
                blocked = true;
            }
        }

        if (blocked) {
            reached = true;
        } else {
            obj->Teleport(pos);
            reached = (pos.x == targetX && pos.y == targetY && pos.z == targetZ);
        }
    }

    if (script->m_bNotFlag != 0) {
        reached = !reached;
    }
    UpdatePowerUpCompareFlag(script, reached);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030eaf0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 ScriptCmd_AttachObjectToCar(CRunningScript* script) __asm__("FUN_0030f420");
extern "C" s32 ScriptCmd_AttachObjectToCar(CRunningScript* script) {
    CRunningScript_CollectParameters(reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 5, ScriptParams);
    CPhysical* obj = reinterpret_cast<CPhysical*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    CPhysical* car = reinterpret_cast<CPhysical*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1]));
    f32* scriptParamsF = reinterpret_cast<f32*>(ScriptParams);
    CVector offset;
    offset.x = scriptParamsF[2];
    offset.y = scriptParamsF[3];
    offset.z = scriptParamsF[4];
    PlacePhysicalRelativeToOtherPhysical(car, obj, &offset);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030f420);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" s32 ScriptCmd_RemoveObject(CRunningScript* script) __asm__("FUN_0030f4b0");
extern "C" s32 ScriptCmd_RemoveObject(CRunningScript* script) {
    CRunningScript_CollectParameters(reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 1, ScriptParams);
    CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]);
    u32 idx = PlayerInFocus;
    u32 handle = *reinterpret_cast<u32*>(gPlayers + idx * 400);
    AddTargettableObject(handle, ScriptParams[0]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030f4b0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CommandSetVisibilityOfClosestObjectOfType(CRunningScript* script) __asm__("FUN_0030f520");
s32 CommandSetVisibilityOfClosestObjectOfType(CRunningScript* script) {
    CRunningScript_CollectParameters(reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(script) + 0x10, 6, ScriptParams);
    f32* fParams = reinterpret_cast<f32*>(ScriptParams);
    f32 x = fParams[0];
    f32 y = fParams[1];
    f32 z = fParams[2];
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    f32 radius = *reinterpret_cast<f32*>(&D_0050DF04);
    f32 minDist = radius + radius;
    s32 model = *reinterpret_cast<s32*>(reinterpret_cast<u8*>(&D_0050DF04) + 4);
    if (model < 0) {
        model = *reinterpret_cast<s32*>(CTheScripts_UsedObjectArray + (-model) * 0x1C + 0x18);
    }
    CVectorPad pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    s16 count = 0;
    void* ents[16];
    CWorld_FindObjectsOfTypeInRange(radius, model, reinterpret_cast<f32*>(&pos), 1, &count, 16, ents, 1, 0);
    if (count == 0) {
        CWorld_FindObjectsOfTypeInRangeSectorList(radius, model, gWorldLists, reinterpret_cast<f32*>(&pos), 1, &count, 16, ents);
        if (count == 0) {
            s32 level = CTheZones_GetLevelFromPosition(TheZones, &pos);
            CWorld_FindObjectsOfTypeInRangeSectorList(radius, model,
                gWorldLists + (static_cast<s32>(static_cast<s16>(level))) * 4,
                reinterpret_cast<f32*>(&pos), 1, &count, 16, ents);
        }
    }
    CEntity* best = NULL;
    for (s32 i = 0; i < static_cast<s32>(count); i++) {
        CEntity* ent = static_cast<CEntity*>(ents[i]);
        f32 dx = ent->m_matrix.pos.x - x;
        f32 dy = ent->m_matrix.pos.y - y;
        f32 dz = ent->m_matrix.pos.z - z;
        f32 dist = CVectorSqrt(dx * dx + dy * dy + dz * dz);
        if (dist < minDist) {
            best = ent;
            minDist = dist;
        }
    }
    if (best != NULL) {
        if (ScriptParams[5] == 0) {
            best->m_nFlags &= ~0x80000ULL;
            CTheScripts_AddToInvisibilitySwapArray(best, 0, script);
        } else {
            best->m_nFlags |= 0x80000ULL;
            CTheScripts_AddToInvisibilitySwapArray(best, 1, script);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030f520);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CommandIsObjectVisible(CRunningScript* script) __asm__("FUN_0030f848");
s32 CommandIsObjectVisible(CRunningScript* script) {
    CRunningScript_CollectParameters(reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(script) + 0x10, 1, ScriptParams);
    CEntity* obj = static_cast<CEntity*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    bool flag = (obj->m_nFlags & 0x2080000ULL) != 0x80000ULL;
    if (script->m_bNotFlag != 0) {
        flag = !flag;
    }
    UpdatePowerUpCompareFlag(script, flag);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030f848);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CommandSetObjectVelocity(CRunningScript* script) __asm__("FUN_0030f930");
s32 CommandSetObjectVelocity(CRunningScript* script) {
    CRunningScript_CollectParameters(reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(script) + 0x10, 4, ScriptParams);
    void* obj = CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]);
    f32* fParams = reinterpret_cast<f32*>(ScriptParams);
    FUN_00356288(fParams[1] * 0.02f, fParams[2] * 0.02f, fParams[3] * 0.02f, obj);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030f930);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CommandSetObjectCollision(CRunningScript* script) __asm__("FUN_0030f9b0");
s32 CommandSetObjectCollision(CRunningScript* script) {
    CRunningScript_CollectParameters(reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(script) + 0x10, 2, ScriptParams);
    CObject* obj = static_cast<CObject*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    if (ScriptParams[1] != 0) {
        obj->m_nFlags |= 0x200ULL;
    } else {
        obj->m_nFlags &= ~0x200ULL;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030f9b0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CommandAddToObjectVelocity(CRunningScript* script) __asm__("FUN_0030fa30");
s32 CommandAddToObjectVelocity(CRunningScript* script) {
    CRunningScript_CollectParameters(reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(script) + 0x10, 4, ScriptParams);
    CPhysical* obj = static_cast<CPhysical*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    f32* fParams = reinterpret_cast<f32*>(ScriptParams);
    CVectorPad speed = obj->m_vecFrictionMoveSpeed;
    speed.x += fParams[1] * 0.02f;
    speed.y += fParams[2] * 0.02f;
    speed.z += fParams[3] * 0.02f;
    SetFrictionMoveSpeed(obj, &speed);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030fa30);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CommandSetObjectDynamic(CRunningScript* script) __asm__("FUN_0030faf0");
s32 CommandSetObjectDynamic(CRunningScript* script) {
    CRunningScript_CollectParameters(reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(script) + 0x10, 2, ScriptParams);
    CEntity* obj = static_cast<CEntity*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    u64 flags = obj->m_nFlags;
    if (ScriptParams[1] == 0) {
        if ((flags & 0x800ULL) == 0) {
            obj->m_nFlags = (flags & ~0x800ULL) | 0x800ULL;
            RemoveFromMovingList(obj);
        }
    } else if ((flags & 0x800ULL) != 0) {
        obj->m_nFlags = flags & ~0x800ULL;
        CPhysical_AddToMovingList(obj);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030faf0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 Command_DoesObjectExist(CRunningScript* script) __asm__("FUN_0030fba0");
extern "C" s32 Command_DoesObjectExist(CRunningScript* script) {
    CRunningScript_CollectParameters(reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 1, ScriptParams);
    CEntity* pObject = static_cast<CEntity*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    s32 nHandle = ScriptParams[0];
    bool bExists = pObject != NULL && static_cast<u32>((nHandle >> 8) - 1) < 0x1DAu;
    if (script->m_bNotFlag != 0) {
        bExists = !bExists;
    }
    UpdatePowerUpCompareFlag(script, bExists);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030fba0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 Command_GetOffsetFromObjectInWorldCoords(CRunningScript* script) __asm__("FUN_0030fc80");
extern "C" s32 Command_GetOffsetFromObjectInWorldCoords(CRunningScript* script) {
    CRunningScript_CollectParameters(reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 4, ScriptParams);
    CObject* pObject = static_cast<CObject*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    const f32* pfParams = reinterpret_cast<const f32*>(ScriptParams);
    f32* pfOut = reinterpret_cast<f32*>(ScriptParams);
    f32 fOffsetX = pfParams[1];
    f32 fOffsetY = pfParams[2];
    f32 fOffsetZ = pfParams[3];
    const CMatrix& mat = pObject->m_matrix;
    pfOut[0] = mat.right.x * fOffsetX + mat.up.x * fOffsetY + mat.at.x * fOffsetZ + mat.pos.x;
    pfOut[1] = mat.right.y * fOffsetX + mat.up.y * fOffsetY + mat.at.y * fOffsetZ + mat.pos.y;
    pfOut[2] = mat.right.z * fOffsetX + mat.up.z * fOffsetY + mat.at.z * fOffsetZ + mat.pos.z;
    reinterpret_cast<void (*)(u8*, u8*, s32)>(CRunningScript_StoreParameters)(reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 3);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030fc80);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 Command_SetObjectFlag36(CRunningScript* script) __asm__("FUN_0030fdf8");
extern "C" s32 Command_SetObjectFlag36(CRunningScript* script) {
    CRunningScript_CollectParameters(reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 2, ScriptParams);
    CObject* pObject = static_cast<CObject*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    if (ScriptParams[1] != 0) {
        pObject->m_nFlags |= 0x1000000000ULL;
    } else {
        pObject->m_nFlags &= ~0x1000000000ULL;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030fdf8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 ScriptCmd_SetObjectRotation(CRunningScript* script) __asm__("FUN_0030fe80");
extern "C" s32 ScriptCmd_SetObjectRotation(CRunningScript* script) {
    CRunningScript_CollectParameters(
        reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 4, ScriptParams);
    CEntity* pEntity = static_cast<CEntity*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    CWorld_Remove(pEntity, 2);

    const f32 fOldX = pEntity->m_matrix.pos.x;
    const f32 fOldY = pEntity->m_matrix.pos.y;
    const f32 fOldZ = pEntity->m_matrix.pos.z;

    const f32* pParams = reinterpret_cast<const f32*>(ScriptParams);
    const f32 fRotX = pParams[1] * 0.017453294f;
    const f32 fRotY = pParams[2] * 0.017453294f;
    const f32 fRotZ = pParams[3] * 0.017453294f;
    pEntity->m_matrix.SetRotate(fRotX, fRotY, fRotZ);
    pEntity->m_matrix.pos.x = fOldX;
    pEntity->m_matrix.pos.y = fOldY;
    pEntity->m_matrix.pos.z = fOldZ;

    pEntity->UpdateRW();
    pEntity->UpdateRwFrame();
    CWorld_Add(pEntity);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030fe80);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 ScriptCmd_SetObjectCollisionFlag(CRunningScript* script) __asm__("FUN_003100d8");
extern "C" s32 ScriptCmd_SetObjectCollisionFlag(CRunningScript* script) {
    CRunningScript_CollectParameters(
        reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 2, ScriptParams);
    CObject* pObject = static_cast<CObject*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    const u64 kCollisionFlag = 0x10000ULL;
    if (ScriptParams[1] != 0) {
        pObject->m_nFlags = (pObject->m_nFlags & ~kCollisionFlag) | kCollisionFlag;
    } else {
        pObject->m_nFlags &= ~kCollisionFlag;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003100d8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 ScriptCmd_HasObjectBeenDamaged(CRunningScript* script) __asm__("FUN_00310168");
extern "C" s32 ScriptCmd_HasObjectBeenDamaged(CRunningScript* script) {
    CRunningScript_CollectParameters(
        reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 1, ScriptParams);
    CPhysical* pObject = reinterpret_cast<CPhysical*>(
        CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    script->UpdateCompareFlag(pObject->m_nCollisionRecords != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310168);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 ScriptCmd_IsObjectCollidingWithEntity(CRunningScript* script) __asm__("FUN_00310238");
extern "C" s32 ScriptCmd_IsObjectCollidingWithEntity(CRunningScript* script) {
    CRunningScript_CollectParameters(
        reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 2, ScriptParams);
    CPhysical* pObject = reinterpret_cast<CPhysical*>(
        CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    CEntity* pEntity = reinterpret_cast<CEntity*>(
        CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1]));
    bool bResult = pObject->GetHasCollidedWith(pEntity);
    if (script->m_bNotFlag != 0) {
        bResult = !bResult;
    }
    UpdatePowerUpCompareFlag(script, bResult);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310238);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" s32 ScriptCmd_ClearObjectCollisionRecords(CRunningScript* script) __asm__("FUN_00310330");
extern "C" s32 ScriptCmd_ClearObjectCollisionRecords(CRunningScript* script) {
    CRunningScript_CollectParameters(
        reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 1, ScriptParams);
    CPhysical* pObject = reinterpret_cast<CPhysical*>(
        CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    pObject->m_nCollisionRecords = 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310330);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 ScriptCmd_IsObjectPhysicalFlag40Set(CRunningScript* script) __asm__("FUN_00310378");
extern "C" s32 ScriptCmd_IsObjectPhysicalFlag40Set(CRunningScript* script) {
    CRunningScript_CollectParameters(
        reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 1, ScriptParams);
    CPhysical* pObject = reinterpret_cast<CPhysical*>(
        CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    bool bResult = pObject != NULL && pObject->m_bIsInWater != 0;
    if (script->m_bNotFlag != 0) {
        bResult = !bResult;
    }
    UpdatePowerUpCompareFlag(script, bResult);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310378);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" s32 ScriptCmd_SetObjectCollidingEntity(CRunningScript* script) __asm__("FUN_00310460");
extern "C" s32 ScriptCmd_SetObjectCollidingEntity(CRunningScript* script) {
    CRunningScript_CollectParameters(
        reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 2, ScriptParams);
    CObject* pObject = reinterpret_cast<CObject*>(
        CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    pObject->m_pCollidingEntity = reinterpret_cast<CEntity*>(
        CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1]));
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310460);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 ScriptCmd_CheckPointInArea(CRunningScript* script) __asm__("FUN_003104c8");
extern "C" s32 ScriptCmd_CheckPointInArea(CRunningScript* script) {
    CRunningScript_CollectParameters(
        reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 3, ScriptParams);
    const f32* pParams = reinterpret_cast<const f32*>(ScriptParams);
    bool bResult = CGlass_HasGlassBeenShatteredAtCoors(pParams[0], pParams[1], pParams[2]) != 0;
    if (script->m_bNotFlag != 0) {
        bResult = !bResult;
    }
    UpdatePowerUpCompareFlag(script, bResult);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003104c8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 ScriptCmd_SetObjectDynamic(CRunningScript* script) __asm__("FUN_003105a0");
extern "C" s32 ScriptCmd_SetObjectDynamic(CRunningScript* script) {
    const u64 kPhysicalFlag62 = 0x4000000000000000ULL;
    const u64 kPhysicalInfiniteMass = 0x0000000400000000ULL;
    typedef void (*DetachDynamicFn)(CPhysical*);

    CRunningScript_CollectParameters(
        reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 2, ScriptParams);
    CPhysical* pObject = static_cast<CPhysical*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    if (ScriptParams[1] == 0) {
        pObject->m_nPhysicalFlags &= ~kPhysicalFlag62;
        if (IsPosInCurrentZone(&pObject->m_matrix.pos) == 0) {
            pObject->m_bFlag52 = false;
            reinterpret_cast<DetachDynamicFn*>(pObject->m_vtable)[0x58 / 4](pObject);
        }
        pObject->m_nPhysicalFlags &= ~kPhysicalInfiniteMass;
    } else {
        pObject->m_nPhysicalFlags |= kPhysicalFlag62 | kPhysicalInfiniteMass;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003105a0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 FUN_003106a8(u8* p) {
    CRunningScript_CollectParameters(p, p + 0x10, 4, ScriptParams);
    CPhysical* obj = (CPhysical*)CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]);
    obj->m_vecMoveSpeed = CVectorPad(
        *(f32*)&ScriptParams[1] * 0.02f,
        *(f32*)&ScriptParams[2] * 0.02f,
        *(f32*)&ScriptParams[3] * 0.02f);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003106a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 CmdSetObjectMass(CRunningScript* script) __asm__("FUN_00310750");
extern "C" s32 CmdSetObjectMass(CRunningScript* script) {
    CRunningScript_CollectParameters(
        reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 4, ScriptParams);
    CPhysical* pObject = static_cast<CPhysical*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    const f32* pParams = reinterpret_cast<const f32*>(ScriptParams);
    const f32 fMass = pParams[1];
    pObject->m_fMass = fMass;
    pObject->m_fTurnMass = pParams[2];
    pObject->m_fAirResistance = pParams[3];
    if (fMass < 99998.0f) {
        pObject->m_bAffectedByGravity = true;
        pObject->m_bInfiniteMass = false;
        pObject->m_phy_flagA08 = false;
    } else {
        pObject->m_bAffectedByGravity = false;
        pObject->m_bInfiniteMass = true;
        pObject->m_phy_flagA08 = true;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310750);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" s32 FUN_00310840(u8* p) {
    CRunningScript_CollectParameters(p, p + 0x10, 2, ScriptParams);
    CEntity* obj = (CEntity*)CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]);
    obj->m_nStatus = ScriptParams[1];
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310840);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 CmdHasObjectBeenDamagedByWeapon(CRunningScript* script) __asm__("FUN_003108b8");
extern "C" s32 CmdHasObjectBeenDamagedByWeapon(CRunningScript* script) {
    CRunningScript_CollectParameters(
        reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 2, ScriptParams);
    CEntity* pObject = static_cast<CEntity*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    bool bDamaged = false;
    if (pObject != NULL) {
        const s32 nWeaponType = ScriptParams[1];
        if (static_cast<u32>(nWeaponType - 0x31) < 2u) {
            bDamaged = CheckMissionZonePair(script, pObject->m_nLastWeaponDamaged, nWeaponType) != 0;
        } else {
            bDamaged = pObject->m_nLastWeaponDamaged == nWeaponType;
        }
    }
    script->UpdateCompareFlag(bDamaged);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003108b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" s32 CmdClearObjectLastWeaponDamage(CRunningScript* script) __asm__("FUN_003109c8");
extern "C" s32 CmdClearObjectLastWeaponDamage(CRunningScript* script) {
    CRunningScript_CollectParameters(
        reinterpret_cast<u8*>(script), reinterpret_cast<u8*>(&script->m_nIp), 1, ScriptParams);
    CEntity* pObject = static_cast<CEntity*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    if (pObject != NULL) {
        pObject->m_nLastWeaponDamaged = -1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003109c8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 SetObjectProofs(u8* scriptData) __asm__("FUN_00310a20");
extern "C" s32 SetObjectProofs(u8* scriptData) {
    CRunningScript_CollectParameters(scriptData, scriptData + 0x10, 6, ScriptParams);
    CObject* pObject = (CObject*)CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]);
    if (ScriptParams[1] != 0) {
        pObject->m_nFlags |= 0x04000000ULL;
    } else {
        pObject->m_nFlags &= ~0x04000000ULL;
    }
    if (ScriptParams[2] != 0) {
        pObject->m_nFlags |= 0x08000000ULL;
    } else {
        pObject->m_nFlags &= ~0x08000000ULL;
    }
    if (ScriptParams[3] != 0) {
        pObject->m_nFlags |= 0x00040000ULL;
    } else {
        pObject->m_nFlags &= ~0x00040000ULL;
    }
    if (ScriptParams[4] != 0) {
        pObject->m_nFlags |= 0x10000000ULL;
    } else {
        pObject->m_nFlags &= ~0x10000000ULL;
    }
    if (ScriptParams[5] != 0) {
        pObject->m_nFlags |= 0x20000000ULL;
    } else {
        pObject->m_nFlags &= ~0x20000000ULL;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310a20);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" s32 SetObjectOnlyDamagedByPlayer(u8* scriptData) __asm__("FUN_00310b60");
extern "C" s32 SetObjectOnlyDamagedByPlayer(u8* scriptData) {
    CRunningScript_CollectParameters(scriptData, scriptData + 0x10, 1, ScriptParams);
    CObject* pObject = (CObject*)CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]);
    pObject->m_nFlags |= 0x02000000ULL;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310b60);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 DeleteObjectsInArea(u8* scriptData) __asm__("FUN_00310bb8");
extern "C" s32 DeleteObjectsInArea(u8* scriptData) {
    CRunningScript_CollectParameters(scriptData, scriptData + 0x10, 6, ScriptParams);
    f32* pArea = (f32*)ScriptParams;

    CPool* pObjectPool = ms_pObjectPool;
    for (s32 i = pObjectPool->m_nSize - 1; i >= 0; i--) {
        CObject* pObject = (CObject*)pObjectPool->GetSlotRaw(i, 0x220);
        if (pObject != NULL && pObject->CanBeDeleted() &&
            pObject->IsWithinArea(pArea[0], pArea[1], pArea[2], pArea[3], pArea[4], pArea[5])) {
            ((void (*)(CEntity*))((void**)pObject->m_vtable)[0x28 / 4])(pObject);
            CWorld_Remove(pObject, 1);
            pObject->DestroyEntity(3);
        }
    }

    CPool* pDummyPool = gDummyPool;
    for (s32 i = pDummyPool->m_nSize - 1; i >= 0; i--) {
        CDummy* pDummy = (CDummy*)pDummyPool->GetSlotRaw(i, 0x60);
        if (pDummy != NULL && pDummy->IsObject() &&
            pDummy->IsWithinArea(pArea[0], pArea[1], pArea[2], pArea[3], pArea[4], pArea[5])) {
            ((void (*)(CEntity*))((void**)pDummy->m_vtable)[0x28 / 4])(pDummy);
            CWorld_Remove(pDummy, 1);
            pDummy->DestroyEntity(3);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310bb8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 CmdAttachObjectToEntity(u8* script) __asm__("FUN_00310e00");
extern "C" s32 CmdAttachObjectToEntity(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 5, ScriptParams);
    CObject* obj = (CObject*)CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]);
    CEntity* entity = (CEntity*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1]);
    f32* params = (f32*)ScriptParams;
    CVector offset;
    offset.x = params[2];
    offset.y = params[3];
    offset.z = params[4];
    obj->AttachToEntity(entity, &offset, (u8)-1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310e00);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" s32 CmdDetachObject(u8* script) __asm__("FUN_00310e90");
extern "C" s32 CmdDetachObject(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 1, ScriptParams);
    CObject* obj = (CObject*)CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]);
    if (obj != NULL && obj->m_pAttachedTo != NULL) {
        obj->DetachFromEntity();
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310e90);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 CmdGetObjectRotation(u8* script) __asm__("FUN_00310ef8");
extern "C" s32 CmdGetObjectRotation(u8* script) {
    const f32 kRadToDeg = 57.295776f;
    CRunningScript_CollectParameters(script, script + 0x10, 1, ScriptParams);
    CEntity* entity = (CEntity*)CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]);

    f32 pitchInput = entity->m_matrix.up.z;
    if (pitchInput < -1.0f) {
        pitchInput = -1.0f;
    } else if (pitchInput > 1.0f) {
        pitchInput = 1.0f;
    }
    f32 pitch = Asin(pitchInput) * kRadToDeg;

    f32 yaw = 0.0f;
    if (-entity->m_matrix.up.x != 0.0f || entity->m_matrix.up.y != 0.0f) {
        yaw = CVectorAtan2(-entity->m_matrix.up.x, entity->m_matrix.up.y);
    }
    yaw *= kRadToDeg;

    f32 roll = 0.0f;
    if (-entity->m_matrix.right.z != 0.0f || entity->m_matrix.at.z != 0.0f) {
        roll = CVectorAtan2(-entity->m_matrix.right.z, entity->m_matrix.at.z);
    }
    roll *= kRadToDeg;

    if (roll < 0.0f) {
        roll += 360.0f;
    } else if (roll > 360.0f) {
        roll -= 360.0f;
    }
    if (pitch < 0.0f) {
        pitch += 360.0f;
    } else if (pitch > 360.0f) {
        pitch -= 360.0f;
    }
    if (yaw < 0.0f) {
        yaw += 360.0f;
    } else if (yaw > 360.0f) {
        yaw -= 360.0f;
    }

    f32* outParams = (f32*)ScriptParams;
    outParams[0] = roll;
    outParams[1] = pitch;
    outParams[2] = yaw;
    CRunningScript_StoreParameters(script, script + 0x10, 3, ScriptParams);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310ef8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 ScriptCmd_SetObjectRotationXYZ(u8* pScript) __asm__("FUN_00311150");
extern "C" s32 ScriptCmd_SetObjectRotationXYZ(u8* pScript) {
    const f32 degToRad = 0.017453294f;
    u8* pIp = pScript + 0x10;
    CRunningScript_CollectParameters(pScript, pIp, 4, ScriptParams);
    CEntity* pObject = (CEntity*)CObjectPool_GetAt(CPools::GetObjectPool(), ScriptParams[0]);
    f32* fParams = (f32*)ScriptParams;
    FUN_0047aac8(pObject, fParams[2] * degToRad, fParams[1] * degToRad, fParams[3] * degToRad);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00311150);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" u64 ScriptCmd_CallFunction(CRunningScript* pScript, u32 nCommand) __asm__("FUN_003111e8");
extern "C" u64 ScriptCmd_CallFunction(CRunningScript* pScript, u32 nCommand) {
    ObjectInAreaCheckCommand(reinterpret_cast<u8*>(pScript), nCommand, &pScript->m_nIp);
    return 0;
}
#else
extern "C" u64 FUN_003111e8(s32 a, u32 b) {
    ObjectInAreaCheckCommand((u8*)a, b, (u32*)(a + 0x10));
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 ScriptCmd_FindObjectInArea(u8* pScript) __asm__("FUN_00311208");
extern "C" s32 ScriptCmd_FindObjectInArea(u8* pScript) {
    u8* pIp = pScript + 0x10;
    CRunningScript_CollectParameters(pScript, pIp, 4, ScriptParams);
    CPool* pObjectPool = CPools::GetObjectPool();
    f32* fParams = (f32*)ScriptParams;
    s32 nHandle = -1;
    for (s32 i = pObjectPool->m_nSize - 1; i != -1 && nHandle == -1; i--) {
        CObject* pObject = pObjectPool->GetSlot<CObject>(i);
        if (pObject != NULL &&
            pObject->IsWithinArea(fParams[0], fParams[1], fParams[2], fParams[3])) {
            nHandle = CPool_GetObjectIndex(pObjectPool, pObject);
        }
    }
    ScriptParams[0] = nHandle;
    CRunningScript_StoreParameters(pScript, pIp, 1, ScriptParams);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00311208);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 ScriptCmd_SetObjectCollisionDamageMultiplier(u8* pScript) __asm__("FUN_00311350");
extern "C" s32 ScriptCmd_SetObjectCollisionDamageMultiplier(u8* pScript) {
    u8* pIp = pScript + 0x10;
    CRunningScript_CollectParameters(pScript, pIp, 3, ScriptParams);
    CObject* pObject = (CObject*)CObjectPool_GetAt(CPools::GetObjectPool(), ScriptParams[0]);
    if (ScriptParams[2] == 0) {
        pObject->m_nFlags &= ~0x200ULL;
        pObject->m_nCollisionDamageEffect = 0;
    } else {
        f32* fParams = (f32*)ScriptParams;
        pObject->m_nFlags = (pObject->m_nFlags & ~0x200ULL) | 0x200ULL;
        pObject->m_fCollisionDamageMultiplier = fParams[1];
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00311350);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 ScriptCmd_SetObjectHealth(u8* pScript) __asm__("FUN_003113e0");
extern "C" s32 ScriptCmd_SetObjectHealth(u8* pScript) {
    CRunningScript_CollectParameters(pScript, pScript + 0x10, 2, ScriptParams);
    CObject* pObject = (CObject*)CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]);
    pObject->m_nHealth = (s8)ScriptParams[1];
    pObject->m_nFlags = (pObject->m_nFlags & ~0x40000ULL) | 0x200ULL;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003113e0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" s32 ScriptCmd_GetObjectHealth(u8* pScript) __asm__("FUN_00311460");
extern "C" s32 ScriptCmd_GetObjectHealth(u8* pScript) {
    u8* pIp = pScript + 0x10;
    CRunningScript_CollectParameters(pScript, pIp, 1, ScriptParams);
    CObject* pObject = (CObject*)CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]);
    ScriptParams[0] = pObject->m_nHealth;
    CRunningScript_StoreParameters(pScript, pIp, 1, ScriptParams);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00311460);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 ScriptCmd_CreateObjectSegment(u8* pScript) __asm__("FUN_003114d8");
extern "C" s32 ScriptCmd_CreateObjectSegment(u8* pScript) {
    CRunningScript_CollectParameters(pScript, pScript + 0x10, 10, ScriptParams);

    f32* fParams = (f32*)ScriptParams;
    CVector vecStart;
    vecStart.x = fParams[1];
    vecStart.y = fParams[2];
    vecStart.z = fParams[3];
    if (vecStart.z == -100.0f || vecStart.z <= -250.0f) {
        vecStart.z = CWorld_FindGroundZForCoord(vecStart.x, vecStart.y);
    }

    f32* fPos2 = (f32*)&D_0050DF08;
    CVector vecEnd;
    vecEnd.x = fPos2[0];
    vecEnd.y = fPos2[1];
    vecEnd.z = fPos2[2];
    if (vecEnd.z == -100.0f || vecEnd.z <= -250.0f) {
        vecEnd.z = CWorld_FindGroundZForCoord(vecEnd.x, vecEnd.y);
    }

    f32 fRadius = *(f32*)&D_0050DF14;
    s32 nEntityHandle = ((s32*)&D_0050DF14)[1];
    void* pEntity = NULL;
    if (nEntityHandle != -1) {
        pEntity = (void*)CVehiclePool_GetAt(ms_pVehiclePool, nEntityHandle);
    }
    s32 nExtra = *(s32*)&D_0050DF1C;

    s32 nHandle = ScriptParams[0];
    ScriptParams[0] = AddProjectileTowardTarget(fRadius, pEntity, nHandle, &vecStart, &vecEnd, nExtra);
    CRunningScript_StoreParameters(pScript, pScript + 0x10, 1, ScriptParams);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003114d8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 ScriptCommand_AttachObjectToEntity(u8* pScript) __asm__("FUN_00311678");
extern "C" s32 ScriptCommand_AttachObjectToEntity(u8* pScript) {
    CRunningScript_CollectParameters(pScript, pScript + 0x10, 6, ScriptParams);
    CObject* pObject = (CObject*)CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]);
    CEntity* pEntity = (CEntity*)CPedPool_GetAt(ms_pPedPool, ScriptParams[1]);
    const f32* pFloatParams = (const f32*)ScriptParams;
    CVector vecOffset;
    vecOffset.x = pFloatParams[3];
    vecOffset.y = pFloatParams[4];
    vecOffset.z = pFloatParams[5];
    FUN_00132198(pObject, pEntity, &vecOffset, ScriptParams[2]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00311678);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" u64 ScriptCmd_ClearAllObjects(CRunningScript* pScript) __asm__("FUN_00311708");
extern "C" u64 ScriptCmd_ClearAllObjects(CRunningScript* pScript) {
    FUN_00310e90(reinterpret_cast<u8*>(pScript));
    return 0;
}
#else
extern "C" u64 FUN_00311708(u8* p) {
    FUN_00310e90(p);
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 ScriptCommand_IsObjectDestroyed(CRunningScript* pScript) __asm__("FUN_00311728");
extern "C" s32 ScriptCommand_IsObjectDestroyed(CRunningScript* pScript) {
    CRunningScript_CollectParameters(
        reinterpret_cast<u8*>(pScript), reinterpret_cast<u8*>(&pScript->m_nIp), 1, ScriptParams);
    const s32 nHandle = ScriptParams[0];
    CObject* pObject = static_cast<CObject*>(CObjectPool_GetAt(ms_pObjectPool, nHandle));
    bool bDestroyed = pObject == NULL || static_cast<u32>((nHandle >> 8) - 1) >= 0x1DAu ||
                      pObject->m_nHealth == 0;
    if (pScript->m_bNotFlag != 0) {
        bDestroyed = !bDestroyed;
    }
    UpdatePowerUpCompareFlag(pScript, bDestroyed);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00311728);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 ScriptCommand_CreateSphereOrTrigger(u8* pScript) __asm__("FUN_00311820");
extern "C" s32 ScriptCommand_CreateSphereOrTrigger(u8* pScript) {
    CRunningScript_CollectParameters(pScript, pScript + 0x10, 10, ScriptParams);

    const f32* pFloatParams = (const f32*)ScriptParams;
    f32 fStartX = pFloatParams[1];
    f32 fStartY = pFloatParams[2];
    f32 fStartZ = pFloatParams[3];
    if (fStartZ == -100.0f || fStartZ <= -250.0f) {
        fStartZ = CWorld_FindGroundZForCoord(fStartX, fStartY);
    }

    f32 fEndX = pFloatParams[4];
    f32 fEndY = pFloatParams[5];
    f32 fEndZ = pFloatParams[6];
    if (fEndZ == -100.0f || fEndZ <= -250.0f) {
        fEndZ = CWorld_FindGroundZForCoord(fEndX, fEndY);
    }

    f32 fRadius = pFloatParams[7];
    s32 nEntityHandle = ScriptParams[8];
    void* pEntity = NULL;
    if (nEntityHandle != -1) {
        pEntity = CPedPool_GetAt(ms_pPedPool, nEntityHandle);
    }
    s32 nExtra = ScriptParams[9];

    CVector vecStart;
    vecStart.x = fStartX;
    vecStart.y = fStartY;
    vecStart.z = fStartZ;
    CVector vecEnd;
    vecEnd.x = fEndX;
    vecEnd.y = fEndY;
    vecEnd.z = fEndZ;

    s32 nHandle = ScriptParams[0];
    ScriptParams[0] = AddProjectileTowardTarget(fRadius, pEntity, nHandle, &vecStart, &vecEnd, nExtra);
    CRunningScript_StoreParameters(pScript, pScript + 0x10, 1, ScriptParams);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00311820);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" s32 ProcessCommandSetObjectFlag28(u8* script) __asm__("FUN_003119c0");
extern "C" s32 ProcessCommandSetObjectFlag28(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 1, ScriptParams);
    s32 handle = ScriptParams[0];
    CObject* obj = static_cast<CObject*>(CObjectPool_GetAt(ms_pObjectPool, handle));
    obj->m_nObjectFlags |= 0x10000000ULL;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003119c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void ReportCollision(f32 colVol, f32 colLevel, cAudioManager* audio,
                                CEntity* entA, CEntity* entB, u8 surfA, u8 surfB) __asm__("FUN_00311a18");
extern "C" void ReportCollision(f32 colVol, f32 colLevel, cAudioManager* audio,
                                CEntity* entA, CEntity* entB, u8 surfA, u8 surfB) {
    if (audio->m_bIsInitialised == 0) {
        return;
    }
    if (audio->m_nLastAudioEntity < 0) {
        return;
    }
    if (audio->m_bIsPaused != 0) {
        return;
    }
    if (colLevel < 0.0016f && colVol < 0.01f) {
        return;
    }
    CVectorPad posA, posB;
    if (entA->GetEntityTypeMask() == 2) {
        posA = entB->m_matrix.pos;
        posB = posA;
    } else if (entB->GetEntityTypeMask() == 2) {
        posA = entA->m_matrix.pos;
        posB = posA;
    } else {
        posA = entA->m_matrix.pos;
        posB = entB->m_matrix.pos;
    }
    CVectorPad center;
    center.x = (posA.x + posB.x) * 0.5f;
    center.y = (posA.y + posB.y) * 0.5f;
    center.z = (posA.z + posB.z) * 0.5f;
    f32 distSq = FUN_001b56c0(audio, &center);
    if (distSq < 2500.0f) {
        PowerUpAudioEventTable* table =
            reinterpret_cast<PowerUpAudioEventTable*>(reinterpret_cast<u8*>(audio) + 0x70F0);
        table->m_sStaging.m_nOwnerA = reinterpret_cast<u32>(entA);
        table->m_sStaging.m_nOwnerB = reinterpret_cast<u32>(entB);
        table->m_sStaging.m_nEventA = surfA;
        table->m_sStaging.m_nEventB = surfB;
        table->m_sStaging.m_fUnk0C = colVol;
        table->m_sStaging.m_fLevel = colLevel;
        table->m_sStaging.m_vecPos = center;
        table->m_sStaging.m_fDistanceSqr = distSq;
        AddAudioCollisionEvent(table);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00311a18);
#endif

INCLUDE_ASM("asm/nonmatchings/powerups", func_00311CA8);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void AddAudioCollisionEvent(PowerUpAudioEventTable* table) __asm__("FUN_00311cb0");
extern "C" void AddAudioCollisionEvent(PowerUpAudioEventTable* table) {
    u8 index = table->m_nCount;
    if (index < 14) {
        table->m_nCount = static_cast<u8>(index + 1);
    } else {
        index = table->m_aOrder[13];
        if (table->m_aSlots[index].m_fDistanceSqr <= table->m_sStaging.m_fDistanceSqr) {
            return;
        }
    }
    table->m_aSlots[index] = table->m_sStaging;
    for (u8 i = 0; i < index; i++) {
        if (table->m_sStaging.m_fDistanceSqr <
            table->m_aSlots[table->m_aOrder[i]].m_fDistanceSqr) {
            MemMoveBytes(&table->m_aOrder[i + 1], &table->m_aOrder[i], 13 - i);
            table->m_aOrder[i] = index;
            return;
        }
    }
    table->m_aOrder[index] = index;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00311cb0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void ProcessActiveCollisions(cAudioManager* audio) __asm__("FUN_00311db8");
extern "C" void ProcessActiveCollisions(cAudioManager* audio) {
    PowerUpAudioEventTable* table =
        reinterpret_cast<PowerUpAudioEventTable*>(reinterpret_cast<u8*>(audio) + 0x70F0);
    audio->m_sQueueSample.m_nEntityIndex = audio->m_nLastAudioEntity;
    u8 matchedPrimary[14];
    u8 matchedSecondary[14];
    for (u8 i = 0; i < 14; i++) {
        matchedPrimary[i] = 0;
        matchedSecondary[i] = 0;
    }
    if (table->m_nCount != 0) {
        for (u8 i = 0; i < table->m_nCount; i++) {
            u8 primaryIndex = table->m_aOrder[i];
            PowerUpAudioEvent& primary = table->m_aSlots[primaryIndex];
            for (u8 j = 0; j < 14; j++) {
                PowerUpAudioEvent& secondary = table->m_aSlotsAlt[j];
                if (primary.m_nOwnerA == secondary.m_nOwnerA &&
                    primary.m_nOwnerB == secondary.m_nOwnerB &&
                    primary.m_nEventA == secondary.m_nEventA &&
                    primary.m_nEventB == secondary.m_nEventB) {
                    matchedPrimary[primaryIndex] = 1;
                    matchedSecondary[j] = 1;
                    secondary.m_nFadeInTicks++;
                    primary.m_nFadeInTicks = secondary.m_nFadeInTicks;
                    ProcessScrapeCollisionSound(audio, &primary, j);
                    break;
                }
            }
        }
    }
    for (u8 i = 0; i < 14; i++) {
        if (matchedSecondary[i] == 0) {
            PowerUpAudioEvent& secondary = table->m_aSlotsAlt[i];
            secondary.m_fDistanceSqr = 0.0f;
            secondary.m_nOwnerA = 0;
            secondary.m_nOwnerB = 0;
            secondary.m_nEventA = 0;
            secondary.m_nEventB = 0;
            secondary.m_fLevel = 0.0f;
            secondary.m_fUnk0C = 0.0f;
            secondary.m_vecPos.x = 0.0f;
            secondary.m_vecPos.y = 0.0f;
            secondary.m_vecPos.z = 0.0f;
        }
    }
    if (table->m_nCount != 0) {
        for (u8 i = 0; i < table->m_nCount; i++) {
            u8 primaryIndex = table->m_aOrder[i];
            if (matchedPrimary[primaryIndex] == 0) {
                PowerUpAudioEvent& primary = table->m_aSlots[primaryIndex];
                u8 freeIndex = 0;
                for (; freeIndex < 14; freeIndex++) {
                    if (matchedSecondary[freeIndex] == 0) {
                        PowerUpAudioEvent& secondary = table->m_aSlotsAlt[freeIndex];
                        secondary.m_nFadeInTicks = 1;
                        secondary.m_nOwnerA = primary.m_nOwnerA;
                        secondary.m_nOwnerB = primary.m_nOwnerB;
                        secondary.m_nEventA = primary.m_nEventA;
                        secondary.m_nEventB = primary.m_nEventB;
                        break;
                    }
                }
                ProcessImpactCollisionSound(audio, &primary);
                ProcessScrapeCollisionSound(audio, &primary, freeIndex);
            }
        }
    }
    for (u8 i = 0; i < 14; i++) {
        table->m_aOrder[i] = 14;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00311db8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void ProcessImpactCollisionSound(cAudioManager* audio, PowerUpAudioEvent* event) __asm__("FUN_00312070");
extern "C" void ProcessImpactCollisionSound(cAudioManager* audio, PowerUpAudioEvent* event) {
    u32 i = 0;
    do {
        u8 surface;
        u8 other;
        if (i == 0) {
            surface = event->m_nEventA;
            other = event->m_nEventB;
        } else {
            surface = event->m_nEventB;
            other = event->m_nEventA;
        }

        f32 level = DispatchCollisionSoundStrength(audio, surface, event->m_fUnk0C);
        if (surface == 6) {
            if (other == 0x11) {
                level *= 0.25f;
            }
            if (level < 0.6f) {
                level = level + level;
                surface = 10;
                if (level > 1.0f) {
                    level = 1.0f;
                }
            }
        }
        if (surface == 0xD && level < 0.8f) {
            level = 0.8f;
        }
        if ((surface == 0xE || surface == 0x10 || surface == 0xD) && other == 0x11) {
            level = 0.2f;
        }

        u32 volume = 0x7f;
        if (surface != 0x11) {
            volume = static_cast<u32>(static_cast<s32>(level * 40.0f)) & 0xff;
        }
        if (volume != 0) {
            f32 distance = CVectorSqrt(event->m_fDistanceSqr);
            audio->m_sQueueSample.m_fDistance = distance;
            u8 adjustedVolume = static_cast<u8>(ComputeVolume(50.0f, distance, audio, volume));
            audio->m_sQueueSample.m_nVolume = adjustedVolume;
            if (adjustedVolume != 0) {
                u32 sample = D_004B57C0[surface];
                audio->m_sQueueSample.m_nSampleIndex = sample;
                switch (sample) {
                case 0x5D:
                case 0x6E:
                    audio->m_sQueueSample.m_nSampleIndex +=
                        (audio->m_anRandomTable[3] + i) & 1;
                    break;
                case 0x5F:
                    audio->m_sQueueSample.m_nSampleIndex +=
                        (audio->m_anRandomTable[1] + i) & 3;
                    break;
                case 0x63:
                    audio->m_sQueueSample.m_nSampleIndex +=
                        (audio->m_anRandomTable[0] + i) & 3;
                    break;
                case 0x71:
                case 0x7F:
                    audio->m_sQueueSample.m_nSampleIndex +=
                        (audio->m_anRandomTable[4] + i) & 1;
                    break;
                case 0x75:
                    audio->m_sQueueSample.m_nSampleIndex +=
                        (audio->m_anRandomTable[3] + i) % 3;
                    break;
                case 0x79:
                    audio->m_sQueueSample.m_nSampleIndex +=
                        (audio->m_anRandomTable[2] + i) % 3;
                    break;
                case 0x7C:
                    audio->m_sQueueSample.m_nSampleIndex +=
                        (audio->m_anRandomTable[1] + i) % 3;
                    break;
                default:
                    break;
                }

                u32 frequency;
                switch (surface) {
                case 7:
                    frequency = 0x34BC;
                    break;
                case 0xF:
                    frequency = 0x2273;
                    break;
                case 0x13:
                    frequency = GetSampleInfoUnk08(SampleManager,
                        audio->m_sQueueSample.m_nSampleIndex) * 2;
                    break;
                case 0x17:
                    frequency = 6000;
                    break;
                case 0x18:
                    frequency = 8000;
                    break;
                default:
                    frequency = GetSampleInfoUnk08(SampleManager,
                        audio->m_sQueueSample.m_nSampleIndex);
                    break;
                }
                audio->m_sQueueSample.m_nFrequency = frequency;

                FUN_00312b40(reinterpret_cast<u8*>(audio), static_cast<s32>(i), reinterpret_cast<CEntity**>(event));
                audio->m_sQueueSample.m_nFrequency +=
                    RandomDisplacement(audio, audio->m_sQueueSample.m_nFrequency >> 4);

                u16 counter = D_004883BC;
                D_004883BC = static_cast<u16>(counter + 1);
                audio->m_sQueueSample.m_nCounter = counter;
                if (D_004883BC >= 0xff) {
                    D_004883BC = 0x2C;
                }

                audio->m_sQueueSample.m_vecPos = event->m_vecPos;
                audio->m_sQueueSample.m_nBankIndex = 0;
                audio->m_sQueueSample.m_bIs2D = 0;
                audio->m_sQueueSample.m_bReflections = 0;
                audio->m_sQueueSample.m_nPriority = 3;
                audio->m_sQueueSample.m_fSpeedMultiplier = 4.0f;
                audio->m_sQueueSample.m_MaxDistance = 50.0f;
                audio->m_sQueueSample.m_bStatic = 1;
                audio->m_sQueueSample.m_nLoopCount = 1;

                if (event->m_nOwnerA == reinterpret_cast<u32>(FindPlayerPed()) ||
                    event->m_nOwnerB == reinterpret_cast<u32>(FindPlayerPed())) {
                    AddSampleToRequestedQueue(audio, 0);
                } else if (surface != 0x11 && other != 0x11) {
                    AddSampleToRequestedQueue(audio, 0);
                }
            }
        }

        i = (i + 1) & 0xff;
    } while (i < 2);
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00312070);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void ProcessScrapeCollisionSound(cAudioManager* audio, PowerUpAudioEvent* event, u32 counter) __asm__("FUN_00312450");
extern "C" void ProcessScrapeCollisionSound(cAudioManager* audio, PowerUpAudioEvent* event, u32 counter) {
    if (event->m_fLevel > 0.0016f) {
        u32 volume = CalcScrapeCollisionVolume(audio, event);
        if (volume != 0) {
            f32 distance = CVectorSqrt(event->m_fDistanceSqr);
            audio->m_sQueueSample.m_fDistance = distance;
            u8 adjustedVolume = static_cast<u8>(ComputeVolume(50.0f, distance, audio, volume));
            audio->m_sQueueSample.m_nVolume = adjustedVolume;
            if (adjustedVolume != 0) {
                audio->m_sQueueSample.m_nCounter = counter & 0xFF;
                audio->m_sQueueSample.m_vecPos = event->m_vecPos;
                audio->m_sQueueSample.m_MaxDistance = 50.0f;
                audio->m_sQueueSample.m_nBankIndex = 0;
                audio->m_sQueueSample.m_bIs2D = 0;
                audio->m_sQueueSample.m_nLoopCount = 0;
                audio->m_sQueueSample.m_bStatic = 0;
                audio->m_sQueueSample.m_bReflections = 0;
                audio->m_sQueueSample.m_nPriority = 7;
                audio->m_sQueueSample.m_fSpeedMultiplier = 4.0f;
                audio->m_sQueueSample.m_nFramesToPlay = 5;
                AddSampleToRequestedQueue(audio, 0);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00312450);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" u32 CalcScrapeCollisionVolume(cAudioManager* audio, PowerUpAudioEvent* event) {
    u8 eventA = event->m_nEventA;
    u8 eventB = event->m_nEventB;
    f32 value;
    if (eventA == 2 || eventB == 2 || eventA == 0x19 || eventB == 0x19) {
        value = NormalizeCollisionValue(event->m_fLevel, 0.0001f, 0.09f, 0.0899f);
        audio->m_sQueueSample.m_nSampleIndex = 0xef;
        audio->m_sQueueSample.m_nFrequency = static_cast<u32>(FloatToInt(value * 13000.0f)) + 35000;
        value = value * 55.0f;
    } else if (eventA == 0x13 || eventB == 0x13) {
        value = NormalizeCollisionValue(event->m_fLevel, 0.0001f, 0.09f, 0.0899f);
        audio->m_sQueueSample.m_nSampleIndex = 0x14;
        audio->m_sQueueSample.m_nFrequency = static_cast<u32>(FloatToInt(value * 6050.0f)) + 16000;
        value = value * 30.0f;
    } else if (eventA == 3 || eventB == 3 || eventA == 4 || eventB == 4 ||
               eventA == 0x12 || eventB == 0x12 || eventA == 0x21 || eventB == 0x21) {
        value = NormalizeCollisionValue(event->m_fLevel, 0.0001f, 0.09f, 0.0899f);
        audio->m_sQueueSample.m_nSampleIndex = 0xaf;
        audio->m_sQueueSample.m_nFrequency = static_cast<u32>(FloatToInt(value * 3000.0f)) + 5000;
        value = value * 55.0f;
    } else if (eventA == 0x11 || eventB == 0x11) {
        return 0;
    } else {
        value = NormalizeCollisionValue(event->m_fLevel, 0.0001f, 0.09f, 0.0899f);
        audio->m_sQueueSample.m_nSampleIndex = 0xfc;
        audio->m_sQueueSample.m_nFrequency = static_cast<u32>(FloatToInt(value * 10000.0f)) + 10000;
        value = value * 40.0f;
    }
    u32 volume = static_cast<u32>(static_cast<s32>(value)) & 0xff;
    if (event->m_nFadeInTicks < 2) {
        volume = ((volume * event->m_nFadeInTicks) >> 1) & 0xff;
    }
    return volume;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00312560);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (split jump-table tail func_00312820)
extern "C" f32 GetCollisionSoundStrength(void* ctx, s32 type, f32 value) {
    (void)ctx;
    f32 result;
    f32 hi = 0.0f;
    s32 simple = 0;

    switch (type) {
    case 0: case 1: case 5: case 26: case 31: case 34:
        result = NormalizeCollisionValue(value, 10.0f, 60.0f, 50.0f);
        break;
    case 2: case 3: case 4: case 30:
        hi = 2.0f;
        simple = 1;
        break;
    case 6:
        result = NormalizeCollisionValue(value, 6.0f, 50.0f, 44.0f);
        break;
    case 7: case 16:
        result = NormalizeCollisionValue(value, 0.1f, 10.0f, 9.9f);
        break;
    case 8: case 11:
        result = NormalizeCollisionValue(value, 30.0f, 130.0f, 100.0f);
        break;
    case 9:
        result = NormalizeCollisionValue(value, 20.0f, 100.0f, 80.0f);
        break;
    case 10:
        hi = 4.0f;
        simple = 1;
        break;
    case 12: case 13: case 32:
        result = NormalizeCollisionValue(value, 1.0f, 10.0f, 9.0f);
        break;
    case 14:
        result = NormalizeCollisionValue(value, 1.0f, 15.0f, 14.0f);
        break;
    case 15:
        result = NormalizeCollisionValue(value, 8.0f, 50.0f, 42.0f);
        break;
    case 17:
        hi = 20.0f;
        simple = 1;
        break;
    case 18: case 19: case 23: case 29: case 33:
        hi = 10.0f;
        simple = 1;
        break;
    case 20:
        result = NormalizeCollisionValue(value, 1.0f, 4.0f, 3.0f);
        break;
    case 21:
        result = NormalizeCollisionValue(value, 0.1f, 5.0f, 4.9f);
        break;
    case 22:
        result = NormalizeCollisionValue(value, 0.1f, 40.0f, 39.9f);
        break;
    case 24:
        result = NormalizeCollisionValue(value, 0.1f, 4.0f, 3.9f);
        break;
    case 25:
        hi = 0.5f;
        simple = 1;
        break;
    case 27:
        result = NormalizeCollisionValue(value, 4.0f, 40.0f, 36.0f);
        break;
    case 28:
        hi = 5.0f;
        simple = 1;
        break;
    default:
        return 0.0f;
    }
    if (simple) {
        return NormalizeCollisionValue(value, 0.0f, hi, hi);
    }
    return result;
}

extern "C" f32 DispatchCollisionSoundStrength(void* ctx, s32 type, f32 value) {
    if ((u32)type < 0x23u) {
        // Retail dispatches through jtbl_004B5730 into the split tail at
        // 0x00312820; keep the transfer local so this split wrapper does not
        // gain an extra call relocation.
        register void* a0 __asm__("$4") = ctx;
        register s32 a1 __asm__("$5") = type;
        __asm__ __volatile__(
            ".set noreorder\n\t"
            "j 0x00312820\n\t"
            "nop\n\t"
            ".set reorder\n\t"
            : : "r"(a0), "r"(a1), "f"(value) : "memory");
    }
    return 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003127e0);

INCLUDE_ASM("asm/nonmatchings/powerups", func_00312820);
#endif

INCLUDE_ASM("asm/nonmatchings/powerups", func_00312AF8);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" f32 NormalizeCollisionValue(f32 value, f32 minVal, f32 maxVal, f32 range) {
    if (value > minVal) {
        if (value > maxVal) {
            value = maxVal;
        }
        return (value - minVal) / range;
    }
    return 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00312b00);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void SetVehicleCollisionAudioSample(cAudioManager* pAudio, s32 nEntityIdx, CEntity** ppEntities) __asm__("FUN_00312b40");
extern "C" void SetVehicleCollisionAudioSample(cAudioManager* pAudio, s32 nEntityIdx, CEntity** ppEntities) {
    CEntity* pEntity = (nEntityIdx == 0) ? ppEntities[0] : ppEntities[1];
    if (pEntity != NULL && pEntity->IsVehicle() && static_cast<CVehicle*>(pEntity)->m_vehType == 8) {
        pAudio->m_sQueueSample.m_nSampleIndex = 15;
        pAudio->m_sQueueSample.m_nFrequency = 12000;
    }
}
#else
extern "C" void FUN_00312b40(u8* p, s32 idx, CEntity** arr) {
    CEntity* ent = (idx == 0) ? arr[0] : arr[1];
    if (ent != NULL && ent->IsVehicle() && *(s32*)((u8*)ent + 0x354) == 8) {
        *(s32*)(p + 0x38) = 15;
        *(s32*)(p + 0x44) = 12000;
    }
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void InitTrafficLightCoords(s32 bReset, s32 nMode) __asm__("FUN_00312b98");
extern "C" void InitTrafficLightCoords(s32 bReset, s32 nMode) {
    if (nMode == 0xffff && bReset != 0) {
        D_00520F00[0].x = 1311.0f;
        D_00520F00[0].y = -839.0f;
        D_00520F00[0].z = 15.2f;
        D_00520F00[1].x = 961.0f;
        D_00520F00[1].y = -265.0f;
        D_00520F00[1].z = 26.7f;
        D_00520F00[2].x = 927.0f;
        D_00520F00[2].y = -266.0f;
        D_00520F00[2].z = 5.1f;
        D_00520F00[3].x = 1041.0f;
        D_00520F00[3].y = 148.0f;
        D_00520F00[3].z = 9.6f;
        D_00520F00[4].x = 1279.0f;
        D_00520F00[4].y = -808.0f;
        D_00520F00[4].z = 15.1f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00312b98);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void CTrafficLights_InitDefault(void) __asm__("FUN_00312cb0");
extern "C" void CTrafficLights_InitDefault(void) {
    FUN_00312b98(1, 0xffff);
}
#else
extern "C" void FUN_00312cb0(void) {
    FUN_00312b98(1, 0xffff);
}
#endif
__asm__(".section .text\n\tnop\n\tnop\n");

INCLUDE_ASM("asm/nonmatchings/powerups", func_00312CD8);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 TrafficLights_ShouldCarStopForLight(CVehicle* pVehicle, s32 bSkipDirectionCheck) __asm__("FUN_00312ce0");
extern "C" s32 TrafficLights_ShouldCarStopForLight(CVehicle* pVehicle, s32 bSkipDirectionCheck) {
    CPathFind* pPaths = gThePaths;
    CAutoPilot& autoPilot = pVehicle->AutoPilot;
    CAutoPilotPathNode& r2 = autoPilot.m_aPathNodeInfo[2];
    CAutoPilotPathNode& r1 = autoPilot.m_aPathNodeInfo[1];
    CAutoPilotPathNode& r0 = autoPilot.m_aPathNodeInfo[0];

    // Record 2 (vehicle + 0x1AC): check the current path link.
    {
        CCarPathLink* pLink = &pPaths->m_carPathLinks[r2.m_nLinkIndex];
        bool bConnected = false;
        if ((pLink->m_attachedToNode & 0xC000) != 0) {
            if ((pLink->m_flags & 0x40) == 0) {
                if ((pLink->m_attachedToNode & 0x3FFF) == r2.m_nAttachedNode) {
                    bConnected = true;
                }
            } else {
                if ((pLink->m_attachedToNode & 0x3FFF) != r2.m_nAttachedNode) {
                    bConnected = true;
                }
            }
        }
        if (bConnected) {
            bool bAllowed = (bSkipDirectionCheck != 0) ||
                ((pLink->m_attachedToNode & 0xC000) == 0x4000 && FUN_003132b0() != 0) ||
                ((pLink->m_attachedToNode & 0xC000) == 0x8000 && FUN_00313318() != 0);
            if (bAllowed) {
                CVectorPad linkPos = GetCarPathLinkCentrePosition(pLink);
                s8 nDirX;
                s8 nDirY;
                GetCarPathLinkDirection(pLink, &nDirX, &nDirY);
                f32 fDot = (pVehicle->m_matrix.pos.x - linkPos.x) * 0.01f * (f32)nDirX +
                           (pVehicle->m_matrix.pos.y - linkPos.y) * 0.01f * (f32)nDirY;
                if (r2.m_nDirection == -1) {
                    if (fDot > 0.0f && fDot < 8.0f) {
                        return 1;
                    }
                } else {
                    if (fDot < 0.0f && fDot > -8.0f) {
                        return 1;
                    }
                }
            }
        }
    }

    // Record 1 (vehicle + 0x1A6): check the next path link.
    {
        CCarPathLink* pLink = &pPaths->m_carPathLinks[r1.m_nLinkIndex];
        bool bConnected = false;
        if ((pLink->m_attachedToNode & 0xC000) != 0) {
            if ((pLink->m_flags & 0x40) == 0) {
                if ((pLink->m_attachedToNode & 0x3FFF) == r1.m_nAttachedNode) {
                    bConnected = true;
                }
            } else {
                if ((pLink->m_attachedToNode & 0x3FFF) != r1.m_nAttachedNode) {
                    bConnected = true;
                }
            }
        }
        if (bConnected) {
            bool bAllowed = (bSkipDirectionCheck != 0) ||
                ((pLink->m_attachedToNode & 0xC000) == 0x4000 && FUN_003132b0() != 0) ||
                ((pLink->m_attachedToNode & 0xC000) == 0x8000 && FUN_00313318() != 0);
            if (bAllowed) {
                s8 nDirX;
                s8 nDirY;
                GetCarPathLinkDirection(pLink, &nDirX, &nDirY);
                CVectorPad linkPos = GetCarPathLinkCentrePosition(pLink);
                f32 fDot = (pVehicle->m_matrix.pos.x - linkPos.x) * 0.01f * (f32)nDirX +
                           (pVehicle->m_matrix.pos.y - linkPos.y) * 0.01f * (f32)nDirY;
                if (r1.m_nDirection == -1) {
                    if (fDot > 0.0f && fDot < 8.0f) {
                        return 1;
                    }
                } else {
                    if (fDot < 0.0f && fDot > -8.0f) {
                        return 1;
                    }
                }
            }
        }
    }

    if (pVehicle->m_nEntityStatus != STATUS_PHYSICS) {
        return 0;
    }

    // Record 0 (vehicle + 0x1A0): check the previous path link.
    {
        CCarPathLink* pLink = &pPaths->m_carPathLinks[r0.m_nLinkIndex];
        if ((pLink->m_attachedToNode & 0xC000) == 0) {
            return 0;
        }
        if ((pLink->m_flags & 0x40) == 0) {
            if ((pLink->m_attachedToNode & 0x3FFF) != r0.m_nAttachedNode) {
                return 0;
            }
        } else {
            if ((pLink->m_attachedToNode & 0x3FFF) == r0.m_nAttachedNode) {
                return 0;
            }
        }
        bool bAllowed = (bSkipDirectionCheck != 0) ||
            ((pLink->m_attachedToNode & 0xC000) == 0x4000 && FUN_003132b0() != 0) ||
            ((pLink->m_attachedToNode & 0xC000) == 0x8000 && FUN_00313318() != 0);
        if (bAllowed) {
            s8 nDirX;
            s8 nDirY;
            GetCarPathLinkDirection(pLink, &nDirX, &nDirY);
            CVectorPad linkPos = GetCarPathLinkCentrePosition(pLink);
            f32 fDot = (pVehicle->m_matrix.pos.x - linkPos.x) * 0.01f * (f32)nDirX +
                       (pVehicle->m_matrix.pos.y - linkPos.y) * 0.01f * (f32)nDirY;
            if (r0.m_nDirection == -1) {
                if (fDot > 0.0f && fDot < 6.0f) {
                    return 1;
                }
            } else {
                if (fDot < 0.0f && fDot > -6.0f) {
                    return 1;
                }
            }
        }
        return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00312ce0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" s32 LightForCars1(void) __asm__("FUN_003132b0");
extern "C" s32 LightForCars1(void) {
    if (Wind > 1.1f || D_004883C0 != 0) {
        return 0;
    }
    u32 nTime = (m_snTimeInMilliseconds & 0x7fff) >> 1;
    if (nTime < 5000) {
        return 0;
    }
    s32 nLight = 2;
    if (nTime < 6000) {
        nLight = 1;
    }
    return nLight;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003132b0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" s32 LightForCars2(void) __asm__("FUN_00313318");
extern "C" s32 LightForCars2(void) {
    if (Wind > 1.1f || D_004883C0 != 0) {
        return 0;
    }
    u32 nTime = (m_snTimeInMilliseconds & 0x7fff) >> 1;
    if (nTime < 6000) {
        return 2;
    }
    if (nTime < 11000) {
        return 0;
    }
    if (nTime < 12000) {
        return 1;
    }
    return 2;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00313318);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 CTrafficLights_LightForCars1_Visual(void) __asm__("FUN_00313390");
extern "C" s32 CTrafficLights_LightForCars1_Visual(void) {
    if (Wind > 1.1f) {
        if ((m_snTimeInMilliseconds & 0x400) != 0) {
            return 3;
        }
        return 1;
    }
    return FUN_003132b0();
}
#else
extern "C" s32 FUN_00313390(void) {
    if (Wind > 1.1f) {
        if ((m_snTimeInMilliseconds & 0x400) != 0) {
            return 3;
        }
        return 1;
    }
    return FUN_003132b0();
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 CTrafficLights_LightForCars2_Visual(void) __asm__("FUN_003133f0");
extern "C" s32 CTrafficLights_LightForCars2_Visual(void) {
    if (Wind > 1.1f) {
        if ((m_snTimeInMilliseconds & 0x400) != 0) {
            return 3;
        }
        return 1;
    }
    return FUN_00313318();
}
#else
extern "C" s32 FUN_003133f0(void) {
    if (Wind > 1.1f) {
        if ((m_snTimeInMilliseconds & 0x400) != 0) {
            return 3;
        }
        return 1;
    }
    return FUN_00313318();
}
#endif

#ifdef NON_MATCHING
extern "C" s32 CTrafficLights_LightForPeds(void) __asm__("FUN_00313450");
extern "C" s32 CTrafficLights_LightForPeds(void) {
    u32 timeInCycle = (m_snTimeInMilliseconds & 0x7fff) >> 1;
    if (timeInCycle < 12000) {
        return 2;
    }
    return timeInCycle > 0x3c17;
}
#else
extern "C" s32 FUN_00313450(void) {
    u32 v = (m_snTimeInMilliseconds & 0x7fff) >> 1;
    if (v < 12000) {
        return 2;
    }
    return 0x3c17 < v;
}
__asm__(".section .text\n\tnop\n");
#endif

#ifdef NON_MATCHING
namespace {

enum eCarTrafficLights {
    CAR_LIGHTS_GREEN = 0,
    CAR_LIGHTS_YELLOW = 1,
    CAR_LIGHTS_RED = 2,
};

enum eBrightLightTypes {
    BRIGHTLIGHT_TRAFFIC_GREEN = 1,
};

struct TrafficLightModelIds {
    u16 m_nPad00;                    // 0x00
    u16 m_nTrafficLights;            // 0x02 (MI_TRAFFICLIGHTS)
    u16 m_nTrafficLightsVertical;    // 0x04 (MI_TRAFFICLIGHTS_VERTICAL)
    u16 m_nTrafficLightsMiami;       // 0x06 (MI_TRAFFICLIGHTS_MIAMI)
    u16 m_nTrafficLightsTwoVertical; // 0x08 (MI_TRAFFICLIGHTS_TWOVERTICAL)
};

extern s32 gTrafficLightBlue __asm__("D_004B589C");
extern f32 gTrafficLightBrightness __asm__("D_004CD584");
extern void* gpShadowExplosionTex __asm__("D_0048917C");

extern "C" {
    void CBrightLights_RegisterOne(CVectorPad* pos, CVectorPad* up, CVectorPad* right, CVectorPad* at,
                                   u8 type, u8 r, u8 g, u8 b) __asm__("FUN_0016af98");
    void CCoronas_RegisterCorona(u32 id, u8 red, u8 green, u8 blue, u8 alpha,
                                 const CVectorPad& coors, f32 size, f32 drawDist, u8 type,
                                 u8 flareType, u8 reflection, u8 losCheck, u8 drawStreak,
                                 f32 someAngle, s32 useNearDist, f32 nearDist,
                                 void* pAttachedTo) __asm__("FUN_0027dd10");
    void CShadows_StoreStaticShadow(f32 frontX, f32 frontY, f32 sideX, f32 sideY, f32 zDist,
                                    f32 scale, f32 drawDist, f32 unk8, CEntity* id, s32 type,
                                    void* texture, CVectorPad* pos, s32 intensity,
                                    u8 red, u8 green, u8 blue, s32 temp, f32 upDist,
                                    f32 unk19) __asm__("FUN_003899b0");
    void CPointLights_AddLight(f32 radius, f32 r, f32 g, f32 b, u8 fogType,
                               CVectorPad* pos, CVectorPad* dir, u8 a,
                               u32 b2) __asm__("FUN_0040e1d0");
    s32 CTrafficLights_FindTrafficLightType(CEntity* entity) __asm__("FUN_003155c0");
}

inline f32 DotProductVec(const CVectorPad& a, const CVectorPad& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline const CVectorPad& GetTheCameraForward() {
    return reinterpret_cast<const CMatrix*>(TheCamera)->up;
}

inline u8 ScaleLightColor(f32 channel, f32 factor) {
    return (u8)((s32)(channel * factor) & 0xff);
}

inline void AddTrafficLightEffects(CEntity* entity, const CVectorPad& lightPos,
                                   f32 radius, s32 red, s32 green, s32 blue) {
    if (gTrafficLightBrightness > 0.5f) {
        CVectorPad pointPos = lightPos;
        CVectorPad lightDir(0.0f, 0.0f, 0.0f);
        lightDir.pad = 0.0f;
        CPointLights_AddLight(radius, (f32)red * 0.00390625f, (f32)green * 0.00390625f,
                              (f32)blue * 0.00390625f, 0, &pointPos, &lightDir, 1, 1);
    }
    if (gTrafficLightBrightness > 0.05f) {
        CVectorPad shadowPos = lightPos;
        f32 groundFactor = gTrafficLightBrightness * gTimeCycle->m_fCurrentLightsOnGroundBrightness * 0.125f;
        CShadows_StoreStaticShadow(radius, 0.0f, 0.0f, -radius, 12.0f, 1.0f, 40.0f, 0.0f,
                                   entity, 2, gpShadowExplosionTex, &shadowPos, 0x80,
                                   ScaleLightColor((f32)red, groundFactor),
                                   ScaleLightColor((f32)green, groundFactor),
                                   ScaleLightColor((f32)blue, groundFactor),
                                   0, 0.0f, 0.0f);
    }
}

inline void RegisterTrafficLightCorona(CEntity* entity, s32 idOffset,
                                       s32 red, s32 green, s32 blue,
                                       const CVectorPad& pos) {
    f32 spriteFactor = 0.7f * gTimeCycle->m_fCurrentSpriteBrightness;
    CCoronas_RegisterCorona((u32)entity + (u32)idOffset,
                            ScaleLightColor((f32)red, spriteFactor),
                            ScaleLightColor((f32)green, spriteFactor),
                            ScaleLightColor((f32)blue, spriteFactor),
                            0xff, pos, 1.75f, 50.0f, 0, 0, 1, 0, 0, 0.0f, 0, 1.5f, NULL);
}

} // namespace

class CTrafficLights {
public:
    static void DisplayActualLight(CEntity* entity) __asm__("FUN_00313480");
    static s32 FindTrafficLightType(CEntity* entity) __asm__("FUN_003155c0");
};

// Logic-verified against SLUS_215.90
void CTrafficLights::DisplayActualLight(CEntity* entity) {
    if (entity->m_matrix.at.z < 0.96f) {
        return;
    }
    if ((entity->m_nFlags & (1ULL << 25)) != 0) {
        return;
    }

    s32 lightType = CTrafficLights_FindTrafficLightType(entity);
    s32 phase = (lightType == 1) ? CTrafficLights_LightForCars1_Visual()
                                 : CTrafficLights_LightForCars2_Visual();
    CBaseModelInfo* modelInfo = CModelInfo::GetModelInfo(entity->m_nModelIndex);
    u16 modelIndex = (u16)entity->m_nModelIndex;
    const TrafficLightModelIds* modelIds = reinterpret_cast<const TrafficLightModelIds*>(gpModelIndices);

    s32 red = 0;
    s32 green = 0;
    s32 id = 0;
    CVectorPad pos1;
    CVectorPad pos2;

    if (modelIndex == modelIds->m_nTrafficLights) {
        C2dEffect* effect0 = modelInfo->Get2dEffect(0);
        f32 x = effect0->pos.x;
        f32 yMin = effect0->pos.y;
        f32 yMax = yMin;
        f32 zMin = effect0->pos.z;
        f32 zMax = zMin;
        for (s32 i = 1; i < 6; i++) {
            const CVectorPad& effectPos = modelInfo->Get2dEffect(i)->pos;
            if (effectPos.y < yMin) yMin = effectPos.y;
            if (effectPos.y > yMax) yMax = effectPos.y;
            if (effectPos.z < zMin) zMin = effectPos.z;
            if (effectPos.z > zMax) zMax = effectPos.z;
        }

        f32 zPos = zMin;
        switch (phase) {
        case CAR_LIGHTS_YELLOW:
            red = 0xff;
            green = 0x80;
            id = 1;
            zPos = (zMin + zMax) * 0.5f;
            break;
        case CAR_LIGHTS_GREEN:
            red = 0;
            green = 0xff;
            id = 0;
            break;
        case CAR_LIGHTS_RED:
            red = 0xff;
            green = 0;
            id = 2;
            zPos = zMax;
            break;
        default:
            return;
        }

        CVectorPad localPos1(x, yMax, zPos);
        localPos1.pad = 0.0f;
        pos1 = entity->m_matrix * localPos1;
        pos1.pad = 0.0f;
        CVectorPad localPos2(x, yMin, zPos);
        localPos2.pad = 0.0f;
        pos2 = entity->m_matrix * localPos2;
        pos2.pad = 0.0f;

        s32 blue = gTrafficLightBlue;
        AddTrafficLightEffects(entity, pos1, 8.0f, red, green, blue);

        if (DotProductVec(GetTheCameraForward(), entity->m_matrix.up) < 0.0f) {
            RegisterTrafficLightCorona(entity, id, red, green, blue, pos1);
        } else {
            RegisterTrafficLightCorona(entity, id + 3, red, green, blue, pos2);
        }

        CVectorPad zero(0.0f, 0.0f, 0.0f);
        zero.pad = 0.0f;
        CBrightLights_RegisterOne(&pos1, &entity->m_matrix.at, &entity->m_matrix.right,
                                  &zero, (u8)(id + BRIGHTLIGHT_TRAFFIC_GREEN), 0, 0, 0);
        CVectorPad negRight = entity->m_matrix.right;
        negRight.x = -negRight.x;
        negRight.y = -negRight.y;
        negRight.z = -negRight.z;
        CBrightLights_RegisterOne(&pos2, &entity->m_matrix.at, &negRight,
                                  &zero, (u8)(id + BRIGHTLIGHT_TRAFFIC_GREEN), 0, 0, 0);
        return;
    }

    if (modelIndex == modelIds->m_nTrafficLightsVertical) {
        switch (phase) {
        case CAR_LIGHTS_YELLOW:
            red = 0xff;
            green = 0x80;
            id = 1;
            pos1 = entity->m_matrix * modelInfo->Get2dEffect(1)->pos;
            pos1.pad = 0.0f;
            break;
        case CAR_LIGHTS_GREEN:
            red = 0;
            green = 0xff;
            id = 0;
            pos1 = entity->m_matrix * modelInfo->Get2dEffect(2)->pos;
            pos1.pad = 0.0f;
            break;
        case CAR_LIGHTS_RED:
            red = 0xff;
            green = 0;
            id = 2;
            pos1 = entity->m_matrix * modelInfo->Get2dEffect(0)->pos;
            pos1.pad = 0.0f;
            break;
        default:
            return;
        }

        CVectorPad zero(0.0f, 0.0f, 0.0f);
        zero.pad = 0.0f;
        CBrightLights_RegisterOne(&pos1, &entity->m_matrix.at, &entity->m_matrix.right,
                                  &zero, (u8)(id + BRIGHTLIGHT_TRAFFIC_GREEN), 0, 0, 0);

        s32 blue = gTrafficLightBlue;
        AddTrafficLightEffects(entity, pos1, 8.0f, red, green, blue);

        if (DotProductVec(GetTheCameraForward(), entity->m_matrix.up) < 0.0f) {
            RegisterTrafficLightCorona(entity, id, red, green, blue, pos1);
        }
        return;
    }

    if (modelIndex == modelIds->m_nTrafficLightsMiami ||
        modelIndex == modelIds->m_nTrafficLightsTwoVertical) {
        if (modelIndex == modelIds->m_nTrafficLightsMiami) {
            switch (phase) {
            case CAR_LIGHTS_YELLOW:
                red = 0xff;
                green = 0x80;
                id = 1;
                pos1 = entity->m_matrix * modelInfo->Get2dEffect(2)->pos;
                pos2 = entity->m_matrix * modelInfo->Get2dEffect(3)->pos;
                break;
            case CAR_LIGHTS_GREEN:
                red = 0;
                green = 0xff;
                id = 0;
                pos1 = entity->m_matrix * modelInfo->Get2dEffect(4)->pos;
                pos2 = entity->m_matrix * modelInfo->Get2dEffect(5)->pos;
                break;
            case CAR_LIGHTS_RED:
                red = 0xff;
                green = 0;
                id = 2;
                pos1 = entity->m_matrix * modelInfo->Get2dEffect(0)->pos;
                pos2 = entity->m_matrix * modelInfo->Get2dEffect(1)->pos;
                break;
            default:
                return;
            }
        } else {
            switch (phase) {
            case CAR_LIGHTS_YELLOW:
                red = 0xff;
                green = 0x80;
                id = 1;
                pos1 = entity->m_matrix * modelInfo->Get2dEffect(1)->pos;
                pos2 = entity->m_matrix * modelInfo->Get2dEffect(4)->pos;
                break;
            case CAR_LIGHTS_GREEN:
                red = 0;
                green = 0xff;
                id = 0;
                pos1 = entity->m_matrix * modelInfo->Get2dEffect(2)->pos;
                pos2 = entity->m_matrix * modelInfo->Get2dEffect(5)->pos;
                break;
            case CAR_LIGHTS_RED:
                red = 0xff;
                green = 0;
                id = 2;
                pos1 = entity->m_matrix * modelInfo->Get2dEffect(0)->pos;
                pos2 = entity->m_matrix * modelInfo->Get2dEffect(3)->pos;
                break;
            default:
                return;
            }
        }

        pos1.pad = 0.0f;
        pos2.pad = 0.0f;

        CVectorPad midPos;
        midPos.x = (pos1.x + pos2.x) * 0.5f;
        midPos.y = (pos1.y + pos2.y) * 0.5f;
        midPos.z = (pos1.z + pos2.z) * 0.5f;
        midPos.pad = 0.0f;

        CVectorPad zero(0.0f, 0.0f, 0.0f);
        zero.pad = 0.0f;
        CBrightLights_RegisterOne(&pos1, &entity->m_matrix.at, &entity->m_matrix.right,
                                  &zero, (u8)(id + BRIGHTLIGHT_TRAFFIC_GREEN), 0, 0, 0);
        CBrightLights_RegisterOne(&pos2, &entity->m_matrix.at, &entity->m_matrix.right,
                                  &zero, (u8)(id + BRIGHTLIGHT_TRAFFIC_GREEN), 0, 0, 0);

        s32 blue = gTrafficLightBlue;
        AddTrafficLightEffects(entity, midPos, 10.0f, red, green, blue);

        if (DotProductVec(GetTheCameraForward(), entity->m_matrix.up) <= 0.0f) {
            RegisterTrafficLightCorona(entity, id, red, green, blue, pos2);
        } else {
            RegisterTrafficLightCorona(entity, id, red, green, blue, pos1);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00313480);
#endif

#ifdef NON_MATCHING
extern "C" u64 CTrafficLights_ReturnZero(void) __asm__("FUN_003155b8");
extern "C" u64 CTrafficLights_ReturnZero(void) {
    return 0;
}
#else
extern "C" u64 FUN_003155b8(void) {
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CTrafficLights::FindTrafficLightType(CEntity* entity) {
    f32 angle = CVectorAtan2(entity->m_matrix.up.y, entity->m_matrix.up.x);
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    angle *= 57.295776f;
    if ((angle > 60.0f && angle < 150.0f) ||
        (angle > 210.0f && angle < 330.0f)) {
        return 1;
    }
    return 2;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003155c0);
#endif

INCLUDE_ASM("asm/nonmatchings/powerups", func_00315690);

#ifdef NON_MATCHING
extern "C" PowerUpDualString* PowerUpDualString_Construct(PowerUpDualString* self, s32 type, u32 str0, u32 str1) __asm__("FUN_003156a0");
extern "C" PowerUpDualString* PowerUpDualString_Construct(PowerUpDualString* self, s32 type, u32 str0, u32 str1) {
    self->m_nType = type;
    self->m_vtable = (void**)&D_00490B70;
    FUN_004710f8(&self->m_str0, str0);
    FUN_004710f8(&self->m_str1, str1);
    return self;
}
#else
extern "C" void* FUN_003156a0(u8* p, u32 a, u32 b, u32 c) {
    *(u32*)p = a;
    *(void**)(p + 0x24) = &D_00490B70;
    FUN_004710f8(p + 4, b);
    FUN_004710f8(p + 0x14, c);
    return p;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void PowerUpDualString_Destroy(PowerUpDualString* self, u32 flags) __asm__("FUN_003156f8");
extern "C" void PowerUpDualString_Destroy(PowerUpDualString* self, u32 flags) {
    self->m_vtable = (void**)&D_00490B70;
    if (self->m_str1.m_pBegin != NULL) {
        if ((u32)(self->m_str1.m_pCap - self->m_str1.m_pBegin) < 0x101) {
            StlPoolFree(self->m_str1.m_pBegin);
        } else {
            FreeMemory(self->m_str1.m_pBegin);
        }
    }
    if (self->m_str0.m_pBegin != NULL) {
        if ((u32)(self->m_str0.m_pCap - self->m_str0.m_pBegin) < 0x101) {
            StlPoolFree(self->m_str0.m_pBegin);
        } else {
            FreeMemory(self->m_str0.m_pBegin);
        }
    }
    if (flags & 1) {
        FreeMemory(self);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003156f8);
#endif

#ifdef NON_MATCHING
extern "C" f32 PowerUpGetFloatValue(u32 unused, const u32* valuePtr) __asm__("FUN_003157b0");
extern "C" f32 PowerUpGetFloatValue(u32 unused, const u32* valuePtr) {
    (void)unused;
    return static_cast<f32>(ParseIntStr(*valuePtr));
}
#else
extern "C" f32 FUN_003157b0(u32 a0, u32* a1) {
    return (f32)ParseIntStr(*a1);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 DispatchPowerUpCommand(u8* cmd) __asm__("FUN_003157e0");
extern "C" s32 DispatchPowerUpCommand(u8* cmd) {
    switch (*reinterpret_cast<s32*>(cmd)) {
    case 0:  return PowerUpCmdSetPageFocus(cmd);
    case 1:  return PowerUpCmdTriggerElementActionA(cmd);
    case 2:  return PowerUpCmdTriggerElementActionB(cmd);
    case 3:  return PowerUpCmdSetMenuPage(cmd);
    case 4:  return PowerUpCmdResetMenuState();
    case 5:  return PowerUpCmdMenuBack();
    case 6:  return PowerUpCmdMenuSelect();
    case 7:  return PowerUpCmdActivateElement(cmd);
    case 8:  return (s32)PowerUpCmdNoOp();
    case 9:  return PowerUpCmdTriggerFrontendReset();
    case 10: PowerUpCmdSetMenuFlag(); return 0;
    case 11: return PowerUpCmdRefreshCurrentPage();
    case 12: return PowerUpCmdReturnOne();
    case 13: return PowerUpCmdSetElementEnabled(cmd);
    case 14: return PowerUpCmdSetMenuFlag58();
    case 15: return MemcardUI_CheckSlot();
    case 16: return MemcardUI_CheckSlotReady();
    case 17: return MemcardUI_ClearWantToLoad();
    case 18: return MemcardUI_SetState1();
    case 19: return MemcardUI_SetState2();
    case 20: return MemcardUI_OpenPage(cmd);
    case 21: return MemcardUI_OnSaveComplete();
    case 22: return MemcardUI_OnLoadComplete();
    case 23: MemcardUI_Cleanup(); return 0;
    case 24: return MemcardUI_ApplySlider(cmd);
    case 25: return MemcardUI_ResetOptions();
    case 26: return MemcardUI_TestVibration(cmd) ? 1 : 0;
    default: return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003157e0);
#endif

struct PowerUpMenuElementVtbl {
    void* m_pad00[3];
    s32 (*IsType)(void* self, void* typeInfo); // 0x0C (slot 3)
    void* m_pad10[3];
    void (*Activate)(void* self);               // 0x1C (slot 7)
    void* m_pad20[4];
    void (*ActionA)(void* self);                // 0x30 (slot 12)
    void (*ActionB)(void* self);                // 0x34 (slot 13)
    void* m_pad38;
    void (*SetState)(void* self, s32 state);    // 0x3C (slot 15)
};

struct PowerUpMenuElement {
    u8 m_pad00[0x24];
    u32 m_bEnabled;                             // 0x24
    PowerUpMenuElementVtbl* m_pVtbl;            // 0x28
};

struct PowerUpMenuPage {
    u8 m_pad00[0x3C];
    PowerUpMenuElement* m_pActiveElement;       // 0x3C
};

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 PowerUpCmdSetPageFocus(u8* cmd) __asm__("FUN_003159d8");
extern "C" s32 PowerUpCmdSetPageFocus(u8* cmd) {
    PowerUpMenuPage* page = static_cast<PowerUpMenuPage*>(CMenuManager_GetFocusPage(CMenuManager_GetInstance()));
    if (!FrontendPage_SetFocusedWidget(page, cmd + 4)) {
        return 0;
    }
    PowerUpMenuElement* elem = page->m_pActiveElement;
    elem->m_pVtbl->SetState(elem, 6);
    PlayFrontEndSound(DMAudio, 0xc5, 0);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003159d8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 PowerUpCmdTriggerElementActionA(u8* cmd) __asm__("FUN_00315a50");
extern "C" s32 PowerUpCmdTriggerElementActionA(u8* cmd) {
    PowerUpMenuPage* page = static_cast<PowerUpMenuPage*>(CMenuManager_GetFocusPage(CMenuManager_GetInstance()));
    PowerUpMenuElement* elem = static_cast<PowerUpMenuElement*>(MenuPage_FindElement(page, cmd + 4));
    if (elem == NULL || elem->m_pVtbl->IsType(elem, &D_0047FA50) == 0) {
        return 0;
    }
    PlayFrontEndSound(DMAudio, 0xc6, 0);
    elem->m_pVtbl->ActionA(elem);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00315a50);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 PowerUpCmdTriggerElementActionB(u8* cmd) __asm__("FUN_00315ae0");
extern "C" s32 PowerUpCmdTriggerElementActionB(u8* cmd) {
    PowerUpMenuPage* page = static_cast<PowerUpMenuPage*>(CMenuManager_GetFocusPage(CMenuManager_GetInstance()));
    PowerUpMenuElement* elem = static_cast<PowerUpMenuElement*>(MenuPage_FindElement(page, cmd + 4));
    if (elem == NULL || elem->m_pVtbl->IsType(elem, &D_0047FA50) == 0) {
        return 0;
    }
    PlayFrontEndSound(DMAudio, 0xc6, 0);
    elem->m_pVtbl->ActionB(elem);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00315ae0);
#endif

#ifdef NON_MATCHING
extern "C" s32 PowerUpCmdSetMenuPage(u8* cmd) __asm__("FUN_00315b70");
extern "C" s32 PowerUpCmdSetMenuPage(u8* cmd) {
    CMenuManager* menuMgr = static_cast<CMenuManager*>(CMenuManager_GetInstance());
    FUN_003b5bd8(menuMgr, *reinterpret_cast<const u32*>(cmd + 4));
    return 1;
}
#else
extern "C" s32 FUN_00315b70(u8* p) {
    void* v = CMenuManager_GetInstance();
    FUN_003b5bd8(v, *(u32*)(p + 4));
    return 1;
}
#endif

#ifdef NON_MATCHING
extern "C" s32 PowerUpCmdResetMenuState(void) __asm__("FUN_00315ba8");
extern "C" s32 PowerUpCmdResetMenuState(void) {
    u8* menuMgr = static_cast<u8*>(CMenuManager_GetInstance());
    *reinterpret_cast<s8*>(menuMgr + 0x24) = -1;
    return 1;
}
#else
extern "C" s32 FUN_00315ba8(void) {
    u8* p = (u8*)CMenuManager_GetInstance();
    *(s8*)(p + 0x24) = -1;
    return 1;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 PowerUpCmdMenuBack(void) __asm__("FUN_00315bd0");
extern "C" s32 PowerUpCmdMenuBack(void) {
    PlayFrontEndSound(DMAudio, 0xc4, 0);
    FUN_003b6250(static_cast<CMenuManager*>(CMenuManager_GetInstance()));
    CPad* padDst = CPad::GetPad(0);
    CPad* padSrc = CPad::GetPad(0);
    padDst->OldState = padSrc->NewState;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00315bd0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 PowerUpCmdMenuSelect(void) __asm__("FUN_00315c88");
extern "C" s32 PowerUpCmdMenuSelect(void) {
    PlayFrontEndSound(DMAudio, 0xc6, 0);
    FUN_003b6218(static_cast<CMenuManager*>(CMenuManager_GetInstance()));
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (FUN_002af668(gpMenuPrefs) != 0) {
        CMenuManager_ReloadPages(static_cast<CMenuManager*>(CMenuManager_GetInstance()));
    }
    CPad* padDst = CPad::GetPad(0);
    CPad* padSrc = CPad::GetPad(0);
    padDst->OldState = padSrc->NewState;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00315c88);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 PowerUpCmdActivateElement(u8* cmd) __asm__("FUN_00315d78");
extern "C" s32 PowerUpCmdActivateElement(u8* cmd) {
    PowerUpMenuPage* page = static_cast<PowerUpMenuPage*>(CMenuManager_GetFocusPage(CMenuManager_GetInstance()));
    PowerUpMenuElement* elem = static_cast<PowerUpMenuElement*>(MenuPage_FindElement(page, cmd + 4));
    if (elem == NULL || elem->m_pVtbl->IsType(elem, &func_00473250) == 0) {
        return 0;
    }
    elem->m_pVtbl->Activate(elem);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00315d78);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" u64 PowerUpCmdNoOp(void) {
    return 0;
}
#else
extern "C" u64 FUN_00315e00(void) {
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 PowerUpCmdTriggerFrontendReset(void) {
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    FUN_002af140(gpMenuPrefs, 1);
    ResetGameForRestart();
    D_00486DDC = 1;
    return 0;
}
#else
extern "C" s32 FUN_00315e08(void) {
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    FUN_002af140(gpMenuPrefs, 1);
    ResetGameForRestart();
    D_00486DDC = 1;
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void PowerUpCmdSetMenuFlag(void) {
    FUN_003b8568(CMenuManager_GetInstance(), gMemcardSlot);
}
#else
extern "C" void FUN_00315e60(void) {
    FUN_003b8568(CMenuManager_GetInstance(), gMemcardSlot);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 PowerUpCmdRefreshCurrentPage(void) {
    void* menu = CMenuManager_GetInstance();
    void* page = CMenuManager_GetFocusPage(menu);
    FrontendPage_ResetSelectionWidgets(page);
    return 1;
}
#else
extern "C" s32 FUN_00315e90(void) {
    void* p = CMenuManager_GetInstance();
    p = CMenuManager_GetFocusPage(p);
    FrontendPage_ResetSelectionWidgets(p);
    return 1;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 PowerUpCmdReturnOne(void) {
    return 1;
}
#else
extern "C" s32 FUN_00315ec0(void) {
    return 1;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
struct PowerUpMenuElementStateCmd {
    u8 m_pad00[0x04];
    u8 m_aElementName[0x10];    // 0x04..0x13
    u32 m_nValueKey;            // 0x14
};

extern "C" s32 PowerUpCmdSetElementEnabled(u8* cmd) {
    PowerUpMenuElementStateCmd* stateCmd = reinterpret_cast<PowerUpMenuElementStateCmd*>(cmd);
    void* page = CMenuManager_GetFocusPage(CMenuManager_GetInstance());
    PowerUpMenuElement* elem = static_cast<PowerUpMenuElement*>(MenuPage_FindElement(page, stateCmd->m_aElementName));
    if (elem == NULL) {
        return 0;
    }
    elem->m_bEnabled = (ParseIntStr(stateCmd->m_nValueKey) != 0);
    return 1;
}
#else
extern "C" s32 FUN_00315ec8(u8* p) {
    void* elem = MenuPage_FindElement(CMenuManager_GetFocusPage(CMenuManager_GetInstance()), p + 4);
    if (elem == NULL) {
        return 0;
    }
    *(u32*)((u8*)elem + 0x24) = (ParseIntStr(*(u32*)(p + 0x14)) != 0);
    return 1;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
struct PowerUpMenuState {
    u8 m_pad00[0x58];
    u32 m_nFlag58;              // 0x58
};

extern "C" s32 PowerUpCmdSetMenuFlag58(void) {
    PowerUpMenuState* menu = static_cast<PowerUpMenuState*>(CMenuManager_GetInstance());
    menu->m_nFlag58 = 1;
    return 1;
}
#else
extern "C" s32 FUN_00315f28(void) {
    u8* p = (u8*)CMenuManager_GetInstance();
    *(u32*)(p + 0x58) = 1;
    return 1;
}
#endif
