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
    u8 m_pad10[4];
    void* m_pUnk14;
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

struct CFrontendPage {
    const char* m_szName;    // 0x00
    u8 m_pad04[0x40];        // 0x04..0x43
    s32 m_nLayout;           // 0x44
};

struct CMenuManager {
    void* m_masterPage;      // 0x00
    void** m_pagesBegin;     // 0x04
    void** m_pagesEnd;       // 0x08
    void* m_unk0C;           // 0x0C
    void** m_pagesCap;       // 0x10
    void** m_mpPagesBegin;   // 0x14
    void** m_mpPagesEnd;     // 0x18
    void* m_unk1C;           // 0x1C
    void** m_mpPagesCap;     // 0x20
    s8 m_activePage;         // 0x24
    s8 m_activeMpPage;       // 0x25
    u8 m_pad26[2];           // 0x26
    s32 m_unk28;             // 0x28
    s32 m_unk2C;             // 0x2C
    s32 m_unk30[3];          // 0x30
    s32 m_unk3C;             // 0x3C
    s32 m_bActive;           // 0x40
    s32 m_bTxdLoaded;        // 0x44
    s32 m_bMpTxdLoaded;      // 0x48
    s32 m_unk4C;             // 0x4C
    s32 m_unk50;             // 0x50
    s32 m_unk54;             // 0x54
    s32 m_unk58;             // 0x58
    s32 m_unk5C;             // 0x5C
    s32 m_unk60;             // 0x60
    const char* m_unk64;     // 0x64
    s32 m_unk68;             // 0x68
    s32 m_txdSlot;           // 0x6C
    s32 m_unk70;             // 0x70
    s32 m_unk74;             // 0x74
    s32 m_unk78;             // 0x78
    s32 m_unk7C;             // 0x7C
    s32 m_unk80;             // 0x80
    u8 m_unk84;              // 0x84
    u8 m_pad85[3];           // 0x85
    s32 m_unk88;             // 0x88
};

#endif
