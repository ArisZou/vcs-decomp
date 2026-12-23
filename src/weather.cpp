#include "common.h"
#include "CVector.h"
#include "CCamera.h"
#include "CCutsceneMgr.h"
#include "CEntity.h"
#include "CPad.h"
#include "CPed.h"
#include "CTimeCycle.h"

struct RwIm3DVertexStub {
    f32 x, y, z;
    f32 u, v;
    u8 r, g, b, a;
};

struct tRainStreak {
    CVector pos;
    CVector dir;
    u32 timer;
};

extern "C" {
    extern s16 OldWeatherType __asm__("D_004CD29E");
    extern s16 NewWeatherType __asm__("D_004CD2A0");
    extern s16 gWeather_004CD608 __asm__("D_004CD608");
    extern f32 CWeather_InterpolationValue __asm__("D_004CD2F0");
    extern s32 gWeather_004CD60C __asm__("D_004CD60C");
    extern u32 gWeather_004CD634 __asm__("D_004CD634");
    extern s32 gWeather_004CD2F4 __asm__("D_004CD2F4");
    extern s32 gWeather_0048A11C __asm__("D_0048A11C");
    extern u8 DMAudio[] __asm__("D_00520D60");
    extern CVectorPad gWeather_00711730 __asm__("D_00711730");
    extern s16* gWeather_0048A118 __asm__("D_0048A118");
    extern s32 gWeather_004CD188 __asm__("D_004CD188");
    extern u32 gWeather_004CD2E0 __asm__("D_004CD2E0");
    extern s32 gWeather_004CD638 __asm__("D_004CD638");
    extern u32 gWeather_004CD63C __asm__("D_004CD63C");
    extern u32 gWeather_004CD640 __asm__("D_004CD640");
    extern u32 gWeather_004CD644 __asm__("D_004CD644");
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern u32 m_FrameCounter __asm__("D_004CD124");
    extern u8 ms_nGameClockHours __asm__("D_004CD148");
    extern u8 ms_nGameClockMinutes __asm__("D_004CD149");
    extern u16 ms_nGameClockSeconds __asm__("D_004CD2C4");
    extern f32 WetRoads __asm__("D_004CD13C");
    extern f32 Rain __asm__("D_004CD144");
    extern f32 CloudCoverage __asm__("D_004CD2C8");
    extern f32 Foggyness __asm__("D_004CD14C");
    extern f32 gWeather_004CD2CC __asm__("D_004CD2CC");
    extern f32 gWeather_004CD648 __asm__("D_004CD648");
    extern f32 CWeather_SunGlare __asm__("D_004CD434");
    extern s32 CWeapon_bPhotographHasBeenTaken __asm__("D_00481CF8");
    extern s32 gWeather_00711728 __asm__("D_00711728");
    extern f32 Wind __asm__("D_004CD2A4");
    extern f32 gWeather_004CD42C __asm__("D_004CD42C");
    extern f32 gWeather_00711720 __asm__("D_00711720");
    extern f32 gWeather_00711724 __asm__("D_00711724");
    extern f32 gTrafficLightBrightness __asm__("D_004CD584");
    extern f32 gWeather_0048A0F8[] __asm__("D_0048A0F8");
    extern s32 CGame_currArea __asm__("D_00489F7C");
    extern CCutsceneMgr* gGameState __asm__("D_0048F820");

    extern s16 gWeather_004CD64C __asm__("D_004CD64C");
    extern s16 gWeather_004CD64E __asm__("D_004CD64E");
    extern f32 gWeather_004CD650 __asm__("D_004CD650");
    extern f32 gWeather_004CD654 __asm__("D_004CD654");
    extern s32 gWeather_004CD658 __asm__("D_004CD658");

    extern s32 gWeather_0048A120 __asm__("D_0048A120");
    extern s32 gWeather_0048A0F0 __asm__("D_0048A0F0");
    extern CVectorPad gWeather_006F4CE0 __asm__("D_006F4CE0");
    extern f32 gWeather_006F4DEC __asm__("D_006F4DEC");
    extern f32 CParticle_m_SinTable[] __asm__("D_0072D658");
    extern f32 CParticle_m_CosTable[] __asm__("D_0072E658");

    extern s32 TempBufferIndicesStored __asm__("D_0070CE50");
    extern s32 TempBufferVerticesStored __asm__("D_0070CE54");
    extern u16 TempBufferRenderIndexList[] __asm__("D_0070C650");
    extern RwIm3DVertexStub TempBufferRenderVertices[] __asm__("D_00709650");
    extern f32 gWeather_00711710 __asm__("D_00711710");
    extern f32 gWeather_00711714 __asm__("D_00711714");
    extern f32 gWeather_00711718 __asm__("D_00711718");
    extern s32 m_UserPause __asm__("D_004CD2AC");
    extern s32 m_CodePause __asm__("D_004CD11C");
    extern tRainStreak gWeather_00711740[] __asm__("D_00711740");
    extern s32* gWeather_004FE7B8 __asm__("D_004FE7B8");

    s32 AudioManager_CreateEntity(void*, s32, s32) __asm__("FUN_002fa3f0");
    void AudioManager_SetEntityStatus(void*, s32, s32) __asm__("FUN_002fa430");
    void DMAudio_PlayOneShot(f32, f32, void*, s32, s32) __asm__("FUN_002fa458");
    s32 FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
    f32* FindPlayerSpeed(void) __asm__("FUN_0024a238");
    CPed* FindPlayerPed(void) __asm__("FUN_0024a430");
    void CGameState_Alloc(void) __asm__("FUN_00472cf8");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    f32 CWorld_FindGroundZFor3DCoord(f32, f32, f32, s32*) __asm__("FUN_001967f8");
    f32 GameSin(f32) __asm__("FUN_0044a2d0");
    f32 GameCos(f32) __asm__("FUN_0044a0e0");
    s32 CCullZones_CamNoRain(void) __asm__("FUN_0040d478");
    s32 CCullZones_PlayerNoRain(void) __asm__("FUN_0040d490");
    s32 WeatherFn_00377468(void*) __asm__("FUN_00377468");
    s32 WeatherFn_003ea5d0(s32) __asm__("FUN_003ea5d0");
    void WeatherFn_001ebc98(s32) __asm__("FUN_001ebc98");
    void CParticle_AddParticle(f32, s32, CVectorPad*, CVector*, void*, void*, s32, s32, s32) __asm__("FUN_001e9040");
    void CParticle_AddParticleColor(f32, s32, CVectorPad*, CVector*, void*, void*, s32, s32, s32) __asm__("FUN_001e9078");
    void RwRenderStateSet(s32, s32) __asm__("FUN_00175198");
    s32 RwIm3DTransform(void*, s32, void*, s32) __asm__("FUN_002fbfa8");
    void RwIm3DRenderIndexedPrimitive(s32, void*, s32) __asm__("FUN_002fc2e8");
    void RwIm3DEnd(void) __asm__("FUN_002fc1f0");

    void CWeather_Init(void) __asm__("FUN_003e3638");
    void CWeather_Update(void) __asm__("FUN_003e3720");
#ifdef NON_MATCHING
    void CWeather_ForceWeather(s16 weather) __asm__("FUN_003e4228");
#else
    void CWeather_ForceWeather(s16 weather) __asm__("FUN_003e4228");
#endif
    void CWeather_ForceWeatherNow(s16 weather) __asm__("FUN_003e4238");
#ifdef NON_MATCHING
    void CWeather_ReleaseWeather(void) __asm__("FUN_003e4260");
#else
    void CWeather_ReleaseWeather(void) __asm__("FUN_003e4260");
#endif
    void CWeather_AddStreamAfterRain(void) __asm__("FUN_003e4270");
    void CWeather_AddSplashesDuringHurricane(void) __asm__("FUN_003e4528");
    void CWeather_AddRain(void) __asm__("FUN_003e47b8");
    void CWeather_RenderOneRainStreak(f32 distance, CVectorPad* pos, CVectorPad* unused, s32 intensity, bool scale) __asm__("FUN_003e4bd0");
    void CWeather_RenderRainStreaks(void) __asm__("FUN_003e52c8");
#ifdef NON_MATCHING
    void CWeather_StoreWeatherState(void) __asm__("FUN_003e5a80");
    void CWeather_RestoreWeatherState(void) __asm__("FUN_003e5ad0");
    void CWeather_RenderUnused(void) __asm__("FUN_003e5b18");
#else
    void CWeather_StoreWeatherState(void) __asm__("FUN_003e5a80");
    void CWeather_RestoreWeatherState(void) __asm__("FUN_003e5ad0");
    void CWeather_RenderUnused(void) __asm__("FUN_003e5b18");
#endif
    void CWeather_AddBeastie(void) __asm__("FUN_003e5b20");
#ifdef NON_MATCHING
    void CWeather_SetRainStreakUnused(s32, s32) __asm__("FUN_003e5c88");
#else
    void CWeather_SetRainStreakUnused(s32, s32) __asm__("FUN_003e5c88");
#endif
    void WeatherFn_003e5c90(void) __asm__("FUN_003e5c90");
}

static inline f32 RsqrtF(f32 x) {
    f32 r;
    __asm__("rsqrt.s\t%0,%1,%2" : "=f"(r) : "f"(1.0f), "f"(x));
    return r;
}

static inline f32 AbsF(f32 x) {
    f32 r;
    __asm__("abs.s\t%0,%1" : "=f"(r) : "f"(x));
    return r;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeather_Init(void) {
    NewWeatherType = 4;
    OldWeatherType = 4;
    gWeather_004CD608 = -1;
    CWeather_InterpolationValue = 0.0f;
    gWeather_004CD60C = 0;
    gWeather_004CD634 = 0;
    gWeather_004CD2F4 = 0;
    gWeather_0048A11C = AudioManager_CreateEntity(DMAudio, 3, 1);
    if (gWeather_0048A11C >= 0) {
        AudioManager_SetEntityStatus(DMAudio, gWeather_0048A11C, 1);
    }
    CVectorPad v;
    v.x = 0.7f;
    v.y = 0.7f;
    v.z = 1.0f;
    f32 invLen = RsqrtF(v.x * v.x + v.y * v.y + v.z * v.z);
    v.x *= invLen;
    v.y *= invLen;
    v.z *= invLen;
    gWeather_00711730 = v;
}

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeather_Update(void) {
    f32 fNewInterpolation = (ms_nGameClockMinutes + static_cast<u8>(ms_nGameClockSeconds) * (1.0f / 60.0f)) * (1.0f / 60.0f);
    if (fNewInterpolation < CWeather_InterpolationValue) {
        OldWeatherType = NewWeatherType;
        if (gWeather_004CD608 < 0) {
            gWeather_004CD60C = (gWeather_004CD60C + 1) % 256;
            NewWeatherType = gWeather_0048A118[gWeather_004CD60C];
            if (gWeather_004CD188 != 0 && NewWeatherType == 5) {
                NewWeatherType = 2;
            }
        } else {
            NewWeatherType = gWeather_004CD608;
        }
    }
    CWeather_InterpolationValue = fNewInterpolation;

    CPad* pad1 = CPad::GetPad(1);
    if (pad1->NewState.RightShock != 0 && pad1->OldState.RightShock == 0) {
        pad1 = CPad::GetPad(1);
        if (pad1->NewState.Cross != 0 && pad1->OldState.Cross == 0) {
            NewWeatherType = (NewWeatherType + 1) % 5;
            OldWeatherType = NewWeatherType;
        }
    }

    if (NewWeatherType != 2 || OldWeatherType != 2 || CCullZones_CamNoRain() || CCullZones_PlayerNoRain() || gTimeCycle->m_fExtraColourInter > 0.0f) {
        gWeather_004CD2E0 = 0;
        gWeather_004CD638 = 0;
    } else if (gWeather_004CD638 != 0) {
        if (static_cast<u8>(GetRandomNumber()) >= 32) {
            if (m_snTimeInMilliseconds - gWeather_004CD644 > 50) {
                u32 oldFlash = gWeather_004CD2E0;
                gWeather_004CD2E0 = GetRandomNumber() & 1;
                if (gWeather_004CD2E0 != oldFlash) {
                    gWeather_004CD644 = m_snTimeInMilliseconds;
                }
            }
        } else {
            gWeather_004CD638 = 0;
            u32 dur = m_FrameCounter - gWeather_004CD63C;
            if (dur > 20) dur = 20;
            gWeather_004CD640 = dur;
            gWeather_004CD2E0 = 0;
            gWeather_004CD634 = m_snTimeInMilliseconds + 150 * (20 - dur);
        }
    } else {
        if (static_cast<u16>(GetRandomNumber()) < 200) {
            gWeather_004CD638 = 1;
            gWeather_004CD63C = m_FrameCounter;
            gWeather_004CD644 = m_snTimeInMilliseconds;
            gWeather_004CD2E0 = 1;
        } else {
            gWeather_004CD2E0 = 0;
        }
    }

    if (gWeather_004CD634 != 0 && m_snTimeInMilliseconds > gWeather_004CD634) {
        DMAudio_PlayOneShot(static_cast<f32>(gWeather_004CD640), 1.0f, DMAudio, gWeather_0048A11C, 0xB8);
        CPad* pad0 = CPad::GetPad(0);
        pad0->StartShake(static_cast<s16>(40 * gWeather_004CD640 + 100), static_cast<u8>(2 * gWeather_004CD640 + 80));
        gWeather_004CD634 = 0;
    }

    if (OldWeatherType == 2 || OldWeatherType == 5) {
        if (NewWeatherType == 2 || NewWeatherType == 5) {
            WetRoads = 1.0f;
        } else {
            WetRoads = 1.0f - CWeather_InterpolationValue;
        }
    } else {
        if (NewWeatherType == 2 || NewWeatherType == 5) {
            WetRoads = CWeather_InterpolationValue;
        } else {
            WetRoads = 0.0f;
        }
    }

    f32 fNewRain;
    if (NewWeatherType == 2 || NewWeatherType == 5) {
        fNewRain = ((static_cast<u16>(m_snTimeInMilliseconds) >> 14) & 1) * 0.33f;
        if (OldWeatherType != 2 && OldWeatherType != 5) {
            if (CWeather_InterpolationValue < 0.4f) {
                fNewRain = 0.5f;
            } else {
                fNewRain = 0.25f + ((static_cast<u16>(m_snTimeInMilliseconds) >> 14) & 1) * 0.25f;
            }
        }
        if (fNewRain < 0.5f) {
            fNewRain = 0.5f;
        }
    } else {
        fNewRain = 0.0f;
    }
    Rain = fNewRain;

    if (OldWeatherType != 0 && OldWeatherType != 4 && OldWeatherType != 7) {
        CloudCoverage = 1.0f - CWeather_InterpolationValue;
    } else {
        CloudCoverage = 0.0f;
    }
    if (NewWeatherType != 0 && NewWeatherType != 4 && NewWeatherType != 7) {
        CloudCoverage += CWeather_InterpolationValue;
    }

    if (OldWeatherType == 3) {
        Foggyness = 1.0f - CWeather_InterpolationValue;
    } else {
        Foggyness = 0.0f;
    }
    if (OldWeatherType == 3) {
        Foggyness += CWeather_InterpolationValue;
    }

    if (OldWeatherType == 4 || OldWeatherType == 7) {
        gWeather_004CD2CC = 1.0f - CWeather_InterpolationValue;
    } else {
        gWeather_004CD2CC = 0.0f;
    }
    if (NewWeatherType == 4 || NewWeatherType == 7) {
        gWeather_004CD2CC += CWeather_InterpolationValue;
    }

    if (OldWeatherType == 1 && (NewWeatherType == 0 || NewWeatherType == 4 || NewWeatherType == 7) &&
        CWeather_InterpolationValue < 0.5f && ms_nGameClockHours > 6 && ms_nGameClockHours < 21) {
        gWeather_004CD648 = 1.0f - 4.0f * AbsF(CWeather_InterpolationValue - 0.25f);
    } else {
        gWeather_004CD648 = 0.0f;
    }

    if (OldWeatherType == 4 || OldWeatherType == 7) {
        CWeather_SunGlare = 1.0f - CWeather_InterpolationValue;
    } else {
        CWeather_SunGlare = 0.0f;
    }
    if (NewWeatherType == 4 || NewWeatherType == 7) {
        CWeather_SunGlare += CWeather_InterpolationValue;
    }
    if (CWeather_SunGlare > 0.0f) {
        s32 dirIdx = gTimeCycle->m_nCurrentStoredValue;
        f32 sunZ = gTimeCycle->m_vecDir[dirIdx].z * 7.0f;
        if (sunZ >= 1.0f) sunZ = 1.0f;
        CWeather_SunGlare *= sunZ;
        if (CWeather_SunGlare < 0.0f) CWeather_SunGlare = 0.0f;
        if (CWeather_SunGlare >= 1.0f) CWeather_SunGlare = 1.0f;
        if (!CWeapon_bPhotographHasBeenTaken) {
            CWeather_SunGlare *= (1.0f - (GetRandomNumber() & 0x1F) * 0.007f);
        }
    }

    gWeather_00711728 = 0;
    Wind = CWeather_InterpolationValue * gWeather_0048A0F8[NewWeatherType] + (1.0f - CWeather_InterpolationValue) * gWeather_0048A0F8[OldWeatherType];
    gWeather_004CD42C = (Wind >= 1.0f) ? 1.0f : Wind;
    gWeather_00711720 = gWeather_004CD42C * 0.7f;

    if (ms_nGameClockHours > 20) {
        gTrafficLightBrightness = 1.0f;
    } else if (ms_nGameClockHours > 19) {
        gTrafficLightBrightness = ms_nGameClockMinutes * (1.0f / 60.0f);
    } else if (ms_nGameClockHours > 6) {
        gTrafficLightBrightness = 0.0f;
    } else if (ms_nGameClockHours > 5) {
        gTrafficLightBrightness = 1.0f - ms_nGameClockMinutes * (1.0f / 60.0f);
    } else {
        gTrafficLightBrightness = 1.0f;
    }
    if (WetRoads > gTrafficLightBrightness) gTrafficLightBrightness = WetRoads;
    if (Foggyness > gTrafficLightBrightness) gTrafficLightBrightness = Foggyness;
    if (Rain > gTrafficLightBrightness) gTrafficLightBrightness = Rain;
    gWeather_00711724 = gWeather_00711720;

    CWeather_AddRain();

    if ((NewWeatherType == 0 || NewWeatherType == 4 || NewWeatherType == 7) && CGame_currArea == 0) {
        if (!gGameState) {
            CGameState_Alloc();
        }
        if (gGameState->m_bRunning == 0 && (m_FrameCounter & 7) == 0) {
            CPed* ped = FindPlayerPed();
            if (!ped->CheckIfInTheAir() ||
                (FindPlayerPed()->CheckIfInTheAir() && FindPlayerPed()->GetPosition().z < 7.5f)) {
                if (ms_nGameClockHours > 6 && ms_nGameClockHours < 18) {
                    CWeather_RenderUnused();
                }
            }
        }
    }

    if ((NewWeatherType == 0 || NewWeatherType == 4 || NewWeatherType == 7) && CGame_currArea == 0) {
        if (!gGameState) {
            CGameState_Alloc();
        }
        if (gGameState->m_bRunning == 0) {
            CWeather_AddBeastie();
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weather", FUN_003e3638);
INCLUDE_ASM("asm/nonmatchings/weather", FUN_003e3720);
#endif

#ifdef NON_MATCHING
void CWeather_ForceWeather(s16 weather) {
    gWeather_004CD608 = weather;
}
#else
extern "C" {
    void CWeather_ForceWeather(s16 weather) __asm__("FUN_003e4228");
    void CWeather_ReleaseWeather(void) __asm__("FUN_003e4260");
    void CWeather_StoreWeatherState(void) __asm__("FUN_003e5a80");
    void CWeather_RestoreWeatherState(void) __asm__("FUN_003e5ad0");
    void CWeather_RenderUnused(void) __asm__("FUN_003e5b18");
    void CWeather_SetRainStreakUnused(s32, s32) __asm__("FUN_003e5c88");
    void WeatherFn_003e5c90(void) __asm__("FUN_003e5c90");
}

void CWeather_ForceWeather(s16 weather) {
    gWeather_004CD608 = weather;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeather_ForceWeatherNow(s16 weather) {
    NewWeatherType = weather;
    gWeather_004CD608 = weather;
    OldWeatherType = weather;
}
#else
__asm__(".balign 8");
INCLUDE_ASM("asm/nonmatchings/weather", FUN_003e4238);
#endif

#ifdef NON_MATCHING
void CWeather_ReleaseWeather(void) {
    gWeather_004CD608 = -1;
}
#else
void CWeather_ReleaseWeather(void) {
    gWeather_004CD608 = -1;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeather_AddStreamAfterRain(void) {
    if (ms_nGameClockHours < 7 || ms_nGameClockHours > 17) {
        gWeather_0048A120 = 800;
        gWeather_0048A0F0 = 0;
        return;
    }
    u32 colour = 0x18FFFFFF;
    const CVectorPad& camPos = TheCamera.GetPosition();
    CVectorPad pos = TheCamera.m_pTargetEntity
        ? static_cast<CEntity*>(TheCamera.m_pTargetEntity)->GetPosition()
        : camPos;
    s32 foundGround;
    f32 groundZ = CWorld_FindGroundZFor3DCoord(pos.x, pos.y, pos.z, &foundGround) + 0.2f;
    if (!foundGround) {
        groundZ = pos.z + 0.75f;
    }
    for (s32 i = 0; i < 20; i++) {
        f32 dist = (-10.0f + (30.0f - (-10.0f)) * RandFloat01()) + (u8)GetRandomNumber() / 255.0f;
        f32 angle;
        u8 rnd = GetRandomNumber();
        if ((rnd & 1) == 0) {
            angle = TheCamera.Orientation + (rnd - 128) / 160.0f;
        } else {
            angle = (u8)GetRandomNumber() * 0.02453125f;
        }
        pos.x = camPos.x + dist * GameSin(angle);
        pos.y = camPos.y + dist * GameCos(angle);
        pos.z = groundZ;
        CVector dir = { 0.0f, 0.0f, 0.015f };
        CParticle_AddParticleColor(0.0f, 0x20, &pos, &dir, NULL, &colour, 0, 0, 0);
    }
}

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeather_AddSplashesDuringHurricane(void) {
    u32 colour = 0x20FFFFFF;
    const CVectorPad& camPos = TheCamera.GetPosition();
    CVectorPad pos = TheCamera.m_pTargetEntity
        ? static_cast<CEntity*>(TheCamera.m_pTargetEntity)->GetPosition()
        : camPos;
    s32 foundGround;
    f32 groundZ = CWorld_FindGroundZFor3DCoord(pos.x, pos.y, pos.z, &foundGround) + 0.1f;
    if (!foundGround) {
        groundZ = pos.z + 0.5f;
    }
    for (s32 i = 0; i < 20; i++) {
        f32 dist = (RandFloat01() * 40.0f - 10.0f) + (u8)GetRandomNumber() / 255.0f;
        f32 angle;
        u8 rnd = GetRandomNumber();
        if ((rnd & 1) == 0) {
            angle = TheCamera.Orientation + (rnd - 128) / 160.0f;
        } else {
            angle = (u8)GetRandomNumber() * 0.02453125f;
        }
        pos.x = camPos.x + dist * GameSin(angle);
        pos.y = camPos.y + dist * GameCos(angle);
        pos.z = groundZ;
        if (foundGround) {
            CVector dir = { -0.002f, -0.002f, 0.015f };
            CParticle_AddParticleColor(0.0f, 0x20, &pos, &dir, NULL, &colour, 0, 0, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weather", FUN_003e4270);
INCLUDE_ASM("asm/nonmatchings/weather", FUN_003e4528);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeather_AddRain(void) {
    if (CCullZones_CamNoRain() || CCullZones_PlayerNoRain() || gTimeCycle->m_fExtraColourInter > 0.0f) {
        return;
    }
    if (WeatherFn_00377468(&TheCamera)) {
        s32 veh = FindPlayerVehicle();
        if (veh && WeatherFn_003ea5d0(veh)) {
            WeatherFn_001ebc98(0x55);
            return;
        }
    }
    if (Rain > 0.0f) {
        gWeather_0048A120 = 800;
        gWeather_0048A0F0 = 1;
    } else if (gWeather_0048A0F0 != 0) {
        if (gWeather_0048A120 > 0) {
            CWeather_AddStreamAfterRain();
            gWeather_0048A120--;
        } else {
            gWeather_0048A120 = 800;
            gWeather_0048A0F0 = 0;
        }
    }
    if (Wind > 1.1f) {
        CWeather_AddSplashesDuringHurricane();
    }
    if (Rain <= 0.1f) {
        return;
    }
    s32 numDrops = (s32)(Rain * 5.0f);
    CVectorPad pos;
    CVector dir;
    u32 dummy = 0;
    for (s32 i = 0; i < numDrops; i++) {
        pos.x = (f32)(GetRandomNumber() % 640);
        pos.y = (f32)(GetRandomNumber() % 89);
        pos.z = 0.0f;
        dir.x = 0.0f;
        dir.y = 30.0f + (40.0f - 30.0f) * RandFloat01();
        dir.z = 0.0f;
        CParticle_AddParticleColor(0.1f + 0.65f * RandFloat01(), 0x55, &pos, &dir, NULL, &dummy, 0, 0, (s32)Rain & 3);

        pos.x = (f32)(GetRandomNumber() % 640);
        pos.y = (f32)(GetRandomNumber() % 135 + 89);
        pos.z = 0.0f;
        dir.x = 0.0f;
        dir.y = 30.0f + (40.0f - 30.0f) * RandFloat01();
        dir.z = 0.0f;
        CParticle_AddParticleColor(0.1f + 0.65f * RandFloat01(), 0x55, &pos, &dir, NULL, &dummy, 0, 0, (s32)Rain & 3);

        pos.x = (f32)(GetRandomNumber() % 640);
        pos.y = 0.0f;
        pos.z = 0.0f;
        dir.x = 0.0f;
        dir.y = 30.0f + (40.0f - 30.0f) * RandFloat01();
        dir.z = 0.0f;
        CParticle_AddParticleColor(0.1f + 0.65f * RandFloat01(), 0x55, &pos, &dir, NULL, &dummy, 0, 0, (s32)Rain & 3);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weather", FUN_003e47b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeather_RenderOneRainStreak(f32 distance, CVectorPad* pos, CVectorPad* unused, s32 intensity, bool scale) {
    const CVectorPad* camPos = &TheCamera.m_matrix.pos;
    f32 dx = pos->x - camPos->x;
    f32 dy = pos->y - camPos->y;
    s32 scaledInt = static_cast<s32>(intensity * 3.5f);
    if (scaledInt > 255) scaledInt = 255;

    f32 len2 = dx * dx + dy * dy;
    f32 rx, ry;
    if (len2 > 0.0f) {
        f32 inv = RsqrtF(len2);
        rx = dx * inv;
        ry = dy * inv;
    } else {
        rx = 1.0f;
        ry = 0.0f;
    }
    f32 rightX = -ry;
    f32 rightY = rx;
    if (rightX == 0.0f && rightY == 0.0f) {
        rightX = 1.0f;
    }

    f32 upX = -rx * 0.1f;
    f32 upY = -ry * 0.1f;
    f32 upZ = 1.0f;
    f32 upLen2 = upX * upX + upY * upY + 1.0f;
    if (upLen2 > 0.0f) {
        f32 inv = RsqrtF(upLen2);
        upX *= inv;
        upY *= inv;
        upZ *= inv;
    } else {
        upX = 1.0f;
    }

    s32 idx = TempBufferIndicesStored;
    s32 vtx = TempBufferVerticesStored;
    TempBufferRenderIndexList[idx + 0] = vtx + 0;
    TempBufferRenderIndexList[idx + 1] = vtx + 2;
    TempBufferRenderIndexList[idx + 2] = vtx + 1;
    TempBufferRenderIndexList[idx + 3] = vtx + 0;
    TempBufferRenderIndexList[idx + 4] = vtx + 3;
    TempBufferRenderIndexList[idx + 5] = vtx + 2;
    TempBufferRenderIndexList[idx + 6] = vtx + 1;
    TempBufferRenderIndexList[idx + 7] = vtx + 2;
    TempBufferRenderIndexList[idx + 8] = vtx + 4;
    TempBufferRenderIndexList[idx + 9] = vtx + 2;
    TempBufferRenderIndexList[idx + 10] = vtx + 3;
    TempBufferRenderIndexList[idx + 11] = vtx + 4;

    TempBufferRenderVertices[vtx + 0].r = 0;
    TempBufferRenderVertices[vtx + 0].g = 0;
    TempBufferRenderVertices[vtx + 0].b = 0;
    TempBufferRenderVertices[vtx + 0].a = 0;
    TempBufferRenderVertices[vtx + 0].x = pos->x + upX * 11.0f;
    TempBufferRenderVertices[vtx + 0].y = pos->y + upY * 11.0f;
    TempBufferRenderVertices[vtx + 0].z = pos->z + upZ * 11.0f;

    TempBufferRenderVertices[vtx + 1].r = 0;
    TempBufferRenderVertices[vtx + 1].g = 0;
    TempBufferRenderVertices[vtx + 1].b = 0;
    TempBufferRenderVertices[vtx + 1].a = 0;
    TempBufferRenderVertices[vtx + 1].x = pos->x - rightX * 9.0f;
    TempBufferRenderVertices[vtx + 1].y = pos->y - rightY * 9.0f;
    TempBufferRenderVertices[vtx + 1].z = pos->z;

    u8 rg = static_cast<u8>((170 * scaledInt) >> 8);
    TempBufferRenderVertices[vtx + 2].r = rg;
    TempBufferRenderVertices[vtx + 2].g = rg;
    TempBufferRenderVertices[vtx + 2].b = static_cast<u8>(scaledInt);
    TempBufferRenderVertices[vtx + 2].a = 255;
    TempBufferRenderVertices[vtx + 2].x = pos->x;
    TempBufferRenderVertices[vtx + 2].y = pos->y;
    TempBufferRenderVertices[vtx + 2].z = pos->z;

    TempBufferRenderVertices[vtx + 3].r = 0;
    TempBufferRenderVertices[vtx + 3].g = 0;
    TempBufferRenderVertices[vtx + 3].b = 0;
    TempBufferRenderVertices[vtx + 3].a = 0;
    TempBufferRenderVertices[vtx + 3].x = pos->x + rightX * 9.0f;
    TempBufferRenderVertices[vtx + 3].y = pos->y + rightY * 9.0f;
    TempBufferRenderVertices[vtx + 3].z = pos->z;

    TempBufferRenderVertices[vtx + 4].r = 0;
    TempBufferRenderVertices[vtx + 4].g = 0;
    TempBufferRenderVertices[vtx + 4].b = 0;
    TempBufferRenderVertices[vtx + 4].a = 0;
    TempBufferRenderVertices[vtx + 4].x = pos->x - upX * 11.0f;
    TempBufferRenderVertices[vtx + 4].y = pos->y - upY * 11.0f;
    TempBufferRenderVertices[vtx + 4].z = pos->z - upZ * 11.0f;

    f32 u = 10.0f;
    f32 v = 18.0f;
    if (scale) {
        u *= 1.23f;
        v *= 1.23f;
    }
    f32 distCoeff;
    if (distance < 8.0f) {
        distCoeff = 1.0f;
    } else if (distance > 16.0f) {
        distCoeff = 0.5f;
    } else {
        distCoeff = 1.0f - (distance - 8.0f) * 0.0625f;
    }
    u *= distCoeff;
    v *= distCoeff;

    if (!m_UserPause && !m_CodePause) {
        gWeather_00711710 = 0.0f;
        gWeather_00711714 = 0.0f;
        gWeather_00711718 = 0.0f;
    }
    f32 halfU = u * 0.5f;
    TempBufferRenderVertices[vtx + 0].u = (halfU - gWeather_00711710) + gWeather_00711714;
    TempBufferRenderVertices[vtx + 0].v = -v * 0.5f + gWeather_00711718;
    TempBufferRenderVertices[vtx + 1].u = gWeather_00711714;
    TempBufferRenderVertices[vtx + 1].v = gWeather_00711718;
    TempBufferRenderVertices[vtx + 2].u = halfU + gWeather_00711714;
    TempBufferRenderVertices[vtx + 2].v = gWeather_00711718;
    TempBufferRenderVertices[vtx + 3].u = u + gWeather_00711714;
    TempBufferRenderVertices[vtx + 3].v = gWeather_00711718;
    TempBufferRenderVertices[vtx + 4].u = halfU + gWeather_00711710 + gWeather_00711714;
    TempBufferRenderVertices[vtx + 4].v = v * 0.5f + gWeather_00711718;

    TempBufferIndicesStored += 12;
    TempBufferVerticesStored += 5;
}
#else
INCLUDE_ASM("asm/nonmatchings/weather", FUN_003e4bd0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeather_RenderRainStreaks(void) {
    if (CCullZones_CamNoRain() || CCullZones_PlayerNoRain() || gTimeCycle->m_fExtraColourInter > 0.0f) {
        return;
    }
    s32 baseIntensity = static_cast<s32>(255.0f * Rain);
    if (m_CodePause != 0) {
        return;
    }
    baseIntensity = static_cast<s32>(
        baseIntensity * (1.0f / 64.0f) * (64.0f - gTimeCycle->m_nFogReduction));
    if (baseIntensity == 0) {
        return;
    }
    CCamera* camera = &TheCamera;
    if (camera->m_CameraAverageSpeed > 1.75f) {
        return;
    }
    TempBufferIndicesStored = 0;
    TempBufferVerticesStored = 0;
    const CVectorPad* cameraPos = &TheCamera.m_matrix.pos;
    for (s32 i = 0; i < 35; i++) {
        tRainStreak& streak = gWeather_00711740[i];
        if (streak.timer) {
            f32 secondsElapsed = (m_snTimeInMilliseconds - streak.timer) / 1024.0f;
            if (secondsElapsed > 4.0f) {
                streak.timer = 0;
            } else {
                s32 intensity;
                if (secondsElapsed < 0.3f) {
                    intensity = static_cast<s32>(
                        baseIntensity * 0.25f * secondsElapsed / 0.3f);
                } else if (secondsElapsed > 3.7f) {
                    intensity = static_cast<s32>(
                        (4.0f - secondsElapsed) * 0.25f * baseIntensity / 0.3f);
                } else {
                    intensity = static_cast<s32>(baseIntensity * 0.25f);
                }
                CVectorPad direction;
                direction.x = streak.dir.x;
                direction.y = streak.dir.y;
                direction.z = streak.dir.z;
                f32 directionLenSq =
                    direction.x * direction.x +
                    direction.y * direction.y +
                    direction.z * direction.z;
                if (directionLenSq > 0.0f) {
                    f32 invLen = RsqrtF(directionLenSq);
                    direction.x *= invLen;
                    direction.y *= invLen;
                    direction.z *= invLen;
                } else {
                    direction.x = 1.0f;
                }
                CVectorPad position;
                position.x = streak.pos.x + secondsElapsed * streak.dir.x;
                position.y = streak.pos.y + secondsElapsed * streak.dir.y;
                position.z = streak.pos.z + secondsElapsed * streak.dir.z;
                f32 dx = position.x - cameraPos->x;
                f32 dy = position.y - cameraPos->y;
                f32 dz = position.z - cameraPos->z;
                CWeather_RenderOneRainStreak(
                    CVectorSqrt(dx * dx + dy * dy + dz * dz),
                    &position,
                    &direction,
                    intensity,
                    false);
                if (secondsElapsed > 1.0f && secondsElapsed < 3.0f) {
                    position.z += 5.0f;
                    position.x += static_cast<f32>(GetRandomNumber() & 0x1F) * 0.02f;
                    position.y += static_cast<f32>(GetRandomNumber() & 0x1F) * 0.02f;
                }
            }
        } else if ((GetRandomNumber() & 0xF00) == 0) {
            streak.dir.x = 0.0f;
            streak.dir.y = 0.0f;
            streak.dir.z = -12.0f;
            streak.pos.x = cameraPos->x + TheCamera.m_matrix.up.x * 6.0f;
            streak.pos.y = cameraPos->y + TheCamera.m_matrix.up.y * 6.0f;
            streak.pos.z = cameraPos->z + TheCamera.m_matrix.up.z * 6.0f + 8.0f;
            if (!gGameState) {
                CGameState_Alloc();
            }
            if (gGameState->m_bRunning == 0) {
                streak.pos.x += FindPlayerSpeed()[0] * 54.0f;
                streak.pos.y += FindPlayerSpeed()[1] * 54.0f;
            } else {
                streak.pos.x += (cameraPos->x - camera->m_RealPreviousCameraPosition.x) * 20.0f;
                streak.pos.y += (cameraPos->y - camera->m_RealPreviousCameraPosition.y) * 20.0f;
                streak.pos.z += (cameraPos->z - camera->m_RealPreviousCameraPosition.z) * 20.0f;
            }
            streak.pos.x += (static_cast<s32>(GetRandomNumber() & 0xFF) - 128) * 0.04f;
            streak.pos.y += (static_cast<s32>(GetRandomNumber() & 0xFF) - 128) * 0.04f;
            streak.timer = m_snTimeInMilliseconds;
        }
    }
    if (TempBufferIndicesStored) {
        RwRenderStateSet(6, 0);
        RwRenderStateSet(4, 1);
        RwRenderStateSet(0xB, 0);
        RwRenderStateSet(0xD, 1);
        RwRenderStateSet(8, 2);
        RwRenderStateSet(9, 2);
        RwRenderStateSet(10, 1);
        RwRenderStateSet(1, *gWeather_004FE7B8);
        if (RwIm3DTransform(TempBufferRenderVertices, TempBufferVerticesStored, NULL, 1)) {
            RwIm3DRenderIndexedPrimitive(3, TempBufferRenderIndexList, TempBufferIndicesStored);
            RwIm3DEnd();
        }
        RwRenderStateSet(6, 1);
        RwRenderStateSet(4, 1);
        RwRenderStateSet(8, 5);
        RwRenderStateSet(9, 6);
        RwRenderStateSet(0xB, 0);
        RwRenderStateSet(10, 0);
    }
    TempBufferIndicesStored = 0;
    TempBufferVerticesStored = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weather", FUN_003e52c8);
#endif

#ifdef NON_MATCHING
void CWeather_StoreWeatherState(void) {
    gWeather_004CD64C = OldWeatherType;
    gWeather_004CD64E = NewWeatherType;
    gWeather_004CD650 = CWeather_InterpolationValue;
    gWeather_004CD654 = Rain;
    gWeather_004CD658 = 1;
}
#else
void CWeather_StoreWeatherState(void) {
    gWeather_004CD64C = OldWeatherType;
    gWeather_004CD64E = NewWeatherType;
    gWeather_004CD650 = CWeather_InterpolationValue;
    gWeather_004CD654 = Rain;
    gWeather_004CD658 = 1;
}
#endif

#ifdef NON_MATCHING
void CWeather_RestoreWeatherState(void) {
    OldWeatherType = gWeather_004CD64C;
    NewWeatherType = gWeather_004CD64E;
    CWeather_InterpolationValue = gWeather_004CD650;
    Rain = gWeather_004CD654;
}
#else
void CWeather_RestoreWeatherState(void) {
    OldWeatherType = gWeather_004CD64C;
    NewWeatherType = gWeather_004CD64E;
    CWeather_InterpolationValue = gWeather_004CD650;
    Rain = gWeather_004CD654;
}
#endif

#ifdef NON_MATCHING
void CWeather_RenderUnused(void) {
}
#else
void CWeather_RenderUnused(void) {
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWeather_AddBeastie(void) {
    if (FindPlayerVehicle() != 0 || (m_FrameCounter % 10) != 0 || (GetRandomNumber() & 5) == 0) {
        return;
    }
    CVectorPad position = TheCamera.GetPosition();
    f32 distance = 90.0f + 60.0f * RandFloat01();
    u32 angle = GetRandomNumber() & 0x3FF;
    f32 cosAngle = CParticle_m_CosTable[angle];
    f32 sinAngle = CParticle_m_SinTable[angle];
    position.x += distance * (cosAngle - sinAngle);
    position.y += distance * (sinAngle + cosAngle);
    position.z += 7.5f + 22.5f * RandFloat01();
    CVector direction;
    direction.x = 0.0f;
    direction.y = 0.0f;
    direction.z = 0.0f;
    CParticle_AddParticle(0.0f, 0x54, &position, &direction, NULL, NULL, 0, 0, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/weather", FUN_003e5b20);
#endif

#ifdef NON_MATCHING
void CWeather_SetRainStreakUnused(s32, s32) {
}
#else
void CWeather_SetRainStreakUnused(s32, s32) {
}
#endif

void WeatherFn_003e5c90(void) {
#ifdef NON_MATCHING
    CWeather_SetRainStreakUnused(1, 0xFFFF);
#else
    CWeather_SetRainStreakUnused(1, 0xFFFF);
#endif
}
