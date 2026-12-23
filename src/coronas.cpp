#include "CCoronas.h"
#include "CEntity.h"

static inline f32 my_sqrtf(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

struct C2dEffect {
    CVector pos;        // 0x00..0x0B
    u32 pad0C;          // 0x0C
    u8 r;               // 0x10
    u8 g;               // 0x11
    u8 b;               // 0x12
    u8 a;               // 0x13
    u8 type;            // 0x14
    u8 pad15[3];        // 0x15..0x17
    f32 dist;           // 0x18
    f32 range;          // 0x1C
    f32 size;           // 0x20
    f32 shadowSize;     // 0x24
    u8 lightType;       // 0x28
    u8 flareType;       // 0x29
    u8 roadReflection;  // 0x2A
    u8 shadowIntensity; // 0x2B
    u8 flags;           // 0x2C
    u8 pad2D[3];        // 0x2D..0x2F
    u32 corona;         // 0x30
    u32 shadow;         // 0x34
    u32 pad38[2];       // 0x38..0x3F
};

extern "C" {
    extern void* gpCoronaTexture[9] __asm__("D_00487758");
    extern char aCoronaSpriteNames[9][0x20] __asm__("D_00487780");
    extern const char D_004B0740[];
    extern CRegisteredCorona CCoronas_aCoronas[56] __asm__("D_00512560");
    extern u8 TheCamera[] __asm__("D_006F44D0");
    extern u8* gTimeCycle __asm__("D_00486838");
    extern u8* gGameState __asm__("D_0048F820");
    extern s32 CGame_currArea __asm__("D_00489F7C");
    extern f32 D_00487A24;
    extern f32 CCoronas_SunScreenX __asm__("D_004878A4");
    extern f32 CCoronas_SunScreenY __asm__("D_004878A8");

    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern void** ms_modelInfoPtrs __asm__("D_00486518");
    extern f32 CWeather_SunGlare __asm__("D_004CD434");
    extern s32 ms_nGameClockHours __asm__("D_004CD148");
    extern f32 WetRoads __asm__("D_004CD13C");
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");

    void CTxdStore_PushCurrentTxd() __asm__("FUN_003a5b40");
    s32 CTxdStore_FindTxdSlot(const char* name) __asm__("FUN_003a5830");
    void CTxdStore_SetCurrentTxd(s32 slot) __asm__("FUN_003a5ad8");
    void* RwTextureRead(const char* name, const char* mask) __asm__("FUN_00346c80");
    void CTxdStore_PopCurrentTxd() __asm__("FUN_003a5b68");
    void CGameState_Alloc() __asm__("FUN_00472cf8");
    s32 CSprite_CalcScreenCoors(CVectorPad* pos, f32* out2d, f32* w, f32* h, s32 check) __asm__("FUN_0039fc48");
    void* Get2dEffectStore() __asm__("FUN_00476898");
    void CPointLights_AddLight(f32 range, f32 r, f32 g, f32 b, s32 fogType, CVectorPad* pos, CVectorPad* dir, s32 a7, s32 a8) __asm__("FUN_0040e1d0");
    void CCoronas_RegisterCorona(u32 id, u8 red, u8 green, u8 blue, u8 alpha, const CVectorPad& coors, f32 size, f32 drawDist, u8 type, u8 flareType, u8 reflection, u8 LOScheck, u8 drawStreak, f32 someAngle, s32 useNearDist, f32 nearDist, void* pAttachedTo) __asm__("FUN_0027dd10");
    void CShadows_StoreStaticShadow(f32 x1, f32 y1, f32 x2, f32 y2, f32 dist, f32 intensity, f32 scale, s32 a7, s32 id, s32 type, u32 tex, CVectorPad* pos, s32 alpha, u8 r, u8 g, u8 b) __asm__("FUN_003899b0");
}

extern "C" void FUN_0027dc40() {
    CTxdStore_PushCurrentTxd();
    s32 slot = CTxdStore_FindTxdSlot(D_004B0740);
    CTxdStore_SetCurrentTxd(slot);
    for (u16 i = 0; i < 9; i++) {
        if (gpCoronaTexture[i] == NULL) {
            gpCoronaTexture[i] = RwTextureRead(aCoronaSpriteNames[i], NULL);
        }
    }
    CTxdStore_PopCurrentTxd();
    for (u16 i = 0; i < 56; i++) {
        CCoronas_aCoronas[i].id = 0;
    }
}

extern "C" void FUN_0027dd80(u32 id, u8 red, u8 green, u8 blue, u8 alpha,
    const CVectorPad& coors, f32 size, f32 drawDist, void* tex,
    u8 flareType, u8 reflection, u8 LOScheck, u8 drawStreak, f32 someAngle,
    s32 useNearDist, f32 nearDist, void* pAttachedTo);

extern "C" void FUN_0027dd10(u32 id, u8 red, u8 green, u8 blue, u8 alpha,
    const CVectorPad& coors, f32 size, f32 drawDist, u8 type,
    u8 flareType, u8 reflection, u8 LOScheck, u8 drawStreak, f32 someAngle,
    s32 useNearDist, f32 nearDist, void* pAttachedTo) {
    FUN_0027dd80(id, red, green, blue, alpha, coors, size, drawDist,
        gpCoronaTexture[type], flareType, reflection, LOScheck, drawStreak,
        someAngle, useNearDist, nearDist, pAttachedTo);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (sq vs sd prologue/epilogue diff only)
extern "C" void FUN_0027dd80(u32 id, u8 red, u8 green, u8 blue, u8 alpha,
    const CVectorPad& coors, f32 size, f32 drawDist, void* tex,
    u8 flareType, u8 reflection, u8 LOScheck, u8 drawStreak, f32 someAngle,
    s32 useNearDist, f32 nearDist, void* pAttachedTo) {
    CVectorPad* camPos = (CVectorPad*)(TheCamera + 0x30);
    f32 dx = camPos->x - coors.x;
    f32 dy = camPos->y - coors.y;
    f32 distSq2d = dx * dx + dy * dy;
    if (distSq2d > drawDist * drawDist) {
        return;
    }
    if (useNearDist) {
        f32 dz = camPos->z - coors.z;
        f32 dist = my_sqrtf(distSq2d + dz * dz);
        if (dist < 35.0f) {
            return;
        }
        if (dist < 50.0f) {
            alpha = (u8)((f32)alpha * (1.0f / 15.0f) * (dist - 35.0f));
        }
    }

    u16 i = 0;
    if (CCoronas_aCoronas[0].id != id) {
        for (i = 1; i < 56; i++) {
            if (CCoronas_aCoronas[i].id == id) {
                break;
            }
        }
    }

    if (i == 56) {
        if (alpha == 0) {
            return;
        }
        i = 0;
        if (CCoronas_aCoronas[0].id != 0) {
            for (i = 1; i < 56; i++) {
                if (CCoronas_aCoronas[i].id == 0) {
                    break;
                }
            }
        }
        if (i == 56) {
            return;
        }
        CCoronas_aCoronas[i].fadeAlpha = 0;
        CCoronas_aCoronas[i].lastLOScheck = 0;
        CCoronas_aCoronas[i].sightClear = 0;
        CCoronas_aCoronas[i].renderReflection = 0;
        CCoronas_aCoronas[i].offScreen = 1;
        CCoronas_aCoronas[i].firstUpdate = 1;
        for (s32 j = 5; j >= 0; j--) {
            CCoronas_aCoronas[i].hasValue[j] = 0;
        }
    } else if (CCoronas_aCoronas[i].fadeAlpha == 0 && alpha == 0) {
        CCoronas_aCoronas[i].id = 0;
        return;
    }

    CRegisteredCorona& corona = CCoronas_aCoronas[i];
    corona.id = id;
    corona.m_pAttachedTo = pAttachedTo;
    corona.red = red;
    corona.green = green;
    corona.blue = blue;
    corona.alpha = alpha;
    corona.coors = coors;
    if (size > 0.0f) {
        corona.size = size * *(f32*)(gTimeCycle + 0x32FC);
    } else {
        corona.size = -size;
    }
    corona.nearDist = nearDist;
    corona.someAngle = someAngle;
    corona.registeredThisFrame = 1;
    corona.drawDist = drawDist;
    corona.texture = tex;
    corona.flareType = flareType;
    corona.reflection = reflection;
    corona.LOScheck = LOScheck;
    corona.drawStreak = drawStreak;
    corona.useNearDist = useNearDist;
}
#else
asm(".align 3");
INCLUDE_ASM("asm/nonmatchings/coronas", FUN_0027dd80);
#endif

extern "C" void FUN_0027e0e8(u32 id, const CVectorPad& coors, f32 drawDist, f32 someAngle) {
    struct CamPosOff {
        u8 pad[0x30];
        f32 x;
        f32 y;
    };
    const CamPosOff& cam = *(const CamPosOff*)TheCamera;
    f32 dx = cam.x - coors.x;
    f32 dy = cam.y - coors.y;
    if (dx * dx + dy * dy > drawDist * drawDist) {
        return;
    }
    u16 i = 0;
    while (i < 56 && CCoronas_aCoronas[i].id != id) {
        i++;
    }
    if (i == 56) {
        return;
    }
    if (CCoronas_aCoronas[i].fadeAlpha == 0) {
        CCoronas_aCoronas[i].id = 0;
        return;
    }
    CVectorPad* dst = &CCoronas_aCoronas[i].coors;
    dst->x = coors.x;
    dst->y = coors.y;
    dst->z = coors.z;
    dst->pad = coors.pad;
    CCoronas_aCoronas[i].someAngle = someAngle;
}

__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" void FUN_0027e1c8() {
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    if (*(s32*)(gGameState + 0x20) == 0) {
        CVectorPad* sunDir = (CVectorPad*)(gTimeCycle + *(s32*)(gTimeCycle + 0x3368) * 0x10);
        CVectorPad* camPos = (CVectorPad*)(TheCamera + 0x30);
        CVectorPad sunPos = *sunDir;
        sunPos.x = sunDir->x * 150.0f + camPos->x;
        sunPos.y = sunDir->y * 150.0f + camPos->y;
        sunPos.z = sunDir->z * 150.0f + camPos->z;

        if (*(f32*)(gTimeCycle + *(s32*)(gTimeCycle + 0x3368) * 0x10 + 8) > -0.2f &&
            *(f32*)(gTimeCycle + 0x3378) == 0.0f) {
            CCoronas_RegisterCorona(1,
                gTimeCycle[0x32E0], gTimeCycle[0x32E4], gTimeCycle[0x32E8], 0xFF,
                sunPos,
                *(f32*)(gTimeCycle + 0x32F8) * 10.64f,
                999999.875f,
                0, 0, 0, 0, 0, 0.0f, 0, 1.5f, NULL);

            if (*(f32*)(gTimeCycle + *(s32*)(gTimeCycle + 0x3368) * 0x10 + 8) > 0.0f &&
                CGame_currArea == 0) {
                CCoronas_RegisterCorona(2,
                    gTimeCycle[0x32EC], gTimeCycle[0x32F0], gTimeCycle[0x32F4], 0xFF,
                    sunPos,
                    D_00487A24 * *(f32*)(gTimeCycle + 0x32F8),
                    999999.875f,
                    0, 1, 0, 1, 0, 0.0f, 0, 1.5f, (void*)1);
            }
        }

        f32 out2d[2];
        f32 w, h;
        if (CSprite_CalcScreenCoors(&sunPos, out2d, &w, &h, 1)) {
            CCoronas_SunScreenX = out2d[0];
            CCoronas_SunScreenY = out2d[1];
        } else {
            CCoronas_SunScreenX = 1000000.0f;
            CCoronas_SunScreenY = 1000000.0f;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/coronas", FUN_0027e1c8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (jump table in rodata.rodata.s)
extern "C" void FUN_0027e430(CEntity* self) {
    u64 flags = *(u64*)((u8*)self + 0x48);
    if ((flags & 0x2080000ULL) != 0x80000ULL || self->m_matrix.at.z < 0.96f) {
        return;
    }

    u8* modelInfo = NULL;
    if (self->m_nModelIndex < ms_numModelInfos) {
        modelInfo = (u8*)ms_modelInfoPtrs[self->m_nModelIndex];
    }

    s32 nEffects = *(u8*)(modelInfo + 0x11);
    for (s32 i = 0; i < nEffects; i++) {
        s16 firstEffect = *(s16*)(modelInfo + 0x18);
        C2dEffect* effect = NULL;
        if (firstEffect >= 0) {
            effect = (C2dEffect*)((u8*)Get2dEffectStore() + (firstEffect + i) * 0x40);
        }

        if (effect->type != 0) {
            if (effect->type == 4 && CWeather_SunGlare >= 0.0f) {
                CVectorPad worldPos;
                worldPos.x = self->m_matrix.right.x * effect->pos.x + self->m_matrix.up.x * effect->pos.y + self->m_matrix.at.x * effect->pos.z + self->m_matrix.pos.x;
                worldPos.y = self->m_matrix.right.y * effect->pos.x + self->m_matrix.up.y * effect->pos.y + self->m_matrix.at.y * effect->pos.z + self->m_matrix.pos.y;
                worldPos.z = self->m_matrix.right.z * effect->pos.x + self->m_matrix.up.z * effect->pos.y + self->m_matrix.at.z * effect->pos.z + self->m_matrix.pos.z;

                CVectorPad dir;
                dir.x = worldPos.x - self->m_matrix.pos.x;
                dir.y = worldPos.y - self->m_matrix.pos.y;
                dir.z = worldPos.z - self->m_matrix.pos.z;
                f32 lenSq = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
                if (lenSq <= 0.0f) {
                    dir.x = 1.0f;
                } else {
                    f32 invLen = 1.0f / my_sqrtf(lenSq);
                    dir.z *= invLen;
                    dir.x *= invLen;
                    dir.y *= invLen;
                }

                CVectorPad* camPos = (CVectorPad*)(TheCamera + 0x30);
                CVectorPad camDir;
                camDir.x = camPos->x - worldPos.x;
                camDir.y = camPos->y - worldPos.y;
                camDir.z = camPos->z - worldPos.z;
                f32 camDist = my_sqrtf(camDir.x * camDir.x + camDir.y * camDir.y + camDir.z * camDir.z);
                f32 invCam = 2.0f / camDist;
                camDir.x *= invCam;
                camDir.y *= invCam;
                camDir.z *= invCam;

                dir.x += camDir.x;
                dir.y += camDir.y;
                dir.z += camDir.z;
                lenSq = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
                if (lenSq <= 0.0f) {
                    dir.x = 1.0f;
                } else {
                    f32 invLen = 1.0f / my_sqrtf(lenSq);
                    dir.z *= invLen;
                    dir.x *= invLen;
                    dir.y *= invLen;
                }

                f32* sunDir = (f32*)(gTimeCycle + *(s32*)(gTimeCycle + 0x3368) * 0x10);
                f32 dot = -(dir.x * sunDir[0] + dir.y * sunDir[1] + dir.z * sunDir[2]);
                if (dot > 0.0f) {
                    worldPos.x += camDir.x;
                    f32 intensity = my_sqrtf(dot) * CWeather_SunGlare;
                    worldPos.y += camDir.y;
                    worldPos.z += camDir.z;
                    CCoronas_RegisterCorona(
                        (s32)self + i + 0x21,
                        (s32)(intensity * (f32)(*(s32*)(gTimeCycle + 0x32E0) + 0x1FE) * (1.0f / 3.0f)) & 0xFF,
                        (s32)(intensity * (f32)(*(s32*)(gTimeCycle + 0x32E4) + 0x1FE) * (1.0f / 3.0f)) & 0xFF,
                        (s32)(intensity * (f32)(*(s32*)(gTimeCycle + 0x32E8) + 0x1FE) * (1.0f / 3.0f)) & 0xFF,
                        0xFF, worldPos,
                        CWeather_SunGlare * my_sqrtf(camDist) * 0.5f,
                        120.0f, 0, 0, 0, 0, 0, 0.0f, 0, 1.5f, NULL
                    );
                }
            }
            continue;
        }

        CVectorPad worldPos;
        worldPos.x = self->m_matrix.right.x * effect->pos.x + self->m_matrix.up.x * effect->pos.y + self->m_matrix.at.x * effect->pos.z + self->m_matrix.pos.x;
        worldPos.y = self->m_matrix.right.y * effect->pos.x + self->m_matrix.up.y * effect->pos.y + self->m_matrix.at.y * effect->pos.z + self->m_matrix.pos.y;
        worldPos.z = self->m_matrix.right.z * effect->pos.x + self->m_matrix.up.z * effect->pos.y + self->m_matrix.at.z * effect->pos.z + self->m_matrix.pos.z;

        bool lightOn = false;
        bool lightFlickering = false;
        switch (effect->lightType) {
        case 0:
            lightOn = true;
            break;
        case 1:
            if (ms_nGameClockHours > 18 || ms_nGameClockHours < 7) {
                lightOn = true;
            }
            break;
        case 2:
            if ((self->m_nRandomSeed ^ m_snTimeInMilliseconds) & 0x60) {
                lightOn = true;
            } else {
                lightFlickering = true;
            }
            if ((self->m_nRandomSeed ^ (m_snTimeInMilliseconds >> 11)) & 3) {
                lightOn = true;
            }
            break;
        case 3:
            if (ms_nGameClockHours > 18 || ms_nGameClockHours < 7 || WetRoads > 0.5f) {
                if ((self->m_nRandomSeed ^ m_snTimeInMilliseconds) & 0x60) {
                    lightOn = true;
                } else {
                    lightFlickering = true;
                }
                if ((self->m_nRandomSeed ^ (m_snTimeInMilliseconds >> 11)) & 3) {
                    lightOn = true;
                }
            }
            break;
        case 4:
            lightOn = ((m_snTimeInMilliseconds + i * 0x80) & 0x200) != 0;
            break;
        case 5:
            if (ms_nGameClockHours > 18 || ms_nGameClockHours < 7) {
                lightOn = ((m_snTimeInMilliseconds + i * 0x80) & 0x200) != 0;
            }
            break;
        case 6:
            lightOn = ((m_snTimeInMilliseconds + i * 0x100) & 0x400) != 0;
            break;
        case 7:
            if (ms_nGameClockHours > 18 || ms_nGameClockHours < 7) {
                lightOn = ((m_snTimeInMilliseconds + i * 0x100) & 0x400) != 0;
            }
            break;
        case 8:
            lightOn = ((m_snTimeInMilliseconds + i * 0x200) & 0x800) != 0;
            break;
        case 9:
            if (ms_nGameClockHours > 18 || ms_nGameClockHours < 7) {
                lightOn = ((m_snTimeInMilliseconds + i * 0x200) & 0x800) != 0;
            }
            break;
        case 10: {
            u32 seed = self->m_nRandomSeed;
            if (seed > 16) {
                lightOn = true;
            } else {
                if ((m_snTimeInMilliseconds ^ (seed << 3)) & 0x60) {
                    lightOn = true;
                } else {
                    lightFlickering = true;
                }
                if (((m_snTimeInMilliseconds >> 11) ^ seed) & 3) {
                    lightOn = true;
                }
            }
            break;
        }
        case 11:
            if (ms_nGameClockHours > 18 || ms_nGameClockHours < 7) {
                u32 seed = self->m_nRandomSeed;
                if (seed > 16) {
                    lightOn = true;
                } else {
                    if ((m_snTimeInMilliseconds ^ (seed << 3)) & 0x60) {
                        lightOn = true;
                    } else {
                        lightFlickering = true;
                    }
                    if (((m_snTimeInMilliseconds >> 11) ^ seed) & 3) {
                        lightOn = true;
                    }
                }
            }
            break;
        }

        if (effect->flags & 8) {
            self->m_bFlag38 = !lightOn;
            return;
        }

        CVectorPad p1 = worldPos;
        CVectorPad p2 = worldPos;
        if (lightOn) {
            FUN_0027dd80((s32)self + i, effect->r, effect->g, effect->b, 0xFF,
                worldPos, effect->size, effect->dist, (void*)effect->corona,
                0, effect->roadReflection, 0, 0, 0.0f, 0, 1.5f, NULL);
        } else if (lightFlickering) {
            FUN_0027dd80((s32)self + i, 0, 0, 0, 0xFF,
                worldPos, effect->size, effect->dist, (void*)effect->corona,
                0, effect->roadReflection, 0, 0, 0.0f, 0, 1.5f, NULL);
        }

        bool processedFog = false;
        if (effect->range != 0.0f && lightOn) {
            if (effect->r == 0 && effect->g == 0 && effect->b == 0) {
                CVectorPad zeroDir;
                zeroDir.x = 0.0f;
                zeroDir.y = 0.0f;
                zeroDir.z = 0.0f;
                p1 = worldPos;
                CPointLights_AddLight(effect->range, 0.0f, 0.0f, 0.0f, 0, &p1, &zeroDir, 0, 1);
            } else {
                CVectorPad zeroDir;
                zeroDir.x = 0.0f;
                zeroDir.y = 0.0f;
                zeroDir.z = 0.0f;
                p1 = worldPos;
                f32 brightness = *(f32*)(gTimeCycle + 0x3300);
                CPointLights_AddLight(
                    effect->range,
                    (f32)effect->r * brightness * (1.0f / 256.0f),
                    (f32)effect->g * brightness * (1.0f / 256.0f),
                    (f32)effect->b * brightness * (1.0f / 256.0f),
                    0, &p1, &zeroDir, (effect->flags & 6) >> 1, 1
                );
                processedFog = true;
            }
        }

        if (!processedFog) {
            if (effect->flags & 4) {
                CVectorPad zeroDir;
                zeroDir.x = 0.0f;
                zeroDir.y = 0.0f;
                zeroDir.z = 0.0f;
                p1 = worldPos;
                CPointLights_AddLight(
                    0.0f,
                    (f32)effect->r * (1.0f / 256.0f),
                    (f32)effect->g * (1.0f / 256.0f),
                    (f32)effect->b * (1.0f / 256.0f),
                    3, &p1, &zeroDir, 2, 1
                );
            } else if ((effect->flags & 2) && lightOn && effect->range == 0.0f) {
                CVectorPad zeroDir;
                zeroDir.x = 0.0f;
                zeroDir.y = 0.0f;
                zeroDir.z = 0.0f;
                p1 = worldPos;
                CPointLights_AddLight(
                    0.0f,
                    (f32)effect->r * (1.0f / 256.0f),
                    (f32)effect->g * (1.0f / 256.0f),
                    (f32)effect->b * (1.0f / 256.0f),
                    4, &p1, &zeroDir, 1, 1
                );
            }
        }

        if (effect->shadowSize != 0.0f) {
            if (lightOn) {
                CShadows_StoreStaticShadow(
                    effect->shadowSize, 0.0f, 0.0f, -effect->shadowSize,
                    15.0f, 1.0f, 40.0f, 0,
                    (s32)self + i, 2, effect->shadow, &worldPos,
                    0x80, effect->r, effect->g, effect->b
                );
            } else if (lightFlickering) {
                CShadows_StoreStaticShadow(
                    effect->shadowSize, 0.0f, 0.0f, -effect->shadowSize,
                    15.0f, 1.0f, 40.0f, 0,
                    (s32)self + i, 2, effect->shadow, &worldPos,
                    0, 0, 0, 0
                );
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/coronas", FUN_0027e430);
#endif

extern "C" void FUN_0027f0f0(s32 a0, u32 a1) {
    if (a1 == 0xFFFF && a0 != 0) {
        s32 i = 0x37;
        do {
            i--;
            __asm__("nop\n\tnop\n\tnop\n\tnop");
        } while (i != -1);
    }
}

extern "C" void FUN_0027f0f0(s32 a0, u32 a1);

extern "C" void FUN_0027f130() {
    FUN_0027f0f0(1, 0xFFFF);
}
