#ifndef CEVENTLIST_H
#define CEVENTLIST_H

#include "common.h"
#include "CVector.h"

class CEntity;

enum eEventType {
    EVENT_NULL = 0,
    EVENT_ASSAULT = 1,
    EVENT_RUN_REDLIGHT = 2,
    EVENT_ASSAULT_POLICE = 3,
    EVENT_GUNSHOT = 4,
    EVENT_INJURED_PED = 5,
    EVENT_DEAD_PED = 6,
    EVENT_FIRE = 7,
    EVENT_STEAL_CAR = 8,
    EVENT_HIT_AND_RUN = 9,
    EVENT_HIT_AND_RUN_COP = 10,
    EVENT_SHOOT_PED = 11,
    EVENT_SHOOT_COP = 12,
    EVENT_EXPLOSION = 13,
    EVENT_PED_SET_ON_FIRE = 14,
    EVENT_COP_SET_ON_FIRE = 15,
    EVENT_CAR_SET_ON_FIRE = 16,
    EVENT_ASSAULT_NASTYWEAPON = 17,
    EVENT_ASSAULT_NASTYWEAPON_POLICE = 18
};

enum eEventEntity {
    EVENT_ENTITY_NONE = 0,
    EVENT_ENTITY_PED = 1,
    EVENT_ENTITY_VEHICLE = 2,
    EVENT_ENTITY_OBJECT = 3
};

enum {
    EVENT_STATE_0 = 0,
    EVENT_STATE_CANDELETE = 1,
    EVENT_STATE_CLEAR = 2
};

struct CEvent {
    s32 type;           // 0x00
    s32 entityType;     // 0x04
    s32 entityRef;      // 0x08
    CEntity* criminal;  // 0x0C
    CVectorPad posn;    // 0x10..0x1F
    u32 timeout;        // 0x20
    s32 state;          // 0x24
    s32 pad[2];         // 0x28..0x2F
};

#define NUMEVENTS 64

#endif /* CEVENTLIST_H */
