#ifndef FRONTEND_MENU_H
#define FRONTEND_MENU_H

#include "common.h"
#include "CVector.h"

class CMenuWidget {
public:
    u8 m_pad00[8];
    u8 m_nType;
    u8 m_pad09[3];
    void* m_pOwner;
    u8 m_pad10[8];
    u32 m_nId;
    u8 m_pad1C[0x14];
    CVectorPad m_vec;
    u32 m_nState;
    u8 m_pad44[0xC];
    union {
        u64 m_nFlags;
        f32 m_fValue;
    };
};

#endif
