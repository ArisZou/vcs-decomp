#ifndef FRONTEND_XTRA_H
#define FRONTEND_XTRA_H

#include "common.h"
#include "CRGBA.h"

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
    s32 m_nType;               // 0x2C (option id)
    s32 m_nValueType;          // 0x30 (0 = numeric, 1 = string)
    u8 m_pad34[0x20];          // 0x34..0x53
    CRGBA32 m_cHighlightColor; // 0x54
    u8 m_pad58[0x08];          // 0x58..0x5F
    u32 m_nFlagMask;           // 0x60
    u8 m_pad64[0x04];          // 0x64
    u16 m_nUnk68;              // 0x68
    u8 m_pad6A[0x72];          // 0x6A
    FXString* m_pItemsBegin;   // 0xDC
    FXString* m_pItemsEnd;     // 0xE0
    u8 m_padE4[0x04];          // 0xE4
    FXString* m_pItemsCap;     // 0xE8
    u8 m_nItemCount;           // 0xEC
    u8 m_nSelected;            // 0xED
    u8 m_nPrevSelected;        // 0xEE

    void Render() __asm__("FUN_002f0918");
    void RenderHighlighted() __asm__("FUN_002f0950");
    void SelectNext() __asm__("FUN_002f09b0");
    void SelectPrev() __asm__("FUN_002f0a10");
    void RefreshValueFromOption() __asm__("FUN_002f0a68");
};

struct CFrontendWidgetVector {
    u32* m_begin;            // 0x00
    u32* m_end;              // 0x04
    u32 m_pad08;             // 0x08
    u32* m_capacity;         // 0x0C
};

class CFrontendScrollList : public CFrontendWidget {
public:
    u8 m_pad2C[0xB0];              // 0x2C..0xDB
    s32 m_nOrientation;            // 0xDC
    s32 m_nListType;               // 0xE0
    f32 m_fScrollOffset;           // 0xE4
    f32 m_fScrollSpeed;            // 0xE8
    f32 m_fScrollAccel;            // 0xEC
    s32 m_nLineSpacing;            // 0xF0
    s32 m_nItemCount;              // 0xF4
    CFrontendWidgetVector m_vecItemWidths;     // 0xF8..0x107
    CFrontendWidgetVector m_vecItemHeights;    // 0x108..0x117
    u8 m_nRowHeight;               // 0x118
    u8 m_pad119[3];                // 0x119..0x11B
    CFrontendWidgetVector m_vecItemLineCounts; // 0x11C..0x12B
};

#endif
