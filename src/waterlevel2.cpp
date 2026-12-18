#include "common.h"
#include "CVector.h"
#include "CEntity.h"
#include "CRunningScript.h"
#include "CPathFind.h"
#include "CModelInfo.h"
#include "CTimer.h"
#include "CCamera.h"
#include "CCollision.h"
#include "CPool.h"

struct WaterNode {
    WaterNode* next;
    s32 val;
};

struct AlphaNode {
    void* item;
    f32 dist;
    AlphaNode* next;
    AlphaNode* prev;
};

struct AlphaList {
    u8 pad00[4];        // 0x00..0x03
    s32 count;          // 0x04
    u8 pad08[0x0C];     // 0x08..0x13
    f32 maxDist;        // 0x14
    AlphaNode* head;    // 0x18
};

struct WaterDmaPacket {
    u64 pad00[2];       // 0x00..0x0F
    u64 chain10;        // 0x10
    u64 pad18;          // 0x18
    u64 chain20;        // 0x20
    u64 pad28;          // 0x28
    u64 chain30;        // 0x30
    u64 pad38;          // 0x38
    u64 chain40;        // 0x40
    u64 pad48[7];       // 0x48..0x7F
    u64 chain80;        // 0x80
    u64 pad88[3];       // 0x88..0x9F
    u64 slotA0;         // 0xA0
    u64 slotA8;         // 0xA8
    u64 slotB0;         // 0xB0
    u64 slotB8;         // 0xB8
    u64 slotC0;         // 0xC0
    u64 slotC8;         // 0xC8
    u64 slotD0;         // 0xD0
    u64 slotD8;         // 0xD8
    u64 slotE0;         // 0xE0
    u64 slotE8;         // 0xE8
};

struct EntityListKey {
    CEntity* entity;    // 0x00
    f32 dist;           // 0x04
};

struct WaterAnimNode {
    u8 pad00[4];        // 0x00..0x03
    RwFrame* frame;     // 0x04
    u8 pad08[0x0C];     // 0x08..0x13
    s32 alpha;          // 0x14
};

struct WaterRenderGroup {
    u8 pad00[2];        // 0x00..0x01
    u8 flags;           // 0x02
    u8 pad03[9];        // 0x03..0x0B
    void** objects;     // 0x0C
    s32 numObjects;     // 0x10
};

struct WaterRenderNode {
    u8 type;            // 0x00
    u8 pad01[3];        // 0x01..0x03
    RwFrame* rwFrame;   // 0x04
    u8 pad08[0x0C];     // 0x08..0x13
    WaterRenderGroup* frame; // 0x14
    WaterAnimNode* anim; // 0x18
    u8 pad1C[0x0C];     // 0x1C..0x27
    s16 modelIndex;     // 0x28
    u16 flags;          // 0x2A
};

struct WaterAlphaKey {
    WaterRenderNode* renderNode; // 0x00
    f32 dist;                    // 0x04
    u8 alpha;                    // 0x08
    u8 pad09[3];                 // 0x09..0x0B
};

struct WaterAlphaNode {
    WaterRenderNode* renderNode; // 0x00
    f32 dist;                    // 0x04
    u8 alpha;                    // 0x08
    u8 pad09[3];                 // 0x09..0x0B
    WaterAlphaNode* next;        // 0x0C
};

struct WaterAlphaListPool {
    u8 pad00[4];                 // 0x00..0x03
    s32 count;                   // 0x04
    u8 pad08[0x10];              // 0x08..0x17
    f32 maxDist;                 // 0x18
    u8 pad1C[4];                 // 0x1C..0x1F
    WaterAlphaNode* head;        // 0x20
};

struct WaterDisplayMode {
    u64 tag00;                   // 0x00
    u64 tag08;                   // 0x08
    u64 tag10;                   // 0x10
    u64 tag18;                   // 0x18
    u64 tag20;                   // 0x20
    u64 tag28;                   // 0x28
    u64 tag30;                   // 0x30
    u64 tag38;                   // 0x38
    s16 field40;                 // 0x40
    s16 field42;                 // 0x42
    s32 field44;                 // 0x44  display buffer index
    s32 field48;                 // 0x48
    s16 xOffset;                 // 0x4C
    s16 field4E;                 // 0x4E
    s16 field50;                 // 0x50
    s16 field52;                 // 0x52
    s16 field54;                 // 0x54
    s16 field56;                 // 0x56
    s16 field58;                 // 0x58
    s16 width;                   // 0x5A
    s16 height;                  // 0x5C
    u16 flags;                   // 0x5E
    s32 field60;                 // 0x60
    s32 field64;                 // 0x64
    s32 field68;                 // 0x68
    s32 field6C;                 // 0x6C
    s32 field70;                 // 0x70
    s32 field74;                 // 0x74
    s32 field78;                 // 0x78
    s32 field7C;                 // 0x7C
};

struct WaterDmaSetup {
    u64 tag00;                   // 0x00
    u64 tag08;                   // 0x08
    u64 data10;                  // 0x10
    u64 cmd18;                   // 0x18
    u64 data20;                  // 0x20
    u64 cmd28;                   // 0x28
    u64 pad30;                   // 0x30
    u64 cmd38;                   // 0x38
    u64 bounds40;                // 0x40
    u64 cmd48;                   // 0x48
    u64 flags50;                 // 0x50
    u64 cmd58;                   // 0x58
    u64 flags60;                 // 0x60
    u64 cmd68;                   // 0x68
    u64 flags70;                 // 0x70
    u64 cmd78;                   // 0x78
    u64 flags80;                 // 0x80
    u64 cmd88;                   // 0x88
    u64 const90;                 // 0x90
    u64 cmd98;                   // 0x98
};

struct WaterDmaTagPacket {
    u64 tag00;                   // 0x00
    u64 pad08;                   // 0x08
    u64 tag10;                   // 0x10
    u64 pad18;                   // 0x18
    u64 tag20;                   // 0x20
    u64 pad28;                   // 0x28
    u64 tag30;                   // 0x30
    u64 pad38;                   // 0x38
    u64 tag40;                   // 0x40
    u64 pad48;                   // 0x48
    u64 tag50;                   // 0x50
    u64 pad58;                   // 0x58
    u64 tag60;                   // 0x60
    u64 pad68;                   // 0x68
    u64 tag70;                   // 0x70
    u64 pad78;                   // 0x78
};

struct WaterVifPacket {
    u64 field00;                 // 0x00
    u32 pad08;                   // 0x08
    s32 field0C;                 // 0x0C
    u32 field10;                 // 0x10
    u32 field14;                 // 0x14
    u32 field18;                 // 0x18
    u32 field1C;                 // 0x1C
    u32 field20;                 // 0x20
    u32 field24;                 // 0x24
    u32 pad28;                   // 0x28
    u32 pad2C;                   // 0x2C
    u32 field30;                 // 0x30
    u32 field34;                 // 0x34
    u32 pad38;                   // 0x38
    u32 pad3C;                   // 0x3C
    f32 field40;                 // 0x40
    s32 field44;                 // 0x44
    u32 pad48;                   // 0x48
    u32 pad4C;                   // 0x4C
    u32 field50;                 // 0x50
    s32 field54;                 // 0x54
    u32 pad58;                   // 0x58
    u32 pad5C;                   // 0x5C
};

struct WaterDisplaySlot {
    void* packet;                // 0x00  DMA/display packet shared with the flip
    u32 chain1Addr;              // 0x04
    u32 chain1Tag;               // 0x08
    u32 chain2Addr;              // 0x0C
    u32 chain2Tag;               // 0x10
    u32 chain3Addr;              // 0x14
    u32 chain3Tag;               // 0x18
    u32 chain4Addr;              // 0x1C
    u32 chain4Tag;               // 0x20
    u32 animVif;                 // 0x24
    u32 animVifCopy;             // 0x28
    u32 animDmaTag;              // 0x2C
    u32 vifData;                 // 0x30
    u32 vifDataCopy;             // 0x34
    u32 dmaTag;                  // 0x38
};

struct WaterSemaParam {
    s32 attr;                    // 0x00
    s32 initCount;               // 0x04
    s32 maxCount;                // 0x08
};

struct WaterRenderMesh {
    u8 pad00[4];                 // 0x00
    s32 m_size;                  // 0x04
};

struct WaterRenderMeshSet {
    WaterRenderMesh* mesh[3];    // 0x00..0x0B
    s32 m_totalSize;             // 0x0C
};

extern "C" {
    extern u8* D_00488E88;
    extern s32 D_00488E8C;
    extern u32 D_00488E10[30];
    extern s32 D_00488E90;
    extern s32 D_00488E94;
    extern s32 D_00488E98;
    extern s32 D_00488E9C;
    extern s32 D_00488EA0;
    extern void* D_00488C60;
    extern u8 D_006F41C0[];
    extern WaterSemaParam D_006F4180;
    extern s32 D_006F4240;
    extern u64 D_004CD5E0;
    extern void* D_00488E08;
    extern f32* D_00488E0C;
    extern void** D_00486518;
    extern s32 D_004CD10C;
    extern f32 D_004CD13C;
    extern f32* D_004CD594;
    extern WaterNode* D_004CD5B8;
    extern f32 D_004CD5CC;
    extern u16 D_004CD5EC;
    extern u16 D_004CD5EE;
    extern f32 D_004CD5E8;
    extern u8 D_004CD5F0;
    extern u8 D_004CD3B8;
    extern u8 D_004CD3B9;
    extern u8 D_004CD3BB;
    extern u8 D_004CD3BC;
    extern f32 D_004CD5BC;
    extern f32 D_004CD5C0;
    extern f32 D_004CD5C4;
    extern f32 D_004CD5C8;
    extern f32 D_004CD5D0;
    extern f32 D_004CD5D4;
    extern f32 D_004CD5D8;
    extern u8 D_002AC920[];
    extern u8 D_002ACD68[];
    extern u8 D_002AD570[];
    extern u8 func_002AC130[];
    extern f32 D_0050DEF8[];
    extern AlphaList D_006F4030;
    extern s32 D_006F4070;
    extern u8 D_006F4078[];
    extern s32 D_006F40C8;
    extern u8 D_006F40D0[];
    extern s32 D_006F4110;
    extern u8 D_006F4118[];
    extern s32 D_006F4158;
    extern f32 D_006F415C;
    extern f32 D_006F4160;
    extern void (*D_006F4248[8])(s32);
    extern volatile s32 D_006F4268;
    extern CVector4 D_006F42D0[];
    extern CVector4 D_006F4350[];
    extern f32 D_006F43D0[];
    extern s32 D_007490B0[8];
    extern f32 D_007490D0[];
    extern f32 D_007490F0[];
    extern WaterNode D_007477B0[];
    extern f32 D_00487488;
    extern f32 D_00488EB8;
    extern f32 D_00488EBC;
    extern f32 D_00488EC0;
    extern f32 D_00488EC4;
    extern void* D_0048F3D0;
    extern CEntity* D_004CD184;
    extern void* D_0051E490;
    extern CColPoint D_004E52B0;

    void* FUN_001b50b0(void*);
    void* FUN_0018f440(void*);
    void FUN_00120c40(void*, void*, u32);
    f32 FUN_00196778(f32, f32);
    void FUN_00175198(s32, s32);
    void* FUN_002bd148(s32);
    void* FUN_001ec3a8(void*, void*, void*, u32, s32);
    void* FUN_0024a2d0(void);
    void* FUN_0024a430(void);
    void FUN_00254b90(CRunningScript*, u32*, s16, s32*);
    void FUN_00254f70(CRunningScript*, u32*, s16);
    s32 FUN_00268880(f32, CPathFind*, CVector*, s32, s32, s32, s32, s32, s32);
    s32 FUN_00268cf0(f32, CPathFind*, CVector*, s32, s32, s32, s32, s32);
    s32 FUN_00269978(f32, f32, CPathFind*, CVector*, s32, u32*, u32*, f32*, s32, s32, s32);
    f32 FUN_0026a0d8(CPathFind*, s32);
    void FUN_0026b200(CVector*, CPathFind*, s32);
    void FUN_002f4758(s32, s32);
    s32 FUN_002f46f8(s32, void*, s32, s32);
    s32 CreateSema(void*);
    void FUN_002722c8(u32 addr, s32 tag);
    void FUN_002721f8(void);
    void FUN_00317900(void);
    void FUN_00447548(void);
    s32 FUN_00367880(void*, const void*);
    void FUN_0026a388(f32, f32, f32, f32, f32, f32, CPathFind*, u32);
    void FUN_0026a530(f32, f32, f32, f32, f32, f32, CPathFind*, u32);
    void FUN_0026a6e0(f32, f32, f32, f32, f32, f32, f32, CPathFind*, u8, u8);
    void FUN_0026ac98(f32, f32, f32, f32, f32, f32, CPathFind*);
    void FUN_0035d610(CEntity*, s32);
    void FUN_0036d548(CEntity*);
    WaterRenderNode* FUN_0036db80(WaterRenderNode*);
    WaterRenderNode* FUN_0036de58(WaterRenderNode*);
    WaterRenderNode* FUN_0036e100(WaterRenderNode*);
    WaterRenderNode* FUN_0036e1f8(WaterRenderNode*);
    WaterRenderNode* FUN_0036e2e8(WaterRenderNode*);
    WaterRenderNode* FUN_0036eb70(WaterRenderNode*);
    void func_0036DC78(WaterRenderNode*);
    void func_0036DF88(WaterRenderNode*);
    void func_0036E418(WaterRenderNode*);
    void func_0036E580(WaterRenderNode*);
    void func_0036E5C8(WaterRenderNode*);
    void func_0036E6C8(WaterRenderNode*);
    void func_0036E7B8(WaterRenderNode*);
    void func_0036E8F0(WaterRenderNode*);
    void func_0036EA40(WaterRenderNode*);
    void func_0036EA90(WaterRenderNode*);
    void func_0036EAD8(WaterRenderNode*);
    void func_0036EB28(WaterRenderNode*);
    s32 FUN_0036ed68(u8*);
    void FUN_0036dbf8(WaterRenderNode*, s32);
    f32 FUN_00369178(f32);
    f32 FUN_0036f0c0(void*);
    f32 FUN_0036dcc8(CMatrix*, CMatrix*, u32);
    s32 FUN_0036edf0(f32, WaterRenderNode*, s32);
    void FUN_0036efa8(AlphaList*);
    void FUN_00447670(s32, s16, s16, s16);
    void FUN_0036f188(s32, s32);
    void FUN_0036f1e0(void*);
    void FUN_0036f598(void*);
    void FUN_00371780(s32, s32);
    void FUN_0039e160(void*, void*, s32);
    void FUN_0039ec18(void*);
    WaterRenderNode* FUN_003a52f8(f32, void*);
    void func_0036DB70(void*, s32);
    void func_0036EDE0(void*, u8*);
    void* func_0036EF28(void*, s32);
    f32 FUN_0018f448(void*);
    void FUN_0018f3b0(f32, void*);
    s32 FUN_001908c0(const CVectorPad*, const CVectorPad*, CColPoint*, CEntity**,
                     s32, s32, s32, s32, s32, s32, s32, s32, s32);
    s32 FUN_00197908(f32, const CVectorPad*, void*, s32, s32, s32, s32, s32, s32);
    s32 FUN_002af658(void*);
    void FUN_00470fa8(void);
    f32 FUN_0044a3c0(f32);
    f32 FUN_0044a648(f32, f32);
    f32 FUN_0044aa28(f32, f32);
    void FUN_0046d4a8(void);
    void FUN_0046d4f8(void);
    void FUN_0047bf98(void*, s32);
    void FUN_0047c048(void*, s32);
    void* FUN_0047c2f0(void*, void*);
    void* FUN_0047c250(void*, void*);
    void FUN_0047c140(void*);
    void FUN_0047c1f8(void*);
    void FUN_00324a18(u32);
}

extern "C" s32 FUN_0036c558(u8 param_1);

extern "C" f32 FUN_0036c4f8(u8* param_1) {
    s32 a = FUN_0036c558(param_1[0x30]);
    s32 b = FUN_0036c558(param_1[0x32]);
    return D_004CD594[b * 6 + a];
}

__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (jump table / branch ordering diff)
extern "C" s32 FUN_0036c558(u8 param_1) {
    switch (param_1) {
        case 0x11:
        case 0x17:
        case 0x1D:
            return 0;
        case 4:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 0xB:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0xF:
        case 0x10:
        case 0x18:
        case 0x1B:
        case 0x1C:
        case 0x1F:
        case 0x20:
            return 1;
        case 0:
        case 1:
        case 5:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x22:
            return 2;
        case 2:
        case 3:
        case 0x19:
        case 0x1A:
        case 0x1E:
            return 3;
        case 0x12:
        case 0x21:
            return 4;
        case 0x13:
            return 5;
        default:
            return 2;
    }
}

// Logic-verified against ee-gcc2.95.3 (jump table ordering diff)
extern "C" f32 FUN_0036c5b8(u8 param_1) {
    f32 fVar1;
    switch (param_1) {
        case 2:
        case 6:
        case 7:
        case 9:
        case 10:
        case 0xB:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0xF:
        case 0x10:
        case 0x11:
        case 0x17:
        case 0x18:
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
        case 0x20:
            fVar1 = 0.3f;
            break;
        case 0:
        case 1:
        case 4:
        case 5:
        case 8:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x19:
        case 0x1E:
        case 0x1F:
        case 0x22:
            fVar1 = 0.2f;
            break;
        case 0x12:
        case 0x21:
            return D_004CD13C * 0.5f + 1.0f;
        default:
            return 1.0f;
    }
    return 1.0f - D_004CD13C * fVar1;
}

// Logic-verified against ee-gcc2.95.3 (slti vs sltiu diff)
extern "C" s32 FUN_0036c650(u8 param_1) {
    if (param_1 != 0x12) {
        if (param_1 < 0x13) {
            if (param_1 != 2) {
                return 0;
            }
        } else if (param_1 != 0x21) {
            return 0;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c558);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c5b8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c650);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 FUN_0036c698(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 6, (s32*)D_0050DEF8);

    f32 x1 = D_0050DEF8[0];
    f32 x2 = D_0050DEF8[3];
    if (x2 < x1) {
        f32 tmp = x1;
        x1 = x2;
        x2 = tmp;
    }

    f32 y1 = D_0050DEF8[1];
    f32 y2 = D_0050DEF8[4];
    if (y2 < y1) {
        f32 tmp = y1;
        y1 = y2;
        y2 = tmp;
    }

    f32 z1 = D_0050DEF8[2];
    f32 z2 = D_0050DEF8[5];
    if (z2 < z1) {
        f32 tmp = z1;
        z1 = z2;
        z2 = tmp;
    }

    FUN_0026a388(x1, x2, y1, y2, z1, z2, D_00487490, 0);
    return 0;
}

// Logic-verified against SLUS_215.90
extern "C" s32 FUN_0036c748(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 6, (s32*)D_0050DEF8);

    f32 x1 = D_0050DEF8[0];
    f32 x2 = D_0050DEF8[3];
    if (x2 < x1) {
        f32 tmp = x1;
        x1 = x2;
        x2 = tmp;
    }

    f32 y1 = D_0050DEF8[1];
    f32 y2 = D_0050DEF8[4];
    if (y2 < y1) {
        f32 tmp = y1;
        y1 = y2;
        y2 = tmp;
    }

    f32 z1 = D_0050DEF8[2];
    f32 z2 = D_0050DEF8[5];
    if (z2 < z1) {
        f32 tmp = z1;
        z1 = z2;
        z2 = tmp;
    }

    FUN_0026a388(x1, x2, y1, y2, z1, z2, D_00487490, 1);
    return 0;
}

// Logic-verified against SLUS_215.90
extern "C" s32 FUN_0036c7f8(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 6, (s32*)D_0050DEF8);

    f32 x1 = D_0050DEF8[0];
    f32 x2 = D_0050DEF8[3];
    if (x2 < x1) {
        f32 tmp = x1;
        x1 = x2;
        x2 = tmp;
    }

    f32 y1 = D_0050DEF8[1];
    f32 y2 = D_0050DEF8[4];
    if (y2 < y1) {
        f32 tmp = y1;
        y1 = y2;
        y2 = tmp;
    }

    f32 z1 = D_0050DEF8[2];
    f32 z2 = D_0050DEF8[5];
    if (z2 < z1) {
        f32 tmp = z1;
        z1 = z2;
        z2 = tmp;
    }

    FUN_0026a530(x1, x2, y1, y2, z1, z2, D_00487490, 0);
    return 0;
}

// Logic-verified against SLUS_215.90
extern "C" s32 FUN_0036c8a8(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 6, (s32*)D_0050DEF8);

    f32 x1 = D_0050DEF8[0];
    f32 x2 = D_0050DEF8[3];
    if (x2 < x1) {
        f32 tmp = x1;
        x1 = x2;
        x2 = tmp;
    }

    f32 y1 = D_0050DEF8[1];
    f32 y2 = D_0050DEF8[4];
    if (y2 < y1) {
        f32 tmp = y1;
        y1 = y2;
        y2 = tmp;
    }

    f32 z1 = D_0050DEF8[2];
    f32 z2 = D_0050DEF8[5];
    if (z2 < z1) {
        f32 tmp = z1;
        z1 = z2;
        z2 = tmp;
    }

    FUN_0026a530(x1, x2, y1, y2, z1, z2, D_00487490, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c698);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c748);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c7f8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c8a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 FUN_0036c958(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 3, (s32*)D_0050DEF8);

    f32 x = D_0050DEF8[0];
    f32 y = D_0050DEF8[1];
    f32 z = D_0050DEF8[2];
    if (z == -100.0f || z <= -250.0f) {
        z = FUN_00196778(x, y);
    }

    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;

    s32 nodeIdx = FUN_00268880(800.0f, D_00487490, &pos, 1, 1, 0, 0, 0, 0);
    CPathNode* node = &D_00487490->m_pathNodes[nodeIdx];
    D_0050DEF8[0] = node->GetX();
    D_0050DEF8[1] = node->GetY();
    D_0050DEF8[2] = node->GetZ();
    FUN_00254f70(script, &script->m_nIp, 3);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c958);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 FUN_0036caf0(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 3, (s32*)D_0050DEF8);

    f32 x = D_0050DEF8[0];
    f32 y = D_0050DEF8[1];
    f32 z = D_0050DEF8[2];
    if (z == -100.0f || z <= -250.0f) {
        z = FUN_00196778(x, y);
    }

    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;

    s32 result = FUN_00268880(800.0f, D_00487490, &pos, 0, 1, 1, 0, 0, 0);
    FUN_0026b200(&pos, D_00487490, result);

    D_0050DEF8[0] = pos.x;
    D_0050DEF8[1] = pos.y;
    D_0050DEF8[2] = pos.z;
    FUN_00254f70(script, &script->m_nIp, 3);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036caf0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 FUN_0036cc28(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 7, (s32*)D_0050DEF8);
    FUN_0026a6e0(
        D_0050DEF8[0], D_0050DEF8[1], D_0050DEF8[2],
        D_0050DEF8[3], D_0050DEF8[4], D_0050DEF8[5],
        D_0050DEF8[6], D_00487490, 0, 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036cc28);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 FUN_0036cc98(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 3, (s32*)D_0050DEF8);

    f32 x = D_0050DEF8[0];
    f32 y = D_0050DEF8[1];
    f32 z = D_0050DEF8[2];
    if (z == -100.0f || z <= -250.0f) {
        z = FUN_00196778(x, y);
    }

    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;

    s32 result = FUN_00268880(800.0f, D_00487490, &pos, 0, 1, 1, 0, 0, 0);
    FUN_0026b200(&pos, D_00487490, result);

    D_0050DEF8[0] = pos.x;
    D_0050DEF8[1] = pos.y;
    D_0050DEF8[2] = pos.z;
    D_0050DEF8[3] = FUN_0026a0d8(D_00487490, result);
    FUN_00254f70(script, &script->m_nIp, 4);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036cc98);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 FUN_0036cdf0(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 6, (s32*)D_0050DEF8);

    f32 x1 = D_0050DEF8[0];
    f32 x2 = D_0050DEF8[3];
    if (x2 < x1) {
        f32 tmp = x1;
        x1 = x2;
        x2 = tmp;
    }

    f32 y1 = D_0050DEF8[1];
    f32 y2 = D_0050DEF8[4];
    if (y2 < y1) {
        f32 tmp = y1;
        y1 = y2;
        y2 = tmp;
    }

    f32 z1 = D_0050DEF8[2];
    f32 z2 = D_0050DEF8[5];
    if (z2 < z1) {
        f32 tmp = z1;
        z1 = z2;
        z2 = tmp;
    }

    FUN_0026ac98(x1, x2, y1, y2, z1, z2, D_00487490);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036cdf0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 FUN_0036ce98(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 5, (s32*)D_0050DEF8);

    CVector pos;
    pos.x = D_0050DEF8[0];
    pos.y = D_0050DEF8[1];
    pos.z = D_0050DEF8[2];

    u32 outNode1;
    u32 outNode2;
    f32 outAngle;
    FUN_00269978(
        D_0050DEF8[3], D_0050DEF8[4], D_00487490, &pos,
        0, &outNode1, &outNode2, &outAngle, 1, 1, 0);

    if (outNode1 == 0xFFFFFFFFu) {
        D_0050DEF8[0] = 0.0f;
        D_0050DEF8[1] = 0.0f;
        D_0050DEF8[2] = 0.0f;
        D_0050DEF8[3] = 0.0f;
        D_0050DEF8[4] = 0.0f;
        D_0050DEF8[5] = 0.0f;
        D_0050DEF8[6] = 0.0f;
    } else {
        FUN_0026b200(&pos, D_00487490, (s32)outNode1);
        D_0050DEF8[0] = pos.x;
        D_0050DEF8[1] = pos.y;
        D_0050DEF8[2] = pos.z;

        CVector pos2;
        FUN_0026b200(&pos2, D_00487490, (s32)outNode2);
        D_0050DEF8[3] = pos2.x;
        D_0050DEF8[4] = pos2.y;
        D_0050DEF8[5] = pos2.z;
        D_0050DEF8[6] = outAngle;
    }
    FUN_00254f70(script, &script->m_nIp, 7);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036ce98);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 FUN_0036d008(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 4, (s32*)D_0050DEF8);

    f32 x = D_0050DEF8[0];
    f32 y = D_0050DEF8[1];
    f32 z = D_0050DEF8[2];
    if (z == -100.0f || z <= -250.0f) {
        z = FUN_00196778(x, y);
    }

    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;

    s32 skipCount = ((s32*)D_0050DEF8)[3] - 1;
    s32 result = FUN_00268cf0(999999.9f, D_00487490, &pos, 0, 1, 1, skipCount, 0);
    FUN_0026b200(&pos, D_00487490, result);

    D_0050DEF8[0] = pos.x;
    D_0050DEF8[1] = pos.y;
    D_0050DEF8[2] = pos.z;
    FUN_00254f70(script, &script->m_nIp, 3);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d008);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 FUN_0036d140(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 4, (s32*)D_0050DEF8);

    f32 x = D_0050DEF8[0];
    f32 y = D_0050DEF8[1];
    f32 z = D_0050DEF8[2];
    if (z == -100.0f || z <= -250.0f) {
        z = FUN_00196778(x, y);
    }

    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;

    s32 skipCount = ((s32*)D_0050DEF8)[3] - 1;
    s32 nodeIdx = FUN_00268cf0(999999.9f, D_00487490, &pos, 1, 1, 1, skipCount, 0);
    CPathNode* node = &D_00487490->m_pathNodes[nodeIdx];
    pos.x = node->GetX();
    pos.y = node->GetY();
    pos.z = node->GetZ();

    D_0050DEF8[0] = pos.x;
    D_0050DEF8[1] = pos.y;
    D_0050DEF8[2] = pos.z;
    FUN_00254f70(script, &script->m_nIp, 3);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d140);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 FUN_0036d2f0(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 3, (s32*)D_0050DEF8);

    f32 x = D_0050DEF8[0];
    f32 y = D_0050DEF8[1];
    f32 z = D_0050DEF8[2];
    if (z == -100.0f || z <= -250.0f) {
        z = FUN_00196778(x, y);
    }

    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;

    s32 result = FUN_00268880(800.0f, D_00487490, &pos, 0, 1, 1, 0, 1, 0);
    FUN_0026b200(&pos, D_00487490, result);

    D_0050DEF8[0] = pos.x;
    D_0050DEF8[1] = pos.y;
    D_0050DEF8[2] = pos.z;
    FUN_00254f70(script, &script->m_nIp, 3);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d2f0);
#endif

extern "C" void FUN_0036d428(void) {
    D_004CD5B8 = D_007477B0;
    for (s16 i = 0; i < 800; i++) {
        D_007477B0[i].next = &D_007477B0[i + 1];
        D_007477B0[i].val = 0;
    }
    D_007477B0[799].next = NULL;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (bitfield/register allocation diff)
extern "C" void FUN_0036d480(CEntity* param_1, s32 param_2) {
    if (param_1->m_nFlags1_3 != 1) {
        WaterNode* node = (WaterNode*)param_1->m_pEntry;
        while (node != NULL) {
            if (node->val == param_2) {
                return;
            }
            node = node->next;
        }
        WaterNode* freeNode = D_004CD5B8;
        if (freeNode != NULL) {
            D_004CD5B8 = freeNode->next;
            freeNode->next = (WaterNode*)param_1->m_pEntry;
            param_1->m_pEntry = freeNode;
            freeNode->val = param_2;
        }
    }
}

// Logic-verified against ee-gcc2.95.3 (register allocation diff)
extern "C" void FUN_0036d4f8(CEntity* param_1, s32 param_2) {
    WaterNode* node = (WaterNode*)param_1->m_pEntry;
    if (node != NULL) {
        s32 val = node->val;
        WaterNode** prev = (WaterNode**)&param_1->m_pEntry;
        while (true) {
            if (val == param_2) {
                *prev = node->next;
                node->next = D_004CD5B8;
                D_004CD5B8 = node;
                return;
            }
            prev = &node->next;
            node = node->next;
            if (node == NULL) {
                break;
            }
            val = node->val;
        }
    }
}

// Logic-verified against ee-gcc2.95.3 (bitfield/register allocation diff)
extern "C" void FUN_0036d548(CEntity* param_1) {
    if (param_1->m_nFlags1_3 != 6) {
        WaterNode* node = (WaterNode*)param_1->m_pEntry;
        while (node != NULL) {
            CEntity** ptr = (CEntity**)node->val;
            if (*ptr == param_1) {
                *ptr = NULL;
            }
            node = node->next;
        }
        node = (WaterNode*)param_1->m_pEntry;
        if (node != NULL) {
            while (node->next != NULL) {
                node = node->next;
            }
            node->next = D_004CD5B8;
            D_004CD5B8 = (WaterNode*)param_1->m_pEntry;
            param_1->m_pEntry = NULL;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d480);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d4f8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d548);
#endif

extern "C" void FUN_0036d5e8(CEntity* param_1) {
    WaterNode* node = (WaterNode*)param_1->m_pEntry;
    WaterNode** prev = (WaterNode**)&param_1->m_pEntry;
    while (node != NULL) {
        CEntity** ptr = (CEntity**)node->val;
        if (*ptr != param_1) {
            WaterNode* next = node->next;
            *prev = next;
            node->next = D_004CD5B8;
            D_004CD5B8 = node;
            node = next;
        } else {
            prev = &node->next;
            node = node->next;
        }
    }
}

extern "C" void FUN_0036d640(void) {
    if (FUN_0024a2d0() != NULL) {
        FUN_0036d548((CEntity*)FUN_0024a2d0());
    }
    if (FUN_0024a430() != NULL) {
        FUN_0036d548((CEntity*)FUN_0024a430());
    }
}

__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_0036d698(void) {
    CPool* pedPool = CPools::GetPedPool();
    for (s32 i = pedPool->GetSize() - 1; i >= 0; i--) {
        CEntity* ped = (CEntity*)pedPool->GetSlotRaw(i, 0xD20);
        if (ped != NULL) {
            FUN_0036d5e8(ped);
        }
    }

    CPool* vehiclePool = CPools::GetVehiclePool();
    for (s32 i = vehiclePool->GetSize() - 1; i >= 0; i--) {
        CEntity* vehicle = (CEntity*)vehiclePool->GetSlotRaw(i, 0x8C0);
        if (vehicle != NULL) {
            FUN_0036d5e8(vehicle);
        }
    }

    CPool* objectPool = CPools::GetObjectPool();
    for (s32 i = objectPool->GetSize() - 1; i >= 0; i--) {
        CEntity* object = (CEntity*)objectPool->GetSlotRaw(i, 0x220);
        if (object != NULL) {
            FUN_0036d5e8(object);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d698);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_0036d838(void) {
    FUN_0047bf98(&D_006F4030, 0x14);
    D_006F4030.maxDist = 100000000.0f;
    D_006F4030.count = 0;

    WaterAlphaListPool* alphaPool = (WaterAlphaListPool*)D_006F4078;
    FUN_0047c048(alphaPool, 0x10);
    alphaPool->maxDist = 100000000.0f;
    alphaPool->count = 0;

    AlphaList* entityList = (AlphaList*)D_006F40D0;
    FUN_0047bf98(entityList, 200);
    entityList->maxDist = 100000000.0f;
    entityList->count = 0;

    AlphaList* flaggedEntityList = (AlphaList*)D_006F4118;
    FUN_0047bf98(flaggedEntityList, 0x1E);
    flaggedEntityList->maxDist = 100000000.0f;
    flaggedEntityList->count = 0;

    FUN_00324a18((u32)FUN_0039ec18);
    FUN_00324a18((u32)func_0036DC78);
    FUN_00324a18((u32)FUN_0036de58);
    FUN_00324a18((u32)func_0036DF88);
    FUN_00324a18((u32)FUN_0036e2e8);
    FUN_00324a18((u32)func_0036E418);
    FUN_00324a18((u32)FUN_0036db80);
    FUN_00324a18((u32)FUN_0036e100);
    FUN_00324a18((u32)FUN_0036e1f8);
    FUN_00324a18((u32)func_0036E580);
    FUN_00324a18((u32)func_0036E5C8);
    FUN_00324a18((u32)func_0036E6C8);
    FUN_00324a18((u32)func_0036E7B8);
    FUN_00324a18((u32)func_0036E8F0);
    FUN_00324a18((u32)func_0036EA90);
    FUN_00324a18((u32)func_0036EA40);
    FUN_00324a18((u32)func_0036EB28);
    FUN_00324a18((u32)func_0036EAD8);
    FUN_00324a18((u32)FUN_0036eb70);
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d838);
#endif

extern "C" void FUN_0036d9d0(u8* param_1, void* param_2) {
    if (param_2 != NULL) {
        for (s32 i = 0; i < 9000; i++) {
            void* mi = (i < D_004CD10C) ? D_00486518[i] : NULL;
            if (param_2 == mi) {
                *(s16*)(param_1 + 0x28) = (s16)i;
                return;
            }
        }
    }
    *(s16*)(param_1 + 0x28) = -1;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (branch inversion diff)
extern "C" void* FUN_0036da30(u8* param_1) {
    s16 idx = *(s16*)(param_1 + 0x28);
    if (idx != -1 && idx < D_004CD10C) {
        return D_00486518[idx];
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036da30);
#endif

extern "C" void FUN_0036da78(u8* self, u32 flags) {
    *(u16*)(self + 0x2A) |= flags;
}

extern "C" void FUN_0036da88(u8* self, u32 flags) {
    *(u16*)(self + 0x2A) &= ~flags;
}

extern "C" s16 FUN_0036daa0(u8* self) {
    return *(s16*)(self + 0x2A);
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_0036daa8(WaterRenderNode* node) {
    if (node->type == 2) {
        RwFrame* frame = node->rwFrame;
        D_006F415C = FUN_0036f0c0(frame);
        f32 dx = D_00488E0C[0] - frame->modelling.pos.x;
        f32 dy = D_00488E0C[1] - frame->modelling.pos.y;
        f32 dz = D_00488E0C[2] - frame->modelling.pos.z;
        f32 horizontal = CVectorSqrt(dx * dx + dy * dy);
        f32 angle;
        if (dz != 0.0f || horizontal != 0.0f) {
            angle = CVectorAtan2(dz, horizontal);
        } else {
            angle = 0.0f;
        }
        D_006F4160 = angle;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036daa8);
#endif

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036DB70);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" WaterRenderNode* FUN_0036db80(WaterRenderNode* node) {
    void* modelInfo = FUN_0036da30((u8*)node);
    WaterRenderNode* lod = FUN_003a52f8(CVectorSqrt(D_006F415C), modelInfo);
    if (lod != NULL) {
        void* frame = lod->frame;
        if (frame != node->frame) {
            FUN_0039e160(node, frame, 4);
        }
        FUN_0039ec18(node);
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036db80);
#endif

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036DBF0);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_0036dbf8(WaterRenderNode* node, s32 alpha) {
    WaterRenderGroup* group = node->frame;
    u8 savedFlags = group->flags;
    group->flags = savedFlags | 0x40;
    FUN_00120c40(group, (void*)func_0036DB70, alpha);
    FUN_0039ec18(node);
    FUN_00120c40(group, (void*)func_0036DB70, 0xFF);
    group->flags = savedFlags;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036dbf8);
#endif

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036DC78);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" f32 FUN_0036dcc8(CMatrix* mat1, CMatrix* mat2, u32 flags) {
    f32 dx = mat1->pos.x - D_00488E0C[0];
    f32 dy = mat1->pos.y - D_00488E0C[1];
    f32 dz = mat1->pos.z - D_00488E0C[2];

    f32 dist;
    if ((flags & 0x30) != 0) {
        dist = dx * mat2->up.x + dy * mat2->up.y + dz * mat2->up.z;
    } else if ((flags & 0xC) != 0) {
        dist = dx * mat2->right.x + dy * mat2->right.y + dz * mat2->right.z;
    } else {
        dist = 0.0f;
    }

    if ((flags & 0x24) != 0) {
        dist = -dist;
    }

    if ((flags & 0x600) != 0) {
        f32 other;
        if ((flags & 0x200) != 0) {
            other = -(dx * mat2->up.x + dy * mat2->up.y + dz * mat2->up.z);
        } else {
            other = dx * mat2->up.x + dy * mat2->up.y + dz * mat2->up.z;
        }
        if (dist < 0.0f && other < 0.0f) {
            dist += other;
        }
        if (dist <= 0.0f) {
            return dist;
        }
        if (0.0f < other) {
            dist += other;
        }
    }
    return dist;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036dcc8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" WaterRenderNode* FUN_0036de58(WaterRenderNode* node) {
    if (D_006F415C < D_004CD5BC) {
        RwFrame* animFrame = node->anim->frame;
        s32 flags = FUN_0036daa0((u8*)node);
        if (D_004CD5C0 < D_006F415C && (flags & 0x800) == 0 && D_006F4160 < 0.2f) {
            CMatrix* mat = (CMatrix*)FUN_001b50b0(node->rwFrame);
            CMatrix* animMat = (CMatrix*)FUN_001b50b0(animFrame);
            f32 dist = FUN_0036dcc8(mat, animMat, (u32)flags);
            if (0.0f < dist) {
                if ((flags & 0x100) != 0) {
                    return node;
                }
                if (D_006F415C * 0.1f < dist * dist) {
                    return node;
                }
            }
        }
        FUN_0039ec18(node);
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036de58);
#endif

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036DF88);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" WaterRenderNode* FUN_0036e100(WaterRenderNode* node) {
    if (D_006F415C < D_004CD5C4) {
        RwFrame* animFrame = node->anim->frame;
        CMatrix* mat = (CMatrix*)FUN_001b50b0(node->rwFrame);
        CMatrix* animMat = (CMatrix*)FUN_001b50b0(animFrame);
        f32 dist = D_006F415C +
            (mat->pos.x - D_00488E0C[0]) * animMat->at.x +
            (mat->pos.y - D_00488E0C[1]) * animMat->at.y +
            (mat->pos.z - D_00488E0C[2]) * animMat->at.z;
        if (FUN_0036edf0(dist, node, 1) == 0) {
            FUN_0039ec18(node);
        }
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036e100);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" WaterRenderNode* FUN_0036e1f8(WaterRenderNode* node) {
    if (D_006F415C < D_004CD5BC) {
        RwFrame* animFrame = node->anim->frame;
        CMatrix* mat = (CMatrix*)FUN_001b50b0(node->rwFrame);
        CMatrix* animMat = (CMatrix*)FUN_001b50b0(animFrame);
        f32 dist = D_006F415C -
            ((mat->pos.x - D_00488E0C[0]) * animMat->right.x +
             (mat->pos.y - D_00488E0C[1]) * animMat->right.y +
             (mat->pos.z - D_00488E0C[2]) * animMat->right.z);
        if (FUN_0036edf0(dist, node, 1) == 0) {
            FUN_0039ec18(node);
        }
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036e1f8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" WaterRenderNode* FUN_0036e2e8(WaterRenderNode* node) {
    if (D_006F415C < D_004CD5C4) {
        RwFrame* animFrame = node->anim->frame;
        s32 flags = FUN_0036daa0((u8*)node);
        if (D_004CD5C0 < D_006F415C && (flags & 0x800) == 0 && D_006F4160 < 0.2f) {
            CMatrix* mat = (CMatrix*)FUN_001b50b0(node->rwFrame);
            CMatrix* animMat = (CMatrix*)FUN_001b50b0(animFrame);
            f32 dist = FUN_0036dcc8(mat, animMat, (u32)flags);
            if (0.0f < dist) {
                if ((flags & 0x100) != 0) {
                    return node;
                }
                if (D_006F415C * 0.1f < dist * dist) {
                    return node;
                }
            }
        }
        FUN_0039ec18(node);
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036e2e8);
#endif

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036E418);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036E580);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036E5C8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036E6C8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036E7B8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036E8F0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036EA40);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036EA90);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036EAD8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036EB28);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" WaterRenderNode* FUN_0036eb70(WaterRenderNode* node) {
    WaterAnimNode* anim = node->anim;
    f32 dist = FUN_0036f0c0(anim->frame);
    if (dist < D_004CD5CC) {
        s32 alpha = FUN_0036ed68((u8*)anim);
        FUN_0036dbf8(node, alpha);
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036eb70);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (redundant null check optimized out)
extern "C" void FUN_0036ebd8(u8* param_1, void* param_2) {
    if (param_2 == NULL) {
        param_2 = (void*)FUN_0039ec18;
    }
    *(void**)(param_1 + 0x24) = param_2;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036ebd8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_0036ebf8(void* param) {
    D_00488E08 = param;
    D_00488E0C = (f32*)((u8*)FUN_0018f440(param) + 0x40);

    f32 lod = TheCamera.LODDistMultiplier;
    s16 camMode = TheCamera.Cams[TheCamera.ActiveCam].Mode;
    if (camMode == 1 || camMode == 0x25) {
        D_004CD5C0 = 1000000.0f;
    } else {
        D_004CD5C0 = lod * lod * 400.0f;
    }

    f32 gen = TheCamera.GenerationDistMultiplier;
    D_004CD5D8 = lod * lod * 4900.0f;
    D_004CD5BC = gen * gen * 4900.0f;
    D_004CD5C4 = gen * gen * 22500.0f;
    D_004CD5D0 = gen * gen * 8100.0f;
    D_004CD5D4 = gen * gen * 10000.0f;
    D_004CD5C8 = gen * gen * 3600.0f;
    D_004CD5CC = D_004CD5D8;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036ebf8);
#endif

extern "C" s32 FUN_0036ed38(u8* rwObj) {
    return *(s32*)(rwObj + 0xAC);
}

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036ED40);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036ED48);

extern "C" void FUN_0036ed60(u8* rwObj, s32 alpha) {
    *(s32*)(rwObj + 0x14) = alpha;
}

extern "C" s32 FUN_0036ed68(u8* rwObj) {
    return *(s32*)(rwObj + 0x14);
}

extern "C" void FUN_0036ed70(void) {
    FUN_0047c140(&D_006F4030);
}

extern "C" void FUN_0036ed90(void) {
    FUN_0047c1f8(D_006F4078);
}

extern "C" void FUN_0036edb0(void) {
    FUN_0047c140(D_006F40D0);
    FUN_0047c140(D_006F4118);
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036EDE0);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 FUN_0036edf0(f32 dist, WaterRenderNode* renderNode, s32 useAlpha) {
    WaterAlphaKey key;
    key.renderNode = renderNode;
    key.dist = dist;
    if (useAlpha == 0) {
        return FUN_0047c2f0(&D_006F4030, &key) != NULL;
    }

    u8 alpha = 0xFF;
    FUN_00120c40(renderNode->frame, (void*)func_0036EDE0, (u32)&alpha);
    key.alpha = alpha;
    return FUN_0047c250(D_006F4078, &key) != NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036edf0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 FUN_0036ee70(f32 dist, CEntity* ent) {
    EntityListKey key;
    key.entity = ent;
    key.dist = dist;
    if ((ent->m_nFlags & (1ULL << 45)) != 0 &&
        FUN_0047c2f0(D_006F4118, &key) != NULL) {
        return 1;
    }
    return FUN_0047c2f0(D_006F40D0, &key) != NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036ee70);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (load-delay nop scheduling diff)
extern "C" void FUN_0036eed0(void) {
    for (AlphaNode* p = D_006F4030.head; p != (AlphaNode*)&D_006F4030; p = p->next) {
        FUN_0039ec18(p->item);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036eed0);
#endif

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036EF28);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_0036ef38(void) {
    WaterAlphaListPool* pool = (WaterAlphaListPool*)D_006F4078;
    WaterAlphaNode* node = pool->head;
    if (node == (WaterAlphaNode*)pool) {
        return;
    }
    do {
        WaterRenderNode* renderNode = node->renderNode;
        FUN_00120c40(renderNode->frame, (void*)func_0036EF28, node->alpha);
        FUN_0039ec18(renderNode);
        node = node->next;
    } while (node != (WaterAlphaNode*)pool);
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036ef38);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_0036efa8(AlphaList* list) {
    AlphaNode* node = list->head;
    if (node == (AlphaNode*)list) {
        return;
    }
    do {
        CEntity* entity = (CEntity*)node->item;
        if (entity->m_pRwObject != NULL) {
            CSimpleModelInfo* mi = (CSimpleModelInfo*)CModelInfo::GetModelInfo(entity->m_nModelIndex);
            if (mi->m_type == MITYPE_SIMPLE && mi->IsNoZwrite()) {
                FUN_00175198(6, 0);
            }
            FUN_0035d610(entity, 1);
            if (mi->m_type == MITYPE_SIMPLE) {
                if (mi->IsNoZwrite()) {
                    FUN_00175198(6, 1);
                }
            }
        }
        node = node->next;
    } while (node != (AlphaNode*)list);
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036efa8);
#endif

extern "C" void FUN_0036f0a0(void) {
    FUN_0036efa8((AlphaList*)D_006F40D0);
}

extern "C" f32 FUN_0036f0c0(void* param_1) {
    u8* m = (u8*)FUN_001b50b0(param_1);
    CVector* pos = (CVector*)(m + 0x30);
    CVector diff;
    diff.x = pos->x - D_00488E0C[0];
    diff.y = pos->y - D_00488E0C[1];
    diff.z = pos->z - D_00488E0C[2];
    return diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
}

extern "C" f32 FUN_0036f130(CVector* param_1) {
    CVector diff;
    diff.x = param_1->x - D_00488E0C[0];
    diff.y = param_1->y - D_00488E0C[1];
    diff.z = param_1->z - D_00488E0C[2];
    return diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
}

extern "C" void FUN_0036f188(s32 param_1, s32 param_2) {
    if (param_2 == 0xFFFF && param_1 != 0) {
        D_006F4070 = 0;
        D_006F40C8 = 0;
        D_006F4110 = 0;
        D_006F4158 = 0;
    }
}

extern "C" void FUN_0036f1c0(void) {
    FUN_0036f188(1, 0xFFFF);
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_0036f1e0(void* param_1) {
    WaterDisplayMode* mode = (WaterDisplayMode*)param_1;

    mode->tag00 = 0x8026;
    if (mode->field64 == 1) {
        mode->tag08 = (mode->field60 == 1) ? 3 : 1;
    } else {
        mode->tag08 = 2;
    }

    u64 oldTag20 = mode->tag20;
    s32 field50 = (s16)mode->field50;
    u64 bits50 = ((u64)((s32)((u32)(u16)mode->field50 << 16) >> 22) & 0x3F) << 9;
    u64 bits4E = ((u64)mode->field4E & 0x1F) << 15;
    mode->tag20 = (oldTag20 & 0xFFFFF800FFF001FFULL) | bits50 | bits4E;

    s32 horizontalTrim;
    if (mode->field6C == 0) {
        mode->tag28 = (mode->tag28 & 0xFFC007FFFFFFFE00ULL) | 0x80000000000ULL;
        horizontalTrim = 3;
        mode->tag20 = (oldTag20 & 0xFFC00000FFF00000ULL) | bits50 | bits4E | 0x80000000000ULL;
    } else {
        mode->tag28 = (mode->tag28 & 0xFFC007FFFFFFFE00ULL) | ((u64)(s64)mode->field42 & 0x1FF);
        mode->tag20 = (oldTag20 & 0xFFC00000FFF00000ULL) | bits50 | bits4E |
                      ((u64)(s64)mode->field40 & 0x1FF);
        horizontalTrim = 1;
    }
    mode->tag28 = (mode->tag28 & 0xFFFFF800FFF001FFULL) | bits50 | bits4E;

    s32 field56 = (s16)mode->field56;
    s32 field54 = (s16)mode->field54;
    s32 field52 = (s16)mode->field52;

    if (mode->field68 == 2) {
        if (mode->field64 != 1) {
            field56 += 0x19;
            s32 blocks = (field50 + 0x9FF) / field50;
            u64 packed = (u64)(field54 * blocks + 0x27C);
            mode->tag10 = (packed & 0xFFF) |
                          ((u64)(field56 & 0xFFF) << 12) |
                          ((u64)(blocks - 1) << 23) |
                          ((u64)(blocks * field50 - 1) << 32) |
                          ((u64)(field52 - horizontalTrim) << 44);
        } else {
            s32 blocks = (field50 + 0x9FF) / field50;
            u64 packed = ((u64)(field54 * blocks + 0x27C) & 0xFFF) |
                         ((u64)((s16)mode->field56 + 0x32) & 0xFFF) << 12 |
                         ((u64)(blocks - 1) << 23) |
                         ((u64)(blocks * field50 - 1) << 32);
            s32 horizontal = (mode->field60 == 0) ? (field52 - horizontalTrim)
                                                  : (field52 * 2 - horizontalTrim);
            mode->tag10 = packed | ((u64)horizontal << 44);
        }
    } else if (mode->field68 == 3) {
        if (mode->field64 != 1) {
            field56 += 0x24;
            s32 blocks = (field50 + 0x9FF) / field50;
            u64 packed = (u64)(field54 * blocks + 0x290);
            mode->tag10 = (packed & 0xFFF) |
                          ((u64)(field56 & 0xFFF) << 12) |
                          ((u64)(blocks - 1) << 23) |
                          ((u64)(blocks * field50 - 1) << 32) |
                          ((u64)(field52 - horizontalTrim) << 44);
        } else {
            s32 blocks = (field50 + 0x9FF) / field50;
            u64 packed = ((u64)(field54 * blocks + 0x290) & 0xFFF) |
                         ((u64)((s16)mode->field56 + 0x48) & 0xFFF) << 12 |
                         ((u64)(blocks - 1) << 23) |
                         ((u64)(blocks * field50 - 1) << 32);
            s32 horizontal = (mode->field60 == 0) ? (field52 - horizontalTrim)
                                                  : (field52 * 2 - horizontalTrim);
            mode->tag10 = packed | ((u64)horizontal << 44);
        }
    } else {
        s32 blocks = 0x60E / field50;
        mode->tag10 = (u64)(s64)(field54 + 0xE8) |
                      ((u64)(s64)(field56 + 0x23) << 12) |
                      ((u64)(s64)(blocks - 1) << 23) |
                      ((u64)(s64)(field50 * blocks - 1) << 32) |
                      ((u64)(s64)(field52 - horizontalTrim) << 44);
    }

    WaterDisplayMode* globalMode = (WaterDisplayMode*)D_00488E88;
    if (globalMode->field7C != 0) {
        globalMode->tag00 |= 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036f1e0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_0036f598(void* param_1) {
    WaterDisplayMode* self = (WaterDisplayMode*)param_1;
    FUN_0036f1e0(param_1);

    self->tag30 = self->tag20;
    self->tag38 = self->tag28;
    self->tag18 = self->tag10;

    u64 next = (((self->tag20 >> 43) & 0x7FF) + 1) & 0x7FF;
    u64 prev = (((self->tag10 >> 44) & 0x7FF) - 1) & 0x7FF;

    self->tag28 = (self->tag28 & 0xFFC007FFFFFFFFFFULL) | (next << 43);
    self->tag10 = (self->tag10 & 0xFF800FFFFFFFFFFFULL) | (prev << 44);
    self->tag20 = (self->tag20 & 0xFFC007FFFFFFFFFFULL) | (next << 43);
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036f598);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void FUN_0036f688(WaterDmaPacket* packet) {
    packet->slotA0 = packet->chain10;
    packet->slotA8 = 0x4D;
    packet->slotB0 = packet->chain20;
    packet->slotB8 = 0x4F;
    packet->slotC0 = packet->chain30;
    packet->slotC8 = 0x19;
    packet->slotD0 = packet->chain40;
    packet->slotD8 = 0x41;
    packet->slotE0 = packet->chain80;
    packet->slotE8 = 0x48;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036f688);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_0036f6e0(WaterDmaSetup* packet, s16 param_2, s16 param_3,
                             s16 param_4, s16 param_5, s16 param_6, s16 param_7) {
    packet->tag00 = 0x100000000000800EULL;
    packet->tag08 = 0xE;
    packet->cmd18 = 0x4C;
    packet->cmd28 = 0x4E;
    packet->cmd38 = 0x18;
    packet->cmd48 = 0x40;
    packet->cmd58 = 0x1A;
    packet->cmd68 = 0x46;
    packet->cmd78 = 0x45;
    packet->cmd88 = 0x47;
    packet->cmd98 = 0x44;

    packet->data10 = (u64)(s64)param_2 |
                     (((u64)(((s32)param_4 + 0x3F) >> 6) & 0x3F) << 16) |
                     ((u64)(param_3 & 0xF) << 24);

    u64 data20 = (u64)(s64)param_6 | ((u64)(param_7 & 0xF) << 24);
    if (((packet->flags80 >> 16) & 1) == 0) {
        packet->data20 = data20 | 0x100000000ULL;
        packet->flags80 = (packet->flags80 & ~0x60000ULL) | 0x30000ULL;
    } else {
        packet->data20 = data20;
    }

    packet->bounds40 = ((u64)(s64)(param_4 - 1) << 16) |
                       ((u64)(s64)(param_5 - 1) << 48);

    packet->flags50 |= 1;
    packet->flags60 |= 1;
    if (param_3 & 2) {
        packet->flags70 |= 1;
    } else {
        packet->flags70 &= ~1ULL;
    }
    packet->const90 = 0x0716524334256170ULL;
    __asm__ volatile("sync");
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036f6e0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_0036f900(WaterDisplayMode* mode) {
    WaterDisplaySlot* slot = (WaterDisplaySlot*)&D_00488E10[mode->field44 * 15];
    WaterDmaTagPacket* tag = (WaterDmaTagPacket*)slot->dmaTag;
    WaterVifPacket* vif = (WaterVifPacket*)slot->vifData;
    WaterVifPacket* vifCopy = (WaterVifPacket*)slot->vifDataCopy;

    s32 field50Scaled = (s32)((u32)(u16)mode->field50 << 16) >> 22;

    tag->tag00 = 0;
    tag->tag10 = 0x30000;
    tag->tag20 = (u64)(s64)mode->xOffset |
                 ((u64)((u16)mode->field4E & 0xF) << 24) |
                 0x100000000ULL;
    tag->tag30 = ((u64)(s64)field50Scaled << 16) |
                 ((u64)(s64)mode->field4E << 24);
    tag->tag40 = (u64)(((u16)mode->field4E >> 1) & 1);
    tag->tag60 = 0x100000261ULL;
    tag->tag50 = ((u64)(s64)((s16)mode->field50 - 1) << 16) |
                 ((u64)(s64)((s16)mode->field52 - 1) << 48);
    tag->tag70 = ((u64)(s64)mode->field40 << 5) |
                 ((u64)(s64)((s32)((u32)(u16)mode->width << 16) >> 22) << 14) |
                 ((u64)(s64)mode->field58 << 20) |
                 0xEA8000000ULL;

    vif->field00 = 0x508B400000008001ULL;
    vif->field0C = field50Scaled;
    vif->field10 = 0x80;
    vif->field14 = 0x80;
    vif->field18 = 0x80;
    vif->field1C = 0x80;
    vif->field20 = 0x3F800008;
    vif->field24 = 8;
    vif->field30 = 0x3F800000;
    vif->field34 = 0;

    union {
        s32 i;
        f32 f;
    } scaleBits;
    s32 quotient = ((s32)mode->width << 4) / (field50Scaled * 2);
    scaleBits.i = quotient + 0x3F800000;
    vif->field40 = scaleBits.f - 1.0f;
    vif->field44 = ((s32)mode->height << 4) + 8;
    vif->field50 = 0x38800000;
    vif->field54 = (s32)mode->field52 << 4;

    u64* src = (u64*)vif;
    u64* dst = (u64*)vifCopy;
    for (s32 i = 0; i < 12; i++) {
        dst[i] = src[i];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036f900);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_0036fba0(WaterDisplayMode* mode, s32 renderMode) {
    s32 widthT = mode->width + 0x3F;
    s32 widthRounded = (widthT >= 0) ? widthT : mode->width + 0x7E;
    s32 blocksX = widthRounded >> 6;

    s32 blocksY;
    if ((mode->flags & 2) == 0) {
        s32 t = mode->height + 0x1F;
        s32 v = (t >= 0) ? t : mode->height + 0x3E;
        blocksY = (v << 11) >> 16;
    } else {
        s32 t = mode->height + 0x3F;
        s32 v = (t >= 0) ? t : mode->height + 0x7E;
        blocksY = v >> 6;
    }
    s32 blockHalf1 = (s32)((u32)(blocksX * blocksY) << 16) >> 17;

    s32 widthT2 = mode->width + 0x3F;
    s32 widthRounded2 = (widthT2 >= 0) ? widthT2 : mode->width + 0x7E;
    s32 blocksX2 = widthRounded2 >> 6;

    s32 blocksY2;
    if ((mode->field58 & 2) == 0) {
        s32 t = mode->height + 0x1F;
        s32 v = (t >= 0) ? t : mode->height + 0x3E;
        blocksY2 = (v << 11) >> 16;
    } else {
        s32 t = mode->height + 0x3F;
        s32 v = (t >= 0) ? t : mode->height + 0x7E;
        blocksY2 = v >> 6;
    }
    s32 blockHalf2 = (s32)((u32)(blocksX2 * blocksY2) << 16) >> 17;

    s32 widthScaled = (s32)((u32)(u16)mode->width << 16) >> 22;
    s32 bufferIndex = mode->field44;
    WaterDisplaySlot* slot = &((WaterDisplaySlot*)D_00488E10)[bufferIndex];
    WaterVifPacket* vif = (WaterVifPacket*)slot->animVif;
    WaterVifPacket* vifCopy = (WaterVifPacket*)slot->animVifCopy;
    WaterDmaTagPacket* tag = (WaterDmaTagPacket*)slot->animDmaTag;
    s16 otherBlocks = (bufferIndex == 0) ? mode->field42 : mode->field40;

    vif->field10 = 0;
    vif->field14 = 0;
    vif->field18 = 0;
    vif->field1C = 0;
    vif->pad28 = 0;
    vif->pad38 = 0;

    if (mode->field58 & 2) {
        mode->field78 &= (s32)0xFFF8F8F8u;
    }

    s32 vifHeight = mode->height;

    if (renderMode == 1) {
        bool tall = (mode->field58 & 2) != 0 || (mode->flags & 2) != 0;
        u16 maskedHeight = (u16)mode->height & (tall ? 0x7F : 0x3F);
        if (maskedHeight == 0) {
            tag->tag10 = (u64)(s64)((s32)mode->xOffset + blockHalf1) |
                         ((u64)(s64)(s16)mode->flags << 24);
            tag->tag20 = (u64)(s64)mode->xOffset |
                         ((u64)(s64)widthScaled << 16) |
                         ((u64)(s64)mode->field58 << 24);
            vifHeight = (s32)((u32)(u16)mode->height << 16) >> 17;
        } else {
            tag->tag10 = (u64)(s64)mode->xOffset |
                         ((u64)(s64)(s16)mode->flags << 24);
            tag->tag20 = (u64)(s64)otherBlocks |
                         ((u64)(s64)widthScaled << 16) |
                         ((u64)(s64)mode->field58 << 24) |
                         0xFFFFFFFF00000000ULL;
        }
    } else if (renderMode == 2) {
        bool tall = (mode->field58 & 2) != 0 || (mode->flags & 2) != 0;
        u16 maskedHeight = (u16)mode->height & (tall ? 0x7F : 0x3F);
        if (maskedHeight != 0) {
            tag->tag10 = (u64)(s64)mode->xOffset |
                         ((u64)(s64)(s16)mode->flags << 24) |
                         0x100000000ULL;
        } else {
            tag->tag10 = (u64)(s64)(otherBlocks + blockHalf2) |
                         ((u64)(s64)(s16)mode->flags << 24);
            vifHeight = (s32)((u32)(u16)mode->height << 16) >> 17;
        }
        tag->tag20 = (u64)(s64)otherBlocks |
                     ((u64)(s64)widthScaled << 16) |
                     ((u64)(s64)mode->field58 << 24);
    } else if (renderMode == 3) {
        u8* colorBytes = (u8*)&mode->field78;
        vif->field10 = colorBytes[0];
        vif->field14 = colorBytes[1];
        vif->field18 = colorBytes[2];
        vif->field1C = colorBytes[3];

        bool tall = (mode->field58 & 2) != 0 || (mode->flags & 2) != 0;
        u16 maskedHeight = (u16)mode->height & (tall ? 0x3F : 0x1F);
        bool bothFlags = (mode->field58 & 2) != 0 && (mode->flags & 2) != 0;
        if (bothFlags && maskedHeight == 0 && mode->field78 == 0) {
            vifHeight = ((s32)mode->height) >> 1;
            tag->tag20 = (u64)(s64)otherBlocks |
                         ((u64)(s64)widthScaled << 16);
            tag->tag10 = (u64)(s64)mode->xOffset | 0x30000000ULL;
        } else {
            tag->tag20 = (u64)(s64)otherBlocks |
                         ((u64)(s64)widthScaled << 16) |
                         ((u64)(s64)mode->field58 << 24);
            tag->tag10 = (u64)(s64)mode->xOffset |
                         ((u64)(s64)(s16)mode->flags << 24);
        }
    }

    if (renderMode != 0) {
        tag->tag30 = 0;
        tag->tag00 = 0x30000;
        tag->tag40 = 0;
        tag->tag50 = ((u64)(s64)(mode->width - 1) << 16) |
                     ((u64)(s64)(mode->height - 1) << 48);

        vif->field00 = 0x3003400000008001ULL;
        vif->field0C = widthScaled;
        vif->field30 = 0x200;
        vif->field34 = vifHeight << 4;
        vif->field20 = 0;
        vif->field24 = 0;

        u64* src = (u64*)vif;
        u64* dst = (u64*)vifCopy;
        for (s32 i = 0; i < 8; i++) {
            dst[i] = src[i];
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036fba0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_00370058(s32 param_1, s32 param_2) {
    WaterDisplayMode* mode = (WaterDisplayMode*)D_00488E88;
    s32 oldField64 = mode->field64;

    s32 newMode = 2;
    if (param_1 == 2) {
        newMode = 3;
    } else if (param_1 == 4) {
        newMode = 0x50;
        param_2 = 0;
    }

    if (param_2 == 1) {
        mode->field64 = 1;
        mode->field60 = 1;
        mode->field70 = 1;
    } else if (param_2 == 0) {
        mode->field64 = 0;
        mode->field60 = 1;
        mode->field70 = 0;
    } else if (param_2 < 4) {
        mode->field64 = 1;
        mode->field60 = 0;
        mode->field70 = 0;
    }

    if (mode->field68 != newMode || oldField64 != mode->field64) {
        mode->field68 = newMode;
        FUN_00447670(0, (s16)mode->field64, (s16)mode->field68, (s16)mode->field60);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370058);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_00370160(s16 param_1, s16 param_2, u16 param_3,
                             s16 param_4, s16 param_5, u16 param_6, u16 param_7) {
    WaterDisplayMode* mode = (WaterDisplayMode*)D_00488E88;

    mode->field78 = 0;
    mode->field50 = param_1;
    mode->field52 = param_2;
    mode->field4E = (s16)param_3;
    mode->width = param_4;
    mode->height = param_5;
    mode->field58 = (s16)param_6;
    mode->flags = param_7;
    mode->field74 = 3;

    s32 widthT = param_1 + 0x3F;
    s32 blocksX = (widthT >= 0) ? widthT : param_1 + 0x7E;
    blocksX >>= 6;

    s32 blocksY;
    if ((param_3 & 2) == 0) {
        s32 t = param_2 + 0x1F;
        s32 v = (t >= 0) ? t : param_2 + 0x3E;
        blocksY = v >> 5;
    } else {
        s32 t = param_2 + 0x3F;
        s32 v = (t >= 0) ? t : param_2 + 0x7E;
        blocksY = v >> 6;
    }

    s16 blockCount = (s16)(blocksX * blocksY);
    mode->field42 = blockCount;
    mode->field40 = blockCount;

    s32 width2T = param_4 + 0x3F;
    s32 blocksX2 = (width2T >= 0) ? width2T : param_4 + 0x7E;
    blocksX2 >>= 6;

    s32 blocksY2;
    if ((param_6 & 2) == 0) {
        s32 t = param_5 + 0x1F;
        s32 v = (t >= 0) ? t : param_5 + 0x3E;
        blocksY2 = v >> 5;
    } else {
        s32 t = param_5 + 0x3F;
        s32 v = (t >= 0) ? t : param_5 + 0x7E;
        blocksY2 = v >> 6;
    }
    mode->xOffset = (s16)(mode->field40 + (s16)(blocksX2 * blocksY2));

    if (param_5 > 0x120) {
        mode->field70 = 0;
    }
    mode->field6C = 0;
    mode->field48 = 2;
    FUN_0036f598(mode);
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370160);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 FUN_00370300(s32 cause) {
    if (cause == 2) {
        D_006F4268 = 1;
        D_00488EA0 = D_00488EA0 + 1;
        for (s32 i = 0; i < 8; i++) {
            if (D_006F4248[i] != NULL) {
                D_006F4248[i](D_007490B0[i]);
            }
        }
    } else {
        D_006F4268 = 0;
    }
    __asm__ volatile("sync");
    __asm__ volatile("ei");
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370300);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (delay slot scheduling diff)
extern "C" s32 FUN_003703a8(void) {
    return D_00488EA0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_003703a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (delay slot scheduling diff)
extern "C" void FUN_003703b8(void) {
    do {
    } while (D_006F4268 == 0);
    D_006F4268 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_003703b8);
#endif

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_003703E8);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_003703f0(void (*callback)(s32), s32 arg) {
    FUN_0046d4a8();
    if (D_006F4248[0] == NULL) {
        D_006F4248[0] = callback;
        D_007490B0[0] = arg;
    } else {
        for (s32 i = 1; i < 8; i++) {
            if (D_006F4248[i] == NULL) {
                D_006F4248[i] = callback;
                D_007490B0[i] = arg;
                break;
            }
        }
    }
    FUN_0046d4f8();
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_003703f0);
#endif

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00370478);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_00370480(s32 param_1, s32 param_2, s16 param_3, s16 param_4,
                             s16 param_5, s16 param_6, s16 param_7, s16 param_8,
                             s16 param_9) {
    D_006F4240 = 1;

    if (D_00488E98 == 0) {
        WaterDisplayMode* mode = (WaterDisplayMode*)((u32)D_006F41C0 | 0x20000000u);
        D_00488E88 = (u8*)mode;
        mode->field68 = -1;
        mode->field64 = -1;
        mode->field54 = 0;
        mode->field56 = 0;
        mode->field44 = 0;
    }

    WaterDisplayMode* mode = (WaterDisplayMode*)D_00488E88;
    if (param_1 == 3) {
        mode->field7C = 1;
    } else {
        mode->field7C = 0;
    }

    FUN_00370058(param_2, param_1);

    if (D_00488E98 == 0) {
        for (u32 i = 0; i < 0x1E; i++) {
            D_00488E10[i] |= 0x20000000u;
        }
        FUN_00447548();
        D_006F4180.maxCount = 0;
        D_006F4180.initCount = 1;
        D_00488E9C = CreateSema(&D_006F4180);
        D_00488E90 = FUN_002f46f8(2, (void*)FUN_00370300, 0, 0);
        D_00488E94 = FUN_002f46f8(3, (void*)FUN_00370300, 0, 0);
        D_00488E98 = 1;
        D_004CD5E0 = 0x50000;
    }

    FUN_00370160(param_3, param_4, (u16)param_5, param_6, param_7,
                 (u16)param_8, (u16)param_9);
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370480);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (branch/register allocation diff)
extern "C" s32 FUN_00370668(void) {
    if (D_00488E90 < 0 || D_00488E94 < 0) {
        return 0;
    }
    D_00488E98 = 0;
    FUN_002f4758(2, D_00488E90);
    FUN_002f4758(3, D_00488E94);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370668);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_003706c8(void) {
    WaterDisplayMode* mode = (WaterDisplayMode*)D_00488E88;
    WaterDisplaySlot* slots = (WaterDisplaySlot*)D_00488E10;

    D_00488E8C++;
    s32 renderMode = mode->field74;
    mode->field44 ^= 1;

    u64 csr = *(volatile u64*)0x12001000ULL;
    u32 fieldBit = (u32)((csr >> 13) & 1);

    if (D_006F4240 == 0) {
        *(volatile u64*)0x12000000ULL = mode->tag00;
        *(volatile u64*)0x12000020ULL = mode->tag08;
        *(volatile u64*)0x12000080ULL = mode->tag10;
        *(volatile u64*)0x120000A0ULL = mode->tag18;
        *(volatile u64*)0x12000070ULL = (mode->field44 == 0) ? mode->tag20 : mode->tag28;
        *(volatile u64*)0x12000090ULL = (mode->field44 == 0) ? mode->tag30 : mode->tag38;
    } else {
        *(volatile u64*)0x12000000ULL = 4;
        D_006F4240 = 0;
    }

    WaterDisplaySlot* slot = &slots[mode->field44];
    WaterDmaPacket* packet = (WaterDmaPacket*)slot->packet;
    packet->chain80 = D_004CD5E0;

    if (mode->field48 != 0) {
        if (mode->field44 == 0) {
            FUN_0036f6e0((WaterDmaSetup*)slots[0].packet,
                         mode->field42, mode->field58,
                         mode->width, mode->height, mode->xOffset, (s16)mode->flags);
            FUN_0036f688((WaterDmaPacket*)slots[0].packet);
        } else {
            FUN_0036f6e0((WaterDmaSetup*)slots[1].packet,
                         mode->field40, mode->field58,
                         mode->width, mode->height, mode->xOffset, (s16)mode->flags);
            FUN_0036f688((WaterDmaPacket*)slots[1].packet);
        }
        FUN_0036f900(mode);
        FUN_0036fba0(mode, renderMode);
        mode->field48--;
    }

    s32 widthHalf = (s32)((u32)(u16)mode->width << 16) >> 17;
    s32 heightHalf = (s32)((u32)(u16)mode->height << 16) >> 17;
    u64 displayWindow = ((u64)(s64)(0x800 - widthHalf) << 4) |
                        ((u64)(s64)(0x800 - heightHalf) << 36);
    if (mode->field70 != 0 && fieldBit == 0) {
        displayWindow += (u64)8 << 32;
    }
    WaterDmaPacket* displayPacket = (WaterDmaPacket*)slot->packet;
    *(u64*)((u8*)displayPacket + 0x30) = displayWindow;
    *(u64*)((u8*)displayPacket + 0xC0) = *(u64*)((u8*)displayPacket + 0x30);

    if (mode->field6C == 0) {
        WaterDisplaySlot* current = &slots[mode->field44];
        WaterVifPacket* vif = (WaterVifPacket*)current->vifData;
        WaterVifPacket* vifCopy = (WaterVifPacket*)current->vifDataCopy;
        WaterDmaTagPacket* tag = (WaterDmaTagPacket*)current->dmaTag;

        s32 value;
        if (mode->height == mode->field52) {
            value = 0;
        } else {
            value = 3;
            if (mode->field64 != 0 && fieldBit == 0) {
                value = 0xC;
            }
        }
        vif->field34 = value;
        vif->field54 = value + (s32)mode->field52 * 0x10;
        vifCopy->field34 = value;
        vifCopy->field54 = value + (s32)mode->field52 * 0x10;
        tag->tag60 = 0x100000261ULL;

        if (renderMode == 0) {
            FUN_002722c8(current->chain3Addr, (s32)current->chain3Tag);
        } else {
            FUN_002722c8(current->chain1Addr, (s32)current->chain1Tag);
        }
    } else {
        WaterDisplaySlot* current = &slots[mode->field44];
        if (renderMode == 0) {
            FUN_002722c8(current->chain4Addr, (s32)current->chain4Tag);
        } else {
            FUN_002722c8(current->chain2Addr, (s32)current->chain2Tag);
        }
    }

    FUN_00317900();
    FUN_002721f8();
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_003706c8);
#endif

extern "C" void FUN_00370af0(u32 param) {
    *(s32*)(D_00488E88 + 0x74) = param;
    *(s32*)(D_00488E88 + 0x48) = 2;
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00370B10);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register allocation diff)
extern "C" s16 FUN_00370b18(void) {
    return *(s16*)(D_00488E88 + *(s32*)(D_00488E88 + 0x44) * 2 + 0x40);
}

// Logic-verified against ee-gcc2.95.3 (register allocation diff)
extern "C" u32 FUN_00370b38(void) {
    return *(u32*)(D_00488E88 + (*(u32*)(D_00488E88 + 0x44) ^ 1) * 8 + 0x20) & 0x1FF;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370b18);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370b38);
#endif

extern "C" s16 FUN_00370b60(void) {
    return *(s16*)(D_00488E88 + 0x4C);
}

extern "C" s16 FUN_00370b70(void) {
    return *(s16*)(D_00488E88 + 0x5A);
}

extern "C" s16 FUN_00370b80(void) {
    return *(s16*)(D_00488E88 + 0x5C);
}

extern "C" s16 FUN_00370b90(void) {
    return *(s16*)(D_00488E88 + 0x58);
}

extern "C" s16 FUN_00370ba0(void) {
    return *(s16*)(D_00488E88 + 0x5E);
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s32 FUN_00370bb0(void) {
    WaterDisplayMode* mode = (WaterDisplayMode*)D_00488E88;

    s32 widthRounded = mode->width + 0x3F;
    s32 blocksX = (widthRounded >= 0) ? widthRounded : mode->width + 0x7E;
    blocksX >>= 6;

    s32 blocksY;
    if ((mode->flags & 2) == 0) {
        s32 heightRounded = mode->height + 0x1F;
        s32 t = (heightRounded >= 0) ? heightRounded : mode->height + 0x3E;
        blocksY = (t << 11) >> 16;
    } else {
        s32 heightRounded = mode->height + 0x3F;
        s32 t = (heightRounded >= 0) ? heightRounded : mode->height + 0x7E;
        blocksY = t >> 6;
    }

    return (s32)mode->xOffset + (s16)(blocksX * blocksY);
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370bb0);
#endif

extern "C" void FUN_00370c38(s16 param_1, s16 param_2) {
    *(s16*)(D_00488E88 + 0x54) = param_1;
    *(s16*)(D_00488E88 + 0x56) = param_2;
    FUN_0036f598(D_00488E88);
}

__asm__("nop\nnop\n");

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00370C70);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00370C80);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00370C90);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00370CA0);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_00370db0(void) {
    CVector4 zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    zero.pad = 0.0f;

    for (u16 i = 0; i < 8; i++) {
        D_006F42D0[i] = zero;
        D_007490D0[i] = 0.0f;
    }
    for (u16 i = 0; i < 8; i++) {
        D_006F4350[i] = zero;
        D_007490F0[i] = 0.0f;
    }

    D_004CD3BC = 1;
    D_004CD5EC = 0;
    D_004CD5EE = 0;
    D_004CD5F0 = 0;
    D_004CD3BB = 1;
    D_004CD3B8 = 0;
    D_004CD3B9 = 0;
    D_006F43D0[1] = 0.0f;
    D_006F43D0[2] = 0.0f;
    D_004CD5E8 = 0.0f;
    D_006F43D0[0] = 0.0f;
    D_006F43D0[3] = 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370db0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void FUN_00370ef0(f32 value, const CVector4* pos) {
    D_006F42D0[D_004CD5EC] = *pos;
    D_007490D0[D_004CD5EC] = value;
    D_004CD5EC = D_004CD5EC + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370ef0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void FUN_00370f50(f32 value, const CVector4* pos) {
    D_006F4350[D_004CD5EE] = *pos;
    D_007490F0[D_004CD5EE] = value;
    D_004CD5EE = D_004CD5EE + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370f50);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_00370fb0(const CVectorPad* inPos, CVectorPad* outPos, f32* outWeight) {
    s32 zone = FUN_00367880(D_00488C60, inPos);

    if (D_004CD5F0 != 0) {
        outPos->x = D_006F43D0[0];
        outPos->y = D_006F43D0[1];
        outPos->z = D_006F43D0[2];
        outPos->pad = D_006F43D0[3];
        *outWeight = D_004CD5E8;
        D_004CD5F0 = 0;
        return;
    }

    f32 bestDist = 16000000.0f;
    u16 bestIndex = 8;
    if (D_004CD5EC != 0) {
        for (u16 i = 0; i < D_004CD5EC; i++) {
            s32 sampleZone = FUN_00367880(D_00488C60, &D_006F42D0[i]);
            bool matches;
            if (D_004CD3B8 == 0) {
                matches = (sampleZone == zone) || (zone == 0);
            } else {
                matches = (sampleZone == (s32)D_004CD3B8);
            }
            if (matches) {
                f32 dx = inPos->x - D_006F42D0[i].x;
                f32 dy = inPos->y - D_006F42D0[i].y;
                f32 dz = inPos->z - D_006F42D0[i].z;
                f32 dist = dx * dx + dy * dy + dz * dz;
                if (dist < bestDist) {
                    bestDist = dist;
                    bestIndex = i;
                }
            }
        }
    }

    if (bestIndex == 8) {
        if (D_004CD5EC != 0) {
            for (u16 i = 0; i < D_004CD5EC; i++) {
                f32 dx = inPos->x - D_006F42D0[i].x;
                f32 dy = inPos->y - D_006F42D0[i].y;
                f32 dz = inPos->z - D_006F42D0[i].z;
                f32 dist = dx * dx + dy * dy + dz * dz;
                if (dist < bestDist) {
                    bestDist = dist;
                    bestIndex = i;
                }
            }
        }
        if (bestIndex == 8) {
            CVector pos;
            pos.x = inPos->x;
            pos.y = inPos->y;
            pos.z = inPos->z;
            s32 nodeIdx = FUN_00268880(999999.9f, D_00487490, &pos, 1, 0, 0, 0, 0, 0);
            CPathNode* node = &D_00487490->m_pathNodes[nodeIdx];
            outPos->x = node->GetX();
            outPos->y = node->GetY();
            outPos->z = node->GetZ();
            outPos->pad = inPos->pad;
            *outWeight = 0.0f;
            return;
        }
    }

    outPos->x = D_006F42D0[bestIndex].x;
    outPos->y = D_006F42D0[bestIndex].y;
    outPos->z = D_006F42D0[bestIndex].z;
    outPos->pad = D_006F42D0[bestIndex].pad;
    *outWeight = D_007490D0[bestIndex];
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370fb0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_00371370(const CVectorPad* inPos, CVectorPad* outPos, f32* outWeight) {
    s32 zone = FUN_00367880(D_00488C60, inPos);

    if (D_004CD5F0 != 0) {
        outPos->x = D_006F43D0[0];
        outPos->y = D_006F43D0[1];
        outPos->z = D_006F43D0[2];
        outPos->pad = D_006F43D0[3];
        *outWeight = D_004CD5E8;
        D_004CD5F0 = 0;
        return;
    }

    f32 bestDist = 16000000.0f;
    u16 bestIndex = 8;
    if (D_004CD5EE != 0) {
        for (u16 i = 0; i < D_004CD5EE; i++) {
            s32 sampleZone = FUN_00367880(D_00488C60, &D_006F4350[i]);
            s32 targetZone = (D_004CD3B9 != 0) ? (s32)D_004CD3B9 : zone;
            if (sampleZone == targetZone) {
                f32 dx = inPos->x - D_006F4350[i].x;
                f32 dy = inPos->y - D_006F4350[i].y;
                f32 dz = inPos->z - D_006F4350[i].z;
                f32 dist = dx * dx + dy * dy + dz * dz;
                if (dist < bestDist) {
                    bestDist = dist;
                    bestIndex = i;
                }
            }
        }
    }

    if (bestIndex == 8) {
        if (D_004CD5EE != 0) {
            for (u16 i = 0; i < D_004CD5EE; i++) {
                f32 dx = inPos->x - D_006F4350[i].x;
                f32 dy = inPos->y - D_006F4350[i].y;
                f32 dz = inPos->z - D_006F4350[i].z;
                f32 dist = dx * dx + dy * dy + dz * dz;
                if (dist < bestDist) {
                    bestDist = dist;
                    bestIndex = i;
                }
            }
        }
        if (bestIndex == 8) {
            CVector pos;
            pos.x = inPos->x;
            pos.y = inPos->y;
            pos.z = inPos->z;
            s32 nodeIdx = FUN_00268880(999999.9f, D_00487490, &pos, 1, 0, 0, 0, 0, 0);
            CPathNode* node = &D_00487490->m_pathNodes[nodeIdx];
            outPos->x = node->GetX();
            outPos->y = node->GetY();
            outPos->z = node->GetZ();
            outPos->pad = inPos->pad;
            *outWeight = 0.0f;
            return;
        }
    }

    outPos->x = D_006F4350[bestIndex].x;
    outPos->y = D_006F4350[bestIndex].y;
    outPos->z = D_006F4350[bestIndex].z;
    outPos->pad = D_006F4350[bestIndex].pad;
    *outWeight = D_007490F0[bestIndex];
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00371370);
#endif

extern "C" void FUN_00371730(f32 param_1, f32* param_2) {
    D_006F43D0[0] = param_2[0];
    D_006F43D0[1] = param_2[1];
    D_006F43D0[2] = param_2[2];
    D_006F43D0[3] = param_2[3];
    D_004CD5E8 = param_1;
    D_004CD5F0 = 1;
}

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00371770);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (loop counter/scheduling diff)
extern "C" void FUN_00371780(s32 param_1, s32 param_2) {
    if (param_2 == 0xFFFF && param_1 != 0) {
        for (s32 i = 0; i < 8; i++) {
            __asm__("nop\n\tnop\n\tnop\n\tnop");
        }
        for (s32 i = 0; i < 8; i++) {
            __asm__("nop\n\tnop\n\tnop\n\tnop");
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00371780);
#endif

extern "C" void FUN_003717e8(void) {
    FUN_00371780(1, 0xFFFF);
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" WaterRenderMeshSet* FUN_00371808(
    WaterRenderMeshSet* result,
    void* a0, void* a1,
    void* b0, void* b1,
    void* c0, void* c1) {
    u32 count0 = ((u32)D_002AC920 - (u32)func_002AC130) >> 3;
    u32 count1 = ((u32)D_002ACD68 - (u32)func_002AC130) >> 3;
    u32 count2 = ((u32)D_002AD570 - (u32)func_002AC130) >> 3;
    result->mesh[0] = (WaterRenderMesh*)FUN_001ec3a8(FUN_002bd148(8), a0, a1, count0, 0);
    result->mesh[1] = (WaterRenderMesh*)FUN_001ec3a8(FUN_002bd148(8), b0, b1, count1, 0);
    result->mesh[2] = (WaterRenderMesh*)FUN_001ec3a8(FUN_002bd148(8), c0, c1, count2, 0);
    result->m_totalSize =
        result->mesh[0]->m_size + result->mesh[1]->m_size + result->mesh[2]->m_size;
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00371808);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_00371938(f32 value, f32 speed, f32 rate, f32* current, f32* step, s32 wrap) {
    f32 delta = value - *current;
    if (wrap == 1) {
        delta = FUN_00369178(delta);
    }
    delta *= speed;

    f32 diff = delta - *step;
    if (0.0f < diff) {
        *step = *step + rate * __builtin_fabsf(diff) * CTimer::ms_fTimeStep;
    } else {
        *step = *step - rate * __builtin_fabsf(diff) * CTimer::ms_fTimeStep;
    }

    if (delta < 0.0f) {
        if (*step < delta) {
            *step = delta;
        }
    } else {
        if (0.0f < delta && delta < *step) {
            *step = delta;
        }
    }

    f32 timeStep = CTimer::ms_fTimeStep;
    if (timeStep > 10.0f) {
        timeStep = 10.0f;
    }
    *current = *current + *step * timeStep;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00371938);
#endif

extern "C" void FUN_00371a68(f32* param_1) {
    *param_1 = FUN_00369178(*param_1);
}

__asm__(".balign 8\n");

#ifdef NON_MATCHING
// CCamera::AvoidTheGeometry (logic-verified against SLUS_215.90)
extern "C" void FUN_00371a98(f32 FOV, CCamera* cam, const CVectorPad* Source,
                             const CVectorPad* TargetPos, CVectorPad* NewSource) {
    CVectorPad vDist = *TargetPos - *Source;
    cam->m_vecClearGeometryVec = CVectorPad(0.0f, 0.0f, 0.0f);

    f32 fDist = vDist.Magnitude();
    f32 fDistOnGround = vDist.Magnitude2D();

    f32 Beta;
    if (vDist.x == 0.0f && vDist.y == 0.0f) {
        Beta = FUN_0044a648(cam->m_matrix.up.y, cam->m_matrix.up.x);
    } else {
        Beta = FUN_0044a648(vDist.y, vDist.x);
    }
    if (Beta < 0.0f) {
        Beta += 6.2831855f;
    }

    f32 Alpha = 0.0f;
    if (fDistOnGround != 0.0f || vDist.z != 0.0f) {
        Alpha = FUN_0044a648(vDist.z, fDistOnGround);
        if (Alpha < 0.0f) {
            Alpha += 6.2831855f;
        }
    }

    f32 cosBeta = FUN_0044a0e0(Beta);
    f32 cosAlpha = FUN_0044a0e0(Alpha);
    f32 frontX = cosBeta * cosAlpha;
    f32 sinBeta = FUN_0044a2d0(Beta);
    f32 cosAlpha2 = FUN_0044a0e0(Alpha);
    f32 frontY = sinBeta * cosAlpha2;
    f32 frontZ = FUN_0044a2d0(Alpha);

    CVectorPad Front(frontX, frontY, frontZ);
    *NewSource = *TargetPos - Front * fDist;
    Front.Normalise();

    CColPoint colPoint;
    CEntity* hitEntity = NULL;
    D_004CD184 = static_cast<CEntity*>(cam->m_pTargetEntity);
    if (FUN_001908c0(TargetPos, NewSource, &colPoint, &hitEntity,
                     1, 0, 0, 1, 0, 0, 1, 0, 0) != 0) {
        *NewSource = colPoint.m_vecPosition;
    }
    D_004CD184 = NULL;

    f32 targetDist = (*TargetPos - *NewSource).Magnitude();
    if (FUN_0024a430() != NULL) {
        f32 d = targetDist - 0.5f;
        f32 nearClip = FUN_0018f448(D_0051E490);
        if (d < nearClip) {
            FUN_0018f3b0(d < 0.15f ? 0.15f : d, D_0051E490);
        }
    }

    f32 tanHalfFov = FUN_0044a3c0(FOV * 0.008726647f);
    if (D_0048F3D0 == NULL) {
        FUN_00470fa8();
    }
    FUN_002af658(D_0048F3D0);
    f32 viewPlaneWidth = tanHalfFov * (D_00488EC4 * D_00487488);
    f32 near = FUN_0018f448(D_0051E490);
    f32 radius = near * viewPlaneWidth;
    CVectorPad center = *NewSource + Front * near;

    if (FUN_00197908(radius, &center, NULL, 1, 0, 0, 1, 0, 1) != 0) {
        CVectorPad camToCol = D_004E52B0.m_vecPosition - *NewSource;
        CVectorPad centerToCol = D_004E52B0.m_vecPosition - center;
        f32 frontDist = DotProduct(camToCol, Front);

        if (frontDist > 0.15f && frontDist < 0.9f) {
            f32 nearClip2 = FUN_0018f448(D_0051E490);
            if (frontDist < nearClip2) {
                FUN_0018f3b0(frontDist, D_0051E490);
            }
        } else if (frontDist < 0.15f) {
            FUN_0018f3b0(0.15f, D_0051E490);
        }

        f32 colDepth = radius - centerToCol.Magnitude();
        centerToCol.Normalise();

        CVectorPad Normal = D_004E52B0.m_vecNormal;
        Normal.Normalise();
        if (DotProduct(Normal, centerToCol * -1.0f) < 0.0f) {
            Normal *= -1.0f;
        }
        f32 distToMove = DotProduct(centerToCol * -colDepth, Normal);
        cam->m_vecClearGeometryVec = Normal * distToMove;

        CEntity* target = static_cast<CEntity*>(cam->m_pTargetEntity);
        if (target != NULL && target->IsPed() && FUN_0018f448(D_0051E490) < 0.3f) {
            f32 dir = DotProduct(Normal, target->m_matrix.up);
            if (dir < 0.0f) {
                if (cam->m_fAvoidTheGeometryProbsTimer < 0.0f) {
                    cam->m_fAvoidTheGeometryProbsTimer = 0.0f;
                }
                cam->m_fAvoidTheGeometryProbsTimer += CTimer::ms_fTimeStep;
            } else if (dir > 0.5f) {
                if (cam->m_fAvoidTheGeometryProbsTimer > 0.0f) {
                    cam->m_fAvoidTheGeometryProbsTimer = 0.0f;
                }
                cam->m_fAvoidTheGeometryProbsTimer -= CTimer::ms_fTimeStep;
            }
        }
    }

    f32 damp = FUN_0044aa28(D_00488EC0, CTimer::ms_fTimeStep);
    cam->m_fAvoidTheGeometryProbsTimer *= damp;
    FUN_00371938(1.0f, 0.2f, 0.05f, &D_00488EB8, &D_00488EBC, 0);
    cam->m_vecClearGeometryVec = cam->m_vecClearGeometryVec * D_00488EB8;
    cam->m_bMoveCamToAvoidGeom = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00371a98);
#endif

extern "C" bool FUN_00372440(u32 param) {
    return param == 0xAD;
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00372450);
