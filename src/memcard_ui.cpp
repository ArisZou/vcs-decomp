#include "common.h"

extern "C" {

extern u8  gMemcardSlot __asm__("D_004818AC");
extern s32 gMemcardOpResult __asm__("D_004818B4");
extern s32 gMemcardSlotStatus[] __asm__("D_0070F098");
extern s32 CPad_bInvertLook4Pad __asm__("D_00487A5C");
extern s32 gInvertLookPad2 __asm__("D_00487A58");
extern void* gpMenuPrefs __asm__("D_0048F3D0");
extern u8  gMenuElemTypeInfo __asm__("D_0047A7D0");
extern s32 CMenuManager_m_bWantToLoad __asm__("D_0048A650");
extern s32 gMemcardUIState __asm__("D_0048A674");
extern u8  DMAudio[] __asm__("D_00520D60");

extern const char kMemcardPageYesNoFormat[] __asm__("D_004B59B0");
extern const char kMemcardPageYesNoSaveGame[] __asm__("D_004B59C0");
extern const char kMemcardElemAreSureSaveOverWrite[] __asm__("D_004B59D8");
extern const char kMemcardPageLoadGameSlot[] __asm__("D_004B59F0");
extern const char kMemcardPageLoadNoCard[] __asm__("D_004B5A08");
extern const char kMemcardElemSaveResult[] __asm__("D_004B5A18");
extern const char kMemcardPageDeleteGameSlot[] __asm__("D_004B5A28");
extern const char kMemcardPageDeleteNoCard[] __asm__("D_004B5A40");

void* CMenuManager_GetInstance(void) __asm__("FUN_00471400");
void* CMenuManager_GetFocusPage(void* self) __asm__("FUN_003b5ba8");
void* CMenuManager_FindPage(void* self, const char* name) __asm__("FUN_003b5960");
void  CMenuManager_SwitchToPage(void* self, const char* name) __asm__("FUN_003b5bd8");
void  CMenuManager_RefreshPage(void* self) __asm__("FUN_003b6250");
s32   CMenuManager_CheckSlotStatus(void* self, u8 arg) __asm__("FUN_003b8450");
s32   CMenuManager_CheckCurrentSlot(void* self) __asm__("FUN_003b84a0");
s32   CMenuManager_CheckSlotReady(void* self, u8 arg) __asm__("FUN_003b84f0");
void  CMenuManager_SetSliderValue(void* self, s32 val) __asm__("FUN_003b7898");
s32   StrNCmp(const char* a, const char* b, s32 len) __asm__("FUN_0045d980");
void* MenuPage_FindElement(void* page, void* str) __asm__("FUN_003ce150");
s32   MenuPage_SetElementVisible(void* elem, const char* name, s32 val) __asm__("FUN_003ce068");
void  InitFXString(void* out, const char* lit, void* tmp) __asm__("FUN_00471070");
void  FreeMemory(void* ptr) __asm__("FUN_002bd1a8");
void  StlPoolFree(void* ptr) __asm__("FUN_0046fcf0");
void  MemcardUI_Helper1074A8(void) __asm__("FUN_001074a8");
void  MemcardUI_Helper108678(void) __asm__("FUN_00108678");
void  MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
float MemcardUI_GetSliderPos(void* a, void* b) __asm__("FUN_003157b0");
void* GetPad(s32 idx) __asm__("FUN_002852a8");
void  CPad_SetMode(void* pad, s32 val) __asm__("FUN_002837f0");
void  CPad_StartShake(void* pad, s32 a, s32 b) __asm__("FUN_00283908");
void  MenuPrefs_ResetDefaults(void* obj) __asm__("FUN_002ae8c8");
void  Audio_SetEffectsMasterVolume(void* obj, s32 a) __asm__("FUN_002fa5b0");
void  Audio_SetMusicMasterVolume(void* obj, s32 a) __asm__("FUN_002fa538");
void  MemcardUI_Callback256E60(s32 a, s32 b, s32 c) __asm__("FUN_00256e60");
void  MemcardUI_Callback256C20(s32 a, s32 b, s32 c) __asm__("FUN_00256c20");
void  MemcardUI_Callback257280(s32 a, s32 b, s32 c) __asm__("FUN_00257280");
void  MemcardUI_Callback257620(s32 a, s32 b, s32 c) __asm__("FUN_00257620");
void  MemcardUI_Callback2579A0(s32 a, s32 b, s32 c) __asm__("FUN_002579a0");
void  MemcardUI_Callback257D20(s32 a, s32 b, s32 c) __asm__("FUN_00257d20");
void  MemcardUI_Callback258000(s32 a, s32 b, s32 c) __asm__("FUN_00258000");

s32  MemcardUI_CheckSlot(void) __asm__("FUN_00315f50");
s32  MemcardUI_CheckSlotReady(void) __asm__("FUN_00315fc0");
s32  MemcardUI_ClearWantToLoad(void) __asm__("FUN_00315ff0");
s32  MemcardUI_SetState1(void) __asm__("FUN_00316000");
s32  MemcardUI_SetState2(void) __asm__("FUN_00316010");
s32  MemcardUI_OpenPage(void* self) __asm__("FUN_00316028");
s32  MemcardUI_OnSaveComplete(void) __asm__("FUN_003161c8");
s32  MemcardUI_OnLoadComplete(void) __asm__("FUN_00316298");
void MemcardUI_Cleanup(void) __asm__("FUN_00316368");
s32  MemcardUI_ApplySlider(void* self) __asm__("FUN_00316388");
s32  MemcardUI_ResetOptions(void) __asm__("FUN_003163d8");
bool MemcardUI_TestVibration(void* self) __asm__("FUN_00316490");
s32  MemcardUI_Dispatch256E60A(s32 a, s32 b) __asm__("FUN_003164f0");
s32  MemcardUI_Dispatch256C20(s32 a, s32 b) __asm__("FUN_00316510");
s32  MemcardUI_Dispatch256E60B(s32 a, s32 b) __asm__("FUN_00316530");
s32  MemcardUI_Dispatch257280A(s32 a, s32 b) __asm__("FUN_00316550");
s32  MemcardUI_Dispatch257280B(s32 a, s32 b) __asm__("FUN_00316570");
s32  MemcardUI_Dispatch257620(s32 a, s32 b) __asm__("FUN_00316590");
s32  MemcardUI_Dispatch257D20(s32 a, s32 b) __asm__("FUN_003165b0");
s32  MemcardUI_Dispatch2579A0(s32 a, s32 b) __asm__("FUN_003165d0");
s32  MemcardUI_Dispatch258000(s32 a, s32 b) __asm__("FUN_003165f0");

typedef s32 (*DynCastFn)(void*, void*);

s32 MemcardUI_CheckSlot(void) {
    const char** cur = (const char**)CMenuManager_GetFocusPage(CMenuManager_GetInstance());
    if (StrNCmp(*cur, kMemcardPageYesNoFormat, 0xC) == 0) {
        return CMenuManager_CheckCurrentSlot(CMenuManager_GetInstance());
    }
    return CMenuManager_CheckSlotStatus(CMenuManager_GetInstance(), gMemcardSlot);
}

s32 MemcardUI_CheckSlotReady(void) {
    return CMenuManager_CheckSlotReady(CMenuManager_GetInstance(), gMemcardSlot);
}

s32 MemcardUI_ClearWantToLoad(void) {
    CMenuManager_m_bWantToLoad = 0;
    return 1;
}

s32 MemcardUI_SetState1(void) {
    gMemcardUIState = 1;
    return 1;
}

s32 MemcardUI_SetState2(void) {
    gMemcardUIState = 2;
    return 1;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (CSE/reload scheduling diff only)
s32 MemcardUI_OpenPage(void* self) {
    s32 str[4];
    u8 tmp[16];

    if (StrNCmp(*(const char**)((u8*)self + 4), kMemcardPageYesNoSaveGame, 0x14) == 0) {
        InitFXString(str, kMemcardElemAreSureSaveOverWrite, tmp);
        void* page = CMenuManager_FindPage(CMenuManager_GetInstance(), kMemcardPageYesNoSaveGame);
        void* elem = MenuPage_FindElement(page, str);
        bool isEnabled;
        if (gMemcardSlotStatus[gMemcardSlot] == 1) {
            isEnabled = false;
        } else {
            isEnabled = gMemcardSlotStatus[gMemcardSlot] != 2;
        }
        void* c = (elem != NULL && ((DynCastFn*)(*(void**)((u8*)elem + 0x28)))[3](elem, &gMenuElemTypeInfo) != 0) ? elem : NULL;
        *(u8*)((u8*)c + 0xED) = isEnabled;
        CMenuManager_SwitchToPage(CMenuManager_GetInstance(), *(const char**)((u8*)self + 4));
        if (str[0] != 0) {
            if ((u32)(str[3] - str[0]) < 0x101) {
                StlPoolFree((void*)str[0]);
            } else {
                FreeMemory((void*)str[0]);
            }
        }
        return 1;
    }

    if (gMemcardSlotStatus[gMemcardSlot] == 1 || gMemcardSlotStatus[gMemcardSlot] == 2) {
        return 0;
    }
    CMenuManager_SwitchToPage(CMenuManager_GetInstance(), *(const char**)((u8*)self + 4));
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/memcard_ui", FUN_00316028);
#endif

s32 MemcardUI_OnSaveComplete(void) {
    MemcardUI_Helper1074A8();
    if (gMemcardOpResult == 0) {
        CMenuManager_SwitchToPage(CMenuManager_GetInstance(), kMemcardPageLoadGameSlot);
        CMenuManager_RefreshPage(CMenuManager_GetInstance());
    } else {
        CMenuManager_SwitchToPage(CMenuManager_GetInstance(), kMemcardPageLoadNoCard);
        CMenuManager_RefreshPage(CMenuManager_GetInstance());
        void* u = CMenuManager_GetFocusPage(CMenuManager_GetInstance());
        if (gMemcardOpResult == 1) {
            MenuPage_SetElementVisible(u, kMemcardElemSaveResult, 1);
        } else {
            MenuPage_SetElementVisible(u, kMemcardElemSaveResult, 0);
        }
    }
    return 1;
}

s32 MemcardUI_OnLoadComplete(void) {
    MemcardUI_Helper1074A8();
    if (gMemcardOpResult == 0) {
        CMenuManager_SwitchToPage(CMenuManager_GetInstance(), kMemcardPageDeleteGameSlot);
        CMenuManager_RefreshPage(CMenuManager_GetInstance());
    } else {
        CMenuManager_SwitchToPage(CMenuManager_GetInstance(), kMemcardPageDeleteNoCard);
        CMenuManager_RefreshPage(CMenuManager_GetInstance());
        void* u = CMenuManager_GetFocusPage(CMenuManager_GetInstance());
        if (gMemcardOpResult == 1) {
            MenuPage_SetElementVisible(u, kMemcardElemSaveResult, 1);
        } else {
            MenuPage_SetElementVisible(u, kMemcardElemSaveResult, 0);
        }
    }
    return 1;
}

void MemcardUI_Cleanup(void) {
    MemcardUI_Helper108678();
}

s32 MemcardUI_ApplySlider(void* self) {
    void* mgr = CMenuManager_GetInstance();
    CMenuManager_SetSliderValue(mgr, (s32)MemcardUI_GetSliderPos(self, (u8*)self + 4));
    return 1;
}

s32 MemcardUI_ResetOptions(void) {
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    MenuPrefs_ResetDefaults(gpMenuPrefs);
    Audio_SetEffectsMasterVolume(DMAudio, 0x50);
    Audio_SetMusicMasterVolume(DMAudio, 0x70);
    s32 i = 0;
    do {
        void* pad = GetPad(i);
        CPad_SetMode(pad, 1);
        void* pad2 = GetPad(i);
        i++;
        *(u16*)((u8*)pad2 + 0x92) = 2;
        CPad_bInvertLook4Pad = 0;
    } while (i < 2);
    gInvertLookPad2 = 0;
    return 1;
}

bool MemcardUI_TestVibration(void* self) {
    void* page = CMenuManager_GetFocusPage(CMenuManager_GetInstance());
    void* elem = MenuPage_FindElement(page, (u8*)self + 4);
    if (elem != NULL) {
        void* pad = GetPad(0);
        CPad_StartShake(pad, 0x400, 0x80);
        return 1;
    }
    return 0;
}

s32 MemcardUI_Dispatch256E60A(s32 a, s32 b) {
    MemcardUI_Callback256E60(a, b, a + 0x10);
    return 0;
}

s32 MemcardUI_Dispatch256C20(s32 a, s32 b) {
    MemcardUI_Callback256C20(a, b, a + 0x10);
    return 0;
}

s32 MemcardUI_Dispatch256E60B(s32 a, s32 b) {
    MemcardUI_Callback256E60(a, b, a + 0x10);
    return 0;
}

s32 MemcardUI_Dispatch257280A(s32 a, s32 b) {
    MemcardUI_Callback257280(a, b, a + 0x10);
    return 0;
}

s32 MemcardUI_Dispatch257280B(s32 a, s32 b) {
    MemcardUI_Callback257280(a, b, a + 0x10);
    return 0;
}

s32 MemcardUI_Dispatch257620(s32 a, s32 b) {
    MemcardUI_Callback257620(a, b, a + 0x10);
    return 0;
}

s32 MemcardUI_Dispatch257D20(s32 a, s32 b) {
    MemcardUI_Callback257D20(a, b, a + 0x10);
    return 0;
}

s32 MemcardUI_Dispatch2579A0(s32 a, s32 b) {
    MemcardUI_Callback2579A0(a, b, a + 0x10);
    return 0;
}

s32 MemcardUI_Dispatch258000(s32 a, s32 b) {
    MemcardUI_Callback258000(a, b, a + 0x10);
    return 0;
}

} // extern "C"
