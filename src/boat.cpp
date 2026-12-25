#include "common.h"
#include "CAutomobile.h"
#include "CCamera.h"
#include "CCoronas.h"
#include "CModelInfo.h"
#include "CRGBA.h"
#include "CTimer.h"
#include "CPool.h"
#include "CPlayerInfo.h"
#include "CPed.h"

static const s16 MODEL_AIRTRAIN = 0x118;
static const s16 MODEL_DEADDODO = -0x3C2;

struct CPlanePathNode {
    CVector m_vecPos;        // 0x00..0x0B
    f32 m_fDist;             // 0x0C
    s32 m_bOnGround;         // 0x10
};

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
    void Destroy(s32 inChrg) __asm__("FUN_0022c848");
    void SetModelIndex(s32 modelIndex) __asm__("FUN_0022c8a8");
    void DeleteRwObject() __asm__("FUN_0022c8c8");
    void Render() __asm__("FUN_0022cf80");
    void ProcessControl() __asm__("FUN_0022d418");
    void PreRender() __asm__("FUN_0022c968");
    s32 TestRocketCollision(CVector* rocketPos) __asm__("FUN_0022f4b8");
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
    CPlanePathNode* m_pPathNodes;      // 0x44
    CPlaneInterpolationLine m_aPlaneLineBits[6]; // 0x48..0xBF

    static void RenderPlanes() __asm__("FUN_0022cff0");
    static void SetInstance(CPlaneManager* ptr) __asm__("FUN_0022d088");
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
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern void** ms_modelInfoPtrs __asm__("D_00486518");
    extern s32 D_0048A678;
    extern u8* gGameState __asm__("D_0048F820");
    extern CPlaneManager* D_00486F64;
    extern u8 D_004AD6A0[];
    extern u8 D_0050AA00;
    extern u8 D_0050AA01;
    extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern u8 DMAudio[] __asm__("D_00520D60");

    void FUN_003e5ff8(void* ptr, u8 createdBy);
    void FUN_003e66f8(void* ptr, s32 inChrg);
    void CVehicle_DeleteFromPool(void* ptr) __asm__("FUN_003e6910");
    void FUN_003e6998(void* ptr, u32 modelIndex);
    void DestroyRwMatrix(void* ptr) __asm__("FUN_002c04c8");
    void FUN_0039fae8(void* ptr);
    void FUN_001b4a10(void* ptr);
    void CVehicle_PreRenderNoOp(void* ptr) __asm__("FUN_003ef900");
    void CGameState_Alloc(void) __asm__("FUN_00472cf8");
    void CEntity_Render(void* ptr) __asm__("FUN_003c3e58");
    void CStreaming_LoadAllRequestedModels(s32 a) __asm__("FUN_003cba50");
    void FUN_003cb938(s32 modelIndex, void* flags);
    void* CVehicle_NewFromPool(s32 size) __asm__("FUN_003e68e0");
    void CWorld_Add(void* ent) __asm__("FUN_0018f8f8");
    CEntity* FindPlayerPed(void) __asm__("FUN_0024a430");
    void CExplosion_AddExplosion(CEntity* victim, CEntity* creator, s32 type, const CVector* pos, s32 time, u8 makeSound, u32 unused7, s32 scaleFlag) __asm__("FUN_002e1140");
    void SetRGBA(CRGBA* out, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_003287d8");
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    s64 Mul64(u32 a, s32 b) __asm__("FUN_00443bc8");
    void CParticle_AddParticleColor(f32 size, s32 type, const CVector* pos, const CVector* dir, CEntity* entity, CRGBA* color, s32 rot, s32 rotation, s32 frame, s32 lifeSpan) __asm__("FUN_001e9078");
    void CCamera_SetFadeColour(void* cam, u8 r, u8 g, u8 b) __asm__("FUN_0037c3f8");
    void CCamera_Fade(f32 a, void* cam, s32 b) __asm__("FUN_00376d90");
    void ProcessFade(void* cam) __asm__("FUN_0037b620");
    void DMAudio_PlayOneShot(f32 x, f32 y, void* audio, s32 audioEntityId, s32 soundId) __asm__("FUN_002fa458");
    void FUN_00356288(f32 x, f32 y, f32 z, void* phys);
    void FUN_00347740(void* phys);
    void UpdateRwFrame(void* ent) __asm__("FUN_003c3208");
    s32 CStreaming_HasModelLoaded(s32 modelIndex) __asm__("FUN_003cba78");
    void CStreaming_RequestModel(s32 modelIndex, s32 flags, void* ptr) __asm__("FUN_003cb900");
    void CWanted_RegisterCrime_Immediately(CWanted* wanted, s32 crimeType, const CVectorPad* pos, s32 crimeId, s32 copsDontCare) __asm__("FUN_003aab08");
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

#ifdef NON_MATCHING
} // extern "C"
void CPlaneEntity::Destroy(s32 inChrg) {
    m_vtable = &D_004901C8;
    DeleteRwObject();
    FUN_003e66f8(this, 0);
    if (inChrg & 1) {
        CVehicle_DeleteFromPool(this);
    }
}
extern "C" {
#else
void FUN_0022c848(void* self, s32 inChrg) {
    *(void**)((u8*)self + 0x5C) = &D_004901C8;
    reinterpret_cast<CPlaneEntity*>(self)->DeleteRwObject();
    FUN_003e66f8(self, 0);
    if (inChrg & 1) {
        CVehicle_DeleteFromPool(self);
    }
}
#endif

#ifdef NON_MATCHING
} // extern "C"
void CPlaneEntity::SetModelIndex(s32 modelIndex) {
    FUN_003e6998(this, (u32)modelIndex);
}
extern "C" {
#else
void FUN_0022c8a8(void* self, s32 modelIndex) {
    FUN_003e6998(self, (u32)modelIndex);
}
#endif

#ifdef NON_MATCHING
} // extern "C"
void CPlaneEntity::DeleteRwObject() {
    if (m_pRwObject != NULL && m_pRwObject->type == 1) {
        if (m_pMatrix == NULL) {
            m_pMatrix = NULL;
        } else if (!m_bOwnsMatrix) {
            m_pMatrix = NULL;
        } else {
            DestroyRwMatrix(m_pMatrix);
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
    CVehicle_PreRenderNoOp(this);

    const CVectorPad& camPos = TheCamera.m_matrix.pos;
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

#ifdef NON_MATCHING
} // extern "C"
void CPlaneEntity::Render() {
    if (D_0048A678 == 0) {
        m_bRenderFlag = 1;
        if (gGameState == NULL) {
            CGameState_Alloc();
        }
        if (*reinterpret_cast<s32*>(gGameState + 0x1C) == 0) {
            CEntity_Render(this);
        }
    }
}
extern "C" {
#else
void FUN_0022cf80(void* self) {
    if (D_0048A678 == 0) {
        *((u8*)self + 0x3C1) = 1;
        if (gGameState == NULL) {
            CGameState_Alloc();
        }
        if (*(s32*)(gGameState + 0x1C) == 0) {
            CEntity_Render(self);
        }
    }
}
#endif

#ifdef NON_MATCHING
} // extern "C"
void CPlaneManager::RenderPlanes() {
    if (D_00486F64 != NULL) {
        for (s32 i = 0; i < 3; i++) {
            CPlaneEntity* plane = D_00486F64->m_apPlanes[i];
            if (plane != NULL) {
                if (plane->m_bRenderFlag == 0) {
                    typedef void (*RenderFn)(CPlaneEntity*);
                    RenderFn* vtable = reinterpret_cast<RenderFn*>(plane->m_vtable);
                    vtable[0x44 / 4](plane);
                }
                D_00486F64->m_apPlanes[i]->m_bRenderFlag = 0;
            }
        }
    }
}
extern "C" {
#else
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
#endif

#ifdef NON_MATCHING
} // extern "C"
void CPlaneManager::SetInstance(CPlaneManager* ptr) {
    D_00486F64 = ptr;
}
extern "C" {
#else
void FUN_0022d088(CPlaneManager* ptr) {
    D_00486F64 = ptr;
}
#endif

#ifdef NON_MATCHING
} // extern "C"
void CPlaneManager::InitPlanes() {
    if (D_00486F64 == NULL) {
        FUN_0022d088(NULL);
    }
    for (s32 i = 0; i < 3; i++) {
        D_00486F64->m_apPlanes[i] = NULL;
    }
    CStreaming_LoadAllRequestedModels(0);
    FUN_003cb938(0x118, D_004AD6A0);
    CStreaming_LoadAllRequestedModels(0);

    for (s32 i = 0; i < 3; i++) {
        CPlaneEntity* plane = reinterpret_cast<CPlaneEntity*>(CVehicle_NewFromPool(0x3D0));
        plane = plane->Construct(0x118, 4);
        plane->m_nPlaneId = (s16)i;
        plane->m_matrix.SetUnity();
        plane->m_nCurPathNode = 0;
        plane->m_nEntityStatus = STATUS_ABANDONED;
        plane->m_bIsLocked = true;
        CWorld_Add(plane);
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
} // extern "C"
void CPlaneEntity::ProcessControl() {
    if (m_matrix.pos.z > 80.0f || D_0048A678 != 0) {
        m_bFlag9 = false;
    } else {
        m_bFlag9 = true;
    }
    if (D_0048A678 != 0) {
        return;
    }

    if (m_bHasBeenHit != 0) {
        u32 elapsed = CTimer::GetFrameCounter() - m_nFrameWhenHit;
        if (m_nModelIndex == MODEL_AIRTRAIN) {
            if (elapsed == 0x14) {
                CVector pos;
                pos.x = m_matrix.pos.x;
                pos.y = m_matrix.pos.y;
                pos.z = m_matrix.pos.z;
                CExplosion_AddExplosion(NULL, FindPlayerPed(), 6, &pos, 0, 1, 1, 0);

                CRGBA colors[8];
                SetRGBA(&colors[0], 0, 0, 0, 0xFF);
                SetRGBA(&colors[1], 0xE0, 0xE6, 0xEE, 0xFF);
                SetRGBA(&colors[2], 0xE0, 0xE6, 0xEE, 0xFF);
                SetRGBA(&colors[3], 0, 0, 0, 0xFF);
                SetRGBA(&colors[4], 0xE0, 0xE6, 0xEE, 0xFF);
                SetRGBA(&colors[5], 0, 0, 0, 0xFF);
                SetRGBA(&colors[6], 0, 0, 0, 0xFF);
                SetRGBA(&colors[7], 0xE0, 0xE6, 0xEE, 0xFF);

                for (s32 k = 39; k >= 0; k--) {
                    CVector dir;
                    dir.x = -2.0f + 4.0f * RandFloat01();
                    dir.y = -2.0f + 4.0f * RandFloat01();
                    dir.z = 2.0f * RandFloat01();

                    s32 rot = (s32)((Mul64(GetRandomNumber(), 0x14) << 1) >> 32) + 10;
                    if ((GetRandomNumber() & 1) != 0) {
                        rot = -rot;
                    }

                    D_0050AA00++;
                    u8 frame = D_0050AA00 & 3;
                    f32 size = 0.9f * RandFloat01() + 0.1f;
                    CParticle_AddParticleColor(size, 0x40, &pos, &dir, NULL,
                                 &colors[D_0050AA00 & 7], rot, 0, frame, 0);
                }
            }

            if (elapsed - 0x28 < 0x29 && (elapsed & 1) != 0) {
                f32 rx = (f32)(s32)((GetRandomNumber() & 0x3F) - 0x20) * 0.2f;
                f32 ry = (f32)(elapsed - 0x28);
                f32 rz = (f32)(s32)((GetRandomNumber() & 0x3F) - 0x20) * 0.2f;
                CVector expPos;
                expPos.x = m_matrix.right.x * rx + m_matrix.up.x * ry +
                           m_matrix.at.x * rz + m_matrix.pos.x;
                expPos.y = m_matrix.right.y * rx + m_matrix.up.y * ry +
                           m_matrix.at.y * rz + m_matrix.pos.y;
                expPos.z = m_matrix.right.z * rx + m_matrix.up.z * ry +
                           m_matrix.at.z * rz + m_matrix.pos.z;
                CExplosion_AddExplosion(NULL, FindPlayerPed(), 6, &expPos, 0, 1, 1, 0);
            }

            if (elapsed == 0x3C) {
                m_bFlag21 = true;
            }
            if (elapsed == 0x52) {
                CCamera_SetFadeColour(&TheCamera, 0xFF, 0xFF, 0xFF);
                CCamera_Fade(0.0f, &TheCamera, 0);
                ProcessFade(&TheCamera);
                CCamera_Fade(1.0f, &TheCamera, 1);
                typedef void (*FlagFn)(CEntity*);
                reinterpret_cast<FlagFn*>(m_vtable)[0x54 / 4](this);
            }
        } else {
            if (elapsed == 0x14) {
                CVector pos;
                pos.x = m_matrix.pos.x;
                pos.y = m_matrix.pos.y;
                pos.z = m_matrix.pos.z;
                CExplosion_AddExplosion(NULL, FindPlayerPed(), 6, &pos, 0, 1, 1, 0);

                CRGBA colors[8];
                SetRGBA(&colors[0], 0, 0, 0, 0xFF);
                SetRGBA(&colors[1], 0xE0, 0xE6, 0xEE, 0xFF);
                SetRGBA(&colors[2], 0xE0, 0xE6, 0xEE, 0xFF);
                SetRGBA(&colors[3], 0, 0, 0, 0xFF);
                SetRGBA(&colors[4], 0xFC, 0x42, 0x42, 0xFF);
                SetRGBA(&colors[5], 0, 0, 0, 0xFF);
                SetRGBA(&colors[6], 0, 0, 0, 0xFF);
                SetRGBA(&colors[7], 0xFC, 0x42, 0x42, 0xFF);

                for (s32 k = 39; k >= 0; k--) {
                    CVector dir;
                    dir.x = -2.0f + 4.0f * RandFloat01();
                    dir.y = -2.0f + 4.0f * RandFloat01();
                    dir.z = 2.0f * RandFloat01();

                    s32 rot = (s32)((Mul64(GetRandomNumber(), 0x14) << 1) >> 32) + 10;
                    if ((GetRandomNumber() & 1) != 0) {
                        rot = -rot;
                    }

                    D_0050AA01++;
                    u8 frame = D_0050AA01 & 3;
                    f32 size = 0.9f * RandFloat01() + 0.1f;
                    CParticle_AddParticleColor(size, 0x40, &pos, &dir, NULL,
                                 &colors[D_0050AA01 & 7], rot, 0, frame, 0);
                }
            }

            if (elapsed - 0x28 < 0x15 && (elapsed & 1) != 0) {
                f32 rx = (f32)(s32)((GetRandomNumber() & 0x3F) - 0x20) * 0.1f;
                f32 ry = (f32)(elapsed - 0x28) * 0.3f;
                f32 rz = (f32)(s32)((GetRandomNumber() & 0x3F) - 0x20) * 0.1f;
                CVector expPos;
                expPos.x = m_matrix.right.x * rx + m_matrix.up.x * ry +
                           m_matrix.at.x * rz + m_matrix.pos.x;
                expPos.y = m_matrix.right.y * rx + m_matrix.up.y * ry +
                           m_matrix.at.y * rz + m_matrix.pos.y;
                expPos.z = m_matrix.right.z * rx + m_matrix.up.z * ry +
                           m_matrix.at.z * rz + m_matrix.pos.z;
                CExplosion_AddExplosion(NULL, FindPlayerPed(), 6, &expPos, 0, 1, 1, 0);
            }

            if (elapsed == 0x1E) {
                m_bFlag21 = true;
            }
            if (elapsed == 0x3E) {
                CCamera_SetFadeColour(&TheCamera, 200, 200, 200);
                CCamera_Fade(0.0f, &TheCamera, 0);
                ProcessFade(&TheCamera);
                CCamera_Fade(1.0f, &TheCamera, 1);
                typedef void (*FlagFn)(CEntity*);
                reinterpret_cast<FlagFn*>(m_vtable)[0x54 / 4](this);
            }
        }
    }

    s16 modelIdx = m_nModelIndex;
    if (modelIdx == MODEL_AIRTRAIN) {
        CPlaneManager* mgr = D_00486F64;
        s16 planeIdx = m_nPlaneId;
        f32 totalLen = mgr->m_fTotalLengthOfFlightPath;
        f32 d1 = mgr->m_aPlanePathPosition[planeIdx] - 30.0f;
        if (d1 < 0.0f) {
            d1 += totalLen;
        }

        f32 pitchOffset = 0.0f;
        f32 diffTakeoff = (d1 + 30.0f) - mgr->m_fTakeOffPoint;
        if (diffTakeoff <= 0.0f && diffTakeoff > -70.0f) {
            pitchOffset = 1.0f - diffTakeoff * (-1.0f / 70.0f);
        } else if (diffTakeoff >= 0.0f && diffTakeoff < 100.0f) {
            pitchOffset = 1.0f - diffTakeoff * 0.01f;
        }

        f32 diffLand = (d1 + 30.0f) - mgr->m_fLandingPoint;
        if (diffLand <= 0.0f && diffLand > -200.0f) {
            pitchOffset = 1.0f - diffLand * (-0.005f);
        } else if (diffLand >= 0.0f && diffLand < 70.0f) {
            pitchOffset = 1.0f - diffLand * (1.0f / 70.0f);
        }

        CPlanePathNode* nodes = mgr->m_pPathNodes;
        s32 numNodes = mgr->m_nNumPathNodes;
        s16 curNode = m_nCurPathNode;
        s32 nextNode = curNode + 1;
        f32 curDist = nodes[curNode].m_fDist;
        f32 nextDist = (nextNode < numNodes) ? nodes[nextNode].m_fDist : totalLen;
        while (d1 < curDist || nextDist < d1) {
            curNode = (s16)((curNode + 1) % numNodes);
            m_nCurPathNode = curNode;
            nextNode = curNode + 1;
            curDist = nodes[curNode].m_fDist;
            nextDist = (nextNode < numNodes) ? nodes[nextNode].m_fDist : totalLen;
        }

        bool bothOnGround = (nodes[curNode].m_bOnGround != 0 &&
                             nodes[nextNode].m_bOnGround != 0);
        f32 prevDist = mgr->m_aOldPlanePathPosition[planeIdx];
        f32 curPlaneDist = mgr->m_aPlanePathPosition[planeIdx];
        if (curPlaneDist >= mgr->m_fLandingPoint && prevDist < mgr->m_fLandingPoint) {
            DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, m_audioEntityId, 0x1E);
        }

        f32 segLen = nextDist - curDist;
        if (segLen < 0.0f) {
            segLen += totalLen;
        }
        f32 t1 = (d1 - curDist) / segLen;
        f32 omt1 = 1.0f - t1;
        f32 p1x = nodes[nextNode].m_vecPos.x * t1 + nodes[curNode].m_vecPos.x * omt1;
        f32 p1y = nodes[nextNode].m_vecPos.y * t1 + nodes[curNode].m_vecPos.y * omt1;
        f32 p1z = nodes[nextNode].m_vecPos.z * t1 + nodes[curNode].m_vecPos.z * omt1;

        f32 d2 = d1 + 60.0f;
        if (d2 > totalLen) {
            d2 -= totalLen;
        }
        s32 n2 = curNode;
        s32 next2 = n2 + 1;
        f32 cDist2 = curDist;
        f32 nDist2 = (next2 < numNodes) ? nodes[next2].m_fDist : totalLen;
        while (d2 < cDist2 || nDist2 < d2) {
            n2 = (n2 + 1) % numNodes;
            next2 = n2 + 1;
            cDist2 = nodes[n2].m_fDist;
            nDist2 = (next2 < numNodes) ? nodes[next2].m_fDist : totalLen;
        }
        f32 segLen2 = nDist2 - cDist2;
        if (segLen2 < 0.0f) {
            segLen2 += totalLen;
        }
        f32 t2 = (d2 - cDist2) / segLen2;
        f32 omt2 = 1.0f - t2;
        f32 p2x = nodes[next2].m_vecPos.x * t2 + nodes[n2].m_vecPos.x * omt2;
        f32 p2y = nodes[next2].m_vecPos.y * t2 + nodes[n2].m_vecPos.y * omt2;
        f32 p2z = nodes[next2].m_vecPos.z * t2 + nodes[n2].m_vecPos.z * omt2;

        f32 d3 = d2 + 60.0f;
        if (d3 > totalLen) {
            d3 -= totalLen;
        }
        s32 n3 = curNode;
        s32 next3 = n3 + 1;
        f32 cDist3 = curDist;
        f32 nDist3 = (next3 < numNodes) ? nodes[next3].m_fDist : totalLen;
        while (d3 < cDist3 || nDist3 < d3) {
            n3 = (n3 + 1) % numNodes;
            next3 = n3 + 1;
            cDist3 = nodes[n3].m_fDist;
            nDist3 = (next3 < numNodes) ? nodes[next3].m_fDist : totalLen;
        }
        f32 segLen3 = nDist3 - cDist3;
        if (segLen3 < 0.0f) {
            segLen3 += totalLen;
        }
        f32 t3 = (d3 - cDist3) / segLen3;
        f32 omt3 = 1.0f - t3;
        f32 p3x = nodes[next3].m_vecPos.x * t3 + nodes[n3].m_vecPos.x * omt3;
        f32 p3y = nodes[next3].m_vecPos.y * t3 + nodes[n3].m_vecPos.y * omt3;
        f32 p3z = nodes[next3].m_vecPos.z * t3 + nodes[n3].m_vecPos.z * omt3;

        m_matrix.pos.x = (p1x + p2x) * 0.5f;
        m_matrix.pos.y = (p1y + p2y) * 0.5f;
        m_matrix.pos.z = (p1z + p2z) * 0.5f + 4.3f;

        CVectorPad fwd(p2x - p1x, p2y - p1y, p2z - p1z);
        fwd.Normalise();
        if (pitchOffset != 0.0f) {
            fwd.z += pitchOffset * 0.4f;
            fwd.Normalise();
        }

        CVectorPad fwd2(p3x - p1x, p3y - p1y, p3z - p1z);
        fwd2.Normalise();

        CVectorPad right = CrossProduct(fwd, CVectorPad(0.0f, 0.0f, 1.0f));
        if (!bothOnGround) {
            right.z += CrossProduct(fwd, fwd2).z * 3.0f;
        }
        right.Normalise();

        CVectorPad up = CrossProduct(right, fwd);
        m_matrix.right.x = right.x;
        m_matrix.right.y = right.y;
        m_matrix.right.z = right.z;
        m_matrix.up.x = fwd.x;
        m_matrix.up.y = fwd.y;
        m_matrix.up.z = fwd.z;
        m_matrix.at.x = up.x;
        m_matrix.at.y = up.y;
        m_matrix.at.z = up.z;

        f32 speed = mgr->m_aPlanePathSpeed[planeIdx];
        f32 dt = 1.0f / 60.0f;
        FUN_00356288(fwd.x * speed * dt, fwd.y * speed * dt,
                     fwd.z * speed * dt, this);
        m_fSpeed = speed * dt;
        m_vecMoveSpeed.x = 0.0f;
        m_vecMoveSpeed.y = 0.0f;
        m_vecMoveSpeed.z = 0.0f;
        FUN_00347740(this);
        m_bFlag14 = false;
        m_bFlag15 = true;
        m_bFlag17 = false;

        f32 dx = p2x - TheCamera.m_matrix.pos.x;
        f32 dy = p2y - TheCamera.m_matrix.pos.y;
        m_isFarAway = (dx * dx + dy * dy >= 90000.0f) ? 1 : 0;
    } else if (m_isFarAway == 0 ||
               (((m_nRandomSeed + CTimer::GetFrameCounter()) & 7) == 0)) {
        CPlanePathNode* nodes = NULL;
        s32 numNodes = 0;
        f32 totalLen = 0.0f;
        f32 d1 = -10.0f;
        s16 curNode = m_nCurPathNode;
        while (d1 < nodes[curNode].m_fDist || totalLen < d1) {
            curNode = (s16)((curNode + 1) % numNodes);
            m_nCurPathNode = curNode;
        }
        s32 nextNode = curNode + 1;
        f32 segLen = nodes[nextNode].m_fDist - nodes[curNode].m_fDist;
        if (segLen < 0.0f) {
            segLen += totalLen;
        }
        f32 t1 = (d1 - nodes[curNode].m_fDist) / segLen;
        f32 omt1 = 1.0f - t1;
        f32 p1x = nodes[nextNode].m_vecPos.x * t1 + nodes[curNode].m_vecPos.x * omt1;
        f32 p1y = nodes[nextNode].m_vecPos.y * t1 + nodes[curNode].m_vecPos.y * omt1;
        f32 p1z = nodes[nextNode].m_vecPos.z * t1 + nodes[curNode].m_vecPos.z * omt1;

        f32 d2 = d1 + 20.0f;
        if (d2 > totalLen) {
            d2 -= totalLen;
        }
        s32 n2 = curNode;
        while (d2 < nodes[n2].m_fDist || totalLen < d2) {
            n2 = (n2 + 1) % numNodes;
        }
        s32 next2 = n2 + 1;
        f32 segLen2 = nodes[next2].m_fDist - nodes[n2].m_fDist;
        if (segLen2 < 0.0f) {
            segLen2 += totalLen;
        }
        f32 t2 = (d2 - nodes[n2].m_fDist) / segLen2;
        f32 omt2 = 1.0f - t2;
        f32 p2x = nodes[next2].m_vecPos.x * t2 + nodes[n2].m_vecPos.x * omt2;
        f32 p2y = nodes[next2].m_vecPos.y * t2 + nodes[n2].m_vecPos.y * omt2;
        f32 p2z = nodes[next2].m_vecPos.z * t2 + nodes[n2].m_vecPos.z * omt2;

        f32 d3 = d2 + 30.0f;
        if (d3 > totalLen) {
            d3 -= totalLen;
        }
        s32 n3 = curNode;
        while (d3 < nodes[n3].m_fDist || totalLen < d3) {
            n3 = (n3 + 1) % numNodes;
        }
        s32 next3 = n3 + 1;
        f32 segLen3 = nodes[next3].m_fDist - nodes[n3].m_fDist;
        if (segLen3 < 0.0f) {
            segLen3 += totalLen;
        }
        f32 t3 = (d3 - nodes[n3].m_fDist) / segLen3;
        f32 omt3 = 1.0f - t3;
        f32 p3x = nodes[next3].m_vecPos.x * t3 + nodes[n3].m_vecPos.x * omt3;
        f32 p3y = nodes[next3].m_vecPos.y * t3 + nodes[n3].m_vecPos.y * omt3;
        f32 p3z = nodes[next3].m_vecPos.z * t3 + nodes[n3].m_vecPos.z * omt3;

        m_matrix.pos.x = (p1x + p2x) * 0.5f;
        m_matrix.pos.y = (p1y + p2y) * 0.5f;
        m_matrix.pos.z = (p1z + p2z) * 0.5f + 1.0f;

        CVectorPad fwd(p2x - p1x, p2y - p1y, p2z - p1z);
        fwd.Normalise();

        CVectorPad fwd2(p3x - p1x, p3y - p1y, p3z - p1z);
        fwd2.Normalise();

        CVectorPad right(fwd.y, -fwd.x,
                         CrossProduct(fwd, fwd2).z * 3.0f);
        right.Normalise();

        CVectorPad up = CrossProduct(right, fwd);
        m_matrix.right.x = right.x;
        m_matrix.right.y = right.y;
        m_matrix.right.z = right.z;
        m_matrix.up.x = fwd.x;
        m_matrix.up.y = fwd.y;
        m_matrix.up.z = fwd.z;
        m_matrix.at.x = up.x;
        m_matrix.at.y = up.y;
        m_matrix.at.z = up.z;

        FUN_00356288(0.0f, 0.0f, 0.0f, this);
        m_fSpeed = 0.0f;
        m_vecMoveSpeed.x = 0.0f;
        m_vecMoveSpeed.y = 0.0f;
        m_vecMoveSpeed.z = 0.0f;
        FUN_00347740(this);
        m_bFlag14 = false;
        m_bFlag15 = true;
        m_bFlag17 = false;

        f32 dx = p2x - TheCamera.m_matrix.pos.x;
        f32 dy = p2y - TheCamera.m_matrix.pos.y;
        m_isFarAway = (dx * dx + dy * dy >= 90000.0f) ? 1 : 0;
    }

    m_bFlag15 = true;
    UpdateRW();
    UpdateRwFrame();

    CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(
        CModelInfo::GetModelInfo(modelIdx));
    if (m_isFarAway != 0) {
        RwObject* rwObj = m_pRwObject;
        if (rwObj != NULL && rwObj->type == 2) {
            typedef void (*DeleteRwObjectFn)(CEntity*);
            reinterpret_cast<DeleteRwObjectFn*>(m_vtable)[0x28 / 4](this);

            if (mi->m_planeLodId != -1) {
                CBaseModelInfo* lodMi = CModelInfo::GetModelInfo(mi->m_planeLodId);
                typedef RwObject* (*CreateInstanceFn)(CBaseModelInfo*);
                RwObject* newRw =
                    reinterpret_cast<CreateInstanceFn*>(lodMi->vtable)[0x14 / 4](lodMi);
                m_pRwObject = newRw;
                if (newRw != NULL) {
                    RwFrame* frame = reinterpret_cast<RwFrame*>(newRw->parent);
                    if (m_pMatrix != NULL && m_bOwnsMatrix) {
                        DestroyRwMatrix(m_pMatrix);
                    }
                    m_pMatrix = &frame->modelling;
                    m_bOwnsMatrix = false;
                    if (m_pMatrix != NULL) {
                        UpdateRW();
                    }
                }
            }
        }
    } else {
        if (CStreaming_HasModelLoaded(modelIdx) == 0) {
            CStreaming_RequestModel(modelIdx, 4, D_004AD6A0);
            return;
        }

        RwObject* rwObj = m_pRwObject;
        if (rwObj != NULL && rwObj->type == 1) {
            if (m_pMatrix != NULL && m_bOwnsMatrix) {
                DestroyRwMatrix(m_pMatrix);
            }
            m_pMatrix = NULL;
            if (rwObj != NULL) {
                if (rwObj->type == 1) {
                    RwFrame* frame = reinterpret_cast<RwFrame*>(rwObj->parent);
                    FUN_0039fae8(rwObj);
                    FUN_001b4a10(frame);
                }
                m_pRwObject = NULL;
            }
        }
        if (m_pRwObject == NULL) {
            s16 savedIdx = m_nModelIndex;
            m_nModelIndex = -1;
            FUN_003e6998(this, (u16)savedIdx);
        }
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/boat", FUN_0022d418);
#endif

INCLUDE_ASM("asm/nonmatchings/boat", func_0022F4A4);

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CPlaneEntity::TestRocketCollision(CVector* rocketPos) {
    CPool* pool = CPools::GetVehiclePool();
    for (s32 i = pool->GetSize() - 1; i >= 0; i--) {
        CPlaneEntity* plane = pool->GetSlot<CPlaneEntity>(i, 0x8C0);
        if (plane != NULL &&
            plane->m_nModelIndex != MODEL_AIRTRAIN &&
            plane->m_nModelIndex == MODEL_DEADDODO &&
            !plane->m_bHasBeenHit) {
            const CVectorPad& planePos = plane->m_matrix.pos;
            f32 dx = rocketPos->x - planePos.x;
            f32 dy = rocketPos->y - planePos.y;
            f32 dz = rocketPos->z - planePos.z;
            if (dx * dx + dy * dy + dz * dz < 25.0f) {
                plane->m_bHasBeenHit = 1;
                plane->m_nFrameWhenHit = CTimer::GetFrameCounter();
                CVectorPad planePosCopy = planePos;
                CWanted_RegisterCrime_Immediately(
                    gPlayers[PlayerInFocus].m_pPed->GetWanted(),
                    CRIME_DESTROYED_CESSNA,
                    &planePosCopy,
                    i + 0x7BF,
                    0);
                return 1;
            }
        }
    }
    return 0;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/boat", FUN_0022f4b8);
#endif

#ifdef NON_MATCHING
} // extern "C"
void SetEntityFlag32(CEntity* entity) __asm__("func_0022F648");
void SetEntityFlag32(CEntity* entity) {
    entity->m_nFlags |= (0x8000ULL << 17);
}
extern "C" {
#else
void func_0022F648(void* self) {
    *(u64*)((u8*)self + 0x48) |= (0x8000ULL << 17);
}
#endif

#ifdef NON_MATCHING
} // extern "C"
struct CEntityCallbackNode {
    void* m_pOwner;     // 0x00
    void* m_pUnk04;     // 0x04
    void* m_pArg3;      // 0x08
    void* m_pArg1;      // 0x0C
};

CEntityCallbackNode* InitCallbackNode(CEntityCallbackNode* node, void* arg1, void* arg2, void* arg3) __asm__("FUN_0022f660");
CEntityCallbackNode* InitCallbackNode(CEntityCallbackNode* node, void* arg1, void* arg2, void* arg3) {
    FUN_001ec3a8(node, arg1, arg2, arg3, 1);
    node->m_pArg1 = arg1;
    node->m_pArg3 = arg3;
    return node;
}
extern "C" {
#else
void* FUN_0022f660(void* self, void* a1, void* a2, void* a3) {
    FUN_001ec3a8(self, a1, a2, a3, 1);
    *(void**)((u8*)self + 0xC) = a1;
    *(void**)((u8*)self + 8) = a3;
    return self;
}
#endif

asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/boat", func_0022F6B0);

#ifdef NON_MATCHING
} // extern "C"
void DestroyCallbackNode(CEntityCallbackNode* node) __asm__("FUN_0022f6b8");
void DestroyCallbackNode(CEntityCallbackNode* node) {
    FUN_001a98f0(node);
    FUN_001a9930(node->m_pOwner, 0x40);
}
extern "C" {
#else
void FUN_0022f6b8(void** self) {
    FUN_001a98f0(self);
    FUN_001a9930(*self, 0x40);
}
#endif

#ifdef NON_MATCHING
} // extern "C"
void ResetCallbackNode(void* node) __asm__("FUN_0022f6e8");
void ResetCallbackNode(void* node) {
    FUN_001a9910(node);
}
extern "C" {
#else
void FUN_0022f6e8(void* self) {
    FUN_001a9910(self);
}
#endif
}
