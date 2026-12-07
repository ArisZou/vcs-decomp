#include "common.h"
#include "CVector.h"
#include "CAutomobile.h"

static inline f32 sqrtf_ee(f32 x) {
    f32 r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

struct PlayerInfoStub {
    u8* m_pPed;
    u8 pad[0x190 - 4];
};

struct UnkListNode {
    u16 next;
    u16 prev;
};

struct UnkListMgr {
    void* pool0;
    void* pool1;
    void* pool2;
    void* pool3;
    s16 free0;
    s16 free1;
    s16 free2;
    s16 free3;
};

struct UnkTextElem {
    u8 pad00[4];
    u8 field_04;
    u8 pad05[5];
    u32 field_0A_packed; // at 0x0A
};

struct UnkTextData {
    u8 pad00[0x20];
    s32 field_20;
    void* field_24;
    u8 field_28;
    u8 pad29[3];
    f32 field_2C;
    f32 field_30;
    s32 field_34;
    u8 field_38;
    u8 pad39[0x13];
    s32 field_4C;
};

struct UnkTextObj {
    u8 pad00[4];
    u8 field_04;
    u8 pad05[5];
    u8 key[4];      // 0x0A..0x0D
    u8 pad0E[0x6A];
    UnkTextData* m_pData; // 0x78
    u8 pad7C[8];
    void* m_vtable; // 0x84
};

struct PackedKey4 {
    u8 b[4];
} __attribute__((packed));

extern "C" {
    extern UnkListMgr D_0050BFF0;
    extern s32 D_0050C008;
    extern void* D_00490428;
    extern void* D_004CD030;
    extern void* D_00490368;
    extern void* D_004903C8;

    extern u8 D_004CD39C;
    extern u8 D_004CD39D;
    extern u8* D_004CD358;
    extern s32 D_004CD3A0;
    extern CVector4 D_0050C010;
    extern CVector4 D_0050C020;
    extern CVector4 D_0050C030[16];
    extern CVector4 D_0050C130;
    extern f32 D_004CD3A4;
    extern f32 D_004CD3A8;
    extern f32 D_004CD3B0;
    extern s32 D_004CD3B4;
    extern f32 D_0072F860[16];
    extern char D_004ADF90[];

    extern u8 D_004CD128;
    extern PlayerInfoStub D_004E4910[];
    extern u8 D_004CD148;
    extern u8 D_004CD149;
    extern s32 D_004CD354;

    extern s32 D_0048A974;
    extern s32 D_0048A96C;
    extern void* D_0048F548;
    extern void* D_00487A98;

    void FUN_0045cfb8(void*, s32, s32);
    void* FUN_0040d618(void*);
    void* FUN_0040d648(void*);
    void FUN_002dfec8(void*);
    void FUN_002e0010(void*);
    void FUN_0038e778(void*);
    void FUN_002e01b0(void*, void*);
    void* FUN_0038e9f8(void*, PackedKey4, u8*);
    void FUN_0046fe48(void*, s32, s32);
    void FUN_002f4d30(void*);
    void FUN_003cbe10(void);
    void FUN_003cc058(void*);
    void FUN_002f4960(void);
    void FUN_0010d138(void*, s32);
    void FUN_00228750(u8, u8);
    void FUN_001e2348(s32);
    void FUN_003cb900(s32, s32, const char*);
    void FUN_003cba50(s32);
    void FUN_00471a48(void);
    s32 FUN_00478928(void*, void*);
    void FUN_001152e8(void*, s32, s32);
    u8* FUN_0024a430(void);
    void FUN_0024a8c0(void*, void*);
    void FUN_0043b580(void*);
    void* FUN_002852a8(s32);
    void FUN_0024a150(CVectorPad*);
    void* FUN_002bd178(s32);
    void FUN_002bd1d8(void*);
    void FUN_00335a20(void*, s32);
    void FUN_003e6910(void*);
    void FUN_00337208(void*);
    extern void* D_00490438;
    UnkListMgr* FUN_0024ac48(UnkListMgr*);
    void FUN_0024e3c0(s32, s32);
}

extern "C" {

#ifdef NON_MATCHING
UnkListMgr* FUN_0024ac48(UnkListMgr* self) {
    *(u16*)self->pool0 = 0xFFFF;
    *(u16*)self->pool1 = 0xFFFF;
    *(u16*)self->pool2 = 0xFFFF;
    *(u16*)self->pool3 = 0xFFFF;
    FUN_0045cfb8(&self->free0, 0, 8);
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024ac48);
#endif

UnkListMgr* FUN_0024aca0(void) {
    if (D_0050C008 == 0) {
        FUN_0024ac48(&D_0050BFF0);
        D_0050C008 = 1;
    }
    return &D_0050BFF0;
}

#ifdef NON_MATCHING
void FUN_0024ad58(UnkListMgr* mgr, void* node);
void FUN_0024ae88(UnkListMgr* mgr, UnkListNode* node);

void FUN_0024ace8(UnkListMgr* mgr, UnkListNode* node) {
    UnkListNode* next;
    if (node != NULL) {
        do {
            next = (UnkListNode*)FUN_0040d618(node);
            FUN_0024ae88(mgr, node);
            FUN_0024ad58(mgr, node);
            node = next;
        } while (next != NULL);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024ace8);
#endif

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024ad58);

void FUN_0024ae88(UnkListMgr* mgr, UnkListNode* node) {
    UnkListNode* prev = (UnkListNode*)FUN_0040d648(node);
    UnkListNode* next = (UnkListNode*)FUN_0040d618(node);
    if (prev != NULL) {
        prev->next = node->next;
    }
    if (next != NULL) {
        next->prev = node->prev;
    }
    node->next = 0xFFFF;
    node->prev = 0xFFFF;
}

INCLUDE_ASM("asm/nonmatchings/restart_taxi", func_0024AEF0);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024aef8);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024af80);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", func_0024B070);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024b080);

bool FUN_0024b0f0(u32 unused, u8* base, u32 idx, s32 count) {
    u16 next;
    idx &= 0xFFFF;
    if (count > 0 && idx != 0xFFFF) {
        do {
            count--;
            next = *(u16*)(base + idx * 0xC);
            if (count < 1)
                break;
            idx = next;
        } while (next != 0xFFFF);
    }
    return count == 0;
}

#ifdef NON_MATCHING
UnkTextData* FUN_0024b130(UnkTextData* self) {
    FUN_002dfec8(self);
    *(void**)((u8*)self + 4) = &D_00490428;
    self->field_24 = &D_004CD030;
    self->field_20 = 0;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024b130);
#endif

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024b178);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024b240);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024b3a0);

UnkTextObj* FUN_0024b470(UnkTextObj* self) {
    FUN_002e0010(self);
    self->m_vtable = &D_00490368;
    return self;
}

void FUN_0024b4a8(UnkTextObj* self, void* arg) {
    self->m_vtable = &D_004903C8;
    FUN_0038e778(self);
    FUN_002e01b0(self, arg);
}

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024b4f0);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024b638);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024b818);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024b8c0);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024bad8);

void FUN_0024bca0(void*, void*);
void FUN_0024bc80(void* unused, void* a, void* b) {
    FUN_0024bca0(a, b);
}

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024bca0);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", func_0024BDA0);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024bda8);

#ifdef NON_MATCHING
void* FUN_0024bec0(UnkTextObj* self) {
    UnkTextData* data = self->m_pData;
    if (data == NULL) {
        u8 out;
        self->m_pData = (UnkTextData*)FUN_0038e9f8(self, *(PackedKey4*)self->key, &out);
        self->field_04 = out;
        data = self->m_pData;
    }
    return (u8*)data + 0x44;
}

void FUN_0024bf20(UnkTextObj* self, s32* pair) {
    if (self->m_pData == NULL) {
        u8 out;
        self->m_pData = (UnkTextData*)FUN_0038e9f8(self, *(PackedKey4*)self->key, &out);
        self->field_04 = out;
    }
    FUN_0046fe48((u8*)self->m_pData + 0x20, pair[1], pair[0]);
}

void* FUN_0024bf90(UnkTextObj* self) {
    UnkTextData* data = self->m_pData;
    if (data == NULL) {
        u8 out;
        self->m_pData = (UnkTextData*)FUN_0038e9f8(self, *(PackedKey4*)self->key, &out);
        self->field_04 = out;
        data = self->m_pData;
    }
    return (u8*)data + 0x20;
}

void FUN_0024bff0(f32 a, f32 b, UnkTextObj* self) {
    UnkTextData* data = self->m_pData;
    if (data == NULL) {
        u8 out;
        self->m_pData = (UnkTextData*)FUN_0038e9f8(self, *(PackedKey4*)self->key, &out);
        self->field_04 = out;
        data = self->m_pData;
    }
    data->field_2C = a;
    data->field_30 = b;
}

void* FUN_0024c070(UnkTextObj* self) {
    UnkTextData* data = self->m_pData;
    if (data == NULL) {
        u8 out;
        self->m_pData = (UnkTextData*)FUN_0038e9f8(self, *(PackedKey4*)self->key, &out);
        self->field_04 = out;
        data = self->m_pData;
    }
    return &data->field_2C;
}

void FUN_0024c0d0(UnkTextObj* self, u8 val) {
    UnkTextData* data = self->m_pData;
    if (data == NULL) {
        u8 out;
        self->m_pData = (UnkTextData*)FUN_0038e9f8(self, *(PackedKey4*)self->key, &out);
        self->field_04 = out;
        data = self->m_pData;
    }
    data->field_28 = val;
}

u8 FUN_0024c138(UnkTextObj* self) {
    if (self->m_pData == NULL) {
        u8 out;
        self->m_pData = (UnkTextData*)FUN_0038e9f8(self, *(PackedKey4*)self->key, &out);
        self->field_04 = out;
    }
    return self->m_pData->field_28;
}

void FUN_0024c198(UnkTextObj* self, u8 val) {
    UnkTextData* data = self->m_pData;
    if (data == NULL) {
        u8 out;
        self->m_pData = (UnkTextData*)FUN_0038e9f8(self, *(PackedKey4*)self->key, &out);
        self->field_04 = out;
        data = self->m_pData;
    }
    data->field_38 = val;
}

u8 FUN_0024c200(UnkTextObj* self) {
    if (self->m_pData == NULL) {
        u8 out;
        self->m_pData = (UnkTextData*)FUN_0038e9f8(self, *(PackedKey4*)self->key, &out);
        self->field_04 = out;
    }
    return self->m_pData->field_38;
}

void FUN_0024c260(UnkTextObj* self, s32 val) {
    UnkTextData* data = self->m_pData;
    if (data == NULL) {
        u8 out;
        self->m_pData = (UnkTextData*)FUN_0038e9f8(self, *(PackedKey4*)self->key, &out);
        self->field_04 = out;
        data = self->m_pData;
    }
    data->field_34 = val;
}

s32 FUN_0024c2c8(UnkTextObj* self) {
    if (self->m_pData == NULL) {
        u8 out;
        self->m_pData = (UnkTextData*)FUN_0038e9f8(self, *(PackedKey4*)self->key, &out);
        self->field_04 = out;
    }
    return self->m_pData->field_34;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024bec0);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024bf20);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024bf90);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024bff0);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c070);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c0d0);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c138);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c198);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c200);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c260);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c2c8);
#endif

#ifdef NON_MATCHING
void FUN_0024c328(void) {
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c328);
#endif

#ifdef NON_MATCHING
void FUN_0024c338(UnkTextObj* self, s32 val) {
    UnkTextData* data = self->m_pData;
    if (data == NULL) {
        u8 out;
        self->m_pData = (UnkTextData*)FUN_0038e9f8(self, *(PackedKey4*)self->key, &out);
        self->field_04 = out;
        data = self->m_pData;
    }
    data->field_4C = val;
}

s32 FUN_0024c3a0(UnkTextObj* self) {
    if (self->m_pData == NULL) {
        u8 out;
        self->m_pData = (UnkTextData*)FUN_0038e9f8(self, *(PackedKey4*)self->key, &out);
        self->field_04 = out;
    }
    return self->m_pData->field_4C;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c338);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c3a0);
#endif

void FUN_0024c400(void) {
    D_004CD39C = 1;
    D_004CD39D = 0;
    D_004CD358 = NULL;
    D_004CD3A0 = 0;
}

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024c428);

void FUN_0024cee8(void* pos) {
    FUN_002f4d30(pos);
    FUN_003cbe10();
    FUN_003cc058(pos);
    FUN_002f4960();
    FUN_0010d138(D_004E4910[D_004CD128].m_pPed + 0x30, 0);
}

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024cf50);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024d350);

#ifdef NON_MATCHING
void FUN_0024d5b8(s32 time) {
    s32 minutes = D_004CD149 + time;
    s32 hours = D_004CD148;
    for (; minutes >= 60; minutes -= 60) {
        hours++;
    }
    if (hours > 23) {
        s32 days = D_004CD354;
        for (; hours >= 24; hours -= 24) {
            days++;
        }
        D_004CD354 = days;
    }
    FUN_00228750((u8)hours, (u8)minutes);
    FUN_001e2348(time * 1000);
}

void FUN_0024d728(void);

void FUN_0024d658(CVector4 startPos, f32 startAngle, CVector4 endPos, f32 endAngle) {
    FUN_0024d728();
    D_004CD39D = 1;
    D_0050C010 = startPos;
    D_004CD3A4 = startAngle;
    D_0050C020 = endPos;
    D_004CD3A8 = endAngle;
    FUN_003cb900(0xB7, 8, D_004ADF90);
    FUN_003cba50(0);
}

void FUN_0024d728(void) {
    if (D_004CD358 != NULL) {
        if (*(u8*)(D_004CD358 + 0x264) == 2) {
            *(u8*)(D_004CD358 + 0x264) = 1;
            D_0048A974--;
            D_0048A96C++;
        }
        void* mgr = D_0048F548;
        if (mgr == NULL) {
            FUN_00471a48();
            mgr = D_0048F548;
        }
        FUN_001152e8(mgr, 1, FUN_00478928(D_00487A98, D_004CD358));
        D_004CD358 = NULL;
    }
    D_004CD39D = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024d5b8);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024d658);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024d728);
#endif

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024d7d8);

#ifdef NON_MATCHING
void FUN_0024df60(void) {
    u8* taxi = D_004CD358;
    if (taxi == NULL) {
        return;
    }
    u8* driver = *(u8**)(taxi + 0x384);
    if (driver == NULL ||
        *(s32*)(driver + 0x8C4) == 0x3A ||
        *(s32*)(driver + 0x8C4) == 0x39 ||
        *(s32*)(driver + 0x8C4) == 0x3C ||
        *(s32*)(driver + 0x8C4) == 0x20 ||
        *(s32*)(driver + 0x8A4) == 0x26 ||
        *(f32*)(taxi + 0x27C) < *(f32*)(taxi + 0x278) ||
        (*(u64*)(taxi + 0x48) & 0x200000) != 0) {
        if (FUN_0024a430() != NULL) {
            FUN_0024a8c0(D_004E4910[D_004CD128].m_pPed, D_004CD358);
        }
        if (*(u8**)(D_004CD358 + 0x384) != NULL) {
            *(u8*)(D_004CD358 + 0x215) = 1;
            *(u8*)(D_004CD358 + 0x217) = 0x12;
            FUN_0043b580(D_004CD358);
        }
        FUN_0024d728();
        u8* pad = (u8*)FUN_002852a8(0);
        *(u16*)(pad + 0x96) &= 0xFEFF;
        u8* ped = FUN_0024a430();
        *(u64*)(ped + 0x918) &= ~1ULL;
    }
}

void FUN_0024e090(void) {
    u8* taxi = D_004CD358;
    if (taxi == NULL) {
        return;
    }
    CVectorPad playerPos;
    FUN_0024a150(&playerPos);
    CVectorPad* taxiPos = (CVectorPad*)(taxi + 0x30);
    CVectorPad diff;
    diff.x = taxiPos->x - playerPos.x;
    diff.y = taxiPos->y - playerPos.y;
    diff.z = taxiPos->z - playerPos.z;
    if (sqrtf_ee(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z) > 200.0f) {
        if (*(u8**)(D_004CD358 + 0x384) != NULL) {
            *(u8*)(D_004CD358 + 0x215) = 1;
            *(u8*)(D_004CD358 + 0x217) = 0x12;
            FUN_0043b580(D_004CD358);
        }
        FUN_0024d728();
    }
}

void FUN_0024e168(CVector4 pos, f32 angle) {
    if (D_004CD3A0 < 16) {
        D_0050C030[D_004CD3A0] = pos;
        D_0072F860[D_004CD3A0] = angle;
        D_004CD3A0++;
    }
}

void FUN_0024e1d0(CVector4 pos, f32 angle) {
    D_0050C130 = pos;
    D_004CD3B0 = angle;
    D_004CD3B4 = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024df60);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024e090);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024e168);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024e1d0);
#endif

void FUN_0024e210(void) {
    D_004CD3B4 = 0;
}

__asm__(".balign 8\n");

#ifdef NON_MATCHING
void FUN_0024e220(void) {
    if (D_004CD3B4 == 0) {
        return;
    }
    s32 closest = -1;
    f32 minDist = 99999.9f;
    for (s32 i = 0; i < D_004CD3A0; i++) {
        CVectorPad diff;
        CVectorPad playerPos;
        FUN_0024a150(&playerPos);
        diff.x = D_0050C030[i].x - playerPos.x;
        diff.y = D_0050C030[i].y - playerPos.y;
        diff.z = D_0050C030[i].z - playerPos.z;
        f32 dist = sqrtf_ee(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (dist < minDist) {
            minDist = dist;
            closest = i;
        }
    }
    if (minDist < 100.0f) {
        FUN_0024d658(D_0050C030[closest], D_0072F860[closest], D_0050C130, D_004CD3B0);
    }
    D_004CD3B4 = 0;
}

void FUN_0024e3c0(s32 a, s32 b) {
    if (b == 0xFFFF && a != 0) {
        s32 i = 15;
        while (--i != -1) {
            __asm__("nop; nop; nop; nop");
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024e220);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024e3c0);
#endif

void FUN_0024e400(void) {
    FUN_0024e3c0(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024e420);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024e468);

u32 FUN_0024e650(u8* self) {
    return *(u32*)(self + 0x18);
}

u8* FUN_0024e658(u8* self, u32 val) {
    *(u32*)(self + 0x18) = val;
    return self;
}

u32 FUN_0024e668(u32* self) {
    return *self;
}

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024e670);

void* FUN_0024e7b8(u32 a, s32 b, s32 c, f32 d) {
    u8* ptr = (u8*)FUN_002bd178(b * 0x24 + 0x14);
    *(s32*)(ptr + 4) = b;
    *(f32*)(ptr + 0xC) = d;
    *(s32*)(ptr + 8) = c;
    *(void**)(ptr + 0x10) = ptr + 0x14;
    return ptr;
}

s32 FUN_0024e818(u8* self) {
    if (*(void**)(self + 0x28) != NULL) {
        FUN_002bd1d8(*(void**)(self + 0x28));
    }
    if (*(void**)(self + 0x30) != NULL) {
        FUN_002bd1d8(*(void**)(self + 0x30));
    }
    if (self != NULL) {
        FUN_002bd1d8(self);
    }
    return 0;
}

u32 FUN_0024e878(u8* self) {
    return *(u32*)(self + 0x28);
}

#ifdef NON_MATCHING
s32 FUN_0024e880(u8* self, u32 id) {
    u8* p = *(u8**)(self + 0x30);
    s32 size = *(s32*)(self + 4) * 8;
    u8* start = p;
    if (p != p + size) {
        do {
            if (*p == id) {
                return (p - *(u8**)(self + 0x30)) >> 3;
            }
            start = *(u8**)(self + 0x30);
            p += 8;
        } while (p != start + size);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024e880);
#endif

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024e8d0);

s32 FUN_0024eb68(void* ptr) {
    if (ptr != NULL) {
        FUN_002bd1d8(ptr);
    }
    return 0;
}

u32 FUN_0024eb90(u8* self) {
    return *(u32*)(self + 0xC);
}

u32 FUN_0024eb98(u8* self) {
    return *(u32*)(self + 0xA4);
}

s32 FUN_0024eba0(u8* self, u32 val) {
    *(u32*)(self + 8) = val;
    return 1;
}

u32 FUN_0024ebb0(u8* self) {
    return *(u32*)(self + 0x2C);
}

u8* FUN_0024ebb8(u8* self, u32 val) {
    *(u32*)(self + 0x2C) = val;
    return self;
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024ebc8);

void FUN_0024ed78(u8* self, u32 flags) {
    *(void**)(self + 0x5C) = &D_00490438;
    FUN_00335a20(self, 0);
    if ((flags & 1) != 0) {
        FUN_003e6910(self);
    }
}

void FUN_0024edd0(u8* self) {
    FUN_00337208(self);
    u8* driver = *(u8**)(self + 0x384);
    if (driver != NULL && *(s32*)(driver + 0x8A4) != 0x10) {
        void** vtbl = *(void***)(self + 0x5C);
        ((void (*)(u8*, u8*, s32))vtbl[0xE0 / 4])(self, driver, 0);
    }
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024ee20);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_0024fcd8);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_002507a8);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_00250a88);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_00250b68);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_00250bf0);

f32 func_00252F80(void) {
    return 0.07f;
}

} // extern "C"

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_00252f98);

INCLUDE_ASM("asm/nonmatchings/restart_taxi", FUN_00253118);
