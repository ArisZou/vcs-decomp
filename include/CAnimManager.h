#ifndef CANIMMANAGER_H
#define CANIMMANAGER_H

#include "common.h"

struct CAnimBlock {
    /* 0x00 */ char m_name[20];
    /* 0x14 */ s32 m_bLoaded;
    /* 0x18 */ u8 m_pad18[0x18];
};

struct CAnimManagerData {
    /* 0x00000 */ u8 m_pad[0x10140];
    /* 0x10140 */ CAnimBlock* m_animBlocks;
};

class CAnimManager {
public:
    /* 0x00 */ u8 m_pad00[0x0C];
    /* 0x0C */ CAnimManagerData* m_pData;
    /* 0x10 */

    inline CAnimBlock* GetAnimBlock(s32 animGroup) {
        return &m_pData->m_animBlocks[animGroup];
    }
};

#endif /* CANIMMANAGER_H */
