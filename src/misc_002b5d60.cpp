#include "common.h"
#include "misc_0038e1f8.h"

extern "C" {
    extern u32 ms_modelInfoPtrs[] __asm__("D_00486518");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern u32 D_004907C8;
    extern u32 D_00490760;
    extern u32 D_004906E8;
    extern s16 D_006EDF24;
    extern u8* gNetworkSession __asm__("D_006EDF34");
    extern u32 D_007094E8;

    void FUN_003a30c0();
    void FUN_003a3738();
    void FUN_003a4208();

    void FUN_003a3330(void*);
    void CColPoint_Assign(void*, void*) __asm__("FUN_00108d58");
    void FUN_003a36b0(void*);
    void* AllocMemory(s32) __asm__("FUN_002bd148");
    void* FUN_002b64b0(void*, void*);
    void FUN_002b5f30(void*);
    void* HeapAlloc(void*, s32) __asm__("FUN_002bc730");
    void* FUN_002b5dc0(void*, void*);
    void* FUN_0038e928(void*, void*);
    void FUN_0038f5c0(void*, void*, void*);
    void FUN_00394ba0(void*, s32, void*, s32);
    void FUN_003a3c68(void*, void*);
    void FUN_003a3c88(void*, u32, void*, void*);
    void FUN_003a3e98(void*, void*, void*, void*);
    void FUN_003a4088(void*, void*, void*, void*, void*);
    void FUN_003a3d28(void*, void*, void*, s32, void*);
    void FUN_003a4250(void*);
    void FUN_003a4288(void*);
    void FUN_003a42b0(void*);
    void FUN_003a4398(void);
    void FUN_003a43a0(void*, void*, void*);
    void* CVehicle_NewFromPool(s32) __asm__("FUN_003e68e0");
    void SetRotorMatrix(f32, f32, void*, void*, s32) __asm__("FUN_003f1fa8");
    void CHeli_Construct(void*, s16, u8) __asm__("FUN_00401b58");
    f32 GameCos(f32) __asm__("FUN_0044a0e0");
    f32 GameSin(f32) __asm__("FUN_0044a2d0");
    f32 CVectorAtan2(f32, f32) __asm__("FUN_0044a648");
    void ZeroMemory(void*, s32, s32) __asm__("FUN_0045cfb8");
    s32 FUN_002b62d0(void*, void*, void*, void*, s32);
    void FUN_002b6360(void*, void*, void*, s32, u32*);
    void FUN_002b6398(void*, u16*, void*, u32*);

    void FUN_002b5d60(s32, s32);

void FUN_002b5d60(s32, s32) {
}

void FUN_002b5d68(void) {
    FUN_002b5d60(1, 0xFFFF);
}

void* FUN_002b5d88(void* param_1) {
    FUN_003a30c0();
    *(u32*)((u8*)param_1 + 4) = (u32)&D_004907C8;
    return param_1;
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_002b5dc0(void* param_1, void* param_2) {
    FUN_003a3330(param_1);
    *(u32*)((u8*)param_1 + 4) = (u32)&D_004907C8;
    u8* src = (u8*)param_2 + 0x570;
    u8* dst = (u8*)param_1 + 0x130;
    s32 i = 4;
    while (i > 0) {
        CColPoint_Assign(dst, src);
        src += 0x40;
        i--;
        dst += 0x40;
    }
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b5dc0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_002b5e40(void* param_1) {
    FUN_003a36b0(param_1);
    *(u32*)((u8*)param_1 + 0x84) = (u32)&D_00490760;
    void* p = AllocMemory(0x180);
    u32 r = (u32)FUN_002b64b0(p, param_1);
    *(u32*)((u8*)param_1 + 0x88) = r;
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b5e40);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_002b5e90(void* param_1, void* param_2) {
    FUN_003a36b0(param_1);
    *(u32*)((u8*)param_1 + 0x84) = (u32)&D_00490760;
    void* p = AllocMemory(0x180);
    u32 r = (u32)FUN_002b64b0(p, param_1);
    *(u32*)((u8*)param_1 + 0x88) = r;
    FUN_002b5f30(param_1);
    u32 tmp = *(u32*)((u8*)param_1 + 0xA);
    void* m = HeapAlloc(&D_007094E8, 0x370);
    m = FUN_002b5dc0(m, param_2);
    FUN_0038f5c0(param_1, &tmp, m);
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b5e90);
#endif

void FUN_002b5f30(void* param_1) {
    FUN_003a3738();
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_002b5f50(void* param_1, void* param_2) {
    u32 tmp = *(u32*)param_2;
    FUN_003a3c68(param_1, &tmp);
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b5f50);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_002b5f80(void* param_1, u32 param_2, void* param_3, u32* param_4) {
    if (param_2 == *(u16*)(gNetworkSession + 0x3C)) {
        u8* p = (u8*)param_1;
        void* obj = *(void**)(p + 0x78);
        if (obj == NULL) {
            u32 id = *(u32*)(p + 0xA);
            u8 out[16];
            obj = ResolveScriptHandleState(param_1, &id, out);
            *(void**)(p + 0x78) = obj;
            p[4] = out[0];
        }
        void* mgr = CVehicle_NewFromPool(0x860);
        CHeli_Construct(mgr, *(s16*)(*(u8**)(p + 0x88) + 0x56), *((u8*)obj + 0x28C));
        void* msrc = *(void**)(p + 0x80);
        u32 tmp = *param_4;
        FUN_003a3c88(param_1, param_2, param_3, &tmp);
        u32 id2 = *(u32*)(p + 0xA);
        void* m = HeapAlloc(&D_007094E8, 0x370);
        m = FUN_002b5dc0(m, msrc);
        FUN_0038f5c0(param_1, &id2, m);
    } else {
        u32 tmp = *param_4;
        FUN_003a3c88(param_1, param_2, param_3, &tmp);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b5f80);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_002b60c0(void* param_1, void* param_2) {
    if (*(s32*)((u8*)param_1 + 0x80) == 0) {
        if (param_1 != 0) {
            void (*fn)(void*, s32) = *(void(**)(void*, s32))((*(u32*)((u8*)param_1 + 0x84)) + 0x10);
            fn(param_1, 3);
        }
    } else {
        u32 tmp = *(u32*)param_2;
        void* m = HeapAlloc(&D_007094E8, 0x370);
        m = FUN_002b5dc0(m, *(void**)((u8*)param_1 + 0x80));
        FUN_0038f5c0(param_1, &tmp, m);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b60c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_002b6148(void* param_1, void* param_2, u32* param_3, u32* param_4) {
    u16 target = *(u16*)((u8*)param_4 + 2);
    u16 cur = *(u16*)(*(u8**)((u8*)param_1 + 0x18) + 2);
    if ((s16)(target - cur) < 0) {
        u32 tmp = *param_3;
        void* obj = ResolveScriptHandleState(param_1, &tmp, 0);
        u8 buf[0x24];
        ZeroMemory(buf, -1, 0x24);
        FUN_002b6398(param_1, (u16*)param_2, obj, (u32*)buf);
        return 1;
    } else {
        u32 tmp1 = *param_3;
        void* obj1 = ResolveScriptHandleState(param_1, &tmp1, 0);
        u32 tmp2 = *param_4;
        void* obj2 = FUN_0038e928(param_1, &tmp2);
        s16 hi1 = (s16)(*param_3 >> 16);
        s16 hi2 = (s16)(*param_4 >> 16);
        return FUN_002b62d0(param_1, param_2, obj1, obj2, hi1 - hi2);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b6148);
#endif

s32 FUN_002b62d0(void* param_1, void* param_2, void* param_3, void* param_4, s32 param_5) {
    u8 buf[0x24];
    ZeroMemory(buf, 0, 0x24);
    FUN_002b6360(param_1, param_3, param_4, param_5, (u32*)buf);
    FUN_002b6398(param_1, (u16*)param_2, param_3, (u32*)buf);
    return 1;
}

void FUN_002b6360(void* param_1, void* param_2, void* param_3, s32 param_4, u32* param_5) {
    FUN_003a3d28(param_1, param_2, param_3, param_4, param_5 + 1);
    *param_5 |= 1;
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_002b6398(void* param_1, u16* param_2, void* param_3, u32* param_4) {
    u32 v = *param_4;
    u16 n = *param_2;
    *param_2 = n + 1;
    ((u8*)param_2)[n] = (u8)v;
    n = *param_2;
    *param_2 = n + 1;
    ((u8*)param_2)[n] = (u8)(v >> 8);
    n = *param_2;
    *param_2 = n + 1;
    ((u8*)param_2)[n] = (u8)(v >> 16);
    n = *param_2;
    *param_2 = n + 1;
    ((u8*)param_2)[n] = (u8)(v >> 24);
    if (v & 1) {
        FUN_003a3e98(param_1, param_2, param_3, param_4 + 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b6398);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_002b6450(void* param_1, void* param_2, void* param_3) {
    u8* p = *(u8**)((u8*)param_2 + 4);
    u8 f = *p;
    *(u8**)((u8*)param_2 + 4) = p + 4;
    if (f & 1) {
        FUN_003a4088(param_1, param_2, param_3, param_2, param_1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b6450);
#endif

void FUN_002b6490(void* param_1) {
    FUN_003a4208();
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_002b64b0(void* param_1, void* param_2) {
    FUN_003a4250(param_1);
    *(s32*)((u8*)param_1 + 0x17C) = 9;
    *(u32*)((u8*)param_1 + 0x5C) = (u32)&D_004906E8;
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b64b0);
#endif

void FUN_002b64f0(void* param_1) {
    *(u32*)((u8*)param_1 + 0x5C) = (u32)&D_004906E8;
    FUN_003a4288(param_1);
}

void FUN_002b6518(void) {
    FUN_003a4398();
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
static void RotateYMatrix(f32* mat, f32 angle) {
    f32 c = GameCos(angle);
    f32 s = GameSin(angle);
    mat[0] = c;
    mat[1] = 0.0f;
    mat[2] = -s;
    mat[4] = 0.0f;
    mat[5] = 1.0f;
    mat[6] = 0.0f;
    mat[8] = s;
    mat[9] = 0.0f;
    mat[10] = c;
}

void FUN_002b6538(void* param_1) {
    FUN_003a42b0(param_1);
    u8* parent = *(u8**)((u8*)param_1 + 0x160);
    u16 idParts[2];
    u32 rawId = *(u32*)(parent + 0xA);
    idParts[0] = (u16)rawId;
    idParts[1] = (u16)((s16)(rawId >> 16) - D_006EDF24);
    u8* obj = (u8*)ResolveScriptHandleState(parent, idParts, 0);

    s16 idx = *(s16*)((u8*)param_1 + 0x56);
    void* entry = (idx < ms_numModelInfos) ? (void*)ms_modelInfoPtrs[idx] : NULL;

    FUN_003a43a0(param_1, obj, entry);
    f32 vec1[4];
    f32 vec2[4];
    FUN_00394ba0(entry, 1, vec1, 0);
    vec2[0] = vec1[0];
    vec2[1] = vec1[1];
    vec2[2] = vec1[2];
    vec2[3] = vec1[3];
    SetRotorMatrix(*(f32*)(obj + 0xFC), *(f32*)(obj + 0x104), *(void**)(parent + 0x114), vec2, 0);
    FUN_00394ba0(entry, 0, vec1, 0);

    u8* node = *(u8**)(parent + 0x110);
    if (node != NULL) {
        f32* mat = (f32*)(node + 0x10);
        f32 dy = *(f32*)(obj + 0xF8) - vec1[2];
        f32 dx = vec1[0];
        f32 angle = 0.0f;
        if (dy != 0.0f || (dx < 0.0f ? -dx : dx) != 0.0f) {
            angle = CVectorAtan2(dy, dx);
        }
        RotateYMatrix(mat, angle);
    }

    u8* node2 = *(u8**)(parent + 0x10C);
    if (node2 != NULL) {
        f32* mat = (f32*)(node2 + 0x10);
        f32 dy = *(f32*)(obj + 0x100) - vec1[2];
        f32 dx = vec1[0];
        f32 angle = 0.0f;
        if (dy != 0.0f || (dx < 0.0f ? -dx : dx) != 0.0f) {
            angle = CVectorAtan2(dy, dx);
        }
        RotateYMatrix(mat, -angle);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b6538);
#endif

}
