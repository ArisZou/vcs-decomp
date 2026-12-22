#ifndef DARKEL_H
#define DARKEL_H

#include "common.h"

class CPed;
class CVehicle;

enum eKillFrenzyStatus {
    KILLFRENZY_NONE = 0,
    KILLFRENZY_ONGOING,
    KILLFRENZY_PASSED,
    KILLFRENZY_FAILED
};

class CDarkel {
public:
    static u16 Status __asm__("D_004CD4CA");
    static u32 TimeOfFrenzyStart __asm__("D_004CD4CC");
    static s32 TimeLimit __asm__("D_004CD4D0");
    static s32 bStandardSoundAndMessages __asm__("D_004CD4D4");
    static s32 KillsNeeded __asm__("D_004CD4D8");
    static s32 PreviousTime __asm__("D_004CD4DC");
    static s32 bProperKillFrenzy __asm__("D_004CD4E0");
    static u16* pStartMessage __asm__("D_004CD4E4");
    static s32 TotalKillsNeeded __asm__("D_004CD4E8");
    static s32 ModelToKill __asm__("D_004CD4EC");
    static s32 bNeedHeadShot __asm__("D_004CD4F0");
    static s32 ModelToKill2 __asm__("D_004CD4F4");
    static s32 ModelToKill3 __asm__("D_004CD4F8");
    static s32 ModelToKill4 __asm__("D_004CD4FC");
    static s32 InterruptedWeaponType __asm__("D_004CD500");
    static s32 AmmoInterruptedWeapon __asm__("D_004CD504");
    static s32 InterruptedWeaponSelected __asm__("D_004CD508");
    static s32 WeaponType __asm__("D_004CD324");
    static s16 RegisteredKills[] __asm__("D_00741B98");

    static void Init(void) __asm__("FUN_002a9568");
    static void Update(void) __asm__("FUN_002a9578");
    static u16 ReadStatus(void) __asm__("FUN_002a9df8");
    static bool FrenzyOnGoing(void) __asm__("FUN_002a9e08");
    static void DrawMessages(void) __asm__("FUN_002a9708");
    static void DrawTimer(u32 time, u8* color) __asm__("FUN_002a9bb0");
    static void RegisterKillByPlayer(CPed* victim, s32 weaponType, s32 headshot) __asm__("FUN_002a9e70");
    static void RegisterKillNotByPlayer(void) __asm__("FUN_002aa040");
    static void RegisterCarBlownUpByPlayer(CVehicle* vehicle) __asm__("FUN_002aa058");
    static void StartFrenzyTimed(s32 weaponType, s32 timeLimit) __asm__("FUN_002aa180");
    static void StartFrenzy(s32 weaponType, s32 timeLimit, u16 killsNeeded, s32 model1, u16* text, s32 model2, s32 model3, s32 model4, s32 showMsg, s32 headshotOnly) __asm__("FUN_002aa4a0");
    static void ResetModelsKilledByPlayer(void) __asm__("FUN_002aa820");
    static s16 QueryModelsKilledByPlayer(s32 modelIndex) __asm__("FUN_002aa850");
    static u8 CalcFade(u32 time, u32 start, u32 end) __asm__("FUN_002aa868");
    static void DealWithWeaponChangeAtEndOfFrenzy(void) __asm__("FUN_002aa8f0");
};

#endif /* DARKEL_H */
