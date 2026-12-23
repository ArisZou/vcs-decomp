#include "common.h"

extern "C" {
    extern u32 D_004CD65C;
    extern u32 D_004CD660;
    extern u32 D_004CD614;
    extern u32 D_00711E48;
    extern u32 D_00711E80;
    extern u8 D_00711E50[];
    extern u8 TheCamera[] __asm__("D_006F44D0");

    void FUN_0047ec58(void*, int);
    void ClearZoneStreamingFlag(void) __asm__("FUN_0010cd28");
    void UpdateZoneStreaming(void*, int) __asm__("FUN_0010d138");
    void CStreaming_LoadAllRequestedModels(int) __asm__("FUN_003cba50");
    void FreeMemory(void*) __asm__("FUN_002bd1a8");
    void FUN_003e5f68(u8*, u16*);
}

extern "C" void FUN_003e5cb0(void) {
    D_004CD65C = 0;
    D_004CD660 = 0;
    FUN_0047ec58(D_00711E50, 0x32);
    D_004CD614 = 0;
    ClearZoneStreamingFlag();
}

INCLUDE_ASM("asm/nonmatchings/misc_003e5cb0", func_003E5CF0);

extern "C" void FUN_003e5cf8(void) {
    u8* p = TheCamera;
    UpdateZoneStreaming(p + 0x30, 0);
    CStreaming_LoadAllRequestedModels(0);
}

extern "C" void FUN_003e5d28(int param_1, int param_2) {
    if (param_2 == 0xFFFF && param_1 != 0) {
        D_00711E48 = 0;
        D_00711E80 = 0;
    }
}

extern "C" void FUN_003e5d50(void) {
    FUN_003e5d28(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/misc_003e5cb0", func_003E5D70);

extern "C" u16 FUN_003e5d78(u16* param_1) {
    return *param_1;
}

extern "C" u16 FUN_003e5d80(u8* param_1) {
    return *(u16*)(param_1 + 2);
}

extern "C" u16 FUN_003e5d88(u8* param_1) {
    return *(u16*)(param_1 + 4);
}

extern "C" u16 FUN_003e5d90(u8* param_1) {
    return *(u16*)(param_1 + 6);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" u32 FUN_003e5d98(u8* param_1, u16 param_2) {
    u16 key = param_2;
    if (*(s8*)(param_1 + 0x10) == 2) {
        FUN_003e5f68(param_1, &key);
    }
    u32 base = *(u32*)(param_1 + 8);
    s32 count = FUN_003e5d78((u16*)param_1);
    u32 end = *(u32*)(param_1 + 8) + count * 0xE;
    u32 keyBase = key * 0xE + *(u32*)(param_1 + 8);
    u32 candidate = keyBase - 0x1C0;
    if (candidate < end && *(u16*)(candidate + 8) == key) {
        return candidate;
    }
    if (base == end) {
        return 0;
    }
    u32 scan = base;
    u16 cur = *(u16*)(scan + 8);
    while (cur != key) {
        scan += 0xE;
        if (scan == end) {
            return 0;
        }
        cur = *(u16*)(scan + 8);
    }
    return scan;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_003e5cb0", FUN_003e5d98);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (epilogue delay-slot overlaps next pad stub)
extern "C" s32 FUN_003e5e58(u8* param_1, u16 param_2) {
    s32 offset = 0;
    s32 index = 0;
    s32 entry;
    while (FUN_003e5d80(param_1) > index) {
        entry = offset + *(s32*)(param_1 + 0xC);
        offset += 0xE;
        if (*(u16*)(entry + 8) == param_2) {
            return entry;
        }
        index++;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_003e5cb0", FUN_003e5e58);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_003e5cb0", func_003E5ECC);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" void FUN_003e5ee8(u8* param_1, u16* param_2) {
    while (param_2 != NULL && *param_2 != 0) {
        if (FUN_003e5d98(param_1, *param_2) == 0) {
            u16 repl;
            if (*(s8*)(param_1 + 0x10) == 0) {
                repl = 0x3F;
            } else {
                repl = 0xFF80;
            }
            *param_2 = repl;
        }
        param_2++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_003e5cb0", FUN_003e5ee8);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_003e5cb0", func_003E5F54);

extern "C" void FUN_003e5f58(u8* param_1, u8 param_2) {
    param_1[0x10] = param_2;
}

extern "C" s8 FUN_003e5f60(u8* param_1) {
    return *(s8*)(param_1 + 0x10);
}

extern "C" void FUN_003e5f68(u8* param_1, u16* param_2) {
    u16 c = *param_2;
    if ((u16)(c - 0x61) < 0x1A || ((u16)(c - 0xE0) < 0x1F && c != 0xF7)) {
        *param_2 = c - 0x20;
    }
}

INCLUDE_ASM("asm/nonmatchings/misc_003e5cb0", func_003E5FA0);

extern "C" u32* FUN_003e5fa8(u32* param_1) {
    param_1[0] = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    return param_1;
}

extern "C" void FUN_003e5fd0(u8* param_1, u32 param_2) {
    if (param_2 & 1) {
        FreeMemory(param_1);
    }
}
