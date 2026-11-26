#include "CEntity.h"

extern "C" {
    extern u8* D_0048A040;
    extern u8** D_00486518;
    void FUN_001b4688(u8* frame);
    int FUN_0019b320(RwObject* obj);
    void* FUN_0019b478(RwObject* obj);
    void FUN_0024e8d0(void* p);
    int FUN_003c4318(CEntity* e);
}

static inline u64 EntFlags(CEntity* e) {
    return *(u64*)((u8*)e + 0x48);
}

extern "C" {

INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c2ed0);

// Logic-verified helper: CEntity::UpdateRwFrame
void FUN_003c3208(CEntity* self) {
    RwObject* obj = self->m_pRwObject;
    if (obj != NULL) {
        if (obj->type == 1) {
            FUN_001b4688(obj->parent);
        } else {
            FUN_001b4688(obj->parent);
        }
    }
}

// CEntity::UpdateRpHAnim
void FUN_003c3250(CEntity* self) {
    if (FUN_0019b320(self->m_pRwObject)) {
        FUN_0024e8d0(FUN_0019b478(self->m_pRwObject));
    }
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c3290);

// CEntity::IsSpecialModel-style check (building/entity model-id table lookup)
int FUN_003c34d0(CEntity* self) {
    if ((EntFlags(self) & 0x80000000000EULL) == 0x800000000002ULL) {
        return 1;
    }
    u32 id = self->m_nModelIndex;
    u16* t = (u16*)D_0048A040;
    if (id == t[0x16 / 2] || id == t[0x18 / 2] || id == t[0x1A / 2] || id == t[0x1C / 2] ||
        id == t[0xD2 / 2] || id == t[0xD4 / 2] || id == t[0xD6 / 2] || id == t[0xD8 / 2] ||
        id == t[0xDA / 2] || id == t[0xDC / 2] || id == t[0xDE / 2] || id == t[0xE0 / 2]) {
        return 1;
    }
    return 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c35a8);
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c3e58);
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c3f58);
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c4170);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
int FUN_003c42c0(CEntity* self) {
    if (self->m_pRwObject != NULL && (EntFlags(self) & 0x80000) != 0 && ((EntFlags(self) >> 52) & 1) == 0) {
        return FUN_003c4318(self);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c42c0);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c4318);
INCLUDE_ASM("asm/nonmatchings/entity2", func_003C44A0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling-only diff: beqzl vs beqz/nop)
bool FUN_003c44a8(CEntity* self) {
    if ((EntFlags(self) & 0xE) == 0xE) {
        return *(u16*)(*(u8**)((u8*)self + 0x160) + 8) == 1;
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c44a8);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/entity2", func_003C44E8);
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c47d8);
INCLUDE_ASM("asm/nonmatchings/entity2", func_003C4B00);

// CEntity::GetDistanceFromCentreOfMassToBaseOfModel
float FUN_003c4b08(CEntity* self) {
    u8* mi = D_00486518[self->m_nModelIndex];
    return -*(float*)(*(u8**)(mi + 0x14) + 0x18);
}

}
