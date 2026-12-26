#ifndef MISC_0038E1F8_H
#define MISC_0038E1F8_H

#include "common.h"

struct CScriptCommandKey {
    u16 m_nCommand;  // 0x00
    u16 m_nTime;     // 0x02
};

#ifdef __cplusplus
extern "C" {
#endif

void ResetScriptHandleState(void* handle) __asm__("FUN_0038e778");
void* FindScriptHandleState(void* handle, const void* key) __asm__("FUN_0038e928");
void* ResolveScriptHandleState(void* handle, const void* key, void* outStatus) __asm__("FUN_0038e9f8");
void SetScriptHandleState(void* handle, const void* key, void* state) __asm__("FUN_0038f5c0");

#ifdef __cplusplus
}
#endif

#endif /* MISC_0038E1F8_H */
