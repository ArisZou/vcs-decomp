#include "common.h"
#include "CParticleObject.h"

extern "C" {
    void FUN_0022bf00(CParticleObject**, CParticleObject**, CParticleObject*);
}

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_00228a68);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_00228b08);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_00228b88);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_00228dc0);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_00228e00);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_00228e88);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_00228ec8);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_00228f08);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_00228f38);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", func_002293A0);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_002293a8);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_00229418);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_002294a8);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022bd50);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", func_0022BE20);

extern "C" {

void FUN_0022be28(void) {
    CParticleObject* p = D_00486F58;
    while (p != 0) {
        CParticleObject* next = p->m_pNext;
        if (p->m_nRemoveTimer != 0) {
            FUN_0022bf00(&D_00486F58, &D_00486F60, p);
            p->m_nState = POBJECTSTATE_FREE;
        }
        p = next;
    }

    CParticleObject* q = D_00486F5C;
    while (q != 0) {
        CParticleObject* next = q->m_pNext;
        if (q->m_nRemoveTimer != 0) {
            FUN_0022bf00(&D_00486F5C, &D_00486F60, q);
            q->m_nState = POBJECTSTATE_FREE;
        }
        q = next;
    }
}

}
__asm__(".word 0\n.word 0\n.word 0\n");

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022bf00);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022bf60);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022bff0);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c010);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", func_0022C060);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c068);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c098);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c110);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c180);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c1d8);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c228);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", func_0022C278);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c288);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c2e0);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c4b0);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c558);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c5b8);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c630);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c6a0);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c6c8);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c6f0);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", func_0022C710);
