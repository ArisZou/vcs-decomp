#include "CTreadable.h"

struct CPool;

inline void* operator new(u32, void* p) { return p; }

extern "C" {
    extern void* D_00490B80;
    extern CPool* gTreadablePool __asm__("D_00487AA0");
    extern u8 D_006EDDA0[];
    extern u8 D_006EDE00[];
    extern const char D_004B6E28[];

    void DeleteTreadablePoolSlot(CPool* pool, void* ptr) __asm__("FUN_0047ac20");
    void FUN_00324950(void* dst, const char* name, void* obj, s32 size);
}

CTreadable::CTreadable() {
    m_vtable = &D_00490B80;
}

extern "C" void FUN_0031abd8(CTreadable* self, s32 inChrg) {
    self->m_vtable = &D_00490B80;
    FUN_0032e5d8(self, 0);
    if (inChrg & 1) {
        CTreadable::operator delete(self);
    }
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/treadable", func_0031AC30);

void CTreadable::operator delete(void* ptr) {
    DeleteTreadablePoolSlot(gTreadablePool, ptr);
}

extern "C" void FUN_0031ac60(s32 a0, u32 a1) {
    if (a1 == 0xFFFF && a0 != 0) {
        new (D_006EDDA0) CTreadable();
        FUN_00324950(D_006EDE00, D_004B6E28, D_006EDDA0, 0x60);
    }
}

void CTreadable::StaticInitThunk(void) {
    FUN_0031ac60(1, 0xFFFF);
}
