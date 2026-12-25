#include "common.h"

extern "C" {
    extern s32 gParkMillerState __asm__("D_0048A5B8");
    extern s32 gMT19937Index __asm__("D_0048A5BC");
    extern u32 gMT19937Mag01[2] __asm__("D_0048A5C0");
    extern u32 gMT19937State[624] __asm__("D_00715C40");

    void SetRandomSeed(u32 seed) __asm__("FUN_00408028");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    void MT19937Seed(u32 seed) __asm__("FUN_00408118");
    u32 MT19937Next(void) __asm__("FUN_004081a8");
}

void SetRandomSeed(u32 seed) {
    MT19937Seed(seed);
    gParkMillerState = MT19937Next();
}

#ifdef NON_MATCHING
// Returns the next Park-Miller LCG random value using Schrage's method.
u32 GetRandomNumber(void) {
    s32 hi = gParkMillerState / 127773;
    s32 lo = gParkMillerState % 127773;
    s32 test = lo * 16807 - hi * 2836;
    gParkMillerState = test;
    if (test <= 0) {
        gParkMillerState = test + 0x7FFFFFFF;
    }
    return gParkMillerState;
}
#else
u32 GetRandomNumber(void) {
    s32 hi = gParkMillerState / 127773;
    s32 lo = gParkMillerState % 127773;
    s32 test = lo * 16807 - hi * 2836;
    gParkMillerState = test;
    if (test <= 0) {
        gParkMillerState = test + 0x7FFFFFFF;
    }
    return gParkMillerState;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (scheduling diff only)
// Returns a Park-Miller random value in [0.0f, 1.0f).
f32 RandFloat01(void) {
    return (f32)GetRandomNumber() * (1.0f / 2147483648.0f);
}
#else
INCLUDE_ASM("asm/nonmatchings/rng", FUN_004080b8);
#endif

#ifdef NON_MATCHING
// Initializes the MT19937 state array from a 32-bit seed.
void MT19937Seed(u32 seed) {
    gMT19937State[0] = seed;
    for (gMT19937Index = 1; gMT19937Index < 624; gMT19937Index++) {
        u32 prev = gMT19937State[gMT19937Index - 1];
        gMT19937State[gMT19937Index] =
            (u32)(1812433253UL * (u64)(prev ^ (prev >> 30))) + gMT19937Index;
    }
}
#else
void MT19937Seed(u32 seed) {
    gMT19937State[0] = seed;
    for (gMT19937Index = 1; gMT19937Index < 624; gMT19937Index++) {
        gMT19937State[gMT19937Index] =
            (u32)(1812433253UL * (u64)(gMT19937State[gMT19937Index - 1] ^ (gMT19937State[gMT19937Index - 1] >> 30))) + gMT19937Index;
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// Advances the MT19937 state and returns the next tempered 32-bit value.
u32 MT19937Next(void) {
    u32 y;
    if (gMT19937Index >= 624) {
        s32 kk;
        if (gMT19937Index == 625) {
            MT19937Seed(5489);
        }
        for (kk = 0; kk < 227; kk++) {
            y = (gMT19937State[kk] & 0x80000000U) | (gMT19937State[kk + 1] & 0x7FFFFFFFU);
            gMT19937State[kk] = gMT19937State[kk + 397] ^ (y >> 1) ^ gMT19937Mag01[y & 1];
        }
        for (; kk < 623; kk++) {
            y = (gMT19937State[kk] & 0x80000000U) | (gMT19937State[kk + 1] & 0x7FFFFFFFU);
            gMT19937State[kk] = gMT19937State[kk - 227] ^ (y >> 1) ^ gMT19937Mag01[y & 1];
        }
        y = (gMT19937State[623] & 0x80000000U) | (gMT19937State[0] & 0x7FFFFFFFU);
        gMT19937State[623] = gMT19937State[396] ^ (y >> 1) ^ gMT19937Mag01[y & 1];
        gMT19937Index = 0;
    }
    y = gMT19937State[gMT19937Index++];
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
