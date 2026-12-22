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

struct CAnimManagerData {
    /* 0x00000 */ u8 m_pad[0x1013C];
    /* 0x1013C */ CAnimBlendHierarchy* m_pAnimations;
    /* 0x10140 */ CAnimBlock* m_animBlocks;
    /* 0x10144 */ u8 m_pad10144[4];
    /* 0x10148 */ s32 m_numAnimBlocks;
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

    inline CAnimBlock* GetAnimBlock(s32 animGroup) {
        return &m_pData->m_animBlocks[animGroup];
    }
};

#endif /* CANIMMANAGER_H */
