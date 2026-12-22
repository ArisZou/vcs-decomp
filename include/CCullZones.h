#ifndef CCULLZONES_H
#define CCULLZONES_H

#include "common.h"

enum eCullZoneAttributes {
    ATTRZONE_CAMCLOSEIN = 1,
    ATTRZONE_STAIRS = 2,
    ATTRZONE_1STPERSON = 4,
    ATTRZONE_NORAIN = 8,
    ATTRZONE_NOPOLICE = 0x10,
    ATTRZONE_NOTCULLZONE = 0x20,
    ATTRZONE_DOINEEDCOLLISION = 0x40,
    ATTRZONE_SUBWAYVISIBLE = 0x80,
    ATTRZONE_POLICEABANDONCARS = 0x100,
    ATTRZONE_ROOMFORAUDIO = 0x200,
    ATTRZONE_WATERFUDGE = 0x400,
};

struct CCullZone {
    s16 minx;
    s16 maxx;
    s16 miny;
    s16 maxy;
    s16 minz;
    s16 maxz;
    s16 flags;
    s16 wantedLevelDrop;
};

#endif /* CCULLZONES_H */
