#include "common.h"
#include "CPool.h"
#include "CVector.h"
#include "misc_00408380.h"

template <class ForwardIter, class T>
inline void ws_fill(ForwardIter first, ForwardIter last, const T& val) {
    for (; first != last; ++first) {
        *first = val;
    }
}

extern "C" {
    extern u8 D_004CD128;
    extern u8* D_004E4910[];
    extern u8 D_0050AA08[];
    extern u8 D_0050AA18[];
    extern u8 D_0072F658[];
    extern u8 D_0050AB78[];
    extern u8 D_0050AB88[];
    extern u8 D_0050ABC0[];
    extern u8 D_0050ABD0[];
    extern u8 D_0051C660[];
    extern u8 D_00520F90[];
    extern CPool* D_00487A9C;
    extern CVector4 D_006FE980;
    extern void* D_0048F4F8;
    extern s32 D_0048702C;
    extern u8 D_006F3DB8[];
    extern u8 D_004ADC80[];
    extern s32 D_00487024;
    extern u8* D_0048F374;
    extern u8* D_004CD358;
    extern u8** D_00486518;
    extern s32 D_004CD10C;
    extern void* D_0048A2A0;
    extern s32 D_0050ABB8;
    extern GsState006EDCA0 D_006EDCA0;
    extern u8 D_004ADC90[];

    s32 FUN_00219d50(void*);
    void FUN_0023b128(void*);
    void FUN_00396450(void*);
    void FUN_00126668(void*);
    void FUN_0023ae88(void*);
    void FUN_00396750(void*);
    void FUN_00126698(void*);
    void FUN_002418f0(void*, s32);
    void FUN_0023d4d0(void*);
    void* FUN_002bb658(void);
    void* FUN_002bc730(void*, s32);
    void FUN_002aac20(void*, s32);
    void* FUN_00324a50(void*, void*, s32);
    void FUN_00403820(void*, s32);
    void FUN_0023c0d0(void*, void*);
    void FUN_002411c0(void*);
    void FUN_002415b0(void*, s32, s32);
    void FUN_0023d0b8(void*, s32);
    void FUN_00241f00(f32, f32, CVector4*);
    void FUN_0018ed28(CVector4*);
    void FUN_00317c90(void*, s32, u32);
    void FUN_002f5c80(s32);
    void FUN_002f5c38(f32, f32);
    void FUN_00471458(void);
    void FUN_00241278(void*, s32);
    void FUN_002417d0(void*, s32);
    void FUN_002414e8(void*, s32);
    s32 FUN_00476770(void*);
    void FUN_00240ed8(void*, void*);
    bool FUN_0023d570(void*, s32, u32);
    void FUN_0032e660(s32, s32);
    void FUN_0021d9e0(void);
    void FUN_00468318(s32);
    s32 FUN_002218f0(s32);
    void FUN_0032e750(s32, s32);
    void FUN_0023ced0(void*);
    void FUN_002bc9f8(void*, void*);
    void FUN_002411d0(void*, s32);
    void FUN_002419c8(void);
    void FUN_002419d0(void);
    void FUN_002413f8(s32);
    void FUN_00220730(s32, s32, s32);
    s32 FUN_002213d0(s32, s32, s32, s32, void (*)(s32), s32);
    void FUN_00221540(s32, const char*);
    void* FUN_00265880(void);
    void FUN_001cece8(void*, s32, s32, s32, s32, s32);
    void FUN_001cedf8(void*, s32);
    void FUN_001ced88(void*, s32, s32, s32);
    void FUN_00241a88(void*, u8*);
    void FUN_00470cf8(void);
    s32 FUN_0031c178(u8*);
    void FUN_0031c168(u8*, s32);
    s32 FUN_003673f8(s32);
    void FUN_0031c320(u8*, s32);
    void* FUN_002bd148(s32);
    void* FUN_003fb340(void*);
    void* FUN_003fb1a8(void*, void*);
    void FUN_004037e8(void*);
    void FUN_00460530(void (*)(void));
    void FUN_00317e00(GsState006EDCA0*, u32*, u32*);
    f32 FUN_0044a1e8(f32);
    void FUN_00403848(f32, f32, f32, f32, void*);
    void FUN_002f7090(void*);
    s32 FUN_00242078(void*, s32, s32);
    void FUN_0023cfe8(void*);
    bool FUN_002419f8(void*);
    void FUN_002208d0(s32);

    extern f32 D_006F4508;
    extern s32 D_004CD118;
    extern void* D_00488C60;
    extern void* D_0048F820;

    void FUN_0023afb0(void*);
    CVectorPad FUN_0024a0d8(u8**);
    s32 FUN_00367c98(void*, CVectorPad*, s32, s32);
    s32 FUN_002287e8(u8, u32);
    void FUN_003693a0(void*);
    void FUN_0045cfb8(void*, s32, s32);
    void* FUN_00471400(void);
    void FUN_003b6890(void*, s32);
    void FUN_00324ac0(void*, s32, s32);
    void FUN_00220840(s32, s32*);
    void FUN_00472cf8(void);
    void FUN_002419d8(void*);
    void FUN_002419e8(void*);
    void FUN_00241488(void*, s32*);
}

extern "C" void FUN_0023ae78(void* p);

extern "C" void* FUN_0023ae50(void* p) {
    FUN_0023ae78(p);
    return p;
}

extern "C" void FUN_0023ae78(void* p) {
    volatile u8* q = (volatile u8*)p;
    *(volatile u16*)(q + 0x8) = 0;
    *(volatile u32*)(q + 0x0) = 0;
    *(volatile u32*)(q + 0x4) = 0;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void FUN_0023ae88(void* p) {
    CVectorPad pos = FUN_0024a0d8(&D_004E4910[(u32)D_004CD128 * 100]);
    s32 first = FUN_00367c98(D_00488C60, &pos, 0, 1);
    s32 second = FUN_00367c98(D_00488C60, &pos, 1, 0);
    s32* fields = (s32*)p;
    if (first == 0) {
        fields[0] = 0;
    }
    if (second == 0) {
        fields[1] = 0;
    }
    u16* timer = (u16*)((u8*)p + 8);
    if (first != fields[0]) {
        fields[0] = first;
        *timer = 250;
    } else if (second != fields[1]) {
        if (first == 0) {
            fields[1] = second;
            *timer = 250;
        } else if (*timer != 0) {
            *timer = *timer - 1;
        }
    } else {
        if (first == 0 && second == 0) {
            *timer = 0;
            fields[0] = 0;
            fields[1] = 0;
        } else if (*timer != 0) {
            *timer = *timer - 1;
        }
    }
    FUN_0023afb0(p);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023ae88);
#endif

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_0023AFA8);

#ifdef NON_MATCHING
extern "C" void FUN_0023afb0(void* p) {
    s32* fields = (s32*)p;
    if (D_0048F374 == NULL) {
        FUN_00470cf8();
    }
    if (FUN_0031c178(D_0048F374) != 0) {
        if (D_0048F374 == NULL) {
            FUN_00470cf8();
        }
        u8* hud = D_0048F374;
        if (D_0048F374 == NULL) {
            FUN_00470cf8();
        }
        FUN_0031c168(hud, FUN_0031c178(D_0048F374));
        return;
    }
    s32 value = 0;
    if (fields[0] != 0) {
        value = FUN_003673f8(fields[0]);
    } else if (fields[1] != 0) {
        value = FUN_003673f8(fields[1]);
    }
    if (D_0048F374 == NULL) {
        FUN_00470cf8();
    }
    FUN_0031c168(D_0048F374, value);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023afb0);
#endif

extern "C" void FUN_0023b0b8(void* p);

extern "C" void* FUN_0023b090(void* p) {
    FUN_0023b0b8(p);
    return p;
}

extern "C" void FUN_0023b0b8(void* p) {
    *(u32*)p = 0;
}

extern "C" void FUN_0023b0c0(void** p) {
    u8** player = &D_004E4910[(u32)D_004CD128 * 100];
    if (FUN_00219d50(*player) != 0) {
        *p = *(void**)(*player + 0x480);
    } else {
        *p = NULL;
    }
    FUN_0023b128(p);
}

#ifdef NON_MATCHING
extern "C" void FUN_0023b128(void* p) {
    u8* vehicle = *(u8**)p;
    if (vehicle == NULL || vehicle == D_004CD358) {
        if (D_0048F374 == NULL) {
            FUN_00470cf8();
        }
        FUN_0031c320(D_0048F374, 0);
        return;
    }
    s32 modelIndex = *(s16*)(vehicle + 0x56);
    u8* modelInfo = NULL;
    if (modelIndex < D_004CD10C) {
        modelInfo = D_00486518[modelIndex];
    }
    if (D_0048A2A0 == NULL) {
        D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
    }
    void* text = FUN_003fb1a8(D_0048A2A0, (void*)((u32)modelInfo + 0x158));
    if (D_0048F374 == NULL) {
        FUN_00470cf8();
    }
    FUN_0031c320(D_0048F374, (s32)text);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023b128);
#endif

extern "C" void FUN_0023b218(void) {
    FUN_0023ae78(D_0050AA08);
    FUN_00396450(D_0050AA18);
    FUN_00126668(D_0072F658);
    FUN_0023b0b8(D_0050AB78);
}

extern "C" void FUN_0023b260(void) {
    FUN_0023ae88(D_0050AA08);
    FUN_00396750(D_0050AA18);
    FUN_00126698(D_0072F658);
    FUN_0023b0c0((void**)D_0050AB78);
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (delay-loop / scheduling diff only)
extern "C" void FUN_0023b2a8(s32 flag, s32 id) {
    if (id == 0xffff && flag != 0) {
        FUN_0023ae50(D_0050AA08);
        FUN_0023b090(D_0050AB78);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023b2a8);
#endif

extern "C" void FUN_0023b2a8(s32, s32);

extern "C" void FUN_0023b330(void) {
    FUN_0023b2a8(1, 0xffff);
}

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_0023B350);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023b3a8);

extern "C" int FUN_0023b810(void* p, int index) {
    return **(int**)((u8*)p + 0x1c) + index * 0xc;
}

extern "C" int FUN_0023b828(void* p, int value) {
    return value;
}

extern "C" void FUN_0023b830(void* p, u32 value) {
    *(u32*)(*(u32*)((u8*)p + 0x5ac) + *(u32*)((u8*)p + 0x5bc) * 4) = value;
    *(u32*)((u8*)p + 0x5bc) = (*(u32*)((u8*)p + 0x5bc) + 1) & (*(u32*)((u8*)p + 0x5c0) - 1);
}

#ifdef NON_MATCHING
extern "C" void FUN_0023b860(void* p) {
    FUN_002418f0(p, 1);
    FUN_0023d4d0(p);
    u8* base = (u8*)p;
    ws_fill((u32*)(base + 0x418), (u32*)(base + 0x5a8), 0);
    *(u32*)(*(u8**)(base + 0x248) + 0x18) = 0;
    *(u32*)(*(u8**)(base + 0x250) + 0x18) = 0;
    *(u32*)(*(u8**)(base + 0x258) + 0x18) = 0;
    *(u32*)(base + 0x5d4) = 0;
    *(u32*)(base + 0x260) = 0;
    *(u32*)(base + 0x5d0) = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023b860);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void FUN_0023b8e8(void* p, s32 mode) {
    u8* base = (u8*)p;
    if (*(u32*)(D_006F3DB8 + 0x12c) == 0) {
        FUN_003693a0(D_006F3DB8);
    }
    if (mode == 3 || mode == 0) {
        u8* mem = (u8*)FUN_002bc730(FUN_002bb658(), 0x370000);
        *(u8**)(base + 0x28) = mem;
        if (*(u32*)(*(u8**)(base + 0x248) + 0x10) == 0) {
            *(u8**)(base + 0xdc) = mem + 0xdc000;
            *(u8**)(base + 0x17c) = mem + 0x1b8000;
            *(u8**)(base + 0x230) = mem + 0x294000;
            *(u8**)(base + 0x3c) = mem;
        }
        u8* buffer = (u8*)FUN_002bc730(D_006F3DB8, *(s32*)(base + 0x5c0) << 2);
        *(u8**)(base + 0x5ac) = buffer;
        FUN_0045cfb8(buffer, 0, *(s32*)(base + 0x5c0) << 2);
        *(u32*)(base + 0x5bc) = 0;
        *(u32*)(base + 0x5b0) = 0;
        *(u32*)(base + 0x5b4) = 0;
        *(u32*)(base + 0x5b8) = 0;
    } else {
        FUN_002418f0(p, 1);
        FUN_0023ced0(p);
        u8* sub = *(u8**)(base + 0x258);
        *(u32*)(sub + 0) = 0;
        *(u32*)(sub + 8) = 0xffffffffu;
        sub = *(u8**)(base + 0x25c);
        *(u32*)(sub + 0) = 0;
        *(u32*)(sub + 8) = 0xffffffffu;
        sub = *(u8**)(base + 0x250);
        *(u32*)(sub + 0) = 0;
        *(u32*)(sub + 8) = 0xffffffffu;
        sub = *(u8**)(base + 0x254);
        *(u32*)(sub + 0) = 0;
        *(u32*)(sub + 8) = 0xffffffffu;
        u8* obj = *(u8**)(base + 0x1c);
        if (obj != NULL) {
            for (s32 i = 0; i < *(s32*)(obj + 0x12c); i++) {
                *(u32*)(*(u8**)obj + i * 0xc + 4) = 0;
                obj = *(u8**)(base + 0x1c);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023b8e8);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_0023ba70(void* p) {
    u8* base = (u8*)p;
    if (*(s32*)(base + 0x20) == 0) {
        *(s32*)(base + 0x14) = 0x63d400;
        u8* mem = (u8*)FUN_002bc730(FUN_002bb658(), *(s32*)(base + 0x14));
        *(u8**)(base + 0x20) = mem;
        *(u32*)(base + 0x270) = 0;
        *(u8**)(base + 0x21c) = mem + 0x561400;
        *(u8**)(base + 0x24) = mem + 0x561400;
        if (*(s32*)(D_0051C660 + 0x130) == 0) {
            FUN_002aac20(D_0051C660, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023ba70);
#endif

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023baf0);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 FUN_0023bdf8(void* p, s32 x, s32 y) {
    void* mgr = FUN_00471400();
    FUN_003b6890(mgr, 0);
    if (FUN_00242078(p, x, y) != 0) {
        return 1;
    }
    u8* base = (u8*)p;
    u8* sector = *(u8**)(base + 0x25c);
    if (*(u32*)(sector + 0x10) == 0) {
        u8* queue = *(u8**)(base + 0x258);
        if (*(u32*)(queue + 4) != 0) {
            return 0;
        }
        *(u32*)(sector + 0) = 0;
        *(u32*)(sector + 8) = 0xffffffffu;
        queue = *(u8**)(base + 0x258);
        *(u32*)(queue + 8) = 0xffffffffu;
        *(u32*)(queue + 0) = 0;
        u32 tmp = *(u32*)(sector + 0x10);
        *(u32*)(sector + 0x10) = *(u32*)(queue + 0x10);
        *(u32*)(queue + 0x10) = tmp;
    }
    u8* obj = *(u8**)(base + 0x1c);
    if (obj == NULL) {
        return 1;
    }
    u8* entry = NULL;
    if ((u32)x < 11 && y >= 0 && y < 13) {
        s32 count = *(s32*)(obj + 0x2d0);
        if (count > 0) {
            u8* list = *(u8**)(obj + 0x2d4);
            for (s32 i = 0; i < count; i++) {
                u8* candidate = list + i * 0x10;
                if (*(u16*)candidate == x && *(u16*)(candidate + 2) == y) {
                    entry = candidate;
                    break;
                }
            }
        }
    }
    if (entry == NULL) {
        return 1;
    }
    if (*(s32*)(entry + 8) != 0) {
        sector = *(u8**)(base + 0x25c);
        *(s32*)(sector + 8) = x;
        *(s32*)(sector + 0xc) = y;
        FUN_002414e8(p, (s32)entry);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023bdf8);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_0023bf38(void* p, void* buf) {
    struct { u32 tag; u32 pad; } hdr;
    hdr.tag = 0x41524541;
    hdr.pad = 0;
    void* volatile res = FUN_00324a50(&hdr, buf, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023bf38);
#endif

struct DummyBuilding { u8 pad[0x60]; };

extern "C" void FUN_0023bf70(void* p) {
    CPool* pool = D_00487A9C;
    u8* obj = *(u8**)((u8*)p + 0x1c);
    for (s32 i = 0; i < *(s32*)(obj + 0x2b0); i++) {
        s32 idx = *(s32*)(*(u8**)(obj + 0x2b4) + i * 0x1c);
        *(DummyBuilding**)(*(u8**)(*(u8**)((u8*)p + 0x1c) + 0x2b4) + i * 0x1c) = pool->GetSlot<DummyBuilding>(idx);
        obj = *(u8**)((u8*)p + 0x1c);
    }
}

#ifdef NON_MATCHING
extern "C" void FUN_0023c018(void* p, void* info, u32 flags) {
    u8* hdr = (u8*)info;
    u32 tagged = flags | 0x80000000u;
    u8* list = *(u8**)(hdr + 4);
    for (s32 i = 0; i < *(s32*)hdr; i++) {
        u8* item = list + i * 8;
        int entryAddr = FUN_0023b810(p, *(u16*)item);
        s32* entry = (s32*)entryAddr;
        if (entry[1] != 0) {
            FUN_0023b830(p, (u32)entry[1]);
            entry[1] = 0;
        }
        entry[2] = (s32)tagged;
        entry[0] = *(s32*)(item + 4);
        FUN_0023b828(p, entryAddr);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c018);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_0023c0d0(void* p, void* info) {
    if (info != NULL) {
        u8* hdr = (u8*)info;
        u8* list = *(u8**)(hdr + 4);
        for (s32 i = 0; i < *(s32*)hdr; i++) {
            u8* item = list + i * 8;
            int entryAddr = FUN_0023b810(p, *(u16*)item);
            s32* entry = (s32*)FUN_0023b828(p, entryAddr);
            if (entry[0] == *(s32*)(item + 4)) {
                FUN_0023b830(p, (u32)entry[1]);
                entry[0] = 0;
                entry[1] = 0;
            }
        }
    }
    FUN_002411c0(p);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c0d0);
#endif

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c188);

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_0023C520);

extern "C" void FUN_0023c528(void) {
}

#ifdef NON_MATCHING
extern "C" void FUN_0023c530(void* p) {
    u8* base = (u8*)p;
    u32* ptr;
    ptr = *(u32**)(base + 0x248);
    if (ptr[1] != 0) ptr[1]--;
    ptr = *(u32**)(base + 0x250);
    if (ptr[1] != 0) ptr[1]--;
    ptr = *(u32**)(base + 0x258);
    if (ptr[1] != 0) ptr[1]--;
    ptr = *(u32**)(base + 0x24c);
    if (ptr[1] != 0) ptr[1]--;
    ptr = *(u32**)(base + 0x254);
    if (ptr[1] != 0) ptr[1]--;
    ptr = *(u32**)(base + 0x25c);
    if (ptr[1] != 0) ptr[1]--;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c530);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_0023c5b0(void* p) {
    u8* base = (u8*)p;
    if (*(s32*)(base + 0x264) != 0) {
        return;
    }
    u32 head = *(u32*)(base + 0x5b0);
    u32 tail = *(u32*)(base + 0x5b4);
    if (head != tail) {
        s32* buffer = *(s32**)(base + 0x5ac);
        s32* cur = buffer + head;
        if (tail < head) {
            s32 size = *(s32*)(base + 0x5c0);
            s32* end = buffer + size;
            while (cur != end) {
                s32 value = *cur;
                if (value != 0) {
                    FUN_002bc9f8(D_006F3DB8, (void*)value);
                }
                *cur = 0;
                cur++;
            }
            buffer = *(s32**)(base + 0x5ac);
            tail = *(u32*)(base + 0x5b4);
            cur = buffer;
        }
        s32* end = buffer + tail;
        while (cur != end) {
            s32 value = *cur;
            if (value != 0) {
                FUN_002bc9f8(D_006F3DB8, (void*)value);
            }
            *cur = 0;
            cur++;
        }
    }
    u32 mid = *(u32*)(base + 0x5b8);
    *(u32*)(base + 0x5b0) = *(u32*)(base + 0x5b4);
    *(u32*)(base + 0x5b8) = *(u32*)(base + 0x5bc);
    *(u32*)(base + 0x5b4) = mid;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c5b0);
#endif

extern "C" void FUN_003cd8a0(void* p);
extern "C" void FUN_0023c530(void* p);
extern "C" void FUN_0023c5b0(void* p);

extern "C" void FUN_0023c6b0(void* p) {
    FUN_003cd8a0(p);
    for (int i = 2; i >= 0; i--) {
        FUN_0023c530(p);
        FUN_0023c5b0(p);
    }
}

__asm__(".balign 8\n");
extern "C" void FUN_0023c700(void) {
    FUN_00403820(D_0050AB88, 2);
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
extern "C" void FUN_0023c728(f32 width, f32 height) {
    if (D_0050ABB8 == 0) {
        FUN_004037e8(D_0050AB88);
        D_0050ABB8 = 1;
        FUN_00460530(FUN_0023c700);
    }
    u32 flags[2];
    FUN_00317e00(&D_006EDCA0, &flags[0], &flags[1]);
    f32 offsetX = 0.0f;
    if (flags[0] == 0) {
        offsetX = -FUN_0044a1e8(width * 0.5f);
    }
    f32 offsetY = 0.0f;
    if (flags[1] == 0) {
        offsetY = -FUN_0044a1e8(height * 0.5f);
    }
    FUN_00403848(width, offsetX, height, offsetY, D_0050AB88);
    FUN_002f7090(D_0050AB88);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c728);
#endif

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023c820);

#ifdef NON_MATCHING
extern "C" void FUN_0023ce30(void* p) {
    FUN_0023ced0(p);
    FUN_0023c6b0(p);
    u8* base = (u8*)p;
    u8* obj = *(u8**)(base + 0x1c);
    for (s32 i = 0; i < *(s32*)(obj + 0x12c); i++) {
        u8* entry = *(u8**)obj + i * 0xc;
        if (*(s32*)(entry + 4) != 0) {
            FUN_002bc9f8(D_006F3DB8, *(void**)(entry + 4));
        }
        obj = *(u8**)(base + 0x1c);
        *(u32*)(*(u8**)obj + i * 0xc + 4) = 0;
        obj = *(u8**)(base + 0x1c);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023ce30);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_0023ced0(void* p) {
    u8* base = (u8*)p;
    if (*(u8**)(base + 0x1c) == NULL) {
        return;
    }
    *(s32*)(base + 0x264) = 0;
    u8* list = *(u8**)(base + 0x250);
    if (*(u32*)list != 0) {
        s32 count = *(s32*)(list + 0x1c);
        for (s32 i = 0; i < count; i++) {
            u8* item = *(u8**)(list + 0x20 + i * 4);
            if (item == NULL) {
                continue;
            }
            u8* entries = *(u8**)item;
            s32 numEntries = *(u16*)(item + 4);
            for (s32 j = 0; j < numEntries; j++) {
                u8* entryData = entries + j * 8;
                s32 index = *(s32*)entryData;
                s32 expected = *(s32*)(entryData + 4);
                u8* obj = *(u8**)(base + 0x1c);
                s32* entry = (s32*)(*(u8**)obj + index * 0xc);
                if (entry[0] == expected) {
                    entry[0] = 0;
                    if (entry[1] != 0) {
                        FUN_0023b830(p, (u32)entry[1]);
                        entry[1] = 0;
                    }
                }
            }
        }
        *(u32*)(*(u8**)(base + 0x250)) = 0;
    }
    FUN_0023cfe8(p);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023ced0);
#endif

extern "C" void FUN_0023cfe8(void* p) {
    u8* base = (u8*)p;
    u8* sub = *(u8**)(base + 0x254);
    u8* ptr = *(u8**)(sub + 0x10);
    if (ptr != NULL && *(s32*)sub != 0) {
        FUN_0023c0d0(p, ptr + 0x20);
        **(u32**)(base + 0x254) = 0;
        FUN_002411c0(p);
    }
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/world_sectors", func_0023D040);

extern "C" bool FUN_0023d050(void* p) {
    u8* base = (u8*)p;
    FUN_002411c0(p);
    if (*(s32*)(base + 0x264) != 0) {
        return false;
    }
    FUN_002418f0(p, 1);
    *(s32*)(base + 0x268) = 1;
    s32* sub = *(s32**)(base + 0x248);
    FUN_002415b0(p, sub[2], sub[3]);
    FUN_002411c0(p);
    return true;
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
extern "C" void FUN_0023d0b8(void* p, s32 index) {
    u8* base = (u8*)p;
    u8* obj = *(u8**)(base + 0x1c);
    if (obj == NULL) {
        return;
    }
    *(u8**)(base + 0x260) = NULL;
    s32 count = *(s32*)(obj + 0x2c0);
    u8* entries = *(u8**)(obj + 0x2c4);
    for (s32 i = 0; i < count; i++) {
        u8* entry = entries + i * 6;
        u8 slot = entry[2];
        if (*(u32*)(base + 0x418 + slot * 4) == entry[3]) {
            u8* current = *(u8**)(base + 0x260);
            if (current == NULL) {
                *(u8**)(base + 0x260) = entry;
            } else if (slot == index) {
                *(u32*)(base + 0x418 + current[2] * 4) = 0;
                *(u8**)(base + 0x260) = entry;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d0b8);
#endif

#ifdef NON_MATCHING
extern "C" u64 FUN_0023d158(void* p, u32 id) {
    FUN_002411c0(p);
    u8* base = (u8*)p;
    for (s32 i = 0; ; i++) {
        u8* obj = *(u8**)(base + 0x1c);
        if (i >= *(s32*)(obj + 0x2b0)) {
            break;
        }
        u8* entry = *(u8**)(obj + 0x2b4) + i * 0x1c;
        if (*(u32*)entry != 0 && *(u32*)(entry + 4) == id) {
            return (u64)(u32)GetBuildingPoolIndex(D_00487A9C, *(void**)entry);
        }
    }
    return (u64)-1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d158);
#endif

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d1f0);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void FUN_0023d3a0(void* p, s32 id, s32 value) {
    FUN_002411c0(p);
    u8* base = (u8*)p;
    u8* obj = *(u8**)(base + 0x1c);
    bool matched = false;
    for (s32 i = 0; i < *(s32*)(obj + 0x2b0); i++) {
        s32* entry = (s32*)(*(u8**)(obj + 0x2b4) + i * 0x1c);
        if (entry[0] != 0) {
            if (id == entry[1]) {
                if (value == 0) {
                    FUN_0023d570(p, entry[5], 0);
                    matched = true;
                    obj = *(u8**)(base + 0x1c);
                    s32* e = (s32*)(*(u8**)(obj + 0x2b4) + i * 0x1c);
                    FUN_0032e660(e[0], e[3]);
                    obj = *(u8**)(base + 0x1c);
                } else if (entry[2] == value) {
                    FUN_0023d570(p, entry[5], value);
                    matched = true;
                    obj = *(u8**)(base + 0x1c);
                    s32* e = (s32*)(*(u8**)(obj + 0x2b4) + i * 0x1c);
                    FUN_0032e660(e[0], e[4]);
                    obj = *(u8**)(base + 0x1c);
                } else {
                    obj = *(u8**)(base + 0x1c);
                }
            } else if (matched) {
                FUN_002411c0(p);
                return;
            } else {
                obj = *(u8**)(base + 0x1c);
            }
        } else {
            obj = *(u8**)(base + 0x1c);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d3a0);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_0023d4d0(void* p) {
    FUN_002411c0(p);
    u8* base = (u8*)p;
    u8* obj = *(u8**)(base + 0x1c);
    for (s32 i = 0; i < *(s32*)(obj + 0x2b0); i++) {
        s32* entry = (s32*)(*(u8**)(obj + 0x2b4) + i * 0x1c);
        if (entry[0] != 0) {
            FUN_0023d570(p, entry[5], 0);
            s32* entry2 = (s32*)(*(u8**)(*(u8**)(base + 0x1c) + 0x2b4) + i * 0x1c);
            FUN_0032e660(entry2[0], entry2[3]);
        }
        obj = *(u8**)(base + 0x1c);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d4d0);
#endif

#ifdef NON_MATCHING
extern "C" bool FUN_0023d570(void* p, s32 idx, u32 val) {
    FUN_002411c0(p);
    u8* base = (u8*)p;
    u32* slot = (u32*)(base + 0x418 + idx * 4);
    if (*slot != val) {
        *slot = val;
        *(u32*)(*(u8**)(base + 0x258) + 0x18) = 0;
        *(u32*)(*(u8**)(base + 0x250) + 0x18) = 0;
        *(u32*)(*(u8**)(base + 0x248) + 0x18) = 0;
        FUN_0023d0b8(p, idx);
        FUN_002411c0(p);
        return true;
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d570);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void FUN_0023d600(void* p) {
    FUN_002411c0(p);
    u8* base = (u8*)p;
    u8* queue = *(u8**)(base + 0x258);
    u8* sub = *(u8**)(queue + 0x20);
    s32 count = *(u16*)(sub + 0x2c);
    u8* entries = *(u8**)(sub + 0x30);
    for (s32 i = count - 1; i >= 0; i--) {
        u8* elem = entries + i * 4;
        u8 kind = elem[0];
        bool pass;
        if (kind == 0xff) {
            pass = true;
        } else if ((kind & 0x80) == 0) {
            pass = ((u32)elem[1] == *(u32*)(base + 0x418 + kind * 4));
        } else {
            pass = FUN_002287e8(elem[1], kind & 0x7f) != 0;
        }
        if (pass) {
            s32 idx = *(s32*)(base + 0x414);
            *(s32*)(base + 0x294 + idx * 8) = 1;
            *(u32*)(base + 0x298 + idx * 8) =
                *(u32*)(*(u8**)(base + 0x1c) + 4) + (u32)*(u16*)(elem + 2) * 0x20;
            *(s32*)(base + 0x414) = idx + 1;
        }
    }
    FUN_002411c0(p);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d600);
#endif

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023d740);

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_0023E324);

#ifdef NON_MATCHING
extern "C" void FUN_0023e328(void* p) {
    CVector4 v;
    s32* sub = *(s32**)((u8*)p + 0x248);
    FUN_00241f00((f32)sub[2], (f32)sub[3], &v);
    CVector4 neg(-v.x, -v.y, -v.z);
    D_006FE980 = neg;
    FUN_0018ed28(&neg);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023e328);
#endif

extern "C" void FUN_0023e3c0(u32, u32, u32, s32);
extern "C" void FUN_00175198(s32, s32);

extern "C" void FUN_0023e3a0(s32 value) {
    FUN_00175198(6, value ^ 1);
}

#ifdef NON_MATCHING
extern "C" void FUN_0023e3c0(u32 a, u32 b, u32 c, s32 d) {
    u32 flags = 1;
    switch (a) {
    case 1:
        flags = 2;
        break;
    case 2:
        flags = 8;
        break;
    case 3:
        flags = 14;
        break;
    case 4:
        flags = 4;
        break;
    case 5:
        flags = 6;
        break;
    case 6:
        flags = 12;
        break;
    case 7:
        flags = 10;
        break;
    default:
        goto done;
    }
    flags |= 1;
done:
    flags |= (b << 3) & 0xff0;
    if (d != 0) {
        flags |= 0x1000;
    }
    FUN_00317c90(D_00520F90, 0x47, flags | 0x50000);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023e3c0);
#endif

extern "C" void FUN_0023e470(void) {
    FUN_0023e3c0(7, 0xf0, 0xff, 1);
}

extern "C" void FUN_0023e498(void) {
    FUN_0023e3c0(7, 0x10, 0xff, 0);
}

extern "C" void FUN_0023e4c0(void) {
}

extern "C" void FUN_0023e4c8(f32 val) {
    if (val == 0.0f) {
        FUN_002f5c80(0);
    } else {
        FUN_002f5c80(1);
        f32 off = val * 1e-6f;
        FUN_002f5c38(0.01f - off, 0.99f - off);
    }
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023e548);

extern "C" void FUN_002f6268(s32, s32, void*);

extern "C" void FUN_0023e6f8(void* p) {
    FUN_002f6268(0, 0x40, p);
}

extern "C" void FUN_0023e720(void* p) {
    FUN_002f6268(0, 0x10, p);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_0023e748);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (tail fragment of FUN_0023e748).
// Processes one overlay entry and performs the final draw-state cleanup
// when the entry cursor reaches the end of the list.
extern "C" void func_002404C8(void* p, u8* entry, u32 alpha, CVector4* pos, s32 prevMode) {
    u8* base = (u8*)p;

    if (prevMode == 6) {
        FUN_0023e3c0(7, 0x10, 0xff, 0);
        FUN_00175198(8, 5);
        FUN_00175198(9, 6);
        *(u32*)(base + 0x5cc) = 0;
        FUN_0023e4c0();
        *(u32*)(base + 0x5c8) = 0;
        FUN_0023e4c8(*(f32*)(base + 0x5c8));
        FUN_0023e3a0(0);
    } else if (prevMode == 7) {
        FUN_0023e3c0(7, 0x10, 0xff, 0);
    }

    u8 mode = entry[8] >> 4;
    FUN_0023e3c0(7, 0x10, 0xff, 0);

    bool commonDraw = true;
    f32 drawLevel = 0.0f;
    switch (mode) {
    case 0:
        FUN_0023e4c0();
        *(u32*)(base + 0x5cc) = 1;
        drawLevel = -4.0f;
        break;
    case 1:
        drawLevel = -4.0f;
        break;
    case 2:
        drawLevel = -2.0f;
        break;
    case 5:
        FUN_0023e3a0(1);
        *(f32*)(base + 0x5c8) = 2.0f;
        FUN_0023e4c8(2.0f);
        *(u32*)(base + 0x5cc) = 1;
        FUN_0023e4c0();
        commonDraw = false;
        break;
    case 6:
        *(u32*)(base + 0x5cc) = 1;
        FUN_0023e4c0();
        FUN_0023e3c0(7, 0x10, 0xff, 0);
        FUN_00175198(8, 5);
        FUN_00175198(9, 2);
        *(f32*)(base + 0x5c8) = 2.0f;
        FUN_0023e4c8(2.0f);
        FUN_0023e3a0(1);
        commonDraw = false;
        break;
    default:
        commonDraw = false;
        break;
    }

    if (commonDraw) {
        *(f32*)(base + 0x5c8) = drawLevel;
        FUN_0023e4c8(drawLevel);
    }
    if (mode == 7) {
        FUN_0023e3c0(7, alpha, 0xff, 1);
    }

    if (entry[0xb] == 0) {
        FUN_00240ed8(p, *(void**)(entry + 4));
    } else {
        FUN_00241a88(p, (u8*)*(void**)(entry + 4));
    }

    u8* next = entry + 0xc;
    if (next != *(u8**)(base + 0x32b8)) {
        return;
    }

    FUN_0023e3c0(6, 0x10, 0xff, 0);
    FUN_0023e3a0(0);
    *(u32*)(base + 0x5c8) = 0;
    FUN_0023e4c8(0.0f);
    FUN_0018ed28(pos);
    D_006FE980.x = pos->x;
    D_006FE980.y = pos->y;
    D_006FE980.z = pos->z;
    D_006FE980.pad = pos->pad;
    if (D_00487024 == 0) {
        u8* r = (u8*)FUN_00265880();
        FUN_001cece8(*(void**)(r + 8), 0xff, 0xff, 0xff, 0, 0);
    } else {
        u8* r = (u8*)FUN_00265880();
        FUN_001cece8(*(void**)(r + 8), 0x80, 0x80, 0x80, 0, 0);
    }
    u8* r = (u8*)FUN_00265880();
    FUN_001cedf8(*(void**)(r + 8), 0xff);
    r = (u8*)FUN_00265880();
    FUN_001ced88(*(void**)(r + 8), 0, 0, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", func_002404C8);
#endif

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002407b8);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002409c8);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00240ed8);

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_002411B8);

extern "C" void FUN_002411c0(void* p) {
}

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_002411C8);

#ifdef NON_MATCHING
extern "C" void FUN_002411d0(void* p, s32 flag) {
    u8* base = (u8*)p;
    if (flag == 0) {
        if ((*(u32*)(base + 0x270) & 3) != 0) {
            *(u32*)(base + 0x270) = 0;
        }
    } else if (*(s32*)(base + 0x27c) == 0) {
        *(u32*)(base + 0x270) = 0;
    } else {
        do {
            FUN_0021d9e0();
            FUN_00468318(1000);
        } while (FUN_002218f0(4) != 0);
        if (*(s32*)(base + 0x26c) == 0) {
            if (D_0048F4F8 == NULL) {
                FUN_00471458();
            }
            FUN_00241278(D_0048F4F8, *(s32*)(base + 0x27c));
            *(u32*)(base + 0x270) = 0;
        } else {
            *(u32*)(base + 0x270) = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002411d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void FUN_00241278(void* p, s32 handle) {
    u8* base = (u8*)p;
    s32 status = -1;
    FUN_00220840(handle, &status);
    if (*(s32*)(base + 0x27c) != handle) {
        return;
    }
    if (FUN_002419f8(p)) {
        return;
    }
    s32 mode = *(s32*)(base + 0x284);
    s32 count;
    *(s32*)(base + 0x27c) = 0;
    s32 requiredSize = *(s32*)(base + 0x290);
    if (mode == 1) {
        u8* desc = *(u8**)(base + 0x288);
        if (*(u32*)desc == 0x746578) {
            requiredSize -= 0x20;
        }
    }
    if (status < requiredSize) {
        goto setFlag2;
    }
    if (mode == 1) {
        u8* queue = *(u8**)(base + 0x258);
        s32 count = *(s32*)(queue + 0x1c);
        if (count == 0) {
            return;
        }
        u8* desc = *(u8**)(base + 0x288);
        u32 entry = *(u32*)(queue + 0x20 + (count - 1) * 4);
        struct {
            u32 desc0;
            u32 desc1;
            u32 entry;
        } args;
        args.desc0 = *(u32*)desc;
        args.desc1 = *(u32*)(desc + 4);
        args.entry = entry;
        FUN_00324ac0(&args, (s32)desc, (s32)entry);
        if (args.entry == 0) {
            goto setFlag2;
        }
        queue = *(u8**)(base + 0x258);
        if (*(s32*)(queue + 0x1c) == mode) {
            FUN_0023d600(p);
        }
    } else if (mode == 2) {
        u8* sector = *(u8**)(base + 0x25c);
        FUN_0023bf38(p, (void*)*(u32*)(sector + 0x10));
    }
    *(s32*)(base + 0x284) = 0;
    *(s32*)(base + 0x288) = 0;
    count = *(s32*)(base + 0x414);
    if (count == 0) {
        FUN_002419e8(p);
        return;
    }
    count--;
    *(s32*)(base + 0x414) = count;
    FUN_00241488(p, (s32*)(base + 0x294 + count * 8));
    if (*(s32*)(base + 0x27c) != 0) {
        return;
    }
setFlag2:
    FUN_002419d8(p);
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241278);
#endif

extern "C" void FUN_002413f8(s32 val) {
    if (D_0048F4F8 == NULL) {
        FUN_00471458();
    }
    FUN_00241278(D_0048F4F8, val);
}

extern "C" void FUN_00241440(s32 val) {
    if (D_0048F4F8 == NULL) {
        FUN_00471458();
    }
    FUN_00241278(D_0048F4F8, val);
}

#ifdef NON_MATCHING
extern "C" void FUN_00241488(void* p, s32* msg) {
    if (msg != NULL) {
        switch (msg[0]) {
        case 1:
            FUN_002417d0(p, msg[1]);
            break;
        case 2:
            FUN_002414e8(p, msg[1]);
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241488);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_002414e8(void* p, s32 descAddr) {
    if (descAddr == 0) {
        return;
    }
    u8* base = (u8*)p;
    if (*(s32*)(base + 0x26c) != 0) {
        return;
    }
    FUN_002419c8();
    if (*(s32*)(base + 0x27c) != 0) {
        FUN_002411d0(p, 1);
    }
    u8* d = (u8*)(u32)descAddr;
    *(u8**)(base + 0x288) = d;
    *(s32*)(base + 0x284) = 2;
    s32 v1 = *(s32*)(d + 4);
    *(s32*)(base + 0x28c) = v1;
    s32 v2 = *(s32*)(d + 8);
    *(s32*)(base + 0x290) = v2;
    FUN_00220730(*(s32*)(base + 0x278), v1, 0);
    u8* sub = *(u8**)(base + 0x25c);
    s32 handle = FUN_002213d0(*(s32*)(base + 0x278), *(s32*)(sub + 0x10), v2,
                              500, FUN_002413f8, 0);
    *(s32*)(base + 0x27c) = handle;
    FUN_00221540(handle, (const char*)D_004ADC80);
    FUN_002419d0();
    *(s32*)(base + 0x270) = 4;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002414e8);
#endif

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002415b0);

#ifdef NON_MATCHING
extern "C" void FUN_002417d0(void* p, s32 descAddr) {
    u8* base = (u8*)p;
    if (descAddr == 0) {
        u8* queue = *(u8**)(base + 0x258);
        *(s32*)(queue + 8) = -1;
        *(s32*)(queue + 0) = 0;
        return;
    }
    if (*(s32*)(base + 0x26c) != 0) {
        return;
    }
    if (*(s32*)(base + 0x27c) != 0) {
        FUN_002411d0(p, 1);
    }
    FUN_002419c8();
    u8* desc = (u8*)(u32)descAddr;
    *(u8**)(base + 0x288) = desc;
    *(s32*)(base + 0x284) = 1;
    s32 version = *(s32*)(desc + 0x18);
    *(s32*)(base + 0x28c) = version;
    *(s32*)(base + 0x290) = *(s32*)(desc + 8);
    FUN_00220730(*(s32*)(base + 0x278), version, 0);
    u8* queue = *(u8**)(base + 0x258);
    u32 addr = *(u32*)(base + 0x280);
    s32 count = *(s32*)(queue + 0x1c);
    *(u32*)(queue + 0x20 + count * 4) = addr;
    *(s32*)(queue + 0x1c) = count + 1;
    *(u32*)(base + 0x280) = addr + ((*(u32*)(desc + 0xc) + 0xfU) & ~0xfU);
    s32 handle = FUN_002213d0(*(s32*)(base + 0x278), (s32)addr, *(s32*)(base + 0x290), 500, FUN_00241440, 0);
    *(s32*)(base + 0x27c) = handle;
    FUN_00221540(handle, (const char*)D_004ADC90);
    FUN_002419d0();
    *(s32*)(base + 0x270) = 4;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002417d0);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_002418f0(void* p, s32 flag) {
    u8* base = (u8*)p;
    if (flag != 0) {
        if (*(s32*)(*(u8**)(base + 0x250) + 4) != 0 ||
            *(s32*)(*(u8**)(base + 0x248) + 4) != 0) {
            FUN_0023c6b0(p);
        }
        if (*(s32*)(base + 0x264) != 0) {
            FUN_0023ced0(p);
        }
    }
    if (!FUN_002419f8(p)) {
        FUN_002419c8();
        *(s32*)(base + 0x26c) = 1;
        FUN_002208d0(*(s32*)(base + 0x27c));
        FUN_002419d0();
        FUN_002411d0(p, 1);
        u8* q = *(u8**)(base + 0x25c);
        *(s32*)(base + 0x284) = 0;
        *(s32*)(base + 0x26c) = 0;
        *(s32*)(q + 0) = 0;
        *(s32*)(q + 8) = -1;
        q = *(u8**)(base + 0x258);
        *(s32*)(q + 8) = -1;
        *(s32*)(q + 0) = 0;
        *(s32*)(base + 0x27c) = 0;
    } else {
        *(s32*)(base + 0x27c) = 0;
    }
    *(s32*)(base + 0x284) = 0;
    *(s32*)(base + 0x288) = 0;
    *(s32*)(base + 0x414) = 0;
    *(s32*)(base + 0x270) = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002418f0);
#endif

extern "C" void FUN_002419c8(void) {
}

extern "C" void FUN_002419d0(void) {
}

extern "C" void FUN_002419d8(void* p) {
    *(u32*)((u8*)p + 0x270) |= 2;
}

extern "C" void FUN_002419e8(void* p) {
    *(u32*)((u8*)p + 0x270) |= 1;
}

extern "C" bool FUN_002419f8(void* p) {
    bool result = false;
    if (*(u32*)((u8*)p + 0x270) == 0) {
        result = *(u32*)((u8*)p + 0x27c) == 0;
    }
    return result;
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
extern "C" s32 FUN_00241a18(void* p) {
    FUN_002418f0(p, 1);
    u8* base = (u8*)p;
    s32* ptr;
    ptr = *(s32**)(base + 0x258);
    ptr[0] = 0;
    ptr[2] = -1;
    ptr = *(s32**)(base + 0x25c);
    ptr[2] = -1;
    ptr[0] = 0;
    s32 res = *(s32*)(*(u8**)(base + 0x258) + 0x10);
    if (res == 0) {
        res = *(s32*)(*(u8**)(base + 0x25c) + 0x10);
    }
    return res;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241a18);
#endif

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_00241A78);

extern "C" s32 FUN_00241a80(void) {
    return 0;
}

#ifdef NON_MATCHING
extern "C" void FUN_00241a88(void* p, u8* msg) {
    if (0xe6670U - FUN_00476770(D_00520F90) > 0x12bffU && D_0048702C != 0) {
        u8 buf[0x50];
        u16 a = *(u16*)(msg + 6);
        u32 b = *(u32*)(msg + 8);
        *(u16*)(buf + 2) = a;
        *(u32*)(buf + 0xc) = b;
        FUN_00240ed8(p, buf);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241a88);
#endif

extern "C" void FUN_00241b08(void* p) {
    u8* base = (u8*)p;
    ws_fill((u16*)(base + 0x32a4), (u16*)(base + 0x32b4), -1);
    *(u32*)(base + 0x1fe0) = 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241b58);

INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241d28);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void FUN_00241f00(f32 x, f32 y, CVector4* out) {
    f32 z = (f32)((s32)(D_006F4508 + 16.0f) & ~0x1f);
    if (D_0048F820 == NULL) {
        FUN_00472cf8();
    }
    if (*(s32*)((u8*)D_0048F820 + 0x34) != 2) {
        z = 0.0f;
    }
    if (D_004CD118 == 3) {
        z = -230.0f;
    }
    f32 parity = (f32)((s32)y & 1);
    out->z = z;
    out->y = (y + 0.5f) * 108.25f - 2000.0f;
    out->x = (x + 0.5f - parity * 0.5f) * 125.0f - 2400.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00241f00);
#endif

INCLUDE_ASM("asm/nonmatchings/world_sectors", func_00242030);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 FUN_00242078(void* p, s32 x, s32 y) {
    u8* base = (u8*)p;
    u8* obj = *(u8**)(base + 0x1c);
    u8* entry = NULL;
    if ((u32)x < 11 && y >= 0 && y < 13) {
        s32 count = *(s32*)(obj + 0x2d0);
        if (count > 0) {
            u8* list = *(u8**)(obj + 0x2d4);
            for (s32 i = 0; i < count; i++) {
                u8* candidate = list + i * 0x10;
                if (*(u16*)candidate == x && *(u16*)(candidate + 2) == y) {
                    entry = candidate;
                    break;
                }
            }
        }
    }
    if (entry == NULL) {
        return 1;
    }
    u8* sector = *(u8**)(base + 0x24c);
    if (*(s32*)(sector + 8) == x && *(s32*)(sector + 0xc) == y) {
        return 1;
    }
    sector = *(u8**)(base + 0x254);
    if (*(s32*)(sector + 8) == x && *(s32*)(sector + 0xc) == y) {
        return 1;
    }
    if (!FUN_002419f8(p)) {
        return 0;
    }
    sector = *(u8**)(base + 0x25c);
    if (*(s32*)(sector + 8) == x && *(s32*)(sector + 0xc) == y) {
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00242078);
#endif

#ifdef NON_MATCHING
extern "C" s32 FUN_00242198(void* p, s32 x, s32 y) {
    u8* base = (u8*)p;
    u8* sector = *(u8**)(base + 0x248);
    if (*(s32*)(sector + 8) == x && *(s32*)(sector + 0xc) == y &&
        *(s32*)(sector + 0x18) != 0) {
        return 1;
    }
    if (FUN_00242078(p, x / 3, y / 3) == 0) {
        return 0;
    }
    sector = *(u8**)(base + 0x250);
    if (*(s32*)(sector + 8) == x && *(s32*)(sector + 0xc) == y &&
        *(s32*)(sector + 0x18) != 0) {
        return 1;
    }
    if (!FUN_002419f8(p)) {
        return 0;
    }
    sector = *(u8**)(base + 0x258);
    if (*(s32*)(sector + 8) == x && *(s32*)(sector + 0xc) == y &&
        *(s32*)(sector + 0x18) != 0) {
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00242198);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_002422a8(void* p) {
    if (0xe6670U - FUN_00476770(D_00520F90) > 0x12bffU) {
        u8* base = (u8*)p;
        u8* obj = *(u8**)(base + 0x1c);
        if (obj != NULL && *(s32*)(obj + 0x2b4) != 0) {
            for (s32 i = 0; i < *(s32*)(obj + 0x2b0); i++) {
                s32* entry = (s32*)(*(u8**)(obj + 0x2b4) + i * 0x1c);
                if (entry[0] != 0) {
                    FUN_0032e750(entry[0], entry[3]);
                }
                obj = *(u8**)(base + 0x1c);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_002422a8);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00242368(s32 a, s32 b) {
    if (b == 0xffff && a != 0) {
        *(u32*)(D_0050ABC0 + 0x0) = 0;
        *(u32*)(D_0050ABC0 + 0xc) = 0;
        *(u32*)(D_0050ABD0 + 0x0) = 0;
        *(u32*)(D_0050ABD0 + 0xc) = 0;
        *(u32*)(D_0050ABC0 + 0x4) = 0;
        *(u32*)(D_0050ABD0 + 0x4) = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world_sectors", FUN_00242368);
#endif

extern "C" void FUN_00242368(s32, s32);

extern "C" void FUN_002423a8(void) {
    FUN_00242368(1, 0xffff);
}
