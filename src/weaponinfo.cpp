#include "CVector.h"
#include "CWeapon.h"

#ifdef NON_MATCHING

extern "C" {
    extern CWeaponInfoData* CWeaponInfo_ms_pData __asm__("D_00712770");
    extern CVectorPad CWeaponInfo_ms_aRecoilTable[40] __asm__("D_007124F0");

    void CWeaponInfo_LoadWeaponDataThunk(CWeaponInfoData* data) __asm__("FUN_00407110");
    CWeaponInfo* CWeaponInfo_GetWeaponInfoThunk(s32 weaponType) __asm__("FUN_00407120");
    void CWeaponInfo_InitialiseThunk(s32 initialize_p, s32 priority) __asm__("FUN_00407150");
    void CWeaponInfo_StaticInitThunk(void) __asm__("FUN_00407458");
}

void CWeaponInfo::LoadWeaponData(CWeaponInfoData* data) {
    CWeaponInfo_ms_pData = data;
}

CWeaponInfo* CWeaponInfo::GetWeaponInfo(s32 weaponType) {
    return &CWeaponInfo_ms_pData->m_pInfos[weaponType];
}

void CWeaponInfo::Initialise(s32 initialize_p, s32 priority) {
    if (priority == 0xFFFF && initialize_p != 0) {
        CWeaponInfo_ms_aRecoilTable[0] = CVectorPad(0.0f, 0.0f, 0.0f);
        CWeaponInfo_ms_aRecoilTable[1] = CVectorPad(0.0f, 0.01f, 0.0f);
        CWeaponInfo_ms_aRecoilTable[2] = CVectorPad(0.0f, 0.1f, 0.0f);
        CWeaponInfo_ms_aRecoilTable[3] = CVectorPad(0.0f, 0.7f, 0.3f);
        CWeaponInfo_ms_aRecoilTable[4] = CVectorPad(0.0f, 0.5f, 0.2f);
        CWeaponInfo_ms_aRecoilTable[5] = CVectorPad(0.0f, 0.1f, 0.0f);
        CWeaponInfo_ms_aRecoilTable[6] = CVectorPad(0.0f, 0.5f, 0.2f);
        CWeaponInfo_ms_aRecoilTable[7] = CVectorPad(0.0f, 0.4f, 0.1f);
        CWeaponInfo_ms_aRecoilTable[8] = CVectorPad(0.0f, 0.4f, 0.2f);
        CWeaponInfo_ms_aRecoilTable[9] = CVectorPad(0.0f, 0.4f, 0.2f);
        CWeaponInfo_ms_aRecoilTable[10] = CVectorPad(0.0f, 0.6f, 0.3f);
        CWeaponInfo_ms_aRecoilTable[11] = CVectorPad(0.0f, 0.8f, 0.3f);
        for (s32 i = 12; i < 40; i++) {
            CWeaponInfo_ms_aRecoilTable[i] = CVectorPad(0.0f, 0.0f, 0.0f);
        }
    }
}

void CWeaponInfo_LoadWeaponDataThunk(CWeaponInfoData* data) {
    CWeaponInfo::LoadWeaponData(data);
}

CWeaponInfo* CWeaponInfo_GetWeaponInfoThunk(s32 weaponType) {
    return CWeaponInfo::GetWeaponInfo(weaponType);
}

void CWeaponInfo_InitialiseThunk(s32 initialize_p, s32 priority) {
    CWeaponInfo::Initialise(initialize_p, priority);
}

void CWeaponInfo_StaticInitThunk(void) {
    CWeaponInfo::Initialise(1, 0xFFFF);
}

#else

extern "C" {
    extern void* CWeaponInfo_ms_pData __asm__("D_00712770");
    extern CVectorPad CWeaponInfo_ms_aRecoilTable[40] __asm__("D_007124F0");

    void CWeaponInfo_LoadWeaponDataThunk(void* data) __asm__("FUN_00407110");
    u8* CWeaponInfo_GetWeaponInfoThunk(s32 weaponType) __asm__("FUN_00407120");
    void CWeaponInfo_InitialiseThunk(s32 initialize_p, s32 priority) __asm__("FUN_00407150");
    void CWeaponInfo_StaticInitThunk(void) __asm__("FUN_00407458");
}

void CWeaponInfo_LoadWeaponDataThunk(void* data) {
    CWeaponInfo_ms_pData = data;
}

u8* CWeaponInfo_GetWeaponInfoThunk(s32 weaponType) {
    return *(u8**)((u8*)CWeaponInfo_ms_pData + 4) + weaponType * 0x70;
}

__asm__(".balign 8\n");
__asm__(".set push\n");
__asm__(".set noat\n");
__asm__(".set noreorder\n");
__asm__(".globl func_00407140\n");
__asm__(".type func_00407140, @function\n");
__asm__("func_00407140:\n");
__asm__(".ent func_00407140\n");
__asm__(".word 0x27BD0020\n");
__asm__(".word 0x00000000\n");
__asm__(".word 0x27BD0010\n");
__asm__(".size func_00407140, . - func_00407140\n");
__asm__(".end func_00407140\n");
__asm__(".word 0x00000000\n");
__asm__(".set pop\n");

void CWeaponInfo_InitialiseThunk(s32 initialize_p, s32 priority) {
    if (priority == 0xFFFF && initialize_p != 0) {
        CVectorPad* p = CWeaponInfo_ms_aRecoilTable;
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

void CWeaponInfo_StaticInitThunk(void) {
    CWeaponInfo_InitialiseThunk(1, 0xFFFF);
}

#endif
