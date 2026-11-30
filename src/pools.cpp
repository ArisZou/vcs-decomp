#include "CPool.h"

extern "C" {
    extern CPool* D_00487A94; // ms_pPedPool
    extern CPool* D_00487A98; // ms_pVehiclePool
    extern CPool* D_00487AA4; // ms_pObjectPool
    extern CPool* D_00487AA8; // ms_pEmpirePool
    extern CPool* D_00487AB0; // ms_pAudioScriptObjectPool

    extern const char D_004B0C80[];
    extern const char D_004B0C88[];
    extern const char D_004B0C98[];
    extern const char D_004B0CA0[];
    extern const char D_004B0CA8[];

    void* FUN_002bd148(u32 size);
    CPool* FUN_00478f28(CPool* pool, s32 size, const char* name);
    CPool* FUN_00478fc0(CPool* pool, s32 size, const char* name);
    CPool* FUN_00479058(CPool* pool, s32 size, const char* name);
    CPool* FUN_004790f0(CPool* pool, s32 size, const char* name);
    CPool* FUN_00479188(CPool* pool, s32 size, const char* name);

    void FUN_00477278(CPool* pool);
    void FUN_004772b8(CPool* pool);

    s32 FUN_004701b8(CPool* pool, void* item);
    void* FUN_00471788(CPool* pool, s32 handle);
    s32 FUN_00478928(CPool* pool, void* item);
    void* FUN_004717d0(CPool* pool, s32 handle);
    s32 FUN_00472e20(CPool* pool, void* item);
    void* FUN_00471818(CPool* pool, s32 handle);

    void FUN_0018fa50(void* entity, s32 flag);
    s32 FUN_00181be0(void* entity, s32 flag);
    void* FUN_00131380(u32 size);
    void* FUN_00130f40(void* obj, s16 modelIndex, s32 flag);
    void FUN_0045ce10(void* dst, const void* src, u32 size);
    void FUN_0018f8f8(void* entity);

    void FUN_00288100(void);
    void FUN_002881f0(void);
    s32 FUN_00288220(void* ped);
    void* FUN_00288248(s32 handle);
    s32 FUN_00288270(void* vehicle);
    void* FUN_00288298(s32 handle);
    s32 FUN_002882c0(void* object);
    void* FUN_002882e8(s32 handle);
    void FUN_00288320(s32 slot);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register allocation diff only)
void FUN_00288100(void) {
    D_00487A94 = FUN_00478f28((CPool*)FUN_002bd148(0x10), 0x46, D_004B0C80);
    D_00487A98 = FUN_00478fc0((CPool*)FUN_002bd148(0x10), 0x28, D_004B0C88);
    D_00487AA4 = FUN_00479058((CPool*)FUN_002bd148(0x10), 0x1DB, D_004B0C98);
    D_00487AA8 = FUN_004790f0((CPool*)FUN_002bd148(0x10), 0x14, D_004B0CA0);
    D_00487AB0 = FUN_00479188((CPool*)FUN_002bd148(0x10), 0xC0, D_004B0CA8);
}
#else
INCLUDE_ASM("asm/nonmatchings/pools", FUN_00288100);
#endif

INCLUDE_ASM("asm/nonmatchings/pools", func_002881E8);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register diff only: $v1 vs $v0)
void FUN_002881f0(void) {
    FUN_00477278(D_00487A94);
    FUN_004772b8(D_00487A98);
}
#else
INCLUDE_ASM("asm/nonmatchings/pools", FUN_002881f0);
#endif

s32 FUN_00288220(void* ped) {
    return FUN_004701b8(D_00487A94, ped);
}

void* FUN_00288248(s32 handle) {
    return FUN_00471788(D_00487A94, handle);
}

s32 FUN_00288270(void* vehicle) {
    return FUN_00478928(D_00487A98, vehicle);
}

void* FUN_00288298(s32 handle) {
    return FUN_004717d0(D_00487A98, handle);
}

s32 FUN_002882c0(void* object) {
    return FUN_00472e20(D_00487AA4, object);
}

void* FUN_002882e8(s32 handle) {
    return FUN_00471818(D_00487AA4, handle);
}

INCLUDE_ASM("asm/nonmatchings/pools", func_00288310);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (branch-likely scheduling diff only)
void FUN_00288320(s32 slot) {
    if (D_00487AA4->m_byteMap[slot] >> 7) {
        return;
    }
    u8* obj = NULL;
    if (slot >= 0 && slot < D_00487AA4->m_nSize && !(D_00487AA4->m_byteMap[slot] & 0x80)) {
        obj = (u8*)D_00487AA4->m_pSlots + slot * 0x220;
    }
    if (obj[0x1DC] == 3) {
        FUN_0018fa50(obj, 1);
        if (obj != NULL) {
            typedef void (*DtorFn)(void*, s32);
            (*(DtorFn*)(*(u32*)(obj + 0x5C) + 0x10))(obj, 3);
        }
    } else if (FUN_00181be0(obj, 0) == 0) {
        u8* newObj = (u8*)FUN_00130f40(FUN_00131380(0x1F0), *(s16*)(obj + 0x56), 0);
        FUN_0018fa50(obj, 2);
        FUN_0045ce10(newObj, obj, 0x220);
        FUN_0018f8f8(newObj);
        *(u32*)(obj + 0x50) = 0;
        if (obj != NULL) {
            typedef void (*DtorFn)(void*, s32);
            (*(DtorFn*)(*(u32*)(obj + 0x5C) + 0x10))(obj, 3);
        }
        *(u32*)(newObj + 0x44) = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pools", FUN_00288320);
#endif
