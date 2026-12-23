#include "common.h"
#include "CVector.h"

extern "C" {
    void FUN_001aad20(s32, s32);
    void FUN_001b19f0(s32, s32);
    void FUN_001abae0(s32*);
    s32 FUN_0018f208(void);
    s32 RwFrameCreate(void) __asm__("FUN_001b46b0");
    void FUN_0018f3a0(s32, s32);
    void CTxdStore_PushCurrentTxd(void*) __asm__("FUN_003a5b40");
    s32 CTxdStore_FindTxdSlot(s32) __asm__("FUN_003a5830");
    void CTxdStore_SetCurrentTxd(s32) __asm__("FUN_003a5ad8");
    s32 RwTextureRead(s32, s32) __asm__("FUN_00346c80");
    void CTxdStore_PopCurrentTxd(void) __asm__("FUN_003a5b68");
    f32 lua_tonumber(void*, s32) __asm__("FUN_00109b90");
    s32 lua_isnumber(void*, s32) __asm__("FUN_00109a20");
    void lua_pushnumber(f32, void*) __asm__("FUN_00109e80");
    void lua_pushboolean(void*, s32) __asm__("FUN_0010a148");
    s32 FUN_002dd350(void*, s32);
    void FUN_002dd378(void*, s32);
    s32 HasSSGarageAcceptedVehicle(s16) __asm__("FUN_0025d310");
    void GaragesNode_Init(void*) __asm__("FUN_00410380");
    void InitFXString(void*, void*, void*) __asm__("FUN_00471070");
    s32 func_001AE0A8(s32, const u8*);
    void FUN_00474568(void*, s32 (*)(s32, const u8*), void*, s32);
    s32 FUN_00474598(s32, s32, void*);
    s32 GetScriptHandle(void*, s32) __asm__("FUN_0042baa8");
    void SetVehicleForSSGarage(u8, s16, s32) __asm__("FUN_0025d2a8");
    void FUN_0018f2d8(s32, f32*);
    extern u8 gScriptGarages[] __asm__("D_0050DF80");
    extern f32 ms_fTimeScale __asm__("D_004CD168");
    extern u8 D_0048FE10[];
    extern u8 D_004A7540[];
    extern u8 D_0048FEB8[];
    extern s32 D_0051E498[];
}

struct S001aa8a0 {
    CVector4 a;
    CVector4 b;
    s8 c;
    s8 d;

    inline S001aa8a0& operator=(const S001aa8a0& o) {
        a = o.a;
        b = o.b;
        c = o.c;
        d = o.d;
        return *this;
    }
};

struct S0050DF80 {
    u8 pad0[0x8];
    s32 field_08;
    u8 pad1[0x32];
    u8 field_3E;
    u8 pad2[0x89];
    s32 field_C8;
    u8 pad3[0x4];
};

extern "C" {
void FUN_001aa090(void) {
}
}

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001aa098);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001aa130);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001aa358);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001aa578);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001aa658);

extern "C" {
void FUN_001aa8a0(S001aa8a0* dst, const CVector4* a, const CVector4* b) {
    dst->a = *a;
    dst->b = *b;
}
}

extern "C" {
void FUN_001aa8e8(S001aa8a0* dst, const CVector4* a, const CVector4* b, u8 c, u8 d) {
    dst->a = *a;
    dst->b = *b;
    dst->c = c;
    dst->d = d;
}
}

#ifdef NON_MATCHING
extern "C" {
S001aa8a0* FUN_001aa938(S001aa8a0* dst, const S001aa8a0* src) {
    *dst = *src;
    return dst;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001aa938);
#endif

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001aa998);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001aa9c0);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001aaa38);

INCLUDE_ASM("asm/nonmatchings/lparser", func_001AAA68);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001aaa90);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001aab38);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001aad20);

extern "C" {
void FUN_001aad60(void) {
    FUN_001aad20(1, 0xFFFF);
}
}

#ifdef NON_MATCHING
extern "C" {
void* FUN_001aad80(void* p) {
    u8 stack[0x20];
    GaragesNode_Init(p);
    *(u32*)((u8*)p + 0xDC) = 0;
    *(void**)((u8*)p + 0x28) = D_0048FE10;
    InitFXString((u8*)p + 0xE0, D_004A7540, stack);
    InitFXString((u8*)p + 0xF0, D_004A7540, stack + 0x10);
    return p;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001aad80);
#endif

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001aade8);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001aaea0);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001aaf50);

extern "C" {
void func_001AB000(void) {
}
}

extern "C" {
void func_001AB008(void) {
}
}

extern "C" {
void func_001AB010(void) {
}
}

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001ab018);

extern "C" {
void FUN_001ab578(u8* p) {
    CTxdStore_PushCurrentTxd(p);
    CTxdStore_SetCurrentTxd(CTxdStore_FindTxdSlot(*(s32*)(p + 0xE0)));
    *(s32*)(p + 0xDC) = RwTextureRead(*(s32*)(p + 0xF0), *(s32*)(p + 0xF0));
    CTxdStore_PopCurrentTxd();
}
}

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001ab5c0);

extern "C" {
s32 FUN_001ab648(void* L) {
    s32 a = (s32)lua_tonumber(L, 1);
    s32 b = (s32)lua_tonumber(L, 2);
    s32 c = GetScriptHandle(L, 3);
    if (c != 0 && b >= 0) {
        SetVehicleForSSGarage((u8)a, (s16)b, c);
    }
    return 0;
}
}

#ifdef NON_MATCHING
extern "C" {
s32 FUN_001ab6d0(void* L) {
    lua_tonumber(L, 1);
    if (FUN_002dd350(L, 2) != 0) {
        FUN_002dd378(L, 2);
    }
    return 0;
}
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001ab6d0);
#endif

extern "C" {
s32 FUN_001ab718(void* L) {
    s16 v = (s16)(s32)lua_tonumber(L, 1);
    lua_pushboolean(L, HasSSGarageAcceptedVehicle(v));
    return 1;
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001ab768);

#ifdef NON_MATCHING
extern "C" {
s32 FUN_001ab830(void* L) {
    S0050DF80* arr = (S0050DF80*)gScriptGarages;
    s32 idx = (s32)lua_tonumber(L, 1);
    if (arr[idx].field_08 == 0) {
        lua_pushboolean(L, 0);
    } else {
        lua_pushboolean(L, 1);
    }
    return 1;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001ab830);
#endif

extern "C" {
s32 FUN_001ab8a0(void* L) {
    s32 idx = (s32)lua_tonumber(L, 1);
    lua_pushnumber((f32)gScriptGarages[idx * 0xD0 + 0x3E], L);
    return 1;
}
}

extern "C" {
s32 FUN_001ab900(void* L) {
    s32 idx = (s32)lua_tonumber(L, 1);
    s32 val = (s32)lua_tonumber(L, 2);
    gScriptGarages[idx * 0xD0 + 0x3E] = (u8)val;
    return 0;
}
}

#ifdef NON_MATCHING
extern "C" {
s32 FUN_001ab960(void* L) {
    s32 ret = 0;
    if (lua_isnumber(L, 1) != 0) {
        s32 idx = (s32)lua_tonumber(L, 1);
        lua_pushboolean(L, *(s32*)(gScriptGarages + idx * 0xD0 + 0xC8));
        ret = 1;
    }
    return ret;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001ab960);
#endif

INCLUDE_ASM("asm/nonmatchings/lparser", func_001AB9D0);

#ifdef NON_MATCHING
extern "C" {
void FUN_001ab9e0(f32 a, f32 b, s32 c, s32* d) {
    f32 v[2];
    s32 rect[4];
    if (c != 0) {
        if (d == NULL) {
            rect[0] = 0;
            rect[1] = 0;
            rect[2] = 0x280;
            rect[3] = 0x1C0;
            d = rect;
        }
        v[0] = a;
        v[1] = a / b;
        FUN_0018f2d8(c, v);
        D_0051E498[3] = d[2];
        D_0051E498[4] = d[3];
    }
}
}
#else
INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001ab9e0);
#endif

INCLUDE_ASM("asm/nonmatchings/lparser", func_001ABA58);

#ifdef NON_MATCHING
extern "C" {
s32 FUN_001aba60(void) {
    s32 a = FUN_0018f208();
    s32 b = RwFrameCreate();
    FUN_0018f3a0(a, b);
    return a;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001aba60);
#endif

INCLUDE_ASM("asm/nonmatchings/lparser", func_001ABAA0);

extern "C" {
void* FUN_001abaa8(void* p) {
    ((s32*)p)[3] = 0;
    ((s32*)p)[4] = 0;
    FUN_001abae0((s32*)p);
    return p;
}
}

INCLUDE_ASM("asm/nonmatchings/lparser", func_001ABAD8);

#ifdef NON_MATCHING
extern "C" {
void FUN_001abae0(s32* p) {
    p[10] = 0;
    p[7] = -1;
    p[11] = 0;
    p[2] = -1;
    p[1] = -1;
    p[0] = -1;
    p[9] = -1;
    p[8] = -1;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001abae0);
#endif

extern "C" {
void FUN_001abb08(void) {
}
}

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001abb10);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001ac1f8);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001acdc8);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001ace40);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001acf30);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001ad0f0);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001ad2f8);

#ifdef NON_MATCHING
extern "C" {
s32 FUN_001ad5c8(void) {
    return 0;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001ad5c8);
#endif

INCLUDE_ASM("asm/nonmatchings/lparser", func_001AD5D8);

#ifdef NON_MATCHING
extern "C" {
void FUN_001ad5e0(void* p, f32 f) {
    *(f32*)((u8*)p + 0x10) = 0.0f >? (1.0f <? f);
}
}
#else
INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001ad5e0);
#endif

extern "C" {
void FUN_001ad600(void* p) {
    ms_fTimeScale = 1.0f;
    *(s32*)((u8*)p + 0x10) = 0;
}
}

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001ad618);

extern "C" {
void* FUN_001ad900(u8* p, s16 a) {
    u8 stack[0x40];
    *(s16*)(p + 0x0) = a;
    *(void**)(p + 0x50) = D_0048FEB8;
    *(s32*)(p + 0x4) = 0;
    *(s32*)(p + 0x8) = 0;
    *(s16*)(p + 0xE) = 0;
    *(s32*)(p + 0x10) = 0;
    *(s32*)(p + 0x14) = 0;
    *(s32*)(p + 0x1C) = 0;
    *(s32*)(p + 0x20) = 0;
    *(s32*)(p + 0x24) = 0;
    *(s32*)(p + 0x2C) = 0;
    *(s32*)(p + 0x30) = 0;
    *(s32*)(p + 0x34) = 0;
    *(s32*)(p + 0x3C) = 0;
    *(s32*)(p + 0x40) = 0;
    *(s32*)(p + 0x44) = 0;
    *(s32*)(p + 0x4C) = 0;
    return p;
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001ad960);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001adba8);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001adc18);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001adda8);

extern "C" {
s32 func_001AE0A8(s32 a, const u8* b) {
    return a == b[0];
}
}

extern "C" {
s32 FUN_001ae0b8(u8* a, void* b) {
    u8 stack[0x10];
    s32* sub = (s32*)(a + 0x10);
    s32 r = sub[0];
    s32 v = sub[1];
    FUN_00474568(stack, func_001AE0A8, b, 0);
    return FUN_00474598(r, v, stack) != sub[1];
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001ae128);

INCLUDE_ASM("asm/nonmatchings/lparser", func_001AE388);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001ae390);

INCLUDE_ASM("asm/nonmatchings/lparser", func_001AF66C);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001af678);

INCLUDE_ASM("asm/nonmatchings/lparser", func_001B0560);

INCLUDE_ASM("asm/nonmatchings/lparser", func_001B0568);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001b0578);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001b19f0);

extern "C" {
void FUN_001b1af8(void) {
    FUN_001b19f0(1, 0xFFFF);
}
}

INCLUDE_ASM("asm/nonmatchings/lparser", func_001B1B18);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001b1b20);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001b1c80);

#ifdef NON_MATCHING
extern "C" {
void FUN_001b1d70(u8* buf, const u8* src) {
    buf[(*(u16*)buf)++] = src[0];
    buf[(*(u16*)buf)++] = src[1];
    buf[(*(u16*)buf)++] = src[2];
    buf[(*(u16*)buf)++] = src[3];
}
}
#else
INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001b1d70);
#endif

struct S001b1de8 {
    s32 len;
    u8* ptr;
};

#ifdef NON_MATCHING
extern "C" {
void FUN_001b1de8(u8* buf, const S001b1de8* s) {
    buf[(*(u16*)buf)++] = (u8)s->len;
    for (u8* p = s->ptr; p != s->ptr + s->len; p++) {
        buf[(*(u16*)buf)++] = *p;
    }
}
}
#else
INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001b1de8);
#endif

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001b1e58);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001b1f60);

INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001b2010);

#ifdef NON_MATCHING
extern "C" {
void FUN_001b20a0(u8* volatile* p, u8* out) {
    out[0] = *p[1]++;
    out[1] = *p[1]++;
    out[2] = *p[1]++;
    out[3] = *p[1]++;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/lparser", FUN_001b20a0);
#endif

INCLUDE_ASM("asm/nonmatchings/lparser", func_001B2100);

INCLUDE_ASM("asm/nonmatchings/lparser", func_001B2128);

INCLUDE_ASM("asm/nonmatchings/lparser", func_001B2138);

INCLUDE_ASM("asm/nonmatchings/lparser", func_001B2148);

INCLUDE_ASM("asm/nonmatchings/lparser", func_001B2158);
