#include "CBuilding.h"
#include "C2dEffect.h"
#include "CCamera.h"
#include "CClock.h"
#include "CCoronas.h"
#include "CModelInfo.h"
#include "CPointLights.h"
#include "CPool.h"
#include "CShadows.h"
#include "CTimeCycle.h"
#include "CTimer.h"
#include "CWeather.h"

inline void* operator new(u32, void* p) { return p; }

extern "C" {
    extern void* D_00490DD8;
    extern u8 D_006F26F0[];
    extern u8 D_006F2750[];
    extern const char D_004B7E10[];

    void FUN_003c26a0(void* self, s32 inChrg);
    void FUN_0018fa50(void* self, s32 a1);
    void FUN_0018f8f8(void* self);
    void FUN_00324950(void* dst, const char* name, void* obj, s32 size);
}

CBuilding::CBuilding() {
    m_vtable = &D_00490DD8;
    m_nFlags1_3 = 1;
    m_bFlag9 = 0;
    m_bFlag9 = 1;
}

extern "C" void FUN_0032e5d8(CBuilding* self, s32 inChrg) {
    self->m_vtable = &D_00490DD8;
    FUN_003c26a0(self, 0);
    if (inChrg & 1) {
        CBuilding::operator delete(self);
    }
}

asm(".align 3");
INCLUDE_ASM("asm/nonmatchings/building", func_0032E630);

void CBuilding::operator delete(void* ptr) {
    DeleteBuildingPoolSlot(CPools::GetBuildingPool(), ptr);
}

void CBuilding::ReplaceWithNewModel(s32 modelIndex) {
    m_nModelIndex = modelIndex;
    m_n58 = modelIndex;
    m_bFlag9 = 0;
    m_bFlag9 = 1;
    FUN_0018fa50(this, 2);
    FUN_0018f8f8(this);
}

bool IsBuildingPointerValid(CBuilding* pBuilding) {
    if (!pBuilding) {
        return false;
    }
    if (pBuilding->GetIsATreadable()) {
        s32 idx = GetTreadablePoolIndex(CPools::GetTreadablePool(), pBuilding);
        return idx >= 0 && idx <= CPools::GetTreadablePool()->GetSize();
    } else {
        s32 idx = GetBuildingPoolIndex(CPools::GetBuildingPool(), pBuilding);
        return idx >= 0 && idx <= CPools::GetBuildingPool()->GetSize();
    }
}

#ifdef NON_MATCHING
static inline CVectorPad operator-(const CVectorPad& a, const CVectorPad& b) {
    return CVectorPad(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline f32 DotProduct(const CVectorPad& a, const CVectorPad& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline void EvaluateFlicker(u32 seed, u32 shift, bool& lightOn, bool& lightFlickering) {
    u32 timeMs = CTimer::GetTimeInMilliseconds();
    if ((timeMs ^ (seed << shift)) & 0x60) {
        lightOn = true;
    } else {
        lightFlickering = true;
    }
    if (((timeMs >> 11) ^ seed) & 3) {
        lightOn = true;
    }
}

static inline void EvaluateLightState(const C2dEffect* effect, u32 randomSeed, s32 effectIndex, bool& lightOn, bool& lightFlickering) {
    bool isNight = (CClock::GetHours() > 18 || CClock::GetHours() < 7);
    u32 timeMs = CTimer::GetTimeInMilliseconds();

    switch (effect->light.lightType) {
    case LIGHT_ON:
        lightOn = true;
        break;
    case LIGHT_ON_NIGHT:
        if (isNight) {
            lightOn = true;
        }
        break;
    case LIGHT_FLICKER:
        EvaluateFlicker(randomSeed, 0, lightOn, lightFlickering);
        break;
    case LIGHT_FLICKER_NIGHT:
        if (isNight || CWeather::WetRoads > 0.5f) {
            EvaluateFlicker(randomSeed, 0, lightOn, lightFlickering);
        }
        break;
    case LIGHT_FLASH1:
        lightOn = ((timeMs + effectIndex * 0x80) & 0x200) != 0;
        break;
    case LIGHT_FLASH1_NIGHT:
        if (isNight) {
            lightOn = ((timeMs + effectIndex * 0x80) & 0x200) != 0;
        }
        break;
    case LIGHT_FLASH2:
        lightOn = ((timeMs + effectIndex * 0x100) & 0x400) != 0;
        break;
    case LIGHT_FLASH2_NIGHT:
        if (isNight) {
            lightOn = ((timeMs + effectIndex * 0x100) & 0x400) != 0;
        }
        break;
    case LIGHT_FLASH3:
        lightOn = ((timeMs + effectIndex * 0x200) & 0x800) != 0;
        break;
    case LIGHT_FLASH3_NIGHT:
        if (isNight) {
            lightOn = ((timeMs + effectIndex * 0x200) & 0x800) != 0;
        }
        break;
    case LIGHT_RANDOM_FLICKER:
        if (randomSeed > 16) {
            lightOn = true;
        } else {
            EvaluateFlicker(randomSeed, 3, lightOn, lightFlickering);
        }
        break;
    case LIGHT_RANDOM_FLICKER_NIGHT:
        if (isNight) {
            if (randomSeed > 16) {
                lightOn = true;
            } else {
                EvaluateFlicker(randomSeed, 3, lightOn, lightFlickering);
            }
        }
        break;
    }
}

static inline void ProcessSunGlareEffect(const CEntity* entity, const C2dEffect* effect, s32 effectIndex) {
    CVectorPad pos = entity->GetMatrix() * effect->pos;
    CVectorPad glareDir = pos - entity->GetPosition();
    glareDir.Normalise();

    CVectorPad camDir = TheCamera.GetPosition() - pos;
    f32 camDist = camDir.Magnitude();
    camDir *= (2.0f / camDist);

    glareDir += camDir;
    glareDir.Normalise();

    f32 camAngle = -DotProduct(glareDir, gTimeCycle->GetSunDirection());
    if (camAngle > 0.0f) {
        pos += camDir;
        f32 intensity = CVectorSqrt(camAngle) * CWeather::SunGlare;
        CCoronas::RegisterCorona(
            (u32)entity + 33 + effectIndex,
            (s32)(intensity * (f32)(gTimeCycle->GetSunCoreRed() + 2 * 255) * (1.0f / 3.0f)) & 0xFF,
            (s32)(intensity * (f32)(gTimeCycle->GetSunCoreGreen() + 2 * 255) * (1.0f / 3.0f)) & 0xFF,
            (s32)(intensity * (f32)(gTimeCycle->GetSunCoreBlue() + 2 * 255) * (1.0f / 3.0f)) & 0xFF,
            255, pos,
            0.5f * CWeather::SunGlare * CVectorSqrt(camDist),
            120.0f, CCoronas::TYPE_STAR, CCoronas::FLARE_NONE,
            CCoronas::REFLECTION_OFF, CCoronas::LOSCHECK_OFF,
            CCoronas::STREAK_OFF, 0.0f, 0, 1.5f, NULL
        );
    }
}

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CEntity::ProcessLightsForEntity(void) {
    if (m_bRenderDamaged || !m_bIsVisible || GetUp().z < 0.96f) {
        return;
    }

    CBaseModelInfo* modelInfo = CModelInfo::GetModelInfo(m_nModelIndex);
    s32 numEffects = modelInfo->GetNum2dEffects();

    for (s32 i = 0; i < numEffects; i++) {
        C2dEffect* effect = modelInfo->Get2dEffect(i);

        if (effect->type != EFFECT_LIGHT) {
            if (effect->type == EFFECT_SUNGLARE && CWeather::SunGlare >= 0.0f) {
                ProcessSunGlareEffect(this, effect, i);
            }
            continue;
        }

        CVectorPad worldPos = GetMatrix() * effect->pos;
        bool lightOn = false;
        bool lightFlickering = false;
        EvaluateLightState(effect, m_nRandomSeed, i, lightOn, lightFlickering);

        if (effect->light.flags & LIGHTFLAG_HIDE_OBJECT) {
            m_bDoNotRender = !lightOn;
            return;
        }

        if (lightOn) {
            CCoronas::RegisterCorona(
                (u32)this + i, effect->col.r, effect->col.g, effect->col.b, 255,
                worldPos, effect->light.size, effect->light.dist,
                effect->light.corona, effect->light.flareType, effect->light.roadReflection,
                effect->light.flags & LIGHTFLAG_LOSCHECK, CCoronas::STREAK_OFF, 0.0f,
                !!(effect->light.flags & LIGHTFLAG_LONG_DIST), 1.5f, NULL
            );
        } else if (lightFlickering) {
            CCoronas::RegisterCorona(
                (u32)this + i, 0, 0, 0, 255,
                worldPos, effect->light.size, effect->light.dist,
                effect->light.corona, effect->light.flareType, effect->light.roadReflection,
                effect->light.flags & LIGHTFLAG_LOSCHECK, CCoronas::STREAK_OFF, 0.0f,
                !!(effect->light.flags & LIGHTFLAG_LONG_DIST), 1.5f, NULL
            );
        }

        bool processedFog = false;
        CVectorPad zeroDir(0.0f, 0.0f, 0.0f);
        if (effect->light.range != 0.0f && lightOn) {
            if (effect->col.r == 0 && effect->col.g == 0 && effect->col.b == 0) {
                CPointLights::AddLight(
                    CPointLights::LIGHT_POINT, worldPos, zeroDir,
                    effect->light.range, 0.0f, 0.0f, 0.0f,
                    CPointLights::FOG_NONE, true
                );
            } else {
                f32 brightness = gTimeCycle->GetSpriteBrightness();
                CPointLights::AddLight(
                    CPointLights::LIGHT_POINT, worldPos, zeroDir,
                    effect->light.range,
                    (f32)effect->col.r * brightness * (1.0f / 256.0f),
                    (f32)effect->col.g * brightness * (1.0f / 256.0f),
                    (f32)effect->col.b * brightness * (1.0f / 256.0f),
                    (effect->light.flags & LIGHTFLAG_FOG) >> 1, true
                );
                processedFog = true;
            }
        }

        if (!processedFog) {
            if (effect->light.flags & LIGHTFLAG_FOG_ALWAYS) {
                CPointLights::AddLight(
                    CPointLights::LIGHT_FOGONLY_ALWAYS, worldPos, zeroDir,
                    0.0f,
                    (f32)effect->col.r * (1.0f / 256.0f),
                    (f32)effect->col.g * (1.0f / 256.0f),
                    (f32)effect->col.b * (1.0f / 256.0f),
                    CPointLights::FOG_ALWAYS, true
                );
            } else if ((effect->light.flags & LIGHTFLAG_FOG_NORMAL) && lightOn && effect->light.range == 0.0f) {
                CPointLights::AddLight(
                    CPointLights::LIGHT_FOGONLY, worldPos, zeroDir,
                    0.0f,
                    (f32)effect->col.r * (1.0f / 256.0f),
                    (f32)effect->col.g * (1.0f / 256.0f),
                    (f32)effect->col.b * (1.0f / 256.0f),
                    CPointLights::FOG_NORMAL, true
                );
            }
        }

        if (effect->light.shadowSize != 0.0f) {
            if (lightOn) {
                f32 scale = (f32)effect->light.shadowIntensity * 6.3f;
                f32 r = (f32)effect->col.r * scale * (1.0f / 256.0f);
                f32 g = (f32)effect->col.g * scale * (1.0f / 256.0f);
                f32 b = (f32)effect->col.b * scale * (1.0f / 256.0f);
                if (r >= 255.0f) r = 255.0f;
                if (g >= 255.0f) g = 255.0f;
                if (b >= 255.0f) b = 255.0f;
                CShadows::StoreStaticShadow(
                    (u32)this + i, SHADOWTYPE_ADDITIVE, effect->light.shadow, &worldPos,
                    effect->light.shadowSize, 0.0f, 0.0f, -effect->light.shadowSize,
                    128, (u8)(s32)r, (u8)(s32)g, (u8)(s32)b,
                    15.0f, 1.0f, 40.0f, 0.0f, 0, 0.0f, 0.0f
                );
            } else if (lightFlickering) {
                CShadows::StoreStaticShadow(
                    (u32)this + i, SHADOWTYPE_ADDITIVE, effect->light.shadow, &worldPos,
                    effect->light.shadowSize, 0.0f, 0.0f, -effect->light.shadowSize,
                    0, 0, 0, 0,
                    15.0f, 1.0f, 40.0f, 0.0f, 0, 0.0f, 0.0f
                );
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/building", FUN_0032e750);
#endif

extern "C" void FUN_0032f4b0(s32 a0, u32 a1) {
    if (a1 == 0xFFFF && a0 != 0) {
        new (D_006F26F0) CBuilding();
        FUN_00324950(D_006F2750, D_004B7E10, D_006F26F0, 0x60);
    }
}

void CBuilding::StaticInitThunk(void) {
    FUN_0032f4b0(1, 0xFFFF);
}
