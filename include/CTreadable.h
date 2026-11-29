#ifndef CTREADABLE_H
#define CTREADABLE_H

#include "CBuilding.h"

class CTreadable : public CBuilding {
public:
    CTreadable() __asm__("FUN_0031aba0");
};

extern "C" {
    void FUN_0031abd8(CTreadable* self, s32 inChrg);
    void FUN_0031ac38(void* ptr);
}

#endif /* CTREADABLE_H */
