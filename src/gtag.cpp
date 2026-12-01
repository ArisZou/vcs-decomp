#include "common.h"

struct GtagTimeCycleBlock {
    u32 data[0x3380 / 4];
} __attribute__((aligned(16)));

struct GtagHeader {
    u32 magic;
    u32 version;
    void* data;
};

extern "C" {
    extern void* D_00488788;
    extern s32 D_0048A66C;
    extern u8 D_004B8060[];

    extern void* D_00487490;
    extern void* D_00481960;
    extern void* D_004860E0;
    extern void* D_00487A9C;
    extern void* D_00487AA0;
    extern void* D_00487AAC;
    extern void* D_00487A90;
    extern void* D_00487A8C;
    extern void* D_004CD590;
    extern void* D_0048A9A0;
    extern void* D_00488C60;
    extern void* D_00486464;
    extern void* D_0048646C;
    extern void* D_0048A040;
    extern void* D_00486560;
    extern void* D_00488054;
    extern void* D_0048F048;
    extern void* D_0048F04C;
    extern void* D_0048FF48;
    extern void* D_0048A118;
    extern void* D_004CD594;
    extern GtagTimeCycleBlock* D_00486838;
    extern void* D_00488014;
    extern void* D_0070F318;
    extern void* D_0048F374;
    extern void* D_0048F820;
    extern void* D_0048F548;

    void* FUN_002bb658(void);
    void* FUN_002bc730(void* heap, s32 size);
    void FUN_002bc9f8(void* heap, void* ptr);
    void* FUN_002206f0(void* path);
    s32 FUN_00220750(void* file);
    void FUN_00220778(void* file, void* dst, s32 size);
    void FUN_00220710(void* file);
    void FUN_0021fa38(void* buf, void* src, s32 size, s32 arg);
    void* FUN_00324a50(void* hdr, void* buf, s32 flag);

    void FUN_001a7d50(void* a, void* b);
    void FUN_003a5e50(void* a, void* b);
    void FUN_0010d580(void* a, void* b);
    void FUN_00396128(void* a);
    void FUN_003cb7e0(void* a);
    void FUN_0046fe00(void);
    void FUN_00224d80(void* a, void* b);
    void FUN_00305ff8(void* a);
    void FUN_003da438(void* a);
    void FUN_003da460(void* a);
    void FUN_0046ff70(void);
    void FUN_003297a8(void* a, void* b);
    void FUN_00475fa0(void);
    void FUN_001b5150(void* a, void* b);
    void FUN_0040cdf8(void* a, void* b);
    void FUN_003fba58(void* a, void* b);
    void FUN_0026e998(s32 a, void* b);
    void FUN_00407110(void* a);
    void FUN_00470cf8(void);
    void FUN_0031bd98(void* a, void* b);
    void FUN_0016bf08(void* a);
    void FUN_00472cf8(void);
    void FUN_00280138(void* a, void* b);
    void FUN_001a8198(void* a, void* b);
    void FUN_00471a48(void);
    void FUN_00110a88(void* a, void* b);
    void FUN_00246840(void* a, void* b);
    void FUN_0022d088(void* a);
    void* FUN_00471400(void);
    void FUN_003b68f8(void* a, void* b);
    void FUN_003f4240(void* a);
    void FUN_003f4260(void* a);
    void FUN_003f3a80(void* a);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling diff only: 2 swapped daddu at 0x80/0x84)
extern "C" s32 FUN_003321f0(void) {
    GtagHeader hdr;
    void* buf = FUN_002bc730(FUN_002bb658(), 0x68B000);
    D_00488788 = buf;

    void* file = FUN_002206f0(D_004B8060);
    s32 size = FUN_00220750(file);
    void* dst = (u8*)buf - (((size + 0xF) & ~0xF) - 0x68B000);
    FUN_00220778(file, dst, FUN_00220750(file));
    FUN_00220710(file);
    FUN_0021fa38(buf, dst, 0x68B000, 0);

    hdr.magic = 0x47544147;
    hdr.version = 1;
    void** table = (void**)FUN_00324a50(&hdr, buf, D_0048A66C == 0);
    hdr.data = table;
    if (table == NULL) {
        return 0;
    }

    D_00487490 = table[0];
    D_00481960 = table[0x31];
    D_004860E0 = table[0x32];
    D_00487A9C = table[1];
    D_00487AA0 = table[2];
    D_00487AAC = table[3];
    D_00487A90 = table[4];
    D_00487A8C = table[5];
    D_004CD590 = table[8];
    D_0048A9A0 = table[9];
    D_00488C60 = table[10];
    D_00486464 = table[11];
    D_0048646C = table[12];

    FUN_001a7d50(table[13], table[14]);
    D_0048A040 = table[15];
    FUN_003a5e50(table[17], table[16]);
    D_00486560 = table[20];
    FUN_0010d580(table[19], table[18]);
    D_00488054 = table[21];
    FUN_00396128(table[22]);

    if (D_0048A66C == 0) {
        FUN_003cb7e0(table[23]);
    }
    if (D_0048F048 == NULL) {
        FUN_0046fe00();
    }
    FUN_00224d80(D_0048F048, table[24]);
    FUN_00305ff8(table[25]);
    FUN_003da438(table[26]);
    FUN_003da460(table[27]);
    if (D_0048F04C == NULL) {
        FUN_0046ff70();
    }
    FUN_003297a8(D_0048F04C, table[28]);
    if (D_0048FF48 == NULL) {
        FUN_00475fa0();
    }
    FUN_001b5150(D_0048FF48, table[29]);
    FUN_0040cdf8(table[30], table[31]);
    FUN_003fba58(table[32], table[33]);
    if (D_0048A66C == 0) {
        FUN_0026e998(0, table[34]);
    }
    D_0048A118 = table[35];
    D_004CD594 = table[36];

    *D_00486838 = *(GtagTimeCycleBlock*)table[37];

    D_00488014 = table[38];
    D_0070F318 = table[39];
    FUN_00407110(table[40]);
    if (D_0048A66C == 0) {
        if (D_0048F374 == NULL) {
            FUN_00470cf8();
        }
        FUN_0031bd98(D_0048F374, table[41]);
    }
    FUN_0016bf08(table[42]);
    if (D_0048F820 == NULL) {
        FUN_00472cf8();
    }
    FUN_00280138(D_0048F820, table[43]);
    FUN_001a8198(table[6], table[7]);
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_00110a88(D_0048F548, table[56]);
    FUN_00246840(table[51], table[52]);
    if (D_0048A66C == 0) {
        FUN_0022d088(table[46]);
    }
    FUN_003b68f8(FUN_00471400(), table[48]);
    FUN_003f4240(table[54]);
    FUN_003f4260(table[55]);
    FUN_003f3a80(table[53]);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/gtag", FUN_003321f0);
#endif

extern "C" s32 FUN_003325f0(void) {
    void* buf = D_00488788;
    if (buf == NULL) {
        return 0;
    }
    FUN_002bc9f8(FUN_002bb658(), buf);
    D_00488788 = NULL;
    return 1;
}
