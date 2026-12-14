#include "common.h"
#include "CCamera.h"
#include "CEntity.h"

static inline f32 CamSqrtf(f32 x) {
    f32 res;
    __asm__("sqrt.s %0, %1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 CamFabsf(f32 x) {
    f32 res;
    __asm__("abs.s %0, %1" : "=f"(res) : "f"(x));
    return res;
}

static inline void NormaliseVec(CVectorPad& v) {
    f32 len2 = v.x * v.x + v.y * v.y + v.z * v.z;
    if (len2 <= 0.0f) {
        v.x = 1.0f;
    } else {
        f32 inv = 1.0f / CamSqrtf(len2);
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
    }
}

static inline CVectorPad CrossProductVec(const CVectorPad& a, const CVectorPad& b) {
    return CVectorPad(
        a.y * b.z - a.z * b.y,
        -a.x * b.z + a.z * b.x,
        a.x * b.y - a.y * b.x
    );
}

static inline void CopyVec4(CVectorPad& dst, const CVectorPad& src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    dst.pad = src.pad;
}

static inline bool IsNonZeroVec(const CVectorPad& v) {
    return v.x != 0.0f || v.y != 0.0f || v.z != 0.0f;
}

extern "C" {

extern u32 D_004CD104;
extern u32 D_004CD124;
extern u8 D_004CD128;
extern f32 D_004CD12C;
extern f32 D_004CD130;
extern f32 D_00481CDC;
extern s32 D_00481CF8;
extern u8* D_00486838;
extern f32 D_00487484;
extern f32 D_00487488;
extern u8 D_0048748F;
extern f32 D_004887F8;
extern f32 D_00488F6C;
extern u32 D_00488F78;
extern f32 D_00488F90;
extern s32 D_0048A654;
extern u8* D_0048F374;
extern u8* D_0048F820;
extern u8 D_004E4910[];
extern void* D_0051E490;
extern u8 D_0051F420[];
extern f32 D_0072D658[];
extern f32 D_0072E658[];

void FUN_0018f3b0(f32, void*);
f32 FUN_0018f3f8(void*);
void* FUN_0018f440(void*);
f32 FUN_0018f448(void*);
s32 FUN_001908c0(const CVectorPad*, const CVectorPad*, void*, CEntity**, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void FUN_001abae0(void*);
void FUN_001b4688(void*);
void FUN_001ccf20(void*);
void FUN_0021c270(void);
void FUN_0021dbf0(void*);
void* FUN_0021df78(s32);
void* FUN_0024a2d0(void);
void* FUN_0024a430(void);
void FUN_002653e0(f32);
f32 FUN_002717f8(f32, f32);
void* FUN_002852a8(s32);
s32 FUN_00285dd0(void*);
void FUN_00292b48(void*);
void FUN_00294140(void*, void*, void*, void*, void*, void*, void*);
void FUN_00294540(void*);
void FUN_002a2ed0(void*);
void FUN_002bc9f8(void*, void*);
void FUN_002bcfc0(void*);
void FUN_002bf1d8(f32, f32, f32, f32, void*);
void FUN_002e5900(void);
void FUN_002e5e88(void*, s32, s32);
void FUN_002e5f50(void*, s32);
void FUN_002f4ca8(void);
void FUN_002f4cc0(void);
void FUN_003287d8(void*, u8, u8, u8, u8);
f32 FUN_00369178(f32);
void FUN_00371a68(f32* angle);
void FUN_00372450(void*);
void FUN_0037b2c8(void*);
void FUN_0037b620(void*);
void FUN_0037b778(void*);
void FUN_0037bef0(void*);
void FUN_0037c5e0(f32);
void FUN_0037d598(void*, void*, void*, void*, void*);
void FUN_0037d6f0(void*);
void FUN_0037d928(void*);
void FUN_0037df48(void*);
void FUN_003cbe90(void*);
void FUN_003e0b10(void*, void*, s32);
u32 FUN_00408058(void);
s32 FUN_0040d3f0(void);
f32 FUN_0044a0e0(f32);
f32 FUN_0044a2d0(f32);
f32 FUN_0044a3c0(f32);
f32 FUN_0044a548(f32);
f32 FUN_0044a648(f32, f32);
void FUN_0045cfb8(void*, s32, s32);
void FUN_00470cf8(void);
void FUN_00472cf8(void);

extern u32 D_004CD118;

void FUN_00378dd8(u8* cam);
u32 FUN_00377418(u8* cam);
s32 FUN_0018fc88(const CVectorPad* p1, const CVectorPad* p2, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void FUN_0024a150(CVectorPad* outPos);
CVectorPad* FUN_0024a238(void);
void FUN_0037c478(f32 val, CCamera* cam);
s32 FUN_00383028(u8* subCam, s32 flag);
s32 FUN_00383ca8(u8* subCam, s32 flag);
s32 FUN_003846c8(u8* subCam, s32 flag);
s32 FUN_00385b10(u8* subCam, s32 flag);
s32 FUN_003861d8(u8* subCam, s32 flag);
s32 FUN_003868c0(u8* subCam, s32 flag);
s32 FUN_003c4318(CEntity* ent);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (min.s/max.s & scheduling diff only)
void FUN_00376988(f32 force, u8* cam) {
    f32 cur = *(f32*)(cam + 0x7C0) - (f32)(D_004CD104 - *(u32*)(cam + 0x7C4)) * 0.001f;
    cur = (2.0f < cur) ? 2.0f : cur;
    cur = (0.0f > cur) ? 0.0f : cur;
    if (cur < force) {
        *(f32*)(cam + 0x7C0) = force;
        *(u32*)(cam + 0x7C4) = D_004CD104;
    }
}

void FUN_00376a28(f32 force, f32 x, f32 y, f32 z, u8* cam) {
    u8 activeCam = *(u8*)(cam + 0x50);
    f32 dx = *(f32*)(activeCam * 0x270 + cam + 0x90) - x;
    f32 dy = *(f32*)(activeCam * 0x270 + cam + 0x94) - y;
    f32 dz = *(f32*)(activeCam * 0x270 + cam + 0x98) - z;
    f32 dist2d = sqrtf(dx * dx + dy * dy);
    f32 dist = sqrtf(dist2d * dist2d + dz * dz);
    if (dist > 100.0f) {
        dist = 100.0f;
    }
    if (dist < 0.0f) {
        dist = 0.0f;
    }
    f32 scale = 1.0f - dist * 0.01f;
    force *= scale;
    f32 cur = (*(f32*)(cam + 0x7C0) - (f32)(D_004CD104 - *(u32*)(cam + 0x7C4)) * 0.001f) * scale;
    cur = (2.0f < cur) ? 2.0f : cur;
    cur = (0.0f > cur) ? 0.0f : cur;
    if (cur < force) {
        *(f32*)(cam + 0x7C0) = force;
        *(u32*)(cam + 0x7C4) = D_004CD104;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/camera", FUN_00376988);
INCLUDE_ASM("asm/nonmatchings/camera", FUN_00376a28);
#endif

void FUN_00376b98(u8* cam) {
    if (D_00481CF8 != 1) {
        u8* sub = cam + 0xBD8;
        if (*(s32*)(sub + 0x2C) == 1) {
            *(s32*)(sub + 0x2C) = 0;
        }
        u16 mode = *(u16*)(cam + 0x7F0);
        if ((u16)(mode - 7) < 2 || (s16)mode == 0x2E || (s16)mode == 0x2F || (s16)mode == 0x22) {
            if (D_0048F374 == NULL) {
                FUN_00470cf8();
            }
            *(u32*)(D_0048F374 + 0x2C24) = 0;
        }
        *(s16*)(cam + 0x7F0) = 0;
    }
}

void FUN_00376c40(u8* cam) {
    if (*(void**)(cam + 0xA90) != NULL) {
        FUN_002e5f50(cam + 0xA90, 0);
        FUN_002bc9f8(D_0051F420, *(u8**)(cam + 0xA90) - 0x20);
        *(void**)(cam + 0xA90) = NULL;
    }
}

void FUN_00376c90(void) {
    D_00488F78 = 0;
}

void FUN_00376ca0(u8* cam) {
    u8 rect[16];
    u8 col[16];
    f32 w = 480.0f;
    FUN_002bf1d8(0.0f, *(f32*)(cam + 0x824) * 1.36f, w, 0.0f, rect);
    FUN_003287d8(col, 0, 0, 0, 0xFF);
    FUN_003e0b10(rect, col, 1);
    FUN_002bf1d8(0.0f, 272.0f, w, 272.0f - *(f32*)(cam + 0x824) * 1.36f, rect);
    FUN_003287d8(col + 4, 0, 0, 0, 0xFF);
    FUN_003e0b10(rect, col + 4, 1);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling nop diff only)
void FUN_00376d90(f32 duration, u8* cam, s16 inOut) {
    if (FUN_00377418(cam) == 2 && inOut != 0) {
        FUN_002f4ca8();
        FUN_00378dd8(cam);
        FUN_003cbe90(cam + 0x30);
        FUN_0021dbf0(FUN_0021df78(D_004CD118));
        FUN_0021c270();
        FUN_002bcfc0(D_0051F420);
        FUN_002e5900();
        *(f32*)(D_00486838 + 0x3378) = (*(s32*)(D_00486838 + 0x3374) == 0) ? 0.0f : 1.0f;
        FUN_001ccf20(D_00486838);
        FUN_002f4cc0();
        extern u32 D_00486DE4;
        D_00486DE4 = 0;
    }
    s32 oldFlags = *(s32*)(cam + 0x870);
    *(u8*)(cam + 0xAF0) = 1;
    *(u8*)(cam + 0xAF1) = 1;
    *(s16*)(cam + 0xBC8) = inOut;
    *(f32*)(cam + 0xBA4) = duration;
    if (oldFlags == 0) {
        *(u8*)(cam + 0xB04) = 1;
        *(s16*)(cam + 0xBD2) = inOut;
        *(f32*)(cam + 0xBA8) = duration;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/camera", FUN_00376d90);
#endif

void FUN_00376e98(u8* cam) {
    FUN_0037c5e0(100.0f);
    *(s32*)(cam + 0x85C) = 1;
    *(f32*)(cam + 0x938) = 1.0f;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_00376ed8(f32 dist, u8* cam, f32* pos, f32* outStart, f32* outEnd) {
    void* player = FUN_002852a8(0);
    if (FUN_00285dd0(player) == 0) {
        f32 aimX = *(f32*)(cam + 0x950);
        f32 aimY = *(f32*)(cam + 0x954);
        u8 active = *(u8*)(cam + 0x50);
        u8* c = cam + active * 0x270;
        f32 fovScale = D_00487488 * 1.8f;
        f32 fov = *(f32*)(c + 0x1A4);
        outStart[0] = *(f32*)(c + 0x90);
        outStart[1] = *(f32*)(c + 0x94);
        outStart[2] = *(f32*)(c + 0x98);
        outStart[3] = *(f32*)(c + 0x9C);
        outEnd[0] = *(f32*)(c + 0x80);
        outEnd[1] = *(f32*)(c + 0x84);
        outEnd[2] = *(f32*)(c + 0x88);
        outEnd[3] = *(f32*)(c + 0x8C);
        f32 pitchOffset = FUN_0044a3c0((0.5f - aimY) * fov * 0.9f * 0.017453294f);
        outEnd[0] += pitchOffset * *(f32*)(c + 0xD0);
        outEnd[1] += pitchOffset * *(f32*)(c + 0xD4);
        outEnd[2] += pitchOffset * *(f32*)(c + 0xD8);
        f32 yawOffset = FUN_0044a3c0((aimX - 0.5f) * fovScale * fov * 0.5f * 0.017453294f);
        f32 ux = *(f32*)(c + 0xD0), uy = *(f32*)(c + 0xD4), uz = *(f32*)(c + 0xD8);
        f32 fx = *(f32*)(c + 0x80), fy = *(f32*)(c + 0x84), fz = *(f32*)(c + 0x88);
        f32 rx = outEnd[0] + yawOffset * (fy * uz - fz * uy);
        f32 ry = outEnd[1] + yawOffset * (-fx * uz + fz * ux);
        f32 rz = outEnd[2] + yawOffset * (fx * uy - fy * ux);
        outEnd[0] = rx;
        outEnd[1] = ry;
        outEnd[2] = rz;
        f32 len2 = rx * rx + ry * ry + rz * rz;
        if (len2 <= 0.0f) {
            outEnd[0] = 1.0f;
        } else {
            f32 inv = 1.0f / sqrtf(len2);
            outEnd[0] = rx * inv;
            outEnd[1] = ry * inv;
            outEnd[2] = rz * inv;
        }
        f32 proj = (pos[0] - outStart[0]) * outEnd[0] + (pos[1] - outStart[1]) * outEnd[1] + (pos[2] - outStart[2]) * outEnd[2];
        outStart[0] += proj * outEnd[0];
        outStart[1] += proj * outEnd[1];
        outStart[2] += proj * outEnd[2];
        outEnd[0] = outStart[0] + dist * outEnd[0];
        outEnd[1] = outStart[1] + dist * outEnd[1];
        outEnd[2] = outStart[2] + dist * outEnd[2];
        return 1;
    } else {
        outStart[0] = pos[0];
        outStart[1] = pos[1];
        outStart[2] = pos[2];
        outStart[3] = pos[3];
        f32* front = *(f32**)(*(u8*)(cam + 0x50) * 0x270 + cam + 0xE0);
        outEnd[0] = outStart[0] + dist * front[4];
        outEnd[1] = outStart[1] + dist * front[5];
        outEnd[2] = outStart[2] + dist * front[6];
        return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/camera", FUN_00376ed8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (min.s/max.s diff only)
f32 FUN_00377308(u8* cam) {
    f32 aimY = *(f32*)(cam + 0x954);
    u8* c = *(u8*)(cam + 0x50) * 0x270 + cam;
    f32 fov = *(f32*)(c + 0x1A4);
    f32 fz = *(f32*)(c + 0x88);
    if (fz > 1.0f) fz = 1.0f;
    if (fz < -1.0f) fz = -1.0f;
    f32 pitch = FUN_0044a548(fz);
    return -((0.5f - aimY) * fov * 0.9f * 0.017453294f + pitch);
}
#else
INCLUDE_ASM("asm/nonmatchings/camera", FUN_00377308);
#endif

s32 FUN_003773b0(u8* cam) {
    u8 active = *(u8*)(cam + 0x50);
    if (*(s16*)(cam + active * 0x270 + 0x70) == 0x11) {
        return *(s32*)(cam + active * 0x270 + 0x124);
    }
    u8 other = (active + 1) & 1;
    if (*(s16*)(cam + other * 0x270 + 0x70) == 0x11) {
        return *(s32*)(cam + other * 0x270 + 0x124);
    }
    return 0;
}

u8 FUN_00377400(u8* cam) {
    return *(u8*)(cam + 0xAF1);
}

INCLUDE_ASM("asm/nonmatchings/camera", func_00377408);

u8 FUN_00377410(u8* cam) {
    return *(u8*)(cam + 0x884);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling nop diff only)
u32 FUN_00377418(u8* cam) {
    f32 alpha = *(f32*)(cam + 0xAF4);
    if (alpha == 0.0f) {
        return 0;
    }
    if (alpha == 255.0f) {
        return 2;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera", FUN_00377418);
#endif

u8* FUN_00377460(u8* cam) {
    return cam + 0xA50;
}

// Logic-verified against ee-gcc2.95.3 (trailing alignment nop before INCLUDE_ASM)
s32 FUN_00377468(u8* cam) {
    u8* c = *(u8*)(cam + 0x50) * 0x270 + cam;
    if (*(s16*)(c + 0x70) == 0x10 && *(s32*)(c + 0xE4) != 3) {
        return 1;
    }
    return 0;
}

#define ACTIVE_CAM(cam) ((cam) + *(u8*)((cam) + 0x50) * 0x270)
s32 FUN_003774a8(u8* cam) {
    if (*(s16*)(ACTIVE_CAM(cam) + 0x70) == 0x12 ||
        *(s16*)(ACTIVE_CAM(cam) + 0x70) == 0x10 ||
        *(s16*)(ACTIVE_CAM(cam) + 0x70) == 0x16 ||
        *(s16*)(ACTIVE_CAM(cam) + 0x70) == 4) {
        s32 dir = *(s32*)(ACTIVE_CAM(cam) + 0xE4);
        if (dir != 3) {
            return dir;
        }
    }
    return 3;
}
#undef ACTIVE_CAM

// Logic-verified against ee-gcc2.95.3 (trailing alignment nop before INCLUDE_ASM)
s32 FUN_00377520(u8* cam) {
    u8* c = *(u8*)(cam + 0x50) * 0x270 + cam;
    if (*(s16*)(c + 0x70) == 0x10 && *(s32*)(c + 0xE4) == 3) {
        return 1;
    }
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (jump table order & alignment nop diff only)
s32 FUN_00377560(void* cam, s32 inMode, s32* outMode) {
    switch (inMode) {
        case 1:
            *outMode = 0;
            return 1;
        case 2:
            *outMode = 1;
            return 1;
        case 3:
            *outMode = 2;
            return 1;
        case 4:
            *outMode = 4;
            return 1;
        case 5:
            *outMode = 3;
            return 1;
        default:
            return 0;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/camera", FUN_00377560);
#endif

f32 FUN_003775c8(u8* cam) {
    return *(f32*)(cam + 0x938);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003775d0(u8* cam) {
    FUN_0045cfb8(cam, 0, 0xC10);
    u32* p = (u32*)cam;
    p[0x2A4] = 0;
    p[0x1FD] = 0;
    p[0x21E] = 0;
    p[0x24E] = 0;
    p[0x18] = 0;
    p[0x17] = 0;
    FUN_00292b48(p + 0x1C);
    FUN_00292b48(p + 0xB8);
    FUN_00292b48(p + 0x154);
    p[0x230] = 0;
    p[0x231] = 0;
    p[0x224] = 0;
    *(u16*)(p + 0xB8) = 4;
    *(f32*)(p + 0x74) = 0.23378f;
    *(f32*)(p + 0x70) = 0.06f;
    *(f32*)(p + 0x71) = -0.1f;
    *(f32*)(p + 0x72) = -0.07f;
    *(u16*)(p + 0x1C) = 4;
    *(f32*)(p + 0x73) = 1.85f;
    FUN_00376b98(cam);
    *(f32*)(p + 0x2EB) = 0.25f;
    *(f32*)(p + 0x2EC) = 0.75f;
    p[0x2F3] = 0x1E;
    *(f32*)(p + 0x24A) = 0.9f;
    *(f32*)(p + 0x1FB) = 2.0f;
    p[0x1F5] = 0;
    p[0x38] = 0;
    p[0xD4] = 0;
    p[0x170] = 0;
    p[0x56] = 0;
    p[0x57] = 0;
    p[0xF2] = 0;
    p[0xF3] = 0;
    p[0x44] = 0;
    p[0xE0] = 0;
    p[0x17C] = 0;
    p[0x2C0] = 0;
    p[0x1F1] = 0;
    p[0x1F0] = 0;
    p[0x21C] = 0;
    p[0x22E] = 0;
    p[0x1FF] = 0;
    p[0x200] = 0;
    p[0x21D] = 0;
    p[0x21F] = 0;
    p[0x225] = 0;
    p[0x2BF] = 0;
    p[0x214] = 0;
    p[0x215] = 0;
    *(u8*)((u8*)p + 0xB05) = 0;
    p[0x211] = 0;
    p[0x208] = 0;
    *(f32*)(p + 0x1F2) = 2.0f;
    p[0x23E] = 0;
    p[0x24D] = 0;
    p[0x1FE] = 0;
    if (FUN_0024a2d0() == NULL) {
        p[0x1FE] = *(u32*)(D_004E4910 + (u32)D_004CD128 * 0x190);
    } else {
        p[0x1FE] = (u32)FUN_0024a2d0();
    }
    p[0x213] = 0;
    p[0x209] = 0;
    p[0x211] = 0;
    p[0x22F] = 0;
    p[0x212] = 0;
    p[0x246] = 0;
    if (D_0048A654 == 0) {
        *(u8*)(p + 0x2BC) = 0;
        *(u8*)((u8*)p + 0xAF1) = 0;
        D_0048748F = 0;
        *(f32*)(p + 0x252) = 0.0025f;
        *(f32*)(p + 0x253) = 0.003f;
        p[0x2BD] = 0;
        *(u8*)(p + 0x2C1) = 0;
        p[0x2EA] = 0;
        p[0x2E8] = 0;
    }
    if (D_0048A654 == 1) {
        p[0x2EA] = 0;
    }
    *(u16*)(p + 0x2F5) = 1;
    *(u8*)(p + 0x227) = 0;
    p[0x22C] = 0;
    p[0x22D] = 0;
    p[0x24C] = 0;
    p[0x249] = 0;
    p[0x22A] = 0;
    *(u8*)(p + 0x221) = 0;
    p[0x22B] = 0;
    p[1] = 0;
    p[2] = 0;
    p[4] = 0;
    p[6] = 0;
    p[8] = 0;
    p[9] = 0;
    p[0xC] = 0;
    p[0xD] = 0;
    p[0xE] = 0;
    p[0x228] = 0;
    p[0x21B] = 0;
    p[0x235] = 0;
    p[0x21A] = 0;
    p[0x16] = 0;
    p[0x216] = 0;
    p[0x2BE] = 0;
    *(u16*)(p + 0x2F4) = 4;
    *(f32*)(p + 0x1F7) = 1.0f;
    *(f32*)(p + 0) = 1.0f;
    *(f32*)(p + 5) = 1.0f;
    *(f32*)(p + 10) = 1.0f;
    FUN_001abae0(p + 0x2F6);
    p[0x247] = 0;
    p[0x218] = 0;
    p[0x232] = 0;
    p[0x23C] = 0;
    p[0x248] = 0;
    p[0x258] = 0;
    p[0x259] = 0;
    p[0x25A] = 0;
    p[0x222] = 1;
    p[0x220] = 1;
    *(f32*)(p + 0x2BD) = 255.0f;
    p[0x239] = 4;
    *(f32*)(p + 0x254) = 0.53f;
    *(f32*)(p + 0x255) = 0.47f;
    p[0x15] = 0;
    p[0x23A] = 0;
    *(u8*)(p + 0x234) = 0;
    p[0x236] = 0;
    D_0048748F = 0xFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera", FUN_003775d0);
#endif

#ifdef NON_MATCHING
static inline bool IsPlayerBoatWithoutSkimmer(CCamera* cam) {
    void* veh = FUN_0024a2d0();
    if (veh == NULL) {
        return false;
    }
    s32 vt = *(s32*)((u8*)FUN_0024a2d0() + 0x354);
    if (vt == 1 || *(s32*)((u8*)FUN_0024a2d0() + 0x354) == 2) {
        if (((CEntity*)cam->m_pTargetEntity)->m_nModelIndex != 0x116) {
            return true;
        }
    }
    return false;
}

static inline s32 CheckCamLosAndAway(CCamera* cam, f32 maxDistSq) {
    CVectorPad p1;
    FUN_0024a150(&p1);
    if (!FUN_0018fc88(&p1, &cam->m_vecFixedModeSource, 1, 0, 0, 0, 0, 0)) {
        return 1;
    }
    CVectorPad p2;
    FUN_0024a150(&p2);
    CVectorPad diff(p2.x - cam->m_vecFixedModeSource.x,
                    p2.y - cam->m_vecFixedModeSource.y,
                    p2.z - cam->m_vecFixedModeSource.z);
    f32 distSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
    if (distSq > maxDistSq) {
        CVectorPad* spd = FUN_0024a238();
        if (spd->x * diff.x + spd->y * diff.y + spd->z * diff.z > 0.0f) {
            return 1;
        }
    }
    return 0;
}

// Logic-verified against SLUS_215.90 (register/scheduling diff only; covers FUN_00377938 + func_0037799C)
s32 FUN_00377938(CCamera* cam, s32 camMode, u32 startTime) {
    if (camMode < 0) {
        return 1;
    }
    if ((u32)camMode >= 0x1E) {
        return 0;
    }

    switch (camMode) {
    case 0: {
        CEntity* veh = (CEntity*)FUN_0024a2d0();
        if (veh == NULL) {
            if (D_004CD104 > startTime + 8000) {
                return 1;
            }
            FUN_0037c478(0.6f, cam);
            return 0;
        }
        s32 vt = *(s32*)((u8*)veh + 0x354);
        if (vt == 1 || vt == 2) {
            if (((CEntity*)cam->m_pTargetEntity)->m_nModelIndex != 0x116) {
                return 1;
            }
        }
        if (veh->m_nModelIndex == 0xF6) {
            return 1;
        }
        CVectorPad* camSrc = (CVectorPad*)((u8*)cam + cam->ActiveCam * 0x270 + 0x90);
        if (!FUN_0018fc88(&((CEntity*)cam->m_pTargetEntity)->m_matrix.pos, camSrc, 1, 0, 0, 0, 0, 0)) {
            return 1;
        }
        if (D_004CD104 > startTime + 5000) {
            return 1;
        }
        FUN_0037c478(0.6f, cam);
        return 0;
    }
    case 1: {
        if (IsPlayerBoatWithoutSkimmer(cam)) {
            return 1;
        }
        CVectorPad p1;
        FUN_0024a150(&p1);
        if (!FUN_0018fc88(&p1, &cam->m_vecFixedModeSource, 1, 0, 0, 0, 0, 0)) {
            return 1;
        }
        CVectorPad p2;
        FUN_0024a150(&p2);
        CVectorPad diff(p2.x - cam->m_vecFixedModeSource.x,
                        p2.y - cam->m_vecFixedModeSource.y,
                        p2.z - cam->m_vecFixedModeSource.z);
        f32 dist = CamSqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (dist > 40.0f) {
            CVectorPad* spd = FUN_0024a238();
            if (spd->x * diff.x + spd->y * diff.y + spd->z * diff.z > 0.0f) {
                return 1;
            }
        }
        f32 distSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
        return (CamSqrtf(distSq) < 2.5f) ? 1 : 0;
    }
    case 2: {
        if (IsPlayerBoatWithoutSkimmer(cam)) {
            return 1;
        }
        CVectorPad p1;
        FUN_0024a150(&p1);
        if (!FUN_0018fc88(&p1, &cam->m_vecFixedModeSource, 1, 0, 0, 0, 0, 0)) {
            return 1;
        }
        CVectorPad p2;
        FUN_0024a150(&p2);
        CVectorPad diff(p2.x - cam->m_vecFixedModeSource.x,
                        p2.y - cam->m_vecFixedModeSource.y,
                        p2.z - cam->m_vecFixedModeSource.z);
        f32 dist = CamSqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (dist < 2.0f) {
            f32 fov = dist * 0.5f;
            if (fov < 0.05f) {
                fov = 0.05f;
            }
            FUN_0037c478(fov, cam);
        }
        f32 distSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
        if (CamSqrtf(distSq) > 29.0f) {
            CVectorPad* spd = FUN_0024a238();
            if (spd->x * diff.x + spd->y * diff.y + spd->z * diff.z > 0.0f) {
                return 1;
            }
        }
        f32 distSq2 = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
        return (CamSqrtf(distSq2) < 2.0f) ? 1 : 0;
    }
    case 3:
        return CheckCamLosAndAway(cam, 48.0f);
    case 4:
        return (D_004CD104 > startTime + 3000) ? 1 : 0;
    case 5:
        return CheckCamLosAndAway(cam, 38.0f);
    case 6:
        return (D_004CD104 > startTime + 3000) ? 1 : 0;
    case 7:
        if (D_004CD104 <= startTime + 2000) {
            return 0;
        }
        return (FUN_003c4318((CEntity*)FUN_0024a2d0()) == 0) ? 1 : 0;
    case 8: {
        if (IsPlayerBoatWithoutSkimmer(cam)) {
            return 1;
        }
        CVectorPad* camSrc = (CVectorPad*)((u8*)cam + cam->ActiveCam * 0x270 + 0x90);
        if (!FUN_0018fc88(&((CEntity*)cam->m_pTargetEntity)->m_matrix.pos, camSrc, 1, 0, 0, 0, 0, 0)) {
            return 1;
        }
        if (D_004CD104 > startTime + 1000) {
            return 1;
        }
        FUN_0037c478(0.6f, cam);
        return 0;
    }
    case 9:
        return CheckCamLosAndAway(cam, 20.0f);
    case 10:
        return CheckCamLosAndAway(cam, 8.0f);
    case 11:
        return CheckCamLosAndAway(cam, 25.0f);
    case 12:
        return CheckCamLosAndAway(cam, 8.0f);
    case 13:
        return (D_004CD104 > startTime + 5000) ? 1 : 0;
    case 14: {
        if (FUN_0024a2d0() != NULL) {
            CVectorPad* camSrc = (CVectorPad*)((u8*)cam + cam->ActiveCam * 0x270 + 0x90);
            if (!FUN_0018fc88(&((CEntity*)cam->m_pTargetEntity)->m_matrix.pos, camSrc, 1, 0, 0, 0, 0, 0)) {
                return 1;
            }
        }
        if (D_004CD104 > startTime + 8000) {
            return 1;
        }
        FUN_0037c478(0.6f, cam);
        return 0;
    }
    case 15: {
        if (FUN_0024a2d0() == NULL) {
            return 0;
        }
        CVectorPad p1;
        FUN_0024a150(&p1);
        if (!FUN_0018fc88(&p1, &cam->m_vecFixedModeSource, 1, 0, 0, 0, 0, 0)) {
            return 1;
        }
        CVectorPad p2;
        FUN_0024a150(&p2);
        CVectorPad diff(p2.x - cam->m_vecFixedModeSource.x,
                        p2.y - cam->m_vecFixedModeSource.y,
                        p2.z - cam->m_vecFixedModeSource.z);
        f32 dist = CamSqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (dist > 44.0f) {
            CVectorPad* spd = FUN_0024a238();
            if (spd->x * diff.x + spd->y * diff.y + spd->z * diff.z > 0.0f) {
                return 1;
            }
        }
        f32 distSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
        return (CamSqrtf(distSq) < 3.0f) ? 1 : 0;
    }
    case 16: {
        if (FUN_0024a2d0() == NULL) {
            return 0;
        }
        CVectorPad p1;
        FUN_0024a150(&p1);
        if (!FUN_0018fc88(&p1, &cam->m_vecFixedModeSource, 1, 0, 0, 0, 0, 0)) {
            return 1;
        }
        CVectorPad p2;
        FUN_0024a150(&p2);
        CVectorPad diff(p2.x - cam->m_vecFixedModeSource.x,
                        p2.y - cam->m_vecFixedModeSource.y,
                        p2.z - cam->m_vecFixedModeSource.z);
        f32 dist = CamSqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (dist > 50.0f) {
            return 1;
        }
        return (dist < 3.0f) ? 1 : 0;
    }
    case 17: {
        if (FUN_0024a2d0() == NULL) {
            return 0;
        }
        CVectorPad p1;
        FUN_0024a150(&p1);
        if (!FUN_0018fc88(&p1, &cam->m_vecFixedModeSource, 1, 0, 0, 0, 0, 0)) {
            return 1;
        }
        CVectorPad p2;
        FUN_0024a150(&p2);
        CVectorPad diff(p2.x - cam->m_vecFixedModeSource.x,
                        p2.y - cam->m_vecFixedModeSource.y,
                        p2.z - cam->m_vecFixedModeSource.z);
        f32 dist = CamSqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (dist > 50.0f) {
            CVectorPad* spd = FUN_0024a238();
            if (spd->x * diff.x + spd->y * diff.y + spd->z * diff.z > 0.0f) {
                return 1;
            }
        }
        f32 distSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
        return (CamSqrtf(distSq) < 2.0f) ? 1 : 0;
    }
    case 18: {
        CVectorPad p1;
        FUN_0024a150(&p1);
        if (!FUN_0018fc88(&p1, &cam->m_vecFixedModeSource, 1, 0, 0, 0, 0, 0)) {
            return 1;
        }
        CVectorPad p2;
        FUN_0024a150(&p2);
        CVectorPad diff(p2.x - cam->m_vecFixedModeSource.x,
                        p2.y - cam->m_vecFixedModeSource.y,
                        p2.z - cam->m_vecFixedModeSource.z);
        f32 dist = CamSqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (dist > 57.0f) {
            return 1;
        }
        return (dist < 1.0f) ? 1 : 0;
    }
    case 19: {
        CVectorPad p1;
        FUN_0024a150(&p1);
        if (!FUN_0018fc88(&p1, &cam->m_vecFixedModeSource, 1, 0, 0, 0, 0, 0)) {
            return 1;
        }
        CVectorPad p2;
        FUN_0024a150(&p2);
        CVectorPad diff(p2.x - cam->m_vecFixedModeSource.x,
                        p2.y - cam->m_vecFixedModeSource.y,
                        p2.z - cam->m_vecFixedModeSource.z);
        f32 dist = CamSqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (dist > 36.0f) {
            return 1;
        }
        return (dist < 2.0f) ? 1 : 0;
    }
    case 20:
        return (FUN_00383028((u8*)cam + cam->ActiveCam * 0x270 + 0x70, 1) == 0) ? 1 : 0;
    case 21:
        return (FUN_00383ca8((u8*)cam + cam->ActiveCam * 0x270 + 0x70, 1) == 0) ? 1 : 0;
    case 22:
        return (FUN_003846c8((u8*)cam + cam->ActiveCam * 0x270 + 0x70, 1) == 0) ? 1 : 0;
    case 23:
    case 24:
    case 25:
        return 0;
    case 26:
        return (FUN_00385b10((u8*)cam + cam->ActiveCam * 0x270 + 0x70, 1) == 0) ? 1 : 0;
    case 27:
        return (FUN_003861d8((u8*)cam + cam->ActiveCam * 0x270 + 0x70, 1) == 0) ? 1 : 0;
    case 28:
        return (FUN_003868c0((u8*)cam + cam->ActiveCam * 0x270 + 0x70, 1) == 0) ? 1 : 0;
    case 29:
        return (D_004CD104 > startTime + 5000) ? 1 : 0;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera", FUN_00377938);

INCLUDE_ASM("asm/nonmatchings/camera", func_0037799C);
#endif

void FUN_00378d90(u8* cam, void* data) {
    FUN_00376c40(cam);
    *(void**)(cam + 0xA90) = data;
    *(u8*)(cam + 0x89C) = 0;
    FUN_002e5e88(cam + 0xA90, 0, 1);
}

#ifdef NON_MATCHING
static inline f32 GetATanOfXY(f32 x, f32 y) {
    f32 angle = FUN_0044a648(y, x);
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    return angle;
}

static inline f32 SmoothInter(f32 t) {
    return 0.5f - FUN_0044a0e0(t * 3.1415927f) * 0.5f;
}

static inline void ClampPlayerMinDist(CVectorPad& src, const CVectorPad& target) {
    f32 dx = src.x - target.x;
    f32 dy = src.y - target.y;
    if (CamSqrtf(dx * dx + dy * dy) < D_00488F90) {
        f32 beta = GetATanOfXY(dx, dy);
        src.x = target.x + D_00488F90 * FUN_0044a0e0(beta);
        src.y = target.y + D_00488F90 * FUN_0044a2d0(beta);
    }
}

static inline void OrthonormaliseBasis(s16 camMode, CVectorPad& camFront, CVectorPad& camUp, CVectorPad& camRight) {
    if (camMode == 1 || camMode == 0x25) {
        NormaliseVec(camFront);
        camRight = CVectorPad(-1.0f, 0.0f, 0.0f);
        camUp = CrossProductVec(camFront, camRight);
        NormaliseVec(camUp);
    } else {
        NormaliseVec(camFront);
        NormaliseVec(camUp);
        camRight = CrossProductVec(camFront, camUp);
        NormaliseVec(camRight);
        camUp = CrossProductVec(camRight, camFront);
        NormaliseVec(camUp);
    }
}

static inline u8* GetCutsceneMgr(void) {
    if (D_0048F820 == NULL) {
        FUN_00472cf8();
    }
    return D_0048F820;
}
} // extern "C"

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCamera::Process(void) {
    f32 deltaBeta = 0.0f;
    f32 FOV = 0.0f;
    bool lookLRBVehicle = false;
    CVectorPad CamSource;
    CVectorPad CamFront;
    CVectorPad CamUp;
    CVectorPad CamRight;
    CVectorPad Target;

    m_bJust_Switched = 0;
    CopyVec4(m_RealPreviousCameraPosition, m_matrix.pos);

    if (m_bLookingAtPlayer == 1 || m_bTargetJustBeenOnTrain == 1 || WhoIsInControlOfTheCamera == 3) {
        FUN_0037d928(this);
    }
    if (m_pTargetEntity == NULL) {
        m_pTargetEntity = FUN_0024a430();
    }
    if (Cams[ActiveCam].CamTargetEntity == NULL) {
        Cams[ActiveCam].CamTargetEntity = (CEntity*)m_pTargetEntity;
    }
    s32 otherCamInit = (ActiveCam + 1) & 1;
    if (Cams[otherCamInit].CamTargetEntity == NULL) {
        Cams[otherCamInit].CamTargetEntity = (CEntity*)m_pTargetEntity;
    }

    FUN_00372450(this);
    FUN_0037b620(this);
    if (m_bMusicFading != 0) {
        FUN_0037b778(this);
    }
    if (m_WideScreenOn != 0) {
        FUN_0037bef0(this);
    }

    FUN_0018f3b0(0.1125f, D_0051E490);

    f32 oldBeta;
    if (Cams[ActiveCam].Front.x == 0.0f && Cams[ActiveCam].Front.y == 0.0f) {
        oldBeta = 0.0f;
    } else {
        oldBeta = GetATanOfXY(Cams[ActiveCam].Front.x, Cams[ActiveCam].Front.y);
    }

    FUN_00294540(&Cams[ActiveCam]);
    FUN_002a2ed0(&Cams[ActiveCam]);

    f32 newBeta;
    if (Cams[ActiveCam].Front.x == 0.0f && Cams[ActiveCam].Front.y == 0.0f) {
        newBeta = 0.0f;
    } else {
        newBeta = GetATanOfXY(Cams[ActiveCam].Front.x, Cams[ActiveCam].Front.y);
    }

    if (m_uiTransitionState != 0) {
        if (m_uiTimeTransitionStart + m_uiTransitionDuration < D_004CD104) {
            m_uiTransitionState = 0;
            m_vecDoingSpecialInterPolation = 0;
            m_bWaitForInterpolToFinish = 0;
        }
    }

    if (m_bUseNearClipScript != 0) {
        FUN_0018f3b0(m_fNearClipScript, D_0051E490);
    }

    deltaBeta = FUN_00369178(newBeta - oldBeta);
    if (CamFabsf(deltaBeta) > 0.3f) {
        m_bJust_Switched = 1;
    }

    if (Cams[ActiveCam].DirectionWasLooking != 3 && ((CEntity*)m_pTargetEntity)->IsVehicle()) {
        lookLRBVehicle = true;
    }

    if (m_uiTransitionState != 0 && !lookLRBVehicle) {
        u32 currentTime = D_004CD104 - m_uiTimeTransitionStart;
        if (currentTime >= m_uiTransitionDuration) {
            currentTime = m_uiTransitionDuration;
        }
        f32 fractionInter = (f32)currentTime / (f32)m_uiTransitionDuration;
        f32 fractionInterTarget = (f32)currentTime / (f32)m_uiTransitionDurationTargetCoors;
        if (fractionInterTarget < 0.0f) {
            fractionInterTarget = 0.0f;
        } else if (fractionInterTarget > 1.0f) {
            fractionInterTarget = 1.0f;
        }

        if (fractionInterTarget <= m_fFractionInterToStopMovingTarget) {
            f32 inter = (m_fFractionInterToStopMovingTarget == 0.0f)
                ? 0.0f
                : (m_fFractionInterToStopMovingTarget - fractionInterTarget) / m_fFractionInterToStopMovingTarget;
            inter = SmoothInter(inter);

            m_vecTargetWhenInterPol.x = m_cvecStartingTargetForInterPol.x + inter * m_cvecTargetSpeedAtStartInter.x;
            m_vecTargetWhenInterPol.y = m_cvecStartingTargetForInterPol.y + inter * m_cvecTargetSpeedAtStartInter.y;
            m_vecTargetWhenInterPol.z = m_cvecStartingTargetForInterPol.z + inter * m_cvecTargetSpeedAtStartInter.z;
            CopyVec4(Target, m_vecTargetWhenInterPol);
        } else if (fractionInterTarget > m_fFractionInterToStopMovingTarget) {
            f32 inter = (m_fFractionInterToStopCatchUp == 0.0f)
                ? 1.0f
                : (fractionInterTarget - m_fFractionInterToStopMovingTarget) / m_fFractionInterToStopCatchUpTarget;
            inter = SmoothInter(inter);

            Target.x = m_vecTargetWhenInterPol.x + inter * (Cams[ActiveCam].m_cvecTargetCoorsForFudgeInter.x - m_vecTargetWhenInterPol.x);
            Target.y = m_vecTargetWhenInterPol.y + inter * (Cams[ActiveCam].m_cvecTargetCoorsForFudgeInter.y - m_vecTargetWhenInterPol.y);
            Target.z = m_vecTargetWhenInterPol.z + inter * (Cams[ActiveCam].m_cvecTargetCoorsForFudgeInter.z - m_vecTargetWhenInterPol.z);
        }

        if (fractionInter <= m_fFractionInterToStopMoving) {
            f32 inter = (m_fFractionInterToStopMoving == 0.0f)
                ? 0.0f
                : (m_fFractionInterToStopMoving - fractionInter) / m_fFractionInterToStopMoving;
            inter = SmoothInter(inter);

            m_vecSourceWhenInterPol.x = m_cvecStartingSourceForInterPol.x + inter * m_cvecSourceSpeedAtStartInter.x;
            m_vecSourceWhenInterPol.y = m_cvecStartingSourceForInterPol.y + inter * m_cvecSourceSpeedAtStartInter.y;
            m_vecSourceWhenInterPol.z = m_cvecStartingSourceForInterPol.z + inter * m_cvecSourceSpeedAtStartInter.z;

            if (m_bLookingAtPlayer) {
                ClampPlayerMinDist(m_vecSourceWhenInterPol, Target);
            }

            m_vecUpWhenInterPol.x = m_cvecStartingUpForInterPol.x + inter * m_cvecUpSpeedAtStartInter.x;
            m_vecUpWhenInterPol.y = m_cvecStartingUpForInterPol.y + inter * m_cvecUpSpeedAtStartInter.y;
            m_vecUpWhenInterPol.z = m_cvecStartingUpForInterPol.z + inter * m_cvecUpSpeedAtStartInter.z;
            m_fFOVWhenInterPol = m_fStartingFOVForInterPol + inter * m_fFOVSpeedAtStartInter;

            CopyVec4(CamSource, m_vecSourceWhenInterPol);
            CamFront.x = Target.x - CamSource.x;
            CamFront.y = Target.y - CamSource.y;
            CamFront.z = Target.z - CamSource.z;
            FUN_0037d598(this, &CamSource, &m_vecTargetWhenInterPol, &m_vecUpWhenInterPol, &m_fFOVWhenInterPol);
            NormaliseVec(CamFront);
            if (m_bLookingAtPlayer == 1) {
                CamUp = CVectorPad(0.0f, 0.0f, 1.0f);
            } else {
                CopyVec4(CamUp, m_vecUpWhenInterPol);
            }
            NormaliseVec(CamUp);

            OrthonormaliseBasis(Cams[ActiveCam].Mode, CamFront, CamUp, CamRight);
            FOV = m_fFOVWhenInterPol;
        } else if (fractionInter > m_fFractionInterToStopMoving && fractionInter <= 1.0f) {
            f32 inter = (m_fFractionInterToStopCatchUp == 0.0f)
                ? 1.0f
                : (fractionInter - m_fFractionInterToStopMoving) / m_fFractionInterToStopCatchUp;
            inter = SmoothInter(inter);

            if (IsNonZeroVec(m_vecSourceWhenInterPol)) {
                CamSource.x = m_vecSourceWhenInterPol.x + inter * (Cams[ActiveCam].Source.x - m_vecSourceWhenInterPol.x);
                CamSource.y = m_vecSourceWhenInterPol.y + inter * (Cams[ActiveCam].Source.y - m_vecSourceWhenInterPol.y);
                CamSource.z = m_vecSourceWhenInterPol.z + inter * (Cams[ActiveCam].Source.z - m_vecSourceWhenInterPol.z);
            } else {
                CopyVec4(CamSource, Cams[ActiveCam].Source);
            }

            if (m_bLookingAtPlayer) {
                ClampPlayerMinDist(CamSource, Target);
            }

            if (m_fFOVWhenInterPol != 0.0f) {
                FOV = m_fFOVWhenInterPol + inter * (Cams[ActiveCam].FOV - m_fFOVWhenInterPol);
            } else {
                FOV = Cams[ActiveCam].FOV;
            }

            if (IsNonZeroVec(m_vecUpWhenInterPol)) {
                CamUp.x = m_vecUpWhenInterPol.x + inter * (Cams[ActiveCam].Up.x - m_vecUpWhenInterPol.x);
                CamUp.y = m_vecUpWhenInterPol.y + inter * (Cams[ActiveCam].Up.y - m_vecUpWhenInterPol.y);
                CamUp.z = m_vecUpWhenInterPol.z + inter * (Cams[ActiveCam].Up.z - m_vecUpWhenInterPol.z);
            } else {
                CopyVec4(CamUp, Cams[ActiveCam].Up);
            }

            deltaBeta = Cams[ActiveCam].m_fTrueBeta - m_fBetaWhenInterPol;
            FUN_00371a68(&deltaBeta);

            CamFront.x = Target.x - CamSource.x;
            CamFront.y = Target.y - CamSource.y;
            CamFront.z = Target.z - CamSource.z;
            FUN_0037d598(this, &CamSource, &Target, &CamUp, &FOV);
            NormaliseVec(CamFront);
            if (m_bLookingAtPlayer == 1) {
                CamUp = CVectorPad(0.0f, 0.0f, 1.0f);
            }

            OrthonormaliseBasis(Cams[ActiveCam].Mode, CamFront, CamUp, CamRight);
            if (m_fFOVWhenInterPol != 0.0f) {
                FOV = m_fFOVWhenInterPol;
            } else {
                FOV = Cams[ActiveCam].FOV;
            }
        }

        f32 distX = CamSource.x - Target.x;
        f32 distY = CamSource.y - Target.y;
        f32 distZ = CamSource.z - Target.z;
        f32 distOnGround = CamSqrtf(distX * distX + distY * distY);
        f32 alpha = GetATanOfXY(distOnGround, distZ);
        f32 beta = GetATanOfXY(distX, distY);
        FUN_00294140(&Cams[ActiveCam], &CamSource, &Target, &CamUp, &alpha, &beta, &FOV);
    } else {
        CopyVec4(CamSource, Cams[ActiveCam].Source);
        CopyVec4(CamUp, Cams[ActiveCam].Up);
        if (m_bMoveCamToAvoidGeom) {
            CamSource.x += m_vecClearGeometryVec.x;
            CamSource.y += m_vecClearGeometryVec.y;
            CamSource.z += m_vecClearGeometryVec.z;
            CamFront.x = Cams[ActiveCam].m_cvecTargetCoorsForFudgeInter.x - CamSource.x;
            CamFront.y = Cams[ActiveCam].m_cvecTargetCoorsForFudgeInter.y - CamSource.y;
            CamFront.z = Cams[ActiveCam].m_cvecTargetCoorsForFudgeInter.z - CamSource.z;
            NormaliseVec(CamFront);
            CVectorPad right = CrossProductVec(CamFront, CamUp);
            NormaliseVec(right);
            CamUp = CrossProductVec(right, CamFront);
            NormaliseVec(CamUp);
        } else {
            CopyVec4(CamFront, Cams[ActiveCam].Front);
            CopyVec4(CamUp, Cams[ActiveCam].Up);
        }
        FOV = Cams[ActiveCam].FOV;
    }

    if (m_uiTransitionState != 0 &&
        m_bLookingAtPlayer == 1 && !m_bLookingAtVector &&
        FUN_0040d3f0() == 0 && m_bPlayerIsInGarage == 0) {
        CEntity* entity = NULL;
        CVectorPad colPoint;
        if (FUN_001908c0(&((CEntity*)m_pTargetEntity)->m_matrix.pos, &CamSource, &colPoint, &entity, 1, 0, 0, 1, 0, 1, 1, 0, 0) != 0) {
            CopyVec4(CamSource, colPoint);
            FUN_0018f3b0(0.05f, D_0051E490);
        }
    }

    f32 drunkness = m_Blur.Drunkness;
    if (drunkness > 0.0f) {
        u32 tableIndex = (u32)(s32)(D_00488F6C * 2.8444445f) & 0x3FF;
        D_00488F6C += 5.0f;
        Cams[ActiveCam].FOV *= (drunkness + 1.0f);

        CamSource.x += -0.02f * drunkness * D_0072E658[tableIndex];
        CamSource.z += -0.02f * drunkness * D_0072D658[tableIndex];

        CamUp.x += 0.05f * drunkness * D_0072E658[tableIndex];
        CamUp.y += 0.05f * drunkness * D_0072D658[tableIndex];
        NormaliseVec(CamUp);

        CamFront.x += -0.1f * drunkness * D_0072E658[tableIndex];
        CamFront.y += -0.1f * drunkness * D_0072D658[tableIndex];
        NormaliseVec(CamFront);
    }

    CamRight = CrossProductVec(CamUp, CamFront);
    m_matrix.right.x = CamRight.x;
    m_matrix.right.y = CamRight.y;
    m_matrix.right.z = CamRight.z;
    m_matrix.up.x = CamFront.x;
    m_matrix.up.y = CamFront.y;
    m_matrix.up.z = CamFront.z;
    m_matrix.at.x = CamUp.x;
    m_matrix.at.y = CamUp.y;
    m_matrix.at.z = CamUp.z;
    m_matrix.pos.x = CamSource.x;
    m_matrix.pos.y = CamSource.y;
    m_matrix.pos.z = CamSource.z;

    f32 shakeStrength = m_fCamShakeForce - (f32)(D_004CD104 - m_uiCamShakeStart) * 0.00028f;
    if (shakeStrength > 2.0f) {
        shakeStrength = 2.0f;
    }
    if (shakeStrength < 0.0f) {
        shakeStrength = 0.0f;
    }
    u16 shakeRand = (u16)FUN_00408058();
    f32 shakeOffset = shakeStrength * 0.1f;
    m_matrix.pos.x += (f32)((s32)(shakeRand & 0xF) - 7) * shakeOffset;
    m_matrix.pos.y += (f32)((s32)((shakeRand & 0xF0) >> 4) - 7) * shakeOffset;
    m_matrix.pos.z += (f32)((s32)((shakeRand & 0xF00) >> 8) - 7) * shakeOffset;

    if (shakeOffset > 0.0f && m_Blur.m_BlurType != 1) {
        m_Blur.m_BlurType = 0xB;
        s32 alpha = (s32)(shakeStrength * 255.0f) + 25;
        if (alpha > 150) {
            alpha = 150;
        }
        m_Blur.m_imotionBlurAddAlpha = alpha;
    } else if (m_Blur.m_BlurType == 0xB) {
        m_Blur.m_BlurType = 0;
        m_Blur.m_imotionBlurAddAlpha = -1;
    }

    FUN_0037df48(this);
    FUN_0037b2c8(this);
    FUN_002653e0(FOV + D_00481CDC);

    u8* frame = (u8*)FUN_0018f440(m_pRwCamera);
    u8* rwMat = frame + 0x10;
    m_vecGameCamPos.x = m_matrix.pos.x;
    m_vecGameCamPos.y = m_matrix.pos.y;
    m_vecGameCamPos.z = m_matrix.pos.z;
    *(f32*)(rwMat + 0x30) = m_matrix.pos.x;
    *(f32*)(rwMat + 0x34) = m_matrix.pos.y;
    *(f32*)(rwMat + 0x38) = m_matrix.pos.z;
    *(f32*)(rwMat + 0x20) = m_matrix.up.x;
    *(f32*)(rwMat + 0x24) = m_matrix.up.y;
    *(f32*)(rwMat + 0x28) = m_matrix.up.z;
    *(f32*)(rwMat + 0x10) = m_matrix.at.x;
    *(f32*)(rwMat + 0x14) = m_matrix.at.y;
    *(f32*)(rwMat + 0x18) = m_matrix.at.z;
    *(f32*)(rwMat + 0x00) = m_matrix.right.x;
    *(f32*)(rwMat + 0x04) = m_matrix.right.y;
    *(f32*)(rwMat + 0x08) = m_matrix.right.z;
    FUN_001b4688(frame);
    FUN_0037d6f0(this);

    if ((D_004CD124 & 0xF) == 3) {
        DistanceToWater = FUN_002717f8(m_matrix.pos.x, m_matrix.pos.y);
    }

    if (*(s32*)(GetCutsceneMgr() + 0x1C) == 0 || *(s32*)(GetCutsceneMgr() + 0x24) != 0) {
        LODDistMultiplier = 70.0f / D_00487484;

        bool isHeliOrPlane = false;
        if (FUN_0024a2d0() != NULL) {
            u32 flags = *(u32*)(*(u8**)((u8*)FUN_0024a2d0() + 0x160) + 0xD0);
            bool isHeli = (flags & 0x2000000) != 0;
            bool isPlane = (*(u32*)(*(u8**)((u8*)FUN_0024a2d0() + 0x160) + 0xD0) & 0x4000000) != 0;
            isHeliOrPlane = isHeli || isPlane;
        }
        if ((m_matrix.pos.z > 55.0f && FUN_0024a2d0() != NULL && isHeliOrPlane) ||
            *(s32*)((u8*)FUN_0024a430() + 0x858) != 0) {
            f32 heightScale = (m_matrix.pos.z - 55.0f) * 0.016666668f;
            if (heightScale < 0.0f) {
                heightScale = 0.0f;
            }
            LODDistMultiplier *= (heightScale + 1.0f);

            f32 heightScale2 = (m_matrix.pos.z - 55.0f) * 0.016666668f;
            if (heightScale2 > 1.0f) {
                heightScale2 = 1.0f;
            }
            f32 newNear = (heightScale2 + 1.0f) * 0.1125f;
            if (FUN_0018f448(D_0051E490) >= 0.1125f) {
                FUN_0018f3b0(newNear, D_0051E490);
            }
        }
        if (LODDistMultiplier > 2.0f) {
            LODDistMultiplier = 2.0f;
        }
    } else {
        LODDistMultiplier = 1.0f;
    }

    D_004CD130 = FUN_0018f448(m_pRwCamera);
    D_004CD12C = FUN_0018f3f8(m_pRwCamera);
    GenerationDistMultiplier = LODDistMultiplier;
    LODDistMultiplier *= D_004887F8;

    if (m_bJustInitalised == 1 || m_bJust_Switched == 1) {
        m_PreviousCameraPosition.x = m_matrix.pos.x;
        m_PreviousCameraPosition.y = m_matrix.pos.y;
        m_PreviousCameraPosition.z = m_matrix.pos.z;
        m_bJustInitalised = 0;
    }
    f32 dx = m_matrix.pos.x - m_PreviousCameraPosition.x;
    f32 dy = m_matrix.pos.y - m_PreviousCameraPosition.y;
    f32 dz = m_matrix.pos.z - m_PreviousCameraPosition.z;
    m_CameraSpeedSoFar += CamSqrtf(dx * dx + dy * dy + dz * dz);
    m_iNumFramesSoFar++;
    if (m_iNumFramesSoFar == m_iWorkOutSpeedThisNumFrames) {
        m_CameraAverageSpeed = m_CameraSpeedSoFar / (f32)m_iNumFramesSoFar;
        m_CameraSpeedSoFar = 0.0f;
        m_iNumFramesSoFar = 0;
    }
    m_PreviousCameraPosition.x = m_matrix.pos.x;
    m_PreviousCameraPosition.y = m_matrix.pos.y;
    m_PreviousCameraPosition.z = m_matrix.pos.z;

    if (Cams[ActiveCam].DirectionWasLooking != 3 && Cams[ActiveCam].Mode != 0x25) {
        CopyVec4(Cams[ActiveCam].Source, Cams[ActiveCam].SourceBeforeLookBehind);
        Orientation += 3.1415927f;
    }

    if (m_uiTransitionState != 0) {
        s32 otherCam = (ActiveCam + 1) & 1;
        if (Cams[otherCam].CamTargetEntity != NULL &&
            m_pTargetEntity != NULL &&
            ((CEntity*)m_pTargetEntity)->IsPed() &&
            !Cams[otherCam].CamTargetEntity->IsVehicle() &&
            Cams[ActiveCam].Mode != 0x25 &&
            Cams[otherCam].DirectionWasLooking != 3) {
            CopyVec4(Cams[otherCam].Source, Cams[ActiveCam & 1].SourceBeforeLookBehind);
            Orientation += 3.1415927f;
        }
    }

    m_bMoveCamToAvoidGeom = 0;
    m_bCameraJustRestored = 0;
}

extern "C" {
void FUN_00378dd8(u8* cam) {
    ((CCamera*)cam)->Process();
}
#else
INCLUDE_ASM("asm/nonmatchings/camera", FUN_00378dd8);
#endif

} // extern "C"
