#include "common.h"
#include "CVector.h"
#include "CMatrix.h"
#include "CRect.h"

struct CRGBA {
    u8 r, g, b, a;
};

extern "C" {
    void CTxdStore_PushCurrentTxd(void) __asm__("FUN_003a5b40");
    s32 CTxdStore_FindTxdSlot(const char* name) __asm__("FUN_003a5830");
    void CTxdStore_SetCurrentTxd(s32 slot) __asm__("FUN_003a5ad8");
    void CTxdStore_PopCurrentTxd(void) __asm__("FUN_003a5b68");
    void* RwTextureRead(const char* name, const char* mask) __asm__("FUN_00346c80");

    f32 GameSin(f32 x) __asm__("FUN_0044a2d0");
    f32 GameCos(f32 x) __asm__("FUN_0044a0e0");
    f32 Acos(f32 x) __asm__("FUN_0044a448");
    f32 Tan(f32 x) __asm__("FUN_0044a3c0");
    f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648");
    u32 FloatToInt(f32 x) __asm__("FUN_0030c984");

    s32 Game_CanSeeWaterFromCurrArea(void) __asm__("FUN_003bacc0");
    void RwRenderStateSet(s32 state, u32 val) __asm__("FUN_00175198");
    void CSprite_InitSpriteBuffer(void) __asm__("FUN_0039fed8");
    void CSprite_FlushSpriteBuffer(void) __asm__("FUN_0039fde8");
    s32 CSprite_CalcScreenCoors(CVectorPad* world, CVectorPad* screen, f32* szx, f32* szy, s32 check) __asm__("FUN_0039fc48");
    void CSprite_RenderBufferedOneXLUSprite(f32 x, f32 y, f32 z, f32 w, f32 h, f32 rhw, u8 r, u8 g, u8 b, u8 a, u8 fog) __asm__("FUN_003a03a8");
    void CSprite_RenderBufferedOneXLUSpriteClipped(f32 x, f32 y, f32 z, f32 w, f32 h, f32 rhw, u8 r, u8 g, u8 b, u8 a, u8 fog) __asm__("FUN_0039ff48");
    void CSprite_RenderBufferedOneXLUSprite_Rotate_Dimension(f32 x, f32 y, f32 z, f32 w, f32 h, f32 rhw, f32 rot, u8 r, u8 g, u8 b, u8 a, u8 fog) __asm__("FUN_003a18f0");
    void CSprite_RenderBufferedOneXLUSprite_Rotate_2Colours(f32 x, f32 y, f32 z, f32 w, f32 h, f32 u, f32 v, f32 rhw, u8 tr, u8 tg, u8 tb, u8 br, u8 bg, u8 bb, u8 alpha) __asm__("FUN_003a22a0");
    void CSprite_RenderBufferedOneXLUSprite_Rotate_Aspect(f32 x, f32 y, f32 z, f32 w, f32 h, f32 rhw, f32 rot, u8 r, u8 g, u8 b, u8 a, u8 fog) __asm__("FUN_003a07d8");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");

    void SetRGBA(CRGBA* col, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_003287d8");
    void CRect_Init(f32 left, f32 top, f32 right, f32 bottom, CRect* rect) __asm__("FUN_002bf1d8");
    void CSprite2d_DrawRectGradient(CRect* rect, CRGBA* c1, CRGBA* c2, CRGBA* c3, CRGBA* c4) __asm__("FUN_003e0c18");
    void CSprite2d_DrawAnyRect(f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4, CRGBA* c1, CRGBA* c2, CRGBA* c3, CRGBA* c4) __asm__("FUN_003e0c90");
    f32 CSprite_CalcHorizonCoors(void) __asm__("FUN_0039fd60");

    void CClouds_Init(void) __asm__("FUN_0018ccd8");
    void CClouds_Update(void) __asm__("FUN_0018cd88");
    void CClouds_Render(void) __asm__("FUN_0018ce80");
    s32 CClouds_UseDarkBackground(void) __asm__("FUN_0018dd90");
    void CClouds_RenderBackground(s16 topred, s16 topgreen, s16 topblue, s16 botred, s16 botgreen, s16 botblue, s16 alpha) __asm__("FUN_0018ddc0");
    void CClouds_RenderHorizon(void) __asm__("FUN_0018e380");
}

extern void* gpCloudTex[5] __asm__("D_004E4838");
extern u8 CClouds_bCloudOnScreen[37] __asm__("D_004E4850");
extern CRGBA CClouds_ms_colourTop __asm__("D_004E4820");
extern CRGBA CClouds_ms_colourBottom __asm__("D_004E4828");
extern CRGBA CClouds_ms_colourBkGrd __asm__("D_004E4830");

extern f32 CClouds_CloudRotation __asm__("D_004CD2B0");
extern u32 CClouds_IndividualRotation __asm__("D_004CD2B4");
extern f32 CClouds_ms_cameraRoll __asm__("D_004CD2B8");
extern f32 CClouds_ms_HorizonTilt __asm__("D_004CD2BC");
extern f32 CClouds_ms_horizonZ __asm__("D_004CD2C0");

extern f32 Wind __asm__("D_004CD2A4");
extern f32 ms_fTimeStep __asm__("D_004CD110");
extern f32 Foggyness __asm__("D_004CD14C");
extern f32 CloudCoverage __asm__("D_004CD2C8");
extern f32 CWeather_ExtraSunnyness __asm__("D_004CD2CC");
extern u8 ms_nGameClockHours __asm__("D_004CD148");
extern u8 ms_nGameClockMinutes __asm__("D_004CD149");
extern u16 ms_nGameClockSeconds __asm__("D_004CD2C4");

extern CMatrix TheCamera __asm__("D_006F44D0");
extern f32 TheCamera_Orientation __asm__("D_006F4CB8");
extern f32 TheCamera_m_matrix_up_x __asm__("D_006F44E0");
extern f32 TheCamera_m_matrix_up_y __asm__("D_006F44E4");
extern f32 TheCamera_m_matrix_up_z __asm__("D_006F44E8");
extern f32 TheCamera_m_matrix_at_x __asm__("D_006F44F0");
extern f32 TheCamera_m_matrix_at_y __asm__("D_006F44F4");
extern f32 TheCamera_m_matrix_at_z __asm__("D_006F44F8");
extern f32 TheCamera_m_matrix_pos_x __asm__("D_006F4500");
extern f32 TheCamera_m_matrix_pos_y __asm__("D_006F4504");
extern f32 TheCamera_m_matrix_pos_z __asm__("D_006F4508");
extern f32 TheCamera_m_matrix_pos_w __asm__("D_006F450C");
extern u8 TheCamera_ActiveCam __asm__("D_006F4520");
extern u8 Camera_ActiveCamScreenScaleData[] __asm__("D_006F4678");

extern s32 CCoronas_SunBlockedByClouds __asm__("D_004878AC");
extern f32 CCoronas_SunScreenX __asm__("D_004878A4");
extern f32 CCoronas_SunScreenY __asm__("D_004878A8");
extern s32 CCoronas_MoonSize __asm__("D_004878B4");
extern u32* gpCoronaTexture __asm__("D_00487758");
extern u32* gpCoronaTexture2 __asm__("D_00487760");
extern s32 gRenderGroupActive __asm__("D_00488370");
extern u8* gTimeCycle __asm__("D_00486838");

extern f32 LowCloudsX[12] __asm__("D_00486180");
extern f32 LowCloudsY[12] __asm__("D_004861B0");
extern f32 LowCloudsZ[12] __asm__("D_004861E0");
extern f32 CoorsOffsetX[37] __asm__("D_00486210");
extern f32 CoorsOffsetY[37] __asm__("D_004862A8");
extern f32 CoorsOffsetZ[37] __asm__("D_00486340");
extern f32 StarCoorsX[9] __asm__("D_004863D8");
extern f32 StarCoorsY[9] __asm__("D_00486400");
extern f32 StarSizes[9] __asm__("D_00486428");

extern const char CloudTxdName[] __asm__("D_004A6800");
extern const char CloudTexName1[] __asm__("D_004A6810");
extern const char CloudTexName2[] __asm__("D_004A6818");
extern const char CloudTexName3[] __asm__("D_004A6820");
extern const char CloudTexHilitName[] __asm__("D_004A6828");
extern const char CloudTexMaskedName[] __asm__("D_004A6838");

void CClouds_Init(void) {
    CTxdStore_PushCurrentTxd();
    CTxdStore_SetCurrentTxd(CTxdStore_FindTxdSlot(CloudTxdName));
    gpCloudTex[0] = RwTextureRead(CloudTexName1, 0);
    gpCloudTex[1] = RwTextureRead(CloudTexName2, 0);
    gpCloudTex[2] = RwTextureRead(CloudTexName3, 0);
    gpCloudTex[3] = RwTextureRead(CloudTexHilitName, 0);
    gpCloudTex[4] = RwTextureRead(CloudTexMaskedName, 0);
    CTxdStore_PopCurrentTxd();
    CClouds_CloudRotation = 0.0f;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CClouds_Update(void) {
    f32 s = GameSin(TheCamera_Orientation - 0.85f);
    CClouds_CloudRotation += s * (Wind * 0.001f);
    CClouds_IndividualRotation = FloatToInt((f32)CClouds_IndividualRotation + (ms_fTimeStep * Wind * 0.5f + 0.3f) * 60.0f);
}

void CClouds_Render(void) {
    if (!Game_CanSeeWaterFromCurrArea()) {
        return;
    }

    CCoronas_SunBlockedByClouds = 0;
    f32 rot_sin = GameSin(CClouds_CloudRotation);
    f32 rot_cos = GameCos(CClouds_CloudRotation);

    RwRenderStateSet(6, 0);
    RwRenderStateSet(4, 0);
    RwRenderStateSet(10, 1);
    RwRenderStateSet(8, 2);
    RwRenderStateSet(9, 2);
    CSprite_InitSpriteBuffer();

    f32 minute = (f32)(ms_nGameClockMinutes + ms_nGameClockHours * 60) + (f32)ms_nGameClockSeconds * 0.016666668f;
    f32 diff = minute - 180.0f;
    s32 moonfadeout = (s32)(diff < 0.0f ? -diff : diff);
    if (moonfadeout < 180) {
        f32 coverage = Foggyness > CloudCoverage ? Foggyness : CloudCoverage;
        CVectorPad worldpos;
        CVectorPad screenpos;
        f32 szx, szy;
        worldpos.x = TheCamera_m_matrix_pos_x + 0.0f;
        worldpos.y = TheCamera_m_matrix_pos_y - 100.0f;
        worldpos.z = TheCamera_m_matrix_pos_z + 15.0f;
        if (CSprite_CalcScreenCoors(&worldpos, &screenpos, &szx, &szy, 0)) {
            f32 rhw = 1.0f / screenpos.z;
            RwRenderStateSet(1, *gpCoronaTexture2);
            u8 brightness = (s32)((180 - moonfadeout) * (1.0f - coverage)) & 0xFF;
            f32 mult = ((f32)CCoronas_MoonSize + (f32)CCoronas_MoonSize + 4.0f) * *(f32*)&Camera_ActiveCamScreenScaleData[TheCamera_ActiveCam * 0x270];
            CSprite_RenderBufferedOneXLUSprite(screenpos.x, screenpos.y, screenpos.z, szx * mult, szy * mult, rhw, brightness, brightness, brightness, 255, 255);
        }
    }

    s32 starintens;
    if (ms_nGameClockHours < 22 && ms_nGameClockHours > 5) {
        starintens = 0;
    } else if (ms_nGameClockHours < 23 && ms_nGameClockHours > 4) {
        if (ms_nGameClockHours == 22) {
            starintens = (s32)(ms_nGameClockMinutes * 255) / 60;
        } else {
            starintens = (s32)((60 - ms_nGameClockMinutes) * 255) / 60;
        }
    } else {
        starintens = 255;
    }

    if (starintens != 0) {
        f32 coverage = Foggyness > CloudCoverage ? Foggyness : CloudCoverage;
        s32 brightness = (s32)((f32)starintens * (1.0f - coverage));
        RwRenderStateSet(1, *gpCoronaTexture);
        for (s32 i = 0; i < 11; i++) {
            CVectorPad worldpos;
            CVectorPad screenpos;
            f32 szx, szy;
            f32 px = 100.0f;
            if (i > 8) {
                px = -px;
            }
            worldpos.x = TheCamera_m_matrix_pos_x + px;
            worldpos.y = (TheCamera_m_matrix_pos_y + 0.0f) - StarCoorsX[i % 9] * 90.0f;
            worldpos.z = 10.0f + TheCamera_m_matrix_pos_z + StarCoorsY[i % 9] * 80.0f;
            if (CSprite_CalcScreenCoors(&worldpos, &screenpos, &szx, &szy, 0)) {
                f32 rhw = 1.0f / screenpos.z;
                u8 c = (s32)((f32)brightness * (1.0f - (f32)(GetRandomNumber() & 0x1F) * 0.015f)) & 0xFF;
                CSprite_RenderBufferedOneXLUSpriteClipped(screenpos.x, screenpos.y, screenpos.z, StarSizes[i % 9] * szx * 0.8f, StarSizes[i % 9] * szy * 0.8f, rhw, c, c, c, 255, 255);
            }
        }
        CSprite_FlushSpriteBuffer();

        RwRenderStateSet(1, *gpCoronaTexture);
        CVectorPad worldpos;
        CVectorPad screenpos;
        f32 szx, szy;
        worldpos.x = TheCamera_m_matrix_pos_x + 100.0f;
        worldpos.y = TheCamera_m_matrix_pos_y + 0.0f - 90.0f;
        worldpos.z = TheCamera_m_matrix_pos_z + 10.0f;
        if (CSprite_CalcScreenCoors(&worldpos, &screenpos, &szx, &szy, 0)) {
            f32 rhw = 1.0f / screenpos.z;
            u8 c = (s32)((f32)brightness * ((f32)(GetRandomNumber() & 0x7F) * 0.0015625f + 0.5f)) & 0xFF;
            CSprite_RenderBufferedOneXLUSprite(screenpos.x, screenpos.y, screenpos.z, szx * 5.0f, szy * 5.0f, rhw, c, c, c, 255, 255);
        }
    }

    f32 maxcov = Foggyness > CloudCoverage ? Foggyness : CloudCoverage;
    f32 lowcloudintensity = 1.0f - (maxcov > CWeather_ExtraSunnyness ? maxcov : CWeather_ExtraSunnyness);
    s32 lcr = *(s32*)&gTimeCycle[0x3320];
    s32 lcg = *(s32*)&gTimeCycle[0x3324];
    u8 b = (s32)((f32)*(s32*)&gTimeCycle[0x3328] * lowcloudintensity) & 0xFF;

    for (s32 cloudtype = 0; cloudtype < 3; cloudtype++) {
        RwRenderStateSet(1, (u32)gpCloudTex[cloudtype]);
        for (s32 i = cloudtype; i < 12; i += 3) {
            CVectorPad worldpos;
            CVectorPad screenpos;
            f32 szx, szy;
            worldpos.x = TheCamera_m_matrix_pos_x + LowCloudsX[i] * 800.0f;
            worldpos.y = TheCamera_m_matrix_pos_y + LowCloudsY[i] * 800.0f;
            worldpos.z = LowCloudsZ[i] * 60.0f + 40.0f;
            worldpos.pad = TheCamera_m_matrix_pos_w;
            if (CSprite_CalcScreenCoors(&worldpos, &screenpos, &szx, &szy, 0)) {
                CSprite_RenderBufferedOneXLUSprite_Rotate_Dimension(screenpos.x, screenpos.y, screenpos.z, szx * 320.0f, szy * 40.0f, 1.0f / screenpos.z, CClouds_ms_cameraRoll, (s32)((f32)lcr * lowcloudintensity) & 0xFF, (s32)((f32)lcg * lowcloudintensity) & 0xFF, b, 255, 255);
            }
        }
        CSprite_FlushSpriteBuffer();
    }

    u8 fluffyalpha = (s32)(160.0f - (Foggyness > CWeather_ExtraSunnyness ? Foggyness : CWeather_ExtraSunnyness) * 160.0f) & 0xFF;
    if (fluffyalpha != 0) {
        f32 sundist = 0.0f;
        f32 hilight = 0.0f;
        f32 dx = 0.0f;
        f32 dy = 0.0f;

        RwRenderStateSet(8, 5);
        RwRenderStateSet(9, 6);
        RwRenderStateSet(1, (u32)gpCloudTex[4]);

        for (s32 i = 0; i < 37; i++) {
            CVectorPad worldpos;
            CVectorPad screenpos;
            f32 szx, szy;
            f32 px = CoorsOffsetX[i] + CoorsOffsetX[i];
            f32 py = CoorsOffsetY[i] + CoorsOffsetY[i];
            worldpos.x = TheCamera_m_matrix_pos_x + rot_cos * px + rot_sin * py;
            worldpos.y = TheCamera_m_matrix_pos_y + (rot_sin * px - rot_cos * py);
            worldpos.z = CoorsOffsetZ[i] * 40.0f + 40.0f;
            worldpos.pad = TheCamera_m_matrix_pos_w;
            if (!CSprite_CalcScreenCoors(&worldpos, &screenpos, &szx, &szy, 0)) {
                CClouds_bCloudOnScreen[i] = 0;
            } else {
                dx = screenpos.x - CCoronas_SunScreenX;
                dy = screenpos.y - CCoronas_SunScreenY;
                sundist = __builtin_sqrtf(dx * dx + dy * dy);
                u8 tr = gTimeCycle[0x332C];
                u8 tg = gTimeCycle[0x3330];
                u8 tb = gTimeCycle[0x3334];
                u8 br = gTimeCycle[0x3338];
                u8 bg = gTimeCycle[0x333C];
                u8 bb = gTimeCycle[0x3340];
                if (sundist < 480.0f) {
                    f32 cov = Foggyness > CloudCoverage ? Foggyness : CloudCoverage;
                    hilight = (1.0f - sundist * 0.0020833334f) * (1.0f - cov);
                    f32 inv = 1.0f - hilight;
                    f32 h190 = hilight * 190.0f;
                    tr = (s32)((f32)tr * inv + hilight * 255.0f) & 0xFF;
                    tg = (s32)((f32)tg * inv + h190) & 0xFF;
                    tb = (s32)((f32)tb * inv + h190) & 0xFF;
                    br = (s32)((f32)br * inv + hilight * 255.0f) & 0xFF;
                    bg = (s32)((f32)bg * inv + h190) & 0xFF;
                    bb = (s32)((f32)bb * inv + h190) & 0xFF;
                    if (sundist < 64.0f) {
                        CCoronas_SunBlockedByClouds = 1;
                    }
                } else {
                    hilight = 0.0f;
                }
                CSprite_RenderBufferedOneXLUSprite_Rotate_2Colours(screenpos.x, screenpos.y, screenpos.z, szx * 55.0f, szy * 55.0f, 0.0f, -1.0f, 1.0f / screenpos.z, tr, tg, tb, br, bg, bb, fluffyalpha);
                CClouds_bCloudOnScreen[i] = 1;
            }
        }
        CSprite_FlushSpriteBuffer();

        RwRenderStateSet(8, 2);
        RwRenderStateSet(9, 2);
        RwRenderStateSet(1, (u32)gpCloudTex[3]);
        for (s32 i = 0; i < 37; i++) {
            CVectorPad worldpos;
            CVectorPad screenpos;
            f32 szx, szy;
            f32 px = CoorsOffsetX[i] + CoorsOffsetX[i];
            f32 py = CoorsOffsetY[i] + CoorsOffsetY[i];
            worldpos.x = TheCamera_m_matrix_pos_x + rot_cos * px + rot_sin * py;
            worldpos.y = TheCamera_m_matrix_pos_y + (rot_sin * px - rot_cos * py);
            worldpos.z = CoorsOffsetZ[i] * 40.0f + 40.0f;
            worldpos.pad = TheCamera_m_matrix_pos_w;
            if (CClouds_bCloudOnScreen[i] && CSprite_CalcScreenCoors(&worldpos, &screenpos, &szx, &szy, 0) && hilight > 0.0f) {
                f32 ang = CVectorAtan2(dy, dx);
                if (ang < 0.0f) {
                    ang += 6.2831855f;
                }
                if (sundist < 213.0f) {
                    CSprite_RenderBufferedOneXLUSprite_Rotate_Aspect(screenpos.x, screenpos.y, screenpos.z, szx * 30.0f, szy * 30.0f, 1.0f / screenpos.z, (1.7f - ang) + CClouds_ms_cameraRoll, (s32)(hilight * 200.0f) & 0xFF, 0, 0, 255, 255);
                }
            }
        }
        CSprite_FlushSpriteBuffer();
    }

    RwRenderStateSet(10, 0);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(8, 5);
    RwRenderStateSet(9, 6);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/clouds", FUN_0018cd88);
INCLUDE_ASM("asm/nonmatchings/clouds", FUN_0018ce80);
#endif

s32 CClouds_UseDarkBackground(void) {
    return TheCamera_m_matrix_up_z < -0.9f;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CClouds_RenderBackground(s16 topred, s16 topgreen, s16 topblue, s16 botred, s16 botgreen, s16 botblue, s16 alpha) {
    gRenderGroupActive = 0;
    RwRenderStateSet(8, 2);
    RwRenderStateSet(9, 1);

    CVector right;
    CVector& up = *(CVector*)&TheCamera.at;
    CVector& fwd = *(CVector*)&TheCamera.up;
    right.x = up.y * fwd.z - up.z * fwd.y;
    right.y = up.z * fwd.x - up.x * fwd.z;
    right.z = up.x * fwd.y - up.y * fwd.x;

    f32 lenSq = right.x * right.x + right.y * right.y + right.z * right.z;
    if (lenSq <= 0.0f) {
        right.x = 1.0f;
    } else {
        f32 invLen = 1.0f / __builtin_sqrtf(lenSq);
        right.x *= invLen;
        right.y *= invLen;
        right.z *= invLen;
    }

    f32 c = __builtin_sqrtf(right.x * right.x + right.y * right.y);
    if (c > 1.0f) {
        c = 1.0f;
    }
    if (c < -1.0f) {
        c = -1.0f;
    }
    CClouds_ms_cameraRoll = Acos(c);
    if (right.z < 0.0f) {
        CClouds_ms_cameraRoll = -CClouds_ms_cameraRoll;
    }
    CClouds_ms_HorizonTilt = Tan(CClouds_ms_cameraRoll) * 320.0f;

    if (CClouds_UseDarkBackground()) {
        CClouds_ms_colourTop.r = 50;
        CClouds_ms_colourTop.g = 50;
        CClouds_ms_colourTop.b = 50;
        CClouds_ms_colourTop.a = 255;
        CClouds_ms_colourBottom.r = 50;
        CClouds_ms_colourBottom.g = 50;
        CClouds_ms_colourBottom.b = 50;
        CClouds_ms_colourBottom.a = 255;
        CRect r;
        CRect_Init(0.0f, 0.0f, 640.0f, 448.0f, &r);
        CSprite2d_DrawRectGradient(&r, &CClouds_ms_colourBottom, &CClouds_ms_colourBottom, &CClouds_ms_colourTop, &CClouds_ms_colourTop);
    } else {
        CRGBA bg;
        SetRGBA(&bg, 32, 32, 32, 255);
        CRect r;
        CRect_Init(0.0f, 0.0f, 640.0f, 448.0f, &r);
        CSprite2d_DrawRectGradient(&r, &bg, &bg, &bg, &bg);

        s32 fogr = (topred + 2 * botred) / 3;
        s32 fogg = (topgreen + 2 * botgreen) / 3;
        s32 fogb = (topblue + 2 * botblue) / 3;

        CClouds_ms_horizonZ = CSprite_CalcHorizonCoors();

        CClouds_ms_colourTop.r = topred;
        CClouds_ms_colourTop.g = topgreen;
        CClouds_ms_colourTop.b = topblue;
        CClouds_ms_colourTop.a = alpha;

        CClouds_ms_colourBottom.r = botred;
        CClouds_ms_colourBottom.g = botgreen;
        CClouds_ms_colourBottom.b = botblue;
        CClouds_ms_colourBottom.a = alpha;

        f32 botright = CClouds_ms_horizonZ - CClouds_ms_HorizonTilt;
        f32 botleft = CClouds_ms_horizonZ + CClouds_ms_HorizonTilt;
        f32 topright = botright - 224.0f;
        f32 topleft = botleft - 224.0f;

        CSprite2d_DrawAnyRect(0.0f, topleft, 640.0f, topright, 0.0f, botleft, 640.0f, botright, &CClouds_ms_colourTop, &CClouds_ms_colourTop, &CClouds_ms_colourBottom, &CClouds_ms_colourBottom);

        CClouds_ms_colourTop.r = fogr;
        CClouds_ms_colourTop.g = fogg;
        CClouds_ms_colourTop.b = fogb;
        CClouds_ms_colourTop.a = alpha;

        topright = CClouds_ms_horizonZ - CClouds_ms_HorizonTilt;
        topleft = CClouds_ms_horizonZ + CClouds_ms_HorizonTilt;
        botright = topright + 4.0f;
        botleft = topleft + 4.0f;

        CSprite2d_DrawAnyRect(0.0f, topleft, 640.0f, topright, 0.0f, botleft, 640.0f, botright, &CClouds_ms_colourTop, &CClouds_ms_colourTop, &CClouds_ms_colourTop, &CClouds_ms_colourTop);

        f32 hleft = CClouds_ms_horizonZ + CClouds_ms_HorizonTilt - 224.0f;
        f32 hright = CClouds_ms_horizonZ - CClouds_ms_HorizonTilt - 224.0f;
        if (hleft > 0.0f || hright > 0.0f) {
            CClouds_ms_colourTop.r = topred;
            CClouds_ms_colourTop.g = topgreen;
            CClouds_ms_colourTop.b = topblue;
            CClouds_ms_colourTop.a = alpha;

            f32 tilt = CClouds_ms_HorizonTilt < 0.0f ? -CClouds_ms_HorizonTilt : CClouds_ms_HorizonTilt;
            if (CClouds_ms_horizonZ - tilt - 224.0f > 448.0f) {
                CSprite2d_DrawAnyRect(0.0f, 0.0f, 640.0f, 0.0f, 0.0f, 448.0f, 640.0f, 448.0f, &CClouds_ms_colourTop, &CClouds_ms_colourTop, &CClouds_ms_colourTop, &CClouds_ms_colourTop);
            } else {
                f32 tl = CClouds_ms_horizonZ + CClouds_ms_HorizonTilt - 896.0f;
                f32 tr = CClouds_ms_horizonZ - CClouds_ms_HorizonTilt - 896.0f;
                if (tl > 0.0f) tl = 0.0f;
                if (tr > 0.0f) tr = 0.0f;
                CSprite2d_DrawAnyRect(0.0f, tl, 640.0f, tr, 0.0f, hleft, 640.0f, hright, &CClouds_ms_colourTop, &CClouds_ms_colourTop, &CClouds_ms_colourTop, &CClouds_ms_colourTop);
            }
        }

        CClouds_ms_colourTop.r = fogr;
        CClouds_ms_colourTop.g = fogg;
        CClouds_ms_colourTop.b = fogb;
        CClouds_ms_colourBottom.r = fogr;
        CClouds_ms_colourBottom.g = fogg;
        CClouds_ms_colourBottom.b = fogb;
    }

    gRenderGroupActive = 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/clouds", FUN_0018ddc0);
#endif

#define Max(a,b) ((a) > (b) ? (a) : (b))

void CClouds_RenderHorizon(void) {
    if (CClouds_UseDarkBackground()) {
        return;
    }

    CClouds_ms_colourBottom.a = 230;
    CClouds_ms_colourTop.a = 80;

    CSprite2d_DrawAnyRect(0.0f, CClouds_ms_horizonZ + CClouds_ms_HorizonTilt, 640.0f, CClouds_ms_horizonZ - CClouds_ms_HorizonTilt,
                 0.0f, CClouds_ms_horizonZ + CClouds_ms_HorizonTilt + 4.0f, 640.0f, CClouds_ms_horizonZ - CClouds_ms_HorizonTilt + 4.0f,
                 &CClouds_ms_colourTop, &CClouds_ms_colourTop, &CClouds_ms_colourBottom, &CClouds_ms_colourBottom);

    CClouds_ms_colourBkGrd.r = 100;
    CClouds_ms_colourBkGrd.g = 100;
    CClouds_ms_colourBkGrd.b = 100;
    CClouds_ms_colourBkGrd.a = 0;

    f32 botleft = CClouds_ms_horizonZ + CClouds_ms_HorizonTilt + 32.0f + 4.0f;
    f32 botright = CClouds_ms_horizonZ - CClouds_ms_HorizonTilt + 32.0f + 4.0f;

    CSprite2d_DrawAnyRect(0.0f, CClouds_ms_horizonZ + CClouds_ms_HorizonTilt + 4.0f, 640.0f, CClouds_ms_horizonZ - CClouds_ms_HorizonTilt + 4.0f,
                 0.0f, botleft, 640.0f, botright,
                 &CClouds_ms_colourBottom, &CClouds_ms_colourBottom, &CClouds_ms_colourBkGrd, &CClouds_ms_colourBkGrd);

    if (CClouds_ms_colourBkGrd.a != 0) {
        CSprite2d_DrawAnyRect(0.0f, botleft, 640.0f, botright,
                     0.0f, (f32)(s32)Max(botleft, 448.0f), 640.0f, (f32)(s32)Max(botright, 448.0f),
                     &CClouds_ms_colourBkGrd, &CClouds_ms_colourBkGrd, &CClouds_ms_colourBkGrd, &CClouds_ms_colourBkGrd);
    }
}
