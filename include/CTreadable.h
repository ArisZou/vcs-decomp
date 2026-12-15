#ifndef CTREADABLE_H
#define CTREADABLE_H

#include "CBuilding.h"

class CTreadable : public CBuilding {
public:
    CTreadable() __asm__("FUN_0031aba0");
    static void operator delete(void* ptr) __asm__("FUN_0031ac38");
    static void StaticInitThunk(void) __asm__("FUN_0031acb8");
};

extern "C" {
    void FUN_0031abd8(CTreadable* self, s32 inChrg);
}

#endif /* CTREADABLE_H */
