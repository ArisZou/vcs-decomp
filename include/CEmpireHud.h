#ifndef CEMPIREHUD_H
#define CEMPIREHUD_H

#include "common.h"
#include "CRect.h"
#include "CRGBA.h"
#include "C3dMarkers.h"

class CEmpireHudObject;
class CEmpireHudNetObject;
struct EmpireHudEntry;
struct EmpireHudSubEntry;
class CEmpireHudList;
struct CSprite2d;
struct CEmpireHudNetState;

extern "C" {
    extern void* D_0048A2A0;
    extern u8 D_0048F110[];
    extern u8 D_0048F188[];
    extern u8 D_0048F210[];
    extern u8 D_007094E8[];
    extern u8 D_0051F420[];
    extern u8* D_006EDF34;
    extern u8 D_004CD030[];
    extern const char D_00499148[];
    extern const char D_00499150[];
    extern const char D_00499158[];
    extern const char D_00499160[];

    void FUN_0045f180(const char* msg);
    void FUN_004604f0(void) __attribute__((noreturn));
    void FUN_0045cfb8(void* dst, s32 val, s32 size);
    void* FUN_002bd148(s32 size);
    void* FUN_002bb658(void);
    void* FUN_002bc730(void* heap, s32 size);
    void FUN_002bc9f8(void* heap, void* ptr);
    void FUN_0046fe48(void* dst, const void* src, s32 len);
    void FUN_00470d40(void* str, const char* src);
    s32 FUN_002206f0(const char* path);
    s32 FUN_00220750(s32 fp);
    s32 FUN_00220778(s32 fp, void* buf, s32 size);
    void FUN_00220710(s32 fp);
    void FUN_003cc030(u32 size);
    void FUN_003a5f60(void* buf, s32 txdIndex);
    void* FUN_003e68e0(s32 size);
    void* FUN_0024ebc8(void* mem, s32 modelIndex, s32 createdBy);
    void FUN_00346d08(void* self);
    void FUN_003470f0(void* self);
    void FUN_0038e1f8(void* self);
    void FUN_0038f5c0(void* self, CNetMarkerId id, void* state);
    void* FUN_00102f18(void* mem, s32 unk80);
    void FUN_00103290(CEmpireHudNetObject* self);
    s32 FUN_00103650(void* self, void* a1, s32 a2, s32 a3, s32 a4);
    void FUN_001036e0(void* self, s32 a1, s32 a2, s32 a3, u32* buf);
    void FUN_00103818(void* self, void* a1, s32 a2, u32* buf);
    CEmpireHudObject* FUN_00103bd8(CEmpireHudObject* self, CEmpireHudNetObject* netObj = NULL);
    void* FUN_0038e928(void* self, CNetMarkerId* id);
    void* FUN_0038e9f8(void* self, CNetMarkerId* id, u8* outBuf);
    void FUN_00104bd0(CEmpireHudList* self, EmpireHudEntry* entry);
    void FUN_00104d70(CEmpireHudList* self, EmpireHudEntry* entry, EmpireHudSubEntry* sub);
    void FUN_00104f88(CEmpireHudList* self, EmpireHudEntry* entry, EmpireHudSubEntry* sub);
    void FUN_001072b8(void* a, void* b);
    s32 FUN_003a5830(const char* name);
    void FUN_003a5a30(s32 txdIndex);
    void FUN_003a5ad8(s32 txdIndex);
    void FUN_003a5b40(void);
    void FUN_003a5b68(void);
    CSprite2d* FUN_003dfb58(CSprite2d* self);
    void FUN_003dfb68(CSprite2d* self, u32 __in_chrg);
    void FUN_003dfbc8(CSprite2d* self, const char* name);
    void FUN_003dff20(CSprite2d* self, CRect* rect, CRGBA* col);
    void* FUN_003fb340(void* mem);
    void* FUN_003fb1a8(void* text, const void* key);
    void FUN_003f3d10(void* str, s32 x, s32 y);
    void FUN_003f3c30(void);
    void FUN_003f4000(s32 style);
    void FUN_003f4020(CRGBA* col);
    void FUN_003f4050(CRect* rect);
    void FUN_003f40b0(f32 scale);
    f32 FUN_003f4138(void);
    void FUN_003f41e0(s32 justify);
    s32 FUN_003f4280(void* str, s32 x, s32 y, CRect* rect, s32 unk);
    void FUN_003f43b8(s32 enable, CRGBA* col);
    void FUN_003f4450(s32 enable, CRGBA* col);
    CRect* FUN_0017a7e8(CRect* r);
    CRect* FUN_0017a818(CRect* r, f32 left, f32 bottom, f32 right, f32 top);
    void FUN_00175408(s32 x, s32 y, s32 w, s32 h);
    void FUN_001050a0(void* self, void* a1, s32 a2, EmpireHudSubEntry* sub);
    void FUN_001065d0(void* self, const CRect* rect, s32 pad, const CRGBA* rgba);
    void FUN_00106658(CEmpireHudList* self, EmpireHudEntry* entry, EmpireHudSubEntry* sub);
    void FUN_003af9b8(void* a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7);
    void FUN_002bf1d8(f32 x1, f32 y1, f32 x2, f32 y2, CRect* out);
    void FUN_003287d8(CRGBA* col, u8 r, u8 g, u8 b, u8 a);
    void FUN_003e0b10(CRect* r, CRGBA* col, s32 bScale);
}

struct EmpireHudSubEntry {
    s32 m_nUnk00;   // 0x00
    void* m_pStr04; // 0x04
    s32 m_nId;      // 0x08
    s32 m_nUnk0C;   // 0x0C
    s32 m_nUnk10;   // 0x10
    s32 m_nUnk14;   // 0x14
    s32 m_nUnk18;   // 0x18
    f32 m_fUnk1C;   // 0x1C
    CRGBA m_cUnk20; // 0x20
    s8 m_nUnk24;    // 0x24
    CRGBA m_cUnk25; // 0x25
    s8 m_nCount29;  // 0x29
    u8 m_pad2A[2];
    s32 m_nUnk2C;   // 0x2C
    s16 m_nUnk30;   // 0x30
    s16 m_nUnk32;   // 0x32
    s32 m_aUnk34[6]; // 0x34..0x4B (size 0x4C)
};

struct EmpireHudEntry {
    s32 m_nUnk00;
    s32 m_nX;
    s32 m_nY;
    s32 m_nW;
    s32 m_nH;
    s32 m_nUnk14;
    CRGBA m_cUnk18;
    CRGBA m_cUnk1C;
    EmpireHudSubEntry* m_pSubBegin; // 0x20
    EmpireHudSubEntry* m_pSubEnd;   // 0x24
    s32 m_nUnk28;
    s32 m_nUnk2C;
};

struct EmpireHudFindResult {
    EmpireHudSubEntry* m_pSub;
    u32 m_nIndex;

    EmpireHudFindResult() : m_pSub(0), m_nIndex(0) {}
};

struct EmpireHudEntryVec {
    EmpireHudEntry** m_pBegin;
    EmpireHudEntry** m_pEnd;
    EmpireHudEntry** m_pCap;

    inline u32 Size() const {
        return (u32)(m_pEnd - m_pBegin);
    }

    inline EmpireHudEntry* At(u32 index) {
        if (index >= Size()) {
            FUN_0045f180(D_00499150);
            FUN_004604f0();
        }
        return m_pBegin[index];
    }
};

class CEmpireHudList {
public:
    u8 m_pad00[8];
    void* m_pVtable;
    EmpireHudEntry** m_pBegin;
    EmpireHudEntry** m_pEnd;
    u8 m_pad14[4];
    u32 m_nUnk18;
    u32 m_nUnk1C;
    f32 m_fScaleX;
    f32 m_fScaleY;
    s32 m_nUnk28;

    inline EmpireHudEntryVec* Vec() {
        return (EmpireHudEntryVec*)&m_pBegin;
    }

    inline EmpireHudEntry* GetEntry(u32 index) {
        if (index >= (u32)(m_pEnd - m_pBegin)) {
            FUN_0045f180(D_00499150);
            FUN_004604f0();
        }
        EmpireHudEntry** p = m_pBegin;
        EmpireHudEntry** q = p + index;
        return *q;
    }
};

struct CEmpireHudUnk88 {
    u8 m_pad00[0x50];
    void* m_pUnk50;
    u8 m_pad54[2];
    s16 m_nUnk56;
};

class CEmpireHudObject {
public:
    u8 m_pad00[0x5C];
    void* m_pVtable;
    u8 m_pad60[0x88 - 0x60];
    CEmpireHudUnk88* m_pUnk88;
    u8 m_pad8C[0xD0 - 0x8C];
    u32 m_aUnkD0[10];
    u8 m_padF8[0x17C - 0xF8];
    s32 m_nType;
};

struct CEmpireHudUnk78 {
    u8 m_pad00[0x118];
    f32 m_aUnk118[4];           // 0x118..0x127
    u8 m_pad128[0x28C - 0x128];
    u8 m_nUnk28C;               // 0x28C
};

struct CEmpireHudString {
    s32 m_nUnk00;
    void* m_pData;
};

class CEmpireHudNetObject {
public:
    u8 m_pad00[0x04];
    u8 m_nUnk04;                // 0x04
    u8 m_pad05[0x0A - 0x05];
    CNetMarkerId m_markerId0A;  // 0x0A..0x0D
    u8 m_pad0E[0x18 - 0x0E];
    CNetMarkerId* m_pCurMarkerId; // 0x18
    u8 m_pad1C[0x78 - 0x1C];
    CEmpireHudUnk78* m_pUnk78;  // 0x78
    u8 m_pad7C[4];
    s32 m_nUnk80;               // 0x80
    void** m_pVtable;           // 0x84
    CEmpireHudObject* m_pHudObject; // 0x88
    u8 m_pad8C[4];
    u64 m_nUnk90;               // 0x90
    u8 m_pad98[0xF8 - 0x98];
    f32 m_aUnkF8[4];            // 0xF8..0x107
};

struct CSprite2d {
    void* m_pTexture;
};

struct CEmpireHudNetState {
    u8 m_pad00[0x2A0];
    f32 m_aUnk2A0[3];           // 0x2A0..0x2AB
    u8 m_pad2AC[0x2B0 - 0x2AC];
};

struct CEmpireHudNetPacket {
    u16 m_nCursor;              // 0x00

    inline void WriteU8(u8 v) {
        u16 pos = m_nCursor;
        m_nCursor = pos + 1;
        ((u8*)this)[pos] = v;
    }

    inline void WriteU32(u32 v) {
        u16 low = (u16)(v & 0xFFFF);
        u32 high = v >> 16;
        u8 b3 = (u8)(high >> 8);
        WriteU8((u8)low);
        WriteU8((u8)(low >> 8));
        WriteU8((u8)high);
        WriteU8(b3);
    }
};

#endif /* CEMPIREHUD_H */
