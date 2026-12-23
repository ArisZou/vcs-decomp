#include "CTreadable.h"

struct CPool;

inline void* operator new(u32, void* p) { return p; }

extern "C" {
    extern void* CTreadable_vtable __asm__("D_00490B80");
    extern CPool* gTreadablePool __asm__("D_00487AA0");
    extern u8 gTreadableStaticObj[] __asm__("D_006EDDA0");
    extern u8 gTreadableStaticReg[] __asm__("D_006EDE00");
    extern const char gTreadableName[] __asm__("D_004B6E28");

    void DeleteTreadablePoolSlot(CPool* pool, void* ptr) __asm__("FUN_0047ac20");
    void RegisterStaticObject(void* dst, const char* name, void* obj, s32 size) __asm__("FUN_00324950");
    void CTreadable_dtor(CTreadable* self, s32 inChrg) __asm__("FUN_0031abd8");
    void CTreadable_StaticInit(s32 a0, u32 a1) __asm__("FUN_0031ac60");
}

CTreadable::CTreadable() {
    m_vtable = &CTreadable_vtable;
}

extern "C" void CTreadable_dtor(CTreadable* self, s32 inChrg) {
    self->m_vtable = &CTreadable_vtable;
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

extern "C" void CTreadable_StaticInit(s32 a0, u32 a1) {
    if (a1 == 0xFFFF && a0 != 0) {
        new (gTreadableStaticObj) CTreadable();
        RegisterStaticObject(gTreadableStaticReg, gTreadableName, gTreadableStaticObj, 0x60);
    }
}

void CTreadable::StaticInitThunk(void) {
    CTreadable_StaticInit(1, 0xFFFF);
}
