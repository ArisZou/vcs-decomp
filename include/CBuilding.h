#ifndef CBUILDING_H
#define CBUILDING_H

#include "CEntity.h"

class CBuilding : public CEntity {
public:
    CBuilding() __asm__("FUN_0032e578");
    static void operator delete(void* ptr) __asm__("FUN_0032e638");
    void ReplaceWithNewModel(s32 modelIndex) __asm__("FUN_0032e660");
    static void StaticInitThunk(void) __asm__("FUN_0032f508");

    inline bool GetIsATreadable() {
        void** vtbl = (void**)m_vtable;
        return ((bool (*)(CBuilding*))vtbl[24])(this);
    }
};

bool IsBuildingPointerValid(CBuilding* pBuilding) __asm__("FUN_0032e6b8");

extern "C" {
    void FUN_0032e5d8(CBuilding* self, s32 inChrg);
}

#endif /* CBUILDING_H */
