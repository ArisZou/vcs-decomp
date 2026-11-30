#ifndef CCULLZONES_H
#define CCULLZONES_H

#include "common.h"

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
