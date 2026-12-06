#include "common.h"
#include "misc_00288c80.h"

extern "C" {
    void FUN_0046d4a8(void);
    void FUN_0046d4f8(void);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (store-scheduling diff only).
extern "C" void FUN_00288c80(StreamBufferQueue* q, u32 base, u32 slots, s32 count) {
    q->m_nCount = 0;
    q->m_nBase = base;
    q->m_nSlots = slots;
    q->m_nCapacity = count;
    q->m_nIndex = 0;
    if (count > 0) {
        s32 offset = 0;
        do {
            count--;
            *(u32*)(offset + q->m_nSlots) = 0;
            offset += 0x4CE40;
        } while (count != 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00288c80", FUN_00288c80);
#endif

extern "C" void FUN_00288cc8(void) {
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (store-scheduling diff only).
extern "C" void FUN_00288cd0(StreamBufferQueue* q) {
    q->m_nCount = 0;
    q->m_nIndex = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00288c80", FUN_00288cd0);
#endif

extern "C" s32 FUN_00288ce0(StreamBufferQueue* q) {
    return q->m_nCount == q->m_nCapacity;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (delay-slot scheduling diff only).
extern "C" void FUN_00288cf8(StreamBufferQueue* q) {
    FUN_0046d4a8();
    *(u32*)(q->m_nIndex * 0x4CE40 + q->m_nSlots) = 2;
    q->m_nCount = q->m_nCount + 1;
    q->m_nIndex = (q->m_nIndex + 1) % q->m_nCapacity;
    FUN_0046d4f8();
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00288c80", FUN_00288cf8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register-allocation diff only).
extern "C" u32 FUN_00288d70(StreamBufferQueue* q) {
    if (FUN_00288ce0(q) != 0) {
        return 0;
    }
    return q->m_nBase + q->m_nIndex * 0x195000;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00288c80", FUN_00288d70);
#endif

extern "C" s32 FUN_00288db8(StreamBufferQueue* q) {
    return q->m_nCount == 0;
}

extern "C" u32 FUN_00288dc8(StreamBufferQueue* q) {
    if (FUN_00288db8(q) != 0) {
        return 0;
    }
    return q->m_nSlots + ((q->m_nIndex - q->m_nCount + q->m_nCapacity) % q->m_nCapacity) * 0x4CE40;
}

extern "C" void FUN_00288e30(StreamBufferQueue* q) {
    if (q->m_nCount > 0) {
        q->m_nCount = q->m_nCount - 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/misc_00288c80", func_00288E50);

INCLUDE_ASM("asm/nonmatchings/misc_00288c80", func_00289360);

INCLUDE_ASM("asm/nonmatchings/misc_00288c80", func_00289388);

INCLUDE_ASM("asm/nonmatchings/misc_00288c80", func_00289398);

INCLUDE_ASM("asm/nonmatchings/misc_00288c80", func_002893A8);

INCLUDE_ASM("asm/nonmatchings/misc_00288c80", func_002893B8);
