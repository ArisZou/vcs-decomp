#include "common.h"
#include "CVector.h"
#include "CPool.h"
#include <math.h>

#define NUM_WATERCANNONS 3
#define NUM_SEGMENTPOINTS 16
#define WATERCANNON_GRAVITY 0.009f
#define WATERCANNON_LIFETIME 150

struct CWaterCannon {
    u32 m_nId;                          // 0x000
    s16 m_nCur;                         // 0x004
    s16 m_pad06;                        // 0x006
    u32 m_nTimeCreated;                 // 0x008
    u32 m_pad0C;                        // 0x00C
    CVectorPad m_avecPos[16];           // 0x010
    CVectorPad m_avecVelocity[16];      // 0x110
    s32 m_abUsed[16];                   // 0x210
}; // 0x250 bytes

struct RwIm3DVertexStub {
    f32 x, y, z;
    f32 u, v;
    u8 r, g, b, a;
}; // 0x18 bytes

extern "C" {
    extern u32 D_004CD104;
    extern f32 D_004CD110;
    extern u32 D_004CD124;
    extern u32 D_004FE690;
    extern f32 D_00486120;
    extern f32 D_006F44E0;
    extern f32 D_006F44E4;
    extern f32 D_006F44E8;
    extern CPool* D_00487A94;
    extern u8 D_0051D7D0[];
    extern CWaterCannon D_004E3A60[NUM_WATERCANNONS];
    extern u16 D_004E4150[12];
    extern RwIm3DVertexStub D_004E4170[4];

    s32 FUN_002beab8(void* fireMgr, const CVectorPad* pos, f32 range);
    void FUN_00175198(s32 state, u32 val);
    s32 FUN_002fbfa8(void* verts, s32 numVerts, u32 ltm, s32 flags);
    void FUN_002fc2e8(s32 primType, void* indices, s32 numIndices);
    void FUN_002fc1f0(void);
    void* FUN_0024a430(void);
    s32 FUN_001fbbf0(void* ped, f32* dir);
    void FUN_00347d20(f32 x, f32 y, f32 z, void* phys);
    void FUN_003562c0(void* phys, void* vel);
    void FUN_002022f0(void* ped, s32 a, s32 b, s32 c);
    void FUN_001e9040(f32 size, s32 type, void* pos, void* dir, s32 e, s32 f, s32 g, s32 h, s32 i);
    f32 FUN_004080b8(void);

    void FUN_001869e8(CWaterCannon* self);
    void FUN_00186aa8(CWaterCannon* self, s16 index);
    void FUN_00186cb8(CWaterCannon* self, const CVectorPad* pos, const CVectorPad* dir);
    void FUN_00186d30(CWaterCannon* self);
    void FUN_00187250(CWaterCannon* self);
    void FUN_00187770(void);
    void FUN_001877d0(u32 id, const CVectorPad* pos, const CVectorPad* dir);
    void FUN_001878f0(void);
    void FUN_00187960(void);
}

#ifdef NON_MATCHING
// 0x001869e8: CWaterCannon::Init()
extern "C" void FUN_001869e8(CWaterCannon* self) {
    self->m_nId = 0;
    self->m_nCur = 0;
    self->m_nTimeCreated = D_004CD104;
    for (s32 i = NUM_SEGMENTPOINTS - 1; i >= 0; i--) {
        self->m_abUsed[i] = 0;
    }

    D_004E4170[0].u = 0.0f;
    D_004E4170[0].v = 0.0f;
    D_004E4170[1].u = 1.0f;
    D_004E4170[1].v = 0.0f;
    D_004E4170[2].u = 0.0f;
    D_004E4170[2].v = 0.0f;
    D_004E4170[3].u = 1.0f;
    D_004E4170[3].v = 0.0f;

    D_004E4150[0] = 0;
    D_004E4150[1] = 1;
    D_004E4150[2] = 2;
    D_004E4150[3] = 1;
    D_004E4150[4] = 3;
    D_004E4150[5] = 2;
    D_004E4150[6] = 0;
    D_004E4150[7] = 2;
    D_004E4150[8] = 1;
    D_004E4150[9] = 1;
    D_004E4150[10] = 2;
    D_004E4150[11] = 3;
}

// 0x00186aa8: CWaterCannon::Update_OncePerFrame(short)
extern "C" void FUN_00186aa8(CWaterCannon* self, s16 index) {
    if (D_004CD104 > self->m_nTimeCreated + WATERCANNON_LIFETIME) {
        self->m_nCur = (self->m_nCur + 1) % NUM_SEGMENTPOINTS;
        self->m_abUsed[self->m_nCur] = 0;
    }

    for (s16 i = 0; i < NUM_SEGMENTPOINTS; i++) {
        if (self->m_abUsed[i]) {
            self->m_avecVelocity[i].z += -WATERCANNON_GRAVITY * D_004CD110;
            self->m_avecPos[i].x += self->m_avecVelocity[i].x * D_004CD110;
            self->m_avecPos[i].y += self->m_avecVelocity[i].y * D_004CD110;
            self->m_avecPos[i].z += self->m_avecVelocity[i].z * D_004CD110;
        }
    }

    for (s16 i = 0; i < NUM_SEGMENTPOINTS; i++) {
        if (self->m_abUsed[i]) {
            CVectorPad pos = self->m_avecPos[i];
            if (FUN_002beab8(D_0051D7D0, &pos, 4.0f)) {
                break;
            }
        }
    }

    if (((index + D_004CD124) & 3) == 0) {
        FUN_00187250(self);
    }

    s16 i = 0;
    while (1) {
        if (self->m_abUsed[i]) {
            break;
        }
        if (++i >= NUM_SEGMENTPOINTS) {
            self->m_nId = 0;
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/watercannon", FUN_001869e8);
INCLUDE_ASM("asm/nonmatchings/watercannon", FUN_00186aa8);
#endif

// 0x00186cb8: CWaterCannon::Update_NewInput(CVector*, CVector*)
extern "C" void FUN_00186cb8(CWaterCannon* self, const CVectorPad* pos, const CVectorPad* dir) {
    CVectorPad* p = (CVectorPad*)(self->m_nCur * sizeof(CVectorPad));
    p = (CVectorPad*)((u32)p + (u32)self);
    p = (CVectorPad*)((u32)p + 0x10);
    __asm__("" : "+r"(p));
    p->x = pos->x;
    p->y = pos->y;
    p->z = pos->z;
    p->pad = pos->pad;
    CVectorPad* v = (CVectorPad*)(self->m_nCur * sizeof(CVectorPad));
    v = (CVectorPad*)((u32)v + (u32)self);
    v = (CVectorPad*)((u32)v + 0x110);
    __asm__("" : "+r"(v));
    v->x = dir->x;
    v->y = dir->y;
    v->z = dir->z;
    v->pad = dir->pad;
    self->m_abUsed[self->m_nCur] = 1;
}

#ifdef NON_MATCHING
// 0x00186d30: CWaterCannon::Render()
extern "C" void FUN_00186d30(CWaterCannon* self) {
    FUN_00175198(6, 0);
    FUN_00175198(10, 1);
    FUN_00175198(11, 1);
    FUN_00175198(1, D_004FE690);

    D_00486120 += D_004CD110 * 0.02f * 6.0f;
    while (D_00486120 >= 1.0f) {
        D_00486120 -= 1.0f;
    }

    f32 v = -D_00486120;
    D_004E4170[0].u = 0.0f;
    D_004E4170[0].v = v;
    D_004E4170[1].u = 1.0f;
    D_004E4170[1].v = v;
    D_004E4170[2].u = 0.0f;
    D_004E4170[2].v = v + 1.0f;
    D_004E4170[3].u = 1.0f;
    D_004E4170[3].v = v + 1.0f;

    s16 pointA = self->m_nCur % NUM_SEGMENTPOINTS;
    s16 pointB = pointA - 1;
    if (pointB < 0) {
        pointB += NUM_SEGMENTPOINTS;
    }

    s16 prevA = pointA;
    bool hasOffset = false;
    f32 offX, offY, offZ;

    for (s16 i = 0; i < NUM_SEGMENTPOINTS - 1; i++) {
        if (self->m_abUsed[pointA] && self->m_abUsed[pointB]) {
            bool fadeStart = (i == 0 || !self->m_abUsed[prevA]);
            if (!hasOffset) {
                hasOffset = true;
                f32 dx = self->m_avecPos[pointB].x - self->m_avecPos[pointA].x;
                f32 dy = self->m_avecPos[pointB].y - self->m_avecPos[pointA].y;
                f32 dz = self->m_avecPos[pointB].z - self->m_avecPos[pointA].z;
                f32 cx = dy * D_006F44E8 - dz * D_006F44E4;
                f32 cy = dz * D_006F44E0 - dx * D_006F44E8;
                f32 cz = dx * D_006F44E4 - dy * D_006F44E0;
                f32 scale = 0.05f / sqrtf(cx * cx + cy * cy + cz * cz);
                offX = cx * scale;
                offY = cy * scale;
                offZ = cz * scale;
            }

            f32 scaleA = (f32)i + 1.0f;
            f32 scaleB = (f32)(i + 1) + 1.0f;
            u8 alpha = (u8)(s32)((1.0f - (f32)i * (f32)i * (1.0f / 256.0f)) * 255.0f);
            u8 alphaA = fadeStart ? 0 : alpha;

            D_004E4170[0].r = 0xFF;
            D_004E4170[0].g = 0xFF;
            D_004E4170[0].b = 0xFF;
            D_004E4170[0].a = alphaA;
            D_004E4170[0].x = self->m_avecPos[pointA].x - scaleA * offX;
            D_004E4170[0].y = self->m_avecPos[pointA].y - scaleA * offY;
            D_004E4170[0].z = self->m_avecPos[pointA].z - scaleA * offZ;

            D_004E4170[1].r = 0xFF;
            D_004E4170[1].g = 0xFF;
            D_004E4170[1].b = 0xFF;
            D_004E4170[1].a = alphaA;
            D_004E4170[1].x = self->m_avecPos[pointA].x + scaleA * offX;
            D_004E4170[1].y = self->m_avecPos[pointA].y + scaleA * offY;
            D_004E4170[1].z = self->m_avecPos[pointA].z + scaleA * offZ;

            D_004E4170[2].r = 0xFF;
            D_004E4170[2].g = 0xFF;
            D_004E4170[2].b = 0xFF;
            D_004E4170[2].a = alpha;
            D_004E4170[2].x = self->m_avecPos[pointB].x - scaleB * offX;
            D_004E4170[2].y = self->m_avecPos[pointB].y - scaleB * offY;
            D_004E4170[2].z = self->m_avecPos[pointB].z - scaleB * offZ;

            D_004E4170[3].r = 0xFF;
            D_004E4170[3].g = 0xFF;
            D_004E4170[3].b = 0xFF;
            D_004E4170[3].a = alpha;
            D_004E4170[3].x = self->m_avecPos[pointB].x + scaleB * offX;
            D_004E4170[3].y = self->m_avecPos[pointB].y + scaleB * offY;
            D_004E4170[3].z = self->m_avecPos[pointB].z + scaleB * offZ;

            if (FUN_002fbfa8(D_004E4170, 4, 0, 1)) {
                FUN_002fc2e8(3, D_004E4150, 12);
                FUN_002fc1f0();
            }
        }

        prevA = pointA;
        pointA = pointB;
        pointB--;
        if (pointB < 0) {
            pointB += NUM_SEGMENTPOINTS;
        }
    }

    FUN_00175198(6, 1);
    FUN_00175198(10, 0);
    FUN_00175198(11, 0);
}

// 0x00187250: CWaterCannon::PushPeds()
extern "C" void FUN_00187250(CWaterCannon* self) {
    f32 minX = 10000.0f;
    f32 maxX = -10000.0f;
    f32 minY = 10000.0f;
    f32 maxY = -10000.0f;
    f32 minZ = 10000.0f;
    f32 maxZ = -10000.0f;

    for (s32 i = 0; i < NUM_SEGMENTPOINTS; i++) {
        if (self->m_abUsed[i]) {
            f32 x = self->m_avecPos[i].x;
            f32 y = self->m_avecPos[i].y;
            f32 z = self->m_avecPos[i].z;
            if (x > maxX) maxX = x;
            if (x < minX) minX = x;
            if (y > maxY) maxY = y;
            if (y < minY) minY = y;
            if (z > maxZ) maxZ = z;
            if (z < minZ) minZ = z;
        }
    }

    CPool* pool = D_00487A94;
    s32 i = pool->m_nSize - 1;
    while (i != -1) {
        u8* ped = NULL;
        if (i >= 0 && i < pool->m_nSize && (pool->m_byteMap[i] & 0x80) == 0) {
            ped = (u8*)pool->m_pSlots + i * 0xD20;
        }
        i--;

        if (ped != NULL && ped != FUN_0024a430()) {
            f32 px = *(f32*)(ped + 0x30);
            f32 py = *(f32*)(ped + 0x34);
            f32 pz = *(f32*)(ped + 0x38);
            if (px > minX && px < maxX && py > minY && py < maxY && pz > minZ && pz < maxZ) {
                for (s32 j = 0; j < NUM_SEGMENTPOINTS; j++) {
                    if (self->m_abUsed[j]) {
                        f32 dx = self->m_avecPos[j].x - *(f32*)(ped + 0x30);
                        f32 dy = self->m_avecPos[j].y - *(f32*)(ped + 0x34);
                        f32 dz = self->m_avecPos[j].z - *(f32*)(ped + 0x38);
                        if (dx * dx + dy * dy + dz * dz < 5.0f) {
                            f32 localDir[2];
                            localDir[0] = 1.0f;
                            localDir[1] = 0.0f;
                            s32 dir = FUN_001fbbf0(ped, localDir);

                            *(u64*)(ped + 0x1C8) &= ~1ULL;

                            CVectorPad moveSpeed;
                            FUN_00347d20(0.0f, 0.0f, D_004CD110 + D_004CD110, ped);

                            f32 vx = (*(f32*)(ped + 0x140) + self->m_avecVelocity[j].x * 0.6f) * 0.5f;
                            f32 vy = (*(f32*)(ped + 0x144) + self->m_avecVelocity[j].y * 0.6f) * 0.5f;
                            f32 mag = sqrtf(vx * vx + vy * vy);
                            if (mag > 0.2f) {
                                f32 scale = 0.2f / mag;
                                vx *= scale;
                                vy *= scale;
                            }
                            moveSpeed.x = vx;
                            moveSpeed.y = vy;
                            moveSpeed.z = *(f32*)(ped + 0x148);
                            moveSpeed.pad = *(f32*)(ped + 0x14C);
                            FUN_003562c0(ped, &moveSpeed);

                            FUN_002022f0(ped, 2000, dir + 0x1C, 0);

                            CVectorPad pdir;
                            pdir.x = *(f32*)(ped + 0x140) * 0.3f;
                            pdir.y = *(f32*)(ped + 0x144) * 0.3f;
                            pdir.z = *(f32*)(ped + 0x148) * 0.3f;
                            FUN_001e9040(0.5f, 0x1F, ped + 0x30, &pdir, 0, 0, 0, 0, 0);

                            CVectorPad pdir2;
                            pdir2.x = *(f32*)(ped + 0x140) * -0.3f;
                            pdir2.y = *(f32*)(ped + 0x144) * -0.3f;
                            pdir2.z = *(f32*)(ped + 0x148) * -0.3f + 0.5f;
                            f32 r1 = FUN_004080b8() * 10.0f;
                            f32 r2 = FUN_004080b8() * 90.0f;
                            FUN_001e9040(0.5f, 0x2C, ped + 0x30, &pdir2, 0, (s32)r1, (s32)r2, 1, 0);
                            break;
                        }
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/watercannon", FUN_00186d30);
INCLUDE_ASM("asm/nonmatchings/watercannon", FUN_00187250);
#endif

// 0x00187770: CWaterCannons::Init()
extern "C" void FUN_00187770(void) {
    for (s16 i = 0; i < NUM_WATERCANNONS; i++) {
        FUN_001869e8(&D_004E3A60[i]);
    }
}

// 0x001877d0: CWaterCannons::UpdateOne(unsigned int, CVector*, CVector*)
extern "C" void FUN_001877d0(u32 id, const CVectorPad* pos, const CVectorPad* dir) {
    s16 n = 0;
    while (n < NUM_WATERCANNONS && D_004E3A60[n].m_nId != id) {
        n++;
    }
    if (n < NUM_WATERCANNONS) {
        FUN_00186cb8(&D_004E3A60[n], pos, dir);
        return;
    }

    n = 0;
    while (n < NUM_WATERCANNONS && D_004E3A60[n].m_nId != 0) {
        n++;
    }
    if (n < NUM_WATERCANNONS) {
        FUN_001869e8(&D_004E3A60[n]);
        D_004E3A60[n].m_nId = id;
        FUN_00186cb8(&D_004E3A60[n], pos, dir);
    }
}

// 0x001878f0: CWaterCannons::Update()
extern "C" void FUN_001878f0(void) {
    for (s16 i = 0; i < NUM_WATERCANNONS; i++) {
        if (D_004E3A60[i].m_nId != 0) {
            FUN_00186aa8(&D_004E3A60[i], i);
        }
    }
}

// 0x00187960: CWaterCannons::Render()
extern "C" void FUN_00187960(void) {
    for (s16 i = 0; i < NUM_WATERCANNONS; i++) {
        if (D_004E3A60[i].m_nId != 0) {
            FUN_00186d30(&D_004E3A60[i]);
        }
    }
}
