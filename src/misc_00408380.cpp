#include "common.h"
#include "misc_00408380.h"

extern "C" {

void OperatorNewArray(u32 size) __asm__("FUN_002bd178");
u32 FloatToInt(float value) __asm__("FUN_0030c984");
void FUN_0040c370(long param_1, long param_2);
u32 FUN_004083b0(u32 param_1, const void* param_2, u32 param_3);
s32 CEventList_GetEvent(s32 param_1, s32* param_2) __asm__("FUN_00279630");
void* FUN_00288248(void* param_1);
void FUN_00408aa0(void* param_1, void* param_2);
void FUN_00279670(s32 param_1);
void FUN_00317fb8(void* param_1, u32 param_2, s32 param_3, s32 param_4);
void FUN_001ed840(void* param_1);
void FUN_001eeca0(void* param_1, s32 param_2);
void DestroyPed(void* param_1, s32 param_2) __asm__("FUN_001ee918");
void FreeToPool(void* param_1) __asm__("FUN_001eec70");
u32 GsBuffer_GetFreeSpace(void* param_1) __asm__("FUN_00478628");
u32 FUN_0040c430(u32 param_1);
void FUN_0040c498(int param_1);
void* FUN_0040c4b8(void* param_1, void* param_2, u32 param_3, u64 param_4, u64 param_5, u32 (*param_6)(u32), s32 param_7, GsRGBA param_8);
float FUN_0040cc98(float param_1);

extern UnkEntry00511960 gaEvent[] __asm__("D_00511960");
extern u8 D_00716600[];
extern u8 GsState[] __asm__("D_006EDCA0");
extern u8 D_00491DE8[];
extern UnkEntry007166F0 D_007166F0[];
extern GsBuffer00520F90 GsBuffer __asm__("D_00520F90");

#ifdef NON_MATCHING
u32 FUN_00408380(u32 param_1, const void* param_2, u32 param_3) {
    if (param_2 != NULL) {
        return FUN_004083b0(param_1, param_2, param_3);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408380);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_004083b0);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", func_00408830);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408840);

s32 FUN_004089c0(const void* param_1) {
    return (*(const s64*)((const u8*)param_1 + 0x40) << 28) >> 32;
}

__asm__(".balign 8\n");

#ifdef NON_MATCHING
u32 FUN_004089d8(const void* param_1) {
    return (u32)(*(const u64*)((const u8*)param_1 + 0x40) >> 36);
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_004089d8);
#endif

void* FUN_004089e8(void* param_1) {
    u32* p = (u32*)param_1;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    return param_1;
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_00408380", func_00408A00);

void* FUN_00408a08(void* param_1) {
    u8* p = (u8*)param_1;
    s32 i = 19;
    do {
        FUN_004089e8(p);
        p += 0xc;
        i--;
    } while (i != -1);
    return param_1;
}

INCLUDE_ASM("asm/nonmatchings/misc_00408380", func_00408A68);

#ifdef NON_MATCHING
s32* FUN_00408a70(s32* param_1) {
    s32* end = param_1 + 0x3c;
    do {
        if (*param_1 == 0) {
            return param_1;
        }
        param_1 += 3;
    } while (param_1 < end);
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408a70);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408aa0);

#ifdef NON_MATCHING
void FUN_00408c30(void* param_1) {
    s32 arr[4];
    if (CEventList_GetEvent(5, arr)) {
        void* p = FUN_00288248(gaEvent[arr[0]].unk8);
        if (p) {
            FUN_00408aa0(param_1, p);
            FUN_00279670(arr[0]);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408c30);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408ca0);

u32 FUN_00408de0(s32* param_1) {
    s16 count = 0;
    s16 i = 0;
    do {
        if (*param_1 != 0) {
            count++;
        }
        param_1 += 3;
        i++;
    } while (i < 20);
    return (u16)count;
}

s32 FUN_00408e28(s32* param_1) {
    s16 i = 0;
    do {
        if (*param_1 != 0 && (u32)param_1[1] < 2) {
            return 1;
        }
        param_1 += 3;
        i++;
    } while (i < 20);
    return 0;
}

s32 FUN_00408e70(s32* param_1) {
    s16 i = 0;
    do {
        if (*param_1 != 0 && param_1[1] == 0) {
            return 1;
        }
        param_1 += 3;
        i++;
    } while (i < 20);
    return 0;
}

void FUN_00408eb8(long param_1, long param_2) {
    if (param_2 == 0xffff && param_1 != 0) {
        FUN_00408a08(D_00716600);
    }
}

void FUN_00408ee8(void) {
    FUN_00408eb8(1, 0xffff);
}

INCLUDE_ASM("asm/nonmatchings/misc_00408380", func_00408F08);

void* FUN_00408f10(void* param_1) {
    return param_1;
}

INCLUDE_ASM("asm/nonmatchings/misc_00408380", func_00408F18);

void FUN_00408f20(void) {
    __asm__("break 0");
}

void FUN_00408f30(u32 param_1) {
    if (param_1 == 0 || (param_1 - 0x100001 < 0x7f00000 && (param_1 & 3) == 0)) {
        FUN_00317fb8(GsState, param_1, 0, 0);
    }
}

__asm__(".balign 8\n");

#ifdef NON_MATCHING
void* FUN_00408f90(void* param_1, s32 param_2) {
    FUN_001ed840(param_1);
    *(void**)((u8*)param_1 + 0x5c) = D_00491DE8;
    switch (param_2) {
    case 0x10:
        FUN_001eeca0(param_1, 0xc);
        *(u32*)((u8*)param_1 + 0x900) = 0;
        *(u32*)((u8*)param_1 + 0x910) = 0;
        break;
    case 0x11:
        FUN_001eeca0(param_1, 0xd);
        *(u32*)((u8*)param_1 + 0x900) = 0;
        break;
    }
    *(u32*)((u8*)param_1 + 0x904) = 0;
    *(u32*)((u8*)param_1 + 0x908) = 0;
    *(u64*)((u8*)param_1 + 0x910) &= ~0x100000000ULL;
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408f90);
#endif

void FUN_00409038(void* param_1, u32 param_2) {
    *(void**)((u8*)param_1 + 0x5c) = D_00491DE8;
    DestroyPed(param_1, 0);
    if ((param_2 & 1) != 0) {
        FreeToPool(param_1);
    }
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00409090);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00409208);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040a028);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040a2b8);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040a358);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040a418);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040a9e0);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040ada0);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040b348);

void FUN_0040c340(void) {
    for (s32 i = 0xf; i >= 0; i--) {
        D_007166F0[i].unk20 = 0;
    }
}

#ifdef NON_MATCHING
void FUN_0040c370(long param_1, long param_2) {
    if (param_2 == 0xffff && param_1 != 0) {
        s32 i = 0xf;
        while (--i != -1) {
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040c370);
#endif

void FUN_0040c3b0(void) {
    FUN_0040c370(1, 0xffff);
}

#ifdef NON_MATCHING
void FUN_0040c3d0(void* param_1, void* param_2, u32 param_3, u64 param_4, u64 param_5, GsRGBA param_6) {
    FUN_0040c4b8(param_1, param_2, param_3, param_4, param_5, FUN_0040c430, 0, param_6);
}

void FUN_0040c400(void* param_1, void* param_2, u32 param_3, u64 param_4, u64 param_5, GsRGBA param_6) {
    FUN_0040c4b8(param_1, param_2, param_3, param_4, param_5, (u32 (*)(u32))FUN_0040c498, 1, param_6);
}

u32 FUN_0040c430(u32 param_1) {
    u32 ret = GsBuffer.unk18;
    u32 space = GsBuffer_GetFreeSpace(&GsBuffer);
    u32 bytes = param_1 << 4;
    if (space < bytes) {
        return 0;
    }
    GsBuffer.unk18 += bytes;
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040c3d0);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040c400);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040c430);
#endif

void FUN_0040c498(int param_1) {
    OperatorNewArray(param_1 << 4);
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040c4b8);

void FUN_0040cc70(float param_1) {
    FloatToInt(param_1 * 16.0f);
}

float FUN_0040cc98(float param_1) {
    u32 bits = *(u32*)&param_1;
    if (param_1 < 1.0f) {
        return 0.0f;
    }
    bits = bits & ~(0x7fffff >> ((bits >> 23) + 1));
    return *(float*)&bits;
}

#ifdef NON_MATCHING
float FUN_0040cce8(float f, u32 limit, s32* out) {
    u32 val = FloatToInt(FUN_0040cc98(f));
    *out = 0;
    u32 step;
    if ((val & 0x1f) == 0) {
        step = 0x20;
    } else {
        step = ((val + 0x1f) & 0xffffffe0) - val;
    }
    val += step;
    if (val < limit) {
        *out = 0;
        return (float)val;
    }
    *out = 1;
    return (float)limit;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040cce8);
#endif

void FUN_0040cdc0(float* a, float* b, float* out) {
    out[0] = b[2] / a[2];
    out[1] = b[0] - (a[0] * b[2]) / a[2];
}

}
