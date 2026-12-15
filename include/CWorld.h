#ifndef CWORLD_H
#define CWORLD_H

#include "common.h"

class CEntity;
struct CColPoint;

class CWorld {
public:
    static s32 GetIsLineOfSightClear(const CVectorPad* p1, const CVectorPad* p2, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 doSeeThroughCheck, s32 ignoreSomeObjects = 0, s32 ignoreCameraObjects = 0) __asm__("FUN_0018fc88");
    static s32 ProcessVerticalLine(f32 z, const CVectorPad* pos, CColPoint* outColPoint, CEntity** outEntity, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 seeThrough, void* poly, s32 ignore) __asm__("FUN_001921a0");
};

#endif /* CWORLD_H */
