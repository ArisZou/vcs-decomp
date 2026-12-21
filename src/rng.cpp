#include "common.h"

extern "C" {
    extern s32 D_0048A5B8;
    extern s32 D_0048A5BC;
    extern u32 D_0048A5C0[2];
    extern u32 D_00715C40[624];

    void FUN_00408028(u32 seed);
#ifdef NON_MATCHING
    u32 ParkMillerRand(void) __asm__("FUN_00408058");
#else
    u32 FUN_00408058(void);
#endif
    f32 RandFloat01(void) __asm__("FUN_004080b8");
#ifdef NON_MATCHING
    void MT19937Seed(u32 seed) __asm__("FUN_00408118");
#else
    void FUN_00408118(u32 seed);
#endif
    u32 MT19937Next(void) __asm__("FUN_004081a8");
}

void FUN_00408028(u32 seed) {
#ifdef NON_MATCHING
    MT19937Seed(seed);
#else
    FUN_00408118(seed);
#endif
    D_0048A5B8 = MT19937Next();
}

#ifdef NON_MATCHING
// Returns the next Park-Miller LCG random value using Schrage's method.
u32 ParkMillerRand(void) {
    s32 hi = D_0048A5B8 / 127773;
    s32 lo = D_0048A5B8 % 127773;
    s32 test = lo * 16807 - hi * 2836;
    D_0048A5B8 = test;
    if (test <= 0) {
        D_0048A5B8 = test + 0x7FFFFFFF;
    }
    return D_0048A5B8;
}
#else
u32 FUN_00408058(void) {
    s32 hi = D_0048A5B8 / 127773;
    s32 lo = D_0048A5B8 % 127773;
    s32 test = lo * 16807 - hi * 2836;
    D_0048A5B8 = test;
    if (test <= 0) {
        D_0048A5B8 = test + 0x7FFFFFFF;
    }
    return D_0048A5B8;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (scheduling diff only)
// Returns a Park-Miller random value in [0.0f, 1.0f).
f32 RandFloat01(void) {
    return (f32)ParkMillerRand() * (1.0f / 2147483648.0f);
}
#else
INCLUDE_ASM("asm/nonmatchings/rng", FUN_004080b8);
#endif

#ifdef NON_MATCHING
// Initializes the MT19937 state array from a 32-bit seed.
void MT19937Seed(u32 seed) {
    D_00715C40[0] = seed;
    for (D_0048A5BC = 1; D_0048A5BC < 624; D_0048A5BC++) {
        u32 prev = D_00715C40[D_0048A5BC - 1];
        D_00715C40[D_0048A5BC] =
            (u32)(1812433253UL * (u64)(prev ^ (prev >> 30))) + D_0048A5BC;
    }
}
#else
void FUN_00408118(u32 seed) {
    D_00715C40[0] = seed;
    for (D_0048A5BC = 1; D_0048A5BC < 624; D_0048A5BC++) {
        D_00715C40[D_0048A5BC] =
            (u32)(1812433253UL * (u64)(D_00715C40[D_0048A5BC - 1] ^ (D_00715C40[D_0048A5BC - 1] >> 30))) + D_0048A5BC;
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// Advances the MT19937 state and returns the next tempered 32-bit value.
u32 MT19937Next(void) {
    u32 y;
    if (D_0048A5BC >= 624) {
        s32 kk;
        if (D_0048A5BC == 625) {
            MT19937Seed(5489);
        }
        for (kk = 0; kk < 227; kk++) {
            y = (D_00715C40[kk] & 0x80000000U) | (D_00715C40[kk + 1] & 0x7FFFFFFFU);
            D_00715C40[kk] = D_00715C40[kk + 397] ^ (y >> 1) ^ D_0048A5C0[y & 1];
        }
        for (; kk < 623; kk++) {
            y = (D_00715C40[kk] & 0x80000000U) | (D_00715C40[kk + 1] & 0x7FFFFFFFU);
            D_00715C40[kk] = D_00715C40[kk - 227] ^ (y >> 1) ^ D_0048A5C0[y & 1];
        }
        y = (D_00715C40[623] & 0x80000000U) | (D_00715C40[0] & 0x7FFFFFFFU);
        D_00715C40[623] = D_00715C40[396] ^ (y >> 1) ^ D_0048A5C0[y & 1];
        D_0048A5BC = 0;
    }
    y = D_00715C40[D_0048A5BC++];
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9D2C5680U;
    y ^= (y << 15) & 0xEFC60000U;
    y ^= (y >> 18);
    return y;
}
#else
INCLUDE_ASM("asm/nonmatchings/rng", FUN_004081a8);
#endif

INCLUDE_ASM("asm/nonmatchings/rng", func_00408378);
