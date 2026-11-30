#include "common.h"

extern "C" {

extern u32 D_004CD104;
extern f32 D_004CD110;
extern u8 D_004CD124;
extern u8 D_004CD128;
extern u32 D_004CD16C;
extern u32 D_004CD358;
extern s32 D_004CD360;
extern f32 D_004CD364;
extern s32 D_004CD368;
extern f32 D_004CD36C;
extern s32 D_004CD370;
extern f32 D_004CD374;
extern f32 D_004CD378;
extern f32 D_004CD37C;
extern f32 D_004CD380;
extern f32 D_004CD384;
extern f32 D_004CD388;
extern f32 D_004CD38C;
extern f32 D_004CD390;
extern s32 D_004CD394;
extern s32 D_004CD398;
extern u16 D_00486468;
extern u32* D_00486518;
extern u32 D_004873F8;
extern u32 D_004873FC;
extern u32 D_00487490;
extern u32 D_00489F7C;
extern u8* D_0048A2A0;
extern s32 D_0048A9A4;
extern u8* D_0048F374;
extern u8 D_004ADE18[];
extern u8 D_004ADE20[];
extern u8 D_004E4910[];
extern f32 D_0050BFD0;
extern f32 D_0050BFD4;
extern f32 D_0050BFD8;
extern u32 D_0050BFDC;
extern s32 D_0050BFE0;
extern u8 D_0051D7D0[];
extern u8 D_006F44D0[];

void FUN_00181b78(void);
void FUN_001908c0(void*, void*, void*, void*, s32, s32, s32, s32);
void FUN_001943b8(void);
void FUN_00198c78(s32);
void FUN_00198d20(f32, void*);
void FUN_00199a20(void);
void FUN_00214ac0(void*);
void FUN_00219cb8(void*, s32);
s32 FUN_00219d50(void*);
void FUN_00238038(void*);
void FUN_00247258(void*);
void FUN_00261280(void*);
s32 FUN_00268880(f32, u32, void*, s32, s32, s32, s32, s32, s32);
void FUN_002749b8(void*);
void FUN_00285230(void);
u8* FUN_002852a8(s32);
s32 FUN_002860b0(void*);
s32 FUN_00286100(void*);
void FUN_002a9e20(void);
void* FUN_002bd148(s32);
void FUN_002be9f8(f32, void*, void*);
void FUN_002e3448(f32, void*);
void FUN_002f4960(void);
void FUN_002f4d30(void);
void FUN_003017e0(void*, void*, s16, s32);
void FUN_003021c0(void);
void FUN_00302430(void*);
s32 FUN_00303f38(void*, void*, void*);
s32 FUN_00304438(void*, void*, void*);
void FUN_0030a700(void*);
s32 FUN_0030c984(f32);
void FUN_00318f20(void);
s16* FUN_0031da80(void*, s32);
void FUN_003606c8(void);
f32 FUN_00369178(f32);
void FUN_00376d90(f32, void*, s32);
void FUN_00378dd8(void*);
void FUN_0037c0e8(void*);
void FUN_0037c3f8(void*, s32, s32, s32);
void* FUN_0038e9f8(void*, void*, void*);
void FUN_003af508(void*, s32, s32);
void FUN_003bb670(void*, s32, ...);
void FUN_003bc778(void);
s32 FUN_003e6938(void*);
s32 FUN_003e9930(void*, ...);
s32 FUN_003f3968(void*, s32);
s32 FUN_003f39f0(void);
void FUN_003f4828(void*, s32);
void* FUN_003fb1a8(void*, void*);
void* FUN_003fb340(void*);
s32 FUN_0040d420(void);
s32 FUN_0040d438(void);
f32 FUN_0044a648(f32, f32);
void FUN_00470cf8(void);
u8* FUN_00472698(s32, s32);
u8* FUN_0047eee8(void*);

struct CVectorPad {
    f32 x, y, z, w;
};

void* FUN_0024a2d0(void);
void* FUN_0024a430(void);
CVectorPad FUN_0024a0d8(u8** p);
void FUN_0024a8c0(u8** p, s32 veh);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (trailing alignment nop before INCLUDE_ASM)
void FUN_002472b0(u32* p) {
    u8* remote = (u8*)p[0x1C];
    p[0] = 0;
    p[1] = 0;
    if (remote != NULL) {
        *(u64*)(remote + 0x260) &= ~0x8000000000000000ULL;
        p[0x1C] = 0;
    }
    p[0x30] = 0;
    *(f32*)(p + 0x52) = 1.0f;
    p[0x2F] = 0;
    *(u8*)(p + 0x38) = 0;
    p[0x39] = 0;
    *(u8*)(p + 0x57) = 0;
    *(u16*)(p + 0x51) = 0;
    p[0x3A] = 0;
    p[0x3B] = 0;
    p[0x3C] = 0;
    *(u8*)(p + 0x33) = 0;
    p[0x32] = 0;
    p[0x3E] = 0;
    p[0x3F] = 0;
    p[0x34] = 0;
    p[0x35] = 0;
    p[0x36] = 0;
    p[0x37] = 0;
    p[0x40] = 0;
    p[0x42] = 0;
    p[0x41] = 0;
    p[0x43] = 0;
    p[0x44] = 0;
    p[0x45] = 0;
    p[0x46] = 0;
    p[0x47] = 0;
    p[0x48] = 0;
    p[0x49] = 0;
    p[0x4A] = 0;
    p[0x4B] = 0;
    p[0x4C] = 0;
    p[0x4D] = 0;
    p[0x4E] = 0;
    p[0x4F] = 0;
    *(u8*)(p + 0x5D) = 100;
    p[0x60] = 1;
    *(u16*)((u8*)p + 0x186) = 0x14;
    p[0x58] = 0;
    p[0x50] = 0;
    p[0x5A] = 0;
    p[0x5B] = 0;
    p[0x5C] = 0;
    *(u8*)((u8*)p + 0x175) = 100;
    p[0x59] = 0;
    p[0x5E] = 0;
    p[0x5F] = 0;
    p[0x53] = 0;
    p[0x54] = 0;
    p[0x55] = 0;
    p[0x56] = 0;
    *(u8*)(p + 0x61) = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_002472b0);
#endif

INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_002473c0);

INCLUDE_ASM("asm/nonmatchings/playerinfo", func_00248D24);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (branch/scheduling diff only)
s32 FUN_00248d28(u8* p) {
    if (*(s32*)(p + 4) == 0) {
        return *(s32*)(p + 0xE8) != 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_00248d28);
#endif

INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_00248d48);

INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_00249080);

INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_002493b0);

INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_002496b8);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling diff only)
void FUN_00249f38(f32 dist, void* p, u8* ped, u8* player, f32* bestScore, u8** bestPed) {
    f32 heading = FUN_0044a648(*(f32*)(player + 0x14), *(f32*)(player + 0x10));
    if (heading < 0.0f) {
        heading += 6.2831855f;
    }
    f32 angle = FUN_0044a648(*(f32*)(ped + 0x34) - *(f32*)(player + 0x34), *(f32*)(ped + 0x30) - *(f32*)(player + 0x30));
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    f32 diff = FUN_00369178(heading - angle);
    f32 score = (10.0f - dist) * (1.0f - fabsf(diff) * 0.15915494f);
    if (*bestScore < score) {
        *bestScore = score;
        *bestPed = ped;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_00249f38);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (CVectorPad lwc1/swc1 vs ldl/ldr diff)
CVectorPad FUN_0024a060(u8** p) {
    u8* ent = *p;
    if (FUN_00219d50(ent) != 0) {
        u8* veh = *(u8**)(ent + 0x480);
        if (veh != NULL) {
            return *(CVectorPad*)(veh + 0x140);
        }
    }
    return *(CVectorPad*)(*p + 0x140);
}

CVectorPad FUN_0024a0d8(u8** p) {
    u8* ent = *p;
    if (FUN_00219d50(ent) != 0) {
        u8* veh = *(u8**)(ent + 0x480);
        if (veh != NULL) {
            return *(CVectorPad*)(veh + 0x30);
        }
    }
    return *(CVectorPad*)(*p + 0x30);
}

CVectorPad FUN_0024a150(void) {
    if (FUN_00219d50(*(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190)) != 0) {
        u8* veh = *(u8**)(*(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190) + 0x480);
        if (veh != NULL) {
            return *(CVectorPad*)(veh + 0x30);
        }
    }
    return *(CVectorPad*)(*(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190) + 0x30);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_0024a060);
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_0024a0d8);
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_0024a150);
#endif

void* FUN_0024a238(void) {
    if (FUN_00219d50(*(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190)) != 0) {
        u8* veh = *(u8**)(*(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190) + 0x480);
        if (veh != NULL) {
            return veh + 0x140;
        }
    }
    return *(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190) + 0x140;
}

void* FUN_0024a2d0(void) {
    u8* ped = *(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190);
    if (ped == NULL) {
        return NULL;
    }
    if (FUN_00219d50(ped) == 0) {
        return NULL;
    }
    return *(void**)(*(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190) + 0x480);
}

void* FUN_0024a350(void) {
    if (FUN_00219d50(*(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190)) != 0) {
        u8* veh = *(u8**)(*(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190) + 0x480);
        if (veh != NULL) {
            return veh;
        }
    }
    return *(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (trailing alignment nop before INCLUDE_ASM)
void* FUN_0024a3e0(void) {
    if (FUN_0024a2d0() != NULL && *(s32*)((u8*)FUN_0024a2d0() + 0x354) == 3) {
        return FUN_0024a2d0();
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_0024a3e0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (trailing alignment nop before INCLUDE_ASM)
void* FUN_0024a430(void) {
    return *(void**)(D_004E4910 + (u32)D_004CD128 * 0x190);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_0024a430);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_0024a458(s32 idx) {
    u8* ent;
    if (D_0048A9A4 != 0) {
        ent = D_006F44D0;
    } else {
        u8* p = D_004E4910 + idx * 0x190;
        ent = *(u8**)(p + 4);
        if (ent == NULL) {
            if (FUN_0024a2d0() != NULL) {
                ent = (u8*)FUN_0024a2d0();
            } else {
                ent = *(u8**)p;
            }
        }
    }
    return ent + 0x30;
}

void* FUN_0024a4d0(void) {
    u8* ent;
    if (D_0048A9A4 != 0) {
        ent = D_006F44D0;
    } else {
        u8* p = D_004E4910 + (u32)D_004CD128 * 0x190;
        ent = *(u8**)(p + 4);
        if (ent == NULL) {
            if (FUN_0024a2d0() != NULL) {
                ent = (u8*)FUN_0024a2d0();
            } else {
                ent = *(u8**)p;
            }
        }
    }
    return ent + 0x30;
}

f32 FUN_0024a568(void) {
    u8* p = D_004E4910 + (u32)D_004CD128 * 0x190;
    u8* ent = *(u8**)(p + 4);
    if (ent == NULL) {
        if (FUN_0024a2d0() != NULL) {
            ent = (u8*)FUN_0024a2d0();
        } else {
            ent = *(u8**)p;
        }
    }
    f32 x = *(f32*)(ent + 0x10);
    f32 y = *(f32*)(ent + 0x14);
    if (-x == 0.0f && y == 0.0f) {
        return 0.0f;
    }
    return FUN_0044a648(y, -x);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_0024a458);
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_0024a4d0);
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_0024a568);
#endif

s32 FUN_0024a650(u8* p) {
    return *(u8*)(p + 0xE0) == 1;
}

s32 FUN_0024a660(u8* p) {
    return *(u8*)(p + 0xE0) == 2;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling diff only)
void FUN_0024a670(u8* p) {
    if (*(u8*)(p + 0xE0) == 0) {
        if (D_0048F374 == NULL) {
            FUN_00470cf8();
        }
        u16* scriptVar = (u16*)FUN_0031da80(D_0048F374, 0);
        if (*scriptVar == 0) {
            *(u8*)(p + 0xE0) = 1;
            *(u32*)(p + 0xE4) = D_004CD104;
            FUN_002a9e20();
            if (D_0048A2A0 == NULL) {
                D_0048A2A0 = (u8*)FUN_003fb340(FUN_002bd148(5000));
            }
            void* msg = FUN_003fb1a8(D_0048A2A0, D_004ADE18);
            FUN_003af508(msg, 4000, 2);
            D_004CD394++;
            u8* ped = (u8*)FUN_0024a430();
            if (ped != NULL) {
                *(u64*)(ped + 0x1D0) &= ~0x0000040000000001ULL;
            }
        }
    }
}

void FUN_0024a770(u8* p) {
    if (*(u8*)(p + 0xE0) == 0) {
        if (D_0048F374 == NULL) {
            FUN_00470cf8();
        }
        u16* scriptVar = (u16*)FUN_0031da80(D_0048F374, 0);
        if (*scriptVar == 0) {
            *(u8*)(p + 0xE0) = 2;
            *(u8*)(p + 0x184) = 0;
            *(u32*)(p + 0xE4) = D_004CD104;
            FUN_002a9e20();
            if (D_0048A2A0 == NULL) {
                D_0048A2A0 = (u8*)FUN_003fb340(FUN_002bd148(5000));
            }
            void* msg = FUN_003fb1a8(D_0048A2A0, D_004ADE20);
            FUN_00318f20();
            FUN_003af508(msg, 5000, 2);
            D_004CD398++;
            u8* ped = (u8*)FUN_0024a430();
            if (ped != NULL) {
                *(u64*)(ped + 0x1D0) &= ~0x0000040000000001ULL;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_0024a670);
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_0024a770);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (trailing alignment nop before INCLUDE_ASM)
void FUN_0024a880(u8* p) {
    if (*(u8*)(p + 0xE0) == 0) {
        *(u8*)(p + 0xE0) = 3;
        *(u32*)(p + 0xE4) = D_004CD104;
        FUN_002a9e20();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_0024a880);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling & trailing alignment nop diff)
void FUN_0024a8c0(u8** p, s32 veh) {
    u8* ped = *p;
    if (veh == 0 || veh == *(s32*)(ped + 0x480)) {
        if (*(s32*)(ped + 0x8C4) == 0x3B || *(s32*)(ped + 0x8C4) == 0x3D) {
            FUN_003021c0();
            ped = *p;
        }
    }
    if (*(s32*)(ped + 0x8A4) == 0x11 || *(s32*)(ped + 0x8A4) == 0x12) {
        FUN_003bc778();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_0024a8c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling & trailing alignment nop diff)
void FUN_0024a940(u8** p, s32 on) {
    u8* ped = *p;
    if (on == 0) {
        *(u64*)(ped + 0x918) &= ~0x0002000000000000ULL;
        u8* pad = FUN_002852a8(0);
        *(u16*)(pad + 0x96) &= ~0x20;
        *(u64*)(*p + 0x48) &= ~0x40000000ULL;
        *(u64*)(*p + 0x48) &= ~0x04000000ULL;
        *(u64*)(*p + 0x48) &= ~0x08000000ULL;
        *(u64*)(*p + 0x48) &= ~0x00040000ULL;
        *(u64*)(*p + 0x48) &= ~0x10000000ULL;
        *(u64*)(*p + 0x48) &= ~0x20000000ULL;
        *(u64*)(*p + 0xCC8) = (*(u64*)(*p + 0xCC8) & ~0x0000100000000000ULL) | 0x0000100000000000ULL;
        FUN_00198c78(1);
    } else {
        *(u64*)(ped + 0x918) |= 0x0002000000000000ULL;
        FUN_00199a20();
        u8* pad = FUN_002852a8(0);
        *(u16*)(pad + 0x96) |= 0x20;
        FUN_00285230();
        *(u64*)(*p + 0x48) |= 0x40000000ULL;
        *(u64*)(*p + 0x48) |= 0x04000000ULL;
        *(u64*)(*p + 0x48) |= 0x08000000ULL;
        *(u64*)(*p + 0x48) |= 0x00040000ULL;
        *(u64*)(*p + 0x48) |= 0x10000000ULL;
        *(u64*)(*p + 0x48) |= 0x20000000ULL;
        *(u64*)(*p + 0xCC8) &= ~0x0000100000000000ULL;
        FUN_00238038(*p);
        FUN_0024a8c0(p, 0);
        CVectorPad pos = FUN_0024a0d8(p);
        FUN_002be9f8(2000.0f, D_0051D7D0, &pos);
        pos = FUN_0024a0d8(p);
        FUN_002e3448(2000.0f, &pos);
        FUN_00181b78();
        FUN_00198c78(0);
        pos = FUN_0024a0d8(p);
        FUN_00198d20(2000.0f, &pos);
    }
}

void FUN_0024abc0(u8* p, u8* attacker) {
    u8* veh = *(u8**)(p + 4);
    if (veh != NULL && (*(u64*)(veh + 0x48) & 0x100000000ULL) == 0) {
        FUN_002749b8(attacker);
        if (attacker != NULL) {
            void* vt = *(void**)(*(u8**)(p + 4) + 0x5C);
            typedef void (*Fn)(void*, void*, s32);
            ((Fn)(*(void**)((u8*)vt + 0xA8)))(*(void**)(p + 4), FUN_0024a430(), 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_0024a940);
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_0024abc0);
#endif

INCLUDE_ASM("asm/nonmatchings/playerinfo", func_0024AC40);

} // extern "C"
