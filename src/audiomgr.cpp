#include "common.h"

extern "C" {
    extern u32 D_00488388;
    extern u32 D_0048838C;
    extern u32 D_00488380;
    extern u32 D_00488384;
    extern s32 D_00488398;
    extern s32 D_0048839C;
    extern s32 D_004883A0;
    extern s32 D_00488370;
    extern u32 D_004883A8;
    extern f32 D_004883B8;
    extern u32 D_00486518;
    extern u32 D_0048A038;
    extern s32 D_004CD104;
    extern s32 D_004CD10C;
    extern s32 D_004CD124;
    extern u8 D_004CD138;
    extern s16 D_004CD444;
    extern u8 D_00488390[];
    extern u8 D_00520DD8[];
    extern f32* D_00520FA8;
    extern u32 D_006EDCBC[];
    extern f32 D_006FE980;
    extern f32 D_006FE984;
    extern f32 D_006FE988;

    void func_002F4F10(void);
    void FUN_002f4fa0(void);
    void FUN_00265880(void);
    void* FUN_002bd148(s32);
    u32 FUN_0017a080(void*);
    void FUN_0017a2e0(u32, void*, void*, s32, void*, s32, s32);
    void FUN_0017a488(u32, s32);
    u32 FUN_00102d38(void*, u32);
    void FUN_00102d70(u32);
    void FUN_00102d80(u32, void*);
    void FUN_00102de0(u32);
    extern u8 D_002AC800[];
    extern u8 D_002AD6E0[];
    void FUN_002f7b30(void);
    void FUN_003f9e48(void*);
    void FUN_003f9e50(void*);
    void FUN_002f5560(void*);
    void FUN_002f5cd8(u32);
    void FUN_002f5e30(s32);
    void FUN_002f5d40(s32);
    void FUN_002f5d68(s32);
    void FUN_002f9388(void);
    void FUN_002f95e0(s32, s32, void*, void*);
    void FUN_002f97e8(void);
    s64 FUN_003e6938(void*);
    void* FUN_003f3968(void*, s32);
    f32 FUN_003690b0(f32, f32, f32, f32);
    s64 FUN_002ceb08(void*);
    void FUN_00200238(void*, s32);
    void FUN_00200168(void*, s32);
    void* FUN_00219438(void*);
    void FUN_00219418(void*, void*);
    void FUN_003e1048(void*, void*, void*, s32);
    void* FUN_002852a8(s32);
    void* FUN_0020c310(void*);
    s64 FUN_003e9878(void*);
    void* FUN_0024a430(void);
    void* FUN_0024a2d0(void);
    void FUN_002379e0(void*, s32);
    void FUN_003bc8f8(void*);
    void FUN_00154468(void*, s32);
    void FUN_002022f0(void*, s32, s32, s32);
    void FUN_00327478(void*, void*);
    void FUN_003e11f8(void*, s32);
    void FUN_0018ece8(void*, void*, void*);
    void FUN_003bc778(void*);
    u32 FUN_00408058(void);
    s64 FUN_00443bc8(u32, s32);
    void FUN_00206568(void*, s8);
    void FUN_003bb670(void*, s32, void*);
    void FUN_00174a90(void*, s32);
    void FUN_00212e80(void*);
    void FUN_003ef018(void*, void*, void*, void*, void*);
    void* FUN_0020c320(void*);
    s64 FUN_002864a8(void*);
    s64 FUN_00287640(void*);
    s64 FUN_00287678(void*);
    s64 FUN_00287410(void*);
    s64 FUN_00287430(void*);
    s64 FUN_00287450(void*);
    s64 FUN_00287470(void*);
    void FUN_003e8ab8(void*, void*);
    void FUN_00219cb8(void*, s32);
    void FUN_001fedc8(void*, void*);
    s64 FUN_003efd00(void*);
    s64 FUN_003f4818(void*, s32);
    void FUN_003f47b0(void*, s32, s32);
    void FUN_00218750(void*);
    s64 FUN_002d07f0(void*);
    void FUN_00392e68(void*);
    void FUN_00218478(void*, void*);
    void FUN_00219340(void*, s32);
    void* FUN_00218990(void*);
    void FUN_002195d8(void*, void*);
    void FUN_00214a90(void*, s32, s32);
    void FUN_00303800(void*, void*, u16, void*);
    void FUN_003e12a0(f32, void*, s32);
    void FUN_00215150(void*);
    void FUN_003562c0(void*, void*);
    void FUN_002190c0(void*, s32);
    void FUN_001ef918(void*, s32);
    void FUN_0030ae08(void*, s32);
    void FUN_002fe7e0(void*, s32);
    f32 FUN_0044a0e0(f32);
    f32 FUN_0044a2d0(f32);
    void FUN_002fa458(f32, f32, void*, u32, u16);
    void FUN_00215868(f32, void*, u32, u32, s32);
    void FUN_00215928(void*, u32, u32, s32);
    void FUN_001fea30(void*, void*);
    s64 FUN_00261280(void*);
    void FUN_00392f10(void*);
    s64 FUN_001fd9e0(void*);
    void FUN_0020a3b8(f32, void*, void*, s32, s32);
    s64 FUN_003e9930(void*, void*);
    void FUN_001eff60(void*);
    s64 FUN_002159a8(void*, u32, s32);
    void FUN_00201ef0(void*);
    void FUN_00305408(void*, void*, void*);
    void FUN_00203e90(f32, void*, void*);
    void FUN_00306fd8(void*, void*, void*);
    s64 FUN_0020c400(s32);
    s64 FUN_00219d50(void*);
    void FUN_00194858(f32, void*, s32, void*, s32, void*, s32, s32, s32);
    s64 FUN_003ea040(void*);
    void trap(s32);

    void FUN_002faea0(s32 a, s32 b) {
    }

    void FUN_002faea8(void) {
        FUN_002faea0(1, 0xffff);
    }

    void FUN_002faec8(void) {
        FUN_002f4fa0();
        void FUN_002faef8(void);
        FUN_002faef8();
        FUN_00265880();
    }
}

#ifdef NON_MATCHING
extern "C" void FUN_002faef8(void) {
    u32 uVar1 = FUN_0017a080(FUN_002bd148(0x140));
    D_00488388 = uVar1;
    FUN_0017a2e0(uVar1, (void*)func_002F4F10, (void*)FUN_002f4fa0, 0, D_00488390, 0, 0);
    FUN_0017a488(D_00488388, 1);
    uVar1 = FUN_00102d38(FUN_002bd148(0x60), D_00488388);
    D_0048838C = uVar1;
    FUN_00102d70(uVar1);
    FUN_00102d80(D_0048838C, D_002AC800);
    FUN_00102d80(D_0048838C, (void*)func_002F4F10);
    FUN_00102d80(D_0048838C, D_002AD6E0);
    FUN_00102de0(D_0048838C);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002faef8);
#endif

extern "C" {

    void FUN_002fafc8(void) {
    }
}

#ifdef NON_MATCHING
extern "C" {
    u32 FUN_002fafd0(s16* param_1) {
        if ((f32)param_1[4] < -1726.0f || (f32)param_1[5] < -1822.0f) {
            return 1;
        }
        if ((f32)param_1[4] < 2366.0f && (f32)param_1[5] < 2270.0f) {
            return 0;
        }
        return 1;
    }

    f32 FUN_002fb080(s16* param_1, s32 param_2) {
        switch (param_2) {
            case 0:
                return (f32)param_1[5] - (-1822.0f);
            case 1:
                return 2270.0f - (f32)param_1[5];
            case 2:
                return (f32)param_1[4] - (-1726.0f);
            case 3:
                return 2366.0f - (f32)param_1[4];
        }
        return 0.0f;
    }

    f32 FUN_002fb138(f32 param_1, f32 param_2, f32 param_3) {
        return param_1 + (param_2 - param_1) * param_3;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fafd0);
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fb080);
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fb138);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_002fb148(f32 param_1, u16* param_2, u16* param_3, u16* param_4) {
    f32 scale = 3.0517578e-05f;
    f32 half = 0.5f;
    param_4[4] = (s16)(s32)FUN_002fb138((f32)(s16)param_2[4], (f32)(s16)param_3[4], param_1);
    param_4[5] = (s16)(s32)FUN_002fb138((f32)(s16)param_2[5], (f32)(s16)param_3[5], param_1);
    *(s32*)(param_4 + 6) = (s32)FUN_002fb138((f32)*(s32*)(param_2 + 6), (f32)*(s32*)(param_3 + 6), param_1);
    *param_4 = (s16)(s32)(FUN_002fb138((f32)param_2[0] * scale, (f32)param_3[0] * scale, param_1) * 32768.0f + half);
    param_4[1] = (s16)(s32)(FUN_002fb138((f32)param_2[1] * scale, (f32)param_3[1] * scale, param_1) * 32768.0f + half);
    f32 r = FUN_002fb138((f32)((u8*)param_2)[4], (f32)((u8*)param_3)[4], param_1);
    f32 g = FUN_002fb138((f32)((u8*)param_2)[5], (f32)((u8*)param_3)[5], param_1);
    f32 b = FUN_002fb138((f32)((u8*)param_2)[6], (f32)((u8*)param_3)[6], param_1);
    f32 a = FUN_002fb138((f32)((u8*)param_2)[7], (f32)((u8*)param_3)[7], param_1);
    ((u8*)param_4)[4] = (u8)(s32)r;
    ((u8*)param_4)[5] = (u8)(s32)g;
    ((u8*)param_4)[6] = (u8)(s32)b;
    ((u8*)param_4)[7] = (u8)(s32)a;
}
#else
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fb148);
#endif

#ifdef NON_MATCHING
extern "C" u32 FUN_002fb3c0(u32 param_1, u16* param_2, u32* param_3) {
    u64 buf[64];
    u64* dst = buf;
    u32 i = 0;
    bool clipped = false;
    u16* idx = param_2;
    if (*param_3 != 0) {
        do {
            u32 v = i & 0xffff;
            if (param_2 != NULL) {
                v = *idx;
            }
            u64* src = (u64*)(param_1 + v * 0x10);
            dst[0] = src[0];
            dst[1] = src[1];
            i++;
            if (FUN_002fafd0((s16*)dst) != 0) {
                clipped = true;
            }
            dst += 2;
            idx++;
        } while (i != *param_3);
    }
    if (!clipped) {
        return 0;
    }
    s32 plane = 0;
    u32 outIdx = 1;
    u32 inIdx = 0;
    do {
        u32 curOut = outIdx;
        u64* outBase = buf + outIdx * 0x20;
        u64* outPtr = outBase;
        u32 count = *param_3;
        if (count != 0) {
            u64* inPtr = buf + inIdx * 0x20;
            for (u32 j = 0; j != *param_3; j++, inPtr += 2) {
                u64* nextPtr = (j == *param_3 - 1) ? (buf + inIdx * 0x20) : (inPtr + 2);
                f32 d1 = FUN_002fb080((s16*)inPtr, plane);
                f32 d2 = FUN_002fb080((s16*)nextPtr, plane);
                if (d1 < 0.0f) {
                    if (0.0f <= d2) {
                        FUN_002fb148(d1 / (d1 - d2), (u16*)inPtr, (u16*)nextPtr, (u16*)outPtr);
                        outPtr += 2;
                    }
                } else if (0.0f <= d2) {
                    outPtr[0] = inPtr[0];
                    outPtr[1] = inPtr[1];
                    outPtr += 2;
                } else {
                    outPtr[0] = inPtr[0];
                    outPtr[1] = inPtr[1];
                    FUN_002fb148(d1 / (d1 - d2), (u16*)inPtr, (u16*)nextPtr, (u16*)(outPtr + 2));
                    outPtr += 4;
                }
            }
        }
        u32 newCount = (u32)((u8*)outPtr - (u8*)outBase) >> 4;
        *param_3 = newCount;
        if (newCount < 3) {
            return 1;
        }
        plane++;
        outIdx = curOut ^ 1;
        inIdx = curOut;
    } while (plane != 4);
    u64* finalOut = (u64*)D_00520DD8;
    u64* finalIn = buf + outIdx * 0x20;
    for (u32 j = 0; j != *param_3; j++) {
        finalOut[0] = finalIn[0];
        finalOut[1] = finalIn[1];
        finalOut += 2;
        finalIn += 2;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fb3c0);
#endif

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fb690);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fb9d0);

INCLUDE_ASM("asm/nonmatchings/audiomgr", func_002FBD48);

#ifdef NON_MATCHING
extern "C" void FUN_002fbd50(u64 a, u64 b, u32 c, u16* d, s32 e, u64 f, u64 g) {
    void FUN_002fb9d0(u64, u64, u32, u16*, s32, u64, u64);
    FUN_002fb9d0(a, b, c, d, e, f, g);
}
#else
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fbd50);
#endif

extern "C" {

    void FUN_002fbd70(void* a, u64 b) {
    }
}

#ifdef NON_MATCHING
extern "C" {
    u32 FUN_002fbd78(u32 param_1, u64 param_2, s32 param_3, s32 param_4) {
        u64 tmp[4];
        u64* p1 = (u64*)(param_1 + param_3 * 0x10);
        u64* p2 = (u64*)(param_1 + param_4 * 0x10);
        tmp[0] = p1[0];
        tmp[1] = p1[1];
        tmp[2] = p2[0];
        tmp[3] = p2[1];
        FUN_002fbd70(tmp, 2);
        FUN_002fbd50(2, 0, 2, NULL, (s32)tmp, 0, 0);
        return 1;
    }

    u32 FUN_002fbe08(u64 param_1, u64 param_2, u64 param_3) {
        FUN_002fbd70((void*)(u32)param_2, param_3);
        FUN_002fbd50(param_1, 0, (u32)param_3, NULL, (s32)param_2, 0, 0);
        return 1;
    }

    u32 FUN_002fbe68(u64 param_1, u64 param_2, u64 param_3, u64 param_4, u64 param_5) {
        FUN_002fbd70((void*)(u32)param_2, param_3);
        FUN_002fbd50(param_1, 2, (u32)param_5, (u16*)(u32)param_4, (s32)param_2, 0, 0);
        return 1;
    }

    void FUN_002fbed8(u32* param_1, u32* param_2) {
        if (param_2 == NULL) {
            param_1[1] = 0;
            param_1[15] = 0x3f800000;
            param_1[0] = 0x3f800000;
            param_1[2] = 0;
            param_1[3] = 0;
            param_1[4] = 0;
            param_1[5] = 0x3f800000;
            param_1[6] = 0;
            param_1[7] = 0;
            param_1[8] = 0;
            param_1[9] = 0;
            param_1[10] = 0x3f800000;
            param_1[11] = 0;
            param_1[12] = 0;
            param_1[13] = 0;
            param_1[14] = 0;
            return;
        }
        param_1[0] = param_2[0];
        param_1[1] = param_2[1];
        param_1[2] = param_2[2];
        param_1[3] = 0;
        param_1[4] = param_2[4];
        param_1[5] = param_2[5];
        param_1[6] = param_2[6];
        param_1[7] = 0;
        param_1[8] = param_2[8];
        param_1[9] = param_2[9];
        param_1[10] = param_2[10];
        param_1[11] = 0;
        param_1[12] = param_2[12];
        param_1[13] = param_2[13];
        param_1[14] = param_2[14];
        param_1[15] = 0x3f800000;
    }

    u32 FUN_002fbfa8(u32 param_1, u32 param_2, u32* param_3) {
        f32 mat[16];
        FUN_003f9e48(mat);
        D_00488380 = param_1;
        D_00488384 = param_2;
        if (param_3 == NULL) {
            FUN_003f9e50(mat);
        } else {
            ((u32*)mat)[0] = param_3[0];
            ((u32*)mat)[1] = param_3[1];
            ((u32*)mat)[2] = param_3[2];
            ((u32*)mat)[4] = param_3[4];
            ((u32*)mat)[5] = param_3[5];
            ((u32*)mat)[6] = param_3[6];
            ((u32*)mat)[8] = param_3[8];
            ((u32*)mat)[9] = param_3[9];
            ((u32*)mat)[10] = param_3[10];
            ((u32*)mat)[12] = param_3[12];
            ((u32*)mat)[13] = param_3[13];
            ((u32*)mat)[14] = param_3[14];
            ((u32*)mat)[15] = 0x3f800000;
            ((u32*)mat)[3] = 0;
            ((u32*)mat)[7] = 0;
            ((u32*)mat)[11] = 0;
        }
        mat[12] += D_006FE980;
        mat[13] += (&D_006FE980)[1];
        mat[14] += (&D_006FE980)[2];
        FUN_002f5560(mat);
        FUN_002f5cd8(D_0048838C);
        FUN_002f5e30(1);
        FUN_002f5d40(0xd);
        FUN_002f5d68(1);
        FUN_002fbed8((u32*)0x520d98, param_3);
        return 1;
    }

    u32 FUN_002fc0f8(s32 param_1, s32 param_2) {
        u32 v1[6];
        u32 v2[6];
        u32* p1 = (u32*)(param_1 * 0x18 + D_00488380);
        u32* p2 = (u32*)(param_2 * 0x18 + D_00488380);
        v1[0] = p1[0];
        v1[1] = p1[1];
        v1[2] = p1[2];
        v1[4] = 0;
        v1[5] = 0;
        v1[3] = ((u8*)p1)[0x17] * 0x1000000 + ((u8*)p1)[0x16] * 0x10000 + ((u8*)p1)[0x15] * 0x100 + ((u8*)p1)[0x14];
        v2[0] = p2[0];
        v2[1] = p2[1];
        v2[2] = p2[2];
        v2[5] = 0x3f800000;
        v2[4] = 0x3f800000;
        v2[3] = ((u8*)p2)[0x17] * 0x1000000 + ((u8*)p2)[0x16] * 0x10000 + ((u8*)p2)[0x15] * 0x100 + ((u8*)p2)[0x14];
        FUN_002f9388();
        FUN_002f95e0(0, 8, v1, v2);
        FUN_002f97e8();
        return 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fbd78);
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fbe08);
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fbe68);
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fbed8);
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fbfa8);
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fc0f8);
#endif

extern "C" {
    u32 FUN_002fc1f0(void) {
        FUN_002f5d68(0);
        return 1;
    }
}

#ifdef NON_MATCHING
extern "C" void FUN_002fc210(u32* param_1, s32* param_2, s32 param_3) {
    s32 off = param_3 * 0x10;
    *(u32*)(off + param_2[0]) = param_1[0];
    *(u32*)(off + param_2[0] + 4) = param_1[1];
    *(u32*)(off + param_2[0] + 8) = param_1[2];
    *(u32*)(off + param_2[0] + 0xc) = 0;
    *(u32*)(off + param_2[2]) = ((u8*)param_1)[0x14];
    *(u32*)(off + param_2[2] + 4) = ((u8*)param_1)[0x15];
    *(u32*)(off + param_2[2] + 8) = ((u8*)param_1)[0x16];
    *(u32*)(off + param_2[2] + 0xc) = ((u8*)param_1)[0x17];
    *(s32*)(off + param_2[3]) = (s32)(((f32*)param_1)[3] * 255.0f);
    *(s32*)(off + param_2[3] + 4) = (s32)(((f32*)param_1)[4] * 255.0f);
    *(u32*)(off + param_2[3] + 8) = 0xff;
}
#else
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fc210);
#endif

extern "C" {
    void FUN_002fc2e0(void) {
    }
}

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fc2e8);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fc838);

extern "C" {
    void FUN_002fcc28(void) {
        D_004CD444 = 0;
    }

    void FUN_002fcc38(void) {
    }

    void FUN_002fcc40(void) {
        D_004CD138 = 0;
    }

    void FUN_002fcc50(void) {
    }

    void FUN_002fcc58(void) {
    }

    void FUN_002fcc60(void) {
    }

    u64 FUN_002fcc68(void) {
        return 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/audiomgr", func_002FCC70);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fcc80);

#ifdef NON_MATCHING
extern "C" {
    u32 FUN_002fce00(f32 param_1, u8* param_2, u8* param_3) {
        f32 angle = FUN_003690b0(*(f32*)(param_3 + 0x30), *(f32*)(param_3 + 0x34),
                                 *(f32*)(param_2 + 0x30), *(f32*)(param_2 + 0x34)) * 0.017453294f;
        if (angle > 6.2831855f) {
            angle -= 6.2831855f;
        } else if (angle < 0.0f) {
            angle += 6.2831855f;
        }
        f32 heading = *(f32*)(param_2 + 0x8e0);
        if (heading > 6.2831855f) {
            heading -= 6.2831855f;
        } else if (heading < 0.0f) {
            heading += 6.2831855f;
        }
        f32 diff = angle - heading;
        if (diff < 0.0f) {
            diff = -diff;
        }
        if (param_1 <= diff && diff <= 6.2831855f - param_1) {
            return 0;
        }
        return 1;
    }

    u32 FUN_002fcf10(u8* param_1) {
        u8* slot = param_1 + 0x574;
        for (s32 i = 0; i <= 9; i++, slot += 0x1c) {
            if (*(s32*)(slot + 0x10) >= 1 && FUN_002ceb08(slot) != 0) {
                FUN_00200168(param_1, i);
                return 1;
            }
        }
        FUN_00200238(param_1, 0);
        return 0;
    }

    void FUN_002fcf98(u8* param_1, u8* param_2) {
        void FUN_003021c0(void*);
        u8* veh = *(u8**)(param_2 + 0x480);
        if (param_1 != NULL) {
            if (param_1 == (u8*)FUN_00219438(param_2)) {
                FUN_00219418(param_2, NULL);
            }
            *(u32*)(param_1 + 0x24) = 0xc47a0000;
        }
        if (veh != NULL && (((*(s64*)(veh + 0x48) << 0x1c) >> 0x20) & 0x1f) != 5) {
            s32 state = *(s32*)(param_2 + 0x8c4);
            if (state == 0x3d || state == 0x3b) {
                if (*(s16*)(param_2 + 0x8f2) != 0 && *(f32*)(param_2 + 0x4e4) != 0.0f) {
                    u32 doorInfo[4];
                    FUN_002fcc80(doorInfo, veh, *(s16*)(param_2 + 0x8f2));
                    typedef void (*VtblFn)(void*, void*, u32);
                    ((VtblFn)(*(void***)(veh + 0x5c))[0x70 / 4])(veh, param_2, doorInfo[0]);
                    return;
                }
            } else if (state == 0x37) {
                return;
            }
            FUN_003021c0(param_2);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fce00);
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fcf10);
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fcf98);
#endif

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fd098);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fd668);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fd838);

#ifdef NON_MATCHING
extern "C" void FUN_002fdea8(u8* param_1) {
    u32 doorInfo[4];
    u8 space[16];
    FUN_002fcc80(doorInfo, *(void**)(param_1 + 0x480), *(s16*)(param_1 + 0x8f2));
    FUN_003e1048(space, param_1, *(void**)(param_1 + 0x480), doorInfo[0]);
    u8* driver = (u8*)FUN_003f3968(*(void**)(param_1 + 0x480), 0);
    if (driver == param_1) {
        u8* veh = *(u8**)(driver + 0x480);
        u8* existing = *(u8**)(veh + 900);
        if (existing == NULL || *(s32*)(existing + 0x8a4) == 0x10) {
            FUN_003e8ab8(veh, driver);
            FUN_003e11f8(space, 3);
            *(s32*)(driver + 0x8a4) = 0x12;
            FUN_00219cb8(driver, 0);
            FUN_0018ece8(FUN_00219438(driver), (void*)FUN_001fedc8, driver);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fdea8);
#endif

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fdf80);

INCLUDE_ASM("asm/nonmatchings/audiomgr", func_002FE290);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fe7e0);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00300368);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_003005c8);

INCLUDE_ASM("asm/nonmatchings/audiomgr", func_00300810);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00300818);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00300b88);

extern "C" {
    void FUN_00301280(void) {
    }
}

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00301288);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00301500);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_003017e0);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00301a40);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00301dd8);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_003021c0);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00302430);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_003028b8);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_003033d0);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00303800);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00303f38);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00304438);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00305408);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00305978);

#ifdef NON_MATCHING
extern "C" void FUN_00305f68(void* param_1, u8* param_2) {
    u32 pos[4];
    u32 pos2[4];
    pos[3] = *(u32*)(param_2 + 0x3c);
    pos[1] = *(u32*)(param_2 + 0x34);
    pos[2] = *(u32*)(param_2 + 0x38);
    pos[0] = *(u32*)(param_2 + 0x30);
    FUN_00305408(param_1, param_2, pos);
    pos2[0] = pos[0];
    pos2[1] = pos[1];
    pos2[2] = pos[2];
    pos2[3] = pos[3];
    FUN_00203e90(0.5f, param_1, pos2);
    FUN_001ef918(param_1, 4);
}
#else
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00305f68);
#endif

extern "C" {
    void FUN_00305ff8(u32 param_1) {
        D_004883A8 = param_1;
    }
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/audiomgr", func_00306008);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00306680);

#ifdef NON_MATCHING
extern "C" u32 FUN_00306e18(void* param_1, void* param_2) {
    FUN_00306fd8(param_1, param_2, NULL);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00306e18);
#endif

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00306fd8);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00307550);
