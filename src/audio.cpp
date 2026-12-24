#include "common.h"

extern "C" {
    extern u8 AudioManager[] __asm__("D_00514A90");
    extern u8 MusicManager[] __asm__("D_004E41E0");
    extern void* gpMenuPrefs __asm__("D_0048F3D0");
    extern s32 gAudioDisabled __asm__("D_00481900");
    extern u8 gAudioPedState __asm__("D_0051B0C8");

    void AudioMgr_Initialise(void*) __asm__("FUN_002a6330");
    void AudioMgr_Terminate(void*) __asm__("FUN_002a6458");
    void AudioMgr_Service(void*) __asm__("FUN_002a6538");
    s32 AudioMgr_CreateEntity(void*, s32, void*) __asm__("FUN_002a65f8");
    void AudioMgr_SetOneShotFlag(void*, u16, s32) __asm__("FUN_002a67e8");
    s32 AudioMgr_IsOneShotActive(void*, u8, s32) __asm__("FUN_002a6838");
    void AudioMgr_DestroyEntity(void*, s32) __asm__("FUN_002a68c0");
    void AudioMgr_SetEntityStatus(void*, s32, u8) __asm__("FUN_002a69a8");
    void AudioMgr_PlayOneShot(f32, f32, void*, s32, u16) __asm__("FUN_002a69e0");
    void AudioMgr_SetMusicMasterVolume(void*, s32) __asm__("FUN_002a6c10");
    void AudioMgr_SetEffectsMasterVolume(void*, s32) __asm__("FUN_002a6c38");
    void AudioMgr_SetVolume60(void*, s32) __asm__("FUN_002a6c60");
    void AudioMgr_SetVolume88(void*, s32) __asm__("FUN_002a6c88");
    void AudioMgr_SetCB0(void*, s32) __asm__("FUN_002a6cb0");
    void AudioMgr_SetE18(void*, s32) __asm__("FUN_002a6e18");

    void AudioMgr_ReportFrontendEvent(void*, s32, void*) __asm__("FUN_0027f990");
    void AudioMgr_ReportFrontendEventEx(void*, s32, void*) __asm__("FUN_0027fae8");
    void AudioMgr_ReportCollision(void*, void*, void*, u8, u8) __asm__("FUN_00311a18");

    void MusicMgr_SetTrack(void*, u8) __asm__("FUN_00188f18");
    void MusicMgr_Reset(void*) __asm__("FUN_00188f80");
    void MusicMgr_Stop(void*) __asm__("FUN_00188f98");
    void MusicMgr_StartGame(void*, u8) __asm__("FUN_00189078");
    void MusicMgr_SetRadio(void*, u32) __asm__("FUN_001890c0");
    void MusicMgr_SetFlag91A0(void*, u8) __asm__("FUN_001891a0");
    void MusicMgr_SetFlagB358(void*, u8) __asm__("FUN_0018b358");
    void MusicMgr_CallB450(void*) __asm__("FUN_0018b450");
    void MusicMgr_CallB4B8(void*) __asm__("FUN_0018b4b8");
    void MusicMgr_CallB530(void*, u8, u8, u8) __asm__("FUN_0018b530");
    void MusicMgr_CallB610(void*) __asm__("FUN_0018b610");
    void MusicMgr_CallB638(void*, u8) __asm__("FUN_0018b638");
    void* MusicMgr_GetRadioState(void*) __asm__("FUN_0018bb38");
    u32 MusicMgr_GetStationInfo(void*, u32) __asm__("FUN_0018bb50");

    void AudioMgr_SetPedStatus(void*, void*, u8) __asm__("FUN_001c2010");
    s32 AudioMgr_GetState2028(void*) __asm__("FUN_001c2028");
    s32 AudioMgr_GetState2030(void*) __asm__("FUN_001c2030");
    s32 AudioMgr_GetState2050(void*) __asm__("FUN_001c2050");
    s32 AudioMgr_GetState20A8(void*) __asm__("FUN_001c20a8");
    s32 AudioMgr_GetState20D8(void*) __asm__("FUN_001c20d8");
    s32 AudioMgr_GetState20E0(void*) __asm__("FUN_001c20e0");
    void AudioMgr_SetState20E8(void*, u8) __asm__("FUN_001c20e8");

    void MissionAudio_Preload(void*, u8, const char*) __asm__("FUN_001c6788");
    void MissionAudio_SetSlotFlag(void*, u8, s32) __asm__("FUN_001c6820");
    s32 MissionAudio_GetStatus6968(void*) __asm__("FUN_001c6968");
    s32 MissionAudio_GetStatus69A8(void*) __asm__("FUN_001c69a8");
    void MissionAudio_SetPosition(void*, u8, f32, f32, f32) __asm__("FUN_001c6a30");
    u8 MissionAudio_IsLoaded(void*, u8) __asm__("FUN_001c6bd8");
    void MissionAudio_SetPositionEx(void*, u8, f32, f32, f32) __asm__("FUN_001c6c30");
    u8 MissionAudio_HasFinished(void*, u8) __asm__("FUN_001c6c68");
    void MissionAudio_Play(void*, u8, s32) __asm__("FUN_001c6d78");
    void MissionAudio_SetObject(void*, void*) __asm__("FUN_001c6fa8");
    u8 MissionAudio_IsSlotReady(void*, u8) __asm__("FUN_001c7158");
    void MissionAudio_Clear(void*, u8) __asm__("FUN_001c7208");

    void MenuPrefs_Initialise(void*) __asm__("FUN_00470fa8");
    void MenuPrefs_SetEffectsVolume(void*, s32) __asm__("FUN_002af318");
    void MenuPrefs_SetMusicVolume(void*, s32) __asm__("FUN_002af328");
    s64 Div64(s64, s32) __asm__("FUN_004431f8");

    void Audio_Initialise(void*) __asm__("FUN_002fa390");
    void Audio_Terminate(void*) __asm__("FUN_002fa3b0");
    void Audio_Service(void*) __asm__("FUN_002fa3d0");
    s32 Audio_CreateEntity(void*, s32, void*) __asm__("FUN_002fa3f0");
    void Audio_DestroyEntity(void*, s32) __asm__("FUN_002fa410");
    void Audio_SetEntityStatus(void*, s32, u8) __asm__("FUN_002fa430");
    void DMAudio_PlayOneShot(f32, f32, void*, s32, u16) __asm__("FUN_002fa458");
    void Audio_PlayOneShotIfInactive(f32, void*, s32, u16, s32) __asm__("FUN_002fa480");
    void Audio_SetE18(void*, s32) __asm__("FUN_002fa518");
    void Audio_SetMusicMasterVolume(void*, u8) __asm__("FUN_002fa538");
    void Audio_SetEffectsMasterVolume(void*, u8) __asm__("FUN_002fa5b0");
    void Audio_SetVolume60(void*, u8) __asm__("FUN_002fa628");
    void Audio_SetVolume88(void*, u8) __asm__("FUN_002fa668");
    void Audio_ReportFrontendEvent(void*, s32, void*) __asm__("FUN_002fa6a8");
    s32 Audio_CreateScriptObject(void*, void*) __asm__("FUN_002fa6c8");
    void Audio_DestroyScriptObject(void*, s32) __asm__("FUN_002fa720");
    void Audio_PlayScriptObject(void*, u16*) __asm__("FUN_002fa740");
    void Audio_ReportFrontendEventEx(void*, s32, void*) __asm__("FUN_002fa7c0");
    void Audio_ReportCollision(f32, f32, void*, void*, void*, u8, u8) __asm__("FUN_002fa7e0");
    void Audio_PlayFrontendSound(void*, u16, u32) __asm__("FUN_002fa808");
    void Audio_MusicCallB638(void*, u8) __asm__("FUN_002fa870");
    void Audio_MusicCallB530(void*, u8, u8, u8) __asm__("FUN_002fa898");
    void Audio_MusicCallB610(void*) __asm__("FUN_002fa8c8");
    void Audio_SetCB0(void*, s32) __asm__("FUN_002fa8e8");
    void Audio_MusicSetFlag91A0(void*, u8) __asm__("FUN_002fa908");
    void Audio_MusicSetFlagB358(void*, u8) __asm__("FUN_002fa930");
    void Audio_MusicCallB450(void*) __asm__("FUN_002fa958");
    void Audio_MusicCallB4B8(void*) __asm__("FUN_002fa978");
    void Audio_PreloadMissionAudio(void*, u8, const char*) __asm__("FUN_002fa998");
    void Audio_SetMissionAudioSlotFlag(void*, u8, s32) __asm__("FUN_002fa9c8");
    s32 Audio_GetMissionAudioStatus6968(void*) __asm__("FUN_002fa9f8");
    s32 Audio_GetMissionAudioStatus69A8(void*) __asm__("FUN_002faa30");
    void Audio_SetMissionAudioPosition(void*, u8, f32, f32, f32) __asm__("FUN_002faa68");
    u8 Audio_IsMissionAudioLoaded(void*, u8) __asm__("FUN_002faab0");
    void Audio_SetMissionAudioPositionEx(void*, u8, f32, f32, f32) __asm__("FUN_002faae8");
    u8 Audio_HasMissionAudioFinished(void*, u8) __asm__("FUN_002fab18");
    void Audio_PlayMissionAudio(void*, u8, s32) __asm__("FUN_002fab50");
    void Audio_SetMissionAudioObject(void*, void*) __asm__("FUN_002fab80");
    u8 Audio_IsMissionAudioSlotReady(void*, u8) __asm__("FUN_002fabb0");
    void Audio_ClearMissionAudio(void*, u8) __asm__("FUN_002fabe8");
    void Audio_StopMusic(void*) __asm__("FUN_002fac20");
    void Audio_SetRadio(void*, u32) __asm__("FUN_002fac40");
    void Audio_SetTrack(void*, u8) __asm__("FUN_002fac60");
    void Audio_StartGameMusic(void*, u8) __asm__("FUN_002fac88");
    void* Audio_GetRadioState(void*) __asm__("FUN_002facb0");
    u32 Audio_GetStationInfo(void*, u32) __asm__("FUN_002facd0");
    void Audio_SetPedStatus(void*, void*, u8) __asm__("FUN_002facf0");
    void Audio_SetState20E8(void*, u8) __asm__("FUN_002fad18");
    void Audio_SetPedState(void*, u8) __asm__("FUN_002fad40");
    s32 Audio_GetState2028(void*) __asm__("FUN_002fad50");
    s32 Audio_GetState2030(void*) __asm__("FUN_002fad70");
    s32 Audio_GetState2050(void*) __asm__("FUN_002fad90");
    s32 Audio_GetState20A8(void*) __asm__("FUN_002fadb0");
    s32 Audio_GetState20D8(void*) __asm__("FUN_002fadd0");
    s32 Audio_GetState20E0(void*) __asm__("FUN_002fadf0");
    void Audio_ResetMusic(void*) __asm__("FUN_002fae10");
    s32 Audio_ScaleToUnits(void*, s32) __asm__("FUN_002fae30");
    s32 Audio_UnitsToScale(void*, s64) __asm__("FUN_002fae60");
}

extern "C" {
void Audio_Initialise(void* self) {
    AudioMgr_Initialise(AudioManager);
}

void Audio_Terminate(void* self) {
    AudioMgr_Terminate(AudioManager);
}

void Audio_Service(void* self) {
    AudioMgr_Service(AudioManager);
}

s32 Audio_CreateEntity(void* self, s32 type, void* uid) {
    return AudioMgr_CreateEntity(AudioManager, type, uid);
}

void Audio_DestroyEntity(void* self, s32 audioEntity) {
    AudioMgr_DestroyEntity(AudioManager, audioEntity);
}

void Audio_SetEntityStatus(void* self, s32 audioEntity, u8 status) {
    AudioMgr_SetEntityStatus(AudioManager, audioEntity, status);
}

void DMAudio_PlayOneShot(f32 volume, f32 unk, void* self, s32 audioEntity, u16 oneShot) {
    AudioMgr_PlayOneShot(volume, unk, AudioManager, audioEntity, oneShot);
}

void Audio_PlayOneShotIfInactive(f32 volume, void* self, s32 audioEntity, u16 oneShot, s32 arg5) {
    if (!AudioMgr_IsOneShotActive(AudioManager, (u8)oneShot, arg5)) {
        AudioMgr_PlayOneShot(volume, 1.0f, AudioManager, audioEntity, oneShot);
        AudioMgr_SetOneShotFlag(AudioManager, oneShot, arg5);
    }
}

void Audio_SetE18(void* self, s32 arg) {
    AudioMgr_SetE18(AudioManager, arg);
}

#ifdef NON_MATCHING
void Audio_SetMusicMasterVolume(void* self, u8 volume) {
    u8 vol = volume;
    if ((s8)vol < 0) {
        vol = 0x7F;
    }
    AudioMgr_SetMusicMasterVolume(AudioManager, vol);
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise(gpMenuPrefs);
    }
    MenuPrefs_SetMusicVolume(gpMenuPrefs, vol);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/audio", FUN_002fa538);
#endif

#ifdef NON_MATCHING
void Audio_SetEffectsMasterVolume(void* self, u8 volume) {
    u8 vol = volume;
    if ((s8)vol < 0) {
        vol = 0x7F;
    }
    AudioMgr_SetEffectsMasterVolume(AudioManager, vol);
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise(gpMenuPrefs);
    }
    MenuPrefs_SetEffectsVolume(gpMenuPrefs, vol);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/audio", FUN_002fa5b0);
#endif

void Audio_SetVolume60(void* self, u8 volume) {
    u8 vol = volume;
    if ((s8)vol < 0) {
        vol = 0x7F;
    }
    AudioMgr_SetVolume60(AudioManager, vol);
}

void Audio_SetVolume88(void* self, u8 volume) {
    u8 vol = volume;
    if ((s8)vol < 0) {
        vol = 0x7F;
    }
    AudioMgr_SetVolume88(AudioManager, vol);
}

void Audio_ReportFrontendEvent(void* self, s32 type, void* pos) {
    AudioMgr_ReportFrontendEvent(AudioManager, type, pos);
}

s32 Audio_CreateScriptObject(void* self, void* scriptObj) {
    s32 id = AudioMgr_CreateEntity(AudioManager, 4, scriptObj);
    if (id >= 0) {
        AudioMgr_SetEntityStatus(AudioManager, id, 1);
    }
    return id;
}

void Audio_DestroyScriptObject(void* self, s32 id) {
    AudioMgr_DestroyEntity(AudioManager, id);
}

void Audio_PlayScriptObject(void* self, u16* scriptObj) {
    s32 id = AudioMgr_CreateEntity(AudioManager, 4, scriptObj);
    if (id >= 0) {
        AudioMgr_SetEntityStatus(AudioManager, id, 1);
        AudioMgr_PlayOneShot(0.0f, 1.0f, AudioManager, id, *scriptObj);
    }
}

void Audio_ReportFrontendEventEx(void* self, s32 type, void* pos) {
    AudioMgr_ReportFrontendEventEx(AudioManager, type, pos);
}

void Audio_ReportCollision(f32 imp, f32 maxVelSq, void* self, void* entA, void* entB, u8 surfA, u8 surfB) {
    AudioMgr_ReportCollision(AudioManager, entA, entB, surfA, surfB);
}

#ifdef NON_MATCHING
void Audio_PlayFrontendSound(void* self, u16 sound, u32 vol) {
    AudioMgr_PlayOneShot((f32)vol, 1.0f, AudioManager, *(s32*)(AudioManager + 0x70E0), sound);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/audio", FUN_002fa808);
#endif

void Audio_MusicCallB638(void* self, u8 arg) {
    MusicMgr_CallB638(MusicManager, arg);
}

void Audio_MusicCallB530(void* self, u8 a, u8 b, u8 c) {
    MusicMgr_CallB530(MusicManager, a, b, c);
}

void Audio_MusicCallB610(void* self) {
    MusicMgr_CallB610(MusicManager);
}

void Audio_SetCB0(void* self, s32 arg) {
    AudioMgr_SetCB0(AudioManager, arg);
}

void Audio_MusicSetFlag91A0(void* self, u8 arg) {
    MusicMgr_SetFlag91A0(MusicManager, arg);
}

void Audio_MusicSetFlagB358(void* self, u8 arg) {
    MusicMgr_SetFlagB358(MusicManager, arg);
}

void Audio_MusicCallB450(void* self) {
    MusicMgr_CallB450(MusicManager);
}

void Audio_MusicCallB4B8(void* self) {
    MusicMgr_CallB4B8(MusicManager);
}

void Audio_PreloadMissionAudio(void* self, u8 slot, const char* name) {
    if (gAudioDisabled == 0) {
        MissionAudio_Preload(AudioManager, slot, name);
    }
}

void Audio_SetMissionAudioSlotFlag(void* self, u8 slot, s32 a) {
    if (gAudioDisabled == 0) {
        MissionAudio_SetSlotFlag(AudioManager, slot, a);
    }
}

s32 Audio_GetMissionAudioStatus6968(void* self) {
    if (gAudioDisabled == 0) {
        return MissionAudio_GetStatus6968(AudioManager);
    }
    return 0;
}

s32 Audio_GetMissionAudioStatus69A8(void* self) {
    if (gAudioDisabled == 0) {
        return MissionAudio_GetStatus69A8(AudioManager);
    }
    return 0;
}

void Audio_SetMissionAudioPosition(void* self, u8 slot, f32 x, f32 y, f32 z) {
    if (slot < 5 && gAudioDisabled == 0) {
        MissionAudio_SetPosition(AudioManager, slot, x, y, z);
    }
}

__asm__(".balign 8\n");
__asm__(
    ".set push\n"
    ".set noat\n"
    ".set noreorder\n"
    ".globl func_002FAAA8\n"
    ".type func_002FAAA8, @function\n"
    "func_002FAAA8:\n"
    ".ent func_002FAAA8\n"
    ".word 0x24020001\n"
    ".size func_002FAAA8, . - func_002FAAA8\n"
    ".end func_002FAAA8\n"
    ".word 0x00000000\n"
    ".set pop\n"
);

u8 Audio_IsMissionAudioLoaded(void* self, u8 slot) {
    if (gAudioDisabled == 0) {
        return MissionAudio_IsLoaded(AudioManager, slot);
    }
    return 1;
}

void Audio_SetMissionAudioPositionEx(void* self, u8 slot, f32 a, f32 b, f32 c) {
    if (gAudioDisabled == 0) {
        MissionAudio_SetPositionEx(AudioManager, slot, a, b, c);
    }
}

u8 Audio_HasMissionAudioFinished(void* self, u8 slot) {
    if (gAudioDisabled == 0) {
        return MissionAudio_HasFinished(AudioManager, slot);
    }
    return 0;
}

void Audio_PlayMissionAudio(void* self, u8 slot, s32 b) {
    if (gAudioDisabled == 0) {
        MissionAudio_Play(AudioManager, slot, b);
    }
}

void Audio_SetMissionAudioObject(void* self, void* p) {
    if (gAudioDisabled == 0) {
        MissionAudio_SetObject(AudioManager, p);
    }
}

u8 Audio_IsMissionAudioSlotReady(void* self, u8 slot) {
    if (gAudioDisabled == 0) {
        return MissionAudio_IsSlotReady(AudioManager, slot);
    }
    return 1;
}

void Audio_ClearMissionAudio(void* self, u8 slot) {
    if (gAudioDisabled == 0) {
        MissionAudio_Clear(AudioManager, slot);
    }
}

__asm__(".balign 8\n");
__asm__(
    ".set push\n"
    ".set noat\n"
    ".set noreorder\n"
    ".globl func_002FAC18\n"
    ".type func_002FAC18, @function\n"
    "func_002FAC18:\n"
    ".ent func_002FAC18\n"
    ".word 0x27BD0010\n"
    ".size func_002FAC18, . - func_002FAC18\n"
    ".end func_002FAC18\n"
    ".word 0x00000000\n"
    ".set pop\n"
);

void Audio_StopMusic(void* self) {
    MusicMgr_Stop(MusicManager);
}

void Audio_SetRadio(void* self, u32 radio) {
    MusicMgr_SetRadio(MusicManager, radio);
}

void Audio_SetTrack(void* self, u8 track) {
    MusicMgr_SetTrack(MusicManager, track);
}

void Audio_StartGameMusic(void* self, u8 isStartGame) {
    MusicMgr_StartGame(MusicManager, isStartGame);
}

void* Audio_GetRadioState(void* self) {
    return MusicMgr_GetRadioState(MusicManager);
}

u32 Audio_GetStationInfo(void* self, u32 station) {
    return MusicMgr_GetStationInfo(MusicManager, station);
}

void Audio_SetPedStatus(void* self, void* ped, u8 status) {
    AudioMgr_SetPedStatus(AudioManager, ped, status);
}

void Audio_SetState20E8(void* self, u8 state) {
    AudioMgr_SetState20E8(AudioManager, state);
}

void Audio_SetPedState(void* self, u8 state) {
    gAudioPedState = state;
}

s32 Audio_GetState2028(void* self) {
    return AudioMgr_GetState2028(AudioManager);
}

s32 Audio_GetState2030(void* self) {
    return AudioMgr_GetState2030(AudioManager);
}

s32 Audio_GetState2050(void* self) {
    return AudioMgr_GetState2050(AudioManager);
}

s32 Audio_GetState20A8(void* self) {
    return AudioMgr_GetState20A8(AudioManager);
}

s32 Audio_GetState20D8(void* self) {
    return AudioMgr_GetState20D8(AudioManager);
}

s32 Audio_GetState20E0(void* self) {
    return AudioMgr_GetState20E0(AudioManager);
}

void Audio_ResetMusic(void* self) {
    MusicMgr_Reset(MusicManager);
}

s32 Audio_ScaleToUnits(void* self, s32 val) {
    return (s32)Div64((s64)val << 8, 0x134);
}

#ifdef NON_MATCHING
s32 Audio_UnitsToScale(void* self, s64 val) {
    return (s32)((val * 0x134) / 256);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/audio", FUN_002fae60);
#endif
}
