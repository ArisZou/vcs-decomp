#include "common.h"
#include "Fluff.h"
#include "CEntity.h"

extern "C" {
    extern u8 D_00487178[];
    extern u8 D_004873F0;
    extern s32 D_004873F0_s32;
    extern u8* D_0048A040;
    extern u8 D_004CD148;
    extern u8 D_004CD149;
    extern CScrollBar D_0050B550[];
    extern u8 D_0050B5D0[];
    extern u8 D_0050BD50[];
    extern u8 D_0072F7C0[];
    extern u32 D_004CD2E8;
    extern CEscalator* D_004CD2EC;
    extern u8 func_00470C20[];

    void FUN_0018fa50(void* ent, s32 flag);
    void FUN_002bd1d8(void* ptr);
    void FUN_0025f260(void);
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
}

extern "C" {

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00243350);

void FUN_00243530(CEntity* pEnt) {
    if (pEnt->m_nModelIndex == *(u16*)(D_0048A040 + 0x24)) {
        FUN_00243600(pEnt, 5);
    } else if (pEnt->m_nModelIndex == *(u16*)(D_0048A040 + 0xF0)) {
        FUN_00243600(pEnt, 2);
    } else if (pEnt->m_nModelIndex == *(u16*)(D_0048A040 + 0x2E) || pEnt->m_nModelIndex == *(u16*)(D_0048A040 + 0x30) ||
               pEnt->m_nModelIndex == *(u16*)(D_0048A040 + 0x32) || pEnt->m_nModelIndex == *(u16*)(D_0048A040 + 0x34)) {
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
    FUN_0025f260();
}

__asm__(".balign 8\n");INCLUDE_ASM("asm/nonmatchings/misc_00243350", FUN_00243910);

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
    u32 a = D_004CD148;
    D_00487178[12] = '0' + a / 10;
    D_00487178[13] = '0' + a % 10;
    u32 b = D_004CD149;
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
        FUN_002bd1d8(self->m_pNode);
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
                FUN_0018fa50(self->m_pSteps[i], 1);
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
