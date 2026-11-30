#include "CVector.h"

extern "C" {
    extern void* D_00712770;
    extern CVectorPad D_007124F0[40];

    void FUN_00407110(void* data);
    u8* FUN_00407120(s32 weaponType);
    void FUN_00407150(s32 initialize_p, s32 priority);
    void FUN_00407458(void);
}

void FUN_00407110(void* data) {
    D_00712770 = data;
}

u8* FUN_00407120(s32 weaponType) {
    return *(u8**)((u8*)D_00712770 + 4) + weaponType * 0x70;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/weaponinfo", func_00407140);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00407150(s32 initialize_p, s32 priority) {
    if (priority == 0xFFFF && initialize_p != 0) {
        for (s32 i = 0; i < 40; i++) {
            D_007124F0[i].x = 0.0f;
            D_007124F0[i].y = 0.0f;
            D_007124F0[i].z = 0.0f;
        }
        D_007124F0[1].y = 0.01f;
        D_007124F0[2].y = 0.1f;
        D_007124F0[3].y = 0.7f;  D_007124F0[3].z = 0.3f;
        D_007124F0[4].y = 0.5f;  D_007124F0[4].z = 0.2f;
        D_007124F0[5].y = 0.1f;
        D_007124F0[6].y = 0.5f;  D_007124F0[6].z = 0.2f;
        D_007124F0[7].y = 0.4f;  D_007124F0[7].z = 0.1f;
        D_007124F0[8].y = 0.4f;  D_007124F0[8].z = 0.2f;
        D_007124F0[9].y = 0.4f;  D_007124F0[9].z = 0.2f;
        D_007124F0[10].y = 0.6f; D_007124F0[10].z = 0.3f;
        D_007124F0[11].y = 0.8f; D_007124F0[11].z = 0.3f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weaponinfo", FUN_00407150);
#endif

void FUN_00407458(void) {
    FUN_00407150(1, 0xFFFF);
}
