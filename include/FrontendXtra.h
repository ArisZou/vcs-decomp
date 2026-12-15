#ifndef FRONTEND_XTRA_H
#define FRONTEND_XTRA_H

#include "common.h"

struct TiXmlNode;

// 16-byte string object used by frontend widgets (SGI STL std::string layout).
struct FXString {
    char* m_pBegin;   // 0x0
    char* m_pEnd;     // 0x4
    char* m_pUnk8;    // 0x8
    char* m_pCap;     // 0xC
};

class CFrontendWidget {
public:
    FXString m_name;    // 0x00..0x0F
    s32 m_x;            // 0x10
    s32 m_y;            // 0x14
    s32 m_w;            // 0x18
    s32 m_h;            // 0x1C
    f32 m_fAlpha;       // 0x20
    u32 m_bVisible;     // 0x24
    void** m_vtable;    // 0x28

    CFrontendWidget() __asm__("FUN_00279ab8");
    void Destroy(u32 flags) __asm__("FUN_00279b20");
    s32 LoadFromXml(TiXmlNode* xmlNode);
};

class CFrontendXtraWidget : public CFrontendWidget {
public:
    s32 m_nType;             // 0x2C
    u8 m_pad30[0x30];        // 0x30
    u32 m_nFlagMask;         // 0x60
    u8 m_pad64[0x04];        // 0x64
    u16 m_nUnk68;            // 0x68
    u8 m_pad6A[0x72];        // 0x6A
    FXString* m_pItemsBegin; // 0xDC
    FXString* m_pItemsEnd;   // 0xE0
    u8 m_padE4[0x04];        // 0xE4
    FXString* m_pItemsCap;   // 0xE8
    u8 m_nItemCount;         // 0xEC
    u8 m_nSelected;          // 0xED
    u8 m_nPrevSelected;      // 0xEE
};

#endif
