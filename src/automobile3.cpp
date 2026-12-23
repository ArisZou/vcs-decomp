#include "common.h"
#include "CAutomobile.h"


extern "C" {
    extern u8 AudioManager[] __asm__("D_00514A90");
    s32 Automobile3Fn_001c2d08(void* mgr) __asm__("FUN_001c2d08");
    s32 Automobile3Fn_001c2de0(void* mgr) __asm__("FUN_001c2de0");
    void Automobile3Fn_001c87d8(void* mgr, s32* out, void* wheelSpeed, u32 soundId, s32 flags) __asm__("FUN_001c87d8");

    s32 VehicleAudio_GetSample_Model1C(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015dc50");
    s32 VehicleAudio_GetSample_Model1E(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015ddc8");
    s32 VehicleAudio_GetSample_Model1D(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015df40");
    s32 VehicleAudio_GetSample_Model1F(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015e0b8");
    s32 VehicleAudio_GetSample_Model14(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015e230");
    s32 VehicleAudio_GetSample_Model10(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015e3a8");
    s32 VehicleAudio_GetSample_Model6B(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015e520");
    s32 VehicleAudio_GetSample_Model6A(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015e698");
    s32 VehicleAudio_GetSample_15E7F8(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015e7f8");
    s32 VehicleAudio_GetSample_15E8C8(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015e8c8");
    s32 VehicleAudio_GetSample_15E998(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015e998");
    s32 VehicleAudio_GetSample_Model1B(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015ea70");
    s32 VehicleAudio_GetSample_Model23(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015ebe8");
    s32 VehicleAudio_GetSample_Model17(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015ed60");
    s32 VehicleAudio_GetSample_Model13(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015eed8");
    s32 VehicleAudio_GetSample_Model21(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015f028");
    s32 VehicleAudio_GetSample_Model22(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015f1a0");
    s32 VehicleAudio_GetSample_Model1A(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015f318");
    s32 VehicleAudio_GetSample_Model16(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015f490");
    s32 VehicleAudio_GetSample_Model12(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015f608");
    s32 VehicleAudio_GetSample_15F780(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015f780");
    s32 VehicleAudio_GetSample_15F868(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015f868");
    s32 VehicleAudio_GetSample_15F940(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015f940");
    s32 VehicleAudio_GetSample_15FA10(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015fa10");
    s32 VehicleAudio_GetSample_Model58(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015fae0");
    s32 VehicleAudio_GetSample_Model59(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015fc58");
    s32 VehicleAudio_GetSample_15FDD0(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015fdd0");
    s32 VehicleAudio_GetSample_Model5A(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015fea0");
    s32 VehicleAudio_GetSample_Model5B(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00160018");
    s32 VehicleAudio_GetSample_160198(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00160198");
    s32 VehicleAudio_GetSample_Model67(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00160268");
    s32 VehicleAudio_GetSample_Model68(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001603e0");
    s32 VehicleAudio_GetSample_160540(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00160540");
    s32 VehicleAudio_GetSample_Model71(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00160610");
    s32 VehicleAudio_GetSample_Model72(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00160788");
    s32 VehicleAudio_GetSample_160908(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00160908");
    s32 VehicleAudio_GetSample_1609C0(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001609c0");
    s32 VehicleAudio_GetSample_160CB0(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00160cb0");
    s32 VehicleAudio_GetSample_160D80(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00160d80");
    s32 VehicleAudio_GetSample_160E50(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00160e50");
    s32 VehicleAudio_GetSample_Model63(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00160f28");
    s32 VehicleAudio_GetSample_Model64(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001610a0");
    s32 VehicleAudio_GetSample_161218(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00161218");
    s32 VehicleAudio_GetSample_161270(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00161270");
    s32 VehicleAudio_GetSample_1612C8(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001612c8");
    s32 VehicleAudio_GetSample_161320(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00161320");
    s32 VehicleAudio_GetSample_161378(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00161378");
    s32 VehicleAudio_GetSample_161448(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00161448");
    s32 VehicleAudio_GetSample_161518(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00161518");
    s32 VehicleAudio_GetSample_1615E8(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001615e8");
    s32 VehicleAudio_GetSample_1616B8(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001616b8");
    s32 VehicleAudio_GetSample_161788(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00161788");
    s32 VehicleAudio_GetSample_161858(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00161858");
    s32 VehicleAudio_GetSample_161928(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00161928");
    s32 VehicleAudio_GetSample_1619F8(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("func_001619F8");
    s32 VehicleAudio_GetSample_161B70(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("func_00161B70");
    s32 VehicleAudio_GetSample_161CE8(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00161ce8");
    s32 VehicleAudio_GetSample_161DB8(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00161db8");
    s32 VehicleAudio_GetSample_161E88(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00161e88");
    s32 VehicleAudio_GetSample_161F50(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00161f50");
    s32 VehicleAudio_GetSample_162018(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00162018");
    s32 VehicleAudio_GetSample_1620E8(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001620e8");
    s32 VehicleAudio_GetSample_Model2718(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00162438");
    s32 VehicleAudio_GetSample_Model2719(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001625e0");
    s32 VehicleAudio_GetSample_Model271A(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00162760");
    s32 VehicleAudio_GetSample_Model271B(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001628e0");
    s32 VehicleAudio_GetSample_Model2714(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00162a28");
    s32 VehicleAudio_GetSample_Model2715(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00162bc0");
    s32 VehicleAudio_GetSample_Model2716(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00162d68");
    s32 VehicleAudio_GetSample_Model42(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00163780");
    s32 VehicleAudio_GetSample_1636B0(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001636b0");
    s32 VehicleAudio_GetSample_166938(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00166938");
    s32 VehicleAudio_GetSample_166A08(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00166a08");
    s32 VehicleAudio_GetSample_1638F8(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001638f8");
    s32 VehicleAudio_GetSample_163A70(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00163a70");
    s32 VehicleAudio_GetSample_163BE8(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00163be8");
    s32 VehicleAudio_GetSample_163D60(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00163d60");
    s32 VehicleAudio_GetSample_163ED8(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00163ed8");
    s32 VehicleAudio_GetSample_164050(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00164050");
    s32 VehicleAudio_GetSample_1641C8(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001641c8");
    s32 VehicleAudio_GetSample_164340(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00164340");
    s32 VehicleAudio_GetSample_1644B8(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001644b8");
    s32 VehicleAudio_GetSample_164630(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("func_00164630");
    s32 VehicleAudio_GetSample_1647A8(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001647a8");
    s32 VehicleAudio_GetSample_164920(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00164920");
    s32 VehicleAudio_GetSample_164A98(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00164a98");
    s32 VehicleAudio_GetSample_164C00(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00164c00");
    s32 VehicleAudio_GetSample_164D78(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00164d78");
    s32 VehicleAudio_GetSample_164EF0(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00164ef0");
    s32 VehicleAudio_GetSample_165068(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00165068");
    s32 VehicleAudio_GetSample_1651E0(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001651e0");
    s32 VehicleAudio_GetSample_165330(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00165330");
    s32 VehicleAudio_GetSample_1654A8(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001654a8");
    s32 VehicleAudio_GetSample_165620(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00165620");
    s32 VehicleAudio_GetSample_165798(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00165798");
    s32 VehicleAudio_GetSample_165910(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00165910");
    s32 VehicleAudio_GetSample_165A88(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00165a88");
    s32 VehicleAudio_GetSample_165C00(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00165c00");
    s32 VehicleAudio_GetSample_165D78(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00165d78");
    s32 VehicleAudio_GetSample_165EF0(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("func_00165EF0");
    s32 VehicleAudio_GetSample_166068(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00166068");
    s32 VehicleAudio_GetSample_1661E0(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001661e0");
    s32 VehicleAudio_GetSample_166358(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00166358");
    s32 VehicleAudio_GetSample_1664D0(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001664d0");
    s32 VehicleAudio_GetSample_166648(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00166648");
    s32 VehicleAudio_GetSample_1667C0(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001667c0");
    s32 VehicleAudio_GetSample_Model2710(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00163058");
    s32 VehicleAudio_GetSample_Model2711(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00163208");
    s32 VehicleAudio_GetSample_Model2712(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001633b0");
    s32 VehicleAudio_GetSample_Model2713(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00163548");
    s32 VehicleAudio_GetSample_Model2717(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00162ef8");
}

extern "C" {

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model1C(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x759, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x75b, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x753, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x74f, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x74d, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x751, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x75e, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x746, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x749, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x756, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015dc50);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model1E(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x773, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x775, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x76d, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x769, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x766, 3);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x76b, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x778, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x75f, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x762, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x770, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015ddc8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model1D(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x78b, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x78d, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x786, 2);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x782, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x780, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x784, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x790, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x779, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x77c, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x788, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015df40);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model1F(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7a4, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7a6, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x79e, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x79a, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x798, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x79c, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7a9, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x791, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x794, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7a1, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015e0b8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model14(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7bd, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7bf, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7b7, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7b3, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7b1, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7b5, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7c2, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7aa, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7ad, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7ba, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015e230);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model10(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7d6, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7d8, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7d0, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7cc, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7ca, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7ce, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7db, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7c3, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7c6, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7d3, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015e3a8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model6B(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7ef, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7f1, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7e9, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7e5, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7e3, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7e7, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7f4, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7dc, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7df, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7ec, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015e520);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model6A(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x805, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x807, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x802, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7fe, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7fc, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x800, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x80a, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7f5, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x7f8, 4);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015e698);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15E7F8(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x811, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x80e, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x80b, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x814, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
extern "C" {
    s32 Automobile3Fn_0015e7f8(void* a, s32 b, u16 c) __asm__("FUN_0015e7f8");
    s32 Automobile3Fn_0015e8c8(void* a, s32 b, u16 c) __asm__("FUN_0015e8c8");
    s32 Automobile3Fn_0015e998(void* a, s32 b, u16 c) __asm__("FUN_0015e998");
    s32 Automobile3Fn_0015f780(void* a, s32 b, u16 c) __asm__("FUN_0015f780");
    s32 Automobile3Fn_0015f868(void* a, s32 b, u16 c) __asm__("FUN_0015f868");
    s32 Automobile3Fn_0015f940(void* a, s32 b, u16 c) __asm__("FUN_0015f940");
    s32 Automobile3Fn_0015fa10(void* a, s32 b, u16 c) __asm__("FUN_0015fa10");
    s32 Automobile3Fn_0015fdd0(void* a, s32 b, u16 c) __asm__("FUN_0015fdd0");
    s32 Automobile3Fn_00160198(void* a, s32 b, u16 c) __asm__("FUN_00160198");
    s32 Automobile3Fn_00160540(void* a, s32 b, u16 c) __asm__("FUN_00160540");
    s32 Automobile3Fn_00160908(void* a, s32 b, u16 c) __asm__("FUN_00160908");
    s32 Automobile3Fn_001609c0(void* a, s32 b, u16 c) __asm__("FUN_001609c0");
    s32 VehicleAudio_GetSample_160A40(void* a, s32 b, u16 c) __asm__("FUN_00160a40");
    s32 VehicleAudio_GetSample_160B10(void* a, s32 b, u16 c) __asm__("FUN_00160b10");
    s32 VehicleAudio_GetSample_160BE0(void* a, s32 b, u16 c) __asm__("FUN_00160be0");
    s32 Automobile3Fn_00160cb0(void* a, s32 b, u16 c) __asm__("FUN_00160cb0");
    s32 Automobile3Fn_00160d80(void* a, s32 b, u16 c) __asm__("FUN_00160d80");
    s32 Automobile3Fn_00160e50(void* a, s32 b, u16 c) __asm__("FUN_00160e50");
    s32 Automobile3Fn_00161218(void* a, s32 b, u16 c) __asm__("FUN_00161218");
    s32 Automobile3Fn_00161270(void* a, s32 b, u16 c) __asm__("FUN_00161270");
    s32 Automobile3Fn_001612c8(void* a, s32 b, u16 c) __asm__("FUN_001612c8");
    s32 Automobile3Fn_00161320(void* a, s32 b, u16 c) __asm__("FUN_00161320");
    s32 Automobile3Fn_00161378(void* a, s32 b, u16 c) __asm__("FUN_00161378");
    s32 Automobile3Fn_00161448(void* a, s32 b, u16 c) __asm__("FUN_00161448");
    s32 Automobile3Fn_00161518(void* a, s32 b, u16 c) __asm__("FUN_00161518");
    s32 Automobile3Fn_001615e8(void* a, s32 b, u16 c) __asm__("FUN_001615e8");
    s32 Automobile3Fn_001616b8(void* a, s32 b, u16 c) __asm__("FUN_001616b8");
    s32 Automobile3Fn_00161788(void* a, s32 b, u16 c) __asm__("FUN_00161788");
    s32 Automobile3Fn_00161858(void* a, s32 b, u16 c) __asm__("FUN_00161858");
    s32 Automobile3Fn_00161928(void* a, s32 b, u16 c) __asm__("FUN_00161928");
    s32 Automobile3Fn_00161ce8(void* a, s32 b, u16 c) __asm__("FUN_00161ce8");
    s32 Automobile3Fn_00161db8(void* a, s32 b, u16 c) __asm__("FUN_00161db8");
    s32 Automobile3Fn_00161e88(void* a, s32 b, u16 c) __asm__("FUN_00161e88");
    s32 Automobile3Fn_00161f50(void* a, s32 b, u16 c) __asm__("FUN_00161f50");
    s32 Automobile3Fn_00162018(void* a, s32 b, u16 c) __asm__("FUN_00162018");
    s32 Automobile3Fn_001620e8(void* a, s32 b, u16 c) __asm__("FUN_001620e8");
    s32 VehicleAudio_GetSample_1621B8(void* a, s32 b, u16 c) __asm__("FUN_001621b8");
    s32 VehicleAudio_GetSample_162288(void* a, s32 b, u16 c) __asm__("FUN_00162288");
    s32 VehicleAudio_GetSample_162358(void* a, s32 b, u16 c) __asm__("FUN_00162358");
    s32 Automobile3Fn_001636b0(void* a, s32 b, u16 c) __asm__("FUN_001636b0");
    s32 Automobile3Fn_00166938(void* a, s32 b, u16 c) __asm__("FUN_00166938");
    s32 Automobile3Fn_00166a08(void* a, s32 b, u16 c) __asm__("FUN_00166a08");
}

s32 Automobile3Fn_0015e7f8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x811, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x80e, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x80b, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x814, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15E8C8(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x81d, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x81a, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x817, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x820, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_0015e8c8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x81d, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x81a, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x817, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x820, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15E998(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x829, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x826, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x823, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x82b, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_0015e998(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x829, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x826, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x823, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x82b, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model1B(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x841, 3);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x844, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x83b, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x837, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x835, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x839, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x847, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x82e, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x831, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x83e, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015ea70);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model23(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x85b, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x85d, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x855, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x851, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x84f, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x853, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x860, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x848, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x84b, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x858, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015ebe8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model17(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x875, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x877, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x86e, 4);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x86a, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x868, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x86c, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x879, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x861, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x864, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x872, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015ed60);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model13(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x88d, 3);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x890, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x887, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x883, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x881, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x885, 2);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x87a, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x87d, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x88a, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015eed8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model21(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8a6, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8a8, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8a0, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x89c, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x89a, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x89e, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8aa, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x893, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x896, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8a3, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015f028);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model22(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8be, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8c0, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8b8, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8b4, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8b2, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8b6, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8c3, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8ab, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8ae, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8bb, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015f1a0);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model1A(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8d7, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8d9, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8d1, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8cd, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8cb, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8cf, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8dc, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8c4, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8c7, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8d4, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015f318);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model16(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8f1, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8f3, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8eb, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8e6, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8e4, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8e9, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8f6, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8dd, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8e0, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8ee, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015f490);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model12(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x90a, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x90c, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x904, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x900, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8fe, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x902, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x90f, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8f7, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x8fa, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x907, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015f608);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15F780(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x916, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x913, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x910, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x919, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_0015f780(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x916, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x913, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x910, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x919, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifndef NON_MATCHING
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/automobile3", func_0015F850);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15F868(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x944, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x942, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x940, 2);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x946, 1);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_0015f868(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x944, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x942, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x940, 2);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x946, 1);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15F940(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x94d, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x94a, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x947, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x950, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_0015f940(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x94d, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x94a, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x947, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x950, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15FA10(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x959, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x956, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x953, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x95c, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_0015fa10(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x959, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x956, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x953, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x95c, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model58(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x972, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x974, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x96c, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x968, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x966, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x96a, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x976, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x95f, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x962, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x96f, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015fae0);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model59(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x98a, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x98c, 4);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x984, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x980, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x97e, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x982, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x990, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x977, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x97a, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x987, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015fc58);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15FDD0(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x99e, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x99c, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x99a, 2);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9a0, 2);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_0015fdd0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x99e, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x99c, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x99a, 2);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x9a0, 2);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model5A(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9b5, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9b7, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9af, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9ab, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9a9, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9ad, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9ba, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9a2, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9a5, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9b2, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015fea0);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model5B(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9ce, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9d0, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9c8, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9c4, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9c2, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9c6, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9d3, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9bb, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9be, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x9cb, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00160018);
#endif

#ifndef NON_MATCHING
INCLUDE_ASM("asm/nonmatchings/automobile3", func_00160190);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_160198(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa84, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa82, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa80, 2);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa86, 2);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00160198(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xa84, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xa82, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xa80, 2);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xa86, 2);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model67(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa62, 3);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa65, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa5c, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa58, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa56, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa5a, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa68, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa4f, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa52, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa5f, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00160268);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model68(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa7c, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa76, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa72, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa70, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa74, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa7f, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa69, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa6c, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa79, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001603e0);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_160540(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa8e, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa8b, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa88, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa91, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00160540(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xa8e, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xa8b, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xa88, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xa91, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model71(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xaa7, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xaa9, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xaa1, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa9d, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa9b, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa9f, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xaac, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa94, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xa97, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xaa4, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00160610);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model72(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xac0, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xac2, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xaba, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xab6, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xab4, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xab8, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xac5, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xaad, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xab0, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xabd, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00160788);
#endif

#ifndef NON_MATCHING
INCLUDE_ASM("asm/nonmatchings/automobile3", func_00160900);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_160908(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x8b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xae6, 4);
            break;
        case 0x8c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xae2, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xadf, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00160908(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x8b:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xae6, 4);
            break;
        case 0x8c:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xae2, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xadf, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_1609C0(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x8b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xaee, 4);
            break;
        case 0x8c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xaea, 4);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_001609c0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x8b:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xaee, 4);
            break;
        case 0x8c:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xaea, 4);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_160A40(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00160a40");
s32 VehicleAudio_GetSample_160A40(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xaf8, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xaf5, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xaf2, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xafb, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 VehicleAudio_GetSample_160A40(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xaf8, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xaf5, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xaf2, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xafb, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_160B10(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00160b10");
s32 VehicleAudio_GetSample_160B10(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb02, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb00, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xafe, 2);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb04, 2);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 VehicleAudio_GetSample_160B10(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb02, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb00, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xafe, 2);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb04, 2);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_160BE0(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00160be0");
s32 VehicleAudio_GetSample_160BE0(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb0a, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb08, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb06, 2);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb0c, 2);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 VehicleAudio_GetSample_160BE0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb0a, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb08, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb06, 2);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb0c, 2);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_160CB0(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb12, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb10, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb0e, 2);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb1c, 2);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00160cb0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb12, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb10, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb0e, 2);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb1c, 2);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_160D80(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb18, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb16, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb14, 2);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb1a, 2);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00160d80(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb18, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb16, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb14, 2);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb1a, 2);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_160E50(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb24, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb21, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb1e, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb26, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00160e50(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb24, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb21, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb1e, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb26, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model63(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb3c, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb3e, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb36, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb32, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb30, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb34, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb41, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb29, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb2c, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb39, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00160f28);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model64(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb55, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb57, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb4f, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb4b, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb49, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb4d, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb5a, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb42, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb45, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb52, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001610a0);
#endif

#ifdef NON_MATCHING
extern "C" s32 VehicleAudio_GetSample_161218(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb5b, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00161218(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb5b, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
extern "C" s32 VehicleAudio_GetSample_161270(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb5e, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00161270(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb5e, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
extern "C" s32 VehicleAudio_GetSample_1612C8(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb61, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_001612c8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb61, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
extern "C" s32 VehicleAudio_GetSample_161320(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb64, 5);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00161320(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb64, 5);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
extern "C" s32 VehicleAudio_GetSample_161378(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb6f, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb6c, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb69, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb72, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00161378(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb6f, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb6c, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb69, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb72, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
extern "C" s32 VehicleAudio_GetSample_161448(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb7b, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb78, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb75, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb7e, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00161448(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb7b, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb78, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb75, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb7e, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_161518(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    (void)unused;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb87, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb84, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb81, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb8a, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00161518(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb87, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb84, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb81, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb8a, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_1615E8(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    (void)unused;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb93, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb90, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb8d, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb96, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_001615e8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb93, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb90, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb8d, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb96, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_1616B8(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    (void)unused;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb9f, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb9c, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xb99, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xba2, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_001616b8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb9f, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb9c, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xb99, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xba2, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_161788(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbab, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xba8, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xba5, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbae, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00161788(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xbab, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xba8, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xba5, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xbae, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_161858(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbb7, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbb4, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbb1, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbba, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00161858(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xbb7, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xbb4, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xbb1, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xbba, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_161928(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbc3, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbc0, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbbd, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbc6, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00161928(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xbc3, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xbc0, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xbbd, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xbc6, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_1619F8(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbdc, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbde, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbd6, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbd2, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbd0, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbd4, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbe1, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbc9, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbcc, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbd9, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/automobile3", func_001619F8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_161B70(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbf5, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbf7, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbef, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbeb, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbe9, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbed, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbfa, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbe2, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbe5, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbf2, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", func_00161B70);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_161CE8(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc01, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbfe, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xbfb, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc04, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00161ce8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc01, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xbfe, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xbfb, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc04, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_161DB8(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc0d, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc0a, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc07, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc10, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00161db8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc0d, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc0a, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc07, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc10, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_161E88(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x6f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc16, 2);
            break;
        case 0x73:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc18, 5);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc13, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00161e88(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x6f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc16, 2);
            break;
        case 0x73:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc18, 5);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc13, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_161F50(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x6f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc20, 2);
            break;
        case 0x73:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc22, 5);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc1d, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00161f50(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x6f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc20, 2);
            break;
        case 0x73:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc22, 5);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc1d, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_162018(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc2d, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc2a, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc27, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc30, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00162018(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc2d, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc2a, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc27, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc30, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_1620E8(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc39, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc36, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc33, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc3c, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_001620e8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc39, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc36, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc33, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc3c, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_1621B8(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001621b8");
s32 VehicleAudio_GetSample_1621B8(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc45, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc42, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc3f, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc48, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 VehicleAudio_GetSample_1621B8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc45, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc42, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc3f, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc48, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_162288(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00162288");
s32 VehicleAudio_GetSample_162288(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc51, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc4e, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc4b, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc54, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 VehicleAudio_GetSample_162288(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc51, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc4e, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc4b, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc54, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_162358(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00162358");
s32 VehicleAudio_GetSample_162358(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc5c, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc5a, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc57, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xc5e, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 VehicleAudio_GetSample_162358(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc5c, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc5a, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc57, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0xc5e, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifndef NON_MATCHING
INCLUDE_ASM("asm/nonmatchings/automobile3", func_00162430);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model2718(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x73:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd44, 13);
            break;
        case 0x86:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd03, 10);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd17, 8);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd1f, 3);
            break;
        case 0x78:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd22, 8);
            break;
        case 0x7f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd41, 3);
            break;
        case 0x87:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd03, 10);
            break;
        case 0x6c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xcfe, 5);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd0d, 10);
            break;
        case 0x74:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd35, 12);
            break;
        case 0x93:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd32, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00162438);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model2719(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x73:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd92, 10);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd67, 8);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd6f, 3);
            break;
        case 0x78:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd72, 8);
            break;
        case 0x7f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd8f, 3);
            break;
        case 0x86:
        case 0x87:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd56, 8);
            break;
        case 0x6c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd51, 5);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd5e, 9);
            break;
        case 0x74:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd85, 10);
            break;
        case 0x93:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd82, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001625e0);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model271A(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x73:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xdd8, 13);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xdb4, 5);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xdb9, 3);
            break;
        case 0x78:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xdbc, 8);
            break;
        case 0x86:
        case 0x87:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xda1, 9);
            break;
        case 0x6c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xd9c, 5);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xdaa, 10);
            break;
        case 0x74:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xdce, 10);
            break;
        case 0x93:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xdcc, 2);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00162760);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model271B(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x73:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xe11, 9);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xdeb, 8);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xdf3, 3);
            break;
        case 0x78:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xdf6, 8);
            break;
        case 0x7f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xe0e, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xde5, 6);
            break;
        case 0x74:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xe06, 8);
            break;
        case 0x93:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xe03, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001628e0);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model2714(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x73:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xec5, 35);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xe4e, 12);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xe5a, 12);
            break;
        case 0x78:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xe66, 25);
            break;
        case 0x7f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xebb, 10);
            break;
        case 0x86:
        case 0x87:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xe22, 19);
            break;
        case 0x6c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xe1a, 8);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xe35, 25);
            break;
        case 0x74:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xe9d, 30);
            break;
        case 0x93:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xe95, 8);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00162a28);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model2715(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x73:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xfa1, 35);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xf1b, 19);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xf2e, 15);
            break;
        case 0x78:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xf3d, 30);
            break;
        case 0x7f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xf97, 10);
            break;
        case 0x86:
        case 0x87:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xef0, 18);
            break;
        case 0x6c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xee8, 8);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xf02, 25);
            break;
        case 0x74:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xf74, 35);
            break;
        case 0x93:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xf6c, 8);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00162bc0);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model2716(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x73:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1040, 35);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xff5, 10);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xfff, 10);
            break;
        case 0x78:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1009, 20);
            break;
        case 0x86:
        case 0x87:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xfca, 24);
            break;
        case 0x6c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xfc4, 6);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0xfe2, 19);
            break;
        case 0x74:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1022, 30);
            break;
        case 0x93:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x101d, 5);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00162d68);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model2717(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x73:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x10be, 15);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1075, 10);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x107f, 8);
            break;
        case 0x78:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1087, 12);
            break;
        case 0x7f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x10b6, 8);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1063, 18);
            break;
        case 0x74:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x10a7, 15);
            break;
        case 0x93:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x10a2, 5);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00162ef8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model2710(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x73:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1168, 38);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x10f8, 12);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1104, 13);
            break;
        case 0x78:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1111, 23);
            break;
        case 0x7f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x115c, 12);
            break;
        case 0x86:
        case 0x87:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x10d5, 17);
            break;
        case 0x6c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x10cd, 8);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x10e6, 18);
            break;
        case 0x74:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x113f, 29);
            break;
        case 0x93:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1138, 7);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00163058);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model2711(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x73:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1236, 31);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x11b9, 16);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x11c9, 15);
            break;
        case 0x78:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x11d8, 30);
            break;
        case 0x7f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x122a, 12);
            break;
        case 0x86:
        case 0x87:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1195, 15);
            break;
        case 0x6c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x118e, 7);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x11a4, 21);
            break;
        case 0x74:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x120e, 28);
            break;
        case 0x93:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1207, 7);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00163208);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model2712(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x73:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x12c2, 32);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x127d, 9);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1286, 8);
            break;
        case 0x78:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x128e, 17);
            break;
        case 0x86:
        case 0x87:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x125b, 19);
            break;
        case 0x6c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1255, 6);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x126e, 15);
            break;
        case 0x74:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x12a4, 30);
            break;
        case 0x93:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x129f, 5);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001633b0);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model2713(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x73:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1336, 15);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x12f0, 10);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x12fa, 8);
            break;
        case 0x78:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1302, 16);
            break;
        case 0x7f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x132d, 9);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x12e2, 14);
            break;
        case 0x74:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1323, 10);
            break;
        case 0x93:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x131e, 5);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00163548);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_1636B0(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x134b, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1348, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1345, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x134e, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_001636b0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x134b, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x1348, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x1345, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x134e, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model42(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1365, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1367, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x135f, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x135b, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1359, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x135d, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x136a, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1351, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1354, 5);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1362, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00163780);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_1638F8(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x137e, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1380, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1378, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1374, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1372, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1376, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1383, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x136b, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x136e, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x137b, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001638f8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_163A70(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1397, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1399, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1391, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x138d, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x138b, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x138f, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x139c, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1384, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1387, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1394, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00163a70);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_163BE8(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13b0, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13b2, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13aa, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13a6, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13a4, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13a8, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13b5, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x139d, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13a0, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13ad, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00163be8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_163D60(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13c9, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13cb, 2);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13c3, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13bf, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13bd, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13c1, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13cd, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13b6, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13b9, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13c6, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00163d60);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_163ED8(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13e1, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13e3, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13db, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13d7, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13d5, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13d9, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13e6, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13ce, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13d1, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13de, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00163ed8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_164050(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13fa, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13fc, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13f4, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13f0, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13ee, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13f2, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13ff, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13e7, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13ea, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x13f7, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00164050);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_1641C8(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1413, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1415, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x140d, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1409, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1407, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x140b, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1418, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1400, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1403, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1410, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001641c8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_164340(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x142c, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x142e, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1426, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1422, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1420, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1424, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1431, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1419, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x141c, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1429, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00164340);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_1644B8(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1445, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1447, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x143f, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x143b, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1439, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x143d, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x144a, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1432, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1435, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1442, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001644b8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_164630(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x145d, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x145f, 4);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1458, 2);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1454, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1452, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1456, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1463, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x144b, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x144e, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x145a, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", func_00164630);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_1647A8(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1477, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1479, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1471, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x146d, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x146b, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x146f, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x147c, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1464, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1467, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1474, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001647a8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_164920(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1490, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1492, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x148a, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1486, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1484, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1488, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1495, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x147d, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1480, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x148d, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00164920);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_164A98(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14a8, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14aa, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14a2, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x149e, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x149c, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14a0, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14ad, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1496, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1499, 3);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14a5, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00164a98);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_164C00(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14c1, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14c3, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14bb, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14b7, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14b5, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14b9, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14c6, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14ae, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14b1, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14be, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00164c00);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_164D78(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14db, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14dd, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14d5, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14d0, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14ce, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14d3, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14e0, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14c7, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14ca, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14d8, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00164d78);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_164EF0(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14f4, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14f6, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14ee, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14ea, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14e8, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14ec, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14f9, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14e1, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14e4, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14f1, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00164ef0);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_165068(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x150e, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1510, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1508, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1503, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1501, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1506, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1513, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14fa, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x14fd, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x150b, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00165068);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_1651E0(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1527, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1529, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1521, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x151d, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x151b, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x151f, 2);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1514, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1517, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1524, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001651e0);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_165330(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x153f, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1541, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1539, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1535, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1533, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1537, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1544, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x152c, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x152f, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x153c, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00165330);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_1654A8(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1558, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x155a, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1552, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x154e, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x154c, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1550, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x155d, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1545, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1548, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1555, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001654a8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_165620(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1571, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1573, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x156b, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1567, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1565, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1569, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1576, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x155e, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1561, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x156e, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00165620);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_165798(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x158a, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x158c, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1584, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1580, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x157e, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1582, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x158f, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1577, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x157a, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1587, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00165798);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_165910(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15a3, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15a5, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x159d, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1599, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1597, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x159b, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15a8, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1590, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1593, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15a0, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00165910);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_165A88(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15bc, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15be, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15b6, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15b2, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15b0, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15b4, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15c1, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15a9, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15ac, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15b9, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00165a88);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_165C00(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15d5, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15d7, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15cf, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15cb, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15c9, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15cd, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15da, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15c2, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15c5, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15d2, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00165c00);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_165D78(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15ee, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15f0, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15e8, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15e4, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15e2, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15e6, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15f3, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15db, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15de, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15eb, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00165d78);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_165EF0(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1606, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1608, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1601, 2);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15fd, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15fb, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15ff, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x160b, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15f4, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x15f7, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1603, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", func_00165EF0);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_166068(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x161f, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1621, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1619, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1615, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1613, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1617, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1624, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x160c, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x160f, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x161c, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00166068);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_1661E0(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1638, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x163a, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1632, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x162e, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x162c, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1630, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x163d, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1625, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1628, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1635, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001661e0);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_166358(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1651, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1653, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x164b, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1647, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1645, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1649, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1656, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x163e, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1641, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x164e, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00166358);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_1664D0(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x166a, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x166c, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1664, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1660, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x165e, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1662, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x166f, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1657, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x165a, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1667, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001664d0);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_166648(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1683, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1685, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x167d, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1679, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1677, 2);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x167b, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1688, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1670, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1673, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1680, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00166648);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_1667C0(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x76:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x169d, 2);
            break;
        case 0x7a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x169f, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1697, 3);
            break;
        case 0x8d:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1693, 2);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1690, 3);
            break;
        case 0x91:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1695, 2);
            break;
        case 0x9a:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x16a2, 1);
            break;
        case 0x9b:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x1689, 3);
            break;
        case 0x9c:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x168c, 4);
            break;
        case 0x9e:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x169a, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001667c0);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_166938(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x16a9, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x16a6, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x16a3, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x16ac, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00166938(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x16a9, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x16a6, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x16a3, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x16ac, 3);
            break;
        default:
            return Automobile3Fn_001c2de0(AudioManager);
    }
    return ret;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_166A08(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x16b5, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x16b2, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x16af, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSpeed[0], 0x16b8, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile3Fn_00166a08(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x16b5, 3);
            break;
        case 0x89:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x16b2, 3);
            break;
        case 0x8f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x16af, 3);
            break;
        case 0x9f:
            Automobile3Fn_001c87d8(AudioManager, &ret, (void*)(b + 0x6bc), 0x16b8, 3);
            break;
        default:
            return Automobile3Fn_001c2d08(AudioManager);
    }
    return ret;
}
#endif

#ifndef NON_MATCHING
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/automobile3", func_00166AD8);
#endif

} // extern "C"

