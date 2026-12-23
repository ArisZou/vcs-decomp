#include "common.h"
#include "CVector.h"
#include "CPool.h"
#include "CPed.h"
#include "CCamera.h"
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
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern u32 m_FrameCounter __asm__("D_004CD124");
    extern u32 gWaterCannon_004FE690 __asm__("D_004FE690");
    extern f32 gWaterCannon_00486120 __asm__("D_00486120");
    extern CPool* ms_pPedPool __asm__("D_00487A94");
    extern u8 gFireManager[] __asm__("D_0051D7D0");
    extern CWaterCannon gWaterCannon_004E3A60[NUM_WATERCANNONS] __asm__("D_004E3A60");
    extern u16 gWaterCannon_004E4150[12] __asm__("D_004E4150");
    extern RwIm3DVertexStub gWaterCannon_004E4170[4] __asm__("D_004E4170");

    s32 WaterCannonFn_002beab8(void* fireMgr, const CVectorPad* pos, f32 range) __asm__("FUN_002beab8");
    void RwRenderStateSet(s32 state, u32 val) __asm__("FUN_00175198");
    s32 RwIm3DTransform(void* verts, s32 numVerts, u32 ltm, s32 flags) __asm__("FUN_002fbfa8");
    void RwIm3DRenderIndexedPrimitive(s32 primType, void* indices, s32 numIndices) __asm__("FUN_002fc2e8");
    void RwIm3DEnd(void) __asm__("FUN_002fc1f0");
    CPed* FindPlayerPed(void) __asm__("FUN_0024a430");
    s32 CPed_GetLocalDirectionOffset(CPed* ped, f32* dir) __asm__("FUN_001fbbf0");
    void CPhysical_ApplyMoveForce(f32 x, f32 y, f32 z, CPhysical* phys) __asm__("FUN_00347d20");
    void SetFrictionMoveSpeed(CPhysical* phys, const CVectorPad* vel) __asm__("FUN_003562c0");
    void CParticle_AddParticle(f32 size, s32 type, const CVectorPad* pos, const CVectorPad* dir, s32 e, s32 f, s32 g, s32 h, s32 i) __asm__("FUN_001e9040");
    f32 RandFloat01(void) __asm__("FUN_004080b8");

    void CWaterCannon_Init(CWaterCannon* self) __asm__("FUN_001869e8");
    void CWaterCannon_Update_OncePerFrame(CWaterCannon* self, s16 index) __asm__("FUN_00186aa8");
    void WaterCannonFn_00186cb8(CWaterCannon* self, const CVectorPad* pos, const CVectorPad* dir) __asm__("FUN_00186cb8");
    void CWaterCannon_Render(CWaterCannon* self) __asm__("FUN_00186d30");
    void CWaterCannon_PushPeds(CWaterCannon* self) __asm__("FUN_00187250");
    void CWaterCannons_Init(void) __asm__("FUN_00187770");
    void CWaterCannons_UpdateOne(u32 id, const CVectorPad* pos, const CVectorPad* dir) __asm__("FUN_001877d0");
    void CWaterCannons_Update(void) __asm__("FUN_001878f0");
    void CWaterCannons_Render(void) __asm__("FUN_00187960");
}

#ifdef NON_MATCHING
// 0x001869e8: CWaterCannon::Init()
void CWaterCannon_Init(CWaterCannon* self) {
    self->m_nId = 0;
    self->m_nCur = 0;
    self->m_nTimeCreated = m_snTimeInMilliseconds;
    for (s32 i = NUM_SEGMENTPOINTS - 1; i >= 0; i--) {
        self->m_abUsed[i] = 0;
    }

    gWaterCannon_004E4170[0].u = 0.0f;
    gWaterCannon_004E4170[0].v = 0.0f;
    gWaterCannon_004E4170[1].u = 1.0f;
    gWaterCannon_004E4170[1].v = 0.0f;
    gWaterCannon_004E4170[2].u = 0.0f;
    gWaterCannon_004E4170[2].v = 0.0f;
    gWaterCannon_004E4170[3].u = 1.0f;
    gWaterCannon_004E4170[3].v = 0.0f;

    gWaterCannon_004E4150[0] = 0;
    gWaterCannon_004E4150[1] = 1;
    gWaterCannon_004E4150[2] = 2;
    gWaterCannon_004E4150[3] = 1;
    gWaterCannon_004E4150[4] = 3;
    gWaterCannon_004E4150[5] = 2;
    gWaterCannon_004E4150[6] = 0;
    gWaterCannon_004E4150[7] = 2;
    gWaterCannon_004E4150[8] = 1;
    gWaterCannon_004E4150[9] = 1;
    gWaterCannon_004E4150[10] = 2;
    gWaterCannon_004E4150[11] = 3;
}

// 0x00186aa8: CWaterCannon::Update_OncePerFrame(short)
void CWaterCannon_Update_OncePerFrame(CWaterCannon* self, s16 index) {
    if (m_snTimeInMilliseconds > self->m_nTimeCreated + WATERCANNON_LIFETIME) {
        self->m_nCur = (self->m_nCur + 1) % NUM_SEGMENTPOINTS;
        self->m_abUsed[self->m_nCur] = 0;
    }

    for (s16 i = 0; i < NUM_SEGMENTPOINTS; i++) {
        if (self->m_abUsed[i]) {
            self->m_avecVelocity[i].z += -WATERCANNON_GRAVITY * ms_fTimeStep;
            self->m_avecPos[i].x += self->m_avecVelocity[i].x * ms_fTimeStep;
            self->m_avecPos[i].y += self->m_avecVelocity[i].y * ms_fTimeStep;
            self->m_avecPos[i].z += self->m_avecVelocity[i].z * ms_fTimeStep;
        }
    }

    for (s16 i = 0; i < NUM_SEGMENTPOINTS; i++) {
        if (self->m_abUsed[i]) {
            CVectorPad pos = self->m_avecPos[i];
            if (WaterCannonFn_002beab8(gFireManager, &pos, 4.0f)) {
                break;
            }
        }
    }

    if (((index + m_FrameCounter) & 3) == 0) {
        CWaterCannon_PushPeds(self);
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
extern "C" {
    void WaterCannonFn_00186cb8(CWaterCannon* self, const CVectorPad* pos, const CVectorPad* dir) __asm__("FUN_00186cb8");
}

extern "C" void WaterCannonFn_00186cb8(CWaterCannon* self, const CVectorPad* pos, const CVectorPad* dir) {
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
void CWaterCannon_Render(CWaterCannon* self) {
    RwRenderStateSet(6, 0);
    RwRenderStateSet(10, 1);
    RwRenderStateSet(11, 1);
    RwRenderStateSet(1, gWaterCannon_004FE690);

    gWaterCannon_00486120 += ms_fTimeStep * 0.02f * 6.0f;
    while (gWaterCannon_00486120 >= 1.0f) {
        gWaterCannon_00486120 -= 1.0f;
    }

    f32 fWaterCannonU = gWaterCannon_00486120;
    gWaterCannon_004E4170[0].u = -fWaterCannonU;
    gWaterCannon_004E4170[0].v = 0.0f;
    gWaterCannon_004E4170[1].u = -fWaterCannonU;
    gWaterCannon_004E4170[1].v = 1.0f;
    gWaterCannon_004E4170[2].u = 1.0f - fWaterCannonU;
    gWaterCannon_004E4170[2].v = 0.0f;
    gWaterCannon_004E4170[3].u = 1.0f - fWaterCannonU;
    gWaterCannon_004E4170[3].v = 1.0f;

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
                const CVectorPad& camForward = TheCamera.m_matrix.up;
                f32 cx = dy * camForward.z - dz * camForward.y;
                f32 cy = dz * camForward.x - dx * camForward.z;
                f32 cz = dx * camForward.y - dy * camForward.x;
                f32 scale = 0.05f / CVectorSqrt(cx * cx + cy * cy + cz * cz);
                offX = cx * scale;
                offY = cy * scale;
                offZ = cz * scale;
            }

            f32 scaleA = (f32)i + 1.0f;
            f32 scaleB = (f32)(i + 1) + 1.0f;
            u8 alpha = (u8)(s32)((1.0f - (f32)i * (f32)i * (1.0f / 256.0f)) * 255.0f);
            u8 alphaA = fadeStart ? 0 : alpha;

            gWaterCannon_004E4170[0].r = 0xFF;
            gWaterCannon_004E4170[0].g = 0xFF;
            gWaterCannon_004E4170[0].b = 0xFF;
            gWaterCannon_004E4170[0].a = alphaA;
            gWaterCannon_004E4170[0].x = self->m_avecPos[pointA].x - scaleA * offX;
            gWaterCannon_004E4170[0].y = self->m_avecPos[pointA].y - scaleA * offY;
            gWaterCannon_004E4170[0].z = self->m_avecPos[pointA].z - scaleA * offZ;

            gWaterCannon_004E4170[1].r = 0xFF;
            gWaterCannon_004E4170[1].g = 0xFF;
            gWaterCannon_004E4170[1].b = 0xFF;
            gWaterCannon_004E4170[1].a = alphaA;
            gWaterCannon_004E4170[1].x = self->m_avecPos[pointA].x + scaleA * offX;
            gWaterCannon_004E4170[1].y = self->m_avecPos[pointA].y + scaleA * offY;
            gWaterCannon_004E4170[1].z = self->m_avecPos[pointA].z + scaleA * offZ;

            gWaterCannon_004E4170[2].r = 0xFF;
            gWaterCannon_004E4170[2].g = 0xFF;
            gWaterCannon_004E4170[2].b = 0xFF;
            gWaterCannon_004E4170[2].a = alpha;
            gWaterCannon_004E4170[2].x = self->m_avecPos[pointB].x - scaleB * offX;
            gWaterCannon_004E4170[2].y = self->m_avecPos[pointB].y - scaleB * offY;
            gWaterCannon_004E4170[2].z = self->m_avecPos[pointB].z - scaleB * offZ;

            gWaterCannon_004E4170[3].r = 0xFF;
            gWaterCannon_004E4170[3].g = 0xFF;
            gWaterCannon_004E4170[3].b = 0xFF;
            gWaterCannon_004E4170[3].a = alpha;
            gWaterCannon_004E4170[3].x = self->m_avecPos[pointB].x + scaleB * offX;
            gWaterCannon_004E4170[3].y = self->m_avecPos[pointB].y + scaleB * offY;
            gWaterCannon_004E4170[3].z = self->m_avecPos[pointB].z + scaleB * offZ;

            if (RwIm3DTransform(gWaterCannon_004E4170, 4, 0, 1)) {
                RwIm3DRenderIndexedPrimitive(3, gWaterCannon_004E4150, 12);
                RwIm3DEnd();
            }
        }

        prevA = pointA;
        pointA = pointB;
        pointB--;
        if (pointB < 0) {
            pointB += NUM_SEGMENTPOINTS;
        }
    }

    RwRenderStateSet(6, 1);
    RwRenderStateSet(10, 0);
    RwRenderStateSet(11, 0);
}

// 0x00187250: CWaterCannon::PushPeds()
void CWaterCannon_PushPeds(CWaterCannon* self) {
    f32 minX = 10000.0f;
    f32 maxX = -10000.0f;
    f32 minY = 10000.0f;
    f32 maxY = -10000.0f;
    f32 minZ = 10000.0f;
    f32 maxZ = -10000.0f;

    for (s32 i = 0; i < NUM_SEGMENTPOINTS; i++) {
        if (self->m_abUsed[i]) {
            const CVectorPad& point = self->m_avecPos[i];
            if (point.x > maxX) maxX = point.x;
            if (point.x < minX) minX = point.x;
            if (point.y > maxY) maxY = point.y;
            if (point.y < minY) minY = point.y;
            if (point.z > maxZ) maxZ = point.z;
            if (point.z < minZ) minZ = point.z;
        }
    }

    CPool* pool = ms_pPedPool;
    for (s32 i = pool->m_nSize - 1; i != -1; i--) {
        CPed* ped = pool->GetSlot<CPed>(i);
        if (ped == NULL || ped == FindPlayerPed()) {
            continue;
        }

        const CVectorPad& pedPos = ped->GetPosition();
        if (pedPos.x > minX && pedPos.x < maxX &&
            pedPos.y > minY && pedPos.y < maxY &&
            pedPos.z > minZ && pedPos.z < maxZ) {
            for (s32 j = 0; j < NUM_SEGMENTPOINTS; j++) {
                if (!self->m_abUsed[j]) {
                    continue;
                }
                f32 dx = self->m_avecPos[j].x - pedPos.x;
                f32 dy = self->m_avecPos[j].y - pedPos.y;
                f32 dz = self->m_avecPos[j].z - pedPos.z;
                if (dx * dx + dy * dy + dz * dz < 5.0f) {
                    f32 localDirVec[2] = { 1.0f, 0.0f };
                    s32 localDir = CPed_GetLocalDirectionOffset(ped, localDirVec);

                    ped->m_nPedFlags0 &= ~1ULL;

                    CVectorPad moveSpeed;
                    CPhysical_ApplyMoveForce(0.0f, 0.0f, ms_fTimeStep + ms_fTimeStep, ped);

                    f32 vx = (ped->m_vecFrictionMoveSpeed.x + self->m_avecVelocity[j].x * 0.6f) * 0.5f;
                    f32 vy = (ped->m_vecFrictionMoveSpeed.y + self->m_avecVelocity[j].y * 0.6f) * 0.5f;
                    f32 mag = CVectorSqrt(vx * vx + vy * vy);
                    if (mag > 0.2f) {
                        f32 scale = 0.2f / mag;
                        vx *= scale;
                        vy *= scale;
                    }
                    moveSpeed.x = vx;
                    moveSpeed.y = vy;
                    moveSpeed.z = ped->m_vecFrictionMoveSpeed.z;
                    moveSpeed.pad = ped->m_vecFrictionMoveSpeed.pad;
                    SetFrictionMoveSpeed(ped, &moveSpeed);

                    ped->SetFall(2000, localDir + 0x1C, 0);

                    CVectorPad pdir;
                    pdir.x = ped->m_vecFrictionMoveSpeed.x * 0.3f;
                    pdir.y = ped->m_vecFrictionMoveSpeed.y * 0.3f;
                    pdir.z = ped->m_vecFrictionMoveSpeed.z * 0.3f;
                    CParticle_AddParticle(0.5f, 0x1F, &pedPos, &pdir, 0, 0, 0, 0, 0);

                    CVectorPad pdir2;
                    pdir2.x = ped->m_vecFrictionMoveSpeed.x * -0.3f;
                    pdir2.y = ped->m_vecFrictionMoveSpeed.y * -0.3f;
                    pdir2.z = ped->m_vecFrictionMoveSpeed.z * -0.3f + 0.5f;
                    f32 r1 = RandFloat01() * 10.0f;
                    f32 r2 = RandFloat01() * 90.0f;
                    CParticle_AddParticle(0.5f, 0x2C, &pedPos, &pdir2, 0, (s32)r1, (s32)r2, 1, 0);
                    break;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/watercannon", FUN_00186d30);
INCLUDE_ASM("asm/nonmatchings/watercannon", FUN_00187250);
#endif

#ifdef NON_MATCHING
// 0x00187770: CWaterCannons::Init()
void CWaterCannons_Init(void) {
    for (s16 i = 0; i < NUM_WATERCANNONS; i++) {
        CWaterCannon_Init(&gWaterCannon_004E3A60[i]);
    }
}

// 0x001877d0: CWaterCannons::UpdateOne(unsigned int, CVector*, CVector*)
void CWaterCannons_UpdateOne(u32 id, const CVectorPad* pos, const CVectorPad* dir) {
    s16 n = 0;
    while (n < NUM_WATERCANNONS && gWaterCannon_004E3A60[n].m_nId != id) {
        n++;
    }
    if (n < NUM_WATERCANNONS) {
        WaterCannonFn_00186cb8(&gWaterCannon_004E3A60[n], pos, dir);
        return;
    }

    n = 0;
    while (n < NUM_WATERCANNONS && gWaterCannon_004E3A60[n].m_nId != 0) {
        n++;
    }
    if (n < NUM_WATERCANNONS) {
        CWaterCannon_Init(&gWaterCannon_004E3A60[n]);
        gWaterCannon_004E3A60[n].m_nId = id;
        WaterCannonFn_00186cb8(&gWaterCannon_004E3A60[n], pos, dir);
    }
}

// 0x001878f0: CWaterCannons::Update()
void CWaterCannons_Update(void) {
    for (s16 i = 0; i < NUM_WATERCANNONS; i++) {
        if (gWaterCannon_004E3A60[i].m_nId != 0) {
            CWaterCannon_Update_OncePerFrame(&gWaterCannon_004E3A60[i], i);
        }
    }
}
#else
// 0x00187770: CWaterCannons::Init()
extern "C" void CWaterCannons_Init(void) {
    for (s16 i = 0; i < NUM_WATERCANNONS; i++) {
        CWaterCannon_Init(&gWaterCannon_004E3A60[i]);
    }
}

// 0x001877d0: CWaterCannons::UpdateOne(unsigned int, CVector*, CVector*)
extern "C" void CWaterCannons_UpdateOne(u32 id, const CVectorPad* pos, const CVectorPad* dir) {
    s16 n = 0;
    while (n < NUM_WATERCANNONS && gWaterCannon_004E3A60[n].m_nId != id) {
        n++;
    }
    if (n < NUM_WATERCANNONS) {
        WaterCannonFn_00186cb8(&gWaterCannon_004E3A60[n], pos, dir);
        return;
    }

    n = 0;
    while (n < NUM_WATERCANNONS && gWaterCannon_004E3A60[n].m_nId != 0) {
        n++;
    }
    if (n < NUM_WATERCANNONS) {
        CWaterCannon_Init(&gWaterCannon_004E3A60[n]);
        gWaterCannon_004E3A60[n].m_nId = id;
        WaterCannonFn_00186cb8(&gWaterCannon_004E3A60[n], pos, dir);
    }
}

// 0x001878f0: CWaterCannons::Update()
extern "C" void CWaterCannons_Update(void) {
    for (s16 i = 0; i < NUM_WATERCANNONS; i++) {
        if (gWaterCannon_004E3A60[i].m_nId != 0) {
            CWaterCannon_Update_OncePerFrame(&gWaterCannon_004E3A60[i], i);
        }
    }
}
#endif

#ifdef NON_MATCHING
// 0x00187960: CWaterCannons::Render()
void CWaterCannons_Render(void) {
    for (s16 i = 0; i < NUM_WATERCANNONS; i++) {
        if (gWaterCannon_004E3A60[i].m_nId != 0) {
            CWaterCannon_Render(&gWaterCannon_004E3A60[i]);
        }
    }
}
#else
// 0x00187960: CWaterCannons::Render()
extern "C" void CWaterCannons_Render(void) {
    for (s16 i = 0; i < NUM_WATERCANNONS; i++) {
        if (gWaterCannon_004E3A60[i].m_nId != 0) {
            CWaterCannon_Render(&gWaterCannon_004E3A60[i]);
        }
    }
}
#endif
