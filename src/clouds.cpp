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

    s32 FUN_003bacc0(void);
    void RwRenderStateSet(s32 state, u32 val) __asm__("FUN_00175198");
    void FUN_0039fed8(void);
    void FUN_0039fde8(void);
    s32 CSprite_CalcScreenCoors(CVectorPad* world, CVectorPad* screen, f32* szx, f32* szy, s32 check) __asm__("FUN_0039fc48");
    void CSprite_RenderBufferedOneXLUSprite(f32 x, f32 y, f32 z, f32 w, f32 h, f32 rhw, u8 r, u8 g, u8 b, u8 a, u8 fog) __asm__("FUN_003a03a8");
    void FUN_0039ff48(f32 x, f32 y, f32 z, f32 w, f32 h, f32 rhw, u8 r, u8 g, u8 b, u8 a, u8 fog);
    void FUN_003a18f0(f32 x, f32 y, f32 z, f32 w, f32 h, f32 rhw, f32 rot, u8 r, u8 g, u8 b, u8 a, u8 fog);
    void FUN_003a22a0(f32 x, f32 y, f32 z, f32 w, f32 h, f32 u, f32 v, f32 rhw, u8 tr, u8 tg, u8 tb, u8 br, u8 bg, u8 bb, u8 alpha);
    void FUN_003a07d8(f32 x, f32 y, f32 z, f32 w, f32 h, f32 rhw, f32 rot, u8 r, u8 g, u8 b, u8 a, u8 fog);
    u32 GetRandomNumber(void) __asm__("FUN_00408058");

    void SetRGBA(CRGBA* col, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_003287d8");
    void CRect_Init(f32 left, f32 top, f32 right, f32 bottom, CRect* rect) __asm__("FUN_002bf1d8");
    void FUN_003e0c18(CRect* rect, CRGBA* c1, CRGBA* c2, CRGBA* c3, CRGBA* c4);
    void FUN_003e0c90(f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4, CRGBA* c1, CRGBA* c2, CRGBA* c3, CRGBA* c4);
    f32 FUN_0039fd60(void);

    void FUN_0018ccd8(void);
    void FUN_0018cd88(void);
    void FUN_0018ce80(void);
    s32 FUN_0018dd90(void);
    void FUN_0018ddc0(s16 topred, s16 topgreen, s16 topblue, s16 botred, s16 botgreen, s16 botblue, s16 alpha);
    void FUN_0018e380(void);
}

extern void* D_004E4838[5];
extern u8 D_004E4850[37];
extern CRGBA D_004E4820;
extern CRGBA D_004E4828;
extern CRGBA D_004E4830;

extern f32 D_004CD2B0;
extern u32 D_004CD2B4;
extern f32 D_004CD2B8;
extern f32 D_004CD2BC;
extern f32 D_004CD2C0;

extern f32 Wind __asm__("D_004CD2A4");
extern f32 ms_fTimeStep __asm__("D_004CD110");
extern f32 Foggyness __asm__("D_004CD14C");
extern f32 CloudCoverage __asm__("D_004CD2C8");
extern f32 D_004CD2CC;
extern u8 ms_nGameClockHours __asm__("D_004CD148");
extern u8 ms_nGameClockMinutes __asm__("D_004CD149");
extern u16 ms_nGameClockSeconds __asm__("D_004CD2C4");

extern CMatrix TheCamera __asm__("D_006F44D0");
extern f32 TheCamera_Orientation __asm__("D_006F4CB8");
extern f32 TheCamera_m_matrix_up_x __asm__("D_006F44E0");
extern f32 TheCamera_m_matrix_up_y __asm__("D_006F44E4");
extern f32 TheCamera_m_matrix_up_z __asm__("D_006F44E8");
extern f32 D_006F44F0;
extern f32 D_006F44F4;
extern f32 D_006F44F8;
extern f32 TheCamera_m_matrix_pos_x __asm__("D_006F4500");
extern f32 TheCamera_m_matrix_pos_y __asm__("D_006F4504");
extern f32 TheCamera_m_matrix_pos_z __asm__("D_006F4508");
extern f32 TheCamera_m_matrix_pos_w __asm__("D_006F450C");
extern u8 TheCamera_ActiveCam __asm__("D_006F4520");
extern u8 D_006F4678[];

extern s32 D_004878AC;
extern f32 D_004878A4;
extern f32 D_004878A8;
extern s32 D_004878B4;
extern u32* gpCoronaTexture __asm__("D_00487758");
extern u32* D_00487760;
extern s32 D_00488370;
extern u8* gTimeCycle __asm__("D_00486838");

extern f32 D_00486180[12];
extern f32 D_004861B0[12];
extern f32 D_004861E0[12];
extern f32 D_00486210[37];
extern f32 D_004862A8[37];
extern f32 D_00486340[37];
extern f32 D_004863D8[9];
extern f32 D_00486400[9];
extern f32 D_00486428[9];

extern const char D_004A6800[];
extern const char D_004A6810[];
extern const char D_004A6818[];
extern const char D_004A6820[];
extern const char D_004A6828[];
extern const char D_004A6838[];

void FUN_0018ccd8(void) {
    CTxdStore_PushCurrentTxd();
    CTxdStore_SetCurrentTxd(CTxdStore_FindTxdSlot(D_004A6800));
    D_004E4838[0] = RwTextureRead(D_004A6810, 0);
    D_004E4838[1] = RwTextureRead(D_004A6818, 0);
    D_004E4838[2] = RwTextureRead(D_004A6820, 0);
    D_004E4838[3] = RwTextureRead(D_004A6828, 0);
    D_004E4838[4] = RwTextureRead(D_004A6838, 0);
    CTxdStore_PopCurrentTxd();
    D_004CD2B0 = 0.0f;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_0018cd88(void) {
    f32 s = GameSin(TheCamera_Orientation - 0.85f);
    D_004CD2B0 += s * (Wind * 0.001f);
    D_004CD2B4 = FloatToInt((f32)D_004CD2B4 + (ms_fTimeStep * Wind * 0.5f + 0.3f) * 60.0f);
}

void FUN_0018ce80(void) {
    if (!FUN_003bacc0()) {
        return;
    }

    D_004878AC = 0;
    f32 rot_sin = GameSin(D_004CD2B0);
    f32 rot_cos = GameCos(D_004CD2B0);

    RwRenderStateSet(6, 0);
    RwRenderStateSet(4, 0);
    RwRenderStateSet(10, 1);
    RwRenderStateSet(8, 2);
    RwRenderStateSet(9, 2);
    FUN_0039fed8();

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
            RwRenderStateSet(1, *D_00487760);
            u8 brightness = (s32)((180 - moonfadeout) * (1.0f - coverage)) & 0xFF;
            f32 mult = ((f32)D_004878B4 + (f32)D_004878B4 + 4.0f) * *(f32*)(D_006F4678 + TheCamera_ActiveCam * 0x270);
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
            worldpos.y = (TheCamera_m_matrix_pos_y + 0.0f) - D_004863D8[i % 9] * 90.0f;
            worldpos.z = 10.0f + TheCamera_m_matrix_pos_z + D_00486400[i % 9] * 80.0f;
            if (CSprite_CalcScreenCoors(&worldpos, &screenpos, &szx, &szy, 0)) {
                f32 rhw = 1.0f / screenpos.z;
                u8 c = (s32)((f32)brightness * (1.0f - (f32)(GetRandomNumber() & 0x1F) * 0.015f)) & 0xFF;
                FUN_0039ff48(screenpos.x, screenpos.y, screenpos.z, D_00486428[i % 9] * szx * 0.8f, D_00486428[i % 9] * szy * 0.8f, rhw, c, c, c, 255, 255);
            }
        }
        FUN_0039fde8();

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
    f32 lowcloudintensity = 1.0f - (maxcov > D_004CD2CC ? maxcov : D_004CD2CC);
    s32 lcr = *(s32*)(gTimeCycle + 0x3320);
    s32 lcg = *(s32*)(gTimeCycle + 0x3324);
    u8 b = (s32)((f32)*(s32*)(gTimeCycle + 0x3328) * lowcloudintensity) & 0xFF;

    for (s32 cloudtype = 0; cloudtype < 3; cloudtype++) {
        RwRenderStateSet(1, (u32)D_004E4838[cloudtype]);
        for (s32 i = cloudtype; i < 12; i += 3) {
            CVectorPad worldpos;
            CVectorPad screenpos;
            f32 szx, szy;
            worldpos.x = TheCamera_m_matrix_pos_x + D_00486180[i] * 800.0f;
            worldpos.y = TheCamera_m_matrix_pos_y + D_004861B0[i] * 800.0f;
            worldpos.z = D_004861E0[i] * 60.0f + 40.0f;
            worldpos.pad = TheCamera_m_matrix_pos_w;
            if (CSprite_CalcScreenCoors(&worldpos, &screenpos, &szx, &szy, 0)) {
                FUN_003a18f0(screenpos.x, screenpos.y, screenpos.z, szx * 320.0f, szy * 40.0f, 1.0f / screenpos.z, D_004CD2B8, (s32)((f32)lcr * lowcloudintensity) & 0xFF, (s32)((f32)lcg * lowcloudintensity) & 0xFF, b, 255, 255);
            }
        }
        FUN_0039fde8();
    }

    u8 fluffyalpha = (s32)(160.0f - (Foggyness > D_004CD2CC ? Foggyness : D_004CD2CC) * 160.0f) & 0xFF;
    if (fluffyalpha != 0) {
        f32 sundist = 0.0f;
        f32 hilight = 0.0f;
        f32 dx = 0.0f;
        f32 dy = 0.0f;

        RwRenderStateSet(8, 5);
        RwRenderStateSet(9, 6);
        RwRenderStateSet(1, (u32)D_004E4838[4]);

        for (s32 i = 0; i < 37; i++) {
            CVectorPad worldpos;
            CVectorPad screenpos;
            f32 szx, szy;
            f32 px = D_00486210[i] + D_00486210[i];
            f32 py = D_004862A8[i] + D_004862A8[i];
            worldpos.x = TheCamera_m_matrix_pos_x + rot_cos * px + rot_sin * py;
            worldpos.y = TheCamera_m_matrix_pos_y + (rot_sin * px - rot_cos * py);
            worldpos.z = D_00486340[i] * 40.0f + 40.0f;
            worldpos.pad = TheCamera_m_matrix_pos_w;
            if (!CSprite_CalcScreenCoors(&worldpos, &screenpos, &szx, &szy, 0)) {
                D_004E4850[i] = 0;
            } else {
                dx = screenpos.x - D_004878A4;
                dy = screenpos.y - D_004878A8;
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
                        D_004878AC = 1;
                    }
                } else {
                    hilight = 0.0f;
                }
                FUN_003a22a0(screenpos.x, screenpos.y, screenpos.z, szx * 55.0f, szy * 55.0f, 0.0f, -1.0f, 1.0f / screenpos.z, tr, tg, tb, br, bg, bb, fluffyalpha);
                D_004E4850[i] = 1;
            }
        }
        FUN_0039fde8();

        RwRenderStateSet(8, 2);
        RwRenderStateSet(9, 2);
        RwRenderStateSet(1, (u32)D_004E4838[3]);
        for (s32 i = 0; i < 37; i++) {
            CVectorPad worldpos;
            CVectorPad screenpos;
            f32 szx, szy;
            f32 px = D_00486210[i] + D_00486210[i];
            f32 py = D_004862A8[i] + D_004862A8[i];
            worldpos.x = TheCamera_m_matrix_pos_x + rot_cos * px + rot_sin * py;
            worldpos.y = TheCamera_m_matrix_pos_y + (rot_sin * px - rot_cos * py);
            worldpos.z = D_00486340[i] * 40.0f + 40.0f;
            worldpos.pad = TheCamera_m_matrix_pos_w;
            if (D_004E4850[i] && CSprite_CalcScreenCoors(&worldpos, &screenpos, &szx, &szy, 0) && hilight > 0.0f) {
                f32 ang = CVectorAtan2(dy, dx);
                if (ang < 0.0f) {
                    ang += 6.2831855f;
                }
                if (sundist < 213.0f) {
                    FUN_003a07d8(screenpos.x, screenpos.y, screenpos.z, szx * 30.0f, szy * 30.0f, 1.0f / screenpos.z, (1.7f - ang) + D_004CD2B8, (s32)(hilight * 200.0f) & 0xFF, 0, 0, 255, 255);
                }
            }
        }
        FUN_0039fde8();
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

s32 FUN_0018dd90(void) {
    return TheCamera_m_matrix_up_z < -0.9f;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_0018ddc0(s16 topred, s16 topgreen, s16 topblue, s16 botred, s16 botgreen, s16 botblue, s16 alpha) {
    D_00488370 = 0;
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
    D_004CD2B8 = Acos(c);
    if (right.z < 0.0f) {
        D_004CD2B8 = -D_004CD2B8;
    }
    D_004CD2BC = Tan(D_004CD2B8) * 320.0f;

    if (FUN_0018dd90()) {
        D_004E4820.r = 50;
        D_004E4820.g = 50;
        D_004E4820.b = 50;
        D_004E4820.a = 255;
        D_004E4828.r = 50;
        D_004E4828.g = 50;
        D_004E4828.b = 50;
        D_004E4828.a = 255;
        CRect r;
        CRect_Init(0.0f, 0.0f, 640.0f, 448.0f, &r);
        FUN_003e0c18(&r, &D_004E4828, &D_004E4828, &D_004E4820, &D_004E4820);
    } else {
        CRGBA bg;
        SetRGBA(&bg, 32, 32, 32, 255);
        CRect r;
        CRect_Init(0.0f, 0.0f, 640.0f, 448.0f, &r);
        FUN_003e0c18(&r, &bg, &bg, &bg, &bg);

        s32 fogr = (topred + 2 * botred) / 3;
        s32 fogg = (topgreen + 2 * botgreen) / 3;
        s32 fogb = (topblue + 2 * botblue) / 3;

        D_004CD2C0 = FUN_0039fd60();

        D_004E4820.r = topred;
        D_004E4820.g = topgreen;
        D_004E4820.b = topblue;
        D_004E4820.a = alpha;

        D_004E4828.r = botred;
        D_004E4828.g = botgreen;
        D_004E4828.b = botblue;
        D_004E4828.a = alpha;

        f32 botright = D_004CD2C0 - D_004CD2BC;
        f32 botleft = D_004CD2C0 + D_004CD2BC;
        f32 topright = botright - 224.0f;
        f32 topleft = botleft - 224.0f;

        FUN_003e0c90(0.0f, topleft, 640.0f, topright, 0.0f, botleft, 640.0f, botright, &D_004E4820, &D_004E4820, &D_004E4828, &D_004E4828);

        D_004E4820.r = fogr;
        D_004E4820.g = fogg;
        D_004E4820.b = fogb;
        D_004E4820.a = alpha;

        topright = D_004CD2C0 - D_004CD2BC;
        topleft = D_004CD2C0 + D_004CD2BC;
        botright = topright + 4.0f;
        botleft = topleft + 4.0f;

        FUN_003e0c90(0.0f, topleft, 640.0f, topright, 0.0f, botleft, 640.0f, botright, &D_004E4820, &D_004E4820, &D_004E4820, &D_004E4820);

        f32 hleft = D_004CD2C0 + D_004CD2BC - 224.0f;
        f32 hright = D_004CD2C0 - D_004CD2BC - 224.0f;
        if (hleft > 0.0f || hright > 0.0f) {
            D_004E4820.r = topred;
            D_004E4820.g = topgreen;
            D_004E4820.b = topblue;
            D_004E4820.a = alpha;

            f32 tilt = D_004CD2BC < 0.0f ? -D_004CD2BC : D_004CD2BC;
            if (D_004CD2C0 - tilt - 224.0f > 448.0f) {
                FUN_003e0c90(0.0f, 0.0f, 640.0f, 0.0f, 0.0f, 448.0f, 640.0f, 448.0f, &D_004E4820, &D_004E4820, &D_004E4820, &D_004E4820);
            } else {
                f32 tl = D_004CD2C0 + D_004CD2BC - 896.0f;
                f32 tr = D_004CD2C0 - D_004CD2BC - 896.0f;
                if (tl > 0.0f) tl = 0.0f;
                if (tr > 0.0f) tr = 0.0f;
                FUN_003e0c90(0.0f, tl, 640.0f, tr, 0.0f, hleft, 640.0f, hright, &D_004E4820, &D_004E4820, &D_004E4820, &D_004E4820);
            }
        }

        D_004E4820.r = fogr;
        D_004E4820.g = fogg;
        D_004E4820.b = fogb;
        D_004E4828.r = fogr;
        D_004E4828.g = fogg;
        D_004E4828.b = fogb;
    }

    D_00488370 = 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/clouds", FUN_0018ddc0);
#endif

#define Max(a,b) ((a) > (b) ? (a) : (b))

void FUN_0018e380(void) {
    if (FUN_0018dd90()) {
        return;
    }

    D_004E4828.a = 230;
    D_004E4820.a = 80;

    FUN_003e0c90(0.0f, D_004CD2C0 + D_004CD2BC, 640.0f, D_004CD2C0 - D_004CD2BC,
                 0.0f, D_004CD2C0 + D_004CD2BC + 4.0f, 640.0f, D_004CD2C0 - D_004CD2BC + 4.0f,
                 &D_004E4820, &D_004E4820, &D_004E4828, &D_004E4828);

    D_004E4830.r = 100;
    D_004E4830.g = 100;
    D_004E4830.b = 100;
    D_004E4830.a = 0;

    f32 botleft = D_004CD2C0 + D_004CD2BC + 32.0f + 4.0f;
    f32 botright = D_004CD2C0 - D_004CD2BC + 32.0f + 4.0f;

    FUN_003e0c90(0.0f, D_004CD2C0 + D_004CD2BC + 4.0f, 640.0f, D_004CD2C0 - D_004CD2BC + 4.0f,
                 0.0f, botleft, 640.0f, botright,
                 &D_004E4828, &D_004E4828, &D_004E4830, &D_004E4830);

    if (D_004E4830.a != 0) {
        FUN_003e0c90(0.0f, botleft, 640.0f, botright,
                     0.0f, (f32)(s32)Max(botleft, 448.0f), 640.0f, (f32)(s32)Max(botright, 448.0f),
                     &D_004E4830, &D_004E4830, &D_004E4830, &D_004E4830);
    }
}
