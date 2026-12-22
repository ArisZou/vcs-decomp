#include "common.h"
#include "CVector.h"

static inline f32 sqrtf_c(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 maxf_c(f32 a, f32 b) {
    __asm__("max.s\t%0,%0,%1" : "+f"(a) : "f"(b));
    return a;
}

static inline f32 add2pi_c(f32 a) {
    f32 res;
    __asm__("nop\n\tadd.s\t%0,%1,%2" : "=f"(res) : "f"(a), "f"(6.2831855f));
    return res;
}

extern "C" {
f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648");
void FindPlayerCoors(CVector* outPos) __asm__("FUN_0024a150");
void FUN_002d1e40(u8* ap, u8* veh, void* pos);
void FUN_0043c968(u8* veh);
void FUN_0043d8f8(u8* veh);
void FUN_0043cb10(u8* veh, s32 flag, f32 angle, f32 dist);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_0043c968(u8* veh) {
    u8* pos = veh + 0x30;
    u8* sub = veh + 0x180;

    u8* target = *(u8**)(sub + 0x38);
    f32 angle = CVectorAtan2(*(f32*)(target + 0x34) - *(f32*)(pos + 0x4),
                             *(f32*)(target + 0x30) - *(f32*)(veh + 0x30));
    if (angle < 0.0f)
        angle = add2pi_c(angle);

    target = *(u8**)(sub + 0x38);
    f32 dy = *(f32*)(target + 0x34) - *(f32*)(pos + 0x4);
    f32 dx = *(f32*)(target + 0x30) - *(f32*)(veh + 0x30);
    u8* ent = target;
    if ((*(u64*)(target + 0x48) & 0xE) != 6)
        ent = NULL;
    f32 dist = sqrtf_c(dx * dx + dy * dy);

    if (ent != NULL && ((*(u64*)(ent + 0xE8) >> 40) & 1) != 0) {
        *(f32*)(veh + 0x840) = *(f32*)(ent + 0x38) + 3.0f;
    } else {
        *(f32*)(veh + 0x840) = maxf_c(9.0f, *(f32*)(target + 0x38));
    }

    if (50.0f < dist)
        *(f32*)(veh + 0x840) = maxf_c(25.0f, *(f32*)(veh + 0x840));

    FUN_002d1e40(sub, veh, target + 0x30);
    FUN_0043cb10(veh, 1, angle, dist);

    if (*(f32*)(veh + 0x27c) < 230.0f)
        *(u8*)(sub + 0x95) = 30;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_0043c968", FUN_0043c968);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_0043c968", FUN_0043cb10);

void FUN_0043d8f8(u8* veh) {
    u8* pos = veh + 0x30;
    CVector first;
    CVector second;
    FindPlayerCoors(&first);
    f32 dx = first.x - *(f32*)(veh + 0x30);
    FindPlayerCoors(&second);
    f32 angle = CVectorAtan2(second.y - *(f32*)(pos + 0x4), dx);
    if (angle < 0.0f)
        angle = add2pi_c(angle);
    FUN_0043cb10(veh, 0, angle + 3.1415927f, 1000.0f);
}
