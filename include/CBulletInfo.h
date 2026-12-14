#ifndef CBULLETINFO_H
#define CBULLETINFO_H

#include "common.h"
#include "CVector.h"

class CEntity;

#define BULLET_LIFETIME (1000)

class CBulletInfo {
public:
    s32 m_eWeaponType;          // 0x00
    CEntity* m_pSource;         // 0x04
    f32 m_fTimer;               // 0x08
    s32 m_bInUse;               // 0x0C
    CVectorPad m_vecPosition;   // 0x10..0x1F
    CVectorPad m_vecSpeed;      // 0x20..0x2F
    s16 m_nDamage;              // 0x30
    u8 m_pad32[0xE];            // 0x32..0x3F

    enum {
        NUM_BULLETS = 100
    };

    static void Initialise();
    static s32 AddBullet(CEntity* pSource, s32 type, const CVectorPad& vecPosition, const CVectorPad& vecSpeed, s32 bQuadDamage);
    static void Update();
    static bool TestForSniperBullet(f32 x1, f32 x2, f32 y1, f32 y2, f32 z1, f32 z2);
};

extern CBulletInfo gaBulletInfo[CBulletInfo::NUM_BULLETS] __asm__("D_0070F320");
extern s32 bPlayerSniperBullet __asm__("D_00489FA0");
extern CVectorPad PlayerSniperBulletStart __asm__("D_00710C20");
extern CVectorPad PlayerSniperBulletEnd __asm__("D_00710C30");

#endif /* CBULLETINFO_H */
