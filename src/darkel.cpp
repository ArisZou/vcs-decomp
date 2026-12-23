#include "common.h"
#include "CAutomobile.h"
#include "CCamera.h"
#include "CModelInfo.h"
#include "CPed.h"
#include "CStats.h"
#include "CTimer.h"
#include "Darkel.h"

extern "C" {
    extern u16 CDarkel_Status __asm__("D_004CD4CA");
    extern u32 gDarkel_004CD4CC __asm__("D_004CD4CC");
    extern s32 gDarkel_004CD4D0 __asm__("D_004CD4D0");
    extern s32 gDarkel_004CD4D4 __asm__("D_004CD4D4");
    extern s32 gDarkel_004CD4D8 __asm__("D_004CD4D8");
    extern s32 gDarkel_004CD4DC __asm__("D_004CD4DC");
    extern s32 gDarkel_004CD4E0 __asm__("D_004CD4E0");
    extern u16* gDarkel_004CD4E4 __asm__("D_004CD4E4");
    extern s32 gDarkel_004CD4E8 __asm__("D_004CD4E8");
    extern s32 gDarkel_004CD4EC __asm__("D_004CD4EC");
    extern s32 gDarkel_004CD4F0 __asm__("D_004CD4F0");
    extern s32 gDarkel_004CD4F4 __asm__("D_004CD4F4");
    extern s32 gDarkel_004CD4F8 __asm__("D_004CD4F8");
    extern s32 gDarkel_004CD4FC __asm__("D_004CD4FC");
    extern s32 gDarkel_004CD500 __asm__("D_004CD500");
    extern s32 gDarkel_004CD504 __asm__("D_004CD504");
    extern s32 gDarkel_004CD508 __asm__("D_004CD508");
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern u32 m_FrameCounter __asm__("D_004CD124");
    extern s32 gDarkel_004CD314 __asm__("D_004CD314");
    extern s32 gDarkel_004CD324 __asm__("D_004CD324");
    extern s32 gDarkel_004CD450 __asm__("D_004CD450");
    extern s32 gDarkel_004CD454 __asm__("D_004CD454");
    extern s32 gDarkel_004CD458 __asm__("D_004CD458");
    extern s32 gDarkel_004CD45C __asm__("D_004CD45C");
    extern s32 gDarkel_004CD464 __asm__("D_004CD464");
    extern s32 gDarkel_004CD4C4 __asm__("D_004CD4C4");
    extern s32 gDarkel_004CD2FC __asm__("D_004CD2FC");
    extern s32 gModelInfoCount __asm__("D_004CD10C");
    extern s32 CPopulation_m_AllRandomPedsThisType __asm__("D_00487FFC");
    extern void* gTextObject __asm__("D_0048A2A0");
    extern u8** gDarkel_00486518 __asm__("D_00486518");
    extern u8 DMAudio[] __asm__("D_00520D60");
    extern s32 gDarkel_00741998[] __asm__("D_00741998");
    extern s32 gDarkel_007419E0 __asm__("D_007419E0");
    extern s16 gDarkel_00741B98[] __asm__("D_00741B98");
    extern char gString[] __asm__("D_004FF1C8");
    extern u16 gUString[] __asm__("D_004FF3C8");
    extern const char gDarkel_004B1BD8[] __asm__("D_004B1BD8");
    extern const char gDarkel_004B1BE0[] __asm__("D_004B1BE0");
    extern const char gDarkel_004B1BE8[] __asm__("D_004B1BE8");
    extern const char gDarkel_004B1BF0[] __asm__("D_004B1BF0");
    extern const char gDarkel_004B1BF8[] __asm__("D_004B1BF8");
    extern const char gDarkel_004B1C18[] __asm__("D_004B1C18");
    extern s32 gHud __asm__("D_0048F374");

    extern void* gTextObject __asm__("D_0048A2A0");
    extern CBaseModelInfo** gModelInfo __asm__("D_00486518");
    extern s32 gModelInfoCount __asm__("D_004CD10C");
    extern s32 gHud __asm__("D_0048F374");
    extern char gString[] __asm__("D_004FF1C8");
    extern u16 gUString[] __asm__("D_004FF3C8");

    void PlayFrontEndSound(void* audio, s32 sound, s32 arg) __asm__("FUN_002fa808");
    void DarkelFn_0028afc0(void) __asm__("FUN_0028afc0");
    u8* DarkelFn_0024a430(void) __asm__("FUN_0024a430");
    u8* DarkelFn_0024a2d0(void) __asm__("FUN_0024a2d0");
    void DarkelFn_002379c0(u8* ped, s32 arg) __asm__("FUN_002379c0");
    void* AllocMemory(s32 size) __asm__("FUN_002bd148");
    void* Text_Alloc(void* mem) __asm__("FUN_003fb340");
    u16* Text_Get(void* text, const char* key) __asm__("FUN_003fb1a8");
    void RGBA_Make(u8* color, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_00470e40");
    void Font_SetStyle(s32 arg) __asm__("FUN_003f4000");
    void Font_SetJustify(s32 style) __asm__("FUN_003f41e0");
    void Font_SetColor(u8* color) __asm__("FUN_003f4020");
    void Font_DrawRect(void* rect) __asm__("FUN_003f4050");
    void Font_SetProportional(s32 align) __asm__("FUN_003f4180");
    f32 Font_GetHeight(void) __asm__("FUN_003f4138");
    s32 Font_GetStringWidth(u16* str, s32 a, s32 b, f32* rect, s32 c) __asm__("FUN_003f4280");
    void Font_PrintString(void* str, s32 x, s32 y) __asm__("FUN_003f3d10");
    void RGBA_Set(u8* color, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_003287d8");
    void FormatString(char* buf, const char* fmt, ...) __asm__("FUN_0045f378");
    void CHud_Alloc(void) __asm__("FUN_00470cf8");
    void CHud_SetFont(s32 font) __asm__("FUN_0031f368");
    u8 CHud_GetAlpha(s32 font) __asm__("FUN_0031f3e0");
    void AsciiToUnicode(const char* src, u16* dst) __asm__("FUN_001a7660");
    void Rect_Set(f32 x1, f32 y1, f32 x2, f32 y2, void* rect) __asm__("FUN_0017a818");
    s32 GetVehicleAppearance(void* veh) __asm__("FUN_003e6938");
    u8* DarkelFn_00407120(s32 weaponType) __asm__("FUN_00407120");
    void DarkelFn_001ceb00(u8* model) __asm__("FUN_001ceb00");
    void CBaseModelInfo_RemoveRef(u8* model) __asm__("FUN_001ceb28");
    void DarkelFn_001dd560(f32 a, u8* ped, s32 b) __asm__("FUN_001dd560");
    void DarkelFn_001ffc90(u8* ped, s32 a) __asm__("FUN_001ffc90");
    void DarkelFn_001ffe90(u8* ped, s32 a, s32 b, s32 c) __asm__("FUN_001ffe90");
    void DarkelFn_00200238(u8* ped, s32 a) __asm__("FUN_00200238");
    void DarkelFn_00200168(u8* ped, u8 a) __asm__("FUN_00200168");
    void DarkelFn_00200358(u8* ped, s32 a, s32 b) __asm__("FUN_00200358");
    void DarkelFn_002376e0(u8* ped, s32 a) __asm__("FUN_002376e0");
    void DarkelFn_0023a320(u8* ped, s32 a) __asm__("FUN_0023a320");
    void DarkelFn_00376b98(u8* cam) __asm__("FUN_00376b98");
    void ClearWeaponChangeState(void) __asm__("FUN_00318f20");
    void DarkelFn_001d0820(u8* ped) __asm__("FUN_001d0820");
    void DarkelFn_00201ef0(u8* ped) __asm__("FUN_00201ef0");
    void DarkelFn_0030ad28(u8* ped) __asm__("FUN_0030ad28");

    CPed* FindPlayerPed(void) __asm__("FUN_0024a430");
    CVehicle* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
    CWeaponInfo* GetWeaponInfoForType(s32 weaponType) __asm__("FUN_00407120");
    void CBaseModelInfo_AddRef(CBaseModelInfo* model) __asm__("FUN_001ceb00");
    void CPed_RemoveWeaponModel(CPed* ped, s32 modelId) __asm__("FUN_001ffc90");
    void CPed_ResetWeaponAnimState(CPed* ped) __asm__("FUN_001d0820");
    void CPed_ResetPedState(CPed* ped) __asm__("FUN_00201ef0");
    void CPed_RemoveDrivebyAnims(CPed* ped) __asm__("FUN_0030ad28");
    void CCamera_ResetMode(CCamera* camera) __asm__("FUN_00376b98");
    void ClearWeaponChangeState(void) __asm__("FUN_00318f20");
    void CPed_RemoveWeaponAnims(f32 blend, CPed* ped, s32 weaponType) __asm__("FUN_001dd560");
    s32 CPed_GiveWeapon(CPed* ped, s32 weaponType, s32 ammo, s32 flag) __asm__("FUN_001ffe90");
    void CPed_SetCurrentWeapon(CPed* ped, s32 weaponType) __asm__("FUN_00200238");
    void CPed_SetWeaponSlot(CPed* ped, s32 slot) __asm__("FUN_00200168");
    void CPed_SetAmmo(CPed* ped, s32 weaponType, s32 ammo) __asm__("FUN_00200358");
    void CPed_MakeChangesForNewWeapon(CPed* ped, s32 weaponType) __asm__("FUN_002376e0");
    void CPed_ClearWeaponTarget(CPed* ped, s32 arg) __asm__("FUN_0023a320");
    void PlayFrontEndSound(void* audio, s32 sound, s32 arg) __asm__("FUN_002fa808");
    void* AllocMemory(s32 size) __asm__("FUN_002bd148");
    void* Text_Alloc(void* mem) __asm__("FUN_003fb340");
    u16* Text_Get(void* text, const char* key) __asm__("FUN_003fb1a8");
    void RGBA_Make(u8* color, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_00470e40");
    void RGBA_Set(u8* color, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_003287d8");
    void Font_SetStyle(s32 style) __asm__("FUN_003f4000");
    void Font_SetJustify(s32 flags) __asm__("FUN_003f41e0");
    void Font_SetColor(u8* color) __asm__("FUN_003f4020");
    void Font_DrawRect(void* rect) __asm__("FUN_003f4050");
    void Font_SetProportional(s32 on) __asm__("FUN_003f4180");
    f32 Font_GetHeight(void) __asm__("FUN_003f4138");
    s32 Font_GetStringWidth(u16* str, s32 a, s32 b, f32* rect, s32 c) __asm__("FUN_003f4280");
    void Font_PrintString(void* str, s32 x, s32 y) __asm__("FUN_003f3d10");
    void FormatString(char* buf, const char* fmt, ...) __asm__("FUN_0045f378");
    void CHud_Alloc(void) __asm__("FUN_00470cf8");
    void CHud_SetFont(s32 hud) __asm__("FUN_0031f368");
    u8 CHud_GetAlpha(s32 hud) __asm__("FUN_0031f3e0");
    void AsciiToUnicode(const char* src, u16* dst) __asm__("FUN_001a7660");
    void Rect_Set(f32 x1, f32 y1, f32 x2, f32 y2, void* rect) __asm__("FUN_0017a818");
    u8 CDarkel_CalcFade(u32 t, u32 start, u32 end) __asm__("FUN_002aa868");

    void DarkelFn_002a9568(void) __asm__("FUN_002a9568");
    void DarkelFn_002a9578(void) __asm__("FUN_002a9578");
    u16 DarkelFn_002a9df8(void) __asm__("FUN_002a9df8");
    bool CDarkel_FrenzyOnGoing(void) __asm__("FUN_002a9e08");
    void DarkelFn_002a9e20(void) __asm__("FUN_002a9e20");
    void DarkelFn_002aa040(void) __asm__("FUN_002aa040");
    void DarkelFn_002aa820(void) __asm__("FUN_002aa820");
    s16 DarkelFn_002aa850(s32 modelIndex) __asm__("FUN_002aa850");
    u8 CDarkel_CalcFade(u32 t, u32 start, u32 end) __asm__("FUN_002aa868");
}

#ifdef NON_MATCHING
void CDarkel::Init(void) {
    CDarkel::Status = KILLFRENZY_NONE;
}

void CDarkel::Update(void) {
    if (CDarkel::Status == KILLFRENZY_ONGOING) {
        s32 timeLeft = CDarkel::TimeLimit - (s32)(CTimer::GetTimeInMilliseconds() - CDarkel::TimeOfFrenzyStart);
        if (timeLeft <= 0 && CDarkel::TimeLimit >= 0) {
            CDarkel::Status = KILLFRENZY_FAILED;
            CPopulation_m_AllRandomPedsThisType = -1;
            CDarkel::TimeOfFrenzyStart = CTimer::GetTimeInMilliseconds();
            if (CDarkel::bStandardSoundAndMessages != 0) {
                PlayFrontEndSound(DMAudio, 0x60, 0);
            }
            CDarkel::DealWithWeaponChangeAtEndOfFrenzy();
        } else {
            s32 secs = timeLeft / 1000;
            if (secs != CDarkel::PreviousTime) {
                if (CDarkel::PreviousTime < 12) {
                    PlayFrontEndSound(DMAudio, 0xA8, secs);
                }
                CDarkel::PreviousTime = secs;
            }
        }
        if (CDarkel::KillsNeeded <= 0) {
            CDarkel::Status = KILLFRENZY_PASSED;
            CPopulation_m_AllRandomPedsThisType = -1;
            if (CDarkel::bProperKillFrenzy != 0 && gDarkel_004CD314 != 0) {
                DarkelFn_0028afc0();
            }
            CDarkel::TimeOfFrenzyStart = CTimer::GetTimeInMilliseconds();
            DarkelFn_002379c0(DarkelFn_0024a430(), 0);
            CDarkel::DealWithWeaponChangeAtEndOfFrenzy();
            if (CDarkel::bStandardSoundAndMessages != 0) {
                PlayFrontEndSound(DMAudio, 0x5F, 0);
            }
        }
    }
}
#else
extern "C" {
    void DarkelFn_002a9568(void) __asm__("FUN_002a9568");
    void DarkelFn_002a9578(void) __asm__("FUN_002a9578");
    u16 DarkelFn_002a9df8(void) __asm__("FUN_002a9df8");
    void DarkelFn_002a9e20(void) __asm__("FUN_002a9e20");
    void DarkelFn_002aa040(void) __asm__("FUN_002aa040");
    void DarkelFn_002aa820(void) __asm__("FUN_002aa820");
    s16 DarkelFn_002aa850(s32 modelIndex) __asm__("FUN_002aa850");
}

void DarkelFn_002a9568(void) {
    CDarkel_Status = 0;
}

void DarkelFn_002a9578(void) {
    if (CDarkel_Status == 1) {
        s32 timeLeft = gDarkel_004CD4D0 - (s32)(m_snTimeInMilliseconds - gDarkel_004CD4CC);
        if (timeLeft <= 0 && gDarkel_004CD4D0 >= 0) {
            CDarkel_Status = 3;
            CPopulation_m_AllRandomPedsThisType = -1;
            gDarkel_004CD4CC = m_snTimeInMilliseconds;
            if (gDarkel_004CD4D4 != 0) {
                PlayFrontEndSound(DMAudio, 0x60, 0);
            }
            CDarkel::DealWithWeaponChangeAtEndOfFrenzy();
        } else {
            s32 secs = timeLeft / 1000;
            if (secs != gDarkel_004CD4DC) {
                if (gDarkel_004CD4DC < 12) {
                    PlayFrontEndSound(DMAudio, 0xA8, secs);
                }
                gDarkel_004CD4DC = secs;
            }
        }
        if (gDarkel_004CD4D8 <= 0) {
            CDarkel_Status = 2;
            CPopulation_m_AllRandomPedsThisType = -1;
            if (gDarkel_004CD4E0 != 0 && gDarkel_004CD314 != 0) {
                DarkelFn_0028afc0();
            }
            gDarkel_004CD4CC = m_snTimeInMilliseconds;
            DarkelFn_002379c0(DarkelFn_0024a430(), 0);
            CDarkel::DealWithWeaponChangeAtEndOfFrenzy();
            if (gDarkel_004CD4D4 != 0) {
                PlayFrontEndSound(DMAudio, 0x5F, 0);
            }
        }
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CDarkel::DrawMessages(void) {
    switch (CDarkel::Status) {
    case KILLFRENZY_NONE:
        break;
    case KILLFRENZY_ONGOING: {
        Font_SetJustify(18);
        u32 elapsed = CTimer::GetTimeInMilliseconds() - CDarkel::TimeOfFrenzyStart;
        if (CDarkel::bStandardSoundAndMessages != 0) {
            if (elapsed >= 3000 && elapsed < 11000) {
                Font_SetStyle(0);
                u8 color[16];
                RGBA_Make(color, 0xFF, 0xFF, 0x80, CDarkel_CalcFade(elapsed, 3000, 11000));
                Font_SetColor(color);
                if (CDarkel::pStartMessage != NULL) {
                    Font_PrintString(CDarkel::pStartMessage, 0, 0);
                }
            }
        } else {
            if (elapsed < 8000) {
                Font_SetStyle(0);
                u8 color[16];
                RGBA_Make(color, 0xFF, 0xFF, 0x80, CDarkel_CalcFade(elapsed, 0, 8000));
                Font_SetColor(color);
                if (CDarkel::pStartMessage != NULL) {
                    Font_PrintString(CDarkel::pStartMessage, 0, 0);
                }
            }
        }

        if (CDarkel::TimeLimit >= 0) {
            u32 timeLeft = CDarkel::TimeLimit - (CTimer::GetTimeInMilliseconds() - CDarkel::TimeOfFrenzyStart);
            if (timeLeft > 4000 || (CTimer::GetFrameCounter() & 1) != 0) {
                u8 color[16];
                RGBA_Set(color, 0xED, 0x82, 0xB4, 0xFF);
                CDarkel::DrawTimer(timeLeft, color);
            }
        }

        if (CDarkel::KillsNeeded != -1) {
            s32 done = CDarkel::TotalKillsNeeded - CDarkel::KillsNeeded;
            s32 total = CDarkel::TotalKillsNeeded;
            if (total < 0) {
                total = 0;
            }
            if (done < 0) {
                done = 0;
            }
            FormatString(gString, gDarkel_004B1BD8, done, total);
            if (gHud == 0) {
                CHud_Alloc();
            }
            CHud_SetFont(gHud);
            AsciiToUnicode(gString, gUString);
            if (gHud == 0) {
                CHud_Alloc();
            }
            u8 color[16];
            RGBA_Make(color, 200, 200, 200, CHud_GetAlpha(gHud));
            Font_SetColor(color);
            Font_SetProportional(0);
            f32 rect[4];
            Rect_Set(0.0f, 0.0f, 478.0f, 270.0f, rect);
            s32 w = Font_GetStringWidth(gUString, 0, 0, rect, 1);
            f32 y = 120.0f;
            f32 x = 456.0f;
            f32 h1 = Font_GetHeight();
            f32 x2 = x - (f32)(w + 4);
            Rect_Set(0.0f, y, x, h1 + y, color);
            Font_DrawRect(color);
            Font_PrintString(gUString, 0, 0);
            Font_SetProportional(1);
            f32 h2 = Font_GetHeight();
            Rect_Set(0.0f, y, x2, h2 + y, color);
            Font_DrawRect(color);
            if (gTextObject == NULL) {
                gTextObject = Text_Alloc(AllocMemory(5000));
            }
            u16* str = Text_Get(gTextObject, gDarkel_004B1BE0);
            Font_PrintString(str, 0, 0);
        }
        break;
    }
    case KILLFRENZY_PASSED: {
        u32 elapsed = CTimer::GetTimeInMilliseconds() - CDarkel::TimeOfFrenzyStart;
        if (CDarkel::bStandardSoundAndMessages != 0 && elapsed < 5000) {
            if (gTextObject == NULL) {
                gTextObject = Text_Alloc(AllocMemory(5000));
            }
            u16* str = Text_Get(gTextObject, gDarkel_004B1BE8);
            Font_SetStyle(0);
            Font_SetJustify(2);
            u8 color[16];
            RGBA_Make(color, 0x80, 0xFF, 0x80, CDarkel_CalcFade(elapsed, 0, 5000));
            Font_SetColor(color);
            Font_PrintString(str, 0, (s32)(161.0f - (f32)elapsed * 0.01f));
        }
        break;
    }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/darkel", FUN_002a9708);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CDarkel::DrawTimer(u32 time, u8* color) {
    FormatString(gString, gDarkel_004B1BF0, time / 60000, (time % 60000) / 1000);
    if (gHud == 0) {
        CHud_Alloc();
    }
    CHud_SetFont(gHud);
    u8 col[16];
    RGBA_Make(col, color[0], color[1], color[2], color[3]);
    if (gHud == 0) {
        CHud_Alloc();
    }
    col[3] = CHud_GetAlpha(gHud);
    Font_SetColor(col);
    AsciiToUnicode(gString, gUString);
    if (gHud == 0) {
        CHud_Alloc();
    }
    CHud_SetFont(gHud);
    Font_SetProportional(0);
    f32 rect[4];
    Rect_Set(0.0f, 0.0f, 478.0f, 270.0f, rect);
    s32 w = Font_GetStringWidth(gUString, 0, 0, rect, 1);
    Font_SetProportional(1);
    f32 h1 = Font_GetHeight();
    f32 x = 456.0f;
    f32 y = 100.0f;
    Rect_Set(0.0f, y, x - (f32)(w + 4), h1 + y, rect);
    Font_DrawRect(rect);
    if (gTextObject == NULL) {
        gTextObject = Text_Alloc(AllocMemory(5000));
    }
    u16* str = Text_Get(gTextObject, gDarkel_004B1BF8);
    Font_PrintString(str, 0, 0);
    Font_SetColor(col);
    Font_SetProportional(0);
    f32 h2 = Font_GetHeight();
    Rect_Set(0.0f, y, x, h2 + y, rect);
    Font_DrawRect(rect);
    Font_PrintString(gUString, 0, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/darkel", FUN_002a9bb0);
#endif

#ifdef NON_MATCHING
u16 CDarkel::ReadStatus(void) {
    return CDarkel::Status;
}
#else
u16 DarkelFn_002a9df8(void) {
    return CDarkel_Status;
}
#endif

#ifdef NON_MATCHING
bool CDarkel::FrenzyOnGoing(void) {
    return CDarkel::Status == KILLFRENZY_ONGOING;
}
#else
extern "C" bool CDarkel_FrenzyOnGoing(void) {
    return CDarkel_Status == 1;
}
#endif

void DarkelFn_002a9e20(void) {
    if (CDarkel_Status == 1) {
        CDarkel_Status = 3;
        CPopulation_m_AllRandomPedsThisType = -1;
        gDarkel_004CD4CC = m_snTimeInMilliseconds;
        CDarkel::DealWithWeaponChangeAtEndOfFrenzy();
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CDarkel::RegisterKillByPlayer(CPed* victim, s32 weaponType, s32 headshot) {
    if (CDarkel::Status == KILLFRENZY_ONGOING) {
        if (weaponType == CDarkel::WeaponType ||
            (weaponType == 0x2D && CDarkel::WeaponType == 0x19) ||
            (weaponType == 0x2A && CDarkel::WeaponType == 0x2B) ||
            (weaponType == 0x2B && CDarkel::WeaponType == 0x2A) ||
            (weaponType == 0x12 && CDarkel::WeaponType == 0x20) ||
            (weaponType == 0x21 && CDarkel::WeaponType == 0x11) ||
            (weaponType == 0x0C && CDarkel::WeaponType == 0x0D)) {
            s32 model = victim->m_nModelIndex;
            if (CDarkel::ModelToKill == -1 || model == CDarkel::ModelToKill ||
                model == CDarkel::ModelToKill2 || model == CDarkel::ModelToKill3 ||
                model == CDarkel::ModelToKill4) {
                if (CDarkel::bNeedHeadShot == 0 || headshot != 0) {
                    CDarkel::KillsNeeded--;
                    PlayFrontEndSound(DMAudio, 0x61, 0);
                }
            }
        }
    }
    CStats::PeopleKilledByPlayer++;
    CDarkel::RegisteredKills[victim->m_nModelIndex]++;
    if (!victim->bChrisCriminal) {
        CStats::PedsKilledOfThisType[victim->m_nPedType]++;
    } else {
        CStats::PedsKilledOfThisType[18]++;
    }
    if (headshot != 0) {
        CStats::HeadsPopped++;
    }
    CStats::KillsSinceLastCheckpoint++;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/darkel", FUN_002a9e70);
#endif

#ifdef NON_MATCHING
void CDarkel::RegisterKillNotByPlayer(void) {
    CStats::PeopleKilledByOthers++;
}
#else
void DarkelFn_002aa040(void) {
    gDarkel_004CD454++;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (uses jtbl_004B1C00)
void CDarkel::RegisterCarBlownUpByPlayer(CVehicle* vehicle) {
    if (CDarkel::Status == KILLFRENZY_ONGOING) {
        s32 model = vehicle->m_nModelIndex;
        if (CDarkel::ModelToKill == -2 || model == CDarkel::ModelToKill ||
            model == CDarkel::ModelToKill2 || model == CDarkel::ModelToKill3 ||
            model == CDarkel::ModelToKill4) {
            CDarkel::KillsNeeded--;
            PlayFrontEndSound(DMAudio, 0x62, 0);
        }
    }
    CDarkel::RegisteredKills[vehicle->m_nModelIndex]++;
    switch (vehicle->GetVehicleAppearance()) {
    case VEHICLE_APPEARANCE_CAR:
    case VEHICLE_APPEARANCE_BIKE:
        CStats::CarsExploded++;
        break;
    case VEHICLE_APPEARANCE_HELI:
    case VEHICLE_APPEARANCE_PLANE:
        CStats::HelisDestroyed++;
        break;
    case VEHICLE_APPEARANCE_BOAT:
        CStats::BoatsExploded++;
        break;
    }
}
#else
/* Uses jtbl_004B1C00 in asm/data/rodata.rodata.s */
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/darkel", FUN_002aa058);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CDarkel::StartFrenzyTimed(s32 weaponType, s32 timeLimit) {
    CDarkel::Status = KILLFRENZY_ONGOING;
    CDarkel::KillsNeeded = -1;
    CDarkel::ModelToKill = 0;
    CDarkel::ModelToKill2 = 0;
    CDarkel::ModelToKill3 = 0;
    CDarkel::ModelToKill4 = 0;
    CDarkel::pStartMessage = NULL;
    CDarkel::WeaponType = weaponType;
    if (gTextObject == NULL) {
        gTextObject = Text_Alloc(AllocMemory(5000));
    }
    u16* cmp = Text_Get(gTextObject, gDarkel_004B1C18);
    if (CDarkel::pStartMessage == cmp) {
        CDarkel::bProperKillFrenzy = 1;
        CDarkel::pStartMessage = NULL;
    } else {
        CDarkel::bProperKillFrenzy = 0;
    }
    CDarkel::PreviousTime = timeLimit / 1000;
    CDarkel::bStandardSoundAndMessages = 1;
    CDarkel::TimeOfFrenzyStart = CTimer::GetTimeInMilliseconds();
    CDarkel::bNeedHeadShot = 0;
    gDarkel_004CD314 = 0;
    CDarkel::TimeLimit = timeLimit;
    if (CDarkel::WeaponType < 40) {
        CWeaponInfo* wInfo = GetWeaponInfoForType(CDarkel::WeaponType);
        s32 slot = wInfo->m_nWeaponSlot;
        CDarkel::InterruptedWeaponType = FindPlayerPed()->m_Weapons[slot].m_eWeaponType;
        CDarkel::AmmoInterruptedWeapon = FindPlayerPed()->m_Weapons[slot].m_nAmmoTotal;
        CPed* player = FindPlayerPed();
        CDarkel::InterruptedWeaponSelected = player->m_Weapons[player->m_nActiveWeaponSlot].m_eWeaponType;
        if (CDarkel::InterruptedWeaponType != 0) {
            CWeaponInfo* oldInfo = GetWeaponInfoForType(CDarkel::InterruptedWeaponType);
            s32 mi = oldInfo->m_nModelId;
            CBaseModelInfo* model = (mi < gModelInfoCount) ? gModelInfo[mi] : NULL;
            CBaseModelInfo_AddRef(model);
        }
        FindPlayerPed()->m_nPlayerFlagsD12 |= 8;
        CPed_RemoveWeaponAnims(-1000.0f, FindPlayerPed(), CDarkel::InterruptedWeaponType);
        CPed_GiveWeapon(FindPlayerPed(), CDarkel::WeaponType, 30000, 1);
        CPed_SetCurrentWeapon(FindPlayerPed(), CDarkel::WeaponType);
        CPed_MakeChangesForNewWeapon(FindPlayerPed(), CDarkel::WeaponType);
        if (FindPlayerVehicle() != NULL) {
            CPed_SetWeaponSlot(FindPlayerPed(), FindPlayerPed()->m_nChosenWeapon);
            CPed* p1 = FindPlayerPed();
            CPed* p2 = FindPlayerPed();
            s32 curWep = p2->m_Weapons[p2->m_nActiveWeaponSlot].m_eWeaponType;
            CPed* p3 = FindPlayerPed();
            s32 ammo = p3->m_Weapons[p3->m_nActiveWeaponSlot].m_nAmmoTotal;
            CPed* p4 = FindPlayerPed();
            CWeaponInfo* curInfo = GetWeaponInfoForType(p4->m_Weapons[p4->m_nActiveWeaponSlot].m_eWeaponType);
            s32 clip = curInfo->m_nAmountofAmmunition;
            if (ammo < clip) {
                clip = ammo;
            }
            CPed_SetAmmo(p1, curWep, clip);
            CPed_ClearWeaponTarget(FindPlayerPed(), 0);
        }
    }
    if (CDarkel::bStandardSoundAndMessages != 0) {
        PlayFrontEndSound(DMAudio, 0x5E, 0);
    }
}

void CDarkel::StartFrenzy(s32 weaponType, s32 timeLimit, u16 killsNeeded, s32 model1, u16* text, s32 model2, s32 model3, s32 model4, s32 showMsg, s32 headshotOnly) {
    s32 fixedWeapon = weaponType;
    if (fixedWeapon == 0x2D) {
        fixedWeapon = 0x19;
    } else if (fixedWeapon == 0x2A || fixedWeapon == 0x2B) {
        fixedWeapon = 0;
    }
    CDarkel::Status = KILLFRENZY_ONGOING;
    CDarkel::TotalKillsNeeded = killsNeeded;
    CDarkel::ModelToKill = model1;
    CDarkel::ModelToKill2 = model2;
    CDarkel::ModelToKill3 = model3;
    CDarkel::ModelToKill4 = model4;
    CDarkel::WeaponType = weaponType;
    CDarkel::KillsNeeded = killsNeeded;
    CDarkel::pStartMessage = text;
    if (gTextObject == NULL) {
        gTextObject = Text_Alloc(AllocMemory(5000));
    }
    u16* cmp = Text_Get(gTextObject, gDarkel_004B1C18);
    if (CDarkel::pStartMessage == cmp) {
        CDarkel::bProperKillFrenzy = 1;
        CDarkel::pStartMessage = NULL;
    } else {
        CDarkel::bProperKillFrenzy = 0;
    }
    CDarkel::PreviousTime = timeLimit / 1000;
    CDarkel::bNeedHeadShot = headshotOnly;
    CDarkel::bStandardSoundAndMessages = showMsg;
    CDarkel::TimeOfFrenzyStart = CTimer::GetTimeInMilliseconds();
    CDarkel::TimeLimit = timeLimit;
    if (fixedWeapon < 40) {
        CWeaponInfo* wInfo;
        if (weaponType == 0x2D) {
            wInfo = GetWeaponInfoForType(0x19);
        } else if (weaponType == 0x2A || weaponType == 0x2B) {
            wInfo = GetWeaponInfoForType(0);
        } else {
            wInfo = GetWeaponInfoForType(weaponType);
        }
        s32 slot = wInfo->m_nWeaponSlot;
        CDarkel::InterruptedWeaponType = FindPlayerPed()->m_Weapons[slot].m_eWeaponType;
        CDarkel::AmmoInterruptedWeapon = FindPlayerPed()->m_Weapons[slot].m_nAmmoTotal;
        CPed* player = FindPlayerPed();
        CDarkel::InterruptedWeaponSelected = player->m_Weapons[player->m_nActiveWeaponSlot].m_eWeaponType;
        if (CDarkel::InterruptedWeaponType != 0) {
            CWeaponInfo* oldInfo = GetWeaponInfoForType(CDarkel::InterruptedWeaponType);
            s32 mi = oldInfo->m_nModelId;
            CBaseModelInfo* model = (mi < gModelInfoCount) ? gModelInfo[mi] : NULL;
            CBaseModelInfo_AddRef(model);
        }
        CPed_RemoveWeaponAnims(-1000.0f, FindPlayerPed(), CDarkel::InterruptedWeaponType);
        CPed_GiveWeapon(FindPlayerPed(), fixedWeapon, 30000, 1);
        CPed_SetCurrentWeapon(FindPlayerPed(), fixedWeapon);
        CPed_MakeChangesForNewWeapon(FindPlayerPed(), fixedWeapon);
        if (FindPlayerVehicle() != NULL) {
            CPed_SetWeaponSlot(FindPlayerPed(), FindPlayerPed()->m_nChosenWeapon);
            CPed* p1 = FindPlayerPed();
            CPed* p2 = FindPlayerPed();
            s32 curWep = p2->m_Weapons[p2->m_nActiveWeaponSlot].m_eWeaponType;
            CPed* p3 = FindPlayerPed();
            s32 ammo = p3->m_Weapons[p3->m_nActiveWeaponSlot].m_nAmmoTotal;
            CPed* p4 = FindPlayerPed();
            CWeaponInfo* curInfo = GetWeaponInfoForType(p4->m_Weapons[p4->m_nActiveWeaponSlot].m_eWeaponType);
            s32 clip = curInfo->m_nAmountofAmmunition;
            if (ammo < clip) {
                clip = ammo;
            }
            CPed_SetAmmo(p1, curWep, clip);
            CPed_ClearWeaponTarget(FindPlayerPed(), 0);
        }
    }
    if (CDarkel::bStandardSoundAndMessages != 0) {
        PlayFrontEndSound(DMAudio, 0x5E, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/darkel", FUN_002aa180);
INCLUDE_ASM("asm/nonmatchings/darkel", FUN_002aa4a0);
#endif

#ifdef NON_MATCHING
void CDarkel::ResetModelsKilledByPlayer(void) {
    for (s32 i = 309; i >= 0; i--) {
        CDarkel::RegisteredKills[i] = 0;
    }
}
#else
void DarkelFn_002aa820(void) {
    for (s32 i = 309; i >= 0; i--) {
        gDarkel_00741B98[i] = 0;
    }
}
#endif

#ifdef NON_MATCHING
s16 CDarkel::QueryModelsKilledByPlayer(s32 modelIndex) {
    return CDarkel::RegisteredKills[modelIndex];
}

u8 CDarkel::CalcFade(u32 time, u32 start, u32 end) {
    if (time < start || time > end) {
        return 0;
    }
    if (time < start + 500) {
        return ((time - start) * 255) / 500;
    }
    if (time > end - 500) {
        return ((end - time) * 255) / 500;
    }
    return 255;
}
#else
s16 DarkelFn_002aa850(s32 modelIndex) {
    return gDarkel_00741B98[modelIndex];
}

u8 CDarkel_CalcFade(u32 t, u32 start, u32 end) {
    if (t < start || t > end) {
        return 0;
    }
    if (t < start + 500) {
        return ((t - start) * 255) / 500;
    }
    if (t > end - 500) {
        return ((end - t) * 255) / 500;
    }
    return 255;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CDarkel::DealWithWeaponChangeAtEndOfFrenzy() {
    s32 fixedWeapon = CDarkel::WeaponType;
    if (fixedWeapon == 0x2D) {
        fixedWeapon = 0x19;
    } else if (fixedWeapon == 0x2A || fixedWeapon == 0x2B) {
        fixedWeapon = 0;
    }

    if (fixedWeapon < 40) {
        if (CDarkel::InterruptedWeaponType != 0) {
            CWeaponInfo* interruptedInfo =
                GetWeaponInfoForType(CDarkel::InterruptedWeaponType);
            CBaseModelInfo* model = CModelInfo::GetModelInfo(interruptedInfo->m_nModelId);
            model->RemoveRef();
        }

        CWeaponInfo* frenzyInfo = GetWeaponInfoForType(fixedWeapon);
        s32 slot = frenzyInfo->m_nWeaponSlot;
        CPed* player = FindPlayerPed();
        CPed* playerWeapon = FindPlayerPed();
        CPed_RemoveWeaponModel(player,
            GetWeaponInfoForType(playerWeapon->m_Weapons[slot].m_eWeaponType)->m_nModelId);
        FindPlayerPed()->m_Weapons[slot].m_eWeaponType = 0;
        FindPlayerPed()->m_Weapons[slot].m_nAmmoTotal = 0;
        FindPlayerPed()->m_Weapons[slot].m_nAmmoInClip = 0;
        FindPlayerPed()->m_Weapons[slot].m_eWeaponState = 0;
        CPed_RemoveWeaponAnims(-1000.0f, FindPlayerPed(), fixedWeapon);
        FindPlayerPed()->m_nChosenWeapon =
            (s8)GetWeaponInfoForType(CDarkel::InterruptedWeaponType)->m_nWeaponSlot;
        CPed_GiveWeapon(FindPlayerPed(), CDarkel::InterruptedWeaponType,
            CDarkel::AmmoInterruptedWeapon, 1);
        CPed_SetCurrentWeapon(FindPlayerPed(), CDarkel::InterruptedWeaponSelected);
    }

    if (FindPlayerVehicle() == NULL) {
        CCamera_ResetMode(&TheCamera);
        ClearWeaponChangeState();
        CPed* player = FindPlayerPed();
        CPed_ResetWeaponAnimState(player);
        player = FindPlayerPed();
        player->m_pPointGunAt = NULL;
        player->m_nPrevWeaponSlot = -1;
        CPed* statePlayer = FindPlayerPed();
        if (statePlayer->m_nPedState == 0x0C) {
            CPed_ResetPedState(FindPlayerPed());
        }
    } else {
        CPed* player = FindPlayerPed();
        CPed* playerWeapon = FindPlayerPed();
        s32 curWeapon = playerWeapon->m_Weapons[playerWeapon->m_nActiveWeaponSlot].m_eWeaponType;
        CPed_RemoveWeaponModel(player, GetWeaponInfoForType(curWeapon)->m_nModelId);
        if (FindPlayerPed()->m_Weapons[5].m_eWeaponType == 0) {
            FindPlayerPed()->m_nChosenWeapon = 0;
            CPed* slotPlayer = FindPlayerPed();
            CPed_SetWeaponSlot(slotPlayer, FindPlayerPed()->m_nChosenWeapon);
        } else {
            FindPlayerPed()->m_nChosenWeapon = 5;
            CPed* slotPlayer = FindPlayerPed();
            CPed_SetWeaponSlot(slotPlayer, FindPlayerPed()->m_nChosenWeapon);
        }
        CPed* playerForChanges = FindPlayerPed();
        CPed* activePlayer = FindPlayerPed();
        CPed_MakeChangesForNewWeapon(playerForChanges,
            activePlayer->m_Weapons[activePlayer->m_nActiveWeaponSlot].m_eWeaponType);
        CPed_RemoveDrivebyAnims(FindPlayerPed());
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/darkel", FUN_002aa8f0);
#endif
