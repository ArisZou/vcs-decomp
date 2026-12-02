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

void FUN_00407150(s32 initialize_p, s32 priority) {
    if (priority == 0xFFFF && initialize_p != 0) {
        CVectorPad* p = D_007124F0;
        #define SET_RECOIL(vx, vy, vz) p->x = (vx); p->y = (vy); p->z = (vz); p++
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.01f, 0.0f);
        SET_RECOIL(0.0f, 0.1f, 0.0f);
        SET_RECOIL(0.0f, 0.7f, 0.3f);
        SET_RECOIL(0.0f, 0.5f, 0.2f);
        SET_RECOIL(0.0f, 0.1f, 0.0f);
        SET_RECOIL(0.0f, 0.5f, 0.2f);
        SET_RECOIL(0.0f, 0.4f, 0.1f);
        SET_RECOIL(0.0f, 0.4f, 0.2f);
        SET_RECOIL(0.0f, 0.4f, 0.2f);
        SET_RECOIL(0.0f, 0.6f, 0.3f);
        SET_RECOIL(0.0f, 0.8f, 0.3f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        p->x = 0.0f; p->y = 0.0f; p->z = 0.0f;
        #undef SET_RECOIL
    }
}

void FUN_00407458(void) {
    FUN_00407150(1, 0xFFFF);
}
