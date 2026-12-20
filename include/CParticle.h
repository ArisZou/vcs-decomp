#ifndef CPARTICLE_H
#define CPARTICLE_H

#include "common.h"
#include "CVector.h"

class CEntity;

enum eParticleType {
    PARTICLE_WHEEL_DIRT = 3,
    PARTICLE_GARAGEPAINT_SPRAY = 0x18,
    PARTICLE_SAND = 4,
    PARTICLE_RAIN_SPLASH_BIGGROW = 0x25,
    PARTICLE_WATERSPRAY = 0x27,
    PARTICLE_CAR_SPLASH = 0x2C,
    PARTICLE_BOAT_SPLASH = 0x2D,
    PARTICLE_PED_SPLASH = 0x32,
    PARTICLE_RUBBER_SMOKE = 0x42,
};

struct RwRGBA {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
};

struct RwRaster;

class CParticle {
public:
    CVectorPad m_vecPosition;              // 0x00
    CVectorPad m_vecVelocity;              // 0x10
    u32 m_nTimeWhenWillBeDestroyed;        // 0x20
    u32 m_nTimeWhenColorWillBeChanged;     // 0x24
    f32 m_fZGround;                        // 0x28
    u8 m_nColorIntensity;                  // 0x2C
    u8 m_nAlpha;                           // 0x2D
    u8 pad2E[2];                           // 0x2E
    f32 m_fSize;                           // 0x30
    f32 m_fExpansionRate;                  // 0x34
    s16 m_nFadeToBlackTimer;               // 0x38
    s16 m_nFadeAlphaTimer;                 // 0x3A
    s16 m_nAnimationSpeedTimer;            // 0x3C
    s16 m_nRotationStep;                   // 0x3E
    s16 m_nRotation;                       // 0x40
    u8 m_nCurrentFrame;                    // 0x42
    u8 pad43;                              // 0x43
    RwRGBA m_Color;                        // 0x44
    CParticle* m_pNext;                    // 0x48
    u32 pad4C;                             // 0x4C

    static void ReloadConfig();
    static void Initialise();
    static void AddParticlesAlongLine(s32 type, const CVectorPad& vecStart, const CVectorPad& vecEnd,
                                      const CVectorPad& vecDir, f32 fPower, CEntity* pEntity,
                                      f32 fSize, s32 nRotationSpeed, s32 nRotation,
                                      s32 nCurFrame, s32 nLifeSpan);
    static CParticle* AddParticle(s32 type, const CVectorPad& vecPos, const CVectorPad& vecDir,
                                  CEntity* pEntity, f32 fSize, s32 nRotationSpeed,
                                  s32 nRotation, s32 nCurFrame, s32 nLifeSpan);
    static CParticle* AddParticle(s32 type, const CVectorPad& vecPos, const CVectorPad& vecDir,
                                  CEntity* pEntity, f32 fSize, const RwRGBA& color,
                                  s32 nRotationSpeed, s32 nRotation, s32 nCurFrame, s32 nLifeSpan)
        __asm__("FUN_001e9078");
    static void Update();
    static void Render();
    static void RemovePSystem(s32 type);
    static void RemoveParticle(CParticle* pParticle, CParticle* pPrevParticle, struct tParticleSystemData* pPSystemData);
    static void AddJetExplosion(const CVectorPad& vecPos, f32 fPower, f32 fSize);
    static void AddYardieDoorSmoke(const CVectorPad& vecPos, class CMatrix* matMatrix);
};

struct tParticleSystemData {
    s32 m_Type;                            // 0x00
    char m_aName[20];                      // 0x04
    f32 m_fCreateRange;                    // 0x18
    f32 m_fDefaultInitialRadius;           // 0x1C
    f32 m_fExpansionRate;                  // 0x20
    u16 m_nFadeToBlackTime;                // 0x24
    u8 m_nFadeToBlackInitialIntensity;     // 0x26
    u8 pad27;                              // 0x27
    s16 m_nFadeToBlackAmount;              // 0x28
    u8 m_nFadeAlphaInitialIntensity;       // 0x2A
    u8 pad2B;                              // 0x2B
    u16 m_nFadeAlphaTime;                  // 0x2C
    s16 m_nFadeAlphaAmount;                // 0x2E
    u8 m_nStartAnimationFrame;             // 0x30
    u8 m_nFinalAnimationFrame;             // 0x31
    u16 m_nAnimationSpeed;                 // 0x32
    u16 m_nRotationSpeed;                  // 0x34
    u16 pad36;                             // 0x36
    f32 m_fGravitationalAcceleration;      // 0x38
    s32 m_nFrictionDecceleration;          // 0x3C
    s32 m_nLifeSpan;                       // 0x40
    f32 m_fPositionRandomError;            // 0x44
    f32 m_fVelocityRandomError;            // 0x48
    f32 m_fExpansionRateError;             // 0x4C
    s32 m_nRotationRateError;              // 0x50
    u32 m_nLifeSpanErrorShape;             // 0x54
    f32 m_fTrailLengthMultiplier;          // 0x58
    u32 Flags;                             // 0x5C
    RwRGBA m_RenderColouring;              // 0x60
    u8 m_InitialColorVariation;            // 0x64
    u8 pad65[3];                           // 0x65
    RwRGBA m_FadeDestinationColor;         // 0x68
    u32 m_ColorFadeTime;                   // 0x6C
    f32 m_vecTextureStretchX;              // 0x70
    f32 m_vecTextureStretchY;              // 0x74
    f32 m_fWindFactor;                     // 0x78
    RwRaster** m_ppRaster;                 // 0x7C
    CParticle* m_pParticles;               // 0x80
};

#endif /* CPARTICLE_H */
