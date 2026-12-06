#include "common.h"
#include "CMatrix.h"

extern "C" {
extern CVector D_007124B0;
extern u32 D_00491CA0;
extern u32 D_00491BC0;

void FUN_003a30c0();
void FUN_002bd1a8();
void FUN_003a3738();
void FUN_003a4250();
void FUN_003a4288();

void FUN_00403738(void* param_1, u32 param_2) {
    if (param_2 == 0xFFFF && param_1 != 0) {
        D_007124B0.x = 0.995f;
        D_007124B0.y = 0.995f;
        D_007124B0.z = 1.0f;
    }
}

void FUN_00403778(void) {
    FUN_00403738((void*)1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403798);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CMatrix* FUN_004037e8(CMatrix* m) {
    m->right.x = 1.0f;
    m->right.y = 0.0f;
    m->right.z = 0.0f;
    m->up.x = 0.0f;
    m->up.y = 1.0f;
    m->up.z = 0.0f;
    m->at.x = 0.0f;
    m->at.y = 0.0f;
    m->at.z = 1.0f;
    return m;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004037e8);
#endif

void FUN_00403820(void* param_1, u32 param_2) {
    if (param_2 & 1) {
        FUN_002bd1a8();
    }
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00403848(f32 a, f32 b, f32 c, f32 d, CMatrix* m) {
    m->right.x = a;
    m->right.y = 0.0f;
    m->right.z = 0.0f;
    m->up.x = 0.0f;
    m->up.y = c;
    m->up.z = 0.0f;
    m->at.x = b;
    m->at.y = d;
    m->at.z = 1.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403848);
#endif

void* FUN_00403878(void* param_1) {
    FUN_003a30c0();
    *(u32*)((u8*)param_1 + 4) = (u32)&D_00491CA0;
    return param_1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004038b0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403930);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403980);

void FUN_00403a20(void) {
    FUN_003a3738();
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403a40);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403a70);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403bb0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403c38);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403dc0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403e50);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403ea0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403f58);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403f98);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_00404008(void* param_1) {
    FUN_003a4250();
    *(s32*)((u8*)param_1 + 0x17C) = 4;
    *(u32*)((u8*)param_1 + 0x5C) = (u32)&D_00491BC0;
    *(s32*)((u8*)param_1 + 0x180) = 0;
    *(s32*)((u8*)param_1 + 0x184) = 0;
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00404008);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00404050(void* param_1) {
    *(u32*)((u8*)param_1 + 0x5C) = (u32)&D_00491BC0;
    FUN_003a4288();
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00404050);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00404078);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00404170);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00404be0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", func_00404CD8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00404ce8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00404d70);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00404e10);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", func_00404F68);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00404f80);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00404fb8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00404fe0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405010);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004050a8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004050f0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", func_00405138);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405140);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405180);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405210);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", func_00405238);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004053b0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004054d0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405620);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405670);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004056d0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405728);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004057a8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405800);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405820);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405958);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004059f0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405a58);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405b18);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405b98);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405c18);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405e10);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405f18);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405f38);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405fa8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004060a8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004061f8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406248);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406288);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004062e8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406350);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004063b8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004064a0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406518);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406570);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004065e0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406650);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004066c0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406740);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406838);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406888);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004068d0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", func_00406908);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406a58);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406ab8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406ac8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406b30);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406b90);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406bf8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406c58);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406cc0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406d20);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406d88);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406e18);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406e88);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406ef8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", func_004070C0);

}
