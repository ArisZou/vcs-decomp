#ifndef CEMPIREHUD_H
#define CEMPIREHUD_H

#include "common.h"
#include "CRect.h"
#include "CRGBA.h"
#include "C3dMarkers.h"
#include "CMatrix.h"

class CEmpireHudObject;
class CEmpireHudNetObject;
struct EmpireHudEntry;
struct EmpireHudSubEntry;
class CEmpireHudList;
struct CSprite2d;
struct CEmpireHudNetState;
struct CEmpireHudNetSource;
struct CEmpireHudNetPacket;

extern "C" {
    extern void* gTextObject __asm__("D_0048A2A0");
    extern u8 D_0048F110[];
    extern u8 D_0048F188[];
    extern u8 D_0048F1F0[];
    extern u8 D_0048F200[];
    extern u8 D_0048F210[];
    extern u8 D_0048F378[];
    extern u8 D_007094E8[];
    extern u8 gStreamingHeap[] __asm__("D_0051F420");
    extern u8* gNetworkSession __asm__("D_006EDF34");
    extern s16 D_006EDF24;
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern u8 gEmptyString[] __asm__("D_004CD030");
    extern const char D_00499148[];
    extern const char D_00499150[];
    extern const char D_00499158[];
    extern const char D_00499160[];

    void FUN_0045f180(const char* msg);
    void FUN_004604f0(void) __attribute__((noreturn));
    void ZeroMemory(void* dst, s32 val, s32 size) __asm__("FUN_0045cfb8");
    void* AllocMemory(s32 size) __asm__("FUN_002bd148");
    void FreeMemory(void* ptr) __asm__("FUN_002bd1a8");
    void* GetMainHeap(void) __asm__("FUN_002bb658");
    void* HeapAlloc(void* heap, s32 size) __asm__("FUN_002bc730");
    void HeapFree(void* heap, void* ptr) __asm__("FUN_002bc9f8");
    void* MemMoveBytes(void* dst, const void* src, s32 size) __asm__("FUN_0045cebc");
    void* StlPoolAlloc(u32 size) __asm__("FUN_0046fc98");
    void StlPoolFree(void* ptr, u32 size) __asm__("FUN_0046fcf0");
    void FUN_0046f8c0(void* dst, void* str, s32 len);
    void String_Assign(void* dst, const void* src, s32 len) __asm__("FUN_0046fe48");
    void FUN_00470d40(void* str, const char* src);
    void RGBA_Make(CRGBA* col, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_00470e40");
    s32 CFileMgr_OpenFile(const char* path) __asm__("FUN_002206f0");
    s32 FileGetSize(s32 fp) __asm__("FUN_00220750");
    s32 FileRead(s32 fp, void* buf, s32 size) __asm__("FUN_00220778");
    void FileClose(s32 fp) __asm__("FUN_00220710");
    void CStreaming_MakeSpaceFor(u32 size) __asm__("FUN_003cc030");
    void FUN_003a5f60(void* buf, s32 txdIndex);
    void* CVehicle_NewFromPool(s32 size) __asm__("FUN_003e68e0");
    void* CBmx_Construct(void* mem, s32 modelIndex, s32 createdBy) __asm__("FUN_0024ebc8");
    void FUN_00346d08(void* self);
    void FUN_003470f0(void* self);
    void FUN_0038e1f8(void* self);
    void FUN_0038f5c0(void* self, CNetMarkerId id, void* state);
    void* FUN_00102f18(void* mem, s32 unk80);
    void FUN_00103290(CEmpireHudNetObject* self);
    s32 EmpireHudNetObject_ProcessStateUpdate(CEmpireHudNetObject* self, CEmpireHudNetPacket* packet, CNetMarkerId* idA, CNetMarkerId* idB) __asm__("FUN_001034c8");
    s32 EmpireHudNetObject_WriteStateDelta(CEmpireHudNetObject* self, CEmpireHudNetPacket* packet, const CEmpireHudNetState* stateA, const CEmpireHudNetState* stateB, s32 seqDelta) __asm__("FUN_00103650");
    void EmpireHudCompareStates(CEmpireHudNetObject* self, const CEmpireHudNetState* stateA, const CEmpireHudNetState* stateB, s32 seqDelta, u32* diff) __asm__("FUN_001036e0");
    void EmpireHudWriteStatePacket(CEmpireHudNetObject* self, CEmpireHudNetPacket* packet, const CEmpireHudNetState* state, const u32* diff) __asm__("FUN_00103818");
    CEmpireHudObject* EmpireHudObject_Init(CEmpireHudObject* self, CEmpireHudNetObject* netObj = NULL) __asm__("FUN_00103bd8");
    void EmpireHudObject_ProcessUpdate(CEmpireHudObject* self) __asm__("FUN_00103c48");
    void* FUN_0038e928(void* self, CNetMarkerId* id);
    void* FUN_0038e9f8(void* self, CNetMarkerId* id, u8* outBuf);
    CEmpireHudList* EmpireHudList_Init(CEmpireHudList* self) __asm__("FUN_00104720");
    void EmpireHudList_Clear(CEmpireHudList* self) __asm__("FUN_00104988");
    void EmpireHudList_Render(CEmpireHudList* self) __asm__("FUN_00104af8");
    void EmpireHudList_RenderEntry(CEmpireHudList* self, EmpireHudEntry* entry) __asm__("FUN_00104bd0");
    void EmpireHudList_RenderSubEntryBackground(CEmpireHudList* self, EmpireHudEntry* entry, EmpireHudSubEntry* sub) __asm__("FUN_00104d70");
    void EmpireHudList_RenderSubEntry(CEmpireHudList* self, EmpireHudEntry* entry, EmpireHudSubEntry* sub) __asm__("FUN_00104f88");
    void CClumpModelInfo_FillFrameArray(void* a, void* b) __asm__("FUN_001072b8");
    s32 CTxdStore_FindTxdSlot(const char* name) __asm__("FUN_003a5830");
    void FUN_003a5a30(s32 txdIndex);
    void FUN_003a57c8(const char* name);
    void FUN_00367340(void* self);
    void CColPoint_Assign(void* dst, const void* src) __asm__("FUN_00108d58");
    void CTxdStore_SetCurrentTxd(s32 txdIndex) __asm__("FUN_003a5ad8");
    void CTxdStore_PushCurrentTxd(void) __asm__("FUN_003a5b40");
    void CTxdStore_PopCurrentTxd(void) __asm__("FUN_003a5b68");
    CSprite2d* CSprite2d_ctor(CSprite2d* self) __asm__("FUN_003dfb58");
    void CSprite2d_dtor(CSprite2d* self, u32 __in_chrg) __asm__("FUN_003dfb68");
    void CSprite2d_SetTexture(CSprite2d* self, const char* name) __asm__("FUN_003dfbc8");
    void CSprite2d_Draw(CSprite2d* self, CRect* rect, CRGBA* col) __asm__("FUN_003dff20");
    void* CText_Construct(void* mem) __asm__("FUN_003fb340");
    void* Text_Get(void* text, const void* key) __asm__("FUN_003fb1a8");
    void Font_PrintString(void* str, s32 x, s32 y) __asm__("FUN_003f3d10");
    void Font_Reset(void) __asm__("FUN_003f3c30");
    void Font_SetStyle(s32 style) __asm__("FUN_003f4000");
    void Font_SetColor(CRGBA* col) __asm__("FUN_003f4020");
    void Font_DrawRect(CRect* rect) __asm__("FUN_003f4050");
    void Font_SetScale(f32 scale) __asm__("FUN_003f40b0");
    f32 Font_GetHeight(void) __asm__("FUN_003f4138");
    void Font_SetJustify(s32 justify) __asm__("FUN_003f41e0");
    s32 Font_GetStringWidth(void* str, s32 x, s32 y, CRect* rect, s32 unk) __asm__("FUN_003f4280");
    void FUN_003f43b8(s32 enable, CRGBA* col);
    void FUN_003f4450(s32 enable, CRGBA* col);
    CRect* FUN_0017a7e8(CRect* r);
    CRect* Rect_Set(CRect* r, f32 left, f32 bottom, f32 right, f32 top) __asm__("FUN_0017a818");
    void Timer2_SetScissorRect(s32 x, s32 y, s32 w, s32 h) __asm__("FUN_00175408");
    void EmpireHudList_FormatText(CEmpireHudList* self, void* format, void* outBuf, EmpireHudSubEntry* sub) __asm__("FUN_001050a0");
    void EmpireHudList_RenderSubEntrySprite(CEmpireHudList* self, EmpireHudEntry* entry, EmpireHudSubEntry* sub) __asm__("FUN_00106658");
    void FUN_003af9b8(void* a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7);
    void CRect_Init(f32 x1, f32 y1, f32 x2, f32 y2, CRect* out) __asm__("FUN_002bf1d8");
    void SetRGBA(CRGBA* col, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_003287d8");
    void CSprite2d_DrawRect(CRect* r, CRGBA* col, s32 bScale) __asm__("FUN_003e0b10");
    f32 FUN_003e6b68(f32 denom, s32 type, f32* a, f32* b);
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

    inline void CopyFrom(const EmpireHudSubEntry& src) {
        FUN_0046f8c0(this, src.m_pStr04, src.m_nUnk00);
        m_nId = src.m_nId;
        m_nUnk0C = src.m_nUnk0C;
        m_nUnk10 = src.m_nUnk10;
        m_nUnk14 = src.m_nUnk14;
        m_nUnk18 = src.m_nUnk18;
        m_fUnk1C = src.m_fUnk1C;
        m_cUnk20 = src.m_cUnk20;
        m_nUnk24 = src.m_nUnk24;
        m_cUnk25 = src.m_cUnk25;
        m_nCount29 = src.m_nCount29;
        m_nUnk2C = src.m_nUnk2C;
        m_nUnk30 = src.m_nUnk30;
        m_nUnk32 = src.m_nUnk32;
        for (s32 i = 0; i < 6; i++) {
            m_aUnk34[i] = src.m_aUnk34[i];
        }
    }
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
    EmpireHudSubEntry* m_pSubCap;   // 0x2C

    inline void PushBackSub(const EmpireHudSubEntry& sub) {
        if (m_pSubEnd == m_pSubCap) {
            u32 oldSize = (u32)(m_pSubEnd - m_pSubBegin);
            u32 grow = oldSize != 0 ? oldSize : 1;
            u32 newCap = oldSize + grow;
            EmpireHudSubEntry* newBuf;
            if (newCap == 0) {
                newBuf = NULL;
            } else {
                u32 bytes = newCap * sizeof(EmpireHudSubEntry);
                if (bytes < 0x101) {
                    newBuf = (EmpireHudSubEntry*)StlPoolAlloc(bytes);
                } else {
                    newBuf = (EmpireHudSubEntry*)AllocMemory(bytes);
                }
            }
            EmpireHudSubEntry* newEnd = newBuf;
            for (EmpireHudSubEntry* p = m_pSubBegin; p != m_pSubEnd; p++, newEnd++) {
                if (newEnd != NULL) {
                    newEnd->CopyFrom(*p);
                }
            }
            if (newEnd != NULL) {
                newEnd->CopyFrom(sub);
            }
            newEnd++;
            for (EmpireHudSubEntry* p = m_pSubBegin; p != m_pSubEnd; p++) {
                if (p->m_pStr04 != (void*)gEmptyString) {
                    HeapFree(GetMainHeap(), p->m_pStr04);
                }
            }
            if (m_pSubBegin != NULL) {
                u32 oldBytes = (u32)(m_pSubCap - m_pSubBegin) * sizeof(EmpireHudSubEntry);
                if (oldBytes < 0x101) {
                    StlPoolFree(m_pSubBegin, oldBytes);
                } else {
                    FreeMemory(m_pSubBegin);
                }
            }
            m_pSubBegin = newBuf;
            m_pSubEnd = newEnd;
            m_pSubCap = newBuf + newCap;
        } else {
            if (m_pSubEnd != NULL) {
                m_pSubEnd->CopyFrom(sub);
            }
            m_pSubEnd++;
        }
    }
};

struct EmpireHudFindResult {
    EmpireHudSubEntry* m_pSub;
    u32 m_nIndex;

    EmpireHudFindResult() : m_pSub(0), m_nIndex(0) {}
};

struct EmpireHudEntryVec {
    EmpireHudEntry** m_pBegin;
    EmpireHudEntry** m_pEnd;
    u8 m_pad08[4];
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

    inline void PushBack(EmpireHudEntry* entry) {
        if (m_pEnd == m_pCap) {
            u32 oldSize = (u32)(m_pEnd - m_pBegin);
            u32 grow = oldSize != 0 ? oldSize : 1;
            u32 newCap = oldSize + grow;
            EmpireHudEntry** newBuf;
            if (newCap == 0) {
                newBuf = NULL;
            } else {
                u32 bytes = newCap * sizeof(EmpireHudEntry*);
                if (bytes < 0x101) {
                    newBuf = (EmpireHudEntry**)StlPoolAlloc(bytes);
                } else {
                    newBuf = (EmpireHudEntry**)AllocMemory(bytes);
                }
            }
            EmpireHudEntry** newEnd = newBuf;
            if (m_pEnd != m_pBegin) {
                s32 copyBytes = (s32)((u8*)m_pEnd - (u8*)m_pBegin);
                newEnd = (EmpireHudEntry**)((u8*)MemMoveBytes(newBuf, m_pBegin, copyBytes) + copyBytes);
            }
            *newEnd++ = entry;
            if (m_pBegin != NULL) {
                u32 oldBytes = (u32)(m_pCap - m_pBegin) * sizeof(EmpireHudEntry*);
                if (oldBytes < 0x101) {
                    StlPoolFree(m_pBegin, oldBytes);
                } else {
                    FreeMemory(m_pBegin);
                }
            }
            m_pBegin = newBuf;
            m_pEnd = newEnd;
            m_pCap = newBuf + newCap;
        } else {
            if (m_pEnd != NULL) {
                *m_pEnd = entry;
            }
            m_pEnd++;
        }
    }
};

class CEmpireHudList {
public:
    u8 m_pad00[8];
    void* m_pVtable;
    EmpireHudEntry** m_pBegin;
    EmpireHudEntry** m_pEnd;
    u8 m_pad14[4];
    EmpireHudEntry** m_pCap;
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

struct CEmpireHudFrame {
    u8 m_pad00[0x10];
    CMatrix m_matrix;           // 0x10..0x4F
};

class CEmpireHudObject {
public:
    u8 m_pad00[0x56];
    s16 m_nModelIndex;          // 0x56
    u8 m_pad58[0x5C - 0x58];
    void* m_pVtable;
    u8 m_pad60[0x88 - 0x60];
    CEmpireHudUnk88* m_pUnk88;
    u8 m_pad8C[0xD0 - 0x8C];
    u32 m_aUnkD0[10];
    u8 m_padF8[0x160 - 0xF8];
    CEmpireHudNetObject* m_pNetObj; // 0x160
    u8 m_pad164[0x17C - 0x164];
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

extern "C" {
    s32 EmpireHudList_AddSubEntrySprite(CEmpireHudList* self, u32 index, const CEmpireHudString* str, s32 x, s32 y, s32 spriteId, s16 width, s16 height) __asm__("FUN_001052d8");
    s32 EmpireHudList_AddSubEntryText(CEmpireHudList* self, u32 index, const CEmpireHudString* str, s32 x, s32 y, s8 argCount, s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) __asm__("FUN_001059b0");
    void EmpireHudList_ClearSubEntries(CEmpireHudList* self, u32 index) __asm__("FUN_001060a0");
    EmpireHudFindResult EmpireHudList_FindSubEntry(CEmpireHudList* self, s32 id) __asm__("FUN_00106168");
    void EmpireHudList_RemoveSubEntry(CEmpireHudList* self, s32 id) __asm__("FUN_001063a0");
    void EmpireHudList_DrawPaddedRect(CEmpireHudList* self, const CRect* rect, s32 pad, const CRGBA* rgba) __asm__("FUN_001065d0");
    void EmpireHudList_LoadTxd(CEmpireHudList* self) __asm__("FUN_001067b8");
}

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
    const CEmpireHudNetSource* m_pNetSource; // 0x80
    void** m_pVtable;           // 0x84
    CEmpireHudObject* m_pHudObject; // 0x88
    u8 m_pad8C[4];
    u64 m_nUnk90;               // 0x90
    u8 m_pad98[0xA8 - 0x98];
    f32 m_fUnkA8;               // 0xA8
    u8 m_padAC[4];
    f32 m_fUnkB0;               // 0xB0
    u8 m_padB4[4];
    f32 m_fUnkB8;               // 0xB8
    u8 m_padBC[4];
    f32 m_fUnkC0;               // 0xC0
    u8 m_padC4[0xEC - 0xC4];
    CEmpireHudFrame* m_pFrameEC; // 0xEC
    CEmpireHudFrame* m_pFrameF0; // 0xF0
    CEmpireHudFrame* m_pFrameF4; // 0xF4
    f32 m_aUnkF8[4];            // 0xF8..0x107
};

struct CSprite2d {
    void* m_pTexture;
};

struct CEmpireHudNetSource {
    u8 m_pad000[0x440];
    u8 m_aMat440[4][0x40];      // 0x440..0x53F
    u8 m_aUnk540[0x10];         // 0x540..0x54F
    u8 m_pad550[0x10];
    f32 m_aUnk560[4];           // 0x560..0x56F
    u8 m_pad570[4];
    u32 m_aUnk574[2];           // 0x574..0x57B
    u8 m_pad57C[0x590 - 0x57C];
    u8 m_aUnk590[8];            // 0x590..0x597
    u8 m_aUnk598[8];            // 0x598..0x59F
    u8 m_aUnk5A0[8];            // 0x5A0..0x5A7
    u8 m_pad5A8[0x670 - 0x5A8];
    u32 m_aUnk670[2];           // 0x670..0x677
    u8 m_pad678[0x6CC - 0x678];
    f32 m_fUnk6CC;              // 0x6CC
    f32 m_fUnk6D0;              // 0x6D0
    f32 m_fUnk6D4;              // 0x6D4
};

struct CEmpireHudNetState {
    u32 m_nUnk00;               // 0x00
    void* m_pVtable;            // 0x04
    u8 m_pad08[0xB4 - 0x08];
    f32 m_fSteerAngle;          // 0xB4
    u8 m_padB8[0xD1 - 0xB8];
    u8 m_aUnkD1[4];             // 0xD1..0xD4
    u8 m_padD5[3];
    u32 m_aUnkD8[2];            // 0xD8..0xDF
    u8 m_padE0[8];
    union {
        u8 m_aUnkE8[0x10];      // 0xE8..0xF7
        f32 m_afUnkE8[4];
    };
    union {
        u8 m_aUnkF8[0x10];      // 0xF8..0x107
        f32 m_afUnkF8[4];
    };
    union {
        u8 m_aUnk108[0x10];     // 0x108..0x117
        f32 m_afUnk108[4];
    };
    union {
        u8 m_aUnk118[0x18];     // 0x118..0x12F
        f32 m_afUnk118[6];
    };
    u8 m_aUnk130[4][0x40];      // 0x130..0x22F
    u32 m_aUnk230[2];           // 0x230..0x237
    u8 m_pad238[0x2A0 - 0x238];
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
