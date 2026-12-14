#ifndef CFIRE_H
#define CFIRE_H

#include "common.h"
#include "CVector.h"

class CEntity;

class CFire {
public:
    u8 m_bIsOngoing;                  // 0x00
    u8 m_bIsScriptFire;               // 0x01
    u8 m_bPropagationFlag;            // 0x02
    u8 m_bAudioSet;                   // 0x03
    u8 m_bUnk04;                      // 0x04
    u8 m_pad05[11];                   // 0x05..0x0F
    CVectorPad m_vecPos;              // 0x10..0x1F
    CEntity* m_pEntity;               // 0x20
    CEntity* m_pSource;               // 0x24
    u32 m_nExtinguishTime;            // 0x28
    u32 m_nStartTime;                 // 0x2C
    u32 m_nNextTimeToAddFlames;       // 0x30
    f32 m_fStrength;                  // 0x34
    f32 m_fWaterExtinguishCountdown;  // 0x38
    u8 m_bExtinguishedWithWater;      // 0x3C
    u8 m_pad3D[3];                    // 0x3D..0x3F

    CFire();
    void ProcessFire();
    void ReportThisFire();
    void Extinguish() __asm__("FUN_002be8d0");
};

class CFireManager {
public:
    u32 m_nTotalFires;                // 0x00
    u8 m_pad04[12];                   // 0x04..0x0F
    CFire m_aFires[40];               // 0x10..0xA0F

    CFireManager();
    s32 GetNextFreeFireIndex();
    void Update();
    s32 IsAnyFireActive();
    CFire* FindNearestFire(const CVector& vecPos, f32* pDistance, s32 bOnlyWithFlames);
    CFire* FindFurthestFire_NeverMindFireMen(const CVector& coords, f32 minRange, f32 maxRange);
    void StartFire(const CVectorPad& pos, f32 size, u8 propagation);
    CFire* StartFire(CEntity* entityOnFire, CEntity* fleeFrom, f32 strength, u8 propagation);
    void ExtinguishPoint(const CVector& point, f32 range);
    s32 ExtinguishPointWithWater(const CVector& point, f32 range);
    s32 StartScriptFire(const CVectorPad& pos, CEntity* target, f32 strength, u8 propagation);
    bool IsScriptFireExtinguish(s16 index);
    void RemoveScriptFire(s16 index);
    void RemoveAllScriptFires();
    void ExtinguishAllFires();
};

#endif /* CFIRE_H */
