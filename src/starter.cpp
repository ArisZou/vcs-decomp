#include "common.h"

struct StarterPair {
    u32 a;
    u32 b;
};

struct StarterObj {
    u64 vif0;         // 0x00
    u32 vif1;         // 0x08
    u32 vif2;         // 0x0C
    s32 progIdx;      // 0x10
    u32 pad14;        // 0x14
    StarterPair p[7]; // 0x18..0x4F
    s32 field50;      // 0x50
};

struct EmptySubObj {
    EmptySubObj() {}
};

extern "C" {
    extern u32 Starter_ProgramCount __asm__("D_004CD108");
    extern StarterPair Starter_SourcePrograms[] __asm__("D_00728A40");
    extern StarterPair Starter_ResolvedPrograms[7] __asm__("D_00728A48");
    extern u32 VU1ProgramAddresses[] __asm__("D_00481888");
    extern u8 VU1MicrocodeStart[] __asm__("func_002AC130");
    extern u8 VU1DataStart[] __asm__("D_004947B0");
    extern u8 VU1DataEnd[] __asm__("D_00494A10");
    extern void* BaseObj_vtable __asm__("D_0048F200");
    extern void* DerivedObj_vtable __asm__("D_0048F1F0");

    void CDummyObject_StaticInit(s32 a0, u32 a1) __asm__("FUN_00102cc0");
    void FreeMemory(void* ptr) __asm__("FUN_002bd1a8");
    u32 VU1Program_Find(s32 a0, u32 a1, u32* a2) __asm__("FUN_0017a748");
    void BaseObj_Construct(void* a0) __asm__("FUN_00367340");

    void Starter_StaticInitThunk(void) __asm__("FUN_00102d18");
    void* Starter_Init(StarterObj* a0, s32 a1) __asm__("FUN_00102d38");
    void Starter_Destructor(void* a0, s32 a1) __asm__("FUN_00102d48");
    void Starter_Clear(void) __asm__("FUN_00102d70");
    void Starter_AddProgram(StarterObj* a0, u32 a1) __asm__("FUN_00102d80");
    void Starter_BuildPacket(u32* a0) __asm__("FUN_00102de0");
}

struct BaseObj {
    u32 f0;
    void* vtbl;
    BaseObj() {
        BaseObj_Construct(this);
        vtbl = &BaseObj_vtable;
    }
};

struct DerivedObj : BaseObj {
    EmptySubObj arr[4];  // 0x008..0x00B
    u8 pad[0x294];       // 0x00C..0x29F
    u32 f2A0;            // 0x2A0
    u32 f2A4;            // 0x2A4
    u32 f2A8;            // 0x2A8
    DerivedObj() __asm__("FUN_00102ea0");
};

extern "C" void Starter_StaticInitThunk(void) {
    CDummyObject_StaticInit(1, 0xFFFF);
}

extern "C" void* Starter_Init(StarterObj* a0, s32 a1) {
    a0->field50 = a1;
    return a0;
}

extern "C" void Starter_Destructor(void* a0, s32 a1) {
    if (a1 & 1) {
        FreeMemory(a0);
    }
}

extern "C" void Starter_Clear(void) {
    Starter_ProgramCount = 0;
}

extern "C" void Starter_AddProgram(StarterObj* a0, u32 a1) {
    u32 local;
    u32 res = VU1Program_Find(a0->field50, a1, &local);
    if (res != 0xFFFFFFFF) {
        s32 idx = Starter_ProgramCount;
        Starter_ResolvedPrograms[idx].a = res;
        Starter_ResolvedPrograms[idx].b = local;
        Starter_ProgramCount = idx + 1;
    }
}

extern "C" void Starter_BuildPacket(u32* a0) {
    a0[4] = (u32)(VU1ProgramAddresses[Starter_ProgramCount] - (u32)VU1MicrocodeStart) >> 3;
    StarterPair* dst = (StarterPair*)&a0[18];
    StarterPair* src = &Starter_SourcePrograms[Starter_ProgramCount];
    for (u32 i = 0; i < Starter_ProgramCount; i++) {
        *dst = *src;
        src--;
        dst--;
    }
    a0[3] = ((u32)(VU1DataEnd - VU1DataStart) >> 4) | 0x6C040000;
    a0[2] = 0x01000101;
    ((u64*)a0)[0] = 0x60000004ULL;
}

DerivedObj::DerivedObj() {
    vtbl = &DerivedObj_vtable;
    f2A0 = 0;
    f2A4 = 0;
    f2A8 = 0;
}
