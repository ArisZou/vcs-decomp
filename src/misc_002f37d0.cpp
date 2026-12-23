#include "common.h"
#include "misc_002f37d0.h"
#include "CAutomobile.h"

static inline f32 fabsf_c(f32 x) {
    return __builtin_fabsf(x);
}

extern "C" {
    void Timer2_SetRenderFlagDirty(void) __asm__("FUN_002f7370");
    void FUN_002f3dd0(u32 param_1, void* node);
    s32 AddIntcHandler_00467390(s32 index);
    void RemoveIntcHandler(s32 index, s32 handler);
    void FUN_00467f78(s32 index);
    void FUN_00467f10(s32 index);
    extern s32 D_00520648[];
}

INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", FUN_002f37d0);

INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", func_002F38C8);

#ifdef NON_MATCHING
extern "C" void FUN_002f38d0(RenderRegisterNode* node, CVectorPad* vec0, CVectorPad* vec1) {
    struct Quad16 { u64 lo, hi; } __attribute__((aligned(16)));
    *(Quad16*)&node->m_vVec0 = *(Quad16*)vec0;
    node->m_nFlags |= 1;
    *(Quad16*)&node->m_vVec1 = *(Quad16*)vec1;
    Timer2_SetRenderFlagDirty();
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", FUN_002f38d0);
#endif

extern "C" void FUN_002f3908(RenderRegisterNode* node, u32 mode) {
    mode &= 0xFF;
    if (node->m_nMode != mode) {
        node->m_nMode = mode;
        node->m_nFlags |= 1;
        Timer2_SetRenderFlagDirty();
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

#ifdef NON_MATCHING
extern "C" void FUN_002f4510(f32 ratio, CDoor* door) {
    f32 open = door->m_fOpenAngle;
    door->m_fPrevAngle = door->m_fAngle;
    if (fabsf_c(open) < fabsf_c(door->m_fClosedAngle))
        open = door->m_fClosedAngle;
    if (ratio < 1.0f) {
        door->m_fAngle = open * ratio;
        if (open * ratio == 0.0f) {
            door->m_fVelAngle = 0.0f;
            return;
        }
    } else {
        door->m_fAngle = open;
        door->m_nDoorState = 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", FUN_002f4510);
#endif

#ifdef NON_MATCHING
extern "C" f32 FUN_002f4590(CDoor* door) {
    f32 open = door->m_fOpenAngle;
    if (fabsf_c(open) < fabsf_c(door->m_fClosedAngle))
        open = door->m_fClosedAngle;
    f32 ratio = 0.0f;
    if (open != 0.0f)
        ratio = door->m_fAngle / open;
    return ratio;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", FUN_002f4590);
#endif

extern "C" f32 FUN_002f45e0(CDoor* door) {
    if (fabsf_c(door->m_fOpenAngle) < fabsf_c(door->m_fClosedAngle))
        return door->m_fOpenAngle;
    else
        return door->m_fClosedAngle;
}

extern "C" f32 FUN_002f4608(CDoor* door) {
    if (fabsf_c(door->m_fOpenAngle) < fabsf_c(door->m_fClosedAngle))
        return door->m_fClosedAngle;
    else
        return door->m_fOpenAngle;
}

extern "C" bool FUN_002f4630(CDoor* door) {
    f32 angle = door->m_fAngle;
    return angle == FUN_002f45e0(door);
}

__asm__(".balign 8\n");

#ifdef NON_MATCHING
extern "C" bool FUN_002f4670(CDoor* door) {
    f32 angle = fabsf_c(door->m_fAngle);
    return fabsf_c(FUN_002f4608(door)) - 0.5f <= angle;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002f37d0", FUN_002f4670);
#endif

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
