#include "common.h"
#include "CPlane.h"
#include "CModelInfo.h"
#include "CTimer.h"
#include "CPool.h"
#include "CCamera.h"

extern f32 D_004CD110;
extern s32 D_004CD10C;
extern f32 D_0048A208[];
extern s16 D_0048A23A;
extern f32 D_0048A23C;
extern f32 D_0048A240;
extern f32 D_0048A244;
extern f32 D_0048A248;
extern f32 D_0048A254;
extern f32 D_0048A258;
extern f32 D_0048A25C;
extern u32 D_0048A260;
extern f32 D_0048A264;
extern f32 D_0048A268;
extern f32 D_0048A26C;
extern f32 D_0048A270;
extern CVector D_00711F60;
extern void* D_00491848[];


struct CPlaneFrame {
    u8 m_pad00[0x40]; // RwFrame header + modelling matrix
    f32 x;            // 0x40
    f32 y;            // 0x44
    f32 z;            // 0x48
};

extern u32 D_004CD104;
extern u8 D_004CD128;
extern u32 D_004CD150;
extern s32 D_0048A980;
extern s32 D_0048A984;
extern s16 D_0048A238;
extern f32 D_0048A28C;
extern f32 D_0048A290;
extern f32 D_0048A294;
extern s32 D_004E4910[];
extern u8 D_0051D7D0[];

extern "C" {
    void func_001337C8(void);
    CPlane* FUN_001337f0(CPlane* self, s32 id, u8 createdBy, s32 a);
    RwObject* FUN_0019b298(void* node);
    void FUN_00394ba0(void* mi, s32 wheel, void* out, s32 flag);
    void FUN_003f3718(void* veh, s32 on);
    void* FUN_0024a430(void);
    void* FUN_0024a2d0(void);
    s32 FUN_00136c10(f32, void*, u16, void*, void*, void*, s32);
    s32 FUN_003e7fc0(void* self, void* damager, s32 weapon, void* buf);
    void FUN_00136868(f32, void*, void*);
    void FUN_003f2340(void* veh, void* node, s32 a);
    void FUN_003f4af8(void* dm);
    void FUN_00137e28(CAutomobile* self, s32 nodeId, s32 panel, s32 a);
    void FUN_00137ff8(CAutomobile* self, s32 nodeId, s32 door, s32 a);
    s32 FUN_00138280(void* self, s32 nodeId, s32 unk);
    void FUN_001b47a0(void* frame, void* cb, void* data);
    void FUN_00376a28(void* cam, f32 r, f32 x, f32 y, f32 z);
    void FUN_003e9568(void* self, void* culprit, CVectorPad pos);
    void FUN_0014e228(void* self, u64 val);
    void FUN_003ea0e0(void* self, s32 a);
    void FUN_002bd7c8(f32 r, void* data, void* a, void* b, s32 c, s32 d);
    void FUN_002aa058(void* self);
    void FUN_002e1140(void* creator, void* target, s32 type, void* pos, s32 radius, s32 a, s32 b, s32 c);
}

struct CPlaneLinkNode {
    u32 m_pad00;             // 0x00
    CPlaneLinkNode* m_pNext; // 0x04
};

struct CPlaneLinkList {
    u32 m_pad00;             // 0x00
    CPlaneLinkNode* m_pHead; // 0x04
    CPlaneLinkNode* m_pTail; // 0x08

    void PushFront(CPlaneLinkNode* node) {
        node->m_pNext = m_pHead;
        if (m_pHead == NULL) {
            m_pTail = node;
        }
        m_pHead = node;
    }
};

struct CPlaneLinkListOwner {
    u32 m_pad00;             // 0x00
    CPlaneLinkList m_list;   // 0x04
};

extern CPlaneLinkListOwner* D_0048A298;

extern u16 D_00486468;

extern "C" {
    u32 FUN_00408058(void);
    f32 FUN_0044a0e0(f32);
    void FUN_0024a150(CVectorPad* out);
    void FUN_001943b8(void);
    void FUN_0031a1e0(f32 r, void* out, void* pos, s32 a, s32 b);
    s32 FUN_0018fc88(CVectorPad* p1, CVectorPad* p2, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
    void FUN_0013a0a0(void* self);
    u8* FUN_002852a8(s32 pad);
    void FUN_0035aeb8(u16* p, void* veh);
    void FUN_001344d0(void* self, s32 inChrg);
    void* FUN_002bd148(s32 size);
    s32 FUN_0030c984(f32);
    void FUN_003e6910(void* self);
    f32 FUN_004080b8(void);
    f32 FUN_0044a2d0(f32);
    f32 FUN_0044a648(f32, f32);
    void FUN_003ea6c8(f32, f32, f32, f32, void*, s32);
    f32 FUN_003f3410(void* self);
    void FUN_003f9d50(s32, s32);
}

extern "C" {

s32 FUN_003f4600(void* self, s32 component, u32* group, u8* subComp);
void FUN_003f46a8(void* self);
void FUN_003f4700(void* self, u32 light, u32 status);
s32 FUN_003f4730(void* self, u32 light);
void FUN_003f4748(void* self, u32 panel, u32 status);
s32 FUN_003f4778(void* self, u32 panel);
void FUN_003f4790(void* self, s32 wheel, u8 status);
s32 FUN_003f47a0(void* self, s32 wheel);
void FUN_003f47b0(void* self, s32 door, u32 status);
s32 FUN_003f4818(void* self, s32 door);
void FUN_003f4828(void* self, u32 status);
u8 FUN_003f4848(void* self);
s32 FUN_003f4850(void* self, u8 door);
bool FUN_003f48b0(void* self, f32 unused);
s32 FUN_003f48c0(void* self, u8 panel);
s32 FUN_003f4920(void* self, u8 wheel);
void FUN_003f4bc0(void* self, s32 idx, u32 status);
s32 FUN_003f4bf0(void* self, s32 idx);
s32 FUN_003f4c08(void* self, u8 idx);

s32 FUN_003f4600(void* self, s32 component, u32* group, u8* subComp) {
    *subComp = 0xFE;
    if (component >= 0xB) {
        if (component >= 0x10)
            *group = 0;
        else
            *group = 5;
        *subComp = component - 0xB;
        return 1;
    } else if (component >= 5) {
        if (component == 5)
            *group = 3;
        else if (component == 6)
            *group = 4;
        else
            *group = 2;
        *subComp = component - 5;
        return 1;
    } else if (component > 0) {
        *group = 1;
        *subComp = component - 1;
        return 1;
    } else if (component >= 0) {
        *group = 6;
        *subComp = 0;
        return 1;
    }
    return 0;
}

void FUN_003f46a8(void* self) {
    u8* p = (u8*)self;
    p[5] = 0;
    {
        u8* q = p + 9;
        for (s32 i = 3; i >= 0; i--) {
            *q = 0;
            q--;
        }
    }
    {
        s32 i = 5;
        u8* q = p + 0xF;
        for (; i >= 0; i--) {
            *q = 0;
            q--;
        }
    }
    *(u32*)(p + 0x10) = 0;
    *(u32*)(p + 0x14) = 0;
}

void FUN_003f4700(void* self, u32 light, u32 status) {
    u8* p = (u8*)self;
    u32 shift = (light << 1) & 0xFF;
    *(u32*)(p + 0x10) = (*(u32*)(p + 0x10) & ~(3u << shift)) | (status << shift);
}

s32 FUN_003f4730(void* self, u32 light) {
    return (*(u32*)((u8*)self + 0x10) >> (light << 1)) & 3;
}

void FUN_003f4748(void* self, u32 panel, u32 status) {
    u8* p = (u8*)self;
    u32 shift = (panel << 2) & 0xFF;
    *(u32*)(p + 0x14) = (*(u32*)(p + 0x14) & ~(0xFu << shift)) | (status << shift);
}

s32 FUN_003f4778(void* self, u32 panel) {
    return (*(u32*)((u8*)self + 0x14) >> (panel << 2)) & 0xF;
}

void FUN_003f4790(void* self, s32 wheel, u8 status) {
    *(u8*)((u8*)self + wheel + 6) = status;
}

s32 FUN_003f47a0(void* self, s32 wheel) {
    return *(u8*)((u8*)self + wheel + 6);
}

void FUN_003f47b0(void* self, s32 door, u32 status) {
    u8* p = (u8*)self;
    *(u8*)((u8*)self + door + 10) = status;
    if (p[4] == 0)
        return;
    if ((p[4] & 1) == 0) {
    } else if (door == 0) {
        if (status == 1)
            goto inc;
    }
    if ((p[4] & 2) == 0)
        return;
    if (door != 1)
        return;
    if (status != 2)
        return;
inc:
    u8* q = p + 10;
    q[door] = q[door] + 1;
}

s32 FUN_003f4818(void* self, s32 door) {
    return *(u8*)((u8*)self + door + 10);
}

void FUN_003f4828(void* self, u32 status) {
    u8* p = (u8*)self;
    if (status > 0xFA)
        p[5] = 0xFA;
    else
        p[5] = status;
}

u8 FUN_003f4848(void* self) {
    return ((u8*)self)[5];
}

s32 FUN_003f4850(void* self, u8 door) {
    s32 status = FUN_003f4818(self, door);
    if (status == 3)
        return 0;
    FUN_003f47b0(self, door, status + 1);
    return 1;
}

}

#ifdef NON_MATCHING
extern "C" bool FUN_003f48b0(void* self, f32 unused) {
    return false;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f48b0);
#endif

extern "C" {

s32 FUN_003f48c0(void* self, u8 panel) {
    u8 status = (u8)FUN_003f4778(self, panel);
    if (status == 3)
        return 0;
    FUN_003f4748(self, panel, (u8)(status + 1));
    return 1;
}

s32 FUN_003f4920(void* self, u8 wheel) {
    u8 status = FUN_003f47a0(self, wheel);
    if (status == 2)
        return 0;
    FUN_003f4790(self, wheel, (u8)(status + 1));
    return 1;
}

}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
bool CDamageManager::ApplyDamage(s32 component, f32 damage, f32 unused) {
    u32 group;
    u8 subComp;

    FUN_003f4600(this, component, &group, &subComp);
    damage *= D_0048A208[group];
    if (component == 0xF) {
        damage *= 0.6f;
    }
    if (damage > 150.0f) {
        switch (group) {
        case 1:
            FUN_003f4920(this, subComp);
            return true;
        case 3:
            if (damage > 220.0f) {
                FUN_003f48b0(this, unused);
            }
        case 2:
        case 4:
            FUN_003f4850(this, subComp);
            return true;
        case 5:
            FUN_003f4700(this, subComp, 1);
        case 0:
            if (damage > 220.0f && ((u32)(component - 0xB) < 2 || component == 0xF)) {
                FUN_003f48b0(this, unused);
            }
            FUN_003f48c0(this, subComp);
        default:
            return true;
        }
    }
    return false;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f4980);
#endif

#ifdef NON_MATCHING
void CDamageManager::FuckCarCompletely(void) {
    for (s32 i = 3; i >= 0; i--) {
        m_anWheelStatus[i] = 2;
    }
    for (s32 i = 5; i >= 0; i--) {
        m_anDoorStatus[i] = 3;
    }
    for (s32 i = 0; i < 3; i++) {
        FUN_003f48c0(this, 0x10);
        FUN_003f48c0(this, 0x11);
    }
    m_nLightStatus = 0;
    m_nPanelStatus = 0;
    FUN_003f4828(this, 0xFA);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f4af8);
#endif

extern "C" {

void FUN_003f4bc0(void* self, s32 idx, u32 status) {
    u8* p = (u8*)self;
    u32 shift = ((idx - 0xC) << 1) & 0xFE;
    *(u32*)(p + 0x14) = (*(u32*)(p + 0x14) & ~(3u << shift)) | (status << shift);
}

s32 FUN_003f4bf0(void* self, s32 idx) {
    return (*(u32*)((u8*)self + 0x14) >> ((idx - 0xC) << 1)) & 3;
}

s32 FUN_003f4c08(void* self, u8 idx) {
    u8 status = (u8)FUN_003f4bf0(self, idx);
    if (status == 2)
        return 0;
    FUN_003f4bc0(self, idx, (u8)(status + 1));
    return 1;
}

}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// CPlane::CPlane(s32 id, u8 createdBy)
CPlane* FUN_003f4c68(CPlane* self, s32 id, u8 createdBy) {
    FUN_001337f0(self, id, createdBy, 1);
    self->m_vtable = D_00491848;
    void* mi = (id < D_004CD10C) ? CModelInfo::ms_modelInfoPtrs[id] : NULL;
    self->m_vehType = 5;
    self->m_fUnk830 = 1.0f;
    self->m_fUnk840 = 15.0f;
    self->m_fUnk844 = 25.0f;
    self->m_fUnk848 = 20.0f;
    self->m_fUnk8A0 = -1.0f;
    self->m_vecPropDamage.x = 0.0f;
    self->m_vecPropDamage.y = 0.0f;
    self->m_vecPropDamage.z = 0.0f;
    self->m_fPropSpeed = 0.0f;
    self->m_fRotorSpeed = 0.0f;
    self->m_nUnk860 = 0;
    self->m_fLandingGearStatus = 0.0f;
    self->m_nUnk838 = 0;
    self->m_nUnk83C = 0;
    self->m_nUnk84C = 0;
    self->m_nUnk850 = 0;
    self->m_nUnk854 = 0;
    self->m_nUnk858 = 0;
    self->m_nUnk834 = 0;

    void* mi2 = (self->m_nModelIndex < D_004CD10C) ? CModelInfo::ms_modelInfoPtrs[self->m_nModelIndex] : NULL;
    f32* wheelPos = self->m_aWheelPosition;
    if ((*(u32*)((u8*)mi2 + 0x27C) & 0x40) != 0) {
        u16* p = (u16*)FUN_002bd148(0x184);
        *p = 0;
        // (retail clears the remaining 31 entries with an empty loop)
        self->m_pUnk2CC = p;
    }
    void* mi3 = (self->m_nModelIndex < D_004CD10C) ? CModelInfo::ms_modelInfoPtrs[self->m_nModelIndex] : NULL;
    bool isHeli = (*(u32*)((u8*)mi3 + 0x27C) & 0x40) != 0;
    if (!isHeli) {
        self->m_nPhysicalFlags |= 0x80000000000000ULL;
    }
    self->m_nFlags260 |= 0x4000000000000ULL;

    CDoor* door = &self->m_aDoors[2];
    if (id == -0x3D7 || id == -0x3D4 || id == -0x3D5) {
        FUN_003f47b0(&self->m_damageManager, 2, 0);
        door->m_fClosedAngle = 0.0f;
        door->m_nAxis = 1;
        door->m_fOpenAngle = 1.8849558f;
        door->m_nDirn = 0;
    } else if (id == -0x3D3) {
        FUN_003f47b0(&self->m_damageManager, 2, 0);
        door->m_fClosedAngle = 0.0f;
        door->m_nAxis = 1;
        door->m_fOpenAngle = -2.3561945f;
        door->m_nDirn = 0;
        FUN_0019b298(self->m_aCarNodes[5])->flags = 0;
    } else if (id == -0x3D0) {
        FUN_003f47b0(&self->m_damageManager, 2, 0);
        door->m_fClosedAngle = 0.0f;
        door->m_nAxis = 2;
        door->m_fOpenAngle = -1.2566371f;
        door->m_nDirn = 0;
    } else if (!isHeli && id == -0x3D6) {
        FUN_003f47b0(&self->m_damageManager, 2, 0);
        door->m_fClosedAngle = 0.0f;
        door->m_nAxis = 1;
        door->m_fOpenAngle = 1.8849558f;
        door->m_nDirn = 0;
        FUN_0019b298(self->m_aCarNodes[7])->flags = 0;
        FUN_0019b298(self->m_aCarNodes[4])->flags = 0;
    }

    for (s32 i = 0; i < 4; i++) {
        CVectorPad a, b;
        FUN_00394ba0(mi, i, &a, 0);
        FUN_00394ba0(mi, i, &b, 1);
        wheelPos[i] = (wheelPos[i] - a.z) + b.z;
    }

    self->m_nUnk86C = 0x10;
    self->m_nPropSoundCounter = 0;
    self->m_nUnk870 = 0;
    self->m_nUnk874 = 0;
    if (self->m_nModelIndex == -0x3D7) {
        self->m_nHydraulicTimer = D_0048A238;
    }
    RwObject* o;
    if ((o = FUN_0019b298(self->m_aCarNodes[5])) != NULL) o->flags = 0;
    if ((o = FUN_0019b298(self->m_aCarNodes[2])) != NULL) o->flags = 0;
    if ((o = FUN_0019b298(self->m_aCarNodes[7])) != NULL) o->flags = 0;
    if ((o = FUN_0019b298(self->m_aCarNodes[4])) != NULL) o->flags = 0;
    FUN_003f3718(self, 1);
    return self;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f4c68);
#endif

#ifdef NON_MATCHING
void CPlane::Destroy(s32 inChrg) {
    m_vtable = D_00491848;
    FUN_001344d0(this, 0);
    if (inChrg & 1) {
        FUN_003e6910(this);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f5090);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPlane::ProcessControl(void) {
    if (m_nEntityStatus == 0) {
        if (m_nModelIndex == -0x3D5 || m_nModelIndex == -0x3D6) {
            bool b = false;
            if (m_pDriver != NULL) {
                b = *(s32*)((u8*)m_pDriver + 0x550) == 1;
            }
            u8* pad = FUN_002852a8(b);
            bool pressed = false;
            if (*(s16*)(pad + 0x30) != 0) {
                pressed = *(s16*)(pad + 0x60) == 0;
            }
            if (pressed) {
                m_bFlag880 = (m_bFlag880 == 0);
            }
        }
    }

    if (m_bFlag880 != 0) {
        if ((m_nFlags260 & 0x100000000000ULL) == 0) {
            m_bFlag880 = 0;
        } else if ((m_nFlags268 & 0x400) != 0) {
            m_bFlag880 = 0;
        } else if (m_pDriver == NULL) {
            m_bFlag880 = 0;
        }
    }

    if (m_nModelIndex == 0x116) {
        for (s32 i = 0; i < 4; i++) {
            FUN_003f4790(&m_damageManager, i, 2);
        }
    }

    FUN_0013a0a0(this);

    if (m_pUnk2CC != NULL && m_bIsInWater) {
        f32 spd = m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x
                + m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y;
        if (spd > 0.05f) {
            FUN_0035aeb8(m_pUnk2CC, this);
        }
    }

    if (m_nUnk838 != 0) {
        m_nUnk838 = 0;
    }

    void* mi = (m_nModelIndex < CModelInfo::ms_numModelInfos) ? CModelInfo::ms_modelInfoPtrs[m_nModelIndex] : NULL;
    if ((*(u32*)((u8*)mi + 0x27C) & 0x40) != 0) {
        for (s32 i = 3; i >= 0; i--) {
            m_aUnk804[i] = 0;
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f50e8);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f5300);

#ifdef NON_MATCHING
void CPlane::ProcessFlyingCarStuff(void) {
    if (D_004CD110 <= 0.0f)
        return;

    u32 nStep = (u32)FUN_0030c984(D_004CD110 * 20.0f);
    f32 minFactor = 1.0f - D_0048A254;
    f32 maxFactor = 1.0f + D_0048A254;
    f32 randFactor = minFactor + (maxFactor - minFactor) * FUN_004080b8();
    m_nPropSoundCounter += FUN_0030c984((f32)nStep * randFactor);

    f32 speedSq = m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x
                + m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y
                + m_vecFrictionMoveSpeed.z * m_vecFrictionMoveSpeed.z;
    f32 propX = m_vecPropDamage.x;
    f32 propY = m_vecPropDamage.y;
    f32 propZ = m_vecPropDamage.z;
    f32 dmgScale = 0.0f;

    if (m_fHealth < 250.0f) {
        dmgScale = speedSq * 3.0f;
        if (dmgScale > 1.0f)
            dmgScale = 1.0f;

        if (m_nEntityStatus == 0) {
            FUN_003f4bc0(&m_damageManager, 0xC, 2);
            FUN_003f4bc0(&m_damageManager, 0xD, 2);
            propX += 0.5f;
            f32 ang1 = (-m_matrix.right.z == 0.0f && m_matrix.at.z == 0.0f)
                ? 0.0f : FUN_0044a648(-m_matrix.right.z, m_matrix.at.z);
            if (ang1 < 0.0f)
                ang1 = -ang1;
            if (ang1 < 2.3561945f)
                propZ += 0.75f;

            f32 ang2 = (-m_matrix.right.z == 0.0f && m_matrix.at.z == 0.0f)
                ? 0.0f : FUN_0044a648(-m_matrix.right.z, m_matrix.at.z);
            if (ang2 < 0.0f)
                ang2 = -ang2;
            if (ang2 > 1.5707964f)
                propY += 0.5f;
        }
    }

    if (m_nModelIndex != -984) {
        for (s32 i = 0xC; i < 0x1B; i++) {
            s32 status = FUN_003f4bf0(&m_damageManager, i);
            if (m_aCarNodes[i] != NULL && status > 0) {
                switch (i - 0xC) {
                case 0:
                case 1:
                case 2:
                case 3:
                    if (m_fPropSpeed > 0.0f) {
                        f32 minF = 1.0f - D_0048A25C;
                        f32 maxF = 1.0f + D_0048A25C;
                        f32 rf = minF + (maxF - minF) * FUN_004080b8();
                        f32 s = FUN_0044a2d0((f32)m_nPropSoundCounter * 6.2831855f / (f32)D_0048A260);
                        m_fPropSpeed += D_0048A258 * (f32)status * (f32)status * D_004CD110 * rf * (s - 1.0f);
                    }
                    break;
                case 4: {
                    m_vecPropDamage.x *= (1.0f - (f32)status * 0.2f);
                    f32 amp = D_0048A264;
                    f32 rf = -amp + (amp - (-amp)) * FUN_004080b8();
                    m_vecPropDamage.x += (f32)(status * status) * dmgScale * rf * D_004CD110;
                    propX = m_vecPropDamage.x;
                    break;
                }
                case 5:
                case 6: {
                    m_vecPropDamage.y *= (1.0f - (f32)status * 0.2f);
                    f32 amp = D_0048A268;
                    f32 rf = -amp + (amp - (-amp)) * FUN_004080b8();
                    m_vecPropDamage.y += (f32)(status * status) * dmgScale * rf * D_004CD110;
                    propY = m_vecPropDamage.y;
                    break;
                }
                case 7:
                case 8: {
                    m_vecPropDamage.z *= (1.0f - (f32)status * 0.2f);
                    f32 amp = D_0048A26C;
                    f32 rf = -amp + (amp - (-amp)) * FUN_004080b8();
                    m_vecPropDamage.z += (f32)(status * status) * dmgScale * rf * D_004CD110;
                    propZ = m_vecPropDamage.z;
                    break;
                }
                default:
                    break;
                }
            }
        }
    }

    u8 entityStatus = m_nEntityStatus;
    if (entityStatus == 0 || entityStatus == 0xC || entityStatus == 3) {
        f32 baseSpeed = D_0048A240;
        f32 targetSpeed;
        if (m_fPropSpeed > 0.0f) {
            targetSpeed = baseSpeed + m_fPropSpeed * (D_0048A244 - baseSpeed);
        } else if (m_fPropSpeed < 0.0f) {
            targetSpeed = baseSpeed + m_fPropSpeed * (baseSpeed - D_0048A23C);
        } else {
            targetSpeed = baseSpeed;
        }
        m_fRotorSpeed += (targetSpeed - m_fRotorSpeed) * D_0048A248 * D_004CD110;

        if (m_nFlags268 & 0x400) {
            m_nFlags260 &= ~(1ULL << 44);
            m_fRotorSpeed = 0.0f;
            m_fPropSpeed = 0.0f;
        }

        if (m_nModelIndex == -984) {
            if ((m_nFlags268 & 0x400) == 0 && (m_nFlags260 & (1ULL << 44)) != 0) {
                FUN_003ea6c8(propX, propY, propZ, m_fPropSpeed, this, 1);
            }
            return;
        }

        if ((m_nFlags260 & (1ULL << 44)) == 0)
            return;

        if (m_fRotorSpeed > D_0048A23C || speedSq > 0.05f) {
            if (m_nModelIndex == -983 && m_nEntityStatus == 0 && (s32)m_nHydraulicTimer >= (s32)D_0048A23A) {
                void* oldHandling = m_pFlyingHandlingData;
                void* mi = (0x113 < D_004CD10C) ? CModelInfo::ms_modelInfoPtrs[0x113] : NULL;
                m_pFlyingHandlingData = *(void**)((u8*)mi + 0x40);
                if (m_fPropSpeed > 0.0f || (m_nUnk7FC < 4 && (m_nPhysicalFlags & (0x8000ULL << 43)) == 0)) {
                    FUN_003ea6c8(propX, propY, -propZ, D_0048A270 * m_fPropSpeed, this, 6);
                }
                m_pFlyingHandlingData = oldHandling;
            } else {
                FUN_003ea6c8(propX, propY, propZ, m_fPropSpeed, this, 3);
            }
        }
    } else {
        if (m_fRotorSpeed > D_004CD110 * 0.001f) {
            if (m_fRotorSpeed > D_0048A240) {
                m_fRotorSpeed -= D_004CD110 * 0.003f;
            } else {
                m_fRotorSpeed -= D_004CD110 * 0.001f;
            }
            m_nStaticFrames = 0;
        } else {
            m_fRotorSpeed = 0.0f;
            m_nFlags260 &= ~(1ULL << 44);
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F5B40);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f6418);

#ifdef NON_MATCHING
void CPlane::Render(void) {
    m_nSetPieceExtendedRangeTime = CTimer::GetTimeInMilliseconds() + 3000;
    CVehicleModelInfo* mi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    mi->SetVehicleColour(m_aColIndices1, m_aColIndices2);
    CEntity::Render();
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8058);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F80D0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F8188);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPlane::VehicleDamage(f32 impulse, u16 damagedPiece, CEntity* damager, CVector* coors, void* dir, s32 weapon) {
    f32 damageThreshold = D_0048A294;
    bool bWeaponDamage = false;
    f32 damageMultiplier = 0.333f;
    f32 minImpulse = D_0048A28C;

    void* mi = (m_nModelIndex < D_004CD10C) ? CModelInfo::ms_modelInfoPtrs[m_nModelIndex] : NULL;
    if ((*(u32*)((u8*)mi + 0x27C) & 0x40) != 0) {
        FUN_00136c10(impulse, this, damagedPiece, damager, coors, dir, weapon);
        return;
    }
    if ((m_nFlags260 & 0x4000000000000000ULL) == 0) {
        return;
    }
    if (m_nEntityStatus != 0 && (m_nPhysicalFlags & 0x20000000000000ULL) != 0 &&
        m_pDamageEntity != (CEntity*)FUN_0024a430() && m_pDamageEntity != (CEntity*)FUN_0024a2d0()) {
        return;
    }

    if (impulse == 0.0f) {
        coors = (CVector*)&m_vecDamagePos;
        impulse = m_fDamageImpulse;
        f32 massRatio = m_fMass / D_0048A290;
        damageMultiplier = 1.0f;
        damageThreshold = damageThreshold * massRatio;
        minImpulse = minImpulse * (massRatio > 1.0f ? massRatio : 1.0f);
        if (impulse <= 0.0f) {
            return;
        }
        if ((m_nPhysicalFlags & 0x8000000000000ULL) != 0) {
            return;
        }
        if (m_pDamageEntity != NULL && m_pDamageEntity->IsPed()) {
            return;
        }
    } else {
        u8 buf[16];
        buf[0] = 0;
        if (FUN_003e7fc0(this, damager, weapon, buf) == 0) {
            return;
        }
        if (weapon != 0x12 && weapon != 0x34 && weapon != 0x33 && weapon != 0x2C) {
            return;
        }
        impulse = 0.0f;
        bWeaponDamage = true;
    }

    f32 oldHealth = m_fHealth;
    f32 healthLoss = impulse * ((tHandlingData*)m_pHandlingData)->m_fCollisionDamageMultiplier;
    if (this == (CPlane*)FUN_0024a2d0()) {
        if ((m_nFlags260 & 0x100000000000000ULL) != 0) {
            healthLoss = healthLoss * 0.16666667f;
        } else {
            healthLoss = healthLoss * 0.5f;
        }
    } else if ((m_nFlags260 & 0x100000000000000ULL) != 0) {
        healthLoss = healthLoss * 0.083333336f;
    } else {
        f32 mult = 0.25f;
        if (m_pDamageEntity != NULL && m_pDamageEntity == (CEntity*)FUN_0024a2d0()) {
            mult = 0.6666667f;
        }
        healthLoss = healthLoss * mult;
    }
    m_fHealth = m_fHealth - healthLoss;
    if (m_fHealth <= 0.0f && oldHealth > 0.0f) {
        m_fHealth = 1.0f;
    }

    typedef void (*RemoveDriverFn)(CPlane*, void*, s32);
    if (damageThreshold < impulse) {
        ((RemoveDriverFn)((void**)m_vtable)[0xA8 / 4])(this, m_pDriver, 0);
        return;
    }
    if (m_fHealth <= 1.0f && oldHealth > 0.0f) {
        ((RemoveDriverFn)((void**)m_vtable)[0xA8 / 4])(this, m_pDriver, 0);
        return;
    }
    if (impulse <= minImpulse) {
        if (!bWeaponDamage) {
            return;
        }
    }
    if (m_nEntityStatus == 5) {
        return;
    }
    if (m_fMass <= 1000.0f) {
        return;
    }

    f32 bestDist = 1000.0f;
    s32 bestNode = -1;
    f32 rx = coors->x - m_matrix.pos.x;
    f32 ry = coors->y - m_matrix.pos.y;
    f32 rz = coors->z - m_matrix.pos.z;
    f32 lx = m_matrix.right.x * rx + m_matrix.right.y * ry + m_matrix.right.z * rz;
    f32 ly = m_matrix.up.x * rx + m_matrix.up.y * ry + m_matrix.up.z * rz;
    f32 lz = m_matrix.at.x * rx + m_matrix.at.y * ry + m_matrix.at.z * rz;
    for (s32 i = 12; i < 27; i++) {
        CPlaneFrame* frame = (CPlaneFrame*)m_aCarNodes[i];
        if (frame != NULL) {
            f32 dx = frame->x - lx;
            f32 dy = frame->y - ly;
            f32 dz = frame->z - lz;
            f32 distSq = dx * dx + dy * dy + dz * dz;
            if (distSq < bestDist * bestDist) {
                f32 root;
                __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(root) : "f"(distSq));
                bestDist = root;
                bestNode = i;
            }
        }
    }
    if (bestNode < 0) {
        return;
    }
    if (bestNode == 0x10 && (FUN_00408058() & 1) != 0) {
        if (m_aCarNodes[17] == NULL) {
            if (m_aCarNodes[18] != NULL) {
                bestNode = 0x12;
            }
        } else if ((FUN_00408058() & 1) != 0) {
            bestNode = 0x11;
        } else if (m_aCarNodes[18] != NULL) {
            bestNode = 0x12;
        }
    }

    void* dm = &m_damageManager;
    if (FUN_003f4c08(dm, (u8)bestNode) != 0) {
        if (FUN_003f4bf0(dm, bestNode) == 1 && bestNode > 15 && bestNode < 23) {
            // fall through to the common bumper-damage call
        } else if (FUN_003f4bf0(dm, bestNode) == 2) {
            FUN_003f2340(this, m_aCarNodes[bestNode], 2);
        }
    }
    FUN_00136868(impulse * damageMultiplier, this, coors);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f81b8);
#endif

#ifdef NON_MATCHING
void CPlane::SetGearUp(void) {
    m_fLandingGearStatus = 1.0f;
    tFlyingHandlingData* flyingHandling = (tFlyingHandlingData*)m_pFlyingHandlingData;
    tHandlingData* handling = (tHandlingData*)m_pHandlingData;
    m_fAirResistance = flyingHandling->m_fGearUpR * 0.0005f * handling->m_fDragMult;
    m_damageManager.m_anWheelStatus[3] = 2;
    m_damageManager.m_anWheelStatus[0] = 2;
    m_damageManager.m_anWheelStatus[1] = 2;
    m_damageManager.m_anWheelStatus[2] = 2;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8830);
#endif

#ifdef NON_MATCHING
void CPlane::SetGearDown(void) {
    m_fLandingGearStatus = 0.0f;
    tHandlingData* handling = (tHandlingData*)m_pHandlingData;
    m_fAirResistance = handling->m_fDragMult * 0.0005f;
    m_damageManager.m_anWheelStatus[3] = 0;
    m_damageManager.m_anWheelStatus[0] = 0;
    m_damageManager.m_anWheelStatus[1] = 0;
    m_damageManager.m_anWheelStatus[2] = 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8880);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// Finds a spawn position (outPos) near the player and a target point (outTarget) ahead of the camera
// that has a clear line of sight; outHeading receives the heading from outPos to outTarget.
extern "C" void FUN_003f88b8(CVectorPad* outPos, CVectorPad* outTarget, f32* outHeading, f32* outZOffset, s32 bBig) {
    s32 iter = 0;
    f32 radius, baseZ;
    if (bBig) {
        radius = 340.0f;
        baseZ = 200.0f;
    } else {
        radius = 140.0f;
        baseZ = 25.0f;
    }
    bool bFound = false;
    do {
        CVectorPad tmp;
        u8 colBuf[32];
        f32 angle = (f32)((FUN_00408058() & 0xFFFF) % 360) * 0.017453294f;
        FUN_0024a150(&tmp);
        outPos->x = tmp.x; outPos->y = tmp.y; outPos->z = tmp.z; outPos->pad = tmp.pad;
        *outZOffset = baseZ + (f32)(FUN_00408058() & 0xF) + (f32)iter;
        outPos->x += radius * FUN_0044a0e0(angle);
        outPos->y += radius * FUN_0044a2d0(angle);
        outPos->z += *outZOffset;

        FUN_0024a150(&tmp);
        outTarget->x = tmp.x; outTarget->y = tmp.y; outTarget->z = tmp.z; outTarget->pad = tmp.pad;
        f32 dist = (f32)(FUN_00408058() & 0x1F) + 20.0f;
        outTarget->x += dist * TheCamera.m_matrix.up.x;
        outTarget->y += dist * TheCamera.m_matrix.up.y;
        outTarget->z += dist * TheCamera.m_matrix.up.z;
        outTarget->z += *outZOffset;

        f32 heading = FUN_0044a648(outTarget->y - outPos->y, outTarget->x - outPos->x);
        if (heading < 0.0f) {
            heading += 6.2831855f;
        }
        *outHeading = heading;

        CVectorPad delta;
        delta.x = outTarget->x - outPos->x;
        delta.y = outTarget->y - outPos->y;
        delta.z = outTarget->z - outPos->z;
        CVectorPad endPos;
        endPos.x = outTarget->x + delta.x;
        endPos.y = outTarget->y + delta.y;
        endPos.z = outTarget->z + delta.z;

        if (D_00486468 < 0xFFFF) {
            D_00486468++;
        } else {
            FUN_001943b8();
            D_00486468 = 1;
        }
        FUN_0031a1e0(15.0f, colBuf, outPos, 0, 0);
        if (FUN_0018fc88(outPos, &endPos, 1, 0, 0, 0, 0, 0) == 0) {
            iter += 10;
        } else {
            bFound = true;
        }
    } while (!bFound && iter < 500);
    *outZOffset += 20.0f;
    outTarget->z += 20.0f;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f88b8);
#endif

#ifdef NON_MATCHING
extern "C" s32 FUN_003f8c40(void) {
    CPool* pool = CPools::GetVehiclePool();
    s32 count = 0;
    for (s32 i = pool->GetSize() - 1; i != -1; i--) {
        CVehicle* veh = (CVehicle*)pool->GetSlotRaw(i, 0x8C0);
        if (veh != NULL && (veh->m_vehType == 4 || veh->m_vehType == 5)) {
            count++;
        }
    }
    return count;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8c40);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" bool FUN_003f8ce0(void) {
    CVectorPad camPos = TheCamera.GetPosition();
    if ((camPos - CVectorPad(-1073.0f, -675.0f, 50.0f)).Magnitude() < 200.0f) {
        return true;
    }
    if (camPos.x > -2743.0f && camPos.x < -2626.0f && camPos.y > 1300.0f && camPos.y < 2200.0f) {
        return true;
    }
    if (camPos.x > -1668.0f && camPos.x < -1122.0f && camPos.y > 541.0f && camPos.y < 1118.0f) {
        return true;
    }
    return false;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8ce0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" bool FUN_003f8eb8(void) {
    CVectorPad camPos = TheCamera.GetPosition();
    if ((camPos - CVectorPad(1522.0f, -1237.0f, 0.0f)).Magnitude2D() < 800.0f) {
        return true;
    }
    if ((camPos - CVectorPad(-1836.0f, 659.0f, 0.0f)).Magnitude2D() < 800.0f) {
        return true;
    }
    return false;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8eb8);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8ff0);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPlane::BlowUpCar(CEntity* culprit) {
    if ((m_nFlags260 & 0x4000000000000000ULL) == 0) {
        return;
    }
    if (m_nEntityStatus != 0 && AutoPilot.m_nCarMission != 0x22 && m_nModelIndex != -0x3D8) {
        AutoPilot.m_nCarMission = 0x22;
        m_fHealth = 0.0f;
        return;
    }

    if (culprit == (CEntity*)FUN_0024a430() || culprit == (CEntity*)FUN_0024a2d0()) {
        s32 base = (u32)D_004CD128 * 100;
        D_004E4910[base + 85] += 20;
        ((f32*)D_004E4910)[base + 86] += 10.0f;
        D_004CD150 += 4000 + (FUN_00408058() & 0xFFFF) % 6000;
    }

    if (m_nEntityStatus == 0) {
        m_bFlag9 = 0;
        m_bUsesCollision = 0;
        m_vecFrictionMoveSpeed.y = 0.0f;
        m_vecFrictionMoveSpeed.z = 0.0f;
        m_vecMoveSpeed.x = 0.0f;
        m_vecFrictionMoveSpeed.x = 0.0f;
        m_vecMoveSpeed.z = 0.0f;
        m_vecMoveSpeed.y = 0.0f;
    }
    m_nEntityStatus = 5;
    m_bFlag21 = 1;
    m_nSetPieceExtendedRangeTime = D_004CD104;
    FUN_003f4af8(&m_damageManager);

    if (m_nModelIndex != -0x3D8) {
        FUN_00137e28((CAutomobile*)this, 0xC, 5, 0);
        FUN_00137e28((CAutomobile*)this, 0xD, 6, 0);
        FUN_00137ff8((CAutomobile*)this, 0x12, 0, 0);
        FUN_00137ff8((CAutomobile*)this, 0x13, 1, 0);
        FUN_00137ff8((CAutomobile*)this, 10, 2, 0);
        FUN_00137ff8((CAutomobile*)this, 8, 3, 0);
        FUN_00137ff8((CAutomobile*)this, 0xB, 4, 0);
        FUN_00137ff8((CAutomobile*)this, 9, 5, 0);
        FUN_00138280(this, 5, 1);
        if (m_aCarNodes[5] != NULL) {
            RwObject* frame = NULL;
            FUN_001b47a0(m_aCarNodes[5], (void*)func_001337C8, &frame);
            if (frame != NULL) {
                frame->flags = 0;
            }
        }
    }

    m_fHealth = 0.0f;
    m_nBombTimer = 0;
    m_nAutomobileFlags &= 0xFFFFF8FFFFFFFFFFULL;
    FUN_00376a28(&TheCamera, 0.4f, m_matrix.pos.x, m_matrix.pos.y, m_matrix.pos.z);
    FUN_003e9568(this, culprit, m_matrix.pos);
    m_bFlag880 = 0;
    m_nFlags2C0 &= 0xFFFFFFFFFFFCFFFFULL;
    m_nFlags260 &= 0xFFFFAFFFFFFFFFFFULL;
    m_nFlags268 &= 0xFFFFFFFFFFDFFFFFULL;
    FUN_0014e228(this, 0);
    if ((m_nFlags260 & 0x20000000000ULL) != 0) {
        m_nFlags260 &= 0xFFFFFDFFFFFFFFFFULL;
        D_0048A980--;
    }
    if ((m_nFlags260 & 0x40000000000ULL) != 0) {
        m_nFlags260 &= 0xFFFFFBFFFFFFFFFFULL;
        D_0048A984--;
    }
    FUN_003ea0e0(this, 0);
    FUN_002bd7c8(0.8f, D_0051D7D0, this, culprit, 1, 1);
    FUN_002aa058(this);
    if (m_nModelIndex == -0x3D8) {
        FUN_002e1140(this, culprit, 0xC, &m_matrix.pos, 0, 1, 1, 0);
    } else {
        FUN_002e1140(this, culprit, 6, &m_matrix.pos, 0, 1, 1, 0);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f97b8);
#endif

#ifdef NON_MATCHING
bool CAutomobile::IsDoorMissing(s32 door) {
    return (u8)FUN_003f4818(&m_damageManager, door) == 3;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9c40);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
bool CPlane::CanPedJumpOutCar(void) {
    CVehicleModelInfo* mi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    if ((mi->m_nVehicleFlags & 0x40) != 0) {
        return m_vecFrictionMoveSpeed.Magnitude2D() > 0.3f;
    }
    if (m_matrix.at.z < 0.3f) {
        return false;
    }
    return FUN_003f3410(this) <= 50.0f;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9c68);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_003f9d50(s32 param_1, s32 param_2) {
    if (param_2 == 0xFFFF && param_1 != 0) {
        D_00711F60.z = 0.0f;
        D_00711F60.x = 0.0f;
        D_00711F60.y = 0.45f;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9d50);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_003f9d90(void) {
    FUN_003f9d50(1, 0xFFFF);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9d90);
#endif

#ifdef NON_MATCHING
extern "C" CPlaneLinkListOwner* FUN_003f9db0(void) {
    if (D_0048A298 == NULL) {
        CPlaneLinkListOwner* owner = (CPlaneLinkListOwner*)FUN_002bd148(sizeof(CPlaneLinkListOwner));
        D_0048A298 = owner;
        owner->m_list.m_pTail = NULL;
        owner->m_list.m_pHead = NULL;
    }
    return D_0048A298;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9db0);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F9DF8);

#ifdef NON_MATCHING
extern "C" void FUN_003f9e00(CPlaneLinkListOwner* owner, CPlaneLinkNode* node) {
    owner->m_list.PushFront(node);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9e00);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F9E20);

extern "C" void* FUN_003f9e48(void* self) {
    return self;
}

#ifdef NON_MATCHING
void RslMatrixSetIdentity(CMatrix* mat) {
    u32* p = (u32*)mat;
    for (s32 i = 0xF; i >= 0; i--) {
        *p++ = 0;
    }
    mat->pos.pad = 1.0f;
    mat->right.x = 1.0f;
    mat->up.y = 1.0f;
    mat->at.z = 1.0f;
}

extern "C" void FUN_003f9e50(void* mat) {
    RslMatrixSetIdentity((CMatrix*)mat);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9e50);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F9E90);

#ifdef NON_MATCHING
static inline void RslMatrixSetColumn(f32 x, f32 y, f32 z, f32 w, CMatrix* mat, s32 col) {
    switch (col) {
    case 1:
        mat->right.x = x;
        mat->up.x = y;
        mat->at.x = z;
        mat->pos.x = w;
        break;
    case 2:
        mat->right.y = x;
        mat->up.y = y;
        mat->at.y = z;
        mat->pos.y = w;
        break;
    case 3:
        mat->right.z = x;
        mat->up.z = y;
        mat->at.z = z;
        mat->pos.z = w;
        break;
    case 4:
        mat->right.pad = x;
        mat->up.pad = y;
        mat->at.pad = z;
        mat->pos.pad = w;
        break;
    }
}

extern "C" void FUN_003f9ea0(f32 x, f32 y, f32 z, f32 w, void* mat, s32 col) {
    RslMatrixSetColumn(x, y, z, w, (CMatrix*)mat, col);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9ea0);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F9F28);

#ifdef NON_MATCHING
void RslMatrixSetTranslate(CMatrix* mat, const CVectorPad* pos) {
    RslMatrixSetIdentity(mat);
    mat->pos = *pos;
    mat->pos.pad = 1.0f;
}

extern "C" void FUN_003f9f48(void* mat, void* pos) {
    RslMatrixSetTranslate((CMatrix*)mat, (const CVectorPad*)pos);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9f48);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F9F90);

struct RslRect {
    f32 x;
    f32 y;
    f32 w;
    f32 h;
};

#ifdef NON_MATCHING
void RslMatrixSetViewport(f32 nearZ, f32 farZ, f32 offsetX, f32 offsetY, CMatrix* mat, const RslRect* rect) {
    f32 wHalf = rect->w * 0.5f;
    f32 hNegHalf = rect->h * -0.5f;
    f32 posX = wHalf + offsetX + rect->x;
    f32 posY = rect->h * 0.5f + offsetY + rect->y;
    f32 posZ = (nearZ + farZ) * 0.5f;
    f32 scaleZ = (farZ - nearZ) * 0.5f;

    FUN_003f9e50(mat);
    mat->right.x = wHalf;
    mat->up.y = hNegHalf;
    mat->at.z = scaleZ;
    mat->pos.x = posX;
    mat->pos.y = posY;
    mat->pos.z = posZ;
}

extern "C" void FUN_003f9fa0(f32 nearZ, f32 farZ, f32 offsetX, f32 offsetY, CMatrix* mat, const RslRect* rect) {
    RslMatrixSetViewport(nearZ, farZ, offsetX, offsetY, mat, rect);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9fa0);
#endif

#ifdef NON_MATCHING
void RslMatrixSetPerspective(f32 nearZ, f32 farZ, f32 viewWindowX, f32 viewWindowY, CMatrix* mat) {
    FUN_003f9e50(mat);
    mat->pos.pad = 0.0f;
    mat->at.pad = 1.0f;
    mat->up.y = viewWindowY / viewWindowX;
    mat->at.z = -(farZ + nearZ) / (nearZ - farZ);
    mat->pos.z = (2.0f * farZ * nearZ) / (nearZ - farZ);
    mat->right.x = 1.0f / viewWindowX;
}

extern "C" void FUN_003fa060(f32 nearZ, f32 farZ, f32 viewWindowX, f32 viewWindowY, CMatrix* mat) {
    RslMatrixSetPerspective(nearZ, farZ, viewWindowX, viewWindowY, mat);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003fa060);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003FA118);
