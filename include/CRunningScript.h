#ifndef CRUNNINGSCRIPT_H
#define CRUNNINGSCRIPT_H

#include "common.h"

struct CScriptCommandDef {
    u8 m_nPad00[0xB0];
    const char* m_pNameA;
    const char* m_pNameB;
};

struct CScriptCommandParam {
    u16 m_nSize;
    u8 m_nCommand;
    u8 m_nPad03;
    s32 m_nParam0;
    u32 m_nParam1;
} __attribute__((packed));

class CRunningScript {
public:
    u8 pad00[0x10];
    u32 m_nIp;
    u8 pad14[0x1F2];
    u16 m_nAndOrState;
    u8 pad208;
    u8 m_bCondResult;
    u8 m_bIsMissionScript;
    u8 pad20B;
    u8 m_bNotFlag;

    inline void UpdateCompareFlag(bool flag) {
        if (m_bNotFlag) {
            flag = !flag;
        }
        if (m_nAndOrState == 0) {
            m_bCondResult = flag;
            return;
        }
        if (m_nAndOrState-- <= 8) {
            m_bCondResult = m_bCondResult && flag;
            return;
        }
        m_bCondResult = m_bCondResult ? 1 : (u8)flag;
        if (m_nAndOrState < 21) {
            m_nAndOrState = 0;
        }
    }
};

#endif
