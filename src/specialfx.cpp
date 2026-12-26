#include "common.h"
#include "CMatrix.h"
#include "CPlaceable.h"
#include "CVector.h"
#include "C3dMarkers.h"
#include <math.h>

struct CBulletTrace {
    CVectorPad m_vecStartPos; // 0x00
    CVectorPad m_vecEndPos;   // 0x10
    u32 m_nCreationTime;      // 0x20
    u32 m_nLifeTime;          // 0x24
    f32 m_fThickness;         // 0x28
    u8 m_nVisibility;         // 0x2C
    u8 m_bInUse;              // 0x2D
    u8 m_pad2E[2];            // 0x2E
}; // 0x30 bytes

struct CMuzzleFlash {
    CVectorPad m_vecPos; // 0x00
    CVectorPad m_vecDir; // 0x10
    u8 m_nType;          // 0x20
    u8 m_pad21[15];      // 0x21
}; // 0x30 bytes

struct CBrightLight {
    CVectorPad m_vecPosition; // 0x00
    CVectorPad m_vecRight;    // 0x10
    CVectorPad m_vecUp;       // 0x20
    CVectorPad m_vecAt;       // 0x30
    f32 m_fDistanceToCamera;  // 0x40
    u8 m_nType;               // 0x44
    u8 m_nRed;                // 0x45
    u8 m_nGreen;              // 0x46
    u8 m_nBlue;               // 0x47
    u8 m_pad48[8];            // 0x48
}; // 0x50 bytes

struct CShinyText {
    CVectorPad m_verts[4];    // 0x00
    f32 m_uv[8];              // 0x40
    f32 m_fDistanceToCamera;  // 0x60
    u8 m_nType;               // 0x64
    u8 m_red;                 // 0x65
    u8 m_green;               // 0x66
    u8 m_blue;                // 0x67
    u8 m_pad68[8];            // 0x68
}; // 0x70 bytes

struct CMoneyMessage {
    u32 m_nTimeRegistered;    // 0x00
    u8 m_pad04[12];           // 0x04
    CVectorPad m_vecPosition; // 0x10
    u16 m_aText[16];          // 0x20
    u8 m_r;                   // 0x40
    u8 m_g;                   // 0x41
    u8 m_b;                   // 0x42
    u8 m_pad43;               // 0x43
    f32 m_fSize;              // 0x44
    f32 m_fOpacity;           // 0x48
    u32 m_pad4C;              // 0x4C
}; // 0x50 bytes

extern "C" {
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern s32 D_004CD15C;
    extern void** D_004CD160;
    extern s32 D_004CD164;
    extern f32 ms_fTimeScale __asm__("D_004CD168");

    extern u8 D_00481CC0;
    extern u32* D_00481CC4;
    extern u32 D_00481CC8;
    extern u32* D_00481CCC;
    extern u32 D_00481CD0;
    extern u8 D_00481CD4;
    extern u8 gDrunkEffectIntensity __asm__("D_00481CD8");
    extern f32 D_00481CDC;
    extern f32 D_00481CE0;
    extern f32 D_00481CE4;
    extern u32 D_00481CE8;
    extern u32 D_00481CEC;
    extern f32 D_00481CF0;
    extern s32 CWeapon_PhotographFrameCounter __asm__("D_00481CF4");
    extern u8 CWeapon_bPhotographHasBeenTaken __asm__("D_00481CF8");
    extern u8 D_00481D64;
    extern f32 D_00481D68[6];
    extern f32 D_00481D80[6];
    extern u16 D_00481D98[12];
    extern f32 D_00481DB0[8];
    extern f32 D_00481DD0[8];
    extern f32 D_00481DF0[8];
    extern f32 D_00481E10[8];
    extern f32 D_00481E30[8];
    extern f32 D_00481E50[8];
    extern f32 D_00481E70[8];
    extern f32 D_00481E90[8];
    extern f32 D_00481EB0[8];
    extern f32 D_00481ED0[8];
    extern f32 D_00481EF0[8];
    extern f32 D_00481F10[8];
    extern u16 D_00481F30[36];
    extern f32 D_00481F78[6];
    extern f32 D_00481F90[6];
    extern u32* gpWalkDontTex __asm__("D_0048919C");
    extern u16 D_004A0C90[12];
    extern void* D_00481D60;
    extern u32 D_00488784;
    extern u8* gTimeCycle __asm__("D_00486838");
    extern u8 DMAudio[] __asm__("D_00520D60");
    extern u8 GsState[] __asm__("D_006EDCA0");
    extern u8 TheCamera[] __asm__("D_006F44D0");
    extern f32 TheCamera_LODDistMultiplier __asm__("D_006F4CAC");
    extern s32 D_006F50A8;
    extern s32 D_006F50AC;
    extern s32 D_006F50B0;
    extern s32 D_006F50D0;

    extern CPlaceable D_004DE2E0;
    extern u8 D_004DE330;
    extern CBulletTrace D_004DE350[16];
    extern CMuzzleFlash D_004DE650[8];
    extern CBrightLight D_004DE9D0[32];
    extern CShinyText D_004DF3D0[32];
    extern CMoneyMessage D_004E13D0[16];
    extern u16 D_004E19C0[16];

    extern RwIm3DVertexStub TempBufferRenderVertices[] __asm__("D_00709650");
    extern u16 TempBufferRenderIndexList[] __asm__("D_0070C650");
    extern s32 TempBufferIndicesStored __asm__("D_0070CE50");
    extern s32 TempBufferVerticesStored __asm__("D_0070CE54");

    extern const char D_004A0BF8[]; // "particle"
    extern const char D_004A0C08[]; // "smoketrail"
    extern const char D_004A0C70[]; // "muzzleflash"
    extern const char D_004A0C80[]; // "muzzleflashback"

    void RwRenderStateSet(s32 state, u32 val) __asm__("FUN_00175198");
    void WorldSectors_SetRenderFlag10(s32 val) __asm__("FUN_0023e720");
    s32 RwIm3DTransform(void* verts, s32 numVerts, u32 ltm, s32 flags) __asm__("FUN_002fbfa8");
    void RwIm3DRenderIndexedPrimitive(s32 primType, void* indices, s32 numIndices) __asm__("FUN_002fc2e8");
    void RwIm3DEnd(void) __asm__("FUN_002fc1f0");
    void CTxdStore_PushCurrentTxd(void) __asm__("FUN_003a5b40");
    s32 CTxdStore_FindTxdSlot(const char* name) __asm__("FUN_003a5830");
    void CTxdStore_SetCurrentTxd(s32 slot) __asm__("FUN_003a5ad8");
    void CTxdStore_PopCurrentTxd(void) __asm__("FUN_003a5b68");
    void* RwTextureRead(const char* name, const char* mask) __asm__("FUN_00346c80");
    void FUN_0017c430(void);
    void FUN_0017c4f0(void);
    void Init2DRenderState(void) __asm__("FUN_0019b118");
    void FUN_0032fd78(void);
    void FUN_00330188(void);
    void AsciiToUnicode(const void* src, u16* dst) __asm__("FUN_001a7660");
    void DestroyRwMatrix(void* mat) __asm__("FUN_002c04c8");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    s64 Mul64(u32 a, s32 b) __asm__("FUN_00443bc8");
    u32 FloatToInt(f32 val) __asm__("FUN_0030c984");
    u8* FindPlayerPed(void) __asm__("FUN_0024a430");
    u8* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
    CVectorPad* FindPlayerCentreOfWorldForPlayer(s32 player) __asm__("FUN_0024a458");
    void PlayFrontEndSound(void* audio, s32 sound, u32 vol) __asm__("FUN_002fa808");
    void FUN_00317d48(f32 x, f32 y, void* tex);
    s32 CSprite_CalcScreenCoors(CVectorPad* pos, CVector* outScreen, f32* outW, f32* outH, s32 flag) __asm__("FUN_0039fc48");
    void Font_SetStyle(s32) __asm__("FUN_003f4000");
    void Font_Reset(void) __asm__("FUN_003f3c30");
    void Font_SetJustify(s32) __asm__("FUN_003f41e0");
    void RGBA_Make(void* rgba, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_00470e40");
    void Font_SetColor(void* rgba) __asm__("FUN_003f4020");
    void Font_PrintString(u16* text, f32 x, f32 y) __asm__("FUN_003f3d10");
    void RpClumpForAllAtomics(void* clump, void* cb, void* data) __asm__("FUN_002c01f8");
    void* FUN_0039e3f8(void* atomic, s32);
    void* RwFrameCreate(void) __asm__("FUN_001b46b0");
    void FUN_0039fb38(void* atomic, void* frame);
    void WaterLevel_SetRenderCallback(void* atomic, s32) __asm__("FUN_0036ebd8");
    void FUN_0039fae8(void* atomic);
    void FUN_001b4a10(void* frame);
    void FUN_0042c0b8(void* mat, void* rgba);
    void RwFrameUpdateObjects(void* frame) __asm__("FUN_001b4688");
    void SetBrightMarkerColours(f32 brightness) __asm__("FUN_001a6df0");
    void RestoreWorldLights(void) __asm__("FUN_001a6ed0");
    void AtomicDefaultRenderCallBack(void* atomic) __asm__("FUN_0039ec18");
    void CCoronas_RegisterCorona(f32 size, f32 farClip, s32, f32, void* id, u8 r, u8 g, u8 b, s32, CVectorPad* pos, s32, s32) __asm__("FUN_0027dd10");
    void ActivateDirectional(void) __asm__("FUN_001a6f60");
    void* RwFrameGetLTM(void* frame) __asm__("FUN_001b50b0");
    void atexit(void (*fn)(void)) __asm__("FUN_00460530");
    void SetRGBA(void* rgba, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_003287d8");
    void CSprite2d_003e00a8(f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4, void* rgba) __asm__("FUN_003e00a8");
    void CRect_Init(f32 left, f32 top, f32 right, f32 bottom, void* rect) __asm__("FUN_002bf1d8");
    void CSprite2d_DrawRect(void* rect, void* rgba, s32) __asm__("FUN_003e0b10");
    void CPed_ResetAimState(void* ped) __asm__("FUN_001d1930");
    void FUN_004732f8(void* vert, u32 col);
    void FUN_00473318(f32 x, f32 y, f32 z, void* vert);
    s32 IsPosInCurrentZone(CVectorPad* pos) __asm__("FUN_0010d458");
    f32 CWorld_FindGroundZFor3DCoord(f32 x, f32 y, f32 z, s32) __asm__("FUN_001967f8");
    u32 func_0016B9A8(u32 value, u32* out);

    void FUN_00166ae0(void);
    void FUN_00166c68(void);
    void FUN_00166ca0(void);
    void FUN_00167610(void);
    void FUN_00167650(void);
    void FUN_00167d78(u8 intensity);
    void FUN_00167ea0(void);
    void FUN_00167ed0(CVectorPad* start, CVectorPad* end, s32 weaponType, void* shooter);
    void FUN_001680c8(f32 thickness, CVectorPad* start, CVectorPad* end, u32 lifeTime, u8 visibility);
    void FUN_00168518(void);
    void FUN_00168f70(void);
    void FUN_00168fc8(CBulletTrace* trace);
    void FUN_00168ff8(void);
    void FUN_00169080(void);
    void FUN_00169098(CVectorPad* pos, CVectorPad* dir, u8 type);
    void FUN_00169140(void);
    void FUN_00169148(void);
    void FUN_001692e0(f32 scale1, f32 scale2, s32 idx);
    void FUN_00169c90(void);
    void FUN_00169cc0(void);
    void FUN_00169d18(void);
    void FUN_00169e48(u32 id, u8 r, u8 g, u8 b, u8 a, CVectorPad* p1, CVectorPad* p2);
    void FUN_00169f88(CRegisteredMotionBlurStreak* streak);
    void FUN_0016a048(CRegisteredMotionBlurStreak* streak);
    void FUN_0016a250(void);
    void FUN_0016a260(void);
    void FUN_0016af20(void);
    void CBrightLights_RegisterOne(CVectorPad* pos, CVectorPad* right, CVectorPad* up, CVectorPad* at, u8 type, u8 r, u8 g, u8 b) __asm__("FUN_0016af98");
    void FUN_0016b130(void);
    void FUN_0016b140(void);
    void FUN_0016b5e8(void);
    void FUN_0016b660(CMoneyMessage* msg);
    void FUN_0016b800(void);
    void FUN_0016b830(void);
    void FUN_0016b888(f32 size, f32 opacity, CVectorPad* pos, const void* text, u8 r, u8 g, u8 b);
    s32 FUN_0016b9b8(f32 size, f32 pulseFraction, C3dMarker* marker, u32 id, u16 type, u8 r, u8 g, u8 b, u8 a, u16 pulsePeriod, s16 rotateRate);
    void FUN_0016bbe0(C3dMarker* marker);
    void FUN_0016bc58(C3dMarker* marker);
    void CSpecialFX_Init(void** clumpArray) __asm__("FUN_0016bf08");
    void FUN_0016bfc8(void);
    void FUN_0016c020(void);
    C3dMarker* FUN_0016c4b0(f32 size, f32 pulseFraction, f32 brightness, u32 id, u16 type, CVectorPad* pos, u8 r, u8 g, u8 b, u8 a, u16 pulsePeriod, s16 rotateRate, CVectorPad* dir, u8 forcePos, u8 active);
    C3dMarker* FUN_0016eb38(f32 size, f32 pulseFraction, u32 id, u16 type, CVectorPad* pos, u8 r, u8 g, u8 b, u8 a, u16 pulsePeriod);
    C3dMarker* FUN_0016ec68(u32 oldId, u32 newId, u8 forcePos, u8 active);
    void FUN_0016ed30(s32 initialize_p, s32 priority);
    void FUN_0016eea0(void);
}

#ifdef NON_MATCHING
extern "C" void FUN_00166ae0(void) {
    FUN_00167ea0();
    FUN_00168ff8();

    TraceVertices[0].u = 0.0f;
    TraceVertices[0].v = 0.0f;
    TraceVertices[1].u = 1.0f;
    TraceVertices[1].v = 0.0f;
    TraceVertices[2].u = 1.0f;
    TraceVertices[2].v = 0.0f;
    TraceVertices[3].u = 1.0f;
    TraceVertices[3].v = 0.0f;
    TraceVertices[4].u = 1.0f;
    TraceVertices[4].v = 0.0f;
    TraceVertices[5].u = 0.0f;
    TraceVertices[6].u = 1.0f;
    TraceVertices[7].u = 1.0f;
    TraceVertices[8].u = 1.0f;
    TraceVertices[9].u = 1.0f;

    StreakVertices[0].u = 0.0f;
    StreakVertices[0].v = 0.0f;
    StreakVertices[1].u = 1.0f;
    StreakVertices[1].v = 0.0f;
    StreakVertices[2].u = 0.0f;
    StreakVertices[2].v = 0.0f;
    StreakVertices[3].u = 1.0f;
    StreakVertices[3].v = 0.0f;

    D_004E19C0[0] = 0;
    D_004E19C0[1] = 1;
    D_004E19C0[2] = 2;
    D_004E19C0[3] = 1;
    D_004E19C0[4] = 3;
    D_004E19C0[5] = 2;
    D_004E19C0[6] = 0;
    D_004E19C0[7] = 2;
    D_004E19C0[8] = 1;
    D_004E19C0[9] = 1;
    D_004E19C0[10] = 2;
    D_004E19C0[11] = 3;

    FUN_00169c90();
    FUN_0016a250();
    FUN_0016b130();
    FUN_0016b800();
    FUN_0017c430();

    gDrunkEffectIntensity = 0;
    CWeapon_bPhotographHasBeenTaken = 0;
    D_00481CD4 = 0;
    CWeapon_PhotographFrameCounter = 0;

    CTxdStore_PushCurrentTxd();
    CTxdStore_SetCurrentTxd(CTxdStore_FindTxdSlot(D_004A0BF8));
    if (D_00481D60 == NULL) {
        D_00481D60 = RwTextureRead(D_004A0C08, 0);
    }
    CTxdStore_PopCurrentTxd();
}
#else
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_00166ae0);
#endif

extern "C" void FUN_00166c68(void) {
    FUN_0016bfc8();
    FUN_00169080();
    if (D_00481D60 != NULL) {
        D_00481D60 = NULL;
    }
}

extern "C" void FUN_00166ca0(void) {
    if (D_004DE2E0.m_bOwnsMatrix && D_004DE2E0.m_pMatrix != NULL) {
        DestroyRwMatrix(D_004DE2E0.m_pMatrix);
    }
}

#ifdef NON_MATCHING
extern "C" void FUN_00166ce0(s32 weaponType, u8* ped) {
    if (D_004DE330 == 0) {
        D_004DE330 = 1;
        D_004DE2E0.m_bOwnsMatrix = 0;
        D_004DE2E0.m_pMatrix = NULL;
        atexit(FUN_00166ca0);
    }
    u8* weaponModel;
    if (ped == NULL) {
        weaponModel = *(u8**)(FindPlayerPed() + 0x304);
    } else {
        weaponModel = *(u8**)(ped + 0x304);
    }
    if (weaponModel != NULL) {
        CVectorPad start, end;
        CMatrix* ltm = (CMatrix*)RwFrameGetLTM(*(void**)(weaponModel + 4));
        D_004DE2E0.m_matrix = *ltm;
        if (D_004DE2E0.m_pMatrix != NULL) {
            *D_004DE2E0.m_pMatrix = D_004DE2E0.m_matrix;
        }
        CMatrix* m = &D_004DE2E0.m_matrix;
        switch (weaponType) {
        case 6:
            start.x = m->right.x * 0.02f + m->up.x * 0.05f + m->at.x * 0.07f + m->pos.x;
            start.y = m->right.y * 0.02f + m->up.y * 0.05f + m->at.y * 0.07f + m->pos.y;
            start.z = m->right.z * 0.02f + m->up.z * 0.05f + m->at.z * 0.07f + m->pos.z;
            end.x = m->right.x * 0.246f + m->up.x * 0.0325f + m->at.x * 0.796f + m->pos.x;
            end.y = m->right.y * 0.246f + m->up.y * 0.0325f + m->at.y * 0.796f + m->pos.y;
            end.z = m->right.z * 0.246f + m->up.z * 0.0325f + m->at.z * 0.796f + m->pos.z;
            break;
        case 3:
            start.x = m->right.x * 0.02f + m->up.x * 0.05f + m->at.x * 0.07f + m->pos.x;
            start.y = m->right.y * 0.02f + m->up.y * 0.05f + m->at.y * 0.07f + m->pos.y;
            start.z = m->right.z * 0.02f + m->up.z * 0.05f + m->at.z * 0.07f + m->pos.z;
            end.x = m->right.x * -0.054f + m->up.x * 0.0325f + m->at.x * 0.796f + m->pos.x;
            end.y = m->right.y * -0.054f + m->up.y * 0.0325f + m->at.y * 0.796f + m->pos.y;
            end.z = m->right.z * -0.054f + m->up.z * 0.0325f + m->at.z * 0.796f + m->pos.z;
            break;
        case 10:
            start.x = m->right.x * 0.02f + m->up.x * 0.05f + m->at.x * 0.07f + m->pos.x;
            start.y = m->right.y * 0.02f + m->up.y * 0.05f + m->at.y * 0.07f + m->pos.y;
            start.z = m->right.z * 0.02f + m->up.z * 0.05f + m->at.z * 0.07f + m->pos.z;
            end.x = m->right.x * 0.096f + m->up.x * -0.0175f + m->at.x * 1.096f + m->pos.x;
            end.y = m->right.y * 0.096f + m->up.y * -0.0175f + m->at.y * 1.096f + m->pos.y;
            end.z = m->right.z * 0.096f + m->up.z * -0.0175f + m->at.z * 1.096f + m->pos.z;
            break;
        default:
            return;
        }
        FUN_00169e48((u32)weaponModel, 100, 100, 100, 0xFF, &start, &end);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_00166ce0);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00167610(void) {
    if (D_00488784 != 0) {
        FUN_0032fd78();
    }
    FUN_00169cc0();
    FUN_00168f70();
    FUN_00169140();
}

extern "C" void FUN_00167650(void) {
    FUN_00169d18();
    FUN_00169148();
    FUN_00168518();
    FUN_0016a260();
    FUN_0016b140();
    FUN_0016b830();
    Init2DRenderState();
    FUN_0017c4f0();
    FUN_0016c020();
    if (D_00488784 != 0) {
        FUN_00330188();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_00167610);

INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_00167650);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_001676c8(void) {
    if (D_00481CD4 != 0) {
        D_00481D64 = (D_00481D64 != 1);
        for (s32 y = 0; y < 448; y += 4) {
            D_00481D64 = (D_00481D64 != 1);
            RwRenderStateSet(8, 5);
            RwRenderStateSet(9, 6);
            u8 col1[4];
            SetRGBA(col1, 200, 200, 200, 30);
            f32 y0 = (f32)(y + D_00481D64);
            f32 y1 = (f32)(y + D_00481D64 + 2);
            CSprite2d_003e00a8(0.0f, y0, 640.0f, y0, 0.0f, y1, 640.0f, y1, col1);
            RwRenderStateSet(8, 5);
            RwRenderStateSet(9, 6);
            u8 col2[4];
            SetRGBA(col2, 0, 0, 0, 30);
            f32 y2 = (f32)(y + 2);
            f32 y3 = (f32)(y + 3);
            CSprite2d_003e00a8(0.0f, y2, 640.0f, y2, 0.0f, y3, 640.0f, y3, col2);
        }
        RwRenderStateSet(8, 5);
        RwRenderStateSet(9, 6);
        u8 col3[4];
        SetRGBA(col3, 0, 100, 0, 60);
        CSprite2d_003e00a8(0.0f, 0.0f, 640.0f, 0.0f, 0.0f, 448.0f, 640.0f, 448.0f, col3);
        for (s32 i = 199; i >= 0; i--) {
            u32 x = (GetRandomNumber() & 0xFFFF) % 640;
            u32 y = (GetRandomNumber() & 0xFFFF) % 448;
            u8 rect[16];
            CRect_Init((f32)x, (f32)y, (f32)(x + 10), (f32)(y + 2), rect);
            u8 col4[4];
            SetRGBA(col4, 0xFF, 0xFF, 0xFF, 10);
            CSprite2d_DrawRect(rect, col4, 1);
        }
    }

    if (gDrunkEffectIntensity == 0) {
        D_00481CDC = 0.0f;
    } else {
        if (m_snTimeInMilliseconds - D_00481CE8 > D_00481CEC) {
            D_00481CE8 += D_00481CEC;
            u32 minP = 0x3000U / gDrunkEffectIntensity;
            s32 range = (s32)(0x6000U / gDrunkEffectIntensity - minP);
            s32 r = (s32)((Mul64(GetRandomNumber(), range) << 1) >> 32);
            D_00481CEC = minP + r;
            D_00481CF0 = ((f32)gDrunkEffectIntensity * 0.5f - 0.2f) * RandFloat01() + 0.2f;
        }
        f32 angle = ((f32)(m_snTimeInMilliseconds - D_00481CE8) * 6.2831855f) / (f32)D_00481CEC;
        D_00481CE0 = GameCos(angle);
        D_00481CE4 = GameSin(angle);
        D_006F50D0 = (s32)gDrunkEffectIntensity * 12;
        f32 base = (f32)(255 - (s32)gDrunkEffectIntensity * 10);
        f32 delta = D_00481CE0 * (f32)gDrunkEffectIntensity * 10.0f;
        D_00481CDC = D_00481CE4 * D_00481CF0 + 9.0f;
        ms_fTimeScale = 0.7f;
        D_006F50AC = (s32)(base - delta);
        D_006F50A8 = (s32)(base + delta);
        D_006F50B0 = 0xFF;
    }

    if (CWeapon_bPhotographHasBeenTaken != 0) {
        CWeapon_PhotographFrameCounter++;
        if (CWeapon_PhotographFrameCounter < 21) {
            ms_fTimeScale = 0.0f;
            if (CWeapon_PhotographFrameCounter < 10) {
                RwRenderStateSet(8, 2);
                RwRenderStateSet(9, 2);
                u8 rect[16];
                CRect_Init(0.0f, 0.0f, 480.0f, 272.0f, rect);
                u8 v = (u8)((255 - (CWeapon_PhotographFrameCounter * 255) / 10) & 0xFF);
                u8 col[4];
                SetRGBA(col, v, v, v, v);
                CSprite2d_DrawRect(rect, col, 1);
                RwRenderStateSet(8, 5);
                RwRenderStateSet(9, 6);
            }
        } else {
            CWeapon_bPhotographHasBeenTaken = 0;
            ms_fTimeScale = 1.0f;
            CPed_ResetAimState(FindPlayerPed());
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_001676c8);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00167d78(u8 intensity) {
    gDrunkEffectIntensity = intensity;
    if (intensity != 0) {
        s32 minPeriod = 0x2000 / intensity;
        D_00481CE8 = m_snTimeInMilliseconds;
        s32 range = 0x4000 / intensity - minPeriod;
        s32 r = (s32)((Mul64(GetRandomNumber(), range) << 1) >> 32);
        D_00481CEC = minPeriod + r;
        D_00481CF0 = ((f32)gDrunkEffectIntensity * 0.5f - 0.2f) * RandFloat01() + 0.2f;
    } else {
        D_006F50D0 = -1;
        ms_fTimeScale = 1.0f;
        D_006F50A8 = -1;
        D_006F50B0 = -1;
        D_006F50AC = -1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_00167d78);
#endif

extern "C" void FUN_00167ea0(void) {
    for (s32 i = 15; i >= 0; i--) {
        D_004DE350[i].m_bInUse = 0;
    }
}

#ifdef NON_MATCHING
extern "C" void FUN_00167ed0(CVectorPad* start, CVectorPad* end, s32 weaponType, void* shooter) {
    u8* playerPed = FindPlayerPed();
    if (shooter == playerPed || (FindPlayerVehicle() != NULL && FindPlayerVehicle() == shooter)) {
        u8 activeCam = *(u8*)(TheCamera + 0x50);
        s16 camMode = *(s16*)(TheCamera + 0x70 + activeCam * 0x270);
        if (camMode == 0x22 || camMode == 7 || camMode == 0x2E || camMode == 8 ||
            camMode == 0x2A || camMode == 0x27 || camMode == 0x28 || camMode == 0x2D) {
            u8* ent = FindPlayerVehicle() == NULL ? FindPlayerPed() : FindPlayerVehicle();
            f32 vx = *(f32*)(ent + 0x140);
            f32 vy = *(f32*)(ent + 0x144);
            f32 vz = *(f32*)(ent + 0x148);
            if (__builtin_sqrtf(vx * vx + vy * vy + vz * vz) < 0.05f) {
                return;
            }
        }
    }
    switch (weaponType) {
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
        FUN_001680c8(0.7f, start, end, 1000, 200);
        break;
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x22:
    case 0x23:
    case 0x25:
        FUN_001680c8(1.0f, start, end, 2000, 220);
        break;
    default:
        FUN_001680c8(0.4f, start, end, 750, 150);
        break;
    }
}

extern "C" void FUN_001680c8(f32 thickness, CVectorPad* start, CVectorPad* end, u32 lifeTime, u8 visibility) {
    s32 i;
    s32 numActive = 0;
    for (i = 15; i >= 0; i--) {
        if (D_004DE350[i].m_bInUse != 0) {
            numActive++;
        }
    }
    if (numActive >= 10) {
        lifeTime = FloatToInt((f32)lifeTime * 0.25f);
    } else if (numActive >= 5) {
        lifeTime = FloatToInt((f32)lifeTime * 0.5f);
    }

    for (i = 0; i < 16; i++) {
        if (D_004DE350[i].m_bInUse == 0) {
            break;
        }
    }
    if (i < 16) {
        D_004DE350[i].m_vecStartPos = *start;
        D_004DE350[i].m_vecEndPos = *end;
        D_004DE350[i].m_bInUse = 1;
        D_004DE350[i].m_nCreationTime = m_snTimeInMilliseconds;
        D_004DE350[i].m_nVisibility = visibility;
        D_004DE350[i].m_fThickness = thickness * (1.0f / 60.0f);
        D_004DE350[i].m_nLifeTime = (s32)lifeTime / 10;
    }

    CVector* camRight = (CVector*)(TheCamera + 0x00);
    CVector* camForward = (CVector*)(TheCamera + 0x10);
    CVector* camUp = (CVector*)(TheCamera + 0x20);
    CVector* camPos = (CVector*)(TheCamera + 0x30);

    f32 sx = start->x - camPos->x;
    f32 sy = start->y - camPos->y;
    f32 sz = start->z - camPos->z;
    f32 ex = end->x - camPos->x;
    f32 ey = end->y - camPos->y;
    f32 ez = end->z - camPos->z;

    f32 syFwd = camForward->x * sy + camForward->y * sy + camForward->z * sz; // wait: check axes!
    (void)syFwd;
    f32 sFwd = camForward->x * sx + camForward->y * sy + camForward->z * sz;
    f32 eFwd = camForward->x * ex + camForward->y * ey + camForward->z * ez;
    if (sFwd * eFwd < 0.0f) {
        f32 absS = fabsf(sFwd);
        f32 t = absS / (absS + fabsf(eFwd));
        f32 sRight = camRight->x * sx + camRight->y * sy + camRight->z * sz;
        f32 eRight = camRight->x * ex + camRight->y * ey + camRight->z * ez;
        f32 sUp = camUp->x * sx + camUp->y * sy + camUp->z * sz;
        f32 eUp = camUp->x * ex + camUp->y * ey + camUp->z * ez;
        f32 ix = sRight + t * (eRight - sRight);
        f32 iz = sUp + t * (eUp - sUp);
        f32 dist = __builtin_sqrtf(ix * ix + iz * iz);
        if (dist < 2.0f) {
            u32 vol = FloatToInt((1.0f - dist * 0.5f) * 127.0f);
            PlayFrontEndSound(DMAudio, ix < 0.0f ? 0xBA : 0xB9, vol);
        }
    }
}

extern "C" void FUN_00168518(void) {
    static const u16 TraceIndexList[48] = {
        0, 5, 7, 0, 7, 2, 0, 7, 5, 0, 2, 7,
        0, 4, 9, 0, 9, 5, 0, 9, 4, 0, 5, 9,
        0, 1, 6, 0, 6, 5, 0, 6, 1, 0, 5, 6,
        0, 3, 8, 0, 8, 5, 0, 8, 3, 0, 5, 8
    };
    (void)TraceIndexList;
    for (s32 i = 0; i < 16; i++) {
        CBulletTrace* trace = &D_004DE350[i];
        if (trace->m_bInUse != 0) {
            RwRenderStateSet(6, 0);
            RwRenderStateSet(8, 5);
            RwRenderStateSet(9, 6);
            RwRenderStateSet(1, 0);
            WorldSectors_SetRenderFlag10(0);

            u32 elapsed = m_snTimeInMilliseconds - trace->m_nCreationTime;
            f32 size = (f32)elapsed * trace->m_fThickness / (f32)trace->m_nLifeTime;

            f32 dx = trace->m_vecEndPos.x - trace->m_vecStartPos.x;
            f32 dy = trace->m_vecEndPos.y - trace->m_vecStartPos.y;
            f32 dz = trace->m_vecEndPos.z - trace->m_vecStartPos.z;
            f32 len2 = dx * dx + dy * dy + dz * dz;
            f32 nx, ny;
            if (len2 <= 0.0f) {
                nx = 1.0f;
                ny = dy;
            } else {
                f32 invLen = 1.0f / __builtin_sqrtf(len2);
                nx = dx * invLen;
                ny = dy * invLen;
            }

            f32 upX = ny * size;
            f32 upY = -nx * size;

            CVectorPad start = trace->m_vecStartPos;
            CVectorPad end = trace->m_vecEndPos;

            CVector* camFwd = (CVector*)(TheCamera + 0x10);
            CVector* camPos = (CVector*)(TheCamera + 0x30);
            f32 sDist = (start.x - camPos->x) * camFwd->x + (start.y - camPos->y) * camFwd->y + (start.z - camPos->z) * camFwd->z - 0.7f;
            f32 eDist = (end.x - camPos->x) * camFwd->x + (end.y - camPos->y) * camFwd->y + (end.z - camPos->z) * camFwd->z - 0.7f;

            u8 alpha = (u8)((s32)(trace->m_nVisibility * (trace->m_nLifeTime - elapsed)) / (s32)trace->m_nLifeTime);

            if (sDist >= 0.0f || eDist >= 0.0f) {
                if (sDist < 0.0f) {
                    f32 aS = fabsf(sDist);
                    f32 aE = fabsf(eDist);
                    f32 t = 1.0f / (aS + aE);
                    start.x = t * (aE * start.x + aS * end.x);
                    start.y = t * (aE * start.y + aS * end.y);
                    start.z = t * (aE * start.z + aS * end.z);
                } else if (eDist < 0.0f) {
                    f32 aS = fabsf(sDist);
                    f32 aE = fabsf(eDist);
                    f32 t = 1.0f / (aS + aE);
                    end.x = t * (aE * start.x + aS * end.x);
                    end.y = t * (aE * start.y + aS * end.y);
                    end.z = t * (aE * start.z + aS * end.z);
                }

                f32 m1x = (start.x + end.x * 7.0f) * 0.125f;
                f32 m1y = (start.y + end.y * 7.0f) * 0.125f;
                f32 m1z = (start.z + end.z * 7.0f) * 0.125f;
                f32 m2x = (start.x * 7.0f + end.x) * 0.125f;
                f32 m2y = (start.y * 7.0f + end.y) * 0.125f;
                f32 m2z = (start.z * 7.0f + end.z) * 0.125f;

                for (s32 v = 0; v < 10; v++) {
                    TraceVertices[v].r = 0xFF;
                    TraceVertices[v].g = 0x98;
                    TraceVertices[v].b = 0x22;
                    TraceVertices[v].a = alpha;
                }
                for (s32 v = 5; v < 10; v++) {
                    TraceVertices[v].v = 10.0f;
                }

                TraceVertices[0].x = m2x; TraceVertices[0].y = m2y; TraceVertices[0].z = m2z;
                TraceVertices[1].x = m2x; TraceVertices[1].y = m2y; TraceVertices[1].z = m2z + size;
                TraceVertices[2].x = m2x + upX; TraceVertices[2].y = m2y + upY; TraceVertices[2].z = m2z;
                TraceVertices[3].x = m2x; TraceVertices[3].y = m2y; TraceVertices[3].z = m2z - size;
                TraceVertices[4].x = m2x - upX; TraceVertices[4].y = m2y - upY; TraceVertices[4].z = m2z;

                TraceVertices[5].x = m1x; TraceVertices[5].y = m1y; TraceVertices[5].z = m1z;
                TraceVertices[6].x = m1x; TraceVertices[6].y = m1y; TraceVertices[6].z = m1z + size;
                TraceVertices[7].x = m1x + upX; TraceVertices[7].y = m1y + upY; TraceVertices[7].z = m1z;
                TraceVertices[8].x = m1x; TraceVertices[8].y = m1y; TraceVertices[8].z = m1z - size;
                TraceVertices[9].x = m1x - upX; TraceVertices[9].y = m1y - upY; TraceVertices[9].z = m1z;

                if (RwIm3DTransform(TraceVertices, 10, 0, 1)) {
                    RwIm3DRenderIndexedPrimitive(3, (void*)0x481D00, 48);
                    RwIm3DEnd();
                }

                for (s32 v = 0; v < 5; v++) {
                    TraceVertices[v].a = 0;
                }
                for (s32 v = 5; v < 10; v++) {
                    TraceVertices[v].v = 2.0f;
                }

                TraceVertices[0].x = start.x; TraceVertices[0].y = start.y; TraceVertices[0].z = start.z;
                TraceVertices[1].x = start.x; TraceVertices[1].y = start.y; TraceVertices[1].z = start.z + size;
                TraceVertices[2].x = start.x + upX; TraceVertices[2].y = start.y + upY; TraceVertices[2].z = start.z;
                TraceVertices[3].x = start.x; TraceVertices[3].y = start.y; TraceVertices[3].z = start.z - size;
                TraceVertices[4].x = start.x - upX; TraceVertices[4].y = start.y - upY; TraceVertices[4].z = start.z;

                TraceVertices[5].x = m2x; TraceVertices[5].y = m2y; TraceVertices[5].z = m2z;
                TraceVertices[6].x = m2x; TraceVertices[6].y = m2y; TraceVertices[6].z = m2z + size;
                TraceVertices[7].x = m2x + upX; TraceVertices[7].y = m2y + upY; TraceVertices[7].z = m2z;
                TraceVertices[8].x = m2x; TraceVertices[8].y = m2y; TraceVertices[8].z = m2z - size;
                TraceVertices[9].x = m2x - upX; TraceVertices[9].y = m2y - upY; TraceVertices[9].z = m2z;

                if (RwIm3DTransform(TraceVertices, 10, 0, 1)) {
                    RwIm3DRenderIndexedPrimitive(3, (void*)0x481D00, 48);
                    RwIm3DEnd();
                }

                TraceVertices[0].x = end.x; TraceVertices[0].y = end.y; TraceVertices[0].z = end.z;
                TraceVertices[1].x = end.x; TraceVertices[1].y = end.y; TraceVertices[1].z = end.z + size;
                TraceVertices[2].x = end.x + upX; TraceVertices[2].y = end.y + upY; TraceVertices[2].z = end.z;
                TraceVertices[3].x = end.x; TraceVertices[3].y = end.y; TraceVertices[3].z = end.z - size;
                TraceVertices[4].x = end.x - upX; TraceVertices[4].y = end.y - upY; TraceVertices[4].z = end.z;

                TraceVertices[5].x = m1x; TraceVertices[5].y = m1y; TraceVertices[5].z = m1z;
                TraceVertices[6].x = m1x; TraceVertices[6].y = m1y; TraceVertices[6].z = m1z + size;
                TraceVertices[7].x = m1x + upX; TraceVertices[7].y = m1y + upY; TraceVertices[7].z = m1z;
                TraceVertices[8].x = m1x; TraceVertices[8].y = m1y; TraceVertices[8].z = m1z - size;
                TraceVertices[9].x = m1x - upX; TraceVertices[9].y = m1y - upY; TraceVertices[9].z = m1z;

                if (RwIm3DTransform(TraceVertices, 10, 0, 1)) {
                    RwIm3DRenderIndexedPrimitive(3, (void*)0x481D00, 48);
                    RwIm3DEnd();
                }
            }
        }
    }
    WorldSectors_SetRenderFlag10(1);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(8, 5);
    RwRenderStateSet(9, 6);
}
#else
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_00167ed0);

INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_001680c8);

INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_00168518);
#endif

extern "C" void FUN_00168f70(void) {
    for (s32 i = 0; i < 16; i++) {
        if (D_004DE350[i].m_bInUse != 0) {
            FUN_00168fc8(&D_004DE350[i]);
        }
    }
}

#ifdef NON_MATCHING
extern "C" void FUN_00168fc8(CBulletTrace* trace) {
    if (m_snTimeInMilliseconds - trace->m_nCreationTime >= trace->m_nLifeTime) {
        trace->m_bInUse = 0;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_00168fc8);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00168ff8(void) {
    s32 slot = CTxdStore_FindTxdSlot(D_004A0BF8);
    CTxdStore_PushCurrentTxd();
    CTxdStore_SetCurrentTxd(slot);
    D_00481CC4 = (u32*)RwTextureRead(D_004A0C70, 0);
    D_00481CC8 = *D_00481CC4;
    D_00481CCC = (u32*)RwTextureRead(D_004A0C80, 0);
    D_00481CD0 = *D_00481CCC;
    CTxdStore_PopCurrentTxd();
}
#else
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_00168ff8);
#endif

extern "C" void FUN_00169080(void) {
    D_00481CC4 = NULL;
    D_00481CCC = NULL;
}

#ifdef NON_MATCHING
extern "C" void FUN_00169098(CVectorPad* pos, CVectorPad* dir, u8 type) {
    if (D_00481CC0 < 8) {
        D_004DE650[D_00481CC0].m_vecPos = *pos;
        D_004DE650[D_00481CC0].m_vecDir = *dir;
        D_004DE650[D_00481CC0].m_nType = type;
        D_00481CC0++;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_00169098);
#endif

extern "C" void FUN_00169140(void) {
}

extern "C" void FUN_00169148(void) {
    RwRenderStateSet(0xB, 0);
    RwRenderStateSet(8, 2);
    RwRenderStateSet(9, 2);
    RwRenderStateSet(6, 0);
    FUN_00317d48(1.0f, 1.0f, GsState);
    for (s32 i = 0; i < D_00481CC0; i++) {
        switch (D_004DE650[i].m_nType) {
        case 0:
            FUN_001692e0(0.25f, 1.3f, i);
            break;
        case 1:
            FUN_001692e0(0.2f, 0.8f, i);
            break;
        case 2:
            FUN_001692e0(0.3f, 0.8f, i);
            break;
        case 3:
            FUN_001692e0(0.5f, 2.0f, i);
            break;
        }
    }
    RwRenderStateSet(6, 1);
    D_00481CC0 = 0;
}

#ifdef NON_MATCHING
extern "C" void FUN_001692e0(f32 scale1, f32 scale2, s32 idx) {
    scale1 *= RandFloat01() * 0.2f + 1.0f;
    scale2 *= RandFloat01() * 0.2f + 1.0f;
    u16 indices[12];
    for (s32 i = 0; i < 12; i++) {
        indices[i] = D_004A0C90[i];
    }

    CVectorPad dir = D_004DE650[idx].m_vecDir;
    CVectorPad pos = D_004DE650[idx].m_vecPos;
    CVectorPad right;
    right.x = dir.y * 1.0f - dir.z * 0.0f;
    right.y = -dir.x * 1.0f + dir.z * 0.0f;
    right.z = dir.x * 0.0f - dir.y * 0.0f;
    CVectorPad up;
    up.x = dir.y * right.z - dir.z * right.y;
    up.y = -dir.x * right.z + dir.z * right.x;
    up.z = dir.x * right.y - dir.y * right.x;

    dir.x *= scale2; dir.y *= scale2; dir.z *= scale2;
    up.x *= scale1; up.y *= scale1; up.z *= scale1;
    right.x *= scale1; right.y *= scale1; right.z *= scale1;

    if ((s32)((Mul64(GetRandomNumber(), 2) << 1) >> 32) == 0) {
        up.x = -up.x; up.y = -up.y; up.z = -up.z;
    }
    if ((s32)((Mul64(GetRandomNumber(), 2) << 1) >> 32) == 0) {
        right.x = -right.x; right.y = -right.y; right.z = -right.z;
    }

    RwRenderStateSet(1, D_00481CC8);
    RwIm3DVertexStub verts[8];
    CVectorPad base;
    base.x = pos.x - dir.x; base.y = pos.y - dir.y; base.z = pos.z - dir.z;

    f32 uvs[4][2] = {{1.0f, 1.0f}, {1.0f, 0.0f}, {1.0f, 0.0f}, {0.0f, 0.0f}};
    CVectorPad p;

    p.x = base.x + up.x; p.y = base.y + up.y; p.z = base.z + up.z;
    verts[0].u = 1.0f; verts[0].v = 1.0f;
    FUN_004732f8(&verts[0], 0xFFFFFFFF);
    FUN_00473318(p.x, p.y, p.z, &verts[0]);

    p.x = base.x - up.x; p.y = base.y - up.y; p.z = base.z - up.z;
    verts[1].u = 1.0f; verts[1].v = 0.0f;
    FUN_004732f8(&verts[1], 0xFFFFFFFF);
    FUN_00473318(p.x, p.y, p.z, &verts[1]);

    p.x = pos.x + up.x; p.y = pos.y + up.y; p.z = pos.z + up.z;
    verts[2].u = 0.0f; verts[2].v = 1.0f;
    FUN_004732f8(&verts[2], 0xFFFFFFFF);
    FUN_00473318(p.x, p.y, p.z, &verts[2]);

    p.x = pos.x - up.x; p.y = pos.y - up.y; p.z = pos.z - up.z;
    verts[3].u = 0.0f; verts[3].v = 0.0f;
    FUN_004732f8(&verts[3], 0xFFFFFFFF);
    FUN_00473318(p.x, p.y, p.z, &verts[3]);

    p.x = base.x + right.x; p.y = base.y + right.y; p.z = base.z + right.z;
    verts[4].u = 1.0f; verts[4].v = 1.0f;
    FUN_004732f8(&verts[4], 0xFFFFFFFF);
    FUN_00473318(p.x, p.y, p.z, &verts[4]);

    p.x = base.x - right.x; p.y = base.y - right.y; p.z = base.z - right.z;
    verts[5].u = 1.0f; verts[5].v = 0.0f;
    FUN_004732f8(&verts[5], 0xFFFFFFFF);
    FUN_00473318(p.x, p.y, p.z, &verts[5]);

    p.x = pos.x + right.x; p.y = pos.y + right.y; p.z = pos.z + right.z;
    verts[6].u = 0.0f; verts[6].v = 1.0f;
    FUN_004732f8(&verts[6], 0xFFFFFFFF);
    FUN_00473318(p.x, p.y, p.z, &verts[6]);

    p.x = pos.x - right.x; p.y = pos.y - right.y; p.z = pos.z - right.z;
    verts[7].u = 0.0f; verts[7].v = 0.0f;
    FUN_004732f8(&verts[7], 0xFFFFFFFF);
    FUN_00473318(p.x, p.y, p.z, &verts[7]);
    (void)uvs;

    RwIm3DTransform(verts, 8, 0, 1);
    RwIm3DRenderIndexedPrimitive(3, indices, 12);
    RwIm3DEnd();

    RwRenderStateSet(1, D_00481CD0);
    RwIm3DVertexStub backVerts[4];
    pos.x -= dir.x * 0.25f;
    pos.y -= dir.y * 0.25f;
    pos.z -= dir.z * 0.25f;

    p.x = pos.x + right.x + up.x; p.y = pos.y + right.y + up.y; p.z = pos.z + right.z + up.z;
    backVerts[0].u = 1.0f; backVerts[0].v = 1.0f;
    FUN_004732f8(&backVerts[0], 0xFFFFFFFF);
    FUN_00473318(p.x, p.y, p.z, &backVerts[0]);

    p.x = pos.x + right.x - up.x; p.y = pos.y + right.y - up.y; p.z = pos.z + right.z - up.z;
    backVerts[1].u = 1.0f; backVerts[1].v = 0.0f;
    FUN_004732f8(&backVerts[1], 0xFFFFFFFF);
    FUN_00473318(p.x, p.y, p.z, &backVerts[1]);

    p.x = pos.x - right.x + up.x; p.y = pos.y - right.y + up.y; p.z = pos.z - right.z + up.z;
    backVerts[2].u = 0.0f; backVerts[2].v = 1.0f;
    FUN_004732f8(&backVerts[2], 0xFFFFFFFF);
    FUN_00473318(p.x, p.y, p.z, &backVerts[2]);

    p.x = pos.x - right.x - up.x; p.y = pos.y - right.y - up.y; p.z = pos.z - right.z - up.z;
    backVerts[3].u = 0.0f; backVerts[3].v = 0.0f;
    FUN_004732f8(&backVerts[3], 0xFFFFFFFF);
    FUN_00473318(p.x, p.y, p.z, &backVerts[3]);

    RwIm3DTransform(backVerts, 4, 0, 1);
    RwIm3DRenderIndexedPrimitive(3, indices, 6);
    RwIm3DEnd();
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_001692e0);
#endif

extern "C" void FUN_00169c90(void) {
    for (s32 i = 3; i >= 0; i--) {
        CMotionBlurStreaks::aStreaks[i].m_id = 0;
    }
}

extern "C" void FUN_00169cc0(void) {
    for (s32 i = 0; i < 4; i++) {
        if (CMotionBlurStreaks::aStreaks[i].m_id != 0) {
            FUN_00169f88(&CMotionBlurStreaks::aStreaks[i]);
        }
    }
}

#ifdef NON_MATCHING
extern "C" void FUN_00169d18(void) {
    bool bRenderStateSet = false;
    for (s32 i = 0; i < 4; i++) {
        if (CMotionBlurStreaks::aStreaks[i].m_id != 0) {
            if (!bRenderStateSet) {
                RwRenderStateSet(6, 0);
                bRenderStateSet = true;
                RwRenderStateSet(10, 1);
                RwRenderStateSet(0xB, 1);
                RwRenderStateSet(0xC, (*(u32*)(gTimeCycle + 0x32DC) << 16) | 0xFF000000 | (*(u32*)(gTimeCycle + 0x32D8) << 8) | *(u32*)(gTimeCycle + 0x32D4));
                RwRenderStateSet(8, 5);
                RwRenderStateSet(9, 6);
                RwRenderStateSet(1, 0);
                WorldSectors_SetRenderFlag10(0);
            }
            FUN_0016a048(&CMotionBlurStreaks::aStreaks[i]);
        }
    }
    if (bRenderStateSet) {
        RwRenderStateSet(6, 1);
        RwRenderStateSet(10, 0);
        RwRenderStateSet(0xB, 0);
        WorldSectors_SetRenderFlag10(1);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_00169d18);
#endif

extern "C" void FUN_00169e48(u32 id, u8 r, u8 g, u8 b, u8 a, CVectorPad* p1, CVectorPad* p2) {
    (void)a;
    for (s32 i = 0; i < 4; i++) {
        if (CMotionBlurStreaks::aStreaks[i].m_id == id) {
            CMotionBlurStreaks::aStreaks[i].m_red = r;
            CMotionBlurStreaks::aStreaks[i].m_green = g;
            CMotionBlurStreaks::aStreaks[i].m_blue = b;
            CMotionBlurStreaks::aStreaks[i].m_pos1[0].x = p1->x;
            CMotionBlurStreaks::aStreaks[i].m_pos1[0].y = p1->y;
            CMotionBlurStreaks::aStreaks[i].m_pos1[0].z = p1->z;
            CMotionBlurStreaks::aStreaks[i].m_pos1[0].pad = p1->pad;
            CMotionBlurStreaks::aStreaks[i].m_pos2[0].x = p2->x;
            CMotionBlurStreaks::aStreaks[i].m_pos2[0].y = p2->y;
            CMotionBlurStreaks::aStreaks[i].m_pos2[0].z = p2->z;
            CMotionBlurStreaks::aStreaks[i].m_pos2[0].pad = p2->pad;
            CMotionBlurStreaks::aStreaks[i].m_isValid[0] = 1;
            return;
        }
    }
    for (s32 i = 0; i < 4; i++) {
        if (CMotionBlurStreaks::aStreaks[i].m_id == 0) {
            CMotionBlurStreaks::aStreaks[i].m_id = id;
            CMotionBlurStreaks::aStreaks[i].m_red = r;
            CMotionBlurStreaks::aStreaks[i].m_green = g;
            CMotionBlurStreaks::aStreaks[i].m_blue = b;
            CMotionBlurStreaks::aStreaks[i].m_pos1[0].x = p1->x;
            CMotionBlurStreaks::aStreaks[i].m_pos1[0].y = p1->y;
            CMotionBlurStreaks::aStreaks[i].m_pos1[0].z = p1->z;
            CMotionBlurStreaks::aStreaks[i].m_pos1[0].pad = p1->pad;
            CMotionBlurStreaks::aStreaks[i].m_pos2[0].x = p2->x;
            CMotionBlurStreaks::aStreaks[i].m_pos2[0].y = p2->y;
            CMotionBlurStreaks::aStreaks[i].m_pos2[0].z = p2->z;
            CMotionBlurStreaks::aStreaks[i].m_pos2[0].pad = p2->pad;
            CMotionBlurStreaks::aStreaks[i].m_isValid[0] = 1;
            for (s32 j = 1; j < 3; j++) {
                CMotionBlurStreaks::aStreaks[i].m_isValid[j] = 0;
            }
            return;
        }
    }
}

#ifdef NON_MATCHING
extern "C" void FUN_00169f88(CRegisteredMotionBlurStreak* streak) {
    bool anyValid = false;
    for (s32 i = 2; i >= 1; i--) {
        streak->m_pos1[i] = streak->m_pos1[i - 1];
        streak->m_pos2[i] = streak->m_pos2[i - 1];
        streak->m_isValid[i] = streak->m_isValid[i - 1];
        if (streak->m_isValid[i] != 0) {
            anyValid = true;
        }
    }
    streak->m_isValid[0] = 0;
    if (!anyValid) {
        streak->m_id = 0;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_00169f88);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_0016a048(CRegisteredMotionBlurStreak* streak) {
    for (s32 i = 0; i < 2; i++) {
        if (streak->m_isValid[i] != 0 && streak->m_isValid[i + 1] != 0) {
            u8 a0 = ((3 - i) * 85) / 3;
            u8 a1 = ((2 - i) * 85) / 3;

            StreakVertices[0].r = streak->m_red;
            StreakVertices[0].g = streak->m_green;
            StreakVertices[0].b = streak->m_blue;
            StreakVertices[0].a = a0;

            StreakVertices[1].r = streak->m_red;
            StreakVertices[1].g = streak->m_green;
            StreakVertices[1].b = streak->m_blue;
            StreakVertices[1].a = a0;

            StreakVertices[2].r = streak->m_red;
            StreakVertices[2].g = streak->m_green;
            StreakVertices[2].b = streak->m_blue;
            StreakVertices[2].a = a1;

            StreakVertices[3].r = streak->m_red;
            StreakVertices[3].g = streak->m_green;
            StreakVertices[3].b = streak->m_blue;
            StreakVertices[3].a = a1;

            StreakVertices[0].x = streak->m_pos1[i].x;
            StreakVertices[0].y = streak->m_pos1[i].y;
            StreakVertices[0].z = streak->m_pos1[i].z;

            StreakVertices[1].x = streak->m_pos2[i].x;
            StreakVertices[1].y = streak->m_pos2[i].y;
            StreakVertices[1].z = streak->m_pos2[i].z;

            StreakVertices[2].x = streak->m_pos1[i + 1].x;
            StreakVertices[2].y = streak->m_pos1[i + 1].y;
            StreakVertices[2].z = streak->m_pos1[i + 1].z;

            StreakVertices[3].x = streak->m_pos2[i + 1].x;
            StreakVertices[3].y = streak->m_pos2[i + 1].y;
            StreakVertices[3].z = streak->m_pos2[i + 1].z;

            if (RwIm3DTransform(StreakVertices, 4, 0, 1)) {
                RwIm3DRenderIndexedPrimitive(3, D_004E19C0, 12);
                RwIm3DEnd();
            }
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_0016a048);
#endif

extern "C" void FUN_0016a250(void) {
    CBrightLights::NumBrightLights = 0;
}

#ifdef NON_MATCHING
extern "C" void FUN_0016a260(void) {
    if (CBrightLights::NumBrightLights != 0) {
        RwRenderStateSet(10, 1);
        RwRenderStateSet(6, 1);
        RwRenderStateSet(8, 5);
        RwRenderStateSet(9, 6);
        RwRenderStateSet(1, 0);
        WorldSectors_SetRenderFlag10(0);
        TempBufferIndicesStored = 0;
        TempBufferVerticesStored = 0;

        for (s32 i = 0; i < CBrightLights::NumBrightLights; i++) {
            if (TempBufferIndicesStored > 0x3D8 || TempBufferVerticesStored > 0x1D8) {
                FUN_0016af20();
            }
            u8 rnd = (u8)GetRandomNumber();
            CBrightLight* bl = &D_004DE9D0[i];
            u8 r = 0, g = 0, b = 0;
            switch (bl->m_nType) {
            case 1:
                r = 0; g = 0xFF; b = 0;
                break;
            case 2:
                r = 0xFF; g = 0x80; b = 0;
                break;
            case 3:
                r = 0xFF; g = 0; b = 0;
                break;
            case 4:
            case 5:
            case 6:
            case 7:
                r = 0xFF; g = 0xFF; b = 0xFF;
                break;
            case 8:
            case 9:
            case 10:
            case 11:
                r = 0xFF;
                g = (u8)((s32)((f32)rnd * 0.2f));
                b = g;
                break;
            case 12:
                r = bl->m_nRed;
                g = bl->m_nGreen;
                b = bl->m_nBlue;
                break;
            }

            u8 a = 0xFF;
            if (bl->m_fDistanceToCamera >= 45.0f) {
                a = (u8)((s32)((1.0f - (bl->m_fDistanceToCamera - 45.0f) * (1.0f / 15.0f)) * 255.0f));
            }
            if ((u8)(bl->m_nType - 4) < 8) {
                f32 d = bl->m_fDistanceToCamera;
                if (d < 15.0f) {
                    a = 31;
                } else if (d < 30.0f) {
                    a = (u8)((s32)((d - 15.0f) * (224.0f / 15.0f) + 31.0f));
                }
            }

            f32* px;
            f32* py;
            f32* pz;
            switch (bl->m_nType) {
            case 1:
            case 2:
            case 3:
                for (s32 v = 0; v < 6; v++) {
                    RwIm3DVertexStub* vert = &TempBufferRenderVertices[TempBufferVerticesStored + v];
                    vert->r = r; vert->g = g; vert->b = b; vert->a = a;
                    vert->x = bl->m_vecPosition.x + D_00481D80[v] * bl->m_vecRight.x + D_00481D68[v] * bl->m_vecUp.x;
                    vert->y = bl->m_vecPosition.y + D_00481D80[v] * bl->m_vecRight.y + D_00481D68[v] * bl->m_vecUp.y;
                    vert->z = bl->m_vecPosition.z + D_00481D80[v] * bl->m_vecRight.z + D_00481D68[v] * bl->m_vecUp.z;
                    vert->u = 0.0f;
                    vert->v = 0.0f;
                }
                for (s32 k = 0; k < 12; k++) {
                    TempBufferRenderIndexList[TempBufferIndicesStored + k] = (u16)(TempBufferVerticesStored + D_00481D98[k]);
                }
                TempBufferIndicesStored += 12;
                TempBufferVerticesStored += 6;
                break;
            case 4:
            case 8:
                px = D_00481DF0; py = D_00481DB0; pz = D_00481DD0;
                goto do_8verts;
            case 5:
            case 9:
                px = D_00481E50; py = D_00481E10; pz = D_00481E30;
                goto do_8verts;
            case 6:
            case 10:
                px = D_00481EB0; py = D_00481E70; pz = D_00481E90;
                goto do_8verts;
            case 7:
            case 11:
                px = D_00481F10; py = D_00481ED0; pz = D_00481EF0;
            do_8verts:
                for (s32 v = 0; v < 8; v++) {
                    RwIm3DVertexStub* vert = &TempBufferRenderVertices[TempBufferVerticesStored + v];
                    vert->r = r; vert->g = g; vert->b = b; vert->a = a;
                    vert->x = bl->m_vecPosition.x + px[v] * bl->m_vecRight.x + py[v] * bl->m_vecUp.x + pz[v] * bl->m_vecAt.x;
                    vert->y = bl->m_vecPosition.y + px[v] * bl->m_vecRight.y + py[v] * bl->m_vecUp.y + pz[v] * bl->m_vecAt.y;
                    vert->z = bl->m_vecPosition.z + px[v] * bl->m_vecRight.z + py[v] * bl->m_vecUp.z + pz[v] * bl->m_vecAt.z;
                    vert->u = 0.0f;
                    vert->v = 0.0f;
                }
                for (s32 k = 0; k < 36; k++) {
                    TempBufferRenderIndexList[TempBufferIndicesStored + k] = (u16)(TempBufferVerticesStored + D_00481F30[k]);
                }
                TempBufferIndicesStored += 36;
                TempBufferVerticesStored += 8;
                break;
            case 12: {
                CVector* camRight = (CVector*)(TheCamera + 0x00);
                CVector* camUp = (CVector*)(TheCamera + 0x20);
                for (s32 v = 0; v < 6; v++) {
                    RwIm3DVertexStub* vert = &TempBufferRenderVertices[TempBufferVerticesStored + v];
                    vert->r = r; vert->g = g; vert->b = b; vert->a = a;
                    vert->x = bl->m_vecPosition.x + D_00481F90[v] * camUp->x + D_00481F78[v] * camRight->x;
                    vert->y = bl->m_vecPosition.y + D_00481F90[v] * camUp->y + D_00481F78[v] * camRight->y;
                    vert->z = bl->m_vecPosition.z + D_00481F90[v] * camUp->z + D_00481F78[v] * camRight->z;
                    vert->u = 0.0f;
                    vert->v = 0.0f;
                }
                for (s32 k = 0; k < 12; k++) {
                    TempBufferRenderIndexList[TempBufferIndicesStored + k] = (u16)(TempBufferVerticesStored + D_00481D98[k]);
                }
                TempBufferIndicesStored += 12;
                TempBufferVerticesStored += 6;
                break;
            }
            }
        }
        FUN_0016af20();
        RwRenderStateSet(10, 0);
        WorldSectors_SetRenderFlag10(1);
        CBrightLights::NumBrightLights = 0;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_0016a260);
#endif

extern "C" void FUN_0016af20(void) {
    if (TempBufferIndicesStored != 0) {
        if (RwIm3DTransform(TempBufferRenderVertices, TempBufferVerticesStored, 0, 1)) {
            RwIm3DRenderIndexedPrimitive(3, TempBufferRenderIndexList, TempBufferIndicesStored);
            RwIm3DEnd();
        }
        TempBufferVerticesStored = 0;
        TempBufferIndicesStored = 0;
    }
}

#ifdef NON_MATCHING
extern "C" void CBrightLights_RegisterOne(CVectorPad* pos, CVectorPad* right, CVectorPad* up, CVectorPad* at, u8 type, u8 r, u8 g, u8 b) {
    if (type < 4 || type > 11) {
        return;
    }
    if (CBrightLights::NumBrightLights < 32) {
        CVector* camPos = (CVector*)(TheCamera + 0x30);
        f32 dx = pos->x - camPos->x;
        f32 dy = pos->y - camPos->y;
        f32 dz = pos->z - camPos->z;
        f32 dist = __builtin_sqrtf(dx * dx + dy * dy + dz * dz);
        D_004DE9D0[CBrightLights::NumBrightLights].m_fDistanceToCamera = dist;
        if (dist <= 60.0f) {
            D_004DE9D0[CBrightLights::NumBrightLights].m_vecPosition = *pos;
            D_004DE9D0[CBrightLights::NumBrightLights].m_vecRight = *right;
            D_004DE9D0[CBrightLights::NumBrightLights].m_vecUp = *up;
            D_004DE9D0[CBrightLights::NumBrightLights].m_vecAt = *at;
            D_004DE9D0[CBrightLights::NumBrightLights].m_nType = type;
            D_004DE9D0[CBrightLights::NumBrightLights].m_nRed = r;
            D_004DE9D0[CBrightLights::NumBrightLights].m_nGreen = g;
            D_004DE9D0[CBrightLights::NumBrightLights].m_nBlue = b;
            CBrightLights::NumBrightLights++;
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_0016af98);
#endif

extern "C" void FUN_0016b130(void) {
    D_004CD15C = 0;
}

#ifdef NON_MATCHING
extern "C" void FUN_0016b140(void) {
    u32* curTex = NULL;
    if (D_004CD15C != 0) {
        RwRenderStateSet(10, 1);
        RwRenderStateSet(6, 0);
        RwRenderStateSet(8, 2);
        RwRenderStateSet(9, 2);
        TempBufferIndicesStored = 0;
        TempBufferVerticesStored = 0;

        for (s32 i = 0; i < D_004CD15C; i++) {
            if (TempBufferIndicesStored > 0x3C0 || TempBufferVerticesStored > 0x1C0) {
                FUN_0016b5e8();
            }
            CShinyText* st = &D_004DF3D0[i];
            if (st->m_nType == 1) {
                if (curTex != gpWalkDontTex) {
                    FUN_0016b5e8();
                    RwRenderStateSet(1, *gpWalkDontTex);
                    curTex = gpWalkDontTex;
                }
            } else if (st->m_nType == 2) {
                if (curTex != NULL) {
                    FUN_0016b5e8();
                    curTex = NULL;
                    RwRenderStateSet(1, 0);
                }
            } else {
                continue;
            }

            for (s32 v = 0; v < 4; v++) {
                RwIm3DVertexStub* vert = &TempBufferRenderVertices[TempBufferVerticesStored + v];
                vert->x = st->m_verts[v].x;
                vert->y = st->m_verts[v].y;
                vert->z = st->m_verts[v].z;
                vert->u = st->m_uv[v * 2];
                vert->v = st->m_uv[v * 2 + 1];
                vert->r = st->m_red;
                vert->g = st->m_green;
                vert->b = st->m_blue;
                vert->a = 0xFF;
            }
            u16 base = (u16)TempBufferVerticesStored;
            TempBufferRenderIndexList[TempBufferIndicesStored + 0] = base;
            TempBufferRenderIndexList[TempBufferIndicesStored + 1] = base + 1;
            TempBufferRenderIndexList[TempBufferIndicesStored + 2] = base + 2;
            TempBufferRenderIndexList[TempBufferIndicesStored + 3] = base + 2;
            TempBufferRenderIndexList[TempBufferIndicesStored + 4] = base + 1;
            TempBufferRenderIndexList[TempBufferIndicesStored + 5] = base + 3;
            TempBufferIndicesStored += 6;
            TempBufferVerticesStored += 4;
        }
        FUN_0016b5e8();
        D_004CD15C = 0;
        RwRenderStateSet(10, 0);
        RwRenderStateSet(6, 1);
        RwRenderStateSet(8, 5);
        RwRenderStateSet(9, 6);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_0016b140);
#endif

extern "C" void FUN_0016b5e8(void) {
    if (TempBufferIndicesStored != 0) {
        if (RwIm3DTransform(TempBufferRenderVertices, TempBufferVerticesStored, 0, 1)) {
            RwIm3DRenderIndexedPrimitive(3, TempBufferRenderIndexList, TempBufferIndicesStored);
            RwIm3DEnd();
        }
        TempBufferVerticesStored = 0;
        TempBufferIndicesStored = 0;
    }
}

#ifdef NON_MATCHING
extern "C" void FUN_0016b660(CMoneyMessage* msg) {
    u32 elapsed = m_snTimeInMilliseconds - msg->m_nTimeRegistered;
    if (elapsed < 2000) {
        f32 frac = (f32)elapsed * 0.0005f;
        CVectorPad pos;
        pos.x = msg->m_vecPosition.x;
        pos.y = msg->m_vecPosition.y;
        pos.z = msg->m_vecPosition.z + frac;
        CVector screenPos;
        f32 w, h;
        if (CSprite_CalcScreenCoors(&pos, &screenPos, &w, &h, 1)) {
            f32 scale = (frac * 0.7f + 2.0f) * msg->m_fOpacity;
            w *= scale;
            h *= scale;
            Font_SetStyle(1);
            Font_Reset();
            Font_SetJustify(2);
            u8 rgba[4];
            RGBA_Make(rgba, msg->m_r, msg->m_g, msg->m_b, (u8)((s32)((255.0f - frac * 255.0f) * msg->m_fSize)));
            Font_SetColor(rgba);
            Font_PrintString(msg->m_aText, screenPos.x, screenPos.y);
        }
    } else {
        msg->m_nTimeRegistered = 0;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_0016b660);
#endif

extern "C" void FUN_0016b800(void) {
    for (s32 i = 15; i >= 0; i--) {
        D_004E13D0[i].m_nTimeRegistered = 0;
    }
}

extern "C" void FUN_0016b830(void) {
    for (s32 i = 0; i < 16; i++) {
        if (D_004E13D0[i].m_nTimeRegistered != 0) {
            FUN_0016b660(&D_004E13D0[i]);
        }
    }
}

#ifdef NON_MATCHING
extern "C" void FUN_0016b888(f32 size, f32 opacity, CVectorPad* pos, const void* text, u8 r, u8 g, u8 b) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (D_004E13D0[i].m_nTimeRegistered == 0) {
            break;
        }
    }
    if (i < 16) {
        D_004E13D0[i].m_nTimeRegistered = m_snTimeInMilliseconds;
        AsciiToUnicode(text, D_004E13D0[i].m_aText);
        D_004E13D0[i].m_vecPosition = *pos;
        D_004E13D0[i].m_fOpacity = opacity;
        D_004E13D0[i].m_r = r;
        D_004E13D0[i].m_g = g;
        D_004E13D0[i].m_b = b;
        D_004E13D0[i].m_fSize = size;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_0016b888);
#endif

extern "C" u32 func_0016B9A8(u32 value, u32* out) {
    *out = value;
    return value;
}

#ifdef NON_MATCHING
extern "C" s32 FUN_0016b9b8(f32 size, f32 pulseFraction, C3dMarker* marker, u32 id, u16 type, u8 r, u8 g, u8 b, u8 a, u16 pulsePeriod, s16 rotateRate) {
    marker->m_Matrix.right.x = 1.0f; marker->m_Matrix.right.y = 0.0f; marker->m_Matrix.right.z = 0.0f;
    marker->m_Matrix.up.x = 0.0f;    marker->m_Matrix.up.y = 1.0f;    marker->m_Matrix.up.z = 0.0f;
    marker->m_Matrix.at.x = 0.0f;    marker->m_Matrix.at.y = 0.0f;    marker->m_Matrix.at.z = 1.0f;
    marker->m_Matrix.pos.x = 0.0f;   marker->m_Matrix.pos.y = 0.0f;   marker->m_Matrix.pos.z = 0.0f;
    marker->m_nIdentifier = id;

    void* atomic = NULL;
    RpClumpForAllAtomics(D_004CD160[type], (void*)func_0016B9A8, &atomic);
    void* cloned = FUN_0039e3f8(atomic, 0);
    FUN_0039fb38(cloned, RwFrameCreate());
    WaterLevel_SetRenderCallback(cloned, 0);

    u8* geo = *(u8**)((u8*)cloned + 0x14);
    geo[2] |= 0x40;
    marker->m_pAtomic = cloned;

    u8* frame = *(u8**)((u8*)cloned + 4);
    if (marker->m_pMatrix != NULL) {
        if (marker->m_nFlags & 1ULL) {
            DestroyRwMatrix(marker->m_pMatrix);
        }
    }
    marker->m_pMatrix = (CMatrix*)(frame + 0x10);
    marker->m_nFlags &= ~1ULL;
    marker->m_Matrix = *(CMatrix*)(frame + 0x10);
    marker->m_pMaterial = **(void***)(geo + 0xC);
    marker->m_fStdSize = size;
    marker->m_r = r;
    marker->m_fSize = size;
    marker->m_g = g;
    marker->m_b = b;
    marker->m_a = a;
    marker->m_nPulsePeriod = pulsePeriod;
    marker->m_fPulseFraction = pulseFraction;
    marker->m_rate.m_nRotateRate = rotateRate;
    marker->m_nStartTime = m_snTimeInMilliseconds;
    marker->m_nType = type;
    return marker->m_pAtomic != NULL;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_0016b9b8);
#endif

extern "C" void FUN_0016bbe0(C3dMarker* marker) {
    marker->m_nType = 0x101;
    marker->m_nFlags2 &= ~0x10000ULL;
    marker->m_nIdentifier = 0;
    marker->m_nFlags2 &= ~0x20000ULL;
    marker->m_nStartTime = 0;
    void* frame = *(void**)((u8*)marker->m_pAtomic + 4);
    FUN_0039fae8(marker->m_pAtomic);
    FUN_001b4a10(frame);
    marker->m_pAtomic = NULL;
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
extern "C" void FUN_0016bc58(C3dMarker* marker) {
    if (marker->m_pAtomic != NULL) {
        FUN_0042c0b8(marker->m_pMaterial, &marker->m_r);
        CMatrix mat = *marker->m_pMatrix;
        f32 size = marker->m_fSize;
        f32 rotateZ = marker->m_fRotateZ;
        mat.right.x *= size;
        mat.right.y *= size;
        mat.right.z *= rotateZ;
        mat.up.x *= size;
        mat.up.y *= size;
        mat.up.z *= rotateZ;
        mat.at.x *= size;
        mat.at.y *= size;
        mat.at.z *= rotateZ;
        if (marker->m_pMatrix != NULL) {
            *marker->m_pMatrix = mat;
        }
        RwFrameUpdateObjects(*(void**)((u8*)marker->m_pAtomic + 4));
        SetBrightMarkerColours(marker->m_fBrightness);
        if (marker->m_nType != 1 && marker->m_nType != 3 && marker->m_nType != 2) {
            RwRenderStateSet(6, 0);
        }
        u8* geo = *(u8**)((u8*)marker->m_pAtomic + 0x14);
        f32 origRadius = *(f32*)(geo + 0x2C);
        if (marker->m_nType == 6 || marker->m_nType == 8) {
            *(f32*)(geo + 0x2C) = origRadius * marker->m_fRotateZ;
        }
        void (*renderCb)(void*) = *(void (**)(void*))((u8*)marker->m_pAtomic + 0x24);
        if (renderCb == NULL || (u32)renderCb == 0xAAAAAAAA) {
            AtomicDefaultRenderCallBack(marker->m_pAtomic);
        } else {
            renderCb(marker->m_pAtomic);
        }
        if (marker->m_nType != 1 && marker->m_nType != 3 && marker->m_nType != 2) {
            RwRenderStateSet(6, 1);
        }
        RestoreWorldLights();
        *(f32*)(geo + 0x2C) = origRadius;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_0016bc58);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_0016bf08(void** clumpArray) {
    for (s32 i = 0; i < 32; i++) {
        C3dMarkers::m_aMarkerArray[i].m_pAtomic = NULL;
        C3dMarkers::m_aMarkerArray[i].m_nFlags2 &= ~0x10000ULL;
        C3dMarkers::m_aMarkerArray[i].m_nType = 0x101;
        C3dMarkers::m_aMarkerArray[i].m_nFlags2 &= ~0x20000ULL;
        C3dMarkers::m_aMarkerArray[i].m_nIdentifier = 0;
        C3dMarkers::m_aMarkerArray[i].m_rate.m_nRotateRate = 5;
        C3dMarkers::m_aMarkerArray[i].m_r = 0xFF;
        C3dMarkers::m_aMarkerArray[i].m_g = 0xFF;
        C3dMarkers::m_aMarkerArray[i].m_b = 0xFF;
        C3dMarkers::m_aMarkerArray[i].m_nFlags2 &= ~0x40000ULL;
        C3dMarkers::m_aMarkerArray[i].m_a = 0xFF;
        C3dMarkers::m_aMarkerArray[i].m_nPulsePeriod = 0x400;
        C3dMarkers::m_aMarkerArray[i].m_nStartTime = 0;
        C3dMarkers::m_aMarkerArray[i].m_fPulseFraction = 0.25f;
        C3dMarkers::m_aMarkerArray[i].m_fStdSize = 1.0f;
        C3dMarkers::m_aMarkerArray[i].m_fSize = 1.0f;
        C3dMarkers::m_aMarkerArray[i].m_fBrightness = 1.0f;
        C3dMarkers::m_aMarkerArray[i].m_fCameraRange = 0.0f;
    }
    D_004CD160 = clumpArray;
    D_004CD164 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_0016bf08);
#endif

extern "C" void FUN_0016bfc8(void) {
    for (s32 i = 0; i < 32; i++) {
        if (C3dMarkers::m_aMarkerArray[i].m_pAtomic != NULL) {
            FUN_0016bbe0(&C3dMarkers::m_aMarkerArray[i]);
        }
    }
}

#ifdef NON_MATCHING
extern "C" void FUN_0016c020(void) {
    D_004CD164 = 0;
    ActivateDirectional();
    for (s32 i = 0; i < 32; i++) {
        C3dMarker* m = &C3dMarkers::m_aMarkerArray[i];
        if ((m->m_nFlags & 0x10000ULL) == 0) {
            if (m->m_pAtomic != NULL) {
                FUN_0016bbe0(m);
            }
        } else {
            bool shouldRender = false;
            if (m->m_fSize != m->m_fRotateZ || m->m_fCameraRange < 150.0f ||
                (m->m_nType == 6 && m->m_fCameraRange < m->m_fPulseFraction * 10.0f + 150.0f) ||
                m->m_nType == 8) {
                shouldRender = true;
            }
            if (shouldRender) {
                if (m->m_pMatrix != NULL) {
                    *m->m_pMatrix = m->m_Matrix;
                }
                if ((m->m_nFlags & 0x40000ULL) != 0) {
                    m->m_a -= 12;
                    if (m->m_a < 13) {
                        FUN_0016bbe0(m);
                        continue;
                    }
                }
                bool bUnique = true;
                for (s32 j = 0; j < i; j++) {
                    C3dMarker* other = &C3dMarkers::m_aMarkerArray[j];
                    if (other->m_Matrix.right.x == m->m_Matrix.right.x &&
                        other->m_Matrix.right.y == m->m_Matrix.right.y &&
                        other->m_Matrix.right.z == m->m_Matrix.right.z &&
                        other->m_Matrix.up.x == m->m_Matrix.up.x &&
                        other->m_Matrix.up.y == m->m_Matrix.up.y &&
                        other->m_Matrix.up.z == m->m_Matrix.up.z &&
                        other->m_Matrix.at.x == m->m_Matrix.at.x &&
                        other->m_Matrix.at.y == m->m_Matrix.at.y &&
                        other->m_Matrix.at.z == m->m_Matrix.at.z &&
                        other->m_Matrix.pos.x == m->m_Matrix.pos.x &&
                        other->m_Matrix.pos.y == m->m_Matrix.pos.y &&
                        other->m_Matrix.pos.z == m->m_Matrix.pos.z) {
                        bUnique = false;
                        break;
                    }
                }
                if (bUnique) {
                    FUN_0016bc58(m);
                    if (m->m_nType == 1) {
                        CCoronas_RegisterCorona(m->m_fSize * 2.2f, TheCamera_LODDistMultiplier * 50.0f, 0, 1.5f, m, m->m_r, m->m_g, m->m_b, 0x84, &m->m_Matrix.pos, 0, 0);
                    } else if (m->m_nType == 2) {
                        CCoronas_RegisterCorona(m->m_fSize * 1.2f, TheCamera_LODDistMultiplier * 50.0f, 0, 1.5f, m, m->m_r, m->m_g, m->m_b, 0x84, &m->m_Matrix.pos, 0, 0);
                    }
                }
            }
            if ((m->m_nFlags & 0x40000ULL) == 0) {
                m->m_nFlags &= ~0x10000ULL;
            }
            D_004CD164++;
        }
    }
}

static void AlignMarkerMatrix(C3dMarker* m, CVectorPad* pos, CVectorPad* dir, u16 type) {
    CVector fwd, up, right;
    if (type == 8) {
        fwd.x = dir->x - pos->x;
        fwd.y = dir->y - pos->y;
        fwd.z = dir->z - pos->z;
        f32 len2 = fwd.x * fwd.x + fwd.y * fwd.y + fwd.z * fwd.z;
        if (len2 <= 0.0f) {
            fwd.x = 1.0f;
        } else {
            f32 inv = 1.0f / __builtin_sqrtf(len2);
            fwd.x *= inv; fwd.y *= inv; fwd.z *= inv;
        }
        if (fwd.x == 0.0f && fwd.y == 0.0f && fwd.z == 1.0f) {
            up.x = 1.0f; up.y = 0.0f; up.z = 0.0f;
        } else {
            up.x = 0.0f; up.y = 0.0f; up.z = 1.0f;
        }
        right.x = fwd.y * up.z - up.y * fwd.z;
        right.y = -up.x * fwd.z + up.z * fwd.x;
        right.z = up.x * fwd.y - fwd.x * up.y;
        f32 rlen2 = right.x * right.x + right.y * right.y + right.z * right.z;
        if (rlen2 <= 0.0f) {
            right.x = 1.0f;
        } else {
            f32 inv = 1.0f / __builtin_sqrtf(rlen2);
            right.x *= inv; right.y *= inv; right.z *= inv;
        }
        up.x = right.y * fwd.z - right.z * fwd.y;
        up.y = -right.x * fwd.z + right.z * fwd.x;
        up.z = right.x * fwd.y - right.y * fwd.x;
        f32 ulen2 = up.x * up.x + up.y * up.y + up.z * up.z;
        if (ulen2 <= 0.0f) {
            up.x = 1.0f;
        } else {
            f32 inv = 1.0f / __builtin_sqrtf(ulen2);
            up.x *= inv; up.y *= inv; up.z *= inv;
        }
    } else {
        m->m_Matrix.pos.x = 0.0f; m->m_Matrix.pos.y = 0.0f; m->m_Matrix.pos.z = 0.0f;
        f32 c = GameCos(-0.34906587f);
        f32 s = GameSin(-0.34906587f);
        m->m_Matrix.right.x = 1.0f; m->m_Matrix.right.y = 0.0f; m->m_Matrix.right.z = 0.0f;
        m->m_Matrix.up.x = 0.0f;    m->m_Matrix.up.y = c;       m->m_Matrix.up.z = s;
        m->m_Matrix.at.x = 0.0f;    m->m_Matrix.at.y = -s;      m->m_Matrix.at.z = c;
        m->m_Matrix.pos.x = 0.0f;   m->m_Matrix.pos.y = 0.0f;   m->m_Matrix.pos.z = 0.0f;
        m->m_Matrix.pos.pad = 1.0f;

        fwd.x = dir->x - pos->x;
        fwd.y = dir->y - pos->y;
        fwd.z = 0.0f;
        if (fwd.x * fwd.x + fwd.y * fwd.y < 0.0001f) {
            fwd.x = 1.0f;
        }
        f32 len2 = fwd.x * fwd.x + fwd.y * fwd.y;
        if (len2 <= 0.0f) {
            fwd.x = 1.0f;
        } else {
            f32 inv = 1.0f / __builtin_sqrtf(len2);
            fwd.x *= inv; fwd.y *= inv; fwd.z *= inv;
        }
        up.x = 0.0f; up.y = 0.0f; up.z = 1.0f;
        right.x = fwd.y * 1.0f;
        right.y = -fwd.x * 1.0f;
        right.z = 0.0f;
        f32 rlen2 = right.x * right.x + right.y * right.y + right.z * right.z;
        if (rlen2 <= 0.0f) {
            right.x = 1.0f;
        } else {
            f32 inv = 1.0f / __builtin_sqrtf(rlen2);
            right.x *= inv; right.y *= inv; right.z *= inv;
        }
    }
    CMatrix old = m->m_Matrix;
    m->m_Matrix.right.x = right.x * old.right.x + fwd.x * old.right.y + up.x * old.right.z;
    m->m_Matrix.right.y = right.y * old.right.x + fwd.y * old.right.y + up.y * old.right.z;
    m->m_Matrix.right.z = right.z * old.right.x + fwd.z * old.right.y + up.z * old.right.z;
    m->m_Matrix.up.x = right.x * old.up.x + fwd.x * old.up.y + up.x * old.up.z;
    m->m_Matrix.up.y = right.y * old.up.x + fwd.y * old.up.y + up.y * old.up.z;
    m->m_Matrix.up.z = right.z * old.up.x + fwd.z * old.up.y + up.z * old.up.z;
    m->m_Matrix.at.x = right.x * old.at.x + fwd.x * old.at.y + up.x * old.at.z;
    m->m_Matrix.at.y = right.y * old.at.x + fwd.y * old.at.y + up.y * old.at.z;
    m->m_Matrix.at.z = right.z * old.at.x + fwd.z * old.at.y + up.z * old.at.z;
    m->m_Matrix.pos.x = right.x * old.pos.x + fwd.x * old.pos.y + up.x * old.pos.z;
    m->m_Matrix.pos.y = right.y * old.pos.x + fwd.y * old.pos.y + up.y * old.pos.z;
    m->m_Matrix.pos.z = right.z * old.pos.x + fwd.z * old.pos.y + up.z * old.pos.z;
    if (m->m_pMatrix != NULL) {
        *m->m_pMatrix = m->m_Matrix;
    }
}

extern "C" C3dMarker* FUN_0016c4b0(f32 size, f32 pulseFraction, f32 brightness, u32 id, u16 type, CVectorPad* pos, u8 r, u8 g, u8 b, u8 a, u16 pulsePeriod, s16 rotateRate, CVectorPad* dir, u8 forcePos, u8 active) {
    (void)rotateRate;
    CVectorPad* playerPos = FindPlayerCentreOfWorldForPlayer(0);
    f32 dx = pos->x - playerPos->x;
    f32 dy = pos->y - playerPos->y;
    f32 camRange = __builtin_sqrtf(dx * dx + dy * dy);

    if (type != 1 && type != 2 && type != 6 && type != 3 && type != 7 && type != 8) {
        return NULL;
    }

    C3dMarker* marker = NULL;
    for (s32 i = 0; i < 32; i++) {
        if ((C3dMarkers::m_aMarkerArray[i].m_nFlags & 0x10000ULL) == 0 && C3dMarkers::m_aMarkerArray[i].m_nIdentifier == id) {
            marker = &C3dMarkers::m_aMarkerArray[i];
            break;
        }
    }
    if (marker == NULL) {
        for (s32 i = 0; i < 32; i++) {
            if (C3dMarkers::m_aMarkerArray[i].m_nType == 0x101) {
                marker = &C3dMarkers::m_aMarkerArray[i];
                break;
            }
        }
        if (marker == NULL) {
            if (type == 1 || type == 2 || type == 3 || type == 8) {
                for (s32 i = 0; i < 32; i++) {
                    C3dMarker* cand = &C3dMarkers::m_aMarkerArray[i];
                    if (camRange < cand->m_fCameraRange &&
                        (cand->m_nType == 3 || cand->m_nType == 1 || cand->m_nType == 2 || cand->m_nType == 8) &&
                        (marker == NULL || marker->m_fCameraRange < cand->m_fCameraRange)) {
                        marker = cand;
                    }
                }
                if (marker == NULL) {
                    return NULL;
                }
                marker->m_nType = 0x101;
            }
            if (marker == NULL) {
                return NULL;
            }
        }
    }

    f32 pulse = GameSin(((f32)((m_snTimeInMilliseconds - marker->m_nStartTime) & (marker->m_nPulsePeriod - 1)) * 6.2831855f) / (f32)marker->m_nPulsePeriod);
    marker->m_fCameraRange = camRange;

    if (marker->m_nIdentifier == id && marker->m_nType == type) {
        if (type == 1 || type == 2 || type == 3) {
            marker->m_r = r; marker->m_g = g; marker->m_b = b;
            if (camRange < 25.0f) {
                f32 red = (camRange > 5.0f) ? size * (25.0f - camRange) * 0.3f * 0.05f : size * 0.3f;
                marker->m_fStdSize = size - red;
            } else {
                marker->m_fStdSize = size;
            }
        } else if (type == 6) {
            marker->m_r = r; marker->m_g = g; marker->m_b = b;
            if (camRange < size + 12.0f) {
                if (camRange > size + 1.0f) {
                    marker->m_a = (u8)((s32)((f32)a * (1.0f - ((size + 12.0f) - camRange) * 0.06363636f)));
                } else {
                    marker->m_a = (u8)((s32)((f32)a * 0.3f));
                }
            } else {
                marker->m_a = a;
            }
        }
        if (type != 7 && type != 8) {
            marker->m_fSize = marker->m_fStdSize - pulseFraction * marker->m_fStdSize * pulse;
        }
        marker->m_fRotateZ = (brightness > 0.0f) ? brightness : marker->m_fSize;
        if (type == 1 || type == 3) {
            pos->z += marker->m_fStdSize * pulse * 0.25f;
        } else if (type == 7) {
            marker->m_Matrix.pos.x = pos->x;
            marker->m_Matrix.pos.y = pos->y;
            marker->m_Matrix.pos.z = pos->z + 0.7f + marker->m_fStdSize * pulse * 0.6f;
        } else if (type == 0) {
            f32 factor = (pulse > 0.0f) ? 0.7f : 0.4f;
            marker->m_a = (u8)((s32)((f32)a + (f32)a * pulse * factor));
        }
        if (marker->m_rate.m_nRotateRate != 0) {
            CVectorPad savedPos = marker->m_Matrix.pos;
            marker->m_Matrix.SetRotateZOnly((f32)marker->m_rate.m_nRotateRate * ms_fTimeStep * 0.017453294f);
            marker->m_Matrix.pos.x = savedPos.x;
            marker->m_Matrix.pos.y = savedPos.y;
            marker->m_Matrix.pos.z = savedPos.z;
        }
        if (type == 1 || type == 2 || type == 3 || type == 8) {
            if (dir != NULL) {
                AlignMarkerMatrix(marker, pos, dir, type);
            }
            marker->m_Matrix.pos.x = pos->x;
            marker->m_Matrix.pos.y = pos->y;
            marker->m_Matrix.pos.z = pos->z;
        }
        if (forcePos != 0) {
            marker->m_Matrix.pos.x = pos->x;
            marker->m_Matrix.pos.y = pos->y;
            marker->m_Matrix.pos.z = pos->z;
        }
        if ((marker->m_nFlags & 0x20000ULL) &&
            ((playerPos->x - pos->x) * (playerPos->x - pos->x) + (playerPos->y - pos->y) * (playerPos->y - pos->y) < 10000.0f) &&
            IsPosInCurrentZone(pos)) {
            f32 gz = CWorld_FindGroundZFor3DCoord(pos->x, pos->y, pos->z + 1.0f, 0);
            if (gz != 0.0f) {
                marker->m_Matrix.pos.z = gz - size * 0.05f;
            }
            marker->m_nFlags &= ~0x20000ULL;
        }
    } else {
        if (marker->m_nIdentifier != 0) {
            FUN_0016bbe0(marker);
        }
        FUN_0016b9b8(size, pulseFraction, marker, id, type, r, g, b, a, pulsePeriod, rotateRate);
        if (type == 6 || type == 0 || type == 4) {
            if (((playerPos->x - pos->x) * (playerPos->x - pos->x) + (playerPos->y - pos->y) * (playerPos->y - pos->y) < 10000.0f) &&
                IsPosInCurrentZone(pos)) {
                f32 gz = CWorld_FindGroundZFor3DCoord(pos->x, pos->y, pos->z + 1.0f, 0);
                if (gz != 0.0f) {
                    pos->z = gz - size * 0.05f;
                }
                marker->m_nFlags &= ~0x20000ULL;
            } else {
                marker->m_nFlags |= 0x20000ULL;
            }
        }
        marker->m_fRotateZ = (brightness > 0.0f) ? brightness : marker->m_fSize;
        marker->m_Matrix.pos.x = pos->x;
        marker->m_Matrix.pos.y = pos->y;
        marker->m_Matrix.pos.z = pos->z;
        marker->m_Matrix.right.x = 1.0f; marker->m_Matrix.right.y = 0.0f; marker->m_Matrix.right.z = 0.0f;
        marker->m_Matrix.up.x = 0.0f;    marker->m_Matrix.up.y = 1.0f;    marker->m_Matrix.up.z = 0.0f;
        marker->m_Matrix.at.x = 0.0f;    marker->m_Matrix.at.y = 0.0f;    marker->m_Matrix.at.z = 1.0f;
        if (type == 4) {
            f32 c = GameCos(3.1415927f);
            f32 s = GameSin(3.1415927f);
            f32 ry = marker->m_Matrix.right.y;
            f32 uy = marker->m_Matrix.up.y;
            f32 ay = marker->m_Matrix.at.y;
            f32 py = marker->m_Matrix.pos.y;
            marker->m_Matrix.right.y = c * ry - s * marker->m_Matrix.right.z;
            marker->m_Matrix.right.z = s * ry + c * marker->m_Matrix.right.z;
            marker->m_Matrix.up.y = c * uy - s * marker->m_Matrix.up.z;
            marker->m_Matrix.up.z = s * uy + c * marker->m_Matrix.up.z;
            marker->m_Matrix.at.y = c * ay - s * marker->m_Matrix.at.z;
            marker->m_Matrix.at.z = s * ay + c * marker->m_Matrix.at.z;
            marker->m_Matrix.pos.y = c * py - s * marker->m_Matrix.pos.z;
            marker->m_Matrix.pos.z = s * py + c * marker->m_Matrix.pos.z;
            marker->m_Matrix.pos.x = pos->x;
            marker->m_Matrix.pos.y = pos->y;
            marker->m_Matrix.pos.z = pos->z;
        }
        if (type == 1 || type == 2 || type == 3 || type == 8) {
            if (type != 8) {
                if (camRange < 25.0f) {
                    f32 red = (camRange > 5.0f) ? size * (25.0f - camRange) * 0.3f * 0.05f : size * 0.3f;
                    marker->m_fStdSize = size - red;
                } else {
                    marker->m_fStdSize = size;
                }
                pos->z += marker->m_fStdSize * pulse * 0.25f;
            }
            if (dir != NULL) {
                AlignMarkerMatrix(marker, pos, dir, type);
            }
            marker->m_Matrix.pos.x = pos->x;
            marker->m_Matrix.pos.y = pos->y;
            marker->m_Matrix.pos.z = pos->z;
            if (type != 8) {
                marker->m_fSize = marker->m_fStdSize - pulseFraction * marker->m_fStdSize * pulse;
            }
        } else if (type == 6) {
            if (camRange < size + 12.0f) {
                if (camRange > size + 1.0f) {
                    marker->m_a = (u8)((s32)((f32)a * (1.0f - ((size + 12.0f) - camRange) * 0.06363636f)));
                } else {
                    marker->m_a = (u8)((s32)((f32)a * 0.3f));
                }
            } else {
                marker->m_a = a;
            }
        }
        if (marker->m_pMatrix != NULL) {
            *marker->m_pMatrix = marker->m_Matrix;
        }
    }

    marker->m_nFlags = (marker->m_nFlags & ~0x40000ULL) | 0x10000ULL | (((u64)(active & 1)) << 18);
    return marker;
}

extern "C" C3dMarker* FUN_0016eb38(f32 size, f32 pulseFraction, u32 id, u16 type, CVectorPad* pos, u8 r, u8 g, u8 b, u8 a, u16 pulsePeriod) {
    C3dMarker* ret = FUN_0016c4b0(size, pulseFraction, 0.0f, id, type, pos, r, g, b, a, pulsePeriod, 1, NULL, 0, 0);
    FUN_0016c4b0(size * 0.93f, pulseFraction, 0.0f, id, type, pos, r, g, b, a, pulsePeriod, -1, NULL, 0, 0);
    return ret;
}

#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_0016c020);

INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_0016c4b0);

INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_0016eb38);
#endif

#ifdef NON_MATCHING
extern "C" C3dMarker* FUN_0016ec68(u32 oldId, u32 newId, u8 forcePos, u8 active) {
    for (s32 i = 0; i < 32; i++) {
        if (C3dMarkers::m_aMarkerArray[i].m_nIdentifier == oldId) {
            CVector pos;
            pos.x = C3dMarkers::m_aMarkerArray[i].m_Matrix.pos.x;
            pos.y = C3dMarkers::m_aMarkerArray[i].m_Matrix.pos.y;
            pos.z = C3dMarkers::m_aMarkerArray[i].m_Matrix.pos.z;
            return FUN_0016c4b0(C3dMarkers::m_aMarkerArray[i].m_fSize, C3dMarkers::m_aMarkerArray[i].m_fPulseFraction, 100.0f, newId,
                                C3dMarkers::m_aMarkerArray[i].m_nType, (CVectorPad*)&pos, C3dMarkers::m_aMarkerArray[i].m_r, C3dMarkers::m_aMarkerArray[i].m_g,
                                C3dMarkers::m_aMarkerArray[i].m_b, C3dMarkers::m_aMarkerArray[i].m_a, C3dMarkers::m_aMarkerArray[i].m_nPulsePeriod,
                                C3dMarkers::m_aMarkerArray[i].m_rate.m_nRotateRate, NULL, forcePos, active);
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_0016ec68);
#endif

INCLUDE_ASM("asm/nonmatchings/specialfx", func_0016ED20);

#ifdef NON_MATCHING
extern "C" void FUN_0016ed30(s32 initialize_p, s32 priority) {
    if (priority == 0xFFFF && initialize_p != 0) {
        for (s32 i = 15; i >= 0; i--) {
        }
        for (s32 i = 7; i >= 0; i--) {
        }
        for (s32 i = 3; i >= 0; i--) {
            for (s32 j = 2; j >= 0; j--) {
            }
            for (s32 j = 2; j >= 0; j--) {
            }
        }
        for (s32 i = 31; i >= 0; i--) {
        }
        for (s32 i = 31; i >= 0; i--) {
        }
        for (s32 i = 31; i >= 0; i--) {
            C3dMarkers::m_aMarkerArray[i].m_pMatrix = NULL;
            C3dMarkers::m_aMarkerArray[i].m_nFlags &= ~1ULL;
        }
        for (s32 i = 15; i >= 0; i--) {
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/specialfx", FUN_0016ed30);
#endif

extern "C" void FUN_0016eea0(void) {
    FUN_0016ed30(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/specialfx", func_0016EEC0);
