#ifndef MISC_00408380_H
#define MISC_00408380_H

#include "common.h"

struct UnkEntry00511960 {
    u8 pad0[0x8];
    void* unk8;
    u8 padC[0x24];
};

struct UnkEntry007166F0 {
    u8 pad0[0x20];
    u32 unk20;
    u8 pad24[0x0C];
};

struct GsBuffer00520F90 {
    u32 unk00;          // 0x00
    u32 unk04;          // 0x04
    s32 unk08;          // 0x08
    s32 unk0C;          // 0x0C
    u32 unk10;          // 0x10
    s32 unk14;          // 0x14
    u32 unk18;          // 0x18
    u32 unk1C;          // 0x1C
    u8 buf[2][0xE6670]; // 0x20
    u32 unk1CCD00;      // 0x1CCD00
    u8 pad1CCD04[0xC];  // 0x1CCD04..0x1CCD0F

    u64* GetPacketCursor() const {
        return reinterpret_cast<u64*>(unk18);
    }

    void SetPacketCursor(u64* cursor) {
        unk18 = reinterpret_cast<u32>(cursor);
    }

    void AdvancePacketCursor(u32 bytes) {
        unk18 += bytes;
    }
};

struct GsState006EDCA0 {
    u8 pad00[0x8];      // 0x00
    s32 unk08;          // 0x08
    s32 unk0C;          // 0x0C
    s32 unk10;          // 0x10
    f32 unk14;          // 0x14
    s32 unk18;          // 0x18
    void* unk1C[2];     // 0x1C
};

struct GsRGBA {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

#endif /* MISC_00408380_H */
