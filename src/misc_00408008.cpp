#include "common.h"

extern "C" {

void FUN_00407fb0(s32 initialize_p, s32 priority);

void FUN_00408008(void) {
    FUN_00407fb0(1, 0xFFFF);
}

}
