#include "common.h"
#include "CVector.h"
#include "misc_00288c80.h"
#include "misc_00318ce0.h"

extern "C" {
    extern u8 D_006EDD30[];
    extern u32 gMoviePlayerBuffer __asm__("D_00486B08");
    extern s32 D_004883D8;
    extern s32 TheCamera_m_WideScreenOn __asm__("D_006F4D14");
    extern u8 D_00673094[];
    extern s32 D_006730A0;
    extern CVectorPad D_006EDD70;
    extern CVectorPad D_006EDD80;
    extern RawWord4 D_004B6DE0;

    void FUN_00318cd0(void*);
    void FUN_003199a8(void);
    void FUN_00318f80(void);
    void FUN_00319058(void);

    void FUN_0031a148(int, int);

    s32 GetIpuStreamWriteBuffers(void*, s32*, s32*, s32*, s32*) __asm__("FUN_00273a98");
    s32 AdvanceIpuStreamWrite(void*, s32) __asm__("FUN_00273b90");
    s32 IpuStreamClose(void*) __asm__("FUN_00274228");
    s32 IpuStreamGetPos(void*) __asm__("FUN_00274280");
    s32 IpuStreamPause(void*) __asm__("FUN_00273de8");
    s32 IpuStreamResume(void*) __asm__("FUN_00273ef8");
    s32 IpuStreamCommit(void*) __asm__("FUN_00273be8");
    u32 ResetIpuStreamBuffer(u32*) __asm__("FUN_00273938");
    void IpuStreamAlignBlock(void*) __asm__("FUN_002742d0");
    s32 AudioStreamPollPts(void*, void*) __asm__("FUN_00274598");
    s32 EnqueueAudioStreamPts(void*, void*) __asm__("FUN_00274488");
    s32 FUN_004570c8(void);
    void FUN_0040dc30(void);
    void* MemCpy(void*, const void*, u32) __asm__("FUN_0045ce10");
    s32 FUN_00452e78(void*);
    s32 FUN_00452f68(void*);
    void FUN_00452320(void);
    s32 FUN_00452f80(void*, s32, void*, s32);
    void InitIpuStreamBuffer(void*, void*, void*, void*, void*, void*) __asm__("FUN_002738c0");
    s32 FUN_0031a500(void*);
    s32 func_0031A980(void);
    s32 FUN_0031a988(void);
    s32 func_0031A9C0(void);
    s32 func_0031A9F0(void);
    s32 FUN_0031aa20(void*, char*);
    s32 FUN_0031aa70(s32, s32, s32, s32, s32, s32, s32, s32);
    void FUN_0031a780(void*);
    void FUN_00288cd0(StreamBufferQueue*);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_00318ce0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", func_00318DE0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_00318de8);

extern "C" void FUN_00318f20(void) {
    *(u32*)(D_006EDD30) = 0;
    *(u32*)(D_006EDD30 + 0x30) = 0;
}

extern "C" void FUN_00318f38(void) {
    if (D_004883D8 != 0) {
        FUN_003199a8();
    }
    if (TheCamera_m_WideScreenOn == 0) {
        FUN_00318f80();
        FUN_00319058();
    }
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_00318f80);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_00319058);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", func_00319658);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_00319678);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_00319878);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_003199a8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_0031a148);

extern "C" void FUN_0031a1a0(void) {
    FUN_0031a148(1, 0xFFFF);
}

struct CVec3 { f32 x, y, z; };

extern "C" void FUN_0031a1c0(CVec3* dst, CVec3* src, f32 f) {
    *(f32*)((char*)dst + 0xC) = f;
    *dst = *src;
}

struct CVec3b { f32 x, y, z; };

extern "C" void FUN_0031a1e0(CVec3b* dst, CVec3b* src, f32 f, u8 a, u8 b) {
    *(f32*)((char*)dst + 0xC) = f;
    *dst = *src;
    *(u8*)((char*)dst + 0x10) = a;
    *(u8*)((char*)dst + 0x11) = b;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_0031a208);

extern "C" s32 FUN_0031a398(void* p, void* u1, void* u2, void* a4, void* a5, void* a6, void* a7, void* a8) {
    FUN_00452320();
    FUN_00452f80(p, 0, (void*)func_0031A980, 0);
    FUN_00452f80(p, 1, (void*)FUN_0031a988, 0);
    FUN_00452f80(p, 2, (void*)func_0031A9C0, 0);
    FUN_00452f80(p, 3, (void*)func_0031A9F0, 0);
    FUN_00452f80(p, 5, (void*)FUN_0031aa20, 0);
    FUN_0031a500(p);
    InitIpuStreamBuffer((char*)p + 0x48, a4, a5, a6, a7, a8);
    return 1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", func_0031A498);

extern "C" s32 FUN_0031a4a0(void) {
    FUN_004570c8();
    return 1;
}

extern "C" s32 FUN_0031a4c0(void* p, s32* out0, s32* out1, s32* out2, s32* out3) {
    return GetIpuStreamWriteBuffers((char*)p + 0x48, out0, out1, out2, out3);
}

extern "C" s32 FUN_0031a4e0(void* p, s32 n) {
    return AdvanceIpuStreamWrite((char*)p + 0x48, n);
}

extern "C" s32 FUN_0031a500(void* p) {
    *(s32*)((char*)p + 0xA8) = 0;
}

extern "C" s32 FUN_0031a508(void* p) {
    IpuStreamClose((char*)p + 0x48);
    FUN_00452e78(p);
    return 1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", func_0031A540);

extern "C" s32 FUN_0031a548(void* p) {
    return *(s32*)((char*)p + 0xA8);
}

extern "C" s32 FUN_0031a550(void* p, s32 v) {
    s32 old = *(s32*)((char*)p + 0xA8);
    *(s32*)((char*)p + 0xA8) = v;
    return old;
}

extern "C" void FUN_0031a560(void* p, s64 src, s64 dst, s32 size, s32 flag) {
    StreamDmaPacket packet;
    packet.m_nSrc = src;
    packet.m_nDst = dst;
    packet.m_nSize = size - *(s32*)((char*)p + 0x48);
    packet.m_nFlag = flag;
    EnqueueAudioStreamPts((void*)(gMoviePlayerBuffer + 0x672FC8), &packet);
}

extern "C" s32 FUN_0031a5a8(void* p) {
    return IpuStreamGetPos((char*)p + 0x48);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", func_0031A5C8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_0031a5d0);

extern "C" bool FUN_0031a6a8(void* p) {
    bool result = false;
    if (FUN_0031a5a8(p) == 0) {
        result = FUN_00452f68(p) != 0;
    }
    return result;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_0031a6f0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_0031a780);

extern "C" s32 func_0031A980(void) {
    return 1;
}

extern "C" s32 FUN_0031a988(void) {
    FUN_0040dc30();
    IpuStreamCommit((void*)(gMoviePlayerBuffer + 0x672FC8));
    return 1;
}

extern "C" s32 func_0031A9C0(void) {
    IpuStreamPause((void*)(gMoviePlayerBuffer + 0x672FC8));
    return 1;
}

extern "C" s32 func_0031A9F0(void) {
    IpuStreamResume((void*)(gMoviePlayerBuffer + 0x672FC8));
    return 1;
}

extern "C" s32 FUN_0031aa20(void* ignored, char* out) {
    u64 tmp[4];
    AudioStreamPollPts((void*)(gMoviePlayerBuffer + 0x672FC8), tmp);
    *(u64*)(out + 8) = tmp[0];
    *(u64*)(out + 0x10) = tmp[1];
    return 1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_0031aa70);
