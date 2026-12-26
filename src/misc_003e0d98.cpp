#include "common.h"
#include "CAutomobile.h"

extern "C" {
    extern u8 D_007114F0[];
    extern s32 D_0048A0E0;
    extern s32 gMoviePlayerBuffer __asm__("D_00486B08");
    extern s32 gAnimManager __asm__("D_0048F048");

    extern const char D_004C1770[];
    extern const char D_004C1788[];
    extern const char D_004C17A0[];
    extern const char D_004C17B8[];
    extern const char D_004C17D0[];
    extern const char D_004C17E8[];
    extern const char D_004C1800[];
    extern const char D_004C1818[];

    extern const char D_004C1BD0[];
    extern const char D_004C1BE0[];
    extern const char D_004C1BF8[];
    extern const char D_004C1C08[];
    extern const char D_004C1C20[];
    extern const char D_004C1C30[];
    extern const char D_004C1C40[];
    extern const char D_004C1C50[];
    extern const char D_004C1C68[];
    extern const char D_004C1C78[];
    extern const char D_004C1C90[];
    extern const char D_004C1CB0[];
    extern const char D_004C1CC8[];
    extern const char D_004C1CE0[];
    extern const char D_004C1CF8[];
    extern const char D_004C1D10[];
    extern const char D_004C1D28[];
    extern const char D_004C1D40[];
    extern const char D_004C1D50[];
    extern const char D_004C1D68[];

    extern const char D_004C1DD0[];
    extern const char D_004C1DE0[];
    extern const char D_004C1DF8[];
    extern const char D_004C1E10[];
    extern const char D_004C1E30[];
    extern const char D_004C1E50[];

    extern const char D_004C1E68[];
    extern const char D_004C1E78[];
    extern const char D_004C1E90[];
    extern const char D_004C1EA8[];
    extern const char D_004C1EC0[];
    extern const char D_004C1ED8[];
    extern const char D_004C1EF0[];
    extern const char D_004C1F08[];
    extern const char D_004C1F20[];
    extern const char D_004C1F38[];
    extern const char D_004C1F50[];
    extern const char D_004C1F68[];
    extern const char D_004C1F80[];
    extern const char D_004C1F98[];
    extern const char D_004C1FB0[];
    extern const char D_004C1FC8[];

    void FUN_003e0d98(void);
    void FUN_003e0f48(u32 index, u32 value);
    void FUN_003e0f80(u32 index, u32 first, u32 second);
    void FUN_003e0fe8(u32 index, u32 first, u32 second);
    void FUN_003e1008(u32 index, u32 first, u32 second);
    void FUN_003e1028(u32 index, u32 first, u32 second);
    void FUN_003e1098(int*);
    s32 FUN_003e1358(void*, s32);
    void CAnimManager_Alloc(void) __asm__("FUN_0046fe00");
    s32 CAnimManager_AddAnimation(s32, s32, s32, s32) __asm__("FUN_00224fd0");
    s32 CAnimManager_BlendAnimation(s32, s32, s32, s32, f32) __asm__("FUN_00225148");
    void CPed_SetVehicleAnim(void*, s32) __asm__("FUN_00219418");
    s32 FUN_00447dd8(s32);
    void InitFXString(void*, const char*, void*) __asm__("FUN_00471070");
    s32 StrLen(const char*) __asm__("FUN_0045d680");
    s32 MemCmp(const char*, const char*) __asm__("FUN_0045cd7c");
}

struct Unk003e0d98Entry {
    u32 m_a[4];
    u32 m_b[4];
};

struct Unk003e1048 {
    CVehicle* m_pVehicle; // 0x00
    u8* m_pPed;           // 0x04
    u32 m_nDoor;          // 0x08
    u32 m_nOffset;        // 0x0C
};

struct Unk003e26d8Str {
    const char* m_begin;
    const char* m_end;
};

#define UNK003E0D98_TABLE ((Unk003e0d98Entry*)D_007114F0)

extern "C" {

void FUN_003e0d98(void) {
    FUN_003e0f80(0, 0x45, 0x59);
    FUN_003e1008(0, 0x46, 0x5A);
    FUN_003e0f80(1, 0x47, 0x5B);
    FUN_003e1008(1, 0x48, 0x5C);
    FUN_003e0f80(2, 0x49, 0x5D);
    FUN_003e1008(2, 0x4A, 0x5E);
    FUN_003e0fe8(2, 0xB0, 0xB4);
    FUN_003e0f80(4, 0x54, 0x7C);
    FUN_003e0f48(3, 0x5F);
    FUN_003e1008(3, 0x60, 0x60);
    FUN_003e0f80(5, 0x3D, 0x3B);
    FUN_003e1008(5, 0x3E, 0x3C);
    FUN_003e0f80(6, 0x41, 0x55);
    FUN_003e0f80(7, 0x80, 0x81);
    FUN_003e0f80(8, 0x52, 0x7A);
    FUN_003e1008(8, 0x53, 0x7B);
    FUN_003e0fe8(8, 0xB1, 0xB5);
    FUN_003e0f80(9, 0xC6, 0xC7);
    FUN_003e1028(9, 0xD4, 0xD5);
    FUN_003e0f48(10, 0x40);
    FUN_003e0f80(0xB, 0x42, 0x56);
    FUN_003e0f48(0xC, 0xBA);
    FUN_003e0f80(0xD, 0x82, 0x83);
    FUN_003e0f80(0xE, 0x50, 0x51);
    FUN_003e0f80(0x10, 0x19C, 0x19C);
    FUN_003e0f48(0xF, 0xC8);
    D_0048A0E0 = 1;
}

void FUN_003e0f48(u32 index, u32 value) {
    u32* data = (u32*)&UNK003E0D98_TABLE[index];
    for (s32 i = 7; i >= 0; i--) {
        data[i] = value;
    }
}

void FUN_003e0f80(u32 index, u32 first, u32 second) {
    for (s32 i = 3; i >= 0; i--) {
        UNK003E0D98_TABLE[index].m_a[i] = first;
    }
    for (s32 i = 4; i < 8; i++) {
        ((u32*)&UNK003E0D98_TABLE[index])[i] = second;
    }
}

#ifdef NON_MATCHING
void FUN_003e0fe8(u32 index, u32 first, u32 second) {
    u32* p = (u32*)&UNK003E0D98_TABLE[index];
    p[2] = first;
    p[6] = second;
}

void FUN_003e1008(u32 index, u32 first, u32 second) {
    u32* p = (u32*)&UNK003E0D98_TABLE[index];
    p[1] = first;
    p[5] = second;
}

void FUN_003e1028(u32 index, u32 first, u32 second) {
    u32* p = (u32*)&UNK003E0D98_TABLE[index];
    p[3] = first;
    p[7] = second;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e0fe8);
INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e1008);
INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e1028);
#endif

void* FUN_003e1048(void* self, u32 second, u32 first, u32 third) {
    u32* p = (u32*)self;
    p[0] = first;
    p[1] = second;
    p[2] = third;
    if (D_0048A0E0 == 0) {
        FUN_003e0d98();
    }
    FUN_003e1098((int*)self);
    return self;
}

#ifdef NON_MATCHING
void FUN_003e1098(int* p) {
    Unk003e1048* self = (Unk003e1048*)p;
    CVehicle* veh = self->m_pVehicle;
    if ((veh->m_nFlags260 & 0x0001000000000000ULL) != 0) {
        if (self->m_nDoor - 4U < 2) {
            self->m_nOffset = 2;
            goto check_door;
        }
        veh = self->m_pVehicle;
    }
    if ((veh->m_nFlags260 & 0x0008000000000000ULL) != 0) {
        self->m_nOffset = 1;
    } else if (veh->m_nUnk354 == 2) {
        if ((veh->m_nPhysicalFlags & 0x0000010000000000ULL) != 0) {
            self->m_nOffset = 3;
        } else {
            self->m_nOffset = 0;
        }
    } else {
        self->m_nOffset = 0;
    }
check_door:
    if (self->m_nDoor == 3 || self->m_nDoor == 5) {
        self->m_nOffset += 4;
    }
}

s32 FUN_003e1158(Unk003e1048* self, s32 animId) {
    if (animId < 0xCD) {
        if (animId < 0xBB) {
            if (animId < 0xAE) {
                return 0;
            }
            if (animId < 0xB6) {
                return 1;
            }
            return 2;
        }
    } else {
        if (animId < 0xD0) {
            return 0;
        }
        if (animId >= 0xD6) {
            if (animId == 0x19C) {
                return 0x59;
            }
            return 0;
        }
    }
    CVehicle* veh = self->m_pVehicle;
    typedef s32 (*GetAnimFn)(CVehicle*);
    return (*(GetAnimFn*)((u8*)veh->m_vtable + 0xC0))(veh);
}

void FUN_003e11f8(Unk003e1048* self, s32 param2) {
    s32 idx = FUN_003e1358(self, param2);
    s32 animId = UNK003E0D98_TABLE[idx].m_a[self->m_nOffset];
    if (gAnimManager == 0) {
        CAnimManager_Alloc();
    }
    s32 mgr = gAnimManager;
    u8* ped = self->m_pPed;
    s32 grp = FUN_003e1158(self, animId);
    s32 assoc = CAnimManager_AddAnimation(mgr, *(s32*)(ped + 0x50), grp, animId);
    CPed_SetVehicleAnim(self->m_pPed, assoc);
}

void FUN_003e12a0(Unk003e1048* self, s32 param2, f32 param3) {
    s32 idx = FUN_003e1358(self, param2);
    s32 animId = UNK003E0D98_TABLE[idx].m_a[self->m_nOffset];
    if (gAnimManager == 0) {
        CAnimManager_Alloc();
    }
    s32 mgr = gAnimManager;
    u8* ped = self->m_pPed;
    s32 grp = FUN_003e1158(self, animId);
    s32 assoc = CAnimManager_BlendAnimation(mgr, *(s32*)(ped + 0x50), grp, animId, param3);
    CPed_SetVehicleAnim(self->m_pPed, assoc);
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e1098);
INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e1158);
INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e11f8);
INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e12a0);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e1358);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", func_003E15B8);

#ifdef NON_MATCHING
static inline bool MatchStrSpan(Unk003e26d8Str* str, const char* target) {
    s32 len = StrLen(target);
    bool b = false;
    if (str->m_end - str->m_begin == len) {
        b = (MemCmp(str->m_begin, target) == 0);
    }
    return b;
}

s32 FUN_003e15e0(Unk003e26d8Str* str) {
    if (MatchStrSpan(str, D_004C1770)) {
        return 0;
    }
    if (MatchStrSpan(str, D_004C1788)) {
        return 1;
    }
    if (MatchStrSpan(str, D_004C17A0)) {
        return 2;
    }
    if (MatchStrSpan(str, D_004C17B8)) {
        return 3;
    }
    if (MatchStrSpan(str, D_004C17D0)) {
        return 4;
    }
    if (MatchStrSpan(str, D_004C17E8)) {
        return 5;
    }
    if (MatchStrSpan(str, D_004C1800)) {
        return 6;
    }
    return 7;
}

void* FUN_003e1798(void* ret, u32 idx) {
    u8 buf[16];
    switch (idx) {
    case 0:
        InitFXString(ret, D_004C1770, buf);
        return ret;
    case 1:
        InitFXString(ret, D_004C1788, buf);
        return ret;
    case 2:
        InitFXString(ret, D_004C17A0, buf);
        return ret;
    case 3:
        InitFXString(ret, D_004C17B8, buf);
        return ret;
    case 4:
        InitFXString(ret, D_004C17D0, buf);
        return ret;
    case 5:
        InitFXString(ret, D_004C17E8, buf);
        return ret;
    case 6:
        InitFXString(ret, D_004C1800, buf);
        return ret;
    default:
        InitFXString(ret, D_004C1818, buf);
        return ret;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e15e0);
INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e1798);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e1870);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e1e88);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e20a0);

#ifdef NON_MATCHING
void* FUN_003e2530(void* ret, u32 idx) {
    u8 buf[16];
    switch (idx) {
    case 0:
        InitFXString(ret, D_004C1BD0, buf);
        return ret;
    case 1:
        InitFXString(ret, D_004C1BE0, buf);
        return ret;
    case 2:
        InitFXString(ret, D_004C1BF8, buf);
        return ret;
    case 3:
        InitFXString(ret, D_004C1C08, buf);
        return ret;
    case 4:
        InitFXString(ret, D_004C1C20, buf);
        return ret;
    case 5:
        InitFXString(ret, D_004C1C30, buf);
        return ret;
    case 6:
        InitFXString(ret, D_004C1C40, buf);
        return ret;
    case 7:
        InitFXString(ret, D_004C1C50, buf);
        return ret;
    case 8:
        InitFXString(ret, D_004C1C68, buf);
        return ret;
    case 9:
        InitFXString(ret, D_004C1C78, buf);
        return ret;
    case 10:
        InitFXString(ret, D_004C1C90, buf);
        return ret;
    case 11:
        InitFXString(ret, D_004C1CB0, buf);
        return ret;
    case 12:
        InitFXString(ret, D_004C1CC8, buf);
        return ret;
    case 13:
        InitFXString(ret, D_004C1CE0, buf);
        return ret;
    case 14:
        InitFXString(ret, D_004C1CF8, buf);
        return ret;
    case 15:
        InitFXString(ret, D_004C1D10, buf);
        return ret;
    case 16:
        InitFXString(ret, D_004C1D28, buf);
        return ret;
    case 17:
        InitFXString(ret, D_004C1D40, buf);
        return ret;
    case 18:
        InitFXString(ret, D_004C1D50, buf);
        return ret;
    case 19:
        InitFXString(ret, D_004C1D68, buf);
        return ret;
    default:
        InitFXString(ret, D_004C1818, buf);
        return ret;
    }
}

s32 FUN_003e26d8(Unk003e26d8Str* str) {
    if (MatchStrSpan(str, D_004C1DD0)) {
        return 0;
    }
    if (MatchStrSpan(str, D_004C1DE0)) {
        return 1;
    }
    return 2;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e2530);
INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e26d8);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", func_003E2778);

#ifdef NON_MATCHING
s32 FUN_003e2780(Unk003e26d8Str* str) {
    if (MatchStrSpan(str, D_004C1DF8)) {
        return 0;
    }
    if (MatchStrSpan(str, D_004C1E10)) {
        return 1;
    }
    if (MatchStrSpan(str, D_004C1E30)) {
        return 2;
    }
    if (MatchStrSpan(str, D_004C1E50)) {
        return 3;
    }
    return 4;
}

void* FUN_003e2890(void* ret, u32 idx) {
    u8 buf[16];
    switch (idx) {
    case 0:
        InitFXString(ret, D_004C1E68, buf);
        return ret;
    case 1:
        InitFXString(ret, D_004C1E78, buf);
        return ret;
    case 2:
        InitFXString(ret, D_004C1E90, buf);
        return ret;
    case 3:
        InitFXString(ret, D_004C1EA8, buf);
        return ret;
    case 4:
        InitFXString(ret, D_004C1EC0, buf);
        return ret;
    case 5:
        InitFXString(ret, D_004C1ED8, buf);
        return ret;
    case 6:
        InitFXString(ret, D_004C1EF0, buf);
        return ret;
    case 7:
        InitFXString(ret, D_004C1F08, buf);
        return ret;
    case 8:
        InitFXString(ret, D_004C1F20, buf);
        return ret;
    case 9:
        InitFXString(ret, D_004C1F38, buf);
        return ret;
    case 10:
        InitFXString(ret, D_004C1F50, buf);
        return ret;
    case 11:
        InitFXString(ret, D_004C1F68, buf);
        return ret;
    case 12:
        InitFXString(ret, D_004C1F80, buf);
        return ret;
    case 13:
        InitFXString(ret, D_004C1F98, buf);
        return ret;
    case 14:
        InitFXString(ret, D_004C1FB0, buf);
        return ret;
    case 15:
        InitFXString(ret, D_004C1FC8, buf);
        return ret;
    default:
        InitFXString(ret, D_004C1818, buf);
        return ret;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e2780);
INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e2890);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e29f8);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", func_003E2CB8);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e2ce8);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e2f98);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e3318);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e3518);

void FUN_003e3570(s32 value) {
    while (FUN_00447dd8(0) == value) {
    }
    *(u32*)(gMoviePlayerBuffer + 0x6730A8) = 0;
    *(u32*)(gMoviePlayerBuffer + 0x800) = 1;
    *(u32*)(gMoviePlayerBuffer + 0x804) = 0;
}

void FUN_003e35d8(void) {
    *(u32*)(gMoviePlayerBuffer + 0x800) = 0;
    *(u32*)(gMoviePlayerBuffer + 0x6730A8) = 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", func_003E35F8);

}
