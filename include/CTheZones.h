#ifndef CTHEZONES_H
#define CTHEZONES_H

#include "common.h"

struct CZone {
    union {
        char name[8];
        u64 name64;
    };
    f32 minx;
    f32 miny;
    f32 minz;
    f32 maxx;
    f32 maxy;
    f32 maxz;
    s32 type;
    s32 level;
    u16 zoneinfoDay;
    u16 zoneinfoNight;
    CZone* child;
    CZone* parent;
    CZone* next;
}; // size 0x38

struct CZoneInfo {
    u16 carDensity;         // 0x00
    u16 carThreshold[13];   // 0x02..0x1A
    u16 copThreshold[9];    // 0x1C..0x2C
    u16 gangPedDensity;     // 0x2E
    u16 pedDensity;         // 0x30
    u16 pedThreshold[9];    // 0x32..0x42
    u16 copPedDensity;      // 0x44
    u16 pedGroup;           // 0x46
}; // size 0x48

struct CVectorPad;

struct CTheZones {
    s32 m_CurrLevel;                // 0x00
    u16 FindIndex;                  // 0x04
    u16 pad_06;                     // 0x06
    u32 m_CurrZoneIndex;            // 0x08
    CZone* NavigationZoneArray;     // 0x0C
    CZone* InfoZoneArray;           // 0x10
    CZoneInfo* ZoneInfoArray;       // 0x14
    u16 TotalNumberOfNavigationZones; // 0x18
    u16 TotalNumberOfInfoZones;     // 0x1A
    u32 pad_1c;                     // 0x1C
    CZone* MapZoneArray;            // 0x20
    u16 AudioZoneArray[36];         // 0x24..0x6B
    u16 TotalNumberOfMapZones;      // 0x6C
    u16 NumberOfAudioZones;         // 0x6E

    s32 PointLiesWithinZone(const CVectorPad* pos, CZone* zone) __asm__("FUN_00367528");
    s16 FindAudioZone(const CVectorPad* pos) __asm__("FUN_00368678");
};

#endif
