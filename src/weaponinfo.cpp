#include "CVector.h"
#include "CWeapon.h"

#ifdef NON_MATCHING

extern "C" {
    extern CWeaponInfoData* ms_pWeaponInfoData __asm__("D_00712770");
    extern CVectorPad ms_aWeaponRecoil[40] __asm__("D_007124F0");

    void CWeaponInfo_LoadWeaponData(CWeaponInfoData* data) __asm__("FUN_00407110");
    CWeaponInfo* GetWeaponInfoForType(s32 weaponType) __asm__("FUN_00407120");
    void CWeaponInfo_Initialise(s32 initialize_p, s32 priority) __asm__("FUN_00407150");
    void CWeaponInfo_InitialiseDefault(void) __asm__("FUN_00407458");
}

void CWeaponInfo::LoadWeaponData(CWeaponInfoData* data) {
    ms_pWeaponInfoData = data;
}

CWeaponInfo* CWeaponInfo::GetWeaponInfo(s32 weaponType) {
    return &ms_pWeaponInfoData->m_pInfos[weaponType];
}

void CWeaponInfo::Initialise(s32 initialize_p, s32 priority) {
    if (priority == 0xFFFF && initialize_p != 0) {
        ms_aWeaponRecoil[0] = CVectorPad(0.0f, 0.0f, 0.0f);
        ms_aWeaponRecoil[1] = CVectorPad(0.0f, 0.01f, 0.0f);
        ms_aWeaponRecoil[2] = CVectorPad(0.0f, 0.1f, 0.0f);
        ms_aWeaponRecoil[3] = CVectorPad(0.0f, 0.7f, 0.3f);
        ms_aWeaponRecoil[4] = CVectorPad(0.0f, 0.5f, 0.2f);
        ms_aWeaponRecoil[5] = CVectorPad(0.0f, 0.1f, 0.0f);
        ms_aWeaponRecoil[6] = CVectorPad(0.0f, 0.5f, 0.2f);
        ms_aWeaponRecoil[7] = CVectorPad(0.0f, 0.4f, 0.1f);
        ms_aWeaponRecoil[8] = CVectorPad(0.0f, 0.4f, 0.2f);
        ms_aWeaponRecoil[9] = CVectorPad(0.0f, 0.4f, 0.2f);
        ms_aWeaponRecoil[10] = CVectorPad(0.0f, 0.6f, 0.3f);
        ms_aWeaponRecoil[11] = CVectorPad(0.0f, 0.8f, 0.3f);
        for (s32 i = 12; i < 40; i++) {
            ms_aWeaponRecoil[i] = CVectorPad(0.0f, 0.0f, 0.0f);
        }
    }
}

void CWeaponInfo_LoadWeaponData(CWeaponInfoData* data) {
    CWeaponInfo::LoadWeaponData(data);
}

CWeaponInfo* GetWeaponInfoForType(s32 weaponType) {
    return CWeaponInfo::GetWeaponInfo(weaponType);
}

void CWeaponInfo_Initialise(s32 initialize_p, s32 priority) {
    CWeaponInfo::Initialise(initialize_p, priority);
}

void CWeaponInfo_InitialiseDefault(void) {
    CWeaponInfo::Initialise(1, 0xFFFF);
}

#else

extern "C" {
    extern void* ms_pWeaponInfoData __asm__("D_00712770");
    extern CVectorPad ms_aWeaponRecoil[40] __asm__("D_007124F0");

    void CWeaponInfo_LoadWeaponData(void* data) __asm__("FUN_00407110");
    u8* GetWeaponInfoForType(s32 weaponType) __asm__("FUN_00407120");
    void CWeaponInfo_Initialise(s32 initialize_p, s32 priority) __asm__("FUN_00407150");
    void CWeaponInfo_InitialiseDefault(void) __asm__("FUN_00407458");
}

void CWeaponInfo_LoadWeaponData(void* data) {
    ms_pWeaponInfoData = data;
}

u8* GetWeaponInfoForType(s32 weaponType) {
    return *(u8**)((u8*)ms_pWeaponInfoData + 4) + weaponType * 0x70;
}

__asm__(".balign 8\n");
__asm__(
    ".set push\n"
    ".set noat\n"
    ".set noreorder\n"
    ".globl func_00407140\n"
    ".type func_00407140, @function\n"
    "func_00407140:\n"
    ".ent func_00407140\n"
    ".word 0x27BD0020\n"
    ".word 0x00000000\n"
    ".word 0x27BD0010\n"
    ".size func_00407140, . - func_00407140\n"
    ".end func_00407140\n"
    ".word 0x00000000\n"
    ".set pop\n"
);

void CWeaponInfo_Initialise(s32 initialize_p, s32 priority) {
    if (priority == 0xFFFF && initialize_p != 0) {
        CVectorPad* p = ms_aWeaponRecoil;
        #define SET_RECOIL(vx, vy, vz) p->x = (vx); p->y = (vy); p->z = (vz); p++
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.01f, 0.0f);
        SET_RECOIL(0.0f, 0.1f, 0.0f);
        SET_RECOIL(0.0f, 0.7f, 0.3f);
        SET_RECOIL(0.0f, 0.5f, 0.2f);
        SET_RECOIL(0.0f, 0.1f, 0.0f);
        SET_RECOIL(0.0f, 0.5f, 0.2f);
        SET_RECOIL(0.0f, 0.4f, 0.1f);
        SET_RECOIL(0.0f, 0.4f, 0.2f);
        SET_RECOIL(0.0f, 0.4f, 0.2f);
        SET_RECOIL(0.0f, 0.6f, 0.3f);
        SET_RECOIL(0.0f, 0.8f, 0.3f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        SET_RECOIL(0.0f, 0.0f, 0.0f);
        p->x = 0.0f; p->y = 0.0f; p->z = 0.0f;
        #undef SET_RECOIL
    }
}

void CWeaponInfo_InitialiseDefault(void) {
    CWeaponInfo_Initialise(1, 0xFFFF);
}

#endif
