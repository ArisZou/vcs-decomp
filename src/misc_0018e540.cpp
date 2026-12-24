#include "common.h"
#include "CInstanceList.h"
#include "CScriptedEffect.h"

extern "C" {

extern u32 D_00486450;
extern u8 GsBuffer[] __asm__("D_00520F90");

void CAnimBlendAssociation_SetCurrentTime(f32 alpha, CInstanceList* self) __asm__("FUN_0018eb70");
void FUN_0018e610(CInstanceList* self, int flags);
void FUN_0018e9d0(CInstanceList* self, CInstanceList* src);
void FUN_0018ea80(CInstanceList* self, int count);
void FUN_0018eaf8(CInstanceList* self);
void* GetMainHeap(void) __asm__("FUN_002bb658");
void* FUN_002bc890(void* allocator, int size, int align);
void HeapFree(void* allocator, void* ptr) __asm__("FUN_002bc9f8");
void FUN_002805d0(CInstanceNode* node);
void FUN_00281208(CInstanceNode* node);
void CopyFrom(CInstanceNode* dst, CInstanceNode* src) __asm__("FUN_00281288");
void FreeMemory(void* ptr) __asm__("FUN_002bd1a8");
void RwFrameUpdateObjects(void* ptr) __asm__("FUN_001b4688");
void WaterLevel_SetDisplayParams(void) __asm__("FUN_00370c38");
void Timer2_EmitFlusha(void) __asm__("FUN_002f5520");
void GetCurrentTimeInSeconds(void) __asm__("FUN_002f4de8");
void FUN_003179a0(void* ptr);
void FrontendXfer_Flush(void) __asm__("FUN_003cd710");
void Timer2_Nop(void) __asm__("FUN_002f7418");
void Timer2_EmptyHook(void) __asm__("FUN_002f9e68");
void* InstanceNode_GetSequence(CInstanceNode* node) __asm__("FUN_00281300");
void InstanceNode_FindKeyFrame(f32 alpha, CInstanceNode* node) __asm__("FUN_00280f98");
void* AllocMemory(int size) __asm__("FUN_002bd148");
void FUN_00474098(void* p, int type);
void* RwCameraGetFrame(CScriptedEffect* self) __asm__("FUN_0018f440");

}

extern "C" void FUN_0018e540(int a, int b) {
}

extern "C" void FUN_0018e548(void) {
    FUN_0018e540(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/misc_0018e540", FUN_0018e568);

INCLUDE_ASM("asm/nonmatchings/misc_0018e540", func_0018E5B0);

INCLUDE_ASM("asm/nonmatchings/misc_0018e540", FUN_0018e5b8);

extern "C" void FUN_0018e610(CInstanceList* self, int flags) {
    FUN_0018eaf8(self);
    if (self->m_pPrev)
        self->m_pPrev->m_pNext = self->m_pNext;
    if (self->m_pNext)
        self->m_pNext->m_pPrev = self->m_pPrev;
    self->m_pNext = 0;
    self->m_pPrev = 0;
    if (flags & 1)
        FreeMemory(self);
}

INCLUDE_ASM("asm/nonmatchings/misc_0018e540", FUN_0018e680);

INCLUDE_ASM("asm/nonmatchings/misc_0018e540", FUN_0018e9d0);

extern "C" void FUN_0018ea80(CInstanceList* self, int count) {
    self->m_pNodes = (CInstanceNode*)FUN_002bc890(GetMainHeap(), count << 5, 0x40);
    for (int i = 0; i < count; i++)
        FUN_002805d0(&self->m_pNodes[i]);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0018e540", FUN_0018eaf8);

INCLUDE_ASM("asm/nonmatchings/misc_0018e540", FUN_0018eb70);

INCLUDE_ASM("asm/nonmatchings/misc_0018e540", func_0018EC44);

INCLUDE_ASM("asm/nonmatchings/misc_0018e540", FUN_0018ec48);

extern "C" CInstanceNode* FUN_0018ec88(CInstanceList* self, int index) {
    return &self->m_pNodes[index];
}

extern "C" void FUN_0018ec98(CInstanceList* self, f32 alpha) {
    self->m_nFlags |= 1;
    CAnimBlendAssociation_SetCurrentTime(alpha, self);
}

INCLUDE_ASM("asm/nonmatchings/misc_0018e540", func_0018ECC0);

extern "C" void FUN_0018ecd0(CInstanceList* self, int a, int b) {
    self->m_nParam2 = b;
    self->m_nParam1 = a;
    self->m_nState = 2;
}

extern "C" void FUN_0018ece8(CInstanceList* self, int a, int b) {
    self->m_nParam2 = b;
    self->m_nParam1 = a;
    self->m_nState = 1;
}

extern "C" void FUN_0018ed00(CInstanceList* self) {
    if (self)
        FUN_0018e610(self, 3);
}

INCLUDE_ASM("asm/nonmatchings/misc_0018e540", func_0018ED20);

INCLUDE_ASM("asm/nonmatchings/misc_0018e540", FUN_0018ed28);

INCLUDE_ASM("asm/nonmatchings/misc_0018e540", FUN_0018ee48);

extern "C" void FUN_0018f1a8(void) {
    WaterLevel_SetDisplayParams();
}

extern "C" CScriptedEffect* FUN_0018f1c8(CScriptedEffect* self) {
    D_00486450 = 0;
    Timer2_Nop();
    Timer2_EmptyHook();
    Timer2_EmitFlusha();
    return self;
}

INCLUDE_ASM("asm/nonmatchings/misc_0018e540", FUN_0018f208);

INCLUDE_ASM("asm/nonmatchings/misc_0018e540", FUN_0018f2d8);

extern "C" CScriptedEffect* FUN_0018f3a0(CScriptedEffect* self, void* obj) {
    self->m_pObject = obj;
    return self;
}

extern "C" CScriptedEffect* FUN_0018f3b0(CScriptedEffect* self, f32 value) {
    self->m_fUnk78 = value;
    void* obj = RwCameraGetFrame(self);
    if (obj)
        RwFrameUpdateObjects(obj);
    return self;
}

extern "C" void* FUN_0018f3f0(CScriptedEffect* self) {
    return &self->m_fMatrix[0];
}

extern "C" f32 FUN_0018f3f8(CScriptedEffect* self) {
    return self->m_fUnk7C;
}

extern "C" CScriptedEffect* FUN_0018f400(CScriptedEffect* self, f32 value) {
    self->m_fUnk7C = value;
    void* obj = RwCameraGetFrame(self);
    if (obj)
        RwFrameUpdateObjects(obj);
    return self;
}

extern "C" void* FUN_0018f440(CScriptedEffect* self) {
    return self->m_pObject;
}

extern "C" f32 FUN_0018f448(CScriptedEffect* self) {
    return self->m_fUnk78;
}

INCLUDE_ASM("asm/nonmatchings/misc_0018e540", FUN_0018f450);

extern "C" CScriptedEffect* FUN_0018f4a0(CScriptedEffect* self) {
    return self;
}

extern "C" CScriptedEffect* FUN_0018f4a8(CScriptedEffect* self, f32 value) {
    self->m_fUnk80 = value;
    return self;
}

extern "C" f32 FUN_0018f4b8(CScriptedEffect* self) {
    return self->m_fUnk80;
}

extern "C" void* FUN_0018f4c0(CScriptedEffect* self) {
    return &self->m_fSizeX;
}

INCLUDE_ASM("asm/nonmatchings/misc_0018e540", func_0018F4C8);

INCLUDE_ASM("asm/nonmatchings/misc_0018e540", FUN_0018f4d0);
