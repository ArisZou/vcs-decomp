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
    extern u32 D_004CD108;
    extern StarterPair D_00728A40[];
    extern StarterPair D_00728A48[7];
    extern u32 D_00481888[];
    extern u8 func_002AC130[];
    extern u8 D_004947B0[];
    extern u8 D_00494A10[];
    extern void* D_0048F200;
    extern void* D_0048F1F0;

    void FUN_00102cc0(s32 a0, u32 a1);
    void FreeMemory(void* ptr) __asm__("FUN_002bd1a8");
    u32 FUN_0017a748(s32 a0, u32 a1, u32* a2);
    void FUN_00367340(void* a0);
}

struct BaseObj {
    u32 f0;
    void* vtbl;
    BaseObj() {
        FUN_00367340(this);
        vtbl = &D_0048F200;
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

extern "C" void FUN_00102d18(void) {
    FUN_00102cc0(1, 0xFFFF);
}

extern "C" void* FUN_00102d38(StarterObj* a0, s32 a1) {
    a0->field50 = a1;
    return a0;
}

extern "C" void FUN_00102d48(void* a0, s32 a1) {
    if (a1 & 1) {
        FreeMemory(a0);
    }
}

extern "C" void FUN_00102d70(void) {
    D_004CD108 = 0;
}

extern "C" void FUN_00102d80(StarterObj* a0, u32 a1) {
    u32 local;
    u32 res = FUN_0017a748(a0->field50, a1, &local);
    if (res != 0xFFFFFFFF) {
        s32 idx = D_004CD108;
        D_00728A48[idx].a = res;
        D_00728A48[idx].b = local;
        D_004CD108 = idx + 1;
    }
}

extern "C" void FUN_00102de0(u32* a0) {
    a0[4] = (u32)(D_00481888[D_004CD108] - (u32)func_002AC130) >> 3;
    StarterPair* dst = (StarterPair*)(a0 + 18);
    StarterPair* src = &D_00728A40[D_004CD108];
    for (u32 i = 0; i < D_004CD108; i++) {
        *dst = *src;
        src--;
        dst--;
    }
    a0[3] = ((u32)(D_00494A10 - D_004947B0) >> 4) | 0x6C040000;
    a0[2] = 0x01000101;
    *(u64*)a0 = 0x60000004ULL;
}

DerivedObj::DerivedObj() {
    vtbl = &D_0048F1F0;
    f2A0 = 0;
    f2A4 = 0;
    f2A8 = 0;
}
