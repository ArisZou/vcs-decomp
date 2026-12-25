#ifndef CANIMMANAGER_H
#define CANIMMANAGER_H

#include "common.h"

struct CAnimBlock {
    /* 0x00 */ char m_name[20];
    /* 0x14 */ s32 m_bLoaded;
    /* 0x18 */ s16 m_nRefCount;
    /* 0x1A */ u8 m_pad1A[2];
    /* 0x1C */ s32 m_firstIndex;
    /* 0x20 */ s32 m_numAnims;
    /* 0x24 */ void* m_pAnimBuffer;
    /* 0x28 */ u8 m_pad28[8];
}; // 0x30

struct CAnimBlendHierarchy;
struct CAnimBlendAssociation;

// Per-assoc-group metadata stored inline at the start of CAnimManagerData.
struct CAnimAssocDefinition {
    char m_szName[0x18];        // 0x00
    char m_szBlockName[0x14];   // 0x18
    u32 m_nFirstAnimId;         // 0x2C
    u32 m_nNumAnims;            // 0x30
}; // 0x34

// Per-animation descriptor stored inline in CAnimManagerData.
struct CAnimAssocDesc {
    u32 m_nAnimId;              // 0x00
    char m_szName[0x30];        // 0x04
    u32 m_nFlags;               // 0x34
}; // 0x38

struct CAnimBlendAssocGroup {
    CAnimBlock* m_pAnimBlock;                // 0x00
    CAnimBlendAssociation* m_pAssocList;     // 0x04
    u32 m_nNumAssociations;                  // 0x08
    u32 m_nFirstAnimId;                      // 0x0C
    u32 m_nGroupId;                          // 0x10

    CAnimBlendAssociation* GetAnimation(s32 animId) __asm__("FUN_001cf9d0");
    CAnimBlendAssociation* CopyAnimation(s32 animId) __asm__("FUN_001cfa90");
    void CreateAssociations(const char* blockName, void* clump, s32 numAssocs) __asm__("FUN_001cf610");
    void DestroyAssociations() __asm__("FUN_001cf848");
}; // 0x14

struct CAnimManagerData {
    /* 0x00000 */ CAnimAssocDefinition m_aAnimAssocDefinitions[200];
    /* 0x028A0 */ CAnimAssocDesc m_aAnimAssocDescs[990];
    /* 0x10130 */ s32 m_numAnimAssocGroups;
    /* 0x10134 */ s32 m_numAnimDefs;
    /* 0x10138 */ s32 m_nUnk10138;
    /* 0x1013C */ CAnimBlendHierarchy* m_pAnimations;
    /* 0x10140 */ CAnimBlock* m_animBlocks;
    /* 0x10144 */ s32 m_nUnk10144;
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
    void CreateAnimAssocGroups() __asm__("FUN_00225378");
    void RemoveAnimBlock(s32 block) __asm__("FUN_00225610");
    void AddAnimBlockRef(s32 block) __asm__("FUN_00225888");
    void RemoveAnimBlockRef(s32 block) __asm__("FUN_002258b8");
    void RemoveAnimBlockRefWithoutDelete(s32 block) __asm__("FUN_00225910");
    s32 GetNumRefsToAnimBlock(s32 block) __asm__("FUN_00225940");

    inline CAnimBlock* GetAnimBlock(s32 animGroup) {
        return &m_pData->m_animBlocks[animGroup];
    }
};

extern "C" {
    extern CAnimManager* gAnimManager __asm__("D_0048F048");
}

#endif /* CANIMMANAGER_H */
