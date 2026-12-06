#include "common.h"
#include "misc_0038e1f8.h"

extern "C" {
    void FUN_0038e778(void* p);
    void FUN_0038f9b0(void* p, u32* v);
}

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038e1f8);

extern "C" void FUN_0038e350(void) {
}

extern "C" void FUN_0038e358(int p, u8 a, u16 b) {
    *(u8*)(p + 3) = a;
    *(u16*)(p + 8) = b;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038e368);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038e668);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038e778);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", func_0038E924);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038e928);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038e9f8);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038f5c0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (delay-slot scheduling diff only)
extern "C" void FUN_0038f6d8(void* p, u8 a, u16 b, CScriptCommandKey* q) {
    *(u32*)((u8*)p + 0x7c) = 0;
    ((u8*)p)[2] = ((u8*)p)[3];
    *(u16*)((u8*)p + 6) = *(u16*)((u8*)p + 8);
    ((u8*)p)[3] = a;
    *(u16*)((u8*)p + 8) = b;
    *(CScriptCommandKey*)((u8*)p + 0xa) = *q;
    *(CScriptCommandKey*)((u8*)p + 0xe) = *q;
    FUN_0038e778(p);
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038f6d8);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038f738);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038f808);

extern "C" void FUN_0038f958(void* p, CScriptCommandKey* key, CScriptCommandKey* val) {
    CScriptCommandKey k = *val;
    if (((u16)(key->m_nTime - k.m_nTime) & 0x8000) == 0) {
        k = *val;
        FUN_0038f9b0(p, (u32*)&k);
    }
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038f9b0);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038faf0);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038fea0);

extern "C" void func_00390270(void) {
}

extern "C" void FUN_00390278(int p) {
    (*(void (**)(int))(*(int*)(p + 0x84) + 0x3c))(p);
}
__asm__(".balign 8\n");

extern "C" void func_003902A0(void) {
}

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_003902a8);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_00390328);

extern "C" s32 func_003905D8(void) {
    return 1;
}

extern "C" void func_003905E0(u8* p) {
    p[1] = 1;
}
__asm__(".balign 8\n");
