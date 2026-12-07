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

struct RwIm2DVertexRaw {
    u8 data[16];
};

#endif /* RWTEXTURE_H */
