#ifndef CGAME_H
#define CGAME_H

#include "common.h"

class CGame {
public:
    static s32 InitialiseOnceBeforeRW(void) __asm__("FUN_003b99d0");
    static s32 InitialiseRenderWare(void) __asm__("FUN_003b99f8");
    static s32 InitialiseOnceAfterRW(void) __asm__("FUN_003b9ae0");
    static s32 Initialise(const char* datFile) __asm__("FUN_003b9b60");
    static s32 ReInitGameObjectVariables(s32 bRestart) __asm__("FUN_003ba0c8");
    static void InitialiseWhenRestarting(void) __asm__("FUN_003ba478");
};

#endif /* CGAME_H */
