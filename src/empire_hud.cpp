#include "common.h"
#include "CEmpireHud.h"

extern "C" void FUN_001068b0(CEmpireHudList* self);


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

extern "C" void FUN_00103b90(CEmpireHudObject* self) {
    for (s32 i = 9; i >= 0; i--) {
        self->m_aUnkD0[i] = 0;
    }
    FUN_001072b8(self->m_pUnk88->m_pUnk50, self->m_aUnkD0);
}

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

extern "C" void FUN_00104bb0(CEmpireHudList* self) {
    FUN_001068b0(self);
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00104bd0);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00104d70);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00104f88);

extern "C" void FUN_001050a0(void* self, void* a1, s32 a2, EmpireHudSubEntry* sub) {
    s32 args[6];
    for (s32 i = 0; i < 6; i++) {
        if (i < sub->m_nCount29) {
            args[i] = sub->m_aUnk34[i];
        } else {
            args[i] = -1;
        }
    }
    FUN_003af9b8(a1, args[0], args[1], args[2], args[3], args[4], args[5], a2);
}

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

extern "C" void FUN_001051c8(CEmpireHudList* self, u32 index, const CRGBA* color) {
    EmpireHudEntry* e = self->GetEntry(index);
    e->m_cUnk18 = *color;
}
__asm__(".balign 8\n");

extern "C" void FUN_00105228(CEmpireHudList* self, u32 index, const CRGBA* color) {
    EmpireHudEntry* e = self->GetEntry(index);
    e->m_cUnk1C = *color;
}
__asm__(".balign 8\n");

extern "C" void FUN_00105288(CEmpireHudList* self, u32 index, s32 v) {
    EmpireHudEntry* e = self->GetEntry(index);
    e->m_nUnk00 = v;
}

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001052d8);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001059b0);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001060a0);

#ifdef NON_MATCHING
extern "C" EmpireHudFindResult FUN_00106168(CEmpireHudList* self, s32 id) {
    EmpireHudFindResult res;
    EmpireHudEntryVec* vec = self->Vec();
    if (vec->Size() != 0) {
        u32 i = 0;
        do {
            EmpireHudEntry* entry = vec->At(i);
            EmpireHudSubEntry* sub = entry->m_pSubBegin;
            EmpireHudSubEntry* end = entry->m_pSubEnd;
            for (; sub != end; sub++) {
                if (sub->m_nId == id) {
                    res.m_pSub = sub;
                    res.m_nIndex = i;
                    return res;
                }
            }
            i++;
        } while (i < vec->Size());
    }
    return res;
}

extern "C" void FUN_00106250(CEmpireHudList* self, s32 id, const CRGBA* color) {
    EmpireHudFindResult res = FUN_00106168(self, id);
    res.m_pSub->m_cUnk20 = *color;
}

extern "C" void FUN_00106298(CEmpireHudList* self, s32 id, f32 val) {
    EmpireHudFindResult res = FUN_00106168(self, id);
    res.m_pSub->m_fUnk1C = val;
}

extern "C" void FUN_001062d0(CEmpireHudList* self, s32 id, s32 val) {
    EmpireHudFindResult res = FUN_00106168(self, id);
    res.m_pSub->m_nUnk18 = val;
}

extern "C" void FUN_00106310(CEmpireHudList* self, s32 id, s32 val) {
    EmpireHudFindResult res = FUN_00106168(self, id);
    res.m_pSub->m_nUnk14 = val;
}

extern "C" void FUN_00106350(CEmpireHudList* self, s32 id, s32 a, s32 b) {
    EmpireHudFindResult res = FUN_00106168(self, id);
    res.m_pSub->m_nUnk10 = b;
    res.m_pSub->m_nUnk0C = a;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106168);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106250);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106298);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001062d0);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106310);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106350);
#endif

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001063a0);

#ifdef NON_MATCHING
extern "C" void FUN_00106570(CEmpireHudList* self, s32 id, s8 a, const CRGBA* color) {
    EmpireHudFindResult res = FUN_00106168(self, id);
    res.m_pSub->m_nUnk24 = a;
    res.m_pSub->m_cUnk25 = *color;
}

extern "C" void FUN_001065d0(void* self, const CRect* rect, s32 pad, const CRGBA* rgba) {
    CRect r;
    CRGBA col;
    f32 fpad = (f32)pad;
    FUN_002bf1d8(rect->left - fpad, rect->bottom + fpad, rect->right + fpad, rect->top - fpad, &r);
    FUN_003287d8(&col, rgba->r, rgba->g, rgba->b, rgba->a);
    FUN_003e0b10(&r, &col, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106570);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001065d0);
#endif

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106658);

#ifdef NON_MATCHING
extern "C" void FUN_00106768(CEmpireHudList* self, s32 id, s16 a, s16 b) {
    EmpireHudFindResult res = FUN_00106168(self, id);
    res.m_pSub->m_nUnk32 = b;
    res.m_pSub->m_nUnk30 = a;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106768);
#endif

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001067b8);

extern "C" void FUN_001068b0(CEmpireHudList* self) {
    s32 v = self->m_nUnk28;
    if (v == 1) {
        self->m_nUnk28 = 0;
        s32 slot = FUN_003a5830(D_00499148);
        FUN_003a5a30(slot);
    } else if (v >= 2) {
        self->m_nUnk28 = v - 1;
    }
}
__asm__(".balign 8\n");

extern "C" void FUN_00106908(CEmpireHudList* self) {
    self->m_nUnk28 = 5;
}
__asm__(".balign 8\n");
