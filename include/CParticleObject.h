#ifndef CPARTICLEOBJECT_H
#define CPARTICLEOBJECT_H

#include "common.h"
#include "CPlaceable.h"
#include "CVector.h"

struct RwRGBA;

#define MAX_PARTICLEOBJECTS 70
#define MAX_AUDIOHYDRANTS 8

#define AUDIO_ENTITY_NONE (-5)

enum eParticleObjectType {
    POBJECT_PAVEMENT_STEAM = 0,
    POBJECT_PAVEMENT_STEAM_SLOWMOTION,
    POBJECT_WALL_STEAM,
    POBJECT_WALL_STEAM_SLOWMOTION,
    POBJECT_DARK_SMOKE,
    POBJECT_FIRE_HYDRANT,
    POBJECT_FIRE_HYDRANT_STEAM,
    POBJECT_CAR_WATER_SPLASH,
    POBJECT_PED_WATER_SPLASH,
    POBJECT_SPLASHES_AROUND,
    POBJECT_SMALL_FIRE,
    POBJECT_BIG_FIRE,
    POBJECT_DRY_ICE,
    POBJECT_DRY_ICE_SLOWMOTION,
    POBJECT_WATER_FOUNTAIN_VERT,
    POBJECT_WATER_FOUNTAIN_HORIZ,
    POBJECT_FIRE_TRAIL,
    POBJECT_SMOKE_TRAIL,
    POBJECT_FIREBALL_AND_SMOKE,
    POBJECT_ROCKET_TRAIL,
    POBJECT_EXPLOSION_ONCE,
    POBJECT_CATALINAS_GUNFLASH,
    POBJECT_CATALINAS_SHOTGUNFLASH,
};

enum eParticleObjectState {
    POBJECTSTATE_INITIALISED = 0,
    POBJECTSTATE_UPDATE_CLOSE,
    POBJECTSTATE_UPDATE_FAR,
    POBJECTSTATE_FREE,
};

class CParticleObject : public CPlaceable {
public:
    CParticleObject* m_pNext;      // 0x50
    CParticleObject* m_pPrev;      // 0x54
    void* m_pParticle;             // 0x58
    u32 m_nRemoveTimer;            // 0x5C
    u32 m_Type;                    // 0x60
    u32 m_ParticleType;            // 0x64
    u8 m_pad68[8];                 // 0x68..0x6F
    CVectorPad m_vecTarget;        // 0x70..0x7F
    f32 m_fRandVal;                // 0x80
    f32 m_fSize;                   // 0x84
    u32 m_Color;                   // 0x88
    u16 m_nFrameCounter;           // 0x8C
    u16 m_nState;                  // 0x8E
    u8 m_bRemove;                  // 0x90
    s8 m_nCreationChance;          // 0x91
    u8 m_nNumEffectCycles;         // 0x92
    u8 m_nSkipFrames;              // 0x93
    u8 m_pad94[0xC];               // 0x94..0x9F

    static void AddObject(u16 type, const CVectorPad& pos, const CVectorPad& target,
                          f32 size, u32 lifeTime, const RwRGBA& color, bool remove)
        __asm__("FUN_00228f38");
};

class CAudioHydrant {
public:
    s32 AudioEntity;               // 0x00
    CParticleObject* pParticleObject; // 0x04
};

extern "C" {
    extern CParticleObject D_00507E00[];
    extern CAudioHydrant D_0050A9C0[];
    extern CParticleObject* D_00486F58;
    extern CParticleObject* D_00486F5C;
    extern CParticleObject* D_00486F60;
}

#endif /* CPARTICLEOBJECT_H */
