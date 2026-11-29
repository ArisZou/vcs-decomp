#include "CBuilding.h"
#include "CPool.h"
#include <math.h>

inline void* operator new(u32, void* p) { return p; }

extern "C" {
    extern void* D_00490DD8;
    extern CPool* D_00487A9C;
    extern CPool* D_00487AA0;
    extern u8 D_006F26F0[];
    extern u8 D_006F2750[];
    extern const char D_004B7E10[];

    extern s32 D_004CD10C;
    extern void** D_00486518;
    extern f32 D_004CD434;
    extern f32 D_006F4500;
    extern f32 D_006F4504;
    extern f32 D_006F4508;
    extern u8* D_00486838;
    extern s32 D_004CD148;
    extern f32 D_004CD13C;
    extern u32 D_004CD104;

    void FUN_003c26a0(void* self, s32 inChrg);
    void FUN_0047aff8(CPool* pool, void* ptr);
    s32 FUN_00477828(CPool* pool, void* ptr);
    s32 FUN_0047b040(CPool* pool, void* ptr);
    void FUN_0018fa50(void* self, s32 a1);
    void FUN_0018f8f8(void* self);
    void FUN_00324950(void* dst, const char* name, void* obj, s32 size);
    void* FUN_00476898();
    void FUN_0027dd10(f32 a0, f32 a1, s32 a2, f32 a3, s32 id, s32 r, s32 g, s32 b, s32 a, CVectorPad* pos, s32 a10, s32 a11);
    void FUN_0027dd80(f32 size, f32 dist, s32 a2, f32 a3, s32 id, u8 r, u8 g, u8 b, u8 a, CVectorPad* pos, u32 a10, u8 a11);
    void FUN_0040e1d0(f32 range, f32 r, f32 g, f32 b, s32 fogType, CVectorPad* pos, CVectorPad* dir, s32 a7, s32 a8);
    void FUN_003899b0(f32 x1, f32 y1, f32 x2, f32 y2, f32 dist, f32 intensity, f32 scale, s32 a7, s32 id, s32 type, u32 tex, CVectorPad* pos, s32 alpha, s32 r, s32 g, s32 b);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (bitfield mask/or optimization diff only)
CBuilding::CBuilding() {
    m_vtable = &D_00490DD8;
    m_nFlags1_3 = 1;
    m_bFlag9 = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/building", FUN_0032e578);
#endif

extern "C" void FUN_0032e5d8(CBuilding* self, s32 inChrg) {
    self->m_vtable = &D_00490DD8;
    FUN_003c26a0(self, 0);
    if (inChrg & 1) {
        FUN_0032e638(self);
    }
}

asm(".align 3");
INCLUDE_ASM("asm/nonmatchings/building", func_0032E630);

extern "C" void FUN_0032e638(void* ptr) {
    FUN_0047aff8(D_00487A9C, ptr);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (bitfield mask/or and halfword store order diff only)
void CBuilding::ReplaceWithNewModel(s32 modelIndex) {
    m_nModelIndex = modelIndex;
    m_n58 = modelIndex;
    m_bFlag9 = 1;
    FUN_0018fa50(this, 2);
    FUN_0018f8f8(this);
}
#else
INCLUDE_ASM("asm/nonmatchings/building", FUN_0032e660);
#endif

extern "C" bool FUN_0032e6b8(CBuilding* pBuilding) {
    if (!pBuilding) {
        return false;
    }
    typedef bool (*GetIsATreadableFn)(CBuilding*);
    GetIsATreadableFn fn = *(GetIsATreadableFn*)((u8*)pBuilding->m_vtable + 0x60);
    if (fn(pBuilding)) {
        s32 idx = FUN_0047b040(D_00487AA0, pBuilding);
        return idx >= 0 && idx <= D_00487AA0->m_nSize;
    } else {
        s32 idx = FUN_00477828(D_00487A9C, pBuilding);
        return idx >= 0 && idx <= D_00487A9C->m_nSize;
    }
}

struct C2dEffect {
    CVector pos;        // 0x00..0x0B
    u32 pad0C;          // 0x0C
    u8 r;               // 0x10
    u8 g;               // 0x11
    u8 b;               // 0x12
    u8 a;               // 0x13
    u8 type;            // 0x14
    u8 pad15[3];        // 0x15..0x17
    f32 dist;           // 0x18
    f32 range;          // 0x1C
    f32 size;           // 0x20
    f32 shadowSize;     // 0x24
    u8 lightType;       // 0x28
    u8 flareType;       // 0x29
    u8 roadReflection;  // 0x2A
    u8 shadowIntensity; // 0x2B
    u8 flags;           // 0x2C
    u8 pad2D[3];        // 0x2D..0x2F
    u32 corona;         // 0x30
    u32 shadow;         // 0x34
    u32 pad38[2];       // 0x38..0x3F
};

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" void FUN_0032e750(CEntity* self) {
    u64 flags = *(u64*)((u8*)self + 0x48);
    if ((flags & 0x2080000ULL) != 0x80000ULL || self->m_matrix.at.z < 0.96f) {
        return;
    }

    u8* modelInfo = NULL;
    if (self->m_nModelIndex < D_004CD10C) {
        modelInfo = (u8*)D_00486518[self->m_nModelIndex];
    }

    s32 nEffects = *(u8*)(modelInfo + 0x11);
    for (s32 i = 0; i < nEffects; i++) {
        s16 firstEffect = *(s16*)(modelInfo + 0x18);
        C2dEffect* effect = NULL;
        if (firstEffect >= 0) {
            effect = (C2dEffect*)((u8*)FUN_00476898() + (firstEffect + i) * 0x40);
        }

        if (effect->type != 0) {
            if (effect->type == 4 && D_004CD434 >= 0.0f) {
                CVectorPad worldPos;
                worldPos.x = self->m_matrix.right.x * effect->pos.x + self->m_matrix.up.x * effect->pos.y + self->m_matrix.at.x * effect->pos.z + self->m_matrix.pos.x;
                worldPos.y = self->m_matrix.right.y * effect->pos.x + self->m_matrix.up.y * effect->pos.y + self->m_matrix.at.y * effect->pos.z + self->m_matrix.pos.y;
                worldPos.z = self->m_matrix.right.z * effect->pos.x + self->m_matrix.up.z * effect->pos.y + self->m_matrix.at.z * effect->pos.z + self->m_matrix.pos.z;

                CVectorPad dir;
                dir.x = worldPos.x - self->m_matrix.pos.x;
                dir.y = worldPos.y - self->m_matrix.pos.y;
                dir.z = worldPos.z - self->m_matrix.pos.z;
                f32 lenSq = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
                if (lenSq <= 0.0f) {
                    dir.x = 1.0f;
                } else {
                    f32 invLen = 1.0f / sqrtf(lenSq);
                    dir.z *= invLen;
                    dir.x *= invLen;
                    dir.y *= invLen;
                }

                CVectorPad camDir;
                camDir.x = D_006F4500 - worldPos.x;
                camDir.y = D_006F4504 - worldPos.y;
                camDir.z = D_006F4508 - worldPos.z;
                f32 camDist = sqrtf(camDir.x * camDir.x + camDir.y * camDir.y + camDir.z * camDir.z);
                f32 invCam = 2.0f / camDist;
                camDir.x *= invCam;
                camDir.y *= invCam;
                camDir.z *= invCam;

                dir.x += camDir.x;
                dir.y += camDir.y;
                dir.z += camDir.z;
                lenSq = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
                if (lenSq <= 0.0f) {
                    dir.x = 1.0f;
                } else {
                    f32 invLen = 1.0f / sqrtf(lenSq);
                    dir.z *= invLen;
                    dir.x *= invLen;
                    dir.y *= invLen;
                }

                f32* sunDir = (f32*)(D_00486838 + *(s32*)(D_00486838 + 0x3368) * 0x10);
                f32 dot = -(dir.x * sunDir[0] + dir.y * sunDir[1] + dir.z * sunDir[2]);
                if (dot > 0.0f) {
                    worldPos.x += camDir.x;
                    f32 intensity = sqrtf(dot) * D_004CD434;
                    worldPos.y += camDir.y;
                    worldPos.z += camDir.z;
                    FUN_0027dd10(
                        D_004CD434 * sqrtf(camDist) * 0.5f,
                        120.0f, 0, 1.5f,
                        (s32)self + i + 0x21,
                        (s32)(intensity * (f32)(*(s32*)(D_00486838 + 0x32E0) + 0x1FE) * (1.0f / 3.0f)) & 0xFF,
                        (s32)(intensity * (f32)(*(s32*)(D_00486838 + 0x32E4) + 0x1FE) * (1.0f / 3.0f)) & 0xFF,
                        (s32)(intensity * (f32)(*(s32*)(D_00486838 + 0x32E8) + 0x1FE) * (1.0f / 3.0f)) & 0xFF,
                        0xFF, &worldPos, 0, 0
                    );
                }
            }
            continue;
        }

        CVectorPad worldPos;
        worldPos.x = self->m_matrix.right.x * effect->pos.x + self->m_matrix.up.x * effect->pos.y + self->m_matrix.at.x * effect->pos.z + self->m_matrix.pos.x;
        worldPos.y = self->m_matrix.right.y * effect->pos.x + self->m_matrix.up.y * effect->pos.y + self->m_matrix.at.y * effect->pos.z + self->m_matrix.pos.y;
        worldPos.z = self->m_matrix.right.z * effect->pos.x + self->m_matrix.up.z * effect->pos.y + self->m_matrix.at.z * effect->pos.z + self->m_matrix.pos.z;

        bool lightOn = false;
        bool lightFlickering = false;
        switch (effect->lightType) {
        case 0:
            lightOn = true;
            break;
        case 1:
            if (D_004CD148 > 18 || D_004CD148 < 7) {
                lightOn = true;
            }
            break;
        case 2:
            if ((self->m_nRandomSeed ^ D_004CD104) & 0x60) {
                lightOn = true;
            } else {
                lightFlickering = true;
            }
            if ((self->m_nRandomSeed ^ (D_004CD104 >> 11)) & 3) {
                lightOn = true;
            }
            break;
        case 3:
            if (D_004CD148 > 18 || D_004CD148 < 7 || D_004CD13C > 0.5f) {
                if ((self->m_nRandomSeed ^ D_004CD104) & 0x60) {
                    lightOn = true;
                } else {
                    lightFlickering = true;
                }
                if ((self->m_nRandomSeed ^ (D_004CD104 >> 11)) & 3) {
                    lightOn = true;
                }
            }
            break;
        case 4:
            lightOn = ((D_004CD104 + i * 0x80) & 0x200) != 0;
            break;
        case 5:
            if (D_004CD148 > 18 || D_004CD148 < 7) {
                lightOn = ((D_004CD104 + i * 0x80) & 0x200) != 0;
            }
            break;
        case 6:
            lightOn = ((D_004CD104 + i * 0x100) & 0x400) != 0;
            break;
        case 7:
            if (D_004CD148 > 18 || D_004CD148 < 7) {
                lightOn = ((D_004CD104 + i * 0x100) & 0x400) != 0;
            }
            break;
        case 8:
            lightOn = ((D_004CD104 + i * 0x200) & 0x800) != 0;
            break;
        case 9:
            if (D_004CD148 > 18 || D_004CD148 < 7) {
                lightOn = ((D_004CD104 + i * 0x200) & 0x800) != 0;
            }
            break;
        case 10: {
            u32 seed = self->m_nRandomSeed;
            if (seed > 16) {
                lightOn = true;
            } else {
                if ((D_004CD104 ^ (seed << 3)) & 0x60) {
                    lightOn = true;
                } else {
                    lightFlickering = true;
                }
                if (((D_004CD104 >> 11) ^ seed) & 3) {
                    lightOn = true;
                }
            }
            break;
        }
        case 11:
            if (D_004CD148 > 18 || D_004CD148 < 7) {
                u32 seed = self->m_nRandomSeed;
                if (seed > 16) {
                    lightOn = true;
                } else {
                    if ((D_004CD104 ^ (seed << 3)) & 0x60) {
                        lightOn = true;
                    } else {
                        lightFlickering = true;
                    }
                    if (((D_004CD104 >> 11) ^ seed) & 3) {
                        lightOn = true;
                    }
                }
            }
            break;
        }

        if (effect->flags & 8) {
            self->m_bFlag38 = !lightOn;
            return;
        }

        CVectorPad p1 = worldPos;
        CVectorPad p2 = worldPos;
        if (lightOn) {
            FUN_0027dd80(effect->size, effect->dist, 0, 1.5f, (s32)self + i, effect->r, effect->g, effect->b, 0xFF, &worldPos, effect->corona, effect->roadReflection);
        } else if (lightFlickering) {
            FUN_0027dd80(effect->size, effect->dist, 0, 1.5f, (s32)self + i, 0, 0, 0, 0xFF, &worldPos, effect->corona, effect->roadReflection);
        }

        bool processedFog = false;
        if (effect->range != 0.0f && lightOn) {
            if (effect->r == 0 && effect->g == 0 && effect->b == 0) {
                CVectorPad zeroDir;
                zeroDir.x = 0.0f;
                zeroDir.y = 0.0f;
                zeroDir.z = 0.0f;
                p1 = worldPos;
                FUN_0040e1d0(effect->range, 0.0f, 0.0f, 0.0f, 0, &p1, &zeroDir, 0, 1);
            } else {
                CVectorPad zeroDir;
                zeroDir.x = 0.0f;
                zeroDir.y = 0.0f;
                zeroDir.z = 0.0f;
                p1 = worldPos;
                f32 brightness = *(f32*)(D_00486838 + 0x3300);
                FUN_0040e1d0(
                    effect->range,
                    (f32)effect->r * brightness * (1.0f / 256.0f),
                    (f32)effect->g * brightness * (1.0f / 256.0f),
                    (f32)effect->b * brightness * (1.0f / 256.0f),
                    0, &p1, &zeroDir, (effect->flags & 6) >> 1, 1
                );
                processedFog = true;
            }
        }

        if (!processedFog) {
            if (effect->flags & 4) {
                CVectorPad zeroDir;
                zeroDir.x = 0.0f;
                zeroDir.y = 0.0f;
                zeroDir.z = 0.0f;
                p1 = worldPos;
                FUN_0040e1d0(
                    0.0f,
                    (f32)effect->r * (1.0f / 256.0f),
                    (f32)effect->g * (1.0f / 256.0f),
                    (f32)effect->b * (1.0f / 256.0f),
                    3, &p1, &zeroDir, 2, 1
                );
            } else if ((effect->flags & 2) && lightOn && effect->range == 0.0f) {
                CVectorPad zeroDir;
                zeroDir.x = 0.0f;
                zeroDir.y = 0.0f;
                zeroDir.z = 0.0f;
                p1 = worldPos;
                FUN_0040e1d0(
                    0.0f,
                    (f32)effect->r * (1.0f / 256.0f),
                    (f32)effect->g * (1.0f / 256.0f),
                    (f32)effect->b * (1.0f / 256.0f),
                    4, &p1, &zeroDir, 1, 1
                );
            }
        }

        if (effect->shadowSize != 0.0f) {
            if (lightOn) {
                f32 scale = (f32)effect->shadowIntensity * 6.3f;
                f32 r = (f32)effect->r * scale * (1.0f / 256.0f);
                f32 g = (f32)effect->g * scale * (1.0f / 256.0f);
                f32 b = (f32)effect->b * scale * (1.0f / 256.0f);
                if (r >= 255.0f) r = 255.0f;
                if (g >= 255.0f) g = 255.0f;
                if (b >= 255.0f) b = 255.0f;
                FUN_003899b0(
                    effect->shadowSize, 0.0f, 0.0f, -effect->shadowSize,
                    15.0f, 1.0f, 40.0f, 0,
                    (s32)self + i, 2, effect->shadow, &worldPos,
                    0x80, (s32)r & 0xFF, (s32)g & 0xFF, (s32)b & 0xFF
                );
            } else if (lightFlickering) {
                FUN_003899b0(
                    effect->shadowSize, 0.0f, 0.0f, -effect->shadowSize,
                    15.0f, 1.0f, 40.0f, 0,
                    (s32)self + i, 2, effect->shadow, &worldPos,
                    0, 0, 0, 0
                );
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/building", FUN_0032e750);
#endif

extern "C" void FUN_0032f4b0(s32 a0, u32 a1) {
    if (a1 == 0xFFFF && a0 != 0) {
        new (D_006F26F0) CBuilding();
        FUN_00324950(D_006F2750, D_004B7E10, D_006F26F0, 0x60);
    }
}

extern "C" void FUN_0032f508() {
    FUN_0032f4b0(1, 0xFFFF);
}
