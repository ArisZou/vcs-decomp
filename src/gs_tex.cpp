#include "common.h"

extern "C" {
    extern u8 GsBuffer[] __asm__("D_00520F90");

    void FUN_002faec8(void);
    void FUN_00317c90(void*, u32, u32);
    void FUN_00317788(void*);
    void WaterLevel_InitialiseDisplaySystem(u32, u32, u32, u32, u32, u32, u32, u32, u32) __asm__("FUN_00370480");
    void FUN_003a73f8(...);
    void Timer2_EmitScissor(int, float*) __asm__("FUN_002f6088");
    void Timer2_FlushTexGsRegs(void) __asm__("FUN_002f7908");

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_0016eec8);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_0016ef80);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_0016efe8);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_0016f0a8);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_0016f5e8);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_001704d8);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_00170950);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_00170b18);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_00170d48);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_00171720);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_00171878);

INCLUDE_ASM("asm/nonmatchings/gs_tex", func_00171E88);

float FUN_00171e98(u32 param_1, int param_2, int param_3, int param_4) {
    u32 uVar1 = param_1 & ((1 << (param_3 + param_4)) - 1);
    float fVar2 = (float)uVar1;

    fVar2 = fVar2 / (float)(1 << param_4);
    if (param_2 != 0 && (((param_1 >> (param_3 + param_4)) & 1) != 0)) {
        fVar2 = -fVar2;
    }
    return fVar2;
}

INCLUDE_ASM("asm/nonmatchings/gs_tex", func_00171F18);

void FUN_00171f20(void) {
    FUN_003a73f8();
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_00171f40);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_001720a0);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_00172178);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_001721f8);

u32 FUN_00174578(u32 param_1, u8* param_2, int param_3) {
    if ((((int)param_1 < 0xb) || (param_1 == 0xc)) || (param_1 == 0xd)) {
        if ((param_3 != 0) && ((param_1 - 4) < 2) && ((*(u32*)(param_2 + 0xc) & 0x8000) != 0)) {
            return param_1 + 8;
        }
        return param_1;
    } else if (param_1 == 0xe) {
        if (param_3 != 0) {
            return *(u32*)(param_2 + 8) & 0x7f;
        }
        return 0xff;
    } else {
        return (param_1 != 0xf) ? 0xb : 0xff;
    }
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_00174600);

INCLUDE_ASM("asm/nonmatchings/gs_tex", func_00174818);

bool FUN_00174838(u8* param_1) {
    return *(u16*)(param_1 + 0x7B2) == 0x66;
}

void FUN_00174848(u8* param_1) {
    *(u16*)(param_1 + 0x7B2) = 0xEF;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_00174858);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_00174a90);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_00174c88);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_00174dc8);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_00174eb0);

int FUN_00174fe0(void) {
    FUN_002faec8();
    return 1;
}

int FUN_00175000(void) {
    WaterLevel_InitialiseDisplaySystem(3, 3, 0x280, 0x1C0, 0, 0x280, 0x1C0, 0, 0x31);
    FUN_00317788(GsBuffer);
    return 1;
}

int FUN_00175050(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/gs_tex", func_00175058);

void FUN_00175060(u32 param_1, u32 param_2) {
    FUN_00317c90(GsBuffer, param_1, param_2);
}

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_00175088);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_00175198);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_00175280);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_00175338);

int FUN_001753f0(void) {
    return 0;
}

int FUN_001753f8(void) {
    return 0;
}

int FUN_00175400(void) {
    return 0;
}

void FUN_00175408(int a, int b, int c, int d) {
    float v[4];
    v[0] = (float)a * 1.3333334f;
    v[1] = (float)b * 1.6470588f;
    v[3] = (float)d * 1.6470588f;
    v[2] = (float)c * 1.3333334f;
    Timer2_EmitScissor(0, v);
    Timer2_EmitScissor(1, v);
    Timer2_FlushTexGsRegs();
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/gs_tex", func_001754A8);

INCLUDE_ASM("asm/nonmatchings/gs_tex", FUN_001754c0);

}
