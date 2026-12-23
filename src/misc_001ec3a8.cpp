#include "common.h"
#include "CStream.h"
#include "CDmaChain.h"

extern "C" {

extern u8* gMoviePlayerBuffer __asm__("D_00486B08");

void* OperatorNewArray(s32 size) __asm__("FUN_002bd178");
void  OperatorDeleteArray(void* ptr) __asm__("FUN_002bd1d8");
void  FreeMemory(void* ptr) __asm__("FUN_002bd1a8");
u32   FUN_0045c298(...);
void  ZeroMemory(void* dst, s32 val, s32 size) __asm__("FUN_0045cfb8");
s32   FUN_0046cbf8(s32 size);
void  FUN_0046cce0(s32 id);
void  FlushCache(s32 mode);
u32   sceSifSetDma(void* desc, s32 count);
s32   sceSifDmaStat(u32 id);

s32 FUN_001eccb0(s32, s32, s32);
void FUN_001ecd30(u32);
void FUN_001ecd98(u32);
void FUN_001ec668(CStream*);
void FUN_001ec6f0(CStream*);
void FUN_001ec780(CStream*);
void FUN_001ecac0(s32*, s32*, s32*, s32*, CStream*, s32);
s32  FUN_001ecb68(void*, s32, void*, s32, void*, s32, void*, s32);

INCLUDE_ASM("asm/nonmatchings/misc_001ec3a8", FUN_001ec3a8);

void FUN_001ec4e8(CDmaChain* self, u32 flag) {
    if (self->m_pData != 0)
        OperatorDeleteArray(self->m_pData);
    if (flag & 1)
        FreeMemory(self);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_001ec3a8", func_001EC538);

s32 FUN_001ec578(CStream* s, void* buf, s32 len, s32 size) {
    s->m_nState = 0;
    s->m_nHeaderOffset = 0;
    s->m_nReadOffset = 0;
    s->m_nConsumed = 0;
    s->m_nTotalRead = 0;
    s->m_nPlayPos = 0;
    s->m_nWritePos = 0;
    s->m_nBufferSize = 0;
    s->m_pBuffer = buf;
    s->m_nLength = len;
    s->m_nSize = size;
    s32 handle = FUN_0046cbf8(size);
    s->m_nChannel = handle;
    if (handle < 0)
        return 0;
    handle = FUN_0046cbf8(0x800);
    s->m_nAuxChannel = handle;
    if (handle < 0)
        return 0;
    ZeroMemory(gMoviePlayerBuffer, 0, 0x800);
    FUN_001eccb0(s->m_nAuxChannel, (s32)gMoviePlayerBuffer, 0x800);
    FUN_001ecd30(0x3FFF);
    return 1;
}

s32 FUN_001ec628(CStream* s) {
    FUN_0046cce0(s->m_nChannel);
    FUN_0046cce0(s->m_nAuxChannel);
    FUN_001ec780(s);
    return 1;
}

void FUN_001ec668(CStream* s) {
    s->m_nState = 3;
    FUN_001ecd98(0);
    s->m_nBufferSize = (FUN_0045c298(1, 0x80E0, 0, 2, 0, 0) & 0xFFFFFF) - s->m_nChannel;
    FUN_0045c298(1, 0x80D0, 0, 0, s->m_nAuxChannel, 0x4000, 0x800);
}

void FUN_001ec6f0(CStream* s) {
    FUN_001ecd98(0x7fff);
    FUN_0045c298(1, 0x80e0, 0, 0x13, s->m_nChannel, (s->m_nSize / 0x400) * 0x400, s->m_nChannel + s->m_nBufferSize);
    s->m_nState = 2;
}

void FUN_001ec760(CStream* s) {
    FUN_001ec6f0(s);
}

__asm__(".balign 8\n");
void FUN_001ec780(CStream* s) {
    FUN_001ec668(s);
    s->m_nState = 0;
    s->m_nHeaderOffset = 0;
    s->m_nReadOffset = 0;
    s->m_nConsumed = 0;
    s->m_nTotalRead = 0;
    s->m_nPlayPos = 0;
    s->m_nWritePos = 0;
    s->m_nBufferSize = 0;
}

void FUN_001ec7c8(CStream* s, void** buf1, s32* len1, void** buf2, s32* len2) {
    if (s->m_nState == 0) {
        *buf1 = s->m_pad04 + s->m_nHeaderOffset;
        *len1 = 0x28 - s->m_nHeaderOffset;
        *buf2 = s->m_pBuffer;
        *len2 = s->m_nLength;
        return;
    }
    s32 space = s->m_nLength - s->m_nConsumed;
    if (s->m_nLength - s->m_nReadOffset >= space) {
        *buf1 = (u8*)s->m_pBuffer + s->m_nReadOffset;
        *len1 = space;
        *buf2 = 0;
        *len2 = 0;
    } else {
        *buf1 = (u8*)s->m_pBuffer + s->m_nReadOffset;
        *len1 = s->m_nLength - s->m_nReadOffset;
        *buf2 = s->m_pBuffer;
        *len2 = space - (s->m_nLength - s->m_nReadOffset);
    }
}

void FUN_001ec878(CStream* s, u32 bytes) {
    if (s->m_nState == 0) {
        u32 rem = 0x28 - s->m_nHeaderOffset;
        u32 take = (rem < bytes) ? rem : bytes;
        u32 off = s->m_nHeaderOffset + take;
        s->m_nHeaderOffset = off;
        if (off >= 0x28) {
            s->m_nState = 1;
        }
        bytes -= take;
    }
    s->m_nReadOffset = (s32)(s->m_nReadOffset + bytes) % s->m_nLength;
    s->m_nConsumed += bytes;
    s->m_nTotalRead += bytes;
}

s32 FUN_001ec8f8(CStream* s) {
    return !(s->m_nPlayPos < s->m_nSize);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_001ec3a8", FUN_001ec910);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register allocation diff only)
void FUN_001ecac0(s32* outBuf1, s32* outLen1, s32* outBuf2, s32* outLen2, CStream* s, s32 pos) {
    s32 len = (((pos + s->m_nSize - s->m_nWritePos - 0x400) % s->m_nSize) / 0x400) * 0x400;
    if (s->m_nSize - s->m_nWritePos >= len) {
        *outBuf1 = s->m_nChannel + s->m_nWritePos;
        *outLen1 = len;
        *outBuf2 = 0;
        *outLen2 = 0;
    } else {
        *outBuf1 = s->m_nChannel + s->m_nWritePos;
        *outLen1 = s->m_nSize - s->m_nWritePos;
        *outBuf2 = s->m_nChannel;
        *outLen2 = len - (s->m_nSize - s->m_nWritePos);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_001ec3a8", FUN_001ecac0);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_001ec3a8", FUN_001ecb68);

s32 FUN_001eccb0(s32 dst, s32 src, s32 len) {
    if (len < 1)
        return 0;
    u32 desc[4];
    desc[0] = (u32)src;
    desc[1] = (u32)dst;
    desc[2] = (u32)len;
    desc[3] = 0;
    FlushCache(0);
    u32 id = sceSifSetDma(desc, 1);
    while (sceSifDmaStat(id) >= 0) {
    }
    return len;
}

void FUN_001ecd30(u32 a) {
    s32 i = 0;
    do {
        FUN_0045c298(1, 0x8010, i | 0x980, a);
        FUN_0045c298(1, 0x8010, i | 0xA80, a);
        i++;
    } while (i < 2);
}

void FUN_001ecd98(u32 a) {
    FUN_0045c298(1, 0x8010, 0xF80, a);
    FUN_0045c298(1, 0x8010, 0x1080, a);
}

INCLUDE_ASM("asm/nonmatchings/misc_001ec3a8", func_001ECDE0);

INCLUDE_ASM("asm/nonmatchings/misc_001ec3a8", func_001ED210);

INCLUDE_ASM("asm/nonmatchings/misc_001ec3a8", FUN_001ed220);

INCLUDE_ASM("asm/nonmatchings/misc_001ec3a8", func_001ED838);

}
