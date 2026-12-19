#ifndef CCUTSCENEMGR_H
#define CCUTSCENEMGR_H

#include "common.h"
#include "CVector.h"
#include "CEntity.h"
#include "CObject.h"

struct CCutsceneRemoveInfo {
    CVector pos;
    char name[32];
}; // size 0x2C

struct CCutsceneAttachment {
    s32 childIdx;
    s32 parentIdx;
    s32 boneId;
}; // size 0xC

struct CCutsceneParticleEffect {
    char name[32];        // 0x00
    s32 bPlayed;          // 0x20
    s32 iTime;            // 0x24
    s32 unk1;             // 0x28
    s32 unk2;             // 0x2C
    char name2[32];       // 0x30
    f32 x;                // 0x50
    f32 y;                // 0x54
    f32 z;                // 0x58
    f32 unkX;             // 0x5C
    f32 unkY;             // 0x60
    f32 unkZ;             // 0x64
    s32 unk10;            // 0x68
    s32 unk11;            // 0x6C
}; // size 0x70

struct CCutsceneData {
    s32 m_aEntitySlots[50];          // 0x0000
    char m_aAnimNames[50][32];       // 0x00C8
    char m_aAttachNames[50][32];     // 0x0708
    s32 m_aModelIds[50];             // 0x0D48
    char m_aSubtitleKeys[64][8];     // 0x0E10
    u32 m_aSubtitleStartTimes[64];   // 0x1010
    u32 m_aSubtitleDurations[64];    // 0x1110
    CCutsceneRemoveInfo m_aRemoveInfo[50]; // 0x1210
    CEntity* m_aRemovedEntities[50]; // 0x1AA8
    CCutsceneParticleEffect m_aParticleEffects[8]; // 0x1B70
    CObject* m_aEntities[50];        // 0x1EF0
    char m_aEffects[8][0x20];        // 0x1FB8
    CCutsceneAttachment m_aAttachments[50]; // 0x20B8
    s32 m_aRestoreModels[10];        // 0x2310
    s32 m_aRestoreTypes[10];         // 0x2338
}; // size 0x2360

struct CCutsceneMgr {
    u8 unk_00[0x08];                 // 0x00
    void* m_vtable;                  // 0x08
    char m_szCutsceneName[8];        // 0x0C
    s32 unk_14;                      // 0x14
    s32 m_bAnimLoaded;               // 0x18
    s32 m_bRunning;                  // 0x1C
    union {
        s32 m_bLoaded;                   // 0x20
        s32 m_bCutsceneProcessing;       // 0x20 (CWorld::Process cutscene gate)
    };
    s32 unk_24;                      // 0x24
    s32 m_bForceCull;                // 0x28
    s32 m_bCutsceneFinished;         // 0x2C
    s32 m_nStartStep;                // 0x30
    s32 m_nState;                    // 0x34
    f32 m_fTime;                     // 0x38
    u8 m_animGroup[0x14];            // 0x3C
    s32 m_nArchiveHandle;            // 0x50
    s32 m_numCutsceneObjs;           // 0x54
    s32 m_numSubtitles;              // 0x58
    s32 m_currSubtitle;              // 0x5C
    s32 m_numRemovedEntities;        // 0x60
    s32 unk_64;                      // 0x64
    s32 m_numEntities;               // 0x68
    s32 unk_6C;                      // 0x6C
    CVectorPad m_vecOffset;          // 0x70
    s32 unk_80;                      // 0x80
    s32 m_numAttachments;            // 0x84
    s32 m_nOldHour;                  // 0x88
    s32 m_bOldWeather;               // 0x8C
    s32 m_nOldExtraColour;           // 0x90
    s32 m_nOldExtraColourOn;         // 0x94
    s32 m_nSkipFadeTimer;            // 0x98
    s32 m_bSkipping;                 // 0x9C
    s32 m_numRestoreItems;           // 0xA0
    u8 unk_A4[0x08];                 // 0xA4
    s32 m_bWeaponsCleared;           // 0xAC
    s32 m_bHasStoredWeapons;         // 0xB0
    s32 m_bHasCam;                   // 0xB4
    s32 m_bFading;                   // 0xB8
    CCutsceneData* m_pData;          // 0xBC

    inline bool IsRunning(void) const { return m_bRunning != 0; }
    inline bool UseLodMultiplier(void) const { return unk_24 != 0; }

    CCutsceneMgr() __asm__("FUN_00280028");
    void Destroy(u32 flags) __asm__("FUN_002800c0");
    void Initialise(s32 archiveHandle) __asm__("FUN_00280138");
    void LoadAnimationUncompressed(const char* name) __asm__("FUN_00280160");
    CObject* GetCutsceneObject(s32 index) __asm__("FUN_002804b0");

    void StoreAndClearPlayerWeapons(void);
    void RestorePlayerWeapons(void);
    void DrawBorders(void);
};

#endif
