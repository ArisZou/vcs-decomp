#ifndef CDMACHAIN_H
#define CDMACHAIN_H

#include "common.h"

class CDmaChain {
public:
    /* 0x00 */ void* m_pData;
    /* 0x04 */ s32   m_nCount;
};

#endif /* CDMACHAIN_H */
