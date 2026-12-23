#include "CEventList.h"
#include "CEntity.h"
#include "CPed.h"
#include "CPlayerInfo.h"
#include "CWanted.h"

extern "C" {
    extern CEvent D_00511960[NUMEVENTS];
    extern s32 D_004CD430;
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern s32 D_00489F84;
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
    extern const char D_004B0548[];
    extern const char D_004B0580[];

    s32 GetPedRef(CEntity* ent) __asm__("FUN_00288220");
    s32 GetVehicleRef(CEntity* ent) __asm__("FUN_00288270");
    s32 GetObjectRef(CEntity* ent) __asm__("FUN_002882c0");
    void DPRINT(const char* msg) __asm__("FUN_00473dc8");
    void CEntity_RegisterReference(CEntity* ent, CEntity** ref) __asm__("FUN_0036d480");
    CPed* FindPlayerPed(void) __asm__("FUN_0024a430");
    void CHudSetHelpMessage(const char* text, s16 a, u32 duration, s16 b) __asm__("FUN_0025d090");
    void FindPlayerCoors(CVectorPad* out) __asm__("FUN_0024a150");
    s32 CWanted_WorkOutPolicePresence(f32 radius, const CVectorPad* pos) __asm__("FUN_003aafb0");
    void CWanted_RegisterCrimeImmediately(CWanted* wanted, s32 crime, const CVectorPad* pos, CEntity* id, s32 copsDontCare) __asm__("FUN_003aab08");
    void CWanted_RegisterCrime(CWanted* wanted, s32 crime, const CVectorPad* pos, CEntity* id, s32 copsDontCare) __asm__("FUN_003aaad8");
    void CPed_SetWantedLevelNoDrop(CPed* ped, s32 level) __asm__("FUN_002379e0");

    void CEventList_Initialise(void) __asm__("FUN_002791d0");
    void CEventList_Update(void) __asm__("FUN_00279240");
    void CEventList_RegisterEvent(s32 type, s32 entityType, CEntity* ent, CEntity* criminal, s32 timeout) __asm__("FUN_002792c0");
    void CEventList_RegisterEventAtPos(s32 type, const CVectorPad* posn, s32 timeout) __asm__("FUN_002794d8");
    s32 CEventList_GetEvent(s32 type, s32* event) __asm__("FUN_00279630");
    void FUN_00279670(s32 event);
    s32 CEventList_FindClosestEvent(s32 type, const CVectorPad* posn, s32* event) __asm__("FUN_002796a0");
    void CEventList_ReportCrimeForEvent(s32 type, CEntity* crimeId, s32 copsDontCare) __asm__("FUN_00279768");
    void CEventList_ResetEvents(s32 init, s32 prio) __asm__("FUN_00279a50");
    void CEventList_ClearAllEvents(void) __asm__("FUN_00279a90");
}

static inline f32 VecMag(CVectorPad v) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(v.x * v.x + v.y * v.y + v.z * v.z));
    return res;
}

static inline void CopyVecPad(CVectorPad& dst, const CVectorPad& src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    dst.pad = src.pad;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CEventList_Initialise(void) {
    CEvent* e = D_00511960;
    do {
        e->type = EVENT_NULL;
        e->entityType = EVENT_ENTITY_NONE;
        e->entityRef = 0;
        CopyVecPad(e->posn, CVectorPad(0.0f, 0.0f, 0.0f));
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
void CEventList_Update(void) {
    u32 now = m_snTimeInMilliseconds;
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
void CEventList_RegisterEvent(s32 type, s32 entityType, CEntity* ent, CEntity* criminal, s32 timeout) {
    s32 ref;
    switch (entityType) {
    case EVENT_ENTITY_PED:
        ref = GetPedRef(ent);
        break;
    case EVENT_ENTITY_VEHICLE:
        ref = GetVehicleRef(ent);
        break;
    case EVENT_ENTITY_OBJECT:
        ref = GetObjectRef(ent);
        break;
    default:
        ref = 0;
        DPRINT(D_004B0548);
        break;
    }

    s32 i;
    bool found = false;
    for (i = 0; i < NUMEVENTS && !found; i++) {
        if (D_00511960[i].type == type &&
            D_00511960[i].entityType == entityType &&
            D_00511960[i].entityRef == ref) {
            D_00511960[i].timeout = m_snTimeInMilliseconds + timeout;
            found = true;
        }
    }
    if (found) {
        return;
    }

    for (i = D_004CD430; i < NUMEVENTS && D_00511960[i].type != EVENT_NULL; i++) {}
    if (i < NUMEVENTS) {
        D_004CD430 = i;
        D_00511960[i].type = type;
        D_00511960[i].entityType = entityType;
        D_00511960[i].timeout = m_snTimeInMilliseconds + timeout;
        D_00511960[i].entityRef = ref;
        D_00511960[i].posn = ent->GetPosition();
        D_00511960[i].criminal = criminal;
        if (D_00511960[i].criminal != NULL) {
            CEntity_RegisterReference(D_00511960[i].criminal, &D_00511960[i].criminal);
        }
        if (type == EVENT_GUNSHOT) {
            D_00511960[i].state = EVENT_STATE_CLEAR;
        } else {
            D_00511960[i].state = EVENT_STATE_0;
        }
    }

    if (criminal == FindPlayerPed()) {
        CEventList_ReportCrimeForEvent(type, ent, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist", FUN_002792c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CEventList_RegisterEventAtPos(s32 type, const CVectorPad* posn, s32 timeout) {
    s32 i;
    for (i = 0; i < NUMEVENTS; i++) {
        if (D_00511960[i].type == type &&
            D_00511960[i].posn.x == posn->x &&
            D_00511960[i].posn.y == posn->y &&
            D_00511960[i].posn.z == posn->z &&
            D_00511960[i].entityType == EVENT_ENTITY_NONE) {
            D_00511960[i].timeout = m_snTimeInMilliseconds + timeout;
            return;
        }
    }

    for (i = D_004CD430; i < NUMEVENTS && D_00511960[i].type != EVENT_NULL; i++) {}
    if (i < NUMEVENTS) {
        D_004CD430 = i;
        D_00511960[i].type = type;
        D_00511960[i].entityType = EVENT_ENTITY_NONE;
        D_00511960[i].timeout = m_snTimeInMilliseconds + timeout;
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

#ifdef NON_MATCHING
s32 CEventList_GetEvent(s32 type, s32* event) {
    for (s32 i = 0; i < NUMEVENTS; i++) {
        if (D_00511960[i].type == type) {
            *event = i;
            return 1;
        }
    }
    return 0;
}
#else
extern "C" s32 FUN_00279630(s32 type, s32* event) {
    for (s32 i = 0; i < NUMEVENTS; i++) {
        if (D_00511960[i].type == type) {
            *event = i;
            return 1;
        }
    }
    return 0;
}
#endif

void FUN_00279670(s32 event) {
    CEvent* e = &D_00511960[event];
    if (e->state != EVENT_STATE_CANDELETE) {
        e->state = EVENT_STATE_CLEAR;
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CEventList_FindClosestEvent(s32 type, const CVectorPad* posn, s32* event) {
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
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CEventList_ReportCrimeForEvent(s32 type, CEntity* crimeId, s32 copsDontCare) {
    s32 crime;
    switch (type) {
    case EVENT_RUN_REDLIGHT: crime = CRIME_RUN_REDLIGHT; break;
    case EVENT_SHOOT_PED: crime = CRIME_SHOOT_PED; break;
    case EVENT_SHOOT_COP: crime = CRIME_SHOOT_COP; break;
    case EVENT_STEAL_CAR: crime = CRIME_STEAL_CAR; break;
    case EVENT_ASSAULT: crime = CRIME_HIT_PED; break;
    case EVENT_ASSAULT_POLICE: crime = CRIME_HIT_COP; break;
    case EVENT_GUNSHOT: crime = CRIME_POSSESSION_GUN; break;
    case EVENT_HIT_AND_RUN: crime = CRIME_RUNOVER_PED; break;
    case EVENT_HIT_AND_RUN_COP: crime = CRIME_RUNOVER_COP; break;
    case EVENT_PED_SET_ON_FIRE: crime = CRIME_PED_BURNED; break;
    case EVENT_COP_SET_ON_FIRE: crime = CRIME_COP_BURNED; break;
    case EVENT_CAR_SET_ON_FIRE: crime = CRIME_VEHICLE_BURNED; break;
    case EVENT_EXPLOSION: crime = CRIME_EXPLOSION; break;
    case EVENT_ASSAULT_NASTYWEAPON: crime = CRIME_HIT_PED_NASTYWEAPON; break;
    case EVENT_ASSAULT_NASTYWEAPON_POLICE: crime = CRIME_HIT_COP_NASTYWEAPON; break;
    default: crime = CRIME_NONE; break;
    }

    if (crime == CRIME_HIT_PED && IsPedPointerValid(static_cast<CPed*>(crimeId))) {
        CPed* playerPed = FindPlayerPed();
        if (playerPed->m_nWantedLevel == 0) {
            CPed* ped = static_cast<CPed*>(crimeId);
            if (ped->bBeingChasedByPolice) {
                ped->bBeingChasedByPolice = 0;
                if (ped->DyingOrDead()) {
                    return;
                }
                CHudSetHelpMessage(D_004B0580, -1, 4000, -1);
                gPlayers[PlayerInFocus].m_nMoney += 50;
                return;
            }
        }
    }

    if (crime == CRIME_NONE) {
        return;
    }

    CPed* playerPed = FindPlayerPed();
    CVectorPad playerPedCoors = playerPed->GetPosition();
    CVectorPad playerCoors;
    FindPlayerCoors(&playerCoors);

    bool immediately = false;
    if (CWanted_WorkOutPolicePresence(14.0f, &playerCoors) != 0) {
        immediately = true;
    } else if (((u32)(crime - 4) < 2 || crime == CRIME_COP_BURNED || crime == CRIME_VEHICLE_BURNED) && D_00489F84 != 0) {
        immediately = true;
    }

    if (immediately) {
        CWanted_RegisterCrimeImmediately(FindPlayerPed()->GetWanted(), crime, &playerPedCoors, crimeId, copsDontCare);
        CPed_SetWantedLevelNoDrop(FindPlayerPed(), 1);
    } else {
        CWanted_RegisterCrime(FindPlayerPed()->GetWanted(), crime, &playerPedCoors, crimeId, copsDontCare);
    }

    if (type == EVENT_ASSAULT_POLICE) {
        CPed_SetWantedLevelNoDrop(FindPlayerPed(), 1);
    }
    if (type == EVENT_SHOOT_COP || type == EVENT_ASSAULT_NASTYWEAPON_POLICE) {
        CPed_SetWantedLevelNoDrop(FindPlayerPed(), 2);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist", FUN_00279768);
#endif

#ifdef NON_MATCHING
void CEventList_ResetEvents(s32 init, s32 prio) {
    if (prio == 0xFFFF && init != 0) {
        s32 i = NUMEVENTS - 1;
        do {
            i--;
        } while (i != -1);
    }
}
#else
extern "C" void FUN_00279a50(s32 init, s32 prio) {
    if (prio == 0xFFFF && init != 0) {
        s32 i = NUMEVENTS - 1;
        do {
            i--;
        } while (i != -1);
    }
}
#endif

#ifdef NON_MATCHING
void CEventList_ClearAllEvents(void) {
    CEventList_ResetEvents(1, 0xFFFF);
}
#else
extern "C" void FUN_00279a90(void) {
    FUN_00279a50(1, 0xFFFF);
}
#endif

INCLUDE_ASM("asm/nonmatchings/eventlist", func_00279AB0);
