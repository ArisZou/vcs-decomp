#include "common.h"
#include "CEntity.h"
#include "CCollision.h"
#include "CStreaming.h"
#include "CModelInfo.h"

extern "C" {
    extern CBaseModelInfo** ms_modelInfoPtrs __asm__("D_00486518");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern s32 CWeapon_bPhotographHasBeenTaken __asm__("D_00481CF8");
    extern f32 ms_fTimeStepNonClipped __asm__("D_004CD300");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern u8 gStreamingHeap[] __asm__("D_0051F420");

    void CGlass_AskForObjectToBeRenderedInGlass(CEntity* e) __asm__("FUN_0012dd90");
    void UpdateClumpEffects(f32 time, void* rwObject, s32 flag) __asm__("FUN_00154d10");
    void* AnimPlugin_GetAnimDataFirstWord(void) __asm__("FUN_001566e0");
    s32 IsPedPointerValid(CEntity* e) __asm__("FUN_0020c348");
    s32 IsObjectPointerValid(CEntity* e) __asm__("FUN_001336b0");
    s32 FUN_0017ef60(CEntity* e);
    s32 IsBuildingPointerValid(CEntity* e) __asm__("FUN_0032e6b8");
    s32 FUN_003a6748(CEntity* e);
    s32 IsVehiclePointerValid(CEntity* e) __asm__("FUN_003e9fb0");
    s32 CEntity_GetIsOnScreen(CEntity* e) __asm__("FUN_003c4318");
    void* HeapAlloc(void* heap, s32 size) __asm__("FUN_002bc730");
    void CSimpleAllocator_SetNodeLock(void* heap, void* ptr, s32 flag) __asm__("FUN_002bcf88");
    void HeapFree(void* ptr) __asm__("FUN_002bc9f8");
    void FreeMemory(void* ptr) __asm__("FUN_002bd1a8");
    void CStreaming_RegisterPointer(void* a, s32 b, s32 c) __asm__("FUN_002e5e88");
    void CStreaming_UnregisterPointer(void* a, s32 b) __asm__("FUN_002e5f50");

    void FUN_003c4f58(CEntity* e);
    s32 FUN_003c4fe8(CEntity* e);
    s32 func_003C6430(void);
    s32 func_003C6438(void);
    CStreamingRequest* FUN_003c6478(CStreamingRequest* req, s32 model, s32 size);
}

INCLUDE_ASM("asm/nonmatchings/misc_003c4b30", FUN_003c4b30);

INCLUDE_ASM("asm/nonmatchings/misc_003c4b30", func_003C4F50);

void FUN_003c4f58(CEntity* e) {
    CBaseModelInfo* mi;
    if (e->m_nModelIndex < ms_numModelInfos)
        mi = ms_modelInfoPtrs[e->m_nModelIndex];
    else
        mi = NULL;
    if ((*(u16*)((u8*)mi + 0x3A) & 0x4000) == 0) {
        CGlass_AskForObjectToBeRenderedInGlass(e);
        e->m_nFlags &= ~0x80000ULL;
    }
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_003c4b30", func_003C4FD8);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (jump table lives in rodata.rodata.s)
s32 FUN_003c4fe8(CEntity* e) {
    if (e == NULL)
        return 0;
    switch ((u32)(e->m_nFlags >> 1) & 7) {
    case 0: return 0;
    case 1: return IsBuildingPointerValid(e);
    case 2: return IsVehiclePointerValid(e);
    case 3: return IsPedPointerValid(e);
    case 4: return IsObjectPointerValid(e);
    case 5: return FUN_0017ef60(e);
    case 6: return FUN_003a6748(e);
    case 7: return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_003c4b30", FUN_003c4fe8);
#endif

#ifdef NON_MATCHING
void FUN_003c50a8(CEntity* e) {
    if (CWeapon_bPhotographHasBeenTaken != 1 && e->m_pRwObject != NULL &&
        e->m_pRwObject->type == 2 && AnimPlugin_GetAnimDataFirstWord() != NULL) {
        if ((e->m_nFlags & 0xE) == 8) {
            UpdateClumpEffects(ms_fTimeStepNonClipped * 0.02f, e->m_pRwObject, 1);
        } else {
            if ((e->m_nFlags & 0x40000000000ULL) == 0) {
                u64 ret = (u64)CEntity_GetIsOnScreen(e);
                e->m_nFlags = (e->m_nFlags & ~0x40000000000ULL) | ((ret ^ 1) & 1) << 42;
            }
            UpdateClumpEffects(ms_fTimeStep * 0.02f, e->m_pRwObject,
                         (e->m_nFlags & 0x40000000000ULL) != 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_003c4b30", FUN_003c50a8);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_003c4b30", FUN_003c51c0);

#ifdef NON_MATCHING
s32 FUN_003c5ea0(f32 x, f32 y, f32 z, f32 radius, CEntity* e) {
    CVector rel;
    rel.x = x - e->m_matrix.pos.x;
    rel.y = y - e->m_matrix.pos.y;
    rel.z = z - e->m_matrix.pos.z;
    CColModel* col = (CColModel*)ms_modelInfoPtrs[e->m_nModelIndex]->m_pColModel;
    f32 d = rel.x * e->m_matrix.right.x + rel.y * e->m_matrix.right.y + rel.z * e->m_matrix.right.z;
    if (d < col->m_boundBox.m_vecMin.x - radius) return 0;
    if (col->m_boundBox.m_vecMax.x + radius < d) return 0;
    d = rel.x * e->m_matrix.up.x + rel.y * e->m_matrix.up.y + rel.z * e->m_matrix.up.z;
    if (d < col->m_boundBox.m_vecMin.y - radius) return 0;
    if (col->m_boundBox.m_vecMax.y + radius < d) return 0;
    d = rel.x * e->m_matrix.at.x + rel.y * e->m_matrix.at.y + rel.z * e->m_matrix.at.z;
    if (d < col->m_boundBox.m_vecMin.z - radius) return 0;
    if (col->m_boundBox.m_vecMax.z + radius < d) return 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_003c4b30", FUN_003c5ea0);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_003c4b30", FUN_003c6000);

INCLUDE_ASM("asm/nonmatchings/misc_003c4b30", FUN_003c61e0);

s32 func_003C6430(void) {
    return 0;
}

s32 func_003C6438(void) {
    return 0;
}

extern "C" void func_003C6440(void) {
}

extern "C" void func_003C6448(void) {
}

extern "C" void func_003C6450(void) {
}

extern "C" void func_003C6458(void) {
}

extern "C" void func_003C6460(void) {
}

extern "C" void func_003C6468(void) {
}

INCLUDE_ASM("asm/nonmatchings/misc_003c4b30", func_003C6470);

CStreamingRequest* FUN_003c6478(CStreamingRequest* req, s32 model, s32 size) {
    void* buf;
    req->m_modelIndex = model;
    req->m_next = 0;
    buf = (size != 0) ? HeapAlloc(gStreamingHeap, size) : 0;
    req->m_buffer = buf;
    req->m_requestHandle = 0;
    if (buf != 0) {
        CSimpleAllocator_SetNodeLock(gStreamingHeap, buf, 1);
        CStreaming_RegisterPointer(&req->m_buffer, 0, 1);
        CSimpleAllocator_SetNodeLock(gStreamingHeap, req->m_buffer, 0);
    }
    return req;
}

#ifdef NON_MATCHING
void FUN_003c6510(CStreamingRequest* req, s32 flags) {
    CStreamingRequest* next;
    CStreaming_UnregisterPointer(&req->m_buffer, 0);
    if (req->m_buffer != 0)
        HeapFree(gStreamingHeap);
    next = req->m_next;
    if (next != 0) {
        next->m_prev = req->m_prev;
        req->m_prev->m_next = req->m_next;
        req->m_next = 0;
    }
    if (flags & 1)
        FreeMemory(req);
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_003c4b30", FUN_003c6510);
#endif
