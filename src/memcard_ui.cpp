#include "common.h"

extern "C" {

extern u8  D_004818AC;
extern s32 D_004818B4;
extern s32 D_0070F098[];
extern s32 CPad_bInvertLook4Pad __asm__("D_00487A5C");
extern s32 D_00487A58;
extern void* gpMenuPrefs __asm__("D_0048F3D0");
extern u8  D_0047A7D0;
extern s32 CMenuManager_m_bWantToLoad __asm__("D_0048A650");
extern s32 D_0048A674;
extern u8  DMAudio[] __asm__("D_00520D60");

extern const char D_004B59B0[];
extern const char D_004B59C0[];
extern const char D_004B59D8[];
extern const char D_004B59F0[];
extern const char D_004B5A08[];
extern const char D_004B5A18[];
extern const char D_004B5A28[];
extern const char D_004B5A40[];

void* CMenuManager_GetInstance(void) __asm__("FUN_00471400");
void* CMenuManager_GetFocusPage(void* self) __asm__("FUN_003b5ba8");
void* FUN_003b5960(void* self, const char* name);
void  FUN_003b5bd8(void* self, const char* name);
void  FUN_003b6250(void* self);
s32   FUN_003b8450(void* self, u8 arg);
s32   FUN_003b84a0(void* self);
s32   FUN_003b84f0(void* self, u8 arg);
void  FUN_003b7898(void* self, s32 val);
s32   FUN_0045d980(const char* a, const char* b, s32 len);
void* FUN_003ce150(void* page, void* str);
s32   FUN_003ce068(void* elem, const char* name, s32 val);
void  InitFXString(void* out, const char* lit, void* tmp) __asm__("FUN_00471070");
void  FreeMemory(void* ptr) __asm__("FUN_002bd1a8");
void  StlPoolFree(void* ptr) __asm__("FUN_0046fcf0");
void  FUN_001074a8(void);
void  FUN_00108678(void);
void  MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
float FUN_003157b0(void* a, void* b);
void* GetPad(s32 idx) __asm__("FUN_002852a8");
void  FUN_002837f0(void* pad, s32 val);
void  CPad_StartShake(void* pad, s32 a, s32 b) __asm__("FUN_00283908");
void  FUN_002ae8c8(void* obj);
void  FUN_002fa5b0(void* obj, s32 a);
void  FUN_002fa538(void* obj, s32 a);
void  FUN_00256e60(s32 a, s32 b, s32 c);
void  FUN_00256c20(s32 a, s32 b, s32 c);
void  FUN_00257280(s32 a, s32 b, s32 c);
void  FUN_00257620(s32 a, s32 b, s32 c);
void  FUN_002579a0(s32 a, s32 b, s32 c);
void  FUN_00257d20(s32 a, s32 b, s32 c);
void  FUN_00258000(s32 a, s32 b, s32 c);

typedef s32 (*DynCastFn)(void*, void*);

s32 FUN_00315f50(void) {
    const char** cur = (const char**)CMenuManager_GetFocusPage(CMenuManager_GetInstance());
    if (FUN_0045d980(*cur, D_004B59B0, 0xC) == 0) {
        return FUN_003b84a0(CMenuManager_GetInstance());
    }
    return FUN_003b8450(CMenuManager_GetInstance(), D_004818AC);
}

s32 FUN_00315fc0(void) {
    return FUN_003b84f0(CMenuManager_GetInstance(), D_004818AC);
}

s32 FUN_00315ff0(void) {
    CMenuManager_m_bWantToLoad = 0;
    return 1;
}

s32 FUN_00316000(void) {
    D_0048A674 = 1;
    return 1;
}

s32 FUN_00316010(void) {
    D_0048A674 = 2;
    return 1;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (CSE/reload scheduling diff only)
s32 FUN_00316028(void* param_1) {
    s32 str[4];
    u8 tmp[16];

    if (FUN_0045d980(*(const char**)((u8*)param_1 + 4), D_004B59C0, 0x14) == 0) {
        InitFXString(str, D_004B59D8, tmp);
        void* page = FUN_003b5960(CMenuManager_GetInstance(), D_004B59C0);
        void* elem = FUN_003ce150(page, str);
        bool bVar4;
        if (D_0070F098[D_004818AC] == 1) {
            bVar4 = false;
        } else {
            bVar4 = D_0070F098[D_004818AC] != 2;
        }
        void* c = (elem != NULL && ((DynCastFn*)(*(void**)((u8*)elem + 0x28)))[3](elem, &D_0047A7D0) != 0) ? elem : NULL;
        *(u8*)((u8*)c + 0xED) = bVar4;
        FUN_003b5bd8(CMenuManager_GetInstance(), *(const char**)((u8*)param_1 + 4));
        if (str[0] != 0) {
            if ((u32)(str[3] - str[0]) < 0x101) {
                StlPoolFree((void*)str[0]);
            } else {
                FreeMemory((void*)str[0]);
            }
        }
        return 1;
    }

    if (D_0070F098[D_004818AC] == 1 || D_0070F098[D_004818AC] == 2) {
        return 0;
    }
    FUN_003b5bd8(CMenuManager_GetInstance(), *(const char**)((u8*)param_1 + 4));
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/memcard_ui", FUN_00316028);
#endif

s32 FUN_003161c8(void) {
    FUN_001074a8();
    if (D_004818B4 == 0) {
        FUN_003b5bd8(CMenuManager_GetInstance(), D_004B59F0);
        FUN_003b6250(CMenuManager_GetInstance());
    } else {
        FUN_003b5bd8(CMenuManager_GetInstance(), D_004B5A08);
        FUN_003b6250(CMenuManager_GetInstance());
        void* u = CMenuManager_GetFocusPage(CMenuManager_GetInstance());
        if (D_004818B4 == 1) {
            FUN_003ce068(u, D_004B5A18, 1);
        } else {
            FUN_003ce068(u, D_004B5A18, 0);
        }
    }
    return 1;
}

s32 FUN_00316298(void) {
    FUN_001074a8();
    if (D_004818B4 == 0) {
        FUN_003b5bd8(CMenuManager_GetInstance(), D_004B5A28);
        FUN_003b6250(CMenuManager_GetInstance());
    } else {
        FUN_003b5bd8(CMenuManager_GetInstance(), D_004B5A40);
        FUN_003b6250(CMenuManager_GetInstance());
        void* u = CMenuManager_GetFocusPage(CMenuManager_GetInstance());
        if (D_004818B4 == 1) {
            FUN_003ce068(u, D_004B5A18, 1);
        } else {
            FUN_003ce068(u, D_004B5A18, 0);
        }
    }
    return 1;
}

void FUN_00316368(void) {
    FUN_00108678();
}

s32 FUN_00316388(void* self) {
    void* mgr = CMenuManager_GetInstance();
    FUN_003b7898(mgr, (s32)FUN_003157b0(self, (u8*)self + 4));
    return 1;
}

s32 FUN_003163d8(void) {
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    FUN_002ae8c8(gpMenuPrefs);
    FUN_002fa5b0(DMAudio, 0x50);
    FUN_002fa538(DMAudio, 0x70);
    s32 i = 0;
    do {
        void* pad = GetPad(i);
        FUN_002837f0(pad, 1);
        void* pad2 = GetPad(i);
        i++;
        *(u16*)((u8*)pad2 + 0x92) = 2;
        CPad_bInvertLook4Pad = 0;
    } while (i < 2);
    D_00487A58 = 0;
    return 1;
}

bool FUN_00316490(void* param_1) {
    void* page = CMenuManager_GetFocusPage(CMenuManager_GetInstance());
    void* elem = FUN_003ce150(page, (u8*)param_1 + 4);
    if (elem != NULL) {
        void* pad = GetPad(0);
        CPad_StartShake(pad, 0x400, 0x80);
        return 1;
    }
    return 0;
}

s32 FUN_003164f0(s32 a, s32 b) {
    FUN_00256e60(a, b, a + 0x10);
    return 0;
}

s32 FUN_00316510(s32 a, s32 b) {
    FUN_00256c20(a, b, a + 0x10);
    return 0;
}

s32 FUN_00316530(s32 a, s32 b) {
    FUN_00256e60(a, b, a + 0x10);
    return 0;
}

s32 FUN_00316550(s32 a, s32 b) {
    FUN_00257280(a, b, a + 0x10);
    return 0;
}

s32 FUN_00316570(s32 a, s32 b) {
    FUN_00257280(a, b, a + 0x10);
    return 0;
}

s32 FUN_00316590(s32 a, s32 b) {
    FUN_00257620(a, b, a + 0x10);
    return 0;
}

s32 FUN_003165b0(s32 a, s32 b) {
    FUN_00257d20(a, b, a + 0x10);
    return 0;
}

s32 FUN_003165d0(s32 a, s32 b) {
    FUN_002579a0(a, b, a + 0x10);
    return 0;
}

s32 FUN_003165f0(s32 a, s32 b) {
    FUN_00258000(a, b, a + 0x10);
    return 0;
}

} // extern "C"
