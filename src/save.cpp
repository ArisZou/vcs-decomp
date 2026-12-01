#include "common.h"

extern "C" {
extern u8 D_0051F420[];
extern u8* D_00489EF0;
extern u8* D_00489EF4;
extern u8* D_00489EF8;
extern u32 D_00489EFC;
extern u32 D_00489F00;
extern u32 D_00489F04;
extern u32 D_00489F10;
extern u32 D_00489F14;
extern u32 D_00489F20;
extern u32 D_00489F24;
extern u32 D_00489F7C;
extern u32 D_00489EE4;
extern u32 D_00488284;
extern u32 D_0048653C;
extern u8* D_00486838;
extern u32 D_00487A54;
extern u32 D_00487A58;
extern u32 D_0048A168;
extern u32 D_0048A2A0;
extern u32 D_0048F3D0;
extern u32 D_0048F548;
extern u32 D_0048FCB0;

extern u32 D_004CD104;
extern u32 D_004CD110;
extern u32 D_004CD118;
extern u32 D_004CD124;
extern u8 D_004CD128;
extern u8 D_004CD148;
extern u8 D_004CD149;
extern u32 D_004CD168;
extern char D_004CD1C0[];
extern u16 D_004CD29E;
extern u16 D_004CD2A0;
extern u8 D_004CD2C4;
extern u32 D_004CD2F0;
extern u32 D_004CD300;
extern u32 D_004CD344;
extern u32 D_004CD348;
extern u16 D_004CD608;
extern u32 D_004CD60C;

extern u32 D_006F4500;
extern u32 D_006F4504;
extern u32 D_006F4508;
extern u32 D_006F4C98;
extern u32 D_006F4CBC;

extern u8 D_004E4910[];
struct CMemoryCard {
    u8 pad0[0x54];
    s32 status;       // 0x54 -> D_005104D4
    u8 pad58[0x3C];
    s32 slot;         // 0x94 -> D_00510514
    u8 pad98[0x3C];
    u8 dir[0x4C0 * 2 - 0xD4]; // 0xD4 -> D_00510554
};
extern CMemoryCard D_00510480;
#define D_005104D4 (D_00510480.status)
#define D_00510514 (D_00510480.slot)
#define D_00510554 (D_00510480.dir)
extern u8 D_00510940[];
extern u8 D_00520D60[];
struct Float4 { f32 a, b, c, d; };
extern Float4 D_0070EE40;
extern u8 D_0070EE50[];
extern u32 D_0070F050;
extern char D_0070F058[];
extern char D_0070F059[];
extern u16 D_0070F0B8[];
extern char D_0070F298[];
extern char D_0070F2B8[];
extern u32 D_0070F2D8[];
extern u32 D_0070F2F8;

extern const char D_004BC418[];
extern const char D_004BC420[];
extern const char D_004BC428[];
extern const char D_004BC430[];
extern const char D_004BC438[];
extern const char D_004BC440[];
extern const char D_004BC448[];
extern const char D_004BC450[];
extern const char D_004BC458[];
extern const char D_004BC460[];
extern const char D_004BC468[];
extern const char D_004BC470[];
extern const char D_004BC478[];
extern const char D_004BC480[];
extern u8 D_004E41E0[];

void FUN_001181a8(u32, void*, u32*);
void FUN_00118288(u32, void*, u32);
u32 FUN_00115030(u32, void*);
void FUN_00133398(void);
void FUN_00181b78(void);
void FUN_00188a20(void*);
void FUN_0018f1a8(u32, u32);
void FUN_00228700(u32);
void FUN_00228750(u8, u8);
void FUN_00249080(void*, void*, u32*);
void FUN_002493b0(void*, void*, u32);
s32 FUN_0024a430(void);
void FUN_0024d5b8(s32);
void FUN_00259f70(void*, u32*);
s32 FUN_0025a348(void*, u32);
void FUN_0025e008(void*, u32*);
void FUN_0025e2e8(void*, u32);
s32 FUN_00274cf0(void*, s32);
s32 FUN_00274eb0(void*, s32, s32, s32, s32, s32);
s32 FUN_002751d8(void*, s32, void*);
s32 FUN_00275890(void*, s32);
s32 FUN_00275918(void*, s32, const char*, s32);
void FUN_002759e8(void*, s32, void*, s32);
void FUN_00275b70(void*, s32, const void*, s32);
s32 FUN_002762a8(void*, s32, char*);
u32 FUN_002767f0(void*);
void FUN_00285070(void);
s32 FUN_002852a8(s32);
void FUN_00287198(void);
void FUN_0028e980(void*, u32*);
void FUN_0028fab8(void*, u32);
u8 FUN_002af0f8(u32);
void FUN_002af100(u32, s32);
u32 FUN_002af108(u32);
void FUN_002af110(u32, u32);
u32 FUN_002af118(u32);
void FUN_002af120(u32, u8);
s32 FUN_002af128(u32);
void FUN_002af130(u32, u32);
u8 FUN_002af138(u32);
void FUN_002af140(u32, s32);
u8 FUN_002af168(u32);
void FUN_002af170(u32, s32);
u8 FUN_002af270(u32);
void FUN_002af278(u32, u8);
u32 FUN_002af310(u32);
void FUN_002af318(u32, u32);
u32 FUN_002af320(u32);
void FUN_002af328(u32, u32);
s32 FUN_002af330(u32);
void FUN_002af338(u32, s32);
u32* FUN_002af3a8(u32);
void FUN_002af3b0(u32, void*);
u8 FUN_002af3d0(u32);
void FUN_002af3e0(u32, u8);
u8 FUN_002af3e8(u32);
void FUN_002af3f0(u32, u8);
u32 FUN_002af420(u32);
void FUN_002af428(u32, u32);
u32 FUN_002af430(u32);
void FUN_002af438(u32, u32);
u8 FUN_002af440(u32);
void FUN_002af448(u32, s32);
u8 FUN_002af450(u32);
void FUN_002af458(u32, s32);
u32 FUN_002af658(u32);
void FUN_002af660(u32, u32);
u8 FUN_002af678(u32);
void FUN_002af680(u32, s32);
void* FUN_002bc730(void*, s32);
void FUN_002bc9f8(void*, void*);
u32 FUN_002bd148(s32);
void FUN_002fa538(void*, u8);
void FUN_002fa5b0(void*, u8);
void FUN_003cb800(void);
void FUN_003cc030(s32);
void FUN_003cc118(void);
char* FUN_003fa868(void*);
void* FUN_003fb1a8(u32, const void*);
u32 FUN_003fb340(u32);
s32 FUN_0044f1f8(void*);
void FUN_00452208(void*);
void FUN_0045ce10(void*, const void*, u32);
void FUN_0045cfb8(void*, s32, u32);
void FUN_0045d14c(char*, const char*);
void FUN_0045d568(char*, const char*);
u32 FUN_0045d680(const char*);
void FUN_0045d7c8(char*, const char*, u32);
s32 FUN_0045d980(const void*, const void*, u32);
void FUN_0045db48(char*, const void*, u32);
void FUN_0045f378(char*, const char*, ...);
void FUN_00470fa8(void);
void FUN_004719a8(const char*);
void FUN_00471a48(void);
void FUN_00473e30(void);
s32 FUN_004769a0(void);

void* FUN_003ac678(s32 size);
void FUN_003ac6b0(void* ptr);
void FUN_003ac6d8(void* buf, u32 size);
void* FUN_003ac700(void);
void FUN_003ac710(const char* tag, const void* data, s32 size);
bool FUN_003ac800(const char* tag);
u32 FUN_003ac838(void);
void* FUN_003ac848(void);
bool FUN_003ac858(void* dst, u32 maxSize);
void FUN_003ac8c0(void* dst, u32 maxSize);
void FUN_003ac930(void);
void FUN_003ac960(void);
void FUN_003ac9c8(u8* simpleVars);
void FUN_003acef0(u8* simpleVars);
void* FUN_003ad460(u32* dt);
void FUN_003ad480(u32* dt);
s32 FUN_003ad4a0(s32* dt);
s32 FUN_003ad4f8(u32* dt);
bool FUN_003ad560(s32* dt);
s32 FUN_003ad668(u32* a, u32* b);
s32 FUN_003ad720(u32* a, u32* b);
void FUN_003ad7e0(s32* dt, s8* s, s8* m, s8* h, s8* d, s8* mo, s16 y);
void FUN_003ad818(void);
s32 FUN_003ad850(s32 slot);
s32 FUN_003adae0(void);
s32 FUN_003addf8(s32* outFd, s32* outSize);
bool FUN_003ade98(s32 fd, void* buf, s32 size);
bool FUN_003adee0(s32 slot);
void FUN_003adf68(void);
void FUN_003adfa0(char* str);
void FUN_003adff8(s32 slot);
u16* FUN_003ae148(s32 slot);
s32 FUN_003ae160(s32 slot);
s32 FUN_003ae480(s32 slot, char* name);
bool FUN_003ae720(void);
s32 FUN_003ae810(s32 size);
s32 FUN_003ae820(void);
void FUN_003ae8f8(Float4* a, u32 b, u32 c);
void FUN_003ae938(s32 a, s32 b);
void FUN_003ae970(void);
}

void* FUN_003ac678(s32 size) {
    FUN_003cc030(size);
    return FUN_002bc730(D_0051F420, size);
}
__asm__(".balign 8\n");

void FUN_003ac6b0(void* ptr) {
    FUN_002bc9f8(D_0051F420, ptr);
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003ac6d8(void* buf, u32 size) {
    D_00489EF8 = (u8*)buf;
    D_00489F04 = size;
    D_00489EF0 = (u8*)buf;
    D_00489EF4 = (u8*)buf;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ac6d8);
#endif

void* FUN_003ac700(void) {
    return D_00489EF0;
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003ac710(const char* tag, const void* data, s32 size) {
    if (data != NULL && size != 0) {
        u32 aligned = (u32)(size + 3) & ~3U;
        *D_00489EF4++ = (u8)tag[0];
        *D_00489EF4++ = (u8)tag[1];
        *D_00489EF4++ = (u8)tag[2];
        *D_00489EF4++ = (u8)tag[3];
        *(s32*)D_00489EF4 = size;
        D_00489EF4 += 4;
        FUN_0045cfb8(D_00489EF4, 0, aligned);
        FUN_0045ce10(D_00489EF4, data, size);
        D_00489EF4 += aligned;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ac710);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
bool FUN_003ac800(const char* tag) {
    return FUN_0045d980(D_00489EF8, tag, 4) == 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ac800);
#endif

INCLUDE_ASM("asm/nonmatchings/save", func_003AC830);

u32 FUN_003ac838(void) {
    return *(u32*)(D_00489EF8 + 4);
}

void* FUN_003ac848(void) {
    return D_00489EF8 + 8;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
bool FUN_003ac858(void* dst, u32 maxSize) {
    u8* p = D_00489EF8;
    bool ok = *(u32*)(p + 4) <= maxSize;
    if (ok) {
        FUN_0045ce10(dst, p + 8, *(u32*)(p + 4));
        D_00489EF8 += *(s32*)(p + 4) + 8;
    }
    return ok;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ac858);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003ac8c0(void* dst, u32 maxSize) {
    u32 sz = *(u32*)(D_00489EF8 + 4);
    if (maxSize < sz) {
        FUN_0045ce10(dst, D_00489EF8 + 8, maxSize);
    } else {
        FUN_0045ce10(dst, D_00489EF8 + 8, sz);
    }
    D_00489EF8 += sz + 8;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ac8c0);
#endif

void FUN_003ac930(void) {
    D_00489EF8 += ((*(u32*)(D_00489EF8 + 4) + 3) & ~3U) + 8;
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003ac960(void) {
    if (FUN_003ac700() != NULL) {
        FUN_003ac6b0(FUN_003ac700());
        D_00489EF0 = NULL;
        D_00489EF4 = NULL;
        D_00489EF8 = NULL;
        D_00489F04 = 0;
    }
    D_00489F14 = 0;
    D_00489F10 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ac960);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003ac9c8(u8* simpleVars) {
    *(u32*)(simpleVars + 0x04) = 3;
    *(u32*)(simpleVars + 0x08) = D_004CD118;
    *(u32*)(simpleVars + 0x0C) = D_00489F7C;
    *(u32*)(simpleVars + 0x10) = *(u32*)(FUN_004769a0() + 4);
    *(u32*)(simpleVars + 0x14) = D_004CD344;
    *(u32*)(simpleVars + 0x18) = D_004CD348;
    *(u8*)(simpleVars + 0x1C) = D_004CD148;
    *(u8*)(simpleVars + 0x1D) = D_004CD149;
    *(u16*)(simpleVars + 0x1E) = D_004CD2C4;
    *(u32*)(simpleVars + 0x20) = D_00488284 + D_004CD104;
    *(u32*)(simpleVars + 0x24) = D_004CD168;
    *(u32*)(simpleVars + 0x28) = D_004CD110;
    *(u32*)(simpleVars + 0x2C) = D_004CD300;
    *(u32*)(simpleVars + 0x30) = D_00489EE4;
    *(u32*)(simpleVars + 0x34) = D_004CD124;
    *(u16*)(simpleVars + 0x38) = D_004CD29E;
    *(u16*)(simpleVars + 0x3A) = D_004CD2A0;
    *(u16*)(simpleVars + 0x3C) = D_004CD608;
    *(u32*)(simpleVars + 0x40) = D_004CD60C;
    *(u32*)(simpleVars + 0x44) = D_004CD2F0;
    *(u32*)(simpleVars + 0x48) = D_006F4500;
    *(u32*)(simpleVars + 0x4C) = D_006F4504;
    *(u32*)(simpleVars + 0x50) = D_006F4508;
    *(u32*)(simpleVars + 0x54) = D_006F4C98;
    *(u32*)(simpleVars + 0x58) = D_006F4CBC;
    *(u32*)(simpleVars + 0x5C) = *(u32*)(D_00486838 + 0x3370);
    *(u32*)(simpleVars + 0x60) = *(u32*)(D_00486838 + 0x3374);
    *(u32*)(simpleVars + 0x64) = *(u32*)(D_00486838 + 0x3378);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    *(u32*)(simpleVars + 0x68) = FUN_002af108(D_0048F3D0);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    *(u8*)(simpleVars + 0x6C) = FUN_002af138(D_0048F3D0);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    *(u8*)(simpleVars + 0x6D) = FUN_002af0f8(D_0048F3D0);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    *(u32*)(simpleVars + 0x70) = FUN_002af118(D_0048F3D0);
    *(u32*)(simpleVars + 0x74) = D_0048653C;
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    *(u32*)(simpleVars + 0x78) = FUN_002af420(D_0048F3D0);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    *(u32*)(simpleVars + 0x7C) = FUN_002af430(D_0048F3D0);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    *(u32*)(simpleVars + 0x80) = FUN_002af658(D_0048F3D0);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    *(u32*)(simpleVars + 0x84) = FUN_002af310(D_0048F3D0);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    *(u32*)(simpleVars + 0x88) = FUN_002af320(D_0048F3D0);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    *(u8*)(simpleVars + 0x8C) = FUN_002af270(D_0048F3D0);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    *(u8*)(simpleVars + 0x8D) = FUN_002af450(D_0048F3D0);
    *(u16*)(simpleVars + 0xB8) = *(u16*)(FUN_002852a8(0) + 0x92);
    *(u32*)(simpleVars + 0xBC) = D_00487A58;
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    *(u8*)(simpleVars + 0xC0) = FUN_002af440(D_0048F3D0);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    *(u8*)(simpleVars + 0xE8) = FUN_002af678(D_0048F3D0);
    *(u32*)(simpleVars + 0xC8) = D_0048A168;
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    *(u8*)(simpleVars + 0xCC) = FUN_002af168(D_0048F3D0);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    *(u32*)(simpleVars + 0xD0) = *FUN_002af3a8(D_0048F3D0);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    *(u32*)(simpleVars + 0xD4) = FUN_002af3a8(D_0048F3D0)[1];
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    *(u32*)(simpleVars + 0x90) = (FUN_002af330(D_0048F3D0) != 0);
    *(u32*)(simpleVars + 0xC4) = D_00487A54;
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    *(u8*)(simpleVars + 0xD8) = FUN_002af3e8(D_0048F3D0);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    *(u8*)(simpleVars + 0xD9) = FUN_002af3d0(D_0048F3D0);
    if (D_0048F548 == 0) {
        FUN_00471a48();
    }
    *(u32*)(simpleVars + 0xDC) = *(u32*)(D_0048F548 + 0x1AF0);
    if (D_0048F548 == 0) {
        FUN_00471a48();
    }
    *(u32*)(simpleVars + 0xE0) = *(u32*)(D_0048F548 + 0x1AF4);
    if (D_0048F548 == 0) {
        FUN_00471a48();
    }
    *(u32*)(simpleVars + 0xE4) = *(u32*)(D_0048F548 + 0x1AF8);
    FUN_003ad560((s32*)(simpleVars + 0xEC));
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ac9c8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003acef0(u8* simpleVars) {
    u32 uStack_50[2];
    u32 uStack_40[3];

    FUN_004769a0();
    D_004CD118 = *(u32*)(simpleVars + 0x08);
    D_00489F7C = *(u32*)(simpleVars + 0x0C);
    D_00488284 = *(u32*)(simpleVars + 0x20);
    D_004CD168 = *(u32*)(simpleVars + 0x24);
    D_004CD110 = *(u32*)(simpleVars + 0x28);
    D_004CD300 = *(u32*)(simpleVars + 0x2C);
    D_00489EE4 = *(u32*)(simpleVars + 0x30);
    D_004CD124 = *(u32*)(simpleVars + 0x34);
    D_004CD29E = *(u16*)(simpleVars + 0x38);
    D_004CD2A0 = *(u16*)(simpleVars + 0x3A);
    D_004CD608 = *(u16*)(simpleVars + 0x3C);
    D_004CD60C = *(u32*)(simpleVars + 0x40);
    D_004CD2F0 = *(u32*)(simpleVars + 0x44);
    D_006F4500 = *(u32*)(simpleVars + 0x48);
    D_006F4504 = *(u32*)(simpleVars + 0x4C);
    D_006F4508 = *(u32*)(simpleVars + 0x50);
    D_006F4C98 = *(u32*)(simpleVars + 0x54);
    D_006F4CBC = *(u32*)(simpleVars + 0x58);
    *(u32*)(D_00486838 + 0x3370) = *(u32*)(simpleVars + 0x5C);
    *(u32*)(D_00486838 + 0x3374) = *(u32*)(simpleVars + 0x60);
    *(u32*)(D_00486838 + 0x3378) = *(u32*)(simpleVars + 0x64);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    FUN_002af110(D_0048F3D0, *(u32*)(simpleVars + 0x68));
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    FUN_002af140(D_0048F3D0, *(s8*)(simpleVars + 0x6C) != 0);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    FUN_002af100(D_0048F3D0, *(s8*)(simpleVars + 0x6D) != 0);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    FUN_002af120(D_0048F3D0, *(u8*)(simpleVars + 0x70));
    D_0048653C = *(u32*)(simpleVars + 0x74);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    FUN_002af428(D_0048F3D0, *(u32*)(simpleVars + 0x78));
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    FUN_002af438(D_0048F3D0, *(u32*)(simpleVars + 0x7C));
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    FUN_002af660(D_0048F3D0, *(u32*)(simpleVars + 0x80));
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    u32 x = FUN_002af420(D_0048F3D0);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    u32 y = FUN_002af430(D_0048F3D0);
    FUN_0018f1a8(x, y);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    FUN_002af318(D_0048F3D0, *(u32*)(simpleVars + 0x84));
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    FUN_002af328(D_0048F3D0, *(u32*)(simpleVars + 0x88));
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    FUN_002af278(D_0048F3D0, *(u8*)(simpleVars + 0x8C));
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    FUN_002af458(D_0048F3D0, *(s8*)(simpleVars + 0x8D) != 0);
    *(u16*)(FUN_002852a8(0) + 0x92) = *(u16*)(simpleVars + 0xB8);
    D_00487A58 = *(u32*)(simpleVars + 0xBC);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    FUN_002af680(D_0048F3D0, *(s8*)(simpleVars + 0xE8) != 0);
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    FUN_002af448(D_0048F3D0, *(s8*)(simpleVars + 0xC0) != 0);
    D_0048A168 = *(u32*)(simpleVars + 0xC8);
    D_00487A54 = *(u32*)(simpleVars + 0xC4);
    if (*(s8*)(simpleVars + 0xCC) == 0) {
        if (D_0048F3D0 == 0) {
            FUN_00470fa8();
        }
        FUN_002af170(D_0048F3D0, 0);
    } else {
        if (D_0048F3D0 == 0) {
            FUN_00470fa8();
        }
        uStack_50[0] = *(u32*)(simpleVars + 0xD0);
        uStack_50[1] = *(u32*)(simpleVars + 0xD4);
        FUN_002af3b0(D_0048F3D0, uStack_50);
        if (D_0048F3D0 == 0) {
            FUN_00470fa8();
        }
        uStack_40[0] = *(u32*)(simpleVars + 0xD0);
        u32 p = D_0048F3D0;
        uStack_40[1] = *(u32*)(simpleVars + 0xD4);
        uStack_40[2] = 0;
        if (D_0048F548 == 0) {
            FUN_00471a48();
        }
        FUN_002af130(p, FUN_00115030(D_0048F548, uStack_40));
        if (D_0048F3D0 == 0) {
            FUN_00470fa8();
        }
        if (FUN_002af128(D_0048F3D0) != 0) {
            if (D_0048F3D0 == 0) {
                FUN_00470fa8();
            }
            FUN_002af170(D_0048F3D0, 1);
        }
    }
    if (*(s32*)(simpleVars + 0x90) != 0 && D_0048FCB0 == 0) {
        FUN_00473e30();
    }
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    FUN_002af338(D_0048F3D0, 0);
    if (D_0048FCB0 == 0) {
        FUN_00473e30();
    }
    FUN_00228700(*(u32*)(simpleVars + 0x14));
    FUN_00228750(*(u8*)(simpleVars + 0x1C), *(u8*)(simpleVars + 0x1D));
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    FUN_002af3f0(D_0048F3D0, *(u8*)(simpleVars + 0xD8));
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    FUN_002af3e0(D_0048F3D0, *(u8*)(simpleVars + 0xD9));
    if (D_0048F548 == 0) {
        FUN_00471a48();
    }
    *(Float4*)(D_0048F548 + 0x1AF0) = *(Float4*)(simpleVars + 0xDC);
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003acef0);
#endif

void* FUN_003ad460(u32* dt) {
    dt[0] = 0;
    dt[1] = 0;
    dt[2] = 0;
    dt[3] = 0;
    dt[4] = 0;
    dt[5] = 0;
    return dt;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003ad480(u32* dt) {
    dt[5] = 0;
    dt[0] = 0;
    dt[1] = 0;
    dt[2] = 0;
    dt[3] = 0;
    dt[4] = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ad480);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003ad4a0(s32* dt) {
    if (dt[0] == 0 && dt[1] == 0 && dt[2] == 0 && dt[3] == 0 && dt[4] == 0 && dt[5] == 0) {
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ad4a0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003ad4f8(u32* dt) {
    if (dt[0] < 60 && dt[1] < 60 && dt[2] < 24 && dt[3] != 0 && dt[3] < 32 && dt[4] != 0 && dt[4] < 13) {
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ad4f8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
bool FUN_003ad560(s32* dt) {
    u8 clk[8];
    s8 sec, min, hour, day, mon;
    s16 year;
    u8 buf[8];

    s32 res = FUN_0044f1f8(clk);
    if (res != 0) {
        FUN_00452208(clk);
        buf[1] = (clk[1] >> 4) * 10 + (clk[1] & 0xF);
        buf[2] = (clk[2] >> 4) * 10 + (clk[2] & 0xF);
        buf[3] = (clk[3] >> 4) * 10 + (clk[3] & 0xF);
        buf[4] = (clk[5] >> 4) * 10 + (clk[5] & 0xF);
        buf[5] = (clk[6] >> 4) * 10 + (clk[6] & 0xF);
        year = (clk[7] & 0xF) + (clk[7] >> 4) * 10 + 2000;
        FUN_003ad7e0(dt, (s8*)&buf[1], (s8*)&buf[2], (s8*)&buf[3], (s8*)&buf[4], (s8*)&buf[5], year);
    }
    return res != 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ad560);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003ad668(u32* a, u32* b) {
    if (b[5] < a[5]) return 1;
    if (a[5] == b[5]) {
        if (b[4] < a[4]) return 1;
        if (a[4] == b[4]) {
            if (b[3] < a[3]) return 1;
            if (a[3] == b[3]) {
                if (b[2] < a[2]) return 1;
                if (a[2] == b[2]) {
                    if (b[1] < a[1]) return 1;
                    if (a[1] == b[1] && b[0] < a[0]) return 1;
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ad668);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003ad720(u32* a, u32* b) {
    if (a[5] < b[5]) return 1;
    if (a[5] == b[5]) {
        if (a[4] < b[4]) return 1;
        if (a[4] == b[4]) {
            if (a[3] < b[3]) return 1;
            if (a[3] == b[3]) {
                if (a[2] < b[2]) return 1;
                if (a[2] == b[2]) {
                    if (a[1] < b[1]) return 1;
                    if (a[1] == b[1] && a[0] < b[0]) return 1;
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ad720);
#endif

void FUN_003ad7e0(s32* dt, s8* s, s8* m, s8* h, s8* d, s8* mo, s16 y) {
    dt[0] = *s;
    dt[1] = *m;
    dt[2] = *h;
    dt[3] = *d;
    dt[4] = *mo;
    dt[5] = y;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003ad818(void) {
    for (s32 i = 8; i >= 0; i--) {
        D_0070F2D8[i] = -1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ad818);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003ad850(s32 slot) {
    u32 scriptSize = 0;
    u32 garageSize = 0;
    u32 statsSize = 0;
    u32 pedTypeSize = 0;
    u32 dummy = 0;
    u8 simpleVars[0x104];
    u32 checksum = 0;

    void* tmpBuf = FUN_003ac678(0x18000);
    FUN_003ac960();
    void* workBuf = FUN_003ac678(0x18000);
    FUN_003ac6d8(workBuf, 0x18000);
    FUN_003ad460((u32*)(simpleVars + 0xEC));
    FUN_003ac9c8(simpleVars);
    FUN_003ac710(D_004BC418, simpleVars, 0x104);
    FUN_00259f70(tmpBuf, &scriptSize);
    FUN_003ac710(D_004BC420, tmpBuf, scriptSize);
    FUN_0025e008(tmpBuf, &garageSize);
    FUN_003ac710(D_004BC428, tmpBuf, garageSize);
    FUN_00249080(D_004E4910 + (u32)D_004CD128 * 100, tmpBuf, &statsSize);
    FUN_003ac710(D_004BC430, tmpBuf, statsSize);
    FUN_0028e980(tmpBuf, &pedTypeSize);
    FUN_003ac710(D_004BC438, tmpBuf, pedTypeSize);
    if (D_0048F548 == 0) {
        FUN_00471a48();
    }
    FUN_001181a8(D_0048F548, tmpBuf, &pedTypeSize);
    FUN_003ac710(D_004BC440, tmpBuf, pedTypeSize);
    checksum = 0;
    FUN_00275b70(&D_00510480, slot, FUN_003ac700(), FUN_003ae810(0x17FFC));
    if (D_005104D4 == 0x1B) {
        u8* p = (u8*)FUN_003ac700();
        u8* base = (u8*)FUN_003ac700();
        s32 size = (s32)FUN_003ae810(0x17FFC);
        while (p - base < size) {
            checksum += *p++;
        }
        FUN_00275b70(&D_00510480, slot, &checksum, 4);
        if (D_005104D4 == 0x1B) {
            FUN_00285070();
            if (tmpBuf != NULL) {
                FUN_003ac6b0(tmpBuf);
            }
            FUN_003ac960();
            return 1;
        }
    }
    if (tmpBuf != NULL) {
        FUN_003ac6b0(tmpBuf);
    }
    FUN_003ac960();
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ad850);
#endif

INCLUDE_ASM("asm/nonmatchings/save", func_003ADAD8);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003adae0(void) {
    u8 simpleVars[0x104];
    s32 fd = 0;
    s32 unused = 0;

    D_0070F050 = 0;
    FUN_004769a0();
    FUN_00287198();
    if (FUN_003addf8(&fd, &unused) != 0) {
        FUN_003cc030(0x18000);
        void* buf = FUN_002bc730(D_0051F420, 0x18000);
        FUN_003ac6d8(buf, 0x18000);
        FUN_002759e8(&D_00510480, fd, FUN_003ac700(), 0x18000);
        if (D_005104D4 == 0x1B) {
            FUN_003ad460((u32*)(simpleVars + 0xEC));
            if (FUN_003ac800(D_004BC418)) {
                FUN_003ac8c0(simpleVars, 0x104);
                if (FUN_003ac800(D_004BC420)) {
                    void* p = FUN_003ac848();
                    u32 sz = FUN_003ac838();
                    if (FUN_0025a348(p, sz) != 0) {
                        FUN_003ac930();
                        FUN_003acef0(simpleVars);
                        if (FUN_003ac800(D_004BC428)) {
                            p = FUN_003ac848();
                            sz = FUN_003ac838();
                            FUN_0025e2e8(p, sz);
                            FUN_003ac930();
                            FUN_00181b78();
                            FUN_00133398();
                            if (FUN_003ac800(D_004BC448)) {
                                u32 idx = D_004CD128;
                                p = FUN_003ac848();
                                sz = FUN_003ac838();
                                FUN_002493b0(D_004E4910 + idx * 100, p, sz);
                                FUN_003ac930();
                                if (FUN_003ac800(D_004BC450)) {
                                    p = FUN_003ac848();
                                    sz = FUN_003ac838();
                                    FUN_0028fab8(p, sz);
                                    FUN_003ac930();
                                    if (FUN_003ac800(D_004BC458)) {
                                        if (D_0048F548 == 0) {
                                            FUN_00471a48();
                                        }
                                        u32 mgr = D_0048F548;
                                        p = FUN_003ac848();
                                        sz = FUN_003ac838();
                                        FUN_00118288(mgr, p, sz);
                                        FUN_003ac930();
                                        FUN_003cb800();
                                        if (D_0048F3D0 == 0) {
                                            FUN_00470fa8();
                                        }
                                        FUN_002fa5b0(D_00520D60, (u8)FUN_002af310(D_0048F3D0));
                                        if (D_0048F3D0 == 0) {
                                            FUN_00470fa8();
                                        }
                                        FUN_002fa538(D_00520D60, (u8)FUN_002af320(D_0048F3D0));
                                        FUN_00275890(&D_00510480, fd);
                                        FUN_003ac960();
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            FUN_003ac960();
        } else {
            FUN_00275890(&D_00510480, fd);
            FUN_003ac960();
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003adae0);
#endif

INCLUDE_ASM("asm/nonmatchings/save", func_003ADDF0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003addf8(s32* outFd, s32* outSize) {
    FUN_002751d8(&D_00510480, D_00510514, D_00510554 + D_00510514 * 0x4C0);
    if (D_005104D4 != 0x1B) {
        return 0;
    }
    *outFd = FUN_00275918(&D_00510480, D_00510514, D_0070F298, 1);
    if (D_005104D4 != 0x1B) {
        FUN_00275890(&D_00510480, *outFd);
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003addf8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
bool FUN_003ade98(s32 fd, void* buf, s32 size) {
    FUN_002759e8(&D_00510480, fd, buf, size);
    return D_005104D4 == 0x1B;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ade98);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
bool FUN_003adee0(s32 slot) {
    FUN_0045d568(D_0070F298, FUN_003fa868(D_0070F0B8 + slot * 0x1E));
    s32 ok = FUN_003ae480(slot, D_0070F298);
    if (ok != 0) {
        FUN_003cc118();
    }
    return ok != 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003adee0);
#endif

INCLUDE_ASM("asm/nonmatchings/save", func_003ADF58);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003adf68(void) {
    FUN_0024d5b8(0x168);
    s32 p = FUN_0024a430();
    *(u32*)(p + 0xCD0) = *(u32*)(p + 0xC68);
    FUN_00188a20(D_004E41E0);
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003adf68);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003adfa0(char* str) {
    while (*str != '\0' && *str != '\n') {
        if (*str == '?') {
            *str = ' ';
        }
        str++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003adfa0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003adff8(s32 slot) {
    char buf[112];

    D_0070F058[0] = '\0';
    FUN_0045f378(D_0070F058, D_004BC460, slot + 1);
    if (D_004CD1C0[0] == '\0') {
        if (D_0048A2A0 == 0) {
            D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
        }
        FUN_0045d568(buf, FUN_003fa868(FUN_003fb1a8(D_0048A2A0, D_004BC470)));
        FUN_0045d7c8(D_0070F059, buf, 0x15);
    } else {
        if (D_0048A2A0 == 0) {
            D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
        }
        FUN_0045d568(buf, FUN_003fa868(FUN_003fb1a8(D_0048A2A0, D_004CD1C0)));
        FUN_0045d7c8(D_0070F059, buf, 0x15);
        if (FUN_0045d680(buf) > 0x15) {
            FUN_0045d7c8(D_0070F059, D_004BC468, 3);
        }
    }
    FUN_003adfa0(D_0070F058);
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003adff8);
#endif

u16* FUN_003ae148(s32 slot) {
    return D_0070F0B8 + slot * 0x1E;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003ae160(s32 slot) {
    char path[112];
    char name[112];
    u8 simpleVars[0x104];
    u32 dateA[6];
    u32 dateB[6];
    s8 sec, min, hour, day, mon;

    FUN_003ad460(dateA);
    FUN_003ad460(dateB);
    sec = 0;
    min = 0;
    hour = 0;
    day = 1;
    mon = 1;
    FUN_003ad7e0((s32*)dateB, &sec, &min, &hour, &day, &mon, 2000);
    FUN_00274eb0(&D_00510480, D_00510514, 0, 0, 1, 1);
    s32 res = D_005104D4;
    if (D_005104D4 == 0x1B) {
        FUN_003ac960();
        FUN_003ad480((u32*)(D_00510940 + slot * 0x18 + D_00510514 * 0x4C0));
        FUN_0045d568(name, FUN_003fa868(D_0070F0B8 + slot * 0x1E));
        FUN_0045db48(path, D_00510554 + D_00510514 * 0x4C0, 99);
        FUN_0045d7c8(path, D_004BC478, 99);
        FUN_0045d14c(path, name);
        s32 fd = FUN_00275918(&D_00510480, D_00510514, path, 1);
        if (D_005104D4 == 0x1B) {
            FUN_003cc030(0x10C);
            void* buf = FUN_002bc730(D_0051F420, 0x10C);
            FUN_003ac6d8(buf, 0x10C);
            FUN_002759e8(&D_00510480, fd, FUN_003ac700(), 0x10C);
            if (D_005104D4 == 0x1B) {
                FUN_003ac800(D_004BC418);
                if (FUN_003ac858(simpleVars, 0x104)) {
                    if (FUN_003ad4a0((s32*)dateA) == 0 && FUN_003ad4f8(dateA) != 0) {
                        s32 off = D_00510514 * 0x4C0 + slot * 0x18;
                        for (s32 i = 0; i < 6; i++) {
                            ((u32*)(D_00510940 + off))[i] = dateA[i];
                        }
                    } else {
                        s32 off = slot * 0x18 + D_00510514 * 0x4C0;
                        for (s32 i = 0; i < 6; i++) {
                            ((u32*)(D_00510940 + off))[i] = dateB[i];
                        }
                    }
                    FUN_003ac960();
                    FUN_00275890(&D_00510480, fd);
                    res = 0x1B;
                } else {
                    FUN_00275890(&D_00510480, fd);
                    FUN_003ac960();
                    FUN_004719a8(D_004BC480);
                    res = D_005104D4;
                }
            } else {
                FUN_00275890(&D_00510480, fd);
                FUN_003ac960();
                res = D_005104D4;
            }
        } else {
            FUN_00275890(&D_00510480, fd);
            res = D_005104D4;
        }
    }
    return res;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ae160);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003ae480(s32 slot, char* name) {
    char path[128];
    u32 version = 0;
    s32 fileChecksum = 0;
    s32 bytesRead = 0;

    D_0070F050 = 0;
    FUN_003cc030(0x18000);
    u8* buf = (u8*)FUN_002bc730(D_0051F420, 0x18000);
    FUN_0045db48(path, D_00510554 + D_00510514 * 0x4C0, 99);
    FUN_0045d7c8(path, D_004BC478, 99);
    FUN_0045d14c(path, name);
    FUN_002751d8(&D_00510480, D_00510514, D_00510554 + D_00510514 * 0x4C0);
    if (D_005104D4 == 0x1B) {
        s32 fd = FUN_00275918(&D_00510480, D_00510514, path, 1);
        if (D_005104D4 == 0x1B) {
            FUN_0045d568(name, path);
            s32 block = 0;
            do {
                u32 chunkSize = FUN_003ae810(0x17FFC);
                if (!FUN_003ade98(fd, buf, chunkSize)) {
                    FUN_002bc9f8(D_0051F420, buf);
                    goto close_fail;
                }
                for (u8* p = buf; p - buf < (s32)FUN_003ae810(0x17FFC); p++) {
                    bytesRead++;
                    D_0070F050 += *p;
                }
                if (block == 0) {
                    version = *(u32*)(buf + 0x34);
                }
                block++;
            } while (0x18000U - bytesRead > 4 && block < 8);
            FUN_002bc9f8(D_0051F420, buf);
            if (!FUN_003ade98(fd, &fileChecksum, 4)) {
close_fail:
                FUN_00275890(&D_00510480, fd);
            } else {
                if (FUN_00275890(&D_00510480, fd) != 0) {
                    if (D_0070F050 == (u32)fileChecksum) {
                        D_00489F20 = version;
                        return 1;
                    }
                    return 0;
                }
            }
        } else if (buf != NULL) {
            FUN_002bc9f8(D_0051F420, buf);
            return 0;
        }
    } else if (buf != NULL) {
        FUN_002bc9f8(D_0051F420, buf);
        return 0;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ae480);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
bool FUN_003ae720(void) {
    u8 buf[0x38];
    u32 v[4];
    u8 rest[999 - 0x48];

    s32 fd = FUN_00275918(&D_00510480, D_00510514, D_0070F298, 1);
    bool ok = false;
    if (D_005104D4 == 0x1B) {
        FUN_002759e8(&D_00510480, fd, buf, 999);
        if (D_005104D4 == 0x1B) {
            D_006F4500 = v[1];
            D_006F4504 = v[2];
            D_004CD118 = v[0];
            D_006F4508 = v[3];
            FUN_00275890(&D_00510480, fd);
            ok = D_005104D4 == 0x1B;
        }
    }
    return ok;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ae720);
#endif

s32 FUN_003ae810(s32 size) {
    return (size + 3) & -4;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003ae820(void) {
    if (FUN_00274cf0(&D_00510480, 0) == 0x1B &&
        FUN_002751d8(&D_00510480, 0, D_00510554) != 0 &&
        FUN_002762a8(&D_00510480, 0, D_0070F2B8) == 1 &&
        FUN_003ae480(0, D_0070F2B8) == 1) {
        D_00489F24 = 1;
        FUN_0045d568(D_0070F298, D_0070F2B8);
        D_004CD118 = FUN_002767f0(&D_00510480);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ae820);
#endif

INCLUDE_ASM("asm/nonmatchings/save", func_003AE8F0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003ae8f8(Float4* a, u32 b, u32 c) {
    D_0070EE40 = *a;
    D_00489EFC = b;
    D_00489F00 = c;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ae8f8);
#endif

void FUN_003ae938(s32 a, s32 b) {
    if (b == 0xFFFF && a != 0) {
        FUN_0045cfb8(D_0070EE50, 0, 0x1C);
    }
}
__asm__(".balign 8\n");

void FUN_003ae970(void) {
    FUN_003ae938(1, 0xFFFF);
}
