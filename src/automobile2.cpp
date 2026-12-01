#include "common.h"

extern "C" {
    void* FUN_00473108(void* pool, s32 size);
    void FUN_004731a8(void* pool, void* ptr);
    s32 FUN_002a6740(void* mgr, u16 id, void* pos, s32 unk);
    void FUN_002a66d0(void* mgr, u16 id, void* pos, s32 unk);
    void FUN_002fa740(void* mgr, void* obj);
    s32 FUN_00156800(f32 dt, void* particle);
    u32 FUN_0018ec88(void* particle, s32 unk);
    void FUN_00401ad8(void* list, void* cb, void* data);
    s32 FUN_0019b320(void* unk);
    void FUN_001b4688(void* frame);
    s32 FUN_00281300(s32 col);
    void FUN_00280f98(f32 val, s32 col);
    void FUN_00473238(f32 x, f32 y, f32 z, f32 w, void* out);
    s32 FUN_002805f0(f32 t, s32 col, f32* pos, void* quat);
    f32 FUN_00405140(void* q1, void* q2);
    void FUN_004050f0(void* q1, void* q2);
    void FUN_004050a8(void* q1, void* q2);
    void FUN_00405010(void* q);
    void FUN_00404d70(void* q, void* mat);
    void FUN_00280c80(f32 t, s32 col, f32* out);
    void FUN_00280e68(f32 t, s32 col, f32* out);
    s32 FUN_00178690(void);
    void FUN_0018e610(void* p, s32 flags);
    void FUN_00410380(void* self);
    void FUN_002bd1a8(void* ptr);
    void FUN_0046fcf0(void* ptr);
    void* FUN_0046fc98(u32 size);
    void* FUN_002bd148(u32 size);
    void FUN_00410448(void* self, s32 flags);
    void FUN_0017a818(f32 x1, f32 y1, f32 x2, f32 y2, void* out);
    void FUN_00411d88(void* self);
    s32 FUN_00471400(void);
    s32 FUN_003b62d8(s32 unk);
    void* FUN_003f4040(void);
    void FUN_003f3d88(void* text, s32 x, s32 y, void* color, void* rect, s32 unk);
    s32 FUN_00410ab0(void* self, void* node);
    void FUN_003e29f8(void* str, s32 id, s32 unk);
    s32 FUN_00387ad0(void* node, s32 str);
    s32 FUN_00387e40(s32 node, s32 str);
    void FUN_00471070(void* out, s32 node, void* buf);
    u32 FUN_003e2780(void* str);
    s32 FUN_004605d0(s32 node);
    f32 FUN_004453a8(s32 str);
    u32 FUN_004605f0(s32 node);
    f32 FUN_003f4138(void);
    s32 FUN_0028b2c0(s32 unk);
    void FUN_003af9b8(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, void* out);
    void FUN_003aff20(void* out);
    void FUN_003afbe0(void* out, u32 h);
    s32 FUN_003f4280(void* text, s32 x, s32 y, void* rect, s32 unk);
    s32 FUN_0045cebc(void* dst, void* src, s32 size);
    s32 FUN_002852a8(s32 pad);
    s32 FUN_00285858(s32 pad);
    s32 FUN_00285700(s32 pad);
    s32 FUN_003f4308(void* text, u32 x, void* rect, s32 unk);
    s32 FUN_001c2d08(void* mgr);
    s32 FUN_001c2de0(void* mgr);
    void FUN_001c87d8(void* mgr, s32* out, void* wheelSpeed, u32 soundId, s32 flags);

    // External sound bank handlers called by FUN_00157fc0
    s32 FUN_0015dc50(void* a, s32 b, u16 c);
    s32 FUN_0015ddc8(void* a, s32 b, u16 c);
    s32 FUN_0015df40(void* a, s32 b, u16 c);
    s32 FUN_0015e0b8(void* a, s32 b, u16 c);
    s32 FUN_0015e230(void* a, s32 b, u16 c);
    s32 FUN_0015e3a8(void* a, s32 b, u16 c);
    s32 FUN_0015e520(void* a, s32 b, u16 c);
    s32 FUN_0015e698(void* a, s32 b, u16 c);
    s32 FUN_0015ea70(void* a, s32 b, u16 c);
    s32 FUN_0015ebe8(void* a, s32 b, u16 c);
    s32 FUN_0015ed60(void* a, s32 b, u16 c);
    s32 FUN_0015eed8(void* a, s32 b, u16 c);
    s32 FUN_0015f028(void* a, s32 b, u16 c);
    s32 FUN_0015f1a0(void* a, s32 b, u16 c);
    s32 FUN_0015f318(void* a, s32 b, u16 c);
    s32 FUN_0015f490(void* a, s32 b, u16 c);
    s32 FUN_0015f608(void* a, s32 b, u16 c);
    s32 FUN_0015f868(void* a, s32 b, u16 c);
    s32 FUN_0015fae0(void* a, s32 b, u16 c);
    s32 FUN_0015fc58(void* a, s32 b, u16 c);
    s32 FUN_0015fdd0(void* a, s32 b, u16 c);
    s32 FUN_0015fea0(void* a, s32 b, u16 c);
    s32 FUN_00160018(void* a, s32 b, u16 c);
    s32 FUN_00160198(void* a, s32 b, u16 c);
    s32 FUN_00160268(void* a, s32 b, u16 c);
    s32 FUN_001603e0(void* a, s32 b, u16 c);
    s32 FUN_00160540(void* a, s32 b, u16 c);
    s32 FUN_00160610(void* a, s32 b, u16 c);
    s32 FUN_00160788(void* a, s32 b, u16 c);
    s32 FUN_00160b10(void* a, s32 b, u16 c);
    s32 FUN_00160be0(void* a, s32 b, u16 c);
    s32 FUN_00160cb0(void* a, s32 b, u16 c);
    s32 FUN_00160d80(void* a, s32 b, u16 c);
    s32 FUN_00160f28(void* a, s32 b, u16 c);
    s32 FUN_001610a0(void* a, s32 b, u16 c);
    s32 FUN_00161218(void* a, s32 b, u16 c);
    s32 FUN_00161270(void* a, s32 b, u16 c);
    s32 FUN_001612c8(void* a, s32 b, u16 c);
    s32 FUN_00161320(void* a, s32 b, u16 c);
    s32 FUN_00162358(void* a, s32 b, u16 c);
    s32 FUN_00162438(void* a, s32 b, u16 c);
    s32 FUN_001625e0(void* a, s32 b, u16 c);
    s32 FUN_00162760(void* a, s32 b, u16 c);
    s32 FUN_001628e0(void* a, s32 b, u16 c);
    s32 FUN_00162a28(void* a, s32 b, u16 c);
    s32 FUN_00162bc0(void* a, s32 b, u16 c);
    s32 FUN_00162d68(void* a, s32 b, u16 c);
    s32 FUN_00162ef8(void* a, s32 b, u16 c);
    s32 FUN_00163058(void* a, s32 b, u16 c);
    s32 FUN_00163208(void* a, s32 b, u16 c);
    s32 FUN_001633b0(void* a, s32 b, u16 c);
    s32 FUN_00163548(void* a, s32 b, u16 c);
    s32 FUN_00163780(void* a, s32 b, u16 c);
    s32 FUN_001638f8(void* a, s32 b, u16 c);
    s32 FUN_00163a70(void* a, s32 b, u16 c);
    s32 FUN_00163be8(void* a, s32 b, u16 c);
    s32 FUN_00163d60(void* a, s32 b, u16 c);
    s32 FUN_00163ed8(void* a, s32 b, u16 c);
    s32 FUN_00164050(void* a, s32 b, u16 c);
    s32 FUN_001641c8(void* a, s32 b, u16 c);
    s32 FUN_00164340(void* a, s32 b, u16 c);
    s32 FUN_001644b8(void* a, s32 b, u16 c);
    s32 FUN_001647a8(void* a, s32 b, u16 c);
    s32 FUN_00164920(void* a, s32 b, u16 c);
    s32 FUN_00164a98(void* a, s32 b, u16 c);
    s32 FUN_00164c00(void* a, s32 b, u16 c);
    s32 FUN_00164d78(void* a, s32 b, u16 c);
    s32 FUN_00164ef0(void* a, s32 b, u16 c);
    s32 FUN_00165068(void* a, s32 b, u16 c);
    s32 FUN_001651e0(void* a, s32 b, u16 c);
    s32 FUN_00165330(void* a, s32 b, u16 c);
    s32 FUN_001654a8(void* a, s32 b, u16 c);
    s32 FUN_00165620(void* a, s32 b, u16 c);
    s32 FUN_00165798(void* a, s32 b, u16 c);
    s32 FUN_00165910(void* a, s32 b, u16 c);
    s32 FUN_00165a88(void* a, s32 b, u16 c);
    s32 FUN_00165c00(void* a, s32 b, u16 c);
    s32 FUN_00165d78(void* a, s32 b, u16 c);
    s32 FUN_00166068(void* a, s32 b, u16 c);
    s32 FUN_001661e0(void* a, s32 b, u16 c);
    s32 FUN_00166358(void* a, s32 b, u16 c);
    s32 FUN_001664d0(void* a, s32 b, u16 c);
    s32 FUN_00166648(void* a, s32 b, u16 c);
    s32 FUN_001667c0(void* a, s32 b, u16 c);
    s32 FUN_00166938(void* a, s32 b, u16 c);
}

extern f32 D_004DE2B0[];
extern f32 D_004DE2C0[];
extern void* D_00487AB0;
extern u8 D_00514A90[];
extern u8 D_00520D60[];
extern u8* D_00481A68;
extern void* D_0048F9A8;
extern u16 D_004FF3C8[];
extern u16 D_004FF5C8[];
extern u32 D_0072CB70[];
extern s32 D_00487A60;
extern s32 D_00481910;

extern "C" {

#ifdef NON_MATCHING
void FUN_00154ab8(s32 param_1, s32 param_2) {
    if (param_2 == 0xffff && param_1 != 0) {
        D_004DE2C0[2] = 0.0f;
        D_004DE2B0[0] = -0.5f;
        D_004DE2B0[1] = -0.3f;
        D_004DE2B0[2] = 0.0f;
        D_004DE2C0[0] = -0.1f;
        D_004DE2C0[1] = -0.1f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00154ab8);
#endif

#ifdef NON_MATCHING
void FUN_00154b20(void) {
    FUN_00154ab8(1, 0xffff);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00154b20);
#endif

void* FUN_00154b40(void* param_1);
void FUN_00154c08(u16* param_1);
void FUN_00154be0(void* param_1);
void* FUN_00154bb0(s32 size);

#ifdef NON_MATCHING
void* FUN_00154b40(void* param_1) {
    FUN_00154c08((u16*)param_1);
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00154b40);
#endif

#ifdef NON_MATCHING
void FUN_00154b68(void* param_1, u32 param_2) {
    FUN_00154c08((u16*)param_1);
    if (param_2 & 1) {
        FUN_00154be0(param_1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00154b68);
#endif

#ifdef NON_MATCHING
void* FUN_00154bb0(s32 size) {
    return FUN_00473108(D_00487AB0, size);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00154bb0);
INCLUDE_ASM("asm/nonmatchings/automobile2", func_00154BD8);
#endif

#ifdef NON_MATCHING
void FUN_00154be0(void* param_1) {
    FUN_004731a8(D_00487AB0, param_1);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00154be0);
#endif

#ifdef NON_MATCHING
void FUN_00154c08(u16* param_1) {
    *param_1 = 0x59;
    *(s32*)(param_1 + 0x10) = -5;
    *(s32*)(param_1 + 0x12) = 0;
    *(s32*)(param_1 + 8) = 0;
    *(s32*)(param_1 + 10) = 0;
    *(s32*)(param_1 + 0xc) = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00154c08);
INCLUDE_ASM("asm/nonmatchings/automobile2", func_00154C30);
#endif

#ifdef NON_MATCHING
void FUN_00154c38(u16 param_1, void* param_2, s32 param_3) {
    param_1 &= 0xff;
    if (param_3 == 0 || FUN_002a6740(D_00514A90, param_1, param_2, param_3) == 0) {
        void* p = FUN_00154bb0(0x30);
        u16* puVar3 = (u16*)FUN_00154b40(p);
        if (puVar3 != NULL) {
            u32* puVar4 = (u32*)param_2;
            *(u32*)(puVar3 + 8) = puVar4[0];
            *(u32*)(puVar3 + 10) = puVar4[1];
            *(u32*)(puVar3 + 0xc) = puVar4[2];
            *(u32*)(puVar3 + 0xe) = puVar4[3];
            *puVar3 = param_1;
            *(s32*)(puVar3 + 0x12) = param_3;
            puVar3[0x10] = 0xfffb;
            puVar3[0x11] = 0xffff;
            FUN_002a66d0(D_00514A90, param_1, param_2, param_3);
            FUN_002fa740(D_00520D60, puVar3);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00154c38);
#endif

void FUN_00154f70(u8* param_1, s32* param_2, s32 param_3);
void FUN_00155068(void* param_1, void* param_2);
void FUN_001552f8(void* param_1, void* param_2);
void FUN_00155338(u8* param_1, s32* param_2);
void FUN_001557e0(u8* param_1, s32* param_2);
void FUN_00155c08(void* param_1, void* param_2);
void FUN_00155e88(u8* param_1, s32* param_2);
void FUN_00156298(u8* param_1, s32* param_2);
s32 FUN_00156710(f32 param_1, f32 param_2, void* param_3);

#ifdef NON_MATCHING
void FUN_00154d10(f32 param_1, void* param_2, s32 param_3) {
    s32* piVar1 = *(s32**)((u8*)param_2 + 0x18);
    f32 fVar10 = 0.0f;
    f32 fVar11 = 0.0f;
    D_00481A68 = (u8*)piVar1;
    if ((s32*)*piVar1 != NULL) {
        s32 uStack_a0 = 0;
        u32 auStack_9c[15];
        s32 iVar9 = 0;
        s32* piVar8 = (s32*)*piVar1;
        s32* piVar2;
        do {
            piVar2 = (s32*)*piVar8;
            if ((param_1 == 0.0f || FUN_00156800(param_1, piVar8) != 0) && *(s32*)piVar8[8] != 0) {
                auStack_9c[iVar9] = FUN_0018ec88(piVar8, 0);
                iVar9++;
                if ((piVar8[2] & 0x20U) == 0) {
                    uStack_a0 = 1;
                } else {
                    fVar11 += *(f32*)&piVar8[4];
                    fVar10 += (*(f32*)(piVar8[8] + 0x20) / *(f32*)&piVar8[0xb]) * *(f32*)&piVar8[4];
                }
            }
            piVar8 = piVar2;
        } while (piVar2 != NULL && iVar9 < 0xb);
        auStack_9c[iVar9] = 0;
        u8* pbVar7;
        u8 bVar4;
        if (param_3 == 0) {
            FUN_00401ad8(piVar1, (void*)FUN_001552f8, &uStack_a0);
            pbVar7 = (u8*)piVar1[4];
            bVar4 = *pbVar7 | 0x20;
        } else {
            if ((*(u8*)piVar1[4] >> 5) & 1) {
                FUN_00154f70((u8*)piVar1[4], &uStack_a0, piVar1[2]);
            }
            if (FUN_0019b320(param_2) == 0) {
                FUN_00401ad8(piVar1, (void*)FUN_00155c08, &uStack_a0);
                pbVar7 = (u8*)piVar1[4];
            } else {
                FUN_00401ad8(piVar1, (void*)FUN_00155068, &uStack_a0);
                pbVar7 = (u8*)piVar1[4];
            }
            bVar4 = *pbVar7 & 0xdf;
        }
        *pbVar7 = bVar4;
        if (0.0f < param_1) {
            u32* puVar3 = (u32*)*piVar1;
            while (puVar3 != NULL) {
                if (fVar10 == 0.0f) {
                    FUN_00156710(param_1, 1.0f, puVar3);
                } else {
                    FUN_00156710(param_1, fVar11 / fVar10, puVar3);
                }
                puVar3 = (u32*)*puVar3;
            }
        }
        FUN_001b4688(*(void**)((u8*)param_2 + 4));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00154d10);
INCLUDE_ASM("asm/nonmatchings/automobile2", func_00154F6C);
#endif

#ifdef NON_MATCHING
void FUN_00154f70(u8* param_1, s32* param_2, s32 param_3) {
    s32* piVar6 = param_2 + 1;
    s32 iVar1 = *piVar6;
    if (iVar1 != 0) {
        do {
            s32 iVar4 = 0;
            iVar1 = *(s32*)(iVar1 + 0x18);
            if (0 < param_3) {
                u8* pbVar5 = param_1;
                do {
                    if ((*pbVar5 & 8) == 0 || *(s32*)(D_00481A68 + 0xc) == 0) {
                        s32 iVar3 = *piVar6 + iVar4 * 0x20;
                        if (FUN_00281300(iVar3) != 0) {
                            FUN_00280f98(*(f32*)(iVar1 + 0x28) - *(f32*)(iVar1 + 0xc), iVar3);
                        }
                    }
                    iVar4++;
                    pbVar5 += 0x18;
                } while (iVar4 < param_3);
            }
            piVar6++;
            iVar1 = *piVar6;
        } while (iVar1 != 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00154f70);
#endif

#ifdef NON_MATCHING
void FUN_00155068(void* param_1, void* param_2) {
    u8* pbVar11 = (u8*)param_1;
    if ((*pbVar11 & 8) == 0 || *(s32*)(D_00481A68 + 0xc) == 0) {
        f32 fStack_90 = 0.0f;
        s32* piVar9 = (s32*)param_2;
        s32* piVar10 = piVar9 + 1;
        f32 fVar14 = 0.0f;
        s32 iVar2 = *(s32*)(pbVar11 + 0x10);
        f32 fStack_8c = 0.0f;
        f32 fStack_88 = 0.0f;
        f32 fStack_a0, fStack_9c, fStack_98;
        u8 auStack_80[16];
        u32 uStack_70[4];
        FUN_00473238(0.0f, 0.0f, 0.0f, 0.0f, uStack_70);
        s32 iVar5;
        if (*piVar9 == 0) {
            iVar5 = piVar9[1];
        } else {
            s32* piVar8 = piVar10;
            do {
                if (FUN_00281300(*piVar8) != 0 && (*(u32*)(*(s32*)(*piVar8 + 0x18) + 8) & 0x10) != 0) {
                    fVar14 += *(f32*)(*(s32*)(*piVar8 + 0x18) + 0x10);
                }
                piVar8++;
            } while (*piVar8 != 0);
            iVar5 = piVar9[1];
        }
        bool bVar4 = false;
        if (iVar5 != 0) {
            f32 fVar13 = 0.0f;
            do {
                if (FUN_00281300(*piVar10) != 0) {
                    FUN_002805f0(1.0f - fVar14, *piVar10, &fStack_a0, auStack_80);
                    f32 fVar12 = FUN_00405140(uStack_70, auStack_80);
                    if (fVar12 < fVar13) {
                        FUN_004050f0(uStack_70, auStack_80);
                    } else {
                        FUN_004050a8(uStack_70, auStack_80);
                    }
                    u16* puVar6 = (u16*)FUN_00281300(*piVar10);
                    if ((*puVar6 & 2) != 0) {
                        bVar4 = true;
                        fStack_90 += fStack_a0;
                        fStack_8c += fStack_9c;
                        fStack_88 += fStack_98;
                    }
                }
                *piVar10 += 0x20;
                piVar10++;
            } while (*piVar10 != 0);
        }
        u8 bVar1;
        if ((*pbVar11 & 2) == 0) {
            FUN_00405010(uStack_70);
            *(u32*)(iVar2 + 8) = uStack_70[0];
            *(u32*)(iVar2 + 0xc) = uStack_70[1];
            *(u32*)(iVar2 + 0x10) = uStack_70[2];
            *(u32*)(iVar2 + 0x14) = uStack_70[3];
            bVar1 = *pbVar11;
        } else {
            bVar1 = *pbVar11;
        }
        if ((bVar1 & 4) == 0) {
            if (bVar4) {
                *(f32*)(iVar2 + 0x18) = fStack_90;
                *(f32*)(iVar2 + 0x1c) = fStack_8c;
                *(f32*)(iVar2 + 0x20) = fStack_88;
            } else {
                *(u32*)(iVar2 + 0x18) = *(u32*)(pbVar11 + 4);
                *(u32*)(iVar2 + 0x1c) = *(u32*)(pbVar11 + 8);
                *(u32*)(iVar2 + 0x20) = *(u32*)(pbVar11 + 0xc);
            }
        }
    } else if ((*pbVar11 & 0x10) == 0) {
        FUN_00155338(pbVar11, (s32*)param_2);
    } else {
        FUN_001557e0(pbVar11, (s32*)param_2);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00155068);
#endif

#ifdef NON_MATCHING
void FUN_001552f8(void* param_1, void* param_2) {
    if ((*(u8*)param_1 & 8) != 0 && *(s32*)(D_00481A68 + 0xc) != 0) {
        FUN_00155338((u8*)param_1, (s32*)param_2);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_001552f8);
#endif

#ifdef NON_MATCHING
void FUN_00155338(u8* param_1, s32* param_2) {
    f32 fStack_d0 = 0.0f;
    bool bVar3 = false;
    s32 iVar2 = *(s32*)(param_1 + 0x10);
    f32 fStack_cc = 0.0f;
    f32 fStack_c0 = 0.0f;
    f32 fStack_bc = 0.0f;
    f32 fStack_b0 = 0.0f;
    f32 fStack_ac = 0.0f;
    f32 fStack_90 = 0.0f;
    f32 fStack_8c = 0.0f;
    f32 fStack_88 = 0.0f;
    f32 fStack_a0, fStack_9c, fStack_98;
    u8 auStack_80[16];
    u32 uStack_70[4];
    FUN_00473238(0.0f, 0.0f, 0.0f, 0.0f, uStack_70);
    f32 fVar11 = 0.0f;
    if (param_2[1] != 0) {
        s32* piVar9 = param_2 + 1;
        if (*param_2 != 0) {
            s32* piVar8 = piVar9;
            do {
                if (FUN_00281300(*piVar8) != 0 && (*(u32*)(*(s32*)(*piVar8 + 0x18) + 8) & 0x10) != 0) {
                    fVar11 += *(f32*)(*(s32*)(*piVar8 + 0x18) + 0x10);
                }
                piVar8++;
            } while (*piVar8 != 0);
        }
        s32* piVar8 = piVar9;
        do {
            if (FUN_00281300(*piVar8) != 0) {
                u16* puVar5 = (u16*)FUN_00281300(*piVar8);
                if ((*puVar5 & 2) != 0 && (*(u32*)(*(s32*)(*piVar8 + 0x18) + 8) & 0x40) != 0) {
                    FUN_00280c80(1.0f - fVar11, *piVar8, &fStack_a0);
                    fStack_cc += fStack_9c;
                    if (*(s8*)(*(s32*)(*piVar8 + 0x18) + 8) < 0) {
                        fStack_d0 += fStack_a0;
                    }
                }
            }
            piVar8++;
        } while (*piVar8 != 0);
        do {
            s32 iVar6;
            if (FUN_00281300(*piVar9) == 0) {
                iVar6 = *piVar9;
            } else {
                s32 lVar7 = FUN_002805f0(1.0f - fVar11, *piVar9, &fStack_a0, auStack_80);
                f32 fVar10 = FUN_00405140(uStack_70, auStack_80);
                if (fVar10 < 0.0f) {
                    FUN_004050f0(uStack_70, auStack_80);
                } else {
                    FUN_004050a8(uStack_70, auStack_80);
                }
                u16* puVar5 = (u16*)FUN_00281300(*piVar9);
                if ((*puVar5 & 2) != 0) {
                    fStack_90 += fStack_a0;
                    fStack_8c += fStack_9c;
                    fStack_88 += fStack_98;
                    if ((*(u32*)(*(s32*)(*piVar9 + 0x18) + 8) & 0x40) != 0) {
                        fStack_bc += fStack_9c;
                        if (*(s8*)(*(s32*)(*piVar9 + 0x18) + 8) < 0) {
                            fStack_c0 += fStack_a0;
                        }
                        bVar3 = (bool)(bVar3 | (lVar7 != 0));
                        if (lVar7 != 0) {
                            FUN_00280e68(1.0f - fVar11, *piVar9, &fStack_a0);
                            fStack_ac += fStack_9c;
                            if (*(s8*)(*(s32*)(*piVar9 + 0x18) + 8) < 0) {
                                fStack_b0 += fStack_a0;
                            }
                        }
                    }
                }
                iVar6 = *piVar9;
            }
            *piVar9 = iVar6 + 0x20;
            piVar9++;
        } while (*piVar9 != 0);
        u8 bVar1;
        if ((*param_1 & 2) == 0) {
            FUN_00405010(uStack_70);
            *(u32*)(iVar2 + 8) = uStack_70[0];
            *(u32*)(iVar2 + 0xc) = uStack_70[1];
            *(u32*)(iVar2 + 0x10) = uStack_70[2];
            *(u32*)(iVar2 + 0x14) = uStack_70[3];
            bVar1 = *param_1;
        } else {
            bVar1 = *param_1;
        }
        if ((bVar1 & 4) == 0) {
            **(f32**)(D_00481A68 + 0xc) = fStack_c0 - fStack_d0;
            *(f32*)(*(s32*)(D_00481A68 + 0xc) + 4) = fStack_bc - fStack_cc;
            if (bVar3) {
                **(f32**)(D_00481A68 + 0xc) += fStack_b0;
                *(f32*)(*(s32*)(D_00481A68 + 0xc) + 4) += fStack_ac;
            }
            *(f32*)(iVar2 + 0x18) = fStack_90 - fStack_c0;
            *(f32*)(iVar2 + 0x1c) = fStack_8c - fStack_bc;
            *(f32*)(iVar2 + 0x20) = fStack_88;
            fVar11 = *(f32*)(iVar2 + 0x20);
            f32 fVar4;
            if (-0.8f <= fVar11) {
                if (fVar11 < -0.4f) {
                    *(f32*)(iVar2 + 0x20) = fVar11 + *(f32*)(param_1 + 0xc) * (fVar11 * 2.5f + 2.0f);
                } else {
                    *(f32*)(iVar2 + 0x20) = fVar11 + *(f32*)(param_1 + 0xc);
                }
                fVar4 = *(f32*)(param_1 + 4);
            } else {
                fVar4 = *(f32*)(param_1 + 4);
            }
            *(f32*)(iVar2 + 0x18) += fVar4;
            *(f32*)(iVar2 + 0x1c) += *(f32*)(param_1 + 8);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00155338);
#endif

#ifdef NON_MATCHING
void FUN_001557e0(u8* param_1, s32* param_2) {
    bool bVar5 = false;
    f32 fVar10 = 0.0f;
    s32 iVar2 = *(s32*)(param_1 + 0x10);
    f32 fStack_d0 = 0.0f, fStack_cc = 0.0f, fStack_c8 = 0.0f;
    f32 fStack_c0 = 0.0f, fStack_bc = 0.0f, fStack_b8 = 0.0f;
    f32 fStack_b0 = 0.0f, fStack_ac = 0.0f, fStack_a8 = 0.0f;
    f32 fStack_90 = 0.0f, fStack_8c = 0.0f, fStack_88 = 0.0f;
    f32 fStack_a0, fStack_9c, fStack_98;
    u8 auStack_80[16];
    u32 uStack_70[4];
    f32 fStack_54 = 0.0f;
    FUN_00473238(0.0f, 0.0f, 0.0f, 0.0f, uStack_70);
    s32* piVar8 = param_2 + 1;
    s32 iVar3 = *param_2;
    while (iVar3 != 0) {
        if (FUN_00281300(*piVar8) != 0 && (*(u32*)(*(s32*)(*piVar8 + 0x18) + 8) & 0x10) != 0) {
            fVar10 += *(f32*)(*(s32*)(*piVar8 + 0x18) + 0x10);
        }
        piVar8++;
        iVar3 = *piVar8;
    }
    param_2++;
    piVar8 = param_2;
    do {
        if (FUN_00281300(*piVar8) != 0) {
            u16* puVar6 = (u16*)FUN_00281300(*piVar8);
            if ((*puVar6 & 2) != 0 && (*(u32*)(*(s32*)(*piVar8 + 0x18) + 8) & 0x40) != 0) {
                FUN_00280c80(1.0f - fVar10, *piVar8, &fStack_a0);
                fStack_d0 += fStack_a0;
                fStack_cc += fStack_9c;
                fStack_c8 += fStack_98;
            }
        }
        piVar8++;
    } while (*piVar8 != 0);
    do {
        if (FUN_00281300(*param_2) != 0) {
            f32 fVar9 = 1.0f - fVar10;
            s32 lVar7 = FUN_002805f0(fVar9, *param_2, &fStack_a0, auStack_80);
            FUN_004050a8(uStack_70, auStack_80);
            u16* puVar6 = (u16*)FUN_00281300(*param_2);
            if ((*puVar6 & 2) != 0) {
                fStack_90 += fStack_a0;
                fStack_8c += fStack_9c;
                fStack_88 += fStack_98;
                if ((*(u32*)(*(s32*)(*param_2 + 0x18) + 8) & 0x40) != 0) {
                    bVar5 = (bool)(bVar5 | (lVar7 != 0));
                    fStack_c0 += fStack_a0;
                    fStack_bc += fStack_9c;
                    fStack_b8 += fStack_98;
                    if (lVar7 != 0) {
                        FUN_00280e68(fVar9, *param_2, &fStack_a0);
                        fStack_b0 += fStack_a0;
                        fStack_ac += fStack_9c;
                        fStack_a8 += fStack_98;
                    }
                }
            }
        }
        *param_2 += 0x20;
        param_2++;
    } while (*param_2 != 0);
    u8 bVar1;
    if ((*param_1 & 2) == 0) {
        FUN_00405010(uStack_70);
        *(u32*)(iVar2 + 8) = uStack_70[0];
        *(u32*)(iVar2 + 0xc) = uStack_70[1];
        *(u32*)(iVar2 + 0x10) = uStack_70[2];
        *(u32*)(iVar2 + 0x14) = uStack_70[3];
        bVar1 = *param_1;
    } else {
        bVar1 = *param_1;
    }
    if ((bVar1 & 4) == 0) {
        f32* pfVar4 = *(f32**)(D_00481A68 + 0xc);
        pfVar4[0] = fStack_c0 - fStack_d0;
        pfVar4[1] = fStack_bc - fStack_cc;
        pfVar4[2] = fStack_b8 - fStack_c8;
        pfVar4[3] = fStack_54;
        if (bVar5) {
            pfVar4 = *(f32**)(D_00481A68 + 0xc);
            pfVar4[0] += fStack_b0;
            pfVar4[1] += fStack_ac;
            pfVar4[2] += fStack_a8;
        }
        *(f32*)(iVar2 + 0x18) = (fStack_90 - fStack_c0) + *(f32*)(param_1 + 4);
        *(f32*)(iVar2 + 0x1c) = (fStack_8c - fStack_bc) + *(f32*)(param_1 + 8);
        *(f32*)(iVar2 + 0x20) = (fStack_88 - fStack_b8) + *(f32*)(param_1 + 0xc);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_001557e0);
#endif

#ifdef NON_MATCHING
void FUN_00155c08(void* param_1, void* param_2) {
    u8* pbVar10 = (u8*)param_1;
    if ((*pbVar10 & 8) == 0 || *(s32*)(D_00481A68 + 0xc) == 0) {
        f32 fVar11 = 0.0f;
        s32 iVar2 = *(s32*)(pbVar10 + 0x10);
        s32* piVar9 = (s32*)param_2;
        s32* piVar8 = piVar9 + 1;
        f32 fStack_60 = 0.0f, fStack_5c = 0.0f, fStack_58 = 0.0f;
        f32 fStack_80, fStack_7c, fStack_78;
        u8 auStack_70[16];
        u8 auStack_50[16];
        FUN_00473238(0.0f, 0.0f, 0.0f, 0.0f, auStack_50);
        s32 iVar4 = piVar9[1];
        if (*piVar9 != 0 && iVar4 != 0) {
            s32* piVar7 = piVar8;
            do {
                if (FUN_00281300(*piVar7) != 0 && (*(u32*)(*(s32*)(*piVar7 + 0x18) + 8) & 0x10) != 0) {
                    fVar11 += *(f32*)(*(s32*)(*piVar7 + 0x18) + 0x10);
                }
                piVar7++;
            } while (*piVar7 != 0);
            iVar4 = piVar9[1];
        }
        if (iVar4 != 0) {
            do {
                if (FUN_00281300(*piVar8) != 0) {
                    FUN_002805f0(1.0f - fVar11, *piVar8, &fStack_80, auStack_70);
                    u16* puVar5 = (u16*)FUN_00281300(*piVar8);
                    if ((*puVar5 & 2) != 0) {
                        fStack_60 += fStack_80;
                        fStack_5c += fStack_7c;
                        fStack_58 += fStack_78;
                    }
                    FUN_004050a8(auStack_50, auStack_70);
                }
                *piVar8 += 0x20;
                piVar8++;
            } while (*piVar8 != 0);
        }
        u8 bVar1;
        if ((*pbVar10 & 2) == 0) {
            *(u32*)(iVar2 + 0x20) = 0;
            *(u32*)(iVar2 + 0x18) = 0;
            *(u32*)(iVar2 + 0x14) = 0;
            *(u32*)(iVar2 + 0x34) = 0;
            *(u32*)(iVar2 + 0x30) = 0;
            *(u32*)(iVar2 + 0x28) = 0;
            *(u32*)(iVar2 + 0x48) = 0;
            *(u32*)(iVar2 + 0x44) = 0;
            *(u32*)(iVar2 + 0x40) = 0;
            *(f32*)(iVar2 + 0x10) = 1.0f;
            *(f32*)(iVar2 + 0x38) = 1.0f;
            *(f32*)(iVar2 + 0x24) = 1.0f;
            FUN_00405010(auStack_50);
            FUN_00404d70(auStack_50, (void*)(iVar2 + 0x10));
            bVar1 = *pbVar10;
        } else {
            bVar1 = *pbVar10;
        }
        if ((bVar1 & 4) == 0) {
            *(f32*)(iVar2 + 0x40) = fStack_60 + *(f32*)(pbVar10 + 4);
            *(f32*)(iVar2 + 0x44) = fStack_5c + *(f32*)(pbVar10 + 8);
            *(f32*)(iVar2 + 0x48) = fStack_58 + *(f32*)(pbVar10 + 0xc);
        }
    } else if ((*pbVar10 & 0x10) == 0) {
        FUN_00155e88(pbVar10, (s32*)param_2);
    } else {
        FUN_00156298(pbVar10, (s32*)param_2);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00155c08);
#endif

#ifdef NON_MATCHING
void FUN_00155e88(u8* param_1, s32* param_2) {
    bool bVar3 = false;
    f32 fVar9 = 0.0f;
    s32 iVar2 = *(s32*)(param_1 + 0x10);
    f32 fStack_c0 = 0.0f, fStack_bc = 0.0f;
    f32 fStack_b0 = 0.0f, fStack_ac = 0.0f;
    f32 fStack_a0 = 0.0f, fStack_9c = 0.0f, fStack_98 = 0.0f;
    f32 fStack_90 = 0.0f, fStack_8c = 0.0f;
    f32 fStack_70, fStack_6c, fStack_68;
    u8 auStack_80[16];
    u8 auStack_60[16];
    FUN_00473238(0.0f, 0.0f, 0.0f, 0.0f, auStack_80);
    s32* piVar7 = param_2 + 1;
    s32 iVar4 = 0;
    if (*param_2 != 0) {
        if (param_2[1] == 0) goto done_count;
        do {
            if (FUN_00281300(*piVar7) != 0 && (*(u32*)(*(s32*)(*piVar7 + 0x18) + 8) & 0x10) != 0) {
                fVar9 += *(f32*)(*(s32*)(*piVar7 + 0x18) + 0x10);
            }
            piVar7++;
        } while (*piVar7 != 0);
    }
    piVar7 = param_2 + 1;
    if (*piVar7 != 0) {
        do {
            if (FUN_00281300(*piVar7) != 0) {
                u16* puVar5 = (u16*)FUN_00281300(*piVar7);
                if ((*puVar5 & 2) != 0 && (*(u32*)(*(s32*)(*piVar7 + 0x18) + 8) & 0x40) != 0) {
                    FUN_00280c80(1.0f - fVar9, *piVar7, &fStack_70);
                    fStack_bc += fStack_6c;
                    if (*(s8*)(*(s32*)(*piVar7 + 0x18) + 8) < 0) {
                        fStack_c0 += fStack_70;
                    }
                }
            }
            piVar7++;
        } while (*piVar7 != 0);
        iVar4 = param_2[1];
    }
done_count:
    param_2++;
    if (iVar4 != 0) {
        do {
            if (FUN_00281300(*param_2) != 0) {
                f32 fVar8 = 1.0f - fVar9;
                s32 lVar6 = FUN_002805f0(fVar8, *param_2, &fStack_70, auStack_60);
                FUN_004050a8(auStack_80, auStack_60);
                u16* puVar5 = (u16*)FUN_00281300(*param_2);
                if ((*puVar5 & 2) != 0) {
                    fStack_a0 += fStack_70;
                    fStack_9c += fStack_6c;
                    fStack_98 += fStack_68;
                    if ((*(u32*)(*(s32*)(*param_2 + 0x18) + 8) & 0x40) != 0) {
                        fStack_ac += fStack_6c;
                        if (*(s8*)(*(s32*)(*param_2 + 0x18) + 8) < 0) {
                            fStack_b0 += fStack_70;
                        }
                        bVar3 = (bool)(bVar3 | (lVar6 != 0));
                        if (lVar6 != 0) {
                            FUN_00280e68(fVar8, *param_2, &fStack_70);
                            fStack_8c += fStack_6c;
                            if (*(s8*)(*(s32*)(*param_2 + 0x18) + 8) < 0) {
                                fStack_90 += fStack_70;
                            }
                        }
                    }
                }
            }
            *param_2 += 0x20;
            param_2++;
        } while (*param_2 != 0);
    }
    u8 bVar1;
    if ((*param_1 & 2) == 0) {
        *(u32*)(iVar2 + 0x20) = 0;
        *(u32*)(iVar2 + 0x18) = 0;
        *(u32*)(iVar2 + 0x14) = 0;
        *(u32*)(iVar2 + 0x34) = 0;
        *(u32*)(iVar2 + 0x30) = 0;
        *(u32*)(iVar2 + 0x28) = 0;
        *(u32*)(iVar2 + 0x48) = 0;
        *(u32*)(iVar2 + 0x44) = 0;
        *(u32*)(iVar2 + 0x40) = 0;
        *(f32*)(iVar2 + 0x10) = 1.0f;
        *(f32*)(iVar2 + 0x38) = 1.0f;
        *(f32*)(iVar2 + 0x24) = 1.0f;
        FUN_00405010(auStack_80);
        FUN_00404d70(auStack_80, (void*)(iVar2 + 0x10));
        bVar1 = *param_1;
    } else {
        bVar1 = *param_1;
    }
    if ((bVar1 & 4) == 0) {
        **(f32**)(D_00481A68 + 0xc) = fStack_b0 - fStack_c0;
        *(f32*)(*(s32*)(D_00481A68 + 0xc) + 4) = fStack_ac - fStack_bc;
        if (bVar3) {
            **(f32**)(D_00481A68 + 0xc) += fStack_90;
            *(f32*)(*(s32*)(D_00481A68 + 0xc) + 4) += fStack_8c;
        }
        *(f32*)(iVar2 + 0x40) = fStack_a0 - fStack_b0;
        *(f32*)(iVar2 + 0x44) = fStack_9c - fStack_ac;
        *(f32*)(iVar2 + 0x48) = fStack_98;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00155e88);
#endif

#ifdef NON_MATCHING
void FUN_00156298(u8* param_1, s32* param_2) {
    bool bVar5 = false;
    f32 fVar10 = 0.0f;
    s32 iVar2 = *(s32*)(param_1 + 0x10);
    f32 fStack_d0 = 0.0f, fStack_cc = 0.0f, fStack_c8 = 0.0f;
    f32 fStack_c0 = 0.0f, fStack_bc = 0.0f, fStack_b8 = 0.0f;
    f32 fStack_b0 = 0.0f, fStack_ac = 0.0f, fStack_a8 = 0.0f;
    f32 fStack_a0 = 0.0f, fStack_9c = 0.0f, fStack_98 = 0.0f;
    f32 fStack_80, fStack_7c, fStack_78;
    u8 auStack_90[16];
    u8 auStack_70[28];
    f32 fStack_54 = 0.0f;
    FUN_00473238(0.0f, 0.0f, 0.0f, 0.0f, auStack_90);
    s32* piVar8 = param_2 + 1;
    s32 iVar3 = *param_2;
    while (iVar3 != 0) {
        if (FUN_00281300(*piVar8) != 0 && (*(u32*)(*(s32*)(*piVar8 + 0x18) + 8) & 0x10) != 0) {
            fVar10 += *(f32*)(*(s32*)(*piVar8 + 0x18) + 0x10);
        }
        piVar8++;
        iVar3 = *piVar8;
    }
    param_2++;
    piVar8 = param_2;
    do {
        if (FUN_00281300(*piVar8) != 0) {
            u16* puVar6 = (u16*)FUN_00281300(*piVar8);
            if ((*puVar6 & 2) != 0 && (*(u32*)(*(s32*)(*piVar8 + 0x18) + 8) & 0x40) != 0) {
                FUN_00280c80(1.0f - fVar10, *piVar8, &fStack_80);
                fStack_d0 += fStack_80;
                fStack_cc += fStack_7c;
                fStack_c8 += fStack_78;
            }
        }
        piVar8++;
    } while (*piVar8 != 0);
    do {
        if (FUN_00281300(*param_2) != 0) {
            f32 fVar9 = 1.0f - fVar10;
            s32 lVar7 = FUN_002805f0(fVar9, *param_2, &fStack_80, auStack_70);
            FUN_004050a8(auStack_90, auStack_70);
            u16* puVar6 = (u16*)FUN_00281300(*param_2);
            if ((*puVar6 & 2) != 0) {
                fStack_a0 += fStack_80;
                fStack_9c += fStack_7c;
                fStack_98 += fStack_78;
                if ((*(u32*)(*(s32*)(*param_2 + 0x18) + 8) & 0x40) != 0) {
                    bVar5 = (bool)(bVar5 | (lVar7 != 0));
                    fStack_c0 += fStack_80;
                    fStack_bc += fStack_7c;
                    fStack_b8 += fStack_78;
                    if (lVar7 != 0) {
                        FUN_00280e68(fVar9, *param_2, &fStack_80);
                        fStack_b0 += fStack_80;
                        fStack_ac += fStack_7c;
                        fStack_a8 += fStack_78;
                    }
                }
            }
        }
        *param_2 += 0x20;
        param_2++;
    } while (*param_2 != 0);
    u8 bVar1;
    if ((*param_1 & 2) == 0) {
        *(u32*)(iVar2 + 0x20) = 0;
        *(u32*)(iVar2 + 0x18) = 0;
        *(u32*)(iVar2 + 0x14) = 0;
        *(u32*)(iVar2 + 0x34) = 0;
        *(u32*)(iVar2 + 0x30) = 0;
        *(u32*)(iVar2 + 0x28) = 0;
        *(u32*)(iVar2 + 0x48) = 0;
        *(u32*)(iVar2 + 0x44) = 0;
        *(u32*)(iVar2 + 0x40) = 0;
        *(f32*)(iVar2 + 0x10) = 1.0f;
        *(f32*)(iVar2 + 0x38) = 1.0f;
        *(f32*)(iVar2 + 0x24) = 1.0f;
        FUN_00405010(auStack_90);
        FUN_00404d70(auStack_90, (void*)(iVar2 + 0x10));
        bVar1 = *param_1;
    } else {
        bVar1 = *param_1;
    }
    if ((bVar1 & 4) == 0) {
        f32* pfVar4 = *(f32**)(D_00481A68 + 0xc);
        pfVar4[0] = fStack_c0 - fStack_d0;
        pfVar4[1] = fStack_bc - fStack_cc;
        pfVar4[2] = fStack_b8 - fStack_c8;
        pfVar4[3] = fStack_54;
        if (bVar5) {
            pfVar4 = *(f32**)(D_00481A68 + 0xc);
            pfVar4[0] += fStack_b0;
            pfVar4[1] += fStack_ac;
            pfVar4[2] += fStack_a8;
        }
        *(f32*)(iVar2 + 0x40) = (fStack_a0 - fStack_c0) + *(f32*)(param_1 + 4);
        *(f32*)(iVar2 + 0x44) = (fStack_9c - fStack_bc) + *(f32*)(param_1 + 8);
        *(f32*)(iVar2 + 0x48) = (fStack_98 - fStack_b8) + *(f32*)(param_1 + 0xc);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00156298);
#endif

#ifdef NON_MATCHING
u32 FUN_001566e0(s32 param_1) {
    u32* puVar1 = *(u32**)(param_1 + 0x18);
    if (FUN_00178690() == 0) {
        return 0;
    }
    return *puVar1;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_001566e0);
#endif

#ifdef NON_MATCHING
s32 FUN_00156710(f32 param_1, f32 param_2, void* param_3) {
    u8* iVar2 = (u8*)param_3;
    u32 uVar1 = *(u32*)(iVar2 + 8);
    if ((uVar1 & 1) != 0) {
        f32 fVar3 = *(f32*)(*(s32*)(iVar2 + 0x20) + 0x20);
        if (fVar3 <= *(f32*)(iVar2 + 0x28)) {
            *(u32*)(iVar2 + 8) = uVar1 & ~1U;
        } else {
            if ((uVar1 & 0x20) == 0) {
                fVar3 = *(f32*)(iVar2 + 0x2c);
            } else {
                fVar3 = fVar3 * param_2;
            }
            f32 fVar4 = *(f32*)(iVar2 + 0x28) + fVar3 * param_1;
            *(f32*)(iVar2 + 0xc) = fVar3 * param_1;
            *(f32*)(iVar2 + 0x28) = fVar4;
            fVar3 = *(f32*)(*(s32*)(iVar2 + 0x20) + 0x20);
            if (fVar3 <= fVar4) {
                uVar1 = *(u32*)(iVar2 + 8);
                if ((uVar1 & 2) == 0) {
                    *(f32*)(iVar2 + 0x28) = fVar3;
                    if ((uVar1 & 8) != 0) {
                        *(u32*)(iVar2 + 8) = uVar1 | 4;
                        *(f32*)(iVar2 + 0x24) = -4.0f;
                    }
                    if (*(s32*)(iVar2 + 0x34) == 1) {
                        *(s32*)(iVar2 + 0x34) = 0;
                        ((void (*)(void*, u32))(*(void**)(iVar2 + 0x38)))(param_3, *(u32*)(iVar2 + 0x3c));
                    }
                } else {
                    *(f32*)(iVar2 + 0x28) = fVar4 - fVar3;
                }
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00156710);
#endif

#ifdef NON_MATCHING
s32 FUN_00156800(f32 param_1, void* param_2) {
    if (param_1 < 0.0f) {
        return 1;
    }
    u8* iVar1 = (u8*)param_2;
    f32 fVar2 = *(f32*)(iVar1 + 0x10) + *(f32*)(iVar1 + 0x24) * param_1;
    *(f32*)(iVar1 + 0x10) = fVar2;
    if (fVar2 <= 0.0f) {
        if (*(f32*)(iVar1 + 0x24) < 0.0f) {
            *(f32*)(iVar1 + 0x24) = 0.0f;
            *(f32*)(iVar1 + 0x10) = 0.0f;
            if ((*(u32*)(iVar1 + 8) & 4) != 0) {
                if ((u32)(*(s32*)(iVar1 + 0x34) - 1) < 2) {
                    ((void (*)(void*, u32))(*(void**)(iVar1 + 0x38)))(param_2, *(u32*)(iVar1 + 0x3c));
                }
                if (param_2 != NULL) {
                    FUN_0018e610(param_2, 3);
                }
                return 0;
            }
        }
    }
    fVar2 = *(f32*)(iVar1 + 0x10);
    if (fVar2 <= 1.0f) {
        return 1;
    }
    *(f32*)(iVar1 + 0x10) = 1.0f;
    if (0.0f < *(f32*)(iVar1 + 0x24)) {
        *(f32*)(iVar1 + 0x24) = 0.0f;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00156800);
INCLUDE_ASM("asm/nonmatchings/automobile2", func_001568F0);
#endif

#ifdef NON_MATCHING
void* FUN_001568f8(void* param_1) {
    FUN_00410380(param_1);
    u8* iVar1 = (u8*)param_1;
    *(void**)(iVar1 + 0x28) = &D_0048F9A8;
    *(s32*)(iVar1 + 0xdc) = 1;
    *(f32*)(iVar1 + 0xe8) = 0.8f;
    *(f32*)(iVar1 + 0xec) = 2.25f;
    *(u8*)(iVar1 + 0x118) = 8;
    *(s32*)(iVar1 + 0xe0) = 0;
    *(s32*)(iVar1 + 0xe4) = 0;
    *(s32*)(iVar1 + 0xf0) = 8;
    *(s32*)(iVar1 + 0xf4) = 0;
    *(s32*)(iVar1 + 0xf8) = 0;
    *(s32*)(iVar1 + 0xfc) = 0;
    *(s32*)(iVar1 + 0x104) = 0;
    *(s32*)(iVar1 + 0x108) = 0;
    *(s32*)(iVar1 + 0x10c) = 0;
    *(s32*)(iVar1 + 0x114) = 0;
    *(s32*)(iVar1 + 0x11c) = 0;
    *(s32*)(iVar1 + 0x120) = 0;
    *(s32*)(iVar1 + 0x128) = 0;
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_001568f8);
#endif

static inline void free_vec_buf(s32 start, s32 end) {
    if (start != 0) {
        if ((u32)(((end - start) >> 2) << 2) < 0x101) {
            FUN_0046fcf0((void*)start);
        } else {
            FUN_002bd1a8((void*)start);
        }
    }
}

#ifdef NON_MATCHING
void FUN_00156990(void* param_1, s32 param_2) {
    u8* iVar2 = (u8*)param_1;
    *(void**)(iVar2 + 0x28) = &D_0048F9A8;
    *(u32*)(iVar2 + 0xfc) = *(u32*)(iVar2 + 0xf8);
    *(u32*)(iVar2 + 0x10c) = *(u32*)(iVar2 + 0x108);
    *(u32*)(iVar2 + 0x120) = *(u32*)(iVar2 + 0x11c);
    free_vec_buf(*(s32*)(iVar2 + 0x11c), *(s32*)(iVar2 + 0x128));
    free_vec_buf(*(s32*)(iVar2 + 0x108), *(s32*)(iVar2 + 0x114));
    free_vec_buf(*(s32*)(iVar2 + 0xf8), *(s32*)(iVar2 + 0x104));
    FUN_00410448(param_1, param_2);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00156990);
#endif

void FUN_00157988(s32 param_1);

#ifdef NON_MATCHING
void FUN_00156ac0(void* param_1) {
    u8* iVar7 = (u8*)param_1;
    s32 iVar8 = 0;
    if ((u32)(*(s32*)(iVar7 + 0xe0) - 1) > 1 && *(s32*)(iVar7 + 0xdc) != 0) {
        u8 auStack_30[16];
        FUN_0017a818(
            (f32)*(s32*)(iVar7 + 0x10), (f32)*(s32*)(iVar7 + 0x14),
            (f32)*(s32*)(iVar7 + 0x10) + (f32)*(s32*)(iVar7 + 0x18),
            (f32)*(s32*)(iVar7 + 0x14) + (f32)*(s32*)(iVar7 + 0x1c),
            auStack_30);
        FUN_00411d88(param_1);
        u32 uVar6 = 0;
        if (*(u32*)(iVar7 + 0xf4) != 0) {
            do {
                s32 iVar1 = uVar6 * 4;
                uVar6 = (uVar6 + 1) & 0xffff;
                iVar8 += *(s32*)(*(s32*)(iVar7 + 0x11c) + iVar1);
            } while (uVar6 < *(u32*)(iVar7 + 0xf4));
        }
    }
    s32 uVar3 = FUN_00471400();
    if (FUN_003b62d8(uVar3) == 1) {
        if (*(s32*)(iVar7 + 0xdc) == 4) {
            *(f32*)(iVar7 + 0xe4) = (f32)(s32)(
                (*(s32*)(iVar7 + 0x1c) + *(s32*)(iVar7 + 0xf0)) -
                (*(s32*)(iVar7 + 0xf4) * (*(s32*)(iVar7 + 0xf0) + (u32)*(u8*)(iVar7 + 0x118)) +
                 iVar8 * (u32)*(u8*)(iVar7 + 0x118)));
        } else {
            *(f32*)(iVar7 + 0xe4) += *(f32*)(iVar7 + 0xe8);
        }
    } else {
        FUN_00157988((s32)param_1);
    }
    u32 uVar6 = *(u32*)(iVar7 + 0xdc);
    f32 fVar9 = 0.0f;
    if (uVar6 - 2 < 2) {
        u32 uVar2 = *(s32*)(iVar7 + 0xf4) * ((u32)*(u8*)(iVar7 + 0x118) + *(s32*)(iVar7 + 0xf0)) +
                    iVar8 * (u32)*(u8*)(iVar7 + 0x118) + *(s32*)(iVar7 + 0x14) + *(s32*)(iVar7 + 0x1c);
        fVar9 = (f32)(s32)uVar2;
    }
    if (uVar6 < 2) {
        u32 uVar2 = 0;
        if (*(u32*)(iVar7 + 0xf4) != 0) {
            f32* pfVar5 = *(f32**)(iVar7 + 0xf8);
            do {
                fVar9 += *pfVar5;
                pfVar5++;
                uVar2++;
            } while (uVar2 < *(u32*)(iVar7 + 0xf4));
        }
        fVar9 += (f32)*(s32*)(iVar7 + 0x18);
    }
    if (uVar6 != 4) {
        if (fVar9 < *(f32*)(iVar7 + 0xe4)) {
            ((void (*)(void*))(*(void**)(*(s32*)(iVar7 + 0x28) + 0x1c)))(param_1);
            *(f32*)(iVar7 + 0xe4) = 0.0f;
        } else if (*(f32*)(iVar7 + 0xe4) < 0.0f) {
            *(f32*)(iVar7 + 0xe4) = fVar9;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00156ac0);
#endif

void FUN_00157300(s32 param_1, u32 param_2, u32* param_3, u32* param_4, u32 param_5);
u16* FUN_001574e0(s32 param_1, u32 param_2);

#ifdef NON_MATCHING
void FUN_00156d00(void* param_1) {
    u32 uVar6 = 0;
    u32 uVar5 = 0;
    u32 iStack_40 = 0;
    u32 aiStack_3c = 0;
    u8 auStack_60[16];
    u8 uStack_50[4];
    FUN_00411d88(param_1);
    u8* iVar4 = (u8*)param_1;
    FUN_0017a818(
        (f32)*(s32*)(iVar4 + 0x10), (f32)*(s32*)(iVar4 + 0x14),
        (f32)*(s32*)(iVar4 + 0x10) + (f32)*(s32*)(iVar4 + 0x18),
        (f32)*(s32*)(iVar4 + 0x14) + (f32)*(s32*)(iVar4 + 0x1c),
        auStack_60);
    u8* puVar1 = (u8*)FUN_003f4040();
    uStack_50[0] = puVar1[0];
    uStack_50[1] = puVar1[1];
    uStack_50[2] = puVar1[2];
    uStack_50[3] = puVar1[3];
    if (*(s32*)(iVar4 + 0xf4) != 0) {
        do {
            FUN_00157300((s32)param_1, uVar5 & 0xffff, &iStack_40, &aiStack_3c, uVar6 & 0xffff);
            if ((iStack_40 - 1 < 0x1df) && ((s32)aiStack_3c > 0) && ((s32)aiStack_3c < 0x110)) {
                void* uVar2 = FUN_001574e0((s32)param_1, uVar5 & 0xffff);
                FUN_003f3d88(uVar2, iStack_40, aiStack_3c, uStack_50, auStack_60, 1);
            }
            s32 iVar3 = uVar5 * 4;
            uVar5++;
            uVar6 += *(s32*)(*(s32*)(iVar4 + 0x11c) + iVar3);
        } while (uVar5 < *(u32*)(iVar4 + 0xf4));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00156d00);
#endif

u32 FUN_00157628(s32 param_1);
void FUN_00157c28(void* param_1);

#ifdef NON_MATCHING
void FUN_00156e38(void* param_1) {
    u8* iVar2 = (u8*)param_1;
    if (*(s32*)(iVar2 + 0xe0) == 3) {
        *(f32*)(iVar2 + 0xe4) = 0.0f;
    }
    *(u32*)(iVar2 + 0xf4) = FUN_00157628((s32)param_1);
    FUN_00157c28(param_1);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00156e38);
#endif

void FUN_00157798(void* param_1);

#ifdef NON_MATCHING
s32 FUN_00156e80(void* param_1, void* param_2) {
    s32 aiStack_40[4];
    u8 auStack_30[16];
    if (FUN_00410ab0(param_1, param_2) == 0) {
        return 0;
    }
    FUN_003e29f8(aiStack_40, 0xa1, 0);
    s32 lVar2 = FUN_00387ad0(param_2, aiStack_40[0]);
    if (aiStack_40[0] != 0) {
        free_vec_buf(aiStack_40[0], aiStack_40[3]);
    }
    u8* iVar4 = (u8*)param_1;
    if (lVar2 != 0) {
        FUN_003e29f8(aiStack_40, 0xad, 0);
        lVar2 = FUN_00387e40(lVar2, aiStack_40[0]);
        if (aiStack_40[0] != 0) {
            free_vec_buf(aiStack_40[0], aiStack_40[3]);
        }
        if (lVar2 != 0) {
            FUN_00471070(aiStack_40, lVar2, auStack_30);
            *(u32*)(iVar4 + 0xe0) = FUN_003e2780(aiStack_40);
            if (aiStack_40[0] != 0) {
                free_vec_buf(aiStack_40[0], aiStack_40[3]);
            }
        }
    }
    FUN_003e29f8(aiStack_40, 0xa2, 0);
    lVar2 = FUN_00387ad0(param_2, aiStack_40[0]);
    if (aiStack_40[0] != 0) {
        free_vec_buf(aiStack_40[0], aiStack_40[3]);
    }
    if (lVar2 != 0) {
        FUN_003e29f8(aiStack_40, 0xad, 0);
        lVar2 = FUN_00387e40(lVar2, aiStack_40[0]);
        if (aiStack_40[0] != 0) {
            free_vec_buf(aiStack_40[0], aiStack_40[3]);
        }
        if (lVar2 != 0) {
            *(f32*)(iVar4 + 0xe8) = FUN_004453a8(FUN_004605d0(lVar2));
        }
    }
    FUN_003e29f8(aiStack_40, 0xa3, 0);
    lVar2 = FUN_00387ad0(param_2, aiStack_40[0]);
    if (aiStack_40[0] != 0) {
        free_vec_buf(aiStack_40[0], aiStack_40[3]);
    }
    if (lVar2 != 0) {
        FUN_003e29f8(aiStack_40, 0xad, 0);
        lVar2 = FUN_00387e40(lVar2, aiStack_40[0]);
        if (aiStack_40[0] != 0) {
            free_vec_buf(aiStack_40[0], aiStack_40[3]);
        }
        if (lVar2 != 0) {
            *(f32*)(iVar4 + 0xec) = FUN_004453a8(FUN_004605d0(lVar2));
        }
    }
    FUN_003e29f8(aiStack_40, 0xa4, 0);
    lVar2 = FUN_00387ad0(param_2, aiStack_40[0]);
    if (aiStack_40[0] != 0) {
        free_vec_buf(aiStack_40[0], aiStack_40[3]);
    }
    if (lVar2 != 0) {
        FUN_003e29f8(aiStack_40, 0xad, 0);
        lVar2 = FUN_00387e40(lVar2, aiStack_40[0]);
        if (aiStack_40[0] != 0) {
            free_vec_buf(aiStack_40[0], aiStack_40[3]);
        }
        if (lVar2 != 0) {
            *(u32*)(iVar4 + 0xf0) = FUN_004605f0(lVar2);
        }
    }
    FUN_003e29f8(aiStack_40, 0xa5, 0);
    lVar2 = FUN_00387ad0(param_2, aiStack_40[0]);
    if (aiStack_40[0] != 0) {
        free_vec_buf(aiStack_40[0], aiStack_40[3]);
    }
    if (lVar2 != 0) {
        FUN_003e29f8(aiStack_40, 0xad, 0);
        lVar2 = FUN_00387e40(lVar2, aiStack_40[0]);
        if (aiStack_40[0] != 0) {
            free_vec_buf(aiStack_40[0], aiStack_40[3]);
        }
        if (lVar2 != 0) {
            *(u32*)(iVar4 + 0xdc) = FUN_004605f0(lVar2);
        }
    }
    FUN_00411d88(param_1);
    *(s8*)(iVar4 + 0x118) = (s8)(s32)FUN_003f4138();
    FUN_00157798(param_1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00156e80);
#endif

#ifdef NON_MATCHING
void FUN_00157300(s32 param_1, u32 param_2, u32* param_3, u32* param_4, u32 param_5) {
    param_2 &= 0xffff;
    param_5 &= 0xffff;
    s32 iVar2 = *(s32*)(param_1 + 0xdc);
    u32 uVar3 = 0;
    u32 uVar4;
    if (iVar2 == 2) {
        uVar4 = *(u16*)(param_1 + 0x10);
        uVar3 = ((s32)((f32)(*(s32*)(param_1 + 0x14) + *(s32*)(param_1 + 0x1c)) - *(f32*)(param_1 + 0xe4)) +
                 param_2 * ((u32)*(u8*)(param_1 + 0x118) + *(s32*)(param_1 + 0xf0)) +
                 param_5 * *(u8*)(param_1 + 0x118)) & 0xffff;
    } else if (iVar2 == 3) {
        uVar4 = *(u16*)(param_1 + 0x10);
        uVar3 = ((s32)((f32)*(s32*)(param_1 + 0x14) + *(f32*)(param_1 + 0xe4)) -
                 (param_2 * ((u32)*(u8*)(param_1 + 0x118) + *(s32*)(param_1 + 0xf0)) +
                  param_5 * *(u8*)(param_1 + 0x118))) & 0xffff;
    } else if (iVar2 == 0) {
        u16 uVar1 = *(u16*)(param_1 + 0x14);
        f32 fVar5 = (f32)((s32)((f32)(*(s32*)(param_1 + 0x10) + *(s32*)(param_1 + 0x18)) - *(f32*)(param_1 + 0xe4)) & 0xffff) +
                    *(f32*)(*(s32*)(param_1 + 0xf8) + param_2 * 4);
        uVar3 = uVar1;
        uVar4 = (s32)fVar5 & 0xffff;
    } else if (iVar2 == 1) {
        u16 uVar1 = *(u16*)(param_1 + 0x14);
        f32 fVar5 = (f32)((s32)((f32)*(s32*)(param_1 + 0x10) + *(f32*)(param_1 + 0xe4)) & 0xffff) -
                    *(f32*)(*(s32*)(param_1 + 0xf8) + param_2 * 4);
        uVar3 = uVar1;
        uVar4 = (s32)fVar5 & 0xffff;
    } else if (iVar2 == 4) {
        uVar4 = *(u16*)(param_1 + 0x10);
        uVar3 = (s32)((f32)((*(u16*)(param_1 + 0x14) +
                             param_2 * ((u32)*(u8*)(param_1 + 0x118) + *(s32*)(param_1 + 0xf0)) +
                             param_5 * *(u8*)(param_1 + 0x118)) & 0xffff) +
                      *(f32*)(param_1 + 0xe4)) & 0xffff;
    } else {
        *param_3 = 0;
        *param_4 = 0;
        return;
    }
    *param_3 = uVar4;
    *param_4 = uVar3;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00157300);
#endif

#ifdef NON_MATCHING
u16* FUN_001574e0(s32 param_1, u32 param_2) {
    s32 iVar4 = *(s32*)(param_1 + 0xe0);
    if (iVar4 == 1) {
        FUN_0028b2c0(0x7fffffff);
        return D_004FF3C8;
    }
    if (iVar4 > 1) {
        if (iVar4 == 2) {
            FUN_0028b2c0(0x7fffffff);
            return D_004FF5C8;
        }
        if (iVar4 == 3) {
            s32 count = 0;
            if (D_0072CB70[0] != 0) {
                u32* piVar2 = D_0072CB70;
                count = 1;
                while (piVar2 += 8, count < 0x14 && *piVar2 != 0) {
                    count++;
                }
            }
            u32 uVar3 = ((count - (param_2 & 0xffff)) - 1) & 0xffff;
            FUN_003af9b8(D_0072CB70[uVar3 * 8 + 0], D_0072CB70[uVar3 * 8 + 1],
                         D_0072CB70[uVar3 * 8 + 2], D_0072CB70[uVar3 * 8 + 3],
                         D_0072CB70[uVar3 * 8 + 4], D_0072CB70[uVar3 * 8 + 5],
                         D_0072CB70[uVar3 * 8 + 6], D_004FF5C8);
            FUN_003aff20(D_004FF5C8);
            FUN_003afbe0(D_004FF5C8, D_0072CB70[uVar3 * 8 + 7]);
            return D_004FF5C8;
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_001574e0);
#endif

#ifdef NON_MATCHING
u32 FUN_00157628(s32 param_1) {
    s32 iVar1 = *(s32*)(param_1 + 0xe0);
    if (iVar1 < 3) {
        if (iVar1 < 1) {
            return 0;
        }
        return FUN_0028b2c0(0x7fffffff) & 0xffff;
    }
    if (iVar1 == 3) {
        s32 uVar2 = 0;
        if (D_0072CB70[0] != 0) {
            u32* piVar3 = D_0072CB70;
            uVar2 = 1;
            while (piVar3 += 8, uVar2 < 0x14 && *piVar3 != 0) {
                uVar2++;
            }
        }
        return (u32)uVar2 & 0xffff;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00157628);
#endif

#ifdef NON_MATCHING
f32 FUN_001576b0(void* param_1, u16 param_2) {
    u8 auStack_20[16];
    void* uVar1 = FUN_001574e0((s32)param_1, param_2);
    FUN_0017a818(0.0f, 0.0f, 478.0f, 270.0f, auStack_20);
    s32 iVar2 = FUN_003f4280(uVar1, 0, 0, auStack_20, 1);
    return (f32)iVar2;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_001576b0);
#endif

#ifdef NON_MATCHING
f32 FUN_00157720(void* param_1, u32 param_2) {
    u32 uVar1 = 0;
    f32 fVar3 = 0.0f;
    if ((param_2 & 0xffff) != 0) {
        do {
            f32 fVar2 = FUN_001576b0(param_1, uVar1 & 0xffff);
            uVar1++;
            fVar3 += fVar2 + (f32)*(s32*)((u8*)param_1 + 0xf0);
        } while ((s32)uVar1 < (s32)(param_2 & 0xffff));
    }
    return fVar3;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00157720);
#endif

static inline void vec_push_u32(s32* vec_base, u32 val) {
    u32* cur = (u32*)vec_base[1];
    if (cur == (u32*)vec_base[3]) {
        s32 count = 1;
        s32 old_len = ((s32)cur - vec_base[0]) >> 2;
        s32 inc = old_len != 0 ? old_len : count;
        u32 new_bytes = (old_len + inc) * 4;
        u32* new_buf;
        if (old_len + inc == 0) {
            new_buf = NULL;
            new_bytes = 0;
        } else if (new_bytes < 0x101) {
            new_buf = (u32*)FUN_0046fc98(new_bytes);
        } else {
            new_buf = (u32*)FUN_002bd148(new_bytes);
        }
        u32* old_buf = (u32*)vec_base[0];
        if (cur == old_buf) {
            cur = new_buf;
        } else {
            s32 bytes = (s32)cur - (s32)old_buf;
            s32 dst = FUN_0045cebc(new_buf, old_buf, bytes);
            cur = (u32*)(dst + bytes);
        }
        for (s32 i = count; i != 0; i--) {
            *cur++ = val;
        }
        free_vec_buf(vec_base[0], vec_base[3]);
        vec_base[0] = (s32)new_buf;
        vec_base[1] = (s32)cur;
        vec_base[3] = (s32)new_buf + new_bytes;
    } else {
        if (cur != NULL) {
            *cur = val;
        }
        vec_base[1] = (s32)(cur + 1);
    }
}

#ifdef NON_MATCHING
void FUN_00157798(void* param_1) {
    u8* iVar10 = (u8*)param_1;
    u32 uVar9 = 0;
    FUN_00411d88(param_1);
    *(u32*)(iVar10 + 0xfc) = *(u32*)(iVar10 + 0xf8);
    u32 lVar5 = FUN_00157628((s32)param_1);
    *(u32*)(iVar10 + 0xf4) = lVar5;
    if (lVar5 != 0) {
        do {
            f32 fval = FUN_00157720(param_1, uVar9 & 0xffff);
            u32 uval;
            *(f32*)&uval = fval;
            vec_push_u32((s32*)(iVar10 + 0xf8), uval);
            uVar9++;
        } while (uVar9 < *(u32*)(iVar10 + 0xf4));
    }
    *(u32*)(iVar10 + 0x10c) = *(u32*)(iVar10 + 0x108);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00157798);
#endif

#ifdef NON_MATCHING
void FUN_00157988(s32 param_1) {
    bool bVar1 = false, bVar2 = false, bVar3 = false, bVar4 = false;
    f32 fVar8 = *(f32*)(param_1 + 0xec);
    if (D_00487A60 != 0) {
        return;
    }
    f32 fVar7 = 5.0f;
    s32 iVar5 = FUN_00285858(FUN_002852a8(0));
    if (fVar7 < (f32)iVar5) {
        bVar4 = true;
        iVar5 = FUN_00285858(FUN_002852a8(0));
        fVar8 = fVar8 * 0.028455283f * ((f32)iVar5 - fVar7);
    } else {
        iVar5 = FUN_00285858(FUN_002852a8(0));
        if ((f32)iVar5 < -5.0f) {
            bVar3 = true;
            iVar5 = FUN_00285858(FUN_002852a8(0));
            fVar8 = fVar8 * 0.028455283f * ((f32)iVar5 + fVar7);
        } else {
            iVar5 = FUN_00285700(FUN_002852a8(0));
            if (fVar7 < (f32)iVar5) {
                bVar2 = true;
                iVar5 = FUN_00285700(FUN_002852a8(0));
                fVar8 = fVar8 * 0.028455283f * ((f32)iVar5 - fVar7);
            } else {
                iVar5 = FUN_00285700(FUN_002852a8(0));
                if (-5.0f <= (f32)iVar5) {
                    if (*(s16*)(FUN_002852a8(0) + 0x14) != 0) {
                        bVar4 = true;
                    } else if (*(s16*)(FUN_002852a8(0) + 0x12) != 0) {
                        bVar3 = true;
                        fVar8 = -fVar8;
                    } else if (*(s16*)(FUN_002852a8(0) + 0x16) != 0) {
                        bVar2 = true;
                    } else {
                        bVar1 = *(s16*)(FUN_002852a8(0) + 0x18) != 0;
                    }
                } else {
                    bVar1 = true;
                    iVar5 = FUN_00285700(FUN_002852a8(0));
                    fVar8 = fVar8 * 0.028455283f * ((f32)iVar5 + fVar7);
                }
            }
        }
    }
    iVar5 = *(s32*)(param_1 + 0xdc);
    if (iVar5 >= 0) {
        if (iVar5 < 2) {
            if (!bVar2 && !bVar1) return;
        } else {
            if (iVar5 > 4) return;
            if (!bVar3 && !bVar4) return;
        }
        *(f32*)(param_1 + 0xe4) -= fVar8;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00157988);
#endif

#ifdef NON_MATCHING
void FUN_00157c28(void* param_1) {
    u8 auStack_80[16];
    FUN_00411d88(param_1);
    u8* iVar13 = (u8*)param_1;
    FUN_0017a818(
        (f32)*(s32*)(iVar13 + 0x10), (f32)*(s32*)(iVar13 + 0x14),
        (f32)*(s32*)(iVar13 + 0x10) + (f32)*(s32*)(iVar13 + 0x18),
        (f32)*(s32*)(iVar13 + 0x14) + (f32)*(s32*)(iVar13 + 0x1c),
        auStack_80);
    *(u32*)(iVar13 + 0x120) = *(u32*)(iVar13 + 0x11c);
    if (*(s32*)(iVar13 + 0xf4) == 0) {
        u32 lVar9 = FUN_00157628((s32)param_1);
        *(u32*)(iVar13 + 0xf4) = lVar9;
        if (lVar9 == 0) {
            vec_push_u32((s32*)(iVar13 + 0x11c), 0);
            return;
        }
    }
    u32 uVar3 = 0;
    if (*(u32*)(iVar13 + 0xf4) != 0) {
        do {
            void* uVar10 = FUN_001574e0((s32)param_1, uVar3 & 0xffff);
            s32 lVar9 = FUN_003f4308(uVar10, *(u32*)(iVar13 + 0x10), auStack_80, 1);
            if (lVar9 > 0) {
                lVar9--;
            }
            vec_push_u32((s32*)(iVar13 + 0x11c), (u32)lVar9);
            uVar3++;
        } while (uVar3 < *(u32*)(iVar13 + 0xf4));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00157c28);
#endif

#ifdef NON_MATCHING
void func_00157FB0(s32* param_1) {
    param_1[0x120 / 4] = param_1[0x11c / 4];
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", func_00157FB0);
#endif

// Forward declarations for sound bank functions in this unit
s32 FUN_00158de0(void* param_1, s32 param_2, u16 param_3);
s32 FUN_00158eb0(void* param_1, s32 param_2, u16 param_3);
s32 func_00158F68(void* param_1, s32 param_2, u16 param_3);
s32 FUN_00159088(void* param_1, s32 param_2, u16 param_3);
s32 FUN_00159200(void* param_1, s32 param_2, u16 param_3);
s32 FUN_00159378(void* param_1, s32 param_2, u16 param_3);
s32 FUN_00159450(void* param_1, s32 param_2, u16 param_3);
s32 FUN_001595c8(void* param_1, s32 param_2, u16 param_3);
s32 FUN_00159740(void* param_1, s32 param_2, u16 param_3);
s32 FUN_001598b8(void* param_1, s32 param_2, u16 param_3);
s32 FUN_00159a30(void* param_1, s32 param_2, u16 param_3);
s32 FUN_00159ba8(void* param_1, s32 param_2, u16 param_3);
s32 FUN_00159d20(void* param_1, s32 param_2, u16 param_3);
s32 FUN_00159e98(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015a010(void* param_1, s32 param_2, u16 param_3);
s32 func_0015A188(void* param_1, s32 param_2, u16 param_3);
s32 func_0015A2F0(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015a460(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015a580(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015a6f8(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015a870(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015a9e8(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015ab60(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015acd8(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015ae50(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015afc8(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015b140(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015b2b8(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015b430(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015b5a8(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015b680(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015b7f8(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015b970(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015ba48(void* param_1, s32 param_2, u16 param_3);
s32 func_0015BB68(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015bca0(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015bdc0(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015bef0(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015c010(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015c148(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015c2b0(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015c428(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015c4f8(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015c5c8(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015c698(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015c800(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015c970(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015ca40(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015cb10(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015cbf0(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015cc80(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015cdd0(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015cea0(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015d018(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015d1a0(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015d270(void* param_1, s32 param_2, u16 param_3);
s32 func_0015D340(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015d428(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015d510(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015d688(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015d7e8(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015d960(void* param_1, s32 param_2, u16 param_3);
s32 FUN_0015dad8(void* param_1, s32 param_2, u16 param_3);

#ifdef NON_MATCHING
s32 FUN_00157fc0(void* param_1, s32 param_2, u16 param_3) {
    switch (*(s16*)(param_2 + 0x56)) {
    case 0xd: return FUN_0015cc80(param_1, param_2, param_3);
    case 0xe: return FUN_00164d78(param_1, param_2, param_3);
    case 0x10: return FUN_0015e3a8(param_1, param_2, param_3);
    case 0x11: return FUN_0015d7e8(param_1, param_2, param_3);
    case 0x12: return FUN_0015f608(param_1, param_2, param_3);
    case 0x13: return FUN_0015eed8(param_1, param_2, param_3);
    case 0x14: return FUN_0015e230(param_1, param_2, param_3);
    case 0x15: return FUN_0015d688(param_1, param_2, param_3);
    case 0x16: return FUN_0015f490(param_1, param_2, param_3);
    case 0x17: return FUN_0015ed60(param_1, param_2, param_3);
    case 0x18: return FUN_0015dad8(param_1, param_2, param_3);
    case 0x19: return FUN_0015d510(param_1, param_2, param_3);
    case 0x1a: return FUN_0015f318(param_1, param_2, param_3);
    case 0x1b: return FUN_0015ea70(param_1, param_2, param_3);
    case 0x1c: return FUN_0015dc50(param_1, param_2, param_3);
    case 0x1d: return FUN_0015df40(param_1, param_2, param_3);
    case 0x1e: return FUN_0015ddc8(param_1, param_2, param_3);
    case 0x1f: return FUN_0015e0b8(param_1, param_2, param_3);
    case 0x20: return FUN_0015d960(param_1, param_2, param_3);
    case 0x21: return FUN_0015f028(param_1, param_2, param_3);
    case 0x22: return FUN_0015f1a0(param_1, param_2, param_3);
    case 0x23: return FUN_0015ebe8(param_1, param_2, param_3);
    case 0x24: return FUN_0015a6f8(param_1, param_2, param_3);
    case 0x25: return FUN_0015afc8(param_1, param_2, param_3);
    case 0x26: return FUN_00159e98(param_1, param_2, param_3);
    case 0x27: return FUN_00159740(param_1, param_2, param_3);
    case 0x28: return FUN_0015b430(param_1, param_2, param_3);
    case 0x29: return FUN_0015a870(param_1, param_2, param_3);
    case 0x2a: return FUN_00159d20(param_1, param_2, param_3);
    case 0x2b: return FUN_001595c8(param_1, param_2, param_3);
    case 0x2c: return FUN_0015b2b8(param_1, param_2, param_3);
    case 0x2d: return FUN_00159a30(param_1, param_2, param_3);
    case 0x2e: return FUN_0015acd8(param_1, param_2, param_3);
    case 0x2f: return FUN_00159450(param_1, param_2, param_3);
    case 0x30: return FUN_0015a580(param_1, param_2, param_3);
    case 0x31: return FUN_0015ae50(param_1, param_2, param_3);
    case 0x32: return FUN_00159ba8(param_1, param_2, param_3);
    case 0x33: return FUN_001598b8(param_1, param_2, param_3);
    case 0x34: return FUN_0015a9e8(param_1, param_2, param_3);
    case 0x35: return FUN_0015b140(param_1, param_2, param_3);
    case 0x36: return FUN_0015ab60(param_1, param_2, param_3);
    case 0x37: return FUN_00165c00(param_1, param_2, param_3);
    case 0x38: return FUN_00164c00(param_1, param_2, param_3);
    case 0x39: return FUN_00163d60(param_1, param_2, param_3);
    case 0x3a: return FUN_001667c0(param_1, param_2, param_3);
    case 0x3b: return FUN_00165620(param_1, param_2, param_3);
    case 0x3c: return FUN_001647a8(param_1, param_2, param_3);
    case 0x3d: return FUN_00163a70(param_1, param_2, param_3);
    case 0x3e: return FUN_001664d0(param_1, param_2, param_3);
    case 0x3f: return FUN_001654a8(param_1, param_2, param_3);
    case 0x40: return FUN_00164050(param_1, param_2, param_3);
    case 0x41: return FUN_00165910(param_1, param_2, param_3);
    case 0x42: return FUN_00163780(param_1, param_2, param_3);
    case 0x43: return FUN_00164ef0(param_1, param_2, param_3);
    case 0x44: return FUN_00165d78(param_1, param_2, param_3);
    case 0x45: return FUN_001638f8(param_1, param_2, param_3);
    case 0x46: return FUN_00165330(param_1, param_2, param_3);
    case 0x47: return FUN_001644b8(param_1, param_2, param_3);
    case 0x48: return FUN_001661e0(param_1, param_2, param_3);
    case 0x49: return FUN_001641c8(param_1, param_2, param_3);
    case 0x4a: return FUN_00165a88(param_1, param_2, param_3);
    case 0x4b: return FUN_00165068(param_1, param_2, param_3);
    case 0x4d: return FUN_00163ed8(param_1, param_2, param_3);
    case 0x4e: return FUN_00165798(param_1, param_2, param_3);
    case 0x50: return FUN_00166358(param_1, param_2, param_3);
    case 0x51: return FUN_001651e0(param_1, param_2, param_3);
    case 0x52: return FUN_00164340(param_1, param_2, param_3);
    case 0x53: return FUN_00166068(param_1, param_2, param_3);
    case 0x54: return FUN_00164a98(param_1, param_2, param_3);
    case 0x55: return FUN_00166648(param_1, param_2, param_3);
    case 0x56: return FUN_00164920(param_1, param_2, param_3);
    case 0x57: return FUN_00163be8(param_1, param_2, param_3);
    case 0x58: return FUN_0015fae0(param_1, param_2, param_3);
    case 0x59: return FUN_0015fc58(param_1, param_2, param_3);
    case 0x5a: return FUN_0015fea0(param_1, param_2, param_3);
    case 0x5b: return FUN_00160018(param_1, param_2, param_3);
    case 0x5c: return FUN_0015c148(param_1, param_2, param_3);
    case 0x5d: return FUN_0015c2b0(param_1, param_2, param_3);
    case 0x5e: return FUN_0015b680(param_1, param_2, param_3);
    case 0x5f: return FUN_0015b7f8(param_1, param_2, param_3);
    case 0x61: return FUN_00159088(param_1, param_2, param_3);
    case 0x62: return FUN_00159200(param_1, param_2, param_3);
    case 0x63: return FUN_00160f28(param_1, param_2, param_3);
    case 0x64: return FUN_001610a0(param_1, param_2, param_3);
    case 0x65: return FUN_0015a010(param_1, param_2, param_3);
    case 0x67: return FUN_00160268(param_1, param_2, param_3);
    case 0x68: return FUN_001603e0(param_1, param_2, param_3);
    case 0x6a: return FUN_0015e698(param_1, param_2, param_3);
    case 0x6b: return FUN_0015e520(param_1, param_2, param_3);
    case 0x6d: return FUN_0015c698(param_1, param_2, param_3);
    case 0x6e: return FUN_0015c800(param_1, param_2, param_3);
    case 0x6f: return FUN_0015cea0(param_1, param_2, param_3);
    case 0x70: return FUN_0015d018(param_1, param_2, param_3);
    case 0x71: return FUN_00160610(param_1, param_2, param_3);
    case 0x72: return FUN_00160788(param_1, param_2, param_3);
    case 0x77: return FUN_0015a460(param_1, param_2, param_3);
    case 0x78: return FUN_00158de0(param_1, param_2, param_3);
    case 0x79: return FUN_00158eb0(param_1, param_2, param_3);
    case 0x7a: return FUN_00159378(param_1, param_2, param_3);
    case 0x7c: return FUN_0015cdd0(param_1, param_2, param_3);
    case 0x80: return FUN_0015c5c8(param_1, param_2, param_3);
    case 0x87: return FUN_0015f868(param_1, param_2, param_3);
    case 0x8a: return FUN_0015fdd0(param_1, param_2, param_3);
    case 0x8e: return FUN_00160198(param_1, param_2, param_3);
    case 0x8f: return FUN_00160540(param_1, param_2, param_3);
    case 0x92: return FUN_00160be0(param_1, param_2, param_3);
    case 0x93: return FUN_00160b10(param_1, param_2, param_3);
    case 0x94: return FUN_00160d80(param_1, param_2, param_3);
    case 0x95: return FUN_00160cb0(param_1, param_2, param_3);
    case 0x99: return FUN_00162358(param_1, param_2, param_3);
    case 0x2710: return FUN_00163058(param_1, param_2, param_3);
    case 0x2711: return FUN_00163208(param_1, param_2, param_3);
    case 0x2712: return FUN_001633b0(param_1, param_2, param_3);
    case 0x2713: return FUN_00163548(param_1, param_2, param_3);
    case 0x2714: return FUN_00162a28(param_1, param_2, param_3);
    case 0x2715: return FUN_00162bc0(param_1, param_2, param_3);
    case 0x2716: return FUN_00162d68(param_1, param_2, param_3);
    case 0x2717: return FUN_00162ef8(param_1, param_2, param_3);
    case 0x2718: return FUN_00162438(param_1, param_2, param_3);
    case 0x2719: return FUN_001625e0(param_1, param_2, param_3);
    case 0x271a: return FUN_00162760(param_1, param_2, param_3);
    case 0x271b: return FUN_001628e0(param_1, param_2, param_3);
    case 0x271c: return FUN_00161218(param_1, param_2, param_3);
    case 0x271d: return FUN_00161270(param_1, param_2, param_3);
    case 0x271e: return FUN_001612c8(param_1, param_2, param_3);
    case 0x271f: return FUN_00161320(param_1, param_2, param_3);
    case 0x2720: return FUN_00166938(param_1, param_2, param_3);
    default: return D_00481910 + 0x1752;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00157fc0);
#endif

static inline s32 sfx_lookup(s32 param_2, u32 soundId, s32 flags) {
    s32 out;
    FUN_001c87d8(D_00514A90, &out, (void*)(param_2 + 0x6bc), soundId, flags);
    return out;
}

#ifdef NON_MATCHING
s32 FUN_00158de0(void* param_1, s32 param_2, u16 param_3) {
    u32 id;
    if (param_3 == 0x89) id = 0x128;
    else if (param_3 == 0x77) id = 299;
    else if (param_3 == 0x8f) id = 0x125;
    else if (param_3 == 0x9f) id = 0x12e;
    else return FUN_001c2d08(D_00514A90);
    return sfx_lookup(param_2, id, 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00158de0);
#endif

#ifdef NON_MATCHING
s32 FUN_00158eb0(void* param_1, s32 param_2, u16 param_3) {
    if (param_3 == 0x89) return sfx_lookup(param_2, 0x133, 3);
    if (param_3 == 0x77) return sfx_lookup(param_2, 0x136, 2);
    if (param_3 == 0x8f) return sfx_lookup(param_2, 0x131, 2);
    return FUN_001c2d08(D_00514A90);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00158eb0);
#endif

#ifdef NON_MATCHING
s32 func_00158F68(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x6d: return sfx_lookup(param_2, 0x16d, 2);
    case 0x73: return sfx_lookup(param_2, 0x186, 6);
    case 0x76: return sfx_lookup(param_2, 0x17d, 3);
    case 0x86: return sfx_lookup(param_2, 0x172, 6);
    case 0x89: return sfx_lookup(param_2, 0x17a, 3);
    case 0x8d: return sfx_lookup(param_2, 0x178, 2);
    case 0x9b: return sfx_lookup(param_2, 0x16f, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", func_00158F68);
#endif

#ifdef NON_MATCHING
s32 FUN_00159088(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x14b, 2);
    case 0x7a: return sfx_lookup(param_2, 0x14d, 3);
    case 0x89: return sfx_lookup(param_2, 0x145, 3);
    case 0x8d: return sfx_lookup(param_2, 0x141, 2);
    case 0x8f: return sfx_lookup(param_2, 0x13f, 2);
    case 0x91: return sfx_lookup(param_2, 0x143, 2);
    case 0x9a: return sfx_lookup(param_2, 0x150, 1);
    case 0x9b: return sfx_lookup(param_2, 0x138, 3);
    case 0x9c: return sfx_lookup(param_2, 0x13b, 4);
    case 0x9e: return sfx_lookup(param_2, 0x148, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00159088);
#endif

#ifdef NON_MATCHING
s32 FUN_00159200(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x164, 2);
    case 0x7a: return sfx_lookup(param_2, 0x166, 3);
    case 0x89: return sfx_lookup(param_2, 0x15e, 3);
    case 0x8d: return sfx_lookup(param_2, 0x15a, 2);
    case 0x8f: return sfx_lookup(param_2, 0x158, 2);
    case 0x91: return sfx_lookup(param_2, 0x15c, 2);
    case 0x9a: return sfx_lookup(param_2, 0x16b, 1);
    case 0x9b: return sfx_lookup(param_2, 0x151, 3);
    case 0x9c: return sfx_lookup(param_2, 0x154, 4);
    case 0x9e: return sfx_lookup(param_2, 0x161, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00159200);
#endif

#ifdef NON_MATCHING
s32 FUN_00159378(void* param_1, s32 param_2, u16 param_3) {
    if (param_3 == 0x89) return sfx_lookup(param_2, 0x18e, 3);
    if (param_3 == 0x77) return sfx_lookup(param_2, 0x191, 2);
    if (param_3 == 0x8f) return sfx_lookup(param_2, 0x18c, 2);
    if (param_3 == 0x9f) return sfx_lookup(param_2, 0x193, 2);
    return FUN_001c2d08(D_00514A90);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00159378);
#endif

#ifdef NON_MATCHING
s32 FUN_00159450(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x1a8, 2);
    case 0x7a: return sfx_lookup(param_2, 0x1aa, 3);
    case 0x89: return sfx_lookup(param_2, 0x1a2, 3);
    case 0x8d: return sfx_lookup(param_2, 0x19e, 2);
    case 0x8f: return sfx_lookup(param_2, 0x19c, 2);
    case 0x91: return sfx_lookup(param_2, 0x1a0, 2);
    case 0x9a: return sfx_lookup(param_2, 0x1ad, 1);
    case 0x9b: return sfx_lookup(param_2, 0x195, 3);
    case 0x9c: return sfx_lookup(param_2, 0x198, 4);
    case 0x9e: return sfx_lookup(param_2, 0x1a5, 3);
    default: return FUN_001c2de0(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00159450);
#endif

#ifdef NON_MATCHING
s32 FUN_001595c8(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x1c0, 2);
    case 0x7a: return sfx_lookup(param_2, 0x1c2, 3);
    case 0x89: return sfx_lookup(param_2, 0x1bb, 3);
    case 0x8d: return sfx_lookup(param_2, 0x1b7, 2);
    case 0x8f: return sfx_lookup(param_2, 0x1b5, 2);
    case 0x91: return sfx_lookup(param_2, 0x1b9, 2);
    case 0x9a: return sfx_lookup(param_2, 0x1c5, 1);
    case 0x9b: return sfx_lookup(param_2, 0x1ae, 3);
    case 0x9c: return sfx_lookup(param_2, 0x1b1, 4);
    case 0x9e: return sfx_lookup(param_2, 0x1be, 2);
    default: return FUN_001c2de0(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_001595c8);
#endif

#ifdef NON_MATCHING
s32 FUN_00159740(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x1d9, 2);
    case 0x7a: return sfx_lookup(param_2, 0x1db, 3);
    case 0x89: return sfx_lookup(param_2, 0x1d3, 3);
    case 0x8d: return sfx_lookup(param_2, 0x1cf, 2);
    case 0x8f: return sfx_lookup(param_2, 0x1cd, 2);
    case 0x91: return sfx_lookup(param_2, 0x1d1, 2);
    case 0x9a: return sfx_lookup(param_2, 0x1de, 1);
    case 0x9b: return sfx_lookup(param_2, 0x1c6, 3);
    case 0x9c: return sfx_lookup(param_2, 0x1c9, 4);
    case 0x9e: return sfx_lookup(param_2, 0x1d6, 3);
    default: return FUN_001c2de0(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00159740);
#endif

#ifdef NON_MATCHING
s32 FUN_001598b8(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x1f1, 2);
    case 0x7a: return sfx_lookup(param_2, 499, 3);
    case 0x89: return sfx_lookup(param_2, 0x1ec, 3);
    case 0x8d: return sfx_lookup(param_2, 0x1e8, 2);
    case 0x8f: return sfx_lookup(param_2, 0x1e6, 2);
    case 0x91: return sfx_lookup(param_2, 0x1ea, 2);
    case 0x9a: return sfx_lookup(param_2, 0x1f6, 1);
    case 0x9b: return sfx_lookup(param_2, 0x1df, 3);
    case 0x9c: return sfx_lookup(param_2, 0x1e2, 4);
    case 0x9e: return sfx_lookup(param_2, 0x1ef, 2);
    default: return FUN_001c2de0(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_001598b8);
#endif

#ifdef NON_MATCHING
s32 FUN_00159a30(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x20a, 2);
    case 0x7a: return sfx_lookup(param_2, 0x20c, 3);
    case 0x89: return sfx_lookup(param_2, 0x204, 3);
    case 0x8d: return sfx_lookup(param_2, 0x200, 2);
    case 0x8f: return sfx_lookup(param_2, 0x1fe, 2);
    case 0x91: return sfx_lookup(param_2, 0x202, 2);
    case 0x9a: return sfx_lookup(param_2, 0x20f, 1);
    case 0x9b: return sfx_lookup(param_2, 0x1f7, 3);
    case 0x9c: return sfx_lookup(param_2, 0x1fa, 4);
    case 0x9e: return sfx_lookup(param_2, 0x207, 3);
    default: return FUN_001c2de0(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00159a30);
#endif

#ifdef NON_MATCHING
s32 FUN_00159ba8(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x222, 2);
    case 0x7a: return sfx_lookup(param_2, 0x224, 3);
    case 0x89: return sfx_lookup(param_2, 0x21d, 3);
    case 0x8d: return sfx_lookup(param_2, 0x219, 2);
    case 0x8f: return sfx_lookup(param_2, 0x217, 2);
    case 0x91: return sfx_lookup(param_2, 0x21b, 2);
    case 0x9a: return sfx_lookup(param_2, 0x227, 1);
    case 0x9b: return sfx_lookup(param_2, 0x210, 3);
    case 0x9c: return sfx_lookup(param_2, 0x213, 4);
    case 0x9e: return sfx_lookup(param_2, 0x220, 2);
    default: return FUN_001c2de0(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00159ba8);
#endif

#ifdef NON_MATCHING
s32 FUN_00159d20(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x23b, 2);
    case 0x7a: return sfx_lookup(param_2, 0x23d, 3);
    case 0x89: return sfx_lookup(param_2, 0x235, 3);
    case 0x8d: return sfx_lookup(param_2, 0x231, 2);
    case 0x8f: return sfx_lookup(param_2, 0x22f, 2);
    case 0x91: return sfx_lookup(param_2, 0x233, 2);
    case 0x9a: return sfx_lookup(param_2, 0x240, 1);
    case 0x9b: return sfx_lookup(param_2, 0x228, 3);
    case 0x9c: return sfx_lookup(param_2, 0x22b, 4);
    case 0x9e: return sfx_lookup(param_2, 0x238, 3);
    default: return FUN_001c2de0(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00159d20);
#endif

#ifdef NON_MATCHING
s32 FUN_00159e98(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x253, 2);
    case 0x7a: return sfx_lookup(param_2, 0x255, 3);
    case 0x89: return sfx_lookup(param_2, 0x24e, 3);
    case 0x8d: return sfx_lookup(param_2, 0x24a, 2);
    case 0x8f: return sfx_lookup(param_2, 0x248, 2);
    case 0x91: return sfx_lookup(param_2, 0x24c, 2);
    case 0x9a: return sfx_lookup(param_2, 600, 1);
    case 0x9b: return sfx_lookup(param_2, 0x241, 3);
    case 0x9c: return sfx_lookup(param_2, 0x244, 4);
    case 0x9e: return sfx_lookup(param_2, 0x251, 2);
    default: return FUN_001c2de0(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00159e98);
#endif

#ifdef NON_MATCHING
s32 FUN_0015a010(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x26e, 2);
    case 0x7a: return sfx_lookup(param_2, 0x270, 3);
    case 0x89: return sfx_lookup(param_2, 0x268, 3);
    case 0x8d: return sfx_lookup(param_2, 0x264, 2);
    case 0x8f: return sfx_lookup(param_2, 0x261, 3);
    case 0x91: return sfx_lookup(param_2, 0x266, 2);
    case 0x9a: return sfx_lookup(param_2, 0x273, 1);
    case 0x9b: return sfx_lookup(param_2, 0x259, 4);
    case 0x9c: return sfx_lookup(param_2, 0x25d, 4);
    case 0x9e: return sfx_lookup(param_2, 0x26b, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015a010);
#endif

#ifdef NON_MATCHING
s32 func_0015A188(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x286, 2);
    case 0x7a: return sfx_lookup(param_2, 0x288, 3);
    case 0x89: return sfx_lookup(param_2, 0x280, 3);
    case 0x8d: return sfx_lookup(param_2, 0x27c, 2);
    case 0x8f: return sfx_lookup(param_2, 0x27a, 2);
    case 0x91: return sfx_lookup(param_2, 0x27e, 2);
    case 0x9a: return sfx_lookup(param_2, 0x28b, 1);
    case 0x9b: return sfx_lookup(param_2, 0x274, 3);
    case 0x9c: return sfx_lookup(param_2, 0x277, 3);
    case 0x9e: return sfx_lookup(param_2, 0x283, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015A188);
#endif

#ifdef NON_MATCHING
s32 func_0015A2F0(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x29c, 2);
    case 0x7a: return sfx_lookup(param_2, 0x29e, 3);
    case 0x89: return sfx_lookup(param_2, 0x299, 3);
    case 0x8d: return sfx_lookup(param_2, 0x295, 2);
    case 0x8f: return sfx_lookup(param_2, 0x293, 2);
    case 0x91: return sfx_lookup(param_2, 0x297, 2);
    case 0x9a: return sfx_lookup(param_2, 0x2a1, 1);
    case 0x9b: return sfx_lookup(param_2, 0x28c, 3);
    case 0x9c: return sfx_lookup(param_2, 0x28f, 4);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015A2F0);
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015A450);
#endif

#ifdef NON_MATCHING
s32 FUN_0015a460(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x6d: return sfx_lookup(param_2, 0x2ba, 2);
    case 0x73: return sfx_lookup(param_2, 0x2cc, 6);
    case 0x89: return sfx_lookup(param_2, 0x2c7, 2);
    case 0x8d: return sfx_lookup(param_2, 0x2c5, 2);
    case 0x8f: return sfx_lookup(param_2, 0x2bf, 6);
    case 0x9b: return sfx_lookup(param_2, 700, 3);
    case 0x9e: return sfx_lookup(param_2, 0x2c9, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015a460);
#endif

#ifdef NON_MATCHING
s32 FUN_0015a580(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x2e5, 2);
    case 0x7a: return sfx_lookup(param_2, 0x2e7, 3);
    case 0x89: return sfx_lookup(param_2, 0x2df, 3);
    case 0x8d: return sfx_lookup(param_2, 0x2db, 2);
    case 0x8f: return sfx_lookup(param_2, 0x2d9, 2);
    case 0x91: return sfx_lookup(param_2, 0x2dd, 2);
    case 0x9a: return sfx_lookup(param_2, 0x2ea, 1);
    case 0x9b: return sfx_lookup(param_2, 0x2d2, 3);
    case 0x9c: return sfx_lookup(param_2, 0x2d5, 4);
    case 0x9e: return sfx_lookup(param_2, 0x2e2, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015a580);
#endif

#ifdef NON_MATCHING
s32 FUN_0015a6f8(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x2fe, 2);
    case 0x7a: return sfx_lookup(param_2, 0x300, 3);
    case 0x89: return sfx_lookup(param_2, 0x2f8, 3);
    case 0x8d: return sfx_lookup(param_2, 0x2f4, 2);
    case 0x8f: return sfx_lookup(param_2, 0x2f2, 2);
    case 0x91: return sfx_lookup(param_2, 0x2f6, 2);
    case 0x9a: return sfx_lookup(param_2, 0x303, 1);
    case 0x9b: return sfx_lookup(param_2, 0x2eb, 3);
    case 0x9c: return sfx_lookup(param_2, 0x2ee, 4);
    case 0x9e: return sfx_lookup(param_2, 0x2fb, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015a6f8);
#endif

#ifdef NON_MATCHING
s32 FUN_0015a870(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x317, 2);
    case 0x7a: return sfx_lookup(param_2, 0x319, 3);
    case 0x89: return sfx_lookup(param_2, 0x311, 3);
    case 0x8d: return sfx_lookup(param_2, 0x30d, 2);
    case 0x8f: return sfx_lookup(param_2, 0x30b, 2);
    case 0x91: return sfx_lookup(param_2, 0x30f, 2);
    case 0x9a: return sfx_lookup(param_2, 0x31c, 1);
    case 0x9b: return sfx_lookup(param_2, 0x304, 3);
    case 0x9c: return sfx_lookup(param_2, 0x307, 4);
    case 0x9e: return sfx_lookup(param_2, 0x314, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015a870);
#endif

#ifdef NON_MATCHING
s32 FUN_0015a9e8(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x330, 2);
    case 0x7a: return sfx_lookup(param_2, 0x332, 3);
    case 0x89: return sfx_lookup(param_2, 0x32a, 3);
    case 0x8d: return sfx_lookup(param_2, 0x326, 2);
    case 0x8f: return sfx_lookup(param_2, 0x324, 2);
    case 0x91: return sfx_lookup(param_2, 0x328, 2);
    case 0x9a: return sfx_lookup(param_2, 0x335, 1);
    case 0x9b: return sfx_lookup(param_2, 0x31d, 3);
    case 0x9c: return sfx_lookup(param_2, 800, 4);
    case 0x9e: return sfx_lookup(param_2, 0x32d, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015a9e8);
#endif

#ifdef NON_MATCHING
s32 FUN_0015ab60(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x348, 2);
    case 0x7a: return sfx_lookup(param_2, 0x34a, 3);
    case 0x89: return sfx_lookup(param_2, 0x342, 3);
    case 0x8d: return sfx_lookup(param_2, 0x33e, 2);
    case 0x8f: return sfx_lookup(param_2, 0x33c, 2);
    case 0x91: return sfx_lookup(param_2, 0x340, 2);
    case 0x9a: return sfx_lookup(param_2, 0x34d, 1);
    case 0x9b: return sfx_lookup(param_2, 0x336, 2);
    case 0x9c: return sfx_lookup(param_2, 0x338, 4);
    case 0x9e: return sfx_lookup(param_2, 0x345, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015ab60);
#endif

#ifdef NON_MATCHING
s32 FUN_0015acd8(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x361, 2);
    case 0x7a: return sfx_lookup(param_2, 0x363, 3);
    case 0x89: return sfx_lookup(param_2, 0x35b, 3);
    case 0x8d: return sfx_lookup(param_2, 0x357, 2);
    case 0x8f: return sfx_lookup(param_2, 0x355, 2);
    case 0x91: return sfx_lookup(param_2, 0x359, 2);
    case 0x9a: return sfx_lookup(param_2, 0x366, 1);
    case 0x9b: return sfx_lookup(param_2, 0x34e, 3);
    case 0x9c: return sfx_lookup(param_2, 0x351, 4);
    case 0x9e: return sfx_lookup(param_2, 0x35e, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015acd8);
#endif

#ifdef NON_MATCHING
s32 FUN_0015ae50(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x37a, 2);
    case 0x7a: return sfx_lookup(param_2, 0x37c, 3);
    case 0x89: return sfx_lookup(param_2, 0x374, 3);
    case 0x8d: return sfx_lookup(param_2, 0x370, 2);
    case 0x8f: return sfx_lookup(param_2, 0x36e, 2);
    case 0x91: return sfx_lookup(param_2, 0x372, 2);
    case 0x9a: return sfx_lookup(param_2, 0x37f, 1);
    case 0x9b: return sfx_lookup(param_2, 0x367, 3);
    case 0x9c: return sfx_lookup(param_2, 0x36a, 4);
    case 0x9e: return sfx_lookup(param_2, 0x377, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015ae50);
#endif

#ifdef NON_MATCHING
s32 FUN_0015afc8(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x393, 2);
    case 0x7a: return sfx_lookup(param_2, 0x395, 3);
    case 0x89: return sfx_lookup(param_2, 0x38d, 3);
    case 0x8d: return sfx_lookup(param_2, 0x389, 2);
    case 0x8f: return sfx_lookup(param_2, 0x387, 2);
    case 0x91: return sfx_lookup(param_2, 0x38b, 2);
    case 0x9a: return sfx_lookup(param_2, 0x398, 1);
    case 0x9b: return sfx_lookup(param_2, 0x380, 3);
    case 0x9c: return sfx_lookup(param_2, 899, 4);
    case 0x9e: return sfx_lookup(param_2, 0x390, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015afc8);
#endif

#ifdef NON_MATCHING
s32 FUN_0015b140(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x3ac, 2);
    case 0x7a: return sfx_lookup(param_2, 0x3ae, 3);
    case 0x89: return sfx_lookup(param_2, 0x3a6, 3);
    case 0x8d: return sfx_lookup(param_2, 0x3a2, 2);
    case 0x8f: return sfx_lookup(param_2, 0x3a0, 2);
    case 0x91: return sfx_lookup(param_2, 0x3a4, 2);
    case 0x9a: return sfx_lookup(param_2, 0x3b1, 1);
    case 0x9b: return sfx_lookup(param_2, 0x399, 3);
    case 0x9c: return sfx_lookup(param_2, 0x39c, 4);
    case 0x9e: return sfx_lookup(param_2, 0x3a9, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015b140);
#endif

#ifdef NON_MATCHING
s32 FUN_0015b2b8(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x3c5, 2);
    case 0x7a: return sfx_lookup(param_2, 0x3c7, 3);
    case 0x89: return sfx_lookup(param_2, 0x3bf, 3);
    case 0x8d: return sfx_lookup(param_2, 0x3bb, 2);
    case 0x8f: return sfx_lookup(param_2, 0x3b9, 2);
    case 0x91: return sfx_lookup(param_2, 0x3bd, 2);
    case 0x9a: return sfx_lookup(param_2, 0x3ca, 1);
    case 0x9b: return sfx_lookup(param_2, 0x3b2, 3);
    case 0x9c: return sfx_lookup(param_2, 0x3b5, 4);
    case 0x9e: return sfx_lookup(param_2, 0x3c2, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015b2b8);
#endif

#ifdef NON_MATCHING
s32 FUN_0015b430(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x3de, 2);
    case 0x7a: return sfx_lookup(param_2, 0x3e0, 3);
    case 0x89: return sfx_lookup(param_2, 0x3d8, 3);
    case 0x8d: return sfx_lookup(param_2, 0x3d4, 2);
    case 0x8f: return sfx_lookup(param_2, 0x3d2, 2);
    case 0x91: return sfx_lookup(param_2, 0x3d6, 2);
    case 0x9a: return sfx_lookup(param_2, 0x3e3, 1);
    case 0x9b: return sfx_lookup(param_2, 0x3cb, 3);
    case 0x9c: return sfx_lookup(param_2, 0x3ce, 4);
    case 0x9e: return sfx_lookup(param_2, 0x3db, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015b430);
#endif

#ifdef NON_MATCHING
s32 FUN_0015b5a8(void* param_1, s32 param_2, u16 param_3) {
    u32 id;
    if (param_3 == 0x89) id = 999;
    else if (param_3 == 0x77) id = 0x3ea;
    else if (param_3 == 0x8f) id = 0x3e4;
    else if (param_3 == 0x9f) id = 0x3ed;
    else return FUN_001c2d08(D_00514A90);
    return sfx_lookup(param_2, id, 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015b5a8);
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015B678);
#endif

#ifdef NON_MATCHING
s32 FUN_0015b680(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x41b, 2);
    case 0x7a: return sfx_lookup(param_2, 0x41d, 3);
    case 0x89: return sfx_lookup(param_2, 0x414, 4);
    case 0x8d: return sfx_lookup(param_2, 0x410, 2);
    case 0x8f: return sfx_lookup(param_2, 0x40e, 2);
    case 0x91: return sfx_lookup(param_2, 0x412, 2);
    case 0x9a: return sfx_lookup(param_2, 0x420, 1);
    case 0x9b: return sfx_lookup(param_2, 0x407, 3);
    case 0x9c: return sfx_lookup(param_2, 0x40a, 4);
    case 0x9e: return sfx_lookup(param_2, 0x418, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015b680);
#endif

#ifdef NON_MATCHING
s32 FUN_0015b7f8(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x434, 2);
    case 0x7a: return sfx_lookup(param_2, 0x436, 3);
    case 0x89: return sfx_lookup(param_2, 0x42e, 3);
    case 0x8d: return sfx_lookup(param_2, 0x42a, 2);
    case 0x8f: return sfx_lookup(param_2, 0x428, 2);
    case 0x91: return sfx_lookup(param_2, 0x42c, 2);
    case 0x9a: return sfx_lookup(param_2, 0x439, 1);
    case 0x9b: return sfx_lookup(param_2, 0x421, 3);
    case 0x9c: return sfx_lookup(param_2, 0x424, 4);
    case 0x9e: return sfx_lookup(param_2, 0x431, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015b7f8);
#endif

#ifdef NON_MATCHING
s32 FUN_0015b970(void* param_1, s32 param_2, u16 param_3) {
    u32 id;
    if (param_3 == 0x89) id = 0x43d;
    else if (param_3 == 0x77) id = 0x440;
    else if (param_3 == 0x8f) id = 0x43a;
    else if (param_3 == 0x9f) id = 0x443;
    else return FUN_001c2d08(D_00514A90);
    return sfx_lookup(param_2, id, 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015b970);
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015BA40);
#endif

#ifdef NON_MATCHING
s32 FUN_0015ba48(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x6d: return sfx_lookup(param_2, 0x452, 2);
    case 0x73: return sfx_lookup(param_2, 0x465, 6);
    case 0x86: return sfx_lookup(param_2, 0x457, 6);
    case 0x89: return sfx_lookup(param_2, 0x45f, 3);
    case 0x8d: return sfx_lookup(param_2, 0x45d, 2);
    case 0x9b: return sfx_lookup(param_2, 0x454, 3);
    case 0x9e: return sfx_lookup(param_2, 0x462, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015ba48);
#endif

#ifdef NON_MATCHING
s32 func_0015BB68(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x6d: return sfx_lookup(param_2, 0x46b, 1);
    case 0x73: return sfx_lookup(param_2, 0x47f, 6);
    case 0x86: return sfx_lookup(param_2, 0x470, 6);
    case 0x89: return sfx_lookup(param_2, 0x478, 3);
    case 0x8d: return sfx_lookup(param_2, 0x476, 2);
    case 0x9b: return sfx_lookup(param_2, 0x46d, 3);
    case 0x9e: return sfx_lookup(param_2, 0x47b, 4);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015BB68);
#endif

#ifdef NON_MATCHING
s32 FUN_0015bca0(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x6d: return sfx_lookup(param_2, 0x485, 2);
    case 0x73: return sfx_lookup(param_2, 0x497, 6);
    case 0x86: return sfx_lookup(param_2, 0x48a, 6);
    case 0x89: return sfx_lookup(param_2, 0x492, 2);
    case 0x8d: return sfx_lookup(param_2, 0x490, 2);
    case 0x9b: return sfx_lookup(param_2, 0x487, 3);
    case 0x9e: return sfx_lookup(param_2, 0x494, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015bca0);
#endif

#ifdef NON_MATCHING
s32 FUN_0015bdc0(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x6d: return sfx_lookup(param_2, 0x49d, 2);
    case 0x73: return sfx_lookup(param_2, 0x4b0, 7);
    case 0x86: return sfx_lookup(param_2, 0x4a2, 6);
    case 0x89: return sfx_lookup(param_2, 0x4aa, 3);
    case 0x8d: return sfx_lookup(param_2, 0x4a8, 2);
    case 0x9b: return sfx_lookup(param_2, 0x49f, 3);
    case 0x9e: return sfx_lookup(param_2, 0x4ad, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015bdc0);
#endif

#ifdef NON_MATCHING
s32 FUN_0015bef0(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x6d: return sfx_lookup(param_2, 0x4b7, 2);
    case 0x73: return sfx_lookup(param_2, 0x4ca, 6);
    case 0x86: return sfx_lookup(param_2, 0x4bc, 6);
    case 0x89: return sfx_lookup(param_2, 0x4c4, 3);
    case 0x8d: return sfx_lookup(param_2, 0x4c2, 2);
    case 0x9b: return sfx_lookup(param_2, 0x4b9, 3);
    case 0x9e: return sfx_lookup(param_2, 0x4c7, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015bef0);
#endif

#ifdef NON_MATCHING
s32 FUN_0015c010(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x6d: return sfx_lookup(param_2, 0x4d0, 2);
    case 0x73: return sfx_lookup(param_2, 0x4e3, 6);
    case 0x86: return sfx_lookup(param_2, 0x4d5, 6);
    case 0x89: return sfx_lookup(param_2, 0x4dd, 3);
    case 0x8d: return sfx_lookup(param_2, 0x4db, 2);
    case 0x9b: return sfx_lookup(param_2, 0x4d2, 3);
    case 0x9e: return sfx_lookup(param_2, 0x4e0, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015c010);
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015C130);
#endif

#ifdef NON_MATCHING
s32 FUN_0015c148(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x515, 2);
    case 0x7a: return sfx_lookup(param_2, 0x517, 3);
    case 0x89: return sfx_lookup(param_2, 0x510, 3);
    case 0x8d: return sfx_lookup(param_2, 0x50c, 2);
    case 0x8f: return sfx_lookup(param_2, 0x509, 3);
    case 0x91: return sfx_lookup(param_2, 0x50e, 2);
    case 0x9a: return sfx_lookup(param_2, 0x51a, 2);
    case 0x9b: return sfx_lookup(param_2, 0x501, 4);
    case 0x9c: return sfx_lookup(param_2, 0x505, 4);
    case 0x9e: return sfx_lookup(param_2, 0x513, 2);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015c148);
#endif

#ifdef NON_MATCHING
s32 FUN_0015c2b0(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x530, 2);
    case 0x7a: return sfx_lookup(param_2, 0x532, 3);
    case 0x89: return sfx_lookup(param_2, 0x52a, 3);
    case 0x8d: return sfx_lookup(param_2, 0x525, 2);
    case 0x8f: return sfx_lookup(param_2, 0x523, 2);
    case 0x91: return sfx_lookup(param_2, 0x527, 3);
    case 0x9a: return sfx_lookup(param_2, 0x535, 1);
    case 0x9b: return sfx_lookup(param_2, 0x51c, 3);
    case 0x9c: return sfx_lookup(param_2, 0x51f, 4);
    case 0x9e: return sfx_lookup(param_2, 0x52d, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015c2b0);
#endif

#ifdef NON_MATCHING
s32 FUN_0015c428(void* param_1, s32 param_2, u16 param_3) {
    u32 id;
    if (param_3 == 0x89) id = 0x539;
    else if (param_3 == 0x77) id = 0x53c;
    else if (param_3 == 0x8f) id = 0x536;
    else if (param_3 == 0x9f) id = 0x53f;
    else return FUN_001c2d08(D_00514A90);
    return sfx_lookup(param_2, id, 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015c428);
#endif

#ifdef NON_MATCHING
s32 FUN_0015c4f8(void* param_1, s32 param_2, u16 param_3) {
    u32 id;
    if (param_3 == 0x89) id = 0x545;
    else if (param_3 == 0x77) id = 0x548;
    else if (param_3 == 0x8f) id = 0x542;
    else if (param_3 == 0x9f) id = 0x54b;
    else return FUN_001c2d08(D_00514A90);
    return sfx_lookup(param_2, id, 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015c4f8);
#endif

#ifdef NON_MATCHING
s32 FUN_0015c5c8(void* param_1, s32 param_2, u16 param_3) {
    u32 id;
    if (param_3 == 0x89) id = 0x550;
    else if (param_3 == 0x77) id = 0x598;
    else if (param_3 == 0x8f) id = 0x54e;
    else if (param_3 == 0x9f) id = 0x59a;
    else return FUN_001c2d08(D_00514A90);
    return sfx_lookup(param_2, id, 2);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015c5c8);
#endif

#ifdef NON_MATCHING
s32 FUN_0015c698(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x564, 2);
    case 0x7a: return sfx_lookup(param_2, 0x566, 3);
    case 0x89: return sfx_lookup(param_2, 0x55e, 3);
    case 0x8d: return sfx_lookup(param_2, 0x55a, 2);
    case 0x8f: return sfx_lookup(param_2, 0x557, 3);
    case 0x91: return sfx_lookup(param_2, 0x55c, 2);
    case 0x9a: return sfx_lookup(param_2, 0x569, 1);
    case 0x9b: return sfx_lookup(param_2, 0x552, 3);
    case 0x9c: return sfx_lookup(param_2, 0x555, 2);
    case 0x9e: return sfx_lookup(param_2, 0x561, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015c698);
#endif

#ifdef NON_MATCHING
s32 FUN_0015c800(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x57a, 2);
    case 0x7a: return sfx_lookup(param_2, 0x57c, 3);
    case 0x89: return sfx_lookup(param_2, 0x574, 3);
    case 0x8d: return sfx_lookup(param_2, 0x570, 2);
    case 0x8f: return sfx_lookup(param_2, 0x56e, 2);
    case 0x91: return sfx_lookup(param_2, 0x572, 2);
    case 0x9a: return sfx_lookup(param_2, 0x57f, 1);
    case 0x9c: return sfx_lookup(param_2, 0x56a, 4);
    case 0x9e: return sfx_lookup(param_2, 0x577, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015c800);
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015C960);
#endif

#ifdef NON_MATCHING
s32 FUN_0015c970(void* param_1, s32 param_2, u16 param_3) {
    u32 id;
    if (param_3 == 0x89) id = 0x59f;
    else if (param_3 == 0x77) id = 0x5a2;
    else if (param_3 == 0x8f) id = 0x59c;
    else if (param_3 == 0x9f) id = 0x5a5;
    else return FUN_001c2d08(D_00514A90);
    return sfx_lookup(param_2, id, 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015c970);
#endif

#ifdef NON_MATCHING
s32 FUN_0015ca40(void* param_1, s32 param_2, u16 param_3) {
    u32 id;
    if (param_3 == 0x89) id = 0x5ab;
    else if (param_3 == 0x77) id = 0x5ae;
    else if (param_3 == 0x8f) id = 0x5a8;
    else if (param_3 == 0x9f) id = 0x5b1;
    else return FUN_001c2d08(D_00514A90);
    return sfx_lookup(param_2, id, 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015ca40);
#endif

#ifdef NON_MATCHING
s32 FUN_0015cb10(void* param_1, s32 param_2, u16 param_3) {
    u32 id;
    if (param_3 == 0x89) id = 0x5b7;
    else if (param_3 == 0x77) id = 0x5ba;
    else if (param_3 == 0x8f) id = 0x5b4;
    else if (param_3 == 0x9f) id = 0x5bd;
    else return FUN_001c2d08(D_00514A90);
    return sfx_lookup(param_2, id, 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015cb10);
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015CBE0);
#endif

#ifdef NON_MATCHING
s32 FUN_0015cbf0(void* param_1, s32 param_2, u16 param_3) {
    if (param_3 == 0x73) return sfx_lookup(param_2, 0x5d6, 5);
    if (param_3 == 0x8c) return sfx_lookup(param_2, 0x5db, 2);
    return FUN_001c2d08(D_00514A90);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015cbf0);
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015CC78);
#endif

#ifdef NON_MATCHING
s32 FUN_0015cc80(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x642, 2);
    case 0x7a: return sfx_lookup(param_2, 0x644, 3);
    case 0x89: return sfx_lookup(param_2, 0x63c, 3);
    case 0x8d: return sfx_lookup(param_2, 0x637, 2);
    case 0x8f: return sfx_lookup(param_2, 0x635, 2);
    case 0x91: return sfx_lookup(param_2, 0x639, 3);
    case 0x9a: return sfx_lookup(param_2, 0x647, 1);
    case 0x9b: return sfx_lookup(param_2, 0x632, 3);
    case 0x9e: return sfx_lookup(param_2, 0x63f, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015cc80);
#endif

#ifdef NON_MATCHING
s32 FUN_0015cdd0(void* param_1, s32 param_2, u16 param_3) {
    u32 id;
    if (param_3 == 0x89) id = 0x64a;
    else if (param_3 == 0x77) id = 0x64c;
    else if (param_3 == 0x8f) id = 0x648;
    else if (param_3 == 0x9f) id = 0x64e;
    else return FUN_001c2d08(D_00514A90);
    return sfx_lookup(param_2, id, 2);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015cdd0);
#endif

#ifdef NON_MATCHING
s32 FUN_0015cea0(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x663, 2);
    case 0x7a: return sfx_lookup(param_2, 0x665, 3);
    case 0x89: return sfx_lookup(param_2, 0x65d, 3);
    case 0x8d: return sfx_lookup(param_2, 0x659, 2);
    case 0x8f: return sfx_lookup(param_2, 0x657, 2);
    case 0x91: return sfx_lookup(param_2, 0x65b, 2);
    case 0x9a: return sfx_lookup(param_2, 0x668, 1);
    case 0x9b: return sfx_lookup(param_2, 0x650, 3);
    case 0x9c: return sfx_lookup(param_2, 0x653, 4);
    case 0x9e: return sfx_lookup(param_2, 0x660, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015cea0);
#endif

#ifdef NON_MATCHING
s32 FUN_0015d018(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x67e, 2);
    case 0x7a: return sfx_lookup(param_2, 0x680, 3);
    case 0x89: return sfx_lookup(param_2, 0x678, 3);
    case 0x8d: return sfx_lookup(param_2, 0x674, 2);
    case 0x8f: return sfx_lookup(param_2, 0x671, 3);
    case 0x91: return sfx_lookup(param_2, 0x676, 2);
    case 0x9a: return sfx_lookup(param_2, 0x683, 1);
    case 0x9b: return sfx_lookup(param_2, 0x669, 4);
    case 0x9c: return sfx_lookup(param_2, 0x66d, 4);
    case 0x9e: return sfx_lookup(param_2, 0x67b, 3);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015d018);
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015D190);
#endif

#ifdef NON_MATCHING
s32 FUN_0015d1a0(void* param_1, s32 param_2, u16 param_3) {
    u32 id;
    if (param_3 == 0x89) id = 0x69f;
    else if (param_3 == 0x77) id = 0x6a2;
    else if (param_3 == 0x8f) id = 0x69c;
    else if (param_3 == 0x9f) id = 0x6a5;
    else return FUN_001c2d08(D_00514A90);
    return sfx_lookup(param_2, id, 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015d1a0);
#endif

#ifdef NON_MATCHING
s32 FUN_0015d270(void* param_1, s32 param_2, u16 param_3) {
    u32 id;
    if (param_3 == 0x89) id = 0x6ab;
    else if (param_3 == 0x77) id = 0x6ae;
    else if (param_3 == 0x8f) id = 0x6a8;
    else if (param_3 == 0x9f) id = 0x6b1;
    else return FUN_001c2d08(D_00514A90);
    return sfx_lookup(param_2, id, 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015d270);
#endif

#ifdef NON_MATCHING
s32 func_0015D340(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x77: return sfx_lookup(param_2, 0x6bb, 2);
    case 0x89: return sfx_lookup(param_2, 0x6b6, 2);
    case 0x8f: return sfx_lookup(param_2, 0x6b4, 2);
    case 0x9e: return sfx_lookup(param_2, 0x6b8, 3);
    case 0x9f: return sfx_lookup(param_2, 0x6bd, 2);
    default: return FUN_001c2d08(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015D340);
#endif

#ifdef NON_MATCHING
s32 FUN_0015d428(void* param_1, s32 param_2, u16 param_3) {
    if (param_3 == 0x77) return sfx_lookup(param_2, 0x6c2, 3);
    if (param_3 == 0x73) return sfx_lookup(param_2, 0x6c7, 6);
    if (param_3 == 0x89) return sfx_lookup(param_2, 0x6bf, 3);
    if (param_3 == 0x9a) return sfx_lookup(param_2, 0x6c5, 2);
    return FUN_001c2d08(D_00514A90);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015d428);
#endif

#ifdef NON_MATCHING
s32 FUN_0015d510(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x6e0, 2);
    case 0x7a: return sfx_lookup(param_2, 0x6e2, 3);
    case 0x89: return sfx_lookup(param_2, 0x6da, 3);
    case 0x8d: return sfx_lookup(param_2, 0x6d6, 2);
    case 0x8f: return sfx_lookup(param_2, 0x6d4, 2);
    case 0x91: return sfx_lookup(param_2, 0x6d8, 2);
    case 0x9a: return sfx_lookup(param_2, 0x6e5, 1);
    case 0x9b: return sfx_lookup(param_2, 0x6cd, 3);
    case 0x9c: return sfx_lookup(param_2, 0x6d0, 4);
    case 0x9e: return sfx_lookup(param_2, 0x6dd, 3);
    default: return FUN_001c2de0(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015d510);
#endif

#ifdef NON_MATCHING
s32 FUN_0015d688(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x6f6, 2);
    case 0x7a: return sfx_lookup(param_2, 0x6f8, 3);
    case 0x89: return sfx_lookup(param_2, 0x6f3, 3);
    case 0x8d: return sfx_lookup(param_2, 0x6ef, 2);
    case 0x8f: return sfx_lookup(param_2, 0x6ed, 2);
    case 0x91: return sfx_lookup(param_2, 0x6f1, 2);
    case 0x9a: return sfx_lookup(param_2, 0x6fb, 1);
    case 0x9b: return sfx_lookup(param_2, 0x6e6, 3);
    case 0x9c: return sfx_lookup(param_2, 0x6e9, 4);
    default: return FUN_001c2de0(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015d688);
#endif

#ifdef NON_MATCHING
s32 FUN_0015d7e8(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x70e, 2);
    case 0x7a: return sfx_lookup(param_2, 0x710, 3);
    case 0x89: return sfx_lookup(param_2, 0x709, 2);
    case 0x8d: return sfx_lookup(param_2, 0x705, 2);
    case 0x8f: return sfx_lookup(param_2, 0x703, 2);
    case 0x91: return sfx_lookup(param_2, 0x707, 2);
    case 0x9a: return sfx_lookup(param_2, 0x713, 1);
    case 0x9b: return sfx_lookup(param_2, 0x6fc, 3);
    case 0x9c: return sfx_lookup(param_2, 0x6ff, 4);
    case 0x9e: return sfx_lookup(param_2, 0x70b, 3);
    default: return FUN_001c2de0(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015d7e8);
#endif

#ifdef NON_MATCHING
s32 FUN_0015d960(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x727, 2);
    case 0x7a: return sfx_lookup(param_2, 0x729, 3);
    case 0x89: return sfx_lookup(param_2, 0x721, 3);
    case 0x8d: return sfx_lookup(param_2, 0x71d, 2);
    case 0x8f: return sfx_lookup(param_2, 0x71b, 2);
    case 0x91: return sfx_lookup(param_2, 0x71f, 2);
    case 0x9a: return sfx_lookup(param_2, 0x72c, 1);
    case 0x9b: return sfx_lookup(param_2, 0x714, 3);
    case 0x9c: return sfx_lookup(param_2, 0x717, 4);
    case 0x9e: return sfx_lookup(param_2, 0x724, 3);
    default: return FUN_001c2de0(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015d960);
#endif

#ifdef NON_MATCHING
s32 FUN_0015dad8(void* param_1, s32 param_2, u16 param_3) {
    switch (param_3) {
    case 0x76: return sfx_lookup(param_2, 0x740, 2);
    case 0x7a: return sfx_lookup(param_2, 0x742, 3);
    case 0x89: return sfx_lookup(param_2, 0x73a, 3);
    case 0x8d: return sfx_lookup(param_2, 0x736, 2);
    case 0x8f: return sfx_lookup(param_2, 0x734, 2);
    case 0x91: return sfx_lookup(param_2, 0x738, 2);
    case 0x9a: return sfx_lookup(param_2, 0x745, 1);
    case 0x9b: return sfx_lookup(param_2, 0x72d, 3);
    case 0x9c: return sfx_lookup(param_2, 0x730, 4);
    case 0x9e: return sfx_lookup(param_2, 0x73d, 3);
    default: return FUN_001c2de0(D_00514A90);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015dad8);
#endif

}
