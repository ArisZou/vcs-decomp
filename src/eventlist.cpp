#include "CEventList.h"
#include "CEntity.h"

extern "C" {
    extern CEvent D_00511960[NUMEVENTS];
    extern s32 D_004CD430;
    extern u32 D_004CD104;
    extern s32 D_00489F84;
    extern u8 D_004CD128;
    extern u8 D_004E4910[];
    extern const char D_004B0548[];
    extern const char D_004B0580[];

    s32 FUN_00288220(CEntity* ent);
    s32 FUN_00288270(CEntity* ent);
    s32 FUN_002882c0(CEntity* ent);
    void FUN_00473dc8(const char* msg);
    void FUN_0036d480(CEntity* ent, CEntity** ref);
    CEntity* FUN_0024a430(void);
    s32 FUN_0020c348(CEntity* ent);
    void FUN_0025d090(const char* text, s32 a1, s32 a2, s32 a3);
    void FUN_0024a150(CVectorPad* out);
    s32 FUN_003aafb0(f32 radius, CVectorPad* pos);
    void FUN_003aab08(void* wanted, s32 crime, CVectorPad* pos, CEntity* id, s32 copsDontCare);
    void FUN_003aaad8(void* wanted, s32 crime, CVectorPad* pos, CEntity* id, s32 copsDontCare);
    void FUN_002379e0(CEntity* ped, s32 level);

    void FUN_002791d0(void);
    void FUN_00279240(void);
    void FUN_002792c0(s32 type, s32 entityType, CEntity* ent, CEntity* criminal, s32 timeout);
    void FUN_002794d8(s32 type, const CVectorPad* posn, s32 timeout);
    s32 FUN_00279630(s32 type, s32* event);
    void FUN_00279670(s32 event);
    s32 FUN_002796a0(s32 type, const CVectorPad* posn, s32* event);
    void FUN_00279768(s32 type, CEntity* crimeId, s32 copsDontCare);
    void FUN_00279a50(s32 init, s32 prio);
    void FUN_00279a90(void);
}

static inline CVectorPad operator-(const CVectorPad& a, const CVectorPad& b) {
    CVectorPad r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline f32 VecMag(CVectorPad v) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(v.x * v.x + v.y * v.y + v.z * v.z));
    return res;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_002791d0(void) {
    CEvent* e = D_00511960;
    do {
        e->type = EVENT_NULL;
        e->entityType = EVENT_ENTITY_NONE;
        e->entityRef = 0;
        e->posn.x = 0.0f;
        e->posn.y = 0.0f;
        e->posn.z = 0.0f;
        e->timeout = 0;
        e->state = EVENT_STATE_0;
        e++;
    } while (e < &D_00511960[NUMEVENTS]);
    D_004CD430 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist", FUN_002791d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00279240(void) {
    u32 now = D_004CD104;
    D_004CD430 = 0;
    CEvent* e = D_00511960;
    do {
        if (e->type != EVENT_NULL) {
            if (now > e->timeout || e->state == EVENT_STATE_CANDELETE) {
                e->type = EVENT_NULL;
                e->state = EVENT_STATE_0;
            }
            if (e->state == EVENT_STATE_CLEAR) {
                e->state = EVENT_STATE_CANDELETE;
            }
        }
        e++;
    } while (e < &D_00511960[NUMEVENTS]);
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist", FUN_00279240);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_002792c0(s32 type, s32 entityType, CEntity* ent, CEntity* criminal, s32 timeout) {
    s32 ref;
    switch (entityType) {
    case EVENT_ENTITY_PED:
        ref = FUN_00288220(ent);
        break;
    case EVENT_ENTITY_VEHICLE:
        ref = FUN_00288270(ent);
        break;
    case EVENT_ENTITY_OBJECT:
        ref = FUN_002882c0(ent);
        break;
    default:
        FUN_00473dc8(D_004B0548);
        ref = 0;
        break;
    }

    s32 i;
    bool found = false;
    u32 newTimeout = D_004CD104 + timeout;
    for (i = 0; i < NUMEVENTS && !found; i++) {
        if (D_00511960[i].type == type &&
            D_00511960[i].entityType == entityType &&
            D_00511960[i].entityRef == ref) {
            D_00511960[i].timeout = newTimeout;
            found = true;
        }
    }
    if (found) {
        return;
    }

    for (i = D_004CD430; i < NUMEVENTS; i++) {
        if (D_00511960[i].type == EVENT_NULL) {
            D_004CD430 = i;
            break;
        }
    }
    if (i < NUMEVENTS) {
        D_00511960[i].type = type;
        D_00511960[i].entityType = entityType;
        D_00511960[i].timeout = D_004CD104 + timeout;
        D_00511960[i].entityRef = ref;
        D_00511960[i].posn = ent->GetPosition();
        D_00511960[i].criminal = criminal;
        if (D_00511960[i].criminal != NULL) {
            FUN_0036d480(D_00511960[i].criminal, &D_00511960[i].criminal);
        }
        if (type == EVENT_GUNSHOT) {
            D_00511960[i].state = EVENT_STATE_CLEAR;
        } else {
            D_00511960[i].state = EVENT_STATE_0;
        }
    }

    if (criminal == FUN_0024a430()) {
        FUN_00279768(type, ent, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist", FUN_002792c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_002794d8(s32 type, const CVectorPad* posn, s32 timeout) {
    s32 i;
    for (i = 0; i < NUMEVENTS; i++) {
        if (D_00511960[i].type == type &&
            D_00511960[i].posn.x == posn->x &&
            D_00511960[i].posn.y == posn->y &&
            D_00511960[i].posn.z == posn->z &&
            D_00511960[i].entityType == EVENT_ENTITY_NONE) {
            D_00511960[i].timeout = D_004CD104 + timeout;
            return;
        }
    }

    for (i = D_004CD430; i < NUMEVENTS; i++) {
        if (D_00511960[i].type == EVENT_NULL) {
            D_004CD430 = i;
            break;
        }
    }
    if (i < NUMEVENTS) {
        D_00511960[i].type = type;
        D_00511960[i].entityType = EVENT_ENTITY_NONE;
        D_00511960[i].timeout = D_004CD104 + timeout;
        D_00511960[i].posn = *posn;
        D_00511960[i].entityRef = 0;
        if (type == EVENT_GUNSHOT) {
            D_00511960[i].state = EVENT_STATE_CLEAR;
        } else {
            D_00511960[i].state = EVENT_STATE_0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist", FUN_002794d8);
#endif

s32 FUN_00279630(s32 type, s32* event) {
    for (s32 i = 0; i < NUMEVENTS; i++) {
        if (D_00511960[i].type == type) {
            *event = i;
            return 1;
        }
    }
    return 0;
}

__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00279670(s32 event) {
    if (D_00511960[event].state != EVENT_STATE_CANDELETE) {
        D_00511960[event].state = EVENT_STATE_CLEAR;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist", FUN_00279670);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_002796a0(s32 type, const CVectorPad* posn, s32* event) {
    s32 found = 0;
    f32 mindist = 60.0f;

    for (s32 i = 0; i < NUMEVENTS; i++) {
        if (D_00511960[i].type != type) {
            continue;
        }
        CVectorPad diff = *posn - D_00511960[i].posn;
        f32 dist = VecMag(diff);
        if (dist < mindist) {
            mindist = dist;
            found = 1;
            *event = i;
        }
    }
    return found;
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist", FUN_002796a0);
#endif

#ifdef NON_MATCHING
void FUN_00279768(s32 type, CEntity* crimeId, s32 copsDontCare) {
    s32 crime;
    switch (type) {
    case EVENT_ASSAULT: crime = 2; break;
    case EVENT_RUN_REDLIGHT: crime = 7; break;
    case EVENT_ASSAULT_POLICE: crime = 3; break;
    case EVENT_GUNSHOT: crime = 1; break;
    case EVENT_STEAL_CAR: crime = 6; break;
    case EVENT_HIT_AND_RUN: crime = 10; break;
    case EVENT_HIT_AND_RUN_COP: crime = 11; break;
    case EVENT_SHOOT_PED: crime = 4; break;
    case EVENT_SHOOT_COP: crime = 5; break;
    case EVENT_EXPLOSION: crime = 17; break;
    case EVENT_PED_SET_ON_FIRE: crime = 13; break;
    case EVENT_COP_SET_ON_FIRE: crime = 14; break;
    case EVENT_CAR_SET_ON_FIRE: crime = 15; break;
    case EVENT_ASSAULT_NASTYWEAPON: crime = 18; break;
    case EVENT_ASSAULT_NASTYWEAPON_POLICE: crime = 19; break;
    default: crime = 0; break;
    }

    if (crime == 2 && FUN_0020c348(crimeId)) {
        u8* playerPed = (u8*)FUN_0024a430();
        if (*(s32*)(playerPed + 0x920) == 0) {
            u8* ped = (u8*)crimeId;
            u64 flags = *(u64*)(ped + 0x1C8);
            if ((flags & 0x40000000000ULL) != 0) {
                *(u64*)(ped + 0x1C8) = flags & ~0x40000000000ULL;
                s32 pedState = *(s32*)(ped + 0x8C4);
                if (pedState == 0x39 || pedState == 0x3A) {
                    return;
                }
                FUN_0025d090(D_004B0580, -1, 4000, -1);
                *(s32*)(D_004E4910 + (u32)D_004CD128 * 0x190 + 0xBC) += 50;
                return;
            }
        }
    }

    if (crime == 0) {
        return;
    }

    CEntity* playerPed = FUN_0024a430();
    CVectorPad playerPedCoors = playerPed->GetPosition();
    CVectorPad playerCoors;
    FUN_0024a150(&playerCoors);

    bool immediately = false;
    if (FUN_003aafb0(14.0f, &playerCoors) != 0) {
        immediately = true;
    } else if (((u32)(crime - 4) < 2 || crime == 14 || crime == 15) && D_00489F84 != 0) {
        immediately = true;
    }

    if (immediately) {
        FUN_003aab08((u8*)FUN_0024a430() + 0x900, crime, &playerPedCoors, crimeId, copsDontCare);
        FUN_002379e0(FUN_0024a430(), 1);
    } else {
        FUN_003aaad8((u8*)FUN_0024a430() + 0x900, crime, &playerPedCoors, crimeId, copsDontCare);
    }

    if (type == EVENT_ASSAULT_POLICE) {
        FUN_002379e0(FUN_0024a430(), 1);
    }
    if (type == EVENT_SHOOT_COP || type == EVENT_ASSAULT_NASTYWEAPON_POLICE) {
        FUN_002379e0(FUN_0024a430(), 2);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist", FUN_00279768);
#endif

void FUN_00279a50(s32 init, s32 prio) {
    if (prio == 0xFFFF && init != 0) {
        s32 i = NUMEVENTS - 1;
        do {
            i--;
        } while (i != -1);
    }
}

void FUN_00279a90(void) {
    FUN_00279a50(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/eventlist", func_00279AB0);
