#include "common.h"

extern "C" {

s32 FUN_003f4600(void* self, s32 component, u32* group, u8* subComp);
void FUN_003f46a8(void* self);
void FUN_003f4700(void* self, u32 light, u32 status);
s32 FUN_003f4730(void* self, u32 light);
void FUN_003f4748(void* self, u32 panel, u32 status);
s32 FUN_003f4778(void* self, u32 panel);
void FUN_003f4790(void* self, s32 wheel, u8 status);
s32 FUN_003f47a0(void* self, s32 wheel);
void FUN_003f47b0(void* self, s32 door, u32 status);
s32 FUN_003f4818(void* self, s32 door);
void FUN_003f4828(void* self, u32 status);
u8 FUN_003f4848(void* self);
s32 FUN_003f4850(void* self, u8 door);
bool FUN_003f48b0(void* self, f32 unused);
s32 FUN_003f48c0(void* self, u8 panel);
s32 FUN_003f4920(void* self, u8 wheel);
void FUN_003f4bc0(void* self, s32 idx, u32 status);
s32 FUN_003f4bf0(void* self, s32 idx);
s32 FUN_003f4c08(void* self, u8 idx);

s32 FUN_003f4600(void* self, s32 component, u32* group, u8* subComp) {
    *subComp = 0xFE;
    if (component >= 0xB) {
        if (component >= 0x10)
            *group = 0;
        else
            *group = 5;
        *subComp = component - 0xB;
        return 1;
    } else if (component >= 5) {
        if (component == 5)
            *group = 3;
        else if (component == 6)
            *group = 4;
        else
            *group = 2;
        *subComp = component - 5;
        return 1;
    } else if (component > 0) {
        *group = 1;
        *subComp = component - 1;
        return 1;
    } else if (component >= 0) {
        *group = 6;
        *subComp = 0;
        return 1;
    }
    return 0;
}

void FUN_003f46a8(void* self) {
    u8* p = (u8*)self;
    p[5] = 0;
    {
        u8* q = p + 9;
        for (s32 i = 3; i >= 0; i--) {
            *q = 0;
            q--;
        }
    }
    {
        s32 i = 5;
        u8* q = p + 0xF;
        for (; i >= 0; i--) {
            *q = 0;
            q--;
        }
    }
    *(u32*)(p + 0x10) = 0;
    *(u32*)(p + 0x14) = 0;
}

void FUN_003f4700(void* self, u32 light, u32 status) {
    u8* p = (u8*)self;
    u32 shift = (light << 1) & 0xFF;
    *(u32*)(p + 0x10) = (*(u32*)(p + 0x10) & ~(3u << shift)) | (status << shift);
}

s32 FUN_003f4730(void* self, u32 light) {
    return (*(u32*)((u8*)self + 0x10) >> (light << 1)) & 3;
}

void FUN_003f4748(void* self, u32 panel, u32 status) {
    u8* p = (u8*)self;
    u32 shift = (panel << 2) & 0xFF;
    *(u32*)(p + 0x14) = (*(u32*)(p + 0x14) & ~(0xFu << shift)) | (status << shift);
}

s32 FUN_003f4778(void* self, u32 panel) {
    return (*(u32*)((u8*)self + 0x14) >> (panel << 2)) & 0xF;
}

void FUN_003f4790(void* self, s32 wheel, u8 status) {
    *(u8*)((u8*)self + wheel + 6) = status;
}

s32 FUN_003f47a0(void* self, s32 wheel) {
    return *(u8*)((u8*)self + wheel + 6);
}

void FUN_003f47b0(void* self, s32 door, u32 status) {
    u8* p = (u8*)self;
    *(u8*)((u8*)self + door + 10) = status;
    if (p[4] == 0)
        return;
    if ((p[4] & 1) == 0) {
    } else if (door == 0) {
        if (status == 1)
            goto inc;
    }
    if ((p[4] & 2) == 0)
        return;
    if (door != 1)
        return;
    if (status != 2)
        return;
inc:
    u8* q = p + 10;
    q[door] = q[door] + 1;
}

s32 FUN_003f4818(void* self, s32 door) {
    return *(u8*)((u8*)self + door + 10);
}

void FUN_003f4828(void* self, u32 status) {
    u8* p = (u8*)self;
    if (status > 0xFA)
        p[5] = 0xFA;
    else
        p[5] = status;
}

u8 FUN_003f4848(void* self) {
    return ((u8*)self)[5];
}

s32 FUN_003f4850(void* self, u8 door) {
    s32 status = FUN_003f4818(self, door);
    if (status == 3)
        return 0;
    FUN_003f47b0(self, door, status + 1);
    return 1;
}

}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f48b0);

extern "C" {

s32 FUN_003f48c0(void* self, u8 panel) {
    u8 status = (u8)FUN_003f4778(self, panel);
    if (status == 3)
        return 0;
    FUN_003f4748(self, panel, (u8)(status + 1));
    return 1;
}

s32 FUN_003f4920(void* self, u8 wheel) {
    u8 status = FUN_003f47a0(self, wheel);
    if (status == 2)
        return 0;
    FUN_003f4790(self, wheel, (u8)(status + 1));
    return 1;
}

}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f4980);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f4af8);

extern "C" {

void FUN_003f4bc0(void* self, s32 idx, u32 status) {
    u8* p = (u8*)self;
    u32 shift = ((idx - 0xC) << 1) & 0xFE;
    *(u32*)(p + 0x14) = (*(u32*)(p + 0x14) & ~(3u << shift)) | (status << shift);
}

s32 FUN_003f4bf0(void* self, s32 idx) {
    return (*(u32*)((u8*)self + 0x14) >> ((idx - 0xC) << 1)) & 3;
}

s32 FUN_003f4c08(void* self, u8 idx) {
    u8 status = (u8)FUN_003f4bf0(self, idx);
    if (status == 2)
        return 0;
    FUN_003f4bc0(self, idx, (u8)(status + 1));
    return 1;
}

}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f4c68);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f5090);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f50e8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f5300);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F5B40);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f6418);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8058);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F80D0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F8188);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f81b8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8830);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8880);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f88b8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8c40);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8ce0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8eb8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8ff0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f97b8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9c40);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9c68);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9d50);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9d90);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9db0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F9DF8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9e00);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F9E20);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9e48);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9e50);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F9E90);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9ea0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F9F28);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9f48);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F9F90);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9fa0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003fa060);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003FA118);
