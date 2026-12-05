#include "common.h"
#include "powerups.h"

extern "C" {
    void FUN_0030b3a0(s32, s32);
    void FUN_0030c230(s32, s32);
    void FUN_00312b98(s32, s32);
    void FUN_00310e90(void);
    void* FUN_00471400(void);
    void* FUN_003b5ba8(void*);
    void FUN_003b5bd8(void*, u32);
    void FUN_003ce260(void*);
    void FUN_002589a8(u8*, s32, u32*);
    extern u32 D_004CD104;
}

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00307900);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003087b8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003095d8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00309ae0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030a150);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030a318);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030a468);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030a520);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030a628);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030a700);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030a7d0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030a9e8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030aac8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030ad28);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030ae08);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030ae70);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030ae98);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030b280);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030b2d0);

INCLUDE_ASM("asm/nonmatchings/powerups", func_0030B368);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030b3a0);

extern "C" void FUN_0030b3f8(void) {
    FUN_0030b3a0(1, 0xffff);
}

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030b418);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030b450);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030b4a0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030b518);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030b5e0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030b628);

extern "C" void FUN_0030b698(void) {
}

INCLUDE_ASM("asm/nonmatchings/powerups", func_0030B6A0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030b6a8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030b9d8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030bc70);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030bd98);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030be60);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030bf90);

INCLUDE_ASM("asm/nonmatchings/powerups", func_0030C088);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c230);

extern "C" void FUN_0030c298(void) {
    FUN_0030c230(1, 0xffff);
}

extern "C" void FUN_0030c2b8(u32, u32, PowerUpCommand*);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c2b8);

extern "C" void FUN_0030c2e8(u8 a, PowerUpCommand* cmd) {
    u8 v = a;
    FUN_0030c2b8((u32)&v, 1, cmd);
}

extern "C" void FUN_0030c310(u32 a, PowerUpCommand* cmd) {
    u32 v = a;
    FUN_0030c2b8((u32)&v, 4, cmd);
}

extern "C" void FUN_0030c338(u32 a, PowerUpCommand* cmd) {
    u32 v = a;
    FUN_0030c2b8((u32)&v, 4, cmd);
}

extern "C" void FUN_0030c360(u32 a, f32 f) {
    f32 v = f;
    FUN_0030c2b8((u32)&v, 4, (PowerUpCommand*)a);
}

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c388);

extern "C" void FUN_0030c400(u8* p, PowerUpCommand* cmd) {
    FUN_0030c310(*(u32*)(p + 0x2c), cmd);
    FUN_0030c2b8(*(u32*)(p + 0xc), *(u32*)(p + 0x2c) << 3, cmd);
}

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c448);

extern "C" void FUN_0030c4f0(u8* p, PowerUpCommand* cmd) {
    FUN_0030c310(*(u32*)(p + 0x30), cmd);
    FUN_0030c2b8(*(u32*)(p + 0x14), *(u32*)(p + 0x30) << 2, cmd);
}

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c538);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c5b8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c6e0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c798);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c860);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c8a8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c8d4);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c900);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c940);

INCLUDE_ASM("asm/nonmatchings/powerups", func_0030C960);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c978);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c984);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030c990);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030cce0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030ce00);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030ce50);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030cf40);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030d018);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030d0e0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030d1e0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030d308);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030d3c0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030d4c8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030d548);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030d5b8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030d8f8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030dad8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030e2d0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030eaf0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030f420);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030f4b0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030f520);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030f848);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030f930);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030f9b0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030fa30);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030faf0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030fba0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030fc80);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030fdf8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_0030fe80);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003100d8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310168);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310238);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310330);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310378);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310460);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003104c8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003105a0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003106a8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310750);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310840);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003108b8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003109c8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310a20);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310b60);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310bb8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310e00);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310e90);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00310ef8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00311150);

extern "C" u64 FUN_003111e8(s32 a, u32 b) {
    FUN_002589a8((u8*)a, b, (u32*)(a + 0x10));
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00311208);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00311350);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003113e0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00311460);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003114d8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00311678);

extern "C" u64 FUN_00311708(void) {
    FUN_00310e90();
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00311728);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00311820);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003119c0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00311a18);

INCLUDE_ASM("asm/nonmatchings/powerups", func_00311CA8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00311cb0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00311db8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00312070);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00312450);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00312560);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003127e0);

INCLUDE_ASM("asm/nonmatchings/powerups", func_00312820);

INCLUDE_ASM("asm/nonmatchings/powerups", func_00312AF8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00312b00);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00312b40);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00312b98);

extern "C" void FUN_00312cb0(void) {
    FUN_00312b98(1, 0xffff);
}
__asm__(".section .text\n\tnop\n\tnop\n");

INCLUDE_ASM("asm/nonmatchings/powerups", func_00312CD8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00312ce0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003132b0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00313318);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00313390);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003133f0);

extern "C" s32 FUN_00313450(void) {
    u32 v = (D_004CD104 & 0x7fff) >> 1;
    if (v < 12000) {
        return 2;
    }
    return 0x3c17 < v;
}
__asm__(".section .text\n\tnop\n");

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00313480);

extern "C" u64 FUN_003155b8(void) {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003155c0);

INCLUDE_ASM("asm/nonmatchings/powerups", func_00315690);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003156a0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003156f8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003157b0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003157e0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_003159d8);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00315a50);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00315ae0);

extern "C" s32 FUN_00315b70(u8* p) {
    void* v = FUN_00471400();
    FUN_003b5bd8(v, *(u32*)(p + 4));
    return 1;
}

extern "C" s32 FUN_00315ba8(void) {
    u8* p = (u8*)FUN_00471400();
    *(s8*)(p + 0x24) = -1;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00315bd0);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00315c88);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00315d78);

extern "C" u64 FUN_00315e00(void) {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00315e08);

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00315e60);

extern "C" s32 FUN_00315e90(void) {
    void* p = FUN_00471400();
    p = FUN_003b5ba8(p);
    FUN_003ce260(p);
    return 1;
}

extern "C" s32 FUN_00315ec0(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/powerups", FUN_00315ec8);

extern "C" s32 FUN_00315f28(void) {
    u8* p = (u8*)FUN_00471400();
    *(u32*)(p + 0x58) = 1;
    return 1;
}
