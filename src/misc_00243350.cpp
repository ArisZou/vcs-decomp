#include "common.h"
#include "Fluff.h"

extern "C" {
    extern u8 D_00487178[];
    extern u8 D_004CD148;
    extern u8 D_004CD149;
    extern u8 D_0050B5D0[];
    extern u8 D_0050BD50[];
    extern u8 D_0072F7C0[];
    extern u32 D_004CD2E8;
    extern u8* D_004CD2EC;

    void FUN_00245740(CPlaneTrail* self);
    void FUN_002460f8(CPlaneBanner* self);
    void FUN_00246150(CPlaneBanner* self);
    void FUN_00246618(CPlaneBanner* self);
    void FUN_00244d98(void* self);
    void FUN_00244e08(void* self);
    void FUN_002469a0(void* self);
    void FUN_002470b0(void* self);
}

extern "C" {

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00243350);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00243530);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_002435b8);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00243600);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00243730);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_002438a0);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00243910);

void FUN_00244478(CMovingThing* self, CMovingThing* pThing) {
    self->m_pNext = pThing->m_pNext;
    self->m_pPrev = pThing;
    pThing->m_pNext = self;
    self->m_pNext->m_pPrev = self;
}

void FUN_00244498(CMovingThing* self) {
    self->m_pNext->m_pPrev = self->m_pPrev;
    self->m_pPrev->m_pNext = self->m_pNext;
}

#ifdef NON_MATCHING
char* FUN_002444b8(void) {
    D_00487178[12] = '0' + D_004CD148 / 10;
    D_00487178[13] = '0' + D_004CD148 % 10;
    D_00487178[15] = '0' + D_004CD149 / 10;
    D_00487178[16] = '0' + D_004CD149 % 10;
    return (char*)D_00487178;
}
#else
__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_002444b8);
#endif

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", func_00244528);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00244530);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00244678);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00244960);

void FUN_00244d00(void) {
    u8* p = D_0072F7C0;
    u8* end = p + 0x9C;
    do {
        FUN_00244d98(p);
        p += 0x34;
    } while ((int)p < (int)end);
}

void FUN_00244d48(void) {
    u8* p = D_0072F7C0;
    u8* end = p + 0x9C;
    do {
        FUN_00244e08(p);
        p += 0x34;
    } while ((int)p < (int)end);
}

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", func_00244D90);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00244d98);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", func_00244E00);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00244e08);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00245610);

void FUN_00245740(CPlaneTrail* self) {
    for (int i = 15; i >= 0; i--)
        self->m_time[i] = 0;
}

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00245768);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00245928);

void FUN_002459e0(void) {
    CPlaneTrail* p = (CPlaneTrail*)D_0050B5D0;
    CPlaneTrail* end = p + 6;
    do {
        FUN_00245740(p);
        p++;
    } while ((int)p < (int)end);
}

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00245a28);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00245b48);

#ifdef NON_MATCHING
void FUN_002460f8(CPlaneBanner* self) {
    for (int i = 0; i < 8; i++)
        self->m_pos[i] = CVectorPad((f32)i, 0.0f, -60.0f);
}
#else
__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_002460f8);
#endif

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00246150);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00246618);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", func_00246748);

void FUN_00246750(void) {
    CPlaneBanner* p = (CPlaneBanner*)D_0050BD50;
    for (int i = 0; i < 5; i++) {
        FUN_002460f8(p);
        p++;
    }
}

void FUN_002467a0(void) {
    CPlaneBanner* p = (CPlaneBanner*)D_0050BD50;
    for (int i = 0; i < 5; i++) {
        FUN_00246150(p);
        p++;
    }
}

void FUN_002467f0(void) {
    CPlaneBanner* p = (CPlaneBanner*)D_0050BD50;
    for (int i = 0; i < 5; i++) {
        FUN_00246618(p);
        p++;
    }
}

#ifdef NON_MATCHING
void FUN_00246840(u8* ptr, u32 num) {
    D_004CD2EC = ptr;
    D_004CD2E8 = num;
    for (u32 i = 0; i < D_004CD2E8; i++) {
        for (int j = 0; j < 0x20; j++) {
            *(u32*)(D_004CD2EC + i * 0x150 + 0xC4 + j * 4) = 0;
        }
    }
}
#else
__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00246840);
#endif

void FUN_002468b0(void) {
    for (u32 i = 0; i < D_004CD2E8; i++) {
        FUN_002469a0(D_004CD2EC + i * 0x150);
    }
}

void FUN_00246928(void) {
    for (u32 i = 0; i < D_004CD2E8; i++) {
        FUN_002470b0(D_004CD2EC + i * 0x150);
    }
}

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_002469a0);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", func_002470A8);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_002470b0);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00247158);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00247238);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00247258);

}
