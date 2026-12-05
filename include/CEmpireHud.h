#ifndef CEMPIREHUD_H
#define CEMPIREHUD_H

#include "common.h"

extern "C" {
    extern u8 D_0048F110[];
    extern u8 D_0048F210[];
    extern u8 D_00499150[];

    void FUN_0045f180(const char* msg);
    void FUN_004604f0(void) __attribute__((noreturn));
    void FUN_00346d08(void* self);
    void FUN_003470f0(void* self);
    void FUN_001072b8(void* a, void* b);
}

struct EmpireHudEntry {
    s32 m_nUnk00;
    s32 m_nX;
    s32 m_nY;
    s32 m_nW;
    s32 m_nH;
    s32 m_nUnk14;
    s32 m_nUnk18;
    s32 m_nUnk1C;
    s32 m_nUnk20;
    s32 m_nUnk24;
    s32 m_nUnk28;
    s32 m_nUnk2C;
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
    u32 m_nUnk20;
    u32 m_nUnk24;
    u32 m_nUnk28;

    inline EmpireHudEntry* GetEntry(u32 index) {
        if (index >= (u32)(m_pEnd - m_pBegin)) {
            FUN_0045f180((const char*)D_00499150);
            FUN_004604f0();
        }
        EmpireHudEntry** p = m_pBegin;
        EmpireHudEntry** q = p + index;
        return *q;
    }
};

class CEmpireHudObject {
public:
    u8 m_pad00[0x5C];
    void* m_pVtable;
    u8 m_pad60[0x17C - 0x60];
    s32 m_nType;
};

#endif /* CEMPIREHUD_H */
