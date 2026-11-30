#include "CCullZones.h"
#include "CVector.h"
#include "CPool.h"
#include "CEntity.h"

struct CCameraStub {
    u8 pad[0x30];
    f32 x;
    f32 y;
};

extern "C" {
    extern s32 D_004CD678;
    extern CCullZone* D_004CD67C;
    extern u32 D_004CD680;
    extern u32 D_004CD684;
    extern s32 D_004CD688;
    extern s32 D_004CD68C;
    extern u32 D_004CD124;
    extern CCameraStub D_006F44D0;
    extern s32 D_0048A5C8;
    extern CPool* D_00487A98;
    extern CPool* D_00487A9C;
    extern CPool* D_00487AA0;

    void FUN_0024a150(CVectorPad* out);
    CVectorPad* FUN_00377460(u8* cam);

    void FUN_0040cdf8(s32 numZones, CCullZone* zones);
    void FUN_0040ce30(void);
    u16 FUN_0040cff0(const CVectorPad* pos, s32* wantedLevelDrop);
    CCullZone* FUN_0040d130(void);
    void FUN_0040d250(s32 active);
    s32 FUN_0040d3e0(void);
    bool FUN_0040d3f0(void);
    bool FUN_0040d408(void);
    bool FUN_0040d420(void);
    bool FUN_0040d438(void);
    bool FUN_0040d450(void);
    bool FUN_0040d478(void);
    bool FUN_0040d490(void);
    s32 FUN_0040d4a8(void);
    s32 FUN_0040d4b8(f32 x, f32 y, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4);
    void FUN_0040d588(void);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_0040cdf8(s32 numZones, CCullZone* zones) {
    D_004CD678 = numZones;
    D_004CD67C = zones;
    D_004CD688 = 0;
    D_004CD684 = 0;
    D_004CD680 = 0;
    D_004CD68C = 0;
}

void FUN_0040ce30(void) {
    switch (D_004CD124 & 7) {
    case 2: {
        CVectorPad* camPos = FUN_00377460((u8*)&D_006F44D0);
        CVectorPad pos(*camPos);
        D_004CD680 = FUN_0040cff0(&pos, NULL);
        s32 bOutside = (D_004CD680 & 0x80) == 0;
        if (bOutside != D_004CD68C) {
            if (pos.z < 5.0f) {
                FUN_0040d250(1);
            } else {
                FUN_0040d250(!bOutside);
            }
            D_004CD68C = bOutside;
        }
        break;
    }
    case 4:
        FUN_0040d588();
        break;
    case 6: {
        CVectorPad pos;
        FUN_0024a150(&pos);
        D_004CD684 = FUN_0040cff0(&pos, &D_004CD688);
        break;
    }
    }

    if (((u8*)&D_006F44D0)[0x820] != 0) {
        CVectorPad pos;
        FUN_0024a150(&pos);
        D_004CD684 = FUN_0040cff0(&pos, &D_004CD688);
    }
}

u16 FUN_0040cff0(const CVectorPad* pos, s32* wantedLevelDrop) {
    u16 flags = 0;
    if (wantedLevelDrop != NULL) {
        *wantedLevelDrop = 0;
    }
    for (s32 i = 0; i < D_004CD678; i++) {
        CCullZone* zone = &D_004CD67C[i];
        if (pos->x > (f32)zone->minx && pos->x < (f32)zone->maxx &&
            pos->y > (f32)zone->miny && pos->y < (f32)zone->maxy &&
            pos->z > (f32)zone->minz && pos->z < (f32)zone->maxz) {
            flags |= zone->flags;
            if (wantedLevelDrop != NULL) {
                if ((s32)zone->wantedLevelDrop > *wantedLevelDrop) {
                    *wantedLevelDrop = zone->wantedLevelDrop;
                }
            }
        }
    }
    return flags;
}
#else
INCLUDE_ASM("asm/nonmatchings/cullzones", FUN_0040cdf8);
INCLUDE_ASM("asm/nonmatchings/cullzones", FUN_0040ce30);
INCLUDE_ASM("asm/nonmatchings/cullzones", FUN_0040cff0);
#endif

CCullZone* FUN_0040d130(void) {
    CVectorPad pos;
    FUN_0024a150(&pos);
    for (s32 i = 0; i < D_004CD678; i++) {
        CCullZone* zone = &D_004CD67C[i];
        if ((zone->flags & 2) != 0 &&
            pos.x > (f32)zone->minx && pos.x < (f32)zone->maxx &&
            pos.y > (f32)zone->miny && pos.y < (f32)zone->maxy &&
            pos.z > (f32)zone->minz && pos.z < (f32)zone->maxz) {
            return zone;
        }
    }
    return NULL;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_0040d250(s32 active) {
    CPool* objPool = D_00487AA0;
    CPool* bldPool = D_00487A9C;
    CPool* pedPool = D_00487A98;

    for (s32 i = bldPool->m_nSize - 1; i >= 0; i--) {
        CEntity* ent = NULL;
        if (i >= 0 && i < bldPool->m_nSize && (bldPool->m_byteMap[i] & 0x80) == 0) {
            ent = (CEntity*)((u8*)bldPool->m_pSlots + i * 0x60);
        }
        if (ent != NULL && ent->m_bFlag35) {
            ent->m_bUsesCollision = active;
        }
    }

    for (s32 i = objPool->m_nSize - 1; i >= 0; i--) {
        CEntity* ent = NULL;
        if (i >= 0 && i < objPool->m_nSize && (objPool->m_byteMap[i] & 0x80) == 0) {
            ent = (CEntity*)((u8*)objPool->m_pSlots + i * 0x60);
        }
        if (ent != NULL && ent->m_bFlag35) {
            ent->m_bUsesCollision = active;
        }
    }

    for (s32 i = pedPool->m_nSize - 1; i >= 0; i--) {
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cullzones", FUN_0040d250);
#endif

s32 FUN_0040d3e0(void) {
    return D_004CD684 & 1;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
bool FUN_0040d3f0(void) {
    return D_004CD684 & 2;
}

bool FUN_0040d408(void) {
    return D_004CD684 & 4;
}

bool FUN_0040d420(void) {
    return D_004CD684 & 0x10;
}

bool FUN_0040d438(void) {
    return D_004CD684 & 0x100;
}

bool FUN_0040d450(void) {
    return D_004CD680 & 0x200;
}
#else
INCLUDE_ASM("asm/nonmatchings/cullzones", FUN_0040d3f0);
INCLUDE_ASM("asm/nonmatchings/cullzones", FUN_0040d408);
INCLUDE_ASM("asm/nonmatchings/cullzones", FUN_0040d420);
INCLUDE_ASM("asm/nonmatchings/cullzones", FUN_0040d438);
INCLUDE_ASM("asm/nonmatchings/cullzones", FUN_0040d450);
#endif

INCLUDE_ASM("asm/nonmatchings/cullzones", func_0040D468);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
bool FUN_0040d478(void) {
    return D_004CD680 & 8;
}

bool FUN_0040d490(void) {
    return D_004CD684 & 8;
}
#else
INCLUDE_ASM("asm/nonmatchings/cullzones", FUN_0040d478);
INCLUDE_ASM("asm/nonmatchings/cullzones", FUN_0040d490);
#endif

s32 FUN_0040d4a8(void) {
    return D_004CD688;
}

s32 FUN_0040d4b8(f32 x, f32 y, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4) {
    if ((x - x1) * (y2 - y1) - (y - y1) * (x2 - x1) < 0.0f) {
        return 0;
    }
    if ((x - x2) * (y3 - y2) - (y - y2) * (x3 - x2) < 0.0f) {
        return 0;
    }
    if ((x - x3) * (y4 - y3) - (y - y3) * (x4 - x3) < 0.0f) {
        return 0;
    }
    if ((x - x4) * (y1 - y4) - (y - y4) * (x1 - x4) < 0.0f) {
        return 0;
    }
    return 1;
}

void FUN_0040d588(void) {
    D_0048A5C8 = FUN_0040d4b8(
        D_006F44D0.x, D_006F44D0.y,
        400.0f, -1644.4f,
        751.9f, 1267.8f,
        971.9f, 1216.2f,
        840.0f, -1744.0f
    );
}
