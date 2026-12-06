#include "common.h"

#ifdef NON_MATCHING

extern "C" {
    extern u8 D_00514A90[];
    s32 FUN_001c2d08(void* mgr);
    s32 FUN_001c2de0(void* mgr);
    void FUN_001c87d8(void* mgr, s32* out, void* wheelSpeed, u32 soundId, s32 flags);
}

extern "C" {

s32 FUN_0015dc50(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x759, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x75b, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x753, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x74f, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x74d, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x751, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x75e, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x746, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x749, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x756, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_0015ddc8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x773, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x775, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x76d, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x769, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x766, 3);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x76b, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x778, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x75f, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x762, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x770, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_0015df40(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x78b, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x78d, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x786, 2);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x782, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x780, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x784, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x790, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x779, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x77c, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x788, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_0015e0b8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7a4, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7a6, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x79e, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x79a, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x798, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x79c, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7a9, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x791, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x794, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7a1, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_0015e230(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7bd, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7bf, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7b7, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7b3, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7b1, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7b5, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7c2, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7aa, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7ad, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7ba, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_0015e3a8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7d6, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7d8, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7d0, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7cc, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7ca, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7ce, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7db, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7c3, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7c6, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7d3, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_0015e520(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7ef, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7f1, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7e9, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7e5, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7e3, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7e7, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7f4, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7dc, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7df, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7ec, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_0015e698(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x805, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x807, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x802, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7fe, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7fc, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x800, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x80a, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7f5, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x7f8, 4);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_0015e7f8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x811, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x80e, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x80b, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x814, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_0015e8c8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x81d, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x81a, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x817, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x820, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_0015e998(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x829, 2);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x826, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x823, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x82b, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_0015ea70(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x841, 3);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x844, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x83b, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x837, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x835, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x839, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x847, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x82e, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x831, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x83e, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_0015ebe8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x85b, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x85d, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x855, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x851, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x84f, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x853, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x860, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x848, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x84b, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x858, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_0015ed60(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x875, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x877, 2);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x86e, 4);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x86a, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x868, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x86c, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x879, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x861, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x864, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x872, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_0015eed8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x88d, 3);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x890, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x887, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x883, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x881, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x885, 2);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x87a, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x87d, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x88a, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_0015f028(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8a6, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8a8, 2);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8a0, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x89c, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x89a, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x89e, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8aa, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x893, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x896, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8a3, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_0015f1a0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8be, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8c0, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8b8, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8b4, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8b2, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8b6, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8c3, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8ab, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8ae, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8bb, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_0015f318(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8d7, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8d9, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8d1, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8cd, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8cb, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8cf, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8dc, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8c4, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8c7, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8d4, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_0015f490(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8f1, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8f3, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8eb, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8e6, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8e4, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8e9, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8f6, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8dd, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8e0, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8ee, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_0015f608(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x90a, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x90c, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x904, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x900, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8fe, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x902, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x90f, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8f7, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x8fa, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x907, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_0015f780(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x916, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x913, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x910, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x919, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

#ifndef NON_MATCHING
INCLUDE_ASM("asm/nonmatchings/automobile3", func_0015F850);
#endif

s32 FUN_0015f868(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x944, 2);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x942, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x940, 2);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x946, 1);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_0015f940(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x94d, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x94a, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x947, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x950, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_0015fa10(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x959, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x956, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x953, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x95c, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_0015fae0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x972, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x974, 2);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x96c, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x968, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x966, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x96a, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x976, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x95f, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x962, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x96f, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_0015fc58(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x98a, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x98c, 4);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x984, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x980, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x97e, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x982, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x990, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x977, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x97a, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x987, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_0015fdd0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x99e, 2);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x99c, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x99a, 2);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9a0, 2);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_0015fea0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9b5, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9b7, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9af, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9ab, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9a9, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9ad, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9ba, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9a2, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9a5, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9b2, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00160018(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9ce, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9d0, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9c8, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9c4, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9c2, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9c6, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9d3, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9bb, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9be, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x9cb, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

#ifndef NON_MATCHING
INCLUDE_ASM("asm/nonmatchings/automobile3", func_00160190);
#endif

s32 FUN_00160198(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa84, 2);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa82, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa80, 2);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa86, 2);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00160268(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa62, 3);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa65, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa5c, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa58, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa56, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa5a, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa68, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa4f, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa52, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa5f, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_001603e0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa7c, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa76, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa72, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa70, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa74, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa7f, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa69, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa6c, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa79, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00160540(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa8e, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa8b, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa88, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa91, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_00160610(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xaa7, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xaa9, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xaa1, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa9d, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa9b, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa9f, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xaac, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa94, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xa97, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xaa4, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00160788(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xac0, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xac2, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xaba, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xab6, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xab4, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xab8, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xac5, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xaad, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xab0, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xabd, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

#ifndef NON_MATCHING
INCLUDE_ASM("asm/nonmatchings/automobile3", func_00160900);
#endif

s32 FUN_00160908(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x8b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xae6, 4);
            return ret;
        case 0x8c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xae2, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xadf, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_001609c0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x8b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xaee, 4);
            return ret;
        case 0x8c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xaea, 4);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00160a40(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xaf8, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xaf5, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xaf2, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xafb, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00160b10(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb02, 2);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb00, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xafe, 2);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb04, 2);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00160be0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb0a, 2);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb08, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb06, 2);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb0c, 2);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00160cb0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb12, 2);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb10, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb0e, 2);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb1c, 2);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_00160d80(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb18, 2);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb16, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb14, 2);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb1a, 2);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00160e50(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb24, 2);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb21, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb1e, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb26, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00160f28(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb3c, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb3e, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb36, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb32, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb30, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb34, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb41, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb29, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb2c, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb39, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_001610a0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb55, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb57, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb4f, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb4b, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb49, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb4d, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb5a, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb42, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb45, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb52, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00161218(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb5b, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_00161270(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb5e, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_001612c8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb61, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_00161320(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb64, 5);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_00161378(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb6f, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb6c, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb69, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb72, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00161448(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb7b, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb78, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb75, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb7e, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00161518(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb87, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb84, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb81, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb8a, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_001615e8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb93, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb90, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb8d, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb96, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_001616b8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb9f, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb9c, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xb99, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xba2, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00161788(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbab, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xba8, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xba5, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbae, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00161858(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbb7, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbb4, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbb1, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbba, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00161928(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbc3, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbc0, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbbd, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbc6, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 func_001619F8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbdc, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbde, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbd6, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbd2, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbd0, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbd4, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbe1, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbc9, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbcc, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbd9, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 func_00161B70(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbf5, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbf7, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbef, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbeb, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbe9, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbed, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbfa, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbe2, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbe5, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbf2, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00161ce8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc01, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbfe, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xbfb, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc04, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00161db8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc0d, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc0a, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc07, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc10, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00161e88(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x6f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc16, 2);
            return ret;
        case 0x73:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc18, 5);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc13, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00161f50(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x6f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc20, 2);
            return ret;
        case 0x73:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc22, 5);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc1d, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00162018(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc2d, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc2a, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc27, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc30, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_001620e8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc39, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc36, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc33, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc3c, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_001621b8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc45, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc42, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc3f, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc48, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00162288(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc51, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc4e, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc4b, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc54, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00162358(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc5c, 2);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc5a, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc57, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xc5e, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

#ifndef NON_MATCHING
INCLUDE_ASM("asm/nonmatchings/automobile3", func_00162430);
#endif

s32 FUN_00162438(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x6c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xcfe, 5);
            return ret;
        case 0x73:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xd44, 13);
            return ret;
        case 0x74:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xd35, 12);
            return ret;
        case 0x78:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xd22, 8);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xd1f, 3);
            return ret;
        case 0x7f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xd41, 3);
            return ret;
        case 0x86:
        case 0x87:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xd03, 10);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xd17, 8);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xd0d, 10);
            return ret;
        case 0x93:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xd32, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_001625e0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x6c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xd51, 5);
            return ret;
        case 0x73:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xd92, 10);
            return ret;
        case 0x74:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xd85, 10);
            return ret;
        case 0x78:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xd72, 8);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xd6f, 3);
            return ret;
        case 0x7f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xd8f, 3);
            return ret;
        case 0x86:
        case 0x87:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xd56, 8);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xd67, 8);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xd5e, 9);
            return ret;
        case 0x93:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xd82, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00162760(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x6c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xd9c, 5);
            return ret;
        case 0x73:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xdd8, 13);
            return ret;
        case 0x74:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xdce, 10);
            return ret;
        case 0x78:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xdbc, 8);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xdb9, 3);
            return ret;
        case 0x86:
        case 0x87:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xda1, 9);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xdb4, 5);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xdaa, 10);
            return ret;
        case 0x93:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xdcc, 2);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_001628e0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x73:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xe11, 9);
            return ret;
        case 0x74:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xe06, 8);
            return ret;
        case 0x78:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xdf6, 8);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xdf3, 3);
            return ret;
        case 0x7f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xe0e, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xdeb, 8);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xde5, 6);
            return ret;
        case 0x93:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xe03, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00162a28(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x6c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xe1a, 8);
            return ret;
        case 0x73:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xec5, 35);
            return ret;
        case 0x74:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xe9d, 30);
            return ret;
        case 0x78:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xe66, 25);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xe5a, 12);
            return ret;
        case 0x7f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xebb, 10);
            return ret;
        case 0x86:
        case 0x87:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xe22, 19);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xe4e, 12);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xe35, 25);
            return ret;
        case 0x93:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xe95, 8);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00162bc0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x6c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xee8, 8);
            return ret;
        case 0x73:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xfa1, 35);
            return ret;
        case 0x74:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xf74, 35);
            return ret;
        case 0x78:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xf3d, 30);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xf2e, 15);
            return ret;
        case 0x7f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xf97, 10);
            return ret;
        case 0x86:
        case 0x87:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xef0, 18);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xf1b, 19);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xf02, 25);
            return ret;
        case 0x93:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xf6c, 8);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00162d68(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x6c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xfc4, 6);
            return ret;
        case 0x73:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1040, 35);
            return ret;
        case 0x74:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1022, 30);
            return ret;
        case 0x78:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1009, 20);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xfff, 10);
            return ret;
        case 0x86:
        case 0x87:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xfca, 24);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xff5, 10);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0xfe2, 19);
            return ret;
        case 0x93:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x101d, 5);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00162ef8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x73:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x10be, 15);
            return ret;
        case 0x74:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x10a7, 15);
            return ret;
        case 0x78:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1087, 12);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x107f, 8);
            return ret;
        case 0x7f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x10b6, 8);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1075, 10);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1063, 18);
            return ret;
        case 0x93:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x10a2, 5);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00163058(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x6c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x10cd, 8);
            return ret;
        case 0x73:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1168, 38);
            return ret;
        case 0x74:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x113f, 29);
            return ret;
        case 0x78:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1111, 23);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1104, 13);
            return ret;
        case 0x7f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x115c, 12);
            return ret;
        case 0x86:
        case 0x87:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x10d5, 17);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x10f8, 12);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x10e6, 18);
            return ret;
        case 0x93:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1138, 7);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00163208(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x6c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x118e, 7);
            return ret;
        case 0x73:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1236, 31);
            return ret;
        case 0x74:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x120e, 28);
            return ret;
        case 0x78:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x11d8, 30);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x11c9, 15);
            return ret;
        case 0x7f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x122a, 12);
            return ret;
        case 0x86:
        case 0x87:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1195, 15);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x11b9, 16);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x11a4, 21);
            return ret;
        case 0x93:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1207, 7);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_001633b0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x6c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1255, 6);
            return ret;
        case 0x73:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x12c2, 32);
            return ret;
        case 0x74:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x12a4, 30);
            return ret;
        case 0x78:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x128e, 17);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1286, 8);
            return ret;
        case 0x86:
        case 0x87:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x125b, 19);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x127d, 9);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x126e, 15);
            return ret;
        case 0x93:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x129f, 5);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00163548(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x73:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1336, 15);
            return ret;
        case 0x74:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1323, 10);
            return ret;
        case 0x78:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1302, 16);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x12fa, 8);
            return ret;
        case 0x7f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x132d, 9);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x12f0, 10);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x12e2, 14);
            return ret;
        case 0x93:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x131e, 5);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_001636b0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x134b, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1348, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1345, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x134e, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00163780(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1365, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1367, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x135f, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x135b, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1359, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x135d, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x136a, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1351, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1354, 5);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1362, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_001638f8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x137e, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1380, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1378, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1374, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1372, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1376, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1383, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x136b, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x136e, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x137b, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_00163a70(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1397, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1399, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1391, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x138d, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x138b, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x138f, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x139c, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1384, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1387, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1394, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_00163be8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13b0, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13b2, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13aa, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13a6, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13a4, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13a8, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13b5, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x139d, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13a0, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13ad, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_00163d60(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13c9, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13cb, 2);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13c3, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13bf, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13bd, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13c1, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13cd, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13b6, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13b9, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13c6, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_00163ed8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13e1, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13e3, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13db, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13d7, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13d5, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13d9, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13e6, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13ce, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13d1, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13de, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_00164050(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13fa, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13fc, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13f4, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13f0, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13ee, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13f2, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13ff, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13e7, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13ea, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x13f7, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_001641c8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1413, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1415, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x140d, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1409, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1407, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x140b, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1418, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1400, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1403, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1410, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_00164340(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x142c, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x142e, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1426, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1422, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1420, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1424, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1431, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1419, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x141c, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1429, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_001644b8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1445, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1447, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x143f, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x143b, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1439, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x143d, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x144a, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1432, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1435, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1442, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 func_00164630(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x145d, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x145f, 4);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1458, 2);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1454, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1452, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1456, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1463, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x144b, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x144e, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x145a, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_001647a8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1477, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1479, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1471, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x146d, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x146b, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x146f, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x147c, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1464, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1467, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1474, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_00164920(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1490, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1492, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x148a, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1486, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1484, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1488, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1495, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x147d, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1480, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x148d, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_00164a98(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14a8, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14aa, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14a2, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x149e, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x149c, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14a0, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14ad, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1496, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1499, 3);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14a5, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_00164c00(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14c1, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14c3, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14bb, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14b7, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14b5, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14b9, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14c6, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14ae, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14b1, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14be, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_00164d78(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14db, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14dd, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14d5, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14d0, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14ce, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14d3, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14e0, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14c7, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14ca, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14d8, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00164ef0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14f4, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14f6, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14ee, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14ea, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14e8, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14ec, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14f9, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14e1, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14e4, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14f1, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00165068(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x150e, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1510, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1508, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1503, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1501, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1506, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1513, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14fa, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x14fd, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x150b, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_001651e0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1527, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1529, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1521, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x151d, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x151b, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x151f, 2);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1514, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1517, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1524, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00165330(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x153f, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1541, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1539, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1535, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1533, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1537, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1544, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x152c, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x152f, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x153c, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_001654a8(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1558, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x155a, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1552, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x154e, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x154c, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1550, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x155d, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1545, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1548, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1555, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00165620(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1571, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1573, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x156b, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1567, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1565, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1569, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1576, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x155e, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1561, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x156e, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00165798(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x158a, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x158c, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1584, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1580, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x157e, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1582, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x158f, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1577, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x157a, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1587, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00165910(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15a3, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15a5, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x159d, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1599, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1597, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x159b, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15a8, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1590, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1593, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15a0, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00165a88(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15bc, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15be, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15b6, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15b2, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15b0, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15b4, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15c1, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15a9, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15ac, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15b9, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00165c00(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15d5, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15d7, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15cf, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15cb, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15c9, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15cd, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15da, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15c2, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15c5, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15d2, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00165d78(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15ee, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15f0, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15e8, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15e4, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15e2, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15e6, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15f3, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15db, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15de, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15eb, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 func_00165EF0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1606, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1608, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1601, 2);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15fd, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15fb, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15ff, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x160b, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15f4, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x15f7, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1603, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00166068(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x161f, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1621, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1619, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1615, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1613, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1617, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1624, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x160c, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x160f, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x161c, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_001661e0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1638, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x163a, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00166358(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1651, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1653, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x164b, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1647, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1645, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1649, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1656, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x163e, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1641, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x164e, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_001664d0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x166a, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x166c, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1664, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1660, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x165e, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1662, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x166f, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1657, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x165a, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1667, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00166648(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1683, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1685, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x167d, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1679, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1677, 2);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x167b, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1688, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1670, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1673, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1680, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_001667c0(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x76:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x169d, 2);
            return ret;
        case 0x7a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x169f, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1697, 3);
            return ret;
        case 0x8d:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1693, 2);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1690, 3);
            return ret;
        case 0x91:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1695, 2);
            return ret;
        case 0x9a:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x16a2, 1);
            return ret;
        case 0x9b:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x1689, 3);
            return ret;
        case 0x9c:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x168c, 4);
            return ret;
        case 0x9e:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x169a, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

s32 FUN_00166938(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x16a9, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x16a6, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x16a3, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x16ac, 3);
            return ret;
        default:
            return FUN_001c2de0(D_00514A90);
    }
}

s32 FUN_00166a08(void* a, s32 b, u16 c) {
    s32 ret;
    switch (c) {
        case 0x77:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x16b5, 3);
            return ret;
        case 0x89:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x16b2, 3);
            return ret;
        case 0x8f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x16af, 3);
            return ret;
        case 0x9f:
            FUN_001c87d8(D_00514A90, &ret, (void*)(b + 0x6bc), 0x16b8, 3);
            return ret;
        default:
            return FUN_001c2d08(D_00514A90);
    }
}

#ifndef NON_MATCHING
INCLUDE_ASM("asm/nonmatchings/automobile3", func_00166AD8);
#endif

} // extern "C"

#else

INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015dc50);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015ddc8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015df40);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015e0b8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015e230);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015e3a8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015e520);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015e698);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015e7f8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015e8c8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015e998);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015ea70);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015ebe8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015ed60);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015eed8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015f028);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015f1a0);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015f318);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015f490);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015f608);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015f780);
INCLUDE_ASM("asm/nonmatchings/automobile3", func_0015F850);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015f868);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015f940);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015fa10);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015fae0);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015fc58);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015fdd0);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_0015fea0);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00160018);
INCLUDE_ASM("asm/nonmatchings/automobile3", func_00160190);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00160198);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00160268);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001603e0);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00160540);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00160610);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00160788);
INCLUDE_ASM("asm/nonmatchings/automobile3", func_00160900);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00160908);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001609c0);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00160a40);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00160b10);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00160be0);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00160cb0);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00160d80);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00160e50);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00160f28);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001610a0);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00161218);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00161270);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001612c8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00161320);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00161378);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00161448);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00161518);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001615e8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001616b8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00161788);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00161858);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00161928);
INCLUDE_ASM("asm/nonmatchings/automobile3", func_001619F8);
INCLUDE_ASM("asm/nonmatchings/automobile3", func_00161B70);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00161ce8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00161db8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00161e88);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00161f50);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00162018);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001620e8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001621b8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00162288);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00162358);
INCLUDE_ASM("asm/nonmatchings/automobile3", func_00162430);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00162438);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001625e0);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00162760);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001628e0);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00162a28);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00162bc0);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00162d68);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00162ef8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00163058);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00163208);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001633b0);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00163548);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001636b0);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00163780);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001638f8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00163a70);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00163be8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00163d60);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00163ed8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00164050);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001641c8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00164340);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001644b8);
INCLUDE_ASM("asm/nonmatchings/automobile3", func_00164630);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001647a8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00164920);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00164a98);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00164c00);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00164d78);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00164ef0);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00165068);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001651e0);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00165330);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001654a8);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00165620);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00165798);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00165910);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00165a88);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00165c00);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00165d78);
INCLUDE_ASM("asm/nonmatchings/automobile3", func_00165EF0);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00166068);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001661e0);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00166358);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001664d0);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00166648);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_001667c0);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00166938);
INCLUDE_ASM("asm/nonmatchings/automobile3", FUN_00166a08);
INCLUDE_ASM("asm/nonmatchings/automobile3", func_00166AD8);

#endif
