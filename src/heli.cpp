#include "common.h"
#include "CAutomobile.h"

extern "C" {
    extern void* D_00491AC0;
    extern s32 D_004CD10C;
    extern void** D_00486518;
    extern s32 D_0048A4B4;
    extern CVector D_007124B0;
    extern f32 D_004CD110;
    extern f32 D_0048A4B8;
    extern s32 D_0048F048;

    void FUN_001337f0(void* self, s32 modelIndex, u8 createdBy, s32 unk);
    void FUN_003e5fa8(void* door);
    void FUN_003e5fd0(void* door, s32 inChrg);
    void FUN_001344d0(void* self, s32 inChrg);
    void FUN_003e6910(void* self);
    void FUN_001345a0(void* self);
    void FUN_00140af0(void* self);
    f32 FUN_0044aa28(f32 a, f32 b);
    void FUN_00347e78(f32 jx, f32 jy, f32 jz, f32 px, f32 py, f32 pz, void* self);
    void FUN_0013a0a0(void* self);
    void FUN_003f0a58(void* self, s32 a, s32 b, void* ped, s32 c);
    s32 FUN_0020c310(void* ped);
    void FUN_0036d5e8(void* self);
    void* FUN_002852a8(s32 pad);
    void FUN_0014ca80(void* self, u8 a);
    s32 FUN_00285460(void* pad);
    void FUN_0033e238(void* a, void* self, void* door, u32 b, s32 c);
    void FUN_00141fe8(void* self);
    void FUN_00394ba0(void* mi, s32 a, void* out, s32 b);
    void FUN_003f1fa8(f32 a, f32 b, void* node, void* pos, s32 c);
    f32 FUN_0044a648(f32 y, f32 x);
    f32 FUN_0044a0e0(f32 a);
    f32 FUN_0044a2d0(f32 a);
    void FUN_003f46a8(void* dm);
    void FUN_003f47b0(void* dm, s32 a, s32 b);
    void FUN_002c01f8(void* a, void* b, s32 c);
    void FUN_00394210(void);
    void FUN_003f4790(void* dm, s32 a, s32 b);
    void FUN_00137e28(void* self, s32 a, s32 b, s32 c);
    void FUN_00137ff8(void* self, s32 a, s32 b, s32 c);
    void FUN_0046fe00(void);
    s32 FUN_00225148(f32 a, s32 b, void* c, s32 d, s32 e);
    void FUN_00219418(void* a, s32 b);
    void* FUN_00219438(void* a);
    void FUN_0018ece8(void* a, void* b, void* c);
    void FUN_002fd838(void);
    void FUN_002fd668(void);
    void FUN_002fd098(void);
    void FUN_003021c0(void* a);
    void FUN_002022f0(void* a, s32 b, s32 c, s32 d);
    s32 FUN_00224fd0(s32 a, void* b, s32 c, s32 d);
    void* FUN_003f3968(void* self, s32 idx);
    void FUN_00300818(void* a, void* self, s16 b, s32 c);
    s32 FUN_0020c320(void* a);
    void FUN_00307550(void* a, void* b);
    void* FUN_0024a430(void);
}

static inline f32 sqrtf_ee(f32 x) {
    f32 res;
    __asm__("sqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

extern "C" {
void FUN_00401c90(void* self);
void FUN_00402d28(void* self);

#ifdef NON_MATCHING
void* FUN_00401b58(void* self, s32 modelIndex, u8 createdBy) {
    FUN_001337f0(self, modelIndex, createdBy, 0);
    u8* p = (u8*)self;
    *(void**)(p + 0x5C) = &D_00491AC0;
    FUN_003e5fa8(p + 0x824);
    u8* mi = (modelIndex < D_004CD10C) ? (u8*)D_00486518[modelIndex] : NULL;
    *(u32*)(p + 0x824) = 0x3D;
    *(u32*)(p + 0x820) = *(u32*)(mi + 0x3C);
    *(s32*)(p + 0x354) = 9;
    *(f32*)(p + 0x840) = 0.0f;
    *(f32*)(p + 0x844) = 0.0f;
    *(f32*)(p + 0x848) = 0.0f;
    *(f32*)(p + 0x84C) = 0.0f;
    *(u32*)(p + 0x820) = *(u32*)(mi + 0x3C);
    FUN_00401c90(self);
    *(u32*)(p + 0x258) = 0;
    *(u64*)(p + 0x850) &= ~1ULL;
    FUN_00402d28(self);
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/heli", FUN_00401b58);
#endif

void FUN_00401c28(void* self, s32 inChrg) {
    u8* p = (u8*)self;
    *(void**)(p + 0x5C) = &D_00491AC0;
    FUN_003e5fd0(p + 0x824, 2);
    FUN_001344d0(self, 0);
    if (inChrg & 1) {
        FUN_003e6910(self);
    }
}

void FUN_00401c90(void* self) {
    *(f32*)((u8*)self + 0x840) = 1.0f;
    FUN_001345a0(self);
}

void FUN_00401cb8(void* self) {
    FUN_00140af0(self);
}

#ifdef NON_MATCHING
void FUN_00401cd8(void* self) {
    u8* p = (u8*)self;
    f32* pf = (f32*)self;
    if (((*(u64*)(p + 0x48) >> 4) & 0x1F) == 0 && D_0048A4B4 != 0) {
        CVector wind = D_007124B0;
        f32 fDamp = wind.x;
        f32 fSideDamp = 0.5f;
        f32 fDotRight = pf[0] * pf[0x1C] + pf[1] * pf[0x1D] + pf[2] * pf[0x1E];
        f32 fDotUp = pf[4] * pf[0x1C] + pf[5] * pf[0x1D] + pf[6] * pf[0x1E];
        u8* flyingHandling = *(u8**)(p + 0x820);
        if (pf[0x19C] == 1.0f && pf[0x19E] == 1.0f) {
            fSideDamp = 0.995f;
            if ((pf[0x19D] >= 1.0f && pf[0x19F] >= 1.0f) || pf[6] <= 0.0f) {
                fDamp = 0.995f;
            } else {
                f32 diff = __builtin_fabsf(*(f32*)(flyingHandling + 0x28) - pf[6]) * 0.25f;
                if (diff >= 0.07f) {
                    diff = 0.07f;
                }
                fDamp = D_007124B0.x - diff;
            }
        } else if (pf[0x1A5] == 1.0f && pf[0x1A7] == 1.0f) {
            fSideDamp = 0.995f;
            if (pf[6] < 0.0f) {
                f32 diff = __builtin_fabsf(*(f32*)(flyingHandling + 0x2C) - pf[6]) * 0.3f;
                if (diff >= 0.1f) {
                    diff = 0.1f;
                }
                fDamp = D_007124B0.x * (diff + 0.9f);
            }
        }
        f32 fVert = wind.y * (1.0f / (fDotUp * 1.0f * fDotUp + 1.0f));
        f32 fSidePow = FUN_0044aa28(fDamp * (1.0f / (fSideDamp * fDotRight * fDotRight + 1.0f)), D_004CD110);
        f32 fVertPow = FUN_0044aa28(fVert, D_004CD110);
        f32 dUp = fDotUp * fVertPow - fDotUp;
        f32 dRight = fDotRight * fSidePow - fDotRight;
        f32 mass = pf[0x35];
        f32 cx = pf[0x30], cy = pf[0x31], cz = pf[0x32];
        FUN_00347e78(
            mass * dUp * -pf[8], mass * dUp * -pf[9], mass * dUp * -pf[10],
            pf[0] + pf[0] * cx + pf[4] * cy + pf[8] * cz,
            pf[1] + pf[1] * cx + pf[5] * cy + pf[9] * cz,
            pf[2] + pf[2] * cx + pf[6] * cy + pf[10] * cz,
            self
        );
        mass = pf[0x35];
        cx = pf[0x30];
        FUN_00347e78(
            mass * dRight * pf[8], mass * dRight * pf[9], mass * dRight * pf[10],
            pf[4] + pf[0] * cx + pf[4] * cy + pf[8] * cz,
            pf[5] + pf[1] * cx + pf[5] * cy + pf[9] * cz,
            pf[6] + pf[2] * cx + pf[6] * cy + pf[10] * cz,
            self
        );
    }
    FUN_0013a0a0(self);
    if (pf[10] < 0.0f && *(void**)(p + 0x384) != NULL) {
        FUN_003f0a58(self, 0x2F, 0, *(void**)(p + 0x384), 0);
    }
}
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/heli", FUN_00401cd8);
#endif

#ifdef NON_MATCHING
s32 FUN_004022d8(void* self) {
    u8* p = (u8*)self;
    f32* pf = (f32*)self;
    *(u64*)(p + 0x218) &= ~0x10000ULL;
    *(u64*)(p + 0x218) &= ~0x20000ULL;
    u8* handling = *(u8**)(p + 0x160);
    pf[0x30] = *(f32*)(handling + 0xA0);
    pf[0x31] = *(f32*)(handling + 0xA4);
    pf[0x32] = *(f32*)(handling + 0xA8);
    pf[0x33] = *(f32*)(handling + 0xAC);
    void* driver = *(void**)(p + 0x384);
    if (driver == NULL) {
        return 0;
    }
    if (FUN_0020c310(driver) == 0) {
        return 0;
    }
    FUN_0036d5e8(self);
    if (*(void**)(p + 0x384) != NULL && FUN_0020c310(*(void**)(p + 0x384)) != 0) {
        ((void(*)(void*, u8))(*(void***)(p + 0x5C))[0x7C / 4])(self, *(u8*)(*(u8**)(p + 0x384) + 0x550));
        FUN_002852a8(0);
    }
    f32 fUpSpeed = pf[0x1C] * pf[0] + pf[0x1D] * pf[1] + pf[0x1E] * pf[2];
    f32 fThrust = *(f32*)(p + 0x834);
    f32* flyingHandling = *(f32**)(p + 0x820);
    if (fThrust < 0.0f && fUpSpeed < flyingHandling[2]) {
        f32 force;
        if (*(u8*)(p + 0x7FC) == 0) {
            force = fThrust * pf[0x35] * D_0048A4B8;
        } else if (*(f32*)(p + 0x260) == 0.0f && (*(u64*)(p + 0x260) & 0x200000000000ULL) == 0) {
            f32 speedSq = pf[0x50] * pf[0x50] + pf[0x51] * pf[0x51] + pf[0x52] * pf[0x52];
            if (speedSq > 0.1f) {
                speedSq = 0.1f;
            }
            force = fThrust * pf[0x35] * flyingHandling[3] * speedSq;
        } else {
            force = 0.0f;
        }
        f32 j = -force * D_004CD110;
        FUN_00347e78(
            j * pf[8], j * pf[9], j * pf[10],
            pf[0x30] + pf[4], pf[0x31] + pf[5], pf[0x32] + pf[6],
            self
        );
    } else if (fThrust > 0.0f && fUpSpeed > -flyingHandling[0]) {
        f32 force = 0.0f;
        if (*(u8*)(p + 0x7FC) == 0) {
            force = fThrust * pf[0x35] * D_0048A4B8;
        } else if (*(f32*)(p + 0x260) > 0.0f) {
            f32 speedSq = pf[0x50] * pf[0x50] + pf[0x51] * pf[0x51] + pf[0x52] * pf[0x52];
            if (speedSq > 0.1f) {
                speedSq = 0.1f;
            }
            force = fThrust * pf[0x35] * flyingHandling[1] * speedSq;
        }
        f32 j = -force * D_004CD110;
        FUN_00347e78(
            j * pf[8], j * pf[9], j * pf[10],
            pf[0x30] + pf[4], pf[0x31] + pf[5], pf[0x32] + pf[6],
            self
        );
    }
    flyingHandling = *(f32**)(p + 0x820);
    f32 fDamp = FUN_0044aa28(flyingHandling[6], D_004CD110);
    pf[0x20B] = fDamp * pf[0x20B] - (1.0f - fDamp) * ((flyingHandling[5] * pf[0x96]) / (*(f32*)(*(u8**)(p + 0x160) + 0x68) * 0.017453294f));
    ((void(*)(void*))(*(void***)(p + 0x5C))[0xF4 / 4])(self);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/heli", FUN_004022d8);
#endif

#ifdef NON_MATCHING
void FUN_004026e8(void* self, u8 padNum) {
    FUN_0014ca80(self, padNum);
    s32 input = FUN_00285460(FUN_002852a8(padNum));
    u8* p = (u8*)self;
    f32 hi = 1.0f;
    f32 val = *(f32*)(p + 0x834) + ((f32)(-input) * 0.0078125f - *(f32*)(p + 0x834)) * (D_004CD110 * 0.2f);
    *(f32*)(p + 0x834) = hi <? (-1.0f >? val);
    u8* pad = (u8*)FUN_002852a8(padNum);
    if (*(u16*)(pad + 0x96) != 0) {
        *(f32*)(p + 0x834) = 0.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/heli", FUN_004026e8);
#endif

void FUN_004027a0(void* self, void* a1) {
    u8* p = (u8*)self;
    if ((*(u64*)(p + 0x48) & 0x40000000000ULL) == 0) {
        FUN_0033e238(a1, self, p + 0x824, *(u32*)(p + 0x820), 0);
    }
}

#ifdef NON_MATCHING
void FUN_004027e8(void* self) {
    u8* p = (u8*)self;
    FUN_00141fe8(self);
    s16 miIdx = *(s16*)(p + 0x56);
    void* mi = (miIdx < D_004CD10C) ? D_00486518[miIdx] : NULL;
    CVectorPad pos1;
    FUN_00394ba0(mi, 1, &pos1, 0);
    CVectorPad pos2 = pos1;
    FUN_003f1fa8(*(f32*)(p + 0x6F0), *(f32*)(p + 0x6F8), *(void**)(p + 0x534), &pos2, 0);
    FUN_00394ba0(mi, 0, &pos1, 0);

    u8* node = *(u8**)(p + 0x530);
    if (node != NULL) {
        f32 angle = 0.0f;
        f32 px = *(f32*)(node + 0x40);
        f32 py = *(f32*)(node + 0x44);
        f32 pz = *(f32*)(node + 0x48);
        if (*(f32*)(p + 0x6EC) - pos1.z != 0.0f || __builtin_fabsf(pos1.x) != 0.0f) {
            angle = FUN_0044a648(*(f32*)(p + 0x6EC) - pos1.z, __builtin_fabsf(pos1.x));
        }
        f32 c = FUN_0044a0e0(angle);
        f32 s = FUN_0044a2d0(angle);
        CMatrix* mat = (CMatrix*)(node + 0x10);
        if (mat != NULL) {
            mat->right.x = c;
            mat->right.y = 0.0f;
            mat->right.z = -s;
            mat->up.x = 0.0f;
            mat->up.y = 1.0f;
            mat->up.z = 0.0f;
            mat->at.x = s;
            mat->at.y = 0.0f;
            mat->at.z = c;
            mat->pos.x = px + 0.0f;
            mat->pos.y = py + 0.0f;
            mat->pos.z = pz + 0.0f;
        }
    }

    node = *(u8**)(p + 0x52C);
    if (node != NULL) {
        f32 angle = -0.0f;
        f32 px = *(f32*)(node + 0x40);
        f32 py = *(f32*)(node + 0x44);
        f32 pz = *(f32*)(node + 0x48);
        if (*(f32*)(p + 0x6F4) - pos1.z != 0.0f || __builtin_fabsf(pos1.x) != 0.0f) {
            angle = -FUN_0044a648(*(f32*)(p + 0x6F4) - pos1.z, __builtin_fabsf(pos1.x));
        }
        f32 c = FUN_0044a0e0(angle);
        f32 s = FUN_0044a2d0(angle);
        CMatrix* mat = (CMatrix*)(node + 0x10);
        if (mat != NULL) {
            mat->right.x = c;
            mat->right.y = 0.0f;
            mat->right.z = -s;
            mat->up.x = 0.0f;
            mat->up.y = 1.0f;
            mat->up.z = 0.0f;
            mat->at.x = s;
            mat->at.y = 0.0f;
            mat->at.z = c;
            mat->pos.x = px + 0.0f;
            mat->pos.y = py + 0.0f;
            mat->pos.z = pz + 0.0f;
        }
    }
}
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/heli", FUN_004027e8);
#endif

void FUN_00402d28(void* self) {
    u8* p = (u8*)self;
    u8* dm = p + 0x3B0;
    FUN_003f46a8(dm);
    FUN_003f47b0(dm, 2, 3);
    FUN_003f47b0(dm, 3, 3);
    FUN_003f47b0(dm, 4, 3);
    FUN_003f47b0(dm, 5, 3);
    *(u64*)(p + 0x260) &= ~0x0200000000000000ULL;
    FUN_002c01f8(*(void**)(p + 0x50), (void*)FUN_00394210, 2);
    FUN_003f4790(dm, 0, 0);
    FUN_003f4790(dm, 1, 0);
    FUN_003f4790(dm, 2, 0);
    FUN_003f4790(dm, 3, 0);
}

void FUN_00402e18(void* self) {
    u8* p = (u8*)self;
    if (*(s32*)(p + 0x524) != 0) {
        FUN_00137e28(self, 0xD, 5, 0);
    }
    if (*(s32*)(p + 0x528) != 0) {
        FUN_00137ff8(self, 0xE, 0, 0);
    }
}

#ifdef NON_MATCHING
void FUN_00402e70(void* self, void* ped, s32 door) {
    u8* p = (u8*)self;
    u8* pedPtr = (u8*)ped;
    void* targetPed = NULL;

    if (((*(u64*)(p + 0x48) >> 4) & 0x1F) == 4) {
        if (*(u16*)(pedPtr + 0x8F2) == 0x14) {
            if (D_0048F048 == 0) {
                FUN_0046fe00();
            }
            s32 task = FUN_00225148(6.0f, D_0048F048, *(void**)(pedPtr + 0x50), *(s32*)(p + 0x824), 0xC4);
            FUN_00219418(ped, task);
            FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd838, ped);
        } else {
            if (*(f32*)(p + 0x08) < 0.5f && *(f32*)(p + 0x08) > -0.5f && *(f32*)(p + 0x28) > 0.0f) {
                if (door == 2 || door == 4) {
                    if (D_0048F048 == 0) {
                        FUN_0046fe00();
                    }
                    s32 task = FUN_00224fd0(D_0048F048, *(void**)(pedPtr + 0x50), *(s32*)(p + 0x824), 0xC2);
                    FUN_00219418(ped, task);
                } else {
                    if (D_0048F048 == 0) {
                        FUN_0046fe00();
                    }
                    s32 task = FUN_00224fd0(D_0048F048, *(void**)(pedPtr + 0x50), *(s32*)(p + 0x824), 0xC3);
                    FUN_00219418(ped, task);
                }
                FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd838, ped);
            } else {
                s32 anim;
                if (door == 2 || door == 4) {
                    if (D_0048F048 == 0) {
                        FUN_0046fe00();
                    }
                    anim = (*(f32*)(p + 0x08) > 0.0f) ? 0x72 : 0x74;
                } else {
                    if (D_0048F048 == 0) {
                        FUN_0046fe00();
                    }
                    anim = (*(f32*)(p + 0x08) < 0.0f) ? 0x73 : 0x75;
                }
                s32 task = FUN_00224fd0(D_0048F048, *(void**)(pedPtr + 0x50), 0, anim);
                FUN_00219418(ped, task);
                FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd098, ped);
            }
        }
    } else if (*(u16*)(pedPtr + 0x8F2) == 0x14) {
        u8* driver = *(u8**)(p + 0x384);
        if (driver == NULL) {
            if (D_0048F048 == 0) {
                FUN_0046fe00();
            }
            s32 task = FUN_00225148(6.0f, D_0048F048, *(void**)(pedPtr + 0x50), *(s32*)(p + 0x824), 0xC4);
            FUN_00219418(ped, task);
            FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd838, ped);
        } else if (*(s32*)(driver + 0x8C4) == 0x37 && (*(u64*)(driver + 0x1C8) & 0x4000000000000ULL) == 0) {
            if (D_0048F048 == 0) {
                FUN_0046fe00();
            }
            s32 task = FUN_00225148(6.0f, D_0048F048, *(void**)(pedPtr + 0x50), *(s32*)(p + 0x824), 0xC4);
            *(s32*)(pedPtr + 0x30C) = task;
            FUN_0018ece8((void*)task, (void*)FUN_002fd838, ped);
            targetPed = *(void**)(p + 0x384);
        } else {
            FUN_003021c0(ped);
        }
    } else if (door == 2 || door == 3) {
        u8* driver = *(u8**)(p + 0x384);
        if (driver == NULL) {
            if (D_0048F048 == 0) {
                FUN_0046fe00();
            }
            s32 task = FUN_00224fd0(D_0048F048, *(void**)(pedPtr + 0x50), *(s32*)(p + 0x824), (door == 2) ? 0xC2 : 0xC3);
            FUN_00219418(ped, task);
            FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd838, ped);
        } else if (sqrtf_ee(*(f32*)(p + 0x140) * *(f32*)(p + 0x140) + *(f32*)(p + 0x144) * *(f32*)(p + 0x144) + *(f32*)(p + 0x148) * *(f32*)(p + 0x148)) > 0.2f) {
            FUN_003021c0(ped);
            s32 ev = (*(u16*)(pedPtr + 0x8F2) == 10 || *(u16*)(pedPtr + 0x8F2) == 11) ? 0x1F : 0x1D;
            FUN_002022f0(ped, 1000, ev, 0);
            return;
        } else if (*(s32*)(driver + 0x8C4) == 0x37 && (*(u64*)(driver + 0x1C8) & 0x4000000000000ULL) == 0) {
            if (D_0048F048 == 0) {
                FUN_0046fe00();
            }
            s32 task = FUN_00224fd0(D_0048F048, *(void**)(pedPtr + 0x50), 0, (door == 2) ? 0x76 : 0x77);
            FUN_00219418(ped, task);
            FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd668, ped);
            targetPed = *(void**)(p + 0x384);
            *(s8*)(p + 0x26C) = -1;
        } else {
            FUN_003021c0(ped);
        }
    } else {
        u8* pass = (u8*)FUN_003f3968(self, 0);
        if (pass == NULL) {
            if (D_0048F048 == 0) {
                FUN_0046fe00();
            }
            s32 task = FUN_00224fd0(D_0048F048, *(void**)(pedPtr + 0x50), *(s32*)(p + 0x824), (door == 4) ? 0xC2 : 0xC3);
            FUN_00219418(ped, task);
            FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd838, ped);
        } else if (sqrtf_ee(*(f32*)(p + 0x140) * *(f32*)(p + 0x140) + *(f32*)(p + 0x144) * *(f32*)(p + 0x144) + *(f32*)(p + 0x148) * *(f32*)(p + 0x148)) > 0.2f) {
            FUN_003021c0(ped);
            s32 ev = (*(u16*)(pedPtr + 0x8F2) == 10 || *(u16*)(pedPtr + 0x8F2) == 11) ? 0x1F : 0x1D;
            FUN_002022f0(ped, 1000, ev, 0);
            return;
        } else if (*(s32*)(pass + 0x8C4) == 0x37 && (*(u64*)(pass + 0x1C8) & 0x4000000000000ULL) == 0) {
            if (D_0048F048 == 0) {
                FUN_0046fe00();
            }
            s32 task = FUN_00224fd0(D_0048F048, *(void**)(pedPtr + 0x50), 0, (door == 4) ? 0x76 : 0x77);
            FUN_00219418(ped, task);
            FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd668, ped);
            targetPed = FUN_003f3968(self, 0);
            *(s8*)(p + 0x26C) = -1;
        } else {
            FUN_003021c0(ped);
        }
    }

    if (targetPed != NULL) {
        FUN_00300818(targetPed, self, *(u16*)(pedPtr + 0x8F2), 0);
        if (FUN_0020c320(targetPed) != 0) {
            FUN_00307550(targetPed, ped);
        }
        if (*(s32*)(pedPtr + 0x550) == 6 && targetPed == FUN_0024a430() && *(s32*)(p + 0x354) == 6) {
            *(s32*)(pedPtr + 0x91C) = 1;
        }
        if (targetPed == *(void**)(p + 0x384) && FUN_003f3968(self, 0) != NULL) {
            FUN_00300818(FUN_003f3968(self, 0), self, 0xB, 0);
        }
    }
}
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/heli", FUN_00402e70);
#endif

#ifdef NON_MATCHING
void FUN_00403640(void* self, void* ped) {
    u8* p = (u8*)self;
    u8* pedPtr = (u8*)ped;
    s32 doorNode = *(u16*)(pedPtr + 0x8F2);
    if (doorNode == 10 || doorNode == 11) {
        if (D_0048F048 == 0) {
            FUN_0046fe00();
        }
        s32 task = FUN_00224fd0(D_0048F048, *(void**)(pedPtr + 0x50), *(s32*)(p + 0x824), 0xC2);
        FUN_00219418(ped, task);
    } else {
        if (D_0048F048 == 0) {
            FUN_0046fe00();
        }
        s32 task = FUN_00224fd0(D_0048F048, *(void**)(pedPtr + 0x50), *(s32*)(p + 0x824), 0xC3);
        FUN_00219418(ped, task);
    }
    FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd838, ped);
    *(s8*)(p + 0x26C) = -1;
    *(u64*)(p + 0x260) |= 0x1000000000000000ULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/heli", FUN_00403640);
#endif
}
