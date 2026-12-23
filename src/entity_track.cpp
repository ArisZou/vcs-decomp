#include "common.h"
#include "CAutomobile.h"

extern "C" {
    u8* FindPlayerPed(void) __asm__("FUN_0024a430");
    void CPlayerInfo_MakePlayerSafe(void*, s32) __asm__("FUN_0024a940");
    s32 FloatToInt(f32) __asm__("FUN_0030c984");
    u32 GetCutSceneFinishTime(void*) __asm__("FUN_003773b0");
    void FinishCutscene(void*) __asm__("FUN_00376e98");
    f32 GetPositionAlongSpline(void*) __asm__("FUN_003775c8");
    s32 CCullZones_NoPolice(void) __asm__("FUN_0040d420");
    void CCarCtrl_JoinCarWithRoadSystem(void*) __asm__("FUN_0043b580");
    void SetUpDriver(void*) __asm__("FUN_003e90e8");
    void SetupPassenger(void*, s32) __asm__("FUN_003e91b0");
    void SetAutoPilotTargetEntity(void*, void*, void*) __asm__("FUN_002d1df0");
    s32 IsPedWithinVehicleDropHeight(void*, f32) __asm__("FUN_0021a0d8");
    s32 lua_type(void*, s32) __asm__("FUN_00109970");
    u32 lua_touserdata(void*, s32) __asm__("FUN_00109d48");
    s32 FUN_002dd350(void*, s32);
    void FUN_002dd378(void*, s32);
    void* AllocMemory(s32) __asm__("FUN_002bd148");
    void* OperatorNewArray(s32) __asm__("FUN_002bd178");
    void FreeMemory(void*) __asm__("FUN_002bd1a8");
    void OperatorDeleteArray(void*) __asm__("FUN_002bd1d8");
    void* GetMainHeap(void) __asm__("FUN_002bb658");
    void* FUN_002bca70(void*, void*, s32, s32);
    void FUN_0042bb18(void*, s32);
    void GaragesNode_Init(void*) __asm__("FUN_00410380");
    void GaragesNode_Destroy(void*) __asm__("FUN_00410448");
    void MenuWidget_SetOptionValue(void*, u8) __asm__("FUN_004109d8");
    s32 GaragesNode_LoadFromXml(void) __asm__("FUN_00410ab0");
    void FUN_00473bc0(void);
    void FUN_0017c338(void*);
    void FUN_0017c348(void*);
    void FUN_0017c340(void*);
    void* FUN_0042c0c8(void** param_1, u8* param_2);
    s32 FUN_0042c058(u32* param_1);
}

extern u8 TheCamera[] __asm__("D_006F44D0");
extern u8 gPlayers[] __asm__("D_004E4910");
extern u8 PlayerInFocus __asm__("D_004CD128");
extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern u32 D_004CD690;
extern u32 D_004CD694;
extern u8 D_00717400[];
extern u8* D_0048FB90;
extern void* D_00491F00;
extern void* D_00491F48;

extern "C" {

#ifdef NON_MATCHING
void FUN_004289d0(u8* param_1) {
    if (*(s32*)(param_1 + 0xB4) != 0) {
        u32 t = GetCutSceneFinishTime(TheCamera);
        *(f32*)(param_1 + 0x38) = (f32)t * 0.001f;
        FinishCutscene(TheCamera);
    }
    u8* player = FindPlayerPed();
    u8 idx = PlayerInFocus;
    *(u64*)(player + 0x48) |= 0x80000ULL;
    CPlayerInfo_MakePlayerSafe(gPlayers + (u32)idx * 0x190, 0);
}

void FUN_00428a98(u8* param_1) {
    FloatToInt(*(f32*)(param_1 + 0x38) * 1000.0f);
}

s32 FUN_00428ac0(u8* param_1) {
    if (*(s32*)(param_1 + 0xB4) == 0) {
        return 1;
    }
    return GetPositionAlongSpline(TheCamera) == 1.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_004289d0);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_00428a98);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_00428ac0);
#endif

#ifdef NON_MATCHING
f32 FUN_00428b10(u8* param_1) {
    return (f32)*(u8*)(param_1 + 0x1BE);
}
#else
INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_00428b10);
#endif

f32 FUN_00428b28(u8* param_1) {
    if ((*(u64*)(param_1 + 0x260) & 0x10000000000ULL) != 0) {
        return 50.0f;
    }
    return (f32)*(u8*)(param_1 + 0x1BE) + 5.0f;
}

void FUN_00428b70(CVehicle* veh) {
    u8* player = FindPlayerPed();
    if ((*(u64*)(player + 0x918) & 0x2000000000000ULL) != 0 ||
        ((veh->m_nFlags260 & 0x10000000000ULL) != 0 &&
         (*(s32*)(FindPlayerPed() + 0x920) == 0 ||
          (*(u64*)(FindPlayerPed() + 0x918) & 0x1000000000000ULL) != 0 ||
          CCullZones_NoPolice() != 0))) {
        CAutoPilot* ap = &veh->AutoPilot;
        CCarCtrl_JoinCarWithRoadSystem(veh);
        ap->m_pad4C[0x48] = 0;
        ap->m_nCarMission = 1;
        veh->m_nFlags268 &= ~0x200000ULL;
        if (CCullZones_NoPolice() != 0) {
            ap->m_nCarMission = 0;
        }
    }
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_00428c48);

INCLUDE_ASM("asm/nonmatchings/entity_track", func_0042979C);

#ifdef NON_MATCHING
void FUN_0042a9c8(u8* param_1) {
    *(u32*)(param_1 + 0x1F8) = m_snTimeInMilliseconds;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042a9c8);
#endif

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042a9d8);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042ab40);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042abb0);

#ifdef NON_MATCHING
void FUN_0042ad20(void* param_1) {
    SetUpDriver(param_1);
    SetupPassenger(param_1, 1);
}

void FUN_0042ad50(void* param_1) {
    SetUpDriver(param_1);
    SetupPassenger(param_1, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042ad20);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042ad50);
#endif

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042ad80);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042aea8);

#ifdef NON_MATCHING
void FUN_0042afd8(CVehicle* veh, void* pos) {
    CAutoPilot* ap = &veh->AutoPilot;
    SetAutoPilotTargetEntity(ap, veh, pos);
    ap->m_nCarMission = 15;
    veh->m_nFlags260 |= 0x400000000000ULL;
    ap->m_nCruiseSpeed = ((s8)ap->m_nCruiseSpeed > 6) ? 6 : ap->m_nCruiseSpeed;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042afd8);
#endif

INCLUDE_ASM("asm/nonmatchings/entity_track", func_0042B048);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042b050);

#ifdef NON_MATCHING
s32 FUN_0042b140(u8* param_1) {
    u8* player = FindPlayerPed();
    if (IsPedWithinVehicleDropHeight(player, *(f32*)(param_1 + 0x38)) != 0) {
        u8* ped = *(u8**)(gPlayers + (u32)PlayerInFocus * 0x190);
        s32 wanted = *(s32*)(ped + 0x920);
        if (wanted >= 2 && wanted < 7) {
            return 21;
        }
        return 4;
    }
    return 1;
}

s32 FUN_0042b1c0(void) {
    u8* ped = *(u8**)(gPlayers + (u32)PlayerInFocus * 0x190);
    s32 wanted = *(s32*)(ped + 0x920);
    if (wanted >= 2 && wanted < 7) {
        return 21;
    }
    return 4;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042b140);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042b1c0);
#endif

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042b210);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042b360);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042b670);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042b718);

#ifdef NON_MATCHING
s32 FUN_0042ba38(void* L, s32 idx) {
    s32 ret = 0;
    if (lua_type(L, idx) == 2) {
        ret = (lua_touserdata(L, idx) & 0xFF000000) == 0xA8000000;
    }
    return ret;
}

s32 FUN_0042baa8(void* L, s32 idx) {
    if (FUN_0042ba38(L, idx) != 0) {
        FUN_0042bb18(L, idx);
        return 0;
    }
    if (FUN_002dd350(L, idx) != 0) {
        FUN_002dd378(L, idx);
        return 0;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042ba38);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042baa8);
#endif

INCLUDE_ASM("asm/nonmatchings/entity_track", func_0042BB10);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042bb18);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042bbd0);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042bcb8);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042bdb0);

INCLUDE_ASM("asm/nonmatchings/entity_track", func_0042BEB0);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042beb8);

INCLUDE_ASM("asm/nonmatchings/entity_track", func_0042C008);

#ifdef NON_MATCHING
void* FUN_0042c010(void) {
    u32* p = (u32*)AllocMemory(0x10);
    p[2] = 1;
    ((u8*)p)[4] = 0xFF;
    p[0] = 0;
    ((u8*)p)[7] = 0xFF;
    ((u8*)p)[6] = 0xFF;
    ((u8*)p)[5] = 0xFF;
    p[3] = 0;
    return p;
}

s32 FUN_0042c058(u32* param_1) {
    if (--param_1[2] == 0) {
        if (param_1[3] != 0) {
            FreeMemory((void*)param_1[3]);
        }
        FUN_0042c0c8((void**)param_1, NULL);
        FreeMemory(param_1);
    }
    return 1;
}

void* FUN_0042c0b8(void* param_1, u32* param_2) {
    *(u32*)((u8*)param_1 + 4) = *param_2;
    return param_1;
}

void* FUN_0042c0c8(void** param_1, u8* param_2) {
    if (param_2 == NULL) {
        *param_1 = NULL;
    } else {
        *(s32*)(param_2 + 0x50) += 1;
        *param_1 = param_2;
    }
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042c010);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042c058);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042c0b8);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042c0c8);
#endif

void* FUN_0042c0e8(u8* param_1) {
    return param_1 + 4;
}

u32 FUN_0042c0f0(u8* param_1) {
    u32* p = *(u32**)(param_1 + 0xC);
    u32 v = 0;
    if (p != NULL) {
        v = p[3];
    }
    return v;
}

INCLUDE_ASM("asm/nonmatchings/entity_track", func_0042C108);

void* FUN_0042c118(u32* param_1) {
    if (param_1[0] != 0) {
        for (s32 i = 0; i < (s32)param_1[1]; i++) {
            FUN_0042c058(((u32**)param_1[0])[i]);
            ((u32*)param_1[0])[i] = 0;
        }
        if ((void*)param_1[0] != NULL) {
            OperatorDeleteArray((void*)param_1[0]);
        }
        param_1[0] = 0;
    }
    param_1[2] = 0;
    param_1[1] = 0;
    return param_1;
}

void* FUN_0042c1c0(u32* param_1) {
    param_1[2] = 0;
    param_1[0] = 0;
    param_1[1] = 0;
    return param_1;
}

__asm__(".balign 8\n");

#ifdef NON_MATCHING
s32 FUN_0042c1d8(s32* param_1, u32* param_2) {
    s32 idx = param_1[1];
    if (idx < param_1[2]) {
        ((u32**)param_1[0])[idx] = param_2;
    } else {
        s32 newCap = param_1[2] + 0x10;
        void* buf;
        if (param_1[0] == 0) {
            buf = OperatorNewArray(newCap * 4);
        } else {
            buf = FUN_002bca70(GetMainHeap(), (void*)param_1[0], newCap * 4, 1);
        }
        if (buf == NULL) {
            return -1;
        }
        idx = param_1[1];
        param_1[0] = (s32)buf;
        param_1[2] += 0x10;
        ((u32**)buf)[idx] = param_2;
    }
    param_1[1] = idx + 1;
    param_2[2] = param_2[2] + 1;
    return param_1[1] - 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042c1d8);
#endif

void* FUN_0042c2b8(u32* param_1) {
    param_1[2] = param_1[2] + 1;
    return param_1;
}

__asm__(".balign 8\n");

f32 FUN_0042c2d0(u8* param_1) {
    return *(f32*)(*(u32**)(param_1 + 0xC) + 2);
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/entity_track", func_0042C2E0);

void FUN_0042c2e8(void) {
    D_004CD690 = 0;
    D_004CD694 = 0;
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042c300);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042c440);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042d0f8);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042d338);

#ifdef NON_MATCHING
void FUN_0042d4a0(s32 param_1, s32 param_2) {
    if (param_2 == 0xFFFF && param_1 != 0) {
        u8* p = D_00717400;
        for (s32 i = 0x5F; i != -1; i--) {
            *p = 0;
            *(u32*)(p + 4) = 0;
            p += 0x38;
        }
    }
}

void FUN_0042d4e0(void) {
    FUN_0042d4a0(1, 0xFFFF);
}
#else
INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042d4a0);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042d4e0);
#endif

INCLUDE_ASM("asm/nonmatchings/entity_track", func_0042D500);

#ifdef NON_MATCHING
void* FUN_0042d508(u8* param_1) {
    GaragesNode_Init(param_1);
    *(void**)(param_1 + 0x28) = &D_00491F00;
    if (D_0048FB90 == NULL) {
        FUN_00473bc0();
    }
    FUN_0017c338(D_0048FB90);
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042d508);
#endif

void FUN_0042d568(u8* param_1) {
    *(void**)(param_1 + 0x28) = &D_00491F00;
    GaragesNode_Destroy(param_1);
}

void FUN_0042d590(void) {
    if (D_0048FB90 == NULL) {
        FUN_00473bc0();
    }
    FUN_0017c348(D_0048FB90);
}

void FUN_0042d5d0(void) {
    if (D_0048FB90 == NULL) {
        FUN_00473bc0();
    }
    FUN_0017c348(D_0048FB90);
}

void FUN_0042d610(void) {
    if (D_0048FB90 == NULL) {
        FUN_00473bc0();
    }
    FUN_0017c340(D_0048FB90);
}

s32 FUN_0042d650(void) {
    return GaragesNode_LoadFromXml() != 0;
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/entity_track", func_0042D670);

INCLUDE_ASM("asm/nonmatchings/entity_track", func_0042D790);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042d898);

INCLUDE_ASM("asm/nonmatchings/entity_track", func_0042DA28);

#ifdef NON_MATCHING
s32* FUN_0042db40(s32* param_1) {
    *param_1 = (s32)&D_00491F48;
    param_1[1] &= ~1;
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042db40);
#endif

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042db68);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042dc00);

INCLUDE_ASM("asm/nonmatchings/entity_track", func_0042DE6C);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042de70);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042e238);

#ifdef NON_MATCHING
void FUN_0042e720(u8* param_1) {
    if ((s32)param_1[0x149] < (s32)(param_1[0x148] - 1)) {
        param_1[0x149]++;
    } else {
        param_1[0x149] = 0;
    }
    MenuWidget_SetOptionValue(param_1, param_1[0x149]);
}

void FUN_0042e760(u8* param_1) {
    u8 cur = param_1[0x149];
    if (cur == 0) {
        cur = param_1[0x148];
    }
    param_1[0x149] = cur - 1;
    MenuWidget_SetOptionValue(param_1, param_1[0x149]);
}
#else
INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042e720);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042e760);
#endif

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042e790);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042e8a8);

INCLUDE_ASM("asm/nonmatchings/entity_track", FUN_0042fff0);

}
