#include "common.h"
#include "CGangs.h"
#include "CRunningScript.h"
#include "CMatrix.h"
#include "ScriptParam.h"

extern "C" {
void FUN_00364318(void);
void FUN_00365758(s32, s32);
CGangInfo* FUN_00365858(CGangInfo*);
void FUN_00365b50(s32, s32);
void FUN_003663b0(s32, s32);
void CWeather_ReleaseWeather(void) __asm__("FUN_003e4260");
void CWeather_StoreWeatherState(void) __asm__("FUN_003e5a80");
void CWeather_RestoreWeatherState(void) __asm__("FUN_003e5ad0");
void StoreClock(void) __asm__("FUN_002289f0");
void RestoreClock(void) __asm__("FUN_00228a30");
void CRunningScript_CollectParameters(CRunningScript* script, u32* pIp, s16 count, ScriptParam* params) __asm__("FUN_00254b90");
void CRunningScript_StoreParameters(CRunningScript* script, u32* pIp, s16 count) __asm__("FUN_00254f70");
u32 GetRandomNumber(void) __asm__("FUN_00408058");
s64 Mul64(u64 a, s32 b) __asm__("FUN_00443bc8");
void SetGameClock(u8, u8) __asm__("FUN_00228750");
s32 GetGameClockMinutesUntil(u8, u8) __asm__("FUN_002287a8");
void CWeather_ForceWeather(s16) __asm__("FUN_003e4228");
void CWeather_ForceWeatherNow(s16) __asm__("FUN_003e4238");
void* AllocAudioScriptObject(s32) __asm__("FUN_00154bb0");
void* ConstructAudioScriptObject(void*) __asm__("FUN_00154b40");
void DestroyAudioScriptObject(void*, s32) __asm__("FUN_00154b68");
s32 Audio_CreateScriptObject(void*, void*) __asm__("FUN_002fa6c8");
void Audio_DestroyScriptObject(void*, s32) __asm__("FUN_002fa720");
void Audio_ReportFrontendEventEx(f32, f32, f32, void*) __asm__("FUN_002fa7c0");
void Audio_MusicCallB638(void*, s32) __asm__("FUN_002fa870");
void Audio_MusicCallB530(void*, s32, s32, s32) __asm__("FUN_002fa898");
void cDMAudio_ChangeMusicMode(void*, s32) __asm__("FUN_002fa908");
void Audio_MusicCallB4B8(void*) __asm__("FUN_002fa978");
void Audio_PreloadMissionAudio(void*, u8, void*, s32, s32) __asm__("FUN_002fa998");
void Audio_SetMissionAudioSlotFlag(void*, u8, s32) __asm__("FUN_002fa9c8");
s32 Audio_GetMissionAudioStatus6968(void*) __asm__("FUN_002fa9f8");
s32 Audio_GetMissionAudioStatus69A8(void*) __asm__("FUN_002faa30");
void Audio_SetMissionAudioPosition(void*, u8) __asm__("FUN_002faa68");
s32 Audio_IsMissionAudioLoaded(void*, u8) __asm__("FUN_002faab0");
void Audio_SetMissionAudioPositionEx(void*, u8, f32, f32, f32) __asm__("FUN_002faae8");
s32 Audio_HasMissionAudioFinished(void*, u8) __asm__("FUN_002fab18");
void Audio_PlayMissionAudio(void*, u8, s32) __asm__("FUN_002fab50");
s32 Audio_IsMissionAudioSlotReady(void*, u8) __asm__("FUN_002fabb0");
void Audio_ClearMissionAudio(void*, u8) __asm__("FUN_002fabe8");
s32 Audio_StartGameMusic(void*, u8) __asm__("FUN_002fac88");
void Audio_GetState2028(void*, s32) __asm__("FUN_002fad50");
void Audio_GetState2030(void*, s32) __asm__("FUN_002fad70");
s32 Audio_GetState2050(void*) __asm__("FUN_002fad90");
void Audio_GetState20A8(void*, s32, s32) __asm__("FUN_002fadb0");
s32 Audio_GetState20D8(void*, s32) __asm__("FUN_002fadd0");
void Audio_GetState20E0(void*, s32) __asm__("FUN_002fadf0");
void Audio_ResetMusic(void*, s32, s32) __asm__("FUN_002fae10");
s32 Audio_ScaleToUnits(void*, s32) __asm__("FUN_002fae30");
s32 Audio_UnitsToScale(void*, s32) __asm__("FUN_002fae60");
s32 FUN_004731f0(void*, void*);
void* FUN_0047bf30(void*, s32);
void strncpy(void*, s32, s32) __asm__("FUN_0045db48");
void FUN_0018c760(void*, CVector*, s32, s32);
void FUN_0018ca28(void*, CVector*);
void* AllocMemory(s32) __asm__("FUN_002bd148");
void* CText_Construct(void*) __asm__("FUN_003fb340");
void Text_Get(void*, void*) __asm__("FUN_003fb1a8");
extern s32 CGangs_Gang[] __asm__("D_006F3CA8");
extern s32 D_00488838[];
extern CVector D_006F3C70;
extern CVector D_006F3C80;
extern ScriptParam ScriptParams[] __asm__("D_0050DEF8");
extern s32 CStats_DaysPassed __asm__("D_004CD354");
extern s32 CClock_ms_nLastClockTick __asm__("D_004CD348");
extern s32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern u32 D_0048A620;
extern u8 D_006F3DA8;
extern u8 D_006F3DB0;
extern void* gScriptCommandNames[] __asm__("D_0072A590");
extern u8 D_004B8BD0;
extern u8 D_004B8BD8;
extern u32 D_00488860[];
extern const u8 gCharTypeTable[] __asm__("D_004CB271");
extern void* ms_pAudioScriptObjectPool __asm__("D_00487AB0");
extern u8 DMAudio[] __asm__("D_00520D60");
extern s32 CTheScripts_ScriptSpace __asm__("D_0048741C");
extern u32 D_006F4D40;
extern u8 MusicManager[] __asm__("D_004E41E0");
extern u8 D_0048F288;
extern void* gTextObject __asm__("D_0048A2A0");
extern u16 CObject_nNoTempObjects __asm__("D_004819E8");
extern u8 GetFirstVisibleAtomicCallback[];
void RwFrameForAllObjects(void*, void*, void*) __asm__("FUN_001b47a0");
void* CObject_Alloc(s32) __asm__("FUN_00131380");
u8* FUN_00130dc8(void*);
u32* RwFrameGetLTM(void*) __asm__("FUN_001b50b0");
u8* RwFrameCreate(void) __asm__("FUN_001b46b0");
void* FUN_0039e3f8(void*, s32);
void FUN_0039fb38(void*, void*);
void WaterLevel_SetRenderCallback(void*, s32) __asm__("FUN_0036ebd8");
void FUN_002e56d8(void*, s32);
void FUN_003c2b88(void*, void*);
u32 FloatToInt(f32) __asm__("FUN_0030c984");
void SetFrictionMoveSpeed(void*, void*) __asm__("FUN_003562c0");
void CWorld_Add(void*) __asm__("FUN_0018f8f8");
}

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00360e98);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003614c8);

extern "C" {
void FUN_00361770(void) {
}
}

INCLUDE_ASM("asm/nonmatchings/renderer2", func_00361778);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00361860);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00361968);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00361a28);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00361a50);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00361a98);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00361b40);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00361bc0);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00361d30);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00361de8);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00361e50);

extern "C" {
void func_003621F0(void) {
}
}

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003621f8);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003638d8);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00363f90);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00364318);

extern "C" {
void FUN_00364360(void) {
    FUN_00364318();
}
}
__asm__("nop\n");

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00364380);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00364450);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003644d8);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00364660);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00364700);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003647e0);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00364958);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00364a78);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00364b30);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00364e28);

#ifdef NON_MATCHING
extern "C" s32 FUN_00365068(u8* param_1, s32 param_2, u32 param_3, s32 param_4, void* param_5, u32* param_6, s32 param_7) {
    if (CObject_nNoTempObjects >= 0x28) {
        return 0;
    }

    void* atomic = NULL;
    void* frame = *(void**)(param_1 + 0xd0 + param_2 * 4);
    if (frame != NULL) {
        RwFrameForAllObjects(frame, GetFirstVisibleAtomicCallback, &atomic);
    }
    if (atomic == NULL) {
        return 0;
    }

    u8* obj = FUN_00130dc8(CObject_Alloc(0x1f0));
    if (obj == NULL) {
        return 0;
    }

    *(u64*)(obj + 0x130) &= ~1ULL;
    typedef void (*VFunc)(void*, s32);
    if (param_2 == 0x14) {
        VFunc fn = *(VFunc*)(*(u8**)(obj + 0x5c) + 0x20);
        fn(obj, 0x139);
    } else {
        VFunc fn = *(VFunc*)(*(u8**)(obj + 0x5c) + 0x20);
        switch (param_3) {
        case 0:
            fn(obj, 0x137);
            break;
        case 1:
            fn(obj, 0x13b);
            break;
        case 2:
            fn(obj, 0x136);
            *(f32*)(obj + 0xc0) = 0.0f;
            *(f32*)(obj + 0xc4) = -0.5f;
            *(f32*)(obj + 0xc8) = 0.0f;
            *(u64*)(obj + 0x48) |= 0x1000000000ULL;
            break;
        case 3:
            fn(obj, 0x139);
            *(f32*)(obj + 0xc0) = 0.0f;
            *(f32*)(obj + 0xc4) = 0.4f;
            *(f32*)(obj + 0xc8) = 0.0f;
            break;
        case 4:
            fn(obj, 0x13a);
            *(f32*)(obj + 0xc0) = 0.0f;
            *(f32*)(obj + 0xc4) = -0.3f;
            *(f32*)(obj + 0xc8) = 0.0f;
            break;
        default:
            fn(obj, 0x138);
            break;
        }
    }

    u32* srcMtx = RwFrameGetLTM(*(void**)(param_1 + 0xd0 + param_2 * 4));
    u8* rwMtx = RwFrameCreate();
    atomic = FUN_0039e3f8(atomic, 0);
    u32* dstMtx = (u32*)(rwMtx + 0x10);
    for (s32 i = 0; i < 16; i++) {
        dstMtx[i] = srcMtx[i];
    }
    FUN_0039fb38(atomic, rwMtx);
    WaterLevel_SetRenderCallback(atomic, 0);
    FUN_002e56d8(atomic, 0);
    FUN_003c2b88(obj, atomic);

    *(u32*)(obj + 0xd0) = 0x41200000;
    *(u32*)(obj + 0xd4) = 0x41c80000;
    *(u32*)(obj + 0xdc) = 0x3f7851ec;
    *(u32*)(obj + 0xe0) = 0x3dcccccd;
    *(u32*)(obj + 0x158) = 0x3dda740f;
    obj[0x1dc] = 3;
    *(u64*)(obj + 0x48) = (*(u64*)(obj + 0x48) & ~0x800ULL) | 0x100000000000ULL;
    *(u64*)(obj + 0x1e0) = (*(u64*)(obj + 0x1e0) & ~0x810000ULL) | 0x800000ULL;
    for (s32 i = 0; i < 8; i++) {
        obj[0x1b0 + i] = param_1[0xa0 + i];
    }

    CObject_nNoTempObjects++;
    if (CObject_nNoTempObjects < 0x15) {
        if (CObject_nNoTempObjects < 0xb) {
            *(u32*)(obj + 0x1d0) = (u32)m_snTimeInMilliseconds + 20000;
        } else {
            *(u32*)(obj + 0x1d0) = FloatToInt((f32)(u32)m_snTimeInMilliseconds + 10000.0f);
        }
    } else {
        *(u32*)(obj + 0x1d0) = FloatToInt((f32)(u32)m_snTimeInMilliseconds + 4000.0f);
    }

    SetFrictionMoveSpeed(obj, param_5);
    *(u32*)(obj + 0x70) = param_6[0];
    *(u32*)(obj + 0x74) = param_6[1];
    *(u32*)(obj + 0x78) = param_6[2];
    *(u32*)(obj + 0x7c) = param_6[3];
    *(u64*)(obj + 0x48) = (*(u64*)(obj + 0x48) & ~0x200000ULL) | ((u64)(param_7 & 1) << 0x15);
    CWorld_Add(obj);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365068);
#endif

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365560);

#ifdef NON_MATCHING
extern "C" {
void FUN_00365758(s32 init, s32 prio) {
    if (prio == 0xFFFF && init != 0) {
        D_006F3C70.x = -0.5f;
        D_006F3C70.y = -0.3f;
        D_006F3C70.z = 0.0f;
        D_006F3C80.x = -0.1f;
        D_006F3C80.y = -0.1f;
        D_006F3C80.z = 0.0f;
    }
}
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365758);
#endif

extern "C" {
void FUN_003657c0(void) {
    FUN_00365758(1, 0xFFFF);
}
}

INCLUDE_ASM("asm/nonmatchings/renderer2", func_003657E0);

extern "C" {
void FUN_00365800(s32 type, s32 will) {
    if ((u32)(type - 7) < 9)
        D_00488838[type - 7] = will;
}
}

extern "C" {
s32 FUN_00365828(s32 type) {
    if ((u32)(type - 7) >= 9)
        return 0;
    return D_00488838[type - 7];
}
}
__asm__("nop\n");

#ifdef NON_MATCHING
extern "C" {
CGangInfo* FUN_00365858(CGangInfo* self) {
    self->m_nPedModelOverride = -1;
    self->m_nUnknown0D = 60;
    self->m_nUnknown0E = 100;
    self->m_nVehicleMI = -1;
    self->m_nPedModel1MI = -1;
    self->m_nPedModel2MI = -1;
    self->m_Weapon1 = 0;
    self->m_Weapon2 = 0;
    return self;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365858);
#endif

INCLUDE_ASM("asm/nonmatchings/renderer2", func_00365890);

extern "C" {
void FUN_003659a8(s16 i, s32 v);
void FUN_003659d0(s16 i, s32 a, s32 b);
void FUN_00365898(void) {
    FUN_003659d0(0, 0x5b, 0x5c);
    FUN_003659d0(1, 0x5d, 0x5e);
    FUN_003659d0(2, 0x5f, 0x60);
    FUN_003659d0(3, 0x61, 0x62);
    FUN_003659d0(4, 99, 100);
    FUN_003659d0(5, 0x65, 0x66);
    FUN_003659d0(6, 0x67, 0x68);
    FUN_003659d0(7, 0x69, 0x6a);
    FUN_003659d0(8, 0x6b, 0x6c);
    FUN_003659a8(0, 0x10b);
    FUN_003659a8(1, 0x109);
    FUN_003659a8(2, 0x10d);
    FUN_003659a8(3, 0xab);
    FUN_003659a8(4, 0xae);
    FUN_003659a8(5, 0xe7);
    FUN_003659a8(6, 0xab);
    FUN_003659a8(7, 0xb8);
    FUN_003659a8(8, 0xab);
}
}

extern "C" {
void FUN_003659a8(s16 i, s32 v) {
    CGangs_Gang[i * 7] = v;
}
}
__asm__("nop\n");

extern "C" {
void FUN_003659d0(s16 i, s32 a, s32 b) {
    s32* g = CGangs_Gang + i * 7;
    g[1] = a;
    g[2] = b;
}
}

extern "C" {
void FUN_003659f8(s16 i, s32 a, s32 b) {
    s32* g = CGangs_Gang + i * 7;
    g[4] = a;
    g[5] = b;
}
}

#ifdef NON_MATCHING
extern "C" {
void FUN_00365a20(s16 gang, u8 val) {
    if (val > 100) {
        val = 100;
    }
    ((CGangInfo*)CGangs_Gang)[gang].m_nUnknown0D = val;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365a20);
#endif

extern "C" {
void FUN_00365a60(s16 gang, f32 val) {
    ((CGangInfo*)CGangs_Gang)[gang].m_nUnknown0E = (u8)(s32)(val * 100.0f);
}
}

INCLUDE_ASM("asm/nonmatchings/renderer2", func_00365A98);

extern "C" {
s32 FUN_00365aa0(s16 gang) {
    CGangInfo* gi = &((CGangInfo*)CGangs_Gang)[gang];
    if (gi->m_nPedModelOverride == -1) {
        if (((Mul64(GetRandomNumber(), 2) << 1) >> 32) == 0) {
            return gi->m_nPedModel1MI;
        }
        return gi->m_nPedModel2MI;
    }
    return gi->m_nPedModel1MI;
}

void FUN_00365b18(s16 gang, s16 a, s16 b) {
    CGangInfo* gi = &((CGangInfo*)CGangs_Gang)[gang];
    gi->m_nUnknown18 = a;
    gi->m_nUnknown1A = b;
}
}
__asm__("nop\n\tnop\n");

INCLUDE_ASM("asm/nonmatchings/renderer2", func_00365B48);

extern "C" {
void FUN_00365b50(s32 init, s32 prio) {
    if (prio == 0xFFFF && init != 0) {
        CGangInfo* gi = (CGangInfo*)CGangs_Gang;
        s32 i = 8;
        do {
            FUN_00365858(gi);
            gi++;
            i--;
        } while (i != -1);
    }
}
}

extern "C" {
void FUN_00365bb0(void) {
    FUN_00365b50(1, 0xFFFF);
}
}

extern "C" {
void FUN_00365bd0(CRingBuffer* buf) {
    buf->m_nCapacity = 0x50000;
    buf->m_nHead = 0;
    buf->m_nCount = 0;
}
}

extern "C" {
void FUN_00365be8(void) {
}
}

#ifdef NON_MATCHING
extern "C" {
s32 FUN_00365bf0(CRingBuffer* buf, u8** outPtr) {
    s32 avail = buf->m_nCapacity - buf->m_nCount;
    if (avail != 0) {
        *outPtr = buf->m_anData + buf->m_nHead;
    }
    return avail;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365bf0);
#endif

#ifdef NON_MATCHING
extern "C" {
void FUN_00365c20(CRingBuffer* buf, s32 len) {
    s32 cap = buf->m_nCapacity;
    s32 avail = cap - buf->m_nCount;
    if (len < avail) {
        avail = len;
    }
    buf->m_nCount += avail;
    buf->m_nHead = (buf->m_nHead + avail) % cap;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365c20);
#endif

extern "C" {
s32 FUN_00365c68(CRingBuffer* buf, u8** outPtr) {
    if (buf->m_nCount != 0) {
        s32 cap = buf->m_nCapacity;
        *outPtr = buf->m_anData + ((buf->m_nHead - buf->m_nCount + cap) % cap);
    }
    return buf->m_nCount;
}
}

#ifdef NON_MATCHING
extern "C" {
void FUN_00365cb0(CRingBuffer* buf, s32 len) {
    s32 cnt = buf->m_nCount;
    if (len < cnt) {
        cnt = len;
    }
    buf->m_nCount -= cnt;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365cb0);
#endif

INCLUDE_ASM("asm/nonmatchings/renderer2", func_00365CD8);

extern "C" {
u32 FUN_00365d20(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    SetGameClock(ScriptParams[0].ub, ScriptParams[1].ub);
    return 0;
}

u32 FUN_00365d70(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    ScriptParams[0].i = GetGameClockMinutesUntil(ScriptParams[0].ub, ScriptParams[1].ub);
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}

u32 FUN_00365de8(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CWeather_ForceWeather(ScriptParams[0].h);
    return 0;
}

u32 FUN_00365e28(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CWeather_ForceWeatherNow(ScriptParams[0].h);
    return 0;
}
}

extern "C" {
u32 FUN_00365e68(void) {
    CWeather_ReleaseWeather();
    return 0;
}
}

extern "C" {
u32 FUN_00365e88(void) {
    CWeather_StoreWeatherState();
    return 0;
}
}

extern "C" {
u32 FUN_00365ea8(void) {
    CWeather_RestoreWeatherState();
    return 0;
}
}

extern "C" {
u32 FUN_00365ec8(void) {
    StoreClock();
    return 0;
}
}

extern "C" {
u32 FUN_00365ee8(void) {
    RestoreClock();
    return 0;
}
}

extern "C" {
u32 FUN_00365f08(CRunningScript* script) {
    ScriptParams[0].i = CStats_DaysPassed;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
extern "C" {
u32 FUN_00365f40(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (ScriptParams[0].i != 0) {
        D_0048A620 = 1;
    } else {
        D_0048A620 = 0;
        CClock_ms_nLastClockTick = m_snTimeInMilliseconds;
    }
    return 0;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365f40);
#endif

INCLUDE_ASM("asm/nonmatchings/renderer2", func_00365FA8);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366008);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366058);

INCLUDE_ASM("asm/nonmatchings/renderer2", func_003660B0);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003660b8);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366178);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366240);

INCLUDE_ASM("asm/nonmatchings/renderer2", func_00366320);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366328);

#ifdef NON_MATCHING
extern "C" {
void FUN_003663b0(s32 init, s32 prio) {
    if (prio == 0xFFFF && init != 0) {
        D_006F3DA8 = 1;
        D_006F3DB0 = 2;
        gScriptCommandNames[2] = &D_004B8BD8;
        gScriptCommandNames[1] = &D_004B8BD0;
    }
}
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003663b0);
#endif

extern "C" {
void FUN_00366400(void) {
    FUN_003663b0(1, 0xFFFF);
}
}

INCLUDE_ASM("asm/nonmatchings/renderer2", func_00366420);

#ifdef NON_MATCHING
extern "C" {
u32 FUN_00366428(const u8* str) {
    u32 hash = 0xFFFFFFFF;
    while (*str != 0) {
        u8 c = *str++;
        hash = (hash >> 8) ^ D_00488860[(hash ^ c) & 0xFF];
    }
    return hash;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366428);
#endif

#ifdef NON_MATCHING
extern "C" {
u32 FUN_00366480(const char* str) {
    u32 hash = 0xFFFFFFFF;
    while (*str != '\0') {
        char c = *str++;
        u8 uc = (gCharTypeTable[(s32)c] & 2) ? (c - 0x20) : c;
        hash = (hash >> 8) ^ D_00488860[(hash ^ uc) & 0xFF];
    }
    return hash;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366480);
#endif

INCLUDE_ASM("asm/nonmatchings/renderer2", func_003664F8);

#ifdef NON_MATCHING
extern "C" {
u32 FUN_00366678(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    u8* obj = (u8*)ConstructAudioScriptObject(AllocAudioScriptObject(0x30));
    *(f32*)(obj + 0x10) = ScriptParams[0].f;
    *(f32*)(obj + 0x14) = ScriptParams[1].f;
    *(f32*)(obj + 0x18) = ScriptParams[2].f;
    *(s16*)(obj + 0x00) = ScriptParams[3].h;
    *(s32*)(obj + 0x20) = Audio_CreateScriptObject(DMAudio, obj);
    ScriptParams[0].i = FUN_004731f0(ms_pAudioScriptObjectPool, obj);
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366678);
#endif

#ifdef NON_MATCHING
extern "C" {
u32 FUN_00366748(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    void* obj = FUN_0047bf30(ms_pAudioScriptObjectPool, ScriptParams[0].i);
    if (obj != NULL) {
        Audio_DestroyScriptObject(DMAudio, *(s32*)((u8*)obj + 0x20));
        DestroyAudioScriptObject(obj, 3);
    }
    return 0;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366748);
#endif

extern "C" {
u32 FUN_003667b0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    cDMAudio_ChangeMusicMode(DMAudio, 0);
    Audio_MusicCallB530(DMAudio, (u8)(ScriptParams[0].ub + 0x6d), 0, 1);
    return 0;
}

u32 FUN_00366820(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    Audio_ReportFrontendEventEx(ScriptParams[0].f, ScriptParams[1].f, ScriptParams[2].f, DMAudio);
    return 0;
}
}

#ifdef NON_MATCHING
extern "C" {
u32 FUN_00366878(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    u32 idx = ScriptParams[0].u;
    ScriptParam sp;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &sp);
    s32 p = 0;
    if (sp.i != 0) {
        p = CTheScripts_ScriptSpace + sp.i;
    }
    Audio_SetMissionAudioSlotFlag(DMAudio, idx & 0xFF, p);
    return 0;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366878);
#endif

#ifdef NON_MATCHING
extern "C" {
u32 FUN_00366908(CRunningScript* script) {
    ScriptParam sp;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &sp);
    s32 p0 = 0;
    if (sp.i != 0) {
        p0 = CTheScripts_ScriptSpace + sp.i;
    }
    char buf[64];
    strncpy(buf, p0, 8);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &sp);
    s32 p1 = 0;
    if (sp.i != 0) {
        p1 = CTheScripts_ScriptSpace + sp.i;
    }
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    Audio_PreloadMissionAudio(DMAudio, ScriptParams[0].ub, buf, ScriptParams[1].i, p1);
    return 0;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366908);
#endif

#ifdef NON_MATCHING
extern "C" {
u32 FUN_003669e0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    script->UpdateCompareFlag(Audio_IsMissionAudioLoaded(DMAudio, ScriptParams[0].ub) == 1);
    return 0;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003669e0);
#endif

extern "C" {
u32 FUN_00366ab0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    Audio_PlayMissionAudio(DMAudio, ScriptParams[0].ub, ScriptParams[1].i != 0);
    return 0;
}
}

#ifdef NON_MATCHING
extern "C" {
u32 FUN_00366b08(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    script->UpdateCompareFlag(Audio_IsMissionAudioSlotReady(DMAudio, ScriptParams[0].ub) != 0);
    return 0;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366b08);
#endif

extern "C" {
u32 FUN_00366bd0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    Audio_SetMissionAudioPositionEx(DMAudio, ScriptParams[0].ub, ScriptParams[1].f, ScriptParams[2].f, ScriptParams[3].f);
    return 0;
}
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
extern "C" {
u32 FUN_00366c30(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    ScriptParams[0].i = Audio_HasMissionAudioFinished(DMAudio, ScriptParams[0].ub);
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366c30);
#endif

extern "C" {
u32 FUN_00366ca0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    Audio_ClearMissionAudio(DMAudio, ScriptParams[0].ub);
    return 0;
}
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
extern "C" {
u32 FUN_00366ce8(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    D_006F4D40 = (ScriptParams[0].i == 0);
    return 0;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366ce8);
#endif

extern "C" {
u32 FUN_00366d40(void) {
    cDMAudio_ChangeMusicMode(DMAudio, 0);
    Audio_MusicCallB530(DMAudio, 0x6d, 1, 1);
    return 0;
}

u32 FUN_00366d88(void) {
    Audio_MusicCallB4B8(DMAudio);
    cDMAudio_ChangeMusicMode(DMAudio, 1);
    return 0;
}
}

extern "C" {
u32 func_00366DC8(void) {
    return 0;
}
}

extern "C" {
u32 FUN_00366dd0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    Audio_MusicCallB638(DMAudio, (u8)(ScriptParams[0].ub + '!'));
    return 0;
}
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
extern "C" {
u32 FUN_00366e20(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    script->UpdateCompareFlag(Audio_StartGameMusic(DMAudio, ScriptParams[0].ub) != 0);
    return 0;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366e20);
#endif

extern "C" {
u32 FUN_00366ee8(CRunningScript* script) {
    ScriptParams[0].i = Audio_GetMissionAudioStatus6968(DMAudio);
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}

u32 FUN_00366f30(CRunningScript* script) {
    ScriptParams[0].i = Audio_GetMissionAudioStatus69A8(DMAudio);
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}

u32 FUN_00366f78(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    Audio_SetMissionAudioPosition(DMAudio, ScriptParams[0].ub);
    return 0;
}
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
extern "C" {
u32 FUN_00366fc0(CRunningScript* script) {
    CVector pos;
    CRunningScript_CollectParameters(script, &script->m_nIp, 5, ScriptParams);
    pos.x = ScriptParams[0].f;
    pos.y = ScriptParams[1].f;
    pos.z = ScriptParams[2].f;
    FUN_0018c760(MusicManager, &pos, ScriptParams[3].i, ScriptParams[4].i);
    return 0;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366fc0);
#endif

extern "C" {
u32 FUN_00367030(CRunningScript* script) {
    CVector pos;
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    pos.x = ScriptParams[0].f;
    pos.y = ScriptParams[1].f;
    pos.z = ScriptParams[2].f;
    FUN_0018ca28(MusicManager, &pos);
    return 0;
}
}

extern "C" {
u32 func_00367098(void) {
    return 0;
}
}

extern "C" {
u32 FUN_003670a0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    Audio_GetState2028(DMAudio, ScriptParams[0].i);
    return 0;
}

u32 FUN_003670e8(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    Audio_GetState2030(DMAudio, ScriptParams[0].i);
    return 0;
}

u32 FUN_00367130(CRunningScript* script) {
    s32 r = Audio_GetState2050(DMAudio);
    ScriptParams[0].i = r;
    ScriptParams[0].i = Audio_UnitsToScale(DMAudio, r);
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}

u32 FUN_003671a0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    Audio_GetState20A8(DMAudio, ScriptParams[0].i, ScriptParams[1].i);
    return 0;
}

u32 FUN_003671f8(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    s32 r = Audio_GetState20D8(DMAudio, ScriptParams[0].i);
    ScriptParams[0].i = r;
    ScriptParams[0].i = Audio_UnitsToScale(DMAudio, r);
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}

u32 FUN_00367288(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    Audio_GetState20E0(DMAudio, ScriptParams[0].i);
    return 0;
}

u32 FUN_003672d0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    s32 r = Audio_ScaleToUnits(DMAudio, ScriptParams[1].i);
    ScriptParams[1].i = r;
    Audio_ResetMusic(DMAudio, ScriptParams[0].i, r);
    return 0;
}
}

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00367340);

extern "C" {
void FUN_003673f8(void* arg) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    Text_Get(gTextObject, arg);
}
}
