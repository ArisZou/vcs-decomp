#include "common.h"
#include "misc_00288c80.h"

extern "C" {
    void FUN_0046d4a8(void);
    void FUN_0046d4f8(void);
    void FUN_00266608(void* pkt, u32 psm, u32 w, u32 h, u32 size, u8* data, u32 tbp);
}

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

extern "C" void FUN_00288cc8(void) {
}

extern "C" void FUN_00288cd0(StreamBufferQueue* q) {
    q->m_nCount = 0;
    q->m_nIndex = 0;
    __asm__ volatile("nop");
}

extern "C" s32 FUN_00288ce0(StreamBufferQueue* q) {
    return q->m_nCount == q->m_nCapacity;
}

extern "C" void FUN_00288cf8(StreamBufferQueue* q) {
    FUN_0046d4a8();
    *(u32*)(q->m_nIndex * 0x4CE40 + q->m_nSlots) = 2;
    q->m_nCount = q->m_nCount + 1;
    q->m_nIndex = (q->m_nIndex + 1) % q->m_nCapacity;
    __asm__ volatile("nop");
    FUN_0046d4f8();
}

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

#ifdef NON_MATCHING
extern "C" void* func_00288E50(u8* param_1, u32* param_2, u64* param_3) {
    *param_3 = 0;
    u32 mipCount = param_2[5];
    u32 qwords = (((mipCount + (param_2[9] != 0 ? 1 : 0)) << 7) + 0x60) >> 4;
    void* (*allocFn)(u32, void*) = *(void* (**)(u32, void*))(param_1 + 0x30);
    u8* pkt = (u8*)allocFn(qwords, *(void**)(param_1 + 0x38));
    u8* curPkt = pkt;

    if (param_2[9] != 0) {
        u32 clutBpp = 0;
        if (param_2[2] == 0) {
            clutBpp = 0x20;
        } else if (param_2[2] == 2 || param_2[2] == 0xa) {
            clutBpp = 0x10;
        }
        u32 clutTbp = *(u32*)(param_1 + 0x28 + param_2[0] * 4);
        if (param_2[1] == 0x13) {
            FUN_00266608(pkt, param_2[2], 4, 4, clutBpp << 5, (u8*)param_2[9], clutTbp);
        } else {
            FUN_00266608(pkt, param_2[2], 3, 1, clutBpp << 1, (u8*)param_2[9], clutTbp);
        }
        curPkt += 0x80;
        *param_3 = ((u64)(clutTbp >> 6) << 37) | ((u64)param_2[1] << 51) | (0x8000ULL << 46);
    }

    if (param_2[8] != 0) {
        u32 bpp = 0;
        switch (param_2[1]) {
        case 0:
            bpp = 0x20;
            break;
        case 1:
            bpp = 0x18;
            break;
        case 2:
        case 0xa:
            bpp = 0x10;
            break;
        case 0x13:
        case 0x1b:
            bpp = 8;
            break;
        case 0x14:
        case 0x24:
        case 0x2c:
            bpp = 4;
            break;
        default:
            break;
        }

        u32 tbpArr[8];
        u32 tbwArr[8];
        u32 tbp = *(u32*)(param_1 + 0x20 + param_2[0] * 4);
        u32 w = param_2[3];
        u32 h = param_2[4];
        u8* data = (u8*)param_2[8];

        for (u32 mip = 0; mip < param_2[5]; mip++) {
            u32 mipBytes = (bpp << (w + h)) >> 3;
            tbpArr[mip] = tbp;
            FUN_00266608(curPkt, param_2[1], w, h, mipBytes, data, tbp);
            tbwArr[mip] = (w < 6) ? 0 : (w - 6);
            tbp = (tbp + (mipBytes >> 2) + 0x3f) & ~0x3fU;
            data += mipBytes;
            if (w != 0) w--;
            if (h != 0) h--;
            curPkt += 0x80;
        }

        *(u64*)(curPkt + 0x00) = 0x60000005ULL;
        *(u32*)(curPkt + 0x08) = 0;
        *(u32*)(curPkt + 0x0c) = 0x50000005;
        *(u64*)(curPkt + 0x10) = (0x8000ULL << 45) | 0x8004ULL;
        *(u64*)(curPkt + 0x18) = 0xeULL;
        *(u64*)(curPkt + 0x20) = (u64)((u8*)param_2)[0x1c] << 32;
        *(u64*)(curPkt + 0x28) = 0x3bULL;
        *(u64*)(curPkt + 0x30) = ((u64)(1 << tbwArr[3]) << 54) |
                                 ((u64)(tbpArr[3] >> 6) << 40) |
                                 ((u64)(1 << tbwArr[2]) << 34) |
                                 ((u64)(tbpArr[2] >> 6) << 20) |
                                 ((u64)(1 << tbwArr[1]) << 14) |
                                 ((u64)(tbpArr[1] >> 6));
        *(u64*)(curPkt + 0x38) = (u64)(param_2[0] + 0x34);
        *(u64*)(curPkt + 0x40) = ((u64)(1 << tbwArr[6]) << 54) |
                                 ((u64)(tbpArr[6] >> 6) << 40) |
                                 ((u64)(1 << tbwArr[5]) << 34) |
                                 ((u64)(tbpArr[5] >> 6) << 20) |
                                 ((u64)(1 << tbwArr[4]) << 14) |
                                 ((u64)(tbpArr[4] >> 6));
        *(u64*)(curPkt + 0x48) = (u64)(param_2[0] + 0x36);
        *(u64*)(curPkt + 0x50) = 0x42ULL;
        *(u64*)(curPkt + 0x58) = 0x3fULL;

        u64 tex0 = ((u64)param_2[4] << 30) |
                   ((u64)param_2[3] << 26) |
                   ((u64)param_2[1] << 20) |
                   ((u64)(1 << tbwArr[0]) << 14) |
                   ((u64)(tbpArr[0] >> 6));
        if (param_2[6] != 0) {
            tex0 |= (0x8000ULL << 19);
        }
        *param_3 |= tex0;
    }

    return pkt;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00288c80", func_00288E50);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_00288c80", func_00289360);

INCLUDE_ASM("asm/nonmatchings/misc_00288c80", func_00289388);

INCLUDE_ASM("asm/nonmatchings/misc_00288c80", func_00289398);

INCLUDE_ASM("asm/nonmatchings/misc_00288c80", func_002893A8);

INCLUDE_ASM("asm/nonmatchings/misc_00288c80", func_002893B8);
