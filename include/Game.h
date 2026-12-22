#ifndef CGAME_H
#define CGAME_H

#include "common.h"

class CGame {
public:
    static s32 InitialiseOnceBeforeRW(void) __asm__("FUN_003b99d0");
    static s32 InitialiseRenderWare(void) __asm__("FUN_003b99f8");
    static void InitialiseWhenRestarting(void) __asm__("FUN_003ba478");
};

#endif /* CGAME_H */
