#include "common.h"
#include "CEmpireHud.h"

extern "C" void FUN_001068b0(void);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00102f18);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00103150);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001031c8);

extern "C" void FUN_00103290(void) {
}

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00103298);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00103340);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00103440);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001034c8);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00103650);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001036e0);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00103818);

INCLUDE_ASM("asm/nonmatchings/empire_hud", func_00103A18);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00103b90);

#ifdef NON_MATCHING
extern "C" CEmpireHudObject* FUN_00103bd8(CEmpireHudObject* self) {
    FUN_00346d08(self);
    self->m_nType = 8;
    self->m_pVtable = (void*)D_0048F110;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00103bd8);
#endif

extern "C" void FUN_00103c18(CEmpireHudObject* self) {
    self->m_pVtable = (void*)D_0048F210;
    FUN_003470f0(self);
}

extern "C" void func_00103C40(void) {
}

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00103c48);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00104720);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00104988);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00104af8);

extern "C" void FUN_00104bb0(void) {
    FUN_001068b0();
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00104bd0);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00104d70);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00104f88);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001050a0);

extern "C" void FUN_00105118(CEmpireHudList* self, u32 index, s32 x, s32 y) {
    EmpireHudEntry* e = self->GetEntry(index);
    e->m_nX = x;
    e->m_nY = y;
}
__asm__(".balign 8\n");

extern "C" void FUN_00105170(CEmpireHudList* self, u32 index, s32 w, s32 h) {
    EmpireHudEntry* e = self->GetEntry(index);
    e->m_nW = w;
    e->m_nH = h;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001051c8);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00105228);

extern "C" void FUN_00105288(CEmpireHudList* self, u32 index, s32 v) {
    EmpireHudEntry* e = self->GetEntry(index);
    e->m_nUnk00 = v;
}

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001052d8);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001059b0);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001060a0);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106168);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106250);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106298);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001062d0);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106310);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106350);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001063a0);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106570);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001065d0);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106658);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106768);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001067b8);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001068b0);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106908);
