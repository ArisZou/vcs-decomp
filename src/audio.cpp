#include "common.h"

extern "C" {
    extern u8 D_00514A90[];
    extern u8 D_004E41E0[];
    extern void* D_0048F3D0;
    extern s32 D_00481900;
    extern u8 D_0051B0C8;

    void FUN_002a6330(void*);
    void FUN_002a6458(void*);
    void FUN_002a6538(void*);
    s32 FUN_002a65f8(void*, s32, void*);
    void FUN_002a67e8(void*, u16, s32);
    s32 FUN_002a6838(void*, u8, s32);
    void FUN_002a68c0(void*, s32);
    void FUN_002a69a8(void*, s32, u8);
    void FUN_002a69e0(f32, f32, void*, s32, u16);
    void FUN_002a6c10(void*, s32);
    void FUN_002a6c38(void*, s32);
    void FUN_002a6c60(void*, s32);
    void FUN_002a6c88(void*, s32);
    void FUN_002a6cb0(void*, s32);
    void FUN_002a6e18(void*, s32);

    void FUN_0027f990(void*, s32, void*);
    void FUN_0027fae8(void*, s32, void*);
    void FUN_00311a18(void*, void*, void*, u8, u8);

    void FUN_00188f18(void*, u8);
    void FUN_00188f80(void*);
    void FUN_00188f98(void*);
    void FUN_00189078(void*, u8);
    void FUN_001890c0(void*, u32);
    void FUN_001891a0(void*, u8);
    void FUN_0018b358(void*, u8);
    void FUN_0018b450(void*);
    void FUN_0018b4b8(void*);
    void FUN_0018b530(void*, u8, u8, u8);
    void FUN_0018b610(void*);
    void FUN_0018b638(void*, u8);
    void* FUN_0018bb38(void*);
    u32 FUN_0018bb50(void*, u32);

    void FUN_001c2010(void*, void*, u8);
    s32 FUN_001c2028(void*);
    s32 FUN_001c2030(void*);
    s32 FUN_001c2050(void*);
    s32 FUN_001c20a8(void*);
    s32 FUN_001c20d8(void*);
    s32 FUN_001c20e0(void*);
    void FUN_001c20e8(void*, u8);

    void FUN_001c6788(void*, u8, const char*);
    void FUN_001c6820(void*, u8);
    u8 FUN_001c6968(void*, u8);
    u8 FUN_001c69a8(void*, u8);
    void FUN_001c6a30(void*, u8, f32, f32, f32);
    u8 FUN_001c6bd8(void*, u8);
    void FUN_001c6c30(void*, u8);
    u8 FUN_001c6c68(void*, u8);
    void FUN_001c6d78(void*, u8);
    void FUN_001c6fa8(void*, u8);
    u8 FUN_001c7158(void*, u8);
    void FUN_001c7208(void*, u8);

    void FUN_00470fa8(void*);
    void FUN_002af318(void*, s32);
    void FUN_002af328(void*, s32);
    s32 FUN_004431f8(s32, s32);
}

extern "C" {
void FUN_002fa390(void* self) {
    FUN_002a6330(D_00514A90);
}

void FUN_002fa3b0(void* self) {
    FUN_002a6458(D_00514A90);
}

void FUN_002fa3d0(void* self) {
    FUN_002a6538(D_00514A90);
}

s32 FUN_002fa3f0(void* self, s32 type, void* uid) {
    return FUN_002a65f8(D_00514A90, type, uid);
}

void FUN_002fa410(void* self, s32 audioEntity) {
    FUN_002a68c0(D_00514A90, audioEntity);
}

void FUN_002fa430(void* self, s32 audioEntity, u8 status) {
    FUN_002a69a8(D_00514A90, audioEntity, status);
}

void FUN_002fa458(f32 volume, f32 unk, void* self, s32 audioEntity, u16 oneShot) {
    FUN_002a69e0(volume, unk, D_00514A90, audioEntity, oneShot);
}

void FUN_002fa480(f32 volume, void* self, s32 audioEntity, u16 oneShot, s32 arg5) {
    if (!FUN_002a6838(D_00514A90, (u8)oneShot, arg5)) {
        FUN_002a69e0(volume, 1.0f, D_00514A90, audioEntity, oneShot);
        FUN_002a67e8(D_00514A90, oneShot, arg5);
    }
}

void FUN_002fa518(void* self, s32 arg) {
    FUN_002a6e18(D_00514A90, arg);
}

#ifdef NON_MATCHING
void FUN_002fa538(void* self, u8 volume) {
    u8 vol = volume;
    if ((s8)vol < 0) {
        vol = 0x7F;
    }
    FUN_002a6c10(D_00514A90, vol);
    if (D_0048F3D0 == NULL) {
        FUN_00470fa8(D_0048F3D0);
    }
    FUN_002af328(D_0048F3D0, vol);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/audio", FUN_002fa538);
#endif

#ifdef NON_MATCHING
void FUN_002fa5b0(void* self, u8 volume) {
    u8 vol = volume;
    if ((s8)vol < 0) {
        vol = 0x7F;
    }
    FUN_002a6c38(D_00514A90, vol);
    if (D_0048F3D0 == NULL) {
        FUN_00470fa8(D_0048F3D0);
    }
    FUN_002af318(D_0048F3D0, vol);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/audio", FUN_002fa5b0);
#endif

void FUN_002fa628(void* self, u8 volume) {
    u8 vol = volume;
    if ((s8)vol < 0) {
        vol = 0x7F;
    }
    FUN_002a6c60(D_00514A90, vol);
}

void FUN_002fa668(void* self, u8 volume) {
    u8 vol = volume;
    if ((s8)vol < 0) {
        vol = 0x7F;
    }
    FUN_002a6c88(D_00514A90, vol);
}

void FUN_002fa6a8(void* self, s32 type, void* pos) {
    FUN_0027f990(D_00514A90, type, pos);
}

s32 FUN_002fa6c8(void* self, void* scriptObj) {
    s32 id = FUN_002a65f8(D_00514A90, 4, scriptObj);
    if (id >= 0) {
        FUN_002a69a8(D_00514A90, id, 1);
    }
    return id;
}

void FUN_002fa720(void* self, s32 id) {
    FUN_002a68c0(D_00514A90, id);
}

void FUN_002fa740(void* self, u16* scriptObj) {
    s32 id = FUN_002a65f8(D_00514A90, 4, scriptObj);
    if (id >= 0) {
        FUN_002a69a8(D_00514A90, id, 1);
        FUN_002a69e0(0.0f, 1.0f, D_00514A90, id, *scriptObj);
    }
}

void FUN_002fa7c0(void* self, s32 type, void* pos) {
    FUN_0027fae8(D_00514A90, type, pos);
}

void FUN_002fa7e0(f32 imp, f32 maxVelSq, void* self, void* entA, void* entB, u8 surfA, u8 surfB) {
    FUN_00311a18(D_00514A90, entA, entB, surfA, surfB);
}

#ifdef NON_MATCHING
void FUN_002fa808(void* self, u16 sound, u32 vol) {
    FUN_002a69e0((f32)vol, 1.0f, D_00514A90, *(s32*)(D_00514A90 + 0x70E0), sound);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/audio", FUN_002fa808);
#endif

void FUN_002fa870(void* self, u8 arg) {
    FUN_0018b638(D_004E41E0, arg);
}

void FUN_002fa898(void* self, u8 a, u8 b, u8 c) {
    FUN_0018b530(D_004E41E0, a, b, c);
}

void FUN_002fa8c8(void* self) {
    FUN_0018b610(D_004E41E0);
}

void FUN_002fa8e8(void* self, s32 arg) {
    FUN_002a6cb0(D_00514A90, arg);
}

void FUN_002fa908(void* self, u8 arg) {
    FUN_001891a0(D_004E41E0, arg);
}

void FUN_002fa930(void* self, u8 arg) {
    FUN_0018b358(D_004E41E0, arg);
}

void FUN_002fa958(void* self) {
    FUN_0018b450(D_004E41E0);
}

void FUN_002fa978(void* self) {
    FUN_0018b4b8(D_004E41E0);
}

void FUN_002fa998(void* self, u8 slot, const char* name) {
    if (D_00481900 == 0) {
        FUN_001c6788(D_00514A90, slot, name);
    }
}

#ifdef NON_MATCHING
void FUN_002fa9c8(void* self, u8 slot) {
    if (D_00481900 == 0) {
        FUN_001c6820(D_00514A90, slot);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/audio", FUN_002fa9c8);
#endif

#ifdef NON_MATCHING
u8 FUN_002fa9f8(void* self, u8 slot) {
    if (D_00481900 == 0) {
        return FUN_001c6968(D_00514A90, slot);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/audio", FUN_002fa9f8);
#endif

#ifdef NON_MATCHING
u8 FUN_002faa30(void* self, u8 slot) {
    if (D_00481900 == 0) {
        return FUN_001c69a8(D_00514A90, slot);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/audio", FUN_002faa30);
#endif

void FUN_002faa68(void* self, u8 slot, f32 x, f32 y, f32 z) {
    if (slot < 5 && D_00481900 == 0) {
        FUN_001c6a30(D_00514A90, slot, x, y, z);
    }
}

__asm__(".balign 8\n");
__asm__(
    ".set push\n"
    ".set noat\n"
    ".set noreorder\n"
    ".globl func_002FAAA8\n"
    ".type func_002FAAA8, @function\n"
    "func_002FAAA8:\n"
    ".ent func_002FAAA8\n"
    ".word 0x24020001\n"
    ".size func_002FAAA8, . - func_002FAAA8\n"
    ".end func_002FAAA8\n"
    ".word 0x00000000\n"
    ".set pop\n"
);

u8 FUN_002faab0(void* self, u8 slot) {
    if (D_00481900 == 0) {
        return FUN_001c6bd8(D_00514A90, slot);
    }
    return 1;
}

#ifdef NON_MATCHING
void FUN_002faae8(void* self, u8 slot) {
    if (D_00481900 == 0) {
        FUN_001c6c30(D_00514A90, slot);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/audio", FUN_002faae8);
#endif

u8 FUN_002fab18(void* self, u8 slot) {
    if (D_00481900 == 0) {
        return FUN_001c6c68(D_00514A90, slot);
    }
    return 0;
}

#ifdef NON_MATCHING
void FUN_002fab50(void* self, u8 slot) {
    if (D_00481900 == 0) {
        FUN_001c6d78(D_00514A90, slot);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/audio", FUN_002fab50);
#endif

#ifdef NON_MATCHING
void FUN_002fab80(void* self, u8 slot) {
    if (D_00481900 == 0) {
        FUN_001c6fa8(D_00514A90, slot);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/audio", FUN_002fab80);
#endif

u8 FUN_002fabb0(void* self, u8 slot) {
    if (D_00481900 == 0) {
        return FUN_001c7158(D_00514A90, slot);
    }
    return 1;
}

void FUN_002fabe8(void* self, u8 slot) {
    if (D_00481900 == 0) {
        FUN_001c7208(D_00514A90, slot);
    }
}

__asm__(".balign 8\n");
__asm__(
    ".set push\n"
    ".set noat\n"
    ".set noreorder\n"
    ".globl func_002FAC18\n"
    ".type func_002FAC18, @function\n"
    "func_002FAC18:\n"
    ".ent func_002FAC18\n"
    ".word 0x27BD0010\n"
    ".size func_002FAC18, . - func_002FAC18\n"
    ".end func_002FAC18\n"
    ".word 0x00000000\n"
    ".set pop\n"
);

void FUN_002fac20(void* self) {
    FUN_00188f98(D_004E41E0);
}

void FUN_002fac40(void* self, u32 radio) {
    FUN_001890c0(D_004E41E0, radio);
}

void FUN_002fac60(void* self, u8 track) {
    FUN_00188f18(D_004E41E0, track);
}

void FUN_002fac88(void* self, u8 isStartGame) {
    FUN_00189078(D_004E41E0, isStartGame);
}

void* FUN_002facb0(void* self) {
    return FUN_0018bb38(D_004E41E0);
}

u32 FUN_002facd0(void* self, u32 station) {
    return FUN_0018bb50(D_004E41E0, station);
}

void FUN_002facf0(void* self, void* ped, u8 status) {
    FUN_001c2010(D_00514A90, ped, status);
}

void FUN_002fad18(void* self, u8 state) {
    FUN_001c20e8(D_00514A90, state);
}

void FUN_002fad40(void* self, u8 state) {
    D_0051B0C8 = state;
}

s32 FUN_002fad50(void* self) {
    return FUN_001c2028(D_00514A90);
}

s32 FUN_002fad70(void* self) {
    return FUN_001c2030(D_00514A90);
}

s32 FUN_002fad90(void* self) {
    return FUN_001c2050(D_00514A90);
}

s32 FUN_002fadb0(void* self) {
    return FUN_001c20a8(D_00514A90);
}

s32 FUN_002fadd0(void* self) {
    return FUN_001c20d8(D_00514A90);
}

s32 FUN_002fadf0(void* self) {
    return FUN_001c20e0(D_00514A90);
}

void FUN_002fae10(void* self) {
    FUN_00188f80(D_004E41E0);
}

#ifdef NON_MATCHING
s32 FUN_002fae30(void* self, s32 val) {
    return FUN_004431f8(val << 8, 0x134);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/audio", FUN_002fae30);
#endif

#ifdef NON_MATCHING
s8 FUN_002fae60(void* self, s32 val) {
    return (s8)((val * 0x134) >> 8);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/audio", FUN_002fae60);
#endif
}
