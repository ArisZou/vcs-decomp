#include "common.h"

extern "C" {
    extern u8 gCmdIdSetFixedCamera __asm__("D_004EFBF8");
    extern u8 gCmdIdRestoreCamera __asm__("D_004EFC00");
    extern char* gScriptCommandNames[] __asm__("D_0072A590");
    extern char kCmdSetFixedCamera[] __asm__("D_004AAC00");
    extern char kCmdRestoreCamera[] __asm__("D_004AAC10");

    void CameraScripts_RegisterCommands(s32 arg0, s32 arg1) __asm__("FUN_001e8060");
    void CameraScripts_RegisterCommandsDefault(void) __asm__("FUN_001e80b0");
    u64 Identity_ReturnArg(u64 arg) __asm__("FUN_001e80d0");

    void CameraScripts_RegisterCommands(s32 arg0, s32 arg1) {
        if (arg1 == 0xFFFF && arg0 != 0) {
            register char* nameA asm("$7") = kCmdSetFixedCamera;
            register char** cmdTable asm("$3") = gScriptCommandNames;
            register char* nameB asm("$4") = kCmdRestoreCamera;
            gCmdIdSetFixedCamera = 0x15;
            gCmdIdRestoreCamera = 0x16;
            cmdTable[0x15] = nameA;
            cmdTable[0x16] = nameB;
        }
    }

    void CameraScripts_RegisterCommandsDefault(void) {
        CameraScripts_RegisterCommands(1, 0xFFFF);
    }

    u64 Identity_ReturnArg(u64 arg) {
        return arg;
    }
}

INCLUDE_ASM("asm/nonmatchings/camera_scripts", func_001E80D8);
