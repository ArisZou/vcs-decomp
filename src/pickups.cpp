#include "common.h"
#include "CWorld.h"
#include "CVector.h"
#include "CEntity.h"
#include "CPool.h"
#include "CPed.h"
#include "CPlayerInfo.h"
#include "CModelInfo.h"
#include "CObject.h"
#include "CCamera.h"
#include "CCutsceneMgr.h"

struct CPowerUpObject {
    u8 m_pad00[3];             // 0x00
    s8 m_nEntityId;            // 0x03
    u8 m_pad04[0x7C];          // 0x04..0x7F
    u32 m_nActive;             // 0x80
    void* m_pVtable;           // 0x84

    inline void Destroy(s32 flags) {
        typedef void (*DestroyFn)(CPowerUpObject*, s32);
        ((DestroyFn)((void**)m_pVtable)[0x10 / 4])(this, flags);
    }
};

struct CPickupModelIndices {
    u8 m_pad00[0x50];
    u16 m_nPickupMoney;        // 0x50
    u8 m_pad52[0x32];          // 0x52..0x83
    u16 m_nPowerUpPickup;      // 0x84
    u8 m_pad86[0x0C];          // 0x86..0x91
    u16 m_nPickupPowerUp1;     // 0x92
    u16 m_nPickupPowerUp2;     // 0x94
    u16 m_nPickupPowerUp3;     // 0x96
    u16 m_nPickupSpecial1;     // 0x98
    u16 m_nPickupSpecial2;     // 0x9A
    u16 m_nPickupAdrenaline;   // 0x9C
    u16 m_nPickupBodyArmour;   // 0x9E
    u16 m_nPickupInfo;         // 0xA0
    u16 m_nPickupHealth;       // 0xA2
    u16 m_nPickupBonus;        // 0xA4
    u16 m_nPickupBribe;        // 0xA6
    u16 m_nPickupKillFrenzy;   // 0xA8
    u16 m_nPickupKillFrenzy2;  // 0xAA
    u16 m_nPickupCamera;       // 0xAC
    u16 m_nPickupRevenue;      // 0xAE
    u16 m_nPickupSaveGame;     // 0xB0
    u16 m_nPickupProperty;     // 0xB2
    u16 m_nPickupPropertyForSale; // 0xB4
    u16 m_nPickupClothes;      // 0xB6
};

struct CPowerUpGlobal {
    u8 m_pad00[0x3C];
    u16 m_nEntityId;           // 0x3C
};

struct CPickup {
    CVectorPad m_vecPos;       // 0x00
    u8 m_unk10[0x10];          // 0x10
    CEntity* m_pObject;        // 0x20
    CEntity* m_pExtraObject;   // 0x24
    CPowerUpObject* m_pPowerUp; // 0x28
    u32 m_nQuantity;           // 0x2C
    u32 m_nTimer;              // 0x30
    u16 m_eModelIndex;         // 0x34
    u16 m_nIndex;              // 0x36
    u8 m_eType;                // 0x38
    u8 m_bRemoved;             // 0x39
    u8 m_bWasAmmoCollected : 1; // 0x3A
    u8 m_bWasControlMessageShown : 1;
    u8 m_bUnk3B;               // 0x3B
    s8 m_nUnk3C;               // 0x3C
    u8 m_pad3D[3];             // 0x3D
};

struct tPickupMessage {
    f32 x;
    f32 y;
    s32 weaponType;
    f32 distX;
    f32 distY;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 bOutOfStock;
    u8 quantity;
    u16 money;
};

struct CPickupColor {
    u8 r;
    u8 g;
    u8 b;
    u8 pad;
    f32 unk;
};

static inline f32 Fabsf(f32 x) {
    f32 res;
    __asm__("abs.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 VecMag(f32 dx, f32 dy, f32 dz) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(dx * dx + dy * dy + dz * dz));
    return res;
}

static inline f32 VecMagV(const CVector& v) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(v.x * v.x + v.y * v.y + v.z * v.z));
    return res;
}

extern "C" {
#ifndef NON_MATCHING
    extern u8* D_0048A040;
#endif
    extern u16 D_004CD304;
    extern u16 D_004CD306;
    extern CPickup CPickups_aPickUps[336] __asm__("D_004EA740");
    extern s32 D_0072D3F8[20];
    extern s32 D_00486988;
    extern s32 D_00486888;
    extern u32 m_FrameCounter __asm__("D_004CD124");
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern CBaseModelInfo** ms_modelInfoPtrs __asm__("D_00486518");
    extern u8* gNetworkSession __asm__("D_006EDF34");
    extern CPool* ms_pObjectPool __asm__("D_00487AA4");
    extern u16 D_004868E0[];
    extern u16 D_00486890[];
    extern s16 D_00486930[];
    extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
    extern u8 DMAudio[] __asm__("D_00520D60");
    extern u8 CGame_nastyGame __asm__("D_00489F80");

    void* GetPad(s32 pad) __asm__("FUN_002852a8");
    s32 FUN_00286898(void* pad);
    s32 CPickup_Update(CPickup* pickup, CPed* ped, CVehicle* veh, u8 playerId) __asm__("FUN_001de258");
    void FUN_001e2c30(u32 slot);
    u32 FUN_001e2c90(u32 slot);
    s32 CPickups_GetActualPickupIndex(s32 index) __asm__("FUN_001e2ce0");
    CWeaponInfo* GetWeaponInfoForType(s32 weaponType) __asm__("FUN_00407120");
    s32 CSimpleModelInfo_GetRelatedModel(void* modelInfo) __asm__("FUN_003fb4a0");
    void CWorld_Remove(CEntity* ent, s32 arg) __asm__("FUN_0018fa50");
    s32 CPickups_GenerateNewOne(CVectorPad* pos, u32 model, u8 type, s32 quantity, s32 rate, s32 highPriority, s32 textKey) __asm__("FUN_001ddb38");
    u32 CPickups_ModelForWeapon(s32 weaponType) __asm__("FUN_001ddfc8");
    s32 CPickups_WeaponForModel(s32 model) __asm__("FUN_001ddfe8");
    void CPickup_GetRidOfObjects(CPickup* pickup) __asm__("FUN_001df590");
    void FUN_001e2e78(s32 a, s32 b);
    s32 FUN_004760e8(CPool* pool);
    void CPickup_GiveUsAPickUpObject(CPickup* pickup, CEntity** obj, CEntity** extraObj, s32 handle, s32 extraHandle) __asm__("FUN_001e2398");
    void CWorld_Add(CEntity* ent) __asm__("FUN_0018f8f8");
    void GrantAmmo(void* ped, s32 weaponType, s32 ammo) __asm__("FUN_00200268");
    void DMAudio_PlayOneShot(f32 x, f32 y, void* audio, s32 arg4, s32 arg5) __asm__("FUN_002fa458");
    f32 GameSin(f32 x) __asm__("FUN_0044a2d0");
    f32 GameCos(f32 x) __asm__("FUN_0044a0e0");
    void CShadows_StoreStaticShadow(f32, f32, f32, f32, f32, f32, f32, s32, CEntity*, s32, void*, CVectorPad*, s32, u8, u8, u8) __asm__("FUN_003899b0");
    void CCoronas_RegisterCorona(f32, f32, s32, f32, CEntity*, u8, u8, u8, u8, CVectorPad*, s32, s32) __asm__("FUN_0027dd10");
    s32 IsPedInVehicle(void* ped) __asm__("FUN_00219d50");
    void CPickups_CreateSomeMoney(CVectorPad* pos, s32 money) __asm__("FUN_001e17f0");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    f32 CWorld_FindGroundZFor3DCoord(f32 x, f32 y, f32 z, s32* found) __asm__("FUN_001967f8");
    s32 CWeapon_IsTypeMelee(void* weaponSlot) __asm__("FUN_002cea70");
    void CPed_CreateDeadPedPickupCoors(CPed* ped, f32* outX, f32* outY, f32* outZ) __asm__("FUN_001e1af0");
    void CPed_ClearWeapons(void* ped) __asm__("FUN_00200440");

    extern CVector TheCamera_m_matrix_pos_x __asm__("D_006F4500");
    extern void* gpShadowExplosionTex __asm__("D_0048917C");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern CCutsceneMgr* gGameState __asm__("D_0048F820");
    extern void* TheHud __asm__("D_0048F374");
    extern void* gTextObject __asm__("D_0048A2A0");
    extern u32 D_004CD30C;
    extern void* D_004CD308;
    extern CVectorPad D_004EFB40;
    extern u32 D_004CD310;
    extern u8 D_004A9CE8[];
    extern u8 D_004A9CF0[];
    extern u8 D_004A9CF8[];
    extern u8 D_004A9D00[];
    extern u8 D_004A9D08[];
    extern u8 D_004A9D50[];
    extern u8 D_004A9D58[];
    extern u8 D_004A9D60[];
    extern u8 D_004A9D68[];
    extern u8 D_004A9D70[];
    extern u8 D_004A9D78[];
    extern u8 D_004A9D80[];
    extern u8 D_004A9D88[];
    extern u8 D_004A9D90[];
    extern u8 D_004A9D98[];
    extern u8 D_004A9DA0[];
    extern u8 D_004A9DA8[];
    extern u8 D_004A9DB0[];
    extern u8 D_004A9DB8[];
    extern u8 D_004A9DF8[];
    extern u8 D_004A9E00[];
    extern u8 gString[] __asm__("D_004FF1C8");
    extern u8 gUString[] __asm__("D_004FF3C8");
    extern tPickupMessage D_0072D448[16];
    extern CPickupColor D_00486990[];
    extern u32 D_004CD314;
    extern u8 D_006EE250;

    void CPlaceable_SetPosn(f32 x, f32 y, f32 z, CEntity* ent) __asm__("FUN_00472688");
    void SetFrictionMoveSpeed(CEntity* ent, CVectorPad* speed) __asm__("FUN_003562c0");
    void UpdateRwFrame(CEntity* ent) __asm__("FUN_003c3208");
    s32 CWaterLevel_GetWaterLevel(f32 x, f32 y, f32 z, f32* outZ, s32 unk) __asm__("FUN_0026ee50");
    s32 FUN_003c5ea0(f32 x, f32 y, f32 z, f32 radius, void* veh);
    void PlayFrontEndSound(void* audio, s32 sound, s32 arg3) __asm__("FUN_002fa808");
    s32 CDarkel_FrenzyOnGoing(void) __asm__("FUN_002a9e08");
    s32 CStreaming_HasModelLoaded(u16 model) __asm__("FUN_003cba78");
    void CWeapon_Reload(void* weaponSlot) __asm__("FUN_002cdfb0");
    void CHud_Alloc(s32 arg) __asm__("FUN_00470cf8");
    void* AllocMemory(s32 size) __asm__("FUN_002bd148");
    void* CText_Construct(void* arg) __asm__("FUN_003fb340");
    void* Text_Get(void* text, void* key) __asm__("FUN_003fb1a8");
    void CHud_SetHelpMessage(void* hud, void* msg, s32 arg3, s32 arg4, s32 arg5) __asm__("FUN_0031c180");
    s32 CTheScripts_IsPlayerOnAMission(void) __asm__("FUN_00255da8");
    s32 CPickup_Collect(CPickup* pickup, CPed* ped, CVehicle* veh, s32 playerId, s32 unused, s16 modelOverride) __asm__("FUN_001ded90");
    void CPad_StartShake(void* pad, s32 duration, s32 freq) __asm__("FUN_00283908");
    void TriggerMessage(void* key, s32 arg2, s32 time, s32 arg4) __asm__("FUN_0025d090");
    s32 CPickups_GivePlayerGoodiesWithPickUpMI(u16 model, s32 playerId) __asm__("FUN_001e1fa8");
    s32 DoesPlayerWantNewWeapon(void* ped, s32 weaponType, s32 arg3) __asm__("FUN_00235760");
    void CPed_GiveWeapon(void* ped, s32 weaponType, s32 ammo, s32 arg4) __asm__("FUN_001ffe90");
    u8 CPed_GetWeaponSlot(void* ped, s32 weaponType) __asm__("FUN_00200148");
    void FormatString(void* dst, void* fmt, ...) __asm__("FUN_0045f378");
    void CPed_Say(void* ped, s32 arg) __asm__("FUN_00174a90");
    void CGameState_Alloc(void) __asm__("FUN_00472cf8");
    void CPointLights_AddLight(f32, f32, f32, f32, s32, CVectorPad*, CVectorPad*, s32, s32) __asm__("FUN_0040e1d0");
    s32 CSprite_CalcScreenCoors(CVectorPad* pos, CVectorPad* screenPos, f32* w, f32* h, s32 arg5) __asm__("FUN_0039fc48");
    void AsciiToUnicode(void* src, void* dst) __asm__("FUN_001a7660");
    void Font_SetStyle(s32 arg) __asm__("FUN_003f4000");
    void Font_Reset(void) __asm__("FUN_003f3c30");
    void Font_SetJustify(s32 arg) __asm__("FUN_003f41e0");
    void RGBA_Make(u8* col, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_00470e40");
    void Font_SetColor(u8* col) __asm__("FUN_003f4020");
    void Font_PrintString(void* str, s32 x, s32 y) __asm__("FUN_003f3d10");
    s32 CWorld_GetIsLineOfSightClear(CVectorPad* a, CVectorPad* b, s32, s32, s32, s32, s32, s32) __asm__("FUN_0018fc88");
    s32 CWorld_TestSphereAgainstWorld(f32 radius, CVectorPad* pos, s32, s32, s32, s32, s32, s32, s32) __asm__("FUN_00197908");
    void CMessages_AddBigMessage(void* text, s32 time, s32 flag) __asm__("FUN_003af508");
    void PlayerPed_Stub002394c0(void* ped, s32 time) __asm__("FUN_002394c0");
    void MultiplayerNoOp_003289c8(void* msg, u32, void* arg3, s32 arg4) __asm__("FUN_003289c8");
    void FUN_002379c0(void* ped, s32 armor);
    void* CObject_Alloc(s32 size) __asm__("FUN_00131380");
    void* FUN_001313a8(s32 size, s32 id);
    CEntity* CObject_Construct(void* mem, u16 model, s32 arg3) __asm__("FUN_00130f40");
    void FUN_00288320(s32 handle);
    void DestroyRwMatrix(void* unk) __asm__("FUN_002c04c8");

    void CPickups_Init(void) __asm__("FUN_001dd8f0");
    void CPickups_Update(void) __asm__("FUN_001dd978");
    s32 FUN_001dde40(CVectorPad* pos, s32 weaponType, u8 type, s32 quantity, s32 unk5, s32 unk6);
    s32 CPickups_TryToMerge_WeaponType(CVectorPad* pos, s32 weaponType, u8 type, s32 quantity) __asm__("FUN_001dded0");
    s32 CPickups_IsPickUpPickedUp(s32 pickupId) __asm__("FUN_001de078");
    void CPickups_RemovePickUp(s32 pickupIndex) __asm__("FUN_001de0b8");
    s32 CPickups_ClearPowerUpPickups(void) __asm__("FUN_001de198");
    s32 CPickups_IsPlayerNearPickup(f32 rangeSq, const CVectorPad* pos) __asm__("FUN_001decd0");
    void CPickup_ExtractAmmoFromPickup(CPickup* pickup, CPed* ped) __asm__("FUN_001df420");
    void CPickups_DoPickUpEffects(CEntity* ent) __asm__("FUN_001df618");
    void CPickups_DoCollectableEffects(CEntity* entity) __asm__("FUN_001e0b38");
    void CPickups_DoMoneyEffects(CEntity* entity) __asm__("FUN_001e0e08");
    void CPickups_RenderPickUpText(void) __asm__("FUN_001e10e8");
    CPickup* CPickups_FindPickUpForThisObject(CEntity* obj) __asm__("FUN_001e15a0");
    void CPickups_RemoveUnnecessaryPickups(f32 radius, const CVectorPad* center) __asm__("FUN_001e15f0");
    void CPed_CreateDeadPedMoney(CPed* ped) __asm__("FUN_001e1700");
    void CPed_CreateDeadPedWeaponPickups(CPed* ped) __asm__("FUN_001e1968");
    s32 CPickups_TestForPickupsInBubble(f32 range, const CVectorPad* pos) __asm__("FUN_001e1f08");
    void CPickups_PassTime(u32 time) __asm__("FUN_001e2348");
    void FUN_001e2d20(s32 weaponType);
    s32 CPickups_CanBeCollectedInVehicle(u32 model) __asm__("FUN_001e2e08");
    void FUN_001e2eb8(void);
}

#ifdef NON_MATCHING
void CPickups_Init(void) {
    D_004CD304 = 0;
    for (s16 i = 0; i < 336; i++) {
        CPickup& pickup = CPickups_aPickUps[i];
        pickup.m_eType = 0;
        pickup.m_nIndex = 1;
        pickup.m_pObject = NULL;
        pickup.m_pExtraObject = NULL;
        pickup.m_bUnk3B = 0;
        pickup.m_nUnk3C = -1;
    }
    for (s32 i = 19; i >= 0; i--) {
        D_0072D3F8[i] = 0;
    }
    D_004CD306 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001dd8f0);
#endif

#ifdef NON_MATCHING
void CPickups_Update(void) {
    if (FUN_00286898(GetPad(0)) != 0) {
        D_00486988 = 6;
    } else {
        s32 x = D_00486988 - 1;
        D_00486988 = (x < 0) ? 0 : x;
    }

    if (D_00486888 != 0) {
        s32 x = D_00486888 - 1;
        D_00486888 = (x < 0) ? 0 : x;
    }

    s32 slice = m_FrameCounter % 6;
    s32 start = slice * 0x35;
    s32 end = (slice + 1) * 0x35;
    for (s32 i = start; i < end; i++) {
        if (CPickups_aPickUps[i].m_eType != 0) {
            CPed* ped = FindPlayerPed();
            CVehicle* veh = FindPlayerVehicle();
            if (CPickup_Update(&CPickups_aPickUps[i], ped, veh, PlayerInFocus) != 0) {
                FUN_001e2c30(i);
            }
        }
    }

    for (s32 i = 0x140; i < 0x150; i++) {
        if (CPickups_aPickUps[i].m_eType != 0) {
            CPed* ped = FindPlayerPed();
            CVehicle* veh = FindPlayerVehicle();
            if (CPickup_Update(&CPickups_aPickUps[i], ped, veh, PlayerInFocus) != 0) {
                FUN_001e2c30(i);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001dd978);
#endif

#ifdef NON_MATCHING
s32 CPickups_GenerateNewOne(CVectorPad* pos, u32 model, u8 type, s32 quantity, s32 rate, s32 highPriority, s32 textKey) {
    if (FUN_004760e8(ms_pObjectPool) < 8) {
        return -1;
    }

    s32 slot = -1;
    s32 found = 0;
    if (type == 9 || highPriority != 0) {
        slot = 335;
        while (slot >= 0 && CPickups_aPickUps[slot].m_eType != 0) {
            slot--;
        }
        if (slot >= 0) {
            found = 1;
        }
    }

    if (!found) {
        slot = 0;
        while (slot < 320 && CPickups_aPickUps[slot].m_eType != 0) {
            slot++;
        }
        if (slot < 320) {
            found = 1;
        }
        if (!found) {
            slot = 0;
            while (slot < 320 && CPickups_aPickUps[slot].m_eType != 8) {
                slot++;
            }
            if (slot >= 320) {
                slot = 0;
                while (slot < 320 && CPickups_aPickUps[slot].m_eType != 4 && CPickups_aPickUps[slot].m_eType != 5) {
                    slot++;
                }
                if (slot >= 320) {
                    return -1;
                }
            }
        }
    }

    if (slot >= 336) {
        return -1;
    }

    CPickup& pickup = CPickups_aPickUps[slot];
    pickup.m_eType = type;
    pickup.m_bRemoved = 0;
    pickup.m_nQuantity = quantity;
    pickup.m_nTimer = m_snTimeInMilliseconds;
    pickup.m_bWasAmmoCollected = highPriority & 1;
    pickup.m_nUnk3C = -1;

    if (type == 16) {
        pickup.m_nTimer = m_snTimeInMilliseconds + quantity * 1000;
    }
    if (type == 4) {
        pickup.m_nTimer = m_snTimeInMilliseconds + 20000;
    }
    if (type == 5) {
        pickup.m_nTimer = m_snTimeInMilliseconds + 120000;
    }
    if (type == 8) {
        pickup.m_nTimer = m_snTimeInMilliseconds + 22000;
    }
    pickup.m_eModelIndex = model;
    pickup.m_vecPos = *pos;

    CPickup_GiveUsAPickUpObject(&pickup, &pickup.m_pObject, &pickup.m_pExtraObject, -1, -1);
    if (pickup.m_pObject != NULL) {
        CWorld_Add(pickup.m_pObject);
    }
    if (pickup.m_pExtraObject != NULL) {
        CWorld_Add(pickup.m_pExtraObject);
    }
    return FUN_001e2c90(slot);
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001ddb38);
#endif

s32 FUN_001dde40(CVectorPad* pos, s32 weaponType, u8 type, s32 quantity, s32 unk5, s32 unk6) {
    CVectorPad localPos = *pos;
    u32 model = CPickups_ModelForWeapon(weaponType);
    return CPickups_GenerateNewOne(&localPos, model, type, quantity, 0, unk5, unk6);
}

#ifdef NON_MATCHING
s32 CPickups_TryToMerge_WeaponType(CVectorPad* pos, s32 weaponType, u8 type, s32 quantity) {
    u32 model = CPickups_ModelForWeapon(weaponType);
    for (s32 i = 0; i < 336; i++) {
        CPickup& pickup = CPickups_aPickUps[i];
        if (pickup.m_eType == type && pickup.m_eModelIndex == model) {
            CVector diff;
            diff.x = pickup.m_vecPos.x - pos->x;
            diff.y = pickup.m_vecPos.y - pos->y;
            diff.z = pickup.m_vecPos.z - pos->z;
            f32 mag = VecMagV(diff);
            if (mag < 7.5f) {
                pickup.m_nQuantity += quantity;
                return 1;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001dded0);
#endif

#ifdef NON_MATCHING
u32 CPickups_ModelForWeapon(s32 weaponType) {
    return (u32)GetWeaponInfoForType(weaponType)->m_nModelId;
}
#else
extern "C" {
u32 FUN_001ddfc8(s32 weaponType) {
    u8* info = (u8*)GetWeaponInfoForType(weaponType);
    return *(u32*)(info + 0x60);
}
}
#endif

#ifdef NON_MATCHING
s32 CPickups_WeaponForModel(s32 model) {
    if (model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupBodyArmour) {
        return 0x29;
    } else if (model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupHealth) {
        return 0x28;
    } else if (model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupAdrenaline) {
        return 0x29;
    }
    if (model != -1) {
        void* mi = (model < ms_numModelInfos) ? ms_modelInfoPtrs[model] : NULL;
        return CSimpleModelInfo_GetRelatedModel(mi);
    }
    return 0;
}
#else
extern "C" {
s32 FUN_001ddfe8(s32 model) {
    if (model == *(u16*)(D_0048A040 + 0x9E)) {
        return 0x29;
    } else if (model == *(u16*)(D_0048A040 + 0xA2)) {
        return 0x28;
    } else if (model == *(u16*)(D_0048A040 + 0x9C)) {
        return 0x29;
    }
    if (model != -1) {
        void* mi = (model < ms_numModelInfos) ? ms_modelInfoPtrs[model] : NULL;
        return CSimpleModelInfo_GetRelatedModel(mi);
    }
    return 0;
}
}
#endif

#ifdef NON_MATCHING
s32 CPickups_IsPickUpPickedUp(s32 pickupId) {
    for (u32 i = 0; i < 20; i++) {
        if (D_0072D3F8[i] == pickupId) {
            D_0072D3F8[i] = 0;
            return 1;
        }
    }
    return 0;
}
#else
extern "C" {
s32 FUN_001de078(s32 pickupId) {
    for (u32 i = 0; i < 20; i++) {
        if (D_0072D3F8[i] == pickupId) {
            D_0072D3F8[i] = 0;
            return 1;
        }
    }
    return 0;
}
}
#endif

#ifdef NON_MATCHING
void CPickups_RemovePickUp(s32 pickupIndex) {
    s32 slot = CPickups_GetActualPickupIndex(pickupIndex);
    if (slot != -1) {
        CPickup& pickup = CPickups_aPickUps[slot];
        if (pickup.m_pObject != NULL) {
            CWorld_Remove(pickup.m_pObject, 1);
            if (pickup.m_pObject != NULL) {
                pickup.m_pObject->DestroyEntity(3);
            }
            pickup.m_pObject = NULL;
        }
        if (pickup.m_pExtraObject != NULL) {
            CWorld_Remove(pickup.m_pExtraObject, 1);
            if (pickup.m_pExtraObject != NULL) {
                pickup.m_pExtraObject->DestroyEntity(3);
            }
            pickup.m_pExtraObject = NULL;
        }
        pickup.m_bRemoved = 1;
        pickup.m_pPowerUp = NULL;
        pickup.m_eType = 0;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001de0b8);
#endif

#ifdef NON_MATCHING
s32 CPickups_ClearPowerUpPickups(void) {
    s32 found = 0;
    CPickup* p = CPickups_aPickUps;
    const CPickupModelIndices* modelIndices = (const CPickupModelIndices*)gpModelIndices;
    const CPowerUpGlobal* powerUpGlobal = (const CPowerUpGlobal*)gNetworkSession;
    for (s32 i = 335; i >= 0; i--, p++) {
        if (p->m_eModelIndex == modelIndices->m_nPowerUpPickup) {
            CPowerUpObject* powerUp = p->m_pPowerUp;
            if (powerUp != NULL) {
                if (powerUp->m_nEntityId == powerUpGlobal->m_nEntityId) {
                    powerUp->m_nActive = 0;
                    if (p->m_pPowerUp != NULL) {
                        p->m_pPowerUp->Destroy(3);
                    }
                }
                p->m_pPowerUp = NULL;
            }
            found = 1;
        }
    }
    return found;
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001de198);
#endif

#ifdef NON_MATCHING
s32 CPickup_Update(CPickup* pickup, CPed* ped, CVehicle* veh, u8 playerId) {
    s32 ret = 0;

    if (pickup->m_pObject != NULL) {
        pickup->m_pObject->SetPosn(pickup->m_vecPos.x, pickup->m_vecPos.y, pickup->m_vecPos.z);
        if (pickup->m_pExtraObject != NULL) {
            pickup->m_pExtraObject->SetPosn(pickup->m_vecPos.x, pickup->m_vecPos.y, pickup->m_vecPos.z);
        }
    }

    if (pickup->m_bRemoved != 0) {
        if (m_snTimeInMilliseconds <= pickup->m_nTimer) {
            return ret;
        }
        CVectorPad camPos1, camPos2, camPos3, camPos4;
        FindPlayerCoors(&camPos1);
        f32 dx1 = camPos1.x - pickup->m_vecPos.x;
        FindPlayerCoors(&camPos2);
        f32 dx2 = camPos2.x - pickup->m_vecPos.x;
        FindPlayerCoors(&camPos3);
        f32 dy1 = camPos3.y - pickup->m_vecPos.y;
        FindPlayerCoors(&camPos4);
        f32 dy2 = camPos4.y - pickup->m_vecPos.y;
        f32 distSq = dx1 * dx2 + dy1 * dy2;
        if (distSq <= 100.0f) {
            if (pickup->m_eType != 1 || distSq <= 2.4f) {
                return ret;
            }
        }
        CPickup_GiveUsAPickUpObject(pickup, &pickup->m_pObject, &pickup->m_pExtraObject, -1, -1);
        if (pickup->m_pObject != NULL) {
            CWorld_Add(pickup->m_pObject);
            pickup->m_bRemoved = 0;
            if (pickup->m_pExtraObject != NULL) {
                CWorld_Add(pickup->m_pExtraObject);
            }
        }
        return ret;
    }

    if (pickup->m_pObject == NULL) {
        CPickup_GiveUsAPickUpObject(pickup, &pickup->m_pObject, &pickup->m_pExtraObject, -1, -1);
        if (pickup->m_pObject != NULL) {
            CWorld_Add(pickup->m_pObject);
        }
        if (pickup->m_pExtraObject != NULL) {
            CWorld_Add(pickup->m_pExtraObject);
        }
        if (pickup->m_pObject == NULL) {
            return ret;
        }
    }

    if ((u8)(pickup->m_eType - 9) < 2) {
        if (pickup->m_eType == 9) {
            CPhysical* obj = static_cast<CPhysical*>(pickup->m_pObject);
            CVectorPad speed = obj->m_vecFrictionMoveSpeed;
            speed.z -= ms_fTimeStep * 0.01f;
            obj->SetFrictionMoveSpeed(speed);
            obj = static_cast<CPhysical*>(pickup->m_pObject);
            CVectorPad delta;
            delta.x = ms_fTimeStep * obj->m_vecFrictionMoveSpeed.x;
            delta.y = ms_fTimeStep * obj->m_vecFrictionMoveSpeed.y;
            delta.z = ms_fTimeStep * obj->m_vecFrictionMoveSpeed.z;
            obj->SetPosn(obj->m_matrix.pos.x + delta.x, obj->m_matrix.pos.y + delta.y, obj->m_matrix.pos.z + delta.z);
            obj = static_cast<CPhysical*>(pickup->m_pObject);
            if (obj->m_pMatrix != NULL) {
                *obj->m_pMatrix = obj->m_matrix;
            }
            pickup->m_pObject->UpdateRwFrame();
            f32 groundZ;
            obj = static_cast<CPhysical*>(pickup->m_pObject);
            if (CWaterLevel_GetWaterLevel(obj->m_matrix.pos.x, obj->m_matrix.pos.y, obj->m_matrix.pos.z + 5.0f, &groundZ, 0) != 0) {
                if (pickup->m_pObject->m_matrix.pos.z <= groundZ) {
                    pickup->m_eType = 10;
                }
            }
        } else if (pickup->m_eType == 10) {
            f32 groundZ;
            CPhysical* obj = static_cast<CPhysical*>(pickup->m_pObject);
            if (CWaterLevel_GetWaterLevel(obj->m_matrix.pos.x, obj->m_matrix.pos.y, obj->m_matrix.pos.z + 5.0f, &groundZ, 0) != 0) {
                pickup->m_pObject->m_matrix.pos.z = groundZ;
            }
            obj = static_cast<CPhysical*>(pickup->m_pObject);
            if (obj->m_pMatrix != NULL) {
                *obj->m_pMatrix = obj->m_matrix;
            }
            pickup->m_pObject->UpdateRwFrame();
            if (veh != NULL) {
                obj = static_cast<CPhysical*>(pickup->m_pObject);
                if (FUN_003c5ea0(obj->m_matrix.pos.x, obj->m_matrix.pos.y, obj->m_matrix.pos.z, 2.0f, veh) != 0) {
                    ret = 1;
                    CPickup_GetRidOfObjects(pickup);
                    pickup->m_eType = 0;
                    pickup->m_bRemoved = 1;
                    PlayFrontEndSound(DMAudio, 0x59, 0);
                }
            }
        }
    } else {
        bool canPickUp = false;
        if (CPickups_CanBeCollectedInVehicle(pickup->m_pObject->m_nModelIndex) == 0 || veh == NULL) {
            if (CPickups_IsPlayerNearPickup(1.8f, &pickup->m_vecPos) != 0) {
                canPickUp = true;
            }
        } else {
            CPhysical* obj = static_cast<CPhysical*>(pickup->m_pObject);
            if (FUN_003c5ea0(obj->m_matrix.pos.x, obj->m_matrix.pos.y, obj->m_matrix.pos.z, 2.0f, veh) != 0) {
                canPickUp = true;
            }
        }
        if (ped->m_fHealth <= 0.0f) {
            canPickUp = false;
        }
        if (canPickUp) {
            s32 weaponType = CPickups_WeaponForModel(pickup->m_pObject->m_nModelIndex);
            if (weaponType < 0x28) {
                if (CDarkel_FrenzyOnGoing() != 0) {
                    u16 m = pickup->m_pObject->m_nModelIndex;
                    if (m != ((CPickupModelIndices*)gpModelIndices)->m_nPickupBribe &&
                        m != ((CPickupModelIndices*)gpModelIndices)->m_nPickupHealth &&
                        m != ((CPickupModelIndices*)gpModelIndices)->m_nPickupBodyArmour &&
                        m != ((CPickupModelIndices*)gpModelIndices)->m_nPickupMoney) {
                        canPickUp = false;
                        pickup->m_bWasControlMessageShown = 0;
                        goto check_pickup;
                    }
                }
                if (weaponType < 0x28 && weaponType != 0) {
                    CWeaponInfo* info = GetWeaponInfoForType(weaponType);
                    s32 slot = info->m_nWeaponSlot;
                    CWeaponInfo* curInfo = GetWeaponInfoForType(FindPlayerPed()->m_Weapons[slot].m_eWeaponType);
                    s32 curWeapon = FindPlayerPed()->m_Weapons[slot].m_eWeaponType;
                    if (curWeapon != weaponType) {
                        if (info->m_nWeaponSlot == curInfo->m_nWeaponSlot &&
                            FindPlayerPed()->m_Weapons[slot].m_nAmmoTotal <= 0) {
                            canPickUp = true;
                        } else if (CStreaming_HasModelLoaded(pickup->m_pObject->m_nModelIndex) == 0) {
                            canPickUp = false;
                        } else if (curWeapon == 0) {
                            CPed* player = FindPlayerPed();
                            if ((u32)(m_snTimeInMilliseconds - player->m_nPadDownPressedInMilliseconds) < 1500) {
                                D_00486888 = 6;
                                canPickUp = false;
                            }
                        } else {
                            D_00486888 = 6;
                            if ((u32)(slot - 4) < 3 && (u8)(pickup->m_eType - 2) < 3) {
                                CPickup_ExtractAmmoFromPickup(pickup, ped);
                                CPed* player = FindPlayerPed();
                                CWeapon_Reload(&player->m_Weapons[slot]);
                            }
                            if (!pickup->m_bWasControlMessageShown) {
                                if (TheHud == NULL) {
                                    CHud_Alloc(0);
                                }
                                if (gTextObject == NULL) {
                                    gTextObject = CText_Construct(AllocMemory(5000));
                                }
                                CHud_SetHelpMessage(TheHud, Text_Get(gTextObject, D_004A9CE8), 0, 0, 1);
                                pickup->m_bWasControlMessageShown = 1;
                            }
                            if (D_00486988 == 0) {
                                canPickUp = false;
                            } else if (pickup->m_bWasControlMessageShown) {
                                if (TheHud == NULL) {
                                    CHud_Alloc(0);
                                }
                                CHud_SetHelpMessage(TheHud, NULL, 0, 0, 1);
                            }
                            CPed* player = FindPlayerPed();
                            if ((u32)(m_snTimeInMilliseconds - player->m_nPadDownPressedInMilliseconds) < 1500) {
                                canPickUp = false;
                            }
                        }
                    }
                }
            }
        } else if (pickup->m_bWasControlMessageShown) {
            if (TheHud == NULL) {
                CHud_Alloc(0);
            }
            CHud_SetHelpMessage(TheHud, NULL, 0, 0, 1);
            pickup->m_bWasControlMessageShown = 0;
        }

    check_pickup:
        if (canPickUp) {
            u16 m = pickup->m_pObject->m_nModelIndex;
            if (m == ((CPickupModelIndices*)gpModelIndices)->m_nPickupBodyArmour) {
                if ((f32)gPlayers[playerId].m_nMaxArmour - 0.2f < ped->m_fArmour) {
                    goto check_timeout;
                }
            }
            if (m == ((CPickupModelIndices*)gpModelIndices)->m_nPickupHealth) {
                if ((f32)gPlayers[playerId].m_nMaxHealth - 0.2f < ped->m_fHealth) {
                    goto check_timeout;
                }
            }
            if (m == ((CPickupModelIndices*)gpModelIndices)->m_nPickupBribe) {
                if (ped->m_nWantedLevel == 0) {
                    goto check_timeout;
                }
            }
            if (m == ((CPickupModelIndices*)gpModelIndices)->m_nPickupKillFrenzy || m == ((CPickupModelIndices*)gpModelIndices)->m_nPickupKillFrenzy2) {
                if (CTheScripts_IsPlayerOnAMission() != 0) {
                    goto check_timeout;
                }
            }
            pickup->m_nUnk3C = playerId;
            ret = CPickup_Collect(pickup, ped, veh, playerId, 100, -1);
            if (pickup->m_bWasControlMessageShown && ret != 0) {
                if (TheHud == NULL) {
                    CHud_Alloc(0);
                }
                CHud_SetHelpMessage(TheHud, NULL, 0, 0, 1);
            }
        }
    }

check_timeout:
    if (pickup->m_bRemoved == 0 &&
        (pickup->m_eType == 16 || pickup->m_eType == 4 || pickup->m_eType == 5 || pickup->m_eType == 8) &&
        pickup->m_nTimer < m_snTimeInMilliseconds) {
        CPickup_GetRidOfObjects(pickup);
        pickup->m_eType = 0;
        pickup->m_bRemoved = 1;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001de258);
#endif

#ifdef NON_MATCHING
s32 CPickups_IsPlayerNearPickup(f32 rangeSq, const CVectorPad* pos) {
    CPed* ped = FindPlayerPed();
    CVectorPad pedPos = ped->m_matrix.pos;
    CVectorPad pickupPos = *pos;
    if (Fabsf(pedPos.z - pickupPos.z) < 2.0f) {
        f32 dx = pedPos.x - pickupPos.x;
        f32 dy = pedPos.y - pickupPos.y;
        if (dx * dx + dy * dy < rangeSq) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001decd0);
#endif

#ifdef NON_MATCHING
s32 CPickup_Collect(CPickup* pickup, CPed* ped, CVehicle* veh, s32 playerId, s32 unused, s16 modelOverride) {
    if (pickup->m_pObject == NULL && modelOverride == -1) {
        return 0;
    }
    s32 ret = 0;
    s16 model = (modelOverride == -1) ? pickup->m_pObject->m_nModelIndex : modelOverride;
    if (model != ((CPickupModelIndices*)gpModelIndices)->m_nPickupProperty &&
        model != ((CPickupModelIndices*)gpModelIndices)->m_nPickupPropertyForSale) {
        CPad_StartShake(GetPad(0), 0x78, 100);
    }
    s32 weaponType = CPickups_WeaponForModel(model);

    switch (pickup->m_eType) {
        case 1: {
            s16 cost = D_00486930[weaponType];
            if (gPlayers[playerId].m_nMoney < cost) {
                TriggerMessage(D_004A9CF0, -1, 6000, -1);
                return 0;
            }
            if (CPickups_GivePlayerGoodiesWithPickUpMI(model, playerId) == 0) {
                if (DoesPlayerWantNewWeapon(ped, weaponType, 0) == 0) {
                    return 0;
                }
                CPed_GiveWeapon(ped, weaponType, D_00486890[weaponType], 1);
                ped->m_nChosenWeapon = CPed_GetWeaponSlot(ped, weaponType);
                PlayFrontEndSound(DMAudio, 0x4D, model - 0x156);
            }
            ret = 1;
            gPlayers[playerId].m_nMoney -= cost;
            CPickup_GetRidOfObjects(pickup);
            pickup->m_bRemoved = 1;
            pickup->m_nTimer = m_snTimeInMilliseconds + 5000;
            break;
        }
        case 2:
        case 11: {
            if (playerId >= 0) {
                if (CPickups_GivePlayerGoodiesWithPickUpMI(model, playerId) == 0) {
                    if (DoesPlayerWantNewWeapon(ped, weaponType, 0) == 0) {
                        return 0;
                    }
                    if (weaponType == 0) {
                        if (model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupCamera) {
                            if (veh != NULL) {
                                PlayFrontEndSound(DMAudio, 0x54, 0);
                                D_004CD30C = 1;
                                D_004CD308 = FindPlayerVehicle();
                                D_004EFB40 = pickup->m_pObject->m_matrix.pos;
                                D_004CD310 = m_snTimeInMilliseconds;
                            }
                        }
                    } else {
                        if (pickup->m_nQuantity != 0 || !pickup->m_bWasAmmoCollected) {
                            u32 ammo = (pickup->m_nQuantity != 0) ? pickup->m_nQuantity : D_004868E0[weaponType];
                            CPed_GiveWeapon(ped, weaponType, ammo, 1);
                        } else {
                            CPed_GiveWeapon(ped, weaponType, 0, 1);
                        }
                        if (ped->m_nChosenWeapon == CPed_GetWeaponSlot(ped, 0)) {
                            ped->m_nChosenWeapon = CPed_GetWeaponSlot(ped, weaponType);
                        }
                        PlayFrontEndSound(DMAudio, 0x4E, model - 0x156);
                    }
                }
            }
            if (pickup->m_eType == 2) {
                pickup->m_nTimer = m_snTimeInMilliseconds + 30000;
            } else if (pickup->m_eType == 11) {
                s32 delay = (model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupBribe) ? 300000 : 360000;
                pickup->m_nTimer = m_snTimeInMilliseconds + delay;
            }
            ret = 1;
            CPickup_GetRidOfObjects(pickup);
            pickup->m_bRemoved = 1;
            break;
        }
        case 3:
        case 4:
        case 5: {
            if (playerId >= 0 && CPickups_GivePlayerGoodiesWithPickUpMI(model, playerId) == 0) {
                if (DoesPlayerWantNewWeapon(ped, weaponType, 0) == 0) {
                    CPickup_ExtractAmmoFromPickup(pickup, ped);
                    return 0;
                }
                if (weaponType != 0) {
                    u32 ammo = pickup->m_nQuantity;
                    if (ammo == 0 && !pickup->m_bWasAmmoCollected) {
                        CPed_GiveWeapon(ped, weaponType, D_00486890[weaponType], 1);
                    } else {
                        CPed_GiveWeapon(ped, weaponType, ammo, 1);
                    }
                }
                if (model != ((CPickupModelIndices*)gpModelIndices)->m_nPickupSaveGame) {
                    PlayFrontEndSound(DMAudio, 0x4E, model - 0x156);
                }
            }
            ret = 1;
            CPickup_GetRidOfObjects(pickup);
            pickup->m_eType = 0;
            pickup->m_bRemoved = 1;
            break;
        }
        case 8: {
            gPlayers[playerId].m_nMoney += pickup->m_nQuantity;
            FormatString(gString, D_004A9CF8, pickup->m_nQuantity);
            CPickup_GetRidOfObjects(pickup);
            pickup->m_eType = 0;
            pickup->m_bRemoved = 1;
            PlayFrontEndSound(DMAudio, 0x55, 0);
            CPed_Say(ped, 0x79);
            return 1;
        }
        case 14: {
            if (D_00486988 == 0) {
                return 0;
            }
            if (CTheScripts_IsPlayerOnAMission() != 0) {
                if (TheHud == NULL) {
                    CHud_Alloc(0);
                }
                if (gTextObject == NULL) {
                    gTextObject = CText_Construct(AllocMemory(5000));
                }
                CHud_SetHelpMessage(TheHud, Text_Get(gTextObject, D_004A9D00), 1, 0, 1);
                return 0;
            }
            if ((u32)gPlayers[PlayerInFocus].m_nMoney < pickup->m_nQuantity) {
                if (TheHud == NULL) {
                    CHud_Alloc(0);
                }
                if (gTextObject == NULL) {
                    gTextObject = CText_Construct(AllocMemory(5000));
                }
                CHud_SetHelpMessage(TheHud, Text_Get(gTextObject, D_004A9D08), 1, 0, 1);
                return 0;
            }
            gPlayers[PlayerInFocus].m_nMoney -= pickup->m_nQuantity;
            if (TheHud == NULL) {
                CHud_Alloc(0);
            }
            CHud_SetHelpMessage(TheHud, NULL, 1, 0, 1);
            ret = 1;
            CPickup_GetRidOfObjects(pickup);
            pickup->m_eType = 0;
            pickup->m_bRemoved = 1;
            break;
        }
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001ded90);
#endif

#ifdef NON_MATCHING
void CPickup_ExtractAmmoFromPickup(CPickup* pickup, CPed* ped) {
    u32 weaponType = CPickups_WeaponForModel(pickup->m_pObject->m_nModelIndex);
    s32 weaponSlot = GetWeaponInfoForType(weaponType)->m_nWeaponSlot;
    if (pickup->m_eType != 1 && (u32)(weaponSlot - 4) < 3) {
        if (pickup->m_nQuantity != 0) {
            GrantAmmo(ped, (s32)weaponType, pickup->m_nQuantity);
            DMAudio_PlayOneShot((f32)weaponType, 1.0f, DMAudio, ped->m_audioEntityId, 0x38);
        } else if (!pickup->m_bWasAmmoCollected) {
            GrantAmmo(ped, (s32)weaponType, D_004868E0[weaponType]);
            DMAudio_PlayOneShot((f32)weaponType, 1.0f, DMAudio, ped->m_audioEntityId, 0x38);
        }
        pickup->m_nQuantity = 0;
        pickup->m_bWasAmmoCollected = 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001df420);
#endif

#ifdef NON_MATCHING
void CPickup_GetRidOfObjects(CPickup* pickup) {
    if (pickup->m_pObject != NULL) {
        CWorld_Remove(pickup->m_pObject, 1);
        if (pickup->m_pObject != NULL) {
            pickup->m_pObject->DestroyEntity(3);
        }
        pickup->m_pObject = NULL;
    }
    if (pickup->m_pExtraObject != NULL) {
        CWorld_Remove(pickup->m_pExtraObject, 1);
        if (pickup->m_pExtraObject != NULL) {
            pickup->m_pExtraObject->DestroyEntity(3);
        }
        pickup->m_pExtraObject = NULL;
    }
}
#else
extern "C" void FUN_001df590(CPickup* pickup) {
    if (pickup->m_pObject != NULL) {
        CWorld_Remove(pickup->m_pObject, 1);
        if (pickup->m_pObject != NULL) {
            CEntity* ent = pickup->m_pObject;
            (*(void (**)(CEntity*, s32))(*(u32*)((u8*)ent + 0x5C) + 0x10))(ent, 3);
        }
        pickup->m_pObject = NULL;
    }
    if (pickup->m_pExtraObject != NULL) {
        CWorld_Remove(pickup->m_pExtraObject, 1);
        if (pickup->m_pExtraObject != NULL) {
            CEntity* ent = pickup->m_pExtraObject;
            (*(void (**)(CEntity*, s32))(*(u32*)((u8*)ent + 0x5C) + 0x10))(ent, 3);
        }
        pickup->m_pExtraObject = NULL;
    }
}
#endif

#ifdef NON_MATCHING
struct CPickupMatrixTemp : public CMatrix {
    CMatrix* volatile m_pMatrix;
    volatile bool m_bOwnsMatrix;

    CPickupMatrixTemp() : m_pMatrix(NULL), m_bOwnsMatrix(false) {}
    ~CPickupMatrixTemp() {
        if (m_bOwnsMatrix && m_pMatrix != NULL) {
            DestroyRwMatrix(m_pMatrix);
        }
    }
};

static inline CEntity* PickupCoronaEntity(CEntity* ent, s32 offset) {
    return (CEntity*)((u8*)ent + offset);
}

void CPickups_DoPickUpEffects(CEntity* ent) {
    bool doEffects = true;
    s32 colorIdx = 0;

    CPickup* pickup = CPickups_FindPickUpForThisObject(ent);
    if (pickup == NULL) {
        return;
    }
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    if (gGameState->m_bRunning != 0) {
        return;
    }

    CObject* object = static_cast<CObject*>(ent);
    s16 model = ent->m_nModelIndex;
    if (model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupKillFrenzy ||
        model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupKillFrenzy2) {
        if (CTheScripts_IsPlayerOnAMission() == 0 && CDarkel_FrenzyOnGoing() == 0) {
            ent->m_bDoNotRender = 0;
        } else {
            ent->m_bDoNotRender = 1;
        }
    }

    if (ent->m_bDoNotRender) {
        return;
    }

    u16 umodel = (u16)model;
    if (umodel == ((CPickupModelIndices*)gpModelIndices)->m_nPickupAdrenaline ||
        umodel == ((CPickupModelIndices*)gpModelIndices)->m_nPickupCamera) {
        doEffects = false;
        colorIdx = 0x28;
    } else if (umodel == ((CPickupModelIndices*)gpModelIndices)->m_nPickupBodyArmour) {
        colorIdx = 0x29;
    } else if (umodel == ((CPickupModelIndices*)gpModelIndices)->m_nPickupBribe ||
               umodel == ((CPickupModelIndices*)gpModelIndices)->m_nPickupInfo ||
               umodel == ((CPickupModelIndices*)gpModelIndices)->m_nPickupKillFrenzy ||
               umodel == ((CPickupModelIndices*)gpModelIndices)->m_nPickupKillFrenzy2) {
        doEffects = false;
    } else if (umodel == ((CPickupModelIndices*)gpModelIndices)->m_nPickupHealth ||
               umodel == ((CPickupModelIndices*)gpModelIndices)->m_nPickupBonus) {
        doEffects = false;
        colorIdx = 0x28;
    } else if (umodel == ((CPickupModelIndices*)gpModelIndices)->m_nPickupProperty ||
               umodel == ((CPickupModelIndices*)gpModelIndices)->m_nPickupPropertyForSale ||
               umodel == ((CPickupModelIndices*)gpModelIndices)->m_nPickupRevenue ||
               umodel == ((CPickupModelIndices*)gpModelIndices)->m_nPickupSaveGame) {
        doEffects = false;
    } else if (umodel == ((CPickupModelIndices*)gpModelIndices)->m_nPickupClothes ||
               umodel == ((CPickupModelIndices*)gpModelIndices)->m_nPickupPowerUp1 ||
               umodel == ((CPickupModelIndices*)gpModelIndices)->m_nPickupPowerUp2 ||
               umodel == ((CPickupModelIndices*)gpModelIndices)->m_nPickupPowerUp3) {
        doEffects = false;
        colorIdx = 0x28;
    } else if (umodel == ((CPickupModelIndices*)gpModelIndices)->m_nPowerUpPickup ||
               umodel == ((CPickupModelIndices*)gpModelIndices)->m_nPickupSpecial1 ||
               umodel == ((CPickupModelIndices*)gpModelIndices)->m_nPickupSpecial2) {
        doEffects = false;
    } else {
        colorIdx = CPickups_WeaponForModel(umodel);
    }

    CVectorPad pos = pickup->m_vecPos;
    if (doEffects) {
        u32 timerVal = (m_snTimeInMilliseconds >> 9) & 7;
        bool corona1 = false;
        if (timerVal > 2) {
            corona1 = true;
            if (timerVal == 3) {
                corona1 = (GetRandomNumber() & 3) != 0;
            }
        }

        u32 timerVal2 = (timerVal - 1) & 7;
        bool corona2 = false;
        if (timerVal2 > 2) {
            corona2 = true;
            if (timerVal2 == 3) {
                corona2 = (GetRandomNumber() & 3) != 0;
            }
        }

        if (object->m_bAmmoCollected) {
            corona2 = false;
            corona1 = false;
        }

        const CPickupColor& col = D_00486990[colorIdx];
        if (corona1) {
            CCoronas_RegisterCorona(-0.76f, 65.0f, 0, -0.4f, ent,
                         (u8)(s32)((f32)col.r * 0.45f),
                         (u8)(s32)((f32)col.g * 0.45f),
                         (u8)(s32)((f32)col.b * 0.45f), 0xFF, &pos, 7, 0);
            CShadows_StoreStaticShadow(2.0f, 0.0f, 0.0f, -2.0f, 4.0f, 1.0f, 40.0f, 0, ent, 2,
                         gpShadowExplosionTex, &pos, 0,
                         (u8)(s32)((f32)col.r * 0.3f),
                         (u8)(s32)((f32)col.g * 0.3f),
                         (u8)(s32)((f32)col.b * 0.3f));
            CVectorPad lightPos = pos;
            CVectorPad lightDir;
            lightDir.x = 0.0f;
            lightDir.y = 0.0f;
            lightDir.z = 0.0f;
            u8 random = (u8)GetRandomNumber();
            CPointLights_AddLight((f32)(random & 0xF) * 0.1f + 3.0f,
                         (f32)col.r * 0.00390625f,
                         (f32)col.g * 0.00390625f,
                         (f32)col.b * 0.00390625f,
                         0, &lightPos, &lightDir, 0, 1);
        } else {
            CCoronas_RegisterCorona(-0.57f, 65.0f, 0, 1.5f, ent, 0, 0, 0, 0xFF, &pos, 7, 0);
        }

        if (corona2) {
            CCoronas_RegisterCorona(-0.6f, 65.0f, 0, -0.4f, PickupCoronaEntity(ent, 1),
                         (u8)(s32)((f32)col.r * 0.55f),
                         (u8)(s32)((f32)col.g * 0.55f),
                         (u8)(s32)((f32)col.b * 0.55f), 0xFF, &pos, 7, 0);
            if (!corona1) {
                CShadows_StoreStaticShadow(2.0f, 0.0f, 0.0f, -2.0f, 4.0f, 1.0f, 40.0f, 0, ent, 2,
                             gpShadowExplosionTex, &pos, 0,
                             (u8)(s32)((f32)col.r * 0.25f),
                             (u8)(s32)((f32)col.g * 0.25f),
                             (u8)(s32)((f32)col.b * 0.25f));
            }
        } else {
            CCoronas_RegisterCorona(-0.45f, 65.0f, 0, 1.5f, PickupCoronaEntity(ent, 1), 0, 0, 0, 0xFF, &pos, 7, 0);
        }
    }

    if (object->m_bPickupObjWithMessage || object->m_bOutOfStock ||
        object->m_nBonusValue != 0 || object->m_nCostValue != 0) {
        const CVectorPad& camPos = TheCamera.GetPosition();
        f32 dx = camPos.x - ent->m_matrix.pos.x;
        f32 dy = camPos.y - ent->m_matrix.pos.y;
        f32 dist = VecMag(dx, dy, 0.0f);
        if (dist < 14.0f && D_004CD304 < 16) {
            CVectorPad worldPos(ent->m_matrix.pos.x, ent->m_matrix.pos.y, ent->m_matrix.pos.z + 0.7f);
            CVectorPad screenPos;
            f32 distX;
            f32 distY;
            if (CSprite_CalcScreenCoors(&worldPos, &screenPos, &distX, &distY, 1) != 0) {
                tPickupMessage* msg = &D_0072D448[D_004CD304];
                msg->x = screenPos.x;
                msg->y = screenPos.y;
                msg->distX = distX;
                msg->distY = distY;
                msg->weaponType = CPickups_WeaponForModel(ent->m_nModelIndex);
                const CPickupColor& col = D_00486990[colorIdx];
                msg->r = col.r;
                msg->g = col.g;
                msg->b = col.b;
                msg->a = (u8)(s32)((1.0f - dist * 0.071428575f) * 255.0f);
                if (object->m_bOutOfStock) {
                    msg->bOutOfStock |= 1;
                } else {
                    msg->bOutOfStock &= ~1;
                }
                msg->quantity = (u8)object->m_nBonusValue;
                msg->money = object->m_nCostValue;
                D_004CD304++;
            }
        }
    }

    s16 curModel = ent->m_nModelIndex;
    CBaseModelInfo* modelInfo = ms_modelInfoPtrs[curModel];
    CColModel* colModel = modelInfo->GetColModel();
    const CVectorPad& boundMin = colModel->m_boundBox.m_vecMin;
    const CVectorPad& boundMax = colModel->m_boundBox.m_vecMax;
    f32 dimX = boundMax.x - boundMin.x;
    f32 dimY = boundMax.y - boundMin.y;
    f32 dimZ = boundMax.z - boundMin.z;
    f32 maxDim = (dimY < dimZ) ? dimZ : dimY;
    f32 maxDim2 = (dimX < maxDim) ? maxDim : dimX;
    if (maxDim2 <= 0.0f) {
        return;
    }

    f32 scale = 1.2f / maxDim2;
    scale = (((scale > 1.0f) ? scale : 1.0f) - 1.0f) * 0.6f + 1.0f;
    if (curModel == 0x16A || curModel == 0x16E) {
        scale = 1.2f;
    }

    f32 angle = (f32)(m_snTimeInMilliseconds & 0x7FF) * 0.0030566407f;
    f32 cosAngle = GameCos(angle) * scale;
    f32 sinAngle = GameSin(angle);
    ent->m_matrix.right.x = cosAngle;
    ent->m_matrix.right.y = sinAngle * scale;
    ent->m_matrix.right.z = 0.0f;
    ent->m_matrix.up.x = -(sinAngle * scale);
    ent->m_matrix.up.y = cosAngle;
    ent->m_matrix.up.z = 0.0f;
    ent->m_matrix.at.x = 0.0f;
    ent->m_matrix.at.y = 0.0f;
    ent->m_matrix.at.z = scale;

    if (ent->m_nModelIndex == 0x16E) {
        ent->m_matrix.pos.x = pickup->m_vecPos.x;
        ent->m_matrix.pos.y = pickup->m_vecPos.y;
        ent->m_matrix.pos.z = pickup->m_vecPos.z;

        CPickupMatrixTemp m1;
        f32 cosX = GameCos(ent->m_matrix.right.z);
        f32 sinX = GameSin(0.0f);
        m1.right.x = 1.0f;
        m1.right.y = 0.0f;
        m1.right.z = 0.0f;
        m1.up.x = 0.0f;
        m1.up.y = cosX;
        m1.up.z = sinX;
        m1.at.x = 0.0f;
        m1.at.y = -sinX;
        m1.at.z = cosX;
        m1.pos.x = 0.0f;
        m1.pos.y = 0.0f;
        m1.pos.z = 0.0f;

        f32 cosRotX = GameCos(0.0781384f);
        f32 sinRotX = GameSin(0.0781384f);
        f32 cosRotY = GameCos(-0.51890385f);
        f32 sinRotY = GameSin(-0.51890385f);
        f32 cosRotZ = GameCos(-0.018570304f);
        f32 sinRotZ = GameSin(-0.018570304f);

        CPickupMatrixTemp rot;
        rot.right.x = sinRotZ * sinRotY - cosRotZ * sinRotX * cosRotY;
        rot.right.y = cosRotZ * sinRotY + sinRotZ * sinRotX * cosRotY;
        rot.right.z = -cosRotX * cosRotY;
        rot.up.x = -cosRotZ * cosRotX;
        rot.up.y = sinRotZ * cosRotX;
        rot.up.z = sinRotX;
        rot.at.x = sinRotZ * cosRotY + cosRotZ * sinRotX * sinRotY;
        rot.at.y = cosRotZ * cosRotY - sinRotZ * sinRotX * sinRotY;
        rot.at.z = cosRotX * sinRotY;
        rot.pos.x = 0.829f;
        rot.pos.y = -0.001f;
        rot.pos.z = 0.226f;

        CPickupMatrixTemp m2;
        m2.right.x = rot.right.x * m1.right.x + rot.up.x * m1.right.y + rot.at.x * m1.right.z;
        m2.right.y = rot.right.y * m1.right.x + rot.up.y * m1.right.y + rot.at.y * m1.right.z;
        m2.right.z = rot.right.z * m1.right.x + rot.up.z * m1.right.y + rot.at.z * m1.right.z;
        m2.up.x = rot.right.x * m1.up.x + rot.up.x * m1.up.y + rot.at.x * m1.up.z;
        m2.up.y = rot.right.y * m1.up.x + rot.up.y * m1.up.y + rot.at.y * m1.up.z;
        m2.up.z = rot.right.z * m1.up.x + rot.up.z * m1.up.y + rot.at.z * m1.up.z;
        m2.at.x = rot.right.x * m1.at.x + rot.up.x * m1.at.y + rot.at.x * m1.at.z;
        m2.at.y = rot.right.y * m1.at.x + rot.up.y * m1.at.y + rot.at.y * m1.at.z;
        m2.at.z = rot.right.z * m1.at.x + rot.up.z * m1.at.y + rot.at.z * m1.at.z;
        m2.pos.x = 0.829f;
        m2.pos.y = -0.001f;
        m2.pos.z = 0.226f;

        CMatrix out;
        out.right.x = ent->m_matrix.right.x * m2.right.x + ent->m_matrix.up.x * m2.right.y + ent->m_matrix.at.x * m2.right.z;
        out.right.y = ent->m_matrix.right.y * m2.right.x + ent->m_matrix.up.y * m2.right.y + ent->m_matrix.at.y * m2.right.z;
        out.right.z = ent->m_matrix.right.z * m2.right.x + ent->m_matrix.up.z * m2.right.y + ent->m_matrix.at.z * m2.right.z;
        out.up.x = ent->m_matrix.right.x * m2.up.x + ent->m_matrix.up.x * m2.up.y + ent->m_matrix.at.x * m2.up.z;
        out.up.y = ent->m_matrix.right.y * m2.up.x + ent->m_matrix.up.y * m2.up.y + ent->m_matrix.at.y * m2.up.z;
        out.up.z = ent->m_matrix.right.z * m2.up.x + ent->m_matrix.up.z * m2.up.y + ent->m_matrix.at.z * m2.up.z;
        out.at.x = ent->m_matrix.right.x * m2.at.x + ent->m_matrix.up.x * m2.at.y + ent->m_matrix.at.x * m2.at.z;
        out.at.y = ent->m_matrix.right.y * m2.at.x + ent->m_matrix.up.y * m2.at.y + ent->m_matrix.at.y * m2.at.z;
        out.at.z = ent->m_matrix.right.z * m2.at.x + ent->m_matrix.up.z * m2.at.y + ent->m_matrix.at.z * m2.at.z;
        out.pos.x = ent->m_matrix.right.x * m2.pos.x + ent->m_matrix.up.x * m2.pos.y + ent->m_matrix.at.x * m2.pos.z + ent->m_matrix.pos.x;
        out.pos.y = ent->m_matrix.right.y * m2.pos.x + ent->m_matrix.up.y * m2.pos.y + ent->m_matrix.at.y * m2.pos.z + ent->m_matrix.pos.y;
        out.pos.z = ent->m_matrix.right.z * m2.pos.x + ent->m_matrix.up.z * m2.pos.y + ent->m_matrix.at.z * m2.pos.z + ent->m_matrix.pos.z;
        ent->m_matrix = out;
        if (ent->m_pMatrix != NULL) {
            *ent->m_pMatrix = ent->m_matrix;
        }
    }

    if (doEffects) {
        CVectorPad axis;
        if (dimX == maxDim2) {
            axis.x = dimX;
            axis.y = 0.0f;
            axis.z = 0.0f;
        } else if (dimY == maxDim2) {
            axis.x = 0.0f;
            axis.y = dimY;
            axis.z = 0.0f;
        } else {
            axis.x = 0.0f;
            axis.y = 0.0f;
            axis.z = dimZ;
        }

        const CPickupColor& col = D_00486990[colorIdx];
        for (s32 i = 0; i < 4; i++) {
            f32 frac = (f32)i * 0.33333334f;
            f32 ax = frac * axis.x;
            f32 ay = frac * axis.y;
            f32 az = frac * axis.z;
            CVectorPad pt;
            pt.x = ent->m_matrix.right.x * ax + ent->m_matrix.up.x * ay + ent->m_matrix.at.x * az + ent->m_matrix.pos.x;
            pt.y = ent->m_matrix.right.y * ax + ent->m_matrix.up.y * ay + ent->m_matrix.at.y * az + ent->m_matrix.pos.y;
            pt.z = ent->m_matrix.right.z * ax + ent->m_matrix.up.z * ay + ent->m_matrix.at.z * az + ent->m_matrix.pos.z;
            CCoronas_RegisterCorona(-1.0f, 65.0f, 0, -0.5f, PickupCoronaEntity(ent, 2 + i),
                         (u8)(s32)((f32)col.r * 0.15f),
                         (u8)(s32)((f32)col.g * 0.15f),
                         (u8)(s32)((f32)col.b * 0.15f), 0xFF, &pt, 0, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001df618);
#endif

#ifdef NON_MATCHING
void CPickups_DoCollectableEffects(CEntity* entity) {
    CVectorPad pos = entity->m_matrix.pos;
    f32 dx = TheCamera_m_matrix_pos_x.x - pos.x;
    f32 dy = TheCamera_m_matrix_pos_x.y - pos.y;
    f32 dz = TheCamera_m_matrix_pos_x.z - pos.z;
    f32 dist = VecMag(dx, dy, dz);
    if (dist < 14.0f) {
        f32 s = GameSin(static_cast<f32>((m_snTimeInMilliseconds + reinterpret_cast<u32>(entity)) & 0x7FF) * 0.0030664064f);
        u8 intensity = static_cast<u8>(static_cast<s32>((s * 0.5f + 0.5f) * (14.0f - dist) * 0.071428575f * 255.0f));
        CShadows_StoreStaticShadow(2.0f, 0.0f, 0.0f, -2.0f, 4.0f, 1.0f, 40.0f, 0, entity, 2, gpShadowExplosionTex, &pos, 0, intensity, intensity, intensity);
        CCoronas_RegisterCorona(-0.6f, 40.0f, 0, 1.5f, entity, intensity, intensity, intensity, 0xFF, &pos, 5, 0);
    }
    f32 angle = static_cast<f32>(m_snTimeInMilliseconds & 0xFFF) * 0.0015283204f;
    entity->m_matrix.SetRotateZOnly(angle);
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001e0b38);
#endif

#ifdef NON_MATCHING
void CPickups_DoMoneyEffects(CEntity* entity) {
    CVectorPad pos = entity->m_matrix.pos;
    f32 dx = TheCamera_m_matrix_pos_x.x - pos.x;
    f32 dy = TheCamera_m_matrix_pos_x.y - pos.y;
    f32 dz = TheCamera_m_matrix_pos_x.z - pos.z;
    f32 dist = VecMag(dx, dy, dz);
    if (dist < 20.0f) {
        f32 s = GameSin(static_cast<f32>((m_snTimeInMilliseconds + reinterpret_cast<u32>(entity)) & 0x3FF) * 0.0061328127f);
        u8 intensity = static_cast<u8>(static_cast<s32>((s * 0.2f + 0.3f) * (20.0f - dist) * 0.05f * 64.0f));
        CShadows_StoreStaticShadow(2.0f, 0.0f, 0.0f, -2.0f, 4.0f, 1.0f, 40.0f, 0, entity, 2, gpShadowExplosionTex, &pos, 0, 0, intensity, 0);
        CCoronas_RegisterCorona(-0.4f, 40.0f, 0, 1.5f, entity, 0, intensity, 0, 0xFF, &pos, 7, 0);
    }
    f32 angle = static_cast<f32>(m_snTimeInMilliseconds & 0x7FF) * 0.0030566407f;
    entity->m_matrix.SetRotateZOnly(angle);
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001e0e08);
#endif

#ifdef NON_MATCHING
#define PICKUP_TEXT_FOR_KEY(dst, key) \
    do { \
        if (gTextObject == NULL) { \
            gTextObject = CText_Construct(AllocMemory(5000)); \
        } \
        dst = Text_Get(gTextObject, key); \
    } while (0)

void CPickups_RenderPickUpText(void) {
    u8 color[16];
    for (s32 i = 0; i < D_004CD304; i++) {
        void* text = NULL;
        if (D_0072D448[i].money != 0) {
            FormatString(gString, D_004A9CF8, D_0072D448[i].money);
            AsciiToUnicode(gString, gUString);
            text = gUString;
        } else {
            switch (D_0072D448[i].quantity) {
                case 0:
                    if (static_cast<u32>(D_0072D448[i].weaponType - 0x28) > 1) {
                        if ((D_0072D448[i].bOutOfStock & 1) == 0) {
                            FormatString(gString, D_004A9CF8, D_00486930[D_0072D448[i].weaponType]);
                            AsciiToUnicode(gString, gUString);
                            text = gUString;
                            break;
                        }
                        PICKUP_TEXT_FOR_KEY(text, D_004A9D50);
                    }
                    break;
                case 1: PICKUP_TEXT_FOR_KEY(text, D_004A9D58); break;
                case 2: PICKUP_TEXT_FOR_KEY(text, D_004A9D60); break;
                case 3: PICKUP_TEXT_FOR_KEY(text, D_004A9D68); break;
                case 4: PICKUP_TEXT_FOR_KEY(text, D_004A9D70); break;
                case 5: PICKUP_TEXT_FOR_KEY(text, D_004A9D78); break;
                case 6: PICKUP_TEXT_FOR_KEY(text, D_004A9D80); break;
                case 7: PICKUP_TEXT_FOR_KEY(text, D_004A9D88); break;
                case 8: PICKUP_TEXT_FOR_KEY(text, D_004A9D90); break;
                case 9: PICKUP_TEXT_FOR_KEY(text, D_004A9D98); break;
                case 10: PICKUP_TEXT_FOR_KEY(text, D_004A9DA0); break;
                case 11: PICKUP_TEXT_FOR_KEY(text, D_004A9DA8); break;
                case 12: PICKUP_TEXT_FOR_KEY(text, D_004A9DB0); break;
                case 13: PICKUP_TEXT_FOR_KEY(text, D_004A9DB8); break;
            }
        }
        if (text != NULL) {
            Font_SetStyle(1);
            Font_Reset();
            Font_SetJustify(2);
            RGBA_Make(color, D_0072D448[i].r, D_0072D448[i].g, D_0072D448[i].b, D_0072D448[i].a);
            Font_SetColor(color);
            Font_PrintString(text, static_cast<s32>(D_0072D448[i].x), static_cast<s32>(D_0072D448[i].y));
        }
    }
    D_004CD304 = 0;
}
#undef PICKUP_TEXT_FOR_KEY
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001e10e8);
#endif

INCLUDE_ASM("asm/nonmatchings/pickups", func_001E1598);

#ifdef NON_MATCHING
CPickup* CPickups_FindPickUpForThisObject(CEntity* obj) {
    for (s32 i = 0; i < 336; i++) {
        if (CPickups_aPickUps[i].m_eType != 0 && (CPickups_aPickUps[i].m_pObject == obj || CPickups_aPickUps[i].m_pExtraObject == obj)) {
            return &CPickups_aPickUps[i];
        }
    }
    return NULL;
}
#else
extern "C" CPickup* FUN_001e15a0(CEntity* obj) {
    for (s32 i = 0; i < 336; i++) {
        if (CPickups_aPickUps[i].m_eType != 0 && (CPickups_aPickUps[i].m_pObject == obj || CPickups_aPickUps[i].m_pExtraObject == obj)) {
            return &CPickups_aPickUps[i];
        }
    }
    return NULL;
}
#endif

#ifdef NON_MATCHING
void CPickups_RemoveUnnecessaryPickups(f32 radius, const CVectorPad* center) {
    for (s32 i = 0; i < 336; i++) {
        CPickup& pickup = CPickups_aPickUps[i];
        if (pickup.m_eType == 4 || pickup.m_eType == 8) {
            CVector diff;
            diff.x = pickup.m_vecPos.x - center->x;
            diff.y = pickup.m_vecPos.y - center->y;
            diff.z = pickup.m_vecPos.z - center->z;
            if (VecMagV(diff) < radius) {
                CPickup_GetRidOfObjects(&pickup);
                pickup.m_bRemoved = 1;
                pickup.m_eType = 0;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001e15f0);
#endif

#ifdef NON_MATCHING
void CPed_CreateDeadPedMoney(CPed* ped) {
    if (CGame_nastyGame != 0) {
        s16 model = ped->m_nModelIndex;
        if (model != 8 && model != 9 && model != 10 && model != 11 && model != 12 && model != 13 &&
            model != 0x77 && model != 0x61 && model != 0x62 &&
            (ped->CharCreatedBy != 2 || (ped->m_nPedFlags & 0x400000) != 0) &&
            !ped->IsInVehicle() && ped->m_nPedMoney >= 10) {
            CVectorPad pos = ped->m_matrix.pos;
            CPickups_CreateSomeMoney(&pos, ped->m_nPedMoney);
            ped->m_nPedMoney = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001e1700);
#endif

#ifdef NON_MATCHING
void CPickups_CreateSomeMoney(CVectorPad* pos, s32 money) {
    s32 count = money / 30 + 1;
    if (count > 4) {
        count = 4;
    }
    s32 perPickup = money / count;
    for (s32 i = 0; i < count; i++) {
        f32 angle = static_cast<f32>(static_cast<u8>(GetRandomNumber())) * 0.024543693f;
        pos->x += GameSin(angle) * 1.5f;
        angle = static_cast<f32>(static_cast<u8>(GetRandomNumber())) * 0.024543693f;
        pos->y += GameCos(angle) * 1.5f;
        s32 found = 0;
        f32 z = CWorld_FindGroundZFor3DCoord(pos->x, pos->y, pos->z, &found);
        pos->z = z + 0.5f;
        if (found != 0) {
            CVectorPad spawnPos = *pos;
            u16 model = ((CPickupModelIndices*)gpModelIndices)->m_nPickupMoney;
            u32 r = GetRandomNumber();
            CPickups_GenerateNewOne(&spawnPos, model, 8, perPickup + (r & 3), 0, 0, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001e17f0);
#endif

#ifdef NON_MATCHING
void CPed_CreateDeadPedWeaponPickups(CPed* ped) {
    if (ped->IsInVehicle() != 0) {
        return;
    }
    CVectorPad pos;
    for (s32 i = 0; i < 10; i++) {
        CWeapon& weapon = ped->m_Weapons[i];
        s32 weaponType = weapon.m_eWeaponType;
        if (weaponType == 0 || weaponType == 0x24 ||
            (weapon.m_nAmmoTotal == 0 && !weapon.IsTypeMelee())) {
            continue;
        }
        CPed_CreateDeadPedPickupCoors(ped, &pos.x, &pos.y, &pos.z);
        pos.z += 0.3f;
        s32 ammo = D_004868E0[weaponType] >> 1;
        if (weapon.m_nAmmoTotal < ammo) {
            ammo = weapon.m_nAmmoTotal;
        }
        if (CPickups_TryToMerge_WeaponType(&pos, weaponType, 4, ammo) != 1) {
            FUN_001dde40(&pos, weaponType, 4, ammo, 0, 0);
        }
    }
    ped->ClearWeapons();
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001e1968);
#endif

#ifdef NON_MATCHING
void CPed_CreateDeadPedPickupCoors(CPed* ped, f32* outX, f32* outY, f32* outZ) {
    for (s32 i = 0; i < 32; i++) {
        f32 angle1 = static_cast<f32>(static_cast<u8>(GetRandomNumber())) * 0.024543693f;
        f32 x = ped->m_matrix.pos.x + GameSin(angle1) * 1.5f;
        f32 angle2 = static_cast<f32>(static_cast<u8>(GetRandomNumber())) * 0.024543693f;
        f32 y = ped->m_matrix.pos.y + GameCos(angle2) * 1.5f;
        s32 found = 0;
        f32 z = CWorld_FindGroundZFor3DCoord(x, y, ped->m_matrix.pos.z, &found) + 0.5f;
        if (found != 0) {
            CVectorPad startPos = ped->m_matrix.pos;
            startPos.z += 0.3f;
            f32 dx = x - startPos.x;
            f32 dy = y - startPos.y;
            f32 dz = z - startPos.z;
            f32 len = VecMag(dx, dy, dz);
            f32 scale = (len + 0.4f) / len;
            CVectorPad endPos;
            endPos.x = startPos.x + dx * scale;
            endPos.y = startPos.y + dy * scale;
            endPos.z = startPos.z + dz * scale;

            CVectorPad camPos1, camPos2, camPos3, camPos4;
            FindPlayerCoors(&camPos1);
            f32 cx1 = x - camPos1.x;
            FindPlayerCoors(&camPos2);
            f32 cx2 = x - camPos2.x;
            FindPlayerCoors(&camPos3);
            f32 cy1 = y - camPos3.y;
            FindPlayerCoors(&camPos4);
            f32 cy2 = y - camPos4.y;
            bool fallback = (i > 16);
            if ((VecMag(cx1 * cx2, cy1 * cy2, 0.0f) > 2.0f || fallback)) {
                CVectorPad testPos;
                testPos.x = x;
                testPos.y = y;
                testPos.z = z;
                testPos.pad = ped->m_matrix.pos.pad;
                if (fallback || CPickups_TestForPickupsInBubble(1.3f, &testPos) != 1) {
                    if (CWorld_GetIsLineOfSightClear(&endPos, &startPos, 1, i < 16, 0, i < 16, 0, 0) != 0) {
                        testPos.x = x;
                        testPos.y = y;
                        testPos.z = z;
                        testPos.pad = ped->m_matrix.pos.pad;
                        if (fallback || CWorld_TestSphereAgainstWorld(1.2f, &testPos, 0, 0, 1, 0, 0, 0, 0) == 0) {
                            *outX = x;
                            *outY = y;
                            *outZ = z;
                            return;
                        }
                    }
                }
            }
        }
    }
    *outX = ped->m_matrix.pos.x;
    *outY = ped->m_matrix.pos.y;
    *outZ = ped->m_matrix.pos.z + 0.4f;
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001e1af0);
#endif

#ifdef NON_MATCHING
s32 CPickups_TestForPickupsInBubble(f32 range, const CVectorPad* pos) {
    for (s32 i = 0; i < 336; i++) {
        const CVectorPad& pickupPos = CPickups_aPickUps[i].m_vecPos;
        f32 dx = pickupPos.x - pos->x;
        f32 dy = pickupPos.y - pos->y;
        f32 dz = pickupPos.z - pos->z;
        if (VecMag(dx, dy, dz) < range) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001e1f08);
#endif

#ifdef NON_MATCHING
s32 CPickups_GivePlayerGoodiesWithPickUpMI(u16 model, s32 playerId) {
    u32 playerIndex = (playerId < 1) ? PlayerInFocus : (u32)playerId;
    CPlayerPed* player = gPlayers[playerIndex].m_pPed;

    if (model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupAdrenaline) {
        player->m_nPlayerFlagsCC8 |= 0x80000000000ULL;
        player->m_fBreath = player->m_fMaxBreath;
        player->m_nAdrenalineTime = m_snTimeInMilliseconds + 20000;
        PlayFrontEndSound(DMAudio, 0x52, 0);
        return 1;
    }
    if (model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupBodyArmour) {
        player->m_fArmour = static_cast<f32>(gPlayers[playerId].m_nMaxArmour);
        PlayFrontEndSound(DMAudio, 0x53, 0);
        return 1;
    }
    if (model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupInfo) {
        PlayFrontEndSound(DMAudio, 0x54, 0);
        return 1;
    }
    if (model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupHealth) {
        player->m_fHealth = static_cast<f32>(gPlayers[playerId].m_nMaxHealth);
        PlayFrontEndSound(DMAudio, 0x4F, 0);
        return 1;
    }
    if (model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupBonus) {
        PlayFrontEndSound(DMAudio, 0x54, 0);
        return 1;
    }
    if (model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupBribe) {
        s32 wantedLevel = FindPlayerPed()->m_nWantedLevel - 1;
        if (wantedLevel < 0) {
            wantedLevel = 0;
        }
        player->SetWantedLevel(wantedLevel);
        PlayFrontEndSound(DMAudio, 0x54, 0);
        return 1;
    }
    if (model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupKillFrenzy ||
        model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupKillFrenzy2) {
        PlayFrontEndSound(DMAudio, 0x54, 0);
        D_004CD314 = (model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupKillFrenzy) ? 1 : 0;
        return 1;
    }
    if (model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupSpecial1) {
        struct SpecialPickupValue {
            u8 m_pad00[8];           // 0x00..0x07
            u16 m_nModelIndex;       // 0x08..0x09
        };
        struct SpecialPickupMapNode {
            u32 m_nColor;                    // 0x00
            SpecialPickupMapNode* m_pParent; // 0x04
            SpecialPickupMapNode* m_pLeft;   // 0x08
            SpecialPickupMapNode* m_pRight;  // 0x0C
            u32 m_nKey;                      // 0x10
            SpecialPickupValue* m_pValue;    // 0x14
        };
        struct SpecialPickupMap {
            u8* m_pEntity;                   // 0x00
            u32 m_pad04;                     // 0x04
            SpecialPickupMapNode* m_pHeader; // 0x08
        };
        struct SpecialPickupMessage {
            u16 m_nType;             // 0x00
            u8 m_nFlags;             // 0x02
            u8 m_pad03;              // 0x03
            u32 m_nEntityId;         // 0x04
            u32 m_nModelIndex;       // 0x08
            u8 m_pad0C[0x14];        // 0x0C..0x1F
            u32 m_nVehicle;          // 0x20
            u8 m_pad24[0x0C];        // 0x24..0x2F
        };
        struct SpecialPickupMessageExtra {
            u8 m_pad00[2];           // 0x00..0x01
            u16 m_nValue;            // 0x02..0x03
            u8 m_pad04[0x0C];        // 0x04..0x0F
        };

        if (FindPlayerPed()->m_pMyVehicle == NULL) {
            return 1;
        }
        if (player->IsInVehicle() == 0) {
            return 1;
        }
        if (gTextObject == NULL) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        CMessages_AddBigMessage(Text_Get(gTextObject, D_004A9DF8), 1000, 1);

        SpecialPickupMessage message;
        message.m_nType = 0xC;
        message.m_nFlags = D_006EE250;
        CPowerUpGlobal* powerUpGlobal = reinterpret_cast<CPowerUpGlobal*>(gNetworkSession);
        message.m_nEntityId = powerUpGlobal->m_nEntityId;

        u32 key = reinterpret_cast<u32>(FindPlayerPed()->m_pMyVehicle);
        message.m_nVehicle = key;

        SpecialPickupMap* map = reinterpret_cast<SpecialPickupMap*>(&gNetworkSession);
        SpecialPickupMapNode* header = map->m_pHeader;
        SpecialPickupMapNode* node = header->m_pParent;
        SpecialPickupMapNode* best = header;
        while (node != NULL) {
            if (node->m_nKey < key) {
                node = node->m_pRight;
            } else {
                best = node;
                node = node->m_pLeft;
            }
        }
        if (best == header || key < best->m_nKey) {
            best = header;
        }
        SpecialPickupValue* value = (best == header) ? NULL : best->m_pValue;
        message.m_nModelIndex = value->m_nModelIndex;

        SpecialPickupMessageExtra extra;
        extra.m_nValue = 0;
        MultiplayerNoOp_003289c8(&message, message.m_nEntityId, &extra, 1);
        return 1;
    }
    if (model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupSpecial2) {
        if (player->IsInVehicle() == 0) {
            return 1;
        }
        if (gTextObject == NULL) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        CMessages_AddBigMessage(Text_Get(gTextObject, D_004A9E00), 1000, 1);
        PlayerPed_Stub002394c0(FindPlayerPed(), 30000);
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001e1fa8);
#endif

#ifdef NON_MATCHING
void CPickups_PassTime(u32 time) {
    CPickup* pickup = CPickups_aPickUps;
    const s32 skipType = 12;
    for (s32 i = 335; i >= 0; i--, pickup++) {
        if (pickup->m_eType != 0 && pickup->m_eType != skipType) {
            if (time < pickup->m_nTimer) {
                pickup->m_nTimer -= time;
            } else {
                pickup->m_nTimer = 0;
            }
        }
    }
}
#else
extern "C" void FUN_001e2348(u32 time) {
    CPickup* p = CPickups_aPickUps;
    s32 skipType = 12;
    for (s32 i = 335; i >= 0; i--, p++) {
        if (p->m_eType != 0 && p->m_eType != skipType) {
            if (time < p->m_nTimer) {
                p->m_nTimer -= time;
            } else {
                p->m_nTimer = 0;
            }
        }
    }
}
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
void CPickup_GiveUsAPickUpObject(CPickup* pickup, CEntity** outObj, CEntity** outExtraObj, s32 handle, s32 extraHandle) {
    s32 extraModel = -1;
    *outExtraObj = NULL;
    *outObj = NULL;

    CBaseModelInfo* modelInfo = CModelInfo::GetModelInfo(pickup->m_eModelIndex);
    if (modelInfo->m_type == MITYPE_WEAPON) {
        s32 weaponType = CSimpleModelInfo_GetRelatedModel(modelInfo);
        CWeaponInfo* weaponInfo = GetWeaponInfoForType(weaponType);
        extraModel = weaponInfo->m_nModelId;
        if (extraModel == pickup->m_eModelIndex) {
            extraModel = weaponInfo->m_nModelId2;
        }
    }

    if (handle < 0) {
        *outObj = static_cast<CObject*>(CObject_Construct(CObject_Alloc(0x1F0), pickup->m_eModelIndex, 0));
        if (extraModel != -1) {
            *outExtraObj = static_cast<CObject*>(CObject_Construct(CObject_Alloc(0x1F0), (u16)extraModel, 0));
        }
    } else {
        FUN_00288320(handle);
        if (extraHandle >= 0) {
            FUN_00288320(extraHandle);
        }
        if (*outObj == NULL) {
            *outObj = static_cast<CObject*>(CObject_Construct(FUN_001313a8(0x1F0, handle << 8), pickup->m_eModelIndex, 0));
        }
        if (extraHandle >= 0 && extraModel != -1 && *outExtraObj == NULL) {
            *outExtraObj = static_cast<CObject*>(CObject_Construct(FUN_001313a8(0x1F0, extraHandle << 8), (u16)extraModel, 0));
        }
    }

    if (*outObj == NULL) {
        return;
    }

    CObject* object = static_cast<CObject*>(*outObj);
    object->ObjectCreatedBy = MISSION_OBJECT;
    object->SetPosn(pickup->m_vecPos.x, pickup->m_vecPos.y, pickup->m_vecPos.z);
    f32 px = object->m_matrix.pos.x;
    f32 py = object->m_matrix.pos.y;
    f32 pz = object->m_matrix.pos.z;
    f32 sx = GameCos(0.0f);
    f32 cx = GameSin(0.0f);
    f32 sy = GameCos(0.0f);
    f32 cy = GameSin(0.0f);
    f32 sz = GameCos(-1.5707964f);
    f32 cz = GameSin(-1.5707964f);
    object->m_matrix.right.x = cz * sy - sz * cx * cy;
    object->m_matrix.right.y = sz * sy + cz * cx * cy;
    object->m_matrix.right.z = -sx * cy;
    object->m_matrix.up.x = -sz * sx;
    object->m_matrix.up.y = cz * sx;
    object->m_matrix.up.z = cx;
    object->m_matrix.at.x = cz * cy + sz * cx * sy;
    object->m_matrix.at.y = sz * cy - cz * cx * sy;
    object->m_matrix.at.z = sx * sy;
    object->m_matrix.pos.x = px;
    object->m_matrix.pos.y = py;
    object->m_matrix.pos.z = pz;
    object->UpdateRW();
    object->UpdateRwFrame();
    object->m_bAffectedByGravity = false;
    object->m_bExplosionProof = true;
    object->m_bFlag9 = false;
    object->m_bIsPickup = true;
    object->m_bAmmoCollected = pickup->m_bWasAmmoCollected;
    object->m_bFlag46 = true;

    if (*outExtraObj != NULL) {
        CObject* extraObject = static_cast<CObject*>(*outExtraObj);
        extraObject->ObjectCreatedBy = MISSION_OBJECT;
        extraObject->SetPosn(pickup->m_vecPos.x, pickup->m_vecPos.y, pickup->m_vecPos.z);
        f32 epx = extraObject->m_matrix.pos.x;
        f32 epy = extraObject->m_matrix.pos.y;
        f32 epz = extraObject->m_matrix.pos.z;
        f32 esx = GameCos(0.0f);
        f32 ecx = GameSin(0.0f);
        f32 esy = GameCos(0.0f);
        f32 ecy = GameSin(0.0f);
        f32 esz = GameCos(-1.5707964f);
        f32 ecz = GameSin(-1.5707964f);
        extraObject->m_matrix.right.x = ecz * esy - esz * ecx * ecy;
        extraObject->m_matrix.right.y = esz * esy + ecz * ecx * ecy;
        extraObject->m_matrix.right.z = -esx * ecy;
        extraObject->m_matrix.up.x = -esz * esx;
        extraObject->m_matrix.up.y = ecz * esx;
        extraObject->m_matrix.up.z = ecx;
        extraObject->m_matrix.at.x = ecz * ecy + esz * ecx * esy;
        extraObject->m_matrix.at.y = esz * ecy - ecz * ecx * esy;
        extraObject->m_matrix.at.z = esx * esy;
        extraObject->m_matrix.pos.x = epx;
        extraObject->m_matrix.pos.y = epy;
        extraObject->m_matrix.pos.z = epz;
        extraObject->UpdateRW();
        extraObject->UpdateRwFrame();
        extraObject->m_bAffectedByGravity = false;
        extraObject->m_bExplosionProof = true;
        extraObject->m_bFlag9 = false;
        extraObject->m_bIsPickup = true;
        extraObject->m_bAmmoCollected = true;
        extraObject->m_bFlag46 = true;
        extraObject->m_nBonusValue = 0;
        extraObject->m_bPickupObjWithMessage = false;
        extraObject->m_bOutOfStock = false;
    }

    if (pickup->m_eModelIndex == ((CPickupModelIndices*)gpModelIndices)->m_nPickupBonus ||
        pickup->m_eModelIndex == ((CPickupModelIndices*)gpModelIndices)->m_nPickupClothes) {
        object->m_nBonusValue = pickup->m_nQuantity;
    } else {
        object->m_nBonusValue = 0;
    }

    switch (pickup->m_eType) {
        case 1:
            object->m_bPickupObjWithMessage = true;
            object->m_bOutOfStock = false;
            if (pickup->m_eModelIndex == ((CPickupModelIndices*)gpModelIndices)->m_nPickupHealth ||
                pickup->m_eModelIndex == ((CPickupModelIndices*)gpModelIndices)->m_nPickupAdrenaline) {
                object->m_nCostValue = 0;
            } else {
                s32 weaponType = CPickups_WeaponForModel(pickup->m_eModelIndex);
                object->m_nCostValue = D_00486930[weaponType];
            }
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            object->m_bPickupObjWithMessage = false;
            object->m_bOutOfStock = false;
            break;
        case 7:
            object->m_bPickupObjWithMessage = false;
            object->m_bOutOfStock = true;
            object->m_bFlag21 = true;
            break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001e2398);
#endif

#ifdef NON_MATCHING
void CPickups_AddToCollectedPickupsArray(u32 slot) __asm__("FUN_001e2c30");
void CPickups_AddToCollectedPickupsArray(u32 slot) {
    D_0072D3F8[D_004CD306] = slot | ((u32)CPickups_aPickUps[slot].m_nIndex << 16);
    D_004CD306++;
    if (D_004CD306 >= 20) {
        D_004CD306 = 0;
    }
}
#else
void FUN_001e2c30(u32 slot) {
    D_0072D3F8[D_004CD306] = slot | ((u32)CPickups_aPickUps[slot].m_nIndex << 16);
    D_004CD306++;
    if (D_004CD306 >= 20) {
        D_004CD306 = 0;
    }
}
#endif

#ifdef NON_MATCHING
u32 CPickups_GetNewUniquePickupIndex(u32 slot) __asm__("FUN_001e2c90");
u32 CPickups_GetNewUniquePickupIndex(u32 slot) {
    if (CPickups_aPickUps[slot].m_nIndex < 0xFFFE) {
        CPickups_aPickUps[slot].m_nIndex++;
    } else {
        CPickups_aPickUps[slot].m_nIndex = 1;
    }
    return slot | ((u32)CPickups_aPickUps[slot].m_nIndex << 16);
}
#else
u32 FUN_001e2c90(u32 slot) {
    if (CPickups_aPickUps[slot].m_nIndex < 0xFFFE) {
        CPickups_aPickUps[slot].m_nIndex++;
    } else {
        CPickups_aPickUps[slot].m_nIndex = 1;
    }
    return slot | ((u32)CPickups_aPickUps[slot].m_nIndex << 16);
}
#endif

#ifdef NON_MATCHING
s32 CPickups_GetActualPickupIndex(s32 index) {
    if (index != -1) {
        s32 slot = index & 0xFFFF;
        return (((u32)index >> 16) == CPickups_aPickUps[slot].m_nIndex) ? slot : -1;
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001e2ce0);
#endif

#ifdef NON_MATCHING
void CPickups_RemoveSameSlotWeaponPickups(s32 weaponType) __asm__("FUN_001e2d20");
void CPickups_RemoveSameSlotWeaponPickups(s32 weaponType) {
    s32 slot = GetWeaponInfoForType(weaponType)->m_nWeaponSlot;
    if ((u32)(slot - 4) < 3) {
        CPickup* pickup = CPickups_aPickUps;
        for (s32 i = 335; i >= 0; i--, pickup++) {
            if ((u8)(pickup->m_eType - 3) < 3 && pickup->m_pObject != NULL) {
                s32 pickupWeaponType = CPickups_WeaponForModel(pickup->m_pObject->m_nModelIndex);
                if (slot == GetWeaponInfoForType(pickupWeaponType)->m_nWeaponSlot && pickup->m_nQuantity == 0) {
                    CWorld_Remove(pickup->m_pObject, 1);
                    if (pickup->m_pObject != NULL) {
                        pickup->m_pObject->DestroyEntity(3);
                    }
                    pickup->m_bRemoved = 1;
                    pickup->m_pObject = NULL;
                    pickup->m_eType = 0;
                }
            }
        }
    }
}
#else
void FUN_001e2d20(s32 weaponType) {
    s32 slot = *(s32*)((u8*)GetWeaponInfoForType(weaponType) + 0x68);
    if ((u32)(slot - 4) < 3) {
        s32 one = 1;
        CPickup* p = CPickups_aPickUps;
        for (s32 i = 335; i >= 0; i--, p++) {
            if ((u8)(p->m_eType - 3) < 3 && p->m_pObject != NULL) {
                s32 w = CPickups_WeaponForModel(p->m_pObject->m_nModelIndex);
                if (slot == *(s32*)((u8*)GetWeaponInfoForType(w) + 0x68) && p->m_nQuantity == 0) {
                    CWorld_Remove(p->m_pObject, 1);
                    if (p->m_pObject != NULL) {
                        CEntity* ent = p->m_pObject;
                        (*(void (**)(CEntity*, s32))(*(u32*)((u8*)ent + 0x5C) + 0x10))(ent, 3);
                    }
                    p->m_bRemoved = one;
                    p->m_pObject = NULL;
                    p->m_eType = 0;
                }
            }
        }
    }
}
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
s32 CPickups_CanBeCollectedInVehicle(u32 model) {
    if (model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupBribe) {
        return 1;
    }
    if (model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupCamera) {
        return 1;
    }
    if (model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupSpecial1 ||
        model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupSpecial2 ||
        model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupPowerUp1 ||
        model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupPowerUp2 ||
        model == ((CPickupModelIndices*)gpModelIndices)->m_nPickupPowerUp3) {
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pickups", FUN_001e2e08);
#endif

#ifdef NON_MATCHING
void CPickups_RemoveAllPickups(s32 bRemoveAll, s32 filter) __asm__("FUN_001e2e78");
void CPickups_RemoveAllPickups(s32 bRemoveAll, s32 filter) {
    if (filter == 0xFFFF && bRemoveAll != 0) {
        for (s32 i = 335; i >= 0; i--) {
        }
    }
}
#else
void FUN_001e2e78(s32 a, s32 b) {
    if (b == 0xFFFF && a != 0) {
        for (s32 i = 335; i != -1; i--) {
        }
    }
}
#endif

#ifdef NON_MATCHING
void CPickups_ClearAll(void) __asm__("FUN_001e2eb8");
void CPickups_ClearAll(void) {
    CPickups_RemoveAllPickups(1, 0xFFFF);
}
#else
void FUN_001e2eb8(void) {
    FUN_001e2e78(1, 0xFFFF);
}
#endif
