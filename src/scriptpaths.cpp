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

extern CScriptPathEntry D_0070D530[200];

extern "C" {
void FUN_003ab6d8(void);
void FUN_003ab740(s16 id);
void FUN_003ab898(s16 id, const CScriptPathVec* pos);
s16 FUN_003ab928(s16 id);
CScriptPathVec FUN_003ab978(s16 idx);
s16 FUN_003ab9b8(s16 idx);
void FUN_003ab9d8(s32 initialize_p, s32 priority);
void FUN_003aba18(void);
}

void FUN_003ab6d8(void) {
    for (u16 i = 0; i < 200; i++) {
        D_0070D530[i].id = -1;
        CScriptPathVec zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        D_0070D530[i].pos = zero;
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (loop unrolling/register allocation diff only)
void FUN_003ab740(s16 id) {
    u16 i;
    for (i = 0; i < 200; i++) {
        if (D_0070D530[i].id == id) {
            break;
        }
    }
    if (i == 200) {
        return;
    }

    u16 j = i;
    while (j < 200 && D_0070D530[j].id == id) {
        j++;
    }

    u16 count = j - i;
    u16 dst = i;
    u16 src = j;
    while (dst < j) {
        D_0070D530[dst].id = D_0070D530[src].id;
        D_0070D530[dst].pos = D_0070D530[src].pos;
        dst++;
        src++;
    }

    for (u16 k = 200 - count; k < 200; k++) {
        D_0070D530[k].id = -1;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/scriptpaths", FUN_003ab740);
#endif

void FUN_003ab898(s16 id, const CScriptPathVec* pos) {
    u16 i = 0;
    while (i < 200) {
        if (D_0070D530[i].id == -1) {
            break;
        }
        i++;
    }
    D_0070D530[i].id = id;
    D_0070D530[i].pos = *pos;
}

s16 FUN_003ab928(s16 id) {
    for (u16 i = 0; i < 200; i++) {
        if (D_0070D530[i].id == id) {
            return i;
        }
    }
    return -1;
}

CScriptPathVec FUN_003ab978(s16 idx) {
    return D_0070D530[idx].pos;
}

s16 FUN_003ab9b8(s16 idx) {
    return D_0070D530[idx].id;
}

void FUN_003ab9d8(s32 initialize_p, s32 priority) {
    if (priority == 0xFFFF && initialize_p != 0) {
        for (s32 i = 200; i-- != 0;) {
        }
    }
}

void FUN_003aba18(void) {
    FUN_003ab9d8(1, 0xFFFF);
}
