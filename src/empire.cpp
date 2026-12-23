#include "common.h"
#include "CVector.h"
#include "CEntity.h"
#include "CCamera.h"
#include "CAutomobile.h"
#include "CModelInfo.h"
#include "CCollision.h"
#include "CStats.h"
#include "CPed.h"
#include "CBike.h"
#include "CPlayerInfo.h"
#include "CWorld.h"
#include "CHud.h"

struct CLockOnCameraParams {
    f32 m_fBaseDistance;        // 0x00
    f32 m_fDistanceScale;       // 0x04
    f32 m_fAlphaScale;          // 0x08
    f32 m_fInitialAlpha;        // 0x0C
    f32 m_fHeightOffset;        // 0x10
    f32 m_fMaxAlpha;            // 0x14
    f32 m_fMinAlpha;            // 0x18
};

extern "C" {
    extern u8 gEmpire_00487ABC __asm__("D_00487ABC");
    extern u32 gEmpire_004B1790[2] __asm__("D_004B1790");
    extern u32 gEmpire_004B1798[2] __asm__("D_004B1798");
    extern u32 gEmpire_004B17A0[2] __asm__("D_004B17A0");
    extern u64 gEmpire_004B17A8[2] __asm__("D_004B17A8");

    extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern void* Scene_camera __asm__("D_0051E490");

    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern s32 ms_modelInfoPtrs __asm__("D_00486518");

    extern s32 gEmpire_00514970 __asm__("D_00514970");
    extern CVectorPad gEmpire_00514960 __asm__("D_00514960");
    extern s32 gEmpire_00514990 __asm__("D_00514990");
    extern CVectorPad gEmpire_00514980 __asm__("D_00514980");
    extern s32 gEmpire_005149B0 __asm__("D_005149B0");
    extern CVectorPad gEmpire_005149A0 __asm__("D_005149A0");
    extern s32 gEmpire_005149B8 __asm__("D_005149B8");
    extern f32 gEmpire_005149B4 __asm__("D_005149B4");
    extern s32 gEmpire_005149C0 __asm__("D_005149C0");
    extern f32 gEmpire_005149BC __asm__("D_005149BC");
    extern s32 gEmpire_005149C8 __asm__("D_005149C8");
    extern f32 gEmpire_005149C4 __asm__("D_005149C4");
    extern u8 gEmpire_006F4D54 __asm__("D_006F4D54");

    extern void* gTextObject __asm__("D_0048A2A0");
    extern u16 gUString[] __asm__("D_004FF3C8");
    extern u16 gEmpire_004FF5C8[] __asm__("D_004FF5C8");
    extern const char gEmpire_004B1700[] __asm__("D_004B1700");
    extern f32 CParticle_m_SinTable[] __asm__("D_0072D658");
    extern f32 CParticle_m_CosTable[] __asm__("D_0072E658");

    void* AllocMemory(s32 size) __asm__("FUN_002bd148");
    void* CText_Construct(void* mem) __asm__("FUN_003fb340");
    u16* Text_Get(void* text, const char* key) __asm__("FUN_003fb1a8");
    void AsciiToUnicode(const char* src, u16* dst) __asm__("FUN_001a7660");
    u16* EmpireFn_001a7690(u16* dst, u16* src) __asm__("FUN_001a7690");
    u16* EmpireFn_001a76f8(u16* dst, u16* src) __asm__("FUN_001a76f8");
    void EmpireFn_003fb290(u16* s) __asm__("FUN_003fb290");
    void* GetPad(s32 pad) __asm__("FUN_002852a8");
    s32 EmpireFn_00286180(void* pad) __asm__("FUN_00286180");
    void EmpireFn_00371938(f32 target, f32 accel, f32 maxSpeed, f32* val, f32* speed, s32 isAngle) __asm__("FUN_00371938");
    f32 GameCos(f32 angle) __asm__("FUN_0044a0e0");

    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    s64 EmpireFn_00443bc8(u32 a, s32 b) __asm__("FUN_00443bc8");
    void CParticle_AddParticleColor(f32 size, s32 type, void* pos, void* dir, s32 ent, void* col, s32 rot, s32 a7, u8 a8, s32 lifeSpan = 0) __asm__("FUN_001e9078");
    void PlayOneShotScriptObject(s32 soundId, void* pos, s32 unk) __asm__("FUN_00154c38");
    void SpawnObjectDamageEffectParticles(f32 speed, CVectorPad* pos) __asm__("FUN_00291078");
    void SpawnObjectDamageEffect9(f32 speed, CVectorPad* pos, s32 owner) __asm__("FUN_00290c98");
    void SpawnObjectDamageEffect10(f32 speed, CVectorPad* pos, s32 owner) __asm__("FUN_00290e88");
    void SpawnObjectDamageEffect1(CVectorPad* pos, s32 owner, f32 speed) __asm__("FUN_00291250");
    void SpawnObjectDamageEffect2(f32 speed, CVectorPad* pos, s32 owner) __asm__("FUN_002912b8");
    void SpawnObjectDamageEffect3(f32 speed, CVectorPad* pos, s32 owner) __asm__("FUN_00291548");
    void SpawnObjectDamageEffect4(f32 speed, CVectorPad* pos, s32 owner) __asm__("FUN_00291a88");
    void SpawnObjectDamageEffect5(f32 speed, CVectorPad* pos, s32 owner) __asm__("FUN_002917d8");
    void SpawnObjectDamageEffect7(CVectorPad* pos, s32 owner) __asm__("FUN_00291c78");
    void SpawnObjectDamageEffect8(CVectorPad* pos) __asm__("FUN_00291ed0");

    CVectorPad* EmpireFn_00377460(CCamera* cam) __asm__("FUN_00377460");
    f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648");
    f32 NormaliseAngle(f32 angle) __asm__("FUN_00369178");
    void RwCameraSetNearClipPlane(f32 nearClip, void* camera) __asm__("FUN_0018f3b0");
    f32 GameSin(f32 angle) __asm__("FUN_0044a2d0");
    void MakeAngleLessThan180(f32* angle) __asm__("FUN_00371a68");

    s32 CWeapon_IsTypeMelee(CWeapon* weap) __asm__("FUN_002cea70");
    CPed* FindPlayerPed(void) __asm__("FUN_0024a430");
    s32 IsPedInVehicle(CPed* ped) __asm__("FUN_00219d50");
    CVectorPad* GetLockOnCameraTarget(CVectorPad* out, CCam* cam, CPed* ped) __asm__("FUN_002962d8");
    s32 CWorld_ProcessLineOfSight(void* a, void* b, void* c, void* d, s32 e, s32 f, s32 g, s32 h, s32 i = 0, s32 j = 0, s32 k = 0, s32 l = 0, s32 m = 0) __asm__("FUN_001908c0");
    void EmpireFn_002a2868(f32 a, void* b, void* c) __asm__("FUN_002a2868");
    void EmpireFn_00371a98(f32 a, void* b, void* c, void* d, void* e) __asm__("FUN_00371a98");
    void EmpireFn_002924a0(void* cam) __asm__("FUN_002924a0");
    s32 IsPedPlayer(void* veh) __asm__("FUN_0020c310");

    extern char gEmpire_004FF2C8[] __asm__("D_004FF2C8");
    extern const char gEmpire_004B1628[] __asm__("D_004B1628");
    extern const char gEmpire_004B1630[] __asm__("D_004B1630");
    extern const char gEmpire_004B1638[] __asm__("D_004B1638");
    extern const char gEmpire_004B1648[] __asm__("D_004B1648");
    extern const char gEmpire_004B1650[] __asm__("D_004B1650");
    extern const char gEmpire_004B1660[] __asm__("D_004B1660");
    extern const char gEmpire_004B1670[] __asm__("D_004B1670");
    extern const char gEmpire_004B1688[] __asm__("D_004B1688");
    extern const char gEmpire_004B1698[] __asm__("D_004B1698");
    extern const char gEmpire_004B16B0[] __asm__("D_004B16B0");
    extern const char gEmpire_004B16C8[] __asm__("D_004B16C8");
    extern const char gEmpire_004B16D0[] __asm__("D_004B16D0");
    extern const char gEmpire_004B16D8[] __asm__("D_004B16D8");
    extern const char gEmpire_004B16E0[] __asm__("D_004B16E0");
    extern const char gEmpire_004B16E8[] __asm__("D_004B16E8");
    extern const char gEmpire_004B16F0[] __asm__("D_004B16F0");
    extern const char gEmpire_004B16F8[] __asm__("D_004B16F8");
    void FormatString(char* dst, const char* fmt, ...) __asm__("FUN_0045f378");
    f64 fptodp(f32 x) __asm__("FUN_00445600");
    void* CMenuPrefs_GetInstance(void) __asm__("FUN_004769a0");
    char* EmpireFn_003fa798(u16* src) __asm__("FUN_003fa798");
    char* EmpireFn_003fa808(u16* src) __asm__("FUN_003fa808");

    extern u8 gEmpire_00481CD8 __asm__("D_00481CD8");
    extern f32 gEmpire_00481CE4 __asm__("D_00481CE4");
    f32 Acos(f32 x) __asm__("FUN_0044a448");
    void EmpireFn_00404ce8(void* quat, void* axis, f32 angle) __asm__("FUN_00404ce8");
    void EmpireFn_00404be0(void* quat, void* vec) __asm__("FUN_00404be0");

    extern f32 ms_fTimeStep __asm__("D_004CD110");
    void* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
    s32 GetVehicleAppearance(void* veh) __asm__("FUN_003e6938");
    void EmpireFn_002edcd8(void* ik, void* outPos, s32 bone) __asm__("FUN_002edcd8");
    s32 EmpireFn_0040d408(void) __asm__("FUN_0040d408");
    void EmpireFn_0020c468(void* ped) __asm__("FUN_0020c468");
    void UpdateRwFrame(void* ent) __asm__("FUN_003c3208");
    void CEntity_UpdateRpHAnim(void* ent) __asm__("FUN_003c3250");

    s32 EmpireFn_00285c20(void* pad) __asm__("FUN_00285c20");
    s32 CPad_GetLookLeft(void* pad) __asm__("FUN_00285940");
    s32 CPad_GetLookRight(void* pad) __asm__("FUN_00285ab0");
    s32 EmpireFn_00285dd0(void* pad) __asm__("FUN_00285dd0");
    void CHud_Alloc(void) __asm__("FUN_00470cf8");
    void CGameState_Alloc(void) __asm__("FUN_00472cf8");
    u32 EmpireFn_00428a98(void* mgr) __asm__("FUN_00428a98");
    s32 FloatToInt(f32 val) __asm__("FUN_0030c984");
    f32 Tan(f32 x) __asm__("FUN_0044a3c0");
    void EmpireFn_002a5620(void* out, f32* data, u32 time, s32* marker) __asm__("FUN_002a5620");
    void EmpireFn_002a5b40(f32* out, f32* data, u32 time, s32* marker) __asm__("FUN_002a5b40");

    void EmpireFn_0029dab0(void* cam, const CVectorPad* target, f32 orient, f32 speedVar, f32 targetSpeedVar) __asm__("FUN_0029dab0");
    void EmpireFn_00297cb8(void* cam, const CVectorPad* target, f32 orient, f32 speedVar, f32 targetSpeedVar) __asm__("FUN_00297cb8");
    void EmpireFn_0029faf0(void* cam, const CVectorPad* target, f32 orient, f32 speedVar, f32 targetSpeedVar) __asm__("FUN_0029faf0");
    void EmpireFn_002994e8(void* cam, const CVectorPad* target, f32 orient, f32 speedVar, f32 targetSpeedVar) __asm__("FUN_002994e8");
    void EmpireFn_00299610(void* cam, const CVectorPad* target, f32 orient, f32 speedVar, f32 targetSpeedVar) __asm__("FUN_00299610");
    void EmpireFn_0029c280(void* cam, const CVectorPad* target, f32 orient, f32 speedVar, f32 targetSpeedVar) __asm__("FUN_0029c280");
    void EmpireFn_002a4b50(void* cam, const CVectorPad* target, f32 orient, f32 speedVar, f32 targetSpeedVar) __asm__("FUN_002a4b50");
    void EmpireFn_00299998(void* cam, const CVectorPad* target, f32 orient, f32 speedVar, f32 targetSpeedVar) __asm__("FUN_00299998");
    void EmpireFn_00295290(void* cam, const CVectorPad* target, f32 orient, f32 speedVar, f32 targetSpeedVar) __asm__("FUN_00295290");
    void EmpireFn_002968e0(void* cam, const CVectorPad* target, f32 orient, f32 speedVar, f32 targetSpeedVar) __asm__("FUN_002968e0");
    void EmpireFn_002a1de0(void* cam) __asm__("FUN_002a1de0");
    void EmpireFn_002a39b0(void* cam, const CVectorPad* target, f32 orient, f32 speedVar, f32 targetSpeedVar) __asm__("FUN_002a39b0");
    void EmpireFn_0029a8f0(void* cam) __asm__("FUN_0029a8f0");
    void EmpireFn_0029be08(void* cam) __asm__("FUN_0029be08");
    void EmpireFn_00383028(void* cam, s32 flag) __asm__("FUN_00383028");
    void EmpireFn_00383ca8(void* cam, s32 flag) __asm__("FUN_00383ca8");
    void EmpireFn_003846c8(void* cam, s32 flag) __asm__("FUN_003846c8");
    void EmpireFn_003853f8(void* cam, s32 flag) __asm__("FUN_003853f8");
    void EmpireFn_00385aa0(void* cam, s32 flag) __asm__("FUN_00385aa0");
    void EmpireFn_00385ab0(void* cam, s32 flag) __asm__("FUN_00385ab0");
    void EmpireFn_00385b10(void* cam, s32 flag) __asm__("FUN_00385b10");
    void EmpireFn_003861d8(void* cam, s32 flag) __asm__("FUN_003861d8");
    void EmpireFn_003868c0(void* cam, s32 flag) __asm__("FUN_003868c0");

    extern CHud* TheHud __asm__("D_0048F374");
    extern void* gGameState __asm__("D_0048F820");
    extern CLockOnCameraParams gEmpire_00487AD8[3] __asm__("D_00487AD8");
    extern s32 gEmpire_00489084 __asm__("D_00489084");
    extern f32 gEmpire_005149D0 __asm__("D_005149D0");
    extern f32 gEmpire_005149D4 __asm__("D_005149D4");
    extern f32 gEmpire_005149D8 __asm__("D_005149D8");
    extern s32 gEmpire_005149E0 __asm__("D_005149E0");
    extern f32 gEmpire_005149F0 __asm__("D_005149F0");
    extern f32 gEmpire_005149F4 __asm__("D_005149F4");
    extern f32 gEmpire_005149F8 __asm__("D_005149F8");
    extern s32 gEmpire_00514A00 __asm__("D_00514A00");
    extern s32 gEmpire_00514A04 __asm__("D_00514A04");
    extern s32 gEmpire_00514A08 __asm__("D_00514A08");
    extern s32 gEmpire_00514A0C __asm__("D_00514A0C");
    extern s32 gEmpire_00514A10 __asm__("D_00514A10");
    extern f32 gEmpire_00514A14 __asm__("D_00514A14");
    extern f32 gEmpire_00487E28 __asm__("D_00487E28");
    extern f32 gEmpire_00487E20 __asm__("D_00487E20");
    extern s32 gEmpire_00487E24 __asm__("D_00487E24");

    s16 EmpireFn_00286af0(void* pad) __asm__("FUN_00286af0");
    s16 EmpireFn_00286b20(void* pad) __asm__("FUN_00286b20");
    s32 EmpireFn_002867a8(void* pad) __asm__("FUN_002867a8");
    s32 EmpireFn_00286768(void* pad) __asm__("FUN_00286768");
    s32 EmpireFn_00286928(void* pad) __asm__("FUN_00286928");
    s32 EmpireFn_00286a20(void* pad) __asm__("FUN_00286a20");
    f32 PowF(f32 base, f32 exp) __asm__("FUN_0044aa28");
    void EmpireFn_00137d68(f32 val, void* veh) __asm__("FUN_00137d68");
    void DestroyRwMatrix(void* ptr) __asm__("FUN_002c04c8");
    extern s32 CWeapon_bPhotographHasBeenTaken __asm__("D_00481CF8");
    extern s32 CGame_currArea __asm__("D_00489F7C");
    extern f32 gEmpire_00487E2C __asm__("D_00487E2C");
    extern f32 gEmpire_00487E30 __asm__("D_00487E30");
    extern f32 gEmpire_00487E34 __asm__("D_00487E34");
    extern f32 gEmpire_00487E38 __asm__("D_00487E38");
    s32 CWorld_GetIsLineOfSightClear(const CVectorPad* p1, const CVectorPad* p2, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 doSeeThroughCheck, s32 ignoreSomeObjectsFlag, s32 ignoreCameraObjectsFlag) __asm__("FUN_0018fc88");
    void EmpireFn_002a4d90(CCam* cam, f32 radius) __asm__("FUN_002a4d90");

    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern u32 gEmpire_00488284 __asm__("D_00488284");
    extern s32 gEmpire_00488060 __asm__("D_00488060");
    extern s32 CGame_nastyGame __asm__("D_00489F80");
    extern void* gpEmpireMgr __asm__("D_0048F050");
    extern s32 gEmpire_00487AB4 __asm__("D_00487AB4");
    extern s32 gEmpire_00487AB8 __asm__("D_00487AB8");

    void CEmpireMgr_Alloc(void) __asm__("FUN_0046ffb8");
    s32 GetMinutesFromSeconds(s32 totalSeconds) __asm__("FUN_00290c28");
    s32 GetSecondsRemainder(s32 totalSeconds) __asm__("FUN_00290c58");
    s32 GetCamTargetBoatOffsetZ(CCam* cam, f32* outZ) __asm__("FUN_00292440");
    s32 EmpireFn_0028a578(void) __asm__("FUN_0028a578");
    s32 EmpireFn_0028a5c8(void) __asm__("FUN_0028a5c8");
    const char* EmpireFn_0028ace0(f32 val) __asm__("FUN_0028ace0");
}

static inline f32 sqrtf_inline(f32 x) {
    f32 res;
    __asm__("sqrt.s %0, %1" : "=f"(res) : "f"(x));
    return res;
}

#ifdef NON_MATCHING
static inline void* StatsGetTextTable(void) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    return gTextObject;
}

// Logic-verified against SLUS_215.90
s32 CStats::ConstructStatLine(s32 rowIdx) {
#define STAT_LINE_1_IND(varType, left, right1, type, indent) \
    do { \
        if (counter == rowIdx) { \
            varType a = (varType)(right1); \
            BuildStatLine((left), &a, (type), NULL, 0, (indent)); \
            return 0; \
        } \
        counter++; \
    } while (0)

#define STAT_LINE_1(varType, left, right1, type) \
    STAT_LINE_1_IND(varType, left, right1, type, 0)

#define STAT_LINE_2_IND(varType, left, right1, type, right2, time, indent) \
    do { \
        if (counter == rowIdx) { \
            varType a = (varType)(right1); \
            varType b = (varType)(right2); \
            BuildStatLine((left), &a, (type), &b, (time), (indent)); \
            return 0; \
        } \
        counter++; \
    } while (0)

#define STAT_LINE_2(varType, left, right1, type, right2, time) \
    STAT_LINE_2_IND(varType, left, right1, type, right2, time, 0)

#define TEXT_ON_LEFT_IND(name, indent) \
    do { \
        if (counter == rowIdx) { \
            BuildStatLine((name), NULL, 0, NULL, 0, (indent)); \
            return 0; \
        } \
        counter++; \
    } while (0)

#define TEXT_ON_LEFT_GXT(name) \
    TEXT_ON_LEFT_IND(name, 0)

#define FASTEST_TIME_IND(val, str, indent) \
    do { \
        if (counter == rowIdx) { \
            s32 min = GetMinutesFromSeconds(val); \
            s32 sec = GetSecondsRemainder(val); \
            BuildStatLine((str), &min, 0, &sec, 1, (indent)); \
            return 0; \
        } \
        counter++; \
    } while (0)

#define FASTEST_TIME(val, str) \
    FASTEST_TIME_IND(val, str, 0)

    f32 percentCompleted = GetPercentageProgress();
    if (percentCompleted == (f32)(s32)percentCompleted) {
        if (rowIdx == 0) {
            s32 a = (s32)percentCompleted;
            BuildStatLine("PER_COM", &a, 2, NULL, 0, 0);
            return 0;
        }
    } else {
        if (rowIdx == 0) {
            f32 a = percentCompleted;
            BuildStatLine("PER_COM", &a, 5, NULL, 0, 0);
            return 0;
        }
    }

    if (rowIdx == 1) {
        s32 a = MissionsGiven;
        BuildStatLine("NMISON", &a, 0, NULL, 0, 0);
        return 0;
    }

    if (rowIdx == 2) {
        u32 mins = m_snTimeInMilliseconds / 60000;
        s32 hour = (s32)mins / 60;
        s32 minute = (s32)mins % 60;
        BuildStatLine("ST_TIME", &hour, 0, &minute, 1, 0);
        return 0;
    }

    u32 totalMins = (m_snTimeInMilliseconds + gEmpire_00488284) / 60000;
    if (rowIdx == 3) {
        s32 hour = (s32)totalMins / 60;
        s32 minute = (s32)totalMins % 60;
        BuildStatLine("ST_OVTI", &hour, 0, &minute, 1, 0);
        return 0;
    }

    if (rowIdx == 4) {
        s32 a = DaysPassed;
        BuildStatLine("DAYSPS", &a, 0, NULL, 0, 0);
        return 0;
    }

    if (rowIdx == 5) {
        s32 a = SafeHouseVisits;
        BuildStatLine("NUMSHV", &a, 0, NULL, 0, 0);
        return 0;
    }

    s32 counter = 6;

    if (gEmpire_00488060 != 0) {
        TEXT_ON_LEFT_GXT("EMP_STA");
        if (gEmpire_004CD270 != 0) {
            STAT_LINE_1_IND(f32, "ST_E_CD", (f32)gEmpire_004CD270, 3, 4);
        }
        if (gEmpire_004CD274 != 0) {
            STAT_LINE_1_IND(f32, "ST_E_CR", (f32)gEmpire_004CD274, 3, 4);
        }
        if (gEmpire_004CD278 != 0) {
            STAT_LINE_1_IND(f32, "ST_E_BP", (f32)gEmpire_004CD278, 3, 4);
        }
        if (gEmpire_004CD27C != 0) {
            STAT_LINE_1_IND(f32, "ST_E_TE", (f32)gEmpire_004CD27C, 3, 4);
        }

        if (gpEmpireMgr == NULL) {
            CEmpireMgr_Alloc();
        }
        s32 totalEmpires = ((CEmpireMgr*)gpEmpireMgr)->m_nTotalSites;

        if (gEmpire_004CD280 != 0) {
            STAT_LINE_2_IND(s32, "ST_E_OW", gEmpire_004CD280, 0, totalEmpires, 0, 4);
            STAT_LINE_1_IND(s32, "ST_E_OV", ((s32)gEmpire_004CD280 * 100) / totalEmpires, 2, 4);
        }
        if (gEmpire_004CD281 != 0) {
            STAT_LINE_1_IND(s32, "ST_E_OC", ((s32)gEmpire_004CD281 * 100) / totalEmpires, 2, 4);
        }
        if (gEmpire_004CD282 != 0) {
            STAT_LINE_1_IND(s32, "ST_E_OS", ((s32)gEmpire_004CD282 * 100) / totalEmpires, 2, 4);
        }
        if (gEmpire_004CD283 != 0) {
            STAT_LINE_1_IND(s32, "ST_E_OB", ((s32)gEmpire_004CD283 * 100) / totalEmpires, 2, 4);
        }

        u32 attTotal = gEmpire_004CD1FC + gEmpire_004CD200;
        if (attTotal != 0) {
            STAT_LINE_1_IND(s32, "ATT_SUC", (gEmpire_004CD1FC * 100) / attTotal, 2, 4);
        }
        u32 defTotal = gEmpire_004CD204 + gEmpire_004CD208;
        if (defTotal != 0) {
            STAT_LINE_1_IND(s32, "DEF_SUC", (gEmpire_004CD204 * 100) / defTotal, 2, 4);
        }

        for (s32 i = 0; i < 6; i++) {
            char key1[16];
            char key2[16];
            FormatString(key1, "PROP_T%i", i + 2);
            if (gEmpire_004CD1E8[i] == 0) {
                FormatString(key2, "RESP_1");
            } else {
                FormatString(key2, "RES_%i_%i", i + 2, (s32)gEmpire_004CD1E8[i]);
            }
            TEXT_ON_LEFT_IND(key1, 4);
            if (counter == rowIdx) {
                BuildStatLineStr("CUR_RES", key2, 8);
                return 0;
            }
            counter++;
            STAT_LINE_1_IND(s32, "JOBS_CP", gEmpire_0072D3D8[i], 0, 8);
        }
    }

    STAT_LINE_2(s32, "FEST_RP", NumberKillFrenziesPassed, 0, TotalNumberKillFrenzies, 0);
    if (gEmpire_004CD1E0 != 0) {
        STAT_LINE_2(s32, "BAL_BUR", gEmpire_004CD1E0, 0, gEmpire_004CD1E2, 0);
    }

    if (CGame_nastyGame != 0) {
        STAT_LINE_1(s32, "PE_WAST", PeopleKilledByPlayer, 0);
        STAT_LINE_1(s32, "NUM_NS", TotalNumberMissions, 0);
        STAT_LINE_1(s32, "PE_WSOT", PeopleKilledByOthers, 0);
    }

    STAT_LINE_1(s32, "CAR_EXP", CarsExploded, 0);
    STAT_LINE_1(s32, "BOA_EXP", BoatsExploded, 0);
    STAT_LINE_1(s32, "HEL_DST", HelisDestroyed, 0);
    STAT_LINE_1(s32, "TYREPOP", TyresPopped, 0);
    STAT_LINE_1(s32, "ST_STAR", WantedStarsAttained, 0);
    STAT_LINE_1(s32, "ST_STGN", WantedStarsEvaded, 0);
    STAT_LINE_1(s32, "TM_BUST", TimesArrested, 0);
    STAT_LINE_1(s32, "TM_DED", TimesDied, 0);
    STAT_LINE_1(s32, "ST_HEAD", HeadsPopped, 0);

    if (gEmpire_00487AB4 != DaysPassed) {
        gEmpire_00487AB4 = DaysPassed;
        gEmpire_00487AB8 = (s32)((f32)((u32)(m_snTimeInMilliseconds & 0xFF) + 80) * 255.44f);
    }
    STAT_LINE_1(f32, "DAYPLC", (f32)gEmpire_00487AB8, 3);

    s32 mostPatheticGang = 0;
    s32 mostKill = 0;
    for (s32 i = 7; i < 16; i++) {
        if (i == 8 || i == 9 || i == 12) {
            if (PedsKilledOfThisType[i] > mostKill) {
                mostKill = PedsKilledOfThisType[i];
                mostPatheticGang = i;
            }
        }
    }
    if (mostPatheticGang > 0) {
        if (counter == rowIdx) {
            const char* gangStr;
            switch (mostPatheticGang) {
            case 7: gangStr = "ST_GNG1"; break;
            case 8: gangStr = "ST_GNG2"; break;
            case 9: gangStr = "ST_GNG3"; break;
            case 10: gangStr = "ST_GNG4"; break;
            case 11: gangStr = "ST_GNG5"; break;
            case 12: gangStr = "ST_GNG6"; break;
            case 13: gangStr = "ST_GNG7"; break;
            case 14: gangStr = "ST_GNG8"; break;
            case 15: BuildStatLineStr("ST_GANG", "ST_GNG9", 0); return 0;
            default: return 0;
            }
            BuildStatLineStr("ST_GANG", gangStr, 0);
            return 0;
        }
        counter++;
    }

    STAT_LINE_1(s32, "GNG_WST", PedsKilledOfThisType[8] + PedsKilledOfThisType[9] + PedsKilledOfThisType[12], 0);
    STAT_LINE_1(s32, "DED_CRI", PedsKilledOfThisType[18], 0);
    STAT_LINE_1(s32, "KGS_EXP", KgsOfExplosivesUsed, 0);
    STAT_LINE_1(s32, "BUL_FIR", RoundsFiredByPlayer, 0);
    STAT_LINE_1(s32, "BUL_HIT", BulletsThatHit, 0);
    STAT_LINE_1(s32, "ACCURA", RoundsFiredByPlayer == 0 ? 0 : (s32)((f32)BulletsThatHit * 100.0f / (f32)RoundsFiredByPlayer), 2);

    s32 lang = ((CMenuPrefs*)CMenuPrefs_GetInstance())->m_nLanguage;
    if (lang == 0) {
        const f32 milesInMeter = 1.0f / 1670.0f;
        STAT_LINE_1(f32, "FEST_DF", DistanceTravelledOnFoot * milesInMeter, 1);
        STAT_LINE_1(f32, "DISTSWI", DistanceTravelledBySwimming * milesInMeter, 1);
        STAT_LINE_1(f32, "FEST_DC", DistanceTravelledByCar * milesInMeter, 1);
        STAT_LINE_1(f32, "DISTBIK", DistanceTravelledByBike * milesInMeter, 1);
        STAT_LINE_1(f32, "DISTBOA", DistanceTravelledByBoat * milesInMeter, 1);
        STAT_LINE_1(f32, "DISTHEL", DistanceTravelledByHelicopter * milesInMeter, 1);
        STAT_LINE_1(f32, "TOT_DIS",
            (DistanceTravelledOnFoot + DistanceTravelledBySwimming + DistanceTravelledByCar +
             DistanceTravelledByBoat + DistanceTravelledByHelicopter + DistanceTravelledByBike) * milesInMeter, 1);
    } else if (lang >= 0 && lang < 5) {
        STAT_LINE_1(f32, "FESTDFM", (s32)DistanceTravelledOnFoot, 1);
        STAT_LINE_1(f32, "DISTSWM", (s32)DistanceTravelledBySwimming, 1);
        STAT_LINE_1(f32, "FESTDCM", (s32)DistanceTravelledByCar, 1);
        STAT_LINE_1(f32, "DISTBIM", (s32)DistanceTravelledByBike, 1);
        STAT_LINE_1(f32, "DISTBOM", (s32)DistanceTravelledByBoat, 1);
        STAT_LINE_1(f32, "DISTHEM", (s32)DistanceTravelledByHelicopter, 1);
        STAT_LINE_1(f32, "TOTDISM",
            (s32)(DistanceTravelledOnFoot + DistanceTravelledBySwimming + DistanceTravelledByCar +
                  DistanceTravelledByBoat + DistanceTravelledByHelicopter + DistanceTravelledByBike), 1);
    }

    STAT_LINE_1(f32, "MXCARDM", (s32)MaximumJumpDistance, 1);
    STAT_LINE_1(f32, "MXCARJM", (s32)MaximumJumpHeight, 1);
    STAT_LINE_1(s32, "MXFLIP", MaximumJumpFlips, 0);
    STAT_LINE_1(s32, "MXJUMP", MaximumJumpSpins, 4);
    TEXT_ON_LEFT_GXT("BSTSTU");

    switch (BestStuntJump) {
    case 1:  if (counter == rowIdx) { gUString[0] = 0; EmpireFn_001a76f8(gEmpire_004FF5C8, Text_Get(StatsGetTextTable(), "INSTUN")); return 0; } counter++; break;
    case 2:  if (counter == rowIdx) { gUString[0] = 0; EmpireFn_001a76f8(gEmpire_004FF5C8, Text_Get(StatsGetTextTable(), "FLINST")); return 0; } counter++; break;
    case 3:  if (counter == rowIdx) { gUString[0] = 0; EmpireFn_001a76f8(gEmpire_004FF5C8, Text_Get(StatsGetTextTable(), "PRINST")); return 0; } counter++; break;
    case 4:  if (counter == rowIdx) { gUString[0] = 0; EmpireFn_001a76f8(gEmpire_004FF5C8, Text_Get(StatsGetTextTable(), "DBINST")); return 0; } counter++; break;
    case 5:  if (counter == rowIdx) { gUString[0] = 0; EmpireFn_001a76f8(gEmpire_004FF5C8, Text_Get(StatsGetTextTable(), "DBFINS")); return 0; } counter++; break;
    case 6:  if (counter == rowIdx) { gUString[0] = 0; EmpireFn_001a76f8(gEmpire_004FF5C8, Text_Get(StatsGetTextTable(), "DBPINS")); return 0; } counter++; break;
    case 7:  if (counter == rowIdx) { gUString[0] = 0; EmpireFn_001a76f8(gEmpire_004FF5C8, Text_Get(StatsGetTextTable(), "TRINST")); return 0; } counter++; break;
    case 8:  if (counter == rowIdx) { gUString[0] = 0; EmpireFn_001a76f8(gEmpire_004FF5C8, Text_Get(StatsGetTextTable(), "FLTRST")); return 0; } counter++; break;
    case 9:  if (counter == rowIdx) { gUString[0] = 0; EmpireFn_001a76f8(gEmpire_004FF5C8, Text_Get(StatsGetTextTable(), "PRTRST")); return 0; } counter++; break;
    case 10: if (counter == rowIdx) { gUString[0] = 0; EmpireFn_001a76f8(gEmpire_004FF5C8, Text_Get(StatsGetTextTable(), "QUINST")); return 0; } counter++; break;
    case 11: if (counter == rowIdx) { gUString[0] = 0; EmpireFn_001a76f8(gEmpire_004FF5C8, Text_Get(StatsGetTextTable(), "FQUINS")); return 0; } counter++; break;
    case 12: if (counter == rowIdx) { gUString[0] = 0; EmpireFn_001a76f8(gEmpire_004FF5C8, Text_Get(StatsGetTextTable(), "PQUINS")); return 0; } counter++; break;
    default: if (counter == rowIdx) { gUString[0] = 0; EmpireFn_001a76f8(gEmpire_004FF5C8, Text_Get(StatsGetTextTable(), "NOSTUC")); return 0; } counter++; break;
    }

    STAT_LINE_2(s32, "NOUNIF", NumberOfUniqueJumpsFound, 0, TotalNumberOfUniqueJumps, 0);
    STAT_LINE_1(s32, "ST_WHEE", LongestWheelie, 0);
    STAT_LINE_1(f32, "ST_WHED", LongestWheelieDist, 1);
    STAT_LINE_1(s32, "ST_STOP", LongestStoppie, 0);
    STAT_LINE_1(f32, "ST_STOD", LongestStoppieDist, 1);
    STAT_LINE_1(f32, "ST_FAPD", LongestFaceplantDist, 1);
    STAT_LINE_1(s32, "ST_2WHE", Longest2Wheel, 0);
    STAT_LINE_1(f32, "ST_2WHD", Longest2WheelDist, 1);

    if (CriminalsCaught > 0) STAT_LINE_1(s32, "FEST_CC", CriminalsCaught, 0);
    if (HighestLevelVigilanteMission > 0) STAT_LINE_1(s32, "FEST_HV", HighestLevelVigilanteMission, 0);
    if (PassengersDroppedOffWithTaxi > 0) STAT_LINE_1(s32, "PASDRO", PassengersDroppedOffWithTaxi, 0);
    if (MoneyMadeWithTaxi > 0) STAT_LINE_1(f32, "MONTAX", MoneyMadeWithTaxi, 3);
    if (LivesSavedWithAmbulance > 0) STAT_LINE_1(s32, "FEST_LS", LivesSavedWithAmbulance, 0);
    if (HighestLevelAmbulanceMission > 0) STAT_LINE_1(s32, "FEST_HA", HighestLevelAmbulanceMission, 0);
    if (FiresExtinguished > 0) STAT_LINE_1(s32, "FEST_FE", FiresExtinguished, 0);
    if (HighestLevelFireMission > 0) STAT_LINE_1(s32, "FIRELVL", HighestLevelFireMission, 0);

    if (gEmpire_004CD1D8 > 0) STAT_LINE_2(s32, "CARSEXP", gEmpire_004CD1D8, 0, gEmpire_004CD1DC, 0);
    if (gEmpire_004CD20C > 0) STAT_LINE_1(f32, "ST_CRA", gEmpire_004CD20C, 3);
    if (gEmpire_004CD284 > 0) STAT_LINE_1(f32, "ST_CRA2", gEmpire_004CD284, 3);

    if (gEmpire_004CD210 < 0x7fffffff) FASTEST_TIME(gEmpire_004CD210, "BMX_MAL");
    if (gEmpire_004CD214 < 0x7fffffff) FASTEST_TIME(gEmpire_004CD214, "ST_HOVA");
    if (gEmpire_004CD218 < 0x7fffffff) FASTEST_TIME(gEmpire_004CD218, "ST_HOVB");

    if (gEmpire_004CD1F0 > 0) STAT_LINE_1(s32, "FEST_SH", gEmpire_004CD1F0, 0);
    if (gEmpire_004CD21C > 0) STAT_LINE_1(f32, "ST_SLGS", gEmpire_004CD21C, 3);
    if (gEmpire_004CD220 > 0) STAT_LINE_1(s32, "ST_SLHL", gEmpire_004CD220, 0);
    if (gEmpire_004CD224 > 0) STAT_LINE_1(s32, "ST_ARHL", gEmpire_004CD224, 0);
    if (gEmpire_004CD228 > 0) STAT_LINE_1(s32, "ST_HTHL", gEmpire_004CD228, 0);
    if (gEmpire_004CD22C > 0) STAT_LINE_1(s32, "ST_HTSW", gEmpire_004CD22C, 0);
    if (gEmpire_004CD230 > 0) STAT_LINE_1(s32, "ST_FHHL", gEmpire_004CD230, 0);
    if (gEmpire_004CD234 > 0) STAT_LINE_1(s32, "ST_BPHL", gEmpire_004CD234, 0);

    if (gEmpire_004CD238 < 0x7fffffff) FASTEST_TIME(gEmpire_004CD238, "ST_ARFT");
    if (gEmpire_004CD288 < 0x7fffffff) FASTEST_TIME(gEmpire_004CD288, "ST_ARF2");
    if (gEmpire_004CD23C < 0x7fffffff) FASTEST_TIME(gEmpire_004CD23C, "ST_PCJ1");
    if (gEmpire_004CD240 < 0x7fffffff) FASTEST_TIME(gEmpire_004CD240, "ST_PCJ2");
    if (gEmpire_004CD28C < 0x7fffffff) FASTEST_TIME(gEmpire_004CD28C, "ST_PCJ3");
    if (gEmpire_004CD290 < 0x7fffffff) FASTEST_TIME(gEmpire_004CD290, "ST_PCJ4");
    if (gEmpire_004CD244 < 0x7fffffff) FASTEST_TIME(gEmpire_004CD244, "ST_M_FT");
    if (gEmpire_004CD294 < 0x7fffffff) FASTEST_TIME(gEmpire_004CD294, "ST_M_F2");
    if (gEmpire_004CD248 < 0x7fffffff) FASTEST_TIME(gEmpire_004CD248, "ST_H_FT");

    if (gEmpire_004CD1F4 > 0) {
        STAT_LINE_1(s32, "ST_BSDR", gEmpire_004CD1F4, 0);
        STAT_LINE_1(f32, "ST_HDDR", gEmpire_004CD1F8, 1);
    }

    if (gEmpire_004CD25C > 0) {
        STAT_LINE_1(s32, "ST_BSSR", gEmpire_004CD25C, 0);
        FASTEST_TIME(gEmpire_004CD258, "ST_BSST");
        STAT_LINE_1(s32, "ST_BSSA", gEmpire_004CD260, 2);
    }

    for (s32 i = 0; i < 9; i++) {
        if (gEmpire_007419F8[i] != 0x7fffffff) {
            char key[32];
            FormatString(key, "ST_R_%02d", i + 1);
            TEXT_ON_LEFT_GXT(key);
            STAT_LINE_1_IND(s32, "ST_BPOS", gEmpire_007419F8[i], 0, 2);
            FASTEST_TIME_IND(gEmpire_00741A48[i], "ST_FTIM", 2);
            FASTEST_TIME_IND(gEmpire_00741A20[i], "ST_FLAP", 2);
        }
    }

    bool hasHeader = false;
    for (s32 i = 0; i < 8; i++) {
        if (gEmpire_00741B30[i] != 0) {
            if (!hasHeader) {
                TEXT_ON_LEFT_GXT("TT_JSKI");
                hasHeader = true;
            }
            char key[16];
            FormatString(key, "ST_C_%02d", i + 1);
            TEXT_ON_LEFT_IND(key, 2);
            FASTEST_TIME_IND(gEmpire_00741B50[i], "ST_FTIM", 4);
            FASTEST_TIME_IND(gEmpire_00741B30[i], "ST_FLAP", 4);
        }
    }

    hasHeader = false;
    bool hasAny = false;
    for (s32 i = 0; i < 12; i++) {
        if (gEmpire_00741A70[i] != 0) {
            if (!hasHeader) {
                TEXT_ON_LEFT_GXT("ST_SATT");
                hasHeader = true;
                hasAny = true;
            }
            char key[16];
            FormatString(key, "ST_C_%02d", i + 1);
            TEXT_ON_LEFT_IND(key, 2);
            FASTEST_TIME_IND(gEmpire_00741AA0[i], "ST_FTIM", 4);
            FASTEST_TIME_IND(gEmpire_00741A70[i], "ST_FLAP", 4);
        }
    }
    if (gEmpire_004CD24C > 0.0f && hasAny) {
        STAT_LINE_1_IND(f32, "ST_MAIR", gEmpire_004CD24C, 1, 2);
    }

    hasHeader = false;
    hasAny = false;
    for (s32 i = 0; i < 8; i++) {
        if (gEmpire_00741AD0[i] != 0) {
            if (!hasHeader) {
                TEXT_ON_LEFT_GXT("ST_BMXT");
                hasHeader = true;
                hasAny = true;
            }
            char key[16];
            FormatString(key, "ST_C_%02d", i + 1);
            TEXT_ON_LEFT_IND(key, 2);
            FASTEST_TIME_IND(gEmpire_00741AF0[i], "ST_FTIM", 4);
            FASTEST_TIME_IND(gEmpire_00741AD0[i], "ST_FLAP", 4);
        }
    }
    if (gEmpire_004CD250 > 0.0f && hasAny) {
        STAT_LINE_1_IND(f32, "ST_MAIR", gEmpire_004CD250, 1, 2);
    }

    hasHeader = false;
    hasAny = false;
    for (s32 i = 0; i < 4; i++) {
        if (gEmpire_00741B10[i] != 0) {
            if (!hasHeader) {
                TEXT_ON_LEFT_GXT("ST_QBTT");
                hasHeader = true;
                hasAny = true;
            }
            char key[16];
            FormatString(key, "ST_C_%02d", i + 1);
            TEXT_ON_LEFT_IND(key, 2);
            FASTEST_TIME_IND(gEmpire_00741B20[i], "ST_FTIM", 4);
            FASTEST_TIME_IND(gEmpire_00741B10[i], "ST_FLAP", 4);
        }
    }
    if (gEmpire_004CD254 > 0.0f && hasAny) {
        STAT_LINE_1_IND(f32, "ST_MAIR", gEmpire_004CD254, 1, 2);
    }

    hasAny = false;
    if (gEmpire_004CD4B8 != 0) {
        TEXT_ON_LEFT_GXT("TT_GOLF");
        hasAny = true;
        FASTEST_TIME_IND(gEmpire_004CD4BC, "ST_FTIM", 4);
        FASTEST_TIME_IND(gEmpire_004CD4B8, "ST_FLAP", 4);
    }
    if (gEmpire_004CD254 > 0.0f && hasAny) {
        STAT_LINE_1_IND(f32, "ST_MAIR", gEmpire_004CD298, 1, 2);
    }

    if (PhotosTaken > 0) STAT_LINE_1(s32, "ST_PHOT", PhotosTaken, 0);
    if (BestPositions[0] != 0) STAT_LINE_1(s32, "STHC_04", BestPositions[0], 0);
    STAT_LINE_1(s32, "ST_DRWN", TimesDrowned, 0);
    if (SeagullsKilled > 0) STAT_LINE_1(s32, "SEAGULL", SeagullsKilled, 0);

    if (PopulateFavoriteRadioStationList() == 0) {
        if (counter == rowIdx) {
            const char* radioStr;
            switch (EmpireFn_0028a578()) {
            case 0: radioStr = "FEA_FM0"; break;
            case 1: radioStr = "FEA_FM1"; break;
            case 2: radioStr = "FEA_FM2"; break;
            case 3: radioStr = "FEA_FM3"; break;
            case 4: radioStr = "FEA_FM4"; break;
            case 5: radioStr = "FEA_FM5"; break;
            case 6: radioStr = "FEA_FM6"; break;
            case 7: radioStr = "FEA_FM7"; break;
            default: BuildStatLineStr("FST_MFR", "FEA_FM8", 0); return 0;
            }
            BuildStatLineStr("FST_MFR", radioStr, 0);
            return 0;
        }
        counter++;
        if (counter == rowIdx) {
            const char* radioStr;
            switch (EmpireFn_0028a5c8()) {
            case 0: radioStr = "FEA_FM0"; break;
            case 1: radioStr = "FEA_FM1"; break;
            case 2: radioStr = "FEA_FM2"; break;
            case 3: radioStr = "FEA_FM3"; break;
            case 4: radioStr = "FEA_FM4"; break;
            case 5: radioStr = "FEA_FM5"; break;
            case 6: radioStr = "FEA_FM6"; break;
            case 7: radioStr = "FEA_FM7"; break;
            default: BuildStatLineStr("FST_LFR", "FEA_FM8", 0); return 0;
            }
            BuildStatLineStr("FST_LFR", radioStr, 0);
            return 0;
        }
        counter++;
    }

    STAT_LINE_1(s32, "SPRAYIN", Sprayings, 0);
    STAT_LINE_1(f32, "ST_WEAP", WeaponBudget, 3);
    STAT_LINE_1(f32, "ST_AUTO", AutoPaintingBudget, 3);
    STAT_LINE_1(f32, "ST_DAMA", PropertyDamage, 3);

    if (counter == rowIdx) {
        BuildStatLineStr("CHASE", EmpireFn_0028ace0(HighestChaseValue), 0);
        return 0;
    }
    counter++;

    STAT_LINE_1(s32, "TMSOUT", gEmpire_004CD1D0, 0);

    hasHeader = false;
    for (s32 i = 0; i < 16; i++) {
        if ((StatFlags >> i) & 1) {
            if (!hasHeader) {
                TEXT_ON_LEFT_GXT("OUTFITS");
                hasHeader = true;
            }
            char key[16];
            FormatString(key, "OUT_F%i", i + 1);
            TEXT_ON_LEFT_IND(key, 4);
        }
    }

    return counter;

#undef STAT_LINE_1_IND
#undef STAT_LINE_1
#undef STAT_LINE_2_IND
#undef STAT_LINE_2
#undef TEXT_ON_LEFT_IND
#undef TEXT_ON_LEFT_GXT
#undef FASTEST_TIME_IND
#undef FASTEST_TIME
}

extern "C" s32 EmpireFn_0028b2c0(s32 rowIdx) {
    return CStats::ConstructStatLine(rowIdx);
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_0028b2c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CStats::BuildStatLine(const char* key, void* val1, s32 mode, void* val2, s32 flag, s32 indent) {
    if (key == NULL) {
        return;
    }

    gEmpire_004FF2C8[0] = 0;
    if (flag == 1) {
        s32 value = *(s32*)val1;
        if (*(s32*)val2 < 10) {
            FormatString(gEmpire_004FF2C8, gEmpire_004B1628, value);
        } else {
            FormatString(gEmpire_004FF2C8, gEmpire_004B1630, value);
        }
    } else if (val2 != NULL) {
        const char* fmt = NULL;
        f64 converted1 = 0.0;
        char* separator = NULL;

        if (mode == 0 || mode == 2 || mode == 4) {
            if (mode == 0) {
                fmt = gEmpire_004B1638;
            } else if (mode == 2) {
                fmt = gEmpire_004B1660;
            } else {
                fmt = gEmpire_004B1688;
            }
            s32 value1 = *(s32*)val1;
            separator = EmpireFn_003fa808(Text_Get(StatsGetTextTable(), gEmpire_004B1648));
            FormatString(gEmpire_004FF2C8, fmt, value1, separator, *(s32*)val2);
        } else if (mode == 1) {
            fmt = gEmpire_004B1650;
            converted1 = fptodp(*(f32*)val1);
            separator = EmpireFn_003fa808(Text_Get(StatsGetTextTable(), gEmpire_004B1648));
        } else if (mode == 3) {
            CMenuPrefs* prefs = (CMenuPrefs*)CMenuPrefs_GetInstance();
            fmt = prefs->m_nLanguage == 4 ? gEmpire_004B1698 : gEmpire_004B16B0;
            converted1 = fptodp(*(f32*)val1);
            separator = EmpireFn_003fa798(Text_Get(StatsGetTextTable(), gEmpire_004B1648));
        } else if (mode == 5) {
            fmt = gEmpire_004B1670;
            separator = EmpireFn_003fa808(Text_Get(StatsGetTextTable(), gEmpire_004B1648));
            converted1 = fptodp(*(f32*)val1);
        }

        if (mode == 1 || mode == 3 || mode == 5) {
            f64 converted2 = fptodp(*(f32*)val2);
            FormatString(gEmpire_004FF2C8, fmt, converted1, separator, converted2);
        }
    } else if (val1 != NULL) {
        if (mode == 0) {
            FormatString(gEmpire_004FF2C8, gEmpire_004B16C8, *(s32*)val1);
        } else if (mode == 2) {
            FormatString(gEmpire_004FF2C8, gEmpire_004B16D8, *(s32*)val1);
        } else if (mode == 4) {
            FormatString(gEmpire_004FF2C8, gEmpire_004B16E8, *(s32*)val1);
        } else if (mode == 1 || mode == 5 ||
                   (mode == 3 && ((CMenuPrefs*)CMenuPrefs_GetInstance())->m_nLanguage == 4)) {
            const char* fmt;
            if (mode == 1) {
                fmt = gEmpire_004B16D0;
            } else if (mode == 5) {
                fmt = gEmpire_004B16E0;
            } else {
                fmt = gEmpire_004B16F0;
            }
            f64 converted = fptodp(*(f32*)val1);
            FormatString(gEmpire_004FF2C8, fmt, converted);
        } else if (mode == 3) {
            f64 converted = fptodp(*(f32*)val1);
            FormatString(gEmpire_004FF2C8, gEmpire_004B16F8, converted);
        }
    }

    if ((u32)(indent - 1) < 0xFF) {
        u16 buf[256];
        u16 space[8];
        buf[0] = 0;
        AsciiToUnicode(gEmpire_004B1700, space);
        if (indent > 1) {
            for (s32 i = indent - 1; i != 0; i--) {
                EmpireFn_001a7690(buf, space);
            }
        }
        EmpireFn_001a76f8(gUString, buf);
        EmpireFn_001a7690(gUString, Text_Get(StatsGetTextTable(), key));
        EmpireFn_003fb290(gUString);
        AsciiToUnicode(gEmpire_004FF2C8, gEmpire_004FF5C8);
    } else {
        EmpireFn_001a76f8(gUString, Text_Get(StatsGetTextTable(), key));
        EmpireFn_003fb290(gUString);
        AsciiToUnicode(gEmpire_004FF2C8, gEmpire_004FF5C8);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_0028e2b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CStats::BuildStatLineStr(const char* key1, const char* key2, s32 indent) {
    if (key1 == NULL || key2 == NULL) {
        return;
    }

    gEmpire_004FF5C8[0] = 0;
    EmpireFn_001a76f8(gEmpire_004FF5C8, Text_Get(StatsGetTextTable(), key2));

    if ((u32)(indent - 1) < 0xFF) {
        u16 buf[256];
        u16 space[8];
        buf[0] = 0;
        AsciiToUnicode(gEmpire_004B1700, space);
        if (indent > 1) {
            for (s32 i = indent - 1; i != 0; i--) {
                EmpireFn_001a7690(buf, space);
            }
        }
        EmpireFn_001a76f8(gUString, buf);
        EmpireFn_001a7690(gUString, Text_Get(StatsGetTextTable(), key1));
        EmpireFn_003fb290(gUString);
    } else {
        EmpireFn_001a76f8(gUString, Text_Get(StatsGetTextTable(), key1));
        EmpireFn_003fb290(gUString);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_0028e7e8);
#endif

#ifdef NON_MATCHING
void CStats::SaveStats(u8* buf, u32* size) {
    CheckPointReachedSuccessfully();

    *size = sizeof(PeopleKilledByPlayer) +
        sizeof(PeopleKilledByOthers) +
        sizeof(CarsExploded) +
        sizeof(BoatsExploded) +
        sizeof(TyresPopped) +
        sizeof(RoundsFiredByPlayer) +
        sizeof(PedsKilledOfThisType) +
        sizeof(HelisDestroyed) +
        sizeof(ProgressMade) +
        sizeof(TotalProgressInGame) +
        sizeof(KgsOfExplosivesUsed) +
        sizeof(BulletsThatHit) +
        sizeof(HeadsPopped) +
        sizeof(WantedStarsAttained) +
        sizeof(WantedStarsEvaded) +
        sizeof(TimesArrested) +
        sizeof(TimesDied) +
        sizeof(DaysPassed) +
        sizeof(SafeHouseVisits) +
        sizeof(Sprayings) +
        sizeof(MaximumJumpDistance) +
        sizeof(MaximumJumpHeight) +
        sizeof(MaximumJumpFlips) +
        sizeof(MaximumJumpSpins) +
        sizeof(BestStuntJump) +
        sizeof(NumberOfUniqueJumpsFound) +
        sizeof(TotalNumberOfUniqueJumps) +
        sizeof(MissionsGiven) +
        sizeof(PassengersDroppedOffWithTaxi) +
        sizeof(MoneyMadeWithTaxi) +
        sizeof(IndustrialPassed) +
        sizeof(CommercialPassed) +
        sizeof(SuburbanPassed) +
        sizeof(PamphletMissionPassed) +
        sizeof(DistanceTravelledOnFoot) +
        sizeof(DistanceTravelledBySwimming) +
        sizeof(DistanceTravelledByCar) +
        sizeof(DistanceTravelledByBike) +
        sizeof(DistanceTravelledByBoat) +
        sizeof(DistanceTravelledByHelicopter) +
        sizeof(LivesSavedWithAmbulance) +
        sizeof(CriminalsCaught) +
        sizeof(FiresExtinguished) +
        sizeof(HighestLevelVigilanteMission) +
        sizeof(HighestLevelAmbulanceMission) +
        sizeof(HighestLevelFireMission) +
        sizeof(PhotosTaken) +
        sizeof(NumberKillFrenziesPassed) +
        sizeof(TotalNumberKillFrenzies) +
        sizeof(TotalNumberMissions) +
        sizeof(TimesDrowned) +
        sizeof(SeagullsKilled) +
        sizeof(WeaponBudget) +
        sizeof(LongestWheelie) +
        sizeof(LongestStoppie) +
        sizeof(Longest2Wheel) +
        sizeof(LongestWheelieDist) +
        sizeof(LongestStoppieDist) +
        sizeof(Longest2WheelDist) +
        sizeof(LongestFaceplantDist) +
        sizeof(AutoPaintingBudget) +
        sizeof(PropertyDamage) +
        sizeof(StatFlags) +
        sizeof(HighestChaseValue) +
        sizeof(BestPositions) +
        sizeof(KillsSinceLastCheckpoint) +
        sizeof(TotalLegitimateKills) +
        sizeof(LastMissionPassedName) +
        sizeof(CheatedCount) +
        sizeof(gEmpire_004CD24C) +
        sizeof(gEmpire_004CD250) +
        sizeof(gEmpire_004CD254) +
        sizeof(gEmpire_004CD298) +
        sizeof(gEmpire_004CD1D0) +
        sizeof(gEmpire_007419F8) +
        sizeof(gEmpire_00741A20) +
        sizeof(gEmpire_00741A48) +
        sizeof(gEmpire_00741A70) +
        sizeof(gEmpire_00741AA0) +
        sizeof(gEmpire_00741AD0) +
        sizeof(gEmpire_00741AF0) +
        sizeof(gEmpire_00741B10) +
        sizeof(gEmpire_00741B20) +
        sizeof(gEmpire_004CD4B8) +
        sizeof(gEmpire_004CD4BC) +
        sizeof(gEmpire_00741B30) +
        sizeof(gEmpire_00741B50) +
        sizeof(gEmpire_0072D3D8) +
        sizeof(gEmpire_004CD1FC) +
        sizeof(gEmpire_004CD200) +
        sizeof(gEmpire_004CD204) +
        sizeof(gEmpire_004CD208) +
        sizeof(gEmpire_004CD270) +
        sizeof(gEmpire_004CD274) +
        sizeof(gEmpire_004CD278) +
        sizeof(gEmpire_004CD27C) +
        sizeof(gEmpire_004CD1F0) +
        sizeof(gEmpire_004CD21C) +
        sizeof(gEmpire_004CD220) +
        sizeof(gEmpire_004CD20C) +
        sizeof(gEmpire_004CD284) +
        sizeof(gEmpire_004CD210) +
        sizeof(gEmpire_004CD214) +
        sizeof(gEmpire_004CD218) +
        sizeof(gEmpire_004CD224) +
        sizeof(gEmpire_004CD228) +
        sizeof(gEmpire_004CD22C) +
        sizeof(gEmpire_004CD230) +
        sizeof(gEmpire_004CD234) +
        sizeof(gEmpire_004CD238) +
        sizeof(gEmpire_004CD288) +
        sizeof(gEmpire_004CD23C) +
        sizeof(gEmpire_004CD240) +
        sizeof(gEmpire_004CD28C) +
        sizeof(gEmpire_004CD290) +
        sizeof(gEmpire_004CD244) +
        sizeof(gEmpire_004CD294) +
        sizeof(gEmpire_004CD248) +
        sizeof(gEmpire_004CD1F4) +
        sizeof(gEmpire_004CD1F8) +
        sizeof(gEmpire_004CD258) +
        sizeof(gEmpire_004CD25C) +
        sizeof(gEmpire_004CD260) +
        sizeof(FavoriteRadioStationList);

#define CopyToBuf(buf, data) __builtin_memcpy((buf), &(data), sizeof(data)); (buf) += sizeof(data);
    CopyToBuf(buf, PeopleKilledByPlayer);
    CopyToBuf(buf, PeopleKilledByOthers);
    CopyToBuf(buf, CarsExploded);
    CopyToBuf(buf, BoatsExploded);
    CopyToBuf(buf, TyresPopped);
    CopyToBuf(buf, RoundsFiredByPlayer);
    CopyToBuf(buf, PedsKilledOfThisType);
    CopyToBuf(buf, HelisDestroyed);
    CopyToBuf(buf, ProgressMade);
    CopyToBuf(buf, TotalProgressInGame);
    CopyToBuf(buf, KgsOfExplosivesUsed);
    CopyToBuf(buf, BulletsThatHit);
    CopyToBuf(buf, HeadsPopped);
    CopyToBuf(buf, WantedStarsAttained);
    CopyToBuf(buf, WantedStarsEvaded);
    CopyToBuf(buf, TimesArrested);
    CopyToBuf(buf, TimesDied);
    CopyToBuf(buf, DaysPassed);
    CopyToBuf(buf, SafeHouseVisits);
    CopyToBuf(buf, Sprayings);
    CopyToBuf(buf, MaximumJumpDistance);
    CopyToBuf(buf, MaximumJumpHeight);
    CopyToBuf(buf, MaximumJumpFlips);
    CopyToBuf(buf, MaximumJumpSpins);
    CopyToBuf(buf, BestStuntJump);
    CopyToBuf(buf, NumberOfUniqueJumpsFound);
    CopyToBuf(buf, TotalNumberOfUniqueJumps);
    CopyToBuf(buf, MissionsGiven);
    CopyToBuf(buf, PassengersDroppedOffWithTaxi);
    CopyToBuf(buf, MoneyMadeWithTaxi);
    CopyToBuf(buf, IndustrialPassed);
    CopyToBuf(buf, CommercialPassed);
    CopyToBuf(buf, SuburbanPassed);
    CopyToBuf(buf, PamphletMissionPassed);
    CopyToBuf(buf, DistanceTravelledOnFoot);
    CopyToBuf(buf, DistanceTravelledBySwimming);
    CopyToBuf(buf, DistanceTravelledByCar);
    CopyToBuf(buf, DistanceTravelledByBike);
    CopyToBuf(buf, DistanceTravelledByBoat);
    CopyToBuf(buf, DistanceTravelledByHelicopter);
    CopyToBuf(buf, LivesSavedWithAmbulance);
    CopyToBuf(buf, CriminalsCaught);
    CopyToBuf(buf, FiresExtinguished);
    CopyToBuf(buf, HighestLevelVigilanteMission);
    CopyToBuf(buf, HighestLevelAmbulanceMission);
    CopyToBuf(buf, HighestLevelFireMission);
    CopyToBuf(buf, PhotosTaken);
    CopyToBuf(buf, NumberKillFrenziesPassed);
    CopyToBuf(buf, TotalNumberKillFrenzies);
    CopyToBuf(buf, TotalNumberMissions);
    CopyToBuf(buf, TimesDrowned);
    CopyToBuf(buf, SeagullsKilled);
    CopyToBuf(buf, WeaponBudget);
    CopyToBuf(buf, LongestWheelie);
    CopyToBuf(buf, LongestStoppie);
    CopyToBuf(buf, Longest2Wheel);
    CopyToBuf(buf, LongestWheelieDist);
    CopyToBuf(buf, LongestStoppieDist);
    CopyToBuf(buf, Longest2WheelDist);
    CopyToBuf(buf, LongestFaceplantDist);
    CopyToBuf(buf, AutoPaintingBudget);
    CopyToBuf(buf, PropertyDamage);
    CopyToBuf(buf, StatFlags);
    CopyToBuf(buf, HighestChaseValue);
    CopyToBuf(buf, BestPositions);
    CopyToBuf(buf, KillsSinceLastCheckpoint);
    CopyToBuf(buf, TotalLegitimateKills);
    CopyToBuf(buf, LastMissionPassedName);
    CopyToBuf(buf, CheatedCount);
    CopyToBuf(buf, gEmpire_004CD24C);
    CopyToBuf(buf, gEmpire_004CD250);
    CopyToBuf(buf, gEmpire_004CD254);
    CopyToBuf(buf, gEmpire_004CD298);
    CopyToBuf(buf, gEmpire_004CD1D0);
    CopyToBuf(buf, gEmpire_007419F8);
    CopyToBuf(buf, gEmpire_00741A20);
    CopyToBuf(buf, gEmpire_00741A48);
    CopyToBuf(buf, gEmpire_00741A70);
    CopyToBuf(buf, gEmpire_00741AA0);
    CopyToBuf(buf, gEmpire_00741AD0);
    CopyToBuf(buf, gEmpire_00741AF0);
    CopyToBuf(buf, gEmpire_00741B10);
    CopyToBuf(buf, gEmpire_00741B20);
    CopyToBuf(buf, gEmpire_004CD4B8);
    CopyToBuf(buf, gEmpire_004CD4BC);
    CopyToBuf(buf, gEmpire_00741B30);
    CopyToBuf(buf, gEmpire_00741B50);
    CopyToBuf(buf, gEmpire_0072D3D8);
    CopyToBuf(buf, gEmpire_004CD1FC);
    CopyToBuf(buf, gEmpire_004CD200);
    CopyToBuf(buf, gEmpire_004CD204);
    CopyToBuf(buf, gEmpire_004CD208);
    CopyToBuf(buf, gEmpire_004CD270);
    CopyToBuf(buf, gEmpire_004CD274);
    CopyToBuf(buf, gEmpire_004CD278);
    CopyToBuf(buf, gEmpire_004CD27C);
    CopyToBuf(buf, gEmpire_004CD1F0);
    CopyToBuf(buf, gEmpire_004CD21C);
    CopyToBuf(buf, gEmpire_004CD220);
    CopyToBuf(buf, gEmpire_004CD20C);
    CopyToBuf(buf, gEmpire_004CD284);
    CopyToBuf(buf, gEmpire_004CD210);
    CopyToBuf(buf, gEmpire_004CD214);
    CopyToBuf(buf, gEmpire_004CD218);
    CopyToBuf(buf, gEmpire_004CD224);
    CopyToBuf(buf, gEmpire_004CD228);
    CopyToBuf(buf, gEmpire_004CD22C);
    CopyToBuf(buf, gEmpire_004CD230);
    CopyToBuf(buf, gEmpire_004CD234);
    CopyToBuf(buf, gEmpire_004CD238);
    CopyToBuf(buf, gEmpire_004CD288);
    CopyToBuf(buf, gEmpire_004CD23C);
    CopyToBuf(buf, gEmpire_004CD240);
    CopyToBuf(buf, gEmpire_004CD28C);
    CopyToBuf(buf, gEmpire_004CD290);
    CopyToBuf(buf, gEmpire_004CD244);
    CopyToBuf(buf, gEmpire_004CD294);
    CopyToBuf(buf, gEmpire_004CD248);
    CopyToBuf(buf, gEmpire_004CD1F4);
    CopyToBuf(buf, gEmpire_004CD1F8);
    CopyToBuf(buf, gEmpire_004CD258);
    CopyToBuf(buf, gEmpire_004CD25C);
    CopyToBuf(buf, gEmpire_004CD260);
    PopulateFavoriteRadioStationList();
    for (s32 i = 0; i < NUM_RADIOS; i++) {
        CopyToBuf(buf, FavoriteRadioStationList[i]);
    }
#undef CopyToBuf
}

extern "C" void EmpireFn_0028e980(void* buf, u32* size) {
    CStats::SaveStats((u8*)buf, size);
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_0028e980);
#endif

#ifdef NON_MATCHING
void CStats::LoadStats(u8* buf, u32 size) {
#define CopyFromBuf(buf, data) __builtin_memcpy(&(data), (buf), sizeof(data)); (buf) += sizeof(data);
    CopyFromBuf(buf, PeopleKilledByPlayer);
    CopyFromBuf(buf, PeopleKilledByOthers);
    CopyFromBuf(buf, CarsExploded);
    CopyFromBuf(buf, BoatsExploded);
    CopyFromBuf(buf, TyresPopped);
    CopyFromBuf(buf, RoundsFiredByPlayer);
    CopyFromBuf(buf, PedsKilledOfThisType);
    CopyFromBuf(buf, HelisDestroyed);
    CopyFromBuf(buf, ProgressMade);
    CopyFromBuf(buf, TotalProgressInGame);
    CopyFromBuf(buf, KgsOfExplosivesUsed);
    CopyFromBuf(buf, BulletsThatHit);
    CopyFromBuf(buf, HeadsPopped);
    CopyFromBuf(buf, WantedStarsAttained);
    CopyFromBuf(buf, WantedStarsEvaded);
    CopyFromBuf(buf, TimesArrested);
    CopyFromBuf(buf, TimesDied);
    CopyFromBuf(buf, DaysPassed);
    CopyFromBuf(buf, SafeHouseVisits);
    CopyFromBuf(buf, Sprayings);
    CopyFromBuf(buf, MaximumJumpDistance);
    CopyFromBuf(buf, MaximumJumpHeight);
    CopyFromBuf(buf, MaximumJumpFlips);
    CopyFromBuf(buf, MaximumJumpSpins);
    CopyFromBuf(buf, BestStuntJump);
    CopyFromBuf(buf, NumberOfUniqueJumpsFound);
    CopyFromBuf(buf, TotalNumberOfUniqueJumps);
    CopyFromBuf(buf, MissionsGiven);
    CopyFromBuf(buf, PassengersDroppedOffWithTaxi);
    CopyFromBuf(buf, MoneyMadeWithTaxi);
    CopyFromBuf(buf, IndustrialPassed);
    CopyFromBuf(buf, CommercialPassed);
    CopyFromBuf(buf, SuburbanPassed);
    CopyFromBuf(buf, PamphletMissionPassed);
    CopyFromBuf(buf, DistanceTravelledOnFoot);
    CopyFromBuf(buf, DistanceTravelledBySwimming);
    CopyFromBuf(buf, DistanceTravelledByCar);
    CopyFromBuf(buf, DistanceTravelledByBike);
    CopyFromBuf(buf, DistanceTravelledByBoat);
    CopyFromBuf(buf, DistanceTravelledByHelicopter);
    CopyFromBuf(buf, LivesSavedWithAmbulance);
    CopyFromBuf(buf, CriminalsCaught);
    CopyFromBuf(buf, FiresExtinguished);
    CopyFromBuf(buf, HighestLevelVigilanteMission);
    CopyFromBuf(buf, HighestLevelAmbulanceMission);
    CopyFromBuf(buf, HighestLevelFireMission);
    CopyFromBuf(buf, PhotosTaken);
    CopyFromBuf(buf, NumberKillFrenziesPassed);
    CopyFromBuf(buf, TotalNumberKillFrenzies);
    CopyFromBuf(buf, TotalNumberMissions);
    CopyFromBuf(buf, TimesDrowned);
    CopyFromBuf(buf, SeagullsKilled);
    CopyFromBuf(buf, WeaponBudget);
    CopyFromBuf(buf, LongestWheelie);
    CopyFromBuf(buf, LongestStoppie);
    CopyFromBuf(buf, Longest2Wheel);
    CopyFromBuf(buf, LongestWheelieDist);
    CopyFromBuf(buf, LongestStoppieDist);
    CopyFromBuf(buf, Longest2WheelDist);
    CopyFromBuf(buf, LongestFaceplantDist);
    CopyFromBuf(buf, AutoPaintingBudget);
    CopyFromBuf(buf, PropertyDamage);
    CopyFromBuf(buf, StatFlags);
    CopyFromBuf(buf, HighestChaseValue);
    CopyFromBuf(buf, BestPositions);
    CopyFromBuf(buf, KillsSinceLastCheckpoint);
    CopyFromBuf(buf, TotalLegitimateKills);
    CopyFromBuf(buf, LastMissionPassedName);
    CopyFromBuf(buf, CheatedCount);
    CopyFromBuf(buf, gEmpire_004CD24C);
    CopyFromBuf(buf, gEmpire_004CD250);
    CopyFromBuf(buf, gEmpire_004CD254);
    CopyFromBuf(buf, gEmpire_004CD298);
    CopyFromBuf(buf, gEmpire_004CD1D0);
    CopyFromBuf(buf, gEmpire_007419F8);
    CopyFromBuf(buf, gEmpire_00741A20);
    CopyFromBuf(buf, gEmpire_00741A48);
    CopyFromBuf(buf, gEmpire_00741A70);
    CopyFromBuf(buf, gEmpire_00741AA0);
    CopyFromBuf(buf, gEmpire_00741AD0);
    CopyFromBuf(buf, gEmpire_00741AF0);
    CopyFromBuf(buf, gEmpire_00741B10);
    CopyFromBuf(buf, gEmpire_00741B20);
    CopyFromBuf(buf, gEmpire_004CD4B8);
    CopyFromBuf(buf, gEmpire_004CD4BC);
    CopyFromBuf(buf, gEmpire_00741B30);
    CopyFromBuf(buf, gEmpire_00741B50);
    CopyFromBuf(buf, gEmpire_0072D3D8);
    CopyFromBuf(buf, gEmpire_004CD1FC);
    CopyFromBuf(buf, gEmpire_004CD200);
    CopyFromBuf(buf, gEmpire_004CD204);
    CopyFromBuf(buf, gEmpire_004CD208);
    CopyFromBuf(buf, gEmpire_004CD270);
    CopyFromBuf(buf, gEmpire_004CD274);
    CopyFromBuf(buf, gEmpire_004CD278);
    CopyFromBuf(buf, gEmpire_004CD27C);
    CopyFromBuf(buf, gEmpire_004CD1F0);
    CopyFromBuf(buf, gEmpire_004CD21C);
    CopyFromBuf(buf, gEmpire_004CD220);
    CopyFromBuf(buf, gEmpire_004CD20C);
    CopyFromBuf(buf, gEmpire_004CD284);
    CopyFromBuf(buf, gEmpire_004CD210);
    CopyFromBuf(buf, gEmpire_004CD214);
    CopyFromBuf(buf, gEmpire_004CD218);
    CopyFromBuf(buf, gEmpire_004CD224);
    CopyFromBuf(buf, gEmpire_004CD228);
    CopyFromBuf(buf, gEmpire_004CD22C);
    CopyFromBuf(buf, gEmpire_004CD230);
    CopyFromBuf(buf, gEmpire_004CD234);
    CopyFromBuf(buf, gEmpire_004CD238);
    CopyFromBuf(buf, gEmpire_004CD288);
    CopyFromBuf(buf, gEmpire_004CD23C);
    CopyFromBuf(buf, gEmpire_004CD240);
    CopyFromBuf(buf, gEmpire_004CD28C);
    CopyFromBuf(buf, gEmpire_004CD290);
    CopyFromBuf(buf, gEmpire_004CD244);
    CopyFromBuf(buf, gEmpire_004CD294);
    CopyFromBuf(buf, gEmpire_004CD248);
    CopyFromBuf(buf, gEmpire_004CD1F4);
    CopyFromBuf(buf, gEmpire_004CD1F8);
    CopyFromBuf(buf, gEmpire_004CD258);
    CopyFromBuf(buf, gEmpire_004CD25C);
    CopyFromBuf(buf, gEmpire_004CD260);
    for (s32 i = 0; i < NUM_RADIOS; i++) {
        CopyFromBuf(buf, FavoriteRadioStationList[i]);
    }
#undef CopyFromBuf
}

extern "C" void EmpireFn_0028fab8(void* buf, u32 size) {
    CStats::LoadStats((u8*)buf, size);
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_0028fab8);
#endif

#ifdef NON_MATCHING
s32 GetMinutesFromSeconds(s32 totalSeconds) {
    s32 minutes = 0;
    while (totalSeconds >= 60) {
        totalSeconds -= 60;
        minutes++;
    }
    return minutes;
}

s32 GetSecondsRemainder(s32 totalSeconds) {
    while (totalSeconds >= 60) {
        totalSeconds -= 60;
    }
    return totalSeconds >= 0 ? totalSeconds : -totalSeconds;
}
#else
extern "C" {
    s32 EmpireFn_00292440(s32 cam, f32* outZ) __asm__("FUN_00292440");
}

extern "C" s32 GetMinutesFromSeconds(s32 val) {
    s32 count = 0;
    while (val >= 60) {
        val -= 60;
        count++;
    }
    return count;
}

extern "C" s32 GetSecondsRemainder(s32 val) {
    while (val >= 60) {
        val -= 60;
    }
    return val > -1 ? val : -val;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void SpawnObjectDamageEffect9(f32 speed, CVectorPad* pos, s32 owner) {
    u32 colors[2];
    CVector dir;
    const f32 minXY = -0.35f;
    const f32 maxXY = 0.35f;
    const f32 minZ = 0.1f;
    const f32 maxSize = 0.05f;
    const f32 minSize = 0.01f;

    colors[0] = gEmpire_004B1790[0];
    colors[1] = gEmpire_004B1790[1];

    for (s32 i = 9; i >= 0; i--) {
        f32 rangeXY = maxXY - minXY;
        dir.x = minXY + rangeXY * RandFloat01();
        dir.y = minXY + rangeXY * RandFloat01();
        dir.z = speed * 0.0002f + minZ + (0.25f - minZ) * RandFloat01();
        s64 randomRange = EmpireFn_00443bc8(GetRandomNumber(), 80);
        gEmpire_00487ABC++;
        u8 flags = gEmpire_00487ABC & 3;
        f32 size = (maxSize - minSize) * RandFloat01() + minSize;
        u32* color = &colors[(gEmpire_00487ABC & 1) == 0 ? 1 : 0];
        s32 rotation = (s32)(((u64)randomRange << 1) >> 32) - 40;
        CParticle_AddParticleColor(size, 0x3E, pos, &dir, 0, color, rotation, 0, flags, 0);
    }
    PlayOneShotScriptObject(0x50, pos, owner);
}

// Logic-verified against SLUS_215.90
void SpawnObjectDamageEffect10(f32 speed, CVectorPad* pos, s32 owner) {
    u32 colors[2];
    CVector dir;
    const f32 minXY = -0.35f;
    const f32 maxXY = 0.35f;
    const f32 minZ = 0.1f;
    const f32 maxSize = 0.05f;
    const f32 minSize = 0.01f;

    colors[0] = gEmpire_004B1790[0];
    colors[1] = gEmpire_004B1790[1];

    for (s32 i = 9; i >= 0; i--) {
        f32 rangeXY = maxXY - minXY;
        dir.x = minXY + rangeXY * RandFloat01();
        dir.y = minXY + rangeXY * RandFloat01();
        dir.z = speed * 0.0002f + minZ + (0.25f - minZ) * RandFloat01();
        s64 randomRange = EmpireFn_00443bc8(GetRandomNumber(), 80);
        gEmpire_00487ABC++;
        u8 flags = gEmpire_00487ABC & 3;
        f32 size = (maxSize - minSize) * RandFloat01() + minSize;
        u32* color = &colors[(gEmpire_00487ABC & 1) == 0 ? 1 : 0];
        s32 rotation = (s32)(((u64)randomRange << 1) >> 32) - 40;
        CParticle_AddParticleColor(size, 0x3E, pos, &dir, 0, color, rotation, 0, flags, 0);
    }
    PlayOneShotScriptObject(0x50, pos, owner);
}

// Logic-verified against SLUS_215.90
void SpawnObjectDamageEffectParticles(f32 speed, CVectorPad* pos) {
    u32 colors[2];
    CVector dir;
    const f32 minXY = -0.35f;
    const f32 maxXY = 0.35f;
    const f32 minZ = 0.1f;
    const f32 maxSize = 0.2f;
    const f32 minSize = 0.02f;

    colors[0] = gEmpire_004B1798[0];
    colors[1] = gEmpire_004B1798[1];

    for (s32 i = 9; i >= 0; i--) {
        f32 rangeXY = maxXY - minXY;
        dir.x = minXY + rangeXY * RandFloat01();
        dir.y = minXY + rangeXY * RandFloat01();
        dir.z = speed * 0.0002f + minZ + (0.25f - minZ) * RandFloat01();
        s64 randomRange = EmpireFn_00443bc8(GetRandomNumber(), 80);
        gEmpire_00487ABC++;
        u8 flags = gEmpire_00487ABC & 3;
        f32 size = (maxSize - minSize) * RandFloat01() + minSize;
        u32* color = &colors[(gEmpire_00487ABC & 1) == 0 ? 1 : 0];
        s32 rotation = (s32)(((u64)randomRange << 1) >> 32) - 40;
        CParticle_AddParticleColor(size, 0x3E, pos, &dir, 0, color, rotation, 0, flags, 0);
    }
}

// Logic-verified against SLUS_215.90
void SpawnObjectDamageEffect1(CVectorPad* pos, s32 owner, f32 speed) {
    CVectorPad localPos = *pos;
    SpawnObjectDamageEffectParticles(speed, &localPos);
    PlayOneShotScriptObject(0x54, pos, owner);
}

// Logic-verified against SLUS_215.90
void SpawnObjectDamageEffect2(f32 speed, CVectorPad* pos, s32 owner) {
    CVector dir;
    const f32 forwardSpeed = speed * 0.0002f;
    const f32 minXY = -0.35f;
    const f32 maxXY = 0.35f;
    const f32 minSize = 0.02f;
    const f32 maxSize = 0.2f;

    for (s32 i = 44; i >= 0; i--) {
        const f32 rangeXY = maxXY - minXY;
        dir.x = minXY + rangeXY * RandFloat01();
        dir.y = minXY + rangeXY * RandFloat01();
        dir.z = forwardSpeed + RandFloat01() * 0.15f + 0.1f;

        const s64 randomRange = EmpireFn_00443bc8(GetRandomNumber(), 80);
        const s32 rotation = (s32)(((u64)randomRange << 1) >> 32) - 40;
        gEmpire_00487ABC++;
        const u8 flags = gEmpire_00487ABC & 3;

        const f32 size = minSize + (maxSize - minSize) * RandFloat01();
        const f32 shade = RandFloat01() * 0.5f + 0.5f;
        const u32 channel = (u32)(s32)(shade * 128.0f) & 0xFF;
        u32 color = channel | (channel << 8) | (channel << 16) | 0xFF000000;
        CParticle_AddParticleColor(size, 0x3E, pos, &dir, 0, &color, rotation, 0, flags, 0);
    }
    PlayOneShotScriptObject(0x51, pos, owner);
}

// Logic-verified against SLUS_215.90
void SpawnObjectDamageEffect3(f32 speed, CVectorPad* pos, s32 owner) {
    CVector dir;
    const f32 forwardSpeed = speed * 0.0002f;
    const f32 minXY = -0.35f;
    const f32 maxXY = 0.35f;
    const f32 minSize = 0.01f;
    const f32 maxSize = 0.04f;

    for (s32 i = 19; i >= 0; i--) {
        const f32 rangeXY = maxXY - minXY;
        dir.x = minXY + rangeXY * RandFloat01();
        dir.y = minXY + rangeXY * RandFloat01();
        dir.z = forwardSpeed + RandFloat01() * 0.15f + 0.1f;

        const s64 randomRange = EmpireFn_00443bc8(GetRandomNumber(), 80);
        const s32 rotation = (s32)(((u64)randomRange << 1) >> 32) - 40;
        gEmpire_00487ABC++;
        const u8 flags = gEmpire_00487ABC & 3;

        const f32 size = minSize + (maxSize - minSize) * RandFloat01();
        const f32 shade = RandFloat01() * 0.5f + 0.5f;
        const u32 channel = (u32)(s32)(shade * 128.0f) & 0xFF;
        u32 color = channel | (channel << 8) | (channel << 16) | 0xFF000000;
        CParticle_AddParticleColor(size, 0x3E, pos, &dir, 0, &color, rotation, 0, flags, 0);
    }
    PlayOneShotScriptObject(0x51, pos, owner);
}

// Logic-verified against SLUS_215.90
void SpawnObjectDamageEffect5(f32 speed, CVectorPad* pos, s32 owner) {
    union EffectColorSet {
        u64 packed[2];
        u32 colors[4];
    } secondaryColors;
    u32 primaryColors[2];
    CVector dir;
    CVector secondaryDir;

    primaryColors[0] = gEmpire_004B17A0[0];
    primaryColors[1] = gEmpire_004B17A0[1];
    const f32 forwardSpeed = speed * 0.0002f;
    const f32 minSize = 0.02f;
    const f32 maxSize = 0.2f;
    const f32 half = 0.5f;

    for (s32 i = 0; i < 16; i++) {
        dir.x = RandFloat01() * 0.7f - 0.35f;
        dir.y = RandFloat01() * 0.7f - 0.35f;
        dir.z = forwardSpeed + RandFloat01() * 0.15f + 0.1f;

        const s64 randomRange = EmpireFn_00443bc8(GetRandomNumber(), 80);
        const s32 rotation = (s32)(((u64)randomRange << 1) >> 32) - 40;
        gEmpire_00487ABC++;
        const u8 flags = gEmpire_00487ABC & 3;

        const f32 size = minSize + (maxSize - minSize) * RandFloat01();
        u32* color = &primaryColors[(gEmpire_00487ABC & 1) == 0 ? 1 : 0];
        CParticle_AddParticleColor(size, 0x3E, pos, &dir, 0, color, rotation, 0, flags, 0);

        if (i % 7 == 0) {
            secondaryColors.packed[0] = gEmpire_004B17A8[0];
            secondaryColors.packed[1] = gEmpire_004B17A8[1];
            secondaryDir.x = dir.x * half;
            secondaryDir.y = dir.y * half;
            secondaryDir.z = dir.z * half;
            CParticle_AddParticleColor(0.1f, 9, pos, &secondaryDir, 0,
                         &secondaryColors.colors[gEmpire_00487ABC & 3], rotation, 0, 1, 0);
        }
    }
    PlayOneShotScriptObject(0x53, pos, owner);
}

// Logic-verified against SLUS_215.90
void SpawnObjectDamageEffect4(f32 speed, CVectorPad* pos, s32 owner) {
    u32 colors[2];
    CVector dir;
    const f32 minXY = -0.35f;
    const f32 maxXY = 0.35f;
    const f32 minZ = 0.1f;
    const f32 minSize = 0.02f;
    const f32 maxSize = 0.2f;

    colors[0] = gEmpire_004B1798[0];
    colors[1] = gEmpire_004B1798[1];

    for (s32 i = 31; i >= 0; i--) {
        const f32 rangeXY = maxXY - minXY;
        dir.x = minXY + rangeXY * RandFloat01();
        dir.y = minXY + rangeXY * RandFloat01();
        dir.z = speed * 0.0002f + minZ + (0.25f - minZ) * RandFloat01();

        const s64 randomRange = EmpireFn_00443bc8(GetRandomNumber(), 80);
        const s32 rotation = (s32)(((u64)randomRange << 1) >> 32) - 40;
        gEmpire_00487ABC++;
        const u8 flags = gEmpire_00487ABC & 3;

        const f32 size = (maxSize - minSize) * RandFloat01() + minSize;
        u32* color = &colors[(gEmpire_00487ABC & 1) == 0 ? 1 : 0];
        CParticle_AddParticleColor(size, 0x3E, pos, &dir, 0, color, rotation, 0, flags, 0);
    }
    PlayOneShotScriptObject(0x53, pos, owner);
}

// Logic-verified against SLUS_215.90
void SpawnObjectDamageEffect7(CVectorPad* pos, s32 owner) {
    CVector dir;
    const f32 minXY = -0.005f;
    const f32 maxXY = 0.005f;
    const f32 minZ = -0.01f;

    for (s32 i = 4; i >= 0; i--) {
        const f32 rangeXY = maxXY - minXY;
        dir.x = minXY + rangeXY * RandFloat01();
        dir.y = minXY + rangeXY * RandFloat01();
        dir.z = minZ + -minZ * RandFloat01();

        const s64 randomRange = EmpireFn_00443bc8(GetRandomNumber(), 80);
        const s32 rotation = (s32)(((u64)randomRange << 1) >> 32) - 40;
        gEmpire_00487ABC++;
        const u8 flags = gEmpire_00487ABC & 3;

        RandFloat01(); // Consume one random value to keep the sequence aligned.
        const f32 shade = RandFloat01() * 0.25f + 0.5f;
        const u32 channel = (u32)(s32)(shade * 128.0f) & 0xFF;
        u32 color = channel | (channel << 8) | (channel << 16) | 0x80000000;
        CParticle_AddParticleColor(0.1f, 0x16, pos, &dir, 0, &color, rotation, 0, flags, 0);
    }
    PlayOneShotScriptObject(0x28, pos, owner);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/empire", FUN_00290c98);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00290e88);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00291078);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00291250);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_002912b8);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00291548);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_002917d8);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00291a88);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00291c78);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void SpawnObjectDamageEffect8(CVectorPad* pos) {
    CVectorPad dir;
    dir.x = TheCamera.m_matrix.pos.x - pos->x;
    dir.y = TheCamera.m_matrix.pos.y - pos->y;
    dir.z = 0.0f;
    if (dir.x * dir.x + dir.y * dir.y < 0.01f) {
        dir.x = 1.0f;
    }
    f32 magSq = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
    if (magSq <= 0.0f) {
        dir.x = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_inline(magSq);
        dir.x *= inv;
        dir.y *= inv;
        dir.z *= inv;
    }

    CVectorPad up(0.0f, 0.0f, 1.0f);
    CVectorPad right(
        up.y * dir.z - up.z * dir.y,
        up.z * dir.x - up.x * dir.z,
        up.x * dir.y - up.y * dir.x
    );

    for (s32 i = 0; i < 12; i++) {
        u32 idx = (s32)((f32)i * 85.333336f) & 0x3FF;
        f32 c = CParticle_m_SinTable[idx] * 0.1f;
        f32 s = CParticle_m_CosTable[idx] * 0.1f;
        CVectorPad vel(
            s * up.x + c * right.x,
            s * up.y + c * right.y,
            s * up.z + c * right.z
        );
        u32 col = 0;
        f32 size = (2.0f - 1.5f) * RandFloat01() + 1.5f;
        CParticle_AddParticleColor(size, 0x4F, pos, &vel, 0, &col, 0, 0, 0, 1000);
    }
    PlayOneShotScriptObject(0x27, pos, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_00291ed0);
#endif

INCLUDE_ASM("asm/nonmatchings/empire", func_002921D0);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CCam::ClipIfPedInFrontOfPlayer(void) {
    CEntity* target = static_cast<CEntity*>(TheCamera.m_pTargetEntity);
    const CVectorPad* camPos = EmpireFn_00377460(&TheCamera);
    CVectorPad targetPos = target->m_matrix.pos;
    CVectorPad delta(targetPos.x - camPos->x, targetPos.y - camPos->y, targetPos.z - camPos->z);
    CVectorAtan2(delta.y, delta.x);

    f32 camAngle = CVectorAtan2(TheCamera.m_matrix.up.y, TheCamera.m_matrix.up.x);
    if (camAngle < 0.0f) {
        camAngle += 6.2831855f;
    }

    CPed* player = gPlayers[PlayerInFocus].m_pPed;
    s32 idx = 0;
    bool found = false;
    u16 numNearPeds = player->m_nNumNearPeds;
    if (numNearPeds != 0) {
        while (idx < (s32)numNearPeds && !found) {
            CPed* nearPed = player->m_apNearPeds[idx];
            if (nearPed == NULL || nearPed->m_nPedState == 0x3A) {
                idx++;
            } else {
                found = true;
            }
        }
    }

    if (found) {
        CPed* nearPed = player->m_apNearPeds[idx];
        const CVectorPad* gameCamPos = EmpireFn_00377460(&TheCamera);
        f32 dx = nearPed->m_matrix.pos.x - gameCamPos->x;
        f32 dy = nearPed->m_matrix.pos.y - gameCamPos->y;
        f32 pedAngle = CVectorAtan2(dy, dx);
        if (pedAngle < 0.0f) {
            pedAngle += 6.2831855f;
        }
        f32 diff = NormaliseAngle(camAngle - pedAngle);
        if (diff < 0.0f) {
            diff = -diff;
        }
        if (diff < 1.5707964f) {
            f32 dist = sqrtf_inline(dx * dx + dy * dy);
            if (dist < 1.25f) {
                f32 nearClip = 0.9f - (1.25f - dist);
                if (nearClip < 0.05f) {
                    nearClip = 0.05f;
                }
                RwCameraSetNearClipPlane(nearClip, Scene_camera);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_002921d8);
#endif

#ifdef NON_MATCHING
s32 GetCamTargetBoatOffsetZ(CCam* cam, f32* outZ) {
    CEntity* target = cam->CamTargetEntity;
    if (target == NULL) {
        return 0;
    }
    CVehicleModelInfo* modelInfo = (CVehicleModelInfo*)CModelInfo::GetModelInfo(target->m_nModelIndex);
    struct BoatCamHandling {
        u8 pad00[0x1C];
        f32 camOffsetZ;
    };
    BoatCamHandling* handling = (BoatCamHandling*)modelInfo->m_pHandling168;
    if (handling != NULL) {
        *outZ = handling->camOffsetZ;
        return 1;
    }
    return 0;
}
#else
extern "C" s32 EmpireFn_00292440(s32 cam, f32* outZ) {
    CEntity* target = *(CEntity**)(cam + 0x70);
    if (target == 0) {
        return 0;
    }
    s16 mi = target->m_nModelIndex;
    s32 modelInfo = (mi < ms_numModelInfos) ? *(s32*)(mi * 4 + ms_modelInfoPtrs) : 0;
    s32 colModel = *(s32*)(modelInfo + 0x44);
    if (colModel != 0) {
        *outZ = *(f32*)(colModel + 0x1C);
        return 1;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
void CCam::GetVectorsReadyForRW(void) {
    Up = CVectorPad(0.0f, 0.0f, 1.0f);
    CVehicle* target = (CVehicle*)CamTargetEntity;
    if (target != NULL && (target->m_vehType == 1 || target->m_vehType == 2)) {
        f32 f0 = sqrtf_inline(target->m_vecFrictionMoveSpeed.x * target->m_vecFrictionMoveSpeed.x +
                              target->m_vecFrictionMoveSpeed.y * target->m_vecFrictionMoveSpeed.y) * 0.65449846f;
        f32 maxAngle = 0.09817477f;
        if (f0 >= 0.09817477f) {
            maxAngle = f0 < 0.19634955f ? f0 : 0.19634955f;
        }
        CVectorPad targetUp = target->m_matrix.at;
        if (targetUp.z < 0.0f) {
            targetUp.z = -targetUp.z;
        }
        f32 angle = Acos(Up.x * targetUp.x + Up.y * targetUp.y + Up.z * targetUp.z);
        if ((angle < 0.0f ? -angle : angle) >= maxAngle) {
            CVectorPad axis(
                Up.y * targetUp.z - Up.z * targetUp.y,
                -Up.x * targetUp.z + Up.z * targetUp.x,
                Up.x * targetUp.y - Up.y * targetUp.x
            );
            u8 quat[16];
            EmpireFn_00404ce8(quat, &axis, maxAngle - angle);
            EmpireFn_00404be0(quat, &targetUp);
        }
        Up = targetUp;
    } else if (gEmpire_00481CD8 != 0) {
        CVectorPad right(
            Front.y * Up.z - Front.z * Up.y,
            -Front.x * Up.z + Front.z * Up.x,
            Front.x * Up.y - Front.y * Up.x
        );
        f32 rLenSq = right.x * right.x + right.y * right.y + right.z * right.z;
        if (rLenSq <= 0.0f) {
            right.x = 1.0f;
        } else {
            f32 inv = 1.0f / sqrtf_inline(rLenSq);
            right.x *= inv;
            right.y *= inv;
            right.z *= inv;
        }
        right.x *= gEmpire_00481CE4;
        right.y *= gEmpire_00481CE4;
        right.z *= gEmpire_00481CE4;
        f32 d = 10.0f - (f32)gEmpire_00481CD8;
        f32 invScale = 1.0f / (d < 0.0f ? -d : d);
        Up.x += invScale * right.x * 0.5f;
        Up.y += invScale * right.y * 0.5f;
        Up.z += invScale * right.z * 0.5f;
        f32 uLenSq = Up.x * Up.x + Up.y * Up.y + Up.z * Up.z;
        if (uLenSq <= 0.0f) {
            Up.x = 1.0f;
        } else {
            f32 inv = 1.0f / sqrtf_inline(uLenSq);
            Up.x *= inv;
            Up.y *= inv;
            Up.z *= inv;
        }
    }

    f32 fLenSq = Front.x * Front.x + Front.y * Front.y + Front.z * Front.z;
    if (fLenSq <= 0.0f) {
        Front.x = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_inline(fLenSq);
        Front.x *= inv;
        Front.y *= inv;
        Front.z *= inv;
    }

    if (Front.x == 0.0f && Front.y == 0.0f) {
        Front.y = 0.0001f;
        Front.x = 0.0001f;
    }

    CVectorPad right(
        Front.y * Up.z - Front.z * Up.y,
        -Front.x * Up.z + Front.z * Up.x,
        Front.x * Up.y - Front.y * Up.x
    );
    f32 rLenSq = right.x * right.x + right.y * right.y + right.z * right.z;
    if (rLenSq <= 0.0f) {
        right.x = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_inline(rLenSq);
        right.x *= inv;
        right.y *= inv;
        right.z *= inv;
    }

    Up = CVectorPad(
        right.y * Front.z - right.z * Front.y,
        -right.x * Front.z + right.z * Front.x,
        right.x * Front.y - right.y * Front.x
    );
}

extern "C" void EmpireFn_002924a0(void* cam) {
    ((CCam*)cam)->GetVectorsReadyForRW();
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/empire", FUN_002924a0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CCam::GetWeaponFirstPersonOn(void) {
    CEntity* target = CamTargetEntity;
    if (target == NULL || !target->IsPed()) {
        return 0;
    }
    CPed* ped = static_cast<CPed*>(target);
    return ped->m_Weapons[ped->m_nActiveWeaponSlot].m_bAddRotOffset;
}

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCam::Init(void) {
    m_vecUnk90.x = 0.0f; m_vecUnk90.y = 0.0f; m_vecUnk90.z = 0.0f; m_vecUnk90.pad = 0.0f;
    Mode = MODE_FOLLOWPED;
    Front.x = 0.0f; Front.y = 0.0f; Front.z = -1.0f; Front.pad = 0.0f;
    Up.x = 0.0f; Up.y = 0.0f; Up.z = 1.0f; Up.pad = 0.0f;
    m_iDoCollisionCheckEveryNumOfFrames = 9;
    m_bResetTarget = 1;
    m_nUnkB0 = 0;
    m_iFrameNumWereAt = 0;
    m_bCollisionChecksOn = 1;
    m_fRealGroundDist = 0.0f;
    BetaSpeed = 0.0f;
    AlphaSpeed = 0.0f;
    Beta = 0.0f;
    m_fTilt = 0.0f;
    m_fTiltSpeed = 0.0f;
    CA_MIN_DISTANCE = 0.0f;
    CA_MAX_DISTANCE = 0.0f;
    f_Roll = 0.0f;
    f_rollSpeed = 0.0f;
    m_fCloseInPedHeightOffset = 0.0f;
    m_fCloseInPedHeightOffsetSpeed = 0.0f;
    m_fCloseInCarHeightOffset = 0.0f;
    m_fCloseInCarHeightOffsetSpeed = 0.0f;
    m_fPedBetweenCameraHeightOffset = 0.0f;
    m_fTargetBeta = 0.0f;
    m_fBufferedTargetOrientation = 0.0f;
    m_fBufferedTargetOrientationSpeed = 0.0f;
    m_fDimensionOfHighestNearCar = 0.0f;
    m_fUnk80 = 0.0f;
    f_max_role_angle = 0.03490659f;
    Distance = 30.0f;
    ResetStatics = 1;
    m_fSyphonModeTargetZOffSet = 0.5f;
    DirectionWasLooking = 3;
    m_fLODDistMultiplier = 1.0f;
    CamTargetEntity = NULL;
    m_bFixingBeta = 0;
    LookingBehind = 0;
    LookingLeft = 0;
    LookingRight = 0;

    m_vecSourcePoint0.x = 0.0f; m_vecSourcePoint0.y = 0.0f; m_vecSourcePoint0.z = 0.0f; m_vecSourcePoint0.pad = 0.0f;
    m_vecSourcePoint1.x = 0.0f; m_vecSourcePoint1.y = 0.0f; m_vecSourcePoint1.z = 0.0f; m_vecSourcePoint1.pad = 0.0f;
    m_vecSourcePoint2.x = 0.0f; m_vecSourcePoint2.y = 0.0f; m_vecSourcePoint2.z = 0.0f; m_vecSourcePoint2.pad = 0.0f;
    m_vecSourcePoint3.x = 0.0f; m_vecSourcePoint3.y = 0.0f; m_vecSourcePoint3.z = 0.0f; m_vecSourcePoint3.pad = 0.0f;
    for (s32 i = 3; i >= 0; i--) {
        m_aSourcePointTime[i] = 0;
    }
}

// Logic-verified against SLUS_215.90
s32 CCam::IsTargetInWater(s32 fallback) {
    CEntity* target = CamTargetEntity;
    if (target == NULL) {
        return 0;
    }
    if (target->IsPed()) {
        CPed* ped = static_cast<CPed*>(target);
        s32 state = ped->m_nPedState;
        if (ped->m_bIsInWater) {
            if (state == 0x3A || state == 0x39) {
                return 1;
            }
        }
        return state == 0x44;
    } else if (target->IsVehicle()) {
        CVehicle* veh = static_cast<CVehicle*>(target);
        return veh->m_bIsDrowning;
    }
    return fallback;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_00292b00);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00292b48);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00292cf0);
#endif

INCLUDE_ASM("asm/nonmatchings/empire", func_00292D98);

#ifdef NON_MATCHING
void CCam::LookBehind(void) {
    if (FindPlayerVehicle() != NULL && ((CVehicle*)FindPlayerVehicle())->m_vehType == 3) {
        return;
    }

    CVectorPad TargetCoors = CamTargetEntity->m_matrix.pos;
    Front = CVectorPad(
        CamTargetEntity->m_matrix.pos.x - Source.x,
        CamTargetEntity->m_matrix.pos.y - Source.y,
        CamTargetEntity->m_matrix.pos.z - Source.z
    );

    if ((Mode == MODE_CAM_ON_A_STRING || Mode == MODE_BEHINDBOAT || Mode == MODE_BEHINDCAR) && CamTargetEntity->IsVehicle()) {
        LookingBehind = 1;
        f32 Dist = 15.5f;
        if (Mode == MODE_CAM_ON_A_STRING) {
            Dist = CA_MAX_DISTANCE;
        }
        CVectorPad TargetFwd = CamTargetEntity->m_matrix.up;
        f32 lenSq = TargetFwd.x * TargetFwd.x + TargetFwd.y * TargetFwd.y + TargetFwd.z * TargetFwd.z;
        if (lenSq <= 0.0f) {
            TargetFwd.x = 1.0f;
        } else {
            f32 inv = 1.0f / sqrtf_inline(lenSq);
            TargetFwd.x *= inv;
            TargetFwd.y *= inv;
            TargetFwd.z *= inv;
        }
        f32 TargetOrientation = CVectorAtan2(TargetFwd.y, TargetFwd.x);
        if (TargetOrientation < 0.0f) {
            TargetOrientation += 6.2831855f;
        }
        Source.x = TargetCoors.x + Dist * GameCos(TargetOrientation);
        Source.y = TargetCoors.y + Dist * GameSin(TargetOrientation);
        CVectorPad OrigSource = Source;
        EmpireFn_00371a98(FOV, &TheCamera, &OrigSource, &TargetCoors, &Source);
        Front = CVectorPad(
            CamTargetEntity->m_matrix.pos.x - Source.x,
            CamTargetEntity->m_matrix.pos.y - Source.y,
            CamTargetEntity->m_matrix.pos.z - Source.z
        );
        GetVectorsReadyForRW();
    }

    if (Mode == MODE_1STPERSON && CamTargetEntity->IsVehicle()) {
        LookingBehind = 1;
        RwCameraSetNearClipPlane(0.03125f, Scene_camera);
        Front = CamTargetEntity->m_matrix.up;
        f32 lenSq = Front.x * Front.x + Front.y * Front.y + Front.z * Front.z;
        if (lenSq <= 0.0f) {
            Front.x = 1.0f;
        } else {
            f32 inv = 1.0f / sqrtf_inline(lenSq);
            Front.x *= inv;
            Front.y *= inv;
            Front.z *= inv;
        }
        CVehicle* veh = (CVehicle*)CamTargetEntity;
        if (veh->m_vehType == 1 || veh->m_vehType == 2) {
            Source.z -= 0.6f;
            Source.x += Front.x * -0.275f;
            Source.y += Front.y * -0.275f;
            Source.z += Front.z * -0.275f;
            Front = CVectorPad(-Front.x, -Front.y, -Front.z);
        } else {
            if (GetVehicleAppearance(veh) == 2) {
                f32 FrontDist = 1.1f;
                if (veh->m_pDriver != NULL) {
                    CVectorPad ExtraFwd(0.0f, 0.0f, 0.0f);
                    EmpireFn_002edcd8((u8*)veh->m_pDriver + 0x330, &ExtraFwd, 2);
                    CVectorPad vel(
                        ms_fTimeStep * veh->m_vecFrictionMoveSpeed.x,
                        ms_fTimeStep * veh->m_vecFrictionMoveSpeed.y,
                        ms_fTimeStep * veh->m_vecFrictionMoveSpeed.z
                    );
                    f32 dot = (ExtraFwd.x + (vel.x - veh->m_matrix.pos.x)) * veh->m_matrix.up.x +
                              (ExtraFwd.y + (vel.y - veh->m_matrix.pos.y)) * veh->m_matrix.up.y +
                              (ExtraFwd.z + (vel.z - veh->m_matrix.pos.z)) * veh->m_matrix.up.z;
                    FrontDist = (dot > 0.0f ? dot : 0.0f) + 0.2f + 1.1f;
                }
                Source.x += FrontDist * Front.x;
                Source.y += FrontDist * Front.y;
                Source.z += FrontDist * Front.z;
                Front = CVectorPad(-Front.x, -Front.y, -Front.z);
                Up = veh->m_matrix.at;
            } else if (GetVehicleAppearance(veh) == 3) {
                Front = CVectorPad(-veh->m_matrix.at.x, -veh->m_matrix.at.y, -veh->m_matrix.at.z);
                Up = veh->m_matrix.up;
                Source.x += Front.x * 0.25f;
                Source.y += Front.y * 0.25f;
                Source.z += Front.z * 0.25f;
            } else {
                Source.x += Front.x * 0.25f;
                Source.y += Front.y * 0.25f;
                Source.z += Front.z * 0.25f;
                Front = CVectorPad(-Front.x, -Front.y, -Front.z);
            }
        }
    }

    if (CamTargetEntity->IsPed()) {
        CVectorPad diff = CVectorPad(Source.x - TargetCoors.x, Source.y - TargetCoors.y, Source.z - TargetCoors.z);
        f32 Angle = CVectorAtan2(diff.y, diff.x);
        if (Angle < 0.0f) {
            Angle += 6.2831855f;
        }
        Angle += 3.1415927f;
        Source.x = TargetCoors.x + GameCos(Angle) * 4.5f;
        Source.y = TargetCoors.y + GameSin(Angle) * 4.5f;
        Source.z = TargetCoors.z + 1.15f;
        CVectorPad OrigSource = Source;
        EmpireFn_00371a98(FOV, &TheCamera, &OrigSource, &TargetCoors, &Source);
        Front = CVectorPad(TargetCoors.x - Source.x, TargetCoors.y - Source.y, TargetCoors.z - Source.z);
        GetVectorsReadyForRW();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_00292da0);
#endif

#ifdef NON_MATCHING
void CCam::LookLeftRight(s32 dir) {
    if ((Mode == MODE_CAM_ON_A_STRING || Mode == MODE_BEHINDBOAT || Mode == MODE_BEHINDCAR) &&
        CamTargetEntity->IsVehicle()) {
        CVectorPad TargetCoors = CamTargetEntity->m_matrix.pos;
        if (dir == 0) {
            LookingLeft = 1;
        } else if (dir == 1) {
            LookingRight = 1;
        }

        f32 Dist;
        if (Mode == MODE_CAM_ON_A_STRING) {
            Dist = CA_MAX_DISTANCE;
        } else if (Mode == MODE_BEHINDBOAT) {
            Dist = 9.0f;
            f32 Offset = 0.0f;
            if (GetCamTargetBoatOffsetZ(this, &Offset) != 0 && EmpireFn_0040d408() == 0) {
                Source.z = TargetCoors.z + Offset;
            }
        } else {
            Dist = 9.0f;
        }

        CVectorPad TargetFwd = CamTargetEntity->m_matrix.up;
        TargetFwd.Normalise();

        f32 TargetOrientation = CVectorAtan2(TargetFwd.y, TargetFwd.x);
        if (TargetOrientation < 0.0f) {
            TargetOrientation += 6.2831855f;
        }
        if (dir == 0) {
            TargetOrientation -= 1.5707964f;
            Source.x = TargetCoors.x + Dist * GameCos(TargetOrientation);
            Source.y = TargetCoors.y + Dist * GameSin(TargetOrientation);
        } else if (dir == 1) {
            TargetOrientation += 1.5707964f;
            Source.x = TargetCoors.x + Dist * GameCos(TargetOrientation);
            Source.y = TargetCoors.y + Dist * GameSin(TargetOrientation);
        }

        CColModel* colModel = ((CBaseModelInfo**)ms_modelInfoPtrs)[CamTargetEntity->m_nModelIndex]->GetColModel();
        CVectorPad OrigSource = Source;
        f32 origZ = Source.z;
        EmpireFn_00371a98(FOV, &TheCamera, &OrigSource, &TargetCoors, &Source);

        CVectorPad TopCorner = CamTargetEntity->m_matrix.pos;
        if (dir == 0) {
            TopCorner += CamTargetEntity->m_matrix.right * colModel->m_boundBox.m_vecMax.x;
        } else if (dir == 1) {
            TopCorner += CamTargetEntity->m_matrix.right * colModel->m_boundBox.m_vecMin.x;
        }
        TopCorner += CamTargetEntity->m_matrix.at * colModel->m_boundBox.m_vecMax.z;

        f32 height = (m_cvecTargetCoorsForFudgeInter.z < TopCorner.z ? TopCorner.z : m_cvecTargetCoorsForFudgeInter.z) + 0.1f;
        if (origZ < height) {
            height = origZ;
        }
        if (Source.z < height) {
            Source.z = height;
        }

        Front = CamTargetEntity->m_matrix.pos - Source;
        Front.z += 1.1f;
        if (Mode == MODE_BEHINDBOAT) {
            Front.z += 1.2f;
        }
        GetVectorsReadyForRW();
        return;
    }

    if (Mode != MODE_1STPERSON || !CamTargetEntity->IsVehicle()) {
        return;
    }

    if (dir == 0) {
        LookingLeft = 1;
    } else if (dir == 1) {
        LookingRight = 1;
    }

    RwCameraSetNearClipPlane(0.03125f, Scene_camera);
    CVehicle* veh = (CVehicle*)CamTargetEntity;
    if (veh->m_vehType == 1 || veh->m_vehType == 2) {
        if (veh->m_pDriver == NULL) {
            Source.z -= 0.6f;
        } else {
            CVectorPad neck(0.0f, 0.0f, 0.0f);
            CPed* driver = (CPed*)veh->m_pDriver;
            EmpireFn_0020c468(driver);
            if (driver->m_pMatrix != NULL) {
                driver->m_pMatrix->right.x = driver->m_matrix.right.x;
                driver->m_pMatrix->right.y = driver->m_matrix.right.y;
                driver->m_pMatrix->right.z = driver->m_matrix.right.z;
                driver->m_pMatrix->up.x = driver->m_matrix.up.x;
                driver->m_pMatrix->up.y = driver->m_matrix.up.y;
                driver->m_pMatrix->up.z = driver->m_matrix.up.z;
                driver->m_pMatrix->at.x = driver->m_matrix.at.x;
                driver->m_pMatrix->at.y = driver->m_matrix.at.y;
                driver->m_pMatrix->at.z = driver->m_matrix.at.z;
                driver->m_pMatrix->pos.x = driver->m_matrix.pos.x;
                driver->m_pMatrix->pos.y = driver->m_matrix.pos.y;
                driver->m_pMatrix->pos.z = driver->m_matrix.pos.z;
            }
            UpdateRwFrame(driver);
            CEntity_UpdateRpHAnim(driver);
            EmpireFn_002edcd8(&driver->m_pedIK, &neck, 0x11);
            if (dir == 0) {
                neck += veh->m_matrix.right * 0.7f;
            } else if (dir == 1) {
                neck += veh->m_matrix.right * 0.5f;
            }
            neck += veh->m_matrix.at * 0.2f;
            Source = neck;
        }
    }

    if (dir == 1 && veh->m_vehType != 6) {
        Source += veh->m_matrix.right * -0.35f;
    }

    Up = CamTargetEntity->m_matrix.at;
    Up.Normalise();

    Front = CamTargetEntity->m_matrix.up;
    Front.Normalise();

    if (dir == 0) {
        CVectorPad cross = CrossProduct(Front, Up);
        Front = CVectorPad(-cross.x, -cross.y, -cross.z);
    } else if (dir == 1) {
        Front = CrossProduct(Front, Up);
    }

    Front.Normalise();

    if (GetVehicleAppearance(CamTargetEntity) == 2) {
        Source += Front * -1.45f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_002936b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CCam::KeepTrackOfTheSpeed(const CVectorPad& source, const CVectorPad& target,
                               const CVectorPad& up, const f32& alpha,
                               const f32& beta, const f32& fov) {
    if (gEmpire_00514970 == 0) {
        gEmpire_00514960.x = source.x; gEmpire_00514960.y = source.y;
        gEmpire_00514960.z = source.z; gEmpire_00514960.pad = source.pad;
        gEmpire_00514970 = 1;
    }
    if (gEmpire_00514990 == 0) {
        gEmpire_00514980.x = target.x; gEmpire_00514980.y = target.y;
        gEmpire_00514980.z = target.z; gEmpire_00514980.pad = target.pad;
        gEmpire_00514990 = 1;
    }
    if (gEmpire_005149B0 == 0) {
        gEmpire_005149A0.x = up.x; gEmpire_005149A0.y = up.y;
        gEmpire_005149A0.z = up.z; gEmpire_005149A0.pad = up.pad;
        gEmpire_005149B0 = 1;
    }
    if (gEmpire_005149B8 == 0) {
        gEmpire_005149B4 = beta;
        gEmpire_005149B8 = 1;
    }
    if (gEmpire_005149C0 == 0) {
        gEmpire_005149BC = alpha;
        gEmpire_005149C0 = 1;
    }
    if (gEmpire_005149C8 == 0) {
        gEmpire_005149C4 = fov;
        gEmpire_005149C8 = 1;
    }

    if (gEmpire_006F4D54 != 0) {
        gEmpire_00514960.x = source.x; gEmpire_00514960.y = source.y;
        gEmpire_00514960.z = source.z; gEmpire_00514960.pad = source.pad;
        gEmpire_00514980.x = target.x; gEmpire_00514980.y = target.y;
        gEmpire_00514980.z = target.z; gEmpire_00514980.pad = target.pad;
        gEmpire_005149A0.x = up.x; gEmpire_005149A0.y = up.y;
        gEmpire_005149A0.z = up.z; gEmpire_005149A0.pad = up.pad;
    }

    m_cvecSourceSpeedOverOneFrame.x = source.x - gEmpire_00514960.x;
    m_cvecSourceSpeedOverOneFrame.y = source.y - gEmpire_00514960.y;
    m_cvecSourceSpeedOverOneFrame.z = source.z - gEmpire_00514960.z;
    m_cvecTargetSpeedOverOneFrame.x = target.x - gEmpire_00514980.x;
    m_cvecTargetSpeedOverOneFrame.y = target.y - gEmpire_00514980.y;
    m_cvecTargetSpeedOverOneFrame.z = target.z - gEmpire_00514980.z;
    m_cvecUpOverOneFrame.x = up.x - gEmpire_005149A0.x;
    m_cvecUpOverOneFrame.y = up.y - gEmpire_005149A0.y;
    m_cvecUpOverOneFrame.z = up.z - gEmpire_005149A0.z;
    m_fFovSpeedOverOneFrame = fov - gEmpire_005149C4;
    m_fBetaSpeedOverOneFrame = beta - gEmpire_005149B4;
    MakeAngleLessThan180(&m_fBetaSpeedOverOneFrame);
    m_fAlphaSpeedOverOneFrame = alpha - gEmpire_005149BC;
    MakeAngleLessThan180(&m_fAlphaSpeedOverOneFrame);

    gEmpire_00514960.x = source.x; gEmpire_00514960.y = source.y;
    gEmpire_00514960.z = source.z; gEmpire_00514960.pad = source.pad;
    gEmpire_00514980.x = target.x; gEmpire_00514980.y = target.y;
    gEmpire_00514980.z = target.z; gEmpire_00514980.pad = target.pad;
    gEmpire_005149A0.x = up.x; gEmpire_005149A0.y = up.y;
    gEmpire_005149A0.z = up.z; gEmpire_005149A0.pad = up.pad;
    gEmpire_005149B4 = beta;
    gEmpire_005149BC = alpha;
    gEmpire_005149C4 = fov;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_00294140);
#endif

#ifdef NON_MATCHING
void CCam::Process(void) {
    CVectorPad CameraTarget;
    f32 TargetSpeedVar = 0.0f;
    f32 TargetOrientation = 0.0f;

    if (gEmpire_005149E0 == 0) {
        gEmpire_005149D8 = 10000.0f;
        gEmpire_005149E0 = 1;
        gEmpire_005149D0 = 0.0f;
        gEmpire_005149D4 = 0.0f;
    }
    if (gEmpire_00514A00 == 0) {
        gEmpire_00514A00 = 1;
        gEmpire_005149F0 = 0.0f;
        gEmpire_005149F8 = 0.0f;
        gEmpire_005149F4 = 0.0f;
    }

    if (CamTargetEntity == NULL) {
        CamTargetEntity = static_cast<CEntity*>(TheCamera.m_pTargetEntity);
    }

    m_iFrameNumWereAt++;
    if (m_iFrameNumWereAt > m_iDoCollisionCheckEveryNumOfFrames) {
        m_iFrameNumWereAt = 1;
    }
    m_bCollisionChecksOn = (m_iFrameNumWereAt == 1) ? 1 : 0;

    if (m_bCamLookingAtVector != 0) {
        CameraTarget = m_cvecCamFixedModeVector;
    } else if (CamTargetEntity->IsVehicle()) {
        CameraTarget = CamTargetEntity->m_matrix.pos;
        if (CamTargetEntity->m_matrix.up.x == 0.0f && CamTargetEntity->m_matrix.up.y == 0.0f) {
            TargetOrientation = 0.0f;
        } else {
            TargetOrientation = CVectorAtan2(CamTargetEntity->m_matrix.up.y, CamTargetEntity->m_matrix.up.x);
            if (TargetOrientation < 0.0f) {
                TargetOrientation += 6.2831855f;
            }
        }

        f32 fx = CamTargetEntity->m_matrix.up.x;
        f32 fy = CamTargetEntity->m_matrix.up.y;
        f32 lenSq = fx * fx + fy * fy;
        f32 nx = 1.0f;
        f32 ny = fy;
        if (lenSq > 0.0f) {
            f32 inv = 1.0f / sqrtf_inline(lenSq);
            ny = fy * inv;
            nx = fx * inv;
        }
        f32 mag2d = sqrtf_inline(nx * nx + ny * ny);
        if (mag2d != 0.0f) {
            ny /= mag2d;
            nx /= mag2d;
        }
        CVehicle* veh = static_cast<CVehicle*>(CamTargetEntity);
        f32 fwdSpeedX = nx * veh->m_vecFrictionMoveSpeed.x;
        f32 fwdSpeedY = ny * veh->m_vecFrictionMoveSpeed.y;
        if (fwdSpeedX + fwdSpeedY > 0.0f) {
            f32 v = sqrtf_inline(fwdSpeedX * fwdSpeedX + fwdSpeedY * fwdSpeedY) * 8.888889f;
            TargetSpeedVar = (v < 1.0f) ? v : 1.0f;
        } else {
            f32 v = sqrtf_inline(fwdSpeedX * fwdSpeedX + fwdSpeedY * fwdSpeedY) * 4.4444447f;
            TargetSpeedVar = -((v < 0.5f) ? v : 0.5f);
        }
        SpeedVar = TargetSpeedVar * 0.10500002f + SpeedVar * 0.895f;

        if (DirectionWasLooking != 3) {
            if (EmpireFn_00285c20(GetPad(0)) == 0 ||
                (CPad_GetLookLeft(GetPad(0)) == 0 && CPad_GetLookRight(GetPad(0)) == 0)) {
                TheCamera.m_bCamDirectlyInFront = 1;
            }
        }
    } else {
        CameraTarget = CamTargetEntity->m_matrix.pos;
        if (CamTargetEntity->m_matrix.up.x == 0.0f && CamTargetEntity->m_matrix.up.y == 0.0f) {
            TargetOrientation = 0.0f;
        } else {
            TargetOrientation = CVectorAtan2(CamTargetEntity->m_matrix.up.y, CamTargetEntity->m_matrix.up.x);
            if (TargetOrientation < 0.0f) {
                TargetOrientation += 6.2831855f;
            }
        }
        TargetSpeedVar = 0.0f;
        SpeedVar = 0.0f;
    }

    if (Mode != MODE_FOLLOWPED) {
        m_vecUnk90 = CVectorPad(0.0f, 0.0f, 0.0f);
    }

    switch (Mode) {
    case MODE_TOPDOWN:
    case MODE_GTACLASSIC:
    case MODE_TOP_DOWN_PED:
        break;
    case MODE_BEHINDCAR:
        Process_BehindCar(CameraTarget, TargetOrientation, SpeedVar, TargetSpeedVar);
        break;
    case MODE_FOLLOWPED:
        EmpireFn_0029dab0(this, &CameraTarget, TargetOrientation, SpeedVar, TargetSpeedVar);
        break;
    case MODE_SNIPER:
    case MODE_ROCKETLAUNCHER:
    case MODE_M16_1STPERSON:
    case MODE_HELICANNON_1STPERSON:
    case MODE_CAMERA:
    case 47:
        Process_1stPersonWeapon(CameraTarget, TargetOrientation, SpeedVar, TargetSpeedVar);
        break;
    case MODE_SYPHON:
    case MODE_SYPHON_CRIM_IN_FRONT:
        EmpireFn_0029c280(this, &CameraTarget, TargetOrientation, SpeedVar, TargetSpeedVar);
        break;
    case MODE_CIRCLE:
        EmpireFn_002a4b50(this, &CameraTarget, TargetOrientation, SpeedVar, TargetSpeedVar);
        break;
    case MODE_WHEELCAM:
        EmpireFn_00299998(this, &CameraTarget, TargetOrientation, SpeedVar, TargetSpeedVar);
        break;
    case MODE_FIXED:
        Process_Fixed(CameraTarget, TargetOrientation, SpeedVar, TargetSpeedVar);
        break;
    case MODE_1STPERSON:
        Process_1stPerson(CameraTarget, TargetOrientation, SpeedVar, TargetSpeedVar);
        break;
    case MODE_FLYBY:
        Process_FlyBy(CameraTarget, TargetOrientation, SpeedVar, TargetSpeedVar);
        break;
    case MODE_CAM_ON_A_STRING:
    case MODE_BEHINDBOAT:
        EmpireFn_0029faf0(this, &CameraTarget, TargetOrientation, SpeedVar, TargetSpeedVar);
        break;
    case MODE_PLAYER_FALLEN_WATER:
        EmpireFn_002994e8(this, &CameraTarget, TargetOrientation, SpeedVar, TargetSpeedVar);
        break;
    case MODE_PED_DEAD_BABY:
        EmpireFn_002a1de0(this);
        break;
    case MODE_ARRESTCAM_ONE:
        EmpireFn_0029a8f0(this);
        break;
    case MODE_ARRESTCAM_TWO:
        EmpireFn_0029be08(this);
        break;
    case MODE_SPECIAL_FIXED_FOR_SYPHON:
        EmpireFn_00299610(this, &CameraTarget, TargetOrientation, SpeedVar, TargetSpeedVar);
        break;
    case MODE_FIGHT_CAM:
        EmpireFn_002968e0(this, &CameraTarget, TargetOrientation, SpeedVar, TargetSpeedVar);
        break;
    case MODE_LIGHTHOUSE:
        EmpireFn_002a39b0(this, &CameraTarget, TargetOrientation, SpeedVar, TargetSpeedVar);
        break;
    case 48:
        EmpireFn_00383028(this, 0);
        break;
    case 49:
        EmpireFn_00383ca8(this, 0);
        break;
    case 50:
        EmpireFn_003846c8(this, 0);
        break;
    case 51:
        EmpireFn_003853f8(this, 0);
        break;
    case 52:
        EmpireFn_00385aa0(this, 0);
        break;
    case 53:
        EmpireFn_00385ab0(this, 0);
        break;
    case 54:
        EmpireFn_00385b10(this, 0);
        break;
    case 55:
        EmpireFn_003861d8(this, 0);
        break;
    case 56:
        EmpireFn_003868c0(this, 0);
        break;
    default:
        Source = CVectorPad(0.0f, 0.0f, 0.0f);
        Front = CVectorPad(0.0f, 1.0f, 0.0f);
        Up = CVectorPad(0.0f, 0.0f, 1.0f);
        break;
    }

    if (TheHud == NULL) {
        CHud_Alloc();
    }
    f32 hudFov = TheHud->m_fBinocularsFOV;
    if (TheHud->m_nBinocularsMode != 0 && hudFov != 0.0f) {
        if (hudFov < FOV) {
            FOV = FOV / ((ms_fTimeStep * 255.0f + 10000.0f) * 0.0001f);
        } else if (FOV < hudFov) {
            FOV = FOV * 0.0001f * (ms_fTimeStep * 255.0f + 10000.0f);
        }
    }
    if (m_fUnk80 != 0.0f) {
        FOV = m_fUnk80;
    }

    if ((u32)(Mode - 48) >= 9U) {
        gEmpire_00489084 = -1;
    }

    CVectorPad TargetToCam(
        Source.x - m_cvecTargetCoorsForFudgeInter.x,
        Source.y - m_cvecTargetCoorsForFudgeInter.y,
        Source.z - m_cvecTargetCoorsForFudgeInter.z
    );
    f32 DistOnGround = sqrtf_inline(TargetToCam.x * TargetToCam.x + TargetToCam.y * TargetToCam.y);
    m_fTrueBeta = CVectorAtan2(TargetToCam.y, TargetToCam.x);
    if (m_fTrueBeta < 0.0f) {
        m_fTrueBeta += 6.2831855f;
    }
    m_fTrueAlpha = CVectorAtan2(TargetToCam.z, DistOnGround);
    if (m_fTrueAlpha < 0.0f) {
        m_fTrueAlpha += 6.2831855f;
    }

    if (TheCamera.m_uiTransitionState == 0) {
        KeepTrackOfTheSpeed(Source, m_cvecTargetCoorsForFudgeInter, Up, m_fTrueAlpha, m_fTrueBeta, FOV);
    }

    LookingBehind = 0;
    LookingLeft = 0;
    LookingRight = 0;
    SourceBeforeLookBehind = Source;

    if (&TheCamera.Cams[TheCamera.ActiveCam] == this) {
        if ((Mode == MODE_CAM_ON_A_STRING || Mode == MODE_1STPERSON || Mode == MODE_BEHINDBOAT || Mode == MODE_BEHINDCAR) &&
            CamTargetEntity->IsVehicle()) {
            bool bDisableLR = false;
            bool bDisableLROnly = false;
            if (CamTargetEntity != NULL) {
                if (GetVehicleAppearance(CamTargetEntity) == 3 || CamTargetEntity->m_nModelIndex == -0x3D8) {
                    bDisableLR = true;
                }
                if (GetVehicleAppearance(CamTargetEntity) == 5) {
                    bDisableLROnly = (CamTargetEntity->m_nModelIndex != 0xC6);
                }
            }
            if (EmpireFn_00285c20(GetPad(0)) != 0) {
                LookBehind();
                if (DirectionWasLooking != 0) {
                    TheCamera.m_bJust_Switched = 1;
                }
                DirectionWasLooking = 0;
            } else if (bDisableLR || bDisableLROnly) {
                if (DirectionWasLooking != 3) {
                    TheCamera.m_bJust_Switched = 1;
                }
                DirectionWasLooking = 3;
            } else if (CPad_GetLookLeft(GetPad(0)) != 0) {
                LookLeftRight(0);
                if (DirectionWasLooking != 1) {
                    TheCamera.m_bJust_Switched = 1;
                }
                DirectionWasLooking = 1;
            } else if (CPad_GetLookRight(GetPad(0)) != 0) {
                LookLeftRight(1);
                if (DirectionWasLooking != 2) {
                    TheCamera.m_bJust_Switched = 1;
                }
                DirectionWasLooking = 2;
            } else {
                if (DirectionWasLooking != 3) {
                    TheCamera.m_bJust_Switched = 1;
                }
                DirectionWasLooking = 3;
            }
        }
        if (Mode == MODE_FOLLOWPED && CamTargetEntity->IsPed()) {
            if (EmpireFn_00285dd0(GetPad(0)) != 0) {
                if (static_cast<CPed*>(CamTargetEntity)->m_nPedState == 0x11) {
                    DirectionWasLooking = 3;
                } else {
                    LookBehind();
                    if (DirectionWasLooking != 0) {
                        TheCamera.m_bJust_Switched = 1;
                    }
                    DirectionWasLooking = 0;
                }
            } else {
                DirectionWasLooking = 3;
            }
        }
    }

    if (Mode == MODE_SNIPER || Mode == MODE_ROCKETLAUNCHER || Mode == MODE_M16_1STPERSON ||
        Mode == MODE_1STPERSON || Mode == MODE_HELICANNON_1STPERSON || Mode == MODE_CAMERA || Mode == 47 ||
        GetWeaponFirstPersonOn() != 0) {
        ClipIfPedInFrontOfPlayer();
    }

    m_fLODDistMultiplier = (1.0f / Tan(FOV * 0.008726646f)) * 0.7002075f;
}

extern "C" void EmpireFn_00294540(void* cam) {
    ((CCam*)cam)->Process();
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_00294540);

INCLUDE_ASM("asm/nonmatchings/empire", func_00294FA4);
#endif

#ifdef NON_MATCHING
void CCam::Process_1stPerson(const CVectorPad& CameraTarget, f32 TargetOrientation, f32 SpeedVar, f32 TargetSpeedVar) {
    f32 BackOffset = 0.3f;
    CVectorPad TargetCoors = CameraTarget;

    FOV = 70.0f;
    if (CamTargetEntity->m_pRwObject == NULL) {
        return;
    }

    if (ResetStatics) {
        m_fInitialPlayerOrientation = TargetOrientation;
        Beta = TargetOrientation;
        Alpha = 0.0f;
        if (CamTargetEntity->IsPed()) {
            Beta = ((CPed*)CamTargetEntity)->m_fRotationCur + 1.5707964f;
            m_fInitialPlayerOrientation = ((CPed*)CamTargetEntity)->m_fRotationCur + 1.5707964f;
        }
        TheCamera.m_fAvoidTheGeometryProbsTimer = 0.0f;
        gEmpire_00487E20 = 0.0f;
    }

    if (CamTargetEntity->IsPed()) {
        CPed* ped = (CPed*)CamTargetEntity;
        if (ped->bIsDucking) {
            BackOffset = 0.8f;
        }
        TargetCoors = CameraTarget;

        if (ResetStatics) {
            Alpha = 0.0f;
            Beta = ped->m_fRotationCur + 1.5707964f;
            ResetStatics = 0;
            m_fInitialPlayerOrientation = ped->m_fRotationCur + 1.5707964f;
            gEmpire_00487E24 = 0;
            m_bCollisionChecksOn = 1;
        }

        ped->UpdateRW();
        ped->UpdateRwFrame();
        ped->UpdateRpHAnim();

        CVectorPad HeadPos;
        ped->m_pedIK.GetComponentPosition(HeadPos, 2);
        Source = HeadPos;
        Source.z += 0.1f;
        if (!ped->bIsDucking) {
            Source.x -= BackOffset * ped->GetForward().x;
            Source.y -= BackOffset * ped->GetForward().y;
        } else {
            Source.x -= ped->GetForward().x * 0.5f;
            Source.y -= ped->GetForward().y * 0.5f;
            Source.x -= ped->GetRight().x * 0.18f;
            Source.y -= ped->GetRight().y * 0.18f;
        }

        f32 LookLeftRight = (f32)(-EmpireFn_00286af0(GetPad(0)));
        f32 LookUpDown = (f32)EmpireFn_00286b20(GetPad(0));
        f32 xdir = (LookLeftRight < 0.0f) ? -1.0f : 1.0f;
        f32 ydir = (LookUpDown < 0.0f) ? -1.0f : 1.0f;
        Beta += xdir * (LookLeftRight / 100.0f) * (LookLeftRight / 100.0f) * (0.8f / 14.0f) * (FOV / 80.0f);
        Alpha += ydir * (LookUpDown / 150.0f) * (LookUpDown / 150.0f) * (1.0f / 14.0f) * (FOV / 80.0f);
        Beta = NormaliseAngle(Beta);
        if (Beta < 0.0f) {
            Beta += 6.2831855f;
        }
        if (Alpha > 1.0471976f) {
            Alpha = 1.0471976f;
        } else if (Alpha < -1.5620698f) {
            Alpha = -1.5620698f;
        }

        f32 cosBcosA = GameCos(Beta) * GameCos(Alpha);
        f32 sinBcosA = GameSin(Beta) * GameCos(Alpha);
        f32 sinA = GameSin(Alpha);
        CVectorPad LookVec(cosBcosA * 3.0f, sinBcosA * 3.0f, sinA * 3.0f);
        TargetCoors.x = Source.x + LookVec.x;
        TargetCoors.y = Source.y + LookVec.y;
        TargetCoors.z = Source.z + LookVec.z;
        Front = CVectorPad(TargetCoors.x - Source.x, TargetCoors.y - Source.y, TargetCoors.z - Source.z);
        Front.Normalise();
        Source.x += Front.x * 0.4f;
        Source.y += Front.y * 0.4f;
        Source.z += Front.z * 0.4f;

        if (m_bCollisionChecksOn == 1) {
            if (CWorld_GetIsLineOfSightClear(&TargetCoors, &Source, 1, 1, 0, 1, 0, 1, 1, 0) == 0) {
                RwCameraSetNearClipPlane(0.05f, Scene_camera);
                gEmpire_00487E24 = 1;
            } else {
                f32 c = GameCos(Beta + 0.6108653f) * GameCos(Alpha - 0.34906587f);
                f32 s = GameSin(Beta + 0.6108653f) * GameCos(Alpha - 0.34906587f);
                f32 sz = GameSin(Alpha - 0.34906587f);
                CVectorPad TestPoint(Source.x + c * 3.0f, Source.y + s * 3.0f, Source.z + sz * 3.0f);
                if (CWorld_GetIsLineOfSightClear(&TestPoint, &Source, 1, 1, 0, 1, 0, 1, 1, 0) == 0) {
                    RwCameraSetNearClipPlane(0.05f, Scene_camera);
                    gEmpire_00487E24 = 1;
                } else {
                    c = GameCos(Beta - 0.6108653f) * GameCos(Alpha - 0.34906587f);
                    s = GameSin(Beta - 0.6108653f) * GameCos(Alpha - 0.34906587f);
                    sz = GameSin(Alpha - 0.34906587f);
                    TestPoint = CVectorPad(Source.x + c * 3.0f, Source.y + s * 3.0f, Source.z + sz * 3.0f);
                    if (CWorld_GetIsLineOfSightClear(&TestPoint, &Source, 1, 1, 0, 1, 0, 1, 1, 0) == 0) {
                        RwCameraSetNearClipPlane(0.05f, Scene_camera);
                        gEmpire_00487E24 = 1;
                    } else {
                        gEmpire_00487E24 = 0;
                    }
                }
            }
        }
        if (gEmpire_00487E24 != 0) {
            RwCameraSetNearClipPlane(0.05f, Scene_camera);
        }
        Source.x -= Front.x * 0.4f;
        Source.y -= Front.y * 0.4f;
        Source.z -= Front.z * 0.4f;

        GetVectorsReadyForRW();
        f32 Rotation = CVectorAtan2(Front.y, Front.x);
        if (Rotation < 0.0f) {
            Rotation += 6.2831855f;
        }
        ((CPed*)TheCamera.m_pTargetEntity)->m_fRotationCur = Rotation - 1.5707964f;
        ((CPed*)TheCamera.m_pTargetEntity)->m_fRotationDest = Rotation - 1.5707964f;
    } else {
        CVehicle* veh = (CVehicle*)CamTargetEntity;
        CMatrix* matrix = &veh->m_matrix;
        if (veh->m_vehType == 6 || veh->m_vehType == 8) {
            ((CBike*)veh)->CalculateLeanMatrix();
            matrix = &((CBike*)veh)->m_sLeanMatrix.m_matrix;
        }

        s16 modelIndex = CamTargetEntity->m_nModelIndex;
        CVehicleModelInfo* mi = (modelIndex < ms_numModelInfos)
            ? ((CVehicleModelInfo**)ms_modelInfoPtrs)[modelIndex]
            : NULL;
        CVectorPad CamPos = mi->GetFrontSeatPosn();
        CamPos.x = 0.0f;
        CamPos.y += 0.08f;
        CamPos.z += 0.62f;
        FOV = 60.0f;
        Source = Multiply3x3(*matrix, CamPos);
        Source.x += CamTargetEntity->m_matrix.pos.x;
        Source.y += CamTargetEntity->m_matrix.pos.y;
        Source.z += CamTargetEntity->m_matrix.pos.z;

        if (veh->m_vehType == 1 || veh->m_vehType == 2) {
            Source.z += 0.6f;
        } else if ((veh->m_vehType == 6 || veh->m_vehType == 8) && veh->m_pDriver != NULL) {
            CVectorPad Neck(0.0f, 0.0f, 0.0f);
            ((CPed*)veh->m_pDriver)->m_pedIK.GetComponentPosition(Neck, 0x11);
            Neck.x += veh->m_vecFrictionMoveSpeed.x * ms_fTimeStep;
            Neck.y += veh->m_vecFrictionMoveSpeed.y * ms_fTimeStep;
            Neck.z += veh->m_vecFrictionMoveSpeed.z * ms_fTimeStep;
            Source.z = Neck.z + 0.15f;
        }

        if (veh->IsUpsideDown()) {
            if (gEmpire_00487E20 < 0.5f) {
                gEmpire_00487E20 += 0.03f;
            } else {
                gEmpire_00487E20 = 0.5f;
            }
        } else {
            if (gEmpire_00487E20 < 0.0f) {
                gEmpire_00487E20 -= 0.03f;
            } else {
                gEmpire_00487E20 = 0.0f;
            }
        }
        Source.z += gEmpire_00487E20;

        Front = matrix->up;
        Front.Normalise();
        Up = matrix->at;
        Up.Normalise();
        CVectorPad Right = CrossProduct(Front, Up);
        Right.Normalise();
        Up = CrossProduct(Right, Front);
        Up.Normalise();
    }

    ResetStatics = 0;

    s32 vehType = ((CVehicle*)CamTargetEntity)->m_vehType;
    if (vehType == 6 || vehType == 8) {
        Source.x -= Up.x * 0.7f;
        Source.y -= Up.y * 0.7f;
        Source.z -= Up.z * 0.7f;
        Source.x += 0.0f;
        Source.y += 0.0f;
        Source.z += 1.0f;
        EmpireFn_002a4d90(this, 0.1f);
        GetVectorsReadyForRW();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_00295290);
#endif

#ifdef NON_MATCHING
extern "C" CVectorPad* GetLockOnCameraTarget(CVectorPad* out, CCam* cam, CPed* ped) {
    s32 targetMode = 0;
    CWeapon* activeWeapon = &ped->m_Weapons[ped->m_nActiveWeaponSlot];
    if (CWeapon_IsTypeMelee(activeWeapon) != 0) {
        targetMode = 2;
    }

    CPed* player = FindPlayerPed();
    if (ped == player) {
        CPed* p = FindPlayerPed();
        bool inVehicleAim = false;
        if ((p->m_nPlayerFlagsCC8 & 0x0008000000000000ULL) != 0 &&
            p->m_pMyVehicle != NULL) {
            inVehicleAim = IsPedInVehicle(p) != 0;
        }
        if (inVehicleAim) {
            targetMode = 1;
        }
    }

    CVectorPad start(
        ped->m_matrix.pos.x,
        ped->m_matrix.pos.y,
        ped->m_matrix.pos.z + 0.6f + gEmpire_00487AD8[targetMode].m_fHeightOffset
    );
    f32 fov = cam->FOV;
    if (fov < 70.0f) {
        f32 t = (70.0f - fov) * 0.05f;
        if (t >= 1.0f) {
            t = 1.0f;
        }
        start.z += t * 0.1f;
    }

    f32 dist = 0.55f;
    if (fov < 70.0f) {
        f32 t = (70.0f - fov) * 0.028571429f;
        if (t >= 1.0f) {
            t = 1.0f;
        }
        dist += t * 0.1f;
    }

    CVectorPad end(
        start.x + ped->m_matrix.right.x * dist,
        start.y + ped->m_matrix.right.y * dist,
        start.z + ped->m_matrix.right.z * dist
    );
    CColPoint colPoint;
    CEntity* hitEntity = NULL;
    if (CWorld::ProcessLineOfSight(&start, &end, &colPoint, &hitEntity,
                                   1, 0, 0, 0, 0, 0, 0, 0, 0) != 0) {
        end.x = colPoint.m_vecPosition.x + colPoint.m_vecNormal.x * 0.1f;
        end.y = colPoint.m_vecPosition.y + colPoint.m_vecNormal.y * 0.1f;
        end.z = colPoint.m_vecPosition.z + colPoint.m_vecNormal.z * 0.1f;
    }
    *out = end;
    return out;
}

// Logic-verified against SLUS_215.90
void CCam::Process_BehindCar(const CVectorPad& CameraTarget, f32 TargetOrientation, f32 SpeedVar, f32 TargetSpeedVar) {
    FOV = 70.0f;
    if (!CamTargetEntity->IsVehicle()) {
        return;
    }

    CVectorPad pos = CameraTarget;
    pos.z -= 0.2f;
    CA_MAX_DISTANCE = 9.95f;
    CA_MIN_DISTANCE = 8.5f;

    f32 dx = Source.x - pos.x;
    f32 dy = Source.y - pos.y;
    f32 dist = sqrtf_inline(dx * dx + dy * dy);
    if (dist < 0.002f) {
        dist = 0.002f;
    }

    f32 ang = CVectorAtan2(pos.y - Source.y, pos.x - Source.x);
    if (ang < 0.0f) {
        ang += 6.2831855f;
    }
    Beta = ang;

    f32 maxD = CA_MAX_DISTANCE;
    if (dist > maxD || dist < (maxD = CA_MIN_DISTANCE)) {
        Source.y = pos.y + dy * (maxD / dist);
        Source.x = pos.x + dx * (maxD / dist);
    }

    pos.z += 0.8f;
    Alpha = 0.43633232f;
    Source.z = pos.z + CA_MAX_DISTANCE * GameSin(0.43633232f);
    EmpireFn_002a2868(TargetOrientation, this, &pos);
    m_cvecTargetCoorsForFudgeInter = pos;

    CVectorPad src = Source;
    EmpireFn_00371a98(FOV, &TheCamera, &src, &m_cvecTargetCoorsForFudgeInter, &Source);
    Front = CVectorPad(pos.x - Source.x, pos.y - Source.y, pos.z - Source.z);
    ResetStatics = 0;
    EmpireFn_002924a0(this);
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_002962d8);

INCLUDE_ASM("asm/nonmatchings/empire", FUN_00296618);
#endif

#ifdef NON_MATCHING
void CCam::Process_Fight_Cam(const CVectorPad* CameraTarget, f32 TargetOrientation) {
    if (!CamTargetEntity->IsPed()) {
        return;
    }

    FOV = 70.0f;
    Front = CVectorPad(Source.x - CameraTarget->x, Source.y - CameraTarget->y, Source.z - CameraTarget->z);
    if (ResetStatics) {
        f32 angle = CVectorAtan2(Front.y, Front.x);
        if (angle < 0.0f) {
            Beta = angle + 6.2831855f;
        } else {
            Beta = angle;
        }
    }

    TargetOrientation = NormaliseAngle(TargetOrientation);
    Beta = NormaliseAngle(Beta);

    f32 BetaLeft = TargetOrientation - 2.1816616f;
    f32 BetaRight = TargetOrientation + 2.1816616f;
    f32 DeltaBetaLeft = NormaliseAngle(Beta - BetaLeft);
    f32 DeltaBetaRight = NormaliseAngle(Beta - BetaRight);

    if (ResetStatics) {
        if ((DeltaBetaLeft < 0.0f ? -DeltaBetaLeft : DeltaBetaLeft) < (DeltaBetaRight < 0.0f ? -DeltaBetaRight : DeltaBetaRight)) {
            m_fTargetBeta = BetaLeft;
        } else {
            m_fTargetBeta = BetaRight;
        }
        m_fBufferedTargetOrientation = TargetOrientation;
        m_bCollisionChecksOn = 1;
        m_fBufferedTargetOrientationSpeed = 0.0f;
        BetaSpeed = 0.0f;
    } else if (EmpireFn_00286180(GetPad(0)) != 0) {
        if ((DeltaBetaLeft < 0.0f ? -DeltaBetaLeft : DeltaBetaLeft) < (DeltaBetaRight < 0.0f ? -DeltaBetaRight : DeltaBetaRight)) {
            m_fTargetBeta = BetaLeft;
        } else {
            m_fTargetBeta = BetaRight;
        }
    }

    EmpireFn_00371938(m_fTargetBeta, 0.015f, 0.007f, &Beta, &BetaSpeed, 1);

    f32 cosBeta = GameCos(Beta);
    f32 sinBeta = GameSin(Beta);
    Source = CVectorPad(CameraTarget->x + cosBeta * 3.0f, CameraTarget->y + sinBeta * 3.0f, CameraTarget->z);
    Source.z += 1.0f;

    EmpireFn_00371938(TargetOrientation, 0.07f, 0.004f, &m_fBufferedTargetOrientation, &m_fBufferedTargetOrientationSpeed, 1);

    f32 cosOri = GameCos(m_fBufferedTargetOrientation);
    f32 sinOri = GameSin(m_fBufferedTargetOrientation);
    CVectorPad TargetCoors(CameraTarget->x + cosOri * 0.1f, CameraTarget->y + sinOri * 0.1f, CameraTarget->z);

    f32 maxOffset = m_fDimensionOfHighestNearCar > m_fPedBetweenCameraHeightOffset
                        ? m_fDimensionOfHighestNearCar
                        : m_fPedBetweenCameraHeightOffset;
    f32 TargetCamHeight = (CameraTarget->z + maxOffset - Source.z) + 1.0f;
    if (TargetCamHeight > m_fCamBufferedHeight) {
        EmpireFn_00371938(TargetCamHeight, 0.15f, 0.04f, &m_fCamBufferedHeight, &m_fCamBufferedHeightSpeed, 0);
    } else {
        EmpireFn_00371938(0.0f, 0.08f, 0.0175f, &m_fCamBufferedHeight, &m_fCamBufferedHeightSpeed, 0);
    }
    Source.z += m_fCamBufferedHeight;

    m_cvecTargetCoorsForFudgeInter = TargetCoors;
    CVectorPad OrigSource = Source;
    EmpireFn_00371a98(FOV, &TheCamera, &OrigSource, &TargetCoors, &Source);

    Front = CVectorPad(TargetCoors.x - Source.x, TargetCoors.y - Source.y, TargetCoors.z - Source.z);
    f32 lenSq = Front.x * Front.x + Front.y * Front.y + Front.z * Front.z;
    if (lenSq <= 0.0f) {
        Front.x = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_inline(lenSq);
        Front.x *= inv;
        Front.y *= inv;
        Front.z *= inv;
    }

    EmpireFn_002924a0(this);
    ResetStatics = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_002968e0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CCam::Process_Fixed(const CVectorPad& CameraTarget, f32 TargetOrientation, f32 SpeedVar, f32 TargetSpeedVar) {
    if (DirectionWasLooking != 3) {
        DirectionWasLooking = 3;
    }
    Source = m_cvecCamFixedModeSource;
    Front = CVectorPad(CameraTarget.x - Source.x, CameraTarget.y - Source.y, CameraTarget.z - Source.z);

    f32 lenSq = Front.x * Front.x + Front.y * Front.y + Front.z * Front.z;
    if (lenSq <= 0.0f) {
        Front.x = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_inline(lenSq);
        Front.x *= inv;
        Front.y *= inv;
        Front.z *= inv;
    }

    m_cvecTargetCoorsForFudgeInter = CameraTarget;
    EmpireFn_002924a0(this);

    Up = CVectorPad(0.0f, 0.0f, 1.0f);
    Up.x += m_cvecCamFixedModeUpOffSet.x;
    Up.y += m_cvecCamFixedModeUpOffSet.y;
    Up.z += m_cvecCamFixedModeUpOffSet.z;

    f32 upLenSq = Up.x * Up.x + Up.y * Up.y + Up.z * Up.z;
    if (upLenSq <= 0.0f) {
        Up.x = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_inline(upLenSq);
        Up.x *= inv;
        Up.y *= inv;
        Up.z *= inv;
    }

    f32 rx = Front.y * Up.z - Front.z * Up.y;
    f32 ry = -Front.x * Up.z + Front.z * Up.x;
    f32 rz = Front.x * Up.y - Front.y * Up.x;
    f32 rLenSq = rx * rx + ry * ry + rz * rz;
    if (rLenSq <= 0.0f) {
        rx = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_inline(rLenSq);
        rx *= inv;
        ry *= inv;
        rz *= inv;
    }

    Up = CVectorPad(
        ry * Front.z - rz * Front.y,
        -rx * Front.z + rz * Front.x,
        rx * Front.y - ry * Front.x
    );
    FOV = 70.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_00296dc8);
#endif

#ifdef NON_MATCHING
void CCam::Process_FlyBy(const CVectorPad& CameraTarget, f32 TargetOrientation, f32 SpeedVar, f32 TargetSpeedVar) {
    f32 UpAngle = 0.0f;

    if (TheCamera.m_bCutsceneFinished != 0) {
        return;
    }

    Up = CVectorPad(0.0f, 0.0f, 1.0f);
    if (TheCamera.m_bStartingSpline != 0) {
        if (gGameState == NULL) {
            CGameState_Alloc();
        }
        m_fTimeElapsedFloat = (f32)EmpireFn_00428a98(gGameState);
    } else {
        m_fTimeElapsedFloat = 0.0f;
        m_uiFinishTime = FloatToInt(TheCamera.m_arrPathArray[2][(s32)TheCamera.m_arrPathArray[2][0] * 10 - 9] * 1000.0f);
        TheCamera.m_bStartingSpline = 1;
        gEmpire_00514A08 = 11;
        gEmpire_00514A10 = 5;
        gEmpire_00514A04 = 11;
        gEmpire_00514A0C = 5;
        gEmpire_00487E28 = TheCamera.m_arrPathArray[0][2];
        gEmpire_00514A14 = gEmpire_00487E28;
    }

    u32 uiTime = (u32)FloatToInt(m_fTimeElapsedFloat);
    u32 uiFinishTime = m_uiFinishTime;
    if (uiTime < uiFinishTime) {
        TheCamera.m_fPositionAlongSpline = (f32)uiTime / (f32)uiFinishTime;

        while ((f32)uiTime >= (TheCamera.m_arrPathArray[2][gEmpire_00514A04] - TheCamera.m_arrPathArray[2][1]) * 1000.0f) {
            gEmpire_00514A04 += 10;
        }
        EmpireFn_002a5620(&Source, TheCamera.m_arrPathArray[2], uiTime, &gEmpire_00514A04);

        while ((f32)uiTime >= (TheCamera.m_arrPathArray[3][gEmpire_00514A08] - TheCamera.m_arrPathArray[3][1]) * 1000.0f) {
            gEmpire_00514A08 += 10;
        }
        EmpireFn_002a5620(&Front, TheCamera.m_arrPathArray[3], uiTime, &gEmpire_00514A08);

        while ((f32)uiTime >= (TheCamera.m_arrPathArray[1][gEmpire_00514A0C] - TheCamera.m_arrPathArray[1][1]) * 1000.0f) {
            gEmpire_00514A0C += 4;
        }
        EmpireFn_002a5b40(&UpAngle, TheCamera.m_arrPathArray[1], uiTime, &gEmpire_00514A0C);
        UpAngle = UpAngle * 0.017453294f + 1.5707964f;
        Up.x = GameCos(UpAngle);
        Up.z = GameSin(UpAngle);

        while ((f32)uiTime >= (TheCamera.m_arrPathArray[0][gEmpire_00514A10] - TheCamera.m_arrPathArray[0][1]) * 1000.0f) {
            gEmpire_00514A10 += 4;
        }
        EmpireFn_002a5b40(&gEmpire_00514A14, TheCamera.m_arrPathArray[0], uiTime, &gEmpire_00514A10);

        m_cvecTargetCoorsForFudgeInter = Front;
        Front = CVectorPad(Front.x - Source.x, Front.y - Source.y, Front.z - Source.z);
        f32 frontLenSq = Front.x * Front.x + Front.y * Front.y + Front.z * Front.z;
        if (frontLenSq <= 0.0f) {
            Front.x = 1.0f;
        } else {
            f32 inv = 1.0f / sqrtf_inline(frontLenSq);
            Front.x *= inv;
            Front.y *= inv;
            Front.z *= inv;
        }

        CVectorPad Left(
            Up.y * Front.z - Up.z * Front.y,
            -Up.x * Front.z + Up.z * Front.x,
            Up.x * Front.y - Up.y * Front.x
        );
        Up = CVectorPad(
            Front.y * Left.z - Front.z * Left.y,
            -Front.x * Left.z + Front.z * Left.x,
            Front.x * Left.y - Front.y * Left.x
        );
    } else {
        gEmpire_00514A04 = FloatToInt((TheCamera.m_arrPathArray[2][0] - 1.0f) * 10.0f + 1.0f);
        gEmpire_00514A08 = FloatToInt((TheCamera.m_arrPathArray[3][0] - 1.0f) * 10.0f + 1.0f);
        gEmpire_00514A0C = FloatToInt((TheCamera.m_arrPathArray[1][0] - 1.0f) * 4.0f + 1.0f);
        gEmpire_00514A10 = FloatToInt((TheCamera.m_arrPathArray[0][0] - 1.0f) * 4.0f + 1.0f);

        EmpireFn_002a5620(&Source, TheCamera.m_arrPathArray[2], uiTime, &gEmpire_00514A04);
        EmpireFn_002a5620(&Front, TheCamera.m_arrPathArray[3], uiTime, &gEmpire_00514A08);
        EmpireFn_002a5b40(&UpAngle, TheCamera.m_arrPathArray[1], uiTime, &gEmpire_00514A0C);
        UpAngle = UpAngle * 0.017453294f + 1.5707964f;
        Up.x = GameCos(UpAngle);
        Up.z = GameSin(UpAngle);
        EmpireFn_002a5b40(&gEmpire_00514A14, TheCamera.m_arrPathArray[0], uiTime, &gEmpire_00514A10);

        gEmpire_00514A04 = 0;
        gEmpire_00514A08 = 0;
        gEmpire_00514A0C = 0;
        gEmpire_00514A10 = 0;
        TheCamera.m_fPositionAlongSpline = 1.0f;

        m_cvecTargetCoorsForFudgeInter = Front;
        Front = CVectorPad(Front.x - Source.x, Front.y - Source.y, Front.z - Source.z);
        f32 frontLenSq = Front.x * Front.x + Front.y * Front.y + Front.z * Front.z;
        if (frontLenSq <= 0.0f) {
            Front.x = 1.0f;
        } else {
            f32 inv = 1.0f / sqrtf_inline(frontLenSq);
            Front.x *= inv;
            Front.y *= inv;
            Front.z *= inv;
        }

        CVectorPad Left(
            Up.y * Front.z - Up.z * Front.y,
            -Up.x * Front.z + Up.z * Front.x,
            Up.x * Front.y - Up.y * Front.x
        );
        Up = CVectorPad(
            Front.y * Left.z - Front.z * Left.y,
            -Front.x * Left.z + Front.z * Left.x,
            Front.x * Left.y - Front.y * Left.x
        );
    }

    f32 upLenSq = Up.x * Up.x + Up.y * Up.y + Up.z * Up.z;
    if (upLenSq <= 0.0f) {
        Up.x = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_inline(upLenSq);
        Up.x *= inv;
        Up.y *= inv;
        Up.z *= inv;
    }
    FOV = gEmpire_00514A14 * 0.96f;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_00297100);

INCLUDE_ASM("asm/nonmatchings/empire", func_00297BC0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CCam::GetFirstPersonAlphaLimits(f32* outMax, f32* outMin) {
    CPed* target = static_cast<CPed*>(CamTargetEntity);
    if (CamTargetEntity->IsPed() && target->IsPlayer() != 0 &&
        (target->m_fMinVerticalCamAngle != 0.0f || target->m_fMaxVerticalCamAngle != 0.0f)) {
        *outMax = target->m_fMaxVerticalCamAngle;
        *outMin = target->m_fMinVerticalCamAngle;
    } else {
        *outMax = 1.0471976f;
        *outMin = 1.5620698f;
        if (Mode == MODE_HELICANNON_1STPERSON) {
            *outMin = 0.53232545f;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire", FUN_00297bc8);
#endif

#ifdef NON_MATCHING
struct CMatrixLink : public CMatrix {
    CMatrix* m_pMatrix;
    void* m_pEntry;
    union {
        struct {
            u64 m_bOwnsMatrix : 1;
            u64 m_nFlagsRest : 63;
        };
        u64 m_nFlags;
    };

    inline void CopyFromMatrix(const CMatrix& rhs) {
        right.x = rhs.right.x; right.y = rhs.right.y; right.z = rhs.right.z;
        up.x = rhs.up.x;       up.y = rhs.up.y;       up.z = rhs.up.z;
        at.x = rhs.at.x;       at.y = rhs.at.y;       at.z = rhs.at.z;
        pos.x = rhs.pos.x;     pos.y = rhs.pos.y;     pos.z = rhs.pos.z;
    }

    inline void CopyToMatrix(CMatrix* dst) const {
        dst->right.x = right.x; dst->right.y = right.y; dst->right.z = right.z;
        dst->up.x = up.x;       dst->up.y = up.y;       dst->up.z = up.z;
        dst->at.x = at.x;       dst->at.y = at.y;       dst->at.z = at.z;
        dst->pos.x = pos.x;     dst->pos.y = pos.y;     dst->pos.z = pos.z;
    }

    inline CMatrixLink() {
        m_bOwnsMatrix = 0;
        m_pMatrix = NULL;
    }

    inline CMatrixLink(const CMatrixLink& rhs) {
        m_bOwnsMatrix = 0;
        m_pMatrix = NULL;
        CopyFromMatrix(rhs);
    }

    inline ~CMatrixLink() {
        if (m_bOwnsMatrix && m_pMatrix != NULL) {
            DestroyRwMatrix(m_pMatrix);
        }
    }

    inline CMatrixLink& operator=(const CMatrix& rhs) {
        CopyFromMatrix(rhs);
        if (m_pMatrix != NULL) {
            CopyToMatrix(m_pMatrix);
        }
        return *this;
    }

    inline CMatrixLink& operator=(const CMatrixLink& rhs) {
        CopyFromMatrix(rhs);
        if (m_pMatrix != NULL) {
            CopyToMatrix(m_pMatrix);
        }
        return *this;
    }

    inline void RotateZ(f32 angle) {
        f32 c = GameCos(angle);
        f32 s = GameSin(angle);
        f32 rx = right.x, ry = right.y;
        f32 ux = up.x, uy = up.y;
        f32 ax = at.x, ay = at.y;
        f32 px = pos.x, py = pos.y;

        right.x = c * rx - s * ry;
        right.y = s * rx + c * ry;
        up.x = c * ux - s * uy;
        up.y = s * ux + c * uy;
        at.x = c * ax - s * ay;
        at.y = s * ax + c * ay;
        pos.x = c * px - s * py;
        pos.y = s * px + c * py;
    }
};

static inline CMatrixLink operator*(const CMatrixLink& a, const CMatrixLink& b) {
    CMatrixLink res;
    res.right.x = a.right.x * b.right.x + a.up.x * b.right.y + a.at.x * b.right.z;
    res.right.y = a.right.y * b.right.x + a.up.y * b.right.y + a.at.y * b.right.z;
    res.right.z = a.right.z * b.right.x + a.up.z * b.right.y + a.at.z * b.right.z;

    res.up.x = a.right.x * b.up.x + a.up.x * b.up.y + a.at.x * b.up.z;
    res.up.y = a.right.y * b.up.x + a.up.y * b.up.y + a.at.y * b.up.z;
    res.up.z = a.right.z * b.up.x + a.up.z * b.up.y + a.at.z * b.up.z;

    res.at.x = a.right.x * b.at.x + a.up.x * b.at.y + a.at.x * b.at.z;
    res.at.y = a.right.y * b.at.x + a.up.y * b.at.y + a.at.y * b.at.z;
    res.at.z = a.right.z * b.at.x + a.up.z * b.at.y + a.at.z * b.at.z;

    res.pos.x = a.right.x * b.pos.x + a.up.x * b.pos.y + a.at.x * b.pos.z + a.pos.x;
    res.pos.y = a.right.y * b.pos.x + a.up.y * b.pos.y + a.at.y * b.pos.z + a.pos.y;
    res.pos.z = a.right.z * b.pos.x + a.up.z * b.pos.y + a.at.z * b.pos.z + a.pos.z;
    return res;
}

void CCam::Process_1stPersonWeapon(const CVectorPad& CameraTarget, f32 TargetOrientation, f32 SpeedVar, f32 TargetSpeedVar) {
    if (Mode == MODE_CAMERA && CWeapon_bPhotographHasBeenTaken != 0) {
        RwCameraSetNearClipPlane(0.05f, Scene_camera);
        return;
    }

    if (CamTargetEntity->IsPed()) {
        f32 fMaxAlpha;
        f32 fMinAlpha;
        GetFirstPersonAlphaLimits(&fMaxAlpha, &fMinAlpha);

        f32 BackOffset = 0.3f;
        CPed* ped = (CPed*)CamTargetEntity;
        bool isAttached = false;
        if (ped->IsPlayer() != 0) {
            isAttached = ped->m_attachedTo != NULL;
        }
        CVectorPad TargetCoors = CameraTarget;

        if (ResetStatics) {
            if (isAttached) {
                Beta = 0.0f;
            } else {
                Beta = ((CPed*)CamTargetEntity)->m_fRotationCur + 1.5707964f;
            }
            Alpha = 0.0f;
            m_bCollisionChecksOn = 1;
            ResetStatics = 0;
            AlphaSpeed = 0.0f;
            m_fInitialPlayerOrientation = ((CPed*)CamTargetEntity)->m_fRotationCur + 1.5707964f;
            BetaSpeed = 0.0f;
            FOVSpeed = 0.0f;
            gEmpire_00487E2C = FOV;
        }

        if (Mode == MODE_SNIPER || Mode == MODE_CAMERA || Mode == 47) {
            if (EmpireFn_002867a8(GetPad(0)) != 0) {
                FOVSpeed = 0.0f;
                FOV = FOV * 0.0001f * (ms_fTimeStep * 255.0f + 10000.0f);
                gEmpire_00487E2C = FOV;
            } else if (EmpireFn_00286768(GetPad(0)) != 0) {
                FOVSpeed = 0.0f;
                FOV = FOV / ((ms_fTimeStep * 255.0f + 10000.0f) * 0.0001f);
                gEmpire_00487E2C = FOV;
            } else {
                f32 diff = gEmpire_00487E2C - FOV;
                if ((diff < 0.0f ? -diff : diff) > 0.5f) {
                    EmpireFn_00371938(gEmpire_00487E2C, 0.5f, 0.25f, &FOV, &FOVSpeed, 0);
                } else {
                    FOVSpeed = 0.0f;
                }
            }

            if (FOV > 70.0f) {
                FOV = 70.0f;
            } else {
                f32 minFov = (Mode == MODE_CAMERA) ? 4.8f : 15.0f;
                if (FOV < minFov) {
                    FOV = minFov;
                }
            }

            CPed* player = (CPed*)FindPlayerPed();
            if (player->GetWeapon()->m_eWeaponType != 0x26) {
                TheCamera.m_Blur.m_BlurType = 1;
            }
        } else {
            FOV = 70.0f;
        }

        f32 LookLeftRight = (f32)(-EmpireFn_00286928(GetPad(0)));
        f32 LookUpDown = (f32)EmpireFn_00286a20(GetPad(0));
        f32 deltaBeta;
        f32 deltaAlpha;
        if (isAttached) {
            f32 lx = LookLeftRight / 128.0f;
            f32 ly = LookUpDown / 128.0f;
            deltaBeta = lx * (lx < 0.0f ? -lx : lx) * (0.56f / 14.0f) * (FOV / 80.0f) * ms_fTimeStep;
            deltaAlpha = ly * (ly < 0.0f ? -ly : ly) * (0.48f / 14.0f) * (FOV / 80.0f) * ms_fTimeStep;
        } else {
            f32 xdir = (LookLeftRight < 0.0f) ? -1.0f : 1.0f;
            f32 ydir = (LookUpDown < 0.0f) ? -1.0f : 1.0f;
            deltaBeta = xdir * (LookLeftRight / 100.0f) * (LookLeftRight / 100.0f) * (0.8f / 14.0f) * (FOV / 80.0f) * ms_fTimeStep;
            deltaAlpha = ydir * (LookUpDown / 150.0f) * (LookUpDown / 150.0f) * (1.0f / 14.0f) * (FOV / 80.0f) * ms_fTimeStep;
        }

        f32 dampParam = gEmpire_00487E30;
        if ((LookLeftRight < 0.0f ? -LookLeftRight : LookLeftRight) < 2.0f &&
            (LookUpDown < 0.0f ? -LookUpDown : LookUpDown) < 2.0f) {
            dampParam = gEmpire_00487E34;
        }
        f32 damp = PowF(dampParam, ms_fTimeStep);
        BetaSpeed = damp * BetaSpeed + (1.0f - damp) * deltaBeta * gEmpire_00487E38;
        Beta += BetaSpeed;
        AlphaSpeed = damp * AlphaSpeed + (1.0f - damp) * deltaAlpha * gEmpire_00487E38;
        Alpha += AlphaSpeed;

        if (!isAttached) {
            Beta = NormaliseAngle(Beta);
            if (Beta < 0.0f) {
                Beta += 6.2831855f;
            }
        }
        if (Alpha > fMaxAlpha) {
            Alpha = fMaxAlpha;
        } else if (Alpha < -fMinAlpha) {
            Alpha = -fMinAlpha;
        }

        CPed* TargetPed = (CPed*)CamTargetEntity;
        if (TargetPed->bIsDucking) {
            BackOffset = 0.8f;
        }

        if (isAttached) {
            CMatrixLink mat;
            CMatrixLink rot;
            TargetPed->PositionAttachedPed();
            TargetPed->UpdateRW();
            TargetPed->UpdateRwFrame();
            TargetPed->UpdateRpHAnim();

            CVectorPad HeadPos(0.0f, 0.0f, 0.0f);
            TargetPed->m_pedIK.GetComponentPosition(HeadPos, 2);
            Source = HeadPos;
            Source.x += 0.1f * CamTargetEntity->GetUp().x;
            Source.y += 0.1f * CamTargetEntity->GetUp().y;
            Source.z += 0.1f * CamTargetEntity->GetUp().z;
            Source.x -= BackOffset * CamTargetEntity->GetForward().x;
            Source.y -= BackOffset * CamTargetEntity->GetForward().y;
            Source.z -= BackOffset * CamTargetEntity->GetForward().z;

            if (TargetPed->m_attachRotStep >= 3.1415927f) {
                Beta = NormaliseAngle(Beta);
            } else if (Beta > TargetPed->m_attachRotStep) {
                Beta = TargetPed->m_attachRotStep;
                CAutomobile* heli = (CAutomobile*)TargetPed->m_attachedTo;
                if (heli->IsVehicle() && heli->m_vehType == 0 && heli->IsRealHeli() && heli->m_fHeliOrientation > 0.0f) {
                    f32 heliOrient = heli->m_fHeliOrientation + ms_fTimeStep * 0.01f;
                    if (heliOrient < 0.0f) {
                        heliOrient += 6.2831855f;
                    } else if (heliOrient > 6.2831855f) {
                        heliOrient -= 6.2831855f;
                    }
                    EmpireFn_00137d68(heliOrient, heli);
                }
            } else if (Beta < -TargetPed->m_attachRotStep) {
                Beta = -TargetPed->m_attachRotStep;
                CAutomobile* heli = (CAutomobile*)TargetPed->m_attachedTo;
                if (heli->IsVehicle() && heli->m_vehType == 0 && heli->IsRealHeli() && heli->m_fHeliOrientation > 0.0f) {
                    f32 heliOrient = heli->m_fHeliOrientation - ms_fTimeStep * 0.01f;
                    if (heliOrient < 0.0f) {
                        heliOrient += 6.2831855f;
                    } else if (heliOrient > 6.2831855f) {
                        heliOrient -= 6.2831855f;
                    }
                    EmpireFn_00137d68(heliOrient, heli);
                }
            }

            mat = TargetPed->m_attachedTo->m_matrix;
            rot.SetRotateX(Alpha);
            switch (TargetPed->m_attachType) {
            case 0:
                rot.RotateZ(Beta);
                break;
            case 1:
                rot.RotateZ(Beta + 1.5707964f);
                break;
            case 2:
                rot.RotateZ(Beta + 3.1415927f);
                break;
            case 3:
                rot.RotateZ(Beta - 1.5707964f);
                break;
            }
            mat = mat * rot;
            Front = mat.up;
            Up = mat.at;
            TargetCoors.x = Source.x + Front.x * 3.0f;
            TargetCoors.y = Source.y + Front.y * 3.0f;
            TargetCoors.z = Source.z + Front.z * 3.0f;
            RwCameraSetNearClipPlane(0.05f, Scene_camera);

            f32 Rotation = CVectorAtan2(Front.y, Front.x);
            if (Rotation < 0.0f) {
                Rotation += 6.2831855f;
            }
            ((CPed*)TheCamera.m_pTargetEntity)->m_fRotationCur = Rotation - 1.5707964f;
            ((CPed*)TheCamera.m_pTargetEntity)->m_fRotationDest = Rotation - 1.5707964f;
        } else {
            TargetPed->UpdateRW();
            TargetPed->UpdateRwFrame();
            TargetPed->UpdateRpHAnim();

            CVectorPad HeadPos(0.0f, 0.0f, 0.0f);
            TargetPed->m_pedIK.GetComponentPosition(HeadPos, 2);
            Source = HeadPos;
            Source.z += 0.1f;

            f32 cosBcosA = GameCos(Beta) * GameCos(Alpha);
            f32 sinBcosA = GameSin(Beta) * GameCos(Alpha);
            f32 sinA = GameSin(Alpha);
            CVectorPad LookVec(cosBcosA * 3.0f, sinBcosA * 3.0f, sinA * 3.0f);
            TargetCoors.x = Source.x + LookVec.x;
            TargetCoors.y = Source.y + LookVec.y;
            TargetCoors.z = Source.z + LookVec.z;
            Front = CVectorPad(TargetCoors.x - Source.x, TargetCoors.y - Source.y, TargetCoors.z - Source.z);
            Front.Normalise();

            if (TargetPed->bIsDucking) {
                Source.x -= TargetPed->GetForward().x * 0.5f;
                Source.y -= TargetPed->GetForward().y * 0.5f;
                Source.x -= TargetPed->GetRight().x * 0.18f;
                Source.y -= TargetPed->GetRight().y * 0.18f;
            } else {
                Source.x -= Front.x * BackOffset;
                Source.y -= Front.y * BackOffset;
            }
        }

        f32 Rotation = CVectorAtan2(Front.y, Front.x);
        if (Rotation < 0.0f) {
            Rotation += 6.2831855f;
        }
        ((CPed*)TheCamera.m_pTargetEntity)->m_fRotationCur = Rotation - 1.5707964f;
        ((CPed*)TheCamera.m_pTargetEntity)->m_fRotationDest = Rotation - 1.5707964f;
    }

    CPed* player = (CPed*)FindPlayerPed();
    if (player != NULL && player->m_attachedTo != NULL) {
        CVectorPad offset(Front.x * 0.3f, Front.y * 0.3f, Front.z * 0.3f);
        Source.x += offset.x;
        Source.y += offset.y;
        Source.z += offset.z;
    }

    if (CGame_currArea == 0 || CGame_currArea == 4) {
        RwCameraSetNearClipPlane(0.125f, Scene_camera);
    } else {
        RwCameraSetNearClipPlane(0.05f, Scene_camera);
    }

    CVectorPad origSource = Source;
    Source.x -= Front.x * 0.4f;
    Source.y -= Front.y * 0.4f;
    Source.z -= Front.z * 0.4f;

    CEntity* hitEnt = NULL;
    CVectorPad lookTarget(
        Source.x + Front.x * 10.0f,
        Source.y + Front.y * 10.0f,
        Source.z + Front.z * 10.0f
    );
    CColPoint colPoint;
    for (s32 i = 0; i < 2; i++) {
        if (CWorld_ProcessLineOfSight(&origSource, &Source, &colPoint, &hitEnt, 1, 0, 0, 0, 0, 0, 1, 0, 0) == 0) {
            break;
        }
        origSource = Source;
        Source = colPoint.m_vecPosition;
        Source.x += colPoint.m_vecNormal.x * 0.11f;
        Source.y += colPoint.m_vecNormal.y * 0.11f;
        Source.z += colPoint.m_vecNormal.z * 0.11f;
    }

    EmpireFn_002a4d90(this, 0.1f);
    Front = CVectorPad(lookTarget.x - Source.x, lookTarget.y - Source.y, lookTarget.z - Source.z);
    Front.Normalise();
    GetVectorsReadyForRW();
}

extern "C" void EmpireFn_00297cb8(void* cam, const CVectorPad* target, f32 orient, f32 speedVar, f32 targetSpeedVar) {
    ((CCam*)cam)->Process_1stPersonWeapon(*target, orient, speedVar, targetSpeedVar);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/empire", FUN_00297cb8);
#endif
