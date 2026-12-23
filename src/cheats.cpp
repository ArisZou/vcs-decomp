#include "common.h"
#include "CPool.h"
#include "CPed.h"
#include "CPlayerInfo.h"
#include "CCutsceneMgr.h"
#include "CInstanceList.h"
#include "cAudioManager.h"
#include "CPad.h"
#include "CRect.h"
#include "CRGBA.h"
#include "CWeapon.h"
#include "CAutomobile.h"
#include "CQuaternion.h"
#include "CTheZones.h"
#include "CPathFind.h"

extern "C" {
    extern u64 ZoneSfx[] __asm__("D_00514510");
    extern s32 gCheats_00514750[] __asm__("D_00514750");
    extern s32 gSfxSampleCount __asm__("D_00481910");
    extern s32 gCheats_00514500 __asm__("D_00514500");
    extern s32 gCheats_00514504 __asm__("D_00514504");
    extern s32 gCheats_00514508 __asm__("D_00514508");
    extern u8 gCheats_00487A40 __asm__("D_00487A40");
    extern u8 gCheats_00487A41 __asm__("D_00487A41");
    extern u8 gCheats_00487A42 __asm__("D_00487A42");
    extern u8 gCheats_00487A43 __asm__("D_00487A43");
    extern u32 gCheats_00489EB4 __asm__("D_00489EB4");
    extern u32 gCheats_004901A0 __asm__("D_004901A0");
    extern s32 gCheats_00487A4C __asm__("D_00487A4C");
    extern s32 gCheats_00487A50 __asm__("D_00487A50");

    extern void* TheHud __asm__("D_0048F374");
    extern void* gTextObject __asm__("D_0048A2A0");
    extern const char gCheats_004B0A48[] __asm__("D_004B0A48");
    extern const char gCheats_004B0A50[] __asm__("D_004B0A50");
    extern const char gCheats_004B0A58[] __asm__("D_004B0A58");
    extern const char gCheats_004B0A68[] __asm__("D_004B0A68");
    extern const char gCheats_004B0A70[] __asm__("D_004B0A70");
    extern const char gCheats_004B0A78[] __asm__("D_004B0A78");
    extern const char gCheats_004B0A80[] __asm__("D_004B0A80");
    extern s32 bHasPlayerCheated __asm__("D_00487A54");
    extern s32 CStats_CheatedCount __asm__("D_004CD43C");
    extern u8 gCheats_00487A70 __asm__("D_00487A70");
    extern CPedType** CPedType_ms_apPedType __asm__("D_0048A038");
    extern u32 gCheats_00488000 __asm__("D_00488000");
    extern f32 ms_fTimeScale __asm__("D_004CD168");
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
    extern u8 gCheats_004E4A84 __asm__("D_004E4A84");
    extern u8 gCheats_004E4A85 __asm__("D_004E4A85");
    extern u32 gbFastTime __asm__("D_0048A618");
    extern u32 bGripCheat __asm__("D_0048A15C");
    extern u32 gCheats_00488320 __asm__("D_00488320");
    extern u32 gCheats_00488324 __asm__("D_00488324");
    extern u32 gCheats_00488328 __asm__("D_00488328");
    extern u32 gCheats_0048832C __asm__("D_0048832C");
    extern s32 gCheats_004883C0 __asm__("D_004883C0");
    extern s32 gCheats_0048A9B4 __asm__("D_0048A9B4");
    extern s32 gCheats_00489E78 __asm__("D_00489E78");
    extern s32 gCheats_00489E7C __asm__("D_00489E7C");
    extern s32 gCheats_00486D94 __asm__("D_00486D94");
    extern u8 gCheats_004E4758 __asm__("D_004E4758");
    extern u8* TheZones __asm__("D_00488C60");

    u16 CheatsFn_00368678(u8*, u8*) __asm__("FUN_00368678");
    void CheatsFn_0027ff60(u8*) __asm__("FUN_0027ff60");

    void CheatsFn_004277b8(void) __asm__("FUN_004277b8");
    void CheatsFn_00427820(void) __asm__("FUN_00427820");
    void CheatsFn_00428470(void) __asm__("FUN_00428470");
    u8* GetPad(s32) __asm__("FUN_002852a8");
    void CheatsFn_00281d90(s32) __asm__("FUN_00281d90");
    void StrCpy(char*, const char*) __asm__("FUN_0045d568");
    void CHud_Alloc(void) __asm__("FUN_00470cf8");
    void* AllocMemory(s32) __asm__("FUN_002bd148");
    void* CText_Construct(void*) __asm__("FUN_003fb340");
    void* Text_Get(void*, const char*) __asm__("FUN_003fb1a8");
    void CHud_SetHelpMessage(void*, void*, s32, s32, s32) __asm__("FUN_0031c180");
    u8* FindPlayerPed(void) __asm__("FUN_0024a430");
    void* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
    void CDamageManager_SetWheelStatus(void*, s32, u8) __asm__("FUN_003f4790");
    void CheatsFn_003f4828(void*, u32) __asm__("FUN_003f4828");
    void* CheatsFn_002f1d38(void*, void*, u16*) __asm__("FUN_002f1d38");
    void CheatsFn_00405180(void*, void*, f32*, f32*) __asm__("FUN_00405180");
    void CheatsFn_00473238(f32, f32, f32, f32, void*) __asm__("FUN_00473238");
    void CheatsFn_0023a300(u8*, s32) __asm__("FUN_0023a300");
    void CheatsFn_003e4238(s32) __asm__("FUN_003e4238");
    void CPed_InflictDamage(f32, u8*, s32, s32, s32, s32, s32) __asm__("FUN_001d7940");
    u16 CheatsFn_00478d78(u16, u16) __asm__("FUN_00478d78");
    s32 CDarkel_FrenzyOnGoing(void) __asm__("FUN_002a9e08");
    void SetModelIsDeletable(s32) __asm__("FUN_003cbeb8");
    void* CVehicle_GetPassenger(void*, s32) __asm__("FUN_003f3968");
    void SetPedObjective(void*, s32, void*) __asm__("FUN_003bb670");
    void* CWorld_TestSphereAgainstWorld(f32, const CVectorPad*, void*, s32, s32, s32, s32, s32, s32) __asm__("FUN_00197908");
    void UpdatePedFearFlags(void) __asm__("FUN_00281358");
    extern void* gpMenuPrefs __asm__("D_0048F3D0");
    extern void* gRadar __asm__("D_0048F548");
    void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
    s32 MenuPrefs_GetWidescreen(void*) __asm__("FUN_002af658");
    void CRect_Init(CRect*, f32, f32, f32, f32) __asm__("FUN_002bf1d8");
    void SetRGBA(CRGBA*, u8, u8, u8, u8) __asm__("FUN_003287d8");
    void CSprite2d_DrawRect(CRect*, CRGBA*, s32) __asm__("FUN_003e0b10");
    s32 CSimpleAllocator_GetFreeSpace(void*) __asm__("FUN_002bc1a8");
    void FindPlayerCoors(CVectorPad*) __asm__("FUN_0024a150");
    void CheatsFn_001984a8(f32, CVectorPad*, s32) __asm__("FUN_001984a8");
    void CheatsFn_0010d4a0(void) __asm__("FUN_0010d4a0");
    void CRadar_Alloc(void) __asm__("FUN_00471a48");
    void CheatsFn_00117110(void*) __asm__("FUN_00117110");
    void CheatsFn_001dd560(f32, void*, s32) __asm__("FUN_001dd560");
    void CPed_ClearWeapons(void*) __asm__("FUN_00200440");
    void CheatsFn_00478e90(CVector*, const void*) __asm__("FUN_00478e90");

    extern u8 gCheats_00490660[] __asm__("D_00490660");
    extern u8 gCheats_00490670[] __asm__("D_00490670");
    extern u8 gCheats_0048F098[] __asm__("D_0048F098");
    extern CCutsceneMgr* gGameState __asm__("D_0048F820");

    extern u8 SampleManager[] __asm__("D_004CDA08");
    u32 CheatsFn_0010df48(void*, s32) __asm__("FUN_0010df48");
    u8 CheatsFn_0010e1c8(void*, u32) __asm__("FUN_0010e1c8");
    void CheatsFn_0010e258(void*, s32) __asm__("FUN_0010e258");
    void CheatsFn_00477660(void) __asm__("FUN_00477660");
    s32 CheatsFn_0022c180(u32) __asm__("FUN_0022c180");
    void CheatsFn_001cefb0(void*) __asm__("FUN_001cefb0");
    void CheatsFn_001cefd0(void*, s32) __asm__("FUN_001cefd0");
    void FreeMemory(void*) __asm__("FUN_002bd1a8");
    void CheatsFn_00281100(CInstanceNode*, void*) __asm__("FUN_00281100");
    void CheatsFn_00281180(CInstanceNode*, void*) __asm__("FUN_00281180");
    void CheatsFn_00281208(CInstanceNode*) __asm__("FUN_00281208");
    void CStreaming_RegisterPointer(void*, s32, s32) __asm__("FUN_002e5e88");
    void CStreaming_UnregisterPointer(void*, s32) __asm__("FUN_002e5f50");
    void CheatsFn_002e6218(void*) __asm__("FUN_002e6218");
    extern u32 gStreamingHeap[] __asm__("D_0051F420");

    void* CheatsFn_00281300(CInstanceNode*) __asm__("FUN_00281300");

    void ClearPoliceRadioZones(void) __asm__("FUN_0027f1b0");
    extern const char gCheats_004B0920[] __asm__("D_004B0920");
    CWeaponInfo* GetWeaponInfoForType(s32) __asm__("FUN_00407120");
    u64 CStreaming_GetModelFlags(s32) __asm__("FUN_003cbdc8");
    void CStreaming_RequestModel(s32, s32, const char*) __asm__("FUN_003cb900");
    void CStreaming_LoadAllRequestedModels(s32) __asm__("FUN_003cba50");
    s32 CStreaming_HasModelLoaded(s32) __asm__("FUN_003cba78");
    void CheatsFn_003cbee0(s32) __asm__("FUN_003cbee0");
    s32 FindNodeClosestToCoors(f32 distLimit, CPathFind* paths, CVectorPad* pos, u8 type, s32 ignoreDisabled, s32 ignoreBetweenLevels, s32 ignoreSelected, s32 bWaterPath, s32 extra) __asm__("FUN_00268880");
    void* CVehicle_NewFromPool(s32) __asm__("FUN_003e68e0");
    void* CAutomobile_Construct(void*, s32, s32, s32) __asm__("FUN_001337f0");
    void CWorld_Add(void*) __asm__("FUN_0018f8f8");
    void CPed_GiveWeapon(void*, s32, s32, s32) __asm__("FUN_001ffe90");
    f32 CheatsFn_00471e20(u16) __asm__("FUN_00471e20");
    s32 CheatsFn_002809a8(CInstanceNode*) __asm__("FUN_002809a8");
    void CheatsFn_00280b08(CInstanceNode*) __asm__("FUN_00280b08");
    void CheatsFn_00404e10(f32, f32, f32, CQuaternion*, const CQuaternion*, const CQuaternion*) __asm__("FUN_00404e10");
    void CheatsFn_00404f80(CQuaternion*, f32) __asm__("FUN_00404f80");
    CQuaternion* CheatsFn_00404fb8(CQuaternion*, const CQuaternion*) __asm__("FUN_00404fb8");
    void CheatsFn_0027f1e8(u8*) __asm__("FUN_0027f1e8");
    u8 GetPoliceRadioFlag(void) __asm__("FUN_0027f320");
    void CheatsFn_0027ff60(u8*) __asm__("FUN_0027ff60");
    void ResetPoliceRadioTimers(s32, s32) __asm__("FUN_0027ffb8");
    void ResetAllPoliceRadioTimers(void) __asm__("FUN_0027fff8");
    void CutsceneInvoke4277B8(void) __asm__("FUN_002801b8");
    void CutsceneInvoke427820(void) __asm__("FUN_002801d8");
    void CutsceneUpdateState428470(u8*) __asm__("FUN_00280450");
#ifdef NON_MATCHING
    s32 IsSkipCutsceneJustPressed(void) __asm__("FUN_00280478");
    void SpawnVehicleCheat_F6(void) __asm__("FUN_00282150");
    void SpawnVehicleCheat_F1(void) __asm__("FUN_00282170");
#else
    s32 IsSkipCutsceneJustPressed(void) __asm__("FUN_00280478");
    void SpawnVehicleCheat_F6(void) __asm__("FUN_00282150");
    void SpawnVehicleCheat_F1(void) __asm__("FUN_00282170");
#endif
    void BlowUpCarsCheat(void) __asm__("FUN_00282190");
    void MayhemCheat(void) __asm__("FUN_002822b8");
    void EverybodyAttacksPlayerCheat(void) __asm__("FUN_002823d0");
    void CheatsFn_002824b0(void) __asm__("FUN_002824b0");
    void CheatsFn_00282560(void) __asm__("FUN_00282560");
    void CheatsFn_00282628(void) __asm__("FUN_00282628");
    void MoneyCheat(void) __asm__("FUN_002826f8");
    void ArmourCheat(void) __asm__("FUN_002827c8");
    void WantedLevelUpCheat(void) __asm__("FUN_00282888");
    void CheatsFn_00282958(void) __asm__("FUN_00282958");
    void CheatsFn_00282a10(void) __asm__("FUN_00282a10");
    void CheatsFn_00282ab8(void) __asm__("FUN_00282ab8");
    void CheatsFn_00282b60(void) __asm__("FUN_00282b60");
    void CheatsFn_00282c08(void) __asm__("FUN_00282c08");
    void CheatsFn_00282cb0(void) __asm__("FUN_00282cb0");
    void CheatsFn_00282d58(void) __asm__("FUN_00282d58");
    void CheatsFn_00282e08(void) __asm__("FUN_00282e08");
    void CheatsFn_00282eb8(void) __asm__("FUN_00282eb8");
    void CheatsFn_00282f68(void) __asm__("FUN_00282f68");
    void CheatsFn_00283018(void) __asm__("FUN_00283018");
    void CheatsFn_002830c8(void) __asm__("FUN_002830c8");
    void CheatsFn_00283178(void) __asm__("FUN_00283178");
    void CheatsFn_00283248(void) __asm__("FUN_00283248");
    void CheatsFn_002832f0(void) __asm__("FUN_002832f0");
    void BlackCarsCheat(void) __asm__("FUN_00283398");
    void CheatsFn_00283608(void) __asm__("FUN_00283608");
}

INCLUDE_ASM("asm/nonmatchings/cheats", func_0027F150);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void ClearPoliceRadioZones(void) __asm__("FUN_0027f1b0");
void ClearPoliceRadioZones(void) {
    for (u16 i = 0; i < 0x24; i++) {
        ZoneSfx[(u32)i * 2] = 0;
    }
}
#else
extern "C" {
    void ClearPoliceRadioZones(void) __asm__("FUN_0027f1b0");
    void CheatsFn_0027f1e8(u8* p) __asm__("FUN_0027f1e8");
    u8 GetPoliceRadioFlag(void) __asm__("FUN_0027f320");
    void CheatsFn_0027ff60(u8* p) __asm__("FUN_0027ff60");
    void ResetPoliceRadioTimers(s32 param_1, s32 param_2) __asm__("FUN_0027ffb8");
    void ResetAllPoliceRadioTimers(void) __asm__("FUN_0027fff8");
    void CutsceneInvoke4277B8(void) __asm__("FUN_002801b8");
    void CutsceneInvoke427820(void) __asm__("FUN_002801d8");
    void CutsceneUpdateState428470(u8* p) __asm__("FUN_00280450");
    s32 IsSkipCutsceneJustPressed(void) __asm__("FUN_00280478");
    void SpawnVehicleCheat_F6(void) __asm__("FUN_00282150");
    void SpawnVehicleCheat_F1(void) __asm__("FUN_00282170");
}

void ClearPoliceRadioZones(void) {
    u16 i = 0;
    do {
        ZoneSfx[(u32)i * 2] = 0;
        i++;
    } while (i < 0x24);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void cAudioManager::InitialisePoliceRadio() {
    m_sPoliceRadioQueue.m_nSamplesInQueue = 0;
    m_sPoliceRadioQueue.m_nAddOffset = 0;
    m_sPoliceRadioQueue.m_nRemoveOffset = 0;
    for (u8 i = 0; i < 10; i++) {
        m_aCrimes[i].type = 0;
    }
    gCheats_00487A40 = 0;
    for (u8 i = 0; i < 0x14; i++) {
        gCheats_00514750[i] = m_FrameCounter;
    }
}
#else
void CheatsFn_0027f1e8(u8* p) {
    u8* q = p + 0x6e0c;
    q[0xf0] = 0;
    q[0xf1] = 0;
    q[0xf2] = 0;
    u8 i = 0;
    do {
        *(s32*)(p + i * 0x30 + 0x6f00) = 0;
        i++;
    } while (i < 10);
    gCheats_00487A40 = 0;
    i = 0;
    do {
        gCheats_00514750[i] = *(s32*)(p + 0x7908);
        i++;
    } while (i < 0x14);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void cAudioManager::ResetPoliceRadio() {
    if (m_bIsInitialised != 0) {
        if (m_bIsSurround == 0) {
            if (CheatsFn_0010e1c8(SampleManager, 0x25) != 0) {
                CheatsFn_0010e258(SampleManager, 0x25);
            }
        } else {
            if (CheatsFn_0010e1c8(SampleManager, 0x12) != 0) {
                CheatsFn_0010e258(SampleManager, 0x12);
            }
        }
        InitialisePoliceRadio();
        gCheats_00514504 = gSfxSampleCount + 0x1752;
        gCheats_00487A42 = 0;
        gCheats_00487A43 = 0;
        gCheats_00514508 = gCheats_00514504;
    }
}

extern "C" void CheatsFn_0027f260(cAudioManager* self) {
    self->ResetPoliceRadio();
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_0027f260);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u8 GetPoliceRadioFlag(void) __asm__("FUN_0027f320");
u8 GetPoliceRadioFlag(void) {
    return gCheats_00487A41;
}
#else
u8 GetPoliceRadioFlag(void) {
    return gCheats_00487A41;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void cAudioManager::DoPoliceRadioCrackle() {
    m_sQueueSample.m_nCounter = 0;
    m_sQueueSample.m_nBankIndex = 0;
    m_sQueueSample.m_nSampleIndex = 0x41;
    m_sQueueSample.m_bIs2D = 1;
    m_sQueueSample.m_nPriority = 10;
    m_sQueueSample.m_nEntityIndex = m_nPoliceChannelEntity;
    m_sQueueSample.m_nFrequency = CheatsFn_0010df48(SampleManager, 0x41);
    m_sQueueSample.m_nLoopCount = 0;
    m_sQueueSample.m_bStatic = 0;
    m_sQueueSample.m_bReflections = 0;
    m_sQueueSample.m_nPan = 0x3f;
    m_sQueueSample.m_nFramesToPlay = 3;
    m_sQueueSample.m_nVolume = (u8)((m_anRandomTable[2] % 0x19) + 0x14);
    AddSampleToRequestedQueue(0);
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_0027f330);
#endif

#ifdef NON_MATCHING
extern CTheZones* TheZones __asm__("D_00488C60");
extern tPoliceRadioZone ZoneSfx[] __asm__("D_00514510");

// Logic-verified against SLUS_215.90
s32 cAudioManager::SetupCrimeReport() {
    if (gCheats_004E4758 == 2) {
        return 1;
    }
    if ((u8)(60 - m_sPoliceRadioQueue.m_nSamplesInQueue) < 10) {
        AgeCrimes();
        return 1;
    }

    s32 crimeIdx = 0;
    for (; crimeIdx < 10; crimeIdx++) {
        if (m_aCrimes[crimeIdx].type != 0) {
            break;
        }
    }
    if (crimeIdx == 10) {
        return 0;
    }

    cAMCrime& crime = m_aCrimes[crimeIdx];
    u16 audioZone = TheZones->FindAudioZone(&crime.position);
    if (audioZone < 0x24) {
        s16 entryIdx = TheZones->AudioZoneArray[audioZone];
        CZone* zone = &TheZones->NavigationZoneArray[entryIdx];
        u32 zoneIndex = 0;
        for (; zoneIndex < 0x24; zoneIndex++) {
            if (zone->name64 == ZoneSfx[zoneIndex].m_nName64) {
                break;
            }
        }
        if (zoneIndex < 0x24) {
            u32 sampleIndex = ZoneSfx[zoneIndex].m_nSampleIndex;
            cPoliceRadioQueue& queue = m_sPoliceRadioQueue;
            queue.Add(0x41);
            queue.Add((m_anRandomTable[0] % 3) + 0x41);
            queue.Add(0x41);

            switch (crime.type) {
            case 0xd:
            case 0x12:
                crime.type = 2;
                break;
            case 0xe:
            case 0x13:
                crime.type = 3;
                break;
            case 0xf:
            case 0x11:
                crime.type = 6;
                break;
            case 0x10:
                crime.type = 0xc;
                break;
            default:
                break;
            }

            queue.Add(crime.type + 0x124);
            queue.Add(0x41);

            f32 minY = zone->miny;
            f32 maxY = zone->maxy;
            f32 rangeY = maxY - minY;
            f32 halfY = minY + rangeY * 0.5f;
            f32 quarterY = rangeY * 0.25f;

            f32 minX = zone->minx;
            f32 maxX = zone->maxx;
            f32 rangeX = maxX - minX;
            f32 halfX = minX + rangeX * 0.5f;
            f32 quarterX = rangeX * 0.25f;

            s32 pushed = 0;
            if (halfY + quarterY < crime.position.y || crime.position.y < halfY - quarterY) {
                queue.Add(0x41);
                pushed = 1;
            }
            if (halfX + quarterX < crime.position.x || crime.position.x < halfX - quarterX || !pushed) {
                queue.Add(0x41);
            }

            queue.Add(sampleIndex);
            queue.Add(0x41);
            queue.Add(gSfxSampleCount + 0x1752);
        }
    }

    crime.type = 0;
    AgeCrimes();
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", func_0027F3D0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void cAudioManager::ReportCrime(s32 type, const CVectorPad& pos) {
    u32 lastCrime = 10;
    if (m_bIsInitialised && gCheats_004E4758 != 2) {
        CPed* playerPed = (CPed*)FindPlayerPed();
        if (playerPed->m_nWantedLevel > 0 && (u32)gCheats_00514750[type] <= m_FrameCounter) {
            for (u8 i = 0; i < 10; i++) {
                if (m_aCrimes[i].type != 0) {
                    if (m_aCrimes[i].type == type) {
                        m_aCrimes[i].position = pos;
                        m_aCrimes[i].timer = 0;
                        return;
                    }
                } else {
                    lastCrime = i;
                }
            }
            if (lastCrime < 10) {
                m_aCrimes[lastCrime].type = type;
                m_aCrimes[lastCrime].position = pos;
                m_aCrimes[lastCrime].timer = 0;
                gCheats_00514750[type] = m_FrameCounter + 500;
            }
        }
    }
}

extern "C" void CheatsFn_0027f990(cAudioManager* audioMgr, s32 type, const CVectorPad* pos) {
    audioMgr->ReportCrime(type, *pos);
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_0027f990);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void cAudioManager::PlaySuspectLastSeen(f32 x, f32 y, f32 z) {
    u8 processed = 0;
    if (!m_bIsInitialised) {
        return;
    }
    if (gCheats_004E4758 == 2) {
        return;
    }
    cPoliceRadioQueue* queue = &m_sPoliceRadioQueue;
    if ((u8)(60 - queue->m_nSamplesInQueue) < 10) {
        return;
    }

    CVectorPad vec;
    vec.x = x;
    vec.y = y;
    vec.z = z;
    u16 audioZone = CheatsFn_00368678(TheZones, (u8*)&vec);
    if (audioZone >= 0x24) {
        return;
    }

    CTheZones* theZones = (CTheZones*)TheZones;
    CZone* zone = &theZones->NavigationZoneArray[theZones->AudioZoneArray[audioZone]];
    u8 i;
    u32 sample = 0;
    for (i = 0; i < 0x24; i++) {
        if (zone->name64 == ZoneSfx[(u32)i * 2]) {
            sample = *(u32*)&ZoneSfx[(u32)i * 2 + 1];
            break;
        }
    }
    if (i >= 0x24) {
        return;
    }

    queue->Add(0x41);
    queue->Add(0x41);
    queue->Add(0x41);
    queue->Add(0x41);

    f32 rangeY = zone->maxy - zone->miny;
    f32 halfY = rangeY * 0.5f + zone->miny;
    f32 quarterY = rangeY * 0.25f;
    f32 rangeX = zone->maxx - zone->minx;
    f32 halfX = rangeX * 0.5f + zone->minx;
    f32 quarterX = rangeX * 0.25f;

    if (vec.y > halfY + quarterY || vec.y < halfY - quarterY) {
        queue->Add(0x41);
        processed = 1;
    }
    if (vec.x > halfX + quarterX || vec.x < halfX - quarterX || !processed) {
        queue->Add(0x41);
    }

    queue->Add(sample);
    queue->Add(0x41);
    queue->Add(gSfxSampleCount + 0x1752);
    gCheats_00487A40 = 1;
}

extern "C" void CheatsFn_0027fae8(f32 x, f32 y, f32 z, cAudioManager* audioMgr) {
    audioMgr->PlaySuspectLastSeen(x, y, z);
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_0027fae8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void cAudioManager::AgeCrimes() {
    for (u8 i = 0; i < 10; i++) {
        cAMCrime& crime = m_aCrimes[i];
        if (crime.type != 0) {
            crime.timer++;
            if (crime.timer > 900) {
                crime.type = 0;
            }
        }
    }
}
#else
void CheatsFn_0027ff60(u8* p) {
    u8 i = 0;
    do {
        u8* q = p + (u32)i * 0x30;
        i++;
        if (*(s32*)(q + 0x6f00) != 0) {
            *(u16*)(q + 0x6f20) += 1;
            if (*(u16*)(q + 0x6f20) > 900) {
                *(s32*)(q + 0x6f00) = 0;
            }
        }
    } while (i < 10);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void ResetPoliceRadioTimers(s32 bReset, s32 mask) __asm__("FUN_0027ffb8");
void ResetPoliceRadioTimers(s32 bReset, s32 mask) {
    if (mask == 0xffff && bReset != 0) {
        s32 nextTime = gSfxSampleCount + 0x1752;
        gCheats_00514500 = nextTime;
        gCheats_00514504 = nextTime;
        gCheats_00514508 = nextTime;
    }
}
#else
void ResetPoliceRadioTimers(s32 param_1, s32 param_2) {
    if (param_2 == 0xffff && param_1 != 0) {
        s32 v = gSfxSampleCount + 0x1752;
        gCheats_00514500 = v;
        gCheats_00514504 = v;
        gCheats_00514508 = v;
    }
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void ResetAllPoliceRadioTimers(void) __asm__("FUN_0027fff8");
void ResetAllPoliceRadioTimers(void) {
    ResetPoliceRadioTimers(1, 0xffff);
}
#else
void ResetAllPoliceRadioTimers(void) {
    ResetPoliceRadioTimers(1, 0xffff);
}
__asm__(".balign 8\n");
#endif

INCLUDE_ASM("asm/nonmatchings/cheats", func_00280018);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CCutsceneMgr::CCutsceneMgr() {
    unk_14 = 0;
    m_bAnimLoaded = 0;
    m_bRunning = 0;
    m_bLoaded = 0;
    unk_24 = 0;
    m_bCutsceneFinished = 0;
    m_nStartStep = 0;
    m_nState = 0;
    m_bForceCull = 1;
    m_vtable = gCheats_00490660;
    CheatsFn_001cefb0(m_animGroup);
    m_numCutsceneObjs = 0;
    m_numSubtitles = 0;
    m_currSubtitle = 0;
    m_numRemovedEntities = 0;
    unk_64 = 0;
    m_numEntities = 0;
    unk_80 = 0;
    m_nOldHour = 0;
    m_bOldWeather = 0;
    m_nSkipFadeTimer = 0;
    m_bSkipping = 0;
    m_bHasStoredWeapons = 0;
    m_bHasCam = 0;
    m_pData = NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00280028);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCutsceneMgr::Destroy(u32 flags) {
    m_vtable = gCheats_00490660;
    CheatsFn_001cefd0(m_animGroup, 2);
    m_vtable = gCheats_00490670;
    gGameState = NULL;
    m_vtable = gCheats_0048F098;
    if ((flags & 1) != 0) {
        FreeMemory(this);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002800c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CCutsceneMgr::Initialise(s32 archiveHandle) {
    m_nArchiveHandle = archiveHandle;
    m_nState = 0;
    m_bRunning = 0;
    m_bAnimLoaded = 0;
    m_bLoaded = 0;
    unk_24 = 0;
    m_bCutsceneFinished = 0;
    unk_14 = 0;
    m_bWeaponsCleared = 0;
}

// Logic-verified against SLUS_215.90
void CCutsceneMgr::LoadAnimationUncompressed(const char* name) {
    StrCpy(m_pData->m_aEffects[unk_80], name);
    s32 index = unk_80 + 1;
    unk_80 = index;
    m_pData->m_aEffects[index][0] = '\0';
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00280138);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00280160);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CutsceneInvoke4277B8(void) __asm__("FUN_002801b8");
void CutsceneInvoke4277B8(void) {
    CheatsFn_004277b8();
}

// Logic-verified against SLUS_215.90
void CutsceneInvoke427820(void) __asm__("FUN_002801d8");
void CutsceneInvoke427820(void) {
    CheatsFn_00427820();
}
#else
void CutsceneInvoke4277B8(void) {
    CheatsFn_004277b8();
}
__asm__(".balign 8\n");

void CutsceneInvoke427820(void) {
    CheatsFn_00427820();
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CCutsceneMgr::StoreAndClearPlayerWeapons(void) {
    if (m_bWeaponsCleared != 0) {
        return;
    }
    CSimpleAllocator_GetFreeSpace(gStreamingHeap);
    CVectorPad pos;
    FindPlayerCoors(&pos);
    CheatsFn_001984a8(4000.0f, &pos, 1);
    CheatsFn_0010d4a0();
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    CheatsFn_00117110(gRadar);
    CPed* playerPed = (CPed*)FindPlayerPed();
    CheatsFn_001dd560(-1000.0f, playerPed, 0);
    m_numRestoreItems = 0;
    for (s32 i = 0; i < 10; i++) {
        s32 weaponType = playerPed->m_Weapons[i].m_eWeaponType;
        if (weaponType != 0) {
            m_pData->m_aRestoreModels[m_numRestoreItems] = weaponType;
            m_pData->m_aRestoreTypes[m_numRestoreItems] = playerPed->m_Weapons[i].m_nAmmoTotal;
            m_numRestoreItems++;
        }
    }
    CPed_ClearWeapons(playerPed);
    m_bWeaponsCleared = 1;
}

extern "C" void CheatsFn_002801f8(CCutsceneMgr* mgr) {
    mgr->StoreAndClearPlayerWeapons();
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002801f8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CCutsceneMgr::RestorePlayerWeapons(void) {
    m_bWeaponsCleared = 0;
    CPed* playerPed = (CPed*)FindPlayerPed();
    for (s32 i = 0; i < m_numRestoreItems; i++) {
        s32 modelId = GetWeaponInfoForType(m_pData->m_aRestoreModels[i])->m_nModelId;
        CStreaming_GetModelFlags(modelId);
        CStreaming_RequestModel(modelId, 1, gCheats_004B0920);
        if (GetWeaponInfoForType(m_pData->m_aRestoreModels[i])->m_nModelId2 != -1) {
            CStreaming_RequestModel(GetWeaponInfoForType(m_pData->m_aRestoreModels[i])->m_nModelId2, 1, gCheats_004B0920);
        }
    }
    CStreaming_LoadAllRequestedModels(0);
    for (s32 i = 0; i < m_numRestoreItems; i++) {
        CPed_GiveWeapon(playerPed, m_pData->m_aRestoreModels[i], m_pData->m_aRestoreTypes[i], 1);
    }
    m_numRestoreItems = 0;
}

extern "C" void CheatsFn_00280308(CCutsceneMgr* mgr) {
    mgr->RestorePlayerWeapons();
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00280308);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CutsceneUpdateState428470(CCutsceneMgr* cutsceneMgr) __asm__("FUN_00280450");
void CutsceneUpdateState428470(CCutsceneMgr* cutsceneMgr) {
    if (cutsceneMgr->m_nState != 0) {
        CheatsFn_00428470();
    }
}
#else
void CutsceneUpdateState428470(u8* p) {
    if (*(s32*)(p + 0x34) != 0) {
        CheatsFn_00428470();
    }
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
s32 IsSkipCutsceneJustPressed(void) {
    CPad* pad = CPad::GetPad(0);
    return pad->NewState.Cross != 0 && pad->OldState.Cross == 0;
}
#else
s32 IsSkipCutsceneJustPressed(void) {
    u8* pad = GetPad(0);
    bool b = false;
    if (*(s16*)(pad + 0x2a) != 0) {
        b = *(s16*)(pad + 0x5a) == 0;
    }
    return b;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
CObject* CCutsceneMgr::GetCutsceneObject(s32 index) {
    return m_pData->m_aEntities[index];
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002804b0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CCutsceneMgr::DrawBorders(void) {
    if (m_nState == 0) {
        return;
    }
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (MenuPrefs_GetWidescreen(gpMenuPrefs) == 0) {
        CRect rect;
        CRGBA col1, col2;
        CRect_Init(&rect, 0.0f, 34.0f, 480.0f, 0.0f);
        SetRGBA(&col1, 0, 0, 0, 0xFF);
        CSprite2d_DrawRect(&rect, &col1, 1);
        CRect_Init(&rect, 0.0f, 272.0f, 480.0f, 238.0f);
        SetRGBA(&col2, 0, 0, 0, 0xFF);
        CSprite2d_DrawRect(&rect, &col2, 1);
    }
}

extern "C" void CheatsFn_002804c8(CCutsceneMgr* mgr) {
    mgr->DrawBorders();
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002804c8);
#endif

INCLUDE_ASM("asm/nonmatchings/cheats", func_002805C8);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CInstanceNode::Init() {
    m_pParent = NULL;
    m_nFrameA = -1;
    m_pObjectDay = NULL;
    m_pObjectNight = NULL;
    m_fRemainingTime = 0.0f;
    m_nFrameB = -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002805d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CInstanceNode::UpdateCompressed(CVector* outTrans, CQuaternion* outRot, f32 weight) {
    s32 looped = 0;
    CAnimBlendSequence* seq = (CAnimBlendSequence*)CheatsFn_00281300(this);
    outTrans->x = 0.0f;
    outTrans->y = 0.0f;
    outTrans->z = 0.0f;
    outRot->x = 0.0f;
    outRot->y = 0.0f;
    outRot->z = 0.0f;
    outRot->w = 0.0f;

    if ((m_pParent->m_nFlags & 1) != 0) {
        m_fRemainingTime -= m_pParent->m_fTimeStep;
        if (m_fRemainingTime <= 0.0f) {
            looped = CheatsFn_002809a8(this);
        }
    }

    f32 blend = m_pParent->m_fBlendAmount;
    if ((m_pParent->m_nFlags & 0x10) == 0) {
        blend *= weight;
    }
    if (blend <= 0.0f) {
        return looped;
    }

    u8* kfB = seq->m_pKeyFrames + m_nFrameB;
    u8* kfA = seq->m_pKeyFrames + m_nFrameA;
    f32 dt = CheatsFn_00471e20(*(u16*)(kfA + 8));
    f32 t = 0.0f;
    if (dt != 0.0f) {
        t = (dt - m_fRemainingTime) / dt;
    }

    if (seq->m_nFlags & 2) {
        u16 diff[3];
        diff[0] = CheatsFn_00478d78(*(u16*)(kfA + 10), *(u16*)(kfB + 10));
        diff[1] = CheatsFn_00478d78(*(u16*)(kfA + 12), *(u16*)(kfB + 12));
        diff[2] = CheatsFn_00478d78(*(u16*)(kfA + 14), *(u16*)(kfB + 14));
        CVector delta;
        CVector posB;
        CheatsFn_00478e90(&delta, diff);
        CheatsFn_00478e90(&posB, kfB + 10);
        outTrans->x = (posB.x + t * delta.x) * blend;
        outTrans->y = (posB.y + t * delta.y) * blend;
        outTrans->z = (posB.z + t * delta.z) * blend;
        if ((m_pParent->m_nFlags & 0x8000) != 0) {
            outTrans->x = -outTrans->x;
        }
    }

    if (seq->m_nFlags & 1) {
        CQuaternion rotB;
        CQuaternion rotA;
        CQuaternion tmp;
        if ((m_pParent->m_nFlags & 0x8000) != 0 && seq->m_nBoneTag != 6) {
            CheatsFn_002f1d38(&tmp, seq, (u16*)kfB);
            CheatsFn_00404fb8(&rotB, &tmp);
            CheatsFn_002f1d38(&tmp, seq, (u16*)kfA);
        } else {
            u16* qB = (u16*)kfB;
            f32 bx = CheatsFn_00471e20(qB[0]);
            f32 by = CheatsFn_00471e20(qB[1]);
            f32 bz = CheatsFn_00471e20(qB[2]);
            f32 bw = CheatsFn_00471e20(qB[3]);
            CheatsFn_00473238(bx, by, bz, bw, &tmp);
            CheatsFn_00404fb8(&rotB, &tmp);

            u16* qA = (u16*)kfA;
            f32 ax = CheatsFn_00471e20(qA[0]);
            f32 ay = CheatsFn_00471e20(qA[1]);
            f32 az = CheatsFn_00471e20(qA[2]);
            f32 aw = CheatsFn_00471e20(qA[3]);
            CheatsFn_00473238(ax, ay, az, aw, &tmp);
        }
        CheatsFn_00404fb8(&rotA, &tmp);
        CheatsFn_00404e10(m_fTheta, m_fInvSin, t, outRot, &rotB, &rotA);
        CheatsFn_00404f80(outRot, blend);
    }

    return looped;
}

extern "C" s32 CheatsFn_002805f0(f32 weight, CInstanceNode* node, CVector* outTrans, CQuaternion* outRot) {
    return node->UpdateCompressed(outTrans, outRot, weight);
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002805f0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CInstanceNode::NextKeyFrameCompressed(void) {
    CAnimBlendSequence* seq = (CAnimBlendSequence*)CheatsFn_00281300(this);
    s16 numFrames = seq->m_nNumFrames;
    if (numFrames <= 1) {
        return 0;
    }
    s32 stride = (seq->m_nFlags & 2) ? 0x10 : 0x0A;
    s32 looped = 0;
    u8* kfEnd = seq->m_pKeyFrames + numFrames * stride;
    u8* kf = seq->m_pKeyFrames + m_nFrameA;
    while (m_fRemainingTime <= 0.0f) {
        kf += stride;
        if (kf >= kfEnd) {
            if ((m_pParent->m_nFlags & 2) == 0) {
                m_fRemainingTime = 0.0f;
                return 0;
            }
            looped = 1;
            kf = seq->m_pKeyFrames;
        }
        m_fRemainingTime += CheatsFn_00471e20(*(u16*)(kf + 8));
    }
    u8* kfB;
    if (kf == seq->m_pKeyFrames) {
        kfB = kf + stride * (numFrames - 1);
    } else {
        kfB = kf - stride;
    }
    m_nFrameA = (s32)(kf - seq->m_pKeyFrames);
    m_nFrameB = (s32)(kfB - seq->m_pKeyFrames);
    CheatsFn_00280b08(this);
    return looped;
}

extern "C" s32 CheatsFn_002809a8(CInstanceNode* node) {
    return node->NextKeyFrameCompressed();
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002809a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CInstanceNode::CalcDeltasCompressed(void) {
    CQuaternion rotB;
    CQuaternion rotA;
    if ((m_pParent->m_nFlags & 0x8000) != 0) {
        CAnimBlendSequence* seq = (CAnimBlendSequence*)m_pObjectNight;
        if ((seq->m_nFlags & 1) == 0) {
            return;
        }
        u16* kfB = (u16*)(seq->m_pKeyFrames + m_nFrameB);
        u16* kfA = (u16*)(seq->m_pKeyFrames + m_nFrameA);
        CheatsFn_002f1d38(&rotB, seq, kfB);
        CheatsFn_002f1d38(&rotA, seq, kfA);
        CheatsFn_00405180(&rotB, &rotA, &m_fTheta, &m_fInvSin);
    } else {
        CAnimBlendSequence* seq = (CAnimBlendSequence*)m_pObjectDay;
        if ((seq->m_nFlags & 1) == 0) {
            return;
        }
        u16* kfB = (u16*)(seq->m_pKeyFrames + m_nFrameB);
        u16* kfA = (u16*)(seq->m_pKeyFrames + m_nFrameA);
        f32 bx = CheatsFn_00471e20(kfB[0]);
        f32 by = CheatsFn_00471e20(kfB[1]);
        f32 bz = CheatsFn_00471e20(kfB[2]);
        f32 bw = CheatsFn_00471e20(kfB[3]);
        CheatsFn_00473238(bx, by, bz, bw, &rotB);
        f32 ax = CheatsFn_00471e20(kfA[0]);
        f32 ay = CheatsFn_00471e20(kfA[1]);
        f32 az = CheatsFn_00471e20(kfA[2]);
        f32 aw = CheatsFn_00471e20(kfA[3]);
        CheatsFn_00473238(ax, ay, az, aw, &rotA);
        CheatsFn_00405180(&rotB, &rotA, &m_fTheta, &m_fInvSin);
    }
}

extern "C" void CheatsFn_00280b08(CInstanceNode* node) {
    node->CalcDeltasCompressed();
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00280b08);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CInstanceNode::GetCurrentTranslationCompressed(CVectorPad* outTrans, f32 weight) {
    CAnimBlendSequence* seq = (CAnimBlendSequence*)CheatsFn_00281300(this);
    *outTrans = CVectorPad(0.0f, 0.0f, 0.0f);
    f32 blend = m_pParent->m_fBlendAmount;
    if ((m_pParent->m_nFlags & 0x10) == 0) {
        blend *= weight;
    }
    if (blend > 0.0f) {
        u8* kfB = seq->m_pKeyFrames + m_nFrameB;
        u8* kfA = seq->m_pKeyFrames + m_nFrameA;
        f32 dt = CheatsFn_00471e20(*(u16*)(kfA + 8));
        f32 t = 0.0f;
        if (dt != 0.0f) {
            t = (dt - m_fRemainingTime) / dt;
        }
        if (seq->m_nFlags & 2) {
            u16 diff[3];
            diff[0] = CheatsFn_00478d78(*(u16*)(kfA + 10), *(u16*)(kfB + 10));
            diff[1] = CheatsFn_00478d78(*(u16*)(kfA + 12), *(u16*)(kfB + 12));
            diff[2] = CheatsFn_00478d78(*(u16*)(kfA + 14), *(u16*)(kfB + 14));
            CVector delta;
            CVectorPad posB;
            CheatsFn_00478e90(&delta, diff);
            CheatsFn_00478e90((CVector*)&posB, kfB + 10);
            CVectorPad scaled;
            scaled.x = (posB.x + t * delta.x) * blend;
            scaled.y = (posB.y + t * delta.y) * blend;
            scaled.z = (posB.z + t * delta.z) * blend;
            scaled.pad = posB.pad;
            *outTrans = scaled;
            if ((m_pParent->m_nFlags & 0x8000) != 0) {
                outTrans->x = -outTrans->x;
            }
        }
    }
}

extern "C" void CheatsFn_00280c80(f32 weight, CInstanceNode* node, CVectorPad* outTrans) {
    node->GetCurrentTranslationCompressed(outTrans, weight);
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00280c80);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CInstanceNode::GetEndTranslationCompressed(CVectorPad* outTrans, f32 weight) {
    CAnimBlendSequence* seq = (CAnimBlendSequence*)CheatsFn_00281300(this);
    *outTrans = CVectorPad(0.0f, 0.0f, 0.0f);
    f32 blend = m_pParent->m_fBlendAmount;
    if ((m_pParent->m_nFlags & 0x10) == 0) {
        blend *= weight;
    }
    if (blend > 0.0f) {
        u16 flags = seq->m_nFlags;
        s32 stride = (flags & 2) ? 0x10 : 0x0A;
        u8* kf = seq->m_pKeyFrames + (seq->m_nNumFrames - 1) * stride;
        if (flags & 2) {
            CVector pos;
            CheatsFn_00478e90(&pos, kf + 10);
            CVectorPad scaled;
            scaled.x = blend * pos.x;
            scaled.y = blend * pos.y;
            scaled.z = blend * pos.z;
            *outTrans = scaled;
            if ((m_pParent->m_nFlags & 0x8000) != 0) {
                outTrans->x = -outTrans->x;
            }
        }
    }
}

extern "C" void CheatsFn_00280e68(CInstanceNode* node, CVectorPad* outTrans, f32 weight) {
    node->GetEndTranslationCompressed(outTrans, weight);
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00280e68);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CInstanceNode::FindKeyFrameCompressed(f32 t) {
    CAnimBlendSequence* seq = (CAnimBlendSequence*)CheatsFn_00281300(this);
    s16 numFrames = seq->m_nNumFrames;
    if (numFrames < 1) {
        return 0;
    }

    u8* kfB = seq->m_pKeyFrames;
    u8* kfA = seq->m_pKeyFrames;
    if (numFrames == 1) {
        m_nFrameA = 0;
        m_nFrameB = 0;
        m_fRemainingTime = 0.0f;
    } else {
        s32 stride = (seq->m_nFlags & 2) ? 0x10 : 0x0A;
        u8* kfEnd = seq->m_pKeyFrames + numFrames * stride;
        while (true) {
            kfA += stride;
            if (t <= CheatsFn_00471e20(*(u16*)(kfA + 8))) {
                break;
            }
            t -= CheatsFn_00471e20(*(u16*)(kfA + 8));
            if (kfA + stride >= kfEnd) {
                if ((m_pParent->m_nFlags & 2) == 0) {
                    CalcDeltasCompressed();
                    m_fRemainingTime = 0.0f;
                    return 0;
                }
                kfA = seq->m_pKeyFrames - stride;
            }
            kfB = kfA;
        }
        m_nFrameA = (s32)(kfA - seq->m_pKeyFrames);
        m_nFrameB = (s32)(kfB - seq->m_pKeyFrames);
        m_fRemainingTime = CheatsFn_00471e20(*(u16*)(kfA + 8)) - t;
    }
    CalcDeltasCompressed();
    return 1;
}

extern "C" s32 CheatsFn_00280f98(f32 t, CInstanceNode* node) {
    return node->FindKeyFrameCompressed(t);
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00280f98);
#endif

#ifdef NON_MATCHING
void CheatsFn_00281100(CInstanceNode* node, void* obj) {
    if ((u32)node->m_pObjectDay - gStreamingHeap[3] < gStreamingHeap[0]) {
        CStreaming_UnregisterPointer(&node->m_pObjectDay, 0);
    }
    node->m_pObjectDay = obj;
    CStreaming_RegisterPointer(&node->m_pObjectDay, 0, 1);
    CheatsFn_002e6218(&node->m_pObjectDay);
}

void CheatsFn_00281180(CInstanceNode* node, void* obj) {
    if ((u32)node->m_pObjectNight - gStreamingHeap[3] < gStreamingHeap[0]) {
        CStreaming_UnregisterPointer(&node->m_pObjectNight, 0);
    }
    node->m_pObjectNight = obj;
    CStreaming_RegisterPointer(&node->m_pObjectNight, 0, 1);
    CheatsFn_002e6218(&node->m_pObjectNight);
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00281100);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00281180);
#endif

INCLUDE_ASM("asm/nonmatchings/cheats", func_00281200);

#ifdef NON_MATCHING
void CheatsFn_00281208(CInstanceNode* node) {
    if ((u32)node->m_pObjectDay - gStreamingHeap[3] < gStreamingHeap[0]) {
        CStreaming_UnregisterPointer(&node->m_pObjectDay, 0);
    }
    if ((u32)node->m_pObjectNight - gStreamingHeap[3] < gStreamingHeap[0]) {
        CStreaming_UnregisterPointer(&node->m_pObjectNight, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00281208);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CInstanceNode* CInstanceNode::CopyFrom(const CInstanceNode* src) {
    m_fTheta = src->m_fTheta;
    m_fInvSin = src->m_fInvSin;
    m_nFrameA = src->m_nFrameA;
    m_nFrameB = src->m_nFrameB;
    m_fRemainingTime = src->m_fRemainingTime;
    m_pParent = src->m_pParent;
    CheatsFn_00281100(this, src->m_pObjectDay);
    CheatsFn_00281180(this, src->m_pObjectNight);
    return this;
}

void* CheatsFn_00281300(CInstanceNode* node) {
    if (*(s8*)((u8*)node->m_pParent + 9) < 0) {
        CheatsFn_002e6218(&node->m_pObjectNight);
        return node->m_pObjectNight;
    }
    CheatsFn_002e6218(&node->m_pObjectDay);
    return node->m_pObjectDay;
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00281288);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00281300);
#endif

INCLUDE_ASM("asm/nonmatchings/cheats", func_00281350);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void UpdatePedFearFlags(void) {
    CPool* pedPool = CPools::GetPedPool();
    for (s32 i = pedPool->GetSize() - 1; i != -1; i--) {
        CPed* ped = pedPool->GetSlot<CPed>(i);
        if (ped != NULL) {
            ped->m_fearFlags = CPedType_ms_apPedType[ped->m_nPedType]->m_nThreats;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00281358);
#endif

#ifdef NON_MATCHING
#ifndef SHOW_CHEAT_MSG
#define SHOW_CHEAT_MSG(key) \
    do { \
        if (TheHud == NULL) { \
            CHud_Alloc(); \
        } \
        if (gTextObject == NULL) { \
            gTextObject = CText_Construct(AllocMemory(5000)); \
        } \
        CHud_SetHelpMessage(TheHud, Text_Get(gTextObject, key), 1, 0, 1); \
    } while (0)
#endif

// Logic-verified against SLUS_215.90
void WeaponCheat1(void) {
    if (CDarkel_FrenzyOnGoing() != 0) {
        return;
    }
    SHOW_CHEAT_MSG(gCheats_004B0A48);

    CStreaming_RequestModel(0x14B, 1, 0);
    CStreaming_RequestModel(0x14F, 1, 0);
    CStreaming_RequestModel(0x158, 1, 0);
    CStreaming_RequestModel(0x15A, 1, 0);
    CStreaming_RequestModel(0x15D, 1, 0);
    CStreaming_RequestModel(0x161, 1, 0);
    CStreaming_RequestModel(0x15C, 1, 0);
    CStreaming_RequestModel(0x165, 1, 0);
    CStreaming_RequestModel(0x168, 1, 0);
    CStreaming_LoadAllRequestedModels(0);

    CPed_GiveWeapon(FindPlayerPed(), 1, 1, 1);
    CPed_GiveWeapon(FindPlayerPed(), 5, 1, 1);
    CPed_GiveWeapon(FindPlayerPed(), 17, 10, 1);
    CPed_GiveWeapon(FindPlayerPed(), 19, 100, 1);
    CPed_GiveWeapon(FindPlayerPed(), 21, 50, 1);
    CPed_GiveWeapon(FindPlayerPed(), 24, 150, 1);
    CPed_GiveWeapon(FindPlayerPed(), 29, 120, 1);
    CPed_GiveWeapon(FindPlayerPed(), 30, 25, 1);
    CPed_GiveWeapon(FindPlayerPed(), 33, 250, 1);

    SetModelIsDeletable(0x14B);
    SetModelIsDeletable(0x15A);
    SetModelIsDeletable(0x161);
    SetModelIsDeletable(0x14F);
    SetModelIsDeletable(0x158);
    SetModelIsDeletable(0x15D);
    SetModelIsDeletable(0x15C);
    SetModelIsDeletable(0x165);
    SetModelIsDeletable(0x168);

    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
}

extern "C" void CheatsFn_002813f0(void) {
    WeaponCheat1();
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002813f0);
#endif

#ifdef NON_MATCHING
#ifndef SHOW_CHEAT_MSG
#define SHOW_CHEAT_MSG(key) \
    do { \
        if (TheHud == NULL) { \
            CHud_Alloc(); \
        } \
        if (gTextObject == NULL) { \
            gTextObject = CText_Construct(AllocMemory(5000)); \
        } \
        CHud_SetHelpMessage(TheHud, Text_Get(gTextObject, key), 1, 0, 1); \
    } while (0)
#endif

// Logic-verified against SLUS_215.90
void WeaponCheat2(void) {
    if (CDarkel_FrenzyOnGoing() != 0) {
        return;
    }
    SHOW_CHEAT_MSG(gCheats_004B0A48);

    CStreaming_RequestModel(0x154, 1, 0);
    CStreaming_RequestModel(0x156, 1, 0);
    CStreaming_RequestModel(0x16B, 1, 0);
    CStreaming_RequestModel(0x15B, 1, 0);
    CStreaming_RequestModel(0x15F, 1, 0);
    CStreaming_RequestModel(0x163, 1, 0);
    CStreaming_RequestModel(0x160, 1, 0);
    CStreaming_RequestModel(0x166, 1, 0);
    CStreaming_RequestModel(0x167, 1, 0);
    CStreaming_LoadAllRequestedModels(0);

    CPed_GiveWeapon(FindPlayerPed(), 10, 0, 1);
    CPed_GiveWeapon(FindPlayerPed(), 13, 10, 1);
    CPed_GiveWeapon(FindPlayerPed(), 20, 40, 1);
    CPed_GiveWeapon(FindPlayerPed(), 23, 25, 1);
    CPed_GiveWeapon(FindPlayerPed(), 26, 100, 1);
    CPed_GiveWeapon(FindPlayerPed(), 28, 150, 1);
    CPed_GiveWeapon(FindPlayerPed(), 31, 21, 1);
    CPed_GiveWeapon(FindPlayerPed(), 32, 5, 1);

    SetModelIsDeletable(0x154);
    SetModelIsDeletable(0x156);
    SetModelIsDeletable(0x16B);
    SetModelIsDeletable(0x15B);
    SetModelIsDeletable(0x15F);
    SetModelIsDeletable(0x163);
    SetModelIsDeletable(0x160);
    SetModelIsDeletable(0x166);
    SetModelIsDeletable(0x167);

    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
}

extern "C" void CheatsFn_00281680(void) {
    WeaponCheat2();
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00281680);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void WeaponCheat3(void) {
    if (CDarkel_FrenzyOnGoing() != 0) {
        return;
    }
    SHOW_CHEAT_MSG(gCheats_004B0A48);

    CStreaming_RequestModel(0x155, 1, 0);
    CStreaming_RequestModel(0x156, 1, 0);
    CStreaming_RequestModel(0x15B, 1, 0);
    CStreaming_RequestModel(0x15E, 1, 0);
    CStreaming_RequestModel(0x164, 1, 0);
    CStreaming_RequestModel(0x160, 1, 0);
    CStreaming_RequestModel(0x166, 1, 0);
    CStreaming_RequestModel(0x16A, 1, 0);
    CStreaming_RequestModel(0x16E, 1, 0);
    CStreaming_LoadAllRequestedModels(0);

    CPed_GiveWeapon(FindPlayerPed(), 11, 0, 1);
    CPed_GiveWeapon(FindPlayerPed(), 12, 10, 1);
    CPed_GiveWeapon(FindPlayerPed(), 20, 40, 1);
    CPed_GiveWeapon(FindPlayerPed(), 22, 30, 1);
    CPed_GiveWeapon(FindPlayerPed(), 27, 100, 1);
    CPed_GiveWeapon(FindPlayerPed(), 28, 150, 1);
    CPed_GiveWeapon(FindPlayerPed(), 31, 21, 1);
    CPed_GiveWeapon(FindPlayerPed(), 35, 500, 1);

    SetModelIsDeletable(0x155);
    SetModelIsDeletable(0x156);
    SetModelIsDeletable(0x15B);
    SetModelIsDeletable(0x15E);
    SetModelIsDeletable(0x164);
    SetModelIsDeletable(0x160);
    SetModelIsDeletable(0x166);
    SetModelIsDeletable(0x16A);
    SetModelIsDeletable(0x16E);

    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
}

extern "C" void CheatsFn_002818f0(void) {
    WeaponCheat3();
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002818f0);
#endif

INCLUDE_ASM("asm/nonmatchings/cheats", func_00281B60);

#ifdef NON_MATCHING
#define SHOW_CHEAT_MSG(key) \
    do { \
        if (TheHud == NULL) { \
            CHud_Alloc(); \
        } \
        if (gTextObject == NULL) { \
            gTextObject = CText_Construct(AllocMemory(5000)); \
        } \
        CHud_SetHelpMessage(TheHud, Text_Get(gTextObject, key), 1, 0, 1); \
    } while (0)

// Logic-verified against SLUS_215.90
void CheatsFn_00281b70(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A50);
    bHasPlayerCheated = 1;
    gCheats_00489EB4 ^= 1;
    CStats_CheatedCount += 1000;
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00281b70);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void HealthCheat(u8 showMsg) {
    if (showMsg != 0) {
        SHOW_CHEAT_MSG(gCheats_004B0A58);
    }
    ((CPed*)FindPlayerPed())->m_fHealth = (f32)gCheats_004E4A84;
    if (FindPlayerVehicle() != NULL) {
        CVehicle* veh = (CVehicle*)FindPlayerVehicle();
        veh->m_fHealth = ((CVehicle*)FindPlayerVehicle())->m_fMaxHealth;
        if (((CVehicle*)FindPlayerVehicle())->m_vehType == 0) {
            CheatsFn_003f4828(&((CAutomobile*)FindPlayerVehicle())->m_damageManager, 0);
            CDamageManager_SetWheelStatus(&((CAutomobile*)FindPlayerVehicle())->m_damageManager, 0, 0);
            CDamageManager_SetWheelStatus(&((CAutomobile*)FindPlayerVehicle())->m_damageManager, 1, 0);
            CDamageManager_SetWheelStatus(&((CAutomobile*)FindPlayerVehicle())->m_damageManager, 2, 0);
            CDamageManager_SetWheelStatus(&((CAutomobile*)FindPlayerVehicle())->m_damageManager, 3, 0);
        }
    }
    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
}

extern "C" void CheatsFn_00281c20(u8 showMsg) {
    HealthCheat(showMsg);
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00281c20);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void VehicleCheat(s32 model) {
    SHOW_CHEAT_MSG(gCheats_004B0A50);
    u64 flags = CStreaming_GetModelFlags(model);
    CStreaming_RequestModel(model, 1, 0);
    CStreaming_LoadAllRequestedModels(0);

    if (CStreaming_HasModelLoaded(model) != 0) {
        SHOW_CHEAT_MSG(gCheats_004B0A50);
        if (!(flags & 1)) {
            SetModelIsDeletable(model);
            CheatsFn_003cbee0(model);
        }

        CVectorPad playerCoors;
        FindPlayerCoors(&playerCoors);
        s32 node = FindNodeClosestToCoors(100.0f, gThePaths, &playerCoors, 0, 0, 0, 0, 0, 0);
        if (node >= 0) {
            CAutomobile* veh = (CAutomobile*)CAutomobile_Construct(CVehicle_NewFromPool(0x820), model, 1, 1);
            if (veh != NULL) {
                CVectorPad pos = gThePaths->m_pathNodes[node].GetPos();
                veh->m_matrix.pos.x = pos.x;
                veh->m_matrix.pos.y = pos.y;
                veh->m_matrix.pos.z = pos.z + 4.0f;

                CVectorPad savedPos = veh->m_matrix.pos;
                veh->m_matrix.SetRotate(0.0f, 0.0f, 3.49065876f);
                veh->m_matrix.pos = savedPos;

                veh->m_nEntityStatus = 4;
                veh->m_nCreatedBy = 1;
                CWorld_Add(veh);
            }
        }
    }

    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
}

extern "C" void CheatsFn_00281d90(s32 model) {
    VehicleCheat(model);
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00281d90);
#endif

INCLUDE_ASM("asm/nonmatchings/cheats", func_00282148);

#ifdef NON_MATCHING
void SpawnVehicleCheat_F6(void) {
    VehicleCheat(0xF6);
}
#else
void SpawnVehicleCheat_F6(void) {
    CheatsFn_00281d90(0xf6);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void SpawnVehicleCheat_F1(void) {
    VehicleCheat(0xF1);
}
#else
void SpawnVehicleCheat_F1(void) {
    CheatsFn_00281d90(0xf1);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
#define SHOW_CHEAT_MSG(key) \
    do { \
        if (TheHud == NULL) { \
            CHud_Alloc(); \
        } \
        if (gTextObject == NULL) { \
            gTextObject = CText_Construct(AllocMemory(5000)); \
        } \
        CHud_SetHelpMessage(TheHud, Text_Get(gTextObject, key), 1, 0, 1); \
    } while (0)

// Logic-verified against SLUS_215.90
void BlowUpCarsCheat(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A50);
    CPool* vehiclePool = CPools::GetVehiclePool();
    for (s32 i = vehiclePool->GetSize() - 1; i != -1; i--) {
        CVehicle* vehicle = vehiclePool->GetSlot<CVehicle>(i, 0x8C0);
        if (vehicle != NULL) {
            vehicle->BlowUpCar(NULL);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282190);
#endif

INCLUDE_ASM("asm/nonmatchings/cheats", func_002822B0);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void MayhemCheat(void) {
    gCheats_00487A70 ^= 1;
    SHOW_CHEAT_MSG(gCheats_004B0A50);
    for (s32 i = 4; i < 0x15; i++) {
        if (gCheats_00487A70 == 0) {
            CPedType_ms_apPedType[i]->m_nThreats = 0;
        } else {
            CPedType_ms_apPedType[i]->m_nThreats = 0xFFFFF;
        }
    }
    UpdatePedFearFlags();
    CStats_CheatedCount += 1000;
    bHasPlayerCheated = 1;
}

// Logic-verified against SLUS_215.90
void EverybodyAttacksPlayerCheat(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A50);
    for (s32 i = 4; i < 0x15; i++) {
        CPedType_ms_apPedType[i]->m_nThreats |= 1;
    }
    UpdatePedFearFlags();
    CStats_CheatedCount += 1000;
    bHasPlayerCheated = 1;
}

void CheatsFn_002824b0(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A50);
    bHasPlayerCheated = 1;
    gCheats_00488000 ^= 1;
    CStats_CheatedCount += 1000;
}

void CheatsFn_00282560(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A50);
    if (ms_fTimeScale < 4.0f) {
        ms_fTimeScale += ms_fTimeScale;
    }
    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
}

void CheatsFn_00282628(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A50);
    if (ms_fTimeScale > 0.25f) {
        ms_fTimeScale *= 0.5f;
    }
    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
}

void MoneyCheat(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A68);
    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
    gPlayers[PlayerInFocus].m_nMoney += 250000;
}

void ArmourCheat(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A70);
    CPed* playerPed = (CPed*)FindPlayerPed();
    playerPed->m_fArmour = (f32)gCheats_004E4A85;
    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
}

void WantedLevelUpCheat(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A78);
    u8* playerPed = FindPlayerPed();
    CPed* wantedPed = (CPed*)FindPlayerPed();
    s32 level = wantedPed->m_nWantedLevel + 2;
    if (level > 5) {
        level = 6;
    }
    CheatsFn_0023a300(playerPed, level);
    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
}

void CheatsFn_00282958(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A78);
    CheatsFn_0023a300(FindPlayerPed(), 0);
    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
}

void CheatsFn_00282a10(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A80);
    CheatsFn_003e4238(0);
    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
}

void CheatsFn_00282ab8(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A80);
    CheatsFn_003e4238(4);
    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
}

void CheatsFn_00282b60(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A80);
    CheatsFn_003e4238(1);
    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
}

void CheatsFn_00282c08(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A80);
    CheatsFn_003e4238(2);
    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
}

void CheatsFn_00282cb0(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A80);
    CheatsFn_003e4238(3);
    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
}

void CheatsFn_00282d58(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A50);
    bHasPlayerCheated = 1;
    gbFastTime ^= 1;
    CStats_CheatedCount += 1000;
}

void CheatsFn_00282e08(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A50);
    bHasPlayerCheated = 1;
    bGripCheat ^= 1;
    CStats_CheatedCount += 1000;
}

void CheatsFn_00282eb8(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A50);
    bHasPlayerCheated = 1;
    gCheats_00488320 ^= 1;
    CStats_CheatedCount += 1000;
}

void CheatsFn_00282f68(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A50);
    bHasPlayerCheated = 1;
    gCheats_00488324 ^= 1;
    CStats_CheatedCount += 1000;
}

void CheatsFn_00283018(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A50);
    bHasPlayerCheated = 1;
    gCheats_00488328 ^= 1;
    CStats_CheatedCount += 1000;
}

void CheatsFn_002830c8(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A50);
    bHasPlayerCheated = 1;
    gCheats_0048832C ^= 1;
    CStats_CheatedCount += 1000;
}

void CheatsFn_00283178(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A50);
    CPed_InflictDamage(1000.0f, FindPlayerPed(), 0, 0, 0, 0, 0);
    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
}

void CheatsFn_00283248(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A50);
    gCheats_004883C0 = 1;
    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
}

void CheatsFn_002832f0(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A50);
    gCheats_0048A9B4 = 1;
    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
}

void BlackCarsCheat(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A50);
    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
    gCheats_00489E78 = 1;
    gCheats_00489E7C = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002822b8);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002823d0);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002824b0);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282560);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282628);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002826f8);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002827c8);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282888);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282958);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282a10);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282ab8);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282b60);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282c08);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282cb0);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282d58);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282e08);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282eb8);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282f68);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00283018);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002830c8);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00283178);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00283248);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002832f0);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00283398);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void PickUpChicksCheat(void) {
    if (FindPlayerVehicle() != NULL &&
        (((CVehicle*)FindPlayerVehicle())->m_vehType == 0 ||
         ((CVehicle*)FindPlayerVehicle())->m_vehType == 6)) {
        CVehicle* veh = (CVehicle*)FindPlayerVehicle();
        if (((CVehicle*)FindPlayerVehicle())->m_vehType == 6) {
            if (CVehicle_GetPassenger(veh, 0) != NULL) {
                SetPedObjective(CVehicle_GetPassenger(veh, 0), 0x10, veh);
            }
        }
        CVectorPad pos = veh->m_matrix.pos;
        CPed* someoneElse = (CPed*)CWorld_TestSphereAgainstWorld(6.0f, &pos, FindPlayerPed(), 0, 0, 1, 0, 0, 0);
        if (someoneElse != NULL && someoneElse->m_nPedState != 0x37) {
            SHOW_CHEAT_MSG(gCheats_004B0A50);
            SetPedObjective(someoneElse, 0x11, veh);
            bHasPlayerCheated = 1;
            CStats_CheatedCount += 1000;
        }
    }
}

extern "C" void CheatsFn_00283448(void) {
    PickUpChicksCheat();
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00283448);
#endif

#ifdef NON_MATCHING
void CheatsFn_00283608(void) {
    SHOW_CHEAT_MSG(gCheats_004B0A50);
    gCheats_00486D94 = 1;
    bHasPlayerCheated = 1;
    CStats_CheatedCount += 1000;
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00283608);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CPad::Initialise(void) {
    if (gCheats_004901A0 == 0) {
        CheatsFn_00477660();
    }
    CheatsFn_0022c180(gCheats_004901A0);
    for (s32 i = 0; i < 2; i++) {
        Pads[i].Clear(1);
        Pads[i].Mode = 2;
        bInvertLook4Pad = 0;
    }
    bObsoleteControllerMessage = 0;
    bDisplayNoControllerMessage = 0;
    bOldDisplayNoControllerMessage = 0;
    gCheats_00487A50 = 0;
    gCheats_00487A4C = 0;
    GetPad(0)->m_fSensitivityY = 0.5f;
    GetPad(0)->m_fSensitivityX = 1.05f;
}

extern "C" void CheatsFn_002836b0(void) {
    CPad::Initialise();
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002836b0);
#endif
