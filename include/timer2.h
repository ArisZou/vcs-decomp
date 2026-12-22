#pragma once

#include "common.h"

struct Timer2RegEntry {
    u64 f00;
    u32 f08;
    u32 f0c;
};

// Register block starting at D_00742AE0 (fields up to 0x4C).
struct Timer2CtrlBlock {
    Timer2RegEntry regs[2];
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2c;
    u32 f30;
    u32 f34;
    u32 f38;
    f32 f3c;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4c;
};

struct Timer2GsRegPair {
    u64 val;
    u64 reg;
};

struct Timer2FlagPair {
    u32 f[2];
};

struct Timer2GsRegTable {
    u64 reg[2];
};

// Texture matrix uploaded to VU1 at 0x2C (3 CNT qwords / 6 source qwords).
struct Timer2TexMatrix {
    u64 q[6];
} __attribute__((packed));

struct Timer2NodePool {
    u32 count;
    u8 pad04[0x19C];
    u32* head;
};

struct Timer2MatBlock {
    u8 pad00[0x28];
    f32 f28;
    f32 f2c;
    u8 pad30[0x08];
    f32 f38;
};

// Register block at D_00742B10 (0x20 bytes).
struct Timer2RegBlock {
    u32 f00;
    u32 f04;
    u32 f08;
    f32 f0c;
    u32 f10;
    u32 f14;
    f32 f18;
    f32 f1c;
};

struct Timer2VUState {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0c;
};

struct Timer2Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

// Range normalization transform uploaded by Timer2_UploadRangeTransform.
struct Timer2RangeTransform {
    Timer2Vec4 scale;    // 0x00
    Timer2Vec4 offset;   // 0x10
    u32 pad20;           // 0x20
    u32 pad24;           // 0x24
    u32 pad28;           // 0x28
    u32 vifCode;         // 0x2C
};

struct Timer2Pair32 {
    u32 f00;
    u32 f04;
};

struct Timer2Im3dVertex {
    f32 x;
    f32 y;
    f32 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    f32 u;
    f32 v;
};

struct Timer2ClipVertex {
    Timer2Vec4 pos;
    Timer2Vec4 color;
    Timer2Vec4 uv;
    u32 outcode;
    u32 pad34[3];
};

struct Timer2RenderContext;

struct Timer2PluginNode {
    u8 pad00[0x34];
    u32 vuAddr;                                                     // 0x34
    u8 pad38[0x10];
    void (*onContextChange)(Timer2RenderContext* ctx, void*, void*); // 0x48
    void (*onPluginInit)(u32 vu, void*, void*);                      // 0x4C
    void (*onPluginUpdate)(u32 vu, void*, void*);                    // 0x50
    void* arg1;                                                      // 0x54
    void* arg2;                                                      // 0x58
    u8 pad5C[0x08];
    Timer2PluginNode* next;                                          // 0x64
};

struct Timer2RenderContext {
    u8 pad00[0x10];
    u8 packet[0xA0];             // 0x10
    Timer2PluginNode pluginList; // 0xB0 (pluginList.next at +0x114)
    u8 pad118[0x1C];
    s32 slotInfo;                // 0x134
};

struct Timer2SlotLayout {
    u32 tag0;           // 0x00
    u32 tag1;           // 0x04
    u32 tag2;           // 0x08
    u32 tag3;           // 0x0C
    u32 slotOffsets[6]; // 0x10..0x27
    u32 unk28;          // 0x28
    u32 unk2C;          // 0x2C
    u32 maxVerts;       // 0x30
    u32 unk34;          // 0x34
    u32 unk38;          // 0x38
    u32 pad3C;          // 0x3C
};

struct Timer2Im3dStreams {
    u32 stream[6];
};

struct Timer2ShaderProgram {
    u8 pad00[0x50];
    s32 slotId; // 0x50
};
