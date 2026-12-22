#ifndef CANIMMANAGER_H
#define CANIMMANAGER_H

#include "common.h"

struct CAnimBlock {
    /* 0x00 */ char m_name[20];
    /* 0x14 */ s32 m_bLoaded;
    /* 0x18 */ u8 m_pad18[4];
    /* 0x1C */ s32 m_firstIndex;
    /* 0x20 */ s32 m_numAnims;
    /* 0x24 */ u8 m_pad24[0x0C];
};

struct CAnimBlendHierarchy;
struct CAnimBlendAssociation;

// Per-assoc-group metadata stored inline at the start of CAnimManagerData.
struct CAnimAssocDefinition {
    char m_szName[0x18];        // 0x00
    char m_szBlockName[0x14];   // 0x18
    u32 m_nUnk2C;               // 0x2C
    u32 m_nUnk30;               // 0x30
}; // 0x34

struct CAnimBlendAssocGroup {
    CAnimBlock* m_pAnimBlock;                // 0x00
    CAnimBlendAssociation* m_pAssocList;     // 0x04
    u32 m_nNumAssociations;                  // 0x08
    u32 m_nFirstAnimId;                      // 0x0C
    u32 m_nGroupId;                          // 0x10

    CAnimBlendAssociation* GetAnimation(s32 animId) __asm__("FUN_001cf9d0");
    CAnimBlendAssociation* CopyAnimation(s32 animId) __asm__("FUN_001cfa90");
}; // 0x14

struct CAnimManagerData {
    /* 0x00000 */ CAnimAssocDefinition m_aAnimAssocDefinitions[1266];
    /* 0x10128 */ u8 m_pad10128[0x14];
    /* 0x1013C */ CAnimBlendHierarchy* m_pAnimations;
    /* 0x10140 */ CAnimBlock* m_animBlocks;
    /* 0x10144 */ u8 m_pad10144[4];
    /* 0x10148 */ s32 m_numAnimBlocks;
    /* 0x1014C */ CAnimBlendAssocGroup* m_pAnimAssocGroups;
};

class CAnimManager {
public:
    /* 0x00 */ u8 m_pad00[0x0C];
    /* 0x0C */ CAnimManagerData* m_pData;
    /* 0x10 */

    void Init(CAnimManagerData* pData) __asm__("FUN_00224d80");
    CAnimBlock* GetAnimationBlock(const char* name) __asm__("FUN_00224d90");
    s32 GetAnimationBlockIndex(const char* name) __asm__("FUN_00224e48");
    CAnimBlendHierarchy* GetAnimation(const char* name, CAnimBlock* animBlock) __asm__("FUN_00224ea0");
    const char* GetAnimGroupName(s32 groupId) __asm__("FUN_00224f48");
    CAnimBlendAssociation* CreateAnimAssociation(s32 groupId, s32 animId) __asm__("FUN_00224f60");
    CAnimBlendAssociation* GetAnimAssociation(s32 groupId, s32 animId) __asm__("FUN_00224f98");
    CAnimBlendAssociation* AddAnimation(void* clump, s32 groupId, s32 animId) __asm__("FUN_00224fd0");
    CAnimBlendAssociation* AddAnimationAndSync(void* clump, CAnimBlendAssociation* syncanim,
                                               s32 groupId, s32 animId) __asm__("FUN_002250a0");
    CAnimBlendAssociation* BlendAnimation(void* clump, s32 groupId, s32 animId,
                                          f32 delta) __asm__("FUN_00225148");

    inline CAnimBlock* GetAnimBlock(s32 animGroup) {
        return &m_pData->m_animBlocks[animGroup];
    }
};

#endif /* CANIMMANAGER_H */
