#include "common.h"
#include "CMatrix.h"

extern "C" {
    extern void* gAnimManager __asm__("D_0048F048");
    extern u8 D_0048F4B0[];
    extern u8 D_00499410[];
    extern u8 D_001071C0[];
    extern u8 TheMemoryCard[] __asm__("D_00510480");
    extern u8 D_00729480[];
    extern u8 D_00728A80[];
    extern u8 D_004CD770[];
    extern u8 D_004CD7A0[];
    extern u8 D_0048F398[];
    extern u8 D_00499418[];
    extern s32 gMemcardOpResult __asm__("D_004818B4");
    extern s32 D_004818A8;

    void SetObjectField2C(void) __asm__("FUN_0024ebb8");
    void SetObjectField08(void* a, void* b) __asm__("FUN_0024eba0");
    s32 StrCaseCmp(const char* a, const char* b) __asm__("FUN_00461b00");
    u32 StrLen(const char* s) __asm__("FUN_0045d680");
    void* OperatorNewArray(s32 size) __asm__("FUN_002bd178");
    void OperatorDeleteArray(void* ptr) __asm__("FUN_002bd1d8");
    void StrCpy(char* dst, const char* src) __asm__("FUN_0045d568");
    void CAnimManager_Alloc(void) __asm__("FUN_0046fe00");
    s32 CAnimManager_GetAnimationBlockIndex(void* mgr, s32 idx) __asm__("FUN_00224e48");
    s32 WaterLevel_GetFrameUserData(void) __asm__("FUN_0036ed38");
    void RwFrameForAllChildren(void* a, void* fn, void* b) __asm__("FUN_001b4618");
    void FUN_003327f0(void* a);
    void CStreaming_RegisterPointer(void* a, s32 b, s32 c) __asm__("FUN_002e5e88");
    void FUN_002e61c8(void* a);
    void FUN_00107338(s32 a, u32 b);
    void CMenuManager_Destroy(void* a, s32 b) __asm__("FUN_003b4958");
    void GaragesNode_Init(void* self) __asm__("FUN_00410380");
    void GaragesNode_Destroy(void* self) __asm__("FUN_00410448");
    s32 MemCardScanSaveSlots(void* obj, s32 idx) __asm__("FUN_00276bf0");
    void* FUN_002c03f8(void* a, s32 b);
    s32 IsClumpSkinned(void* a) __asm__("FUN_0019b320");
    void* GetAnimHierarchyFromClump(void* a) __asm__("FUN_0019b500");
    void RpClumpForAllAtomics(void* a, void* fn, void* b) __asm__("FUN_002c01f8");
    void* HAnimAnimationCreateForHierarchy(void* a) __asm__("FUN_0019b358");

    void* FUN_00106fa8(void);
    void* FUN_00107048(s32 self);
    void* FUN_00107228(void* a, void* b);

    void ClearAndFadeTaskCamera(u8 p1, u8 p2, u8 p3, u8 p4, u8 p5, u8 p6, s16 p7) __asm__("FUN_0021cd20");
    void CSprite2d_InitPerFrame(void) __asm__("FUN_003dfc50");
    void Init2DRenderState(void) __asm__("FUN_0019b118");
    void Font_SetStyle(s32 a) __asm__("FUN_003f4000");
    void Font_Reset(void) __asm__("FUN_003f3c30");
    void Font_SetScale(f32 a) __asm__("FUN_003f40b0");
    void AsciiToUnicode(const char* src, u16* dst) __asm__("FUN_001a7660");
    void Font_PrintString(void* s, s32 a, s32 b) __asm__("FUN_003f3d10");

    void CPad_UpdatePads(void) __asm__("FUN_00284390");
    void* GetPad(s32 pad) __asm__("FUN_002852a8");
    void TaskSubsystemNoOpCallback4(void) __asm__("FUN_0021c258");
    void ZeroMemory(void* dst, s32 val, s32 size) __asm__("FUN_0045cfb8");
    void MemCpy(void* dst, const char* src, s32 size) __asm__("FUN_0045ce10");

    void CBaseModelInfo_Init(void* self, s32 type) __asm__("FUN_001ce8e0");
    void FUN_00324950(void* dst, const char* name, void* obj, s32 size);
    void RegisterClumpStreamingPointers(u8* self) __asm__("FUN_002e5740");
    void FUN_002e61f0(void);
    void CStreaming_UnregisterPointer(void* a, s32 b) __asm__("FUN_002e5f50");
    void FUN_001ceab0(s32 self);
    void RemoveAnimBlockRef(void* mgr, s32 id) __asm__("FUN_002258b8");
    u32* GetMainHeap(void) __asm__("FUN_002bb658");
    u32 CSimpleAllocator_GetFreeSpace(void* heap) __asm__("FUN_002bc1a8");
    u32 CSimpleAllocator_GetLargestFreeBlock(void* heap) __asm__("FUN_002bbb00");
    s32 FUN_002bc1c8(void* heap);
    void EndTaskFrame(s32 a) __asm__("FUN_0021dad8");
    void CStreaming_Update3cb7d8(void) __asm__("FUN_003cbe38");
    void FUN_002bc268(void* heap);
    s32 FUN_00106dc0(const char* a);
    void FormatString(char* dst, const char* fmt, ...) __asm__("FUN_0045f378");
    void FUN_00106918(u32* heap, u32 size);
    void FUN_00106ce0(u8 a, u8 b, u8 c, const char* d);
    void FUN_00106d70(const char* d, s32 x, s32 y);
    void FUN_00106ef0(s32 self);

    extern u32 gStreamingHeap[] __asm__("D_0051F420");
    extern u32 gVolatileHeap[] __asm__("D_0051C660");
    extern s32* D_0051F42C;
    extern s32* D_0051F430;
    extern const char D_004991B0[];
    extern const char D_004991B8[];
    extern const char D_004991C8[];
    extern const char D_004991D8[];
    extern const char D_004991F8[];
    extern const char D_00499210[];
    extern const char D_00499240[];
    extern const char D_00499270[];
    extern const char D_00499290[];
    extern const char D_004992C0[];
    extern const char D_004992E0[];
    extern const char D_00499300[];
    extern const char D_00499320[];
    extern const char D_00499340[];
    extern const char D_00499360[];
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (jump table in rodata; split tails func_00106C64/func_00106CC8)
extern "C" void FUN_00106918(u32* heap, u32 size) {
    char buf[512];
    s32 frame = 0;

    while (true) {
        const char* heapName;
        if (heap == GetMainHeap()) {
            heapName = D_004991B0;
        } else if (heap == gStreamingHeap) {
            heapName = D_004991B8;
        } else {
            heapName = D_004991C8;
        }

        FUN_00106ce0(0xFF, 0, 0, D_004991D8);
        FormatString(buf, D_004991F8, size, heapName);
        FUN_00106d70(buf, 8, 0x1E);

        s32 x = 8;
        s32 nextFrame = frame + 1;

        u32* mainHeap = GetMainHeap();
        u32 mainTotal = *mainHeap >> 10;
        u32 mainFree = CSimpleAllocator_GetFreeSpace(GetMainHeap()) >> 10;
        u32 mainLargest = CSimpleAllocator_GetLargestFreeBlock(GetMainHeap()) >> 10;
        FormatString(buf, D_00499210, mainTotal, mainFree, mainLargest);
        FUN_00106d70(buf, 8, 0x32);

        u32 streamTotal = gStreamingHeap[0] >> 10;
        u32 streamFree = CSimpleAllocator_GetFreeSpace(gStreamingHeap) >> 10;
        u32 streamLargest = CSimpleAllocator_GetLargestFreeBlock(gStreamingHeap) >> 10;
        FormatString(buf, D_00499240, streamTotal, streamFree, streamLargest);
        FUN_00106d70(buf, 8, 0x41);

        s32 streamCount = FUN_002bc1c8(gStreamingHeap);
        FormatString(buf, D_00499270, streamCount);
        FUN_00106d70(buf, 8, 0x50);

        u32 volTotal = gVolatileHeap[0] >> 10;
        u32 volFree = CSimpleAllocator_GetFreeSpace(gVolatileHeap) >> 10;
        u32 volLargest = CSimpleAllocator_GetLargestFreeBlock(gVolatileHeap) >> 10;
        FormatString(buf, D_00499290, volTotal, volFree, volLargest);
        FUN_00106d70(buf, 8, 0x5F);

        Font_SetScale(0.5f);

        s32 count = FUN_002bc1c8(gStreamingHeap);
        s32* endBlock = D_0051F430;
        if (count != 0 && D_0051F42C != NULL && D_0051F42C != endBlock) {
            s32* block = D_0051F42C;
            s32 y = 0x6E;
            while (block != endBlock) {
                s32 flags = block[1];
                if (flags >= 0 && ((flags >> 28) & 1) == 0) {
                    const char* fmt;
                    s8 tag = *(s8*)((u8*)block + 10);
                    switch (tag) {
                    case 'm':
                        fmt = D_00499320;
                        break;
                    case 'n':
                        fmt = D_004992C0;
                        break;
                    case 'o':
                        fmt = D_004992E0;
                        break;
                    case 't':
                        fmt = D_00499300;
                        break;
                    case 'x':
                        fmt = D_00499340;
                        break;
                    default:
                        fmt = D_00499360;
                        break;
                    }
                    FormatString(buf, fmt, block + 2, block[0] - 8);
                    FUN_00106d70(buf, x, y);
                    y += 10;
                    if (y >= 0xFA) {
                        y = 0x6E;
                        x = 0xF0;
                    }
                }
                block = (s32*)((u8*)block + block[0]);
            }
        }

        frame = nextFrame;
        EndTaskFrame(1);
        if (frame >= 4) {
            CStreaming_Update3cb7d8();
            FUN_002bc268(heap);
            FUN_00106dc0(NULL);
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/memmgr", FUN_00106918);

INCLUDE_ASM("asm/nonmatchings/memmgr", func_00106C64);

INCLUDE_ASM("asm/nonmatchings/memmgr", func_00106CC8);
#endif

extern "C" void FUN_00106ce0(u8 a, u8 b, u8 c, const char* d) {
    ClearAndFadeTaskCamera(a, b, c, a, b, c, 0xff);
    CSprite2d_InitPerFrame();
    Init2DRenderState();
    Font_SetStyle(1);
    Font_Reset();
    Font_SetScale(0.75f);
    u16 buf[512];
    AsciiToUnicode(d, buf);
    Font_PrintString(buf, 8, 8);
}

extern "C" void FUN_00106d70(const char* d, s32 x, s32 y) {
    u16 buf[512];
    AsciiToUnicode(d, buf);
    Font_PrintString(buf, x, y);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/memmgr", func_00106DB8);

extern "C" s32 FUN_00106dc0(const char* name) {
    while (1) {
        CPad_UpdatePads();
        u8* pad = (u8*)GetPad(0);
        s32 b1 = 0;
        if (*(s16*)(pad + 0x22) == 0 && *(s16*)(pad + 0x52) != 0)
            b1 = 1;
        if (b1)
            return 1;
        if (name != 0) {
            u8* pad2 = (u8*)GetPad(0);
            s32 b2 = 0;
            if (*(s16*)(pad2 + 0x24) == 0 && *(s16*)(pad2 + 0x54) != 0)
                b2 = 1;
            if (b2 && D_004818A8 < 0x14) {
                ZeroMemory(D_00728A80 + D_004818A8 * 0x80, 0, 0x80);
                s32 len = StrLen(name);
                MemCpy(D_00728A80 + D_004818A8 * 0x80, name,
                             len < 0x81 ? len : 0x80);
                D_004818A8 = D_004818A8 + 1;
                return 1;
            }
        }
        TaskSubsystemNoOpCallback4();
    }
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" void FUN_00106ef0(s32 self) {
    if (*(s32*)(self + 0x28) != 0) {
        FUN_002e61f0();
        CStreaming_UnregisterPointer((void*)(self + 0x28), 2);
        typedef void (*VtblFn30)(s32);
        ((VtblFn30)*(u32*)(*(s32*)(self + 0x24) + 0x30))(self);
        *(s32*)(self + 0x28) = 0;
        FUN_001ceab0(self);
        typedef s32 (*VtblFn28)(s32);
        s32 id = ((VtblFn28)*(u32*)(*(s32*)(self + 0x24) + 0x28))(self);
        if (id != -1) {
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            s32 id2 = ((VtblFn28)*(u32*)(*(s32*)(self + 0x24) + 0x28))(self);
            RemoveAnimBlockRef(gAnimManager, id2);
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/memmgr", func_00106EE8);

INCLUDE_ASM("asm/nonmatchings/memmgr", FUN_00106ef0);
#endif

extern "C" void* FUN_00106fa8(void) {
    SetObjectField2C();
    return 0;
}

extern "C" u8* FUN_00106fc8(s32 self, CMatrix* mat) {
    struct CMatrix16 { CMatrix m; } __attribute__((aligned(16)));
    if (*(s32*)(self + 0x28) == 0)
        return 0;
    typedef u8* (*CreateFn)(s32);
    CreateFn create = *(CreateFn*)(*(s32*)(self + 0x24) + 0x14);
    u8* r = create(self);
    CMatrix16* dst = (CMatrix16*)(*(u32*)(r + 4) + 0x10);
    *dst = *(CMatrix16*)mat;
    RegisterClumpStreamingPointers(r);
    return r;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register-only diff)
extern "C" void* FUN_00107048(s32 self) {
    if (*(s32*)(self + 0x28) == 0)
        return 0;
    void* result = FUN_002c03f8(*(void**)(self + 0x28), 0);
    if (IsClumpSkinned(result) != 0) {
        void* obj = GetAnimHierarchyFromClump(result);
        RpClumpForAllAtomics(result, (void*)FUN_00106fa8, obj);
        void* v = HAnimAnimationCreateForHierarchy(obj);
        SetObjectField08(obj, v);
        u32 flags = 0x3000;
        *(u32*)obj = flags;
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/memmgr", FUN_00107048);
#endif

extern "C" void FUN_001070d8(s32 self, const char* str) {
    if (StrCaseCmp(str, (const char*)D_00499410) != 0) {
        s32 len = StrLen(str);
        char* p = (char*)OperatorNewArray(len + 1);
        *(void**)(self + 0x2c) = p;
        StrCpy(p, str);
    }
}

extern "C" void FUN_00107140(s32 self) {
    if (*(s32*)(self + 0x2c) != -1) {
        if (gAnimManager == 0)
            CAnimManager_Alloc();
        s32 result = CAnimManager_GetAnimationBlockIndex(gAnimManager, *(s32*)(self + 0x2c));
        if (*(s32*)(self + 0x2c) != 0)
            OperatorDeleteArray(*(void**)(self + 0x2c));
        *(s32*)(self + 0x2c) = result;
    }
}

INCLUDE_ASM("asm/nonmatchings/memmgr", func_001071B0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (instruction-scheduling diff only)
extern "C" void* FUN_00107228(void* a, void* b) {
    s32 n = WaterLevel_GetFrameUserData();
    if (n > 0)
        ((void**)b)[n] = a;
    RwFrameForAllChildren(a, (void*)FUN_00107228, b);
    return a;
}
#else
INCLUDE_ASM("asm/nonmatchings/memmgr", FUN_00107228);
#endif

extern "C" u32 FUN_00107280(s32 self, u32 key) {
    u32 buf[2];
    buf[0] = key;
    buf[1] = 0;
    RwFrameForAllChildren(*(void**)(self + 4), (void*)D_001071C0, buf);
    return buf[1];
}

extern "C" void FUN_001072b8(s32 self, void* param) {
    RwFrameForAllChildren(*(void**)(self + 4), (void*)FUN_00107228, param);
}

extern "C" void FUN_001072e0(s32 self, void* param, u32 value) {
    *(u32*)(self + 0xc) = value;
    *(void**)(self + 0x28) = param;
    FUN_003327f0(param);
    CStreaming_RegisterPointer((void*)(self + 0xc), 2, 1);
    FUN_002e61c8(*(void**)(self + 0x28));
    CStreaming_RegisterPointer((void*)(self + 0x28), 2, 1);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register-only diff)
extern "C" void FUN_00107338(s32 a, u32 b) {
    if (b == 0xffff && a != 0) {
        CBaseModelInfo_Init((void*)D_004CD770, 5);
        *(void**)(D_004CD770 + 0x24) = (void*)D_0048F398;
        *(s32*)(D_004CD770 + 0x2c) = -1;
        FUN_00324950((void*)D_004CD7A0, (const char*)D_00499418,
                     (void*)D_004CD770, 0x28);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/memmgr", FUN_00107338);
#endif

extern "C" void FUN_001073a8(void) {
    FUN_00107338(1, 0xffff);
}
__asm__(".word 0\n.word 0\n");

extern "C" void FUN_001073d0(void) {
    CMenuManager_Destroy((void*)D_00729480, 2);
}
__asm__(".word 0\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register-only diff)
extern "C" void* FUN_001073f8(void* self) {
    GaragesNode_Init(self);
    *(u8*)((char*)self + 0xdc) = 0xff;
    *(void**)((char*)self + 0x28) = (void*)D_0048F4B0;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/memmgr", FUN_001073f8);
#endif

extern "C" void* FUN_00107438(void* self, u32 value) {
    GaragesNode_Init(self);
    *(u8*)((char*)self + 0xdc) = value;
    *(void**)((char*)self + 0x28) = (void*)D_0048F4B0;
    return self;
}

extern "C" void FUN_00107480(void* self) {
    *(void**)((char*)self + 0x28) = (void*)D_0048F4B0;
    GaragesNode_Destroy(self);
}

extern "C" void FUN_001074a8(void) {
    s32 r = MemCardScanSaveSlots((void*)TheMemoryCard, 0);
    s32 v;
    switch (r) {
    case 0:
        v = 2;
        break;
    case 1:
        v = 1;
        break;
    default:
        v = 0;
        break;
    }
    gMemcardOpResult = v;
}
