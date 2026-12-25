#ifndef RWTEXTURE_H
#define RWTEXTURE_H

#include "common.h"

struct RwTexture;
struct RwTexDictionary;

struct RwLLLink {
    RwLLLink* next;  // 0x00
    RwLLLink* prev;  // 0x04
};

struct RwTexture {
    void* raster;            // 0x00
    RwTexDictionary* dict;   // 0x04
    RwLLLink inDictionary;   // 0x08
    char name[32];           // 0x10
    char mask[32];           // 0x30
    s32 refCount;            // 0x50
};

struct RwTexDictionary {
    s32 refCount;             // 0x00
    s32 pad;                  // 0x04
    RwLLLink texturesInDict;  // 0x08
    RwLLLink lInInstance;     // 0x10
};

struct TxdDef {
    RwTexDictionary* texDict;  // 0x00
    u8 pad[0x1C - 4];          // 0x04
};

struct RwIm3DVertex {
    f32 x, y, z;
    u32 col;
    f32 u, v;
};

struct RwIm2DVertex {
    u16 u;
    u16 v;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    s16 x;
    s16 y;
    u32 z;
};

struct RwIm3DVertexStub {
    f32 x, y, z;
    f32 u, v;
    u8 r, g, b, a;
};

struct RwIm2DVertexRaw {
    u8 data[16];
};

#ifndef RWRGBAREAL_DEFINED
#define RWRGBAREAL_DEFINED
struct RwRGBAReal {
    f32 red;
    f32 green;
    f32 blue;
    f32 alpha;
};
#endif

#endif /* RWTEXTURE_H */
