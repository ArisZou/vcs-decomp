#ifndef CBUILDING_H
#define CBUILDING_H

#include "CEntity.h"

class CBuilding : public CEntity {
public:
    CBuilding() __asm__("FUN_0032e578");
    void ReplaceWithNewModel(s32 modelIndex) __asm__("FUN_0032e660");
};

extern "C" {
    void FUN_0032e5d8(CBuilding* self, s32 inChrg);
    void FUN_0032e638(void* ptr);
    bool FUN_0032e6b8(CBuilding* pBuilding);
}

#endif /* CBUILDING_H */
