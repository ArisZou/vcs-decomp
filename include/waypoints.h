#ifndef WAYPOINTS_H
#define WAYPOINTS_H

#include "common.h"

struct CWaypointTrail {
    u16 count;
    u16 pad;
    f32 pos[32][2];
    f32 timer[32];
};

#endif
