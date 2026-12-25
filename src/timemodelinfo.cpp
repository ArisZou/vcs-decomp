#include "common.h"

extern "C" {

extern u8 gCharTypeTable[] __asm__("D_004CB271");
extern u8* gMoviePlayerBuffer __asm__("D_00486B08");
extern void* gGameState __asm__("D_0048F820");
extern u32 D_004AA000;

void LibcFree(void*) __asm__("FUN_002bd310");
void CutsceneInvoke427820(void*) __asm__("FUN_002801d8");
void StartCutscene(void*) __asm__("FUN_00428170");
void CGameState_Alloc(void) __asm__("FUN_00472cf8");
void FUN_001e3888(s32, s32);
void* GetMainHeap(void) __asm__("FUN_002bb658");
void* FUN_002bc890(void*, u32, u32);

}

INCLUDE_ASM("asm/nonmatchings/timemodelinfo", FUN_001e2ed8);

INCLUDE_ASM("asm/nonmatchings/timemodelinfo", FUN_001e2f88);

INCLUDE_ASM("asm/nonmatchings/timemodelinfo", FUN_001e2fe8);

extern "C" s32 FUN_001e3068(void) {
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    StartCutscene(gGameState);
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/timemodelinfo", FUN_001e30a8);

extern "C" s32 FUN_001e3168(void) {
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    CutsceneInvoke427820(gGameState);
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/timemodelinfo", FUN_001e31a8);

INCLUDE_ASM("asm/nonmatchings/timemodelinfo", FUN_001e31f0);

INCLUDE_ASM("asm/nonmatchings/timemodelinfo", FUN_001e3268);

INCLUDE_ASM("asm/nonmatchings/timemodelinfo", FUN_001e32c8);

INCLUDE_ASM("asm/nonmatchings/timemodelinfo", FUN_001e3390);

INCLUDE_ASM("asm/nonmatchings/timemodelinfo", func_001E3450);

INCLUDE_ASM("asm/nonmatchings/timemodelinfo", FUN_001e3498);

INCLUDE_ASM("asm/nonmatchings/timemodelinfo", FUN_001e3518);

extern "C" f32* FUN_001e35d8(f32* dst, u8* src) {
    f32* s = (f32*)(src + 0x10);
    dst[0] = s[0];
    dst[1] = s[1];
    dst[2] = s[2];
    dst[3] = s[3];
    return dst;
}

extern "C" s32* func_001E3608(s32* p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    return p;
}

extern "C" f32 func_001E3620(void) {
    return 0.0f;
}

extern "C" s32 func_001E3630(void) {
    return 0;
}

extern "C" void func_001E3638(void) {
}

INCLUDE_ASM("asm/nonmatchings/timemodelinfo", FUN_001e3640);

extern "C" void func_001E37A8(void*, void*, s32* p) {
    p[1] = 2;
}

extern "C" s32 func_001E37B8(void) {
    return 2;
}

extern "C" void FUN_001e37c0(void) {
    gMoviePlayerBuffer = (u8*)FUN_002bc890(GetMainHeap(), 0x673300, 0x40);
    *(u32*)(gMoviePlayerBuffer + 0x800) = 0;
    *(u32*)(gMoviePlayerBuffer + 0x804) = 0;
    *(u32*)(gMoviePlayerBuffer + 0x808) = 0;
    *(u32*)(gMoviePlayerBuffer + 0x80C) = 0;
    *(u32*)(gMoviePlayerBuffer + 0x810) = 0;
    *(u32*)(gMoviePlayerBuffer + 0x6730AC) = 1;
    *(u32*)(gMoviePlayerBuffer + 0x6732F0) = 0;
    *(u32*)(gMoviePlayerBuffer + 0x6730B4) = D_004AA000;
    *(u32*)(gMoviePlayerBuffer + 0x6730B0) = 0;
}

extern "C" void FUN_001e3860(void) {
    LibcFree(gMoviePlayerBuffer);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/timemodelinfo", FUN_001e3888);

extern "C" void FUN_001e38f8(void) {
    FUN_001e3888(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/timemodelinfo", FUN_001e3918);

extern "C" u32 FUN_001e3a68(u8 c) {
    if (c < 0x7F) {
        return gCharTypeTable[c] & 3;
    }
    return 1;
}

extern "C" u32 FUN_001e3a98(u8 c) {
    if (c < 0x7F) {
        return gCharTypeTable[c] & 7;
    }
    return 1;
}
