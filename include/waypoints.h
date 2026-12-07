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
