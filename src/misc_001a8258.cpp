#include "common.h"

#define REG_DMAC_0_VIF0_CHCR (*(volatile u32*)0x10008000)
#define REG_DMAC_0_VIF0_QWC  (*(volatile u32*)0x10008020)
#define REG_DMAC_0_VIF0_TADR (*(volatile u32*)0x10008030)
#define REG_DMAC_CTRL        (*(volatile u32*)0x1000E000)
#define REG_DMAC_STAT        (*(volatile u32*)0x1000E010)
#define REG_DMAC_PCR         (*(volatile u32*)0x1000E020)

extern "C" {
    void  GaragesNode_RenderColored(void) __asm__("FUN_00410648");
    void* CMenuManager_GetInstance(void) __asm__("FUN_00471400");
    s32   FUN_003b62d8(void* p);
    s32   FUN_0018cb18(void);
    void  Audio_MusicCallB610(void* self) __asm__("FUN_002fa8c8");
    s32   GaragesNode_LoadFromXml(void) __asm__("FUN_00410ab0");

    void  CTxdStore_PushCurrentTxd(void) __asm__("FUN_003a5b40");
    s32   CTxdStore_FindTxdSlot(const char* name) __asm__("FUN_003a5830");
    void  CTxdStore_SetCurrentTxd(s32 slot) __asm__("FUN_003a5ad8");
    void* RwTextureRead(const char* name, const char* mask) __asm__("FUN_00346c80");
    void  CTxdStore_PopCurrentTxd(void) __asm__("FUN_003a5b68");

    void  FUN_001a97e8(void);
    void  FUN_001a9808(void);
    s32   FUN_001a9858(void);
    void  FUN_001a9878(u8* self);
    void  FUN_001a98f0(void);
    void  FUN_001a9910(void);
    void  FUN_001a9930(u32 tadr, u32 chcr);
    void  FUN_001a99a0(s32 arg);
    s32   FUN_001a99e0(volatile u32* p);

    extern u8 DMAudio[] __asm__("D_00520D60");
}

INCLUDE_ASM("asm/nonmatchings/misc_001a8258", func_001A8258);

INCLUDE_ASM("asm/nonmatchings/misc_001a8258", FUN_001a8268);

INCLUDE_ASM("asm/nonmatchings/misc_001a8258", FUN_001a9590);

INCLUDE_ASM("asm/nonmatchings/misc_001a8258", FUN_001a9660);

void FUN_001a97e8(void) {
    GaragesNode_RenderColored();
}

void FUN_001a9808(void) {
    void* v = CMenuManager_GetInstance();
    if (FUN_003b62d8(v) == 1 && FUN_0018cb18() != 0) {
        Audio_MusicCallB610((void*)DMAudio);
    }
}

s32 FUN_001a9858(void) {
    return GaragesNode_LoadFromXml() != 0;
}

void FUN_001a9878(u8* self) {
    CTxdStore_PushCurrentTxd();
    CTxdStore_SetCurrentTxd(CTxdStore_FindTxdSlot(*(const char**)(self + 0x190)));
    for (s32 i = 0; i < 9; i++) {
        const char* s = *(const char**)(self + 0x100 + i * 0x10);
        *(void**)(self + 0xdc + i * 4) = RwTextureRead(s, s);
    }
    CTxdStore_PopCurrentTxd();
}

void FUN_001a98f0(void) {
    FUN_001a99a0(0);
}

void FUN_001a9910(void) {
    FUN_001a99e0((volatile u32*)0x10008000);
}

void FUN_001a9930(u32 tadr, u32 chcr) {
    REG_DMAC_0_VIF0_QWC = 0;
    REG_DMAC_0_VIF0_TADR = tadr;
    REG_DMAC_STAT = 1;
    REG_DMAC_0_VIF0_CHCR = chcr | 0x104;
    __asm__ __volatile__(".set\tnoreorder\n\t.set\treorder");
}

INCLUDE_ASM("asm/nonmatchings/misc_001a8258", func_001A9970);

void FUN_001a99a0(s32 arg) {
    u32 ctrl = REG_DMAC_CTRL;
    u32 pcr = REG_DMAC_PCR;
    REG_DMAC_CTRL = ctrl | 1;
    REG_DMAC_PCR = pcr | (1 << (arg + 0x10));
    __asm__ __volatile__(".set\tnoreorder\n\t.set\treorder");
}

s32 FUN_001a99e0(volatile u32* p) {
    s32 n = 0;
    while (*p & 0x100) {
        n++;
    }
    return n;
}

__asm__(".word 0\n.word 0\n.word 0\n.word 0\n");
