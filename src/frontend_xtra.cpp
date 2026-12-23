#include "common.h"
#include "FrontendXtra.h"

extern "C" {

extern void* gTextObject __asm__("D_0048A2A0");
extern const char* gFrontendXtra_00489F38[] __asm__("D_00489F38");
extern const char gFrontendXtra_004B4830[] __asm__("D_004B4830");
extern const char gFrontendXtra_004B4838[] __asm__("D_004B4838");

void Rect_Set(f32, f32, f32, f32, void*) __asm__("FUN_0017a818");
void* AllocMemory(s32) __asm__("FUN_002bd148");
void FreeMemory(void*) __asm__("FUN_002bd1a8");
void* FrontendXtraFn_00387ad0(void*, char*) __asm__("FUN_00387ad0");
void* FrontendXtraFn_00387e40(void*, void*) __asm__("FUN_00387e40");
void* FrontendXtraFn_003e29f8(void*, s32, s32) __asm__("FUN_003e29f8");
void Font_PrintStringInternal(void*, s32, s32, void*, void*, s32) __asm__("FUN_003f3d88");
void Font_SetStyle(u16) __asm__("FUN_003f4000");
void* Font_GetColor(void) __asm__("FUN_003f4040");
void Font_SetJustify(u32) __asm__("FUN_003f41e0");
void* Text_Get(void*, const char*) __asm__("FUN_003fb1a8");
void* CText_Construct(void*) __asm__("FUN_003fb340");
void FrontendXtraFn_00405210(void*, void*) __asm__("FUN_00405210");
s32 FrontendXtraFn_00410ab0(void) __asm__("FUN_00410ab0");
s32 FrontendXtraFn_0045cd7c(const char*, const char*) __asm__("FUN_0045cd7c");
void* MemMoveBytes(void*, const void*, s32) __asm__("FUN_0045cebc");
s32 StrLen(const char*) __asm__("FUN_0045d680");
void FormatString(void*, const char*, s32) __asm__("FUN_0045f378");
u8 ParseIntStr(void*) __asm__("FUN_004605f0");
void* StlPoolAlloc(s32) __asm__("FUN_0046fc98");
void StlPoolFree(void*) __asm__("FUN_0046fcf0");
void FrontendXtraFn_00470f88(void*) __asm__("FUN_00470f88");
void InitFXString(void*, void*, void*) __asm__("FUN_00471070");
void FrontendXtraFn_004710f8(void*, void*) __asm__("FUN_004710f8");
u8* CMenuManager_GetInstance(void) __asm__("FUN_00471400");
f32 FrontendXtraFn_00471e20(u16) __asm__("FUN_00471e20");
void FrontendXtraFn_00473238(f32, f32, f32, f32, void*) __asm__("FUN_00473238");

#ifdef NON_MATCHING
static inline void FXString_Free(FXString* str) {
    if (str->m_pBegin != NULL) {
        if ((u32)(str->m_pCap - str->m_pBegin) < 0x101) {
            StlPoolFree(str->m_pBegin);
        } else {
            FreeMemory(str->m_pBegin);
        }
    }
}

static inline char* FXString_Alloc(u32 size) {
    if (size == 0) {
        return NULL;
    }
    if (size < 0x101) {
        return (char*)StlPoolAlloc((s32)size);
    }
    return (char*)AllocMemory((s32)size);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FrontendXtraFn_002f0b20(CFrontendXtraWidget* self) {
    FXString str;
    FrontendXtraFn_004710f8(&str, &self->m_pItemsBegin[self->m_nSelected]);
    Font_SetStyle(self->m_nUnk68);
    Font_SetJustify(1 << (self->m_nFlagMask & 0x1F));
    f32 rect[4];
    Rect_Set((f32)self->m_x, (f32)self->m_y,
                 (f32)self->m_x + (f32)self->m_w,
                 (f32)self->m_y + (f32)self->m_h, rect);
    u8* rawCol = (u8*)Font_GetColor();
    u8 col[4];
    col[0] = rawCol[0];
    col[1] = rawCol[1];
    col[2] = rawCol[2];
    col[3] = rawCol[3];

    s32 targetLen = StrLen(gFrontendXtra_004B4830);
    bool isMatch = false;
    if ((s32)(str.m_pEnd - str.m_pBegin) == targetLen) {
        if (FrontendXtraFn_0045cd7c(str.m_pBegin, gFrontendXtra_004B4830) == 0) {
            isMatch = true;
        }
    }

    if (isMatch) {
        if (gTextObject == NULL) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        u8* net = CMenuManager_GetInstance();
        void* text = Text_Get(gTextObject, gFrontendXtra_00489F38[*(s32*)(net + 0x78)]);
        Font_PrintStringInternal(text, self->m_x, self->m_y, col, rect, 1);
    } else {
        if (gTextObject == NULL) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        void* text = Text_Get(gTextObject, str.m_pBegin);
        Font_PrintStringInternal(text, self->m_x, self->m_y, col, rect, 1);
    }

    FXString_Free(&str);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend_xtra", FUN_002f0b20);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FrontendXtraFn_002f0d10(CFrontendXtraWidget* self, u32 idx, FXString* src) {
    u32 count = (u32)(self->m_pItemsEnd - self->m_pItemsBegin);
    if (idx >= count) {
        return 0;
    }
    FXString* dst = &self->m_pItemsBegin[idx];
    if (src != dst) {
        char* srcEnd = src->m_pEnd;
        char* dstCur = dst->m_pBegin;
        char* srcCur = src->m_pBegin;
        for (; srcCur != srcEnd; srcCur++) {
            if (dstCur == dst->m_pEnd) {
                if (srcCur == srcEnd) {
                    srcCur = dst->m_pEnd;
                    break;
                }
                u32 addLen = (u32)(srcEnd - srcCur);
                u32 curLen = (u32)(dst->m_pEnd - dst->m_pBegin);
                if (!(addLen < 0xFFFFFFFF && curLen <= (u32)(-addLen - 2))) {
                    FrontendXtraFn_00470f88(dst);
                }
                u32 cap = (u32)(dst->m_pCap - dst->m_pBegin);
                if (cap - 1 < curLen + addLen) {
                    u32 maxPart = (curLen < addLen) ? addLen : curLen;
                    u32 newCap = curLen + maxPart + 1;
                    char* newBuf = FXString_Alloc(newCap);
                    char* writePos = newBuf;
                    s32 oldLen = (s32)(dst->m_pEnd - dst->m_pBegin);
                    if (oldLen != 0) {
                        writePos = (char*)MemMoveBytes(writePos, dst->m_pBegin, oldLen) + oldLen;
                    }
                    s32 remLen = (s32)(srcEnd - srcCur);
                    if (remLen != 0) {
                        writePos = (char*)MemMoveBytes(writePos, srcCur, remLen) + remLen;
                    }
                    *writePos = '\0';
                    FXString_Free(dst);
                    dst->m_pEnd = writePos;
                    dst->m_pCap = newBuf + newCap;
                    dst->m_pBegin = newBuf;
                } else {
                    char* oldEnd = dst->m_pEnd;
                    char* srcNext = srcCur + 1;
                    if (srcEnd != srcNext) {
                        MemMoveBytes(oldEnd + 1, srcNext, (s32)(srcEnd - srcNext));
                        oldEnd = dst->m_pEnd;
                    }
                    oldEnd[addLen] = '\0';
                    *dst->m_pEnd = *srcCur;
                    dst->m_pEnd += addLen;
                }
                return 1;
            }
            *dstCur = *srcCur;
            dstCur++;
        }
        srcCur = dst->m_pEnd;
        if (dstCur != srcCur) {
            MemMoveBytes(dstCur, srcCur, 1);
            dst->m_pEnd -= (srcCur - dstCur);
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend_xtra", FUN_002f0d10);
#endif

extern "C" {
    void FrontendXtraFn_002f0f68(CFrontendXtraWidget* self) __asm__("FUN_002f0f68");
}

void FrontendXtraFn_002f0f68(CFrontendXtraWidget* self) {
    if (self->m_nType != 0xC) {
        if (self->m_nType == 0xD && self->m_nSelected == 9) {
            if (self->m_nPrevSelected == 8) {
                self->m_nSelected = 0;
                return;
            }
            self->m_nSelected = 8;
            return;
        }
    } else {
        self->m_nSelected = 2;
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FrontendXtraFn_002f0fb8(CFrontendXtraWidget* self, void* xmlNode) {
    if (FrontendXtraFn_00410ab0() == 0) {
        return 0;
    }

    FXString key;
    FrontendXtraFn_003e29f8(&key, 0x9C, 0);
    void* node = FrontendXtraFn_00387ad0(xmlNode, key.m_pBegin);
    FXString_Free(&key);

    if (node != NULL) {
        FrontendXtraFn_003e29f8(&key, 0xAD, 0);
        void* val = FrontendXtraFn_00387e40(node, key.m_pBegin);
        self->m_nItemCount = ParseIntStr(val);
        FXString_Free(&key);
    }

    FrontendXtraFn_003e29f8(&key, 0x9D, 0);
    node = FrontendXtraFn_00387ad0(xmlNode, key.m_pBegin);
    FXString_Free(&key);

    if (node != NULL && self->m_nItemCount != 0) {
        s32 i = 0;
        do {
            FormatString(&key, gFrontendXtra_004B4838, i);
            void* val = FrontendXtraFn_00387e40(node, &key);
            if (val != NULL) {
                FXString item;
                u8 pad[16];
                InitFXString(&item, val, pad);
                if (self->m_pItemsEnd == self->m_pItemsCap) {
                    u32 curCount = (u32)(self->m_pItemsEnd - self->m_pItemsBegin);
                    u32 addCount = (curCount != 0) ? curCount : 1;
                    u32 newCapCount = curCount + addCount;
                    u32 allocBytes = newCapCount * sizeof(FXString);
                    FXString* newBuf = (FXString*)FXString_Alloc(allocBytes);
                    FXString* dst = newBuf;
                    for (FXString* p = self->m_pItemsBegin; p != self->m_pItemsEnd; p++) {
                        if (dst != NULL) {
                            FrontendXtraFn_004710f8(dst, p);
                        }
                        dst++;
                    }
                    if (dst != NULL) {
                        FrontendXtraFn_004710f8(dst, &item);
                    }
                    dst++;
                    for (FXString* p = self->m_pItemsBegin; p != self->m_pItemsEnd; p++) {
                        FXString_Free(p);
                    }
                    if (self->m_pItemsBegin != NULL) {
                        u32 oldBytes = (u32)(self->m_pItemsCap - self->m_pItemsBegin) * sizeof(FXString);
                        if (oldBytes < 0x101) {
                            StlPoolFree(self->m_pItemsBegin);
                        } else {
                            FreeMemory(self->m_pItemsBegin);
                        }
                    }
                    self->m_pItemsBegin = newBuf;
                    self->m_pItemsCap = newBuf + newCapCount;
                    self->m_pItemsEnd = dst;
                } else {
                    if (self->m_pItemsEnd != NULL) {
                        FrontendXtraFn_004710f8(self->m_pItemsEnd, &item);
                    }
                    self->m_pItemsEnd++;
                }
                FXString_Free(&item);
            }
            i++;
        } while (i < (s32)self->m_nItemCount);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend_xtra", FUN_002f0fb8);
#endif

INCLUDE_ASM("asm/nonmatchings/frontend_xtra", func_002F13D0);

INCLUDE_ASM("asm/nonmatchings/frontend_xtra", func_002F1530);

INCLUDE_ASM("asm/nonmatchings/frontend_xtra", func_002F1540);

INCLUDE_ASM("asm/nonmatchings/frontend_xtra", func_002F1550);

INCLUDE_ASM("asm/nonmatchings/frontend_xtra", func_002F1568);

INCLUDE_ASM("asm/nonmatchings/frontend_xtra", func_002F1578);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FrontendXtraFn_002f1d38(void* param_1, void* param_2, u16* param_3) {
    f32 q[4];
    f32 a = FrontendXtraFn_00471e20(param_3[0]);
    f32 b = FrontendXtraFn_00471e20(param_3[1]);
    f32 c = FrontendXtraFn_00471e20(param_3[2]);
    f32 d = FrontendXtraFn_00471e20(param_3[3]);
    FrontendXtraFn_00473238(a, b, c, d, q);
    s16 mode = *(s16*)((u8*)param_2 + 8);
    if (mode == 0) {
        f32 out[4];
        out[0] = q[1];
        out[1] = q[0];
        out[2] = -q[3];
        out[3] = -q[2];
        FrontendXtraFn_00405210(param_1, out);
    } else if (mode == 1) {
        f32 out[4];
        out[0] = q[3];
        out[1] = -q[2];
        out[2] = -q[1];
        out[3] = q[0];
        FrontendXtraFn_00405210(param_1, out);
    } else {
        q[2] = -q[2];
        q[3] = -q[3];
        FrontendXtraFn_00405210(param_1, q);
    }
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend_xtra", FUN_002f1d38);
#endif

INCLUDE_ASM("asm/nonmatchings/frontend_xtra", func_002F1E90);

}
