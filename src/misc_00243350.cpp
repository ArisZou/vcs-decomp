#include "common.h"
#include "Fluff.h"
#include "CEntity.h"

extern "C" {
    extern u8 D_00487178[];
    extern u8 D_004873F0;
    extern s32 D_004873F0_s32;
    extern u8* gpModelIndices __asm__("D_0048A040");
    extern u8 ms_nGameClockHours __asm__("D_004CD148");
    extern u8 ms_nGameClockMinutes __asm__("D_004CD149");
    extern CScrollBar D_0050B550[];
    extern u8 D_0050B5D0[];
    extern u8 D_0050BD50[];
    extern u8 D_0072F7C0[];
    extern u32 D_004CD2E8;
    extern CEscalator* D_004CD2EC;
    extern u8 func_00470C20[];

    void CWorld_Remove(void* ent, s32 flag) __asm__("FUN_0018fa50");
    void OperatorDeleteArray(void* ptr) __asm__("FUN_002bd1d8");
    void CCranes_DrawHookLines(void) __asm__("FUN_0025f260");
    void FUN_00243600(void* ent, s16 type);
    void FUN_00244960(CScrollBar* self);
    void FUN_00245740(CPlaneTrail* self);
    void FUN_00245a28(void);
    void FUN_002460f8(CPlaneBanner* self);
    void FUN_00246150(CPlaneBanner* self);
    void FUN_00246618(CPlaneBanner* self);
    void FUN_002467a0(void);
    void FUN_00244d98(CScriptPath* self);
    void FUN_00244e08(CScriptPath* self);
    void FUN_00246928(void);
    void FUN_002469a0(CEscalator* self);
    void FUN_002470b0(CEscalator* self);
    void FUN_00247158(s32 a0, s32 a1);

    extern s32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern f32 TheCamera_m_matrix_pos_x __asm__("D_006F4500");
    extern f32 TheCamera_m_matrix_pos_y __asm__("D_006F4504");
    extern f32 TheCamera_m_matrix_pos_z __asm__("D_006F4508");
    extern u8* pWorldLevel __asm__("D_0048F4F8");
    extern f32 D_00487030[];
    extern CMovingThing D_0050B4F0;

    f32 GameCos(f32) __asm__("FUN_0044a0e0");
    f32 GameSin(f32) __asm__("FUN_0044a2d0");
    void CCoronas_RegisterCorona(f32, f32, s32, f32, s32, u8, u8, u8, u8, void*, s32, s32) __asm__("FUN_0027dd10");
    void CWorldLevel_Alloc(void) __asm__("FUN_00471458");
    void UpdateRwFrame(void*) __asm__("FUN_003c3208");
    void FUN_00244478(CMovingThing* self, CMovingThing* pThing);
    void FUN_00244498(CMovingThing* self);
}

extern "C" {

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00243350);

void FUN_00243530(CEntity* pEnt) {
    if (pEnt->m_nModelIndex == *(u16*)(gpModelIndices + 0x24)) {
        FUN_00243600(pEnt, 5);
    } else if (pEnt->m_nModelIndex == *(u16*)(gpModelIndices + 0xF0)) {
        FUN_00243600(pEnt, 2);
    } else if (pEnt->m_nModelIndex == *(u16*)(gpModelIndices + 0x2E) || pEnt->m_nModelIndex == *(u16*)(gpModelIndices + 0x30) ||
               pEnt->m_nModelIndex == *(u16*)(gpModelIndices + 0x32) || pEnt->m_nModelIndex == *(u16*)(gpModelIndices + 0x34)) {
        FUN_00243600(pEnt, 3);
    }
}

void FUN_002435b8(void) {
    FUN_00246928();
    for (s32 i = 0; i >= 0; i--) {
        D_0050B550[i].m_bVisible = 0;
    }
}

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00243600);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00243730);

void FUN_002438a0(void) {
    CScrollBar* p = D_0050B550;
    for (u32 i = 0; i < 1; i++) {
        if (p->m_bVisible) {
            FUN_00244960(p);
        }
        p++;
    }
    FUN_00245a28();
    FUN_002467a0();
    CCranes_DrawHookLines();
}

#ifdef NON_MATCHING
static inline f32 misc243350_fabsf(f32 x) {
    return x < 0.0f ? -x : x;
}
static inline f32 misc243350_sqrtf(f32 x) {
    f32 r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}
static void CopyCMatrixToRwMatrix(u32* mtx) {
    if (mtx[0x10] != 0) {
        u32* rw = (u32*)mtx[0x10];
        rw[0] = mtx[0]; rw[1] = mtx[1]; rw[2] = mtx[2];
        rw[4] = mtx[4]; rw[5] = mtx[5]; rw[6] = mtx[6];
        rw[8] = mtx[8]; rw[9] = mtx[9]; rw[10] = mtx[10];
        rw[12] = mtx[12]; rw[13] = mtx[13]; rw[14] = mtx[14];
    }
}
static void UpdateClockPart(u8* base, u32 flagOff, u32 activeOff, u32 mtxOff, const u32* src) {
    if (*(s32*)(base + flagOff) != 0) {
        *(s32*)(base + activeOff) = 1;
        u32* dst = (u32*)(base + mtxOff);
        for (s32 i = 0; i < 16; i++) {
            dst[i] = src[i];
        }
        CopyCMatrixToRwMatrix(dst);
    }
}

void FUN_00243910(CMovingThing* self) {
    u8* p = (u8*)self;
    u32* mtx = *(u32**)(p + 0x20);
    f32* fmtx = (f32*)mtx;

    switch (*(u16*)(p + 8)) {
    case 1: {
        f32 ang = (f32)(m_snTimeInMilliseconds & 0x3fff) * 0.0003834952f;
        f32 s = GameCos(ang);
        f32 c = GameSin(ang);
        fmtx[0] = -c;
        fmtx[1] = s;
        fmtx[2] = 0.0f;
        fmtx[4] = 0.0f;
        fmtx[5] = 0.0f;
        fmtx[6] = 1.0f;
        fmtx[8] = s;
        fmtx[9] = c;
        fmtx[10] = 0.0f;
        if (ms_nGameClockHours > 0x13 || ms_nGameClockHours < 5) {
            if (misc243350_fabsf(TheCamera_m_matrix_pos_x - fmtx[12]) < 600.0f &&
                misc243350_fabsf(TheCamera_m_matrix_pos_y - fmtx[13]) < 600.0f) {
                f32 dx = fmtx[12] - TheCamera_m_matrix_pos_x;
                f32 dy = fmtx[13] - TheCamera_m_matrix_pos_y;
                f32 dz = fmtx[14] - TheCamera_m_matrix_pos_z;
                f32 invLen = 1.0f / misc243350_sqrtf(dx * dx + dy * dy + dz * dz);
                if (dx * invLen * (-c) + dy * invLen * s < -0.92f) {
                    f32 pos[3];
                    pos[0] = fmtx[12] - dx * invLen * 10.0f;
                    pos[1] = fmtx[13] - dy * invLen * 10.0f;
                    pos[2] = fmtx[14] - dz * invLen * 10.0f;
                    CCoronas_RegisterCorona(70.0f, 600.0f, 0, 1.5f, 0x2b, 0x80, 0x80, 100, 0xff, pos, 0, 0);
                }
            }
        }
        break;
    }
    case 2: {
        f32 ang = (f32)(m_snTimeInMilliseconds & 0x7ff) * 0.0030679617f;
        f32 s = GameCos(ang);
        f32 c = GameSin(ang);
        fmtx[0] = s;
        fmtx[1] = c;
        fmtx[2] = 0.0f;
        fmtx[4] = -c;
        fmtx[5] = s;
        fmtx[6] = 0.0f;
        fmtx[8] = 0.0f;
        fmtx[9] = 0.0f;
        fmtx[10] = 1.0f;
        if (pWorldLevel == NULL) {
            CWorldLevel_Alloc();
        }
        u8 subType = p[0xb];
        if (subType == 1) {
            UpdateClockPart(pWorldLevel, 0xab0, 0xab4, 0xa60, mtx);
        } else if (subType == 0) {
            UpdateClockPart(pWorldLevel, 0x9e0, 0x9e4, 0x990, mtx);
        } else if (subType == 2) {
            UpdateClockPart(pWorldLevel, 0xb80, 0xb84, 0xb30, mtx);
        }
        break;
    }
    case 3: {
        f32 ang = (f32)(m_snTimeInMilliseconds & 0x3ff) * 0.0061359233f;
        f32 s = GameCos(ang);
        f32 c = GameSin(ang);
        fmtx[0] = s;
        fmtx[1] = c;
        fmtx[2] = 0.0f;
        fmtx[4] = -c;
        fmtx[5] = s;
        fmtx[6] = 0.0f;
        fmtx[8] = 0.0f;
        fmtx[9] = 0.0f;
        fmtx[10] = 1.0f;
        break;
    }
    case 4: {
        f32 ang = (f32)(m_snTimeInMilliseconds & 0x3ffff) * 2.396845e-05f;
        f32 s = GameCos(ang);
        f32 c = GameSin(ang);
        fmtx[0] = -s;
        fmtx[1] = -c;
        fmtx[2] = 0.0f;
        fmtx[4] = c;
        fmtx[5] = -s;
        fmtx[6] = 0.0f;
        fmtx[8] = 0.0f;
        fmtx[9] = 0.0f;
        fmtx[10] = 1.0f;
        fmtx[12] = s * 350.0f - 465.0f;
        fmtx[13] = c * 350.0f + 1163.0f;
        fmtx[14] = 260.0f;
        break;
    }
    case 5: {
        f32 ang = (f32)(m_snTimeInMilliseconds & 0x7ffff) * 1.1984248e-05f;
        f32 s = GameCos(ang);
        f32 c = GameSin(ang);
        fmtx[0] = s;
        fmtx[1] = c;
        fmtx[2] = 0.0f;
        fmtx[4] = -c;
        fmtx[5] = s;
        fmtx[6] = 0.0f;
        fmtx[8] = 0.0f;
        fmtx[9] = 0.0f;
        fmtx[10] = 1.0f;
        if (pWorldLevel == NULL) {
            CWorldLevel_Alloc();
        }
        UpdateClockPart(pWorldLevel, 0x840, 0x844, 0x7f0, mtx);
        UpdateClockPart(pWorldLevel, 0x910, 0x914, 0x8c0, mtx);
        break;
    }
    default:
        break;
    }

    CopyCMatrixToRwMatrix(mtx);
    UpdateRwFrame(mtx);

    f32 dx = fmtx[12] - TheCamera_m_matrix_pos_x;
    f32 dy = fmtx[13] - TheCamera_m_matrix_pos_y;
    f32 dist = D_00487030[*(u16*)(p + 8)];
    if (dx * dx + dy * dy < dist * dist) {
        if (p[10] == 1) {
            FUN_00244478(self, &D_0050B4F0);
            p[10] = 0;
        }
    } else if (p[10] == 0) {
        FUN_00244498(self);
        p[10] = 1;
    }
}
#else
__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00243910);
#endif

void FUN_00244478(CMovingThing* self, CMovingThing* pThing) {
    self->m_pNext = pThing->m_pNext;
    self->m_pPrev = pThing;
    pThing->m_pNext = self;
    self->m_pNext->m_pPrev = self;
}

void FUN_00244498(CMovingThing* self) {
    self->m_pNext->m_pPrev = self->m_pPrev;
    self->m_pPrev->m_pNext = self->m_pNext;
}

char* FUN_002444b8(void) {
    u32 a = ms_nGameClockHours;
    D_00487178[12] = '0' + a / 10;
    D_00487178[13] = '0' + a % 10;
    u32 b = ms_nGameClockMinutes;
    D_00487178[15] = '0' + b / 10;
    D_00487178[16] = '0' + b % 10;
    return (char*)D_00487178;
}

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", func_00244528);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00244530);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00244678);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00244960);

void FUN_00244d00(void) {
    u8* p = D_0072F7C0;
    u8* end = p + 0x9C;
    do {
        FUN_00244d98((CScriptPath*)p);
        p += 0x34;
    } while ((int)p < (int)end);
}

void FUN_00244d48(void) {
    u8* p = D_0072F7C0;
    u8* end = p + 0x9C;
    do {
        FUN_00244e08((CScriptPath*)p);
        p += 0x34;
    } while ((int)p < (int)end);
}

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", func_00244D90);

void FUN_00244d98(CScriptPath* self) {
    if (self->m_pNode) {
        OperatorDeleteArray(self->m_pNode);
    }
    self->m_pNode = NULL;
    self->m_numNodes = 0;
    for (s32 i = 5; i >= 0; i--) {
        self->m_pObjects[i] = NULL;
    }
    self->m_state = 0;
}

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", func_00244E00);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00244e08);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00245610);

void FUN_00245740(CPlaneTrail* self) {
    for (int i = 15; i >= 0; i--)
        self->m_time[i] = 0;
}

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00245768);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00245928);

void FUN_002459e0(void) {
    CPlaneTrail* p = (CPlaneTrail*)D_0050B5D0;
    CPlaneTrail* end = p + 6;
    do {
        FUN_00245740(p);
        p++;
    } while ((int)p < (int)end);
}

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00245a28);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00245b48);

void FUN_002460f8(CPlaneBanner* self) {
    for (int i = 0; i < 8; i++) {
        CVectorPad v((f32)i, 0.0f, -60.0f);
        self->m_pos[i].x = v.x;
        self->m_pos[i].y = v.y;
        self->m_pos[i].z = v.z;
        self->m_pos[i].pad = v.pad;
    }
}

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00246150);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00246618);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", func_00246748);

void FUN_00246750(void) {
    CPlaneBanner* p = (CPlaneBanner*)D_0050BD50;
    for (int i = 0; i < 5; i++) {
        FUN_002460f8(p);
        p++;
    }
}

void FUN_002467a0(void) {
    CPlaneBanner* p = (CPlaneBanner*)D_0050BD50;
    for (int i = 0; i < 5; i++) {
        FUN_00246150(p);
        p++;
    }
}

void FUN_002467f0(void) {
    CPlaneBanner* p = (CPlaneBanner*)D_0050BD50;
    for (int i = 0; i < 5; i++) {
        FUN_00246618(p);
        p++;
    }
}

#ifdef NON_MATCHING
void FUN_00246840(CEscalator* ptr, u32 num) {
    D_004CD2EC = ptr;
    D_004CD2E8 = num;
    for (u32 i = 0; i < D_004CD2E8; i++) {
        for (int j = 0; j < 0x20; j++) {
            D_004CD2EC[i].m_pSteps[j] = NULL;
        }
    }
}
#else
__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00246840);
#endif

void FUN_002468b0(void) {
    for (u32 i = 0; i < D_004CD2E8; i++) {
        FUN_002469a0(&D_004CD2EC[i]);
    }
}

void FUN_00246928(void) {
    for (u32 i = 0; i < D_004CD2E8; i++) {
        FUN_002470b0(&D_004CD2EC[i]);
    }
}

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_002469a0);

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", func_002470A8);

void FUN_002470b0(CEscalator* self) {
    if (self->m_bIsActive) {
        for (s32 i = 0; i < 32; i++) {
            if (self->m_pSteps[i]) {
                CWorld_Remove(self->m_pSteps[i], 1);
                *(s32*)&D_004873F0 = 1;
                void* step = self->m_pSteps[i];
                if (step) {
                    void** vtable = *(void***)((u8*)step + 0x5C);
                    ((void (*)(void*, s32))vtable[4])(step, 3);
                }
                *(s32*)&D_004873F0 = 0;
                self->m_pSteps[i] = NULL;
            }
        }
        self->m_bIsActive = 0;
    }
}

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00247158);

void FUN_00247238(void) {
    FUN_00247158(1, 0xFFFF);
}

bool FUN_00247258(CEntity* pEnt) {
    bool ret = false;
    s32 ok = (pEnt->m_nFlags1_3 == 7);
    if (ok) {
        void* obj = *(void**)((u8*)pEnt + 0x160);
        void** vtable = *(void***)((u8*)obj + 0x84);
        ret = ((s32 (*)(void*, void*))vtable[3])(obj, func_00470C20) != 0;
    }
    return ret;
}

}
