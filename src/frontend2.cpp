#include "common.h"
#include "FrontendMenu.h"

extern "C" {

extern u8 D_0050DEF8[];
extern u8 D_0048A968[];
extern u8 D_00520F90[];

void FUN_003cfae0(void* self);
void FUN_002586b0(void* self, u64 arg, void* p);
void FUN_003cc210(void* self);
void FUN_003cd8d0(int a, int b);
void FUN_00254b90(void* self, void* p, int n, void* dst);
void FUN_00317ae0(void* p);
void FUN_003cd710();
void FUN_003cd058(void* a, void* b, void* c, void* d);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cc198);

u8 func_003CC208(CMenuWidget* self) {
    return self->m_nType;
}

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cc210);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cc2b8);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cc4d8);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cc580);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cc6d0);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003ccd30);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003ccda0);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003ccf70);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cd058);

INCLUDE_ASM("asm/nonmatchings/frontend2", func_003CD180);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cd208);

void FUN_003cd4e0(CMenuWidget* self) {
    FUN_003cc210(self);
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cd500);

void FUN_003cd5c0(void* a, void* b, u32* c) {
    c[1] = 0;
    c[0] = 0;
    c[2] = 0;
    FUN_003cd058(a, b, c + 3, c + 4);
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cd5f0);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cd678);

INCLUDE_ASM("asm/nonmatchings/frontend2", func_003CD708);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cd710);

void FUN_003cd8a0() {
    FUN_00317ae0(D_00520F90);
    FUN_003cd710();
}

INCLUDE_ASM("asm/nonmatchings/frontend2", func_003CD8C8);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cd8d0);

void FUN_003cd950() {
    FUN_003cd8d0(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/frontend2", func_003CD970);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cd978);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cdae0);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cdc58);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cddd0);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cde90);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cdf20);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cdff8);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003ce068);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003ce150);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003ce1f8);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003ce260);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003ce330);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003ce370);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003ce3d8);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003ce550);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cf4e0);

void FUN_003cf570(CMenuWidget* self, s32 value) {
    if ((u32)(value - 2) < 2)
        self->m_nState = value;
}

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cf588);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cf618);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cf700);

INCLUDE_ASM("asm/nonmatchings/frontend2", func_003CF838);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cf8a8);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cf9d8);

CVectorPad* FUN_003cfa80(CVectorPad* out, CMenuWidget* self) {
    FUN_003cfae0(self);
    CVectorPad* vec = (CVectorPad*)((char*)self + 0x30);
    out->x = vec->x;
    out->y = vec->y;
    out->z = vec->z;
    out->pad = vec->pad;
    return out;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cfae0);

u8* func_003CFCD0(u8* dst, u8* src) {
    __builtin_memcpy(dst, src + 0xC, 8);
    return dst;
}

INCLUDE_ASM("asm/nonmatchings/frontend2", func_003CFCE8);

f32 FUN_003cfd48(CMenuWidget* self) {
    return self->m_fValue;
}

u32 FUN_003cfd50(CMenuWidget* self) {
    FUN_003cfae0(self);
    return self->m_nId;
}

void FUN_003cfd78(CMenuWidget* self) {
    self->m_nFlags |= 0x100000000ULL;
    self->m_nFlags |= 0x200000000ULL;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cfda0);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003cffc0);

void func_003D00D0(void*, void*, u32* out) {
    out[1] = 0;
}

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d00d8);

u64 func_003D0258() {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/frontend2", func_003D0260);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d0370);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d03b0);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d0860);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d0910);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d0af0);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d0b80);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d0bc8);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d0c80);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d0e98);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d0f70);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1048);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1128);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d11c8);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1240);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1298);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1370);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1490);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d15c8);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d16a8);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1788);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d17d8);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1828);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d18e8);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1988);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1a28);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1b28);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1b98);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1c90);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1d70);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1dd8);

u64 FUN_003d1e20(CMenuWidget* self, u64 arg) {
    FUN_002586b0(self, arg, self->m_pad10);
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1e40);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1f18);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d1f98);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d2008);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d2080);

u64 FUN_003d20f8(CMenuWidget* self) {
    FUN_00254b90(self, self->m_pad10, 1, D_0050DEF8);
    *(f32*)D_0048A968 = *(f32*)D_0050DEF8;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d2138);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d2248);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d2328);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d23f8);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d2500);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d2558);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d25c8);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d26c8);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d27a8);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d2808);

INCLUDE_ASM("asm/nonmatchings/frontend2", FUN_003d2880);

}
