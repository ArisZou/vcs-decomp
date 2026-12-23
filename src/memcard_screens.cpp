#include "common.h"
#include "GsRegPair.h"
#include "MemcardScreens.h"
#include "CRect.h"
#include "CRGBA.h"
#include "CPool.h"

extern "C" {

extern u8  gMemcardScreens_0048F468[] __asm__("D_0048F468");
extern u8  gMemcardScreens_0048F420[] __asm__("D_0048F420");
extern u8  gMemcardScreens_0048F3D8[] __asm__("D_0048F3D8");
extern u8  gMemcardScreens_0048F500[] __asm__("D_0048F500");
extern void* gMemcardScreens_0048F4FC __asm__("D_0048F4FC");
extern s32 gMemcardScreens_004818C0 __asm__("D_004818C0");
extern s32 gMemcardScreens_004818BC __asm__("D_004818BC");
extern s32 gMemcardScreens_004818B8 __asm__("D_004818B8");
extern s32 GsRegQueueCount __asm__("D_00488308");
extern u8  gMemcardSlot __asm__("D_004818AC");
extern CPool* ms_pVehiclePool __asm__("D_00487A98");
extern GsRegPair gMemcardScreens_00729510[] __asm__("D_00729510");

void* MemcardScreensFn_001073f8(void* self) __asm__("FUN_001073f8");
void  MemcardScreensFn_00107480(void* self) __asm__("FUN_00107480");
void  MemcardScreensFn_00107720(void* self) __asm__("FUN_00107720");
void  MemcardScreensFn_00107880(void* self) __asm__("FUN_00107880");
void  MemcardScreensFn_00108f38(void* self) __asm__("FUN_00108f38");
s32   MemcardScreensFn_00109368(void* self) __asm__("FUN_00109368");
void  Font_SetStyle(s32 a) __asm__("FUN_003f4000");
void  Font_Reset(void) __asm__("FUN_003f3c30");
CRect* Rect_Set(CRect* r, f32 left, f32 bottom, f32 right, f32 top) __asm__("FUN_0017a818");
void  Font_DrawRect(CRect* r) __asm__("FUN_003f4050");
void  Font_SetScale(f32 a) __asm__("FUN_003f40b0");
void  MemcardScreensFn_00410608(void) __asm__("FUN_00410608");
void  MemcardScreensFn_00410648(void) __asm__("FUN_00410648");
s32   MemcardScreensFn_00410ab0(void) __asm__("FUN_00410ab0");
void  MemcardScreensFn_004714a0(void) __asm__("FUN_004714a0");
void  RGBA_Make(u8* col, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_00470e40");
void  Font_SetColor(u8* col) __asm__("FUN_003f4020");
void  MemcardScreensFn_002d0fa0(s32 a, u32 b, s32 c) __asm__("FUN_002d0fa0");
void  MemcardScreensFn_002d10b0(u64 a) __asm__("FUN_002d10b0");
void  Timer2_FlushTexGsRegs(void) __asm__("FUN_002f7908");
void* StlPoolAlloc(s32 size) __asm__("FUN_0046fc98");
void  MemcardScreensFn_004714e8(void* list) __asm__("FUN_004714e8");
void  MemcardScreensFn_0026ff38(void) __asm__("FUN_0026ff38");
void  MemcardScreensFn_002289a0(void) __asm__("FUN_002289a0");
void  MemcardScreensFn_0019ed50(void* boat) __asm__("FUN_0019ed50");

void MemcardScreensFn_001077d8(void* self) __asm__("FUN_001077d8");
void MemcardScreensFn_00107810(void* self) __asm__("FUN_00107810");
s32 MemcardScreensFn_001079e0(void) __asm__("FUN_001079e0");
void* MemcardScreensFn_00107a00(void* self) __asm__("FUN_00107a00");
void MemcardScreensFn_00107a38(void* self) __asm__("FUN_00107a38");
void* MemcardScreensFn_00107a60(void* self) __asm__("FUN_00107a60");
void MemcardScreensFn_00107a98(void* self) __asm__("FUN_00107a98");
void* MemcardScreensFn_00107ac0(void* self) __asm__("FUN_00107ac0");
void MemcardScreensFn_00107af8(void* self) __asm__("FUN_00107af8");
s32 MemcardScreensFn_00108640(void) __asm__("FUN_00108640");
MemcardSaveSlot* MemcardScreensFn_00108d58(MemcardSaveSlot* dst, const MemcardSaveSlot* src) __asm__("FUN_00108d58");
void MemcardScreensFn_00108dc8(void) __asm__("FUN_00108dc8");
void* MemcardScreensFn_00108e08(void* self) __asm__("FUN_00108e08");
void MemcardScreensFn_00108e98(void* self) __asm__("FUN_00108e98");
void MemcardScreensFn_00108f30(void* self) __asm__("FUN_00108f30");
void MemcardScreensFn_00108ff0(void) __asm__("FUN_00108ff0");
void MemcardScreensFn_00109070(void) __asm__("FUN_00109070");
void MemcardScreensFn_001090f8(void* self) __asm__("FUN_001090f8");
void MemcardScreensFn_00109498(s32 a, s32 b) __asm__("FUN_00109498");
void MemcardScreensFn_001094a0(void) __asm__("FUN_001094a0");

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00107500);

static inline CRGBA32 GetMemcardCol50(void* self) {
    return *(CRGBA32*)((u8*)self + 0x50);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (addiu v0,sp,0x10 CSE diff on col return slot only)
void MemcardScreensFn_00107720(void* self) {
    u8* p = (u8*)self;
    Font_SetStyle(*(u16*)(p + 0x68));
    Font_Reset();
    {
        CRect rect;
        s32 x = *(s32*)(p + 0x10);
        s32 y = *(s32*)(p + 0x14);
        s32 w = *(s32*)(p + 0x18);
        s32 h = *(s32*)(p + 0x1C);
        Rect_Set(&rect, (f32)x, (f32)y, (f32)(x + w), (f32)(y + h));
        Font_DrawRect(&rect);
    }
    CRGBA32 col = GetMemcardCol50(self);
    u8 buf[16];
    RGBA_Make(buf, col.r, col.g, col.b, col.a);
    Font_SetColor(buf);
    Font_SetScale(*(f32*)(p + 0x5C));
}
#else
INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00107720);
#endif

void MemcardScreensFn_001077d8(void* self) {
    MemcardScreensFn_00410608();
    MemcardScreensFn_00107720(self);
    MemcardScreensFn_00107880(self);
}
static inline CRGBA32 GetMemcardCol(void* self) {
    return *(CRGBA32*)((u8*)self + 0x54);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (stack slot swap 0(sp) vs 0x10(sp) only)
void MemcardScreensFn_00107810(void* self) {
    MemcardScreensFn_00410648();
    MemcardScreensFn_00107720(self);
    CRGBA32 col = GetMemcardCol(self);
    u8 buf[16];
    RGBA_Make(buf, col.r, col.g, col.b, col.a);
    Font_SetColor(buf);
    gMemcardSlot = *(u8*)((u8*)self + 0xDC) - 1;
    MemcardScreensFn_00107880(self);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00107810);
#endif

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00107880);

s32 MemcardScreensFn_001079e0(void) {
    return MemcardScreensFn_00410ab0() != 0;
}

void* MemcardScreensFn_00107a00(void* self) {
    MemcardScreensFn_001073f8(self);
    *(void**)((u8*)self + 0x28) = (void*)gMemcardScreens_0048F468;
    return self;
}

void MemcardScreensFn_00107a38(void* self) {
    *(void**)((u8*)self + 0x28) = (void*)gMemcardScreens_0048F468;
    MemcardScreensFn_00107480(self);
}

void* MemcardScreensFn_00107a60(void* self) {
    MemcardScreensFn_001073f8(self);
    *(void**)((u8*)self + 0x28) = (void*)gMemcardScreens_0048F420;
    return self;
}

void MemcardScreensFn_00107a98(void* self) {
    *(void**)((u8*)self + 0x28) = (void*)gMemcardScreens_0048F420;
    MemcardScreensFn_00107480(self);
}

void* MemcardScreensFn_00107ac0(void* self) {
    MemcardScreensFn_001073f8(self);
    *(void**)((u8*)self + 0x28) = (void*)gMemcardScreens_0048F3D8;
    return self;
}

void MemcardScreensFn_00107af8(void* self) {
    *(void**)((u8*)self + 0x28) = (void*)gMemcardScreens_0048F3D8;
    MemcardScreensFn_00107480(self);
}

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00107b20);

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00108128);

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00108338);

s32 MemcardScreensFn_00108640(void) {
    if (gMemcardScreens_004818C0 != 0 || gMemcardScreens_004818BC != 0 || gMemcardScreens_004818B8 != 0) {
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00108678);

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00108868);

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00108a40);

extern "C" MemcardSaveSlot* MemcardScreensFn_00108d58(MemcardSaveSlot* dst, const MemcardSaveSlot* src) {
    dst->v0 = src->v0;
    dst->v20 = src->v20;
    dst->p30 = src->p30;
    dst->p32 = src->p32;
    return dst;
}

void MemcardScreensFn_00108dc8(void) {
    if (gMemcardScreens_0048F4FC == NULL) {
        MemcardScreensFn_004714a0();
    }
    MemcardScreensFn_00109368(gMemcardScreens_0048F4FC);
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (dead stack frame -0x20 vs -0x70 diff only)
void* MemcardScreensFn_00108e08(void* self) {
    u8* p = (u8*)self;
    *(s32*)(p + 0xC) = 0;
    *(void**)(p + 0x8) = (void*)gMemcardScreens_0048F500;
    u32* list1 = (u32*)(p + 0x20);
    list1[1] = 0;
    u32* node1 = (u32*)StlPoolAlloc(0xC);
    node1[0] = (u32)node1;
    node1[1] = (u32)node1;
    list1[1] = (u32)node1;
    *(u32*)(p + 0x28) = 0;
    *(u32*)(p + 0x2C) = 0;
    *(u32*)(p + 0x34) = 0;
    u32* list2 = (u32*)(p + 0x38);
    list2[1] = 0;
    u32* node2 = (u32*)StlPoolAlloc(0xC);
    node2[0] = (u32)node2;
    node2[1] = (u32)node2;
    list2[1] = (u32)node2;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00108e08);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (stack slot swap 0(sp)/0x10(sp) only)
void MemcardScreensFn_00108e98(void* self) {
    u8* p = (u8*)self;
    *(s32*)(p + 0xC) = 0;
    MemcardScreensFn_004714e8(p + 0x38);
    MemcardList* list = (MemcardList*)(p + 0x20);
    for (MemcardListIter it = list->begin(); it != list->end(); ++it) {
        *(u64*)((u8*)(*it) + 0x48) &= ~0x400000000ULL;
    }
    MemcardScreensFn_004714e8(p + 0x20);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00108e98);
#endif

void MemcardScreensFn_00108f30(void* self) {
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (delay-slot scheduling on MemcardScreensFn_002d10b0 only)
void MemcardScreensFn_00108f38(void* self) {
    MemcardScreensFn_002d0fa0(3, 0xff000000, 1);
    gMemcardScreens_00729510[GsRegQueueCount].reg = 0x47;
    gMemcardScreens_00729510[GsRegQueueCount].val = 0x30003;
    GsRegQueueCount++;
    Timer2_FlushTexGsRegs();
    MemcardScreensFn_002d10b0(0xffffffffff000000ULL);
    gMemcardScreens_00729510[GsRegQueueCount].reg = 0x47;
    gMemcardScreens_00729510[GsRegQueueCount].val = 0x50003;
    GsRegQueueCount++;
}
#else
INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00108f38);
#endif

void MemcardScreensFn_00108ff0(void) {
    MemcardScreensFn_002d0fa0(3, 0xffffff, 0);
    s32 idx = GsRegQueueCount;
    gMemcardScreens_00729510[idx].reg = 0x47;
    gMemcardScreens_00729510[idx].val = 0x5c003;
    gMemcardScreens_00729510[idx + 1].reg = 0x48;
    gMemcardScreens_00729510[idx + 1].val = 0x5c003;
    GsRegQueueCount = idx + 2;
}

void MemcardScreensFn_00109070(void) {
    MemcardScreensFn_002d0fa0(3, 0xffffffff, 0);
    s32 idx = GsRegQueueCount;
    gMemcardScreens_00729510[idx].reg = 0x47;
    gMemcardScreens_00729510[idx].val = 0x58003;
    gMemcardScreens_00729510[idx + 1].reg = 0x48;
    gMemcardScreens_00729510[idx + 1].val = 0x58003;
    GsRegQueueCount = idx + 2;
    Timer2_FlushTexGsRegs();
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (v0 vs v1 register allocation on pool->m_nSize only)
void MemcardScreensFn_001090f8(void* self) {
    MemcardScreensFn_0026ff38();
    MemcardScreensFn_002289a0();
    MemcardScreensFn_00108f38(self);
    CPool* pool = ms_pVehiclePool;
    for (s32 i = 0; i < pool->m_nSize; i++) {
        MemcardVehicleSlot* veh = pool->GetSlot<MemcardVehicleSlot>(i);
        if (veh != NULL && veh->type == 1) {
            MemcardScreensFn_0019ed50(veh);
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_001090f8);
#endif

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_001091d0);

INCLUDE_ASM("asm/nonmatchings/memcard_screens", FUN_00109368);

void MemcardScreensFn_00109498(s32 a, s32 b) {
}

void MemcardScreensFn_001094a0(void) {
    MemcardScreensFn_00109498(1, 0xFFFF);
}

} // extern "C"
