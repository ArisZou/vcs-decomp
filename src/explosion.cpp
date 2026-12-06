#include "common.h"
#include "CVector.h"

class CEntity;

struct CExplosion {
    s32 m_nType;            // 0x00
    u8 pad_04[0x0C];        // 0x04
    CVectorPad m_vecPosition; // 0x10
    f32 m_fRadius;          // 0x20
    f32 m_fPropagationRate; // 0x24
    CEntity* m_pCreator;    // 0x28
    CEntity* m_pVictim;     // 0x2C
    f32 m_fExpireTime;      // 0x30
    u8 m_nActiveCounter;    // 0x34
    u8 m_bIsExpanding;      // 0x35
    u8 m_bNoSound;          // 0x36
    u8 m_bCreatorOnly;      // 0x37
    f32 m_fCreatedTime;     // 0x38
    s32 m_nActivationTime;  // 0x3C
    f32 m_fGroundZ;         // 0x40
    s32 m_nCounter;         // 0x44
    u8 pad_48[0x08];        // 0x48
}; // size 0x50

struct CUnk72A590 {
    u8 pad[0xC8];
    const char* name;
};

extern CExplosion D_0051E510[48];
extern u8 D_0051F410;
extern CUnk72A590 D_0072A590;
extern const char D_004B41E0[];

extern "C" {
s32 FUN_002e1140(CEntity* victim, CEntity* creator, s32 type, const CVectorPad* pos, s32 time, u8 makeSound, f32 camShake, s32 unk);
void FUN_002e23a0(void);
s32 FUN_002e3398(f32 x1, f32 x2, f32 y1, f32 y2, f32 z1, f32 z2, s32 type);
void FUN_002e3448(f32 radius, const CVectorPad* pos);
void FUN_002e34c8(s32 initialize_p, s32 priority);
void FUN_002e3528(void);
}

INCLUDE_ASM("asm/nonmatchings/explosion", FUN_002e1140);
INCLUDE_ASM("asm/nonmatchings/explosion", FUN_002e23a0);

s32 FUN_002e3398(f32 x1, f32 x2, f32 y1, f32 y2, f32 z1, f32 z2, s32 type) {
    CExplosion* e = &D_0051E510[0];
    do {
        if (e->m_nActiveCounter != 0 &&
            e->m_nType == type &&
            e->m_vecPosition.x >= x1 && e->m_vecPosition.x <= x2 &&
            e->m_vecPosition.y >= y1 && e->m_vecPosition.y <= y2 &&
            e->m_vecPosition.z >= z1 && e->m_vecPosition.z <= z2) {
            return 1;
        }
        e++;
    } while ((s32)e < (s32)&D_0051E510[48]);
    return 0;
}

void FUN_002e3448(f32 radius, const CVectorPad* pos) {
    CExplosion* e = &D_0051E510[0];
    do {
        if (e->m_nActiveCounter != 0) {
            f32 dx = pos->x - e->m_vecPosition.x;
            f32 dy = pos->y - e->m_vecPosition.y;
            f32 dz = pos->z - e->m_vecPosition.z;
            if (dx * dx + dy * dy + dz * dz < radius * radius) {
                e->m_nActiveCounter = 0;
            }
        }
        e++;
    } while ((s32)e < (s32)&D_0051E510[48]);
}

void FUN_002e34c8(s32 initialize_p, s32 priority) {
    if (priority == 0xFFFF && initialize_p != 0) {
        for (s32 i = 48; i-- != 0;) {
        }
        const char* name = D_004B41E0;
        D_0072A590.name = name;
        D_0051F410 = 0x32;
    }
}

void FUN_002e3528(void) {
    FUN_002e34c8(1, 0xFFFF);
}

__asm__(".balign 8\n");
__asm__(
    ".set push\n"
    ".set noat\n"
    ".set noreorder\n"
    ".globl func_002E3548\n"
    ".type func_002E3548, @function\n"
    "func_002E3548:\n"
    ".ent func_002E3548\n"
    ".word 0x0080102D\n"
    ".word 0x00000000\n"
    ".word 0x27BD0020\n"
    ".word 0x00000000\n"
    ".word 0x27BD0020\n"
    ".word 0x00000000\n"
    ".word 0x27BD0020\n"
    ".size func_002E3548, . - func_002E3548\n"
    ".end func_002E3548\n"
    ".word 0x00000000\n"
    ".set pop\n"
);
