#include "common.h"
#include "CVector.h"
#include "CEntity.h"
#include "CCamera.h"
#include "CAutomobile.h"

extern "C" {
    extern u8 D_00487ABC;
    extern u32 D_004B1790[2];
    extern u32 D_004B1798[2];
    extern u32 D_004B17A0[2];
    extern u64 D_004B17A8[2];

    extern u32 D_004E4910[];
    extern u8 D_004CD128;
    extern f32 D_0051E490;

    extern s32 D_004CD10C;
    extern s32 D_00486518;

    extern s32 D_00514970;
    extern CVector4 D_00514960;
    extern s32 D_00514990;
    extern CVector4 D_00514980;
    extern s32 D_005149B0;
    extern CVector4 D_005149A0;
    extern s32 D_005149B8;
    extern f32 D_005149B4;
    extern s32 D_005149C0;
    extern f32 D_005149BC;
    extern s32 D_005149C8;
    extern f32 D_005149C4;
    extern u8 D_006F4D54;

    extern void* D_0048A2A0;
    extern u16 D_004FF3C8[];
    extern u16 D_004FF5C8[];
    extern const char D_004B1700[];
    extern f32 D_0072D658[];
    extern f32 D_0072E658[];

    void* FUN_002bd148(s32 size);
    void* FUN_003fb340(void* mem);
    u16* FUN_003fb1a8(void* text, const char* key);
    void FUN_001a7660(const char* src, u16* dst);
    u16* FUN_001a7690(u16* dst, u16* src);
    u16* FUN_001a76f8(u16* dst, u16* src);
    void FUN_003fb290(u16* s);
    void* FUN_002852a8(s32 pad);
    s32 FUN_00286180(void* pad);
    void FUN_00371938(f32 target, f32 accel, f32 maxSpeed, f32* val, f32* speed, s32 isAngle);
    f32 FUN_0044a0e0(f32 angle);

    u32 FUN_00408058(void);
    f32 FUN_004080b8(void);
    s64 FUN_00443bc8(u32 a, s32 b);
    void FUN_001e9078(f32 size, s32 type, void* pos, void* dir, s32 ent, void* col, s32 rot, s32 a7, u8 a8, s32 lifeSpan = 0);
    void FUN_00154c38(s32 soundId, void* pos, s32 unk);
    void FUN_00291078(f32 speed, void* pos);

    void* FUN_00377460(void* cam);
    f32 FUN_0044a648(f32 y, f32 x);
    f32 FUN_00369178(f32 angle);
    void FUN_0018f3b0(f32 a, f32 b);
    f32 FUN_0044a2d0(f32 angle);
    void FUN_00371a68(f32* angle);

    s32 FUN_002cea70(void* weap);
    s32 FUN_0024a430(void);
    s32 FUN_00219d50(void);
    s32 FUN_001908c0(void* a, void* b, void* c, void* d, s32 e, s32 f, s32 g, s32 h);
    void FUN_002a2868(f32 a, void* b, void* c);
    void FUN_00371a98(f32 a, void* b, void* c, void* d, void* e);
    void FUN_002924a0(void* cam);
    s32 FUN_0020c310(void* veh);

    extern char D_004FF2C8[];
    extern const char D_004B1628[];
    extern const char D_004B1630[];
    extern const char D_004B1638[];
    extern const char D_004B1648[];
    extern const char D_004B1650[];
    extern const char D_004B1660[];
    extern const char D_004B1670[];
    extern const char D_004B1688[];
    extern const char D_004B1698[];
    extern const char D_004B16B0[];
    extern const char D_004B16C8[];
    extern const char D_004B16D0[];
    extern const char D_004B16D8[];
    extern const char D_004B16E0[];
    extern const char D_004B16E8[];
    extern const char D_004B16F0[];
    extern const char D_004B16F8[];
    void FUN_0045f378(char* dst, const char* fmt, ...);
    f64 FUN_00445600(f32 x);
    void* FUN_004769a0(void);
    char* FUN_003fa798(u16* src);
    char* FUN_003fa808(u16* src);

    extern u8 D_00481CD8;
    extern f32 D_00481CE4;
    f32 FUN_0044a448(f32 x);
    void FUN_00404ce8(void* quat, void* axis, f32 angle);
    void FUN_00404be0(void* quat, void* vec);

    extern f32 D_004CD110;
    void* FUN_0024a2d0(void);
    s32 FUN_003e6938(void* veh);
    void FUN_002edcd8(void* ik, void* outPos, s32 bone);
}

static inline f32 sqrtf_inline(f32 x) {
    f32 res;
    __asm__("sqrt.s %0, %1" : "=f"(res) : "f"(x));
    return res;
}

INCLUDE_ASM("asm/nonmatchings/empire", FUN_0028b2c0);

#ifdef NON_MATCHING
extern "C" void FUN_0028e2b8(const char* key, void* val1, s32 mode, void* val2, s32 flag, s32 indent) {
    if (key == NULL) {
        return;
    }

    D_004FF2C8[0] = 0;
    if (flag == 1) {
        if (*(s32*)val2 < 10) {
            FUN_0045f378(D_004FF2C8, D_004B1628, *(s32*)val1);
        } else {
            FUN_0045f378(D_004FF2C8, D_004B1630, *(s32*)val1);
        }
    } else if (val2 == NULL) {
        if (val1 != NULL) {
            switch (mode) {
            case 0:
                FUN_0045f378(D_004FF2C8, D_004B16C8, *(s32*)val1);
                break;
            case 1:
                FUN_0045f378(D_004FF2C8, D_004B16D0, FUN_00445600(*(f32*)val1));
                break;
            case 2:
                FUN_0045f378(D_004FF2C8, D_004B16D8, *(s32*)val1);
                break;
            case 3:
                if (*(s32*)((u8*)FUN_004769a0() + 4) == 4) {
                    FUN_0045f378(D_004FF2C8, D_004B16F0, FUN_00445600(*(f32*)val1));
                } else {
                    FUN_0045f378(D_004FF2C8, D_004B16F8, FUN_00445600(*(f32*)val1));
                }
                break;
            case 4:
                FUN_0045f378(D_004FF2C8, D_004B16E8, *(s32*)val1);
                break;
            case 5:
                FUN_0045f378(D_004FF2C8, D_004B16E0, FUN_00445600(*(f32*)val1));
                break;
            }
        }
    } else {
        const char* fmt;
        switch (mode) {
        case 0:
            fmt = D_004B1638;
            if (D_0048A2A0 == NULL) {
                D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
            }
            FUN_0045f378(D_004FF2C8, fmt, *(s32*)val1, FUN_003fa808(FUN_003fb1a8(D_0048A2A0, D_004B1648)), *(s32*)val2);
            break;
        case 1:
            if (D_0048A2A0 == NULL) {
                D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
            }
            FUN_0045f378(D_004FF2C8, D_004B1650, FUN_00445600(*(f32*)val1), FUN_003fa808(FUN_003fb1a8(D_0048A2A0, D_004B1648)), FUN_00445600(*(f32*)val2));
            break;
        case 2:
            fmt = D_004B1660;
            if (D_0048A2A0 == NULL) {
                D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
            }
            FUN_0045f378(D_004FF2C8, fmt, *(s32*)val1, FUN_003fa808(FUN_003fb1a8(D_0048A2A0, D_004B1648)), *(s32*)val2);
            break;
        case 3:
            if (*(s32*)((u8*)FUN_004769a0() + 4) == 4) {
                fmt = D_004B1698;
            } else {
                fmt = D_004B16B0;
            }
            if (D_0048A2A0 == NULL) {
                D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
            }
            FUN_0045f378(D_004FF2C8, fmt, FUN_00445600(*(f32*)val1), FUN_003fa798(FUN_003fb1a8(D_0048A2A0, D_004B1648)), FUN_00445600(*(f32*)val2));
            break;
        case 4:
            fmt = D_004B1688;
            if (D_0048A2A0 == NULL) {
                D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
            }
            FUN_0045f378(D_004FF2C8, fmt, *(s32*)val1, FUN_003fa808(FUN_003fb1a8(D_0048A2A0, D_004B1648)), *(s32*)val2);
            break;
        case 5:
            if (D_0048A2A0 == NULL) {
                D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
            }
            FUN_0045f378(D_004FF2C8, D_004B1670, FUN_00445600(*(f32*)val1), FUN_003fa808(FUN_003fb1a8(D_0048A2A0, D_004B1648)), FUN_00445600(*(f32*)val2));
            break;
        }
    }

    if ((u32)(indent - 1) < 0xFF) {
        u16 buf[256];
        u16 space[8];
        buf[0] = 0;
        FUN_001a7660(D_004B1700, space);
        if (indent > 1) {
            for (s32 i = indent - 1; i != 0; i--) {
                FUN_001a7690(buf, space);
            }
        }
        FUN_001a76f8(D_004FF3C8, buf);
        if (D_0048A2A0 == NULL) {
            D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
        }
        FUN_001a7690(D_004FF3C8, FUN_003fb1a8(D_0048A2A0, key));
        FUN_003fb290(D_004FF3C8);
        FUN_001a7660(D_004FF2C8, D_004FF5C8);
    } else {
        if (D_0048A2A0 == NULL) {
            D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
        }
        FUN_001a76f8(D_004FF3C8, FUN_003fb1a8(D_0048A2A0, key));
        FUN_003fb290(D_004FF3C8);
        FUN_001a7660(D_004FF2C8, D_004FF5C8);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_0028e2b8);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_0028e7e8(const char* key1, const char* key2, s32 indent) {
    if (key1 == NULL || key2 == NULL) {
        return;
    }

    D_004FF5C8[0] = 0;
    if (D_0048A2A0 == NULL) {
        D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
    }
    FUN_001a76f8(D_004FF5C8, FUN_003fb1a8(D_0048A2A0, key2));

    if ((u32)(indent - 1) < 0xFF) {
        u16 buf[256];
        u16 space[8];
        buf[0] = 0;
        FUN_001a7660(D_004B1700, space);
        if (indent > 1) {
            for (s32 i = indent - 1; i != 0; i--) {
                FUN_001a7690(buf, space);
            }
        }
        FUN_001a76f8(D_004FF3C8, buf);
        if (D_0048A2A0 == NULL) {
            D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
        }
        FUN_001a7690(D_004FF3C8, FUN_003fb1a8(D_0048A2A0, key1));
        FUN_003fb290(D_004FF3C8);
    } else {
        if (D_0048A2A0 == NULL) {
            D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
        }
        FUN_001a76f8(D_004FF3C8, FUN_003fb1a8(D_0048A2A0, key1));
        FUN_003fb290(D_004FF3C8);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_0028e7e8);
#endif

INCLUDE_ASM("asm/nonmatchings/empire", FUN_0028e980);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_0028fab8);

extern "C" s32 FUN_00290c28(s32 val) {
    s32 count = 0;
    while (val >= 60) {
        val -= 60;
        count++;
    }
    return count;
}

extern "C" s32 FUN_00290c58(s32 val) {
    while (val >= 60) {
        val -= 60;
    }
    return val > -1 ? val : -val;
}

#ifdef NON_MATCHING
extern "C" void FUN_00290c98(f32 speed, void* pos, s32 unk) {
    u32 col[2];
    CVector dir;
    f32 minXY = -0.35f;
    f32 maxXY = 0.35f;
    f32 minZ = 0.1f;
    f32 maxSize = 0.05f;
    col[0] = D_004B1790[0];
    col[1] = D_004B1790[1];

    for (s32 i = 9; i >= 0; i--) {
        f32 rangeXY = maxXY - minXY;
        dir.x = minXY + rangeXY * FUN_004080b8();
        dir.y = minXY + rangeXY * FUN_004080b8();
        dir.z = speed * 0.0002f + minZ + (0.25f - minZ) * FUN_004080b8();
        s64 r = FUN_00443bc8(FUN_00408058(), 80);
        D_00487ABC++;
        u8 flags = D_00487ABC & 3;
        f32 sz = (maxSize - 0.01f) * FUN_004080b8() + 0.01f;
        u32* c = &col[(D_00487ABC & 1) == 0 ? 1 : 0];
        FUN_001e9078(sz, 0x3E, pos, &dir, 0, c, (s32)(((u64)r << 1) >> 32) - 40, 0, flags);
    }
    FUN_00154c38(0x50, pos, unk);
}

extern "C" void FUN_00290e88(f32 speed, void* pos, s32 unk) {
    u32 col[2];
    CVector dir;
    f32 minXY = -0.35f;
    f32 maxXY = 0.35f;
    f32 minZ = 0.1f;
    f32 maxSize = 0.05f;
    col[0] = D_004B1790[0];
    col[1] = D_004B1790[1];

    for (s32 i = 9; i >= 0; i--) {
        f32 rangeXY = maxXY - minXY;
        dir.x = minXY + rangeXY * FUN_004080b8();
        dir.y = minXY + rangeXY * FUN_004080b8();
        dir.z = speed * 0.0002f + minZ + (0.25f - minZ) * FUN_004080b8();
        s64 r = FUN_00443bc8(FUN_00408058(), 80);
        D_00487ABC++;
        u8 flags = D_00487ABC & 3;
        f32 sz = (maxSize - 0.01f) * FUN_004080b8() + 0.01f;
        u32* c = &col[(D_00487ABC & 1) == 0 ? 1 : 0];
        FUN_001e9078(sz, 0x3E, pos, &dir, 0, c, (s32)(((u64)r << 1) >> 32) - 40, 0, flags);
    }
    FUN_00154c38(0x50, pos, unk);
}

extern "C" void FUN_00291078(f32 speed, void* pos) {
    u32 col[2];
    CVector dir;
    f32 minXY = -0.35f;
    f32 maxXY = 0.35f;
    f32 minZ = 0.1f;
    f32 maxSize = 0.2f;
    col[0] = D_004B1798[0];
    col[1] = D_004B1798[1];

    for (s32 i = 9; i >= 0; i--) {
        f32 rangeXY = maxXY - minXY;
        dir.x = minXY + rangeXY * FUN_004080b8();
        dir.y = minXY + rangeXY * FUN_004080b8();
        dir.z = speed * 0.0002f + minZ + (0.25f - minZ) * FUN_004080b8();
        s64 r = FUN_00443bc8(FUN_00408058(), 80);
        D_00487ABC++;
        u8 flags = D_00487ABC & 3;
        f32 sz = (maxSize - 0.02f) * FUN_004080b8() + 0.02f;
        u32* c = &col[(D_00487ABC & 1) == 0 ? 1 : 0];
        FUN_001e9078(sz, 0x3E, pos, &dir, 0, c, (s32)(((u64)r << 1) >> 32) - 40, 0, flags);
    }
}

extern "C" void FUN_00291250(void* pos, s32 unk) {
    CVectorPad p = *(CVectorPad*)pos;
    FUN_00291078(*(f32*)&p, &p);
    FUN_00154c38(0x54, pos, unk);
}

extern "C" void FUN_002912b8(f32 speed, void* pos, s32 unk) {
    CVector dir;
    u32 col;
    f32 s = speed * 0.0002f;
    f32 minXY = -0.35f;
    f32 minSize = 0.02f;

    for (s32 i = 44; i >= 0; i--) {
        f32 rangeXY = 0.35f - minXY;
        dir.x = minXY + rangeXY * FUN_004080b8();
        dir.y = minXY + rangeXY * FUN_004080b8();
        dir.z = s + FUN_004080b8() * 0.15f + 0.1f;
        s64 r = FUN_00443bc8(FUN_00408058(), 80);
        D_00487ABC++;
        u8 flags = D_00487ABC & 3;
        f32 sz = minSize + (0.2f - minSize) * FUN_004080b8();
        f32 shade = FUN_004080b8() * 0.5f + 0.5f;
        u32 c = (u32)(s32)(shade * 128.0f) & 0xFF;
        col = c | (c << 8) | (c << 16) | 0xFF000000;
        FUN_001e9078(sz, 0x3E, pos, &dir, 0, &col, (s32)(((u64)r << 1) >> 32) - 40, 0, flags);
    }
    FUN_00154c38(0x51, pos, unk);
}

extern "C" void FUN_00291548(f32 speed, void* pos, s32 unk) {
    CVector dir;
    u32 col;
    f32 s = speed * 0.0002f;
    f32 minXY = -0.35f;
    f32 minSize = 0.01f;

    for (s32 i = 19; i >= 0; i--) {
        f32 rangeXY = 0.35f - minXY;
        dir.x = minXY + rangeXY * FUN_004080b8();
        dir.y = minXY + rangeXY * FUN_004080b8();
        dir.z = s + FUN_004080b8() * 0.15f + 0.1f;
        s64 r = FUN_00443bc8(FUN_00408058(), 80);
        D_00487ABC++;
        u8 flags = D_00487ABC & 3;
        f32 sz = minSize + (0.04f - minSize) * FUN_004080b8();
        f32 shade = FUN_004080b8() * 0.5f + 0.5f;
        u32 c = (u32)(s32)(shade * 128.0f) & 0xFF;
        col = c | (c << 8) | (c << 16) | 0xFF000000;
        FUN_001e9078(sz, 0x3E, pos, &dir, 0, &col, (s32)(((u64)r << 1) >> 32) - 40, 0, flags);
    }
    FUN_00154c38(0x51, pos, unk);
}

extern "C" void FUN_002917d8(f32 speed, void* pos, s32 unk) {
    u32 col[2];
    CVector dir;
    u64 col2[2];
    CVector dir2;
    col[0] = D_004B17A0[0];
    col[1] = D_004B17A0[1];
    f32 s = speed * 0.0002f;
    f32 minSize = 0.02f;
    f32 half = 0.5f;

    for (s32 i = 0; i < 16; i++) {
        dir.x = FUN_004080b8() * 0.7f - 0.35f;
        dir.y = FUN_004080b8() * 0.7f - 0.35f;
        dir.z = s + FUN_004080b8() * 0.15f + 0.1f;
        s64 r = FUN_00443bc8(FUN_00408058(), 80);
        s32 rot = (s32)(((u64)r << 1) >> 32) - 40;
        D_00487ABC++;
        u8 flags = D_00487ABC & 3;
        f32 sz = minSize + (0.2f - minSize) * FUN_004080b8();
        u32* c = &col[(D_00487ABC & 1) == 0 ? 1 : 0];
        FUN_001e9078(sz, 0x3E, pos, &dir, 0, c, rot, 0, flags);
        if (i % 7 == 0) {
            col2[0] = D_004B17A8[0];
            col2[1] = D_004B17A8[1];
            dir2.x = dir.x * half;
            dir2.y = dir.y * half;
            dir2.z = dir.z * half;
            FUN_001e9078(0.1f, 9, pos, &dir2, 0, (u32*)col2 + (D_00487ABC & 3), rot, 0, 1);
        }
    }
    FUN_00154c38(0x53, pos, unk);
}

extern "C" void FUN_00291a88(f32 speed, void* pos, s32 unk) {
    u32 col[2];
    CVector dir;
    f32 minXY = -0.35f;
    f32 maxXY = 0.35f;
    f32 minZ = 0.1f;
    f32 maxSize = 0.2f;
    col[0] = D_004B1798[0];
    col[1] = D_004B1798[1];

    for (s32 i = 31; i >= 0; i--) {
        f32 rangeXY = maxXY - minXY;
        dir.x = minXY + rangeXY * FUN_004080b8();
        dir.y = minXY + rangeXY * FUN_004080b8();
        dir.z = speed * 0.0002f + minZ + (0.25f - minZ) * FUN_004080b8();
        s64 r = FUN_00443bc8(FUN_00408058(), 80);
        D_00487ABC++;
        u8 flags = D_00487ABC & 3;
        f32 sz = (maxSize - 0.02f) * FUN_004080b8() + 0.02f;
        u32* c = &col[(D_00487ABC & 1) == 0 ? 1 : 0];
        FUN_001e9078(sz, 0x3E, pos, &dir, 0, c, (s32)(((u64)r << 1) >> 32) - 40, 0, flags);
    }
    FUN_00154c38(0x53, pos, unk);
}

extern "C" void FUN_00291c78(void* pos, s32 unk) {
    CVector dir;
    u32 col;
    f32 minXY = -0.005f;
    f32 maxXY = 0.005f;
    f32 minZ = -0.01f;

    for (s32 i = 4; i >= 0; i--) {
        f32 rangeXY = maxXY - minXY;
        dir.x = minXY + rangeXY * FUN_004080b8();
        dir.y = minXY + rangeXY * FUN_004080b8();
        dir.z = minZ + -minZ * FUN_004080b8();
        s64 r = FUN_00443bc8(FUN_00408058(), 80);
        D_00487ABC++;
        u8 flags = D_00487ABC & 3;
        FUN_004080b8();
        f32 shade = FUN_004080b8() * 0.25f + 0.5f;
        u32 c = (u32)(s32)(shade * 128.0f) & 0xFF;
        col = c | (c << 8) | (c << 16) | 0x80000000;
        FUN_001e9078(0.1f, 0x16, pos, &dir, 0, &col, (s32)(((u64)r << 1) >> 32) - 40, 0, flags);
    }
    FUN_00154c38(0x28, pos, unk);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/empire", FUN_00290c98);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00290e88);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00291078);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00291250);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_002912b8);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00291548);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_002917d8);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00291a88);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00291c78);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00291ed0(CVectorPad* pos) {
    CVectorPad dir;
    dir.x = D_006F44D0.m_matrix.pos.x - pos->x;
    dir.y = D_006F44D0.m_matrix.pos.y - pos->y;
    dir.z = 0.0f;
    if (dir.x * dir.x + dir.y * dir.y < 0.01f) {
        dir.x = 1.0f;
    }
    f32 magSq = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
    if (magSq <= 0.0f) {
        dir.x = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_inline(magSq);
        dir.x *= inv;
        dir.y *= inv;
        dir.z *= inv;
    }

    CVectorPad up(0.0f, 0.0f, 1.0f);
    CVectorPad right(
        up.y * dir.z - up.z * dir.y,
        up.z * dir.x - up.x * dir.z,
        up.x * dir.y - up.y * dir.x
    );

    for (s32 i = 0; i < 12; i++) {
        u32 idx = (s32)((f32)i * 85.333336f) & 0x3FF;
        f32 c = D_0072D658[idx] * 0.1f;
        f32 s = D_0072E658[idx] * 0.1f;
        CVectorPad vel(
            s * up.x + c * right.x,
            s * up.y + c * right.y,
            s * up.z + c * right.z
        );
        u32 col = 0;
        f32 size = (2.0f - 1.5f) * FUN_004080b8() + 1.5f;
        FUN_001e9078(size, 0x4F, pos, &vel, 0, &col, 0, 0, 0, 1000);
    }
    FUN_00154c38(0x27, pos, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_00291ed0);
#endif

INCLUDE_ASM("asm/nonmatchings/empire", func_002921D0);

#ifdef NON_MATCHING
extern "C" void FUN_002921d8(void) {
    u8* cam = (u8*)&D_006F44D0;
    s32 ped = *(s32*)(cam + 0x7F8);
    CVector4* camPos = (CVector4*)FUN_00377460(cam);
    CVector4 pedPos = *(CVector4*)(ped + 0x30);
    CVector4 delta(pedPos.x - camPos->x, pedPos.y - camPos->y, pedPos.z - camPos->z);
    FUN_0044a648(delta.y, delta.x);
    f32 camAngle = FUN_0044a648(*(f32*)(cam + 0x14), *(f32*)(cam + 0x10));
    if (camAngle < 0.0f) {
        camAngle += 6.2831855f;
    }

    u32 plr = D_004E4910[(u32)D_004CD128 * 100];
    s32 idx = 0;
    bool found = false;
    u16 numVisible = *(u16*)(plr + 0x77A);
    if (numVisible != 0) {
        s32* list = (s32*)(plr + 0x6F8);
        while (idx < (s32)numVisible && !found) {
            s32 ent = list[idx];
            if (ent == 0 || *(s32*)(ent + 0x8C4) == 0x3A) {
                idx++;
            } else {
                found = true;
            }
        }
    }

    if (found) {
        s32 ent = *(s32*)(plr + idx * 4 + 0x6F8);
        f32* cPos = (f32*)FUN_00377460(cam);
        f32 dx = *(f32*)(ent + 0x30) - cPos[0];
        f32 dy = *(f32*)(ent + 0x34) - cPos[1];
        f32 entAngle = FUN_0044a648(dy, dx);
        if (entAngle < 0.0f) {
            entAngle += 6.2831855f;
        }
        f32 diff = FUN_00369178(camAngle - entAngle);
        if (diff < 0.0f) {
            diff = -diff;
        }
        if (diff < 1.5707964f) {
            f32 dist = sqrtf_inline(dx * dx + dy * dy);
            if (dist < 1.25f) {
                f32 lod = 0.9f - (1.25f - dist);
                if (lod < 0.05f) {
                    lod = 0.05f;
                }
                FUN_0018f3b0(lod, D_0051E490);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_002921d8);
#endif

extern "C" s32 FUN_00292440(s32 cam, f32* outZ) {
    CEntity* target = *(CEntity**)(cam + 0x70);
    if (target == 0) {
        return 0;
    }
    s16 mi = target->m_nModelIndex;
    s32 modelInfo = (mi < D_004CD10C) ? *(s32*)(mi * 4 + D_00486518) : 0;
    s32 colModel = *(s32*)(modelInfo + 0x44);
    if (colModel != 0) {
        *outZ = *(f32*)(colModel + 0x1C);
        return 1;
    }
    return 0;
}

#ifdef NON_MATCHING
void CCam::GetVectorsReadyForRW(void) {
    Up = CVectorPad(0.0f, 0.0f, 1.0f);
    CVehicle* target = (CVehicle*)CamTargetEntity;
    if (target != NULL && (target->m_vehType == 1 || target->m_vehType == 2)) {
        f32 f0 = sqrtf_inline(target->m_vecFrictionMoveSpeed.x * target->m_vecFrictionMoveSpeed.x +
                              target->m_vecFrictionMoveSpeed.y * target->m_vecFrictionMoveSpeed.y) * 0.65449846f;
        f32 maxAngle = 0.09817477f;
        if (f0 >= 0.09817477f) {
            maxAngle = f0 < 0.19634955f ? f0 : 0.19634955f;
        }
        CVectorPad targetUp = target->m_matrix.at;
        if (targetUp.z < 0.0f) {
            targetUp.z = -targetUp.z;
        }
        f32 angle = FUN_0044a448(Up.x * targetUp.x + Up.y * targetUp.y + Up.z * targetUp.z);
        if ((angle < 0.0f ? -angle : angle) >= maxAngle) {
            CVectorPad axis(
                Up.y * targetUp.z - Up.z * targetUp.y,
                -Up.x * targetUp.z + Up.z * targetUp.x,
                Up.x * targetUp.y - Up.y * targetUp.x
            );
            u8 quat[16];
            FUN_00404ce8(quat, &axis, maxAngle - angle);
            FUN_00404be0(quat, &targetUp);
        }
        Up = targetUp;
    } else if (D_00481CD8 != 0) {
        CVectorPad right(
            Front.y * Up.z - Front.z * Up.y,
            -Front.x * Up.z + Front.z * Up.x,
            Front.x * Up.y - Front.y * Up.x
        );
        f32 rLenSq = right.x * right.x + right.y * right.y + right.z * right.z;
        if (rLenSq <= 0.0f) {
            right.x = 1.0f;
        } else {
            f32 inv = 1.0f / sqrtf_inline(rLenSq);
            right.x *= inv;
            right.y *= inv;
            right.z *= inv;
        }
        right.x *= D_00481CE4;
        right.y *= D_00481CE4;
        right.z *= D_00481CE4;
        f32 d = 10.0f - (f32)D_00481CD8;
        f32 invScale = 1.0f / (d < 0.0f ? -d : d);
        Up.x += invScale * right.x * 0.5f;
        Up.y += invScale * right.y * 0.5f;
        Up.z += invScale * right.z * 0.5f;
        f32 uLenSq = Up.x * Up.x + Up.y * Up.y + Up.z * Up.z;
        if (uLenSq <= 0.0f) {
            Up.x = 1.0f;
        } else {
            f32 inv = 1.0f / sqrtf_inline(uLenSq);
            Up.x *= inv;
            Up.y *= inv;
            Up.z *= inv;
        }
    }

    f32 fLenSq = Front.x * Front.x + Front.y * Front.y + Front.z * Front.z;
    if (fLenSq <= 0.0f) {
        Front.x = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_inline(fLenSq);
        Front.x *= inv;
        Front.y *= inv;
        Front.z *= inv;
    }

    if (Front.x == 0.0f && Front.y == 0.0f) {
        Front.y = 0.0001f;
        Front.x = 0.0001f;
    }

    CVectorPad right(
        Front.y * Up.z - Front.z * Up.y,
        -Front.x * Up.z + Front.z * Up.x,
        Front.x * Up.y - Front.y * Up.x
    );
    f32 rLenSq = right.x * right.x + right.y * right.y + right.z * right.z;
    if (rLenSq <= 0.0f) {
        right.x = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_inline(rLenSq);
        right.x *= inv;
        right.y *= inv;
        right.z *= inv;
    }

    Up = CVectorPad(
        right.y * Front.z - right.z * Front.y,
        -right.x * Front.z + right.z * Front.x,
        right.x * Front.y - right.y * Front.x
    );
}

extern "C" void FUN_002924a0(void* cam) {
    ((CCam*)cam)->GetVectorsReadyForRW();
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/empire", FUN_002924a0);
#endif

#ifdef NON_MATCHING
extern "C" s32 FUN_00292b00(s32 cam) {
    CEntity* target = *(CEntity**)(cam + 0x70);
    if (target == 0 || !target->IsPed()) {
        return 0;
    }
    return *(s32*)(*(s8*)((u8*)target + 0x789) * 0x1C + (u8*)target + 0x58C);
}

extern "C" void FUN_00292b48(u8* cam) {
    *(CVector4*)(cam + 0x90) = CVector4(0.0f, 0.0f, 0.0f);
    *(u16*)cam = 4;
    *(CVector4*)(cam + 0x10) = CVector4(0.0f, 0.0f, -1.0f);
    *(CVector4*)(cam + 0x60) = CVector4(0.0f, 0.0f, 1.0f);
    *(s32*)(cam + 0xB8) = 9;
    *(s32*)(cam + 0x40) = 1;
    *(s32*)(cam + 0xB0) = 0;
    *(s32*)(cam + 0xBC) = 0;
    *(s32*)(cam + 0xA4) = 1;
    *(f32*)(cam + 0x10C) = 0.0f;
    *(f32*)(cam + 0x140) = 0.0f;
    *(f32*)(cam + 0x130) = 0.0f;
    *(f32*)(cam + 0x7C) = 0.0f;
    *(f32*)(cam + 0x118) = 0.0f;
    *(f32*)(cam + 0x11C) = 0.0f;
    *(f32*)(cam + 0x144) = 0.0f;
    *(f32*)(cam + 0x148) = 0.0f;
    *(f32*)(cam + 0xCC) = 0.0f;
    *(f32*)(cam + 0xD0) = 0.0f;
    *(f32*)(cam + 0xF0) = 0.0f;
    *(f32*)(cam + 0xF4) = 0.0f;
    *(f32*)(cam + 0xF8) = 0.0f;
    *(f32*)(cam + 0xFC) = 0.0f;
    *(f32*)(cam + 0x108) = 0.0f;
    *(f32*)(cam + 0x110) = 0.0f;
    *(f32*)(cam + 0xE0) = 0.0f;
    *(f32*)(cam + 0xE4) = 0.0f;
    *(f32*)(cam + 0x100) = 0.0f;
    *(f32*)(cam + 0x80) = 0.0f;
    *(f32*)(cam + 0xC8) = 0.03490659f;
    *(f32*)(cam + 4) = 30.0f;
    *(s32*)(cam + 0xAC) = 1;
    *(f32*)(cam + 0xD4) = 0.5f;
    *(s32*)(cam + 0x74) = 3;
    *(f32*)(cam + 0x138) = 1.0f;
    *(s32*)(cam + 0x70) = 0;
    *(s32*)(cam + 0xA8) = 0;
    *(s32*)(cam + 0x84) = 0;
    *(s32*)(cam + 0x88) = 0;
    *(s32*)(cam + 0x8C) = 0;

    CVector4* vecs = (CVector4*)(cam + 0x220);
    s32* ints = (s32*)(cam + 0x260);
    for (s32 i = 3; i >= 0; i--) {
        vecs[i] = CVector4(0.0f, 0.0f, 0.0f);
        ints[i] = 0;
    }
}

extern "C" s32 FUN_00292cf0(s32 cam, s32 ret) {
    CEntity* target = *(CEntity**)(cam + 0x70);
    if (target == 0) {
        return 0;
    }
    if (target->IsPed()) {
        s32 state = *(s32*)((u8*)target + 0x8C4);
        if ((*(u64*)((u8*)target + 0xE8) & 0x10000000000ULL) != 0) {
            bool b = false;
            if (state == 0x3A || state == 0x39) {
                b = true;
            }
            if (b) {
                return 1;
            }
        }
        return state == 0x44;
    } else if (target->IsVehicle()) {
        return ((*(s64*)((u8*)target + 0x268) << 22) >> 32) & 1;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_00292b00);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00292b48);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00292cf0);
#endif

INCLUDE_ASM("asm/nonmatchings/empire", func_00292D98);

#ifdef NON_MATCHING
void CCam::LookBehind(void) {
    if (FUN_0024a2d0() != NULL && ((CVehicle*)FUN_0024a2d0())->m_vehType == 3) {
        return;
    }

    CVectorPad TargetCoors = CamTargetEntity->m_matrix.pos;
    Front = CVectorPad(
        CamTargetEntity->m_matrix.pos.x - Source.x,
        CamTargetEntity->m_matrix.pos.y - Source.y,
        CamTargetEntity->m_matrix.pos.z - Source.z
    );

    if ((Mode == MODE_CAM_ON_A_STRING || Mode == MODE_BEHINDBOAT || Mode == MODE_BEHINDCAR) && CamTargetEntity->IsVehicle()) {
        LookingBehind = 1;
        f32 Dist = 15.5f;
        if (Mode == MODE_CAM_ON_A_STRING) {
            Dist = CA_MAX_DISTANCE;
        }
        CVectorPad TargetFwd = CamTargetEntity->m_matrix.up;
        f32 lenSq = TargetFwd.x * TargetFwd.x + TargetFwd.y * TargetFwd.y + TargetFwd.z * TargetFwd.z;
        if (lenSq <= 0.0f) {
            TargetFwd.x = 1.0f;
        } else {
            f32 inv = 1.0f / sqrtf_inline(lenSq);
            TargetFwd.x *= inv;
            TargetFwd.y *= inv;
            TargetFwd.z *= inv;
        }
        f32 TargetOrientation = FUN_0044a648(TargetFwd.y, TargetFwd.x);
        if (TargetOrientation < 0.0f) {
            TargetOrientation += 6.2831855f;
        }
        Source.x = TargetCoors.x + Dist * FUN_0044a0e0(TargetOrientation);
        Source.y = TargetCoors.y + Dist * FUN_0044a2d0(TargetOrientation);
        CVectorPad OrigSource = Source;
        FUN_00371a98(FOV, &D_006F44D0, &OrigSource, &TargetCoors, &Source);
        Front = CVectorPad(
            CamTargetEntity->m_matrix.pos.x - Source.x,
            CamTargetEntity->m_matrix.pos.y - Source.y,
            CamTargetEntity->m_matrix.pos.z - Source.z
        );
        GetVectorsReadyForRW();
    }

    if (Mode == MODE_1STPERSON && CamTargetEntity->IsVehicle()) {
        LookingBehind = 1;
        FUN_0018f3b0(0.03125f, D_0051E490);
        Front = CamTargetEntity->m_matrix.up;
        f32 lenSq = Front.x * Front.x + Front.y * Front.y + Front.z * Front.z;
        if (lenSq <= 0.0f) {
            Front.x = 1.0f;
        } else {
            f32 inv = 1.0f / sqrtf_inline(lenSq);
            Front.x *= inv;
            Front.y *= inv;
            Front.z *= inv;
        }
        CVehicle* veh = (CVehicle*)CamTargetEntity;
        if (veh->m_vehType == 1 || veh->m_vehType == 2) {
            Source.z -= 0.6f;
            Source.x += Front.x * -0.275f;
            Source.y += Front.y * -0.275f;
            Source.z += Front.z * -0.275f;
            Front = CVectorPad(-Front.x, -Front.y, -Front.z);
        } else {
            if (FUN_003e6938(veh) == 2) {
                f32 FrontDist = 1.1f;
                if (veh->m_pDriver != NULL) {
                    CVectorPad ExtraFwd(0.0f, 0.0f, 0.0f);
                    FUN_002edcd8((u8*)veh->m_pDriver + 0x330, &ExtraFwd, 2);
                    CVectorPad vel(
                        D_004CD110 * veh->m_vecFrictionMoveSpeed.x,
                        D_004CD110 * veh->m_vecFrictionMoveSpeed.y,
                        D_004CD110 * veh->m_vecFrictionMoveSpeed.z
                    );
                    f32 dot = (ExtraFwd.x + (vel.x - veh->m_matrix.pos.x)) * veh->m_matrix.up.x +
                              (ExtraFwd.y + (vel.y - veh->m_matrix.pos.y)) * veh->m_matrix.up.y +
                              (ExtraFwd.z + (vel.z - veh->m_matrix.pos.z)) * veh->m_matrix.up.z;
                    FrontDist = (dot > 0.0f ? dot : 0.0f) + 0.2f + 1.1f;
                }
                Source.x += FrontDist * Front.x;
                Source.y += FrontDist * Front.y;
                Source.z += FrontDist * Front.z;
                Front = CVectorPad(-Front.x, -Front.y, -Front.z);
                Up = veh->m_matrix.at;
            } else if (FUN_003e6938(veh) == 3) {
                Front = CVectorPad(-veh->m_matrix.at.x, -veh->m_matrix.at.y, -veh->m_matrix.at.z);
                Up = veh->m_matrix.up;
                Source.x += Front.x * 0.25f;
                Source.y += Front.y * 0.25f;
                Source.z += Front.z * 0.25f;
            } else {
                Source.x += Front.x * 0.25f;
                Source.y += Front.y * 0.25f;
                Source.z += Front.z * 0.25f;
                Front = CVectorPad(-Front.x, -Front.y, -Front.z);
            }
        }
    }

    if (CamTargetEntity->IsPed()) {
        CVectorPad diff = CVectorPad(Source.x - TargetCoors.x, Source.y - TargetCoors.y, Source.z - TargetCoors.z);
        f32 Angle = FUN_0044a648(diff.y, diff.x);
        if (Angle < 0.0f) {
            Angle += 6.2831855f;
        }
        Angle += 3.1415927f;
        Source.x = TargetCoors.x + FUN_0044a0e0(Angle) * 4.5f;
        Source.y = TargetCoors.y + FUN_0044a2d0(Angle) * 4.5f;
        Source.z = TargetCoors.z + 1.15f;
        CVectorPad OrigSource = Source;
        FUN_00371a98(FOV, &D_006F44D0, &OrigSource, &TargetCoors, &Source);
        Front = CVectorPad(TargetCoors.x - Source.x, TargetCoors.y - Source.y, TargetCoors.z - Source.z);
        GetVectorsReadyForRW();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_00292da0);
#endif

INCLUDE_ASM("asm/nonmatchings/empire", FUN_002936b8);

#ifdef NON_MATCHING
extern "C" void FUN_00294140(u8* cam, CVector4* pos, CVector4* target, CVector4* up, f32* beta, f32* alpha, f32* fov) {
    if (D_00514970 == 0) {
        D_00514960 = *pos;
        D_00514970 = 1;
    }
    if (D_00514990 == 0) {
        D_00514980 = *target;
        D_00514990 = 1;
    }
    if (D_005149B0 == 0) {
        D_005149A0 = *up;
        D_005149B0 = 1;
    }
    if (D_005149B8 == 0) {
        D_005149B4 = *alpha;
        D_005149B8 = 1;
    }
    if (D_005149C0 == 0) {
        D_005149BC = *beta;
        D_005149C0 = 1;
    }
    if (D_005149C8 == 0) {
        D_005149C4 = *fov;
        D_005149C8 = 1;
    }

    if (D_006F4D54 != 0) {
        D_00514960 = *pos;
        D_00514980 = *target;
        D_005149A0 = *up;
    }

    *(CVector4*)(cam + 0x170) = CVector4(pos->x - D_00514960.x, pos->y - D_00514960.y, pos->z - D_00514960.z);
    *(CVector4*)(cam + 0x180) = CVector4(target->x - D_00514980.x, target->y - D_00514980.y, target->z - D_00514980.z);
    *(CVector4*)(cam + 0x190) = CVector4(up->x - D_005149A0.x, up->y - D_005149A0.y, up->z - D_005149A0.z);
    *(f32*)(cam + 0x104) = *fov - D_005149C4;
    *(f32*)(cam + 0xDC) = *alpha - D_005149B4;
    FUN_00371a68((f32*)(cam + 0xDC));
    *(f32*)(cam + 0xD8) = *beta - D_005149BC;
    FUN_00371a68((f32*)(cam + 0xD8));

    D_00514960 = *pos;
    D_00514980 = *target;
    D_005149A0 = *up;
    D_005149B4 = *alpha;
    D_005149BC = *beta;
    D_005149C4 = *fov;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_00294140);
#endif

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00294540);

INCLUDE_ASM("asm/nonmatchings/empire", func_00294FA4);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00295290);

#ifdef NON_MATCHING
extern "C" CVectorPad* FUN_002962d8(CVectorPad* out, u8* cam, f32* ped) {
    s32 idx = 0;
    if (FUN_002cea70(ped + *(s8*)((u8*)ped + 0x789) * 7 + 0x15D) != 0) {
        idx = 2;
    }
    s32 plr = FUN_0024a430();
    if ((s32)ped == plr) {
        s32 p = FUN_0024a430();
        bool b = false;
        if ((*(u64*)(p + 0xCC8) & 0x8000000000000ULL) != 0 && *(s32*)(p + 0x480) != 0) {
            b = FUN_00219d50() != 0;
        }
        if (b) {
            idx = 1;
        }
    }

    CVectorPad start(ped[0xC], ped[0xD], ped[0xE] + 0.6f + *(f32*)(idx * 0x1C + 0x487AE8));
    f32 fov = *(f32*)(cam + 0x134);
    if (fov < 70.0f) {
        f32 t = (70.0f - fov) * 0.05f;
        if (t >= 1.0f) {
            t = 1.0f;
        }
        start.z += t * 0.1f;
    }

    f32 dist = 0.55f;
    if (fov < 70.0f) {
        f32 t = (70.0f - fov) * 0.028571429f;
        if (t >= 1.0f) {
            t = 1.0f;
        }
        dist += t * 0.1f;
    }

    CVectorPad end(start.x + ped[0] * dist, start.y + ped[1] * dist, start.z + ped[2] * dist);
    u8 colPoint[0x40];
    s32 hitEnt = 0;
    if (FUN_001908c0(&start, &end, colPoint, &hitEnt, 1, 0, 0, 0) != 0) {
        f32* cp = (f32*)colPoint;
        end.x = cp[0] + cp[8] * 0.1f;
        end.y = cp[1] + cp[9] * 0.1f;
        end.z = cp[2] + cp[10] * 0.1f;
    }
    *out = end;
    return out;
}

extern "C" void FUN_00296618(f32 a0, u8* cam, CVector4* targetPos) {
    *(f32*)(cam + 0x134) = 70.0f;
    CEntity* target = *(CEntity**)(cam + 0x70);
    if (target->IsVehicle()) {
        CVector4 pos = *targetPos;
        pos.z -= 0.2f;
        *(f32*)(cam + 0x148) = 9.95f;
        *(f32*)(cam + 0x144) = 8.5f;

        f32 dx = *(f32*)(cam + 0x20) - pos.x;
        f32 dy = *(f32*)(cam + 0x24) - pos.y;
        f32 dist = sqrtf_inline(dx * dx + dy * dy);
        if (dist < 0.002f) {
            dist = 0.002f;
        }

        f32 ang = FUN_0044a648(pos.y - *(f32*)(cam + 0x24), pos.x - *(f32*)(cam + 0x20));
        if (ang < 0.0f) {
            ang += 6.2831855f;
        }
        *(f32*)(cam + 0x7C) = ang;

        f32 maxD = *(f32*)(cam + 0x148);
        if (dist > maxD || dist < (maxD = *(f32*)(cam + 0x144))) {
            *(f32*)(cam + 0x24) = pos.y + dy * (maxD / dist);
            *(f32*)(cam + 0x20) = pos.x + dx * (maxD / dist);
        }

        pos.z += 0.8f;
        *(f32*)(cam + 0x78) = 0.43633232f;
        *(f32*)(cam + 0x28) = pos.z + *(f32*)(cam + 0x148) * FUN_0044a2d0(0.43633232f);
        FUN_002a2868(a0, cam, &pos);
        *(CVector4*)(cam + 0x1A0) = pos;

        CVector4 src = *(CVector4*)(cam + 0x20);
        FUN_00371a98(*(f32*)(cam + 0x134), &D_006F44D0, &src, cam + 0x1A0, cam + 0x20);
        *(CVector4*)(cam + 0x10) = CVector4(pos.x - *(f32*)(cam + 0x20), pos.y - *(f32*)(cam + 0x24), pos.z - *(f32*)(cam + 0x28));
        *(s32*)(cam + 0xAC) = 0;
        FUN_002924a0(cam);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_002962d8);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00296618);
#endif

#ifdef NON_MATCHING
void CCam::Process_Fight_Cam(const CVectorPad* CameraTarget, f32 TargetOrientation) {
    if (!CamTargetEntity->IsPed()) {
        return;
    }

    FOV = 70.0f;
    Front = CVectorPad(Source.x - CameraTarget->x, Source.y - CameraTarget->y, Source.z - CameraTarget->z);
    if (ResetStatics) {
        f32 angle = FUN_0044a648(Front.y, Front.x);
        if (angle < 0.0f) {
            Beta = angle + 6.2831855f;
        } else {
            Beta = angle;
        }
    }

    TargetOrientation = FUN_00369178(TargetOrientation);
    Beta = FUN_00369178(Beta);

    f32 BetaLeft = TargetOrientation - 2.1816616f;
    f32 BetaRight = TargetOrientation + 2.1816616f;
    f32 DeltaBetaLeft = FUN_00369178(Beta - BetaLeft);
    f32 DeltaBetaRight = FUN_00369178(Beta - BetaRight);

    if (ResetStatics) {
        if ((DeltaBetaLeft < 0.0f ? -DeltaBetaLeft : DeltaBetaLeft) < (DeltaBetaRight < 0.0f ? -DeltaBetaRight : DeltaBetaRight)) {
            m_fTargetBeta = BetaLeft;
        } else {
            m_fTargetBeta = BetaRight;
        }
        m_fBufferedTargetOrientation = TargetOrientation;
        m_bCollisionChecksOn = 1;
        m_fBufferedTargetOrientationSpeed = 0.0f;
        BetaSpeed = 0.0f;
    } else if (FUN_00286180(FUN_002852a8(0)) != 0) {
        if ((DeltaBetaLeft < 0.0f ? -DeltaBetaLeft : DeltaBetaLeft) < (DeltaBetaRight < 0.0f ? -DeltaBetaRight : DeltaBetaRight)) {
            m_fTargetBeta = BetaLeft;
        } else {
            m_fTargetBeta = BetaRight;
        }
    }

    FUN_00371938(m_fTargetBeta, 0.015f, 0.007f, &Beta, &BetaSpeed, 1);

    f32 cosBeta = FUN_0044a0e0(Beta);
    f32 sinBeta = FUN_0044a2d0(Beta);
    Source = CVectorPad(CameraTarget->x + cosBeta * 3.0f, CameraTarget->y + sinBeta * 3.0f, CameraTarget->z);
    Source.z += 1.0f;

    FUN_00371938(TargetOrientation, 0.07f, 0.004f, &m_fBufferedTargetOrientation, &m_fBufferedTargetOrientationSpeed, 1);

    f32 cosOri = FUN_0044a0e0(m_fBufferedTargetOrientation);
    f32 sinOri = FUN_0044a2d0(m_fBufferedTargetOrientation);
    CVectorPad TargetCoors(CameraTarget->x + cosOri * 0.1f, CameraTarget->y + sinOri * 0.1f, CameraTarget->z);

    f32 maxOffset = m_fDimensionOfHighestNearCar > m_fPedBetweenCameraHeightOffset
                        ? m_fDimensionOfHighestNearCar
                        : m_fPedBetweenCameraHeightOffset;
    f32 TargetCamHeight = (CameraTarget->z + maxOffset - Source.z) + 1.0f;
    if (TargetCamHeight > m_fCamBufferedHeight) {
        FUN_00371938(TargetCamHeight, 0.15f, 0.04f, &m_fCamBufferedHeight, &m_fCamBufferedHeightSpeed, 0);
    } else {
        FUN_00371938(0.0f, 0.08f, 0.0175f, &m_fCamBufferedHeight, &m_fCamBufferedHeightSpeed, 0);
    }
    Source.z += m_fCamBufferedHeight;

    m_cvecTargetCoorsForFudgeInter = TargetCoors;
    CVectorPad OrigSource = Source;
    FUN_00371a98(FOV, &D_006F44D0, &OrigSource, &TargetCoors, &Source);

    Front = CVectorPad(TargetCoors.x - Source.x, TargetCoors.y - Source.y, TargetCoors.z - Source.z);
    f32 lenSq = Front.x * Front.x + Front.y * Front.y + Front.z * Front.z;
    if (lenSq <= 0.0f) {
        Front.x = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_inline(lenSq);
        Front.x *= inv;
        Front.y *= inv;
        Front.z *= inv;
    }

    FUN_002924a0(this);
    ResetStatics = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_002968e0);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00296dc8(u8* cam, CVector4* targetPos) {
    if (*(s32*)(cam + 0x74) != 3) {
        *(s32*)(cam + 0x74) = 3;
    }
    *(CVector4*)(cam + 0x20) = *(CVector4*)(cam + 0x1C0);
    *(CVector4*)(cam + 0x10) = CVector4(targetPos->x - *(f32*)(cam + 0x20), targetPos->y - *(f32*)(cam + 0x24), targetPos->z - *(f32*)(cam + 0x28));

    f32 lenSq = *(f32*)(cam + 0x10) * *(f32*)(cam + 0x10) + *(f32*)(cam + 0x14) * *(f32*)(cam + 0x14) + *(f32*)(cam + 0x18) * *(f32*)(cam + 0x18);
    if (lenSq <= 0.0f) {
        *(f32*)(cam + 0x10) = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_inline(lenSq);
        *(f32*)(cam + 0x10) *= inv;
        *(f32*)(cam + 0x14) *= inv;
        *(f32*)(cam + 0x18) *= inv;
    }

    *(CVector4*)(cam + 0x1A0) = *targetPos;
    FUN_002924a0(cam);

    *(CVector4*)(cam + 0x60) = CVector4(0.0f, 0.0f, 1.0f);
    *(f32*)(cam + 0x60) += *(f32*)(cam + 0x1D0);
    *(f32*)(cam + 0x64) += *(f32*)(cam + 0x1D4);
    *(f32*)(cam + 0x68) += *(f32*)(cam + 0x1D8);

    f32 upLenSq = *(f32*)(cam + 0x60) * *(f32*)(cam + 0x60) + *(f32*)(cam + 0x64) * *(f32*)(cam + 0x64) + *(f32*)(cam + 0x68) * *(f32*)(cam + 0x68);
    if (upLenSq <= 0.0f) {
        *(f32*)(cam + 0x60) = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_inline(upLenSq);
        *(f32*)(cam + 0x60) *= inv;
        *(f32*)(cam + 0x64) *= inv;
        *(f32*)(cam + 0x68) *= inv;
    }

    f32 rx = *(f32*)(cam + 0x14) * *(f32*)(cam + 0x68) - *(f32*)(cam + 0x18) * *(f32*)(cam + 0x64);
    f32 ry = -*(f32*)(cam + 0x10) * *(f32*)(cam + 0x68) + *(f32*)(cam + 0x18) * *(f32*)(cam + 0x60);
    f32 rz = *(f32*)(cam + 0x10) * *(f32*)(cam + 0x64) - *(f32*)(cam + 0x14) * *(f32*)(cam + 0x60);
    f32 rLenSq = rx * rx + ry * ry + rz * rz;
    if (rLenSq <= 0.0f) {
        rx = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_inline(rLenSq);
        rx *= inv;
        ry *= inv;
        rz *= inv;
    }

    *(CVector4*)(cam + 0x60) = CVector4(
        ry * *(f32*)(cam + 0x18) - rz * *(f32*)(cam + 0x14),
        -rx * *(f32*)(cam + 0x18) + rz * *(f32*)(cam + 0x10),
        rx * *(f32*)(cam + 0x14) - ry * *(f32*)(cam + 0x10)
    );
    *(f32*)(cam + 0x134) = 70.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_00296dc8);
#endif

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00297100);

INCLUDE_ASM("asm/nonmatchings/empire", func_00297BC0);

#ifdef NON_MATCHING
extern "C" void FUN_00297bc8(u8* cam, f32* outMax, f32* outMin) {
    CEntity* target = *(CEntity**)(cam + 0x70);
    if (target->IsPed() && FUN_0020c310((void*)target) != 0 &&
        (*(f32*)((u8*)target + 0xCB4) != 0.0f || *(f32*)((u8*)target + 0xCB0) != 0.0f)) {
        *outMax = *(f32*)((u8*)target + 0xCB0);
        *outMin = *(f32*)((u8*)target + 0xCB4);
    } else {
        *outMax = 1.0471976f;
        *outMin = 1.5620698f;
        if (*(s16*)cam == 0x2D) {
            *outMin = 0.53232545f;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_00297bc8);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/empire", FUN_00297cb8);
