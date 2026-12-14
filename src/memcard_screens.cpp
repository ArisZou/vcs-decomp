#include "common.h"
#include "GsRegPair.h"

extern "C" {

extern u8  D_0048F468[];
extern u8  D_0048F420[];
extern u8  D_0048F3D8[];
extern void* D_0048F4FC;
extern s32 D_004818C0;
extern s32 D_004818BC;
extern s32 D_004818B8;
extern s32 D_00488308;
extern GsRegPair D_00729510[];

void* FUN_001073f8(void* self);
void  FUN_00107480(void* self);
void* FUN_00107720(void* self);
void  FUN_00107880(void* self);
s32   FUN_00109368(void* self);
void  FUN_00410608(void);
s32   FUN_00410ab0(void);
void  FUN_004714a0(void);
void  FUN_002d0fa0(s32 a, u32 b, s32 c);
void  FUN_002f7908(void);

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00107500);

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00107720);

void FUN_001077d8(void* self) {
    FUN_00410608();
    FUN_00107720(self);
    FUN_00107880(self);
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00107810);

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00107880);

s32 FUN_001079e0(void) {
    return FUN_00410ab0() != 0;
}

void* FUN_00107a00(void* self) {
    FUN_001073f8(self);
    *(void**)((u8*)self + 0x28) = (void*)D_0048F468;
    return self;
}

void FUN_00107a38(void* self) {
    *(void**)((u8*)self + 0x28) = (void*)D_0048F468;
    FUN_00107480(self);
}

void* FUN_00107a60(void* self) {
    FUN_001073f8(self);
    *(void**)((u8*)self + 0x28) = (void*)D_0048F420;
    return self;
}

void FUN_00107a98(void* self) {
    *(void**)((u8*)self + 0x28) = (void*)D_0048F420;
    FUN_00107480(self);
}

void* FUN_00107ac0(void* self) {
    FUN_001073f8(self);
    *(void**)((u8*)self + 0x28) = (void*)D_0048F3D8;
    return self;
}

void FUN_00107af8(void* self) {
    *(void**)((u8*)self + 0x28) = (void*)D_0048F3D8;
    FUN_00107480(self);
}

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00107b20);

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00108128);

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00108338);

s32 FUN_00108640(void) {
    if (D_004818C0 != 0 || D_004818BC != 0 || D_004818B8 != 0) {
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00108678);

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00108868);

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00108a40);

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00108d58);

void FUN_00108dc8(void) {
    if (D_0048F4FC == NULL) {
        FUN_004714a0();
    }
    FUN_00109368(D_0048F4FC);
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00108e08);

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00108e98);

void FUN_00108f30(void* self) {
}

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00108f38);

void FUN_00108ff0(void) {
    FUN_002d0fa0(3, 0xffffff, 0);
    s32 idx = D_00488308;
    D_00729510[idx].reg = 0x47;
    D_00729510[idx].val = 0x5c003;
    D_00729510[idx + 1].reg = 0x48;
    D_00729510[idx + 1].val = 0x5c003;
    D_00488308 = idx + 2;
}

void FUN_00109070(void) {
    FUN_002d0fa0(3, 0xffffffff, 0);
    s32 idx = D_00488308;
    D_00729510[idx].reg = 0x47;
    D_00729510[idx].val = 0x58003;
    D_00729510[idx + 1].reg = 0x48;
    D_00729510[idx + 1].val = 0x58003;
    D_00488308 = idx + 2;
    FUN_002f7908();
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_001090f8);

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_001091d0);

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00109368);

void FUN_00109498(s32 a, s32 b) {
}

void FUN_001094a0(void) {
    FUN_00109498(1, 0xFFFF);
}

} // extern "C"
