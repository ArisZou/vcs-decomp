#include "common.h"
#include "CVector.h"

extern "C" {
    void* FUN_002bb740(void* self);
    void FUN_002bb768(void* self, void* buf, s32 size, s32 unk);
    void* FUN_002bd178(s32 size);
    void FUN_002bd1a8(void* ptr);
    void FUN_002c01f8(void* obj, void* callback, void* data);
    void FUN_002f73d8(void);
    void FUN_002f5560(void* a);
    void FUN_002e5e88(int* a, s32 b, s64 c);
    void FUN_002e5f50(int a, s32 b);
    void FUN_002e6220(s64 a, s64 b);
    void FUN_002eba08(s64 a, s64 b);
    void FUN_00408f20(void* value);

    u8* FUN_002e56d8(u8* self);
    u8* FUN_002e5710(u8* self);
    void FUN_002e6050(u8* self);
    void FUN_002e6110(u8* self);
}

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e3568);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4278);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e43c8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4428);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e45a8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4a60);

extern "C" s32 FUN_002e4ac8(u8* self, s32 index) {
    return *(s32*)(self + 0x10) + index * 0x50;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4ae0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4b88);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4bd0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4c20);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4cb8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4d38);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4ef0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e5250);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e52a8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e55d0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e5628);

extern "C" u8* FUN_002e5658(u8* self) {
    FUN_002bb740(self);
    *(u32*)(self + 0x12C) = 0;
    *(u32*)(self + 0x130) = 0;
    return self;
}

extern "C" void FUN_002e5688(u8* self) {
    void* buf = FUN_002bd178(0x567000);
    *(void**)(self + 0x130) = buf;
    FUN_002bb768(self, buf, 0x567000, 0);
    *(s32*)(self + 0x12C) = 1;
}

extern "C" u8* FUN_002e56d8(u8* self) {
    FUN_002e5e88((int*)(self + 0x14), 2, 1);
    return self;
}

extern "C" u8* FUN_002e5710(u8* self) {
    FUN_002e5f50((int)(self + 0x14), 2);
    return self;
}

extern "C" void FUN_002e5740(u8* self) {
    FUN_002c01f8(self, (void*)FUN_002e56d8, NULL);
}

extern "C" void FUN_002e5768(u8* self) {
    FUN_002c01f8(self, (void*)FUN_002e5710, NULL);
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e5790);

extern "C" u8* FUN_002e58b8(u8* self) {
    s32** p = (s32**)self;
    if (**p != 0) {
        FUN_00408f20((void*)**p);
        **p = 0;
    }
    return self;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e5900);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e5e88);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e5f50);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e6050);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e6110);

extern "C" void FUN_002e61c8(u8* self) {
    FUN_002c01f8(self, (void*)FUN_002e6050, NULL);
}

extern "C" void FUN_002e61f0(u8* self) {
    FUN_002c01f8(self, (void*)FUN_002e6110, NULL);
}

extern "C" void FUN_002e6218(void) {
}

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e6220);

extern "C" void FUN_002e62c8(void) {
    FUN_002e6220(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e62e8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e6460);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e64b8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e7068);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e7600);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e8368);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e8aa0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e9970);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e9bd0);

INCLUDE_ASM("asm/nonmatchings/empire2", func_002E9C20);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e9c50);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e9d00);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e9fb0);

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EA048);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ea050);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ea060);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ea400);

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EA6A0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ea6a8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ea700);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eaaf8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eabb8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eb058);

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EB1B0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eb1b8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eb720);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eb9b0);

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EB9D8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eba08);

extern "C" void FUN_002eba70(void) {
    FUN_002eba08(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eba90);

extern "C" void FUN_002ebeb8(void) {
}

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ebec0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ebf58);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ebfb8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec018);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec070);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec0e0);

extern "C" void FUN_002ec1a8(u8* self, CVectorPad* a, CVectorPad* b) {
    __asm__("lq $2, 0(%0)\n\tsq $2, 0x40(%1)" : : "r"(a), "r"(self) : "$2", "memory");
    __asm__("lq $3, 0(%0)\n\tsq $3, 0x50(%1)" : : "r"(b), "r"(self) : "$3", "memory");
}

extern "C" void FUN_002ec1c0(void) {
    FUN_002f73d8();
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec1e0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec360);

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EC520);

extern "C" void FUN_002ec528(u8* self) {
    *(u32*)(self + 0x74) ^= 1;
}

extern "C" void FUN_002ec538(u8* self, u32 value) {
    *(u32*)(self + 0x80) = value;
}

extern "C" void FUN_002ec540(u8* self, u8 value) {
    *(u8*)(self + 0x84) = value;
}

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec548);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec588);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec5e8);

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EC610);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec618);

extern "C" void FUN_002ec690(u8* self, u32 value) {
    *(u32*)(self + 0x16B0) = value;
}

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec698);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec848);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec8b0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec8f8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ed838);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ed8e8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ed948);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002edca8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002edcd8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002edda0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002edf98);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ee0c8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ee188);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ee4c0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ee5c8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ee6f0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eea28);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eeed0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eef40);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eefe8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ef1e8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ef390);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ef430);

extern "C" void* FUN_002ef490(void* self) {
    return self;
}

extern "C" void FUN_002ef498(void* self, u32 flags) {
    if (flags & 1) {
        FUN_002bd1a8(self);
    }
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ef4c0);

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EF5E0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ef5e8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ef6a8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002efeb0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f0128);

INCLUDE_ASM("asm/nonmatchings/empire2", func_002F0168);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f0178);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f01a8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f01c8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f0360);

INCLUDE_ASM("asm/nonmatchings/empire2", func_002F0760);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f0768);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f07b8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f0918);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f0950);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f09b0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f0a10);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f0a68);
