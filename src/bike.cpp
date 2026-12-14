#include "common.h"
#include "CBike.h"
#include "CCollision.h"

extern "C" {
    extern void* D_00490F10;
    extern s32 D_004CD10C;
    extern s32 D_004CD104;
    extern void** D_00486518;
    extern void* D_0048F048;

    void FUN_003e5fd0(void* ptr, s32 inChrg);
    void FUN_002c04c8(void* ptr);
    void FUN_003e66f8(void* ptr, s32 inChrg);
    void FUN_003e6910(void* ptr);
    void FUN_003e6998(void* ptr, u32 modelIndex);
    void FUN_001072b8(void* clump, void* nodes);
    void* FUN_001b50b0(void* frame);
    void FUN_00395190(void* mi, void* a, void* b);
    void FUN_003c3e58(void* ent);
    void FUN_00174a90(void* audio, s32 sound);
    u32 FUN_00408058(void);
    void FUN_0046fe00(void);
    s32 FUN_00224fd0(void* mgr, void* a, s32 grp, s32 anim);
    void FUN_00219418(void* ped, s32 assoc);
    void* FUN_00219438(void* ped);
    void FUN_0018ece8(void* assoc, void* cb, void* ped);
    void* FUN_003f3968(void* veh, s32 idx);
    void FUN_002fd838(void);
    void FUN_0018fa50(void* ent, s32 a);
    void FUN_00472688(f32 x, f32 y, f32 z, void* mat);
    f32 FUN_0044a0e0(f32 a);
    f32 FUN_0044a2d0(f32 a);
    void FUN_00356288(f32 x, f32 y, f32 z, void* phys);
    void FUN_0018f8f8(void* ent);
    s32 FUN_003c3f58(void* a, void* b);
    s32 FUN_002b8ed0(void* a, void* b, void* c, void* d, void* e, void* f, void* g);
    void FUN_0036d480(void* ent, void* ref);
    void FUN_0034a930(void* a, void* b);
    void FUN_002c0988(void* dst, void* src, s32 op);
    void FUN_0031a1e0(f32 r, void* out, void* pos, s32 n1, s32 n2);
    void FUN_002fa458(f32 a, f32 b, void* mgr, s32 id, s32 snd, void* ent = NULL);
    void FUN_0043b558(void* veh);
    f32 FUN_004080b8(void);
    void FUN_00347d20(f32 x, f32 y, f32 z, void* phys);
    void FUN_00347e78(f32 x, f32 y, f32 z, f32 px, f32 py, f32 pz, void* phys);
    void FUN_003f0a58(void* veh, s32 a, s32 b, f32 c, s32 d);
    void* FUN_003e5ff8(void* self, u8 createdBy);
    void FUN_0045cfb8(void* dst, s32 val, s32 size);
    void FUN_003e5fa8(void* ptr);
    s32 FUN_00224e48(void* mgr, const char* name);
    void FUN_003f3790(void* veh);
    void FUN_003f3398(void* veh);
    f32 FUN_0044a3c0(f32 a);
    void* FUN_002bd178(s32 size);
    s32 FUN_00369450(f32 mod, void* water, void* ent, CVector* outBuoy, CVector* outImp);
    f32 FUN_0044aa28(f32 base, f32 exp);
    void FUN_003562c0(void* phys, CVectorPad* vel);
    s32 FUN_0020c310(void* ped);
    void FUN_001d7940(f32 dt, void* ped, s32 a, s32 b, s32 c, s32 d, s32 e);
    void* FUN_0024a2d0(void);
    s32 FUN_00377520(void* cam);
    s32 FUN_003774a8(void* cam);
    void FUN_001e9040(f32 a, s32 id, CVectorPad* pos, CVectorPad* vel, s32 e, s32 f, s32 g, s32 h, s32 i);
    void FUN_001e9078(f32 a, s32 id, CVectorPad* pos, CVectorPad* vel, s32 e, u32* col, s32 g, s32 h, s32 i);
    void FUN_00303800(CVectorPad* out, void* veh, s32 door, s32 unk);
    s32 FUN_0018fc88(CVectorPad* p1, CVectorPad* p2, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
    s32 FUN_00197908(f32 r, CVectorPad* p, void* ign, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
    s32 FUN_001921a0(f32 z, CVectorPad* pos, void* outCol, void* outEnt, s32 a, s32 b, s32 c, s32 d, s32 e);
    void FUN_0026ee50(f32 x, f32 y, f32 z, f32* outZ, s32 a, void* outEnt);
    void* FUN_002852a8(s32 pad);
    s32 FUN_002860b0(void* pad);
    s32 FUN_00285fa0(void* pad);
    void FUN_003f3718(void* veh, s32 on);
    s32 FUN_002852c0(void* pad);
    s32 FUN_00285460(void* pad);
    s32 FUN_002861d0(void* pad);
    s32 FUN_00286030(void* pad);
    void* FUN_0024a430(void);
    void FUN_00237c30(void* ped);
    s32 FUN_00225148(f32 speed, void* mgr, void* clump, s32 grp, s32 anim);
    void FUN_002fd098(void);
    void FUN_003021c0(void* ped);
    void FUN_002022f0(void* ped, s32 a, s32 b, s32 c);
    void FUN_002fd668(void);
    void FUN_00300818(void* ped, void* veh, s16 door, s32 a);
    s32 FUN_0020c320(void* ped);
    void FUN_00307550(void* p1, void* p2);
    void* FUN_001787e8(void* clump, s32 animId);
    void FUN_0018eb70(f32 time, void* assoc);

    extern f32 D_004CD300;
    extern f32 D_006F2B1C;

    extern f32 D_0048879C;
    extern f32 D_004887A0;
    extern f32 D_004887AC;
    extern f32 D_004887B0;
    extern f32 D_004887B4;
    extern f32 D_004CD110;
    extern u32 D_004CD124;
    extern f32 D_004CD13C;
    extern u8 D_00520D60[];
    extern u8 D_006F3F20[];
    extern u8 D_006F44D0[];
    extern char D_004B83C8[];
    extern char D_004B83D0[];
    extern char D_004B83D8[];
}

extern "C" void FUN_00335ab0(CBike* self, u32 modelIndex);
extern "C" void FUN_00335b28(CBike* self);

#ifdef NON_MATCHING
extern "C" CBike* FUN_00335298(CBike* self, s32 modelIndex, u8 createdBy) {
    FUN_003e5ff8(self, createdBy);
    *(void**)((u8*)self + 0x5C) = &D_00490F10;
    self->m_sLeanMatrix.m_pMatrix = NULL;
    self->m_sLeanMatrix.m_bOwnsMatrix &= ~1ULL;
    FUN_0045cfb8((u8*)self + 0x3F0, 0, 0x30);
    FUN_003e5fa8(&self->m_nBikeAnimType);

    void* mi = (modelIndex < D_004CD10C) ? D_00486518[modelIndex] : NULL;
    typedef s32 (*GetAnimFn)(void*);
    GetAnimFn getAnim = *(GetAnimFn*)(*(u8**)((u8*)mi + 0x24) + 0x28);
    if (D_0048F048 == NULL) FUN_0046fe00();
    s32 animGrp = getAnim(mi);
    s32 grpId;
    if (animGrp == FUN_00224e48(D_0048F048, D_004B83C8)) {
        grpId = 4;
    } else {
        animGrp = getAnim(mi);
        if (D_0048F048 == NULL) FUN_0046fe00();
        if (animGrp == FUN_00224e48(D_0048F048, D_004B83D0)) {
            grpId = 6;
        } else {
            animGrp = getAnim(mi);
            if (D_0048F048 == NULL) FUN_0046fe00();
            grpId = (animGrp == FUN_00224e48(D_0048F048, D_004B83D8)) ? 5 : 3;
        }
    }
    self->m_nBikeAnimType = grpId;
    self->m_fUnk604 = 0.0f;
    self->m_nUnk5F4 = 0;
    self->m_nUnk358 = 6;
    self->m_nUnk354 = 6;
    self->m_nFlags268 &= ~1ULL;
    FUN_00335ab0(self, modelIndex);

    self->m_pHandlingData = *(void**)((u8*)mi + 0x38);
    *(void**)((u8*)self + 0x430) = *(void**)((u8*)mi + 0x3C);
    self->m_pFlyingHandlingData = *(void**)((u8*)mi + 0x40);
    FUN_003f3790(self);
    *(u8*)((u8*)self + 0x5EA) = 0;
    self->m_fUnk570 = 20.0f;
    FUN_003f3398(self);
    self->m_vecUnk5D8.x = 0.0f;
    self->m_vecUnk5D8.y = 0.0f;
    self->m_vecUnk5D8.z = 0.0f;
    self->m_fUnk5E4 = FUN_0044a3c0(*(f32*)((u8*)mi + 0x154) * 0.017453294f);

    u8* handling = (u8*)self->m_pHandlingData;
    *(u32*)((u8*)self + 0xD0) = *(u32*)(handling + 0xBC);
    *(u32*)((u8*)self + 0xD4) = *(u32*)(handling + 0xC0);
    *(u32*)((u8*)self + 0xC0) = *(u32*)(handling + 0xA0);
    *(u32*)((u8*)self + 0xC4) = *(u32*)(handling + 0xA4);
    *(u32*)((u8*)self + 0xC8) = *(u32*)(handling + 0xA8);
    *(u32*)((u8*)self + 0xCC) = *(u32*)(handling + 0xAC);
    *(f32*)((u8*)self + 0xC8) = 0.1f;
    f32 f18 = *(f32*)(handling + 0x98);
    self->m_fAirResistance = (f18 > 0.01f) ? (f18 * 0.0005f) : f18;
    self->m_fElasticity = 0.05f;
    *(u32*)((u8*)self + 0x158) = *(u32*)(handling + 0xB4);
    self->m_nFlags268 &= ~0x60000ULL;
    *(u64*)((u8*)self + 0x588) &= ~0x0000001F00000000ULL;
    *(u64*)((u8*)self + 0x130) &= ~2ULL;
    self->m_fUnk5F8 = 1.0f;
    *(u32*)((u8*)self + 0x258) = 0;
    *(u32*)((u8*)self + 0x25C) = 0;
    *(u32*)((u8*)self + 0x260) = 0;
    *(u32*)((u8*)self + 0x688) = 0;
    *(u32*)((u8*)self + 0x67C) = 0;
    *(u32*)((u8*)self + 0x680) = 0;
    *(u32*)((u8*)self + 0x684) = 0;
    *(u32*)((u8*)self + 0x68C) = 0;
    *(u32*)((u8*)self + 0x690) = 0;
    self->m_fUnk660 = 0.0f;
    self->m_fUnk66C = 0.0f;
    self->m_fUnk5FC = 0.0f;
    self->m_fUnk600 = 0.0f;
    self->m_fUnk664 = 0.0f;

    s32 i;
    for (i = 0; i < 2; i++) {
        self->m_afUnk590[i] = 0.0f;
        self->m_afUnk598[i] = 0.0f;
        self->m_afUnk670[i] = 0.0f;
        self->m_afUnk574[i] = 0.0f;
        self->m_afUnk57C[i] = 0.0f;
        self->m_afUnk584[i] = 0.0f;
        self->m_anWheelStatus[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        self->m_afUnk608[i] = 0.0f;
        self->m_aWheelColPos[i].x = 0.0f;
        self->m_aWheelColPos[i].y = 0.0f;
        self->m_aWheelColPos[i].z = 0.0f;
        self->m_afWheelSuspHeights[i] = 1.0f;
        self->m_afWheelSuspHeightsPrev[i] = 1.0f;
        self->m_afWheelTimer[i] = 0.0f;
    }
    self->m_fUnk5D0 = 0.0f;
    self->m_fUnk5D4 = 1.0f;
    self->m_nUnk668 = 0;
    self->m_nUnk669 = 0;
    self->m_nUnk66A = 0;

    u8* col = *(u8**)((u8*)mi + 0x14);
    u8* lines = *(u8**)(col + 0x3C);
    if (lines == NULL) {
        col[0x35] = 4;
        lines = (u8*)FUN_002bd178(0x80);
        *(u8**)(col + 0x3C) = lines;
    }
    *(f32*)(lines + 8) = 99999.992f;
    FUN_00335b28(self);

    *(u8*)((u8*)self + 0x215) = 0;
    *(u8*)((u8*)self + 0x216) = 0;
    *(u64*)((u8*)self + 0x218) &= ~0x40000ULL;
    *(s32*)((u8*)self + 0x1F8) = D_004CD104;
    *(u64*)((u8*)self + 0x48) = (*(u64*)((u8*)self + 0x48) & ~0x121F0ULL) | 0x10020ULL;
    *(u64*)((u8*)self + 0x260) &= ~0x000F000000000000ULL;
    *(u64*)((u8*)self + 0x5E8) &= ~0x000F000000000000ULL;
    self->m_fUnk5F0 = 0.0f;
    *(u32*)((u8*)self + 0x3B0) = 0;
    self->m_sLeanMatrix.m_matrix = self->m_matrix;
    if (self->m_sLeanMatrix.m_pMatrix != NULL) {
        *self->m_sLeanMatrix.m_pMatrix = self->m_sLeanMatrix.m_matrix;
    }
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00335298);
#endif

extern "C" void FUN_00335a20(CBike* self, s32 __in_chrg) {
    *(void**)((u8*)self + 0x5C) = &D_00490F10;
    FUN_003e5fd0(&self->m_nBikeAnimType, 2);
    CPlaceable* lean = &self->m_sLeanMatrix;
    if (lean->m_bOwnsMatrix && lean->m_pMatrix != NULL) {
        FUN_002c04c8(lean->m_pMatrix);
    }
    FUN_003e66f8(self, 0);
    if (__in_chrg & 1) {
        FUN_003e6910(self);
    }
}

extern "C" void FUN_00335ae0(CBike* self);

extern "C" void FUN_00335ab0(CBike* self, u32 modelIndex) {
    FUN_003e6998(self, modelIndex);
    FUN_00335ae0(self);
}

extern "C" void FUN_00335ae0(CBike* self) {
    s32 i;
    for (i = 9; i >= 0; i--) {
        self->m_aBikeNodes[i] = NULL;
    }
    FUN_001072b8(self->m_pRwObject, self->m_aBikeNodes);
}

#ifdef NON_MATCHING
extern "C" void FUN_00335b28(CBike* self) {
    u8* mi = (self->m_nModelIndex < D_004CD10C) ? (u8*)D_00486518[self->m_nModelIndex] : NULL;
    u8* col = *(u8**)(mi + 0x14);
    u8* lines = *(u8**)(col + 0x3C);
    s32 bHasLines = (*(f32*)(lines + 8) != 99999.992f);
    f32 wheelRadius = *(f32*)(mi + 0x58);
    f32 xOff = 0.0f;
    f32 yOff = 0.0f;
    f32 zOff = 0.0f;
    f32 frontZ = 0.0f;
    f32 rearZ = 0.0f;

    for (s32 i = 0; i < 4; i++) {
        if (!bHasLines) {
            u8* frm = NULL;
            if (i == 0) {
                frm = (u8*)self->m_aBikeNodes[4];
                yOff = wheelRadius * 0.25f;
            } else if (i == 1) {
                frm = (u8*)self->m_aBikeNodes[4];
                yOff = wheelRadius * -0.25f;
            } else if (i == 2) {
                frm = (u8*)self->m_aBikeNodes[5];
                yOff = wheelRadius * 0.25f;
            } else if (i == 3) {
                frm = (u8*)self->m_aBikeNodes[5];
                yOff = wheelRadius * -0.25f;
            }
            CMatrix mat = *(CMatrix*)(frm + 0x10);
            for (u8* p = *(u8**)(frm + 4); p != NULL; ) {
                FUN_002c0988(&mat, p + 0x10, 2);
                p = *(u8**)(p + 4);
                if (p == frm) p = NULL;
            }
            xOff = mat.pos.x;
            yOff = mat.pos.y;
            zOff = mat.pos.z;
            if (i == 0) {
                frontZ = zOff;
                *(f32*)((u8*)self + 0x5A8) = zOff;
            } else if (i == 2) {
                rearZ = zOff;
                *(f32*)((u8*)self + 0x5AC) = zOff;
                u8* fork = (u8*)self->m_aBikeNodes[3];
                if (fork != NULL) {
                    CMatrix fmat = *(CMatrix*)(fork + 0x10);
                    for (u8* p = *(u8**)(fork + 4); p != NULL; ) {
                        FUN_002c0988(&fmat, p + 0x10, 2);
                        p = *(u8**)(p + 4);
                        if (p == fork) p = NULL;
                    }
                    f32 dy = yOff - fmat.pos.y;
                    f32 dz = zOff - fmat.pos.z;
                    *(f32*)((u8*)self + 0x5D8) = __builtin_sqrtf(dy * dy + dz * dz);
                }
            }
            yOff += (i == 0 || i == 2) ? (wheelRadius * 0.25f) : (wheelRadius * -0.25f);
        } else {
            f32* lp = (f32*)(lines + i * 0x20);
            xOff = lp[0];
            yOff = lp[1];
            zOff = (i < 2) ? *(f32*)((u8*)self + 0x5A8) : *(f32*)((u8*)self + 0x5AC);
        }
        u8* handling = (u8*)self->m_pHandlingData;
        f32 suspUpper = *(f32*)(handling + 0x7C);
        f32 suspLower = *(f32*)(handling + 0x80);
        zOff += suspUpper;
        f32* lp = (f32*)(lines + i * 0x20);
        lp[0] = xOff;
        lp[1] = yOff;
        lp[2] = zOff;
        lp[4] = xOff;
        lp[5] = yOff;
        lp[6] = zOff + ((suspLower - suspUpper) - wheelRadius * 0.5f);
        *(f32*)((u8*)self + 0x5B0 + i * 4) = suspUpper - suspLower;
        *(f32*)((u8*)self + 0x5C0 + i * 4) = lp[2] - lp[6];
    }

    if (!bHasLines) {
        u8* hbar = (u8*)self->m_aBikeNodes[2];
        CMatrix hmat = *(CMatrix*)(hbar + 0x10);
        for (u8* p = *(u8**)(hbar + 4); p != NULL; ) {
            FUN_002c0988(&hmat, p + 0x10, 2);
            p = *(u8**)(p + 4);
            if (p == hbar) p = NULL;
        }
        *(f32*)((u8*)self + 0x5DC) = hmat.pos.y;
        *(f32*)((u8*)self + 0x5E0) = hmat.pos.z;
    }
    u8* handling = (u8*)self->m_pHandlingData;
    self->m_fUnk5D0 = (*(f32*)((u8*)self + 0x5B0) * (1.0f - 1.0f / (*(f32*)(handling + 0x74) * 4.0f)) - *(f32*)(lines + 8)) + wheelRadius * 0.5f;
    f32* arr5A0 = (f32*)((u8*)self + 0x5A0);
    for (s32 i = 0; i < 2; i++) {
        arr5A0[i] = wheelRadius * 0.5f - self->m_fUnk5D0;
    }
    if (*(f32*)(lines + 0x18) < *(f32*)(col + 0x18)) {
        *(f32*)(col + 0x18) = *(f32*)(lines + 0x18);
    }
    f32* bmin = (f32*)(col + 0x10);
    f32* bmax = (f32*)(col + 0x20);
    f32 r1 = __builtin_sqrtf(bmin[0] * bmin[0] + bmin[1] * bmin[1] + bmin[2] * bmin[2]);
    f32 r2 = __builtin_sqrtf(bmax[0] * bmax[0] + bmax[1] * bmax[1] + bmax[2] * bmax[2]);
    f32 maxR = (r1 < r2) ? r2 : r1;
    if (*(f32*)(col + 0x0C) < maxR) {
        *(f32*)(col + 0x0C) = maxR;
    }
}
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00335b28);
#endif

extern "C" void FUN_00336100(CBike* self, s32 nodeIdx, CVectorPad* out) {
    void* frame = self->m_aBikeNodes[nodeIdx];
    if (frame != NULL) {
        CMatrix* mat = (CMatrix*)FUN_001b50b0(frame);
        CVectorPad* pos = &mat->pos;
        CVectorPad tmp;
        tmp.x = pos->x;
        tmp.y = pos->y;
        tmp.z = pos->z;
        out->x = tmp.x;
        out->y = tmp.y;
        out->z = tmp.z;
        out->pad = tmp.pad;
    }
}

extern "C" bool func_00336168(CBike* self, s32 nodeIdx) {
    return self->m_aBikeNodes[nodeIdx] != NULL;
}

#ifdef NON_MATCHING
struct CMatrixAttached : public CMatrix {
    CMatrix* m_pMatrix;
    void* m_pEntry;
    u64 m_bOwnsMatrix : 1;
    u64 m_nFlagsRest : 63;

    inline CMatrixAttached(CMatrix* mat, bool owner = false) {
        m_bOwnsMatrix = owner;
        m_pMatrix = mat;
        right.x = m_pMatrix->right.x;
        right.y = m_pMatrix->right.y;
        right.z = m_pMatrix->right.z;
        up.x = m_pMatrix->up.x;
        up.y = m_pMatrix->up.y;
        up.z = m_pMatrix->up.z;
        at.x = m_pMatrix->at.x;
        at.y = m_pMatrix->at.y;
        at.z = m_pMatrix->at.z;
        pos.x = m_pMatrix->pos.x;
        pos.y = m_pMatrix->pos.y;
        pos.z = m_pMatrix->pos.z;
    }

    inline ~CMatrixAttached() {
        if (m_bOwnsMatrix && m_pMatrix != NULL) {
            FUN_002c04c8(m_pMatrix);
        }
    }

    inline void UpdateRW() {
        if (m_pMatrix != NULL) {
            m_pMatrix->right.x = right.x;
            m_pMatrix->right.y = right.y;
            m_pMatrix->right.z = right.z;
            m_pMatrix->up.x = up.x;
            m_pMatrix->up.y = up.y;
            m_pMatrix->up.z = up.z;
            m_pMatrix->at.x = at.x;
            m_pMatrix->at.y = at.y;
            m_pMatrix->at.z = at.z;
            m_pMatrix->pos.x = pos.x;
            m_pMatrix->pos.y = pos.y;
            m_pMatrix->pos.z = pos.z;
        }
    }
};

// Logic-verified against SLUS_215.90
void CBike::SetComponentRotation(s32 component, CVector rotation) {
    CMatrixAttached mat((CMatrix*)((u8*)m_aBikeNodes[component] + 0x10));
    CVectorPad pos = mat.GetPosition();
    mat.SetRotateX(rotation.x * 0.017453294f);
    mat.SetRotateY(rotation.y * 0.017453294f);
    mat.SetRotateZ(rotation.z * 0.017453294f);
    mat.Translate(pos);
    mat.UpdateRW();
}

extern "C" void FUN_00336180(CBike* self, s32 component, CVector* rotation) {
    self->SetComponentRotation(component, *rotation);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00336180);
#endif

INCLUDE_ASM("asm/nonmatchings/bike", func_00336448);

INCLUDE_ASM("asm/nonmatchings/bike", func_00336C98);

extern "C" void FUN_00336ca0(CBike* self) {
    s32* timer = (s32*)((u8*)self + 0x2B4);
    if (*timer != 0) {
        (*timer)--;
    }
}

#ifdef NON_MATCHING
extern "C" void FUN_00336cb8(CBike* self) {
    CVector buoy, imp;
    if (FUN_00369450(*(f32*)((u8*)self + 0x158), D_006F3F20, self, &buoy, &imp) != 0) {
        *(u64*)((u8*)self + 0xE8) |= 0x0400000000000000ULL;
        FUN_00347d20(imp.x, imp.y, imp.z, self);
        FUN_00347e78(imp.x, imp.y, imp.z, buoy.x, buoy.y, buoy.z, self);
        f32 dt = (D_004CD110 > 0.5f) ? D_004CD110 : 0.5f;
        f32 f11 = imp.z / (self->m_fMass * dt * 0.008f);
        f32 damp = FUN_0044aa28(1.0f - f11 * 0.05f, D_004CD110);
        CVectorPad newVel;
        newVel.x = self->m_vecFrictionMoveSpeed.x * damp;
        newVel.y = self->m_vecFrictionMoveSpeed.y * damp;
        newVel.z = self->m_vecFrictionMoveSpeed.z * damp;
        newVel.pad = self->m_vecFrictionMoveSpeed.pad;
        FUN_003562c0(self, &newVel);
        self->m_vecMoveSpeed.x *= damp;
        self->m_vecMoveSpeed.y *= damp;
        self->m_vecMoveSpeed.z *= damp;

        if (f11 <= 0.8f && (f11 <= 0.4f || (self->m_afWheelSuspHeights[0] != 1.0f && self->m_afWheelSuspHeights[1] != 1.0f &&
                                self->m_afWheelSuspHeights[2] != 1.0f && self->m_afWheelSuspHeights[3] != 1.0f))) {
            *(u64*)((u8*)self + 0xE8) &= ~0x0000010000000000ULL;
            self->m_nFlags268 &= ~0x400ULL;
            return;
        }
        *(u64*)((u8*)self + 0xE8) |= 0x0000010000000000ULL;
        self->m_nFlags268 |= 0x400ULL;
        if (self->m_vecFrictionMoveSpeed.z < -0.1f) {
            newVel = self->m_vecFrictionMoveSpeed;
            newVel.z = -0.1f;
            FUN_003562c0(self, &newVel);
        }
        void* driver = *(void**)((u8*)self + 0x384);
        if (driver == NULL) {
            if (self->m_fUnk664 == 0.0f) {
                *(s32*)&self->m_fUnk664 = 1;
                FUN_002fa458(0.0f, 1.0f, D_00520D60, self->m_audioEntityId, 0xA5);
            }
        } else {
            *(u64*)((u8*)driver + 0xE8) |= 0x0400000000000000ULL;
            if (FUN_0020c310(driver) != 0 || !(self->m_nFlags268 & 0x20000ULL)) {
                if (self->m_afWheelSuspHeights[0] >= 1.0f && self->m_afWheelSuspHeights[1] >= 1.0f &&
                    self->m_afWheelSuspHeights[2] >= 1.0f && self->m_afWheelSuspHeights[3] >= 1.0f) {
                    FUN_003f0a58(self, 0x2E, 0, *(f32*)&driver, 0);
                } else {
                    FUN_001d7940(D_004CD110, driver, 0, 0x2E, 0, 0, 0);
                }
            }
        }
        u8 numPass = *(u8*)((u8*)self + 0x235);
        for (s32 i = 0; i < (s32)numPass; i++) {
            void* pass = FUN_003f3968(self, i);
            if (pass != NULL) {
                *(u64*)((u8*)pass + 0xE8) |= 0x0400000000000000ULL;
                if (FUN_0020c310(pass) != 0 || !(self->m_nFlags268 & 0x20000ULL)) {
                    if (self->m_afWheelSuspHeights[0] >= 1.0f && self->m_afWheelSuspHeights[1] >= 1.0f &&
                        self->m_afWheelSuspHeights[2] >= 1.0f && self->m_afWheelSuspHeights[3] >= 1.0f) {
                        FUN_003f0a58(self, 0x2E, 0, *(f32*)&pass, 0);
                    } else {
                        FUN_001d7940(D_004CD110, pass, 0, 0x2E, 0, 0, 0);
                    }
                }
            }
        }
    } else {
        self->m_nFlags268 &= ~0x400ULL;
        *(u64*)((u8*)self + 0xE8) &= ~0x0400010000000000ULL;
        self->m_fUnk664 = 0.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00336cb8);
#endif

INCLUDE_ASM("asm/nonmatchings/bike", FUN_00337208);

INCLUDE_ASM("asm/nonmatchings/bike", func_0033D380);

extern "C" void FUN_0033d548(CBike* self);

#ifdef NON_MATCHING
extern "C" void FUN_0033d388(CBike* self, CVector* pos) {
    FUN_0018fa50(self, 2);
    FUN_00472688(pos->x, pos->y, pos->z, self);
    CMatrix* m = (CMatrix*)self;
    f32 px = m->pos.x;
    f32 py = m->pos.y;
    f32 pz = m->pos.z;
    f32 padw = m->pos.pad;
    f32 sx = FUN_0044a0e0(0.0f);
    f32 cx = FUN_0044a2d0(0.0f);
    f32 sy = FUN_0044a0e0(0.0f);
    f32 cy = FUN_0044a2d0(0.0f);
    f32 sz = FUN_0044a0e0(0.0f);
    f32 cz = FUN_0044a2d0(0.0f);
    m->pos.x = 0.0f;
    m->pos.y = py;
    m->pos.z = pz;
    f32 zero = m->pos.x;
    m->up.z = cx;
    m->pos.x = px;
    m->right.x = cz * cy - sz * cx * sy;
    m->right.y = sz * cy + cz * cx * sy;
    m->right.z = -sx * sy;
    m->at.x = cz * sy + sz * cx * cy;
    m->at.y = sz * sy - cz * cx * cy;
    m->up.x = -sz * sx;
    m->at.z = sx * cy;
    m->up.y = cz * sx;
    FUN_00356288(zero, zero, zero, self);
    self->m_vecMoveSpeed.x = zero;
    self->m_vecMoveSpeed.y = zero;
    self->m_vecMoveSpeed.z = zero;
    self->m_vecMoveSpeed.pad = padw;
    FUN_0033d548(self);
    FUN_0018f8f8(self);
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_0033d388);
#endif

extern "C" void FUN_0033d548(CBike* self) {
    s32 i;
    for (i = 0; i < 2; i++) {
        self->m_afUnk590[i] = 0.0f;
        self->m_afUnk670[i] = 0.0f;
    }
    for (i = 0; i < 4; i++) {
        self->m_afWheelSuspHeights[i] = 1.0f;
        self->m_afWheelTimer[i] = 0.0f;
    }
}

extern "C" void FUN_00345200(CBike* self);
extern "C" s32 FUN_00346898(CBike* self, s32 bRear);
extern "C" s32 FUN_003468d8(CBike* self);
extern "C" s32 FUN_003468f0(CBike* self);

#ifdef NON_MATCHING
extern "C" void FUN_0033d5a0(CBike* self) {
    if (self == FUN_0024a2d0() && FUN_00377520(D_006F44D0) != 0) {
        return;
    }
    if ((self != FUN_0024a2d0()) && ((((*(u64*)((u8*)self + 0x48) >> 54) + D_004CD124) & 1) != 0)) {
        return;
    }
    if (*(f32*)((u8*)self + 0x27C) >= 650.0f) {
        return;
    }
    CVectorPad vel, pos, pos2, pos3;
    vel.x = self->m_vecFrictionMoveSpeed.x * 0.5f;
    vel.y = self->m_vecFrictionMoveSpeed.y * 0.5f;
    vel.z = self->m_vecFrictionMoveSpeed.z * 0.5f;
    u8* mi = (self->m_nModelIndex < D_004CD10C) ? (u8*)D_00486518[self->m_nModelIndex] : NULL;
    f32* off = (*(s32*)(mi + 0x54) == 1 || *(s32*)(mi + 0x54) == 2) ? (f32*)(mi + 0x60) : (f32*)(mi + 0xA0);
    f32 ox = off[0];
    f32 oy = off[1];
    f32 oz = off[2] - 0.4f;
    CMatrix* m = (CMatrix*)self;
    pos.x = m->right.x * ox + m->up.x * oy + m->at.x * oz + m->pos.x;
    pos.y = m->right.y * ox + m->up.y * oy + m->at.y * oz + m->pos.y;
    pos.z = m->right.z * ox + m->up.z * oy + m->at.z * oz + m->pos.z;
    pos2 = pos;
    pos3 = pos;
    FUN_00345200(self);
    f32 health = *(f32*)((u8*)self + 0x27C);
    if (health < 250.0f) {
        return;
    }
    if (health < 320.0f) {
        vel.x *= 0.2f;
        vel.y *= 0.2f;
        vel.z *= 0.2f;
        pos3.x = self->m_sLeanMatrix.m_matrix.right.x * 0.02f;
        pos3.y = self->m_sLeanMatrix.m_matrix.right.y * 0.02f;
        pos3.z = self->m_sLeanMatrix.m_matrix.right.z * 0.02f;
        pos2.x = vel.x + pos3.x;
        pos2.y = vel.y + pos3.y;
        pos2.z = vel.z + pos3.z;
        FUN_001e9040(0.0f, 0x38, &pos, &pos2, 0, 0, 0, 0, 0);
        return;
    }
    if (health < 390.0f) {
        u32 t = ((u32)((*(u64*)((u8*)self + 0x48) >> 54) + D_004CD124)) & 3;
        if (t == 0 || t == 2) {
            pos3.x = self->m_sLeanMatrix.m_matrix.right.x * 0.05f;
            pos3.y = self->m_sLeanMatrix.m_matrix.right.y * 0.05f;
            pos3.z = self->m_sLeanMatrix.m_matrix.right.z * 0.05f;
            pos2.x = vel.x + pos3.x;
            pos2.y = vel.y + pos3.y;
            pos2.z = vel.z + pos3.z;
            FUN_001e9040(0.0f, 0x21, &pos, &pos2, 0, 0, 0, 0, 0);
        }
        vel.x *= 0.3f;
        vel.y *= 0.3f;
        vel.z *= 0.3f;
        pos3.x = self->m_sLeanMatrix.m_matrix.right.x * 0.04f;
        pos3.y = self->m_sLeanMatrix.m_matrix.right.y * 0.04f;
        pos3.z = self->m_sLeanMatrix.m_matrix.right.z * 0.04f;
        pos2.x = vel.x + pos3.x;
        pos2.y = vel.y + pos3.y;
        pos2.z = vel.z + pos3.z;
        FUN_001e9040(0.0f, 0x37, &pos, &pos2, 0, 0, 0, 0, 0);
        return;
    }
    if (health < 460.0f) {
        u32 t = ((u32)((*(u64*)((u8*)self + 0x48) >> 54) + D_004CD124)) & 3;
        if (t == 0 || t == 2) {
            pos3.x = self->m_sLeanMatrix.m_matrix.right.x * 0.06f;
            pos3.y = self->m_sLeanMatrix.m_matrix.right.y * 0.06f;
            pos3.z = self->m_sLeanMatrix.m_matrix.right.z * 0.06f;
            pos2.x = pos.x + pos3.x;
            pos2.y = pos.y + pos3.y;
            pos2.z = pos.z + pos3.z;
            FUN_001e9040(0.0f, 0x21, &pos2, &vel, 0, 0, 0, 0, 0);
        }
        return;
    }
    u32 t = ((u32)((*(u64*)((u8*)self + 0x48) >> 54) + D_004CD124)) & 0xFF;
    if (t < 10 || (t - 0x1A) < 0x2C || (t - 0x65) < 0x3B || (t - 0xB0) < 0x18 || t > 0xEB) {
        return;
    }
    vel.z += 0.05f;
    if (FUN_003774a8(D_006F44D0) != 3) {
        pos3.x = self->m_sLeanMatrix.m_matrix.right.x * 0.08f;
        pos3.y = self->m_sLeanMatrix.m_matrix.right.y * 0.08f;
        pos3.z = self->m_sLeanMatrix.m_matrix.right.z * 0.08f;
        pos2.x = vel.x + pos3.x;
        pos2.y = vel.y + pos3.y;
        pos2.z = vel.z + pos3.z;
        FUN_001e9040(0.1f, 0x21, &pos, &pos2, 0, 0, 0, 0, 1000);
    } else if ((((*(u64*)((u8*)self + 0x48) >> 54) + D_004CD124) & 1) == 0) {
        vel.x = self->m_vecFrictionMoveSpeed.x * 0.8f;
        vel.y = self->m_vecFrictionMoveSpeed.y * 0.8f;
        vel.z = self->m_vecFrictionMoveSpeed.z * 0.8f;
        pos3.x = self->m_sLeanMatrix.m_matrix.right.x * 0.07f;
        pos3.y = self->m_sLeanMatrix.m_matrix.right.y * 0.07f;
        pos3.z = self->m_sLeanMatrix.m_matrix.right.z * 0.07f;
        pos2.x = vel.x + pos3.x;
        pos2.y = vel.y + pos3.y;
        pos2.z = vel.z + pos3.z;
        FUN_001e9040(0.1f, 0x21, &pos, &pos2, 0, 0, 0, 0, 1000);
    }
}

extern "C" s32 FUN_0033dca0(CBike* self, f32* colPt, s32 bForce) {
    u8 surf = *((u8*)colPt + 0x32);
    if (bForce == 0 && surf != 0x12 && surf != 0x21) {
        return 0;
    }
    CVectorPad pos, vel;
    switch (surf) {
    case 2: {
        pos.x = colPt[0]; pos.y = colPt[1]; pos.z = colPt[2]; pos.pad = colPt[3];
        vel.x = self->m_vecFrictionMoveSpeed.x * -0.05f;
        vel.y = self->m_vecFrictionMoveSpeed.y * -0.05f;
        u32 col = 0xFF081808;
        for (s32 i = 3; i >= 0; i--) {
            f32 r1 = FUN_004080b8();
            f32 r2 = FUN_004080b8();
            vel.z = (0.04f - 0.03f) * r2 + 0.03f;
            FUN_001e9078(D_0048879C + (D_004887A0 - D_0048879C) * r1, 3, &pos, &vel, 0, &col, 0, 0, 0);
        }
        return 0;
    }
    case 3: {
        pos.x = colPt[0]; pos.y = colPt[1]; pos.z = colPt[2]; pos.pad = colPt[3];
        vel.x = self->m_vecFrictionMoveSpeed.x * -0.05f;
        vel.y = self->m_vecFrictionMoveSpeed.y * -0.05f;
        u32 col = 0xFF404040;
        for (s32 i = 3; i >= 0; i--) {
            f32 r1 = FUN_004080b8();
            f32 r2 = FUN_004080b8();
            vel.z = (0.04f - 0.03f) * r2 + 0.03f;
            FUN_001e9078(D_0048879C + (D_004887A0 - D_0048879C) * r1, 3, &pos, &vel, 0, &col, 0, 0, 0);
        }
        return 1;
    }
    case 4: {
        pos.x = colPt[0]; pos.y = colPt[1]; pos.z = colPt[2]; pos.pad = colPt[3];
        vel.x = self->m_vecFrictionMoveSpeed.x * -0.05f;
        vel.y = self->m_vecFrictionMoveSpeed.y * -0.05f;
        u32 col = 0xFF102040;
        for (s32 i = 3; i >= 0; i--) {
            FUN_004080b8();
            f32 r2 = FUN_004080b8();
            vel.z = 0.03f + (0.04f - 0.03f) * r2;
            FUN_001e9078(D_0048879C, 3, &pos, &vel, 0, &col, 0, 0, 0);
        }
        return 0;
    }
    case 0x12:
    case 0x21: {
        if ((D_004CD124 & 2) == 0) {
            pos.x = colPt[0]; pos.y = colPt[1]; pos.z = colPt[2]; pos.pad = colPt[3];
            vel.x = self->m_vecFrictionMoveSpeed.x * 0.75f;
            vel.y = self->m_vecFrictionMoveSpeed.y * 0.75f;
            u32 col = 0xFF8CA5AA;
            for (s32 i = 0; i >= 0; i--) {
                f32 vx = self->m_vecFrictionMoveSpeed.x;
                f32 vy = self->m_vecFrictionMoveSpeed.y;
                f32 vz = self->m_vecFrictionMoveSpeed.z;
                f32 sz = __builtin_sqrtf(vx * vx + vy * vy + vz * vz) * 0.8f;
                f32 r = FUN_004080b8();
                vel.z = 0.02f + (0.055f - 0.02f) * r;
                FUN_001e9078(sz, 4, &pos, &vel, 0, &col, 0, 0, 0);
            }
        }
        return 0;
    }
    default:
        if (D_004CD13C > 0.01f) {
            pos.x = colPt[0]; pos.y = colPt[1]; pos.z = colPt[2] + 0.25f; pos.pad = colPt[3];
            u32 col = 0x00403030;
            vel.x = pos.x; vel.y = pos.y; vel.z = pos.z + 0.25f; vel.pad = pos.pad;
            CVectorPad zeroVel;
            zeroVel.x = 0.0f; zeroVel.y = 0.0f;
            zeroVel.z = FUN_004080b8() * 0.035f + 0.005f;
            FUN_001e9078(FUN_004080b8() * 0.4f + 0.1f, 0x27, &vel, &zeroVel, 0, &col, 0, 0, 0);
            return 0;
        }
        return 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_0033d5a0);
INCLUDE_ASM("asm/nonmatchings/bike", FUN_0033dca0);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_0033e238(void* ped, CBike* bike, u32* animInfo, void* handling) {
    CBike* bikeRide = NULL;
    CBike* carRide = NULL;
    u8 wheelie = 0;
    s32 isPlayer = FUN_0020c310(ped);
    s32 vehType = bike->m_nUnk354;
    if (vehType == 6 || vehType == 8) {
        wheelie = bike->m_nUnk668;
        bikeRide = bike;
    } else if (vehType == 0 || vehType == 9) {
        wheelie = *(u8*)((u8*)bike + 0x7FC);
        carRide = bike;
    }
    void* clump = *(void**)((u8*)ped + 0x50);
    u8* leanL = (u8*)FUN_001787e8(clump, 0xBD);
    u8* leanR = (u8*)FUN_001787e8(clump, 0xBE);
    u8* still = (u8*)FUN_001787e8(clump, FUN_003468f0(bike));
    u8* leanF = NULL;
    u8* leanB = NULL;
    if (isPlayer != 0) {
        leanF = (u8*)FUN_001787e8(clump, 0xC0);
        leanB = (u8*)FUN_001787e8(clump, 0xBF);
    }
    u8* driveBack = (u8*)FUN_001787e8(clump, FUN_003468d8(bike));
    u8* look = (u8*)FUN_001787e8(clump, 0xC9);
    if (look == NULL) {
        look = (u8*)FUN_001787e8(clump, 0xCA);
        if (look == NULL) {
            look = (u8*)FUN_001787e8(clump, 0xCB);
        }
    }
    f32 fwdSpeed = bike->m_vecFrictionMoveSpeed.x * bike->m_matrix.up.x
                 + bike->m_vecFrictionMoveSpeed.y * bike->m_matrix.up.y
                 + bike->m_vecFrictionMoveSpeed.z * bike->m_matrix.up.z;
    if (bike->m_nUnk354 == 8 && (driveBack != NULL || look != NULL)) {
        *(u8*)((u8*)bike + 0x5E9) = 0;
    }
    f32 spdSq = bike->m_vecMoveSpeed.x * bike->m_vecMoveSpeed.x
              + bike->m_vecMoveSpeed.y * bike->m_vecMoveSpeed.y
              + bike->m_vecMoveSpeed.z * bike->m_vecMoveSpeed.z;
    if (spdSq > 0.3f * 0.3f) {
        FUN_003f0a58(bike, 0x2F, 0, *(f32*)&ped, 0);
        void* p0 = FUN_003f3968(bike, 0);
        if (p0 != NULL && p0 != ped) {
            FUN_003f0a58(bike, 0x2F, 0, *(f32*)&p0, 0);
        }
    }
    f32 blendRem = 1.0f;
    f32 f21 = 0.0f;
    f32 absFwd = (fwdSpeed < 0.0f) ? -fwdSpeed : fwdSpeed;
    if (look != NULL || absFwd >= 0.02f || bike->m_nUnk354 == 9) {
        if (fwdSpeed < 0.0f) {
            f32 thresh = (bike->m_nUnk354 == 9) ? 7.0f : 3.5f;
            u8* bh = (u8*)bike->m_pHandlingData;
            if (fwdSpeed >= thresh * *(f32*)(bh + 0x58) ||
                (wheelie == 0 && (bike->m_matrix.at.z >= -0.5f || (u32)(D_004CD104 - *(s32*)((u8*)bike + 0x68)) > 99))) {
                if (*(f32*)((u8*)bike + 0x25C) < 0.0f && fwdSpeed > *(f32*)(bh + 0x58) * 1.5f) {
                    if (driveBack == NULL || (*(f32*)(driveBack + 0x10) < 1.0f && *(f32*)(driveBack + 0x24) <= 0.0f)) {
                        if (D_0048F048 == NULL) FUN_0046fe00();
                        driveBack = (u8*)FUN_00225148(4.0f, D_0048F048, clump, animInfo[0], FUN_003468d8(bike));
                    }
                } else {
                    if (isPlayer != 0 && fwdSpeed < *(f32*)(bh + 0x58) * 1.5f) {
                        f21 = -1.0f;
                    }
                    if (still != NULL && *(f32*)(still + 0x24) >= 0.0f) {
                        *(f32*)(still + 0x24) = -4.0f;
                    }
                    if (driveBack != NULL && *(f32*)(driveBack + 0x24) >= 0.0f) {
                        *(f32*)(driveBack + 0x24) = -4.0f;
                    }
                }
            } else {
                FUN_003f0a58(bike, 0x2F, 0, *(f32*)&ped, 0);
                void* p0 = FUN_003f3968(bike, 0);
                if (p0 != NULL && p0 != ped) {
                    FUN_003f0a58(bike, 0x2F, 0, *(f32*)&p0, 0);
                }
            }
        } else {
            if (still != NULL && *(f32*)(still + 0x24) >= 0.0f) {
                *(f32*)(still + 0x24) = -4.0f;
            }
            if (driveBack != NULL && *(f32*)(driveBack + 0x24) >= 0.0f) {
                *(f32*)(driveBack + 0x24) = -4.0f;
            }
        }
    } else if (still == NULL || (*(f32*)(still + 0x10) < 1.0f && *(f32*)(still + 0x24) <= 0.0f)) {
        if (D_0048F048 == NULL) FUN_0046fe00();
        still = (u8*)FUN_00225148(2.0f, D_0048F048, clump, animInfo[0], FUN_003468f0(bike));
    }

    if (still != NULL) {
        f32 b = *(f32*)(still + 0x10) + *(f32*)(still + 0x24) * D_004CD300 * 0.02f;
        if (b >= 1.0f) b = 1.0f;
        blendRem = 1.0f - b;
    }
    if (look != NULL) {
        f32 b = *(f32*)(look + 0x10) + *(f32*)(look + 0x24) * D_004CD300 * 0.02f;
        if (b >= blendRem) b = blendRem;
        blendRem -= b;
    }
    if (driveBack != NULL) {
        f32 b = *(f32*)(driveBack + 0x10) + *(f32*)(driveBack + 0x24) * D_004CD300 * 0.02f;
        if (b >= blendRem) b = blendRem;
        blendRem -= b;
    }

    f32 steerNorm = *(f32*)&animInfo[2] / *(f32*)((u8*)handling + 0x14);
    if (f21 == -1.0f) steerNorm = 0.0f;
    if (steerNorm > 1.0f) steerNorm = 1.0f;
    else if (steerNorm < -1.0f) steerNorm = -1.0f;
    f32 damp = FUN_0044aa28(0.86f, D_004CD110);
    *(f32*)&animInfo[5] = steerNorm * (1.0f - damp) + *(f32*)&animInfo[5] * damp;

    if (isPlayer == 0 || FUN_003f3968(bike, 0) != NULL) {
        f21 = 0.0f;
        if (bikeRide != NULL) {
            *(u64*)((u8*)bikeRide + 0x588) &= ~0x1000000000ULL;
        }
    } else {
        f32 f16 = 1.0f;
        if (f21 > -1.0f) {
            f21 = *(f32*)&animInfo[4];
            if (bikeRide == NULL) {
                if (carRide != NULL && *(f32*)((u8*)carRide + 0x690) <= 0.0f && *(f32*)((u8*)carRide + 0x694) <= 0.0f &&
                    carRide->m_matrix.at.z > 0.0f && (*(f32*)((u8*)carRide + 0x698) > 0.0f || *(f32*)((u8*)carRide + 0x69C) > 0.0f)) {
                    f16 = *(f32*)((u8*)handling + 0x28) - carRide->m_matrix.at.z;
                }
            } else {
                *(u64*)((u8*)bikeRide + 0x588) &= ~0x1000000000ULL;
                if (bikeRide->m_afWheelTimer[0] <= 0.0f) {
                    if (bikeRide->m_afWheelTimer[1] <= 0.0f && bikeRide->m_matrix.at.z > 0.0f &&
                        (bikeRide->m_afWheelTimer[2] > 0.0f || bikeRide->m_afWheelTimer[3] > 0.0f)) {
                        f16 = *(f32*)((u8*)handling + 0x28) - bikeRide->m_matrix.at.z;
                        if (f16 < *(f32*)((u8*)handling + 0x28) * 0.5f) {
                            *(u64*)((u8*)bikeRide + 0x588) |= 0x1000000000ULL;
                        }
                    } else if ((bikeRide->m_afWheelTimer[2] > 0.0f || bikeRide->m_afWheelTimer[3] > 0.0f || bikeRide->m_matrix.at.z <= 0.0f) &&
                               (bikeRide->m_afWheelTimer[0] > 0.0f || bikeRide->m_afWheelTimer[1] > 0.0f) &&
                               (*(f32*)((u8*)handling + 0x2C) - bikeRide->m_matrix.at.z > *(f32*)((u8*)handling + 0x2C) * 0.6f)) {
                        *(u64*)((u8*)bikeRide + 0x588) |= 0x1000000000ULL;
                    }
                } else {
                    if ((bikeRide->m_afWheelTimer[2] > 0.0f || bikeRide->m_afWheelTimer[3] > 0.0f || bikeRide->m_matrix.at.z <= 0.0f) &&
                        (bikeRide->m_afWheelTimer[0] > 0.0f || bikeRide->m_afWheelTimer[1] > 0.0f) &&
                        (*(f32*)((u8*)handling + 0x2C) - bikeRide->m_matrix.at.z > *(f32*)((u8*)handling + 0x2C) * 0.6f)) {
                        *(u64*)((u8*)bikeRide + 0x588) |= 0x1000000000ULL;
                    }
                }
            }
            if (f16 < 0.15f) {
                if (f21 < 0.25f) f21 = 0.25f;
            } else if (*(f32*)((u8*)bike + 0x260) > 0.5f && fwdSpeed > 0.01f) {
                if (f21 < 0.1f) f21 = 0.1f;
            } else if (*(f32*)((u8*)bike + 0x25C) > 0.5f && f21 <= 0.0f &&
                       fwdSpeed < *(f32*)((u8*)bike->m_pHandlingData + 0x54) * 0.3f) {
                if (f21 < 0.1f) f21 = 0.1f;
            }
            f32 absS = (steerNorm < 0.0f) ? -steerNorm : steerNorm;
            if (absS > 0.3f) {
                f32 sc = 1.0f - (absS - 0.3f) * 3.846154f;
                f21 *= (sc > 0.0f) ? sc : 0.0f;
            }
        }
    }

    if (isPlayer == 0) {
        *(f32*)&animInfo[6] = 0.0f;
    } else {
        f32 d2 = FUN_0044aa28(0.89f, D_004CD110);
        *(f32*)&animInfo[6] = f21 * (1.0f - d2) + *(f32*)&animInfo[6] * d2;
    }

    f32 s5 = *(f32*)&animInfo[5];
    f32 abs5 = (s5 < 0.0f) ? -s5 : s5;
    f32 wLR, wFB = 0.0f;
    if (abs5 > 0.56f || isPlayer == 0) {
        wLR = 1.0f * blendRem;
    } else {
        f32 s6 = *(f32*)&animInfo[6];
        f32 abs6 = (s6 < 0.0f) ? -s6 : s6;
        if (abs6 > 0.56f) {
            wFB = 1.0f;
            wLR = 0.0f;
        } else {
            f32 mag = __builtin_sqrtf(s6 * s6 + s5 * s5);
            if (mag > 0.01f) {
                abs5 = (s5 / mag < 0.0f) ? -(s5 / mag) : (s5 / mag);
                wFB = (s6 / mag < 0.0f) ? -(s6 / mag) : (s6 / mag);
            } else {
                wFB = abs6;
            }
            wLR = abs5 * blendRem;
        }
    }

    if (isPlayer != 0) {
        if (leanF == NULL) {
            if (D_0048F048 == NULL) FUN_0046fe00();
            leanF = (u8*)FUN_00224fd0(D_0048F048, clump, animInfo[0], 0xC0);
        }
        if (leanB == NULL) {
            if (D_0048F048 == NULL) FUN_0046fe00();
            leanB = (u8*)FUN_00224fd0(D_0048F048, clump, animInfo[0], 0xBF);
        }
        f32 a6 = *(f32*)&animInfo[6];
        if (a6 >= 0.0f) {
            *(f32*)(leanF + 0x10) = wFB * blendRem;
            FUN_0018eb70(*(f32*)(*(u8**)(leanF + 0x20) + 0x20) * a6, leanF);
            *(u32*)(leanF + 8) &= ~1U;
            *(f32*)(leanB + 0x10) = 0.0f;
        } else {
            *(f32*)(leanB + 0x10) = wFB * blendRem;
            FUN_0018eb70(*(f32*)(*(u8**)(leanB + 0x20) + 0x20) * (-a6), leanB);
            *(u32*)(leanB + 8) &= ~1U;
            *(f32*)(leanF + 0x10) = 0.0f;
        }
    }
    if (leanL == NULL) {
        if (D_0048F048 == NULL) FUN_0046fe00();
        leanL = (u8*)FUN_00224fd0(D_0048F048, clump, animInfo[0], 0xBD);
    }
    if (leanR == NULL) {
        if (D_0048F048 == NULL) FUN_0046fe00();
        leanR = (u8*)FUN_00224fd0(D_0048F048, clump, animInfo[0], 0xBE);
    }
    f32 a5 = *(f32*)&animInfo[5];
    if (a5 >= 0.0f) {
        *(f32*)(leanR + 0x10) = wLR;
        FUN_0018eb70(*(f32*)(*(u8**)(leanR + 0x20) + 0x20) * a5, leanR);
        *(u32*)(leanR + 8) &= ~1U;
        *(f32*)(leanL + 0x10) = 0.0f;
    } else {
        *(f32*)(leanL + 0x10) = wLR;
        FUN_0018eb70(*(f32*)(*(u8**)(leanL + 0x20) + 0x20) * (-a5), leanL);
        *(u32*)(leanL + 8) &= ~1U;
        *(f32*)(leanR + 0x10) = 0.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_0033e238);
#endif

INCLUDE_ASM("asm/nonmatchings/bike", FUN_0033f010);

extern "C" void FUN_00343f30(CBike* self) {
    void* mi = (self->m_nModelIndex < D_004CD10C) ? D_00486518[self->m_nModelIndex] : NULL;
    *(s32*)((u8*)self + 0x288) = D_004CD104 + 3000;
    FUN_00395190(mi, (u8*)self + 0x224, (u8*)self + 0x228);
    FUN_003c3e58(self);
}

#ifdef NON_MATCHING
extern "C" s32 FUN_00343fa8(CBike* self, CEntity* other, void* arg3) {
    if (((*(u64*)((u8*)self + 0x48) >> 4) & 0x1F) != 2) {
        self->m_nFlags268 |= 0x10ULL;
    }
    if (FUN_003c3f58(self, other) == 0) {
        return 0;
    }
    f32 prevSusp[4];
    prevSusp[0] = self->m_afWheelSuspHeights[0];
    prevSusp[1] = self->m_afWheelSuspHeights[1];
    prevSusp[2] = self->m_afWheelSuspHeights[2];
    prevSusp[3] = self->m_afWheelSuspHeights[3];
    s32 hits = 0;
    void* otherCol = *(void**)((u8*)D_00486518[other->m_nModelIndex] + 0x14);
    void* selfCol = *(void**)((u8*)D_00486518[self->m_nModelIndex] + 0x14);
    if ((*(u64*)((u8*)self + 0xE8) & 0x500000000000ULL) == 0) {
        u64 type = *(u64*)((u8*)other + 0x48) & 0xEULL;
        if (type == 6) {
            *(u8*)((u8*)selfCol + 0x35) = 0;
        } else if (self->m_nModelIndex == -0x3B6 && type == 4) {
            *(u8*)((u8*)selfCol + 0x35) = 0;
        }
    } else {
        *(u8*)((u8*)selfCol + 0x35) = 0;
    }
    u8* colPts = (u8*)self + 0x440;
    s32 res = FUN_002b8ed0(self, selfCol, other, otherCol, arg3, colPts, self->m_afWheelSuspHeights);
    if (*(u8*)((u8*)selfCol + 0x35) == 0) {
        *(u8*)((u8*)selfCol + 0x35) = 4;
    } else {
        s32 i;
        for (i = 0; i < 4; i++) {
            if (self->m_afWheelSuspHeights[i] < 1.0f && self->m_afWheelSuspHeights[i] < prevSusp[i]) {
                hits++;
                u64 type = *(u64*)((u8*)other + 0x48) & 0xEULL;
                if (type == 4 || type == 8) {
                    *(CEntity**)((u8*)self + 0x608 + i * 4) = other;
                    if (other != NULL) {
                        FUN_0036d480(other, (u8*)self + 0x608 + i * 4);
                    }
                    f32* cp = (f32*)(colPts + i * 0x40);
                    self->m_aWheelColPos[i].x = cp[0] - other->m_matrix.pos.x;
                    self->m_aWheelColPos[i].y = cp[1] - other->m_matrix.pos.y;
                    self->m_aWheelColPos[i].z = cp[2] - other->m_matrix.pos.z;
                }
                *(u8*)((u8*)self + 0x137) = colPts[i * 0x40 + 0x32];
                if ((*(u64*)((u8*)other + 0x48) & 0xEULL) == 2) {
                    *(CEntity**)((u8*)self + 0x250) = other;
                }
            }
        }
    }
    if (res > 0 || hits > 0) {
        FUN_0034a930(self, other);
        if ((*(u64*)((u8*)other + 0x48) & 0xEULL) != 2) {
            FUN_0034a930(other, self);
        }
        if (res < 1) {
            return res;
        }
        u64 type = *(u64*)((u8*)other + 0x48) & 0xEULL;
        if (type == 2 || (type == 8 && (*(u64*)((u8*)other + 0xE8) & 0x400000000ULL) != 0)) {
            *(u64*)((u8*)self + 0x48) = (*(u64*)((u8*)self + 0x48) & ~0x200000000ULL) | 0x200000000ULL;
        }
    }
    return res;
}
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00343fa8);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00344360(CBike* self, u8 padIdx) {
    f32 fwdSpeed = self->m_vecFrictionMoveSpeed.x * self->m_matrix.up.x
                 + self->m_vecFrictionMoveSpeed.y * self->m_matrix.up.y
                 + self->m_vecFrictionMoveSpeed.z * self->m_matrix.up.z;
    void* pad = FUN_002852a8(padIdx);
    if (FUN_002860b0(pad) != 0) {
        FUN_003f3718(self, 1);
    } else {
        FUN_003f3718(self, FUN_00285fa0(FUN_002852a8(padIdx)) != 0);
    }
    s32 steerIn = FUN_002852c0(FUN_002852a8(padIdx));
    f32 steer = *(f32*)((u8*)self + 0x350) + ((f32)(-steerIn) * 0.0078125f - *(f32*)((u8*)self + 0x350)) * D_004CD110 * 0.2f;
    if (steer < -1.0f) steer = -1.0f;
    if (steer > 1.0f) steer = 1.0f;
    *(f32*)((u8*)self + 0x350) = steer;

    s32 leanIn = FUN_00285460(FUN_002852a8(padIdx));
    f32 lean = *(f32*)((u8*)self + 0x688) + ((f32)(-leanIn) * 0.0078125f - *(f32*)((u8*)self + 0x688)) * D_004CD110 * 0.2f;
    if (lean < -1.0f) lean = -1.0f;
    if (lean > 1.0f) lean = 1.0f;
    *(f32*)((u8*)self + 0x688) = lean;

    s32 accel = FUN_002861d0(FUN_002852a8(padIdx));
    s32 brake = FUN_00286030(FUN_002852a8(padIdx));
    f32 pedal = (f32)(accel - brake) * 0.003921569f;
    if (((fwdSpeed < 0.0f) ? -fwdSpeed : fwdSpeed) < 0.01f) {
        if ((f32)FUN_002861d0(FUN_002852a8(padIdx)) > 150.0f && (f32)FUN_00286030(FUN_002852a8(padIdx)) > 150.0f) {
            *(f32*)((u8*)self + 0x25C) = (f32)FUN_002861d0(FUN_002852a8(padIdx)) * 0.003921569f;
            self->m_nUnk5F4 = 1;
            *(f32*)((u8*)self + 0x260) = (f32)FUN_00286030(FUN_002852a8(padIdx)) * 0.003921569f;
        } else {
            *(f32*)((u8*)self + 0x25C) = pedal;
            *(f32*)((u8*)self + 0x260) = 0.0f;
        }
    } else if (fwdSpeed >= 0.0f) {
        if (pedal < 0.0f) {
            *(f32*)((u8*)self + 0x25C) = 0.0f;
            *(f32*)((u8*)self + 0x260) = -pedal;
        } else {
            *(f32*)((u8*)self + 0x25C) = pedal;
            *(f32*)((u8*)self + 0x260) = 0.0f;
        }
    } else {
        if (pedal >= 0.0f) {
            *(f32*)((u8*)self + 0x25C) = 0.0f;
            *(f32*)((u8*)self + 0x260) = pedal;
        } else {
            *(f32*)((u8*)self + 0x25C) = pedal;
            *(f32*)((u8*)self + 0x260) = 0.0f;
        }
    }

    f32 s = *(f32*)((u8*)self + 0x350);
    f32 absS = (s < 0.0f) ? -s : s;
    D_006F2B1C = absS * s;
    *(f32*)((u8*)self + 0x258) = D_006F2B1C * 0.017453294f * *(f32*)((u8*)self->m_pHandlingData + 0x68);
    if (self->m_nFlags260 & 0x0010000000000000ULL) {
        if (((D_004CD104 >> 10) & 0xF) < 12) {
            *(f32*)((u8*)self + 0x25C) = 1.0f;
        }
        if ((((D_004CD104 >> 10) + 6) & 0xF) < 12) {
            *(f32*)((u8*)self + 0x260) = 0.0f;
        }
        FUN_003f3718(self, 0);
        if ((D_004CD104 & 0x800) == 0) {
            *(f32*)((u8*)self + 0x258) -= 0.03f;
        } else {
            *(f32*)((u8*)self + 0x258) += 0.08f;
        }
    }
    u8* p0 = (u8*)FUN_002852a8(0);
    if (*(s16*)(p0 + 0x96) != 0 || p0[0x98] != 0 || *(s32*)((u8*)self + 0x35C) != 0) {
        *(f32*)((u8*)self + 0x260) = 1.0f;
        FUN_003f3718(self, 1);
        *(f32*)((u8*)self + 0x25C) = 0.0f;
        FUN_00237c30(FUN_0024a430());
        f32 vx = self->m_vecFrictionMoveSpeed.x;
        f32 vy = self->m_vecFrictionMoveSpeed.y;
        f32 vz = self->m_vecFrictionMoveSpeed.z;
        f32 spd = __builtin_sqrtf(vx * vx + vy * vy + vz * vz);
        if (spd > 0.28f) {
            f32 sc = 0.28f / spd;
            CVectorPad nv;
            nv.x = vx * sc;
            nv.y = vy * sc;
            nv.z = vz * sc;
            FUN_003562c0(self, &nv);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00344360);
#endif

INCLUDE_ASM("asm/nonmatchings/bike", func_00344840);

extern "C" void func_00344AD0(CBike* self, void* ent) {
    void** p = (void**)self->m_afUnk608;
    for (s32 i = 3; i >= 0; i--, p++) {
        if (*p == ent) {
            *p = NULL;
        }
    }
}

#ifdef NON_MATCHING
extern "C" s32 FUN_00344af8(CBike* self, u32* out) {
    u8* chassis = (u8*)self->m_aBikeNodes[1];
    void* mi = (self->m_nModelIndex < D_004CD10C) ? D_00486518[self->m_nModelIndex] : NULL;
    CColModel* col = *(CColModel**)((u8*)mi + 0x14);
    CColModel* outCol = (CColModel*)out;
    struct Sphere16 { u64 lo, hi; } __attribute__((aligned(16)));
    *(Sphere16*)&outCol->m_boundSphere = *(Sphere16*)&col->m_boundSphere;
    outCol->m_boundBox.m_vecMin.x = col->m_boundBox.m_vecMin.x;
    outCol->m_boundBox.m_vecMin.y = col->m_boundBox.m_vecMin.y;
    outCol->m_boundBox.m_vecMin.z = col->m_boundBox.m_vecMin.z;
    outCol->m_boundBox.m_vecMin.pad = col->m_boundBox.m_vecMin.pad;
    outCol->m_boundBox.m_vecMax.x = col->m_boundBox.m_vecMax.x;
    outCol->m_boundBox.m_vecMax.y = col->m_boundBox.m_vecMax.y;
    outCol->m_boundBox.m_vecMax.z = col->m_boundBox.m_vecMax.z;
    outCol->m_boundBox.m_vecMax.pad = col->m_boundBox.m_vecMax.pad;
    CMatrix mat;
    u8* frm = (u8*)self->m_aBikeNodes[4];
    mat = *(CMatrix*)(frm + 0x10);
    for (u8* p = *(u8**)(frm + 4); p != NULL; ) {
        FUN_002c0988(&mat, p + 0x10, 2);
        p = *(u8**)(p + 4);
        if (p == chassis) p = NULL;
    }
    CVector pos;
    pos.x = mat.pos.x;
    pos.y = mat.pos.y;
    pos.z = mat.pos.z;
    FUN_0031a1e0(*(f32*)((u8*)mi + 0x58) * 0.5f, (void*)out[14], &pos, 0x17, 0xD);

    frm = (u8*)self->m_aBikeNodes[5];
    mat = *(CMatrix*)(frm + 0x10);
    for (u8* p = *(u8**)(frm + 4); p != NULL; ) {
        FUN_002c0988(&mat, p + 0x10, 2);
        p = *(u8**)(p + 4);
        if (p == chassis) p = NULL;
    }
    pos.x = mat.pos.x;
    pos.y = mat.pos.y;
    pos.z = mat.pos.z;
    FUN_0031a1e0(*(f32*)((u8*)mi + 0x58) * 0.5f, (void*)(out[14] + 0x20), &pos, 0x17, 0xF);
    *((u8*)out + 0x34) = 2;
    return 1;
}

extern "C" void FUN_00344d28(CBike* self, u32 wheel, s32 bImpulse) {
    wheel &= 0xFF;
    if (*(u64*)((u8*)self + 0x268) & 0x800ULL) {
        return;
    }
    switch (wheel) {
        case 0xD:
            wheel = 0;
            break;
        case 0xF:
            wheel = 1;
            break;
    }
    u8* status = &self->m_anWheelStatus[wheel];
    if (*status == 0) {
        *status = 1;
        FUN_002fa458(0.0f, 1.0f, D_00520D60, self->m_audioEntityId, 0xF, *(void**)((u8*)self + 0x384));
        if (self->m_nEntityStatus == 2) {
            self->m_nEntityStatus = 3;
            FUN_0043b558(self);
        }
        if (bImpulse != 0) {
            f32 r = FUN_004080b8();
            f32 range = D_004887AC;
            f32 mag = (-range + (range - (-range)) * r) * self->m_fMass;
            CMatrix* m = (CMatrix*)self;
            FUN_00347d20(mag * m->right.x, mag * m->right.y, mag * m->right.z, self);
            r = FUN_004080b8();
            range = D_004887AC;
            mag = (-range + (range - (-range)) * r) * self->m_fTurnMass;
            FUN_00347e78(mag * m->right.x, mag * m->right.y, mag * m->right.z, m->up.x, m->up.y, m->up.z, self);
        }
    }
    void* driver = *(void**)((u8*)self + 0x384);
    if (driver == NULL) {
        return;
    }
    if (wheel == 0xD) {
        if (self->m_afWheelSuspHeights[0] >= 1.0f && self->m_afWheelSuspHeights[1] >= 1.0f) {
            return;
        }
    } else {
        if (wheel != 0xE) {
            return;
        }
        if (self->m_afWheelSuspHeights[2] >= 1.0f && self->m_afWheelSuspHeights[3] >= 1.0f) {
            return;
        }
    }
    f32 vx = *(f32*)((u8*)self + 0x140);
    f32 vy = *(f32*)((u8*)self + 0x144);
    f32 vz = *(f32*)((u8*)self + 0x148);
    f32 spd = __builtin_sqrtf(vx * vx + vy * vy + vz * vz);
    if (spd > D_004887B0 && ((((*(u64*)((u8*)self + 0x48) >> 4) & 0x1F) != 0) || spd > D_004887B4)) {
        if (wheel == 0xD) {
            FUN_003f0a58(self, 0x2A, 0, *(f32*)&driver, 0);
            if (FUN_003f3968(self, 0) != NULL) {
                FUN_003f0a58(self, 0x2A, 0, *(f32*)((u8*)self + 0x384), 0);
            }
        } else {
            FUN_00347e78(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, self);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00344af8);
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00344d28);
#endif

extern "C" void FUN_00345078(void) {
}

extern "C" void FUN_00345080(CBike* self) {
    self->m_anWheelStatus[1] = 0;
    self->m_anWheelStatus[0] = 0;
    self->m_nFlags260 &= ~0x0200000000000000ULL;
    *(u64*)((u8*)self + 0x588) &= ~0x0000000800000000ULL;
}

#ifdef NON_MATCHING
extern "C" void FUN_003450d0(CBike* self) {
    u8 bVar2 = 0;
    u16 door = *(u16*)((u8*)self + 0x22E);
    if (door != 0 && door != 0xFFFF) {
        bVar2 = (((*(u64*)((u8*)self + 0x48) >> 4) & 0x1F) != 5);
    }
    if (!bVar2 && *(s32*)((u8*)self + 0x2B4) == 0) {
        u8* p2c1 = (u8*)self + 0x2C1;
        if (*p2c1 == 0) {
            u8 bVar3 = (u8)FUN_00408058();
            bVar3 = (bVar3 & 0x7F) + 0x96;
            u8 bVar4 = bVar3 & 7;
            *p2c1 = bVar3;
            if (bVar4 > 1) {
                void* audio = *(void**)((u8*)self + 0x384);
                if (bVar4 > 3) {
                    if (audio == NULL) return;
                    FUN_00174a90(audio, 0x91);
                    return;
                }
                if (audio != NULL) {
                    FUN_00174a90(audio, 0x91);
                }
            }
            *(s32*)((u8*)self + 0x2B4) = 0x2D;
        } else {
            (*p2c1)--;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_003450d0);
#endif

extern "C" void FUN_003451a8(CBike* self) {
    if (((u32)(*(u64*)((u8*)self + 0x218) >> 17) & 1) || ((u32)(*(u64*)((u8*)self + 0x218) >> 16) & 1)) {
        typedef void (*Fn)(CBike*);
        Fn fn = *(Fn*)(*(u8**)((u8*)self + 0x5C) + 200);
        fn(self);
    }
}

INCLUDE_ASM("asm/nonmatchings/bike", func_003451F8);

#ifdef NON_MATCHING
extern "C" void FUN_00345200(CBike* self) {
    if (*(s32*)((u8*)self + 0x3B0) != 0) {
        return;
    }
    f32 lean = *(f32*)((u8*)self + 0x680);
    f32 absLean = (lean < 0.0f) ? -lean : lean;
    f32 pitch = absLean * -0.05f;
    f32 sp = FUN_0044a0e0(pitch);
    f32 cp = FUN_0044a2d0(pitch);
    f32 sl = FUN_0044a0e0(lean);
    f32 cl = FUN_0044a2d0(lean);

    self->m_sLeanMatrix.m_matrix = self->m_matrix;
    if (self->m_sLeanMatrix.m_pMatrix != NULL) {
        *self->m_sLeanMatrix.m_pMatrix = self->m_sLeanMatrix.m_matrix;
    }

    CMatrix rot;
    rot.right.x = cl;        rot.right.y = 0.0f; rot.right.z = -sl;
    rot.up.x = sl * cp;      rot.up.y = cp;      rot.up.z = cl * cp;
    rot.at.x = sl * sp;      rot.at.y = -cp;     rot.at.z = cl * sp;
    // Note: rot.up.y = cp, rot.at.y = -sp (from Ghidra: fVar14 = -cp? Wait: fVar2 = sin, fVar3 = cos)
    // Actually in Ghidra: fVar2=sin(pitch), fVar3=cos(pitch), fVar14=-cos(pitch)? Let's match exact matrix:
    // rot * m_sLeanMatrix.m_matrix
    CMatrix m = self->m_sLeanMatrix.m_matrix;
    CMatrix* dst = &self->m_sLeanMatrix.m_matrix;
    dst->right.x = m.right.x * cl + m.at.x * (-sl);
    dst->right.y = m.right.y * cl + m.at.y * (-sl);
    dst->right.z = m.right.z * cl + m.at.z * (-sl);
    dst->up.x = m.right.x * (sl * cp) + m.up.x * sp + m.at.x * (cl * cp);
    dst->up.y = m.right.y * (sl * cp) + m.up.y * sp + m.at.y * (cl * cp);
    dst->up.z = m.right.z * (sl * cp) + m.up.z * sp + m.at.z * (cl * cp);
    dst->at.x = m.right.x * (sl * sp) + m.up.x * (-cp) + m.at.x * (cl * sp);
    dst->at.y = m.right.y * (sl * sp) + m.up.y * (-cp) + m.at.y * (cl * sp);
    dst->at.z = m.right.z * (sl * sp) + m.up.z * (-cp) + m.at.z * (cl * sp);
    if (self->m_sLeanMatrix.m_pMatrix != NULL) {
        *self->m_sLeanMatrix.m_pMatrix = self->m_sLeanMatrix.m_matrix;
    }

    u8* mi = (self->m_nModelIndex < D_004CD10C) ? (u8*)D_00486518[self->m_nModelIndex] : NULL;
    u8* col = *(u8**)(mi + 0x14);
    f32 zOff = *(f32*)(col + 0x18);
    f32 s = 1.0f - FUN_0044a0e0(lean);
    *(s32*)((u8*)self + 0x3B0) = 1;
    dst->pos.x += s * zOff * self->m_matrix.at.x;
    dst->pos.y += s * zOff * self->m_matrix.at.y;
    dst->pos.z += s * zOff * self->m_matrix.at.z;
}

extern "C" s32 FUN_00345828(CBike* self, s32 door, CVectorPad* offset) {
    u8* mi = (self->m_nModelIndex < D_004CD10C) ? (u8*)D_00486518[self->m_nModelIndex] : NULL;
    CVectorPad off = (*(s32*)(mi + 0x54) == 1 || *(s32*)(mi + 0x54) == 2) ? *(CVectorPad*)(mi + 0x60) : *(CVectorPad*)(mi + 0xA0);
    if (door == 11 || door == 9) {
        off = *(CVectorPad*)(mi + 0xB0);
    }
    if ((u32)(door - 10) < 2) {
        off.x = -off.x;
    }
    CMatrix* m = (CMatrix*)self;
    CVectorPad start;
    start.x = m->right.x * off.x + m->up.x * off.y + m->at.x * off.z + m->pos.x;
    start.y = m->right.y * off.x + m->up.y * off.y + m->at.y * off.z + m->pos.y;
    start.z = m->right.z * off.x + m->up.z * off.y + m->at.z * off.z + m->pos.z;
    CVectorPad end = start;
    FUN_00303800(&end, self, door, 0);
    CVectorPad target = end;
    if (offset != NULL) {
        f32 dx = ((u32)(door - 8) < 2) ? -offset->x : offset->x;
        f32 dy = offset->y;
        f32 dz = offset->z;
        target.x = end.x + (m->right.x * dx + m->up.x * dy + m->at.x * dz);
        target.y = end.y + (m->right.y * dx + m->up.y * dy + m->at.y * dz);
        target.z = end.z + (m->right.z * dx + m->up.z * dy + m->at.z * dz);
    }
    if (m->at.z < 0.0f) {
        start.z += 0.5f;
        target.z += 0.5f;
    }
    CVectorPad diff;
    diff.x = target.x - start.x;
    diff.y = target.y - start.y;
    diff.z = target.z - start.z;
    target.z += 0.5f;
    f32 len = __builtin_sqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    f32 scale = (len + 0.6f) / len;
    CVectorPad rayEnd;
    rayEnd.x = start.x + diff.x * scale;
    rayEnd.y = start.y + diff.y * scale;
    rayEnd.z = start.z + diff.z * scale;
    if (FUN_0018fc88(&start, &rayEnd, 1, 0, 0, 1, 0, 0) == 0) {
        return 0;
    }
    if (FUN_00197908(0.6f, &target, self, 1, 1, 0, 1, 0, 0) != 0) {
        return 0;
    }
    u8 colPt[0x40];
    void* hitEnt = NULL;
    f32 roofZ = 0.0f;
    if (FUN_001921a0(1000.0f, &target, colPt, &hitEnt, 1, 0, 0, 1, 0) != 0) {
        roofZ = *(f32*)(colPt + 8);
        if (target.z < roofZ && roofZ < target.z + 0.6f) {
            return 0;
        }
    }
    f32 groundZ;
    if ((*(u64*)((u8*)self + 0xE8) & 0x10000000000ULL) == 0) {
        if (FUN_001921a0(-1000.0f, &target, colPt, &hitEnt, 1, 0, 0, 1, 0) == 0) {
            return 0;
        }
        groundZ = *(f32*)(colPt + 8);
    } else {
        FUN_0026ee50(target.x, target.y, target.z, &groundZ, 0, &hitEnt);
    }
    if (roofZ != 0.0f && groundZ > roofZ) {
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00345200);
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00345828);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00345e08(CBike* self, void* ped, s32 door) {
    void* target = NULL;
    u16 state = *(u16*)((u8*)ped + 0x8F2);
    if (((*(u64*)((u8*)self + 0x48) >> 4) & 0x1F) == 4) {
        if (state == 0x14) {
            if (D_0048F048 == NULL) FUN_0046fe00();
            s32 assoc = FUN_00225148(6.0f, D_0048F048, *(void**)((u8*)ped + 0x50), self->m_nBikeAnimType, 0xC4);
            FUN_00219418(ped, assoc);
        } else {
            f32 rx = self->m_matrix.right.z;
            if (rx < 0.5f && rx > -0.5f && self->m_matrix.at.z > 0.0f) {
                s32 isRear = (door == 2 || door == 4) ? 1 : 0;
                if (D_0048F048 == NULL) FUN_0046fe00();
                s32 anim = FUN_00346898(self, isRear);
                s32 assoc = FUN_00224fd0(D_0048F048, *(void**)((u8*)ped + 0x50), self->m_nBikeAnimType, anim);
                FUN_00219418(ped, assoc);
            } else {
                s32 anim;
                if (door == 2 || door == 4) {
                    anim = (rx > 0.0f) ? 0x72 : 0x74;
                } else {
                    anim = (rx < 0.0f) ? 0x73 : 0x75;
                }
                if (D_0048F048 == NULL) FUN_0046fe00();
                s32 assoc = FUN_00224fd0(D_0048F048, *(void**)((u8*)ped + 0x50), 0, anim);
                FUN_00219418(ped, assoc);
                FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd098, ped);
                return;
            }
        }
        FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd838, ped);
        *(u64*)((u8*)self + 0x588) |= 0x100000000ULL;
        return;
    }

    if (state == 0x14) {
        void* drv = *(void**)((u8*)self + 0x384);
        if (drv == NULL) {
            if (D_0048F048 == NULL) FUN_0046fe00();
            s32 assoc = FUN_00225148(6.0f, D_0048F048, *(void**)((u8*)ped + 0x50), self->m_nBikeAnimType, 0xC4);
            FUN_00219418(ped, assoc);
            FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd838, ped);
            *(u64*)((u8*)self + 0x588) |= 0x100000000ULL;
            return;
        }
        if (*(s32*)((u8*)drv + 0x8C4) != 0x37 || (*(u64*)((u8*)drv + 0x1C8) & 0x0004000000000000ULL)) {
            FUN_003021c0(ped);
            *(u64*)((u8*)self + 0x588) |= 0x100000000ULL;
            return;
        }
        if (D_0048F048 == NULL) FUN_0046fe00();
        s32 assoc = FUN_00225148(6.0f, D_0048F048, *(void**)((u8*)ped + 0x50), self->m_nBikeAnimType, 0xC4);
        FUN_00219418(ped, assoc);
        FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd838, ped);
        target = drv;
    } else if ((u32)(door - 2) < 2) {
        void* drv = *(void**)((u8*)self + 0x384);
        if (drv == NULL) {
            if (D_0048F048 == NULL) FUN_0046fe00();
            s32 anim = FUN_00346898(self, door == 2 ? 1 : 0);
            s32 assoc = FUN_00224fd0(D_0048F048, *(void**)((u8*)ped + 0x50), self->m_nBikeAnimType, anim);
            FUN_00219418(ped, assoc);
            FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd838, ped);
            *(u64*)((u8*)self + 0x588) |= 0x100000000ULL;
            return;
        }
        f32 spd = __builtin_sqrtf(self->m_vecFrictionMoveSpeed.x * self->m_vecFrictionMoveSpeed.x
                                + self->m_vecFrictionMoveSpeed.y * self->m_vecFrictionMoveSpeed.y
                                + self->m_vecFrictionMoveSpeed.z * self->m_vecFrictionMoveSpeed.z);
        if (spd > 0.2f) {
            FUN_003021c0(ped);
            FUN_002022f0(ped, 1000, (state == 10 || state == 11) ? 0x1F : 0x1D, 0);
            return;
        }
        if (*(s32*)((u8*)drv + 0x8C4) != 0x37 || (*(u64*)((u8*)drv + 0x1C8) & 0x0004000000000000ULL)) {
            FUN_003021c0(ped);
            *(u64*)((u8*)self + 0x588) |= 0x100000000ULL;
            return;
        }
        if (D_0048F048 == NULL) FUN_0046fe00();
        s32 assoc = FUN_00224fd0(D_0048F048, *(void**)((u8*)ped + 0x50), 0, (door == 2) ? 0x76 : 0x77);
        FUN_00219418(ped, assoc);
        FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd668, ped);
        target = drv;
        *(u8*)((u8*)self + 0x26C) = 0xFF;
    } else {
        void* pass = FUN_003f3968(self, 0);
        if (pass == NULL) {
            if (D_0048F048 == NULL) FUN_0046fe00();
            s32 anim = FUN_00346898(self, (door == 4) ? 1 : 0);
            s32 assoc = FUN_00224fd0(D_0048F048, *(void**)((u8*)ped + 0x50), self->m_nBikeAnimType, anim);
            FUN_00219418(ped, assoc);
            FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd838, ped);
        } else {
            f32 spd = __builtin_sqrtf(self->m_vecFrictionMoveSpeed.x * self->m_vecFrictionMoveSpeed.x
                                    + self->m_vecFrictionMoveSpeed.y * self->m_vecFrictionMoveSpeed.y
                                    + self->m_vecFrictionMoveSpeed.z * self->m_vecFrictionMoveSpeed.z);
            if (spd > 0.2f) {
                FUN_003021c0(ped);
                FUN_002022f0(ped, 1000, (state == 10 || state == 11) ? 0x1F : 0x1D, 0);
                return;
            }
            if (*(s32*)((u8*)pass + 0x8C4) != 0x37 || (*(u64*)((u8*)pass + 0x1C8) & 0x0004000000000000ULL)) {
                FUN_003021c0(ped);
                *(u64*)((u8*)self + 0x588) |= 0x100000000ULL;
                return;
            }
            if (D_0048F048 == NULL) FUN_0046fe00();
            s32 assoc = FUN_00224fd0(D_0048F048, *(void**)((u8*)ped + 0x50), 0, (door == 4) ? 0x76 : 0x77);
            FUN_00219418(ped, assoc);
            FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd668, ped);
            target = pass;
            *(s8*)((u8*)self + 0x26C) = -1;
        }
    }
    *(u64*)((u8*)self + 0x588) |= 0x100000000ULL;
    if (target != NULL) {
        FUN_00300818(target, self, state, 0);
        if (FUN_0020c320(target) != 0) {
            FUN_00307550(target, ped);
        }
        if (*(s32*)((u8*)ped + 0x550) == 6 && target == FUN_0024a430() && self->m_nUnk354 == 6) {
            *(s32*)((u8*)ped + 0x91C) = 1;
        }
        if (target == *(void**)((u8*)self + 0x384) && FUN_003f3968(self, 0) != NULL) {
            FUN_00300818(FUN_003f3968(self, 0), self, 0xB, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00345e08);
#endif

extern "C" s32 FUN_00346898(CBike* self, s32 bRear);

#ifdef NON_MATCHING
extern "C" void FUN_00346680(CBike* self, void* ped) {
    u16 state = *(u16*)((u8*)ped + 0x8F2);
    if (state == 10 || state == 11) {
        void* animGroup = D_0048F048;
        if (animGroup == NULL) {
            FUN_0046fe00();
            animGroup = D_0048F048;
        }
        s32 anim = FUN_00346898(self, 1);
        s32 assoc = FUN_00224fd0(animGroup, *(void**)((u8*)ped + 0x50), self->m_nBikeAnimType, anim);
        FUN_00219418(ped, assoc);
    } else {
        void* animGroup = D_0048F048;
        if (animGroup == NULL) {
            FUN_0046fe00();
            animGroup = D_0048F048;
        }
        s32 anim = FUN_00346898(self, 0);
        s32 assoc = FUN_00224fd0(animGroup, *(void**)((u8*)ped + 0x50), self->m_nBikeAnimType, anim);
        FUN_00219418(ped, assoc);
    }
    void* a = FUN_00219438(ped);
    FUN_0018ece8(a, (void*)FUN_002fd838, ped);
}

extern "C" void FUN_00346780(CBike* self, void* ped) {
    u16 state = *(u16*)((u8*)ped + 0x8F2);
    if (state == 10 || state == 11) {
        void* animGroup = D_0048F048;
        if (animGroup == NULL) {
            FUN_0046fe00();
            animGroup = D_0048F048;
        }
        s32 anim = FUN_00346898(self, 1);
        s32 assoc = FUN_00224fd0(animGroup, *(void**)((u8*)ped + 0x50), self->m_nBikeAnimType, anim);
        FUN_00219418(ped, assoc);
    } else {
        void* animGroup = D_0048F048;
        if (animGroup == NULL) {
            FUN_0046fe00();
            animGroup = D_0048F048;
        }
        s32 anim = FUN_00346898(self, 0);
        s32 assoc = FUN_00224fd0(animGroup, *(void**)((u8*)ped + 0x50), self->m_nBikeAnimType, anim);
        FUN_00219418(ped, assoc);
    }
    void* a = FUN_00219438(ped);
    FUN_0018ece8(a, (void*)FUN_002fd838, ped);
    *(s8*)((u8*)self + 0x26C) = -1;
    self->m_nFlags260 |= 0x1000000000000000ULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00346680);
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00346780);
#endif

extern "C" s32 FUN_00346898(CBike* self, s32 bRear) {
    if (self->m_nUnk354 == 2 && ((u32)(*(u64*)((u8*)self + 0xE8) >> 40) & 1)) {
        return (!bRear) ? 0xD1 : 0xD0;
    }
    return (!bRear) ? 0xC3 : 0xC2;
}

extern "C" s32 FUN_003468d8(CBike* self) {
    return (self->m_nUnk354 != 2) ? 0xC1 : 0xD2;
}

extern "C" s32 FUN_003468f0(CBike* self) {
    return (self->m_nUnk354 != 2) ? 0xBC : 0xD3;
}

extern "C" s32 FUN_00346908(CBike* self) {
    if (FUN_003f3968(self, 0) != NULL) {
        return 0;
    }
    CVectorPad* v = &self->m_vecFrictionMoveSpeed;
    f32 magSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (magSq < 0.07f) {
        return 0;
    }
    return 1;
}
