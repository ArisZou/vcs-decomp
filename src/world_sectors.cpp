#include "common.h"

extern "C" void FUN_0023ae78(void* p);

extern "C" void* FUN_0023ae50(void* p) {
    FUN_0023ae78(p);
    return p;
}

extern "C" void FUN_0023ae78(void* p) {
    volatile u8* q = (volatile u8*)p;
    *(volatile u16*)(q + 0x8) = 0;
    *(volatile u32*)(q + 0x0) = 0;
    *(volatile u32*)(q + 0x4) = 0;
}

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023ae88);

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_0023AFA8);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023afb0);

extern "C" void FUN_0023b0b8(void* p);

extern "C" void* FUN_0023b090(void* p) {
    FUN_0023b0b8(p);
    return p;
}

extern "C" void FUN_0023b0b8(void* p) {
    *(u32*)p = 0;
}

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023b0c0);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023b128);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023b218);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023b260);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023b2a8);

extern "C" void FUN_0023b2a8(s32, s32);

extern "C" void FUN_0023b330(void) {
    FUN_0023b2a8(1, 0xffff);
}

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_0023B350);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023b3a8);

extern "C" int FUN_0023b810(void* p, int index) {
    return **(int**)((u8*)p + 0x1c) + index * 0xc;
}

extern "C" int FUN_0023b828(void* p, int value) {
    return value;
}

extern "C" void FUN_0023b830(void* p, u32 value) {
    *(u32*)(*(u32*)((u8*)p + 0x5ac) + *(u32*)((u8*)p + 0x5bc) * 4) = value;
    *(u32*)((u8*)p + 0x5bc) = (*(u32*)((u8*)p + 0x5bc) + 1) & (*(u32*)((u8*)p + 0x5c0) - 1);
}

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023b860);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023b8e8);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023ba70);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023baf0);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023bdf8);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023bf38);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023bf70);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c018);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c0d0);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c188);

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_0023C520);

extern "C" void FUN_0023c528(void) {
}

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c530);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c5b0);

extern "C" void FUN_003cd8a0(void* p);
extern "C" void FUN_0023c530(void* p);
extern "C" void FUN_0023c5b0(void* p);

extern "C" void FUN_0023c6b0(void* p) {
    FUN_003cd8a0(p);
    for (int i = 2; i >= 0; i--) {
        FUN_0023c530(p);
        FUN_0023c5b0(p);
    }
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c700);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c728);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c820);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023ce30);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023ced0);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023cfe8);

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_0023D040);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d050);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d0b8);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d158);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d1f0);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d3a0);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d4d0);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d570);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d600);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d740);

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_0023E324);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023e328);

extern "C" void FUN_0023e3c0(s32, s32, s32, s32);
extern "C" void FUN_00175198(s32, s32);

extern "C" void FUN_0023e3a0(s32 value) {
    FUN_00175198(6, value ^ 1);
}

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023e3c0);

extern "C" void FUN_0023e470(void) {
    FUN_0023e3c0(7, 0xf0, 0xff, 1);
}

extern "C" void FUN_0023e498(void) {
    FUN_0023e3c0(7, 0x10, 0xff, 0);
}

extern "C" void FUN_0023e4c0(void) {
}

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023e4c8);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023e548);

extern "C" void FUN_002f6268(s32, s32, void*);

extern "C" void FUN_0023e6f8(void* p) {
    FUN_002f6268(0, 0x40, p);
}

extern "C" void FUN_0023e720(void* p) {
    FUN_002f6268(0, 0x10, p);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023e748);

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_002404C8);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002407b8);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002409c8);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00240ed8);

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_002411B8);

extern "C" void FUN_002411c0(void) {
}

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_002411C8);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002411d0);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241278);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002413f8);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241440);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241488);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002414e8);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002415b0);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002417d0);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002418f0);

extern "C" void FUN_002419c8(void) {
}

extern "C" void FUN_002419d0(void) {
}

extern "C" void FUN_002419d8(void* p) {
    *(u32*)((u8*)p + 0x270) |= 2;
}

extern "C" void FUN_002419e8(void* p) {
    *(u32*)((u8*)p + 0x270) |= 1;
}

extern "C" bool FUN_002419f8(void* p) {
    bool result = false;
    if (*(u32*)((u8*)p + 0x270) == 0) {
        result = *(u32*)((u8*)p + 0x27c) == 0;
    }
    return result;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241a18);

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_00241A78);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241a80);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241a88);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241b08);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241b58);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241d28);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241f00);

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_00242030);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00242078);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00242198);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002422a8);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00242368);

extern "C" void FUN_00242368(s32, s32);

extern "C" void FUN_002423a8(void) {
    FUN_00242368(1, 0xffff);
}
