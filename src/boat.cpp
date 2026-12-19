#include "common.h"
#include "CAutomobile.h"
#include "CCamera.h"
#include "CCoronas.h"
#include "CModelInfo.h"
#include "CTimer.h"

class CPlaneEntity : public CVehicle {
public:
    s16 m_nPlaneId;          // 0x3B0
    s16 m_isFarAway;         // 0x3B2
    s16 m_nCurPathNode;      // 0x3B4
    u16 m_pad3B6;            // 0x3B6
    f32 m_fSpeed;            // 0x3B8
    u32 m_nFrameWhenHit;     // 0x3BC
    u8 m_bHasBeenHit;        // 0x3C0
    u8 m_bRenderFlag;        // 0x3C1
    u8 m_pad3C2[0x02];       // 0x3C2..0x3C3
    u8 m_pad3C4[0x0C];       // 0x3C4..0x3CF

    CPlaneEntity* Construct(s32 modelIndex, u8 createdBy) __asm__("FUN_0022c718");
    void DeleteRwObject() __asm__("FUN_0022c8c8");
    void PreRender() __asm__("FUN_0022c968");
};

struct CPlaneInterpolationLine {
    u8 m_nType;              // 0x00
    u8 m_pad01[0x03];        // 0x01..0x03
    f32 m_fTime;             // 0x04
    f32 m_fPosition;         // 0x08
    f32 m_fSpeed;            // 0x0C
    f32 m_fAcceleration;     // 0x10
};

struct CPlaneManager {
    CPlaneEntity* m_apPlanes[3];       // 0x00..0x0B
    f32 m_fTotalLengthOfFlightPath;    // 0x0C
    f32 m_fTakeOffPoint;               // 0x10
    f32 m_fLandingPoint;               // 0x14
    f32 m_fTotalDurationOfFlightPath;  // 0x18
    f32 m_aPlanePathPosition[3];       // 0x1C..0x27
    f32 m_aOldPlanePathPosition[3];    // 0x28..0x33
    f32 m_aPlanePathSpeed[3];          // 0x34..0x3F
    s32 m_nNumPathNodes;               // 0x40
    void* m_pPathNodes;                // 0x44
    CPlaneInterpolationLine m_aPlaneLineBits[6]; // 0x48..0xBF

    static void InitPlanes() __asm__("FUN_0022d098");
    static void UpdatePlanes() __asm__("FUN_0022d1f8");
};

static inline f32 sqrtf_ee(f32 x) {
    f32 res;
    __asm__("sqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

extern "C" {
    extern u8 D_004901C8;
    extern s32 D_004CD10C;
    extern void** D_00486518;
    extern s32 D_0048A678;
    extern CVector D_006F4500;
    extern u8* D_0048F820;
    extern CPlaneManager* D_00486F64;
    extern u8 D_004AD6A0[];
    extern u32 D_004CD124;
    extern u8 D_0050AA00;
    extern u8 D_0050AA01;
    extern u32* D_00487A98;
    extern u8* D_004E4910[];
    extern u8 D_004CD128;

    void FUN_003e5ff8(void* ptr, u8 createdBy);
    void FUN_003e66f8(void* ptr, s32 inChrg);
    void FUN_003e6910(void* ptr);
    void FUN_003e6998(void* ptr, u32 modelIndex);
    void FUN_002c04c8(void* ptr);
    void FUN_0039fae8(void* ptr);
    void FUN_001b4a10(void* ptr);
    void FUN_003ef900(void* ptr);
    void FUN_00472cf8(void);
    void FUN_003c3e58(void* ptr);
    void FUN_003cba50(s32 a);
    void FUN_003cb938(s32 modelIndex, void* flags);
    void* FUN_003e68e0(s32 size);
    void FUN_0018f8f8(void* ent);
    void* FUN_0024a430(void);
    void FUN_002e1140(void* creator, void* target, s32 type, CVector* pos, f32 radius, s32 a, s32 b, s32 c);
    u32* FUN_003287d8(u32* out, u8 r, u8 g, u8 b, u8 a);
    f32 FUN_004080b8(void);
    u32 FUN_00408058(void);
    s64 FUN_00443bc8(u32 a, s32 b);
    void FUN_001e9078(f32 size, s32 type, CVector* pos, CVector* dir, f32 a, u32* color, s32 rot, f32 b, u8 flags);
    void FUN_0037c3f8(void* cam, u8 r, u8 g, u8 b);
    void FUN_00376d90(f32 a, void* cam, s32 b);
    void FUN_0037b620(void* cam);
    void FUN_002fa458(s32 a, f32 b, void* audio, s32 c, s32 d);
    void FUN_00356288(f32 x, f32 y, f32 z, void* phys);
    void FUN_00347740(void* phys);
    void FUN_003c3208(void* ent);
    s32 FUN_003cba78(s32 modelIndex);
    void FUN_003cb900(s32 modelIndex, s32 flags, void* ptr);
    void FUN_003aab08(void* wanted, s32 crimeType, CVector* pos, s32 a, s32 b);
    void FUN_001ec3a8(void* ptr, void* a, void* b, void* c, s32 d);
    void FUN_001a98f0(void* ptr);
    void FUN_001a9930(void* ptr, s32 size);
    void FUN_001a9910(void* ptr);
}

extern "C" {
void FUN_0022c8a8(void* self, s32 modelIndex);
void FUN_0022d088(CPlaneManager* ptr);

#ifdef NON_MATCHING
} // extern "C"
CPlaneEntity* CPlaneEntity::Construct(s32 modelIndex, u8 createdBy) {
    FUN_003e5ff8(this, createdBy);
    m_vtable = &D_004901C8;
    CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(modelIndex));
    m_vehType = 5;
    m_pHandlingData = mi->m_pHandlingData;
    FUN_0022c8a8(this, modelIndex);

    m_bFlag9 = 1;
    m_nEntityStatus = 0xB;
    m_nType = 0;
    m_nPhysicalFlags |= 0x0080000000000000ULL;
    m_nPhysicalFlags |= 0x0000000400000000ULL;
    m_nPhysicalFlags |= 0x0000000800000000ULL;
    m_fMass = 100000000.0f;
    m_fTurnMass = 100000000.0f;
    m_fAirResistance = 0.9994f;
    m_fElasticity = 0.05f;
    m_bHasBeenHit = 0;
    return this;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/boat", FUN_0022c718);
#endif

void FUN_0022c848(void* self, s32 inChrg) {
    *(void**)((u8*)self + 0x5C) = &D_004901C8;
    reinterpret_cast<CPlaneEntity*>(self)->DeleteRwObject();
    FUN_003e66f8(self, 0);
    if (inChrg & 1) {
        FUN_003e6910(self);
    }
}

void FUN_0022c8a8(void* self, s32 modelIndex) {
    FUN_003e6998(self, (u32)modelIndex);
}

#ifdef NON_MATCHING
} // extern "C"
void CPlaneEntity::DeleteRwObject() {
    if (m_pRwObject != NULL && m_pRwObject->type == 1) {
        if (m_pMatrix == NULL) {
            m_pMatrix = NULL;
        } else if (!m_bOwnsMatrix) {
            m_pMatrix = NULL;
        } else {
            FUN_002c04c8(m_pMatrix);
            m_pMatrix = NULL;
        }
        RwObject* rwObj = m_pRwObject;
        if (rwObj->type == 1) {
            RwFrame* frame = reinterpret_cast<RwFrame*>(rwObj->parent);
            FUN_0039fae8(rwObj);
            FUN_001b4a10(frame);
            m_pRwObject = NULL;
        } else {
            m_pRwObject = NULL;
        }
    }
    CEntity::DeleteRwObject();
}
extern "C" {
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/boat", FUN_0022c8c8);
#endif

#ifdef NON_MATCHING
} // extern "C"
void CPlaneEntity::PreRender() {
    if (D_0048A678 != 0) {
        return;
    }
    FUN_003ef900(this);

    const CVectorPad& camPos = D_006F44D0.m_matrix.pos;
    CVector lookVector;
    lookVector.x = m_matrix.pos.x - camPos.x;
    lookVector.y = m_matrix.pos.y - camPos.y;
    lookVector.z = m_matrix.pos.z - camPos.z;
    f32 camDist = sqrtf_ee(lookVector.x * lookVector.x +
                           lookVector.y * lookVector.y +
                           lookVector.z * lookVector.z);
    if (camDist == 0.0f) {
        lookVector.x = 1.0f;
        lookVector.y = 0.0f;
        lookVector.z = 0.0f;
    } else {
        f32 inv = 1.0f / camDist;
        lookVector.x *= inv;
        lookVector.y *= inv;
        lookVector.z *= inv;
    }

    f32 behindness = lookVector.x * m_matrix.up.x +
                     lookVector.y * m_matrix.up.y +
                     lookVector.z * m_matrix.up.z;
    if (behindness < 0.0f) {
        CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(
            CModelInfo::GetModelInfo(m_nModelIndex));
        CVectorPad lightPos = mi->m_positions[1];
        CVectorPad lightR = m_matrix * lightPos;
        CVectorPad lightL;
        lightL.x = lightR.x - (2.0f * lightPos.x) * m_matrix.right.x;
        lightL.y = lightR.y - (2.0f * lightPos.x) * m_matrix.right.y;
        lightL.z = lightR.z - (2.0f * lightPos.x) * m_matrix.right.z;

        f32 intensity = -behindness * 0.6f + 0.4f;
        f32 size = -behindness + 1.0f;
        u8 c = (u8)((s32)(intensity * 255.0f) & 0xFF);
        u32 leftId = reinterpret_cast<u32>(this) + 10;
        u32 rightId = reinterpret_cast<u32>(this) + 11;
        if (behindness < -0.9f && camDist < 50.0f) {
            CCoronas::RegisterCorona(leftId, c, c, c, 0xFF, lightL, size, 240.0f,
                CCoronas::TYPE_NORMAL, CCoronas::FLARE_HEADLIGHTS,
                CCoronas::REFLECTION_ON, CCoronas::LOSCHECK_OFF,
                CCoronas::STREAK_ON, 0.0f, 0, 1.5f, NULL);
            CCoronas::RegisterCorona(rightId, c, c, c, 0xFF, lightR, size, 240.0f,
                CCoronas::TYPE_NORMAL, CCoronas::FLARE_HEADLIGHTS,
                CCoronas::REFLECTION_ON, CCoronas::LOSCHECK_OFF,
                CCoronas::STREAK_ON, 0.0f, 0, 1.5f, NULL);
        } else {
            CCoronas::RegisterCorona(leftId, c, c, c, 0xFF, lightL, size, 240.0f,
                CCoronas::TYPE_NORMAL, CCoronas::FLARE_NONE,
                CCoronas::REFLECTION_ON, CCoronas::LOSCHECK_OFF,
                CCoronas::STREAK_ON, 0.0f, 0, 1.5f, NULL);
            CCoronas::RegisterCorona(rightId, c, c, c, 0xFF, lightR, size, 240.0f,
                CCoronas::TYPE_NORMAL, CCoronas::FLARE_NONE,
                CCoronas::REFLECTION_ON, CCoronas::LOSCHECK_OFF,
                CCoronas::STREAK_ON, 0.0f, 0, 1.5f, NULL);
        }
    }

    if ((CTimer::GetTimeInMilliseconds() & 0x200) != 0) {
        CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(
            CModelInfo::GetModelInfo(m_nModelIndex));
        CVectorPad pos = m_matrix * mi->m_positions[2];
        CCoronas::RegisterCorona(reinterpret_cast<u32>(this) + 12,
            0xFF, 0, 0, 0xFF, pos, 1.0f, 120.0f,
            CCoronas::TYPE_NORMAL, CCoronas::FLARE_NONE,
            CCoronas::REFLECTION_ON, CCoronas::LOSCHECK_OFF,
            CCoronas::STREAK_ON, 0.0f, 0, 1.5f, NULL);
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/boat", FUN_0022c968);
#endif

void FUN_0022cf80(void* self) {
    if (D_0048A678 == 0) {
        *((u8*)self + 0x3C1) = 1;
        if (D_0048F820 == NULL) {
            FUN_00472cf8();
        }
        if (*(s32*)(D_0048F820 + 0x1C) == 0) {
            FUN_003c3e58(self);
        }
    }
}

void FUN_0022cff0(void) {
    if (D_00486F64 != NULL) {
        s32 i = 0;
        do {
            u8* plane = reinterpret_cast<u8*>(D_00486F64->m_apPlanes[i]);
            if (plane != NULL) {
                if (plane[0x3C1] == 0) {
                    typedef void (*RenderFn)(void*);
                    (*(RenderFn*)(*(u8**)(plane + 0x5C) + 0x44))(plane);
                }
                D_00486F64->m_apPlanes[i]->m_bRenderFlag = 0;
            }
            i++;
        } while (i < 3);
    }
}

void FUN_0022d088(CPlaneManager* ptr) {
    D_00486F64 = ptr;
}

#ifdef NON_MATCHING
} // extern "C"
void CPlaneManager::InitPlanes() {
    if (D_00486F64 == NULL) {
        FUN_0022d088(NULL);
    }
    for (s32 i = 0; i < 3; i++) {
        D_00486F64->m_apPlanes[i] = NULL;
    }
    FUN_003cba50(0);
    FUN_003cb938(0x118, D_004AD6A0);
    FUN_003cba50(0);

    for (s32 i = 0; i < 3; i++) {
        CPlaneEntity* plane = reinterpret_cast<CPlaneEntity*>(FUN_003e68e0(0x3D0));
        plane = plane->Construct(0x118, 4);
        plane->m_nPlaneId = (s16)i;
        plane->m_matrix.SetUnity();
        plane->m_nCurPathNode = 0;
        plane->m_nEntityStatus = STATUS_ABANDONED;
        plane->m_bIsLocked = true;
        FUN_0018f8f8(plane);
        D_00486F64->m_apPlanes[i] = plane;
    }
}
extern "C" {
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/boat", FUN_0022d098);
#endif

#ifdef NON_MATCHING
} // extern "C"
void CPlaneManager::UpdatePlanes() {
    if (D_0048A678 != 0) {
        return;
    }
    CPlaneManager* mgr = D_00486F64;
    for (s32 i = 0; i < 3; i++) {
        u32 time = CTimer::GetTimeInMilliseconds() + i * 0x2AAAA;
        f32 t = (f32)(time & 0x7FFFF) * 1.9073486e-06f *
                 mgr->m_fTotalDurationOfFlightPath;
        s32 seg = 0;
        if (mgr->m_aPlaneLineBits[1].m_fTime < t) {
            do {
                seg++;
            } while (mgr->m_aPlaneLineBits[seg + 1].m_fTime < t);
        }
        mgr->m_aOldPlanePathPosition[i] = mgr->m_aPlanePathPosition[i];
        CPlaneInterpolationLine* line = &mgr->m_aPlaneLineBits[seg];
        if (line->m_nType == 1) {
            f32 dt = t - line->m_fTime;
            mgr->m_aPlanePathPosition[i] = line->m_fPosition + line->m_fSpeed * dt;
            mgr->m_aPlanePathSpeed[i] = line->m_fSpeed * 0.0019073486f *
                                        mgr->m_fTotalDurationOfFlightPath;
        } else if (line->m_nType == 0) {
            mgr->m_aPlanePathPosition[i] = line->m_fPosition;
            mgr->m_aPlanePathSpeed[i] = 0.0f;
        } else if (line->m_nType == 2) {
            f32 dt = t - line->m_fTime;
            f32 acceleration = line->m_fAcceleration;
            mgr->m_aPlanePathPosition[i] = line->m_fPosition + line->m_fSpeed * dt +
                                           acceleration * dt * dt;
            mgr->m_aPlanePathSpeed[i] = (line->m_fSpeed +
                                         (acceleration + acceleration) * dt) *
                                        0.0019073486f *
                                        mgr->m_fTotalDurationOfFlightPath;
        }
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/boat", FUN_0022d1f8);
#endif

#ifdef NON_MATCHING
struct CPlanePathNode {
    f32 x;
    f32 y;
    f32 z;
    f32 dist;
    s32 hasBanking;
};

void FUN_0022d418(void* self) {
    f32* pf = (f32*)self;
    u8* p = (u8*)self;

    if (pf[0xE] > 80.0f || D_0048A678 != 0) {
        *(u64*)(p + 0x48) &= ~0x200ULL;
    } else {
        *(u64*)(p + 0x48) |= 0x200ULL;
    }
    if (D_0048A678 != 0) {
        return;
    }

    if (p[0x3C0] != 0) {
        u32 elapsed = D_004CD124 - *(u32*)(p + 0x3BC);
        if (*(s16*)(p + 0x56) == 0x118) {
            if (elapsed == 0x14) {
                CVector pos = { pf[0xC], pf[0xD], pf[0xE] };
                FUN_002e1140(NULL, FUN_0024a430(), 6, &pos, 0.0f, 1, 1, 0);
                u32 colors[8];
                FUN_003287d8(&colors[0], 0, 0, 0, 0xFF);
                FUN_003287d8(&colors[1], 0xE0, 0xE6, 0xEE, 0xFF);
                FUN_003287d8(&colors[2], 0xE0, 0xE6, 0xEE, 0xFF);
                FUN_003287d8(&colors[3], 0, 0, 0, 0xFF);
                FUN_003287d8(&colors[4], 0xE0, 0xE6, 0xEE, 0xFF);
                FUN_003287d8(&colors[5], 0, 0, 0, 0xFF);
                FUN_003287d8(&colors[6], 0, 0, 0, 0xFF);
                FUN_003287d8(&colors[7], 0xE0, 0xE6, 0xEE, 0xFF);
                for (s32 k = 39; k >= 0; k--) {
                    CVector vel;
                    vel.x = -2.0f + 4.0f * FUN_004080b8();
                    vel.y = -2.0f + 4.0f * FUN_004080b8();
                    vel.z = 2.0f * FUN_004080b8();
                    s32 rot = (s32)((FUN_00443bc8(FUN_00408058(), 0x14) << 1) >> 32) + 10;
                    if ((FUN_00408058() & 1) != 0) {
                        rot = -rot;
                    }
                    D_0050AA00++;
                    u8 flags = D_0050AA00 & 3;
                    f32 sz = 0.9f * FUN_004080b8() + 0.1f;
                    FUN_001e9078(sz, 0x40, &pos, &vel, 0.0f, &colors[D_0050AA00 & 7], rot, 0.0f, flags);
                }
            }
            if (elapsed - 0x28 < 0x29 && (elapsed & 1) != 0) {
                f32 rx = (f32)(s32)((FUN_00408058() & 0x3F) - 0x20) * 0.2f;
                f32 ry = (f32)(elapsed - 0x28);
                f32 rz = (f32)(s32)((FUN_00408058() & 0x3F) - 0x20) * 0.2f;
                CVector expPos;
                expPos.x = pf[0] * rx + pf[4] * ry + pf[8] * rz + pf[0xC];
                expPos.y = pf[1] * rx + pf[5] * ry + pf[9] * rz + pf[0xD];
                expPos.z = pf[2] * rx + pf[6] * ry + pf[10] * rz + pf[0xE];
                FUN_002e1140(NULL, FUN_0024a430(), 6, &expPos, 0.0f, 1, 1, 0);
            }
            if (elapsed == 0x3C) {
                *(u64*)(p + 0x48) |= 0x200000ULL;
            }
            if (elapsed == 0x52) {
                FUN_0037c3f8(&D_006F44D0, 0xFF, 0xFF, 0xFF);
                FUN_00376d90(0.0f, &D_006F44D0, 0);
                FUN_0037b620(&D_006F44D0);
                FUN_00376d90(1.0f, &D_006F44D0, 1);
                typedef void (*DestroyFn)(void*);
                (*(DestroyFn*)(*(u8**)(p + 0x5C) + 0x54))(self);
            }
        } else {
            if (elapsed == 0x14) {
                CVector pos = { pf[0xC], pf[0xD], pf[0xE] };
                FUN_002e1140(NULL, FUN_0024a430(), 6, &pos, 0.0f, 1, 1, 0);
                u32 colors[8];
                FUN_003287d8(&colors[0], 0, 0, 0, 0xFF);
                FUN_003287d8(&colors[1], 0xE0, 0xE6, 0xEE, 0xFF);
                FUN_003287d8(&colors[2], 0xE0, 0xE6, 0xEE, 0xFF);
                FUN_003287d8(&colors[3], 0, 0, 0, 0xFF);
                FUN_003287d8(&colors[4], 0xFC, 0x42, 0x42, 0xFF);
                FUN_003287d8(&colors[5], 0, 0, 0, 0xFF);
                FUN_003287d8(&colors[6], 0, 0, 0, 0xFF);
                FUN_003287d8(&colors[7], 0xFC, 0x42, 0x42, 0xFF);
                for (s32 k = 39; k >= 0; k--) {
                    CVector vel;
                    vel.x = -2.0f + 4.0f * FUN_004080b8();
                    vel.y = -2.0f + 4.0f * FUN_004080b8();
                    vel.z = 2.0f * FUN_004080b8();
                    s32 rot = (s32)((FUN_00443bc8(FUN_00408058(), 0x14) << 1) >> 32) + 10;
                    if ((FUN_00408058() & 1) != 0) {
                        rot = -rot;
                    }
                    D_0050AA01++;
                    u8 flags = D_0050AA01 & 3;
                    f32 sz = 0.9f * FUN_004080b8() + 0.1f;
                    FUN_001e9078(sz, 0x40, &pos, &vel, 0.0f, &colors[D_0050AA01 & 7], rot, 0.0f, flags);
                }
            }
            if (elapsed - 0x28 < 0x15 && (elapsed & 1) != 0) {
                f32 rx = (f32)(s32)((FUN_00408058() & 0x3F) - 0x20) * 0.1f;
                f32 ry = (f32)(elapsed - 0x28) * 0.3f;
                f32 rz = (f32)(s32)((FUN_00408058() & 0x3F) - 0x20) * 0.1f;
                CVector expPos;
                expPos.x = pf[0] * rx + pf[4] * ry + pf[8] * rz + pf[0xC];
                expPos.y = pf[1] * rx + pf[5] * ry + pf[9] * rz + pf[0xD];
                expPos.z = pf[2] * rx + pf[6] * ry + pf[10] * rz + pf[0xE];
                FUN_002e1140(NULL, FUN_0024a430(), 6, &expPos, 0.0f, 1, 1, 0);
            }
            if (elapsed == 0x1E) {
                *(u64*)(p + 0x48) |= 0x200000ULL;
            }
            if (elapsed == 0x3E) {
                FUN_0037c3f8(&D_006F44D0, 200, 200, 200);
                FUN_00376d90(0.0f, &D_006F44D0, 0);
                FUN_0037b620(&D_006F44D0);
                FUN_00376d90(1.0f, &D_006F44D0, 1);
                typedef void (*DestroyFn)(void*);
                (*(DestroyFn*)(*(u8**)(p + 0x5C) + 0x54))(self);
            }
        }
    }

    s16 modelIdx = *(s16*)(p + 0x56);
    if (modelIdx == 0x118) {
        u8* mgr = (u8*)D_00486F64;
        s16 planeIdx = *(s16*)(p + 0x3B0);
        f32 totalLen = *(f32*)(mgr + 0xC);
        f32 d1 = *(f32*)(mgr + planeIdx * 4 + 0x1C) - 30.0f;
        if (d1 < 0.0f) {
            d1 += totalLen;
        }
        f32 pitchOffset = 0.0f;
        f32 diffTakeoff = (d1 + 30.0f) - *(f32*)(mgr + 0x10);
        if (diffTakeoff <= 0.0f && diffTakeoff > -70.0f) {
            pitchOffset = 1.0f - diffTakeoff * (-1.0f / 70.0f);
        } else if (diffTakeoff >= 0.0f && diffTakeoff < 100.0f) {
            pitchOffset = 1.0f - diffTakeoff * 0.01f;
        }
        f32 diffLand = (d1 + 30.0f) - *(f32*)(mgr + 0x14);
        if (diffLand <= 0.0f && diffLand > -200.0f) {
            pitchOffset = 1.0f - diffLand * (-0.005f);
        } else if (diffLand >= 0.0f && diffLand < 70.0f) {
            pitchOffset = 1.0f - diffLand * (1.0f / 70.0f);
        }

        CPlanePathNode* nodes = *(CPlanePathNode**)(mgr + 0x44);
        s32 numNodes = *(s32*)(mgr + 0x40);
        s16 curNode = *(s16*)(p + 0x3B4);
        s32 nextNode = curNode + 1;
        f32 curDist = nodes[curNode].dist;
        f32 nextDist = (nextNode < numNodes) ? nodes[nextNode].dist : totalLen;
        while (d1 < curDist || nextDist < d1) {
            curNode = (s16)((curNode + 1) % numNodes);
            *(s16*)(p + 0x3B4) = curNode;
            nextNode = curNode + 1;
            curDist = nodes[curNode].dist;
            nextDist = (nextNode < numNodes) ? nodes[nextNode].dist : totalLen;
        }

        bool noBank = (nodes[curNode].hasBanking != 0 && nodes[nextNode].hasBanking != 0);
        f32 prevDist = *(f32*)(mgr + planeIdx * 4 + 0x28);
        f32 curPlaneDist = *(f32*)(mgr + planeIdx * 4 + 0x1C);
        if (curPlaneDist >= *(f32*)(mgr + 0x14) && prevDist < *(f32*)(mgr + 0x14)) {
            FUN_002fa458(0, 1.0f, (void*)0x520D60, *(s32*)(p + 0x60), 0x1E);
        }

        f32 segLen = nextDist - curDist;
        if (segLen < 0.0f) segLen += totalLen;
        f32 t1 = (d1 - curDist) / segLen;
        f32 omt1 = 1.0f - t1;
        f32 p1x = nodes[nextNode].x * t1 + nodes[curNode].x * omt1;
        f32 p1y = nodes[nextNode].y * t1 + nodes[curNode].y * omt1;
        f32 p1z = nodes[nextNode].z * t1 + nodes[curNode].z * omt1;

        f32 d2 = d1 + 60.0f;
        if (d2 > totalLen) d2 -= totalLen;
        s32 n2 = curNode;
        s32 next2 = n2 + 1;
        f32 cDist2 = curDist;
        f32 nDist2 = (next2 < numNodes) ? nodes[next2].dist : totalLen;
        while (d2 < cDist2 || nDist2 < d2) {
            n2 = (n2 + 1) % numNodes;
            next2 = n2 + 1;
            cDist2 = nodes[n2].dist;
            nDist2 = (next2 < numNodes) ? nodes[next2].dist : totalLen;
        }
        f32 segLen2 = nDist2 - cDist2;
        if (segLen2 < 0.0f) segLen2 += totalLen;
        f32 t2 = (d2 - cDist2) / segLen2;
        f32 omt2 = 1.0f - t2;
        f32 p2x = nodes[next2].x * t2 + nodes[n2].x * omt2;
        f32 p2y = nodes[next2].y * t2 + nodes[n2].y * omt2;
        f32 p2z = nodes[next2].z * t2 + nodes[n2].z * omt2;

        f32 d3 = d2 + 60.0f;
        if (d3 > totalLen) d3 -= totalLen;
        s32 n3 = curNode;
        s32 next3 = n3 + 1;
        f32 cDist3 = curDist;
        f32 nDist3 = (next3 < numNodes) ? nodes[next3].dist : totalLen;
        while (d3 < cDist3 || nDist3 < d3) {
            n3 = (n3 + 1) % numNodes;
            next3 = n3 + 1;
            cDist3 = nodes[n3].dist;
            nDist3 = (next3 < numNodes) ? nodes[next3].dist : totalLen;
        }
        f32 segLen3 = nDist3 - cDist3;
        if (segLen3 < 0.0f) segLen3 += totalLen;
        f32 t3 = (d3 - cDist3) / segLen3;
        f32 omt3 = 1.0f - t3;
        f32 p3x = nodes[next3].x * t3 + nodes[n3].x * omt3;
        f32 p3y = nodes[next3].y * t3 + nodes[n3].y * omt3;
        f32 p3z = nodes[next3].z * t3 + nodes[n3].z * omt3;

        pf[0xC] = (p1x + p2x) * 0.5f;
        pf[0xD] = (p1y + p2y) * 0.5f;
        pf[0xE] = (p1z + p2z) * 0.5f + 4.3f;

        CVector fwd = { p2x - p1x, p2y - p1y, p2z - p1z };
        f32 fwdLenSq = fwd.x * fwd.x + fwd.y * fwd.y + fwd.z * fwd.z;
        if (fwdLenSq <= 0.0f) {
            fwd.x = 1.0f;
        } else {
            f32 inv = 1.0f / __builtin_sqrtf(fwdLenSq);
            fwd.x *= inv; fwd.y *= inv; fwd.z *= inv;
        }
        if (pitchOffset != 0.0f) {
            fwd.z += pitchOffset * 0.4f;
            f32 sq = fwd.x * fwd.x + fwd.y * fwd.y + fwd.z * fwd.z;
            if (sq <= 0.0f) {
                fwd.x = 1.0f;
            } else {
                f32 inv = 1.0f / __builtin_sqrtf(sq);
                fwd.x *= inv; fwd.y *= inv; fwd.z *= inv;
            }
        }

        CVector fwd2 = { p3x - p1x, p3y - p1y, p3z - p1z };
        f32 f2Sq = fwd2.x * fwd2.x + fwd2.y * fwd2.y + fwd2.z * fwd2.z;
        if (f2Sq <= 0.0f) {
            fwd2.x = 1.0f;
        } else {
            f32 inv = 1.0f / __builtin_sqrtf(f2Sq);
            fwd2.x *= inv; fwd2.y *= inv;
        }

        CVector right = { fwd.y, -fwd.x, 0.0f };
        if (!noBank) {
            right.z += (fwd.x * fwd2.y - fwd.y * fwd2.x) * 3.0f;
        }
        f32 rSq = right.x * right.x + right.y * right.y + right.z * right.z;
        if (rSq <= 0.0f) {
            right.x = 1.0f;
        } else {
            f32 inv = 1.0f / __builtin_sqrtf(rSq);
            right.x *= inv; right.y *= inv; right.z *= inv;
        }

        CVector up;
        up.x = right.y * fwd.z - right.z * fwd.y;
        up.y = -right.x * fwd.z + right.z * fwd.x;
        up.z = right.x * fwd.y - right.y * fwd.x;

        pf[0] = right.x; pf[1] = right.y; pf[2] = right.z;
        pf[4] = fwd.x;   pf[5] = fwd.y;   pf[6] = fwd.z;
        pf[8] = up.x;    pf[9] = up.y;    pf[10] = up.z;

        f32 spd = *(f32*)(mgr + planeIdx * 4 + 0x34);
        f32 dt = 1.0f / 60.0f;
        FUN_00356288(fwd.x * spd * dt, fwd.y * spd * dt, fwd.z * spd * dt, self);
        pf[0xEE] = spd * dt;
        pf[0x1C] = 0.0f; pf[0x1D] = 0.0f; pf[0x1E] = 0.0f;
        FUN_00347740(self);
        *(u64*)(p + 0x48) = (*(u64*)(p + 0x48) & ~0x2C000ULL) | 0x8000ULL;
        f32 dx = p2x - D_006F4500.x;
        f32 dy = p2y - D_006F4500.y;
        *(s16*)(p + 0x3B2) = (dx * dx + dy * dy >= 90000.0f) ? 1 : 0;
    } else if (*(s16*)(p + 0x3B2) == 0 || (((*(u64*)(p + 0x48) >> 0x36) + D_004CD124) & 7) == 0) {
        CPlanePathNode* nodes = NULL;
        s32 numNodes = 0;
        f32 totalLen = 0.0f;
        f32 d1 = -10.0f;
        s16 curNode = *(s16*)(p + 0x3B4);
        while (d1 < nodes[curNode].dist || totalLen < d1) {
            curNode = (s16)((curNode + 1) % numNodes);
            *(s16*)(p + 0x3B4) = curNode;
        }
        s32 nextNode = curNode + 1;
        f32 segLen = nodes[nextNode].dist - nodes[curNode].dist;
        if (segLen < 0.0f) segLen += totalLen;
        f32 t1 = (d1 - nodes[curNode].dist) / segLen;
        f32 omt1 = 1.0f - t1;
        f32 p1x = nodes[nextNode].x * t1 + nodes[curNode].x * omt1;
        f32 p1y = nodes[nextNode].y * t1 + nodes[curNode].y * omt1;
        f32 p1z = nodes[nextNode].z * t1 + nodes[curNode].z * omt1;

        f32 d2 = d1 + 20.0f;
        if (d2 > totalLen) d2 -= totalLen;
        s32 n2 = curNode;
        while (d2 < nodes[n2].dist || totalLen < d2) {
            n2 = (n2 + 1) % numNodes;
        }
        s32 next2 = n2 + 1;
        f32 segLen2 = nodes[next2].dist - nodes[n2].dist;
        if (segLen2 < 0.0f) segLen2 += totalLen;
        f32 t2 = (d2 - nodes[n2].dist) / segLen2;
        f32 omt2 = 1.0f - t2;
        f32 p2x = nodes[next2].x * t2 + nodes[n2].x * omt2;
        f32 p2y = nodes[next2].y * t2 + nodes[n2].y * omt2;
        f32 p2z = nodes[next2].z * t2 + nodes[n2].z * omt2;

        f32 d3 = d2 + 30.0f;
        if (d3 > totalLen) d3 -= totalLen;
        s32 n3 = curNode;
        while (d3 < nodes[n3].dist || totalLen < d3) {
            n3 = (n3 + 1) % numNodes;
        }
        s32 next3 = n3 + 1;
        f32 segLen3 = nodes[next3].dist - nodes[n3].dist;
        if (segLen3 < 0.0f) segLen3 += totalLen;
        f32 t3 = (d3 - nodes[n3].dist) / segLen3;
        f32 omt3 = 1.0f - t3;
        f32 p3x = nodes[next3].x * t3 + nodes[n3].x * omt3;
        f32 p3y = nodes[next3].y * t3 + nodes[n3].y * omt3;
        f32 p3z = nodes[next3].z * t3 + nodes[n3].z * omt3;

        pf[0xC] = (p1x + p2x) * 0.5f;
        pf[0xD] = (p1y + p2y) * 0.5f;
        pf[0xE] = (p1z + p2z) * 0.5f + 1.0f;

        CVector fwd = { p2x - p1x, p2y - p1y, p2z - p1z };
        f32 fwdLenSq = fwd.x * fwd.x + fwd.y * fwd.y + fwd.z * fwd.z;
        if (fwdLenSq <= 0.0f) {
            fwd.x = 1.0f;
        } else {
            f32 inv = 1.0f / __builtin_sqrtf(fwdLenSq);
            fwd.x *= inv; fwd.y *= inv; fwd.z *= inv;
        }

        CVector fwd2 = { p3x - p1x, p3y - p1y, p3z - p1z };
        f32 f2Sq = fwd2.x * fwd2.x + fwd2.y * fwd2.y + fwd2.z * fwd2.z;
        if (f2Sq <= 0.0f) {
            fwd2.x = 1.0f;
        } else {
            f32 inv = 1.0f / __builtin_sqrtf(f2Sq);
            fwd2.x *= inv; fwd2.y *= inv;
        }

        CVector right = { fwd.y, -fwd.x, (fwd.x * fwd2.y - fwd.y * fwd2.x) * 3.0f };
        f32 rSq = right.x * right.x + right.y * right.y + right.z * right.z;
        if (rSq <= 0.0f) {
            right.x = 1.0f;
        } else {
            f32 inv = 1.0f / __builtin_sqrtf(rSq);
            right.x *= inv; right.y *= inv; right.z *= inv;
        }

        CVector up;
        up.x = right.y * fwd.z - right.z * fwd.y;
        up.y = -right.x * fwd.z + right.z * fwd.x;
        up.z = right.x * fwd.y - right.y * fwd.x;

        pf[0] = right.x; pf[1] = right.y; pf[2] = right.z;
        pf[4] = fwd.x;   pf[5] = fwd.y;   pf[6] = fwd.z;
        pf[8] = up.x;    pf[9] = up.y;    pf[10] = up.z;

        FUN_00356288(0.0f, 0.0f, 0.0f, self);
        pf[0xEE] = 0.0f;
        pf[0x1C] = 0.0f; pf[0x1D] = 0.0f; pf[0x1E] = 0.0f;
        FUN_00347740(self);
        *(u64*)(p + 0x48) = (*(u64*)(p + 0x48) & ~0x2C000ULL) | 0x8000ULL;
        f32 dx = p2x - D_006F4500.x;
        f32 dy = p2y - D_006F4500.y;
        *(s16*)(p + 0x3B2) = (dx * dx + dy * dy >= 90000.0f) ? 1 : 0;
    }

    *(u64*)(p + 0x48) = (*(u64*)(p + 0x48) & ~0x8000ULL) | 0x8000ULL;
    f32* mat = *(f32**)(p + 0x40);
    if (mat != NULL) {
        mat[0] = pf[0];  mat[1] = pf[1];  mat[2] = pf[2];
        mat[4] = pf[4];  mat[5] = pf[5];  mat[6] = pf[6];
        mat[8] = pf[8];  mat[9] = pf[9];  mat[10] = pf[10];
        mat[12] = pf[12]; mat[13] = pf[13]; mat[14] = pf[14];
    }
    FUN_003c3208(self);

    u8* mi = (modelIdx < D_004CD10C) ? (u8*)D_00486518[modelIdx] : NULL;
    if (*(s16*)(p + 0x3B2) != 0) {
        u8* rwObj = *(u8**)(p + 0x50);
        if (rwObj != NULL && *rwObj == 2) {
            typedef void (*DeleteRwFn)(void*);
            (*(DeleteRwFn*)(*(u8**)(p + 0x5C) + 0x28))(self);
            s16 lodIdx = *(s16*)(mi + 0x270);
            if (lodIdx != -1) {
                u8* lodMi = (lodIdx < D_004CD10C) ? (u8*)D_00486518[lodIdx] : NULL;
                typedef void* (*CreateRwFn)(void*);
                u8* newRw = (u8*)(*(CreateRwFn*)(*(u8**)(lodMi + 0x24) + 0x14))(lodMi);
                *(u8**)(p + 0x50) = newRw;
                if (newRw != NULL) {
                    f32* frameMat = (f32*)(*(u8**)(newRw + 4) + 0x10);
                    if (*(void**)(p + 0x40) != NULL && (*(u64*)(p + 0x48) & 1) != 0) {
                        FUN_002c04c8(*(void**)(p + 0x40));
                    }
                    *(f32**)(p + 0x40) = frameMat;
                    *(u64*)(p + 0x48) &= ~1ULL;
                    if (frameMat != NULL) {
                        frameMat[0] = pf[0];  frameMat[1] = pf[1];  frameMat[2] = pf[2];
                        frameMat[4] = pf[4];  frameMat[5] = pf[5];  frameMat[6] = pf[6];
                        frameMat[8] = pf[8];  frameMat[9] = pf[9];  frameMat[10] = pf[10];
                        frameMat[12] = pf[12]; frameMat[13] = pf[13]; frameMat[14] = pf[14];
                    }
                }
            }
        }
    } else {
        if (FUN_003cba78(modelIdx) == 0) {
            FUN_003cb900(modelIdx, 4, D_004AD6A0);
            return;
        }
        u8* rwObj = *(u8**)(p + 0x50);
        if (rwObj != NULL && *rwObj == 1) {
            if (*(void**)(p + 0x40) != NULL && (*(u64*)(p + 0x48) & 1) != 0) {
                FUN_002c04c8(*(void**)(p + 0x40));
            }
            *(void**)(p + 0x40) = NULL;
            if (rwObj != NULL) {
                if (*rwObj == 1) {
                    void* frame = *(void**)(rwObj + 4);
                    FUN_0039fae8(rwObj);
                    FUN_001b4a10(frame);
                }
                *(void**)(p + 0x50) = NULL;
            }
        }
        if (*(void**)(p + 0x50) == NULL) {
            s16 savedIdx = *(s16*)(p + 0x56);
            *(s16*)(p + 0x56) = -1;
            FUN_003e6998(self, (u16)savedIdx);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/boat", FUN_0022d418);
#endif

INCLUDE_ASM("asm/nonmatchings/boat", func_0022F4A4);

#ifdef NON_MATCHING
s32 FUN_0022f4b8(CVector* pos) {
    for (s32 i = (s32)D_00487A98[2] - 1; i >= 0; i--) {
        u8* veh = NULL;
        if (i >= 0 && i < (s32)D_00487A98[2] && (((u8*)D_00487A98[1])[i] & 0x80) == 0) {
            veh = (u8*)D_00487A98[0] + i * 0x8C0;
        }
        if (veh != NULL && *(s16*)(veh + 0x56) != 0x118 && *(s16*)(veh + 0x56) == -0x3C2 && veh[0x3C0] == 0) {
            CVector* vp = (CVector*)(veh + 0x30);
            f32 dx = pos->x - vp->x;
            f32 dy = pos->y - vp->y;
            f32 dz = pos->z - vp->z;
            if (dx * dx + dy * dy + dz * dz < 25.0f) {
                veh[0x3C0] = 1;
                *(u32*)(veh + 0x3BC) = D_004CD124;
                CVector vehPos = { vp->x, vp->y, vp->z };
                FUN_003aab08(D_004E4910[D_004CD128 * 100] + 0x900, 0x10, &vehPos, i + 0x7BF, 0);
                return 1;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/boat", FUN_0022f4b8);
#endif

void func_0022F648(void* self) {
    *(u64*)((u8*)self + 0x48) |= (0x8000ULL << 17);
}

void* FUN_0022f660(void* self, void* a1, void* a2, void* a3) {
    FUN_001ec3a8(self, a1, a2, a3, 1);
    *(void**)((u8*)self + 0xC) = a1;
    *(void**)((u8*)self + 8) = a3;
    return self;
}

asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/boat", func_0022F6B0);

void FUN_0022f6b8(void** self) {
    FUN_001a98f0(self);
    FUN_001a9930(*self, 0x40);
}

void FUN_0022f6e8(void* self) {
    FUN_001a9910(self);
}
}
