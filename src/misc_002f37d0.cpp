#include "common.h"
#include "misc_002f37d0.h"

extern "C" {
    void FUN_002f7370(void);
    void FUN_002f3dd0(u32 param_1, void* node);
    s32 AddIntcHandler_00467390(s32 index);
    void RemoveIntcHandler(s32 index, s32 handler);
    void FUN_00467f78(s32 index);
    void FUN_00467f10(s32 index);
    extern s32 D_00520648[];
}

INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", FUN_002f37d0);

INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", func_002F38C8);

INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", FUN_002f38d0);

extern "C" void FUN_002f3908(RenderRegisterNode* node, u32 mode) {
    mode &= 0xFF;
    if (node->m_nMode != mode) {
        node->m_nMode = mode;
        node->m_nFlags |= 1;
        FUN_002f7370();
    }
}

extern "C" void FUN_002f3940(RenderRegisterNode* node, s32 v) {
    if (v == 4)
        node->m_nFlags |= 4;
    else
        node->m_nFlags &= ~4;
}

extern "C" void FUN_002f3970(RenderRegisterNode* node, s32 v) {
    if (v == 8)
        node->m_nFlags |= 8;
    else
        node->m_nFlags &= ~8;
}

extern "C" void FUN_002f39a0(RenderRegisterNode* node, s32 v) {
    if (v == 0x10)
        node->m_nFlags |= 0x10;
    else
        node->m_nFlags &= ~0x10;
}

INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", func_002F39D0);

INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", FUN_002f39d8);

INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", FUN_002f3bf8);

INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", FUN_002f3ce8);

INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", FUN_002f3dd0);

extern "C" void FUN_002f4080(u32 param_1, RenderRegisterNode* node) {
    if (node->m_nFlags & 1)
        FUN_002f3dd0(param_1, node);
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", FUN_002f40b0);

INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", FUN_002f4510);

INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", FUN_002f4590);

INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", FUN_002f45e0);

INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", FUN_002f4608);

INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", FUN_002f4630);

INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", FUN_002f4670);

INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", func_002F46C0);

extern "C" s32 FUN_002f46f8(s32 index) {
    s32 handler = AddIntcHandler_00467390(index);
    if (++D_00520648[index] == 1)
        FUN_00467f78(index);
    return handler;
}

extern "C" void FUN_002f4758(s32 index, s32 handler) {
    if (--D_00520648[index] == 0)
        FUN_00467f10(index);
    RemoveIntcHandler(index, handler);
}

INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", func_002F47B8);
