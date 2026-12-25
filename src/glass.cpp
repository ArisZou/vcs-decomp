#include "common.h"
#include "CPlaceable.h"
#include "CEntity.h"
#include "CObject.h"
#include "CPtrList.h"
#include "CModelInfo.h"

struct CVector2D {
    f32 x;
    f32 y;
};

struct CFallingGlassPane : public CPlaceable {
    CVectorPad m_vecMoveSpeed; // 0x50..0x5F
    CVectorPad m_vecTurn;      // 0x60..0x6F
    u32 m_nTimer;              // 0x70
    f32 m_fGroundZ;            // 0x74
    f32 m_fStep;               // 0x78
    s32 m_nTriIndex;           // 0x7C
    s32 m_bActive;             // 0x80
    s32 m_bShattered;          // 0x84
    s32 m_bCarGlass;           // 0x88
    u32 m_pad8C;               // 0x8C
}; // 0x90 bytes

struct RwIm3DVertexStub {
    f32 x, y, z;
    f32 u, v;
    u8 r, g, b, a;
}; // 0x18 bytes

extern "C" {
    extern CFallingGlassPane aGlassPanes[45] __asm__("D_004DC8B0");
    extern CVector2D aGlassTriCentroids[5] __asm__("D_004DE200");
    extern const CVector2D aGlassTriVertices[5][3] __asm__("D_00481968");
    extern u32 NumGlassEntities __asm__("D_004CD134");
    extern CEntity* apGlassEntities[32] __asm__("D_0072CAF0");
    extern s32 nHiDetailIndexCount __asm__("D_004DE228");
    extern s32 nHiDetailVertCount __asm__("D_004DE22C");
    extern s32 nReflectionIndexCount __asm__("D_004DE230");
    extern s32 nReflectionVertCount __asm__("D_004DE234");
    extern s32 nShatteredIndexCount __asm__("D_004DE238");
    extern s32 nShatteredVertCount __asm__("D_004DE23C");
    extern RwIm3DVertexStub TempBufferRenderVertices[] __asm__("D_00709650");
    extern RwIm3DVertexStub D_0070AE50[];
    extern RwIm3DVertexStub D_0070BA50[];
    extern u16 TempBufferRenderIndexList[] __asm__("D_0070C650");
    extern u16 D_0070CA50[];
    extern u16 D_0070CC50[];
    extern u8 TheCamera[] __asm__("D_006F44D0");
    extern u32* gpShadowExplosionTex __asm__("D_0048917C");
    extern u32 D_004FE7A8;
    extern u32* pHeadlightShadowTexture __asm__("D_00489180");
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern u32 D_004819E0;
    extern u32 D_004819E4;
    extern u8* gTimeCycle __asm__("D_00486838");
    extern u32 ms_numModelInfos __asm__("D_004CD10C");
    extern u8** ms_modelInfoPtrs __asm__("D_00486518");
    extern u16 ms_nCurrentScanCode __asm__("D_00486468");
    extern u8* ms_pObjectPool __asm__("D_00487AA4");

    void CGlass_Init(void) __asm__("FUN_0012c2d0");
    void CGlass_Update(void) __asm__("FUN_0012c370");
    void CFallingGlassPane_Update(CFallingGlassPane* pane) __asm__("FUN_0012c3c8");
    void CGlass_Render(void) __asm__("FUN_0012c898");
    CFallingGlassPane* CGlass_FindFreePane(void) __asm__("FUN_0012ca50");
    void CFallingGlassPane_Render(CFallingGlassPane* pane) __asm__("FUN_0012ca88");
    void CGlass_GeneratePanesForWindow(f32 moveSpeed, s32 type, CVector* pos, CVector* up, CVector* right, CVector* speed, CVector* center, s32 cracked, s32 explosion, s32 stepmul, s64 carGlass) __asm__("FUN_0012d420");
    void CGlass_AskForObjectToBeRenderedInGlass(CEntity* entity) __asm__("FUN_0012dd90");
    void CGlass_RenderEntity(CEntity* entity) __asm__("FUN_0012ddc8");
    s32 FUN_0012e940(CVector* normal);
    void CGlass_RenderHiDetail(void) __asm__("FUN_0012ea80");
    void CGlass_RenderReflectionPolys(void) __asm__("FUN_0012eb20");
    void CGlass_RenderShatteredPolys(void) __asm__("FUN_0012ebd8");
    void CGlass_WindowRespondsToCollision(f32 amount, CEntity* entity, CVector* speed, CVectorPad* point, s32 explosion) __asm__("FUN_0012ec90");
    void CGlass_WindowRespondsToSoftCollision(f32 amount, CEntity* entity) __asm__("FUN_0012f248");
    void CGlass_WasGlassHitByBullet(CEntity* entity, CVectorPad* point) __asm__("FUN_0012f2e0");
    void CGlass_WindowRespondsToExplosion(CEntity* entity, CVector* point) __asm__("FUN_0012f420");
    void CGlass_ShatterVehicleGlass(CEntity* vehicle) __asm__("FUN_0012f570");
    u32 CGlass_HasGlassBeenShatteredAtCoors(f32 x, f32 y, f32 z) __asm__("FUN_00130280");
    void CGlass_FindNearestGlassInList(f32 x, f32 y, f32 z, CPtrNodeDoubleLink** list, f32* dist, CEntity** entity) __asm__("FUN_001304f0");
    void CGlass_BreakGlassInRadius(f32 radius, CVectorPad* pos) __asm__("FUN_001305f8");
    void FUN_00130d58(s32 a0, s32 a1);
    void FUN_00130da8(void);

    void RwRenderStateSet(s32 state, u32 val) __asm__("FUN_00175198");
    s32 RwIm3DTransform(void* verts, s32 numVerts, u32 ltm, s32 flags) __asm__("FUN_002fbfa8");
    void RwIm3DRenderIndexedPrimitive(s32 primType, void* indices, s32 numIndices) __asm__("FUN_002fc2e8");
    void RwIm3DEnd(void) __asm__("FUN_002fc1f0");
    void PlayOneShotScriptObject(s32 id, CVectorPad* pos, s32 a2) __asm__("FUN_00154c38");
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    s64 Mul64(u32 a, s32 b) __asm__("FUN_00443bc8");
    void CParticle_AddParticleColor(f32 size, s32 type, CVectorPad* pos, CVector* dir, CEntity* ent, u32* col, s32 rot, s32 a7, u8 a8) __asm__("FUN_001e9078");
    void Init2DRenderState(void) __asm__("FUN_0019b118");
    void WorldSectors_SetRenderFlag10(s32 state) __asm__("FUN_0023e720");
    void CWorld_ClearScanCodes(void) __asm__("FUN_001943b8");
    f32 CWorld_FindGroundZFor3DCoord(f32 x, f32 y, f32 z, s32* found) __asm__("FUN_001967f8");
    u32 FloatToInt(f32 val) __asm__("FUN_0030c984");
    f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648");
    void FUN_00128db0(void* colModel);
    s32 CCollision_TestSphereTriangle(const void* sph, const void* verts, const void* tri, const void* plane) __asm__("FUN_002baac0");
}

void CGlass_Init(void) {
    for (s32 i = 44; i >= 0; i--) {
        aGlassPanes[i].m_bActive = 0;
    }
    for (u32 i = 0; i < 5; i++) {
        f32 cx = (aGlassTriVertices[i][0].x + aGlassTriVertices[i][1].x + aGlassTriVertices[i][2].x) * (1.0f / 3.0f);
        f32 cy = (aGlassTriVertices[i][0].y + aGlassTriVertices[i][1].y + aGlassTriVertices[i][2].y) * (1.0f / 3.0f);
        aGlassTriCentroids[i].x = cx;
        aGlassTriCentroids[i].y = cy;
    }
}

void CGlass_Update(void) {
    for (s32 i = 0; i < 45; i++) {
        if (aGlassPanes[i].m_bActive) {
            CFallingGlassPane_Update(&aGlassPanes[i]);
        }
    }
}

#ifdef NON_MATCHING
void CFallingGlassPane_Update(CFallingGlassPane* pane) {
    if (m_snTimeInMilliseconds >= pane->m_nTimer) {
        if (pane->m_bCarGlass) {
            pane->m_matrix.pos.x += pane->m_vecMoveSpeed.x * ms_fTimeStep * 0.35f;
            pane->m_matrix.pos.y += pane->m_vecMoveSpeed.y * ms_fTimeStep * 0.35f;
            pane->m_matrix.pos.z += pane->m_vecMoveSpeed.z * ms_fTimeStep * 0.35f;
            pane->m_vecMoveSpeed.z -= 0.01f * ms_fTimeStep;
        } else {
            pane->m_matrix.pos.x += pane->m_vecMoveSpeed.x * ms_fTimeStep;
            pane->m_matrix.pos.y += pane->m_vecMoveSpeed.y * ms_fTimeStep;
            pane->m_matrix.pos.z += pane->m_vecMoveSpeed.z * ms_fTimeStep;
            pane->m_vecMoveSpeed.z -= 0.02f * ms_fTimeStep;
        }

        f32 rx = pane->m_matrix.right.x;
        f32 ry = pane->m_matrix.right.y;
        f32 rz = pane->m_matrix.right.z;
        pane->m_matrix.right.x = rx + (pane->m_vecTurn.y * rz - pane->m_vecTurn.z * ry);
        pane->m_matrix.right.y = ry + (pane->m_vecTurn.z * rx - pane->m_vecTurn.x * rz);
        pane->m_matrix.right.z = rz + (pane->m_vecTurn.x * ry - pane->m_vecTurn.y * rx);

        f32 ux = pane->m_matrix.up.x;
        f32 uy = pane->m_matrix.up.y;
        f32 uz = pane->m_matrix.up.z;
        pane->m_matrix.up.x = ux + (pane->m_vecTurn.y * uz - pane->m_vecTurn.z * uy);
        pane->m_matrix.up.y = uy + (pane->m_vecTurn.z * ux - pane->m_vecTurn.x * uz);
        pane->m_matrix.up.z = uz + (pane->m_vecTurn.x * uy - pane->m_vecTurn.y * ux);

        f32 ax = pane->m_matrix.at.x;
        f32 ay = pane->m_matrix.at.y;
        f32 az = pane->m_matrix.at.z;
        pane->m_matrix.at.x = ax + (pane->m_vecTurn.y * az - pane->m_vecTurn.z * ay);
        pane->m_matrix.at.y = ay + (pane->m_vecTurn.z * ax - pane->m_vecTurn.x * az);
        pane->m_matrix.at.z = az + (pane->m_vecTurn.x * ay - pane->m_vecTurn.y * ax);

        if (pane->m_matrix.pos.z < pane->m_fGroundZ) {
            CVectorPad pos;
            pos.x = pane->m_matrix.pos.x;
            pos.y = pane->m_matrix.pos.y;
            pos.z = pane->m_fGroundZ;
            pane->m_bActive = 0;
            PlayOneShotScriptObject(0x50, &pos, 0);
            if (!pane->m_bCarGlass) {
                u32 col = 0xFFFFFFFF;
                CVectorPad pt = pos;
                for (s32 i = 3; i >= 0; i--) {
                    CVector dir;
                    dir.x = -0.35f + 0.7f * RandFloat01();
                    dir.y = -0.35f + 0.7f * RandFloat01();
                    dir.z = 0.05f + 0.15f * RandFloat01();
                    s32 rot = (s32)((Mul64(GetRandomNumber(), 0x50) << 1) >> 32) - 0x28;
                    D_004819E0++;
                    u8 flag = D_004819E0 & 3;
                    CParticle_AddParticleColor(RandFloat01() * 0.18f + 0.02f, 0x3E, &pt, &dir, NULL, &col, rot, 0, flag);
                }
            }
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/glass", FUN_0012c3c8);
#endif

#ifdef NON_MATCHING
void CGlass_Render(void) {
    nHiDetailVertCount = 0;
    nHiDetailIndexCount = 0;
    nReflectionVertCount = 256;
    nReflectionIndexCount = 512;
    nShatteredVertCount = 384;
    nShatteredIndexCount = 768;
    Init2DRenderState();
    RwRenderStateSet(6, 0);
    RwRenderStateSet(7, 2);
    RwRenderStateSet(11, 1);
    u32 col = (*(s32*)(gTimeCycle + 0x32DC) << 16) | 0xFF000000U;
    col |= *(s32*)(gTimeCycle + 0x32D8) << 8;
    col |= *(u32*)(gTimeCycle + 0x32D4);
    RwRenderStateSet(12, col);
    RwRenderStateSet(8, 2);
    RwRenderStateSet(9, 2);
    RwRenderStateSet(10, 1);
    WorldSectors_SetRenderFlag10(0);
    for (s32 i = 0; i < 45; i++) {
        if (aGlassPanes[i].m_bActive) {
            CFallingGlassPane_Render(&aGlassPanes[i]);
        }
    }
    for (u32 i = 0; i < NumGlassEntities; i++) {
        CGlass_RenderEntity(apGlassEntities[i]);
    }
    NumGlassEntities = 0;
    CGlass_RenderHiDetail();
    CGlass_RenderReflectionPolys();
    CGlass_RenderShatteredPolys();
    RwRenderStateSet(6, 1);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(8, 5);
    RwRenderStateSet(9, 6);
    RwRenderStateSet(11, 0);
    WorldSectors_SetRenderFlag10(1);
}
#else
INCLUDE_ASM("asm/nonmatchings/glass", FUN_0012c898);
#endif

CFallingGlassPane* CGlass_FindFreePane(void) {
    for (s32 i = 0; i < 45; i++) {
        if (!aGlassPanes[i].m_bActive) {
            return &aGlassPanes[i];
        }
    }
    return NULL;
}

#ifdef NON_MATCHING
void CFallingGlassPane_Render(CFallingGlassPane* pane) {
    CVector normal;
    normal.x = pane->m_matrix.up.x;
    normal.y = pane->m_matrix.up.y;
    normal.z = pane->m_matrix.up.z;

    CVector* camPos = (CVector*)(TheCamera + 0x30);
    f32 dx = camPos->x - pane->m_matrix.pos.x;
    f32 dy = camPos->y - pane->m_matrix.pos.y;
    f32 dz = camPos->z - pane->m_matrix.pos.z;
    f32 dist = __builtin_sqrtf(dx * dx + dy * dy + dz * dz);

    f32 lenSq = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
    if (lenSq <= 0.0f) {
        normal.x = 1.0f;
    } else {
        f32 inv = 1.0f / __builtin_sqrtf(lenSq);
        normal.x *= inv;
        normal.y *= inv;
        normal.z *= inv;
    }

    u8 alpha = (u8)FUN_0012e940(&normal);
    s32 dt = (s32)m_snTimeInMilliseconds - (s32)pane->m_nTimer;
    if (dt < 0) dt = 0;
    if (dt > 500) dt = 500;
    u8 hiAlpha = (u8)(s32)((f32)alpha * (f32)dt * 0.002f);

    if (nHiDetailIndexCount >= 506 || nHiDetailVertCount >= 252) {
        CGlass_RenderHiDetail();
    }
    if (pane->m_bCarGlass && hiAlpha < 64) {
        hiAlpha = 64;
    }

    u8 c = hiAlpha / 3;
    s32 v = nHiDetailVertCount;
    TempBufferRenderVertices[v + 0].r = c; TempBufferRenderVertices[v + 0].g = c; TempBufferRenderVertices[v + 0].b = c; TempBufferRenderVertices[v + 0].a = hiAlpha;
    TempBufferRenderVertices[v + 1].r = c; TempBufferRenderVertices[v + 1].g = c; TempBufferRenderVertices[v + 1].b = c; TempBufferRenderVertices[v + 1].a = hiAlpha;
    TempBufferRenderVertices[v + 2].r = c; TempBufferRenderVertices[v + 2].g = c; TempBufferRenderVertices[v + 2].b = c; TempBufferRenderVertices[v + 2].a = hiAlpha;

    TempBufferRenderVertices[v + 0].u = 0.5f; TempBufferRenderVertices[v + 0].v = 0.5f;
    TempBufferRenderVertices[v + 1].u = 0.5f; TempBufferRenderVertices[v + 1].v = 0.6f;
    TempBufferRenderVertices[v + 2].u = 0.6f; TempBufferRenderVertices[v + 2].v = 0.6f;

    s32 tri = (u8)pane->m_nTriIndex;
    f32 x0 = aGlassTriVertices[tri][0].x - aGlassTriCentroids[tri].x;
    f32 y0 = aGlassTriVertices[tri][0].y - aGlassTriCentroids[tri].y;
    f32 x1 = aGlassTriVertices[tri][1].x - aGlassTriCentroids[tri].x;
    f32 y1 = aGlassTriVertices[tri][1].y - aGlassTriCentroids[tri].y;
    f32 x2 = aGlassTriVertices[tri][2].x - aGlassTriCentroids[tri].x;
    f32 y2 = aGlassTriVertices[tri][2].y - aGlassTriCentroids[tri].y;

    f32 vx0 = pane->m_matrix.right.x * x0 + pane->m_matrix.at.x * y0 + pane->m_matrix.pos.x;
    f32 vy0 = pane->m_matrix.right.y * x0 + pane->m_matrix.at.y * y0 + pane->m_matrix.pos.y;
    f32 vz0 = pane->m_matrix.right.z * x0 + pane->m_matrix.at.z * y0 + pane->m_matrix.pos.z;

    f32 vx1 = pane->m_matrix.right.x * x1 + pane->m_matrix.at.x * y1 + pane->m_matrix.pos.x;
    f32 vy1 = pane->m_matrix.right.y * x1 + pane->m_matrix.at.y * y1 + pane->m_matrix.pos.y;
    f32 vz1 = pane->m_matrix.right.z * x1 + pane->m_matrix.at.z * y1 + pane->m_matrix.pos.z;

    f32 vx2 = pane->m_matrix.right.x * x2 + pane->m_matrix.at.x * y2 + pane->m_matrix.pos.x;
    f32 vy2 = pane->m_matrix.right.y * x2 + pane->m_matrix.at.y * y2 + pane->m_matrix.pos.y;
    f32 vz2 = pane->m_matrix.right.z * x2 + pane->m_matrix.at.z * y2 + pane->m_matrix.pos.z;

    TempBufferRenderVertices[v + 0].x = vx0; TempBufferRenderVertices[v + 0].y = vy0; TempBufferRenderVertices[v + 0].z = vz0;
    TempBufferRenderVertices[v + 1].x = vx1; TempBufferRenderVertices[v + 1].y = vy1; TempBufferRenderVertices[v + 1].z = vz1;
    TempBufferRenderVertices[v + 2].x = vx2; TempBufferRenderVertices[v + 2].y = vy2; TempBufferRenderVertices[v + 2].z = vz2;

    s32 idx = nHiDetailIndexCount;
    TempBufferRenderIndexList[idx + 0] = (u16)v;
    TempBufferRenderIndexList[idx + 1] = (u16)(v + 1);
    TempBufferRenderIndexList[idx + 2] = (u16)(v + 2);
    TempBufferRenderIndexList[idx + 3] = (u16)v;
    TempBufferRenderIndexList[idx + 4] = (u16)(v + 2);
    TempBufferRenderIndexList[idx + 5] = (u16)(v + 1);
    nHiDetailIndexCount += 6;
    nHiDetailVertCount += 3;

    if (pane->m_bShattered) {
        if (nReflectionIndexCount > 760 || nReflectionVertCount > 379) {
            CGlass_RenderReflectionPolys();
        }
        u8 shAlpha = 140;
        if (dist > 30.0f) {
            shAlpha = (u8)(s32)((1.0f - (dist - 30.0f) * 0.1f) * 140.0f);
        }
        u8 sc = shAlpha >> 2;
        s32 sv = nReflectionVertCount;
        TempBufferRenderVertices[sv + 0].r = sc; TempBufferRenderVertices[sv + 0].g = sc; TempBufferRenderVertices[sv + 0].b = sc; TempBufferRenderVertices[sv + 0].a = shAlpha;
        TempBufferRenderVertices[sv + 1].r = sc; TempBufferRenderVertices[sv + 1].g = sc; TempBufferRenderVertices[sv + 1].b = sc; TempBufferRenderVertices[sv + 1].a = shAlpha;
        TempBufferRenderVertices[sv + 2].r = sc; TempBufferRenderVertices[sv + 2].g = sc; TempBufferRenderVertices[sv + 2].b = sc; TempBufferRenderVertices[sv + 2].a = shAlpha;

        f32 uvScale = pane->m_fStep * 4.0f;
        TempBufferRenderVertices[sv + 0].u = aGlassTriVertices[tri][0].x * uvScale;
        TempBufferRenderVertices[sv + 0].v = aGlassTriVertices[tri][0].y * uvScale;
        TempBufferRenderVertices[sv + 1].u = aGlassTriVertices[tri][1].x * uvScale;
        TempBufferRenderVertices[sv + 1].v = aGlassTriVertices[tri][1].y * uvScale;
        TempBufferRenderVertices[sv + 2].u = aGlassTriVertices[tri][2].x * uvScale;
        TempBufferRenderVertices[sv + 2].v = aGlassTriVertices[tri][2].y * uvScale;

        TempBufferRenderVertices[sv + 0].x = vx0; TempBufferRenderVertices[sv + 0].y = vy0; TempBufferRenderVertices[sv + 0].z = vz0;
        TempBufferRenderVertices[sv + 1].x = vx1; TempBufferRenderVertices[sv + 1].y = vy1; TempBufferRenderVertices[sv + 1].z = vz1;
        TempBufferRenderVertices[sv + 2].x = vx2; TempBufferRenderVertices[sv + 2].y = vy2; TempBufferRenderVertices[sv + 2].z = vz2;

        s32 sidx = nReflectionIndexCount;
        TempBufferRenderIndexList[sidx + 0] = (u16)(sv - 256);
        TempBufferRenderIndexList[sidx + 1] = (u16)(sv - 255);
        TempBufferRenderIndexList[sidx + 2] = (u16)(sv - 254);
        TempBufferRenderIndexList[sidx + 3] = (u16)(sv - 256);
        TempBufferRenderIndexList[sidx + 4] = (u16)(sv - 254);
        TempBufferRenderIndexList[sidx + 5] = (u16)(sv - 255);
        nReflectionIndexCount += 6;
        nReflectionVertCount += 3;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/glass", FUN_0012ca88);
#endif

#ifdef NON_MATCHING
void CGlass_GeneratePanesForWindow(f32 moveSpeed, s32 type, CVector* pos, CVector* up, CVector* right, CVector* speed, CVector* center, s32 cracked, s32 explosion, s32 stepmul, s64 carGlass) {
    f32 upLen = __builtin_sqrtf(up->x * up->x + up->y * up->y + up->z * up->z);
    f32 rightLen = __builtin_sqrtf(right->x * right->x + right->y * right->y + right->z * right->z);

    f32 upF = upLen + 0.75f;
    f32 rightF = rightLen + 0.75f;
    u32 numStepsX = (u32)(s32)(upF > 1.0f ? upF : 1.0f) * stepmul;
    u32 numStepsY = (u32)(s32)(rightF > 1.0f ? rightF : 1.0f) * stepmul;
    if (numStepsX > 3) numStepsX = 3;
    if (numStepsY > 3) numStepsY = 3;
    if (explosion) {
        if (numStepsY > 1) numStepsY = 1;
        if (numStepsX > 1) numStepsX = 1;
    }

    f32 stepX = upLen / (f32)numStepsX;
    f32 stepY = rightLen / (f32)numStepsY;
    s32 foundGround;
    f32 groundZ = CWorld_FindGroundZFor3DCoord(pos->x, pos->y, pos->z, &foundGround);
    if (!foundGround) {
        groundZ = pos->z - 2.0f;
    }

    for (u32 ix = 0; ix < numStepsX; ix++) {
        for (u32 iy = 0; iy < numStepsY; iy++) {
            f32 baseX = (f32)ix * upLen / (f32)numStepsX;
            f32 baseY = (f32)iy * rightLen / (f32)numStepsY;
            for (u32 tri = 0; tri < 5; tri++) {
                CFallingGlassPane* pane = CGlass_FindFreePane();
                if (pane != NULL) {
                    *(u8*)&pane->m_nTriIndex = (u8)tri;
                    pane->m_matrix.right.x = right->x * stepY / rightLen;
                    pane->m_matrix.right.y = right->y * stepY / rightLen;
                    pane->m_matrix.right.z = right->z * stepY / rightLen;
                    pane->m_matrix.at.x = up->x * stepX / upLen;
                    pane->m_matrix.at.y = up->y * stepX / upLen;
                    pane->m_matrix.at.z = up->z * stepX / upLen;

                    f32 nx = pane->m_matrix.right.y * pane->m_matrix.at.z - pane->m_matrix.right.z * pane->m_matrix.at.y;
                    f32 ny = -pane->m_matrix.right.x * pane->m_matrix.at.z + pane->m_matrix.right.z * pane->m_matrix.at.x;
                    f32 nz = pane->m_matrix.right.x * pane->m_matrix.at.y - pane->m_matrix.right.y * pane->m_matrix.at.x;
                    f32 nLenSq = nx * nx + ny * ny + nz * nz;
                    if (nLenSq <= 0.0f) {
                        nx = 1.0f;
                    } else {
                        f32 inv = 1.0f / __builtin_sqrtf(nLenSq);
                        nx *= inv;
                        ny *= inv;
                        nz *= inv;
                    }
                    pane->m_matrix.up.x = nx;
                    pane->m_matrix.up.y = ny;
                    pane->m_matrix.up.z = nz;

                    pane->m_matrix.pos.x = pos->x + (baseX + stepX * aGlassTriCentroids[tri].y) * (up->x / upLen) + (baseY + stepY * aGlassTriCentroids[tri].x) * (right->x / rightLen);
                    pane->m_matrix.pos.y = pos->y + (baseX + stepX * aGlassTriCentroids[tri].y) * (up->y / upLen) + (baseY + stepY * aGlassTriCentroids[tri].x) * (right->y / rightLen);
                    pane->m_matrix.pos.z = pos->z + (baseX + stepX * aGlassTriCentroids[tri].y) * (up->z / upLen) + (baseY + stepY * aGlassTriCentroids[tri].x) * (right->z / rightLen);

                    pane->m_vecMoveSpeed.x = speed->x + (f32)(s32)((GetRandomNumber() & 0x7F) - 0x40) * 0.0015f;
                    pane->m_vecMoveSpeed.y = speed->y + (f32)(s32)((GetRandomNumber() & 0x7F) - 0x40) * 0.0015f;
                    pane->m_vecMoveSpeed.z = speed->z;

                    if (moveSpeed > 0.0001f) {
                        f32 dx = pane->m_matrix.pos.x - center->x;
                        f32 dy = pane->m_matrix.pos.y - center->y;
                        f32 dz = pane->m_matrix.pos.z - center->z;
                        f32 dSq = dx * dx + dy * dy + dz * dz;
                        if (dSq > 0.0001f) {
                            if (dSq <= 0.0f) {
                                dx = 1.0f;
                            } else {
                                f32 inv = 1.0f / __builtin_sqrtf(dSq);
                                dx *= inv;
                                dy *= inv;
                                dz *= inv;
                            }
                        } else {
                            dx = 1.0f;
                            dy = 0.0f;
                            dz = 0.0f;
                        }
                        pane->m_vecMoveSpeed.x += moveSpeed * dx;
                        pane->m_vecMoveSpeed.y += moveSpeed * dy;
                        pane->m_vecMoveSpeed.z += moveSpeed * dz;
                    }

                    pane->m_vecTurn.x = (f32)(s32)((GetRandomNumber() & 0x7F) - 0x40) * 0.002f;
                    pane->m_vecTurn.y = (f32)(s32)((GetRandomNumber() & 0x7F) - 0x40) * 0.002f;
                    pane->m_vecTurn.z = (f32)(s32)((GetRandomNumber() & 0x7F) - 0x40) * 0.002f;

                    if (type == 1) {
                        f32 dx = pane->m_matrix.pos.x - center->x;
                        f32 dy = pane->m_matrix.pos.y - center->y;
                        f32 dz = pane->m_matrix.pos.z - center->z;
                        pane->m_nTimer = FloatToInt((f32)m_snTimeInMilliseconds + __builtin_sqrtf(dx * dx + dy * dy + dz * dz) * 100.0f);
                    } else if (type == 0 || type == 2) {
                        pane->m_nTimer = m_snTimeInMilliseconds;
                    }
                    pane->m_fGroundZ = groundZ;
                    pane->m_bShattered = cracked;
                    pane->m_bActive = 1;
                    pane->m_bCarGlass = (s32)carGlass;
                    pane->m_fStep = upLen / (f32)numStepsX;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/glass", FUN_0012d420);
#endif

void CGlass_AskForObjectToBeRenderedInGlass(CEntity* entity) {
    if (NumGlassEntities < 31) {
        apGlassEntities[NumGlassEntities++] = entity;
    }
}

#ifdef NON_MATCHING
void CGlass_RenderEntity(CEntity* entity) {
    CObject* obj = (CObject*)entity;
    if (obj->m_bGlassBroken) {
        return;
    }

    CVector* camPos = (CVector*)(TheCamera + 0x30);
    f32 dx = camPos->x - entity->m_matrix.pos.x;
    f32 dy = camPos->y - entity->m_matrix.pos.y;
    f32 dz = camPos->z - entity->m_matrix.pos.z;
    f32 dist = __builtin_sqrtf(dx * dx + dy * dy + dz * dz);
    if (dist > 40.0f) {
        return;
    }

    CVector normal;
    normal.x = entity->m_matrix.up.x;
    normal.y = entity->m_matrix.up.y;
    normal.z = entity->m_matrix.up.z;
    f32 lenSq = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
    if (lenSq <= 0.0f) {
        normal.x = 1.0f;
    } else {
        f32 inv = 1.0f / __builtin_sqrtf(lenSq);
        normal.x *= inv;
        normal.y *= inv;
        normal.z *= inv;
    }
    FUN_0012e940(&normal);

    u8* colModel = *(u8**)((u8*)ms_modelInfoPtrs[entity->m_nModelIndex] + 0x14);
    if (*(u16*)(colModel + 0x32) < 2) {
        return;
    }

    u16* tris = *(u16**)(colModel + 0x4C);
    s16* verts = *(s16**)(colModel + 0x48);
    CVectorPad points[6];

    for (s32 t = 0; t < 2; t++) {
        for (s32 v = 0; v < 3; v++) {
            s16* vert = (s16*)((u8*)verts + tris[t * 4 + v]);
            points[t * 3 + v].x = (f32)vert[0] * 0.0078125f;
            points[t * 3 + v].y = (f32)vert[1] * 0.0078125f;
            points[t * 3 + v].z = (f32)vert[2] * 0.0078125f;
        }
    }

    for (s32 i = 0; i < 6; i++) {
        f32 lx = points[i].x;
        f32 ly = points[i].y;
        f32 lz = points[i].z;
        points[i].x = entity->m_matrix.right.x * lx + entity->m_matrix.up.x * ly + entity->m_matrix.at.x * lz + entity->m_matrix.pos.x;
        points[i].y = entity->m_matrix.right.y * lx + entity->m_matrix.up.y * ly + entity->m_matrix.at.y * lz + entity->m_matrix.pos.y;
        points[i].z = entity->m_matrix.right.z * lx + entity->m_matrix.up.z * ly + entity->m_matrix.at.z * lz + entity->m_matrix.pos.z;
    }

    if (obj->m_bGlassCracked) {
        u8 alpha = 255;
        if (dist > 30.0f) {
            alpha = (u8)(s32)((1.0f - (dist - 30.0f) * 0.1f) * 255.0f);
        }
        if (nReflectionIndexCount > 754 || nReflectionVertCount > 378) {
            CGlass_RenderReflectionPolys();
        }
        s32 sv = nReflectionVertCount;
        TempBufferRenderVertices[sv + 0].u = 0.0f; TempBufferRenderVertices[sv + 0].v = 0.0f;
        TempBufferRenderVertices[sv + 1].u = 8.0f; TempBufferRenderVertices[sv + 1].v = 0.0f;
        TempBufferRenderVertices[sv + 2].u = 0.0f; TempBufferRenderVertices[sv + 2].v = 8.0f;
        TempBufferRenderVertices[sv + 3].u = 8.0f; TempBufferRenderVertices[sv + 3].v = 8.0f;
        TempBufferRenderVertices[sv + 4].u = 0.0f; TempBufferRenderVertices[sv + 4].v = 8.0f;
        TempBufferRenderVertices[sv + 5].u = 8.0f; TempBufferRenderVertices[sv + 5].v = 0.0f;

        u8 c = alpha / 3;
        for (s32 i = 0; i < 6; i++) {
            TempBufferRenderVertices[sv + i].r = c;
            TempBufferRenderVertices[sv + i].g = c;
            TempBufferRenderVertices[sv + i].b = c;
            TempBufferRenderVertices[sv + i].a = c;
            TempBufferRenderVertices[sv + i].x = points[i].x;
            TempBufferRenderVertices[sv + i].y = points[i].y;
            TempBufferRenderVertices[sv + i].z = points[i].z;
        }
        s32 sidx = nReflectionIndexCount;
        TempBufferRenderIndexList[sidx + 0] = (u16)(sv - 256);
        TempBufferRenderIndexList[sidx + 1] = (u16)(sv - 255);
        TempBufferRenderIndexList[sidx + 2] = (u16)(sv - 254);
        TempBufferRenderIndexList[sidx + 3] = (u16)(sv - 253);
        TempBufferRenderIndexList[sidx + 4] = (u16)(sv - 252);
        TempBufferRenderIndexList[sidx + 5] = (u16)(sv - 251);
        TempBufferRenderIndexList[sidx + 6] = (u16)(sv - 256);
        TempBufferRenderIndexList[sidx + 7] = (u16)(sv - 254);
        TempBufferRenderIndexList[sidx + 8] = (u16)(sv - 255);
        TempBufferRenderIndexList[sidx + 9] = (u16)(sv - 253);
        TempBufferRenderIndexList[sidx + 10] = (u16)(sv - 251);
        TempBufferRenderIndexList[sidx + 11] = (u16)(sv - 252);
        nReflectionIndexCount += 12;
        nReflectionVertCount += 6;
    }

    if (nShatteredIndexCount > 1010 || nShatteredVertCount > 506) {
        CGlass_RenderShatteredPolys();
    }
    u8 refAlpha = 100;
    if (dist > 30.0f) {
        refAlpha = (u8)(s32)((1.0f - (dist - 30.0f) * 0.1f) * 100.0f);
    }
    CVector* camUp = (CVector*)(TheCamera + 0x10);
    f32 vBase = (camUp->z + camUp->z) * 0.2f;
    f32 ang = CVectorAtan2(camUp->y, camUp->x);
    if (ang < 0.0f) {
        ang += 6.2831855f;
    }
    f32 uBase = ang * 0.15915494f + (f32)(entity->m_nRandomSeed & 0xF) * 0.02f;
    f32 vEnd = vBase + 0.2f;
    f32 uEnd = uBase + 0.2f;

    s32 rv = nShatteredVertCount;
    TempBufferRenderVertices[rv + 0].u = uBase; TempBufferRenderVertices[rv + 0].v = vBase;
    TempBufferRenderVertices[rv + 1].u = uEnd;  TempBufferRenderVertices[rv + 1].v = vBase;
    TempBufferRenderVertices[rv + 2].u = uBase; TempBufferRenderVertices[rv + 2].v = vEnd;
    TempBufferRenderVertices[rv + 3].u = uEnd;  TempBufferRenderVertices[rv + 3].v = vEnd;
    TempBufferRenderVertices[rv + 4].u = uBase; TempBufferRenderVertices[rv + 4].v = vEnd;
    TempBufferRenderVertices[rv + 5].u = uEnd;  TempBufferRenderVertices[rv + 5].v = vBase;

    for (s32 i = 0; i < 6; i++) {
        TempBufferRenderVertices[rv + i].r = refAlpha;
        TempBufferRenderVertices[rv + i].g = refAlpha;
        TempBufferRenderVertices[rv + i].b = refAlpha;
        TempBufferRenderVertices[rv + i].a = refAlpha;
        TempBufferRenderVertices[rv + i].x = points[i].x;
        TempBufferRenderVertices[rv + i].y = points[i].y;
        TempBufferRenderVertices[rv + i].z = points[i].z;
    }
    s32 ridx = nShatteredIndexCount;
    TempBufferRenderIndexList[ridx + 0] = (u16)(rv - 384);
    TempBufferRenderIndexList[ridx + 1] = (u16)(rv - 383);
    TempBufferRenderIndexList[ridx + 2] = (u16)(rv - 382);
    TempBufferRenderIndexList[ridx + 3] = (u16)(rv - 381);
    TempBufferRenderIndexList[ridx + 4] = (u16)(rv - 380);
    TempBufferRenderIndexList[ridx + 5] = (u16)(rv - 379);
    TempBufferRenderIndexList[ridx + 6] = (u16)(rv - 384);
    TempBufferRenderIndexList[ridx + 7] = (u16)(rv - 382);
    TempBufferRenderIndexList[ridx + 8] = (u16)(rv - 383);
    TempBufferRenderIndexList[ridx + 9] = (u16)(rv - 381);
    TempBufferRenderIndexList[ridx + 10] = (u16)(rv - 379);
    TempBufferRenderIndexList[ridx + 11] = (u16)(rv - 380);
    nShatteredIndexCount += 12;
    nShatteredVertCount += 6;
}
#else
INCLUDE_ASM("asm/nonmatchings/glass", FUN_0012ddc8);
#endif

static inline CVectorPad GetCameraForward(void) {
    return *(CVectorPad*)(TheCamera + 0x10);
}

#ifdef NON_MATCHING
s32 FUN_0012e940(CVector* normal) {
    f32 fwdDir = 2.0f * DotProduct(*(CVectorPad*)normal, GetCameraForward());
    f32 fwdDot = DotProduct(GetCameraForward() - fwdDir * *(CVectorPad*)normal, CVectorPad(0.57f, 0.57f, -0.57f));
    f32 l2 = fwdDot * fwdDot;
    return (s32)(l2 * l2 * l2 * 235.0f + 20.0f) & 0xFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/glass", FUN_0012e940);
#endif

#ifdef NON_MATCHING
void CGlass_RenderHiDetail(void) {
    if (nHiDetailVertCount != 0) {
        RwRenderStateSet(8, 2);
        RwRenderStateSet(9, 2);
        RwRenderStateSet(1, *gpShadowExplosionTex);
        if (RwIm3DTransform(TempBufferRenderVertices, nHiDetailVertCount, 0, 1)) {
            RwIm3DRenderIndexedPrimitive(3, TempBufferRenderIndexList, nHiDetailIndexCount);
            RwIm3DEnd();
        }
        nHiDetailIndexCount = 0;
        nHiDetailVertCount = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/glass", FUN_0012ea80);
#endif

void CGlass_RenderReflectionPolys(void) {
    if (nReflectionVertCount != 256) {
        RwRenderStateSet(1, D_004FE7A8);
        RwRenderStateSet(8, 5);
        RwRenderStateSet(9, 6);
        if (RwIm3DTransform(D_0070AE50, nReflectionVertCount - 256, 0, 1)) {
            RwIm3DRenderIndexedPrimitive(3, D_0070CA50, nReflectionIndexCount - 512);
            RwIm3DEnd();
        }
        nReflectionVertCount = 256;
        nReflectionIndexCount = 512;
    }
}

void CGlass_RenderShatteredPolys(void) {
    if (nShatteredVertCount != 384) {
        RwRenderStateSet(1, *pHeadlightShadowTexture);
        RwRenderStateSet(8, 5);
        RwRenderStateSet(9, 6);
        if (RwIm3DTransform(D_0070BA50, nShatteredVertCount - 384, 0, 1)) {
            RwIm3DRenderIndexedPrimitive(3, D_0070CC50, nShatteredIndexCount - 768);
            RwIm3DEnd();
        }
        nShatteredVertCount = 384;
        nShatteredIndexCount = 768;
    }
}

#ifdef NON_MATCHING
void CGlass_WindowRespondsToCollision(f32 amount, CEntity* entity, CVector* speed, CVectorPad* point, s32 explosion) {
    CObject* obj = (CObject*)entity;
    if (obj->m_bGlassBroken) {
        return;
    }
    obj->m_bGlassBroken = 1;

    u8* colModel = *(u8**)((u8*)ms_modelInfoPtrs[entity->m_nModelIndex] + 0x14);
    if (*(s16*)(colModel + 0x32) == 2) {
        s16* verts = *(s16**)(colModel + 0x48);
        f32 minX = 1e9f, minY = 1e9f, minZ = 1e9f;
        f32 maxX = -1e9f, maxY = -1e9f, maxZ = -1e9f;
        for (s32 i = 0; i < 4; i++) {
            f32 vx = (f32)verts[i * 3 + 0] * 0.0078125f;
            f32 vy = (f32)verts[i * 3 + 1] * 0.0078125f;
            f32 vz = (f32)verts[i * 3 + 2] * 0.0078125f;
            if (vx < minX) minX = vx;
            if (vx > maxX) maxX = vx;
            if (vy < minY) minY = vy;
            if (vy > maxY) maxY = vy;
            if (vz < minZ) minZ = vz;
            if (vz > maxZ) maxZ = vz;
        }
        CVector pMin, pMax;
        pMin.x = entity->m_matrix.right.x * minX + entity->m_matrix.up.x * minY + entity->m_matrix.at.x * minZ + entity->m_matrix.pos.x;
        pMin.y = entity->m_matrix.right.y * minX + entity->m_matrix.up.y * minY + entity->m_matrix.at.y * minZ + entity->m_matrix.pos.y;
        pMin.z = entity->m_matrix.right.z * minX + entity->m_matrix.up.z * minY + entity->m_matrix.at.z * minZ + entity->m_matrix.pos.z;

        pMax.x = entity->m_matrix.right.x * maxX + entity->m_matrix.up.x * maxY + entity->m_matrix.at.x * minZ + entity->m_matrix.pos.x;
        pMax.y = entity->m_matrix.right.y * maxX + entity->m_matrix.up.y * maxY + entity->m_matrix.at.y * minZ + entity->m_matrix.pos.y;
        pMax.z = entity->m_matrix.right.z * maxX + entity->m_matrix.up.z * maxY + entity->m_matrix.at.z * minZ + entity->m_matrix.pos.z;

        CVector up, right;
        up.x = 0.0f; up.y = 0.0f; up.z = maxZ - minZ;
        right.x = pMax.x - pMin.x;
        right.y = pMax.y - pMin.y;
        right.z = pMax.z - pMin.z;

        CVector spd = *speed;
        CVector ctr;
        ctr.x = point->x; ctr.y = point->y; ctr.z = point->z;

        if (amount > 300.0f) {
            PlayOneShotScriptObject(0x4D, &entity->m_matrix.pos, 0);
            CGlass_GeneratePanesForWindow(0.1f, 0, &pMin, &up, &right, &spd, &ctr, obj->m_bGlassCracked, explosion, 1, 0);
        } else {
            PlayOneShotScriptObject(0x4E, &entity->m_matrix.pos, 0);
            CGlass_GeneratePanesForWindow(0.1f, 1, &pMin, &up, &right, &spd, &ctr, obj->m_bGlassCracked, explosion, 1, 0);
        }
    }
    entity->m_bFlag9 = 0;
    entity->m_bUsesCollision = 0;
    obj->m_bHasBeenDamaged = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/glass", FUN_0012ec90);
#endif

#ifdef NON_MATCHING
void CGlass_WindowRespondsToSoftCollision(f32 amount, CEntity* entity) {
    if (entity->m_bFlag9 && amount > 50.0f) {
        CObject* obj = (CObject*)entity;
        if (!obj->m_bGlassBroken) {
            PlayOneShotScriptObject(0x4F, &entity->m_matrix.pos, 0);
            obj->m_bGlassBroken = 1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/glass", FUN_0012f248);
#endif

#ifdef NON_MATCHING
void CGlass_WasGlassHitByBullet(CEntity* entity, CVectorPad* point) {
    CBaseModelInfo* mi = (entity->m_nModelIndex < (s32)ms_numModelInfos)
        ? (CBaseModelInfo*)ms_modelInfoPtrs[entity->m_nModelIndex]
        : NULL;
    bool isGlass = false;
    if (mi->m_type == 1 || mi->m_type == 3) {
        u16 flags = *(u16*)((u8*)mi + 0x3A);
        if ((flags & 0x2000) || (flags & 0x4000)) {
            isGlass = true;
        }
    }
    if (isGlass && entity->m_bFlag9) {
        CObject* obj = (CObject*)entity;
        if (!obj->m_bGlassBroken) {
            PlayOneShotScriptObject(0x4F, &entity->m_matrix.pos, 0);
            obj->m_bGlassBroken = 1;
            CVector speed;
            speed.x = 0.0f;
            speed.y = 0.0f;
            speed.z = 0.0f;
            CVectorPad pt = *point;
            CGlass_WindowRespondsToCollision(0.0f, entity, &speed, &pt, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/glass", FUN_0012f2e0);
#endif

#ifdef NON_MATCHING
void CGlass_WindowRespondsToExplosion(CEntity* entity, CVector* point) {
    if (entity->m_bFlag9) {
        CVectorPad pos = entity->m_matrix.pos;
        CVector diff;
        diff.x = pos.x - point->x;
        diff.y = pos.y - point->y;
        diff.z = pos.z - point->z;
        f32 dist = __builtin_sqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (dist < 10.0f) {
            f32 scale = 0.3f / dist;
            diff.x *= scale;
            diff.y *= scale;
            diff.z *= scale;
            CGlass_WindowRespondsToCollision(10000.0f, entity, &diff, &pos, 1);
        } else if (dist < 30.0f) {
            ((CObject*)entity)->m_bGlassBroken = 1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/glass", FUN_0012f420);
#endif

#ifdef NON_MATCHING
void CGlass_ShatterVehicleGlass(CEntity* vehicle) {
    u8* colModel = *(u8**)((u8*)ms_modelInfoPtrs[vehicle->m_nModelIndex] + 0x14);
    s32 numTris = *(u16*)(colModel + 0x32);
    if (numTris < 2) {
        return;
    }

    u8* tris = *(u8**)(colModel + 0x4C);
    u16* firstTri = NULL;
    u16* secondTri = NULL;
    s32 firstIdx = -1;
    for (s32 i = 0; i < numTris; i++) {
        u16* tri = (u16*)(tris + i * 8);
        if (*(u8*)(tri + 3) == 7) {
            if (firstTri == NULL) {
                firstTri = tri;
                firstIdx = i;
            } else {
                secondTri = tri;
                break;
            }
        }
    }
    if (secondTri == NULL) {
        return;
    }

    s16* plane = (s16*)(*(u8**)(colModel + 0x50) + firstIdx * 10);
    f32 lnx = (f32)plane[0] * 0.00024414062f;
    f32 lny = (f32)plane[1] * 0.00024414062f;
    f32 lnz = (f32)plane[2] * 0.00024414062f;

    CVector normal;
    normal.x = vehicle->m_matrix.right.x * lnx + vehicle->m_matrix.up.x * lny + vehicle->m_matrix.at.x * lnz;
    normal.y = vehicle->m_matrix.right.y * lnx + vehicle->m_matrix.up.y * lny + vehicle->m_matrix.at.y * lnz;
    normal.z = vehicle->m_matrix.right.z * lnx + vehicle->m_matrix.up.z * lny + vehicle->m_matrix.at.z * lnz;

    CVector right;
    right.x = vehicle->m_matrix.right.y * normal.z - vehicle->m_matrix.right.z * normal.y;
    right.y = -vehicle->m_matrix.right.x * normal.z + vehicle->m_matrix.right.z * normal.x;
    right.z = vehicle->m_matrix.right.x * normal.y - vehicle->m_matrix.right.y * normal.x;
    f32 rLenSq = right.x * right.x + right.y * right.y + right.z * right.z;
    if (rLenSq <= 0.0f) {
        right.x = 1.0f;
    } else {
        f32 inv = 1.0f / __builtin_sqrtf(rLenSq);
        right.x *= inv;
        right.y *= inv;
        right.z *= inv;
    }

    CVector up;
    up.x = normal.y * vehicle->m_matrix.at.z - normal.z * vehicle->m_matrix.at.y;
    up.y = -normal.x * vehicle->m_matrix.at.z + normal.z * vehicle->m_matrix.at.x;
    up.z = normal.x * vehicle->m_matrix.at.y - normal.y * vehicle->m_matrix.at.x;
    f32 uLenSq = up.x * up.x + up.y * up.y + up.z * up.z;
    if (uLenSq <= 0.0f) {
        up.x = 1.0f;
    } else {
        f32 inv = 1.0f / __builtin_sqrtf(uLenSq);
        up.x *= inv;
        up.y *= inv;
        up.z *= inv;
    }

    s16* verts = *(s16**)(colModel + 0x48);
    CVector worldPts[6];
    for (s32 t = 0; t < 2; t++) {
        u16* tri = (t == 0) ? firstTri : secondTri;
        for (s32 v = 0; v < 3; v++) {
            s16* vert = (s16*)((u8*)verts + tri[v]);
            f32 lx = (f32)vert[0] * 0.0078125f;
            f32 ly = (f32)vert[1] * 0.0078125f;
            f32 lz = (f32)vert[2] * 0.0078125f;
            worldPts[t * 3 + v].x = vehicle->m_matrix.right.x * lx + vehicle->m_matrix.up.x * ly + vehicle->m_matrix.at.x * lz + vehicle->m_matrix.pos.x;
            worldPts[t * 3 + v].y = vehicle->m_matrix.right.y * lx + vehicle->m_matrix.up.y * ly + vehicle->m_matrix.at.y * lz + vehicle->m_matrix.pos.y;
            worldPts[t * 3 + v].z = vehicle->m_matrix.right.z * lx + vehicle->m_matrix.up.z * ly + vehicle->m_matrix.at.z * lz + vehicle->m_matrix.pos.z;
        }
    }

    f32 projR[6], projU[6];
    for (s32 i = 0; i < 6; i++) {
        projR[i] = worldPts[i].x * right.x + worldPts[i].y * right.y + worldPts[i].z * right.z;
        projU[i] = worldPts[i].x * up.x + worldPts[i].y * up.y + worldPts[i].z * up.z;
    }

    f32 minSum = projR[0] + projU[0];
    f32 maxR = projR[0];
    f32 maxU = projU[0];
    s32 minIdx = 0;
    for (s32 i = 1; i < 6; i++) {
        if (projR[i] + projU[i] < minSum) {
            minSum = projR[i] + projU[i];
            minIdx = i;
        }
        if (projR[i] > maxR) maxR = projR[i];
        if (projU[i] > maxU) maxU = projU[i];
    }

    f32 lenR = maxR - projR[minIdx];
    f32 lenU = maxU - projU[minIdx];
    CVector pos = worldPts[minIdx];
    CVector vecR, vecU, center, spd;
    vecR.x = right.x * lenR; vecR.y = right.y * lenR; vecR.z = right.z * lenR;
    vecU.x = up.x * lenU;    vecU.y = up.y * lenU;    vecU.z = up.z * lenU;
    center.x = pos.x + vecR.x * 0.5f + vecU.x * 0.5f;
    center.y = pos.y + vecR.y * 0.5f + vecU.y * 0.5f;
    center.z = pos.z + vecR.z * 0.5f + vecU.z * 0.5f;
    spd = *(CVector*)((u8*)vehicle + 0x140);

    CGlass_GeneratePanesForWindow(0.1f, 2, &pos, &vecR, &vecU, &spd, &center, 0, 0, 2, 1);
    PlayOneShotScriptObject(0x4D, &vehicle->m_matrix.pos, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/glass", FUN_0012f570);
#endif

INCLUDE_ASM("asm/nonmatchings/glass", func_00130278);

#ifdef NON_MATCHING
u32 CGlass_HasGlassBeenShatteredAtCoors(f32 x, f32 y, f32 z) {
    s32 startX = (s32)((x - 30.0f) * 0.0125f + 30.0f);
    s32 startY = (s32)((y - 30.0f) * 0.0125f + 25.0f);
    s32 endX = (s32)((x + 30.0f) * 0.0125f + 30.0f);
    s32 endY = (s32)((y + 30.0f) * 0.0125f + 25.0f);
    if (endX > 49) endX = 49;
    if (startY > 49) startY = 49;
    if (startX > 49) startX = 49;
    if (endY > 49) endY = 49;
    if (startX < 0) startX = 0;
    if (startY < 0) startY = 0;
    if (endX < 0) endX = 0;
    if (endY < 0) endY = 0;
    if (startX < 1) startX = 0;
    if (startY < 1) startY = 0;
    if (endX > 49) endX = 49;
    if (endY > 49) endY = 49;

    f32 dist = 20.0f;
    CEntity* entity = NULL;
    if (ms_nCurrentScanCode < 0xFFFF) {
        ms_nCurrentScanCode++;
    } else {
        CWorld_ClearScanCodes();
        ms_nCurrentScanCode = 1;
    }
    for (s32 sy = startY; sy <= endY; sy++) {
        for (s32 sx = startX; sx <= endX; sx++) {
            u8* sector = (u8*)CWorld_GetSector(sx, sy);
            CGlass_FindNearestGlassInList(x, y, z, (CPtrNodeDoubleLink**)(sector + 0x0C), &dist, &entity);
            CGlass_FindNearestGlassInList(x, y, z, (CPtrNodeDoubleLink**)(sector + 0x30), &dist, &entity);
        }
    }
    if (entity == NULL) {
        return 0;
    }
    if (entity->m_nFlags1_3 == 6) {
        return 0;
    }
    return ((CObject*)entity)->m_bGlassBroken;
}
#else
INCLUDE_ASM("asm/nonmatchings/glass", FUN_00130280);
#endif

#ifdef NON_MATCHING
void CGlass_FindNearestGlassInList(f32 x, f32 y, f32 z, CPtrNodeDoubleLink** list, f32* dist, CEntity** entity) {
    CPtrNodeDoubleLink* node = *list;
    while (node != NULL) {
        CEntity* ent = (CEntity*)node->pItem;
        node = node->pPrev;
        CBaseModelInfo* mi = (ent->m_nModelIndex < (s32)ms_numModelInfos)
            ? (CBaseModelInfo*)ms_modelInfoPtrs[ent->m_nModelIndex]
            : NULL;
        bool isGlass = false;
        if (mi->m_type == 1 || mi->m_type == 3) {
            u16 flags = *(u16*)((u8*)mi + 0x3A);
            if ((flags & 0x2000) || (flags & 0x4000)) {
                isGlass = true;
            }
        }
        if (isGlass && ent->m_n54 != (s16)ms_nCurrentScanCode) {
            ent->m_n54 = (s16)ms_nCurrentScanCode;
            f32 dx = x - ent->m_matrix.pos.x;
            f32 dy = y - ent->m_matrix.pos.y;
            f32 dz = z - ent->m_matrix.pos.z;
            f32 d = __builtin_sqrtf(dx * dx + dy * dy + dz * dz);
            if (d < *dist) {
                *dist = d;
                *entity = ent;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/glass", FUN_001304f0);
#endif

#ifdef NON_MATCHING
void CGlass_BreakGlassInRadius(f32 radius, CVectorPad* pos) {
    if (D_004819E4 + 1000 > m_snTimeInMilliseconds) {
        return;
    }

    struct CPoolStub {
        u8* m_pObjects;
        u8* m_pFlags;
        s32 m_nSize;
    };
    CPoolStub* pool = (CPoolStub*)ms_pObjectPool;
    for (s32 i = pool->m_nSize - 1; i >= 0; i--) {
        if (pool->m_pFlags[i] & 0x80) {
            continue;
        }
        CObject* obj = (CObject*)(pool->m_pObjects + i * 0x220);
        CBaseModelInfo* mi = (obj->m_nModelIndex < (s32)ms_numModelInfos)
            ? (CBaseModelInfo*)ms_modelInfoPtrs[obj->m_nModelIndex]
            : NULL;
        bool isGlass = false;
        if (mi->m_type == 1 || mi->m_type == 3) {
            u16 flags = *(u16*)((u8*)mi + 0x3A);
            if ((flags & 0x2000) || (flags & 0x4000)) {
                isGlass = true;
            }
        }
        if (!isGlass || !obj->m_bFlag9) {
            continue;
        }
        u8* colModel = *(u8**)((u8*)ms_modelInfoPtrs[obj->m_nModelIndex] + 0x14);
        u16 numTris = *(u16*)(colModel + 0x32);
        if (numTris < 2) {
            continue;
        }
        CVector diff;
        diff.x = pos->x - obj->m_matrix.pos.x;
        diff.y = pos->y - obj->m_matrix.pos.y;
        diff.z = pos->z - obj->m_matrix.pos.z;
        struct {
            CVector center;
            f32 radius;
        } sph;
        sph.center.x = diff.x * obj->m_matrix.right.x + diff.y * obj->m_matrix.right.y + diff.z * obj->m_matrix.right.z;
        sph.center.y = diff.x * obj->m_matrix.up.x + diff.y * obj->m_matrix.up.y + diff.z * obj->m_matrix.up.z;
        sph.center.z = diff.x * obj->m_matrix.at.x + diff.y * obj->m_matrix.at.y + diff.z * obj->m_matrix.at.z;
        sph.radius = radius;

        FUN_00128db0(colModel);
        bool hit = false;
        for (s32 t = 0; t < (s32)numTris; t++) {
            if (CCollision_TestSphereTriangle(&sph, *(void**)(colModel + 0x48), *(u8**)(colModel + 0x4C) + t * 8, *(u8**)(colModel + 0x50) + t * 10)) {
                hit = true;
            }
        }
        if (hit) {
            D_004819E4 = m_snTimeInMilliseconds;
            if (!obj->m_bGlassBroken) {
                PlayOneShotScriptObject(0x4F, &obj->m_matrix.pos, 0);
                obj->m_bGlassBroken = 1;
            } else {
                s16* verts = *(s16**)(colModel + 0x48);
                f32 minX = 1e9f, minY = 1e9f, minZ = 1e9f;
                f32 maxX = -1e9f, maxY = -1e9f, maxZ = -1e9f;
                for (s32 v = 0; v < 4; v++) {
                    f32 vx = (f32)verts[v * 3 + 0] * 0.0078125f;
                    f32 vy = (f32)verts[v * 3 + 1] * 0.0078125f;
                    f32 vz = (f32)verts[v * 3 + 2] * 0.0078125f;
                    if (vx < minX) minX = vx;
                    if (vx > maxX) maxX = vx;
                    if (vy < minY) minY = vy;
                    if (vy > maxY) maxY = vy;
                    if (vz < minZ) minZ = vz;
                    if (vz > maxZ) maxZ = vz;
                }
                CVector pMin, pMax;
                pMin.x = obj->m_matrix.right.x * minX + obj->m_matrix.up.x * minY + obj->m_matrix.at.x * minZ + obj->m_matrix.pos.x;
                pMin.y = obj->m_matrix.right.y * minX + obj->m_matrix.up.y * minY + obj->m_matrix.at.y * minZ + obj->m_matrix.pos.y;
                pMin.z = obj->m_matrix.right.z * minX + obj->m_matrix.up.z * minY + obj->m_matrix.at.z * minZ + obj->m_matrix.pos.z;

                pMax.x = obj->m_matrix.right.x * maxX + obj->m_matrix.up.x * maxY + obj->m_matrix.at.x * minZ + obj->m_matrix.pos.x;
                pMax.y = obj->m_matrix.right.y * maxX + obj->m_matrix.up.y * maxY + obj->m_matrix.at.y * minZ + obj->m_matrix.pos.y;
                pMax.z = obj->m_matrix.right.z * maxX + obj->m_matrix.up.z * maxY + obj->m_matrix.at.z * minZ + obj->m_matrix.pos.z;

                PlayOneShotScriptObject(0x4E, &obj->m_matrix.pos, 0);
                CVector up, right, spd, ctr;
                up.x = 0.0f; up.y = 0.0f; up.z = maxZ - minZ;
                right.x = pMax.x - pMin.x;
                right.y = pMax.y - pMin.y;
                right.z = pMax.z - pMin.z;
                spd.x = 0.0f; spd.y = 0.0f; spd.z = 0.0f;
                ctr.x = pos->x; ctr.y = pos->y; ctr.z = pos->z;
                CGlass_GeneratePanesForWindow(0.1f, 1, &pMin, &up, &right, &spd, &ctr, obj->m_bGlassCracked, 0, 1, 0);
                obj->m_bFlag9 = 0;
                obj->m_bUsesCollision = 0;
                obj->m_bHasBeenDamaged = 1;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/glass", FUN_001305f8);
#endif

void FUN_00130d58(s32 a0, s32 a1) {
    if (a1 == 0xFFFF && a0 != 0) {
        CFallingGlassPane* p = aGlassPanes;
        s32 i = 44;
        do {
            i--;
            p->m_pMatrix = NULL;
            p->m_bOwnsMatrix = 0;
            p++;
        } while (i != -1);
    }
}

void FUN_00130da8(void) {
    FUN_00130d58(1, 0xFFFF);
}
