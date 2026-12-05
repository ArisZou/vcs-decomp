#include "common.h"

extern "C" {
    extern u8 D_004EFBF8;
    extern u8 D_004EFC00;
    extern char* D_0072A590[];
    extern char D_004AAC00[];
    extern char D_004AAC10[];

    void FUN_001e8060(s32 arg0, s32 arg1);

#ifdef NON_MATCHING
    // Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
    void FUN_001e8060(s32 arg0, s32 arg1) {
        if (arg1 == 0xFFFF && arg0 != 0) {
            D_004EFBF8 = 0x15;
            D_004EFC00 = 0x16;
            D_0072A590[0x16] = D_004AAC10;
            D_0072A590[0x15] = D_004AAC00;
        }
    }
#else
    INCLUDE_ASM("asm/nonmatchings/camera_scripts", FUN_001e8060);
#endif

    void FUN_001e80b0(void) {
        FUN_001e8060(1, 0xFFFF);
    }

    u64 FUN_001e80d0(u64 arg) {
        return arg;
    }
}

INCLUDE_ASM("asm/nonmatchings/camera_scripts", func_001E80D8);
