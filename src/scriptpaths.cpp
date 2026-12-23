#include "common.h"

struct CScriptPathVec {
    f32 x, y, z, pad;
    inline CScriptPathVec() {}
    inline CScriptPathVec(const CScriptPathVec& o) : x(o.x), y(o.y), z(o.z), pad(o.pad) {}
    inline CScriptPathVec& operator=(const CScriptPathVec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        pad = o.pad;
        return *this;
    }
};

struct CScriptPathEntry {
    s16 id;
    u8 pad[14];
    CScriptPathVec pos;
}; // size 0x20

extern CScriptPathEntry gScriptPaths_0070D530[200] __asm__("D_0070D530");

extern "C" {
#ifdef NON_MATCHING
void InitScriptPaths(void) __asm__("FUN_003ab6d8");
#else
void InitScriptPaths(void) __asm__("FUN_003ab6d8");
#endif
void RemoveScriptPath(s16 id);
#ifdef NON_MATCHING
void AddScriptPath(s16 id, const CScriptPathVec* pos) __asm__("FUN_003ab898");
s16 FindScriptPath(s16 id) __asm__("FUN_003ab928");
CScriptPathVec GetScriptPathPos(s16 idx) __asm__("FUN_003ab978");
s16 GetScriptPathId(s16 idx) __asm__("FUN_003ab9b8");
void InitScriptPathsWithPriority(s32 initialize, s32 priority) __asm__("FUN_003ab9d8");
#else
void AddScriptPath(s16 id, const CScriptPathVec* pos) __asm__("FUN_003ab898");
s16 FindScriptPath(s16 id) __asm__("FUN_003ab928");
CScriptPathVec GetScriptPathPos(s16 idx) __asm__("FUN_003ab978");
s16 GetScriptPathId(s16 idx) __asm__("FUN_003ab9b8");
void InitScriptPathsWithPriority(s32 initialize_p, s32 priority) __asm__("FUN_003ab9d8");
#endif
void ScriptPathsFn_003aba18(void) __asm__("FUN_003aba18");
}

#ifdef NON_MATCHING
// Initializes all script path entries to unused (-1) with a zero position.
void InitScriptPaths(void) {
    for (u16 i = 0; i < 200; i++) {
        gScriptPaths_0070D530[i].id = -1;
        CScriptPathVec zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        gScriptPaths_0070D530[i].pos = zero;
    }
}
#else
extern "C" {
    void InitScriptPaths(void) __asm__("FUN_003ab6d8");
    void AddScriptPath(s16 id, const CScriptPathVec* pos) __asm__("FUN_003ab898");
    s16 FindScriptPath(s16 id) __asm__("FUN_003ab928");
    CScriptPathVec GetScriptPathPos(s16 idx) __asm__("FUN_003ab978");
    s16 GetScriptPathId(s16 idx) __asm__("FUN_003ab9b8");
    void InitScriptPathsWithPriority(s32 initialize_p, s32 priority) __asm__("FUN_003ab9d8");
    void ScriptPathsFn_003aba18(void) __asm__("FUN_003aba18");
}

void InitScriptPaths(void) {
    for (u16 i = 0; i < 200; i++) {
        gScriptPaths_0070D530[i].id = -1;
        CScriptPathVec zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        gScriptPaths_0070D530[i].pos = zero;
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (loop unrolling/register allocation diff only)
// Removes every script path entry matching id, compacting the table and
// invalidating the vacated tail slots.
void RemoveScriptPath(s16 id) {
    u16 first;
    for (first = 0; first < 200; first++) {
        if (gScriptPaths_0070D530[first].id == id) {
            break;
        }
    }
    if (first == 200) {
        return;
    }

    // Retail reloads the matched slot's id on each iteration of this loop.
    u16 end = first;
    while (end < 200 && gScriptPaths_0070D530[first].id == id) {
        end++;
    }

    u16 removedCount = end - first;
    u16 dst = first;
    u16 src = end;
    while (dst < end) {
        gScriptPaths_0070D530[dst].id = gScriptPaths_0070D530[src].id;
        gScriptPaths_0070D530[dst].pos = gScriptPaths_0070D530[src].pos;
        dst++;
        src++;
    }

    for (u16 slot = 200 - removedCount; slot < 200; slot++) {
        gScriptPaths_0070D530[slot].id = -1;
    }
}

// Compatibility wrapper for existing callers in garages2.cpp.
void ScriptPathsFn_003ab740(s16 id) {
    RemoveScriptPath(id);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/scriptpaths", FUN_003ab740);
#endif

#ifdef NON_MATCHING
// Inserts a script path entry into the first unused slot.
void AddScriptPath(s16 id, const CScriptPathVec* pos) {
    u16 i = 0;
    while (i < 200) {
        if (gScriptPaths_0070D530[i].id == -1) {
            break;
        }
        i++;
    }
    gScriptPaths_0070D530[i].id = id;
    gScriptPaths_0070D530[i].pos = *pos;
}
#else
void AddScriptPath(s16 id, const CScriptPathVec* pos) {
    u16 i = 0;
    while (i < 200) {
        if (gScriptPaths_0070D530[i].id == -1) {
            break;
        }
        i++;
    }
    gScriptPaths_0070D530[i].id = id;
    gScriptPaths_0070D530[i].pos = *pos;
}
#endif

#ifdef NON_MATCHING
// Returns the index of the first script path entry matching id, or -1 if absent.
s16 FindScriptPath(s16 id) {
    for (u16 i = 0; i < 200; i++) {
        if (gScriptPaths_0070D530[i].id == id) {
            return i;
        }
    }
    return -1;
}
#else
s16 FindScriptPath(s16 id) {
    for (u16 i = 0; i < 200; i++) {
        if (gScriptPaths_0070D530[i].id == id) {
            return i;
        }
    }
    return -1;
}
#endif

#ifdef NON_MATCHING
// Returns the position of the script path entry at idx.
CScriptPathVec GetScriptPathPos(s16 idx) {
    return gScriptPaths_0070D530[idx].pos;
}
#else
CScriptPathVec GetScriptPathPos(s16 idx) {
    return gScriptPaths_0070D530[idx].pos;
}
#endif

#ifdef NON_MATCHING
// Returns the identifier of the script path entry at idx.
s16 GetScriptPathId(s16 idx) {
    return gScriptPaths_0070D530[idx].id;
}
#else
s16 GetScriptPathId(s16 idx) {
    return gScriptPaths_0070D530[idx].id;
}
#endif

#ifdef NON_MATCHING
// No-op static initializer hook for the 200-entry script path table.
void InitScriptPathsWithPriority(s32 initialize, s32 priority) {
    if (priority == 0xFFFF && initialize != 0) {
        for (s32 i = 200; i-- != 0;) {
        }
    }
}
#else
void InitScriptPathsWithPriority(s32 initialize_p, s32 priority) {
    if (priority == 0xFFFF && initialize_p != 0) {
        for (s32 i = 200; i-- != 0;) {
        }
    }
}
#endif

void ScriptPathsFn_003aba18(void) {
#ifdef NON_MATCHING
    InitScriptPathsWithPriority(1, 0xFFFF);
#else
    InitScriptPathsWithPriority(1, 0xFFFF);
#endif
}
