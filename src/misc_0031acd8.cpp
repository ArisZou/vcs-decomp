#include "common.h"
#include "CPlaneObjList.h"
#include "misc_0031acd8.h"

extern "C" {

extern u8* gNetworkSession __asm__("D_006EDF34");
extern u8 D_006EDE10[];
extern const char D_004B6E90[];
extern u8 D_00490C80[];

void CSprite2d_ctor(void* p) __asm__("FUN_003dfb58");
void FUN_002af6c8(void* p);

u32 StrLen(const char* s) __asm__("FUN_0045d680");
void StrBuf_Assign(void* dst, const char* name, u32 value) __asm__("FUN_0046f8c0");

CPlaneObj* FUN_0031bb00(CPlaneObjList* self, u8 id);
s32 FUN_0031b868(CPlaneObj* p);

INCLUDE_ASM("asm/nonmatchings/misc_0031acd8", FUN_0031acd8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0031acd8", FUN_0031ad70);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0031acd8", FUN_0031adc8);

void FUN_0031ae30(void) {
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0031acd8", FUN_0031ae38);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0031acd8", FUN_0031b2f8);

s32 func_0031B690(void) {
    return 1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0031acd8", func_0031B698);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0031acd8", FUN_0031b6a0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0031acd8", FUN_0031b830);

s32 FUN_0031b868(CPlaneObj* p) {
    if (p->m_nId == *(u16*)(gNetworkSession + 0x3C)) {
        return 1;
    }
    if (p->m_n2C == 0) {
        return 0;
    }
    return p->m_n30 == 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0031acd8", FUN_0031b8a8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0031acd8", FUN_0031b8f0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0031acd8", FUN_0031b9a0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0031acd8", func_0031BA08);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0031acd8", FUN_0031ba18);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0031acd8", FUN_0031bb00);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0031acd8", func_0031BB60);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0031acd8", FUN_0031bb68);

s32 FUN_0031bc00(CPlaneObjList* self, u8 id) {
    CPlaneObj* p = FUN_0031bb00(self, id);
    if (p == 0) {
        return 0;
    }
    return FUN_0031b868(p);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0031acd8", func_0031BC38);

s32 FUN_0031bc60(void) {
    return 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0031acd8", func_0031BC68);

void FUN_0031bc70(s32 a, s32 b) {
    if (b == 0xFFFF && a != 0) {
        const char* name = D_004B6E90;
        u8* buf = D_006EDE10;
        u32 id = StrLen(name);
        StrBuf_Assign(buf, name, id);
    }
}

void FUN_0031bcc8(void) {
    FUN_0031bc70(1, 0xFFFF);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0031acd8", func_0031BCE8);

CPlaneObjManager* FUN_0031bcf0(CPlaneObjManager* self) {
    self->m_pVtable = (void*)D_00490C80;
    u32* p = self->m_n2AE4;
    s32 n = 0x47;
    do {
        n--;
        CSprite2d_ctor(p);
        p++;
    } while (n != -1);
    FUN_002af6c8(&self->m_n2C04);
    FUN_002af6c8(&self->m_n2C07);
    self->m_n2C0C = 0xD1;
    self->m_n2C0D = 0;
    self->m_n2C0E = 0;
    self->m_n2C10 = 0;
    self->m_n2C12 = 0;
    self->m_n2C14 = 0;
    self->m_n2C18 = 0;
    self->m_n2C34 = 0;
    return self;
}

}
