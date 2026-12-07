#ifndef WAYPOINTS_H
#define WAYPOINTS_H

#include "common.h"
#include "CVector.h"

struct CWaypointTrail {
    u16 count;
    u16 pad;
    f32 pos[32][2];
    f32 timer[32];
};

struct sRadarTrace {
    u32 m_nColor;           // 0x00
    s32 m_eBlipType;        // 0x04
    s32 m_nEntityHandle;    // 0x08
    s32 m_unk0C;            // 0x0C
    CVectorPad m_vecPos;    // 0x10
    u64 m_bUnused0 : 1;     // 0x20 bit 0
    u64 m_bDim : 1;         // 0x20 bit 1
    u64 m_bInUse : 1;       // 0x20 bit 2
    u64 m_bShortRange : 1;  // 0x20 bit 3
    u64 m_bFriendly : 1;    // 0x20 bit 4
    u64 m_eBlipDisplay : 3; // 0x20 bits 5..7
    f32 m_fRadius;          // 0x24
    u8 m_nScale;            // 0x28
    u8 m_nSprite;           // 0x29
    u16 m_BlipIndex;        // 0x2A
    u8 m_nLegend;           // 0x2C
    u8 m_pad2D[3];          // 0x2D..0x2F
};

struct CRadar {
    s32 GetBlipIndex(s32 thread) __asm__("FUN_00110e78");
    void SetRadarRange(f32 range) __asm__("FUN_00111128");
    s32 SetCoordBlip(s32 type, CVector* pos, s32 colour, s32 display) __asm__("FUN_00114f00");
    s32 SetShortRangeCoordBlip(s32 type, CVector* pos, s32 colour, s32 display) __asm__("FUN_00115150");
    s32 SetEntityBlip(s32 type, s32 handle, s32 colour, s32 display) __asm__("FUN_001151e0");
    void ClearBlip(s32 blip) __asm__("FUN_001153b0");
    void ClearAllBlips(void) __asm__("FUN_00115430");
    void ChangeBlipColour(s32 blip, s32 colour) __asm__("FUN_001154c8");
    void ChangeBlipBrightness(s32 blip, s32 bright) __asm__("FUN_00115518");
    void ChangeBlipDisplay(s32 blip, s32 display) __asm__("FUN_00115590");
    void ChangeBlipScale(s32 blip, s32 scale) __asm__("FUN_001155e8");
    void SetBlipSprite(s32 blip, s32 sprite) __asm__("FUN_00115650");
};

#endif
